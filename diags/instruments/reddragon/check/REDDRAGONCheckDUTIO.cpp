// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCheckDUTIO.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONCheckDUTIO.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                    // for GNUPlotSV

using namespace DCV;
using namespace REDDRAGON;

void REDDRAGONCheckDUTIO::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::InitParams" , "ENTER" )

    BoolS boolVal = true;
    AddCharParameter("DUTIO_RF_ENABLE_EXTENDED_CHECK", "DUTIO_RF_ENABLE_EXTENDED_CHECK", BoolS(false));

    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::InitParams" , "EXIT" )
}

void REDDRAGONCheckDUTIO::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::TaskSetup" , "ENTER" )

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckDUTIO::TaskSetup", "EXIT");
        return;
    }


    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::TaskSetup" , "EXIT" )
}

void REDDRAGONCheckDUTIO::DCVTaskExecute() // Used to execute a Task
{

    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::DCVTaskExecute" , "ENTER" )

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckDUTIO::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    StringS rfTitle = "REDDRAGONCheck_DUTIO";
    pDatalogger->DLogTestTitle("REDDRAGONCheck_DUTIO");


    bExtendedFrequency = false;
    if(!GetCharParameter("DUTIO_RF_ENABLE_EXTENDED_CHECK", bExtendedFrequency)) cout << "Error Getting char Parameter DUTIO_RF_ENABLE_EXTENDED_CHECK"  << endl;
    REDDRAGON_TRACE("DUTIO_RF_ENABLE_EXTENDED_CHECK", bExtendedFrequency)

    UseLBPowerMeter = true;

    //If the Load Board is available else skip test
    if(REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK || using_sim)        DUTIO();

    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::DCVTaskExecute" , "EXIT" )
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCheckDUTIO::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::TaskCleanup" , "ENTER" )


    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::TaskCleanup" , "EXIT" )
}

void REDDRAGONCheckDUTIO::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::UpdateCharParams" , "ENTER" )


    StringS OpvarString = "DUTIO_RF_ENABLE_EXTENDED_CHECK";
    bExtendedFrequency = false;
    REDDRAGON_TRACE("Error Getting char Parameter ",  OpvarString)

    REDDRAGON_TRACE("DUTIO_RF_ENABLE_EXTENDED_CHECK = ", bExtendedFrequency)

    UseLBPowerMeter = true;

    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::UpdateCharParams" , "EXIT" )
}


void REDDRAGONCheckDUTIO::DUTIO()
{
    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::DUTIO" , "ENTER" )

    FloatM1D dataArray;
    const unsigned int MaxPinNumber = 32;
    StringS myString;
    BoolS rtnBool;

    const StringS dmdxPortNames[MaxPinNumber] =     {"Slot20_RF_1","Slot21_RF_2","Slot20_RF_3","Slot21_RF_4","Slot20_RF_5","Slot21_RF_6","Slot20_RF_7","Slot21_RF_8","Slot20_RF_9","Slot21_RF_10","Slot20_RF_11","Slot21_RF_12","Slot20_RF_13","Slot21_RF_14","Slot20_RF_15","Slot21_RF_16","Slot20_RF_17","Slot21_RF_18","Slot20_RF_19","Slot21_RF_20","Slot20_RF_21","Slot21_RF_22","Slot20_RF_23","Slot21_RF_24","Slot20_RF_25","Slot21_RF_26","Slot20_RF_27","Slot21_RF_28","Slot20_RF_29","Slot21_RF_30","Slot20_RF_31","Slot21_RF_32"};
    const StringS dmdxPairportNames[MaxPinNumber] = {"Slot20_RF_3","Slot21_RF_4","Slot20_RF_1","Slot21_RF_2","Slot20_RF_7","Slot21_RF_8","Slot20_RF_5","Slot21_RF_6","Slot20_RF_11","Slot21_RF_12","Slot20_RF_9","Slot21_RF_10","Slot20_RF_15","Slot21_RF_16","Slot20_RF_13","Slot21_RF_14","Slot20_RF_19","Slot21_RF_20","Slot20_RF_17","Slot21_RF_18","Slot20_RF_23","Slot21_RF_24","Slot20_RF_21","Slot21_RF_22","Slot20_RF_27","Slot21_RF_28","Slot20_RF_25","Slot21_RF_26","Slot20_RF_31","Slot21_RF_32","Slot20_RF_29","Slot21_RF_30"};

    const StringS xseriesPortNames[MaxPinNumber] =     {"Slot228_RF_1","Slot229_RF_2","Slot228_RF_3","Slot229_RF_4","Slot228_RF_5","Slot229_RF_6","Slot228_RF_7","Slot229_RF_8","Slot228_RF_9","Slot229_RF_10","Slot228_RF_11","Slot229_RF_12","Slot228_RF_13","Slot229_RF_14","Slot228_RF_15","Slot229_RF_16","Slot228_RF_17","Slot229_RF_18","Slot228_RF_19","Slot229_RF_20","Slot228_RF_21","Slot229_RF_22","Slot228_RF_23","Slot229_RF_24","Slot228_RF_25","Slot229_RF_26","Slot228_RF_27","Slot229_RF_28","Slot228_RF_29","Slot229_RF_30","Slot228_RF_31","Slot229_RF_32"};
    const StringS xseriesPairportNames[MaxPinNumber] = {"Slot228_RF_3","Slot229_RF_4","Slot228_RF_1","Slot229_RF_2","Slot228_RF_7","Slot229_RF_8","Slot228_RF_5","Slot229_RF_6","Slot228_RF_11","Slot229_RF_12","Slot228_RF_9","Slot229_RF_10","Slot228_RF_15","Slot229_RF_16","Slot228_RF_13","Slot229_RF_14","Slot228_RF_19","Slot229_RF_20","Slot228_RF_17","Slot229_RF_18","Slot228_RF_23","Slot229_RF_24","Slot228_RF_21","Slot229_RF_22","Slot228_RF_27","Slot229_RF_28","Slot228_RF_25","Slot229_RF_26","Slot228_RF_31","Slot229_RF_32","Slot228_RF_29","Slot229_RF_30"};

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
    DUTIO_Data.fileName = "/tmp/DUTIO.csv";                  //TODO put REDDRAGON serial number on here too do it in SAVE_to_File function
    DUTIO_Data.X_DataLabel = "Frequency";
    DUTIO_Data.Y_Data_Size = 2;
    DUTIO_Data.BaseTestId =  0; //49000000;

    //Test Variables
    FloatS LOOffset = 1.101e6;
    FloatS DigitizerSampleRate = 4.096e6;
    UnsignedS DigitizerSampleNumber = 4096;
    FloatS levelPM = -47.0;
    FloatS levelDIG = -35.0;
    FloatS level_1;
    int NumOfAverages = 1;
    PinM pinSrc, pinMsr;
    UnsignedS msrPortModule;
    UnsignedS numBricks = RFDIAG.GetNumBricks();
    FloatS PowerMeasurement, refPowerMeasurement;
    FloatS Frequency;
    RFAutoCalConnectModeM1D AutocalConnectionMode;

    IntS  testPin = 0; //0 is all
                       //   GetCharParameter("DUTIO_RF_REDDRAGON_PIN",testPin);
    myString = "DUTIO_RF_REDDRAGON_PIN";
    //TO Remove when GetCharParameter("ExtendedFrequency",bExtendedFrequency); works
    testPin = GetInt_OpVar(myString);

    vector<double> testFrequencyVector;
    testFrequencyVector.clear();    //empty the vector

    //TODO this needs to be a global and an opvar
    FloatS maxGeneratorFrequency = RFDIAG.GetMaxSourceFrequency();
    RF_AUTOCAL_TYPE AutoCalLBType = RF.GetAutoCalLoadBoardType();


    if(bExtendedFrequency)
    {
        testFrequencyVector.push_back(1e9);
        for( double n = 10e6; n <= maxGeneratorFrequency; n += 100e6 ) testFrequencyVector.push_back(n);
    }

    else //Default test frequencies
    {
            testFrequencyVector.push_back(1.0e9);
            testFrequencyVector.push_back(25.0e6); 
            testFrequencyVector.push_back(50.0e6);
            testFrequencyVector.push_back(100.0e6);
            testFrequencyVector.push_back(250.0e6);
            testFrequencyVector.push_back(500.0e6);
            testFrequencyVector.push_back(1.0e9);
            testFrequencyVector.push_back(2.0e9);
            testFrequencyVector.push_back(3.0e9);
            testFrequencyVector.push_back(4.0e9);
            testFrequencyVector.push_back(5.0e9);
            testFrequencyVector.push_back(6.0e9);
            if(maxGeneratorFrequency > 6e9)
            {
                testFrequencyVector.push_back(7.0e9);
                testFrequencyVector.push_back(8.5e9);
            }
    } //else default test freqa

    for( UnsignedS brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)(unsigned)brickNum) == -1)
            continue;

        if(!isBrickSelected(brickNum))
            continue;

        for( UnsignedS  portModuleNum = 1; portModuleNum <= MAX_NUM_PORT_MODULES; ++portModuleNum )
        {
            for( UnsignedS  portModulePortNum = 1; portModulePortNum <= 4; ++portModulePortNum )
            {
                //get the REDDRAGON  port number based on brick port mod and port
                int portNumber = (brickNum - 1) + (portModuleNum - 1) * 2 + (portModulePortNum - 1) * 8 + 1; // Reddragon
                
                if(REDDRAGON_SUPPORT::isRD6() && !REDDRAGON_SUPPORT::isRD6Port(portNumber))
                    continue;
                    
                REDDRAGON_TRACE("numBricks ",  numBricks)
                REDDRAGON_TRACE("brickNum ",  brickNum)
                REDDRAGON_TRACE("portModuleNum ",  portModuleNum)
                REDDRAGON_TRACE("portModulePortNum ",  portModulePortNum)
                REDDRAGON_TRACE("portNumber ",  portNumber)


                pinMsr = dutioPairportNames[portNumber - 1];
                pinSrc =  dutioPortNames[portNumber - 1];
                REDDRAGON_TRACE("pinMsr ",  pinMsr)
                REDDRAGON_TRACE("pinSrc ",  pinSrc)

                //select pins to test 0= all or 1..32
                if(testPin != 0 && testPin != portNumber) continue;

                RF.DefineSetup("DUTIO_Setup", pinSrc, RF_SOURCE_CW);
                RF.DefineSetup("DUTIO_Setup", pinMsr, RF_MEASURE);
                RF.ResolveSetup("DUTIO_Setup");

                if(RFDIAG.GetSetupResolved() == false)
                {
                    REDDRAGON_TRACE("Setup did not resolve", "")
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
                     if (!using_sim) RF.ConnectAutoCalLoadBoard(pinSrc, pinMsr, RF_AUTOCAL_THRU);
                    TIME.Wait(ALBConnectDelay + 0.050);
                    level_1 = levelDIG; //-47.0;
                }
                else
                {
                    if (!using_sim) RF.ConnectAutoCalLoadBoard(pinSrc, RF_AUTOCAL_POWER_SENSOR);
                    TIME.Wait(ALBConnectDelay);
                    level_1 = levelPM; //-35.0;
                }
                DUTIO_Data.X_Data_Size = 0;
                for( IntS frequencyIndex = 0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex )
                {
                    if(AutoCalLBType != RF_AUTOCAL_32 && testFrequencyVector[frequencyIndex] > 8.5e9) continue;

                    AutocalConnectionMode =  RFDIAG.GetAutoCalLoadBoardConnectionMode(pinSrc, pinMsr);
                    Frequency = testFrequencyVector[frequencyIndex];
                    if(!UseLBPowerMeter)
                    {
                        RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_1, RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_LOW_PASS, 45e6, UTL_VOID);

                        if(AutocalConnectionMode != RF_AUTOCAL_THRU)
                        {
                            if (!using_sim) RF.ConnectAutoCalLoadBoard(pinMsr, pinSrc, RF_AUTOCAL_THRU);
                            TIME.Wait(ALBConnectDelay);
                        }
                        //RFDIAG.SetSourcePort(brickNum, portModuleNum, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_A);
                        RFDIAG.SetSource(pinSrc, RF_SRC_PATH_1, level_1, testFrequencyVector[frequencyIndex]);

                        RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_1, RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_LOW_PASS, 45e6, UTL_VOID);
                        RFDIAG.SetPortSrc(brickNum, portModuleNum, RF_PORT_SRC_MODE_A, 0.0, false, portModulePortNum, 0.0);
                        // RFDIAG.SetPortRcv(brickNum, msrPortModule, RF_PORT_RCV_MODE_SCALAR); WARNING: No such method, need to be removed
                        // RFDIAG.SetPortRcvIF(brickNum, msrPortModule, RF_PORT_DIPLEXER_7MHZ, 0.0, RF_FILTER_LOW_PASS);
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

                        if(testFrequencyVector[frequencyIndex] == maxGeneratorFrequency) levelAtMaxFreq = PowerMeasurement;
                    } //end of if Not PowerSensor
                    else    //LoadBoard power meter
                    {
                        RFDIAG.SetPortSrc(brickNum, portModuleNum, RF_PORT_SRC_MODE_A, 0.0, false, portModulePortNum, 0.0);

                        level_1 = levelPM;
                        if(AutocalConnectionMode != RF_AUTOCAL_POWER_SENSOR)
                        {
                            if (!using_sim) RF.ConnectAutoCalLoadBoard(pinSrc, RF_AUTOCAL_POWER_SENSOR);
                            TIME.Wait(ALBConnectDelay);
                        }
                        //RFDIAG.SetSourcePort(brickNum, portModuleNum, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_A);
                        RFDIAG.SetSource(pinSrc, RF_SRC_PATH_1, level_1, testFrequencyVector[frequencyIndex]);

                        DutPower = 0.0;
                        RF.MeasureAutoCalLoadBoardPower(pinSrc, FloatM(DutPower), FloatM(testFrequencyVector[frequencyIndex]), result, simData);
                        PowerMeasurement = result[SITE_1];

                        if(testFrequencyVector[frequencyIndex] == maxGeneratorFrequency) levelAtMaxFreq = PowerMeasurement;
                    } //else load boar power meter


                    if(frequencyIndex == 0)
                    {
                        refPowerMeasurement = PowerMeasurement;
                        if(!UseLBPowerMeter)
                        {
                            limitString = "DUTIODigitizer_Ref";
                            IO.Print(commentString, "\tDUTIO Ref, Brick %i, Module %i, Src %s, Msr %s, Freq %.3eHz", brickNum, portModuleNum, dutioPortNames[portNumber - 1], dutioPairportNames[portNumber - 1], (FloatS)testFrequencyVector[frequencyIndex]);
                        }
                        else
                        {
                            limitString = "DUTIO_Ref";
                            IO.Print(commentString, "\tDUTIO Ref, Brick %i, Module %i, Src %s, Freq %.3eHz", brickNum, portModuleNum, dutioPortNames[portNumber - 1], (FloatS)testFrequencyVector[frequencyIndex]);
                        }

                        testID  = DUTIO_Data.BaseTestId + portNumber * 1e3;
                        GetTaskLimits(limitString, limitTarget, limitLow, limitHigh, -2.0, -5.0, 0.0);
                        if(using_sim) refPowerMeasurement = limitTarget;
                        DlogBool &= pDatalogger->DLog(testID, dutioPortNames[portNumber - 1], refPowerMeasurement, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits);
                    }
                    else //Not Reference Frequency
                    {
                        if(!UseLBPowerMeter)
                        {
                            DUTIO_Data.name = "DUTIODigitizer";
                            limitString =  "DUTIODigitizerPWL";
                            IO.Print(commentString, "\t%s,Brick %i, Module %i, Src %s, Msr %s, Freq %.2eHz", DUTIO_Data.name, brickNum, portModuleNum, dutioPortNames[portNumber - 1], dutioPairportNames[portNumber - 1], (FloatS)testFrequencyVector[frequencyIndex]);
                        }
    
                        else
                        {
                            DUTIO_Data.name = "DUTIO_LBPS";
                            limitString =  "DUTIO_LBPSPWL";
                            IO.Print(commentString, "\t%s,Brick %i, Module %i, Src %s, Freq %.2eHz", DUTIO_Data.name, brickNum, portModuleNum, dutioPortNames[portNumber - 1], (FloatS)testFrequencyVector[frequencyIndex]);
                        }

                        testID  = DUTIO_Data.BaseTestId + portNumber * 1e3 +  int(testFrequencyVector[frequencyIndex] / 10e6);
                        rtnBool = GetPWLTaskLimits(limitString, testFrequencyVector[frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);

                        DUTIO_Data.Y_Data[DUTIO_Data.X_Data_Size][0] = limitLow;
                        DUTIO_Data.Y_Data[DUTIO_Data.X_Data_Size][1] = limitHigh;

                        FloatS dlogValue = PowerMeasurement - refPowerMeasurement;
                        if(using_sim) dlogValue = limitTarget;
                        BoolS tmpBool = false;
                        tmpBool = pDatalogger->DLog(testID, dutioPortNames[portNumber - 1], dlogValue, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits);
                        DlogBool &= tmpBool;

                        DUTIO_Data.Y_Data[DUTIO_Data.X_Data_Size][DUTIO_Data.Y_Data_Size] = dlogValue;
                        DUTIO_Data.X_Data[DUTIO_Data.X_Data_Size] = testFrequencyVector[frequencyIndex];
                        DUTIO_Data.X_Data_Size++;
                    }

                    if(tr_sp->reset_flag != EVs_RUN_MODE)    throw std::exception();
                } //for frequency

                IO.Print(commentString, "Br: %d Mod: %d. Port Input A. Receive Port: %d", brickNum, portModuleNum, portModulePortNum);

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

    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::DUTIO" , "EXIT" )
}

/*********************************************************************************/
/***************             Plot data from Struct_SaveData       ****************/
/*********************************************************************************/
void REDDRAGONCheckDUTIO::PlotDUTData(Struct_SaveDUTIOData *SaveData_ptr)
{
    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::PlotDUTData" , "ENTER" )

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

    REDDRAGON_TRACE( "REDDRAGONCheckDUTIO::PlotDUTData" , "EXIT" )
}

UDSTASK_CLASS(REDDRAGONCheckDUTIO)
