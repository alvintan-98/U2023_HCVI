#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif



#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>

#include "config/phx_gx1/GX1Globals.h"

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "StopWatch.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"
////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace PHX_GX1;
using namespace SEG1;
using namespace STG;
using namespace Cosmos;
using namespace std;

StopWatch timer;
double StopWatch::m_value = 2804.23;

#define  LOCAL static

typedef vector<uint32_t> NumSites;
NumSites numSites;

////////////////////////////////////////////////////////////////////////////////
LOCAL uint32_t setNumActiveSites(uint32_t numSites)
{
    uint32_t numLoadedSites = LoadedSites.GetNumSites();
    uint32_t numActiveSites = min(numSites, numLoadedSites);
    bool result = numActiveSites > 0 && numSites <= numLoadedSites;

    if (result)
    {
        Sites sites;
        SiteIter it = LoadedSites.Begin();

        while (sites.GetNumSites() < numActiveSites)
        {

            SITE site = *it;
            sites += site;
            ++it;
        }

        RunTime.SetActiveSites(sites);
    }

    return result;
}

static uint32_t getNumPins(const PinML& pinML);

////////////////////////////////////////////////////////////////////////////////
PinML makePinML(PinML allPins, int numPins = 256)
{

    PinML vaidPins;

    for (uint32_t pinNo = 0; pinNo < allPins.GetNumPins(); pinNo++)
    {
        PinML pin = allPins[pinNo];

        if (!pin.GetBasicTypes().AnyEqual(PINTYPE_NULL_PIN))
        {
            if (numPins-- > 0)
                vaidPins += pin;
        }
    }
    return vaidPins;
}


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
typedef string TestName;
typedef uint32_t NumOfSites;
typedef uint32_t NumOfSamples;
typedef uint32_t NumOfPins;

//------------------------------------------------------------------------------
struct Stat
{
    vector<double> rawTime;
    double callRate;
    double callTime;
    double tranferRate;
};

//------------------------------------------------------------------------------
struct Stats: public map<TestName, map<NumOfSamples, map<NumOfPins, map<NumOfSites, Stat> > > >
{
    void dumpFull()
    {

        printf("\n");
        printf("============================================================================================================================================================================================\n");

        StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
        printf("Build         %24s\n", "No info");
        printf("Adapter Board %24s\n", (const char*) ActiveAdapterName);
        printf("Sites         %24d\n", LoadedSites.GetNumSites());
        printf("Input  Pins   %24d\n", getNumPins(PinML("InPins")));
        printf("Output Pins   %24d\n", getNumPins(PinML("OutPins")));
        printf("Total Pins    %24d\n", getNumPins(PinML("AllPins")));
        printf("Ticks per us  %24g\n", StopWatch::m_value);
        printf("\n");

        printf("============================================================================================================================================================================================\n");
        printf("%24s%12s%12s%12s%5s%12s%12s%16s%3s%8s%8s%8s%12s%12s%12s%12s\n", "Test Name", "Sites", "Channels", "   Words", "|", "Call Rate", "Time", "Transfer Rate", "|", "Loops", "d min", "d max", "min", "min*", "max*", "max");
        //      printf("%24s%12s%12s%12s%5s%12s%12s%16s%3s%8s%8s%8s%12s%12s%12s%12s\n",  "---------", "-----","--------",  "-------", "|", "---------", "---------", "-------------", "|", "-----", "-----", "-----", "---", "----", "----", "---");

        for (iterator testIt = begin(); testIt != end(); testIt++)
        {
            string testName = testIt->first;
//            printf("%24s%12s%12s%12s%5s%12s%12s%16s%3s%8s%8s%8s%12s%12s%12s%12s\n", "---------", "-----", "----", "-------", "|", "---------", "---------", "-------------", "|", "-----", "-----", "-----", "---", "----", "----", "---");
            printf("%24s%12s%12s%12s%5s%12s%12s%16s%3s%8s%8s%8s%12s%12s%12s%12s\n", "---------", "-----", "--------", "-------", "|", "---------", "---------", "-------------", "|", "-----", "-----", "-----", "---", "----", "----", "---");

            for (map<NumOfSamples, map<NumOfPins, map<NumOfSites, Stat> > >::iterator samplesIt = testIt->second.begin(); samplesIt != testIt->second.end(); samplesIt++)
            {
                uint32_t numSamples = samplesIt->first;

                for (map<NumOfPins, map<NumOfSites, Stat> >::iterator pinsIt = samplesIt->second.begin(); pinsIt != samplesIt->second.end(); pinsIt++)
                {
                    uint32_t numPins = pinsIt->first;

                    for (map<NumOfSites, Stat>::iterator siteIt = pinsIt->second.begin(); siteIt != pinsIt->second.end(); siteIt++)
                    {
                        uint32_t numSites = siteIt->first;
                        Stat& stat = siteIt->second;

                        printf("%24s", testName.c_str());
                        if (numSites)
                            printf("%12d", numSites);
                        else
                            printf("%12s", " ");
                        if (numPins)
                            printf("%12d", numPins * numSites);
                        else
                            printf("%12s", " ");
                        if (numSamples)
                            printf("%12d", numSamples);
                        else
                            printf("%12s", " ");

                        sort(stat.rawTime.begin(), stat.rawTime.end());
                        double time = 0;
                        uint32_t numLoops = stat.rawTime.size();

                        uint32_t begin = numLoops * 4 / 16;
                        uint32_t end = numLoops * 12 / 16;
                        if (end != begin)
                        {
                            numLoops = (end - begin);
                        }
                        else
                        {
                            end = numLoops;
                            begin = 0;
                        }

                        for (uint32_t loopNo = begin; loopNo < end; loopNo++)
                        {
                            time += stat.rawTime[loopNo];
                        }

                        printf("%5s", "|");

                        stat.callRate = numLoops / time;
                        stat.callTime = time / numLoops;
                        stat.tranferRate = stat.callRate * numSamples * numSites * numPins;

                        printf("%12.1f", stat.callRate);
                        printf("%12.6f", stat.callTime);

                        if (stat.tranferRate)
                            printf("%16.1f", stat.tranferRate);
                        else
                            printf("%16s", " ");

                        printf("%3s", "|");
                        printf("%8d", end - begin);
                        printf("%8d", begin - 0);
                        printf("%8zd", stat.rawTime.size() - end);

                        printf("%12.5f", stat.rawTime[0]);
                        printf("%12.5f", stat.rawTime[begin]);
                        printf("%12.5f", stat.rawTime[end]);
                        printf("%12.5f", stat.rawTime[stat.rawTime.size() - 1]);
                        printf("\n");
                    }
                    if (numSamples) printf("\n");
                }
            }
        }
        printf("============================================================================================================================================================================================\n");
    }

    //---------------------------------------------------------------------------
    void dumpCsv1()
    {

        printf("============================================================================================================================================================================================\n");
        printf("\n");

        for (iterator testIt = begin(); testIt != end(); testIt++)
        {
            string testName = testIt->first;
            printf("%s\n", testName.c_str());

            printf("%10s,%12s,%14s,%12s,%16s\n", "Sites", "Num Pins", "Num Channels", "Num Words", "Time (ms)");
            printf("%10s,%12s,%14s,%12s,%16s\n", "-----", "--------", "------------", "---------", "---------");

            for (map<NumOfSamples, map<NumOfPins, map<NumOfSites, Stat> > >::iterator samplesIt = testIt->second.begin(); samplesIt != testIt->second.end(); samplesIt++)
            {
                uint32_t numSamples = samplesIt->first;

                for (map<NumOfPins, map<NumOfSites, Stat> >::iterator pinsIt = samplesIt->second.begin(); pinsIt != samplesIt->second.end(); pinsIt++)
                {
                    uint32_t numPins = pinsIt->first;

                    for (map<NumOfSites, Stat>::iterator siteIt = pinsIt->second.begin(); siteIt != pinsIt->second.end(); siteIt++)
                    {
                        uint32_t numSites = siteIt->first;
                        Stat& stat = siteIt->second;

                        if (numSites)
                            printf("%10d,", numSites);
                        else
                            printf("%10s,", " ");

                        if (numPins)
                            printf("%12d,", numPins);
                        else
                            printf("%12s,", " ");

                        if (numPins && numPins)
                            printf("%14d,", numPins * numSites);
                        else
                            printf("%14s,", " ");

                        if (numSamples)
                            printf("%12d,", numSamples);
                        else
                            printf("%12s,", " ");

                        sort(stat.rawTime.begin(), stat.rawTime.end());
                        double time = 0;
                        uint32_t numLoops = stat.rawTime.size();

                        uint32_t begin = 0;
                        uint32_t end = numLoops;

                        if (numLoops > 8)
                        {
                            begin = numLoops * 4 / 16;
                            end = numLoops * 12 / 16;
                            numLoops = (end - begin);
                        }

                        for (uint32_t loopNo = begin; loopNo < end; loopNo++)
                        {
                            time += stat.rawTime[loopNo];
                        }

                        stat.callRate = numLoops / time;
                        stat.callTime = time / numLoops;
                        stat.tranferRate = stat.callRate * numSamples * numSites * numPins;

//                        printf("%12.1f,", stat.callRate);
                        printf("%16.6f,", stat.callTime * 1000);

//                        if (stat.tranferRate)
//                            printf("%16.1e,", stat.tranferRate);
//                        else
//                            printf("%16s,", " ");
//
//                        printf("%8d", end - begin);
//                        printf("%8d", begin - 0);
//                        printf("%8d", stat.rawTime.size() - end);
//
//                        printf("%12.5f", stat.rawTime[0]);
//                        printf("%12.5f", stat.rawTime[begin]);
//                        printf("%12.5f", stat.rawTime[end]);
//                        printf("%12.5f", stat.rawTime[stat.rawTime.size() - 1]);
                        printf("\n");
                    }
                    if (numSamples) printf("\n");
                }
            }
        }
        printf("============================================================================================================================================================================================\n");
    }
    //---------------------------------------------------------------------------
    void dumpCsv(int format = 4)
    {

        printf("============================================================================================================================================================================================\n");

        for (iterator testIt = begin(); testIt != end(); testIt++)
        {
            string testName = testIt->first;

            set<uint32_t> numSitesSet;
            set<uint32_t> numPinsSet;
            set<uint32_t> numSamplesSet;

            for (map<NumOfSamples, map<NumOfPins, map<NumOfSites, Stat> > >::iterator samplesIt = testIt->second.begin(); samplesIt != testIt->second.end(); samplesIt++)
            {
                uint32_t numSamples = samplesIt->first;

                //if (numSamples)
                {
                    numSamplesSet.insert(numSamples);
                }

                for (map<NumOfPins, map<NumOfSites, Stat> >::iterator pinsIt = samplesIt->second.begin(); pinsIt != samplesIt->second.end(); pinsIt++)
                {
                    uint32_t numPins = pinsIt->first;
                    //if (numPins)
                    {
                        numPinsSet.insert(numPins);
                    }

                    for (map<NumOfSites, Stat>::iterator siteIt = pinsIt->second.begin(); siteIt != pinsIt->second.end(); siteIt++)
                    {
                        uint32_t numSites = siteIt->first;

                        // if (numSites)
                        {
                            numSitesSet.insert(numSites);
                        }

                        Stat& stat = siteIt->second;

                        sort(stat.rawTime.begin(), stat.rawTime.end());

                        double time = 0;
                        uint32_t numLoops = stat.rawTime.size();

                        uint32_t begin = 0;
                        uint32_t end = numLoops;

                        if (numLoops > 8)
                        {
                            begin = numLoops * 4 / 16;
                            end = numLoops * 12 / 16;
                            numLoops = (end - begin);
                        }

                        for (uint32_t loopNo = begin; loopNo < end; loopNo++)
                        {
                            time += stat.rawTime[loopNo];
                        }
                        stat.callRate = numLoops / time;
                        stat.callTime = time / numLoops;
                        stat.tranferRate = stat.callRate * numSamples * numSites * numPins;
                    }
                }
            }

            uint32_t numSamples = *numSamplesSet.begin();

            switch (format)
            {
                case 1:

                    printf("%s\n", testName.c_str());

                    ////////////////////////////////////////////////////////////
                    printf("%8s,", "Sites");

                    if (numSamples)
                        printf("%8s,", "");

                    for (set<uint32_t>::iterator it = numSitesSet.begin(); it != numSitesSet.end(); it++)
                    {
                        uint32_t numSites = *it;
                        if (numSites) printf("%8d,", numSites);
                    }

                    printf("\n");

                    printf("%8s,", "Pins");
                    if (numSamples) printf("%8s,", "Words");
                    printf("%8s,", "Time");
                    printf("\n");

                    for (set<uint32_t>::iterator it = numSamplesSet.begin(); it != numSamplesSet.end(); it++)
                    {
                        numSamples = *it;

                        for (set<uint32_t>::iterator it = numPinsSet.begin(); it != numPinsSet.end(); it++)
                        {
                            uint32_t numPins = *it;

                            printf("%8d,", numPins);
                            if (numSamples)
                                printf("%8d,", numSamples);

                            for (set<uint32_t>::iterator it = numSitesSet.begin(); it != numSitesSet.end(); it++)
                            {
                                uint32_t numSites = *it;
                                Stat& stat = (*this)[testName][numSamples][numPins][numSites];
                                printf("%8.4f,", stat.callTime * 1000);
                            }
                            printf("\n");
                        }

                    }

                    printf("\n");
                    ////////////////////////////////////////////////////////////

                break;

                case 2:

                    printf("%s\n", testName.c_str());

                    printf("%8s,%8s,",  "Pins", "");

                    for (set<uint32_t>::iterator it = numPinsSet.begin(); it != numPinsSet.end(); it++)
                    {
                        uint32_t numPins = *it;
                        if (numPins) printf("%8d,", numPins);
                    }

                    printf("\n");
                    printf("%8s,%8s,%8s\n", "Words", "Sites", "Time");

                    for (set<uint32_t>::iterator it = numSamplesSet.begin(); it != numSamplesSet.end(); it++)
                    {
                        numSamples = *it;
                        for (set<uint32_t>::iterator it = numSitesSet.begin(); it != numSitesSet.end(); it++)
                        {
                            uint32_t numSites = *it;

                            printf("%8d,%8d,", numSamples, numSites);
                            for (set<uint32_t>::iterator it = numPinsSet.begin(); it != numPinsSet.end(); it++)
                            {
                                uint32_t numPins = *it;
                                Stat& stat = (*this)[testName][numSamples][numPins][numSites];
                                printf("%8.4f,", stat.callTime * 1000);
                            }
                            printf("\n");
                        }

                    }
                    printf("\n");
                    ////////////////////////////////////////////////////////////

                break;

                case 3:

                    printf("%s\n", testName.c_str());
                    ////////////////////////////////////////////////////////////
                    if (numSamples)
                    {
                        printf("%8s,%8s,", "Words", "");
                        for (set<uint32_t>::iterator it = numSamplesSet.begin(); it != numSamplesSet.end(); it++)
                        {
                            numSamples = *it;

                            if (numSamples) printf("%8d,", numSamples);
                        }
                    }
                    printf("\n");
                    printf("%8s,%8s,%8s\n", "Pins", "Sites", "Time");


                    for (set<uint32_t>::iterator it = numSamplesSet.begin(); it != numSamplesSet.end(); it++)
                    {
                        numSamples = *it;

                        printf("%8d,", numSamples);
                    }
                    printf("\n");

                    for (set<uint32_t>::iterator it = numPinsSet.begin(); it != numPinsSet.end(); it++)
                    {
                        uint32_t numPins = *it;
                        for (set<uint32_t>::iterator it = numSitesSet.begin(); it != numSitesSet.end(); it++)
                        {
                            uint32_t numSites = *it;

                            printf("%8d,%8d,", numPins, numSites);
                            for (set<uint32_t>::iterator it = numSamplesSet.begin(); it != numSamplesSet.end(); it++)
                            {
                                uint32_t numSamples = *it;
                                Stat& stat = (*this)[testName][numSamples][numPins][numSites];
                                printf("%8.4f,", stat.callTime * 1000);
                            }
                            printf("\n");
                        }

                    }
                    printf("\n");
                    ////////////////////////////////////////////////////////////

                break;
                case 4:

                    printf("%s\n", testName.c_str());
                    ////////////////////////////////////////////////////////////
                    if (numSamples)
                    {
                        printf("%8s,%8s,%8s,", "Words", "", "");
                        for (set<uint32_t>::iterator it = numSamplesSet.begin(); it != numSamplesSet.end(); it++)
                        {
                            numSamples = *it;

                            if (numSamples) printf("%8d,", numSamples);
                        }
                    }
                    printf("\n");
                    printf("%8s,%8s,%8s,%8s\n", "Pins", "Sites", "Channels", "Time");

                    for (set<uint32_t>::iterator it = numPinsSet.begin(); it != numPinsSet.end(); it++)
                    {
                        uint32_t numPins = *it;
                        for (set<uint32_t>::iterator it = numSitesSet.begin(); it != numSitesSet.end(); it++)
                        {
                            uint32_t numSites = *it;

                            printf("%8d,%8d,%8d,", numPins, numSites, numPins * numSites);
                            for (set<uint32_t>::iterator it = numSamplesSet.begin(); it != numSamplesSet.end(); it++)
                            {
                                uint32_t numSamples = *it;
                                Stat& stat = (*this)[testName][numSamples][numPins][numSites];
                                printf("%8.4f,", stat.callTime * 1000);
                            }
                            printf("\n");
                        }

                    }
                    printf("\n");
                    ////////////////////////////////////////////////////////////

                break;

            }
        }
    }
} stats;

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "

////////////////////////////////////////////////////////////////////////////////
static std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

//------------------------------------------------------------------------------
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
static bool BoolVar(const char* name)
{
    bool result = false;
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_BOOL)
        {
            result = expr.GetBoolValue()[ActiveSites.Begin().GetValue()];
        }
    }
    return result;
}

//------------------------------------------------------------------------------
static int IntVar(const char* name)
{
    int result = 0;
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_INT)
        {
            result = expr.GetIntValue()[ActiveSites.Begin().GetValue()];
        }
    }
    return result;
}


////////////////////////////////////////////////////////////////////////////////
static void Breakpoint(const char* file, int line, const char* func, const char* label, bool failFlag)
{
    char msg[512];
    char any[512];
    char byFunc[512];
    char byLabel[512];

    snprintf(msg, 512, "Breakpoint \"%s\" at TEST(%s):%i", label, func, line);
    snprintf(any, 512, "%s", "Any");
    snprintf(byFunc, 512, "%s", label);
    snprintf(byLabel, 512, "TEST(%s)", func);

    RunTime.BreakpointActive(any);
    RunTime.BreakpointActive(byFunc);
    RunTime.BreakpointActive(byLabel);

    if (RunTime.BreakpointActive("OnFail") && failFlag)
    {
        cout << msg << endl;
        RunTime.Breakpoint("OnFail", msg);
    }
    else if (BoolS("CompaundBreakpoins"))
    {
        if (RunTime.BreakpointActive(byFunc) && RunTime.BreakpointActive(byLabel))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byLabel, msg);
        }
    }
    else
    {
        if (RunTime.BreakpointActive(any))
        {
            cout << msg << endl;
            RunTime.Breakpoint(any, msg);
        }
        if (RunTime.BreakpointActive(byFunc))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byFunc, msg);
        }

        if (RunTime.BreakpointActive(byLabel))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byLabel, msg);
        }
    }
}

//------------------------------------------------------------------------------
static void Breakpoint(const char* file, int line, const char* func, string label)
{
    Breakpoint(file, line, func, label.c_str());
}

//------------------------------------------------------------------------------
#define BREAKPOINT(name)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(),(name), 0)

////////////////////////////////////////////////////////////////////////////////
class EntryExitMessage
{
public:
    EntryExitMessage(string fileName, uint32_t lineNo, string testName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;

        if (BoolVar(mTestName.c_str()))
        {
            cout << "================================================================" << std::endl;
            cout << mFileName << ":" << mLineNo << " begin   " << mTestName << std::endl;
        }
        else
        {
        }
    }

    ~EntryExitMessage()
    {
        if (BoolVar(mTestName.c_str()))
        {
            cout << mFileName << ":" << mLineNo << " end     " << mTestName << std::endl;
            cout << std::endl;
        }
    }

private:
    string mFileName;
    uint32_t mLineNo;
    string mTestName;
};

#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)

////////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for GX1 instrument that supports pattern triggering
static utl_HWAttr& getHwAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}

static uint32_t getNumPins(const PinML& pinML)
{

    uint32_t numValidPins = 0;

    uint32_t numPins = pinML.GetNumPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pinML);

    iPins.SetFilter(getHwAttr());
    //iPins.DisableInvalidPins();

    SiteIter siteIter = ActiveSites.Begin();
    SITE siteNo = siteIter.GetValue();

    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
    {
        const utl_PinSRec& pinSrec = iPins.GetFilteredPinRec(siteNo, numPins - pinNo - 1);

        if (pinSrec.Valid())
        {
            numValidPins++;
        }
    }

    return numValidPins;
}
////////////////////////////////////////////////////////////////////////////////
//                                                                            //
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
void defaults()
{
    numSites.clear();

    numSites.push_back(1);

    if (LoadedSites.GetNumSites() > 1)
    {
        if (LoadedSites.GetNumSites() <= 6)
        {
            for (int i = 2; i < 6; i += 1)
            {
                if (i != LoadedSites.GetNumSites()) numSites.push_back(i);
            }
        }

        else if (LoadedSites.GetNumSites() <= 12)
        {
            for (int i = 2; i < 12; i += 2)
            {
                if (i != LoadedSites.GetNumSites()) numSites.push_back(i);
            }
        }

        else if (LoadedSites.GetNumSites() <= 24)
        {
            for (int i = 4; i < 24; i += 4)
            {
                if (i != LoadedSites.GetNumSites()) numSites.push_back(i);
            }

        }
        else if (LoadedSites.GetNumSites() <= 48)
        {
            for (int i = 8; i < 48; i += 8)
            {
                if (i != LoadedSites.GetNumSites()) numSites.push_back(i);
            }

        }
        else if (LoadedSites.GetNumSites() <= 96)
        {
            for (int i = 16; i < 96; i += 16)
            {
                if (i != LoadedSites.GetNumSites()) numSites.push_back(i);
            }
        }
        else if (LoadedSites.GetNumSites() <= 192)
        {

            for (int i = 32; i < 192; i += 32)
            {
                if (i != LoadedSites.GetNumSites()) numSites.push_back(i);
            }
        }

        numSites.push_back(LoadedSites.GetNumSites());
    }
}

TEST(Info)
{
    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
    cout << "========================= Info =================================" << endl;
    cout << endl;
    cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
    cout << "Sites         =  " << LoadedSites.GetNumSites() << endl;
    cout << endl;

    timer.calibrate();
    timer.start();
    sleep(1);
    timer.stop();

    printf("Timer Calibration\n");
    printf("    Constant = %g\n", StopWatch::m_value);
    printf("    1 sec sleep = %g\n", timer.delta());
    printf("%s", "\0");

    defaults();

}

////////////////////////////////////////////////////////////////////////////////
#if 1
// Check if it works at all
TEST(SimpleBurst)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);

            TMResultM expectResult = TM_PASS;
            TMResultM result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

            if (expectResult != result)
            {
                cout << "TestPattern:  Expected = " << expectResult << " but was = " << result;
                CHECK(false);
            }
        }

        ////////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCycles = 4000031;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);
        }

        BREAKPOINT("ATP");
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(DefineParallelSend)
{
    PrintEntryExitMessage();
    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////

        PinML pins = "InPins";
        StringS dspSend = "DspSend";
        StringS dspRef = "DspRef";
        StringS dspGroup = "DspGroup";

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            UnsignedS wordSize = 32;
            uint32_t numPins = getNumPins(pins);

            typedef vector<pair<uint32_t, uint32_t>> Params;
            Params params;

            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));

            ////////////////////////////////////////////////////////////////////
            for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                uint32_t numSites = *it;

                if (setNumActiveSites(numSites))
                {
                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numLoops = it->first;
                        uint32_t numWords = it->second;

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();
                        for (int i = 0; i < numLoops && stopWatch.time() < 0.2; i++)
                        {
                            DIGITAL.ClearAllSends();
                            timer.start();
                            DIGITAL.DefineParallelSend(pins, dspSend, dspRef, dspGroup, numWords);
                            timer.stop();
                            stats[testName][0][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                        }
                    }
                }
            }

            RunTime.SetActiveSites(savedSites);
        }
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(DefineSerialSend)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        uint32_t numLoops = 100;
        ////////////////////////////////////////////////////////////////////////////
        StopWatch timer;

        PinML pins = "P000";
        StringS dspSend = "DspSend";
        StringS dspRef = "DspRef";
        StringS dspGroup = "DspGroup";
        uint32_t maxWords = 64;
        UnsignedS wordSize = 32;
        WordOrientationS wordOrientation = WORD_MSB_FIRST;

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;
            uint32_t numPins = getNumPins(pins);

            typedef vector<pair<uint32_t, uint32_t>> Params;
            Params params;

            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));

            ////////////////////////////////////////////////////////////////////
            for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                uint32_t numSites = *it;

                if (setNumActiveSites(numSites))
                {

                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numLoops = it->first;
                        uint32_t numWords = it->second;

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();
                        for (int i = 0; i < numLoops && stopWatch.time() < 0.2; i++)
                        {
                            DIGITAL.ClearAllSends();
                            timer.start();
                            DIGITAL.DefineSerialSend(pins, dspSend, dspRef, dspGroup, numWords, wordSize, wordOrientation);
                            timer.stop();
                            stats[testName][0][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                        }
                    }
                }
            }

            RunTime.SetActiveSites(savedSites);
        }
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(ClearSend)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////

        PinML pins = "InPins";
        StringS dspSend = "DspSend";
        StringS dspRef = "DspRef";
        StringS dspGroup = "DspGroup";

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            uint32_t numPins = getNumPins(pins);

            typedef vector<pair<uint32_t, uint32_t>> Params;
            Params params;

            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));

            ////////////////////////////////////////////////////////////////////
            for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                uint32_t numSites = *it;

                if (setNumActiveSites(numSites))
                {
                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numLoops = it->first;
                        uint32_t numWords = it->second;

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();
                        for (int i = 0; i < numLoops && stopWatch.time() < 0.2; i++)
                        {
                            DIGITAL.DefineParallelSend(pins, dspSend, dspRef, dspGroup, numWords);
                            timer.start();
                            DIGITAL.ClearSend(dspSend);
                            timer.stop();
                            stats[testName][0][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                        }
                    }
                }
            }

            RunTime.SetActiveSites(savedSites);
        }

        DIGITAL.ClearAllSends();
    }
}

#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(LoadParallelDspSend)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        PinML pins = "InPins";
        StringS dspSend = "DspSend";
        StringS dspRef = "DspRef";
        StringS dspGroup = "DspGroup";

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            uint32_t numPins = getNumPins(pins);

            typedef vector<pair<uint32_t, uint32_t>> Params;
            Params params;

#if 0
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 1));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 10));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 10));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 100));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 100));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1000));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 1000));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 10000));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 10000));
#endif

            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 10));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 100));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1000));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 10000));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 100000));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1000000));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 10000000));

            ////////////////////////////////////////////////////////////////////
            //for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                //uint32_t numSites = *it;
                uint32_t numSites = LoadedSites.GetNumSites();

                if (setNumActiveSites(numSites))
                {

                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numLoops = it->first;
                        uint32_t numWords = it->second;

                        DIGITAL.ClearAllSends();
                        DIGITAL.DefineParallelSend(pins, dspSend, dspRef, dspGroup, numWords);

                        printf("Load Parallel Send numSites = %d, numWords = %d\n", numSites, numWords);

                        ////////////////////////////////////////////////////////////////////////////
                        UnsignedM1D sendData(numWords, 0xFFFFFFFF);
                        //UnsignedM1D sendData(numWords,0);
                        //sendData.Clear();

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();

                        for (int i = 0; stopWatch.time() < 5.0; i++)

                        {
                            timer.start();
                            DIGITAL.LoadSend(dspSend, sendData);
                            timer.stop();
                            stats[testName][numWords][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                        }
                    }
                }
            }

            RunTime.SetActiveSites(savedSites);
        }

    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(LoadSerialDspSend)
{
    PrintEntryExitMessage();
    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        PinML pins = "P000";
        StringS dspSend = "DspSend";
        StringS dspRef = "DspRef";
        StringS dspGroup = "DspGroup";
        UnsignedS wordSize = 32;
        WordOrientationS wordOrientation = WORD_MSB_FIRST;

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            uint32_t numPins = getNumPins(pins);

            typedef vector<pair<uint32_t, uint32_t>> Params;
            Params params;

            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 1));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 10));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 10));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 100));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 100));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1000));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 1000));

            ////////////////////////////////////////////////////////////////////
            //for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                //uint32_t numSites = *it;
                uint32_t numSites = LoadedSites.GetNumSites();

                if (setNumActiveSites(numSites))
                {
                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numLoops = it->first;
                        uint32_t numWords = it->second;

                        DIGITAL.ClearAllSends();
                        DIGITAL.DefineSerialSend(pins, dspSend, dspRef, dspGroup, numWords, wordSize, wordOrientation);

                        ////////////////////////////////////////////////////////////////////////////
                        UnsignedM1D sendData(numWords);

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();
                        for (int i = 0; i < numLoops && stopWatch.time() < 0.2; i++)
                        {
                            timer.start();
                            DIGITAL.LoadSend(dspSend, sendData);
                            timer.stop();
                            stats[testName][numWords][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                        }
                    }
                }
            }

            RunTime.SetActiveSites(savedSites);
        }

    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
// QQQ
#define UseManySends true
#define UseColdStart true
#define PrintSamples false

#if 1
TEST(StartDspSend)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////

        PinML pins = "InPins";
        StringS dspSend = "DspSend";
        StringS dspRef = "DspRef";
        StringS dspGroup = "DspGroup";
        uint32_t maxWords = 16;

        StringS1D sendNames(pins.GetNumPins() /2);


        DIGITAL.ClearAllSends();

        UnsignedM1D sendData(maxWords);

        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            sendData.SetValue(wordNo, 1 << wordNo % 32);
        }
#if UseManySends == false
        printf("NumSends = %d, %d pin(s) per send; cold start = %d\n", 1, pins.GetNumPins()/2, UseColdStart);
        DIGITAL.DefineParallelSend(pins, dspSend, dspRef, dspGroup, maxWords);
        DIGITAL.LoadSend(dspSend, sendData);
#endif

#if UseManySends == true
        printf("NumSends = %d, %d pin(s) per send; cold start = %d \n", (int) sendNames.GetSize(), 1, UseColdStart);

        for (uint32_t pinNo= 0; pinNo < pins.GetNumPins() /2 ; pinNo++)
        {
            char name[20];
            sprintf(name, "Send%d", pinNo);
            sendNames[pinNo] = name;
            DIGITAL.DefineParallelSend(pins[pinNo], name, dspRef, maxWords);
            DIGITAL.LoadSend(name, sendData);
        }
#endif

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            uint32_t numPins = getNumPins(pins);

            ////////////////////////////////////////////////////////////////////
            for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                uint32_t numSites = *it;

                if (setNumActiveSites(numSites))
                {
                    ////////////////////////////////////////////////////////////
                    StopWatch stopWatch;
                    stopWatch.clear();
                    stopWatch.start();

                    uint32_t numLoops = 0;
                    uint32_t minLoops = 20;

                    while (stopWatch.time() < 10.0 || numLoops < minLoops)
                    {
#if UseColdStart == true

#if UseManySends == false
                        DIGITAL.ClearSend("DspSend");
                        DIGITAL.DefineParallelSend(pins[0], "DspSend", dspRef, maxWords);
                        DIGITAL.LoadSend("DspSend", sendData);
#endif
#if UseManySends == true
                        DIGITAL.ClearAllSends();
                        for (uint32_t pinNo = 0; pinNo < pins.GetNumPins() / 2; pinNo++)
                        {
                            char name[20];
                            sprintf(name, "Send%d", pinNo);
                            sendNames[pinNo] = name;
                            DIGITAL.DefineParallelSend(pins[pinNo], name, dspRef, maxWords);
                            DIGITAL.LoadSend(name, sendData);
                        }
#endif

#endif

                        timer.start();
#if UseManySends == false
                        DIGITAL.StartSend(dspSend);
#endif
#if UseManySends == true
                        DIGITAL.StartSend(sendNames);
#endif
                        timer.stop();

                        stats["\"Start Send\""][0][numPins][numSites].rawTime.push_back(timer.delta());
#if PrintSamples == true
                        if ((numLoops % 10) == 0)
                            printf("%8d,%8d,%12.6g\n", numSites, numLoops, timer.delta());
#endif

                        stopWatch.stop();
                        numLoops++;
                    }

#if PrintSamples == false
                    if (IntVar("Verbose") > 0)
                    {
                        if (1)
                            printf("%8d%8d%8d%8d%12g\n", numPins, numSites, 0, numLoops, stopWatch.time());
                        else
                            printf("%8d%8d%8d%8d%12g\n", numPins, numSites, 0, numLoops, stopWatch.time() / numLoops * 1000);
                    }
#endif
                }
            }

            RunTime.SetActiveSites(savedSites);
        }

        /////////////////////////////////////////////////////////////////////////
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(LoadParallelRegSend)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        uint32_t numLoops = 100;
        ////////////////////////////////////////////////////////////////////////////
        PinML pins = "InPins";
        StringS dspSend = "DspSend";
        StringS dspRef = "RegRef";
        StringS dspGroup = "DspGroup";

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            UnsignedS wordSize = 32;
            uint32_t numPins = getNumPins(pins);

            typedef vector<pair<uint32_t, uint32_t>> Params;
            Params params;

            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 1));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 10));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 10));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 100));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 100));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1000));

            ////////////////////////////////////////////////////////////////////
            //for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                //uint32_t numSites = *it;
                uint32_t numSites = LoadedSites.GetNumSites();

                if (setNumActiveSites(numSites))
                {
                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numLoops = it->first;
                        uint32_t numWords = it->second;
                        DIGITAL.ClearAllSends();
                        DIGITAL.DefineParallelSend(pins, dspSend, dspRef, dspGroup, numWords);

                        ////////////////////////////////////////////////////////////////////////////
                        UnsignedM1D sendData(numWords);

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();
                        for (int i = 0; i < numLoops && stopWatch.time() < 0.2; i++)
                        {
                            timer.start();
                            DIGITAL.LoadSend(dspSend, sendData);
                            timer.stop();
                            stats[testName][numWords][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                        }
                    }
                }
            }

            RunTime.SetActiveSites(savedSites);
        }
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(LoadSerialRegSend)
{
    PrintEntryExitMessage();
    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        PinML pins = "P000";
        StringS dspSend = "DspSend";
        StringS dspRef = "RegRef";
        StringS dspGroup = "DspGroup";
        UnsignedS wordSize = 32;
        WordOrientationS wordOrientation = WORD_MSB_FIRST;

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            uint32_t numPins = getNumPins(pins);

            typedef vector<pair<uint32_t, uint32_t>> Params;
            Params params;

            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));
            params.push_back(pair<uint32_t, uint32_t>(20, 2 * 1));
            params.push_back(pair<uint32_t, uint32_t>(20, 3 * 1));
            params.push_back(pair<uint32_t, uint32_t>(20, 4 * 1));
            params.push_back(pair<uint32_t, uint32_t>(20, 5 * 1));
            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 10));
            params.push_back(pair<uint32_t, uint32_t>(20, 2 * 10));
            params.push_back(pair<uint32_t, uint32_t>(20, 3 * 10));

            ////////////////////////////////////////////////////////////////////
            //for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                //uint32_t numSites = *it;
                uint32_t numSites = LoadedSites.GetNumSites();

                if (setNumActiveSites(numSites))
                {
                    UnsignedM1D captData;

                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numLoops = it->first;
                        uint32_t numWords = it->second;

                        DIGITAL.ClearAllSends();
                        DIGITAL.DefineSerialSend(pins, dspSend, dspRef, dspGroup, numWords, wordSize, wordOrientation);

                        ////////////////////////////////////////////////////////////////////////////
                        UnsignedM1D sendData(numWords);

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();
                        for (int i = 0; i < numLoops && stopWatch.time() < 0.2; i++)
                        {
                            timer.start();
                            DIGITAL.LoadSend(dspSend, sendData);
                            timer.stop();
                            stats[testName][numWords][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                        }
                    }
                }
            }

            RunTime.SetActiveSites(savedSites);
        }
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(StartRegSend)
{
    PrintEntryExitMessage();
    map<uint32_t, double> loadTime;
    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        uint32_t numLoops = 100;
        ////////////////////////////////////////////////////////////////////////////
        StopWatch timer;

        PinML pins = "InPins";
        StringS dspSend = "DspSend";
        StringS dspRef = "RegRef";
        StringS dspGroup = "DspGroup";
        UnsignedS wordSize = 32;

        uint32_t maxWords = 64;

        DIGITAL.ClearAllSends();
        DIGITAL.DefineParallelSend(pins, dspSend, dspRef, dspGroup, maxWords);

        UnsignedM1D sendData(maxWords);
        sendData.Clear();
        sendData.Resize(maxWords);

        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            sendData.SetValue(wordNo, 1 << wordNo % 32);
        }

        DIGITAL.LoadSend(dspSend, sendData);

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            uint32_t numPins = getNumPins(pins);

            typedef vector<pair<uint32_t, uint32_t>> Params;
            Params params;

            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));

            ////////////////////////////////////////////////////////////////////
            for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                uint32_t numSites = *it;

                if (setNumActiveSites(numSites))
                {
                    UnsignedM1D captData;

                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numLoops = it->first;
                        uint32_t numWords = it->second;

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();
                        for (int i = 0; i < numLoops && stopWatch.time() < 0.2; i++)
                        {
                            timer.start();
                            DIGITAL.StartSend(dspSend);
                            timer.stop();
                            stats[testName][0][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                        }
                    }
                }
            }
            RunTime.SetActiveSites(savedSites);
        }
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(DefineParallelCapture)
{
    PrintEntryExitMessage();
    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        uint32_t numLoops = 1000;
        ////////////////////////////////////////////////////////////////////////////
        StopWatch timer;

        PinML pins = "InPins";
        StringS capt = "Capt";
        StringS captRef = "CaptRef";
        UnsignedS wordSize = 32;

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            uint32_t numPins = getNumPins(pins);

            typedef vector<pair<uint32_t, uint32_t>> Params;
            Params params;

            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));

            ////////////////////////////////////////////////////////////////////
            for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                uint32_t numSites = *it;

                if (setNumActiveSites(numSites))
                {
                    UnsignedM1D captData;

                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numLoops = it->first;
                        uint32_t numWords = it->second;

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();
                        for (int i = 0; i < numLoops && stopWatch.time() < 0.2; i++)
                        {
                            DIGITAL.ClearAllCaptures();
                            timer.start();
                            DIGITAL.DefineParallelCapture(pins, capt, captRef, numWords);
                            timer.stop();
                            stats[testName][0][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                        }
                    }
                }
            }

            RunTime.SetActiveSites(savedSites);
        }

    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(DefineSerialCapture)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        uint32_t numLoops = 1000;
        ////////////////////////////////////////////////////////////////////////////
        StopWatch timer;

        PinML pins = "P000";
        StringS capt = "Capt";
        StringS captRef = "CaptRef";
        UnsignedS wordSize = 32;
        WordOrientationS wordOrientation = WORD_MSB_FIRST;

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            uint32_t numPins = getNumPins(pins);

            typedef vector<pair<uint32_t, uint32_t>> Params;
            Params params;

            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));

            ////////////////////////////////////////////////////////////////////
            for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                uint32_t numSites = *it;

                if (setNumActiveSites(numSites))
                {
                    UnsignedM1D captData;

                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numLoops = it->first;
                        uint32_t numWords = it->second;

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();
                        for (int i = 0; i < numLoops && stopWatch.time() < 0.2; i++)
                        {
                            DIGITAL.ClearAllCaptures();
                            timer.start();
                            DIGITAL.DefineSerialCapture(pins, capt, captRef, numWords, wordSize, wordOrientation);
                            timer.stop();
                            stats[testName][0][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                        }
                    }
                }
            }

            RunTime.SetActiveSites(savedSites);
        }
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(StartCapture)
{
    PrintEntryExitMessage();
    map<uint32_t, double> loadTime;
    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        uint32_t numLoops = 1000;
        ////////////////////////////////////////////////////////////////////////////
        StopWatch timer;

        PinML pins = "InPins";
        StringS capt = "Capt";
        StringS captRef = "CaptRef";
        uint32_t maxWords = 64;
        UnsignedS wordSize = 32;

        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelCapture(pins, capt, captRef, maxWords);

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;
            uint32_t numPins = getNumPins(pins);

            typedef vector<pair<uint32_t, uint32_t>> Params;
            Params params;

            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));

            ////////////////////////////////////////////////////////////////////
            for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                uint32_t numSites = *it;

                if (setNumActiveSites(numSites))
                {
                    UnsignedM1D captData;

                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numLoops = it->first;
                        uint32_t numWords = it->second;

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();
                        for (int i = 0; i < numLoops && stopWatch.time() < 0.2; i++)
                        {
                            timer.start();
                            DIGITAL.StartCapture(capt);
                            timer.stop();
                            stats[testName][0][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                        }
                    }
                }
            }

            RunTime.SetActiveSites(savedSites);
        }
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(WaitForCapture)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
        ////////////////////////////////////////////////////////////////////////

        PinML pins = "InPins";
        StringS capt = "Capt";
        StringS captRef = "CaptRef";
        uint32_t maxWords = 64;
        UnsignedS wordSize = 32;

        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelCapture(pins, capt, captRef, maxWords);

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            uint32_t numPins = getNumPins(pins);

            typedef vector<pair<uint32_t, uint32_t>> Params;
            Params params;

            params.push_back(pair<uint32_t, uint32_t>(20, 1 * 1));

            ////////////////////////////////////////////////////////////////////
            for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                uint32_t numSites = *it;

                if (setNumActiveSites(numSites))
                {
                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numLoops = it->first;
                        uint32_t numWords = it->second;

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();
                        for (int i = 0; i < numLoops && stopWatch.time() < 0.2; i++)
                        {
                            UnsignedM1D captData;

                            if (BoolS("PresizeArray"))
                                captData.Resize(numWords);

                            DIGITAL.StartCapture(capt);
                            DIGITAL.TestPattern("Pat1", false, TM_PASS);

                            timer.start();
                            BoolM timeout = DIGITAL.WaitForCapture(capt);
                            timer.stop();
                            stats[testName][0][numPins][numSites].rawTime.push_back(timer.delta());

                            CHECK_EQUAL(false, timeout.AnyEqual(true));
                            stopWatch.stop();
                        }
                    }
                }
            }

            RunTime.SetActiveSites(savedSites);
        }
    }
}
#endif



////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(ReadCaptureWordCount)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////

        StringS capt = "Capt";
        StringS captRef = "CaptRef";

        ////////////////////////////////////////////////////////////////////////
        defaults();

        typedef vector<PinML> Params;
        Params params;

        params.push_back(makePinML("AllPins", 8));
        params.push_back(makePinML("AllPins", 16));
        params.push_back(makePinML("AllPins", 32));

        for (Params::iterator it = params.begin(); it != params.end(); it++)
        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            PinML pins = *it;
            uint32_t numPins = pins.GetNumPins();

            typedef vector<uint32_t> Params;
            Params params;

            params.push_back(1 * 1);
            params.push_back(1 * 10);
            params.push_back(1 * 100);
//            params.push_back(1 * 1000);
//            params.push_back(1 * 10000);
//            params.push_back(1 * 100000);
//            params.push_back(1 * 1000000);
//            params.push_back(4 * 1000000);

            ////////////////////////////////////////////////////////////////////
            for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                uint32_t numSites = *it;

                if (setNumActiveSites(numSites))
                {
                    ////////////////////////////////////////////////////////////
                    if (IntVar("Verbose") > 0)
                    {
                        printf("%8s%8s%8s%8s%12s\n", "Pins", "Sites", "Words", "Loops", "Time");
                        printf("%8s%8s%8s%8s%12s\n", "----", "-----", "-----", "-----", "----");
                    }

                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numWords = *it;

                        UnsignedM1D captData;

                        DIGITAL.ClearAllCaptures();
                        DIGITAL.DefineParallelCapture(pins, capt, captRef, numWords);
                        DIGITAL.StartCapture(capt);
                        DIGITAL.TestPattern("Pat1", false, TM_PASS);

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();

                        uint32_t numLoops = 0;

                        while (stopWatch.time() < 2.0 || numLoops < 2)
                        {
                            UnsignedM wordCount;

                            if (BoolS("PresizeArrays"))
                                captData.Resize(numWords);

                            timer.start();
                            DIGITAL.ReadCaptureWordCount(capt, wordCount, UTL_VOID);
                            timer.stop();
                            stats["\"Read Capture Word Count\""][0][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                            numLoops++;
                        }

                        if (IntVar("Verbose") > 0)
                        {
                            if (1)
                                printf("%8d%8d%8d%8d%12g\n", numPins, numSites, numWords, numLoops, stopWatch.time());
                            else
                                printf("%8d%8d%8d%8d%12g\n", numPins, numSites, numWords, numLoops, stopWatch.time() / numLoops * 1000);
                        }
                    }
                }
                if (IntVar("Verbose") > 0) printf("\n");
            }

            RunTime.SetActiveSites(savedSites);
        }
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(ReadParallelCapture)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////

        StringS capt = "Capt";
        StringS captRef = "CaptRef";

        ////////////////////////////////////////////////////////////////////////
        defaults();

        typedef vector<PinML> Params;
        Params params;

        params.push_back(makePinML("AllPins", 8));
        params.push_back(makePinML("AllPins", 16));
        params.push_back(makePinML("AllPins", 32));

        for (Params::iterator it = params.begin(); it != params.end(); it++)
        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            PinML pins = *it;
            uint32_t numPins = pins.GetNumPins();

            typedef vector<uint32_t> Params;
            Params params;

            params.push_back(1 * 1);
            params.push_back(1 * 10);
            params.push_back(1 * 100);
            params.push_back(1 * 1000);
            params.push_back(1 * 10000);
            params.push_back(1 * 100000);
            params.push_back(1 * 1000000);
            params.push_back(4 * 1000000);

            ////////////////////////////////////////////////////////////////////
            for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                uint32_t numSites = *it;

                if (setNumActiveSites(numSites))
                {
                    ////////////////////////////////////////////////////////////
                    if (IntVar("Verbose") > 0)
                    {
                        printf("%8s%8s%8s%8s%12s\n", "Pins", "Sites", "Words", "Loops", "Time");
                        printf("%8s%8s%8s%8s%12s\n", "----", "-----", "-----", "-----", "----");
                    }

                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numWords = *it;

                        UnsignedM1D captData;

                        DIGITAL.ClearAllCaptures();
                        DIGITAL.DefineParallelCapture(pins, capt, captRef, numWords);
                        DIGITAL.StartCapture(capt);
                        DIGITAL.TestPattern("Pat1", false, TM_PASS);

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();

                        uint32_t numLoops = 0;

                        while (stopWatch.time() < 2.0 || numLoops < 2)
                        {
                            UnsignedM1D captData;

                            if (BoolS("PresizeArrays"))
                                captData.Resize(numWords);

                            timer.start();
                            DIGITAL.ReadCapture(capt, 0, numWords, captData, UTL_VOID);
                            timer.stop();
                            stats["\"Read Parallel Capture\""][numWords][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                            numLoops++;
                        }

                        if (IntVar("Verbose") > 0)
                        {
                            if (1)
                                printf("%8d%8d%8d%8d%12g\n", numPins, numSites, numWords, numLoops, stopWatch.time());
                            else
                                printf("%8d%8d%8d%8d%12g\n", numPins, numSites, numWords, numLoops, stopWatch.time() / numLoops * 1000);
                        }
                    }
                }
                if (IntVar("Verbose") > 0) printf("\n");
            }

            RunTime.SetActiveSites(savedSites);
        }
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(ReadSerialCapture)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolVar(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////

        PinML pins = makePinML("AllPins", 1);
        StringS capt = "Capt";
        StringS captRef = "CaptRef";
        WordOrientationS wordOrientation = WORD_MSB_FIRST;
        UnsignedS wordSize = 32;

        ////////////////////////////////////////////////////////////////////////
        defaults();

        ////////////////////////////////////////////////////////////////////////
        {
            Sites savedSites = ActiveSites;

            uint32_t numPins = getNumPins(pins);

            typedef vector<uint32_t> Params;
            Params params;

//            for (int i = 0; i < 15; i++)
//            {
//                params.push_back(1 << i);
//            }
            params.push_back(1 * 1);
            params.push_back(5 * 1);
            params.push_back(1 * 10);
            params.push_back(5 * 10);
            params.push_back(1 * 100);
            params.push_back(5 * 100);
            params.push_back(1 * 1000);
            params.push_back(5 * 1000);
            params.push_back(1 * 10000);
            params.push_back(1 * 15000);
            params.push_back(5 * 10000);

            ////////////////////////////////////////////////////////////////////
            if (IntVar("Verbose") > 0)
            {
                printf("%8s%8s%8s%8s%12s\n", "Pins", "Sites", "Words", "Loops", "Time");
                printf("%8s%8s%8s%8s%12s\n", "----", "-----", "-----", "-----", "----");
            }

            for (NumSites::iterator it = numSites.begin(); it != numSites.end(); it++)
            {
                uint32_t numSites = *it;

                if (setNumActiveSites(numSites))
                {
                    UnsignedM1D captData;

                    for (Params::iterator it = params.begin(); it != params.end(); it++)
                    {
                        uint32_t numWords = *it;

                        DIGITAL.ClearAllCaptures();
                        DIGITAL.DefineSerialCapture(pins, capt, captRef, numWords, wordSize, wordOrientation);
                        DIGITAL.StartCapture(capt);
                        DIGITAL.TestPattern("Pat1", false, TM_PASS);

                        StopWatch stopWatch;
                        stopWatch.clear();
                        stopWatch.start();

                        uint32_t numLoops = 0;
                        while (stopWatch.time() < 1.0 || numLoops < 2)
                        {
                            timer.start();
                            DIGITAL.ReadCapture(capt, captData, UTL_VOID);
                            timer.stop();
                            stats["\"Read Serial Capture\""][numWords][numPins][numSites].rawTime.push_back(timer.delta());
                            stopWatch.stop();
                            numLoops++;
                        }

                        if (IntVar("Verbose") > 0)
                        {
                            if (1)
                                printf("%8d%8d%8d%8d%12g\n", numPins, numSites, numWords, numLoops, stopWatch.time());
                            else
                                printf("%8d%8d%8d%8d%12g\n", numPins, numSites, numWords, numLoops, stopWatch.time() / numLoops * 1000);
                        }
                    }
                }
                if (IntVar("Verbose") > 0) printf("\n");
            }

            RunTime.SetActiveSites(savedSites);
        }
    }
}
#endif

#if 1
TEST(Summary)
{
    int format = IntVar("Format");
    printf("Summary:\n");
    switch (format)
    {
        case 0:
            stats.dumpFull();
        break;
        default:
            stats.dumpCsv(format);
        break;
    }
}
#endif

