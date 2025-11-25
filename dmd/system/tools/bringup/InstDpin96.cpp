// InstDpin96.cpp: implementation of the CSCInstDpin96 class.
//
//////////////////////////////////////////////////////////////////////
#include "string.h"

#ifndef EMULATOR
#include "UtilImpl.h"
#include <string>
#endif

#include <assert.h>
#include <wx/thread.h>
#include <iostream>
#include <wx/log.h>

//#define  TEST_TIME
#ifdef TEST_TIME
#include <wx/timer.h>
#include <fstream>
using
    std::ofstream;
#endif //TEST_TIME
using namespace
    std;

#include "RegisterMap.h"
#include "RegCommand.h"
#include "Tester.h"
#include "wx/string.h"
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include "BringupFrame.h"
#include "Dpin96Pate.h"

#ifdef __WXGTK__
#endif //__WXGTK__

#include "DPIN96_BI.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace LTXC;

// Choose one of the above two incr values, depending on which
// access port we are using.
// 
#define DIRECT_ACCESS_ALT


#if defined(DIRECT_ACCESS_ALT)
//  The 'alt" address is used to work-around a bug in the BI firmware.
#define VLC_CACHE_ADDR        A_VMC_VLC_DIRECT_ACCESS_0  
#define CLC_CACHE_ADDR        A_VMC_CLC_DIRECT_ACCESS_0  
#define VMC_CACHE_INCREMENT   (8)
#else
#define VLC_CACHE_ADDR        A_VMC_VLC_DIRECT_ACCESS
#define CLC_CACHE_ADDR        A_VMC_CLC_DIRECT_ACCESS  
#define VMC_CACHE_INCREMENT   (4)
#endif


#if defined(DEVICE_DRIVER)

#include "DPIN96CardImp.h"
#include <set>
#include <sstream>                      // ostream
#include <iosfwd>                       // stream classes
#include <iomanip>                      // stream manipulators
#include <time.h>
#include <fstream>                      // ofstream, ifsream
#include <vector>
#include <map>
#include "climits"


using namespace  csc;
using namespace  csc_rt;

#endif //DEVICE_DRIVER


#define DPIN96_IO_CHNL              3072        /* Number of normal channels per system   */
#define DPIN96_VPM_SYS_DEF_SIG_Start   3200

#define NON_BI_START_ADDR 0x800000
#define IS_COMMON_ADDR(x) ((x) >= NON_BI_START_ADDR && (x) <= CSCRegisterMap::m_uiAsicsMaxAddr )
typedef unsigned int (*AsicChipsPtr)[OMNI_ASICS];
typedef unsigned int *
    UintPrt;

IMPLEMENT_DYNAMIC_CLASS(CSCInstDpin96, CSCInstrument)

     int
         RegInd::m_NULL = -1;

     int
         RegInd::m_OM_CH_REG;
     int
         RegInd::m_IC_CH_REG;

     int
         RegInd::m_TG_TS_RAM_A;
     int
         RegInd::m_TG_FS_RAM_A;
     int
         RegInd::m_MC_RST;      // 0x800000
     int
         RegInd::m_MC_VEC_WDTH; // 0x801060
     int
         RegInd::m_MC_VEC_XOR_MOD;      // 0x800058 //0x802008

     int
         RegInd::m_MC_DM_INIT;  // 0x803000
     int
         RegInd::m_MC_DM_STAT;  // 0x803018
     int
         RegInd::m_MC_DM_MCRO;  // 0x803048

#if defined(DPIN96_REV_B)
     int
         RegInd::m_MC_DM_ADD_MIN;       // 0x80301C
     int
         RegInd::m_MC_DM_ADD_MIN_LD;    // 0x800C0C //Sr 0x80301D
#else
     int
         RegInd::sm_MC_DM_ADD_START_MAIN;
     int
         RegInd::sm_MC_DM_ADD_START_LD;

     int
         RegInd::sm_MC_CACHE_PIPE_CONTROL;
     int
         RegInd::sm_MC_STOP;
#endif

     int
         RegInd::m_MC_DM_RD_DAT;        // 0xB80000
     int
         RegInd::m_MC_DM_WR_DAT;        // 0xB00000

     int
         RegInd::m_MC_SM_STAT;  // 0x804034
     int
         RegInd::m_MC_SM_ADD_MIN;       // 0x804014
     int
         RegInd::m_MC_SM_ADD_MIN_LD;    // 0x804020
     int
         RegInd::m_MC_SM_SEL;   // 0x804000
     int
         RegInd::m_MC_SM_RD_DAT;        // 0xA80000
     int
         RegInd::m_MC_SM_WR_DAT;        // 0xA00000

     int RegInd::sm_VMC_RST;     
	 int RegInd::sm_VMC_VLC_CSR;	
	 int RegInd::sm_VMC_VLD_PTR;	
	 int RegInd::sm_VMC_VLC_DIRECT_ACCESS;	

	 int RegInd::sm_VMC_CLC_CSR;	
	 int RegInd::sm_VMC_CLC_PTR;	
	 int RegInd::sm_VMC_CLC_DIRECT_ACCESS;	

   int
       RegInd::sm_VMC_CGEN_INPUT_FILTER_CSR;     //AA
     int
         RegInd::m_PG_FLG0;
     int
         RegInd::m_PG_FLG1;
     int
         RegInd::m_PG_FLG_EN0;
     int
         RegInd::m_PG_FLG_EN1;
     int
         RegInd::m_PG_LC0;
     int
         RegInd::m_PG_LC1;
     int
         RegInd::m_PG_LC2;
     int
         RegInd::m_PG_LC3;

     int
         RegInd::m_PG_URAM0;
     int
         RegInd::m_UR_BRA_CG_S0;
     int
         RegInd::m_UR_BRA_CG_S1;
     int
         RegInd::m_UR_BRA_ADD;
     int
         RegInd::m_UR_BRA_FLG;
     int
         RegInd::m_UR_BRA_LC0;
     int
         RegInd::m_UR_BRA_LC1;
     int
         RegInd::m_UR_BRA_LC2;
     int
         RegInd::m_UR_BRA_LC3;
     int
         RegInd::m_UR_OPC;
     int
         RegInd::m_PG_URAM1;
     int
         RegInd::m_UR_CGAX_INV;
     int
         RegInd::m_UR_CGAX_MAIN;
     int
         RegInd::m_UR_CGAX_ALT;
     int
         RegInd::m_UR_CGAY_INV;
     int
         RegInd::m_UR_CGAY_MAIN;
     int
         RegInd::m_UR_CGAY_ALT;
     int
         RegInd::m_UR_CGAZ_INV;
     int
         RegInd::m_UR_CGAZ_MAIN;
     int
         RegInd::m_UR_CGAZ_ALT;
     int
         RegInd::m_UR_CGA_LK;
     int
         RegInd::m_UR_CGBX_INV;
     int
         RegInd::m_UR_CGBX_MAIN;
     int
         RegInd::m_UR_CGBX_ALT;
     int
         RegInd::m_PG_URAM2;
     int
         RegInd::m_UR_CGBY_INV;
     int
         RegInd::m_UR_CGBY_MAIN;
     int
         RegInd::m_UR_CGBY_ALT;
     int
         RegInd::m_UR_CGBZ_INV;
     int
         RegInd::m_UR_CGBZ_MAIN;
     int
         RegInd::m_UR_CGBZ_ALT;
     int
         RegInd::m_UR_CGB_LK;
     int
         RegInd::m_UR_CGCX_INV;
     int
         RegInd::m_UR_CGCX_MAIN;
     int
         RegInd::m_UR_CGCX_ALT;
     int
         RegInd::m_UR_CGCY_INV;
     int
         RegInd::m_UR_CGCY_MAIN;
     int
         RegInd::m_UR_CGCY_ALT;
     int
         RegInd::m_PG_URAM3;
     int
         RegInd::m_UR_CGCZ_INV;
     int
         RegInd::m_UR_CGCZ_MAIN;
     int
         RegInd::m_UR_CGCZ_ALT;
     int
         RegInd::m_UR_CGC_LK;
     int
         RegInd::m_UR_CGDX_INV;
     int
         RegInd::m_UR_CGDX_MAIN;
     int
         RegInd::m_UR_CGDX_ALT;
     int
         RegInd::m_UR_CGDY_INV;
     int
         RegInd::m_UR_CGDY_MAIN;
     int
         RegInd::m_UR_CGDY_ALT;
     int
         RegInd::m_UR_CGDZ_INV;
     int
         RegInd::m_UR_CGDZ_MAIN;
     int
         RegInd::m_UR_CGDZ_ALT;
     int
         RegInd::m_PG_URAM4;
     int
         RegInd::m_UR_CGD_LK;
     int
         RegInd::m_UR_CGEX_INV;
     int
         RegInd::m_UR_CGEX_MAIN;
     int
         RegInd::m_UR_CGEX_ALT;
     int
         RegInd::m_UR_CGEY_INV;
     int
         RegInd::m_UR_CGEY_MAIN;
     int
         RegInd::m_UR_CGEY_ALT;
     int
         RegInd::m_UR_CGEZ_INV;
     int
         RegInd::m_UR_CGEZ_MAIN;
     int
         RegInd::m_UR_CGEZ_ALT;
     int
         RegInd::m_UR_CGE_LK;
     int
         RegInd::m_UR_CGFX_MAIN;
     int
         RegInd::m_PG_URAM5;
     int
         RegInd::m_UR_CGFX_INV;
     int
         RegInd::m_UR_CGFX_ALT;
     int
         RegInd::m_UR_CGFY_INV;
     int
         RegInd::m_UR_CGFY_MAIN;
     int
         RegInd::m_UR_CGFY_ALT;
     int
         RegInd::m_UR_CGFZ_INV;
     int
         RegInd::m_UR_CGFZ_MAIN;
     int
         RegInd::m_UR_CGFZ_ALT;
     int
         RegInd::m_UR_CGF_LK;
     int
         RegInd::m_UR_LD_CGA;
     int
         RegInd::m_UR_LD_CGB;
     int
         RegInd::m_UR_LD_CGC;
     int
         RegInd::m_UR_LD_CGD;
     int
         RegInd::m_UR_LD_CGE;
     int
         RegInd::m_UR_LD_CGF;
     int
         RegInd::m_UR_LD_CG_X;
     int
         RegInd::m_UR_LD_CG_Y;
     int
         RegInd::m_UR_LD_CG_Z;
     int
         RegInd::m_UR_LD_LC3;
     int
         RegInd::m_PG_URAM6;
     int
         RegInd::m_UR_LD_DAT0;
     int
         RegInd::m_PG_URAM7;
     int
         RegInd::m_UR_LD_DAT1;
     int
         RegInd::m_UR_LD_EN;
     int
         RegInd::m_UR_LD_EOC;
     int
         RegInd::m_UR_REF_BRA_EN;
     int
         RegInd::m_UR_RPT;
     int
         RegInd::m_UR_STOP;
     int
         RegInd::m_UR_CG_CMPX;
     int
         RegInd::m_UR_CG_CMPY;
     int
         RegInd::m_UR_CG_CMPZ;
     int
         RegInd::m_UR_TS;
     int
         RegInd::m_UR_SS;
     int
         RegInd::m_PG_URAM8;
     int
         RegInd::m_UR_STOP_FAIL;
     int
         RegInd::m_UR_STOP_MAT;
     int
         RegInd::m_UR_BRA_MAT;
     int
         RegInd::m_UR_BRA_NO_MAT;
     int
         RegInd::m_UR_PF_EN;
     int
         RegInd::m_UR_SCOP;
     int
         RegInd::m_UR_STV;
     int
         RegInd::m_UR_IGNF;
     int
         RegInd::m_UR_LVM_EN;
     int
         RegInd::m_UR_DS_M;
     int
         RegInd::m_UR_STOP_BRA;
     int
         RegInd::m_UR_HLD;
     int
         RegInd::m_UR_BRA_HLD;
     int
         RegInd::m_UR_BRA_NO_CG;
     int
         RegInd::m_UR_BRA_NO_FLG;
     int
         RegInd::m_UR_BRA_NO_LC3;
     int
         RegInd::m_UR_BRA_NO_LC2;
     int
         RegInd::m_UR_BRA_NO_LC1;
     int
         RegInd::m_UR_BRA_NO_LC0;
     int
         RegInd::m_UR_BRA_NO_PF;
     int
         RegInd::m_UR_BRA_NO_SF;
     int
         RegInd::m_UR_FC_A_EN;
     int
         RegInd::m_UR_FC_A_RST;
     int
         RegInd::m_UR_FC_B_EN;
     int
         RegInd::m_UR_FC_B_RST;
     int
         RegInd::m_PG_URAM9;
     int
         RegInd::m_PG_URAM10;
     int
         RegInd::m_PG_URAM11;
     int
         RegInd::m_UR_DS_N;
     int
         RegInd::m_UR_ADD_M;
     int
         RegInd::m_UR_ADD_N;
     int
         RegInd::m_UR_DAT_M;
     int
         RegInd::m_UR_DAT_N;
     int
         RegInd::m_UR_CG_INV_EOC;
     int
         RegInd::m_UR_BRA_PF;
     int
         RegInd::m_UR_BRA_SF;
     int
         RegInd::m_UR_STOP_NO_BRA;
     int
         RegInd::m_UR_BRA_ANC_BZ;
     int
         RegInd::m_UR_BRA_NO_ANC_BZ;
     int
         RegInd::m_UR_BRA_LVM;
     int
         RegInd::m_UR_BRA_NO_LVM;
     int
         RegInd::m_UR_BRA_INV;
     int
         RegInd::m_UR_LVM_CNTR_EN;
     int
         RegInd::m_UR_DBM_EN;
     int
         RegInd::m_UR_ECR_EN;
     int
         RegInd::m_PG_URAM12;
     int
         RegInd::m_UR_MAT;
     int
         RegInd::m_UR_BRA_CG;
     int
         RegInd::m_UR_LD_OPC;
     int
         RegInd::m_UR_EM_CFG_SEL;
     int
         RegInd::m_UR_BRA_DRAM_BZ;
     int
         RegInd::m_UR_BRA_NO_DRAM_BZ;
     int
         RegInd::m_UR_REF_LD_EN;
     int
         RegInd::m_UR_REF_CNT_EN;
     int
         RegInd::m_UR_BRA_EM0_ECR;
     int
         RegInd::m_UR_BRA_NO_EM0_ECR;
     int
         RegInd::m_UR_BRA_EM1_ECR;
     int
         RegInd::m_UR_BRA_NO_EM1_ECR;
     int
         RegInd::m_PG_URAM13;
     int
         RegInd::m_UR_RST_LC0;
     int
         RegInd::m_UR_RST_LC1;
     int
         RegInd::m_UR_RST_LC2;
     int
         RegInd::m_UR_RST_LC3;
     int
         RegInd::m_UR_RST_MAT;
     int
         RegInd::m_UR_BRA_BLK0;
     int
         RegInd::m_UR_BRA_NO_BLK0;
     int
         RegInd::m_UR_EMU_MEM_SEL;
     int
         RegInd::m_UR_BRA_BLK1;
     int
         RegInd::m_UR_BRA_NO_BLK1;
     int
         RegInd::m_UR_BRA_MDF;
     int
         RegInd::m_UR_BRA_NO_MDF;
     int
         RegInd::m_UR_MD_MDF_SEL;
     int
         RegInd::m_UR_MD_SET_SEL;
     int
         RegInd::m_UR_MD_SET_EN;
     int
         RegInd::m_UR_CYC_CNT_EN;
     int
         RegInd::m_UR_FS;

	 int RegInd::m_PG_URAM_ADD;

     int
         RegInd::m_PG_HST_RAM_ALL;
     int
         RegInd::m_PG_HST_ADD;
     int
         RegInd::m_PG_HST_CYC_CNTR;
     int
         RegInd::m_PG_HST_DAT0;
     int
         RegInd::m_PG_HST_ADD_M0;
     int
         RegInd::m_PG_HST_DAT1;
     int
         RegInd::m_PG_HST_ADD_M1;
     int
         RegInd::m_PG_HST_ADD_N0;
     int
         RegInd::m_PG_HST_DAT2;
     int
         RegInd::m_PG_HST_ADD_N1;
     int
         RegInd::m_PG_HST_DAT_M0;
     int
         RegInd::m_PG_HST_DAT3;
     int
         RegInd::m_PG_HST_DAT_M1;
     int
         RegInd::m_PG_HST_DAT_N0;
     int
         RegInd::m_PG_HST_DAT4;
     int
         RegInd::m_PG_HST_DAT_N1;
     int
         RegInd::m_PG_HST_STK;
     int
         RegInd::m_PG_HST_ARM_YES;
     int
         RegInd::m_PG_HST_TRIG_YES;
     int
         RegInd::m_PG_HST_SP0;
     int
         RegInd::m_PG_HST_SP1;
     int
         RegInd::m_PG_HST_LC0;
     int
         RegInd::m_PG_HST_LC1;
     int
         RegInd::m_PG_HST_LC2;
     int
         RegInd::m_PG_HST_LC3;
     int
         RegInd::m_PG_HST_LVM_ADD;
     int
         RegInd::m_PG_HST_LVM_CYC;
     int
         RegInd::m_PG_HST_MAT_URAM;
     int
         RegInd::m_PG_HST_URAM;
     int
         RegInd::m_PG_HST_MAT;
     int
         RegInd::m_PG_HST_OVER;
     int
         RegInd::m_PG_HST_REF;
     int
         RegInd::m_PG_HST_DUT_FAIL;
     int
         RegInd::m_PG_HST_DEAD_DUT;
     int
         RegInd::m_PG_HST_RPT;
     int
         RegInd::m_PG_HST_MOD_SOF;
     int
         RegInd::m_PG_HST_STOP_CNTR;
     int
         RegInd::m_PG_HST_MOD_STV;
     int
         RegInd::m_TG_HST_RAM;
     int
         RegInd::m_TG_HST_ADD;
     int
         RegInd::m_TG_FMT_LOG_RAM0;     //SB
     int
         RegInd::m_TG_FMT_LOG_RAM1;     //SB

     int
         RegInd::m_PE_PPMU_EXT_F_S;
     int
         RegInd::m_EN_EXT_F;
     int
         RegInd::m_EN_EXT_SENSE;
     int
         RegInd::sm_SEL_EXT_SENSE;
     int
         RegInd::sm_SEL_EXT_DAC;
     int
         RegInd::sm_PE_PPMU_CFG;
     int
         RegInd::sm_PE_FI_FV;
     int
         RegInd::sm_PE_MI_MV;
     int
         RegInd::sm_PE_PPMU_LOOP;
     int
         RegInd::sm_PE_PPMU_SEL_MU;
     int
         RegInd::sm_PE_PPMU_SEL_MV;
     int
         RegInd::sm_PE_CL_EN;
     int
         RegInd::sm_PE_PPMU_EN;
     int
         RegInd::sm_PE_PPMU_DIAG;
     int
         RegInd::sm_SEL_MU_DIAG;
     int
         RegInd::sm_PE_SEL_RT_SV_CPU;   //SB
     int
         RegInd::sm_PE_CPU_SV;  //SB
     int
         RegInd::sm_PE_CENT_MNTR;
     int
         RegInd::sm_PE_MON_OE;
     int
         RegInd::sm_PE_SEL_MON;

     int
         RegInd::sm_PE_PPMU_IR;

     int
         RegInd::sm_PE_LVL_V_FI;
     int
         RegInd::sm_PE_LVL_V_FV;
     int
         RegInd::sm_PE_LVL_V_CL_LO;
     int
         RegInd::sm_PE_LVL_V_CL_HI;
	  int
		  RegInd::sm_BI_SCOP_MUX_A;
	  int
		  RegInd::sm_BI_SCOP_MUX_B;

	  int RegInd::sm_PG_ECR_ADD_MX;
	  int RegInd::sm_IC_DCM_TRANSFER_CSR0;
	  int RegInd::sm_IC_DCM_SCRAM_PSB_ENABLE;
	  int RegInd::sm_IC_DCM_SCRAM_PSB_ENABLE2;
	  int RegInd::sm_IC_DCM_SCRAM_REMAP_VALUE;
	  int RegInd::sm_IC_DCM_SCRAM_REMAP_VALUE2;
	  int RegInd::sm_IC_DCM_SCRAM_CSR1;

	  int RegInd::sm_VMC_FW_REV;


     const int
         CSCInstDpin96::m_MC_VEC_XOR_OFF = 0x0;
     const int
         CSCInstDpin96::m_MC_DRAM_MACRO_SABC = 0x0;
     const int
         CSCInstDpin96::m_MC_DRAM_MACRO_D = 0x1;
     const int
         CSCInstDpin96::m_MC_VEC_WIDTH_3BIT = 0x0;
     const int
         CSCInstDpin96::m_MC_VEC_WIDTH_4BIT = 0x1;

     const int
         CSCInstDpin96::m_iCardFuncs = 41;

CSCInstDpin96::SCardFunc CSCInstDpin96::m_arrCardFuncs[m_iCardFuncs] =
{
    {
    0,  "init", (FuncVoidType) (&CSCDPIN96CardImp::init)}, {
    0,  "sot", (FuncVoidType) (&CSCDPIN96CardImp::sot)}, {
    0,  "eot", (FuncVoidType) (&CSCDPIN96CardImp::eot)}, {
    6,  "loadSignalMap", (FuncVoidType) (&CSCDPIN96CardImp::loadSignalMap)}, {
    6,  "loadSiteMap", (FuncVoidType) (&CSCDPIN96CardImp::loadSiteMap)}, {
    5,  "setQualifySite", (FuncVoidType) (&CSCDPIN96CardImp::setQualifySite)},
    {
    0,  "disableAllMasterMaskReg",
            (FuncVoidType) (&CSCDPIN96CardImp::disableAllMasterMaskReg)}, {
    8,  "setTiming", (FuncVoidType) (&CSCDPIN96CardImp::setTiming)}, {
    3,  "setPeriod", (FuncVoidType) (&CSCDPIN96CardImp::setPeriod)}, {
    7,  "setVIH", (FuncVoidType) (&CSCDPIN96CardImp::setVIH)}, {
    7,  "setVIL", (FuncVoidType) (&CSCDPIN96CardImp::setVIL)}, {
    7,  "setVOH", (FuncVoidType) (&CSCDPIN96CardImp::setVOH)}, {
    7,  "setVOL", (FuncVoidType) (&CSCDPIN96CardImp::setVOL)}, {
    7,  "setVForce", (FuncVoidType) (&CSCDPIN96CardImp::setVForce)}, {
    7,  "setIForce", (FuncVoidType) (&CSCDPIN96CardImp::setIForce)}, {
    7,  "setVClampHi", (FuncVoidType) (&CSCDPIN96CardImp::setVClampHi)}, {
    7,  "setVClampLo", (FuncVoidType) (&CSCDPIN96CardImp::setVClampLo)}, {
    1,  "driverDisable", (FuncVoidType) (&CSCDPIN96CardImp::driverDisable)}, {
    1,  "driverEnable", (FuncVoidType) (&CSCDPIN96CardImp::driverEnable)}, {
    1,  "setForceHi", (FuncVoidType) (&CSCDPIN96CardImp::setForceHi)}, {
    1,  "setForceLo", (FuncVoidType) (&CSCDPIN96CardImp::setForceLo)}, {
    1,  "setForcePattern",
            (FuncVoidType) (&CSCDPIN96CardImp::setForcePattern)}, {
    1,  "enableVClamp", (FuncVoidType) (&CSCDPIN96CardImp::enableVClamp)}, {
    1,  "disableVClamp", (FuncVoidType) (&CSCDPIN96CardImp::disableVClamp)}, {
    7,  "setVIHH", (FuncVoidType) (&CSCDPIN96CardImp::setVIHH)}, {
    1,  "setDriveModeVIHH",
            (FuncVoidType) (&CSCDPIN96CardImp::setDriveModeVIHH)}, {
    1,  "setDriveModeHiZ",
            (FuncVoidType) (&CSCDPIN96CardImp::setDriveModeHiZ)}, {
    3,  "setPPmuForceMode",
            (FuncVoidType) (&CSCDPIN96CardImp::setPPmuForceMode)}, {
    7,  "setPPmuVHighLimit",
            (FuncVoidType) (&CSCDPIN96CardImp::setPPmuVHighLimit)}, {
    7,  "setPPmuVLowLimit",
            (FuncVoidType) (&CSCDPIN96CardImp::setPPmuVLowLimit)}, {
    7,  "setPPmuIHighLimit",
            (FuncVoidType) (&CSCDPIN96CardImp::setPPmuIHighLimit)}, {
    7,  "setPPmuILowLimit",
            (FuncVoidType) (&CSCDPIN96CardImp::setPPmuILowLimit)}, {
    1,  "connectPPmu", (FuncVoidType) (&CSCDPIN96CardImp::connectPPmu)}, {
    1,  "disconnectPPmu", (FuncVoidType) (&CSCDPIN96CardImp::disconnectPPmu)},
    {
    1,  "turnOnPPmu", (FuncVoidType) (&CSCDPIN96CardImp::turnOnPPmu)}, {
    1,  "turnOffPPmu", (FuncVoidType) (&CSCDPIN96CardImp::turnOffPPmu)}, {
    1,  "connectADC", (FuncVoidType) (&CSCDPIN96CardImp::connectADC)}, {
    1,  "disconnectADC", (FuncVoidType) (&CSCDPIN96CardImp::disconnectADC)}, {
    0,  "startADCConversion",
            (FuncVoidType) (&CSCDPIN96CardImp::startADCConversion)}, {
    0,  "enableMultiSite",
            (FuncVoidType) (&CSCDPIN96CardImp::enableMultiSite)}, {
0,  "disableMultiSite",
            (FuncVoidType) (&CSCDPIN96CardImp::disableMultiSite)},};

SChip
    CSCInstDpin96::m_pChips[CHIP_TYPES] = {
    {OMNI_ASICS, OMNI_CHANNELS},        // OMNI  
    {MCFPGA_ASICS, 0},          // MCFPGA
    {IC_ASICS, IC_CHANNELS},    // IC    
    {BIF_ASICS, 0},             // K_BIF, //BIF   
    {0, 0}                      // ASICS 
};


int 
CSCInstDpin96::RegIndex(const char *pchName)
{
	return CSCRegisterMap::FindDpin96RegInd(pchName);
};

bool
CSCInstDpin96::ChipIdChnlRange(int iSectInd, int &iFrom, int &iTo)
{
    iFrom = CSCRegisterMap::m_pSectionNames[iSectInd].cnhlFrom;
    iTo = CSCRegisterMap::m_pSectionNames[iSectInd].cnhlTo;
    return iFrom != iTo;
}

int
CSCInstDpin96::FindInstSrciptFunc(const char *strFuncName)
{
    for (int i = 0; i < m_iCardFuncs; i++) {
        if (strcmp(strFuncName, m_arrCardFuncs[i].strFunc) == 0) {
            return i;
        }
    }
    return -1;
}

#ifdef EMULATOR
#define PREV_DATA 0             // 0xAA //
#else
#define PREV_DATA 0xAA
#endif


int
    CSCInstDpin96::m_iInstDpin96s = 0;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCInstDpin96::CSCInstDpin96():
CSCInstrument(0),
m_uiPartNum(PART_NULL),
m_pchInstName(NULL),
#ifdef STATUS_MAILBOX
m_bBusMasteringState(false),
#endif //STATUS_MAILBOX

m_uiBiPageData(0), m_uiBiPage(0), m_iDpin96OrdinalInd(0),
#ifdef EMULATOR
    m_pDramData(NULL),
#endif
m_firmwareLevel(keDpin96_VMC),
#ifdef EMULATOR
    m_pSramData(NULL),
#endif

m_puiRegMemPtrArr(NULL),
m_mapRegister(&CSCRegisterMap::m_mapReg), 
m_pDpin96CardImp(NULL),
m_pDpin96Pins(NULL)
{
    ++m_iInstDpin96s;

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    memset(m_uiChipsRegLocData, 0, sizeof(m_uiChipsRegLocData));
    memset(m_pChipLocCache, 0, sizeof(m_pChipLocCache));
    CreateMemLocalCache();
#endif

#if defined(EMULATOR)
    if (wxGetApp().GetBuMode() != CSCBringupApp::BU_LIGHT)
        m_pDpin96CardImp = new CSCDPIN96CardImp();
#endif

    setDramSize();

    Init();
}

CSCInstDpin96::CSCInstDpin96(unsigned int uiBoardIndex, int iBoardInd, int iSlot):
#ifdef EMULATOR
CSCInstrument(uiBoardIndex, iSlot),
#else
CSCInstrument(uiBoardIndex),
#endif

m_uiPartNum(PART_NULL),
m_pchInstName(NULL),

#ifdef STATUS_MAILBOX
m_bBusMasteringState(false),
#endif //STATUS_MAILBOX

m_uiBiPageData(0),
m_uiBiPage(0),
m_iDpin96OrdinalInd(iBoardInd),
#ifdef EMULATOR
m_pDramData(NULL),
#endif
m_firmwareLevel(keDpin96_VMC),
#ifdef EMULATOR
m_pSramData(NULL),
#endif

m_puiRegMemPtrArr(NULL),
m_mapRegister(&CSCRegisterMap::m_mapReg),
m_pDpin96CardImp(NULL),
m_pDpin96Pins(NULL)
{
    ++m_iInstDpin96s;

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    memset(m_uiChipsRegLocData, 0, sizeof(m_uiChipsRegLocData));
    memset(m_pChipLocCache, 0, sizeof(m_pChipLocCache));
    CreateMemLocalCache();
#endif

#if defined(EMULATOR)
    if (wxGetApp().GetBuMode() != CSCBringupApp::BU_LIGHT)
        m_pDpin96CardImp = new CSCDPIN96CardImp();
#endif


    setDramSize();

    Init();

}

void 
CSCInstDpin96::setDramSize()
{

#if defined(EMULATOR)
    //m_DramSize = M_VMC_VLD_PTR + 1;
	m_DramSize = 0x80000;
#else

    csc::UINT32 uiMajor = 0;
    csc::UINT32 uiMinor = 0;
    csc::UINT32 uiBuild = 0;

    if ( getFirmwareRev( FindSectInd("MCFPGA0"), uiMajor, uiMinor, uiBuild ) == false) {
        m_DramSize = M_VMC_VLD_PTR + 1;
    }
    else
    {
         //The DRAM size can be judge by VMC firmware version. (Charles Ko)
         //VMC  4.x.x    => 16 M
         //VMC  5.x.x    => 32 M
        if(uiMajor < 4)
        {
            m_DramSize = M_VMC_VLD_PTR + 1;
        }
        else if(uiMajor == 4)
        {
            m_DramSize = 0x1000000;
        }
        else if(uiMajor == 5)
        {
            m_DramSize = 0x2000000;
        }
        else {
            m_DramSize = 0x4000000;
        }
    }
#endif
}

int CSCInstDpin96::GetPart7419Ver()
{
#if defined(EMULATOR)
    return -1;
#else
    const Core::InstrumentInfo *iInfo(m_SlotConfigMap.get_m_instInfoPtr());
	if (!iInfo) return -1;
    const Core::InstrumentId &brdId(iInfo->getInstr().getModule("DD1096").getId());
    if (brdId.partNum().find("7419") != std::string::npos)
		return atoi(brdId.variationId().c_str());

	return -1;
#endif
}


#if defined(DEVICE_DRIVER)

CSCInstDpin96::CSCInstDpin96(unsigned int uiBoaedIndex,
                             const CSCTHConfigMap::SlotConfigMap & slotConfigMap,
                             int iBoardInd):
CSCInstrument(uiBoaedIndex, slotConfigMap),
m_uiPartNum(PART_NULL),
m_pchInstName(NULL),
#ifdef STATUS_MAILBOX
m_bBusMasteringState(false),
#endif //STATUS_MAILBOX
m_uiBiPageData(0),
m_uiBiPage(0),
m_iDpin96OrdinalInd(iBoardInd),
#ifdef EMULATOR
m_pDramData(NULL),
#endif
m_firmwareLevel(keDpin96_VMC),
#ifdef EMULATOR
m_pSramData(NULL),
#endif
m_puiRegMemPtrArr(NULL),
m_mapRegister(&CSCRegisterMap::m_mapReg),
m_pDpin96CardImp(NULL),
m_pDpin96Pins(NULL)
{
    ++m_iInstDpin96s;

    if (m_instInfo) {
        if (wxGetApp().GetBuMode() != CSCBringupApp::BU_LIGHT)
            m_pDpin96CardImp = new CSCDPIN96CardImp(m_instInfo, m_SlotConfigMap.get_m_slot(), "");
    } else {
        if (wxGetApp().GetBuMode() != CSCBringupApp::BU_LIGHT)
            m_pDpin96CardImp = new CSCDPIN96CardImp(slotConfigMap.get_m_instInfoPtr(), m_SlotConfigMap.get_m_slot(), "");

    }
#if defined(ECHO_DEVICE)
    printf
        ("CSCInstDpin96 = %p, *m_instInfo = %p, *m_pDpin96CardImp =%p \n",
         &(*this), &(*m_instInfo),
         m_pDpin96CardImp ? &(*m_pDpin96CardImp) : 0);
#endif

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    memset(m_uiChipsRegLocData, 0, sizeof(m_uiChipsRegLocData));
    memset(m_pChipLocCache, 0, sizeof(m_pChipLocCache));
    CreateMemLocalCache();
#endif //EMULATOR

    m_pBuDPIN96CardImp = new BuDPIN96CardImp(m_pDpin96CardImp);

    if (wxGetApp().GetBuMode() != CSCBringupApp::BU_LIGHT)
        checkFirmware( );

    setDramSize();

    Init();

	m_uiPartNum = PART_NULL;
	m_pchInstName = getInstrumentTypeName(m_SlotConfigMap.get_m_instrumentType());    

    const Core::InstrumentInfo *iInfo(m_SlotConfigMap.get_m_instInfoPtr());
	if (iInfo) {
		const Core::InstrumentId &brdId(iInfo->getInstr().getModule("DD1096").getId());
		if (brdId.partNum().find("5450") != std::string::npos) {
			m_uiPartNum = PART_5450;
			m_pchInstName = "DD1096-16";
		}
		else if (brdId.partNum().find("7419") != std::string::npos) {
			m_uiPartNum = PART_7419;
			if ((atoi(brdId.variationId().c_str())) >= 50)
				m_pchInstName = "DD1096-64";
			else
				m_pchInstName = "DD1096-32";
		}
	}
    else
    {
        m_uiPartNum = PART_NULL;
        m_pchInstName = getInstrumentTypeName(m_SlotConfigMap.get_m_instrumentType());    
    }
}


void
CSCInstDpin96::DeviceRead(unsigned int &uiRdData, int iSectInd, int iRegInd,
                          unsigned int uiAddr, unsigned int uiPrevData)
{
    DMD_TRY if (IsOmniSect(iSectInd)) {
        RtReadOmni(uiRdData, iSectInd, iRegInd, uiAddr);
    } else {

        if (!m_instInfo)
            return;

        unsigned int uiSectAddr = CSCRegisterMap::m_pSectionNames[iSectInd].chipAddr;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus( m_dmdBus );
        reg.write(BI_PAGE, uiSectAddr);
        uiRdData = reg.read(uiAddr);

#if defined(ECHO_DEVICE)
        printf("dIO -> pageSel = %x, memAddress = %x, read = %x \n", uiSectAddr, uiAddr, uiRdData);
#endif
    }

DMD_CATCH}

void
CSCInstDpin96::DeviceBurstRead(csc::UINT32 *&uiBusrtRdData,
                               unsigned int iSectAddr, unsigned int uiAddr,
                               unsigned int uiSize)
{
    DMD_TRY if (!m_instInfo)
        return;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, iSectAddr);
    Cosmos::ArrayOfInt data((int*) uiBusrtRdData, uiSize, false);
    //reg.postMemBlkRead(uiAddr, data);
    for(int i(0); i < data.size(); ++i)
        data[i] = reg.read(uiAddr + i*4);

    return;

DMD_CATCH}


void
CSCInstDpin96::DeviceRMWrite(unsigned int uiWrData, unsigned int uiMask,
                             unsigned int uiAddr, int iSectInd, int iRegInd)
{
    DMD_TRY
        unsigned int uiSectAddr =
        CSCRegisterMap::m_pSectionNames[iSectInd].chipAddr;

    if (IsOmniSect(iSectInd)) {
        // CSCKalosRT API

        CSCKalosRT *pRT = m_pDpin96CardImp->getKalosRT();

        if (RegChannel(iRegInd)) {
            //pRT->w_Kread(iSectInd==2 ? OMNI : iSectInd, uiAddr);
            pRT->w_KmodifyWrite(iSectInd == 2 ? OMNI : iSectInd, uiAddr,
                                uiMask, uiWrData);
            pRT->w_rt_vp_set_vp(RT_VP_NULL);
        } else {
            pRT->w_KmodifyWrite(iSectInd == 2 ? OMNI : iSectInd, uiAddr,
                                uiMask, uiWrData);
        }
#if defined(ECHO_DEVICE)
        printf("kRWM -> pageSel = %x, memAddress = %x, write = %x \n",
               uiSectAddr, uiAddr, uiWrData);
#endif

    } else {

        if (!m_instInfo)
            return;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus( m_dmdBus );
        reg.write(BI_PAGE, uiSectAddr);
        unsigned int writeData = reg.read(uiAddr);
        writeData &= ~uiMask;
        writeData |= (uiWrData & uiMask);
        reg.write(uiAddr, writeData);

#if defined(ECHO_DEVICE)
        printf("dIO -> pageSel = %x, memAddress = %x, RMW = %x \n", uiSectAddr, uiAddr, writeData);
#endif
    }

DMD_CATCH}


#endif //DEVICE_DRIVER

CSCInstDpin96::~CSCInstDpin96()
{
    --m_iInstDpin96s;

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    delete[]m_puiRegMemPtrArr;
    for (int i = 0; i < CHIP_TYPES; i++) {
        delete[]m_pChipLocCache[i].puiRegMem;
        delete[]m_pChipLocCache[i].puiChnlRegMem;
    }
#endif //EMULATOR

#ifdef EMULATOR
    delete[]m_pDramData;
    delete[]m_pSramData;
#endif //EMULATOR

    delete m_pDpin96CardImp;
	delete m_pDpin96Pins;
}


wxString 
CSCInstDpin96::SectionName(int iSectInd)
{
	return CSCRegisterMap::m_pSectionNames[iSectInd].sectionName;
}

int  
CSCInstDpin96::FindSectInd(const char *chSectionName)
{
	return CSCRegisterMap::FindSectNameInd(chSectionName);
}


bool
CSCInstDpin96::RegAddrByName(int iSecInd, char *psRegName, int &riRegInd,
                             unsigned int &ruiRegAddr)
{
    return CSCRegisterMap::FindDPIN96RegAddr(psRegName, riRegInd, ruiRegAddr)
        && RegSection(riRegInd) ==
        CSCRegisterMap::m_pSectionNames[iSecInd].chipIndex;
}

const char *
CSCInstDpin96::RegName(int iRegInd)
{
    return CSCRegisterMap::RegName(iRegInd);
}

unsigned int
CSCInstDpin96::RegAddress(int riRegInd)
{
    return CSCRegisterMap::RegAddress(riRegInd);
}

unsigned int 
CSCInstDpin96::GetRegMaxValue(int iRegInd)
{
	return CSCRegisterMap::RegMask(iRegInd) >> CSCRegisterMap::RegLsb(iRegInd);
}

unsigned int
CSCInstDpin96::GetRegSize(int iRegInd)
{
    return CSCRegisterMap::DPIN96RegSize(iRegInd);
}

bool
CSCInstDpin96::RegChannel(int iRegInd)
{
    return CSCRegisterMap::RegChannel(iRegInd);
}

unsigned int
CSCInstDpin96::ChnlRegInd(int iRegInd)
{
    return CSCRegisterMap::ChnlRegInd(iRegInd);
}

bool
CSCInstDpin96::RegBitfield(int iRegInd)
{
    return CSCRegisterMap::RegBitfield(iRegInd);
}

unsigned int 
CSCInstDpin96::BitfieldData(unsigned int uiRegData, int iRegInd)
{
    assert(CSCRegisterMap::RegBitfield(iRegInd));

    return (uiRegData & CSCRegisterMap::RegMask(iRegInd)) 
                    >> CSCRegisterMap::RegLsb(iRegInd);
}

unsigned int
CSCInstDpin96::RegMask(int iRegInd)
{
    return CSCRegisterMap::RegMask(iRegInd);
}

unsigned int
CSCInstDpin96::RegSize(int iRegInd)
{
    return CSCRegisterMap::RegSize(iRegInd);
}


unsigned char
CSCInstDpin96::RegLsb(int iRegInd)
{
    return CSCRegisterMap::RegLsb(iRegInd);
}


unsigned char
CSCInstDpin96::RegSection(int iRegInd)
{
    return CSCRegisterMap::RegSection(iRegInd);
}

bool
CSCInstDpin96::RegRdOnly(int iRegInd)
{
    return CSCRegisterMap::RegRdOnly(iRegInd);
}


unsigned int
CSCInstDpin96::RegLastData(int iSectInd, int iRegInd, unsigned int uiOffset,
                           unsigned char ucVpin)
{
#if defined(EMULATOR) //|| defined(COLOR_PREVIOUS_MODE)
    unsigned int uiAddr;
    unsigned int mask;
    unsigned char lsb;
    unsigned char bitfield;

    m_mapRegister->Dpin96RegAddrMask(iRegInd, uiAddr, mask, lsb, bitfield);

    unsigned int *puiPrevData;

    GetRegPrevData(puiPrevData, iSectInd, iRegInd, uiOffset, ucVpin);
    return *puiPrevData;
#else
    return 0;
#endif //EMULATOR

}

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
void
CSCInstDpin96::CreateMemLocalCache()
{
    int i;
    SRegisterDesc *pRegDscr = CSCRegisterMap::m_pSRegDscr;
    unsigned int uiMemSize = 0;
    unsigned int uiChnlMemSize = 0;

    //unsigned int uiRegs=0;

    m_puiRegMemPtrArr = new unsigned int *[CSCRegisterMap::m_uiNUM_RtAddress];

#ifdef __WXDEBUG__
#define MEM_SUM
#endif

#ifdef MEM_SUM
    unsigned int MemSum = 0;
#endif

    int iCt;

    for (iCt = 0; iCt < CHIP_TYPES; iCt++) {
        if (CSCRegisterMap::m_pChipTypes[iCt].nRegs) {
            switch (CSCRegisterMap::m_pChipTypes[iCt].chipIndex) {
             case OMNI:
                 {
                     uiMemSize = CSCRegisterMap::m_pChipTypes[iCt].regMem;
                     m_pChipLocCache[iCt].puiRegMem =
                         (unsigned int *) new unsigned
                         int[uiMemSize][OMNI_ASICS];
                     memset(m_pChipLocCache[iCt].puiRegMem, PREV_DATA,
                            uiMemSize * OMNI_ASICS * sizeof(unsigned int));
#ifdef MEM_SUM
                     MemSum += uiMemSize * OMNI_ASICS * sizeof(unsigned int);
#endif

                     uiMemSize = CSCRegisterMap::m_pChipTypes[iCt].chnlRegMem;
                     m_pChipLocCache[iCt].puiChnlRegMem =
                         (unsigned int *) new unsigned
                         int[uiMemSize][OMNI_ASICS][OMNI_CHANNELS];
                     memset(m_pChipLocCache[iCt].puiChnlRegMem, PREV_DATA,
                            uiMemSize * OMNI_ASICS * OMNI_CHANNELS *
                            sizeof(unsigned int));
#ifdef MEM_SUM
                     MemSum +=
                         uiMemSize * OMNI_ASICS * OMNI_CHANNELS *
                         sizeof(unsigned int);
#endif
                 }
                 break;
             case MCFPGA:
                 {
                     uiMemSize = CSCRegisterMap::m_pChipTypes[iCt].regMem;
                     m_pChipLocCache[iCt].puiRegMem =
                         (unsigned int *) new unsigned
                         int[uiMemSize][MCFPGA_ASICS];
                     memset(m_pChipLocCache[iCt].puiRegMem, PREV_DATA,
                            uiMemSize * MCFPGA_ASICS * sizeof(unsigned int));
#ifdef MEM_SUM
                     MemSum +=
                         uiMemSize * MCFPGA_ASICS * sizeof(unsigned int);
#endif
                 }
                 break;
             case IC:
                 {
                     uiMemSize = CSCRegisterMap::m_pChipTypes[iCt].regMem;
                     m_pChipLocCache[iCt].puiRegMem =
                         (unsigned int *) new unsigned int[uiMemSize];
                     memset(m_pChipLocCache[iCt].puiRegMem, PREV_DATA,
                            uiMemSize * sizeof(unsigned int));
#ifdef MEM_SUM
                     MemSum += uiMemSize * sizeof(unsigned int);
#endif

                     uiMemSize = CSCRegisterMap::m_pChipTypes[iCt].chnlRegMem;
                     m_pChipLocCache[iCt].puiChnlRegMem =
                         (unsigned int *) new unsigned
                         int[uiMemSize][IC_CHANNELS];
                     memset(m_pChipLocCache[iCt].puiChnlRegMem, PREV_DATA,
                            uiMemSize * IC_CHANNELS * sizeof(unsigned int));
#ifdef MEM_SUM
                     MemSum += uiMemSize * IC_CHANNELS * sizeof(unsigned int);
#endif
                 }
                 break;
             case BI:
                 {
                     uiMemSize = CSCRegisterMap::m_pChipTypes[iCt].regMem;
                     m_pChipLocCache[iCt].puiRegMem =
                         (unsigned int *) new unsigned int[uiMemSize];
                     memset(m_pChipLocCache[iCt].puiRegMem, PREV_DATA,
                            uiMemSize * sizeof(unsigned int));
#ifdef MEM_SUM
                     MemSum += uiMemSize * sizeof(unsigned int);
#endif
                 }
                 break;
             case ASICS:
                 {
                     uiMemSize = CSCRegisterMap::m_pChipTypes[iCt].regMem;
                     m_pChipLocCache[iCt].puiRegMem =
                         (unsigned int *) new unsigned
                         int[uiMemSize][CHIP_TYPES_1][OMNI_ASICS];
                     memset(m_pChipLocCache[iCt].puiRegMem, PREV_DATA,
                            uiMemSize * (CHIP_TYPES_1) * OMNI_ASICS *
                            sizeof(unsigned int));
                 }
                 break;
             default:
                 assert(true);
                 break;
            }
        }
    }

    for (iCt = 0; iCt < CHIP_TYPES; iCt++) {
        if (CSCRegisterMap::m_pChipTypes[iCt].nRegs) {
            uiMemSize = 0;
            uiChnlMemSize = 0;

            pRegDscr =
                CSCRegisterMap::m_pSRegDscr +
                CSCRegisterMap::m_pChipTypes[iCt].startRegInd;
            SRegisterDesc *pRegDscrEnd =
                pRegDscr + CSCRegisterMap::m_pChipTypes[iCt].nRegs;
            SRegisterDesc *pPrev = pRegDscr;
            unsigned int uiMainSize = pRegDscr->size;
            unsigned int uiOffset = 0;
            SRegisterDesc *pPrevReg = pRegDscr->chnl ? NULL : pRegDscr;
            SRegisterDesc *pPrevChnlReg = pRegDscr->chnl ? pRegDscr : NULL;


            for (; pRegDscr < pRegDscrEnd; pRegDscr++) {
                i = pRegDscr - CSCRegisterMap::m_pSRegDscr;
                 /**/ if (pPrev->address != pRegDscr->address) {
                    uiOffset = (pRegDscr->address - pPrev->address) >> 2;
                    if (uiOffset >= uiMainSize) {
                        uiOffset = 0;
                        if (pRegDscr->chnl) {
                            if (pPrevChnlReg)
                                uiChnlMemSize += pPrevChnlReg->size;
                            pPrevChnlReg = pRegDscr;
                        } else {
                            if (pPrevReg)
                                uiMemSize += pPrevReg->size;
                            pPrevReg = pRegDscr;
                        }
                        pPrev = pRegDscr;
                        uiMainSize = pPrev->size;
                    }
                }
                /**/ if (pRegDscr->chnl) {
                    if (pRegDscr->section == OMNI) {
                        *(m_puiRegMemPtrArr + i) =
                            (((tpOmniChnlRegMem) m_pChipLocCache[iCt].
                              puiChnlRegMem) + uiChnlMemSize +
                             uiOffset)[0][0];
                    } else if (pRegDscr->section == IC) {
                        *(m_puiRegMemPtrArr + i) =
                            (((tpIcChnlRegMem) m_pChipLocCache[iCt].
                              puiChnlRegMem) + uiChnlMemSize + uiOffset)[0];
                    }
                } else {
                    if (IS_COMMON_ADDR(pRegDscr->address)) {
                        int ct;

                        if (iCt < CHIP_TYPES_1) {
                            ct = CSCRegisterMap::m_Dpin96ChipTypes[iCt].
                                chiptype;
                        } else {
                            ct = CSCRegisterMap::m_Dpin96ChipTypes[0].
                                chiptype;
                        }
                        *(m_puiRegMemPtrArr + i) =
                            &(((AsicChipsPtr)
                               ((tpAsicsRegMem)
                                (m_pChipLocCache[CHIP_TYPES_1].puiRegMem) +
                                uiMemSize + uiOffset))[ct])[0];
                    } else {
                        if (pRegDscr->section == OMNI) {
                            *(m_puiRegMemPtrArr + i) =
                                ((tpOmniRegMem)
                                 (m_pChipLocCache[iCt].puiRegMem) +
                                 uiMemSize + uiOffset)[0];
                        } else if (pRegDscr->section == MCFPGA) {
                            *(m_puiRegMemPtrArr + i) =
                                ((tpMcfpgaRegMem)
                                 (m_pChipLocCache[iCt].puiRegMem) +
                                 uiMemSize + uiOffset)[0];
                        } else {
                            *(m_puiRegMemPtrArr + i) =
                                m_pChipLocCache[iCt].puiRegMem + uiMemSize +
                                uiOffset;
                        }
                    }
                }
            }
        }
    }
}

void
CSCInstDpin96::GetRegPrevData(unsigned int *&puiPrevData, int iSectInd,
                              int iRegInd, unsigned int uiOffset,
                              unsigned char ucVpin)
{
    GetRegData(iSectInd, iRegInd, uiOffset, ucVpin);

    int iChiptype = CSCRegisterMap::m_pSectionNames[iSectInd].chiptype;
    int iChipId = CSCRegisterMap::m_pSectionNames[iSectInd].chipId;

    if (iChiptype == ASIC_ALL)
        iChiptype = 0;

    if (iChipId == CSCRegisterMap::IC_BROADCAST)
        iChipId = 0;

    puiPrevData = m_uiChipsRegLocData[iChiptype][iChipId];
}

void
CSCInstDpin96::GetRegData(int iSectInd, int iRegInd, unsigned int uiOffset,
                          unsigned char ucVpin)
{
    typedef unsigned int (*OnmiChnlsPtr)[OMNI_CHANNELS];

    unsigned char chipType =
        CSCRegisterMap::m_pSectionNames[iSectInd].chiptype;
    unsigned char iChipId = CSCRegisterMap::m_pSectionNames[iSectInd].chipId;
    unsigned char ct;

    uiOffset >>= OFFSET_SHIFT;

    assert(uiOffset < RegSize(iRegInd));
    assert(iChipId != 2);

    if (ucVpin == 0xFF) {
        if (IS_COMMON_ADDR(RegAddress(iRegInd))) {
            int i;
            int nTypes;

            if (chipType == ASIC_ALL) {
                i = 0;
                nTypes = CHIP_TYPES_1;
            } else {
                i = CSCRegisterMap::m_pSectionNames[iSectInd].iIndex;
                nTypes = i + 1;
            }

            for (; i < nTypes; i++) {
                ct = CSCRegisterMap::m_Dpin96ChipTypes[i].chiptype;
                if (iChipId == 3) {
                    m_uiChipsRegLocData[ct][0] =
                        &((UintPrt)
                          (((AsicChipsPtr)
                            (((tpAsicsRegMem)
                              m_puiRegMemPtrArr[iRegInd])[uiOffset]))[ct]))
                        [0];
                    m_uiChipsRegLocData[ct][1] =
                        &((UintPrt)
                          (((AsicChipsPtr)
                            (((tpAsicsRegMem)
                              m_puiRegMemPtrArr[iRegInd])[uiOffset]))[ct]))
                        [1];
                } else {
                    m_uiChipsRegLocData[ct][iChipId] =
                        &((UintPrt) m_puiRegMemPtrArr[iRegInd])[iChipId];
                }
            }
        } else {
            if (chipType == ASIC_OMNI || chipType == ASIC_ALL) {
                ct = ASIC_OMNI;
                if (iChipId == 3) {
                    m_uiChipsRegLocData[ct][0] =
                        &((UintPrt)
                          (((tpOmniRegMem)
                            m_puiRegMemPtrArr[iRegInd])[uiOffset]))[0];
                    m_uiChipsRegLocData[ct][1] =
                        &((UintPrt)
                          (((tpOmniRegMem)
                            m_puiRegMemPtrArr[iRegInd])[uiOffset]))[1];
                } else {
                    m_uiChipsRegLocData[ct][iChipId] =
                        &((UintPrt)
                          (((tpOmniRegMem)
                            m_puiRegMemPtrArr[iRegInd])[uiOffset]))[iChipId];
                }
            }
            if (chipType == ASIC_MCFPGA || chipType == ASIC_ALL) {
                ct = ASIC_MCFPGA;
                if (iChipId == 3) {
                    m_uiChipsRegLocData[ct][0] =
                        &((UintPrt)
                          (((tpMcfpgaRegMem)
                            m_puiRegMemPtrArr[iRegInd])[uiOffset]))[0];
                    m_uiChipsRegLocData[ct][1] =
                        &((UintPrt)
                          (((tpMcfpgaRegMem)
                            m_puiRegMemPtrArr[iRegInd])[uiOffset]))[1];
                } else {
                    m_uiChipsRegLocData[ct][iChipId] =
                        &((UintPrt)
                          (((tpMcfpgaRegMem)
                            m_puiRegMemPtrArr[iRegInd])[uiOffset]))[iChipId];
                }
            }

            if ((chipType != ASIC_OMNI && chipType != ASIC_MCFPGA)
                || chipType == ASIC_ALL) {
                assert(iChipId != 1);

                if (chipType == ASIC_ALL) {
                    m_uiChipsRegLocData[ASIC_IC][0] =
                        &(m_puiRegMemPtrArr[iRegInd] + uiOffset)[0];
                    m_uiChipsRegLocData[ASIC_BIF][0] =
                        &(m_puiRegMemPtrArr[iRegInd] + uiOffset)[0];
                } else {
                    m_uiChipsRegLocData[chipType][0] =
                        &(m_puiRegMemPtrArr[iRegInd] + uiOffset)[0];
                }
            }
        }
    } else {
        if (chipType == ASIC_OMNI || chipType == ASIC_ALL) {
            assert(ucVpin < OMNI_CHANNELS);
            ct = ASIC_OMNI;
            if (iChipId == 3) {
                m_uiChipsRegLocData[ct][0] =
                    &((UintPrt)
                      (((OnmiChnlsPtr)
                        (((tpOmniChnlRegMem)
                          m_puiRegMemPtrArr[iRegInd])[uiOffset]))[0]))
                    [ucVpin];
                m_uiChipsRegLocData[ct][1] =
                    &((UintPrt)
                      (((OnmiChnlsPtr)
                        (((tpOmniChnlRegMem)
                          m_puiRegMemPtrArr[iRegInd])[uiOffset]))[1]))
                    [ucVpin];
            } else {
                m_uiChipsRegLocData[ct][iChipId] =
                    &((UintPrt)
                      (((OnmiChnlsPtr)
                        (((tpOmniChnlRegMem)
                          m_puiRegMemPtrArr[iRegInd])[uiOffset]))[iChipId]))
                    [ucVpin];
            }
        } else if (chipType == ASIC_IC || chipType == ASIC_ALL) {
            assert(ucVpin < IC_CHANNELS);
            ct = ASIC_IC;

            m_uiChipsRegLocData[ct][0] =
                &((UintPrt)
                  (((tpIcChnlRegMem)
                    m_puiRegMemPtrArr[iRegInd])[uiOffset]))[ucVpin];
        }
        assert(true);
    }
}

void
CSCInstDpin96::RefreshLocCache(int iSectInd, unsigned int uiWrData)
{
    int iChiptype = CSCRegisterMap::m_pSectionNames[iSectInd].chiptype;
    int iChipId = CSCRegisterMap::m_pSectionNames[iSectInd].chipId;

    int i;
    int nTypes;

    if (iChiptype == ASIC_ALL) {
        i = 0;
        nTypes = CHIP_TYPES_1;
    } else {
        i = CSCRegisterMap::m_pSectionNames[iSectInd].iIndex;
        nTypes = i + 1;
    }

    for (; i < nTypes; i++) {
        unsigned char ct = CSCRegisterMap::m_Dpin96ChipTypes[i].chiptype;

        if (iChipId == CSCRegisterMap::IC_BROADCAST) {
            *m_uiChipsRegLocData[ct][0] = uiWrData;
            if (m_pChips[i].nChips == 2)
                *m_uiChipsRegLocData[ct][1] = uiWrData;
        } else {
            assert(iChipId < m_pChips[i].nChips);

            *m_uiChipsRegLocData[ct][iChipId] = uiWrData;
        }
    }
}

int
CSCInstDpin96::BiPageValue()
{
    unsigned int *puiPrevData;

    GetRegPrevData(puiPrevData, CSCRegisterMap::m_iBi,
                   CSCRegisterMap::m_iBiPage, 0);
    return *puiPrevData &= RegMask(CSCRegisterMap::m_iBiPage);
}

int
CSCInstDpin96::PrevSectInd()
{
    return CSCRegisterMap::FindSectInd(BiPageValue());
}

void
CSCInstDpin96::GetInstAddrPrevData(unsigned int *&puiPrevData,
                                   unsigned int uiAddr, unsigned int uiOffset,
                                   int iSectInd, int iRegInd)
{
    unsigned char ucVpin = 0xFF;

    if (CSCRegisterMap::m_pSRegDscr[iRegInd].chnl) {
        unsigned int *puiChnlPrevData;

        GetRegPrevData(puiChnlPrevData, iSectInd, ChnlRegInd(iRegInd), 0);

        if (CSCRegisterMap::m_pSectionNames[iSectInd].chipIndex == IC)
            ucVpin = *puiChnlPrevData % IC_CHANNELS;
        else if (*puiChnlPrevData < DPIN96_IO_CHNL)
            ucVpin = *puiChnlPrevData % OMNI_IO_CHANNELS;
        else if (*puiChnlPrevData < DPIN96_VPM_SYS_DEF_SIG_Start)
            ucVpin =
                UTIL_CHNL_0 + (DPIN96_VPM_SYS_DEF_SIG_Start -
                               *puiChnlPrevData) % UTIL_CHNLS;
        else
            ucVpin = 0;         //??? -- actually should be get from VPM.

    }
    GetRegPrevData(puiPrevData, iSectInd, iRegInd, uiOffset, ucVpin);
}
#endif //EMULATOR

//#define TEST_COLOR
#if defined (TEST_COLOR)
#endif

bool
CSCInstDpin96::ScriptRead(CSCDpin96RegCmd * pCmd)
{
    assert((CSCInstrument *) pCmd->GetInstDpin96() == this);

    int iSectInd = pCmd->GetSectionIndex();
    int iRegInd = pCmd->GetRegIndex();
    unsigned int uiAddr = pCmd->GetRegAddr();
    unsigned int uiOffset = pCmd->GetOffset() << OFFSET_SHIFT;
    unsigned int uiPrevData = 0;
    unsigned int uiLastRunData = pCmd->GetData();
    unsigned int uiData;
    unsigned int uiCmdMask = pCmd->GetMask();
    unsigned int uiRdData = 0;
    unsigned char ucVpin = 0xFF;
    bool bValidAddr = true;

    if (iRegInd != -1) {
        unsigned int mask = RegMask(iRegInd);

        if (RegChannel(iRegInd)) {
            ucVpin = pCmd->m_pDpin96Rd->GetChannel();
            LoadChannelReg(ucVpin, iSectInd, ChnlRegInd(iRegInd));
        }

        m_pTester->RdDp96Reg(uiRdData, this, iSectInd, iRegInd, uiOffset,
                             uiPrevData, ucVpin);

        if (RegBitfield(iRegInd)) {
            uiCmdMask = mask;
            uiData = (uiRdData & uiCmdMask) >> RegLsb(iRegInd);
        } else {
            uiData = uiRdData & uiCmdMask;
        }
    } else {
        if (!CSCRegisterMap::
            AddrRegInd(iRegInd, iSectInd, uiAddr + uiOffset, uiOffset))
            return false;

        bValidAddr =
            m_pTester->RdDp96Addr(uiRdData, this, iSectInd, uiAddr + uiOffset,
                                  uiPrevData, ucVpin);
        uiData = uiRdData & uiCmdMask;
    }

    switch (pCmd->m_pDpin96Rd->GetTestCmd()) {
     case CSCDpin96Read::DELTA:
         if (pCmd->GetLastRunData().IsEmpty())
             pCmd->m_pDpin96Rd->SetMeetExpect(CSCBuCommon::MEET_EXPECT);
         else
             pCmd->m_pDpin96Rd->
                 SetMeetExpect(((uiLastRunData << RegLsb(iRegInd)) &
                                uiCmdMask) == (uiRdData & uiCmdMask));
         break;
     case CSCDpin96Read::MATCH:
         pCmd->m_pDpin96Rd->SetMeetExpect(pCmd->m_pDpin96Rd->GetExpectMax() ==
                                          uiData);
         break;
     case CSCDpin96Read::NO_MATCH:
         pCmd->m_pDpin96Rd->SetMeetExpect(pCmd->m_pDpin96Rd->GetExpectMax() !=
                                          uiData);
         break;
     case CSCDpin96Read::INSIDE:
         pCmd->m_pDpin96Rd->SetMeetExpect(uiData >=
                                          pCmd->m_pDpin96Rd->GetExpectMin()
                                          && uiData <=
                                          pCmd->m_pDpin96Rd->GetExpectMax());
         break;
     case CSCDpin96Read::OUTSIDE:
         pCmd->m_pDpin96Rd->SetMeetExpect(uiData <
                                          pCmd->m_pDpin96Rd->GetExpectMin()
                                          || uiData >
                                          pCmd->m_pDpin96Rd->GetExpectMax());
         break;
     case CSCDpin96Read::NONE:
         pCmd->m_pDpin96Rd->SetMeetExpect(CSCBuCommon::DO_NOT_CARE);
         break;
#if defined(COLOR_PREVIOUS_MODE)
     case CSCDpin96Read::PREVIOUS:
         pCmd->m_pDpin96Rd->
             SetMeetExpect(((uiPrevData & uiCmdMask) >> RegLsb(iRegInd)) ==
                           uiData);
#if defined (TEST_COLOR)
         wxLogDebug(wxString::
                    Format("\n uiPrevData = %x ----- uiData = %x",
                           ((uiPrevData & uiCmdMask) >> RegLsb(iRegInd)),
                           uiData));
#endif
         break;
#endif
     default:
         break;

    }

    pCmd->SetData(uiData);
    return bValidAddr;
}

bool
CSCInstDpin96::ScriptWrite(CSCDpin96RegCmd * pCmd)
{
    unsigned int uiOffset = pCmd->GetOffset() << OFFSET_SHIFT;
    unsigned int uiAddr = pCmd->GetRegAddr() + uiOffset;
    unsigned int uiData = pCmd->GetData();
    int iSectInd = pCmd->GetSectionIndex();
    int iRegInd = pCmd->GetRegIndex();
    unsigned int iChnlRegInd = iRegInd != -1
        && RegChannel(iRegInd) ? ChnlRegInd(iRegInd) : (unsigned int) -1;
    unsigned int mask = pCmd->GetMask();
    unsigned char lsb = 0;
    unsigned char bitfield = 0;
    bool bValidAddr = true;

    if (iRegInd != -1) {
        bitfield = RegBitfield(iRegInd);
        if (bitfield) {
            mask = RegMask(iRegInd);
            lsb = RegLsb(iRegInd);
        }
    }

    int iRepeat = pCmd->GetRepeat() + 1;

    for (int i = 0; i < iRepeat; i++) {
        if (iChnlRegInd != ~0U) {
            int iChnlFrom = pCmd->m_pDpin96Wr->GetChannelFrom();
            int iChnlTo = pCmd->m_pDpin96Wr->GetChannelTo();

            if (iChnlTo == -1) {
                iChnlTo = iChnlFrom;
            }
            if (iChnlFrom <= iChnlTo) {
                for (; iChnlFrom <= iChnlTo; iChnlFrom++) {
                    LoadChannelReg(iChnlFrom, iSectInd, iChnlRegInd);

                    if (i == 0 && iRegInd != -1)
                        m_pTester->WrDp96Reg(uiData, this, iSectInd, iRegInd,
                                             uiOffset, iChnlFrom);
                    else
                        bValidAddr =
                            m_pTester->WrDp96Addr(uiData, this, iSectInd,
                                                  uiAddr, mask, lsb, bitfield,
                                                  iChnlFrom);
                }
            } else {
                for (; iChnlFrom >= iChnlTo; iChnlFrom--) {
                    LoadChannelReg(iChnlFrom, iSectInd, iChnlRegInd);

                    if (i == 0 && iRegInd != -1)
                        m_pTester->WrDp96Reg(uiData, this, iSectInd, iRegInd,
                                             uiOffset, iChnlFrom);
                    else
                        bValidAddr =
                            m_pTester->WrDp96Addr(uiData, this, iSectInd,
                                                  uiAddr, mask, lsb, bitfield,
                                                  iChnlFrom);
                }
            }
        } else {
            if (i == 0 && iRegInd != -1)
                m_pTester->WrDp96Reg(uiData, this, iSectInd, iRegInd,
                                     uiOffset);
            else
                bValidAddr =
                    m_pTester->WrDp96Addr(uiData, this, iSectInd, uiAddr,
                                          mask, lsb, bitfield);
        }


        switch (pCmd->GetAddrFunc()) {
         case CSCDpin96RegCmd::INCREMENT:
             uiAddr += pCmd->GetAddrFuncArg() << OFFSET_SHIFT;
             break;
         case CSCDpin96RegCmd::DECREMENT:
             uiAddr -= pCmd->GetAddrFuncArg() << OFFSET_SHIFT;
             break;
         case CSCDpin96RegCmd::ROTATE_LEFT:
             uiAddr <<= pCmd->GetAddrFuncArg();
             break;
         case CSCDpin96RegCmd::ROTATE_RIGHT:
             uiAddr >>= pCmd->GetAddrFuncArg();
             break;
         default:
             break;
        }
        switch (pCmd->m_pDpin96Wr->GetDataFunc()) {
         case CSCDpin96RegCmd::INCREMENT:
             uiData += pCmd->m_pDpin96Wr->GetDataFuncArg();
             break;
         case CSCDpin96RegCmd::DECREMENT:
             uiData -= pCmd->m_pDpin96Wr->GetDataFuncArg();
             break;
         case CSCDpin96RegCmd::ROTATE_LEFT:
             uiData <<= pCmd->m_pDpin96Wr->GetDataFuncArg();
             break;
         case CSCDpin96RegCmd::ROTATE_RIGHT:
             uiData >>= pCmd->m_pDpin96Wr->GetDataFuncArg();
             break;
         default:
             break;
        }
    }
    return bValidAddr;
}

bool
CSCInstDpin96::WriteSectAddr(unsigned int uiUserData, int iSectInd,
                             unsigned int uiAddr, unsigned int mask,
                             unsigned char lsb, unsigned char bitfield,
                             unsigned char ucVpin)
{
    unsigned int uiWrData = 0;
    int iRegInd = -1;
    unsigned int uiOffset;

    if (!CSCRegisterMap::AddrRegInd(iRegInd, iSectInd, uiAddr, uiOffset))
        return false;

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)

    unsigned int *puiPrevData = 0;

    GetRegPrevData(puiPrevData, iSectInd, iRegInd, uiOffset, ucVpin);

#endif //EMULATOR

    if (bitfield) {
        uiUserData = (uiUserData << lsb) & mask;

#ifndef EMULATOR

        DeviceRMWrite(uiUserData, mask, uiAddr, iSectInd, iRegInd);
        return true;
#else //EMULATOR

        unsigned int uiRdData = 0;
        unsigned int uiTmp = 0;

        m_pTester->RdDp96Addr(uiRdData, this, iSectInd, uiAddr, uiTmp,
                              ucVpin);
        uiWrData = (uiRdData & ~mask) | uiUserData;
#endif //EMULATOR
    } else {
        uiUserData = uiUserData & mask;
        uiWrData = uiUserData;
    }

    WriteSectReg(uiWrData, uiAddr, iSectInd, iRegInd);

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    RefreshLocCache(iSectInd, uiWrData);
#endif //EMULATOR

    return true;
}

bool
CSCInstDpin96::WriteInstAddr(unsigned int uiWrData, unsigned int uiAddr)
{
    int iRegInd = -1;
    unsigned int uiOffset;

    CSCBringupFrame *pMainFrame = wxGetApp().GetFrame();

    bool bAddrValidate =
        pMainFrame ? pMainFrame->GetDpin96RawAddrValid() : true;

    int iSectInd = uiAddr < 0x800000 ? CSCRegisterMap::m_iBi :
        (uiAddr < 0x1000000 || !bAddrValidate ? PrevSectInd() : -1);

    bool bAddr =
        CSCRegisterMap::AddrRegInd(iRegInd, iSectInd, uiAddr, uiOffset);

    if (bAddrValidate && !bAddr)
        return false;

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    if (iRegInd != -1) {
        unsigned int *puiPrevData = 0;

        GetInstAddrPrevData(puiPrevData, uiAddr, uiOffset, iSectInd, iRegInd);
    }
#endif //EMULATOR

    WriteInstSect(uiWrData, uiAddr);

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    if (iRegInd != -1)
        RefreshLocCache(iSectInd, uiWrData);
#endif //EMULATOR
    return true;
}

void
CSCInstDpin96::LoadChannelReg(unsigned int iChannel, int iSectInd,
                              unsigned int iChnlRegInd)
{
    assert(iChnlRegInd != ~0U);

    if (iSectInd == SCT_OMNI) {
        m_pTester->WrDp96Reg(iChannel, this, SCT_OMNI0, iChnlRegInd);
        m_pTester->WrDp96Reg(iChannel, this, SCT_OMNI1, iChnlRegInd);
    } else
        m_pTester->WrDp96Reg(iChannel, this, iSectInd, iChnlRegInd);
}


unsigned int
CSCInstDpin96::ReadChnlMem(int iSectInd, int iRegInd, unsigned int uiOffset,
                           unsigned char ucVpin)
{
    unsigned int uiPrevData = 0;
    unsigned int uiRdData = 0;

    LoadChannelReg(ucVpin, iSectInd, ChnlRegInd(iRegInd));
    m_pTester->RdDp96Reg(uiRdData, this, iSectInd, iRegInd,
                         uiOffset << OFFSET_SHIFT, uiPrevData, ucVpin);

    return (uiRdData & RegMask(iRegInd)) >> RegLsb(iRegInd);
}

unsigned int
CSCInstDpin96::ReadChnlReg(int iSectInd, int iRegInd, unsigned char ucVpin)
{
    unsigned int uiPrevData = 0;
    unsigned int uiRdData = 0;

    LoadChannelReg(ucVpin, iSectInd, ChnlRegInd(iRegInd));
    m_pTester->RdDp96Reg(uiRdData, this, iSectInd, iRegInd, 0, uiPrevData,
                         ucVpin);

    return (uiRdData & RegMask(iRegInd)) >> RegLsb(iRegInd);
}

#ifndef EMULATOR
void
CSCInstDpin96::BurstReadChnlMem(csc::UINT32 *&puiMemory, int iSectInd,
                                int iRegInd, unsigned int uiOffset,
                                unsigned int uiSize, unsigned char ucVpin)
{
    assert(uiOffset < RegSize(iRegInd) && uiSize < RegSize(iRegInd)
           && uiOffset + uiSize == RegSize(iRegInd));

    if (ucVpin != (unsigned char) -1)
        LoadChannelReg(ucVpin, iSectInd, ChnlRegInd(iRegInd));

    m_pTester->BurstRdDp96Reg(puiMemory, this, iSectInd, iRegInd, uiOffset,
                              uiSize);
}
#endif //EMULATOR

unsigned int
CSCInstDpin96::WriteChnlMem(unsigned int uiWrData, int iSectInd, int iRegInd,
                            unsigned int uiOffset, unsigned char ucVpin)
{
    unsigned int uiWrittenData;

    LoadChannelReg(ucVpin, iSectInd, ChnlRegInd(iRegInd));
    uiWrittenData =
        m_pTester->WrDp96Reg(uiWrData, this, iSectInd, iRegInd,
                             uiOffset << OFFSET_SHIFT, ucVpin);
    return uiWrittenData;
}
unsigned int
CSCInstDpin96::WriteChnlReg(unsigned int uiWrData, int iSectInd, int iRegInd,
                            unsigned char ucVpin)
{
    unsigned int uiWrittenData;

    LoadChannelReg(ucVpin, iSectInd, ChnlRegInd(iRegInd));
    uiWrittenData =
        m_pTester->WrDp96Reg(uiWrData, this, iSectInd, iRegInd, 0, ucVpin);
    return uiWrittenData;
}

void
CSCInstDpin96::ReadSectReg(unsigned int &uiRdData, int iSectInd, int iRegInd,
                           unsigned int uiAddr, unsigned int uiPrevData)
{
    DMD_TRY
#ifdef EMULATOR
        uiRdData = uiPrevData;

#else //EMULATOR
        DeviceRead(uiRdData, iSectInd, iRegInd, uiAddr, uiPrevData);

#endif //EMULATOR

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)

    unsigned int uiSectAddr =
        CSCRegisterMap::m_pSectionNames[iSectInd].chipAddr;
    if (uiSectAddr >> 2 != ASIC_BIF) {
        WriteBiPage(uiSectAddr);
    }
#endif //EMULATOR

DMD_CATCH}

void
CSCInstDpin96::WriteInstSect(unsigned int &uiWrData, unsigned int uiAddr)
{
#ifdef EMULATOR

    //uiAddr;
    //uiWrData;

#else //EMULATOR

    WriteL(uiAddr, uiWrData);

#endif //EMULATOR
}

void
CSCInstDpin96::WriteSectReg(unsigned int &uiWrData, unsigned int uiAddr,
                            int iSectInd, int iRegInd)
{
    unsigned int uiSectAddr =
        CSCRegisterMap::m_pSectionNames[iSectInd].chipAddr;

    ChnlRegWrRealData(uiWrData, iSectInd, iRegInd);

#ifdef EMULATOR

    //uiAddr;
    //uiWrData;

#else //EMULATOR

    if (IsOmniSect(iSectInd))
        RtWriteOmni(uiWrData, uiAddr, iSectInd, iRegInd);
    else
        DeviceWrite(uiWrData, uiSectAddr, uiAddr);

#endif //EMULATOR

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    if (uiSectAddr >> 2 != ASIC_BIF) {
        WriteBiPage(uiSectAddr);
    }
#endif //EMULATOR
}

#if defined(DEVICE_DRIVER)

void
CSCInstDpin96::RtReadOmni(unsigned int &uiRdData, int iSectInd, int iRegInd,
                          unsigned int uiAddr)
{
    DMD_TRY CSCKalosRT * pRT = m_pDpin96CardImp->getKalosRT();
    pRT->setInstrumentInfo(GetInstrumentInfo());
    uiRdData = pRT->w_Kread(iSectInd == 2 ? OMNI : iSectInd, uiAddr);

#if defined(ECHO_DEVICE)
    unsigned int uiSectAddr =
        CSCRegisterMap::m_pSectionNames[iSectInd].chipAddr;
    printf
        ("kRd @@@ InstrumentInfo = %p, *m_pDpin96CardImp = %p, *pRT = %p,  \n",
         &(*GetInstrumentInfo()), &(*m_pDpin96CardImp), &(*pRT));
    printf("kRd -> pageSel = %x, memAddress = %x, read = %x \n", uiSectAddr,
           uiAddr, uiRdData);
#endif

    if (RegChannel(iRegInd)) {
        pRT->w_rt_vp_set_vp(RT_VP_NULL);
#if defined(ECHO_DEVICE)
        printf("pRT->w_rt_vp_set_vp(RT_VP_NULL);\n");
#endif
    }

DMD_CATCH}
void
CSCInstDpin96::RtWriteOmni(unsigned int uiWrData, unsigned int uiAddr,
                           int iSectInd, int iRegInd)
{
    DMD_TRY CSCKalosRT * pRT = m_pDpin96CardImp->getKalosRT();
    pRT->setInstrumentInfo(GetInstrumentInfo());

#if defined(ECHO_DEVICE)
    unsigned int uiSectAddr =
        CSCRegisterMap::m_pSectionNames[iSectInd].chipAddr;
    printf
        ("kWr @@@ InstrumentInfo = %p, *m_pDpin96CardImp = %p, *pRT = %p,  \n",
         &(*GetInstrumentInfo()), &(*m_pDpin96CardImp), &(*pRT));
#endif

    if (CSCRegisterMap::IsOmniChnlReg(iRegInd)) {
        pRT->w_rt_vp_set_vp(uiWrData);
#if defined(ECHO_DEVICE)
        printf("kWr -> pageSel = %x, memAddress = %x, write = %x \n",
               uiSectAddr, uiAddr, uiWrData);
        printf("pRT->w_rt_vp_set_vp(0x%X);\n", uiWrData);
#endif
    } else if (RegChannel(iRegInd)) {
        pRT->w_Kread(iSectInd == 2 ? OMNI : iSectInd, uiAddr);
        pRT->w_Kwrite(iSectInd == 2 ? OMNI : iSectInd, uiAddr, uiWrData);
        pRT->w_rt_vp_set_vp(RT_VP_NULL);
#if defined(ECHO_DEVICE)
        printf("kWr -> pageSel = %x, memAddress = %x, write = %x \n",
               uiSectAddr, uiAddr, uiWrData);
        printf("pRT->w_rt_vp_set_vp(RT_VP_NULL);\n");
#endif
    } else {
        pRT->w_Kwrite(iSectInd == 2 ? OMNI : iSectInd, uiAddr, uiWrData);
#if defined(ECHO_DEVICE)
        printf("kWr -> pageSel = %x, memAddress = %x, write = %x \n",
               uiSectAddr, uiAddr, uiWrData);
#endif

    }

DMD_CATCH}

void
CSCInstDpin96::DeviceWrite(unsigned int uiWrData, unsigned int iSectAddr,
                           unsigned int uiAddr)
{
    DMD_TRY if (!m_instInfo)
        return;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, iSectAddr);
    reg.write(uiAddr, uiWrData);

#if defined(ECHO_DEVICE)
    printf("dIO -> pageSel = %x, memAddress = %x, write = %x \n", iSectAdd, iSectAdd, uiWrData);
#endif

DMD_CATCH}

#endif //DEVICE_DRIVER


#ifndef EMULATOR
void
CSCInstDpin96::BurstReadReg(csc::UINT32 *&puiBurstRdData, int iSectInd,
                            int iRegInd, unsigned int uiOffset,
                            unsigned int uiSize)
{
    DMD_TRY if (IsOmniSect(iSectInd)) {
        // CSCKalosRT API
        CSCKalosRT *pRT = m_pDpin96CardImp->getKalosRT();

        pRT->w_K2burstread(iSectInd == 2 ? OMNI : iSectInd,
                           reinterpret_cast<RtAddress>(CSCRegisterMap::RegK2Ind(iRegInd)),
                           uiOffset, uiSize, puiBurstRdData);

        if (RegChannel(iRegInd))
            pRT->w_rt_vp_set_vp(RT_VP_NULL);
    } else {

        DeviceBurstRead(puiBurstRdData,
                        CSCRegisterMap::m_pSectionNames[iSectInd].chipAddr,
                        RegAddress(iRegInd) + (uiOffset << OFFSET_SHIFT),
                        uiSize);
    }

DMD_CATCH}
#endif //EMULATOR

void
CSCInstDpin96::ReadReg(unsigned int &uiRdData, int iSectInd, int iRegInd,
                       unsigned int uiOffset, unsigned int &uiPrevData,
                       unsigned char ucVpin)
{
#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    unsigned int *puiPrevData;

    GetRegPrevData(puiPrevData, iSectInd, iRegInd, uiOffset, ucVpin);

    uiPrevData = *puiPrevData;

    ReadSectReg(uiRdData, iSectInd, iRegInd, RegAddress(iRegInd) + uiOffset,
                uiPrevData);

    if (RegRdOnly(iRegInd))
        *puiPrevData = uiRdData;

#else //EMULATOR
    ReadSectReg(uiRdData, iSectInd, iRegInd, RegAddress(iRegInd) + uiOffset);
#endif //EMULATOR
}


void
CSCInstDpin96::ReadMaskReg(unsigned int &uiRdData, int iSectInd, int iRegInd,
                       unsigned int uiOffset, unsigned int &uiPrevData,
                       unsigned char ucVpin)
{
    ReadReg(uiRdData, iSectInd, iRegInd, uiOffset, uiPrevData, ucVpin);
    uiRdData &= RegMask(iRegInd);
}

bool
CSCInstDpin96::ReadSectAddr(unsigned int &uiRdData, int iSectInd,
                            unsigned int uiAddr, unsigned int &uiPrevData,
                            unsigned char ucVpin)
{
    int iRegInd = -1;
    unsigned int uiOffset;

    if (!CSCRegisterMap::AddrRegInd(iRegInd, iSectInd, uiAddr, uiOffset))
        return false;

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    unsigned int *puiPrevData;

    GetRegPrevData(puiPrevData, iSectInd, iRegInd, uiOffset, ucVpin);

    uiPrevData = *puiPrevData;

    ReadSectReg(uiRdData, iSectInd, iRegInd, uiAddr, uiPrevData);

    if (RegRdOnly(iRegInd))
        *puiPrevData = uiRdData;

#else //EMULATOR
    ReadSectReg(uiRdData, iSectInd, iRegInd, uiAddr);
#endif //EMULATOR
    return true;
}

bool
CSCInstDpin96::ReadL(unsigned int uiAddr, unsigned int &uiRdData,
                     unsigned int &uiPrevData)
{
    int iRegInd = -1;
    unsigned int uiOffset;
    unsigned int *puiPrevData;

    CSCBringupFrame *pMainFrame = wxGetApp().GetFrame();

    bool bAddrValidate =
        pMainFrame ? pMainFrame->GetDpin96RawAddrValid() : true;

    int iSectInd = uiAddr < 0x800000 ? CSCRegisterMap::m_iBi :
        (uiAddr < 0x1000000 || !bAddrValidate ? PrevSectInd() : -1);

    bool bAddr =
        CSCRegisterMap::AddrRegInd(iRegInd, iSectInd, uiAddr, uiOffset);

    if (bAddrValidate && !bAddr)
        return false;

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    if (iRegInd != -1) {
        GetInstAddrPrevData(puiPrevData, uiAddr, uiOffset, iSectInd, iRegInd);
        uiPrevData = *puiPrevData;
    }
#endif //EMULATOR

#ifdef EMULATOR

    uiRdData = iRegInd != -1 ? uiPrevData : 0;

#else //EMULATOR

    ReadDevice(uiAddr, uiRdData, uiPrevData);

#endif //EMULATOR

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    if (iRegInd != -1 && RegRdOnly(iRegInd))
        *puiPrevData = uiRdData;
#endif //EMULATOR
    //wxLogDebug("uiAddr=%#x", uiAddr);
    return true;
}

unsigned int
CSCInstDpin96::WriteReg(unsigned int uiUserData, int iSectInd, int iRegInd,
                        unsigned int uiOffset, unsigned char ucVpin)
{
    unsigned int uiWrData = 0;

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    GetRegData(iSectInd, iRegInd, uiOffset, ucVpin);
#endif //EMULATOR

    unsigned int mask = RegMask(iRegInd);

    if (RegBitfield(iRegInd)) {
        uiUserData = (uiUserData << RegLsb(iRegInd)) & mask;

#ifndef EMULATOR

        DeviceRMWrite(uiUserData, mask, RegAddress(iRegInd) + uiOffset,
                      iSectInd, iRegInd);
        return uiUserData;
#else //EMULATOR

        unsigned int uiRdData = 0;
        unsigned int uiTmp = 0;

        m_pTester->RdDp96Reg(uiRdData, this, iSectInd, iRegInd, uiOffset,
                             uiTmp, ucVpin);
        uiWrData = (uiRdData & ~mask) | uiUserData;
#endif //EMULATOR
    } 
    else 
    {
    // Write enable bits are not in mask
    //    uiUserData = uiUserData & mask;
        uiWrData = uiUserData;
    }

    WriteSectReg(uiWrData, RegAddress(iRegInd) + uiOffset, iSectInd, iRegInd);

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
    RefreshLocCache(iSectInd, uiWrData);
#endif //EMULATOR
    return uiUserData;
}

#if defined(EMULATOR) || defined(COLOR_PREVIOUS_MODE)
void
CSCInstDpin96::WriteBiPage(unsigned int uiSectAddr)
{
    GetRegData(CSCRegisterMap::m_iBi, CSCRegisterMap::m_iBiPage, 0, 0xFF);
    RefreshLocCache(CSCRegisterMap::m_iBi, uiSectAddr);
}
#endif //EMULATOR

bool
CSCInstDpin96::ScriptRL(CSCRegCommand * pCmd)
{
    unsigned int uiAddr = pCmd->m_Dpin96RegCmd.GetRegAddr();
    unsigned int uiOffset = pCmd->m_Dpin96RegCmd.GetOffset();
    unsigned int &uiData = pCmd->m_uiRegData;

    bool & bChanged = pCmd->bChanged;
    unsigned int uiLastRunData = pCmd->m_Dpin96RegCmd.GetData();

    unsigned int uiPrevData;
    unsigned int uiRdData = 0;
    unsigned int mask;

    //unsigned char bitfield=0;

    mask = ~0U;
    if (!m_pTester->ReadInst(uiRdData, this, uiAddr + uiOffset, uiPrevData))
        return false;

    uiData = uiRdData & mask;
    // bChanged = (*puiPrevData & mask) != uiData;
    bChanged =
        pCmd->m_Dpin96RegCmd.GetLastRunData().
        IsEmpty()? false : uiLastRunData != uiData;

    return true;
}

bool
CSCInstDpin96::CmdWriteL(unsigned int uiAddr, unsigned int uiOffset,
                         unsigned int uiData)
{
    return WriteInstAddr(uiData, uiAddr + uiOffset);
}

bool
CSCInstDpin96::ScriptFuncCall(int iFuncInd, UArgType * parrFuncArgs)
{
    bool bRet = true;

    int iFt = iFuncInd == 0 ? 1 // init()
        : m_arrCardFuncs[iFuncInd].iFuncTypeInd;


#ifdef REDIRECT_STDOUT
    if(wxGetApp().GetBuMode() != CSCBringupApp::BU_BATCH)
    {
        wxGetApp().WxGtkRedirectStdout(true);
    }
#else
#ifdef __WXGTK__
    if(wxGetApp().GetBuMode() != CSCBringupApp::BU_BATCH)
    {
    bu::wxStreamToTextRedirector redirect((bu::wxTextCtrl *) wxGetApp().
                                          GetFrame()->GetOutputTxtWnd());

    wxGetApp().RedirectStdout();
    }

#endif //__WXGTK__
#endif //REDIRECT_STDOUT

    DMD_TRY switch (iFt) {
     case 0:
         {
             bRet =
                 (m_pDpin96CardImp->*(FuncVoidType) m_arrCardFuncs[iFuncInd].
                  pFuncPtr) ();
         }
         break;
     case 1:
         {
             int iArg0 = iFuncInd == 0 ?        // init()
#ifdef EMULATOR
                 0 :
#else
           m_iDpin96OrdinalInd:
#endif
             parrFuncArgs[0].tpInt;

             bRet =
                 (m_pDpin96CardImp->*(FuncIntType) m_arrCardFuncs[iFuncInd].
                  pFuncPtr) (iArg0);
         }
         break;
     case 2:
         {
             int iArg0 = parrFuncArgs[0].tpLong;

             bRet =
                 (m_pDpin96CardImp->*(FuncLongType) m_arrCardFuncs[iFuncInd].
                  pFuncPtr) (iArg0);
         }
         break;
     case 3:
         {
             int iArg0 = parrFuncArgs[0].tpInt;
             int iArg1 = parrFuncArgs[1].tpInt;

             bRet =
                 (m_pDpin96CardImp->*(FuncIntIntType)
                  m_arrCardFuncs[iFuncInd].pFuncPtr) (iArg0, iArg1);
         }
         break;
     case 4:
         {
             int iArg0 = parrFuncArgs[0].tpInt;
             int iArg1 = parrFuncArgs[1].tpLong;

             bRet =
                 (m_pDpin96CardImp->*(FuncIntLongType)
                  m_arrCardFuncs[iFuncInd].pFuncPtr) (iArg0, iArg1);
         }
         break;
     case 5:
         {
             int iArg0 = parrFuncArgs[0].tpInt;
             int iArg1 = parrFuncArgs[1].tpInt;

             bRet =
                 (m_pDpin96CardImp->*(FuncIntIntpType)
                  m_arrCardFuncs[iFuncInd].pFuncPtr) (iArg0, &iArg1);
         }
         break;
     case 6:
         {
             char *pchArg0 = parrFuncArgs[0].tpCharPtr;
             int iArg1 = parrFuncArgs[1].tpInt;
             int iArg2 = parrFuncArgs[2].tpInt;

             bRet =
                 (m_pDpin96CardImp->*(FuncChprIntIntType)
                  m_arrCardFuncs[iFuncInd].pFuncPtr) (pchArg0, iArg1, iArg2);
         }
         break;
     case 7:
         {
             int iArg0 = parrFuncArgs[0].tpInt;
             double dArg1 = parrFuncArgs[1].tpDbl;
             double dArg2 = parrFuncArgs[2].tpDbl;

             bRet =
                 (m_pDpin96CardImp->*(FuncIntDblDblType)
                  m_arrCardFuncs[iFuncInd].pFuncPtr) (iArg0, dArg1, dArg2);
         }
         break;
     case 8:
         {
             int iArg0 = parrFuncArgs[0].tpInt;
             int iArg1 = parrFuncArgs[1].tpInt;
             int iArg2 = parrFuncArgs[2].tpInt;
             int iArg3 = parrFuncArgs[3].tpInt;

             bRet =
                 (m_pDpin96CardImp->*(FuncIntIntIntIntType)
                  m_arrCardFuncs[iFuncInd].pFuncPtr) (iArg0, iArg1, iArg2,
                                                      iArg3);
         }
         break;
    }

    DMD_CATCH

#ifdef REDIRECT_STDOUT
   if(wxGetApp().GetBuMode() != CSCBringupApp::BU_BATCH)
   {
       wxGetApp().WxGtkRestoreStdout();
   }
#else
#ifdef __WXGTK__
      if(wxGetApp().GetBuMode() != CSCBringupApp::BU_BATCH)
      {
        wxGetApp().RestoreStdout();
      }
       
#endif //__WXGTK__
#endif //REDIRECT_STDOUT
    return bRet;
}

bool CSCInstDpin96::InitInstrument()
{
#ifdef EMULATOR
    unsigned int brdOffset = 0;
#else
    csc::UINT32 brdOffset = BoardOrdinalIndex();
#endif

    return m_pDpin96CardImp->init(brdOffset);
}

int
CSCInstDpin96::FindRegInd(const char *pchName)
{
    return CSCRegisterMap::FindDpin96RegInd(pchName);
};

void
CSCInstDpin96::InitRegInd()
{
    RegInd::m_OM_CH_REG = FindRegInd("OM_CH_REG");
    RegInd::m_IC_CH_REG = FindRegInd("IC_CH_REG");

    RegInd::m_TG_TS_RAM_A = FindRegInd("TG_TS_RAM_A");
    RegInd::m_TG_FS_RAM_A = FindRegInd("TG_FS_RAM_A");

    RegInd::m_MC_VEC_WDTH = FindRegInd("MC_VEC_WDTH");
    RegInd::m_MC_VEC_XOR_MOD = FindRegInd("MC_VEC_XOR_MOD");

    RegInd::m_MC_RST = FindRegInd("MC_RST");
    RegInd::m_MC_DM_INIT = FindRegInd("MC_DM_INIT");
    RegInd::m_MC_DM_STAT = FindRegInd("MC_DM_STAT");
    RegInd::m_MC_DM_MCRO = FindRegInd("MC_DM_MCRO");

#if defined(DPIN96_REV_B)
    RegInd::m_MC_DM_ADD_MIN = FindRegInd("MC_DM_ADD_MIN");
    RegInd::m_MC_DM_ADD_MIN_LD = FindRegInd("MC_DM_ADD_MIN_LD");
#else
    RegInd::sm_MC_DM_ADD_START_MAIN = FindRegInd("MC_DM_ADD_START_MAIN");
    RegInd::sm_MC_DM_ADD_START_LD = FindRegInd("MC_DM_ADD_START_LD");

    RegInd::sm_MC_CACHE_PIPE_CONTROL = FindRegInd("MC_CACHE_PIPE_CONTROL");
    RegInd::sm_MC_STOP = FindRegInd("MC_STOP");
#endif

    RegInd::m_MC_DM_RD_DAT = FindRegInd("MC_DM_RD_DAT");
    RegInd::m_MC_DM_WR_DAT = FindRegInd("MC_DM_WR_DAT");


    RegInd::m_MC_SM_STAT = FindRegInd("MC_SM_STAT");
    RegInd::m_MC_SM_ADD_MIN = FindRegInd("MC_SM_ADD_MIN");
    RegInd::m_MC_SM_ADD_MIN_LD = FindRegInd("MC_SM_ADD_MIN_LD");
    RegInd::m_MC_SM_SEL = FindRegInd("MC_SM_SEL");
    RegInd::m_MC_SM_RD_DAT = FindRegInd("MC_SM_RD_DAT");
    RegInd::m_MC_SM_WR_DAT = FindRegInd("MC_SM_WR_DAT");

    RegInd::sm_VMC_RST = FindRegInd("VMC_RST");
    RegInd::sm_VMC_VLC_CSR = FindRegInd("VMC_VLC_CSR");
    RegInd::sm_VMC_VLD_PTR = FindRegInd("VMC_VLD_PTR");
    RegInd::sm_VMC_VLC_DIRECT_ACCESS = FindRegInd("VMC_VLC_DIRECT_ACCESS");

    RegInd::sm_VMC_CLC_CSR = FindRegInd("VMC_CLC_CSR");
    RegInd::sm_VMC_CLC_PTR = FindRegInd("VMC_CLC_PTR");
    RegInd::sm_VMC_CLC_DIRECT_ACCESS = FindRegInd("VMC_CLC_DIRECT_ACCESS");
    RegInd::sm_VMC_CGEN_INPUT_FILTER_CSR = FindRegInd("VMC_CGEN_INPUT_FILTER_CSR");    //AA
    RegInd::m_PG_FLG0 = FindRegInd("PG_FLG0");
    RegInd::m_PG_FLG1 = FindRegInd("PG_FLG1");
    RegInd::m_PG_FLG_EN0 = FindRegInd("PG_FLG_EN0");
    RegInd::m_PG_FLG_EN1 = FindRegInd("PG_FLG_EN1");
    RegInd::m_PG_LC0 = FindRegInd("PG_LC0");
    RegInd::m_PG_LC1 = FindRegInd("PG_LC1");
    RegInd::m_PG_LC2 = FindRegInd("PG_LC2");
    RegInd::m_PG_LC3 = FindRegInd("PG_LC3");

    RegInd::m_PG_URAM0 = FindRegInd("PG_URAM0");
    RegInd::m_UR_BRA_CG_S0 = FindRegInd("UR_BRA_CG_S0");
    RegInd::m_UR_BRA_CG_S1 = FindRegInd("UR_BRA_CG_S1");
    RegInd::m_UR_BRA_ADD = FindRegInd("UR_BRA_ADD");
    RegInd::m_UR_BRA_FLG = FindRegInd("UR_BRA_FLG");
    RegInd::m_UR_BRA_LC0 = FindRegInd("UR_BRA_LC0");
    RegInd::m_UR_BRA_LC1 = FindRegInd("UR_BRA_LC1");
    RegInd::m_UR_BRA_LC2 = FindRegInd("UR_BRA_LC2");
    RegInd::m_UR_BRA_LC3 = FindRegInd("UR_BRA_LC3");
    RegInd::m_UR_OPC = FindRegInd("UR_OPC");
    RegInd::m_PG_URAM1 = FindRegInd("PG_URAM1");
    RegInd::m_UR_CGAX_INV = FindRegInd("UR_CGAX_INV");
    RegInd::m_UR_CGAX_MAIN = FindRegInd("UR_CGAX_MAIN");
    RegInd::m_UR_CGAX_ALT = FindRegInd("UR_CGAX_ALT");
    RegInd::m_UR_CGAY_INV = FindRegInd("UR_CGAY_INV");
    RegInd::m_UR_CGAY_MAIN = FindRegInd("UR_CGAY_MAIN");
    RegInd::m_UR_CGAY_ALT = FindRegInd("UR_CGAY_ALT");
    RegInd::m_UR_CGAZ_INV = FindRegInd("UR_CGAZ_INV");
    RegInd::m_UR_CGAZ_MAIN = FindRegInd("UR_CGAZ_MAIN");
    RegInd::m_UR_CGAZ_ALT = FindRegInd("UR_CGAZ_ALT");
    RegInd::m_UR_CGA_LK = FindRegInd("UR_CGA_LK");
    RegInd::m_UR_CGBX_INV = FindRegInd("UR_CGBX_INV");
    RegInd::m_UR_CGBX_MAIN = FindRegInd("UR_CGBX_MAIN");
    RegInd::m_UR_CGBX_ALT = FindRegInd("UR_CGBX_ALT");
    RegInd::m_PG_URAM2 = FindRegInd("PG_URAM2");
    RegInd::m_UR_CGBY_INV = FindRegInd("UR_CGBY_INV");
    RegInd::m_UR_CGBY_MAIN = FindRegInd("UR_CGBY_MAIN");
    RegInd::m_UR_CGBY_ALT = FindRegInd("UR_CGBY_ALT");
    RegInd::m_UR_CGBZ_INV = FindRegInd("UR_CGBZ_INV");
    RegInd::m_UR_CGBZ_MAIN = FindRegInd("UR_CGBZ_MAIN");
    RegInd::m_UR_CGBZ_ALT = FindRegInd("UR_CGBZ_ALT");
    RegInd::m_UR_CGB_LK = FindRegInd("UR_CGB_LK");
    RegInd::m_UR_CGCX_INV = FindRegInd("UR_CGCX_INV");
    RegInd::m_UR_CGCX_MAIN = FindRegInd("UR_CGCX_MAIN");
    RegInd::m_UR_CGCX_ALT = FindRegInd("UR_CGCX_ALT");
    RegInd::m_UR_CGCY_INV = FindRegInd("UR_CGCY_INV");
    RegInd::m_UR_CGCY_MAIN = FindRegInd("UR_CGCY_MAIN");
    RegInd::m_UR_CGCY_ALT = FindRegInd("UR_CGCY_ALT");
    RegInd::m_PG_URAM3 = FindRegInd("PG_URAM3");
    RegInd::m_UR_CGCZ_INV = FindRegInd("UR_CGCZ_INV");
    RegInd::m_UR_CGCZ_MAIN = FindRegInd("UR_CGCZ_MAIN");
    RegInd::m_UR_CGCZ_ALT = FindRegInd("UR_CGCZ_ALT");
    RegInd::m_UR_CGC_LK = FindRegInd("UR_CGC_LK");
    RegInd::m_UR_CGDX_INV = FindRegInd("UR_CGDX_INV");
    RegInd::m_UR_CGDX_MAIN = FindRegInd("UR_CGDX_MAIN");
    RegInd::m_UR_CGDX_ALT = FindRegInd("UR_CGDX_ALT");
    RegInd::m_UR_CGDY_INV = FindRegInd("UR_CGDY_INV");
    RegInd::m_UR_CGDY_MAIN = FindRegInd("UR_CGDY_MAIN");
    RegInd::m_UR_CGDY_ALT = FindRegInd("UR_CGDY_ALT");
    RegInd::m_UR_CGDZ_INV = FindRegInd("UR_CGDZ_INV");
    RegInd::m_UR_CGDZ_MAIN = FindRegInd("UR_CGDZ_MAIN");
    RegInd::m_UR_CGDZ_ALT = FindRegInd("UR_CGDZ_ALT");
    RegInd::m_PG_URAM4 = FindRegInd("PG_URAM4");
    RegInd::m_UR_CGD_LK = FindRegInd("UR_CGD_LK");
    RegInd::m_UR_CGEX_INV = FindRegInd("UR_CGEX_INV");
    RegInd::m_UR_CGEX_MAIN = FindRegInd("UR_CGEX_MAIN");
    RegInd::m_UR_CGEX_ALT = FindRegInd("UR_CGEX_ALT");
    RegInd::m_UR_CGEY_INV = FindRegInd("UR_CGEY_INV");
    RegInd::m_UR_CGEY_MAIN = FindRegInd("UR_CGEY_MAIN");
    RegInd::m_UR_CGEY_ALT = FindRegInd("UR_CGEY_ALT");
    RegInd::m_UR_CGEZ_INV = FindRegInd("UR_CGEZ_INV");
    RegInd::m_UR_CGEZ_MAIN = FindRegInd("UR_CGEZ_MAIN");
    RegInd::m_UR_CGEZ_ALT = FindRegInd("UR_CGEZ_ALT");
    RegInd::m_UR_CGE_LK = FindRegInd("UR_CGE_LK");
    RegInd::m_UR_CGFX_MAIN = FindRegInd("UR_CGFX_MAIN");
    RegInd::m_PG_URAM5 = FindRegInd("PG_URAM5");
    RegInd::m_UR_CGFX_INV = FindRegInd("UR_CGFX_INV");
    RegInd::m_UR_CGFX_ALT = FindRegInd("UR_CGFX_ALT");
    RegInd::m_UR_CGFY_INV = FindRegInd("UR_CGFY_INV");
    RegInd::m_UR_CGFY_MAIN = FindRegInd("UR_CGFY_MAIN");
    RegInd::m_UR_CGFY_ALT = FindRegInd("UR_CGFY_ALT");
    RegInd::m_UR_CGFZ_INV = FindRegInd("UR_CGFZ_INV");
    RegInd::m_UR_CGFZ_MAIN = FindRegInd("UR_CGFZ_MAIN");
    RegInd::m_UR_CGFZ_ALT = FindRegInd("UR_CGFZ_ALT");
    RegInd::m_UR_CGF_LK = FindRegInd("UR_CGF_LK");
    RegInd::m_UR_LD_CGA = FindRegInd("UR_LD_CGA");
    RegInd::m_UR_LD_CGB = FindRegInd("UR_LD_CGB");
    RegInd::m_UR_LD_CGC = FindRegInd("UR_LD_CGC");
    RegInd::m_UR_LD_CGD = FindRegInd("UR_LD_CGD");
    RegInd::m_UR_LD_CGE = FindRegInd("UR_LD_CGE");
    RegInd::m_UR_LD_CGF = FindRegInd("UR_LD_CGF");
    RegInd::m_UR_LD_CG_X = FindRegInd("UR_LD_CG_X");
    RegInd::m_UR_LD_CG_Y = FindRegInd("UR_LD_CG_Y");
    RegInd::m_UR_LD_CG_Z = FindRegInd("UR_LD_CG_Z");
    RegInd::m_UR_LD_LC3 = FindRegInd("UR_LD_LC3");
    RegInd::m_PG_URAM6 = FindRegInd("PG_URAM6");
    RegInd::m_UR_LD_DAT0 = FindRegInd("UR_LD_DAT0");
    RegInd::m_PG_URAM7 = FindRegInd("PG_URAM7");
    RegInd::m_UR_LD_DAT1 = FindRegInd("UR_LD_DAT1");
    RegInd::m_UR_LD_EN = FindRegInd("UR_LD_EN");
    RegInd::m_UR_LD_EOC = FindRegInd("UR_LD_EOC");
    RegInd::m_UR_REF_BRA_EN = FindRegInd("UR_REF_BRA_EN");
    RegInd::m_UR_RPT = FindRegInd("UR_RPT");
    RegInd::m_UR_STOP = FindRegInd("UR_STOP");
    RegInd::m_UR_CG_CMPX = FindRegInd("UR_CG_CMPX");
    RegInd::m_UR_CG_CMPY = FindRegInd("UR_CG_CMPY");
    RegInd::m_UR_CG_CMPZ = FindRegInd("UR_CG_CMPZ");
    RegInd::m_UR_TS = FindRegInd("UR_TS");
    RegInd::m_UR_SS = FindRegInd("UR_SS");
    RegInd::m_PG_URAM8 = FindRegInd("PG_URAM8");
    RegInd::m_UR_STOP_FAIL = FindRegInd("UR_STOP_FAIL");
    RegInd::m_UR_STOP_MAT = FindRegInd("UR_STOP_MAT");
    RegInd::m_UR_BRA_MAT = FindRegInd("UR_BRA_MAT");
    RegInd::m_UR_BRA_NO_MAT = FindRegInd("UR_BRA_NO_MAT");
    RegInd::m_UR_PF_EN = FindRegInd("UR_PF_EN");
    RegInd::m_UR_SCOP = FindRegInd("UR_SCOP");
    RegInd::m_UR_STV = FindRegInd("UR_STV");
    RegInd::m_UR_IGNF = FindRegInd("UR_IGNF");
    RegInd::m_UR_LVM_EN = FindRegInd("UR_LVM_EN");
    RegInd::m_UR_DS_M = FindRegInd("UR_DS_M");
    RegInd::m_UR_STOP_BRA = FindRegInd("UR_STOP_BRA");
    RegInd::m_UR_HLD = FindRegInd("UR_HLD");
    RegInd::m_UR_BRA_HLD = FindRegInd("UR_BRA_HLD");
    RegInd::m_UR_BRA_NO_CG = FindRegInd("UR_BRA_NO_CG");
    RegInd::m_UR_BRA_NO_FLG = FindRegInd("UR_BRA_NO_FLG");
    RegInd::m_UR_BRA_NO_LC3 = FindRegInd("UR_BRA_NO_LC3");
    RegInd::m_UR_BRA_NO_LC2 = FindRegInd("UR_BRA_NO_LC2");
    RegInd::m_UR_BRA_NO_LC1 = FindRegInd("UR_BRA_NO_LC1");
    RegInd::m_UR_BRA_NO_LC0 = FindRegInd("UR_BRA_NO_LC0");
    RegInd::m_UR_BRA_NO_PF = FindRegInd("UR_BRA_NO_PF");
    RegInd::m_UR_BRA_NO_SF = FindRegInd("UR_BRA_NO_SF");
    RegInd::m_UR_FC_A_EN = FindRegInd("UR_FC_A_EN");
    RegInd::m_UR_FC_A_RST = FindRegInd("UR_FC_A_RST");
    RegInd::m_UR_FC_B_EN = FindRegInd("UR_FC_B_EN");
    RegInd::m_UR_FC_B_RST = FindRegInd("UR_FC_B_RST");
    RegInd::m_PG_URAM9 = FindRegInd("PG_URAM9");
    RegInd::m_PG_URAM10 = FindRegInd("PG_URAM10");
    RegInd::m_PG_URAM11 = FindRegInd("PG_URAM11");
    RegInd::m_UR_DS_N = FindRegInd("UR_DS_N");
    RegInd::m_UR_ADD_M = FindRegInd("UR_ADD_M");
    RegInd::m_UR_ADD_N = FindRegInd("UR_ADD_N");
    RegInd::m_UR_DAT_M = FindRegInd("UR_DAT_M");
    RegInd::m_UR_DAT_N = FindRegInd("UR_DAT_N");
    RegInd::m_UR_CG_INV_EOC = FindRegInd("UR_CG_INV_EOC");
    RegInd::m_UR_BRA_PF = FindRegInd("UR_BRA_PF");
    RegInd::m_UR_BRA_SF = FindRegInd("UR_BRA_SF");
    RegInd::m_UR_STOP_NO_BRA = FindRegInd("UR_STOP_NO_BRA");
    RegInd::m_UR_BRA_ANC_BZ = FindRegInd("UR_BRA_ANC_BZ");
    RegInd::m_UR_BRA_NO_ANC_BZ = FindRegInd("UR_BRA_NO_ANC_BZ");
    RegInd::m_UR_BRA_LVM = FindRegInd("UR_BRA_LVM");
    RegInd::m_UR_BRA_NO_LVM = FindRegInd("UR_BRA_NO_LVM");
    RegInd::m_UR_BRA_INV = FindRegInd("UR_BRA_INV");
    RegInd::m_UR_LVM_CNTR_EN = FindRegInd("UR_LVM_CNTR_EN");
    RegInd::m_UR_DBM_EN = FindRegInd("UR_DBM_EN");
    RegInd::m_UR_ECR_EN = FindRegInd("UR_ECR_EN");
    RegInd::m_PG_URAM12 = FindRegInd("PG_URAM12");
    RegInd::m_UR_MAT = FindRegInd("UR_MAT");
    RegInd::m_UR_BRA_CG = FindRegInd("UR_BRA_CG");
    RegInd::m_UR_LD_OPC = FindRegInd("UR_LD_OPC");
    RegInd::m_UR_EM_CFG_SEL = FindRegInd("UR_EM_CFG_SEL");
    RegInd::m_UR_BRA_DRAM_BZ = FindRegInd("UR_BRA_DRAM_BZ");
    RegInd::m_UR_BRA_NO_DRAM_BZ = FindRegInd("UR_BRA_NO_DRAM_BZ");
    RegInd::m_UR_REF_LD_EN = FindRegInd("UR_REF_LD_EN");
    RegInd::m_UR_REF_CNT_EN = FindRegInd("UR_REF_CNT_EN");
    RegInd::m_UR_BRA_EM0_ECR = FindRegInd("UR_BRA_EM0_ECR");
    RegInd::m_UR_BRA_NO_EM0_ECR = FindRegInd("UR_BRA_NO_EM0_ECR");
    RegInd::m_UR_BRA_EM1_ECR = FindRegInd("UR_BRA_EM1_ECR");
    RegInd::m_UR_BRA_NO_EM1_ECR = FindRegInd("UR_BRA_NO_EM1_ECR");
    RegInd::m_PG_URAM13 = FindRegInd("PG_URAM13");
    RegInd::m_UR_RST_LC0 = FindRegInd("UR_RST_LC0");
    RegInd::m_UR_RST_LC1 = FindRegInd("UR_RST_LC1");
    RegInd::m_UR_RST_LC2 = FindRegInd("UR_RST_LC2");
    RegInd::m_UR_RST_LC3 = FindRegInd("UR_RST_LC3");
    RegInd::m_UR_RST_MAT = FindRegInd("UR_RST_MAT");
    RegInd::m_UR_BRA_BLK0 = FindRegInd("UR_BRA_BLK0");
    RegInd::m_UR_BRA_NO_BLK0 = FindRegInd("UR_BRA_NO_BLK0");
    RegInd::m_UR_EMU_MEM_SEL = FindRegInd("UR_EMU_MEM_SEL");
    RegInd::m_UR_BRA_BLK1 = FindRegInd("UR_BRA_BLK1");
    RegInd::m_UR_BRA_NO_BLK1 = FindRegInd("UR_BRA_NO_BLK1");
    RegInd::m_UR_BRA_MDF = FindRegInd("UR_BRA_MDF");
    RegInd::m_UR_BRA_NO_MDF = FindRegInd("UR_BRA_NO_MDF");
    RegInd::m_UR_MD_MDF_SEL = FindRegInd("UR_MD_MDF_SEL");
    RegInd::m_UR_MD_SET_SEL = FindRegInd("UR_MD_SET_SEL");
    RegInd::m_UR_MD_SET_EN = FindRegInd("UR_MD_SET_EN");
    RegInd::m_UR_CYC_CNT_EN = FindRegInd("UR_CYC_CNT_EN");
    RegInd::m_UR_FS = FindRegInd("UR_FS");
	RegInd::m_PG_URAM_ADD = FindRegInd("PG_URAM_ADD");


    RegInd::m_PG_HST_RAM_ALL = FindRegInd("PG_HST_RAM_ALL");
    RegInd::m_PG_HST_ADD = FindRegInd("PG_HST_ADD");
    RegInd::m_PG_HST_CYC_CNTR = FindRegInd("PG_HST_CYC_CNTR");
    RegInd::m_PG_HST_DAT0 = FindRegInd("PG_HST_DAT0");
    RegInd::m_PG_HST_ADD_M0 = FindRegInd("PG_HST_ADD_M0");
    RegInd::m_PG_HST_DAT1 = FindRegInd("PG_HST_DAT1");
    RegInd::m_PG_HST_ADD_M1 = FindRegInd("PG_HST_ADD_M1");
    RegInd::m_PG_HST_ADD_N0 = FindRegInd("PG_HST_ADD_N0");
    RegInd::m_PG_HST_DAT2 = FindRegInd("PG_HST_DAT2");
    RegInd::m_PG_HST_ADD_N1 = FindRegInd("PG_HST_ADD_N1");
    RegInd::m_PG_HST_DAT_M0 = FindRegInd("PG_HST_DAT_M0");
    RegInd::m_PG_HST_DAT3 = FindRegInd("PG_HST_DAT3");
    RegInd::m_PG_HST_DAT_M1 = FindRegInd("PG_HST_DAT_M1");
    RegInd::m_PG_HST_DAT_N0 = FindRegInd("PG_HST_DAT_N0");
    RegInd::m_PG_HST_DAT4 = FindRegInd("PG_HST_DAT4");
    RegInd::m_PG_HST_DAT_N1 = FindRegInd("PG_HST_DAT_N1");
    RegInd::m_PG_HST_STK = FindRegInd("PG_HST_STK");
    RegInd::m_PG_HST_ARM_YES = FindRegInd("PG_HST_ARM_YES");
    RegInd::m_PG_HST_TRIG_YES = FindRegInd("PG_HST_TRIG_YES");
    RegInd::m_PG_HST_SP0 = FindRegInd("PG_HST_SP0");
    RegInd::m_PG_HST_SP1 = FindRegInd("PG_HST_SP1");
    RegInd::m_PG_HST_LC0 = FindRegInd("PG_HST_LC0");
    RegInd::m_PG_HST_LC1 = FindRegInd("PG_HST_LC1");
    RegInd::m_PG_HST_LC2 = FindRegInd("PG_HST_LC2");
    RegInd::m_PG_HST_LC3 = FindRegInd("PG_HST_LC3");
    RegInd::m_PG_HST_LVM_ADD = FindRegInd("PG_HST_LVM_ADD");
    RegInd::m_PG_HST_LVM_CYC = FindRegInd("PG_HST_LVM_CYC");
    RegInd::m_PG_HST_MAT_URAM = FindRegInd("PG_HST_MAT_URAM");
    RegInd::m_PG_HST_URAM = FindRegInd("PG_HST_URAM");
    RegInd::m_PG_HST_MAT = FindRegInd("PG_HST_MAT");
    RegInd::m_PG_HST_OVER = FindRegInd("PG_HST_OVER");
    RegInd::m_PG_HST_REF = FindRegInd("PG_HST_REF");
    RegInd::m_PG_HST_DUT_FAIL = FindRegInd("PG_HST_DUT_FAIL");
    RegInd::m_PG_HST_DEAD_DUT = FindRegInd("PG_HST_DEAD_DUT");
    RegInd::m_PG_HST_RPT = FindRegInd("PG_HST_RPT");
    RegInd::m_PG_HST_MOD_SOF = FindRegInd("PG_HST_MOD_SOF");
    RegInd::m_PG_HST_STOP_CNTR = FindRegInd("PG_HST_STOP_CNTR");
    RegInd::m_PG_HST_MOD_STV = FindRegInd("PG_HST_MOD_STV");
    RegInd::m_TG_HST_RAM = FindRegInd("TG_HST_RAM");
    RegInd::m_TG_HST_ADD = FindRegInd("TG_HST_ADD");
    RegInd::m_EN_EXT_F = FindRegInd("EN_EXT_F");
    RegInd::m_EN_EXT_SENSE = FindRegInd("EN_EXT_SENSE");
    RegInd::m_TG_FMT_LOG_RAM0 = FindRegInd("TG_FMT_LOG_RAM0");  //SB
    RegInd::m_TG_FMT_LOG_RAM1 = FindRegInd("TG_FMT_LOG_RAM1");  //SB

    RegInd::m_PE_PPMU_EXT_F_S = FindRegInd("PE_PPMU_EXT_F_S");
    RegInd::m_EN_EXT_F = FindRegInd("EN_EXT_F");
    RegInd::m_EN_EXT_SENSE = FindRegInd("EN_EXT_SENSE");
    RegInd::sm_SEL_EXT_SENSE = FindRegInd("SEL_EXT_SENSE");
    RegInd::sm_SEL_EXT_DAC = FindRegInd("SEL_EXT_DAC");
    RegInd::sm_PE_PPMU_CFG = FindRegInd("PE_PPMU_CFG");
    RegInd::sm_PE_FI_FV = FindRegInd("PE_FI_FV");
    RegInd::sm_PE_MI_MV = FindRegInd("PE_MI_MV");
    RegInd::sm_PE_PPMU_LOOP = FindRegInd("PE_PPMU_LOOP");
    RegInd::sm_PE_PPMU_SEL_MU = FindRegInd("PE_PPMU_SEL_MU");
    RegInd::sm_PE_PPMU_SEL_MV = FindRegInd("PE_PPMU_SEL_MV");
    RegInd::sm_PE_CL_EN = FindRegInd("PE_CL_EN");
    RegInd::sm_PE_PPMU_EN = FindRegInd("PE_PPMU_EN");
    RegInd::sm_PE_LVL_V_FI = FindRegInd("PE_LVL_V_FI");
    RegInd::sm_PE_LVL_V_FV = FindRegInd("PE_LVL_V_FV");
    RegInd::sm_PE_LVL_V_CL_LO = FindRegInd("PE_LVL_V_CL_LO");
    RegInd::sm_PE_LVL_V_CL_HI = FindRegInd("PE_LVL_V_CL_HI");
    RegInd::sm_PE_PPMU_IR = FindRegInd("PE_PPMU_IR");
    RegInd::sm_PE_PPMU_DIAG = FindRegInd("PE_PPMU_DIAG");
    RegInd::sm_SEL_MU_DIAG = FindRegInd("SEL_MU_DIAG");
    RegInd::sm_PE_CENT_MNTR = FindRegInd("PE_CENT_MNTR");
    RegInd::sm_PE_MON_OE = FindRegInd("PE_MON_OE");
    RegInd::sm_PE_SEL_MON = FindRegInd("PE_SEL_MON");
    RegInd::sm_PE_SEL_RT_SV_CPU = FindRegInd("PE_SEL_RT_SV_CPU");       //SB
    RegInd::sm_PE_CPU_SV = FindRegInd("PE_CPU_SV");     
    RegInd::sm_BI_SCOP_MUX_A = FindRegInd("BI_SCOP_MUX_A");
    RegInd::sm_BI_SCOP_MUX_B = FindRegInd("BI_SCOP_MUX_B");

    RegInd::sm_PG_ECR_ADD_MX = FindRegInd("PG_ECR_ADD_MX");
    RegInd::sm_IC_DCM_TRANSFER_CSR0 = FindRegInd("IC_DCM_TRANSFER_CSR0");
    RegInd::sm_IC_DCM_SCRAM_PSB_ENABLE = FindRegInd("IC_DCM_SCRAM_PSB_ENABLE");
    RegInd::sm_IC_DCM_SCRAM_PSB_ENABLE2 = FindRegInd("IC_DCM_SCRAM_PSB_ENABLE2");
    RegInd::sm_IC_DCM_SCRAM_REMAP_VALUE = FindRegInd("IC_DCM_SCRAM_REMAP_VALUE");
    RegInd::sm_IC_DCM_SCRAM_REMAP_VALUE2 = FindRegInd("IC_DCM_SCRAM_REMAP_VALUE2");
    RegInd::sm_IC_DCM_SCRAM_CSR1 = FindRegInd("IC_DCM_SCRAM_CSR1");

    RegInd::sm_VMC_FW_REV = FindRegInd("VMC_FW_REV");
}

void CSCInstDpin96::MemRead(unsigned int& uiRdData, int iSectInd, int iRegInd, unsigned int uiOffset)
{
   BrdRead(uiRdData, iSectInd, iRegInd, uiOffset);
}

unsigned int  
CSCInstDpin96::MemWrite(unsigned int uiWrData, int iSectInd, int iRegInd, unsigned int uiOffset)
{
   return BrdWrite(uiWrData, iSectInd, iRegInd, uiOffset);
}


unsigned int 
CSCInstDpin96::ChnlRegRd(int iSectInd)
{
    int iChnlRegInd = CSCRegisterMap::m_pChipTypes[CSCRegisterMap::
                           m_pSectionNames[iSectInd].iIndex].chnlRegInd;

	unsigned int uiRdData;
	unsigned int uiPrevData;

    ReadReg(uiRdData, iSectInd, iChnlRegInd, 0, uiPrevData);

    return uiRdData;
}

void
CSCInstDpin96::ChnlRegWr(unsigned int uiData, int iSectInd)
{
    int iChnlRegInd = CSCRegisterMap::m_pChipTypes[CSCRegisterMap::
                           m_pSectionNames[iSectInd].iIndex].chnlRegInd;

	LoadChannelReg(uiData,iSectInd, iChnlRegInd);
}



void
CSCInstDpin96::BrdRead(unsigned int &uiRdData, int iSectInd, int iRegInd,
                       unsigned int uiOffset, unsigned char ucVpin)
{
    unsigned int uiPrevData;

    GetTester()->RdDp96Reg(uiRdData, this, iSectInd, iRegInd,
                           uiOffset << OFFSET_SHIFT, uiPrevData);

    if (RegBitfield(iRegInd))
        uiRdData = (uiRdData & RegMask(iRegInd)) >> RegLsb(iRegInd);
}

unsigned int
CSCInstDpin96::BrdWrite(unsigned int uiWrData, int iSectInd, int iRegInd,
                        unsigned int uiOffset, unsigned char ucVpin)
{
    uiWrData =
        GetTester()->WrDp96Reg(uiWrData, this, iSectInd, iRegInd,
                               uiOffset << OFFSET_SHIFT);
    return RegBitfield(iRegInd) ? (uiWrData & RegMask(iRegInd)) >>
        RegLsb(iRegInd) : uiWrData;
}

CSCDpin96Pins* 
CSCInstDpin96::getDpin96Pins()
{
	if(!m_pDpin96Pins)
		m_pDpin96Pins = new CSCDpin96Pins(this);

	return m_pDpin96Pins;
}

//=====================================================================
//    DRAM
//=====================================================================

void
CSCInstDpin96::InitDram()
{
#ifdef TEST_TIME
    for (int y = 0; y < 10; y++) {
        ::wxStartTimer();
        for (unsigned int t = 0; t < 10000000; t++);
        long time =::wxGetElapsedTime();
        int a = 1;

        cout << "@@@ " << time << " @@@ " << endl;
    }
#endif //TEST_TIME

    int iSectInd = CSCRegisterMap::FindSectNameInd("MCFPGA0");

#ifdef EMULATOR
    int n_emu = MCFPGA_ASICS;
#else
    CSCKalosRT *pRT = m_pDpin96CardImp->getKalosRT();

    pRT->w_rt_init_vars();
#endif

	if (n_emu > 0)	
	{
		for(int i=0; i < 2; i++, iSectInd++)
		{
			if(m_firmwareLevel != keDpin96_VMC)
			{
				BrdWrite(1, iSectInd, RegInd::m_MC_RST);
				BrdWrite(1, iSectInd, RegInd::m_MC_DM_INIT);
			}
			else
			{
				BrdWrite(1, iSectInd, RegInd::sm_VMC_RST);
			}

#if !defined(EMULATOR)
			CSCUtilImpl::DMD_wait(10.0E-06);
#endif

			ChkDramStat(iSectInd);
			if (n_emu <= 1)
				break;
		}
	}
/*
    if (n_emu > 0) {
        BrdWrite(1, iSectInd, RegInd::m_MC_RST);
        BrdWrite(1, iSectInd, RegInd::m_MC_DM_INIT);
        ChkDramStat(iSectInd);

        if (n_emu > 1) {
            BrdWrite(1, ++iSectInd, RegInd::m_MC_RST);
            BrdWrite(1, iSectInd, RegInd::m_MC_DM_INIT);
            ChkDramStat(iSectInd);
        }
    }
*/

	m_eDramBusTurn[0] = m_eDramBusTurn[1] = Bus_Read;
    m_eSramBusTurn[0] = m_eSramBusTurn[1] = Bus_Read;

#ifdef EMULATOR

    unsigned int iSize = getDramSize() * DRAM_3BIT_DATA_WIDTH;
    unsigned int *p = m_pDramData = new unsigned int[iSize];;

    for (unsigned int i = 0; i < iSize; i++)
        *p++ = 0xFFFFFFFF;      //0; 
/*
   *(p + 0) = 0x0;
   *(p + 1) = 0xFFFF0000;
   *(p + 2) = 0xFFFFFFFF;
   *(p + 3) = 0x0;
   *(p + 4) = 0xFFFF0000;
   *(p + 5) = 0xFFFFFFFF;

   *(p + 0) = 0xFFFFFFFF;
   *(p + 1) = 0x0000FFFF;
   *(p + 2) = 0;
   *(p + 3) = 0xFFFFFFFF;
   *(p + 4) = 0x0000FFFF;
   *(p + 5) = 0;
*/

    iSize = SRAM_BYTE_SIZE;
    m_pSramData = new unsigned int[2][2][SRAM_BYTE_SIZE];

    memset(m_pSramData, -1, 2 * 2 * iSize * sizeof(int));
#endif //EMULATOR
}

void
CSCInstDpin96::ChkDramStat(int iSectInd)
{
    const unsigned int DRAM_BUSY = 1;
    unsigned int dramStatus = DRAM_BUSY;

    while (dramStatus == DRAM_BUSY) {
        BrdRead(dramStatus, iSectInd, RegInd::m_MC_DM_STAT, 0);
#ifndef EMULATOR
        CSCBuCommon::usleep(MC_STATE_CHK);
#endif //EMULATOR
    }
}

void
CSCInstDpin96::WriteDram(int iSectInd, unsigned int addr,
                         unsigned int *pWrData, unsigned int count,
                         unsigned int macro, unsigned int vecWidth)
{
    // The following steps come from the MC FPGA overview slides.
	
	if(m_firmwareLevel != keDpin96_VMC)
	{
		BrdWrite(1, iSectInd, RegInd::m_MC_RST);
		BrdWrite(1, iSectInd, RegInd::m_MC_DM_INIT);
	}
	else
	{
		BrdWrite(1, iSectInd, RegInd::sm_VMC_RST);
	}
	
#if !defined(EMULATOR)
	CSCUtilImpl::DMD_wait(10.0E-06);
#endif
	
    ChkDramStat(iSectInd);
	
#if defined(DPIN96_REV_B)
    // Set up vector width
    BrdWrite(vecWidth, iSectInd, RegInd::m_MC_VEC_WDTH);
    //CSCBuCommon::usleep(1);
#endif
	
	if(m_firmwareLevel != keDpin96_VMC)
	{
		// Specify DRAM macro
		BrdWrite(macro, iSectInd, RegInd::m_MC_DM_MCRO);
		//CSCBuCommon::usleep(1);
	}
	
#if defined(DPIN96_REV_B)
    // Specify data compression mode
    BrdWrite(m_MC_VEC_XOR_OFF, iSectInd, RegInd::m_MC_VEC_XOR_MOD);
    //CSCBuCommon::usleep(1);
#endif
	
#if defined(DPIN96_REV_B)
    // Set DRAM start address
    BrdWrite(addr, iSectInd, RegInd::m_MC_DM_ADD_MIN);
    //CSCBuCommon::usleep(1);
    // flush address to DRAM
    BrdWrite(1, iSectInd, RegInd::m_MC_DM_ADD_MIN_LD);
    //CSCBuCommon::usleep(1);
#else
	if(m_firmwareLevel != keDpin96_VMC)
	{
		// Set DRAM start address
		BrdWrite(addr, iSectInd, RegInd::sm_MC_DM_ADD_START_MAIN);
		//CSCBuCommon::usleep(1);
		// flush address to DRAM
		BrdWrite(1, iSectInd, RegInd::sm_MC_DM_ADD_START_LD);
		//CSCBuCommon::usleep(1);
	}
	else
	{
		// set auto-fetch & flush
		BrdWrite(0x0083, iSectInd, RegInd::sm_VMC_VLC_CSR, 0);
		// set vector start addr
		BrdWrite(addr, iSectInd, RegInd::sm_VMC_VLD_PTR, 0);
		check_VLD_busy(iSectInd);
	}
#endif
	
 
	// Write data to DRAM.

	if(m_firmwareLevel != keDpin96_VMC)
	{
		// After 6 writes, MC_FPGA automatically dumps data to DRAM, and DRAM addr
		// ptr automatically increments by 1.
		for (unsigned int i = 0; i < count; i++) {
			BrdWrite(*(pWrData + i), iSectInd, RegInd::m_MC_DM_WR_DAT);
			//CSCBuCommon::usleep(1);
		}
	}
	else
	{
		// In VMC, each cache location has its own address, so you can't just write
		// to the same addr 7 times.
		
#if defined(DIRECT_ACCESS_ALT)
		
		CSCBringupFrame *pMainFrame = wxGetApp().GetFrame();
		bool bAddrValidate = pMainFrame->GetDpin96RawAddrValid();
		pMainFrame->SetDpin96RawAddrValid(false);
#endif
		
		for (unsigned int i = 0; i < count; i++) {
			
#if defined(DIRECT_ACCESS_ALT)
			unsigned int vlcAddr = VLC_CACHE_ADDR + (((i%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
			WriteInstAddr(*(pWrData + i), vlcAddr);
#else
			unsigned int vlcAddr = i%NUM_WORDS_PER_VECT;
			BrdWrite(*(pWrData + i), iSectInd, RegInd::sm_VMC_VLC_DIRECT_ACCESS, vlcAddr);
#endif
			
			increment_VLC_addr(iSectInd, i);
			//wxLogDebug("WriteDram");
		}
		
#if defined(DIRECT_ACCESS_ALT)
		pMainFrame->SetDpin96RawAddrValid(bAddrValidate);
#endif
		
		// Flush once after last write.
		BrdWrite(0x200, iSectInd, RegInd::sm_VMC_VLC_CSR, 0);
	}

    m_eDramBusTurn[CSCRegisterMap::m_pSectionNames[iSectInd].chipId] = Bus_Write;
	
#ifdef EMULATOR
    memcpy(m_pDramData + addr * count, pWrData, count * sizeof(unsigned int));
#endif //EMULATOR
	
}



void
CSCInstDpin96::ReadDram(int iSectInd, unsigned int addr,
                        unsigned int *pRdData, unsigned int count,
                        unsigned int macro, unsigned int vecWidth)
{
#ifdef TEST_TIME
    for (unsigned int t = 0; t < 1667; t++);    //1667 ~ 5uS
#endif //TEST_TIME

    if (m_eDramBusTurn[CSCRegisterMap::m_pSectionNames[iSectInd].chipId] ==
        Bus_Write) {
        ChkDramStat(iSectInd);
        m_eDramBusTurn[CSCRegisterMap::m_pSectionNames[iSectInd].chipId] =
            Bus_Read;
    }

#if defined(DPIN96_REV_B)
    // Set up vector width
    BrdWrite(vecWidth, iSectInd, RegInd::m_MC_VEC_WDTH);
    //CSCBuCommon::usleep(1);
#endif

	if(m_firmwareLevel != keDpin96_VMC)
	{
		// Specify DRAM macro
		BrdWrite(macro, iSectInd, RegInd::m_MC_DM_MCRO);
		//CSCBuCommon::usleep(1);
	}

#if defined(DPIN96_REV_B)
    // Specify data compression mode
    BrdWrite(m_MC_VEC_XOR_OFF, iSectInd, RegInd::m_MC_VEC_XOR_MOD);
    //CSCBuCommon::usleep(1);
#endif

#if defined(DPIN96_REV_B)
    // Set DRAM start address
    BrdWrite(addr, iSectInd, RegInd::m_MC_DM_ADD_MIN);
    //CSCBuCommon::usleep(1);
    // flush address to DRAM
    BrdWrite(1, iSectInd, RegInd::m_MC_DM_ADD_MIN_LD);
    //CSCBuCommon::usleep(1);

#else

	if(m_firmwareLevel != keDpin96_VMC)
	{
		// Set DRAM start address
		BrdWrite(addr, iSectInd, RegInd::sm_MC_DM_ADD_START_MAIN);
		//CSCBuCommon::usleep(1);
		// flush address to DRAM
		BrdWrite(1, iSectInd, RegInd::sm_MC_DM_ADD_START_LD);
	}		
	else
	{
		// set auto-fetch & flush
		BrdWrite( 0x0083, iSectInd, RegInd::sm_VMC_VLC_CSR, 0);
		// set vector start addr
		BrdWrite(addr, iSectInd, RegInd::sm_VMC_VLD_PTR, 0);
		check_VLD_busy(iSectInd);
		//CSCBuCommon::usleep(1);
	}
#endif

    // Read data from DRAM.
    // 'count' must be an integer multiple of 6/8 (rev B) or 7 (rev C).


#if defined(DIRECT_ACCESS_ALT)

   CSCBringupFrame *pMainFrame = wxGetApp().GetFrame();
   bool bAddrValidate = pMainFrame->GetDpin96RawAddrValid();
   pMainFrame->SetDpin96RawAddrValid(false);
#endif

    for (unsigned int i = 0; i < count; i++) 
	{
		if(m_firmwareLevel != keDpin96_VMC)
		{
			BrdRead(*(pRdData + i), iSectInd, RegInd::m_MC_DM_RD_DAT, 0);
			//CSCBuCommon::usleep(1);
		}
		else
		{
			// In VMC, each cache location has its own address, so you can't just read
		   // from the same addr 7 times.

#if defined(DIRECT_ACCESS_ALT)
			unsigned int uiPrevData = 0;
			unsigned int vlcAddr = VLC_CACHE_ADDR + (((i%NUM_WORDS_PER_VECT)) * VMC_CACHE_INCREMENT);
			ReadL(vlcAddr, *(pRdData + i), uiPrevData);
#else
			unsigned int vlcAddr = i%NUM_WORDS_PER_VECT;
			BrdRead(*(pRdData + i), iSectInd, RegInd::sm_VMC_VLC_DIRECT_ACCESS, vlcAddr);
#endif
		   increment_VLC_addr(iSectInd, i);

		   //wxLogDebug("ReadDram");
		}
    }


#if defined(DIRECT_ACCESS_ALT)
    pMainFrame->SetDpin96RawAddrValid(bAddrValidate);
#endif

#ifdef EMULATOR
    memcpy(pRdData, m_pDramData + addr * count, count * sizeof(unsigned int));
#endif //EMULATOR

}

void
CSCInstDpin96::EnableDramAccess(int iSectInd)
{
#if !defined(DPIN96_REV_B)
    BrdWrite(1, iSectInd, RegInd::sm_MC_STOP);
#endif //DPIN96_REV_B
#ifndef EMULATOR
    CSCBuCommon::usleep(10);
#endif //EMULATOR
}



bool CSCInstDpin96::check_VLD_busy(int iSectInd, unsigned int csr_timeout)
{
	unsigned int csr_busy = 0xffffffff;
	
	while (((csr_busy & 0x3000000) != 0) && (csr_timeout > 0)) {
		BrdRead(csr_busy, iSectInd, RegInd::sm_VMC_VLC_CSR, 0);
		csr_timeout--;
	}
	if (csr_timeout == 0) {
		cout << "Warning:  timeout while setting VMC_VLD_PTR!" << endl;
		return true;
	}
	return false;
}


// Similar to check_VLD_busy, but checks the capture memory pointer status.
// Return value:  true = busy or timeout occurred.
//                false = not busy.
bool CSCInstDpin96::check_CLC_busy(int iSectInd, unsigned int csr_timeout)
{
	unsigned int csr_busy = 0xffffffff;
	
	while (((csr_busy & 0x3000000) != 0) && (csr_timeout > 0)) {
		BrdRead(csr_busy, iSectInd, RegInd::sm_VMC_CLC_CSR, 0);
		csr_timeout--;
	}
	if (csr_timeout == 0) {
		cout << "Warning:  timeout while setting VMC_CLC_PTR!" << endl;
		return true;
	}
	return false;
}

void CSCInstDpin96::increment_VLC_addr(int iSectInd, unsigned int offset)
{
   //double delay = 20.0E-06;    // wait interval, in seconds
   //int    timeout = 10;        // BI timeout interval, in units of loop count.

   if ((offset % NUM_WORDS_PER_VECT) == (NUM_WORDS_PER_VECT - 1))  {
      // Increment the vector memory pointer.
      BrdWrite(0x400, iSectInd, RegInd::sm_VMC_VLC_CSR, 0);
      //CSCUtilImpl::DMD_wait(delay);
      //check_bi_fifo_busy(timeout);
   }
}
void CSCInstDpin96::increment_CLC_addr(int iSectInd, unsigned int offset)
{
   //double delay = 20.0E-06;    // wait interval, in seconds
   //int    timeout = 10;        // BI timeout interval, in units of loop count.

   if ((offset % (NUM_WORDS_PER_CAPTURE)) == (NUM_WORDS_PER_CAPTURE - 1))  {
      // Increment the vector memory pointer.
      BrdWrite(0x400, iSectInd, RegInd::sm_VMC_CLC_CSR, 0);
      //CSCUtilImpl::DMD_wait(delay);
      //check_bi_fifo_busy(timeout);
   }
}


void
CSCInstDpin96::VmcCaptureRd(int iSectInd, unsigned int addr,
                        unsigned int *pRdData, unsigned int count)
{
    if (m_eDramBusTurn[CSCRegisterMap::m_pSectionNames[iSectInd].chipId] == Bus_Write) 
	{
        ChkDramStat(iSectInd);
        m_eDramBusTurn[CSCRegisterMap::m_pSectionNames[iSectInd].chipId] = Bus_Read;
    }


   // set auto-fetch & flush
   BrdWrite( 0x0083, iSectInd, RegInd::sm_VMC_CLC_CSR, 0);
   // set vector start addr
   BrdWrite(addr, iSectInd, RegInd::sm_VMC_CLC_PTR, 0);
   check_CLC_busy(iSectInd);
   
    //CSCBuCommon::usleep(1);

    // Read data from DRAM.
    // 'count' must be an integer multiple of 6/8 (rev B) or 7 (rev C).


#if defined(DIRECT_ACCESS_ALT)

   CSCBringupFrame *pMainFrame = wxGetApp().GetFrame();
   bool bAddrValidate = pMainFrame->GetDpin96RawAddrValid();
   pMainFrame->SetDpin96RawAddrValid(false);
#endif

    for (unsigned int i = 0; i < count; i++) {

 	   // In VMC, each cache location has its own address, so you can't just read
	   // from the same addr 7 times.

#if defined(DIRECT_ACCESS_ALT)
        unsigned int uiPrevData = 0;
        unsigned int vlcAddr = CLC_CACHE_ADDR + (((i%NUM_WORDS_PER_CAPTURE)) * VMC_CACHE_INCREMENT);
        ReadL(vlcAddr, *(pRdData + i), uiPrevData);
#else
        unsigned int vlcAddr = i%NUM_WORDS_PER_CAPTURE;
        BrdRead(*(pRdData + i), iSectInd, RegInd::sm_VMC_CLC_DIRECT_ACCESS, vlcAddr);
#endif
       increment_CLC_addr(iSectInd, i);

       //wxLogDebug("VmcCaptureRd");
    }


#if defined(DIRECT_ACCESS_ALT)
    pMainFrame->SetDpin96RawAddrValid(bAddrValidate);
#endif

#ifdef EMULATOR
    memcpy(pRdData, m_pDramData + addr * count, count * sizeof(unsigned int));
#endif //EMULATOR
}

void
CSCInstDpin96::VmcCaptureWr(int iSectInd, unsigned int addr,
                         unsigned int *pWrData, unsigned int count)
{
    // The following steps come from the MC FPGA overview slides.
	
	BrdWrite(1, iSectInd, RegInd::sm_VMC_RST);
	
#if !defined(EMULATOR)
	CSCUtilImpl::DMD_wait(10.0E-06);
#endif
	
    ChkDramStat(iSectInd);
	
	// set auto-fetch & flush
	BrdWrite(0x0083, iSectInd, RegInd::sm_VMC_CLC_CSR, 0);
	// set vector start addr
	BrdWrite(addr, iSectInd, RegInd::sm_VMC_CLC_PTR, 0);
	check_CLC_busy(iSectInd);
	
 
	// Write data to DRAM.

   // In VMC, each cache location has its own address, so you can't just write
   // to the same addr 7 times.

#if defined(DIRECT_ACCESS_ALT)

   CSCBringupFrame *pMainFrame = wxGetApp().GetFrame();
   bool bAddrValidate = pMainFrame->GetDpin96RawAddrValid();
   pMainFrame->SetDpin96RawAddrValid(false);
#endif

   for (unsigned int i = 0; i < count; i++) {
      
#if defined(DIRECT_ACCESS_ALT)
     unsigned int vlcAddr = CLC_CACHE_ADDR + (((i%NUM_WORDS_PER_CAPTURE)) * VMC_CACHE_INCREMENT);
     WriteInstAddr(*(pWrData + i), vlcAddr);
#else
     unsigned int vlcAddr = i%NUM_WORDS_PER_CAPTURE;
     BrdWrite(*(pWrData + i), iSectInd, RegInd::sm_VMC_CLC_DIRECT_ACCESS, vlcAddr);
#endif

      increment_CLC_addr(iSectInd, i);
    }

#if defined(DIRECT_ACCESS_ALT)
    pMainFrame->SetDpin96RawAddrValid(bAddrValidate);
#endif

   // Flush once after last write.
   BrdWrite(0x200, iSectInd, RegInd::sm_VMC_CLC_CSR, 0);

    m_eDramBusTurn[CSCRegisterMap::m_pSectionNames[iSectInd].chipId] = Bus_Write;
	
#ifdef EMULATOR
    memcpy(m_pDramData + addr * count, pWrData, count * sizeof(unsigned int));
#endif //EMULATOR
	
}

//=====================================================================
//    SRAM
//=====================================================================

void
CSCInstDpin96::ChkSramStat(int iSectInd)
{
    const unsigned int SRAM_BUSY = 1;
    unsigned int dramStatus = SRAM_BUSY;

    while (dramStatus == SRAM_BUSY) {
        BrdRead(dramStatus, iSectInd, RegInd::m_MC_SM_STAT, 0);
#ifndef EMULATOR
        CSCBuCommon::usleep(MC_STATE_CHK);
#endif //EMULATOR
    }
}

void
CSCInstDpin96::WriteSram(int iSectInd, unsigned int addr,
                         unsigned int *pWrData, unsigned int count,
                         int iSramInd)
{
    // The following steps come from the MC FPGA overview slides.

    // Set up vector width
    BrdWrite(m_MC_VEC_WIDTH_3BIT, iSectInd, RegInd::m_MC_VEC_WDTH);
    // Specify data compression mode
    BrdWrite(m_MC_VEC_XOR_OFF, iSectInd, RegInd::m_MC_VEC_XOR_MOD);
    // Set SRAM start address
    BrdWrite(addr, iSectInd, RegInd::m_MC_SM_ADD_MIN);
    // Force load of SRAM start address 
    BrdWrite(1, iSectInd, RegInd::m_MC_SM_ADD_MIN_LD);
    // Specify the SRAM macro
    BrdWrite(iSramInd, iSectInd, RegInd::m_MC_SM_SEL);

    // Write data to SRAM.
    // After 8 writes, MC_FPGA automatically dumps data to SRAM, and SRAM addr
    // ptr automatically increments by 1.
    for (unsigned int i = 0; i < count; i++) {
        BrdWrite(*(pWrData + i), iSectInd, RegInd::m_MC_SM_WR_DAT);
    }
    int chipId = CSCRegisterMap::m_pSectionNames[iSectInd].chipId;

    m_eSramBusTurn[chipId] = Bus_Write;

#ifdef EMULATOR
// memcpy( m_pSramData[iSramInd] + addr * count, pWrData, count * sizeof(unsigned int));
    memcpy(m_pSramData[chipId][iSramInd] + addr * count, pWrData,
           count * sizeof(unsigned int));
#endif //EMULATOR

}


void
CSCInstDpin96::ReadSram(int iSectInd, unsigned int addr,
                        unsigned int *pRdData, unsigned int count,
                        int iSramInd)
{
    int chipId = CSCRegisterMap::m_pSectionNames[iSectInd].chipId;

    if (m_eSramBusTurn[chipId] == Bus_Write) {
        ChkSramStat(iSectInd);
        m_eSramBusTurn[chipId] = Bus_Read;
    }
    // Set up vector width
    BrdWrite(m_MC_VEC_WIDTH_3BIT, iSectInd, RegInd::m_MC_VEC_WDTH);
    // Specify data compression mode
    BrdWrite(m_MC_VEC_XOR_OFF, iSectInd, RegInd::m_MC_VEC_XOR_MOD);
    // Set SRAM start address
    BrdWrite(addr, iSectInd, RegInd::m_MC_SM_ADD_MIN);
    // Force load of SRAM start address 
    BrdWrite(1, iSectInd, RegInd::m_MC_SM_ADD_MIN_LD);
    // Specify the SRAM macro
    BrdWrite(iSramInd, iSectInd, RegInd::m_MC_SM_SEL);

    // Read data from SRAM.
    for (unsigned int i = 0; i < count; i++) {
        BrdRead(*(pRdData + i), iSectInd, RegInd::m_MC_SM_RD_DAT, 0);
    }

#ifdef EMULATOR
// memcpy( pRdData, m_pSramData[iSramInd] + addr * count, count * sizeof(unsigned int));
    memcpy(pRdData, m_pSramData[chipId][iSramInd] + addr * count,
           count * sizeof(unsigned int));
#endif //EMULATOR

}

void
CSCInstDpin96::SavePageReg()
{
    unsigned int uiPrevData;

    ReadReg(m_uiBiPageData, CSCRegisterMap::m_iBi, CSCRegisterMap::m_iBiPage,
            0, uiPrevData);
// ReadL( RegAddress(CSCRegisterMap::m_iBiPage), m_uiBiPageData, uiPrevData);
    m_uiBiPageData &= RegMask(CSCRegisterMap::m_iBiPage);
}

void
CSCInstDpin96::RestorePageReg()
{
    WriteReg(m_uiBiPageData, CSCRegisterMap::m_iBi, CSCRegisterMap::m_iBiPage,
             0);
// WriteInstAddr(m_uiBiPageData, RegAddress(CSCRegisterMap::m_iBiPage));
}

wxString
CSCInstDpin96::SavedBiPage()
{
    return wxString::Format("0x%X", m_uiBiPageData);
}

wxString
CSCInstDpin96::CurrentBiPage()
{
    return wxString::Format("0x%X", BiPageValue());
}

void
CSCInstDpin96::SaveBiPage()
{
    unsigned int uiPrevData;

    ReadReg(m_uiBiPage, CSCRegisterMap::m_iBi, CSCRegisterMap::m_iBiPage, 0,
            uiPrevData);
//   ReadL( RegAddress(CSCRegisterMap::m_iBiPage), m_uiBiPage, uiPrevData);
    m_uiBiPage &= RegMask(CSCRegisterMap::m_iBiPage);
	
}

void
CSCInstDpin96::RestoreBiPage()
{
    WriteReg(m_uiBiPage, CSCRegisterMap::m_iBi, CSCRegisterMap::m_iBiPage, 0);
// WriteInstAddr(m_uiBiPage, RegAddress(CSCRegisterMap::m_iBiPage));
}

void
CSCInstDpin96::ChnlRegWrRealData(unsigned int &uiWrData, int iSectInd,
                                 int iRegInd)
{
    //int iInd = CSCRegisterMap::m_pSectionNames[iSectInd].iIndex;
    int iChipNo = CSCRegisterMap::m_pSectionNames[iSectInd].chipId;

    if (iChipNo == CSCRegisterMap::IC_BROADCAST)
        iChipNo = 0;

    if (iRegInd == CSCRegisterMap::SectionChnlRegInd(iSectInd)) {
        if (IsOmniSect(iSectInd)) {
            if (uiWrData < OMNI_IO_CHANNELS) {
                uiWrData +=
                    OMNI_IO_CHANNELS * (iChipNo +
                                        m_iDpin96OrdinalInd * OMNI_ASICS);
            } else if (uiWrData <= UTIL_CHNL_1) {
                unsigned int baseAdrs =
#if defined(EMULATOR)
                    3072;      // RT_VP_UTIL_0
#else
		m_pDpin96CardImp->getVPM()->getUtil_DiagMapOffset();
#endif
		uiWrData =  baseAdrs + (uiWrData - UTIL_CHNL_0) + (iChipNo * UTIL_CHNLS);

// 		uiWrData += (m_iDpin96OrdinalInd * m_pChips[iInd].nChips +
// 			     iChipNo) * UTIL_CHNLS + (uiWrData - UTIL_CHNL_0);
            }
        } else if (uiWrData < IC_CHANNELS) {
            uiWrData += IC_CHANNELS * m_iDpin96OrdinalInd;
        }
    }
}

void
CSCInstDpin96::Init()
{
    if (wxGetApp().GetBuMode() != CSCBringupApp::BU_LIGHT) {
        CSCBiPageSaver BiPageSaver(*this);

        SavePageReg();
        InitDram();
    }
}

// { PG 
bool
CSCInstDpin96::PgStart(int iOmnis , unsigned int uiBurstStartAddr )
{
#if defined(DEVICE_DRIVER)
    assert(iOmnis);
    CSCBiPageSaver BiPageSaver(*this);

    DMD_TRY 

    //m_pDpin96CardImp->init(Dpin96OrdinalIndex());
    CSCKalosRT * pRT = m_pDpin96CardImp->getKalosRT();
    pRT->setInstrumentInfo(GetInstrumentInfo());

    setup_history_ram(iOmnis);


//    // Seed the Linear Feedback Shift Reg (LFSR).
//    // It contains the post-run fail signature.
//    // Be sure to set the VP list first.
//    // Init the LFSR _before loading the pattern!  BJW, 2005-03-28
//    pRT->w_rt_vp_set_vp(RT_VP_ALL_CH);
//    pRT->w_rt_LFSR_init(0);
//    pRT->w_rt_vp_set_vp(RT_VP_NULL);

    setup_deep_capture();

    // transfer dram to sram (prime)
    prime_from_dram((unsigned int)dpin96::Page_MemCtrl_0);
    prime_from_dram((unsigned int)dpin96::Page_MemCtrl_1);


//    // PG reset -- write to 1, then write back to zero.
//    pRT->w_K2write(OMNI, R_OM_RST, 0x6);
//    usleep(1);
//    pRT->w_K2write(OMNI, R_OM_RST, 0x0);

    return pRT->w_rt_pg_start(iOmnis ==
                              3 ? OMNI : (iOmnis == 1 ? OMNI0 : OMNI1), 
                              uiBurstStartAddr,
                              RT_RST_PG | RT_RST_FP, -1);

    DMD_CATCH
#else
    return false;
#endif //DEVICE_DRIVER
}

bool
CSCInstDpin96::PgStop()
{

#if defined(DEVICE_DRIVER)
    CSCBiPageSaver BiPageSaver(*this);

    DMD_TRY 

    CSCKalosRT * pRT = m_pDpin96CardImp->getKalosRT();
    pRT->setInstrumentInfo(GetInstrumentInfo());

    bool ret = pRT->w_rt_pg_stop();

    // Stop the omni pattern burst, and shut down the pipe to cache
    // on MCFPGA.
    pRT->w_K2write(OMNI, R_OM_PG_STOP, 0x1);
    switch (getFirmwareLevel())  {
    case keDpin96_Rev_C:
       pRT->w_K2write(MCFPGA0, R_MC_CACHE_PIPE_CONTROL, 0x4);
       break;
    case keDpin96_VMC:
    {
        csc::UINT32  data=0;

        m_pDpin96CardImp->readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_CSC_CSR, data);
        if(data & 0x300000)
            m_pDpin96CardImp->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_CSC_CSR, 0x200);

        m_pDpin96CardImp->readPageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_CSC_CSR, data);
        if(data & 0x300000)
            m_pDpin96CardImp->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_CSC_CSR, 0x200);

        // disable run mode
        m_pDpin96CardImp->writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, 0x0080);
        m_pDpin96CardImp->writePageDPIN96Reg(dpin96::Page_MemCtrl_1, A_VMC_VGEN_CSR, 0x0080);
    }
       break;
    default:
       break;
    }

    return ret;

    DMD_CATCH
#else
    return false;
#endif //DEVICE_DRIVER
}

bool
CSCInstDpin96::PgWait(int *busy)
{
#if defined(DEVICE_DRIVER)
    CSCBiPageSaver BiPageSaver(*this);

    DMD_TRY 

    CSCKalosRT * pRT = m_pDpin96CardImp->getKalosRT();
    pRT->setInstrumentInfo(GetInstrumentInfo());
    return pRT->w_rt_pg_get_busy(busy);

    DMD_CATCH
#else
    *busy = false;
    return false;
#endif //DEVICE_DRIVER
}

void CSCInstDpin96::setup_history_ram(unsigned int pageData)
{
#if defined(DEVICE_DRIVER)

   CSCKalosRT *pRT = m_pDpin96CardImp->getKalosRT();
  // const int  HISTORY_RAM_DEPTH = S_PG_HST_RAM_ALL;
   unsigned int section = Dpin96CardImpPtr()->convertPageToSection(pageData);
   csc_rt::UINT64 arm_val[1] = {0xFFFFFFFF};
   pRT->w_rt_hist_clear(section);

   // Disable all triggers, and arm on refresh counter (the least
   // likely to occur).
   pRT->w_rt_hist_set_arm_en( section, RT_HIST_ARM_REF, RT_HIST_ARM_REF);
   pRT->w_rt_hist_set_arm_val(section, RT_HIST_ARM_REF, arm_val);
   pRT->w_rt_hist_set_trig_en(section, RT_HIST_TRIG_ALL, 0);
   
   // Capture first 64 (actually, 63) cycles.
   pRT->w_K2write(section, R_PG_ARM_MOD,  1);
   pRT->w_K2write(section, R_PG_TRIG_MOD, 1);

   // Disable static stop on fail
   pRT->w_rt_pg_set_stop_on_fail(section, FALSE);

   // Log fails only.
   pRT->w_K2write(section, R_PG_HST_MOD_SOF, 1);

   // Log according to ignore URAM STV bit.
   pRT->w_K2write(section, R_PG_HST_MOD_STV, 1);

   // Store up to 63 records in history RAM (the max?).
   pRT->w_rt_hist_set_cyc_ctr(OMNI, 63);

   // set starting location for capture.
   pRT->w_K2write(section, R_PG_HST_ADD, 0);

   // Use glitch registers to store expect data, for all 4 edges.
   for (int i=0+(Dpin96OrdinalIndex()*96); i<(n_board_chnl+(Dpin96OrdinalIndex()*96)); i++)  {
      // The given section (omni) only contains 48 registers, but
      // if VP RAM is initialized properly, the other 48 iterations
      // of this loop will be ignored (i.e. write to NULL channels).
      pRT->w_rt_vp_set_vp(i);
      pRT->w_K2write(section, R_TG_HST_MOD, 0xF);
      pRT->w_rt_vp_set_vp(RT_VP_NULL);
   }
#endif //DEVICE_DRIVER
}

// This function is used to manually prime the vectors into the memory
// controller.  This is necessary to make sure vector data is present when a
// pattern burst starts.
void CSCInstDpin96::prime_from_dram(unsigned int pageData)
{
#if defined(DEVICE_DRIVER)

   assert(Dpin96CardImpPtr() != 0);

   unsigned int addr = 0;

#if defined(DPIN96_REV_B)
   const int MC_DMA_DRAM_TO_SRAM   = 0x0;
   // For 3-bit vector width mode, repeat count must be a multiple
   // of 6.  For 4-bit mode, it must be a multiple of 8.


   // 5/25/04:  must wait for 'not busy' status before starting DMA transfer.
   check_dram_busy(pageData, 10);

   cout << "Programming register " << hex << A_MC_RELOAD_COUNT << dec <<
           " to " << m_reload_count << endl;

   Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_RELOAD_COUNT, m_reload_count);
   csc::UINT32 checkData;
   Dpin96CardImpPtr()->readPageDPIN96Reg(pageData, A_MC_RELOAD_COUNT, checkData);
   if (checkData != m_reload_count)  {
      sout << "Reload Count readback failed:  " << checkData << endl;
   }


   // Set DRAM start address
   Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN, addr);
   // flush address to DRAM
   Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_DM_ADD_MIN_LD, 1);
   // Specify DMA length (size) -- number of vectors, not # words
   // Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_DMA_LNTH, max(count, 128));
   Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_DMA_LNTH, 2048);
   // Specify DMA direction  (dram to sram)
   Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_DMA_DIR, MC_DMA_DRAM_TO_SRAM);
   // start
   int block_addr = (addr >> 11) & 0xFFF;
   sout << "Priming from block addr " << hex << block_addr << dec << endl;
   m_DCInterface->LogMessage(sout, keDCLOG_ALL);
   Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_PRIM_SM, block_addr);

   // check status again
   wait_for_dram_busy(pageData, 100);
   check_dram_busy(pageData, 10);

   // Priming is always done on 2K block addr boundaries.
   // In case the pattern start addr in DRAM is not on a 2K block
   // boundary, we'll set the SRAM starting address to the appropriate
   // offset from the start of block -- the lower 11 bits of addr.
   Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_SM_ADD_MIN, addr & 0x7FF);
   Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_SM_ADD_MIN_LD, 1);
#endif

   switch (getFirmwareLevel())  {
   case keDpin96_Rev_C:
      // 5/25/04:  must wait for 'not busy' status before starting DMA transfer.
      check_dram_busy(pageData, 10);

      Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
      CSCUtilImpl::DMD_wait(1.0e-06);
      // Set DRAM start address
      Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_MAIN, addr);
      // flush address to DRAM
      Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_DM_ADD_START_LD, 1);

      // start
      //wxLogDebug("Priming from dram addr %x\n", addr);
      // Write bit D0 to prime the cache / start the pipe.
      // But first, make sure the pipe has been shut down (bit D2).
      Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x4);
      CSCUtilImpl::DMD_wait(1.0e-06);
      Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_MC_CACHE_PIPE_CONTROL, 0x1);
      CSCUtilImpl::DMD_wait(4.0e-06);

      // check status again
      //wait_for_dram_busy(pageData, 100);
      check_dram_busy(pageData, 10);
      break;
   case keDpin96_VMC:
      // set auto-fetch & flush
      //Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_VMC_VLC_CSR, 0x0083);
      // set vector start addr
      //Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_VMC_VLD_PTR, addr);
      //check_VLD_busy(pageData);

      // start
       //wxLogDebug("Priming from dram addr %x\n", addr);
      // Disable run mode, in order to write to other VGEN ctrl bits.
      Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0080);

      // Reset the VMC sequencer
      Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x8000);

/*
      // Set vector start addr pointer
      Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_VMC_PVC_RUN_PTR, addr);
*/
      // Init the VMC sequencer.  How does this differ from a reset?
      Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0400);
      CSCUtilImpl::DMD_wait(10.0E-06);
      
      // set run mode #1 (MCFPGA compatible)
      Dpin96CardImpPtr()->writePageDPIN96Reg(pageData, A_VMC_VGEN_CSR, 0x0081);
      CSCUtilImpl::DMD_wait(10.0E-06);
      
      break;

   default:
      break;
   }
#endif //DEVICE_DRIVER
}


// This function will wait until MC_DM_STAT (the Dram
// busy flag) goes low, or until the specified number
// of loop iterations has timed out.  This routine
// assumes that MC_DM_STAT is already high (1) upon
// entry.  If you don't want to blindly assume that,
// then call wait_for_dram_busy().
//##ModelId=4194F3F80348
int CSCInstDpin96::check_dram_busy(unsigned int pageData, unsigned int timeout)
{
#if defined(DEVICE_DRIVER)

   if (getFirmwareLevel() == keDpin96_Rev_C) {
       UINT32  dramStatus;
      const unsigned int    DRAM_BUSY = 1;

      CSCTesterMode  *tmode = CSCTesterMode::getInstance();
      if (tmode->getTesterMode() == csc::keSimulation)  {
         // This is a work-around for a timing problem in simulation:
         // the reset/init firmware logic takes too long to complete.
         // In hardware, it's faster than the CPU, but in simulation,
         // it's much slower.
         sleep(10);
      }

      dramStatus = DRAM_BUSY;
      while ((dramStatus == DRAM_BUSY) && (timeout > 0))  {
         Dpin96CardImpPtr()->readPageDPIN96Reg(pageData, A_MC_DM_STAT, dramStatus);
         usleep(1000);
         timeout--;
      }
      // sout << endl;

      if (timeout == 0)  {
         cerr << "Warning:  timeout occurred in check_dram_busy()!" << endl;
         return (-1);
      }
   }
#endif //DEVICE_DRIVER

   return(0);
}


void CSCInstDpin96::setup_deep_capture()

{
#if defined(DEVICE_DRIVER)

   if (getFirmwareLevel() != keDpin96_VMC)  
       return;

   // CGEN reset
    Dpin96CardImpPtr()->writePageDPIN96Reg(dpin96::Page_MemCtrl_All, A_VMC_CGEN_CSR, 0x8000);

    // set mode 2:  capture all vectors between FC_start and FC_end
    Dpin96CardImpPtr()->writePageDPIN96Reg(dpin96::Page_MemCtrl_All, A_VMC_CGEN_CSR, 0x0082);
    
    // Set capture load ptr to 0 (start of capture ram).
    Dpin96CardImpPtr()->writePageDPIN96Reg(dpin96::Page_MemCtrl_All, A_VMC_CSC_PTR, 0x0000);
    
    // set auto-fetch & flush
    Dpin96CardImpPtr()->writePageDPIN96Reg(dpin96::Page_MemCtrl_All, A_VMC_VLC_CSR, 0x0083);

#endif //DEVICE_DRIVER
}

//  PG }

#ifdef STATUS_MAILBOX
///// StatusMailbox {///////////////////////////////////////////////////////////

const char *
    CSCInstDpin96::sm_chFaultNames[] = {
    "Power",
    "Temperature"
};

bool
CSCInstDpin96::HasStatusMailbox()
{
#if defined(EMULATOR)
    return true;
#else
    return !!getBoardStatusServer();
#endif
}

bool
CSCInstDpin96::getBusMasteringState()
{
    return m_bBusMasteringState;
}

void
CSCInstDpin96::setBusMasteringState(bool bEnable)
{
#if !defined(EMULATOR)
    if (bEnable) {
        getBoardStatusServer()->EnableBusMastering();
    } else {
        getBoardStatusServer()->DisableBusMastering();
    }
#endif

    m_bBusMasteringState = bEnable;
}

void
CSCInstDpin96::FaultNamesArr(const char **&pchFaultNames, int &iFaults)
{
    pchFaultNames = sm_chFaultNames;
    iFaults = sizeof(sm_chFaultNames) / sizeof(char *);
}

void
CSCInstDpin96::GenFault(int iFault)
{
#if defined(EMULATOR)
    wxString strStatusFlag;
    int iFlag = 0;

    switch (iFault) {
     case 0:
         iFlag = 0x2;
         break;
     case 1:
         iFlag = 0x8;
         break;
     default:
         break;
    }

    strStatusFlag.Printf("M0:S%i / Dpin96 : 0000 %04X\n",
                         BoardOrdinalIndex() * 2, iFlag);
    wxGetApp().GetFrame()->getStatusMailboxTextCtrl()->
        AppendText(strStatusFlag);

#else

    CSCDpin96StatusServer *pDpin96StatusServer =
        (CSCDpin96StatusServer *) getBoardStatusServer();

    switch (iFault) {
     case 0:
         pDpin96StatusServer->GenPowerFault();
         break;
     case 1:
         pDpin96StatusServer->GenTemperatureFault();
         break;
     default:
         break;
    }
#endif
};

/////  StatusMailbox }///////////////////////////////////////////////////////////
#endif //STATUS_MAILBOX

void CSCInstDpin96::setFirmwareLevel(teFirmwareLevel level)
{
   // Set the flag indicating if the hardware is VMC firmware or other.
   m_firmwareLevel = level;
}

CSCInstDpin96::teFirmwareLevel CSCInstDpin96::getFirmwareLevel(void)
{
   // Return a flag indicating if the hardware is VMC firmware or other.
   return(m_firmwareLevel);
}

#ifndef EMULATOR

// Use the same rules for determining firmware revision as used in the 
// CSCDPIN96VecBlkTrnsp_RevC class.  That's where this function was copied
// from.
void CSCInstDpin96::checkFirmware( )
{
    setFirmwareLevel(keDpin96_unknown);
    CSCFPGAVersion m_fpga0( "MC0", 0, 0, 0 );
    CSCFPGAVersion m_fpga1( "MC1", 0, 0, 0 );
    csc::UINT32  mcPage;

    CSCTHConfigMap    *pTHConfig   = CSCTHConfigMap::getInstance();
    csc::teOnlineMode testerMode   = pTHConfig->get_THConfigMode();


    CSCFPGAVersion vmcFPGA ( "MC0", 4, 0, 0 );

    if ( testerMode == csc::keOnline ) {
      
      csc::UINT32 uiMajor = 0;
      csc::UINT32 uiMinor = 0;
      csc::UINT32 uiBuild = 0;
      for (csc::UINT32 mc_num =0; mc_num < 2; mc_num++ ) {
         switch (mc_num) {
         case 0:
            mcPage      = FindSectInd("MCFPGA0");
            break;
         case 1:
            mcPage      = FindSectInd("MCFPGA1");
            break;
         default:
            cerr << "Unknown MC num selected in " << __func__ << endl;
            break;
         }

        if ( getFirmwareRev( mcPage, uiMajor, uiMinor, uiBuild ) == false) {
          return;
        }

        if( mc_num == 0 ) {
          m_fpga0.setMajorVer( uiMajor );
          m_fpga0.setMinorVer( uiMinor );
          m_fpga0.setBuildVer( uiBuild );
        } else if( mc_num == 1) {
          m_fpga1.setMajorVer( uiMajor );
          m_fpga1.setMinorVer( uiMinor );
          m_fpga1.setBuildVer( uiBuild );
        }
      } 

      if( m_fpga0 > vmcFPGA ) {
         setFirmwareLevel(keDpin96_VMC);
      }
      else {
         setFirmwareLevel(keDpin96_Rev_C);
      }
    }
    
    if (getenv("DMD_DPIN96_VMC") != NULL){
       setFirmwareLevel(keDpin96_VMC);
    }


}

bool CSCInstDpin96::getFirmwareRev( csc::UINT32 mcPage, csc::UINT32 &major, 
         csc::UINT32 &minor, csc::UINT32 &build )
{
   unsigned int regData = 0;
   unsigned int uiPrevData;

   ReadReg(regData, mcPage, RegInd::sm_VMC_FW_REV, 0, uiPrevData);


   if ((regData == 0xFFFFFFFF) || (regData == 0xFFFFFF )) {
      return false;
   }
   major = (regData >> 16) & 0xFF;
   minor = (regData >> 8 ) & 0xFF;
   build =  regData & 0xFF;
   return true;
}
#endif


//bool
//CSCInstrument::IsDpin96()
//{
//    csc::teInstrumentType tpInst = InstrumentType();
//
//    return tpInst == csc::keInstrumentType_DPin96
//        || tpInst == csc::keInstrumentType_empty
//        || tpInst == csc::keInstrumentType_Unknown;
//};


int CSCInstDpin96::SrciptFuncType(int iFuncInd)
{
	return m_arrCardFuncs[iFuncInd].iFuncTypeInd;
}


const char* 
CSCInstDpin96::InstrumentTypeName()
{
#if defined(DEVICE_DRIVER)
    return m_pchInstName;
#else
    return CSCBuCommon::InstrumentTypeName[InstrumentType()];
#endif
}

//===============================================================================
//              CSCDPIN96CardImp 
//===============================================================================

#if defined(EMULATOR)

#ifdef __WXGTK__
#include <unistd.h>
#endif

#if defined(_MSC_VER)
#define CSCDPIN96CardImpEmu CSCDPIN96CardImp
#endif

bool
CSCDPIN96CardImpEmu::init(unsigned int)
{
#if 1

// cout << "cout --- init()" << endl;
// printf("printf --- init()\n");
    printf("init()\n");
#else
/*
   cout << "cout : CSCDPIN96CardImp::init(unsigned int )" << endl;
   fprintf(stderr, "stderr: 1 CSCDPIN96CardImp::init()\n");
   fprintf(stdout, "stdout: CSCDPIN96CardImp::init()\n");
   printf("printf: CSCDPIN96CardImp::init()\n");
   fprintf(stderr, "stderr: 2 CSCDPIN96CardImp::init()\n");
*/
    for (int i = 0; i < 1000; i++) {
        printf("%09d\n", i);
        CSCBuCommon::usleep(10);
    }
#endif
    return true;
};

bool
CSCDPIN96CardImpEmu::sot()
{
#if 1
    printf("sot()\n");
#else
    for (int i = 0; i < 10; i++)
        printf(" #%d    sot()\n", i);
#endif
    return true;
};

bool
CSCDPIN96CardImpEmu::eot()
{
#if 1
    printf("eot()\n");
#else
    for (int i = 0; i < 100; i++)
        printf(" #%d    eot()\n", i);
#endif
    return true;
};
#endif


#if !defined(EMULATOR)
//===============================================================================
//              CSCDPIN96CardImp 
//===============================================================================

BuDPIN96CardImp::BuDPIN96CardImp(CSCDPIN96CardImp * pDpin96CardImpl):
m_pDpin96CardImpl(pDpin96CardImpl)
{
}

bool
BuDPIN96CardImp::setPPmuBankRelay(const bool state, csc::UINT32 iRelay)
{
    csc::UINT32 wPMUstate = 0;

    getPPmuBankRelays(wPMUstate);
    wPMUstate = state ? (wPMUstate | iRelay) : (wPMUstate & ~iRelay);
    setPPmuBankRelays(wPMUstate);
    return true;
}
bool
BuDPIN96CardImp::getPPmuBankRelays(csc::UINT32 & wPMUstate)
{
    m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_PE);
    m_pDpin96CardImpl->readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_GRP_SEL,
                                     wPMUstate);
    return true;
}

bool
BuDPIN96CardImp::setPPmuBankRelays(csc::UINT32 wPMUstate)
{
    m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_PE);
    m_pDpin96CardImpl->writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_GRP_SEL,
                                      wPMUstate);
    m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_PE);
    return true;
}

//////////////////////////////////////////////////////////////////////////

bool
BuDPIN96CardImp::setADCRelay(const bool state, csc::UINT32 iRelay)
{
    csc::UINT32 wADCstate = 0;

    getADCRelays(wADCstate);

    wADCstate = state ? (wADCstate | iRelay) : (wADCstate & ~iRelay);

    setADCRelays(wADCstate);
    return true;
}
bool
BuDPIN96CardImp::setADCRelays(csc::UINT32 wADCstate)
{
    m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_ADC);
    m_pDpin96CardImpl->writePageDPIN96Reg(dpin96::Page_IC_0,
                                      A_ANS_ADC_IN_RLY_CNTL, wADCstate);
	usleep(100);
    //m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_ADC);
    return true;
}

bool
BuDPIN96CardImp::getADCRelays(csc::UINT32 & wADCstate)
{
    m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_ADC);
    m_pDpin96CardImpl->readPageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_IN_RLY_CNTL,
                                     wADCstate);
    return true;
}

//////////////////////////////////////////////////////////////////////////

bool
BuDPIN96CardImp::setCalResRelays(const bool state, csc::UINT32 whichRelays)
{
    csc::UINT32 wRESstate = 0;

    getCalResRelays(wRESstate);
    wRESstate =
        state ? (wRESstate | whichRelays) : (wRESstate & ~whichRelays);
    setCalResRelays(wRESstate);
    return true;
}
bool
BuDPIN96CardImp::setCalResRelays(csc::UINT32 wRESstate)
{
    m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_CAL_R_CNTL);
    m_pDpin96CardImpl->writePageDPIN96Reg(dpin96::Page_IC_0,
                                      A_ANS_ADC_CAL_RLY_CNTL, wRESstate);
    m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_CAL_R_CNTL);
    return true;
}

bool
BuDPIN96CardImp::getCalResRelays(csc::UINT32 & wRESstate)
{
    m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_CAL_R_CNTL);
    m_pDpin96CardImpl->readPageDPIN96Reg(dpin96::Page_IC_0,
                                     A_ANS_ADC_CAL_RLY_CNTL, wRESstate);
    return true;
}

//////////////////////////////////////////////////////////////////////////

bool
BuDPIN96CardImp::getBPCalBusRelay(bool & state)
{
    csc::UINT32 wState = 0;

    m_pDpin96CardImpl->readPageDPIN96Reg(dpin96::Page_IC_0, A_BI_CAL_BUS_RLY,
                                     wState);

    state = !!(wState & 1);
    return true;
}

bool
BuDPIN96CardImp::getADCMeasResult(csc::UINT32 & measResult)
{
    // Check if ADC is ready for data read back
    // Read back register IC_SRDS_BSY, bit 3, busy bit
    if (!m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_ADC))
        return false;

    // read back ADC measured result from ANS_ADC_DAT
    return m_pDpin96CardImpl->readPageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_DAT,
                                            measResult);
}

bool
BuDPIN96CardImp::setVRefVolt(csc::UINT32 uiCalDac)
{
    m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_DAC);
    m_pDpin96CardImpl->writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_DAC,
                                      0xD00000 | uiCalDac);
    m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_DAC);
    return true;
}

bool
BuDPIN96CardImp::getVRefVolt(csc::UINT32 & uiCalDac)
{
    m_pDpin96CardImpl->hardware_Busy(dpin96::HardwareBusy_DAC);
    m_pDpin96CardImpl->readPageDPIN96Reg(dpin96::Page_IC_0, A_ANS_DAC, uiCalDac);
    uiCalDac &= 0xFFFF;
    return true;
}

bool
BuDPIN96CardImp::convertVHexToValue(int rngType, csc::UINT16 hexValue,
                                    double &value)
{
    return m_pDpin96CardImpl->convertVHexToValue((pate::VRangeSelect) rngType,
                                                 hexValue, value);
}

csc::UINT16 BuDPIN96CardImp::convertVoltToHex(int rngType, double voltage)
{
    return m_pDpin96CardImpl->convertVoltToHex((pate::VRangeSelect) rngType,
                                               voltage);
}

bool
BuDPIN96CardImp::setVIH(unsigned int grpNo, const double range,
                        const double dVal)
{
    return m_pDpin96CardImpl->setVIH(grpNo, range, dVal);
};

bool
BuDPIN96CardImp::setVIL(unsigned int grpNo, const double range,
                        const double dVal)
{
    return m_pDpin96CardImpl->setVIL(grpNo, range, dVal);
};

bool
BuDPIN96CardImp::setVIHH(unsigned int grpNo, const double range,
                         const double dVal)
{
    return m_pDpin96CardImpl->setVIHH(grpNo, range, dVal);
};

bool
BuDPIN96CardImp::setVOH(unsigned int grpNo, const double range,
                        const double dVal)
{
    return m_pDpin96CardImpl->setVOH(grpNo, range, dVal);
};

bool
BuDPIN96CardImp::setVOL(unsigned int grpNo, const double range,
                        const double dVal)
{
    return m_pDpin96CardImpl->setVOL(grpNo, range, dVal);
};

bool
BuDPIN96CardImp::setPPmuVHighLimit(unsigned int grpNo, const double range,
                                   const double dVal)
{
    return m_pDpin96CardImpl->setPPmuVHighLimit(grpNo, range, dVal);
};

bool
BuDPIN96CardImp::setPPmuVLowLimit(unsigned int grpNo, const double range,
                                  const double dVal)
{
    return m_pDpin96CardImpl->setPPmuVLowLimit(grpNo, range, dVal);
};

bool
BuDPIN96CardImp::setVClampHi(unsigned int grpNo, const double range,
                             const double dVal)
{
    return m_pDpin96CardImpl->setVClampHi(grpNo, range, dVal);
};

bool
BuDPIN96CardImp::setVClampLo(unsigned int grpNo, const double range,
                             const double dVal)
{
    return m_pDpin96CardImpl->setVClampLo(grpNo, range, dVal);
};

bool
BuDPIN96CardImp::setVForce(unsigned int grpNo, const double range,
                           const double dVal)
{
    return m_pDpin96CardImpl->setVForce(grpNo, range, dVal);
};

bool
BuDPIN96CardImp::getVIH(unsigned int pinNum, double &dVal)
{
    return m_pDpin96CardImpl->getVIH(pinNum, dVal);
};

bool
BuDPIN96CardImp::getVIL(unsigned int pinNum, double &dVal)
{
    return m_pDpin96CardImpl->getVIL(pinNum, dVal);
};

bool
BuDPIN96CardImp::getVIHH(unsigned int pinNum, double &dVal)
{
    return m_pDpin96CardImpl->getVIHH(pinNum, dVal);
};

bool
BuDPIN96CardImp::getVOH(unsigned int pinNum, double &dVal)
{
    return m_pDpin96CardImpl->getVOH(pinNum, dVal);
};

bool
BuDPIN96CardImp::getVOL(unsigned int pinNum, double &dVal)
{
    return m_pDpin96CardImpl->getVOL(pinNum, dVal);
};

bool
BuDPIN96CardImp::getPPmuVHighLimit(unsigned int pinNum, double &dVal)
{
    return m_pDpin96CardImpl->getPPmuVHighLimit(pinNum, dVal);
};

bool
BuDPIN96CardImp::getPPmuVLowLimit(unsigned int pinNum, double &dVal)
{
    return m_pDpin96CardImpl->getPPmuVLowLimit(pinNum, dVal);
};

bool
BuDPIN96CardImp::getVClampHi(unsigned int pinNum, double &dVal)
{
    return m_pDpin96CardImpl->getVClampHi(pinNum, dVal);
};

bool
BuDPIN96CardImp::getVClampLo(unsigned int pinNum, double &dVal)
{
    return m_pDpin96CardImpl->getVClampLo(pinNum, dVal);
};

bool
BuDPIN96CardImp::getVForce(unsigned int pinNum, double &dVal)
{
    return m_pDpin96CardImpl->getVForce(pinNum, dVal);
};


bool
BuDPIN96CardImp::setVFI(unsigned int grpNo, const double range,
                        const double dVal)
{
    unsigned int uiVal =
        m_pDpin96CardImpl->convertVoltToHex(pate::VRangeSelect_IR, dVal);
    m_pDpin96CardImpl->loadPateDataByPin(grpNo, A_PE_LVL_V_FI, uiVal);
    return true;
}

bool
BuDPIN96CardImp::getVFI(unsigned int pinNum, double &dVal)
{
    csc::UINT16 uiVal = 0;

    m_pDpin96CardImpl->getPateDataFromHWByPin(pinNum, A_PE_LVL_V_FI, uiVal);
    m_pDpin96CardImpl->convertVHexToValue(pate::VRangeSelect_IR, uiVal, dVal);
    return true;
};

#endif // !EMULATOR

CSCBiPageSaver::CSCBiPageSaver(CSCInstDpin96 & pInstDpin96):
m_pInstDpin96(pInstDpin96)
{
    m_pInstDpin96.SaveBiPage();
}

CSCBiPageSaver::~CSCBiPageSaver()
{
    m_pInstDpin96.RestoreBiPage();
}

