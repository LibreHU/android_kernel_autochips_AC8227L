/* SPDX-License-Identifier: GPL-2.0 */
/*
 * TP9950 / TP9951 (Techpoint) analog HD camera decoder: constants shared by the driver.
 */
#ifndef _TP9950_YUV_SENSOR_H
#define _TP9950_YUV_SENSOR_H

/* 8-bit I2C write address (7-bit 0x45), as used by the stock driver */
#define TP9950_WRITE_ID		0x8A

/* chip ID = reg 0xFE << 8 | reg 0xFF */
#define TP9950_CHIP_ID		0x2850
#define TP9951_CHIP_ID		0x2860

/* source formats (stock driver numbering) */
enum tp9950_fmt {
	TP_FMT_NTSC = 0,
	TP_FMT_PAL = 1,
	TP_FMT_720P25 = 2,
	TP_FMT_720P30 = 3,
	TP_FMT_1080P25 = 4,
	TP_FMT_1080P30 = 5,
	/* 6..10: only chosen by the MetaZone camera setting (TP9951) */
	TP_FMT_NONE = 11,	/* no video detected */
};

/* MetaZone index of the Jancar "camera format" setting, read by the stock driver */
#define TP9950_METAZONE_CAM_FMT	0x101e2
#define TP9950_METAZONE_AUTO	0xff

#endif
