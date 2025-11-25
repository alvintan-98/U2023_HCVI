#ifndef rt_cal_DEFINED
#define rt_cal_DEFINED


#include "rt_tg.h"

#define RT_CAL_TYPE_COMPOUND_PULSE	0
#define RT_CAL_TYPE_RELAY			1
#define MAX_CAL_ITEMS	500


/* Steps to adding cal data structures in KII
			rt_cal.h
			========
	1) Add enum to enum list.
		example:   CAL_LVL_VIH;
	2) Add definition of data structure in this file if not defined
	    example:   CalLvlStruct;
	3) Add extern prototype for the instantiation of that block in memory in this file.
	    example:   extern CalLvlStruct calVIH[N_OMNI_CHNL];
		example for TYPE 2 cal structure:   extern CalPmuStruct calPmuMi[N_OMNI][5];
		the 1st dimension with index of N_OMNI is for slave calibrations in multislice mode.
	4) Add extern prototype to the cal-load function
	    example:   extern STATUS rt_cal_ld_calLvl(UINT lset, UINT vp, CalsetEnum calset);

			rt_share.h
			==========
	1) If the new cal data structure is Type 2 or 3 (need to be shared in multislice mode),
	   fill it into struct "RtSliceData".
		example:
		typedef struct {
			CalPmuStruct PmuMi[5];
		} RtSliceData;

	   If the new cal data structure is Type 1 ( DO NOT need to be shared in multislice mode),
	   there is no need to change rt_share.h


	       	rt_cal.c
			========
	1) Instantiate Cal data buffer whose extern prototype was put into rt_cal.h
		example:    CalLvlStruct calVIH[N_OMNI_CHNL];
		example for TYPE 2 cal structure:   CalPmuStruct calPmuMi[N_OMNI][5];
		the 1st dimension with index of N_OMNI is for slave calibrations in multislice mode.

	2) Instantiate and STATICALLY INITIALIZE a default data structure to be used in seeding.
        example:   CalLvlStruct calLvlDefault = {0x2000, 0x1000, FALSE};

	3) Implement a cal load routine. This routine should get data from data structures,
	   convert the data if necessary and load into hardware.
	    example:   STATUS rt_cal_ld_calLvl (UINT lset, UINT vp, CalsetEnum calset)

	4) In rt_cal_seed_calset add section to seed data structure using statically initiated
	   default data structure.
	     example:   for (i=0; i<N_OMNI_CHNL; i++) calVIH[i] = calLvlDefault;

	5) Fill in the pack and unpack functions(rt_pack/unpack_slice_data) if this new cal data
	   structure is type 2 or type 3 cal structures (need to be shared in multislice mode).
	    example for packing:
		    for (j = 0; j < 5; ++j)  pData->PmuMi [j] = calPmuMi [j][slice];
	    example for unpacking:
		    for (j = 0; j < 5; ++j) calPmuMi [j][slice] = pData->PmuMi [j];

	   If the new cal data structure is Type 1 ( DO NOT need to be shared in multislice mode),
	   there is no need to fill in the pack/unpack functions.


			rt_flash.h
			==========
	1)	Add a KEY enum to the END of the KeylistEnum. It should be KEY_n (assuming
		the previous one is KEY_n-1). Always add to the end, never change or delete
		any of them.
	2)	Adding one row in the flash table corresponding to the new cal item
	    (the same position as enum is added in rt_cal.h).
	    Then copy the newly added key to the corresponding position in this row.
		example:   {CAL_LVL_VIH,  calVIH,  KEY_15,  sizeof(CalLvlStruct)*48,  0 },
		Type 2 examples:  {PMU_MI_RNG0, &calPmuMi[0][0], KEY_4, sizeof(CalPmuStruct), 1 },
					      {PMU_MI_RNG1, &calPmuMi[0][1], KEY_5, sizeof(CalPmuStruct), 1 },
	3)	Increase the flash table version number by 1:
 		#define FTABLE_VERSION	2			//Assuming previous version is 1
		One version can include multiple changes in flash table.

			rt_kalos_init.c
			===============
	1) Call hw load routine from rt_cal_apply(). This routine is called by MapInit
	   after data structures are initialized by either default, flash ram or ftp
	   from calset file.
	       example: rt_cal_ld_calLvl(lset, RT_VP_ALL_CH, CAL_LVL_VIH);

	       	cd_ftp.c
			========
	2) Add routine to dump cal data into calibration text file.
	       example: _lvl_calset_put_txt(int dataSock);

	NOTE: Store to or read from a calset file on NT is done automatically, no codes
		  need to be added.
*/

#ifdef __cplusplus
extern "C" {
#endif


/*
typedef enum {
  // terminator
  CAL_NULL = 0,
  CAL_FLASH_HDR,
  // PMU
  CAL_PMU_ADC,
  CAL_PMU_MV,
  CAL_PMU_FV,
  CAL_PMU_MI_RNG0,
  CAL_PMU_MI_RNG1,
  CAL_PMU_MI_RNG2,
  CAL_PMU_MI_RNG3,
  CAL_PMU_MI_RNG4,
  CAL_PMU_FI_RNG0,
  CAL_PMU_FI_RNG1,
  CAL_PMU_FI_RNG2,
  CAL_PMU_FI_RNG3,
  CAL_PMU_FI_RNG4,
  CAL_PMU_FFV,
  // PE Level
  CAL_LVL_VIH,
  CAL_LVL_VIL,
  CAL_LVL_VOH,
  CAL_LVL_VOL,
  CAL_LVL_IOH_RNG0,
  CAL_LVL_IOH_RNG1,
  CAL_LVL_IOH_RNG2,
  CAL_LVL_IOH_RNG3,
  CAL_LVL_IOH_RNG4,
  CAL_LVL_IOH_PNT2,
  CAL_LVL_IOH_PNT1,
  CAL_LVL_IOH_PNT0,
  CAL_LVL_IOL_RNG0,
  CAL_LVL_IOL_RNG1,
  CAL_LVL_IOL_RNG2,
  CAL_LVL_IOL_RNG3,
  CAL_LVL_IOL_RNG4,
  CAL_LVL_IOL_PNT2,
  CAL_LVL_IOL_PNT1,
  CAL_LVL_IOL_PNT0,
  CAL_LVL_VT,
  CAL_LVL_VIHH,
  CAL_PE_CAP,
  // DPS
  CAL_VCC0_MAIN,
  CAL_VCC0_ALT,
  CAL_VCC0_ILOCMP,
  CAL_VCC0_IHICMP,
  CAL_VCC0_ILIMIT,
  CAL_VCC0_IMON,
  CAL_VCC1_MAIN,
  CAL_VCC1_ALT,
  CAL_VCC1_ILOCMP,
  CAL_VCC1_IHICMP,
  CAL_VCC1_ILIMIT,
  CAL_VCC1_IMON,
  CAL_VPP0_MAIN,
  CAL_VPP0_ALT,
  CAL_VPP0_ILOCMP,
  CAL_VPP0_IHICMP,
  CAL_VPP0_ILIMIT,
  CAL_VPP0_IMON,
  CAL_VPP1_MAIN,
  CAL_VPP1_ALT,
  CAL_VPP1_ILOCMP,
  CAL_VPP1_IHICMP,
  CAL_VPP1_ILIMIT,
  CAL_VPP1_IMON,
  // PE Clamp
  CAL_VCH_MAIN,
  CAL_VCH_ALT,
  CAL_VCH_ALRM,
  CAL_VCH_IMON,
  CAL_VCL_MAIN,
  CAL_VCL_ALT,
  CAL_VCL_ALRM,
  CAL_VCL_IMON,
  // TG CVRN
  CAL_CVRN_CHAN,
  CAL_CVRN_UTIL,
  // TDR
  CAL_RISE_TIME_REF,
  CAL_PATHS,
  // CAL_RAM
  CAL_RAM_MUX_OFF,
  CAL_RAM_MUX_ON,
  // CAL_REG
  CAL_CAL_REG_CHAN,
  CAL_CAL_REG_UTIL,
  // S2S
  CAL_S2S_BY_MODE,
  // CLK10_CLK2P5
  CAL_CLK10_CLK2P5_CHAN,
  CAL_CLK10_CLK2P5_UTIL

} CalsetEnum;
*/
/* Cal Flash Header */

/*
typedef struct {
	char	flash_name[30];				// Intel 28F128J3A
	UINT	version;			       		// flash table version
	UINT	key_list[MAX_CAL_ITEMS];     		// key list for item 1 to N
	UINT	size_list[MAX_CAL_ITEMS];   		// size list for item 1 to N
	unsigned short	 block_list[MAX_CAL_ITEMS];	// block list for item 1 to N
	UINT offset_list[MAX_CAL_ITEMS];  		// offset list for item 1 to N
	UINT n_cal;								// number of cal items
	UINT n_bytes;							// number of total bytes for all the calsets, include header size
	char caltime[60];						// time when calibration is stored
} CalFlashHdrStruct;
*/


extern CalFlashHdrStruct calFlashHdr;


/*
 * External Reference
 */


//##ModelId=3FCF75A20160
/*
typedef struct {
  UINT vRef;  // dac4: DZ based 5V cal factor
  REAL iRef[5];
  BOOL valid;
} CalExtRefStruct;
*/

/*
typedef enum {
	RT_ADJ_DL  = RT_FMT_DL ,
	RT_ADJ_DH  = RT_FMT_DH ,
	RT_ADJ_DD  = RT_FMT_DDG_M ,
	RT_ADJ_DD_ = RT_FMT_DDG_N ,
	RT_ADJ_DZ  = RT_FMT_DZ ,
	RT_ADJ_DVHH= RT_FMT_DVHH ,
	RT_ADJ_DCNT= RT_FMT_DCNT ,
	RT_ADJ_EL  = RT_FMT_EL ,
	RT_ADJ_EH  = RT_FMT_EH ,
	RT_ADJ_ED  = RT_FMT_EDG_M ,
	RT_ADJ_ED_ = RT_FMT_EDG_N ,
	RT_ADJ_EM  = RT_FMT_EDG_O,
	RT_ADJ_DC  = RT_FMT_DC ,
	RT_ADJ_OW  = RT_FMT_OW ,
	RT_ADJ_ECNT= RT_FMT_DCNT ,
	RT_ADJ_EALL,
	RT_ADJ_DALL
} AdjEdgeFmt ;
*/

extern CalExtRefStruct calExtRef;

/*
 * PMU CAL
 */
//##ModelId=3FCF75A20305
typedef struct {
  UINT dac0;
  UINT dac1;
  UINT dac2;
  UINT dac3;
  UINT mdac0;
  UINT mdac1;
  BOOL valid;
} CalPmuStruct;


extern CalPmuStruct calPmuAdc[N_OMNI];
extern CalPmuStruct calPmuMv[N_OMNI];
extern CalPmuStruct calPmuFv[N_OMNI];
extern CalPmuStruct calPmuMi[N_OMNI][5];
extern CalPmuStruct calPmuFi[N_OMNI][5];
extern CalPmuStruct calPmuFFv[N_OMNI];



/*
 * LEVEL CAL
 */
//##ModelId=3FCF75A202A1
typedef struct {
  UINT gain;
  UINT offset;
  BOOL valid;
} CalLvlStruct;

extern CalLvlStruct calVIH[N_OMNI_CHNL];
extern CalLvlStruct calVIL[N_OMNI_CHNL];
extern CalLvlStruct calVOH[N_OMNI_CHNL];
extern CalLvlStruct calVOL[N_OMNI_CHNL];
extern CalLvlStruct calIOH[5][N_OMNI_CHNL];
extern CalLvlStruct calIOHPoint[3][N_OMNI_CHNL];
extern CalLvlStruct calIOL[5][N_OMNI_CHNL];
extern CalLvlStruct calIOLPoint[3][N_OMNI_CHNL];
extern CalLvlStruct calVT[N_OMNI_CHNL];
extern CalLvlStruct calVIHH[N_OMNI_CHNL];

/*
 * PE Capacitance
 */
//##ModelId=3FCF75A200A2
typedef struct {
  REAL val;
  BOOL valid;
} CalCapStruct;

extern CalCapStruct calCap[N_OMNI_CHNL];

/*
 * DPS
 */
//##ModelId=3FCF75A2023C
typedef struct {
  REAL gain;
  REAL offset;
  BOOL valid;
} CalImonStruct;

extern CalLvlStruct calVCC0Main;
extern CalLvlStruct calVCC0Alt;
extern CalLvlStruct calVCC0Ilocmp;
extern CalLvlStruct calVCC0Ihicmp;
extern CalLvlStruct calVCC0Ilimit;
extern CalImonStruct calVCC0Imon[N_OMNI];

extern CalLvlStruct calVCC1Main;
extern CalLvlStruct calVCC1Alt;
extern CalLvlStruct calVCC1Ilocmp;
extern CalLvlStruct calVCC1Ihicmp;
extern CalLvlStruct calVCC1Ilimit;
extern CalImonStruct calVCC1Imon[N_OMNI];

extern CalLvlStruct calVPP0Main;
extern CalLvlStruct calVPP0Alt;
extern CalLvlStruct calVPP0Ilocmp;
extern CalLvlStruct calVPP0Ihicmp;
extern CalLvlStruct calVPP0Ilimit;
extern CalImonStruct calVPP0Imon[N_OMNI];

extern CalLvlStruct calVPP1Main;
extern CalLvlStruct calVPP1Alt;
extern CalLvlStruct calVPP1Ilocmp;
extern CalLvlStruct calVPP1Ihicmp;
extern CalLvlStruct calVPP1Ilimit;
extern CalImonStruct calVPP1Imon[N_OMNI];



/*
 * PE Clamp
 */
extern CalLvlStruct calVCHMain;
extern CalLvlStruct calVCHAlt;
extern CalLvlStruct calVCHAlrm;
extern CalImonStruct calVCHImon[N_OMNI];

extern CalLvlStruct calVCLMain;
extern CalLvlStruct calVCLAlt;
extern CalLvlStruct calVCLAlrm;
extern CalImonStruct calVCLImon[N_OMNI];


/*
 * CAL RAM
 */


//##ModelId=3FCF75A20369
typedef struct {
	int short val:15;
	WORD valid:1;
} CalTlsbTime;

extern CalTlsbTime F_CAL_RAM_MUX_OFF		[N_SLICES_x18] [N_OMNI_CHNL] [4] [TG_FMT_IN_SIZE];
extern CalTlsbTime F_CAL_RAM_MUX_ON 		[N_SLICES_x18] [N_OMNI_CHNL] [4] [TG_FMT_IN_SIZE];

/*
 * TDR
 */
extern CalTlsbTime F_RiseTimeRef				   [N_OMNI_CHNL];
extern CalTlsbTime F_Paths			[N_SLICES_x18] [N_OMNI_CHNL];

/*
 * CVRN RAM
 */
//##ModelId=3FCF75A20106
typedef struct {
  unsigned short cvrn[128];
  BOOL valid;
} CalCvrnStruct;

extern CalCvrnStruct F_CvrnChan [N_OMNI_CHNL]	 [2]	[N_TIMING_EDGES];
extern CalCvrnStruct F_CvrnUtil [N_OMNI_UTCHNL] [2]	[N_TIMING_EDGES];

/*
 * CAL_REG
 */

extern CalTlsbTime F_CalRegChan	   [N_OMNI_CHNL]	 [2]	[N_TIMING_EDGES];
extern CalTlsbTime F_CalRegUtil	   [N_OMNI_UTCHNL]	 [2]	[N_TIMING_EDGES];

/*
 * S2S
 */

//##ModelId=3FCF75B501E9
typedef enum {BY1=0, BY2, BY4, BY8, BY16, BY_MAX} TByMode;

//##ModelId=3FCF75B702B4
typedef struct {
	BYTE		ref_board;
	CalTlsbTime time;
} T_S2S_By;

extern T_S2S_By F_S2S_By[N_SLICES_x18][BY_MAX-BY4];
/*
 * CLK10_CLK2P5
 */

//##ModelId=3FCF75B701BA
typedef struct {
	UINT cal_value:20;		/* 20 bit value */
	UINT num_gates_2p5ns:5;	/* number of gates for 2.5 ns */
	UINT num_gates_posPW:5;	/* calculated minimum gate delay */
	UINT valid:1;			/* valid flag */
} T_CLK10_CLK2P5;

extern T_CLK10_CLK2P5 F_CLK10_CLK2P5_Chan[N_OMNI_CHNL];
extern T_CLK10_CLK2P5 F_CLK10_CLK2P5_Util[N_OMNI_UTCHNL];
extern T_CLK10_CLK2P5 F_CLK10_CLK2P5_Default;

/*
 * Calset Put & Get
 */
extern STATUS rt_cal_put_calset(void);
extern STATUS rt_cal_get_calset(void);
extern STATUS rt_flash_load_calset();
extern STATUS rt_flash_store_calset();
extern STATUS rt_flash_init_calset();
/* Init cal flash and store default calset, used only inhouse such as send script */
extern STATUS rt_cal_to_flash();
/* Store the calset to flash */
extern STATUS rt_cal_store();

/*
 * wrapper to be used by caldiag
*/
extern void rt_cd_copy_main_to_master();
extern void rt_cd_copy_main_to_slave();
extern void rt_cd_copy_master_to_main();
extern void rt_cd_copy_slave_to_main();


extern STATUS rt_cal_ld_calPmu(UINT slice, CalsetEnum calset) ;
extern STATUS rt_cal_ld_calLvl(UINT lset, UINT vp, CalsetEnum calset);
extern STATUS rt_cal_ld_calDps(UINT lset, CalsetEnum calet);
extern STATUS rt_cal_ld_calDpsMon(CalsetEnum calset);
extern STATUS rt_cal_ld_calClamp(UINT lset, CalsetEnum calset);
extern STATUS rt_cal_ld_calCalReg(UINT vp, BOOL default_value);
extern STATUS rt_cal_ld_calShowbizPmu(void);
extern int rt_flash_online() ;
extern STATUS rt_adjust_edge(UINT* vp, double* offsets, AdjEdgeFmt fmt);
extern void   rt_cal_apply_deskew();


/*---------------------------------------------------------------------------*/
/*
 * set/get/restore K2_tester mode (EG)
 * Four modes are predefined:
 *	K2MODE_INIT	- immediately after map_init
 *  K2MODE_CAL	- calibration mode
 *  K2MODE_VER	- verification mode
 *  K2MODE_JOB	- device-job mode
 * These routines easy and improve the implementation of all verification routines
 */
/*---------------------------------------------------------------------------*/
//##ModelId=3FCF75B7023C
typedef enum {K2MODE_INIT, K2MODE_CAL, K2MODE_VER, K2MODE_JOB} T_K2mode;

#ifdef __cplusplus
}
#endif


#endif /* rt_cal_DEFINED */
