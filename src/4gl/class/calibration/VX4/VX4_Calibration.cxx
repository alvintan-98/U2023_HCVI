/**********************************************************************
// Author:   Rajshri Kumar
// Module:   VX4_Calibration.cxx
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

#define EVc_LEVEL_REV		"4.00"
#define EVc_LEVEL_HANDLE	"Levels"
#define EVc_BOARD_HANDLE	"BoardInfo"

evC_LevelsCalFile::
evC_LevelsCalFile (int test_head) : AF (), Head (test_head), FileOpen (FALSE)
{
}

evC_LevelsCalFile::
~evC_LevelsCalFile ()
{
    if (FileOpen)
	CloseFile ();
}

enum evc_TokenOrder {
    c_Pin,
    c_Valid,
    c_DvlG,
    c_DvlO,
    c_DvhG,
    c_DvhO,
    c_CvlG,
    c_CvlO,
    c_CvhG,
    c_CvhO,
    c_DifflG,
    c_DifflO,
    c_DiffhG,
    c_DiffhO,
    c_TclG,
    c_TclO,
    c_TchG,
    c_TchO,
    c_IsrcG,
    c_IsrcO,
    c_IsrcHG,
    c_IsrcHO,
    c_IsnkG,
    c_IsnkO,
    c_IsnkHG,
    c_IsnkHO,
    c_RefG,
    c_RefO,
    c_PFrcG,
    c_PFrcO,
#if 0
    c_LEnum,
    c_VtermG = c_LEnum+20,
    c_VtermO
#elif defined(VX4) || defined(VX6)
    c_LEnum,
    c_PIFrcG = c_LEnum + 28,
    c_PIFrcO,
    c_VttG = c_LEnum + 36,
    c_VttO,
    c_PpclG,
    c_PpclO,
    c_PpchG,
    c_PpchO,
//    c_LvlG,
    c_LvlO, 
//    c_LvslG,
    c_LvslO, 
//    c_LvhG, 
    c_LvhO, 
//    c_LvshG, 
    c_LvshO, 
//    c_LvvG, 
    c_LvvO, 
//    c_LvsvG, 
    c_LvsvO, 
    c_LvsG, 
    c_LvsO 
#else    
    c_LEnum,
    c_PIFrcG = c_LEnum + 28,
    c_PIFrcO
#endif

};

static struct evC_CalFileDef LVRec[] = {
    { EVc_Decimal,      c_Pin,      EVc_STOK, 		0,   "Pin" },
    { EVc_Decimal,	c_Valid,    EVc_CR | EVc_STOK,	0,   "Valid" },
    { EVc_Float,        c_DvlG,     0, 			0,   "DVL_Gain" },
    { EVc_Voltage,      c_DvlO,     0, 			0,   "DVL_Offs" },
    { EVc_Float,        c_DvhG,     0, 			0,   "DVH_Gain" },
    { EVc_Voltage,      c_DvhO,     0, 			0,   "DVH_Offs" },
    { EVc_Float,        c_CvlG,     0, 			0,   "CVL_Gain" },
    { EVc_Voltage,      c_CvlO,     0, 			0,   "CVL_Offs" },
    { EVc_Float,        c_CvhG,     0, 			0,   "CVH_Gain" },
    { EVc_Voltage,      c_CvhO,     EVc_CR,		0,   "CVH_Offs" },
    { EVc_Float,        c_DifflG,   0, 			0,   "DIFFL_Gain" },
    { EVc_Voltage,      c_DifflO,   0, 			0,   "DIFFL_Offs" },
    { EVc_Float,        c_DiffhG,   0, 			0,   "DIFFH_Gain" },
    { EVc_Voltage,      c_DiffhO,   0, 			0,   "DIFFH_Offs" },
    { EVc_Float,        c_TclG,     0, 			0,   "TCL_Gain" },
    { EVc_Voltage,      c_TclO,     0, 			0,   "TCL_Offs" },
    { EVc_Float,        c_TchG,     0, 			0,   "TCH_Gain" },
    { EVc_Voltage,      c_TchO,     EVc_CR, 		0,   "TCH_Offs" },
    { EVc_Float,        c_IsrcG,    0, 			0,   "ISRC_Gain" },
    { EVc_Current,      c_IsrcO,    0, 			0,   "ISRC_Offs" },
    { EVc_Float,        c_IsrcHG,   0, 			0,   "ISRC_GainHi" },
    { EVc_Current,      c_IsrcHO,   0, 			0,   "ISRC_OffsHi" },
    { EVc_Float,        c_IsnkG,    0, 			0,   "ISNK_Gain" },
    { EVc_Current,      c_IsnkO,    0, 			0,   "ISNK_Offs" },
    { EVc_Float,        c_IsnkHG,   0, 			0,   "ISNK_GainHi" },
    { EVc_Current,      c_IsnkHO,   EVc_CR, 		0,   "ISNK_OffsHi" },
    { EVc_Float,        c_RefG,     0, 			0,   "VREF_Gain" },
    { EVc_Voltage,      c_RefO,     0, 			0,   "VREF_Offs" },
    { EVc_Float,        c_PFrcG,    0, 			0,   "PPMUF_Gain" },
    { EVc_Voltage,      c_PFrcO,    0, 			0,   "PPMUF_Offs" },
#if 0 || defined (VX6)

    { EVc_Float,        c_LEnum+0,  0, 			0,   "P11V_Gain" },
    { EVc_Voltage,      c_LEnum+1,  0, 			0,   "P11V_Offs" },
    { EVc_Float,        c_LEnum+2,  0, 			0,   "P5V_Gain" },
    { EVc_Voltage,      c_LEnum+3,  EVc_CR, 		0,   "P5V_Offs" },
    { EVc_Float,        c_LEnum+4,  0, 			0,   "P640nA_Gain" },
    { EVc_Current,      c_LEnum+5,  0, 			0,   "P640nA_Offs" },
    { EVc_Float,        c_LEnum+6,  0, 			0,   "P3_2uA_Gain" },
    { EVc_Current,      c_LEnum+7,  0, 			0,   "P3_2uA_Offs" },
    { EVc_Float,        c_LEnum+8,  0, 			0,   "P16uA_Gain" },
    { EVc_Current,      c_LEnum+9,  0, 			0,   "P16uA_Offs" },
    { EVc_Float,        c_LEnum+10, 0, 			0,   "P80uA_Gain" },
    { EVc_Current,      c_LEnum+11, EVc_CR, 		0,   "P80uA_Offs" },
    { EVc_Float,        c_LEnum+12, 0, 			0,   "P400uA_Gain" },
    { EVc_Current,      c_LEnum+13, 0, 			0,   "P400uA_Offs" },
    { EVc_Float,        c_LEnum+14, 0, 			0,   "P2mA_Gain" },
    { EVc_Current,      c_LEnum+15, 0, 			0,   "P2mA_Offs" },
    { EVc_Float,        c_LEnum+16, 0, 			0,   "P10mA_Gain" },
    { EVc_Current,      c_LEnum+17, 0, 			0,   "P10mA_Offs" },
    { EVc_Float,        c_LEnum+18, 0, 			0,   "P50mA_Gain" },
    { EVc_Current,      c_LEnum+19, EVc_CR, 		0,   "P50mA_Offs" },
    { EVc_Current,      c_LEnum+20, 0, 			0,   "P640nA_CM" },
    { EVc_Current,      c_LEnum+21, 0, 			0,   "P3_2uA_CM" },
    { EVc_Current,      c_LEnum+22, 0, 			0,   "P16uA_CM" },
    { EVc_Current,      c_LEnum+23, 0, 			0,   "P80uA_CM" },
    { EVc_Current,      c_LEnum+24, 0, 			0,   "P400uA_CM" },
    { EVc_Current,      c_LEnum+25, 0, 			0,   "P2mA_CM" },
    { EVc_Current,      c_LEnum+26, 0, 			0,   "P10mA_CM" },
    { EVc_Current,      c_LEnum+27, EVc_CR,		0,   "P50mA_CM" },
    { EVc_Float,        c_PIFrcG,   0, 			0,   "P3_2uA_FI_Gain" },
    { EVc_Current,      c_PIFrcO,   0, 			0,   "P3_2uA_FI_Offs" },
    { EVc_Float,        c_PIFrcG+2, 0, 			0,   "P80uA_FI_Gain" },
    { EVc_Current,      c_PIFrcO+2, 0, 			0,   "P80uA_FI_Offs" },
    { EVc_Float,        c_PIFrcG+4, 0, 			0,   "P2mA_FI_Gain" },
    { EVc_Current,      c_PIFrcO+4, 0, 			0,   "P2mA_FI_Offs" },
    { EVc_Float,        c_PIFrcG+6, 0, 			0,   "P50mA_FI_Gain" },
    { EVc_Current,      c_PIFrcO+6, EVc_CR,		0,   "P50mA_FI_Offs" },
    { EVc_Float,        c_VttG,     0, 			0,   "Vtt_Gain" },
    { EVc_Voltage,      c_VttO,     0, 			0,   "Vtt_Offs" },
    { EVc_Float,        c_PpclG,    0, 			0,   "PPCL_Gain" },
    { EVc_Voltage,      c_PpclO,    0, 			0,   "PPCL_Offs" },
    { EVc_Float,        c_PpchG,    0, 			0,   "PPCH_Gain" },
    { EVc_Voltage,      c_PpchO,    0, 			0,   "PPCH_Offs" },  
    { EVc_Voltage,      c_LvlO,     0,			0,   "LVL_Offs" },
//    { EVc_Float,        c_LvslG,    0,	   	        0,   "LVSL_Gain" },
    { EVc_Voltage,      c_LvslO,    EVc_CR, 		        0,   "LVSL_Offs" },  
    { EVc_Voltage,      c_LvhO,     0, 			0,   "LVH_Offs" },
//    { EVc_Float,        c_LvshG,    0, 		        0,   "LVSH_Gain" },
    { EVc_Voltage,      c_LvshO,    0, 			0,   "LVSH_Offs" },  
    { EVc_Voltage,      c_LvvO,     0, 			0,   "LVV_Offs" },
//    { EVc_Float,        c_LvsvG,    0, 			0,   "LVSV_Gain" },
    { EVc_Voltage,      c_LvsvO,    0,  		0,   "LVSV_Offs" },  
    { EVc_Float,        c_LvsG,     0, 			0,   "LVSWNG_Gain" },
    { EVc_Voltage,      c_LvsO,     0, 			0,   "LVSWNG_Offs" },
#else
    { EVc_Float,        c_LEnum+0,  0, 			0,   "P20V_Gain" },
    { EVc_Voltage,      c_LEnum+1,  0, 			0,   "P20V_Offs" },
    { EVc_Float,        c_LEnum+2,  0, 			0,   "P5V_Gain" },
    { EVc_Voltage,      c_LEnum+3,  EVc_CR, 		0,   "P5V_Offs" },
    { EVc_Float,        c_LEnum+4,  0, 			0,   "P300nA_Gain" },
    { EVc_Current,      c_LEnum+5,  0, 			0,   "P300nA_Offs" },
    { EVc_Float,        c_LEnum+6,  0, 			0,   "P1uA_Gain" },
    { EVc_Current,      c_LEnum+7,  0, 			0,   "P1uA_Offs" },
    { EVc_Float,        c_LEnum+8,  0, 			0,   "P5uA_Gain" },
    { EVc_Current,      c_LEnum+9,  0, 			0,   "P5uA_Offs" },
    { EVc_Float,        c_LEnum+10, 0, 			0,   "P20uA_Gain" },
    { EVc_Current,      c_LEnum+11, EVc_CR, 		0,   "P20uA_Offs" },
    { EVc_Float,        c_LEnum+12, 0, 			0,   "P78uA_Gain" },
    { EVc_Current,      c_LEnum+13, 0, 			0,   "P78uA_Offs" },
    { EVc_Float,        c_LEnum+14, 0, 			0,   "P312uA_Gain" },
    { EVc_Current,      c_LEnum+15, 0, 			0,   "P312uA_Offs" },
    { EVc_Float,        c_LEnum+16, 0, 			0,   "P1mA_Gain" },
    { EVc_Current,      c_LEnum+17, 0, 			0,   "P1mA_Offs" },
    { EVc_Float,        c_LEnum+18, 0, 			0,   "P5mA_Gain" },

#if 0
    { EVc_Current,      c_LEnum+19, EVc_CR, 		0,   "P5mA_Offs" },
    { EVc_Float,        c_VtermG,   0,                  0,   "VTERM_Gain" },
    { EVc_Voltage,      c_VtermO,   0,                  0,   "VTERM_Offs" },
#else
    { EVc_Current,      c_LEnum+19, 0, 			0,   "P5mA_Offs" },
#endif
#endif
};

static struct evC_CalFileDef SNRec[] = {
    { EVc_Decimal,      0,      EVc_STOK, 		0,   "Pin" },
    { EVc_Hex,        	1,      EVc_STOK, 		0,   "SerialNo" },
};

void evC_LevelsCalFile::
GenHeader ()
{
    char buff[512];
    sprintf (buff, "Levels Calibration file for test head: %d, Tester type: %s",
	Head, EV_NS(evR_get_tester_name (ev_ts -> UserConfig.tester_type)));
    AF.SetDescription (buff);
    AF.SetRevision (EVc_LEVEL_REV);
    AF.SetBuildID (EV_NS(ev_GetBuildId()));
    AF.AddGroup (EVc_LEVEL_HANDLE, LVRec, sizeof (LVRec) / sizeof (evC_CalFileDef));
//    AF.AddGroup (EVc_BOARD_HANDLE, SNRec, sizeof (SNRec) / sizeof (evC_CalFileDef));
}

boolean evC_LevelsCalFile::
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

void evC_LevelsCalFile::
SaveData (const EVk_levels_cal_t *cal_table, int num_elements)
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
    	    CD[c_DvlG].Data = cal_table[t_pin].dvl.gain;
    	    CD[c_DvlO].Data = cal_table[t_pin].dvl.offset;
    	    CD[c_DvhG].Data = cal_table[t_pin].dvh.gain;
    	    CD[c_DvhO].Data = cal_table[t_pin].dvh.offset;
    	    CD[c_CvlG].Data = cal_table[t_pin].cvl.gain;
    	    CD[c_CvlO].Data = cal_table[t_pin].cvl.offset;
    	    CD[c_CvhG].Data = cal_table[t_pin].cvh.gain;
    	    CD[c_CvhO].Data = cal_table[t_pin].cvh.offset;
    	    CD[c_RefG].Data = cal_table[t_pin].ref.gain;
    	    CD[c_RefO].Data = cal_table[t_pin].ref.offset;
    	    CD[c_IsrcG].Data = cal_table[t_pin].isrc.gain;
    	    CD[c_IsrcO].Data = cal_table[t_pin].isrc.offset;
    	    CD[c_IsnkG].Data = cal_table[t_pin].isnk.gain;
    	    CD[c_IsnkO].Data = cal_table[t_pin].isnk.offset;
    	    CD[c_TclG].Data = cal_table[t_pin].tcl.gain;
    	    CD[c_TclO].Data = cal_table[t_pin].tcl.offset;
    	    CD[c_TchG].Data = cal_table[t_pin].tch.gain;
    	    CD[c_TchO].Data = cal_table[t_pin].tch.offset;
#if defined(VX4) || defined(VX6)
    	    CD[c_VttG].Data = cal_table[t_pin].vtt.gain;
    	    CD[c_VttO].Data = cal_table[t_pin].vtt.offset;
    	    CD[c_PpclG].Data = cal_table[t_pin].ppcl.gain;
    	    CD[c_PpclO].Data = cal_table[t_pin].ppcl.offset;
    	    CD[c_PpchG].Data = cal_table[t_pin].ppch.gain;
    	    CD[c_PpchO].Data = cal_table[t_pin].ppch.offset;
#endif
    	    CD[c_IsrcHG].Data = cal_table[t_pin].isrc_hi.gain;
    	    CD[c_IsrcHO].Data = cal_table[t_pin].isrc_hi.offset;
    	    CD[c_IsnkHG].Data = cal_table[t_pin].isnk_hi.gain;
    	    CD[c_IsnkHO].Data = cal_table[t_pin].isnk_hi.offset;
    	    CD[c_DifflG].Data = cal_table[t_pin].diffl.gain;
    	    CD[c_DifflO].Data = cal_table[t_pin].diffl.offset;
    	    CD[c_DiffhG].Data = cal_table[t_pin].diffh.gain;
    	    CD[c_DiffhO].Data = cal_table[t_pin].diffh.offset;
#if 0 || 0
    	    CD[c_PFrcG].Data = cal_table[t_pin].ppmuf.gain;
    	    CD[c_PFrcO].Data = cal_table[t_pin].ppmuf.offset;
#else
    	    CD[c_PFrcG].Data = cal_table[t_pin].ppmuf[EV_PE_FORCEV].gain;
    	    CD[c_PFrcO].Data = cal_table[t_pin].ppmuf[EV_PE_FORCEV].offset;            
#endif
            for (ii = 0; ii < EV_PE_MAX_INDEX; ii++) {
               CD[c_LEnum + (ii << 1)].Data = cal_table[t_pin].ppmum[ii].gain;
               CD[c_LEnum + (ii << 1) + 1].Data = cal_table[t_pin].ppmum[ii].offset;
	    }
#if 0
            CD[c_VtermG].Data = cal_table[t_pin].vterm.gain;
            CD[c_VtermO].Data = cal_table[t_pin].vterm.offset;
#elif defined(VX4) || defined(VX6)
    	    CD[c_LvlO].Data  = cal_table[t_pin].lvl.offset;
    	    CD[c_LvslO].Data = cal_table[t_pin].lvsl.offset; 
    	    CD[c_LvhO].Data  = cal_table[t_pin].lvh.offset;
    	    CD[c_LvshO].Data = cal_table[t_pin].lvsh.offset; 
    	    CD[c_LvvO].Data  = cal_table[t_pin].lvv.offset;
    	    CD[c_LvsvO].Data = cal_table[t_pin].lvsv.offset; 
    	    CD[c_LvsG].Data  = cal_table[t_pin].lvs.gain;
    	    CD[c_LvsO].Data  = cal_table[t_pin].lvs.offset;
            
	    int loff = c_LEnum + (EV_PE_MAX_INDEX<<1);
	    for (ii = EV_PE_R640nA; ii < EV_PE_MAX_INDEX; ii++) {
	       int cmoff = ii - EV_PE_R640nA;
	       CD[loff + cmoff].Data = cal_table[t_pin].ppmucm[ii].offset;
 	    }
	    for (ii =   EV_PE_FI_R3_2uA; ii < EV_PEPPMU_MAX_INDEX; ii++) {
	       int fioff = ii - EV_PE_FI_R3_2uA;
               CD[c_PIFrcG + (fioff<<1)].Data = cal_table[t_pin].ppmuf[ii].gain;
               CD[c_PIFrcO + (fioff<<1)].Data = cal_table[t_pin].ppmuf[ii].offset;
	    }             
#endif
	    boolean DoHeader = boolean (((t_pin & 0xF) == 0) && (t_pin > 0));
	    AF.SaveData (EVc_LEVEL_HANDLE, CD, EV_DIM (CD), DoHeader);
	}
    	CloseFile ();
    }
}

boolean evC_LevelsCalFile::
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

int evC_LevelsCalFile::
LoadData (EVk_levels_cal_t *cal_table, int max_elements)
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
			case c_Valid:	cal_table[t_pin].Valid = CD[ii].Data.IVal;		break;
    			case c_DvlG:	cal_table[t_pin].dvl.gain = CD[ii].Data.FVal;		break;
    			case c_DvlO:	cal_table[t_pin].dvl.offset = CD[ii].Data.FVal;		break;
    			case c_DvhG:	cal_table[t_pin].dvh.gain = CD[ii].Data.FVal;		break;
    			case c_DvhO:	cal_table[t_pin].dvh.offset = CD[ii].Data.FVal;		break;
#if defined(VX4) || defined(VX6)
    			case c_LvlO:	cal_table[t_pin].lvl.offset  = CD[ii].Data.FVal;        break;
			case c_LvslO:	cal_table[t_pin].lvsl.offset = CD[ii].Data.FVal;        break;   
    			case c_LvhO:	cal_table[t_pin].lvh.offset  = CD[ii].Data.FVal;        break;
			case c_LvshO:	cal_table[t_pin].lvsh.offset = CD[ii].Data.FVal;        break;   
    			case c_LvvO:	cal_table[t_pin].lvv.offset  = CD[ii].Data.FVal;        break;
			case c_LvsvO:	cal_table[t_pin].lvsv.offset = CD[ii].Data.FVal;        break;   
			case c_LvsG:	cal_table[t_pin].lvs.gain    = CD[ii].Data.FVal;        break;
			case c_LvsO:	cal_table[t_pin].lvs.offset  = CD[ii].Data.FVal;        break;
#endif
                        case c_CvlG:	cal_table[t_pin].cvl.gain = CD[ii].Data.FVal;		break;
    			case c_CvlO:	cal_table[t_pin].cvl.offset = CD[ii].Data.FVal;		break;
    			case c_CvhG:	cal_table[t_pin].cvh.gain = CD[ii].Data.FVal;		break;
    			case c_CvhO:	cal_table[t_pin].cvh.offset = CD[ii].Data.FVal;		break;
    			case c_RefG:	cal_table[t_pin].ref.gain = CD[ii].Data.FVal;		break;
    			case c_RefO:	cal_table[t_pin].ref.offset = CD[ii].Data.FVal;		break;
    			case c_IsrcG:	cal_table[t_pin].isrc.gain = CD[ii].Data.FVal;		break;
    			case c_IsrcO:	cal_table[t_pin].isrc.offset = CD[ii].Data.FVal;	break;
    			case c_IsnkG:	cal_table[t_pin].isnk.gain = CD[ii].Data.FVal;		break;
    			case c_IsnkO:	cal_table[t_pin].isnk.offset = CD[ii].Data.FVal;	break;
    			case c_TclG:	cal_table[t_pin].tcl.gain = CD[ii].Data.FVal;		break;
    			case c_TclO:	cal_table[t_pin].tcl.offset = CD[ii].Data.FVal;		break;
    			case c_TchG:	cal_table[t_pin].tch.gain = CD[ii].Data.FVal;		break;
                        case c_TchO:	cal_table[t_pin].tch.offset = CD[ii].Data.FVal;		break;
#if defined(VX4) || defined(VX6)
                        case c_VttG:	cal_table[t_pin].vtt.gain = CD[ii].Data.FVal;		break;
                        case c_VttO:	cal_table[t_pin].vtt.offset = CD[ii].Data.FVal;		break;
                        case c_PpclG:	cal_table[t_pin].ppcl.gain = CD[ii].Data.FVal;		break;
                        case c_PpclO:	cal_table[t_pin].ppcl.offset = CD[ii].Data.FVal;	break;
                        case c_PpchG:	cal_table[t_pin].ppch.gain = CD[ii].Data.FVal;		break;
                        case c_PpchO:	cal_table[t_pin].ppch.offset = CD[ii].Data.FVal;        break;
#endif
    			case c_IsrcHG:	cal_table[t_pin].isrc_hi.gain = CD[ii].Data.FVal;	break;
    			case c_IsrcHO:	cal_table[t_pin].isrc_hi.offset = CD[ii].Data.FVal;	break;
    			case c_IsnkHG:	cal_table[t_pin].isnk_hi.gain = CD[ii].Data.FVal;	break;
    			case c_IsnkHO:	cal_table[t_pin].isnk_hi.offset = CD[ii].Data.FVal;	break;
    			case c_DifflG:	cal_table[t_pin].diffl.gain = CD[ii].Data.FVal;		break;
    			case c_DifflO:	cal_table[t_pin].diffl.offset = CD[ii].Data.FVal;	break;
    			case c_DiffhG:	cal_table[t_pin].diffh.gain = CD[ii].Data.FVal;		break;
    			case c_DiffhO:	cal_table[t_pin].diffh.offset = CD[ii].Data.FVal;	break;
#if 0 || 0
                        case c_PFrcG:	cal_table[t_pin].ppmuf.gain = CD[ii].Data.FVal;		break;
                        case c_PFrcO:	cal_table[t_pin].ppmuf.offset = CD[ii].Data.FVal;	break;
#else
                        case c_PFrcG:	cal_table[t_pin].ppmuf[EV_PE_FORCEV].gain = CD[ii].Data.FVal;		break;
                        case c_PFrcO:	cal_table[t_pin].ppmuf[EV_PE_FORCEV].offset = CD[ii].Data.FVal; 	break;
#endif                           
#if 0
                        case c_VtermG:  cal_table[t_pin].vterm.gain = CD[ii].Data.FVal;         break;
                        case c_VtermO:  cal_table[t_pin].vterm.offset = CD[ii].Data.FVal;       break;
#endif
			default:
			    if ((CD[ii].Sort >= c_LEnum) && (CD[ii].Sort < (c_LEnum + (ev_pe_max_index * 2)))) {
				int index = (CD[ii].Sort - c_LEnum) >> 1;
				if ((CD[ii].Sort - c_LEnum) & 1)
				    cal_table[t_pin].ppmum[index].offset = CD[ii].Data.FVal;
				else
				    cal_table[t_pin].ppmum[index].gain = CD[ii].Data.FVal;
			    }
#if 0 || defined (VX6)

                            int loff = c_LEnum + (EV_PE_MAX_INDEX<<1);//start of CM cal factors
			    if ((CD[ii].Sort >= loff) && (CD[ii].Sort < (loff + EV_PE_MAX_INDEX - EV_PE_R640nA))) {
                               int index = (CD[ii].Sort - loff);
                               cal_table[t_pin].ppmucm[index + EV_PE_R640nA].offset = CD[ii].Data.FVal;
			    }

                            if ((CD[ii].Sort >= c_PIFrcG) && (CD[ii].Sort < (c_PIFrcG + ((EV_PEPPMU_MAX_INDEX -  EV_PE_FI_R3_2uA) * 2) ))) {
                               int index = (CD[ii].Sort - c_PIFrcG) >> 1;
                               if ((CD[ii].Sort - c_PIFrcG) & 1)
                                  cal_table[t_pin].ppmuf[index + EV_PE_FI_R3_2uA].offset = CD[ii].Data.FVal;
                               else
                                  cal_table[t_pin].ppmuf[index + EV_PE_FI_R3_2uA].gain = CD[ii].Data.FVal;
                            }
#endif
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

void evC_LevelsCalFile::
CloseFile ()
{
   if (FileOpen) {
	AF.CloseFile ();
	FileOpen = FALSE;
   }
}

