#ifndef rt_share_DEFINED
#define rt_share_DEFINED

#include "rt_cal.h"

#ifdef __cplusplus
extern "C" {
#endif

/***************************************
 ***       Shared Slice Data         ***
 ***************************************/

// #define MAIN_SLICE	(TPEGetModuleId()&0x1F)
//##ModelId=3FCF75B200CD
#define MAIN_SLICE	0	

typedef struct {
	CalTlsbTime DskMuxOff	[N_OMNI_CHNL][4][7];	/* deskew normal, non-mux mode */
	CalTlsbTime DskMuxOn	[N_OMNI_CHNL][4][7];	/* deskew mux mode */
	RtTgMuxMode SD_muxMode	[N_OMNI_CHNL];	/* CAL_RAM control structure */
	CalTlsbTime SD_Paths	[N_OMNI_CHNL];	/* TDR data */
	T_S2S_By	SD_S2S_By	[BY_MAX-BY4];	/* S2S data */
	CalPmuStruct PmuAdc, PmuMv,  PmuFv, PmuMi [5], PmuFi [5], PmuFFv; /* PMU data */
    CalImonStruct VCC0Imon, VCC1Imon, VPP0Imon, VPP1Imon; /* dps current monitor */
} RtSliceData;

#ifdef __cplusplus
}
#endif

#endif /* rt_share_DEFINED */


