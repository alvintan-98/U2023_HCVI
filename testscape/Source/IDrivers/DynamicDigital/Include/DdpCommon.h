//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DDP_COMMON_H
#define DDP_COMMON_H

#include "../../Dpc/DpcBoard.h"
#include "../../Dsq/DsqBoard.h"

#include "DdpDllApi.h"

//#define MAX_SLOTS	    		22
#define MAX_DSQ_BOARDS  		4
#define MAX_CAGES		  		4
#define MAX_DPC_BOARDS  		32
#define MAX_CHANNELS_PER_BRD	16
#define MAX_DPC_PER_CAGE        8
#define MAX_SITES				16
#define MAX_DIG_PINS    		(MAX_CAGES*MAX_DPC_PER_CAGE*MAX_CHANNELS_PER_BRD)
#define DDP_HRAM_SIZE			(32*1024)
#define DDP_SVM_SIZE    		(16*1024)
#define DDP_LVM_SIZE    		(8*1024*1024)
#define DDP_SVM_BUF_SIZE		DDP_SVM_SIZE
#define DDP_LVM_BUF_SIZE		(64 *1024)
#define DDP_LVM_BLOCK			8

#define DDP_MAX_VIH				9.0
#define DDP_MIN_VIH				-1.5
#define DDP_MAX_VIL				8.5
#define DDP_MIN_VIL				-2.0
#define DDP_MAX_VOH				8.5
#define DDP_MIN_VOH				-1.5
#define DDP_MAX_VOL				8.5
#define DDP_MIN_VOL				-1.5
#define DDP_MAX_VC				8.5
#define DDP_MIN_VC				-1.5
#define DDP_MAX_VS				9.0
#define DDP_MIN_VS				0.0
#define DDP_MAX_IOH				25e-3
#define DDP_MIN_IOH				0.0
#define DDP_MAX_IOL				25e-3
#define DDP_MIN_IOL				0.0		//mA

#define DDP_MAX_CLL				8.6
#define DDP_MIN_CLL				-1.7
#define DDP_MAX_CLH				8.8
#define DDP_MIN_CLH				-1.7
#define DDP_MAX_VC2				6.5
#define DDP_MIN_VC2				-1.5

#define DDP_MAX_VTT				6.5
#define DDP_MIN_VTT				-1.5

#define DDP_MIN_PPMU_FV_FI		0
#define DDP_MAX_PPMU_FV_FI		0
#define DDP_MIN_PPMU_CLH		-1.7		
#define DDP_MAX_PPMU_CLH		8.6
#define DDP_MIN_PPMU_CLL		-1.7	
#define DDP_MAX_PPMU_CLL		8.6

#define DDP_MIN_PPMU_TH_MAX		-1.65
#define DDP_MAX_PPMU_TH_MAX		8.5
#define DDP_MIN_PPMU_TH_MIN		-1.65
#define DDP_MAX_PPMU_TH_MIN		8.5
#define DDP_MIN_PPMU_VIOS		0
#define DDP_MAX_PPMU_VIOS		0



#define DSQID					0x1c
#define DPCID					0x1d

#define DSQ_TMU_PROG_ARM		0x0001
#define DSQ_TMU_CHAN_ARM		0x0000
#define DSQ_TMU_FREQ_SOFT_ARM	0x0007
#define DSQ_TMU_FREQ_CHAN_ARM	0x0006
#define DSQ_TMU_ARM_INVERT		0x0008
#define DSQ_TMU_START_INVERT    0x0010
#define DSQ_TMU_STOP_INVERT     0x0020
#define DSQ_TMU_START_NONINVERT 0xFFEF
#define DSQ_TMU_STOP_NONINVERT  0xFFDF
#define DSQ_TMU_MIN_HOLD_OFF    3
#define DSQ_TMU_RANGE_MIN       (double) 3.2
#define DSQ_TMU_RANGE_6_5_MS    (double) 6500.0
#define DSQ_TMU_RANGE_100_MS    (double) 100000.0
#define DSQ_TMU_RANGE_429_S     (double) 429000000.0

#define DPC_TMU_ENABLE_ALL		0x0007
#define DPC_TMU_ENABLE_ARM		0x0001
#define DPC_TMU_ENABLE_START	0x0002
#define DPC_TMU_ACAM_START      0x0003
#define DPC_TMU_ENABLE_STOP		0x0004

#define DDP_BOARD_SPACE	0x800		// board reg space

typedef enum {
    DDP_SVM_MEM,
    DDP_LVM_MEM
} DDP_MEM_TYPE;

//typedef enum {
//	DDP_VIH,              // Driver High
//	DDP_VIL,              // Driver Low
//	DDP_VOH,              // Comparator High
//	DDP_VOL,              // Comparator Low
//	DDP_IOH,              // Io High
//	DDP_IOL,              // Io Low
//	DDP_VC,               // V Commutator
//    DDP_VS,               // VS (Not Calirated)
//    DDP_NUM_REFS
//} DDP_REF;


typedef struct {
	DDP_FORMAT node;
	char name[56];
} DDP_FORMAT_POINT;

typedef enum {
	DDP_TIME_DRVDT,
	DDP_TIME_DRVEN,
	DDP_TIME_WINEN
} DDP_TIMING;

/*
typedef enum {
	DDP_SUCCESS,
	DDP_ERROR
} DDP_STATUS;
*/
typedef enum {
	DDP_HARDWARE,
	DDP_EMULATION
} DDP_RUN_MODE;

typedef enum {
	DDP_INTERNAL_CLOCK,
	DDP_EXTERNAL_CLOCK,
	DDP_MASTER_SEQUENCER,
	DDP_DISABLE_CLOCK
} DDP_MASTER_CLOCK_SRC;


typedef enum {
    DDP_PATTERN_LOAD_ALL = 0,
    DDP_PATTERN_LOAD_SVM = 0x1,
    DDP_PATTERN_KEEP_CPU = 0x2,
	DDP_PATTERN_NO_PARALLEL = 0x04,
	DDP_PATTERN_QUERY = 0x08
} DDP_PATTERN_LOAD_MODE;


typedef struct {
	DDP_PIN_DATA node;
	char name[56];
} DDP_PIN_DATA_POINT;

#define DDP_NUM_KA_TYPES DDP_PIN_FAIL

typedef enum {
    DDP_MATCH_FLAG,
    DDP_TMU_ARM_FLAG,
    DDP_DIG_SYNC_FLAG,
    DDP_WG_SYNC_FLAG,
    DDP_A0_SYNC_FLAG,
    DDP_A1_SYNC_FLAG,
    DDP_S1_SYNC_FLAG,
    DDP_S2_SYNC_FLAG,
    DDP_MASK_FLAG,
    DDP_BREAK_FLAG,
    DDP_SCOPE_SYNC_FLAG,
    DDP_SEQ_SYNC_T0_FLAG,
    DDP_SEQ_MASTER_FLAG,
    DDP_SB_SYNC_FLAG
} DDP_CONTROL_FLAG;

typedef enum {
    DDP_FLAG_CLEAR = 0,
    DDP_FLAG_SET   = 1
} DDP_FLAG_ACTION;

typedef enum {
	DDP_CPU_FLAG_C1,
	DDP_CPU_FLAG_C2,
	DDP_CPU_FLAG_ALL
} DDP_CPU_FLAG;

typedef enum {
	DDP_SEQ_FLAG_S1,
	DDP_SEQ_FLAG_S2,
	DDP_SEQ_FLAG_ALL
} DDP_SEQ_FLAG;

typedef enum {
	DDP_MODULE1,  DDP_MODULE2,  DDP_MODULE3,  DDP_MODULE4,
	DDP_MODULE5,  DDP_MODULE6,  DDP_MODULE7,  DDP_MODULE8,
	DDP_MODULE9,  DDP_MODULE10, DDP_MODULE11, DDP_MODULE12,
	DDP_MODULE13, DDP_MODULE14, DDP_MODULE15, DDP_MODULE16
} DDP_MODULE;

typedef enum {
	DDP_PARALLEL = 0,
	DDP_SERIAL_LSB,
	DDP_SERIAL_MSB
} DDP_WAVE_MODE;

typedef enum {
	DDP_NO_BREAK,
	DDP_BREAK
} DDP_BREAK_TYPE;

typedef struct {
    DDP_MEM_TYPE   memType;
    signed int        addr;
	void		*vb;
	signed int        offset;
} DDP_VECTOR_ADDRESS;

typedef struct {
#ifdef WIN32
    unsigned AF:1;
    unsigned C1:1;
    unsigned C2:1;
    unsigned DM:1;
    unsigned A0:1;
    unsigned A1:1;
    unsigned PF:1;
    unsigned SM:1;
    unsigned SDM:1;
#else
	unsigned SDM:1;
	unsigned SM:1;
    unsigned PF:1;
	unsigned A1:1;
	unsigned A0:1;
	unsigned DM:1;
	unsigned C2:1;
	unsigned C1:1;
	unsigned AF:1;
#endif
} DDP_SEQ_FLAGS;


typedef struct {
    int				vecNumber;
    char			vecLabel[32];
    int				offset;
    unsigned int	cycleCount;
    unsigned int	repeatCount;
    unsigned int	loopCount;
    DDP_SEQ_FLAGS	seqFlags;
} DDP_HRAM_RECORD;
 
typedef struct {
    unsigned int SVMAddress;
    unsigned int LVMAddress;
    unsigned int cycleCount;
    unsigned int repeatCount;
    unsigned int loopCount;
    DDP_SEQ_FLAGS    seqFlags;
} DDP_HRAM_RECORD_RAW;
 

// Async RRAM

typedef enum {
    DDP_ASYNC_TRIG_CPU,
    DDP_ASYNC_TRIG_PATTERN,
    DDP_ASYNC_TRIG_DUT,
    DDP_ASYNC_TRIG_DUT_INV
} DDP_ASYNC_TRIGGER;

typedef enum {
    DDP_ASYNC_CLOCK_DEF,
    DDP_ASYNC_CLOCK_INV
} DDP_ASYNC_STROBE;

// TMU Support

#define DPC_SRAM_TRIGGER_COUNTER	0x4
#define DPC_SRAM_TRIGGER_ZERO		0x2
#define DPC_SRAM_TRIGGER_NEXT		0x1
#define DPC_SRAM_TRIGGER_START		0x0

typedef enum
{
	DDP_SEND_TRIGGER_START = DPC_SRAM_TRIGGER_START,
	DDP_SEND_TRIGGER_NEXT = DPC_SRAM_TRIGGER_NEXT,
	DDP_SEND_TRIGGER_ZERO =DPC_SRAM_TRIGGER_ZERO
} DDP_SEND_TRIGGER;


// DDP_DUMP_TYPE
#define DDP_DUMP_ALL	0x0001
#define	DDP_DUMP_REF	0x0002
#define	DDP_DUMP_TIME	0x0004
#define DDP_DUMP_RELAY	0x0008
#define	DDP_DUMP_TMU	0x0010
#define	DDP_DUMP_PMU	0x0020
#define	DDP_DUMP_HVDP	0x0040


typedef enum
{
	DDP_DPC_BOARD,
    DDP_DSQ_BOARD,
	DDP_TMU_BOARD,
	DDP_HVDP_BOARD,
	DDP_ALL_BOARDS,
	DDP_ALL_BOARDS_NOMAP
} DDP_BOARD_TYPE;

#define DDP_BURST_RUN				0x0001
#define	DDP_BURST_KA				0x0002
#define	DDP_BURST_IDLE				0x0004
#define	DDP_BURST_ANYFAIL			0x0008
#define	DDP_BURST_HCNTRO			0x0010
#define	DDP_BURST_BRKDET			0x0020
#define	DDP_BURST_PSPOVL			0x0040
#define	DDP_BURST_PSPUNF			0x0080
#define	DDP_BURST_LSPOVF			0x0100
#define	DDP_BURST_PSPNE			0x0200
#define	DDP_BURST_LSPNE			0x0400
#define	DDP_BURST_S1FLAG			0x0800
#define	DDP_BURST_S2FLAG			0x1000
#define	DDP_BURST_C1CNDX			0x2000
#define	DDP_BURST_C2CNDX			0x4000

void TraceDdpDriver (const char *messageText);

typedef struct {
	DDP_BOARD_TYPE board;
	int slot;
} DDP_SYNBUS_STATUS;

#endif //DDP_COMMON_H

