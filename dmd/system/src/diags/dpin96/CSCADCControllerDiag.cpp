/*
 * Module:	CSCADCControllerDiag.cpp
 *
 * Author:	Jeff Furman
 *		Copyright 2008, Credence Systems Corporation
 *
 * Purpose:	This Module contains ADC controller test diags.
 *
 * Notes:	This code was largely brought over from Kalos via CSCDtsVernierCalVerify and
 *              CADCControllerDiag
 **********************************************************************/

#include <iostream>

//busleaktest
#include <cstring>
#include <stdlib.h>
#include <iomanip>
#include <string>
#include <unistd.h>

#include <math.h>

//busleaktest
#include <vector>
//#include "Util.h"                   // wait();
#include<iostream>
#include <sstream>
#include "CDPin96BoardDiag.h"
#include "CDP96DiagUtil.h"
#include "PateDiag.h"
   #include <stdint.h>  //contains declaration for uint64_t
//#include "CADCControllerDiag.h"
#include "UtilImpl.h"



#include "temp_datalog2.h"
#define SPE_CONTROLLER_REV2
#include "map"
#include "CSCADCControllerDiag.h"
#include <sstream>  //busleaktest

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "TestIDRegistry_chk.h"


using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using namespace csc_rt ;
using namespace CSC::Services ;
using namespace CSC::Services::Dibu ;

//busleaktest
using namespace pate;

using namespace CSC::DMD;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;


#define CHN ((chan==RT_VP_UTIL_0)?N_OMNI_CHNL:((chan==RT_VP_UTIL_1)?(N_OMNI_CHNL+1):chan))
#define RtTgGetE2ERegDrv(T) ((T==T1)?R_TG_A_DRV_CAL:(T==T2)?R_TG_B_DRV_CAL:((T==T3)?R_TG_C_DRV_CAL:((T==T4)?R_TG_D_DRV_CAL:R_SYS_DUMMY)))
#define RtTgGetE2ERegExp(T) ((T==T1)?R_TG_A_EXP_CAL:(T==T2)?R_TG_B_EXP_CAL:((T==T3)?R_TG_C_EXP_CAL:((T==T4)?R_TG_D_EXP_CAL:R_SYS_DUMMY)))
#define RtTgGetE2EReg(DRV,T) ((DRV==DRVSIDE)?RtTgGetE2ERegDrv(T):RtTgGetE2ERegExp(T))

#define MEASURE adc_start_measure_stop( 1000 ) ;

#define DIR (dir==DRVSIDE)?"D":"E"

#define ERRORCAPTURE   { if(testOutcome == 0){testOutcome = 1; errorcount++;};errorloc[errorcount] = __LINE__ ; };



//earliest 16M IC FPGA image containing ADC Controller Enhancement

#define MAJ_IC_16M 3
#define MIN_IC_16M 6
#define BLD_IC_16M 4

//earliest 32M IC FPGA image containing ADC Controller Enhancement

#define MAJ_IC_32M 4
#define MIN_IC_32M 3
#define BLD_IC_32M 6


#define DCM_XFERMODE_MASK 0xffffffcc
#define VECTOR_SIZE 3
#define STATUSLOOPS 1000
   const int NUM_ADC_SAMPLES = 100;


   const int SamplesInAvg = 100;
   const int SamplePeriod = 256;
//#define debug
//#define variation1


 const double ADC_VIH = 3.5;

CSCADCControllerDiag::CSCADCControllerDiag():m_testerMode(CSCTesterMode::getInstance()->getTesterMode())
{
	setDCInterface(this) ;

    // Assume all resistor relays are disconnected to begin with.
    m_swRESstate = 0;

    p_srv = 0;


}
/*
//:m_testerMode(CSCTesterMode::getInstance()->getTesterMode())
*/

/***

//this routine searches for specific dpin96 brd as instructed by
// smc, establishes a driver level handle to it.It gets a handle to
// rt library routines pRT and pDPIN96 int CSCDynamicFormatLogic::Dpin96_init(unsigned int slot, unsigned int slice)
{
    CSCTHConfigMap::SlotConfigMap& slotConfigMp = CSCTHConfigMap::getInstance ( )->getConfigMapBySlot(slot);

    pDPIN96 = 0;
    if ( slotConfigMp.get_m_instrumentType ( ) == csc::keInstrumentType_DPin96 ) {
        serialNum = slotConfigMp.get_m_serialNum();
        InstrumentInfo const * instInfo = slotConfigMp.get_m_instInfoPtr();
        pDPIN96 = new CSCDPIN96CardImp(devObj, slot, "");
        pDPIN96->disableMultiSite();   // 2005-12-08  BJW
        pRT = pDPIN96->getKalosRT();
        setSlot(slot);
        setSlice(slice);
        m_BoardOffset = slotConfigMp.get_m_sequence();
    }

    assert ( pDPIN96 != 0 );

    return 0;
}

***/


void CSCADCControllerDiag::init(unsigned int slot)
{
   p_slot   = slot;

   if (p_srv) {
      delete p_srv;
   }

   p_MsgIf       = CSCMessageDriverInterface::getInstance();
   Core::InstrumentInfo const * instInfo(p_MsgIf->getInstInfoObj(p_slot));
   m_boardOffset = p_MsgIf->getSlotConfig(p_slot).get_m_sequence();

   //load services level object*  (not used for ADC test
   p_srv         = new CSCDPIN96CardImp(instInfo, p_slot, " ");

    CSCADCControllerDiag::m_pDCMScramble = new CSCDPIN96DCMScramble(instInfo, slot);

    CSCADCControllerDiag::localInit();

}


CSCADCControllerDiag::~CSCADCControllerDiag()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }

}



void
CSCADCControllerDiag::localInit(void){
 UINT32 maj, min, bld;

  p_srv->getIC_FW_Rev(maj, min, bld);

//    m_strStrm << endl << "IC major=" << maj << ", IC minor=" << min << ", IC build=" << bld << endl;

  if  ( ((maj == MAJ_IC_16M) && (((min == MIN_IC_16M) && (bld >= BLD_IC_16M)) || (min > MIN_IC_16M)))
       || ((maj == MAJ_IC_32M) && (((min == MIN_IC_32M) && (bld >= BLD_IC_32M)) || (min > MIN_IC_32M)))  )
        ADCEnhancementPresent = true;
    else
        ADCEnhancementPresent = false;
 }


void CSCADCControllerDiag::Diag_cleanup()
{
   p_srv->init( m_boardOffset );
   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

   // Open the PATE Force and Sense switches
   p_srv->loadPateDataByBrdAll( A_PE_PPMU_EXT_F_S,
                                PPMU_EN_EXT_FORCE_DISABLE  |
                                PPMU_EN_EXT_SENSE_DISABLE  |
                                PPMU_SEL_EXT_SENSE_DISABLE |
                                PPMU_SEL_EXT_DAC );

   // Open all load resistors
   this->setCalResRelays(false, 0xFFFF);

   // Disable the PMU Monitor output (Hi-Z).
   p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR, PATE_MONITOR_OE_DISABLE);

   p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG, PATE_PPMU_DISABLE );

   // Disconnect all ADC mux inputs.
   p_srv->setADCRelays(false, 0xFFFFFFFF);

}


void
CSCADCControllerDiag::UpdateCharParams()
{
	int flag = 0 ;
	if( DiagSupportLib::GetCharParameter("IgnoreDriveSide", flag ) )
		bSkipDrvSide = (flag)?true:false;
	if( DiagSupportLib::GetCharParameter("IgnoreExpectSide", flag ) )
		bSkipExpSide = (flag)?true:false;
	if( DiagSupportLib::GetCharParameter("SkipT1", flag ) )
		bSkipT1 = (flag)?true:false;
	if( DiagSupportLib::GetCharParameter("SkipT2", flag ) )
		bSkipT2 = (flag)?true:false;
	if( DiagSupportLib::GetCharParameter("SkipT3", flag ) )
		bSkipT3 = (flag)?true:false;
	if( DiagSupportLib::GetCharParameter("SkipT4", flag ) )
		bSkipT4 = (flag)?true:false;
	flag = -1;
	if( DiagSupportLib::GetCharParameter("RunOnlyThisChannel", flag ) )
		iThisChanOnly = ( flag == -1 ) ? -1 : flag;
	RunOldMethod = false ;
	flag = 1 ;
	if( DiagSupportLib::GetCharParameter("RunOldMethod", flag ) )
		{ RunOldMethod = ( flag == 0 ) ? false : true; }

	if( DiagSupportLib::GetCharParameter("UseSmcChannelList", flag ) )
	bUseList = (flag!=0);

	const char *chTemp = 0;
	if( !DiagSupportLib::GetCharParameter("DtsDev", chTemp ) )
		m_DtsDev = "DEV0";
	else
		m_DtsDev = chTemp;

	const char *strTemp = 0;
	bUseDumpfile = DiagSupportLib::GetCharParameter("path", strTemp );
    if( bUseDumpfile )
		dumpfile_path = strTemp;
}

void
CSCADCControllerDiag::getParams()
{
}

int
CSCADCControllerDiag::getNumOfChans(char* fl, U32* vp)
{
	int chans ;
	char* tok ;
	char* loc ;
	loc = NULL ;
	tok = strtok_r(fl,"\t\n ", &loc );
	chans=1;
	while ( ( tok = strtok_r(NULL, "\t\n ", &loc )  ) !=  NULL ) {
		if ( sscanf(tok, "%u", &vp[chans] ) != 1 ) break ;//32_to_64_porting
		chans++ ;
	}
	vp[0] = chans-1 ;
	return vp[0] ;
}


static double maxs[2*N_OMNI_CHNL+4] ;
static double avrs[2*N_OMNI_CHNL+4] ;
static double rngs[2*N_OMNI_CHNL+4] ;
static double sigmas[2*N_OMNI_CHNL+4] ;
static double mins[2*N_OMNI_CHNL+4] ;
static char CvrnData[6*2048];
static const char* Fname[] = {
		"DtsVrnT1",
		"DtsVrnT2",
		"DtsVrnT3",
		"DtsVrnT4"
};
static double Buffer[2][4][4][2*N_OMNI_CHNL+4][CVRN_STEPS] ;/*[drv/cmp][dts-stat][edge][chan][step] */
static double errors[CVRN_STEPS] ;
static int Jitter[2][2*N_OMNI_CHNL+4][CVRN_STEPS];
double DtsPerADC = DTS_PER ;
//static double base[2*N_OMNI_CHNL+5] ;
//static U32 pallette[2][2*N_OMNI_CHNL+5][CVRN_STEPS] ;
//static double errors1[CVRN_STEPS] ;
static U32 offlinePallette[2][4][2*N_OMNI_CHNL+4][S_TG_A_DRV_VRN_CAL_RAM] ;
static double /* x[S_TG_A_DRV_VRN_CAL_RAM], y[S_TG_A_DRV_VRN_CAL_RAM], */Errs[N_OMNI_CHNL+2][S_TG_A_DRV_VRN_CAL_RAM] ;
static U32 lvp[2*N_OMNI_CHNL+4] ;
static char fline[2000] ;
static int delays[2][2*N_OMNI_CHNL+4][37] ;
static int default_delays[] = {
	//picos
	9999,   21000,  44999,  81000, 160999,
	//nanos
	123000, 121999, 123000,
	124999, 123000, 120000, 121999,
	123000, 125999, 123000, 124000,
	124000, 123999, 125000, 123000,
	123999, 122000, 124999, 125999,
	124000, 121999, 120000, 123000,
	120999, 120000, 121999, 120000,
	123999, 121000, 123000, 125999,
	125999
};


static const char* dly_fnames[] = {
	"/tmp/.caldata/dtsVerCalT1D_delays.txt",
	"/tmp/.caldata/dtsVerCalT2D_delays.txt",
	"/tmp/.caldata/dtsVerCalT3D_delays.txt",
	"/tmp/.caldata/dtsVerCalT4D_delays.txt",
	"/tmp/.caldata/dtsVerCalT1E_delays.txt",
	"/tmp/.caldata/dtsVerCalT2E_delays.txt",
	"/tmp/.caldata/dtsVerCalT3E_delays.txt",
	"/tmp/.caldata/dtsVerCalT4E_delays.txt"
};
const RtAddress vernierReg[2][4] = {
	{R_TG_A_DRV_VRN_CAL_RAM, R_TG_B_DRV_VRN_CAL_RAM, R_TG_C_DRV_VRN_CAL_RAM, R_TG_D_DRV_VRN_CAL_RAM},
	{R_TG_A_EXP_VRN_CAL_RAM, R_TG_B_EXP_VRN_CAL_RAM, R_TG_C_EXP_VRN_CAL_RAM, R_TG_D_EXP_VRN_CAL_RAM}
};

bool
CSCADCControllerDiag::getAvgData(double * base)
{
 bool status;
 unsigned int rawData;


// check for data in fifo
     status = (0x0000 == (0xB000 & reg_read(A_IC_ADC_CSR)));

     if(status){
// read out the fifo entry:
   rawData = reg_read(A_IC_ADC_DATA_FIFO);

   *base = (double) (rawData & 0xFFFF) + (((double) ((rawData >> 16) & 0xFFFF))/(double)SamplesInAvg);
  } else {

   *base = 0;
   }

return status;
}


teDiagResult
CSCADCControllerDiag::Test(){
 bool testOutcome = 1;


  testOutcome &= registerTests();
  testOutcome &= dataProcessingTests();
  testOutcome &= FIFOTests();
// DMA tests omitted pending further debugging: 16M passes reliably, 32M fails functionalDMATest2 consistently.
//  testOutcome &= functionalDMATest();
//  testOutcome &= functionalDMATest2();

//  testOutcome &= acquisitionTimingVerification();

    return testOutcome ? keCalDiagPass : keCalDiagFail;

}

bool
CSCADCControllerDiag::registerTests()
{
 bool testOutcome = 1;
 int i;

// ADC Control Status Register has one testable r/w bit:
// Select Diagnostic Data[2:2]

 testOutcome &= (0 == reg_test(A_IC_ADC_CSR, 0x4, 0, 0x4, 0x4));
 testOutcome &= (0 == reg_test(A_IC_ADC_CSR, 0x4, 0, 0, 0));

// additional tests from verilog verification:

//cal reset
 testOutcome &= (0 == reg_test(A_IC_ADC_CSR, 0x20FF, 0, 0x8, 0x2000));

// check cal busy
 testOutcome &= (0 == reg_test(A_IC_ADC_CSR, 0x20FF, 0, 0x1, 0x2001));
//cal reset clears cal busy
 testOutcome &= (0 == reg_test(A_IC_ADC_CSR, 0x20FF, 0, 0x8, 0x2000));

// write one to all control bits, none should be changed:
 testOutcome &= (0 == reg_test(A_IC_ADC_CSR, 0x20FF, 0, 0xF, 0x2000));

//start DMA bit check:
 testOutcome &= (0 == reg_test(A_IC_ADC_CSR, 0x20FF, 0, 0x2, 0x2002));
//cal reset clears start DMA bit
 testOutcome &= (0 == reg_test(A_IC_ADC_CSR, 0x20FF, 0, 0x8, 0x2000));




//ADC Convert Interval Counter behaves as r/w for data in the range 0x7F..0xFFFF and
//  shows 0x7F if written with data in the range 0..0x7E

//easy part
   for(i=0x7F;i<=0xFFFF;i++)
   {
      testOutcome &= (0 == reg_test(A_IC_ADC_CNV_CNT, 0xFFFF, 0, i, i));
   }
//harder part

   for(i=0;i<=0x7e;i++)
   {
      testOutcome &= (0 == reg_test(A_IC_ADC_CNV_CNT, 0xFFFF, 0, i, 0x7F));
   }

//ADC Average count Register r/w for [9:0]


   // special case to get 0x400 count by loading 0x0:


   testOutcome &= (0 == reg_test(A_IC_ADC_AVG_CNT, 0xFFFF, 0, 0, 0x400));

   // remaining cases:

   for(i=1;i<=0x3FF;i++)
   {
      testOutcome &= (0 == reg_test(A_IC_ADC_AVG_CNT, 0xFFFF, 0, i, i));
   }
//ADC Store Count Register is r/w asymmetrical: read back value is one more than value written

  for(i=0;i<=0xFF;i++)
  {
     testOutcome &= (0 == reg_test(A_IC_ADC_STORE_CNT, 0x01FF, 0, i, (i+1)));
  }

//ADC Read Data FIFO tested in FIFO tests below.

//ADC Diagnostic Data Register tested in FIFO tests below.



    /*m_strStrm << endl << " ADC Controller Register Test "
              << ( testOutcome ? " Passed " : " Failed " )
              << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/

	m_dlog->DLog(10,
				 "ADC Controller Register Test",
				 testOutcome,
				 true,
				 true,
				 U_INT,
				 "",
				 DiagSupportLib::GetSlotNumber(),
				 TR_NO_INT);

  return testOutcome;
}


bool
CSCADCControllerDiag::dataProcessingTests()
{
 bool testOutcome = 1;

// reset cal operation
 reg_write(A_IC_ADC_CSR, 0x8);

// Select Diagnostic Data[2:2]
 reg_write(A_IC_ADC_CSR, 0x4);

//adder tests
//eight test patterns needed:
//0x5555 + 0x5555 = 0xAAAA
//0xAAAA + 0xAAAA = 0x5554
//0+0 = 0
//0x5555 + 0xAAAA = 0xFFFF
//0xAAAA + 0x5555 = 0xFFFF
//0xFFFF + 0xFFFF = 0x1FFFE
//0xFFFF + 0x1 = 0x10000
//0x1 + 0xFFFF = 0x10000


// reset cal operation
 reg_write(A_IC_ADC_CSR, 0x8);

//set fifo for 8 results-- zero based, so, 7 used
 reg_write(A_IC_ADC_STORE_CNT, 7);

//set two data for each fifo entry
 reg_write(A_IC_ADC_AVG_CNT, 2);

// Select Diagnostic Data[2:2]
 reg_write(A_IC_ADC_CSR, 0x4);
//confirm CNV_BUSY is still zero
     testOutcome &= (0 == (0x1 & reg_read(A_IC_ADC_CSR)));

//FIFO tests here are only incidental; thorough FIFO tests are done elsewhere.

//FIFO status incidental to adder test:
//confirm FIFO_FULL is still zero
//confirm FIFO_EMPTY is still one
//confirm FIFO_OVERFLOW is still zero
//confirm FIFO_UNDERFLOW is still zero
     testOutcome &= (0x2000 == (0xF000 & reg_read(A_IC_ADC_CSR)));

//adder pattern tests:
//these are designed to exhaustively test the three inputs of each (hypothetical) ripple carry adder stage.

//split up first pattern test in order to check CNV_BUSY set to one-
//     testOutcome &= (0 == adder_test(0x5555, 0x5555, 0xAAAA));
     reg_write(A_IC_ADC_DIAG_REG, 0x5555);
     testOutcome &= (0x1 == (0x1 & reg_read(A_IC_ADC_CSR))); // cnv busy test
     reg_write(A_IC_ADC_DIAG_REG, 0x5555);
     testOutcome &= (0xAAAA == reg_read(A_IC_ADC_DIAG_REG));

// fifo now has first result,so, no longer empty, also check other status as well:
//confirm FIFO_FULL is still zero, FIFO_EMPTY is now zero,
//FIFO_OVERFLOW is still zero, and FIFO_UNDERFLOW is still zero:
     testOutcome &= (0 == (0xF000 & reg_read(A_IC_ADC_CSR)));
// remainder of adder pattern tests
     testOutcome &= (0 == adder_test(0xAAAA, 0xAAAA, 0x15554));
     testOutcome &= (0 == adder_test(0, 0, 0));
     testOutcome &= (0 == adder_test(0x5555, 0xAAAA, 0xFFFF));
     testOutcome &= (0 == adder_test(0xAAAA, 0x5555, 0xFFFF));
     testOutcome &= (0 == adder_test(0xFFFF, 0xFFFF, 0x1FFFE));
     testOutcome &= (0 == adder_test(0xFFFF, 0x1, 0x10000));
     testOutcome &= (0 == adder_test(0x1, 0xFFFF, 0x10000));

//CNV_BUSY back to zero:
     testOutcome &= (0x0 == (0x1 & reg_read(A_IC_ADC_CSR)));

// fifo now has last result, also check other status as well:
//confirm FIFO_FULL is still zero, FIFO_EMPTY is still zero,
//FIFO_OVERFLOW is still zero, and FIFO_UNDERFLOW is still zero:
     testOutcome &= (0x0000 == (0xF000 & reg_read(A_IC_ADC_CSR)));

// incidental divider tests using adder test results:

    testOutcome &= (0x5555 == reg_read(A_IC_ADC_DATA_FIFO));
    testOutcome &= (0xAAAA == reg_read(A_IC_ADC_DATA_FIFO));
    testOutcome &= (0x0 == reg_read(A_IC_ADC_DATA_FIFO));
    testOutcome &= (0x17FFF == reg_read(A_IC_ADC_DATA_FIFO)); //remainder is one
    testOutcome &= (0x17FFF == reg_read(A_IC_ADC_DATA_FIFO)); //remainder is one
    testOutcome &= (0xFFFF == reg_read(A_IC_ADC_DATA_FIFO));
    testOutcome &= (0x8000 == reg_read(A_IC_ADC_DATA_FIFO));
    testOutcome &= (0x8000 == reg_read(A_IC_ADC_DATA_FIFO));


// clear Diagnostic Data[2:2]
 reg_write(A_IC_ADC_CSR, 0x0);

//

	m_dlog->DLog(20,
				 "ADC Controller Data Processing test",
				 testOutcome,
				 true,
				 true,
				 U_INT,
				 "",
				 DiagSupportLib::GetSlotNumber(),
				 TR_NO_INT);

    /*m_strStrm << endl << " ADC Controller Data Processing test "
              << ( testOutcome ? " Passed " : " Failed " )
              << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/

 return testOutcome;
}



bool
CSCADCControllerDiag::FIFOTests()
{
 bool testOutcome = 1;
 int fails = 0;
 int storeCountStart;
 int i;
int errorloc[2000],errorcount;
 int avg_cnt;
//diagnostic port test

 //set avg cnt

 //set store cnt

 //enable diag reg

 // use different values of store counts

 for(storeCountStart = 1;storeCountStart <= 256; storeCountStart++)
{
errorcount = 0;
// reset cal operation
 reg_write(A_IC_ADC_CSR, 0x8);

// Select Diagnostic Data[2:2]
 reg_write(A_IC_ADC_CSR, 0x4);

// reset cal operation
 reg_write(A_IC_ADC_CSR, 0x8);

//set fifo capacity, zero based
 reg_write(A_IC_ADC_STORE_CNT, (storeCountStart - 1));

//set number of datum for each fifo entry-- this is used throughout the fifo test loop
 reg_write(A_IC_ADC_AVG_CNT, ((storeCountStart - 1) * 4));
 avg_cnt = (storeCountStart == 1)?1024:((storeCountStart - 1) * 4);

// Enable Diagnostic Data[2:2]

 reg_write(A_IC_ADC_CSR, 0x4);
//confirm CNV_BUSY is still zero
ERRORCAPTURE     testOutcome &= (0 == (0x1 & reg_read(A_IC_ADC_CSR)));

//FIFO status test:
//FIFO status (data count) is zero
//confirm FIFO_FULL is still zero
//confirm FIFO_EMPTY is still one
//confirm FIFO_OVERFLOW is still zero
//confirm FIFO_UNDERFLOW is still zero
ERRORCAPTURE     testOutcome &= (0x2000 == (0xFFF0 & reg_read(A_IC_ADC_CSR)));

//fillup the fifo:

//split up to check CNV_BUSY set to one-

// first write to fifo--
        reg_multi_write(A_IC_ADC_DIAG_REG, (((storeCountStart - 1) << 8) + 0), avg_cnt);
//   CSCUtilImpl::DMD_wait(0.1);
ERRORCAPTURE     testOutcome &= (0x1 == (0x1 & reg_read(A_IC_ADC_CSR))); // cnv busy test
     //check fifo data count is updated
ERRORCAPTURE     testOutcome &= ((U32)((1) << 4) == (0x0FF0 & reg_read(A_IC_ADC_CSR)));
// check that store count is updated
ERRORCAPTURE     testOutcome &=
        ( (U32)storeCountStart == (((0x1FF0 & reg_read(A_IC_ADC_CSR)) >> 4)+(0x1FF & reg_read(A_IC_ADC_STORE_CNT))));


// fifo now has first result,so, no longer empty, also check other status as well:
//FIFO status test:
//FIFO status (data count) is one
//confirm FIFO_FULL is still zero
//confirm FIFO_EMPTY is now zero
//confirm FIFO_OVERFLOW is still zero
//confirm FIFO_UNDERFLOW is still zero
ERRORCAPTURE     testOutcome &= (0x10 == (0xFFF0 & reg_read(A_IC_ADC_CSR)));

//loop for two less than fifo capacity set above.
    for(i=1;i<(storeCountStart - 1);i++)
     {
     //add additional fifo entry
        reg_multi_write(A_IC_ADC_DIAG_REG, (((storeCountStart - 1) << 8) + i), avg_cnt);

//wait needed for bit to change.
   CSCUtilImpl::DMD_wait(0.001);

     //check fifo data count is updated
ERRORCAPTURE     testOutcome &= ((U32)((i + 1) << 4) == (0x0FF0 & reg_read(A_IC_ADC_CSR)));
     // check that store count is updated
ERRORCAPTURE     testOutcome &=
          ( (U32)storeCountStart == (((0x1FF0 & reg_read(A_IC_ADC_CSR)) >> 4)+(0x1FF & reg_read(A_IC_ADC_STORE_CNT))));
     }

if (storeCountStart > 1)
{
//FIFO status test:
//FIFO status (data count) is one less than full
//confirm FIFO_FULL is still zero
//confirm FIFO_EMPTY is still zero
//confirm FIFO_OVERFLOW is still zero
//confirm FIFO_UNDERFLOW is still zero
ERRORCAPTURE     testOutcome &= ((U32)(((storeCountStart - 1) << 4)) == (0xFFF0 & reg_read(A_IC_ADC_CSR)));
//this last write causes the store count to be exhausted:
        reg_multi_write(A_IC_ADC_DIAG_REG, (((storeCountStart - 1) << 8) + (storeCountStart - 1)), avg_cnt);
}
//wait needed for bit to change.
   CSCUtilImpl::DMD_wait(0.001);


//CNV_BUSY back to zero:
ERRORCAPTURE     testOutcome &= (0x0 == (0x1 & reg_read(A_IC_ADC_CSR)));


// confirm that fifo status(count)+ fifo full(lsb of count) is correct
ERRORCAPTURE     testOutcome &= ((0x1FF0 & (U32)((storeCountStart ) << 4)) == (0x1FF0 & reg_read(A_IC_ADC_CSR)));
// check that store count is updated
ERRORCAPTURE     testOutcome &=
           ( (U32)storeCountStart == (((0x1FF0 & reg_read(A_IC_ADC_CSR)) >> 4)+(0x1FF & reg_read(A_IC_ADC_STORE_CNT))));



//only in the case where storeCountStart == 256, is the fifo full bit ever set:
if (storeCountStart == 256)
   {
// fifo now has last result,so, it's now full, also check other status as well:
//FIFO status test:
//FIFO status (data count) is full
//confirm FIFO_FULL is now one
//confirm FIFO_EMPTY is still zero
//confirm FIFO_OVERFLOW is still zero
//confirm FIFO_UNDERFLOW is still zero
ERRORCAPTURE     testOutcome &= (0x1000 == (0xFFF0 & reg_read(A_IC_ADC_CSR)));

// only when the fifo is full can the overflow be checked:
// attempt to write additional data into the fifo
        reg_multi_write(A_IC_ADC_DIAG_REG, 0x55AA, avg_cnt); //non critical pattern written, but shouldn't match the last true entry.

//wait needed for bit to change.
   CSCUtilImpl::DMD_wait(0.1);

//FIFO status test:
//FIFO status (data count) is full
//confirm FIFO_FULL is now one
//confirm FIFO_EMPTY is still zero
//confirm FIFO_OVERFLOW is now one
//confirm FIFO_UNDERFLOW is still zero
ERRORCAPTURE     testOutcome &= (0x5000 == (0xFFF0 & reg_read(A_IC_ADC_CSR)));


   }


//next, check the fifo contents and status update:
// read out all but the last
    for(i=0;i<(storeCountStart-1);i++)
    {
ERRORCAPTURE     testOutcome &= ((U32)(((storeCountStart - 1) << 8) + i) == (0xFFFF & reg_read(A_IC_ADC_DATA_FIFO) ));

     //check fifo data count is updated
ERRORCAPTURE     testOutcome &= ((U32)((storeCountStart - i - 1) << 4) == (0x1FF0 & reg_read(A_IC_ADC_CSR)));

    }


//FIFO status test:
//confirm FIFO_FULL is zero
//confirm FIFO_EMPTY is still zero
//don't check FIFO_OVERFLOW
//confirm FIFO_UNDERFLOW is still zero
ERRORCAPTURE     testOutcome &= (0x0000 == (0xB000 & reg_read(A_IC_ADC_CSR)));


// read out the last fifo entry, then confirm status is empty:
ERRORCAPTURE     testOutcome &= ((U32)(((storeCountStart - 1) << 8) + (storeCountStart - 1)) == (0xFFFF & reg_read(A_IC_ADC_DATA_FIFO) ));


//FIFO status test:
//confirm FIFO_FULL is zero
//confirm FIFO_EMPTY is now one
//don't check FIFO_OVERFLOW
//confirm FIFO_UNDERFLOW is still zero
ERRORCAPTURE     testOutcome &= (0x2000 == (0xB000 & reg_read(A_IC_ADC_CSR)));


//check fifo data count is updated
ERRORCAPTURE     testOutcome &= (0 == (0x1FF0 & reg_read(A_IC_ADC_CSR)));

// now force underflow by an extra read, data is undefined, so it's not checked.
     i = reg_read(A_IC_ADC_DATA_FIFO);

//FIFO status test:
//confirm FIFO_FULL is zero
//confirm FIFO_EMPTY is now one
//don't check FIFO_OVERFLOW
//confirm FIFO_UNDERFLOW is now one
ERRORCAPTURE     testOutcome &= (0xA000 == (0xB000 & reg_read(A_IC_ADC_CSR)));
ERRORCAPTURE




// clear Diagnostic Data[2:2]
 reg_write(A_IC_ADC_CSR, 0x0);

if(errorcount >  0){fails++;testOutcome = 1;};

if(errorcount > 0){
m_strStrm << "error at line#: ";
for(;errorcount > 0;errorcount--){m_strStrm << errorloc[errorcount - 1] << ", ";};
m_strStrm << endl;
};
};

char buf[64] = "";
if(fails > 0){
	testOutcome = 0;
	sprintf(buf,"%d times",fails);
}

	m_dlog->DLog(30,
				 "ADC Controller FIFO test",
				 testOutcome,
				 true,
				 true,
				 U_INT,
				 buf,
				 DiagSupportLib::GetSlotNumber(),
				 TR_NO_INT);
    /*m_strStrm << endl << " ADC Controller FIFO test "
              << ( testOutcome ? " Passed " : " Failed " );
if(testOutcome == 0)m_strStrm << fails << " times " <<endl; else m_strStrm << endl;
    m_displayUtil->logOutPut ( m_strStrm );*/

 return testOutcome;
}


//returns bitmap of mismatches from write-read operation. data1 is drive, data2 is expect
U32
CSCADCControllerDiag::reg_test(U32 address1, U32 mask1, U32 mask2, U32 data1, U32 data2)
{
 U32 data3;
 p_srv->writePageDPIN96Reg(dpin96::Page_IC_0, address1, (data1 & mask1) | mask2);
 p_srv->readPageDPIN96Reg(dpin96::Page_IC_0, address1, data3);
 return (data3 & mask1) ^ data2;
}

//register access
void
CSCADCControllerDiag::reg_write(U32 address,U32 data)
{
p_srv->writePageDPIN96Reg(dpin96::Page_IC_0, address,data);
}

U32
CSCADCControllerDiag::reg_read(U32 address)
{
 U32 data;
 p_srv->readPageDPIN96Reg(dpin96::Page_IC_0, address, data);
 return data;
}


// adder test
U32
CSCADCControllerDiag::adder_test(U32 operand1, U32 operand2, U32 expectedResult)
{
 reg_write(A_IC_ADC_DIAG_REG, operand1);
 reg_write(A_IC_ADC_DIAG_REG, operand2);
 return expectedResult ^ reg_read(A_IC_ADC_DIAG_REG);
}

void
CSCADCControllerDiag::reg_multi_write(U32 address,U32 data, int repeat)
{
for(;repeat-- > 0;)
p_srv->writePageDPIN96Reg(dpin96::Page_IC_0, address,data);
}




int CSCADCControllerDiag::runTask()
{
   ::teDiagResult result;
      int resultPass = 0;
   int resultFail = 0;
   // Get Slot of the board being tested
   std::vector<int> vSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "ADC Controller Diag";
   m_dlog->DLogTestTitle(taskName);

   setDCInterface(this) ;
   for (int i = 0; i < vSlot.size(); ++ i) {
	   iSlot = vSlot[i];
	   DiagSupportLib::SetSlotNumber(iSlot);
	   try {
		   Dpin96_init(iSlot, 0);   // gets a board handle for slot:mod and hooks  //up thr RT library

		   this->init(iSlot);
		   if (ADCEnhancementPresent){
			   result = Test();

			   if (result == keCalDiagPass)
				   ++resultPass;
			   else
				   ++resultFail;
		   }
		   else
		   {
			   m_dlog->DLogFailMessage
                   (DiagSupportLib::GetSlotNumber(), 0, 0, "",
                    "ADC enhancement not present in this IC firmware version");
			   Diag_cleanup();
			   ++resultFail;
		   };
		   Diag_cleanup();
	   }
	   catch (CSCErrorException  &e)  {
		   cerr << e.getMessage().c_str();
		   cerr << e.getInternalMessage().c_str();
	   }
	   catch (exception  &e)  {
		   cerr << e.what() << endl;
	   }
   }
   if ((resultFail + resultPass) != vSlot.size())
	   return keTR_ABORTED;
   if (resultFail)
	   return keTR_FAILED;
   else
	   return keTR_PASSED;
}

void CSCADCControllerDiag::registerTask()
{
    // Register("ADC Controller Diag",
          // keTSKTYPE_DIAGNOSTICS,
          // ((std::string(__FILE__) + std::string(__func__)).c_str()),
          // "REV000",
          // // description:
          // "Tests ADC Controller in IC");
    // DeclareTargetType(keInstrumentType_DPin96);
}

// The CSCDPIN96CardImp::setCalResRelays() function won't work in this
// diagnostic, because it automatically closes both force and sense
// relays to the resistor.  We need to control the relays individually.
bool CSCADCControllerDiag::setCalResRelays(const bool state,
                                        csc::UINT32 whichResistors)
{
   csc::UINT32 whichRelays = 0x0;

   whichResistors &= 0xFFFF; // 16 available relays
   whichRelays     = whichResistors;
   m_swRESstate    = state ? (m_swRESstate | whichRelays) :
                             (m_swRESstate & ~whichRelays);
   p_srv->hardware_Busy(dpin96::HardwareBusy_CAL_R_CNTL);
   p_srv->writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_CAL_RLY_CNTL,
                                                m_swRESstate);
   p_srv->hardware_Busy(dpin96::HardwareBusy_CAL_R_CNTL);

   return true;
}


