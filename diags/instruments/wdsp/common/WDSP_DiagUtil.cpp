/****************************************************************************\
* (c) Copyright 2019-2020, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_DiagUtil.cpp
//
// Purpose: Utility functions for use by WDSP diags.
//
// History:
//          01/29/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_DiagUtil.h"
#include "include/dev/PinGroupFilter.h"
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "instrument_generic/generic/Instrument.h"  // for LTXC::Core::Resource
#include "support_lib/rf_config/RSGenDetector.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "support_lib/wdsp_dig/WDSPJESDSupport.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "GNUplotSV.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include <iomanip>
#include <cmath>

using namespace LTXC;
using namespace UTL;
using namespace DCVAPI; // for PinGroupFilter
using namespace std;
using namespace LTXC::WDSP_DIG;
//using namespace WDSP_DCV;

namespace {
    // return true if on simulator
    bool isSim()
    {
      static bool isSim = Core::TesterBusIf::isSimMode();
      return isSim;
    }
    
  //----------------------------------------------------------------------------
  // Global pointers
  //----------------------------------------------------------------------------
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  UTL_DRIVER *drvWdspDig = dvrMgr->GetDriver(LTXC::WDSP_DIG::UTL_DRIVER_NAME_WDSP_DIG);
  UTL_PROPERTY_MANAGER *dspPM = drvWdspDig->GetPropertyManager();
  UTL_WAVEFORM_MANAGER *wfMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();

  FloatM2D readRawTempData;    

  //----------------------------------------------------------------------------
  // inspired from UTL_RF32_PR_DIG_MEASURE_SETUP::Write()
  // Code copied from dspWdspDIGXsUT.h
  //----------------------------------------------------------------------------
  class DefineWaveform
  {
  public:
      DefineWaveform(StringS const &name, PinML const &pins,
          UnsignedM const &points,
          FloatM const &sampleRate,
          UnsignedM const &decimationRatio = UTL_VOID,
          UnsignedM const &utpAverages = 1,
          UnsignedM const &loopCount = 1,
          UTL_COMPLEX_OR_REAL complexType = UTL_REAL) :
      waveform(new UTL_DSP_ARBITRARY_WAVEFORM(name, pins, complexType)) {
      wfMgr->Add(waveform); // needed for wf mgr to be aware of the waveform (filled in container)
      waveform->SetPoints(points);
      if((decimationRatio != UTL_VOID) && (decimationRatio > 0))
        waveform->SetSampleRate(sampleRate/decimationRatio); // treat sampleRate as a converter rate
      else
        waveform->SetSampleRate(sampleRate); // treat sampleRate as sample rate
      waveform->SetDecimationRatio(decimationRatio);
      waveform->SetUTPAverages(utpAverages);
      waveform->SetLoopCount(loopCount);
      waveform->SetRange(1.0);
      waveform->SetRedundantButAverages(false);
      waveform->SetSelection(0, 0);
      }

    ~DefineWaveform() {
      wfMgr->Delete(waveform); // delete from container and also delete waveform object
    }

    void SetSampleRateAndDecimationRatio(FloatM const &sampleRate, UnsignedM const &decimationRatio) {
      if((decimationRatio != UTL_VOID) && (decimationRatio > 0))
        waveform->SetSampleRate(sampleRate / decimationRatio); // treat sampleRate as a converter rate
      else
        waveform->SetSampleRate(sampleRate); // treat sampleRate as sample rate
      waveform->SetDecimationRatio(decimationRatio);
    }

    void SetPoints(UnsignedM const &points) {
      waveform->SetPoints(points);
    }

    void SetLoopCount(UnsignedM const &loopCount) {
      waveform->SetLoopCount(loopCount);
    }

  private:
    UTL_DSP_ARBITRARY_WAVEFORM *waveform;
  };

  //----------------------------------------------------------------------------
  // copied from UTL_RF32_PR_TIME_DOMAIN_READ::ReadRaw
  // enable_fir is not used for wdspd after reading data from capture memory.
  // For wdspd the fir coefficients are written into the ADC before the capture
  // is started.  There is no post processing of the data for fir coefficients.
  //----------------------------------------------------------------------------
  void ReadRaw(const PinM& pin, UTL_DSP_WAVEFORM* waveform, 
      const UnsignedM& offset, const unsigned size, 
      FloatM2D& data, const short pin_index, const bool enable_fir=false)
  {
    UnsignedM1D offset_m1d(1, offset);
    UnsignedM1D size_m1d  (1, size);

    if (pin_index == -1) { // 1 pin
      UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, data, DSP_DATA_TYPE_ALL, BoolS(enable_fir));
      dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);
      dspPM->ReadProperty (UTL_DSP_PR_WAVEFORM_DATA, pin, data, UTL_VOID);
    }
    else { // multiple pins
      readRawTempData.Resize(1, size);
      UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, readRawTempData, DSP_DATA_TYPE_ALL, enable_fir);
      dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);
      dspPM->ReadProperty (UTL_DSP_PR_WAVEFORM_DATA, pin, readRawTempData, UTL_VOID);

      for (SiteIter sItr(LoadedSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());

        double* srcPtr, *srcEndPtr;
        FloatS2DRef srcTmpRref = readRawTempData[site];
        srcTmpRref.GetPointers(srcPtr, srcEndPtr);

        double* destPtr, *destEndPtr;
        FloatS2DRef destTmpRref = data[site];
        destTmpRref.GetPointers(destPtr, destEndPtr);
        if (srcPtr != NULL && destPtr != NULL) {

          destPtr += (pin_index * size);
          for (unsigned int index =0; index < size; index++) {
            *destPtr++ = *srcPtr++;
          }
        }
      }
    }
  }

  //----------------------------------------------------------------------------
  void DumpCapture(FloatS2D &dataS2D, const char* fileName)
  {
    int numPins(dataS2D.GetSize(2));
    int numData(dataS2D.GetSize(1));

    std::ofstream myFile;
    myFile.open(fileName);
    //dataS2D.SetPrecision(10);

    //FloatS2DRef dataS2D(fresult2D[site]);
    double *dataPtr, *dataPtrEnd;
    dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]

    for (int pdx(0); pdx < numPins; ++pdx) {
      myFile << "P"<<pdx << std::endl;
      for (int idx(0); idx < numData; ++idx) {
        myFile << *dataPtr++ << std::endl;
      }
      myFile << std::endl;
    }
    myFile << std::endl;
    myFile.close();
  }

  //-------------------------------------------------------------------------------------------------
  // class InternalTestWaveform
  //-------------------------------------------------------------------------------------------------
  class InternalTestWaveform
  {
    private:
      Core::HWContext &hwc;
      Core::Resource &rsrc;
      WDSPSupport::wdspConnect connectMode;

    public: 

      // Constructor connects 100MHz internal test waveform
      InternalTestWaveform(Core::HWContext &hwc, Core::Resource &rsrc, bool testSine100mhz)
        : hwc(hwc), rsrc(rsrc)
      {
        Core::HWContext::ResourcePusher push(hwc, rsrc);
        WDSPSupport &suppRef(WDSPSupport::reference()); 
        connectMode = WDSPSupport::TEST_SQR_100MHZ; 
        if (testSine100mhz)
          connectMode = WDSPSupport::TEST_SINE_100MHZ;;
        suppRef.Connect(hwc, connectMode);
        hwc.usDelay().wait(); // Changing the state of the input switches has a 40us settling time
      }

      // Destructor disconnects 100MHz internal test waveform
      ~InternalTestWaveform()
      {
        //disconnect 100MHz internal test waveform to all pins for this test
        Core::HWContext::ResourcePusher push(hwc, rsrc);
        WDSPSupport &suppRef(WDSPSupport::reference());  
        suppRef.Disconnect(hwc, connectMode);  
        hwc.usDelay().wait(); // Changing the state of the input switches has a 40us settling time
      }
  };


  //----------------------------------------------------------------------------
  void PlotData(const utl_IPinML pins, FloatS2D plotData, StringS title, double sampleRate, bool savePlotPng)
  {
    utl_IPinMLIter pinItr = pins.Begin();
    for (unsigned pin_index = 0; !pinItr.End(); ++pin_index, ++pinItr) {
      int slot = (*pinItr).GetBoardSlot();
      LTXC::Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
      int chan = WDSPConfigSupport::getDspRelChannelId(rsrc.getFirstResourceItem().getInstrRelativeId()); 

      std::ostringstream filename;
      // Create file in current directory.
      filename << title << "_Slot"<< slot << "_Ch" << chan << ".png";
      GNUPlotSV plotSV(title, StringS(filename.str().c_str()));
      if (savePlotPng) {
        // gnuplot will use an x11 terminal to render
        // graphics - X11 is profiled to be ~15%
        // faster that wxt for large arrays ( > 1M )
        plotSV.SetTerminal(true);
      }
      else {
        // Default Terminal Mode will be wxt - wxt is
        // a better terminal with more control
        // functions in persist mode
        plotSV.SetPersist(true);
      }

      plotSV.SetXLabel("Time");
      plotSV.SetYLabel("Volts");
      plotSV.SetGrid(false);
      // LinesPointsStyle, 0=line, 1=point, 2=linepoint
      int ySize = 1;
      //plotSV.SetLinesPointsStyle(1);
      StringS1D XYheader(ySize, "Header");

      int seriesIndex = 0;      
      std::ostringstream buff;
      buff << " Chan " <<  chan;
      plotSV.PlotYSeries(seriesIndex,
          plotData[pin_index],
          (1.0 / sampleRate) ,  //X_Increment
          StringS(buff.str().c_str()));

      if( savePlotPng )
        plotSV.DoPlot((filename.str().c_str()));
      else
        plotSV.DoPlot();
      plotSV.Close();
    }
  }
}

bool WDSPDcvUtil::sailStatusPoller(Core::HWContext &hwc, Core::Resource rsrc)
{
    bool retStatus = sailPoller(hwc, rsrc, statusSailboatAnyBusy);
    
    return retStatus;
}

bool WDSPDcvUtil::sailPoller(Core::HWContext &hwc, Core::Resource rsrc, std::string busyFlag)
{
    Core::Register &reg(hwc.getRegister());
    
    reg.setResource(rsrc);
    Phoenix::CpiStatusPooler statusBusy(hwc, busyFlag);
    statusBusy.append(reg, usTimeoutMaxBusy);
    Core::Resource const &statusBusyRsrc(statusBusy.waitAndCheckTimeout(rsrc));
    return statusBusyRsrc.any();
}

bool WDSPDcvUtil::kayakStatusPoller(Core::HWContext &hwc, Core::Resource rsrc)
{
    using namespace WDSP_DIG::SPIBUS::KAYAK;
    bool failedStatus = false;
    int waitCount = 0;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(rsrc.getInstrument().getRegisterBusByName("Kayak"));
    waitCount = 0;
    while (((reg.read(KAYAK_STATUS_Kayak) & KAYAK_STATUS_Kayak_CLK_JESD_BUSY) >> KAYAK_STATUS_Kayak_CLK_JESD_BUSY_OFFSET) & (waitCount <= 100))
    {
        hwc.usDelay().wait(reg.getTag(settleTime).get()); // wait 1 ms
        waitCount += 1;
    }
    if (waitCount >= 100)
    {
        std::cout << "KAYAK_STATUS:CLK_JESD_BUSY bit failed to Clear" << std::endl; // DIG_STATUS_CAPTURE_BUSY
        failedStatus = true;
    }

    waitCount = 0;
    while (((reg.read(KAYAK_STATUS_Kayak) & KAYAK_STATUS_Kayak_CLK_DDS_BUSY) >> KAYAK_STATUS_Kayak_CLK_DDS_BUSY_OFFSET) & (waitCount <= 100))
    {
        hwc.usDelay().wait(reg.getTag(settleTime).get()); // wait 1 ms
        waitCount += 1;
    }
    if (waitCount >= 100)
    {
        std::cout << "KAYAK_STATUS:CLK_DDS_BUSY bit failed to Clear" << std::endl;
        failedStatus = true;
    }

    waitCount = 0;
    while (((reg.read(KAYAK_STATUS_Kayak) & KAYAK_STATUS_Kayak_DIG_CLK_BUSY) >> KAYAK_STATUS_Kayak_DIG_CLK_BUSY_OFFSET) & (waitCount <= 100))
    {
        hwc.usDelay().wait(reg.getTag(settleTime).get()); // wait 1 ms
        waitCount += 1;
    }
    if (waitCount >= 100)
    {
        std::cout << "KAYAK_STATUS:DIG_CLK_BUSY bit failed to Clear" << std::endl;
        failedStatus = true;
    }
    
    return failedStatus;
}

void WDSPDcvUtil::getDigAPins(const utl_IPinML &iPins, PinML &digAPins, utl_IPinML &digAiPins)
{
    std::vector<int> pinsDig;
    int digArr[4] = {0,2,4,6};
    int size = sizeof(digArr)/sizeof(digArr[0]);
    for(int i = 0; i <= size-1; i++)
        {
            pinsDig.push_back(digArr[i]);
        }
    PinGroupFilter filtGrpDig(iPins, pinsDig);

    digAiPins = filtGrpDig.PinMLGroup();

    digAPins = UTL_GetPinMLFromPgid(digAiPins.GetPgid());
}

void WDSPDcvUtil::getDigASegPins(const utl_IPinML &iPins, PinML &digASeg1Pins, PinML &digASeg2Pins, utl_IPinML &digASeg1iPins, utl_IPinML &digASeg2iPins)
{
    std::vector<int> pinsDigSeg1;
    std::vector<int> pinsDigSeg2;
    int digArr[4] = {0,2,4,6};
    int size = sizeof(digArr)/sizeof(digArr[0]);
    for(int i = 0; i <= size-1; i++)
        {
            if (i < 2)
                pinsDigSeg1.push_back(digArr[i]);
            else
                pinsDigSeg2.push_back(digArr[i]);
        }
    PinGroupFilter filtGrpDigSeg1(iPins, pinsDigSeg1);
    PinGroupFilter filtGrpDigSeg2(iPins, pinsDigSeg2);

    digASeg1iPins = filtGrpDigSeg1.PinMLGroup();
    digASeg2iPins = filtGrpDigSeg2.PinMLGroup();

    digASeg1Pins = UTL_GetPinMLFromPgid(digASeg1iPins.GetPgid());
    digASeg2Pins = UTL_GetPinMLFromPgid(digASeg2iPins.GetPgid());
}

void WDSPDcvUtil::getDigEvenAPins(const utl_IPinML &iPins, PinML &digAPins, utl_IPinML &digAiPins)
{
    std::vector<int> pinsDig;
    int digArr[2] = {2,6};
    int size = sizeof(digArr)/sizeof(digArr[0]);
    for(int i = 0; i <= size-1; i++)
        {
            pinsDig.push_back(digArr[i]);
        }
    
    PinGroupFilter filtGrpDig(iPins, pinsDig);
    digAiPins = filtGrpDig.PinMLGroup();
    digAPins = UTL_GetPinMLFromPgid(digAiPins.GetPgid());
}

void WDSPDcvUtil::SysrefSineCapture(const utl_IPinML &iPins, int samples, FloatS2D& data)
{
    UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
    PinML pinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
    int numPins(pinML.GetNumPins());
    Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());

    Connect100MHzSineWave(iPins, true);
    double converterRate = 2.7e9;
    int decimation = 3;
//    double captureWait((samples/converterRate)*decimation*1.5*10000);
    double captureWait = ((double(samples)/double(converterRate/decimation))*1.5*10000)+0.5; // in usec
    StringS waveNameS ("StartCapture");
    DefineWaveform defineWaveform (waveNameS, pinML, samples, converterRate, UnsignedM(decimation), UnsignedM(1), UnsignedM(1), UTL_REAL);  
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));  

    // Set timeout
    //double timeOutSec(3.0);
    double timeOutSec(1.25*captureWait); // 25% greater than maximum possible execution time
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

    // Prepare
    dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
    dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

    // Start, Wait, and Stop
    delayMgr->WaitForSystem();
    BoolM1D  actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1);
    dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D);
    dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT());
//    hwc.usDelay().wait(reg.getTag(captureWait).get()); // wait for capture to complete

    FloatM2D dataM2DAct(numPins, samples, -999.0);
    for (int pin_index(0); pin_index < numPins; ++pin_index) {
        ReadRaw(pinML[pin_index], waveform, 0, samples, dataM2DAct, pin_index, false);
        data[pin_index] = dataM2DAct[SITE_1][pin_index];
    }
//    DumpCapture(data, "/tmp/capAry_e.csv");

    Connect100MHzSineWave(iPins, false);
}

int WDSPDcvUtil::FindNegZeroCrossing(FloatS1D inAry)
{
  int arySize(inAry.GetSize());
  // Locate and return the index of the first negative value preceded by a
  // positive value (negative zero crossing)
  for (int i(0); i < arySize-1; ++i)
  {
    #if 0
    std::cout << "i : " << i 
              << " inAry[i]: " << inAry[i] 
              << " inAry[i+1]: " << inAry[i+1]
              << std::endl;
    #endif
    if (((inAry[i] >= 0) && (inAry[i+1] < 0)) || isSim()) {
      if (isSim())
        return i+1;
      if ((inAry[i-1] >= 0) && (inAry[i-2] >= 0)) // Make sure not tricked by ringing, so check previous 2 samples are pos
      {
        // std::cout << "Negative zero crossing detected at index: " << i+1 << std::endl;
        return (i + 1);
      }
    }
  }
  std::cout << "Error in WDSPDcvUtil::FindNegZeroCrossing(), negative zero crossing not detected\n";
  return -1;
}

int WDSPDcvUtil::FindPosZeroCrossing(FloatS1D inAry)
{
  int arySize(inAry.GetSize());
  // Locate and return the index of the first positive value preceded by a
  // negative value (positive zero crossing)
  for (int i(50); i < arySize-1; ++i) //TODO: Check few samples before and after to make sure we are not tricked by ringing
  {
    #if 0
    std::cout << "i : " << i 
              << " inAry[i]: " << inAry[i] 
              << " inAry[i+1]: " << inAry[i+1]
              << std::endl;
    #endif
    if (((inAry[i] <= 0) && (inAry[i+1] > 0)) || isSim()) {
      // std::cout << "Positive zero crossing detected at index: " << i+1 << std::endl;
      return (i + 1);
    }
  }
  std::cout << "Error in WDSPDcvUtil::FindPosZeroCrossing(), positive zero crossing not detected\n";
  return -1;
}

int WDSPDcvUtil::Rotate(int shift, FloatS1D &inAry)
{
  int arySz(inAry.GetSize());
  while (shift  < 0)
    shift += arySz;
  while (shift  >= arySz)
    shift -= arySz;
  if (shift == 0)
    return 0;
  FloatS1D scratchAry(arySz);
  if (arySz == 0)
    return 0;

 VP.Pick(inAry, shift, 1, scratchAry, 0, 1, arySz - shift);
 VP.Pick(inAry, 0, 1, scratchAry, arySz - shift, 1, shift);
 inAry = scratchAry;

 return arySz;
}

void WDSPDcvUtil::SquareWaveCapture(const utl_IPinML &iPins, FloatS2D &capAryNoisy, FloatS2D &capAryClean, bool plotData)
{
  // Step 1: Sample Collection
  PinML pinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
  int numPins(pinML.GetNumPins());

  // Connect 100MHz internal test waveform
  Connect100MHzSquareWave(iPins, true); 

  unsigned samples(262144);
  unsigned cycles(12001);
  IntM n(samples); // number of samples to capture
  IntM m(cycles); // number of cycles to capture (must be odd)
  double sampleRate = (100e6 / cycles) * samples;
  FloatM adcSampleRate(sampleRate);
  adcSampleRate.SetPrecision(10);
  //std::cout << "SampleRate = " << sampleRate << std::endl;
  const int reorderInc(103713);

  capAryNoisy.Resize(numPins, samples);  
  capAryClean.Resize(numPins, samples);  

  double timeOutSec = 1.25*(samples/sampleRate); // 25% greater than expected execution time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  // DefineWaveform
  StringS waveNameS ("SquareWaveCapture");
  DefineWaveform defineWaveform (waveNameS, pinML, n, adcSampleRate);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));  

  // Prepare
  dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
  dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

  // Start Capture for all pins
  delayMgr->WaitForSystem();
  dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1);
  BoolM1D	actWaitValM1D(numPins);
  dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D);
  //if (actWaitValM1D)
  //  std::cout << "Error in WDSPDcvUtil::SquareWaveCapture(), Timed out waiting for capture to complete.\n";
  dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT());

  UnsignedM offsetM(0);
  bool enable_fir(false);  
  FloatM2D dataM2DAct(numPins, samples, -999.0);
  for (int pin_index(0); pin_index < numPins; ++pin_index) {
    ReadRaw(pinML[pin_index], waveform, offsetM, samples, dataM2DAct, pin_index, enable_fir);
    
    double *ptr_start, *ptr_stop;    
    auto tmpRef(dataM2DAct[SITE_1][pin_index]);
    tmpRef.GetPointers(ptr_start, ptr_stop);

    double *dataPtr, *dataPtrEnd = NULL;
    capAryNoisy[pin_index].GetPointers(dataPtr, dataPtrEnd);

    // Descramble the capture data (i.e put the samples in the correct order)
    for (unsigned j(0); j < samples; ++j)
    {
      *dataPtr = tmpRef[(j*reorderInc)%samples];
      ++dataPtr;
      //capAryNoisy[pin_index][j] = dataM2DAct[SITE_1][pin_index][(j*reorderInc)%samples];
    }

   // Clean the captured waveform
   // FFT will show the noise is distributed across all of the frequency bins
   // Fundamental frequency (100MHz) will appear in bin 1 of the FFT and all
   // of the info up to 5GHz will appear in the first 50 bins
   capAryClean[pin_index] = MATH.FFT(capAryNoisy[pin_index]);
   
   // Set all frequency bins above bin 50 to zero. Two elements per frequency.
   capAryClean[pin_index].Slice(102, samples-1) = 0;

   // Perform InverseFFT to create clean time domain sample set
   capAryClean[pin_index] = MATH.InverseFFT(capAryClean[pin_index]);

   // Find index of the negative zero crossing
   int indexOfNegCrossing(0);
   indexOfNegCrossing = FindNegZeroCrossing(capAryClean[pin_index]);
   
   // Rotate the first negative value to the first element
   // The rising edge will then be in the center of the window
   if (indexOfNegCrossing != -1)
   {
     //std::cout << "Rotating data\n";     
     FloatS1D tempCleanAry = capAryClean[pin_index];
     FloatS1D tempNoisyAry = capAryNoisy[pin_index];
     Rotate(indexOfNegCrossing, tempCleanAry);
     Rotate(indexOfNegCrossing, tempNoisyAry);
     capAryClean[pin_index] = tempCleanAry;
     capAryNoisy[pin_index] = tempNoisyAry;
   }
  }

  // Disconnect 100MHz SquareWave
  Connect100MHzSquareWave(iPins, false);  

  if (plotData) 
  {
    //FloatS2D diff = capAryNoisy - capAryClean;
    FloatS2DRef tempDataM2DAct = dataM2DAct[SITE_1];
    DumpCapture(tempDataM2DAct, "/tmp/dataM2DAct.csv");     
    DumpCapture(capAryClean, "/tmp/capAryClean.csv"); 
    DumpCapture(capAryNoisy, "/tmp/capAryNoisy.csv"); 
    //PlotData(iPins, dataM2DAct[SITE_1], StringS("RawData"), sampleRate, false);
    PlotData(iPins, capAryNoisy, StringS("capAryNoisy"), sampleRate, false);
    PlotData(iPins, capAryClean, StringS("capAryClean"), sampleRate, false);
    //PlotData(iPins, diff, StringS("capAryNoisy-capAryClean"), sampleRate, false);
  }
}

void WDSPDcvUtil::SinewaveDirectCapture(const utl_IPinML &iPins, FloatS2D &capAry, FloatS2D &spectrumAry, bool plotData, bool disableSignal)
{
  // Step 1: Sample Collection
  PinML pinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
  int numPins(pinML.GetNumPins());

  // Connect 100MHz internal Sine test waveform
  if (!disableSignal)
    Connect100MHzSineWave(iPins, true);

  unsigned samples(2457600);
  IntM n(samples); // number of samples to capture
  // To keep the Fourier frequency at exactly 1kHz, set the sample size to Adc
  // clk Rate / 1kHz.
  double sampleRate = samples * 1000;
  FloatM adcSampleRate(sampleRate);
  adcSampleRate.SetPrecision(10);
  //std::cout << "SampleRate = " << sampleRate << std::endl;

  capAry.Resize(numPins, samples);  
  // The length of spectrumAry is one more than half of the length of the input array (capAry)
  spectrumAry.Resize(numPins, ((samples/2)+1));   

  double timeOutSec = 1.25*(samples/sampleRate); // 25% greater than expected execution time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  // DefineWaveform
  StringS waveNameS ("SineWaveCapture");
  //DefineWaveform defineWaveform (waveNameS, pinML, n, adcSampleRate);
  DefineWaveform defineWaveform (waveNameS, pinML, n, adcSampleRate, UnsignedM(1), UnsignedM(1), UnsignedM(1), UTL_REAL);  
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));  

  // Prepare
  dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
  dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

  // Start Capture for all pins
  delayMgr->WaitForSystem();
  dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1);
  BoolM1D	actWaitValM1D(numPins);
  dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D);
  //if (actWaitValM1D)
  //  std::cout << "Error in WDSPDcvUtil::SineWaveCapture(), Timed out waiting for capture to complete.\n";
  dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT());

  UnsignedM offsetM(0);
  bool enable_fir(false);  
  FloatM2D dataM2DAct(numPins, samples, -999.0);
  for (int pin_index(0); pin_index < numPins; ++pin_index) {
    ReadRaw(pinML[pin_index], waveform, offsetM, samples, dataM2DAct, pin_index, enable_fir);
    capAry[pin_index] = dataM2DAct[SITE_1][pin_index];
    spectrumAry[pin_index] = MATH.PowerFFT(capAry[pin_index]) + 1e-18;
  }

  if (!disableSignal)
    Connect100MHzSineWave(iPins, false); // Disconnect 100MHz sinewave 

  if (plotData) 
  {
    DumpCapture(capAry, "/tmp/sinewaveCapAry.csv");     
    DumpCapture(spectrumAry, "/tmp/sinewaveSpectrumAry.csv"); 
    PlotData(iPins, capAry, StringS("capAry"), sampleRate, false);
    PlotData(iPins, spectrumAry, StringS("spectrumAry"), sampleRate, false);
  }
}

void WDSPDcvUtil::SinewaveDecimatedIQCapture(const utl_IPinML &iPins, double adcClkRate, FloatS2D &capAry, bool plotData)
{
  // Step 1: Sample Collection
  // 100 MHz sinewave only available on even channels  
  PinML pinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
  int numPins(pinML.GetNumPins());

  // Connect 100MHz internal Sine test waveform
  Connect100MHzSineWave(iPins, true);

  double fourierFreq(100); // 100 Hz
  int decRatio = int((adcClkRate > 2.4e9) ? 48: (adcClkRate > 2.0e9) ? 40: 32);
  double decClockRate = adcClkRate / decRatio;
  int capSz = int(decClockRate / fourierFreq);
  IntM n(capSz); // number of samples to capture
  FloatM adcSampleRate(decClockRate);
  adcSampleRate.SetPrecision(10);
#if 0
  std::cout << "adcClkRate = " << adcClkRate << std::endl;
  std::cout << "decClockRate = " << decClockRate << std::endl;
  std::cout << "Samples = " << capSz << std::endl;
  std::cout << "decRatio = " << decRatio << std::endl;
#endif

  capAry.Resize(numPins, capSz*2); // Complex capture so 2x capture size is required for I and Q data

  double timeOutSec = 1.25*((capSz*2)/decClockRate); // 25% greater than expected execution time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  // DefineWaveform
  StringS waveNameS ("SineWaveDecimatedIQCapture");
  FloatM adcClkRateM(adcClkRate);
  UnsignedM decimationRatioM(decRatio);
  DefineWaveform defineWaveform (waveNameS, pinML, n, adcClkRateM, decimationRatioM, UnsignedM(1), UnsignedM(1), UTL_COMPLEX);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));  

  // Program and connect NCO
  double NcoFreq(100e6);
  FloatM1D Carrier(numPins, NcoFreq);
  FloatM1D IF     (numPins, 0.0); 
  UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
  dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st);      

  // Prepare
  dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
  dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

  // Start Capture for all pins
  delayMgr->WaitForSystem();
  dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1);
  BoolM1D	actWaitValM1D(numPins);
  dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D);
  //if (actWaitValM1D)
  //  std::cout << "Error in WDSPDcvUtil::SineWaveCapture(), Timed out waiting for capture to complete.\n";
  dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT());

  UnsignedM offsetM(0);
  bool enable_fir(false);  
  FloatM2D dataM2DAct(numPins, capSz*2, -999.0);
  for (int pin_index(0); pin_index < numPins; ++pin_index) {
    ReadRaw(pinML[pin_index], waveform, offsetM, capSz*2, dataM2DAct, pin_index, enable_fir);
    capAry[pin_index] = dataM2DAct[SITE_1][pin_index];
  }

  // Turn off NCO
  st.Task = UTL_DSP_DOWNCONVERSION_DISABLE_TASK;
  dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st);  

  // Disconnect 100MHz Sinewave
  Connect100MHzSineWave(iPins, false);  
  
  if (plotData) 
  {
    std::stringstream filePath;
    filePath << "/tmp/capAry_" << adcClkRate << ".csv";
    DumpCapture(capAry, filePath.str().c_str());     
  }
}

void WDSPDcvUtil::DoCapture(utl_IPinML const &iPins, double adcClkRate, unsigned decimation, unsigned samples, FloatS2D &capAry, bool plotData, bool isComplex, double ftw)        
{
  PinML pinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
  int numPins(pinML.GetNumPins());
  int ddcFactor = (isComplex ? 2 : 1);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  int captureSize(samples*ddcFactor);
  IntM captureSizeM(captureSize); 
  double sampleRate = adcClkRate/decimation;

  capAry.Resize(numPins, captureSize);  

  double timeOutSec = 1.25*(captureSize/sampleRate); // 25% greater than expected execution time
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

  // DefineWaveform
  StringS waveNameS ("DoCapture");
  FloatM adcClkRateM(adcClkRate);
  UnsignedM decimationRatioM(decimation);
  DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, adcClkRateM, decimationRatioM, UnsignedM(1), UnsignedM(1), complexOrReal);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));  

  // Program and connect NCO
  double NcoFreq(ftw);
  FloatM1D Carrier(numPins, NcoFreq);
  FloatM1D IF     (numPins, 0.0); 
  UTL_DSP_DOWNCONVERSION_STRUCT st(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK : UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
  dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st);      

  // Prepare
  dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
  dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

  // Start Capture for all pins
  delayMgr->WaitForSystem();
  dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1);
  BoolM1D	actWaitValM1D(numPins);
  dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D);
  dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT());

  UnsignedM offsetM(0);
  bool enable_fir(false);  
  FloatM2D dataM2DAct(numPins, captureSize, -999.0);
  for (int pin_index(0); pin_index < numPins; ++pin_index) {
    ReadRaw(pinML[pin_index], waveform, offsetM, captureSize, dataM2DAct, pin_index, enable_fir);
    capAry[pin_index] = dataM2DAct[SITE_1][pin_index];
  }

  // Disable Nco
  st.Task = UTL_DSP_DOWNCONVERSION_DISABLE_TASK;
  dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st);

  if (plotData) 
  {
    DumpCapture(capAry, "/tmp/DoCapture_capAry.csv");     
    PlotData(iPins, capAry, StringS("capAry"), sampleRate, false);    
  }
}

void WDSPDcvUtil::DoCapture(const utl_PinSRec &srec, double adcClkRate, unsigned decimation, unsigned samples, FloatS2D &capAry, bool plotData, bool isComplex, double ftw)        
{
  int pgid = srec.GetPgid();
  UTL::PinML pinml = UTL_GetPinMLFromPgid(pgid);
  utl_IPinML iPin = UTL_GetInternalPinML(pinml);
  DoCapture(iPin, adcClkRate, decimation, samples, capAry, plotData, isComplex, ftw);
}

void WDSPDcvUtil::GetVohVolLevels(FloatS1D inputData, unsigned binCount, unsigned len, double &voh, double &vol)
{
  FloatS1D histogram(binCount);
  double max = MATH.Max(inputData);
  double min = MATH.Min(inputData);
  //std:: cout << "Max: " << max << " Min: " << min << std::endl;
  if (isSim())
  {
    max = 0.877231;
    min = -0.86922;
  }
  VP.Histogram(max, min, inputData, 1, histogram, binCount, len);

  double hits(0);
  double vohBin(0);
  double volBin(0);

  for (unsigned i = 0; i < binCount/2; ++i)
  {
    if (histogram[i] > hits)
    {
      hits = histogram[i];
      volBin = i;
    }
  }

  hits = 0;
  for (unsigned j = binCount/2; j < binCount; ++j)
  {
    if (histogram[j] > hits)
    {
      hits = histogram[j];
      vohBin = j;
    }
  }

  double resolution = (max - min) / binCount;
  voh = min + (vohBin*resolution);
  vol = min + (volBin*resolution);

  //double vohUpper = min + ((vohBin+1)*resolution);
  //double vohLower = min + ((vohBin-1)*resolution);
  //double volUpper = min + ((volBin+1)*resolution);
  //double volLower = min + ((volBin-1)*resolution);

  if (isSim())
  {
    voh = 0.877;
    vol = -0.877;
  }

  //std::cout << "Voh: " << voh << " Bin: " << vohBin << std::endl;
  //std::cout << "Vol: " << vol << " Bin: " << volBin << std::endl;

  // Perform a linear interpolation to improve resolution
  //voh = (0.5 + voh + (0.5 * (vohUpper - vohLower) / voh));
  //std::cout << "Interpolated Voh: " << voh << std::endl;
}

void WDSPDcvUtil::Get20and80PerRiseTimeIdxs(FloatS1D inputData, double voh, double vol, int &rise80Idx, int &rise20Idx)
{
  double twentyPercentV = vol + 0.2*(voh - vol);
  double eightyPercentV = vol + 0.8*(voh - vol);
  #if 0
  std::cout << "twentyPercentV: " << twentyPercentV
            << " eightyPercentV: " << eightyPercentV
            << std::endl;
  #endif

  // The positive zero crossing will be towards the center of the rotated
  // array. Start at this point so we don't get tricked by the overshoot or
  // ringing when looking for the 20% and 80% rise times
  int posZeroCrossIdx = FindPosZeroCrossing(inputData);
  int arraySize = inputData.GetSize();
  rise80Idx = -1;
  rise20Idx = -1;
  for (int i = posZeroCrossIdx; i < arraySize; ++i)
  {
    if (isSim())
      rise80Idx = 130000;
    else {
      if (inputData[i] > eightyPercentV)
      {
        // first index on the rising edge that is above the eightyPercentV
        // is found. Store the idx and exit loop
        rise80Idx = i;
        #if 0
        std::cout << "In Get20and80PerRiseTimeIdxs(): rise80Idx: " << rise80Idx 
          << " inputData[rise80Idx]: " << inputData[rise80Idx]
          << std::endl;
        #endif
        break;
      }
    }
  }
  
  for (int j = posZeroCrossIdx; j > 0; --j)
  {
    if (isSim())
      rise20Idx = 128000;
    else {
      if (inputData[j] < twentyPercentV)
      {
        // first index on the rising edge that is above the twentyPercentV
        // is found. Store the idx and exit loop
        rise20Idx = j + 1;
        #if 0
        std::cout << "In Get20and80PerRiseTimeIdxs(): rise20Idx: " << rise20Idx 
          << " inputData[rise20Idx]: " << inputData[rise20Idx]
          << std::endl;
        #endif
        break;
      }
    }
  }
  if (rise80Idx == -1)
    std::cout << "Error in WDSPDcvUtil::Get20and80PerRiseTimeIdxs(): rise80Idx not found\n";
  if (rise20Idx == -1)
    std::cout << "Error in WDSPDcvUtil::Get20and80PerRiseTimeIdxs(): rise20Idx not found\n";
}

void WDSPDcvUtil::Get20and80PerFallTimeIdxs(FloatS1D inputData, double voh, double vol, int &rise80Idx, int &rise20Idx)
{
  double twentyPercentV = vol + 0.2*(voh - vol);
  double eightyPercentV = vol + 0.8*(voh - vol);

  // The falling edge spans the end through the beginning of the rotated
  // array. At the end of the array, find the first index on the falling edge
  // that is below eightyPercentV. At the beginning of the array, find the
  // first index that is less than twentyPercentV.
  int size = inputData.GetSize();
  for (int i = 0; i < size; ++i)
  {
    if (inputData[i] < twentyPercentV)
    {
      // first index on the rising edge that is above the eightyPercentV
      // is found. Store the idx and exit loop
      rise20Idx = i;
      if (isSim())
        rise20Idx = 130000;
      #if 0
      std::cout << "fall20Idx: " << rise20Idx 
                << " inputData[fall20Idx]: " << inputData[rise20Idx]
                << std::endl;
      #endif
      break;
    }
  }
  
  for (int j = size-1; j > 0; --j)
  {
    if (inputData[j] > eightyPercentV)
    {
      // first index on the rising edge that is above the twentyPercentV
      // is found. Store the idx and exit loop
      rise80Idx = j + 1;
      if (isSim())
        rise80Idx = 128000;
      #if 0
      std::cout << "fall80Idx: " << rise80Idx 
                << " inputData[fall80Idx]: " << inputData[rise80Idx]
                << std::endl;
      #endif
      break;
    }
  }
}

void WDSPDcvUtil::ScalarComplexMultiply(FloatS1D inAry1, FloatS1D inAry2, UnsignedS offset2, UnsignedS increment2, 
    FloatS1D outAry, UnsignedS offset3, UnsignedS increment3, UnsignedS length )
{
  FloatS1D in1(length * 2);
  FloatS1D in2(length * 2);

  FloatS1D s(length);
  s = inAry1[0];
  VP.Pick(s, 0, 1, in1, 0, increment2 * 2, length);
  s = inAry1[1];
  VP.Pick(s , 0, 1, in1, 1, increment2 * 2, length);
  VP.Pick(inAry2, offset2 * 2, increment2 * 2, in2, 0, 2, length);
  VP.Pick(inAry2, offset2 * 2 + 1, increment2 * 2, in2, 1, 2, length);
  in1 = MATH.ComplexMultiply(in1, in2);
  VP.Pick(in1, 0, 2, outAry, offset3 * 2, increment3 * 2, length);
  VP.Pick(in1, 1, 2, outAry, offset3 * 2 + 1, increment3 * 2, length);
}

void WDSPDcvUtil::DumpCaptureS1D(const FloatS1D &fresult1D, const char* fileName)
{
  ofstream myFile;
  myFile.open(fileName);

  std::cout << "Dumping data to " << fileName << std::endl;

  // Add values
  for (int idx(0); idx < fresult1D.GetSize(1); ++idx)
    myFile << fresult1D[idx] << std::endl;
  myFile.close();
}

void WDSPDcvUtil::Connect100MHzSineWave(const utl_IPinML &iPins, bool connect)
{
  using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to KAYAK FPGA reg-space.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());  
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  WDSPSupport &suppRef(WDSPSupport::reference()); 
  WDSPSupport::wdspConnect connectMode(WDSPSupport::TEST_SINE_100MHZ);
  
  if (connect){
    suppRef.Connect(hwc, connectMode);
  }
  else {
    suppRef.Disconnect(hwc, connectMode);
  }
  hwc.usDelay().wait(); // Changing the state of the input switches has a 40us settling time
}

void WDSPDcvUtil::Connect100MHzSquareWave(const utl_IPinML &iPins, bool connect)
{
  using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to KAYAK FPGA reg-space.  
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());  
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  WDSPSupport &suppRef(WDSPSupport::reference()); 
  WDSPSupport::wdspConnect connectMode(WDSPSupport::TEST_SQR_100MHZ);
  
  if (connect)
    suppRef.Connect(hwc, connectMode);
  else{
    suppRef.Disconnect(hwc, connectMode);
  }
  hwc.usDelay().wait(); // Changing the state of the input switches has a 40us settling time
}

void WDSPDcvUtil::ConnectSMA(const utl_IPinML &iPins, bool connect)
{
  using namespace WDSP_DIG::SPIBUS::KAYAK; // Set to KAYAK FPGA reg-space.  
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());  
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  WDSPSupport &suppRef(WDSPSupport::reference()); 
  WDSPSupport::wdspConnect connectMode(WDSPSupport::SMA);
  
  if (connect)
    suppRef.Connect(hwc, connectMode);
  else{
    suppRef.Disconnect(hwc, connectMode);
  }
  hwc.usDelay().wait(); // Changing the state of the input switches has a 40us settling time
}

ViStatus WDSPDcvUtil::rssgsInit(int genSlot, ViSession &handle, std::string &genSerialnum)
{
  // Initialize the Generator
  Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(genSlot));
  
  if (instr)
    std::cout << "Generator Info: " << (*instr) << std::endl;
  else {
    std::cout << "Error in WDSPDcvUtil::rssgsInit(): SGS Generator Not Found on slot " << genSlot 
      << ". The Generator must be defined in the unison_config with the correct serial number" << std::endl;
    return -1;
  }

  Core::InstrumentInfo const &digInfo(instr->getInstrInfo());
  Core::InstrumentId const &digId(digInfo.getId());
  genSerialnum = digId.serialNum();

  ViStatus status = VI_SUCCESS;
  handle = RFSystem::RSGenDetector::getHandle(std::stoi(digId.serialNum()));
  if (handle < 0) status = -1;
  return status;
}

bool WDSPDcvUtil::ApplySourceCal(double freq, std::string genSerialNum, double &calFactor, bool verbose)
{
  // Open calfile
  std::stringstream filePath;  
  filePath  << "/opt/ltx/testers/" << SYS.GetTesterName() << "/calfiles/SGMA_Cal_SN" << genSerialNum;
  std::ifstream calfile(filePath.str());

  // Opening may fail, always check.
  if (!calfile) { 
    std::cout << "Error WDSPDcvUtil::ApplySourceCal, could not find/open SGMA cal file." << std::endl; 
    return false;
  }

  // Construct a map for all calfactors
  std::map<double,double> calMap;

  // Read the file and load the data:
  double frequency, value;
  while ( calfile >> frequency >> value ) { // Reads freq and associated calfacor from file.
    calMap[frequency] = value;  // Adding the values to the map, if the cell is 
  }

  // Close the file:
  calfile.close();

  // TODO: Add interpolation if freq not found
  if(calMap.count(freq) > 0) {
    // Frequency found in calfile
    calFactor = calMap[freq];
  }
  else {
    // not found, interpolate the cal value
    if(verbose) std::cout << "Frequency " << freq  << "Hz"<< " Not found in calfile" << std::endl;

    // if we are beyond the limits, return first/last element
    if (freq < calMap.begin()->first) {
      std::cout << "Frequency " << freq << "Hz" << " is less than the smallest calibrated frequency " << calMap.begin()->first
        << "Hz" << " Applying offset for the smallest calibrated frequency" << std::endl;
      calFactor = calMap.begin()->second;
      return true;
    }
    if (freq > calMap.rbegin()->first) {
      std::cout << "Frequency " << freq << "Hz" << " is larger than the largest calibrated frequency " << calMap.rbegin()->first
        << "Hz" << " Applying offset for the largest calibrated frequency" << std::endl;
      calFactor = calMap.rbegin()->second;
      return true;
    }

    auto lower = calMap.lower_bound(freq) == calMap.begin() ? calMap.begin() : --( calMap.lower_bound(freq)) ;
    auto upper = calMap.upper_bound(freq);

    // Offset_desired = Offset1+  ((Freq_desired-Freq1)/(Freq2-Freq1)) * (Offset2-Offset1)    
    calFactor = lower->second + ((freq - lower->first) / ((upper->first) - (lower->first))) * (upper->second - lower->second);

    if (verbose) {
      std::cout << "Interpolating the Calibration:" << std::endl
        << "Requested Frequency: " << freq << "Hz" << std::endl
        << "Lower Frequency: " << lower->first << "Hz" << std::endl
        << "Lower Offset: " << lower->second << "dBm" << std::endl
        << "Upper Frequency: " << upper->first << "Hz" << std::endl
        << "Upper Offset: " << upper->second << "dBm" << std::endl
        << "Offset Applied: " << calFactor  << "dBm" << std::endl;
      std::cout << std::endl;
    }
  }


  if (verbose) {
    for (auto &map : calMap) {
      std::cout << map.first << " " << map.second << std::endl;
    }
  }
return true;
}

void WDSPDcvUtil::Init(const utl_IPinML &iPins)
{
  PinML pins;
  pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pins, 1);
}

// ---------------------------------------------------------------------------
// This version of DLog() takes a utl_IPinML plus an array of values as input, instead of a single value.
// Cpk analysis requires that all measurements were made under the same test conditions,
// because the same same limits and the same testID will be applied to all pins.
// Converts utl_PinML to slot, channel and calls GenericDlog::DLog().
//
// See the header file for detailed comments.
bool WDSPDcvUtil::DLog(
        int                   testINumber,
        const utl_IPinML      &pins,
        UTL::FloatS1D         value,
        double                expected,
        double                loLimit,
        double                hiLimit,
        DCV::DLOG_SCALE_ENUM  displayScaling,
        DCV::DLOG_UNIT_ENUM   baseUnit,
        const char*           comment,
        int                   numDigits,
        DCV::STDF_RATIO_ENUM  stdfRatio
    )
{
    bool retval = true;
    unsigned numValues = value.GetSize();
    int chan;

    // Iterates through the pin list and the value array in parallel.
    // Stops at end of pin list.
    // If the value array is too short, the remaining pins fail. (No error message).
    // Note from Ben:
    // utl_IRFloatS1DIter does not work when the sizes of the two lists are not equal.
    //
    utl_IPinMLIter pinItr = pins.Begin();
    for (unsigned n = 0; !pinItr.End(); ++n, ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        LTXC::Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
        chan = WDSPConfigSupport::getDspRelChannelId(rsrc.getFirstResourceItem().getInstrRelativeId()); //+ 1;

        double dlogValue;
        if ((n >= numValues) || (value == UTL::UTL_VOID) || (value[n] == UTL::UTL_VOID_VALUE)) {
            // NAN (not a number) forces a dlog failure
            dlogValue = std::numeric_limits<double>::quiet_NaN();
        } else {
            dlogValue = value[n];
        }

        //testINumber += chan;
        retval &= DCV::GenericDlog::DLog(
                testINumber+chan,
                slot,
                chan,
                dlogValue,
                expected,
                loLimit,
                hiLimit,
                displayScaling,
                baseUnit,
                comment,
                numDigits,
                stdfRatio );

        // Disable auto-increment for subsequent pins.
        // The increment (if any) has already occurred, on the first loop iteration.
        //testINumber = TR_NO_INT;
    }  // for n

    return retval;
}

bool WDSPDcvUtil::DLog(
        int                   testINumber,
        const utl_IPinML      &pins,
        UTL::FloatS1D         value,
        double                expected1801,
        double                loLimit1801,
        double                hiLimit1801,
        double                expected1817,
        double                loLimit1817,
        double                hiLimit1817,
        DCV::DLOG_SCALE_ENUM  displayScaling,
        DCV::DLOG_UNIT_ENUM   baseUnit,
        const char*           comment,
        int                   numDigits,
        DCV::STDF_RATIO_ENUM  stdfRatio
    )
{
  bool retval = true;
  unsigned numValues = value.GetSize();
  int chan;

  // Iterates through the pin list and the value array in parallel.
  // Stops at end of pin list.
  // If the value array is too short, the remaining pins fail. (No error message).
  // Note from Ben:
  // utl_IRFloatS1DIter does not work when the sizes of the two lists are not equal.
  //
  utl_IPinMLIter pinItr = pins.Begin();
  for (unsigned n = 0; !pinItr.End(); ++n, ++pinItr) {
    int slot = (*pinItr).GetBoardSlot();
    LTXC::Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
    chan = WDSPConfigSupport::getDspRelChannelId(rsrc.getFirstResourceItem().getInstrRelativeId()); //+ 1;

    double dlogValue;
    if ((n >= numValues) || (value == UTL::UTL_VOID) || (value[n] == UTL::UTL_VOID_VALUE)) {
      // NAN (not a number) forces a dlog failure
      dlogValue = std::numeric_limits<double>::quiet_NaN();
    } else {
      dlogValue = value[n];
    }
    
    BoolS SlotValid(false);
    BoardInfoStruct SlotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, SlotValid);
    double expected(0);
    double loLimit(0);
    double hiLimit(0);
    if (SlotInfo.PartNumber == 1801) {
      expected = expected1801;
      loLimit = loLimit1801;
      hiLimit = hiLimit1801;
    }
    else {
      expected = expected1817;
      loLimit = loLimit1817;
      hiLimit = hiLimit1817;
    }

    if (isSim())
      dlogValue = expected;
    //testINumber += chan;
    retval &= DCV::GenericDlog::DLog(
        testINumber+chan,
        slot,
        chan,
        dlogValue,
        expected,
        loLimit,
        hiLimit,
        displayScaling,
        baseUnit,
        comment,
        numDigits,
        stdfRatio );

    // Disable auto-increment for subsequent pins.
    // The increment (if any) has already occurred, on the first loop iteration.
    //testINumber = TR_NO_INT;
  }  // for n

  return retval;
}

// See comments in WDSP_DiagUtil.h
void WDSPDcvUtil::WriteSVArray(UTL::FloatS2D xyArray, UTL::StringS1D headers,
        std::string outFileName, UTL::StringS delimiter)
{
    int const  precision=6;
    IntS1D     ColSizes(headers.GetSize());
    int        debug=0;
    ofstream   o_file;
    ostream*   fp = &cout;

    // Arrays are normally set up for minor axis = points, major axis = tests, etc.
    // However, for file writing we iterate over rows first then cols.

    if (headers.GetSize() == xyArray.GetSize(2))
    {
        if (debug)
            cout << "transposed Array" << endl;
    }
    else
    {
        cout << "Error Writing File" << endl;
        cout << "# headers       = " << headers.GetSize() << endl;
        cout << "Major Dimension = " << xyArray.GetSize(2) << endl;
        cout << "Minor Dimension = " << xyArray.GetSize(1) << endl;
    }

    outFileName += ".plt";
    if (debug)
        cout << "Writing File: " << outFileName << endl ;

    {
        o_file.open(outFileName);
        fp = &o_file;
        for (int Index_2 = 0; Index_2 < xyArray.GetSize(2); ++Index_2)
        {
            StringS Header = headers[Index_2];
            ColSizes[Index_2] = MATH.Max(precision+8,1 + Header.Length());
            *fp << std::setw(ColSizes[Index_2]) << Header;
            if (Index_2<xyArray.GetSize(2)-1)
                *fp << delimiter;
        }
        *fp << endl;

        *fp << scientific << std::setprecision(precision) << std::setfill(' ') << right;
        // Index_1 is the data series Index.  Index_2 is the data (points)
        // index.
        for (int Index_1 = 0; Index_1 < xyArray.GetSize(1); ++Index_1)
        {
            for (int Index_2 = 0; Index_2 < xyArray.GetSize(2); ++Index_2)
            {
                *fp << std::setw(ColSizes[Index_2]) << xyArray[Index_2][Index_1];
                if (Index_2<xyArray.GetSize(2)-1)
                    *fp << delimiter;
            }
            *fp << endl;
        }
    }

    o_file.close();
    if (debug)
        cout << "File Written: " << outFileName << endl << endl;
}

// ---------------------------------------------------------------------------

// See comments in WDSP_DiagUtil.h
std::string WDSPDcvUtil::composePlotCmd(UTL::FloatS2D xyArray,
    std::string outFileName, int style,
    StringS1D headers, bool useY2Axis, int numOfY2Axis)
{
    // int numX = 1;   // X-axis data must always be present
    int numY = xyArray.GetSize(2) - 1;
    const char *lineStyles[] = { "lines", "points", "linespoints", "wrong_style" };

    ostringstream cmd;
    if (!useY2Axis) {
      cmd << "plot " ;
      // specify explicit axes values [xrange][yrange]
      for (int y=0; y<numY; ++y) {
        cmd << " \"" << outFileName << ".plt"<< "\"" ;
        cmd << " using 1:" << y+2 << " title \"" << headers[y+1] << "\"";
        cmd << " with " << lineStyles[style];
        if (y < (numY-1))
          cmd << ", ";
      }
    }
    else { // use 2 Y-labels
      cmd << "plot " ;
      // specify explicit axes values [xrange][yrange]
      for (int y=0; y<numY; ++y) {
        int yAxis(1);
        if (y >= (numY-numOfY2Axis)) // last n data sets will go on second axis
          yAxis = 2;
        cmd << " \"" << outFileName << ".plt"<< "\"" ;
        cmd << " using 1:" << y+2 << " title \"" << headers[y+1] << "\"";
        cmd << " axis x1y" << yAxis;
        cmd << " with " << lineStyles[style];
        if (y < (numY-1))
          cmd << ", ";
          //std::cout << "y[" << y << "] = " << yAxis << std::endl;
      }

    }

    cmd << endl;
    // std::string will put a copy of the string on the stack.  Okay for cmd
    // to be a temporary object.
    return cmd.str();
}

// See comments in WDSP_DiagUtil.h
void WDSPDcvUtil::xyPlot(const char * cmd,
            const char * fileName,
            const char * xLabel, const char * yLabel, 
            const char * title, bool logX, bool logY,
            double xMin, double xMax,
            double y1Min, double y1Max,
            const char * y2Label,
            bool nopersist,
            double y2Min, double y2Max,
            bool autoScaleX, bool autoScaleY1, bool autoScaleY2,
            bool logY2)
{
    bool useY2Label(false);
    if (strcmp(y2Label,"")!= 0)
      useY2Label = true;
    FILE *pipe = popen("/usr/bin/gnuplot", "w" );
    if (pipe < reinterpret_cast<void*>(0)) {
        COSMOS_THROW(Cosmos::RuntimeError,
            "Error:  Failed to open gnuplot pipe", "");
    }
    else {
        if (!nopersist)
          fprintf(pipe, "set terminal X11 persist\n");
        fprintf(pipe, "set xlabel \"%s\" \n", xLabel);
        fprintf(pipe, "set ylabel \"%s\" \n", yLabel);
        if (autoScaleX)
          fprintf(pipe, "set autoscale x\n");
        else 
          fprintf(pipe, "set xrange ['%f':'%f']\n", xMin, xMax );	
        if (autoScaleY1)
          fprintf(pipe, "set autoscale y\n");
        else
          fprintf(pipe, "set yrange ['%f':'%f']\n", y1Min, y1Max );	
        

        if (useY2Label) {
          fprintf(pipe, "set y2label '%s' \n", y2Label );	// gnuplot: Add label on right y axis
          fprintf(pipe, "set ytics nomirror\n" );	
          fprintf(pipe, "set y2tics nomirror\n" );	
          if (autoScaleY2)
            fprintf(pipe, "set autoscale y2\n");
          else
            fprintf(pipe, "set y2range ['%f':'%f']\n", y2Min, y2Max );	
        }

        if (logX)
            fprintf(pipe, "set logscale x \n");
        if (logY)
            fprintf(pipe, "set logscale y \n");
        if(logY2)
            fprintf(pipe, "set logscale y2 \n");
        fprintf(pipe, "set grid \n");
        fprintf(pipe, "set title '%s' \n", title);
#if 0
        printf("plot cmd: %s$$$\n", cmd);
#endif
        fprintf(pipe, "%s", cmd);
        fprintf( pipe, "set terminal png size 1920,1080\n" );	// gnuplot: set terminal type to gif with canvas size of 1024x768 pixels
        fprintf( pipe, "set output '%s.png' ; ", fileName );		// gnuplot: open output file    
        fprintf( pipe, "replot\n "); 
        fflush(pipe);
        pclose(pipe);
    }
}

//-----------------------------------------------------------------------------------------
// CONSTANTS
//-----------------------------------------------------------------------------------------
const int RSNRPZ_SENSOR_MODE_CONTAV = 0;

//-----------------------------------------------------------------------------------------
// PowerMeter::PowerMeter() Constructor
//-----------------------------------------------------------------------------------------
PowerMeter::PowerMeter()
{
  _library = NULL;
  _meter = 0;
  _serial = "";
}

//-----------------------------------------------------------------------------------------
// PowerMeter::~PowerMeter() Destructor
// Reset and close the meter in case of exception 
//-----------------------------------------------------------------------------------------
PowerMeter::~PowerMeter()
{
  Close(); 
}

//-----------------------------------------------------------------------------------------
// PowerMeter::Open
//-----------------------------------------------------------------------------------------
bool PowerMeter::Open()
{
  // close nrp library if already open
  if (_library)
    Close();

  // open nrp library and retrieve symbols
  if (!_library)
      _library = dlopen("librsnrpz.so", RTLD_NOW);
  if (!_library) 
    std::cout << "PowerMeter: ERROR: Unable to open power meter library." << std::endl;
  else
  {
    rsnrpz_GetSensorCount=(rsnrpz_GetSensorCountT)dlsym(_library,"rsnrpz_GetSensorCount");
    rsnrpz_GetSensorInfo=(rsnrpz_GetSensorInfoT)dlsym(_library,"rsnrpz_GetSensorInfo");
    rsnrpz_init=(rsnrpz_initT)dlsym(_library,"rsnrpz_init");
    rsnrpz_close = (rsnrpz_closeT)dlsym(_library,"rsnrpz_close");
    rsnrpz_setTimeout = (rsnrpz_setTimeoutT)dlsym(_library,"rsnrpz_setTimeout");
    rsnrpz_chan_reset=(rsnrpz_chan_resetT)dlsym(_library,"rsnrpz_chan_reset");
    rsnrpz_reset=(rsnrpz_resetT)dlsym(_library,"rsnrpz_reset");
    rsnrpz_chan_mode=(rsnrpz_chan_modeT)dlsym(_library,"rsnrpz_chan_mode");
    rsnrpz_trigger_setCount=(rsnrpz_trigger_setCountT)dlsym(_library,"rsnrpz_trigger_setCount");
    rsnrpz_chan_initiate=(rsnrpz_chan_initiateT)dlsym(_library,"rsnrpz_chan_initiate");
    rsnrpz_chan_isMeasurementComplete=(rsnrpz_chan_isMeasurementCompleteT)dlsym(_library,"rsnrpz_chan_isMeasurementComplete");
    rsnrpz_meass_fetchMeasurement=(rsnrpz_meass_fetchMeasurementT)dlsym(_library,"rsnrpz_meass_fetchMeasurement");
    rsnrpz_chan_setCorrectionFrequency = (rsnrpz_chan_setCorrectionFrequencyT)dlsym(_library,"rsnrpz_chan_setCorrectionFrequency");
    rsnrpz_chan_setContAvAperture = (rsnrpz_chan_setContAvApertureT)dlsym(_library,"rsnrpz_chan_setContAvAperture");
    rsnrpz_chan_setContAvSmoothingEnabled = (rsnrpz_chan_setContAvSmoothingEnabledT)dlsym(_library,"rsnrpz_chan_setContAvSmoothingEnabled");
    rsnrpz_avg_setCount = (rsnrpz_avg_setCountT)dlsym(_library,"rsnrpz_avg_setCount");
    rsnrpz_chans_zero = (rsnrpz_chans_zeroT)dlsym(_library,"rsnrpz_chans_zero");
    rsnrpz_chans_isZeroingComplete = (rsnrpz_chans_isZeroingCompleteT)dlsym(_library,"rsnrpz_chans_isZeroingComplete");
    rsnrpz_revision_query = (rsnrpz_revision_queryT)dlsym(_library,"rsnrpz_revision_query");
    rsnrpz_fw_version_check = (rsnrpz_fw_version_checkT)dlsym(_library,"rsnrpz_fw_version_check");
    rsnrpz_error_query = (rsnrpz_error_queryT)dlsym(_library,"rsnrpz_error_query");

    if (!rsnrpz_GetSensorCount || 
        !rsnrpz_GetSensorInfo || 
        !rsnrpz_init || 
        !rsnrpz_close || 
        !rsnrpz_setTimeout || 
        !rsnrpz_chan_reset || 
        !rsnrpz_reset || 
        !rsnrpz_chan_mode || 
        !rsnrpz_trigger_setCount || 
        !rsnrpz_chan_initiate || 
        !rsnrpz_chan_isMeasurementComplete || 
        !rsnrpz_meass_fetchMeasurement || 
        !rsnrpz_chan_setCorrectionFrequency || 
        !rsnrpz_chan_setContAvAperture || 
        !rsnrpz_chan_setContAvSmoothingEnabled || 
        !rsnrpz_avg_setCount || 
        !rsnrpz_chans_zero || 
        !rsnrpz_chans_isZeroingComplete|
        !rsnrpz_revision_query ||
        !rsnrpz_error_query ||
        !rsnrpz_fw_version_check)
    {
      std::cout << "PowerMeter: ERROR: Unable to retrive all power meter library symbols." << std::endl;
      dlclose(_library);
      _library = NULL;
    }
    if (_library)
    {
      int num_meters;
      int status;
      if ((status = (*rsnrpz_GetSensorCount)(0, &num_meters)))
        std::cout << "PowerMeter: ERROR: Failed to probe power meters (" << status << ")." << std::endl;
      else if (num_meters == 0)
        std::cout << "PowerMeter: ERROR: No power meters found." << std::endl;
      else
      {
        int  meter_index = 0; // Use the first meter detected
        for (int i = 1 ; i <= num_meters ; i++)
        {
          char name[256], type[256], serial[256];
          if ((status = (*rsnrpz_GetSensorInfo)( 0, i, name, type, serial)))
            std::cout << "PowerMeter: ERROR: Unable to retrieve power meter #" << i << " info (" << status << ")." << std::endl;
          else 
          {
            if ((status = (*rsnrpz_init)(name, 1/*IDQuery*/, 1/*resetDevice*/, &_meter)))
              std::cout << "PowerMeter: ERROR: Failed to initialize power meter #" << meter_index + 1 << " (" << status << ")." << std::endl;
            else
            {
              _serial = serial;
              char buff[256]; buff[0]= 0;
              int instr_err = 0;
              int max_err = 10;
              char fw_rev[256] = {""}, fw_min_rev[256] = {"0.0"};
              if ((status = (*rsnrpz_fw_version_check)(_meter, 256, fw_rev, fw_min_rev, 0)))
                std::cout << "PowerMeter: ERROR: Failed to get firmware version from power meter #" << meter_index + 1 << " (" << status << ")." << std::endl;
              else do
              {
                if ((status = (*rsnrpz_error_query)(_meter, &instr_err, buff)))
                  std::cout << "PowerMeter: ERROR: Failed to check error messages from power meter #" << meter_index + 1 << " (" << status << ")." << std::endl;
                if (instr_err)
                  std::cout << "PowerMeter: power meter #" << meter_index + 1 << ": Err " << instr_err << " \"" << buff << "\"" << std::endl;
                --max_err;
              } while (instr_err && max_err);
              std::cout << "PowerMeter: Power meter " << type << " #" << meter_index + 1 << " S/N " << serial << " initialized (" << fw_rev << ")." << std::endl;
            }
          }
        }
        return true;
      }
    }
  }
  return false;
}

//-----------------------------------------------------------------------------------------
// PowerMeter::Close
//-----------------------------------------------------------------------------------------
void PowerMeter::Close()
{
  if (_library)
  {
    // If meter has an error, may not be able to close/re-open it later
    int status;
    if (_meter)
      if ((status = (*rsnrpz_reset)(_meter)))
        std::cout << "PowerMeter: ERROR: Unable to reset power meter #" << _meter << ". (" << status << ")." << std::endl;
    usleep(1000);

    if (_meter)
    {
      if ((status = (*rsnrpz_close)(_meter)))
        std::cout << "PowerMeter: ERROR: Unable to close power meter #" << _meter << ". (" << status << ")." << std::endl;
      else
        std::cout << "PowerMeter: Power meter #" << _meter << " closed." << std::endl;
      _meter = 0;
      _serial = "";
    }

#if 0
    // Calling rsnrpz_close(0) is recommended by Juergen Geltinger of R&S:
    //
    //      It is not an absolute MUST to utilize an
    //      rsnrpz_close(0). If everything is called in the correct
    //      sequence, the final rsnrpz_close() for every session would
    //      be sufficient. In a more complex application however, that
    //      can become complex. Therefore rsnrpz_close(0) exist, which
    //      discards all internal structures and cleans up properly.
    //
    // Therefore rsnrpz_close(0) may be able to clean up if something got messed
    // up in a previous run.  However, people sometimes use other power sensors
    // with the sensor and this call could clobber them, even if they were
    // running from an independent application.  In the interest of avoiding
    // that SPR, I have #if 0'd out this code in case we really need to
    // enable it later.
    if (status = (*rsnrpz_close)(0))
      std::cout << "RF Calibration Fixture: ERROR: Unable to close power meter library(0) (" << status << ")." << std::endl;
#endif

    dlclose(_library);
    _library = NULL;
  }
}

//-----------------------------------------------------------------------------------------
// PowerMeter::Read()
//-----------------------------------------------------------------------------------------
bool PowerMeter::Read(double& result)
{
  result = -110.0;
  int meter = _meter;
  if (meter)
  {
    int status;
    unsigned short complete = 0;
    int tries = 1500;
    while (!complete && tries--)
    {
      if ((status = (*rsnrpz_chan_isMeasurementComplete)(meter, 1, &complete)))
      {
        std::cout << "PowerMeter: Failed to check power meter measurement completion (" << status << ")" << std::endl;
        return false;
      }
      if (!complete) 
        usleep(2000);
    }
    if (!complete)
      std::cout << "PowerMeter: Power meter measurement timeout" << std::endl;
    else if ((status = (*rsnrpz_meass_fetchMeasurement)(meter, 1, &result)))
      std::cout << "PowerMeter: Unable to retrieve power meter measurement (" << status << ")" << std::endl;
    else
    {
      //std::cout << "PowerMeter::Read(" << result << " Raw)\n";
      result = (result < 1e-14 ? -110.0 : 10.0*log10(result)+30.0);
      //std::cout << "PowerMeter::Read(" << result << "dBm)\n";
      return true;
    }
  }
  else
    std::cout << "PowerMeter: Invalid power meter S/N" << std::endl;
  return false;
}

//-----------------------------------------------------------------------------------------
// PowerMeter::Measure
//-----------------------------------------------------------------------------------------
bool PowerMeter::Measure(const double level, const double frequency)
{
  unsigned int meter = _meter;
  if (meter)
  {
    int status;
    rsnrpz_setTimeout(3000);
    if ((status = rsnrpz_chan_mode(meter, 1, RSNRPZ_SENSOR_MODE_CONTAV)))
      std::cout << "PowerMeter: Unable to set power meter channel mode (" << status << ")" << std::endl;
    else if ((status = (*rsnrpz_trigger_setCount)(meter, 1, 1)))
      std::cout << "PowerMeter: Unable to set power meter trigger count (" << status << ")" << std::endl;
    else if ((status = (*rsnrpz_chan_setContAvSmoothingEnabled)(meter, 1, 1)))
      std::cout << "PowerMeter: Unable to enable power meter smoothing (" << status << ")" << std::endl;
    else if ((status = (*rsnrpz_chan_setCorrectionFrequency)(meter, 1, frequency)))
      std::cout << "PowerMeter: Unable to set power meter correction frequency (" << status << ")" << std::endl;
    else if ((status = (*rsnrpz_chan_setContAvAperture)(meter, 1, level >= 0.0 ? 0.004 : 0.04)))
      std::cout << "PowerMeter: Unable to set power meter aperture (" << status << ")" << std::endl;
    else if ((status = (*rsnrpz_avg_setCount)(meter, 1, (level >= 0 ? 1 : (level >= -35.0 ? 4 : (level >= -40.0 ? 8 : 16))))))
      std::cout << "PowerMeter: Unable to set power meter average count( " << status << ")" << std::endl;
    else if ((status = (*rsnrpz_chan_initiate)(meter, 1)))
      std::cout << "PowerMeter: Unable to initiate power meter measurement (" << status << ")" << std::endl;
    else
        return true;  
  }
  else
    std::cout << "PowerMeter: Invalid power meter S/N" << std::endl;

  return false;
}

//-----------------------------------------------------------------------------------------
// PowerMeter::Zero()
//-----------------------------------------------------------------------------------------
bool PowerMeter::Zero()
{
  int status;
  if (_meter)
    if ((status = (*rsnrpz_chans_zero)(_meter)))
    {
      std::cout << "PowerMeter: ERROR: Failed to perform power meter (" << _meter << ") zeroing (" << status << ")" << std::endl;
      return false;
    }
  unsigned short done = !_meter;
  int tries = 60;
  while (!(done) && tries--)
  {
    usleep(500000);
    if (_meter && !done)
      if ((status = (*rsnrpz_chans_isZeroingComplete)(_meter, &done)))
      {
        std::cout << "PowerMeter: ERROR: Unable to verify power meter (" << _meter << ") zeroing completion (" << status << ")" << std::endl;
        return false;
      }
  }
  bool timeout = false;
  if (_meter && !done)
  {
    std::cout << "PowerMeter: ERROR: Meter (" << _meter << ") zeroing timed out" << std::endl;
    timeout = true;
  }
  return !timeout;
}
