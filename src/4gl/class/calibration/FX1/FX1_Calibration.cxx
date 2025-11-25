 /**********************************************************************
// Author:   Rajshri Kumar
// Module:   FX1_Calibration.cxx
// Description:
// History: 
//
*************************************************************************///

#include <unistd.h>
#include <FX1_tester_specific.hxx>

#if !defined(CALIBRATION_HXX)
#include <Calibration.hxx>
#endif

#if !defined(TESTER_STRUCT_H)
#include <tester_struct.h>
#endif

#if !defined(RTUS_STUBS_H)
#include <rtus_stubs.h>
#endif


// diana, 5/1/06 - this use to have its own copy of all of the code in
// /vobs/src/4gl/class/calibration/Calibration.cxx - I was making some changes to the
// EVO_Calibration object and discovered this. I could find not tester specific
// reason why this was done. So with approval from the diag cal guys (Mike B. and 
// Nat G.) I made it common again for FX1 (I didn't change the VX6 copy because it is
// no longer built).


/* ***************************************************************************** */
/* evC_LevelsCalFile */
/* ***************************************************************************** */
#include <std_cal.h>

#define EVc_LEVEL_REV		"1.00"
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
    c_SN,
    c_DvlG,
    c_DvlO,
    c_DvhG,
    c_DvhO,
    c_CvlG,
    c_CvlO,
    c_CvhG,
    c_CvhO,
    c_DiffCvlG,
    c_DiffCvlO,
    c_DiffCvhG,
    c_DiffCvhO,
    c_TclG,
    c_TclO,
    c_TchG,
    c_TchO,
    c_VrefG,
    c_VrefO,
    c_VrefH_G,
    c_VrefH_O,
    c_VrefL_G,
    c_VrefL_O,
    c_VtrmG,
    c_VtrmO,
    c_Vtrm_HV_G,
    c_Vtrm_HV_O,
    c_IsrcG,
    c_IsrcO,
    c_IsnkG,
    c_IsnkO,
    c_PglMult,
    c_PpmuFvG,
    c_PpmuFvO,
    c_PpmuFiG,
    c_PpmuFiO,
    c_PpmuMG = c_PpmuFiG + 10,
    c_PpmuMO,
    c_PpclG   = c_PpmuMG + 12,
    c_PpclO,
    c_PpchG,
    c_PpchO,
    c_PpmuCM,
    c_R1 = c_PpmuCM+5,
    c_R2,
    c_R3,
    c_R4,
    c_R5,
    c_Attn_G,
    c_G_DAC_G_0,  //Gain DAC gain segment 0
    c_G_DAC_O_0,  //Gain DAC offset segment 0
    c_G_DAC_G_1,
    c_G_DAC_O_1,
    c_G_DAC_G_2,
    c_G_DAC_O_2,
    c_G_DAC_G_3,
    c_G_DAC_O_3,
    c_O_DAC_G_0,  //Offset DAC gain segment 0
    c_O_DAC_O_0,  //Offset DAC offset segment 0
    c_O_DAC_G_1,
    c_O_DAC_O_1,
    c_O_DAC_G_2,
    c_O_DAC_O_2,
    c_O_DAC_G_3,
    c_O_DAC_O_3,
    c_DacBits  //PECHV DAC bits 11 - 15
};

// String names corresponding to the enum constants in evc_TokenOrder.  Used
// for debugging.
std::string tokenNames[] = 
{
    "c_Pin",
    "c_SN",
    "c_DvlG",
    "c_DvlO",
    "c_DvhG",
    "c_DvhO",
    "c_CvlG",
    "c_CvlO",
    "c_CvhG",
    "c_CvhO",
    "c_DiffCvlG",
    "c_DiffCvlO",
    "c_DiffCvhG",
    "c_DiffCvhO",
    "c_TclG",
    "c_TclO",
    "c_TchG",
    "c_TchO",
    "c_VrefG",
    "c_VrefO",
    "c_VrefH_G",
    "c_VrefH_O",
    "c_VrefL_G",
    "c_VrefL_O",
    "c_VtrmG",
    "c_VtrmO",
    "c_Vtrm_HV_G",
    "c_Vtrm_HV_O",
    "c_IsrcG",
    "c_IsrcO",
    "c_IsnkG",
    "c_IsnkO",
    "c_PglMult",
    "c_PpmuFvG",
    "c_PpmuFvO",
    "c_PpmuFiG",
    "c_PpmuFiO",
    "unused00",
    "unused01",
    "unused02",
    "unused03",
    "unused04",
    "unused05",
    "unused06",
    "unused07",
    "c_PpmuMG = c_PpmuFiG + 10",
    "c_PpmuMO",
    "c_PpclG   = c_PpmuMG + 12",
    "c_PpclO",
    "c_PpchG",
    "c_PpchO",
    "c_PpmuCM",
    "unused08",
    "unused09",
    "unused10",
    "unused11",
    "c_R1 = c_PpmuCM+5",
    "c_R2",
    "c_R3",
    "c_R4",
    "c_R5",
    "c_Attn_G",
    "c_G_DAC_G_0", 
    "c_G_DAC_O_0",
    "c_G_DAC_G_1",
    "c_G_DAC_O_1",
    "c_G_DAC_G_2",
    "c_G_DAC_O_2",
    "c_G_DAC_G_3",
    "c_G_DAC_O_3",
    "c_O_DAC_G_0", 
    "c_O_DAC_O_0",
    "c_O_DAC_G_1",
    "c_O_DAC_O_1",
    "c_O_DAC_G_2",
    "c_O_DAC_O_2",
    "c_O_DAC_G_3",
    "c_O_DAC_O_3",
    "c_DacBits"
};

static struct evC_CalFileDef LVRec[] = {
   { EVc_Decimal,      c_Pin,        EVc_STOK, 		0,   "Pin" },
   { EVc_Decimal,      c_SN,         EVc_CR | EVc_STOK,	0,   "Serial_Num" },
   { EVc_Float,        c_DvlG,       0, 		0,   "DVL_Gain" },
   { EVc_Voltage,      c_DvlO,       0, 		0,   "DVL_Offs" },
   { EVc_Float,        c_DvhG,       0, 		0,   "DVH_Gain" },
   { EVc_Voltage,      c_DvhO,       0, 		0,   "DVH_Offs" },
   { EVc_Float,        c_CvlG,       0, 		0,   "CVL_Gain" },
   { EVc_Voltage,      c_CvlO,       0, 		0,   "CVL_Offs" },
   { EVc_Float,        c_CvhG,       0, 		0,   "CVH_Gain" },
   { EVc_Voltage,      c_CvhO,       EVc_CR,		0,   "CVH_Offs" },
   { EVc_Float,        c_DiffCvlG,   0, 		0,   "Diff_CVL_Gain" },  //PEC-HV/HS Only
   { EVc_Voltage,      c_DiffCvlO,   0, 		0,   "Diff_CVL_Offs" },
   { EVc_Float,        c_DiffCvhG,   0, 		0,   "Diff_CVH_Gain" },
   { EVc_Voltage,      c_DiffCvhO,   0, 		0,   "Diff_CVH_Offs" },
   { EVc_Float,        c_TclG,       0, 		0,   "TCL_Gain" },
   { EVc_Voltage,      c_TclO,       0, 		0,   "TCL_Offs" },
   { EVc_Float,        c_TchG,       0, 		0,   "TCH_Gain" },
   { EVc_Voltage,      c_TchO,       EVc_CR, 		0,   "TCH_Offs" },
   { EVc_Float,        c_VrefG,      0, 		0,   "VREF_Gain" },
   { EVc_Voltage,      c_VrefO,      0, 		0,   "VREF_Offs" },
   { EVc_Float,        c_VrefH_G,    0, 		0,   "VREFH_Gain" },
   { EVc_Voltage,      c_VrefH_O,    0, 		0,   "VREFH_Offs" },
   { EVc_Float,        c_VrefL_G,    0, 		0,   "VREFL_Gain" },
   { EVc_Voltage,      c_VrefL_O,    0, 		0,   "VREFL_Offs" },
   { EVc_Float,        c_VtrmG,      0,                 0,   "VTERM_Gain" },
   { EVc_Voltage,      c_VtrmO,      EVc_CR,            0,   "VTERM_Offs" },
   { EVc_Float,        c_Vtrm_HV_G,  0,                 0,   "VTERM_HV_Gain" },
   { EVc_Voltage,      c_Vtrm_HV_O,  0,                 0,   "VTERM_HV_Offs" },
   { EVc_Float,        c_IsrcG,      0, 		0,   "ISRC_Gain" },
   { EVc_Current,      c_IsrcO,      0, 		0,   "ISRC_Offs" },
   { EVc_Float,        c_IsnkG,      0, 		0,   "ISNK_Gain" },
   { EVc_Current,      c_IsnkO,      0, 		0,   "ISNK_Offs" },
   { EVc_Decimal,      c_PglMult,    EVc_CR, 		0,   "PGL_Mult" },
   { EVc_Float,        c_PpmuFvG,    0, 		0,   "PPMUFV_Gain" },
   { EVc_Voltage,      c_PpmuFvO,    0, 		0,   "PPMUFV_Offs" },
   { EVc_Float,        c_PpmuFiG,    0, 		0,   "P25mA_FI_Gain" },
   { EVc_Current,      c_PpmuFiO,    0, 		0,   "P25mA_FI_Offs" },
   { EVc_Float,        c_PpmuFiG+2,  0, 		0,   "P2mA_FI_Gain" },
   { EVc_Current,      c_PpmuFiO+2,  0, 		0,   "P2mA_FI_Offs" },
   { EVc_Float,        c_PpmuFiG+4,  0, 		0,   "P200uA_FI_Gain" },
   { EVc_Current,      c_PpmuFiO+4,  EVc_CR, 		0,   "P200uA_FI_Offs" },
   { EVc_Float,        c_PpmuFiG+6,  0, 		0,   "P20uA_FI_Gain" },
   { EVc_Current,      c_PpmuFiO+6,  0, 		0,   "P20uA_FI_Offs" },
   { EVc_Float,        c_PpmuFiG+8,  0, 		0,   "P2uA_FI_Gain" },
   { EVc_Current,      c_PpmuFiO+8,  0, 		0,   "P2uA_FI_Offs" },
   { EVc_Float,        c_PpmuMG,     0, 		0,   "PPMUMV_Gain" },
   { EVc_Voltage,      c_PpmuMO,     0, 		0,   "PPMUMV_Offs" },
   { EVc_Float,        c_PpmuMG+2,   0, 		0,   "P25mA_MI_Gain" },
   { EVc_Current,      c_PpmuMO+2,   EVc_CR, 		0,   "P25mA_MI_Offs" },
   { EVc_Float,        c_PpmuMG+4,   0, 		0,   "P2mA_MI_Gain" },
   { EVc_Current,      c_PpmuMO+4,   0, 		0,   "P2mA_MI_Offs" },
   { EVc_Float,        c_PpmuMG+6,   0, 		0,   "P200uA_MI_Gain" },
   { EVc_Current,      c_PpmuMO+6,   0, 		0,   "P200uA_MI_Offs" },
   { EVc_Float,        c_PpmuMG+8,   0, 		0,   "P20uA_MI_Gain" },
   { EVc_Current,      c_PpmuMO+8,   0,	        	0,   "P20uA_MI_Offs" },
   { EVc_Float,        c_PpmuMG+10,  0, 		0,   "P2uA_MI_Gain" },
   { EVc_Current,      c_PpmuMO+10,  EVc_CR, 		0,   "P2uA_MI_Offs" },
   { EVc_Float,        c_PpclG,      0, 		0,   "PPCL_Gain" },
   { EVc_Voltage,      c_PpclO,      0, 		0,   "PPCL_Offs" },
   { EVc_Float,        c_PpchG,      0, 		0,   "PPCH_Gain" },
   { EVc_Voltage,      c_PpchO,      0, 		0,   "PPCH_Offs" },  
   { EVc_Current,      c_PpmuCM,     0, 		0,   "P25mA_CM" },
   { EVc_Current,      c_PpmuCM+1,   0, 		0,   "P2mA_CM" },
   { EVc_Current,      c_PpmuCM+2,   0, 		0,   "P200uA_CM" },
   { EVc_Current,      c_PpmuCM+3,   EVc_CR, 		0,   "P20uA_CM" },
   { EVc_Current,      c_PpmuCM+4,   0, 		0,   "P2uA_CM" }, 
   { EVc_Resistor,      c_R1,        0, 		0,   "CalRes1" }, 
   { EVc_Resistor,      c_R2,        0, 		0,   "CalRes2" }, 
   { EVc_Resistor,      c_R3,        0, 		0,   "CalRes3" }, 
   { EVc_Resistor,      c_R4,        0, 		0,   "CalRes4" }, 
   { EVc_Resistor,      c_R5,        0, 		0,   "CalRes5" }, 
   { EVc_Float,         c_Attn_G,         EVc_CR,	0,   "Attn_Gain" },      //PEC-HV Only
   { EVc_Float,         c_G_DAC_G_0,      0, 		0,   "Gain_DAC_0_Gn" },  //PEC-HV Only
   { EVc_Voltage,       c_G_DAC_O_0,      0, 		0,   "Gain_DAC_0_Of" },
   { EVc_Float,         c_G_DAC_G_1,      0, 		0,   "Gain_DAC_1_Gn" },
   { EVc_Voltage,       c_G_DAC_O_1,      0, 		0,   "Gain_DAC_1_Of" },
   { EVc_Float,         c_G_DAC_G_2,      0, 		0,   "Gain_DAC_2_Gn" },
   { EVc_Voltage,       c_G_DAC_O_2,      0, 		0,   "Gain_DAC_2_Of" },
   { EVc_Float,         c_G_DAC_G_3,      0, 		0,   "Gain_DAC_3_Gn" },
   { EVc_Voltage,       c_G_DAC_O_3,      EVc_CR,	0,   "Gain_DAC_3_Of" },
   { EVc_Float,         c_O_DAC_G_0,      0, 		0,   "Offs_DAC_0_Gn" },
   { EVc_Voltage,       c_O_DAC_O_0,      0, 		0,   "Offs_DAC_0_Of" },
   { EVc_Float,         c_O_DAC_G_1,      0, 		0,   "Offs_DAC_1_Gn" },
   { EVc_Voltage,       c_O_DAC_O_1,      0, 		0,   "Offs_DAC_1_Of" },
   { EVc_Float,         c_O_DAC_G_2,      0, 		0,   "Offs_DAC_2_Gn" },
   { EVc_Voltage,       c_O_DAC_O_2,      0, 		0,   "Offs_DAC_2_Of" },
   { EVc_Float,         c_O_DAC_G_3,      0, 		0,   "Offs_DAC_3_Gn" },
   { EVc_Voltage,       c_O_DAC_O_3,      EVc_CR,	0,   "Offs_DAC_3_Of" },
   { EVc_Hex,           c_DacBits,        0, 		0,   "DAC_Bits_11_15" },  //PEC-HV ONLY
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
    AF.AddGroup (EVc_LEVEL_HANDLE, LVRec, sizeof (LVRec) / sizeof (evC_CalFileDef));
}

boolean evC_LevelsCalFile::
OpenForWrite (const char *File, const char *Path)
{
    if (File != NULL) {
    	char buff[256];
	const char *DefStr = ".";
	sprintf (buff, "%s", File);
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
   int32 range = 0;//for now using the FX card since it has the largest number of ranges


    if (FileOpen) {
    	tr_assert (cal_table != NULL || num_elements < 1);
    	evC_CalData CD[EV_DIM (LVRec)];
    	int ii = 0; 

    	int MEM_max_index = 0; 
    	int FI_max_index = 0;
 
    	for ( ii = 0; ii < EV_DIM (LVRec); ii++)
	    CD[ii].Sort = LVRec[ii].Sort;
    	for (int t_pin = 0; t_pin < num_elements; t_pin++) {    

	   MEM_max_index = PEPMEM_range[range].stop - PEPMEM_range[range].start;
	   FI_max_index  = PEPPMUFI_range[range].stop - PEPPMUFI_range[range].start;

    	    CD[c_Pin].Data = t_pin;
    	    CD[c_SN].Data =   cal_table[t_pin].serialNum;
    	    CD[c_DvlG].Data = cal_table[t_pin].dvl.gain;
    	    CD[c_DvlO].Data = cal_table[t_pin].dvl.offset;
    	    CD[c_DvhG].Data = cal_table[t_pin].dvh.gain;
    	    CD[c_DvhO].Data = cal_table[t_pin].dvh.offset;
    	    CD[c_CvlG].Data = cal_table[t_pin].cvl.gain;
    	    CD[c_CvlO].Data = cal_table[t_pin].cvl.offset;
    	    CD[c_CvhG].Data = cal_table[t_pin].cvh.gain;
    	    CD[c_CvhO].Data = cal_table[t_pin].cvh.offset;

            //PEC-HV Only
            CD[c_DiffCvlG].Data = cal_table[t_pin].diffl.gain;
            CD[c_DiffCvlO].Data = cal_table[t_pin].diffl.offset;
            CD[c_DiffCvhG].Data = cal_table[t_pin].diffh.gain;
            CD[c_DiffCvhO].Data = cal_table[t_pin].diffh.offset;
            CD[c_Attn_G].Data = cal_table[t_pin].attnGain.gain;

    	    CD[c_TclG].Data = cal_table[t_pin].tcl.gain;
    	    CD[c_TclO].Data = cal_table[t_pin].tcl.offset;
    	    CD[c_TchG].Data = cal_table[t_pin].tch.gain;
    	    CD[c_TchO].Data = cal_table[t_pin].tch.offset;

    	    CD[c_VrefG].Data = cal_table[t_pin].vref.gain;
    	    CD[c_VrefO].Data = cal_table[t_pin].vref.offset;
    	    CD[c_VrefL_G].Data = cal_table[t_pin].vrefL.gain;
    	    CD[c_VrefL_O].Data = cal_table[t_pin].vrefL.offset;
    	    CD[c_VrefH_G].Data = cal_table[t_pin].vrefH.gain;
    	    CD[c_VrefH_O].Data = cal_table[t_pin].vrefH.offset;

    	    CD[c_VtrmG].Data = cal_table[t_pin].vtrm.gain;
    	    CD[c_VtrmO].Data = cal_table[t_pin].vtrm.offset;
    	    CD[c_Vtrm_HV_G].Data = cal_table[t_pin].vtrmHV.gain;
    	    CD[c_Vtrm_HV_O].Data = cal_table[t_pin].vtrmHV.offset;

    	    CD[c_IsrcG].Data = cal_table[t_pin].isrc.gain;
    	    CD[c_IsrcO].Data = cal_table[t_pin].isrc.offset;
    	    CD[c_IsnkG].Data = cal_table[t_pin].isnk.gain;
    	    CD[c_IsnkO].Data = cal_table[t_pin].isnk.offset;
            CD[c_PglMult].Data = cal_table[t_pin].pglMult;

    	    CD[c_PpmuFvG].Data = cal_table[t_pin].ppmufv.gain;
    	    CD[c_PpmuFvO].Data = cal_table[t_pin].ppmufv.offset;
            
            for (ii = 0; ii < FI_max_index; ii++) {
               CD[c_PpmuFiG + (ii<<1)].Data = cal_table[t_pin].ppmufi[ii].gain;
               CD[c_PpmuFiG + (ii<<1) + 1].Data = cal_table[t_pin].ppmufi[ii].offset;
	    }
            for (ii = 0; ii < MEM_max_index; ii++) {
               CD[c_PpmuMG + (ii<<1)].Data = cal_table[t_pin].ppmum[ii].gain;
               CD[c_PpmuMG + (ii<<1) + 1].Data = cal_table[t_pin].ppmum[ii].offset;
	    }
    	    CD[c_PpclG].Data = cal_table[t_pin].ppcl.gain;
    	    CD[c_PpclO].Data = cal_table[t_pin].ppcl.offset;
    	    CD[c_PpchG].Data = cal_table[t_pin].ppch.gain;
    	    CD[c_PpchO].Data = cal_table[t_pin].ppch.offset;
         
            for (ii = 0; ii < FI_max_index; ii++) {
               CD[c_PpmuCM + ii].Data = cal_table[t_pin].ppmucm[ii].offset;
            }

    	    CD[c_R1].Data = cal_table[t_pin].calR1.offset;
    	    CD[c_R2].Data = cal_table[t_pin].calR2.offset;
    	    CD[c_R3].Data = cal_table[t_pin].calR3.offset;
    	    CD[c_R4].Data = cal_table[t_pin].calR4.offset;
    	    CD[c_R5].Data = cal_table[t_pin].calR5.offset;

            CD[c_G_DAC_G_0].Data = cal_table[t_pin].GainDAC[0].gain;
            CD[c_G_DAC_O_0].Data = cal_table[t_pin].GainDAC[0].offset;
            CD[c_O_DAC_G_0].Data = cal_table[t_pin].OffsDAC[0].gain;
            CD[c_O_DAC_O_0].Data = cal_table[t_pin].OffsDAC[0].offset;
            CD[c_G_DAC_G_1].Data = cal_table[t_pin].GainDAC[1].gain;
            CD[c_G_DAC_O_1].Data = cal_table[t_pin].GainDAC[1].offset;
            CD[c_O_DAC_G_1].Data = cal_table[t_pin].OffsDAC[1].gain;
            CD[c_O_DAC_O_1].Data = cal_table[t_pin].OffsDAC[1].offset;
            CD[c_G_DAC_G_2].Data = cal_table[t_pin].GainDAC[2].gain;
            CD[c_G_DAC_O_2].Data = cal_table[t_pin].GainDAC[2].offset;
            CD[c_O_DAC_G_2].Data = cal_table[t_pin].OffsDAC[2].gain;
            CD[c_O_DAC_O_2].Data = cal_table[t_pin].OffsDAC[2].offset;
            CD[c_G_DAC_G_3].Data = cal_table[t_pin].GainDAC[3].gain;
            CD[c_G_DAC_O_3].Data = cal_table[t_pin].GainDAC[3].offset;
            CD[c_O_DAC_G_3].Data = cal_table[t_pin].OffsDAC[3].gain;
            CD[c_O_DAC_O_3].Data = cal_table[t_pin].OffsDAC[3].offset;

//            if (ev_ts->UserConfig.FX_BoardChan_Map[t_pin] == EVb_PECFXHV)
//               printf("Channel %d DAC bits = 0x%X\n", t_pin, cal_table[t_pin].DAC_Bits);
            CD[c_DacBits].Data = cal_table[t_pin].DAC_Bits;
             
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
	sprintf (buff, "%s", File);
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

namespace {
#ifdef DEBUG
  bool const dbgprint(true);
#else
  bool const dbgprint(false);
#endif
};

static void debugPrintF(int pin, int const calItem, int const calIndex, double const fval)
{
  if (dbgprint)
    cout << "pin " << pin << " " << ((calItem < sizeof(tokenNames)/sizeof(std::string)) ? tokenNames[calItem] : "CalItem is outside the bounds of tokenNames") << " errorFound ii = " << calIndex <<
      ", Data.FVal = " << fval << endl;
}

int evC_LevelsCalFile::
LoadData (EVk_levels_cal_t *cal_table, int max_elements)
{

    tr_assert (cal_table != NULL);
    if (FileOpen) {
        evC_CalData CD[EV_DIM (LVRec)];
        memset(reinterpret_cast<void*>(CD), 0, EV_DIM (LVRec) * sizeof(evC_CalData));
        for (int jj = 0; jj < EV_DIM (LVRec); jj++)
           CD[jj].Sort = -1;
        int NumRead = 0;
        int NumData = 0;
        int GNum = -1;
        int LVGroupNum = AF.GetGroupNum (EVc_LEVEL_HANDLE);
        boolean errorFound = FALSE;
        while ((GNum = AF.LoadData (CD, NumData)) >= 0) {
           if (GNum == LVGroupNum) {
              tr_assert (CD[0].Sort == c_Pin);
              int t_pin = CD[0].Data.IVal;
              if ((t_pin >= 0) && (t_pin < max_elements)) {
                 for (int ii = 1; ii < NumData; ii++) {
                    switch (CD[ii].Sort) {
                        case c_SN:	cal_table[t_pin].serialNum = CD[ii].Data.IVal; break;

                        case c_DvlG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].dvl.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_DvlO:	cal_table[t_pin].dvl.offset = CD[ii].Data.FVal;		                        break;

                        case c_DvhG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].dvh.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_DvhO:	cal_table[t_pin].dvh.offset = CD[ii].Data.FVal;		                        break;

                        case c_CvlG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].cvl.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_CvlO:	cal_table[t_pin].cvl.offset = CD[ii].Data.FVal;		             break;

                        case c_CvhG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].cvh.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_CvhO:	cal_table[t_pin].cvh.offset = CD[ii].Data.FVal;		             break;

                        //PEC-HV/HS Only
                        case c_DiffCvlG:
                           if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].diffl.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;
                           break;
                        case c_DiffCvlO:
                           cal_table[t_pin].diffl.offset = CD[ii].Data.FVal;
                           break;

                        case c_DiffCvhG:
                           if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].diffh.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;
                           break;
                        case c_DiffCvhO:
                           cal_table[t_pin].diffh.offset = CD[ii].Data.FVal;
                           break;

                        //PEC-HV Only
                        case c_Attn_G:
                           if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].attnGain.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;
                           break;

                        case c_TclG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].tcl.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_TclO:	cal_table[t_pin].tcl.offset = CD[ii].Data.FVal;		                        break;
                        case c_TchG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].tch.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_TchO:	cal_table[t_pin].tch.offset = CD[ii].Data.FVal;		                        break;

                        case c_VrefG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].vref.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;   break;
                        case c_VrefO:	cal_table[t_pin].vref.offset = CD[ii].Data.FVal;	                        break;

                        //PEC-HV Only
                        case c_VrefL_G:
                           if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].vrefL.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;
                           break;
                        case c_VrefL_O:
                           cal_table[t_pin].vrefL.offset = CD[ii].Data.FVal;
                           break;

                        //PEC-HV Only
                        case c_VrefH_G:
                           if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].vrefH.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;
                           break;
                        case c_VrefH_O:
                           cal_table[t_pin].vrefH.offset = CD[ii].Data.FVal;
                           break;

                        case c_VtrmG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].vtrm.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;   break;
                        case c_VtrmO:	cal_table[t_pin].vtrm.offset = CD[ii].Data.FVal;	                        break;

                        //PEC-HS Only
                        case c_Vtrm_HV_G:
                           if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].vtrmHV.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;
                           break;
                        case c_Vtrm_HV_O:
                           cal_table[t_pin].vtrmHV.offset = CD[ii].Data.FVal;
                           break;

                        case c_IsrcG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].isrc.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;   break;
                        case c_IsrcO:	cal_table[t_pin].isrc.offset = CD[ii].Data.FVal;	                        break; 
                        case c_IsnkG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].isnk.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;	break;
                        case c_IsnkO:	cal_table[t_pin].isnk.offset = CD[ii].Data.FVal;	                        break;

                        //PEC-HV Only
                        case c_PglMult:  
                        cal_table[t_pin].pglMult =  CD[ii].Data.IVal;
                        break;

                        //PPMU Clamps
                        case c_PpclG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].ppcl.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;	break;
                        case c_PpclO:	cal_table[t_pin].ppcl.offset = CD[ii].Data.FVal;	                        break;
                        case c_PpchG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].ppch.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;	break;
                        case c_PpchO:	cal_table[t_pin].ppch.offset = CD[ii].Data.FVal;                                break;

                        //PPMU Force Voltage
                        case c_PpmuFvG:	if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                                        cal_table[t_pin].ppmufv.gain = (errorFound)? 1.0 : CD[ii].Data.FVal;	break;
                        case c_PpmuFvO:	cal_table[t_pin].ppmufv.offset = CD[ii].Data.FVal;	                        break;

                        //PPMU Cal resistors
                        case c_R1:	cal_table[t_pin].calR1.offset = CD[ii].Data.FVal;	                        break;
                        case c_R2:	cal_table[t_pin].calR2.offset = CD[ii].Data.FVal;	                        break;
                        case c_R3:	cal_table[t_pin].calR3.offset = CD[ii].Data.FVal;	                        break;
                        case c_R4:	cal_table[t_pin].calR4.offset = CD[ii].Data.FVal;	                        break;
                        case c_R5:	cal_table[t_pin].calR5.offset = CD[ii].Data.FVal;	                        break;

                        //PECHV Gain DAC cal values
                        case c_G_DAC_G_0: if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].GainDAC[0].gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_G_DAC_O_0: cal_table[t_pin].GainDAC[0].offset = CD[ii].Data.FVal;       break;
                        case c_G_DAC_G_1: if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].GainDAC[1].gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_G_DAC_O_1: cal_table[t_pin].GainDAC[1].offset = CD[ii].Data.FVal;       break;
                        case c_G_DAC_G_2: if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].GainDAC[2].gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_G_DAC_O_2: cal_table[t_pin].GainDAC[2].offset = CD[ii].Data.FVal;       break;
                        case c_G_DAC_G_3: if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].GainDAC[3].gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_G_DAC_O_3: cal_table[t_pin].GainDAC[3].offset = CD[ii].Data.FVal;       break;

                        //PECHV Offset DAC cal values
                        case c_O_DAC_G_0: if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].OffsDAC[0].gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_O_DAC_O_0: cal_table[t_pin].OffsDAC[0].offset = CD[ii].Data.FVal;       break;
                        case c_O_DAC_G_1: if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].OffsDAC[1].gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_O_DAC_O_1: cal_table[t_pin].OffsDAC[1].offset = CD[ii].Data.FVal;       break;
                        case c_O_DAC_G_2: if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].OffsDAC[2].gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_O_DAC_O_2: cal_table[t_pin].OffsDAC[2].offset = CD[ii].Data.FVal;       break;
                        case c_O_DAC_G_3: if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                           cal_table[t_pin].OffsDAC[3].gain = (errorFound)? 1.0 : CD[ii].Data.FVal;    break;
                        case c_O_DAC_O_3: cal_table[t_pin].OffsDAC[3].offset = CD[ii].Data.FVal;       break;

                        //PECHV Gain DAC upper bit cal values
                        case c_DacBits: cal_table[t_pin].DAC_Bits = CD[c_DacBits].Data.IVal;  break;

                        default:
                        if ((CD[ii].Sort >= c_PpmuFiG) && (CD[ii].Sort <= (c_PpmuFiO+8))) {
                           int index = (CD[ii].Sort - c_PpmuFiG) >> 1;
                           if ((CD[ii].Sort - c_PpmuFiG) & 1)
                              cal_table[t_pin].ppmufi[index].offset = CD[ii].Data.FVal;
                           else{
                              if(CD[ii].Data.FVal < 0.001)  {
                                  errorFound = TRUE;
                                  debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                        }
                              cal_table[t_pin].ppmufi[index].gain = (errorFound)? 1.0 : CD[ii].Data.FVal;
                           }
                        }
                        if ((CD[ii].Sort >= c_PpmuMG) && (CD[ii].Sort <= (c_PpmuMO+10))) {
                           int index = (CD[ii].Sort - c_PpmuMG) >> 1;
                           if ((CD[ii].Sort - c_PpmuMG) & 1)
                              cal_table[t_pin].ppmum[index].offset = CD[ii].Data.FVal;
                           else{
                              if(CD[ii].Data.FVal < 0.001)  {
                                errorFound = TRUE;
                                debugPrintF(t_pin, CD[ii].Sort, ii, CD[ii].Data.FVal);
                               }
                              cal_table[t_pin].ppmum[index].gain = (errorFound)? 1.0 : CD[ii].Data.FVal;
                           }
                        }
                        if ((CD[ii].Sort >= c_PpmuCM) && (CD[ii].Sort < (c_PpmuCM + 5))) {
                           int index = (CD[ii].Sort - c_PpmuCM);
                           cal_table[t_pin].ppmucm[index].offset = CD[ii].Data.FVal;
                        }
                        break;
                    }  // switch CD[ii].Sort 
                 }
                 NumRead++;
              }
           }
	}
        if(errorFound){
           printf("Levels Calibration file corrupt - Please recalibrate system.\n");
           tr_error_handler (ERR_EVERROR , STD_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, "Levels Calibration file corrupt - Please recalibrate system.");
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








