#include "REDDRAGONCheckVaunix.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "core/testerbus/manager/TesterBusIf.h"
//#include "genericDlog.h"                            // for GenericDlog
//#include "include/dev/DcvApiDiagSupport.h"

using namespace DCV;

void REDDRAGONCheckVaunix::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

}

void REDDRAGONCheckVaunix::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckVaunix::TaskSetup", "EXIT");
        return;
    }

    GetCharParameters();
}

void REDDRAGONCheckVaunix::DCVTaskExecute() // Used to execute a Task
{
  
    REDDRAGON_TRACE("REDDRAGONCheckVaunix::DCVTaskExecute", "ENTER");
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckVaunix::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    BoolS DlogBool = true;

    // Basic task attributes
    if(DCVTrace)
    {
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    pDatalogger->DLogTestTitle("REDDRAGONCheckAutoCalExtGen");

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    int testID = 0;
    PinM msrPin, srcPin;
    FloatS limitTarget, limitLow, limitHigh;
    double programLevel = 0; // 0db
    vector<double> testFreq {6e9, 7e9, 8e9};
    int numFreqs = testFreq.size();
    FloatM simDataFloatM =0.0;
    FloatM loadBoardPowerReading;

    AutoCalLBType = RF.GetAutoCalLoadBoardType ();
    REDDRAGON_TRACE("LB Type ",  AutoCalLBType);

    int brickPorts = 1; // Only testing 1 pin

    static IntS msrIdxs[] =
            { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    static IntS srcIdxs[] =
            { 3, 4, 1, 2, 7, 8, 5, 6, 11, 12, 9, 10, 15, 16, 13, 14, 19, 20, 17, 18, 23, 24, 21, 22, 27, 28, 25, 26, 31, 32, 29, 30 };

    bool isPhx = !LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX");
    StringS oddBrickPinPrefix = (isPhx) ? StringS("Slot20_RF_") : StringS("Slot228_RF_");
    StringS evenBrickPinPrefix = (isPhx) ? StringS("Slot21_RF_") : StringS("Slot229_RF_");

    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
        if (slotNum < 0)
            continue;
        
        if(!isBrickSelected(brickNum))
            continue;

        for (int i = 0; i < brickPorts; ++i)
        {
            PinM srcPin = (((int) (srcIdxs[i]) % 2) ? oddBrickPinPrefix : evenBrickPinPrefix) + srcIdxs[i].GetText();
            REDDRAGON_TRACE_COUT << "srcPin " << srcPin  << std::endl;
            PinM msrPin = (((int) (msrIdxs[i]) % 2) ? oddBrickPinPrefix : evenBrickPinPrefix) + msrIdxs[i].GetText();
            REDDRAGON_TRACE_COUT << "msrPin " << msrPin  << std::endl;


            bool is6GHzGen = false;
            FloatS maxMsrFreq = RFDIAG.GetMaxMeasureFrequency();
            if( maxMsrFreq == 8.0e9)
                is6GHzGen = true;

            if( !is6GHzGen )
            {
                pDatalogger->DLogTestMessage(0, "SKIPPED: Test not required");
            }
            else
            {
                REDDRAGON_TRACE_COUT << "RF.DefineSetup(\"EXTSource\", msrPin, RF_MEASURE) "  << std::endl;
                RF.DefineSetup("EXTSource", msrPin, RF_MEASURE);
                REDDRAGON_TRACE_COUT << "RF.ResolveSetup(\"EXTSource\") "  << std::endl;
                RF.ResolveSetup("EXTSource");
                REDDRAGON_TRACE_COUT << "RFDIAG.GetSetupResolved() "  << std::endl;
                if ( RFDIAG.GetSetupResolved()==false )
                  throw TaskIncompleteException( "ChkAutoCalExtGen setup is invalid" );
                REDDRAGON_TRACE_COUT << "RF.SelectSetup(\"EXTSource\") "  << std::endl;
                RF.SelectSetup("EXTSource");

                REDDRAGON_TRACE_COUT << "RF.ConnectAutoCalLoadBoard "  << std::endl;
                RF.ConnectAutoCalLoadBoard(msrPin, RF_AUTOCAL_EXTERNAL_SOURCE);
                IF_TESTER TIME.Wait(ALBConnectDelay);

                FloatM1D msrLevelM1D(1, programLevel);
                FloatM1D resBandM1D(1, 100e3);
                FloatM1D freq(1, testFreq[0]);

                //Park the Vaunix at a low level and turn it on/wait
                IF_TESTER RF.SetAutoCalLoadBoardExternalSource(parkVaunixLevel,parkVaunixFreq);
                REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSourceOn "  << std::endl;
                IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOn();
                TIME.Wait(1.0); //Vaunix is slow, wait for it to turn on

                for ( unsigned int freqIndex = 0; freqIndex < numFreqs; ++ freqIndex)
                {
                    double frequency = testFreq[freqIndex];
                    FloatM1D freq(1, frequency);
                    
                    RF.SetMeasure(msrPin, RF_SCALAR, msrLevelM1D, freq, resBandM1D);
                    RF.Prepare();
                    
                    REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSource(" << programLevel << "," << frequency << ") "  << std::endl;
                    RF.SetAutoCalLoadBoardExternalSource(programLevel, frequency);
                    IF_TESTER TIME.Wait(ExtSourceDelay);

                    // Perform 10 captures without changing any setups, and
                    // make sure measurements are repeatable
                    FloatS1D measuredData(10, 0);
                    for (int loop(0); loop < 10; ++loop) {
                      RF.StartMeasure(msrPin);
                      if(!using_sim) TIME.Wait(SourceDelay + DigitizerDelay);                      
                      FloatM1D digRdgM1D(1);
                      FloatM1D expDigRdgM1D(1, 0);
                      RF.ReadPower(msrPin, digRdgM1D, expDigRdgM1D);

                      REDDRAGON_TRACE_COUT << "Programmed Level: " << programLevel 
                        << " Frequency: " << frequency
                        << " Measured: " << digRdgM1D[SITE_1][0]
                        << " Loop: " << loop
                        << std::endl;

                      measuredData[loop] = digRdgM1D[SITE_1][0];
                      std::stringstream commentString;
                      commentString << "Digitizer Measure, Level " << programLevel << "dBm, Freq: " << frequency/1e9 << "GHz" << " Capture: " << loop+1;
                      TaskPass &= pDatalogger->DLog(  testID+(freqIndex*100), msrPin,  digRdgM1D[SITE_1][0], programLevel,  -100,   100,   DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString.str().c_str(),   4);                        
                      TIME.Wait( 10e-3 );
                    }

                    double min = MATH.Min(measuredData);
                    double max = MATH.Max(measuredData);
                    double range = std::abs(max-min);
                    std::stringstream comment;
                    comment << "Digitizer Measure, Level " << programLevel << "dBm, Freq: " << frequency/1e9 << "GHz" << " Range";
                    TaskPass &= pDatalogger->DLog(  1000+testID+(freqIndex*100), msrPin,  range, 0.0,  TR_NO_FLOAT,  0.8,   DLOG_SCALE_NONE,  DLOG_UNIT_DB,  comment.str().c_str(),   4);                        

                } // for freq
            } //6GHz system
        
            RF.Terminate(msrPin);
        
        } // for brick ports
        
        if (!using_sim)
            RF.ConnectAutoCalLoadBoard(msrPin, RF_AUTOCAL_50OHM);

        RFDIAG.ResetMux(brickNum, 1); 
        RFDIAG.SetSourceMux(brickNum, RF_MODULE_3, 1e9, -20, RF_MUX_INPUT_A);
        ResetMuxesAndPorts();

    } //for brick

    REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSource(parkVaunixLevel,parkVaunixFreq) "  << std::endl;
    IF_TESTER RF.SetAutoCalLoadBoardExternalSource(parkVaunixLevel,parkVaunixFreq);
    REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSourceOff "  << std::endl;
    IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();

} // REDDRAGONCheckVaunix::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCheckVaunix::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
    ResetMuxesAndPorts();
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if (!using_sim)
        TIME.Wait(3e-3);
}

void REDDRAGONCheckVaunix::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void REDDRAGONCheckVaunix::GetCharParameters()
{

} // REDDRAGONCheckVaunix::GetCharParameters()


UDSTASK_CLASS(REDDRAGONCheckVaunix)



