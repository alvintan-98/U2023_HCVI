/*----------------------------------------------------------------------
 *  Copyright (C) 1994-1995 Credence Systems Corporation.
 *  Copyright (C) 2013 LTX-Credence Corporation.
 *  All rights reserved.
 *
 *  Modified by Andrew Gilligan, 6 Sept. 1999, converted to C++ classes
 *  for the kalos datalogging sub-system.
 *
 *----------------------------------------------------------------------
 */

#ifndef _STDF_DEFS_H_INCLUDED
#define _STDF_DEFS_H_INCLUDED

#define  STDF4_VERSION  4
#define  STDF3_VERSION  3

enum CPU_TYPES {
    dec11 = 0,
    sun1234,
    sun386i,
    datageneral,
    apollo,
    teradyne_reserved,
    user_available = 128,
    intelx86 = sun386i
};


/*
 * defines and typedefs for different STDF types, 
 * defined here to keep them somewhat machine independant.
 */

#ifdef WIN32

#define TARGET_CPU_TYPE intelx86

#endif		// WIN32

#ifndef TARGET_CPU_TYPE
#define TARGET_CPU_TYPE intelx86
#endif

/************************************************
 *                                              *
 *    STDF records                              *
 *                                              *
 ************************************************/

#define  REC_TYP_FILE   0
#define  REC_TYP_FAR REC_TYP_FILE
#define  REC_TYP_ATR REC_TYP_FILE
#define  REC_SUB_FAR 10
#define  REC_SUB_ATR 20

#define  REC_TYP_LOT 1
#define  REC_TYP_MIR REC_TYP_LOT
#define  REC_TYP_MRR REC_TYP_LOT
#define  REC_TYP_PCR REC_TYP_LOT
#define  REC_TYP_HBR REC_TYP_LOT
#define  REC_TYP_SBR REC_TYP_LOT
#define  REC_TYP_PMR REC_TYP_LOT
#define  REC_TYP_PGR REC_TYP_LOT
#define  REC_TYP_PLR REC_TYP_LOT
#define  REC_TYP_RDR REC_TYP_LOT
#define  REC_TYP_SDR REC_TYP_LOT
#define  REC_SUB_MIR 10
#define  REC_SUB_MRR 20
#define  REC_SUB_PCR 30
#define  REC_SUB_HBR 40
#define  REC_SUB_SBR 50
#define  REC_SUB_PMR 60
#define  REC_SUB_PGR 62
#define  REC_SUB_PLR 63
#define  REC_SUB_RDR 70
#define  REC_SUB_SDR 80

#define  REC_TYP_WAFER  2
#define  REC_TYP_WIR REC_TYP_WAFER
#define  REC_TYP_WRR REC_TYP_WAFER
#define  REC_TYP_WCR REC_TYP_WAFER
#define  REC_SUB_WIR 10
#define  REC_SUB_WRR 20
#define  REC_SUB_WCR 30

#define  REC_TYP_PART   5
#define  REC_TYP_PIR REC_TYP_PART
#define  REC_TYP_PRR REC_TYP_PART
#define  REC_SUB_PIR 10
#define  REC_SUB_PRR 20

#define  REC_TYP_TEST   10
#define  REC_TYP_PDR REC_TYP_TEST
#define  REC_TYP_FDR REC_TYP_TEST
#define  REC_TYP_TSR REC_TYP_TEST
#define  REC_SUB_PDR 10
#define  REC_SUB_FDR 20
#define  REC_SUB_TSR 30

#define  REC_TYP_EXEC   15
#define  REC_TYP_PTR REC_TYP_EXEC
#define  REC_TYP_MPR REC_TYP_EXEC
#define  REC_TYP_FTR REC_TYP_EXEC
#define  REC_SUB_PTR 10
#define  REC_SUB_MPR 15
#define  REC_SUB_FTR 20

#define  REC_TYP_PROG   20
#define  REC_TYP_BPS REC_TYP_PROG
#define  REC_TYP_EPS REC_TYP_PROG
#define  REC_SUB_BPS 10
#define  REC_SUB_EPS 20

#define  REC_TYP_SITE   25
#define  REC_TYP_SHB REC_TYP_SITE
#define  REC_TYP_SSB REC_TYP_SITE
#define  REC_TYP_STS REC_TYP_SITE
#define  REC_TYP_SCR REC_TYP_SITE
#define  REC_SUB_SHB 10
#define  REC_SUB_SSB 20
#define  REC_SUB_STS 30
#define  REC_SUB_SCR 40

#define  REC_TYP_GEN 50
#define  REC_TYP_GDR REC_TYP_GEN
#define  REC_TYP_DTR REC_TYP_GEN
#define  REC_SUB_GDR 10
#define  REC_SUB_DTR 30

#define  REC_TYP_HIS 100

#define REC_TYP_END    200
#define REC_SUB_BLANK  0

/*---------------------------------------------------*/
#define  REC_GEN_MASK(x , y)	((x<<8) | y)


#define  REC_FAR		REC_GEN_MASK(REC_TYP_FAR, REC_SUB_FAR)
#define  REC_ATR		REC_GEN_MASK(REC_TYP_ATR, REC_SUB_ATR)
#define  REC_MIR		REC_GEN_MASK(REC_TYP_MIR, REC_SUB_MIR)
#define  REC_MRR		REC_GEN_MASK(REC_TYP_MRR, REC_SUB_MRR)
#define  REC_PCR		REC_GEN_MASK(REC_TYP_PCR, REC_SUB_PCR)
#define  REC_HBR		REC_GEN_MASK(REC_TYP_HBR, REC_SUB_HBR)
#define  REC_SBR		REC_GEN_MASK(REC_TYP_SBR, REC_SUB_SBR)
#define  REC_PMR		REC_GEN_MASK(REC_TYP_PMR, REC_SUB_PMR)
#define  REC_PGR		REC_GEN_MASK(REC_TYP_PGR, REC_SUB_PGR)
#define  REC_PLR		REC_GEN_MASK(REC_TYP_PLR, REC_SUB_PLR)
#define  REC_RDR		REC_GEN_MASK(REC_TYP_RDR, REC_SUB_RDR)
#define  REC_SDR		REC_GEN_MASK(REC_TYP_SDR, REC_SUB_SDR)
#define  REC_WIR		REC_GEN_MASK(REC_TYP_WIR, REC_SUB_WIR)
#define  REC_WRR		REC_GEN_MASK(REC_TYP_WRR, REC_SUB_WRR)
#define  REC_WCR		REC_GEN_MASK(REC_TYP_WCR, REC_SUB_WCR)
#define  REC_PIR		REC_GEN_MASK(REC_TYP_PIR, REC_SUB_PIR)
#define  REC_PRR		REC_GEN_MASK(REC_TYP_PRR, REC_SUB_PRR)
#define  REC_PDR		REC_GEN_MASK(REC_TYP_PDR, REC_SUB_PDR)
#define  REC_FDR		REC_GEN_MASK(REC_TYP_FDR, REC_SUB_FDR)
#define  REC_TSR		REC_GEN_MASK(REC_TYP_TSR, REC_SUB_TSR)
#define  REC_PTR		REC_GEN_MASK(REC_TYP_PTR, REC_SUB_PTR)
#define  REC_MPR		REC_GEN_MASK(REC_TYP_MPR, REC_SUB_MPR)
#define  REC_FTR		REC_GEN_MASK(REC_TYP_FTR, REC_SUB_FTR)
#define  REC_BPS		REC_GEN_MASK(REC_TYP_BPS, REC_SUB_BPS)
#define  REC_EPS		REC_GEN_MASK(REC_TYP_EPS, REC_SUB_EPS)
#define  REC_SHB		REC_GEN_MASK(REC_TYP_SHB, REC_SUB_SHB)
#define  REC_SSB		REC_GEN_MASK(REC_TYP_SSB, REC_SUB_SSB)
#define  REC_STS		REC_GEN_MASK(REC_TYP_STS, REC_SUB_STS)
#define  REC_SCR		REC_GEN_MASK(REC_TYP_SCR, REC_SUB_SCR)
#define  REC_GDR		REC_GEN_MASK(REC_TYP_GDR, REC_SUB_GDR)
#define  REC_DTR		REC_GEN_MASK(REC_TYP_DTR, REC_SUB_DTR)


/************************************************
 *                                              *
 *    STDF field flags                          *
 *                                              *
 ************************************************/
#define  NO_FLAG  0
#define  FF_FLAG  1
#define  ZL_FLAG  2
#define  V0_FLAG  3
#define  V1_FLAG  4
#define  SP_FLAG  5
#define  BT_FLAG  6
#define  OP_FLAG  7


/************************************************
 *                                              *
 *    STDF generic record data types            *
 *                                              *
 ************************************************/

enum GDR_DATA_TYPES {
    GDR_PAD = 0x40,
    GDR_U1,
    GDR_U2,
    GDR_U4,
    GDR_I1,
    GDR_I2,
    GDR_I4,
    GDR_R4,
    GDR_R8,
    GDR_UNUSED,
    GDR_Cn,
    GDR_Bn,
    GDR_Dn,
    GDR_N1,
    GDR_END_DATA = GDR_N1
};

typedef struct {
    unsigned char   len;
    char           *data_ptr;
} STDF_GDR_Cn_t;

typedef struct {
    unsigned char   len;
    unsigned char  *data_ptr;
} STDF_GDR_Bn_t;

typedef struct {
    unsigned short  len;
    unsigned char  *data_ptr;
} STDF_GDR_Dn_t;

typedef union {
	char			u1;
	short			u2;
	int			i4;
	float			r4;
	double			r8;
} STDF_GDR_FIELD_DATA_t;


typedef struct gdr_field_hdr {
    unsigned char   data_type;
    STDF_GDR_FIELD_DATA_t field_data;
} STDF_GDR_FIELD_t;



#endif		// _STDF_DEFS_H_INCLUDED
