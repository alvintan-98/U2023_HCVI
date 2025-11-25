#pragma once
//*******************************************************************
  //
  // Revision Information:
  //
  //*******************************************************************
    //
    //  $Workfile: DPIN96CardImp.h $
    //
    //-------------------------------------------------------------------
    //
    // Copyright (C) 2003 Credence Systems Corporation
    //
    // Version: 1.0
    //
    // Date:
    // Author:
    //
    // Description:
    //
    //
    // 05/08/03 KS: Created.
    // 07/08/03 KS: Fixed build errors. No new code added on.
    // 12/03/03 CK: Remove old the obsolete code
    // 1/18/04 GLS: Added DPIN96 timing and format methods.
    // 2/11/04 GLS: Added setPeriod()
    // 2/25/04 CK : Added Pate Init related functions.
    // 3/4/04  GLS: Added setTriggerCondition()
    // 02/16/04 KS: Added DC/PinPMU/ADC functions.
    // 3/17/04 CK : Added writeVPMChanReg() & readVPMChanReg and dummyRead
    // 03/24/04 RT: Added DPIN96 fail read back fucntions
    // 3/29/04 GLS: Added setCaptureMode()
    // 07/17/08 DK: Added bestFit() to apply offset the Vernier cal values
    //              during job loading time.
    //
    // ==========================================================


#if defined (_MSC_VER) && (_MSC_VER >= 1000)
#pragma once
#endif
#ifndef _DPIN96CARDIMP_H__
#define _DPIN96CARDIMP_H__

#include <vector>
#include <map>

#include "DPIN96PlanetATE.h"
#include "DPIN96VPM.h"
#include "DPIN96VecBlkTrnsp_RevC.h"
#include "DPIN96DCMScramble.h"
#include "CDPIN96EEPROM.h"
#include "CSCRT_DPIN96RT.h"


#include "DPIN96TG.h"
#include "CSCDM_ChanData.h"
#include "CSCSV_DigiCaptureManager.h"
#include <set>
#include "CSCDPIN96Features.h"
#include "CSCKalosRT.h"
#include "CDPIN96Nvm.h"

  class CSCSDPIN96Nvm;
//class CSCDPIN96Features;
//class CSCPinPMUStatus;
//class CSCVForceMode;
//class CSCForceMode;
//class CSCControlFlags;

//since vernier bestfit algorithm is required for initialization of vernier cal ram, it lives here.
//since it does, it needs to share the notion of common base delay of vernier with the cal process.
//the common base delay is the delay indexed to by location 0 of the vernier ram pallete.
//this used to commonly be 0 but to force use of at least one gate (nano) delay, algorithm has
//the base value start with the delay below OC 9/7/08
#define VERNIER_BASE_PS 0.0
#define VER_CAL_BEST_FIT_OUTPUT
#define PICO2FEMTO 1000.0
#define TGS_PER_CHAN 8
#define NANO_TAPS        32
#define PICO_5_BITS        5
#define ALL_PICO_COMB   32
#define TOP_VRN_DELAY   ((2600 + VERNIER_BASE_PS)*PICO2FEMTO)

enum CSCSTILTagSize {
    TagSize_16bits = 0,
    TagSize_15bits = 1
};

// Comparator Calibration Modes

enum CSCDpin96CompCalMode
{
    CSCDpin96CompCalTerm1, // One Active Terminated Comparator, Wide Pulse
    CSCDpin96CompCalHiZ1,  // One Active.Unterminated Comparator, Wide Pulse
    CSCDpin96CompCalTerm2, // Two Active.Terminated Comparators, Wide Pulse
    CSCDpin96CompCalHiZ2,  // Two Active.Unterminated Comparators, Wide Pulse
    CSCDpin96CompCalNarrowTerm1, // Same with narrow pulses..
    CSCDpin96CompCalNarrowHiZ1,
    CSCDpin96CompCalNarrowTerm2,
    CSCDpin96CompCalNarrowHiZ2,
};
typedef std::map<unsigned int, CSCDpin96CompCalMode>
PerInstrumentComparatorCalMap;

class MaskedWordInfo
{
public:
    MaskedWordInfo()
        :m_mask(0),
        m_data(0) 
    {
    }
    
    MaskedWordInfo(csc::UINT32 mask, csc::UINT32 data)
        :m_mask(mask),
        m_data(data) 
    {
    }
    
    MaskedWordInfo(const MaskedWordInfo& maskedWordInfo)
        :m_mask(maskedWordInfo.m_mask),
        m_data(maskedWordInfo.m_data) 
    {
    }
    
    csc::UINT32 m_mask;
    csc::UINT32 m_data;
    
};

// This class is the implementation of DPIN96. Each DPIN96CardImp maps to each real hardware
// This class communicate to DPIN96 hardware through TesterBus layer.
// It also has a member attribute to associate RT libary
class CSCDPIN96CardImp : public CSCCardImpBase
{
public:


    // -------------------------------------------------------------------
    // NAME
    //
    //     CSCDPIN96CardImp
    //
    // SYNOPSIS
    //
    //     CSCDPIN96CardImp ( InstrumentInfo object, UINT32 slot )
    //
    //
    // RETURN VALUE
    //
    //      N/A
    //
    // ARGUMENTS
    //
    //      IN  InstrumentInfo object for specific instrument.
    //      IN  UINT32 slot                : Slot number
    //
    // DESCRIPTIONS:
    //       constructor
    //       This constructor will be called during job loading time.
    //       The board offset number will be pull from hardware register
    CSCDPIN96CardImp (
        LTXC::Core::InstrumentInfo const * instInfo,
        csc::UINT32 slot,
        std::string resName);

    // destructor
    ~CSCDPIN96CardImp();


    // -------------------------------------------------------------------
    // NAME
    //
    //     init
    //
    // SYNOPSIS
    //
    //     bool init(csc::UINT32 brdOffset)
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //     csc::UINT32 brdOffset
    //
    // DESCRIPTIONS:
    //
    //     This api will be called during system init
    // -------------------------------------------------------------------
    bool init(csc::UINT32 brdOffset);

    void initTriggers();

    // -------------------------------------------------------------------
    // NAME
    //
    //     sot
    //
    // SYNOPSIS
    //
    //     bool sot()
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //     N/A
    //
    // DESCRIPTIONS:
    //
    //     DPIN96 Board setup for SOT( start of test )
    // -------------------------------------------------------------------
    bool sot();

    // -------------------------------------------------------------------
    // NAME
    //
    //     eot
    //
    // SYNOPSIS
    //
    //     bool eot()
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //     N/A
    //
    // DESCRIPTIONS:
    //
    //     DPIN96 Board setup for EOT( end of test )
    // -------------------------------------------------------------------
    bool eot();

    // end of site
    void eos();

    /////////////////////////
    // Resource Stuff
    /////////////////////////

    // -------------------------------------------------------------------
    // NAME
    //
    //     loadSignalMap
    //
    // SYNOPSIS
    //
    //     loadSignalMap(char *& arrSigMap, csc::UINT32 width, csc::UINT32 depth);
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //   char *& arrSigMap     array of signal map
    //   UINT32  width         width of signal map in byte
    //   UINT32  depth         depth of signal map
    //
    // DESCRIPTIONS:
    //
    //      This api loads signal map from ResMap into hardware
    //      This api will be called during job load
    // -------------------------------------------------------------------
    bool loadSignalMap(char *& arrSigMap, csc::UINT32 uiWidth, csc::UINT32 uiDepth);

    bool updateHWPinGrp(char *& arrSigMap,  csc::UINT32 uiWidth,
                       csc::UINT32 uiDepth, csc::UINT32 grpID  ); 
    // -------------------------------------------------------------------
    // NAME
    //
    //     loadSiteMap
    //
    // SYNOPSIS
    //
    //     loadSiteMap(char *& arrSigMap, csc::UINT32 width, csc::UINT32 depth);
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //   char *& arrSigMap     array of signal map
    //   UINT32  width         width of signal map in byte
    //   UINT32  depth         depth of signal map
    //
    // DESCRIPTIONS:
    //
    //      This api loads site map from ResMap into hardware
    //      This api will be called during job load
    // -------------------------------------------------------------------
    bool loadSiteMap(char *&arrSiteMap, csc::UINT32 width, csc::UINT32 depth);


    bool loadJobWideSignalMap(char *&arrJobSigMap, csc::UINT32 width, csc::UINT32 depth);

    bool loadChannelMap(char *&arrChanMap, csc::UINT32 width, csc::UINT32 depth);

    bool loadScanMode(csc::UINT32 uiScanMode);

    csc::UINT32 getMaxScanChains();

    csc::UINT32 getMaxScanBusCount();

    bool loadScanChainMap(csc::UINT32* scanBuf, csc::UINT32 scanBufSize, bool unload);

    void loadIdleBuf(csc::UINT32* idleBuf);

    // -------------------------------------------------------------------
    // NAME
    //
    //     unload
    //
    // SYNOPSIS
    //
    //     bool unload()
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //      N/A
    //
    // DESCRIPTIONS:
    //
    //      This api will be called during job unload
    // -------------------------------------------------------------------
    bool unload();

    bool getQualifySite( int &siteCount, csc::UINT32 *qualifiedSiteBits);

    bool setQualifySite(  int siteCount,  csc::UINT32 *qualifiedSiteBits);
    bool updateQualifySite(  int siteCount, int wordOffset, int wordCount,  csc::UINT32 *qualifiedSiteBits);

    void clearQualifySite();

    bool disableAllMasterMaskReg();


    //##Documentation
    //##Convert from DPIN96 BI_PAGE register value to a K2 section number.
    unsigned int convertPageToSection(csc::UINT32 page);


    // -------------------------------------------------------------------
    // NAME
    //
    //     loadInit
    //
    // SYNOPSIS
    //
    //     loadInit();
    //
    // RETURN VALUE
    //
    //      void
    //
    // ARGUMENTS
    //
    //       N/A
    // DESCRIPTIONS:
    //
    //      This api will be called after loading job. The api inits all
    // job related initialization
    // -------------------------------------------------------------------
    void loadInit();

    void loadFixtureCal ( PerInstrumentFixtureCalMap& perInstrumetCal, bool measTDR = false );

    void loadCompFixtureCal ( PerInstrumentFixtureCalMap& perInstrumentFixtureCal,
                              PerInstrumentComparatorCalMap& perInstrumentComparatorCal );

    void loadAcCal ( );
    void loadAcCal (CSCDpin96CompCalMode mode);

  void measurePathLengths(PerInstrumentFixtureCalMap &pathLengths, double vih, double vil);

    // This was added to offset Vernier cal values for temperature changes during Job loading time
    float temperatureFactors[N_BOARD_CHNL] ;
    void bestFit32(int nano_v[], int pico_v[], csc::UINT32 cvrn[], float tempFactor);
    void tempFactorCalculation(unsigned int startChannel, unsigned int endChannel);
    void init_vernier_cal_ram_wBestFit(unsigned int startChannel, unsigned int endChannel);

    // Enable and disable the Tincident delta correction methods.
    static void enableTincidentCorrection(){m_incidentCorrection = true;};
    static void disableTincidentCorrection(){m_incidentCorrection = false;};

    // enable and disable the interslot correction methods
    void enableInterslotCorrection() {m_interslotCorrection = true;};
    void disableInterslotCorrection() {m_interslotCorrection = false;};

    enum utility_channel
        { Util_Ch0, Util_Ch1, Util_Ch2, Util_Ch3 };
    enum test_point
        { TestPt0, TestPt1 };
    unsigned int connectUtilityChnlToTestPoint ( utility_channel utilSignal, test_point tpt );

private:
    bool m_bForceTemperatureFactorOfOne ;
    bool m_bLoadAcCalAtInit ;
    bool m_acTempCompCal;  //Are we running AC temperature compensation?

public:
    //Set or reset the m_AcTempCompCal flag
    void setAcTempCompCal() { m_acTempCompCal = true; }
    void resetAcTempCompCal() { m_acTempCompCal = false; }

    void loadAcCalAtInit() { m_bLoadAcCalAtInit = true ; }
    void noLoadAcCalAtInit() { m_bLoadAcCalAtInit = false ; }
    void suspendVernierTemperatureCompensation()
        {
            m_bForceTemperatureFactorOfOne = true ;
            init_vernier_cal_ram_wBestFit(0, dpin96::IC_VPM_IO_CHAN_NUM );
        }
    void reinstateVernierTemperatureCompensation()
        {
            m_bForceTemperatureFactorOfOne = false ;
            init_vernier_cal_ram_wBestFit(0, dpin96::IC_VPM_IO_CHAN_NUM );
        }

    //   loads sequencer instructions
    //void reloadUram(char* pBuf, csc::UINT32 uiFirstRec, csc::UINT32 uiRecCount);
    void reloadUram(csc::UINT32** pBuf, csc::UINT32 uiFirstRec, csc::UINT32 uiDepth);

    //   loads sequencer instructions to one of the OMNIs
    void reloadUram(csc::UINT32 omni, csc::UINT32** pBuf, csc::UINT32 uiFirstRec, csc::UINT32 uiDepth);

    //  set sequencer start address
    bool prime(csc::VecMemAddr address);

    // set up DCM capture range and mode
    void setupDCMCaptureMode();

    //  set sequencer start address
    bool setSeqStartAddress(std::vector<csc::UINT32>& vecJTCNum,
                            std::vector<csc::VecMemAddr> & vecJTCAddr,
                            csc::VecMemAddr address, csc::UINT32 uiSeqRec,
                            csc::VecMemAddr uiScanPtr, csc::UINT32 uiScanOffs);


    bool setSeqStartAddress_fast(std::vector<csc::UINT32>& vecJTCNum,
                            std::vector<csc::VecMemAddr> & vecJTCAddr,
                            csc::VecMemAddr address, csc::UINT32 uiSeqRec,
                            csc::VecMemAddr uiScanPtr, csc::UINT32 uiScanOffs,
                            csc::VecMemAddr uiCapStrPtr);

    void flush_now_capture_store_cache ();

    void setCaptureStoreAddr( csc::VecMemAddr uiCapStorePtr );

    //   This function will set the stop on fail condition.
    virtual void setStopOnFail(bool bStop) ;

    //   This function returns whether PG stops on fail or not.
    virtual bool isStopOnFail() ;

    //  This function returns VM size
    virtual csc::VecMemAddr getVMemDepth();

    //  arms sequencer
    //void arm();

    //  disarms sequencer
    //void disarm();

/*
//   enables trigIn
void enableTrigIn();


//   disables trigIn
void disableTrigIn();


//   enables trigOut
void enableTrigOut();


//   disables trigOut
void disableTrigOut();


//  start the sequencer
bool startSequencer();

*/

    //  stop the sequencer
    void stopSequencer() ;

    //  connects trigger
    void connectTrigger(csc::UINT32 uiTrigNo);

    //  arms trigger
    void armTrigger(csc::UINT32 uiTrigNo);

    //  fires trigger
    void fireTrigger(csc::UINT32 uiTrigNo);

    //  disconnects trigger
    void disconnectTrigger();

    //  prepares for PG reset trigger
    void preparePGreset();

    //  returns whether Pattern Generator is busy
    bool isPGBusy();

    //  prepares sequencer for running
    void prepareSequencer();

    //   returns "true" if sequencer is currently running
    bool getSeqRunStatus(bool &curr_status);

    //   returns "true" if sequencer is currently running
    bool getPgStopCond(csc::UINT08 &status);

    //  return "true" if sequencer is currently in pause status
    bool getSeqPauseStatus(bool &curr_status);


    //   presets PG trigger
    void presetPGTrigger();


    //   resets Fail Processor
    bool resetFP();

    //   resets Pattern Generator and Fail Processor
    bool resetPG_FP();


    //   setup datalog settings
    //   (Arm cycle=1, Trigger cycle=1, Stop cycle counter=62)
    bool setupDatalog();
    void setupArmTrigControl(CSC::DMD::CSCCaptureMode mode,csc::UINT32 stopCounter,
                             std::vector< CSC::DMD::CSCHistArm>& arm_en,std::vector<unsigned long long>& arm_val,
                             std::vector< CSC::DMD::CSCHistTrig>& trig_en,std::vector<unsigned long long>& trig_val);

    /////////////////////////////
    // Timing, Period and Formats
    /////////////////////////////
    // 32_to_64_porting
    //MULTISITE_IMPL_OCT26_2005
    //The user of this function needs to provide vplist to be
    //length of 2
    void getOmniVPList(csc::UINT32 grpID, csc_rt::UINT* vplist);

    void setTiming(csc::UINT32 grpID, int offset, int edgeNum, const csc::UINT32);

    void setTiming_waveform(csc::UINT32 grpID, int offset, int edgeNum, const csc::UINT32);

    void getTiming(csc::UINT32 grpID, int offset, int edgeNum, csc::UINT32 &edgePlacement);

    void setFormat(csc::UINT32 grpID, int offset, csc::UINT32 format);

    void setFormatLogic(csc::UINT32 grpID, int offset, fmtLgcMem&, fmtLgcMem& fmt1 );

    void getFormat(csc::UINT32 grpID, int offset, csc::UINT32& format);

    void loadEdgePlacement(csc::UINT32 grpID, csc::UINT32 edge, std::vector<csc::UINT32>& EPList);


    void loadFormat(csc::UINT32 grpID, std::vector<csc::UINT32>& FormatList);

    void loadPeriod(std::vector<csc::UINT32>& PeriodList);

    void setPeriod(const int tsetNum, const csc::UINT32 Period);

    void getPeriod(const int tsetNum, csc::UINT32& Period);

    void setPeriodHiRes(const int tsetNum, const csc::PeriodValue Period);

    void getPeriodHiRes(const int tsetNum, csc::PeriodValue& Period);

    void setPinFailMode(csc::UINT32 grpID, csc::UINT32 mode);

    bool hardware_Busy(csc::UINT32 hdBusy);

    void setActivePeriodRatio(const long double ratio);

    void getActivePeriodRatio(long double &ratio) const;

    void getActiveTimingPeriodLSB(double &lsb) const;

    void getActivePeriodExpLSB(double &exp_lsb) const;

    ////////////////////////////////////////////
    //  DC support
    ////////////////////////////////////////////

    // setVIH()
    //
    // Description:
    // To set VIH level on Planet ATEs associated w/ specified group.
    //
    // Functional Prototype
    //
    //  bool setVIH(csc::UINT32 grpID, const double range, const double vih )
    //
    // Argument
    // grpNo:     specifies group ID
    // range:     specifies voltage range
    // vih:       voltage value
    //
    // Return Value
    //      true :  pass
    //      false:  error
    //
    bool setVIH(csc::UINT32 grpNo, const double range, const double vih);


    // getVIH()
    //
    // Description:
    // To retrive VIH level value from Planet ATE
    //
    // Functional Prototype
    // bool getVIH( csc::UINT32 pinNum,  double &vih)
    //
    // Argument
    // pinNum: channel number
    // vih: returned VIH value read from Planet ATE
    //
    // Return Value
    // true:  pass
    // false: error
    //
    bool getVIH (csc::UINT32 pinNum, double &vih);


    // setVIL()
    //
    // Description:
    // To set VIL level on Planet ATEs associated w/ specified group.
    //
    // Functional Prototype
    //  bool setVIL( csc::UINT32 grpNo, const double range, const double vil)
    //
    // Argument
    // grpNo: specifies group ID
    // range: specifies voltage range
    // vil:   voltage value
    //
    // Return Value
    //   true:  pass
    //   false: error
    //
    bool setVIL(csc::UINT32 grpNo, const double range, const double vil);

    // getVIL()
    //
    // Description:
    // To retrive VIL level value from Planet ATE.
    //
    // Functional Prototype
    //  bool getVIL(csc::UINT32 pinNum, double &vil)
    //
    // Argument
    // pinNum: specifies channel number
    // vil:   returned voltage value read from Planet ATE
    //
    // Return Value:
    // true;  pass
    // false: error
    //
    bool getVIL (csc::UINT32 pinNum, double &vil);

    // setVOH()
    //
    // Description:
    // To set VOH level on Planet ATEs associated w/ specified group.
    //
    // Functional Prototype
    //
    //  bool setVOH( csc::UINT32 grpID, const double range, const double voh)
    //
    // Argument
    // grpID:     specifies group ID
    // range:     specifies voltage range
    // vih:       voltage value
    //
    // Return Value:
    // true:  pass
    // false: error
    //
    bool setVOH(csc::UINT32 grpID, const double range, const double voh);

    // getVOH()
    //
    // Description:
    // To retrive VOH level value from Planet ATE associated w/ specified group.
    //
    // Functional Prototype
    //  bool getVOH(csc::UINT32 pinNum, double &voh)
    //
    // Argument
    // pinNum:     specifies channel number
    // voh:       returned voltage value read from Planet ATE
    //
    // Return Value:
    // true:  pass
    // false: error
    //
    bool getVOH (csc::UINT32 pinNum, double &voh);


    // setVOL()
    //
    // Description:
    // To set VOL level on Planet ATEs associated w/ specified group.
    //
    // Functional Prototype
    //  bool setVOL(csc::UINT32 grpID, const double range, const double vol)
    //
    // Argument
    // grpID:     specifies group ID
    // range:     specifies voltage range
    // vol:       voltage value
    //
    // Return Value
    // true: pass
    // false: error
    //
    bool setVOL(csc::UINT32 grpNo, const double range, const double vol);

    // getVOL()
    //
    // Description:
    // To retrive VOL level value from Planet ATE.
    //
    // Functional Prototype
    //  bool getVOL( csc::UINT32 pinNum, double &vol)
    //
    // Argument
    // pinNum:     specifies channel number
    // vih:       returned voltage value read from Planet ATE
    //
    // Return Value
    // true:  pass
    // false: error
    //
    bool getVOL (csc::UINT32 pinNum, double &vol);


    // setVForce()
    //
    // Description:
    // To set force voltage value on Planet ATE s associated w/ specified group..
    //
    // Functional Prototype
    //  bool impSetVForce( csc::UINT32 grpNo, const double range, const double vForce)
    //
    // Argument
    // grpNo:     specifies group ID
    // range:     specifies voltage range
    // vForce:    force voltage value
    //
    // Return Value
    //  true: success
    //  false: error
    //
    bool setVForce(csc::UINT32 grpNo, const double range, const double vForce);

    // getVForce()
    //
    // Description:
    // To retrive force voltage value from Planet ATE.
    //
    // Functional Prototype
    //  bool getVForce( csc::UINT32 pinNum,   double &vForce  )
    //
    // Argument
    // pinNum:  specifies pin number
    // vForce: returned force voltage value read from Planet ATE
    //
    // Return Value
    //  true:  pass
    //  false; error
    //
    bool getVForce (csc::UINT32 pinNum, double &vForce);


    // setIForce()
    //
    // Description:
    // To set force current value on Planet ATE s associated w/ specified group.
    //
    // Functional Prototype
    //
    //  bool setIForce( csc::UINT32 grpNo, const double range, const double iForce)
    //
    // Argument
    // grpNo:     specifies group ID
    // range:     specifies current range
    // iForce:    force current value
    //
    // Return Value
    // true:  pass
    // false: error
    //
    bool setIForce(csc::UINT32 grpNo, const double range, const double iForce);


    // getIForce()
    //
    // Description:
    // To retrive current force value from Planet ATEs associated w/ specified group.
    //
    // Functional Prototype
    //  bool getIForce( csc::UINT32 pinNum,  double &iForce  )
    //
    // Argument
    // pinNum:   pin number
    // iForce:   returned force current value read from Planet ATE
    //
    // Return Value
    // true:  pass
    // false: error
    //
    bool getIForce (csc::UINT32 pinNum, double &iForce);


    // setVClampHi()
    //
    // Description:
    // To set voltage clamp_hi value on Planet ATE s associated w/ specified group.
    //
    // Functional Prototype
    //
    //  bool setVClampHi( csc::UINT32 grpNo, const double range, const double vClampHi  )
    //
    // Argument
    // grpNo:     specifies group ID
    // range:     specifies voltage range
    // vClampHi:  voltage clamp high value
    //
    // Return Value
    // true:  pass
    // false: error
    //
    bool setVClampHi(csc::UINT32 grpNo, const double range, const double vClampHi);

    // getVClampHi()
    //
    // Description:
    // To retrive voltage clamp_hiigh value from Planet ATE.
    //
    // Functional Prototype
    //  bool getVClampHi( csc::UINT32 pinNum, double &vClampHi  )
    //
    // Argument
    // pinNum:     pin number
    // vClampHi:   returned current value read from Planet ATE
    //
    // Return Value
    // true:  success
    // false; error
    //
    bool getVClampHi (csc::UINT32 pinNum, double &vClampHi);


    // setVClampLo()
    //
    // Description:
    // To set voltage clamp_low value on Planet ATEs associated w/ specified group.
    //
    // Functional Prototype
    //  bool setVClampLo( csc::UINT32 grpNo, const double range, const double vClampLo  )
    //
    // Argument
    // grpNo:     specifies group ID
    // range:     specifies voltage range
    // vClampLo:  voltage clamp low value
    //
    // Return Value
    // true:  pass
    // false; error
    //
    bool setVClampLo(csc::UINT32 grpNo, const double range, const double vClampLo);


    // getVClampLo()
    //
    // Description:
    // To retrive voltage clamp_low value from Planet ATEs.
    //
    // Functional Prototype
    //  bool getVClampLo(csc::SUINT32 pinNum, double &vClampLo  )
    //
    // Argument
    // pinNum:     channel number
    // vClampLo:   returned current value read from Planet ATE
    //
    // Return Value
    // true;  success
    // false: error
    //
    bool getVClampLo (csc::UINT32 pinNum, double &vClampLo);

    // driverDisable
    //
    // To disable driver channels associated w/ specified group ID.
    //
    // Functional Prototype
    //  bool driverDisable( csc::UINT32 grpID);
    //
    // Argument
    //  grpID      group ID
    //
    // Return Value
    //   true; success
    //   false: error
    //
    bool driverDisable(csc::UINT32 grpID);


    // driverEnable
    //
    // To enable driver channels associated w/ specified group ID.
    //
    // Functional Prototype
    // bool driverEnable( csc::UINT32 grpID);
    //
    // Argument
    //   grpID:  group ID.
    //
    // Return Value
    //  true:  success
    //  false: error
    //
    bool driverEnable(csc::UINT32 grpID);

    // forceOverrideDriver
    //
    // Description:
    // Force driver enabled on signals associated w/ specified group ID.
    // Set CPU_En to '1' to enable driver (on CPU mode).
    //
    // Functional Prototype
    // bool forceOverrideDriver(csc::UINT32 grpNo);
    //
    // Argument
    //   grpNo: group ID.
    //
    // Return Value
    //  true:  pass
    //  false: error
    //
    bool forceOverrideDriver(csc::UINT32 grpID);

    // getDriverStatus
    //
    // Description:
    //    Get driver status (driver enabled or disabled) on given pin.
    //
    // Functional Prototype
    //    bool getDriverStatus (csc::UINT32 pinNum, CSCDriverStatus &drStatus)
    //
    // Argument
    //   Input:
    //      pinNum:  pin number.
    //   Output:
    //      drStatus: pin driver status: DRIVER_ENABLE, or DRIVER_DISABLE
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    bool getDriverStatus (csc::UINT32 pinNum, CSC::DMD::CSCDriverStatus &drStatus);


    // setForceHi()
    //
    // Description:
    // VIH applied as static drive high during pattern execution,
    // overriding the pattern data.
    //
    //  bool setForceHi(csc::UINT32 grpID )
    //
    // Argument
    // grpID: board group ID.
    //
    // Return Value
    //   true:  pass
    //   false: error
    //
    bool setForceHi (csc::UINT32 grpID);


    // setForceLo()
    //
    // Description:
    // VIL applied as static drive low during pattern execution,
    // overriding the pattern data.
    //
    //  bool setForceLo(csc::SignalID sigID)
    //
    // Argument
    // grpID: board group ID.
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    bool setForceLo (csc::UINT32 grpID);


    // setForceOff()
    //
    // Description:
    // This API to complement setForceLo/Hi/Pattern.  When in drive mode VIHH (VTT),
    // this is the only way to statically force VIHH.
    //
    //  bool setForceOff(csc::SignalID sigID)
    //
    // Argument
    // grpID: board group ID.
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    bool setForceOff (csc::UINT32 grpID);


    // setForcePattern()
    //
    // Description:
    // No static drive voltage is overridden during pattern execution.
    //
    //  bool setForcePattern( csc::SignalID sigID )
    //
    // Argument
    // grpID:   board group ID
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    bool setForcePattern (csc::UINT32 grpID);

    bool setForceHold( csc::UINT32 grpID);


    // getForce()
    //
    // Description:
    // Get force state. One of FORCE_HI, FORCE_Lo, or FORCE_PATTERN
    //
    // Functional Prototype
    //  bool getForce(csc::UINT32 pinNum, CSCVForceMode &state )
    //
    // Argument
    // pinNum: pin number
    // state:   return force state: FORCE_HI, FORCE_LOW, FORCE_PATTERN or UNKNOWN_VFORCEMODE
    //
    // Return Value
    //      true:  pass
    //      false: error
    //
    bool getForce (csc::UINT32 pinNum, CSC::DMD::CSCVForceMode& state);

    // enableVClamp
    //
    // Description:
    //      Enable voltage clamp on Planet ATE.
    //
    // Functional Prototype
    //          bool enableVClamp (csc::UINT32 grpNo)
    //
    // Argument
    //      grpNo: signal group ID
    //
    // Return Value
    //      true:  pass
    //      false: error
    //
    bool enableVClamp (csc::UINT32 grpNo);

    // disableVClamp
    //
    // Description:
    //      Disable voltage clamp on Planet ATE.
    //
    // Functional Prototype
    //          bool disableVClamp (csc::UINT32 grpNo)
    //
    // Argument
    //      grpNo: signal group ID
    //
    // Return Value
    //      true:  pass
    //      false  error
    //
    bool disableVClamp (csc::UINT32 grpID);

    // getVClampStatus
    //
    // Description:
    //     Get voltage clamp status (clamp enabled or disabled) on given pin.
    //
    // Functional Prototype
    //          bool getVClampStatus (csc::UINT32 pinNum, CSCVClampStatus &vcStatus)
    //
    // Argument
    //   Input:
    //      pinNum:  pin number.
    //   Output:
    //      vcStatus: pin voltage clamp setup status: VCLAMP_ENABLE, or VCLAMP_DISABLE
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    bool getVClampStatus (csc::UINT32 pinNum, CSC::DMD::CSCVClampStatus &vcStatus);


    // enableComparator
    //
    // Description:
    //      enable comparator.
    //
    // Functional Prototype
    //          bool enableComparator (std::vector<csc::Channel> *chanList)
    //
    // Argument
    //      csc::signal: list of channel number.
    //
    // Return Value
    //      true:  pass
    //      false: error
    //
    // Need to do: more detail info on HW???????????????????
    void enableComparator (csc::UINT32 grpID);

    // disableComparator
    //
    // Description:
    //      Disable comparator on DPIN128.
    //
    // Functional Prototype
    //          bool impDisableComparator (std::vector<csc::Channel> *chanList)
    //
    // Argument
    //   Input:
    //      chanList: list of channel number
    //
    // Return Value
    //
    //      true or false
    //
    // Need to do:  detail info on HW??????????????????????
    void disableComparator (csc::UINT32 grpID);

    // disableEdges
    //
    // Description:
    //      Disable edges on DPIN96.
    //
    // Functional Prototype
    //          void disableEdges (csc::UINT32 grpID)
    //
    // Argument
    //   Input:
    //      signal group ID
    //
    // Return Value
    //
    //      void
    //
    void disableEdges (csc::UINT32 grpID);

    // enableEdges
    //
    // Description:
    //      Enable edges on DPIN96.
    //
    // Functional Prototype
    //          void enableEdges (csc::UINT32 grpID)
    //
    // Argument
    //   Input:
    //      signal group ID
    //
    // Return Value
    //
    //      void
    //
    void enableEdges (csc::UINT32 grpID);

    // getComparatorStatus
    //
    // Description:
    //      .
    //
    // Functional Prototype
    //          CSCCmpStatus getComparatorStatus (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      grpID: group ID
    //
    // Return Value
    //
    //      CMP_ENABLE if the comparator is enabled
    //          CMP_DISABLE if the comparator is disabled
    //
    CSC::DMD::CSCCmpStatus getComparatorStatus(csc::UINT32 grpID);

    // getDriveVRange
    //
    // Purpose: Get drive voltage range setting from planet ATE HW
    //
    // Prototype:
    // bool getDriveVRange (csc::UINT32 pinNum, double &range);
    //
    // Argument
    //      pinNum: channel number
    //      range: return to caller drive voltage range value.
    //
    // Return Value
    //  true:  pass
    //  false: error
    //
    bool getDriveVRange (csc::UINT32 pinNum, double &range);


    // getCompareVRange
    //
    // Purpose: Get comparator voltage range setting from planet ATE HW
    //
    // Prototype:
    // bool getCompareVRange (csc::UINT32 pinNum, double &range);
    //
    // Argument
    //   Input:
    //      pinNum: channel number
    //   Output:
    //      range: return to caller comparator voltage range value.
    //
    // Return Value
    //  true:  pass
    //  false: error
    //
    bool getCompareVRange (csc::UINT32 pinNum, double &range);

    // getForceClampVRange
    //
    // Purpose: Get force voltage / Voltage clamp range setting from planet ATE HW
    //
    // Prototype:
    // bool getForceClampVRange (csc::UINT32 pinNum, double &range);
    //
    // Argument
    //   Input:
    //      pinNum: channel number
    //   Output:
    //      range: return to caller FV /Vclamp range value.
    //
    // Return Value
    //  true:  pass
    //  false: error
    //
    bool getForceClampVRange (csc::UINT32 pinNum, double &range);

    // setVIHH()
    //
    // Description:
    // Load high vih value to PlanetATEs associated w/ given group ID.
    //
    // Functional Prototype
    //  bool setVIHH( csc::UINT32 grpNo, const double range, const double vihh)
    //
    // Argument
    // grpNo: specifies group ID
    // vihh:  voltage value to load to HW.
    // range: range to set to HW.
    //
    // Return Value
    // true:  pass
    // false: error
    //
    bool setVIHH(csc::UINT32 grpNo, const double range, const double vihh);

    // getVihh()
    //
    // Description:
    // Read high vih value from PlanetATE associated w/ given channel.
    //
    // Functional Prototype
    //  bool getVihh(csc::UINT32 pinNum, double &vihh)
    //
    // Argument
    // pinNum: specifies group ID
    // vihh:   returned high vih value read from HW.
    //
    // Return Value
    // true:  pass
    // false: error
    //
    bool getVIHH(csc::UINT32 pinNum, double &vihh);

    // setDriveModeVIHH
    //
    // Description:
    // Set to "Three Level" (high vih where the driver can be selected to high vih
    // level with the driver enable bit) mode on Planet ATE associated to given group
    // number. To setup, set Drive Control register, bit 6(Dr-Mode) to '1'.
    //
    // Functional Prototype:
    // bool setDriveModeVIHH( csc::UINT32 grpNo);
    //
    // Argument
    // grpNo: group number.
    //
    // Return Value
    //  true:  pass
    //  false: error
    //
    bool setDriveModeVIHH(csc::UINT32 grpNo);

    // getPathResistance
    //
    // Description:
    // Extract path resistance of selected channel from EEPROM.
    //
    // Functional Prototype:
    // void getPathResistance(csc::UINT32 grpNo, double &resistance);
    //
    // Argument
    // grpNo: group number.
    // resistance: return value of resistance
    //
    void getPathResistance(csc::UINT32 pinNum, double &resistance,
                          bool & bPathResistance);

    void setPathResisMask( csc::UINT32 pinNum, bool bApply );


    void getPathResisMask( csc::UINT32 pinNum, bool &bApply );

    // setDriveModeHiZ
    //
    // Description:
    // Set to normal HiZ drive mode where "driver enable" turn on/off driver
    // on Planet ATE associated to given group. To setup, set Drive Control
    // register, bit 6(Dr-Mode) to '0'.
    //
    // Functional Prototype:
    // bool setDriveModeHiZ( csc::UINT32 grpNo);
    //
    // Argument
    // grpNo: group number.
    //
    // Return Value
    //  true:  pass
    //  false: error
    //
    bool setDriveModeHiZ(csc::UINT32 grpNo);

    // getDriveMode
    //
    // Description:
    // Read back Drive Mode setup from Planet ATE associated to specified channel.
    // Get from Drive Control register, bit 6. If bit = '1', then it means it is on
    // "high vihh" mode. Otherwise, it is on normal Hi-Z drive mode.
    //
    // Functional Prototype:
    // bool getDriveMode( csc::UINT32 pinNum, CSCDriveMode &drMode);
    //
    // Argument
    // pinNum: channel number.
    // drMode: return current drive mode setup {VIHH, HIZ}
    //
    // Return Value
    //  true:  pass
    //  false: error
    //
    bool getDriveMode(csc::UINT32 pinNum, CSC::DMD::CSCDriveMode &drMode);


    // convertVoltToHex
    //
    // Description:
    // Converts voltage value to hex code.
    //
    // Functional Prototype
    //  csc::UINT16 convertVoltToHex(VRangeSelect range, double voltage);
    //
    // Argument
    // range:   voltage range for conversion
    // voltage: voltage value to convert
    //
    // Return Value
    // voltage hex code
    //
    csc::UINT16 convertVoltToHex(pate::VRangeSelect range, double voltage);

    // convertVHexToValue
    //
    // Purpose: convert voltage hex code to voltage value
    //
    // Function Prototype:
    // bool convertVHexToValue(pate::VRangeSelect rangeType, csc::UINT16 hexValue, double &value)
    //
    // Argument
    //   Input:
    //      rngType: range type defined in pate namespace.
    //      hexValue: voltage hex code
    //   Output:
    //      value: return to caller the voltage value.
    //
    // Return Value
    //    true:  pass
    //    false:  error
    //
    bool convertVHexToValue(pate::VRangeSelect rngType, csc::UINT16 hexValue, double &value);


    /////////////////////////////////////////////////////////////////
    //Pin PMU
    //
    /////////////////////////////////////////////////////////////////

    void setApplyCalWithPpmuRangeChange( bool state, bool setToMidrange = true );

    // getVRange
    //
    // Purpose: Get voltage range setting from planet ATE HW
    //
    // Argument
    //   Input:
    //      pinNum: channel number
    //   Output:
    //      range: return to caller voltage range value.
    //
    // Return Value
    //  true:  pass
    //  false: error
    //
    bool getVRange (csc::UINT32 pinNum, double &range);

    // getPPmuLimitVRange
    //
    // Purpose: Get ppmu limit voltage range setting from planet ATE HW
    //
    // Prototype:
    // bool getPPmuLimitVRange (csc::UINT32 pinNum, double &range);
    //
    // Argument
    //   Input:
    //      pinNum: channel number
    //   Output:
    //      range: return to caller drive voltage range value.
    //
    // Return Value
    //  true:  pass
    //  false: error
    //
    bool getPPmuLimitVRange (csc::UINT32 pinNum, double &range);


    // getIRange
    //
    // Purpose: Get current range setting from planet ATE HW
    //
    // Argument
    //   Input:
    //      pinNum: channel number
    //   Output:
    //      range: return to caller current range value.
    //
    // Return Value
    //  true:  pass
    //  false: error
    //
    bool getIRange (csc::UINT32 pinNum, double &range);


    // setPPmuForceMode()
    //
    // Sets "Force Voltage, Measure Current" or "Force Current, Measure Voltage" mode
    //
    // Functional Prototype
    //  bool setPPmuForceMode( csc::UINT32 grpNo, const CSCForceMode fMode);
    //
    // Argument
    //      grpNo:  signal group ID
    //      fMode:  pin pmu force mode type: IFVM or VFIM
    //
    // Return Value
    //      true:  Ok
    //      false: error
    //
    bool setPPmuForceMode (csc::UINT32 grpNo, const CSC::DMD::CSCForceMode fMode);

    // setPPmuForceMode()
    //
    // Sets "Force Voltage, Measure Current" or "Force Current, Measure Voltage" mode
    //
    // Functional Prototype
    //  bool setPPmuForceMode( csc::UINT32 grpNo, const CSCForceMode fMode);
    //
    // Argument	
	//      brdIndex:   the board we are writing to.  we can more quickly go by board.
    //      VPMaddress:  address in VPM memory to find the pin group to be written
    //      fMode:  pin pmu force mode type: IFVM or VFIM
    //
    // Return Value
    //      true:  Ok
    //      false: error
    //
    bool setPPmuForceModeMultiChannel (int VPMaddress, const CSC::DMD::CSCForceMode fMode);

    // getPPmuForceMode()
    //
    // Returns current Force mode setting. It would be one of
    // "Force Voltage, Measure Current", or "Force Current, Measure Voltage".
    //
    // Functional Prototype
    // getPPmuForceMode( csc::UINT32 pinNum, CSCForceMode &fMode);
    //
    // Argument
    //      pinNum: channel number.
    //      fMode:  returned pin pmu force mode setup: IFVM, or VFIM
    //
    // Return Value
    //      true:  Ok
    //      false: error
    //
    bool getPPmuForceMode (csc::UINT32 pinNum, CSC::DMD::CSCForceMode& fMode);

    // setPPmuVHighLimit()
    //
    // This function sets voltage high limit
    //
    // Functional Prototype
    //  setPPmuVHighLimit( csc::UINT32 grpNo,double range, double level)
    //
    // Argument
    //      grpNo: siganl group ID
    //      range: voltage range.
    //      level: high limit value
    //
    // Return Value
    //      true:  pass
    //      false: error
    //
    bool setPPmuVHighLimit(csc::UINT32 grpNo, const double range, const double level);

    // getPPmuVHighLimit()
    //
    // This function reads voltage high limit from HW.
    //
    // Functional Prototype
    //
    //  getPPmuVHighLimit( csc::UINT32 pinNum, double &limit)
    //
    // Argument
    //      pinNum: channel number
    //      limit: returned voltage high limit value read from HW. The range to be used is read
    //             from HW.
    //
    // Return Value
    //      true or false
    //
    bool getPPmuVHighLimit (csc::UINT32 pinNum, double &limit);

    // setPPmuVLowLimit()
    //
    // This function sets voltage low limit
    //
    // Functional Prototype
    //
    //  setPPmuVLowLimit(csc::UINT32 grpNo, const double range, const double level)
    //
    // Argument
    //      grpNo: siganl group ID
    //      range: voltage range.
    //      level: low limit value
    //
    // Return Value
    //      true:  pass
    //      false: error
    //
    bool setPPmuVLowLimit (csc::UINT32 grpID, const double range, const double level);

    // getPPmuVLowLimit()
    //
    // This function reads voltage low limit from HW.
    //
    // Functional Prototype
    //
    //  getPPmuVLowLimit( csc::UINT32 pinNum,  double &limit)
    //
    // Argument
    //      chanNum: channel number
    //      limit: returned voltage low limit value read from HW. The range to be used is read
    //             from HW.
    //
    // Return Value
    //      true:  pass
    //      false: error
    //
    bool getPPmuVLowLimit (csc::UINT32 pinNum, double &limit);

    // setPPmuIHighLimit()
    //
    // This function sets current high limit
    //
    // Functional Prototype
    //
    //  setPPmuIHighLimit( csc::UINT32 grpNo, const double range, const double limit)
    //
    // Argument
    //      grpNo: group number
    //      range: current range.
    //      limit: current high limit value
    //
    // Return Value
    //      true: pass
    //      false: error
    //
    bool setPPmuIHighLimit (csc::UINT32 grpNo, const double range, const double limit);

    // getPPmuIHighLimit()
    //
    // This function reads current high limit from HW.
    //
    // Functional Prototype
    //
    //  getPPmuIHighLimit(csc::UINT32 pinNum, double &limit)
    //
    // Argument
    //      pinNum: channel number
    //      limit: returned current high limit value read from HW. The range to be used is read
    //             from HW.
    //
    // Return Value
    //      true or false
    //
    bool getPPmuIHighLimit (csc::UINT32 pinNum, double &limit);

    // setPPmuILowLimit()
    //
    // This function sets current low limit
    //
    // Functional Prototype
    //
    //  setPPmuILowLimit( csc::UINT32 grpID, const double range, const double limit)
    //
    // Argument
    //      grpNo: group number
    //      range: current range.
    //      limit: current low limit value
    //
    // Return Value
    //      true or false
    //
    bool setPPmuILowLimit (csc::UINT32 grpID, const double range, const double limit);

    // getPPmuILowLimit()
    //
    // This function reads current low limit from HW.
    //
    // Functional Prototype
    //
    //  getPPmuILowLimit(csc::UINT32 pinNum, double &limit)
    //
    // Argument
    //      pinNum: pin number
    //      limit: returned current low limit value read from HW. The range to be used is read
    //             from HW.
    //
    // Return Value
    //      true: pass
    //      false: error
    //
    bool getPPmuILowLimit (csc::UINT32 pinNum, double &limit);


    // connectPPmu
    //
    // Description:
    //      Do all necessary setup for a Pin PMU test.
    //
    // Functional Prototype
    //          bool connectPPmu (csc::UINT32 grpNo)
    //
    // Argument
    //   Input:
    //      grpNo: group Number
    //
    // Return Value
    //      true: pass
    //      false: error
    //
    bool connectPPmu (csc::UINT32 grpNo);

    // disconnectPPmu
    //
    // Description:
    //      disconnect Pin PMU after the test
    //
    // Functional Prototype
    //          bool disconnectPPmu (csc::UINT32 grpNo)
    //
    // Argument
    //   Input:
    //      grpNo: signal group ID
    //
    // Return Value
    //      true:  pass
    //      false: error
    //
    bool disconnectPPmu (csc::UINT32 grpNo);

    // connectPPmuByPattern
    //
    // Description:
    //      Establishes necessary  vector controlled connection to Pin PMU circuitry and DUT.
    //      Coverage of the connect do all the forcing path. Measurment path will be functional path.
    //
    // Functional Prototype
    //          bool connectPPmuByPattern (csc::UINT32 grpNo)
    //
    // Argument
    //   Input:
    //      grpNo: group Number
    //
    // Return Value
    //      true: pass
    //      false: error
    //
    bool connectPPmuByPattern (csc::UINT32 grpNo);

    // getPPmuConnectStatus
    //
    // Description:
    //   Get ppmu connect status on given pin.
    //
    // Functional Prototype
    //   bool getPPmuConnectStatus (csc::UINT32 pinNum, CSCConnectStatus &conStatus)
    //
    // Argument
    //   Input:
    //      pinNum:  pin number.
    //   Output:
    //      conStatus: pin connect status: CONNECT, or DISCONNECT
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    bool getPPmuConnectStatus (csc::UINT32 pinNum, CSC::DMD::CSCConnectStatus &conStatus);


    // turnOnPPmu
    //
    // Description:
    //      enable Pin PMU for the test
    //
    // Functional Prototype
    //          bool turnOnPPmu (csc::UINT32 grpNo, bool clearTightLoop)
    //
    // Argument
    //   Input:
    //      grpNo: group ID
    //
    //      clearTightLoop: Determines whether the PPMU is being turned ON with TightLoop OFF (true) or unchanged (false).
    //                      The PPMU should be turned on with tight Loop OFF (true) for for ForceV and ForceI modes and
    //                      tightLoop unchanged (false) for ForceR modes. Defaulted to false for legacy mode.
    //
    // Return Value
    //      true:  pass
    //      false: error
    //
    bool turnOnPPmu (csc::UINT32 grpNo, bool clearTightLoop = false);

    // turnOffPPmu
    //
    // Description:
    //      disable Pin PMU
    //
    // Functional Prototype
    //          bool turnOffPPmu (csc::UINT32 grpNo, bool setTightLoop)
    //
    // Argument
    //   Input:
    //      grpNo: signal group ID
    //
    //      setTightLoop: Determines whether the PPMU is being turned off with TightLoop On (true) or unmodified (false).
    //                    Defaulted to false for legacy mode.
    //
    // Return Value
    //      true:  pass
    //      false: error
    //
    bool turnOffPPmu (csc::UINT32 grpID, bool setTightLoop = false);

    // getPPmuStatus
    //
    // Description:
    //     Get PPmu on/off status (PPmu is turned to "on" or "off" ) on given pin.
    //
    // Functional Prototype
    //          bool getPPmuStatus (csc::UINT32 pinNum, CSCPinPMUStatus &ppmuStatus)
    //
    // Argument
    //   Input:
    //      pinNum:  pin number.
    //   Output:
    //      ppmuStatus: pin PPmu on/off status: PINPMU_ON, or PINPMU_OFF
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    bool getPPmuStatus (csc::UINT32 pinNum, CSC::DMD::CSCPinPMUStatus& ppmuStatus);


    // getPPmuFailChanList
    //
    // Description:
    // Get list of fail channels associated to given pin list.
    // Checks status of each channel on the channel list after Pin PMU test.
    // Read back status of high/low comparator of each channel. This function checks
    // all the channels on the list.
    //
    // Functional Prototype
    // bool getPPmuFailChanList ( std::vector<csc::UINT32>& chanList,
    //                            std::vector<csc::UINT32>& failChanList)
    //
    // Argument
    //      chanList: given channel list
    //      failChanList: returned list of fail channels.
    //
    // Return Value
    //      true:  pass
    //      false: error
    //
    // Note: 6/7/04 KS
    // Now, it has to read back from Omni to read back comparator status.
    bool getPPmuFailChanList(std::vector<csc::UINT32>* pChanList, std::vector<csc::UINT32>& failchanList);

    // getPPmuChanListFailStatus
    //
    // Description:
    // Returns "PASS" or "FAIL" status of given channel list.
    // Read back status of high/low comparator of each channel. If any channel fails,
    // stop search and returns "FAIL".
    //
    // Functional Prototype
    //   bool getPPmuChanListFailStatus(std::vector<csc::UINT32>& chanList, CSCControlFlags& failChanList)
    //
    // Argument
    // chanList:  list of channels to check
    // failStatus: returned PASS or FAIL status.
    //
    // Return Value
    //   true:  pass
    //   false: error
    //
    // Note: 6/7/04 KS
    // Now, it has to read back from Omni to read back comparator status.
    bool getPPmuChanListFailStatus(std::vector<csc::UINT32>* pChanList, CSC::DMD::CSCControlFlags& failStatus);


    // setPPmuIForce()
    //
    // Description:
    // Load force current value, gain, and offset to given channel level, gain and offset DAC.
    //
    // Functional Prototype
    //  bool setPPmuIForce(csc::UINT32 pinNum, double range, double iForce)
    //
    // Argument
    // pinNum:         specifies pin number
    // iForce:  current value to load to HW.
    // range:  current range to set to HW.
    //
    // Return Value
    // true:  pass
    // false: error
    //
    bool setPPmuIForce(csc::UINT32 pinNum, const double range, const double iForce);
    bool setPPmuIForceAllChnls( const double range, const double iForce);
    bool setPPmuIForce(csc::SignalID sigID,
                       csc::ResID    resID,
                       const double  range,
                       const double  iForce);

    bool setPpmuIrangeCal ( csc::UINT32  pinNum,
                            double       range);


    // setIRangeByPin
    //
    // Purpose: Set current range bits to specified pin number.
    //
    // Function Prototype:
    // bool setIRangeByPin(csc::UINT32 pinNum, pate::IRangeSelect range)
    //
    // Argument
    // pinNum: "pinNum" includes pin from 0 to 95, and dpin96::VPM_BrdAllEvens, dpin96::VPM_BrdAllOdds, and dpin96::VPM_BrdAllPins
    // range: current range bits refer to PlanetATE document.
    //
    // Return Value
    //     true:  pass
    //     false: error
    //
    bool setIRangeByPin(csc::UINT32 pinNum, pate::IRangeSelect rngSelect);

    // restorePPmuFICalData
    //
    // Purpose:
    // Reload Pin PMU Force current gain and offset values from Cal.
    //
    // Function Prototype:
    // void restorePPmuFICalData()
    //
    // Argument
    // None
    //
    // Return Value
    // void
    //
    void restorePPmuFICalData();

    // restorePPmuMICalData
    //
    // Purpose:
    // Reload Pin PMU current measurement gain and offset values from Cal.
    //
    // Function Prototype:
    // void restorePPmuMICalData()
    //
    // Argument
    // None
    //
    // Return Value
    // void
    //
    void restorePPmuMICalData();

    /////////////////////////////////////////////////////////////////
    //   ADC Measuremnt APIs
    //
    /////////////////////////////////////////////////////////////////

    // setupADC
    //
    // Description:
    //    Setup ADC behavior parameters
    //
    // Functional Prototype
    //    bool setupADC (csc::UINT32 nSamples, csc::UINT32 nDelay, bool bAverage, csc::UINT32 nConversionTime = 0x7f);
    //
    // Argument
    //    Input:
    //      nSamples:	measurement samples count ( min val - 1, max val - 1024 for average measurements
    //							and 256 for samples measurements )
    //      nDelay:		time delay between samples ( 1 unit 10 ns )
    //      bAverage:	true if average measurement will be performed
    //      nConversionTime:	conversion wait time ( min val - 0x7f, max val - 0xffff )
    //
    // Return Type
    //    true if setup performed successfuly
    //
    bool setupADC (csc::UINT32 nSamples, csc::UINT32 nDelay, bool bAverage, csc::UINT32 nConversionTime = 0x7f);
	
    // setupADC
    //
    // Description:
    //    Setup ADC behavior parameters
    //
    // Functional Prototype
    //    bool setupADC (csc::UINT32 nSamples, csc::UINT32 nDelay, bool bAverage, csc::UINT32 nConversionTime = 0x7f);
    //
    // Argument
    //    Input:
    //      nSamples:	measurement samples count ( min val - 1, max val - 1024 for average measurements
    //							and 256 for samples measurements )
    //      nDelay:		time delay between samples ( 1 unit 10 ns )
    //      bAverage:	true if average measurement will be performed
    //      nConversionTime:	conversion wait time ( min val - 0x7f, max val - 0xffff )
    //
    // Return Type
    //    true if setup performed successfuly
    //
    bool setupADCMultiChannel (csc::UINT32 nSamples, csc::UINT32 nDelay, bool bAverage, csc::UINT32 nConversionTime = 0x7f);
	
    // getFIFOCount
    //
    // Description:
    //    Get count of samples stored in the FIFO. 
    //
    // Functional Prototype
    //    bool getFIFOCount ( csc::UINT32 &nSamples );
    //
    // Argument
    //    Output:
    //      nSamples	Stored samples count.
    //
    // Return Type
    //    true if read operation performed successfuly
    //
    bool getFIFOCount ( csc::UINT32 &nSamples );
   
    // clearMeasurements
    //
    // Description:
    //    Reset ADC and clear FIFO 
    //
    // Functional Prototype
    //    bool clearMeasurements ();
    //
    // Argument
    //    Input:
    //      none
    //
    // Return Type
    //    true if clear operation performed successfuly
    //
    bool clearMeasurements ();
   
    // connectADCQuick
    //
    // Description:
    //    Performs the same as connectADC, but without delay. Be sure to set the delay in other place
    //    where it more appropriate
    //
    // Functional Prototype
    //    bool connectADCQuick (/*csc::UINT32 grpNo,*/ csc::UINT32 pinNum);
    //
    // Argument
    //    Input:
    //      pinNum:  channel number
    //
    // Return Type
    //    true or false
    //
    // Note:
    //    This method realized for parallel measurements on two and more DPIN96 boards
    //
    bool connectADCQuick (csc::UINT32 pinNum);

	bool connectADCMultiChannel (int VPMaddress);

	
    // connectADC
    //
    // Description:
    //    Close corresponding relays / switches for ADC measurement.
    //    It will add necessary delay (software delay) after closing the relays. This API is to support user API connect().
    //
    // Functional Prototype
    //    bool connectADC (/*csc::UINT32 grpNo,*/ csc::UINT32 pinNum);
    //
    // Argument
    //    Input:
    //      pinNum:  channel number
    //
    // Return Type
    //    true or false
    //
    // Note:
    // 1) Information from Ted, after connecting to ADC, must wait 10 us before starting
    //    do ADC conversion.
    //
    // 2) Sequence to close relays:
    //    a) DPIN128 board, Close ADC_RELAY, bit 4, Monitor_to_ADCin
    //    b) DPIN128 board, Close PMU_RELAY, corresponding bits upon channel numbers associated
    //       with given signal ID. Here, set one bit is to close all 16 channels.
    //    c) On Planet ATE, Central Registers -- Moniter(Addr 0x70), set bit 2(Sel_Mon) upon the channel number.
    //                                           (chan0 or chan1);
    //    d) On Planet ATE, Central Registers -- Monitor (addr 0x70), bit 0(Mon_OE) = 1
    //
    //    e) wait 10 uS
    //
    // 3) Before do connection, open previous connect first??????????????
    //
    bool connectADC (csc::UINT32 pinNum);

    // disconnectADC
    //
    // Description:
    //    Open corresponding relays after an ADC measurement is complete.
    //
    //
    // Functional Prototype
    //    bool disconnectADC (csc::UINT32 pinNum);
    //
    // Argument
    //    Input:
    //      pinNum: pin number number
    //
    // Return Type
    //    true or false
    //
    // Note:
    // Sequence to open relays:
    // 1) On Planet ATE, Central Registers -- Monitor (addr 0x70), bit 0(Mon_OE) = 0
    // 2) DPIN128 board, set ADC_RELAY, bit 4, Monitor_to_ADCin, to zero
    // 3) DPIN128 board, set PMU_RELAY, corresponding bits to zero upon channel numbers associated
    //       with given signal ID. Here, set one bit to zero is to open all 16 channels.
    //
    bool disconnectADC (csc::UINT32 pinNum);


    // startADCConversion
    //
    // Description:
    //    Start the ADC conversion.
    //
    //    Sequence to trigger ADC conversion:
    //    1) Write '1' to ADC register, bit 0
    //    2) wait until PE_CTRL, bit 0 (Busy) clear.
    //
    // Functional Prototype
    //    bool startADCConversion();
    //
    // Argument
    //        None
    //
    // Return Type
    //    true: pass
    //    false: error
    //
    bool startADCConversion();
	bool startADCMultiChannel(int method);
	bool getADCMeasMultiChannel( std::map<int, double*> &instanceValue );
    // getADCMeasResult
    //
    // Description:
    //   Read back ADC measurement calibrated result. It will return error status if channels mapped to given signal
    //   ID are crossed boards. i.e. all the channels associated with given signal ID must be on one board. Returned
    //  value is the data read from ADC data register applied calibration factor.
    //     result = (Vadc_readback  - Vmid)* adcGain + Vmid + adcOffset
    // (# Vcal = (Vreadback -Vmid)* gain_cor + Vmid + offset_cor )
    //  where adcGain and adcOffset are stored on Instrument layer software.
    //  It is caller's responsibility to convert this data to corresponding measured voltage or current value upon the
    //  range setup.
    //
    // Functional Prototype
    //    bool getADCMeasResult(double &result);
    //
    // Argument
    //    Output:
    //        result: return calibrated ADC data.
    //
    // Return Type
    //    true: pass
    //    false: error
    //
    bool getADCMeasResult(double &result);
    bool getADCMeasResult(std::vector< double > &result);


    // getADCConnectStatus
    //
    // Description:
    // Read back connect status of given pin to ADC.
    //
    // Functional Prototype
    // bool getADCConnectStatus(csc::UINT32 pinNum, CSCConnectStatus &connStatus)
    //
    // Argument
    // pinNum:     channel number
    // connStatus: return either DISCONNECT or CONNECT
    //
    // Return Type
    //    true or false
    //
    bool getADCConnectStatus(csc::UINT32 pinNum, CSC::DMD::CSCConnectStatus &connStatus);

    // convertRawVMeasToPPmuVMeas
    //
    // Description:
    // Converts voltage value read from ADC to Pin PMU voltage measurement calibrated result. Returned
    //  value is the data applied Pin PMU voltage measurement calibration factor.
    //     result = (rawData - Vmid) * ppmuGain + Vmid + ppmuOffset
    // (# Vcal = (Vreadback -Vmid)* gain_cor + Vmid + offset_cor )
    //  where ppmuGain and ppmuOffset are per pin cal factor and stored on Instrument layer software.
    //
    // Functional Prototype
    // bool convertRawVMeasToPPmuVMeas(csc::UINT32 pinNum, double rawValue, double range, double &result);
    //
    // Argument
    // pinNum:   pin number
    // rawValue: result from ADC measurement.
    // range:    voltage range
    // result: return calibrated pin pmu voltage measured result.
    //
    // Return Type
    //    true: pass
    //    false: error
    //
    bool convertRawVMeasToPPmuVMeas(csc::UINT32 pinNum, const double rawValue, const double range, double &result);

    // convertRawIMeasToPPmuIMeas
    //
    // Description:
    // Converts voltage value read from ADC to Pin PMU current measurement result.
    //
    // Functional Prototype
    // bool convertRawIMeasToPPmuIMeas(csc::UINT32 pinNum, double rawValue, double range, double &result);
    //
    // Argument
    // pinNum:   pin number
    // rawValue: result from ADC measurement.
    // range:    current range
    // result: return calibrated pin pmu current measured result.
    //
    // Return Type
    //    true: pass
    //    false: error
    //
    // Note: for now, no cal factor applied on returned result.
    //
    bool convertRawIMeasToPPmuIMeas(csc::UINT32 pinNum, const double rawValue, const double range, const double forceVoltage, double &result);


    // writeToBrdInstrCtrl
    //
    // Description:
    // Writes data into board instrument controller. This function uses
    // device driver API to access the instrument.
    //
    // Functional Prototype
    // bool writeToBrdInstrCtrl(csc::UINT32 pciAddr, csc::UINT32 data );
    //
    // Argument
    //   pciAddr: board address
    //   data:    data to load to chip
    //
    // Return Value
    //   true:  pass
    //   false: error
    //
    // bool writeToBrdInstrCtrl(csc::UINT32 pciAddr, csc::UINT32 data);

    // readFromBrdInstrCtrl
    //
    // Description:
    // Reads the data from hardware instrument controller. This function uses
    // device driver API to access the instrument.
    //
    // Functional Prototype
    // bool readFromBrdInstrCtrl( csc::UINT32 pciAddr, csc::UINT32 &data);
    //
    // Argument
    //  pciAddr: board address
    //  data:    data read back from HW
    //
    // Return Value
    //    true: pass
    //    false: error
    //
    // bool readFromBrdInstrCtrl(csc::UINT32 pciAddr, csc::UINT32 &data);


    CSCKalosRT* getKalosRT();

    // -------------------------------------------------------------------
    // NAME
    //
    //      setCaptureMode
    //
    // SYNOPSIS
    //
    //      bool setCaptureMode(const CSCCaptureMode)
    //
    // RETURN VALUE
    //
    //    bool
    //
    // ARGUMENTS
    //
    //    an enumerated capture mode condition
    //
    // DESCRIPTIONS:
    //
    //    This loads capture storage mode
    //
    // -------------------------------------------------------------------
    bool setCaptureMode(const CSC::DMD::CSCCaptureMode mode) ;

    // -------------------------------------------------------------------
    // NAME
    //
    //    getCaptureMode
    //
    // SYNOPSIS
    //
    //    bool getCaptureMode(CSCCaptureMode &mode)
    //
    // RETURN VALUE
    //
    //    bool
    //
    // ARGUMENTS
    //
    //    an capture mode condition
    //
    // DESCRIPTIONS:
    //
    //    This loads capture storage mode
    //
    // -------------------------------------------------------------------
    bool getCaptureMode(CSC::DMD::CSCCaptureMode &mode) ;

    // -------------------------------------------------------------------
    // NAME
    //
    //    setHistCapFailMode
    //
    // SYNOPSIS
    //
    //    bool setHistCapFailMode
    //
    // RETURN VALUE
    //
    //    bool
    //
    // ARGUMENTS
    //
    //    N/A
    //
    // DESCRIPTIONS:
    //
    //    This api set Omni History RAM to capture fail mode
    //
    // -------------------------------------------------------------------
    //bool setHistCapFailMode();

    // -------------------------------------------------------------------
    // NAME
    //
    //    getFuncFailStatus
    //
    // SYNOPSIS
    //
    //    bool getFuncFailStatus()
    //
    // RETURN VALUE
    //
    //    bool - true if fail
    //
    // ARGUMENTS
    //
    //    N/A
    //
    // DESCRIPTIONS:
    //
    //    This api reads TG_FP_ACCU_FAIL to see if there is any fail on
    //    the JobALL channels. If yes return true.
    //
    // -------------------------------------------------------------------
    bool getFuncFailStatus();



    // -------------------------------------------------------------------
    // NAME
    //
    //      getCumPinFail
    //
    // SYNOPSIS
    //
    //      void getCumPinFail( csc::UINT32 &numByte, csc::UINT08 *& pData  );
    //
    // RETURN VALUE
    //
    //    void
    //
    // ARGUMENTS
    //
    //   OUT csc::UINT32 numByte -  number of bytes for the data
    //   OUT csc::UINT08 *&pData -  pointer to an array of data
    //
    // DESCRIPTIONS:
    //
    //       This method returns the accumulative fail status for each pin
    //       In DPIN96, the number of bytes returned should be 12.
    //       Each bit in the data represents 1 for PASS and 0 for FAIL.
    //       The function will allocate the memory for the retuned pData,
    //       the caller needs to delete it afterwards.
    // -------------------------------------------------------------------
    void getCumPinFail( csc::UINT32 &widthInByte, csc::UINT08 *& pData  );

    void getPinFailBits( csc::UINT32 &widthInByte, csc::UINT08 *& pData  );

    // -------------------------------------------------------------------
    // NAME
    //
    //    getFailCycleCount
    //
    // SYNOPSIS
    //
    //    void getFailCycleCount(  std::vector<csc::CycleCount>& cycleList, csc::UINT32 depth );
    //
    // RETURN VALUE
    //
    //    void
    //
    // ARGUMENTS
    //
    //   OUT std::vector<csc::CycleCount> - a list of fail cycle
    //   IN  csc::UINT32 depth -  capture depth
    //
    // DESCRIPTIONS:
    //
    //       This method returns the fail cycle by given the capture depth.
    // -------------------------------------------------------------------
    void getFailCycleCount(  std::vector<csc::CycleCount>& cycleList, csc::UINT32 depth );


    // -------------------------------------------------------------------
    // NAME
    //
    //    getFailPinAdd
    //
    // SYNOPSIS
    //
    //   void getFailPinAdd(std::vector<csc::VecMemAddr>& vMemAddr, csc::UINT32 depth )
    //
    // RETURN VALUE
    //
    //    void
    //
    // ARGUMENTS
    //
    //   OUT std::vector<csc::VecMemAddr> - a list of vector address
    //   IN  csc::UINT32 depth -  capture depth
    //
    // DESCRIPTIONS:
    //
    //       This method returns the fail vector address list by given the capture depth.
    // -------------------------------------------------------------------
    void getFailPinAdd(std::vector<csc::VecMemAddr>& vMemAddr, csc::UINT32 depth );

    // -------------------------------------------------------------------
    // NAME
    //
    //    getFailPin
    //
    // SYNOPSIS
    //
    //    void getFailPin(csc::UINT32 &numBytes, csc::UINT08 *&data, csc::UINT32 depth )
    //
    // RETURN VALUE
    //
    //    void
    //
    // ARGUMENTS
    //
    //   OUT UINT32 &numBytes - number of bytes in the data
    //   OUT UINT08 *&data - an array of data
    //   IN  csc::UINT32 depth -  capture depth
    //
    // DESCRIPTIONS:
    //
    //       This method returns fail pin data by given the capture depth.
    //       The number of bytes returned should be 12 because 12 * 8 is 96
    //       Each bit in the data represents 1 for FAIL and 0 for PASS.
    //       The data size is numBytes * depth
    // -------------------------------------------------------------------
    void getFailPin(csc::UINT32 &numBytes, csc::UINT08 *&data, csc::UINT32 depth );

    void getFailInfo(csc::UINT32 depth, csc::UINT32 &numOfChan,
                     bool *&failResult, CSC::DMD::CSCCompareState *&actual,
                     CSC::DMD::CSCCompareState *&expect,
                     std::vector<CSC::DMD::CSCCompareState> &actualPerEdge1,
                     std::vector<CSC::DMD::CSCCompareState> &actualPerEdge2,
                     std::vector<CSC::DMD::CSCCompareState> &actualPerEdge3,
                     std::vector<CSC::DMD::CSCCompareState> &actualPerEdge4,
                     std::vector<CSC::DMD::CSCCompareState> &expectPerEdge1,
                     std::vector<CSC::DMD::CSCCompareState> &expectPerEdge2,
                     std::vector<CSC::DMD::CSCCompareState> &expectPerEdge3,
                     std::vector<CSC::DMD::CSCCompareState> &expectPerEdge4);

    void getFailInfoFromDCM( csc::UINT32 depth, csc::UINT32 mc_num,
                             bool *&failResult, CSC::DMD::CSCCompareState *&actual,
                             CSC::DMD::CSCCompareState *&expect, std::vector<csc::CycleCount> &cycleList,
                             csc::UINT32 &actualDepth,
                             csc::UINT32 &chanStart,
                             csc::UINT32 &chanEnd);

    void getFailInfoFromDCM( csc::UINT32 depth, csc::UINT32 mc_num,
                             bool *&failResult, CSC::DMD::CSCCompareState *&actual,
                             CSC::DMD::CSCCompareState *&expect, std::vector<csc::CycleCount> &cycleList,
                             std::vector<csc::VecMemAddr> &addrList, csc::UINT32 &actualDepth,
                             csc::UINT32 &chanStart,
                             csc::UINT32 &chanEnd);

    void getCapInfoFromDCM( csc::UINT32 depth,
                            std::map<int, csc::VecMemAddr> &cycAddrMap,
                            std::set<std::pair<csc::UINT32, csc::UINT32> > &tsetFset,
                            std::map< csc::VecMemAddr, csc::UINT32> &vmemPeriod);

    // get the fail count from the history ram
    bool getFailNumCounter( csc::UINT32 &failNum);

    // -------------------------------------------------------------------
    // NAME
    //
    //     readDPIN96Reg
    //
    // SYNOPSIS
    //
    //      bool readDPIN96Reg( csc::UINT32 addr,
    //                          csc::UINT32 &data)
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //      IN  UINT32 address : Offset address of DPIN96
    //      IN  UINT32 &data   : data read from DPIN96
    //
    // DESCRIPTIONS:
    //
    //      This api reads the register access
    // -------------------------------------------------------------------
    void readDPIN96Reg( csc::UINT32 address, csc::UINT32 &data);

    // -------------------------------------------------------------------
    // NAME
    //
    //     readDPIN96Reg
    //
    // SYNOPSIS
    //
    //      bool readDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr,
    //                          csc::UINT32 &data)
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //      IN  UINT32 pageNum: Page number of DPIN96
    //      IN  UINT32 addr   : Offset address of DPIN96
    //      IN  UINT32 &data  : data read from DPIN96
    //
    // DESCRIPTIONS:
    //
    //      This api reads the register access
    // -------------------------------------------------------------------
    bool readPageDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr, csc::UINT32 &data);


    // -------------------------------------------------------------------
    // NAME
    //
    //     readDPIN96RegLow
    //
    // SYNOPSIS
    //
    //      bool readDPIN96RegLow( csc::UINT32 addr, csc::UINT32 &data)
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //      IN  UINT32 addr   : Offset address of DPIN96 lower 8Mb
    //      IN   UINT32 &data  : data read from DPIN96
    //
    // DESCRIPTIONS:
    //
    //      This api reads the lower 8Mb register access
    // -------------------------------------------------------------------
    bool readDPIN96RegLow( csc::UINT32 addr, csc::UINT32 &data);


    // -------------------------------------------------------------------
    // NAME
    //
    //     writeDPIN96Reg
    //
    // SYNOPSIS
    //
    //      bool writeDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr,
    //                          csc::UINT32 &data)
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //      IN  UINT32 addr   : Offset address of DPIN96
    //      IN   UINT32 &data  : data read from DPIN96
    //
    // DESCRIPTIONS:
    //
    //      This api writes the register access
    // -------------------------------------------------------------------
    void writeDPIN96Reg(csc::UINT32 addr, csc::UINT32 data);


    // -------------------------------------------------------------------
    // NAME
    //
    //     writeDPIN96Reg
    //
    // SYNOPSIS
    //
    //      bool writeDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr,
    //                          csc::UINT32 &data)
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //      IN  UINT32 pageNum: Page number of DPIN96
    //      IN  UINT32 addr   : Offset address of DPIN96
    //      IN   UINT32 &data  : data read from DPIN96
    //
    // DESCRIPTIONS:
    //
    //      This api writes the register access
    // -------------------------------------------------------------------
    bool writePageDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr, csc::UINT32 data);


    // -------------------------------------------------------------------
    // NAME
    //
    //     writeDPIN96RegLow
    //
    // SYNOPSIS
    //
    //      bool writeDPIN96RegLow( csc::UINT32 addr, csc::UINT32 &data)
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //      IN  UINT32 addr   : Offset address of DPIN96 lower 8Mb
    //      IN  UINT32 &data  : data read from DPIN96
    //
    // DESCRIPTIONS:
    //
    //      This api writes the lower 8Mb register access
    // -------------------------------------------------------------------
    bool writeDPIN96RegLow( csc::UINT32 addr, csc::UINT32 data);



    // loadPateDataByPin
    //
    // Description:
    // Load data to Planet ATE via Device Driver interface associated to given pin number.
    // The pin address is pre-loaded to VPM Reserved space (Diagonal Signal Map)
    // on brd init time.
    //
    // Two steps to do:
    // First, write group number to IC_CH_REG (addr 0x0001)
    // Second, write data to corresponding Planet ATE register. The PCI
    // address is the PE base address plus Planet ATE offset.
    //
    // Functional Prototype
    // bool loadPateDataByPin( csc:: UINT32 pinNum, csc::UINT32 pateOffset, csc::UINT32 pateData );
    //
    // Argument
    // pinNum:    pin number
    // pateOffset: Planet ATE offset
    // pateData: data to load to planet ATE
    //
    // Return Value
    //      true:  pass
    //      false: error
    //
    bool loadPateDataByPin(csc::UINT32 pinNum, csc::UINT32 pateOffset, csc::UINT32 pateData);


    // loadPateDataByBrdAll
    //
    // Description:
    // Load data to Planet ATE via Device Driver interface.
    // The group number used here is brd pre-defined, containing
    // both odd and even channels on particular brd.
    // using by internal-DMD group. Not for user.
    //
    // Two steps to do:
    // First, write group number to IC_CH_REG (addr 0x0001)
    // Second, write data to corresponding Planet ATE register. The PCI
    // address is the PE base address plus Planet ATE offset.
    //
    // Functional Prototype
    // bool loadPateDataByBrdAll( csc::UINT32 pateOffset, csc::UINT32 pateData );
    //
    // Argument
    // pateOffset: Planet ATE offset
    // pateData: data to load to planet ATE
    //
    // Return Value
    //      true:  pass
    //      false: error
    //
    bool loadPateDataByBrdAll(csc::UINT32 pateOffset, csc::UINT32 pateData);

    // getPateDataFromHWByPin
    //
    // Description:
    // Read back data from Planet ATE via Devices Driver on give pin number. Two steps to do:
    // first, write pin number (using VP ram reserved Diagno segment, grpNo
    // to pin number is one-to-one relation) to IC_CH_REG (addr 0x001),
    // second, read back dta from corresponding planet ATE chip register.
    //
    // Function Prototype:
    // bool getPateDataFromHWByPin(csc::UINT32 pinNum, csc::UINT32 pateOffset, csc::UINT16& hexCode)
    //
    // Argument
    //   Input:
    //      pinNum:  channel number
    //      pateOffset: Planet ATE offset
    //   Output:
    //      hexCode: return to caller code read from Planet ATE.
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    bool getPateDataFromHWByPin(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT16 &hexCode);


    // -------------------------------------------------------------------
    // NAME
    //
    //     getMCVersion
    //
    // SYNOPSIS
    //
    //      UINT32 getMCVersion(csc::UINT32 mc_num)
    //
    // RETURN VALUE
    //
    //      UINT32
    //
    // ARGUMENTS
    //
    //      UINT32 mc_num: memory controller number. In DPIN96, it could be
    //                     0 or 1.
    //
    // DESCRIPTIONS:
    //
    //      This api gets Memory controller firmware revision number
    // -------------------------------------------------------------------
    csc::UINT32 getMCVersion(csc::UINT32 mc_num );

    void getMCVersion( csc::UINT32  mc_num,
                       csc::UINT32& uiRev,
                       csc::UINT32& uiVer,
                       csc::UINT32& uiBuild);


    // DPIN96 has 96 channels, use one byte to represent 8 channel status, the
    // total number of bytes will be 12
    static const csc::UINT32 m_failChannelWidthInByte = 12;

    // TMS support
    void tmsSignalClear();
    void tmsSetStartSignal(csc::Channel chanNum);
    csc::SignalID tmsGetStartSignal();
    void tmsSetStopSignal(csc::Channel chanNum);
    csc::SignalID tmsGetStopSignal();
    void tmsFcTrigger();
    csc::UINT32 tmsFcGetStatus();
    double tmsFcGetMeasData();
    void tmsInit();
    double tmsFcGetMeasPeriod();
    void tmsFcSetMeasPeriod(csc::UINT32 value);
    csc::SignalID tmsGetChanFromMuxer(csc::UINT32 reg);
    void tmsIcTrigger();
    csc::UINT32 tmsIcGetStatus();
    double tmsIcGetMeasData();
    void tmsIcSetStartSlope(CSC::DMD::CSCPolarity polarity);
    CSC::DMD::CSCPolarity tmsIcGetStartSlope();
    void tmsIcSetStopSlope(CSC::DMD::CSCPolarity polarity);
    CSC::DMD::CSCPolarity tmsIcGetStopSlope();

    // APG APIs

    // APIs for APG
    // ------------------------------------------------------------------
    // NAME
    //
    //      getAPGCounterGroupCounter
    //
    // SYNOPSIS
    //
    //      int getAPGCounterGroupCounter(csc::UINT32 chan_num,CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   cg:  which counter group
    //        z, y, x : the read back value of the counter
    //
    // DESCRIPTIONS:
    //
    //   This function gets the counter value of APG
    // -------------------------------------------------------------------
    int getAPGCounterGroupCounter(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      setAPGCounterGroupCounter
    //
    // SYNOPSIS
    //
    //       int setAPGCounterGroupCounter(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   cg:  which counter group
    //        z, y, x : the value write to the counter
    //
    // DESCRIPTIONS:
    //
    //   This function sets the counter value of APG
    // -------------------------------------------------------------------
    int setAPGCounterGroupCounter(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      getAPGCounterGroupIdx
    //
    // SYNOPSIS
    //
    //       void getAPGCounterGroupIdx(csc::UINT32 chan_num,CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   cg:  which counter group
    //        z, y, x : the read back value of the index counter
    //
    // DESCRIPTIONS:
    //
    //   This function gets the counter value of index counter APG
    // -------------------------------------------------------------------
    int getAPGCounterGroupIdx(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      setAPGCounterGroupIdx
    //
    // SYNOPSIS
    //
    //       void setAPGCounterGroupIdx(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   cg:  which counter group
    //        z, y, x : the value write to the index counter
    //
    // DESCRIPTIONS:
    //
    //   This function sets the counter value of index counter of APG
    // -------------------------------------------------------------------
    int setAPGCounterGroupIdx(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;


    // ------------------------------------------------------------------
    // NAME
    //
    //      getAPGCounterGroupCmp
    //
    // SYNOPSIS
    //
    //       void getAPGCounterGroupCmp(csc::UINT32 chan_num,CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   cg:  which counter group
    //        z, y, x : the read back value of the compare counter
    //
    // DESCRIPTIONS:
    //
    //   This function gets the counter value of compare counter APG
    // -------------------------------------------------------------------
    int getAPGCounterGroupCmp(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      setAPGCounterGroupCmp
    //
    // SYNOPSIS
    //
    //       void setAPGCounterGroupCmp(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   cg:  which counter group
    //        z, y, x : the value write to the compare counter
    //
    // DESCRIPTIONS:
    //
    //   This function sets the counter value of compare counter of APG
    // -------------------------------------------------------------------
    int setAPGCounterGroupCmp(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      getAPGCounterGroupMsk
    //
    // SYNOPSIS
    //
    //       int getAPGCounterGroupMsk(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   cg:  which counter group
    //        z, y, x : the read back value of the enable counter
    //
    // DESCRIPTIONS:
    //
    //   This function get the counter value from enable counter of APG
    // -------------------------------------------------------------------
    int getAPGCounterGroupMsk(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      setAPGCounterGroupMsk
    //
    // SYNOPSIS
    //
    //       int setAPGCounterGroupMsk(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   cg:  which counter group
    //        z, y, x : the value write to the enable counter
    //
    // DESCRIPTIONS:
    //
    //   This function get the counter value of enable counter of APG
    // -------------------------------------------------------------------
    int setAPGCounterGroupMsk(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      getAPGCounterGroupPre
    //
    // SYNOPSIS
    //
    //       int getAPGCounterGroupPre(csc::UINT32 chan_num,CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   cg:  which counter group
    //        z, y, x : the read back value of the preset counter
    //
    // DESCRIPTIONS:
    //
    //   This function gets the counter value from preset counter of APG
    // -------------------------------------------------------------------
    int getAPGCounterGroupPre(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      setPGCounterGroupPre
    //
    // SYNOPSIS
    //
    //       int setPGCounterGroupPre(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   cg:  which counter group
    //        z, y, x : the value write to the enable counter
    //
    // DESCRIPTIONS:
    //
    //   This function sets the counter value of preset counter of APG
    // -------------------------------------------------------------------
    int setAPGCounterGroupPre(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      getAPGLoopCounter
    //
    // SYNOPSIS
    //
    //       int getAPGLoopCounter(csc::UINT32 chan_num,CSCAPGLoopCounter lc, unsigned & loopcnt)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   lc:  which loop counter  -- could be one of (APG_LC0, APG_LC1, APG_LC2, APG_LC3)
    //        loopcnt : the read back value of the enable counter
    //
    // DESCRIPTIONS:
    //
    //   This function get the value loop counter of APG
    // -------------------------------------------------------------------
    int getAPGLoopCounter(csc::UINT32 chan_num,CSC::DMD::CSCAPGLoopCounter lc, csc::UINT32 &loopcnt) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      setAPGLoopCounter
    //
    // SYNOPSIS
    //
    //       int setAPGLoopCounter(CSCAPGLoopCounter lc, unsigned loopcnt)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   lc:  which loop counter -- could be one of (APG_LC0, APG_LC1, APG_LC2, APG_LC3)
    //        loopcnt: the value write to the enable counter
    //
    // DESCRIPTIONS:
    //
    //   This function sets the value of loop counter of APG
    // -------------------------------------------------------------------
    int setAPGLoopCounter(CSC::DMD::CSCAPGLoopCounter lc, csc::UINT32 loopcnt) ;



    // ------------------------------------------------------------------
    // NAME
    //
    //      getAPGDgramOutWord
    //
    // SYNOPSIS
    //
    //       int getAPGDgramOutWord(csc::UINT32 chan_num,CSCAPGDG dg, unsigned addr, unsigned &outword)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   dg :  which dg -- could be one of (APG_DGA or APG_DGB)
    //        addr : 0 - 63
    //        outword: the value read back from the dg ram outword
    //
    // DESCRIPTIONS:
    //
    //   This function gets the value of Dg ram outword of APG
    // -------------------------------------------------------------------
    int getAPGDgramOutWord(csc::UINT32 chan_num,CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long &loopcnt) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      setAPGDgramOutWord
    //
    // SYNOPSIS
    //
    //       int  setAPGDgramOutWord(CSCAPGDG dg, unsigned addr, unsigned outword)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   dg :  which dg -- could be one of (APG_DGA or APG_DGB)
    //        addr : 0 - 63
    //        outword: the value write to the dg ram outword
    //
    // DESCRIPTIONS:
    //
    //   This function sets the value of Dg ram outword of APG
    // -------------------------------------------------------------------
    int setAPGDgramOutWord(CSC::DMD::CSCAPGDG dg, csc::UINT32 addr,  unsigned long long word) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      getAPGDgramInputDataWord
    //
    // SYNOPSIS
    //
    //       int getAPGDgramInputDataWord(csc::UINT32 chan_num,CSCAPGDG dg, unsigned addr, unsigned &word)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   dg :  which dg -- could be one of (APG_DGA or APG_DGB)
    //        addr : 0 - 63
    //        loopcnt: the value read back from the dg ram input data word
    //
    // DESCRIPTIONS:
    //
    //   This function gets the value of Dg ram input dataword of APG
    // -------------------------------------------------------------------
    int getAPGDgramInWord(csc::UINT32 chan_num,CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long &word) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //      setAPGDgramInputDataWord
    //
    // SYNOPSIS
    //
    //       int  setAPGDgramInputDataWord(CSCAPGDG dg, unsigned addr, unsigned word)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   dg :  which dg -- could be one of (APG_DGA or APG_DGB)
    //        addr : 0 - 63
    //        word: the value write to the dg ram input dataword
    //
    // DESCRIPTIONS:
    //
    //   This function sets the value of Dg ram input dataword of APG
    // -------------------------------------------------------------------
    int setAPGDgramInWord(CSC::DMD::CSCAPGDG dg, csc::UINT32 addr,  unsigned long long word) ;


    // ------------------------------------------------------------------
    // NAME
    //
    //       getUramLoadValField
    //
    //
    // SYNOPSIS
    //
    //      int getUramLoadValField(csc::UINT32 chan_num,unsigned pc, CSCUramLoadField fd, unsigned& loadval)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   pc :  0 -1023 (Uram addr)
    //        fd : one of (X_LoadField, Y_LoadField, Z_LoadField)
    //        loadval: the value read back from the uram6 and first byte of uram7.
    //
    // DESCRIPTIONS:
    //
    //   This function gets the value of load val from uram
    // -------------------------------------------------------------------
    int getUramLoadValField(csc::UINT32 chan_num,csc::UINT32  pc, CSC::DMD::CSCUramLoadField fd,  csc::UINT32 &loadval) ;

    // ------------------------------------------------------------------
    // NAME
    //
    //       modifyUramLoadValField
    //
    //
    // SYNOPSIS
    //
    //      int modifyUramLoadValField(unsigned pc, CSCUramLoadField fd, unsigned loadval)
    //
    //
    // RETURN VALUE
    //
    //    OK (0) or ERROR (-1)
    //
    // ARGUMENTS
    //
    //   IN   pc :  0 - 1023 (Uram addr)
    //        fd : one of (X_LoadField, Y_LoadField, Z_LoadField)
    //        loadval: the value writes to the corresponding field of load value of uram
    //
    // DESCRIPTIONS:
    //
    //   This function writes the corresponding field of load val to uram
    // -------------------------------------------------------------------
    int modifyUramLoadValField(csc::UINT32 pc, CSC::DMD::CSCUramLoadField fd,  csc::UINT32 loadval) ;

    // end APG APIs



    // APG Method
    void loadAPGCounterGroups( CSCAPGCounterGroupBlockBase &apgCounterGrpBlk );
    void loadAPGMiscCounters( CSCAPGMiscCountersGroupBase &miscCounter );
    void loadAPGAddrOutputTGInputMux( csc::UINT32 vpIndx, csc::UINT32 mux,
                                      csc::UINT32 regValue );
    void loadAPGTopoOutputTGInputMux( csc::UINT32 vpIndx, csc::UINT32 mux,
                                      csc::UINT32 regValue );

    void loadAPGDataGenInMuxes( CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase );

    void loadAPGDataSetRAM( CSCAPGDataGenRamBlockBase &apgGenRamBlockBase );

    void loadAPGScramTopoInMuxes(CSCAPGScramTopoInMuxGroupBase& scramTopoMuxes);

    void loadAPGScrambleRam(CSCAPGScrambleRamGroupBase& scramRam);

    void loadAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam);


    //PG Communication RAM access functions
    bool clearCommRAM(csc::UINT32 omni);
    bool getCommRAMEntry(csc::UINT32 omni,
                         const csc::UINT32 address,
                         unsigned long long& content);
    bool clearCommRAM(csc::UINT32 omni,
                      const csc::UINT32 address);

    csc::UINT32 getCycleCounter();

    void enableIC_URAM_Init();
    void waitIC_URAM_Init_busy();
    void disableIC_URAM_Init();

    //-------------------------------------------------------------------
    //
    //
    //
    // [in]
    // [in]
    //
    // return void
    //-------------------------------------------------------------------
    //
    void getAllAcTgEdgeTypes ( std::vector<int>& allTgEdgeTypes );

    //-------------------------------------------------------------------
    //
    //
    //
    // [in]
    // [in]
    //
    // return void
    //-------------------------------------------------------------------
    //
    void setAcCalRevLevel ( unsigned int majorRev,
                            unsigned int minorRev);

    //-------------------------------------------------------------------
    //
    //
    //
    // [in]
    // [in]
    //
    // return void
    //-------------------------------------------------------------------
    //
    void getAcCalRevLevel ( unsigned int& majorRev,
                            unsigned int& minorRev);


    //-------------------------------------------------------------------
    //
    //
    //
    // [in]
    // [in]
    //
    // return void
    //-------------------------------------------------------------------
    //
    void setAcCalibratedState ( bool  calibratedState );

    //-------------------------------------------------------------------
    //
    //
    //
    // [in]
    // [in]
    //
    // return void
    //-------------------------------------------------------------------
    //
    void getAcCalibratedState ( bool& calibratedState );

    //-------------------------------------------------------------------
    //
    //
    //
    // [in]
    // [in]
    //
    // return void
    //-------------------------------------------------------------------
    //
    void setAcCalibrationDate ( const time_t& date );

    //-------------------------------------------------------------------
    //
    //
    //
    // [in]
    // [in]
    //
    // return void
    //-------------------------------------------------------------------
    //
    void getAcCalibrationDate ( time_t& date );

    //-------------------------------------------------------------------
    void setAcCalVenusType ( unsigned int venusType );

    //-------------------------------------------------------------------
    void getAcCalVenusType ( unsigned int& venusType );

    //-------------------------------------------------------------------
    void setAcCalTimeScale ( double timeScale );

    //-------------------------------------------------------------------
    void getAcCalTimeScale ( double& timeScale );


    //-------------------------------------------------------------------
    //
    //
    //
    // [in]
    // [in]
    //
    // return void
    //-------------------------------------------------------------------
    //
    void setAcCalibrationData ( const std::string&                              edgeType,
                                const std::vector< std::vector<unsigned int> >& calValues);

    //-------------------------------------------------------------------
    //
    //
    //
    // [in]
    // [in]
    //
    // return void
    //-------------------------------------------------------------------
    //
    void getAcCalibrationData ( const std::string&                        edgeType,
                                std::vector< std::vector<unsigned int> >& calValues);

    //-------------------------------------------------------------------
    //
    //
    //
    //
    // return void
    //-------------------------------------------------------------------
    //
    void saveAcCalibrationData ( );

    void setAcCalTypeLegacyCommonNode  ( );
    void setVmcLoadAddress( unsigned int vmcStartAddress );


    void loadUODVectors(csc::UINT32* pvsBuf, csc::UINT32 startAddr, csc::UINT32 pvsSize);
    void loadUODScanVectors(csc::UINT32* svsBuf, csc::UINT32 startAddr, csc::UINT32 svsSize);
private:
    void init_vernier_cal_ram();

    // Read back the fail status of given CHANNEL comparator from the Omni that channel belong to.
    bool getChanCmpFailStatus(csc::UINT32 chanNum, CSC::DMD::CSCControlFlags& failstatus);

    // -------------------------------------------------------------------
    // NAME
    //
    //     d96BrdSpecSetup()
    //
    // SYNOPSIS
    //
    //     bool d96BrdSpecSetup
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //      N/A
    //
    // DESCRIPTIONS:
    //
    //      This api sets DPIN96 Board Specific condition
    //      such Pate operation voltage range VR1
    // -------------------------------------------------------------------
    bool d96BrdSpecSetup();

    // -------------------------------------------------------------------
    // NAME
    //
    //     initPateOffsetValue
    //
    // SYNOPSIS
    //
    //     bool initPateOffsetValue()
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //      N/A
    //
    // DESCRIPTIONS:
    //
    //      This api sets All Pate chip's Offset Value to 0
    // -------------------------------------------------------------------
    bool initPateOffsetValue();

    // -------------------------------------------------------------------
    // NAME
    //
    //     initPateGainValue
    //
    // SYNOPSIS
    //
    //     bool initPateGainValue();
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //      N/A
    //
    // DESCRIPTIONS:
    //
    //      This api sets All Pate chip's Gain Value to 1
    // -------------------------------------------------------------------
    bool initPateGainValue();

    // -------------------------------------------------------------------
    // NAME
    //
    //     initPateZeroVolt
    //
    // SYNOPSIS
    //
    //     bool initPateZeroVolt();
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //      N/A
    //
    // DESCRIPTIONS:
    //
    //      This api sets All Pate chip's DC Value to 0
    // -------------------------------------------------------------------
    bool initPateZeroVolt();

    // -------------------------------------------------------------------
    // NAME
    //
    //     initPateZeroVolt
    //
    // SYNOPSIS
    //
    //     bool initPateZeroVolt();
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //      N/A
    //
    // DESCRIPTIONS:
    //
    //      This api inits ADC. Open the relay. The function should be use
    // after set zero volt to all pins.
    // -------------------------------------------------------------------
    bool initADC();

    bool pe_init();

    // -------------------------------------------------------------------
    // NAME
    //
    //     initPipeCalRam
    //
    // SYNOPSIS
    //
    //     bool initPipeCalRmm
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //      N/A
    //
    // DESCRIPTIONS:
    //
    //      This api write default pipe cal data into Pipe Cal RAM
    //
    // -------------------------------------------------------------------
    bool initPipeCalRam();

    // -------------------------------------------------------------------
    // NAME
    //
    //     setAllPinTriState
    //
    // SYNOPSIS
    //
    //     bool setAllPinTriState();
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //      N/A
    //
    // DESCRIPTIONS:
    //
    //      This api sets all the channel to tri-state/disable
    // -------------------------------------------------------------------
    bool setAllPinTriState();


    // -------------------------------------------------------------------
    // NAME
    //
    //     setBrdOffSetReg
    //
    // SYNOPSIS
    //
    //     bool setBrdOffSetReg()
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //     IN UINT32 brdOffset : value to set the register
    //
    // DESCRIPTIONS:
    //
    //     This api sets Board Offset Register
    // -------------------------------------------------------------------
    bool setBrdOffSetReg(csc::UINT32 brdOffSet);

    // -------------------------------------------------------------------
    // NAME
    //
    //     readBrdOffSetReg
    //
    // SYNOPSIS
    //
    //     bool readBrdOffSetReg()
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //     IN UINT32 &brdOffset : value read from Offset register
    //
    // DESCRIPTIONS:
    //
    //     This api reads Board Offset Register
    // -------------------------------------------------------------------
public:
    bool readBrdOffsetReg(csc::UINT32 & brdOffset);
private:


    void CheckVMCLockup();
    bool resetIC();
    // -------------------------------------------------------------------
    // NAME
    //
    //     writeVPMChanReg
    //
    // SYNOPSIS
    //
    //     boo writeVPMChanReg( csc::UINT32 chnRegValue )
    //
    // RETURN VALUE
    //
    //      bool
    //
    // ARGUMENTS
    //
    //     IN UINT32 &brdOffset : value to write to VPM channel register
    //
    // DESCRIPTIONS:
    //
    //     This api writes to VPM channel registers in Inst Contler and
    //     Omni
    // -------------------------------------------------------------------
public:
    bool writeVPMChanReg( csc::UINT32 chnRegValue );
private:


    // -------------------------------------------------------------------
    // NAME
    //
    //     hardwarePeekPokeTest
    //
    // SYNOPSIS
    //
    //     bool hardwarePeekPokeTest
    //
    // RETURN VALUE
    //
    //     bool
    //
    // ARGUMENTS
    //
    //     N/A
    //
    // DESCRIPTIONS:
    //
    //     This function will be called during board init function. The function
    //     peek poke test the board components
    //
    // -------------------------------------------------------------------
    bool hardwarePeekPokeTest();

    // print out the hardware/firmware version information
    void hardwareVersionInfo();


    // NAME
    //     initPateStatus()
    //
    // SYNOPSIS
    //     bool initPateStatus
    //
    // RETURN VALUE
    //      bool
    //
    // ARGUMENTS
    //      N/A
    //
    // DESCRIPTIONS:
    //     Initialize Planet ATE gate/switch status: such as turn off ppmu, set force mode, disconnect ppmu, etc.
    bool initPateStatus( bool fromSot );

    void reset_GSF_collector();

    CSCKalosRT* m_pKalosRT;

    DPIN96RT* m_pRT;

    CSCDPIN96VecBlkTrnsp_RevC *m_pVecBlkTrnsp;

    // Hold board offset number
    // KS: This parameter must be set on object construct, reading
    //     back from HW at load job time?????
    //csc::UINT32 m_iBrdOffsetNum;

    CSCDPIN96PlanetATE *m_pPate;
    CSCDPIN96VPM *m_pVPM;

    CSCDPIN96DCMScramble *m_pDCMScramble;

    CSCDPIN96TG *m_pTG;

    csc::UINT32 m_uiBrdOffSet;

    bool m_bOneChannel;

    bool m_bInternalLoopback;

    bool m_bMultiSite;

    csc::teOnlineMode m_testerMode;


public:

    csc::UINT32 getUiBrdOffset(void) {return (m_uiBrdOffSet); };

    CSCDPIN96PlanetATE * getpPate(void) { return (m_pPate); };

    struct VectorMask {
        unsigned long long lSrcMask0;
        unsigned long long lSrcMask1;
        unsigned long long lDestMask;
    };


    CSCDPIN96VPM *getVPM() {return(m_pVPM);}

    DPIN96RT* getRT() {return(m_pRT);}

    CSCDPIN96VecBlkTrnsp_RevC *getVecBlkTrnsp() { return(m_pVecBlkTrnsp); }
    CSCSDPIN96Nvm * getNvm();
    CSCDPIN96Features * getFeature();
    CSCDPIN96EEPROM * getEeprom();


    csc::UINT16 getNumCh();
    csc::UINT16 getNumPEGrpCh();
    void    storeCalResValues(const double *values);
    double  restoreCalResValue(const pate::IRangeSelect ir);


    // Level related functions

    bool    setVolt(const csc::UINT32 grpID,
                    const pate::Level_Type level_type, const double range, const double value);


    void    storeLevelGainCor(const csc::UINT16 grpID, const pate::Level_Type lvl, const csc::UINT16 value, const pate::VRangeSelect vr);
    void    storeLevelOffsetCor(const csc::UINT16 grpID, const pate::Level_Type lvl, const csc::UINT16 value, const pate::VRangeSelect vr);


    bool setOffset (csc::UINT32 grpID,
                    const pate::Level_Type levelType, const csc::UINT16 offset);


    bool setGain (csc::UINT32 grpID,
                  const pate::Level_Type levelType, const csc::UINT16 gain);


    // ADC related
    double cd_adcMeasVolt(const unsigned NUM_MEAS);

    typedef std::map<unsigned int, unsigned int> TAdcMap;


    // DAC related
    bool setVRefVolt(const double vrefVolt);

    // Ppmu related functions
    void    storePpmuMVGainCor(const csc::UINT16 grpID, const double value);
    void    storePpmuMVOffsetCor(const csc::UINT16 grpID, const double value);


    void    storePpmuFIGainCor(const csc::UINT16 grpID, const csc::UINT16 ir, const csc::UINT16 value);
    void    storePpmuFIOffsetCor(const csc::UINT16 grpID, const csc::UINT16 ir, const csc::UINT16 value);


    bool setPPmuImeas(csc::UINT32 chanNum, pate::IRangeSelect Irange);

    // control APIs
    void setBPCalBusRelay(bool connect);
    void reloadCalValuesLocalCopies();
    bool setCalBusFS(csc::UINT32 grpID, const bool state);
    bool setCalBusFS_ex(csc::UINT32 grpID, const pate::ExtFS_state state);
    bool setCalBusMon(csc::UINT32 grpID, const bool state);

    // others
    bool getCmpOuts(double *cmpOut, const pate::Level_Type level_type); // get cmp_out for all ch
    bool getDiagCmpOuts(double *cmpOut, const pate::Level_Type level_type);


    bool getOneChanDiagCmpOut(unsigned int chan,
                              double& cmpOut, const pate::Level_Type level_type);

    bool doLevelTypeSetup(const pate::Level_Type level_type);
    bool setADCRelays(const bool state, csc::UINT32 whichRelays);
    bool setPPmuBankRelays(const bool state, csc::UINT32 whichRelays);
    bool setCalResRelays(const bool state, csc::UINT32 whichResisters);
    bool loadCalDataToHW();

    bool applyLevelCal(pate::Level_Type volt_type);

    // Reads Timing attributes of the vector at given VMem address.
    // If parameter is NULL, it is not read.
    // For DPIN96 these values are read from DRAM.
    void readVectorTimingAttr(const csc::VecMemAddr addr, csc::UINT32& ulFSet, csc::UINT32& ulTSet);

    // Writes Timing attributes of the vector at given VMem address
    // If parameter is NULL, it is not changed.
    // For DPIN96 these values are written into DRAM.
    void writeVectorTimingAttr(const csc::VecMemAddr addr, csc::UINT32* pFSet, csc::UINT32* pTSet);

    // Reads vector data from given VMem address
    void readVectorData(const csc::VecMemAddr addr, csc::UINT32* buf);

    void readVectorData( const csc::UINT32 startAddr,
                         const csc::UINT32 vecCount,
                         CSCCP_DrvDataCol *pDrvDataCol,
                         std::vector<csc::ResID> vecResID,
                         std::vector<csc::Channel> vecChannel );

    void readScanVectorData(const csc::VecMemAddr addr, csc::Channel channel,
                            csc::UINT32 *buf);
    void writeScanVectorData(const csc::VecMemAddr addr, csc::Channel channel,
                             csc::UINT32 *buf);

    void getDPIN96VMCInstruction(const csc::VecMemAddr addr,
                                 enum CSC::DMD::DPIN96VMCOpCode& opCode, csc::UINT32& operand);
    void setDPIN96VMCInstruction(const csc::VecMemAddr addr,
                                 enum CSC::DMD::DPIN96VMCOpCode opCode, 
				 csc::UINT32 operand, 
				 enum CSC::DMD::DPIN96VMCCond cond);

    void getWaveSchemeBySite( const csc::UINT32 siteNum,
                              const csc::CycleCount startCyc,
                              const csc::CycleCount cycCnt,
                              const csc::VecMemAddr startVecAddr,
                              const csc::VecMemAddr vecCnt,
                              std::vector<csc::SignalID> &vecElementalSigID,
                              std::vector<csc::ResID> &vecResID,
                              std::vector<csc::Channel> &vecChannel,
                              CSCWaveSchemePerSite *&pSchemePerSite );


    void getActualWaveSchemeBySite( const csc::UINT32 siteNum,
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
                                    CSCWaveSchemePerSite *&pSchemePerSite );

    void convActualWaveBuf( csc::UINT32 *pData0, csc::UINT32 *pData1,
                            csc::VecMemAddr vecCount,
                            std::vector<csc::SignalID> &vecElementalSigID,
                            std::vector<csc::ResID> &vecResID,
                            std::vector<csc::Channel> &vecChannel,
                            std::vector<double> &vecLevels,
                            double deltaTime,
                            csc::UINT32 nSample,
                            csc::CycleCount startCyc,
                            csc::CycleCount CycSize,
                            CSCDM_ChanData *&pDM_ChanData
        );


    static void convActualWaveBuf_static_new( csc::UINT32 *pData0, csc::UINT32 *pData1,
                                              csc::VecMemAddr vecCount,
                                              std::vector<csc::ResID> &vecResID,
                                              std::vector<csc::Channel> &vecChannel,
                                              std::vector<double> &vecLevels,
                                              double deltaTime,
                                              csc::UINT32 nSample,
                                              csc::CycleCount startCyc,
                                              csc::CycleCount CycSize,
                                              CSCDM_ChanData *&pDM_ChanData
        );
    //reads Tset and Fset values from specified Vmem Address
    void getTsetFset(csc::VecMemAddr starrAddr, csc::VecMemAddr endAddr,
                     std::set<std::pair<csc::UINT32, csc::UINT32> >& setTsetFset);


    // Modifies loop count field value at the given VMem address
    void writeLoopCount(const csc::VecMemAddr addr, csc::UINT32 uiLoopCount);

    // Reads loop count field value at the given VMem address
    void readLoopCount(const csc::VecMemAddr addr, csc::UINT32& uiLoopCount);

    bool isLoopStart(const csc::VecMemAddr addr);
    bool isIdle (const csc::VecMemAddr addr);
    bool isLoopEnd(const csc::VecMemAddr addr);
    bool isScan(const csc::VecMemAddr addr);

    void initScanBusID(const csc::VecMemAddr startAddr, csc::UINT32 numAddr, csc::UINT32 scanBusID);

    // ------------------------------------------------------------------
    // NAME
    //
    //     enableCaptureSegments
    //
    // SYNOPSIS
    //
    //     void enableCaptureSegments( const vector<VecMemAddr> &,
    //                                 const vector<VecMemAddr> &,
    //                                 csc::SignalID &
    //                                 csc::UINT32 &      )
    //
    // RETURN VALUE
    //    void
    //
    // ARGUMENTS
    //
    //     IN vector<VecMemAddr> &startAddrList
    //     IN vector<VecMemAddr> &endAddrList
    //
    // DESCRIPTIONS:
    //
    //     Write Vector Mem FC_Start and FC_End field
    //
    // -------------------------------------------------------------------


    void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList,
                               const std::vector<csc::VecMemAddr> &endAddrList,
                               const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                               const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList);

    void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList,
                               const std::vector<csc::VecMemAddr> &endAddrList);

    void enableCaptureSegments(const std::vector<csc::VecMemAddr> &addrList);

    // -------------------------------------------------------------------
    // NAME
    //
    //     disableCaptureSegments
    //
    // SYNOPSIS
    //
    //     void disableCaptureSegments(vector<VecMemAddr> &,
    //                                   vector<VecMemAddr> & )
    //
    // RETURN VALUE
    //
    //     void
    //
    // ARGUMENTS
    //
    //     IN vector<VecMemAddr> &startAddrList
    //     IN vector<VecMemAddr> &endAddrList
    //
    // DESCRIPTIONS:
    //
    //     Erase Vector Mem FC_Start and FC_End field
    //
    // -------------------------------------------------------------------
    void disableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList,
                                const std::vector<csc::VecMemAddr> &endAddrList,
                                const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList);

    void disableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList,
                                const std::vector<csc::VecMemAddr> &endAddrList);

    void disableCaptureSegments(const std::vector<csc::VecMemAddr> &addrList);


    void setCaptureStorePtr( csc::VecMemAddr addr );

    csc::VecMemAddr getCaptureStorePtr();

    // -------------------------------------------------------------------
    // NAME
    //
    //     getCaptureCycleCount
    //
    // SYNOPSIS
    //
    //     UINT32 getCaptureCycleCount()
    //
    // RETURN VALUE
    //
    //     UINT32
    //
    // ARGUMENTS
    //
    //     N/A
    //
    // DESCRIPTIONS:
    //
    //     Get the Capture Cycle Count from Memory Controller
    //
    // -------------------------------------------------------------------
    csc::UINT32 getCaptureCycleCount();

    csc::UINT32 getFailedCycleCount(csc::UINT32 chanNum);
    csc::UINT32 getCapturedCycleCount_DC(csc::UINT32 chanNum);
    csc::UINT32 getCapturedCycleCount_TOTAL(csc::UINT32 chanNum);


    // -------------------------------------------------------------------
    // NAME
    //
    //     getCaptureDataBySite
    //
    // SYNOPSIS
    //
    //     void getCaptureDataBySite()
    //
    // RETURN VALUE
    //
    //     void
    //
    // ARGUMENTS
    //
    //     csc::UINT32 startAddress
    //     csc::UINT32 vectorCount
    //     vector<<unsigned long long> >& returnVector
    //     vector<csc::ResID> resIDList
    //     vector<csc::Channel> channelList
    //
    // DESCRIPTIONS:
    //
    //     Get Capture Data from Capture Memory
    //
    // -----------------------------------------------------------------
    void getCaptureDataBySite(  const csc::UINT32 startAddr,
                                const csc::UINT32 vecCount,
                                std::vector<unsigned long long> &data,
                                std::vector<csc::ResID> vecResID,
                                std::vector<csc::Channel> vecChannel,
                                CSC::DMD::CSCDCMMode dcmMode );

    void getCaptureDataBySite( const csc::UINT32 startAddr,
                               const csc::UINT32 userVecCount,
                               csc::UINT32 *pData,
                               std::vector<csc::ResID> vecResID,
                               std::vector<csc::Channel> vecChannel,
                               const CSC::DMD::CSCDCMMode dcmMode,
                               const CSC::Services::DCMFilterMode filterMode,
                               const CSC::Services::DCMRecordSize recSize,
                               const csc::UINT32 scrambleBitCount_Row,
                               const csc::UINT32 scrambleBitCount_Column,
                               const csc::UINT32 scrambleBitCount_IO
        );
    
    void getDESCaptureDataBySite( const csc::UINT32 startAddr,
                               const csc::UINT32 userVecCount,
                               csc::UINT32 *pData,
                               std::vector<csc::Channel>& vecChannel,
                               const CSC::DMD::CSCDCMMode dcmMode,
                               const CSC::Services::DCMFilterMode filterMode,
                               const CSC::Services::DCMRecordSize recSize,
                               std::vector<csc::UINT32>& vecDESNum  );

    void getCaptureData_96bit_BySite( const csc::UINT32 startAddr,
                                      const csc::UINT32 userVecCount,
                                      csc::UINT32 *pData,
                                      csc::UINT32 &dataSize,
                                      std::vector<csc::ResID>& vecResID,
                                      std::vector<csc::Channel>& vecChannel );

    void getPeriodByVecMem( csc::CycleCount cycOffset,
                            std::vector<csc::VecMemAddr>& vecCycMemAddr,
                            CSCWaveSchemePerSite *&pSchemePerSite );


    ///////////////////////////////////////////////////////////////////////////////
    //  getFCMDataBySite
    //
    //  This API use after pattern burst before reseting VMC_CAPTURE_COUNT_FC reg
    //  [in] vecSigID
    //  [in] vecResID
    //  [in] vecChannel
    //  [out] pFailDataCol
    //////////////////////////////////////////////////////////////////////////////
    void getFCMDataBySite( std::vector<csc::SignalID> vecSigID,
                           std::vector<csc::ResID> vecResID,
                           std::vector<csc::Channel> vecChannel,
                           CSCDF_FailDataCol *pFailDataCol);

    bool convCaptureBuf( unsigned long long* pOmni0Out, unsigned long long* pOmni1Out,
                         csc::UINT32 vecCount,
                         const std::vector<csc::ResID>& vecResID,
                         const std::vector<csc::Channel>& channels,
                         std::vector<unsigned long long>& dest,
                         csc::UINT32 uiIndex);


    static bool convCaptureBuf( csc::ResID resID,
                                unsigned long long* pOmni0Out, unsigned long long* pOmni1Out,
                                csc::UINT32 vecCount,
                                const std::vector<csc::ResID>& vecResID,
                                const std::vector<csc::Channel>& channels,
                                std::vector<unsigned long long>& dest,
                                csc::UINT32 uiIndex,
                                VectorMask* pArrMasks );


    bool createSoftDCMScrambleTbl( const std::vector<csc::ResID>& vecResID,
                                   const std::vector<csc::Channel>& vecChannel,
                                   csc::UINT32 &maxSiteNum,
                                   VectorMask *pArrMasks );

    static bool createSoftDCMScrambleTbl( csc::ResID resID,
                                          const std::vector<csc::ResID>& vecResID,
                                          const std::vector<csc::Channel>& vecChannel,
                                          csc::UINT32 &maxSiteNum,
                                          VectorMask *pArrMasks );


    bool createHardDCMScrambleTbl( const std::vector<csc::ResID>& vecResID,
                                   std::vector<csc::Channel>& vecChannel,
                                   csc::UINT32 &maxSiteNum,
                                   csc::UINT32 &mc_num);


    bool runHW_DCM_Scram_Xfer(const csc::UINT32 startAddr,
                              const csc::UINT32 userVecCount,
                              csc::UINT32 *data,
                              csc::UINT32 &mc_num,
                              const CSC::Services::DCMScramblWdth scrmblWdth,
                              const CSC::Services::DCMFilterMode filterMode,
                              const CSC::Services::DCMRecordSize recSize,
                              const bool enableContextScram
        );
    // 32_to_64_porting
    // this function bypass DCM Xfer
    // it return whole 96 bits by using Bus Mastering
    // filterMode 0 VMC_FILTER_ALL
    //            1 VMC_FILTER_TYPE_DATA_ONLY
    //            2 VMC_FILTER_TYPE_ERROR_ONLY
    bool run_DCM_96Bit_Xfer( const csc::UINT32 startAddr,
                             const csc::UINT32 vecCount,
                             csc::UINT32 *pData,
                             csc::UINT32 mc_num,
                             csc::UINT32 filterMode);


    //////////////////////////////////////////////////////
    // DPIN96TG
    //
    //////////////////////////////////////////////////////

    // update from hardware for CSCDPIN96TG's data member
    

    // Returns ICS bit values
    void getICSBits(const csc::VecMemAddr addr, csc::UINT32& uiICS);

    // Modifies ICS bit values
    void setICSBits(const csc::VecMemAddr addr, bool* pIBit, bool* pCBit, bool* pSBit);


    void getBI_FW_Rev(csc::UINT32 &major, csc::UINT32 &minor, csc::UINT32 &build);

    void getIC_FW_Rev(csc::UINT32 &major, csc::UINT32 &minor, csc::UINT32 &build);

    // This method sets the defaults temperature thredshold
    bool setDefaultTempThreshold();

    // This method is called during board Init time
    // 1. Disable MultiSite register
    // 2. Set Qualify Site register to be 1
    // 3. Set Site ID to be site 1
    bool setDefaultMultiSite();


    bool applyLevelFV16Cal();
    const char *get_ID() { return "DPIN96_ID"; }

    void cd_setAdcParams(const csc::UINT32 adc_samples,
                         const csc::UINT32 adc_delay_sample, const csc::UINT32 adc_delay_pre);
    void cd_setCmpReadParams(const csc::UINT32 cmp_samples);
    void cd_setParams(const TCdParams& params);


    csc::UINT32 cd_getCmpReadParams();

    void visibleVenus3R8(bool yes);
    CSC::DMD::VenusDieId getVenusType ( unsigned int chnlNumber );
    static std::string getSoftwareCompileMode() {return m_strCompMode;};
    static std::string getHardwareBoardVersion() {return m_strHardwareVersion;}

    bool enableMultiSite();

    bool disableMultiSite();

    void prepareJTCRun(csc::VecMemAddr vecAddr,
                       std::vector<csc::UINT32>& vecJTCNum,
                       std::vector<csc::VecMemAddr>& vecJTCAddr);

    // for ESD purpose
    bool eotPate();

    void getTGHistRam(csc::UINT32 *vplist, csc::UINT32 startaddr, csc::UINT32 endaddr, csc::UINT32 * ddatalist);
    // 32_to_64_porting
    void getTGFcntA(csc::UINT32 *vplist, csc::UINT32 *failCountList);
    void getTGFcntB(csc::UINT32 *vplist, csc::UINT32 *failCountList);
    void getPGHistRAM(std::ostream& os, const std::vector<CSC::DMD::CSCHistRAMWriteOption>& eOptions,
                      std::vector<std::string>& sigNameList, std::vector<csc::UINT32>& fCntAList,
                      std::vector<csc::UINT32>& fCntBList, std::vector<csc::UINT32>& tgData);

    void readPGHistRamLoopCount(csc::UINT32& loopCount0,csc::UINT32& loopCount1,
                                csc::UINT32& loopCount2,csc::UINT32& loopCount3);

    void readPGHistRamStopCond(csc::UINT32& stopCond);
    void readPGHistRamCycleCount(csc::UINT32& cycleCount);

    void readPGHistRamCounterGroupA( csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
    void readPGHistRamCounterGroupB( csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
    void readPGHistRamCounterGroupC( csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
    void readPGHistRamCounterGroupD( csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
    void readPGHistRamCounterGroupE( csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);
    void readPGHistRamCounterGroupF( csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x);

    void readPGHistRamPGData(csc::UINT32 *pgData);



    //-------------------------------------------------------------------
    //
    // routeEvents routes event lines to event resources on a particular board.
    //
    // [in]  const set<const CSCEvent, csc::RouteID, CSCEvent>&  mapEvents - map events to their route IDs
    // [in]  const set<UINT32>&  setEventLines - set of available event lines
    //
    // [out] multimap<UINT32, const CSCEvent*>&   mapConnections - map event lines to events
    //        after routing
    //
    // return void
    //-------------------------------------------------------------------
    //
    virtual void routeEvents(const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents,
                             const std::set<csc::UINT32>& setEventLines,
                             std::multimap<csc::UINT32, const CSCEvent*>& mapConnections);

    //-------------------------------------------------------------------
    //
    // clearRoutes routes clears all allocated event routing resources on the board.
    //
    // return void
    //-------------------------------------------------------------------
    //
    virtual void clearRoutes();
    // This apis take two independent FCM memory and
    // convert to CSCDF_FailDataCol structure
    void reconcile_FCM( std::vector<csc::SignalID> &vecSigID,
                        std::vector<csc::ResID>    &vecResID,
                        std::vector<csc::Channel>  &vecChannel,
                        csc::UINT32 *pData0,
                        csc::UINT32 numVecData0,
                        csc::UINT32 *pData1,
                        csc::UINT32 numVecData1,
                        CSCDF_FailDataCol *pFailDataCol );


    void initFormatLogicRam();

    bool is16MegType() const { return m_is16MBrd;  } // 16Meg board type by partNumber
    int    hwVersion() const { return m_hwVersion; } // revision# BoardHW ID.

    void setDCMCaptureStartAddress(unsigned long long address);

    void unsetDCMCaptureStartAddress();

    csc::VecMemAddr getValidScanAddress(csc::VecMemAddr uiAddr);
    void initSFforStarBPM();
    // for DCM additions
    void setTrigControl(const unsigned long long vecMemAddr, const csc::UINT32 cycle);

    void getTrigControl(unsigned long long &vecMemAddr, csc::UINT32 &cycle);

    void setStopCounter(const csc::UINT32 stopCounter);

    csc::UINT32 getStopCounter();

    void enableStopCounter();

    void disableStopCounter();

    CSC::DMD::CSCEnableStatus getStopCounterStatus();

    void selectCaptureAttribute(const CSC::DMD::CSCDCMAttr attribute, int mc_num = 3);

    CSC::DMD::CSCDCMAttr getCaptureAttribute(int mc_num = 3);

    void setArmControl(const CSC::DMD::CSCDCMArm);

    CSC::DMD::CSCDCMArm getArmControl();

    void setArmAddr(const unsigned long long vMemAddr);

    void getArmAddr(unsigned long long &vMemAddr);

    void setArmAddr(const std::string &labelName);

    void getArmAddr(std::string &labelName);

    void setTrigCycle(const csc::UINT32 cycle);

    csc::UINT32 getTrigCycle();

    void setTrigControl(const CSC::DMD::CSCDCMTrig trig);

    CSC::DMD::CSCDCMTrig getTrigControl();

    void resetArmTrig();

    void setDCMQualifyMode(const csc::UINT32 mode);

    void setCaptureRangeForMatchCycles(csc::UINT32 address, csc::UINT32 value);

    void setCaptureRangeToExcludeMatchCycles(csc::UINT32 address, csc::UINT32 value);

    void dcmInit();
    // end of DCM additions

    bool getSerialDiveceStatus(csc::UINT32 &data);

    // concurrent counters support


    void setSTILTagFieldSize(CSCSTILTagSize tagSize);
    void enableTagCounters(bool enableOmni, bool enableVmc, bool enableConcurrent);


    csc::UINT32 getOMNITagCounter(csc::UINT32 mc_num);
    csc::UINT32 getVMCTagCounter(csc::UINT32 mc_num);
    csc::UINT32 getConcurrentTagCounter(csc::UINT32 mc_num);
    csc::UINT32 getDiscrepantConcurrentCycle(csc::UINT32 mc_num);


    void loadAPGCaptureConfig(std::vector<CSC::DMD::CSCAPGResourceID>& rows,
                              std::vector<CSC::DMD::CSCAPGResourceID>& columns);

    void resetDeserializer();
   
    void configDeserializer( unsigned int wordSize, 
                             bool endianMode,  
                             unsigned int* arrDESSignal );


    void setupFrameSignal(unsigned int* arrDESFrameSignal);

    void disableDeserializers();

    csc::UINT32 getCaptureDESRecordCount(csc::Channel channel, unsigned int DESNum, csc::UINT32& residualCount);


    void enableDeserializerMode();
   
    void writeMaskedVectorData(
        const csc::UINT32 page,
        const std::map<csc::UINT32, MaskedWordInfo>& vmcDataMap);

    // DPIN96 pin states
    bool setDriveState(csc::UINT32 chan, CSC::DMD::CSCPinDriveState state);
    bool getDriveState(csc::UINT32 chan, CSC::DMD::CSCPinDriveState& state, bool isDrvOnMode);
#if 0
    bool getCompareStateVenus(csc::UINT32 pinNum, CSC::DMD::CSCPinCompareState& state);
    bool getCompareStateDiag(csc::UINT32 pinNum, CSC::DMD::CSCPinCompareState& state);
#endif
    bool getCompareState(csc::UINT32 chan, CSC::DMD::CSCPinCompareState& state);

    void setIgnoreFailCount(csc::UINT32 ignoreCount);
    csc::UINT32 getIgnoreFailCount();
    void setIgnoreFailCountEnable(bool flag);
    bool getIgnoreFailCountEnable();
    void setTriggerOnCount(csc::UINT32 trigCount);
    csc::UINT32 getTriggerOnCount();
    void setTriggerOnCountEnable(bool flag);
    bool getTriggerOnCountEnable();
    void setMaxFailModeEnable(bool flag);
    bool getMaxFailModeEnable();
    bool isFirmwareValidForMaxFailModeEnable();
    void connectPatternTrigger(csc::UINT32 vmcNum, csc::UINT32 eventLine, bool isPGMaster);
    void disconnectPatternTrigger(csc::UINT32 vmcNum, csc::UINT32 eventLine);
    void setStopOnFailEnable(bool flag);
    bool getStopOnFailEnable();
    void setFccRegisterEnable(bool flag);
    bool getFccRegisterEnable();
    void setIgnoreFailToggleEnable(bool flag);
    bool getIgnoreFailToggleEnable();
    void setMatchCycleCountDisable(bool flag);
    bool getMatchCycleCountDisable();
    csc::UINT32 getTestCycleCounter();
    csc::UINT32 getSeqCurrIptr();
	csc::UINT32 getInhibitCycleCounter();
    csc::UINT32 getPinFailCounter(csc::UINT32 chanNum);

    void getBurstResult(const csc::SignalID sigID, LTXC::Cosmos::BitMask &failSites);

    void enableIgnoreFailRegion(csc::VecMemAddr startAddr, csc::VecMemAddr stopAddr);
    void disableIgnoreFailRegion(csc::VecMemAddr startAddr, csc::VecMemAddr stopAddr);

    void setTimingStoredStateTsetBitmap(const std::vector<csc::UINT32> & timesets);
    void getTimingStoredStateTsetBitmap(std::vector<csc::UINT32> & timesets);
    void setTimingStoredStateFsetBitmap(const std::vector<csc::UINT32> & formatSets);
    void getTimingStoredStateFsetBitmap(std::vector<csc::UINT32> & formatSets);
    void startSaveTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum);
    void endSaveTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum);
    void startRestoreTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum);
    void endRestoreTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum);
    void getNumTimingStoredStateRecordsTransferred(int & records, int & headers);

    bool getSequencerFlag(unsigned int flagNum);
    void setSequencerFlag(unsigned int flagNum, bool value);

    void addToPinFailCountFilter(csc::Channel channel);
    void clearPinFailCountFilter();

    void validateFPGAVersions(char *msg);
    bool checkFPGAVersionForExtendedDSP(); 

    void connectSyncEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType, int syncLine);
    void disconnectSyncEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType, int syncLine);
    void disconnectAllSyncEvents();
    int  getLastScanLoaded( void ) { return m_scanSetup; }
    void setLastScanLoaded( int scanSetup ) { m_scanSetup = scanSetup; }
    void dumpVMC_CGEN();

private:
    double icdt2VernierFactor (double tmDelta);
    void updatePpmuPathResistance(bool hwAccess );

    bool runHWDCMXfer_vmc(const csc::UINT32 startAddr,
              const csc::UINT32 userVecCount,
              csc::UINT32 *data,
              csc::UINT32 &mc_num,
                          const CSC::Services::DCMScramblWdth scrmblWdth,
              const CSC::Services::DCMFilterMode filterMode,
              const CSC::Services::DCMRecordSize recSize
        );
    bool runHWDCMXfer_vmc_des(const csc::UINT32 startAddr,
              const csc::UINT32 userVecCount,
              csc::UINT32 *data,
              csc::UINT32 &mc_num,
              const CSC::Services::DCMFilterMode filterMode,
              const CSC::Services::DCMRecordSize recSize,
              std::vector<csc::Channel> vecChannel,
              const unsigned int DESNum
        );

    ///////////////////////////////////////////////////////////////////////////////////
    // This method run the DCM transfer. It is similar to "runHWDCMXfer_vmc()" but
    // it does not touch the DCM_CSR register. ( must be setup prior to calling this 
    // method )
    ///////////////////////////////////////////////////////////////////////////////////
    bool run_dcm_hw_xfer(const csc::UINT32 startAddr, 
                         const csc::UINT32 userVecCount, 
                         csc::UINT32 *pData,
                         csc::UINT32 mc_num,
                         const CSC::Services::DCMScramblWdth scrmblWdth,
                         const CSC::Services::DCMRecordSize  recSize,
                         csc::UINT32 desNumInUse,
                         std::vector<csc::UINT32>& vecDESNum  );
    

    bool runHWDCMXfer_non_vmc(const csc::UINT32 startAddr,
                  const csc::UINT32 userVecCount,
                  csc::UINT32 *data,
                  csc::UINT32 &mc_num);


    CSC::DMD::CSCCompareState getCmpState(const csc::UINT32 state);
    CSC::DMD::CSCCompareState invertCmpState(CSC::DMD::CSCCompareState state);

    CSCSDPIN96Nvm   * m_nvm;    // pointer to NVM object
    CSCDPIN96Features   * m_features;
    CSCDPIN96EEPROM * m_eeprom; // pointer to EEPROM
    csc::UINT32 m_swADCstate; // keep what is connected to ADC (init value -> disconnect entirely ADC)
    csc::UINT32 m_swRESstate; // keep which Cal Resistors are connected to CalBus(init value -> disconnect all)
    csc::UINT32 m_swPMUstate; // keep which PMU Bank Relays are connected to CalBus(init value -> disconnect all)
    bool m_reloadCalValues;


    pate::IRangeSelect m_pinsRngSetting[dpin96::IC_VPM_IO_CHAN_NUM]; // keep rng set on HW for each pin

    VectorMask* m_arrMasks;

    //bool m_bDCMOmni0Read_flag; // This flag will be updated during DCM_enable/DCM Disable method

    //bool m_bDCMOmni1Read_flag;

    csc::UINT32    m_ADC_NUM_SAMPLES;
    csc::UINT32    m_ADC_DELAY_PRE;
    csc::UINT32    m_ADC_DELAY_SAMPLE;
    csc::UINT32    m_CMP_READ_SAMPLES;


    const csc::UINT32 MAX_DCM_VEC_PER_READ;

    static std::string m_strCompMode;
    static std::string m_strHardwareVersion;
    static bool m_incidentCorrection;

    bool m_tmsClear;
    bool m_interslotCorrection;
    csc::UINT32 m_tmsStartMuxer;
    csc::UINT32 m_tmsStopMuxer;

    // hold FPGA version
    CSCFPGAVersion m_ICfpga;

    // this register is introduced by IC 3.4.3 or later
    bool m_bIC_OMNI_INIT_CSR;


    csc::UINT32 m_idleBuf[7];
    //  temporary sequencer instruction buffers
    //std::map<csc::VecMemAddr, BufSizePair*> m_mapSeqBuffers;

    bool m_is16MBrd;  // 16Meg board type by partNumber.
    int m_hwVersion; // revision# BoardHW ID.

    unsigned int m_startAddress;
    // originally static in DPIN96CardImp.cpp
    // moved here and made not static  j.a
    double m_adcGain;
    double m_adcOffset;
    double m_ppmuMVGain[dpin96::IC_VPM_IO_CHAN_NUM];
    double m_ppmuMVOffset[dpin96::IC_VPM_IO_CHAN_NUM];
    double m_ppmuMIGain[pate::NUM_IR][dpin96::IC_VPM_IO_CHAN_NUM];
    double m_ppmuMIOffset[pate::NUM_IR][dpin96::IC_VPM_IO_CHAN_NUM];
    double m_dPPMUPathResistance[dpin96::IC_VPM_IO_CHAN_NUM];
    bool   m_bPPMUPathMask      [dpin96::IC_VPM_IO_CHAN_NUM];
    csc::UINT16 m_ppmuFIOffsetCor[pate::NUM_IR][dpin96::IC_VPM_IO_CHAN_NUM];
    csc::UINT16 m_ppmuFIGainCor[pate::NUM_IR][dpin96::IC_VPM_IO_CHAN_NUM];

    bool m_applyCalWithPmuRangeChange;
    bool m_captureMatchCycles;

    csc::VecMemAddr m_captureStoreAddr;
    int  m_eventChannel;
    csc::UINT32 m_trigLines;

    csc::UINT32 m_pinFailCountFilterSet[96 / 32];
    bool m_is32M;
    bool m_bAverage;
    int  m_scanSetup;

    csc::UINT32* m_lastOmniUramBuf[dpin96::MAX_OMNI_URAM_NUM];
    int m_lastOmniRecCount;
};
#endif // _DPIN96CARDIMP_H__
