#ifndef AUDDRV_BTCVSD_H
#define AUDDRV_BTCVSD_H

#include <linux/types.h>
#include "AudioBTCVSDDef.h"

#undef DEBUG_AUDDRV
#ifdef DEBUG_AUDDRV
#define PRINTK_AUDDRV(format, args...) pr_debug(format, ##args)
#else
#define PRINTK_AUDDRV(format, args...)
#endif

#define _IRQS_H_NOT_SUPPORT

/*****************************************************************************
 *                     C O M P I L E R   F L A G S
 *****************************************************************************/


/*****************************************************************************
 *                E X T E R N A L   R E F E R E N C E S
 *****************************************************************************/


/*****************************************************************************
 *                         D A T A   T Y P E S
 *****************************************************************************/
typedef	uint8_t kal_uint8;
typedef	int8_t kal_int8;
typedef uint16_t kal_uint16;
typedef	uint32_t kal_uint32;
typedef	int32_t kal_int32;
typedef	uint64_t kal_uint64;
typedef	int64_t kal_int64;
typedef bool kal_bool;

typedef enum {
	BT_SCO_TXSTATE_IDLE = 0x0,
	BT_SCO_TXSTATE_INIT,
	BT_SCO_TXSTATE_READY,
	BT_SCO_TXSTATE_RUNNING,
	BT_SCO_TXSTATE_ENDING,
	BT_SCO_RXSTATE_IDLE = 0x10,
	BT_SCO_RXSTATE_INIT,
	BT_SCO_RXSTATE_READY,
	BT_SCO_RXSTATE_RUNNING,
	BT_SCO_RXSTATE_ENDING,
	BT_SCO_TXSTATE_DIRECT_LOOPBACK
} CVSD_STATE;

typedef enum {
	BT_SCO_DIRECT_BT2ARM,
	BT_SCO_DIRECT_ARM2BT
} BT_SCO_DIRECT;


typedef enum {
	BT_SCO_CVSD_30 = 0,
	BT_SCO_CVSD_60 = 1,
	BT_SCO_CVSD_90 = 2,
	BT_SCO_CVSD_120 = 3,
	BT_SCO_CVSD_10 = 4,
	BT_SCO_CVSD_20 = 5,
	BT_SCO_CVSD_MAX = 6
} BT_SCO_PACKET_LEN;


typedef struct {
	dma_addr_t pucTXPhysBufAddr;
	dma_addr_t pucRXPhysBufAddr;
	kal_uint8 *pucTXVirtBufAddr;
	kal_uint8 *pucRXVirtBufAddr;
	kal_int32 u4TXBufferSize;
	kal_int32 u4RXBufferSize;
} CVSD_MEMBLOCK_T;


typedef struct {
	kal_uint8 PacketBuf[SCO_RX_PACKER_BUF_NUM][SCO_RX_PLC_SIZE + BTSCO_CVSD_PACKET_VALID_SIZE];
	kal_bool PacketValid[SCO_RX_PACKER_BUF_NUM];
	int iPacket_w;
	int iPacket_r;
	kal_uint8 TempPacketBuf[BT_SCO_PACKET_180];
	kal_bool fOverflow;
	kal_uint32 u4BufferSize;	/*RX packetbuf size*/
} BT_SCO_RX_T;


typedef struct {
	kal_uint8 PacketBuf[SCO_TX_PACKER_BUF_NUM][SCO_TX_ENCODE_SIZE];
	kal_int32 iPacket_w;
	kal_int32 iPacket_r;
	kal_uint8 TempPacketBuf[BT_SCO_PACKET_180];
	kal_bool fUnderflow;
	kal_uint32 u4BufferSize;	/*TX packetbuf size*/
} BT_SCO_TX_T;

static CVSD_MEMBLOCK_T BT_CVSD_Mem;

/*
 * LibreHU: the definitions of this header are static: AudDrv_BTCVSD.c is the only file that includes it, and
 * the global infra_base clashed with the one of drivers/i2c/busses/i2c-mtk.c at link time (r62).
 */

/* LibreHU: GET_BTCVSD_RX/TX_TIME_BUFFER_INFO ioctls of AudDrv_BTCVSD.c, same layout as the mt6580 / mt6570 headers */
struct time_buffer_info {
	unsigned long long uDataCountEquiTime;
	unsigned long long uTimestampUS;
};

/* here is temp address for ioremap BT hardware register */
static void *BTSYS_PKV_BASE_ADDRESS = 0;
static void *BTSYS_SRAM_BANK2_BASE_ADDRESS = 0;
/* used only by the non-DT path of AudDrv_BTCVSD.c */
static void __maybe_unused *AUDIO_INFRA_BASE_VIRTUAL;

#ifdef CONFIG_OF
static unsigned long btsys_pkv_physical_base = 0;
static unsigned long btsys_sram_bank2_physical_base = 0;
static unsigned long infra_base = 0;
/* INFRA_MISC address=AUDIO_INFRA_BASE_PHYSICAL + INFRA_MISC_OFFSET */
static unsigned long infra_misc_offset = 0;
/* bit 11 of INFRA_MISC */
static unsigned long conn_bt_cvsd_mask = 0;
/* BTSYS_PKV_BASE_ADDRESS+cvsd_mcu_read_offset */
static unsigned long cvsd_mcu_read_offset = 0;
/* BTSYS_PKV_BASE_ADDRESS+cvsd_mcu_write_offset */
static unsigned long cvsd_mcu_write_offset = 0;
/* BTSYS_PKV_BASE_ADDRESS+cvsd_packet_indicator */
static unsigned long cvsd_packet_indicator = 0;
#else
#define AUDIO_BTSYS_PKV_PHYSICAL_BASE  (0x18000000)
#define AUDIO_BTSYS_SRAM_BANK2_PHYSICAL_BASE  (0x18080000)
#define AUDIO_INFRA_BASE_PHYSICAL (0x10001000)
/* INFRA_MISC address=AUDIO_INFRA_BASE_PHYSICAL + INFRA_MISC_OFFSET */
#define INFRA_MISC_OFFSET (0x0F00)
/* bit 11 of INFRA_MISC */
#define conn_bt_cvsd_mask (0x800)
#define CVSD_MCU_READ_OFFSET (0xFD0)
#define CVSD_MCU_WRITE_OFFSET (0xFD4)
#define CVSD_PACKET_INDICATOR (0xFD8)
#endif
#define AP_BT_CVSD_IRQ_LINE (218)
static u32 btcvsd_irq_number = AP_BT_CVSD_IRQ_LINE;

#endif
