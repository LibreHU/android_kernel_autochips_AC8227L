/*
 * Copyright (C) 2015 MediaTek Inc.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

/*
 * LibreHU: CarPlay voice call playback, PCM "Carplay_Voice_Call_Playback", as the stock Jancar AC8227L kernel
 * (sound/soc/mediatek/ac8227l/mt_soc_pcm_carplay_call.c, platform "ac8227l-soc-carplay-call-pcm", disassembled
 * 12/12/2026). It is the DL2 driver (mt_soc_pcm_dl2.c: same memory interface DL2, same buffer, same IRQ1) with
 * the AFE hardware gain 1 in the path:
 *   - DL2 data I07 / I08 -> O13 / O14 (gain 1 in), gain 1 out I10 / I11 -> O03 / O04 (DAC) and O00 / O01 (I2S);
 *   - prepare: as DL2, then gain 1 ramp (0x40 samples per step) at the stream rate, gain 1 on, gain value
 *     from the mixer control "Audio Carplay Voice Call Volume" (0..0x80000, 0x80000 = 0 dB, default 0x10000);
 *   - the control applies at once while DL2 runs.
 * DL2 and this PCM share the DL2 memory interface: only one of them can play at a time (stock: the same).
 */

#include "mt_soc_afe_common.h"
#include "mt_soc_afe_def.h"
#include "mt_soc_afe_reg.h"
#include "mt_soc_afe_clk.h"
#include "mt_soc_afe_control.h"
#include "mt_soc_digital_type.h"
#include "mt_soc_pcm_common.h"

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/device.h>
#include <linux/slab.h>
#include <linux/dma-mapping.h>
#include <linux/platform_device.h>
#include <linux/spinlock.h>
#include <linux/string.h>
#include <linux/uaccess.h>
#include <sound/core.h>
#include <sound/soc.h>
#include <sound/pcm.h>
#ifdef CONFIG_OF
#include <linux/of.h>
#endif

static struct AFE_MEM_CONTROL_T *pMemControl;
static struct snd_dma_buffer *Carplay_Playback_dma_buf;

struct mt_pcm_carplay_priv {
	bool prepared;
};

static int mtk_soc_pcm_carplay_close(struct snd_pcm_substream *substream);

static struct snd_pcm_hardware mtk_pcm_carplay_hardware = {
	.info = (SNDRV_PCM_INFO_MMAP | SNDRV_PCM_INFO_INTERLEAVED |
		 SNDRV_PCM_INFO_RESUME | SNDRV_PCM_INFO_MMAP_VALID),
	.formats = SND_SOC_STD_MT_FMTS,
	.rates = SOC_NORMAL_USE_RATE,
	.rate_min = SOC_NORMAL_USE_RATE_MIN,
	.rate_max = SOC_NORMAL_USE_RATE_MAX,
	.channels_min = SOC_NORMAL_USE_CHANNELS_MIN,
	.channels_max = SOC_NORMAL_USE_CHANNELS_MAX,
	.buffer_bytes_max = Dl2_MAX_BUFFER_SIZE,
	.period_bytes_max = Dl2_MAX_PERIOD_SIZE,
	.periods_min = SOC_NORMAL_USE_PERIODS_MIN,
	.periods_max = SOC_NORMAL_USE_PERIODS_MAX,
	.fifo_size = 0,
};

/* default gain as the stock (mcarplay_call_Volume = 0x10000); 0x80000 is 0 dB */
static uint32_t mcarplay_call_Volume = 0x10000;

static void mtk_pcm_carplay_connect(uint32_t state)
{
	/* DL2 -> hardware gain 1 */
	mt_afe_set_connection(state, Soc_Aud_InterConnectionInput_I07, Soc_Aud_InterConnectionOutput_O13);
	mt_afe_set_connection(state, Soc_Aud_InterConnectionInput_I08, Soc_Aud_InterConnectionOutput_O14);
	/* hardware gain 1 -> DAC and I2S out */
	mt_afe_set_connection(state, Soc_Aud_InterConnectionInput_I10, Soc_Aud_InterConnectionOutput_O03);
	mt_afe_set_connection(state, Soc_Aud_InterConnectionInput_I11, Soc_Aud_InterConnectionOutput_O04);
	mt_afe_set_connection(state, Soc_Aud_InterConnectionInput_I10, Soc_Aud_InterConnectionOutput_O00);
	mt_afe_set_connection(state, Soc_Aud_InterConnectionInput_I11, Soc_Aud_InterConnectionOutput_O01);
}

static int Audio_CarPlay_Voice_Call_Volume_Get(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = mcarplay_call_Volume;
	return 0;
}

static int Audio_CarPlay_Voice_Call_Volume_Set(struct snd_kcontrol *kcontrol, struct snd_ctl_elem_value *ucontrol)
{
	long v = ucontrol->value.integer.value[0];

	if (v < 0 || v > 0x80000)
		return -EINVAL;
	mcarplay_call_Volume = v;
	if (mt_afe_get_memory_path_state(Soc_Aud_Digital_Block_MEM_DL2))
		SetHwDigitalGain(mcarplay_call_Volume, Soc_Aud_Hw_Digital_Gain_HW_DIGITAL_GAIN1);
	return 0;
}

static const struct snd_kcontrol_new Audio_snd_carplay_controls[] = {
	SOC_SINGLE_EXT("Audio Carplay Voice Call Volume", SND_SOC_NOPM, 0, 0x80000, 0,
		       Audio_CarPlay_Voice_Call_Volume_Get, Audio_CarPlay_Voice_Call_Volume_Set),
};

static int mtk_pcm_carplay_stop(struct snd_pcm_substream *substream)
{
	pr_debug("%s\n", __func__);

	/* IRQ1 is shared with DL1: leave it on while DL1 plays */
	if (!mt_afe_get_memory_path_state(Soc_Aud_Digital_Block_MEM_DL1))
		mt_afe_set_irq_state(Soc_Aud_IRQ_MCU_MODE_IRQ1_MCU_MODE, false);
	mt_afe_disable_memory_path(Soc_Aud_Digital_Block_MEM_DL2);
	mtk_pcm_carplay_connect(Soc_Aud_InterCon_DisConnect);
	ClearMemBlock(Soc_Aud_Digital_Block_MEM_DL2);
	return 0;
}

static snd_pcm_uframes_t mtk_pcm_carplay_pointer(struct snd_pcm_substream *substream)
{
	int32_t HW_memory_index = 0;
	int32_t HW_Cur_ReadIdx = 0;
	int32_t Afe_consumed_bytes = 0;
	snd_pcm_uframes_t Frameidx;
	struct AFE_BLOCK_T *Afe_Block = &pMemControl->rBlock;
	unsigned long flags;

	spin_lock_irqsave(&pMemControl->substream_lock, flags);
	if (mt_afe_get_memory_path_state(Soc_Aud_Digital_Block_MEM_DL2) == true) {
		HW_Cur_ReadIdx = mt_afe_get_reg(AFE_DL2_CUR);
		if (HW_Cur_ReadIdx == 0)
			HW_Cur_ReadIdx = Afe_Block->pucPhysBufAddr;

		HW_memory_index = (HW_Cur_ReadIdx - Afe_Block->pucPhysBufAddr);
		if (HW_memory_index >= Afe_Block->u4DMAReadIdx)
			Afe_consumed_bytes = HW_memory_index - Afe_Block->u4DMAReadIdx;
		else
			Afe_consumed_bytes = Afe_Block->u4BufferSize + HW_memory_index -
					     Afe_Block->u4DMAReadIdx;

		Afe_consumed_bytes = align64bytesize(Afe_consumed_bytes);
		Afe_Block->u4DataRemained -= Afe_consumed_bytes;
		Afe_Block->u4DMAReadIdx += Afe_consumed_bytes;
		Afe_Block->u4DMAReadIdx %= Afe_Block->u4BufferSize;
	}
	Frameidx = audio_bytes_to_frame(substream, Afe_Block->u4DMAReadIdx);
	spin_unlock_irqrestore(&pMemControl->substream_lock, flags);
	return Frameidx;
}

static void set_carplay_buffer(struct snd_pcm_substream *substream)
{
	struct snd_pcm_runtime *runtime = substream->runtime;
	struct AFE_BLOCK_T *pblock = &pMemControl->rBlock;

	pblock->pucPhysBufAddr = runtime->dma_addr;
	pblock->pucVirtBufAddr = runtime->dma_area;
	pblock->u4BufferSize = runtime->dma_bytes;
	pblock->u4SampleNumMask = 0x001f;	/* 32 byte align */
	pblock->u4WriteIdx = 0;
	pblock->u4DMAReadIdx = 0;
	pblock->u4DataRemained = 0;
	pblock->u4fsyncflag = false;
	pblock->uResetFlag = true;
	mt_afe_set_reg(AFE_DL2_BASE, pblock->pucPhysBufAddr, 0xffffffff);
	mt_afe_set_reg(AFE_DL2_END, pblock->pucPhysBufAddr + (pblock->u4BufferSize - 1), 0xffffffff);
	memset((void *)pblock->pucVirtBufAddr, 0, pblock->u4BufferSize);
}

static int mtk_pcm_carplay_params(struct snd_pcm_substream *substream, struct snd_pcm_hw_params *hw_params)
{
	if (params_buffer_bytes(hw_params) > Carplay_Playback_dma_buf->bytes)
		return -EINVAL;

	/* runtime->dma_bytes has to be set manually to allow mmap */
	substream->runtime->dma_bytes = params_buffer_bytes(hw_params);
	substream->runtime->dma_area = Carplay_Playback_dma_buf->area;
	substream->runtime->dma_addr = Carplay_Playback_dma_buf->addr;
	set_carplay_buffer(substream);
	return 0;
}

static int mtk_pcm_carplay_hw_free(struct snd_pcm_substream *substream)
{
	return 0;
}

static struct snd_pcm_hw_constraint_list constraints_sample_rates = {
	.count = ARRAY_SIZE(soc_normal_supported_sample_rates),
	.list = soc_normal_supported_sample_rates,
	.mask = 0,
};

static int mtk_pcm_carplay_open(struct snd_pcm_substream *substream)
{
	struct snd_pcm_runtime *runtime = substream->runtime;
	int ret;

	if (Carplay_Playback_dma_buf == NULL || Carplay_Playback_dma_buf->area == NULL) {
		pr_err("%s: no DL2 buffer\n", __func__);
		return -ENOMEM;
	}

	mtk_pcm_carplay_hardware.buffer_bytes_max = Carplay_Playback_dma_buf->bytes;
	mt_afe_emi_clk_on();
	mt_afe_main_clk_on();
	memcpy((void *)(&(runtime->hw)), (void *)&mtk_pcm_carplay_hardware, sizeof(struct snd_pcm_hardware));
	pMemControl = get_mem_control_t(Soc_Aud_Digital_Block_MEM_DL2);

	ret = snd_pcm_hw_constraint_list(runtime, 0, SNDRV_PCM_HW_PARAM_RATE, &constraints_sample_rates);
	if (ret < 0) {
		pr_err("%s: snd_pcm_hw_constraint_list failed %d\n", __func__, ret);
		mtk_soc_pcm_carplay_close(substream);
		return ret;
	}
	return 0;
}

static int mtk_soc_pcm_carplay_close(struct snd_pcm_substream *substream)
{
	struct snd_soc_pcm_runtime *rtd = substream->private_data;
	struct mt_pcm_carplay_priv *priv = snd_soc_platform_get_drvdata(rtd->platform);

	if (priv->prepared == true) {
		/* stop DAC output */
		mt_afe_disable_memory_path(Soc_Aud_Digital_Block_I2S_OUT_DAC);
		if (!mt_afe_get_memory_path_state(Soc_Aud_Digital_Block_I2S_OUT_DAC))
			mt_afe_disable_i2s_dac();
		/* stop the 2nd I2S output */
		mt_afe_disable_memory_path(Soc_Aud_Digital_Block_I2S_OUT_2);
		if (mt_afe_get_memory_path_state(Soc_Aud_Digital_Block_I2S_OUT_2) == false)
			mt_afe_set_reg(AFE_I2S_CON3, 0x0, 0x1);

		RemoveMemifSubStream(Soc_Aud_Digital_Block_MEM_DL2, substream);
		mt_afe_enable_afe(false);
		priv->prepared = false;
	}
	mt_afe_emi_clk_off();
	mt_afe_main_clk_off();
	return 0;
}

static int mtk_soc_pcm_carplay_prestart(struct snd_pcm_substream *substream)
{
	struct snd_pcm_runtime *runtime = substream->runtime;
	uint32_t fmt = (runtime->format == SNDRV_PCM_FORMAT_S32_LE ||
			runtime->format == SNDRV_PCM_FORMAT_U32_LE) ?
		       OUTPUT_DATA_FORMAT_24BIT : OUTPUT_DATA_FORMAT_16BIT;

	SetoutputConnectionFormat(fmt, Soc_Aud_InterConnectionOutput_O03);
	SetoutputConnectionFormat(fmt, Soc_Aud_InterConnectionOutput_O04);

	/* 2nd I2S out, as the stock: AFE_I2S_CON3 = rate index << 8 | 0xb */
	mt_afe_enable_memory_path(Soc_Aud_Digital_Block_I2S_OUT_2);
	if (mt_afe_get_memory_path_state(Soc_Aud_Digital_Block_I2S_OUT_2) == true)
		mt_afe_set_reg(AFE_I2S_CON3, (mt_afe_rate_to_idx(runtime->rate) << 8) | 0xb, 0xffffffff);
	mt_afe_set_sample_rate(Soc_Aud_Digital_Block_MEM_I2S, runtime->rate);

	/* I2S DAC out */
	if (mt_afe_get_memory_path_state(Soc_Aud_Digital_Block_I2S_OUT_DAC) == false) {
		mt_afe_enable_memory_path(Soc_Aud_Digital_Block_I2S_OUT_DAC);
		mt_afe_set_i2s_dac_out(runtime->rate);
		mt_afe_enable_i2s_dac();
	} else {
		mt_afe_enable_memory_path(Soc_Aud_Digital_Block_I2S_OUT_DAC);
	}

	/* hardware gain 1, as the stock mtk_pcm_carplay_prepare */
	SetHwDigitalGainMode(Soc_Aud_Hw_Digital_Gain_HW_DIGITAL_GAIN1, runtime->rate, 0x40);
	SetHwDigitalGainEnable(Soc_Aud_Hw_Digital_Gain_HW_DIGITAL_GAIN1, true);
	SetHwDigitalGain(mcarplay_call_Volume, Soc_Aud_Hw_Digital_Gain_HW_DIGITAL_GAIN1);

	/* IRQ1 is shared with DL1: keep DL1's period while it plays */
	if (!mt_afe_get_memory_path_state(Soc_Aud_Digital_Block_MEM_DL1)) {
		mt_afe_set_irq_counter(Soc_Aud_IRQ_MCU_MODE_IRQ1_MCU_MODE, runtime->period_size);
		mt_afe_set_irq_rate(Soc_Aud_IRQ_MCU_MODE_IRQ1_MCU_MODE, runtime->rate);
	}
	mt_afe_enable_afe(true);
	return 0;
}

static int mtk_pcm_carplay_prepare(struct snd_pcm_substream *substream)
{
	struct snd_soc_pcm_runtime *rtd = substream->private_data;
	struct mt_pcm_carplay_priv *priv = snd_soc_platform_get_drvdata(rtd->platform);

	if (likely(!priv->prepared)) {
		set_memif_substream(Soc_Aud_Digital_Block_MEM_DL2, substream);
		mtk_soc_pcm_carplay_prestart(substream);
		priv->prepared = true;
	}
	return 0;
}

static int mtk_pcm_carplay_start(struct snd_pcm_substream *substream)
{
	struct snd_pcm_runtime *runtime = substream->runtime;

	pr_debug("%s\n", __func__);
	mtk_pcm_carplay_connect(Soc_Aud_InterCon_Connection);
	mt_afe_set_irq_state(Soc_Aud_IRQ_MCU_MODE_IRQ1_MCU_MODE, true);
	mt_afe_set_sample_rate(Soc_Aud_Digital_Block_MEM_DL2, runtime->rate);
	mt_afe_set_channels(Soc_Aud_Digital_Block_MEM_DL2, runtime->channels);
	mt_afe_enable_memory_path(Soc_Aud_Digital_Block_MEM_DL2);
	mt_afe_enable_afe(true);
	return 0;
}

static int mtk_pcm_carplay_trigger(struct snd_pcm_substream *substream, int cmd)
{
	switch (cmd) {
	case SNDRV_PCM_TRIGGER_START:
	case SNDRV_PCM_TRIGGER_RESUME:
		return mtk_pcm_carplay_start(substream);
	case SNDRV_PCM_TRIGGER_STOP:
	case SNDRV_PCM_TRIGGER_SUSPEND:
		return mtk_pcm_carplay_stop(substream);
	}
	return -EINVAL;
}

/* Copy user data into the ring buffer, in one or two parts (same scheme as DL1). */
static int mtk_pcm_carplay_copy_part(struct AFE_BLOCK_T *Afe_Block, const char __user *src, uint32_t size)
{
	unsigned long flags;
	uint32_t widx;

	spin_lock_irqsave(&pMemControl->substream_lock, flags);
	widx = Afe_Block->u4WriteIdx;
	spin_unlock_irqrestore(&pMemControl->substream_lock, flags);

	if (copy_from_user(Afe_Block->pucVirtBufAddr + widx, src, size))
		return -EFAULT;

	spin_lock_irqsave(&pMemControl->substream_lock, flags);
	Afe_Block->u4DataRemained += size;
	Afe_Block->u4WriteIdx = (widx + size) % Afe_Block->u4BufferSize;
	spin_unlock_irqrestore(&pMemControl->substream_lock, flags);
	return 0;
}

static int mtk_pcm_carplay_copy(struct snd_pcm_substream *substream, int channel, snd_pcm_uframes_t pos,
			    void __user *dst, snd_pcm_uframes_t count)
{
	struct AFE_BLOCK_T *Afe_Block = &pMemControl->rBlock;
	const char __user *data_w_ptr = (const char __user *)dst;
	unsigned long flags;
	int copy_size, free_size;
	uint32_t widx, size_1, size_2;

	if (Afe_Block->u4BufferSize == 0)
		return 0;

	count = audio_frame_to_bytes(substream, count);

	spin_lock_irqsave(&pMemControl->substream_lock, flags);
	free_size = Afe_Block->u4BufferSize - Afe_Block->u4DataRemained;
	widx = Afe_Block->u4WriteIdx;
	spin_unlock_irqrestore(&pMemControl->substream_lock, flags);

	copy_size = free_size;
	if (count <= free_size)
		copy_size = free_size < 0 ? 0 : count;
	copy_size = align64bytesize(copy_size);
	if (copy_size == 0)
		return 0;

	if (!access_ok(VERIFY_READ, data_w_ptr, copy_size))
		return -EFAULT;

	if (widx + copy_size < Afe_Block->u4BufferSize)
		return mtk_pcm_carplay_copy_part(Afe_Block, data_w_ptr, copy_size);

	size_1 = align64bytesize(Afe_Block->u4BufferSize - widx);
	size_2 = align64bytesize(copy_size - size_1);
	if (mtk_pcm_carplay_copy_part(Afe_Block, data_w_ptr, size_1))
		return -EFAULT;
	return mtk_pcm_carplay_copy_part(Afe_Block, data_w_ptr + size_1, size_2);
}

static int mtk_pcm_carplay_silence(struct snd_pcm_substream *substream, int channel, snd_pcm_uframes_t pos,
			       snd_pcm_uframes_t count)
{
	return 0;
}

static void *dummy_page[2];

static struct page *mtk_pcm_carplay_page(struct snd_pcm_substream *substream, unsigned long offset)
{
	return virt_to_page(dummy_page[substream->stream]);	/* the same page */
}

static struct snd_pcm_ops mtk_carplay_ops = {
	.open = mtk_pcm_carplay_open,
	.close = mtk_soc_pcm_carplay_close,
	.ioctl = snd_pcm_lib_ioctl,
	.hw_params = mtk_pcm_carplay_params,
	.hw_free = mtk_pcm_carplay_hw_free,
	.prepare = mtk_pcm_carplay_prepare,
	.trigger = mtk_pcm_carplay_trigger,
	.pointer = mtk_pcm_carplay_pointer,
	.copy = mtk_pcm_carplay_copy,
	.silence = mtk_pcm_carplay_silence,
	.page = mtk_pcm_carplay_page,
};

static int mtk_asoc_pcm_carplay_new(struct snd_soc_pcm_runtime *rtd)
{
	return 0;
}

static int mtk_asoc_carplay_probe(struct snd_soc_platform *platform)
{
	/* the DL2 buffer: allocated once, by whichever of the DL2 / CarPlay platforms probes first */
	afe_allocate_mem_buffer(platform->dev, Soc_Aud_Digital_Block_MEM_DL2, Dl2_MAX_BUFFER_SIZE);
	Carplay_Playback_dma_buf = afe_get_mem_buffer(Soc_Aud_Digital_Block_MEM_DL2);
	return snd_soc_add_platform_controls(platform, Audio_snd_carplay_controls,
					     ARRAY_SIZE(Audio_snd_carplay_controls));
}

static struct snd_soc_platform_driver mtk_soc_carplay_platform = {
	.ops = &mtk_carplay_ops,
	.pcm_new = mtk_asoc_pcm_carplay_new,
	.probe = mtk_asoc_carplay_probe,
};

static int mtk_soc_carplay_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct mt_pcm_carplay_priv *priv;

	pdev->dev.coherent_dma_mask = DMA_BIT_MASK(32);
	if (!pdev->dev.dma_mask)
		pdev->dev.dma_mask = &pdev->dev.coherent_dma_mask;

	if (pdev->dev.of_node)
		dev_set_name(&pdev->dev, "%s", MT_SOC_CARPLAY_PCM);

	priv = devm_kzalloc(dev, sizeof(struct mt_pcm_carplay_priv), GFP_KERNEL);
	if (unlikely(!priv))
		return -ENOMEM;
	dev_set_drvdata(dev, priv);

	return snd_soc_register_platform(&pdev->dev, &mtk_soc_carplay_platform);
}

static int mtk_soc_carplay_remove(struct platform_device *pdev)
{
	snd_soc_unregister_platform(&pdev->dev);
	return 0;
}

#ifdef CONFIG_OF
static const struct of_device_id mt_soc_pcm_carplay_of_ids[] = {
	{.compatible = "mediatek," MT_SOC_CARPLAY_PCM,},
	{}
};
MODULE_DEVICE_TABLE(of, mt_soc_pcm_carplay_of_ids);
#endif

static struct platform_driver mtk_carplay_driver = {
	.driver = {
		   .name = MT_SOC_CARPLAY_PCM,
		   .owner = THIS_MODULE,
#ifdef CONFIG_OF
		   .of_match_table = mt_soc_pcm_carplay_of_ids,
#endif
		   },
	.probe = mtk_soc_carplay_probe,
	.remove = mtk_soc_carplay_remove,
};

module_platform_driver(mtk_carplay_driver);

MODULE_DESCRIPTION("AFE PCM CarPlay voice call platform driver");
MODULE_LICENSE("GPL");
