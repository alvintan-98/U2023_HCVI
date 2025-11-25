// *****************************************************************************
// type_gx_digital_misc.cpp
// This is the physical driver for the misc functionality of the GX1 digital.
// *****************************************************************************

#include "UnisonDriver.h"
#include "gx1_digital.h"
#include "cal_support/GXModesCache.h"
#include <time.h>
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
#include "testerbus/manager/InstrumentTable.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "gx1_digital_hwaccess.h" //for GX_DigitalHwAccess()
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"// for isSpearRevABorC()
#include "dcvFindLib.h"

static LTXC::GXModesCache *modeCache = NULL;

using namespace LTXC;

namespace {
  void _myitoa(char *buf, unsigned int val) { // Need fastest possible conversion
    unsigned int i(val), cnt;
    for (cnt = 1;i / 10;cnt++,i /= 10);
    buf[cnt--] = '\0';
    for (;val / 10;cnt--,val /= 10) {
      buf[cnt] = (val % 10) + '0';
    }
    buf[cnt] = val + '0';
  }

  // *****************************************************************************
  // general service
  static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
  {
    int ret = (UTL_PROPERTY_WITHOUT_GLOBAL_SS);
    if (RD == false)
      ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
      ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
      ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
      {
        ret |= UTL_PROPERTY_CACHE_ONLY;
      }
    else if (DC)
      ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
      ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "The Round property method is no longer supported.",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
  }

  typedef std::map<unsigned int, double *>  PerInstrumentFixtureCalMap;
  typedef std::map<unsigned int, PerInstrumentFixtureCalMap *>  PerInstrumentTypeFixtureCalMap;
  const int MAX_CHANNELS_PER_BOARD_GX = 192;
  static bool _FCaldebugPrint = false;
 
  // The StgPat runs at 400 MHz on a master clock of 50 MHz and has a period of 2.5 ns
#define STG_PAT_PERIOD	(double) ( 1.0 / 400.0e6 )
  // There are 256 fine steps == 2 to the 8th power
#define N_FINE_STEPS 	(int) (1 << 8)
  // Each has a value of 9.7656250 psecs
#define STB_LSB 		(double) (STG_PAT_PERIOD / N_FINE_STEPS)
#define DRIVE_EXPECTED 		(double) (10e-9)
#define SAMPLE_COUNT 		(int) (100)
#define MASK_NOISE_PCT 		(int) (5)
  
  // setResource has been set prior to this call.
  void SetupStep(Core::Register &reg, int strbValInLSB ){
    // Set the marker delay for the strobe markers on the current channel.
    using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.
    
    // We are using only one time set, the zero-th one.
    // So,assume TSA == TG_LTSA == 0, via the DPPL.
    //		TG_LTSA is indexed by TG_LTSA_P, which we assume is 0 via the DPL
    // TG_STB contains the expect markers (aka STrobe TimingGenerators). 
    // 		It is a that contains 64 markers per channel and is indexed by TG_TIMESET_P.
    // TG_TIMESET_P *must* be zeroed before writing because it may very well be non-zero due
    // to the previous write!
    reg.write(STG::TG_TIMESET_P, STG::TG_TIMESET_P_ADR_WE);
    
    // Now set the vector of ints to TG_STB with RegWrite;  
    reg.write(STG::TG_STB,strbValInLSB );
  }
  
  // setResource has been set prior to this call.
  // GetSampleCounts() reads the per-pin fail counters "samplesPerExec" times,
  void GetSampleCounts(Core::Register &reg, int &passCounts, const Core::Resource &rsrc )
  {
    // failCounts..- per-pin fail counter values
    using namespace LTXC::PHX_GX1::SEG1;		// StgPat FPGA registers.
    reg.read(STG::PFC_FAIL_CNTA ); // to flush the buffer from any writes
    int stat = reg.read(STG::STATUS);
    int statVgen = reg.read(STG::VGEN_CSR);

   // make sure that the Pattern is not busy before reading the FailCount.
    Core::HwStatus::ItemPtr patBusy(rsrc.getRegisterBus().getStatusItem("PAT_BUSY").get());
    Core::HwStatus::TagPtr patTag(reg.getTag(0));
    if (!UTL_DRIVER_MANAGER::isSimulator())
      patTag->append(Core::HwStatus::Event(patBusy, Core::HwStatus::IsClear), 10000);
    reg.waitForTag(patTag);
    if (patBusy->isSet()){
      stat = reg.read(STG::STATUS);
      statVgen = reg.read(STG::VGEN_CSR);
      cout << " PAT_BUSY Status Poller is Busy STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
    }

    Core::HwStatus::ItemPtr patRunEn(rsrc.getRegisterBus().getStatusItem("PAT_RUN_EN").get());
    Core::HwStatus::TagPtr patTagDone(reg.getTag(0));
    if (!UTL_DRIVER_MANAGER::isSimulator())
      patTagDone->append(Core::HwStatus::Event(patRunEn, Core::HwStatus::IsClear), 10000);
    reg.waitForTag(patTagDone);

    if (patRunEn->isSet()){
      stat = reg.read(STG::STATUS);
      statVgen = reg.read(STG::VGEN_CSR);
      cout << " PAT_RUN_EN Status Poller is not clear STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
    }

    passCounts = reg.read(STG::PFC_FAIL_CNTA );
    
    // Reject the low duty cycle generated by 625khz noise bursts.
    if ( passCounts<= (SAMPLE_COUNT * (0.01 * MASK_NOISE_PCT))) //if the count is 5% or less then set to 0
      passCounts = 0;
    else if (passCounts >= (SAMPLE_COUNT * (1-(0.01 * MASK_NOISE_PCT )))) //if the count is 95% or more then set to max
      passCounts = SAMPLE_COUNT;
    
  }

 // finds the index that correspond to the count that is close to 50%
  void findClosestTo50pct( int samplesArr[], int searchStep, int nCount,  double & foundCenterAdj ){
    
    // find the closest to 50% mean out of 3 consecutive measurements
    int totalNumOfSteps = searchStep;
    double minMean=99999999.99;
    int foundCenter(0);
    double  mean[totalNumOfSteps];
    int numOfsamples(3); // averaging 3
    int center=0;
    for (int i=0; i<totalNumOfSteps; i++ ){
      
      double sum(0.0);
      for (int idx=i-1; idx < (numOfsamples + (i-1)); idx++){
        if (idx <0)
          sum +=  samplesArr[0];
        else if (idx >= (totalNumOfSteps)) // protect from index out of bound
          sum +=  samplesArr[totalNumOfSteps - 1];
        else
          sum +=  samplesArr[idx];
      }

      mean[i] = sum/numOfsamples;

      if(_FCaldebugPrint)
        cout  << "\t Find closest to 50% count using average of 3 : "  <<"index = "<<i << " mean ="<<mean[i]<< std::endl;

      //The closest to 50% is when "abs(mean-50%)" is closer to 0.
      if (abs(mean[i]-(nCount / 2)) < minMean){
        minMean= abs(mean[i]-50);
        foundCenter =i; 
      }
    }

    // protect from index out of bound
    if (foundCenter ==0)
      foundCenter=1;
    else if (foundCenter >= (totalNumOfSteps-1))
      foundCenter= (totalNumOfSteps-2);

    double pct(0.0);
    //so now we have collected the mean and the closest mean to 50%..
    //Compute where 50% is. should be between left and center or center and right.
    if(mean[foundCenter] < 50){
      // the 50% is in between left and middle
      //calculate the percentage of the weight.
      double fullRng = (mean[foundCenter-1]) - (mean[foundCenter]);
      if (fullRng>0.0) //preventing divide by 0. This is the case when there are 50%,50%,50.
        pct =  (double)(fullRng + (mean[foundCenter]-( nCount/ 2)))/fullRng;
      foundCenterAdj = (double) (foundCenter-1) + pct;
      if(_FCaldebugPrint)
        std::cout<<"To the left  of center In Linear Search  foundCenterAdj = "<<foundCenterAdj
                 <<" foundCenter = "<<foundCenter
                 <<" pct = "<<pct  <<" fullRng = "<<fullRng<<std::endl;
    }
    else{
      // the 50% is in between middle and right
      //calculate the percentage of the weight.
      double fullRng = (mean[foundCenter]) - (mean[foundCenter+1]);
      if (fullRng>0.0) //preventing divide by 0. This is the case when there are 50%,50%,50.
        pct =  (double)(fullRng + (mean[foundCenter+1]-(nCount / 2.0)))/fullRng;
      foundCenterAdj = (double) (foundCenter) + pct;
      if(_FCaldebugPrint)
        std::cout<<"To the right of center In Linear Search. foundCenterAdj = "<<foundCenterAdj
                 <<" foundCenter = "<<foundCenter
                 <<" pct = "<<pct <<" fullRng = "<<fullRng<<std::endl;
    }
  }
  
  // do binary search then backup and do linear search.
  void locateEdge(Core::HWContext &hwc, Core::Register &reg, double &measVal, int slot, int chNum, GX1DiagPatternLoader *loader)
  {
    const int MaxNumOfSteps(500);
    double low_end = 1e-9, high_end=80e-9; 
    int detectorState (0), increment(0), passCounts(0);
    int startSearch (0), stopSearch (0), history[MaxNumOfSteps], searchStep (0);
    int latestOne (0), earliestZero (0), linearMidpoint (0);
    double midpoint = 0.0;
    int NumOfLinearSteps=26;

    double vernierLsb = STB_LSB * 1.0e12; // in picoSec
    int approximation = (int)(low_end * 1e12);
    // start is the midpoint of search window, expressed in psec
    int start = rint((high_end - low_end) * 500e9);
    int center = approximation + start;
    
    // Binary search:  Perform successive approximation to find rising edge position 
    for(increment = start; increment > vernierLsb; increment /= 2) {
      
      // Set start edge time
      reg.setResource(hwc.getResource());
      int positionInLSB = int (((approximation + increment) * 1.0e-12) / STB_LSB);
      SetupStep(reg, positionInLSB);
       
      loader->start("EH00", hwc, 0.025);
    
      // Test if edge is early or late relative to drive pin
       
      //The compare detector is read back via STG::PFC_FAIL_CNTA
      passCounts=0;
      reg.setResource(hwc.getResource());
      GetSampleCounts(reg, passCounts, hwc.getResource());
      detectorState=passCounts;
      
      if(_FCaldebugPrint){
        std::cout <<"Binary Search: detectorState "<<detectorState<<" at edge time " << (approximation + increment)<<" stbHWVal = "<<positionInLSB <<std::endl;
      }
            
      // If > 50% of samples were high include increment in approximation       
      if(detectorState > (SAMPLE_COUNT / 2)) { 
        approximation += increment;
      }
    }
    if(_FCaldebugPrint){
      std::cout <<"Binary Search result (pSec) = "<< (approximation + increment) <<std::endl;
    }

    //
    // Perform linear search to find rising edge position 
    //

    int lengthOfLinearSearch (NumOfLinearSteps);
    bool enabledlog=false; // don't report a fail the first time. report it at the second time.
    int     numOfLoops=2; //re-try

    for (int runNum=0; runNum<numOfLoops; ++runNum){

    startSearch = approximation - (int)((lengthOfLinearSearch/2) * (vernierLsb));
    stopSearch = approximation + (int)(((lengthOfLinearSearch/2)+1) * (vernierLsb));
    searchStep = 0;    
    if (startSearch < (low_end * 1e12)) 
      startSearch = low_end* 1e12;
    if (stopSearch > (high_end* 1e12))
      stopSearch=high_end* 1e12;

    // Begin linear search
    for(double position = startSearch; position < stopSearch; position += (vernierLsb)) {
      if (searchStep < MaxNumOfSteps)
        history[searchStep] = 0;
      else{
        searchStep=MaxNumOfSteps;
        break;
      }

      // Set start edge time
      reg.setResource(hwc.getResource());

      int positionInLSB = rint ((position * 1.0e-12) / STB_LSB);
      SetupStep(reg, positionInLSB);
      loader->start("EH00", hwc, 0.025);
   
      //The compare detector is read back via STG::PFC_FAIL_CNTA
      passCounts=0;
      reg.setResource(hwc.getResource());
      GetSampleCounts(reg, passCounts, hwc.getResource());
      history[searchStep]=passCounts;
      
      if(_FCaldebugPrint)
        std::cout<<"In Linear Search. detectorState = "<<history[searchStep]<<" startSearch = "<<startSearch<<" stopSearch = "
                 <<stopSearch<<" searchStep = "<<searchStep<<" position = "<<position<<" stbHWVal = "<<positionInLSB<<std::endl;
      
      searchStep++;
    }

     // Find latest position where every sample was one
      for(latestOne = 0; latestOne < searchStep; latestOne++) {
        if(history[latestOne] != SAMPLE_COUNT ) {
          break;
        }
      }
      latestOne -= 1;

      if ((latestOne<0) || (latestOne>=(searchStep-1.0))){ // if failed to find transition fail the measurement.
        if (enabledlog){

          std::cout<<" ERROR: GX1FixtureCal Failed to find a transition  on Pin " << hwc.getResource() <<". Slot="<<slot<<" channel="<<chNum
                 <<" latestOne Step="<<latestOne<<" value should be between 0 and "<< (searchStep-2.0)<<std::endl;
          measVal=UTL_VOID_VALUE;

          cout<<" startSearch = "<<startSearch<<" stopSearch = " <<stopSearch<<endl;
          for (int idx=0; (idx<=lengthOfLinearSearch) && (idx<searchStep); idx++)
            cout <<" "<<history[idx];
          cout<<endl;
        return;
        }
        else{
          lengthOfLinearSearch= NumOfLinearSteps*8 ;
          std::cout<<" GX1FixtureCal: Retrying with a wider Linear search to find a transition on Pin " << hwc.getResource() <<". S"<<slot<<"."<<chNum
                 <<". latestOne "<<std::endl;
        }
          
        enabledlog=true; // so next time it fails it will dlog the fail
        continue;
      }

      // Find earliest position where every sample was zero
      for(earliestZero = searchStep - 1; earliestZero >= 0; earliestZero--) {
        if(history[earliestZero] != 0) {
          break;
        }
      }
      earliestZero += 1;

      if ((earliestZero<=0.0) || (earliestZero>=(searchStep))){ // if failed to find transition fail the measurement.
        if (enabledlog){

          std::cout<<" ERROR: GX1FixtureCal Failed to find a transition on Pin "<< hwc.getResource() <<". Slot ="<<slot<<" channel="<<chNum
                   <<" earliestZero step="<<earliestZero<<" value should be between 1 and "<< (searchStep-1)<<std::endl;
          measVal=UTL_VOID_VALUE;
          
          cout<<" startSearch = "<<startSearch<<" stopSearch = " <<stopSearch<<endl;
          for (int idx=0; (idx<=lengthOfLinearSearch) && (idx<searchStep); idx++)
            cout <<" "<<history[idx];
          cout<<endl;
          
          return;
        }//if (enabledlog){
        else{
          lengthOfLinearSearch= NumOfLinearSteps * 8;
          std::cout<<" GX1FixtureCal: Retrying with a wider Linear search to find a transition on Pin " << hwc.getResource() <<". S"<<slot<<"."<<chNum
                 <<". LatestOne."<<std::endl;
        }
          
        enabledlog=true; // so next time it fails it will dlog the fail
        continue;
      }
      //if we get here it means it passed
      break;
    } //for (int runNum=0; runNum<numOfLoops
      double foundCenterAdj(0.0);
      // finds the index that correspond to the count that is close to 50%
      findClosestTo50pct(  history,  searchStep, SAMPLE_COUNT,  foundCenterAdj );
      linearMidpoint= (foundCenterAdj * vernierLsb) + startSearch;
      
      measVal= (((linearMidpoint * 1e-12)- DRIVE_EXPECTED))/2.0; // TDR divide by 2 to get the real trace length
 
      if(_FCaldebugPrint){
        //int limit=int(high_end * 1e12);
        //  std::cout<<"In Linear Search. Slot="<<slot<<" channel="<<chNum<<" Latest All One = "<<latestOne<<std::endl;
        // std::cout<<"In Linear Search. Earliest All Zero = "<<earliestZero<<std::endl;
        // std::cout<<"In Linear Search. midpoint= "<<midpoint<<" linearMidpoint= "<<linearMidpoint<<" linearMidpoint Centered= "<<linearMidpoint-center<<std::endl;
        std::cout<<"In Linear Search. Slot="<<slot<<" channel="<<chNum<<" Raw measVal (withLB) = "<<measVal<<std::endl;
      }

	}

  ////////////////////////////////////////////////////////////////////////////////////////////////////////
  // Do TDR measurements.
  //set the voh to look at the  75% of the swing of 1 to 1.80v. 
  //
  //                                           1.8v.
  //                                          ___________________________
  //                                          |
  //                                          |
  //                        voh =1.6 -------> |
  //                                          |
  //                                          |
  //                        __________________|  1.4v.
  //                        |
  //                        |
  //                        |
  //                        |
  //                        |
  //________________________|
  //                            TDR reflection of Lb trace(time to go back and forth)
  //                         <---------------->
  //
  //
  ////////////////////////////////////////////////////////////////////////////////////////////////////////

  void doTDRMeasurements(Core::HWContext &hwc, std::vector<PerInstrumentFixtureCalMap> SlotMaps, 
                         std::map<unsigned int,std::map<unsigned int,bool> > CalibrationNeededMap){

    using namespace LTXC::PHX_GX1::SEG1::STG;
    Core::Register &reg(hwc.getRegister());  

    //////////////////////////////////////////////////////////////////////////////////
    //LOAD the pattern(s) on all the MPT boards.
    //////////////////////////////////////////////////////////////////////////////////
    std::string fileName = GetPatternFilePath("gx1","GX1_FixtureCalPattern.xml");
    GX1DiagPatternLoader *loader(GX1DiagPatternLoader::instance(true /* do not unregister event folder*/));
    loader->load(fileName.c_str(), hwc); // load per instrument
    UTL_DRIVER_MANAGER *const driverMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    UTL_PROPERTY_MANAGER *const digitalPropMgr(driverMgr->GetPropertyManager("digital"));
    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (digitalPropMgr, DIGITAL_PR_VOL, GX1_DRIVER::GetHWTypeGX1());

    //////////////////////////////////////////////////////////////////////////////////
    for (Core::SlotRsrcIter slotItr(hwc.getResource()); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
      int slot    = slotItr.getSlotId();
      // Get the cal data ready for the current slot
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      PHX_GX1::GX1BoardCalData &calData(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL));

      // debug to break to dump the HW reg.
      //RunTime.Breakpoint("AfterSetup","Test in GX1 doTDRMeas");
      for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
        int chNum   = rItr.getInstrRelativeId();
        if (!CalibrationNeededMap[slot][chNum]) // only do the channels that are requested to be calibrated.
          continue;
    
        char buf[8];
        _myitoa(buf,chNum);
        Cosmos::Token chanToken(buf);
        Cosmos::ArrayOfDouble valTDRFromFile = calData.timing.fixtureCal.tdr.getElement()[chanToken].getDArray();
        Cosmos::ArrayOfDouble valLvlFromFile = calData.timing.fixtureCal.lvl.getElement()[chanToken].getDArray();
        
        double dTdrFromCalFile = valTDRFromFile[0];
        double dVohFromCalFile = valLvlFromFile[0];

        Core::HWContext::ResourcePusher pushit(hwc, *rItr);
        double measVal=0.0;
 
        reg.setResource(hwc.getResource());
        GX_DigitalHwAccess().setDriveMode(reg, DIGITAL_DRV_MODE_PATTERN);
        reg.setResource(hwc.getResource());
        reg.write(CMPH_TH_REF, GX_DigitalHwAccess().convertVoltToHex(dVohFromCalFile));// set the Calibrated VIH (@75% of the swing)

        locateEdge(hwc, reg, measVal, slot, chNum, loader);
        
        //turnoff the pin. Reduces noise at the DUT.	
        reg.setResource(hwc.getResource());
        GX_DigitalHwAccess().setDriveMode(reg, DIGITAL_DRV_MODE_LOW);

        measVal-=dTdrFromCalFile;
        if(_FCaldebugPrint){
          std::cout<<"Adjusted meas (valWithLb - noLb).  Slot="<<slot<<" channel="<<chNum
                   <<" dVohFromCalFile = "<<dVohFromCalFile<<" dTdrFromCalFile = "<<dTdrFromCalFile<<" TDR Val = "<<measVal<<std::endl;
        }

        *SlotMaps[slot][chNum]=measVal;
      }
    }

    //Do CleanUp:
    loader->stop(hwc);
    loader->unloadPatterns(hwc);
  }
  ////////////////////////////////////////////////////////////////////////////////////////////////////////
    
    double GXDefaultTDRValue = 3e-9;


} //namespace


class GX1_BASE_CAL_FIXTURE : public UTL_PROPERTY_STRUCT_PINML {
public:
    GX1_BASE_CAL_FIXTURE (DIGITAL_PR propertyType, int maxChanPerIma, int maxDigSlots) :
	UTL_PROPERTY_STRUCT_PINML(propertyType,
				  GetUsageFlags(true, true, false, true, false, true, false)),
	maxChannelsPerIma(maxChanPerIma), maxDigitalSlots(maxDigSlots)
    {
	_FCaldebugPrint = (getenv("GX1_FixtureCal_Debug") != NULL);
    }

    ~GX1_BASE_CAL_FIXTURE() {}

    
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) {} 
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) {}
    void ExecuteTDR(const utl_IPinML &pins,
		    UTL::FloatM1D& Values,
		    UTL::BoolM1D& PinStats);
	
  static void LoadFixtureCal(PerInstrumentTypeFixtureCalMap &factors);
  static bool FixtureCalRan;
  static bool MeasFixtureLengths;

protected:
  int const maxChannelsPerIma;
  int const maxDigitalSlots;

  int GetMaxDigitalSlots () { return maxDigitalSlots; }

};


// *****************************************************************************
// *****************************************************************************
class GX1_CAL_FIXTURE : public GX1_BASE_CAL_FIXTURE
{
public:
    GX1_CAL_FIXTURE (int maxChanPerIma, int maxDigSlots) : GX1_BASE_CAL_FIXTURE(DIGITAL_PR_CAL_FIXTURE, maxChanPerIma, maxDigSlots)
  {
  }

    ~GX1_CAL_FIXTURE() {}
    
  void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);

};

class GX1_PHASED_FIXTURE_CAL : public GX1_BASE_CAL_FIXTURE
{
public:
    GX1_PHASED_FIXTURE_CAL (int maxChanPerIma, int maxDigSlots) : GX1_BASE_CAL_FIXTURE(DIGITAL_PR_PHASED_FIXTURE_CAL, maxChanPerIma, maxDigSlots)
    {
    }

    ~GX1_PHASED_FIXTURE_CAL() {}
    
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) { }
    void LoadToHW(const utl_IPinML &pins, UTL_PhasedFixtureCalStruct &CS);

};




static GX1_CAL_FIXTURE *FixtureCalPropertyPtr = NULL;
static GX1_PHASED_FIXTURE_CAL *PhasedFixtureCalPropertyPtr = NULL;

bool GX1_BASE_CAL_FIXTURE::FixtureCalRan = false;
bool GX1_BASE_CAL_FIXTURE::MeasFixtureLengths = false;

void GX1_BASE_CAL_FIXTURE::LoadFixtureCal(PerInstrumentTypeFixtureCalMap &factors)
{
//  CSCInstrumentType *MI = DIGITAL_GX1_DRIVER::GetInstrumentPtr();
  if (UTL_DRIVER_MANAGER::isSimulator() == false) {
     // TODO MI ->loadFixtureCal(factors, MeasFixtureLengths);
    FixtureCalRan = true;
  }
}


void GX1_CAL_FIXTURE::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  UTL_CalibrateFixtureStruct &CS = (UTL_CalibrateFixtureStruct &)value;
  int const maxChannels(maxChannelsPerIma * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester());
  double *CalVals = new double[maxChannels];
  memset(CalVals, char(0), sizeof(double) * maxChannels);
  std::vector<PerInstrumentFixtureCalMap> SlotMaps(maxDigitalSlots);
  PerInstrumentTypeFixtureCalMap Factors;
  for (int ii = 0; ii < maxDigitalSlots; ii++)
    Factors[ii] = &(SlotMaps[ii]);
  utl_IPinMLIter p1;
  utl_IRFloatM1DIter FD(CS.Values, p1);
  for (p1 = pins.Begin(); !p1.End(); ++p1) {    	// transfer length offsets
    int inst   = (*p1).GetInstance();
    int slot   = (*p1).GetBoardSlot();
    int chan   = (*p1).GetBoardChannel();
    if (inst >= 0 && inst < maxChannels &&
        slot >= 0 && slot < maxDigitalSlots &&
        chan >= 0 && chan < MAX_CHANNELS_PER_BOARD_GX) {
        CalVals[inst] = *FD;
        SlotMaps[slot][chan] = &(CalVals[inst]);
    }
  }
  LoadFixtureCal(Factors);
  for (p1 = pins.Begin(); !p1.End(); ++p1) {    	// mark failing pin status
    int inst = (*p1).GetInstance();
    if ((CalVals[inst] < -1e-6) || (CalVals[inst] > 1e-6)) {
      CS.PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] = false;
      CS.Values[(*p1).GetSite()][(*p1).GetPinIndex()] = UTL_VOID_VALUE;
    }
    else {
      if (modeCache == NULL)
	modeCache = LTXC::GXModesCache::instance();
      modeCache -> setFixtureCalValue((*p1).GetTesterBusResourceItem(), CalVals[inst]); // Push fixture cal into cal applicator cache
    }
  }
  delete []CalVals;
}


//SETUP (from Howard):
//- HS mode
//- VIL 1V VIL 1.8V (middle of swing region)
//- VOL 1.2V, VOH 1.6V (25% point and 75% point, VOL is not actually used)
//- Pattern,  Alternating 1s and 0's  all pins.
//- Period 200ns ( long enough for good settling and for any reflections to die down)
//- Drive Edge at 10ns (needs to be offset from 0 so that the reference search won't fail)
//- Compare on High only on the 11th high pulse (21st vector) through the 110th high pulse (220th vector) nominally at 50ns, but we will search this from 0ns to 30ns 
//( or 2x times the max allowable load board electrical trace length plus 10ns)
//SEARCH:
//	For each pin in the pinlist,  search the compare edge time from 0ns to 30ns, search for the 50 fail count  point using the typical generic search type procedure
//Sequence.
//1. Determine the pinlist to test (note: only "open" pins can be TDR'ed with this program, shorted or 50 ohm terminated pins can not be TDR'ed)
//2. Measure the "reference"  trace delay to the open contacts using the search above (up to 192 results per board, depending on the pin list )
//- Nominal result should be 10ns, (maybe use +/- 2ns limit on Alpha,  +/- 500ps on Beta)
//3. Calculate and datalog  each load pins trace length eg. ( "loadboard plus reference" - "reference")/2 
//- Nominal result is 0ns to 10ns (assuming that 10ns is the max allowable loadboard path length)
//- Negative Limit -2ns for Alpha,  -150ps for Beta
//- Positive Limit +12ns for Alpha,  +10.150ns for Beta
//
// The the TDR will be half of measured minus expected. ie: TDR= (measVal - expect)/2.
// When there is no trace on the pogo, then measVal will be equal to expect and the TDR will be 0nS.
    
// Do the GX1 TDR process
void GX1_BASE_CAL_FIXTURE::ExecuteTDR(const utl_IPinML &pins,
				 UTL::FloatM1D& Values,
				 UTL::BoolM1D& PinStats)

{
    if (_FCaldebugPrint) RunTime.Breakpoint("GX1 doTDRMeas Before","Before GX1_CAL_FIXTURE");
    if (UTL_DRIVER_MANAGER::isSimulator() == false) {
    
	//  CSCInstrumentType *MI = DIGITAL_GX1_DRIVER::GetInstrumentPtr();
	int const maxChannels(maxChannelsPerIma * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester());
	double *CalVals = new double[maxChannels];
	memset(CalVals, char(0), sizeof(double) * maxChannels);
	std::map<unsigned int, std::map<unsigned int,bool> > CalibrationNeededMap;
	std::vector<PerInstrumentFixtureCalMap> SlotMaps(maxDigitalSlots);
	PerInstrumentTypeFixtureCalMap Factors;
	utl_IPinMLIter p1;
	for (p1 = pins.Begin(); !p1.End(); ++p1) {    	// configure data structure
	    int inst   = (*p1).GetInstance();
	    int slot   = (*p1).GetBoardSlot();
	    int chan   = (*p1).GetBoardChannel();
	    CalibrationNeededMap[slot][chan] = false; // Default calibration to not needed for this Channel.
	    
	    if (inst >= 0 && inst < maxChannels &&
		slot >= 0 && slot < maxDigitalSlots &&
		chan >= 0 && chan < MAX_CHANNELS_PER_BOARD_GX) {
		if (PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] == true) {
		    if (Factors.find(slot) == Factors.end())
			Factors[slot] = &(SlotMaps[slot]);
		    CalVals[inst] = 0.0;
		    SlotMaps[slot][chan] = &(CalVals[inst]);
		    CalibrationNeededMap[slot][chan] = true; // Set to true for this channel. Cal is needed.
		}
		else
		    CalVals[inst] = Values[(*p1).GetSite()][(*p1).GetPinIndex()];
	    }
	}
	

	UTL_DRIVER_MANAGER *const driverMgr(UTL_DRIVER_MANAGER::GetDriverManager());
	UTL_PROPERTY_MANAGER *const digitalPropMgr(driverMgr->GetPropertyManager("digital"));
	UTL_PROPERTY_MANAGER::StuffContext stuffer
	    (digitalPropMgr, DIGITAL_PR_VOL, GX1_DRIVER::GetHWTypeGX1());
	
	Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	using namespace LTXC::PHX_GX1::SEG1;
	
	//////////////////////////////////////////////////////////////////////////////////
	//Save the settings. To be restored later.
	//////////////////////////////////////////////////////////////////////////////////
	FloatM1D vih_Saved (pins.GetNumPins(), 0.0);
	FloatM1D vil_Saved (pins.GetNumPins(), 0.0);
	FloatM1D voh_Saved (pins.GetNumPins(), 0.0);
	FloatM1D vol_Saved (pins.GetNumPins(), 0.0);
	FloatM1D vtt_Saved (pins.GetNumPins(), 0.0);
	
	digitalPropMgr->GetProperty(DIGITAL_PR_VIH, pins, vih_Saved);
	digitalPropMgr->GetProperty(DIGITAL_PR_VIL, pins, vil_Saved);
	digitalPropMgr->GetProperty(DIGITAL_PR_VOH, pins, voh_Saved);
	digitalPropMgr->GetProperty(DIGITAL_PR_VOL, pins, vol_Saved);
	digitalPropMgr->GetProperty(DIGITAL_PR_VREF, pins, vtt_Saved);
	
	DigitalDrvModeM1D DriveMode_Saved(pins.GetNumPins()); 
	digitalPropMgr->GetProperty(DIGITAL_PR_DRVMODE, pins, DriveMode_Saved); 
	DigitalDrvModeM1D DriveState_Saved(pins.GetNumPins()); 
	digitalPropMgr->GetProperty(DIGITAL_PR_DRVSTATE, pins, DriveState_Saved);
	
	DigitalLoadModeM1D load_Mode_Saved (pins.GetNumPins());
	digitalPropMgr->GetProperty(DIGITAL_PR_LOADMODE, pins, load_Mode_Saved);
	
	ConnectStateM1D ConnectState_Saved(pins.GetNumPins(), CONNECT_ON);
	digitalPropMgr->GetProperty(DIGITAL_PR_DCL_PATH, pins, ConnectState_Saved);
	
	// Back up powerMode prior to setting it to HISPEED so later we can restore it back
	StringM1D PwrMode_Saved(pins.GetNumPins());
	StringS mode("GX1:PWRMODE");
	UTL_DigitalPwrModeStruct digitalPwrModeStruct_Saved(mode, PwrMode_Saved);
	digitalPropMgr->GetProperty(DIGITAL_PR_INSTR_MODE, pins, digitalPwrModeStruct_Saved);    
	
	DigitalCmpModeM1D compare_Mode_Saved (pins.GetNumPins());
	digitalPropMgr->GetProperty(DIGITAL_PR_CMPMODE, pins, compare_Mode_Saved);
	
	// Save the power mode
	std::map<int, std::map<int,int> > SlotChanMap_TG_DRVR_MODE;
	std::map<int, std::map<int,int> > SlotChanMap_PwrCtrl;
	std::map<int, std::map<int,int> > SlotChanMap_TG_TIMESET_P;
	std::map<int, std::map<int,int> > SlotChanMap_TG_STB;
	std::map<int, std::map<int,int> > SlotChanMap_TG_MODE_DRV;
	std::map<int, std::map<int,int> > SlotChanMap_TG_PEFMT;
	for (Core::SlotRsrcIter slotItr(rsrcs); !slotItr.atEnd(); ++slotItr) { 
	    int slot    = slotItr.getSlotId();
	    for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
		int chNum   = rItr.getInstrRelativeId();
		reg.setResource(*rItr);
		SlotChanMap_TG_DRVR_MODE[slot][chNum]=reg.read(STG::DRVR_MODE);
		SlotChanMap_PwrCtrl[slot][chNum]=reg.read(PE::PWRCTL);
		SlotChanMap_TG_TIMESET_P[slot][chNum]=reg.read(STG::TG_TIMESET_P);
		SlotChanMap_TG_STB[slot][chNum]=reg.read(STG::TG_STB);
		SlotChanMap_TG_MODE_DRV[slot][chNum]=reg.read(STG::TG_MODE_DRV);
		SlotChanMap_TG_PEFMT[slot][chNum]=reg.read(STG::TG_PEFMT);
	    }
	}
	
	//////////////////////////////////////////////////////////////////////////////////
	//Do the setup for the TDR measurements
	//////////////////////////////////////////////////////////////////////////////////
	double dVih = 1.8, dVil = 1.0, dVtt=0.0; 
	double dVoh = 1.6, dVol = 1.2;
	FloatM1D vih (pins.GetNumPins(), dVih);
	FloatM1D vil (pins.GetNumPins(), dVil);
	FloatM1D voh (pins.GetNumPins(), dVoh);
	FloatM1D vol (pins.GetNumPins(), dVol);
	FloatM1D vtt (pins.GetNumPins(), dVtt);
	
	//////////////////////////////////////////////////////////////////////////////////
	// set the power mode to high Bias.
	//  Change the Spear PWRCTL BIAS field from 0b01 to 0b11 ( leave SLEW field at 0b11) on all the pins 
	StringM1D modeHS(pins.GetNumPins(),"GX1:PWRMODE:HISPEED");
	UTL_DigitalPwrModeStruct digitalPwrModeStruct(modeHS);
	digitalPropMgr->WriteProperty(DIGITAL_PR_INSTR_MODE, pins, digitalPwrModeStruct);
	for (Core::SegmentRsrcIter segItr(rsrcs); !segItr.atEnd(); ++segItr) {  
	    reg.setResource(*segItr);
	    int	slot = segItr.getSlotId();
	    int slewVal = 0; // RevD and above the Slew is 0
	    if (GX::GXDigitalSupport::IsSpearRevABorC(slot))
		slewVal=3;
	    reg.write(STG::DRVR_MODE, STG::DRVR_MODE_LEV_WE| (3/*SuperSpeed*/ << STG::DRVR_MODE_LEV_OFFSET));
	    reg.write(PE::PWRCTL, PE::PWRCTL_DRVCTRL_WE  | (slewVal << PE::PWRCTL_SLEW_OFFSET) | (0x3 << PE::PWRCTL_BIAS_OFFSET));
	    reg.write(STG::TG_MODE_DRV, STG::TG_MODE_DRV_CLKMODE_WE | STG::TG_MODE_DRV_DRIVER_MODE_WE  | STG::TG_MODE_DRV_LJCDIV_WE ); // set to no clock mode and driver normal and  LJCDIV to no divide
	    reg.write(STG::TG_PEFMT, STG::TG_PEFMT_HOLD_WE ); // take the pin out of HOLD, Pattern mode.
	} 
	
	digitalPropMgr->WriteProperty(DIGITAL_PR_VIH, pins, vih);
	digitalPropMgr->WriteProperty(DIGITAL_PR_VIL, pins, vil);
	digitalPropMgr->WriteProperty(DIGITAL_PR_VOH, pins, voh);
	digitalPropMgr->WriteProperty(DIGITAL_PR_VOL, pins, vol);
	digitalPropMgr->WriteProperty(DIGITAL_PR_VREF, pins, vtt);
	
	DigitalDrvModeM1D drv_Mode (pins.GetNumPins(), DIGITAL_DRV_MODE_LOW);
	digitalPropMgr->WriteProperty(DIGITAL_PR_DRVMODE, pins, drv_Mode);
	DigitalDrvStateM1D a_State (pins.GetNumPins(), DIGITAL_DRV_STATE_LOW);
	digitalPropMgr->WriteProperty (DIGITAL_PR_DRVSTATE,pins, a_State);
	ConnectStateM1D ConnectState(pins.GetNumPins(), CONNECT_ON);
	digitalPropMgr->WriteProperty(DIGITAL_PR_DCL_PATH, pins, ConnectState);
	
	DigitalLoadModeM1D load_Mode (pins.GetNumPins(), DIGITAL_LD_MODE_VTT);
	digitalPropMgr->WriteProperty(DIGITAL_PR_LOADMODE, pins, load_Mode);
	
	DigitalCmpModeM1D Compare_Mode (pins.GetNumPins(), DIGITAL_CMP_MODE_PATTERN);
	digitalPropMgr->WriteProperty(DIGITAL_PR_CMPMODE, pins, Compare_Mode);
	
	// Load all Timing Cal values. All levels related cal has been loaded at program load (no need to reload)
	
	Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
	GXModesCache *calCache(GXModesCache::instance());
	// Load default Drive and Compare Cal to HW. Same default calibration that was loaded in the Smc+ FixtureCal noloadBoard.
	calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_DRV, true);
	calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_STB, true);
	
	doTDRMeasurements(hwc, SlotMaps, CalibrationNeededMap);
	
	if (_FCaldebugPrint) RunTime.Breakpoint("GX1 doTDRMeas After Run Before Restore", "GX1 doTDRMeas After Run and Before Restore");
	
	//////////////////////////////////////////////////////////////////////////////////
	// Restore the HW. 
	//////////////////////////////////////////////////////////////////////////////////
	
	for (Core::SlotRsrcIter slotItr(rsrcs); !slotItr.atEnd(); ++slotItr) { 
	    int slot    = slotItr.getSlotId();
	    for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
		int chNum   = rItr.getInstrRelativeId();
		reg.setResource(*rItr);
		reg.write(STG::DRVR_MODE, SlotChanMap_TG_DRVR_MODE[slot][chNum] | STG::DRVR_MODE_LEV_WE);
		reg.write(PE::PWRCTL, SlotChanMap_PwrCtrl[slot][chNum] | PE::PWRCTL_DRVCTRL_WE);
		reg.write(STG::TG_TIMESET_P, SlotChanMap_TG_TIMESET_P[slot][chNum]);
		reg.write(STG::TG_STB, SlotChanMap_TG_STB[slot][chNum]);
		reg.write(STG::TG_MODE_DRV, SlotChanMap_TG_MODE_DRV[slot][chNum] | STG::TG_MODE_DRV_CLKMODE_WE | STG::TG_MODE_DRV_DRIVER_MODE_WE  | STG::TG_MODE_DRV_LJCDIV_WE );
		reg.write(STG::TG_PEFMT, SlotChanMap_TG_PEFMT[slot][chNum] | STG::TG_PEFMT_HOLD_WE ); // restore on HOLD bit if needed.
	    }
	}
	
	digitalPropMgr->WriteProperty(DIGITAL_PR_DCL_PATH, pins, ConnectState_Saved);
	
	//Restore the PWR mode.
	UTL_DigitalPwrModeStruct digitalPwrModeStructRestore(PwrMode_Saved);
	digitalPropMgr->WriteProperty(DIGITAL_PR_INSTR_MODE, pins, digitalPwrModeStructRestore);
	
	digitalPropMgr->WriteProperty(DIGITAL_PR_VIH, pins, vih_Saved);
	digitalPropMgr->WriteProperty(DIGITAL_PR_VIL, pins, vil_Saved);
	digitalPropMgr->WriteProperty(DIGITAL_PR_VOH, pins, voh_Saved);
	digitalPropMgr->WriteProperty(DIGITAL_PR_VOL, pins, vol_Saved);
	digitalPropMgr->WriteProperty(DIGITAL_PR_VREF, pins, vtt_Saved);
	
	digitalPropMgr->WriteProperty(DIGITAL_PR_DRVMODE, pins, DriveMode_Saved); 
	digitalPropMgr->WriteProperty(DIGITAL_PR_DRVSTATE, pins, DriveState_Saved); 
	digitalPropMgr->WriteProperty(DIGITAL_PR_LOADMODE, pins, load_Mode_Saved);
	digitalPropMgr->WriteProperty(DIGITAL_PR_CMPMODE, pins, compare_Mode_Saved);
	
	calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL, false); // reload TimingCal.
	
	if (_FCaldebugPrint) RunTime.Breakpoint("GX1 doTDRMeas After", "After GX1_CAL_FIXTURE");
	
	////////////////////////////////////////////////////////////////////////////////
	
	MeasFixtureLengths = true;  //set flag
	utl_IRWFloatM1DIter FD(Values, p1);
	for (p1 = pins.Begin(); !p1.End(); ++p1) {    	// transfer length offsets
	    int inst = (*p1).GetInstance();
	    if (inst >= 0 && inst < maxChannels){
		if (CalVals[inst]== UTL_VOID_VALUE){
		    *FD = 0.0; // 0 should be a safe TDR value for a failing pin.
		    PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] = false;
		} else
		    *FD = CalVals[inst];
		
	    }
	    //std::cout<< " Slot="<<(*p1).GetBoardSlot()<<" Chan="<<(*p1).GetBoardChannel()<<" inst="<<inst<<" CalVals="<<CalVals[inst]<<std::endl;
	}
	delete []CalVals;
    }
    else {
	// in Simulator update the Values set the default value 3.0ns for the pins that required TDR
	utl_IPinMLIter p1;
	for (p1 = pins.Begin(); !p1.End(); ++p1) {    	// configure data structure
	    if (PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] == true) {
		// pins needs TDR, update Values with default value;
		Values[(*p1).GetSite()][(*p1).GetPinIndex()] = GXDefaultTDRValue;
	    }
	}
    }
}


void GX1_CAL_FIXTURE::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    UTL_CalibrateFixtureStruct &CS = (UTL_CalibrateFixtureStruct &)value;
    ExecuteTDR(pins, CS.Values, CS.PinStats);
}

void GX1_PHASED_FIXTURE_CAL::LoadToHW(const utl_IPinML &pins, UTL_PhasedFixtureCalStruct &CS)
{
  int const maxChannels(maxChannelsPerIma * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester());
  double *CalVals = new double[maxChannels];
  memset(CalVals, char(0), sizeof(double) * maxChannels);
  utl_IPinMLIter p1;
  utl_IRFloatM1DIter FD(CS.Values, p1);
  for (p1 = pins.Begin(); !p1.End(); ++p1) {    	// transfer length offsets
    int inst   = (*p1).GetInstance();
    int slot   = (*p1).GetBoardSlot();
    int chan   = (*p1).GetBoardChannel();
    if (inst >= 0 && inst < maxChannels &&
        slot >= 0 && slot < maxDigitalSlots &&
        chan >= 0 && chan < MAX_CHANNELS_PER_BOARD_GX) {
	if ((*FD < -1e-6) || (*FD > 1e-6)) {
	    CS.PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] = false;
	    CS.Values[(*p1).GetSite()][(*p1).GetPinIndex()] = UTL_VOID_VALUE;
	}
	else {
	    if (modeCache == NULL)
		modeCache = LTXC::GXModesCache::instance();
	    modeCache -> setFixtureCalValue((*p1).GetTesterBusResourceItem(), *FD); // Push fixture cal into cal applicator cache
	}
    }
  }
  
  FixtureCalRan = true;
  delete []CalVals;
}


void GX1_PHASED_FIXTURE_CAL::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    UTL_PhasedFixtureCalStruct &CS = (UTL_PhasedFixtureCalStruct &)value;
    switch (CS.Task) {
    case FIXTURE_CAL_REQUIREMENTS: {
	std::vector taskList = {FixtureCalRemoveDUT, FixtureCalPreTDR, FixtureCalExecuteTDR, FixtureCalPostTDR, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	CS.RequiredPhases[std::string(LTXC::UTL_PHX_DIGITAL_TYPE_GX1)] = taskList;
    }
	break;
    case FIXTURE_CAL_PRE_TDR:
	// send the event message to save the states of the AT1x switches and open all
	UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_PRE_FIXTURE_CAL);
	break;
    case FIXTURE_CAL_TDR:
	ExecuteTDR(pins, CS.Values, CS.PinStats);
	break;
    case FIXTURE_CAL_POST_TDR:
	// send the event message to restore the states of the AT1x switches
	UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_POST_FIXTURE_CAL);
	break;
    case FIXTURE_CAL_LOAD_HW:
	LoadToHW(pins, CS);
	break;
    default:
	break;
    }
}


void GX1_DRIVER::InitializeFixtureCal()
{
    // RegisterProperty calls should start here.

    int const maxSlotsPerCage(UTL_RESOURCE_MANAGER::instance()->GetSlotsPerCage());
    int const maxChanPerIma = maxSlotsPerCage * MAX_CHANNELS_PER_BOARD_GX;

    RegisterProperty (FixtureCalPropertyPtr = new GX1_CAL_FIXTURE(maxChanPerIma,  UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester() * maxSlotsPerCage));
    RegisterProperty (PhasedFixtureCalPropertyPtr = new GX1_PHASED_FIXTURE_CAL(maxChanPerIma,  UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester() * maxSlotsPerCage));
}


