/* #pragma ident "@(#)libedt_timing.h	1.5 08/08/08 EDT" */

/* Copyright (c) 2007 by Engineering Design Team, Inc. */

#ifndef INCLUDE_libedt_timing_h
#define INCLUDE_libedt_timing_h
//
// Timing register offsets:
// 	Time Dist. Board:	0x60 (default)
// 	MSDV:			0xa4
// 	Net10G:			0xac
// 	SRXL-2:			0x5c

#include "edtinc.h"
#include "hss_driver/linux/EDTpcd/pcd/edtreg.h"
#include "hss_driver/linux/EDTpcd/pcd/edt_bitload.h"
#include "hss_driver/linux/EDTpcd/pcd/edt_types.h"
#include "hss_driver/linux/EDTpcd/pcd/edt_vco.h"
#include "hss_driver/linux/EDTpcd/pcd/edt_ocm.h"
#include "hss_driver/linux/EDTpcd/pcd/edt_optstring.h"
#include "hss_driver/linux/EDTpcd/pcd/edtdef.h"

/* SPI register definitions */
#define SPI_DATA	0x01010060
#define SPI_STAT_CTRL	0x01010061
#define SPI_STROBE	0x01010062


/* SPI STATUS register bit definitions */
#define SPI_MASTER	0x80
#define FIFO_OUT_EMPTY	0x08
#define FIFO_OUT_FULL	0x04
#define FIFO_IN_EMPTY	0x02
#define FIFO_IN_OV	0x01
#define FIFO_RESET	0x01

// SPI input datapath.
//
#define ACK			0x90
#define NAK			0xA0
// Packet based commands:
#define SPI_PKT_START			0x82	// Start of packet byte.
#define SPI_PACKET_LOOP		0	// Send packet to msp430 which loops it back to FPGA host.  No ACK/NAK response.
#define SPI_TIMECODE_EN		1	// Enable (1) or disable (0) 1 Hz timestamp to FPGA host.  ACK/NAK response.
#define SPI_CLK_SELECT		2	// Select internal (0) or external (1) msp430 clock source and clock rate.  ACK/NAK response.
#define SPI_TIMECODE_PKT	3	// 4-8 bytes of data containing timecode LSByte first.

EDTAPI EdtDev * edt_spi_open(char *edt_interface, int unit, u_int spi_reg_base);  /* edt_interface is "pcd" or "pdv" or "pe53b", etc. */
EDTAPI u_char edt_spi_get_byte(EdtDev *edt_p);
EDTAPI u_char edt_spi_put_byte(EdtDev *edt_p, u_char ch);
EDTAPI u_char edt_spi_get_stat(EdtDev *edt_p);
EDTAPI void   edt_spi_flush_fifo(EdtDev *edt_p);
EDTAPI void   edt_spi_display_time(EdtDev *edt_p, int loops);
EDTAPI char  *edt_spi_putstr(EdtDev *edt_p, char *str);
EDTAPI int    edt_spi_invoke_flash_loader(EdtDev *edt_p);
EDTAPI u_int  edt_spi_reg_read(EdtDev *edt_p, u_int desc);
EDTAPI void   edt_spi_reg_write(EdtDev *edt_p, u_int desc, u_int val);
EDTAPI u_char edt_crc16_lowbyte(u_char *buf, int len);
EDTAPI u_char edt_crc16_highbyte(u_char *buf, int len);
#endif /* INCLUDE_libedt_h */
