// SPDX-License-Identifier: GPL-2.0
/*
 * TP9950 / TP9951 (Techpoint) analog HD camera decoder, rear camera of Jancar AC8227L head units.
 *
 * Rebuilt from the stock Jancar V1.1.80R6 kernel (driver tp9950_yuv, files tp9950_yuv_sensor.c and
 * TP9951_yuv_sensor.c): same chip detection, same I2C sequences (register tables in tp9950_regs.h, taken
 * by running the stock functions in an emulator), same format detection, same /proc files and the same
 * SensorGetSignalStatus hook (ioctl KDIMGSENSORIOC_X_GET_SIGNAL_STATUS). The stock function names are
 * kept so the code can be compared with the stock disassembly.
 *
 * Differences with the stock driver:
 * - the MetaZone camera format setting (index 0x101e2) is a module parameter, tp9950_cam_fmt;
 * - the SD (NTSC / PAL) detection gives up after 50 tries instead of looping forever;
 * - Backcar_Display_effect copies only the bytes written (stock: always 25) and bounds the command.
 */
#include <linux/videodev2.h>
#include <linux/i2c.h>
#include <linux/platform_device.h>
#include <linux/delay.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/fs.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/proc_fs.h>
#include <linux/string.h>
#include <linux/types.h>

#include "kd_camera_typedef.h"
#include "kd_camera_hw.h"
#include "kd_imgsensor.h"
#include "kd_imgsensor_define.h"
#include "kd_imgsensor_errcode.h"
#include "kd_camera_feature.h"
#include "tp9950_yuv_sensor.h"
#include "tp9950_regs.h"

#define PFX "[TP9950] "
#define LOG_INF(fmt, args...)	pr_info(PFX "%s: " fmt, __func__, ##args)
#define LOG_ERR(fmt, args...)	pr_err(PFX "%s: " fmt, __func__, ##args)

/* tries of the SD standard read (stock: no limit) */
#define TP_SD_TRIES		50

extern int iReadRegI2C(u8 *a_pSendData, u16 a_sizeSendData, u8 *a_pRecvData, u16 a_sizeRecvData,
		       u16 i2cId);
extern int iWriteRegI2C(u8 *a_pSendData, u16 a_sizeSendData, u16 i2cId);

/*
 * Value of the stock MetaZone camera setting (index 0x101e2): 0xff = detect the format (default),
 * otherwise a fixed format: 0 720p25, 1 1080p25, 2 720p30, 3 1080p30, 4..7 other TP9951 formats.
 */
static int tp9950_cam_fmt = TP9950_METAZONE_AUTO;
module_param(tp9950_cam_fmt, int, 0644);
MODULE_PARM_DESC(tp9950_cam_fmt, "camera format (stock MetaZone 0x101e2): 255 = auto detect");

static int input_source_width = 1280;
static int input_source_height = 720;
static int source_format = TP_FMT_NONE;
/* -1 = closed, 1 = HD signal, 0 = SD or no signal: read by /proc/camera_resolution */
static int camera_resolution;
static MSDK_SENSOR_CONFIG_STRUCT TP9950SensorConfigData;
static UINT32 TP9950_isp_master_clock;

static u8 TP9950_read_reg(u8 reg)
{
	u8 val = 0;

	iReadRegI2C(&reg, 1, &val, 1, TP9950_WRITE_ID);
	return val;
}

static void TP9950_write_reg(u8 reg, u8 val)
{
	u8 buf[2] = { reg, val };

	iWriteRegI2C(buf, 2, TP9950_WRITE_ID);
}

static void tp_write_table(const u8 *t, unsigned int n)
{
	unsigned int i;

	for (i = 0; i + 1 < n; i += 2)
		TP9950_write_reg(t[i], t[i + 1]);
}

static int tp_metazone_cam_fmt(void)
{
	return tp9950_cam_fmt;
}

/* end of every TP9951 init: reset of the MIPI output */
static void tp9951_mipi_reset(void)
{
	u8 t;

	TP9950_write_reg(0x40, 0x00);
	t = TP9950_read_reg(0x06);
	TP9950_write_reg(0x06, t | 0x80);
	TP9950_write_reg(0x40, 0x08);
	t = TP9950_read_reg(0x10);
	TP9950_write_reg(0x10, t | 0x80);
	TP9950_write_reg(0x10, t);
	TP9950_write_reg(0x28, 0x02);
	TP9950_write_reg(0x28, 0x00);
	TP9950_write_reg(0x40, 0x00);
}

static void TP9951_720P_init(void)
{
	tp_write_table(tp9951_720p_init, ARRAY_SIZE(tp9951_720p_init));
	tp9951_mipi_reset();
}

static void TP9951_sensor_init(int fmt)
{
	const struct tp9951_fmt_regs *r;

	LOG_INF("source_format = %d\n", fmt);
	if (fmt < 0 || fmt > TP_FMT_NONE)
		fmt = TP_FMT_NONE;
	r = &tp9951_fmt_regs[fmt];
	tp_write_table(tp9951_common, ARRAY_SIZE(tp9951_common));
	if (r->dec)
		tp_write_table(r->dec, r->dec_len);
	tp_write_table(r->mipi, r->mipi_len);
	tp9951_mipi_reset();
}

static void TP9950_720p30_init(void)
{
	u8 t;

	tp_write_table(tp9950_720p30_init, ARRAY_SIZE(tp9950_720p30_init));
	t = TP9950_read_reg(0x26);
	TP9950_write_reg(0x26, t & 0xfe);
}

static void TP9950_Sensor_Init(int fmt)
{
	LOG_INF("source_format = %d\n", fmt);
	if (fmt >= 0 && fmt < ARRAY_SIZE(tp9950_fmt_regs) && tp9950_fmt_regs[fmt].regs)
		tp_write_table(tp9950_fmt_regs[fmt].regs, tp9950_fmt_regs[fmt].len);
}

/* video standard of the input (reg 0x03 bits 2:0), sets the output size and camera_resolution */
static int TP995x_Format_Detect(void)
{
	int retry = 3, sd_tries = TP_SD_TRIES, fmt;
	u8 v;

	for (;;) {
		TP9950_write_reg(0x40, 0x00);
		TP9950_read_reg(0x26);
		TP9950_write_reg(0x26, 0x00);
		v = TP9950_read_reg(0x03) & 0x07;
		switch (v) {
		case 0:		/* 720p60: no table for it */
			camera_resolution = 1;
			input_source_width = 1280;
			input_source_height = 720;
			return TP_FMT_NONE;
		case 1:		/* 720p50 */
		case 5:		/* 720p25 */
			camera_resolution = 1;
			input_source_width = 1280;
			input_source_height = 720;
			fmt = TP_FMT_720P25;
			break;
		case 2:		/* 1080p30 */
			camera_resolution = 1;
			input_source_width = 1920;
			input_source_height = 1080;
			fmt = TP_FMT_1080P30;
			break;
		case 3:		/* 1080p25 */
			camera_resolution = 1;
			input_source_width = 1920;
			input_source_height = 1080;
			fmt = TP_FMT_1080P25;
			break;
		case 4:		/* 720p30 */
			camera_resolution = 1;
			input_source_width = 1280;
			input_source_height = 720;
			fmt = TP_FMT_720P30;
			break;
		case 6:		/* SD: NTSC or PAL */
			camera_resolution = 0;
			TP9950_write_reg(0x2f, 0x09);
			v = TP9950_read_reg(0x04);
			if (v == 0x93) {
				input_source_width = 720;
				input_source_height = 238;
				fmt = TP_FMT_NTSC;
				break;
			}
			if (v == 0x94) {
				input_source_width = 720;
				input_source_height = 288;
				fmt = TP_FMT_PAL;
				break;
			}
			if (--sd_tries > 0)
				continue;
			LOG_ERR("SD standard not found (reg 0x04 = 0x%02x)\n", v);
			return TP_FMT_NONE;
		default:	/* 7: no signal */
			camera_resolution = 0;
			if (--retry > 0) {
				mdelay(100);
				continue;
			}
			input_source_width = 1280;
			input_source_height = 720;
			fmt = TP_FMT_720P30;
			break;
		}
		LOG_INF("format %d (%dx%d)\n", fmt, input_source_width, input_source_height);
		TP9950_read_reg(0x26);
		TP9950_write_reg(0x26, 0x01);
		return fmt;
	}
}

/* 2 = video locked, 1 = no lock */
static UINT32 TP9950_Hvlock_Detect(void)
{
	UINT32 status;
	u8 r;

	TP9950_write_reg(0x40, 0x00);
	r = TP9950_read_reg(0x01);
	status = ((r & 0x88) == 0x08) ? 2 : 1;
	mdelay(10);
	return status;
}

static UINT32 TP9950GetSignalStatus(void)
{
	return TP9950_Hvlock_Detect();
}

static UINT32 TP9950GetSensorID(UINT32 *sensorID)
{
	int retry = 3;

	do {
		*sensorID = TP9950_read_reg(0xfe) << 8;
		*sensorID |= TP9950_read_reg(0xff);
		if (*sensorID == TP9950_CHIP_ID || *sensorID == TP9951_CHIP_ID) {
			LOG_INF("sensor id 0x%x\n", *sensorID);
			return ERROR_NONE;
		}
	} while (--retry > 0);
	*sensorID = 0xFFFFFFFF;
	return ERROR_SENSOR_CONNECT_FAIL;
}

/* TP9951 fixed format from the MetaZone setting */
static int tp9951_metazone_fmt(int mz)
{
	switch (mz) {
	case 2: return 3;
	case 1: return 4;
	case 3: return 5;
	case 4: return 6;
	case 5: return 7;
	case 6: return 8;
	case 7: return 9;
	default: return 2;
	}
}

static UINT32 TP9950Open(void)
{
	UINT32 id = 0;
	int i, mz, fmt;

	LOG_INF("enter\n");
	camera_resolution = -1;
	/* the stock driver reads the ID 3 times and stops at the first bad one */
	for (i = 0; i < 3; i++) {
		TP9950GetSensorID(&id);
		if (id != TP9950_CHIP_ID && id != TP9951_CHIP_ID) {
			LOG_ERR("Read Sensor ID Fail\n");
			return ERROR_SENSOR_CONNECT_FAIL;
		}
	}
	mz = tp_metazone_cam_fmt();
	mdelay(20);
	if (id == TP9951_CHIP_ID) {
		TP9951_720P_init();
		if (mz == TP9950_METAZONE_AUTO) {
			fmt = TP995x_Format_Detect();
			source_format = fmt;
			if (fmt == TP_FMT_NONE)
				goto out;
		} else {
			i = TP9950_read_reg(0x03) & 0x07;	/* only logged, as in the stock driver */
			LOG_INF("reg 0x03 = 0x%x\n", i);
			fmt = tp9951_metazone_fmt(tp_metazone_cam_fmt());
			LOG_INF("MetaZone format %d\n", fmt);
			source_format = fmt;
		}
		TP9951_sensor_init(fmt);
	} else {
		TP9950_720p30_init();
		mdelay(100);
		fmt = TP995x_Format_Detect();
		source_format = fmt;
		if (fmt != TP_FMT_NONE) {
			TP9950_Sensor_Init(fmt);
			TP9950_Hvlock_Detect();
		}
		TP9950_write_reg(0x40, 0x08);
		TP9950_write_reg(0x23, 0x02);
		TP9950_write_reg(0x23, 0x00);
		TP9950_write_reg(0x40, 0x00);
	}
out:
	LOG_INF("leave\n");
	return ERROR_NONE;
}

static UINT32 TP9950Close(void)
{
	LOG_INF("\n");
	camera_resolution = -1;
	return ERROR_NONE;
}

static UINT32 TP9950GetResolution(MSDK_SENSOR_RESOLUTION_INFO_STRUCT *pSensorResolution)
{
	pSensorResolution->SensorPreviewWidth = input_source_width;
	pSensorResolution->SensorPreviewHeight = input_source_height;
	pSensorResolution->SensorFullWidth = input_source_width;
	pSensorResolution->SensorFullHeight = input_source_height;
	pSensorResolution->SensorVideoWidth = input_source_width;
	pSensorResolution->SensorVideoHeight = input_source_height;
	return ERROR_NONE;
}

static UINT32 TP9950GetInfo(MSDK_SCENARIO_ID_ENUM ScenarioId, MSDK_SENSOR_INFO_STRUCT *pSensorInfo,
			    MSDK_SENSOR_CONFIG_STRUCT *pSensorConfigData)
{
	pSensorInfo->SensorPreviewResolutionX = input_source_width;
	pSensorInfo->SensorPreviewResolutionY = input_source_height;
	pSensorInfo->SensorFullResolutionX = input_source_width;
	pSensorInfo->SensorFullResolutionY = input_source_height;
	pSensorInfo->SensorClockFreq = 24;
	pSensorInfo->SensorCameraPreviewFrameRate = 30;
	pSensorInfo->SensorVideoFrameRate = 30;
	pSensorInfo->SensorStillCaptureFrameRate = 10;
	pSensorInfo->SensorWebCamCaptureFrameRate = 15;
	pSensorInfo->SensorClockPolarity = 1;		/* SENSOR_CLOCK_POLARITY_LOW */
	pSensorInfo->SensorClockFallingPolarity = 1;
	pSensorInfo->SensorHsyncPolarity = 1;
	pSensorInfo->SensorVsyncPolarity = 1;
	pSensorInfo->SensorInterruptDelayLines = 1;
	pSensorInfo->SensorResetActiveHigh = 0;
	pSensorInfo->SensorResetDelayCount = 1;
	pSensorInfo->SensroInterfaceType = 1;		/* SENSOR_INTERFACE_TYPE_MIPI */
	pSensorInfo->SensorOutputDataFormat = 4;	/* SENSOR_OUTPUT_FORMAT_UYVY */
	pSensorInfo->SensorMIPILaneNumber = 1;		/* SENSOR_MIPI_2_LANE */
	pSensorInfo->CaptureDelayFrame = 5;
	pSensorInfo->PreviewDelayFrame = 10;
	pSensorInfo->VideoDelayFrame = 5;
	pSensorInfo->YUVAwbDelayFrame = 0;
	pSensorInfo->YUVEffectDelayFrame = 0;
	pSensorInfo->SensorDrivingCurrent = 2;		/* ISP_DRIVING_6MA */
	pSensorInfo->SensorMasterClockSwitch = 0;
	pSensorInfo->AESensorGainDelayFrame = 0;
	pSensorInfo->AEISPGainDelayFrame = 0;
	pSensorInfo->MIPIsensorType = 0;		/* MIPI_OPHY_NCSI2 */
	pSensorInfo->SettleDelayMode = 1;		/* MIPI_SETTLEDELAY_MANUAL */
	switch (ScenarioId) {
	case MSDK_SCENARIO_ID_CAMERA_PREVIEW:
	case MSDK_SCENARIO_ID_VIDEO_PREVIEW:
		pSensorInfo->SensorGrabStartX = 0;
		pSensorInfo->SensorGrabStartY = 0;
		break;
	default:
		pSensorInfo->SensorGrabStartX = 2;
		pSensorInfo->SensorGrabStartY = 2;
		break;
	}
	pSensorInfo->SensorClockRisingCount = 0;
	pSensorInfo->SensorClockFallingCount = 2;
	pSensorInfo->SensorClockDividCount = 3;
	pSensorInfo->SensorPixelClockCount = 3;
	pSensorInfo->SensorDataLatchCount = 2;
	memcpy(pSensorConfigData, &TP9950SensorConfigData, sizeof(MSDK_SENSOR_CONFIG_STRUCT));
	return ERROR_NONE;
}

static UINT32 TP9950Preview(MSDK_SENSOR_EXPOSURE_WINDOW_STRUCT *pImageWindow,
			    MSDK_SENSOR_CONFIG_STRUCT *pSensorConfigData)
{
	pImageWindow->GrabStartX = 0;
	pImageWindow->GrabStartY = 0;
	pImageWindow->ExposureWindowWidth = input_source_width;
	pImageWindow->ExposureWindowHeight = input_source_height;
	memcpy(&TP9950SensorConfigData, pSensorConfigData, sizeof(MSDK_SENSOR_CONFIG_STRUCT));
	return ERROR_NONE;
}

static UINT32 TP9950Capture(MSDK_SENSOR_EXPOSURE_WINDOW_STRUCT *pImageWindow,
			    MSDK_SENSOR_CONFIG_STRUCT *pSensorConfigData)
{
	return TP9950Preview(pImageWindow, pSensorConfigData);
}

static UINT32 TP9950Control(MSDK_SCENARIO_ID_ENUM ScenarioId, MSDK_SENSOR_EXPOSURE_WINDOW_STRUCT *pImageWindow,
			    MSDK_SENSOR_CONFIG_STRUCT *pSensorConfigData)
{
	switch (ScenarioId) {
	case MSDK_SCENARIO_ID_CAMERA_PREVIEW:
	case MSDK_SCENARIO_ID_VIDEO_PREVIEW:
		TP9950Preview(pImageWindow, pSensorConfigData);
		break;
	case MSDK_SCENARIO_ID_CAMERA_CAPTURE_JPEG:
		TP9950Capture(pImageWindow, pSensorConfigData);
		break;
	default:
		break;
	}
	return ERROR_NONE;
}

static UINT32 TP9950FeatureControl(MSDK_SENSOR_FEATURE_ENUM FeatureId, UINT8 *pFeaturePara,
				   UINT32 *pFeatureParaLen)
{
	UINT16 *pFeatureReturnPara16 = (UINT16 *)pFeaturePara;
	UINT32 *pFeatureReturnPara32 = (UINT32 *)pFeaturePara;
	MSDK_SENSOR_REG_INFO_STRUCT *pSensorRegData = (MSDK_SENSOR_REG_INFO_STRUCT *)pFeaturePara;

	switch (FeatureId) {
	case SENSOR_FEATURE_GET_RESOLUTION:
	case SENSOR_FEATURE_GET_PERIOD:
		pFeatureReturnPara16[0] = input_source_width;
		pFeatureReturnPara16[1] = input_source_height;
		*pFeatureParaLen = 4;
		break;
	case SENSOR_FEATURE_GET_PIXEL_CLOCK_FREQ:
		*pFeatureReturnPara32 = 648000000;
		*pFeatureParaLen = 4;
		break;
	case SENSOR_FEATURE_SET_ISP_MASTER_CLOCK_FREQ:
		TP9950_isp_master_clock = *pFeatureReturnPara32;
		break;
	case SENSOR_FEATURE_SET_REGISTER:
		TP9950_write_reg(pSensorRegData->RegAddr, pSensorRegData->RegData);
		break;
	case SENSOR_FEATURE_GET_REGISTER:
		pSensorRegData->RegData = TP9950_read_reg(pSensorRegData->RegAddr);
		break;
	case SENSOR_FEATURE_SET_CCT_REGISTER:
	case SENSOR_FEATURE_GET_CCT_REGISTER:
	case SENSOR_FEATURE_SET_ENG_REGISTER:
	case SENSOR_FEATURE_GET_ENG_REGISTER:
	case SENSOR_FEATURE_GET_REGISTER_DEFAULT:
	case SENSOR_FEATURE_CAMERA_PARA_TO_SENSOR:
	case SENSOR_FEATURE_SENSOR_TO_CAMERA_PARA:
	case SENSOR_FEATURE_GET_GROUP_COUNT:
		*pFeatureReturnPara32 = 0;
		*pFeatureParaLen = 4;
		break;
	case SENSOR_FEATURE_GET_CONFIG_PARA:
		memcpy(pFeaturePara, &TP9950SensorConfigData, sizeof(MSDK_SENSOR_CONFIG_STRUCT));
		*pFeatureParaLen = sizeof(MSDK_SENSOR_CONFIG_STRUCT);
		break;
	case SENSOR_FEATURE_GET_LENS_DRIVER_ID:
		*pFeatureReturnPara32 = 0xFFFFFFFF;	/* no lens */
		*pFeatureParaLen = 4;
		break;
	case SENSOR_FEATURE_CHECK_SENSOR_ID:
		TP9950GetSensorID(pFeatureReturnPara32);
		break;
	case SENSOR_FEATURE_GET_DELAY_INFO:
		LOG_INF("SENSOR_FEATURE_GET_DELAY_INFO\n");
		break;
	default:
		break;
	}
	return ERROR_NONE;
}

static SENSOR_FUNCTION_STRUCT SensorFuncTP9950 = {
	.SensorOpen = TP9950Open,
	.SensorGetInfo = TP9950GetInfo,
	.SensorGetResolution = TP9950GetResolution,
	.SensorFeatureControl = TP9950FeatureControl,
	.SensorControl = TP9950Control,
	.SensorClose = TP9950Close,
	.SensorGetSignalStatus = TP9950GetSignalStatus,
};

/*
 * /proc/Backcar_Display_effect: picture settings of the stock reverse camera app.
 * write "bri N" (0..127), "con N" (0..127), "hue N" (0..255) or "uvg N" (0..127, saturation);
 * read: "bri_con_hue_uvg\n" as 3 digit numbers.
 */
static ssize_t Backcar_Display_effect_write_proc(struct file *file, const char __user *buffer, size_t count,
						 loff_t *ppos)
{
	char buf[41], cmd[8];
	int val;
	u8 reg;
	unsigned int max;

	if (count > 40) {
		LOG_ERR("size not match\n");
		return -EFAULT;
	}
	if (copy_from_user(buf, buffer, count)) {
		LOG_ERR("copy_from_user failed\n");
		return -EFAULT;
	}
	buf[count] = '\0';
	if (sscanf(buf, "%7s %d", cmd, &val) != 2)
		return -EINVAL;
	if (!strcmp(cmd, "bri")) {
		reg = 0x10;
		max = 127;
	} else if (!strcmp(cmd, "con")) {
		reg = 0x11;
		max = 127;
	} else if (!strcmp(cmd, "hue")) {
		reg = 0x13;
		max = 255;
	} else if (!strcmp(cmd, "uvg")) {
		reg = 0x12;
		max = 127;
	} else {
		return count;
	}
	if ((unsigned int)val <= max) {
		TP9950_write_reg(0x40, 0x00);
		TP9950_write_reg(reg, val);
	}
	return count;
}

static ssize_t Backcar_Display_effect_read_proc(struct file *file, char __user *buffer, size_t count,
						loff_t *ppos)
{
	char buf[32];
	int len;
	u8 bri, con, hue, uvg;

	TP9950_write_reg(0x40, 0x00);
	bri = TP9950_read_reg(0x10);
	con = TP9950_read_reg(0x11);
	hue = TP9950_read_reg(0x13);
	uvg = TP9950_read_reg(0x12);
	len = snprintf(buf, sizeof(buf), "%03d_%03d_%03d_%03d\n", bri, con, hue, uvg);
	return simple_read_from_buffer(buffer, count, ppos, buf, len);
}

static const struct file_operations Backcar_Display_effect_proc_fops = {
	.owner = THIS_MODULE,
	.read = Backcar_Display_effect_read_proc,
	.write = Backcar_Display_effect_write_proc,
};

/* /proc/camera_resolution: -1 closed, 1 HD signal, 0 SD or no signal */
static ssize_t resolution_read_proc(struct file *file, char __user *buffer, size_t count, loff_t *ppos)
{
	char buf[16];
	int len;

	len = snprintf(buf, sizeof(buf), "%d\n", camera_resolution);
	return simple_read_from_buffer(buffer, count, ppos, buf, len);
}

static const struct file_operations resolution_level_proc_fops = {
	.owner = THIS_MODULE,
	.read = resolution_read_proc,
};

UINT32 TP9950_YUV_SensorInit(PSENSOR_FUNCTION_STRUCT *pfFunc)
{
	static struct proc_dir_entry *Backcar_Display_effect_proc;
	static struct proc_dir_entry *camera_resolution_level_proc;
	int mz = tp_metazone_cam_fmt();

	if (mz == 1 || mz == 3 || mz == 6 || mz == 7) {
		input_source_width = 1920;
		input_source_height = 1080;
	} else if (mz != TP9950_METAZONE_AUTO) {
		input_source_width = 1280;
		input_source_height = 720;
	}
	if (pfFunc != NULL)
		*pfFunc = &SensorFuncTP9950;
	/* mode 0666 as in the stock kernel: written by the stock camera app */
	if (!Backcar_Display_effect_proc)
		Backcar_Display_effect_proc = proc_create("Backcar_Display_effect", 0666, NULL,
							  &Backcar_Display_effect_proc_fops);
	if (!camera_resolution_level_proc)
		camera_resolution_level_proc = proc_create("camera_resolution", 0666, NULL,
							   &resolution_level_proc_fops);
	return ERROR_NONE;
}
