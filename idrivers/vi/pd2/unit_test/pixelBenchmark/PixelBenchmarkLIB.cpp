/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif
#include <stdlib.h>
#include "UnisonDriver.h"
#include "cosmlib/bitmask/BitMask.h"
#include "unit_test/LtxUtso.h"
#include "XDB/Phoenix/derived/registers/PHX_PD1.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/Resource.h"
#include "testerbus/manager/ThreadInfo.h"
#include <sys/utsname.h>
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SiteRsrcIter.h"
#include "config/phx_pd1/PD1CalData.h"
#include <random>

namespace {
enum
{
    DISPLAY_FORMAT_DEFAULT,
    DISPLAY_FORMAT_COMMA_SEPARATED
};
double const MEASURE_SAMPLE_LSB = 312.5e-6;
unsigned int const MEASURE_SAMPLES_MAX = 131072;
double const PD_MEASURE_MIN_DELAY_MIN = 4.12e-6;
////////////////////////////////////////////////////////////////////////////////
//
bool boolVar(const char* name)
{
    bool result = true;
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_BOOL)
        {
            result = bool(expr.GetBoolValue()[*ActiveSites.Begin()]);
        }
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
//
int32_t intVar(const char* name)
{
    int result = 0;
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_INT)
        {
            result = int32_t(expr.GetIntValue()[*ActiveSites.Begin()]);
        }
    }

    return result;
}
  // return true is on simulator
  bool isSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
  }

  int isDebug() {
    static int debug = !!::getenv("PD2_DEBUG");
    return debug;
  }

  bool isDebugTrig() {
    static bool debugTrig = !!::getenv("PD2_DEBUG_TRIG");
    return debugTrig;
  }

  void Breakpoint(char const *BPName) {
    if (RunTime.BreakpointActive(BPName)) {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
  }
  
  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }

  void DumpDebug1(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "-----------";
      std::cout << padding << " " << str << " " << padding << std::endl;
    }
  }

  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinML " << padding << std::endl;
    }
  }
  void DumpDebug1M(std::string const &str, PinM const &pin) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinM " << pin << " " << padding << std::endl;
    }
  }

  void DumpSamplesM1D(FloatM1D const &fresult1D) {
    if (isDebug() > 1)
      for (int pdx(0); pdx < fresult1D.GetSize(); ++pdx)
        std::cout<<"pin"<<std::setw(2)<<pdx+1<<": ("<<fresult1D[pdx]<<")"<<std::endl;
  }
  void DumpSamplesM1D(PinML &pin, FloatM1D const &fresult1D) {
    if (isDebug() > 1)
      for (int pdx(0); pdx < fresult1D.GetSize(); ++pdx)
        std::cout<<pin[pdx]<<": ("<<fresult1D[pdx]<<")"<<std::endl;
  } 
  void SDumpSamplesM1D(PinML &pin, FloatM1D const &fresult1D) {

      for (int pdx(0); pdx < fresult1D.GetSize(); ++pdx)
        std::cout<<pin[pdx]<<": ("<<fresult1D[pdx]<<")"<<std::endl;
  }

  void DumpSamplesM2D(FloatM2D const &fresult2D) {
    if (isDebug() > 1)
      for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
        std::cout<<"pin"<<std::setw(2)<<pdx+1<<": ";
        for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
          std::cout<<"("<<fresult2D[pdx][idx]<<")";
        std::cout<<std::endl;
      }
  }
  void DumpSamplesM2D(PinML &pin, FloatM2D const &fresult2D) {
    if (isDebug() > 1) {
        for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
          std::cout<<pin[pdx] <<": ";
          for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
            std::cout<<"("<<fresult2D[pdx][idx]<<")";
          std::cout<<std::endl;
        }
    }
  }

  void DumpCapture(FloatM2D const &fresult2D, FloatM2D const &fresult2Dexp) {
    if (isDebug() > 1)
      for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
        std::cout<<"pin"<<pdx+1<<std::endl;
        for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
          std::cout<<" "<<idx<<":"<<fresult2D[pdx][idx]<<" vs exp "<<fresult2Dexp[pdx][idx]<<std::endl;
      }
  } 
}
////////////////////////////////////////////////////////////////////////////////
//
string resourceName(PinM pin, SITE siteNo)
{
    return (const char*) UTL_GetInternalPinML(pin).GetPinRec(siteNo, 0).GetResourceName();
}

  unsigned int convertDouble2Int(double fval, double rangeLsb) {
    return static_cast<unsigned int>(static_cast<int>(fval / rangeLsb + 0.5));
  }
  double convertInt2Double(int ival, double rangeLsb) {
    return (ival * rangeLsb);
  }

////////////////////////////////////////////////////////////////////////////////
//
void dprintf(const char* format, ...)
{
    {
        va_list arglist;
        va_start(arglist, format);
        vprintf(format, arglist);
        va_end(arglist);
    }
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

#define dout  if (verboseLevel()>=1) cout
#define derr  if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": error: "
#define dinfo if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ <<": info: "
#define dwarn if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": warning: "

////////////////////////////////////////////////////////////////////////////////
//
uint32_t pinColumnWidthMax(PinML pins)
{
    uint32_t szMax = 4;
    uint32_t sz;
    uint32_t numPins = pins.GetNumPins();
    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
    {
        sz = strlen((const char*) pins[pinNo].GetName());
        szMax = max(szMax, sz);
    }
    return szMax + 1;
}

////////////////////////////////////////////////////////////////////////////////
//
uint32_t resourceColumnWidthMax(PinML pins, Sites sites = LoadedSites)
{
    uint32_t szMax = 9;
    uint32_t numPins = pins.GetNumPins();
    for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {

            uint32_t sz = (uint32_t) resourceName(pins[pinNo], siteNo).size();
            szMax = max(szMax, sz);
        }
    }
    return szMax + 1;
}

////////////////////////////////////////////////////////////////////////////////
//
uint32_t enumColumnWidthMax(BasicEnumM1D var)
{
    uint32_t item = 0;
    uint32_t szMax = 9;
    uint32_t sz;
    uint32_t numPins = var.GetSize();

    for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            sz = strlen(strstr(var[pinNo][siteNo].GetText(), "::") + 2);
            szMax = max(szMax, sz);
        }
    }

    return szMax + 1;
}


////////////////////////////////////////////////////////////////////////////////
//
void displayPins(PinML pinML, Sites sites = LoadedSites, bool nullPins = false, int fmt = DISPLAY_FORMAT_DEFAULT)
{
    uint32_t pinColumnWidth = pinColumnWidthMax(pinML);
    uint32_t resourceColumnWidth = resourceColumnWidthMax(pinML, sites);
    const char *format = "   %-*s";

    if (fmt == DISPLAY_FORMAT_COMMA_SEPARATED) format = "   %-*s,";

    dprintf(format, pinColumnWidth, "Pin");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        stringstream s;
        s << "SITE_" << siteNo;
        dprintf(format, resourceColumnWidth, s.str().c_str());
    }

    dprintf("\n");
    dprintf(format, pinColumnWidth, "---");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        dprintf(format, resourceColumnWidth, "-------");
    }
    dprintf("\n");

    uint32_t numPins = pinML.GetNumPins();

    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
    {
        stringstream s;
        PinM pinM = pinML[pinNo];
        utl_IPinML iPinM = UTL_GetInternalPinML(pinM);

        if (!nullPins && iPinM.GetPinRec(*sites.Begin(), 0).Valid())
        {
            s << pinM.GetName();

            dprintf(format, pinColumnWidth, s.str().c_str());

            for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;

                const utl_PinSRec& pinSrec = iPinM.GetPinRec(siteNo, 0);

                if (pinSrec.Valid()) dprintf(format, resourceColumnWidth, (const char*) pinSrec.GetResourceName());
                else dprintf(format, resourceColumnWidth, "null");
            }
            dprintf("\n");
        }
    }
    dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
//
void displayPins(PinML pins, int fmt)
{
    displayPins(pins, LoadedSites, false, fmt);
}


////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it selects appropriate adapter board, checks if appropriate load board installed, and prints some useful information
// Depending on auto selection of adapter board and loadboad presence some of test may be skipped
TEST(Init)
{
    static int loopNo = 1;

    dprintf("###################### Loop %3d ################################\n", loopNo);

    if (loopNo == 1)
    {
        time_t tm = time(NULL);
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);

        printf("\n");
        printf("Date          = %s", asctime(localtime(&tm)));
        printf("Build         = %s\n", getenv("TARGET_NAME"));
        printf("System        = %s %s\n", uts.sysname, uts.release);
        printf("Host          = %s\n", hostName);
        printf("User          = %s\n", userName);

        StringS adapterBoardName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << endl;

        cout << "Adapter Board = \"" << adapterBoardName << "\"" << endl;
        displayPins(adapterBoardPins, DISPLAY_FORMAT_COMMA_SEPARATED);
        cout << endl;

        const char* falseTrue[] = { "false", "true" };
        printf("Simulator      = %s\n", falseTrue[isSim()]);
        printf("\n");

    }    
    loopNo++;
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(StartMeasureSample)
{
//    PrintTestName();
    PinML leakPin1("pgLeak1");
    PinML leakPin2("pgLeak2");
    PinML leakPin4("pgLeak4");
    PinML leakPin8("pgLeak8");
    PinML leakPin16("pgLeak16");
    PinML leakPin20("pgLeak20");
    PinML contPin1("pgCont1");
    PinML contPin2("pgCont2");
    PinML contPin4("pgCont4");
    PinML contPin8("pgCont8");
    PinML contPin16("pgCont16");
    PinML contPin20("pgCont20");
    
    Sites savedSites = ActiveSites;    
    UTL::ArrayOfPinML leakPinMLArray(6);
    UTL::ArrayOfPinML contPinMLArray(6);
 
    leakPinMLArray[0] = leakPin1;
    leakPinMLArray[1] = leakPin2;
    leakPinMLArray[2] = leakPin4;
    leakPinMLArray[3] = leakPin8;
    leakPinMLArray[4] = leakPin16;
    leakPinMLArray[5] = leakPin20;
    contPinMLArray[0] = contPin1;
    contPinMLArray[1] = contPin2;
    contPinMLArray[2] = contPin4;
    contPinMLArray[3] = contPin8;
    contPinMLArray[4] = contPin16;
    contPinMLArray[5] = contPin20; 
    PinML pgAll("pgAll");
    VI.Connect(pgAll, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceV(pgAll, 0.0);
    VI.Disconnect(pgAll, VI_TO_DUT);
    double contForce = 5.0;
    double leakForce = 2.0;
    utl_IPinML ipgAll(UTL_GetInternalPinML(pgAll));
    ipgAll.DisableInvalidPins();
    LTXC::Cosmos::BitMask useDefaultsSave[2];   // max 2 brd;
    int brdCnt = 0;
    for (LTXC::Core::SegmentRsrcIter segItr(ipgAll.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
    {
        LTXC::PD::PDCalData &calData(LTXC::PD::PDCalData::reference(segItr.getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        useDefaultsSave[brdCnt++] = calData.useDefaults;
        calData.useDefaults = (1 << LTXC::PD::PDCalData::PPMU_MV);
    }
    
    vector<int>  numSamples = {1, 10, 128, 256, 512, 1024, 10000}; //, 100000};
    double finterval = 10e-6;
    
    for (vector<int>::iterator isamples = numSamples.begin(); isamples != numSamples.end(); ++isamples)
    {
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d\n", *isamples);
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");              
        for (int pinLoop = 0; pinLoop < 6; ++pinLoop)
        {
            PinML pins = contPinMLArray[pinLoop] + leakPinMLArray[pinLoop];
            int numPins = pins.GetNumPins();
            Sites sites;
            printf("%20d,", numPins);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.SetSource(pgAll,  VI_SOURCE_LOAD_CONTINUITY);
                VI.ForceV(pgAll, contForce);

                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 10.0, *isamples, finterval);
                VI.Wait(pins);
                UnsignedM1D count(numPins, *isamples);
                VI.ReadMeasureCount(pins, count, *isamples);
                if (!isSim()) CHECK_EQUAL(count, *isamples);
    
                // Modify the capture memory
                FloatM2D results;
                FloatM2D newSimResults(numPins, *isamples, 0.0); 
                
                utl_IPinML ipins(UTL_GetInternalPinML(pins));
                ipins.DisableInvalidPins();
                LTXC::Cosmos::ArrayOfInt dataArr;
                dataArr.resize(*isamples * 320);
                double startVal = 0.0;
                unsigned hwRawSize(*isamples * 320);
                LTXC::Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);
                int numBrd = 0;
                LTXC::Core::HWContext hwc;
                LTXC::Core::Register &reg(hwc.getRegister());
                for (LTXC::Core::SegmentRsrcIter segItr(ipins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
                {
                    utl_IPinML segPins(ipins);
                    segPins.FilterToTesterBusRsrc(*segItr);
                    // fil up the datal                
                    for (utl_IPinMLIter pinIter = segPins.Begin(); !pinIter.End(); ++pinIter)
                    {
                        int pi = pinIter->GetBoardChannel();
                        int piIdx = pinIter->GetPinIndex();
                        for (int samp = 0; samp < *isamples; ++samp) { 
                            double mydat = (rand() % 10 )- 5; //Gives a number between -5 and 5
                            rawData[pi*(*isamples) + samp] = convertDouble2Int(mydat, MEASURE_SAMPLE_LSB);
                            newSimResults[pinIter->GetSite()][piIdx][samp] = mydat;
                        }  
                    }                

                    if (isDebug()) {
                        for (utl_IPinMLIter pinIter = segPins.Begin(); !pinIter.End(); ++pinIter)
                        {
                            int pi = pinIter->GetBoardChannel();
                            int piIdx = pinIter->GetPinIndex();
                            int rsrcRelId(pinIter->GetTesterBusResourceItem().getInstrRelativeId());
                            cout << "piIdx = " << piIdx << " pi = " << pi << " relId  = " << rsrcRelId << " (";
                            for (int samp = 0; samp < *isamples; ++samp) {
                                cout << convertInt2Double(newSimResults[pinIter->GetSite()][piIdx][samp], MEASURE_SAMPLE_LSB) << ", ";
                            }
                            cout << ")" << endl;                        
                        }                
                    }
                    for (LTXC::Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // go through all resources of this segment
                    {
                         reg.setResource(*rItr);
                         reg.write(LTXC::PHX_PD1::SEG1::PDIG::DDRDAT_P, MEASURE_SAMPLES_MAX * rItr.getInstrRelativeId());
                         int chan = rItr.getInstrRelativeId();
                         LTXC::Cosmos::ArrayOfInt chanData(&rawData[*isamples * chan], *isamples, false);
                         reg.dmaWrite(LTXC::PHX_PD1::SEG1::PDIG::DDRDAT, chanData);
                    }
                }

                double time = 0;
                int maxLoops = 32;
    
                TIME.WaitForAllDelays();
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
                    VI.ReadMeasureSamples(pins, results, newSimResults);
                    time += TIME.StopTimer();
                    CHECK_CLOSE(newSimResults, results, 0.25);
                    DumpSamplesM2D(pins, newSimResults);
                    DumpSamplesM2D(pins, results);                    
                }                                
                VI.Disconnect(pins, VI_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
    }
    printf("\n\n\n");           
    
    RunTime.SetActiveSites(savedSites);
    VI.ForceV(pgAll, 0.0);
    VI.Disconnect(pgAll, VI_TO_DUT);
    brdCnt = 0;
    for (LTXC::Core::SegmentRsrcIter segItr(ipgAll.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
    {
        LTXC::PD::PDCalData &calData(LTXC::PD::PDCalData::reference(segItr.getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        calData.useDefaults = useDefaultsSave[brdCnt++];
    }
    
}


TEST(StartMeasurementAverage)
{
//    PrintTestName();

    PinML leakPin1("pgLeak1");
    PinML leakPin2("pgLeak2");
    PinML leakPin4("pgLeak4");
    PinML leakPin8("pgLeak8");
    PinML leakPin16("pgLeak16");
    PinML leakPin20("pgLeak20");
    PinML contPin1("pgCont1");
    PinML contPin2("pgCont2");
    PinML contPin4("pgCont4");
    PinML contPin8("pgCont8");
    PinML contPin16("pgCont16");
    PinML contPin20("pgCont20");
    
    UTL::ArrayOfPinML leakPinMLArray(6);
    UTL::ArrayOfPinML contPinMLArray(6);
 
    leakPinMLArray[0] = leakPin1;
    leakPinMLArray[1] = leakPin2;
    leakPinMLArray[2] = leakPin4;
    leakPinMLArray[3] = leakPin8;
    leakPinMLArray[4] = leakPin16;
    leakPinMLArray[5] = leakPin20;
    contPinMLArray[0] = contPin1;
    contPinMLArray[1] = contPin2;
    contPinMLArray[2] = contPin4;
    contPinMLArray[3] = contPin8;
    contPinMLArray[4] = contPin16;
    contPinMLArray[5] = contPin20; 

    Sites savedSites = ActiveSites;
    PinML pgAll("pgAll");
    double contForce = 7.0;
    
    vector<int>  numSamples = {256, 512, 2048, 5000};   
    double finterval = 10e-6;
    LTXC::Cosmos::BitMask useDefaultsSave[2];   // max 2 brd;
    int brdCnt = 0;
    utl_IPinML ipgAll(UTL_GetInternalPinML(pgAll));
    ipgAll.DisableInvalidPins();
 
    for (LTXC::Core::SegmentRsrcIter segItr(ipgAll.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
    {
        LTXC::PD::PDCalData &calData(LTXC::PD::PDCalData::reference(segItr.getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        useDefaultsSave[brdCnt++] = calData.useDefaults;
        calData.useDefaults = (1 << LTXC::PD::PDCalData::PPMU_MV);
    }

    // Test ForceVMeasureV then override the sample memory and readback average
    for (vector<int>::iterator isamples = numSamples.begin(); isamples != numSamples.end(); ++isamples)
    {
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d\n", *isamples);
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");              
        for (int pinLoop = 0; pinLoop < 6; ++pinLoop)
        {
            PinML pins = contPinMLArray[pinLoop] + leakPinMLArray[pinLoop];
            int numPins = pins.GetNumPins();
            Sites sites;
            printf("%20d,", numPins);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.SetSource(pgAll,  VI_SOURCE_LOAD_CONTINUITY);
                VI.ForceV(pgAll, contForce);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);               
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 10.0, (*isamples), finterval);
                VI.Wait(pins);
                
                FloatM1D results;
                FloatM1D newSimResults(pins.GetNumPins(), 0.0); 
                // Modify the capture memory
                utl_IPinML ipins(UTL_GetInternalPinML(pins));
                ipins.DisableInvalidPins();
                LTXC::Cosmos::ArrayOfInt dataArr;
                dataArr.resize((*isamples) * 320);
                double startVal = 0.0;
                unsigned hwRawSize((*isamples) * 320);
                LTXC::Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);
                UnsignedM1D accumM1D(pins.GetNumPins(), 0);
                // Override the DDRDAT memory values 
                for (LTXC::Core::SegmentRsrcIter segItr(ipins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
                {
                    utl_IPinML segPins(ipins);
                    segPins.FilterToTesterBusRsrc(*segItr);
                    // fil up the datal                
                    for (utl_IPinMLIter pinIter = segPins.Begin(); !pinIter.End(); ++pinIter)
                    {
                        int pi = pinIter->GetBoardChannel();
                        int piIdx = pinIter->GetPinIndex();
                        unsigned int accum = 0;
                        for (int samp = 0; samp < (*isamples); ++samp) {
                            double mydat = (rand() % 10 )- 5; //Gives a number between -5 and 5
                            rawData[pi*(*isamples) + samp] = convertDouble2Int(mydat, MEASURE_SAMPLE_LSB);
                            accum += convertDouble2Int(mydat, MEASURE_SAMPLE_LSB);
                        }
                        newSimResults[pinIter->GetSite()][piIdx] = convertInt2Double(accum, MEASURE_SAMPLE_LSB)/(*isamples);
                    }
                                
                    if (isDebug())
                        for (utl_IPinMLIter pinIter = segPins.Begin(); !pinIter.End(); ++pinIter)
                        {
                            int pi = pinIter->GetBoardChannel();
                            int piIdx = pinIter->GetPinIndex();
                            cout << "piIdx = " << piIdx << " pi = " << pi << " (";
                            for (int samp = 0; samp < (*isamples); ++samp) {
                                cout << convertInt2Double(rawData[pi*(*isamples) + samp], MEASURE_SAMPLE_LSB) << ", ";
                            }
                            cout << ")" << endl;                        
                        }
                    
                    LTXC::Core::HWContext hwc;
                    LTXC::Core::Register &reg(hwc.getRegister());
                    for (LTXC::Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // go through all resources of this segment
                    {
                         reg.setResource(*rItr);
                         reg.write(LTXC::PHX_PD1::SEG1::PDIG::DDRDAT_P, MEASURE_SAMPLES_MAX * rItr.getInstrRelativeId());
                         LTXC::Cosmos::ArrayOfInt chanData(&rawData[(*isamples) * rItr.getInstrRelativeId()], (*isamples), false);
                         reg.dmaWrite(LTXC::PHX_PD1::SEG1::PDIG::DDRDAT, chanData);
                    }
                }
   
                double time = 0;
                int maxLoops = 32;
        
                TIME.WaitForAllDelays();
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
                    VI.ReadMeasureAverage(pins, results, newSimResults);
                    time += TIME.StopTimer();
                    CHECK_CLOSE(newSimResults, results, 0.25);
                    DumpSamplesM1D(pins, results);
                    DumpSamplesM1D(pins, newSimResults);                    
                }                                
                printf("%20g,", time / maxLoops * 1e3);
                VI.Disconnect(pins, VI_TO_DUT);
            }
            printf("\n");
        }
    }
    printf("\n\n\n");     
    RunTime.SetActiveSites(savedSites);
    VI.ForceV(pgAll, 0.0);
    VI.Disconnect(pgAll, VI_TO_DUT);
    brdCnt = 0;
    for (LTXC::Core::SegmentRsrcIter segItr(ipgAll.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
    {
        LTXC::PD::PDCalData &calData(LTXC::PD::PDCalData::reference(segItr.getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));
        calData.useDefaults = useDefaultsSave[brdCnt++];
    }
    
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(StartMeasureSampleHaftChans)
{
//    PrintTestName();
    PinML contPin1("pgCont1");
    PinML contPin2("pgCont2");
    PinML contPin4("pgCont4");
    PinML contPin8("pgCont8");
    PinML contPin16("pgCont16");
    PinML contPin20("pgCont20");
    
    Sites savedSites = ActiveSites;    
    UTL::ArrayOfPinML contPinMLArray(6);
    contPinMLArray[0] = contPin1;
    contPinMLArray[1] = contPin2;
    contPinMLArray[2] = contPin4;
    contPinMLArray[3] = contPin8;
    contPinMLArray[4] = contPin16;
    contPinMLArray[5] = contPin20; 
    PinML pgAll("pgAll");
    VI.Connect(pgAll, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceV(pgAll, 0.0);
    VI.Disconnect(pgAll, VI_TO_DUT);
    double contForce = 5.0;
        
    vector<int>  numSamples = {1, 10, 128, 256, 512, 1024, 10000}; //, 100000};
    double finterval = 10e-6;
    
    for (vector<int>::iterator isamples = numSamples.begin(); isamples != numSamples.end(); ++isamples)
    {
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d\n", *isamples);
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");              
        for (int pinLoop = 0; pinLoop < 6; ++pinLoop)
        {
            PinML pins = contPinMLArray[pinLoop];
            int numPins = pins.GetNumPins();
            Sites sites;
            printf("%20d,", numPins);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.SetSource(pgAll,  VI_SOURCE_LOAD_CONTINUITY);
                contForce = (rand() % 10 )- 5; 
                VI.ForceV(pgAll, contForce);
                FloatM2D results;
                FloatM2D newSimResults(numPins, *isamples, contForce); 
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                VI.SetMeasureDelay(pins, 10e-6, PD_MEASURE_MIN_DELAY_MIN);  
                VI.SetMeasureSamples(pins, *isamples);              
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                VI.Wait(pins);
                UnsignedM1D count(numPins, *isamples);
                VI.ReadMeasureCount(pins, count, *isamples);
                if (!isSim()) CHECK_EQUAL(count, *isamples);
                double time = 0;
                int maxLoops = 32;
    
                TIME.WaitForAllDelays();
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
                    VI.ReadMeasureSamples(pins, results, newSimResults);
                    time += TIME.StopTimer();
                    CHECK_CLOSE(newSimResults, results, 0.25);
                    DumpSamplesM2D(pins, newSimResults);
                    DumpSamplesM2D(pins, results);                    
                }                                
                VI.Disconnect(pins, VI_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
    }
    printf("\n\n\n");           
    
    RunTime.SetActiveSites(savedSites);
    VI.ForceV(pgAll, 0.0);
    VI.Disconnect(pgAll, VI_TO_DUT);
}



TEST(StartMeasurementAverageHalfChans)
{
//    PrintTestName();

    PinML contPin1("pgCont1");
    PinML contPin2("pgCont2");
    PinML contPin4("pgCont4");
    PinML contPin8("pgCont8");
    PinML contPin16("pgCont16");
    PinML contPin20("pgCont20");
    
    UTL::ArrayOfPinML contPinMLArray(6);
 
    contPinMLArray[0] = contPin1;
    contPinMLArray[1] = contPin2;
    contPinMLArray[2] = contPin4;
    contPinMLArray[3] = contPin8;
    contPinMLArray[4] = contPin16;
    contPinMLArray[5] = contPin20; 

    Sites savedSites = ActiveSites;
    PinML pgAll("pgAll");
    double contForce = 7.0;
    
    vector<int>  numSamples = {256, 512, 2048, 5000};   
    double finterval = 10e-6;
    // Test ForceVMeasureV then override the sample memory and readback average
    for (vector<int>::iterator isamples = numSamples.begin(); isamples != numSamples.end(); ++isamples)
    {
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d\n", *isamples);
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");              
        for (int pinLoop = 0; pinLoop < 6; ++pinLoop)
        {
            PinML pins = contPinMLArray[pinLoop];
            int numPins = pins.GetNumPins();
            Sites sites;
            printf("%20d,", numPins);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                contForce = (rand() % 10 )- 5; 
                VI.ForceV(pgAll, contForce);
                FloatM1D results;
                FloatM1D newSimResults(numPins, contForce); 
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                VI.SetMeasureDelay(pins, 10e-6, PD_MEASURE_MIN_DELAY_MIN);  
                VI.SetMeasureSamples(pins, *isamples);              
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.Wait(pins);
                UnsignedM1D count(numPins, *isamples);
                VI.ReadMeasureCount(pins, count, *isamples);
                if (!isSim()) CHECK_EQUAL(count, *isamples);
                double time = 0;
                int maxLoops = 32;
        
                TIME.WaitForAllDelays();
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
                    VI.ReadMeasureAverage(pins, results, newSimResults);
                    time += TIME.StopTimer();
                    CHECK_CLOSE(newSimResults, results, 0.25);
                    DumpSamplesM1D(pins, results);
                    DumpSamplesM1D(pins, newSimResults);                    
                }                                
                printf("%20g,", time / maxLoops * 1e3);
                VI.Disconnect(pins, VI_TO_DUT);
            }
            printf("\n");
        }
    }
    printf("\n\n\n");     
    RunTime.SetActiveSites(savedSites);
    VI.ForceV(pgAll, 0.0);
    VI.Disconnect(pgAll, VI_TO_DUT);
}

