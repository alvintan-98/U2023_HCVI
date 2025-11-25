// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CheckDUTIO.cpp
// Description: RF32 DCV source file
// 

#include "RF32CheckDUTIO.h"
#include "RF32CheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;



void RF32CheckDUTIO::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if ( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    BoolS boolVal=true;
    AddCharParameter ( "DUTIO_RF_USE_LB_PowerSensor", "DUTIO_RF_USE_LB_PowerSensor", BoolS(true) );
    AddCharParameter ( "DUTIO_RF_ENABLE_EXTENDED_CHECK", "DUTIO_RF_ENABLE_EXTENDED_CHECK", BoolS(false));
}

void RF32CheckDUTIO::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if ( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32CheckDUTIO::DCVTaskExecute() // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( !(TaskSetupPassed==true || ContinueOnCheckSetupFail==true) ) return;

    // Basic task attributes
    if ( DCVTrace )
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
	StringS rfTitle = "RF32Check_DUTIO";
	pDatalogger->DLogTestTitle( "RF32Check_DUTIO" );


    StringS OpvarString = "DUTIO_RF_ENABLE_EXTENDED_CHECK";
    bExtendedFrequency = false;
    if( !GetCharParameter("DUTIO_RF_ENABLE_EXTENDED_CHECK",bExtendedFrequency)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bExtendedFrequency = GetBoolOpVar (OpvarString);
    if (TaskTrace) cout << "DUTIO_RF_ENABLE_EXTENDED_CHECK = "<<bExtendedFrequency <<endl;

    OpvarString = "DUTIO_RF_USE_LB_PowerSensor";
    UseLBPowerMeter =true;
    if( !GetCharParameter("DUTIO_RF_USE_LB_PowerSensor",UseLBPowerMeter)) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) UseLBPowerMeter = GetBoolOpVar (OpvarString);



    UnsignedS MaxBricks = RFDIAG.GetNumBricks();
    for (UnsignedS Brinckindex = 1; Brinckindex <=MaxBricks; ++Brinckindex )
        for (UnsignedS ModuleIndex = 1; ModuleIndex <=4; ++ModuleIndex )
            RFDIAG.ResetPort(Brinckindex,ModuleIndex);

    //If the Load Board is available else skip test
     if (RF32Base::AutoCalLbStatus == RF_AUTOCAL_OK )        
        DUTIO();  

    for (UnsignedS Brinckindex = 1; Brinckindex <=MaxBricks; ++Brinckindex )
        for (UnsignedS ModuleIndex = 1; ModuleIndex <=4; ++ModuleIndex )
            RFDIAG.ResetPort(Brinckindex,ModuleIndex);
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CheckDUTIO::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if ( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

//cout << "AutoCalLbStatus  "  << AutoCalLbStatus   <<endl;
    if (AutoCalLbStatus == RF_AUTOCAL_OK ) 
        RF.SetAutoCalLoadBoardExternalSourceOff();
}

void RF32CheckDUTIO::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and 
    // should be used to validate the input values for the characterization parameters.
    if ( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;


    StringS OpvarString = "DUTIO_RF_ENABLE_EXTENDED_CHECK";
    bExtendedFrequency = false;
    if( !GetCharParameter("DUTIO_RF_ENABLE_EXTENDED_CHECK",bExtendedFrequency)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bExtendedFrequency = GetBoolOpVar (OpvarString);
    if (TaskTrace) cout << "DUTIO_RF_ENABLE_EXTENDED_CHECK = "<<bExtendedFrequency <<endl;

    OpvarString = "DUTIO_RF_USE_LB_PowerSensor";
    UseLBPowerMeter =true;
    if( !GetCharParameter("DUTIO_RF_USE_LB_PowerSensor",UseLBPowerMeter)) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) UseLBPowerMeter = GetBoolOpVar (OpvarString);
    if (TaskTrace) cout << "DUTIO_RF_USE_LB_PowerSensor = "<<UseLBPowerMeter <<endl;



}


void RF32CheckDUTIO::DUTIO() 
{ 

    FloatM1D dataArray;
    UnsignedS MaxPinNumber =32;
    StringS myString;
    BoolS rtnBool;


    //Datalog Variables
    StringS limitString,commentString;
    FloatS limitTarget, limitLow, limitHigh;
    FloatS ExTarget, LoTarget, HiTarget;
    int testID;
    UnsignedS numDigits=4;
    double DutPower=0.0;
    FloatM simData;
    FloatM result;

    BoolS firstafter6Ghz;
    FloatS level6Ghz;
    
    DUTIO_Data.name= "DUTIO" ;
    DUTIO_Data.fileName = "/tmp/DUTIO.csv";                  //TODO put RF32 serial number on here too do it in SAVE_to_File function
    DUTIO_Data.X_DataLabel = "Frequency";
    DUTIO_Data.Y_Data_Size=2;
    DUTIO_Data.BaseTestId =  0;//49000000;

    //Test Variables
    FloatS LOOffset = 1.101e6;
    FloatS DigitizerSampleRate = 4.096e6;
    UnsignedS DigitizerSampleNumber = 4096;
    FloatS level_1 =-45.0;
    int NumOfAverages = 1; 
    PinM pinSrc,pinMsr;
    UnsignedS msrPortModule;
    UnsignedS MaxBricks = RFDIAG.GetNumBricks();
    FloatS PowerMeasurement,refPowerMeasurement;
    RF_PORT_SRC_MODE sourceModes = RF_PORT_SRC_MODE_B;
    FloatS Frequency;
    RFAutoCalConnectModeM1D AutocalConnectionMode;
    FloatS ExternalSourcelevel_1;

        IntS  testPin = 0; //0 is all
     //   GetCharParameter("DUTIO_RF_RF32_PIN",testPin);
        myString = "DUTIO_RF_RF32_PIN";
        //TO Remove when GetCharParameter("ExtendedFrequency",bExtendedFrequency); works
        testPin = GetInt_OpVar (myString);

        vector<double> testFrequencyVector;
        testFrequencyVector.clear();    //empty the vector 

        //TODO this needs to be a global and an opvar
        FloatS maxGeneratorFrequency = 8e9;
        RF_AUTOCAL_TYPE AutoCalLBType = RF.GetAutoCalLoadBoardType ();


        if (bExtendedFrequency)
        {
           testFrequencyVector.push_back(1.0e9);
           for (double n = 100e6; n <= maxGeneratorFrequency; n +=100e6)
                testFrequencyVector.push_back(n);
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

            if (maxGeneratorFrequency > 6e9)
            {
                testFrequencyVector.push_back(7.0e9);
                testFrequencyVector.push_back(8.0e9);
            }
        }//else default test freqa

        for (UnsignedS brickIndex = 1; brickIndex <= MaxBricks; ++brickIndex)
        {
            for (UnsignedS  portModuleIndex = 1; portModuleIndex <=4 ;portModuleIndex=portModuleIndex+1)
            {
                if (RFDIAG.GetNumGeneratorOptions() == 1)
                    sourceModes = RF_PORT_SRC_MODE_A;

                for (int inputPort = (UnsignedS)RF_PORT_SRC_MODE_A; inputPort <= (UnsignedS)sourceModes;inputPort=inputPort+1)
                {
                   //Test only one port for the Portmodule B input
                    UnsignedS generatorOption = 1;
                    UnsignedS numPortsTotTest = 4;
                    if (inputPort ==(UnsignedS)RF_PORT_SRC_MODE_B)
                    {
                        generatorOption = 2;
                        numPortsTotTest = 1;
                    }
                    for (UnsignedS  portModulePortIndex = 1; portModulePortIndex <=numPortsTotTest;++portModulePortIndex)
                    {
                        RF.SetAutoCalLoadBoardExternalSourceOff();
                        ResetMuxesAndPorts(); 

                       //get the RF32  port number based on brick port mod and port
                        int portNumber =(brickIndex-1) + (portModuleIndex-1)*2 + (portModulePortIndex-1)*8 +1;
                        pinMsr = GetGabPin(dutioPairportNum[portNumber-1]); 
                        pinSrc = GetGabPin(dutioPortNum[portNumber-1]);
                        //select pins to test 0= all or 1..32
                        if (testPin != 0 && testPin != portNumber) continue;

                        RFDIAG.DefineSetup("DUTIO_Setup", pinSrc, RF_SOURCE_CW,RF_GEN_PER_PORT, generatorOption);
                        RF.DefineSetup("DUTIO_Setup", pinMsr, RF_MEASURE);
                        RF.ResolveSetup("DUTIO_Setup");

                        if( RFDIAG.GetSetupResolved() == false)
                        {
                            if ( TaskTrace) cout<< "Setup did not resolve"<<endl;
                            continue;
                        }
                        RF.SetDigitizer(pinMsr, DigitizerSampleRate, DigitizerSampleNumber, 50e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
                        RF.Prepare();
                        switch (portModuleIndex)
                        {
                            case 1: msrPortModule = 2; break;
                            case 2: msrPortModule = 1; break;
                            case 3: msrPortModule = 4; break;
                            case 4: msrPortModule = 3; break;
                        }
                        if (!UseLBPowerMeter)
                        {
                            RF.ConnectAutoCalLoadBoard (pinSrc,pinMsr,RF_AUTOCAL_THRU);
                            TIME.Wait( ALBConnectDelay + 0.050 );
                            level_1 =-47.0;
                        }
                        else
                        {
                            RF.ConnectAutoCalLoadBoard (pinSrc,RF_AUTOCAL_POWER_SENSOR);
                            TIME.Wait(ALBConnectDelay);
                            level_1 =-35.0;
                        }
                        firstafter6Ghz = true;
                        DUTIO_Data.X_Data_Size=0;
                        for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)
                        {
                            if (AutoCalLBType!=RF_AUTOCAL_32 && testFrequencyVector[frequencyIndex] > 6e9) continue;

                            AutocalConnectionMode =  RFDIAG.GetAutoCalLoadBoardConnectionMode (pinSrc,pinMsr);
                            Frequency = testFrequencyVector[frequencyIndex];
                            if (!UseLBPowerMeter)
                            {
                                RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_4,RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_BAND_PASS, 1.0e6,7.0e6);

                                //Select up to 6Ghz generator or LB 6-8Ghz
                                if (Frequency <= 6e9)
                                {
                                    if (AutocalConnectionMode !=RF_AUTOCAL_THRU)
                                    {
                                        RF.ConnectAutoCalLoadBoard (pinMsr, pinSrc,RF_AUTOCAL_THRU);
                                        TIME.Wait(ALBConnectDelay);
                                    }
                                     RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_1, (RF_PORT_SRC_MODE)inputPort);
                                }
                                
                                else 
                                {

                                    if (firstafter6Ghz)
                                    {
                                        ExternalSourcelevel_1 =-2.0;

                                        if (AutocalConnectionMode !=RF_AUTOCAL_EXTERNAL_SOURCE)
                                        {
                                            RF.SetAutoCalLoadBoardExternalSourceOff();
                                            RF.SetAutoCalLoadBoardExternalSourceOn();
                                            RF.ConnectAutoCalLoadBoard (pinMsr,RF_AUTOCAL_EXTERNAL_SOURCE);
                                            TIME.Wait( ALBConnectDelay );
                                        }
                                        RF.SetAutoCalLoadBoardExternalSource(ExternalSourcelevel_1,6e9);
                                        RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_4,RF_SCALAR, 0.0, 6e9, LOOffset, RF_FILTER_BAND_PASS, 1.0e6,7.0e6);
                                        RFDIAG.SetPortSrc (brickIndex, portModuleIndex,(RF_PORT_SRC_MODE)inputPort, 0.0, false, portModulePortIndex, 0.0);
                                        RFDIAG.SetPortRcvInput(brickIndex, msrPortModule, portModulePortIndex, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
        
                                        RFDIAG.SetPortRcvRF(brickIndex, msrPortModule,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                                        RFDIAG.SetPortRcvIF(brickIndex, msrPortModule,RF_PORT_DIPLEXER_7MHZ,0.0, RF_PORT_FILTER_BP_1MHZ);
                                        RF.Prepare();
                                        PowerMeasurement = 0.0;
                                        TIME.Wait( ExtSourceDelay );
                                        for (int n = 0; n < NumOfAverages;n++)
                                        {

                                            RF.StartMeasure(pinMsr);
                                            RF.ReadFrequencyDomain (pinMsr, RF_LOG_DBM,RF_DATA_RAW, dataArray, UTL_VOID);
                                            PowerMeasurement += dataArray[SITE_1][1101];
                                        }
                                        PowerMeasurement = PowerMeasurement/NumOfAverages;
                                        firstafter6Ghz = false;
                                        ExternalSourcelevel_1 = ExternalSourcelevel_1 + level6Ghz - PowerMeasurement;
                                        if ( TaskTrace) cout << "External Source Level " << ExternalSourcelevel_1  << "\tLevel at 6Ghz " <<level6Ghz << "\tPower Measurement "<<PowerMeasurement <<endl;
                                    }
									if ( TaskTrace) cout << "Setting External Source: Level " << ExternalSourcelevel_1 << "\tFrequency " << testFrequencyVector[frequencyIndex] <<endl;
									RF.SetAutoCalLoadBoardExternalSource(ExternalSourcelevel_1,testFrequencyVector[frequencyIndex]);
                                }
                                
                                RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_4,RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_BAND_PASS, 1.0e6,7.0e6);
                                RFDIAG.SetPortSrc (brickIndex, portModuleIndex,(RF_PORT_SRC_MODE)inputPort, 0.0, false, portModulePortIndex, 0.0);
                                RFDIAG.SetPortRcvInput(brickIndex, msrPortModule, portModulePortIndex, RF_PORT_RCV_MODE_SCALAR, 0.0, false);

                                RFDIAG.SetPortRcvRF(brickIndex, msrPortModule,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                                RFDIAG.SetPortRcvIF(brickIndex, msrPortModule,RF_PORT_DIPLEXER_7MHZ,0.0, RF_PORT_FILTER_BP_1MHZ);
                                RF.Prepare();
                                PowerMeasurement = 0.0;
                                TIME.Wait( ExtSourceDelay );
                                for (int n = 0; n < NumOfAverages;n++)
                                {
                                    RF.StartMeasure(pinMsr);
                                    TIME.Wait(0.001);
                                    RF.ReadFrequencyDomain (pinMsr, RF_LOG_DBM, RF_DATA_RAW,dataArray, UTL_VOID);
                                    PowerMeasurement += dataArray[SITE_1][1101];

                                }
                                PowerMeasurement = PowerMeasurement/NumOfAverages;

                                if(testFrequencyVector[frequencyIndex] == 6e9)
                                   level6Ghz = PowerMeasurement;
                            }//end of if Not PowerSensor

                            else    //LoadBoard power meter
                            {
                               RFDIAG.SetPortSrc (brickIndex, portModuleIndex,(RF_PORT_SRC_MODE)inputPort, 0.0, false, portModulePortIndex, 0.0);

                                //Select up to 6Ghz generator or LB 6-8Ghz
                                if (Frequency <= 6e9)
                                {
                                    level_1 =-17.0;
                                    if (AutocalConnectionMode !=RF_AUTOCAL_POWER_SENSOR)
                                    {
                                        RF.ConnectAutoCalLoadBoard (pinSrc,RF_AUTOCAL_POWER_SENSOR);
                                        TIME.Wait(ALBConnectDelay);
                                    }
                                    RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_1, (RF_PORT_SRC_MODE)inputPort);
                                }
                                else //freq > 6Ghz do nothing
                                {
                                    continue;                    
                                }

                                DutPower=0.0;
                                RF.MeasureAutoCalLoadBoardPower (pinSrc, FloatM(DutPower), FloatM(testFrequencyVector[frequencyIndex]),result,simData);
                                PowerMeasurement = result[SITE_1];

                                if (testFrequencyVector[frequencyIndex] == 6e9)
                                    level6Ghz = PowerMeasurement;
                            }//else load boar power meter


                            if(!UseLBPowerMeter)
                            {
                                DUTIO_Data.name = "DUTIODigitizer";
                                limitString =  "DUTIODigitizerPWL";
                            }
                          
                            else
                            {
                                DUTIO_Data.name = "DUTIO_LBPS";
                                limitString =  "DUTIO_LBPSPWL";
                            }


                            if (frequencyIndex==0)
                            {   
                                refPowerMeasurement = PowerMeasurement;
                             if(!UseLBPowerMeter)
                                 limitString ="DUTIODigitizer_Ref";
                             else
                                limitString="DUTIO_Ref";

                                testID  = DUTIO_Data.BaseTestId + int(10000.0 * 0);
                                GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, -2.0, -5.0, 0.0);
                                if( using_sim ) refPowerMeasurement = limitTarget;
                                IO.Print( commentString,"\tDUTIO Ref,Brick %i,Module %i,Src %s,Msr %s,Freq %.3eHz",brickIndex , portModuleIndex,pinSrc.GetName(),pinMsr.GetName(),(FloatS)testFrequencyVector[frequencyIndex]);
                                DlogBool &= pDatalogger->DLog( testID, pinSrc.GetName(),refPowerMeasurement, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );
                            }

                            else //Not Ref Frequency
                            {
                                testID  = DUTIO_Data.BaseTestId +  int(testFrequencyVector[frequencyIndex]/10e6);  
                                rtnBool = GetPWLTaskLimits(limitString, testFrequencyVector[frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);

                                DUTIO_Data.Y_Data[DUTIO_Data.X_Data_Size][0] = limitLow;     
                                DUTIO_Data.Y_Data[DUTIO_Data.X_Data_Size][1] = limitHigh;

                                if (inputPort == (UnsignedS)RF_PORT_SRC_MODE_A)
                                    IO.Print( commentString,"\t%s,Brick %i, Module %i,Port Input A Src %s, Msr %s, Freq %.2eHz",DUTIO_Data.name,brickIndex , portModuleIndex,pinSrc.GetName(),pinMsr.GetName(),(FloatS)testFrequencyVector[frequencyIndex]);
                                else
                                    IO.Print( commentString,"\t%s,Brick %i, Module %i,Port Input B Src %s, Msr %s, Freq %.2eHz",DUTIO_Data.name,brickIndex , portModuleIndex,pinSrc.GetName(),pinMsr.GetName(),(FloatS)testFrequencyVector[frequencyIndex]);

                                FloatS dlogValue = PowerMeasurement-refPowerMeasurement;
                                if( using_sim ) dlogValue =limitTarget;
                                BoolS tmpBool = false;
                                tmpBool = pDatalogger->DLog( testID, pinSrc.GetName(),dlogValue, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );
                                DlogBool &=tmpBool;


                                    if (TaskTrace && !tmpBool)
                                    {
                                        for (int x = 0; x < 1000;x++)
                                        {
                                            RF.StartMeasure(pinMsr);
                                            TIME.Wait(0.001);
                                            RF.ReadFrequencyDomain (pinMsr, RF_LOG_DBM, RF_DATA_RAW,dataArray, UTL_VOID);
                                            cout<< "RepeatReading: " << dataArray[SITE_1][1101]   <<endl;
                                         }
                                    }








                                DUTIO_Data.Y_Data[DUTIO_Data.X_Data_Size][DUTIO_Data.Y_Data_Size] = dlogValue;     
                                DUTIO_Data.X_Data[DUTIO_Data.X_Data_Size] = testFrequencyVector[frequencyIndex];
                                DUTIO_Data.X_Data_Size++;
                            }

                            if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                        }//for frequency
                        RF.SetAutoCalLoadBoardExternalSourceOff();
                        if (inputPort == (UnsignedS)RF_PORT_SRC_MODE_A)
                            IO.Print(commentString,"Br: %d Mod: %d. Port Input A. Receive Port: %d", brickIndex, portModuleIndex, portModulePortIndex);
                        else
                            IO.Print(commentString,"Br: %d Mod: %d. Port Input B. Receive Port: %d", brickIndex, portModuleIndex, portModulePortIndex);

                        DUTIO_Data.Y_DataLabels[0] = "Low Limit";
                        DUTIO_Data.Y_DataLabels[1] = "High Limit";
                        DUTIO_Data.Y_DataLabels[DUTIO_Data.Y_Data_Size] = commentString;                
                        DUTIO_Data.Y_Data_Size++;
                        pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer
                    }//Port module recieve port index
                    pDatalogger->DLogTestMessage(0, "" ); // add blank line to dataviewer
                }//Port input
            }//Port Module
        }//Brick
        
        if (bExtendedFrequency == true)
        {
            PlotDUTData(&DUTIO_Data);
        }
}



/*********************************************************************************/
/***************             Plot data from Struct_SaveData       ****************/
/*********************************************************************************/
void RF32CheckDUTIO::PlotDUTData (Struct_SaveDUTIOData *SaveData_ptr)
{
int numPoints = 2048;
int numParams =32;    
const int MaxPoints = 4000;
const int MaxNumParams =64;

Struct_SaveDUTIOData testData = *SaveData_ptr;

    if (testData.X_Data_Size > MaxPoints)
     numPoints = MaxPoints;
    else 
     numPoints = testData.X_Data_Size;


    if (testData.Y_Data_Size > MaxNumParams)
     numParams = MaxNumParams;
    else 
     numParams = testData.Y_Data_Size+1;

    StringS1D headers(numParams,"");
    FloatS2D plotData(numPoints,numParams);
    BoolS Persist_Mode = true;
    GNUPlotSV  freqResponsePlot(testData.name, testData.name);

    freqResponsePlot.SetBinaryDataFileMode(false);
    freqResponsePlot.SetPersist(Persist_Mode);
    freqResponsePlot.SetXLabel("Freq (MHz)");
    freqResponsePlot.SetYLabel("dB");
   
    StringS testString = "test";

    headers[0] = "Freq MHz";
    for (int m = 1; m < numParams;m++)
        headers[m] = testData.Y_DataLabels[m-1];


    for (int n = 0; n < numPoints;n++)
    {  
        plotData[n][0]= testData.X_Data[n];                          
        for (int m = 1; m < numParams; m++)
        {
          plotData[n][m]= testData.Y_Data[n][m-1];
        }
    }

    freqResponsePlot.PlotXY(plotData,headers);
    //Set breakpoint here
    freqResponsePlot.Close();


    WriteSVArray(plotData, headers, "/tmp/"+testData.name+".txt");

}

UDSTASK_CLASS(RF32CheckDUTIO)
