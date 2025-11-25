//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
// $Workfile: DPIN96CardImp.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003-2008 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:  May 8, 2003	
// Author:  Karen  Shi
//
// Description:  DPIN96 Digital Test card implementation class.
//             
//
// 05/08/03 KS: Created.
// 01/15/04 CKO Integrated with RT_LIB
// 01/18/04 GLS Added setTiming, getTiming, loadEdgePlacement, and loadFormat
// 02/16/04 KS  Added DC/PPmu/ADC functions.
// 03/4/04 GLS Added setTriggerCondition()
// 03/24/04 RT: Added DPIN96 fail read back fucntions
// 03/29/04 GLS Added setCaptureMode()
// 04/15/04 EG Added some DC Cal API funcs
// 05/04/04 KL add reloadCalValuesLocalCopies() in constructor (cal stuff)
// 05/19/04 CKO add one channel mode for DSIM testing
// 03/17/06 EN modify enableCaptureSegment method to support VCM 
// 08/14/08 DK Added new Vernier cal initialization with bestFit32() 


#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <math.h>

                               //group number

#define DPIN96_REV_C  1
#define VMEMADDR_MASK 0x3FFFFFFF

#include "CSCTracer.h"
#include "CSCDPIN96DRAMField.h"
#include "CSCRM_ResMap.h"
#include "UtilImpl.h"                // wait()
#include "values.h"
#include "DPIN96TGImpl.h"
#include "DPIN96FixtureCalLoader.h"
#include "CSCDPIN96TdrEngine.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include "DPIN96_BI.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo
#include "PhxUtils.h"          // Phoenix adapter card registers
#include "cosmlib/exception/Abort.h"

#include "XDB/DMD/derived/registers/DPIN96.h"

#include <algorithm>

// The stub replace the new cal value loading function for now
#define  STUB

// DCM time measurement
//#define DMD_DCM_TIME_MEASUREMENT 
#ifdef DMD_DCM_TIME_MEASUREMENT 
#include "timer.h"
static void initialize();  

 int TimerMode=TIMER_ON; 
double cpuFreq;
unsigned long long cpuCnt;
unsigned long long startCnt [TIMER_ARRAY];
unsigned long long stopCnt;
unsigned long long elapsedCnt;
unsigned long long elapsedTime;

static double cpuFreqStatic;
static int firstTime = 1;
static int firstRun = 1;
static int funcLoopCnt = 1;
#endif // DMD_DCM_TIME_MEASUREMENT

#ifdef DIAMOND_LINUX
#   include <unistd.h>
#endif
                
//#define DEBUG_PPMUMEASURE
//#define DCM_LOOP_BACK_HW_DEBUG
//#define DEBUG_SCRAMBLE_TBL


using namespace std;
using namespace csc;
using namespace CSC::DMD;
using namespace LTXC;
using namespace DMD_DPIN96::DMD; // Using direct mapped registers (NO PAGE).

//const csc::UINT32 NUM_PINS_PER_BOARD = 96;      // number of channels per brd.

// By default, the Tincident-Temperature correction is enabled.
bool CSCDPIN96CardImp::m_incidentCorrection = true;

// by default, enable interslot correction
// bool CSCDPIN96CardImp::m_interslotCorrection = true;

#if defined(DPIN96_REV_B)
std::string CSCDPIN96CardImp::m_strHardwareVersion = "Services library compiled for DPIN96_REV_B"; 
#endif

#if defined(DPIN96_REV_C)
std::string CSCDPIN96CardImp::m_strHardwareVersion = "Services library compiled for DPIN96_REV_C"; 
#endif

#if defined(DEBUG_MODE)
std::string CSCDPIN96CardImp::m_strCompMode = "Services library compiled for FLAVOR=debug";
#endif

#if defined(RELEASE_MODE)
std::string CSCDPIN96CardImp::m_strCompMode = "Services library compiled for FLAVOR=release";
#endif

const RtAddress CVRN_R[2][4] = {
	{R_TG_A_DRV_VRN_CAL_RAM, R_TG_B_DRV_VRN_CAL_RAM, R_TG_C_DRV_VRN_CAL_RAM, R_TG_D_DRV_VRN_CAL_RAM},
	{R_TG_A_EXP_VRN_CAL_RAM, R_TG_B_EXP_VRN_CAL_RAM, R_TG_C_EXP_VRN_CAL_RAM, R_TG_D_EXP_VRN_CAL_RAM}
};



#define NANO_TAPS	32
#define ALL_PICO_COMB	32
#define PICO2FEMTO	1000.0
#define	VERNIER_STEPS S_TG_ALL_VRN_CAL_RAM // 12
#define TLSB_PS  (RT_TG_TIM_LSB*1e12) // RT_TG_TIM_LSB = 19.53125e-12

static  csc::UINT32 VernierPalette_tt[VERNIER_STEPS] = { /* _tt 10ps, 127ps , 'typical-typical' OMNI process, numbers taken from CSCRT_DPIN96TimingGeneratorRT which were taken from Kalos-land. these are not likely yo change and so I just copied them over here as opposed to sharing source */
            00000, 0X002, 0X004, 0X006, 0X008, 0X00A, 0X00C, 0X021,
            0X023, 0X025, 0X027, 0X029, 0X02B, 0X040, 0X042, 0X044,
            0X046, 0X048, 0X04A, 0X04C, 0X061, 0X063, 0X065, 0X067,
            0X069, 0X06B, 0X080, 0X082, 0X084, 0X086, 0X088, 0X08A,
            0X08C, 0X0A1, 0X0A3, 0X0A5, 0X0A7, 0X0A9, 0X0AB, 0X0C0,
            0X0C2, 0X0C4, 0X0C6, 0X0C8, 0X0CA, 0X0CC, 0X0E1, 0X0E3,
            0X0E5, 0X0E7, 0X0E9, 0X0EB, 0X100, 0X102, 0X104, 0X106,
            0X108, 0X10A, 0X10C, 0X121, 0X123, 0X125, 0X127, 0X129,
            0X12B, 0X140, 0X142, 0X144, 0X146, 0X148, 0X14A, 0X14C,
            0X161, 0X163, 0X165, 0X167, 0X169, 0X16B, 0X180, 0X182,
            0X184, 0X186, 0X188, 0X18A, 0X18C, 0X1A1, 0X1A3, 0X1A5,
            0X1A7, 0X1A9, 0X1AB, 0X1C0, 0X1C2, 0X1C4, 0X1C6, 0X1C8,
            0X1CA, 0X1CC, 0X1E1, 0X1E3, 0X1E5, 0X1E7, 0X1E9, 0X1EB,
            0X200, 0X202, 0X204, 0X206, 0X208, 0X20A, 0X1F8, 0X221,
            0X223, 0X225, 0X227, 0X229, 0X22B, 0X240, 0X242, 0X244,
            0X246, 0X248, 0X24A, 0X238, 0X261, 0X263, 0X265, 0X267 };



string rngValue[pate::NUM_IR] = {
    "2 uA",
    "8 uA",
    "32 uA",
    "128 uA",
    "512 uA",
    "2 mA",
    "8 mA",
    "32 mA"
};

CSCDPIN96CardImp::CSCDPIN96CardImp(
    Core::InstrumentInfo const * instInfo,
    UINT32 slot,
    std::string resName) :
    CSCCardImpBase(instInfo, slot, csc::keInstrumentType_DPin96, resName),
    m_uiBrdOffSet(0),
    m_bOneChannel(false),
    m_bInternalLoopback(false),
    m_bMultiSite(true),
    m_arrMasks( 0 ),
    m_CMP_READ_SAMPLES(1),
    MAX_DCM_VEC_PER_READ( 8 * 1024 * 1024 ),
    m_tmsClear(true),
    m_interslotCorrection (true),
    m_ICfpga( "IC", 0, 0, 0 ),
    m_bIC_OMNI_INIT_CSR(false),
    m_is16MBrd(false),
    m_hwVersion(0),
    m_startAddress(CSC::DMD::UNUSED_LONG),
    m_applyCalWithPmuRangeChange ( true ),
    m_captureStoreAddr(0),
    m_eventChannel(-1),
    m_trigLines(0),
    m_is32M(false),
    m_bAverage(true),
    m_acTempCompCal(false),
    m_scanSetup(-1),
    m_lastOmniRecCount(0)
{
    // clear URam cache
    for (UINT32 uiRamNum = 0; uiRamNum < dpin96::MAX_OMNI_URAM_NUM; ++uiRamNum) {
	m_lastOmniUramBuf[uiRamNum] = NULL;
    }

#ifdef DMD_DCM_TIME_MEASUREMENT     
    initialize();
#endif

	// Get the board HW ID, independent of Instrument/System type.
    const Core::InstrumentId &brdId(instInfo->getInstr().getModule("DD1096").getId());
    m_is16MBrd  = brdId.partNum().find("5450") != std::string::npos;
    m_hwVersion = atoi(brdId.variationId().c_str());
    m_is32M = getVMemDepth() >= VM_32M; // Cannot test depth till hwVersion is set.

    //MAX_DCM_VEC_PER_READ = 8 * 1024 * 1024;

    //bool matchFlag = false;
#ifdef DSIM_SIMULATION
    if (getenv("DMD_ONECHANNEL_MODE") != NULL){
        m_bOneChannel = true;
    }
    if (getenv("DMD_INTERNAL_LOOPBACK_MODE") != NULL){
        m_bInternalLoopback = true;
    }
#endif
    
    m_bForceTemperatureFactorOfOne = false ;
    m_bLoadAcCalAtInit = false ; 

    CSCTHConfigMap *pTHConfig   = CSCTHConfigMap::getInstance();
    m_testerMode                = pTHConfig->get_THConfigMode();

    m_pRT = new DPIN96RT( &m_instInfo );

    //
    // required for backward compatibility
    // 
    m_pKalosRT   =  new CSCKalosRT(slot);
    m_pKalosRT->setInstrumentInfo(&m_instInfo);

    // read BrdOffset has to be before init rt_lib
    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    CSCTHConfigMap::SlotConfigTable slotConfigMaps;
    pMsgDrvIf->getTestHeadConfig(slotConfigMaps);
    for (CSCTHConfigMap::SlotConfigTable::iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
        if (m_uiSlot == itr->second.get_m_slot()) {
            m_uiBrdOffSet = itr->second.get_m_sequence();
            //matchFlag     = true;
            break;
        }
    }

    if (getenv(dpin96::DMD_MULTISITE_ENV_VAR.c_str()) != 0){
      m_bMultiSite = false;
    }

    // init rt_lib

    // need this number from Res Map
    // ask Suren's to support this function
    UINT32 userVPMStart = 4096;

    m_pVPM   =  new CSCDPIN96VPM(&m_instInfo, m_uiSlot, m_uiBrdOffSet, userVPMStart);

    m_pVPM->setBrdOffset( m_uiBrdOffSet );

    m_eeprom    = new CSCDPIN96EEPROM( m_uiSlot);
    // Create NVM object
    m_nvm       = new CSCSDPIN96Nvm(this);

    // Instantiate DPIN96PlanetaTE object.
    m_pPate = new CSCDPIN96PlanetATE(&m_instInfo, m_uiSlot, dpin96::PATE_BaseAddress, m_nvm);

    // Planet ATE, set VPM Board offset Index information to PLanet ATE object. 
    m_pPate->setVPMBrdOffset(m_pVPM->getIO_DiagMapOffset(), 
                             m_pVPM->getBoardEven(),
                             m_pVPM->getBoardOdd(),
                             m_pVPM->getBoardAll());     

    m_pVecBlkTrnsp = new CSCDPIN96VecBlkTrnsp_RevC(&m_instInfo, m_uiSlot);
	if (m_hwVersion >= 50)
		m_pVecBlkTrnsp->init64M();

    m_pDCMScramble = new CSCDPIN96DCMScramble(&m_instInfo, m_uiSlot); 
    m_pTG       = new CSCDPIN96TGImpl(instInfo, m_pVPM->getIO_DiagMapOffset(), m_uiSlot);
    m_features  = new CSCDPIN96Features(*this);
    // Setup m_swADCstate's initial value to "disconnected ADC"
    m_swADCstate = 0;
    // Setup m_swRESstate's initial value to "disconnect all"
    m_swRESstate = 0;
    // Setup m_swPMUstate's initial value to "disconnect all"
    m_swPMUstate = 0;

    // force reload functions' local cal_values copies (optimization)
    if( !m_bOneChannel ){
        reloadCalValuesLocalCopies();
    }

    // channel Irng default setting on HW is 128uA
    // KS: If above Irng default setting on HW is changed, must change this array.
    for(csc::UINT32 chanNum = 0; chanNum < dpin96::IC_VPM_IO_CHAN_NUM; chanNum++) {
        m_pinsRngSetting[chanNum] = pate::IRangeSelect_IR3;
    }



    // FW firmware 
    CSCFPGAVersion fpgaIC_OMNI_INIT_CSR ( "IC", 3, 4, 3 );

    if( m_testerMode == csc::keOnline ) {
      
      UINT32 uiMajor = 0;
      UINT32 uiMinor = 0;
      UINT32 uiBuild = 0;      
      getIC_FW_Rev( uiMajor, uiMinor,uiBuild);
      m_ICfpga.setMajorVer( uiMajor );
      m_ICfpga.setMinorVer( uiMinor );
      m_ICfpga.setBuildVer( uiBuild );

      if( m_ICfpga > fpgaIC_OMNI_INIT_CSR ) {
	m_bIC_OMNI_INIT_CSR = true;
      }

      if( m_ICfpga == fpgaIC_OMNI_INIT_CSR ) {
	m_bIC_OMNI_INIT_CSR = true;
      }
    }    

    for( UINT32 ii =0; ii < dpin96::IC_VPM_IO_CHAN_NUM; ii++ ) {
        m_dPPMUPathResistance[ii] = 0.0;
        m_bPPMUPathMask      [ii] = false;
    }

    clearPinFailCountFilter();
}


CSCDPIN96CardImp::~CSCDPIN96CardImp()
{
    // Reset trigger line because Diag/SMC may be affected by the trigger line state
    if (!CSCTHConfigMap::getInstance()->isStarBPM()) { // for bus BPM, reset trigger line to tri-state
        writePageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL,0x200); // trigger line tri-state
    }

    //  disarm the sequencer
    //  disarm();
    // m_pDevDrver should delete it by Device Layer    
    if( m_pRT ){
        delete m_pRT;
        m_pRT  = 0;
    }

    if( m_pKalosRT ){
        delete m_pKalosRT;
        m_pKalosRT  = 0;
    }

    if( m_eeprom ){
        delete m_eeprom;
        m_eeprom  = 0;
    }

    if( m_pVPM ) {
        delete m_pVPM;
        m_pVPM = 0;
    }
    
    if(m_pPate) {
        delete m_pPate;
        m_pPate = 0;
    }

    if(  m_pVecBlkTrnsp ) {
        delete m_pVecBlkTrnsp;
        m_pVecBlkTrnsp = 0;
    }

    if( m_pDCMScramble ) {
        delete m_pDCMScramble;
        m_pDCMScramble = 0;
    }

    if (m_features) {
        delete m_features;
        m_features=NULL;
    }

    if ( m_arrMasks ) {
      delete []m_arrMasks;
      m_arrMasks = 0;
    }

    if ( m_pTG ) {
      delete m_pTG;
      m_pTG  = 0;
    }
    delete m_nvm;
    m_nvm = NULL;

    for (UINT32 uiRamNum = 0; uiRamNum < dpin96::MAX_OMNI_URAM_NUM; ++uiRamNum) {
        delete[] m_lastOmniUramBuf[uiRamNum];
        m_lastOmniUramBuf[uiRamNum] = NULL;
    }

}

csc::VecMemAddr 
CSCDPIN96CardImp::getVMemDepth()
{
    csc::VecMemAddr size=0;
    for (int mc=0; mc<2; mc++) {
  
        UINT32 uiData  = getMCVersion( mc );
        UINT32 uiRev   = (uiData >> 16 ) & 0xFF;
        if (uiRev==VM_16M_VER) {
            size=VM_16M;
        } else if (uiRev == VM_32M_VER) {
            size=VM_32M;
        } 
        else {
            size=VM_64M;
        }
  
    }
    return size;
}
 
void
CSCDPIN96CardImp::visibleVenus3R8(bool yes)
{

    if ( CSCTesterMode::getInstance( )->getTesterMode ( ) == csc::keOnline )
    {
        //Make sure the IC is not busy before accessing the A_IC_INV, otherwise an intermittent lockup of the IC will happen.
        hardware_Busy(dpin96::HardwareBusy_PE);

        // Bit 2 of IC_INV is write enable bit
        // Bit 1 of IC_INV = 1   ==> Defeat 3R8 to 3R7
        //                   0   ==> Allow  3R8 to 3R7
        if (yes == true)
        {
            writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_INV, 0x06);
        }
        else
        {
            writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_INV, 0x04);
        }
    }
}

CSC::DMD::VenusDieId
CSCDPIN96CardImp::getVenusType ( unsigned int chnlNumber )
{
    assert ( chnlNumber >= 0 && chnlNumber <= 96 );

    UINT32 dieId = 0x663;     // assume venus2R3 for off line mode

    if ( CSCTesterMode::getInstance( )->getTesterMode ( ) == csc::keOnline ) {
	//Make sure the IC is not busy before accessing the A_PE_DIE_ID, otherwise an intermittent lockup of the IC will happen.
	hardware_Busy(dpin96::HardwareBusy_PE);

	// make sure that the channel is accessable by overriding the site ctrl
	UINT32 chnlSiteID;
	readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_SITE_ID, chnlSiteID);
	writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_SITE_ID, chnlSiteID | 0x100 );

	std::vector<int> chnlVector;
	chnlVector.push_back ( chnlNumber );

	m_pVPM->setIcVpinMap ( dpin96::IC_VPM_SYS_SCRATCH_MEM, chnlVector );

	// select the channel we are reading from. 
	writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_CH_REG, dpin96::IC_VPM_SYS_SCRATCH_MEM );

	hardware_Busy(dpin96::HardwareBusy_PE);
	readPageDPIN96Reg( dpin96::Page_IC_0, A_PE_DIE_ID, dieId);
	dieId &= 0xFFF;

	// restore the channel site id
	writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_SITE_ID, chnlSiteID );
    }

    teVenusType venusType = CSC::DMD::VenusDieId::venusIdToVenusType ( dieId );

    CSC::DMD::VenusDieId venusDieId (m_uiSlot, chnlNumber, dieId, venusType);
    return venusDieId;
}


void CSCDPIN96CardImp::init_vernier_cal_ram()
{ 
	DPIN96FixtureCalLoader fixtureCalLoader ( &m_instInfo );
        fixtureCalLoader.init_vernier_cal_ram( 0, dpin96::IC_VPM_IO_CHAN_NUM );
}

void CSCDPIN96CardImp::validateFPGAVersions(char* msg)
{
    char tmpMsg[256];
    const char* fmt = "\nObsolete DD1096-%s FPGA Version: %d.%d.%d in slot %d.\n    Minimum required version: %d.%d.%d.";

    const UINT32 BImin16M = (6 << 16) | (1 << 8) | 4;
    const UINT32 ICmin16M = (3 << 16) | (8 << 8) | 2;
    const UINT32 MCmin16M = (4 << 16) | (7 << 8) | 2;

    const UINT32 BImin32M = (5 << 16) | (2 << 8) | 3;
    const UINT32 ICmin32M = (4 << 16) | (4 << 8) | 1;
    const UINT32 MCmin32M = (5 << 16) | (4 << 8) | 1;
    
    const UINT32 BImin64M = (5 << 16) | (3 << 8) | 3;
    const UINT32 ICmin64M = (4 << 16) | (4 << 8) | 1;
    const UINT32 MCmin64M = (6 << 16) | (1 << 8) | 2;

    int slot = getSlot();

    UINT32 BIvers, ICvers, MCvers;

    readPageDPIN96Reg(dpin96::Page_IC_0, A_BI_FW_REV, BIvers);
    BIvers &= M_BI_FW_REV;
    readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_FW_REV, ICvers);
    ICvers &= M_IC_FW_REV;    
    readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_FW_REV, MCvers);
    MCvers &= M_VMC_FW_REV;

    if (MCvers >= (4 << 16) && MCvers < (5 << 16)) {
        if (BIvers < BImin16M) {
            sprintf(tmpMsg, fmt, "16 BI", (BIvers >> 16) & 0xff, (BIvers >> 8) & 0xff, BIvers & 0xff, slot,
                (BImin16M >> 16) & 0xff, (BImin16M >> 8) & 0xff, BImin16M & 0xff);
            strcat(msg, tmpMsg);
        }
        if (ICvers < ICmin16M) {
            sprintf(tmpMsg, fmt, "16 IC", (ICvers >> 16) & 0xff, (ICvers >> 8) & 0xff, ICvers & 0xff, slot,
                (ICmin16M >> 16) & 0xff, (ICmin16M >> 8) & 0xff, ICmin16M & 0xff);
            strcat(msg, tmpMsg);
        }
        if (MCvers < MCmin16M) {
            sprintf(tmpMsg, fmt, "16 MC", (MCvers >> 16) & 0xff, (MCvers >> 8) & 0xff, MCvers & 0xff, slot,
                (MCmin16M >> 16) & 0xff, (MCmin16M >> 8) & 0xff, MCmin16M & 0xff);
            strcat(msg, tmpMsg);
        }
    }
    if (MCvers >= (5 << 16) && MCvers < (6 << 16)) {
        if (BIvers < BImin32M) {
            sprintf(tmpMsg, fmt, "32 BI", (BIvers >> 16) & 0xff, (BIvers >> 8) & 0xff, BIvers & 0xff, slot,
                (BImin32M >> 16) & 0xff, (BImin32M >> 8) & 0xff, BImin32M & 0xff);
            strcat(msg, tmpMsg);
        }
        if (ICvers < ICmin32M) {
            sprintf(tmpMsg, fmt, "32 IC", (ICvers >> 16) & 0xff, (ICvers >> 8) & 0xff, ICvers & 0xff, slot,
                (ICmin32M >> 16) & 0xff, (ICmin32M >> 8) & 0xff, ICmin32M & 0xff);
            strcat(msg, tmpMsg);
        }
        if (MCvers < MCmin32M) {
            sprintf(tmpMsg, fmt, "32 MC", (MCvers >> 16) & 0xff, (MCvers >> 8) & 0xff, MCvers & 0xff, slot,
                (MCmin32M >> 16) & 0xff, (MCmin32M >> 8) & 0xff, MCmin32M & 0xff);
            strcat(msg, tmpMsg);
        }
    }
    if (MCvers >= (6 << 16) ) {
        if (BIvers < BImin64M) {
            sprintf(tmpMsg, fmt, "64 BI", (BIvers >> 16) & 0xff, (BIvers >> 8) & 0xff, BIvers & 0xff, slot,
                (BImin64M >> 16) & 0xff, (BImin64M >> 8) & 0xff, BImin64M & 0xff);
            strcat(msg, tmpMsg);
        }
        if (ICvers < ICmin64M) {
            sprintf(tmpMsg, fmt, "64 IC", (ICvers >> 16) & 0xff, (ICvers >> 8) & 0xff, ICvers & 0xff, slot,
                (ICmin64M >> 16) & 0xff, (ICmin64M >> 8) & 0xff, ICmin64M & 0xff);
            strcat(msg, tmpMsg);
        }
        if (MCvers < MCmin64M) {
            sprintf(tmpMsg, fmt, "64 MC", (MCvers >> 16) & 0xff, (MCvers >> 8) & 0xff, MCvers & 0xff, slot,
                (MCmin64M >> 16) & 0xff, (MCmin64M >> 8) & 0xff, MCmin64M & 0xff);
            strcat(msg, tmpMsg);
        }
    }
}

bool CSCDPIN96CardImp::checkFPGAVersionForExtendedDSP()
{
    bool ret_val = true;

    const UINT32 MCmin32M = (5 << 16) | (5 << 8) | 4;   
    const UINT32 MCmin64M = (6 << 16) | (1 << 8) | 5;

    UINT32 BIvers, ICvers, MCvers;

    readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_FW_REV, MCvers);
    MCvers &= M_VMC_FW_REV;

    if (MCvers >= (4 << 16) && MCvers < (5 << 16)) {
        ret_val = false;
    }

    if (MCvers >= (5 << 16) && MCvers < (6 << 16)) {
        if (MCvers < MCmin32M) {
            ret_val = false;
        }
    }

    if (MCvers >= (6 << 16) ) {
        if (MCvers < MCmin64M) {
            ret_val = false;
        }
    }

    return ret_val;
}

bool CSCDPIN96CardImp::init(UINT32 brdOffset)
{  
    if( resetIC() == false ){
        return false;
    }
   
    disableIC_URAM_Init();

    if( !m_bOneChannel ){
        hardwareVersionInfo();
    }

    CSCTHConfigMap *pConfigMap = CSCTHConfigMap::getInstance();
    if( pConfigMap->get_THConfigMode()== csc::keOnline ) {
        if( hardwarePeekPokeTest() == false ) {
            cerr << "Error:BI communication problem" << endl;
            return false;
        }
    }
    
    if( setDefaultMultiSite() == false ) {
      return false;
    }

    CSC::Services::eBpmType bpmType;
    UINT32 moduleCount;
    bool bTHMBPresent;
    CSCInstrumentManager::getIMInstance()->getConfig(bpmType, moduleCount, bTHMBPresent);
    //std::cout << ((bpmType == CSC::Services::ebpmVer2) ? "STAR" : "BUS") << " BPM IDENTIFIED! MODULE COUNT="  << moduleCount << std::endl;

    CSCTRACER_TMRSTART( "RT_KALOS_INIT" );
    m_pRT->kalos_init( getVenusType ( 0 ), bpmType);

    //This should detect whether this instrument has at least one vernier cal set that is invalid.
    //If that is the case, cal values would be retrieved from the 'Legacy' cal location in eeprom.
    //This should also catch the case of an instrument that has never gone through new, factory timing cal. 
    //OC 2/24/09 CSC00164756
    if ( m_nvm->isVernierDelaysDataValid() == false ) init_vernier_cal_ram() ;


    // Added run new Vernier cal with Temperature adjustment
    init_vernier_cal_ram_wBestFit(0, dpin96::IC_VPM_IO_CHAN_NUM );

    if ( m_bLoadAcCalAtInit == true ) loadAcCal();

    m_pVPM->init(m_uiBrdOffSet);
    CSCTRACER_TMREND( "RT_KALOS_INIT", ""); 

    m_uiBrdOffSet = brdOffset;
    setBrdOffSetReg( m_uiBrdOffSet );

    CSCTRACER_TMRSTART( "VPM_SYS_DEF" );
    m_pVPM->init(m_uiBrdOffSet);
    CSCTRACER_TMREND( "VPM_SYS_DEF", "");

    if( pe_init() == false ) {
      return false;
    }

    // set Default temperature
    if( setDefaultTempThreshold() == false ) {
      return false;
    }

    if ( initPipeCalRam() == false) {
        return false;
    }
    // this function has to be after rt_kalos_init & vpm_init
    disableComparator(dpin96::SIG_SysAll );
    csc_rt::UINT util_base = m_pVPM->getUtil_DiagMapOffset();

    csc_rt::UINT vplist[] = {4, util_base, util_base+1, util_base + 2, util_base + 3 };
    RtTgEnaDis  mode = RT_TG_DISABLE;
    m_pRT->tg_set_chan_ena_dis_edge(vplist, &mode);


    CSCTRACER_TMRSTART( "LOAD_CAL_DATA" );
    if( getenv("DMD_DPIN96_USEDEFCAL") == NULL){
        if( loadCalDataToHW()== false ){
            return false;
        }
    }
    CSCTRACER_TMREND( "LOAD_CAL_DATA", "" );

    if ( m_pVecBlkTrnsp->init()== false) {
        return false;
    }
    m_captureStoreAddr = m_pVecBlkTrnsp->getCaptureStorePtr(0);

    if ( m_pDCMScramble->init()== false) {
        return false;
    }


    CSCTRACER_TMRSTART("INTERNAL_LOOP_BACK" );
    if (m_bInternalLoopback){
	//
	//  set up Omni internal loopback for simulation and hardware
	//
        UINT32 pageSelect =  dpin96::Page_Omni_All ;  //4
        UINT32 addr       =  0x0 ; 
        UINT32 data       =  0x0 ;

        addr = A_TG_DBG_LO_CMPR;
        data = 0xf;
        if( writePageDPIN96Reg(pageSelect,addr,data) == false ){
             return false;
        }

        CSCUtilImpl::DMD_wait(0.000004);

        addr = A_TG_DBG_HI_CMPR;
        data = 0xf;
        if( writePageDPIN96Reg( pageSelect,addr,data) == false ){
            return false;
        }
    }
	
    CSCTRACER_TMREND("INTERNAL_LOOP_BACK", "" ); 
    //  disarm the sequencer
    //  disarm();
    //  initialize sequencer trigger
    //  trg addr
    CSCMessageDriverInterface* pMsgDrv = CSCMessageDriverInterface::getInstance();
		// Program the BI trigger micro-sequencer memory.
		// The first instruction is Omni PG start.
    pMsgDrv->writeData(m_uiSlot, A_BI_TRG_ADD, 0x40e00002);
//	writePageDPIN96Reg(OMNI, A_BI_TRG_ADD, 0x40e00002);
    //  trg data
    pMsgDrv->writeData(m_uiSlot, A_BI_TRG_DAT, 0x1);
//	writePageDPIN96Reg(OMNI, A_BI_TRG_DAT, 0x1);

    pMsgDrv->writeData(m_uiSlot, A_BI_TRG_ARM, 0x0);
//	writePageDPIN96Reg(OMNI, A_BI_TRG_ARM, 0x0);

    pMsgDrv->writeData(m_uiSlot, A_BI_TRG_BKPL, 0x20);
//    writePageDPIN96Reg(OMNI, A_BI_TRG_BKPL, 0x20);
    

    // init Planet ATE gate/switch status to EOT state
    if( eotPate() == false) {
        return false;
    }

    //  set SF collection stimuli to be SF signal from backplane
    pMsgDrv->writeData(m_uiSlot, A_IC_SF_BRD_LOOP_EN, 0x1);
    
    // setup SF for Star BPM 
    initSFforStarBPM();

    return true;
}

void CSCDPIN96CardImp::initTriggers()
{
#if 0
    /*
       For BI_TRG_ADD,
           Bit 31 of BI_TRG_ADD is enabled if there are more instrunctions following the current one.
           Bit 30 of BI_TRG_ADD is enabled.
           Bit 27 to 29 of BI_TRG_ADD is 0 since the chip type of OM_PG_STRT is OMNI.
           Bit 22 to 23 are both 1's since we want to trigger OM_PG_STRT on both OMNIs of the DPIN96 board.

       For both BI_TRG_ADD and BI_TRG_DAT,
           Address bit 7 to 9 select the trigger. 
           Address bit 2 to 6 select one out of the 32 possible instructions.
     */
    /* trigger 0 is for pg start */ 
    m_pRT->K2writeOffset(BI, R_BI_TRG_ADD, 0<<(7-DB_TO_PCI_ADDR), (A_OM_PG_STRT>>DB_TO_PCI_ADDR) | (1<<30) | (0<<27) | (3<<22));  
    m_pRT->K2writeOffset(BI, R_BI_TRG_DAT, 0<<(7-DB_TO_PCI_ADDR), 0x1);  

    /* trigger 1 is for period oscillator */ 
    m_pRT->K2writeOffset(BI, R_BI_TRG_ADD, 1<<(7-DB_TO_PCI_ADDR), (A_TG_STRT_PER>>DB_TO_PCI_ADDR) | (1<<30) | (0<<27) | (3<<22));
    m_pRT->K2writeOffset(BI, R_BI_TRG_DAT, 1<<(7-DB_TO_PCI_ADDR), 0x1);  

    /* trigger 2 is for OMNI and IC pg reset */ 
    /* instruction 0 */
    m_pRT->K2writeOffset(BI, R_BI_TRG_ADD, 2<<(7-DB_TO_PCI_ADDR), (A_OM_RST>>DB_TO_PCI_ADDR) | (3<<30) | (7<<27) | (3<<22));  
    m_pRT->K2writeOffset(BI, R_BI_TRG_DAT, 2<<(7-DB_TO_PCI_ADDR), 0x4);  
    /* instruction 1 */
    m_pRT->K2writeOffset(BI, R_BI_TRG_ADD, (2<<(7-DB_TO_PCI_ADDR)) | 1, (A_OM_RST>>DB_TO_PCI_ADDR) | (1<<30) | (7<<27) | (3<<22));  
    m_pRT->K2writeOffset(BI, R_BI_TRG_DAT, (2<<(7-DB_TO_PCI_ADDR)) | 1, 0x0);  

#else // CR 97517 - change the initTrigger to use only 1 trigger line at the startSequencer  

		// Program the BI trigger micro-sequencer memory.
		// Write to IC reset, Omni Reset, and VMC reset.
    m_pRT->K2writeOffset(BI, R_BI_TRG_ADD, 0<<(7-DB_TO_PCI_ADDR), 0xf8E00000);
    m_pRT->K2writeOffset(BI, R_BI_TRG_DAT, 0<<(7-DB_TO_PCI_ADDR), 0x4);

		// Reset the same chips again, but write a different reset bit.
    m_pRT->K2writeOffset(BI, R_BI_TRG_ADD, (0<<(7-DB_TO_PCI_ADDR)) | 1, 0xf8E00000);
    m_pRT->K2writeOffset(BI, R_BI_TRG_DAT, (0<<(7-DB_TO_PCI_ADDR)) | 1, 0x0);

		// Reset Omni period generator.
    m_pRT->K2writeOffset(BI, R_BI_TRG_ADD, (0<<(7-DB_TO_PCI_ADDR)) | 2, 0xC0E00023);
    m_pRT->K2writeOffset(BI, R_BI_TRG_DAT, (0<<(7-DB_TO_PCI_ADDR)) | 2, 0x1);

		// Start the Omni pattern generator (i.e. this is pattern start).
    m_pRT->K2writeOffset(BI, R_BI_TRG_ADD, (0<<(7-DB_TO_PCI_ADDR)) | 3, 0x40E00002);
    m_pRT->K2writeOffset(BI, R_BI_TRG_DAT, (0<<(7-DB_TO_PCI_ADDR)) | 3, 0x1);

    // change the default rate - this will result in 160 nsec between each
		// instruction coming from the BI.
    m_pRT->K2write(BI, R_BI_TRG_RATE, 0x10);

#endif

    /* trigger 3 is for pg pause */
    /*m_pRT->K2writeOffset(BI, R_BI_TRG_ADD, 3<<(7-DB_TO_PCI_ADDR), (A_PG_FLG0>>DB_TO_PCI_ADDR) | (1<<30) | (0<<27) | (3<<22));  
    m_pRT->K2writeOffset(BI, R_BI_TRG_DAT, 3<<(7-DB_TO_PCI_ADDR), 0x0); */ //command out since reimplement - CR 84542

	/*trigger 3 for pause/resume By Duane this is only need to be done once, it will set up all boards, so not need to be here? this is call in each boards.*/
	//m_pRT->K2write(BI, R_BI_TRG_BKPL, 0x1B0000);
    if (CSCTHConfigMap::getInstance()->isStarBPM()) {
        writePageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL,0x100300); // disable trigger line tri-state
    } else {
        writePageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL,0x100200); // trigger line tri-state
    }
}


bool CSCDPIN96CardImp::sot()
{

    if( d96BrdSpecSetup() == false ) {
        return false;
    }

    if ( initPateZeroVolt() == false) {
        return false;
    }

    if ( setAllPinTriState() == false ) {
        return false;
    }

    if ( initADC() == false ) {
        return false;
    }

    if( m_bOneChannel ){

        disableComparator( dpin96::SIG_SysAll );

    } else {
    
        UINT32 brdAll = m_pVPM->getBoardAllWithUtil();
        disableComparator( brdAll );
    }

    // Init Planet ATE gate/switch status
    if( initPateStatus(true) == false) {
        return false;
    }

    tmsInit();
    // clear comparator trigger
    m_pRT->K2write(BI, R_BI_COMP_TRIG_ENA, 0x0);
    m_trigLines = 0;

	//For safety reset the DCM transfer mode to 32 bits. CR CSC00101427 - 05/25/2007
	//A_IC_DCM_TRANSFER_CSR0  - use this macro instead of 0xa001a0. CR CSC00101428 - 06/13/2007
    writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_DCM_TRANSFER_CSR0 , 0x0);

    dcmInit();

    return true;
}


bool CSCDPIN96CardImp::eot()
{
    if( d96BrdSpecSetup() == false ) {
        return false;
    }

    if ( initPateZeroVolt() == false) {
        return false;
    }

    if ( setAllPinTriState() == false ) {
        return false;
    }

    if ( initADC() == false ) {
        return false;
    }
    
    if( m_bOneChannel ){

        disableComparator ( dpin96::SIG_SysAll);

    } else {
    
        UINT32 brdAll = m_pVPM->getBoardAllWithUtil();
        disableComparator( brdAll );
    }

    // init Planet ATE gate/switch status to EOT state
    if( eotPate() == false) {
        return false;
    }
    // check VMC lockup
   CheckVMCLockup();

    selectCaptureAttribute(DCM_ATTR_CYC);
    return true;
}

void CSCDPIN96CardImp::eos(){

//  disableComparator(dpin96::IC_VPM_SYS_JOB_ALL);
//  setForceHold(dpin96::IC_VPM_SYS_JOB_ALL);
// We have to exclude the share channels in the EOS
  disableComparator(dpin96::IC_VPM_SYS_JOB_ALL_WITHOUT_SHARED);
  setForceHold(dpin96::IC_VPM_SYS_JOB_ALL_WITHOUT_SHARED);
}


bool CSCDPIN96CardImp::getQualifySite( int &siteCount, csc::UINT32 *qualifiedSiteBits)
{
    UINT32 *ptr = qualifiedSiteBits; 
    siteCount = S_IC_SITE_QUAL * 32;
    for (int i = 0; i<S_IC_SITE_QUAL; i++) {
        readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_SITE_QUAL + (i*4), *ptr);
        //cout << "qualifiedSitesBits( " << i << ") = " << *ptr << endl;
        ptr++;
    }
    return true;
}

  
bool CSCDPIN96CardImp::setQualifySite(  int siteCount,  csc::UINT32 *qualifiedSiteBits)
{
    int bitsPerReg = 32;
    UINT32 *ptr = qualifiedSiteBits; 
    int numRegs = (siteCount % bitsPerReg) ? (siteCount / bitsPerReg) + 1 : (siteCount / bitsPerReg);
    for (int i = 0; i<numRegs; i++) {
        //cout << "set qualifiedSitesBits( " << i << ") = " << *ptr << endl;
        writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_SITE_QUAL + (i*4), *ptr);
        ptr++;  
    }
    return true;
}

bool CSCDPIN96CardImp::updateQualifySite(  int siteCount, int wordOffset, int wordCount,  csc::UINT32 *qualifiedSiteBits)
{
    static bool sites_done_once = false;
    if (sites_done_once == false) {				// make sure the BI gets fully initialized once
	sites_done_once = true;
	return setQualifySite(siteCount, qualifiedSiteBits);
    }
    int end = wordOffset + wordCount;
    for (int ii = wordOffset; ii < end; ii++)
        writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_SITE_QUAL + (ii*4), qualifiedSiteBits[ii]);
    return true;
}

void CSCDPIN96CardImp::clearQualifySite()
{
    for (int i = 0; i<S_IC_SITE_QUAL; i++) {
        writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_SITE_QUAL + (i*4), 0);
    }
}

bool CSCDPIN96CardImp::loadSignalMap( char *& arrSigMap, 
                                     UINT32 width, 
                                     UINT32 depth)
{
    if( m_pVPM->user_Assign(arrSigMap,width ,depth ) == false ){
        return false;
    }
    return true;
}


bool CSCDPIN96CardImp::updateHWPinGrp(char *& arrSigMap,
                                      UINT32 uiWidth,
                                      UINT32 uiDepth,
                                      UINT32 grpID         )
{
    if( m_pVPM->updateHWPinGrp( arrSigMap, 
                                uiWidth,
                                uiDepth,
                                grpID      ) == false ){
        return false;
    }
    return true;
}

void CSCDPIN96CardImp::loadIdleBuf(csc::UINT32* idleBuf)
{
    if (sizeof(idleBuf)<=sizeof(m_idleBuf))
        memcpy(m_idleBuf,idleBuf,sizeof(m_idleBuf));
}

bool CSCDPIN96CardImp::loadSiteMap(char *&arrSiteMap, UINT32 uiSiteMapWidth,
				   UINT32 uiSiteMapDepth)
{
  // only for multiSite is enable 
  // board Init has default setup
  if( m_bMultiSite ) {
    if( m_pVPM->siteMap_Assign(arrSiteMap, uiSiteMapWidth ,uiSiteMapDepth ) == false ){
      return false;
    }
  }
  return true;
}

bool CSCDPIN96CardImp::loadJobWideSignalMap(char *&arrJobSigMap, UINT32 uiWidth, 
					    UINT32 uiDepth)
{
  if( m_pVPM->jobSigMap_Assign(arrJobSigMap, uiWidth, uiDepth )== false ) {
    return false;
  }
  return true;
}

bool CSCDPIN96CardImp::loadChannelMap(char *&arrChanMap, UINT32 uiWidth, 
					    UINT32 uiDepth)
{
  return ( m_pVecBlkTrnsp->loadChannelMap(arrChanMap, uiWidth, uiDepth ) );
}

bool CSCDPIN96CardImp::loadScanMode(UINT32 uiScanMode)
{
  //  load VMC_SCAN_CSR register
  uiScanMode = uiScanMode | 0x80; // enable write
  if( m_pVecBlkTrnsp->isVMC() ) {
    m_pVecBlkTrnsp->setScanMode( uiScanMode );
  }
  return true;
}

csc::UINT32 CSCDPIN96CardImp::getMaxScanChains()
{
    return m_is32M ? 1024 : 256;
}

csc::UINT32 CSCDPIN96CardImp::getMaxScanBusCount()
{
  if(m_testerMode == csc::keOffline){
    // Identify whether we are on Phoenix tester or Diamond tester (under simulator)
    LTXC::Core::TesterBusIf testerBusIf;
    std::string const &testerType(testerBusIf.getSystemConfiguratorName());
    bool const isPhxTester (!testerType.compare("PHX"));
    if(isPhxTester){
      // Phoenix tester only supports DPIN96_32Meg, which supports 16 scan chains.
      return 16;
    }
  }

   csc::UINT32  readback;
   csc::UINT32  origValue;
   csc::UINT32  returnValue;

   readPageDPIN96Reg( dpin96::Page_MemCtrl_0, A_VMC_SCAN_CSR, origValue);
   writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_SCAN_CSR, 0x084);
   readPageDPIN96Reg( dpin96::Page_MemCtrl_0, A_VMC_SCAN_CSR, readback);
   if (readback & 0x04) {
       returnValue = 16;
   }
   else {
       returnValue = 8;
   }           
   writePageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_SCAN_CSR, 0x080 | origValue);
   return returnValue;

}


void CSCDPIN96CardImp::CheckVMCLockup()
{
 
  if( m_pVecBlkTrnsp->isVMC() ) {
      for (UINT32 mc=0; mc<2; mc++) {
          m_pVecBlkTrnsp->VMCLockupChecking(mc );
      }
  }
  return;
}

bool CSCDPIN96CardImp::loadScanChainMap(UINT32* scanBuf, UINT32 scanBufSize , bool unload)
{
  UINT32 uiScanBusCount= getMaxScanBusCount();
  UINT32* pScanIdBuf_VMC0 = scanBuf;
  UINT32* pScanIdBuf_VMC1 = scanBuf + 48;
  UINT32* pScanBus_VMC0 = scanBuf + 96;
  UINT32* pScanBus_VMC1 = pScanBus_VMC0 + uiScanBusCount;
  
  //  load pScanIdBuf_VMC0 into VMC_SCAN_ID VMC0
  //  load pScanIdBuf_VMC1 into VMC_SCAN_ID VMC1
  //  load pScanBus_VMC0 into VMC_SCAN_CFG_BUS VMC0
  //  load pScanBus_VMC1 into VMC_SCAN_CFG_BUS VMC1  
  if( m_pVecBlkTrnsp->isVMC() ) {
    m_pVecBlkTrnsp->load_scan_id( pScanIdBuf_VMC0,
				  pScanIdBuf_VMC1,
				  48,
				  unload);
    if(unload) {
	m_pVecBlkTrnsp->reset_scan_cfg_bus_VMC_VLD_CSR();
    }
    else {
	m_pVecBlkTrnsp->load_scan_cfg_bus( pScanBus_VMC0, 
					   pScanBus_VMC1,
					   uiScanBusCount);
    }
  }
  
  return true;  
}

bool CSCDPIN96CardImp::unload()
{
    UINT32 allPinGrp   = dpin96::SIG_SysAll;
    m_pPate->setDriverToSafeMode(allPinGrp, 0.0, 4.0);
    if (m_pVPM) {
  return ( m_pVPM->disableMultiSite() );
    }
    return true;

}

/////////////////////////////
// Timing, Period and Formats
/////////////////////////////

//MULTISITE_IMPL_OCT26_2005 
// 32_to_64_porting
void 
CSCDPIN96CardImp::getOmniVPList(csc::UINT32 grpID,
                                csc_rt::UINT* vplist){
  
  //check the environmental variable for multisite
  //This flag is set when multisite is requested 
  //it is cleared when multisite is not requested
  if( m_bMultiSite) {
    //the variable is set, 
    //execute in multisite mode
    //first set the grpID to the IC_CHAN_REG
    //writePageDPIN96Reg(dpin96::Page_IC_0,
    //               A_IC_CH_REG,
    //               getSignalGroup(sigID));
    m_pVPM->writeVPMChanReg(grpID);
    
    //then set the OMNI VPM to the designated entry
    vplist[0] = 1;
    vplist[1] = dpin96::OMNI_VPM_MULTISITE_OFFSET;  
    
  }else{
    //The variable is not set,
    //execute in single site mode
    vplist[0] = 1;
    vplist[1] = grpID;  
  }
  
}

void CSCDPIN96CardImp::setTiming(csc::UINT32 grpID, 
                                 int offset, 
                                 int edgeNum, 
                                 const csc::UINT32 edgePlacement)
{
  //MULTISITE_IMPL_OCT26_2005
  //csc_rt::UINT vplist[] = {1, getSignalGroup(sigID)};
  csc_rt::UINT vplist[2];
  getOmniVPList(grpID, vplist);
  csc_rt::UINT temp = static_cast<csc_rt::UINT>(edgePlacement);
 
  switch (edgeNum){
  case 0:
    if(m_pRT->tg_set_t1(vplist, offset, &temp) == ERROR){
      //throw an RT unsuccessful error
      CSCErrorRTLibFunctionFailed e("");
      e.setFormattedMessage(e.getFormat(), 
                            "tg_set_t1()", 
                            "CSCDPIN96CardImp::setTiming()");
      THROW_FORMAT(e);
    }
    break;
  case 1:
    if(m_pRT->tg_set_t2(vplist, offset, &temp) == ERROR){
      //throw an RT unsuccessful error
      CSCErrorRTLibFunctionFailed e("");
      e.setFormattedMessage(e.getFormat(), 
                            "tg_set_t2()", 
                            "CSCDPIN96CardImp::setTiming()");
      THROW_FORMAT(e);
    }
    break;
  case 2:
    if(m_pRT->tg_set_t3(vplist, offset, &temp) == ERROR){
      //throw an RT unsuccessful error
      CSCErrorRTLibFunctionFailed e("");
      e.setFormattedMessage(e.getFormat(), 
                            "tg_set_t3()", 
                            "CSCDPIN96CardImp::setTiming()");
      THROW_FORMAT(e);
    }
    break;
  case 3:
    if(m_pRT->tg_set_t4(vplist, offset, &temp) == ERROR){
      //throw an RT unsuccessful error
      CSCErrorRTLibFunctionFailed e("");
      e.setFormattedMessage(e.getFormat(), 
                            "tg_set_t4()", 
                            "CSCDPIN96CardImp::setTiming()");
      THROW_FORMAT(e);
    }
    break;
  default:
    //hcai 02/27/04
    //All exceptions' formats are stated in the userMessage.txt
    //Some exception does not have good examples 
    CSCErrorOutOfRangeException e("");
    e.setFormattedMessage(e.getFormat(), "timing edge", 0, 3);
    THROW_FORMAT(e);
    break;
  }
}
void CSCDPIN96CardImp::setTiming_waveform(csc::UINT32 grpID, 
                                 int offset, 
                                 int edgeNum, 
                                 const csc::UINT32 edgePlacement)
{
  csc::UINT32 period;
  csc::UINT32 tsetValue;
  getPeriod(offset,period);
  if(edgePlacement >= period){
      //cout<<"grpID="<<grpID<<",tset="<<offset <<",edgePlacement= "<<edgePlacement<<",period="<< period<<endl;
      tsetValue=period; 
  }
  else tsetValue=edgePlacement;
  setTiming(grpID, offset, edgeNum, tsetValue);
}


void CSCDPIN96CardImp::getTiming(csc::UINT32 grpID, 
                                 int offset, 
                                 int edgeNum, 
                                 csc::UINT32 &edgePlacement)
{
  //MULTISITE_IMPL_OCT26_2005
  //csc_rt::UINT vplist[] = {1, getSignalGroup(sigID)};
  csc_rt::UINT vplist[2];
  //before we do anything check if the input grp id is 
  //an offset id to the broad
  if(grpID < dpin96::IC_VPM_IO_CHAN_NUM){
    grpID += m_pVPM->getIO_DiagMapOffset();
  }
  getOmniVPList(grpID, vplist);

  csc_rt::UINT ep;
  
  switch(edgeNum){
  case 0:
    if (m_pRT->tg_get_t1(vplist, offset, &ep) == ERROR){
            //throw an RT unsuccessful error
      CSCErrorRTLibFunctionFailed e("");
      e.setFormattedMessage(e.getFormat(), 
                            "tg_get_t1()", 
                            "CSCDPIN96CardImp::getTiming()");
      THROW_FORMAT(e);
    }else{
      edgePlacement = static_cast<csc::UINT32>(ep);
    }
    break;
  case 1:
    if (m_pRT->tg_get_t2(vplist, offset, &ep) == ERROR){
      //throw an RT unsuccessful error
      CSCErrorRTLibFunctionFailed e("");
      e.setFormattedMessage(e.getFormat(), 
                            "tg_get_t2()", 
                            "CSCDPIN96CardImp::getTiming()");
      THROW_FORMAT(e);
    }else{
      edgePlacement = static_cast<csc::UINT32>(ep);
    }
    break;
  case 2:
    if (m_pRT->tg_get_t3(vplist, offset, &ep) == ERROR){
      //throw an RT unsuccessful error
      CSCErrorRTLibFunctionFailed e("");
      e.setFormattedMessage(e.getFormat(), 
                            "tg_get_t3()", 
                            "CSCDPIN96CardImp::getTiming()");
      THROW_FORMAT(e);
    }else{
      edgePlacement = static_cast<csc::UINT32>(ep);
    }
    break;
  case 3:
    if (m_pRT->tg_get_t4(vplist, offset, &ep) == ERROR){
      //throw an RT unsuccessful error
      CSCErrorRTLibFunctionFailed e("");
      e.setFormattedMessage(e.getFormat(), 
                            "tg_get_t3()", 
                            "CSCDPIN96CardImp::getTiming()");
      THROW_FORMAT(e);
    }else{
      edgePlacement = static_cast<csc::UINT32>(ep);
    }
    break;
  default:
    CSCErrorOutOfRangeException e("");
    e.setFormattedMessage(e.getFormat(), "timing edge", 0, 3);
    THROW_FORMAT(e); 
  }
}

void CSCDPIN96CardImp::setFormat(csc::UINT32 grpID, 
                                 int offset, 
                                 csc::UINT32 format)
{
  //MULTISITE_IMPL_OCT26_2005
  //csc_rt::UINT vplist[] = {1, getSignalGroup(sigID)};
  csc_rt::UINT vplist[2];
  getOmniVPList(grpID, vplist);

  //Need to complete this implementation for the Pattern
  //editor APIs 
  csc_rt::UINT formatList[] = {format};
  m_pRT->tg_set_rng(vplist, offset, 1, formatList);
}

void CSCDPIN96CardImp::setFormatLogic(csc::UINT32 grpID, 
                                 int offset, 
                                 fmtLgcMem& ram0,
				 fmtLgcMem& ram1)
{
	csc_rt::UINT vplist[2];
	getOmniVPList(grpID, vplist);
	m_pRT->tg_setFormatLogic(vplist, offset, ram0, ram1);
}
void CSCDPIN96CardImp::getFormat(csc::UINT32 grpID, 
                                 int offset, 
                                 csc::UINT32& format
				 )
{
  //MULTISITE_IMPL_OCT26_2005
  //csc_rt::UINT vplist[] = {1, getSignalGroup(sigID)};
  csc_rt::UINT vplist[2];
  //before we do anything check if the input grp id is 
  //an offset id to the broad
  if(grpID < dpin96::IC_VPM_IO_CHAN_NUM){
    grpID += m_pVPM->getIO_DiagMapOffset();
  }
  getOmniVPList(grpID, vplist);

  //Need to complete this implementation for the Pattern
  //editor APIs 
  csc_rt::UINT formatList[] = {0};
  if(m_testerMode == csc::keOffline){
    //CSCFormatLogicRAM* pRAM = CSCFormatLogicRAM::getInstance();
    //if(pRAM->empty()){
    //The default format for a cycle is 
    //RT_FMT_LVM_HIZ | RT_FMT_DLV_N | RT_FMT_DIS_EDGE | RT_FMT_ELVN_MLO
    format = RT_FMT_LVM_HIZ;
    format |= RT_FMT_DLV_N << 8;
    format |= RT_FMT_DIS_EDGE << 16;
    format |= RT_FMT_ELVN_MLO << 24;
    //}else{
    
    //}
  }else{
    m_pRT->tg_get_rng(vplist, offset, 1, formatList);
    format = formatList[0];
  }
}

void
CSCDPIN96CardImp::loadEdgePlacement(csc::UINT32 grpID, 
                                    csc::UINT32 edge, 
                                    vector<csc::UINT32>& EPList){
  //vector<UINT32>::iterator pos;
  vector<csc::UINT32> EPList_converted = EPList;
  int i;

  if(!EPList.empty()){
    int EPSize = EPList.size();
    
    //first convert all the edge placement to omni value
    for(i = 0; i < EPSize; i++){
      m_pRT->conv_int_to_kalos(RT_CONV_TG_TSET, EPList[i], &EPList_converted[i]);
    }
    
    //send it down to the hardware
    //get the signalgroup or the virtual pin in kalos terms
    //MULTISITE_IMPL_OCT26_2005
    csc_rt::UINT vplist[2];
    getOmniVPList(grpID, vplist);
    csc::UINT32 signalGroup = vplist[1];
    
    assert(edge <= (UINT32)T4);
    //the false condition at the end indicate a write action
    m_pRT->tg_set_get_tset(signalGroup, 
                           static_cast<RtTgEdge>(edge), 
                           0, 
                           (EPSize-1), 
                           &EPList_converted[0], 
                           false);
  }
  
}

void CSCDPIN96CardImp::loadFormat(csc::UINT32 grpID, 
                                  vector<UINT32>& FormatList)
{
  //MULTISITE_IMPL_OCT26_2005
  csc_rt::UINT vplist[2];
  getOmniVPList(grpID, vplist);
  csc::UINT32 signalGroup = vplist[1];
  
  if (!FormatList.empty()){
    if(m_pRT->tg_set_rng_dmd(signalGroup, 0, 
                             FormatList.size(), &FormatList[0]) == ERROR){
      //throw an RT unsuccessful error
      CSCErrorRTLibFunctionFailed e("");
      e.setFormattedMessage(e.getFormat(), 
                            "tg_set_rng()", 
                            "CSCDPIN96CardImp::loadFormat()");
      THROW_FORMAT(e);
    }
  }
}


void CSCDPIN96CardImp::loadPeriod(vector<UINT32>& PeriodList)
{
  if (!PeriodList.empty()){
    //OMNI means ALL_OMNI
    if(m_pRT->tg_set_kalos_periods(OMNI, 0, 
                                             (PeriodList.size() - 1), 
                                             &PeriodList[0]) == ERROR){
      //throw an RT unsuccessful error
      CSCErrorRTLibFunctionFailed e("");
      e.setFormattedMessage(e.getFormat(), 
                            "tg_set_kalos_periods()", 
                            "CSCDPIN96CardImp::loadPeriod()");
      THROW_FORMAT(e);
    } 
  }
}


void CSCDPIN96CardImp::setPeriod(const int tsetNum, const csc::UINT32 period)
{

  //period given must be in ps counts
  if(m_pRT->tg_set_period(OMNI, tsetNum, period) == ERROR){
    //throw an RT unsuccessful error
    CSCErrorRTLibFunctionFailed e("");
    e.setFormattedMessage(e.getFormat(), 
                          "tg_set_period()", 
                          "CSCDPIN96CardImp::setPeriod()");
    THROW_FORMAT(e);
  } 
}


void CSCDPIN96CardImp::getPeriod(const int tsetNum, csc::UINT32 &period)
{
  csc_rt::UINT temp = 0;

  if(m_pRT->tg_get_period(OMNI, tsetNum, &temp)== ERROR){
    //throw an RT unsuccessful error
    CSCErrorRTLibFunctionFailed e("");
    e.setFormattedMessage(e.getFormat(), 
                          "tg_get_period()", 
                          "CSCDPIN96CardImp::getPeriod()");
    THROW_FORMAT(e);
  }
  period = temp;

}


void CSCDPIN96CardImp::setPeriodHiRes(const int tsetNum, const csc::PeriodValue period)
{

  //period given must be in ps counts
  if(m_pRT->tg_set_period(OMNI, tsetNum, period) == ERROR){
    //throw an RT unsuccessful error
    CSCErrorRTLibFunctionFailed e("");
    e.setFormattedMessage(e.getFormat(), 
                          "tg_set_period()", 
                          "CSCDPIN96CardImp::setPeriod()");
    THROW_FORMAT(e);
  } 
}


void CSCDPIN96CardImp::getPeriodHiRes(const int tsetNum, csc::PeriodValue &period)
{
  csc::PeriodValue temp = 0.0;

  if(m_pRT->tg_get_period(OMNI, tsetNum, &temp)== ERROR){
    //throw an RT unsuccessful error
    CSCErrorRTLibFunctionFailed e("");
    e.setFormattedMessage(e.getFormat(), 
                          "tg_get_period()", 
                          "CSCDPIN96CardImp::getPeriod()");
    THROW_FORMAT(e);
  }
  period = temp;

}

RtActivePeriod * RtActivePeriod::_instance = NULL;
void CSCDPIN96CardImp::setActivePeriodRatio(const long double ratio) {
    // change active period ratio
    RtActivePeriod::Instance()->setActivePeriodRatio(ratio);
}

void CSCDPIN96CardImp::getActivePeriodRatio(long double &ratio) const {
    // get active period ratio
    ratio = RtActivePeriod::Instance()->getActivePeriodRatio();
}

void CSCDPIN96CardImp::getActiveTimingPeriodLSB(double &lsb) const {
    // get active period lsb
    lsb = RtActivePeriod::Instance()->getActivePeriodLSB();
}

void CSCDPIN96CardImp::getActivePeriodExpLSB(double &exp_lsb) const {
    // get active period expanded lsb
    exp_lsb = RtActivePeriod::Instance()->getActivePeriodExpLSB();
}

void CSCDPIN96CardImp::setPinFailMode(csc::UINT32 grpID, csc::UINT32 mode) {
  
  csc_rt::UINT vplist[2];
  getOmniVPList(grpID, vplist);
  // write
  m_pRT->tg_set_fail_mode(vplist, mode);
}

/////////////////////////////
// Timing, Period and Formats
/////////////////////////////

bool CSCDPIN96CardImp::d96BrdSpecSetup()
{
    bool fstatus = false;

    // set voltage range to 1
    //addr        = dpin96::IC_CH_REG;
    //allpinGrp   = 0x00;
    UINT32 allPinGrp = dpin96::SIG_SysAll;
    UINT32 addr      = 0x0;
    
    //fstatus = fstatus | (!writePageDPIN96Reg(dpin96::Page_IC_0, dpin96::IC_CH_REG , allPinGrp ));
    if( writeVPMChanReg( allPinGrp) == false ){
        return false;
    }

#if 0 

    csc::UINT32 data = 0x0;
    readVPMChanReg( data );
    cout << "Chan Reg = " << data << endl;

#endif
    
    hardware_Busy(dpin96::HardwareBusy_PE);
    // set Drive, Comp, FV, and PPMU range to VR1  
    if(CSCTesterMode::getInstance( )->getTesterMode ( )==csc::keOffline)
    {
        // CSC00083079
        m_pPate->setPePpmuVrCache(0x0B6D);
    }
    else
    {
    addr    =  A_PE_PPMU_VR;
    fstatus = fstatus || (!writePageDPIN96Reg(dpin96::Page_IC_0, addr ,0x0B6D));

    // TODO:  need to load gain and offset DAC's per-channel when switching
    // ranges.        BJW, 2007-01-12.

    hardware_Busy(dpin96::HardwareBusy_PE);
    }
    // Set Current range to 128uA
    // 9/22/04 KS: if this default current range setting is changed, must change init setting
    // on m_pinsRngSetting[] array, IForce gain/offset value on loadCalDataToHW().
    addr    =  A_PE_PPMU_IR;
    fstatus = fstatus || (!writePageDPIN96Reg(dpin96::Page_IC_0, addr ,0x0108)); // IR3

    // 7/12/05 CKO
    // Venus Chip Version 2 Spec per Ted Request
    // All Pins
    hardware_Busy(dpin96::HardwareBusy_PE);
    addr    =  A_PE_DRV_DIN_T;
    fstatus = fstatus || (!writePageDPIN96Reg(dpin96::Page_IC_0, addr ,0x3f6));


    // 7/12/05 CKO
    // Venus Chip Version 2 Spec 
    // All Pins
    hardware_Busy(dpin96::HardwareBusy_PE);
    addr    =  A_PE_COMP_CFG;
    fstatus = fstatus || (!writePageDPIN96Reg(dpin96::Page_IC_0, addr ,0x1800));

    return (!fstatus);
}

bool CSCDPIN96CardImp::initPateOffsetValue()
{
    
    bool  fstatus = false;
    const csc::UINT32 offsetData = 0x007FFF; // offset 0
    //UINT32 addr       = 0x00;
    UINT32 allPinGrp  = dpin96::SIG_SysAll;

    
    //addr        = A_IC_CH_REG;
    //fstatus = fstatus | (!writePageDPIN96Reg( dpin96::Page_IC_0, dpin96::IC_CH_REG , allPinGrp ));
    if( writeVPMChanReg( allPinGrp) == false ){
        return false;
    }


#if 0
    UINT32 data = 0x0;
    csc::UINT32 offsetAddr = 0x0;
    readPageDPIN96Reg(dpin96::Page_IC_0, dpin96::IC_CH_REG, offsetAddr  );
    cout << "IC_CH_REG=\t" << showbase << hex << offsetAddr << endl;

    readVPMChanReg( data );
    cout << "Chan Reg = " << data << endl;

    offsetAddr = offsetAddr * 4;
    addr = dpin96::IC_VP_MAP_RAM | offsetAddr;
    readPageDPIN96Reg( dpin96::Page_IC_0, addr, data );
    cout << "VPM_RAM0 addr= " << addr << "\tdata= " << data << endl;

    addr = dpin96::IC_VP_MAP_RAM1 | offsetAddr;
    readPageDPIN96Reg( dpin96::Page_IC_0, addr, data );
    cout << "VPM_RAM1 addr= " << addr << "\tdata= " << data << endl;

    addr = dpin96::IC_VP_MAP_RAM2 | offsetAddr;
    readPageDPIN96Reg( dpin96::Page_IC_0, addr, data );
    cout << "VPM_RAM2 addr= " << addr << "\tdata= " << data << endl;

    addr = dpin96::IC_VP_MAP_RAM3 | offsetAddr;
    readPageDPIN96Reg( dpin96::Page_IC_0, addr, data );
    cout << "VPM_RAM3 addr= " << addr << "\tdata= " << data << endl;
#endif


    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_OFS_DVH , offsetData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_OFS_DVL , offsetData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_OFS_VTT , offsetData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_OFS_CVA , offsetData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_OFS_CVB , offsetData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_OFS_CVA_PPMU , offsetData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_OFS_CVB_PPMU , offsetData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_OFS_V_FV , offsetData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_OFS_V_FI , offsetData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_OFS_V_CL_HI , offsetData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_OFS_V_CL_LO, offsetData));

    if( fstatus ){
        return false;
    }
    return true;
}


bool CSCDPIN96CardImp::initPateGainValue()
{
    bool fstatus = false;
    
    UINT32 gainData = 0x07FFF; // gain = 1
    //UINT32 addr  = A_IC_CH_REG;
    UINT32 allPinGrp   = dpin96::SIG_SysAll;

    if( writeVPMChanReg( allPinGrp) == false ){
        return false;
    }

#if 0
    csc::UINT32 data = 0x0;
    readVPMChanReg( data );
    cout << "Chan Reg = " << data << endl;


#endif
    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_GN_DVH , gainData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_GN_DVL , gainData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_GN_VTT , gainData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_GN_CVA , gainData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_GN_CVB , gainData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_GN_CVA_PPMU , gainData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_GN_CVB_PPMU , gainData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_GN_V_FV , gainData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_GN_V_FI , gainData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_GN_V_CL_HI , gainData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_GN_V_CL_LO, gainData));

    if( fstatus ){
        return false;
    }
    return true;
}


bool CSCDPIN96CardImp::initPateZeroVolt()
{
    bool fstatus = false;

    UINT32 voltData     = 0x2000;  // zero volt for range VR1 
    //UINT32 addr         = A_IC_CH_REG;
    UINT32 allPinGrp    = dpin96::SIG_SysAll;

    //fstatus = fstatus | (!writePageDPIN96Reg( dpin96::Page_IC_0, dpin96::IC_CH_REG , allPinGrp ));
    if( writeVPMChanReg( allPinGrp) == false ){
        return false;
    }


#if 0
    csc::UINT32 data = 0x0;
    readVPMChanReg( data );
    cout << "Chan Reg = " << data << endl;
#endif

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_LVL_DVH , voltData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_LVL_DVL , voltData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_LVL_VTT , voltData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    // CR 27146 VOH -0.5 volt
    // KS: changed to 0.5 volt
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_LVL_CVA , 0x3000));

    hardware_Busy(dpin96::HardwareBusy_PE);
    // CR 27146 VOL +0.5 volt
    // KS: changed to -0.5 volt
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_LVL_CVB , 0x1000));

    hardware_Busy(dpin96::HardwareBusy_PE);
    // CR46019 set init IlimitHi to 50uA, ILimitLo to -50uA.
    //fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_LVL_CVA_PPMU , voltData));
    m_pPate->setIHighLimit(allPinGrp, 128.0e-6, 50.0e-6, m_nvm);

    hardware_Busy(dpin96::HardwareBusy_PE);
    // CR46019 set init IlimitHi to 50uA, ILimitLo to -50uA.
    //fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_LVL_CVB_PPMU , voltData));
    m_pPate->setILowLimit(allPinGrp, 128.0e-6, (-50.0e-6), m_nvm);

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_LVL_V_FV , voltData));

    // 6/1/04 KShi should set this DAC to zero
    //fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_LVL_V_FI , voltData));
    //hardware_Busy(dpin96::HardwareBusy_PE);
    //fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_LVL_V_FI , 0x0));
    // 8/18 set force current 0.0 Amp
    m_pPate->writeIForce(allPinGrp, 0.0,  128.0e-6);

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_LVL_V_CL_HI , voltData));

    hardware_Busy(dpin96::HardwareBusy_PE);
    fstatus = fstatus || (!writePageDPIN96Reg( dpin96::Page_IC_0, A_PE_LVL_V_CL_LO, voltData));

    if( fstatus ){
        return false;
    }
    return true;
}

bool CSCDPIN96CardImp::pe_init()
{
  
  m_pPate->setVPMBrdOffset(m_pVPM->getIO_DiagMapOffset(), 
                             m_pVPM->getBoardEven(),
                             m_pVPM->getBoardOdd(),
                             m_pVPM->getBoardAll());     

  
  if( d96BrdSpecSetup()== false ){
    return false;
  }
  
  if( initPateOffsetValue() == false ) {
    return false;
  }
  
  if( initPateGainValue() == false ) {
    return false;
  }
  
  if ( initPateZeroVolt() == false) {
    return false;
  }
  
  if ( setAllPinTriState() == false ) {
    return false;
  }
  
  if ( initADC() == false ) {
    return false;
  }
  return true;
}

bool CSCDPIN96CardImp::setAllPinTriState()
{
    bool fstatus = false;
    UINT32 allPinGrp   = dpin96::SIG_SysAll;
    fstatus = fstatus || (!m_pPate->driverDisable( allPinGrp ));
    
    // fast HiZ Enable
    fstatus = fstatus || (!m_pPate->setDriverFastHiZMode(allPinGrp ));
    if ( fstatus) {
        return false;
    }
    return true;
}

bool CSCDPIN96CardImp::disableAllMasterMaskReg()
{
    //SIG_SysAll
    disableComparator( dpin96::SIG_SysAllWithUtil );
    return true;
}


//##Documentation
//##Convert from DPIN96 BI_PAGE register value to a K2 section number.
unsigned int CSCDPIN96CardImp::convertPageToSection(csc::UINT32 page)
{

    unsigned int result = 0;

   switch (page) {
      case dpin96::Page_Omni_0:
         result = OMNI0;
         break;
      case dpin96::Page_Omni_1:
         result = OMNI1;
         break;
      case dpin96::Page_Omni_All:
         result = OMNI;
         break;
      case dpin96::Page_IC_0:
         result = IC0;
         break;
      case dpin96::Page_IC_All:
         result = IC;
         break;
      case dpin96::Page_MemCtrl_0:
         result = MCFPGA0;
         break;
      case dpin96::Page_MemCtrl_1:
         result = MCFPGA1;
         break;
      case dpin96::Page_MemCtrl_All:
         result = MCFPGA;
         break;
      case dpin96::Page_BroadCast:
         result = ASICS;
         break;
     default:
         cout << "Error: CSCDPIN96CardImp::convertPageToSection: invalid page: " << page << endl;
         break;
   }

   return result;
}

// New interface to be used with XDB register *.h file without page register
void CSCDPIN96CardImp::readDPIN96Reg(UINT32 address, UINT32 &data)
{
  if (address & 0x800000) {
    // TBD Error
  }
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  data = reg.read(address);
}

bool CSCDPIN96CardImp::readPageDPIN96Reg( UINT32 pageSelect, UINT32 address, UINT32 &data)
{
  // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
  // pageSel is not need with the new *.h file
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(BI_PAGE, pageSelect);
  data = reg.read(address);
  return true;
}

// New interface to be used with XDB register *.h file without page register
void CSCDPIN96CardImp::writeDPIN96Reg(UINT32 address, UINT32 data)
{
  if (address & 0x800000) {
    // TBD Error
  }
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(address, data);
}

bool CSCDPIN96CardImp::writePageDPIN96Reg( UINT32 pageSel, UINT32 address, UINT32 data)
{
  // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
  // pageSel is not need with the new *.h file
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(BI_PAGE, pageSel);
  reg.write(address, data);
  return true;
}

bool CSCDPIN96CardImp::readDPIN96RegLow( UINT32 address, UINT32 &data )
{
  // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
  readDPIN96Reg(address, data);
  return true;
}

bool CSCDPIN96CardImp::writeDPIN96RegLow( UINT32 address, UINT32 data )
{
  // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
  writeDPIN96Reg(address, data);
  return true;
}

CSCKalosRT* CSCDPIN96CardImp::getKalosRT(){
    return m_pKalosRT;
}


bool CSCDPIN96CardImp::setBrdOffSetReg(csc::UINT32 brdOffSet)
{
  
  m_uiBrdOffSet = brdOffSet;
  //m_pVPM->setBrdOffset(m_uiBrdOffSet);    
  UINT32 addr     = A_BI_DPIN96_ID;
  UINT32 pageNum  = dpin96:: Page_IC_0;
  
  return (writePageDPIN96Reg(pageNum, addr, m_uiBrdOffSet));
}

 
bool CSCDPIN96CardImp::readBrdOffsetReg(csc::UINT32 & brdOffset)
{
    
    UINT32 pageSelect =  dpin96::Page_IC_0 ;
    UINT32 addr= A_BI_DPIN96_ID;
    UINT32 data= 0;
 
    if(readPageDPIN96Reg( pageSelect,addr ,data )== false){
        // throw
        CSCErrorHardwareFailureException e("DPIN96VPM::setVPDiagonal_Base() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " writing to the board.");
        THROW_FORMAT(e); 
    }
    brdOffset     = data;
    m_uiBrdOffSet = data;


    return true;
} 
bool CSCDPIN96CardImp::setVIH(csc::UINT32 grpNo, const double range, const double vih)
{
    bool status = true;
 
    status = m_pPate->writeVih(grpNo, vih, range);
    if(status != true) {
        return false;
    }

    return true;
}

bool CSCDPIN96CardImp::getVIH (csc::UINT32 pinNum, double &vih)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->readVih(pinNum, value);
    if(status != true) {
        return false;
    }

    vih = value;
    return true;
}


bool CSCDPIN96CardImp::setVIL(csc::UINT32 grpNo, const double range, const double vil)
{
    bool status = true;

    status = m_pPate->writeVil(grpNo, vil, range);
    if(status != true) {
        return false;
    }

    return true;
}
    

bool CSCDPIN96CardImp::getVIL (csc::UINT32 pinNum, double &vil)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->readVil(pinNum, value);
    if(status != true) {
        return false;
    }

    vil = value;
    return true;
}

bool CSCDPIN96CardImp::setVOH(csc::UINT32 grpNo, const double range, const double voh)
{
    bool status = true;

    status = m_pPate->writeVoh(grpNo, voh, range);  
    if(status != true) {
        return false;
    }

    return true;
}
   

bool CSCDPIN96CardImp::getVOH (csc::UINT32 pinNum, double &voh)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->readVoh(pinNum, value);
    if(status != true) {
        return false;
    }

    voh = value;
    return true;
}
	

bool CSCDPIN96CardImp::setVOL(csc::UINT32 grpNo, const double range, const double vol)
{
    bool status = 0;

    status = m_pPate->writeVol(grpNo, vol, range);
    if(status != true) {
        return false;
    }

    return true;
}
    
bool CSCDPIN96CardImp::getVOL (csc::UINT32 pinNum, double &vol)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->readVol(pinNum, value);
    if(status != true) {
        return false;
    }

    vol = value;
    return true;
}


bool CSCDPIN96CardImp::setVForce(csc::UINT32 grpNo, const double range, const double vForce)
{
    bool status = true;
 
    status = m_pPate->writeVForce(grpNo, vForce, range);
    if(status != true) {
        return false;
    }
    
    return true;
}
    

bool CSCDPIN96CardImp::getVForce (csc::UINT32 pinNum, double &vForce)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->readVForce(pinNum, value);
    if(status != true) {
        return false;
    }

    vForce = value;
    return true;
}
	

bool CSCDPIN96CardImp::setIForce(csc::UINT32 grpNo, const double range, const double iForce)
{
    bool status = true;
 
    status = m_pPate->writeIForce(grpNo, iForce, range);
    if(status != true) {
        return false;
    }

    return true;
}
    

bool CSCDPIN96CardImp::getIForce (csc::UINT32 pinNum, double &iForce)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->readIForce(pinNum, value);
    if(status != true) {
        return false;
    }

    iForce = value;        
    return true;
}
	
     
bool CSCDPIN96CardImp::setVClampHi(csc::UINT32 grpNo, const double range, const double vClampHi)
{
    bool status = true;
 
    status = m_pPate->writeClampHi(grpNo, vClampHi, range);
    if(status != true) {
        return false;
    }
    
    return true;
}
    

bool CSCDPIN96CardImp::getVClampHi (csc::UINT32 pinNum, double &vClampHi)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->readClampHi(pinNum, value);
    if(status != true) {
        return false;
    }

    vClampHi = value;    
    return true;
}


bool CSCDPIN96CardImp::setVClampLo(csc::UINT32 grpNo, const double range, const double vClampLo)
{
    bool status = true;
 
    status = m_pPate->writeClampLo(grpNo, vClampLo, range);
    if(status != true) {
        return false;
    }
        
    return true;
}

    

bool CSCDPIN96CardImp::getVClampLo (csc::UINT32 pinNum, double &vClampLo)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->readClampLo(pinNum, value);
    if(status != true) {
        return false;
    }

    vClampLo = value;    
    return true;
}

bool CSCDPIN96CardImp::driverDisable(csc::UINT32 grpNo)
{
    bool status = true;

    status = m_pPate->driverDisable(grpNo);
    if(status != true) {
        return false;
    }

    return true;
}



bool CSCDPIN96CardImp::driverEnable(csc::UINT32 grpNo)
{
    bool status = true;

    status = m_pPate->driverEnable(grpNo);
    if(status != true) {
        return false;
    }

    return true;
}



bool CSCDPIN96CardImp::setForceHi (csc::UINT32 grpNo)
{
    bool status = true;

    status = m_pPate->setForceHi(grpNo);
    if(status != true) {
        return false;
    }

    return true;
}

  

bool CSCDPIN96CardImp::setForceLo (csc::UINT32 grpNo)
{
    bool status = true;

    status = m_pPate->setForceLo(grpNo);
    if(status != true) {
        return false;
    }

    return true;
}

bool CSCDPIN96CardImp::setForceOff (csc::UINT32 grpNo)
{
    bool status = true;

    status = m_pPate->setForceOff(grpNo);
    if(status != true) {
        return false;
    }

    return true;
}

    

bool CSCDPIN96CardImp::setForcePattern (csc::UINT32 grpNo)
{
    bool status = true;

    status = m_pPate->setForcePattern(grpNo);
    if(status != true) {
        return false;
    }
    
    return true;
}

bool CSCDPIN96CardImp::setForceHold( csc::UINT32 grpNo)
{
  return m_pPate->setForceHold(grpNo);
}
   
bool CSCDPIN96CardImp::getForce (csc::UINT32 pinNum, CSCVForceMode& state)
{
    bool status = true;
    CSCVForceMode type;

    status = m_pPate->getForce(pinNum, type);
    if(status != true) {
        return false;
    }

    state = type;
    return true;
}

bool CSCDPIN96CardImp::getIRange (csc::UINT32 pinNum, double &range)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->getIRangeValFromHW(pinNum, value);
    if(status != true) {
        return false;
    }

    range = value;
    return true;
}


bool CSCDPIN96CardImp::setPPmuForceMode (csc::UINT32 grpNo, const CSCForceMode fMode)
{
    bool status = true;
 
    status = m_pPate->setForceMode(grpNo, fMode);
    if(status != true) {
        return false;
    }
    return true;
}

bool CSCDPIN96CardImp::setPPmuForceModeMultiChannel ( int VPMaddress, const CSCForceMode fMode)
{
    bool status = true;
 
    status = m_pPate->setForceMode(VPMaddress, fMode);
    if(status != true) {
        return false;
    }

    return true;
}


bool CSCDPIN96CardImp::getPPmuForceMode (csc::UINT32 pinNum, CSCForceMode& fMode)
{
    bool status = true;
    CSCForceMode mode;

    status = m_pPate->getForceMode(pinNum, mode);
    if(status != true) {
        return false;
    }

    fMode = mode;
    return true;
}


bool CSCDPIN96CardImp::setPPmuVHighLimit(csc::UINT32 grpNo, const double range, const double level)
{
    bool status = true;
 
    status = m_pPate->setVHighLimitLevel(grpNo, range, level);
    if(status != true) {
        return false;
    }

    return true;
}



bool CSCDPIN96CardImp::getPPmuVHighLimit (csc::UINT32 pinNum, double &limit)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->getVHighLimit(pinNum, value);
    if(status != true) {
        return false;
    }

    limit = value;
    return true;
}



bool CSCDPIN96CardImp::setPPmuVLowLimit (csc::UINT32 grpNo, const double range, const double level)
{
    bool status = true;
 
    status = m_pPate->setVLowLimitLevel(grpNo, range, level);
    if(status != true) {
        return false;
    }

    return true;
}



bool CSCDPIN96CardImp::getPPmuVLowLimit (csc::UINT32 pinNum, double &limit)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->getVLowLimit(pinNum, value);
    if(status != true) {
        return false;
    }

    limit = value;
    return true;
}

   

bool CSCDPIN96CardImp::setPPmuIHighLimit (csc::UINT32 grpNo, const double range, const double limit)
{
    bool status = true;
 
    status = m_pPate->setIHighLimit(grpNo, range, limit, m_nvm);
    if(status != true) {
        return false;
    }

    return true;
}


bool CSCDPIN96CardImp::getPPmuIHighLimit (csc::UINT32 pinNum, double &limit)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->getIHighLimit(pinNum, value);
    if(status != true) {
        return false;
    }

    limit = value;
    return true;
}

    

bool CSCDPIN96CardImp::setPPmuILowLimit (csc::UINT32 grpNo, const double range, const double limit)
{
    bool status = true;
 
    status = m_pPate->setILowLimit(grpNo, range, limit, m_nvm);
    if(status != true) {
        return false;
    }

    return true;
}



bool CSCDPIN96CardImp::getPPmuILowLimit (csc::UINT32 pinNum, double &limit)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->getILowLimit(pinNum, value);
    if(status != true) {
        return false;
    }

    limit = value;
    return true;
}

bool CSCDPIN96CardImp::enableVClamp (csc::UINT32 grpNo)
{    
    bool status = true;
 
    status = m_pPate->enableVClamp(grpNo);
    if(status != true) {
        return false;
    }

    return true;
}



bool CSCDPIN96CardImp::disableVClamp (csc::UINT32 grpNo)
{
    bool status = true;
 
    status = m_pPate->disableVClamp(grpNo);
    if(status != true) {
        return false;
    }

    return true;
}



void
CSCDPIN96CardImp::enableComparator (csc::UINT32 grpID)
{    
  csc::UINT32 destGrpID = grpID;
  if( m_bMultiSite) {
    m_pVPM->writeVPMChanReg( grpID );
    destGrpID = dpin96::OMNI_VPM_MULTISITE_OFFSET;
  }
  //hcai, modified for a new way of enable/disable comparators
  //m_pRT->tg_unmask_expect_fmts(destGrpID);    
  m_pRT->tg_enableComparator(destGrpID);    
}

void
CSCDPIN96CardImp::disableComparator (csc::UINT32 grpID)
{
  csc::UINT32 destGrpID = grpID;
  if( m_bMultiSite) {
    m_pVPM->writeVPMChanReg( grpID );
    destGrpID = dpin96::OMNI_VPM_MULTISITE_OFFSET;
  }

  //hcai, modified for a new way of enable/disable comparators
  //m_pRT->tg_mask_expect_fmts(destGrpID);
   m_pRT->tg_disableComparator(destGrpID);     
}

void
CSCDPIN96CardImp::disableEdges (csc::UINT32 grpID)
{
  csc_rt::UINT vplist[2];
  getOmniVPList(grpID, vplist);
  RtTgEnaDis  mode = RT_TG_DISABLE;
  m_pRT->tg_set_chan_ena_dis_edge(vplist, &mode);
}

void
CSCDPIN96CardImp::enableEdges (csc::UINT32 grpID)
{
  csc_rt::UINT vplist[2];
  getOmniVPList(grpID, vplist);
  RtTgEnaDis  mode = RT_TG_ENABLE;
  m_pRT->tg_set_chan_ena_dis_edge(vplist, &mode);
}

CSCCmpStatus
CSCDPIN96CardImp::getComparatorStatus(csc::UINT32 grpID){  
  //before we do anything check if the input grp id is 
  //an offset id to the broad
  if(grpID < dpin96::IC_VPM_IO_CHAN_NUM){
    grpID += m_pVPM->getIO_DiagMapOffset();
  }
  
  UINT32 destGrpID = grpID;

  if( m_bMultiSite ) {
    m_pVPM->writeVPMChanReg( grpID );
    destGrpID = dpin96::OMNI_VPM_MULTISITE_OFFSET;
  }
  
  if(m_pRT->tg_comparatorDisabled(destGrpID)){
    return CMP_DISABLE;
  }else{
    return CMP_ENABLE;
  }
}

bool CSCDPIN96CardImp::connectPPmu (csc::UINT32 grpNo)
{
  bool status = true;
  
  status = m_pPate->connectPPmu(grpNo);
  if(status != true) {
    return false;
  }
  
  return true;
}

     
bool CSCDPIN96CardImp::disconnectPPmu (csc::UINT32 grpNo)
{
  bool status = true;
  
  status = m_pPate->disconnectPPmu(grpNo);
  if(status != true) {
    return false;
  }
  
    return true;
}

bool CSCDPIN96CardImp::connectPPmuByPattern (csc::UINT32 grpNo)
{
  bool status = true;
  
  status = m_pPate->connectPPmuByPattern(grpNo);
  if(status != true) {
    return false;
  }
  
  return true;
}

bool CSCDPIN96CardImp::turnOnPPmu (csc::UINT32 grpNo, bool clearTightLoop)
{
  bool status = true;
  
  status = m_pPate->turnOn(grpNo, clearTightLoop);
  hardware_Busy(dpin96::HardwareBusy_ADC); // make sure to flush register write
  if(status != true) {
    return false;
  }
  
  return true;
}


bool CSCDPIN96CardImp::turnOffPPmu (csc::UINT32 grpNo, bool setTightLoop)
{
  bool status = true;
  
  status = m_pPate->turnOff(grpNo, setTightLoop);
  if(status != true) {
    return false;
  }
  
    return true;
}


bool CSCDPIN96CardImp::getDriveVRange (csc::UINT32 pinNum, double &range)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->getVRangeValFromHW(pinNum, pate::DrVRanges, value);
    if(status != true) {
        return false;
    }

    range = value;
    return true;
}


bool CSCDPIN96CardImp::getCompareVRange (csc::UINT32 pinNum, double &range)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->getVRangeValFromHW(pinNum, pate::CmpVRanges, value);
    if(status != true) {
        return false;
    }

    range = value;
    return true;
}


bool CSCDPIN96CardImp::getForceClampVRange (csc::UINT32 pinNum, double &range)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->getVRangeValFromHW(pinNum, pate::VForceClampRanges, value);
    if(status != true) {
        return false;
    }

    range = value;
    return true;
}


bool CSCDPIN96CardImp::getPPmuLimitVRange (csc::UINT32 pinNum, double &range)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->getVRangeValFromHW(pinNum, pate::PPmuLimitVRanges, value);
    if(status != true) {
        return false;
    }

    range = value;
    return true;
}

bool CSCDPIN96CardImp::setupADC (csc::UINT32 nSamples, csc::UINT32 nDelay, bool bAverage, csc::UINT32 nConversionTime )
{
    m_bAverage = bAverage;
    if( nSamples == 1024 )		// write 0 to the rgister for 1024 samples
        nSamples = 0;
    if( nSamples < 0 || nSamples > (bAverage ? 1023 : 256)  )
        return false;
    if( nConversionTime < 0x7f || nConversionTime > 0xffff )
        return false;

    if( writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_ADC_CSR, 0x8 )		// reset ADC
	   &&	writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_ADC_CNV_CNT, nConversionTime )
	   &&	writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_ADC_AVG_CNT, ( bAverage ? nSamples : 1 ) )
	   &&   writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_ADC_STORE_CNT, ( bAverage ? 0 : nSamples - 1 ) ) 
	   &&   writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_MEAS_DLY, nDelay ) )
        return true;

    return false;
}

bool CSCDPIN96CardImp::setupADCMultiChannel (csc::UINT32 nSamples, csc::UINT32 nDelay, bool bAverage, csc::UINT32 nConversionTime )
{
    m_bAverage = bAverage;
    if( nSamples == 1024 )		// write 0 to the rgister for 1024 samples
        nSamples = 0;
    if( nSamples < 0 || nSamples > (bAverage ? 1023 : 256)  )
        return false;
    if( nConversionTime < 0x7f || nConversionTime > 0xffff )
	  return false;

	csc::UINT32 rlyCntlData = 0;
	
    if ( this->getFeature()->getisDD109632Dash10() ){
		rlyCntlData = dpin96::MONITOR_TO_ADCIN | dpin96::PE_GND_TO_ADC_GND;
    }else{
		rlyCntlData = dpin96::MONITOR_TO_ADCIN;
    }

    if(     writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_ADC_CSR       , 0x8 )		// reset ADC - SHN - not sure why this is necessary, but will assum there is a good reason
		&&	writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_ADC_CNV_CNT   , nConversionTime ) // inter sample delay.  Assuming 0x7F, set to 1.28uS which is the min.  This should be put into the reset and never touched.  For the PPMU, there is no user option to change inter-sample delay for the DPIN96 PPMU
		&&	writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_ADC_AVG_CNT   , ( bAverage ? nSamples : 1 ) ) // SHN - OK
		&&  writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_ADC_STORE_CNT , ( bAverage ? 0 : nSamples - 1 ) ) // SHN - OK
		&&  writePageDPIN96Reg( dpin96::Page_IC_0, A_ANS_ADC_IN_RLY_CNTL , rlyCntlData ) // SHN - added
			//&&  writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_MEAS_DLY      , 5500 ) ) // 55uS until we get the other delay.  will need to add one more register write for the delay switch the opto-coupler between 24 pin groups. 0 is not a valid value
			//&&  writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_MEAS_DLY      , 0x1580157C ) ) // 0x23 = 5.6uS for intrasegment(within 24 pin group) and 0x157C = 55uS intersegment (between 24pin groups)  The 1.12uS is used to keep 0 for bits 16-19, since if this code ever gets to an older version of the FPGA, it won't make the measurement time really long.
		&&  writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_MEAS_DLY      , 0x0730157C ) ) // 0x0730 = 18.4uS (1/3 of 55us) for intrasegment(within 24 pin group) and 0x157C = 55uS intersegment (between 24pin groups)  The 1.12uS is used to keep 0 for bits 16-19, since if this code ever gets to an older version of the FPGA, it won't make the measurement time really long.

        return true;

    return false;
}

bool CSCDPIN96CardImp::getFIFOCount ( csc::UINT32 &nSamples )
{
    nSamples = 0;
    return readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_ADC_STORE_CNT, nSamples );
}

bool CSCDPIN96CardImp::clearMeasurements ()
{
    return writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_ADC_CSR, 0x8 );
}

bool CSCDPIN96CardImp::connectADCQuick (csc::UINT32 pinNum)
{
    bool status = true;
    csc::UINT32 brdAddr = 0;
    csc::UINT32 data = 0;
    csc::UINT32 whichBankRly = 0;
    int ppmuBankRelayNum = 0;
	
    // DPIN96 board, Close ANS_ADC_IN_RLY_CNTL, bit 20, Monitor_to_ADCin
    brdAddr = A_ANS_ADC_IN_RLY_CNTL; // dpin96::ANS_ADC_IN_RLY_CNTL_Addr;
	
    // Get current setup from HW
    status = readPageDPIN96Reg(dpin96::Page_IC_0, brdAddr, data);
    if(status != true) {
        return false;
    }
	
    if ( this->getFeature()->getisDD109632Dash10() ){
		data = data | dpin96::MONITOR_TO_ADCIN | dpin96::PE_GND_TO_ADC_GND;
    }else{
		data = data | dpin96::MONITOR_TO_ADCIN;
    }
    status = writePageDPIN96Reg( dpin96::Page_IC_0, brdAddr, data);
    if(status != true) {
        return false;
    }
	
    // Close bank relay on IC_PE_GRP_SEL, corresponding bit upon channel numbers 
    // associated to given pin number. Here, one bit controls 24 channels (12 pate). 
    ppmuBankRelayNum = pinNum / 24;     
    whichBankRly = whichBankRly | (1 << ppmuBankRelayNum);   
    brdAddr = A_IC_PE_GRP_SEL; // dpin96::IC_PE_GRP_SEL_Addr;
    data = 0;
    // Get current setup from HW
    status = readPageDPIN96Reg(dpin96::Page_IC_0, brdAddr, data);
    if(status != true) {
        return false;
    }
	
    data = data | whichBankRly;
    status = writePageDPIN96Reg( dpin96::Page_IC_0, brdAddr, data);
    if(status != true) {
        return false;
    }
	
    // On Planet ATE, Central Registers -- Moniter(Addr 0x70), set bit 2(Sel_Mon) upon the channel number.
    //                                           (chan0 or chan1); 
    // On Planet ATE, Central Registers -- Monitor (addr 0x70), bit 0(Mon_OE) = 1
    //  
    status = m_pPate->connectADC(pinNum); 
    if(status != true) {
        return false;
    }
	
	return true;
}
/*
void dumpVPMandSiteMap(int VPMAddress) {
	csc::UINT32 data0 = 0;
	csc::UINT32 data1 = 0;
	csc::UINT32 data2 = 0;
	csc::UINT32 data3 = 0;
	// read one register to flush the data bus since there will be a delay after this write
	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_VP_MAP_RAM | (VPMAddress<<2), data0);
	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_VP_MAP_RAM1 | (VPMAddress<<2), data1);
	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_VP_MAP_RAM2 | (VPMAddress<<2), data2);
	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_VP_MAP_RAM3 | (VPMAddress<<2), data3);
	std::cout << "VPM data = " << hex << data3 << " " << data2 << " " << data1 << " " << data0 << " " << dec << endl;

	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_SITE_QUAL, data0);
	std::cout << "Active Sites (0-31) = " << hex << data0 << " " << dec << endl;

	for (int i = 0; i < 96; i++) {
	  readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_SITE_ID + (i*4), data0);
	  std::cout << "chan " << i << ": " << hex << data0 << dec << endl;
	}

	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_CH_ACTIVE + 0, data0);
	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_CH_ACTIVE + 4, data1);
	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_CH_ACTIVE + 8, data2);
	std::cout << "FW Active Chans = " << hex << data2 << " " << data1 << " " << data0 << " " << dec << endl;xs
	}
*/
bool CSCDPIN96CardImp::connectADCMultiChannel (int VPMAddress)
{
  // disconnect all pins from the multiplexed adc bus
  csc::UINT32 pateData = 0x0;
  csc::UINT32 pateAddr = A_PE_CENT_MNTR;
  csc::UINT32 vpmAddr = A_IC_CH_REG;
  //pateData = pate::Mon_OE_Disable;
  //pateAddr = A_PE_CENT_MNTR; // pate::PateMonitor;
  
  if ( m_pPate->loadPateData(dpin96::IC_VPM_SYS_ALL, pateAddr, pateData) // clears all connections
	   && m_pPate->writeToHW(vpmAddr, VPMAddress) // sets the VPM Adress to the correct pin group.
	  //m_pPate->disconnectADC(dpin96::IC_VPM_SYS_ALL)
	  //writeDPIN96Reg(dpin96::Page_IC_0, A_IC_CH_REG, dpin96::IC_VPM_SYS_ALL) // set the VPM pointer to the all pins location
	  // && writeDPIN96Reg(dpin96::Page_IC_0, A_PE_CENT_MNTR, 0)          // disconnect all channels from the bus
	   // write the VPM address (memory pointer) to set the list of channels to be measured
	  //&& writeDPIN96Reg(dpin96::Page_IC_0, A_IC_CH_REG, VPMAddress)
	   ) {
	// read one register to flush the data bus since there will be a delay after this write
	csc::UINT32 data0 = 0;
	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_VP_MAP_RAM | (VPMAddress<<2), data0);
#if 0
	dumpVPMandSiteMap( VPMAddress );
#endif
	return true;
  }
  return false;
}


// All relays are W/R on DPIN96.
bool CSCDPIN96CardImp::connectADC (csc::UINT32 pinNum)
{
    bool status = true;
    csc::UINT32 brdAddr = 0;
    csc::UINT32 data = 0;
    csc::UINT32 whichBankRly = 0;
    int ppmuBankRelayNum = 0;

    // DPIN96 board, Close ANS_ADC_IN_RLY_CNTL, bit 20, Monitor_to_ADCin
    brdAddr = A_ANS_ADC_IN_RLY_CNTL; // dpin96::ANS_ADC_IN_RLY_CNTL_Addr;

    // Get current setup from HW
    status = readPageDPIN96Reg(dpin96::Page_IC_0, brdAddr, data);
    if(status != true) {
        return false;
    }

    if ( this->getFeature()->getisDD109632Dash10() ){
	data = data | dpin96::MONITOR_TO_ADCIN | dpin96::PE_GND_TO_ADC_GND;
    }else{
    data = data | dpin96::MONITOR_TO_ADCIN;
    }
    status = writePageDPIN96Reg( dpin96::Page_IC_0, brdAddr, data);
    if(status != true) {
        return false;
    }

    // Close bank relay on IC_PE_GRP_SEL, corresponding bit upon channel numbers 
    // associated to given pin number. Here, one bit controls 24 channels (12 pate). 
    ppmuBankRelayNum = pinNum / 24;     
    whichBankRly = whichBankRly | (1 << ppmuBankRelayNum);   
    brdAddr = A_IC_PE_GRP_SEL; // dpin96::IC_PE_GRP_SEL_Addr;
    data = 0;
    // Get current setup from HW
    status = readPageDPIN96Reg(dpin96::Page_IC_0, brdAddr, data);
    if(status != true) {
        return false;
    }

    data = data | whichBankRly;
    status = writePageDPIN96Reg( dpin96::Page_IC_0, brdAddr, data);
    if(status != true) {
        return false;
    }

    // On Planet ATE, Central Registers -- Moniter(Addr 0x70), set bit 2(Sel_Mon) upon the channel number.
    //                                           (chan0 or chan1); 
    // On Planet ATE, Central Registers -- Monitor (addr 0x70), bit 0(Mon_OE) = 1
    //  
    status = m_pPate->connectADC(pinNum); 
    if(status != true) {
        return false;
    }

    // e) wait 10 uS as relay settling time.
    // Check: there is status bit to check Relay on IC_SRDS_BSY. 
    // Do we want to use that???? 
    CSCUtilImpl::DMD_wait(0.000010); 
   
	return true;
}
   
bool CSCDPIN96CardImp::disconnectADC (csc::UINT32 pinNum)
{
    bool status = true;
    csc::UINT32 brdAddr = 0;
    csc::UINT32 data = 0;
    csc::UINT32 whichBankRly = 0;
    csc::UINT32 maskBit = 0;
    int ppmuBankRelayNum = 0;

    // On Planet ATE, Central Registers -- Monitor (addr 0x70), bit 0(Mon_OE) = 0
    status = m_pPate->disconnectADC(pinNum);
    if(status != true) {
        return false;
    }

    // DPIN96 board, open ANS_ADC_IN_RLY_CNTL, bit 20, Monitor_to_ADCin
    brdAddr = A_ANS_ADC_IN_RLY_CNTL; // dpin96::ANS_ADC_IN_RLY_CNTL_Addr;
    data = 0;
    status = readPageDPIN96Reg(dpin96::Page_IC_0, brdAddr, data); // Get current setting.
    if(status != true) {
        return false;
    }

    data = data & 0xFFEFFFFF;        // set bit 20 to zero
    status = writePageDPIN96Reg( dpin96::Page_IC_0, brdAddr, data);
    if(status != true) {
        return false;
    }
    
    // DPIN96 board, set IC_PE_GRP_SEL, corresponding bit to zero upon given pin 
    // number. Here, one bit controls 24 channels.
    brdAddr = A_IC_PE_GRP_SEL; // dpin96::IC_PE_GRP_SEL_Addr;
    ppmuBankRelayNum = pinNum / 24;    
    maskBit = 1 << ppmuBankRelayNum;
    whichBankRly = ~maskBit;
    data = 0;
    status = readPageDPIN96Reg(dpin96::Page_IC_0, brdAddr, data); // Get current setting.
    if(status != true) {
        return false;
    }

    data = data & whichBankRly;
    status = writePageDPIN96Reg(dpin96::Page_IC_0, brdAddr, data);
    if(status != true) {
        return false;
    }

    return true;
}

bool CSCDPIN96CardImp::startADCConversion()
{
    // Trigger ADC conversion
    // Set register ANS_ADC_STRT, bit 0
    if( m_bAverage )	// Samples measurement
        return writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_STRT, dpin96::ADC_START_CONVERSION);
    else
        return writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_ADC_CSR, 0x1 ); // Start + write
    // No wait for ADC conversion ready. getADCMeasResult() will check
    // it before read back measured result.
}

bool CSCDPIN96CardImp::startADCMultiChannel(int method)
{
  csc::UINT32 data = 0;
  if (method == 2)
	data = 0x33;
  else
	data = 0x23;
  // start the measurement which will sequence through the channels and make all the measurements
  if ( writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_MEAS_CSR, data) ) {
	//csc::UINT32 rdata = 0;
	//readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_MEAS_CSR, rdata );
	//cout << "adc measuring = " << hex << rdata << endl;
	return true;
  }
  else
	return false;
}

bool CSCDPIN96CardImp::getADCMeasMultiChannel(map<int, double*> &instanceValue)
{
  csc::UINT32 pollData = 0;
  csc::UINT32 fifoEmpty = 0;
  csc::UINT32 fifoCnt = 0;
  map<int, double*>::iterator instanceValueIter;
  
  int pollCnt = 0;

  do {
	if (pollCnt > 0)
	    CSCUtilImpl::DMD_wait(0.000001); // 1us

	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_MEAS_CSR, pollData );
	pollCnt++;
	if (pollCnt > 100000) { // 100ms + read time * 100,000
	  pollData = 0; // stop the polling loop
	  return false;
	}
  } while (pollData & 0x1);

  //cout << "poll count = " << pollCnt << endl;

  // read the results from the FIFO one at a time
  readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_MEAS_CSR, fifoEmpty);
  if ((fifoEmpty & 1<<13) != 0 ) { // this bit switches to 1 when the FIFO is empty
	cout << "There isn't anything in the FIFO!" << endl;
	return false;
  }

  readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_ADC_CSR, fifoCnt);
  fifoCnt = (fifoCnt >> 4) & 0xFF;
  if (fifoCnt != instanceValue.size()) 
	cout << "Fifo has " << fifoCnt << " measurements, and there are supposed to be " << instanceValue.size()  << " measurements" << endl;

  csc::UINT32 measurement = -999;
  for (instanceValueIter = instanceValue.begin(); instanceValueIter != instanceValue.end(); instanceValueIter++ ) {
	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_ADC_DATA_FIFO, measurement );
	double Vadc = -2.5 + (measurement & 0xFFFF) * ( this->getFeature()->getAdcRes() );
	*(instanceValueIter->second) = (Vadc - ( this->getFeature()->getVmid() ) ) * m_adcGain + ( this->getFeature()->getVmid() ) + m_adcOffset;   // Emil
  }
  readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_ADC_CSR, fifoEmpty); // we could dispense with this read if we wan to make up some time.  It is only one read per instrument, so doesn't seeem like a big deal.
  if ((fifoEmpty & 1<<13) == 0 ) { // this bit switches to 1 when the FIFO is empty
	cout << "The FIFO isn't empty!" << endl; 
	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_ADC_CSR, fifoCnt);
	fifoCnt = (fifoCnt >> 4) & 0xFF;
	cout << "Fifo has " << fifoCnt << " measurements, and is supposed to be empty " << endl;
	for ( int i = 0; i < fifoCnt; i++) { //empty the FIFO
	  readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_ADC_DATA_FIFO, measurement );
	}	  
	return false;
  }
  return true;
}

bool CSCDPIN96CardImp::getADCMeasResult(double &measResult)
{
    csc::UINT32 data = 0;

    if (m_reloadCalValues) {
        m_adcGain     = m_nvm->getAdcGainCor();
        m_adcOffset   = m_nvm->getAdcOffsetCor();

        // Now, attempt to correct for "garbage" cal values.
        if ((m_adcGain < 0.85) || (m_adcGain > 1.15) || (!finite(m_adcGain)))  {
           m_adcGain = 1.0;
#if defined(DEBUG_MODE)
            cout << "Setting garbage ADC gain value to " << m_adcGain  << endl;
#endif
        }
        if ((fabs(m_adcOffset) > 0.200) || (!finite(m_adcOffset)))  {
           m_adcOffset = 0.0;
#if defined(DEBUG_MODE)
           cout << "Setting garbage ADC offset value to " << m_adcOffset  << endl;
#endif
        }
        return true;
    }

    // Check if ADC is ready for data read back
    // Read back register IC_SRDS_BSY, bit 3, busy bit
    if ( hardware_Busy(dpin96::HardwareBusy_ADC) != true) {
        return false;
    }

    // read back ADC measured result from ANS_ADC_DAT
    if ( readPageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_DAT, data) != true) {
        return false;
    }

    double Vadc = -2.5 + (data & 0xFFFF) * ( this->getFeature()->getAdcRes() );

    // Apply corrections
    // 2006-JAN-25:  A spreadsheet analysis shows that Emil's cal correction
    // works better than Ben's.  See /u/bwhite/Diamond/DPIN96/ADC_cal.xls.
    measResult = (Vadc - ( this->getFeature()->getVmid() ) ) * m_adcGain + ( this->getFeature()->getVmid() ) + m_adcOffset;   // Emil
    //    measResult = Vadc * adcGain + adcOffset;2
    return true;
}

bool CSCDPIN96CardImp::getADCMeasResult(std::vector< double > &measResult)
{
    csc::UINT32 data = 0;

    if (m_reloadCalValues) {
        m_adcGain     = m_nvm->getAdcGainCor();
        m_adcOffset   = m_nvm->getAdcOffsetCor();

        // Now, attempt to correct for "garbage" cal values.
        if ((m_adcGain < 0.85) || (m_adcGain > 1.15) || (!finite(m_adcGain)))  {
           m_adcGain = 1.0;
#if defined(DEBUG_MODE)
           cout << "Setting garbage ADC gain value to " << m_adcGain  << endl;
#endif
        }
        if ((fabs(m_adcOffset) > 0.200) || (!finite(m_adcOffset)))  {
           m_adcOffset = 0.0;
#if defined(DEBUG_MODE)
           cout << "Setting garbage ADC offset value to " << m_adcOffset  << endl;
#endif
        }
        return true;
    }

    // Check if ADC is ready for data read back
    // Read back register IC_SRDS_BSY, bit 3, busy bit
    if ( hardware_Busy(dpin96::HardwareBusy_ADC) != true) {
        return false;
    }

    // read back ADC measured result from ANS_ADC_DAT
    readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_ADC_CSR, data);
    int nIndex = 0, nSize = measResult.size();
    while( ( data & ( 1 << 13 ) ) == 0 )
    {
	if ( readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_ADC_DATA_FIFO, data) != true) {
		return false;
	}
	if( nIndex >= nSize )
		return false;
	
	double Vadc = -2.5 + (data & 0xFFFF) * ( this->getFeature()->getAdcRes() );
	
	// Apply corrections
	// 2006-JAN-25:  A spreadsheet analysis shows that Emil's cal correction
	// works better than Ben's.  See /u/bwhite/Diamond/DPIN96/ADC_cal.xls.
	measResult[nIndex] = (Vadc - ( this->getFeature()->getVmid() ) ) * m_adcGain + ( this->getFeature()->getVmid() ) + m_adcOffset;   // Emil
	//    measResult = Vadc * adcGain + adcOffset;2
	nIndex++;
	readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_ADC_CSR, data);
    }
    return true;
}

bool CSCDPIN96CardImp::setVIHH(csc::UINT32 grpNo, const double range, const double vihh)
{
    bool status = true;
 
    status = m_pPate->writeVihh(grpNo, vihh, range);
    if(status != true) {
        return false;
    }

    return true;
}


bool CSCDPIN96CardImp::getVIHH (csc::UINT32 pinNum, double &vihh)
{
    bool status = true;
    double value = 0.0;

    status = m_pPate->readVihh(pinNum, value);
    if(status != true) {
        return false;
    }

    vihh = value;
    return true;
}

bool CSCDPIN96CardImp::setDriveModeVIHH(csc::UINT32 grpNo)
{
    bool status = true;
 
    status = m_pPate->setDriveModeVIHH(grpNo);
    if(status != true) {
        return false;
    }

    return true;
}

void CSCDPIN96CardImp::getPathResistance (csc::UINT32 pinNum,
                                          double &  resistance,
                                          bool   &  bPathResistance )
{
    if( pinNum <= dpin96::IC_VPM_IO_CHAN_NUM ) {
        resistance = m_dPPMUPathResistance[pinNum];
        bPathResistance = m_bPPMUPathMask[pinNum];
    }
}

void CSCDPIN96CardImp::setPathResisMask( csc::UINT32 pinNum,
                                         bool        bApply )
{
    if( pinNum <= dpin96::IC_VPM_IO_CHAN_NUM ) {
        m_bPPMUPathMask[pinNum]= bApply;
    }
}

void CSCDPIN96CardImp::getPathResisMask( csc::UINT32 pinNum,
                                         bool        &bApply )
{
    if( pinNum <= dpin96::IC_VPM_IO_CHAN_NUM ) {
        bApply  = m_bPPMUPathMask[pinNum];
    }
}


bool CSCDPIN96CardImp::setDriveModeHiZ(csc::UINT32 grpNo)
{
    bool status = true;
    
    status = m_pPate->setDriveModeHiZ(grpNo);
    if(status != true) {
        return false;
    }
    
    return true;
}


bool CSCDPIN96CardImp::getDriveMode(csc::UINT32 pinNum, CSCDriveMode &drMode)
{
    bool status = true;
    CSCDriveMode mode;

    status = m_pPate->getDriveMode(pinNum, mode);
    if(status != true) {
        return false;
    }

    drMode = mode;
    return true;
}

csc::UINT16 CSCDPIN96CardImp::convertVoltToHex( pate::VRangeSelect range, double voltage)
{
    return m_pPate->convertVoltToHex(range, voltage);
}

bool CSCDPIN96CardImp::convertVHexToValue(pate::VRangeSelect rngType, 
                                            csc::UINT16 hexValue, 
                                            double &value)
{
    bool status = true;
    
    status = m_pPate->convertVHexToValue(rngType, hexValue, value);
    if(status != true) {
        return false;
    }
    
    return true;
}

// 6/7/04 KS
// Because  Planet ATE Comparator Diagnstice register
// is not supported high/low comparator read back on current version, it has
// to read back from Omni for pass/fail status
//
// 11/3/05 cko
// Venus II chip has fixed high/low comparator
bool CSCDPIN96CardImp::getPPmuFailChanList(vector<csc::UINT32>* pChanList, 
										   vector<csc::UINT32>& failchanList)
{
    bool status = true;

   teVenusType dieIdType = getVenusType ( 0 ).getType ( );

    if( dieIdType == keVenus1 ||
	dieIdType == keVenus2     ) {
      CSCControlFlags chanStatus = OFF;
      csc::UINT32 chanNum = 0;
      
      for (unsigned int i = 0; i < pChanList->size(); ++i) {
        chanNum = (*pChanList)[i];
        chanStatus = OFF;
        status = getChanCmpFailStatus(chanNum, chanStatus);
        if(status != true){
	  return false;
        }
        
        if(chanStatus == FAIL) {
	  // find fail channel. push back channel number
	  failchanList.push_back(chanNum);
	  
        }
      }
    } else {   
      // venus II (type 3 ) fixed the problem
      status = m_pPate->getPPmuFailChanList(pChanList, failchanList);
    }
    if(status != true) {
      return false;
    }

    return true;
}

// 6/7/04 KS
// Because  Planet ATE Comparator Diagnstice register
// is not supported high/low comparator read back on current version, it has
// to read back from Omni for pass/fail status
//
// 11/3/05 cko
// Venus II chip has fixed Comparator Diagnostic register.
bool CSCDPIN96CardImp::getPPmuChanListFailStatus(vector<csc::UINT32>* pChanList, 
												 CSCControlFlags& failStatus)
{
    bool status = true;

    teVenusType dieIdType = getVenusType ( 0 ).getType ( );
    if( dieIdType == keVenus1 ||
	dieIdType == keVenus2  ) {
      CSCControlFlags chanStatus = OFF;
      CSCControlFlags testStatus = PASS;
      csc::UINT32 chanNum = 0;
      
      for (unsigned int i = 0; i < pChanList->size(); ++i) {
        chanNum = (*pChanList)[i];
        chanStatus = OFF;
        status = getChanCmpFailStatus(chanNum, chanStatus);
        if(status != true){
	  return false;
        }
        
        if(chanStatus == FAIL) {
	  // any channel fails, stop search.
	  testStatus = FAIL;
	  break;
        }
      }
      
      failStatus = testStatus;
    } else {
      // venus 2 chip 
      status = m_pPate->getPPmuChanListFailStatus(pChanList, failStatus);
      if(status != true) {
        return false;
      }
    }

    return true;
}

namespace {
	Cosmos::AtomicCounter _lclBsyChk;
}

bool CSCDPIN96CardImp::hardware_Busy(csc::UINT32 whichBusyBit)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus( m_dmdBus );
	using namespace DMD_DPIN96::DMD;

	_lclBsyChk.inc(); // Inc counter for each check.  On errors this is helpful in determining context.


 
#ifdef DSIM_SIMULATION
    //CSCTHConfigMap    *pTHConfig         = CSCTHConfigMap::getInstance();
    //csc::teOnlineMode testerMode         = pTHConfig->get_THConfigMode();

    // for Simulation only
    if( m_testerMode == csc::keSimulation ){
		Cosmos::MicroSecDelay::wait(reg.getTag(0).get());
    }
#endif

    // Read back register IC_SRDS_BSY
	unsigned int icSrdBsy(reg.read(DPIN96_IC::IC_SRDS_BSY));
    //Mike Amy recommends that we always check for Busy all bit.
    whichBusyBit = dpin96::HardwareBusy_All;
    unsigned int busyBit(icSrdBsy & whichBusyBit);

	int timeOut(0);
	int max_time_out(0x1000);
    do {
        if(!busyBit ) {
            break;
        }
        CSCUtilImpl::DMD_wait(0.000001);

		icSrdBsy = reg.read(DPIN96_IC::IC_SRDS_BSY);
        busyBit = icSrdBsy & whichBusyBit;
        timeOut++;
        
    } while( timeOut < max_time_out);

    if (timeOut == max_time_out) {
        // Time out
		unsigned int biLbChk (reg.read(DPIN96_BI::BI_LB_CHK));
		unsigned int biLbChkL(reg.read(DPIN96_BI::BI_LB_CHK_LTCH));
		unsigned int icFfStat(reg.read(DPIN96_IC_32MEG::IC_FIFO_STATUS));
		std::cout<<m_instInfo.getIndexName()<<"."<<m_instInfo.getName()
				 <<".HWBusy IC SRDS_BSY Error:"<<std::hex
				 <<" BILBCHK=" <<biLbChk
				 <<" BILBCHKL="<<biLbChkL
				 <<" ICFFSTAT="<<icFfStat
				 <<" ICSRDBSY="<<icSrdBsy
				 <<std::dec<<" Count="<<_lclBsyChk.get()
				 <<std::endl;

        CSCErrorHardwareFailureException e("CSCDPIN96CardImp::hardware_Busy - time out.");
        e.setFormattedMessage(e.getFormat(), "hardware time out IC_SRDS_BSY.");
        THROW_FORMAT(e); 
        return false; 
    }

    return true;
}

bool CSCDPIN96CardImp::getSerialDiveceStatus(csc::UINT32 &data)
{
	return readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_SRDS_BSY, data);
}


bool CSCDPIN96CardImp::setCaptureMode(const CSCCaptureMode mode)
    
{
    UINT32 data;

    switch (mode){
        case CAPTURE_ALL:
	    data = 0x0;
            m_pRT->K2write(ALL_OMNI, R_PG_HST_MOD_SOF, data);
            CSCUtilImpl::DMD_wait(0.000004);
            m_pRT->K2write(ALL_OMNI, R_PG_HST_MOD_STV, data);
	    break;
	case CAPTURE_FAILS:
	    data = 0x1;
            m_pRT->K2write(ALL_OMNI, R_PG_HST_MOD_SOF, data);
            CSCUtilImpl::DMD_wait(0.000004);
            m_pRT->K2write(ALL_OMNI, R_PG_HST_MOD_STV, 0x0);
	    break;
	case CAPTURE_TAGGED:
	    data = 0x1;
            m_pRT->K2write(ALL_OMNI, R_PG_HST_MOD_STV, data);
            CSCUtilImpl::DMD_wait(0.000004);
            m_pRT->K2write(ALL_OMNI, R_PG_HST_MOD_SOF, 0x0);
	    break;
	case CAPTURE_TAGGED_AND_FAILS:
	    data = 0x1;
            m_pRT->K2write(ALL_OMNI, R_PG_HST_MOD_SOF, data);
            CSCUtilImpl::DMD_wait(0.000004);
            m_pRT->K2write(ALL_OMNI, R_PG_HST_MOD_STV, data);
	    break;
	default:
            CSCErrorInvalidParam e("CSCDPIN96CardImp::setCaptureMode - invalid mode argument.");
            e.setFormattedMessage(e.getFormat(), "invalid mode argument.");
            THROW_FORMAT(e); 
            return false;
    }
    return true;
}

bool CSCDPIN96CardImp::getCaptureMode(CSC::DMD::CSCCaptureMode &mode)
    
{
    UINT32 SOF=0;
    UINT32 STV=0;
    UINT32 addr;
    UINT32 page= dpin96::Page_Omni_All;
    bool   status;

    addr = A_PG_HST_MOD_SOF; 
    status = readPageDPIN96Reg(page, addr, SOF);
    if(status != true) {
        return false;
    }
    CSCUtilImpl::DMD_wait(0.000004);
    addr = A_PG_HST_MOD_STV; 
    status = readPageDPIN96Reg(page, addr, STV);
    if(status != true) {
        return false;
    }
    if ((SOF == 0) && (STV == 0)){
        mode = CAPTURE_ALL;
    }else if ((SOF == 1) && (STV == 0)){
	mode = CAPTURE_FAILS;
    }else if ((SOF == 0) && (STV == 1)){
	mode = CAPTURE_TAGGED;
    }else if ((SOF == 1) && (STV == 1)){
        mode = CAPTURE_TAGGED_AND_FAILS;
    }else{
        CSCInvalidCaptureModeException e;
        e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getCaptureMode() - Error on reading from hardware.");
        THROW_FORMAT(e); 
	return false;
    }
    return true;
}


bool CSCDPIN96CardImp::writeVPMChanReg( csc::UINT32 chnRegValue )
{
    bool status = false;

    // write chn_reg in Instrument Controller
    status = m_pVPM->writeVPMChanReg( chnRegValue );

    // write chn_reg in Omni
    m_pRT->vp_set_vp( chnRegValue );

    if ( status == false) {
        return false;
    }
    return true;
}


bool CSCDPIN96CardImp::initADC()
{

    UINT32 pageSelect =  dpin96::Page_IC_0 ;
    UINT32 addr       =  0x0 ; 
    UINT32 data       =  0x0 ;
    
        
    // open ADC_CAL_RLY_CNTL Relay

    addr = A_ANS_ADC_CAL_RLY_CNTL; 
    data = 0x0;
    if( writePageDPIN96Reg( pageSelect,addr ,data )== false ){
        return false;
    }

    // open ANS_ADC_IN Relay
    addr = A_ANS_ADC_IN_RLY_CNTL;
    data = 0x0;
    
    if ( this->getFeature()->getisDD109632Dash10() )
    {
        // DPIN 1096332_10 board
         data |= dpin96::PE_GND_TO_ADC_GND;
         if( writePageDPIN96Reg( pageSelect,addr ,data )== false ){
             return false;
         }
 
    }
    else
    {

        if( writePageDPIN96Reg( pageSelect,addr ,data )== false ){
            return false;
        }
    }


    addr = A_IC_PE_GRP_SEL;
    data = 0x0;
    if( writePageDPIN96Reg( pageSelect,addr ,data )== false ){
         return false;
    }

    m_swADCstate = 0;

    m_swRESstate = 0;

    m_swPMUstate = 0;

    return true;
}

bool CSCDPIN96CardImp::initPipeCalRam()
{
    writeVPMChanReg( dpin96::IC_VPM_SYS_ALL );
    m_pRT->K2write(OMNI, R_TG_CLK10_2P5_CAL_VAL, CLK2P5_DFLT_VAL);
    writeVPMChanReg ( dpin96::IC_VPM_SYS_ALL);
    return true;
}

bool CSCDPIN96CardImp::resetIC()
{
    UINT32 pageSelect =  dpin96::Page_IC_0 ;  //4
    UINT32 addr       =  0x0 ; 
    UINT32 data       =  0x0 ;


    addr = A_BI_RST;
    data = 0x1;
    if( writePageDPIN96Reg( pageSelect,addr ,data )== false ){
         return false;
    }
    CSCUtilImpl::DMD_wait(0.000004);

    addr = A_IC_RST;
    data = 0x1;     // global reset
    if( writePageDPIN96Reg( pageSelect,addr ,data )== false ){
        return false;
    }

    // enable IC serial FIFO
    addr = A_IC_FIFO_STATUS;
    data = 0xC000;
    if( writePageDPIN96Reg( pageSelect,addr ,data )== false ){
        return false;
    }

    CSCUtilImpl::DMD_wait(0.000004);

    reset_GSF_collector();
    return true;
}

bool CSCDPIN96CardImp::getFuncFailStatus()
{

  //csc_rt::UINT vplist[] = {1, JobALL}; // the first element is the size
  // dpin96::IC_VPM_SYS_JOB_ALL 3214
  UINT32 grpID = dpin96::IC_VPM_SYS_JOB_ALL;
  csc_rt::UINT failStatus[1];

  csc::UINT32 vplist[2];
  getOmniVPList(grpID, vplist);

  // check if no qualified channels on the board, do not read fail status
  UINT32 addr = A_IC_CH_ACTIVE; 
  UINT32 data;
  bool checkFail = false;
  for (int i=0; i<S_IC_CH_ACTIVE; i++) {
      readPageDPIN96Reg( dpin96::Page_IC_0, addr + (i*4) , data );
      if (data) {
          checkFail = true;
          break;
      }
  }
  if (checkFail) {
      // using TG_FP_FC_A instead of TG_FP_ACCU_FAIL for match loop support
      //if (m_pRT->tg_get_cr(vplist, failStatus)){
      if (m_pRT->tg_get_fcnt_reg(vplist, failStatus, R_TG_FP_FC_A) != OK){
        CSCErrorHardwareFailureException e;
        e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getFuncFailStatus() - Error on reading from hardware.");
        THROW_FORMAT(e); 
      }
      if (*failStatus != 0) {
        // has seen fail
        return true; 
      }
  }
  // no fail
  return false;
}                                                   

void CSCDPIN96CardImp::getPinFailBits( csc::UINT32 &numByte, csc::UINT08 *& pData  )
{
    // Handles both 16M and 32M+ hardware capabilities.  16M boards do not support the FAIL_ON/FAIL_OFF feature.
    if (!m_is32M) {
	// if 16M board, use legacy function to read the pin fail counts and pack the pin fail bits into pData
        getCumPinFail(numByte, pData);
    }
    else {
        // if 32M or newer board, read pin fail bits directly from hardware and reformat into pData
        std::vector<csc::UINT32> failFlag;
        m_pVecBlkTrnsp->get_vmc_pin_fail_flag(failFlag);

	// pack pin fail bits into user return format
	numByte = m_failChannelWidthInByte;	// 12 bytes for 96 channels
	pData = new csc::UINT08[numByte];
        csc::UINT08 *dataPtr = pData;
        *dataPtr++ = (failFlag[0] & 0xff);		// 0: channels 23:0 of VMC0
        *dataPtr++ = (failFlag[0] >> 8) & 0xff;
        *dataPtr++ = (failFlag[0] >> 16) & 0xff;
        *dataPtr++ = (failFlag[1] & 0xff);		// 1: channels 47:24 of VMC0
        *dataPtr++ = (failFlag[1] >> 8) & 0xff;
        *dataPtr++ = (failFlag[1] >> 16) & 0xff;
        *dataPtr++ = (failFlag[2] & 0xff);		// 2: channels 23:0 of VMC1
        *dataPtr++ = (failFlag[2] >> 8) & 0xff;
        *dataPtr++ = (failFlag[2] >> 16) & 0xff;
        *dataPtr++ = (failFlag[3] & 0xff);		// 3: channels 47:24 of VMC1
        *dataPtr++ = (failFlag[3] >> 8) & 0xff;
        *dataPtr++ = (failFlag[3] >> 16) & 0xff;

	// now clear any bits for channels that are filtered
        const int numChan = 96;	
        for (int chan = 0; chan < numChan; chan++) {
	    if(  ((chan / 8) < sizeof(m_pinFailCountFilterSet)) &&  (m_pinFailCountFilterSet[chan  / 32] & (1 << (chan % 32))) ) {
		// mask the fail out
	        int byteIdx = chan / 8;
	        UINT08 bitMask = 1 << (chan % 8);
		*(pData + byteIdx) &= ~bitMask;
	    }
        }
    }

    // caller should delete pData
}

void CSCDPIN96CardImp::getCumPinFail( csc::UINT32 &numByte, csc::UINT08 *& pData  )
{
    numByte = m_failChannelWidthInByte;
    const int numChan = 96;
    csc_rt::UINT vplist[numChan+1]; // the first element is the size
    csc_rt::UINT *failStatus = new csc_rt::UINT[numChan];
    csc_rt::UINT *failPtr;
    vplist[0] = numChan;
    
    UINT32 diagMapOffset = m_pVPM->getIO_DiagMapOffset();

    // read the pin fail counts from the hardware
    for (int i = 0; i < numChan; i++) {
        vplist[i+1] = i + diagMapOffset;
    }
    memset(failStatus, 0, sizeof(csc_rt::UINT)*numChan);
    // using fail counter instead of TG_FP_ACCU_FAIL due to match loop support
    if (m_pRT->tg_get_fcnt_reg(vplist, failStatus, R_TG_FP_FC_A) != OK){
    //if (m_pRT->tg_get_cr(vplist, failStatus) != OK){
        delete [] failStatus;
        CSCErrorHardwareFailureException e;
        e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getCumPinFail() - Error on reading from hardware.");
        THROW_FORMAT(e); 
    }

    pData = new csc::UINT08[numByte];
    memset( pData,  0, sizeof(UINT08)*numByte );

    // pack the return data bits
    failPtr = failStatus;
    csc::UINT08 *dataPtr = pData;
    for (int i = 0; i < numChan; i++, failPtr++) {

        // set the fail bit if the fail count is not filtered for this channel and the fail count is non-zero
        if (!(m_pinFailCountFilterSet[i / 32] & (1 << (i % 32)))) {
            if (*failPtr) { // fail
                *dataPtr = *dataPtr | ( 1 << (i % 8));
            }
        }
        if ((i % 8) == 7 && (i >= 7)) {
            dataPtr++;
        }
    }                
    delete [] failStatus;

    // caller should delete pData
}


void CSCDPIN96CardImp::getFailCycleCount(  std::vector<csc::CycleCount>& cycleList, csc::UINT32 depth )
{
    cycleList.clear();

    csc_rt::UINT histPg = RT_HIST_CCTR;
    csc_rt::UINT *datalistPG = new csc_rt::UINT[depth];  
    csc_rt::UINT *dataPtr;
    
    memset( datalistPG, 0, sizeof(csc_rt::UINT)*depth );

    if (m_pRT->hist_get_pg(OMNI0, histPg, 0, (depth-1), datalistPG) != OK){
        delete [] datalistPG;
        CSCErrorHardwareFailureException e;
        e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getFailCycleCount() - Error on reading from hardware.");
        THROW_FORMAT(e); 
    }
    dataPtr = datalistPG;
    for (unsigned int i = 0; i < depth; i++, dataPtr++) {
        // the hardware cycle count is 0 base
        cycleList.push_back(*dataPtr + 1);
    }

    delete [] datalistPG;

}

void CSCDPIN96CardImp::getFailPinAdd(std::vector<csc::VecMemAddr>& vMemAddr, csc::UINT32 depth )
{
    vMemAddr.clear();

    csc_rt::UINT histPg = RT_HIST_CCTR | RT_HIST_LVM_ADDR;
    csc_rt::UINT *datalistPG = new csc_rt::UINT[depth * 2];  
    csc_rt::UINT *dataPtr;
    std::vector<csc::UINT32> LVMAddrList;
    std::vector<csc::CycleCount> cycleList;
    csc::UINT32 addr;
    
    memset( datalistPG, 0, sizeof(csc_rt::UINT)*2*depth );

    if (m_pRT->hist_get_pg(OMNI0, histPg, 0, (depth-1), datalistPG) != OK){
        delete [] datalistPG ;
        CSCErrorHardwareFailureException e;
        e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getFailPinAdd() - Error on reading from hardware.");
        THROW_FORMAT(e); 
    }
    dataPtr = datalistPG;
    for (unsigned int i = 0; i < depth; i++, dataPtr++) {
        cycleList.push_back( *dataPtr ); 
    }
    for (unsigned int i = 0; i < depth; i++, dataPtr++) {
        //LVMAddrList.push_back( *dataPtr ); 
        addr = *dataPtr & VMEMADDR_MASK;
        vMemAddr.push_back(addr); 
    }
#if 0  // no LVM converstion to vector memory address
    for (int i = 0; i < depth; i++) {
        // look for the physical LVM address 
        // getLVMAddr(LVMAddrList[i], cycleList[i]);
        vMemAddr.push_back(LVMAddrList[i]); 
    }
#endif
    delete [] datalistPG ;
}

void CSCDPIN96CardImp::getFailPin(csc::UINT32 &numBytes, csc::UINT08 *&data, csc::UINT32 depth )
{
    csc_rt::UINT *dataPtr;
    const int numChan = 96;
    csc_rt::UINT vplist[numChan+1];
    csc_rt::UINT *datalistTG = new csc_rt::UINT[numChan*depth];  
    csc::UINT08 *dPtr;
    int idx;

    vplist[0] = numChan;
    UINT32 diagMapOffset = m_pVPM->getIO_DiagMapOffset();
    for (int i = 0; i < numChan; i++) {
        vplist[i+1] = i + diagMapOffset;
    }
    memset( datalistTG, 0, sizeof(csc_rt::UINT)*numChan*depth );

    if (m_pRT->hist_get_tg(vplist, 0, (depth-1), datalistTG) != OK){
        delete [] datalistTG;
        CSCErrorHardwareFailureException e;
        e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getFailPin() - Error on reading from hardware.");
        THROW_FORMAT(e); 
    }
    numBytes = m_failChannelWidthInByte;  
    data = new csc::UINT08[numBytes*depth]; 
    memset( data,  0, sizeof(UINT08)*numBytes*depth );

    dPtr = data;
    for (unsigned int i = 0; i < depth; i++) {
        for (int j = 0; j < numChan; j++) {
            dataPtr = datalistTG + j * depth + i;
            idx = j % 8;
            if ((j % 8) == 0 && (j >= 8)) {
                    dPtr++;
            }
            // compare the fail bit only on four edges
            // the bit 22
            if (*dataPtr & 0x400000) { 
                *dPtr = *dPtr | ( 1 << idx);
            }
        }
        dPtr++;
    }

    delete [] datalistTG;
    // caller should delete data
}

void CSCDPIN96CardImp::getFailInfo(csc::UINT32 depth, csc::UINT32 &numOfChan,
                                   bool *&failResult, CSCCompareState *&actual, 
                                   CSCCompareState *&expect,
                                   std::vector<CSC::DMD::CSCCompareState> &actualPerEdge1,
                                   std::vector<CSC::DMD::CSCCompareState> &actualPerEdge2,
                                   std::vector<CSC::DMD::CSCCompareState> &actualPerEdge3,
                                   std::vector<CSC::DMD::CSCCompareState> &actualPerEdge4,
                                   std::vector<CSC::DMD::CSCCompareState> &expectPerEdge1,
                                   std::vector<CSC::DMD::CSCCompareState> &expectPerEdge2,
                                   std::vector<CSC::DMD::CSCCompareState> &expectPerEdge3,
                                   std::vector<CSC::DMD::CSCCompareState> &expectPerEdge4)
{
    csc_rt::UINT *dataPtr;
    const int numChan = 96;
    numOfChan = numChan;
    csc_rt::UINT vplist[numChan+1];
    csc_rt::UINT *datalistTG = new csc_rt::UINT[numChan*depth];  
    bool *dPtr;
    CSCCompareState *actualPtr, *expPtr;
    //int idx;

    vplist[0] = numChan;
    UINT32 diagMapOffset = m_pVPM->getIO_DiagMapOffset();
    for (int i = 0; i < numChan; i++) {
        vplist[i+1] = i + diagMapOffset;
    }
    memset( datalistTG, 0, sizeof(csc_rt::UINT)*numChan*depth );

    if (m_pRT->hist_get_tg(vplist, 0, (depth-1), datalistTG) != OK){
        delete [] datalistTG;
        CSCErrorHardwareFailureException e;
        e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getFailInfo() - Error on reading from hardware.");
        THROW_FORMAT(e); 
    }
    failResult = new bool[depth*numChan ]; 
    memset( failResult,  0, sizeof(bool)*depth*numChan );
    actual = new CSCCompareState[depth*numChan ]; 
    memset( actual,  0, sizeof(CSCCompareState)*depth*numChan  );
    expect = new CSCCompareState[depth*numChan ]; 
    memset( expect,  0, sizeof(CSCCompareState)*depth*numChan  );

    dataPtr = datalistTG;
    dPtr = failResult;
    actualPtr = actual;
    expPtr = expect;

    csc::UINT32 state;
    for (unsigned int i = 0; i < depth; i++) {
        for (int j = 0; j < numChan; j++, actualPtr++, expPtr++, dPtr++)
        {
            dataPtr = datalistTG + j * depth + i;

            // compare the fail bit on all edges
            // the bit 22 for D, bit 16 for C, bit 10 for B, bit 4 for A
            if ((*dataPtr & 0x400000) || (*dataPtr & 0x010000) || (*dataPtr & 0x400) || (*dataPtr & 0x10)) {
                *dPtr = true;   // fail
            } else {
                *dPtr = false;  // pass
            }

            // if edge 4 and 3 both fail
            //if ((*dataPtr & 0x400000) && (*dataPtr & 0x010000)) {
            //    sprintf(errmsg, "%s%d", "fail found on both edge 3 and 4 from TG_HIST_RAM on  slot ", m_uiSlot);
            //    CSCErrorHardwareFailureException e("DPIN96VPM::getFailInfo() - fail on both edge 3 and 4 in TG_HIST_RAM.");
            //    e.setFormattedMessage(e.getFormat(), errmsg);
            //    THROW_FORMAT(e); 
            //}
            // if edge 4 fails
            if (*dataPtr & 0x400000) { 
                if (*dataPtr & 0x800000) { // check strobe on bit 23
                // get the Acutal compare state
                    state = ((*dataPtr & 0x300000) >> 20);
                    // the bit 20 (Hi-bit) and 21 (Lo-bit) for actual state
                    *actualPtr = getCmpState(state);
                // get the Expected compare state
                    state = ((*dataPtr & 0x0c0000) >> 18);
                    // the bit 18 and 19 for expected state
                    *expPtr = getCmpState(state);
                //09/11/2007 Hanna added this logic for window strobe, in case at 
                //the time of close windows, the expect is the same as the actual
                //the fail is still detected because of glitch inside the window
                if(*actualPtr == *expPtr){
                  //This will only happen if window detects a glitch but the state 
                  //is the same at the time of close window
                  //In this case, return the actual state as the invert of the expected
                  //state
                  *actualPtr = invertCmpState(*expPtr);
                }

              } else {
                *actualPtr = CMPSTATE_X;
                *expPtr = CMPSTATE_X;
              }
              actualPerEdge4.push_back(*actualPtr);
              expectPerEdge4.push_back(*expPtr);
            } else {
              actualPerEdge4.push_back(CMPSTATE_X);
              expectPerEdge4.push_back(CMPSTATE_X);
            }
            // if edge 3 fails
            if (*dataPtr & 0x10000) { 
                if (*dataPtr & 0x20000) { // check strobe on bit 17
                // get the Acutal compare state                            
                    state = ((*dataPtr & 0xc000) >> 14);
                    // the bit 14 (Hi-bit) and 15 (Lo-bit) for actual state
                    *actualPtr = getCmpState(state);
                    // get the Expected compare state
                    state = ((*dataPtr & 0x3000) >> 12);
                    // the bit 12 and 13 for expected state
                    *expPtr = getCmpState(state);
                //09/11/2007 Hanna added this logic for window strobe, in case at 
                //the time of close windows, the expect is the same as the actual
                //the fail is still detected because of glitch inside the window
                if(*actualPtr == *expPtr){
                  //This will only happen if window detects a glitch but the state 
                  //is the same at the time of close window
                  //In this case, return the actual state as the invert of the expected
                  //state
                  *actualPtr = invertCmpState(*expPtr);
                }
                } else { // no strobe
                    *actualPtr = CMPSTATE_X;
                    *expPtr = CMPSTATE_X;
                }
              actualPerEdge3.push_back(*actualPtr);
              expectPerEdge3.push_back(*expPtr);
            } else {
              actualPerEdge3.push_back(CMPSTATE_X);
              expectPerEdge3.push_back(CMPSTATE_X);
            }
            // if edge 2 fails 
            if (*dataPtr & 0x400) { 
               if (*dataPtr & 0x800) { // check strobe on bit 11
                    // get the Acutal compare state                            
                    state = ((*dataPtr & 0x300) >> 8);
                    // the bit 8 (Hi-bit) and 9 (Lo-bit) for actual state
                    *actualPtr = getCmpState(state);
                    // get the Expected compare state
                    state = ((*dataPtr & 0xc0) >> 6);
                    // the bit 6 and 7 for expected state
                    *expPtr = getCmpState(state);
                //09/11/2007 Hanna added this logic for window strobe, in case at 
                //the time of close windows, the expect is the same as the actual
                //the fail is still detected because of glitch inside the window
                if(*actualPtr == *expPtr){
                  //This will only happen if window detects a glitch but the state 
                  //is the same at the time of close window
                  //In this case, return the actual state as the invert of the expected
                  //state
                  *actualPtr = invertCmpState(*expPtr);
                }
              } else {
                *actualPtr = CMPSTATE_X;
                *expPtr = CMPSTATE_X;
              }                                    
              actualPerEdge2.push_back(*actualPtr);
              expectPerEdge2.push_back(*expPtr);
            } else {
              actualPerEdge2.push_back(CMPSTATE_X);
              expectPerEdge2.push_back(CMPSTATE_X);
            }
            // if edge 1 fails 
            if (*dataPtr & 0x10) { 
               if (*dataPtr & 0x20) { // check strobe on bit 5
                    // get the Acutal compare state                            
                    state = ((*dataPtr & 0xc) >> 2);
                    // the bit 2 (Hi-bit) and 3 (Lo-bit) for actual state
                    *actualPtr = getCmpState(state);
                // get the Expected compare state
                    state = ((*dataPtr & 0x3));
                    // the bit 0 and 1 for expected state
                    *expPtr = getCmpState(state);
                //09/11/2007 Hanna added this logic for window strobe, in case at 
                //the time of close windows, the expect is the same as the actual
                //the fail is still detected because of glitch inside the window
                if(*actualPtr == *expPtr){
                  //This will only happen if window detects a glitch but the state 
                  //is the same at the time of close window
                  //In this case, return the actual state as the invert of the expected
                  //state
                  *actualPtr = invertCmpState(*expPtr);
                }
              } else {
                *actualPtr = CMPSTATE_X;
                *expPtr = CMPSTATE_X;
              }                                    
              actualPerEdge1.push_back(*actualPtr);
              expectPerEdge1.push_back(*expPtr);
            } else {
              actualPerEdge1.push_back(CMPSTATE_X);
              expectPerEdge1.push_back(CMPSTATE_X);
            }     
        }
    }
    
    delete [] datalistTG;
    // caller should delete data
}

void CSCDPIN96CardImp::getFailInfoFromDCM( 
                                 csc::UINT32 depth, csc::UINT32 mc_num,
                                 bool *&failResult, CSCCompareState *&actual, 
                                 CSCCompareState *&expect, vector<CycleCount> &cycleList, 
                                 csc::UINT32 &actualDepth,
                                 csc::UINT32 &chanStart,
                                 csc::UINT32 &chanEnd)
{
#if 0
    // check if it is overflow
    UINT32 dcm_csr_status = m_pVecBlkTrnsp->get_vmc_dcm_csr(mc_num);
    if (dcm_csr_status & 0x800000) { // reached end or overflow
        CSCErrorInvalidRangeException e;
        csc::VecMemAddr vMemDepth = m_pVecBlkTrnsp->getVMemDepth();
        if (vMemDepth > (VM_32M)) {
            e.setFormattedMessage(e.getFormat(), "fail capture limit", "64M");
        }
        else if (vMemDepth > (VM_16M)) {
            e.setFormattedMessage(e.getFormat(), "fail capture limit", "32M");
        } else {
            e.setFormattedMessage(e.getFormat(), "fail capture limit", "16M");
        }
        THROW_FORMAT(e);
    }
#endif

    UINT32 *pTempData, *dataPtr;
    UINT32 dataCount, captureDepth, delta;
    bool onBoundary = true;

    chanStart = mc_num * (dpin96::IC_VPM_IO_CHAN_NUM/2);
    chanEnd = chanStart + (dpin96::IC_VPM_IO_CHAN_NUM/2) - 1;        

    // use store pointer because it may have mix of data capture and fail capture data
    // bturner: subtracted m_captureStoreAddr to support a non-zero starting address
    dataCount = m_pVecBlkTrnsp->getCaptureStorePtr( mc_num ) - m_captureStoreAddr;
    // hnalband: SPR163789 - If dataCount is equal to 0, then we should not continue. Just return.
    if(dataCount == 0)
    {
        return;
    }
    captureDepth = (depth < dataCount) ? depth : dataCount;

    if (getenv("DMD_NO_DMA") != 0) { // using direct register read which is slow, but no boundary issue

        pTempData = new UINT32[captureDepth * dpin96::VMC_CLC_CACHE_SIZE]; 

        CSCTRACER_TMRSTART( "Register Rread : readCapMem96Bits_vmc()" );
        m_pVecBlkTrnsp->readCapMem96Bits_vmc(m_captureStoreAddr, captureDepth * dpin96::VMC_CLC_CACHE_SIZE, mc_num, pTempData); 
        CSCTRACER_TMREND( "Register Rread : readCapMem96Bits_vmc()", "" );

    } else { // using DMA has boundary issue. 32 vector boundary

        delta = captureDepth % 32;
        if (delta != 0 ) { // not on 32 boundary
            captureDepth = captureDepth + 32 - delta;
            onBoundary = false;
        }
        pTempData = new UINT32[captureDepth * dpin96::VMC_CLC_CACHE_SIZE]; 
        // get all data for boundary issue
        CSCTRACER_TMRSTART( "DMA : run_DCM_96Bit_Xfer()" );
        run_DCM_96Bit_Xfer( m_captureStoreAddr, captureDepth, pTempData, mc_num, 0 );                                                               
        CSCTRACER_TMREND( "DMA : run_DCM_96Bit_Xfer()", "" );
    }

    if (!onBoundary) { // DMA access not on boundary
        // restore the capture depth 
        captureDepth = captureDepth - (32 - delta);    
    }

    csc::UINT32 numChan = (dpin96::IC_VPM_IO_CHAN_NUM/2);
    csc::UINT32 size = captureDepth * numChan;

    failResult = new bool[size]; 
    memset( failResult,  0, sizeof(bool)*size );

    actual = new CSCCompareState[size]; 
    memset( actual, 0, sizeof(CSCCompareState)*size  );

    expect = new CSCCompareState[size]; 
    memset( expect, 0, sizeof(CSCCompareState)*size  );

    bool *perPinPtr;

    dataPtr = pTempData;                                                       
    perPinPtr = failResult;
    CSCCompareState *actPtr = actual;
    CSCCompareState *expPtr = expect;              

    csc::UINT64 failPins, perPin, failTag = 0; 
    csc::UINT64 context;
    csc::UINT64 tag, offset;
    csc::UINT64 one = 0x1;
    actualDepth = 0;
    CSCDCMAttr attr = getCaptureAttribute();

    for (unsigned int i = 0; i < captureDepth; i++) {                         

        dataPtr = pTempData + ( i * dpin96::VMC_CLC_CACHE_SIZE);

        if (attr == DCM_ATTR_TAG_CYC) {
        failTag = *(dataPtr + 2) & 0x1;
        } else if (attr == DCM_ATTR_CYC) {
            failTag = (*(dataPtr + 2) >> 26 ) & 0x1;
        }
        if (failTag) {

            actualDepth++;

            failPins = *(dataPtr + 1) & 0xFFFF;
            failPins = (failPins  << 32) | (*dataPtr & 0xFFFFFFFF);

            // FIXME context bits are not finalized yet
            if (attr == DCM_ATTR_CYC) {
                context = *(dataPtr + 1) >> 16 & 0xFFFF;
                context = ((*(dataPtr + 2) & 0xFFFF) << 16) | context;
                context = context;  
            } else { // tag + offset
                offset = ((*(dataPtr + 2) & 0x3FFFFFFC) >> 2) + 1;  // tag offset is 0 based, so we need to plus 1 
            tag = (*(dataPtr + 1) >> 16 ) & 0xFFFF; 
            context = (tag << 28) | offset;
            }
            cycleList.push_back(context);

            for (csc::UINT32 j = 0; j < numChan; j++, perPinPtr++, actPtr++, expPtr++)
            {
                perPin = failPins & (one << j);
                if (perPin) {
                    *perPinPtr = true;
                } else {
                    *perPinPtr = false;
                }
                *expPtr = CSC::DMD::CMPSTATE_UNKNOWN;
                *actPtr = CSC::DMD::CMPSTATE_UNKNOWN;
            }
        }
    }

    delete [] pTempData;

}

void CSCDPIN96CardImp::getFailInfoFromDCM( 
                                 csc::UINT32 depth, csc::UINT32 mc_num,
                                 bool *&failResult, CSCCompareState *&actual, 
                                 CSCCompareState *&expect, vector<CycleCount> &cycleList, 
                                 vector<VecMemAddr> &addrList, csc::UINT32 &actualDepth,
                                 csc::UINT32 &chanStart,
                                 csc::UINT32 &chanEnd)
{
    UINT32 *pTempData, *dataPtr;
    UINT32 dataCount, captureDepth, delta;
    bool onBoundary = true;

    chanStart = mc_num * (dpin96::IC_VPM_IO_CHAN_NUM/2);
    chanEnd = chanStart + (dpin96::IC_VPM_IO_CHAN_NUM/2) - 1;        

    // use store pointer because it may have mix of data capture and fail capture data
    // bturner: subtracted m_captureStoreAddr to support a non-zero starting address
    dataCount = m_pVecBlkTrnsp->getCaptureStorePtr( mc_num ) - m_captureStoreAddr;
    // hnalband: SPR163789 - If dataCount is equal to 0, then we should not continue. Just return.
    if(dataCount == 0)
    {
        return;
    }
    captureDepth = (depth < dataCount) ? depth : dataCount;

    if (getenv("DMD_NO_DMA") != 0) { // using direct register read which is slow, but no boundary issue

        pTempData = new UINT32[captureDepth * dpin96::VMC_CLC_CACHE_SIZE]; 

        CSCTRACER_TMRSTART( "Register Rread : readCapMem96Bits_vmc()" );
        m_pVecBlkTrnsp->readCapMem96Bits_vmc(m_captureStoreAddr, captureDepth * dpin96::VMC_CLC_CACHE_SIZE, mc_num, pTempData); 
        CSCTRACER_TMREND( "Register Rread : readCapMem96Bits_vmc()", "" );

    } else { // using DMA has boundary issue. 32 vector boundary

        delta = captureDepth % 32;
        if (delta != 0 ) { // not on 32 boundary
            captureDepth = captureDepth + 32 - delta;
            onBoundary = false;
        }
        pTempData = new UINT32[captureDepth * dpin96::VMC_CLC_CACHE_SIZE]; 
        // get all data for boundary issue
        CSCTRACER_TMRSTART( "DMA : run_DCM_96Bit_Xfer()" );
        run_DCM_96Bit_Xfer( m_captureStoreAddr, captureDepth, pTempData, mc_num, 0 );                                                               
        CSCTRACER_TMREND( "DMA : run_DCM_96Bit_Xfer()", "" );
    }

    if (!onBoundary) { // DMA access not on boundary
        // restore the capture depth 
        captureDepth = captureDepth - (32 - delta);    
    }

    csc::UINT32 numChan = (dpin96::IC_VPM_IO_CHAN_NUM/2);
    csc::UINT32 size = captureDepth * numChan;

    failResult = new bool[size]; 
    memset( failResult,  0, sizeof(bool)*size );

    actual = new CSCCompareState[size]; 
    memset( actual, 0, sizeof(CSCCompareState)*size  );

    expect = new CSCCompareState[size]; 
    memset( expect, 0, sizeof(CSCCompareState)*size  );

    bool *perPinPtr;

    dataPtr = pTempData;                                                       
    perPinPtr = failResult;
    CSCCompareState *actPtr = actual;
    CSCCompareState *expPtr = expect;              

    csc::UINT64 failPins, perPin, failTag = 0; 
    csc::UINT64 context;
    csc::UINT64 tag, offset;
    csc::UINT64 one = 0x1;
    csc::VecMemAddr vectorAddr;
    csc::UINT64 cycle;
    csc::UINT32 lastCycle = 0;
    csc::UINT32 cycleOffset = 0;
    int recordType;
    actualDepth = 0;
    CSCDCMAttr attr = getCaptureAttribute();

    for (unsigned int i = 0; i < captureDepth; i++) {                         

        dataPtr = pTempData + ( i * dpin96::VMC_CLC_CACHE_SIZE);

	failTag = 0;
        if (attr == DCM_ATTR_TAG_CYC) {
            failTag = *(dataPtr + 2) & 0x1;
        } else if (attr == DCM_ATTR_CYC) {
            failTag = (*(dataPtr + 2) >> 26 ) & 0x1;
        } else if (attr == DCM_ATTR_VEC_CYC) {
	    recordType = (*(dataPtr + 2) >> 28) & 0xf;
	    if (recordType == 0xa) {
		failTag = (*(dataPtr + 1) >> 30) & 0x1;
	    } else if (recordType == 0xb) {
		failTag = (*(dataPtr + 2) >> 26) & 0x1;
	    }
	}

        if (failTag) {

            actualDepth++;

            failPins = *(dataPtr + 1) & 0xFFFF;
            failPins = (failPins  << 32) | (*dataPtr & 0xFFFFFFFF);

            if (attr == DCM_ATTR_CYC) {
                cycle = ((*(dataPtr + 2) & 0xFFFF) << 16) | (*(dataPtr + 1) >> 16 & 0xFFFF);
		cycleList.push_back(cycle);
            } else if (attr == DCM_ATTR_TAG_CYC) { // tag + offset
                offset = ((*(dataPtr + 2) & 0x3FFFFFFC) >> 2) + 1;  // tag offset is 0 based, so we need to plus 1 
                tag = (*(dataPtr + 1) >> 16 ) & 0xFFFF; 
                context = (tag << 28) | offset;
		cycleList.push_back(context);
            } else if (attr == DCM_ATTR_VEC_CYC) {
		recordType = (*(dataPtr + 2) >> 28) & 0xf;
		if (recordType == 0xa) {
		    cycle = ((*(dataPtr + 1) >> 16) & 0x3fff);
		    cycle += cycleOffset;
		    if (cycle < lastCycle) {	// special case where cycle field wraps and goes from a big number
		        cycle += 0x4000;	//   to a small number without an intervening 0xb record.  This
			cycleOffset += 0x4000;	//   can happen if logged cycle numbers are contiguous without time
		    }				//   to insert the intervening 0xb record.
		    lastCycle = cycle;
		    cycleList.push_back(cycle);
		    vectorAddr = *(dataPtr + 2) & 0x0fffffff;
		    addrList.push_back(vectorAddr);
		} else if (recordType == 0xb) {
		    cycleOffset = ((*(dataPtr + 2) & 0xFFFF) << 16) | (*(dataPtr + 1) >> 16 & 0xFFFF);
		    cycleOffset &= 0xFFFFC000;  // the lower 14 bits are picked up from the 0xa record type
		    // For case where there is only one single failure to process
		    // This resolved SPR150170
		    if (i == (captureDepth-1)) {
		        ++captureDepth;
		        --actualDepth;
		    }
		    continue;	// done with this record type
		}
	    }

            for (csc::UINT32 j = 0; j < numChan; j++, perPinPtr++, actPtr++, expPtr++)
            {
                perPin = failPins & (one << j);
                if (perPin) {
                    *perPinPtr = true;
		} else {
                    *perPinPtr = false;
                }
                *expPtr = CSC::DMD::CMPSTATE_UNKNOWN;
                *actPtr = CSC::DMD::CMPSTATE_UNKNOWN;
            }
        }
    }

    delete [] pTempData;

}
void CSCDPIN96CardImp::getCapInfoFromDCM( csc::UINT32 depth,
                                 map<int, VecMemAddr> &cycAddrMap,
                                 set<pair<UINT32, UINT32> > &tsetFset,
                                 map< VecMemAddr, csc::UINT32 > &vmemPeriod
                                 )
{
    // Flush data from cashe to DCM if the data size is less than 64 vectors
    m_pVecBlkTrnsp->flush_now_capture_store_cache();

    UINT32 *pTempData, *dataPtr;
    UINT32 dataCount, captureDepth, delta;
    bool onBoundary = true;
// MC 0   - get Cycle.
    int mc_num = 0;
    dataCount = m_pVecBlkTrnsp->getCaptureStorePtr( mc_num ) - m_captureStoreAddr;
    // hnalband: SPR163789 - If dataCount is equal to 0, then we should not continue. Just return.
    if(dataCount == 0)
    {
        return;
    }
    captureDepth = (depth < dataCount) ? depth : dataCount;

    if (getenv("DMD_NO_DMA") != 0) { // using direct register read which is slow, but no boundary issue

        pTempData = new UINT32[captureDepth * dpin96::VMC_CLC_CACHE_SIZE];

        CSCTRACER_TMRSTART( "Register Rread : readCapMem96Bits_vmc()" );
        m_pVecBlkTrnsp->readCapMem96Bits_vmc(m_captureStoreAddr, captureDepth * dpin96::VMC_CLC_CACHE_SIZE, mc_num, pTempData);
        CSCTRACER_TMREND( "Register Rread : readCapMem96Bits_vmc()", "" );

    } else { // using DMA has boundary issue. 32 vector boundary
        delta = captureDepth % 32;
        if (delta != 0 ) { // not on 32 boundary
            captureDepth = captureDepth + 32 - delta;
            onBoundary = false;
        }
        pTempData = new UINT32[captureDepth * dpin96::VMC_CLC_CACHE_SIZE];
        // get all data for boundary issue
        CSCTRACER_TMRSTART( "DMA : run_DCM_96Bit_Xfer()" );
        run_DCM_96Bit_Xfer( m_captureStoreAddr, captureDepth, pTempData, mc_num, 0 ); 
        CSCTRACER_TMREND( "DMA : run_DCM_96Bit_Xfer()", "" );
    }

    if (!onBoundary) { // DMA access not on boundary
        // restore the capture depth
        captureDepth = captureDepth - (32 - delta);
    }
    dataPtr = pTempData;

    csc::UINT64 tag, offset;
    CSCDCMAttr attr = getCaptureAttribute(1);
    csc::UINT64 startCycle/*, stopCycle*/;

    dataPtr = pTempData ;

    if (attr == DCM_ATTR_CYC) {
        startCycle = ((*(dataPtr + 2) & 0xFFFF) << 16) | (*(dataPtr + 1) >> 16 & 0xFFFF);
    } else if (attr == DCM_ATTR_TAG_CYC) { // tag + offset
        offset = ((*(dataPtr + 2) & 0x3FFFFFFC) >> 2) + 1;  // tag offset is 0 based, so we need to plus 1
        tag = (*(dataPtr + 1) >> 16 ) & 0xFFFF;
        startCycle = (tag << 28) | offset;
    }
    dataPtr = pTempData + ((captureDepth -1 )  * dpin96::VMC_CLC_CACHE_SIZE);
    if (attr == DCM_ATTR_CYC) {
        //stopCycle = ((*(dataPtr + 2) & 0xFFFF) << 16) | (*(dataPtr + 1) >> 16 & 0xFFFF);
    } else if (attr == DCM_ATTR_TAG_CYC) { // tag + offset
        offset = ((*(dataPtr + 2) & 0x3FFFFFFC) >> 2) + 1;  // tag offset is 0 based, so we need to plus 1
        tag = (*(dataPtr + 1) >> 16 ) & 0xFFFF;
        //stopCycle = (tag << 28) | offset;
    }
        
    // MC 1 - get vmem addr and tset/fset.
    mc_num = 1;
    attr = getCaptureAttribute(2);
    dataCount = m_pVecBlkTrnsp->getCaptureStorePtr( mc_num ) - m_captureStoreAddr;
    // hnalband: SPR163789 - If dataCount is equal to 0, then we should not continue. Just return.
    if(dataCount == 0)
    {
        return;
    }
    captureDepth = (depth < dataCount) ? depth : dataCount;

    if (getenv("DMD_NO_DMA") != 0) { // using direct register read which is slow, but no boundary issue

        pTempData = new UINT32[captureDepth * dpin96::VMC_CLC_CACHE_SIZE];

        CSCTRACER_TMRSTART( "Register Rread : readCapMem96Bits_vmc()" );
        m_pVecBlkTrnsp->readCapMem96Bits_vmc(m_captureStoreAddr, captureDepth * dpin96::VMC_CLC_CACHE_SIZE, mc_num, pTempData);
        CSCTRACER_TMREND( "Register Rread : readCapMem96Bits_vmc()", "" );

    } else { // using DMA has boundary issue. 32 vector boundary
        delta = captureDepth % 32;
        if (delta != 0 ) { // not on 32 boundary
            captureDepth = captureDepth + 32 - delta;
            onBoundary = false;
        }
        pTempData = new UINT32[captureDepth * dpin96::VMC_CLC_CACHE_SIZE];
        // get all data for boundary issue
        CSCTRACER_TMRSTART( "DMA : run_DCM_96Bit_Xfer()" );
        run_DCM_96Bit_Xfer( m_captureStoreAddr, captureDepth, pTempData, mc_num, 0 );
        CSCTRACER_TMREND( "DMA : run_DCM_96Bit_Xfer()", "" );
    }

    if (!onBoundary) { // DMA access not on boundary
        // restore the capture depth
        captureDepth = captureDepth - (32 - delta);
    }
    dataPtr = pTempData;
    csc::VecMemAddr vmem;
  //  int cycIdx;
    double periodResolution =  m_pTG->getTGResolution();
    set<csc::UINT32> tmpTsetFset;

    for (unsigned int i = 0, cycIdx = startCycle ; i < captureDepth; i++, cycIdx++) {

        dataPtr = pTempData + ( i * dpin96::VMC_CLC_CACHE_SIZE);

        if (attr == DCM_ATTR_VEC) {
            vmem = ((*(dataPtr + 2) >> 2 ) & 0x0FFFFFFF ) ;
            csc::UINT32 tset = ((*(dataPtr + 1) >> 24 ) & 0xFF) ;
            csc::UINT32 fset = ((*(dataPtr + 1) >> 16 ) & 0xFF) ;
            cycAddrMap.insert(make_pair(cycIdx, vmem));
            csc::UINT32 setData = ((tset << 8 ) & 0xFF00) | fset;
            tmpTsetFset.insert(setData);
            
            csc::PeriodValue period_db;
            getPeriodHiRes( (int)tset, period_db);
            UINT32 periodVal = (UINT32) (period_db / periodResolution + 0.5);
            vmemPeriod.insert(make_pair(vmem, periodVal));
        }
    }    
    set<csc::UINT32>::iterator pos;
    for ( pos = tmpTsetFset.begin(); pos != tmpTsetFset.end(); ++pos) {
        csc::UINT32 fset = (*pos) & 0xFF;
        csc::UINT32 tset = ((*pos)>>8) & 0xFF;
        tsetFset.insert(make_pair(tset, fset));
    }

    delete [] pTempData;
}
#if 0
void CSCDPIN96CardImp::getCycAddrInfoFromDCM( 
                                 csc::UINT32 depth, 
                                 csc::UINT32 mc_num,
                                 vector<CycleCount> &cycleList, 
                                 vector<VecMemAddr> &addrList
                                 )
{
    // Flush data from cashe to DCM if the data size is less than 64 vectors 
    m_pVecBlkTrnsp->flush_now_capture_store_cache();

    UINT32 *pTempData, *dataPtr;
    UINT32 dataCount, captureDepth, delta;
    bool onBoundary = true;

    // use store pointer because it may have mix of data capture and fail capture data
    // bturner: subtracted m_captureStoreAddr to support a non-zero starting address
    dataCount = m_pVecBlkTrnsp->getCaptureStorePtr( mc_num ) - m_captureStoreAddr;
    captureDepth = (depth < dataCount) ? depth : dataCount;

    if (getenv("DMD_NO_DMA") != 0) { // using direct register read which is slow, but no boundary issue

        pTempData = new UINT32[captureDepth * dpin96::VMC_CLC_CACHE_SIZE]; 

        CSCTRACER_TMRSTART( "Register Rread : readCapMem96Bits_vmc()" );
        m_pVecBlkTrnsp->readCapMem96Bits_vmc(m_captureStoreAddr, captureDepth * dpin96::VMC_CLC_CACHE_SIZE, mc_num, pTempData); 
        CSCTRACER_TMREND( "Register Rread : readCapMem96Bits_vmc()", "" );

    } else { // using DMA has boundary issue. 32 vector boundary

        delta = captureDepth % 32;
        if (delta != 0 ) { // not on 32 boundary
            captureDepth = captureDepth + 32 - delta;
            onBoundary = false;
        }
        pTempData = new UINT32[captureDepth * dpin96::VMC_CLC_CACHE_SIZE]; 
        // get all data for boundary issue
        CSCTRACER_TMRSTART( "DMA : run_DCM_96Bit_Xfer()" );
        run_DCM_96Bit_Xfer( m_captureStoreAddr, captureDepth, pTempData, mc_num, 0 );                                                               
        CSCTRACER_TMREND( "DMA : run_DCM_96Bit_Xfer()", "" );
    }

    if (!onBoundary) { // DMA access not on boundary
        // restore the capture depth 
        captureDepth = captureDepth - (32 - delta);    
    }

    dataPtr = pTempData;                                                       

    csc::UINT64 context;
    csc::UINT64 tag, offset;
    csc::VecMemAddr vectorAddr;
    csc::UINT64 cycle;
    csc::UINT32 cycleOffset = 0;
    int recordType;
    int lastType = 0;
    CSCDCMAttr attr = getCaptureAttribute();

    for (unsigned int i = 0; i < captureDepth; i++) {                         

        dataPtr = pTempData + ( i * dpin96::VMC_CLC_CACHE_SIZE);

        if (attr == DCM_ATTR_CYC) {
            cycle = ((*(dataPtr + 2) & 0xFFFF) << 16) | (*(dataPtr + 1) >> 16 & 0xFFFF);
	    cycleList.push_back(cycle);
        } else if (attr == DCM_ATTR_TAG_CYC) { // tag + offset
            offset = ((*(dataPtr + 2) & 0x3FFFFFFC) >> 2) + 1;  // tag offset is 0 based, so we need to plus 1 
            tag = (*(dataPtr + 1) >> 16 ) & 0xFFFF; 
            context = (tag << 28) | offset;
            cycleList.push_back(context);
        } else if (attr == DCM_ATTR_VEC_CYC) {
	    recordType = (*(dataPtr + 2) >> 28) & 0xf;
	    if (recordType == 0xa) {
	        cycle = ((*(dataPtr + 1) >> 16) & 0x3fff);
	        if (cycle == 0 && lastType == 0xa) {
	            cycleOffset += 0x4000;    // counter rolled over; increment cycleOffset
	        }
		cycleList.push_back(cycle + cycleOffset);
		vectorAddr = *(dataPtr + 2) & 0x0fffffff;
		addrList.push_back(vectorAddr);
		lastType = recordType;
	    } else if (recordType == 0xb) {
	        cycleOffset = ((*(dataPtr + 2) & 0xFFFF) << 16) | (*(dataPtr + 1) >> 16 & 0xFFFF);
	        lastType = recordType;
	        continue;	// done with this record type
	    }
        }
    }

    delete [] pTempData;

}
#endif


CSCCompareState CSCDPIN96CardImp::getCmpState(csc::UINT32 state)
{
                    switch (state) {
    case 0:
        return CMPSTATE_L;
                    case 1:
        return CMPSTATE_V;
                    case 2:
        return CMPSTATE_Z;
    case 3:
        return CMPSTATE_H;
    default: // it is impossible to get here
        CSCErrorHardwareFailureException e("DPIN96CardImp::getCmpState() - programming error.");
        e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getCmpState() - programming error.");
                        THROW_FORMAT(e); 
    }
}

CSCCompareState 
CSCDPIN96CardImp::invertCmpState(CSCCompareState state){
  switch(state){
  case CMPSTATE_L:
    return CMPSTATE_H;
  case CMPSTATE_H:
    return CMPSTATE_L;
  case CMPSTATE_Z:
    return CMPSTATE_V;
  case CMPSTATE_V:
    return CMPSTATE_Z;
  default:
    CSCErrorHardwareFailureException e("DPIN96CardImp::invertCmpState() - programming error.");
    e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::invertCmpState() - programming error.");
    THROW_FORMAT(e); 
  }  
}


bool  CSCDPIN96CardImp::getFailNumCounter( csc::UINT32 &failNum)
{

    int depth = 64; //history ram depth
    //csc_rt::UINT histPg = RT_HIST_LVM_CCTR;
    // Due to APG supprot, we use RT_HIST_CCTR instead of RT_HIST_LVM_CCTR
    csc_rt::UINT histPg = RT_HIST_CCTR;
    csc_rt::UINT *datalistPG = new csc_rt::UINT[depth];  
    csc_rt::UINT *dataPtr;
    
    failNum = 1; 
    memset( datalistPG, 0, sizeof(csc_rt::UINT)*depth );

    if (m_pRT->hist_get_pg(OMNI0, histPg, 0, (depth-1), datalistPG) != OK){
        delete [] datalistPG;
        CSCErrorHardwareFailureException e;
        e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getFailCycleCount() - Error on reading from hardware.");
        THROW_FORMAT(e); 
    }
    dataPtr = datalistPG;
    dataPtr++;
    for (int i = 1; i < depth; i++, dataPtr++) {
        if (*dataPtr == 0) {
            failNum = i;
            break;
        }
    }
    if (failNum == 0) {
        failNum = depth-1;
    }
    delete [] datalistPG;
    return true;
}

 
bool CSCDPIN96CardImp::getDriverStatus (csc::UINT32 pinNum, CSCDriverStatus &drStatus)
{
    bool status = true;
    CSCDriverStatus tmpStatus;

    status = m_pPate->getDriverStatus(pinNum, tmpStatus);
    if(status != true) {
        return false;
    }

    drStatus = tmpStatus;

    return true;
}

bool CSCDPIN96CardImp::getVClampStatus (csc::UINT32 pinNum, CSCVClampStatus &vcStatus)
{
    bool status = true;
    CSCVClampStatus tmpStatus;

    status = m_pPate->getVClampStatus(pinNum, tmpStatus);
    if(status != true) {
        return false;
    }

    vcStatus = tmpStatus;

    return true;
}

bool CSCDPIN96CardImp::getPPmuStatus (csc::UINT32 pinNum, CSCPinPMUStatus& ppmuStatus)
{
    bool status = true;
    CSCPinPMUStatus tmpStatus;

    status = m_pPate->getPPmuStatus(pinNum, tmpStatus);
    if(status != true) {
        return false;
    }

    ppmuStatus = tmpStatus;

    return true;
}

bool CSCDPIN96CardImp::getPPmuConnectStatus (csc::UINT32 pinNum, CSCConnectStatus &conStatus)
{
    bool status = true;
    CSCConnectStatus tmpStatus;

    status = m_pPate->getPPmuConnectStatus(pinNum, tmpStatus);
    if(status != true) {
        return false;
    }

    conStatus = tmpStatus;

    return true;
}

bool CSCDPIN96CardImp::loadPateDataByPin(csc::UINT32 pinNum, csc::UINT32 pateOffset, csc::UINT32 pateData)
{
    bool status = true;
        
    status = m_pPate->loadPateDataByPin(pinNum, pateOffset, pateData);                     
    if(status != true) {
        return false;
    }

    return true;
}


bool CSCDPIN96CardImp::loadPateDataByBrdAll(csc::UINT32 pateOffset, csc::UINT32 pateData)
{
    bool status = true;
        
    status = m_pPate->loadPateDataByBrdAll(pateOffset, pateData);                     
    if(status != true) {
        return false;
    }

    return true;
}

bool CSCDPIN96CardImp::getPateDataFromHWByPin(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT16 &pateData)
{
    bool status = true;
    csc::UINT16 data = 0;
        
    status = m_pPate->getPateDataFromHWByPin(pinNum, pateAddr, data);                     
    if(status != true) {
        return false;
    }

    pateData = data;
    return true;
}


void CSCDPIN96CardImp::loadInit()
{
  const csc::UINT32 IDLETFSET = 255;

    disableIC_URAM_Init();
  

    if( d96BrdSpecSetup() == false ) {
        //return false;
    }

    if ( initPateZeroVolt() == false) {
        //return false;
    }

    if ( setAllPinTriState() == false ) {
        //return false;
    }

    if ( initADC() == false ) {
        //return false;
    }

    if( m_bOneChannel ){

        disableComparator( dpin96::SIG_SysAll );

    } else {
    
        UINT32 brdAll = m_pVPM->getBoardAllWithUtil();
        disableComparator( brdAll );
    }

    // set up for history RAM
    // CR 26826 for current development. We need put this code back
    //setHistCapFailMode();
    //  arm the sequencer
    //  arm();
    //setCaptureMode(CAPTURE_FAILS);
    setCaptureMode(CAPTURE_TAGGED_AND_FAILS);

    // CR 101228 - To make load init the same as eot condition
    //initPateStatus();
    eotPate();

    //forcePipeShutdown
    m_pVecBlkTrnsp->forcePipeShutdown();

    clearQualifySite();

    tmsInit();
    
    reset_GSF_collector();

    setCaptureStorePtr( 0 );
    writePageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL,0x1B0000);
    //load VLC
    //We can't load it directly, since the m_idleBuf contains signal based info

    m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_ENABLE_STOP_VECTOR );
    
    //UINT32 tmpWord = 0xFFFF0000; //cross reference value
    UINT32 tmpWord = 0x00000000; //cross reference value

    //hcai 6/18/07 Fix idle tset fset value
    //tmpWord = tmpWord | (CSCDPIN96PVB::getTSet(m_idleBuf) & 0xFF);   //Store TSET in FSET  field (firmware bug)
    //tmpWord = tmpWord | ((CSCDPIN96PVB::getFSet(m_idleBuf) & 0xFF) << 8);//Store FSET in TSET  field (firmware bug)
    tmpWord = tmpWord | (IDLETFSET & 0xFF);   //Store TSET in FSET  field (firmware bug)
    tmpWord = tmpWord | (IDLETFSET << 8);//Store FSET in TSET  field (firmware bug)

    writePageDPIN96Reg(dpin96::Page_MemCtrl_All, dpin96::VMC_VLC_STOP_VECTOR_0 , tmpWord);
    tmpWord = 0; // parameter field
    writePageDPIN96Reg(dpin96::Page_MemCtrl_All, dpin96::VMC_VLC_STOP_VECTOR_1 , tmpWord);
    tmpWord = 0x4; //opcode, setup bits like STV, ignore fail ets. Only ignore fail is set
    writePageDPIN96Reg(dpin96::Page_MemCtrl_All, dpin96::VMC_VLC_STOP_VECTOR_2 , tmpWord);
    //tmpWord = 0;
    //writePageDPIN96Reg(dpin96::Page_MemCtrl_All, dpin96::VMC_VLC_STOP_VECTOR_3 , tmpWord);
    //writePageDPIN96Reg(dpin96::Page_MemCtrl_All, dpin96::VMC_VLC_STOP_VECTOR_4 , tmpWord);
    //writePageDPIN96Reg(dpin96::Page_MemCtrl_All, dpin96::VMC_VLC_STOP_VECTOR_5 , tmpWord);
    //writePageDPIN96Reg(dpin96::Page_MemCtrl_All, dpin96::VMC_VLC_STOP_VECTOR_6 , tmpWord);

    m_pVecBlkTrnsp->set_PVC_RUN_Base( 0x0 );

	//CR120059 - Correct issue of 'exec layer' directly calls 'service layer' issue on CSC00119825
	//the calvalue for the ppmu will be loaded, the cal value of the mid range will not be loaded to the channels
	setApplyCalWithPpmuRangeChange(true, false);

    CSCTHConfigMap *pConfigMap= CSCTHConfigMap::getInstance();
    if( pConfigMap->get_THConfigMode()== csc::keOnline ) {
	    updatePpmuPathResistance(true);
    } else {
	    updatePpmuPathResistance(false);
    }

    // DCM init
    dcmInit();
    selectCaptureAttribute(CSC::DMD::DCM_ATTR_CYC);

}

void CSCDPIN96CardImp::updatePpmuPathResistance(bool hwAccess)
{
    UINT32 chan_num = 0;
    if( hwAccess ) {
        for( chan_num =0; chan_num < dpin96::IC_VPM_IO_CHAN_NUM ; chan_num++ ) {
            m_dPPMUPathResistance[chan_num] = (double)(m_nvm->getPerChnlPathResistance(chan_num));
            m_bPPMUPathMask[chan_num]       = false; 
        }
    } else {
        for( chan_num =0; chan_num < dpin96::IC_VPM_IO_CHAN_NUM ; chan_num++ ) {
            m_dPPMUPathResistance[chan_num] = 0.0; 
            m_bPPMUPathMask[ chan_num]      = false; 
        }
    }
}

void CSCDPIN96CardImp::loadFixtureCal ( PerInstrumentFixtureCalMap& perInstrumentFixtureCal, bool measTDR)
{
    DPIN96FixtureCalLoader fixtureCalLoader( &m_instInfo );

    CSC::DMD::VenusDieId venusDieId = getVenusType( 0 );
    unsigned int virtualChnlStart = m_pVPM->getIO_DiagMapOffset( );

    // Check Tincident skew correction over write env flag.
    static bool envCheck = true;
    if (envCheck){
        if (getenv("DMD_DISABLE_TINCIDENT_SKEW_CORRECTION") != NULL){
            cout << "DMD_DISABLE_TINCIDENT_SKEW_CORRECTION is set." << endl;
            m_incidentCorrection = false;
        }
        envCheck = false;
    }

    if (m_acTempCompCal)  //Are we running AC temperature compensation?
       fixtureCalLoader.setAcTempCompCal();  //Set flag in loader
  
    if (measTDR)
       fixtureCalLoader.setTdrMeasFlag();  //Set flag in loader


    fixtureCalLoader.loadFixtureCal ( perInstrumentFixtureCal, virtualChnlStart,
				      m_nvm, venusDieId, m_incidentCorrection,
                                      m_interslotCorrection);

    //Make sure we reset local AC temperature compensation cal flag
    //in this class as well as the one in the fixture cal loader
    resetAcTempCompCal();
    fixtureCalLoader.resetAcTempCompCal();
}

#ifdef STUB
void CSCDPIN96CardImp::loadCompFixtureCal 
    ( PerInstrumentFixtureCalMap& perInstrumentFixtureCal,
        PerInstrumentComparatorCalMap& perInstrumentComparatorCal )
{
    loadFixtureCal (perInstrumentFixtureCal);
}
#endif

void CSCDPIN96CardImp::loadAcCal()
{
  double calValues[dpin96::NUM_OF_CHNLS_PER_BRD] = {0.0};
  PerInstrumentFixtureCalMap perInstrumentFixtureCal;

  for (unsigned int chnl = 0 ; chnl < dpin96::IC_VPM_IO_CHAN_NUM; ++chnl) {
    perInstrumentFixtureCal.insert(PerInstrumentFixtureCalMap::value_type(chnl, &(calValues[chnl])));
  }

  loadFixtureCal(perInstrumentFixtureCal);

}

void CSCDPIN96CardImp::loadAcCal(CSCDpin96CompCalMode mode)
{
  double calValues[dpin96::NUM_OF_CHNLS_PER_BRD] = {0.0};
  PerInstrumentFixtureCalMap fixMap;
  PerInstrumentComparatorCalMap modeMap;

  for (unsigned int chnl = 0 ; chnl < dpin96::IC_VPM_IO_CHAN_NUM; ++chnl) {
    fixMap.insert(PerInstrumentFixtureCalMap::value_type(chnl, &(calValues[chnl])));
    modeMap[chnl] = mode;
  }
  loadCompFixtureCal(fixMap, modeMap);
}

void CSCDPIN96CardImp::measurePathLengths(PerInstrumentFixtureCalMap &pathLengths, double vih, double vil)
{
  // inspired from CSCFixtureCal::measurePathLengths()
  int const numChannels = pathLengths.size();
  DPIN96FixtureCalLoader fixtureCalLoader( &m_instInfo );

  // create channel list: channels[0] is the size, channels[n] are channel numbers ([0 to 95] + boardOffset * 96)
  csc::UINT32 channels[numChannels + 1];
  channels[0] = numChannels;
  csc::UINT32 const chanOffset = m_uiBrdOffSet * dpin96::NUM_OF_CHNLS_PER_BRD;
  int idx = 1;
  PerInstrumentFixtureCalMap::iterator iItr(pathLengths.begin());
  PerInstrumentFixtureCalMap::iterator const iEnd(pathLengths.end());
  for (; iItr!= iEnd; ++iItr, ++idx)
    channels[idx] = chanOffset + iItr->first;

  // perform tdr, should perform this once per card since it takes a few seconds to run tdr per card
  double results[numChannels];
  CSCDPIN96TdrEngine tdr(this);
  disableMultiSite();

  //Save off URAM and all levels and timing per channel
  tdr.save(channels);

  bool state = tdr.measure_both(channels, results, CSCDPIN96TdrEngine::TdrReflectedEdge, vih, vil);

  //Restore URAM and all levels and timing per channel
  tdr.restore();
  // measure_both() is modifying VIH and VIL on HW, should VIH and VIL be restored here?

  enableMultiSite();

  LTXC::Core::TesterBusIf testerBusIf;
  std::string const &testerType(testerBusIf.getSystemConfiguratorName());
  bool const isPhxTester(!testerType.compare("PHX"));

  // store results
  // resolution of cal path delay values is 19ps, round here to +-1ps
  idx = 0;
  for (iItr = pathLengths.begin(); iItr!= iEnd; ++iItr, ++idx)
     *(iItr->second) = static_cast<long long>(results[idx] / 2.0e-12) * 1e-12; // / 2 because tdr returns round-trip delays, not one-way

  if (state==false) { // tdr fails
	  if ( getenv("FIX_CAL_OLD_ERR") ) {
		cout << "Tdr Engine fails at least one channel , Timing Cal may need to be repeated " ;
		// ok to fail tdr
		//CSCErrorHardwareFailureException exc("CSCDPIN96Type::measurePathLengths() - Error on fixture path lentgh calibration.");
		//exc.setFormattedMessage(exc.getFormat(), "performing TDR measure.");
		//THROW_FORMAT(exc);
	  }
  }
}

void CSCDPIN96CardImp::reloadUram(UINT32** pBuf, UINT32 uiFirstRec, UINT32 uiRecCount)
{
    // Cosmos::CpuTickTime startTime;

    // Only reload URAM if the currently requested content is different for the last cached content.
    int nbytes = uiRecCount * sizeof(UINT32);
    for (UINT32 uiRamNum = 0; uiRamNum < dpin96::MAX_OMNI_URAM_NUM; ++uiRamNum) {
        UINT32* pPos = (pBuf[uiRamNum] + uiFirstRec);
        if (pPos != NULL && uiRecCount > 0) {
            bool reload = true;
            if (uiRecCount == m_lastOmniRecCount && m_lastOmniUramBuf[uiRamNum] != NULL) {
                reload = (memcmp(pPos, m_lastOmniUramBuf[uiRamNum], nbytes) != 0);
            }
            if (reload) {
                char *p = (char*) pPos;
                m_pVecBlkTrnsp->loadURam(0, p, 0, uiRecCount, uiRamNum);

                // record currently loaded Omni image data for comparison next time
                if (uiRecCount > m_lastOmniRecCount) {
                    delete[] m_lastOmniUramBuf[uiRamNum];
                    m_lastOmniUramBuf[uiRamNum] = new UINT32[uiRecCount];
                }
                memcpy(m_lastOmniUramBuf[uiRamNum], pPos, nbytes);
            }
        }
    }
    m_lastOmniRecCount = uiRecCount;

    /* Was:
    char* pPos;
    for (UINT32 uiRamNum = 0; uiRamNum < dpin96::MAX_OMNI_URAM_NUM; ++uiRamNum)
    {
        pPos = (char*)(pBuf[uiRamNum] + uiFirstRec);
        m_pVecBlkTrnsp->loadURam(0, pPos, 0, uiRecCount, uiRamNum);
    }
    */

    // double execTime(Cosmos::CpuTickTime().time(startTime));
    // std::cout << "DPIN96CardImp::reloadUram() - execTime: " << Cosmos::SecondsValue(execTime) << std::endl;
}

void CSCDPIN96CardImp::reloadUram(UINT32 omni, UINT32** pBuf, UINT32 uiFirstRec, UINT32 uiRecCount)
{
    // Cosmos::CpuTickTime startTime;
    char* pPos;
    for (UINT32 uiRamNum = 0; uiRamNum < dpin96::MAX_OMNI_URAM_NUM; ++uiRamNum)
    {
        pPos = (char*)(pBuf[uiRamNum] + uiFirstRec);
        m_pVecBlkTrnsp->loadURam(omni, 0, pPos, 0, uiRecCount, uiRamNum);
    }

    // double execTime(Cosmos::CpuTickTime().time(startTime));
    // std::cout << "DPIN96CardImp::reloadUram() - execTime: " << Cosmos::SecondsValue(execTime) << std::endl;
}

bool CSCDPIN96CardImp::prime(VecMemAddr address)
{
    
    //  load DRAM block to MC0
    //cout << "ADDRESS=" << address << endl;
    //m_pVecBlkTrnsp->loadDRAMtoMC(address / 2048, 0);
    //  load DRAM block to MC1
    //m_pVecBlkTrnsp->loadDRAMtoMC(address / 2048, 1);
    m_pVecBlkTrnsp->loadDRAMtoMC( address );
    return true;
}

void CSCDPIN96CardImp::setupDCMCaptureMode() 
{

      m_pVecBlkTrnsp->reset_vmc_dcm_csr();

      //m_pVecBlkTrnsp->setFailCaptureMode( 2 );
      m_pVecBlkTrnsp->enable_enhanced_dcm_filter();

}

void CSCDPIN96CardImp::setDCMCaptureStartAddress(unsigned long long startAddress)
{
    if (startAddress != m_startAddress) {
        m_pVecBlkTrnsp->setFC_Start(startAddress, 1);
        setCaptureRangeToExcludeMatchCycles(startAddress, 1);
        m_startAddress = startAddress; 
    }
}

void CSCDPIN96CardImp::unsetDCMCaptureStartAddress()
{
    if (m_startAddress != CSC::DMD::UNUSED_LONG) {
        m_pVecBlkTrnsp->setFC_Start(static_cast<UINT32>(m_startAddress), 0);
        setCaptureRangeToExcludeMatchCycles(m_startAddress, 0);
		m_startAddress = CSC::DMD::UNUSED_LONG;
    }
}


bool CSCDPIN96CardImp::setSeqStartAddress(vector<csc::UINT32>& vecJTCNum,
                                          vector<csc::VecMemAddr> &vecJTCAddr,
                                          VecMemAddr startAddress, UINT32 uiSeqRec,
                                          csc::VecMemAddr uiScanPtr, csc::UINT32 uiScanOffs)
{
    
    reset_GSF_collector();
    m_pVecBlkTrnsp->reset_cgen_csr();
    // new VMC firmware require.
    // need to address to fix
    setCaptureStorePtr( 0 );

    m_pRT->K2write(OMNI, R_PG_URAM_ADD, (csc_rt::UINT)uiSeqRec);
    if (m_pVecBlkTrnsp->isVMC())
    {
        vector<UINT32>::const_iterator iter;
        vector<VecMemAddr>::const_iterator iiter;
  
        // Need to set disable mode before VGEN reset, otherwise reset won't change
        // state machine
        // wait VMC firmware change
        m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_DISABLE_MODE );
  
        //regAddr = A_VMC_VGEN_CSR;
        //regData = dpin96::VMC_CSR_RESET; // seq reset
        //writeReg( regPage, regAddr, regData );
        m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_RESET );
  
        for( iter =  vecJTCNum.begin(), iiter= vecJTCAddr.begin();
           iter != vecJTCNum.end();
           ++iter, ++iiter ) {
            if( (*iter < dpin96::VMC_MIN_JTC_NUM ) || (*iter > dpin96::VMC_MAX_JTC_NUM )){      
                CSCErrorServiceDPIN96InvalidJTCSize e("CSCDPIN96CardImp::loadJTC");
                e.setFormattedMessage( e.getFormat(), *iter ); 
                THROW_FORMAT(e); 
            }        
            m_pVecBlkTrnsp->setVectorRunPtr( *iiter );
            m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_FETCH_NOW | *iter );
        }  

        // reset run base pointer
	// cko we are not use this feature
        //m_pVecBlkTrnsp->set_PVC_RUN_Base( 0x0 );

      //regAddr = A_VMC_PVC_RUN_PTR;    
      //regData = startAddr & M_VMC_PVC_RUN_PTR;
      m_pVecBlkTrnsp->setVectorRunPtr( startAddress );
    

      //regAddr = A_VMC_VGEN_CSR;
      //regData = 0x400;
      //writeReg( regPage, regAddr, regData );
      m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_INIT );
      CSCUtilImpl::DMD_wait(0.000002);

      // enable sequencer conditional opcodes (VMC_VLC_DIRECT_ACCESS[79:76])
      m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_ENABLE_COND_OPCODES );
     
        //regData = 0x81; // run mode 1
        //writeReg( regPage, A_VMC_VGEN_CSR, regData );
        //m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_RUN_MODE );        
        m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_RUN_MODE );
        // Note::Andy wait for  30 pci cycles
        CSCUtilImpl::DMD_wait(0.000001);

      // optimization
      // if m_bScan 
      m_pVecBlkTrnsp->setScanRunPtr( uiScanPtr );
      m_pVecBlkTrnsp->setScanOffset( uiScanOffs );
      // Note: Andy wait for 200 pci cycles
      CSCUtilImpl::DMD_wait(0.000008);
      setupDCMCaptureMode();
    }
    return true;
}




bool CSCDPIN96CardImp::setSeqStartAddress_fast(vector<csc::UINT32>& vecJTCNum,
                                          vector<csc::VecMemAddr> &vecJTCAddr,
                                          VecMemAddr startAddress, 
					  UINT32 uiSeqRec,
                                          csc::VecMemAddr uiScanPtr, 
					  csc::UINT32 uiScanOffs,
					  csc::VecMemAddr uiCapStrPtr)
{
    // Cosmos::CpuTickTime startTime;

    Core::Register& reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    reg.setRegisterBus( m_dmdBus );
  
    //////// m_pVecBlkTrnsp->flush_now_capture_store_cache();
    {
        //UINT32 statusData = 0;
        // extra dummy read is required
        //////// readReg( dpin96::Page_MemCtrl_0, A_VMC_CSC_CSR, statusData );
        {
            reg.write(BI_PAGE, dpin96::Page_MemCtrl_0);
            /*statusData =*/ reg.read(A_VMC_CSC_CSR);
        }
        //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_CSC_CSR, dpin96::VMC_FLUSH_NOW_VAL );
        {
            reg.write(BI_PAGE, dpin96::Page_MemCtrl_All);
            reg.write(A_VMC_CSC_CSR, dpin96::VMC_FLUSH_NOW_VAL);
        }
        // extra dummy read is required
        //////// readReg( dpin96::Page_MemCtrl_0, A_VMC_CLC_PTR, statusData );
        {
            reg.write(BI_PAGE, dpin96::Page_MemCtrl_0);
            /*statusData =*/ reg.read(A_VMC_CLC_PTR);
        }
    }

    //////// reset_GSF_collector();
    {
        const UINT32 GSF_CSR_RESET_VAL = 0x10;
        //////// writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_GSF_COLLECTOR_CSR, GSF_CSR_RESET_VAL );
        {
            reg.write(BI_PAGE, dpin96::Page_IC_0);
            reg.write(A_IC_GSF_COLLECTOR_CSR, GSF_CSR_RESET_VAL);
        }
  
        //////// m_pVecBlkTrnsp->setVMC_Trig_Flg_En( dpin96::VMC_STAT_CGSF_FLAG );
        {
            UINT32 data = (0x80 | dpin96::VMC_STAT_CGSF_FLAG) & M_VMC_TRIG_FLG_EN;	// Add bit 7 (0x80) for Frame
            //////// writeReg(  dpin96::Page_MemCtrl_All, A_VMC_TRIG_FLG_EN, data); 
            reg.write(BI_PAGE, dpin96::Page_MemCtrl_All);
            reg.write(A_VMC_TRIG_FLG_EN, data);
        }
    }

    //////// m_pVecBlkTrnsp->reset_cgen_csr();
    {
        UINT32 data = dpin96::VMC_CSR_RESET;
        //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_CSR, data );
        {
            reg.write(A_VMC_CGEN_CSR, data);
        }
    }

    // new VMC firmware require.
    // need to address to fix
    //////// setCaptureStorePtr( uiCapStrPtr );
    {
        m_captureStoreAddr = uiCapStrPtr;
        //////// m_pVecBlkTrnsp->setCaptureStorePtr( vecAddr );
        {
            UINT32 regData = uiCapStrPtr & M_VMC_CSC_PTR;
            //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_CSC_PTR, regData);
            {
                reg.write(A_VMC_CSC_PTR, regData);
            }
        }
    }

    // keep K2write as is; too complex to flatten
    m_pRT->K2write(OMNI, R_PG_URAM_ADD, (csc_rt::UINT)uiSeqRec);

    // restore page register after K2write()
    reg.write(BI_PAGE, dpin96::Page_MemCtrl_All);

    //////// if (m_pVecBlkTrnsp->isVMC()) // this function only supports VMC
    {
        vector<UINT32>::const_iterator iter;
        vector<VecMemAddr>::const_iterator iiter;
  
        // Need to set disable mode before VGEN reset, otherwise reset won't change
        // state machine
        // wait VMC firmware change
        //////// m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_DISABLE_MODE );
        {
            UINT32 data = dpin96::VMC_VGEN_DISABLE_MODE & M_VMC_VGEN_CSR;
            //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_VGEN_CSR, data);
            {
                reg.write(A_VMC_VGEN_CSR, data);
            }
        }
  
        //regAddr = A_VMC_VGEN_CSR;
        //regData = dpin96::VMC_CSR_RESET; // seq reset
        //writeReg( regPage, regAddr, regData );
        //////// m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_RESET );
        {
            UINT32 data = dpin96::VMC_VGEN_RESET & M_VMC_VGEN_CSR;
            //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_VGEN_CSR, data);
            {
                reg.write(A_VMC_VGEN_CSR, data);
            }
        }
  
        for ( iter =  vecJTCNum.begin(), iiter= vecJTCAddr.begin(); iter != vecJTCNum.end(); ++iter, ++iiter ) {
            if ( (*iter < dpin96::VMC_MIN_JTC_NUM ) || (*iter > dpin96::VMC_MAX_JTC_NUM )) {
                CSCErrorServiceDPIN96InvalidJTCSize e("CSCDPIN96CardImp::loadJTC");
                e.setFormattedMessage( e.getFormat(), *iter ); 
                THROW_FORMAT(e); 
            }        
            //////// m_pVecBlkTrnsp->setVectorRunPtr( *iiter );
            {
                UINT32 regData = *iiter & M_VMC_PVC_RUN_PTR;
                //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_PVC_RUN_PTR, regData);
                reg.write(A_VMC_PVC_RUN_PTR, regData);
            }

            //////// m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_FETCH_NOW | *iter );
            {
                UINT32 data = (dpin96::VMC_VGEN_FETCH_NOW | *iter) & M_VMC_VGEN_CSR;
                //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_VGEN_CSR, data);
                {
                    reg.write(A_VMC_VGEN_CSR, data);
                }
            }
        }  

        // reset run base pointer
        // cko we are not use this feature
        //m_pVecBlkTrnsp->set_PVC_RUN_Base( 0x0 );

      //regAddr = A_VMC_PVC_RUN_PTR;    
      //regData = startAddr & M_VMC_PVC_RUN_PTR;
      //////// m_pVecBlkTrnsp->setVectorRunPtr( startAddress );
      {
          UINT32 regData = startAddress & M_VMC_PVC_RUN_PTR;
          //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_PVC_RUN_PTR, regData);
          {
              reg.write(A_VMC_PVC_RUN_PTR, regData);
          }
      }
    

      //regAddr = A_VMC_VGEN_CSR;
      //regData = 0x400;
      //writeReg( regPage, regAddr, regData );
      //////// m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_INIT );
      {
          UINT32 data = dpin96::VMC_VGEN_INIT & M_VMC_VGEN_CSR;
          //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_VGEN_CSR, data);
          {
              reg.write(A_VMC_VGEN_CSR, data);
          }
      }

      CSCUtilImpl::DMD_wait(0.000002);

      // enable sequencer conditional opcodes (VMC_VLC_DIRECT_ACCESS[79:76])
      //////// m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_ENABLE_COND_OPCODES );
      {
          UINT32 data = dpin96::VMC_VGEN_ENABLE_COND_OPCODES & M_VMC_VGEN_CSR;
          //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_VGEN_CSR, data);
          {
              reg.write(A_VMC_VGEN_CSR, data);
          }
      }
     
        //regData = 0x81; // run mode 1
        //writeReg( regPage, A_VMC_VGEN_CSR, regData );
        //m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_RUN_MODE );        
        //////// m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_RUN_MODE );
        {
            UINT32 data = dpin96::VMC_VGEN_RUN_MODE & M_VMC_VGEN_CSR;
            //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_VGEN_CSR, data);
            {
                reg.write(A_VMC_VGEN_CSR, data);
            }
        }

        // Note::Andy wait for  30 pci cycles
        CSCUtilImpl::DMD_wait(0.000001);

      // optimization
      // if m_bScan 
      //////// m_pVecBlkTrnsp->setScanRunPtr( uiScanPtr );
      {
          UINT32 data = uiScanPtr & M_VMC_SCAN_RUN_PTR;
          //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_SCAN_RUN_PTR, data);   
          {
              reg.write(A_VMC_SCAN_RUN_PTR, data);
          }
      }
      //////// m_pVecBlkTrnsp->setScanOffset( uiScanOffs );
      {
          UINT32 data = uiScanOffs & M_VMC_SCAN_RUN_OFFSET;
          //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_SCAN_RUN_OFFSET, data);   
          {
              reg.write(A_VMC_SCAN_RUN_OFFSET, data);
          }
      }

      // Note: Andy wait for 200 pci cycles
      CSCUtilImpl::DMD_wait(0.000008);

      //////// setupDCMCaptureMode();
      {
          //////// m_pVecBlkTrnsp->reset_vmc_dcm_csr();
          {
              UINT32 data = 0x100000;
              //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_DCM_CSR, data);
              {
                  reg.write(A_VMC_DCM_CSR, data);
              }
          }

          //m_pVecBlkTrnsp->setFailCaptureMode( 2 );
          //////// m_pVecBlkTrnsp->enable_enhanced_dcm_filter();
          {
              const UINT32 CGEN_CSR_EH_FILTER  =  0x40;
              const UINT32 CGEN_CSR_WR_EN0     =  0x80;
              UINT32 data = 0;
              //////// readReg(dpin96::Page_MemCtrl_0, A_VMC_CGEN_CSR, data);
              {
                  reg.write(BI_PAGE, dpin96::Page_MemCtrl_0);
                  data = reg.read(A_VMC_CGEN_CSR);
              }
              data = data | CGEN_CSR_EH_FILTER |  CGEN_CSR_WR_EN0; 
              //////// writeReg( dpin96::Page_MemCtrl_All, A_VMC_CGEN_CSR, data );
              {
                  reg.write(BI_PAGE, dpin96::Page_MemCtrl_All);
                  reg.write(A_VMC_CGEN_CSR, data);
              }
          }
      }
    }

    // double execTime(Cosmos::CpuTickTime().time(startTime));
    // std::cout << "DPIN96CardImp::setSeqStartAddress_fast() - execTime: " << Cosmos::SecondsValue(execTime) << std::endl;

    return true;
}


void CSCDPIN96CardImp::flush_now_capture_store_cache()
{
  
    m_pVecBlkTrnsp->flush_now_capture_store_cache();
}

void CSCDPIN96CardImp::setCaptureStoreAddr( csc::VecMemAddr uiCapStorePtr )
{
    setCaptureStorePtr( uiCapStorePtr );
}


void CSCDPIN96CardImp::setStopOnFail(bool bStop)

{
    if (bStop)
    {
        m_pRT->K2write(OMNI, R_PG_STOP_SF, 0x1);
    }
    else
    {
        m_pRT->K2write(OMNI, R_PG_STOP_SF, 0x0);
    }
}

bool CSCDPIN96CardImp::isStopOnFail()

{
    return ((m_pRT->K2read(OMNI, R_PG_STOP_SF) & 0x1) == 0x1);
}

void CSCDPIN96CardImp::connectTrigger(UINT32 uiTrigNo)
{
    m_pRT->K2write(BI, R_BI_TRG_BKPL, 0x30 + uiTrigNo);
}

void CSCDPIN96CardImp::armTrigger(UINT32 uiTrigNo)
{
    m_pRT->K2writeOffset(BI, R_BI_TRG_ARM, uiTrigNo, 0x30);
}

void CSCDPIN96CardImp::fireTrigger(UINT32 uiTrigNo)
{
    m_pRT->K2write(BI, R_BI_TRG_BKPL, 0x40 + uiTrigNo);
}


void CSCDPIN96CardImp::disconnectTrigger()
{
    m_pRT->K2write(BI, R_BI_TRG_BKPL, 0x20);
}

void CSCDPIN96CardImp::preparePGreset()
{
    //  trigger OM_RST_PG (third bit in R_OM_RST register)
	m_pRT->K2write(OMNI, R_OM_RST, 4);
	m_pRT->K2write(IC, R_IC_RST, 4);
	m_pRT->K2write(OMNI, R_SYS_DUMMY, 0);
}

bool CSCDPIN96CardImp::isPGBusy()
{
    return (m_pRT->K2read(OMNI0, R_PG_BUSY) == 1 ||
            m_pRT->K2read(OMNI1, R_PG_BUSY) == 1);

}

void CSCDPIN96CardImp::stopSequencer()

{
    m_pRT->K2write(OMNI, R_OM_PG_STOP, 0x1);
}

void CSCDPIN96CardImp::prepareSequencer()
{
  //  put URAM in read mode
  
  if( !m_bIC_OMNI_INIT_CSR ) {
    m_pRT->K2read(OMNI0, R_PG_URAM0); 
    m_pRT->K2read(OMNI0, R_PG_URAM1); 
    m_pRT->K2read(OMNI0, R_PG_URAM2); 
    m_pRT->K2read(OMNI0, R_PG_URAM3); 
    m_pRT->K2read(OMNI0, R_PG_URAM4); 
    m_pRT->K2read(OMNI0, R_PG_URAM5); 
    m_pRT->K2read(OMNI0, R_PG_URAM6); 
    m_pRT->K2read(OMNI0, R_PG_URAM7); 
    m_pRT->K2read(OMNI0, R_PG_URAM8); 
    m_pRT->K2read(OMNI0, R_PG_URAM9); 
    m_pRT->K2read(OMNI0, R_PG_URAM10);
    m_pRT->K2read(OMNI0, R_PG_URAM11);
    m_pRT->K2read(OMNI0, R_PG_URAM12);
    m_pRT->K2read(OMNI0, R_PG_URAM13);
    
    m_pRT->K2read(OMNI1, R_PG_URAM0);
    m_pRT->K2read(OMNI1, R_PG_URAM1);
    m_pRT->K2read(OMNI1, R_PG_URAM2);
    m_pRT->K2read(OMNI1, R_PG_URAM3);
    m_pRT->K2read(OMNI1, R_PG_URAM4);
    m_pRT->K2read(OMNI1, R_PG_URAM5);
    m_pRT->K2read(OMNI1, R_PG_URAM6);
    m_pRT->K2read(OMNI1, R_PG_URAM7);
    m_pRT->K2read(OMNI1, R_PG_URAM8);
    m_pRT->K2read(OMNI1, R_PG_URAM9);
    m_pRT->K2read(OMNI1, R_PG_URAM10);
    m_pRT->K2read(OMNI1, R_PG_URAM11);
    m_pRT->K2read(OMNI1, R_PG_URAM12);
    m_pRT->K2read(OMNI1, R_PG_URAM13);
  
  } else {
    
    // IC_OMNI_INIT_CSR is firmware assitance of OMNI URAM read
    enableIC_URAM_Init();  
  }

/*
    //  resync OMNIs
    m_pRT->K2write(OMNI, R_TG_STRT_PER, 1);
    for (int i = 0; i < 5; ++i)
    {
        m_pRT->K2write(OMNI, R_SYS_DUMMY, 0);
    }

    resetPG_FP();

    //  resync OMNIs
    m_pRT->K2write(OMNI, R_TG_STRT_PER, 1);
    for (int i = 0; i < 5; ++i)
    {
        m_pRT->K2write(OMNI, R_SYS_DUMMY, 0);
    }
*/

  // DCM cgen_init for DCM enhanced mode per pattern burst
  m_pVecBlkTrnsp->reset_cgen_csr();
}


void CSCDPIN96CardImp::enableIC_URAM_Init()
{
  if( m_bIC_OMNI_INIT_CSR ) {
    // 0x81 enable IC_OMNI_URAM
    writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_OMNI_URAM_INIT_CSR , 0x0081);
    
    // 0x100 start IC_OMNI_URAM operation
    writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_OMNI_URAM_INIT_CSR , 0x0100);
  }
}

void CSCDPIN96CardImp::waitIC_URAM_Init_busy()
{

  if( m_bIC_OMNI_INIT_CSR ) {
    UINT32 data;
    const UINT32 BUSY_MASK = 0x200;
    readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_OMNI_URAM_INIT_CSR , data );
    data = data & BUSY_MASK;
    
    if( data == 0 ) {
      return;
    } 
    
    int timeCnt =0;
    while(1) {
      CSCUtilImpl::DMD_wait(0.000001);
      readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_OMNI_URAM_INIT_CSR , data );
      data = data & BUSY_MASK;
      if( data == 0 ) {
	return;
      }
      timeCnt++;
      
      if( timeCnt > 32 ) {
	CSCErrorHardwareFailureException e("CSCDPIN96CardImp::isIC_URAM_Init_busy - time out.");
	e.setFormattedMessage(e.getFormat(), "hardware time out IC_OMNI_URAM_INIT_CSR");
	THROW_FORMAT(e); 
      }
    }
  }
}

void CSCDPIN96CardImp::disableIC_URAM_Init()
{
  if( m_bIC_OMNI_INIT_CSR ) {
    // 0x80 disable OMNI uram init
    writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_OMNI_URAM_INIT_CSR , 0x0080);
  }
}

bool CSCDPIN96CardImp::getSeqRunStatus(bool &curr_status )
{
    curr_status = (m_pRT->K2read(OMNI, R_PG_STAT) == 1);
    if (!curr_status)
    {
        /*
        cout << "Sequencer finished running" << endl;
        for (int i = 0; i < 10; ++i)
        {
            if (m_pRT->K2read(OMNI, R_PG_STAT) == 1)
            {
                CSCErrorHardwareFailureException e("Busy bit went up");                          
                e.setFormattedMessage(e.getFormat(), "Busy bit went up");
                THROW_FORMAT(e);
            }
        }
        */
//        m_pRT->K2write(MCFPGA, R_MC_RST, 0x10);
    }
    return true;
}

bool CSCDPIN96CardImp::getPgStopCond(csc::UINT08 &stop_cond )
{
    stop_cond =(csc::UINT08) (m_pRT->K2read(OMNI, R_PG_STOP_COND));
    stop_cond &=0x3F;
    //cout<<"Pg Stop Cond register read back : "<<(csc::UINT32)stop_cond<<endl;
    return true;
   
}
bool CSCDPIN96CardImp::getSeqPauseStatus(bool &curr_status )
{
	//This function return false when sequencer is in paused state
    //curr_status = ((m_pRT->K2read(OMNI, R_PG_FLG0) & 0x1) != 1); // command out since reimplement CR 84542
	UINT32 data = 0x0;
	data = m_pVecBlkTrnsp->get_vmc_vgen_csr( 0 );
	curr_status = ((data & 0x10000) != 0x10000);

    return true; 
}


bool CSCDPIN96CardImp::resetFP()
{
    //  trigger OM_RST_FP (second bit in R_OM_RST register)
	m_pRT->K2write(OMNI, R_OM_RST, 2);
	m_pRT->K2write(OMNI, R_OM_RST, 0);
	m_pRT->K2write(OMNI, R_SYS_DUMMY, 0);
    return true;
}

bool CSCDPIN96CardImp::resetPG_FP()
{
    //  trigger OM_RST_PG (third bit in R_OM_RST register)
    //  trigger OM_RST_FP (second bit in R_OM_RST register)
	m_pRT->K2write(OMNI, R_OM_RST, 6);
	m_pRT->K2write(OMNI, R_OM_RST, 0);
	m_pRT->K2write(OMNI, R_SYS_DUMMY, 0);
    return true;
}


bool CSCDPIN96CardImp::setupDatalog()
{
    setCaptureMode(CAPTURE_TAGGED_AND_FAILS);
    return (
        //  set Arm to first cycle
        m_pRT->hist_set_arm_first_cyc(OMNI, true) == OK &&
        //  set Trigger to first cycle
        m_pRT->hist_set_trig_first_cyc(OMNI, true) == OK &&
        //  set stop cycle counter to 63
        m_pRT->hist_set_cyc_ctr(OMNI, 63) == OK);
}

void CSCDPIN96CardImp::setupArmTrigControl(CSC::DMD::CSCCaptureMode mode,csc::UINT32 stopCounter,
                        std::vector< CSC::DMD::CSCHistArm>& arm_en,std::vector<unsigned long long>& arm_val,
                        std::vector< CSC::DMD::CSCHistTrig>& trig_en,std::vector<unsigned long long>& trig_val)
{
       
        setCaptureMode(mode);
        
        //  set stop cycle counter 
        m_pRT->hist_set_cyc_ctr(OMNI,stopCounter);

        if(arm_en.empty()) {
            //std:: cout<< "arm_first_cycle "<< std::endl;
            m_pRT->hist_set_arm_first_cyc(OMNI,true );
        }
        else{    // set Arm to arm_en
         
            m_pRT->hist_set_arm_first_cyc(OMNI, false);

            m_pRT->hist_set_arm_control(OMNI,arm_en,arm_val);
        }
        if(trig_en.empty()) {
           //std::cout<< "trigger_first_cycle "<< std::endl;
           m_pRT->hist_set_trig_first_cyc(OMNI,true );
        }
        else{       
            //  set Trigger to trig_en
            m_pRT->hist_set_trig_first_cyc(OMNI,false);

            m_pRT->hist_set_trig_control(OMNI,trig_en,trig_val);   
        }

}
//-------------------------------------------------------------------
CSCSDPIN96Nvm * CSCDPIN96CardImp::getNvm() 
{   
    return m_nvm; 
}

//-------------------------------------------------------------------
CSCDPIN96Features * CSCDPIN96CardImp::getFeature() 
{   
    return m_features; 
}

//-------------------------------------------------------------------
CSCDPIN96EEPROM * CSCDPIN96CardImp::getEeprom() 
{   
    return m_eeprom; 
}


//-------------------------------------------------------------------
csc::UINT16 CSCDPIN96CardImp::getNumCh()
{
    return NUM_CH_D96;
}

//-------------------------------------------------------------------
csc::UINT16 CSCDPIN96CardImp::getNumPEGrpCh()
{
    return NUM_PE_GRP_CH_D96;
}

//-------------------------------------------------------------------
void    CSCDPIN96CardImp::storeCalResValues(const double *values)     
{ 
    m_nvm->setCalRes(values); 
}

//-------------------------------------------------------------------
double  CSCDPIN96CardImp::restoreCalResValue(const pate::IRangeSelect ir)   
{ 
    return m_nvm->getCalRes(ir); 
}
   
    
// Level related functions                  
//-------------------------------------------------------------------
bool    CSCDPIN96CardImp::setVolt(const csc::UINT32 grpID,
         const pate::Level_Type level_type, const double range, const double value)
{
    switch (level_type ) {
       case pate::Level_VIH:         return setVIH (grpID, range, value);
       case pate::Level_VIL:         return setVIL (grpID, range, value);
       case pate::Level_VTT:         return setVIHH (grpID, range, value);
       case pate::Level_VOH:         return setVOH (grpID, range, value);
       case pate::Level_VOL:         return setVOL (grpID, range, value);
       case pate::Level_VOH_PPMU:    return setPPmuVHighLimit (grpID, range, value);
       case pate::Level_VOL_PPMU:    return setPPmuVLowLimit (grpID, range, value);
       case pate::Level_V_VForce:    return setVForce (grpID, range, value);
	   // we can not do Level_V_IForce per gorup it has to be done per pin.
	   // do not uncomment the following
	   // case pate::Level_V_IForce:    return setPPmuIForce (grpID, range, value);
       case pate::Level_V_ClampHi:   return setVClampHi (grpID, range, value);
       case pate::Level_V_ClampLo:   return setVClampLo (grpID, range, value);
       default:                assert ( 0 ); return false;
    }
}


//-------------------------------------------------------------------
void    CSCDPIN96CardImp::storeLevelGainCor(const csc::UINT16 grpID, const pate::Level_Type lvl, const csc::UINT16 value, const pate::VRangeSelect vr) 
{ 
    m_nvm->setLevelGainCor(grpID, lvl, value); 
}

//-------------------------------------------------------------------
void    CSCDPIN96CardImp::storeLevelOffsetCor(const csc::UINT16 grpID, const pate::Level_Type lvl, const csc::UINT16 value, const pate::VRangeSelect vr) 
{ 
    m_nvm->setLevelOffsetCor(grpID, lvl, value); 
}


    // adc related
//-------------------------------------------------------------------
static inline void TIME_DELAY_us (unsigned int t)
{
   //if (t<20) {t=20;} usleep(t);
   double t1 = t * 1.0E-06;
   CSCUtilImpl::DMD_wait(t1);
}

//-------------------------------------------------------------------
/*
double CSCDPIN96CardImp::adcMeasVolt(const int NUM_MEAS)
{
    double ret, result, _max, _min, ave=0.0;
    TIME_DELAY_us ( ADC_DELAY_PRE );
    for (int i=0; i<NUM_MEAS; i++) {
        startADCConversion();
        TIME_DELAY_us ( ADC_DELAY_SAMPLE );
        getADCMeasResult(result);
        if (i==0) { 
            _max = _min = result;
        } else {
            if (result > _max) _max = result;
            if (result < _min) _min = result;
        }
        ave += result;
    }
    ret = ave/NUM_MEAS;
//    cout << "measAdc(): " << ret << "  range=" << _max - _min << endl;
    return ret;
}
*/
    // Ppmu related functions
//-------------------------------------------------------------------
void    CSCDPIN96CardImp::storePpmuMVGainCor(const csc::UINT16 grpID, const double value) 
{ 
    m_nvm->setPpmuMVGainCor(grpID, value); 
}
    
//-------------------------------------------------------------------
void    CSCDPIN96CardImp::storePpmuMVOffsetCor(const csc::UINT16 grpID, const double value) 
{ 
    m_nvm->setPpmuMVOffsetCor(grpID, value); 
}
   



//-------------------------------------------------------------------
void    CSCDPIN96CardImp::storePpmuFIGainCor(const csc::UINT16 grpID, const csc::UINT16 ir, const csc::UINT16 value)
{ 
    m_nvm->setPpmuFIGainCor(grpID, ir, value); 
}
    
//-------------------------------------------------------------------
void    CSCDPIN96CardImp::storePpmuFIOffsetCor(const csc::UINT16 grpID, const csc::UINT16 ir, const csc::UINT16 value)
{ 
    m_nvm->setPpmuFIOffsetCor(grpID, ir, value); 
}
   

//-------------------------------------------------------------------

bool CSCDPIN96CardImp::setPPmuImeas(csc::UINT32 chanNum, pate::IRangeSelect Irange)
{
    bool status = true;
        
    status = m_pPate->setPPmuImeas(chanNum, Irange, m_nvm);                     
    if(status != true) {
        return false;
    }

    return true;
}
//-------------------------------------------------------------------
// I think the idea here is to force a reload of cal data from the
// CSCDPIN96Nvm class to CPU memory, especially for those components such as
// ADC, which do not have hardware cal correction registers.
//     Comment by B. White, 2006-03-21.
void CSCDPIN96CardImp::reloadCalValuesLocalCopies()
{
#ifdef DEBUG_PPMUMEASURE
    ofstream fileCout;
    char logFile[128];
    char message[100];
    double gainValue;
    double offsetValue;
#endif
    csc::UINT32 pinNum;
    m_reloadCalValues = true;
    
    // call all dependent functions,
    // in order to force reloading of their local copies of cal_values
    //... and of course trow away all return results
    double result;
    getADCMeasResult(result);
    
#ifdef DEBUG_PPMUMEASURE
    fileCout.open("PinPmuMVCalFactors");
    if (!fileCout.is_open()) {
       cerr << "Couldn't open file for Pin PMU Measure V tets." << endl;
    }
#endif
    // reload pin pmu voltage measurement gain/offset. Do one pin at the time.
    double range = 8.0;     // dummy data 
    double rawData = 0.0;   // dummy data
    for(pinNum = 0; pinNum < dpin96::IC_VPM_IO_CHAN_NUM; pinNum++) {
        convertRawVMeasToPPmuVMeas(pinNum, rawData, range, result);
#ifdef DEBUG_PPMUMEASURE
        gainValue = m_ppmuMVGain[pinNum];
        offsetValue = m_ppmuMVOffset[pinNum];
        fileCout << "Channel# " << pinNum << ": Gain = " << (double)gainValue << ", Offset = " << (double)offsetValue << endl;
#endif

    }

    // reload Pin PMU Force Current Gain/offset values
    restorePPmuFICalData();
#ifdef DEBUG_PPMUMEASURE
    csc::UINT16 rngCount = 0;
    csc::UINT16 chanCount = 0;
    csc::UINT16 gainValue = 0;
    csc::UINT16 offsetValue = 0;
    fileCout << endl;
    fileCout << "Pin PMU Force Current Gain / Offset Values:" << endl;
    for (rngCount = 0; rngCount < pate::NUM_IR; rngCount++ ) {
        fileCout << "Range  " << rngValue[rngCount] << ": " << endl;
        for(chanCount = 0; chanCount < dpin96::IC_VPM_IO_CHAN_NUM; chanCount++) {                
            offsetValue = m_ppmuFIOffsetCor[rngCount][chanCount];
            gainValue   = m_ppmuFIGainCor[rngCount][chanCount];
            fileCout << "     Channel# " << chanCount << ": Gain = " << (double)gainValue << ", Offset = " << (double)offsetValue << endl;
        }
    }
#endif
    
    // reload Pin PMU current measurement gain/offset values;
    restorePPmuMICalData();

#ifdef DEBUG_PPMUMEASURE
    fileCout.close();
#endif
    m_reloadCalValues = false;
}
    

//-------------------------------------------------------------------
double CSCDPIN96CardImp::cd_adcMeasVolt(const unsigned NUM_MEAS)
{
    double  ret, result, ave=0.0;
    //double _min, _max;
    TIME_DELAY_us ( ADC_DELAY_PRE );
    for (unsigned int i=0; i<NUM_MEAS; i++) {
        startADCConversion();
        TIME_DELAY_us ( ADC_DELAY_SAMPLE );
        if (!getADCMeasResult(result) ) {
            cout << endl << "ERROR: !!!!!!!!!!!!!!! ADC WAS BUSY !!!!!!!!!!!!!!!!!\n" ;
            continue;
        }        

#if 0
        if (i==0) { 
            _max = _min = result;
        } else {
            if (result > _max) _max = result;
            if (result < _min) _min = result;
        }                      
#endif
        ave += result;
    }
    ret = ave/NUM_MEAS;
#if 0
    cout << "cd_adcMeasVolt():  Avg / Min / Max / Range = " 
         << ret << " / " << _min << " / " << _max << " / " << _max - _min << endl;
#endif
    return ret;
}


//-------------------------------------------------------------------
bool CSCDPIN96CardImp::getCmpOuts(double *cmpOut, const pate::Level_Type level_type) // get cmp_out for all ch
{
//    return m_pPate->getCmpOuts(cmpOut, level_type);
//    const int n_samples = BS_CMP_READ_SAMPLES;
    int LowC, HighC, r, chan, chans = getNumCh();
    unsigned int samples;
    csc::UINT omni;
    int *out = new int[chans];


    for ( chan = 0 ; chan < chans ; chan++ )    out[chan] = 0;
    for (samples = 0; samples < m_CMP_READ_SAMPLES; samples++) {
        for ( chan = 0 ; chan < chans ; chan++ ) { // assume 'diagonal map' => 0->0, 1->1,...
            omni = (chan < N_OMNI_CHNL || chan == RT_VP_UTIL_0 || chan == RT_VP_UTIL_1)? OMNI0:OMNI1;
    		m_pRT->vp_set_vp(chan);
    		m_pRT->K2write(omni, R_TG_FMT_EXP_WIND, 0x0);            // close window
    		m_pRT->K2write(omni, R_TG_FMT_EXP_WIND, 0x10);           // open window
    		r = m_pRT->K2maskRead(omni, R_TG_FMT_EXP_WIND, 0xF);     // read window mode flipflops
            switch(level_type) {
                case pate::Level_VOH:
                case pate::Level_VOH_PPMU:
                    HighC = (r&3); 
                    out[chan] += (HighC==1) ? 0 : (HighC==2) ? 1 : 0/*HighC==3 i.e. glitch*/;
                    break;
                case pate::Level_VOL:
                case pate::Level_VOL_PPMU:
                    LowC = ((r>>2)&3); 
                    out[chan] += (LowC==1) ? 0 : (LowC==2) ? 1 : 0/*LowC==3 i.e. glitch*/;
                    break;
                default:
                    break;
            }
    	}
    }
    for ( chan = 0 ; chan < chans ; chan++ )    cmpOut[chan] = (double)out[chan] / m_CMP_READ_SAMPLES;
    delete [] out;
//    cout << " cmpOut[0] = " << cmpOut[0] << endl;
    return true;
}
    

//**************************************************************************
//* The routine getDiagCmpOuts is not used any where, the routine is now
//* commented out against CSC00099240.
//* The data mask problem has been solved. If anyone intends to use this
//* routine, just uncomment it. -- CWLEE
//**************************************************************************
#if (0)
// Similar to getCmpOuts(), but 
// read from the PATE diagnostic readback register, rather than the
// Omni comparator state register.
bool CSCDPIN96CardImp::getDiagCmpOuts(double *cmpOut, const pate::Level_Type level_type) // get cmp_out for all ch
{
//    return m_pPate->getDiagCmpOuts(cmpOut, level_type);
//    const int n_samples = BS_CMP_READ_SAMPLES;
    int chan, chans = getNumCh();
    csc::UINT32 r;
    csc::UINT3 s;	// For dummy read debug
    unsigned int samples;
    int *out = new int[chans];
    int nullPins = dpin96::IC_VPM_SYS_NULL;


    for ( chan = 0 ; chan < chans ; chan++ )    out[chan] = 0;
    for (samples = 0; samples < m_CMP_READ_SAMPLES; samples++) {
        for ( chan = 0 ; chan < chans ; chan++ ) { // assume 'diagonal map' => 0->0, 1->1,...
            writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_CH_REG, chan );
            // Don't call K2maskRead:  the new register bits aren't shown
            // in the header files yet.
            readPageDPIN96Reg(dpin96::Page_IC_0, A_PE_COMP_DIAG, s);	// Dummy read
            readPageDPIN96Reg(dpin96::Page_IC_0, A_PE_COMP_DIAG, r);
            writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_CH_REG, nullPins );

            switch(level_type) {
                case pate::Level_VOH:   // VOH = CVA
                    r = r >> 12;
                    break;
                case pate::Level_VOH_PPMU:
                    r = r >> 14;
                    break;
                case pate::Level_VOL:
                    r = r >> 13;
                    break;
                case pate::Level_VOL_PPMU:
                    r = r >> 15;
                    break;
                default:
                    break;
            }
            out[chan] += (r & 1);
    	}
    }
    for ( chan = 0 ; chan < chans ; chan++ )    {
       cmpOut[chan] = (double)out[chan] / m_CMP_READ_SAMPLES;
    }
    delete [] out;
//    cout << " cmpOut[0] = " << cmpOut[0] << endl;
    return true;
}
#endif  // if (0)
    

// Similar to getDiagCmpOuts(), but this reads just a single channel.
bool CSCDPIN96CardImp::getOneChanDiagCmpOut(unsigned int chan,
      double& cmpOut, const pate::Level_Type level_type)
{
    // 32_to_64_porting
    csc::UINT32 r;
    csc::UINT32 s;	// For the dummy read debug
    unsigned int samples;
    int out;
    int nullPins = dpin96::IC_VPM_SYS_NULL;


    out = 0;
    for (samples = 0; samples < m_CMP_READ_SAMPLES; samples++) {
        { // assume 'diagonal map' => 0->0, 1->1,...
            writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_CH_REG, chan );
            // Don't call K2maskRead:  the new register bits aren't shown
            // in the header files yet.
            readPageDPIN96Reg(dpin96::Page_IC_0, A_PE_COMP_DIAG, s); // Dummy read for SPR 167787
            readPageDPIN96Reg(dpin96::Page_IC_0, A_PE_COMP_DIAG, r);
            writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_CH_REG, nullPins );
            switch(level_type) {
                case pate::Level_VOH:   // VOH = CVA
                    r = r >> 12;
//					cout << " hi = " << int(r&1) << endl;
                    break;
                case pate::Level_VOH_PPMU:
                    r = r >> 14;
                    break;
                case pate::Level_VOL:
                    r = r >> 13;
//					cout << " lo = " << int(r&1) << endl;
                    break;
                case pate::Level_VOL_PPMU:
                    r = r >> 15;
                    break;
                default:
                    break;
            }
            out += r&1;
    	}
    }
    {
       cmpOut = static_cast<double>(out) / m_CMP_READ_SAMPLES;
    }
//    cout << " cmpOut[0] = " << cmpOut[0] << endl;
    return true;
}


//-------------------------------------------------------------------
bool CSCDPIN96CardImp::doLevelTypeSetup(const pate::Level_Type level_type)
{
    return m_pPate->doLevelTypeSetup(level_type);
}

//-------------------------------------------------------------------
bool CSCDPIN96CardImp::setVRefVolt(const double vrefVolt)
{
    if (vrefVolt < -2.5 || vrefVolt > 7.5) {
        return false;   // valid vrefVolt = (-2.5..+7.5) [V]
    }
    // Apply corrections
    //const double Vmid = +2.5; // [V]
    const double Vmin = -2.5; // [V]
    double vrefGainCor = m_nvm->getVrefGainCor();
    double vrefOffsetCor = m_nvm->getVrefOffsetCor();
    // double vref = (vrefVolt - Vmid) * vrefGainCor + Vmid + vrefOffsetCor;
    // Revised 2006-01-24, B. White
    double vref = (vrefVolt - Vmin) * vrefGainCor + Vmin + vrefOffsetCor;
    const double dacRes = 0.000152588; //    10V / (2^16(bits))=0.000152588[v/LSB]
    csc::UINT16 dac = static_cast<csc::UINT16>(((vref+2.5) / dacRes) + 0.5);
//    cout << "setVRefVolt( vrefVolt = " << vrefVolt << " )" << endl;
    hardware_Busy(dpin96::HardwareBusy_DAC);    //    in DPIN128 was pe_Cntrl_Busy();
    writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_DAC, 0xD00000 | dac);   // write to DAC
    hardware_Busy(dpin96::HardwareBusy_DAC);    //    in DPIN128 was pe_Cntrl_Busy();
	return true;
}

//-------------------------------------------------------------------
bool CSCDPIN96CardImp::setCalBusFS(csc::UINT32 grpID, const bool state)
{
    return m_pPate->setCalBusFS(grpID, state);
}
     
//-------------------------------------------------------------------
bool CSCDPIN96CardImp::setCalBusFS_ex(csc::UINT32 grpID, const pate::ExtFS_state state)
{
    return m_pPate->setCalBusFS_ex(grpID, state);
}
    
//-------------------------------------------------------------------
bool CSCDPIN96CardImp::setCalBusMon(csc::UINT32 grpID, const bool state)
{
    return m_pPate->setCalBusMon(grpID, state);
}

    
//-------------------------------------------------------------------
bool CSCDPIN96CardImp::setOffset (csc::UINT32 grpID, 
			const pate::Level_Type levelType, const csc::UINT16 offset)
{
    return m_pPate->setOffset(grpID, levelType, offset);
}


//-------------------------------------------------------------------
bool CSCDPIN96CardImp::setGain (csc::UINT32 grpID, 
			const pate::Level_Type levelType, const csc::UINT16 gain)
{
    return m_pPate->setGain(grpID, levelType, gain);
}


//-------------------------------------------------------------------
bool CSCDPIN96CardImp::setADCRelays(const bool state, csc::UINT32 whichRelays)
{
     csc::UINT32   data;
    m_swADCstate = state ? (m_swADCstate | whichRelays) : (m_swADCstate & ~whichRelays);
//    cout << "writeDPIN128Reg(dpin128::ADC_RLY, m_swADCstate=0x" << hex << m_swADCstate << ")" << dec << endl;
    data =  m_swADCstate;
    if ( ( m_swADCstate ==  dpin96::CAL_FH_TO_ADCIN ) ||( m_swADCstate == dpin96::CAL_SH_TO_ADCIN ) ||
	 ( m_swADCstate ==  dpin96::CAL_FL_TO_ADCIN ) ||( m_swADCstate == dpin96::CAL_SL_TO_ADCIN ) ||
	 ( m_swADCstate ==  dpin96::MONITOR_TO_ADCIN ) ){
	//for FH, SH, FL, SL, MONITOR
	if ( this->getFeature()->getisDD109632Dash10() ){
	    //connect PE GND to ADC GND
	    data = m_swADCstate | dpin96::PE_GND_TO_ADC_GND;
	}
    }else{
	if ( this->getFeature()->getisDD109632Dash10() ){
	    //connect LOCAL GND to ADC GND
	    data = m_swADCstate | dpin96::LOCAL_GND_TO_ADC_GND;
	}
    }
    hardware_Busy(dpin96::HardwareBusy_ADC);    //    in DPIN128 was pe_Cntrl_Busy();
    writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_IN_RLY_CNTL/*???*/, data );
    hardware_Busy(dpin96::HardwareBusy_ADC);    //    in DPIN128 was pe_Cntrl_Busy();
    return true;
}
    
//-------------------------------------------------------------------
bool CSCDPIN96CardImp::setPPmuBankRelays(const bool state, csc::UINT32 whichRelays)
{
    csc::UINT32 _whichRelays = whichRelays & 0xFF;    // use only 8 LSBs
    m_swPMUstate = state ? (m_swPMUstate | _whichRelays) : (m_swPMUstate & ~_whichRelays);
//    cout << "writeDPIN128Reg(dpin128::PMU_RLY, m_swPMUstate=0x" << hex << m_swPMUstate << dec << ")" << endl;
    hardware_Busy(dpin96::HardwareBusy_PE);    //    in DPIN128 was pe_Cntrl_Busy();
    writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_GRP_SEL, m_swPMUstate);
    hardware_Busy(dpin96::HardwareBusy_PE);    //    in DPIN128 was pe_Cntrl_Busy();
    return true;
}

 
//-------------------------------------------------------------------
bool CSCDPIN96CardImp::setCalResRelays(const bool state, csc::UINT32 whichResisters)
{
    csc::UINT32 whichRelays = 0x0;
    whichResisters &= 0xFF; // use only 8 LSBs
    for (int i=0; i<8; i++) {
        if (whichResisters & (1<<i))    whichRelays |= (0x3 << (i<<1));    
    }
    m_swRESstate = state ? (m_swRESstate | whichRelays) : (m_swRESstate & ~whichRelays);
//    cout << "writeDPIN128Reg(dpin128::CB_RLY, m_swRESstate=0x" << hex << m_swRESstate << ")" << dec << endl;
    hardware_Busy(dpin96::HardwareBusy_CAL_R_CNTL);    //    in DPIN128 was pe_Cntrl_Busy();
    writePageDPIN96Reg(dpin96::Page_IC_0, A_ANS_ADC_CAL_RLY_CNTL, m_swRESstate);
    hardware_Busy(dpin96::HardwareBusy_CAL_R_CNTL);    //    in DPIN128 was pe_Cntrl_Busy();
    return true;
}

//-------------------------------------------------------------------
void CSCDPIN96CardImp::setBPCalBusRelay(bool connect)
{
//    cout << "setBPCalBusRelay(bool connect=" << connect << ")" << endl;
//    hardware_Busy(dpin96::HardwareBusy_PE);    //    in DPIN128 was pe_Cntrl_Busy();
    writePageDPIN96Reg(dpin96::Page_IC_0, A_BI_CAL_BUS_RLY, connect ? 1 : 0);
//    hardware_Busy(dpin96::HardwareBusy_PE);    //    in DPIN128 was pe_Cntrl_Busy();


      PhxUtils::controlPhoenixAdapterRelays(m_uiSlot, connect);
      PhxUtils::controlDVMRelays(m_uiSlot, connect);

}
   
//-------------------------------------------------------------------
bool CSCDPIN96CardImp::loadCalDataToHW()
{
    // Load Pipeline Cal Values
    int i, ch, chan, omni, /*vp[101],*/ chans = getNumCh();
    T_CLK10_CLK2P5 cal_data;
    bool bValidPipeCal = true;
    int vpmIndex = 0;



    if ( m_bOneChannel ){
        // One channel mode, don't load channel by channel data
        m_nvm->getPipelineChanCor(chan%(N_DPIN96_OMNI*N_OMNI_CHNL), cal_data);
        m_pVPM->writeVPMChanReg( dpin96::IC_VPM_SYS_ALL );
        writeVPMChanReg( dpin96::IC_VPM_SYS_NULL );
	m_pRT->K2write(OMNI, R_TG_CLK10_2P5_CAL_VAL, (cal_data.valid==TRUE)?cal_data.cal_value:CLK2P5_DFLT_VAL);
        writeVPMChanReg ( dpin96::IC_VPM_SYS_NULL );
        return true;
    }

    for ( chan = 0 ; chan < chans+1 ; chan++ ) /*vp[chan+1] = chan*/;
	/*vp[chans+1] = RT_VP_UTIL_0 ; vp[chans+2] = RT_VP_UTIL_1 ;
	vp[chans+3] = RT_VP_UTIL_2 ; vp[chans+4] = RT_VP_UTIL_3 ;
	vp[0] = chans + 4 ;*/ chans += 4 ;

    
    // The following change is due to CR26398
    int offsetEnd = m_pVPM->getIO_DiagMapOffset() + dpin96::IC_VPM_IO_CHAN_NUM;

    // i is the index for VPM Map
    // chan is the channel number
    for( i= m_pVPM->getIO_DiagMapOffset(), chan =0; 
         i < offsetEnd;
         i++, chan++ ){

        // load Cal Data for OMNI I/O channel
        m_nvm->getPipelineChanCor(chan%(N_DPIN96_OMNI*N_OMNI_CHNL), cal_data);
        if( chan < N_OMNI_CHNL ){
            omni = OMNI0;
        } else{
            omni = OMNI1;
        }                                  
        writeVPMChanReg(i);

        // CR 44550
        if( cal_data.valid == false ) {
            bValidPipeCal = false;
        }
        //m_pKalosRT->w_K2write(omni, R_TG_CLK10_2P5_CAL_VAL,cal_data.cal_value);
	m_pRT->K2write(omni, R_TG_CLK10_2P5_CAL_VAL, (cal_data.valid==TRUE)?cal_data.cal_value:CLK2P5_DFLT_VAL);
        writeVPMChanReg( dpin96::IC_VPM_SYS_NULL );

    }
    
    if (( bValidPipeCal == false) && (m_testerMode == csc::keOnline)) {
    
        //char tempBuff[128];
        //sprintf(tempBuff,"Slot %d has invalid pipe cal data", (int) m_uiSlot); 
        //string errString( tempBuff );
        CSCWarningServicesLoadInvalidCalData e("CSCDPIN96CardImp::invalid pipe cal" );             
        e.setFormattedMessage(e.getFormat(), m_uiSlot, "pipecal" );
        CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Warning_T, e.getMessage().c_str());

    }


    // i is for the index for VPM Map
    // chan is the channel number for utility from 0 to 4
    // DPIN96 has 2 utility channel in OMNI0 and 2 channel in OMNI1
    offsetEnd = m_pVPM->getUtil_DiagMapOffset() + 4;
    for ( i = m_pVPM->getUtil_DiagMapOffset(), chan =0;
          i < offsetEnd;
          i++, chan++ ) {

        // Load Cal Data for Utility channel
        m_nvm->getPipelineUtilCor((const csc::UINT16)(chan%RT_VP_UTIL_0), cal_data);
        if (chan  < 2) {
            omni = OMNI0;
        } else {
            omni = OMNI1;
        }

        writeVPMChanReg(i);
        //m_pVPM->writeVPMChanReg( i );

        // cko
        // hardware is no working this moment 05/17/2004
        //m_pKalosRT->w_K2write(omni, R_TG_CLK10_2P5_CAL_VAL, (cal_data.valid==TRUE)?cal_data.cal_value:CLK2P5_DFLT_VAL);
        writeVPMChanReg( dpin96::IC_VPM_SYS_NULL);
    }    

    // Load DC Levels Cal Values
    static pate::Level_Type volt_type, LVL[] = {
            pate::Level_VIH, pate::Level_VIL, pate::Level_VTT, pate::Level_VOH, 
            pate::Level_VOL, pate::Level_VOH_PPMU, pate::Level_VOL_PPMU, pate::Level_V_VForce, 
            pate::Level_V_IForce, pate::Level_V_ClampHi, pate::Level_V_ClampLo };


    // load Cal for Pate
    CSCTRACER_TMRSTART( "LOAD_PATE_CAL");

    // KS: Fixed errors:
    // 1) On original code, loop "for (ch= m_pVPM->getIO_DiagMapOffset(); ch < chans; ch++) {"
    //    may not load all 96 pins because of the diag map offset on each brd is differnt.
    // 2) For IForce, gain/offset is per range. Must load gain/offset pair for 128uA range to HW
    //    since brd current range default setting is 128 uA. If the default IRange is changed,
    //    Must change here to load correct gain/offset.
    csc::UINT32 brdDiagMapOffset = m_pVPM->getIO_DiagMapOffset();
    csc::UINT16 ppmuFIOffsetCor = 0;
    csc::UINT16 ppmuFIGainCor = 0;
    for (i= 0; i<pate::NUM_LEVEL; i++) {
        volt_type = LVL[i];
        //offsetEnd = m_pVPM->getIO_DiagMapOffset() + dpin96::IC_VPM_IO_CHAN_NUM;
        offsetEnd = brdDiagMapOffset + dpin96::IC_VPM_IO_CHAN_NUM;

        // There are 96 pins for PATE rather than 100 pins. No Utility channels
        //chans =  96;
        //for (ch= m_pVPM->getIO_DiagMapOffset(); ch < chans; ch++) {
        // "ch" range from 0 to 95, vpmIndex indicates offset of VPM
        if(volt_type == pate::Level_V_IForce) {
            for (vpmIndex = brdDiagMapOffset, ch = 0; vpmIndex < offsetEnd; vpmIndex++) {
                ppmuFIOffsetCor = m_nvm->getPpmuFIOffsetCor(ch, 3);   // load gain/offset for 128uA range.
                ppmuFIGainCor   = m_nvm->getPpmuFIGainCor(ch, 3);
                setGain(vpmIndex, volt_type, ppmuFIGainCor/*m_nvm->getLevelGainCor(ch, volt_type)*/); // write Gain to HW
                setOffset(vpmIndex, volt_type, ppmuFIOffsetCor/*m_nvm->getLevelOffsetCor(ch, volt_type)*/); // write Offset to HW
                ch++;
            }    
        }
        else {        
            for (vpmIndex = brdDiagMapOffset, ch = 0;  vpmIndex < offsetEnd; vpmIndex++) {
                setGain(vpmIndex, volt_type, m_nvm->getLevelGainCor(ch, volt_type)); // write Gain to HW
                setOffset(vpmIndex, volt_type, m_nvm->getLevelOffsetCor(ch, volt_type)); // write Offset to HW
                ch++;
            }
        }
        
    }
    CSCTRACER_TMREND( "LOAD_PATE_CAL", "");


    reloadCalValuesLocalCopies();
    

	return true;
}

bool CSCDPIN96CardImp::applyLevelCal(pate::Level_Type volt_type)
{
    bool r1, r2, result = true;
    int ch, chans = getNumCh();
    for (ch=0; ch < chans; ch++) {
        r1 = setGain(ch, volt_type, m_nvm->getLevelGainCor(ch, volt_type)); // write Gain to HW
        r2 = setOffset(ch, volt_type, m_nvm->getLevelOffsetCor(ch, volt_type)); // write Offset to HW
        result = result && r1 && r2;
    }
    return result;
}


//bool CSCDPIN96CardImp::setHistCapFailMode()
//{
//    UINT32 data = 0x01;
//    UINT32 addr= A_PG_HST_MOD_SOF;
//    UINT32 page= dpin96::Page_Omni_All;

//    if( writePageDPIN96Reg( page, addr, data )== false ){
//        return false;
//    }
//    return true;
//}


bool CSCDPIN96CardImp::forceOverrideDriver(csc::UINT32 grpNo)
{
    bool status = true;

    status = m_pPate->forceOverrideDriver(grpNo);
    if(status != true) {
        return false;
    }

    return true;
}

 
// Read back the fail status of given channel comparator from Omni. 
bool CSCDPIN96CardImp::getChanCmpFailStatus(csc::UINT32 chanNum, CSCControlFlags& failstatus)
{
  teVenusType dieIdType = getVenusType ( 0 ).getType ( );

  if( dieIdType == keVenus1 ||
      dieIdType == keVenus2 ) {
    int omniNum = 0;   // Omni number. zero or one
    csc::UINT32 readback = 0;
    CSCControlFlags hiCmpStatus = OFF;
    csc::UINT32 hiCmpBits = 0;
    CSCControlFlags loCmpStatus = OFF;
    csc::UINT32 loCmpBits = 0;
    //CSCControlFlags testStatus = PASS;
    csc::UINT32 ioDiagMapOffset = 0;
    
    // chan 0 to 47 on Omni_0, 48 to 95 on Omni_1 
    if(chanNum < dpin96::Num_Chans_On_Omni) {
        omniNum = 0;    // Omni_0
    }
    else {
        omniNum = 1;    // Omni_1
    }
    
    // Test Point: must write to Omni and IC VPM? 
    // Set VPM address. (set to A_CHAN_REG) 
    // Write to both Omnis and IC VPM. Not only Omnis to make sure all VPMs are sync. 
    //m_pKalosRT->w_rt_vp_set_vp(chanNum);
    ioDiagMapOffset = m_pVPM->getIO_DiagMapOffset();
    writeVPMChanReg(chanNum + ioDiagMapOffset); 

    // close window. TG_FMT_EXP_WIND, bit 4 = 0
    m_pRT->K2write(omniNum, R_TG_FMT_EXP_WIND, 0x0);
    // open window. TG_FMT_EXP_WIND, bit 4 = 1
    m_pRT->K2write(omniNum, R_TG_FMT_EXP_WIND, 0x10); 
    // close window. TG_FMT_EXP_WIND, bit 4 = 0
    //m_pKalosRT->w_K2write(omniNum, R_TG_FMT_EXP_WIND, 0x0);  
    // read window mode flipflops. bit0 to bit3    
    readback = m_pRT->K2maskRead(omniNum, R_TG_FMT_EXP_WIND, 0xF); 

    // close window. TG_FMT_EXP_WIND, bit 4 = 0 FOR TEST????
    m_pRT->K2write(omniNum, R_TG_FMT_EXP_WIND, 0x0);

    // reset omni vp pointer
    m_pRT->vp_set_vp(RT_VP_NULL);

    // Get high/low comparator status
    hiCmpBits = readback & 0x3;          // bit 0, 1 for high comparator
    loCmpBits = (readback >> 2) & 0x3;   // bit 2, 3 for low comparator
    
    if(hiCmpBits == 1) {     
      // bit0=1 => window open and high comparator is low. Pass
      hiCmpStatus = PASS;
    }
    else if(hiCmpBits == 2) {
      // bit1=1 => window open and high comparator is high. Fail
      hiCmpStatus = FAIL;
    }
    else {
      // high comparator glitched. What to do???
    }
    
    if(loCmpBits == 1) {
      // bit2=1 => window open and low comparator is low. Fail
        loCmpStatus = FAIL;
    }
    else if(loCmpBits == 2) {
      // bit2=0 => window open and low comparator is high. Pass
      loCmpStatus = PASS;
    }
    else {
      // low comparator glitched. what to do???
    }
    
    if(hiCmpStatus == PASS && loCmpStatus == PASS){         
      failstatus = PASS;
    }
    else {
      failstatus = FAIL;
    }
    
  } else {
    vector<UINT32> chanList;
    chanList.push_back( chanNum );
    if( m_pPate->getPPmuChanListFailStatus(&chanList, failstatus ) == false ){
      return false;
    }
  }
  return true;
}
    
bool CSCDPIN96CardImp::convertRawVMeasToPPmuVMeas(
    csc::UINT32 pinNum, 
    const double rawValue,
    const double range,
    double &result)
{
    //csc::UINT32 data = 0;
    double defaultGain = 1.0;
    double Vmid = 3.0;
    double defaultOffset = 0.0;
    //bool status = true;
    if (m_reloadCalValues) {
        m_ppmuMVGain[pinNum]     = m_nvm->getPpmuMVGainCor(pinNum);
        m_ppmuMVOffset[pinNum]   = m_nvm->getPpmuMVOffsetCor(pinNum);
        return true;
    }

    // Apply Pin PMU gain / offset. For now, only applies on 8v range
    if((range >= (pate::VRange_VR1_Val - pate::Data_Tolerence)) && 
       (range <= (pate::VRange_VR1_Val + pate::Data_Tolerence))) {
        // 8v range. Apply Cal factor
        result = (rawValue - Vmid) * m_ppmuMVGain[pinNum] + Vmid + m_ppmuMVOffset[pinNum];
    }
    else {    // must be 4v or 16v range. Apply default cal: gain = 1, offset = 0
        result = (rawValue - Vmid) * defaultGain + Vmid + defaultOffset;
        //result = rawValue * defaultGain + defaultOffset;
    }

    // Do boundary check. 
    // If result is out of the range by 10%, return pre-defined "INVALIDMEASVALUE".         
    // CR46276: comment out following codes since boundary check is done at CSCDPIN96Type
    //if((result >= (range + range * pate::MeasResultAccuracy)) || 
    //   (result <= ((-range) - (range * pate::MeasResultAccuracy)))) {
    //    result = INVALIDMEASVALUE;    
    //}

    return true;
}

// For now, no current cal factor.
bool CSCDPIN96CardImp::convertRawIMeasToPPmuIMeas(
    csc::UINT32 pinNum, 
    const double rawValue,
    const double range,
    const double forceVoltage,
    double &result)
{
    double unCalIMeas = 0.0;
    int irngCount = 0;

    // current measurement.
    // Converts voltage value to corresponding current value upon range.
	// 
	//      -IRange|---------------- I --------------| +IRange
    //                               ||
	//                               \/
	//        -1.0v|---------------- V --------------| +1.0v
    //measResult = dLogPtr->meas = tmpVal * 2 * rngValue / 2.0;                        
    unCalIMeas = rawValue * 2 * range / 2.0;
                    
    // Get force current gain/offset value
    if(((pate::IRange_IR0_Val - pate::Data_Tolerence) <= range ) && (range <= (pate::IRange_IR0_Val + pate::Data_Tolerence))) {
        // IR0 2.0uA range
        irngCount = 0;
    }
	else if(((pate::IRange_IR1_Val - pate::Data_Tolerence) <= range ) && (range <= (pate::IRange_IR1_Val + pate::Data_Tolerence))) {
        // IR1 8.0uA range
        irngCount = 1;
    }
	else if(((pate::IRange_IR2_Val - pate::Data_Tolerence) <= range ) && (range <= (pate::IRange_IR2_Val + pate::Data_Tolerence))) {
        // IR2 32.0uA range
        irngCount = 2;
    }
	else if(((pate::IRange_IR3_Val - pate::Data_Tolerence) <= range ) && (range <= (pate::IRange_IR3_Val + pate::Data_Tolerence))) {
        // IR3 128.0uA range
        irngCount = 3;
    }
    else if(((pate::IRange_IR4_Val - pate::Data_Tolerence) <= range ) && (range <= (pate::IRange_IR4_Val + pate::Data_Tolerence))) {
        // IR4 512.0uA range
        irngCount = 4;
    }
    else if(((pate::IRange_IR5_Val - pate::Data_Tolerence) <= range ) && (range <= (pate::IRange_IR5_Val + pate::Data_Tolerence))) {
        // IR5 2.0mA range
        irngCount = 5;
    }
    else if(((pate::IRange_IR6_Val - pate::Data_Tolerence) <= range ) && (range <= (pate::IRange_IR6_Val + pate::Data_Tolerence))) {
        // IR6 8.0mA range
        irngCount = 6;
    }
    else if(((pate::IRange_IR7_Val - pate::Data_Tolerence) <= range ) && (range <= (pate::IRange_IR7_Val + pate::Data_Tolerence))) {
        // IR7 32.0mA range
        irngCount = 7;
    }
    else {
        // Invalid range
        return false;
    }

    // Information from Emil:
    // CalIMeasResult = (MeasValue * IRng - Vmid) * MIgain[ch][ir] + MIoffset[ch][ir] + Vmid
    // where Vmid = TPO * Irange = 0 since TPO is equal to zero.
    // To simply above equation, we could use following one:
    // CalIMeasResult = (MeasValue * Irange) * MIgain[ch][ir] + MIoffset[ch][ir]
    double offsetCor =  m_ppmuMIOffset[irngCount][pinNum];
    double gainCor   =  m_ppmuMIGain[irngCount][pinNum];
    result = (unCalIMeas) * gainCor + offsetCor;
#if 0
    cout << "ch " << pinNum << " ofs " << offsetCor << " gn " << gainCor
         << " rawI " << unCalIMeas << " calI " << result << endl;
#endif

#if 0
    // This correction actually makes matters worse. 
    //      BJW, 2005-AUG-03
    result -= ( (forceVoltage - VLOAD_CMRR) * m_nvm->getPpmuMICmrrCor(pinNum) );
#endif
    
    // Do boundary check. 
    // If result is out of the range by 10%, return pre-defined "INVALIDMEASVALUE".     
    // CR46276: comment out following codes since boundary check is done at CSCDPIN96Type
    //if((result >= (range + range * pate::MeasResultAccuracy)) || 
    //   (result <= ((-range) - (range * pate::MeasResultAccuracy)))) {
    //    result = INVALIDMEASVALUE;    
    //}

    return true;
}



bool CSCDPIN96CardImp::hardwarePeekPokeTest()
{

    UINT32 addr     = A_BI_DPIN96_ID;
    UINT32 pageNum  = dpin96::Page_Omni_0;
    UINT32 oldData  = 0x0;
    UINT32 wrData   = 0x5;
    UINT32 rdData   = 0x0;

    // BI Testing
    readPageDPIN96Reg( pageNum, addr, oldData );
    writePageDPIN96Reg( pageNum,addr, 0x0 );
    writePageDPIN96Reg(pageNum, addr, wrData);
    readPageDPIN96Reg( pageNum, addr, rdData );
    if( wrData != rdData ) {
        return false;
    }
    writePageDPIN96Reg( pageNum, addr, oldData );


    // OMNI0 testing
    addr     = A_PG_LC0  ;
    pageNum  = dpin96::Page_Omni_0;
    wrData   = 0x6;
    readPageDPIN96Reg( pageNum, addr, oldData );
    writePageDPIN96Reg( pageNum,addr, 0x0 );
    writePageDPIN96Reg(pageNum, addr, wrData);
    readPageDPIN96Reg( pageNum, addr, rdData );
    if( wrData != rdData ) {
        return false;
    }
    writePageDPIN96Reg( pageNum, addr, oldData );

    return true;
}

bool CSCDPIN96CardImp::initPateStatus( bool fromSot )
{
    UINT32 allPinGrp   = dpin96::SIG_SysAll;

    // To avoid the voltage spike, pin pmu has to be turned off first in the following sequence, 5/1/06

    // Pin PMU on/off status: off
    m_pPate->turnOff(allPinGrp, true);

 // Pin PMU connect status: disconnect
    m_pPate->disconnectPPmu(allPinGrp);

    // disable comparator
    disableComparator(allPinGrp);

    // setForceLo
    m_pPate->setForceLo(allPinGrp);

    // disable driver. this call must be after setForceLo since setForceLo enables driver!!!
    m_pPate->driverDisable(allPinGrp);

    // disableVClamp
    m_pPate->disableVClamp(allPinGrp);

    if ( fromSot ) {
    // setDriveModeHiz
    m_pPate->setDriveModeHiZ(allPinGrp);
    } else {
	m_pPate->setDriverToSafeMode(allPinGrp, 0.0, 4.0);
    }

    // setForceMode to RFIM
    m_pPate->setForceMode(allPinGrp, RFIM);

    return true;
}


//##ModelId=4148DCD101BF
void CSCDPIN96CardImp::restorePPmuFICalData() 
{
    csc::UINT16 rngCount = 0;
    csc::UINT16 chanCount = 0;

    if (!m_reloadCalValues) {  // Do nothing if flag is not set.
        return;    
    }

    for (rngCount = 0; rngCount < pate::NUM_IR; rngCount++ ) {
        for(chanCount = 0; chanCount < dpin96::IC_VPM_IO_CHAN_NUM; chanCount++) {                
            m_ppmuFIOffsetCor[rngCount][chanCount] = m_nvm->getPpmuFIOffsetCor(chanCount, rngCount);
            m_ppmuFIGainCor[rngCount][chanCount] = m_nvm->getPpmuFIGainCor(chanCount, rngCount);
        }
    }
      
}

// "pinNum" includes pin from 0 to 95, and dpin96::VPM_BrdAllEvens, dpin96::VPM_BrdAllOdds, and dpin96::VPM_BrdAllPins
bool CSCDPIN96CardImp::setIRangeByPin(csc::UINT32 pinNum, pate::IRangeSelect rngSelect)
{
    bool status = true;

    status = m_pPate->setIRangeByPin(pinNum, rngSelect);
    if(status != true) {
        return false;
    }

    return true;
}


void CSCDPIN96CardImp::setApplyCalWithPpmuRangeChange( bool state, bool setToMidrange )
{
    m_applyCalWithPmuRangeChange = state;
    m_pPate->setApplyCalWithRangeChange ( state, setToMidrange );
}


bool CSCDPIN96CardImp::setPPmuIForceAllChnls( const double range, const double iForce)
{
    for ( csc::UINT32 pinNum = 0 ; pinNum < dpin96::IC_VPM_IO_CHAN_NUM; ++pinNum ) {
	if (!setPPmuIForce( pinNum, range, iForce)) return false;
    }

    return true;
}

bool CSCDPIN96CardImp::setPPmuIForce(csc::UINT32 pinNum, const double range, const double iForce)
{
    csc::UINT32 ioDiagMapOffset = 0;

    assert ( pinNum >= 0 && pinNum < dpin96::IC_VPM_IO_CHAN_NUM );

    ioDiagMapOffset = m_pVPM->getIO_DiagMapOffset();

    if ( m_pPate->writeIForce(pinNum + ioDiagMapOffset, iForce, range) != true ) {
	return false;
    }

    return setPpmuIrangeCal ( pinNum, range );
}

bool CSCDPIN96CardImp::setPPmuIForce(csc::SignalID sigID,
				     csc::ResID    resID,
				     const double  range,
				     const double  iForce)
{
    CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();
    csc::UINT32 grpID = pResMap->getGroupIDBySignal(sigID);

    if ( m_pPate->writeIForce( grpID, iForce, range) != true ) {
	return false;
    }

    VectorOfChannels vecOfChannels;
    ResourceMapUtil::getChannelsOfSigGroupOnAnInstrument( sigID, resID, vecOfChannels );

    VectorOfChannels::iterator itor = vecOfChannels.begin ( );

    for ( ; itor != vecOfChannels.end ( ); ++itor ) {
	if ( setPpmuIrangeCal ( *itor, range ) != true ) return false;
    }

    return true;
}

bool CSCDPIN96CardImp::setPpmuIrangeCal ( csc::UINT32  pinNum,
					  double       range)
{
    pate::IRangeSelect rngSelect;

    if ( m_pPate->validateIRange( range, rngSelect) == false ) {
	return false;
    }

    if(m_pinsRngSetting[pinNum] != rngSelect && m_applyCalWithPmuRangeChange != false ) { 

        csc::UINT16 gainValue = m_ppmuFIGainCor[rngSelect][pinNum];
        csc::UINT16 offsetValue = m_ppmuFIOffsetCor[rngSelect][pinNum];

	if ( m_pPate->writeIForceGainCor(pinNum, gainValue) == false ) return false;
	if ( m_pPate->writeIForceOffsetCor(pinNum, offsetValue) == false ) return false;
    }

        m_pinsRngSetting[pinNum] = rngSelect;  // Keep track on IRange setting on HW

    return true;
}

void CSCDPIN96CardImp::restorePPmuMICalData() 
{
    csc::UINT16 rngCount = 0;
    csc::UINT16 chanCount = 0;

    if (!m_reloadCalValues) {  // Do nothing if flag is not set.
        return;    
    }

    for (rngCount = 0; rngCount < pate::NUM_IR; rngCount++ ) {
        for(chanCount = 0; chanCount < dpin96::IC_VPM_IO_CHAN_NUM; chanCount++) {  
            m_ppmuMIGain[rngCount][chanCount] = m_nvm->getPpmuMIGainCor(chanCount, rngCount);
            m_ppmuMIOffset[rngCount][chanCount] = m_nvm->getPpmuMIOffsetCor(chanCount, rngCount);
        }
    }
}


bool CSCDPIN96CardImp::getADCConnectStatus (csc::UINT32 pinNum, CSCConnectStatus &connStatus)
{
    bool status = true;
    csc::UINT32 brdAddr = 0;
    csc::UINT32 data = 0;
    csc::UINT32 whichBankRly = 0;
    int ppmuBankRelayNum = 0;
    CSCConnectStatus pateADCconnStatus;

    // On Planet ATE, Central Registers -- read Moniter(Addr 0x70),  bit 2(Sel_Mon) upon the channel number.
    //                                           (chan0 or chan1); 
    // On Planet ATE, Central Registers -- read Monitor (addr 0x70), bit 0(Mon_OE) = 1
    // If not set, return DISCONNECT, otherwise, keep checking.
    status = m_pPate->getADCConnectStatus(pinNum, pateADCconnStatus); 
    if(status != true) {
        return false;
    }

    if(pateADCconnStatus == DISCONNECT) {
        connStatus = DISCONNECT;
        return true;
    }

    // DPIN96, read bank relay on IC_PE_GRP_SEL, corresponding bit upon channel numbers. 
    // Here, one bit controls 24 channels (12 pate).
    ppmuBankRelayNum = pinNum / 24;     
    whichBankRly = whichBankRly | (1 << ppmuBankRelayNum);   
    brdAddr = A_IC_PE_GRP_SEL; 
    data = 0;
    status = readPageDPIN96Reg(dpin96::Page_IC_0, brdAddr, data);
    if(status != true) {
        return false;
    }
    // If ppmu bank relay corresponding for given pin is open, means DISCONNECT.
    if(!(data & whichBankRly)) {
        connStatus = DISCONNECT;
        return true;    
    }

    // DPIN96, read ANS_ADC_IN_RLY_CNTL, bit 20, Monitor_to_ADCin state
    brdAddr = A_ANS_ADC_IN_RLY_CNTL;
    data = 0;
    status = readPageDPIN96Reg(dpin96::Page_IC_0, brdAddr, data);
    if(status != true) {
        return false;
    }
    // If MONITOR_TO_ADCIN relay is open, means DISCONNECT
    if(!(data & dpin96::MONITOR_TO_ADCIN)) {
        connStatus = DISCONNECT;
        return true;
    }
    
    // At this point, pin is conected to ADC.
    connStatus = CONNECT;
    
    return true;
}

void CSCDPIN96CardImp::readVectorTimingAttr(const VecMemAddr addr, UINT32& ulFSet, UINT32& ulTSet)
{
    UINT32 arrDRAMRec[CSCDPIN96DRAMField::getLinkedRecSize()];
    m_pVecBlkTrnsp->readControlData(addr, arrDRAMRec, dpin96::Page_MemCtrl_0);
    ulFSet = CSCDPIN96DRAMField::getFSet(arrDRAMRec);
    ulTSet = CSCDPIN96DRAMField::getTSet(arrDRAMRec);
}

void CSCDPIN96CardImp::writeVectorTimingAttr(const VecMemAddr addr, UINT32* pFSet, UINT32* pTSet)
{
    m_pVecBlkTrnsp->writeControlData((UINT32)addr, pFSet, pTSet, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// read a single vector across two memory controllers
void CSCDPIN96CardImp::readVectorData(const VecMemAddr addr, UINT32* buf)
{
    char* pBuf;
    pBuf = (char*)buf;
    int   bitMode  = 3;
    UINT32 vecSize = m_pVecBlkTrnsp->getBitMode_DriveSide_VecSize( bitMode );
    m_pVecBlkTrnsp->readVector((UINT32)addr, pBuf, vecSize, 1, CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC0_3bits);
    pBuf = (char*)(buf + CSCDPIN96DRAMField::getLinkedRecSize());
    m_pVecBlkTrnsp->readVector((UINT32)addr, pBuf, vecSize, 1, CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC1_3bits);
}


void CSCDPIN96CardImp::readVectorData( const csc::UINT32 startAddr, 
                                       const csc::UINT32 vecCount, 
                                       CSCCP_DrvDataCol *pDrvDataCol,
                                       std::vector<csc::ResID> vecResID, 
                                       std::vector<csc::Channel> vecChannel )
{
    int bitMode = 3;
    UINT32 vecSize = m_pVecBlkTrnsp->getBitMode_DriveSide_VecSize( bitMode );

    csc::UINT32 MAX_VEC_BUFF     = vecCount  * vecSize + 1;
    csc::UINT32 *pBuffOmni0 = new csc::UINT32 [MAX_VEC_BUFF];
    csc::UINT32 *pBuffOmni1 = new csc::UINT32 [MAX_VEC_BUFF];

    memset( pBuffOmni0, 0, vecCount * vecSize );
    memset( pBuffOmni1, 0, vecCount * vecSize );
 
    csc::UINT32  currVecIndex     = startAddr;
    char *pCharBuff0                = (char *)pBuffOmni0;
    char *pCharBuff1                = (char *)pBuffOmni1;
  
    csc::UINT32 currVecCount   = 0;
    csc::UINT32 offsetVecIndex = 0;
    csc::UINT32 lasVecIndex    = startAddr + vecCount;


    bool Omni0Read_flag = false;
    bool Omni1Read_flag = false;
    vector<csc::Channel>::const_iterator chan_iter;
    for( chan_iter  =  vecChannel.begin();
         chan_iter !=  vecChannel.end();
         ++chan_iter ) {
        if( *chan_iter > 47 ){
            Omni1Read_flag = true;
        } else {
            Omni0Read_flag = true;
        }
    }


    for( currVecIndex = startAddr;
         currVecIndex < lasVecIndex;   ) {

        currVecCount = vecCount - offsetVecIndex;
        if( currVecCount > MAX_DCM_VEC_PER_READ)
            currVecCount = MAX_DCM_VEC_PER_READ;


        if( Omni0Read_flag ) {
            m_pVecBlkTrnsp->readVector( (UINT32) currVecIndex, pCharBuff0, vecSize, currVecCount,
                                        CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC0_3bits );  
        }
        if( Omni1Read_flag ) {
	  m_pVecBlkTrnsp->readVector( (UINT32) currVecIndex, pCharBuff1, vecSize, currVecCount,
				      CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC1_3bits );  
        }                        
	
        ResID resID = 0;
        setSlotInResID(resID, m_uiSlot);
	
	
        CSCCP_VecDataCol vecDataCol;
	/*
	m_pVecBlkTrnsp->convDrvDataBuf( pBuffOmni0, 
					pBuffOmni1, 
					currVecCount,
					vecResID,
					vecChannel,
					vecDataCol,
					offsetVecIndex);
	*/


        //m_pVecBlkTrnsp->convVecDataBuf( resID, pBuffOmni0, pBuffOmni1, currVecCount, 
        //                                vecResID, vecChannel, vecDataCol, offsetVecIndex);
       
        //START_FUNC_TIMER(0) 		
	m_pTG->updateFromHardware();
	//STOP_FUNC_TIMER("6427updateFromHardware", 0) 
        m_pTG->convVecDataToDrvData( &vecDataCol, pDrvDataCol );
	
	
        currVecIndex    += currVecCount;
        offsetVecIndex  += currVecCount;
    }
    delete []pBuffOmni0;
    delete []pBuffOmni1;   
}

void CSCDPIN96CardImp::readScanVectorData(const VecMemAddr addr,
  csc::Channel channel, UINT32 *buf)
{
    char *pBuf = reinterpret_cast<char*>(buf);
    int bitMode = 3;
    UINT32 vecSize = m_pVecBlkTrnsp->getBitMode_DriveSide_VecSize(bitMode);
    m_pVecBlkTrnsp->readVector(static_cast<UINT32>(addr), pBuf, vecSize, 1,
	  channel < 48
	  ? CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC0_3bits
	  : CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC1_3bits);
}

void CSCDPIN96CardImp::writeScanVectorData(const VecMemAddr addr,
  csc::Channel channel, UINT32 *buf)
{
    char *pBuf = reinterpret_cast<char*>(buf);
    int bitMode = 3;
    UINT32 vecSize = m_pVecBlkTrnsp->getBitMode_DriveSide_VecSize(bitMode);
    m_pVecBlkTrnsp->loadVector(static_cast<UINT32>(addr), pBuf, vecSize, 1,
	  channel < 48
	  ? CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC0_3bits
	  : CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC1_3bits);
}

void CSCDPIN96CardImp::getDPIN96VMCInstruction(const csc::VecMemAddr addr,
					       enum CSC::DMD::DPIN96VMCOpCode& opCode, 
					       csc::UINT32& operand)
{
	opCode = VMCNoOp;
	operand = 0;

	UINT32 arrDRAMRec[CSCDPIN96DRAMField::getLinkedRecSize()];
	m_pVecBlkTrnsp->readControlData(addr, arrDRAMRec, dpin96::Page_MemCtrl_0);
	CSCDPIN96PVB::OpCode opc = CSCDPIN96DRAMField::getVMCOpCode(arrDRAMRec);
	switch (opc) {
	  case CSCDPIN96PVB::Inc:
		opCode = Inc;
		break;
	  case CSCDPIN96PVB::Return:
		opCode = Repeat;
		break;
	  case CSCDPIN96PVB::ScanInc:
		// Unused???
		break;
	  case CSCDPIN96PVB::ScanRpt:
		opCode = ScanRepeat;
		break;
	  case CSCDPIN96PVB::LoopStart1:
		opCode = LoopStart1;
		break;
	  case CSCDPIN96PVB::LoopStart2:
		opCode = LoopStart2;
		break;
	  case CSCDPIN96PVB::Jump:
		opCode = Jump;
		break;
	  case CSCDPIN96PVB::CondJump:
		opCode = CJump;
		break;
	  case CSCDPIN96PVB::LoopEnd1:
		opCode = LoopEnd1;
		break;
	  case CSCDPIN96PVB::LoopEnd2:
		opCode = LoopEnd2;
		break;
	  case CSCDPIN96PVB::CLoad:
		// Unused???
		break;
	  case CSCDPIN96PVB::Trigger:
		opCode = Trigger;
		break;
	  case CSCDPIN96PVB::Eval:
		opCode = Eval;
		break;
	  case CSCDPIN96PVB::Exit:
		opCode = Exit;
		break;
	  default:
		break;
	}
	if (opCode != VMCNoOp) {
		operand = CSCDPIN96DRAMField::getRepeatCount(arrDRAMRec);
	}
}

void CSCDPIN96CardImp::setDPIN96VMCInstruction(const csc::VecMemAddr addr,
					       enum CSC::DMD::DPIN96VMCOpCode opCode,
					       csc::UINT32 operand,
					       enum CSC::DMD::DPIN96VMCCond cond)

{
	UINT32 arrDRAMRec0[CSCDPIN96DRAMField::getLinkedRecSize()];
	UINT32 arrDRAMRec1[CSCDPIN96DRAMField::getLinkedRecSize()];
	m_pVecBlkTrnsp->readControlData(addr, arrDRAMRec0, dpin96::Page_MemCtrl_0);
	m_pVecBlkTrnsp->readControlData(addr, arrDRAMRec1, dpin96::Page_MemCtrl_1);
	CSCDPIN96PVB::CondOpCode condCode = CSCDPIN96PVB::UnCond;
	if (cond != CSC::DMD::UnCond) {
	    switch (cond) {
	    case ResumeTrig:
		condCode = CSCDPIN96PVB::ResumeTrig;
		break;
	    case CondSeqF:
		condCode = CSCDPIN96PVB::CondSeqF;
		break;
	    case CondEval:
		condCode = CSCDPIN96PVB::CondEval;
		break;
	    }

	    CSCDPIN96DRAMField::setVMCCond(arrDRAMRec0, condCode);
	    CSCDPIN96DRAMField::setVMCCond(arrDRAMRec1, condCode);
	    
	}
	switch (opCode) {
	  case VMCNoOp:
	  case Inc:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::Inc);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::Inc);
		break;
	  case Repeat:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::Return);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::Return);
		break;
	  case LoopStart1:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::LoopStart1);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::LoopStart1);
		break;
	  case FrmLoopHead1:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::FrmLoopHead1);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::FrmLoopHead1);
		break;
	  case LoopEnd1:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::LoopEnd1);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::LoopEnd1);
		break;
	  case LoopStart2:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::LoopStart2);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::LoopStart2);
		break;
	  case FrmLoopHead2:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::FrmLoopHead2);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::FrmLoopHead2);
		break;
	  case LoopEnd2:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::LoopEnd2);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::LoopEnd2);
		break;
 	  case ScanRepeat:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::ScanRpt);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::ScanRpt);
		break;
 	  case ScanInc:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::ScanInc);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::ScanInc);
		break;
	  case Jump:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::Jump);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::Jump);
		break;
	  case Trigger:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::Trigger);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::Trigger);
		break;
	  case Eval:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::Eval);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::Eval);
		break;
	  case CJump:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::CondJump);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::CondJump);
		break;
	  case SetFlag:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::SetFlag);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::SetFlag);
		break;
	  case ClearFlag:
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::ClearFlag);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::ClearFlag);
		break;
          case Exit: 
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec0, CSCDPIN96PVB::Exit);
		CSCDPIN96DRAMField::setVMCOpCode(arrDRAMRec1, CSCDPIN96PVB::Exit);
		break;

	}
	CSCDPIN96DRAMField::setRepeatCount(arrDRAMRec0, operand);
	CSCDPIN96DRAMField::setRepeatCount(arrDRAMRec1, operand);
	m_pVecBlkTrnsp->writeControlData(addr, arrDRAMRec0, dpin96::Page_MemCtrl_0);
	m_pVecBlkTrnsp->writeControlData(addr, arrDRAMRec1, dpin96::Page_MemCtrl_1);
}

void CSCDPIN96CardImp::getWaveSchemeBySite( const csc::UINT32 siteNum, 
					    const csc::CycleCount startCyc,
					    const csc::CycleCount cycCnt,
					    const csc::VecMemAddr startVecAddr,
					    const csc::VecMemAddr vecCnt,
					    std::vector<csc::SignalID> &vecElementalSigID,
					    std::vector<csc::ResID> &vecResID,
					    vector<csc::Channel> &vecChannel,
					    CSCWaveSchemePerSite *&pSchemePerSite )
{
  
  
  int bitMode = 3;
  UINT32 vecSize = m_pVecBlkTrnsp->getBitMode_DriveSide_VecSize( bitMode );
  
  // Note need cycle calculator to convert Cyc to address
  csc::UINT32 vecCount  = vecCnt;

  csc::UINT32 MAX_VEC_BUFF     = vecCount  * vecSize + 1;
  csc::UINT32 *pBuffOmni0 = new csc::UINT32 [MAX_VEC_BUFF];
  csc::UINT32 *pBuffOmni1 = new csc::UINT32 [MAX_VEC_BUFF];
  
  memset( pBuffOmni0, 0, vecCount * vecSize );
  memset( pBuffOmni1, 0, vecCount * vecSize );

  
  csc::UINT32  currVecIndex     = 0;
  char *pCharBuff0                = (char *)pBuffOmni0;
  char *pCharBuff1                = (char *)pBuffOmni1;
  
  csc::UINT32 currVecCount   = 0;
  csc::UINT32 offsetVecIndex = 0;
  csc::UINT32 lasVecIndex    = startVecAddr + vecCount;

  bool Omni0Read_flag = false;
  bool Omni1Read_flag = false;
 
  vector<csc::Channel>::const_iterator chan_iter;
  
  for( chan_iter  =  vecChannel.begin();
       chan_iter !=  vecChannel.end();
       ++chan_iter ) {
    if( *chan_iter > 47 ){
      Omni1Read_flag = true;
    } else {
      Omni0Read_flag = true;
    }
  }
  
//#define GET_WAVE_SCHEME_DEBUG
#ifdef GET_WAVE_SCHEME_DEBUG
	char  strBuff[256];
	char* pTempData;
	fstream fOut0;
	fstream fOut1;
	fstream fOut2;
    fstream fOut3;
	fOut0.open("OMNI_0.txt", fstream::out);
	fOut1.open("OMNI_1.txt", fstream::out); 
	fOut2.open("serviceWave.txt",fstream::out);
	fOut3.open("serviceVecData.txt",fstream::out);
    int index0 =0;
    int index1 =0;
#endif

  UINT32 currCyc = startCyc;
  for( currVecIndex = startVecAddr;
       currVecIndex < lasVecIndex;   ) {
    
    currVecCount = vecCount - offsetVecIndex;
    if( currVecCount > MAX_DCM_VEC_PER_READ)
      currVecCount = MAX_DCM_VEC_PER_READ;

#ifdef GET_WAVE_SCHEME_DEBUG
    cout << "ServicesRead::currVecIndex=" << currVecIndex << endl;
    cout << "ServicesRead::currVecCount=" << currVecCount << endl;
#endif

    if( Omni0Read_flag ) {
      m_pVecBlkTrnsp->readVector( (UINT32) currVecIndex, pCharBuff0, vecSize, currVecCount,
				  CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC0_3bits );  
	  COSMOS_ABORT_CHECK("DPIN-VectorRead", "");
    }
    if( Omni1Read_flag ) {
      m_pVecBlkTrnsp->readVector( (UINT32) currVecIndex, pCharBuff1, vecSize, currVecCount,
				  CSCDPIN96VecBlkTrnsp_RevC::KeLD_DPIN96_VectorType_MC1_3bits );  
	  COSMOS_ABORT_CHECK("DPIN-VectorRead", "");
    }
                            
    
    ResID resID = 0;
    setSlotInResID(resID, m_uiSlot);
    csc::InstrumentTypeID instTypeID = createInstrumentTypeID( csc::keInstrumentType_DPin96, 0 );
    setInstrumentIDInResID( resID, instTypeID );

#ifdef GET_WAVE_SCHEME_DEBUG
    cout << "ServicesConvVecDataBuff::currVecCount= " << currVecCount << endl;
    cout << "ServicesConvVecDataBuff::startCyc    = " << startCyc << endl;
#endif

    CSCCP_VecDataCol vecDataCol;
    m_pVecBlkTrnsp->convDrvDataBuf( pBuffOmni0,
				    pBuffOmni1,
				    currVecCount,
				    vecResID,
				    vecChannel,
				    vecDataCol,
				    startCyc,
				    cycCnt   );


    unsigned long long usrStartCyc=pSchemePerSite->getStartCyc();
	unsigned long long usrEndCyc=pSchemePerSite->getEndCyc();
	unsigned long long usrCurCyc=0;
	//cout<<"usrStartCyc="<<usrStartCyc<<",usrEndCyc="<<usrEndCyc<<endl;
	CSCCP_VecDataCol usrVecDataCol;
	CSCCP_VecData *pVecDataImp ;
    for( usrCurCyc = usrStartCyc; usrCurCyc <= usrEndCyc; ++usrCurCyc) {
		pVecDataImp=vecDataCol.getCycCntVecData( usrCurCyc);
		if(pVecDataImp!=0) {
		  CSCCP_VecData *pUsrVecData = new CSCCP_VecData(*pVecDataImp);
		  //cout<<"CSCCP_VecDataCol::insertVecData New="<<pUsrVecData <<endl;
		  usrVecDataCol.insertVecData( usrCurCyc, pUsrVecData );
		}
		else {
			cout<<"usrCurCyc="<<usrCurCyc<<"can't find CSCCP_VecData"<<endl;
		}
    }
 
    
    //START_FUNC_TIMER(0) 	
    m_pTG->updateFromHardware(vecChannel);
    //STOP_FUNC_TIMER("updateFromHardware", 0) 



#ifdef DEBUG_MULTI_WAVE
    vector<csc::Channel>::const_iterator chanIter;
    for( chanIter =  vecChannel.begin();
	 chanIter != vecChannel.end();
	 ++chanIter ) {
      cout << "channel= " << showbase << hex << *chanIter << endl;
    }
  
    vector<csc::ResID>::const_iterator resID_iter;
    for( resID_iter = vecResID.begin();
	 resID_iter != vecResID.end();
	 ++resID_iter ) {
      cout << "res_id = " << showbase << hex << *resID_iter << endl;

    }
#endif

    m_pTG->convVecDataToWaveScheme( siteNum, 
				    &usrVecDataCol, 
				    vecElementalSigID, 
				    vecChannel, 
				    pSchemePerSite );    

    
#ifdef GET_WAVE_SCHEME_DEBUG
    fOut3 << vecDataCol << endl;

    std::vector<csc::SignalID>::iterator iterSig;
    
    for( iterSig = vecElementalSigID.begin(); 
	 iterSig != vecElementalSigID.end();
	 ++iterSig ) {
      fOut2 << pSchemePerSite->print( fOut2, startCyc, startCyc + cycCnt, *iterSig);
    }

    csc::UINT32 *pLong;
    if( Omni0Read_flag ) {
      index0 = currVecIndex;
      pLong = (csc::UINT32 *)pCharBuff0;
      fOut0 << showbase << hex;
      for( int i=0; i < currVecCount; i++ ){
	for( int j=0; j <  dpin96::VMC_VLC_CACHE_SIZE; j++ ) {
	  fOut0 << "index " << index0 << "\t Data="<< showbase << hex << *pLong << endl; 
	  pLong++;
	}
	index0++;
      } 
    }
    
    if( Omni1Read_flag ) {
      index1 = currVecIndex;
      pLong = (csc::UINT32 *)pCharBuff1;
      fOut1 << showbase << hex;
      for( int i=0; i < currVecCount; i++ ){
	for( int j=0; j <  dpin96::VMC_VLC_CACHE_SIZE; j++ ) {
	  fOut1 << "index=" << index1 << "\t Data="<< showbase << hex << *pLong << endl; 
	  pLong++;
	}
	index1++;
      }
    } 
#endif // GET_WAVE_SCHEME_DEBUG
   
    currVecIndex    += currVecCount;
    offsetVecIndex  += currVecCount;
    
    currCyc += currVecCount;         
	usrVecDataCol.clear();
    vecDataCol.clear();
  }
  delete []pBuffOmni0;
  delete []pBuffOmni1;   

#ifdef GET_WAVE_SCHEME_DEBUG
  fOut0.close();
  fOut1.close();
  fOut2.close();
  fOut3.close();
#endif  
}

void CSCDPIN96CardImp::setVmcLoadAddress( unsigned int vmcStartAddress )
{
}


void CSCDPIN96CardImp::writeLoopCount(const VecMemAddr addr, UINT32 uiLoopCount)
{
    if (m_pVecBlkTrnsp->isVMC())
    {
	UINT32 arrDRAMRec[CSCDPIN96DRAMField::getLinkedRecSize()];
	m_pVecBlkTrnsp->readControlData(addr, arrDRAMRec, dpin96::Page_MemCtrl_0);
        CSCDPIN96PVB::OpCode opc = CSCDPIN96DRAMField::getVMCOpCode(arrDRAMRec);
        switch (opc)
        {
        case (CSCDPIN96PVB::Return):
        case (CSCDPIN96PVB::LoopStart1):
        case (CSCDPIN96PVB::LoopStart2):
        case (CSCDPIN96PVB::ScanRpt):
            uiLoopCount -= 2; //  loop count on DPIN96 is shifted by 2
            break;
        default:
            break;
        }
    }
    m_pVecBlkTrnsp->writeControlData((UINT32)addr, 0, 0, &uiLoopCount, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void CSCDPIN96CardImp::readLoopCount(const VecMemAddr addr, UINT32& uiLoopCount)
{
	uiLoopCount = 0;
	enum CSC::DMD::DPIN96VMCOpCode opCode;
	csc::UINT32 operand;
	getDPIN96VMCInstruction(addr, opCode, operand);
	switch (opCode) {
	  case Repeat:
	  case LoopStart1:
	  case LoopStart2:
	  case ScanRepeat:
		uiLoopCount = operand + 2;
		break;
	  default:
		break;
    }
}


bool CSCDPIN96CardImp::isIdle(const csc::VecMemAddr addr)
{
    UINT32 arrDRAMRec[CSCDPIN96DRAMField::getLinkedRecSize()];
    m_pVecBlkTrnsp->readControlData(addr, arrDRAMRec, dpin96::Page_MemCtrl_0);
    return  CSCDPIN96DRAMField::getIdleBit(arrDRAMRec) == 1;
}

bool CSCDPIN96CardImp::isLoopStart(const csc::VecMemAddr addr)
{
	enum CSC::DMD::DPIN96VMCOpCode opCode;
	csc::UINT32 operand;
	getDPIN96VMCInstruction(addr, opCode, operand);
	return opCode == Repeat || opCode == LoopStart1 || opCode == LoopStart2;
}

bool CSCDPIN96CardImp::isLoopEnd(const csc::VecMemAddr addr)
{
	bool loopEnd = false;
	enum CSC::DMD::DPIN96VMCOpCode opCode;
	csc::UINT32 operand;
	getDPIN96VMCInstruction(addr, opCode, operand);
	if (opCode == Repeat) {
		loopEnd = true;
	} else if (addr > 0) {
		getDPIN96VMCInstruction(addr - 1, opCode, operand);
		if (opCode == LoopEnd1 || opCode == LoopEnd2) {
			loopEnd = true;
		}
	}
	return loopEnd;
}

bool CSCDPIN96CardImp::isScan(const csc::VecMemAddr addr)
{
	enum CSC::DMD::DPIN96VMCOpCode opCode;
	csc::UINT32 operand;
	getDPIN96VMCInstruction(addr, opCode, operand);
	return opCode == ScanRepeat;
}

void CSCDPIN96CardImp::getICSBits(const VecMemAddr addr, UINT32& uiICS)
{
    UINT32 arrDRAMRec[CSCDPIN96DRAMField::getLinkedRecSize()];
    m_pVecBlkTrnsp->readControlData(addr, arrDRAMRec, dpin96::Page_MemCtrl_0);
    uiICS = CSCDPIN96DRAMField::getICS(arrDRAMRec);
}

void CSCDPIN96CardImp::setICSBits(const VecMemAddr addr, bool* pIBit, bool* pCBit, bool* pSBit)
{
    UINT32 arrDRAMRec[CSCDPIN96DRAMField::getLinkedRecSize()];
    m_pVecBlkTrnsp->readControlData(addr, arrDRAMRec, dpin96::Page_MemCtrl_0);
    UINT32 uiICS = CSCDPIN96DRAMField::getICS(arrDRAMRec);
    if (pIBit)
    {
        if (*pIBit)
            uiICS |= 0x4;
        else
            uiICS &= 0xFFFFFFFB;
    }
    if (pCBit)
    {
        if (*pCBit)
            uiICS |= 0x2;
        else
            uiICS &= 0xFFFFFFFD;
    }
    if (pSBit)
    {
        if (*pSBit)
            uiICS |= 0x1;
        else
            uiICS &= 0xFFFFFFFE;
    }
    m_pVecBlkTrnsp->writeControlData((UINT32)addr, 0, 0, 0, &uiICS, 0, 0, 0, 0, 0, 0, 0, 0);
}

void CSCDPIN96CardImp::hardwareVersionInfo()
{
#if 0 && DEBUG_MODE 
    UINT32 uiRev   = 0;
    UINT32 uiVer   = 0;
    UINT32 uiBuild = 0;
    cout << showbase << dec << endl;
    cout << "Slot " << getSlot() << "\tInstrument DPIN96 " << endl;
     
    cout << noshowbase << dec;
    getBI_FW_Rev(uiRev, uiVer, uiBuild);
    cout << "BI Firmware Version= " << setw(2) << uiRev << "." << setw(2) << uiVer << ".";
    cout <<  setw(2) << uiBuild << endl;

    getIC_FW_Rev(uiRev, uiVer, uiBuild);
    cout << "IC Firmware Version= " << setw(2) << uiRev << "." << setw(2) << uiVer << ".";
    cout <<  setw(2) << uiBuild << endl;

    getMCVersion( 0, uiRev, uiVer, uiBuild );
    cout << noshowbase << dec;
    cout << "MC_0 Firmware Version= " << setw(2) << uiRev << "." << setw(2) << uiVer << ".";
    cout <<  setw(2) << uiBuild << endl;

    getMCVersion( 1, uiRev, uiVer, uiBuild );
    cout << noshowbase << dec;
    cout << "MC_1 Firmware Version= " << setw(2) << uiRev << "." << setw(2) << uiVer << ".";
    cout <<  setw(2) << uiBuild << endl;
#endif
}


void CSCDPIN96CardImp::getIC_FW_Rev(csc::UINT32 &major, csc::UINT32 &minor, csc::UINT32 &build)
{
    UINT32 data= 0x0;
    UINT32 addr= A_IC_FW_REV;
    UINT32 page= dpin96::Page_IC_0;
    readPageDPIN96Reg( page, addr, data );
    data = data & M_IC_FW_REV;    

    major   = (data >> 16 ) & 0xFF;
    minor   = (data >>  8 ) & 0xFF;
    build = data & 0xFF;     
}


void CSCDPIN96CardImp::getBI_FW_Rev(csc::UINT32 &major, csc::UINT32 &minor, csc::UINT32 &build)
{
    UINT32 data= 0x0;
    UINT32 addr= A_BI_FW_REV;
    UINT32 page= dpin96::Page_IC_0;
    readPageDPIN96Reg( page, addr, data );
    data = data & M_BI_FW_REV;     

    major   = (data >> 16 ) & 0xFF;
    minor   = (data >>  8 ) & 0xFF;
    build = data & 0xFF;    
}

void CSCDPIN96CardImp::getMCVersion( csc::UINT32  mc_num,
				     csc::UINT32& uiRev,
				     csc::UINT32& uiVer,
				     csc::UINT32& uiBuild)
{
    UINT32 uiData  = getMCVersion( mc_num );
    uiRev   = (uiData >> 16 ) & 0xFF;
    uiVer   = (uiData >>  8 ) & 0xFF;
    uiBuild = uiData & 0xFF;
}

csc::UINT32 CSCDPIN96CardImp::getMCVersion(csc::UINT32 mc_num )
{
    UINT32 data;
    UINT32 addr= A_VMC_FW_REV;
    UINT32 page= dpin96::Page_MemCtrl_0;

    switch( mc_num ){
    case 0: page = dpin96::Page_MemCtrl_0; break;
    case 1: page = dpin96::Page_MemCtrl_1; break;
    default: assert( mc_num == 0 || mc_num == 1); page = dpin96::Page_MemCtrl_0; break; 
    }

    readPageDPIN96Reg( page, addr , data );
    return data;
}


void CSCDPIN96CardImp::enableCaptureSegments(const vector<VecMemAddr> &addrList)
{
    // m_pVecBlkTrnsp->clearControlCache();
    m_pVecBlkTrnsp->enable_enhanced_dcm_filter();
    m_pVecBlkTrnsp->setDataCaptureMarker(addrList, true);        
}

void CSCDPIN96CardImp::disableCaptureSegments(const vector<VecMemAddr> &addrList)
{
    m_pVecBlkTrnsp->setDataCaptureMarker(addrList, false);
}


void CSCDPIN96CardImp::enableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
                                             const vector<VecMemAddr> &endAddrList )
{
  //UINT32 uiFC_Start = 0x1;
  //UINT32 uiFC_End   = 0x1;
  
  // Note::writeControlData is read modified write function, so passing 0 (NULL) won't
  //       update DRAM content 
  //vector<VecMemAddr>::const_iterator startIter;
  //vector<VecMemAddr>::const_iterator endIter;
  
  // m_pVecBlkTrnsp->clearControlCache();

  // Fail Capture mode by FC Field
  //m_pVecBlkTrnsp->setFailCaptureMode( 2 );
  m_pVecBlkTrnsp->enable_enhanced_dcm_filter();
  
  /*Move this part to class DPIN96VecBlkTrnsp_RevC in function setEnableDataCaptureMarker - Eric 
  for( startIter = startAddrList.begin(), endIter = endAddrList.begin();
       startIter != startAddrList.end();
       ++startIter, ++endIter ){    
    
    m_pVecBlkTrnsp->writeControlData((UINT32)(*startIter), 0, 0, 0, 0, 0, &uiFC_Start, 0, 0, 0, 0);
    m_pVecBlkTrnsp->writeControlData((UINT32)(*endIter), 0, 0, 0, 0, &uiFC_End, 0, 0, 0, 0, 0);
  }
  
  // fix for firmware MC FPGA 1.1.4 to 1.1.8
  
  UINT32 uiCycTypeData = 0x1;
  for( startIter = startAddrList.begin(), endIter = endAddrList.begin();
       startIter != startAddrList.end();
       ++startIter, ++endIter ){  
    for( UINT32 uiAddr = (UINT32) (*startIter); uiAddr <= (UINT32) (*endIter);
	 uiAddr++ ){
      m_pVecBlkTrnsp->writeControlData(uiAddr, 0, 0, 0, 0, 0, 0, 0, 0, &uiCycTypeData, 0 );
    }
  } 
  
  // Note: No scramble table will be created this function
  */
  m_pVecBlkTrnsp->setEnableDataCaptureMarker(startAddrList, endAddrList);

}

void CSCDPIN96CardImp::enableCaptureSegments(const vector<VecMemAddr> &startAddrList,
                                             const vector<VecMemAddr> &endAddrList,
                                             const vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                             const vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList)
{
                                                                                                                                                 
  // m_pVecBlkTrnsp->clearControlCache();
                                                                                                                                                 
  // use VMC mode for FC_START/FC_END and DC_START_DC_END
  //m_pVecBlkTrnsp->setFailCaptureMode( 2 );
  m_pVecBlkTrnsp->enable_enhanced_dcm_filter();
                                                                                                                                                 
  m_pVecBlkTrnsp->setEnableDataCaptureMarker(startAddrList, endAddrList, captureModeList, captureMatchCycleList );
                                                                                                                                                 
}


void CSCDPIN96CardImp::disableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
                                             const vector<VecMemAddr> &endAddrList )
{


    //UINT32 uiFC_Start = 0x0;
    //UINT32 uiFC_End   = 0x0;

    // Note::writeControlData is read modified write function, so passing 0 (NULL) won't
    //       update DRAM content 
    //vector<VecMemAddr>::const_iterator startIter;
     //vector<VecMemAddr>::const_iterator endIter;

     //m_pVecBlkTrnsp->setFailCaptureMode( 0 ); //Eric Added to support DCM 
     /*Move this part to class DPIN96VecBlkTrnsp_RevC in function setDisableDataCaptureMarker - eric 
     for( startIter = startAddrList.begin(), endIter = endAddrList.begin();
          startIter != startAddrList.end();
          ++startIter, ++endIter ){    

          m_pVecBlkTrnsp->writeControlData((UINT32)(*startIter), 0, 0, 0, 0, 0, &uiFC_Start, 0, 0, 0, 0, 0, 0);
          m_pVecBlkTrnsp->writeControlData((UINT32)(*endIter), 0, 0, 0, 0, &uiFC_End, 0, 0, 0, 0, 0, 0, 0);
     }*/
    
     m_pVecBlkTrnsp->setDisableDataCaptureMarker(startAddrList, endAddrList);
     // delete DCM scramble table
     if( m_arrMasks ) {
         delete []m_arrMasks;
         m_arrMasks = 0;
     }
#if 0
     // update DCM Omni Read flag
     m_bDCMOmni1Read_flag = false;
     m_bDCMOmni1Read_flag = false;
#endif

}

void CSCDPIN96CardImp::disableCaptureSegments(const vector<VecMemAddr> &startAddrList,
                                             const vector<VecMemAddr> &endAddrList,
                                             const vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                             const vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList)
{
     m_pVecBlkTrnsp->setDisableDataCaptureMarker(startAddrList, endAddrList, captureModeList, captureMatchCycleList);
}


void CSCDPIN96CardImp::setCaptureStorePtr(csc::VecMemAddr vecAddr )
{
  m_captureStoreAddr = vecAddr;
  m_pVecBlkTrnsp->setCaptureStorePtr( vecAddr );
}

csc::VecMemAddr CSCDPIN96CardImp::getCaptureStorePtr()
{
  // vmc0 and vmc1 has same capture store ptr
  // we read from vmc_0
  return (m_pVecBlkTrnsp->getCaptureStorePtr( 0 ));
}

csc::UINT32 CSCDPIN96CardImp::getCaptureCycleCount()
{
    return( m_pVecBlkTrnsp->getCaptureCycleCount() );    
}

csc::UINT32 CSCDPIN96CardImp::getFailedCycleCount(csc::UINT32 chanNum)
{
    if (chanNum < (dpin96::IC_VPM_IO_CHAN_NUM / 2)) {
        return( m_pVecBlkTrnsp->getCaptureCount_FC(0) ); // from OMNI 0   
    } else {
        return( m_pVecBlkTrnsp->getCaptureCount_FC(1) ); // from OMNI 1   
    }
}

csc::UINT32 CSCDPIN96CardImp::getCapturedCycleCount_DC(csc::UINT32 chanNum)
{
    if (chanNum < (dpin96::IC_VPM_IO_CHAN_NUM / 2)) {
        return( m_pVecBlkTrnsp->getCaptureCount_DC(0) ); // from OMNI 0   
    } else {
        return( m_pVecBlkTrnsp->getCaptureCount_DC(1) ); // from OMNI 1   
    }
}

csc::UINT32 CSCDPIN96CardImp::getCapturedCycleCount_TOTAL(csc::UINT32 chanNum)
{
    if (chanNum < (dpin96::IC_VPM_IO_CHAN_NUM / 2)) {
        return( m_pVecBlkTrnsp->getCaptureCount_TOTAL(0) ); // from OMNI 0   
    } else {
        return( m_pVecBlkTrnsp->getCaptureCount_TOTAL(1) ); // from OMNI 1   
    }
}


void CSCDPIN96CardImp::getCaptureDataBySite( const csc::UINT32 startAddr, 
					     const csc::UINT32 userVecCount, vector<unsigned long long> &data,
					     vector<csc::ResID> vecResID, vector<csc::Channel> vecChannel,
					     CSCDCMMode dcmMode )
{
    //csc::UINT32 vecCount = size;
   
    //START_FUNC_TIMER(0);
    csc::UINT32 MAX_USER_DCM_BUFF_SIZE  = (userVecCount + 1 ) * 2;
    unsigned long long *pBuffOmni0 = new unsigned long long[MAX_USER_DCM_BUFF_SIZE];
    unsigned long long *pBuffOmni1 = new unsigned long long[MAX_USER_DCM_BUFF_SIZE];

    memset( pBuffOmni0, 0, MAX_USER_DCM_BUFF_SIZE * sizeof(unsigned long long));
    memset( pBuffOmni1, 0, MAX_USER_DCM_BUFF_SIZE * sizeof(unsigned long long));

    csc::UINT32  currVecIndx      = startAddr;
    csc::UINT32  offsetVecIndex   = 0;
    char *pCharBuff0                = (char *)pBuffOmni0;
    char *pCharBuff1                = (char *)pBuffOmni1;
    bool Omni0Read_flag             = false;
    bool Omni1Read_flag             = false;


    vector<csc::Channel>::const_iterator chan_iter;
    for( chan_iter  =  vecChannel.begin();
         chan_iter !=  vecChannel.end();
         ++chan_iter ) {
        if( *chan_iter > 47 ){
            Omni1Read_flag = true;
        } else {
            Omni0Read_flag = true;
        }
    }
    data.clear();
    data.reserve(userVecCount);
//#undef DCP_DEBUG
//#define DCP_DEBUG
#ifdef DCP_DEBUG
	char  strBuff[256];
	char* pTempData;
	fstream fOut0;
	fstream fOut1;
	fOut0.open("OMNI_0.txt", fstream::out);
	fOut1.open("OMNI_1.txt", fstream::out); 
    int index0 =0;
    int index1 =0;
#endif

    //int indexBuff =0;

    offsetVecIndex   = 0;
    currVecIndx      = startAddr;    

    int bitMode = 3;
    UINT32 vecSize = m_pVecBlkTrnsp->getBitMode_Capture_VecSize( bitMode );

    // vmc only operation
    if( m_pVecBlkTrnsp->isVMC() ) {
      m_pVecBlkTrnsp->flush_now_capture_store_cache();
    }
    
    if( userVecCount > MAX_DCM_VEC_PER_READ ) { 
      // multiple read required
      
      do {
	
	//memset( pBuffOmni0, 0, MAX_USER_DCM_BUFF_SIZE);
	//memset( pBuffOmni1, 0, MAX_USER_DCM_BUFF_SIZE);
	if( Omni0Read_flag ) {
	  m_pVecBlkTrnsp->readCaptureMemVector( (UINT32) currVecIndx, pCharBuff0, 
						vecSize, MAX_DCM_VEC_PER_READ, 
						CSCDPIN96VecBlkTrnsp_RevC::KeCap_DPIN96_VectorType_MC0_3bits );
	}
	if( Omni1Read_flag ) {
	  m_pVecBlkTrnsp->readCaptureMemVector( (UINT32) currVecIndx, pCharBuff1, 
						vecSize, MAX_DCM_VEC_PER_READ, 
						CSCDPIN96VecBlkTrnsp_RevC::KeCap_DPIN96_VectorType_MC1_3bits );
	}
	convCaptureBuf(pBuffOmni0, pBuffOmni1, MAX_DCM_VEC_PER_READ, vecResID, vecChannel, data, offsetVecIndex);
	
	currVecIndx    += MAX_DCM_VEC_PER_READ;
	offsetVecIndex += MAX_DCM_VEC_PER_READ;
	
	//#undef DCP_DEBUG
#ifdef DCP_DEBUG
	unsigned long long *pLongLong;
	if( Omni0Read_flag ) {
	  pLongLong = (unsigned long long *)pCharBuff0;
	  fOut1 << showbase << hex;
	  for( int i=0; i < MAX_DCM_VEC_PER_READ; i++ ){
	    fOut0 << "index " << index0 << "\t Data="<< showbase << hex << *pLongLong << endl; 
	    index0++;
	    pLongLong++;
	  }
	} 
	
	if( Omni1Read_flag ) {
	      pLongLong = (unsigned long long *)pCharBuff1;
	      fOut1 << showbase << hex;
	      for( int i=0; i < MAX_DCM_VEC_PER_READ; i++ ){
		fOut1 << "index=" << index1 << "\t Data="<< showbase << hex << *pLongLong << endl; 
		index1++;
		pLongLong++;
	      }
	} 
#endif //DCP_DEBUG
	
	
      } while ( (offsetVecIndex+ MAX_DCM_VEC_PER_READ) <= userVecCount );
      
      // the last buffer
      long remainVecCnt =  userVecCount - offsetVecIndex ;
      if( remainVecCnt > 0 ){
	
	//memset( pBuffOmni0, 0, MAX_USER_DCM_BUFF_SIZE);
	//memset( pBuffOmni1, 0, MAX_USER_DCM_BUFF_SIZE);
	
	  if( Omni0Read_flag ) {
	    m_pVecBlkTrnsp->readCaptureMemVector( (UINT32) currVecIndx, pCharBuff0, 
						  vecSize,  remainVecCnt, 
						  CSCDPIN96VecBlkTrnsp_RevC::KeCap_DPIN96_VectorType_MC0_3bits );
	  }
	  if( Omni1Read_flag ) {
	    m_pVecBlkTrnsp->readCaptureMemVector( (UINT32) currVecIndx, pCharBuff1, 
						  vecSize, remainVecCnt, 
						  CSCDPIN96VecBlkTrnsp_RevC::KeCap_DPIN96_VectorType_MC1_3bits );
	  }
	  //#undef DCP_DEBUG
#ifdef DCP_DEBUG
	  unsigned long long *pLongLong;
	  if( Omni0Read_flag ) {
	    pLongLong = (unsigned long long *)pCharBuff0;
	    fOut0 << "Destination Buffer Addr = " << showbase << hex << pLongLong << endl;
	    for( int i=0; i < remainVecCnt; i++ ){
	      fOut0 << "index=" << index0 << " Data\t"<< showbase << hex << *pLongLong << endl; 
	      index0++;
	      pLongLong++;
	    }
	  } 
	  
	  if( Omni1Read_flag ) {
	    pLongLong = (unsigned long long *)pCharBuff1;
	    fOut1 << "Destination Buffer Addr = " << showbase << hex << pLongLong << endl;
	    for( int i=0; i < remainVecCnt; i++ ){
	      fOut1 << "index=" << index1 << " Data\t"<< showbase << hex << *pLongLong << endl;
	      index1++;
	      pLongLong++;
	    }
	  } 
#endif //DCP_DEBUG
	  convCaptureBuf(pBuffOmni0, pBuffOmni1, remainVecCnt, vecResID, vecChannel, data, offsetVecIndex);
        }         

	
    } else {
      // no multiple read required
      
      if( Omni0Read_flag ) {
	m_pVecBlkTrnsp->readCaptureMemVector( (UINT32) startAddr, pCharBuff0, 
					      vecSize, userVecCount, 
					      CSCDPIN96VecBlkTrnsp_RevC::KeCap_DPIN96_VectorType_MC0_3bits );
      }
      if( Omni1Read_flag ) {
	m_pVecBlkTrnsp->readCaptureMemVector( (UINT32) startAddr, pCharBuff1, 
					      vecSize, userVecCount, 
					      CSCDPIN96VecBlkTrnsp_RevC::KeCap_DPIN96_VectorType_MC1_3bits );
      }
      //START_FUNC_TIMER( 0 )
      convCaptureBuf(pBuffOmni0, pBuffOmni1, userVecCount, vecResID, vecChannel, data, offsetVecIndex);         
         //STOP_FUNC_TIMER("CSCDPIN96CardImp::convCaptureBuf", 0)
      

      //#undef DCP_DEBUG
#ifdef DCP_DEBUG
      unsigned long long *pLongLong;
      if( Omni0Read_flag ) {
	fOut0 << showbase << hex;
	pLongLong = (unsigned long long *)pCharBuff0;
	fOut0 << "Destination Buffer Addr = " << showbase << hex << pLongLong << endl;
	for( int i=0; i < userVecCount; i++ ){
	  fOut0 << "index=" << index0 << " Data\t"<< showbase << hex << *pLongLong << endl; 
	  index0++;
	  pLongLong++;
	}
      } 
      
      if( Omni1Read_flag ) {
	fOut1 << showbase << hex;
	pLongLong = (unsigned long long *)pCharBuff1;
	fOut1 << "Destination Buffer Addr = " << showbase << hex << pLongLong << endl;
	for( int i=0; i < userVecCount; i++ ){
	  fOut1 << "index=" << index1 << " Data\t"<< showbase << hex <<*pLongLong << endl;
	  index1++;
	  pLongLong++;
/	}
      } 
#endif //DCP_DEBUG
      
    }
    delete []pBuffOmni0;
    delete []pBuffOmni1;   
    //STOP_FUNC_TIMER("CSCDPIN96CardImp::getCaptureDataBySite", 0)

}


void CSCDPIN96CardImp::getCaptureDataBySite( const csc::UINT32 startAddr, 
                                             const csc::UINT32 userVecCount, 
					     csc::UINT32 *data,
                                             std::vector<csc::ResID> vecResID, 
                                             std::vector<csc::Channel> vecChannel,  
                                             const CSCDCMMode dcmMode,
					     const CSC::Services::DCMFilterMode filterMode,
					     const CSC::Services::DCMRecordSize recSize,
					     const csc::UINT32 scrambleBitCount_Row,
					     const csc::UINT32 scrambleBitCount_Column,
					     const csc::UINT32 scrambleBitCount_IO
					     )
{
  //csc::UINT32 vecCount = size;
  
  //START_FUNC_TIMER(0);

  if( m_pVecBlkTrnsp->isVMC() ) {
    m_pVecBlkTrnsp->flush_now_capture_store_cache();
  }  
  
  if( dcmMode == DCM_HW ) { 
    
    UINT32 maxSiteNum = 1;
    UINT32 mc_num     = 0;
    if( createHardDCMScrambleTbl( vecResID, 
				  vecChannel,
				  maxSiteNum,
				  mc_num ) == false ) {
      CSCErrorDCMScrambleTable e("DCM Scramble Table creation error" );
      e.setFormattedMessage( e.getFormat(), "" );
      THROW_FORMAT(e);
    }

    if( runHW_DCM_Scram_Xfer(startAddr,  
                             userVecCount, 
                             data, 
                             mc_num, 
                             CSC::Services::DCM_SCRAMBL_48BIT,
                             filterMode, 
                             recSize, 
                             false ) == false ) {
      // throw excpetion
      CSCErrorDCMTransferExecution e("DCM Transfer Execution error");
      e.setFormattedMessage(e.getFormat(), "");
      THROW_FORMAT(e);

    }
    return;
  }
  
  // create software scramble
  UINT32 maxSiteNum = 1;	
  if( m_arrMasks ) {
    delete []m_arrMasks;
    m_arrMasks = 0;
  }
  m_arrMasks = new VectorMask[vecResID.size()];
  createSoftDCMScrambleTbl( vecResID, vecChannel, maxSiteNum, m_arrMasks );
  
  vector<unsigned long long> vecData;
  vector<unsigned long long>::iterator vecIter;
  getCaptureDataBySite( startAddr, 
			userVecCount, 
                        vecData,
			vecResID,
			vecChannel,
			dcmMode );
  
  csc::UINT32 chanCnt = vecChannel.size();
  csc::UINT32 dataMask= 0;
  for( csc::UINT32 i=0; i < chanCnt; i++ ) {
    dataMask = dataMask | ( 1 << i);
  }
  
  
  //#define _DEBUG_CONV_CAPTURE_BUF
#ifdef _DEBUG_CONV_CAPTURE_BUF  
  fstream fOut;
  fOut.open("convCaptureBuf.txt", fstream::out);
  fOut << "dataMask= " << hex << showbase << dataMask << endl;
  for( vecIter =  vecData.begin();
       vecIter != vecData.end();
       ++vecIter ) {  
    fOut << hex << showbase << *vecIter << endl;
  }
  fOut.close();
#endif

  csc::UINT32 *pTemp  = data;
  for( vecIter =  vecData.begin();
       vecIter != vecData.end();
       ++vecIter ) {
    *pTemp = (*vecIter) &  dataMask;
    pTemp++;
  }
  vecData.clear();


}

void CSCDPIN96CardImp::getFCMDataBySite( std::vector<csc::SignalID> vecSigID,
					 std::vector<csc::ResID> vecResID, 
					 std::vector<csc::Channel> vecChannel,
					 CSCDF_FailDataCol *pFailDataCol)
{

 
  UINT32 *pData0;
  UINT32 vecData0Num;
  UINT32 *pData1;
  UINT32 vecData1Num;
  UINT32 *pTempData;
  UINT32 FILTER_FAIL_DATA_TYPE = 0x208000 | dpin96::VMC_FILTER_TYPE_ERROR_ONLY;
  UINT32 mc_num;
  for( mc_num =0; mc_num < dpin96::OMNI_COUNT; mc_num++ ) {
    UINT32 failCount = m_pVecBlkTrnsp->getCaptureCount_FC( mc_num );
    UINT32 storePtr   = m_pVecBlkTrnsp->getCaptureStorePtr( mc_num );
    UINT32 dataCount = storePtr - m_captureStoreAddr;
    m_pVecBlkTrnsp->reset_vmc_dcm_csr();        
    m_pVecBlkTrnsp->set_DCM_range_start( m_captureStoreAddr, mc_num );	// bturner: changed 0 to m_captureStoreAddr
    m_pVecBlkTrnsp->set_DCM_range_stop( failCount+ storePtr, mc_num );  // bturner: should we be adding failCount ???
                                                                        //   may be harmless if nothing follows in
                                                                        //   capture memory

    // CGEN start search
    m_pVecBlkTrnsp->set_vmc_dcm_csr( FILTER_FAIL_DATA_TYPE );

    // wait for search ?
    UINT32 hitCount = m_pVecBlkTrnsp->get_vmc_dcm_hit_count( mc_num );

    switch( mc_num ) {
    case 0:
      vecData0Num = hitCount;
      pData0 = new UINT32[(hitCount+1) * dpin96::VMC_CLC_CACHE_SIZE]; 
      pTempData = pData0;
      break;
    case 1:
      vecData1Num = hitCount;
      pData1 = new UINT32[(hitCount+1) * dpin96::VMC_CLC_CACHE_SIZE];
      pTempData = pData1;
      break;
    }
  
    // get fail data only
    run_DCM_96Bit_Xfer( m_captureStoreAddr,     // bturner: changed 0 to m_captureStoreAddr
			failCount+ dataCount,   // bturner: changed storePtr to dataCount; should we be adding failCount ???
			pTempData,
			mc_num,
			2 );
  
  }

  reconcile_FCM( vecSigID,
		 vecResID,  
		 vecChannel, 
		 pData0,
		 vecData0Num,
		 pData1, 
		 vecData1Num,
		 pFailDataCol );

  delete []pData0;
  delete []pData1;
}

void CSCDPIN96CardImp::getCaptureData_96bit_BySite( const csc::UINT32 startAddr, 
						    const csc::UINT32 userVecCount, 
						    csc::UINT32 *pData,
						    csc::UINT32 &dataSize,
						    std::vector<csc::ResID> &vecResID, 
						    std::vector<csc::Channel> &vecChannel )
{


}


void CSCDPIN96CardImp::getPeriodByVecMem( csc::CycleCount cycOffset,
					  std::vector<csc::VecMemAddr>& vecCycMemAddr,
					  CSCWaveSchemePerSite *&pSchemePerSite )
{
  vector<VecMemAddr>::const_iterator iter;
  double periodResolution =  m_pTG->getTGResolution();
  pSchemePerSite->setPeriodResolution( periodResolution );  
  CSCWaveSchemeCycleCollection *pCycleCol= pSchemePerSite->getCycleCollection();

  if( pCycleCol ) {
  csc::UINT64 i;
  for( iter =  vecCycMemAddr.begin(), i=0;
       iter != vecCycMemAddr.end();
       ++iter, i++ ) {
    
    UINT32     tSet    = m_pVecBlkTrnsp->getTset( *iter, 0 );
    UINT32     period  = 0;
    CycleCount currCyc = cycOffset + i;    
    CSCWaveSchemePerCycle *pSchemeCycle = pCycleCol->getPerCycle( currCyc );
    if( pSchemeCycle ) {
#if 0
     // Note: period is multiple of periodResolution=1.9532125E-11;
    period= m_pTG->getPeriodRawVal(tSet ); // Programmed Waveform only
    cout <<"  cycle= " << currCyc <<"\tTset= " << tSet << "\tperiod = " << showbase << period << endl;
    pSchemeCycle->setPeriod( period ); 
#endif
	csc::PeriodValue period_db;
	// Note: period is in raw value (hwVal * resolution)
	getPeriodHiRes( (int)tSet, period_db);
	//cout << "native period= " << period << "\t";
	//cout << "pre period = " << period_db << "\tperiodResolution= " << periodResolution << endl;
	UINT32 periodVal = (UINT32) (period_db / periodResolution + 0.5);
	//cout << "getPeriodByVecMem: cycle= " << currCyc;
	//cout << "\tTSet= " << tSet << "\tperiodVal = " << showbase << periodVal << endl;
	pSchemeCycle->setPeriod( periodVal);
      }
    }
  } // if pCycleCol

}


void CSCDPIN96CardImp::getTsetFset(csc::VecMemAddr starrAddr, csc::VecMemAddr endAddr,
                                   std::set<std::pair<csc::UINT32, csc::UINT32> >& setTsetFset )
{
    csc::VecMemAddr vecAddr;
    setTsetFset.clear();
    std::set<csc::UINT32> tmpTseFset;
    std::set<csc::UINT32>::iterator itSet;
    UINT32 uiTsetFset;
    for (vecAddr = starrAddr; vecAddr < endAddr; ++vecAddr)
    {
        m_pVecBlkTrnsp->getTsetFset(vecAddr, 0, uiTsetFset);
        tmpTseFset.insert(uiTsetFset);
    }

    for(itSet = tmpTseFset.begin(); itSet != tmpTseFset.end(); ++itSet)
    {
        setTsetFset.insert(make_pair(((*itSet)>>8) & 0xff, (*itSet) & 0xff  ) );
    }

}


void CSCDPIN96CardImp::getActualWaveSchemeBySite( const csc::UINT32 siteNum,
						  csc::VecMemAddr startAddr, 
						  csc::VecMemAddr vecCount, 
						  std::vector<csc::SignalID> &vecElementalSigID,
						  std::vector<csc::ResID> &vecResID, 
						  std::vector<csc::Channel> &vecChannel,
						  std::vector<double> &vecLevels,
						  double deltaTime,
						  csc::UINT32 nSample,
						  csc::CycleCount startCyc,
						  csc::CycleCount cycSize,
						  CSCWaveSchemePerSite *&pSchemePerSite
						  )
{

  UINT32 *pData0=0;
  UINT32 *pData1=0;
  UINT32 *pTempData;
  UINT32 mc_num;

  bool bOmni0 = false;
  bool bOmni1 = false;

  //m_pVecBlkTrnsp->flush_now_capture_store_cache(); //flush the last DCM  to DRAM
  vector<Channel>::const_iterator chanIter;
  for( chanIter =  vecChannel.begin();
       chanIter != vecChannel.end();
       ++chanIter ) {
    if( *chanIter >= dpin96::Num_Chans_On_Omni ) {
      bOmni1= true;
    } else {
      bOmni0= true;
    }
  }

  for( mc_num =0; mc_num < dpin96::OMNI_COUNT; mc_num++ ) {
#ifdef DMD_DCM_TIME_MEASUREMENT
   START_FUNC_TIMER(10) 
#endif
     COSMOS_ABORT_CHECK("DPIN-VectorRead", "");
    switch( mc_num ) {
    case 0:
      pData0 = new UINT32[(vecCount+1) * dpin96::VMC_CLC_CACHE_SIZE]; 
      memset( pData0, 0, (vecCount+1) * dpin96::VMC_CLC_CACHE_SIZE );
      pTempData = pData0;
      if( bOmni0 ) {
	run_DCM_96Bit_Xfer( startAddr,
			    vecCount,
			    pTempData,
			    mc_num,
			    0 );  
      }
      break;
    case 1:
      pData1 = new UINT32[(vecCount+1) * dpin96::VMC_CLC_CACHE_SIZE];
      memset( pData1, 0, (vecCount+1) * dpin96::VMC_CLC_CACHE_SIZE );
      pTempData = pData1;
      if( bOmni1 ) {
    run_DCM_96Bit_Xfer( startAddr,
			vecCount,
			pTempData,
			mc_num,
			0 );  
  }
      break;
    }    
#ifdef DMD_DCM_TIME_MEASUREMENT
STOP_FUNC_TIMER("CSCDPIN96CardImp::run_DCM_96Bit_Xfer", 10)
#endif
  }

//#define _DEBUG_ACTUAL_RAW
#ifdef _DEBUG_ACTUAL_RAW
  fstream fOut_0;
  fstream fOut_1;
  UINT32 i;
  char myBuff[64];
  if(  bOmni0 ) {
    sprintf(myBuff, "raw_slot_%d_mc_0.txt", (int)m_uiSlot);
    fOut_0.open( myBuff,  ios_base::out );
  pTempData = pData0;
  fOut_0 << "vecCount= " << vecCount << endl; 
  for( i=0; i < (vecCount+1); i++ ) {
    if( i % 3 == 0 ) {
      fOut_0 << pTempData << "\t";
    }
    fOut_0 << showbase << hex << setw(12) << *pTempData << "\t";

    if( i % 3 == 2 ) {
      fOut_0 << endl;
    }
    pTempData++;
  }
  fOut_0.close();
  }

  if(  bOmni1 ) { 
    sprintf(myBuff, "raw_slot_%d_mc_1.txt", (int)m_uiSlot);
    fOut_1.open( myBuff,  ios_base::out );
  pTempData = pData1;
  fOut_1 << "vecCount= " << vecCount << endl; 
  for( i=0; i < (vecCount+1); i++ ) {
    if( i % 4 == 0 ) {
      fOut_1 << pTempData << "\t";
    }
    fOut_1 << showbase << hex << *pTempData << "\t";

    if( i % 4 == 3 ) {
      fOut_1 << endl;
    }
    pTempData++;
  }
  fOut_1.close();
  }
#endif

#ifdef DMD_DCM_TIME_MEASUREMENT
START_FUNC_TIMER(11)
#endif
  COSMOS_ABORT_CHECK("DPIN-VectorRead", "");
  CSCDM_ChanData *pChanData = new CSCDM_ChanData;
  convActualWaveBuf( pData0,  pData1, vecCount, 
		     vecElementalSigID,
		     vecResID, 
		     vecChannel,
		     vecLevels,
		     deltaTime,
		     nSample,
		     startCyc,
		     cycSize,
		     pChanData);
		     
  COSMOS_ABORT_CHECK("DPIN-VectorRead", "");

#ifdef DMD_DCM_TIME_MEASUREMENT
STOP_FUNC_TIMER("CSCDPIN96CardImp::convActualWaveBuf", 11)
#endif

#ifdef DMD_DCM_TIME_MEASUREMENT
START_FUNC_TIMER(12)
#endif
  pChanData->convWaveScheme( vecElementalSigID,
			     vecResID,
			     vecChannel,
			     startCyc,
			     cycSize,
			     pSchemePerSite );

 if(pData0){
  delete []pData0;
  pData0=0;
 }
 if(pData1){
  delete []pData1;
  pData1=0;
 }
 if(pChanData){
  delete pChanData;
  pChanData=0;
 }

#ifdef DMD_DCM_TIME_MEASUREMENT
STOP_FUNC_TIMER("CSCDPIN96CardImp::convWaveScheme", 12)
#endif

}


void CSCDPIN96CardImp::convActualWaveBuf( csc::UINT32 *pData0, csc::UINT32 *pData1,
					  csc::VecMemAddr vecCount,
					  std::vector<csc::SignalID> &vecElementalSigID,
					  std::vector<csc::ResID> &vecResID,
					  std::vector<csc::Channel> &vecChannel,
					  std::vector<double> &vecLevels,
					  double deltaTime,
					  csc::UINT32 nSample,
					  csc::CycleCount startCyc,
					  csc::CycleCount cycSize,
					  CSCDM_ChanData *&pDM_ChanData)
  
{


#ifdef DMD_DCM_TIME_MEASUREMENT
START_FUNC_TIMER(31)
#endif
 convActualWaveBuf_static_new( pData0, 
					      pData1,
					      vecCount,
					      vecResID,
					      vecChannel,
					      vecLevels,
					      deltaTime,
					      nSample,
					      startCyc,
					      cycSize,
					      pDM_ChanData );

#ifdef DMD_DCM_TIME_MEASUREMENT
STOP_FUNC_TIMER("CSCDPIN96CardImp::convActualWaveBuf_static", 31)
#endif

#if 0
  vector<Channel>::const_iterator chanBefIter;
  vector<ResID>::const_iterator vecResIDIter= vecResID.begin();
  for( chanBefIter =  vecChannel.begin();
       chanBefIter != vecChannel.end();
       ++chanBefIter ) {
    char tempBuff[64];
    sprintf( tempBuff, "B_ResID0x%xChan%dSample%dCycSize%d.txt",*vecResIDIter,*chanBefIter,nSample,cycSize );
    //sprintf( tempBuff, "wave_before_chan_%d.txt", *chanBefIter );
    fstream fWave;
    fWave.open( tempBuff, ios_base::out );
    fWave << pDM_ChanData->print( fWave, *chanBefIter );
    fWave.close();
  }
#endif


#ifdef DMD_DCM_TIME_MEASUREMENT
START_FUNC_TIMER(32)
#endif
  pDM_ChanData->optimizeEvent();
#ifdef DMD_DCM_TIME_MEASUREMENT
STOP_FUNC_TIMER("pDM_ChanData->optimizeEvent", 32)
#endif

#if 0
#ifdef DMD_DCM_TIME_MEASUREMENT
START_FUNC_TIMER(33)
#endif
  vector<Channel>::const_iterator chanAftIter;
  vector<ResID>::const_iterator ResIDAfterIter= vecResID.begin();
  for( chanAftIter =  vecChannel.begin();
       chanAftIter != vecChannel.end();
       ++chanAftIter ) {
    char tempBuff[64];
    sprintf( tempBuff, "A_ResID0x%xChan%dSample%dCycSize%d.txt",*ResIDAfterIter,*chanAftIter,nSample,cycSize);
    //sprintf( tempBuff, "wave_before_chan_%d.txt", *chanBefIter );
    fstream fWave;
    fWave.open( tempBuff, ios_base::out );
    fWave << pDM_ChanData->print( fWave, *chanAftIter );
    fWave.close();
  }

#ifdef DMD_DCM_TIME_MEASUREMENT
STOP_FUNC_TIMER("A_ResIDChanSampleCycSize.txt", 33)
#endif
#endif

}


void CSCDPIN96CardImp::convActualWaveBuf_static_new( csc::UINT32 *pData0, csc::UINT32 *pData1,
						 csc::VecMemAddr vecCount,
						 std::vector<csc::ResID> &vecResID,
						 std::vector<csc::Channel> &vecChannel,
						 std::vector<double> &vecLevels,
						 double deltaTime,
						 csc::UINT32 nSample,
						 csc::CycleCount startCyc,
						 csc::CycleCount cycSize,
						 CSCDM_ChanData *&pDM_ChanData
						 )
{

  bool bOmni0 = false;
  bool bOmni1 = false;

  vector<Channel>::iterator chanIter;
  vector<UINT32 *> vecPtr0_A; // VMC_0 level A
  vector<UINT32 *> vecPtr0_B; // VMC_0 level B
  vector<UINT32 *> vecPtr1_A; // VMC_1 level A
  vector<UINT32 *> vecPtr1_B; // VMC_1 level B
  
  csc::CycleCount realCycCnt;
  csc::CycleCount  minSizeDCM=64;
  csc::CycleCount  mod= cycSize/minSizeDCM;
  if(cycSize%minSizeDCM) mod++;
  realCycCnt= minSizeDCM*mod;
  //cout<<"convActualWaveBuf_static_new:cycCnt="<<cycSize<<"\t realCycCnt="<<realCycCnt<<endl;
  //unsigned char *pDataChar2 = (unsigned char *) pData0 + nSample * cycSize * dpin96::VMC_CLC_CACHE_SIZE * 4;
  //unsigned char *pDataChar3 = (unsigned char *) pData1 + nSample * cycSize * dpin96::VMC_CLC_CACHE_SIZE * 4;
  unsigned char *pDataChar2 = (unsigned char *) pData0 + nSample * realCycCnt * dpin96::VMC_CLC_CACHE_SIZE * 4;
  unsigned char *pDataChar3 = (unsigned char *) pData1 + nSample * realCycCnt * dpin96::VMC_CLC_CACHE_SIZE * 4;

  UINT32 *pData2 = (UINT32 *)pDataChar2;
  UINT32 *pData3 = (UINT32 *)pDataChar3;
  
  csc::UINT32 i; 
  int j, k;
  unsigned char *pTempChar;
  for( i=0; i < nSample; i++ ) {
    pTempChar = (unsigned char *) pData0 + i * realCycCnt * dpin96::VMC_CLC_CACHE_SIZE * 4;
    vecPtr0_A.push_back( (UINT32 *)pTempChar );
    pTempChar = (unsigned char *) pData1 + i * realCycCnt * dpin96::VMC_CLC_CACHE_SIZE * 4;
    vecPtr1_A.push_back( (UINT32 *)pTempChar );
    pTempChar = (unsigned char *) pData2 + i * realCycCnt * dpin96::VMC_CLC_CACHE_SIZE * 4;
    vecPtr0_B.push_back( (UINT32 *)pTempChar );
    pTempChar = (unsigned char *)  pData3 + i * realCycCnt * dpin96::VMC_CLC_CACHE_SIZE * 4;
    vecPtr1_B.push_back( (UINT32 *)pTempChar );
  }

  vector<UINT32 *>::const_iterator iterA;
  vector<UINT32 *>::const_iterator iterB;

//#define _DEBUG_ACTUALWAVE_
#ifdef _DEBUG_ACTUALWAVE_
  fstream fPtrWave;
  char tempBuff[64];
  sprintf( tempBuff, "wavePtr.txt" );
  fPtrWave.open( tempBuff, ios_base::out );
  vector<UINT32 *>::const_iterator iterPtr0_A;
  vector<UINT32 *>::const_iterator iterPtr0_B;
  UINT32 iterCnt =0;
  for( iterPtr0_A = vecPtr0_A.begin(), iterPtr0_B = vecPtr0_B.begin();
       iterPtr0_A != vecPtr0_A.end();
       ++iterPtr0_A, ++iterPtr0_B ) {
    fPtrWave << dec << showbase << iterCnt << "\t";
    fPtrWave << dec << showbase << *iterPtr0_A << "\t";
    fPtrWave << dec << showbase <<  *iterPtr0_B  << endl;

    iterCnt++;
  }
  fPtrWave.close();

#endif

  pDM_ChanData->setDeltaTime( deltaTime );
  csc::CycleCount cyc;
  UINT32 *pCurrA, *pCurrB;
  UINT32 *pCurrBlk_A, *pCurrBlk_B;
  UINT32 dataA, dataB;
  UINT32 currChan;
  UINT32 mask;
  UINT32 eventEnum,currEvent=1,preEvent=1; // Trans_Unkown;
  UINT32 deltaT;

  for( chanIter =  vecChannel.begin();chanIter != vecChannel.end();++chanIter ) {
    if( *chanIter >= dpin96::Num_Chans_On_Omni ) {
      bOmni1= true;
      bOmni0= false;
      if((*chanIter-48) >=32){
          j=1;
          k=(*chanIter-48)-32;
      }
      else {
          j=0;
          k=*chanIter-48;
      }
    } else {
      bOmni0= true;
      bOmni1= false;
      if(*chanIter >=32) {
          j=1;
          k=*chanIter-32;
      }
      else {
          j=0;
          k=*chanIter;
      }
    }
    //cout<<"chan="<<*chanIter<<",j="<<j<<",k="<<k<<endl;

    for( cyc =startCyc; cyc <startCyc+cycSize; cyc++ ) {
  //}
  // 1st VMC
    if(  bOmni0 ) {
        deltaT = 1; //deltaT should be 1 base number
        for( iterA =  vecPtr0_A.begin(), iterB = vecPtr0_B.begin();iterA != vecPtr0_A.end();iterA++, iterB++ ) {
            pCurrBlk_A = *iterA;
            pCurrBlk_B = *iterB;
            if(j==0){	
	    // cyc is one base number
                pCurrA = pCurrBlk_A + (UINT32) (cyc - startCyc ) * 3; 
                pCurrB = pCurrBlk_B + (UINT32) (cyc - startCyc ) * 3;
            }
            else{
                pCurrA = pCurrBlk_A + (UINT32) (cyc - startCyc) * 3 + 1;
                pCurrB = pCurrBlk_B + (UINT32) (cyc - startCyc) * 3 + 1;
            }
 
            mask  = 1;
            dataA = *pCurrA & (mask << k );
            dataB = *pCurrB & (mask << k );
            dataA = (dataA >> k ) & 0x1;
            dataB = (dataB >> k ) & 0x1;
	      
	      // Note pass -> 0 and fail -> 1
            if( (dataA== 0) && (dataB== 0) ){
		// dataA pass and dataB pass
                eventEnum = 0; // Tran_L
            } else if( (dataA== 0) && (dataB== 1) ){
		// dataA pass and dataB fail
                eventEnum = 1; // Trans_Unkown  //2, Tran_M
            } else if( (dataA== 1) && (dataB== 0) ){
		// dataA fail and dataB pass
                eventEnum = 2; // Tran_M
            } else if( (dataA== 1) && (dataB== 1) ){
		// dataA fail and dataB fail
                eventEnum = 3;   // Trans_H
            } else {
                cerr << "Error:: CSCDPIN96CardImp::convActualWaveBuf_static_new" << endl;
            }
	      // insert data into data structure
      currChan = j * 32 + k;
      //cout<<"1st  VMC currChan="<<currChan<<"cyc="<<cyc<<",deltaT="<< deltaT<<",eventEnum="<<eventEnum<<endl;
         currEvent=eventEnum;
         if((deltaT==1) ||(currEvent!=preEvent)){
              //cout<<"1stVMC log currChan="<<currChan<<"cyc="<<cyc<<",deltaT="<< deltaT<<",eventEnum="<<eventEnum<<endl;
              pDM_ChanData->setData( currChan, cyc, deltaT, eventEnum ); 
              preEvent=currEvent;
         }
         deltaT++;
        }// iterA 
     } //bOmni0
  // 2nd VMC
    if(  bOmni1 ) {
        deltaT = 1;
        for( iterA =  vecPtr1_A.begin(), iterB = vecPtr1_B.begin();iterA != vecPtr1_A.end();iterA++, iterB++ ) {
             pCurrBlk_A = *iterA;
             pCurrBlk_B = *iterB;
      //  Note 48 bit per channel data is from bit0 to 47.
             if(j==0 ) {
                 pCurrA = pCurrBlk_A + (UINT32) (cyc - startCyc ) * 3; 
                 pCurrB = pCurrBlk_B + (UINT32) (cyc - startCyc ) * 3;
             }
             else{
                 pCurrA = pCurrBlk_A + (UINT32) (cyc - startCyc) * 3 + 1;
                 pCurrB = pCurrBlk_B + (UINT32) (cyc - startCyc) * 3 + 1;
    	  } 
             mask  = 1;
             dataA = *pCurrA & (mask << k );
             dataB = *pCurrB & (mask << k );
             dataA = (dataA >> k ) & 0x1;
             dataB = (dataB >> k ) & 0x1;
             // Note pass -> 0 and fail -> 1
             if( (dataA== 0) && (dataB== 0) ){
                 // dataA pass and dataB pass
                 eventEnum = 0;	// Tran_L
             }else if( (dataA== 0) && (dataB== 1) ){
		// dataA pass and dataB fail
                 eventEnum = 1; // Trans_Unkown      	
             } else if( (dataA== 1) && (dataB== 0) ){
		// dataA fail and dataB pass
                 eventEnum = 2;	 // Tran_M   		
             } else if( (dataA== 1) && (dataB== 1) ){
		// dataA fail and dataB fail
                 eventEnum = 3;	 // Trans_H
    	  }
          currChan = j * 32 + k + 48;
          //cout<<"2nd VMC currChan="<<currChan<<"cyc="<<cyc<<",deltaT="<< deltaT<<",eventEnum="<<eventEnum<<endl;
	      // insert data into data structure
          currEvent=eventEnum;
          if((deltaT==1) ||(currEvent!=preEvent)){
             // cout<<"2ndVMC log currChan="<<currChan<<"cyc="<<cyc<<",deltaT="<< deltaT<<",eventEnum="<<eventEnum<<endl;
              pDM_ChanData->setData( currChan, cyc, deltaT, eventEnum ); 
              preEvent=currEvent;
          }
          deltaT++;
          } // iterA
       }//If( bOmni1)
     }// for cyc
   }// for chanIter
  vecPtr0_A.clear();
  vecPtr0_B.clear(); 
  vecPtr1_A.clear(); 
  vecPtr1_B.clear(); 
}



bool CSCDPIN96CardImp::applyLevelFV16Cal()
{
    bool r1, r2, result = true;
    int ch, chans = getNumCh();
    for (ch=0; ch < chans; ch++) {
        r1 = setGain(ch, pate::Level_V_VForce, m_nvm->getLevelFV16GainCor(ch)); // write Gain to HW
        r2 = setOffset(ch, pate::Level_V_VForce, m_nvm->getLevelFV16OffsetCor(ch)); // write Offset to HW
        result = result && r1 && r2;
    }
    return result;
}


bool CSCDPIN96CardImp::convCaptureBuf( unsigned long long* pOmni0Out, 
                                       unsigned long long* pOmni1Out,
                                       csc::UINT32 vecCount,
                                       const vector<ResID>& vecResID,
                                       const vector<Channel>& vecChannel,
                                       vector<unsigned long long>& dest,
                                       UINT32 uiIndex)
{
    ResID resID = 0;
    setSlotInResID(resID, m_uiSlot);
    if(m_arrMasks== NULL ){
      CSCErrorDCMSoftwareScrambleTable e;
      e.setFormattedMessage(e.getFormat(), "CSCDPIN96CardImp::convCaptureBuf");
      THROW_FORMAT(e); 
      return false;
    }

    VectorMask* pArrMasks = m_arrMasks;	
    return convCaptureBuf(resID, pOmni0Out, pOmni1Out, vecCount, vecResID, vecChannel, 
						  dest, uiIndex, pArrMasks);
    
}

bool CSCDPIN96CardImp::convCaptureBuf( ResID resID,
                                       unsigned long long* pOmni0Out, 
                                       unsigned long long* pOmni1Out,
                                       csc::UINT32 vecCount,
                                       const vector<ResID>& vecResID,
                                       const vector<Channel>& vecChannel,
                                       vector<unsigned long long>& dest,
                                       UINT32 uiIndex,
									   VectorMask* pArrMasks)
{
    //  create scrambling table
    //vector<ResID>::const_iterator iterRes;
    //vector<Channel>::const_iterator iterChan;
    csc::UINT32 ulSigCount = vecResID.size();
    if (ulSigCount <= 64)
    {
        
        VectorMask* pCurMask = pArrMasks;
        //  rescramble data
        if (dest.size() > uiIndex)
        {
            UINT32 uiCurIndex = uiIndex;
            for (csc::UINT32 lVec = 0; lVec < vecCount; ++lVec, ++uiCurIndex)
            {
                pCurMask = pArrMasks;
                for (csc::UINT32 lSignal = 0; lSignal < ulSigCount; ++lSignal)
                {
                    if ((pOmni0Out[lVec] & pCurMask->lSrcMask0) || 
                        (pOmni1Out[lVec] & pCurMask->lSrcMask1))
                    {
                        dest[uiCurIndex] |= pCurMask->lDestMask;
                    }
                    ++pCurMask;
                }
            }        
        }
        else
        {
            unsigned long long ulValue;
            for (csc::UINT32 lVec = 0; lVec < vecCount; ++lVec)
            {
                ulValue = 0;
                pCurMask = pArrMasks;
                for (csc::UINT32 lSignal = 0; lSignal < ulSigCount; ++lSignal)
                {
                    if ((pOmni0Out[lVec] & pCurMask->lSrcMask0) || 
                        (pOmni1Out[lVec] & pCurMask->lSrcMask1))
                    {
                        ulValue |= pCurMask->lDestMask;
                    }
                    ++pCurMask;
                }
                dest.push_back(ulValue);
            }        
        }
        return true;
    }
    return false;
}

  

 bool CSCDPIN96CardImp::createSoftDCMScrambleTbl( const std::vector<csc::ResID>& vecResID, 
						  const std::vector<csc::Channel>& vecChannel,
						  csc::UINT32 &maxSiteNum,
						  VectorMask *pArrMasks )
 {
	ResID resID = 0;
	createSoftDCMScrambleTbl( resID, vecResID, vecChannel, 
								  maxSiteNum, pArrMasks );
	return true;
 }



//static function
bool CSCDPIN96CardImp::createSoftDCMScrambleTbl( ResID resID,
						 const std::vector<csc::ResID>& vecResID, 
						 const vector<csc::Channel>& vecChannel,
						 csc::UINT32 &maxSiteNum,
						 VectorMask *pArrMasks )
{
    vector<ResID>::const_iterator iterRes;
    vector<Channel>::const_iterator iterChan;
    csc::UINT32 ulSigCount = vecResID.size();
    if (ulSigCount <= 64)
    {
        if( pArrMasks == 0 ) {
            return false;
        }
        VectorMask* pCurMask = pArrMasks;
        unsigned long long mask = 1;
        mask <<= (ulSigCount - 1);
        csc::UINT32 pos = 0;
        for (iterRes = vecResID.begin(), iterChan = vecChannel.begin();
             iterRes != vecResID.end(); ++pos, ++iterRes, ++iterChan)
        {
            if ((resID & *iterRes) == resID)    //  if the resource is this card impl
            {
                if (*iterChan < 48)
                {
                    pCurMask->lSrcMask0 = 1;
                    pCurMask->lSrcMask0 <<= (*iterChan);
                    pCurMask->lSrcMask1 = 0;
                }
                else
                {
                    pCurMask->lSrcMask0 = 0;
                    pCurMask->lSrcMask1 = 1;
                    pCurMask->lSrcMask1 <<= (*iterChan-48);
                }
                pCurMask->lDestMask = mask;
            }
            else
            {
                //  don't care about signals from other boards
                pCurMask->lSrcMask0 = 0;
                pCurMask->lSrcMask1 = 0;
                pCurMask->lDestMask = 0;
            }
            ++pCurMask;
            mask >>= 1;
        }
    }

    //#define DEBUG_SCRAMBLE_TBL
#ifdef DEBUG_SCRAMBLE_TBL
    fstream fOut;
    fOut.open("DCM_SW_Scramble_Tbl.txt", fstream::out);
    csc::UINT32 pos = 0;
    fOut << showbase << hex;
    fOut << "lSrcMask0 \t lSrcMask1 \t lDestMask " << endl;
    VectorMask* pCurMask = pArrMasks;
    for (iterRes = vecResID.begin(), iterChan = vecChannel.begin();
         iterRes != vecResID.end(); ++pos, ++iterRes, ++iterChan) {

        fOut << setw(10) << pCurMask->lSrcMask0 << "\t" << setw(10) << pCurMask->lSrcMask1 << "\t";
        fOut << setw(10) << pCurMask->lDestMask << endl;
        ++pCurMask;

    }
    fOut.close();
#endif
    return true;
}

bool CSCDPIN96CardImp::createHardDCMScrambleTbl( const std::vector<csc::ResID>& vecResID, 
						 std::vector<csc::Channel>& vecChannel,
						 csc::UINT32 &maxSiteNum,
						 csc::UINT32 &mc_num)
{
    bool fstatus = false;
    vector<Channel>::const_iterator iterChan;

    bool bOmni0Flag = false;
    bool bOmni1Flag = false;

    for (iterChan  = vecChannel.begin();
         iterChan != vecChannel.end(); ++iterChan) {
      if( *iterChan < 48 ) {
	bOmni0Flag = true;
      } else {
	bOmni1Flag = true;
      } 
    }

    //m_bDCMOmni0Read_flag = bOmni0Flag;  // KAZ20051221 CSC00060450
    //m_bDCMOmni1Read_flag = bOmni1Flag;  // KAZ20051221 CSC00060450

    /* Commented out // KAZ20051221 CSC00060450 ... Decided not */
    if( (bOmni0Flag== true ) &&
        (bOmni1Flag== true )    ){
        return false;
    }
    /**/
#ifdef DCM_HW_LOOP_BACK_DEBUG
    fstatus = fstatus || (!m_pDCMScramble->writeDCM_Scram_Mode_Width( CSC::Services::DCM_SCRAMBL_32BIT ));
#else
    fstatus = fstatus || (!m_pDCMScramble->writeDCM_Scram_Mode_Width( CSC::Services::DCM_SCRAMBL_48BIT ));
#endif

    if( bOmni0Flag == true ) {
      mc_num  = 0;

    }else if( bOmni1Flag == true ) {
      mc_num  = 1;
    }

    UINT32 tempValue = 0x0;
    int i =0;
    vector<Channel>::reverse_iterator rev_iterChan;

    UINT32 psb_value = 0;
    for ( rev_iterChan  =  vecChannel.rbegin() , i=0 ;
          rev_iterChan !=  vecChannel.rend();  
          rev_iterChan++) {

        if( *rev_iterChan < 48 ) {
            tempValue = *rev_iterChan;
        } else {       
            tempValue = (*rev_iterChan - 48 ); 
        } 

        if( bOmni0Flag ){        
            fstatus = fstatus || (!m_pDCMScramble->writeDCMScrambleMemory( i , 
                                                                           i , 
                                                                           &tempValue ));
        } else if( bOmni1Flag ) {
            fstatus = fstatus || (!m_pDCMScramble->writeDCMScrambleMemory( i , 
                                                                           i , 
                                                                           &tempValue ));
        }
        psb_value = psb_value | (1 << i);
        i++;
    }

    fstatus = fstatus || (!m_pDCMScramble->writeDCM_SCRAM_PSB_ENABLE(psb_value ));
    return (!fstatus );
}


bool CSCDPIN96CardImp::runHW_DCM_Scram_Xfer(const csc::UINT32 startAddr_in, 
				    const csc::UINT32 userVecCount_in, 
				    csc::UINT32 *pData,
					    csc::UINT32 & mc_num,
					    const CSC::Services::DCMScramblWdth scrmblWdth,
					    const CSC::Services::DCMFilterMode filterMode,
					    const CSC::Services::DCMRecordSize recSize,
					    const bool enableContextScram
					    )
{

    // A_IC_DCM_TRANSFER_CSR0  - use this macro instead of 0xa001a0. CR CSC00101428 - 06/13/2007  
    // 32 bit transfer - CRCSC00101427 - 05/25/2007
    // 
    csc::UINT32 ic_dcm_xfer_control;
    switch (recSize) {
    case CSC::Services::REC_SIZE_32BIT: ic_dcm_xfer_control = 0x00; break; // Data Scramble Mode (the original mode)
    case CSC::Services::REC_SIZE_64BIT: ic_dcm_xfer_control = 0x02; break; // BitMap Mode
    case CSC::Services::REC_SIZE_96BIT: ic_dcm_xfer_control = 0x01; break; // 96-bit raw mode
    default:                            ic_dcm_xfer_control = 0x00; break; // Data Scramble Mode (the original mode)
    }
    if ( !enableContextScram ) {
      ic_dcm_xfer_control |= 0x20; // Setting this bit bypasses scrambler engine 1 (Context scrambler)
    }
    writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_DCM_TRANSFER_CSR0, ic_dcm_xfer_control );

	if( m_pVecBlkTrnsp->isVMC() ) {
		return (runHWDCMXfer_vmc( startAddr_in, 
			      userVecCount_in, 
			      pData,
			      mc_num,
			      scrmblWdth,
			      filterMode,
			      recSize));
      
	} else {
		return (runHWDCMXfer_non_vmc( startAddr_in, 
				  userVecCount_in, 
				  pData,
				  mc_num));
  }
}

bool CSCDPIN96CardImp::runHWDCMXfer_vmc(const csc::UINT32 startAddr_in, 
					const csc::UINT32 userVecCount_in, 
					csc::UINT32 *pData,
					csc::UINT32 &mc_num,
                                        const CSC::Services::DCMScramblWdth scrmblWdth,
					const CSC::Services::DCMFilterMode  filterMode,
					const CSC::Services::DCMRecordSize  recSize
					)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(m_dmdBus);
	using namespace DMD_DPIN96::DMD;

	bool fstatus = false;

	fstatus = fstatus || !m_pDCMScramble->writeDCM_Scram_Mode_Width( scrmblWdth ); 
	fstatus = fstatus || !m_pDCMScramble->writeDCM_Scram_Source( mc_num);

    csc::UINT32 recSizeInWord = 1;
    switch (recSize) {
    case CSC::Services::REC_SIZE_32BIT: recSizeInWord = 1; break; // Data Scramble Mode (the original mode)
    case CSC::Services::REC_SIZE_64BIT: recSizeInWord = 2; break; // BitMap Mode     (64bit/record == 32bit*2)
    case CSC::Services::REC_SIZE_96BIT: recSizeInWord = 3; break; // 96-bit raw mode (96bit/record == 32bit*3)
    default:                                               break; // Data Scramble Mode (the original mode)
    }

    // check with sierra dmc_csr
    UINT32 FILTER_DATA_TYPE = 0x208000;
    switch( filterMode ) {
    case CSC::Services::DCM_FILTER_THRU:
      FILTER_DATA_TYPE = (FILTER_DATA_TYPE & 0xFFFFFFF0 ) | dpin96::VMC_FILTER_ALL;
      break;

    case CSC::Services::DCM_FILTER_DATA_ONLY:
      FILTER_DATA_TYPE = (FILTER_DATA_TYPE & 0xFFFFFFF0 ) | dpin96::VMC_FILTER_TYPE_DATA_ONLY;
      break;

    case CSC::Services::DCM_FILTER_FAIL_ONLY:
      FILTER_DATA_TYPE = (FILTER_DATA_TYPE & 0xFFFFFFF0 ) | dpin96::VMC_FILTER_TYPE_ERROR_ONLY;
      break;

    }
     
	//-------------------------------------------------
    // Loop to page load data.
    for(unsigned int curVec(0); curVec < userVecCount_in; ) {
      
		m_pVecBlkTrnsp->reset_vmc_dcm_csr();
		m_pVecBlkTrnsp->set_DCM_range_start( startAddr_in + curVec);
		m_pVecBlkTrnsp->set_DCM_range_stop( startAddr_in + userVecCount_in ); 
		m_pVecBlkTrnsp->set_vmc_dcm_csr( FILTER_DATA_TYPE );

		try {
			Cosmos::ArrayOfInt darr((int*)&pData[curVec*recSizeInWord], 
									((userVecCount_in-curVec)*recSizeInWord), false);
			reg.dmaRead(DPIN96_IC::IC_DCM_SCRAM_CSR0, darr);
		}
		catch(Cosmos::BaseException &err) {
			cout<<"status failed: "<<err.getErrorData().getDetail()<< endl;
			m_pDCMScramble->DCM_Scram_Abort();
			m_pVecBlkTrnsp->reset_vmc_dcm_csr();
			return false;
		}

		// Determine how much data was read in one DMA burst.
		unsigned int rdSize(reg.read(DPIN96_IC::IC_DCM_SCRAM_CURR_LENGTH)/sizeof(int));
		if (!rdSize) {
			cout<<"status failed"<<endl;
			m_pDCMScramble->DCM_Scram_Abort();
			m_pVecBlkTrnsp->reset_vmc_dcm_csr();
			return false;
		}
		curVec += (rdSize / recSizeInWord); // Move our vec point to next section.
	}
	//-------------------------------------------------

    // temp solution 
    UINT32 busyData(reg.read(DPIN96_IC::IC_SRDS_BSY));
    if( busyData != 0 ) {        
		//cout << "before Scram_Abort,  busy bit = " << hex << showbase << busyData << endl;
		m_pDCMScramble->DCM_Scram_Abort();
		Cosmos::MicroSecDelay::wait(reg.getTag(1000).get());
    }
    busyData = reg.read(DPIN96_IC::IC_SRDS_BSY);
    //cout << "after Scram_Abort,  busy bit = " << hex << showbase << busyData << endl;

	return !fstatus;
}

bool CSCDPIN96CardImp::runHWDCMXfer_non_vmc(const csc::UINT32 startAddr_in, 
					    const csc::UINT32 userVecCount_in, 
					    csc::UINT32 *pData,
					    csc::UINT32 &mc_num)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(m_dmdBus);
	using namespace DMD_DPIN96::DMD;

	bool fstatus = false;

    fstatus = fstatus || (!m_pDCMScramble->writeDCM_Scram_Mode_Width( CSC::Services::DCM_SCRAMBL_48BIT ));                                               
    fstatus = fstatus || (!m_pDCMScramble->writeDCM_Scram_Source( mc_num));

#ifndef DCM_LOOP_BACK_HW_DEBUG
    m_pVecBlkTrnsp->setMC_MACRO_Mode( CSCDPIN96VecBlkTrnsp_RevC::KeMC_DPIN96_Macro_Mode_DirectBus, mc_num); 
    m_pVecBlkTrnsp->forcePipeShutdown();
    //CSCUtilImpl::DMD_wait( 0.0001 );
    //m_pVecBlkTrnsp->set_Add_Stop( 1677215, mc_num );
#endif
    
	//-------------------------------------------------
    // Loop to page load data.
    for(unsigned int curVec(0); curVec < userVecCount_in; ) {
      
#ifndef DCM_LOOP_BACK_HW_DEBUG
      m_pVecBlkTrnsp->set_Add_Stop( 1677215, mc_num );
		m_pVecBlkTrnsp->set_Add_StartMain( startAddr_in + curVec , mc_num );
      m_pVecBlkTrnsp->set_Add_Start_LD(0xabcd, mc_num);
#endif            

		try {
			Cosmos::ArrayOfInt darr((int*)&pData[curVec], (userVecCount_in-curVec), false);
			reg.dmaRead(DPIN96_IC::IC_DCM_SCRAM_CSR0, darr);
		}
		catch(Cosmos::BaseException &err) {
			cout<<"status failed: "<<err.getErrorData().getDetail()<<"\n"<< endl;
			m_pDCMScramble->DCM_Scram_Abort();
			m_pVecBlkTrnsp->setMC_MACRO_Mode(CSCDPIN96VecBlkTrnsp_RevC::KeMC_DPIN96_Macro_Mode_ABC);
			return false;
		}

		// Determine how much data was read in one DMA burst.
		unsigned int rdSize(reg.read(DPIN96_IC::IC_DCM_SCRAM_CURR_LENGTH)/sizeof(int));
		if (!rdSize) {
			cout<<"status failed"<<endl;
			m_pDCMScramble->DCM_Scram_Abort();
			m_pVecBlkTrnsp->setMC_MACRO_Mode(CSCDPIN96VecBlkTrnsp_RevC::KeMC_DPIN96_Macro_Mode_ABC);
			return false;
		}
		curVec += rdSize; // Move our vec point to next section.
	}
	//-------------------------------------------------

#ifndef DCM_LOOP_BACK_HW_DEBUG
    m_pVecBlkTrnsp->setMC_MACRO_Mode(CSCDPIN96VecBlkTrnsp_RevC::KeMC_DPIN96_Macro_Mode_ABC);

    // this instruction may not need it
    m_pVecBlkTrnsp->set_Add_Stop( 0, mc_num );
#endif
    
    // temp solution 
    UINT32 busyData(reg.read(DPIN96_IC::IC_SRDS_BSY));
    if( busyData != 0 ) {        
		//cout << "before Scram_Abort,  busy bit = " << hex << showbase << busyData << endl;
		m_pDCMScramble->DCM_Scram_Abort();
		Cosmos::MicroSecDelay::wait(reg.getTag(1000).get());
    }
	busyData = reg.read(DPIN96_IC::IC_SRDS_BSY);
    //cout << "after Scram_Abort,  busy bit = " << hex << showbase << busyData << endl;
  
	return !fstatus;
}

// 32_to_64_porting
bool CSCDPIN96CardImp::run_DCM_96Bit_Xfer( const csc::UINT32 startAddr_in,
                                           const csc::UINT32 userVecCount_in,
                                           csc::UINT32 *pData,
                                           csc::UINT32 mc_num,
					   csc::UINT32 filterMode )
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(m_dmdBus);
	using namespace DMD_DPIN96::DMD;

	bool fstatus = false;
 
    UINT32 FILTER_DATA_TYPE = 0x208000;
    switch( filterMode ) {
    case 0:
      FILTER_DATA_TYPE = (FILTER_DATA_TYPE & 0xFFFFFFF0 ) | dpin96::VMC_FILTER_ALL;
      break;

    case 1:
      FILTER_DATA_TYPE = (FILTER_DATA_TYPE & 0xFFFFFFF0 ) | dpin96::VMC_FILTER_TYPE_DATA_ONLY;
      break;

    case 2:
      FILTER_DATA_TYPE = (FILTER_DATA_TYPE & 0xFFFFFFF0 ) | dpin96::VMC_FILTER_TYPE_ERROR_ONLY;
      break;
    }

    //A_IC_DCM_TRANSFER_CSR0  - use this macro instead of 0xa001a0. CR CSC00101428 - 06/13/2007 
    // 96 bit transfer
    reg.write(DPIN96_IC::IC_DCM_TRANSFER_CSR0, 0x1);

    fstatus = fstatus || (!m_pDCMScramble->writeDCM_Scram_Source( mc_num));

	int recSizeInWord(3);		// 96 bit mode fixed to 3 words.
	//-------------------------------------------------
    // Loop to page load data.
    for(unsigned int curVec(0); curVec < userVecCount_in; ) {

		m_pVecBlkTrnsp->reset_vmc_dcm_csr();
		m_pVecBlkTrnsp->set_DCM_range_start( startAddr_in + curVec);
		m_pVecBlkTrnsp->set_DCM_range_stop( startAddr_in + userVecCount_in ); 
		m_pVecBlkTrnsp->set_vmc_dcm_csr( FILTER_DATA_TYPE );

		try {
			Cosmos::ArrayOfInt darr((int*)&pData[curVec*recSizeInWord], 
									((userVecCount_in-curVec)*recSizeInWord), false);
			reg.dmaRead(DPIN96_IC::IC_DCM_SCRAM_CSR0, darr);
		}
		catch(Cosmos::BaseException &err) {
			cout<<"status failed: "<<err.getErrorData().getDetail()<< endl;
			m_pDCMScramble->DCM_Scram_Abort();
			m_pVecBlkTrnsp->setMC_MACRO_Mode(CSCDPIN96VecBlkTrnsp_RevC::KeMC_DPIN96_Macro_Mode_ABC);
			return false;
		}

		// Determine how much data was read in one DMA burst.
		unsigned int rdSize(reg.read(DPIN96_IC::IC_DCM_SCRAM_CURR_LENGTH)/sizeof(int));
		if (!rdSize) {
			cout<<"status failed"<<endl;
			m_pDCMScramble->DCM_Scram_Abort();
			m_pVecBlkTrnsp->setMC_MACRO_Mode(CSCDPIN96VecBlkTrnsp_RevC::KeMC_DPIN96_Macro_Mode_ABC);
			return false;
		}
		curVec += (rdSize / recSizeInWord); // Move our vec point to next section.
	}
	//-------------------------------------------------

    // temp solution 
    UINT32 busyData(reg.read(DPIN96_IC::IC_SRDS_BSY));
        if( busyData != 0 ) {        
            cout << "before Scram_Abort,  busy bit = " << hex << showbase << busyData << endl;
            m_pDCMScramble->DCM_Scram_Abort();
		Cosmos::MicroSecDelay::wait(reg.getTag(1000).get());
        }
	busyData = reg.read(DPIN96_IC::IC_SRDS_BSY);
    //cout << "after Scram_Abort,  busy bit = " << hex << showbase << busyData << endl;
  
    return !fstatus;
}

#ifdef DMD_DCM_TIME_MEASUREMENT
void initialize() {

	if (firstTime) {
	    
        GET_CPU_MHZ(cpuFreqStatic);		// macro that returns CPU frequency for timer macros

		firstTime = 0;
	}

	// cpuFreqStatic retrieved once only and held static    
	// cpuFreq assigned each run, used in all timer macro's

	cpuFreq = cpuFreqStatic;
		
	return;

} // end initialize()

#endif //DMD_DCM_TIME_MEASUREMENT

//------------------------------------------------------------------------------
void CSCDPIN96CardImp::cd_setAdcParams(const csc::UINT32 adc_samples, 
        const csc::UINT32 adc_delay_sample, const csc::UINT32 adc_delay_pre)
{
    if (adc_samples)       { m_ADC_NUM_SAMPLES = adc_samples; }
                             m_ADC_DELAY_SAMPLE = adc_delay_sample;
                             m_ADC_DELAY_PRE = adc_delay_pre;
}
        
//------------------------------------------------------------------------------
void CSCDPIN96CardImp::cd_setCmpReadParams(const csc::UINT32 cmp_samples)
{
    m_CMP_READ_SAMPLES = cmp_samples; 
}


//------------------------------------------------------------------------------
void CSCDPIN96CardImp::cd_setParams(const TCdParams& params)
{
    m_ADC_NUM_SAMPLES    = params.ADC_NUM_SAMPLES;
    m_ADC_DELAY_PRE      = params.ADC_DELAY_PRE;
    m_ADC_DELAY_SAMPLE   = params.ADC_DELAY_SAMPLE;
    m_CMP_READ_SAMPLES   = params.CMP_READ_SAMPLES;
}

//------------------------------------------------------------------------------
csc::UINT32 CSCDPIN96CardImp::cd_getCmpReadParams()
{
    return m_CMP_READ_SAMPLES;
}

bool CSCDPIN96CardImp::setDefaultMultiSite()
{
  UINT32 data = 0;
  UINT32 addr = 0;
  UINT32 page = dpin96::Page_IC_0;
  
  // 1. Disable MultiSite register
  m_pVPM->disableMultiSite();

  // 2. Set Qualify Site register to be 1
  int siteCount = 256;

  // 256 / 32 = 8;
  UINT32 regNum = 8;
  UINT32 *pQualifiedSiteBits = new UINT32[regNum];
  memset( pQualifiedSiteBits, 0, sizeof(UINT32) * regNum );
  *pQualifiedSiteBits = 0x1;

  setQualifySite( siteCount, pQualifiedSiteBits);
  delete []pQualifiedSiteBits;

  // 3. Set default sitmap
  page = dpin96::Page_IC_0;
  addr = A_IC_SITE_ID;
  data = 0x100;              // None bit
  csc::UINT32 i =0;
  for( i=0; i < dpin96::IC_VPM_IO_CHAN_NUM ; i++ ) {
    writePageDPIN96Reg( page, addr + (i*4), data);
  }
  
  return true;
}

bool CSCDPIN96CardImp::setDefaultTempThreshold()
{
  UINT32 data= 0;
  UINT32 addr= A_BI_T_ALRM_VAL;
  UINT32 page= dpin96::Page_IC_0;
  bool   fstatus = false;

  // Note: These are experimental data given by Ted

  // Dev 0, write low thredhold 64 deg C  
  data = 0x024000;
  fstatus = fstatus || (!writePageDPIN96Reg( page, addr, data ));

  // Dev 0, write high threadhold 71 deg C
  data = 0x034700;
  fstatus = fstatus || (!writePageDPIN96Reg( page, addr, data ));

  // Dev 1, write low thredhold 58 deg C
  data = 0x123a00;
  fstatus = fstatus || (!writePageDPIN96Reg( page, addr, data ));

  // Dev 1, write high threadhold 61 deg C
  data = 0x133d00;
  fstatus = fstatus || (!writePageDPIN96Reg( page, addr, data ));

  // Dev 2, write low threadhold 70 deg C
  data = 0x224600;
  fstatus = fstatus || (!writePageDPIN96Reg( page, addr, data ));

  // Dev 2, write high threadhold 75 deg C
  data = 0x234b00;
  fstatus = fstatus || (!writePageDPIN96Reg( page, addr, data ));

  // Dev 3, write low threadhold 38 deg C
  data = 0x322600;
  fstatus = fstatus || (!writePageDPIN96Reg( page, addr, data ));

  // Dev 3, write hight threadhold 40 deg C
  data = 0x332800;
  fstatus = fstatus || (!writePageDPIN96Reg( page, addr, data ));

  return (!fstatus);
}


/*
void CSCDPIN96CardImp::getTGFset( csc::UINT32 chanNum, csc::UINT32 offset,
				  dpin96::keTG_Edge tgEdge,
				  OMNI_TG_Fmt *pOmniTGFmt )
{
  m_pTG->getFset( chanNum, offset, tgEdge, pOmniTGFmt );
}


dpin96::keTG_Fmt CSCDPIN96CardImp::getTGFset( csc::UINT32 chanNum, csc::UINT32 offset,
					      dpin96::keTG_Edge tgEdge,
					      dpin96::keTG_MUX_Fmt muxFmt )
{
  return (m_pTG->getFset( chanNum, offset, tgEdge, muxFmt) );
}


dpin96::keTG_Fmt CSCDPIN96CardImp::getTGFset_DD( csc::UINT32 chanNum, csc::UINT32 offset,
						 dpin96::keTG_Edge tgEdge )
{
  return (m_pTG->getFset_DD( chanNum, offset, tgEdge ) );
}


dpin96::keTG_Fmt CSCDPIN96CardImp::getTGFset_HIZ( csc::UINT32 chanNum, csc::UINT32 offset,
						  dpin96::keTG_Edge tgEdge )
{
  return (m_pTG->getFset_HIZ( chanNum, offset, tgEdge ));
}

dpin96::keTG_Fmt CSCDPIN96CardImp::getTGFset_MISC( csc::UINT32 chanNum, csc::UINT32 offset,
						   dpin96::keTG_Edge tgEdge )
{
  return (m_pTG->getFset_MISC( chanNum, offset, tgEdge ) );
}

csc::UINT32 CSCDPIN96CardImp::getTGFset_DrvExp( csc::UINT32 chanNum, csc::UINT32 offset,
			      dpin96::keTG_Edge tgEdge )
{
  return (m_pTG->getFset_DrvExp( chanNum, offset, tgEdge ));
}
*/


bool CSCDPIN96CardImp::enableMultiSite()
{
  m_bMultiSite = true;
  return (m_pVPM->enableMultiSite() );
}


bool CSCDPIN96CardImp::disableMultiSite()
{
  m_bMultiSite = false;
  return (m_pVPM->disableMultiSite() );
}

/*
void CSCDPIN96CardImp::addSeqBuffer(const VecMemAddr startAddr, 
                                     char* pBuffer, UINT32 uiBufSize)
{
    BufSizePair* pPair = new BufSizePair;
    pPair->m_pBuffer = pBuffer;
    pPair->m_uiBufSize = uiBufSize;    
    m_mapSeqBuffers[startAddr] = pPair;
}

void CSCDPIN96CardImp::getSeqBuffers(map<VecMemAddr, BufSizePair*>& mapBuffers)
{
    mapBuffers = m_mapSeqBuffers;
}

void CSCDPIN96CardImp::modifySeqBuffer(const VecMemAddr startAddr, char* pBuffer, UINT32 uiBufSize)
{
    map<VecMemAddr, BufSizePair*>::iterator iter;
    iter = m_mapSeqBuffers.find(startAddr);
    if (iter != m_mapSeqBuffers.end())
    {
        iter->second->m_pBuffer = pBuffer;
        iter->second->m_uiBufSize = uiBufSize;    
    }
}

void CSCDPIN96CardImp::clearSeqBuffers()
{
    map<VecMemAddr, BufSizePair*>::iterator iter;
    for (iter = m_mapSeqBuffers.begin(); iter != m_mapSeqBuffers.begin(); ++iter)
    {
        delete[] iter->second->m_pBuffer;
        delete iter->second;
    }
    m_mapSeqBuffers.clear();
}
*/

void CSCDPIN96CardImp::tmsInit()
{
    tmsSignalClear(); 
    const csc::UINT32 FC_RANGE = 0x0;  // set to 10us, 1000 clock rate
    writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_FC_RANGE, FC_RANGE);  
    writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_SEL_A, 0x0 );
    writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_SEL_B, 0x0 );
}

void CSCDPIN96CardImp::tmsSignalClear()
{
    m_tmsClear = true;
    m_tmsStartMuxer = 0;
    m_tmsStopMuxer = 0;
    m_eventChannel = -1;
}

void CSCDPIN96CardImp::tmsSetStartSignal(csc::Channel chanNum)
{
    m_tmsStartMuxer++;
    if (m_tmsStartMuxer > dpin96::TMS_MAX_START_MUXER) {
        CSCErrorTMSRunOutMuxer e;
        e.setFormattedMessage(e.getFormat(), dpin96::TMS_MAX_START_MUXER, dpin96::TMS_MAX_STOP_MUXER,
                              (getInstrumentName(keInstrumentType_DPin96)));  
        THROW_FORMAT(e);
    }
    UINT32 value = 0;
    if (chanNum < dpin96::IC_VPM_IO_CHAN_NUM) {
        readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_SEL_A, value );
        value = (value & 0x80000000) | chanNum; // reserve the polarity bit
        writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_SEL_A, value );
        m_tmsClear = false; 
    }
} 

void CSCDPIN96CardImp::tmsSetStopSignal(csc::Channel chanNum)
{
    m_tmsStopMuxer++;
    if (m_tmsStopMuxer > dpin96::TMS_MAX_STOP_MUXER) {
        CSCErrorTMSRunOutMuxer e;
        e.setFormattedMessage(e.getFormat(), dpin96::TMS_MAX_START_MUXER, dpin96::TMS_MAX_STOP_MUXER,
                              (getInstrumentName(keInstrumentType_DPin96)));  
        THROW_FORMAT(e);
    }
    UINT32 value = 0;
    if (chanNum < dpin96::IC_VPM_IO_CHAN_NUM) {
        readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_SEL_B, value );
        value = (value & 0x80000000) | chanNum; // reserve the polarity bit 
        writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_SEL_B, value );
        m_tmsClear = false; 
    }
} 


csc::SignalID CSCDPIN96CardImp::tmsGetStartSignal()
{
    return tmsGetChanFromMuxer(A_IC_TMU_SEL_A);
}

csc::SignalID CSCDPIN96CardImp::tmsGetStopSignal()
{
    return tmsGetChanFromMuxer(A_IC_TMU_SEL_B);
}

csc::SignalID CSCDPIN96CardImp::tmsGetChanFromMuxer(UINT32 reg)
{
    csc::Channel chanNum;
    std::vector<SignalID> signalList;
    std::vector<Site> siteList;

    if (m_tmsClear) {
        return 0;
    } 
    readPageDPIN96Reg(dpin96::Page_IC_0, reg, chanNum );
    chanNum = chanNum & 0x0000007F; 
    CSCRM_ResMap *resMap = CSCRM_ResMap::getInterface();
    CSCRM_ResourceInfoImpl *resImpl = resMap->getResourceInfoAtLocEx(m_uiSlot);
    csc::ResID resID = resImpl->getID();
    resMap->getSignalSite( resID, chanNum, signalList, siteList, true);
    if (signalList.size() > 0) {
        return signalList[0];
    } else {
        // the channel is not defined in the signal map 
        CSCErrorTMSChannelIsNotUsedException e;
        e.setFormattedMessage(e.getFormat(), chanNum, m_uiSlot);  
        THROW_FORMAT(e);
    }
} 


void CSCDPIN96CardImp::tmsFcTrigger()
{
    UINT32 value = 0xb; // soft trigger 
    writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_FC_START, value );
} 

csc::UINT32 CSCDPIN96CardImp::tmsFcGetStatus()
{
    UINT32 value = 0;
    readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_FC_STATUS, value );
    return (value & M_IC_TMU_FC_STATUS);
} 

double CSCDPIN96CardImp::tmsFcGetMeasData()
{
    const double clockRate = dpin96::TMS_CLOCK_RATE; // 100 MHz
    UINT32 value = 0;
    UINT32 range = 0;
    double result = 0;
    UINT32 status; 
    readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_FC_VALUE, value );
    readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_FC_STATUS, status );
    readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_FC_RANGE, range );
    if (range == 0) { // offline
        return 0.0;
    }
    if (status & 0x2) { // overflow
        result = MAXDOUBLE; 
    } else {
        if (value >= 2) {
            result = static_cast<double>(value) / (range * RtActivePeriod::Instance()->getActivePeriodRatio()) * clockRate;
        } else {
            result = 0.0;
        }
    } 
    return result;
} 

double CSCDPIN96CardImp::tmsFcGetMeasPeriod()
{
    UINT32 range = 0;
    readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_FC_RANGE, range );
    if (range == 0) { // offline case or the Range is not setup
        return dpin96::TMS_FC_RANGE_1;
    }
    double result;
    result = range * dpin96::TMS_FC_RANGE_RESOLUTION * RtActivePeriod::Instance()->getActivePeriodRatio(); 
    return result;
} 

void CSCDPIN96CardImp::tmsFcSetMeasPeriod(UINT32 value)
{
    writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_FC_RANGE, value );
} 

void CSCDPIN96CardImp::tmsIcTrigger()
{
    UINT32 writeValue = 0xb; // soft trigger 
    writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_INTC_START, writeValue );
} 

csc::UINT32 CSCDPIN96CardImp::tmsIcGetStatus()
{
    UINT32 value = 0;
    readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_INTC_STATUS, value );
    return (value & M_IC_TMU_FC_STATUS);
} 


double CSCDPIN96CardImp::tmsIcGetMeasData()
{
    const double clockPeriod = dpin96::TMS_CLOCK_PERIOD; 
    UINT32 value = 0;
    double result = 0;
    UINT32 status; 
    readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_INTC_VALUE, value );
    readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_INTC_STATUS, status );
    if (status & 0x2) { // overflow
        result = MAXDOUBLE; 
    } else if ((status & 0x1) && (value == 0)) { // busy and the start signal never happens
        result = -MAXDOUBLE; 
    } else {
        result = static_cast<double>(value) * clockPeriod * RtActivePeriod::Instance()->getActivePeriodRatio();
    } 
    return result;
} 

void CSCDPIN96CardImp::tmsIcSetStartSlope(CSC::DMD::CSCPolarity polarity)
{
    UINT32 value;
    readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_SEL_A, value );
    if (polarity == CSC::DMD::POSITIVE) {
        value = (0x0 << 31) | (value & 0x7F) ;
    } else {
        value = (0x1 << 31) | (value & 0x7F);
    }
    writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_SEL_A, value );

}
CSC::DMD::CSCPolarity CSCDPIN96CardImp::tmsIcGetStartSlope()
{
    UINT32 value;
    readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_SEL_A, value );
    if (value & 0x80000000) {  // negative
        return CSC::DMD::NEGATIVE;
    } else {
        return CSC::DMD::POSITIVE;
    }

}
void CSCDPIN96CardImp::tmsIcSetStopSlope(CSC::DMD::CSCPolarity polarity)
{
    UINT32 value;
    readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_SEL_B, value );
    if (polarity == CSC::DMD::POSITIVE) {
        value = (0x0 << 31) | (value & 0x7F) ;
    } else {
        value = (0x1 << 31) | (value & 0x7F);
    }
    writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_SEL_B, value );

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
	Core::Register &reg(hwc.getRegister()); 
	reg.setRegisterBus( m_dmdBus ); 
	Cosmos::MicroSecDelay::wait(reg.getTag(0).get()); 
}
CSC::DMD::CSCPolarity CSCDPIN96CardImp::tmsIcGetStopSlope()
{
    UINT32 value;
    readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_TMU_SEL_B, value );
    if (value & 0x80000000) {  // negative
        return CSC::DMD::NEGATIVE;
    } else {
        return CSC::DMD::POSITIVE;
    }
}

void CSCDPIN96CardImp::reset_GSF_collector()
{
  const UINT32 GSF_CSR_RESET_VAL = 0x10;
  writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_GSF_COLLECTOR_CSR, GSF_CSR_RESET_VAL );
  
  m_pVecBlkTrnsp->setVMC_Trig_Flg_En( dpin96::VMC_STAT_CGSF_FLAG );
}

void CSCDPIN96CardImp::prepareJTCRun(csc::VecMemAddr seqStartAddr, 
                                     vector<csc::UINT32>& vecJTCNum,
                                     vector<csc::VecMemAddr> &vecJTCAddr )
{

  if( vecJTCNum.size() != 0 ) {
    
    vector<UINT32>::const_iterator iter;
    vector<VecMemAddr>::const_iterator iiter;

    // Need to set disable mode before VGEN reset, otherwise reset won't change
    // state machine
    // wait VMC firmware change
    m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_DISABLE_MODE );

    //regAddr = A_VMC_VGEN_CSR;
    //regData = dpin96::VMC_CSR_RESET; // seq reset
    //writeReg( regPage, regAddr, regData );
    m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_RESET );

    // reset run base pointer
    // cko  we are not use this feature. Default value is set at brdInit and loadInit time
    //m_pVecBlkTrnsp->set_PVC_RUN_Base( 0x0 );
    //CSCUtilImpl::DMD_wait(0.000001);

    m_pVecBlkTrnsp->seVMC_Stat_Flg_Clr( dpin96::VMC_STAT_ALL_FLAG );

    for( iter =  vecJTCNum.begin(), iiter= vecJTCAddr.begin();
       iter != vecJTCNum.end();
       ++iter, ++iiter ) {
        if( (*iter < dpin96::VMC_MIN_JTC_NUM ) || (*iter > dpin96::VMC_MAX_JTC_NUM )){      
            CSCErrorServiceDPIN96InvalidJTCSize e("CSCDPIN96CardImp::loadJTC");
            e.setFormattedMessage( e.getFormat(), *iter ); 
            THROW_FORMAT(e); 
        }        
        m_pVecBlkTrnsp->setVectorRunPtr( *iiter );
	CSCUtilImpl::DMD_wait(0.000001);
        m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_FETCH_NOW | *iter );
	m_pVecBlkTrnsp->get_vmc_vgen_csr( 0 );
    }  


    //regAddr = A_VMC_PVC_RUN_PTR;    
    //regData = startAddr & M_VMC_PVC_RUN_PTR;
    m_pVecBlkTrnsp->setVectorRunPtr( seqStartAddr );
    CSCUtilImpl::DMD_wait(0.000001);
  
    //regAddr = A_VMC_VGEN_CSR;
    //regData = 0x400;
    //writeReg( regPage, regAddr, regData );
    m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_INIT );
    CSCUtilImpl::DMD_wait(0.000001);

    // enable sequencer conditional opcodes (VMC_VLC_DIRECT_ACCESS[79:76])
    m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_ENABLE_COND_OPCODES );

    //regData = 0x81; // run mode 1
    //writeReg( regPage, A_VMC_VGEN_CSR, regData );
    //m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_RUN_MODE );        
    m_pVecBlkTrnsp->set_vmc_vgen_csr( dpin96::VMC_VGEN_RUN_MODE );
    // Note::Andy wait for  30 pci cycles
    CSCUtilImpl::DMD_wait(0.000001);
  }
  
  reset_GSF_collector();
}

bool CSCDPIN96CardImp::eotPate()
{
    UINT32 allPinGrp   = dpin96::SIG_SysAll;

    // To avoid the voltage spike, pin pmu has to be turned off first in the following sequence

    // Pin PMU on/off status: off
    m_pPate->turnOff(allPinGrp, true);

    // Pin PMU connect status: disconnect
    m_pPate->disconnectPPmu(allPinGrp);

    // disable comparator
    disableComparator(allPinGrp);

    // setForceLo
    // keep the driver on low to avoid ESD issues instead of driver off
    m_pPate->setForceLo(allPinGrp);

    // disableVClamp
    m_pPate->disableVClamp(allPinGrp);

    // setDriveModeHiz
    m_pPate->setDriverToSafeMode(allPinGrp, 0.0, 4.0);

    // setForceMode to RFIM
    m_pPate->setForceMode(allPinGrp, RFIM);

    return true;
}


// APG - APIs
int CSCDPIN96CardImp::getAPGCounterGroupCounter(csc::UINT32 chan_num,  CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32  &z, csc::UINT32  &y, csc::UINT32 &x)
{

    csc::UINT32 omni=m_pRT->get_omni_section(chan_num);
    if( m_pRT->getAPGCounterGroupCounter( omni, cg, z,y,x ) == ERROR ){
         CSCErrorServicegetAPGCounterGroupCounter e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

     //cout << "Get CG counter omni: " << omni <<" cg: "<<cg << " z : " << z << " y: " << y <<" x: " <<x << endl;
    return 0;
}


int CSCDPIN96CardImp::setAPGCounterGroupCounter( CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32  z, csc::UINT32  y, csc::UINT32 x)
{
    csc::UINT32 omni=OMNI;
    //cout << "Set CG counter omni: " << omni <<" cg: "<<cg << " z : " << z << " y: " << y <<" x: " <<x << endl;
    if( m_pRT->setAPGCounterGroupCounter(omni, cg, z,y,x ) == ERROR ){
         CSCErrorServicesetAPGCounterGroupCounter e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    return 0;
}

int CSCDPIN96CardImp::getAPGCounterGroupIdx(csc::UINT32 chan_num, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32  &z, csc::UINT32  &y, csc::UINT32 &x)
{

    csc::UINT32 omni=m_pRT->get_omni_section(chan_num);
    if( m_pRT->getAPGCounterGroupIdx(omni, cg, z,y,x ) == ERROR ){
         CSCErrorServicegetAPGCounterGroupIdx e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    return 0;
}


int CSCDPIN96CardImp::setAPGCounterGroupIdx( CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32  z, csc::UINT32  y, csc::UINT32 x)
{
    csc::UINT32 omni=OMNI;
    if( m_pRT->setAPGCounterGroupIdx(omni, cg, z,y,x ) == ERROR ){
         CSCErrorServicesetAPGCounterGroupIdx e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    return 0;
}

int CSCDPIN96CardImp::getAPGCounterGroupCmp(csc::UINT32 chan_num, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32  &z, csc::UINT32  &y, csc::UINT32 &x)
{

    csc::UINT32 omni=m_pRT->get_omni_section(chan_num);
    if( m_pRT->getAPGCounterGroupCmp(omni, cg, z,y,x ) == ERROR ){
         CSCErrorServicegetAPGCounterGroupCmp e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    return 0;
}


int CSCDPIN96CardImp::setAPGCounterGroupCmp( CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32  z, csc::UINT32  y, csc::UINT32 x)
{
    csc::UINT32 omni=OMNI;
    if( m_pRT->setAPGCounterGroupCmp(omni, cg, z,y,x ) == ERROR ){
         CSCErrorServicesetAPGCounterGroupCmp e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    return 0;
}
int CSCDPIN96CardImp::getAPGCounterGroupMsk( csc::UINT32 chan_num, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32  &z, csc::UINT32  &y, csc::UINT32 &x)
{
    csc::UINT32 omni=m_pRT->get_omni_section(chan_num);
    if( m_pRT->getAPGCounterGroupMsk( omni,  cg, z,y,x ) == ERROR ){
         CSCErrorServicegetAPGCounterGroupMsk e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    //cout << "Get CG Enable omni: " << omni <<" cg: "<<cg << " z : " << z << " y: " << y <<" x: " <<x << endl;
    return 0;
}


int CSCDPIN96CardImp::setAPGCounterGroupMsk( CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32  z, csc::UINT32  y, csc::UINT32 x)
{
    csc::UINT32 omni=OMNI;
    if( m_pRT->setAPGCounterGroupMsk( omni, cg, z,y,x ) == ERROR ){
         CSCErrorServicesetAPGCounterGroupMsk e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    //cout << "Set CG Enable omni: " << omni <<" cg: "<<cg << " z : " << z << " y: " << y <<" x: " <<x << endl;
    return 0;
}
int CSCDPIN96CardImp::getAPGCounterGroupPre(csc::UINT32 chan_num, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32  &z, csc::UINT32  &y, csc::UINT32 &x)
{
    csc::UINT32 omni=m_pRT->get_omni_section(chan_num);
    if( m_pRT->getAPGCounterGroupPre(omni, cg, z,y,x ) == ERROR ){
         CSCErrorServicegetAPGCounterGroupPre e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

   // cout << "Get CG preset z : " << z << " y: " << y <<" x: " <<x << endl;
    return 0;
}


int CSCDPIN96CardImp::setAPGCounterGroupPre( CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32  z, csc::UINT32  y, csc::UINT32 x)
{

    csc::UINT32 omni=OMNI;
    if( m_pRT->setAPGCounterGroupPre(omni, cg, z,y,x ) == ERROR ){
         CSCErrorServicesetAPGCounterGroupPre e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    //cout << "set CG Preset  " << endl;
    return 0;
}
int CSCDPIN96CardImp::getAPGLoopCounter(csc::UINT32 chan_num,  CSC::DMD::CSCAPGLoopCounter lc, csc::UINT32 &loopcnt)
{
    STATUS status=OK;
    csc::UINT32 omni=m_pRT->get_omni_section(chan_num);
    switch(lc)
    {
    case CSC::DMD::APG_LC0:
       status = m_pRT->getLoopCount0(omni, loopcnt);
    break;
    case CSC::DMD::APG_LC1:
       status = m_pRT->getLoopCount1(omni, loopcnt);
    break;
    case CSC::DMD::APG_LC2:
       status = m_pRT->getLoopCount2(omni, loopcnt);
    break;
    case CSC::DMD::APG_LC3:
       status = m_pRT->getLoopCount3(omni, loopcnt);
    break;
    default:
        status=ERROR;
    }
    loopcnt&=M_PG_LC0;
    //cout << "loop count in card impl read back : " << loopcnt << endl;
    if( status == ERROR ){
         CSCErrorServicegetAPGLoopCounter e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    return status;

  
}


int CSCDPIN96CardImp::setAPGLoopCounter( CSC::DMD::CSCAPGLoopCounter lc, csc::UINT32 loopcnt )
{

    csc::UINT32 omni=OMNI;
    if( m_pRT->setLoopCount( omni, lc, loopcnt ) == ERROR ){
         CSCErrorServicesetAPGLoopCounter e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    return 0;
}
int CSCDPIN96CardImp::getAPGDgramOutWord( csc::UINT32 chan_num, CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned  long long &word)
{
    csc::UINT32 omni=m_pRT->get_omni_section(chan_num);
    if( m_pRT->getAPGDgramOutWord(omni, dg, addr, word ) == ERROR ){
         CSCErrorServicegetAPGDgramOutWord e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    return 0;
}


int CSCDPIN96CardImp::setAPGDgramOutWord( CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long word )
{
    csc::UINT32 omni=OMNI;
    if( m_pRT->setAPGDgramOutWord( omni, dg, addr, word ) == ERROR ){
         CSCErrorServicesetAPGLoopCounter e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    return 0;
}

int CSCDPIN96CardImp::getAPGDgramInWord( csc::UINT32 chan_num, CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned  long long &word)
{
    csc::UINT32 omni=m_pRT->get_omni_section(chan_num);
    if( m_pRT->getAPGDgramInWord(omni, dg, addr, word ) == ERROR ){
         CSCErrorServicegetAPGDgramOutWord e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    return 0;
}


int CSCDPIN96CardImp::setAPGDgramInWord( CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long word )
{
    csc::UINT32 omni=OMNI;
    if( m_pRT->setAPGDgramInWord( omni, dg, addr, word ) == ERROR ){
         CSCErrorServicesetAPGLoopCounter e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    return 0;
}

int CSCDPIN96CardImp::getUramLoadValField( csc::UINT32 chan_num, csc::UINT32 pc, CSC::DMD::CSCUramLoadField n, csc::UINT32 & loadval)
{
    csc::UINT32 omni=m_pRT->get_omni_section(chan_num);
    if( m_pRT->getUramLoadValField(omni, pc, n, loadval ) == ERROR ){
         CSCErrorServicegetUramLoadValField e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }

    return 0;
}

int CSCDPIN96CardImp::modifyUramLoadValField( csc::UINT32 pc, CSC::DMD::CSCUramLoadField n, csc::UINT32 loadval)
{
    csc::UINT32 omni=OMNI;
    if( m_pRT->modifyUramLoadValField(omni, pc, n, loadval) == ERROR ){
         CSCErrorServicemodifyUramLoadValField e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }
    return 0;
}
// end of APG - APIs

void CSCDPIN96CardImp::loadAPGCounterGroups( CSCAPGCounterGroupBlockBase &apgCounterGrpBlk )
{
    if( m_pRT->loadAPGCounterGroups( apgCounterGrpBlk ) == ERROR ){
         CSCErrorServiceLoadAPGCounterGroups e;
         e.setFormattedMessage(  e.getFormat(), "");
         THROW_FORMAT(e);
    }
}

void CSCDPIN96CardImp::loadAPGMiscCounters( CSCAPGMiscCountersGroupBase &miscCounter )
{
    if( m_pRT->loadAPGMiscCounters( miscCounter ) == ERROR ){
        CSCErrorServiceLoadAPGMiscCounters e;
        e.setFormattedMessage(  e.getFormat(), "");
        THROW_FORMAT(e);
    }
}

void CSCDPIN96CardImp::loadAPGAddrOutputTGInputMux( csc::UINT32 vpIndx, 
                                                    csc::UINT32 mux,
                                                    csc::UINT32 regValue )
{
    UINT32 addr       = A_TG_IN_MX_ADD_M;
    UINT32 destVpIndx = vpIndx;
    if( m_bMultiSite) {
      m_pVPM->writeVPMChanReg( vpIndx );
      destVpIndx = dpin96::OMNI_VPM_MULTISITE_OFFSET;
    }

    switch( mux ) {
    case CSCAPGCmnConstants::OutMuxScramM:
        regValue = regValue & M_TG_IN_MX_ADD_M;
        addr     = A_TG_IN_MX_ADD_M;
        break;
    case CSCAPGCmnConstants::OutMuxScramN:
        regValue = regValue & M_TG_IN_MX_ADD_N;
        addr     = A_TG_IN_MX_ADD_N;
        break;
     default:
         CSCErrorInvalidParam e("CSCDPIN96CardImp::loadAPGAddrOutputTGInputMux - invalid mux argument.");
         e.setFormattedMessage(e.getFormat(), "loadAPGAddrOutputTGInputMux::invalid mux argument.");
         THROW_FORMAT(e); 
         break;

    }

    // set omni channel reg
    m_pRT->vp_set_vp( destVpIndx );
    writePageDPIN96Reg( dpin96::Page_Omni_All, addr, regValue );

    m_pRT->vp_set_vp(RT_VP_NULL);

}

void CSCDPIN96CardImp::loadAPGTopoOutputTGInputMux( csc::UINT32 vpIndx, 
                                                    csc::UINT32 mux,
                                                    csc::UINT32 regValue )
{
    UINT32 addr       = A_TG_IN_MX_DAT_M;
    UINT32 destVpIndx = vpIndx;
    if( m_bMultiSite) {
      m_pVPM->writeVPMChanReg( vpIndx );
      destVpIndx = dpin96::OMNI_VPM_MULTISITE_OFFSET;
    }

    switch( mux ) {
    case CSCAPGCmnConstants::OutMuxTopoM:
        regValue = regValue & M_TG_IN_MX_DAT_M;
        addr     = A_TG_IN_MX_DAT_M;
        break;
    case CSCAPGCmnConstants::OutMuxTopoN:
        regValue = regValue & M_TG_IN_MX_DAT_N;
        addr     = A_TG_IN_MX_DAT_N;
        break;
    case CSCAPGCmnConstants::OutMuxTopoO:
        regValue = regValue & M_TG_IN_MX_DAT_O;
        addr     = A_TG_IN_MX_DAT_O;
        break;
    case CSCAPGCmnConstants::OutMuxTopoP:
        regValue = regValue & M_TG_IN_MX_DAT_P;
        addr     = A_TG_IN_MX_DAT_P;
        break;
    default:
        CSCErrorInvalidParam e("CSCDPIN96CardImp::loadAPGTopoOutputTGInputMux - invalid mux argument.");
        e.setFormattedMessage(e.getFormat(), "loadAPGTopoOutputTGInputMux::invalid mux argument.");
        THROW_FORMAT(e); 
        break;
    }

    // set omni channel reg
    m_pRT->vp_set_vp( destVpIndx );
    writePageDPIN96Reg( dpin96::Page_Omni_All, addr, regValue );

    m_pRT->vp_set_vp(RT_VP_NULL);
}


void CSCDPIN96CardImp::loadAPGDataGenInMuxes( CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase )
{
    if( m_pRT->loadAPGDataGenInMuxes( apgInMuxGroupBase ) == ERROR ) {
        CSCErrorServiceLoadAPGDataGenInMuxes e;
        e.setFormattedMessage(  e.getFormat(), "");
        THROW_FORMAT(e);
    }
}

void CSCDPIN96CardImp::loadAPGDataSetRAM( CSCAPGDataGenRamBlockBase &apgGenRamBlockBase )
{
    if( m_pRT->loadAPGDataSetRAM( apgGenRamBlockBase ) == ERROR ) {
        CSCErrorServiceAPGDataSetRAM e;
        e.setFormattedMessage(  e.getFormat(), "");
        THROW_FORMAT(e);
    }
}


void CSCDPIN96CardImp::loadAPGScramTopoInMuxes(CSCAPGScramTopoInMuxGroupBase& scramTopoMuxes)
{
    if( m_pRT->loadAPGScramTopoInMuxes( scramTopoMuxes) == ERROR ){
        CSCErrorServiceAPGScramTopoInMuxes e;
        e.setFormattedMessage(  e.getFormat(), "");
        THROW_FORMAT(e);
    }
}

void CSCDPIN96CardImp::loadAPGScrambleRam(CSCAPGScrambleRamGroupBase& scramRam)
{
    if( m_pRT->loadAPGScrambleRam( scramRam) == ERROR ) {
        CSCErrorServiceLoadAPGScrambleRam e;
        e.setFormattedMessage(  e.getFormat(), "");
        THROW_FORMAT(e);
    }
}

void CSCDPIN96CardImp::loadAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam)
{
    if( m_pRT->loadAPGTopoRAM( topoRam) == ERROR ) {
        CSCErrorServiceAPGTopoRAM e;
        e.setFormattedMessage(  e.getFormat(), "");
        THROW_FORMAT(e);
    }
}

bool CSCDPIN96CardImp::clearCommRAM(csc::UINT32 omni){
  
  if(m_pRT->clearCommRam(omni) == OK){
    return true;
  }else{
    return false;
  }
}

bool
CSCDPIN96CardImp::getCommRAMEntry(csc::UINT32 omni,
                                  const csc::UINT32 address,
                                  unsigned long long& content){
  if(m_pRT->getCommRamContent(omni,
                              address,
                              address,
                              &content) == OK){
    return true;
  }else{
    return false;
  }
}

bool
CSCDPIN96CardImp::clearCommRAM(csc::UINT32 omni,
                               const csc::UINT32 address){
  unsigned long long content = 0;
  if(m_pRT->setCommRamContent(omni,
                              address,
                              address,
                              &content) == OK){
    return true;
  }else{
    return false;
  }
}

csc::UINT32
CSCDPIN96CardImp::getCycleCounter()
{
   csc::UINT32 counter = 0;
   m_pRT->getCycleCounter(OMNI0, counter);
   return counter;
   
}

/*
 *
 */
void CSCDPIN96CardImp::getTGHistRam(csc::UINT32 *vplst, csc::UINT32 startaddr, csc::UINT32 endaddr, csc::UINT32 *datalist)
{
    const int numChan = 96;
    csc_rt::UINT vplist[numChan+1]; // the first element is the size
    vplist[0] = vplst[0];   
    UINT32 diagMapOffset = m_pVPM->getIO_DiagMapOffset();
   
    for (csc_rt::UINT i = 0; i < vplist[0]; i++) {
       vplist[i+1] = vplst[i+1]+ diagMapOffset;
      //std::cout<<"i+1="<< i+1 <<"\t vplist[i+1]= "<< vplist[i+1] <<std::endl; 
   }


   if (m_pRT->hist_get_tg(vplist, startaddr, endaddr, datalist) != OK)
   {
      CSCErrorHardwareFailureException e;
      e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getTGHistoryRam() - Error on reading from hardware.");
   }
}
// 32_to_64_porting
void CSCDPIN96CardImp::getTGFcntA(csc::UINT32 *vplst, csc::UINT32 *failCount)
{
    const int numChan = 96;
    csc::UINT32 vplist[numChan+1]; // the first element is the size
    vplist[0] = vplst[0];   
    UINT32 diagMapOffset = m_pVPM->getIO_DiagMapOffset();
   
    for (csc::UINT32 i = 0; i < vplist[0]; i++) {
       vplist[i+1] = vplst[i+1]+ diagMapOffset;
      //std::cout<<"i+1="<< i+1 <<"\t vplist[i+1]= "<< vplist[i+1] <<std::endl; 
   }


   if (m_pRT->tg_get_fcnt_reg(vplist, failCount, R_TG_FP_FC_A) != OK)
   {
      CSCErrorHardwareFailureException e;
      e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getTGFcntA() - Error on reading from hardware.");
   }
}

void CSCDPIN96CardImp::getTGFcntB(csc::UINT32 *vplst, csc::UINT32 *failCount)
{
    const int numChan = 96;
    csc_rt::UINT vplist[numChan+1]; // the first element is the size
    vplist[0] = vplst[0];   
    UINT32 diagMapOffset = m_pVPM->getIO_DiagMapOffset();
   
    for (csc_rt::UINT i = 0; i < vplist[0]; i++) {
       vplist[i+1] = vplst[i+1]+ diagMapOffset;
       //std::cout<<"i+1="<< i+1 <<"\t vplist[i+1]= "<< vplist[i+1] <<std::endl; 
   }


   if (m_pRT->tg_get_fcnt_reg(vplist, failCount, R_TG_FP_FC_B) != OK)
   {
      CSCErrorHardwareFailureException e;
      e.setFormattedMessage(e.getFormat(), "DPIN96CardImp::getTGFcntB() - Error on reading from hardware.");
   }
}



void CSCDPIN96CardImp::readPGHistRamLoopCount(csc::UINT32& loopCount0,csc::UINT32& loopCount1,
                                                csc::UINT32& loopCount2,csc::UINT32& loopCount3)
{
   m_pRT->getLoopCount0(OMNI0, loopCount0);
 
   m_pRT->getLoopCount1(OMNI0, loopCount1);
 
   m_pRT->getLoopCount2(OMNI0, loopCount2);
 
   m_pRT->getLoopCount3(OMNI0, loopCount3);
 
 
}


void CSCDPIN96CardImp::readPGHistRamCycleCount(csc::UINT32& cycleCount)
{
    cycleCount = getCycleCounter();
}

void CSCDPIN96CardImp::readPGHistRamStopCond(csc::UINT32& stopCond)
{
     // stop condition
   stopCond = m_pRT->K2read(OMNI0, R_PG_STOP_COND);

}


void CSCDPIN96CardImp::readPGHistRamCounterGroupA( csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   m_pRT->getCounterGroupA(OMNI0, z, y, x);
}
void CSCDPIN96CardImp::readPGHistRamCounterGroupB( csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   m_pRT->getCounterGroupB(OMNI0, z, y, x);
}
void CSCDPIN96CardImp::readPGHistRamCounterGroupC( csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   m_pRT->getCounterGroupC(OMNI0, z, y, x);
}
void CSCDPIN96CardImp::readPGHistRamCounterGroupD( csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   m_pRT->getCounterGroupD(OMNI0, z, y, x);
}
void CSCDPIN96CardImp::readPGHistRamCounterGroupE( csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   m_pRT->getCounterGroupE(OMNI0, z, y, x);
}
void CSCDPIN96CardImp::readPGHistRamCounterGroupF( csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   m_pRT->getCounterGroupF(OMNI0, z, y, x);
}

void CSCDPIN96CardImp::readPGHistRamPGData(csc::UINT32 *pgData)
{
    const csc::UINT32 startAddr = 0, endAddr = S_PGHRAM-1;
    m_pRT->hist_get_pg(OMNI0, 0x7fff, startAddr, endAddr, pgData);
    
}

void getFlatchStr(int tn, string& histStr)
{
   int strobe = (tn>>5) & 0x1;
   int expHi  = (tn>>0) & 0x1;
   int expLo  = (tn>>1) & 0x1;
   int actHi  = (tn>>2) & 0x1;
   int actLo  = (tn>>3) & 0x1;
   int fail   = (tn>>4) & 0x1;
   ostringstream oss;

   if (strobe == 0)
   {
      histStr = string("X");
      return;
   }

   if (strobe == 1 && expHi == 1 && expLo == 1)     oss << "H";
   if (strobe == 1 && expHi == 0 && expLo == 1)     oss << "M";
   if (strobe == 1 && expHi == 0 && expLo == 0)     oss << "L";

   if (((expHi != actHi) || (expLo != actLo)) && fail)
   {
      if (actHi == 1 && actLo == 1) { oss << "(H)"; }
      if (actHi == 0 && actLo == 1) { oss << "(M)"; }
      if (actHi == 0 && actLo == 0) { oss << "(L)"; }
      if (actHi == 1 && actLo == 0) { oss << " "; }
   }
   else
   {
      oss << " ";
   }

   histStr = string(oss.str());
} // getFlatchStr

void CSCDPIN96CardImp::getPGHistRAM(std::ostream& os,
                                    const std::vector<CSC::DMD::CSCHistRAMWriteOption>& eOptions,
                                    std::vector<std::string>& sigList,std::vector<csc::UINT32>& fcntA,
                                    std::vector<csc::UINT32>& fcntB, std::vector<csc::UINT32>& tgData)
{
   const csc::UINT32 startAddr = 0, endAddr = S_PGHRAM-1;
   const int offset = S_PGHRAM;
   const int numSig = sigList.size();
   csc::UINT32 pgData[S_PGHRAM * 15];   // S_PGHRAM rows, each row = 15 resources
   csc::UINT32 sigData, stopCond, counter, zSeg, ySeg, xSeg;
   csc::UINT32 lvmAddr = 0, dutFail = 0, deadDut = 0;
   STATUS rtn = OK;
   char buf[256];
   int i, j, t1Flatch, t2Flatch, t3Flatch, t4Flatch;
   string t1FlatchStr, t2FlatchStr, t3FlatchStr, t4FlatchStr;
   bool pf;

   os << "*++++++++++++++++*\n";
   os << "*    Counters    *\n";
   os << "*++++++++++++++++*\n\n";
   os << "Loop counters:\n";

   rtn  = m_pRT->getLoopCount0(OMNI0, counter);
   sprintf(buf, "  LC0: 0x%.8x\n", counter);
   os << buf;

   rtn |= m_pRT->getLoopCount1(OMNI0, counter);
   sprintf(buf, "  LC1: 0x%.8x\n", counter);
   os << buf;

   rtn |= m_pRT->getLoopCount2(OMNI0, counter);
   sprintf(buf, "  LC2: 0x%.8x\n", counter);
   os << buf;

   rtn |= m_pRT->getLoopCount3(OMNI0, counter);
   sprintf(buf, "  LC3: 0x%.8x\n\n", counter);
   os << buf;

   // cycle counter
   counter = getCycleCounter();
   sprintf(buf, "Cycle Counter = 0x%.8x\n\n", counter);
   os << buf;

   // stop condition
   stopCond = m_pRT->K2read(OMNI0, R_PG_STOP_COND);
   os << "PG Stop Condition: ";
   if (stopCond & 0x01)      os << "URAM Stop\n\n";
   else if (stopCond & 0x02) os << "Branch\n\n";
   else if (stopCond & 0x04) os << "No branch\n\n";
   else if (stopCond & 0x08) os << "Cycle Compare\n\n";
   else if (stopCond & 0x10) os << "Fail\n\n";
   else if (stopCond & 0x20) os << "Match\n\n";
   else if (stopCond & 0x40) os << "Multi-dut\n\n";
   else                      os << "Unknown\n\n";

   // counter groups
   rtn |= m_pRT->getCounterGroupA(OMNI0, zSeg, ySeg, xSeg);
   sprintf(buf, "CntrA(Z.Y.X)  0x%.2x.%.4x.%.4x\n", zSeg, ySeg, xSeg);
   os << buf;

   rtn |= m_pRT->getCounterGroupB(OMNI0, zSeg, ySeg, xSeg);
   sprintf(buf, "CntrB(Z.Y.X)  0x%.2x.%.4x.%.4x\n", zSeg, ySeg, xSeg);
   os << buf;

   rtn |= m_pRT->getCounterGroupC(OMNI0, zSeg, ySeg, xSeg);
   sprintf(buf, "CntrC(Z.Y.X)  0x%.2x.%.4x.%.4x\n", zSeg, ySeg, xSeg);
   os << buf;

   rtn |= m_pRT->getCounterGroupD(OMNI0, zSeg, ySeg, xSeg);
   sprintf(buf, "CntrD(Z.Y.X)  0x%.2x.%.4x.%.4x\n", zSeg, ySeg, xSeg);
   os << buf;

   rtn |= m_pRT->getCounterGroupE(OMNI0, zSeg, ySeg, xSeg);
   sprintf(buf, "CntrE(Z.Y.X)  0x%.2x.%.4x.%.4x\n", zSeg, ySeg, xSeg);
   os << buf;

   rtn |= m_pRT->getCounterGroupF(OMNI0, zSeg, ySeg, xSeg);
   sprintf(buf, "CntrF(Z.Y.X)  0x%.2x.%.4x.%.4x\n\n", zSeg, ySeg, xSeg);
   os << buf;

   os << "================================================================\n";
   sprintf(buf, "%-33s%-11s%s\n", "SIGNAL_NAMES", "FailCntA", "FailCntB");
   os << buf;
   os << "================================================================\n";

   for (i = 0; i < numSig; i++)
   {
      sprintf(buf, "%-33.32s%-11i%i\n", sigList.at(i).c_str(), fcntA.at(i), fcntB.at(i));
      os << buf;
   }

   m_pRT->hist_get_pg(OMNI0, 0x7fff, startAddr, endAddr, pgData);

   os << endl << "*++++++++++++++++*\n";
   os << "* PG History RAM *\n";
   os << "*++++++++++++++++*\n";
   os << "============================================================";
   os << "===========================================================\n";
   sprintf(buf, "%-6s%-6s%-5s%-6s%-16s%-16s%-21s%-17s%-10s%-7s%-5s%s\n", 
                "ADDR", "URAM", "Arm", "Trig", "Counters", "Loop Counters",
                "Address/Data", "LVM", "MultiDut", "Stack", "SP0", "SP1");
   os << buf;
   os << "============================================================";
   os << "===========================================================\n";

   for (i = 0; i < S_PGHRAM; i++)   // output PGHRAM
   {
      if ( ((pgData[i+14*offset] >> 28) & 0x1) && ((pgData[i+14*offset] >> 29) & 0x1) )   // if both armed & triggered
      {
         sprintf(buf, "%-6i%-6i%-5i%-6iCYC 0x%-10.8xLC0 0x%-10.8xADDR_M 0x%.2x%-10.8xADDR 0x%-10.8xFAIL %-5i0x%-5.1x%-5i%i\n",
                 i, (pgData[i+9*offset] & 0xffff), ((pgData[i+14*offset] >> 28) & 0x1),
                 ((pgData[i+14*offset] >> 29) & 0x1), (pgData[i] & 0xffffffff), 
                 (pgData[i+1*offset]), (pgData[i+11*offset] & 0xff), (pgData[i+10*offset] & 0xffffffff),
                 lvmAddr, dutFail, ((pgData[i+14*offset] >> 24) & 0xf), ((pgData[i+14*offset] >> 30) & 0x1),
                 ((pgData[i+14*offset] >> 31) & 0x1));
         os << buf;

         sprintf(buf, "%-23sRPT 0x%-10.8xLC1 0x%-10.8xDATA_M 0x%.6x%-6.4xCYC  0x%-10.8xDDut %i\n", "",
                 (pgData[i+5*offset] & 0xffffffff), (pgData[i+2*offset] & 0xffffffff),
                 (pgData[i+13*offset] & 0xfffff), ((pgData[i+12*offset] >> 16) & 0xffff),
                 (pgData[i+8*offset] & 0xffffffff), deadDut);
         os << buf;

         sprintf(buf, "%-23sREF 0x%-10.8xLC2 0x%-10.8xADDR_N 0x%.4x%.6x\n", "", 
                 (pgData[i+6*offset] & 0xffff), (pgData[i+3*offset] & 0xffffffff), (pgData[i+12*offset] & 0xffff), 
                 ((pgData[i+11*offset] >> 8) & 0xffffff));

         os << buf;
         sprintf(buf, "%-23sMATCH %-10iLC3 0x%-10.8xDATA_N 0x%.7x%-10.3x", "", 
                 ((pgData[i+9*offset] >> 16) & 0xffff), (pgData[i+4*offset] & 0xffffffff),
                 (pgData[i+14*offset] & 0xffffff), ((pgData[i+13*offset] >> 20) & 0xfff));
         os << buf;

         for (j = 0; j < numSig; j++)
         {
            sigData = tgData[i+j*offset];  // data for signal jth at location ith
            t1Flatch = (sigData >> 0)  & 0x3f;
            t2Flatch = (sigData >> 6)  & 0x3f;
            t3Flatch = (sigData >> 12) & 0x3f;
            t4Flatch = (sigData >> 18) & 0x3f;
            if ((((t1Flatch >> 4) & 0x1) == 1) || (((t2Flatch >> 4) & 0x1) == 1) ||
                (((t3Flatch >> 4) & 0x1) == 1) || (((t4Flatch >> 4) & 0x1) == 1))
            {
               pf = false;
               break;
            }
         } // for (j)

         if (pf) os << "<<<< PASS >>>>\n";
         else    os << "**** FAIL ****\n";

         os << "------------------------------------------------------------";
         os << "-----------------------------------------------------------\n";
      } // if both armed & triggered
   } // output PGHRAM

   os << endl << "*++++++++++++++++*\n";
   os << "* TG History RAM *\n";
   os << "*++++++++++++++++*\n";
   os << "========================================================================================\n";
   sprintf(buf, "%-8s%-8s%-33.32s%-8s%-8s%-8s%s\n", "ADDR", "URAM", "SIGNAL_NAMES", "T1", "T2", "T3", "T4");
   os << buf;
   os << "========================================================================================\n";

   for (i = 0; i < S_PGHRAM; i++)   // output TGHRAM
   {
      if (((pgData[i+14*offset] >> 28) & 0x1) && ((pgData[i+14*offset] >> 29) & 0x1))   // if both armed & triggered
      {
         for (j = 0; j < numSig; j++)
         {
            sigData = tgData[i+j*offset];  // data for signal jth at location ith
            t1Flatch = (sigData >> 0)  & 0x3f;
            t2Flatch = (sigData >> 6)  & 0x3f;
            t3Flatch = (sigData >> 12) & 0x3f;
            t4Flatch = (sigData >> 18) & 0x3f;
            getFlatchStr(t1Flatch, t1FlatchStr);
            getFlatchStr(t2Flatch, t2FlatchStr);
            getFlatchStr(t3Flatch, t3FlatchStr);
            getFlatchStr(t4Flatch, t4FlatchStr);

            sprintf(buf, "%-8i%-8u%-33.32s%-8s%-8s%-8s%s\n", i, (pgData[i+9*offset] & 0xffff),
                    sigList.at(j).c_str(), t1FlatchStr.c_str(), t2FlatchStr.c_str(),
                    t3FlatchStr.c_str(), t4FlatchStr.c_str());
            os << buf;
         }
         os << "----------------------------------------------------------------------------------------\n";
      }
   }

} // getPGHistRAM

void CSCDPIN96CardImp::routeEvents(const map<const CSCEvent, RouteID, CSCEvent>& mapEvents, 
    const set<UINT32>& setEventLines, multimap<UINT32, const CSCEvent*>& mapConnections)
{
    // check if the event line is enough 
    if (setEventLines.size() < mapEvents.size()) {
        CSCErrorNotEnoughEventLines e;
        e.setFormattedMessage(e.getFormat(), csc::getInstrumentName(keInstrumentType_DPin96), m_uiSlot); 
        THROW_FORMAT(e);
    }
    // make sure that the source signals have to be the same if multiple routes/lines applied
    map<csc::Channel, CSC::DMD::CSCEventType> chanMap;
    CSC::DMD::CSCEventType event;
    map<const CSCEvent, RouteID, CSCEvent>::const_iterator iterPath;
    for (iterPath = mapEvents.begin(); iterPath != mapEvents.end(); ++iterPath) { 
        event = iterPath->first.getEventType();
        if (event == CSC::DMD::EVTTYPE_DPIN96_COMP_HI) {
            chanMap[iterPath->first.getChannel()] = event; 
        } else {
//if (event != EVTTYPE_DPIN96_SYNC_IN0)
//{
            CSCErrorNotSupportedEventForDPIN96 e;
            THROW_FORMAT(e);
//}
        }
    }
    if (chanMap.size() > 1) {
        chanMap.clear();
        CSCErrorOnlyOneChannelCanBeRouted e;
        THROW_FORMAT(e);
    } 
    chanMap.clear();

    UINT32 trigLines = 0;
    set<UINT32>::const_iterator iterLine = setEventLines.begin();
    for (iterPath = mapEvents.begin(); iterPath != mapEvents.end(); ++iterPath, ++iterLine) { 

//event = iterPath->first.getEventType();
//if (event != EVTTYPE_DPIN96_SYNC_IN0)
//{
        tmsSetStartSignal(iterPath->first.getChannel()); 
//}
        trigLines |= 1 << *iterLine;  
        mapConnections.insert(pair<UINT32, const CSCEvent*>(*iterLine, &(iterPath->first)));
//#ifdef DEBUG_MODE
//        cout << iterPath->first << " routed to " << *iterLine << endl;
//#endif
    }
    m_pRT->K2write(BI, R_BI_COMP_TRIG_ENA, trigLines);
}

void CSCDPIN96CardImp::clearRoutes()
{
    tmsSignalClear();
    m_pRT->K2write(BI, R_BI_COMP_TRIG_ENA, 0x0);
    m_trigLines = 0;
}


void CSCDPIN96CardImp::reconcile_FCM( std::vector<csc::SignalID> &vecSigID,
				      std::vector<csc::ResID>    &vecResID,
				      std::vector<csc::Channel>  &vecChannel,
				      csc::UINT32 *pData0,
				      csc::UINT32 numVecData0,
				      csc::UINT32 *pData1,
				      csc::UINT32 numVecData1,
				      CSCDF_FailDataCol *pFailDataCol )
{

  reconcile_FCM( vecSigID,
		 vecResID,
		 vecChannel,
		 pData0,
		 numVecData0,
		 pData1,
		 numVecData1,
		 pFailDataCol );


}


void CSCDPIN96CardImp::initFormatLogicRam()
{
    // We can not simply just do init format logic ram, we have to call kalos init instead
    //m_pRT->tg_init_fmt_logic_rams();
    CSC::Services::eBpmType bpmType;
    UINT32 moduleCount;
    bool bTHMBPresent;
    CSCInstrumentManager::getIMInstance()->getConfig(bpmType, moduleCount, bTHMBPresent);
    m_pRT->kalos_init( getVenusType ( 0 ), bpmType);
}

csc::VecMemAddr CSCDPIN96CardImp::getValidScanAddress(csc::VecMemAddr uiAddr)
{


    csc::VecMemSize uiSize = getVMemDepth();
    csc::VecMemAddr retAddr = uiAddr;
    if (uiSize == VM_16M)
    {
        // align to 8 byte boundary
        if (uiAddr % 8)
        {
            retAddr = ((uiAddr >> 3) + 1) << 3;
        }        
    }
    else
    {
        if (uiAddr % 16)
        {
            retAddr = ((uiAddr >> 4) + 1) << 4;
        }        

    }
    return retAddr;
        
}

    void CSCDPIN96CardImp::initSFforStarBPM() 
{ 

/* It is to set SF for DPIN96 when BPM is star-based only
wl 0x10 0x3 // set page omni-both 
wl 0x81cc28 0x0 // A_PG_SF_DEL 
wl 0x81cc2c 0x1d // A_PG_SF_BACK_DEL 
wl 0x81cc34 0x1 // A_PG_SF_BACK_OUT_DEL 
wl 0x10 0x4 // set page IC 
wl 0x800084 0x9895 // A_IC_SF_PIPE_DPTH major=24, minor=21 for star BPM
*/
    if (CSCTHConfigMap::getInstance()->isStarBPM()) {
        writePageDPIN96Reg(dpin96::Page_Omni_All, A_PG_SF_DEL, 0x0);   
        writePageDPIN96Reg(dpin96::Page_Omni_All, A_PG_SF_BACK_DEL, 0x1d);  
        writePageDPIN96Reg(dpin96::Page_Omni_All, A_PG_SF_BACK_OUT_DEL, 0x1);  
        writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_SF_PIPE_DPTH, 0x9895);  
    }
}


void 
CSCDPIN96CardImp::getAllAcTgEdgeTypes ( std::vector< int>& allTgEdgeTypes )
{
    m_nvm->getAllAcTgEdgeTypes ( allTgEdgeTypes );
}

void 
CSCDPIN96CardImp::setAcCalRevLevel ( unsigned int majorRev,
				     unsigned int minorRev )
{
    m_nvm->setAcCalRevLevel ( majorRev, minorRev );
}

void 
CSCDPIN96CardImp::getAcCalRevLevel ( unsigned int& majorRev,
				     unsigned int& minorRev )
{
    m_nvm->getAcCalRevLevel ( majorRev, minorRev );
}

void 
CSCDPIN96CardImp::setAcCalibratedState ( bool  calibratedState )
{
    m_nvm->setAcCalibratedState ( calibratedState );
}

void 
CSCDPIN96CardImp::getAcCalibratedState ( bool& calibratedState )
{
    m_nvm->getAcCalibratedState ( calibratedState );
}
    
void 
CSCDPIN96CardImp::setAcCalibrationDate ( const time_t& date )
{
    m_nvm->setAcCalibrationDate ( date );
}

void 
CSCDPIN96CardImp::getAcCalibrationDate ( time_t& date )
{
    m_nvm->getAcCalibrationDate ( date );
}

//-------------------------------------------------------------------
//
void
CSCDPIN96CardImp::setAcCalVenusType ( unsigned int dieId )
{
    m_nvm->setAcCalVenusType ( CSC::DMD::VenusDieId::venusIdToVenusType ( dieId ) );
}

//-------------------------------------------------------------------
//
void
CSCDPIN96CardImp::getAcCalVenusType ( unsigned int& venusType )
{
    m_nvm->getAcCalVenusType ( venusType );
}

//-------------------------------------------------------------------
//
void
CSCDPIN96CardImp::setAcCalTimeScale ( double timeScale )
{
    m_nvm->setAcCalTimeScale ( timeScale );
}

//-------------------------------------------------------------------
//
void
CSCDPIN96CardImp::getAcCalTimeScale ( double& timeScale )
{
    m_nvm->getAcCalTimeScale ( timeScale );

}
    
//-------------------------------------------------------------------
//
void 
CSCDPIN96CardImp::setAcCalibrationData ( const std::string&                              edgeType,
					  const std::vector< std::vector<unsigned int> >& calValues)
{
    m_nvm->setAcCalibrationData ( edgeType, calValues);
}

//-------------------------------------------------------------------
//
void 
CSCDPIN96CardImp::getAcCalibrationData ( const std::string&                        edgeType,
					 std::vector< std::vector<unsigned int> >& calValues)
{
    m_nvm->getAcCalibrationData ( edgeType, calValues);
}

//-------------------------------------------------------------------
//
void 
CSCDPIN96CardImp::saveAcCalibrationData ( )
{
    m_nvm->saveAcCalibrationData (  );
}

//-------------------------------------------------------------------
//
void
CSCDPIN96CardImp::setAcCalTypeLegacyCommonNode ( )
{
    m_nvm->setAcCalTypeLegacyCommonNode ( );
}
    
// for DCM additions
void CSCDPIN96CardImp::setStopCounter(const csc::UINT32 stopCounter)
{
    m_pVecBlkTrnsp->set_dcm_stop_counter(stopCounter);
}

csc::UINT32 CSCDPIN96CardImp::getStopCounter()
{
    return m_pVecBlkTrnsp->get_dcm_stop_counter();
}

void CSCDPIN96CardImp::enableStopCounter()
{
    m_pVecBlkTrnsp->enable_dcm_stop_counter();
}

void CSCDPIN96CardImp::disableStopCounter()
{
    m_pVecBlkTrnsp->disable_dcm_stop_counter();
}

CSC::DMD::CSCEnableStatus CSCDPIN96CardImp::getStopCounterStatus()
{
    CSC::DMD::CSCEnableStatus status;
    UINT32 data = m_pVecBlkTrnsp->get_dcm_stop_counter_status();
    if (data == 0x0) {  // stop counter is disabled
        status = CSC::DMD::DISABLE;
    } else {
        status = CSC::DMD::ENABLE;
    }
    return status;
}

void CSCDPIN96CardImp::selectCaptureAttribute(const CSC::DMD::CSCDCMAttr attribute, int mc_num)
{
    if (attribute == DCM_ATTR_NOCHANGE) {
        return;
    }
    UINT32 ctrlBit;
    switch (attribute) {
    case  DCM_ATTR_TAG_CYC:
        ctrlBit = 0x0;
        break;
    case DCM_ATTR_VEC:
        ctrlBit = 0x1;
        break;
    case  DCM_ATTR_CYC:
        ctrlBit = 0x2;
        break;
    case  DCM_ATTR_APG:
        ctrlBit = 0x3;
        break;
    case DCM_ATTR_VEC_CYC:
        // degrade to DCM_ATTR_CYC if this is a 16M board because only 32M boards have this capability
        ctrlBit = m_is32M ? 0x4 : 0x2;
        break;
    default:
        ctrlBit = 0x2;
        break;
    }
    m_pVecBlkTrnsp->set_dcm_capture_attribute(ctrlBit, mc_num);
}

CSC::DMD::CSCDCMAttr CSCDPIN96CardImp::getCaptureAttribute(int mc_num)
{
    CSC::DMD::CSCDCMAttr attr;
    UINT32 ctrlBit = m_pVecBlkTrnsp->get_dcm_capture_attribute(mc_num);
    switch (ctrlBit) {
    case 0:
        attr = DCM_ATTR_TAG_CYC;
        break;
    case 1:
        attr = DCM_ATTR_VEC;
        break;
    case 2:
        attr = DCM_ATTR_CYC;
        break;
    case 3:
        attr = DCM_ATTR_APG;
        break;
    case 4:
        attr = DCM_ATTR_VEC_CYC;
        break;
    default:
        attr = DCM_ATTR_CYC; // This might pose problem when DCM is setup for mode 1, which is internally used for waveform tool.
        break;
    }
    return attr;
}


void CSCDPIN96CardImp::setArmControl(const CSC::DMD::CSCDCMArm armCtrl)
{
    UINT32 armCtrlBit;
    switch (armCtrl) {
        case DCM_ARM_ALWAYS:
           armCtrlBit = 0x1;
           break;
        case DCM_ARM_DISABLE:
            armCtrlBit = 0x0;
           break;
        case DCM_ARM_ADDR:
            armCtrlBit = 0x2;
           break;           
        default: // always
            armCtrlBit = 0x1;
            break;
    }
    m_pVecBlkTrnsp->set_dcm_arm_ctrl(armCtrlBit);
}

CSC::DMD::CSCDCMArm CSCDPIN96CardImp::getArmControl()
{
    CSC::DMD::CSCDCMArm armCtrl = DCM_ARM_ALWAYS;
    UINT32 armCtrlBit = m_pVecBlkTrnsp->get_dcm_arm_ctrl();
    switch (armCtrlBit) {
        case 1:
           armCtrl = DCM_ARM_ALWAYS;
           break;
        case 0:
           armCtrl = DCM_ARM_DISABLE;
           break;
        case 2:
           armCtrl = DCM_ARM_ADDR;
           break;           
        default: // always
            armCtrl = DCM_ARM_ALWAYS;
            break;
    }
    return armCtrl;
}

void CSCDPIN96CardImp::setArmAddr(const unsigned long long vMemAddr)
{
    m_pVecBlkTrnsp->set_dcm_arm_addr(vMemAddr);
}

void CSCDPIN96CardImp::getArmAddr(unsigned long long &vMemAddr)
{
    vMemAddr = m_pVecBlkTrnsp->get_dcm_arm_addr();
}


void CSCDPIN96CardImp::setTrigCycle(const csc::UINT32 cycle)
{
    m_pVecBlkTrnsp->set_dcm_trig_cycle(cycle);
}

csc::UINT32 CSCDPIN96CardImp::getTrigCycle()
{
    return m_pVecBlkTrnsp->get_dcm_trig_cycle();
}

void CSCDPIN96CardImp::setTrigControl(const CSC::DMD::CSCDCMTrig trig)
{
    UINT32 trigCtrlBit;
    switch (trig) {
        case DCM_TRIG_ALWAYS:
           trigCtrlBit = 0x1;
           break;
        case DCM_TRIG_DISABLE:
            trigCtrlBit = 0x0;
           break;
        case DCM_TRIG_IMMEDIATE:
            trigCtrlBit = 0x2;
           break;           
        case DCM_TRIG_CYCLE:
            trigCtrlBit = 0x3;
            break;           
        default: // trig always
            trigCtrlBit = 0x1;
            break;
    }
    m_pVecBlkTrnsp->set_dcm_trig_ctrl(trigCtrlBit);
}

CSC::DMD::CSCDCMTrig CSCDPIN96CardImp::getTrigControl()
{
    CSC::DMD::CSCDCMTrig trigCtrl;
    UINT32 trigCtrlBit = m_pVecBlkTrnsp->get_dcm_trig_ctrl();
    switch (trigCtrlBit) {
        case 1:
           trigCtrl = DCM_TRIG_ALWAYS;
           break;
        case 0:
           trigCtrl = DCM_TRIG_DISABLE;
           break;
        case 2:
           trigCtrl = DCM_TRIG_IMMEDIATE;
           break;           
        case 3:
           trigCtrl = DCM_TRIG_CYCLE;
           break;           
        default: // always
           trigCtrl = DCM_TRIG_ALWAYS;
           break;
    }
    return trigCtrl;
}

void CSCDPIN96CardImp::resetArmTrig()
{
    m_pVecBlkTrnsp->enable_enhanced_dcm_filter();

    m_pVecBlkTrnsp->reset_dcm_arm_trig();               

    UINT32 mode = 0xa; // use FC/DC range
    m_pVecBlkTrnsp->set_dcm_qualify_mode(mode); 
}

void CSCDPIN96CardImp::setDCMQualifyMode(const csc::UINT32 mode)
{ 
    m_pVecBlkTrnsp->set_dcm_qualify_mode(mode); 
}

void CSCDPIN96CardImp::setCaptureRangeToExcludeMatchCycles(UINT32 address, UINT32 value)
{
      std::map<csc::VecMemAddr, csc::UINT32> matchLoops;
      std::map<csc::VecMemAddr, csc::UINT32>::iterator iter;
      if (CSCInstrumentManager::getIMInstance()->getMatchCaptureMode() == NEVER_CAPTURE) { // exclude match cycles
          CSCInstrumentManager::getIMInstance()->getMatchLoops(matchLoops);
          for (iter = matchLoops.begin(); iter != matchLoops.end(); ++iter) {
              if (iter->first > address) {
                  m_pVecBlkTrnsp->setFC_End(iter->first - 1, value);
                  m_pVecBlkTrnsp->setFC_Start(iter->first + 1, value);
              }
          }
      }
}

void CSCDPIN96CardImp::setCaptureRangeForMatchCycles(UINT32 address, UINT32 value)
{
      std::map<csc::VecMemAddr, csc::UINT32> matchLoops;
      std::map<csc::VecMemAddr, csc::UINT32>::iterator iter;
      CSCInstrumentManager::getIMInstance()->getMatchLoops(matchLoops);
      for (iter = matchLoops.begin(); iter != matchLoops.end(); ++iter) {
          if (iter->first > address) {
              m_pVecBlkTrnsp->setFC_Start(iter->first, value);
              m_pVecBlkTrnsp->setFC_End(iter->first, value);
          }
      }
}


void CSCDPIN96CardImp::dcmInit()
{
    m_pVecBlkTrnsp->reset_cgen_csr();
    resetArmTrig();
    //selectCaptureAttribute(CSC::DMD::DCM_ATTR_CYC);
    disableStopCounter();
}
// end of DCM additions


void CSCDPIN96CardImp::setSTILTagFieldSize(CSCSTILTagSize tagSize)
{
    switch (tagSize)
    {
    case (TagSize_15bits):
        m_pVecBlkTrnsp->set_vmc_vgen_csr(dpin96::VMC_VGEN_STILTAG_15BITS);
        break;
    default: // default is 16 bits
        m_pVecBlkTrnsp->set_vmc_vgen_csr(dpin96::VMC_VGEN_STILTAG_16BITS);
    }
}

void CSCDPIN96CardImp::enableTagCounters(bool enableOmni, bool enableVmc, bool enableConcurrent)
{
    UINT32 data = 0;
    if (enableOmni)
    {
        data |= dpin96::VMC_VGEN_EN_OMNI_CTR;
    }
    if (enableVmc)
    {
        data |= dpin96::VMC_VGEN_EN_VMC_CTR;
    }
    if (enableConcurrent)
    {
        data |= dpin96::VMC_VGEN_EN_CONCURRENT_CTR;
    }
    m_pVecBlkTrnsp->set_vmc_vgen_csr(data);
}


UINT32 CSCDPIN96CardImp::getOMNITagCounter(UINT32 mc_num)
{
    return m_pVecBlkTrnsp->get_vmc_vgen_omnitag_count(mc_num);
}

UINT32 CSCDPIN96CardImp::getVMCTagCounter(UINT32 mc_num)
{
    return m_pVecBlkTrnsp->get_vmc_vgen_vmctag_count(mc_num);
}

UINT32 CSCDPIN96CardImp::getConcurrentTagCounter(UINT32 mc_num)
{
    return m_pVecBlkTrnsp->get_vmc_vgen_concurrent_count(mc_num);
}

UINT32 CSCDPIN96CardImp::getDiscrepantConcurrentCycle(UINT32 mc_num)
{
    return m_pVecBlkTrnsp->get_vmc_vgen_firsterror_count(mc_num);
}
void CSCDPIN96CardImp::loadAPGCaptureConfig(std::vector<CSC::DMD::CSCAPGResourceID>& rows, 
                             std::vector<CSC::DMD::CSCAPGResourceID>& columns)
{
    unsigned int i;
    for (i = 0; i < rows.size() ; ++i)
    {
        writePageDPIN96Reg(dpin96::Page_Omni_All,A_PG_ECR_ADD_MX + i*4,rows[i]);
    }
    for (i = 0; i < columns.size() ; ++i)
    {
        writePageDPIN96Reg(dpin96::Page_Omni_All,A_PG_ECR_ADD_MX + 64 + i*4,columns[i]);
    }

}



static int badStep ;
#ifdef VER_CAL_BEST_FIT_OUTPUT
int chnIndx = 0 ;
int storeFlag = 0 ;
static int signed_min_dva[N_BOARD_CHNL][VERNIER_STEPS] ;
#endif
void CSCDPIN96CardImp::bestFit32(int nano_v[], int pico_v[], UINT32 cvrn[], float tempFactor)
{
	int j, vv, dva, xx, nano, n, x, jj=0, exp, min_dva, pico; 
	static int nano_dly[NANO_TAPS], v[1024];
	int foundVernBase = 0 ;
	int calVernBase ;
	int foundMinDva ;
	badStep = -1 ;
	if ( m_bForceTemperatureFactorOfOne == true ) tempFactor = 1.0 ;

	nano_dly[0] = 0;
	for (nano=1; nano<NANO_TAPS; nano++) {
		nano_dly[nano] = nano_dly[nano-1] + nano_v[nano-1];
	}

	n=0;
	for (nano=0; nano<NANO_TAPS; nano++) {
		for (pico=0; pico<ALL_PICO_COMB; pico++) {
			v[n] = (int)((nano_dly[nano] + pico_v[pico]) * tempFactor );
			if ( ! foundVernBase ) { 
				if ( v[n] > (int)(VERNIER_BASE_PS*PICO2FEMTO) ) { 
					foundVernBase = 1 ; calVernBase = n ; 
				} 
			}
			n++;
		}
	}
	cvrn[0] = (VERNIER_BASE_PS)? calVernBase : 0  ;
	signed_min_dva[chnIndx%N_BOARD_CHNL][0] = 0 ;
	// TLSB_PS = 19.53125, PICO2FEMTO = 1000.0, VERNIER_STEPS = 128
        double tlsb_ps = RtActivePeriod::Instance()->getActivePeriodLSB() * 1e12;
	for (n=1, xx=(cvrn[0])?(calVernBase/4):1,foundMinDva=0; n<VERNIER_STEPS; n++) {
		exp = (int) (n*tlsb_ps*PICO2FEMTO+0.5+VERNIER_BASE_PS*PICO2FEMTO);
		x = xx;
		for (j=x+127, min_dva=1000000; j>=x; j--) {
			vv = v[j];
			dva = abs(exp - vv);
			if (min_dva > dva)
			{ 
				foundMinDva = 1 ;
				min_dva = dva; jj = j; 
#ifdef VER_CAL_BEST_FIT_OUTPUT
				if ( storeFlag ) signed_min_dva[chnIndx%N_BOARD_CHNL][n] = exp - vv ;
#endif
			}
			if (vv > exp)
			{
				xx = j - 32 ;
				xx = ( xx < 1 ) ? 1 : xx ;
			}
		}
		if ( ! foundMinDva )  badStep = n ; 
		cvrn[n] = jj;
	}
#if 0
	if ( storeFlag ) {
		cout << endl << "channel index is " << chnIndx << endl ;
		if (  ( chnIndx % N_BOARD_CHNL ) == 95  ) {
			for ( j = 0 ; j < VERNIER_STEPS ; j++ ){
				cout << endl << "step" << j ;
				for ( n = 0 ; n < N_BOARD_CHNL ; n++ ) {
					cout << signed_min_dva[n][j]/1000.0 <<"\t" ;
				}
			}
			cout << endl ;
		} 
	}
#endif
}

double CSCDPIN96CardImp::icdt2VernierFactor (double tmDelta)
{
	float extTempDiff;
	char* envValue = getenv("VERNIER_CAL_TEMPERATURE_DIFF") ;
    double 
        tdiff = tmDelta / 20e-12, factor;

	if ( envValue != NULL ) 
		if ( 1 == sscanf(envValue,"%f",&extTempDiff) ) 
            tdiff = extTempDiff  ;
    factor =  1.0 + tdiff *4/2500 ;

#ifdef DEBUG_MODE
//    printf(">>> DEBUG icdt2VernierFactor : tdiff = %f, factor = %f\n", tdiff, factor);
#endif

    if ( factor < 0.9 || factor > 1.1 ) //1.5% is 10degC, 10% is unlikely
    { 
#ifdef DEBUG_MODE
		cerr    << endl 
			<< "Error: in " <<  __FILE__ << " line " << __LINE__ 
			<< " found bad temp factor in S" << m_uiSlot 
			<< " bad tempFactor " <<  factor
			<< endl ;
#endif
        factor = 1.0 ;
    }
	if ( m_bForceTemperatureFactorOfOne ) 
        factor = 1.0;
    return factor;
}

void CSCDPIN96CardImp::tempFactorCalculation(unsigned int startChannel, unsigned int endChannel)
{
   double tm0, tm1;

   //the correction factor applied to vernier delay is no longer a per channel unique number, it is the same
   //for all channels.  

   TempBaselineCalStruct tempBaselineData;
   Slot2SlotCalStruct slot2SlotData;

   //Get current EEPROM data and extract temperature to get
   //temperature differential
   m_nvm->getTempBaselineCalData(tempBaselineData);
   m_nvm->getSlot2SlotCalData(slot2SlotData);

   LTXC::Core::TesterBusIf testerBusIf;
   std::string const &testerType(testerBusIf.getSystemConfiguratorName());
   bool const isPhxTester(!testerType.compare("PHX"));

#ifdef _USE_NEW_PHX_CODE_
   if (isPhxTester)
   {
#ifdef DEBUG_MODE
      printf(">>>DEBUG CSCDPIN96CardImp::tempFactorCalculation for PHX : startChannel = %d, endChannel = %d\n", startChannel, endChannel);
#endif
      double lenDeltas[96];
      double adjLens[96];
      int chNum;

      for (chNum = 0; chNum < 96; chNum++)
      {
         lenDeltas[chNum] = slot2SlotData.m_slot2SlotCalIncident[chNum] -
            tempBaselineData.m_tIncident[chNum];
      }

      for (chNum = startChannel; chNum < endChannel; chNum++)
      {
         //printf(">>> DEBUG channel %d raw length delta = %fpS (%fnS - %fnS : current incident - baseline incident \n",
         //       chNum, lenDeltas[chNum] * 1e12,
         //       slot2SlotData.m_slot2SlotCalIncident[chNum] * 1e9,
         //       tempBaselineData.m_tIncident[chNum] * 1e9);

      }

      for (chNum = 0; chNum < 96; ++chNum)
         temperatureFactors[chNum] = icdt2VernierFactor(lenDeltas[chNum]);  //Use straight value

   }  //if PHX
   else
#endif
   {
      m_nvm->calcAvgDelTincident(tm0, tm1);

      if(startChannel < 48)
         fill(&temperatureFactors[startChannel], &temperatureFactors[min<int>(48, endChannel) ], icdt2VernierFactor(tm0));

      if(endChannel >= 48)
         fill(&temperatureFactors[max<int>(48, startChannel)], &temperatureFactors[endChannel], icdt2VernierFactor(tm1));

   }  //if !PHX

}

void CSCDPIN96CardImp::init_vernier_cal_ram_wBestFit(unsigned int startChannel, unsigned int endChannel )
{
	csc::UINT32 cvrn[S_TG_ALL_VRN_CAL_RAM]; 
	int  pico32[N_BOARD_CHNL][ALL_PICO_COMB], nano[N_BOARD_CHNL][NANO_TAPS];
	VernierCalStruct getVernCalTest;
	m_nvm->getVernPicoNanoCalData ( getVernCalTest );
	tempFactorCalculation(startChannel, endChannel);

#if 0 && DEBUG_MODE
	cout << "Vernier Temperature Correction factor of " << temperatureFactors[0] << endl ;
#endif
	for( csc::UINT32 i = startChannel; i <  endChannel; i++)
	{
#ifdef DEBUG_MODE
//           printf(">>> DEBUG init_vernier_cal_ram_wBestFit : channel %d Vern Temp Corr factor of %f\n", i, temperatureFactors[i]);
#endif
		// If data is valid, load new Vernier cal, otherwise the default value will be unchanged
		if(getVernCalTest.m_valid[(i%N_BOARD_CHNL)*TGS_PER_CHAN] == true)
		{
			for(int k=0; k<NANO_TAPS; k++)
			{
				pico32[i][k] = getVernCalTest.m_Delays[(i%N_BOARD_CHNL)*TGS_PER_CHAN].m_picoData[k];
				nano[i][k] = getVernCalTest.m_Delays[(i%N_BOARD_CHNL)*TGS_PER_CHAN].m_nanoData[k];
			}
			bestFit32(&nano[i][0], pico32[i], cvrn, temperatureFactors[i] );
			if ( badStep != -1 ) {
				cerr	<<  endl 
					 << "Error: in " <<  __FILE__ << " line " << __LINE__
					<< ", bestFit32 returned error S" << m_uiSlot 
					<< " for channel " << i 
					<< " last bad step " << badStep << endl ;
				//replace with default data
				for ( int j = 0 ; j < S_TG_ALL_VRN_CAL_RAM ; j++ )
					cvrn[j] = VernierPalette_tt[j] ;
			}
			m_pRT->vp_set_vp(i);
			for( int j = 0; j < S_TG_ALL_VRN_CAL_RAM ; j++)
			{ //write same value to all 8 TGs for same channel
				m_pRT->K2writeOffset(ALL_OMNI, CVRN_R[0][0], j, cvrn[j]);
				m_pRT->K2writeOffset(ALL_OMNI, CVRN_R[0][1], j, cvrn[j]);
				m_pRT->K2writeOffset(ALL_OMNI, CVRN_R[0][2], j, cvrn[j]);
				m_pRT->K2writeOffset(ALL_OMNI, CVRN_R[0][3], j, cvrn[j]);
				m_pRT->K2writeOffset(ALL_OMNI, CVRN_R[1][0], j, cvrn[j]);
				m_pRT->K2writeOffset(ALL_OMNI, CVRN_R[1][1], j, cvrn[j]);
				m_pRT->K2writeOffset(ALL_OMNI, CVRN_R[1][2], j, cvrn[j]);
				m_pRT->K2writeOffset(ALL_OMNI, CVRN_R[1][3], j, cvrn[j]);
			}
		}
		else{
			//Do nothing
			//A previous call to init_vernier_cal_ram() is executed if delay values are invalid
    			//OC 2/24/09 CSC00164756
		}
	}
}
unsigned int CSCDPIN96CardImp::connectUtilityChnlToTestPoint 
    ( utility_channel utilSignal, test_point tpt )
{
    typedef vector<csc::UINT32> RevVec;
    RevVec rev; 
    csc::UINT32		vmcRev;
    csc::UINT32		vmcVer;
    csc::UINT32		vmcBuild;

	getMCVersion( 0, vmcRev, vmcVer, vmcBuild);

    rev.push_back(vmcRev);
    rev.push_back(vmcVer);
    rev.push_back(vmcBuild);

    csc::UINT32 
        min16[] = {4, 1, 1},
        min32[] = {5, 2, 7},
        min64[] = {6, 1, 2};
    pair <RevVec::iterator, csc::UINT32*> spot;

    if (is16MegType())         spot = mismatch(rev.begin(), rev.end(), min16);
	else if (m_hwVersion < 50) spot = mismatch(rev.begin(), rev.end(), min32);
	else                       spot = mismatch(rev.begin(), rev.end(), min64);

    if ((spot.first != rev.end()) && (*spot.first < *spot.second))
        THROW_FORMAT(CSCErrorServicesInstrTypeNotSupportAPIException
            ("No Support for Utility Channel with this Firmware Version"));

    unsigned int adrs = 0 ;
    unsigned int muxSetting = 0;

    switch ( utilSignal ) 
    {
    case Util_Ch0 : muxSetting = 0x10;  break;
    case Util_Ch1 : muxSetting = 0x11;  break;
    case Util_Ch2 : muxSetting = 0x12;  break;
    case Util_Ch3 : muxSetting = 0x13;  break;
    }

    switch ( tpt ) 
    {
    case TestPt0 : adrs = A_IC_SCOP_TP1; break;
    case TestPt1 : adrs = A_IC_SCOP_TP2; break;
    }

    // select the utility channel
    writePageDPIN96Reg( dpin96::Page_IC_0, adrs, muxSetting );
    // ENABLE IT ON THE omni
    unsigned int uch = getVPM()->getUtil_DiagMapOffset() + utilSignal - Util_Ch0;
    csc_rt::UINT vplist[] = {1, uch};
    RtTgEnaDis  mode = RT_TG_ENABLE;
    getKalosRT()->w_rt_tg_set_chan_ena_dis_edge(vplist, &mode);
    // Make sure its vernier is set up.
    DPIN96FixtureCalLoader FCalLoad( &m_instInfo );
    FCalLoad.init_vernier_cal_ram(uch, uch + 1);
    return uch;
}

void CSCDPIN96CardImp::resetDeserializer()
{
    m_pVecBlkTrnsp->resetDeserializer();
}

void CSCDPIN96CardImp::configDeserializer( unsigned int wordSize, 
                                           bool endianMode, 
                                           unsigned int* arrDESSignal)
{
	m_pVecBlkTrnsp->configDeserializer(wordSize, endianMode, arrDESSignal);
}


void CSCDPIN96CardImp::setupFrameSignal(unsigned int* arrDESFrameSignal)
{

	m_pVecBlkTrnsp->setupFrameSignal(arrDESFrameSignal);
}

void CSCDPIN96CardImp::disableDeserializers()
{

	m_pVecBlkTrnsp->disableDeserializers();
}

csc::UINT32 CSCDPIN96CardImp::getCaptureDESRecordCount(csc::Channel channel, unsigned int DESNum, csc::UINT32& residualCount)
{
	csc::UINT32 DESRecordCount = 0;
	csc::UINT32 data;
	
		switch(DESNum){
			case 0:
				readPageDPIN96Reg( dpin96::Page_MemCtrl_0, A_VMC_CGEN_DES0_COUNT, DESRecordCount);
				readPageDPIN96Reg( dpin96::Page_MemCtrl_0, A_VMC_CGEN_DES0, data);
				residualCount = (data >> 20) & 0x1F;
				break;
			case 1:
				readPageDPIN96Reg( dpin96::Page_MemCtrl_0, A_VMC_CGEN_DES1_COUNT, DESRecordCount);
				readPageDPIN96Reg( dpin96::Page_MemCtrl_0, A_VMC_CGEN_DES1, data);
				residualCount = (data >> 20) & 0x1F;
				break;
			case 2:
				readPageDPIN96Reg( dpin96::Page_MemCtrl_0, A_VMC_CGEN_DES2_COUNT, DESRecordCount);
				readPageDPIN96Reg( dpin96::Page_MemCtrl_0, A_VMC_CGEN_DES2, data);
				residualCount = (data >> 20) & 0x1F;
				break;
			case 3:
				readPageDPIN96Reg( dpin96::Page_MemCtrl_0, A_VMC_CGEN_DES3_COUNT, DESRecordCount);
				readPageDPIN96Reg( dpin96::Page_MemCtrl_0, A_VMC_CGEN_DES3, data);
				residualCount = (data >> 20) & 0x1F;
				break;       	       
			case 4:
				readPageDPIN96Reg( dpin96::Page_MemCtrl_1, A_VMC_CGEN_DES0_COUNT, DESRecordCount);
				readPageDPIN96Reg( dpin96::Page_MemCtrl_1, A_VMC_CGEN_DES0, data);
				residualCount = (data >> 20) & 0x1F;
				break;
			case 5:
				readPageDPIN96Reg( dpin96::Page_MemCtrl_1, A_VMC_CGEN_DES1_COUNT, DESRecordCount);
				readPageDPIN96Reg( dpin96::Page_MemCtrl_1, A_VMC_CGEN_DES1, data);
				residualCount = (data >> 20) & 0x1F;
				break;
			case 6:
				readPageDPIN96Reg( dpin96::Page_MemCtrl_1, A_VMC_CGEN_DES2_COUNT, DESRecordCount);
				readPageDPIN96Reg( dpin96::Page_MemCtrl_1, A_VMC_CGEN_DES2, data);
				residualCount = (data >> 20) & 0x1F;
				break;
			case 7:
				readPageDPIN96Reg( dpin96::Page_MemCtrl_1, A_VMC_CGEN_DES3_COUNT, DESRecordCount);
				readPageDPIN96Reg( dpin96::Page_MemCtrl_1, A_VMC_CGEN_DES3, data);
				residualCount = (data >> 20) & 0x1F;
				break;
		}
	

	return DESRecordCount;
}

void CSCDPIN96CardImp::writeMaskedVectorData(	
    const csc::UINT32 page,
	const std::map<csc::UINT32, MaskedWordInfo>& vmcDataMap)
{
    /*//debugging
    std::cout << "Page=" << page << " Data=Count" << vmcDataMap.size() << std::endl;
    */
    

    //return, if there are no data to write to HW
    if( 0 == vmcDataMap.size() )
    {
        return;
    }
    
    bool writeStatus;

    //>>>writing to hardware    
    std::map<csc::UINT32, MaskedWordInfo>::const_iterator iter;
    for(iter = vmcDataMap.begin();
        iter != vmcDataMap.end();
        ++iter)
    {
        /*//for debugging
        std::cout << "Page=" << page << " Reg= A_VMC_VLC_DIRECT_ACCESS_" << hex <<iter->first <<  " Data=" << hex << iter->second.m_data << " Mask=" << hex << iter->second.m_mask << std::endl;
        */
        
            
        //set mask, works only since DPIN96 VMC-4.6.8/5.3.9 FW versions      
        this->writePageDPIN96Reg(
            page, 
            0x80403c, //TODO: register number A_VMC_VLC_DA_MASK in dmd_addr.h
            iter->second.m_mask);//mask data
                               
        /*//for debugging
        UINT32 temp;
        this->readPageDPIN96Reg(page, iter->first, temp);
        std::cout << "Before writing: Data=" << hex << temp << std::endl;
        */
        
      
        //set data                
        writeStatus = this->writePageDPIN96Reg(
            page,
            iter->first, //register number A_VMC_VLC_DIRECT_ACCESS_#
            iter->second.m_data);//raw data
            
        if(!writeStatus)
        {
            //for debugging
            //std::cout << "A_VMC_VLC_DIRECT_ACCESS_"<< hex << iter->first <<" writing is failed." << std::endl;
            continue;
        }
        
        /*//for debugging
        this->readPageDPIN96Reg(page, iter->first, temp);
        std::cout << "After writing: Data=" << hex << temp << std::endl;    
        dec(std::cout);
        */
                       
    }
    
     writeStatus = this->writePageDPIN96Reg(
            page,
            A_VMC_VLC_CSR,
            dpin96::VMC_FLUSH_NOW_VAL);
            
    if(!writeStatus)
    {
        /*//for debugging
        std::cout << "A_VMC_VLC_CSR writing is failed." << std::endl;
        */
    }
    //<<<
}

void CSCDPIN96CardImp::enableDeserializerMode()
{
	m_pVecBlkTrnsp->enableDeserializerMode();
}


// use by deserializer func
void 
CSCDPIN96CardImp::getDESCaptureDataBySite( const csc::UINT32 startAddr, 
                                           const csc::UINT32 userVecCount, 
                                           csc::UINT32 *pData,
                                           std::vector<csc::Channel>& vecChannel,  
                                           const CSC::DMD::CSCDCMMode dcmMode,
                                           const CSC::Services::DCMFilterMode filterMode,
                                           const CSC::Services::DCMRecordSize recSize,
                                           std::vector<UINT32> &vecDESNum
											                        )
{
    if( dcmMode == DCM_HW ) { 
    
        //UINT32 maxSiteNum = 1;
        bool   bOmni0     = false;
        bool   bOmni1     = false;
        UINT32 mc_num     = 0;  
        vector<Channel>::const_iterator chanIter;
        for( chanIter =  vecChannel.begin();
             chanIter != vecChannel.end();
             ++chanIter ) {
            if( *chanIter < 48 ) {
                bOmni0 = true;
                mc_num = 0;
            } else {
                bOmni1 = true;
                mc_num = 1;
            }
        }    

        if( (bOmni0 == true) && ( bOmni1 == true ) )   {
            CSCErrorDPIN96DCMXferSetup e("DCM transfer uses 2 vmc");
            e.setFormattedMessage(e.getFormat(), "");
	        THROW_FORMAT(e);

        }
    
        bOmni0 = false; bOmni1 = false;
        vector<UINT32>::const_iterator vecIter;
        for( vecIter =  vecDESNum.begin();
             vecIter != vecDESNum.end();
             ++vecIter ) {
            if( *vecIter < 4 ) {
                bOmni0 = true;
            } else {
                bOmni1 = true;
            }
        } 

        if( (bOmni0 == true) && ( bOmni1 == true ) )   {
            CSCErrorDPIN96DCMXferSetup e("DCM transfer uses 2 vmc");
            e.setFormattedMessage(e.getFormat(), "");
	        THROW_FORMAT(e);

        }

        m_pVecBlkTrnsp->des_flush_now_cache(bOmni0, bOmni1);
        m_pVecBlkTrnsp->setDESSeqNum( false, 0x0 );       // ignore seq number 


        UINT32 desNumInUse = 0;
        UINT32 regPage     = 0;
        UINT32 regAddr     = 0;
        UINT32 regData     = 0;
        int ii;

        if( bOmni0 ) {
            regPage = dpin96::Page_MemCtrl_0;            
        } else if (bOmni1 ) {
            regPage = dpin96::Page_MemCtrl_1;            
        }

        regAddr = A_VMC_CGEN_DES0;
        for( ii =0, desNumInUse = 0; ii < 4; ii++ ) {
            regData  = 0;
            readPageDPIN96Reg( regPage, regAddr, regData);
            if( regData & 0x40 ) {
                desNumInUse++;
            }             
            regAddr += 8;      
        }

        
        // transfer mode for deserializer
        UINT32 ic_dcm_xfer_control = 0x10;
        writePageDPIN96Reg( dpin96::Page_IC_0, A_IC_DCM_TRANSFER_CSR0, ic_dcm_xfer_control );

        if ( run_dcm_hw_xfer(   startAddr, 
                                userVecCount, 
                                pData,
                                mc_num,
                                CSC::Services::DCM_SCRAMBL_32BIT, 
                                recSize,
                                desNumInUse,
                                vecDESNum     ) == false ) {
            CSCErrorDCMTransferExecution e("DCM Transfer Execution error");
            e.setFormattedMessage(e.getFormat(), "");
            THROW_FORMAT(e);
        }
        m_pVecBlkTrnsp->set_vmc_vgen_csr( 0x81 );  // re-enable run mode; disabled by des_flush_now_cache() above
    }
    return;
}


///////////////////////////////////////////////////////////////////////////////////
// This method run the DCM transfer. It is similar to "runHWDCMXfer_vmc()" but
// it does not touch the DCM_CSR register. ( must be setup prior to calling this 
// method )
//////////////////////////////////////////////////////////////////////////////////
bool
CSCDPIN96CardImp::run_dcm_hw_xfer(const csc::UINT32 startAddr_in, 
                                  const csc::UINT32 userVecCount_in, 
                                        csc::UINT32 *pData,
                                        csc::UINT32   mc_num,
                                  const CSC::Services::DCMScramblWdth scrmblWdth,
                                  const CSC::Services::DCMRecordSize  recSize,
                                  csc::UINT32 desNumInUse,
                                  std::vector<UINT32> &vecDESNum     )
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(m_dmdBus);
	using namespace DMD_DPIN96::DMD;

    bool fstatus = false;
    
        fstatus = fstatus || (!m_pDCMScramble->writeDCM_Scram_Mode_Width( scrmblWdth ));  
        fstatus = fstatus || (!m_pDCMScramble->writeDCM_Scram_Source( mc_num));

        csc::UINT32 recSizeInWord = 1;
        switch (recSize) {
        case CSC::Services::REC_SIZE_32BIT: recSizeInWord = 1; // Data Scramble Mode (the original mode)
             break;
        case CSC::Services::REC_SIZE_64BIT: recSizeInWord = 2; // BitMap Mode     (64bit/record == 32bit*2)
             break;
        case CSC::Services::REC_SIZE_96BIT: recSizeInWord = 3; // 96-bit raw mode (96bit/record == 32bit*3)
             break;
        default:                                               // Data Scramble Mode (the original mode)
             break;    
        }

	int busyData(m_pVecBlkTrnsp->get_vmc_dcm_csr( mc_num ));
	unsigned int totalBytes(userVecCount_in * sizeof(csc::UINT32) * recSizeInWord);
	unsigned int byteCount(0);
	enum { CONTIG_SIZE = 0x10000,  // assume 64k can be handled in 1 contiguous transfer.
		   MIN_HWTSIZE = 0x00080   // IC can only move in 128 byte chunks.
	};
	//-------------------------------------------------
    // Loop to page load data.
    for(unsigned int curVec(0); curVec < userVecCount_in; ) {

                m_pVecBlkTrnsp->reset_vmc_dcm_csr();
                m_pVecBlkTrnsp->set_vmc_dcm_csr_mode( 1, 0x0 );
                m_pVecBlkTrnsp->setDESOutputFilter( mc_num, vecDESNum );

		unsigned int blockSize(totalBytes - byteCount);
		if (blockSize > CONTIG_SIZE) blockSize = CONTIG_SIZE;
		unsigned int numVec(blockSize);
		if (numVec % MIN_HWTSIZE) 
			numVec = ((numVec + MIN_HWTSIZE) & ~(MIN_HWTSIZE-1));
		numVec /= (sizeof(csc::UINT32) * recSizeInWord);

		m_pVecBlkTrnsp->set_DCM_range_start( startAddr_in + curVec*desNumInUse);
		m_pVecBlkTrnsp->set_DCM_range_stop( startAddr_in + (curVec + numVec) * desNumInUse); 
                m_pVecBlkTrnsp->set_vmc_dcm_csr( 0x200000 );  // begin search dcm

		try {
			Cosmos::ArrayOfInt darr((int*)&pData[byteCount/sizeof(csc::UINT32)], 
									(blockSize/sizeof(csc::UINT32)), false);
			reg.dmaRead(DPIN96_IC::IC_DCM_SCRAM_CSR0, darr);
		}
		catch(Cosmos::BaseException &err) {
			m_pDCMScramble->DCM_Scram_Abort();
			m_pVecBlkTrnsp->setMC_MACRO_Mode(CSCDPIN96VecBlkTrnsp_RevC::KeMC_DPIN96_Macro_Mode_ABC);

			CSCErrorDPIN96DCMXferTimeOut e("DCM Transfer time out error");
			e.setFormattedMessage(e.getFormat(), err.getErrorData().getDetail().c_str());
			THROW_FORMAT(e);

			return false;
		}

		// Determine how much data was read in one DMA burst.
		unsigned int rdSize(reg.read(DPIN96_IC::IC_DCM_SCRAM_CURR_LENGTH)/sizeof(int));
		if (!rdSize) {
			m_pDCMScramble->DCM_Scram_Abort();
			m_pVecBlkTrnsp->setMC_MACRO_Mode(CSCDPIN96VecBlkTrnsp_RevC::KeMC_DPIN96_Macro_Mode_ABC);

			CSCErrorDPIN96DCMXferTimeOut e("DCM Transfer time out error");
			e.setFormattedMessage(e.getFormat(), ": nodata read");
			THROW_FORMAT(e);

			return false;
		}
		curVec    += (rdSize / recSizeInWord); // Move our vec point to next section.
		byteCount += rdSize * sizeof(csc::UINT32);
	}
	//-------------------------------------------------

    // temp solution 
    busyData = (reg.read(DPIN96_IC::IC_SRDS_BSY));
    if( busyData != 0 ) {        
		m_pDCMScramble->DCM_Scram_Abort();
		Cosmos::MicroSecDelay::wait(reg.getTag(1000).get());
    }
	busyData = reg.read(DPIN96_IC::IC_SRDS_BSY);
    //cout << "after Scram_Abort,  busy bit = " << hex << showbase << busyData << endl;
  
    return !fstatus;
}

#if 0
bool CSCDPIN96CardImp::getCompareStateVenus(csc::UINT32 pinNum, CSC::DMD::CSCPinCompareState& state)
{
	cout << "Using PATE methods" << endl;
    bool status = true;
	//getComparatorRtCa(csc::UINT32 pinNum, csc::UINT16& uiValue)
	unsigned short int hiComp;
	unsigned short int loComp;

    status = m_pPate->getComparatorRtCa(pinNum, hiComp);
    if(status != true) {
        return false;
    }

    status = m_pPate->getComparatorRtCb(pinNum, loComp);
    if(status != true) {
        return false;
    }

	cout << "	Pin = " << pinNum << " hi = " << hiComp << " lo = " << loComp << endl;

	if(hiComp == 1 && loComp == 0)	/* hi comparator indicates above high, low comparator indicates above low */
		state = CSC::DMD::COMPARE_STATE_HI;
	if(hiComp == 0 && loComp == 1)	/* hi comparator indicates below high, low comparator indicates under low */
		state = CSC::DMD::COMPARE_STATE_LO;
	if(hiComp == 0 && loComp == 0)	/* hi comparator indicates below high, low comparator indicates above low */
		state = CSC::DMD::COMPARE_STATE_FLOAT;
	if(hiComp == 1 && loComp == 1) 	/* hi comparator indicates above high, but low comparator indicates under low */
		state = CSC::DMD::COMPARE_STATE_REVERSE;


    //state = type;
    return true;
}

bool CSCDPIN96CardImp::getCompareStateDiag(csc::UINT32 pinNum, CSC::DMD::CSCPinCompareState& state)
{
	cout << "Using getCompareStateDiag" << endl;
    bool status = true;
	//getComparatorRtCa(csc::UINT32 pinNum, csc::UINT16& uiValue)
	double hiComp;

	status = getOneChanDiagCmpOut(pinNum, hiComp, pate::Level_VOH );
    if(status != true) {
        return false;
    }

	double loComp;
	status = getOneChanDiagCmpOut(pinNum, loComp, pate::Level_VOL );
    if(status != true) {
        return false;
    }

	cout << "	Pin = " << pinNum << " hi = " << hiComp << " lo = " << loComp << endl;

	if(hiComp == 1 && loComp == 0)	/* hi comparator indicates above high, low comparator indicates above low */
		state = CSC::DMD::COMPARE_STATE_HI;
	if(hiComp == 0 && loComp == 1)	/* hi comparator indicates below high, low comparator indicates under low */
		state = CSC::DMD::COMPARE_STATE_LO;
	if(hiComp == 0 && loComp == 0)	/* hi comparator indicates below high, low comparator indicates above low */
		state = CSC::DMD::COMPARE_STATE_FLOAT;
	if(hiComp == 1 && loComp == 1) 	/* hi comparator indicates above high, but low comparator indicates under low */
		state = CSC::DMD::COMPARE_STATE_REVERSE;


    //state = type;
    return true;
}
#endif

bool CSCDPIN96CardImp::getCompareState(csc::UINT32 chan, CSC::DMD::CSCPinCompareState& state)
{
    int omni = (chan < N_OMNI_CHNL || chan == RT_VP_UTIL_0 || chan == RT_VP_UTIL_1)? OMNI0:OMNI1;
	csc::UINT32 ioDiagMapOffset = 0;
	ioDiagMapOffset = m_pVPM->getIO_DiagMapOffset();
	chan = chan + ioDiagMapOffset; // 0-95 for the 1st board, 96-191 for the 2nd...
	m_pRT->vp_set_vp(chan);
	m_pRT->K2write(omni, R_TG_FMT_EXP_WIND, 0x0);            // close window
	m_pRT->K2write(omni, R_TG_FMT_EXP_WIND, 0x10);           // open window
	int reg_value = m_pRT->K2maskRead(omni, R_TG_FMT_EXP_WIND, 0xF);     // read window mode flipflops

#if 0
	cout << "OMNI " << omni << "; Chan = " << chan << " TG_FMT_EXP_WIND register state = "<< reg_value << endl ;
#endif

	switch (reg_value)
	{
		case 0xA:  // both low and hi comparators indicate high
			state = CSC::DMD::COMPARE_STATE_HI;
			break;
		case 0x5:  // both low and hi comparators indicate low 
			state = CSC::DMD::COMPARE_STATE_LO;
			break;
		case 0x9:  // hi comparator indicates low , low comparator indicates high
			state = CSC::DMD::COMPARE_STATE_FLOAT;
			break;
		case 0x6:  // hi comparator indicates high, but low comparator indicates low
			state = CSC::DMD::COMPARE_STATE_REVERSE;
			break;
		default:  // states with glitches
			state = CSC::DMD::COMPARE_STATE_UNKNOWN;
			break;
	}
/*
    bool status = true;
	double hiComp, lowComp;
	status = getOneChanCmpOut(pinNum, hiComp, pate::Level_VOH );
    if(status != true) {
        return false;
    }

	double loComp;
	status = getOneChanCmpOut(pinNum, loComp, pate::Level_VOL );
    if(status != true) {
        return false;
    }
	cout << "	Pin = " << pinNum << " hi = " << hiComp << " lo = " << loComp << endl;

	if(hiComp == 1 && loComp == 1)	// both low and hi comparators indicate high
		state = CSC::DMD::COMPARE_STATE_HI;
	if(hiComp == 0 && loComp == 0)	// both low and hi comparators indicate low
		state = CSC::DMD::COMPARE_STATE_LO;
	if(hiComp == 0 && loComp == 1)	// hi comparator indicates low , low comparator indicates high
		state = CSC::DMD::COMPARE_STATE_FLOAT;
	if(hiComp == 1 && loComp == 0) 	// hi comparator indicates high, but low comparator indicates low
		state = CSC::DMD::COMPARE_STATE_REVERSE;

*/
    return true;
}

bool CSCDPIN96CardImp::setDriveState(csc::UINT32 chan, CSC::DMD::CSCPinDriveState state)
{
	int omni = (chan < N_OMNI_CHNL || chan == RT_VP_UTIL_0 || chan == RT_VP_UTIL_1)? OMNI0:OMNI1;
	csc::UINT32 ioDiagMapOffset = 0;
	ioDiagMapOffset = m_pVPM->getIO_DiagMapOffset();
	chan = chan + ioDiagMapOffset; // ERT131157
	m_pRT->vp_set_vp(chan);
#if 0
	cout << "	OMNI " << omni << "; Chan = " << chan << endl ;
#endif
	switch (state)
	{
		case DRIVE_STATE_OFF:
			m_pRT->K2write(omni, R_TG_FMT_DRV_HIZ, 0x1);
			//m_pRT->K2write(omni, R_TG_FMT_DRV_DD, 0x0);
			break;
		case DRIVE_STATE_HI:
			m_pRT->K2write(omni, R_TG_FMT_DRV_HIZ, 0x0);
			m_pRT->K2write(omni, R_TG_FMT_DRV_DD, 0x1);
			break;
		case DRIVE_STATE_LO:
			m_pRT->K2write(omni, R_TG_FMT_DRV_HIZ, 0x0);
			m_pRT->K2write(omni, R_TG_FMT_DRV_DD, 0x0);
			break;
		default:
			return false;//ignore states with glitches
	}
	return true;
}


bool CSCDPIN96CardImp::getDriveState(csc::UINT32 chan, CSC::DMD::CSCPinDriveState& state, bool isDrvOnMode)
{
	int omni = (chan < N_OMNI_CHNL || chan == RT_VP_UTIL_0 || chan == RT_VP_UTIL_1)? OMNI0:OMNI1;
	csc::UINT32 ioDiagMapOffset = 0;
	ioDiagMapOffset = m_pVPM->getIO_DiagMapOffset();
	chan = chan + ioDiagMapOffset; // ERT131157
	m_pRT->vp_set_vp(chan);
	int hiz = m_pRT->K2maskRead(omni, R_TG_FMT_DRV_HIZ, 0x1);
	int dd = m_pRT->K2maskRead(omni, R_TG_FMT_DRV_DD, 0x1);

	if(!isDrvOnMode && hiz) 
		state = DRIVE_STATE_OFF;
	else if(dd)
		state = DRIVE_STATE_HI;
	else
		state = DRIVE_STATE_LO;
#if 0
	cout << "	OMNI " << omni << "; Chan = " << chan <<  "; state" << state << "; TG_FMT_DRV_HIZ " << hiz << "; TG_FMT_DRV_DD " << dd << endl ;
#endif

	return true;
}

void CSCDPIN96CardImp::setIgnoreFailCount(csc::UINT32 ignoreCount)
{
    if (!m_is32M) {
        CSCErrorException e("setIgnoreFailCount(): only supported on DPIN96-32/64.");
        e.setFormattedMessage(e.getFormat(), "setIgnoreFailCount(): only supported on DPIN96-32/64.");
        THROW_FORMAT(e); 
    }

    m_pVecBlkTrnsp->set_vmc_ignore_fail_count(ignoreCount);
}

csc::UINT32 CSCDPIN96CardImp::getIgnoreFailCount()
{
    if (!m_is32M) {
        CSCErrorException e("getIgnoreFailCount(): only supported on DPIN96-32/64.");
        e.setFormattedMessage(e.getFormat(), "getIgnoreFailCount(): only supported on DPIN96-32/64.");
        THROW_FORMAT(e); 
    }

    return m_pVecBlkTrnsp->get_vmc_ignore_fail_count();
}

void CSCDPIN96CardImp::setIgnoreFailCountEnable(bool flag)
{
    m_pVecBlkTrnsp->set_vmc_ignore_fail_count_enable(flag);
}

bool CSCDPIN96CardImp::getIgnoreFailCountEnable()
{
    return m_pVecBlkTrnsp->get_vmc_ignore_fail_count_enable();
}

void CSCDPIN96CardImp::setTriggerOnCount(csc::UINT32 trigCount)
{
    if (!m_is32M) {
        CSCErrorException e("setTriggerOnCount(): only supported on DPIN96-32/64.");
        e.setFormattedMessage(e.getFormat(), "setTriggerOnCount(): only supported on DPIN96-32/64.");
        THROW_FORMAT(e); 
    }

    m_pVecBlkTrnsp->set_vmc_trigger_on_count(trigCount);
}

csc::UINT32 CSCDPIN96CardImp::getTriggerOnCount()
{
    if (!m_is32M) {
        CSCErrorException e("getTriggerOnCount(): only supported on DPIN96-32.");
        e.setFormattedMessage(e.getFormat(), "getTriggerOnCount(): only supported on DPIN96-32/64.");
        THROW_FORMAT(e); 
    }

    return m_pVecBlkTrnsp->get_vmc_trigger_on_count();
}

void CSCDPIN96CardImp::setTriggerOnCountEnable(bool flag)
{
    m_pVecBlkTrnsp->set_vmc_trigger_on_count_enable(flag);
}

bool CSCDPIN96CardImp::getTriggerOnCountEnable()
{
    return m_pVecBlkTrnsp->get_vmc_trigger_on_count_enable();
}


void CSCDPIN96CardImp::setMaxFailModeEnable(bool flag)
{
    m_pVecBlkTrnsp->set_vmc_max_fail_mode_enable(flag);
}

bool CSCDPIN96CardImp::getMaxFailModeEnable()
{
    return m_pVecBlkTrnsp->get_vmc_max_fail_mode_enable();
}


// check if the current firmware is valid for MaxFailModeEnable
bool CSCDPIN96CardImp::isFirmwareValidForMaxFailModeEnable()
{
    uint32_t major, minor, build;
    major = minor = build = 0;
    for (int mc_num=0; mc_num < 2; ++mc_num)
    {
        getMCVersion(mc_num, major, minor, build);
        if ((major <= 6 && minor <= 2 && build < 10) || (major <= 5 && minor <= 6 && build < 11))
           return false;
    }
    return true;       
}

void CSCDPIN96CardImp::connectPatternTrigger(UINT32 vmcNum, UINT32 eventLine, bool isPGMaster)
{
    m_pVecBlkTrnsp->connect_pattern_trigger(vmcNum, eventLine, isPGMaster);
}

void CSCDPIN96CardImp::disconnectPatternTrigger(UINT32 vmcNum, UINT32 eventLine)
{
    m_pVecBlkTrnsp->disconnect_pattern_trigger(vmcNum, eventLine);
}

void CSCDPIN96CardImp::setStopOnFailEnable(bool flag)
{
    m_pVecBlkTrnsp->set_vmc_stop_on_fail_enable(flag);
}

bool CSCDPIN96CardImp::getStopOnFailEnable()
{
    return m_pVecBlkTrnsp->get_vmc_stop_on_fail_enable();
}

void CSCDPIN96CardImp::setFccRegisterEnable(bool flag)
{
    m_pVecBlkTrnsp->set_vmc_fcc_register_enable(flag);
}

bool CSCDPIN96CardImp::getFccRegisterEnable()
{
    return m_pVecBlkTrnsp->get_vmc_fcc_register_enable();
}

void CSCDPIN96CardImp::setIgnoreFailToggleEnable(bool flag)
{
    m_pVecBlkTrnsp->set_vmc_ignore_fail_toggle_enable(flag);
}

bool CSCDPIN96CardImp::getIgnoreFailToggleEnable()
{
    return m_pVecBlkTrnsp->get_vmc_ignore_fail_toggle_enable();
}

void CSCDPIN96CardImp::setMatchCycleCountDisable(bool flag)
{
    m_pVecBlkTrnsp->set_vmc_match_cycle_count_disable(flag);
}

bool CSCDPIN96CardImp::getMatchCycleCountDisable()
{
    return m_pVecBlkTrnsp->get_vmc_match_cycle_count_disable();
}

csc::UINT32 CSCDPIN96CardImp::getTestCycleCounter()
{
    if (!m_is32M) {
        CSCErrorException e("getTestCycleCount(): only supported on DPIN96-32/64.");
        e.setFormattedMessage(e.getFormat(), "getTestCycleCount(): only supported on DPIN96-32/64.");
        THROW_FORMAT(e); 
    }

    return m_pVecBlkTrnsp->get_vmc_test_cycle_counter();
}

csc::UINT32 CSCDPIN96CardImp::getSeqCurrIptr()
{
    return m_pVecBlkTrnsp->get_vmc_seq_curr_iptr();
}

csc::UINT32 CSCDPIN96CardImp::getInhibitCycleCounter()
{
	if (!m_is32M) {
		CSCErrorException e("getInhibitCycleCount(): only supported on DPIN96-32/64.");
		e.setFormattedMessage(e.getFormat(), "getInhibitCycleCount(): only supported on DPIN96-32/64.");
		THROW_FORMAT(e);
	}
	return m_pVecBlkTrnsp->get_vmc_inhibit_cycle_counter();
}


csc::UINT32 CSCDPIN96CardImp::getPinFailCounter(csc::UINT32 chanNum)
{
    csc::UINT32 pinFailCnt = 0;

    // if channel is in the ignore pin fail count set, return 0
    if ((chanNum / 8) < sizeof(m_pinFailCountFilterSet)) {
        if (m_pinFailCountFilterSet[chanNum / 32] & (1 << (chanNum % 32))) {
            return 0;
        }
    }

    if (m_is32M) {
        // 32M or 64M board
        csc::UINT32 omniNum = chanNum / (dpin96::IC_VPM_IO_CHAN_NUM / 2);
        csc::UINT32 omniChan = chanNum % (dpin96::IC_VPM_IO_CHAN_NUM / 2);
        pinFailCnt = m_pVecBlkTrnsp->get_vmc_pin_fail_counter(omniNum, omniChan);
    }
    else {
        // 16M board
        csc::UINT32 vplist[2] = { 1, chanNum };    // 1 channel
        getTGFcntA(vplist, &pinFailCnt);
    }
    return pinFailCnt;
}

void CSCDPIN96CardImp::getBurstResult(const csc::SignalID sigID, LTXC::Cosmos::BitMask &failSites)
{  
    if (m_is32M) {
        // 32M or 64M board

        CSCRM_ResMapInterface* pRsMap = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getResMapInterface(); 
        std::vector<csc::Site>*  activeSites = pRsMap->getQualifiedSites();

        // 1. Read Match Timeout status
        csc::UINT08 status;
        getPgStopCond(status);
        bool matchTimeout = status & 0x20;

        // 2. Read Pin Fail Flag
        std::vector<csc::UINT32> failFlag;
        m_pVecBlkTrnsp->get_vmc_pin_fail_flag(failFlag);

        // 3. Determine Site Pass/Fail status
        for (std::vector<csc::Site>::const_iterator sIter(activeSites->begin()), sIterEnd(activeSites->end()); sIter != sIterEnd; ++sIter)
        {
            // get the ordered set of pin channels (resourceId / channelNum pairs) for a given site in a signal group
            std::vector<CSCRM_ResChannelPair*> *resChannels = pRsMap->getResChannel(sigID, *sIter);

            // walk the pin channels and check match status and per-pin fail counts
            std::vector<CSCRM_ResChannelPair*>::iterator pairItr;
            for (pairItr = resChannels->begin(); pairItr != resChannels->end(); ++pairItr) 
            {
                ResID resID = (*pairItr)->getResource();
                CSCRM_ResourceInfo *pResInfo = pRsMap->getResourceInfoByID(resID);

                if (pResInfo->getSlot() == getSlot()) {
                    if (matchTimeout) {
                        failSites += *sIter; 
                        break;
                    }
                    csc::UINT32 chanNum = (*pairItr)->getChannel();
                    // Check if channel is in the ignore pin fail count set
                    if(  ((chanNum / 8) < sizeof(m_pinFailCountFilterSet)) &&  
                         (m_pinFailCountFilterSet[chanNum  / 32] & (1 << (chanNum % 32))) ) {
                            continue;
                    }
                  
                    if ( failFlag[chanNum / 24] & (1 << (chanNum % 24))) {
                        failSites += *sIter; 
                        break;
                    }                   
                }

            } // Res
        } // Site
    }
    else {

        CSCRM_ResMapInterface* pRsMap = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getResMapInterface(); 
        std::vector<csc::Site>*  activeSites = pRsMap->getQualifiedSites();

        // 16M board    KK_FIX_ME
        // 1. Find list of Channels/Sites relavant for this SignalID/Card  
        csc::UINT32 vplist[dpin96::NUM_OF_CHNLS_PER_BRD + 1];
        int dmdSiteId[dpin96::NUM_OF_CHNLS_PER_BRD + 1];
        int numChannels = 0;
        for (std::vector<csc::Site>::const_iterator sIter(activeSites->begin()), sIterEnd(activeSites->end()); sIter != sIterEnd; ++sIter)
        {
            // get the ordered set of pin channels (resourceId / channelNum pairs) for a given site in a signal group
            std::vector<CSCRM_ResChannelPair*> *resChannels = pRsMap->getResChannel(sigID, *sIter);

            // walk the pin channels and check if any pin belongs to this card
            std::vector<CSCRM_ResChannelPair*>::iterator pairItr;
            for (pairItr = resChannels->begin(); pairItr != resChannels->end(); ++pairItr) 
            {
                ResID resID = (*pairItr)->getResource();
                CSCRM_ResourceInfo *pResInfo = pRsMap->getResourceInfoByID(resID);
    
                if (pResInfo->getSlot() == getSlot()) {
                    dmdSiteId[numChannels] = *sIter;
                    vplist[++numChannels] = (*pairItr)->getChannel();
                 }

            } // Res
        } // Site

        // 2. If no channels from this card involved in the burst, quit
        if (numChannels == 0) {
            return;
        }

        // 3. Check Match Timeout status - if true, mark all sites (that fall into this card) as FAIL  
        csc::UINT08 status;
        getPgStopCond(status);
        bool matchTimeout = status & 0x20;

        if (matchTimeout) {
            // The list of channels starts from vplist[1], vplist[0] has numChannels
            for (int i=1; i <= numChannels; ++i) 
            {       
                failSites += dmdSiteId[i-1];
            }
            return;
        }

        // 4. Check Func Fail Status - if false, all sites Pass, nothing to do
        bool func_fail_status = getFuncFailStatus();
        if ( func_fail_status == false) {
            return;
        }    

        // 5. Read Pin Fail Counters
        vplist[0] = numChannels;
        csc::UINT32 failCount[numChannels];        
        getTGFcntA(vplist, &failCount[0]);

        // 6. Determine Site Pass/Fail status
        for (int i=1; i <= numChannels; ++i)
        {
            // Check if channel is in the ignore pin fail count set
            if(  ((vplist[i] / 8) < sizeof(m_pinFailCountFilterSet)) &&  (m_pinFailCountFilterSet[vplist[i]  / 32] & (1 << (vplist[i] % 32))) ) {
                    continue;
            }
            else if (failCount[i-1]>0) {
                failSites += dmdSiteId[i-1];
            }
        }
    } // 16M
} 

void CSCDPIN96CardImp::addToPinFailCountFilter(csc::Channel channel)
{
    if ((channel / 8) < sizeof(m_pinFailCountFilterSet)) {
        m_pinFailCountFilterSet[channel / 32] |= 1 << (channel % 32);
    }
}

void CSCDPIN96CardImp::clearPinFailCountFilter()
{
    memset(m_pinFailCountFilterSet, 0, sizeof(m_pinFailCountFilterSet));
}

void CSCDPIN96CardImp::setTimingStoredStateTsetBitmap(const std::vector<csc::UINT32> & timesets)
{
    m_pVecBlkTrnsp->set_timing_stored_state_tset_bitmap(timesets);
}

void CSCDPIN96CardImp::getTimingStoredStateTsetBitmap(std::vector<csc::UINT32> & timesets)
{
    m_pVecBlkTrnsp->get_timing_stored_state_tset_bitmap(timesets);
}

void CSCDPIN96CardImp::setTimingStoredStateFsetBitmap(const std::vector<csc::UINT32> & formatSets)
{
    m_pVecBlkTrnsp->set_timing_stored_state_fset_bitmap(formatSets);
}

void CSCDPIN96CardImp::getTimingStoredStateFsetBitmap(std::vector<csc::UINT32> & formatSets)
{
    m_pVecBlkTrnsp->get_timing_stored_state_fset_bitmap(formatSets);
}

void CSCDPIN96CardImp::startSaveTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum)
{
    if (CSCTesterMode::getInstance()->getTesterMode() == csc::keOnline)
        m_pVecBlkTrnsp->start_save_timing_stored_state(captStartAddr, vmcNum);
}

void CSCDPIN96CardImp::endSaveTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum)
{
    if (CSCTesterMode::getInstance()->getTesterMode() == csc::keOnline)
        m_pVecBlkTrnsp->end_save_timing_stored_state(captStartAddr, vmcNum);
}

void CSCDPIN96CardImp::startRestoreTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum)
{
    if (CSCTesterMode::getInstance()->getTesterMode() == csc::keOnline)
        m_pVecBlkTrnsp->start_restore_timing_stored_state(captStartAddr, vmcNum);
}

void CSCDPIN96CardImp::endRestoreTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum)
{
    if (CSCTesterMode::getInstance()->getTesterMode() == csc::keOnline)
        m_pVecBlkTrnsp->end_restore_timing_stored_state(captStartAddr, vmcNum);
}

void CSCDPIN96CardImp::getNumTimingStoredStateRecordsTransferred(int & records, int & headers)
{
    records = -1;
    headers = -1;
    if (CSCTesterMode::getInstance()->getTesterMode() == csc::keOnline)
        m_pVecBlkTrnsp->get_num_timing_stored_state_records_transferred(records, headers);
}

bool CSCDPIN96CardImp::getSequencerFlag(unsigned int flagNum)
{
    if (!m_is32M) {
        if (flagNum == 4) {
            UINT32 data = 0;
            readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, data);
            bool status = (data & 0x10000) != 0;       // check for RPT_CPU (PAUSED) flag to be set
            if (status == true) { // Do one more time, to avoid false PAUSE flag detection
                readPageDPIN96Reg(dpin96::Page_MemCtrl_0, A_VMC_VGEN_CSR, data);
                status = (data & 0x10000) != 0;
            }
            return (status);
        }
        else {
            CSCErrorException e("GetFlag() or WaitForFlag(): use of F1, F2, or F3 flag is not supported on a DPIN96-16.");
            e.setFormattedMessage(e.getFormat(), "GetFlag() or WaitForFlag(): use of F1, F2, or F3 flag is not supported on a DPIN96-16.");
            THROW_FORMAT(e); 
        }
    }
    else {
        csc::UINT32 flgWord = m_pVecBlkTrnsp->getVMC_Stat_Flg(0);
        return (flgWord & (1 << flagNum)) != 0;
    }
}

void CSCDPIN96CardImp::setSequencerFlag(unsigned int flagNum, bool value)
{
    if (!m_is32M) {
        if (flagNum == 4)
            return;     // for CPU flag, ok to silently return;
        CSCErrorException e("SetFlag(): only supported on DPIN96-32/64.");
        e.setFormattedMessage(e.getFormat(), "SetFlag(): only supported on DPIN96-32/64.");
        THROW_FORMAT(e);
    }

    if (value == true) {
        m_pVecBlkTrnsp->setVMC_Stat_Flg_Set(1 << flagNum);
    }
    else {
        m_pVecBlkTrnsp->seVMC_Stat_Flg_Clr(1 << flagNum);
    }
}

void CSCDPIN96CardImp::loadUODVectors(csc::UINT32* pvsBuf, csc::UINT32 startAddr, csc::UINT32 pvsSize)
{
    m_pVecBlkTrnsp->loadUODVectors(pvsBuf, startAddr, pvsSize );
}

void CSCDPIN96CardImp::loadUODScanVectors(csc::UINT32* svsBuf, csc::UINT32 startAddr, csc::UINT32 svsSize)
{
    m_pVecBlkTrnsp->loadUODScanVectors(svsBuf, startAddr, svsSize);
}

void CSCDPIN96CardImp::enableIgnoreFailRegion(csc::VecMemAddr startAddr, csc::VecMemAddr stopAddr)
{
    // nothing to do for 32M, which uses the new ignore fail toggle feature
    if (!m_is32M) {
        bool ibit = true;
        for (csc::VecMemAddr addr = startAddr; addr <= stopAddr; addr++) {
            setICSBits(addr, &ibit, 0, 0);
        }
    }
}

void CSCDPIN96CardImp::disableIgnoreFailRegion(csc::VecMemAddr startAddr, csc::VecMemAddr stopAddr)
{
    // nothing to do for 32M, which uses the new ignore fail toggle feature
    if (!m_is32M) {
        bool ibit = false;
        for (csc::VecMemAddr addr = startAddr; addr <= stopAddr; addr++) {
            setICSBits(addr, &ibit, 0, 0);
        }
    }
}

void CSCDPIN96CardImp::connectSyncEvent(Channel channel, CSCEventType eventType, int syncLine)
{
    // only a COMP_HI event is supported on DPIN96
    if (eventType != EVTTYPE_DPIN96_COMP_HI) {
        CSCErrorNotSupportedEventForDPIN96 e;
        THROW_FORMAT(e);
    }

    // Only one channel can be the event source, but it can be routed to multiple event lines.
    // Verify that this request matches any previous channel request for this instrument.
    if (m_eventChannel >= 0) {
        if (m_eventChannel != (int) channel) {
            CSCErrorOnlyOneChannelCanBeRouted e("Digital instrument is already using another pin as a SyncRef source.");
            THROW_FORMAT(e);
        }
    }
    else {
        m_eventChannel = (int) channel;
        tmsSetStartSignal(channel);
    }

    m_trigLines |= 1 << syncLine;
    m_pRT->K2write(BI, R_BI_COMP_TRIG_ENA, m_trigLines);
}

void CSCDPIN96CardImp::disconnectSyncEvent(Channel channel, CSCEventType eventType, int syncLine)
{
    // only a COMP_HI event is supported on DPIN96
    if (eventType != EVTTYPE_DPIN96_COMP_HI) {
        CSCErrorNotSupportedEventForDPIN96 e;
        THROW_FORMAT(e);
    }

    if (m_trigLines & (1 << syncLine)) {
        m_trigLines &= ~ (1 << syncLine);
        m_pRT->K2write(BI, R_BI_COMP_TRIG_ENA, m_trigLines);

        if (m_trigLines == 0)
            tmsSignalClear();
    }
}

void CSCDPIN96CardImp::disconnectAllSyncEvents()
{
    clearRoutes();
}

void CSCDPIN96CardImp::initScanBusID(const csc::VecMemAddr startAddr, csc::UINT32 numAddr, csc::UINT32 scanBusID)
{
    m_pVecBlkTrnsp->initScanBusID(0, startAddr, numAddr, scanBusID);
    m_pVecBlkTrnsp->initScanBusID(1, startAddr, numAddr, scanBusID);
}

void CSCDPIN96CardImp::dumpVMC_CGEN()
{
    m_pVecBlkTrnsp->dumpVMC_CGEN();
}
