/*************************************************************************\
* (c) Copyright 2015, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : GX1_TimingVerify.cpp
// Purpose: GX1 Timing Verify with Odd/Even loadBoard
// History: 06/19/2015 Adel Sawaya  Rev. 1.0  Created
//
//

//////////////////////////////////////////////////////////////////////////

#include "PSM5_GX1TimingVerifyTest.h"   // class definition (must be first #include)
#include "libdiags/DcvUtils/DcvUtils.h"   // RegWrite(), RegRead(), RegWriteVector()
#include "UnisonDlog.h"       // for UnisonDlog::  the latest logging interface in /vobs/diags 
#include "UDSDiagSupport.h"      // for DiagSupportLib::GetTaskParameter
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"  // GX1 Cal File Handler, aka Instrument CalData Facility
#include "DcvDlogControl.h"                     // for DcvDlogControl
#include "core/corelib/caldata/CalFile.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dcvFindLib.h"
#include <iostream>
#include <cmath> // for rint

#include "dev/UTLPropertyManager.h"                             // for UTL_PROPERTY_MANAGER

#include <boost/lexical_cast.hpp>
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"  //for MainStreet access.
#include "dev/PinGroupFilter.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "dev/DcvApiGenericDlog.h"
#include "PSM_TestID_Registry.h"
#include "support_lib/gx_digital/cal_support/GX1CalApplicator.h"
#include "support_lib/gx_digital/cal_support/GXModesCache.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"
#include "PSM5_DiagUtil.h"
#include "PSM5_Dlog.h"

using namespace LTXC;
using namespace DCV; // for DLOG
using namespace DCVAPI;
using namespace UTL; // for PinML
using namespace GX;

//------------------------------------------------------------------------
// private namespace support functions/variables
//------------------------------------------------------------------------
namespace {  // START of namespace for private variables 
    bool isSim(false);

    bool FixCal_DEBUG(true); // Enables verbose mode
    int FixCal_VERBOSE(1);
    bool extraLog(false); // Enables extra logging for earliest and latest drv
  
    bool debugPrint(int lvl){
        if (FixCal_DEBUG){
            if (lvl >= FixCal_VERBOSE)
                return true;
        }
        return false;
    }

  // The StgPat runs at 400 MHz on a master clock of 50 MHz and has a period of 2.5 ns
#define STG_PAT_PERIOD (double) ( 1.0 / 400.0e6 )
  // There are 256 fine steps == 2 to the 8th power
#define N_FINE_STEPS (int) (1 << 8)
  // Each has a value of 9.7656250 psecs
#define STB_LSB (double) (STG_PAT_PERIOD / N_FINE_STEPS)
#define PAT_PERIOD (double) (100e-9)
#define DRIVE_EXPECTED (double) (20e-9)
#define SAMPLE_COUNT (int) (100)
#define MASK_NOISE_PCT (int) (3) 

#define  FB_LENGTH (double) (66e-12) // finger board length from Via of odd to via of even.
//#define  FB_LENGTH (double) (1000e-12) // finger board length from Via of odd to via of even.
#define LONG_PATH_OFFSET (double) (150e-12) // Offset for upper 64 channels (128-191) to account for longer path of photomos switch
//#define LONG_PATH_OFFSET (double) (0) // Offset for upper 64 channels (128-191) to account for longer path of photomos switch

    bool _measuringDrive(true);
    bool enableEPAStatistics (false);
    
    enum DRV_MODE { DH=0, DL, DH2,DL2, DL_VTT,VTT_DL,DH_VTT,VTT_DH, nDrvModes }; // Normal, Clock Mode, Terminated, Tristated
    //bool skipDriveMode[]={ false, false, false, false, false, false, false, false }; // hi-speed lo swing
    bool skipDriveMode[]={ false, false,  true,  true,  true,  true,  true,  true }; // hi-speed lo swing
    string DRV_MODE_Str []= { "DH",  "DL",  "DH2", "DL2", "DL_VTT", "VTT_DL", "DH_VTT", "VTT_DH"}; // superSpeed Hi swing
    
    enum PWR_MODE { HS=0, HV, SS, nPwrModes }; //  Hi-Speed, Hi-Voltage, SuperSpeed
    //bool skipPwrMode[]={ false, false, true}; // Hi-Speed, Hi-Voltage, SuperSpeed
    bool skipPwrMode[]={ false,  true, true}; // Hi-Speed, Hi-Voltage, SuperSpeed
    string PWR_MODE_Str[]={"High-Speed","High-Voltage","Fast-Edge"};
    
    enum POINT { hiV=0, loV, nPoints}; // this is the swing
    bool skipPoint[]={ false, true}; // hi-speed lo swing
    string POINT_Str[]={ "hiV", "loV"};
    double POINT_Dbl[]={ 3.0, 1.5};
    double POINTSS_Dbl[]={ 2.6, 1.3};
    
    enum DIRECTION { odd=0, even, nDirections}; // Odd pins comparing. Or Even pins comparing
    bool skipDirection[]={ false, false}; // Odd, Even
    string Direction_Str[]={ "Odd meas", "Even Meas"};
    
    enum POLARITY {RISE = 0, FALL, nPolarities}; // The polarities of the edge: rising and falling
    
    enum CMP_MODE { CMPHA=0, CMPHB, CMPLA, CMPLB, nCmpModes }; // Compare edges
    bool skipCmpMode[]={ false, false, false, false}; 
    string CMP_MODE_Str []= { "CMPHA", "CMPHB", "CMPLA", "CMPLB"}; 

    DRV_MODE     theDrvMode;        // there are 8 edge drive modes
    PWR_MODE     thePwrMode;        // SS, HS, HV
    POINT        thePoint;        //there are 2 swings
    POLARITY     theEdgePolarity; // if falling reverse the passing to failing
    bool         searchSecondPeriod; // if true search in  110nS region instead of 10nS (falling edge for most modes))
    string       thePattern;
    int TestID=0;
    CMP_MODE     theCmpMode;        // there are 4 edge compare modes
    
    std::map <std::string,double> diLengths;

    // setResource has been set prior to this call.
    void SetupStep(Core::Register &reg, int strbValInLSB,  const Core::Resource &rsrc  )
    {
        // Set the marker delay for the strobe markers on the current channel.
        using namespace LTXC::PHX_GX1::SEG1; // StgPat FPGA registers.
      
        bool status=true;
        // We are using only one time set, the zero-th one.
        // So,assume TSA == TG_LTSA == 0, via the DPPL.
        // TG_LTSA is indexed by TG_LTSA_P, which we assume is 0 via the DPL
        // TG_STB contains the expect markers (aka STrobe TimingGenerators). 
        // It is a that contains 64 markers per channel and is indexed by TG_TIMESET_P.
        // TG_TIMESET_P *must* be zeroed before writing because it may very well be non-zero due
        // to the previous write!
        int tset=0;
        if ((theDrvMode == DH2) || (theDrvMode == DL2))// the clock mode uses Tset2 to strobe
            tset=2;
          
        reg.write(STG::TG_TIMESET_P, STG::TG_TIMESET_P_ADR_WE + tset);
        // Now set the vector of ints to TG_STB with RegWrite;
        reg.write(STG::TG_STB,strbValInLSB );
        
        if ((theDrvMode == DH2) || (theDrvMode == DL2))// for Tset3 to strobe
            reg.write(STG::TG_STB, strbValInLSB);
        
        // make sure that the Level and PE are not busy before reading the FailCount.
        Core::HwStatus::ItemPtr reset(rsrc.getRegisterBus().getStatusItem("LEVEL_BUSY").get());
        Core::HwStatus::TagPtr resetTag(reg.getTag(50));
        
        if (!LTXC::Core::TesterBusIf().isSimMode())
            resetTag->append(Core::HwStatus::Event(reset, Core::HwStatus::IsClear), 10000);
        reg.waitForTag(resetTag);
        
        if (reset->isSet()){
            reg.setResource(rsrc);
            int chNum   = rsrc.getInstrRelativeId();
            int stat = reg.read(STG::STATUS);
            int statVgen = reg.read(STG::VGEN_CSR);
            cout << " *** LEVEL_BUSY is not clear in status Poller STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
            cout << " Chan="<<chNum<< " STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
            status=false;
        }
        
        if (status == false){
            GenericDlog::DLogFailMessage(rsrc.getSlotId(), rsrc.getInstrRelativeId(), 50, "Failed in SetupStep.  ", " ");
        }
     
    }

    // setResource has been set prior to this call.
    // GetSampleCounts() reads the per-pin fail counters "samplesPerExec" times,
    void GetSampleCounts(Core::Register &reg, int &passCounts, const Core::Resource &rsrc )
    {
        using namespace LTXC::PHX_GX1::SEG1; // StgPat FPGA registers.
        bool status=true;
        int stat = reg.read(STG::STATUS);
        int statVgen = reg.read(STG::VGEN_CSR);
      
        // make sure that the Pattern is not busy before reading the FailCount.
        Core::HwStatus::ItemPtr patBusy(rsrc.getRegisterBus().getStatusItem("PAT_BUSY").get());
        Core::HwStatus::TagPtr patTag(reg.getTag(10));
        if (!LTXC::Core::TesterBusIf().isSimMode())
            patTag->append(Core::HwStatus::Event(patBusy, Core::HwStatus::IsClear), 10000);
        reg.waitForTag(patTag);
      
        if (patBusy->isSet()){
            stat = reg.read(STG::STATUS);
            statVgen = reg.read(STG::VGEN_CSR);
            cout << " patBusy Status Poller is Busy STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
            status=false;
        }
      
        Core::HwStatus::ItemPtr patRunEn(rsrc.getRegisterBus().getStatusItem("PAT_RUN_EN").get());
        Core::HwStatus::TagPtr patTagDone(reg.getTag(10));
        if (!LTXC::Core::TesterBusIf().isSimMode())
            patTagDone->append(Core::HwStatus::Event(patRunEn, Core::HwStatus::IsClear), 10000);
        reg.waitForTag(patTagDone);
      
        if (patRunEn->isSet()){
            stat = reg.read(STG::STATUS);
            statVgen = reg.read(STG::VGEN_CSR);
            cout << " patRunEn Status Poller is not clear STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
            status=false;
        }
      
        Core::HwStatus::ItemPtr burstErr(reg.getStatusItem("BURST_ERR"));
        if (burstErr->isSet()) {
            stat = reg.read(STG::STATUS);
            statVgen = reg.read(STG::VGEN_CSR);
            cout << " BURST_ERR Status Poller is not clear STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
            status=false;
        }
      
        // failCounts..- per-pin fail counter values
        if ((theCmpMode== CMPHA) || (theCmpMode ==CMPLA))
            passCounts = reg.read(STG::PFC_FAIL_CNTA );
        else
            passCounts = reg.read(STG::PFC_FAIL_CNTB );
          
      
        if (theEdgePolarity== FALL)
            passCounts= SAMPLE_COUNT - passCounts;
          
        // Reject the low duty cycle generated by 625khz noise bursts.
        if ( passCounts<= (SAMPLE_COUNT * (0.01 * MASK_NOISE_PCT))) //if the count is 3% or less then set to 0
            passCounts = 0;
        else if (passCounts >= (SAMPLE_COUNT * (1.0-(0.01 * MASK_NOISE_PCT )))) //if the count is 97% or more then set to max
            passCounts = SAMPLE_COUNT;
      
        if (status == false)
            GenericDlog::DLogFailMessage(rsrc.getSlotId(), rsrc.getInstrRelativeId(), 50, "Failed in GetSampleCounts.  ", " ");
    
    }

    // do binary search then backup and do linear search.
    void locateEdge(Core::HWContext &hwc, Core::Register &reg, double &measVal, int slot, int chNum, double &earliestMeas, double &latestMeas, std::ostringstream &logMsg)
    {
        GXDigitalSupport &gx1SuppRef(GXDigitalSupport::reference());
        double low_end = 1e-9, high_end=45e-9; 
        int detectorState (0), increment(0), passCounts(0);
        int startSearch (0), stopSearch (0), history[100], searchStep (0);
        int latestOne (0), earliestZero (0), linearMidpoint (0);
        double midpoint = 0.0;

        if (searchSecondPeriod){
            low_end  += PAT_PERIOD;
            high_end += PAT_PERIOD; 
        } 

        double vernierLsb = STB_LSB * 1.0e12; // in picoSec
        int approximation = (int)(low_end * 1e12);
        // start is the midpoint of search window, expressed in psec
        int start = std::rint((high_end - low_end) * 500e9);
        int center = approximation + start;
        
        reg.setResource(hwc.getResource());

        if(debugPrint(1))
            DCV::GenericDlog::DLog(10, "Before Binary Search", 0, 
                                   -0.5, 1, U_NULL, "", slot, chNum);

        // Binary search:  Perform successive approximation to find rising edge position 
        for(increment = start; increment > vernierLsb; increment /= 2) {
          
            // Set start edge time
            // SetupStep(reg, approximation + increment, hwc.getResource());
            int positionInLSB = int (((approximation + increment) * 1.0e-12) / STB_LSB);
            SetupStep(reg, positionInLSB, hwc.getResource());
            
            if (!isSim) 
                GX1DiagPatternLoader::instance()->start(thePattern, hwc, 0.025, true/*isSendTrigger*/, true/*disableUnregisterEvent*/);
            
            // Test if edge is early or late relative to drive pin
             
            //The compare detector is read back via STG::PFC_FAIL_CNTA
            passCounts=0;

            reg.setResource(hwc.getResource());
            GetSampleCounts(reg, passCounts, hwc.getResource());
            detectorState=passCounts;
            
            if(debugPrint(1)){
                // std::cout<<"Binary Search: detectorState = "<<detectorState<<" approximation = "<<approximation
                //   <<" increment = "<<increment<<" start = "<<start
                //    <<" high_end = "<<high_end<<" low_end = "<<low_end<<" vernierLsb = "<<vernierLsb
                //    <<" offset = "<<approximation + increment<<endl;
                std::cout <<"Binary Search: detectorState "<<detectorState<<" at edge time " << (approximation + increment)<<" stbHWVal = "<<positionInLSB <<std::endl;
            }
                  
            // If > 50% of samples were high include increment in approximation       
            if(detectorState > (SAMPLE_COUNT / 2)) { 
                approximation += increment;
            }
        }
        if(debugPrint(1)){
            std::cout <<"Binary Search result (pSec) = "<< (approximation + increment) <<std::endl;
        }

        //
        // Perform linear search to find rising edge position 
        //
        int lengthOfLinearSearch (10);
        bool enabledlog=false; // don't report a fail the first time. report it at the second time.
        int     numOfLoops=2; //re-try

        for (int runNum=0; runNum<numOfLoops; ++runNum){

        startSearch = approximation - (int)((lengthOfLinearSearch/2) * (vernierLsb));
        stopSearch = approximation + (int)(((lengthOfLinearSearch/2)+1) * (vernierLsb));
        searchStep = 0;    

        latestOne=-1; earliestZero=-1;
        // Begin linear search
        for(double position = startSearch; position < stopSearch; position += (vernierLsb)) {
            history[searchStep] = 0;
            
            // Set start edge time
            //SetupStep(reg, rint(position), hwc.getResource());
            int positionInLSB = rint ((position * 1.0e-12) / STB_LSB);
            SetupStep(reg, positionInLSB, hwc.getResource());

            if (!isSim) 
                GX1DiagPatternLoader::instance()->start(thePattern, hwc, 0.025, true/*isSendTrigger*/, true/*disableUnregisterEvent*/);
                 
            //The compare detector is read back via STG::PFC_FAIL_CNTA
            passCounts=0;

            reg.setResource(hwc.getResource());
            GetSampleCounts(reg, passCounts, hwc.getResource());
            history[searchStep]=passCounts;

            if ((passCounts < SAMPLE_COUNT) && (latestOne==-1))
                latestOne =searchStep-1;
            
            if ((passCounts == 0) && (earliestZero==-1))
                 earliestZero=searchStep;
            
            if(debugPrint(1))
                std::cout<<"In Linear Search. detectorState = "<<history[searchStep]<<" startSearch = "<<startSearch<<" stopSearch = "
                         <<stopSearch<<" searchStep = "<<searchStep<<" position = "<<position<<" stbHWVal = "<<positionInLSB<<std::endl;
            
            searchStep++;
        }
        
        if ((latestOne<-0.5)|| (latestOne > (searchStep-1.5))){ // to reduce Datalogging.
            lengthOfLinearSearch=30;
            if (enabledlog && !isSim){
                string logMsgStr="Latest All One. latestOne= "+boost::lexical_cast<std::string>(latestOne)+" " + logMsg.str();
                cout<<endl;
                GenericDlog::DLogFailMessage(slot, chNum, 10, logMsgStr.c_str(), " ");
                cout<<" startSearch = "<<startSearch<<" stopSearch = " <<stopSearch<<endl;
                for (int idx=0; idx<=lengthOfLinearSearch; idx++)
                    cout <<" "<<history[idx];
                cout<<endl;
            }
            enabledlog=true; // so next time dlog the fail
        }
        else if ((earliestZero<0.5)|| (earliestZero > (searchStep-0.5))){// to reduce Datalogging
            lengthOfLinearSearch=30;
            if (enabledlog && !isSim){
                string logMsgStr="Earliest All Zero. earliestZero= "+boost::lexical_cast<std::string>(earliestZero)+" " + logMsg.str();
                cout<<endl;
                GenericDlog::DLogFailMessage(slot, chNum, 20, logMsgStr.c_str(), " ");
                cout<<" startSearch = "<<startSearch<<" stopSearch = " <<stopSearch<<endl;
                for (int idx=0; idx<=lengthOfLinearSearch; idx++)
                    cout <<" "<<history[idx];
                cout<<endl;
            }
            enabledlog=true;
        }
        else 
            ++runNum;

        }//for (int runNum=0; 

        double foundCenterAdj(0.0);
        // finds the index that correspond to the count that is close to 50%
        gx1SuppRef.FindClosestTo50pct(  history,  searchStep, SAMPLE_COUNT,  foundCenterAdj , debugPrint(2));

        linearMidpoint= (foundCenterAdj * vernierLsb) + startSearch;

        // Get DILength for channel
        std::string rsrcName = "Slot" + to_string(slot) + ".DP_" + to_string(chNum);
        double diLength = diLengths[rsrcName];

        // Get DILength for channel pair
        // Paired chan: 0-1,2-3,...,190-191
        std::string rsrcNamePair = "Slot" + to_string(slot) + ".DP_";
        if ((chNum % 2) == 0) // even chan
            rsrcNamePair += to_string(chNum + 1);
        else // odd chan
            rsrcNamePair += to_string(chNum - 1);
        double diLengthPair = diLengths[rsrcNamePair];

        if (searchSecondPeriod){
            measVal= ((linearMidpoint * 1e-12)- (DRIVE_EXPECTED + FB_LENGTH + PAT_PERIOD + diLength + diLengthPair));
            earliestMeas = (((latestOne * vernierLsb) + startSearch) * 1e-12)- (DRIVE_EXPECTED + FB_LENGTH + PAT_PERIOD + diLength + diLengthPair);
            latestMeas = ((( earliestZero* vernierLsb) + startSearch) * 1e-12)- (DRIVE_EXPECTED + FB_LENGTH + PAT_PERIOD + diLength + diLengthPair);
        }
        else{
            measVal= ((linearMidpoint * 1e-12)- (DRIVE_EXPECTED + FB_LENGTH + diLength + diLengthPair));
            earliestMeas = (((latestOne * vernierLsb) + startSearch) * 1e-12)- (DRIVE_EXPECTED + FB_LENGTH + diLength + diLengthPair);
            latestMeas = ((( earliestZero* vernierLsb) + startSearch) * 1e-12)- (DRIVE_EXPECTED + FB_LENGTH + diLength + diLengthPair);
        }

        if (isSim) 
        {
            measVal= 0.0;
            earliestMeas = 0.0;
            latestMeas = 0.0;
        }

        if(debugPrint(2)){
            int limit=int(high_end * 1e12);
            std::cout<<"In Linear Search. Slot="<<slot<<" channel="<<chNum <<" foundCenterAdj = "<<foundCenterAdj
                     <<" latestOne = "<<latestOne<<" earliestZero  = "<<earliestZero
                     <<"  linearMidpoint= "<<linearMidpoint<<std::endl;
            std::cout<<"In Linear Search. Slot="<<slot<<" channel="<<chNum<<" earliestMeas = "<<earliestMeas
                     <<" measVal = "<<measVal<<" latestMeas = "<<latestMeas<<std::endl;
        }
    }


    void SetupDrivePins( PinML& pinsML, bool toDrive)
    {
        if (toDrive){
            //Trun on the Drive pins
            DIGITAL.SetDriveMode(pinsML, DIGITAL_DRV_MODE_PATTERN);   
        }
        else {
            //in vtt mode the vih is used as termination
            if ((theDrvMode == DL_VTT) ||(theDrvMode == VTT_DL))
                DIGITAL.SetDriveMode(pinsML, DIGITAL_DRV_MODE_HIGH );//turnoff this pin to terminate. 
            else if ((theDrvMode == DH_VTT) ||(theDrvMode == VTT_DH))
                DIGITAL.SetDriveMode(pinsML, DIGITAL_DRV_MODE_LOW );//turnoff this pin  to terminate.
            else
                DIGITAL.SetDriveMode(pinsML, DIGITAL_DRV_MODE_OFF); //turnoff the pins. Keeps the Dut from noise
        }      
    }

    double minSkewMean, maxSkewMean; // keep track of Mean min/max skew.
    double expDeltaSkewLimitAll = 200.0e-12, minDeltaSkewLimitAll=0, maxDeltaSkewLimitAll=400.0e-12; // limits for the delta mean skew within a mode.
    
    double expDepaLimit = 0, minDepaLimit=0, maxDepaLimit=400.0e-12; // limits for the skew within the HS mode Includes Vtt, clock and normal.
    double expDepaLimit_HV = 0, minDepaLimit_HV=0, maxDepaLimit_HV=400.0e-12; // limits for the skew within the HV mode  Includes Vtt, clock and normal.
    double expDepaLimit_ClkNorm = 0, minDepaLimit_ClkNorm=0, maxDepaLimit_ClkNorm=400.0e-12; // limits for the skew within the HS mode and only clock and normal.
    double expDepaLimit_HV_ClkNorm = 0, minDepaLimit_HV_ClkNorm=0, maxDepaLimit_HV_ClkNorm=400.0e-12; // limits for the skew within the HV mode and only clock and normal.
    
    double expDepaLimitPerSpear = 0, minDepaLimitPerSpear=0, maxDepaLimitPerSpear=200.0e-12; // limits for the skew within the HS mode  Includes Vtt, clock and normal.
    double expDepaLimit_HVPerSpear = 0, minDepaLimit_HVPerSpear=0, maxDepaLimit_HVPerSpear=200.0e-12; // limits for the skew within the HV mode  Includes Vtt, clock and normal.
    double expDepaLimit_ClkNormPerSpear = 0, minDepaLimit_ClkNormPerSpear=0, maxDepaLimit_ClkNormPerSpear=75.0e-12; // limits for the skew within the HS mode and only clock and normal for Verify mode.
    double expDepaLimit_HV_ClkNormPerSpear = 0, minDepaLimit_HV_ClkNormPerSpear=0, maxDepaLimit_HV_ClkNormPerSpear=125.0e-12; // limits for the skew within the HV mode and only clock and normal for Verify mode.
    
    double expOTAClkNormLimit = 0.0e-12, minOTAClkNormLimit=0, maxOTAClkNormLimit=0.0e-12; // limits for the delta skew within the HV mode for Verify mode.
    double expOTAClkNormLimit_HV = 0.0e-12, minOTAClkNormLimit_HV=0, maxOTAClkNormLimit_HV=0.0e-12; // limits for the delta skew within the HV mode for Verify mode.
    
    double expOTAClkNormLimit_perSpear = 0.0e-12, minOTAClkNormLimit_perSpear=0, maxOTAClkNormLimit_perSpear=0.0e-12; // limits for the delta skew within the HV mode for Verify mode.
    double expOTAClkNormLimit_HV_perSpear = 0.0e-12, minOTAClkNormLimit_HV_perSpear=0, maxOTAClkNormLimit_HV_perSpear=0.0e-12; // limits for the delta skew within the HV mode for Verify mode.

    void _myitoa(char *buf, unsigned int val) { // Need fastest possible conversion
        unsigned int i(val), cnt;
        for (cnt = 1;i / 10;cnt++,i /= 10);
            buf[cnt--] = '\0';
        for (;val / 10;cnt--,val /= 10) {
            buf[cnt] = (val % 10) + '0';
        }
        buf[cnt] = val + '0';
    }

    // returns the differences between the 2 parameters added to the first parameter
    double getOffsetFromDrvMidPt( double midPt, double DrvMidPt){
        return DrvMidPt;
    }
  
} // END of namespace for private variables and support functions

void PSM5_GX1TimingVerifyTest::setLimits( const utl_IPinML& iPins){

    GXDigitalSupport &gx1SuppRef(GXDigitalSupport::reference());
    DiagSupportLib::GetTaskLimits("pin2Pin delta skew", expDeltaSkewLimitAll, minDeltaSkewLimitAll, maxDeltaSkewLimitAll, 0, 0, 0);
    if (gx1SuppRef.isLessThanRevD(iPins)){
      
        DiagSupportLib::GetTaskLimits("Depa", expDepaLimit, minDepaLimit, maxDepaLimit, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("Depa HV", expDepaLimit_HV, minDepaLimit_HV, maxDepaLimit_HV, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("Depa ClkNorm", expDepaLimit_ClkNorm, minDepaLimit_ClkNorm, maxDepaLimit_ClkNorm, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("Depa HV ClkNorm", expDepaLimit_HV_ClkNorm, minDepaLimit_HV_ClkNorm, maxDepaLimit_HV_ClkNorm, 0, 0, 0);
        
        DiagSupportLib::GetTaskLimits("Depa per Spear", expDepaLimitPerSpear, minDepaLimitPerSpear, maxDepaLimitPerSpear, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("Depa HV per Spear", expDepaLimit_HVPerSpear, minDepaLimit_HVPerSpear, maxDepaLimit_HVPerSpear, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("Depa ClkNorm per Spear", expDepaLimit_ClkNormPerSpear, minDepaLimit_ClkNormPerSpear, maxDepaLimit_ClkNormPerSpear, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("Depa HV ClkNorm per Spear", expDepaLimit_HV_ClkNormPerSpear, minDepaLimit_HV_ClkNormPerSpear, maxDepaLimit_HV_ClkNormPerSpear, 0, 0, 0);
        
        DiagSupportLib::GetTaskLimits("OTA ClkNorm", expOTAClkNormLimit, minOTAClkNormLimit, maxOTAClkNormLimit, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("OTA HV ClkNorm", expOTAClkNormLimit_HV, minOTAClkNormLimit_HV, maxOTAClkNormLimit_HV, 0, 0, 0);
        
        DiagSupportLib::GetTaskLimits("OTA ClkNorm per Spear", expOTAClkNormLimit_perSpear, minOTAClkNormLimit_perSpear, maxOTAClkNormLimit_perSpear, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("OTA HV ClkNorm per Spear", expOTAClkNormLimit_HV_perSpear, minOTAClkNormLimit_HV_perSpear, maxOTAClkNormLimit_HV_perSpear, 0, 0, 0);
    }
    else{
      
        DiagSupportLib::GetTaskLimits("Depa_REVD", expDepaLimit, minDepaLimit, maxDepaLimit, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("Depa HV_REVD", expDepaLimit_HV, minDepaLimit_HV, maxDepaLimit_HV, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("Depa ClkNorm_REVD", expDepaLimit_ClkNorm, minDepaLimit_ClkNorm, maxDepaLimit_ClkNorm, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("Depa HV ClkNorm_REVD", expDepaLimit_HV_ClkNorm, minDepaLimit_HV_ClkNorm, maxDepaLimit_HV_ClkNorm, 0, 0, 0);
        
        DiagSupportLib::GetTaskLimits("Depa per Spear_REVD", expDepaLimitPerSpear, minDepaLimitPerSpear, maxDepaLimitPerSpear, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("Depa HV per Spear_REVD", expDepaLimit_HVPerSpear, minDepaLimit_HVPerSpear, maxDepaLimit_HVPerSpear, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("Depa ClkNorm per Spear_REVD", expDepaLimit_ClkNormPerSpear, minDepaLimit_ClkNormPerSpear, maxDepaLimit_ClkNormPerSpear, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("Depa HV ClkNorm per Spear_REVD", expDepaLimit_HV_ClkNormPerSpear, minDepaLimit_HV_ClkNormPerSpear, maxDepaLimit_HV_ClkNormPerSpear, 0, 0, 0);
        
        DiagSupportLib::GetTaskLimits("OTA ClkNorm_REVD", expOTAClkNormLimit, minOTAClkNormLimit, maxOTAClkNormLimit, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("OTA HV ClkNorm_REVD", expOTAClkNormLimit_HV, minOTAClkNormLimit_HV, maxOTAClkNormLimit_HV, 0, 0, 0);
        
        DiagSupportLib::GetTaskLimits("OTA ClkNorm per Spear_REVD", expOTAClkNormLimit_perSpear, minOTAClkNormLimit_perSpear, maxOTAClkNormLimit_perSpear, 0, 0, 0);
        DiagSupportLib::GetTaskLimits("OTA HV ClkNorm per Spear_REVD", expOTAClkNormLimit_HV_perSpear, minOTAClkNormLimit_HV_perSpear, maxOTAClkNormLimit_HV_perSpear, 0, 0, 0);
    }
}

// should be called per board to initialize the max and mins and the data.
void PSM5_GX1TimingVerifyTest::initData( const utl_IPinML& thisSlotiPins, int slot){

    // initialize DEPA HS
    // Get the cal data ready for the current slot
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    LTXC::PHX_GX1::GX1BoardCalData &calData(LTXC::PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL)); // TODO: Check if needed
    

    DepaData_Norm.HS.minEarliest=99999;
    DepaData_Norm.HS.maxLatest=-99999;
    DepaData_Norm.HS.chanEarliest=0;
    DepaData_Norm.HS.chanLatest=0;

    DepaData_Clk.HS.minEarliest=99999;
    DepaData_Clk.HS.maxLatest=-99999;
    DepaData_Clk.HS.chanEarliest=0;
    DepaData_Clk.HS.chanLatest=0;

    DepaData_VTT.HS.minEarliest=99999;
    DepaData_VTT.HS.maxLatest=-99999;
    DepaData_VTT.HS.chanEarliest=0;
    DepaData_VTT.HS.chanLatest=0;

    DepaData_VTT_VT_DH.HS.minEarliest=99999;
    DepaData_VTT_VT_DH.HS.maxLatest=-99999;
    DepaData_VTT_VT_DH.HS.chanEarliest=0;
    DepaData_VTT_VT_DH.HS.chanLatest=0;

    DepaData_VTT_VT_DL.HS.minEarliest=99999;
    DepaData_VTT_VT_DL.HS.maxLatest=-99999;
    DepaData_VTT_VT_DL.HS.chanEarliest=0;
    DepaData_VTT_VT_DL.HS.chanLatest=0;

    DepaData_VTT_DH_VT.HS.minEarliest=99999;
    DepaData_VTT_DH_VT.HS.maxLatest=-99999;
    DepaData_VTT_DH_VT.HS.chanEarliest=0;
    DepaData_VTT_DH_VT.HS.chanLatest=0;

    DepaData_VTT_DL_VT.HS.minEarliest=99999;
    DepaData_VTT_DL_VT.HS.maxLatest=-99999;
    DepaData_VTT_DL_VT.HS.chanEarliest=0;
    DepaData_VTT_DL_VT.HS.chanLatest=0;

    // initialize DEPA HV
    DepaData_Norm.HV.minEarliest=99999;
    DepaData_Norm.HV.maxLatest=-99999;
    DepaData_Norm.HV.chanEarliest=0;
    DepaData_Norm.HV.chanLatest=0;

    DepaData_Clk.HV.minEarliest=99999;
    DepaData_Clk.HV.maxLatest=-99999;
    DepaData_Clk.HV.chanEarliest=0;
    DepaData_Clk.HV.chanLatest=0;

    DepaData_VTT.HV.minEarliest=99999;
    DepaData_VTT.HV.maxLatest=-99999;
    DepaData_VTT.HV.chanEarliest=0;
    DepaData_VTT.HV.chanLatest=0;

    DepaData_VTT_VT_DH.HV.minEarliest=99999;
    DepaData_VTT_VT_DH.HV.maxLatest=-99999;
    DepaData_VTT_VT_DH.HV.chanEarliest=0;
    DepaData_VTT_VT_DH.HV.chanLatest=0;

    DepaData_VTT_VT_DL.HV.minEarliest=99999;
    DepaData_VTT_VT_DL.HV.maxLatest=-99999;
    DepaData_VTT_VT_DL.HV.chanEarliest=0;
    DepaData_VTT_VT_DL.HV.chanLatest=0;

    DepaData_VTT_DH_VT.HV.minEarliest=99999;
    DepaData_VTT_DH_VT.HV.maxLatest=-99999;
    DepaData_VTT_DH_VT.HV.chanEarliest=0;
    DepaData_VTT_DH_VT.HV.chanLatest=0;

    DepaData_VTT_DL_VT.HV.minEarliest=99999;
    DepaData_VTT_DL_VT.HV.maxLatest=-99999;
    DepaData_VTT_DL_VT.HV.chanEarliest=0;
    DepaData_VTT_DL_VT.HV.chanLatest=0;

    // initialize DEPA SS
    DepaData_Norm.SS.minEarliest=99999;
    DepaData_Norm.SS.maxLatest=-99999;
    DepaData_Norm.SS.chanEarliest=0;
    DepaData_Norm.SS.chanLatest=0;

    DepaData_Clk.SS.minEarliest=99999;
    DepaData_Clk.SS.maxLatest=-99999;
    DepaData_Clk.SS.chanEarliest=0;
    DepaData_Clk.SS.chanLatest=0;

    DepaData_VTT.SS.minEarliest=99999;
    DepaData_VTT.SS.maxLatest=-99999;
    DepaData_VTT.SS.chanEarliest=0;
    DepaData_VTT.SS.chanLatest=0;

    DepaData_VTT_VT_DH.SS.minEarliest=99999;
    DepaData_VTT_VT_DH.SS.maxLatest=-99999;
    DepaData_VTT_VT_DH.SS.chanEarliest=0;
    DepaData_VTT_VT_DH.SS.chanLatest=0;

    DepaData_VTT_VT_DL.SS.minEarliest=99999;
    DepaData_VTT_VT_DL.SS.maxLatest=-99999;
    DepaData_VTT_VT_DL.SS.chanEarliest=0;
    DepaData_VTT_VT_DL.SS.chanLatest=0;

    DepaData_VTT_DH_VT.SS.minEarliest=99999;
    DepaData_VTT_DH_VT.SS.maxLatest=-99999;
    DepaData_VTT_DH_VT.SS.chanEarliest=0;
    DepaData_VTT_DH_VT.SS.chanLatest=0;

    DepaData_VTT_DL_VT.SS.minEarliest=99999;
    DepaData_VTT_DL_VT.SS.maxLatest=-99999;
    DepaData_VTT_DL_VT.SS.chanEarliest=0;
    DepaData_VTT_DL_VT.SS.chanLatest=0;


    // initialize CEPA
    CepaData.minEarliest=99999;
    CepaData.maxLatest=-99999;
    CepaData.chanEarliest=0;
    CepaData.chanLatest=0;

    Cosmos::ArrayOfDouble valIncFromFile;
    int   firstChan=-111;
    double firstChanVal(0.0);

    // PinGroupFilter filtperSpear(thisSlotiPins, 1);
    // utl_IPinML perSpearPins(filtperSpear.PinMLGroup()); // Channels 0, 8, ...
    for (utl_IPinMLIter pinIter (thisSlotiPins.Begin()); !pinIter.End(); ++pinIter) {
        int chan = (*pinIter).GetBoardChannel();
        
        // initialize perSpear DEPA HS
        DepaDataMap_Norm[chan].HS.minEarliest=99999;
        DepaDataMap_Norm[chan].HS.maxLatest=-99999;
        DepaDataMap_Norm[chan].HS.chanEarliest=0;
        DepaDataMap_Norm[chan].HS.chanLatest=0;

        DepaDataMap_Clk[chan].HS.minEarliest=99999;
        DepaDataMap_Clk[chan].HS.maxLatest=-99999;
        DepaDataMap_Clk[chan].HS.chanEarliest=0;
        DepaDataMap_Clk[chan].HS.chanLatest=0;
        
        DepaDataMap_VTT[chan].HS.minEarliest=99999;
        DepaDataMap_VTT[chan].HS.maxLatest=-99999;
        DepaDataMap_VTT[chan].HS.chanEarliest=0;
        DepaDataMap_VTT[chan].HS.chanLatest=0;
        
        DepaDataMap_VTT_VT_DH[chan].HS.minEarliest=99999;
        DepaDataMap_VTT_VT_DH[chan].HS.maxLatest=-99999;
        DepaDataMap_VTT_VT_DH[chan].HS.chanEarliest=0;
        DepaDataMap_VTT_VT_DH[chan].HS.chanLatest=0;
        
        DepaDataMap_VTT_VT_DL[chan].HS.minEarliest=99999;
        DepaDataMap_VTT_VT_DL[chan].HS.maxLatest=-99999;
        DepaDataMap_VTT_VT_DL[chan].HS.chanEarliest=0;
        DepaDataMap_VTT_VT_DL[chan].HS.chanLatest=0;
        
        DepaDataMap_VTT_DH_VT[chan].HS.minEarliest=99999;
        DepaDataMap_VTT_DH_VT[chan].HS.maxLatest=-99999;
        DepaDataMap_VTT_DH_VT[chan].HS.chanEarliest=0;
        DepaDataMap_VTT_DH_VT[chan].HS.chanLatest=0;
        
        DepaDataMap_VTT_DL_VT[chan].HS.minEarliest=99999;
        DepaDataMap_VTT_DL_VT[chan].HS.maxLatest=-99999;
        DepaDataMap_VTT_DL_VT[chan].HS.chanEarliest=0;
        DepaDataMap_VTT_DL_VT[chan].HS.chanLatest=0;
        
        // initialize perSpear DEPA HV
        DepaDataMap_Norm[chan].HV.minEarliest=99999;
        DepaDataMap_Norm[chan].HV.maxLatest=-99999;
        DepaDataMap_Norm[chan].HV.chanEarliest=0;
        DepaDataMap_Norm[chan].HV.chanLatest=0;

        DepaDataMap_Clk[chan].HV.minEarliest=99999;
        DepaDataMap_Clk[chan].HV.maxLatest=-99999;
        DepaDataMap_Clk[chan].HV.chanEarliest=0;
        DepaDataMap_Clk[chan].HV.chanLatest=0;
        
        DepaDataMap_VTT[chan].HV.minEarliest=99999;
        DepaDataMap_VTT[chan].HV.maxLatest=-99999;
        DepaDataMap_VTT[chan].HV.chanEarliest=0;
        DepaDataMap_VTT[chan].HV.chanLatest=0;

        DepaDataMap_VTT_VT_DH[chan].HV.minEarliest=99999;
        DepaDataMap_VTT_VT_DH[chan].HV.maxLatest=-99999;
        DepaDataMap_VTT_VT_DH[chan].HV.chanEarliest=0;
        DepaDataMap_VTT_VT_DH[chan].HV.chanLatest=0;
        
        DepaDataMap_VTT_VT_DL[chan].HV.minEarliest=99999;
        DepaDataMap_VTT_VT_DL[chan].HV.maxLatest=-99999;
        DepaDataMap_VTT_VT_DL[chan].HV.chanEarliest=0;
        DepaDataMap_VTT_VT_DL[chan].HV.chanLatest=0;
        
        DepaDataMap_VTT_DH_VT[chan].HV.minEarliest=99999;
        DepaDataMap_VTT_DH_VT[chan].HV.maxLatest=-99999;
        DepaDataMap_VTT_DH_VT[chan].HV.chanEarliest=0;
        DepaDataMap_VTT_DH_VT[chan].HV.chanLatest=0;
        
        DepaDataMap_VTT_DL_VT[chan].HV.minEarliest=99999;
        DepaDataMap_VTT_DL_VT[chan].HV.maxLatest=-99999;
        DepaDataMap_VTT_DL_VT[chan].HV.chanEarliest=0;
        DepaDataMap_VTT_DL_VT[chan].HV.chanLatest=0;
        
        // initialize perSpear DEPA SS
        DepaDataMap_Norm[chan].SS.minEarliest=99999;
        DepaDataMap_Norm[chan].SS.maxLatest=-99999;
        DepaDataMap_Norm[chan].SS.chanEarliest=0;
        DepaDataMap_Norm[chan].SS.chanLatest=0;

        DepaDataMap_Clk[chan].SS.minEarliest=99999;
        DepaDataMap_Clk[chan].SS.maxLatest=-99999;
        DepaDataMap_Clk[chan].SS.chanEarliest=0;
        DepaDataMap_Clk[chan].SS.chanLatest=0;
        
        DepaDataMap_VTT[chan].SS.minEarliest=99999;
        DepaDataMap_VTT[chan].SS.maxLatest=-99999;
        DepaDataMap_VTT[chan].SS.chanEarliest=0;
        DepaDataMap_VTT[chan].SS.chanLatest=0;

        DepaDataMap_VTT_VT_DH[chan].SS.minEarliest=99999;
        DepaDataMap_VTT_VT_DH[chan].SS.maxLatest=-99999;
        DepaDataMap_VTT_VT_DH[chan].SS.chanEarliest=0;
        DepaDataMap_VTT_VT_DH[chan].SS.chanLatest=0;
        
        DepaDataMap_VTT_VT_DL[chan].SS.minEarliest=99999;
        DepaDataMap_VTT_VT_DL[chan].SS.maxLatest=-99999;
        DepaDataMap_VTT_VT_DL[chan].SS.chanEarliest=0;
        DepaDataMap_VTT_VT_DL[chan].SS.chanLatest=0;
        
        DepaDataMap_VTT_DH_VT[chan].SS.minEarliest=99999;
        DepaDataMap_VTT_DH_VT[chan].SS.maxLatest=-99999;
        DepaDataMap_VTT_DH_VT[chan].SS.chanEarliest=0;
        DepaDataMap_VTT_DH_VT[chan].SS.chanLatest=0;
        
        DepaDataMap_VTT_DL_VT[chan].SS.minEarliest=99999;
        DepaDataMap_VTT_DL_VT[chan].SS.maxLatest=-99999;
        DepaDataMap_VTT_DL_VT[chan].SS.chanEarliest=0;
        DepaDataMap_VTT_DL_VT[chan].SS.chanLatest=0;
        
        // initialize perPin  DEPA HS
        DepaPPDataMap_Norm[chan].HS.minEarliest=99999;
        DepaPPDataMap_Norm[chan].HS.maxLatest=-99999;
        DepaPPDataMap_Norm[chan].HS.chanEarliest=0;
        DepaPPDataMap_Norm[chan].HS.chanLatest=0;

        DepaPPDataMap_Clk[chan].HS.minEarliest=99999;
        DepaPPDataMap_Clk[chan].HS.maxLatest=-99999;
        DepaPPDataMap_Clk[chan].HS.chanEarliest=0;
        DepaPPDataMap_Clk[chan].HS.chanLatest=0;
        
        DepaPPDataMap_VTT[chan].HS.minEarliest=99999;
        DepaPPDataMap_VTT[chan].HS.maxLatest=-99999;
        DepaPPDataMap_VTT[chan].HS.chanEarliest=0;
        DepaPPDataMap_VTT[chan].HS.chanLatest=0;
        
        DepaPPDataMap_VTT_VT_DH[chan].HS.minEarliest=99999;
        DepaPPDataMap_VTT_VT_DH[chan].HS.maxLatest=-99999;
        DepaPPDataMap_VTT_VT_DH[chan].HS.chanEarliest=0;
        DepaPPDataMap_VTT_VT_DH[chan].HS.chanLatest=0;
        
        DepaPPDataMap_VTT_VT_DL[chan].HS.minEarliest=99999;
        DepaPPDataMap_VTT_VT_DL[chan].HS.maxLatest=-99999;
        DepaPPDataMap_VTT_VT_DL[chan].HS.chanEarliest=0;
        DepaPPDataMap_VTT_VT_DL[chan].HS.chanLatest=0;
        
        DepaPPDataMap_VTT_DH_VT[chan].HS.minEarliest=99999;
        DepaPPDataMap_VTT_DH_VT[chan].HS.maxLatest=-99999;
        DepaPPDataMap_VTT_DH_VT[chan].HS.chanEarliest=0;
        DepaPPDataMap_VTT_DH_VT[chan].HS.chanLatest=0;
        
        DepaPPDataMap_VTT_DL_VT[chan].HS.minEarliest=99999;
        DepaPPDataMap_VTT_DL_VT[chan].HS.maxLatest=-99999;
        DepaPPDataMap_VTT_DL_VT[chan].HS.chanEarliest=0;
        DepaPPDataMap_VTT_DL_VT[chan].HS.chanLatest=0;
        
        // initialize perPin   DEPA HV
        DepaPPDataMap_Norm[chan].HV.minEarliest=99999;
        DepaPPDataMap_Norm[chan].HV.maxLatest=-99999;
        DepaPPDataMap_Norm[chan].HV.chanEarliest=0;
        DepaPPDataMap_Norm[chan].HV.chanLatest=0;

        DepaPPDataMap_Clk[chan].HV.minEarliest=99999;
        DepaPPDataMap_Clk[chan].HV.maxLatest=-99999;
        DepaPPDataMap_Clk[chan].HV.chanEarliest=0;
        DepaPPDataMap_Clk[chan].HV.chanLatest=0;
        
        DepaPPDataMap_VTT[chan].HV.minEarliest=99999;
        DepaPPDataMap_VTT[chan].HV.maxLatest=-99999;
        DepaPPDataMap_VTT[chan].HV.chanEarliest=0;
        DepaPPDataMap_VTT[chan].HV.chanLatest=0;

        DepaPPDataMap_VTT_VT_DH[chan].HV.minEarliest=99999;
        DepaPPDataMap_VTT_VT_DH[chan].HV.maxLatest=-99999;
        DepaPPDataMap_VTT_VT_DH[chan].HV.chanEarliest=0;
        DepaPPDataMap_VTT_VT_DH[chan].HV.chanLatest=0;
        
        DepaPPDataMap_VTT_VT_DL[chan].HV.minEarliest=99999;
        DepaPPDataMap_VTT_VT_DL[chan].HV.maxLatest=-99999;
        DepaPPDataMap_VTT_VT_DL[chan].HV.chanEarliest=0;
        DepaPPDataMap_VTT_VT_DL[chan].HV.chanLatest=0;
        
        DepaPPDataMap_VTT_DH_VT[chan].HV.minEarliest=99999;
        DepaPPDataMap_VTT_DH_VT[chan].HV.maxLatest=-99999;
        DepaPPDataMap_VTT_DH_VT[chan].HV.chanEarliest=0;
        DepaPPDataMap_VTT_DH_VT[chan].HV.chanLatest=0;
        
        DepaPPDataMap_VTT_DL_VT[chan].HV.minEarliest=99999;
        DepaPPDataMap_VTT_DL_VT[chan].HV.maxLatest=-99999;
        DepaPPDataMap_VTT_DL_VT[chan].HV.chanEarliest=0;
        DepaPPDataMap_VTT_DL_VT[chan].HV.chanLatest=0;
        
        // initialize perPin   DEPA SS
        DepaPPDataMap_Norm[chan].SS.minEarliest=99999;
        DepaPPDataMap_Norm[chan].SS.maxLatest=-99999;
        DepaPPDataMap_Norm[chan].SS.chanEarliest=0;
        DepaPPDataMap_Norm[chan].SS.chanLatest=0;

        DepaPPDataMap_Clk[chan].SS.minEarliest=99999;
        DepaPPDataMap_Clk[chan].SS.maxLatest=-99999;
        DepaPPDataMap_Clk[chan].SS.chanEarliest=0;
        DepaPPDataMap_Clk[chan].SS.chanLatest=0;
        
        DepaPPDataMap_VTT[chan].SS.minEarliest=99999;
        DepaPPDataMap_VTT[chan].SS.maxLatest=-99999;
        DepaPPDataMap_VTT[chan].SS.chanEarliest=0;
        DepaPPDataMap_VTT[chan].SS.chanLatest=0;

        DepaPPDataMap_VTT_VT_DH[chan].SS.minEarliest=99999;
        DepaPPDataMap_VTT_VT_DH[chan].SS.maxLatest=-99999;
        DepaPPDataMap_VTT_VT_DH[chan].SS.chanEarliest=0;
        DepaPPDataMap_VTT_VT_DH[chan].SS.chanLatest=0;
        
        DepaPPDataMap_VTT_VT_DL[chan].SS.minEarliest=99999;
        DepaPPDataMap_VTT_VT_DL[chan].SS.maxLatest=-99999;
        DepaPPDataMap_VTT_VT_DL[chan].SS.chanEarliest=0;
        DepaPPDataMap_VTT_VT_DL[chan].SS.chanLatest=0;
        
        DepaPPDataMap_VTT_DH_VT[chan].SS.minEarliest=99999;
        DepaPPDataMap_VTT_DH_VT[chan].SS.maxLatest=-99999;
        DepaPPDataMap_VTT_DH_VT[chan].SS.chanEarliest=0;
        DepaPPDataMap_VTT_DH_VT[chan].SS.chanLatest=0;
        
        DepaPPDataMap_VTT_DL_VT[chan].SS.minEarliest=99999;
        DepaPPDataMap_VTT_DL_VT[chan].SS.maxLatest=-99999;
        DepaPPDataMap_VTT_DL_VT[chan].SS.chanEarliest=0;
        DepaPPDataMap_VTT_DL_VT[chan].SS.chanLatest=0;
        

        // initialize CEPA
        CepaDataMap[chan].minEarliest=99999;
        CepaDataMap[chan].maxLatest=-99999;
        CepaDataMap[chan].chanEarliest=0;
        CepaDataMap[chan].chanLatest=0;

        char buf[8];
        _myitoa(buf,chan);
        Cosmos::Token chanToken(buf); 
        valIncFromFile = calData.timing.by8PinGrpSkewVrf.drvVrf.getElement()[chanToken].getDArray();
        Driveby8Vrf[chan].val0 = valIncFromFile[0];// Rise
        Driveby8Vrf[chan].val1 = valIncFromFile[1];// Fall
        Driveby8Vrf[chan].val2 = valIncFromFile[2];// HV Rise
        Driveby8Vrf[chan].val3 = valIncFromFile[3];// HV Fall
        // cout <<"Chn="<<chan <<" Driveby8Vrf[chan].val0  " <<Driveby8Vrf[chan].val0<<" Driveby8Vrf[chan].val1  " <<Driveby8Vrf[chan].val1<<endl;

        if (firstChan == -111){
            firstChan=chan;
            firstChanVal = Driveby8Vrf[chan].val0;
        }

        //normalize the Drive data to channel 0 Rise.
        Driveby8Vrf[chan].val0 -= firstChanVal;
        Driveby8Vrf[chan].val1 -= firstChanVal;
        Driveby8Vrf[chan].val2 -= firstChanVal;
        Driveby8Vrf[chan].val3 -= firstChanVal;

        valIncFromFile = calData.timing.by8PinGrpSkewVrf.cmpVrf.getElement()[chanToken].getDArray();
        Cmpby8Vrf[chan].val0 = valIncFromFile[0]; // EH
        Cmpby8Vrf[chan].val1 = valIncFromFile[1]; // EL
        Cmpby8Vrf[chan].val2 = valIncFromFile[2]; // EH2
        Cmpby8Vrf[chan].val3 = valIncFromFile[3]; // EL2

        if(debugPrint(2)){
            cout <<"Chn="<<chan <<" After Norm Rise.  " <<Driveby8Vrf[chan].val0<<", Fall " <<Driveby8Vrf[chan].val1
                 <<", HV Rise " <<Driveby8Vrf[chan].val2<<", HVFall " <<Driveby8Vrf[chan].val3<<endl;
            cout <<"Chn="<<chan <<" EH.  " <<Cmpby8Vrf[chan].val0<<", EL " <<Cmpby8Vrf[chan].val1
                 <<", EH2 " <<Cmpby8Vrf[chan].val2<<", EL2 " <<Cmpby8Vrf[chan].val3<<endl;
        }

        // initialize Compare Skew Errors
        errCmpBy8Map[chan].min=99999;
        errCmpBy8Map[chan].max=-99999;
        errCmpBy192Map[chan].min=99999;
        errCmpBy192Map[chan].max=-99999;

    }

    double max_Inst=-99999, min_Inst=99999; // mid point for all channels in the instrument.
    map<int, double>  DriveNorm_by16Chan;
    
    // calculate the adjusted value
    for (utl_IPinMLIter pinIter (thisSlotiPins.Begin()); !pinIter.End(); ++pinIter) {
        int chan = (*pinIter).GetBoardChannel();
        int mod16Ch=(chan&0xfff0);
         // when chNum==0,16,32
        if((chan & 0xF)==0){//0,16,32...
            DriveNorm_by16Chan[mod16Ch]= ((Driveby8Vrf[chan].val0+Driveby8Vrf[chan+8].val0)/2.0);
        }

        if (max_Inst < (Cmpby8Vrf[chan].val0 - DriveNorm_by16Chan[mod16Ch]))
            max_Inst=  Cmpby8Vrf[chan].val0 - DriveNorm_by16Chan[mod16Ch];
        
        if (min_Inst > (Cmpby8Vrf[chan].val0 - DriveNorm_by16Chan[mod16Ch]))
            min_Inst= Cmpby8Vrf[chan].val0 - DriveNorm_by16Chan[mod16Ch];
    }

    double midpoint_by192Chan= (max_Inst + min_Inst)/2.0;

    map<int, double> max_by8Err, min_by8Err; // skew Error by 8.
    for (utl_IPinMLIter pinIter (thisSlotiPins.Begin()); !pinIter.End(); ++pinIter) {
        int chan = (*pinIter).GetBoardChannel();
        max_by8Err[chan]=-99999;
        min_by8Err[chan]=99999;
    }
    double max_by192Err=-99999, min_by192Err=99999; // skew Error by 192.
    
    for (utl_IPinMLIter pinIter (thisSlotiPins.Begin()); !pinIter.End(); ++pinIter) {
        int chan = (*pinIter).GetBoardChannel();
        int mod16Ch=(chan&0xfff0);
        int mod8Ch=(chan&0xfff8);
         // when chNum==0,16,32
        CmpAdjby8Vrf[chan].val0 = Cmpby8Vrf[chan].val0  - DriveNorm_by16Chan[mod16Ch] - midpoint_by192Chan;
        CmpAdjby8Vrf[chan].val1 = Cmpby8Vrf[chan].val1  - DriveNorm_by16Chan[mod16Ch] - midpoint_by192Chan;
        CmpAdjby8Vrf[chan].val2 = Cmpby8Vrf[chan].val2  - DriveNorm_by16Chan[mod16Ch] - midpoint_by192Chan;
        CmpAdjby8Vrf[chan].val3 = Cmpby8Vrf[chan].val3  - DriveNorm_by16Chan[mod16Ch] - midpoint_by192Chan;

        //find the min and max for by8 channel group
        if (min_by8Err[mod8Ch] > CmpAdjby8Vrf[chan].val0)
            min_by8Err[mod8Ch]=CmpAdjby8Vrf[chan].val0;
        if (min_by8Err[mod8Ch] > CmpAdjby8Vrf[chan].val1)
            min_by8Err [mod8Ch]=CmpAdjby8Vrf[chan].val1;
        if (min_by8Err[mod8Ch] > CmpAdjby8Vrf[chan].val2)
            min_by8Err[mod8Ch]=CmpAdjby8Vrf[chan].val2;
        if (min_by8Err[mod8Ch] > CmpAdjby8Vrf[chan].val3)
            min_by8Err[mod8Ch]=CmpAdjby8Vrf[chan].val3;

        if (max_by8Err[mod8Ch] < CmpAdjby8Vrf[chan].val0)
            max_by8Err[mod8Ch]=CmpAdjby8Vrf[chan].val0;
        if (max_by8Err[mod8Ch] < CmpAdjby8Vrf[chan].val1)
            max_by8Err [mod8Ch]=CmpAdjby8Vrf[chan].val1;
        if (max_by8Err[mod8Ch] < CmpAdjby8Vrf[chan].val2)
            max_by8Err[mod8Ch]=CmpAdjby8Vrf[chan].val2;
        if (max_by8Err[mod8Ch] < CmpAdjby8Vrf[chan].val3)
            max_by8Err[mod8Ch]=CmpAdjby8Vrf[chan].val3;

        if (min_by192Err > min_by8Err[mod8Ch])
            min_by192Err =  min_by8Err[mod8Ch];
        if (max_by192Err < max_by8Err[mod8Ch])
            max_by192Err =  max_by8Err[mod8Ch];

   }

    for (utl_IPinMLIter pinIter (thisSlotiPins.Begin()); !pinIter.End(); ++pinIter) {
        int chan = (*pinIter).GetBoardChannel();
        int mod8Ch=(chan&0xfff8);
        
        errCmpBy8Map[chan].min =  min_by8Err[mod8Ch] - CmpAdjby8Vrf[chan].val0;
        errCmpBy8Map[chan].max =  max_by8Err[mod8Ch] - CmpAdjby8Vrf[chan].val0;
        errCmpBy192Map[chan].min = min_by192Err  -CmpAdjby8Vrf[chan].val0;
        errCmpBy192Map[chan].max = max_by192Err  -CmpAdjby8Vrf[chan].val0;
   }
  
}

// should be called per board to datalog the EPA and OTA data
void PSM5_GX1TimingVerifyTest::dlogEPAOTA( const utl_IPinML& thisSlotiPins, int slot)
{

    // Datalog DEPA, CEPA, OTA
    double maxOTA(0.0), minOTA(0.0);
    int  maxOTACh(0), minOTACh(0);
    double mipPt=0.0;

    // the following structs will keep track on the mins and max for all channels.
    //they will get datalogged at the end.
    rawMeasEpaStruct depaBy8NormCombo, depaBy192NormCombo,depaBy8ClkCombo, depaBy192ClkCombo;
    rawMeasEpaStruct depaBy8VttCombo, depaBy8VttCombo_VT_DH, depaBy8VttCombo_VT_DL, depaBy8VttCombo_DH_VT, depaBy8VttCombo_DL_VT;
    rawMeasEpaStruct depaBy192VttCombo, depaBy192VttCombo_VT_DH, depaBy192VttCombo_VT_DL, depaBy192VttCombo_DH_VT, depaBy192VttCombo_DL_VT;
    rawMeasEpaStruct otaBy8NormCombo, otaBy192NormCombo,otaBy8ClkCombo, otaBy192ClkCombo;

    // the following structs will keep track on the mins and max on a per spear (8-channel) grp.
    //they will get datalogged at the end.
    map<int, rawMeasEpaStruct>  depaBy8NormComboPer8Chan, depaBy8ClkComboPer8Chan; 
    map<int, rawMeasEpaStruct>  depaBy8VttComboPer8Chan, depaBy8VttComboPer8Chan_VT_DH, depaBy8VttComboPer8Chan_VT_DL, depaBy8VttComboPer8Chan_DH_VT, depaBy8VttComboPer8Chan_DL_VT;
    map<int, rawMeasEpaStruct>  otaBy8NormComboPer8Chan, otaBy8ClkComboPer8Chan;

    DcvDlogControl::SetStdfEnable(false);
    int cage = slot/FIRST_THCTL_SLOT;

    for (utl_IPinMLIter pinIter (thisSlotiPins.Begin()); !pinIter.End(); ++pinIter) {
        int chan = (*pinIter).GetBoardChannel();
        int mod8Ch=(chan&0xfff8);

        std::string maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_Norm[mod8Ch].HS.chanLatest);
        std::string minPinStr = boost::lexical_cast<std::string>(DepaDataMap_Norm[mod8Ch].HS.chanEarliest);
        string logMsgStr= "Intermediate MIN DEPA 8 channel group. (Norm) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_Norm[mod8Ch].HS.maxLatest +  DepaDataMap_Norm[mod8Ch].HS.minEarliest)/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100, slot, chan, DepaPPDataMap_Norm[chan].HS.minEarliest - mipPt,
                                        expDepaLimit_ClkNormPerSpear, minDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
        
        if ((DepaPPDataMap_Norm[chan].HS.minEarliest - mipPt) < depaBy8NormCombo.HS.minEarliest){
            depaBy8NormCombo.HS.minEarliest=(DepaPPDataMap_Norm[chan].HS.minEarliest - mipPt);
            depaBy8NormCombo.HS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_Norm[chan].HS.minEarliest - mipPt) < depaBy8NormComboPer8Chan[mod8Ch].HS.minEarliest){
            depaBy8NormComboPer8Chan[mod8Ch].HS.minEarliest=(DepaPPDataMap_Norm[chan].HS.minEarliest - mipPt);
            depaBy8NormComboPer8Chan[mod8Ch].HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (Norm) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+110, slot, chan, DepaPPDataMap_Norm[chan].HS.maxLatest - mipPt,
                                        expDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_ClkNormPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());   
 
        if ((DepaPPDataMap_Norm[chan].HS.maxLatest - mipPt) > depaBy8NormCombo.HS.maxLatest){
            depaBy8NormCombo.HS.maxLatest=(DepaPPDataMap_Norm[chan].HS.maxLatest - mipPt);
            depaBy8NormCombo.HS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_Norm[chan].HS.maxLatest - mipPt) > depaBy8NormComboPer8Chan[mod8Ch].HS.maxLatest){
            depaBy8NormComboPer8Chan[mod8Ch].HS.maxLatest=(DepaPPDataMap_Norm[chan].HS.maxLatest - mipPt);
            depaBy8NormComboPer8Chan[mod8Ch].HS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_Norm[mod8Ch].HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_Norm[mod8Ch].HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (Norm) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr ;
        mipPt= (DepaDataMap_Norm[mod8Ch].HV.maxLatest + DepaDataMap_Norm[mod8Ch].HV.minEarliest )/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+120, slot, chan, DepaPPDataMap_Norm[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HV_ClkNormPerSpear, minDepaLimit_HV_ClkNormPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].HV.minEarliest - mipPt) < depaBy8NormCombo.HV.minEarliest){
            depaBy8NormCombo.HV.minEarliest=(DepaPPDataMap_Norm[chan].HV.minEarliest - mipPt);
            depaBy8NormCombo.HV.chanEarliest=chan;
        }
        if ((DepaPPDataMap_Norm[chan].HV.minEarliest - mipPt) < depaBy8NormComboPer8Chan[mod8Ch].HV.minEarliest){
            depaBy8NormComboPer8Chan[mod8Ch].HV.minEarliest=(DepaPPDataMap_Norm[chan].HV.minEarliest - mipPt);
            depaBy8NormComboPer8Chan[mod8Ch].HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (Norm) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr ;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+130, slot, chan, DepaPPDataMap_Norm[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HV_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_HV_ClkNormPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].HV.maxLatest - mipPt) > depaBy8NormCombo.HV.maxLatest){
            depaBy8NormCombo.HV.maxLatest=(DepaPPDataMap_Norm[chan].HV.maxLatest - mipPt);
            depaBy8NormCombo.HV.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_Norm[chan].HV.maxLatest - mipPt) > depaBy8NormComboPer8Chan[mod8Ch].HV.maxLatest){
            depaBy8NormComboPer8Chan[mod8Ch].HV.maxLatest=(DepaPPDataMap_Norm[chan].HV.maxLatest - mipPt);
            depaBy8NormComboPer8Chan[mod8Ch].HV.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_Norm[mod8Ch].SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_Norm[mod8Ch].SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (Norm) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr ;
        mipPt= (DepaDataMap_Norm[mod8Ch].SS.maxLatest + DepaDataMap_Norm[mod8Ch].SS.minEarliest )/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100120, slot, chan, DepaPPDataMap_Norm[chan].SS.minEarliest - mipPt,
                                        expDepaLimit_ClkNormPerSpear, minDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].SS.minEarliest - mipPt) < depaBy8NormCombo.SS.minEarliest){
            depaBy8NormCombo.SS.minEarliest=(DepaPPDataMap_Norm[chan].SS.minEarliest - mipPt);
            depaBy8NormCombo.SS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_Norm[chan].SS.minEarliest - mipPt) < depaBy8NormComboPer8Chan[mod8Ch].SS.minEarliest){
            depaBy8NormComboPer8Chan[mod8Ch].SS.minEarliest=(DepaPPDataMap_Norm[chan].SS.minEarliest - mipPt);
            depaBy8NormComboPer8Chan[mod8Ch].SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (Norm) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr ;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100130, slot, chan, DepaPPDataMap_Norm[chan].SS.maxLatest - mipPt,
                                        expDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_ClkNormPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].SS.maxLatest - mipPt) > depaBy8NormCombo.SS.maxLatest){
            depaBy8NormCombo.SS.maxLatest=(DepaPPDataMap_Norm[chan].SS.maxLatest - mipPt);
            depaBy8NormCombo.SS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_Norm[chan].SS.maxLatest - mipPt) > depaBy8NormComboPer8Chan[mod8Ch].SS.maxLatest){
            depaBy8NormComboPer8Chan[mod8Ch].SS.maxLatest=(DepaPPDataMap_Norm[chan].SS.maxLatest - mipPt);
            depaBy8NormComboPer8Chan[mod8Ch].SS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_Clk[mod8Ch].HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_Clk[mod8Ch].HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (Clock) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_Clk[mod8Ch].HS.maxLatest + DepaDataMap_Clk[mod8Ch].HS.minEarliest)/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+140, slot, chan, DepaPPDataMap_Clk[chan].HS.minEarliest - mipPt,
                                        expDepaLimit_ClkNormPerSpear, minDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());    

        if ((DepaPPDataMap_Clk[chan].HS.minEarliest - mipPt) < depaBy8ClkCombo.HS.minEarliest){
            depaBy8ClkCombo.HS.minEarliest=(DepaPPDataMap_Clk[chan].HS.minEarliest - mipPt);
            depaBy8ClkCombo.HS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_Clk[chan].HS.minEarliest - mipPt) < depaBy8ClkComboPer8Chan[mod8Ch].HS.minEarliest){
            depaBy8ClkComboPer8Chan[mod8Ch].HS.minEarliest=(DepaPPDataMap_Clk[chan].HS.minEarliest - mipPt);
            depaBy8ClkComboPer8Chan[mod8Ch].HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (Clock) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+150, slot, chan, DepaPPDataMap_Clk[chan].HS.maxLatest - mipPt,
                                        expDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_ClkNormPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
        if ((DepaPPDataMap_Clk[chan].HS.maxLatest - mipPt) > depaBy8ClkCombo.HS.maxLatest){
            depaBy8ClkCombo.HS.maxLatest=(DepaPPDataMap_Clk[chan].HS.maxLatest - mipPt);
            depaBy8ClkCombo.HS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_Clk[chan].HS.maxLatest - mipPt) > depaBy8ClkComboPer8Chan[mod8Ch].HS.maxLatest){
            depaBy8ClkComboPer8Chan[mod8Ch].HS.maxLatest=(DepaPPDataMap_Clk[chan].HS.maxLatest - mipPt);
            depaBy8ClkComboPer8Chan[mod8Ch].HS.chanLatest=chan;
        }


        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_Clk[mod8Ch].HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_Clk[mod8Ch].HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (Clock) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_Clk[mod8Ch].HV.maxLatest + DepaDataMap_Clk[mod8Ch].HV.minEarliest )/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+160, slot, chan, DepaPPDataMap_Clk[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HV_ClkNormPerSpear, minDepaLimit_HV_ClkNormPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Clk[chan].HV.minEarliest - mipPt) < depaBy8ClkCombo.HV.minEarliest){
            depaBy8ClkCombo.HV.minEarliest=(DepaPPDataMap_Clk[chan].HV.minEarliest - mipPt);
            depaBy8ClkCombo.HV.chanEarliest=chan;
        }
        if ((DepaPPDataMap_Clk[chan].HV.minEarliest - mipPt) < depaBy8ClkComboPer8Chan[mod8Ch].HV.minEarliest){
            depaBy8ClkComboPer8Chan[mod8Ch].HV.minEarliest=(DepaPPDataMap_Clk[chan].HV.minEarliest - mipPt);
            depaBy8ClkComboPer8Chan[mod8Ch].HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (Clock) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+170, slot, chan, DepaPPDataMap_Clk[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HV_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_HV_ClkNormPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Clk[chan].HV.maxLatest - mipPt) > depaBy8ClkCombo.HV.maxLatest){
            depaBy8ClkCombo.HV.maxLatest=(DepaPPDataMap_Clk[chan].HV.maxLatest - mipPt);
            depaBy8ClkCombo.HV.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_Clk[chan].HV.maxLatest - mipPt) > depaBy8ClkComboPer8Chan[mod8Ch].HV.maxLatest){
            depaBy8ClkComboPer8Chan[mod8Ch].HV.maxLatest=(DepaPPDataMap_Clk[chan].HV.maxLatest - mipPt);
            depaBy8ClkComboPer8Chan[mod8Ch].HV.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_Clk[mod8Ch].SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_Clk[mod8Ch].SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (Clock) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_Clk[mod8Ch].SS.maxLatest + DepaDataMap_Clk[mod8Ch].SS.minEarliest )/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100160, slot, chan, DepaPPDataMap_Clk[chan].SS.minEarliest - mipPt,
                                        expDepaLimit_ClkNormPerSpear, minDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Clk[chan].SS.minEarliest - mipPt) < depaBy8ClkCombo.SS.minEarliest){
            depaBy8ClkCombo.SS.minEarliest=(DepaPPDataMap_Clk[chan].SS.minEarliest - mipPt);
            depaBy8ClkCombo.SS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_Clk[chan].SS.minEarliest - mipPt) < depaBy8ClkComboPer8Chan[mod8Ch].SS.minEarliest){
            depaBy8ClkComboPer8Chan[mod8Ch].SS.minEarliest=(DepaPPDataMap_Clk[chan].SS.minEarliest - mipPt);
            depaBy8ClkComboPer8Chan[mod8Ch].SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (Clock) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100170, slot, chan, DepaPPDataMap_Clk[chan].SS.maxLatest - mipPt,
                                        expDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_ClkNormPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Clk[chan].SS.maxLatest - mipPt) > depaBy8ClkCombo.SS.maxLatest){
            depaBy8ClkCombo.SS.maxLatest=(DepaPPDataMap_Clk[chan].SS.maxLatest - mipPt);
            depaBy8ClkCombo.SS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_Clk[chan].SS.maxLatest - mipPt) > depaBy8ClkComboPer8Chan[mod8Ch].SS.maxLatest){
            depaBy8ClkComboPer8Chan[mod8Ch].SS.maxLatest=(DepaPPDataMap_Clk[chan].SS.maxLatest - mipPt);
            depaBy8ClkComboPer8Chan[mod8Ch].SS.chanLatest=chan;
        }

 

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT[mod8Ch].HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT[mod8Ch].HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt=(DepaDataMap_VTT[mod8Ch].HS.maxLatest + DepaDataMap_VTT[mod8Ch].HS.minEarliest )/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+180, slot, chan, DepaPPDataMap_VTT[chan].HS.minEarliest - mipPt,
                                        expDepaLimitPerSpear, minDepaLimitPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT[chan].HS.minEarliest - mipPt) < depaBy8VttCombo.HS.minEarliest){
            depaBy8VttCombo.HS.minEarliest=(DepaPPDataMap_VTT[chan].HS.minEarliest - mipPt);
            depaBy8VttCombo.HS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT[chan].HS.minEarliest - mipPt) < depaBy8VttComboPer8Chan[mod8Ch].HS.minEarliest){
            depaBy8VttComboPer8Chan[mod8Ch].HS.minEarliest=(DepaPPDataMap_VTT[chan].HS.minEarliest - mipPt);
            depaBy8VttComboPer8Chan[mod8Ch].HS.chanEarliest=chan;
        }


        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+190, slot, chan, DepaPPDataMap_VTT[chan].HS.maxLatest - mipPt,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT[chan].HS.maxLatest - mipPt) > depaBy8VttCombo.HS.maxLatest){
            depaBy8VttCombo.HS.maxLatest=(DepaPPDataMap_VTT[chan].HS.maxLatest - mipPt);
            depaBy8VttCombo.HS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT[chan].HS.maxLatest - mipPt) > depaBy8VttComboPer8Chan[mod8Ch].HS.maxLatest){
            depaBy8VttComboPer8Chan[mod8Ch].HS.maxLatest=(DepaPPDataMap_VTT[chan].HS.maxLatest - mipPt);
            depaBy8VttComboPer8Chan[mod8Ch].HS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT[mod8Ch].HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT[mod8Ch].HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_VTT[mod8Ch].HV.maxLatest + DepaDataMap_VTT[mod8Ch].HV.minEarliest )/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+200, slot, chan, DepaPPDataMap_VTT[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HVPerSpear, minDepaLimit_HVPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT[chan].HV.minEarliest - mipPt) < depaBy8VttCombo.HV.minEarliest){
            depaBy8VttCombo.HV.minEarliest=(DepaPPDataMap_VTT[chan].HV.minEarliest - mipPt);
            depaBy8VttCombo.HV.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT[chan].HV.minEarliest - mipPt) < depaBy8VttComboPer8Chan[mod8Ch].HV.minEarliest){
            depaBy8VttComboPer8Chan[mod8Ch].HV.minEarliest=(DepaPPDataMap_VTT[chan].HV.minEarliest - mipPt);
            depaBy8VttComboPer8Chan[mod8Ch].HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+210, slot, chan, DepaPPDataMap_VTT[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HVPerSpear, TR_NO_FLOAT, maxDepaLimit_HVPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT[chan].HV.maxLatest - mipPt) > depaBy8VttCombo.HV.maxLatest){
            depaBy8VttCombo.HV.maxLatest=(DepaPPDataMap_VTT[chan].HV.maxLatest - mipPt);
            depaBy8VttCombo.HV.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT[chan].HV.maxLatest - mipPt) > depaBy8VttComboPer8Chan[mod8Ch].HV.maxLatest){
            depaBy8VttComboPer8Chan[mod8Ch].HV.maxLatest=(DepaPPDataMap_VTT[chan].HV.maxLatest - mipPt);
            depaBy8VttComboPer8Chan[mod8Ch].HV.chanLatest=chan;
        }



        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT[mod8Ch].SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT[mod8Ch].SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_VTT[mod8Ch].SS.maxLatest + DepaDataMap_VTT[mod8Ch].SS.minEarliest )/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100200, slot, chan, DepaPPDataMap_VTT[chan].SS.minEarliest - mipPt,
                                        expDepaLimitPerSpear, minDepaLimitPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT[chan].SS.minEarliest - mipPt) < depaBy8VttCombo.SS.minEarliest){
            depaBy8VttCombo.SS.minEarliest=(DepaPPDataMap_VTT[chan].SS.minEarliest - mipPt);
            depaBy8VttCombo.SS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT[chan].SS.minEarliest - mipPt) < depaBy8VttComboPer8Chan[mod8Ch].SS.minEarliest){
            depaBy8VttComboPer8Chan[mod8Ch].SS.minEarliest=(DepaPPDataMap_VTT[chan].SS.minEarliest - mipPt);
            depaBy8VttComboPer8Chan[mod8Ch].SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100210, slot, chan, DepaPPDataMap_VTT[chan].SS.maxLatest - mipPt,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT[chan].SS.maxLatest - mipPt) > depaBy8VttCombo.SS.maxLatest){
            depaBy8VttCombo.SS.maxLatest=(DepaPPDataMap_VTT[chan].SS.maxLatest - mipPt);
            depaBy8VttCombo.SS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT[chan].SS.maxLatest - mipPt) > depaBy8VttComboPer8Chan[mod8Ch].SS.maxLatest){
            depaBy8VttComboPer8Chan[mod8Ch].SS.maxLatest=(DepaPPDataMap_VTT[chan].SS.maxLatest - mipPt);
            depaBy8VttComboPer8Chan[mod8Ch].SS.chanLatest=chan;
        }

        ///////////////////////////////////////////////////// _VT_DH /////////////////////

        double DrvMidPtHS((DepaDataMap_Norm[mod8Ch].HS.maxLatest +  DepaDataMap_Norm[mod8Ch].HS.minEarliest)/2.0);
        double DrvMidPtHV((DepaDataMap_Norm[mod8Ch].HV.maxLatest +  DepaDataMap_Norm[mod8Ch].HV.minEarliest)/2.0);
        double DrvMidPtSS((DepaDataMap_Norm[mod8Ch].SS.maxLatest +  DepaDataMap_Norm[mod8Ch].SS.minEarliest)/2.0);

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_VT_DH[mod8Ch].HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_VT_DH[mod8Ch].HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge_VT_DH) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt=(DepaDataMap_VTT_VT_DH[mod8Ch].HS.maxLatest + DepaDataMap_VTT_VT_DH[mod8Ch].HS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+212, slot, chan, DepaPPDataMap_VTT_VT_DH[chan].HS.minEarliest - mipPt,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DH[chan].HS.minEarliest - mipPt) < depaBy8VttCombo_VT_DH.HS.minEarliest){
            depaBy8VttCombo_VT_DH.HS.minEarliest=(DepaPPDataMap_VTT_VT_DH[chan].HS.minEarliest - mipPt);
            depaBy8VttCombo_VT_DH.HS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT_VT_DH[chan].HS.minEarliest - mipPt) < depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HS.minEarliest){
            depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HS.minEarliest=(DepaPPDataMap_VTT_VT_DH[chan].HS.minEarliest - mipPt);
            depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HS.chanEarliest=chan;
        }


        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge_VT_DH) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+214, slot, chan, DepaPPDataMap_VTT_VT_DH[chan].HS.maxLatest - mipPt,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DH[chan].HS.maxLatest - mipPt) > depaBy8VttCombo_VT_DH.HS.maxLatest){
            depaBy8VttCombo_VT_DH.HS.maxLatest=(DepaPPDataMap_VTT_VT_DH[chan].HS.maxLatest - mipPt);
            depaBy8VttCombo_VT_DH.HS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT_VT_DH[chan].HS.maxLatest - mipPt) > depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HS.maxLatest){
            depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HS.maxLatest=(DepaPPDataMap_VTT_VT_DH[chan].HS.maxLatest - mipPt);
            depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_VT_DH[mod8Ch].HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_VT_DH[mod8Ch].HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge_VT_DH) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_VTT_VT_DH[mod8Ch].HV.maxLatest + DepaDataMap_VTT_VT_DH[mod8Ch].HV.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHV);

        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+216, slot, chan, DepaPPDataMap_VTT_VT_DH[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HVPerSpear, TR_NO_FLOAT, maxDepaLimit_HVPerSpear,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DH[chan].HV.minEarliest - mipPt) < depaBy8VttCombo_VT_DH.HV.minEarliest){
            depaBy8VttCombo_VT_DH.HV.minEarliest=(DepaPPDataMap_VTT_VT_DH[chan].HV.minEarliest - mipPt);
            depaBy8VttCombo_VT_DH.HV.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT_VT_DH[chan].HV.minEarliest - mipPt) < depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HV.minEarliest){
            depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HV.minEarliest=(DepaPPDataMap_VTT_VT_DH[chan].HV.minEarliest - mipPt);
            depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge_VT_DH) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+218, slot, chan, DepaPPDataMap_VTT_VT_DH[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HVPerSpear, TR_NO_FLOAT, maxDepaLimit_HVPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DH[chan].HV.maxLatest - mipPt) > depaBy8VttCombo_VT_DH.HV.maxLatest){
            depaBy8VttCombo_VT_DH.HV.maxLatest=(DepaPPDataMap_VTT_VT_DH[chan].HV.maxLatest - mipPt);
            depaBy8VttCombo_VT_DH.HV.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT_VT_DH[chan].HV.maxLatest - mipPt) > depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HV.maxLatest){
            depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HV.maxLatest=(DepaPPDataMap_VTT_VT_DH[chan].HV.maxLatest - mipPt);
            depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HV.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_VT_DH[mod8Ch].SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_VT_DH[mod8Ch].SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge_VT_DH) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_VTT_VT_DH[mod8Ch].SS.maxLatest + DepaDataMap_VTT_VT_DH[mod8Ch].SS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtSS);

        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100216, slot, chan, DepaPPDataMap_VTT_VT_DH[chan].SS.minEarliest - mipPt,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DH[chan].SS.minEarliest - mipPt) < depaBy8VttCombo_VT_DH.SS.minEarliest){
            depaBy8VttCombo_VT_DH.SS.minEarliest=(DepaPPDataMap_VTT_VT_DH[chan].SS.minEarliest - mipPt);
            depaBy8VttCombo_VT_DH.SS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT_VT_DH[chan].SS.minEarliest - mipPt) < depaBy8VttComboPer8Chan_VT_DH[mod8Ch].SS.minEarliest){
            depaBy8VttComboPer8Chan_VT_DH[mod8Ch].SS.minEarliest=(DepaPPDataMap_VTT_VT_DH[chan].SS.minEarliest - mipPt);
            depaBy8VttComboPer8Chan_VT_DH[mod8Ch].SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge_VT_DH) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100218, slot, chan, DepaPPDataMap_VTT_VT_DH[chan].SS.maxLatest - mipPt,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DH[chan].SS.maxLatest - mipPt) > depaBy8VttCombo_VT_DH.SS.maxLatest){
            depaBy8VttCombo_VT_DH.SS.maxLatest=(DepaPPDataMap_VTT_VT_DH[chan].SS.maxLatest - mipPt);
            depaBy8VttCombo_VT_DH.SS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT_VT_DH[chan].SS.maxLatest - mipPt) > depaBy8VttComboPer8Chan_VT_DH[mod8Ch].SS.maxLatest){
            depaBy8VttComboPer8Chan_VT_DH[mod8Ch].SS.maxLatest=(DepaPPDataMap_VTT_VT_DH[chan].SS.maxLatest - mipPt);
            depaBy8VttComboPer8Chan_VT_DH[mod8Ch].SS.chanLatest=chan;
        }

        ///////////////////////////////////////////////////// _VT_DL /////////////////////

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_VT_DL[mod8Ch].HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_VT_DL[mod8Ch].HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge_VT_DL) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt=(DepaDataMap_VTT_VT_DL[mod8Ch].HS.maxLatest + DepaDataMap_VTT_VT_DL[mod8Ch].HS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+222, slot, chan, DepaPPDataMap_VTT_VT_DL[chan].HS.minEarliest - mipPt,
                                        expDepaLimitPerSpear, minDepaLimitPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DL[chan].HS.minEarliest - mipPt) < depaBy8VttCombo_VT_DL.HS.minEarliest){
            depaBy8VttCombo_VT_DL.HS.minEarliest=(DepaPPDataMap_VTT_VT_DL[chan].HS.minEarliest - mipPt);
            depaBy8VttCombo_VT_DL.HS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT_VT_DL[chan].HS.minEarliest - mipPt) < depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HS.minEarliest){
            depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HS.minEarliest=(DepaPPDataMap_VTT_VT_DL[chan].HS.minEarliest - mipPt);
            depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge_VT_DL) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+224, slot, chan, DepaPPDataMap_VTT_VT_DL[chan].HS.maxLatest - mipPt,
                                        expDepaLimitPerSpear, minDepaLimitPerSpear, TR_NO_FLOAT,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DL[chan].HS.maxLatest - mipPt) > depaBy8VttCombo_VT_DL.HS.maxLatest){
            depaBy8VttCombo_VT_DL.HS.maxLatest=(DepaPPDataMap_VTT_VT_DL[chan].HS.maxLatest - mipPt);
            depaBy8VttCombo_VT_DL.HS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT_VT_DL[chan].HS.maxLatest - mipPt) > depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HS.maxLatest){
            depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HS.maxLatest=(DepaPPDataMap_VTT_VT_DL[chan].HS.maxLatest - mipPt);
            depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HS.chanLatest=chan;
        }


        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_VT_DL[mod8Ch].HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_VT_DL[mod8Ch].HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge_VT_DL) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_VTT_VT_DL[mod8Ch].HV.maxLatest + DepaDataMap_VTT_VT_DL[mod8Ch].HV.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHV);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+226, slot, chan, DepaPPDataMap_VTT_VT_DL[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HVPerSpear, minDepaLimit_HVPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DL[chan].HV.minEarliest - mipPt) < depaBy8VttCombo_VT_DL.HV.minEarliest){
            depaBy8VttCombo_VT_DL.HV.minEarliest=(DepaPPDataMap_VTT_VT_DL[chan].HV.minEarliest - mipPt);
            depaBy8VttCombo_VT_DL.HV.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT_VT_DL[chan].HV.minEarliest - mipPt) < depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HV.minEarliest){
            depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HV.minEarliest=(DepaPPDataMap_VTT_VT_DL[chan].HV.minEarliest - mipPt);
            depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge_VT_DL) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+228, slot, chan, DepaPPDataMap_VTT_VT_DL[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HVPerSpear, minDepaLimit_HVPerSpear, TR_NO_FLOAT,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DL[chan].HV.maxLatest - mipPt) > depaBy8VttCombo_VT_DL.HV.maxLatest){
            depaBy8VttCombo_VT_DL.HV.maxLatest=(DepaPPDataMap_VTT_VT_DL[chan].HV.maxLatest - mipPt);
            depaBy8VttCombo_VT_DL.HV.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT_VT_DL[chan].HV.maxLatest - mipPt) > depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HV.maxLatest){
            depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HV.maxLatest=(DepaPPDataMap_VTT_VT_DL[chan].HV.maxLatest - mipPt);
            depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HV.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_VT_DL[mod8Ch].SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_VT_DL[mod8Ch].SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge_VT_DL) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_VTT_VT_DL[mod8Ch].SS.maxLatest + DepaDataMap_VTT_VT_DL[mod8Ch].SS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtSS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100226, slot, chan, DepaPPDataMap_VTT_VT_DL[chan].SS.minEarliest - mipPt,
                                        expDepaLimitPerSpear, minDepaLimitPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DL[chan].SS.minEarliest - mipPt) < depaBy8VttCombo_VT_DL.SS.minEarliest){
            depaBy8VttCombo_VT_DL.SS.minEarliest=(DepaPPDataMap_VTT_VT_DL[chan].SS.minEarliest - mipPt);
            depaBy8VttCombo_VT_DL.SS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT_VT_DL[chan].SS.minEarliest - mipPt) < depaBy8VttComboPer8Chan_VT_DL[mod8Ch].SS.minEarliest){
            depaBy8VttComboPer8Chan_VT_DL[mod8Ch].SS.minEarliest=(DepaPPDataMap_VTT_VT_DL[chan].SS.minEarliest - mipPt);
            depaBy8VttComboPer8Chan_VT_DL[mod8Ch].SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge_VT_DL) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100228, slot, chan, DepaPPDataMap_VTT_VT_DL[chan].SS.maxLatest - mipPt,
                                        expDepaLimitPerSpear, minDepaLimitPerSpear, TR_NO_FLOAT,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DL[chan].SS.maxLatest - mipPt) > depaBy8VttCombo_VT_DL.SS.maxLatest){
            depaBy8VttCombo_VT_DL.SS.maxLatest=(DepaPPDataMap_VTT_VT_DL[chan].SS.maxLatest - mipPt);
            depaBy8VttCombo_VT_DL.SS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT_VT_DL[chan].SS.maxLatest - mipPt) > depaBy8VttComboPer8Chan_VT_DL[mod8Ch].SS.maxLatest){
            depaBy8VttComboPer8Chan_VT_DL[mod8Ch].SS.maxLatest=(DepaPPDataMap_VTT_VT_DL[chan].SS.maxLatest - mipPt);
            depaBy8VttComboPer8Chan_VT_DL[mod8Ch].SS.chanLatest=chan;
        }

        ///////////////////////////////////////////////////// _DH_VT /////////////////////

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_DH_VT[mod8Ch].HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_DH_VT[mod8Ch].HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge_DH_VT) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt=(DepaDataMap_VTT_DH_VT[mod8Ch].HS.maxLatest + DepaDataMap_VTT_DH_VT[mod8Ch].HS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+232, slot, chan, DepaPPDataMap_VTT_DH_VT[chan].HS.minEarliest - mipPt,
                                        expDepaLimitPerSpear, minDepaLimitPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DH_VT[chan].HS.minEarliest - mipPt) < depaBy8VttCombo_DH_VT.HS.minEarliest){
            depaBy8VttCombo_DH_VT.HS.minEarliest=(DepaPPDataMap_VTT_DH_VT[chan].HS.minEarliest - mipPt);
            depaBy8VttCombo_DH_VT.HS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT_DH_VT[chan].HS.minEarliest - mipPt) < depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HS.minEarliest){
            depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HS.minEarliest=(DepaPPDataMap_VTT_DH_VT[chan].HS.minEarliest - mipPt);
            depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge_DH_VT) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+234, slot, chan, DepaPPDataMap_VTT_DH_VT[chan].HS.maxLatest - mipPt,
                                        expDepaLimitPerSpear, minDepaLimitPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DH_VT[chan].HS.maxLatest - mipPt) > depaBy8VttCombo_DH_VT.HS.maxLatest){
            depaBy8VttCombo_DH_VT.HS.maxLatest=(DepaPPDataMap_VTT_DH_VT[chan].HS.maxLatest - mipPt);
            depaBy8VttCombo_DH_VT.HS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT_DH_VT[chan].HS.maxLatest - mipPt) > depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HS.maxLatest){
            depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HS.maxLatest=(DepaPPDataMap_VTT_DH_VT[chan].HS.maxLatest - mipPt);
            depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_DH_VT[mod8Ch].HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_DH_VT[mod8Ch].HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge_DH_VT) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_VTT_DH_VT[mod8Ch].HV.maxLatest + DepaDataMap_VTT_DH_VT[mod8Ch].HV.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHV);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+236, slot, chan, DepaPPDataMap_VTT_DH_VT[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HVPerSpear, minDepaLimit_HVPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DH_VT[chan].HV.minEarliest - mipPt) < depaBy8VttCombo_DH_VT.HV.minEarliest){
            depaBy8VttCombo_DH_VT.HV.minEarliest=(DepaPPDataMap_VTT_DH_VT[chan].HV.minEarliest - mipPt);
            depaBy8VttCombo_DH_VT.HV.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT_DH_VT[chan].HV.minEarliest - mipPt) < depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HV.minEarliest){
            depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HV.minEarliest=(DepaPPDataMap_VTT_DH_VT[chan].HV.minEarliest - mipPt);
            depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge_DH_VT) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+238, slot, chan, DepaPPDataMap_VTT_DH_VT[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HVPerSpear, minDepaLimit_HVPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DH_VT[chan].HV.maxLatest - mipPt) > depaBy8VttCombo_DH_VT.HV.maxLatest){
            depaBy8VttCombo_DH_VT.HV.maxLatest=(DepaPPDataMap_VTT_DH_VT[chan].HV.maxLatest - mipPt);
            depaBy8VttCombo_DH_VT.HV.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT_DH_VT[chan].HV.maxLatest - mipPt) > depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HV.maxLatest){
            depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HV.maxLatest=(DepaPPDataMap_VTT_DH_VT[chan].HV.maxLatest - mipPt);
            depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HV.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_DH_VT[mod8Ch].SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_DH_VT[mod8Ch].SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge_DH_VT) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_VTT_DH_VT[mod8Ch].SS.maxLatest + DepaDataMap_VTT_DH_VT[mod8Ch].SS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtSS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100236, slot, chan, DepaPPDataMap_VTT_DH_VT[chan].SS.minEarliest - mipPt,
                                        expDepaLimitPerSpear, minDepaLimitPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DH_VT[chan].SS.minEarliest - mipPt) < depaBy8VttCombo_DH_VT.SS.minEarliest){
            depaBy8VttCombo_DH_VT.SS.minEarliest=(DepaPPDataMap_VTT_DH_VT[chan].SS.minEarliest - mipPt);
            depaBy8VttCombo_DH_VT.SS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT_DH_VT[chan].SS.minEarliest - mipPt) < depaBy8VttComboPer8Chan_DH_VT[mod8Ch].SS.minEarliest){
            depaBy8VttComboPer8Chan_DH_VT[mod8Ch].SS.minEarliest=(DepaPPDataMap_VTT_DH_VT[chan].SS.minEarliest - mipPt);
            depaBy8VttComboPer8Chan_DH_VT[mod8Ch].SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge_DH_VT) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100238, slot, chan, DepaPPDataMap_VTT_DH_VT[chan].SS.maxLatest - mipPt,
                                        expDepaLimitPerSpear, minDepaLimitPerSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DH_VT[chan].SS.maxLatest - mipPt) > depaBy8VttCombo_DH_VT.SS.maxLatest){
            depaBy8VttCombo_DH_VT.SS.maxLatest=(DepaPPDataMap_VTT_DH_VT[chan].SS.maxLatest - mipPt);
            depaBy8VttCombo_DH_VT.SS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT_DH_VT[chan].SS.maxLatest - mipPt) > depaBy8VttComboPer8Chan_DH_VT[mod8Ch].SS.maxLatest){
            depaBy8VttComboPer8Chan_DH_VT[mod8Ch].SS.maxLatest=(DepaPPDataMap_VTT_DH_VT[chan].SS.maxLatest - mipPt);
            depaBy8VttComboPer8Chan_DH_VT[mod8Ch].SS.chanLatest=chan;
        }

        ///////////////////////////////////////////////////// _DL_VT /////////////////////

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_DL_VT[mod8Ch].HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_DL_VT[mod8Ch].HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge_DL_VT) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt=(DepaDataMap_VTT_DL_VT[mod8Ch].HS.maxLatest + DepaDataMap_VTT_DL_VT[mod8Ch].HS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+242, slot, chan, DepaPPDataMap_VTT_DL_VT[chan].HS.minEarliest - mipPt,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DL_VT[chan].HS.minEarliest - mipPt) < depaBy8VttCombo_DL_VT.HS.minEarliest){
            depaBy8VttCombo_DL_VT.HS.minEarliest=(DepaPPDataMap_VTT_DL_VT[chan].HS.minEarliest - mipPt);
            depaBy8VttCombo_DL_VT.HS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT_DL_VT[chan].HS.minEarliest - mipPt) < depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HS.minEarliest){
            depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HS.minEarliest=(DepaPPDataMap_VTT_DL_VT[chan].HS.minEarliest - mipPt);
            depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HS.chanEarliest=chan;
        }


        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge_DL_VT) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+244, slot, chan, DepaPPDataMap_VTT_DL_VT[chan].HS.maxLatest - mipPt,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DL_VT[chan].HS.maxLatest - mipPt) > depaBy8VttCombo_DL_VT.HS.maxLatest){
            depaBy8VttCombo_DL_VT.HS.maxLatest=(DepaPPDataMap_VTT_DL_VT[chan].HS.maxLatest - mipPt);
            depaBy8VttCombo_DL_VT.HS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT_DL_VT[chan].HS.maxLatest - mipPt) > depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HS.maxLatest){
            depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HS.maxLatest=(DepaPPDataMap_VTT_DL_VT[chan].HS.maxLatest - mipPt);
            depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_DL_VT[mod8Ch].HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_DL_VT[mod8Ch].HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge_DL_VT) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_VTT_DL_VT[mod8Ch].HV.maxLatest + DepaDataMap_VTT_DL_VT[mod8Ch].HV.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHV);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+246, slot, chan, DepaPPDataMap_VTT_DL_VT[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HVPerSpear, TR_NO_FLOAT, maxDepaLimit_HVPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DL_VT[chan].HV.minEarliest - mipPt) < depaBy8VttCombo_DL_VT.HV.minEarliest){
            depaBy8VttCombo_DL_VT.HV.minEarliest=(DepaPPDataMap_VTT_DL_VT[chan].HV.minEarliest - mipPt);
            depaBy8VttCombo_DL_VT.HV.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT_DL_VT[chan].HV.minEarliest - mipPt) < depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HV.minEarliest){
            depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HV.minEarliest=(DepaPPDataMap_VTT_DL_VT[chan].HV.minEarliest - mipPt);
            depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge_DL_VT) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+248, slot, chan, DepaPPDataMap_VTT_DL_VT[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HVPerSpear, TR_NO_FLOAT, maxDepaLimit_HVPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DL_VT[chan].HV.maxLatest - mipPt) > depaBy8VttCombo_DL_VT.HV.maxLatest){
            depaBy8VttCombo_DL_VT.HV.maxLatest=(DepaPPDataMap_VTT_DL_VT[chan].HV.maxLatest - mipPt);
            depaBy8VttCombo_DL_VT.HV.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT_DL_VT[chan].HV.maxLatest - mipPt) > depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HV.maxLatest){
            depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HV.maxLatest=(DepaPPDataMap_VTT_DL_VT[chan].HV.maxLatest - mipPt);
            depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HV.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_DL_VT[mod8Ch].SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaDataMap_VTT_DL_VT[mod8Ch].SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 8 channel group. (IO Edge_DL_VT) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaDataMap_VTT_DL_VT[mod8Ch].SS.maxLatest + DepaDataMap_VTT_DL_VT[mod8Ch].SS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtSS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100246, slot, chan, DepaPPDataMap_VTT_DL_VT[chan].SS.minEarliest - mipPt,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DL_VT[chan].SS.minEarliest - mipPt) < depaBy8VttCombo_DL_VT.SS.minEarliest){
            depaBy8VttCombo_DL_VT.SS.minEarliest=(DepaPPDataMap_VTT_DL_VT[chan].SS.minEarliest - mipPt);
            depaBy8VttCombo_DL_VT.SS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_VTT_DL_VT[chan].SS.minEarliest - mipPt) < depaBy8VttComboPer8Chan_DL_VT[mod8Ch].SS.minEarliest){
            depaBy8VttComboPer8Chan_DL_VT[mod8Ch].SS.minEarliest=(DepaPPDataMap_VTT_DL_VT[chan].SS.minEarliest - mipPt);
            depaBy8VttComboPer8Chan_DL_VT[mod8Ch].SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 8 channel group. (IO Edge_DL_VT) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100248, slot, chan, DepaPPDataMap_VTT_DL_VT[chan].SS.maxLatest - mipPt,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DL_VT[chan].SS.maxLatest - mipPt) > depaBy8VttCombo_DL_VT.SS.maxLatest){
            depaBy8VttCombo_DL_VT.SS.maxLatest=(DepaPPDataMap_VTT_DL_VT[chan].SS.maxLatest - mipPt);
            depaBy8VttCombo_DL_VT.SS.chanLatest=chan;
        }

        //keep track of the max only for the by8 channel.
        if ((DepaPPDataMap_VTT_DL_VT[chan].SS.maxLatest - mipPt) > depaBy8VttComboPer8Chan_DL_VT[mod8Ch].SS.maxLatest){
            depaBy8VttComboPer8Chan_DL_VT[mod8Ch].SS.maxLatest=(DepaPPDataMap_VTT_DL_VT[chan].SS.maxLatest - mipPt);
            depaBy8VttComboPer8Chan_DL_VT[mod8Ch].SS.chanLatest=chan;
        }

        /////////////////////////////////////////////

        // 192 pin Depa
        maxPinStr = boost::lexical_cast<std::string>(DepaData_Norm.HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_Norm.HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (Norm) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr ;
        mipPt= (DepaData_Norm.HS.maxLatest +  DepaData_Norm.HS.minEarliest)/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+275, slot, chan, DepaPPDataMap_Norm[chan].HS.minEarliest - mipPt,
                                        expDepaLimit_ClkNorm, minDepaLimit_ClkNorm, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());    
        
        if ((DepaPPDataMap_Norm[chan].HS.minEarliest - mipPt) < depaBy192NormCombo.HS.minEarliest){
            depaBy192NormCombo.HS.minEarliest=(DepaPPDataMap_Norm[chan].HS.minEarliest - mipPt);
            depaBy192NormCombo.HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (Norm) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr ;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+280, slot, chan, DepaPPDataMap_Norm[chan].HS.maxLatest - mipPt,
                                        expDepaLimit_ClkNorm, TR_NO_FLOAT, maxDepaLimit_ClkNorm, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());  

        if ((DepaPPDataMap_Norm[chan].HS.maxLatest - mipPt) > depaBy192NormCombo.HS.maxLatest){
            depaBy192NormCombo.HS.maxLatest=(DepaPPDataMap_Norm[chan].HS.maxLatest - mipPt);
            depaBy192NormCombo.HS.chanLatest=chan;
        }
    
        maxPinStr = boost::lexical_cast<std::string>(DepaData_Norm.HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_Norm.HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (Norm) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr ;
        mipPt= (DepaData_Norm.HV.maxLatest + DepaData_Norm.HV.minEarliest)/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+285, slot, chan, DepaPPDataMap_Norm[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HV_ClkNorm, minDepaLimit_HV_ClkNorm, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].HV.minEarliest - mipPt) < depaBy192NormCombo.HV.minEarliest){
            depaBy192NormCombo.HV.minEarliest=(DepaPPDataMap_Norm[chan].HV.minEarliest - mipPt);
            depaBy192NormCombo.HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (Norm) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr ;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+290, slot, chan, DepaPPDataMap_Norm[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HV_ClkNorm, TR_NO_FLOAT, maxDepaLimit_HV_ClkNorm, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].HV.maxLatest - mipPt) > depaBy192NormCombo.HV.maxLatest){
            depaBy192NormCombo.HV.maxLatest=(DepaPPDataMap_Norm[chan].HV.maxLatest - mipPt);
            depaBy192NormCombo.HV.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaData_Norm.SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_Norm.SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (Norm) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr ;
        mipPt= (DepaData_Norm.SS.maxLatest + DepaData_Norm.SS.minEarliest)/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100285, slot, chan, DepaPPDataMap_Norm[chan].SS.minEarliest - mipPt,
                                        expDepaLimit_ClkNorm, minDepaLimit_ClkNorm, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].SS.minEarliest - mipPt) < depaBy192NormCombo.SS.minEarliest){
            depaBy192NormCombo.SS.minEarliest=(DepaPPDataMap_Norm[chan].SS.minEarliest - mipPt);
            depaBy192NormCombo.SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (Norm) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr ;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100290, slot, chan, DepaPPDataMap_Norm[chan].SS.maxLatest - mipPt,
                                        expDepaLimit_ClkNorm, TR_NO_FLOAT, maxDepaLimit_ClkNorm, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].SS.maxLatest - mipPt) > depaBy192NormCombo.SS.maxLatest){
            depaBy192NormCombo.SS.maxLatest=(DepaPPDataMap_Norm[chan].SS.maxLatest - mipPt);
            depaBy192NormCombo.SS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaData_Clk.HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_Clk.HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (Clock) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_Clk.HS.maxLatest + DepaData_Clk.HS.minEarliest)/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+295, slot, chan, DepaPPDataMap_Clk[chan].HS.minEarliest - mipPt,
                                        expDepaLimit_ClkNorm, minDepaLimit_ClkNorm, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());   
 
        if ((DepaPPDataMap_Clk[chan].HS.minEarliest - mipPt) < depaBy192ClkCombo.HS.minEarliest){
            depaBy192ClkCombo.HS.minEarliest=(DepaPPDataMap_Clk[chan].HS.minEarliest - mipPt);
            depaBy192ClkCombo.HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (Clock) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+300, slot, chan, DepaPPDataMap_Clk[chan].HS.maxLatest - mipPt,
                                        expDepaLimit_ClkNorm, TR_NO_FLOAT, maxDepaLimit_ClkNorm, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());    

        if ((DepaPPDataMap_Clk[chan].HS.maxLatest - mipPt) > depaBy192ClkCombo.HS.maxLatest){
            depaBy192ClkCombo.HS.maxLatest=(DepaPPDataMap_Clk[chan].HS.maxLatest - mipPt);
            depaBy192ClkCombo.HS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaData_Clk.HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_Clk.HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (Clock) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_Clk.HV.maxLatest + DepaData_Clk.HV.minEarliest )/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+305, slot, chan, DepaPPDataMap_Clk[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HV_ClkNorm, minDepaLimit_HV_ClkNorm, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Clk[chan].HV.minEarliest - mipPt) < depaBy192ClkCombo.HV.minEarliest){
            depaBy192ClkCombo.HV.minEarliest=(DepaPPDataMap_Clk[chan].HV.minEarliest - mipPt);
            depaBy192ClkCombo.HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (Clock) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+310, slot, chan, DepaPPDataMap_Clk[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HV_ClkNorm, TR_NO_FLOAT, maxDepaLimit_HV_ClkNorm, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Clk[chan].HV.maxLatest - mipPt) > depaBy192ClkCombo.HV.maxLatest){
            depaBy192ClkCombo.HV.maxLatest=(DepaPPDataMap_Clk[chan].HV.maxLatest - mipPt);
            depaBy192ClkCombo.HV.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaData_Clk.SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_Clk.SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (Clock) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_Clk.SS.maxLatest + DepaData_Clk.SS.minEarliest )/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100305, slot, chan, DepaPPDataMap_Clk[chan].SS.minEarliest - mipPt,
                                        expDepaLimit_ClkNorm, minDepaLimit_ClkNorm, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Clk[chan].SS.minEarliest - mipPt) < depaBy192ClkCombo.SS.minEarliest){
            depaBy192ClkCombo.SS.minEarliest=(DepaPPDataMap_Clk[chan].SS.minEarliest - mipPt);
            depaBy192ClkCombo.SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (Clock) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100310, slot, chan, DepaPPDataMap_Clk[chan].SS.maxLatest - mipPt,
                                        expDepaLimit_ClkNorm, TR_NO_FLOAT, maxDepaLimit_ClkNorm, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Clk[chan].SS.maxLatest - mipPt) > depaBy192ClkCombo.SS.maxLatest){
            depaBy192ClkCombo.SS.maxLatest=(DepaPPDataMap_Clk[chan].SS.maxLatest - mipPt);
            depaBy192ClkCombo.SS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT.HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT.HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt=(DepaData_VTT.HS.maxLatest + DepaData_VTT.HS.minEarliest )/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+315, slot, chan, DepaPPDataMap_VTT[chan].HS.minEarliest - mipPt,
                                        expDepaLimit, minDepaLimit * 2, TR_NO_FLOAT,   // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT[chan].HS.minEarliest - mipPt) < depaBy192VttCombo.HS.minEarliest){
            depaBy192VttCombo.HS.minEarliest=(DepaPPDataMap_VTT[chan].HS.minEarliest - mipPt);
            depaBy192VttCombo.HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+320, slot, chan, DepaPPDataMap_VTT[chan].HS.maxLatest - mipPt,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit * 2,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT[chan].HS.maxLatest - mipPt) > depaBy192VttCombo.HS.maxLatest){
            depaBy192VttCombo.HS.maxLatest=(DepaPPDataMap_VTT[chan].HS.maxLatest - mipPt);
            depaBy192VttCombo.HS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT.HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT.HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_VTT.HV.maxLatest + DepaData_VTT.HV.minEarliest )/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+325, slot, chan, DepaPPDataMap_VTT[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HV, minDepaLimit_HV * 2, TR_NO_FLOAT,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT[chan].HV.minEarliest - mipPt) < depaBy192VttCombo.HV.minEarliest){
            depaBy192VttCombo.HV.minEarliest=(DepaPPDataMap_VTT[chan].HV.minEarliest - mipPt);
            depaBy192VttCombo.HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+330, slot, chan, DepaPPDataMap_VTT[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HV, TR_NO_FLOAT, maxDepaLimit_HV * 2,  // double limits. per B.Brown. 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT[chan].HV.maxLatest - mipPt) > depaBy192VttCombo.HV.maxLatest){
            depaBy192VttCombo.HV.maxLatest=(DepaPPDataMap_VTT[chan].HV.maxLatest - mipPt);
            depaBy192VttCombo.HV.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT.SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT.SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_VTT.SS.maxLatest + DepaData_VTT.SS.minEarliest )/2.0;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100325, slot, chan, DepaPPDataMap_VTT[chan].SS.minEarliest - mipPt,
                                        expDepaLimit, minDepaLimit * 2, TR_NO_FLOAT,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT[chan].SS.minEarliest - mipPt) < depaBy192VttCombo.SS.minEarliest){
            depaBy192VttCombo.SS.minEarliest=(DepaPPDataMap_VTT[chan].SS.minEarliest - mipPt);
            depaBy192VttCombo.SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100330, slot, chan, DepaPPDataMap_VTT[chan].SS.maxLatest - mipPt,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit * 2,  // double limits. per B.Brown. 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT[chan].SS.maxLatest - mipPt) > depaBy192VttCombo.SS.maxLatest){
            depaBy192VttCombo.SS.maxLatest=(DepaPPDataMap_VTT[chan].SS.maxLatest - mipPt);
            depaBy192VttCombo.SS.chanLatest=chan;
        }

        //  I/O Edge DEPA per transition
        ///////////////////////////////////_VT_DH/////////////////////////////////////
        DrvMidPtHS=(DepaData_Norm.HS.maxLatest +  DepaData_Norm.HS.minEarliest)/2.0;
        DrvMidPtHV=(DepaData_Norm.HV.maxLatest +  DepaData_Norm.HV.minEarliest)/2.0;
        DrvMidPtSS=(DepaData_Norm.SS.maxLatest +  DepaData_Norm.SS.minEarliest)/2.0;

        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT_VT_DH.HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT_VT_DH.HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge_VT_DH) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt=(DepaData_VTT_VT_DH.HS.maxLatest + DepaData_VTT_VT_DH.HS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+332, slot, chan, DepaPPDataMap_VTT_VT_DH[chan].HS.minEarliest - mipPt,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit * 2,   // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DH[chan].HS.minEarliest - mipPt) < depaBy192VttCombo_VT_DH.HS.minEarliest){
            depaBy192VttCombo_VT_DH.HS.minEarliest=(DepaPPDataMap_VTT_VT_DH[chan].HS.minEarliest - mipPt);
            depaBy192VttCombo_VT_DH.HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge_VT_DH) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+334, slot, chan, DepaPPDataMap_VTT_VT_DH[chan].HS.maxLatest - mipPt,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit * 2,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DH[chan].HS.maxLatest - mipPt) > depaBy192VttCombo_VT_DH.HS.maxLatest){
            depaBy192VttCombo_VT_DH.HS.maxLatest=(DepaPPDataMap_VTT_VT_DH[chan].HS.maxLatest - mipPt);
            depaBy192VttCombo_VT_DH.HS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT_VT_DH.HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT_VT_DH.HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge_VT_DH) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_VTT_VT_DH.HV.maxLatest + DepaData_VTT_VT_DH.HV.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHV);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+336, slot, chan, DepaPPDataMap_VTT_VT_DH[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HV, TR_NO_FLOAT, maxDepaLimit_HV * 2,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DH[chan].HV.minEarliest - mipPt) < depaBy192VttCombo_VT_DH.HV.minEarliest){
            depaBy192VttCombo_VT_DH.HV.minEarliest=(DepaPPDataMap_VTT_VT_DH[chan].HV.minEarliest - mipPt);
            depaBy192VttCombo_VT_DH.HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge_VT_DH) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+338, slot, chan, DepaPPDataMap_VTT_VT_DH[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HV, TR_NO_FLOAT, maxDepaLimit_HV * 2,  // double limits. per B.Brown. 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DH[chan].HV.maxLatest - mipPt) > depaBy192VttCombo_VT_DH.HV.maxLatest){
            depaBy192VttCombo_VT_DH.HV.maxLatest=(DepaPPDataMap_VTT_VT_DH[chan].HV.maxLatest - mipPt);
            depaBy192VttCombo_VT_DH.HV.chanLatest=chan;
        }
 
        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT_VT_DH.SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT_VT_DH.SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge_VT_DH) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_VTT_VT_DH.SS.maxLatest + DepaData_VTT_VT_DH.SS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtSS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100336, slot, chan, DepaPPDataMap_VTT_VT_DH[chan].SS.minEarliest - mipPt,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit * 2,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DH[chan].SS.minEarliest - mipPt) < depaBy192VttCombo_VT_DH.SS.minEarliest){
            depaBy192VttCombo_VT_DH.SS.minEarliest=(DepaPPDataMap_VTT_VT_DH[chan].SS.minEarliest - mipPt);
            depaBy192VttCombo_VT_DH.SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge_VT_DH) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100338, slot, chan, DepaPPDataMap_VTT_VT_DH[chan].SS.maxLatest - mipPt,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit * 2,  // double limits. per B.Brown. 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DH[chan].SS.maxLatest - mipPt) > depaBy192VttCombo_VT_DH.SS.maxLatest){
            depaBy192VttCombo_VT_DH.SS.maxLatest=(DepaPPDataMap_VTT_VT_DH[chan].SS.maxLatest - mipPt);
            depaBy192VttCombo_VT_DH.SS.chanLatest=chan;
        }
 
        ///////////////////////////////////_VT_DL/////////////////////////////////////

        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT_VT_DL.HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT_VT_DL.HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge_VT_DL) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt=(DepaData_VTT_VT_DL.HS.maxLatest + DepaData_VTT_VT_DL.HS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+342, slot, chan, DepaPPDataMap_VTT_VT_DL[chan].HS.minEarliest - mipPt,
                                        expDepaLimit, minDepaLimit * 2, TR_NO_FLOAT,   // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DL[chan].HS.minEarliest - mipPt) < depaBy192VttCombo_VT_DL.HS.minEarliest){
            depaBy192VttCombo_VT_DL.HS.minEarliest=(DepaPPDataMap_VTT_VT_DL[chan].HS.minEarliest - mipPt);
            depaBy192VttCombo_VT_DL.HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge_VT_DL) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+344, slot, chan, DepaPPDataMap_VTT_VT_DL[chan].HS.maxLatest - mipPt,
                                        expDepaLimit, minDepaLimit * 2, TR_NO_FLOAT,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DL[chan].HS.maxLatest - mipPt) > depaBy192VttCombo_VT_DL.HS.maxLatest){
            depaBy192VttCombo_VT_DL.HS.maxLatest=(DepaPPDataMap_VTT_VT_DL[chan].HS.maxLatest - mipPt);
            depaBy192VttCombo_VT_DL.HS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT_VT_DL.HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT_VT_DL.HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge_VT_DL) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_VTT_VT_DL.HV.maxLatest + DepaData_VTT_VT_DL.HV.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHV);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+346, slot, chan, DepaPPDataMap_VTT_VT_DL[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HV, minDepaLimit_HV * 2, TR_NO_FLOAT,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DL[chan].HV.minEarliest - mipPt) < depaBy192VttCombo_VT_DL.HV.minEarliest){
            depaBy192VttCombo_VT_DL.HV.minEarliest=(DepaPPDataMap_VTT_VT_DL[chan].HV.minEarliest - mipPt);
            depaBy192VttCombo_VT_DL.HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge_VT_DL) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+348, slot, chan, DepaPPDataMap_VTT_VT_DL[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HV, minDepaLimit_HV * 2, TR_NO_FLOAT,  // double limits. per B.Brown. 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DL[chan].HV.maxLatest - mipPt) > depaBy192VttCombo_VT_DL.HV.maxLatest){
            depaBy192VttCombo_VT_DL.HV.maxLatest=(DepaPPDataMap_VTT_VT_DL[chan].HV.maxLatest - mipPt);
            depaBy192VttCombo_VT_DL.HV.chanLatest=chan;
        }


        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT_VT_DL.SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT_VT_DL.SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge_VT_DL) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_VTT_VT_DL.SS.maxLatest + DepaData_VTT_VT_DL.SS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtSS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100346, slot, chan, DepaPPDataMap_VTT_VT_DL[chan].SS.minEarliest - mipPt,
                                        expDepaLimit, minDepaLimit * 2, TR_NO_FLOAT,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DL[chan].SS.minEarliest - mipPt) < depaBy192VttCombo_VT_DL.SS.minEarliest){
            depaBy192VttCombo_VT_DL.SS.minEarliest=(DepaPPDataMap_VTT_VT_DL[chan].SS.minEarliest - mipPt);
            depaBy192VttCombo_VT_DL.SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge_VT_DL) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100348, slot, chan, DepaPPDataMap_VTT_VT_DL[chan].SS.maxLatest - mipPt,
                                        expDepaLimit, minDepaLimit * 2, TR_NO_FLOAT,  // double limits. per B.Brown. 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_VT_DL[chan].SS.maxLatest - mipPt) > depaBy192VttCombo_VT_DL.SS.maxLatest){
            depaBy192VttCombo_VT_DL.SS.maxLatest=(DepaPPDataMap_VTT_VT_DL[chan].SS.maxLatest - mipPt);
            depaBy192VttCombo_VT_DL.SS.chanLatest=chan;
        }

        ///////////////////////////////////_DH_VT/////////////////////////////////////
        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT_DH_VT.HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT_DH_VT.HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge_DH_VT) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt=(DepaData_VTT_DH_VT.HS.maxLatest + DepaData_VTT_DH_VT.HS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+352, slot, chan, DepaPPDataMap_VTT_DH_VT[chan].HS.minEarliest - mipPt,
                                        expDepaLimit, minDepaLimit * 2, TR_NO_FLOAT,   // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DH_VT[chan].HS.minEarliest - mipPt) < depaBy192VttCombo_DH_VT.HS.minEarliest){
            depaBy192VttCombo_DH_VT.HS.minEarliest=(DepaPPDataMap_VTT_DH_VT[chan].HS.minEarliest - mipPt);
            depaBy192VttCombo_DH_VT.HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge_DH_VT) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+354, slot, chan, DepaPPDataMap_VTT_DH_VT[chan].HS.maxLatest - mipPt,
                                        expDepaLimit, minDepaLimit * 2, TR_NO_FLOAT,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DH_VT[chan].HS.maxLatest - mipPt) > depaBy192VttCombo_DH_VT.HS.maxLatest){
            depaBy192VttCombo_DH_VT.HS.maxLatest=(DepaPPDataMap_VTT_DH_VT[chan].HS.maxLatest - mipPt);
            depaBy192VttCombo_DH_VT.HS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT_DH_VT.HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT_DH_VT.HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge_DH_VT) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_VTT_DH_VT.HV.maxLatest + DepaData_VTT_DH_VT.HV.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHV);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+356, slot, chan, DepaPPDataMap_VTT_DH_VT[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HV, minDepaLimit_HV * 2, TR_NO_FLOAT,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DH_VT[chan].HV.minEarliest - mipPt) < depaBy192VttCombo_DH_VT.HV.minEarliest){
            depaBy192VttCombo_DH_VT.HV.minEarliest=(DepaPPDataMap_VTT_DH_VT[chan].HV.minEarliest - mipPt);
            depaBy192VttCombo_DH_VT.HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge_DH_VT) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+358, slot, chan, DepaPPDataMap_VTT_DH_VT[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HV, minDepaLimit_HV * 2, TR_NO_FLOAT,  // double limits. per B.Brown. 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DH_VT[chan].HV.maxLatest - mipPt) > depaBy192VttCombo_DH_VT.HV.maxLatest){
            depaBy192VttCombo_DH_VT.HV.maxLatest=(DepaPPDataMap_VTT_DH_VT[chan].HV.maxLatest - mipPt);
            depaBy192VttCombo_DH_VT.HV.chanLatest=chan;
        }


        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT_DH_VT.SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT_DH_VT.SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge_DH_VT) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_VTT_DH_VT.SS.maxLatest + DepaData_VTT_DH_VT.SS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtSS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100356, slot, chan, DepaPPDataMap_VTT_DH_VT[chan].SS.minEarliest - mipPt,
                                        expDepaLimit, minDepaLimit * 2, TR_NO_FLOAT,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DH_VT[chan].SS.minEarliest - mipPt) < depaBy192VttCombo_DH_VT.SS.minEarliest){
            depaBy192VttCombo_DH_VT.SS.minEarliest=(DepaPPDataMap_VTT_DH_VT[chan].SS.minEarliest - mipPt);
            depaBy192VttCombo_DH_VT.SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge_DH_VT) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100358, slot, chan, DepaPPDataMap_VTT_DH_VT[chan].SS.maxLatest - mipPt,
                                        expDepaLimit, minDepaLimit * 2, TR_NO_FLOAT,  // double limits. per B.Brown. 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DH_VT[chan].SS.maxLatest - mipPt) > depaBy192VttCombo_DH_VT.SS.maxLatest){
            depaBy192VttCombo_DH_VT.SS.maxLatest=(DepaPPDataMap_VTT_DH_VT[chan].SS.maxLatest - mipPt);
            depaBy192VttCombo_DH_VT.SS.chanLatest=chan;
        }

        ///////////////////////////////////_DL_VT/////////////////////////////////////
        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT_DL_VT.HS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT_DL_VT.HS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge_DL_VT) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt=(DepaData_VTT_DL_VT.HS.maxLatest + DepaData_VTT_DL_VT.HS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+362, slot, chan, DepaPPDataMap_VTT_DL_VT[chan].HS.minEarliest - mipPt,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit * 2,   // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DL_VT[chan].HS.minEarliest - mipPt) < depaBy192VttCombo_DL_VT.HS.minEarliest){
            depaBy192VttCombo_DL_VT.HS.minEarliest=(DepaPPDataMap_VTT_DL_VT[chan].HS.minEarliest - mipPt);
            depaBy192VttCombo_DL_VT.HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge_DL_VT) HS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+364, slot, chan, DepaPPDataMap_VTT_DL_VT[chan].HS.maxLatest - mipPt,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit * 2,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DL_VT[chan].HS.maxLatest - mipPt) > depaBy192VttCombo_DL_VT.HS.maxLatest){
            depaBy192VttCombo_DL_VT.HS.maxLatest=(DepaPPDataMap_VTT_DL_VT[chan].HS.maxLatest - mipPt);
            depaBy192VttCombo_DL_VT.HS.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT_DL_VT.HV.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT_DL_VT.HV.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge_DL_VT) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_VTT_DL_VT.HV.maxLatest + DepaData_VTT_DL_VT.HV.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtHV);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+366, slot, chan, DepaPPDataMap_VTT_DL_VT[chan].HV.minEarliest - mipPt,
                                        expDepaLimit_HV, TR_NO_FLOAT, maxDepaLimit_HV * 2,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DL_VT[chan].HV.minEarliest - mipPt) < depaBy192VttCombo_DL_VT.HV.minEarliest){
            depaBy192VttCombo_DL_VT.HV.minEarliest=(DepaPPDataMap_VTT_DL_VT[chan].HV.minEarliest - mipPt);
            depaBy192VttCombo_DL_VT.HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge_DL_VT) HV. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+368, slot, chan, DepaPPDataMap_VTT_DL_VT[chan].HV.maxLatest - mipPt,
                                        expDepaLimit_HV, TR_NO_FLOAT, maxDepaLimit_HV * 2,  // double limits. per B.Brown. 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DL_VT[chan].HV.maxLatest - mipPt) > depaBy192VttCombo_DL_VT.HV.maxLatest){
            depaBy192VttCombo_DL_VT.HV.maxLatest=(DepaPPDataMap_VTT_DL_VT[chan].HV.maxLatest - mipPt);
            depaBy192VttCombo_DL_VT.HV.chanLatest=chan;
        }

        maxPinStr = boost::lexical_cast<std::string>(DepaData_VTT_DL_VT.SS.chanLatest);
        minPinStr = boost::lexical_cast<std::string>(DepaData_VTT_DL_VT.SS.chanEarliest);
        logMsgStr= "Intermediate MIN DEPA 192 channel group. (IO Edge_DL_VT) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        mipPt= (DepaData_VTT_DL_VT.SS.maxLatest + DepaData_VTT_DL_VT.SS.minEarliest )/2.0;
        mipPt=getOffsetFromDrvMidPt( mipPt, DrvMidPtSS);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100366, slot, chan, DepaPPDataMap_VTT_DL_VT[chan].SS.minEarliest - mipPt,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit * 2,  // double limits. per B.Brown.
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DL_VT[chan].SS.minEarliest - mipPt) < depaBy192VttCombo_DL_VT.SS.minEarliest){
            depaBy192VttCombo_DL_VT.SS.minEarliest=(DepaPPDataMap_VTT_DL_VT[chan].SS.minEarliest - mipPt);
            depaBy192VttCombo_DL_VT.SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX DEPA 192 channel group. (IO Edge_DL_VT) SS. maxCh= "+maxPinStr+" minCh= "+minPinStr;
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100368, slot, chan, DepaPPDataMap_VTT_DL_VT[chan].SS.maxLatest - mipPt,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit * 2,  // double limits. per B.Brown. 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_VTT_DL_VT[chan].SS.maxLatest - mipPt) > depaBy192VttCombo_DL_VT.SS.maxLatest){
            depaBy192VttCombo_DL_VT.SS.maxLatest=(DepaPPDataMap_VTT_DL_VT[chan].SS.maxLatest - mipPt);
            depaBy192VttCombo_DL_VT.SS.chanLatest=chan;
        }

        ////////////////////////////////

        //OTA Dlogging

        logMsgStr= "Intermediate MIN OTA 8 channel group. (Norm) HS.";
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+400, slot, chan, DepaPPDataMap_Norm[chan].HS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min,
                                        expOTAClkNormLimit_perSpear, minOTAClkNormLimit_perSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
        
        if ((DepaPPDataMap_Norm[chan].HS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min) < otaBy8NormCombo.HS.minEarliest){
            otaBy8NormCombo.HS.minEarliest=(DepaPPDataMap_Norm[chan].HS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min);
            otaBy8NormCombo.HS.chanEarliest=chan;
        }

        if ((DepaPPDataMap_Norm[chan].HS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min) < otaBy8NormComboPer8Chan[mod8Ch].HS.minEarliest){
            otaBy8NormComboPer8Chan[mod8Ch].HS.minEarliest=(DepaPPDataMap_Norm[chan].HS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min);
            otaBy8NormComboPer8Chan[mod8Ch].HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX OTA 8 channel group. (Norm) HS.";
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+410, slot, chan, DepaPPDataMap_Norm[chan].HS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max,
                                        expOTAClkNormLimit_perSpear, TR_NO_FLOAT, maxOTAClkNormLimit_perSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());  

        if ((DepaPPDataMap_Norm[chan].HS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max) > otaBy8NormCombo.HS.maxLatest){
            otaBy8NormCombo.HS.maxLatest=(DepaPPDataMap_Norm[chan].HS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max);
            otaBy8NormCombo.HS.chanLatest=chan;
        }
        if ((DepaPPDataMap_Norm[chan].HS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max) > otaBy8NormComboPer8Chan[mod8Ch].HS.maxLatest){
            otaBy8NormComboPer8Chan[mod8Ch].HS.maxLatest=(DepaPPDataMap_Norm[chan].HS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max);
            otaBy8NormComboPer8Chan[mod8Ch].HS.chanLatest=chan;
        }

        logMsgStr= "Intermediate MIN OTA 8 channel group. (Norm) HV.";
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+420, slot, chan, DepaPPDataMap_Norm[chan].HV.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min ,
                                        expOTAClkNormLimit_HV_perSpear, minOTAClkNormLimit_HV_perSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].HV.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min) < otaBy8NormCombo.HV.minEarliest){
            otaBy8NormCombo.HV.minEarliest=(DepaPPDataMap_Norm[chan].HV.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min);
            otaBy8NormCombo.HV.chanEarliest=chan;
        }
        if ((DepaPPDataMap_Norm[chan].HV.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min) < otaBy8NormComboPer8Chan[mod8Ch].HV.minEarliest){
            otaBy8NormComboPer8Chan[mod8Ch].HV.minEarliest=(DepaPPDataMap_Norm[chan].HV.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min);
            otaBy8NormComboPer8Chan[mod8Ch].HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX OTA 8 channel group. (Norm) HV.";
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+430, slot, chan, DepaPPDataMap_Norm[chan].HV.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max,
                                        expOTAClkNormLimit_HV_perSpear, TR_NO_FLOAT, maxOTAClkNormLimit_HV_perSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].HV.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max) > otaBy8NormCombo.HV.maxLatest){
            otaBy8NormCombo.HV.maxLatest=(DepaPPDataMap_Norm[chan].HV.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max);
            otaBy8NormCombo.HV.chanLatest=chan;
        }
        if ((DepaPPDataMap_Norm[chan].HV.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max) > otaBy8NormComboPer8Chan[mod8Ch].HV.maxLatest){
            otaBy8NormComboPer8Chan[mod8Ch].HV.maxLatest=(DepaPPDataMap_Norm[chan].HV.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max);
            otaBy8NormComboPer8Chan[mod8Ch].HV.chanLatest=chan;
        }

        logMsgStr= "Intermediate MIN OTA 8 channel group. (Norm) SS.";
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100420, slot, chan, DepaPPDataMap_Norm[chan].SS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min ,
                                        expOTAClkNormLimit_perSpear, minOTAClkNormLimit_perSpear, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].SS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min) < otaBy8NormCombo.SS.minEarliest){
            otaBy8NormCombo.SS.minEarliest=(DepaPPDataMap_Norm[chan].SS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min);
            otaBy8NormCombo.SS.chanEarliest=chan;
        }
        if ((DepaPPDataMap_Norm[chan].SS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min) < otaBy8NormComboPer8Chan[mod8Ch].SS.minEarliest){
            otaBy8NormComboPer8Chan[mod8Ch].SS.minEarliest=(DepaPPDataMap_Norm[chan].SS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].min);
            otaBy8NormComboPer8Chan[mod8Ch].SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX OTA 8 channel group. (Norm) SS.";
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100430, slot, chan, DepaPPDataMap_Norm[chan].SS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max,
                                        expOTAClkNormLimit_perSpear, TR_NO_FLOAT, maxOTAClkNormLimit_perSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].SS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max) > otaBy8NormCombo.SS.maxLatest){
            otaBy8NormCombo.SS.maxLatest=(DepaPPDataMap_Norm[chan].SS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max);
            otaBy8NormCombo.SS.chanLatest=chan;
        }
        if ((DepaPPDataMap_Norm[chan].SS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max) > otaBy8NormComboPer8Chan[mod8Ch].SS.maxLatest){
            otaBy8NormComboPer8Chan[mod8Ch].SS.maxLatest=(DepaPPDataMap_Norm[chan].SS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy8Map[chan].max);
            otaBy8NormComboPer8Chan[mod8Ch].SS.chanLatest=chan;
        }

        // 192 pin OTA

        logMsgStr= "Intermediate MIN OTA 192 channel group. (Norm) HS.";
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+600, slot, chan, DepaPPDataMap_Norm[chan].HS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].min,
                                        expOTAClkNormLimit, minOTAClkNormLimit, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());   
 
        if ((DepaPPDataMap_Norm[chan].HS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].min) < otaBy192NormCombo.HS.minEarliest){
            otaBy192NormCombo.HS.minEarliest=(DepaPPDataMap_Norm[chan].HS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].min);
            otaBy192NormCombo.HS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX OTA 192 channel group. (Norm) HS.";
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+610, slot, chan, DepaPPDataMap_Norm[chan].HS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].max,
                                        expOTAClkNormLimit, TR_NO_FLOAT, maxOTAClkNormLimit, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());    

        if ((DepaPPDataMap_Norm[chan].HS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].max) > otaBy192NormCombo.HS.maxLatest){
            otaBy192NormCombo.HS.maxLatest=(DepaPPDataMap_Norm[chan].HS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].max);
            otaBy192NormCombo.HS.chanLatest=chan;
        }

        logMsgStr= "Intermediate MIN OTA 192 channel group. (Norm) HV.";
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+620, slot, chan, DepaPPDataMap_Norm[chan].HV.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].min ,
                                        expOTAClkNormLimit_HV, minOTAClkNormLimit_HV, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
 
        if ((DepaPPDataMap_Norm[chan].HV.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].min) < otaBy192NormCombo.HV.minEarliest){
            otaBy192NormCombo.HV.minEarliest=(DepaPPDataMap_Norm[chan].HV.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].min);
            otaBy192NormCombo.HV.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX OTA 192 channel group. (Norm) HV.";
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+630, slot, chan, DepaPPDataMap_Norm[chan].HV.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].max,
                                        expOTAClkNormLimit_HV, TR_NO_FLOAT, maxOTAClkNormLimit_HV, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].HV.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].max) > otaBy192NormCombo.HV.maxLatest){
            otaBy192NormCombo.HV.maxLatest=(DepaPPDataMap_Norm[chan].HV.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].max);
            otaBy192NormCombo.HV.chanLatest=chan;
        }

        logMsgStr= "Intermediate MIN OTA 192 channel group. (Norm) SS.";
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100620, slot, chan, DepaPPDataMap_Norm[chan].SS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].min ,
                                        expOTAClkNormLimit, minOTAClkNormLimit, TR_NO_FLOAT, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
 
        if ((DepaPPDataMap_Norm[chan].SS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].min) < otaBy192NormCombo.SS.minEarliest){
            otaBy192NormCombo.SS.minEarliest=(DepaPPDataMap_Norm[chan].SS.minEarliest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].min);
            otaBy192NormCombo.SS.chanEarliest=chan;
        }

        logMsgStr= "Intermediate MAX OTA 192 channel group. (Norm) SS.";
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100630, slot, chan, DepaPPDataMap_Norm[chan].SS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].max,
                                        expOTAClkNormLimit, TR_NO_FLOAT, maxOTAClkNormLimit, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if ((DepaPPDataMap_Norm[chan].SS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].max) > otaBy192NormCombo.SS.maxLatest){
            otaBy192NormCombo.SS.maxLatest=(DepaPPDataMap_Norm[chan].SS.maxLatest + CmpAdjby8Vrf[chan].val0 + errCmpBy192Map[chan].max);
            otaBy192NormCombo.SS.chanLatest=chan;
        }
    }

    DcvDlogControl::SetStdfEnable(true);

    string logMsgStr;
    double val(0.0); // temporary var to store the worst of min and max ota

    // report all the by8 dlog. There will be 24 of them.
    PinGroupFilter filtGrpBy8(thisSlotiPins, 8); 
    utl_IPinML PinGrpBy8(filtGrpBy8.PinMLGroup());

    for (utl_IPinMLIter pinIter (PinGrpBy8.Begin()); !pinIter.End(); ++pinIter) {
        int chan = (*pinIter).GetBoardChannel();
        int mod8Ch=(chan&0xfff8);
        
        logMsgStr= "Composite_8Chan DEPA 8 channel group. (Norm) HS. maxChan= "+  boost::lexical_cast<std::string>(depaBy8NormComboPer8Chan[mod8Ch].HS.chanLatest)+
          ". minCh= "+ boost::lexical_cast<std::string>(depaBy8NormComboPer8Chan[mod8Ch].HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+700, slot, chan, depaBy8NormComboPer8Chan[mod8Ch].HS.maxLatest,
                                        expDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_ClkNormPerSpear,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
        
        logMsgStr= "Composite_8Chan DEPA 8 channel group. (Clock) HS. maxCh= "+  boost::lexical_cast<std::string>(depaBy8ClkComboPer8Chan[mod8Ch].HS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy8ClkComboPer8Chan[mod8Ch].HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+710, slot, chan, depaBy8ClkComboPer8Chan[mod8Ch].HS.maxLatest,
                                        expDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_ClkNormPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
        
        //get the worst out of the 2.
        if (abs(otaBy8NormComboPer8Chan[mod8Ch].HS.minEarliest) > abs(otaBy8NormComboPer8Chan[mod8Ch].HS.maxLatest))
            val = abs(otaBy8NormComboPer8Chan[mod8Ch].HS.minEarliest);
        else
            val = abs(otaBy8NormComboPer8Chan[mod8Ch].HS.maxLatest);
        
        logMsgStr= "Composite_8Chan OTA 8 channel group. (Norm) HS. maxChan= "+  boost::lexical_cast<std::string>(otaBy8NormComboPer8Chan[mod8Ch].HS.chanLatest)+
          ". minCh= "+ boost::lexical_cast<std::string>(otaBy8NormComboPer8Chan[mod8Ch].HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+720, slot, chan, val,
                                        expOTAClkNormLimit_perSpear, TR_NO_FLOAT, maxOTAClkNormLimit_perSpear,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

                                      ////////////////// _VT_DH /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HS.minEarliest) > abs(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HS.maxLatest))
            val = abs(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HS.minEarliest);
        else
            val = abs(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HS.maxLatest);

        logMsgStr= "Composite_8Chan DEPA 8 channel group. (IO Edge_VT_DH) HS. maxChan= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HS.chanLatest)+
      ". minCh= "+ boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+732, slot, chan, val,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                              ///////////////////////////// _VT_DL /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HS.minEarliest) > abs(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HS.maxLatest))
            val = abs(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HS.minEarliest);
        else
            val = abs(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HS.maxLatest);
        logMsgStr= "Composite_8Chan DEPA 8 channel group. (IO Edge_VT_DL) HS. maxChan= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HS.chanLatest)+
         ". minCh= "+ boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+734, slot, chan, val,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                              ///////////////////////////// _DH_VT /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HS.minEarliest) > abs(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HS.maxLatest))
            val = abs(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HS.minEarliest);
        else
            val = abs(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HS.maxLatest);

        logMsgStr= "Composite_8Chan DEPA 8 channel group. (IO Edge_DH_VT) HS. maxChan= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HS.chanLatest)+
      ".minCh= "+ boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+736, slot, chan, val,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                               ///////////////////////////// _DL_VT /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HS.minEarliest) > abs(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HS.maxLatest))
            val = abs(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HS.minEarliest);
        else
            val = abs(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HS.maxLatest);

        logMsgStr= "Composite_8Chan DEPA 8 channel group. (IO Edge_DL_VT) HS. maxChan= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HS.chanLatest)+
      ".minCh= "+ boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+738, slot, chan, val,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        //HV Modes

        logMsgStr= "Composite_8Chan DEPA 8 channel group. (Norm) HV. maxChan= "+  boost::lexical_cast<std::string>(depaBy8NormComboPer8Chan[mod8Ch].HV.chanLatest)+
          ". minCh= "+ boost::lexical_cast<std::string>(depaBy8NormComboPer8Chan[mod8Ch].HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+740, slot, chan, depaBy8NormComboPer8Chan[mod8Ch].HV.maxLatest,
                                        expDepaLimit_HV_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_HV_ClkNormPerSpear,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
    
        logMsgStr= "Composite_8Chan DEPA 8 channel group. (Clock) HV. maxCh= "+  boost::lexical_cast<std::string>(depaBy8ClkComboPer8Chan[mod8Ch].HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy8ClkComboPer8Chan[mod8Ch].HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+750, slot, chan, depaBy8ClkComboPer8Chan[mod8Ch].HV.maxLatest,
                                        expDepaLimit_HV_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_HV_ClkNormPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if (abs(otaBy8NormComboPer8Chan[mod8Ch].HV.minEarliest) > abs(otaBy8NormComboPer8Chan[mod8Ch].HV.maxLatest))
            val = abs(otaBy8NormComboPer8Chan[mod8Ch].HV.minEarliest);
        else
            val= abs(otaBy8NormComboPer8Chan[mod8Ch].HV.maxLatest);


        logMsgStr= "Composite_8Chan OTA 8 channel group. (Norm) HV. maxCh= "+  boost::lexical_cast<std::string>(otaBy8NormComboPer8Chan[mod8Ch].HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(otaBy8NormComboPer8Chan[mod8Ch].HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+760, slot, chan, val,
                                        expOTAClkNormLimit_HV_perSpear, TR_NO_FLOAT, maxOTAClkNormLimit_HV_perSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

                                   ////////////////// _VT_DH /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HV.minEarliest) > abs(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HV.maxLatest))
            val = abs(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HV.minEarliest);
        else
            val = abs(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HV.maxLatest);

        logMsgStr= "Composite_8Chan DEPA 8 channel group. (IO Edge_VT_DH) HV. maxCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+772, slot, chan, val,
                                        expDepaLimit_HVPerSpear, TR_NO_FLOAT, maxDepaLimit_HVPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                  
                             ///////////////////////////// _VT_DL /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HV.minEarliest) > abs(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HV.maxLatest))
            val = abs(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HV.minEarliest);
        else
            val = abs(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HV.maxLatest);
        logMsgStr= "Composite_8Chan DEPA 8 channel group. (IO Edge_VT_DL) HV. maxCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+774, slot, chan, val,
                                        expDepaLimit_HVPerSpear, TR_NO_FLOAT, maxDepaLimit_HVPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                  
                              ///////////////////////////// _DH_VT /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HV.minEarliest) > abs(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HV.maxLatest))
            val = abs(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HV.minEarliest);
        else
            val = abs(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HV.maxLatest);
        logMsgStr= "Composite_8Chan DEPA 8 channel group. (IO Edge_DH_VT) HV. maxCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+776, slot, chan, val,
                                        expDepaLimit_HVPerSpear, TR_NO_FLOAT, maxDepaLimit_HVPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                  
                               ///////////////////////////// _DL_VT /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HV.minEarliest) > abs(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HV.maxLatest))
            val = abs(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HV.minEarliest);
        else
            val = abs(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HV.maxLatest);
                                      
        logMsgStr= "Composite_8Chan DEPA 8 channel group. (IO Edge_DL_VT) HV. maxCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+778, slot, chan, val,
                                        expDepaLimit_HVPerSpear, TR_NO_FLOAT, maxDepaLimit_HVPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        //SS Modes

        logMsgStr= "Composite_8Chan DEPA 8 channel group. (Norm) SS. maxChan= "+  boost::lexical_cast<std::string>(depaBy8NormComboPer8Chan[mod8Ch].SS.chanLatest)+
          ". minCh= "+ boost::lexical_cast<std::string>(depaBy8NormComboPer8Chan[mod8Ch].SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100740, slot, chan, depaBy8NormComboPer8Chan[mod8Ch].SS.maxLatest,
                                        expDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_ClkNormPerSpear,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
    
        logMsgStr= "Composite_8Chan DEPA 8 channel group. (Clock) SS. maxCh= "+  boost::lexical_cast<std::string>(depaBy8ClkComboPer8Chan[mod8Ch].SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy8ClkComboPer8Chan[mod8Ch].SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100750, slot, chan, depaBy8ClkComboPer8Chan[mod8Ch].SS.maxLatest,
                                        expDepaLimit_ClkNormPerSpear, TR_NO_FLOAT, maxDepaLimit_ClkNormPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if (abs(otaBy8NormComboPer8Chan[mod8Ch].SS.minEarliest) > abs(otaBy8NormComboPer8Chan[mod8Ch].SS.maxLatest))
            val = abs(otaBy8NormComboPer8Chan[mod8Ch].SS.minEarliest);
        else
            val= abs(otaBy8NormComboPer8Chan[mod8Ch].SS.maxLatest);

        logMsgStr= "Composite_8Chan OTA 8 channel group. (Norm) SS. maxCh= "+  boost::lexical_cast<std::string>(otaBy8NormComboPer8Chan[mod8Ch].SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(otaBy8NormComboPer8Chan[mod8Ch].SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100760, slot, chan, val,
                                        expOTAClkNormLimit_perSpear, TR_NO_FLOAT, maxOTAClkNormLimit_perSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

                                   ////////////////// _VT_DH /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].SS.minEarliest) > abs(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].SS.maxLatest))
            val = abs(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].SS.minEarliest);
        else
            val = abs(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].SS.maxLatest);

        logMsgStr= "Composite_8Chan DEPA 8 channel group. (IO Edge_VT_DH) SS. maxCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_VT_DH[mod8Ch].SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100772, slot, chan, val,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                  
                             ///////////////////////////// _VT_DL /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].SS.minEarliest) > abs(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].SS.maxLatest))
            val = abs(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].SS.minEarliest);
        else
            val = abs(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].SS.maxLatest);
        logMsgStr= "Composite_8Chan DEPA 8 channel group. (IO Edge_VT_DL) SS. maxCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_VT_DL[mod8Ch].SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100774, slot, chan, val,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                  
                              ///////////////////////////// _DH_VT /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].SS.minEarliest) > abs(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].SS.maxLatest))
            val = abs(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].SS.minEarliest);
        else
            val = abs(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].SS.maxLatest);
        logMsgStr= "Composite_8Chan DEPA 8 channel group. (IO Edge_DH_VT) SS. maxCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_DH_VT[mod8Ch].SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100776, slot, chan, val,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                  
                               ///////////////////////////// _DL_VT /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].SS.minEarliest) > abs(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].SS.maxLatest))
            val = abs(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].SS.minEarliest);
        else
            val = abs(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].SS.maxLatest);
                                      
        logMsgStr= "Composite_8Chan DEPA 8 channel group. (IO Edge_DL_VT) SS. maxCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy8VttComboPer8Chan_DL_VT[mod8Ch].SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+100778, slot, chan, val,
                                        expDepaLimitPerSpear, TR_NO_FLOAT, maxDepaLimitPerSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        }//for (utl_IPinMLIter pinIter (PinGrpBy8.Begin())

        logMsgStr= "Composite DEPA 192 channel group. (Norm) HS. maxChan= "+  boost::lexical_cast<std::string>(depaBy192NormCombo.HS.chanLatest)+
          ". minCh= "+ boost::lexical_cast<std::string>(depaBy192NormCombo.HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1020, slot, 0, depaBy192NormCombo.HS.maxLatest,
                                        expDepaLimit_ClkNorm, TR_NO_FLOAT, maxDepaLimit_ClkNorm,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
        //get the worst out of the 2.
        if (abs(otaBy8NormCombo.HS.minEarliest) > abs(otaBy8NormCombo.HS.maxLatest))
            val = abs(otaBy8NormCombo.HS.minEarliest);
        else
            val = abs(otaBy8NormCombo.HS.maxLatest);
        
        logMsgStr= "Composite OTA 8 channel group. (Norm) HS. maxChan= "+  boost::lexical_cast<std::string>(otaBy8NormCombo.HS.chanLatest)+
          ". minCh= "+ boost::lexical_cast<std::string>(otaBy8NormCombo.HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1040, slot, 0, val,
                                        expOTAClkNormLimit_perSpear, TR_NO_FLOAT, maxOTAClkNormLimit_perSpear,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if (abs( otaBy192NormCombo.HS.minEarliest) > abs(otaBy192NormCombo.HS.maxLatest))
            val =   abs(otaBy192NormCombo.HS.minEarliest);
        else
            val =  abs(otaBy192NormCombo.HS.maxLatest);

        logMsgStr= "Composite OTA 192 channel group. (Norm) HS. maxChan= "+  boost::lexical_cast<std::string>(otaBy192NormCombo.HS.chanLatest)+
          ". minCh= "+ boost::lexical_cast<std::string>(otaBy192NormCombo.HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1060, slot, 0, val,
                                        expOTAClkNormLimit, TR_NO_FLOAT, maxOTAClkNormLimit,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

                                    ////////////////// _VT_DH /////////////////////                        
        //get the worst out of the earliest and latest.
        if (abs(depaBy192VttCombo_VT_DH.HS.minEarliest) > abs(depaBy192VttCombo_VT_DH.HS.maxLatest))
            val = abs(depaBy192VttCombo_VT_DH.HS.minEarliest);
        else
            val = abs(depaBy192VttCombo_VT_DH.HS.maxLatest);

        logMsgStr= "Composite DEPA 192 channel group. (IO Edge_VT_DH) HS. maxChan= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_VT_DH.HS.chanLatest)+
          ". minCh= "+ boost::lexical_cast<std::string>(depaBy192VttCombo_VT_DH.HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1202, slot, 0, val,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                  ///////////////////////////// _VT_DL /////////////////////
          //get the worst out of the earliest and latest.
        if (abs(depaBy192VttCombo_VT_DL.HS.minEarliest) > abs(depaBy192VttCombo_VT_DL.HS.maxLatest))
            val = abs(depaBy192VttCombo_VT_DL.HS.minEarliest);
        else
            val = abs(depaBy192VttCombo_VT_DL.HS.maxLatest);
        logMsgStr= "Composite DEPA 192 channel group. (IO Edge_VT_DL) HS. maxChan= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_VT_DL.HS.chanLatest)+
          ". minCh= "+ boost::lexical_cast<std::string>(depaBy192VttCombo_VT_DL.HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1204, slot, 0, val,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                       
                                   ///////////////////////////// _DH_VT /////////////////////
          //get the worst out of the earliest and latest.
        if (abs(depaBy192VttCombo_DH_VT.HS.minEarliest) > abs(depaBy192VttCombo_DH_VT.HS.maxLatest))
            val = abs(depaBy192VttCombo_DH_VT.HS.minEarliest);
        else
            val = abs(depaBy192VttCombo_DH_VT.HS.maxLatest);
        logMsgStr= "Composite DEPA 192 channel group. (IO Edge_DH_VT) HS. maxChan= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_DH_VT.HS.chanLatest)+
          ". minCh= "+ boost::lexical_cast<std::string>(depaBy192VttCombo_DH_VT.HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1206, slot, 0, val,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                       
                                    ///////////////////////////// _DL_VT /////////////////////
          //get the worst out of the earliest and latest.
        if (abs(depaBy192VttCombo_DL_VT.HS.minEarliest) > abs(depaBy192VttCombo_DL_VT.HS.maxLatest))
            val = abs(depaBy192VttCombo_DL_VT.HS.minEarliest);
        else
            val = abs(depaBy192VttCombo_DL_VT.HS.maxLatest);
        logMsgStr= "Composite DEPA 192 channel group. (IO Edge_DL_VT) HS. maxChan= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_DL_VT.HS.chanLatest)+
          ". minCh= "+ boost::lexical_cast<std::string>(depaBy192VttCombo_DL_VT.HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1208, slot, 0, val,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
        

        logMsgStr= "Composite DEPA 192 channel group. (Clock) HS. maxChan= "+  boost::lexical_cast<std::string>(depaBy192ClkCombo.HS.chanLatest)+
          ". minCh= "+ boost::lexical_cast<std::string>(depaBy192ClkCombo.HS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1240, slot, 0, depaBy192ClkCombo.HS.maxLatest,
                                        expDepaLimit_ClkNorm, TR_NO_FLOAT, maxDepaLimit_ClkNorm,
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        // HV Mode
        
        logMsgStr= "Composite DEPA 192 channel group. (Norm) HV. maxCh= "+  boost::lexical_cast<std::string>(depaBy192NormCombo.HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy192NormCombo.HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1280, slot, 0, depaBy192NormCombo.HV.maxLatest,
                                        expDepaLimit_HV_ClkNorm, TR_NO_FLOAT, maxDepaLimit_HV_ClkNorm, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
        
        if (abs(otaBy8NormCombo.HV.minEarliest) > abs(otaBy8NormCombo.HV.maxLatest))
            val = abs(otaBy8NormCombo.HV.minEarliest);
        else
            val= abs(otaBy8NormCombo.HV.maxLatest);

        logMsgStr= "Composite OTA 8 channel group. (Norm) HV. maxCh= "+  boost::lexical_cast<std::string>(otaBy8NormCombo.HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(otaBy8NormCombo.HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1300, slot, 0, val,
                                        expOTAClkNormLimit_HV_perSpear, TR_NO_FLOAT, maxOTAClkNormLimit_HV_perSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());


        if (abs(otaBy192NormCombo.HV.minEarliest) > abs(otaBy192NormCombo.HV.maxLatest))
            val = abs(otaBy192NormCombo.HV.minEarliest);
        else
            val = abs(otaBy192NormCombo.HV.maxLatest);


        logMsgStr= "Composite OTA 192 channel group. (Norm) HV. maxCh= "+  boost::lexical_cast<std::string>(otaBy192NormCombo.HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(otaBy192NormCombo.HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1320, slot, 0, val,
                                        expOTAClkNormLimit_HV, TR_NO_FLOAT, maxOTAClkNormLimit_HV, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

                                       ////////////////// _VT_DH /////////////////////
           //get the worst out of the earliest and latest.
        if (abs(depaBy192VttCombo_VT_DH.HV.minEarliest) > abs(depaBy192VttCombo_VT_DH.HV.maxLatest))
            val = abs(depaBy192VttCombo_VT_DH.HV.minEarliest);
        else
            val = abs(depaBy192VttCombo_VT_DH.HV.maxLatest);
                                      
        logMsgStr= "Composite DEPA 192 channel group. (IO Edge_VT_DH) HV. maxCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_VT_DH.HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_VT_DH.HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1362, slot, 0, val,
                                        expDepaLimit_HV, TR_NO_FLOAT, maxDepaLimit_HV, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                 ///////////////////////////// _VT_DL /////////////////////
                                       
          //get the worst out of the earliest and latest.
        if (abs(depaBy192VttCombo_VT_DL.HV.minEarliest) > abs(depaBy192VttCombo_VT_DL.HV.maxLatest))
            val = abs(depaBy192VttCombo_VT_DL.HV.minEarliest);
        else
            val = abs(depaBy192VttCombo_VT_DL.HV.maxLatest);
        logMsgStr= "Composite DEPA 192 channel group. (IO Edge_VT_DL) HV. maxCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_VT_DL.HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_VT_DL.HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1364, slot, 0, val,
                                        expDepaLimit_HV, TR_NO_FLOAT, maxDepaLimit_HV, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                  ///////////////////////////// _DH_VT /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy192VttCombo_DH_VT.HV.minEarliest) > abs(depaBy192VttCombo_DH_VT.HV.maxLatest))
            val = abs(depaBy192VttCombo_DH_VT.HV.minEarliest);
        else
            val = abs(depaBy192VttCombo_DH_VT.HV.maxLatest);
        logMsgStr= "Composite DEPA 192 channel group. (IO Edge_DH_VT) HV. maxCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_DH_VT.HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_DH_VT.HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1366, slot, 0, val,
                                        expDepaLimit_HV, TR_NO_FLOAT, maxDepaLimit_HV, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                      
                                    ///////////////////////////// _DL_VT /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy192VttCombo_DL_VT.HV.minEarliest) > abs(depaBy192VttCombo_DL_VT.HV.maxLatest))
            val = abs(depaBy192VttCombo_DL_VT.HV.minEarliest);
        else
            val = abs(depaBy192VttCombo_DL_VT.HV.maxLatest);
        logMsgStr= "Composite DEPA 192 channel group. (IO Edge_DL_VT) HV. maxCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_DL_VT.HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_DL_VT.HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1368, slot, 0, val,
                                        expDepaLimit_HV, TR_NO_FLOAT, maxDepaLimit_HV, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        logMsgStr= "Composite DEPA 192 channel group. (Clock) HV. maxCh= "+  boost::lexical_cast<std::string>(depaBy192ClkCombo.HV.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy192ClkCombo.HV.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+1400, slot, 0, depaBy192ClkCombo.HV.maxLatest,
                                        expDepaLimit_HV_ClkNorm, TR_NO_FLOAT, maxDepaLimit_HV_ClkNorm, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        // SS Mode
        
        logMsgStr= "Composite DEPA 192 channel group. (Norm) SS. maxCh= "+  boost::lexical_cast<std::string>(depaBy192NormCombo.SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy192NormCombo.SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+101280, slot, 0, depaBy192NormCombo.SS.maxLatest,
                                        expDepaLimit_ClkNorm, TR_NO_FLOAT, maxDepaLimit_ClkNorm, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
        
        if (abs(otaBy8NormCombo.SS.minEarliest) > abs(otaBy8NormCombo.SS.maxLatest))
            val = abs(otaBy8NormCombo.SS.minEarliest);
        else
            val= abs(otaBy8NormCombo.SS.maxLatest);

        logMsgStr= "Composite OTA 8 channel group. (Norm) SS. maxCh= "+  boost::lexical_cast<std::string>(otaBy8NormCombo.SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(otaBy8NormCombo.SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+101300, slot, 0, val,
                                        expOTAClkNormLimit_perSpear, TR_NO_FLOAT, maxOTAClkNormLimit_perSpear, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        if (abs(otaBy192NormCombo.SS.minEarliest) > abs(otaBy192NormCombo.SS.maxLatest))
            val = abs(otaBy192NormCombo.SS.minEarliest);
        else
            val = abs(otaBy192NormCombo.SS.maxLatest);


        logMsgStr= "Composite OTA 192 channel group. (Norm) SS. maxCh= "+  boost::lexical_cast<std::string>(otaBy192NormCombo.SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(otaBy192NormCombo.SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+101320, slot, 0, val,
                                        expOTAClkNormLimit, TR_NO_FLOAT, maxOTAClkNormLimit, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

                                       ////////////////// _VT_DH /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy192VttCombo_VT_DH.SS.minEarliest) > abs(depaBy192VttCombo_VT_DH.SS.maxLatest))
            val = abs(depaBy192VttCombo_VT_DH.SS.minEarliest);
        else
            val = abs(depaBy192VttCombo_VT_DH.SS.maxLatest);
                                      
        logMsgStr= "Composite DEPA 192 channel group. (IO Edge_VT_DH) SS. maxCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_VT_DH.SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_VT_DH.SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+101362, slot, 0, val,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                 ///////////////////////////// _VT_DL /////////////////////
                                       
        //get the worst out of the earliest and latest.
        if (abs(depaBy192VttCombo_VT_DL.SS.minEarliest) > abs(depaBy192VttCombo_VT_DL.SS.maxLatest))
            val = abs(depaBy192VttCombo_VT_DL.SS.minEarliest);
        else
            val = abs(depaBy192VttCombo_VT_DL.SS.maxLatest);
        logMsgStr= "Composite DEPA 192 channel group. (IO Edge_VT_DL) SS. maxCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_VT_DL.SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_VT_DL.SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+101364, slot, 0, val,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                  ///////////////////////////// _DH_VT /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy192VttCombo_DH_VT.SS.minEarliest) > abs(depaBy192VttCombo_DH_VT.SS.maxLatest))
            val = abs(depaBy192VttCombo_DH_VT.SS.minEarliest);
        else
            val = abs(depaBy192VttCombo_DH_VT.SS.maxLatest);
        logMsgStr= "Composite DEPA 192 channel group. (IO Edge_DH_VT) SS. maxCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_DH_VT.SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_DH_VT.SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+101366, slot, 0, val,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
                                      
                                    ///////////////////////////// _DL_VT /////////////////////
        //get the worst out of the earliest and latest.
        if (abs(depaBy192VttCombo_DL_VT.SS.minEarliest) > abs(depaBy192VttCombo_DL_VT.SS.maxLatest))
            val = abs(depaBy192VttCombo_DL_VT.SS.minEarliest);
        else
            val = abs(depaBy192VttCombo_DL_VT.SS.maxLatest);
        logMsgStr= "Composite DEPA 192 channel group. (IO Edge_DL_VT) SS. maxCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_DL_VT.SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy192VttCombo_DL_VT.SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+101368, slot, 0, val,
                                        expDepaLimit, TR_NO_FLOAT, maxDepaLimit, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());

        logMsgStr= "Composite DEPA 192 channel group. (Clock) SS. maxCh= "+  boost::lexical_cast<std::string>(depaBy192ClkCombo.SS.chanLatest)+
          ". minCh= "+  boost::lexical_cast<std::string>(depaBy192ClkCombo.SS.chanEarliest);
        statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                        TestID+101400, slot, 0, depaBy192ClkCombo.SS.maxLatest,
                                        expDepaLimit_ClkNorm, TR_NO_FLOAT, maxDepaLimit_ClkNorm, 
                                        DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                        logMsgStr.c_str());
}

void PSM5_GX1TimingVerifyTest::setupMode(const utl_IPinML& iPins, Core::HWContext &hwc, const utl_IPinML& compPins, int mode,
                                 int pwrMode, int point, int direction, std::ostringstream &logMsg, int cmpMode)
{
    GXDigitalSupport &gx1SuppRef(GXDigitalSupport::reference());
    PinML allTCalPins = UTL_GetPinMLFromPgid(iPins.GetPgid());  
    PinML cmpTCalPins = UTL_GetPinMLFromPgid(compPins.GetPgid());  

    theDrvMode= (DRV_MODE) mode;
    thePwrMode= (PWR_MODE) pwrMode;
    thePoint  = (POINT) point;
    theCmpMode= (CMP_MODE) cmpMode;
    if (thePwrMode == SS)
        logMsg << DRV_MODE_Str[mode]<<" "<< CMP_MODE_Str[cmpMode]<<" "<< PWR_MODE_Str[pwrMode]<<" Swing="<< POINTSS_Dbl[point];
    else
    logMsg << DRV_MODE_Str[mode]<<" "<< CMP_MODE_Str[cmpMode]<<" "<< PWR_MODE_Str[pwrMode]<<" Swing="<< POINT_Dbl[point];

    TestID = (cmpMode *100000) + (mode *10000) + (pwrMode *1000) + (point*500);
    using namespace LTXC::PHX_GX1::SEG1; // StgPat FPGA registers.

    // Load levels Cal to Super speed
    //lvlMode = 0 : default
    //        = 1 : High speed
    //        = 2 : Super speed
    gx1SuppRef.updateCal(iPins, 1);

    switch (thePwrMode) {
    case(HS): 
        // Load levels Cal to hispeed speed
        gx1SuppRef.updateCal(iPins,  1);
        DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HIVOLTAGE");
        DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");
        break;
    case(HV): 
        DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");
        DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HIVOLTAGE");
        DIGITAL.SetInstrumentMode(cmpTCalPins, "GX1:PWRMODE:HISPEED"); // termination pins should always be in HS mode
        break;
    case(SS):
        gx1SuppRef.updateCal(compPins, 2);
        DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HIVOLTAGE");
        DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:HISPEED");
        DIGITAL.SetInstrumentMode(allTCalPins, "GX1:PWRMODE:FASTEDGE");
        gx1SuppRef.setSuperSpeedMode(iPins); // super speed mode
        break;
    default:
        break;
    }

    gx1SuppRef.updateCal(compPins, 2);
    using namespace LTXC::PHX_GX1::SEG1; // StgPat FPGA registers.

    gx1SuppRef.setSuperSpeedMode(compPins); // terminate in super speed mode

    double dVih = 3.0, dVil = 0.0; 
    double dVoh = 0.75, dVol = 5.0;
    double dvtt=1.5;

    //double the swing for the applicator to get a 3v Swing.
    if ( (theDrvMode ==DL_VTT) || (theDrvMode ==DH_VTT) || (theDrvMode ==VTT_DL) || (theDrvMode ==VTT_DH) ){
        if (thePwrMode == SS){
            dVih = 5.2, dVil = 0.0;  
        }
        else{
            dVih = 5.50, dVil = -0.50;  
        }
    }
 
    //the following will default the levels and set the right timing Cal swing
    DIGITAL.SetVih(allTCalPins, dVih);
    DIGITAL.SetVil(allTCalPins, dVil);
    DIGITAL.SetVref(allTCalPins, dvtt);
    GXModesCache *calCache(GXModesCache::instance());
    // Load Cal to HW. 
    calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false);

    if (thePwrMode == SS){
        dVih= dvtt + (POINTSS_Dbl[point]/2.0);
        dVil= dvtt - (POINTSS_Dbl[point]/2.0);
    } else{
        dVih= dvtt + (POINT_Dbl[point]/2.0);
        dVil= dvtt - (POINT_Dbl[point]/2.0);
    }
    dVoh= dVil + ((dVih-dVil)*0.5) ; // 50% of the swing 

    using namespace LTXC::PHX_GX1::SEG1::STG; // StgPat registers
    switch (theDrvMode) {
    case(DH):
        thePattern = "Norm";
        theEdgePolarity= RISE;
        searchSecondPeriod = false;
        dVoh= dVil + ((dVih-dVil)*0.50); // 50% of the swing starting from DL on the rising
        DIGITAL.SetDriveMode(allTCalPins,DIGITAL_DRV_MODE_OFF );//vtt is used as termination
        DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
        break;
    case(DL): 
        thePattern = "Norm";
        theEdgePolarity= FALL;
        searchSecondPeriod = true;
        dVoh=  dVil + ((dVih-dVil)*0.50);// 50% of the swing starting from DL on the rising
        DIGITAL.SetDriveMode(allTCalPins,DIGITAL_DRV_MODE_OFF );//vtt is used as termination
        DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
        break;
    case(DH2):
        thePattern = "Clock";
        theEdgePolarity= RISE;
        searchSecondPeriod = false;
        dVoh= dVil + ((dVih-dVil)*0.50) ; // 50% of the swing starting from DL on the rising
        DIGITAL.SetDriveMode(allTCalPins,DIGITAL_DRV_MODE_OFF );//vtt is used as termination
        DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (1 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
        DcvUtils::RegWrite(compPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);// compare pins don't need to be in clock mode
        break;
    case(DL2):
        thePattern = "Clock";
        theEdgePolarity= FALL;
        searchSecondPeriod = true;
        dVoh=  dVil + ((dVih-dVil)*0.50);// 50% of the swing starting from DL on the rising
        DIGITAL.SetDriveMode(allTCalPins,DIGITAL_DRV_MODE_OFF );//vtt is used as termination
        DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (1 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
        DcvUtils::RegWrite(compPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);// compare pins don't need to be in clock mode
        break;
    case(DL_VTT):
        thePattern = "VTT_DL";
        theEdgePolarity= RISE;
        searchSecondPeriod = false;
        dVoh= dVil + ((dVih-dVil)*0.50) ; // 50% of the swing starting from DL on the rising
        dvtt = dVih;
        dVih=1.5;
        DIGITAL.SetDriveMode(allTCalPins,DIGITAL_DRV_MODE_HIGH );//in vtt mode the vih is used as termination
        DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
        break;
    case(VTT_DL):
        thePattern = "VTT_DL";
        theEdgePolarity= FALL;
        searchSecondPeriod = true;
        dVoh=  dVil + ((dVih-dVil)*0.50);// 50% of the swing starting from DL on the rising
        dvtt = dVih;
        dVih=1.5;
        DIGITAL.SetDriveMode(allTCalPins,DIGITAL_DRV_MODE_HIGH );//in vtt mode the vih is used as termination
        DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
        break;
    case(DH_VTT):
        thePattern = "VTT_DH";
        theEdgePolarity= FALL;
        searchSecondPeriod = false;
        dVoh=  dVil + ((dVih-dVil)*0.50);// 50% of the swing starting from DL on the rising
        dvtt = dVil;
        //dVih=3.0;
        dVil=1.5;
        DIGITAL.SetDriveMode(allTCalPins,DIGITAL_DRV_MODE_LOW );//in vtt mode the vil is used as termination
        DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
        break;
    case(VTT_DH):
        thePattern = "VTT_DH";
        theEdgePolarity= RISE;
        searchSecondPeriod = true;
        dVoh= dVil + ((dVih-dVil)*0.50) ; // 50% of the swing starting from DL on the rising
        dvtt = dVil;
        //dVih=3.0;
        dVil=1.5;
        DIGITAL.SetDriveMode(allTCalPins,DIGITAL_DRV_MODE_LOW );//in vtt mode the vil is used as termination
        DcvUtils::RegWrite(iPins, TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE | (0 << TG_MODE_DRV_CLKMODE_OFFSET), 0);
        break;
    default:
        break;
    }
    if (direction == odd)
        thePattern +="Odd";
    else
        thePattern +="Even";

    logMsg <<" vih="<<dVih <<" vil="<<dVil <<" vtt="<< dvtt<<" voh="<<dVoh;

    switch (theCmpMode) {
    case(CMPHA): 
        // Meas the Compare edges. using the Drive High normal HS.
        DcvUtils::RegWrite(iPins, TG_MODE_STB, TG_MODE_STB_FRCPTR_WE | (2 << TG_MODE_STB_FRCPTR_OFFSET), 0); // 2==ForceA
        break;
    case(CMPHB): 
        // Meas the Compare edges. using the Drive High normal HS.
        DcvUtils::RegWrite(iPins, TG_MODE_STB, TG_MODE_STB_FRCPTR_WE | (3 << TG_MODE_STB_FRCPTR_OFFSET), 0); // 3==ForceB
        break;
    case(CMPLA): 
        // Meas the Compare edges. using the Drive High normal HS.
        theEdgePolarity= FALL;
        dVoh= 5.0 ; // stay away from noise
        dVol= dVil + ((dVih-dVil)*0.50) ; // 50% of the swing starting from DL on the rising

        thePattern +="ExpL";
        DcvUtils::RegWrite(iPins, TG_MODE_STB, TG_MODE_STB_FRCPTR_WE | (2 << TG_MODE_STB_FRCPTR_OFFSET), 0); // 2==ForceA
        break;
    case(CMPLB): 
        // Meas the Compare edges. using the Drive High normal HS.
        theEdgePolarity= FALL;
        dVoh= 5.0 ; // stay away from noise
        dVol= dVil + ((dVih-dVil)*0.50) ; // 50% of the swing starting from DL on the rising
        thePattern +="ExpL";
        DcvUtils::RegWrite(iPins, TG_MODE_STB, TG_MODE_STB_FRCPTR_WE | (3 << TG_MODE_STB_FRCPTR_OFFSET), 0); // 3==ForceB
        break;
    default:
        break;
    }

    DIGITAL.SetVih(allTCalPins, dVih);
    DIGITAL.SetVil(allTCalPins, dVil);
    DIGITAL.SetVoh(allTCalPins, dVoh); // set to the 50% swing
    DIGITAL.SetVol(allTCalPins, dVol);
    DIGITAL.SetVref(allTCalPins, dvtt);

}

void PSM5_GX1TimingVerifyTest::getGx1FixtureCalVal(const utl_IPinML& iPins, std::map <std::string,double> &diLengths)
{
    double diLengthLower = 0.0;
    double diLengthUpper = 0.0;
    DiagSupportLib::GetCharParameter("DILengthLower", diLengthLower);
    DiagSupportLib::GetCharParameter("DILengthUpper", diLengthUpper);
    bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    if (isSim)
    {
        for (utl_IPinMLIter pIter = iPins.Begin(); !pIter.End(); ++ pIter)
        {
            UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
            const char *res_name = RM -> GetResourceName((*pIter).GetResource());
            diLengths[res_name] = 0.0;
        }
    }
    else
    {
        utl_IPinMLIter pIter;
        FloatM1D Offs(pins.GetNumPins(), -100.0);
        UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
        string Buff;
        utl_IRWFloatM1DIter FD(Offs, pIter);
        for (pIter = iPins.Begin(); !pIter.End(); ++ pIter)
        {
            const char *res_name = RM -> GetResourceName((*pIter).GetResource());
            int chan = (*pIter).GetBoardChannel();
            int slot = (*pIter).GetBoardSlot();
            
            if (res_name != NULL) {
                if ((res_name[0] >= '0') && (res_name[0] <= '9')) {
                    Buff = "DP";
                    Buff += res_name;
                    res_name = Buff.c_str();
                }
                if (chan < 128)
                    diLengths[res_name] = diLengthLower;
                else
                    diLengths[res_name] = diLengthUpper;
            }
        }
    }
}

bool PSM5_GX1TimingVerifyTest::doRawMeas(std::ostringstream &logMsg, Core::HWContext &hwc, const Core::Resource &rsrcCompare, rawMeasLimitsStruct& lim, rawMeasLimitsStruct& lim2){
    rawMeasLimitsStruct limits{0.0, 0.0, 0.0}; 
    bool anyFail(false);
    //////////////////////////////////////////////////////////////////////////////////
    // Do measurements one pin at a time.
    //////////////////////////////////////////////////////////////////////////////////
    Core::Register &reg(hwc.getRegister());   
    int vec_index=0;

    double depaExpLim = 0.0, /*depaMinLim ,*/ depaMaxLim = 0.0;
    double depaExpLimPerSpear = 0.0, /*depaMinLimPerSpear ,*/ depaMaxLimPerSpear = 0.0;
    int dlogTestID = TestID;

    switch (theDrvMode) {
    case DH:
    case DL:
    case DH2:
    case DL2:
        if (( thePwrMode == HS) ||( thePwrMode == SS)) {
            depaExpLim= expDepaLimit_ClkNorm, /*depaMinLim= minDepaLimit_ClkNorm,*/ depaMaxLim= maxDepaLimit_ClkNorm;
            depaExpLimPerSpear= expDepaLimit_ClkNormPerSpear, /*depaMinLimPerSpear= minDepaLimit_ClkNormPerSpear,*/ depaMaxLimPerSpear= maxDepaLimit_ClkNormPerSpear;
        }
        else{
            depaExpLim= expDepaLimit_HV_ClkNorm, /*depaMinLim= minDepaLimit_HV_ClkNorm,*/ depaMaxLim= maxDepaLimit_HV_ClkNorm;
            depaExpLimPerSpear= expDepaLimit_HV_ClkNormPerSpear, /*depaMinLimPerSpear= minDepaLimit_HV_ClkNormPerSpear,*/ depaMaxLimPerSpear= maxDepaLimit_HV_ClkNormPerSpear;
        }
        break;
    case DL_VTT:
    case VTT_DL:
    case DH_VTT: 
    case VTT_DH:
        if (( thePwrMode == HS)||( thePwrMode == SS)){
            depaExpLim= expDepaLimit, /*depaMinLim= minDepaLimit,*/ depaMaxLim= maxDepaLimit;
            depaExpLimPerSpear= expDepaLimitPerSpear, /*depaMinLimPerSpear= minDepaLimitPerSpear,*/ depaMaxLimPerSpear= maxDepaLimitPerSpear;
        }
        else{
            depaExpLim= expDepaLimit_HV, /*depaMinLim= minDepaLimit_HV,*/ depaMaxLim= maxDepaLimit_HV;
            depaExpLimPerSpear= expDepaLimit_HVPerSpear, /*depaMinLimPerSpear= minDepaLimit_HVPerSpear,*/ depaMaxLimPerSpear= maxDepaLimit_HVPerSpear;
        }
        
        break;
    default:
        break;
    }
  
    for (Core::SlotRsrcIter slotItrCompare(rsrcCompare); !slotItrCompare.atEnd(); ++slotItrCompare) { // this will loop on all slots

        int slot    = slotItrCompare.getSlotId();
        int cage = slot/FIRST_THCTL_SLOT;
        double earliestMeas, latestMeas;
        double minEarliestMeas=999999, maxLatestMeas=-99999;
        double minEarliestMeasperSpear=999999, maxLatestMeasperSpear=-99999;
        double minMeas=999999, maxMeas=-99999; // mean measurements
        int  minEarliestMeasCh=0, maxLatestMeasCh=0;
        int  minEarliestMeasperSpearCh=0, maxLatestMeasperSpearCh=0;
        int  minMeasCh=0, maxMeasCh=0; // mean measurements

        // Get the cal data ready for the current slot

        for (Core::RsrcItemIter rItrCompare(*slotItrCompare); !rItrCompare.atEnd(); ++rItrCompare, ++vec_index){

            int chNum   = rItrCompare.getInstrRelativeId();

            Core::HWContext::ResourcePusher pushit(hwc, *rItrCompare);
            double measVal=0.0;
            UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();

            locateEdge(hwc, reg, measVal, slot, chNum, earliestMeas, latestMeas, logMsg);

            switch (theDrvMode) {
            case DH:
            case DL:
                if (thePwrMode == HS)
                {
                    if (chNum < 128)
                    {
                        dlogTestID = TestID;
                        limits = lim;
                    }
                    else
                    {
                        dlogTestID = TestID + 500;
                        limits = lim2;

                        // apply offset for chan 128-191
                        if ((!isSim) && (theDrvMode == DL))
                        {
                            measVal -= LONG_PATH_OFFSET;
                            earliestMeas -= LONG_PATH_OFFSET;
                            latestMeas -= LONG_PATH_OFFSET;
                        }
                    }
                }
                break;
            default:
                break;
            }

            if (LTXC::Core::TesterBusIf().isSimMode()) 
            {
                measVal= limits.exp;
                earliestMeas = limits.exp;
                latestMeas = limits.exp;
            }

            string logMsgStr = "";

            if (extraLog)
            {
                logMsgStr = "Earliest" + logMsg.str();
                statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                               dlogTestID+10, slot, chNum, earliestMeas,
                                               limits.exp, limits.lo, limits.hi, 
                                               DLOG_SCALE_AUTO, DLOG_UNIT_SEC,
                                               //logMsg.str().c_str());
                                                logMsgStr.c_str());
            }

            logMsgStr= "Mean" + logMsg.str();
            statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                           dlogTestID+20, slot, chNum, measVal,
                                           limits.exp, limits.lo, limits.hi, 
                                           DLOG_SCALE_AUTO, DLOG_UNIT_SEC,
                                           //logMsg.str().c_str());
                                            logMsgStr.c_str());

            if (extraLog)
            {
                logMsgStr= "Latest" + logMsg.str();
                statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                               dlogTestID+30, slot, chNum, latestMeas,
                                               limits.exp, limits.lo, limits.hi, 
                                               DLOG_SCALE_AUTO, DLOG_UNIT_SEC,
                                               //logMsg.str().c_str());
                                                logMsgStr.c_str());
            }

            measVal = measVal - CmpAdjby8Vrf[chNum].val0;
            earliestMeas = earliestMeas- CmpAdjby8Vrf[chNum].val0;
            latestMeas = latestMeas - CmpAdjby8Vrf[chNum].val0;

            if (statusPSM5Cage[cage]){
                if (minEarliestMeas > earliestMeas){
                    minEarliestMeas = earliestMeas;
                    minEarliestMeasCh = chNum;
                }
                
                if (maxLatestMeas < latestMeas){
                    maxLatestMeas = latestMeas;
                    maxLatestMeasCh = chNum;
                }
                
                if (minEarliestMeasperSpear > earliestMeas){
                    minEarliestMeasperSpear = earliestMeas;
                    minEarliestMeasperSpearCh = chNum;
                }
                
                if (maxLatestMeasperSpear < latestMeas){
                    maxLatestMeasperSpear = latestMeas;
                    maxLatestMeasperSpearCh = chNum; 
                }
                
                if (minMeas > measVal){
                    minMeas = measVal;
                    minMeasCh = chNum;
                }
                
                if (maxMeas < measVal){
                    maxMeas = measVal;
                    maxMeasCh = chNum;
                }

                int mod8Ch=(chNum&0xfff8);
                switch (theDrvMode) {
                    case DH:
                    case DL:
                        if ( thePwrMode == HS){
                            if ( DepaData_Norm.HS.minEarliest > earliestMeas){
                                DepaData_Norm.HS.minEarliest=earliestMeas;
                                DepaData_Norm.HS.chanEarliest=chNum;
                            }  

                             if ( DepaData_Norm.HS.maxLatest < latestMeas){
                                 DepaData_Norm.HS.maxLatest=latestMeas;
                                 DepaData_Norm.HS.chanLatest=chNum;
                             }

                             //per spear.
                            if ( DepaDataMap_Norm[mod8Ch].HS.minEarliest > earliestMeas){
                                DepaDataMap_Norm[mod8Ch].HS.minEarliest=earliestMeas;
                                DepaDataMap_Norm[mod8Ch].HS.chanEarliest=chNum;
                            }  
                             if ( DepaDataMap_Norm[mod8Ch].HS.maxLatest < latestMeas){
                                 DepaDataMap_Norm[mod8Ch].HS.maxLatest=latestMeas;
                                 DepaDataMap_Norm[mod8Ch].HS.chanLatest=chNum;
                             }
                             //per pin.
                            if ( DepaPPDataMap_Norm[chNum].HS.minEarliest > earliestMeas){
                                DepaPPDataMap_Norm[chNum].HS.minEarliest=earliestMeas;
                                DepaPPDataMap_Norm[chNum].HS.chanEarliest=chNum;
                            }  
                             if ( DepaPPDataMap_Norm[chNum].HS.maxLatest < latestMeas){
                                 DepaPPDataMap_Norm[chNum].HS.maxLatest=latestMeas;
                                 DepaPPDataMap_Norm[chNum].HS.chanLatest=chNum;
                             }
                        }
                        else if ( thePwrMode == HV){ // HV
                            if ( DepaData_Norm.HV.minEarliest > earliestMeas){
                                DepaData_Norm.HV.minEarliest=earliestMeas;
                                DepaData_Norm.HV.chanEarliest=chNum;
                            }  
                            if ( DepaData_Norm.HV.maxLatest < latestMeas){
                                DepaData_Norm.HV.maxLatest=latestMeas;
                                DepaData_Norm.HV.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_Norm[mod8Ch].HV.minEarliest > earliestMeas){
                                DepaDataMap_Norm[mod8Ch].HV.minEarliest=earliestMeas;
                                DepaDataMap_Norm[mod8Ch].HV.chanEarliest=chNum;
                            }  

                            if ( DepaDataMap_Norm[mod8Ch].HV.maxLatest < latestMeas){
                                DepaDataMap_Norm[mod8Ch].HV.maxLatest=latestMeas;
                                DepaDataMap_Norm[mod8Ch].HV.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_Norm[chNum].HV.minEarliest > earliestMeas){
                                DepaPPDataMap_Norm[chNum].HV.minEarliest=earliestMeas;
                                DepaPPDataMap_Norm[chNum].HV.chanEarliest=chNum;
                            }  

                            if ( DepaPPDataMap_Norm[chNum].HV.maxLatest < latestMeas){
                                DepaPPDataMap_Norm[chNum].HV.maxLatest=latestMeas;
                                DepaPPDataMap_Norm[chNum].HV.chanLatest=chNum;
                            }
                        }//end of HV
                        else{ // SS
                            if ( DepaData_Norm.SS.minEarliest > earliestMeas){
                                DepaData_Norm.SS.minEarliest=earliestMeas;
                                DepaData_Norm.SS.chanEarliest=chNum;
                            }  
                             if ( DepaData_Norm.SS.maxLatest < latestMeas){
                                 DepaData_Norm.SS.maxLatest=latestMeas;
                                 DepaData_Norm.SS.chanLatest=chNum;
                             }
                             //per spear.
                            if ( DepaDataMap_Norm[mod8Ch].SS.minEarliest > earliestMeas){
                                DepaDataMap_Norm[mod8Ch].SS.minEarliest=earliestMeas;
                                DepaDataMap_Norm[mod8Ch].SS.chanEarliest=chNum;
                            }  

                             if ( DepaDataMap_Norm[mod8Ch].SS.maxLatest < latestMeas){
                                 DepaDataMap_Norm[mod8Ch].SS.maxLatest=latestMeas;
                                 DepaDataMap_Norm[mod8Ch].SS.chanLatest=chNum;
                             }
                             //per pin.
                            if ( DepaPPDataMap_Norm[chNum].SS.minEarliest > earliestMeas){
                                DepaPPDataMap_Norm[chNum].SS.minEarliest=earliestMeas;
                                DepaPPDataMap_Norm[chNum].SS.chanEarliest=chNum;
                            }  

                             if ( DepaPPDataMap_Norm[chNum].SS.maxLatest < latestMeas){
                                 DepaPPDataMap_Norm[chNum].SS.maxLatest=latestMeas;
                                 DepaPPDataMap_Norm[chNum].SS.chanLatest=chNum;
                             }
                        }//end of SS

                    case DH2:
                    case DL2:
                        if ( thePwrMode == HS){
                            if ( DepaData_Clk.HS.minEarliest > earliestMeas){
                                DepaData_Clk.HS.minEarliest=earliestMeas;
                                DepaData_Clk.HS.chanEarliest=chNum;
                            }  
                            
                            if ( DepaData_Clk.HS.maxLatest < latestMeas){
                                DepaData_Clk.HS.maxLatest=latestMeas;
                                DepaData_Clk.HS.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_Clk[mod8Ch].HS.minEarliest > earliestMeas){
                                DepaDataMap_Clk[mod8Ch].HS.minEarliest=earliestMeas;
                                DepaDataMap_Clk[mod8Ch].HS.chanEarliest=chNum;
                            }  
                            
                            if ( DepaDataMap_Clk[mod8Ch].HS.maxLatest < latestMeas){
                                DepaDataMap_Clk[mod8Ch].HS.maxLatest=latestMeas;
                                DepaDataMap_Clk[mod8Ch].HS.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaPPDataMap_Clk[chNum].HS.minEarliest > earliestMeas){
                                DepaPPDataMap_Clk[chNum].HS.minEarliest=earliestMeas;
                                DepaPPDataMap_Clk[chNum].HS.chanEarliest=chNum;
                            }  
                            
                            if ( DepaPPDataMap_Clk[chNum].HS.maxLatest < latestMeas){
                                DepaPPDataMap_Clk[chNum].HS.maxLatest=latestMeas;
                                DepaPPDataMap_Clk[chNum].HS.chanLatest=chNum;
                            }
                        }
                        else if ( thePwrMode == HV){ // HV
                            if ( DepaData_Clk.HV.minEarliest > earliestMeas){
                                DepaData_Clk.HV.minEarliest=earliestMeas;
                                DepaData_Clk.HV.chanEarliest=chNum;
                            }  
                            
                            if ( DepaData_Clk.HV.maxLatest < latestMeas){
                                DepaData_Clk.HV.maxLatest=latestMeas;
                                DepaData_Clk.HV.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_Clk[mod8Ch].HV.minEarliest > earliestMeas){
                                DepaDataMap_Clk[mod8Ch].HV.minEarliest=earliestMeas;
                                DepaDataMap_Clk[mod8Ch].HV.chanEarliest=chNum;
                            }  
                            
                            if ( DepaDataMap_Clk[mod8Ch].HV.maxLatest < latestMeas){
                                DepaDataMap_Clk[mod8Ch].HV.maxLatest=latestMeas;
                                DepaDataMap_Clk[mod8Ch].HV.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_Clk[chNum].HV.minEarliest > earliestMeas){
                                DepaPPDataMap_Clk[chNum].HV.minEarliest=earliestMeas;
                                DepaPPDataMap_Clk[chNum].HV.chanEarliest=chNum;
                            }  
                            
                            if ( DepaPPDataMap_Clk[chNum].HV.maxLatest < latestMeas){
                                DepaPPDataMap_Clk[chNum].HV.maxLatest=latestMeas;
                                DepaPPDataMap_Clk[chNum].HV.chanLatest=chNum;
                            }
                        }//end of HV
                        else{ // SS
                            if ( DepaData_Clk.SS.minEarliest > earliestMeas){
                                DepaData_Clk.SS.minEarliest=earliestMeas;
                                DepaData_Clk.SS.chanEarliest=chNum;
                            }
                            if ( DepaData_Clk.SS.maxLatest < latestMeas){
                                DepaData_Clk.SS.maxLatest=latestMeas;
                                DepaData_Clk.SS.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_Clk[mod8Ch].SS.minEarliest > earliestMeas){
                                DepaDataMap_Clk[mod8Ch].SS.minEarliest=earliestMeas;
                                DepaDataMap_Clk[mod8Ch].SS.chanEarliest=chNum;
                            }  
                            
                            if ( DepaDataMap_Clk[mod8Ch].SS.maxLatest < latestMeas){
                                DepaDataMap_Clk[mod8Ch].SS.maxLatest=latestMeas;
                                DepaDataMap_Clk[mod8Ch].SS.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_Clk[chNum].SS.minEarliest > earliestMeas){
                                DepaPPDataMap_Clk[chNum].SS.minEarliest=earliestMeas;
                                DepaPPDataMap_Clk[chNum].SS.chanEarliest=chNum;
                            }  
                            
                            if ( DepaPPDataMap_Clk[chNum].SS.maxLatest < latestMeas){
                                DepaPPDataMap_Clk[chNum].SS.maxLatest=latestMeas;
                                DepaPPDataMap_Clk[chNum].SS.chanLatest=chNum;
                            }
                        }//end of SS

                    case DL_VTT:// The VTT includes all (Norm, Clk and Vtt)
                    case VTT_DL:
                    case DH_VTT: 
                    case VTT_DH:
                        if ( thePwrMode == HS){
                            if ( DepaData_VTT.HS.minEarliest > earliestMeas){
                                DepaData_VTT.HS.minEarliest=earliestMeas;
                                DepaData_VTT.HS.chanEarliest=chNum;
                            }  

                             if ( DepaData_VTT.HS.maxLatest < latestMeas){
                                 DepaData_VTT.HS.maxLatest=latestMeas;
                                 DepaData_VTT.HS.chanLatest=chNum;
                             }
                             //per spear.
                            if ( DepaDataMap_VTT[mod8Ch].HS.minEarliest > earliestMeas){
                                DepaDataMap_VTT[mod8Ch].HS.minEarliest=earliestMeas;
                                DepaDataMap_VTT[mod8Ch].HS.chanEarliest=chNum;
                            }  

                             if ( DepaDataMap_VTT[mod8Ch].HS.maxLatest < latestMeas){
                                 DepaDataMap_VTT[mod8Ch].HS.maxLatest=latestMeas;
                                 DepaDataMap_VTT[mod8Ch].HS.chanLatest=chNum;
                             }
                             //per pin.
                            if ( DepaPPDataMap_VTT[chNum].HS.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT[chNum].HS.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT[chNum].HS.chanEarliest=chNum;
                            }  

                             if ( DepaPPDataMap_VTT[chNum].HS.maxLatest < latestMeas){
                                 DepaPPDataMap_VTT[chNum].HS.maxLatest=latestMeas;
                                 DepaPPDataMap_VTT[chNum].HS.chanLatest=chNum;
                             }
                        }
                        else if ( thePwrMode == HV){ // HV
                            if ( DepaData_VTT.HV.minEarliest > earliestMeas){
                                DepaData_VTT.HV.minEarliest=earliestMeas;
                                DepaData_VTT.HV.chanEarliest=chNum;
                            }  

                            if ( DepaData_VTT.HV.maxLatest < latestMeas){
                                DepaData_VTT.HV.maxLatest=latestMeas;
                                DepaData_VTT.HV.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT[mod8Ch].HV.minEarliest > earliestMeas){
                                DepaDataMap_VTT[mod8Ch].HV.minEarliest=earliestMeas;
                                DepaDataMap_VTT[mod8Ch].HV.chanEarliest=chNum;
                            }  
                            if ( DepaDataMap_VTT[mod8Ch].HV.maxLatest < latestMeas){
                                DepaDataMap_VTT[mod8Ch].HV.maxLatest=latestMeas;
                                DepaDataMap_VTT[mod8Ch].HV.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT[chNum].HV.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT[chNum].HV.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT[chNum].HV.chanEarliest=chNum;
                            }  
                            if ( DepaPPDataMap_VTT[chNum].HV.maxLatest < latestMeas){
                                DepaPPDataMap_VTT[chNum].HV.maxLatest=latestMeas;
                                DepaPPDataMap_VTT[chNum].HV.chanLatest=chNum;
                            }
                        }//End of HV
                        else{ // SS
                            if ( DepaData_VTT.SS.minEarliest > earliestMeas){
                                DepaData_VTT.SS.minEarliest=earliestMeas;
                                DepaData_VTT.SS.chanEarliest=chNum;
                            }
                            if ( DepaData_VTT.SS.maxLatest < latestMeas){
                                DepaData_VTT.SS.maxLatest=latestMeas;
                                DepaData_VTT.SS.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT[mod8Ch].SS.minEarliest > earliestMeas){
                                DepaDataMap_VTT[mod8Ch].SS.minEarliest=earliestMeas;
                                DepaDataMap_VTT[mod8Ch].SS.chanEarliest=chNum;
                            }  
                            if ( DepaDataMap_VTT[mod8Ch].SS.maxLatest < latestMeas){
                                DepaDataMap_VTT[mod8Ch].SS.maxLatest=latestMeas;
                                DepaDataMap_VTT[mod8Ch].SS.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT[chNum].SS.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT[chNum].SS.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT[chNum].SS.chanEarliest=chNum;
                            }  
                            if ( DepaPPDataMap_VTT[chNum].SS.maxLatest < latestMeas){
                                DepaPPDataMap_VTT[chNum].SS.maxLatest=latestMeas;
                                DepaPPDataMap_VTT[chNum].SS.chanLatest=chNum;
                            }
                        }//End of SS
                        break;
                    default:
                        break;
                } // switch
                
                // The VTT is independent in this data save
                switch (theDrvMode) {
                    case DL_VTT:
                        if ( thePwrMode == HS){
                            if ( DepaData_VTT_DL_VT.HS.minEarliest > earliestMeas){
                                DepaData_VTT_DL_VT.HS.minEarliest=earliestMeas;
                                DepaData_VTT_DL_VT.HS.chanEarliest=chNum;
                            }  

                            if ( DepaData_VTT_DL_VT.HS.maxLatest < latestMeas){
                                DepaData_VTT_DL_VT.HS.maxLatest=latestMeas;
                                DepaData_VTT_DL_VT.HS.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT_DL_VT[mod8Ch].HS.minEarliest > earliestMeas){
                                DepaDataMap_VTT_DL_VT[mod8Ch].HS.minEarliest=earliestMeas;
                                DepaDataMap_VTT_DL_VT[mod8Ch].HS.chanEarliest=chNum;
                            }  

                            if ( DepaDataMap_VTT_DL_VT[mod8Ch].HS.maxLatest < latestMeas){
                                DepaDataMap_VTT_DL_VT[mod8Ch].HS.maxLatest=latestMeas;
                                DepaDataMap_VTT_DL_VT[mod8Ch].HS.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT_DL_VT[chNum].HS.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT_DL_VT[chNum].HS.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT_DL_VT[chNum].HS.chanEarliest=chNum;
                            }  

                            if ( DepaPPDataMap_VTT_DL_VT[chNum].HS.maxLatest < latestMeas){
                                DepaPPDataMap_VTT_DL_VT[chNum].HS.maxLatest=latestMeas;
                                DepaPPDataMap_VTT_DL_VT[chNum].HS.chanLatest=chNum;
                            }
                        }
                        else if ( thePwrMode == HV){ // HV
                            if ( DepaData_VTT_DL_VT.HV.minEarliest > earliestMeas){
                                DepaData_VTT_DL_VT.HV.minEarliest=earliestMeas;
                                DepaData_VTT_DL_VT.HV.chanEarliest=chNum;
                            }  

                            if ( DepaData_VTT_DL_VT.HV.maxLatest < latestMeas){
                                DepaData_VTT_DL_VT.HV.maxLatest=latestMeas;
                                DepaData_VTT_DL_VT.HV.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT_DL_VT[mod8Ch].HV.minEarliest > earliestMeas){
                                DepaDataMap_VTT_DL_VT[mod8Ch].HV.minEarliest=earliestMeas;
                                DepaDataMap_VTT_DL_VT[mod8Ch].HV.chanEarliest=chNum;
                            }  
                            if ( DepaDataMap_VTT_DL_VT[mod8Ch].HV.maxLatest < latestMeas){
                                DepaDataMap_VTT_DL_VT[mod8Ch].HV.maxLatest=latestMeas;
                                DepaDataMap_VTT_DL_VT[mod8Ch].HV.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT_DL_VT[chNum].HV.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT_DL_VT[chNum].HV.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT_DL_VT[chNum].HV.chanEarliest=chNum;
                            }  
                            if ( DepaPPDataMap_VTT_DL_VT[chNum].HV.maxLatest < latestMeas){
                                DepaPPDataMap_VTT_DL_VT[chNum].HV.maxLatest=latestMeas;
                                DepaPPDataMap_VTT_DL_VT[chNum].HV.chanLatest=chNum;
                            }
                        }//End of HV
                        else{ // SS
                             if ( DepaData_VTT_DL_VT.SS.minEarliest > earliestMeas){
                                 DepaData_VTT_DL_VT.SS.minEarliest=earliestMeas;
                                 DepaData_VTT_DL_VT.SS.chanEarliest=chNum;
                             }  

                             if ( DepaData_VTT_DL_VT.SS.maxLatest < latestMeas){
                                 DepaData_VTT_DL_VT.SS.maxLatest=latestMeas;
                                 DepaData_VTT_DL_VT.SS.chanLatest=chNum;
                             }
                             //per spear.
                             if ( DepaDataMap_VTT_DL_VT[mod8Ch].SS.minEarliest > earliestMeas){
                                 DepaDataMap_VTT_DL_VT[mod8Ch].SS.minEarliest=earliestMeas;
                                 DepaDataMap_VTT_DL_VT[mod8Ch].SS.chanEarliest=chNum;
                             }  
                             if ( DepaDataMap_VTT_DL_VT[mod8Ch].SS.maxLatest < latestMeas){
                                 DepaDataMap_VTT_DL_VT[mod8Ch].SS.maxLatest=latestMeas;
                                 DepaDataMap_VTT_DL_VT[mod8Ch].SS.chanLatest=chNum;
                             }
                             //per pin.
                             if ( DepaPPDataMap_VTT_DL_VT[chNum].SS.minEarliest > earliestMeas){
                                 DepaPPDataMap_VTT_DL_VT[chNum].SS.minEarliest=earliestMeas;
                                 DepaPPDataMap_VTT_DL_VT[chNum].SS.chanEarliest=chNum;
                             }  
                             if ( DepaPPDataMap_VTT_DL_VT[chNum].SS.maxLatest < latestMeas){
                                 DepaPPDataMap_VTT_DL_VT[chNum].SS.maxLatest=latestMeas;
                                 DepaPPDataMap_VTT_DL_VT[chNum].SS.chanLatest=chNum;
                             }
                        }//End of SS
                        break;
                    case VTT_DL:

                        if ( thePwrMode == HS){
                            if ( DepaData_VTT_VT_DL.HS.minEarliest > earliestMeas){
                                DepaData_VTT_VT_DL.HS.minEarliest=earliestMeas;
                                DepaData_VTT_VT_DL.HS.chanEarliest=chNum;
                            }  

                            if ( DepaData_VTT_VT_DL.HS.maxLatest < latestMeas){
                                DepaData_VTT_VT_DL.HS.maxLatest=latestMeas;
                                DepaData_VTT_VT_DL.HS.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT_VT_DL[mod8Ch].HS.minEarliest > earliestMeas){
                                DepaDataMap_VTT_VT_DL[mod8Ch].HS.minEarliest=earliestMeas;
                                DepaDataMap_VTT_VT_DL[mod8Ch].HS.chanEarliest=chNum;
                            }  

                            if ( DepaDataMap_VTT_VT_DL[mod8Ch].HS.maxLatest < latestMeas){
                                DepaDataMap_VTT_VT_DL[mod8Ch].HS.maxLatest=latestMeas;
                                DepaDataMap_VTT_VT_DL[mod8Ch].HS.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT_VT_DL[chNum].HS.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT_VT_DL[chNum].HS.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT_VT_DL[chNum].HS.chanEarliest=chNum;
                            }  

                            if ( DepaPPDataMap_VTT_VT_DL[chNum].HS.maxLatest < latestMeas){
                                DepaPPDataMap_VTT_VT_DL[chNum].HS.maxLatest=latestMeas;
                                DepaPPDataMap_VTT_VT_DL[chNum].HS.chanLatest=chNum;
                            }
                        }
                        else if ( thePwrMode == HV){ // HV
                            if ( DepaData_VTT_VT_DL.HV.minEarliest > earliestMeas){
                                DepaData_VTT_VT_DL.HV.minEarliest=earliestMeas;
                                DepaData_VTT_VT_DL.HV.chanEarliest=chNum;
                            }  

                            if ( DepaData_VTT_VT_DL.HV.maxLatest < latestMeas){
                                DepaData_VTT_VT_DL.HV.maxLatest=latestMeas;
                                DepaData_VTT_VT_DL.HV.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT_VT_DL[mod8Ch].HV.minEarliest > earliestMeas){
                                DepaDataMap_VTT_VT_DL[mod8Ch].HV.minEarliest=earliestMeas;
                                DepaDataMap_VTT_VT_DL[mod8Ch].HV.chanEarliest=chNum;
                            }  
                            if ( DepaDataMap_VTT_VT_DL[mod8Ch].HV.maxLatest < latestMeas){
                                DepaDataMap_VTT_VT_DL[mod8Ch].HV.maxLatest=latestMeas;
                                DepaDataMap_VTT_VT_DL[mod8Ch].HV.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT_VT_DL[chNum].HV.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT_VT_DL[chNum].HV.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT_VT_DL[chNum].HV.chanEarliest=chNum;
                            }  
                            if ( DepaPPDataMap_VTT_VT_DL[chNum].HV.maxLatest < latestMeas){
                                DepaPPDataMap_VTT_VT_DL[chNum].HV.maxLatest=latestMeas;
                                DepaPPDataMap_VTT_VT_DL[chNum].HV.chanLatest=chNum;
                            }
                        }//End of HV
                        else{ // SS
                            if ( DepaData_VTT_VT_DL.SS.minEarliest > earliestMeas){
                                DepaData_VTT_VT_DL.SS.minEarliest=earliestMeas;
                                DepaData_VTT_VT_DL.SS.chanEarliest=chNum;
                            }  

                            if ( DepaData_VTT_VT_DL.SS.maxLatest < latestMeas){
                                DepaData_VTT_VT_DL.SS.maxLatest=latestMeas;
                                DepaData_VTT_VT_DL.SS.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT_VT_DL[mod8Ch].SS.minEarliest > earliestMeas){
                                DepaDataMap_VTT_VT_DL[mod8Ch].SS.minEarliest=earliestMeas;
                                DepaDataMap_VTT_VT_DL[mod8Ch].SS.chanEarliest=chNum;
                            }  
                            if ( DepaDataMap_VTT_VT_DL[mod8Ch].SS.maxLatest < latestMeas){
                                DepaDataMap_VTT_VT_DL[mod8Ch].SS.maxLatest=latestMeas;
                                DepaDataMap_VTT_VT_DL[mod8Ch].SS.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT_VT_DL[chNum].SS.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT_VT_DL[chNum].SS.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT_VT_DL[chNum].SS.chanEarliest=chNum;
                            }  
                            if ( DepaPPDataMap_VTT_VT_DL[chNum].SS.maxLatest < latestMeas){
                                DepaPPDataMap_VTT_VT_DL[chNum].SS.maxLatest=latestMeas;
                                DepaPPDataMap_VTT_VT_DL[chNum].SS.chanLatest=chNum;
                            }
                        }
                        break;
                    case DH_VTT: 
                        if ( thePwrMode == HS){
                            if ( DepaData_VTT_DH_VT.HS.minEarliest > earliestMeas){
                                DepaData_VTT_DH_VT.HS.minEarliest=earliestMeas;
                                DepaData_VTT_DH_VT.HS.chanEarliest=chNum;
                            }  

                            if ( DepaData_VTT_DH_VT.HS.maxLatest < latestMeas){
                                DepaData_VTT_DH_VT.HS.maxLatest=latestMeas;
                                DepaData_VTT_DH_VT.HS.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT_DH_VT[mod8Ch].HS.minEarliest > earliestMeas){
                                DepaDataMap_VTT_DH_VT[mod8Ch].HS.minEarliest=earliestMeas;
                                DepaDataMap_VTT_DH_VT[mod8Ch].HS.chanEarliest=chNum;
                            }  

                            if ( DepaDataMap_VTT_DH_VT[mod8Ch].HS.maxLatest < latestMeas){
                                DepaDataMap_VTT_DH_VT[mod8Ch].HS.maxLatest=latestMeas;
                                DepaDataMap_VTT_DH_VT[mod8Ch].HS.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT_DH_VT[chNum].HS.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT_DH_VT[chNum].HS.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT_DH_VT[chNum].HS.chanEarliest=chNum;
                            }  

                            if ( DepaPPDataMap_VTT_DH_VT[chNum].HS.maxLatest < latestMeas){
                                DepaPPDataMap_VTT_DH_VT[chNum].HS.maxLatest=latestMeas;
                                DepaPPDataMap_VTT_DH_VT[chNum].HS.chanLatest=chNum;
                            }
                        }
                        else if ( thePwrMode == HV){ // HV
                            if ( DepaData_VTT_DH_VT.HV.minEarliest > earliestMeas){
                                DepaData_VTT_DH_VT.HV.minEarliest=earliestMeas;
                                DepaData_VTT_DH_VT.HV.chanEarliest=chNum;
                            }  

                            if ( DepaData_VTT_DH_VT.HV.maxLatest < latestMeas){
                                DepaData_VTT_DH_VT.HV.maxLatest=latestMeas;
                                DepaData_VTT_DH_VT.HV.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT_DH_VT[mod8Ch].HV.minEarliest > earliestMeas){
                                DepaDataMap_VTT_DH_VT[mod8Ch].HV.minEarliest=earliestMeas;
                                DepaDataMap_VTT_DH_VT[mod8Ch].HV.chanEarliest=chNum;
                            }  
                            if ( DepaDataMap_VTT_DH_VT[mod8Ch].HV.maxLatest < latestMeas){
                                DepaDataMap_VTT_DH_VT[mod8Ch].HV.maxLatest=latestMeas;
                                DepaDataMap_VTT_DH_VT[mod8Ch].HV.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT_DH_VT[chNum].HV.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT_DH_VT[chNum].HV.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT_DH_VT[chNum].HV.chanEarliest=chNum;
                            }  
                            if ( DepaPPDataMap_VTT_DH_VT[chNum].HV.maxLatest < latestMeas){
                                DepaPPDataMap_VTT_DH_VT[chNum].HV.maxLatest=latestMeas;
                                DepaPPDataMap_VTT_DH_VT[chNum].HV.chanLatest=chNum;
                            }
                        }//End of HV
                        else{ // SS
                            if ( DepaData_VTT_DH_VT.SS.minEarliest > earliestMeas){
                                DepaData_VTT_DH_VT.SS.minEarliest=earliestMeas;
                                DepaData_VTT_DH_VT.SS.chanEarliest=chNum;
                            }  

                            if ( DepaData_VTT_DH_VT.SS.maxLatest < latestMeas){
                                DepaData_VTT_DH_VT.SS.maxLatest=latestMeas;
                                DepaData_VTT_DH_VT.SS.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT_DH_VT[mod8Ch].SS.minEarliest > earliestMeas){
                                DepaDataMap_VTT_DH_VT[mod8Ch].SS.minEarliest=earliestMeas;
                                DepaDataMap_VTT_DH_VT[mod8Ch].SS.chanEarliest=chNum;
                            }  
                            if ( DepaDataMap_VTT_DH_VT[mod8Ch].SS.maxLatest < latestMeas){
                                DepaDataMap_VTT_DH_VT[mod8Ch].SS.maxLatest=latestMeas;
                                DepaDataMap_VTT_DH_VT[mod8Ch].SS.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT_DH_VT[chNum].SS.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT_DH_VT[chNum].SS.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT_DH_VT[chNum].SS.chanEarliest=chNum;
                            }  
                            if ( DepaPPDataMap_VTT_DH_VT[chNum].SS.maxLatest < latestMeas){
                                DepaPPDataMap_VTT_DH_VT[chNum].SS.maxLatest=latestMeas;
                                DepaPPDataMap_VTT_DH_VT[chNum].SS.chanLatest=chNum;
                            }
                        }//End of SS
                        break;
                    case VTT_DH:

                        if ( thePwrMode == HS){
                            if ( DepaData_VTT_VT_DH.HS.minEarliest > earliestMeas){
                                DepaData_VTT_VT_DH.HS.minEarliest=earliestMeas;
                                DepaData_VTT_VT_DH.HS.chanEarliest=chNum;
                            }  

                            if ( DepaData_VTT_VT_DH.HS.maxLatest < latestMeas){
                                DepaData_VTT_VT_DH.HS.maxLatest=latestMeas;
                                DepaData_VTT_VT_DH.HS.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT_VT_DH[mod8Ch].HS.minEarliest > earliestMeas){
                                DepaDataMap_VTT_VT_DH[mod8Ch].HS.minEarliest=earliestMeas;
                                DepaDataMap_VTT_VT_DH[mod8Ch].HS.chanEarliest=chNum;
                            }  

                            if ( DepaDataMap_VTT_VT_DH[mod8Ch].HS.maxLatest < latestMeas){
                                DepaDataMap_VTT_VT_DH[mod8Ch].HS.maxLatest=latestMeas;
                                DepaDataMap_VTT_VT_DH[mod8Ch].HS.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT_VT_DH[chNum].HS.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT_VT_DH[chNum].HS.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT_VT_DH[chNum].HS.chanEarliest=chNum;
                            }  

                            if ( DepaPPDataMap_VTT_VT_DH[chNum].HS.maxLatest < latestMeas){
                                DepaPPDataMap_VTT_VT_DH[chNum].HS.maxLatest=latestMeas;
                                DepaPPDataMap_VTT_VT_DH[chNum].HS.chanLatest=chNum;
                            }
                        }
                        else if ( thePwrMode == HV){ // HV
                            if ( DepaData_VTT_VT_DH.HV.minEarliest > earliestMeas){
                                DepaData_VTT_VT_DH.HV.minEarliest=earliestMeas;
                                DepaData_VTT_VT_DH.HV.chanEarliest=chNum;
                            }  

                            if ( DepaData_VTT_VT_DH.HV.maxLatest < latestMeas){
                                DepaData_VTT_VT_DH.HV.maxLatest=latestMeas;
                                DepaData_VTT_VT_DH.HV.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT_VT_DH[mod8Ch].HV.minEarliest > earliestMeas){
                                DepaDataMap_VTT_VT_DH[mod8Ch].HV.minEarliest=earliestMeas;
                                DepaDataMap_VTT_VT_DH[mod8Ch].HV.chanEarliest=chNum;
                            }  
                            if ( DepaDataMap_VTT_VT_DH[mod8Ch].HV.maxLatest < latestMeas){
                                DepaDataMap_VTT_VT_DH[mod8Ch].HV.maxLatest=latestMeas;
                                DepaDataMap_VTT_VT_DH[mod8Ch].HV.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT_VT_DH[chNum].HV.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT_VT_DH[chNum].HV.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT_VT_DH[chNum].HV.chanEarliest=chNum;
                            }  
                            if ( DepaPPDataMap_VTT_VT_DH[chNum].HV.maxLatest < latestMeas){
                                DepaPPDataMap_VTT_VT_DH[chNum].HV.maxLatest=latestMeas;
                                DepaPPDataMap_VTT_VT_DH[chNum].HV.chanLatest=chNum;
                            }
                        } //End of HV
                        else{ // SS
                            if ( DepaData_VTT_VT_DH.SS.minEarliest > earliestMeas){
                                DepaData_VTT_VT_DH.SS.minEarliest=earliestMeas;
                                DepaData_VTT_VT_DH.SS.chanEarliest=chNum;
                            }  

                            if ( DepaData_VTT_VT_DH.SS.maxLatest < latestMeas){
                                DepaData_VTT_VT_DH.SS.maxLatest=latestMeas;
                                DepaData_VTT_VT_DH.SS.chanLatest=chNum;
                            }
                            //per spear.
                            if ( DepaDataMap_VTT_VT_DH[mod8Ch].SS.minEarliest > earliestMeas){
                                DepaDataMap_VTT_VT_DH[mod8Ch].SS.minEarliest=earliestMeas;
                                DepaDataMap_VTT_VT_DH[mod8Ch].SS.chanEarliest=chNum;
                            }  
                            if ( DepaDataMap_VTT_VT_DH[mod8Ch].SS.maxLatest < latestMeas){
                                DepaDataMap_VTT_VT_DH[mod8Ch].SS.maxLatest=latestMeas;
                                DepaDataMap_VTT_VT_DH[mod8Ch].SS.chanLatest=chNum;
                            }
                            //per pin.
                            if ( DepaPPDataMap_VTT_VT_DH[chNum].SS.minEarliest > earliestMeas){
                                DepaPPDataMap_VTT_VT_DH[chNum].SS.minEarliest=earliestMeas;
                                DepaPPDataMap_VTT_VT_DH[chNum].SS.chanEarliest=chNum;
                            }  
                            if ( DepaPPDataMap_VTT_VT_DH[chNum].SS.maxLatest < latestMeas){
                                DepaPPDataMap_VTT_VT_DH[chNum].SS.maxLatest=latestMeas;
                                DepaPPDataMap_VTT_VT_DH[chNum].SS.chanLatest=chNum;
                            }
                        } //End of HV

                        break;

                    default:
                        break;
                }
              
            }//if (statusPSM5Cage[cage])
            else 
                anyFail=true;
          
            if (((chNum & 6)==6)&&(enableEPAStatistics)){
                std::string chNumStrPerSpear = boost::lexical_cast<std::string>(chNum&0xfff8);
                std::string maxPinStr = boost::lexical_cast<std::string>(maxLatestMeasperSpearCh);
                std::string minPinStr = boost::lexical_cast<std::string>(minEarliestMeasperSpearCh);
             
                logMsgStr= "EPA PerSpear this Mode maxCh= "+maxPinStr+" minCh= "+minPinStr + logMsg.str();
                statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                                TestID+40, slot, (chNum&0xfff8), (maxLatestMeasperSpear - minEarliestMeasperSpear)/2,
                                                depaExpLimPerSpear, TR_NO_FLOAT, depaMaxLimPerSpear, 
                                                DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                                logMsgStr.c_str());

                minEarliestMeasperSpear=999999; // reset the min for the next spear.
                maxLatestMeasperSpear=-99999; // reset the max for the next spear.
            }


        } //for (Core::RsrcItemIter rItrCompare(*slotItrCompare)

        if (enableEPAStatistics){
            std::string maxPinStr = boost::lexical_cast<std::string>(maxLatestMeasCh);
            std::string minPinStr = boost::lexical_cast<std::string>(minEarliestMeasCh);
            string logMsgStr= "EPA AllPins this Mode maxCh= "+maxPinStr+" minCh= "+minPinStr + logMsg.str();

            statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                            TestID+50, slot, 0, (maxLatestMeas - minEarliestMeas)/2,
                                            depaExpLim, TR_NO_FLOAT, depaMaxLim, 
                                            DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                            logMsgStr.c_str());

            maxPinStr = boost::lexical_cast<std::string>(maxMeasCh);
            minPinStr = boost::lexical_cast<std::string>(minMeasCh);
            logMsgStr= "Delta Mean AllPins this Mode maxCh= "+maxPinStr+" minCh= "+minPinStr + logMsg.str() ;
            statusPSM5Cage[cage] &= PSM5_Dlog::Reference().DLog(
                                            TestID+60, slot, 0, maxMeas - minMeas,
                                            expDeltaSkewLimitAll, TR_NO_FLOAT, maxDeltaSkewLimitAll, 
                                            DLOG_SCALE_NANO, DLOG_UNIT_SEC,
                                            logMsgStr.c_str());
        }
      
    } //for (Core::SlotRsrcIter slotItrCompare(rsrcCompare),
    
    return anyFail;
}

bool PSM5_GX1TimingVerifyTest::runtest(const utl_IPinML& allGx1Ipins)
{
    const PinML allGx1Pins(UTL_GetPinMLFromPgid(allGx1Ipins.GetPgid()));
    DiagSupportLib::GetCharParameter("Verbose", FixCal_VERBOSE);
    DiagSupportLib::GetCharParameter("Debug",FixCal_DEBUG);
    DiagSupportLib::GetCharParameter("ExtraLog", extraLog);
    
    if (FixCal_DEBUG == false) { FixCal_VERBOSE = 0; }  // Shut off any verbosity if DEBUG is disabled.
    
    isSim = LTXC::Core::TesterBusIf().isSimMode();

    UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(false); // to be able to call the driver with higher levels in HS mode.

    setLimits(allGx1Ipins); 

    //////////////////////////////////////////////////////////////////////////////////
    //LOAD the pattern(s) on all the GX1 boards.
    //////////////////////////////////////////////////////////////////////////////////
    std::string fileName = GetPatternFilePath("psm5","PSM5_GX1TimingVerify.xml");
    GX1DiagPatternLoader *loader(GX1DiagPatternLoader::instance());

    const Core::Resource rsrc(allGx1Ipins.GetFilteredTesterBusResource());
    // Get the resources for the PinML.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 

    Core::HWContext::ResourcePusher myPush(hwc, rsrc);
 
    //Making sure that any pattern is stopped *and* unloaded..." << std::endl;
    loader->stop(hwc);
    loader->unloadPatterns(hwc);
    
    loader->load(fileName.c_str(), hwc); // load all instruments

    // Set the pin drivers so that the I/O is under pattern control.
    DIGITAL.SetDriveMode(allGx1Pins, DIGITAL_DRV_MODE_OFF); 
    DIGITAL.SetDriveState(allGx1Pins, DIGITAL_DRV_STATE_LOW); 
    
    DIGITAL.Connect(allGx1Pins, DIGITAL_DCL_TO_DUT); 
    DIGITAL.SetLoadMode(allGx1Pins, DIGITAL_LD_MODE_VTT);

    // Get the test limits from the .xml file.
    rawMeasLimitsStruct rawMeasLimits, rawMeasLimitsLong; 
    rawMeasLimitsStruct OTAMeasLimits_DH, OTAMeasLimits_DL, OTAMeasLongLimits_DH, OTAMeasLongLimits_DL; 
    rawMeasLimitsStruct OTAMeasLimits{0.0, 0.0, 0.0}, OTAMeasLimits_HV, OTAMeasLimits_SS; 
    rawMeasLimitsStruct OTAMeasLimits_IO, OTAMeasLimits_HV_IO, OTAMeasLimits_SS_IO; 
    DiagSupportLib::GetTaskLimits("RawTimingVerifyLimit",
                                               rawMeasLimits.exp, rawMeasLimits.lo, rawMeasLimits.hi, 0.0, 0.0, 0.0);
    rawMeasLimitsLong.exp = 0.0, rawMeasLimitsLong.lo = 0.0, rawMeasLimitsLong.hi = 0.0;
    DiagSupportLib::GetTaskLimits("OTA Norm DH",
                                               OTAMeasLimits_DH.exp, OTAMeasLimits_DH.lo, OTAMeasLimits_DH.hi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("OTA Norm DL",
                                               OTAMeasLimits_DL.exp, OTAMeasLimits_DL.lo, OTAMeasLimits_DL.hi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("OTA Norm Long DH",
                                               OTAMeasLongLimits_DH.exp, OTAMeasLongLimits_DH.lo, OTAMeasLongLimits_DH.hi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("OTA Norm Long DL",
                                               OTAMeasLongLimits_DL.exp, OTAMeasLongLimits_DL.lo, OTAMeasLongLimits_DL.hi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("OTA HV Norm",
                                               OTAMeasLimits_HV.exp, OTAMeasLimits_HV.lo, OTAMeasLimits_HV.hi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("OTA SS Norm",
                                               OTAMeasLimits_SS.exp, OTAMeasLimits_SS.lo, OTAMeasLimits_SS.hi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("OTA IO",
                                               OTAMeasLimits_IO.exp, OTAMeasLimits_IO.lo, OTAMeasLimits_IO.hi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("OTA HV IO",
                                               OTAMeasLimits_HV_IO.exp, OTAMeasLimits_HV_IO.lo, OTAMeasLimits_HV_IO.hi, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("OTA SS IO",
                                               OTAMeasLimits_SS_IO.exp, OTAMeasLimits_SS_IO.lo, OTAMeasLimits_SS_IO.hi, 0.0, 0.0, 0.0);
        
          
    // MAIN ROUTINE

    // loop per Slot
    PinGroupFilter filtGrpBy1(allGx1Ipins, 1); 
    SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());

    string fbName  = "LTXC_FB_GX1_ODDEVEN";
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    bool skipFBCheck(false);
    DiagSupportLib::GetCharParameter("SkipFBCheck", skipFBCheck);

    DiagSupportLib::GetCharParameter("SkipSSMode", skipPwrMode[2]);
    DiagSupportLib::GetCharParameter("EnableEPAStatistics", enableEPAStatistics);
    bool widenRawLimits (true);
    DiagSupportLib::GetCharParameter("WidenRawLimits", widenRawLimits);

    StringS CalibrationFile("PSM5GX1FixtureCalTdrMeas");

    getGx1FixtureCalVal(allGx1Ipins, diLengths);

    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ )
    {
        utl_IPinML thisSlotiPins = (*slotItr).second;
        int slot=(*slotItr).first;

        // check for correct FB.
        if ((!LTXC::Core::TesterBusIf().isSimMode()) && (skipFBCheck==false)){
            int module;
            translator.systemSlot2physicalCageSlot(slot, module);
            if (Phx_digitalUtils::rightFingerBoard(Phx_digitalUtils::
                                                   getMainStreet(module), slot, fbName) == false)
            {
                std::string errMsg = "GX1 Odd/Even is required. Skipping slot";
                GenericDlog::DLogFailMessage(slot, 0, 1, "ERROR ", errMsg.c_str());
                continue;
            }
        }

        PinGroupFilter filtEven(thisSlotiPins, EvenPins);
        utl_IPinML eveniPins(filtEven.PinMLGroup()); // Channels 0, 2, 4, 8, ...
        PinGroupFilter filtOdd(thisSlotiPins, OddPins);
        utl_IPinML oddiPins(filtOdd.PinMLGroup()); // Channels 1, 3, 5, 7, ...
    
        const Core::Resource rsrcEven(eveniPins.GetFilteredTesterBusResource());
        const Core::Resource rsrcOdd(oddiPins.GetFilteredTesterBusResource());
        
        PinML evenPins = UTL_GetPinMLFromPgid(eveniPins.GetPgid());  
        PinML oddPins =  UTL_GetPinMLFromPgid(oddiPins.GetPgid());  

        //printPins( thisSlotiPins, "\t thisSlotiPins: before initData ");

        initData(thisSlotiPins, slot ); // init data variables per slot
    
        std::ostringstream logMsg;
        // double lvlVal=cmpLvl[SITE_1][vec_index];
        logMsg << " Cal meas Drv. ";
        _measuringDrive=true;
        for( int drvMode=0; drvMode < nDrvModes ; drvMode++){
            for( int pwrMode=0; pwrMode < nPwrModes; pwrMode++){
                for( int point=0; point < nPoints ; point++){
                    for( int direction=0;  direction< nDirections; direction++){
                      
                        if (skipDriveMode[drvMode]) // skip unwanted test types
                            continue;
                        if (skipPwrMode[pwrMode]) // skip unwanted test types
                            continue;
                        if (skipPoint[point]) // skip unwanted test types
                            continue;
                        if (skipDirection[direction]) // skip unwanted test types
                            continue;
                        
                        if (DCV::DcvDlogControl::GetDlogLevel() != DCV::DLOG_ON) // if datalog is not "all" show some progress status in the Dataviewer
                            cout<<".";
                        
                        string PWR_MODE_Str[]={"High-Speed","High-Voltage","Fast-Edge"};
                        theDrvMode= (DRV_MODE) drvMode;
                        thePwrMode= (PWR_MODE) pwrMode;
                        if (!widenRawLimits){
                            switch (theDrvMode) {
                                case(DH):
                                    rawMeasLimits.exp= OTAMeasLimits_DH.exp;
                                    rawMeasLimits.lo= OTAMeasLimits_DH.lo;
                                    rawMeasLimits.hi= OTAMeasLimits_DH.hi;

                                    rawMeasLimitsLong.exp= OTAMeasLongLimits_DH.exp;
                                    rawMeasLimitsLong.lo= OTAMeasLongLimits_DH.lo;
                                    rawMeasLimitsLong.hi= OTAMeasLongLimits_DH.hi;
                                    break;
                                case(DL): 
                                    rawMeasLimits.exp= OTAMeasLimits_DL.exp;
                                    rawMeasLimits.lo= OTAMeasLimits_DL.lo;
                                    rawMeasLimits.hi= OTAMeasLimits_DL.hi;

                                    rawMeasLimitsLong.exp= OTAMeasLongLimits_DL.exp;
                                    rawMeasLimitsLong.lo= OTAMeasLongLimits_DL.lo;
                                    rawMeasLimitsLong.hi= OTAMeasLongLimits_DL.hi;
                                    break;
                                case(DH2):
                                case(DL2):
                                    if ( thePwrMode == HS){ // HS
                                        rawMeasLimits.exp= OTAMeasLimits.exp;
                                        rawMeasLimits.lo= OTAMeasLimits.lo;
                                        rawMeasLimits.hi= OTAMeasLimits.hi;
                                    }
                                    else if ( thePwrMode == HV){ // HV
                                        rawMeasLimits.exp= OTAMeasLimits_HV.exp;
                                        rawMeasLimits.lo= OTAMeasLimits_HV.lo;
                                        rawMeasLimits.hi= OTAMeasLimits_HV.hi;
                                    }
                                    else { // SS
                                        rawMeasLimits.exp= OTAMeasLimits_SS.exp;
                                        rawMeasLimits.lo= OTAMeasLimits_SS.lo;
                                        rawMeasLimits.hi= OTAMeasLimits_SS.hi;
                                    }
                                    break;

                                case(DH_VTT):
                                case(DL_VTT): 
                                case(VTT_DH):
                                case(VTT_DL): 
                                    if ( thePwrMode == HS){ // HS
                                        rawMeasLimits.exp= OTAMeasLimits_IO.exp;
                                        rawMeasLimits.lo= OTAMeasLimits_IO.lo;
                                        rawMeasLimits.hi= OTAMeasLimits_IO.hi;
                                    }
                                    else if ( thePwrMode == HV){ // HV
                                        rawMeasLimits.exp= OTAMeasLimits_HV_IO.exp;
                                        rawMeasLimits.lo= OTAMeasLimits_HV_IO.lo;
                                        rawMeasLimits.hi= OTAMeasLimits_HV_IO.hi;
                                    }
                                    else { // SS
                                        rawMeasLimits.exp= OTAMeasLimits_SS_IO.exp;
                                        rawMeasLimits.lo= OTAMeasLimits_SS_IO.lo;
                                        rawMeasLimits.hi= OTAMeasLimits_SS_IO.hi;
                                    }
                                    break;

                                default:
                                    break;
                            }
                        }// if (!widenRawLimits)

                        std::ostringstream logMsg;
                        if (direction == odd){ // odd pins comparing
                            logMsg << " DRV. Even Drive. ";
                            setupMode(thisSlotiPins,hwc, oddiPins /*Compare pins*/, drvMode, pwrMode, point, direction, logMsg);  // sets the right mode then returns the right log msg
                            SetupDrivePins( evenPins, true /* true = to drive pattern*/);
                            doRawMeas(logMsg, hwc,  rsrcOdd/*rsrcCompare*/, rawMeasLimits, rawMeasLimitsLong);
                            SetupDrivePins( evenPins, false /* false = to terminate*/);
                        }
                        else{
                            logMsg << " DRV. Odd Drive. ";
                            setupMode(thisSlotiPins, hwc, eveniPins/*Compare pins*/, drvMode, pwrMode, point, direction, logMsg);  // sets the right mode then returns the right log msg
                            SetupDrivePins( oddPins, true /* true = to drive pattern*/);
                            doRawMeas(logMsg, hwc, rsrcEven/*rsrcCompare*/, rawMeasLimits, rawMeasLimitsLong);
                            SetupDrivePins( oddPins, false /* false = to terminate*/);
                        } 
                    }//for( int direction=0;
                }
            }
        }
        
        if (DCV::DcvDlogControl::GetDlogLevel() != DCV::DLOG_ON) // if datalog is not "all" show some progress status in the Dataviewer
            cout<<endl;

        // dlog the DEPA results:
        if (enableEPAStatistics)
            dlogEPAOTA(thisSlotiPins, slot);
      
    }// for (SlotIPinMLMap::iterator slotItr

    return (statusPSM5Cage[0] & statusPSM5Cage[1]);
}

LTXC::DCVAPI::DiagStatus PSM5_GX1TimingVerifyTest::Execute(const utl_IPinML& iPins)
{
    statusPSM5Cage[0] = true;
    statusPSM5Cage[1] = true;

    DCV::GenericDlog::useRegistry(PSM_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    skipPsm5Check = false;
    DiagSupportLib::GetCharParameter("SkipPsm5Check", skipPsm5Check);
    PSM5_Dlog::Reference().setup(skipPsm5Check, true); // true is for loadboard

    PinML allGx1Pins;
    if (skipPsm5Check) {
        validSlots.clear(); // skip slot validation since iPins contain the pins of this instrument

        // filter out unused channels
        const PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
        Psm5DiagUtil::GetValidViPinML(iPins, pins, Psm5DiagUtil::Gx1, validSlots, allGx1Pins, skipPsm5Check);
    } else {
        const char *pinList;
        DCVAPI::DiagSupportAPI::GetCharParameter("PinList", pinList);
        // Due to a bug in GetCharParameter, must copy the string to a temp buffer
        // before calling GetCharParameter again.
        pinListBuff = std::string(pinList);

        const char *slotList;
        DCVAPI::DiagSupportAPI::GetCharParameter("SlotList", slotList);
        std::string const slotListBuff(slotList);
        Psm5DiagUtil::getSlotSet(slotListBuff, validSlots);

        const PinML pinListPins(pinListBuff.c_str());
        Psm5DiagUtil::GetValidViPinML(iPins, pinListPins, Psm5DiagUtil::Gx1, validSlots, allGx1Pins, skipPsm5Check);
    }

    if (allGx1Pins.GetNumPins() > 0) {
        utl_IPinML allGx1Ipins(UTL_GetInternalPinML(allGx1Pins));
        runtest(allGx1Ipins);
    } else {
        statusPSM5Cage[0] = statusPSM5Cage[1] = false;
    }

    if (!skipPsm5Check) {
        //Datalog PSM5 for status
        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
            int slotNum(slotItr.getSlotId());
            int cage = slotNum/FIRST_THCTL_SLOT;

            if (statusPSM5Cage[cage])
                GenericDlog::DLogPassMessage(slotNum, 0, 0, "", "");
            else
                GenericDlog::DLogFailMessage(slotNum, 0, 0, "", "");
        }
    }
      
    return DCVAPI::DIAGSTATUS_PASS;
}

void PSM5_GX1TimingVerifyTest::TaskCleanup(const utl_IPinML& iPins){

    PinML pinListPins(skipPsm5Check ? UTL_GetPinMLFromPgid(iPins.GetPgid()) : pinListBuff.c_str());
    PinML allGx1Pins;
    Psm5DiagUtil::GetValidViPinML(iPins, pinListPins, Psm5DiagUtil::Gx1, validSlots, allGx1Pins, skipPsm5Check);
    if (allGx1Pins.GetNumPins() > 0) {
        utl_IPinML allGx1Ipins(UTL_GetInternalPinML(allGx1Pins));

        //Restore the PWR mode. toggle the driver so that it really updates and not just use saved caches.
        DIGITAL.SetInstrumentMode(allGx1Pins, "GX1:PWRMODE:HIVOLTAGE");
        DIGITAL.SetInstrumentMode(allGx1Pins, "GX1:PWRMODE:HISPEED");

        const Core::Resource rsrc(allGx1Ipins.GetFilteredTesterBusResource());
        // Get the resources for the PinML.
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 
        Core::HWContext::ResourcePusher myPush(hwc, rsrc);

        GX1DiagPatternLoader::instance()->stop(hwc);// Unregister Events
        DcvDlogControl::SetStdfEnable(true);
    }

    UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true); // Restore Property Validation
}


