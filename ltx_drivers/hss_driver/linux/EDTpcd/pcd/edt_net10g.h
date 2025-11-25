

#ifndef EDT_NET10G_REGS_H
#define EDT_NET10G_REGS_H

#include "edt_si5326.h"
#include "edtinc.h"
#include "edtreg.h"
#include "edt_bitload.h"
#include "edt_types.h"
#include "edt_vco.h"
#include "edt_ocm.h"
#include "edt_optstring.h"
#include "edtdef.h"
#include "edt_si570.h"

#define	NET10G_CONSTANT		0x11	/* fixed pattern in OCM_X_CONST register */
/*
 PRBS generator/checkers on Mzin board 
 */
#define	NET10G_MNCHK_EN		0x02010074
#define NET10G_MN_2P7G_IN	0x0001
#define NET10G_MN_10G_IN	0x0002
/* enable generators to mezzanine */
#define NET10G_MN_2P7G_OUT	0x0004
#define NET10G_MN_10G_OUT	0x0008
/* enable flag to read mezz data to main */
#define NET10G_MN_2P7G_FLAG	0x0100
#define NET10G_MN_10G_FLAG	0x0200

#define	NET10G_MNCHK_INV	0x02010076
#define	NET10G_MNCHK_SYNC	0x02010078
#define	NET10G_MNCHK_ERROR	0x0201007A
/*
 * NET10g register definitions
 */
/*
#define	OC192_REF_CLOCK		0x0101002F
#define	OC192_XCVR_COM_PORT	0x01010031
#define	OC192_LIU_MDIO_BUS	0x01010033
*/
#define	NET10G_XCVR_CTL_STAT	0x01010032
#define	NET10G_XFP_PON		0x04
#define NET10G_XFP_XMIT_ON	0x01

#define	NET10G_CH1_ENABLE	0x01010034
#define	NET10G_AMCC_ENABLE	0x01
#define	NET10G_TX_DCM_ENABLE	0x02
#define	NET10G_V5_MEZ_DCM_ENABLE	0x04
#define	NET10G_MEM_ENABLE	0x08
#define	NET10G_RX_DCM_ENABLE	0x10
#define	NET10G_V5_MEZ_DCM_STAT	0x20
#define NET10G_AMCC_TX_CLKLOCK	0x40
#define NET10G_AMCC_RX_CLKLOCK	0x80

#define	NET10G_CH1_LIU_STAT	0x01010035
#define	NET10G_AMCC_RX_RDY	0x01
#define	NET10G_AMCC_TX_LOCK	0x02
#define	NET10G_AMCC_ALARM	0x04
#define	NET10G_FRAMING		0x01010037
#define	NET10G_OUTPUT_DATA_SEL	0x0101003A
/*
#define	OC192_CHAN_SELECT	0x0101004A
#define	OC192_RCV_FILTER	0x02010095
#define	OC192_DEMUX_BITMASK	0x02010097
*/

#define NET10G_CH0_RX_STAT	0x01010081


#define NET10G_CH1_RX_STAT	0x01010082
#define NET10G_RX_DCM_CLK_DEL	0x3f
#define NET10G_RX_CLK_ALGN	0x40
#define NET10G_AMCC_RX_LOCK	0x80

#define NET10G_CH1_DCM_STAT	0x01010092

/*
 * internal data path test generator/checkers
 */
/* generate - turns on generators */
#define NET10G_PRBS_GEN_EN	0x010100AF
#define NET10G_GEN_RX_OUT	0x02
#define NET10G_GEN_AMCC_OUT	0x08
#define NET10G_GEN_10G_MEZZ	0x10
#define NET10G_GEN_2P7G_MEZZ	0x20
/* these last two bits force the mez intfc flags to force full BW data */
#define NET10G_GEN_FRCE_10G	0x40
#define NET10G_GEN_FRCE_2P7G	0x80

/* checkers */
#define NET10G_PRBS_CHK_EN	0x010100B0
/* enable, invert, sync error and trans error all use the same bit def */
#define NET10G_CHK_AMCC_RX	0x02
#define NET10G_CHK_FIFO_OUT	0x04
#define NET10G_CHK_TX_PATH	0x08
#define NET10G_CHK_10G_IN	0x10
#define NET10G_CHK_2P7G_IN	0x20
#define NET10G_CHK_MEM_IN	0x40
#define NET10G_CHK_MEM_OUT	0x80

/* checker look for inverted code */
#define NET10G_PRBS_INV		0x010100B1
/* checker synced to pattern */
#define NET10G_PRBS_SYNC	0x010100B2
/* checker found and latched an error */
#define NET10G_PRBS_ERROR	0x010100B3
/* sets the test pattern for the generators */
#define NET10G_PRBS_MODE	0x010100B8
/* mode definitions */
#define NET10G_GEN_INV		0x01
#define NET10G_GEN_PRBS31	0x00
#define NET10G_GEN_PRBS15	0x01
#define NET10G_GEN_PRBS7	0x02
#define NET10G_GEN_CNT32	0x03
/*
 * reads state of transient errors - really this is useless
 * but it gives an internal FPGA place to tie the signals
 * so the can be probed in FPGA editor or chip scope if required
 */
#define NET10G_PRBS_TERR	0x010100BF

#define NET10G_I2C_DEVICE	    0x010100C8
#define NET10G_I2C_READ_ADDRESS	    0x010100C9
#define NET10G_I2C_WRITE_ADDRESS    0x010100CA
#define NET10G_I2C_WRITE_DATA	    0x010100CB

#define NET10G_XMT_CLOCK_ENABLE	    0x010100CC
#define NET10G_RCV_CLOCK_ENABLE	    0x010100CD

#define NET10G_DDR_MEM_CTRL	0x010100BC
/* not used */

#define NET10G_DDR_MEM_STATUS	0x010100BD
#define NET10G_MEM_RDY		0x04
#define NET10G_ALL_CLKS_RDY	0x08

#define NET10G_DDR_MEM_DEBUG	0x010100BE
#define	NET10G_DDR_CALIB_ERR	0x0f
#define NET10G_DDR_INIT_DONE	0x20
#define NET10G_DDR_RST_N	0x40
#define NET10G_DDR_DCM_LOCK	0x80


/*
 * device addresses for NET10G_I2C_DEVICE register
 * selects different serial devices
 */
#define NET10G_DEV_XMT_CLK	0
#define NET10G_DEV_RCV_CLK	1
#define NET10G_10G_REF_CLK	2
#define NET10G_SLK_REF_CLK	3
#define NET10G_XFP_MODULE	4
#define NET10G_SFP_DIAG		5
#define NET10G_SFP_EEPROM	6
#define NET10G_AMCC		7

#define NET10G_REF_CLOCK_VALUE	    155520000.0
#define NET10G_SLK_CLOCK_VALUE	    155520000.0

/*
 * AMCC registers,
 * The bits are basically random in the AMCC so it is difficult
 * to give registers names. Some may just be known by their address.
 * we will just define the bits we use.
 * bit names ending in B are negative true
 */

#define	NET10G_AMCC_PAGE	0x00
/* addr 00 bits */
#define	NET10G_AMCC_PAGE_MASK	0xE0
#define	NET10G_AMCC_FRZ_SYNC	0x10

#define NET10G_AMCC_ADDR_01	0x01
/* addr 01 bits -external VCO is not used */
/* DLEB cleared is local loopback */
#define	NET10G_AMCC_NOT_DLEB	0x01 
#define NET10G_AMCC_KILLTXMCK	0x02

#define NET10G_AMCC_ADDR_02	0x02
/* addr 02 bits */
/* LLEB cleared is remote loopback */
#define	NET10G_AMCC_NOT_LLEB	0x04
#define NET10G_AMCC_GBE_RATE_SEL	0x10
#define NET10G_AMCC_TX_FORCELOCK	0x20
#define NET10G_AMCC_RX_FORCELOCK	0x40

#define NET10G_AMCC_ADDR_04	0x04
/* addr 04 bits */
/* RSTB clear resets the receiver */
#define	NET10G_AMCC_RX_RSTB	0x01

#define NET10G_AMCC_ADDR_05	0x05
/* addr 05 bits */
/* RX622SEL must be cleared from default as NET10g has /16 ref clocks */
#define	NET10G_AMCC_RX622SEL	0x80
#define	NET10G_AMCC_SONET_RATESEL	0x04

#define NET10G_AMCC_ADDR_06	0x06
/* addr 06 bits */
/* RSTB clear resets the transmitter */
#define	NET10G_AMCC_TX_RSTB	0x01

#define NET10G_AMCC_ADDR_79	0x79
/* addr 79 bits */
/* TXREFSEL must be cleared from it's default as we use /16 ref clocks */
#define	NET10G_AMCC_TXREFSEL	0x10

/* read status reg */
/* this register does not really seem to work best to use the  */
/* signals provided */
#define NET10G_AMCC_ADDR_82	0x82

/* reg 85 - enable recieve prbs check */
#define NET10G_AMCC_ADDR_85	0x85
#define	NET10G_AMCC_RX_BIST_ERR	0x01
#define	NET10G_AMCC_RX_BIST_EN	0x02
#define	NET10G_AMCC_RX_BIST_CLR	0x04
/* active reflects both rx and tx bist circuits */
#define	NET10G_AMCC_BIST_ACTIVE	0x08


#define NET10G_AMCC_ADDR_86	0x86
/* addr 86 bits */
/* TXREFSEL must be cleared from it's default as we use /16 ref clocks */
#define	NET10G_AMCC_TX_TX_ERR_INSERT	0x08
#define	NET10G_AMCC_TX_BER_RSTB	0x10
#define	NET10G_AMCC_TX_BIST_ERR	0x20
#define	NET10G_AMCC_TX_BIST_EN	0x40
#define	NET10G_AMCC_TX_BIST_CLR	0x80

#define NET10G_AMCC_ADDR_89	0x89
/* addr 89 bits */
/* PRBS code controls */
#define NET10G_AMCC_PRBS_MASK	0xFC
#define	NET10G_AMCC_USERCODE	0x00
#define	NET10G_AMCC_PRBS7	0x10
#define	NET10G_AMCC_PRBS23	0x20
#define	NET10G_AMCC_PRBS31	0x30
#define	NET10G_AMCC_PRBS_INV_TX_GEN	0x04
#define	NET10G_AMCC_PRBS_INV_TX_CHK	0x08
#define	NET10G_AMCC_PRBS_INV_RX_GEN	0x40
#define	NET10G_AMCC_PRBS_INV_RX_CHK	0x80

/*
 * the AMCC part can be set for 10 G bit ethernet or sdh
 */
#define NET10G_MODE_SDH		0
#define NET10G_MODE_G709	1
#define NET10G_MODE_10GBE	2

/* Net10g has 4 different programmable clocks, two SI570 and
   two SI5326 */

typedef struct {
    double ref_clock_freq; /* ref si570 for 10G */ 
    double slk_clock_freq; /* slk2511 si570 */
    double xmt_clock_freq; /* 10g transmit */
    double rcv_clock_freq; /* 10g receive */
    EdtSI570 ref_clock_values;
    EdtSI570 slk_clock_values;
    EdtSI53xx xmt_clock_values;
    EdtSI53xx rcv_clock_values;
    int  xmt_clock_source; /* 0 for ref clock, 1 for rcv_clock */
} EdtNet10GClocks;

EDTAPI int
edt_net10g_set_clocks(EdtDev *edt_p, EdtNet10GClocks *net_clocks);

EDTAPI int
edt_net10g_get_clocks(EdtDev *edt_p, EdtNet10GClocks *net_clocks);


EDTAPI int
edt_net10g_configure(EdtDev *edt_p, 
		     EdtOCConfig *cfg, 
		     EdtNet10GClocks *clocks);

EDTAPI int
edt_net10g_clkchip_dump(EdtDev *edt_p, int device);

EDTAPI int
edt_net10g_get_status(EdtDev *edt_p);

EDTAPI int
edt_net10g_channel_start(EdtDev *edt_p);

EDTAPI int
edt_net10g_print_status(FILE *f, EdtDev *edt_p);


EDTAPI void
edt_net10g_amcc_chk_enable( EdtDev * edt_p);
EDTAPI int
edt_net10g_ddr_chk_enable( EdtDev * edt_p);
EDTAPI void
edt_net10g_amcc_local_loop( EdtDev * edt_p, int set);
EDTAPI void
edt_net10g_amcc_set_tx_prbs( EdtDev * edt_p, int code);


#endif


