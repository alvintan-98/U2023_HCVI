// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCheckDUTIO.cpp
// Description: RAVEN DCV source file
//

#include "RAVENCheckDUTIO.h"
#include "RAVENCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

void RAVENCheckDUTIO::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    BoolS boolVal = true;
    AddCharParameter("DUTIO_RF_USE_LB_PowerSensor", "DUTIO_RF_USE_LB_PowerSensor", BoolS(true));
    AddCharParameter("DUTIO_RF_ENABLE_EXTENDED_CHECK", "DUTIO_RF_ENABLE_EXTENDED_CHECK", BoolS(false));
}

void RAVENCheckDUTIO::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RAVENCheckDUTIO::DCVTaskExecute() // Used to execute a Task
{
    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(!(TaskSetupPassed == true || ContinueOnCheckSetupFail == true)) return;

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



    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    StringS rfTitle = "RAVENCheck_DUTIO";
    pDatalogger->DLogTestTitle("RAVENCheck_DUTIO");


    bExtendedFrequency = false;
    if(!GetCharParameter("DUTIO_RF_ENABLE_EXTENDED_CHECK", bExtendedFrequency)) cout << "Error Getting char Parameter DUTIO_RF_ENABLE_EXTENDED_CHECK"  << endl;
    RAVEN_TRACE("DUTIO_RF_ENABLE_EXTENDED_CHECK", bExtendedFrequency)

    UseLBPowerMeter = true;
    if(!GetCharParameter("DUTIO_RF_USE_LB_PowerSensor", UseLBPowerMeter)) cout << "Error Getting char Parameter DUTIO_RF_USE_LB_PowerSensor"  << endl;

                                                                                  
    UnsignedS numBricks = RFDIAG.GetNumBricks();

    //If the Load Board is available else skip test
    if(RAVENBase::AutoCalLbStatus == RF_AUTOCAL_OK || using_sim)        DUTIO();

}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCheckDUTIO::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    RAVEN_TRACE( "RAVENCheckDUTIO::TaskCleanup" , "ENTER" )

//    if(AutoCalLbStatus == RF_AUTOCAL_OK || using_sim) RF.SetAutoCalLoadBoardExternalSourceOff();

    RAVEN_TRACE( "RAVENCheckDUTIO::TaskCleanup" , "EXIT" )
}

void RAVENCheckDUTIO::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    StringS OpvarString = "DUTIO_RF_ENABLE_EXTENDED_CHECK";
    bExtendedFrequency = false;
    RAVEN_TRACE("Error Getting char Parameter ",  OpvarString)

    RAVEN_TRACE("DUTIO_RF_ENABLE_EXTENDED_CHECK = ", bExtendedFrequency)

    OpvarString = "DUTIO_RF_USE_LB_PowerSensor";
    UseLBPowerMeter = true;
    if(!GetCharParameter("DUTIO_RF_USE_LB_PowerSensor", UseLBPowerMeter)) cout << "Error Getting char Parameter " << OpvarString   << endl;

    RAVEN_TRACE("DUTIO_RF_USE_LB_PowerSensor = ", UseLBPowerMeter)
}


void RAVENCheckDUTIO::DUTIO()
{

    FloatM1D dataArray;
    UnsignedS MaxPinNumber = 16;
    StringS myString;
    BoolS rtnBool;

    const StringS dmdxPortNames[16] =     {"Slot20_RF_1","Slot21_RF_2","Slot20_RF_3","Slot21_RF_4","Slot20_RF_5","Slot21_RF_6","Slot20_RF_7","Slot21_RF_8","Slot20_RF_9","Slot21_RF_10","Slot20_RF_11","Slot21_RF_12","Slot20_RF_13","Slot21_RF_14","Slot20_RF_15","Slot21_RF_16"};
    const StringS dmdxPairportNames[16] = {"Slot20_RF_3","Slot21_RF_4","Slot20_RF_1","Slot21_RF_2","Slot20_RF_7","Slot21_RF_8","Slot20_RF_5","Slot21_RF_6","Slot20_RF_11","Slot21_RF_12","Slot20_RF_9","Slot21_RF_10","Slot20_RF_15","Slot21_RF_16","Slot20_RF_13","Slot21_RF_14"};

    const StringS xseriesPortNames[16] =     {"Slot228_RF_1","Slot229_RF_2","Slot228_RF_3","Slot229_RF_4","Slot228_RF_5","Slot229_RF_6","Slot228_RF_7","Slot229_RF_8","Slot228_RF_9","Slot229_RF_10","Slot228_RF_11","Slot229_RF_12","Slot228_RF_13","Slot229_RF_14","Slot228_RF_15","Slot229_RF_16"};
    const StringS xseriesPairportNames[16] = {"Slot228_RF_3","Slot229_RF_4","Slot228_RF_1","Slot229_RF_2","Slot228_RF_7","Slot229_RF_8","Slot228_RF_5","Slot229_RF_6","Slot228_RF_11","Slot229_RF_12","Slot228_RF_9","Slot229_RF_10","Slot228_RF_15","Slot229_RF_16","Slot228_RF_13","Slot229_RF_14"};


    const StringS * dutioPortNames =     IsDMDx ? dmdxPortNames : xseriesPortNames;
    const StringS * dutioPairportNames = IsDMDx ? dmdxPairportNames : xseriesPairportNames;

    //Datalog Variables
    StringS limitString, commentString;
    FloatS limitTarget, limitLow, limitHigh;
    FloatS ExTarget, LoTarget, HiTarget;
    int testID;
    UnsignedS numDigits = 4;
    double DutPower = 0.0;
    FloatM simData;
    FloatM result;

    FloatS levelAtMaxFreq;

    DUTIO_Data.name = "DUTIO";
    DUTIO_Data.fileName = "/tmp/DUTIO.csv";                  //TODO put RAVEN serial number on here too do it in SAVE_to_File function
    DUTIO_Data.X_DataLabel = "Frequency";
    DUTIO_Data.Y_Data_Size = 2;
    DUTIO_Data.BaseTestId =  0; //49000000;

    //Test Variables
    FloatS LOOffset = 1.101e6;
    FloatS DigitizerSampleRate = 4.096e6;
    UnsignedS DigitizerSampleNumber = 4096;
    FloatS levelPM = -19.0;
    FloatS levelDIG = -19.0;
    FloatS level_1;
    int NumOfAverages = 1;
    PinM pinSrc, pinMsr;
    UnsignedS msrPortModule;
    UnsignedS numBricks = RFDIAG.GetNumBricks();
    FloatS PowerMeasurement, refPowerMeasurement;
    FloatS Frequency;
    RFAutoCalConnectModeM1D AutocalConnectionMode;

    IntS  testPin = 0; //0 is all
                       //   GetCharParameter("DUTIO_RF_RAVEN_PIN",testPin);
    myString = "DUTIO_RF_RAVEN_PIN";
    //TO Remove when GetCharParameter("ExtendedFrequency",bExtendedFrequency); works
    testPin = GetInt_OpVar(myString);

    vector<double> testFrequencyVector;
    testFrequencyVector.clear();    //empty the vector

    RFAutoCalTypeS AutoCalLBType = (using_sim ? RFAutoCalTypeS (RF_AUTOCAL_32) : RF.GetAutoCalLoadBoardType() );

    if(bExtendedFrequency)
    {
        testFrequencyVector.push_back(11.5e9);
        for( double n = RAVENBase::minFrequency; n <= RAVENBase::maxFrequency; n += 100e6 ) testFrequencyVector.push_back(n);
    }

    else //Default test frequencies
    {
        testFrequencyVector.push_back(10.5e9);
        testFrequencyVector.push_back(11.5e9);
        testFrequencyVector.push_back(12.5e9);
        testFrequencyVector.push_back(13.5e9);
        testFrequencyVector.push_back(14.5e9);
        testFrequencyVector.push_back(15.0e9);
    } //else default test freqa

    for( UnsignedS brickIndex = 0, ravenBrickNum = 3-numBricks; brickIndex < numBricks; ++ravenBrickNum, ++brickIndex )
    {
        for( UnsignedS  portModuleNum = 1; portModuleNum <= 4; portModuleNum = portModuleNum + 1 )
        {
            
            for( UnsignedS  portModulePortNum = 1; portModulePortNum <= 2; ++portModulePortNum )
            {

                //get the RAVEN  port number based on brick port mod and port
                //int portNumber = (ravenBrickNum - 1) + (portModuleNum - 1) * 2 + 1; // Raven EA
                int portNumber = (ravenBrickNum - 1) + (portModuleNum - 1) * 2 + (portModulePortNum - 1) * 8 + 1; // RavenHVM
                RAVEN_TRACE("numBricks ",  numBricks)
                RAVEN_TRACE("brickIndex ",  brickIndex)
                RAVEN_TRACE("ravenBrickNum ",  ravenBrickNum)
                RAVEN_TRACE("portModuleNum ",  portModuleNum)
                RAVEN_TRACE("portModuleNum ",  portModulePortNum)
                RAVEN_TRACE("portNumber ",  portNumber)


                pinMsr = dutioPairportNames[portNumber - 1];
                pinSrc =  dutioPortNames[portNumber - 1];
                RAVEN_TRACE("pinMsr ",  pinMsr)
                RAVEN_TRACE("pinSrc ",  pinSrc)

                //select pins to test 0= all or 1..32
                if(testPin != 0 && testPin != portNumber) continue;

                RF.DefineSetup("DUTIO_Setup", pinSrc, RF_SOURCE_CW);
                RF.DefineSetup("DUTIO_Setup", pinMsr, RF_MEASURE);
                RF.ResolveSetup("DUTIO_Setup");

                if(RFDIAG.GetSetupResolved() == false)
                {
                    RAVEN_TRACE("Setup did not resolve", "")
                    continue;
                }
                RF.SetDigitizer(pinMsr, DigitizerSampleRate, DigitizerSampleNumber, 50e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
                RF.Prepare();
                switch( portModuleNum )
                {
                case 1:
                    msrPortModule = 2; break;
                case 2:
                    msrPortModule = 1; break;
                case 3:
                    msrPortModule = 4; break;
                case 4:
                    msrPortModule = 3; break;
                }
                if(!UseLBPowerMeter)
                {
                    if(!using_sim) RF.ConnectAutoCalLoadBoard(pinSrc, pinMsr, RF_AUTOCAL_THRU);
                    TIME.Wait(ALBConnectDelay + 0.050);
                    level_1 = levelDIG; //-47.0;
                }
                else
                {
                    if(!using_sim) RF.ConnectAutoCalLoadBoard(pinSrc, RF_AUTOCAL_POWER_SENSOR);
                    TIME.Wait(ALBConnectDelay);
                    level_1 = levelPM; //-35.0;
                }
                DUTIO_Data.X_Data_Size = 0;
                for( IntS frequencyIndex = 0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex )
                {
                    if(AutoCalLBType != RF_AUTOCAL_32 || testFrequencyVector[frequencyIndex] > 15.0e9) continue;

                    AutocalConnectionMode =  RFDIAG.GetAutoCalLoadBoardConnectionMode(pinSrc, pinMsr);
                    Frequency = testFrequencyVector[frequencyIndex];
                    if(!UseLBPowerMeter)
                    {
                        RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_3, RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_LOW_PASS, 45e6, UTL_VOID);

                        if(AutocalConnectionMode != RF_AUTOCAL_THRU)
                        {
                            if(!using_sim) RF.ConnectAutoCalLoadBoard(pinMsr, pinSrc, RF_AUTOCAL_THRU);
                            TIME.Wait(ALBConnectDelay);
                        }
                        RFDIAG.SetSourcePort(ravenBrickNum, portModuleNum, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_A);

                        RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_3, RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_LOW_PASS, 45e6, UTL_VOID);
                        RFDIAG.SetPortSrc(ravenBrickNum, portModuleNum, RF_PORT_SRC_MODE_A, 0.0, false, portModulePortNum, 0.0);
                        // RFDIAG.SetPortRcv(ravenBrickNum, msrPortModule, RF_PORT_RCV_MODE_SCALAR); WARNING: No such method, need to be removed
                        // RFDIAG.SetPortRcvIF(ravenBrickNum, msrPortModule, RF_PORT_DIPLEXER_7MHZ, 0.0, RF_FILTER_LOW_PASS);
                        RF.Prepare();
                        PowerMeasurement = 0.0;
                        TIME.Wait(ExtSourceDelay);
                        for( int n = 0; n < NumOfAverages; n++ )
                        {
                            RF.StartMeasure(pinMsr);
                            TIME.Wait(0.001);
                            RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBM, RF_DATA_RAW, dataArray, UTL_VOID);
                            PowerMeasurement += dataArray[SITE_1][1101];

                        }
                        PowerMeasurement = PowerMeasurement / NumOfAverages;

                        if(testFrequencyVector[frequencyIndex] == RAVENBase::maxFrequency) levelAtMaxFreq = PowerMeasurement;
                    } //end of if Not PowerSensor

                    else    //LoadBoard power meter
                    {
                        RFDIAG.SetPortSrc(ravenBrickNum, portModuleNum, RF_PORT_SRC_MODE_A, 0.0, false, portModulePortNum, 0.0);

                        level_1 = levelPM;
                        if(AutocalConnectionMode != RF_AUTOCAL_POWER_SENSOR)
                        {
                            if(!using_sim) RF.ConnectAutoCalLoadBoard(pinSrc, RF_AUTOCAL_POWER_SENSOR);
                            TIME.Wait(ALBConnectDelay);
                        }
                        RFDIAG.SetSourcePort(ravenBrickNum, portModuleNum, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_A);

                        DutPower = 0.0;
                        if(!using_sim) RF.MeasureAutoCalLoadBoardPower(pinSrc, FloatM(DutPower), FloatM(testFrequencyVector[frequencyIndex]), result, simData);
                        PowerMeasurement = result[SITE_1];

                        if(testFrequencyVector[frequencyIndex] == RAVENBase::maxFrequency) levelAtMaxFreq = PowerMeasurement;
                    } //else load boar power meter


                    if(frequencyIndex == 0)
                    {
                        refPowerMeasurement = PowerMeasurement;
                        if(!UseLBPowerMeter)
                        {
                            limitString = "DUTIODigitizer_Ref";
                            IO.Print(commentString, "\tDUTIO Ref, Brick %i, Module %i, Src %s, Msr %s, Freq %.3eHz", ravenBrickNum, portModuleNum, dutioPortNames[portNumber - 1], dutioPairportNames[portNumber - 1], (FloatS)testFrequencyVector[frequencyIndex]);
                        }
                        else
                        {
                            limitString = "DUTIO_Ref";
                            IO.Print(commentString, "\tDUTIO Ref, Brick %i, Module %i, Src %s, Freq %.3eHz", ravenBrickNum, portModuleNum, dutioPortNames[portNumber - 1], (FloatS)testFrequencyVector[frequencyIndex]);
                        }

                        testID  = DUTIO_Data.BaseTestId + int(10000.0 * 0);
                        GetTaskLimits(limitString, limitTarget, limitLow, limitHigh, -2.0, -5.0, 0.0);
                        if(using_sim) refPowerMeasurement = limitTarget;
                        DlogBool &= pDatalogger->DLog(testID, dutioPortNames[portNumber - 1], refPowerMeasurement, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits);
                    }

                    else //Not Ref Frequency
                    {

                    if(!UseLBPowerMeter)
                    {
                        DUTIO_Data.name = "DUTIODigitizer";
                        limitString =  "DUTIODigitizerPWL";
                        IO.Print(commentString, "\t%s,Brick %i, Module %i, Src %s, Msr %s, Freq %.2eHz", DUTIO_Data.name, ravenBrickNum, portModuleNum, dutioPortNames[portNumber - 1], dutioPairportNames[portNumber - 1], (FloatS)testFrequencyVector[frequencyIndex]);
                    }

                    else
                    {
                        DUTIO_Data.name = "DUTIO_LBPS";
                        limitString =  "DUTIO_LBPSPWL";
                        IO.Print(commentString, "\t%s,Brick %i, Module %i, Src %s, Freq %.2eHz", DUTIO_Data.name, ravenBrickNum, portModuleNum, dutioPortNames[portNumber - 1], (FloatS)testFrequencyVector[frequencyIndex]);
                    }

                        testID  = DUTIO_Data.BaseTestId +  int(testFrequencyVector[frequencyIndex] / 10e6);
                        rtnBool = GetPWLTaskLimits(limitString, testFrequencyVector[frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);

                        DUTIO_Data.Y_Data[DUTIO_Data.X_Data_Size][0] = limitLow;
                        DUTIO_Data.Y_Data[DUTIO_Data.X_Data_Size][1] = limitHigh;


                        FloatS dlogValue = PowerMeasurement - refPowerMeasurement;
                        if(using_sim) dlogValue = limitTarget;
                        BoolS tmpBool = false;
                        tmpBool = pDatalogger->DLog(testID, dutioPortNames[portNumber - 1], dlogValue, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits);
                        DlogBool &= tmpBool;

                        if(RavenTrace && !tmpBool)
                        {
                            for( int x = 0; x < 1000; x++ )
                            {
                                RF.StartMeasure(pinMsr);
                                TIME.Wait(0.001);
                                RF.ReadFrequencyDomain(pinMsr, RF_LOG_DBM, RF_DATA_RAW, dataArray, UTL_VOID);
                                cout << "RepeatReading: " << dataArray[SITE_1][1101] << endl;
                            }
                        }

                        DUTIO_Data.Y_Data[DUTIO_Data.X_Data_Size][DUTIO_Data.Y_Data_Size] = dlogValue;
                        DUTIO_Data.X_Data[DUTIO_Data.X_Data_Size] = testFrequencyVector[frequencyIndex];
                        DUTIO_Data.X_Data_Size++;
                    }

                    if(tr_sp->reset_flag != EVs_RUN_MODE)    throw std::exception();
                } //for frequency

                IO.Print(commentString, "Br: %d Mod: %d. Port Input A. Receive Port: %d", ravenBrickNum, portModuleNum, portModulePortNum);

                DUTIO_Data.Y_DataLabels[0] = "Low Limit";
                DUTIO_Data.Y_DataLabels[1] = "High Limit";
                DUTIO_Data.Y_DataLabels[DUTIO_Data.Y_Data_Size] = commentString;
                DUTIO_Data.Y_Data_Size++;
                pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer
            } //Port module recieve port index
            pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer

        } //Port Module
    } //Brick

    if(bExtendedFrequency == true)
    {
        PlotDUTData(&DUTIO_Data);
    }
}



/*********************************************************************************/
/***************             Plot data from Struct_SaveData       ****************/
/*********************************************************************************/
void RAVENCheckDUTIO::PlotDUTData(Struct_SaveDUTIOData *SaveData_ptr)
{
    int numPoints = 2048;
    int numParams = 32;
    const int MaxPoints = 4000;
    const int MaxNumParams = 64;

    Struct_SaveDUTIOData testData = *SaveData_ptr;

    if(testData.X_Data_Size > MaxPoints) numPoints = MaxPoints;
    else numPoints = testData.X_Data_Size;


    if(testData.Y_Data_Size > MaxNumParams) numParams = MaxNumParams;
    else numParams = testData.Y_Data_Size + 1;

    StringS1D headers(numParams, "");
    FloatS2D plotData(numPoints, numParams);
    BoolS Persist_Mode = true;
    GNUPlotSV  freqResponsePlot(testData.name, testData.name);

    freqResponsePlot.SetBinaryDataFileMode(false);
    freqResponsePlot.SetPersist(Persist_Mode);
    freqResponsePlot.SetXLabel("Freq (MHz)");
    freqResponsePlot.SetYLabel("dB");

    StringS testString = "test";

    headers[0] = "Freq MHz";
    for( int m = 1; m < numParams; m++ ) headers[m] = testData.Y_DataLabels[m - 1];


    for( int n = 0; n < numPoints; n++ )
    {
        plotData[n][0] = testData.X_Data[n];
        for( int m = 1; m < numParams; m++ )
        {
            plotData[n][m] = testData.Y_Data[n][m - 1];
        }
    }

    freqResponsePlot.PlotXY(plotData, headers);
    //Set breakpoint here
    freqResponsePlot.Close();


    WriteSVArray(plotData, headers, "/tmp/" + testData.name + ".txt");

}

UDSTASK_CLASS(RAVENCheckDUTIO)
