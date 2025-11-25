#include <Unison.h>
#include <string>

#include <iomanip>
#include <unistd.h>

#include <map>
#include <chrono>
#include <ctime>
#include <cmath>

using namespace std;


std::string GetTesterName()
{
    char hostname[64];

   if (!gethostname(hostname, sizeof(hostname)))
      return string(hostname);
   else
       return "Unknown";
}
int DebugLevel()
{
    return 2;
}

typedef std::map<std::string, double> TimeResultMap;

void PerformSourceMeasureTime(TimeResultMap& resultMap, PinM inputPin)
{
    FloatM srcLevel = 4;
    FloatM srcFreq = 1e9;
    
    RF.DefineSetup("setup", inputPin, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("setup", inputPin, RF_MEASURE);
    RF.ResolveSetup("setup");
    
    // A loop = average of 1000 timing measurements
    // Run 6 loops
    // discard first warmup loop since first loop tends to vary a lot (especially after restart_tester), 
    // and average all other loops, for a total average of 5,000 measurements
    int numLoops = 6;
    int numRunsPerLoop = 1000;

    for (int loopNum = 0; loopNum < numLoops; loopNum++)
    {
        if (loopNum == 0)
            cout << endl << " Warmup: ";
        else
            cout << endl << "Loop #" << loopNum << ": ";

        double timeTotalSetSource = 0.0, timeTotalSetMeasure = 0, timeTotalPrepare = 0, 
                                         timeTotalStartMeasure = 0, timeTotalReadPower = 0;

        int numRuns = numRunsPerLoop;
        if (loopNum == 0) //warmup loop
            numRuns = numRunsPerLoop / 4;

        FloatM startLevel = srcLevel;
        FloatM stopLevel = srcLevel - 36;
        FloatM curLevel = startLevel;
        double loopResult = 0;

        FloatM curFreq = srcFreq;
        FloatM startFreq = 1e9;
        FloatM endFreq = 8e9;
        int tenPercent = numRuns / 10;
        FloatM1D resultData, simData;

        for (int i = 0; i < numRuns; i++)
        {
            if (i % tenPercent == (tenPercent - 1))
            cout << ".";

            if (curLevel < stopLevel)
            {
                curLevel = startLevel;
                curFreq += 1e9;
            }
            if (curFreq > endFreq)
                curFreq = startFreq;
     
            double timeSetSource = 0, timeSetMeasure = 0, timePrepare = 0, timeStartMeasure = 0, timeReadPower = 0;

            TIME.StartTimer();
            RF.SetSource(inputPin, curLevel, srcFreq, RF_PERFORMANCE_HIGH_LINEARITY);
            timeSetSource = TIME.StopTimer();
            
            TIME.StartTimer();
            RF.SetMeasure(inputPin, RF_INCIDENT, curLevel, srcFreq, 1, RF_AVERAGE_POWER);
            timeSetMeasure = TIME.StopTimer();
            
            TIME.StartTimer();
            RF.Prepare();
            timePrepare = TIME.StopTimer();
            
            TIME.StartTimer();
            RF.StartMeasure(inputPin);
            timeStartMeasure = TIME.StopTimer();
            
            RF.Wait(inputPin);
            
            TIME.StartTimer();
            RF.ReadPower(inputPin, resultData, simData);
            timeReadPower = TIME.StopTimer();
            
            timeTotalSetSource += timeSetSource;
            timeTotalSetMeasure += timeSetMeasure;
            timeTotalPrepare += timePrepare;
            timeTotalStartMeasure += timeStartMeasure;
            timeTotalReadPower += timeReadPower;
            
            // sweep 1dB step
            curLevel -= 1;

            TIME.Wait(.03);
        }

        if (loopNum != 0)
        {
            loopResult = (timeTotalSetSource / numRuns);
            resultMap["SetSource"]+=loopResult;
            if (DebugLevel() > 2)
                cout << "Loop " << loopNum << " SetSource Avg (" << numRuns << " runs): for pin " << inputPin << ": " << loopResult << endl;

            loopResult = (timeTotalSetMeasure / numRuns);
            resultMap["SetMeasure"]+=loopResult;
            if (DebugLevel() > 2)
                cout << "Loop " << loopNum << " SetMeasure Avg (" << numRuns << " runs): for pin " << inputPin << ": " << loopResult << endl;

            loopResult = (timeTotalPrepare / numRuns);
            resultMap["Prepare"]+=loopResult;
            if (DebugLevel() > 2)
                cout << "Loop " << loopNum << " Prepare Avg (" << numRuns << " runs): for pin " << inputPin << ": " << loopResult << endl;

            loopResult = (timeTotalStartMeasure / numRuns);
            resultMap["StartMeasure"]+=loopResult;
            if (DebugLevel() > 2)
                cout << "Loop " << loopNum << " StartMeasure Avg (" << numRuns << " runs): for pin " << inputPin << ": " << loopResult << endl;

            loopResult = (timeTotalReadPower / numRuns);
            resultMap["ReadPower"]+=loopResult;
            if (DebugLevel() > 2)
                cout << "Loop " << loopNum << " ReadPower Avg (" << numRuns << " runs): for pin " << inputPin << ": " << loopResult << endl;
            
        }
        
        //std::cout << endl;
        //if (loopNum == 0)
         //   std::cout << endl;

        TIME.Wait(1);
    }
    cout << endl << endl;
    // adivide by number of loops
    for (const auto & item : resultMap)
    {
        resultMap[item.first] = resultMap[item.first] / (numLoops - 1);
        double resultInUs = std::round(resultMap[item.first]  * 1e6);
        cout << item.first << ": Avg of " << numLoops - 1 << " Loops (" << numRunsPerLoop * (numLoops - 1) << " runs) = " << resultInUs << "us" << endl;
    }
}



TMResultM PORTEXP_PUT_Main ()
{
    cout << "Running PORTEXP PUT..." << endl << endl;
    cout << "Tester: " << GetTesterName() << endl;
    cout << "OS: " << getenv("TARGET_NAME") << endl;
    const auto now = std::chrono::system_clock::now();
    const std::time_t timeNow = std::chrono::system_clock::to_time_t(now);
    cout << "Start: " << std::ctime(&timeNow) << endl;


    // Basic Reddragon Pins
    // Slot228 RF1, RF3, RF5, RF7
    PinM rdPins228 = "RD228Pins";
    
    // Slot230 version of Reddragon Pins (through overlay)
    // Slot 230 RF1, RF3, RF5, RF7
    PinM rdPins230 = "RD230Pins";
    
    // PORTEXP Pins
    // Slot230 RF33, RF35, RF37, RF39
    PinM pmePins230 = "PORTEXPPins";
    
    
    // Source and Measure Collection ////////////////////////////////////
    // Times SetSource(), SetMeasure(), Prepare(), StartMeasure(), and ReadPower()
    cout << "----------------------------------------------------------------------------";
    cout << endl << ">>> Collecting Source + Measure Timing Data for " << rdPins228 << " <<<" << endl;
    TimeResultMap rd228Result;
    PerformSourceMeasureTime(rd228Result, rdPins228);
    
    cout << "----------------------------------------------------------------------------";
    cout << endl << ">>> Collecting Source + Measure Timing Data for " << rdPins230 << " <<<" << endl;
    TimeResultMap rd230Result;
    PerformSourceMeasureTime(rd230Result, rdPins230);
    
    cout << "----------------------------------------------------------------------------";
    cout << endl << ">>> Collecting Source + Measure Timing Data for " << pmePins230 << " <<<" << endl;
    TimeResultMap pme230Result;
    PerformSourceMeasureTime(pme230Result, pmePins230);
    //////////////////////////////////////////////////////////////////////

    //////////////////////////////////////////////////////////////////////
    // calculate and log deltas
    TimeResultMap deltaRD228vsRD230, deltaRD228vsPME230;

    cout << "------------------------------------------------------------" << endl;
    cout << ">>>         Results         <<<" << endl << endl;
    cout << "Limit = 100us" << endl << endl;
    for (const auto & item : rd228Result)
    {
        deltaRD228vsRD230[item.first] = rd230Result[item.first] - rd228Result[item.first];
        deltaRD228vsPME230[item.first] = pme230Result[item.first] - rd228Result[item.first];
    }

    // Results
    double limit = .0001; //100 us
    int numFailures = 0;
    for (const auto & item : deltaRD228vsPME230)
    {
        cout << "API: " << item.first << endl;
        cout << "----------------------" << endl;
        double resultInUs = std::round(deltaRD228vsRD230[item.first] *1e6);
        if (deltaRD228vsRD230[item.first] < 0 && resultInUs == 0) //avoid conversion to -0
            resultInUs = 0.0;
        //extra pad to ensure Pass and Fails align
        string extraPad = "";
        if (resultInUs >= 0) extraPad += " "; //negative sign vs no neg sign
        if (MATH.Abs(resultInUs) < 10) extraPad += " "; //extra digit
        if (MATH.Abs(resultInUs) < 100) extraPad += " "; //extra digit
        if (MATH.Abs(resultInUs) < 1000) extraPad += " "; //extra digit

        cout <<  "Delta RD228 vs RD230:    " << extraPad << resultInUs << "us       " << (deltaRD228vsRD230[item.first] < limit? " P " : "*F*") << endl;
        if (deltaRD228vsRD230[item.first] > limit)
            numFailures++;
        
        resultInUs = std::round(deltaRD228vsPME230[item.first] *1e6);
        if (deltaRD228vsPME230[item.first] < 0 && resultInUs == 0) //avoid conversion to -0
            resultInUs = 0.0;
        extraPad = "";
        if (resultInUs >= 0) extraPad += " "; //negative sign vs no neg sign
        if (MATH.Abs(resultInUs) < 10) extraPad += " "; //extra digit
        if (MATH.Abs(resultInUs) < 100) extraPad += " "; //extra digit
        if (MATH.Abs(resultInUs) < 1000) extraPad += " "; //extra digit

        cout <<  "Delta RD228 vs PME230:   " << extraPad << resultInUs << "us       " << (deltaRD228vsPME230[item.first] < limit? " P " : "*F*") << endl;
        if (deltaRD228vsPME230[item.first] > limit)
            numFailures++;
            
        cout << endl;  
    }
    cout << "------------------------------------------------------------" << endl << endl;
    
    const auto endTime = std::chrono::system_clock::now();
    const std::time_t endTimeT = std::chrono::system_clock::to_time_t(endTime);
    cout << "End: " << std::ctime(&endTimeT) << endl;
    if (numFailures > 0)
    {
        cout << "PORTEXP PUT Complete (" << numFailures << " Failures)" << endl << endl;
        return TM_FAIL;
    }
    else
    {
        cout << "PORTEXP PUT Complete (All Passed)" << endl << endl;
        return TM_PASS;
    }
    
    return TM_PASS;
}
