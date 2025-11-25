/**********************************************************************
// Author:   Rajshri Kumar
// Module:   VX4_CalibrationMP.cxx
// Description:
// History:
//
*************************************************************************/


#include <unistd.h>

#if !defined(CALIBRATION_HXX)
#include <Calibration.hxx>
#endif

#if !defined(TESTPROG_HXX)
#include <TestProg.hxx>
#endif

#if !defined(TESTPROGDATA_HXX)
#include <TestProgData.hxx>
#endif

#if !defined(RUNTIMEDATA_HXX)
#include <RunTimeData.hxx>
#endif

#if !defined(TESTER_STRUCT_H)
#include <tester_struct.h>
#endif

#if !defined(RTUS_STUBS_H)
#include <rtus_stubs.h>
#endif

#if !defined(DEVICE_HXX)
#include <Device.hxx>
#endif

#if defined(PHASE_EXEC_LIB)
#if !defined(RTTS_STUBS_H)
#include <rtts_stubs.h>  //For tr_write_int, tr_read_int, etc.
#endif
#endif  //#if defined(PHASE_EXEC_LIB)

#if !defined(TEST_PROG_STAGE3_HXX)
#include <TestProg_Stage3.hxx>
#endif

#include <alloca.h>
#include <VX4_tester_specific.hxx>

/* ***************************************************************************** */
/* evC_LevelsCalFile */
/* ***************************************************************************** */
#include <std_cal.h>

#define EVc_LEVEL_REV		"1.00"
#define EVc_LEVEL_HANDLE	"Levels_MP"
#define EVc_BOARD_HANDLE	"BoardInfo"

evC_LevelsCalFileMP::
evC_LevelsCalFileMP (int test_head) : AF (), Head (test_head), FileOpen (FALSE)
{
}

evC_LevelsCalFileMP::
~evC_LevelsCalFileMP ()
{
    if (FileOpen)
	CloseFile ();
}

enum evc_TokenOrder {
    c_Pin,
    c_Valid,
    c_DvlA,
    c_DvlB,
    c_DvlC,
    c_DvhA,
    c_DvhB,
    c_DvhC,
    c_CvlA,
    c_CvlB,
    c_CvlC,
    c_CvhA,
    c_CvhB,
    c_CvhC,
    c_DifflG,
    c_DifflO,
    c_DiffhG,
    c_DiffhO,
    c_TclA,
    c_TclB,
    c_TclC,
    c_TchA,
    c_TchB,
    c_TchC,
    c_IsrcA,
    c_IsrcB,
    c_IsrcC,
    c_IsrcHA,
    c_IsrcHB,
    c_IsrcHC,
    c_IsnkA,
    c_IsnkB,
    c_IsnkC,
    c_IsnkHA,
    c_IsnkHB,
    c_IsnkHC,
    c_RefA,
    c_RefB,
    c_RefC,
    c_PFrcA,
    c_PFrcB,
    c_PFrcC,
    c_LEnum,
    c_PIFrcA = c_LEnum + 28,
    c_PIFrcB,
    c_PIFrcC,
    c_VttA   = c_LEnum + 40,
    c_VttB,
    c_VttC,
    c_PpclA,
    c_PpclB,
    c_PpclC,
    c_PpchA,
    c_PpchB,
    c_PpchC,
    c_LvlO, 
    c_LvslO, 
    c_LvhO, 
    c_LvshO, 
    c_LvvO, 
    c_LvsvO, 
    c_LvsA, 
    c_LvsB, 
    c_LvsC 
};

static struct evC_CalFileDef LVRec[] = {
    { EVc_Decimal,      c_Pin,      EVc_STOK, 		0,   "Pin" },
    { EVc_Decimal,	c_Valid,    EVc_CR | EVc_STOK,	0,   "Valid" },
    { EVc_Float,        c_DvlA,     0, 			0,   "DVL_A" },
    { EVc_Float,        c_DvlB,     0, 			0,   "DVL_B" },
    { EVc_Float,        c_DvlC,     0, 			0,   "DVL_C" },
    { EVc_Float,        c_DvhA,     0, 			0,   "DVH_A" },
    { EVc_Float,        c_DvhB,     0, 			0,   "DVH_B" },
    { EVc_Float,        c_DvhC,     0, 			0,   "DVH_C" },
    { EVc_Float,        c_CvlA,     0, 			0,   "CVL_A" },
    { EVc_Float,        c_CvlB,     EVc_CR,		0,   "CVL_B" },
    { EVc_Float,        c_CvlC,     0, 			0,   "CVL_C" },
    { EVc_Float,        c_CvhA,     0, 			0,   "CVH_A" },
    { EVc_Float,        c_CvhB,     0, 			0,   "CVH_B" },
    { EVc_Float,        c_CvhC,     0,  		0,   "CVH_C" },
    { EVc_Float,        c_DifflG,   0, 			0,   "DIFFL_Gain" },
    { EVc_Voltage,      c_DifflO,   0, 			0,   "DIFFL_Offs" },
    { EVc_Float,        c_DiffhG,   0,  		0,   "DIFFH_Gain" },
    { EVc_Voltage,      c_DiffhO,   EVc_CR,    		0,   "DIFFH_Offs" },
    { EVc_Float,        c_TclA,     0, 			0,   "TCL_A" },
    { EVc_Float,        c_TclB,     0, 			0,   "TCL_B" },
    { EVc_Float,        c_TclC,     0, 			0,   "TCL_C" },
    { EVc_Float,        c_TchA,     0, 			0,   "TCH_A" },
    { EVc_Float,        c_TchB,     0, 			0,   "TCH_B" },
    { EVc_Float,        c_TchC,     0,  		0,   "TCH_C" },
    { EVc_Float,        c_IsrcA,    0, 			0,   "ISRC_A" },
    { EVc_Float,        c_IsrcB,    EVc_CR,		0,   "ISRC_B" },
    { EVc_Float,        c_IsrcC,    0, 			0,   "ISRC_C" },
    { EVc_Float,        c_IsrcHA,   0, 			0,   "ISRCHI_A" },
    { EVc_Float,        c_IsrcHB,   0, 			0,   "ISRCHI_B" },
    { EVc_Float,        c_IsrcHC,   0, 			0,   "ISRCHI_C" },
    { EVc_Float,        c_IsnkA,    0, 			0,   "ISNK_A" },
    { EVc_Float,        c_IsnkB,    0,  		0,   "ISNK_B" },
    { EVc_Float,        c_IsnkC,    0, 			0,   "ISNK_C" },
    { EVc_Float,        c_IsnkHA,   EVc_CR,		0,   "ISNKHI_A" },
    { EVc_Float,        c_IsnkHB,   0, 			0,   "ISNKHI_B" },
    { EVc_Float,        c_IsnkHC,   0,  		0,   "ISNKHI_C" },
    { EVc_Float,        c_RefA,     0, 			0,   "VREF_A" },
    { EVc_Float,        c_RefB,     0, 			0,   "VREF_B" },
    { EVc_Float,        c_RefC,     0, 			0,   "VREF_C" },
    { EVc_Float,        c_PFrcA,    0,  		0,   "PPMUF_A" },
    { EVc_Float,        c_PFrcB,    0, 			0,   "PPMUF_B" },
    { EVc_Float,        c_PFrcC,    EVc_CR,		0,   "PPMUF_C" },
    { EVc_Float,        c_LEnum+0,  0, 			0,   "P11V_Gain" },
    { EVc_Voltage,      c_LEnum+1,  0, 			0,   "P11V_Offs" },
    { EVc_Float,        c_LEnum+2,  0, 			0,   "P5V_Gain" },
    { EVc_Voltage,      c_LEnum+3,  0,  		0,   "P5V_Offs" },
    { EVc_Float,        c_LEnum+4,  0, 			0,   "P640nA_Gain" },
    { EVc_Current,      c_LEnum+5,  0, 			0,   "P640nA_Offs" },
    { EVc_Float,        c_LEnum+6,  0, 			0,   "P3_2uA_Gain" },
    { EVc_Current,      c_LEnum+7,  EVc_CR,		0,   "P3_2uA_Offs" },
    { EVc_Float,        c_LEnum+8,  0, 			0,   "P16uA_Gain" },
    { EVc_Current,      c_LEnum+9,  0, 			0,   "P16uA_Offs" },
    { EVc_Float,        c_LEnum+10, 0, 			0,   "P80uA_Gain" },
    { EVc_Current,      c_LEnum+11, 0,  		0,   "P80uA_Offs" },
    { EVc_Float,        c_LEnum+12, 0, 			0,   "P400uA_Gain" },
    { EVc_Current,      c_LEnum+13, 0, 			0,   "P400uA_Offs" },
    { EVc_Float,        c_LEnum+14, 0, 			0,   "P2mA_Gain" },
    { EVc_Current,      c_LEnum+15, EVc_CR,		0,   "P2mA_Offs" },
    { EVc_Float,        c_LEnum+16, 0, 			0,   "P10mA_Gain" },
    { EVc_Current,      c_LEnum+17, 0, 			0,   "P10mA_Offs" },
    { EVc_Float,        c_LEnum+18, 0, 			0,   "P50mA_Gain" },
    { EVc_Current,      c_LEnum+19, 0,  		0,   "P50mA_Offs" },
    { EVc_Current,      c_LEnum+20, 0, 			0,   "P640nA_CM" },
    { EVc_Current,      c_LEnum+21, 0, 			0,   "P3_2uA_CM" },
    { EVc_Current,      c_LEnum+22, 0, 			0,   "P16uA_CM" },
    { EVc_Current,      c_LEnum+23, EVc_CR,		0,   "P80uA_CM" },
    { EVc_Current,      c_LEnum+24, 0, 			0,   "P400uA_CM" },
    { EVc_Current,      c_LEnum+25, 0, 			0,   "P2mA_CM" },
    { EVc_Current,      c_LEnum+26, 0, 			0,   "P10mA_CM" },
    { EVc_Current,      c_LEnum+27, 0,  		0,   "P50mA_CM" },
    { EVc_Float,        c_PIFrcA,   0,			0,   "PF3_2uA_A" },
    { EVc_Float,        c_PIFrcB,   0,			0,   "PF3_2uA_B" },
    { EVc_Float,        c_PIFrcC,   0, 			0,   "PF3_2uA_C" },
    { EVc_Float,        c_PIFrcA+3, EVc_CR,		0,   "PF80uA_A" },
    { EVc_Float,        c_PIFrcB+3, 0, 			0,   "PF80uA_B" },
    { EVc_Float,        c_PIFrcC+3, 0, 			0,   "PF80uA_C" },
    { EVc_Float,        c_PIFrcA+6, 0, 			0,   "PF2mA_A" },
    { EVc_Float,        c_PIFrcB+6, 0,   		0,   "PF2mA_B" },
    { EVc_Float,        c_PIFrcC+6, 0, 			0,   "PF2mA_C" },
    { EVc_Float,        c_PIFrcA+9, 0, 			0,   "PF50mA_A" },
    { EVc_Float,        c_PIFrcB+9, 0, 			0,   "PF50mA_B" },
    { EVc_Float,        c_PIFrcC+9, EVc_CR,  		0,   "PF50mA_C" },
//    { EVc_Float,        c_PIFrcA+10,0, 			0,   "PF50mA_A" },
//    { EVc_Float,        c_PIFrcB+11,0, 			0,   "PF50mA_B" },
//    { EVc_Float,        c_PIFrcC+12,0,  		0,   "PF50mA_C" },
    { EVc_Float,        c_VttA,     0, 			0,   "Vtt_A" },
    { EVc_Float,        c_VttB,     0, 			0,   "Vtt_B" },
    { EVc_Float,        c_VttC,     0, 			0,   "Vtt_C" },
    { EVc_Float,        c_PpclA,    0,  		0,   "PPCL_A" },
    { EVc_Float,        c_PpclB,    0,  		0,   "PPCL_B" },
    { EVc_Float,        c_PpclC,    0, 			0,   "PPCL_C" },
    { EVc_Float,        c_PpchA,    0, 			0,   "PPCH_A" },
    { EVc_Float,        c_PpchB,    EVc_CR,  		0,   "PPCH_B" },
    { EVc_Float,        c_PpchC,    0, 			0,   "PPCH_C" },  
    { EVc_Voltage,      c_LvlO,     0,			0,   "LVL_Offs" },
    { EVc_Voltage,      c_LvslO,    0, 		        0,   "LVSL_Offs" },  
    { EVc_Voltage,      c_LvhO,     0,  		0,   "LVH_Offs" },
    { EVc_Voltage,      c_LvshO,    0,  		0,   "LVSH_Offs" },  
    { EVc_Voltage,      c_LvvO,     0, 			0,   "LVV_Offs" },
    { EVc_Voltage,      c_LvsvO,    0,  		0,   "LVSV_Offs" },  
    { EVc_Float,        c_LvsA,     EVc_CR,  		0,   "LVSWNG_A" },
    { EVc_Float,        c_LvsB,     0, 			0,   "LVSWNG_B" },
    { EVc_Float,        c_LvsC,     0, 			0,   "LVSWNG_C" },
};

static struct evC_CalFileDef SNRec[] = {
    { EVc_Decimal,      0,      EVc_STOK, 		0,   "Pin" },
    { EVc_Hex,        	1,      EVc_STOK, 		0,   "SerialNo" },
};

void evC_LevelsCalFileMP::
GenHeader ()
{
    char buff[512];
    sprintf (buff, "Enhanced Levels Calibration file for test head: %d, Tester type: %s",
	Head, EV_NS(evR_get_tester_name (ev_ts -> UserConfig.tester_type)));
    AF.SetDescription (buff);
    AF.SetRevision (EVc_LEVEL_REV);
    AF.SetBuildID (EV_NS(ev_GetBuildId()));
    AF.AddGroup (EVc_LEVEL_HANDLE, LVRec, sizeof (LVRec) / sizeof (evC_CalFileDef));
}

boolean evC_LevelsCalFileMP::
OpenForWrite (const char *File, const char *Path)
{
    if (File != NULL) {
    	char buff[256];
	const char *DefStr = ".";
	sprintf (buff, "%s_th%d", File, Head);
	if (Path == NULL)
	    Path = getenv (EVk_cal_path);
	if (Path == NULL)
	    Path = DefStr;
	GenHeader ();
	if (AF.OpenForWrite (buff, Path)) {
	    FileOpen = TRUE;
	    return TRUE;
	}
    }
    return FALSE;
}

void evC_LevelsCalFileMP::
SaveData (const EVk_levels_cal_m *cal_table, int num_elements)
{
    if (FileOpen) {
    	tr_assert (cal_table != NULL || num_elements < 1);
    	evC_CalData CD[EV_DIM (LVRec)];
    	int ii = 0; 
    	for ( ii = 0; ii < EV_DIM (LVRec); ii++)
	    CD[ii].Sort = LVRec[ii].Sort;
    	for (int t_pin = 0; t_pin < num_elements; t_pin++) {
    	    CD[c_Pin].Data = t_pin;
    	    CD[c_Valid].Data = cal_table[t_pin].Valid;
    	    CD[c_DvlA].Data = cal_table[t_pin].dvl.cal_A;
    	    CD[c_DvlB].Data = cal_table[t_pin].dvl.cal_B;
    	    CD[c_DvlC].Data = cal_table[t_pin].dvl.cal_C;
    	    CD[c_DvhA].Data = cal_table[t_pin].dvh.cal_A;
    	    CD[c_DvhB].Data = cal_table[t_pin].dvh.cal_B;
    	    CD[c_DvhC].Data = cal_table[t_pin].dvh.cal_C;
    	    CD[c_CvlA].Data = cal_table[t_pin].cvl.cal_A;
    	    CD[c_CvlB].Data = cal_table[t_pin].cvl.cal_B;
    	    CD[c_CvlC].Data = cal_table[t_pin].cvl.cal_C;
    	    CD[c_CvhA].Data = cal_table[t_pin].cvh.cal_A;
    	    CD[c_CvhB].Data = cal_table[t_pin].cvh.cal_B;
    	    CD[c_CvhC].Data = cal_table[t_pin].cvh.cal_C;
    	    CD[c_RefA].Data = cal_table[t_pin].ref.cal_A;
    	    CD[c_RefB].Data = cal_table[t_pin].ref.cal_B;
    	    CD[c_RefC].Data = cal_table[t_pin].ref.cal_C;
    	    CD[c_IsrcA].Data = cal_table[t_pin].isrc.cal_A;
    	    CD[c_IsrcB].Data = cal_table[t_pin].isrc.cal_B;
    	    CD[c_IsrcC].Data = cal_table[t_pin].isrc.cal_C;
    	    CD[c_IsnkA].Data = cal_table[t_pin].isnk.cal_A;
    	    CD[c_IsnkB].Data = cal_table[t_pin].isnk.cal_B;
    	    CD[c_IsnkC].Data = cal_table[t_pin].isnk.cal_C;
    	    CD[c_TclA].Data = cal_table[t_pin].tcl.cal_A;
    	    CD[c_TclB].Data = cal_table[t_pin].tcl.cal_B;
    	    CD[c_TclC].Data = cal_table[t_pin].tcl.cal_C;
    	    CD[c_TchA].Data = cal_table[t_pin].tch.cal_A;
    	    CD[c_TchB].Data = cal_table[t_pin].tch.cal_B;
    	    CD[c_TchC].Data = cal_table[t_pin].tch.cal_C;
    	    CD[c_VttA].Data = cal_table[t_pin].vtt.cal_A;
    	    CD[c_VttB].Data = cal_table[t_pin].vtt.cal_B;
    	    CD[c_VttC].Data = cal_table[t_pin].vtt.cal_C;
    	    CD[c_PpclA].Data = cal_table[t_pin].ppcl.cal_A;
    	    CD[c_PpclB].Data = cal_table[t_pin].ppcl.cal_B;
    	    CD[c_PpclC].Data = cal_table[t_pin].ppcl.cal_C;
    	    CD[c_PpchA].Data = cal_table[t_pin].ppch.cal_A;
    	    CD[c_PpchB].Data = cal_table[t_pin].ppch.cal_B;
    	    CD[c_PpchC].Data = cal_table[t_pin].ppch.cal_C;
    	    CD[c_IsrcHA].Data = cal_table[t_pin].isrc_hi.cal_A;
    	    CD[c_IsrcHB].Data = cal_table[t_pin].isrc_hi.cal_B;
    	    CD[c_IsrcHC].Data = cal_table[t_pin].isrc_hi.cal_C;
    	    CD[c_IsnkHA].Data = cal_table[t_pin].isnk_hi.cal_A;
    	    CD[c_IsnkHB].Data = cal_table[t_pin].isnk_hi.cal_B;
    	    CD[c_IsnkHC].Data = cal_table[t_pin].isnk_hi.cal_C;
    	    CD[c_DifflG].Data = cal_table[t_pin].diffl.gain;
    	    CD[c_DifflO].Data = cal_table[t_pin].diffl.offset;
    	    CD[c_DiffhG].Data = cal_table[t_pin].diffh.gain;
    	    CD[c_DiffhO].Data = cal_table[t_pin].diffh.offset;
    	    CD[c_PFrcA].Data = cal_table[t_pin].ppmuf[EV_PE_FORCEV].cal_A;
    	    CD[c_PFrcB].Data = cal_table[t_pin].ppmuf[EV_PE_FORCEV].cal_B;
    	    CD[c_PFrcC].Data = cal_table[t_pin].ppmuf[EV_PE_FORCEV].cal_C;            
            for (ii = 0; ii < EV_PE_MAX_INDEX; ii++) {
               CD[c_LEnum + (ii << 1)].Data = cal_table[t_pin].ppmum[ii].gain;
               CD[c_LEnum + (ii << 1) + 1].Data = cal_table[t_pin].ppmum[ii].offset;
	    }
    	    CD[c_LvlO].Data  = cal_table[t_pin].lvl.offset;
    	    CD[c_LvslO].Data = cal_table[t_pin].lvsl.offset; 
    	    CD[c_LvhO].Data  = cal_table[t_pin].lvh.offset;
    	    CD[c_LvshO].Data = cal_table[t_pin].lvsh.offset; 
    	    CD[c_LvvO].Data  = cal_table[t_pin].lvv.offset;
    	    CD[c_LvsvO].Data = cal_table[t_pin].lvsv.offset; 
    	    CD[c_LvsA].Data  = cal_table[t_pin].lvs.cal_A;
    	    CD[c_LvsB].Data  = cal_table[t_pin].lvs.cal_B;
    	    CD[c_LvsC].Data  = cal_table[t_pin].lvs.cal_C;
            
	    int loff = c_LEnum + (EV_PE_MAX_INDEX<<1);
	    for (ii = EV_PE_R640nA; ii < EV_PE_MAX_INDEX; ii++) {
	       int cmoff = ii - EV_PE_R640nA;
	       CD[loff + cmoff].Data = cal_table[t_pin].ppmucm[ii].offset;
 	    }
	    for (ii =   EV_PE_FI_R3_2uA; ii < EV_PEPPMU_MAX_INDEX; ii++) {
	       int fioff = ii - EV_PE_FI_R3_2uA;
               CD[c_PIFrcA + (fioff*3)].Data = cal_table[t_pin].ppmuf[ii].cal_A;
               CD[c_PIFrcB + (fioff*3)].Data = cal_table[t_pin].ppmuf[ii].cal_B;
               CD[c_PIFrcC + (fioff*3)].Data = cal_table[t_pin].ppmuf[ii].cal_C;
	    }             
	    boolean DoHeader = boolean (((t_pin & 0xF) == 0) && (t_pin > 0));
	    AF.SaveData (EVc_LEVEL_HANDLE, CD, EV_DIM (CD), DoHeader);
	}
    	CloseFile ();
    }
}

boolean evC_LevelsCalFileMP::
OpenForRead (const char *File, const char *Path)
{
    if (File != NULL) {
    	char buff[256];
	const char *DefStr = ".";
	sprintf (buff, "%s_th%d", File, Head);
	if (Path == NULL)
	    Path = getenv (EVk_cal_path);
	if (Path == NULL)
	    Path = DefStr;
	if (AF.OpenForRead (buff, Path)) {
	    AF.SyncToFile (EVc_LEVEL_HANDLE, LVRec, sizeof (LVRec) / sizeof (evC_CalFileDef));
	    FileOpen = TRUE;
	    return TRUE;
	}
    }
    return FALSE;
}

int evC_LevelsCalFileMP::
LoadData (EVk_levels_cal_m *cal_table, int max_elements)
{
   tr_assert (cal_table != NULL);
   if (FileOpen) {
      evC_CalData CD[EV_DIM (LVRec)];
      int NumRead = 0;
      int NumData = 0;
      int GNum = -1;
      int LVGroupNum = AF.GetGroupNum (EVc_LEVEL_HANDLE);
      while ((GNum = AF.LoadData (CD, NumData)) >= 0) {
         if (GNum == LVGroupNum) {
            tr_assert (CD[0].Sort == c_Pin);
            int t_pin = CD[0].Data.IVal;
            if ((t_pin >= 0) && (t_pin < max_elements)) {
               for (int ii = 1; ii < NumData; ii++) {
                  switch (CD[ii].Sort) {
                     case c_Valid:	cal_table[t_pin].Valid                     = CD[ii].Data.IVal;	break;
                     case c_DvlA:	cal_table[t_pin].dvl.cal_A                 = CD[ii].Data.FVal;	break;
                     case c_DvlB:	cal_table[t_pin].dvl.cal_B                 = CD[ii].Data.FVal;	break;
                     case c_DvlC:	cal_table[t_pin].dvl.cal_C                 = CD[ii].Data.FVal;	break;
                     case c_DvhA:	cal_table[t_pin].dvh.cal_A                 = CD[ii].Data.FVal;	break;
                     case c_DvhB:	cal_table[t_pin].dvh.cal_B                 = CD[ii].Data.FVal;	break;
                     case c_DvhC:	cal_table[t_pin].dvh.cal_C                 = CD[ii].Data.FVal;	break;
                     case c_LvlO:	cal_table[t_pin].lvl.offset                = CD[ii].Data.FVal;  break;
                     case c_LvslO:	cal_table[t_pin].lvsl.offset               = CD[ii].Data.FVal;  break;   
                     case c_LvhO:	cal_table[t_pin].lvh.offset                = CD[ii].Data.FVal;  break;
                     case c_LvshO:	cal_table[t_pin].lvsh.offset               = CD[ii].Data.FVal;  break;   
                     case c_LvvO:	cal_table[t_pin].lvv.offset                = CD[ii].Data.FVal;  break;
                     case c_LvsvO:	cal_table[t_pin].lvsv.offset               = CD[ii].Data.FVal;  break;   
                     case c_LvsA:	cal_table[t_pin].lvs.cal_A                 = CD[ii].Data.FVal;  break;
                     case c_LvsB:	cal_table[t_pin].lvs.cal_B                 = CD[ii].Data.FVal;  break;
                     case c_LvsC:	cal_table[t_pin].lvs.cal_C                 = CD[ii].Data.FVal;  break;
                     case c_CvlA:	cal_table[t_pin].cvl.cal_A                 = CD[ii].Data.FVal;	break;
                     case c_CvlB:	cal_table[t_pin].cvl.cal_B                 = CD[ii].Data.FVal;	break;
                     case c_CvlC:	cal_table[t_pin].cvl.cal_C                 = CD[ii].Data.FVal;	break;
                     case c_CvhA:	cal_table[t_pin].cvh.cal_A                 = CD[ii].Data.FVal;	break;
                     case c_CvhB:	cal_table[t_pin].cvh.cal_B                 = CD[ii].Data.FVal;	break;
                     case c_CvhC:	cal_table[t_pin].cvh.cal_C                 = CD[ii].Data.FVal;	break;
                     case c_RefA:	cal_table[t_pin].ref.cal_A                 = CD[ii].Data.FVal;	break;
                     case c_RefB:	cal_table[t_pin].ref.cal_B                 = CD[ii].Data.FVal;	break;
                     case c_RefC:	cal_table[t_pin].ref.cal_C                 = CD[ii].Data.FVal;	break;
                     case c_IsrcA:	cal_table[t_pin].isrc.cal_A                = CD[ii].Data.FVal;	break;
                     case c_IsrcB:	cal_table[t_pin].isrc.cal_B                = CD[ii].Data.FVal;	break;
                     case c_IsrcC:	cal_table[t_pin].isrc.cal_C                = CD[ii].Data.FVal;	break;
                     case c_IsnkA:	cal_table[t_pin].isnk.cal_A                = CD[ii].Data.FVal;	break;
                     case c_IsnkB:	cal_table[t_pin].isnk.cal_B                = CD[ii].Data.FVal;	break;
                     case c_IsnkC:	cal_table[t_pin].isnk.cal_C                = CD[ii].Data.FVal;	break;
                     case c_TclA:	cal_table[t_pin].tcl.cal_A                 = CD[ii].Data.FVal;	break;
                     case c_TclB:	cal_table[t_pin].tcl.cal_B                 = CD[ii].Data.FVal;	break;
                     case c_TclC:	cal_table[t_pin].tcl.cal_C                 = CD[ii].Data.FVal;	break;
                     case c_TchA:	cal_table[t_pin].tch.cal_A                 = CD[ii].Data.FVal;	break;
                     case c_TchB:	cal_table[t_pin].tch.cal_B                 = CD[ii].Data.FVal;	break;
                     case c_TchC:	cal_table[t_pin].tch.cal_C                 = CD[ii].Data.FVal;	break;
                     case c_VttA:	cal_table[t_pin].vtt.cal_A                 = CD[ii].Data.FVal;	break;
                     case c_VttB:	cal_table[t_pin].vtt.cal_B                 = CD[ii].Data.FVal;	break;
                     case c_VttC:	cal_table[t_pin].vtt.cal_C                 = CD[ii].Data.FVal;	break;
                     case c_PpclA:	cal_table[t_pin].ppcl.cal_A                = CD[ii].Data.FVal;	break;
                     case c_PpclB:	cal_table[t_pin].ppcl.cal_B                = CD[ii].Data.FVal;	break;
                     case c_PpclC:	cal_table[t_pin].ppcl.cal_C                = CD[ii].Data.FVal;	break;
                     case c_PpchA:	cal_table[t_pin].ppch.cal_A                = CD[ii].Data.FVal;	break;
                     case c_PpchB:	cal_table[t_pin].ppch.cal_B                = CD[ii].Data.FVal;	break;
                     case c_PpchC:	cal_table[t_pin].ppch.cal_C                = CD[ii].Data.FVal;  break;
                     case c_IsrcHA:	cal_table[t_pin].isrc_hi.cal_A             = CD[ii].Data.FVal;	break;
                     case c_IsrcHB:	cal_table[t_pin].isrc_hi.cal_B             = CD[ii].Data.FVal;	break;
                     case c_IsrcHC:	cal_table[t_pin].isrc_hi.cal_C             = CD[ii].Data.FVal;	break;
                     case c_IsnkHA:	cal_table[t_pin].isnk_hi.cal_A             = CD[ii].Data.FVal;	break;
                     case c_IsnkHB:	cal_table[t_pin].isnk_hi.cal_B             = CD[ii].Data.FVal;	break;
                     case c_IsnkHC:	cal_table[t_pin].isnk_hi.cal_C             = CD[ii].Data.FVal;	break;
                     case c_DifflG:	cal_table[t_pin].diffl.gain                = CD[ii].Data.FVal;	break;
                     case c_DifflO:	cal_table[t_pin].diffl.offset              = CD[ii].Data.FVal;	break;
                     case c_DiffhG:	cal_table[t_pin].diffh.gain                = CD[ii].Data.FVal;	break;
                     case c_DiffhO:	cal_table[t_pin].diffh.offset              = CD[ii].Data.FVal;	break;
                     case c_PFrcA:	cal_table[t_pin].ppmuf[EV_PE_FORCEV].cal_A = CD[ii].Data.FVal;	break;
                     case c_PFrcB:	cal_table[t_pin].ppmuf[EV_PE_FORCEV].cal_B = CD[ii].Data.FVal;	break;
                     case c_PFrcC:	cal_table[t_pin].ppmuf[EV_PE_FORCEV].cal_C = CD[ii].Data.FVal; 	break;
                     default:
                     if ((CD[ii].Sort >= c_LEnum) && (CD[ii].Sort < (c_LEnum + (ev_pe_max_index * 2)))) {
                        int index = (CD[ii].Sort - c_LEnum) >> 1;
                        if ((CD[ii].Sort - c_LEnum) & 1)
                           cal_table[t_pin].ppmum[index].offset = CD[ii].Data.FVal;
                        else
                           cal_table[t_pin].ppmum[index].gain = CD[ii].Data.FVal;
                     }
                     
                     int loff = c_LEnum + (EV_PE_MAX_INDEX<<1);//start of CM cal factors
                     if ((CD[ii].Sort >= loff) && (CD[ii].Sort < (loff + EV_PE_MAX_INDEX - EV_PE_R640nA))) {
                        int index = (CD[ii].Sort - loff);
                        cal_table[t_pin].ppmucm[index + EV_PE_R640nA].offset = CD[ii].Data.FVal;
                     }
                     
                     if ((CD[ii].Sort >= c_PIFrcA) && (CD[ii].Sort < (c_PIFrcA + ((EV_PEPPMU_MAX_INDEX -  EV_PE_FI_R3_2uA) * 3) ))) {
                        int index = (int)((CD[ii].Sort - c_PIFrcA) / 3);
                        if( ((CD[ii].Sort - c_PIFrcA) % 3) == 0 )
                           cal_table[t_pin].ppmuf[index + EV_PE_FI_R3_2uA].cal_A = CD[ii].Data.FVal;
                        else if( ((CD[ii].Sort - c_PIFrcA) % 3) == 1 )
                           cal_table[t_pin].ppmuf[index + EV_PE_FI_R3_2uA].cal_B = CD[ii].Data.FVal;
                        else
                           cal_table[t_pin].ppmuf[index + EV_PE_FI_R3_2uA].cal_C = CD[ii].Data.FVal;
                     }
                     break;
                  }
               }
               NumRead++;
            }
         }
      }
      CloseFile ();
      return NumRead;
   }
   return 0;
}

void evC_LevelsCalFileMP::
CloseFile ()
{
   if (FileOpen) {
      AF.CloseFile ();
      FileOpen = FALSE;
   }
}


