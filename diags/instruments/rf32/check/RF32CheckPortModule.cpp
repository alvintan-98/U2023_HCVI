// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CheckPortModule.cpp
// Description: RF32 DCV source file
// 

#include "RF32CheckPortModule.h"
#include "RF32CheckTestIDRegistry.h"      // for localRegistry[]
#include "DcvDlogControl.h"

using namespace DCV;
using namespace std;


void RF32CheckPortModule::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
  
    // Add Characterization Parameters
    AddCharParameter("PORT_MODULE_ENABLE_ALL_TESTS","PORT_MODULE_ENABLE_ALL_TESTS",BoolS(true));
    AddCharParameter("PORT_MODULE_RF_ENABLE_EXTENDED_CHECK","PORT_MODULE_RF_ENABLE_EXTENDED_CHECK",BoolS(false));
    TestRefFrequency = 1e9;
    AddCharParameter("PORT_MODULE_RF_TEST_FREQUENCY","PORT_MODULE_RF_TEST_FREQUENCY",TestRefFrequency);
    AddCharParameter("PORT_MODULE_CHECK_CPLD","PORT_MODULE_CHECK_CPLD",BoolS(false));
    AddCharParameter("PORT_MODULE_MONITOR_VOLTAGES","PORT_MODULE_MONITOR_VOLTAGES",BoolS(false));
    AddCharParameter("PORT_MODULE_INPUT_CIRCUIT","PORT_MODULE_INPUT_CIRCUIT",BoolS(false));
    AddCharParameter("PORT_MODULE_RECEIVE_CIRCUIT","PORT_MODULE_RECEIVE_CIRCUIT",BoolS(false));
    AddCharParameter("PORT_MODULE_IF_RF","PORT_MODULE_IF_RF",BoolS(false));
    AddCharParameter("PORT_MODULE_LO","PORT_MODULE_LO",BoolS(false));
    AddCharParameter("PORT_MODULE_NOISE","PORT_MODULE_NOISE",BoolS(false));
    AddCharParameter("PORT_MODULE_ISOLATION","PORT_MODULE_ISOLATION",BoolS(false));

    AddCharParameter("PORT_MODULE_FREQUENCY_START","PORT_MODULE_FREQUENCY_START",FloatS(100e6));
    AddCharParameter("PORT_MODULE_FREQUENCY_STOP","PORT_MODULE_FREQUENCY_STOP",FloatS(6e9));
    AddCharParameter("PORT_MODULE_FREQUENCY_STEPSIZE","PORT_MODULE_FREQUENCY_STEPSIZE",FloatS(200e6));

    AddCharParameter("PORT_MODULE_CALIBRATE_PA","PORT_MODULE_CALIBRATE_PA",BoolS(false));
    AddCharParameter("PLOT_DETECTOR5_DATA","PLOT_DETECTOR5_DATA",BoolS(false));


/*
    
    AddCharParameter("PORT_MODULE_NOISE_1MHZ_BP_FILTER","PORT_MODULE_NOISE_1MHZ_BP_FILTER",BoolS(1e6));
    AddCharParameter("PORT_MODULE_NOISE_FILTER","PORT_MODULE_NOISE_FILTER",FloatS(1e6));
    AddCharParameter("PORT_MODULE_NOISE_DIPLEXER","PORT_MODULE_NOISE_DIPLEXER",FloatS(7e6));

*/

  
 }

void RF32CheckPortModule::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}



 

void RF32CheckPortModule::DCVTaskExecute() // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( !(TaskSetupPassed==true || ContinueOnCheckSetupFail==true) ) return;

    GetCharParameters();
    DlogBool = true;

    // Basic task attributes
    if( TaskTrace )
    { 
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }
 
    //Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    ResetMuxesAndPorts();
    AutoCalLBType = RF.GetAutoCalLoadBoardType ();
    if( TaskTrace ) cout <<"LB  Type " << AutoCalLBType <<endl;


    if ( bPortModuleEnableCalibratePA )  PortModule_CalibratePA();   

    //Check the revision number and check the CPLD test registers  ,
    if ( bPortModuleEnableAllTests || bPortModuleEnableCPLDTests )             PortModule_CheckCPLD();          //Check the revision number and check the CPLD test registers  
    if ( bPortModuleEnableAllTests || bPortModuleEnableMonitorTests )          PortModule_CheckMonitors();      //Check the Port module monitors    
    if ( bPortModuleEnableAllTests || bPortModuleEnableInputCircuitTests )     PortModule_InputCircuitTest();   //Check the port module input circuit 

    //Check if LB present 
    if (RF32Base::AutoCalLbStatus == RF_AUTOCAL_OK )
    {
        if ( bPortModuleEnableAllTests || bPortModuleEnableReceiveCircuitTests )   PortModule_ReceiveTest();        //Check recieve circuit 
        if ( bPortModuleEnableAllTests || bPortModuleEnableIFCircuitTests )        PortModule_RF_IF();              //Check IF circuit
        if ( bPortModuleEnableAllTests || bPortModuleEnableLOTests )               PortModule_LO_Circuit();         //Check LO circuit test
        if ( bPortModuleEnableAllTests || bPortModuleEnableNoiseTests )            PortModule_NoiseSource();        //Check Noise source 
        if ( bPortModuleEnableAllTests || bPortModuleEnableIsolationTests )        PortModule_Isolation();          //Check Noise source 
        if ( bPortModuleEnableInterConnect )                                       PortModule_CheckInterConnect();        //Check Noise source 
    }                                


ResetMuxesAndPorts();

}
  



// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CheckPortModule::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
   // if (RF32Base::AutoCalLbStatus == RF_AUTOCAL_OK ) 
       RF.SetAutoCalLoadBoardExternalSourceOff();
}

void RF32CheckPortModule::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and 
    // should be used to validate the input values for the characterization parameters.
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << ":UpdateCharParams()" << endl;

        GetCharParameters(); 
}


void RF32CheckPortModule::PortModule_CalibratePA() 
{ 
PinM datalogpin;
UnsignedS PACurrent = 180;
UnsignedS moduleIndex = 1;



    for(UnsignedS brickIndex = 1; brickIndex <= RFDIAG.GetNumBricks(); ++brickIndex)
    {
        //for datalogging only
        if (brickIndex ==1 )
            datalogpin = GetGabPin(1);
        else
            datalogpin = GetGabPin(2);


        IntS brickTesterBusSlot = RFDIAG.GetBrickSlot( (RF_BRICK)((int)brickIndex) );

        for(UnsignedS PortmoduleIndex = 1; PortmoduleIndex <= 4 ;++PortmoduleIndex)
        {


         switch (PortmoduleIndex)
         {
            case 1:  moduleIndex = 2;
                     break;
            case 2:  moduleIndex = 3;
                     break;
            case 3:  moduleIndex = 5;
                     break;
            case 4:  moduleIndex = 6;
                     break;
            default: moduleIndex = 2;
         }

               
                UnsignedS Offset = 0x10 + moduleIndex;
                StringS boardVersion = SYSTEMDIAG.ReadBoardVersion( brickTesterBusSlot, Offset);
                if (boardVersion >= "30") 
                {
                      PACurrent = 280;   //TODO this needs to be changed to 280mA When driver reports the correct current. MCollins 9/4/2015
                }
                else
                   PACurrent = 180;


            cout <<"Calibrating PA.\tBrick: " << brickIndex << "\tModule: " << PortmoduleIndex << ".\t PA Target Current =  " << PACurrent << "mA" << endl;
            //RFDIAG.CalibratePA(brickIndex,PortmoduleIndex);
            RFDIAG.CalibratePA(brickIndex, PortmoduleIndex,RF_PORT_DIG_POT_1_CH_1);
            //RFDIAG.CalibratePA(brickIndex, PortmoduleIndex,RF_PORT_DIG_POT_1_CH_1,PACurrent);
            cout <<"Calibrating LO.\tBrick: " <<brickIndex << "\tModule: " <<PortmoduleIndex<< endl;
            RFDIAG.CalibratePA(brickIndex, PortmoduleIndex,RF_PORT_DIG_POT_2_CH_1);
            //RFDIAG.CalibratePA(brickIndex, PortmoduleIndex,RF_PORT_DIG_POT_2_CH_1,90);
        }//For module
    }//For Brick
}



//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                  Port module  Check CPLD                                                          
//                  Read CPLD Version Number 
//                  Write/Read CPLD Test Registers
//-------------------------------------------------------------------------------------------------------------------------------------------------------   
void RF32CheckPortModule::PortModule_CheckCPLD() 
{  
    UnsignedS baseTestId = 00000;
    UnsignedS testID;
    UnsignedS RF32_Port_CPLD_Version;
    UnsignedS RF32_Port_test_val_AAAA,RF32_Port_test_val_5555,RF32_Port_test_reg;
    UnsignedS limitTarget, limitLow, limitHigh;
    UnsignedS MaxBricks = RFDIAG.GetNumBricks();
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    IntS numDigits = 3;
    PinM datalogpin;

    StringS rfTitle = "RF32CheckPortModule_CPLD";
    pDatalogger->DLogTestTitle( rfTitle );
    StringS commentString;
    
/*
    "********************************************************" 
    "*************          Check CPLD       ****************" 
    "********************************************************" 
*/
    for(UnsignedS brickIndex = 1; brickIndex <= MaxBricks; ++brickIndex)
    {
        //for datalogging only
        if (brickIndex ==1 )
            datalogpin = GetGabPin(1);
        else
            datalogpin = GetGabPin(2);

        for(UnsignedS PortmoduleIndex = 1; PortmoduleIndex <= 4 ;++PortmoduleIndex)
        {   
            //give same test ID to same measurements in each port
            testID = baseTestId;
            RF32_Port_CPLD_Version = RFDIAG.GetPortCPLDRevision (brickIndex, PortmoduleIndex);
            //CPLD Revision
            if( using_sim ) RF32_Port_CPLD_Version= 1;
            GetTaskLimits ("RF32_Port_CPLD_Version", limitTarget, limitLow, limitHigh, 1, 0, 100);
            IO.Print( commentString,  "RF32_Port_CPLD_Version Brick %d,Module %d ",  brickIndex, PortmoduleIndex );
            DlogBool &= pDatalogger->DLog( testID, datalogpin, RF32_Port_CPLD_Version, limitTarget, limitLow, limitHigh, displayScaling, DLOG_UNIT_INT, commentString, numDigits );

            ++testID;
            RF32_Port_test_val_AAAA = 0xAAAA;
            RFDIAG.WritePortTestRegister (brickIndex, PortmoduleIndex, RF32_Port_test_val_AAAA);
            RF32_Port_test_reg= RFDIAG.ReadPortTestRegister (brickIndex, PortmoduleIndex);
            GetTaskLimits ("RF32_Port_test_val_AAAA", limitTarget, limitLow, limitHigh, 43690, 43690, 43690);
            IO.Print( commentString,  "RF32_Port_test_val_AAAA Brick %d, Module %d ",  brickIndex, PortmoduleIndex );
            if( using_sim ) RF32_Port_test_reg= 43690;
            DlogBool &= pDatalogger->DLog( testID, datalogpin, RF32_Port_test_reg, limitTarget, limitLow, limitHigh, displayScaling, DLOG_UNIT_INT, commentString, numDigits );
           
            ++testID;
            RF32_Port_test_val_5555 = 0x5555;
            RFDIAG.WritePortTestRegister (brickIndex, PortmoduleIndex, RF32_Port_test_val_5555);
            RF32_Port_test_reg= RFDIAG.ReadPortTestRegister (brickIndex, PortmoduleIndex);
            GetTaskLimits ("RF32_Port_test_val_5555", limitTarget, limitLow, limitHigh, 21845, 21845, 21845);
            IO.Print( commentString,"RF32_Port_test_val_5555  Brick %d, Module %d ",  brickIndex, PortmoduleIndex );
            if( using_sim ) RF32_Port_test_reg= 21845;
            DlogBool &= pDatalogger->DLog( testID, datalogpin, RF32_Port_test_reg, limitTarget, limitLow, limitHigh, displayScaling, DLOG_UNIT_INT, commentString, numDigits );




        }// For moduleIndex 
    }// For Brick



//cout <<"Calibrating PA"<< endl;
//RFDIAG.CalibratePA(1,1);







}//PortModule_CheckCPLD




//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                  Port module Monitor Check                                                          
//                  Read each monitor and datalog                                                                    
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CheckPortModule::PortModule_CheckMonitors() // Check CPLD
{
    UnsignedS  MaxBricks = RFDIAG.GetNumBricks();
    IntS baseTestId = 0;
    FloatS WaitTime = 10e-3;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE; 
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE; 
    IntS testID;
    UnsignedS RFModuleIndex;
    IntS numDigits = 3;
    PinM datalogpin;

    FloatS limitTarget, limitLow, limitHigh;
    StringS commentString;
    FloatS    monitorValue;
    struct monitors
    {
        StringS   name;
        StringS units;
        DLOG_UNIT_ENUM  Dlogunits;
    };
    const int MaxMonitors = 22;
    monitors mon[MaxMonitors];
    //these values need to be stuffed from XML file for this task
    mon[0].name = "RF_PORT_DET_1";             mon[0].units = "V";   mon[0].Dlogunits = DLOG_UNIT_VOLT; 
    mon[1].name = "RF_PORT_DET_2";             mon[1].units = "V";   mon[1].Dlogunits = DLOG_UNIT_VOLT;       
    mon[2].name = "RF_PORT_DET_3";             mon[2].units = "V";   mon[2].Dlogunits = DLOG_UNIT_VOLT;
    mon[3].name = "RF_PORT_DET_4";             mon[3].units = "V";   mon[3].Dlogunits = DLOG_UNIT_VOLT;
    mon[4].name = "RF_PORT_DET_5";             mon[4].units = "V";   mon[4].Dlogunits = DLOG_UNIT_VOLT;
    mon[5].name = "RF_PORT_VDD_PA";            mon[5].units = "A";   mon[5].Dlogunits = DLOG_UNIT_AMP; 
    mon[6].name = "RF_PORT_VDD_LO";            mon[6].units = "A";   mon[6].Dlogunits = DLOG_UNIT_AMP;
    mon[7].name = "RF_PORT_TEMP_1";            mon[7].units = "C";   mon[7].Dlogunits = DLOG_UNIT_DEGREE;
    mon[8].name = "RF_PORT_TEMP_2";            mon[8].units = "C";   mon[8].Dlogunits = DLOG_UNIT_DEGREE;
    mon[9].name = "RF_PORT_TEMP_3";            mon[9].units = "C";   mon[9].Dlogunits = DLOG_UNIT_DEGREE;
    mon[10].name = "RF_PORT_TEMP_4";           mon[10].units = "C";  mon[10].Dlogunits = DLOG_UNIT_DEGREE;
    mon[11].name = "RF_PORT_TEMP_5";           mon[11].units = "C";  mon[11].Dlogunits = DLOG_UNIT_DEGREE;     
    mon[12].name = "RF_PORT_P10V_LNA";         mon[12].units = "A";  mon[12].Dlogunits = DLOG_UNIT_AMP;    
    mon[13].name = "RF_PORT_P10V_IF";          mon[13].units = "A";  mon[13].Dlogunits = DLOG_UNIT_AMP;    
    mon[14].name = "RF_PORT_P2_75V";           mon[14].units = "V";  mon[14].Dlogunits = DLOG_UNIT_VOLT;     
    mon[15].name = "RF_PORT_P5V";              mon[15].units = "V";  mon[15].Dlogunits = DLOG_UNIT_VOLT;    
    mon[16].name = "RF_PORT_P10V_LO";          mon[16].units = "A";  mon[16].Dlogunits = DLOG_UNIT_AMP;  
    mon[17].name = "RF_PORT_P3_3V_B2";         mon[17].units = "V";  mon[17].Dlogunits = DLOG_UNIT_VOLT;
    mon[18].name = "RF_PORT_P3_3V_B3";         mon[18].units = "V";  mon[18].Dlogunits = DLOG_UNIT_VOLT;
    mon[19].name = "RF_PORT_P3_3V_B4";         mon[19].units = "V";  mon[19].Dlogunits = DLOG_UNIT_VOLT;
    mon[20].name = "RF_PORT_TEMP_LNA";         mon[20].units = "C";  mon[20].Dlogunits = DLOG_UNIT_DEGREE;
    mon[21].name = "RF_PORT_VDD_PA_V";         mon[21].units = "V";  mon[21].Dlogunits = DLOG_UNIT_VOLT;



    //****************************************************************************************************
    //********************                     Check Monitors                        *********************
    //****************************************************************************************************

    StringS rfTitle = "RF32CheckPortModule_VoltageMonitor";
    pDatalogger->DLogTestTitle( rfTitle );

    //terminate all mux ports
    ResetMuxesAndPorts();


    for(UnsignedS brickIndex = 1; brickIndex <= MaxBricks;++brickIndex)
    {
        if (brickIndex ==1 )
            datalogpin = GetGabPin(1);
        else
            datalogpin = GetGabPin(2);

        for(UnsignedS moduleIndex = 1; moduleIndex <=4 ;++moduleIndex)
        {

            switch (moduleIndex)
            {
               case 1:  RFModuleIndex = 2;
                        break;
               case 2:  RFModuleIndex = 3;
                        break;
               case 3:  RFModuleIndex = 5;
                        break;
               case 4:  RFModuleIndex = 6;
                        break;
               default: RFModuleIndex = 2;
            }

                IntS brickTesterBusSlot = RFDIAG.GetBrickSlot( (RF_BRICK)((int)brickIndex) );
                UnsignedS Offset = 0x10 + RFModuleIndex;
                StringS boardVersion = SYSTEMDIAG.ReadBoardVersion( brickTesterBusSlot, Offset);
                if (boardVersion >= "30") 
                {
                   mon[5].name = "RF_PORT_VDD_PA_BrdRev_30";
                   mon[21].name = "RF_PORT_VDD_PA_V_BrdRev_30";
                }
                else
                {
                   mon[5].name = "RF_PORT_VDD_PA";
                   mon[21].name = "RF_PORT_VDD_PA_V";
                }


            testID = baseTestId;// + brickIndex*1000 + moduleIndex*100;
            for (int monitor = (int)RF_PORT_DETECTOR_1; monitor < (int)RF_PORT_MONITOR_NUM; ++monitor)
            {       
                monitorValue = RFDIAG.ReadPortMonitor (brickIndex, moduleIndex, (RF_PORT_MONITOR)monitor);
                GetTaskLimits (mon[monitor].name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                IO.Print( commentString,  "\t%s , Brick %d Module %d ",mon[monitor].name,  brickIndex, moduleIndex );
                if( using_sim ) monitorValue= limitTarget;

                //disable log to stdf file
                DcvDlogControl::SetStdfEnable(false);
                DlogBool &= pDatalogger->DLog( testID,datalogpin, monitorValue, limitTarget, limitLow, limitHigh, displayScaling, mon[monitor].Dlogunits, commentString, numDigits );    
                ++testID;
                //Enable Log to stdf file.
                DcvDlogControl::SetStdfEnable(true);
                //Enable Log to stdf file.
                DlogBool &= pDatalogger->DLog( testID,datalogpin, monitorValue, limitTarget, -500.0, 500.0, displayScaling, mon[monitor].Dlogunits, commentString, numDigits );
                ++testID;
           } //for monitor
           pDatalogger->DLogTestMessage( 0,""); // add blank line to dataviewer
        }//for moduleIndex
    }//for brickIndex  
}//end of monitor test


 


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                  Port module input circuit test                                                          
//                  Char parameters                                  
//                  Brick: Default is RF32 configuration             
//                  Module: Default 1 thru 4                         
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CheckPortModule::PortModule_InputCircuitTest()
{  

    StringS Path = "/tmp";
    StringS myString;
    StringS commentString = "DLogComment";
    StringS stringValue, stringLow, stringHigh;
    
    FloatS level_1,level_2;
    FloatS dsaStepSize;
    FloatS refLevel;
    FloatS settleTime = 0.0;
    FloatS RefMeasurement;
    FloatS gain;
    FloatS limitTarget,limitHigh,limitLow;

    UnsignedS MaxBricks;
    IntS baseTestId = 0;
    IntS testID; 
    IntS numDigits = 4;
    RF_PORT_SRC_MODE sourceModes = RF_PORT_SRC_MODE_B;

    RFPortMonitorS portDetector;
    char  tempString[50];

    Input_Detectors_Gain.name =  "RF32_Port_Input_Detector_Gain";
    Input_Detectors_Gain.X_DataLabel = "Frequency";
    Input_Detectors_Gain.X_Data_Size =0;
    Input_Detectors_Gain.Y_Data_Size =0;
    Input_Detectors_Gain.BaseTestId = baseTestId;

    Input_Detectors_Offset.name =  "RF32_Port_Input_Detector_Offset";
    Input_Detectors_Offset.X_DataLabel = "Frequency";
    Input_Detectors_Offset.X_Data_Size =0;
    Input_Detectors_Offset.Y_Data_Size =0;
    Input_Detectors_Offset.BaseTestId = baseTestId+10000;

    Input_Detectors.name =  "RF32_Port_Input_Detector";
    Input_Detectors.X_DataLabel = "Frequency";
    Input_Detectors.X_Data_Size =0;
    Input_Detectors.Y_Data_Size =0;
    Input_Detectors.BaseTestId = baseTestId+20000;

    Detector3_Gain.name =  "RF32_Port_Detector3_Gain";
    Detector3_Gain.X_DataLabel = "Frequency";
    Detector3_Gain.X_Data_Size =0;
    Detector3_Gain.Y_Data_Size =0;
    Detector3_Gain.BaseTestId =baseTestId+30000;

    Detector3_Offset.name =  "RF32_Port_Detector3_Offset";
    Detector3_Offset.X_DataLabel = "Frequency";
    Detector3_Offset.X_Data_Size =0;
    Detector3_Offset.Y_Data_Size =0;
    Detector3_Offset.BaseTestId =baseTestId+40000;

    Input_Amplifier.name ="RF32_Port_Input_Amplifier";
    Input_Amplifier.X_DataLabel = "Frequency";
    Input_Amplifier.X_Data_Size =0;
    Input_Amplifier.Y_Data_Size =0;
    Input_Amplifier.BaseTestId =baseTestId+50000;

    Input_DSA.name ="RF32_Port_Input_DSA";
    Input_DSA.X_DataLabel = "Frequency";
    Input_DSA.X_Data_Size =0;
    Input_DSA.Y_Data_Size =0;
    Input_DSA.BaseTestId =baseTestId+60000;

		// DetVsDigDeltaSlope test = baseTestId+70000
		UnsignedS DetVsDigDeltaBaseTestId = baseTestId+70000;

    PinM datalogpin;


    GetTestFrequencies(0.0,Wideband,bExtendedFrequency,freqStartValue,freqStopValue,freqStepValue);
    MaxBricks = RFDIAG.GetNumBricks();


//*******************************************************************************
//************                   Check Input Circuit                *************
//*******************************************************************************

    StringS rfTitle = "RF32CheckPortModule_InputCircuit";
    pDatalogger->DLogTestTitle( rfTitle );

    for (UnsignedS brickIndex = 1; brickIndex <= MaxBricks; ++brickIndex)
    {

        if (brickIndex ==1 )
            datalogpin = GetGabPin(1);
        else
            datalogpin = GetGabPin(2);


        for (UnsignedS  portModuleIndex = 1; portModuleIndex <=4 ;++portModuleIndex)
        {
            portDetector = RF_PORT_DETECTOR_1;
            UnsignedS muxModule = 1;
            if (RFDIAG.GetNumGeneratorOptions() == 1)
                        sourceModes = RF_PORT_SRC_MODE_A;
            
            for (int inputPort = (int)RF_PORT_SRC_MODE_A; inputPort <= (int)sourceModes;inputPort=inputPort+1)
            {

                //***** Get gain and offset of detector ******
                level_1 =  -25.0;
                level_2 = -45.0;

                //set the source
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testRefFrequency, level_1, (RFPortSrcModeS)inputPort);
                RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
                power_1 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, portDetector);

                refLevel = power_1;                                                                               
                //set the source
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testRefFrequency, level_2, (RFPortSrcModeS)inputPort);
                RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
                power_2 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, portDetector);
                logAmpGain = (power_1-power_2)/(level_1-level_2);                         //gain correction for input log amp see AD8318 datasheet
                logAmpOffset = level_1 - power_1/logAmpGain;                              //offset correction for log amp detector 5

                if( TaskTrace ) cout <<"DCV Debug: Detector Reading for  " << level_1 <<" = " << power_1 << " and " << level_2  << " = "   << power_2  <<endl;

                GetTaskLimits (Input_Detectors_Gain.name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                testID  =      Input_Detectors_Gain.BaseTestId    + int(100.0 * inputPort) + int(testRefFrequency/100.0e6);
                IO.Print( commentString,  "\t%s Brick %i Module %i Input %i Freq %.2eHz",Input_Detectors_Gain.name, brickIndex , portModuleIndex,(UnsignedS) inputPort,testRefFrequency );
                if( using_sim ) logAmpGain= limitTarget;
                DlogBool &= pDatalogger->DLog( testID, datalogpin,logAmpGain, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_NONE, commentString, numDigits );

                GetTaskLimits (Input_Detectors_Offset.name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                testID  =Input_Detectors_Offset.BaseTestId +  int(100.0 * inputPort) + int(testRefFrequency/100.0e6);
                IO.Print( commentString,  "\t%s Brick %i Module %i Input %i Freq %.2eHz",Input_Detectors_Offset.name, brickIndex , portModuleIndex,(UnsignedS) inputPort,testRefFrequency );
                if( using_sim ) logAmpOffset= limitTarget;
                DlogBool &= pDatalogger->DLog( testID, datalogpin,logAmpOffset, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_NONE, commentString, numDigits );

                Input_Detectors.X_Data_Size=0;
                for (int frequencyIndex =0; frequencyIndex < testFrequencyVector.size();  frequencyIndex++)                        //Default is 1 frequency (1Ghz)
                {

                    if (testFrequencyVector[frequencyIndex] > 6e9) continue;

                    level_1  = -30.0;
                    //set the source
                    RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_1,(RFPortSrcModeS)inputPort);
                    RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
                    power_3 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, portDetector)/ logAmpGain  + logAmpOffset;
                    //datalog and save data
                    testID = Input_Detectors.BaseTestId  + int(testFrequencyVector[frequencyIndex]/100e6);
                    GetTaskLimits (Input_Detectors.name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                    IO.Print(  commentString, "\t%s Brick %i Module %i Input %i Freq %.2eHz", Input_Detectors.name,  brickIndex, portModuleIndex,(UnsignedS) inputPort,(FloatS)testFrequencyVector[frequencyIndex] );

                    //widen limits if frequency sweeep
                    if (bPlotData)
                    {
                       GetPWLTaskLimits(Input_Detectors.name, testFrequencyVector[frequencyIndex], limitTarget, limitLow, limitHigh,0.0, 0.0, 0.0);
                    }
                    if( using_sim ) power_3= limitTarget;
                    DlogBool &= pDatalogger->DLog( testID,datalogpin,  power_3,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits );

                    Input_Detectors.Y_Data[Input_Detectors.X_Data_Size][Input_Detectors.Y_Data_Size] = power_3;
                    Input_Detectors.X_Data[Input_Detectors.X_Data_Size] = testFrequencyVector[frequencyIndex];
                    Input_Detectors.X_Data_Size++;

                    RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);

                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();


                }//frequency
      
                IO.Print(commentString,"\t%s Brick %i Module %i Input %d",Input_Detectors.name, brickIndex, portModuleIndex,(UnsignedS)inputPort);
                Input_Detectors.Y_DataLabels[Input_Detectors.Y_Data_Size] = commentString;               
                Input_Detectors.Y_Data_Size++;

                /******************************************************************************************/
                /***     Test input DSA's                                                               ***/
                /***     Increase generator  level with decreased DSA level                            ***/
                /******************************************************************************************/

                Input_DSA.X_Data_Size=0;
                level_1  = -25.0;
                for (int frequencyIndex =0; frequencyIndex < testFrequencyVector.size();  frequencyIndex++)                       //Default is 1 frequency (1Ghz)
                {   
                    if (testFrequencyVector[frequencyIndex] > 6e9) continue;
                    dsaStepSize =4.0;   //only 0,4,8 used by calibration
                    for (double dsaValue = 0.0; dsaValue <32.0; dsaValue += dsaStepSize)                                             //tests every combination, may need to just test bits for speed
                    {
                        RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_1+dsaValue, (RFPortSrcModeS)inputPort);
                        RFDIAG.SetPortSrcInputDSA (brickIndex, portModuleIndex, (RFPortSrcModeS)inputPort, dsaValue);
                        power_3 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, portDetector)/ logAmpGain  + logAmpOffset; 
                        
                        if (dsaValue ==0.0)
                            RefMeasurement = power_3;
                        power_3 = power_3 - RefMeasurement + dsaValue;    


                        if( TaskTrace ) cout <<"DCV Debug: Generator Level  " << level_1+dsaValue <<" = " << power_3 << " for Dsa Level " << dsaValue  <<"dB" << endl;

                        //save only last DSA data
                        GetTaskLimits (Input_DSA.name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                        //use value that DSA is set to as target,target from XML file is not used
                        limitTarget = dsaValue;    
                        testID =  Input_DSA.BaseTestId + int(100.0 * level_1+dsaValue) + int(testFrequencyVector[frequencyIndex]/100.0e6);
                        IO.Print( commentString,  "\t%s Brick %i Module %i Input %i Freq %.2eHz", Input_DSA.name, brickIndex, portModuleIndex, (UnsignedS)inputPort,(FloatS)testFrequencyVector[frequencyIndex] );

                        //widen limits if extended frequencies
                        if( using_sim ) power_3 = dsaValue;
                        if (bPlotData)
                            DlogBool &= pDatalogger->DLog( testID, datalogpin, power_3, dsaValue, 0.8*(dsaValue-limitLow), 1.2 * (dsaValue+limitHigh), DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
                        else
                            DlogBool &= pDatalogger->DLog( testID,datalogpin, power_3, dsaValue, dsaValue-limitLow, dsaValue+limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );

                        IO.Print( commentString,  "\t%s Brick %i Module %i Input %i", Input_DSA.name, brickIndex, portModuleIndex, (UnsignedS)inputPort );
                        
                        Input_DSA.Y_Data[Input_DSA.X_Data_Size][Input_DSA.Y_Data_Size] = power_3;   
                        Input_DSA.X_Data[Input_DSA.X_Data_Size] = testFrequencyVector[frequencyIndex];
                        Input_DSA.X_Data_Size++;
                    } //dsaValue

                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                }
                //reset the level on the DSA
                RFDIAG.SetPortSrcInputDSA (brickIndex, portModuleIndex, (RFPortSrcModeS)inputPort, 0.0);
                Input_DSA.Y_DataLabels[Input_DSA.Y_Data_Size] = commentString;                
                Input_DSA.Y_Data_Size++;


                /******************************************************************************************/
                /***     Input Amplifier Test                                                           ***/
                /***     Check only once                                                                ***/
                /***     Set level to level_3 (-25dB) measure power with detector 3                     ***/
                /***     (power_3) //switch in amplifier and measure power with detector 3              ***/
                /***     (power_4)* //Gain of amplifier = power_8dB -power_7dB  (> 15dB)                ***/
                /******************************************************************************************/
                
                if( TaskTrace ) cout <<"DCV Debug:Detector 3 Number of Test Frequencies "<<  testFrequencyVector.size()   <<endl; 
                if ((RFPortSrcModeS)inputPort == RF_PORT_SRC_MODE_A)
                {   
                    level_1=  -15.0;
                    level_2= -35.0;


                    //***** Get gain and offset of detector ******
                    RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testRefFrequency, level_1, RF_PORT_SRC_MODE_A);
                    RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_A, 0.0, false);
                    power_1 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_3);

                    RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testRefFrequency, level_2, RF_PORT_SRC_MODE_A);
                    RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_A, 0.0, false);
                    power_2 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_3); 
                    FloatS pathLoss = 5.0 * 0.85; //0.85 db per switch
                    logAmpRefGain = (power_1-power_2)/((level_1-pathLoss) -(level_2-pathLoss));     //adjust for 5 switchlosses in path                
                    logAmpRefOffset = (level_1-pathLoss)- power_1/logAmpGain;         
                    gain = power_4-power_3;

                    Detector3_Gain.X_Data_Size=0;
                    Detector3_Offset.X_Data_Size=0;
                    FloatS RefGain;
                    FloatS RefOffset;
                    for (int frequencyIndex =0; frequencyIndex < testFrequencyVector.size();  frequencyIndex++)                       //Default is 1 frequency (1Ghz)
                    {
                            
                        if( TaskTrace ) cout <<"DCV Debug:Detector 3 Test Frequency "<<  testFrequencyVector[frequencyIndex]    <<endl; 

                        if (testFrequencyVector[frequencyIndex] > 6e9) continue;
                        //***** Get gain and offset of detector ******
                        RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_A);
                        RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_A, 0.0, false);
                        power_1 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_3);
    
                        RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_2, RF_PORT_SRC_MODE_A);
                        RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_A, 0.0, false);
                        power_2 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_3); 
                        FloatS pathLoss = 5.0 * 0.85; //0.85 db per switch
                        logAmpGain = (power_1-power_2)/((level_1-pathLoss) -(level_2-pathLoss));     //adjust for 5 switchlosses in path                
                        logAmpOffset = (level_1-pathLoss)- power_1/logAmpGain;         
                        gain = power_4-power_3;
                        
                        //datalog                     
                        testID  = Detector3_Gain.BaseTestId + int(100.0 * inputPort) + int(testFrequencyVector[frequencyIndex]/100.0e6);
                        GetTaskLimits (Detector3_Gain.name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                        IO.Print( commentString,  "\t%s  Brick %i Module %i Input %i  Freq %.2eHz",Detector3_Gain.name, brickIndex , portModuleIndex,(UnsignedS) inputPort,(FloatS)testFrequencyVector[frequencyIndex] );
                        
                        if (bPlotData)
                        {
                            limitLow = 1.2 * limitLow;
                            limitHigh = 0.8 * limitHigh;
                        }
                        if( using_sim ) logAmpGain= limitTarget;
                        DlogBool &= pDatalogger->DLog( testID, datalogpin,logAmpGain, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_NONE, commentString, numDigits );

                        testID  = Detector3_Offset.BaseTestId  + int(100.0 * inputPort) + int(testFrequencyVector[frequencyIndex]/100.0e6);
                        GetTaskLimits (Detector3_Offset.name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                        IO.Print( commentString,  "\t%s  Brick %i Module %i Input %i Freq %.2eHz ",Detector3_Offset.name, brickIndex , portModuleIndex,(UnsignedS) inputPort,(FloatS)testFrequencyVector[frequencyIndex] );

                        //Widen Limits if extended frequency
                        if (bPlotData)
                        {
                            limitLow = 0.7 * limitLow;
                            limitHigh = 1.3 * limitHigh;
                        }
                        if( using_sim ) logAmpOffset= limitTarget;
                        DlogBool &= pDatalogger->DLog( testID,datalogpin,logAmpOffset, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_NONE, commentString, numDigits );

                        //save data
                        Detector3_Gain.Y_Data[Detector3_Gain.X_Data_Size][Detector3_Gain.Y_Data_Size] = logAmpGain;
                        Detector3_Gain.X_Data[Detector3_Gain.X_Data_Size] = testFrequencyVector[frequencyIndex];
                        Detector3_Gain.X_Data_Size++;

                        Detector3_Offset.Y_Data[Detector3_Offset.X_Data_Size][Detector3_Offset.Y_Data_Size] = logAmpOffset;
                        Detector3_Offset.X_Data[Detector3_Offset.X_Data_Size] = testFrequencyVector[frequencyIndex];
                        Detector3_Offset.X_Data_Size++;


                        if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                    }//for frequency detector 3

                    IO.Print(commentString,"\t%s Brick %i Module %i Input %i ",Detector3_Gain.name, brickIndex, portModuleIndex,(UnsignedS)inputPort);
                    Detector3_Gain.Y_DataLabels[Detector3_Gain.Y_Data_Size] = commentString;                
                    Detector3_Gain.Y_Data_Size++;

                    IO.Print(commentString,"\t%s Brick %i Module %i Input %i ",Detector3_Offset.name, brickIndex, portModuleIndex,(UnsignedS)inputPort);
                    Detector3_Offset.Y_DataLabels[Detector3_Offset.Y_Data_Size] = commentString;           
                    Detector3_Offset.Y_Data_Size++;







                    //Get referwnce gain and offset of Detector 3 for amplifier test
                    level_1=  -15.0;
                    level_2= -35.0;
                    RFDIAG.SetSourcePort(brickIndex, portModuleIndex, 1e9, level_1, RF_PORT_SRC_MODE_A);
                    RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_A, 0.0, false);
                    power_1 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_3);

                    RFDIAG.SetSourcePort(brickIndex, portModuleIndex, 1e9, level_2, RF_PORT_SRC_MODE_A);
                    RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_A, 0.0, false);
                    power_2 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_3); 
                    pathLoss = 5.0 * 0.85; //0.85 db per switch
                    RefGain = (power_1-power_2)/((level_1-pathLoss) -(level_2-pathLoss));     //adjust for 5 switchlosses in path                
                    RefOffset = (level_1-pathLoss)- power_1/logAmpGain;         
                    gain = power_4-power_3;


                    level_1 =-25.0;   
                    Input_Amplifier.X_Data_Size=0;                    
                    if( TaskTrace ) cout <<"DCV Debug:Input Amplifier number of Frequencies "<< testFrequencyVector.size()    <<endl; 
                    for (int frequencyIndex =0; frequencyIndex < testFrequencyVector.size();  frequencyIndex++)                       //Default is 1 frequency (1Ghz)
                    {   
                        
                        if( TaskTrace ) cout <<"DCV Debug:Input Amplifier Test Frequency "<<  testFrequencyVector[frequencyIndex]    <<endl; 
                        if (testFrequencyVector[frequencyIndex] > 6e9) continue;
                        //Amplifer off
                        
                        if( TaskTrace ) cout <<"DCV Debug:Input Amplifier Setting Source "<< endl; 
                        RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_A);

                        if( TaskTrace ) cout <<"DCV Debug:Input Amplifier Setting Source Port input"<< endl; 
                        RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, (RFPortSrcModeS)inputPort, 0.0, false);
                        
                        if( TaskTrace ) cout <<"DCV Debug:Input Amplifier Reading Monitor "<< endl; 
                        power_3 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_3);

                        
                        if( TaskTrace ) cout <<"DCV Debug:Input Amplifier detector Gain "<< RefGain  << "Detector Offset "<<RefOffset  <<endl; 
                        power_3 = power_3/ RefGain  + RefOffset;
                        if( TaskTrace ) cout <<"DCV Debug:Input Amplifier off reading "<<  power_3    <<endl; 

                        //Amplifier on
                        RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_A);
                        RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, (RFPortSrcModeS)inputPort, 0.0, true);
                        power_4 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_3)/ RefGain  + RefOffset; 
                        if( TaskTrace ) cout <<"DCV Debug:Input Amplifier on reading "<<  power_4    <<endl; 

                        gain = power_4-power_3;
                        if( TaskTrace ) cout <<"DCV Debug:Input Amplifier gain  "<<  gain  <<endl; 


                        GetTaskLimits (Input_Amplifier.name, limitTarget, limitLow, limitHigh, 16.5, 15.5, 17.5);
                        //datalog and save data
                        testID  = Input_Amplifier.BaseTestId  + int(100.0 * inputPort) + int(testFrequencyVector[frequencyIndex]/100.0e6);
                        IO.Print( commentString,  "\t%s Brick %i Module %i Input %i Freq %.2eHz",Input_Amplifier.name, brickIndex , portModuleIndex,(UnsignedS) inputPort,(FloatS)testFrequencyVector[frequencyIndex] );
                        if (bPlotData)
                        {
                            limitLow = 0.8 * limitLow;
                            limitHigh = 1.2 * limitHigh;
                        }

                        if( using_sim ) gain= limitTarget;
                        DlogBool &= pDatalogger->DLog( testID,datalogpin,gain, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );

                        IO.Print( commentString,  "\t%s Brick %i Module %i Input %i",Input_Amplifier.name, brickIndex , portModuleIndex,(UnsignedS) inputPort );
                        //save data
                        Input_Amplifier.Y_Data[Input_Amplifier.X_Data_Size][Input_Amplifier.Y_Data_Size] = gain;
                        Input_Amplifier.X_Data[Input_Amplifier.X_Data_Size] = testFrequencyVector[frequencyIndex];
                        Input_Amplifier.X_Data_Size++;

                        if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                    }//frequency
                    Input_Amplifier.Y_DataLabels[Input_Amplifier.Y_Data_Size] = commentString;                 
                    Input_Amplifier.Y_Data_Size++;
                }//if inputport
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testRefFrequency, -100.0, (RFPortSrcModeS)inputPort);
                portDetector = RF_PORT_DETECTOR_2;
                muxModule =2;
            }//for inputport
            pDatalogger->DLogTestMessage( 0,""); // add blank line to dataviewer
        }//for portModuleIndex
    }// For brickIndex

    if (bPlotData == true)
    {       
        PlotData (&Input_Detectors,"");
        PlotData (&Detector3_Gain,"");
        PlotData (&Detector3_Offset,"");
        PlotData (&Input_DSA,"dB");
        PlotData (&Input_Amplifier,"dB");
    }



} //End of input section test


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//             Port Module Recieve Input Circuit test           
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CheckPortModule::PortModule_ReceiveTest()
{
    FloatS level_1,level_2;
    FloatS dsaStepSize;
    FloatS LOOffset;
    FloatS gain;
    FloatM1D dataArray1;
    FloatM1D dataArray2;
    FloatS limitTarget,limitLow,limitHigh;

    //Digitizer measure parameters
    FloatS digSampleRate =  4.096e6;
    UnsignedS numOfsamples =4096;
    UnsignedS sampleBin =1101;

    StringS limitString;
    UnsignedS MaxBricks = RFDIAG.GetNumBricks();
    UnsignedS MaxPinNumber = 32;
    IntS numDigits = 4;
    IntS DSAIndex=0;
    IntS srcModule=1;
    IntS portNum;
    IntS srcPortModule;

    UnsignedS testID;
    UnsignedS baseTestId = 0;

    BoolS bSaveData;

   // char  tempString[50]; 
    PinM pinSrc;
    PinM pinMsr;

    StringS commentString;
    StringS tempString;
    char  tempChar[50];

    RFAutoCalConnectModeM1D AutocalConnectionMode;

    PowerMeter.name = "RF32_Port_Power_Meter";
    PowerMeter.X_DataLabel = "Frequency";
    PowerMeter.Y_Data_Size =0;
    PowerMeter.BaseTestId =baseTestId+10000;

    CouplerIncident.name = "RF32_Port_CouplerIncident";
    CouplerIncident.X_DataLabel = "Frequency";
    CouplerIncident.X_Data_Size =0;
    CouplerIncident.Y_Data_Size =0;
    CouplerIncident.BaseTestId =baseTestId+20000;

    CouplerReflected.name = "RF32_Port_CouplerReflected";
    CouplerReflected.X_DataLabel = "Frequency";
    CouplerIncident.X_Data_Size =0;
    CouplerReflected.Y_Data_Size =0;
    CouplerReflected.BaseTestId =baseTestId+30000;

    CouplerRatioIncRef.name = "RF32_Port_CouplerRatioIncRef";
    CouplerRatioIncRef.X_DataLabel = "Frequency";
    CouplerRatioIncRef.X_Data_Size =0;
    CouplerRatioIncRef.Y_Data_Size =0;
    CouplerRatioIncRef.BaseTestId =baseTestId+40000;

    InputReceive_DSA.name = "RF32_Port_InputReceive_DSA";
    InputReceive_DSA.X_DataLabel = "Frequency";
    InputReceive_DSA.X_Data_Size =0;
    InputReceive_DSA.Y_Data_Size =0;
    InputReceive_DSA.BaseTestId =baseTestId+50000;

    InputRecieve_Amplifier.name = "RF32_Port_InputRecieve_Amplifier";
    InputRecieve_Amplifier.X_DataLabel = "Frequency";
    InputRecieve_Amplifier.X_Data_Size =0;
    InputRecieve_Amplifier.Y_Data_Size =0;
    InputRecieve_Amplifier.BaseTestId =baseTestId+60000;


    CouplerDSA.name = "RF32_Port_Coupler-DSA";
    CouplerDSA.X_DataLabel = "DSA Level";
    CouplerDSA.X_Data_Size =0;
    CouplerDSA.Y_Data_Size =0;
    CouplerDSA.BaseTestId =baseTestId+70000;

    GetTestFrequencies(0.0,Wideband,bExtendedFrequency,freqStartValue,freqStopValue,freqStepValue);


//*******************************************************************************
//*********************     Check Port Receive Circuit  *************************
//*******************************************************************************

    StringS rfTitle = "RF32CheckPortModule_ReceiveCircuit";
    pDatalogger->DLogTestTitle( rfTitle );
    MaxBricks = RFDIAG.GetNumBricks();
    for (UnsignedS brickIndex = 1; brickIndex <= MaxBricks; ++brickIndex)
    {
        for (UnsignedS  portModuleIndex = 1; portModuleIndex <=4 ;portModuleIndex=portModuleIndex+1)
        {
            for (UnsignedS  portModulePortIndex = 1; portModulePortIndex <=4 ;++portModulePortIndex)
            {
                if (AutoCalLBType == RF_AUTOCAL_32 )
                    RF.SetAutoCalLoadBoardExternalSourceOff();

                ResetMuxesAndPorts(); 
                for( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
                    for (UnsignedS mux = 1; mux <= 2; ++mux  )
                    {
                        RFDIAG.ResetMux(brickNum,mux);
                        RFDIAG.SetSourceMux (brickNum, mux,offGeneratorFrequency, minGeneratorLevel,RF_MUX_ISOLATED);
        
                    }

                //get the RF32  port number based on brick port mod and port
                portNum =(brickIndex-1) + (portModuleIndex-1)*2 + (portModulePortIndex-1)*8 +1;
                pinMsr = GetGabPin( ports[portNum-1]);
                pinSrc = GetGabPin( pairports[portNum-1]);

                
                RF.DefineSetup("TestSetup", pinSrc, RF_SOURCE_CW);  
                RF.DefineSetup("TestSetup",pinMsr, RF_MEASURE);
                RF.ResolveSetup("TestSetup");
                
                switch (portModuleIndex)
                {
                    case 1:srcPortModule = 2; break;
                    case 2:srcPortModule = 1; break;
                    case 3:srcPortModule = 4; break;
                    case 4:srcPortModule = 3; break;
                }

                vector<double> incidentVector;
                incidentVector.clear();
                float incident,reflected;

                CouplerIncident.X_Data_Size =0;
                CouplerReflected.X_Data_Size =0;
                PowerMeter.X_Data_Size =0;
                CouplerRatioIncRef.X_Data_Size =0;
                CouplerDSA.X_Data_Size =0;
                //this connection is for 50 Ohm load
                RF.ConnectAutoCalLoadBoard (pinMsr ,RF_AUTOCAL_POWER_SENSOR);
                TIME.Wait(ALBConnectDelay);

                for (int frequencyIndex =0; frequencyIndex < testFrequencyVector.size();  frequencyIndex++)                 //Normal is 1 frequency (1Ghz)
                {
                    if (testFrequencyVector[frequencyIndex] > 6e9) continue;
                    level_1=-30.0; 
                    //double DutPower;
                    FloatM simData;
                    FloatM powerMeterReading;
                    simData = 0.0;
                    //DutPower = 0.0;

                    LOOffset = 1.101e6;

                    //Test DSA using coupler
                    dsaStepSize = 1.0;
                    FloatS dsaValue =0;
                    //for (FloatS dsaValue = 32.0; dsaValue >=0.0; dsaValue -= dsaStepSize)                   
                    {
                        if( TaskTrace ) cout <<"DCV Debug:Coupler Incident "<<endl; 
                        RF.SetMeasureUser(pinMsr, RF_INCIDENT, 0.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_BAND_PASS, 1.0e6,7.0e6);
                        RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_A);
                        RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, portModulePortIndex, RF_PORT_RCV_MODE_INCIDENT, dsaValue, false);
                        RFDIAG.SetPortSrc (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_A, 0.0, false, portModulePortIndex, dsaValue);
    
                        RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                        RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex,RF_PORT_DIPLEXER_7MHZ,0.0, RF_PORT_FILTER_BP_1MHZ);
                        
                        if( TaskTrace ) cout <<"DCV Debug:Coupler Incident   GetMeasure_dbM"<<endl; 
                        incident =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);
                        if( TaskTrace ) cout <<"DCV Debug:Coupler Incident   GetMeasure_dbM result = "<<incident<<endl;
    
                        CouplerDSA.Y_Data[ CouplerDSA.X_Data_Size][CouplerDSA.Y_Data_Size] = incident;
                        CouplerDSA.X_Data[ CouplerDSA.X_Data_Size] = dsaValue;
                        CouplerDSA.X_Data_Size++;
    
                        //power meter
                        if (UsePowerMeter==true) 
                        {
                            RF.MeasureAutoCalLoadBoardPower (pinMsr, FloatM(level_1-dsaValue), FloatM(testFrequencyVector[frequencyIndex]),powerMeterReading,simData);
                            PowerMeter.Y_Data[ PowerMeter.X_Data_Size][PowerMeter.Y_Data_Size] = (double)powerMeterReading[SITE_1];
                            PowerMeter.X_Data[ PowerMeter.X_Data_Size] = dsaValue;
                            PowerMeter.X_Data_Size++;
                            cout << "DSA Test Value " <<dsaValue   <<"\t Incident Coupler " << incident <<"   ,Power Meter ," << powerMeterReading<< endl;
                        }
                    }//Coupler DSA  test


                    //datalog and save data
                    incidentVector.push_back(incident);
                    testID  = CouplerIncident.BaseTestId +  int(testFrequencyVector[frequencyIndex]/100.0e6);
                    if (bExtendedFrequency)
                        limitString = "NoLimitsdB";
                    else
                        limitString = CouplerIncident.name;
                    GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 0, 0, 0);
                    IO.Print( commentString,  "\t%s Brick %i Module %i Src %s Rec %s Freq %.2eHz ",CouplerIncident.name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );

                    if( using_sim ) incident= limitTarget;
                    DlogBool &= pDatalogger->DLog( testID, pinMsr,incident, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );

                    CouplerIncident.Y_Data[ CouplerIncident.X_Data_Size][CouplerIncident.Y_Data_Size] = incident;
                    CouplerIncident.X_Data[ CouplerIncident.X_Data_Size] = testFrequencyVector[frequencyIndex];
                    CouplerIncident.X_Data_Size++;

                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                }//for frequency

                ResetMuxesAndPorts(); 

                for( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
                    for (UnsignedS mux = 1; mux <= 2; ++mux  )
                    {
                        RFDIAG.ResetMux(brickNum,mux);
                        RFDIAG.SetSourceMux (brickNum, mux,offGeneratorFrequency, minGeneratorLevel,RF_MUX_ISOLATED);
        
                    }
 
                RF.ConnectAutoCalLoadBoard (pinMsr, pinSrc,RF_AUTOCAL_THRU);
                TIME.Wait(ALBConnectDelay);
                for (int frequencyIndex =0; frequencyIndex < testFrequencyVector.size();  frequencyIndex++)                 //Normal is 1 frequency (1Ghz)
                {
                    //reflected
                    RF.SetMeasureUser(pinMsr, RF_REFLECTED, -30.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_BAND_PASS, 1.0e6,200.0e6);

                    if ( testFrequencyVector[frequencyIndex] > 6e9) continue;
                    //Select up to 6Ghz generator or LB 6-8Ghz
                    PortModuleSetSource(brickIndex,srcPortModule,pinSrc,pinMsr, testFrequencyVector[frequencyIndex],level_1,RF_PORT_SRC_MODE_A,portModulePortIndex );

                    RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, portModulePortIndex, RF_PORT_RCV_MODE_REFLECTED, 0.0, false);
                    RFDIAG.SetPortRcvRF(brickIndex,  portModuleIndex, false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                    RFDIAG.SetPortRcvIF(brickIndex,  portModuleIndex, RF_PORT_DIPLEXER_7MHZ, 0.0, RF_PORT_FILTER_BP_1MHZ);
                    reflected =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);

                    //datalog and save data
                    testID  = CouplerReflected.BaseTestId + int(testFrequencyVector[frequencyIndex]/100.0e6);
                    if (bExtendedFrequency)
                        limitString = "NoLimitsdB";
                    else
                        limitString = CouplerReflected.name;
                    GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 0, 0, 0);

                    IO.Print( commentString,  "\t%s  Brick %i Module %i Src %s,Rec %s Freq %.2eHz ",CouplerReflected.name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );
                    if( using_sim ) reflected= limitTarget;
                    DlogBool &= pDatalogger->DLog( testID, pinMsr,reflected, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
                    CouplerReflected.Y_Data[ CouplerReflected.X_Data_Size][CouplerReflected.Y_Data_Size] = reflected;
                    CouplerReflected.X_Data[ CouplerReflected.X_Data_Size] = testFrequencyVector[frequencyIndex];
                    CouplerReflected.X_Data_Size++;
                    CouplerRatioIncRef.Y_Data[ CouplerRatioIncRef.X_Data_Size][CouplerRatioIncRef.Y_Data_Size] = incidentVector[frequencyIndex]-reflected;
                    CouplerRatioIncRef.X_Data[ CouplerRatioIncRef.X_Data_Size] = testFrequencyVector[frequencyIndex];
                    CouplerRatioIncRef.X_Data_Size++;
                   
                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                }//for frequency



                IO.Print(commentString,"%s\tBr: %d Mod: %d. Port: %d",CouplerIncident.name, brickIndex, portModuleIndex, portModulePortIndex);
                CouplerIncident.Y_DataLabels[CouplerIncident.Y_Data_Size] = commentString;                                                
                CouplerIncident.Y_Data_Size++;

                IO.Print(commentString,"%s\tBr: %d Mod: %d. Port: %d",CouplerDSA.name, brickIndex, portModuleIndex, portModulePortIndex);
                CouplerDSA.Y_DataLabels[CouplerDSA.Y_Data_Size] = commentString;                                                
                CouplerDSA.Y_Data_Size++;

                IO.Print(commentString,"%s\tBr: %d Mod: %d. Port: %d",CouplerReflected.name, brickIndex, portModuleIndex, portModulePortIndex);
                CouplerReflected.Y_DataLabels[CouplerReflected.Y_Data_Size] = commentString;                                               


                IO.Print(commentString,"%s\tBr: %d Mod: %d. Port: %d",PowerMeter.name, brickIndex, portModuleIndex, portModulePortIndex);
                PowerMeter.Y_DataLabels[PowerMeter.Y_Data_Size] = commentString;                
                PowerMeter.Y_Data_Size++;

                CouplerRatioIncRef.Y_DataLabels[CouplerRatioIncRef.Y_Data_Size] = commentString;                
                CouplerRatioIncRef.Y_Data_Size++;

                //*****************************************************
                //***               Input Receive DSA               ***
                //*****************************************************

                double refMeasurement;
                RF.ConnectAutoCalLoadBoard (pinMsr, pinSrc,RF_AUTOCAL_THRU);
                TIME.Wait(ALBConnectDelay);
                //Test DSA 2 (DSA_1..4 depending on port)
                dsaStepSize =4.0;   //Only vlaues used by driver are 0,4,8..28
                level_1=-40.0; //for power meter use -20.0
                InputReceive_DSA.X_Data_Size =0;

                for (int frequencyIndex =0; frequencyIndex < testFrequencyVector.size();  frequencyIndex++)                 //Normal is 1 frequency (1Ghz)
                {
                        if( TaskTrace ) cout <<"DCV Debug: Xdata Index " << InputReceive_DSA.X_Data_Size <<"\tYdata Index " << InputReceive_DSA.Y_Data_Size <<endl;
                        RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_4,RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_BAND_PASS, 1.0e6,7.0e6);

                        if( TaskTrace ) cout <<"DCV Debug:SetSource: Brick "<< brickIndex << "\tPort Module "<< srcPortModule << "\tSource Pin " <<pinSrc << "\tMeasure Pin "<< pinMsr<<"\tLevel "<<level_1 <<"\tFrequency "<< testFrequencyVector[frequencyIndex]<<endl; 
                        PortModuleSetSource(brickIndex,srcPortModule,pinSrc,pinMsr, testFrequencyVector[frequencyIndex],level_1,RF_PORT_SRC_MODE_A,portModulePortIndex );
                        RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                        RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex,RF_PORT_DIPLEXER_7MHZ,0.0, RF_PORT_FILTER_BP_1MHZ);

                    for (double dsaValue = 0.0; dsaValue <32.0; dsaValue += dsaStepSize)
                    {

                        RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, portModulePortIndex, RF_PORT_RCV_MODE_SCALAR, dsaValue, false);
                        if( TaskTrace ) cout <<"DCV Debug: Set DSA Value " << dsaValue << endl;
                        power_3 =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);
                      
                        if (dsaValue == 0.0)
                        {
                             refMeasurement = power_3;  
                             if( TaskTrace ) cout <<"DCV Debug:Ref Measurement " << refMeasurement <<endl;
                        }
                        power_3 = refMeasurement - power_3;

                        //datalog
                        testID  = InputReceive_DSA.BaseTestId + int(100.0 * dsaValue) + int(testFrequencyVector[frequencyIndex]/100.0e6);
                        GetTaskLimits (InputReceive_DSA.name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                        IO.Print( commentString,  "\t%s Brick %i Module %i Src %s Rec %s Freq %.2eHz",InputReceive_DSA.name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );
                        //adjust limits if testing over frequency
                        if( using_sim ) power_3 = dsaValue;
                        if (bExtendedFrequency)
                            DlogBool &= pDatalogger->DLog( testID, pinMsr,power_3, dsaValue, 0.8*(dsaValue-limitLow),1.2*(dsaValue+limitHigh), DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );
                        else
                            DlogBool &= pDatalogger->DLog( testID, pinMsr,power_3, dsaValue, dsaValue-limitLow, dsaValue+limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );

                        InputReceive_DSA.Y_Data[InputReceive_DSA.X_Data_Size][InputReceive_DSA.Y_Data_Size] = power_3;   
                        InputReceive_DSA.X_Data[InputReceive_DSA.X_Data_Size] = testFrequencyVector[frequencyIndex];
                        InputReceive_DSA.X_Data_Size++;
                        if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                       
                    }//dsaValue
                }//for freq
                    IO.Print(commentString,"%s\tBr: %d Mod: %d. Port: %d",InputReceive_DSA.name, brickIndex, portModuleIndex, portModulePortIndex);
                    InputReceive_DSA.Y_DataLabels[InputReceive_DSA.Y_Data_Size] = commentString;                
                    InputReceive_DSA.Y_Data_Size++;



               //*****************************************************
                //***      Test Scalar recieve  amplifier           ***
                //*****************************************************

                PinM pinSrc;
                pinSrc = GetGabPin( pairports[portNum-1]);

                RF.DefineSetup("MySetup", pinSrc, RF_SOURCE_CW);
                RF.DefineSetup("MySetup", pinMsr, RF_MEASURE);
                RF.ResolveSetup("MySetup");
                switch (portModuleIndex)
                {
                    case 1:srcPortModule = 2; break;
                    case 2:srcPortModule = 1; break;
                    case 3:srcPortModule = 4; break;
                    case 4:srcPortModule = 3; break;
                }


                InputRecieve_Amplifier.X_Data_Size =0;

                RF.ConnectAutoCalLoadBoard (pinMsr, pinSrc,RF_AUTOCAL_THRU);
                TIME.Wait(ALBConnectDelay);
                for (int frequencyIndex =0; frequencyIndex < testFrequencyVector.size();  frequencyIndex++)
                {

                    level_1=-55.0; 
                    LOOffset = 1.101e6;
                    RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_BAND_PASS, 1.0e6,7.0e6);
                    //Select up to 6Ghz generator or LB 6-8Ghz
                    
                     
                    if (testFrequencyVector[frequencyIndex] > 6e9)
                        level_1=-10.0; 
                    else
                        level_1=-55.0; 
                    PortModuleSetSource(brickIndex,srcPortModule,pinSrc,pinMsr, testFrequencyVector[frequencyIndex],level_1,RF_PORT_SRC_MODE_A,portModulePortIndex );
                    //amplifier off


                    RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, portModulePortIndex, RF_PORT_RCV_MODE_SCALAR, 0.0, false);

                    RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                    RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex,RF_PORT_DIPLEXER_7MHZ,0.0, RF_PORT_FILTER_BP_1MHZ);
                    power_3 =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);
                    //amplifier on
                    RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, portModulePortIndex, RF_PORT_RCV_MODE_SCALAR, 0.0, true);

                    power_4 =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);

                    gain = power_4-power_3;
                    //datalog and save data
                    testID  = InputRecieve_Amplifier.BaseTestId +  int(testFrequencyVector[frequencyIndex]/100.0e6);
                    GetTaskLimits (InputRecieve_Amplifier.name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                    IO.Print( commentString,  "\t%s Brick %i Module %i Src %s Rec %s Freq %.2eHz",InputRecieve_Amplifier.name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );
                    if (bPlotData)
                    {
                        limitLow = 0.6 * limitLow;
                        limitHigh = 1.2 * limitHigh;
                    }

                    if( using_sim ) gain = limitTarget;
                    DlogBool &= pDatalogger->DLog( testID, pinMsr,gain, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
                    InputRecieve_Amplifier.Y_Data[InputRecieve_Amplifier.X_Data_Size][InputRecieve_Amplifier.Y_Data_Size] = gain;   
                    InputRecieve_Amplifier.X_Data[InputRecieve_Amplifier.X_Data_Size] = testFrequencyVector[frequencyIndex];
                    InputRecieve_Amplifier.X_Data_Size++;

                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                }//for frequency 

                IO.Print(commentString,"%s\tBr: %d Mod: %d. Port: %d",InputRecieve_Amplifier.name, brickIndex, portModuleIndex, portModulePortIndex);
                InputRecieve_Amplifier.Y_DataLabels[InputRecieve_Amplifier.Y_Data_Size] = commentString;                
                InputRecieve_Amplifier.Y_Data_Size++;
    
                //Shut off source
                RFDIAG.SetSourcePort(brickIndex, srcPortModule, testRefFrequency, -100.0, RF_PORT_SRC_MODE_ISOLATED);

            } //port module Recieve Port
            pDatalogger->DLogTestMessage( 0,""); // add blank line to dataviewer
        } //port module
    }//Brick

    if (bPlotData == true)
    {
        PlotData(&CouplerReflected,"dB");
        PlotData(&CouplerIncident,"dB");
        PlotData(&InputReceive_DSA,"dB");
        PlotData(&InputRecieve_Amplifier,"dB");
        PlotData(&CouplerRatioIncRef,"dB");
        //PlotData(&CouplerDSA);

        if (UsePowerMeter== true)     PlotData(&PowerMeter,"dB");

    }
}//PortModule_ReceiveTest

//-------------------------------------------------------------------------------------------------------------------------------------------------------
//             Port Module IF Circuit test           
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CheckPortModule::PortModule_RF_IF()
{  
    FloatS level_1,level_2;
    FloatS dsaStepSize;
    FloatS gain;
    FloatS LOOffset;
    FloatS limitTarget, limitLow,limitHigh;

    UnsignedS baseTestId = 0;
    UnsignedS testID;

    FloatM1D dataArray1;
    FloatM1D dataArray2;

    UnsignedS MaxBricks;
    IntS defaultPort =1;
    IntS numDigits = 2;

    FloatS digSampleRate =  4.096e6;
    UnsignedS numOfsamples =4096;
    UnsignedS sampleBin =1101;

    StringS  tempString,commentString;
    StringS limitString;

    BoolS LOLowFrequencyAmp;
    PinM pinMsr,pinSrc ;
    

    IF_Amplifiers_U58.name = "RF32_Port_RF_Amplifiers_U58";
    IF_Amplifiers_U58.X_DataLabel = "Frequency";
    IF_Amplifiers_U58.X_Data_Size=0;
    IF_Amplifiers_U58.Y_Data_Size=0;
    IF_Amplifiers_U58.BaseTestId = baseTestId+10000;

    IF_Amplifiers_U72.name = "RF32_Port_RF_Amplifiers_U72";
    IF_Amplifiers_U72.X_DataLabel = "Frequency";
    IF_Amplifiers_U72.Y_Data_Size=0;
    IF_Amplifiers_U72.BaseTestId = baseTestId+20000;

    Discrim[0].name = "RF32_Port_3.2Ghz_Discriminator";
    Discrim[0].X_DataLabel = "Frequency";
    Discrim[0].Y_Data_Size=0;
    Discrim[0].BaseTestId = baseTestId+30000;

    Discrim[1].name ="RF32_Port_1.6Ghz_Discriminator";
    Discrim[1].X_DataLabel = "Frequency";
    Discrim[1].Y_Data_Size=0;
    Discrim[1].BaseTestId = baseTestId+40000;

    Discrim[2].name = "RF32_Port_Bypass_Discriminator";
    Discrim[2].X_DataLabel = "Frequency";
    Discrim[2].Y_Data_Size=0;
    Discrim[2].BaseTestId = baseTestId+50000;

    Diplexer[0].name = "RF32_Port_7Mhz_Diplexer";
    Diplexer[0].X_DataLabel = "Frequency";
    Diplexer[0].Y_Data_Size=0;
    Diplexer[0].BaseTestId = baseTestId+60000;

    Diplexer[1].name = "RF32_Port_50Mhz_Diplexer";
    Diplexer[1].X_DataLabel = "Frequency";
    Diplexer[1].Y_Data_Size=0;
    Diplexer[1].BaseTestId = baseTestId+70000;
 
    Diplexer[2].name = "RF32_Port_200Mhz_Diplexer";
    Diplexer[2].X_DataLabel = "Frequency";
    Diplexer[2].Y_Data_Size=0;
    Diplexer[2].BaseTestId = baseTestId+80000;

    Diplexer[3].name = "RF32_Port_ByPass_Diplexer";
    Diplexer[3].X_DataLabel = "Frequency";
    Diplexer[3].Y_Data_Size=0;
    Diplexer[3].BaseTestId = baseTestId+90000;

    IF_FILTER[0].name = "RF32_Port_1Mhz_BandPass";
    IF_FILTER[0].X_DataLabel = "Frequency";
    IF_FILTER[0].Y_Data_Size=0;
    IF_FILTER[0].BaseTestId = baseTestId+100000;

    IF_FILTER[1].name = "RF32_Port_25MHZ_LowPass";
    IF_FILTER[1].X_DataLabel = "Frequency";
    IF_FILTER[1].Y_Data_Size=0;
    IF_FILTER[1].BaseTestId = baseTestId+110000;

    IF_FILTER[2].name = "RF32_Port_50Mhz_LowPass";
    IF_FILTER[2].X_DataLabel = "Frequency";
    IF_FILTER[2].Y_Data_Size=0;
    IF_FILTER[2].BaseTestId = baseTestId+120000;

    IF_FILTER[3].name = "RF32_Port_100Mhz_LowPass";
    IF_FILTER[3].X_DataLabel = "Frequency";
    IF_FILTER[3].Y_Data_Size=0;
    IF_FILTER[3].BaseTestId = baseTestId+130000;

    IF_FILTER[4].name = "RF32_Port_200Mhz_LowPass";
    IF_FILTER[4].X_DataLabel = "Frequency";
    IF_FILTER[4].Y_Data_Size=0;
    IF_FILTER[4].BaseTestId = baseTestId+140000;

    DSA_7.name = "DSA_7";
    DSA_7.X_DataLabel = "Frequency";
    DSA_7.Y_Data_Size=0;
    DSA_7.BaseTestId = baseTestId+160000;
    UnsignedS Detector5_BaseTestID = baseTestId+150000;

    MaxBricks = RFDIAG.GetNumBricks();

    StringS rfTitle = "RF32CheckPortModule_IF_RF_Circuit";
    pDatalogger->DLogTestTitle( rfTitle );

    GetTestFrequencies(0.0,Wideband,bExtendedFrequency,freqStartValue,freqStopValue,freqStepValue);
    if( TaskTrace ) cout<<"DCV Debug:Test Frequencies " << testFrequencyVector.size() <<endl;

    for (UnsignedS brickIndex = 1; brickIndex <= MaxBricks; ++brickIndex)
    {
       if( TaskTrace ) cout<<"DCV Debug:Brick " << brickIndex <<endl;
       for (UnsignedS  portModuleIndex = 1; portModuleIndex <=4 ;++portModuleIndex)
        {
           
           if( TaskTrace ) cout<<"DCV Debug:Module " << portModuleIndex <<endl;
            FloatS  ampOff,ampOn;

//************************************************************************************
//******************                  Check Port U58 U72               ***************
//************************************************************************************


            pDatalogger->DLogSubtitle( (char*)"Check Port Module RF Amplifiers U58 and U72" );

            //get the RF32  port number based on brick port mod and port
            int portNum =(brickIndex-1) + (portModuleIndex-1)*2 + (1-1)*8 +1;
            pinMsr = GetGabPin( ports[portNum-1]);
            pinSrc = GetGabPin( pairports[portNum-1]);

            int srcPortModule;
            switch (portModuleIndex)
            {
                case 1:srcPortModule = 2; break;
                case 2:srcPortModule = 1; break;
                case 3:srcPortModule = 4; break;
                case 4:srcPortModule = 3; break;
            }

            if( TaskTrace ) cout<<"DCV Debug:U58 Resolve Setup" << endl;
            RF.DefineSetup("MySetup", pinSrc, RF_SOURCE_CW);
            RF.DefineSetup("MySetup", pinMsr, RF_MEASURE);
            RF.ResolveSetup("MySetup");

            digSampleRate =  4.096e6;
            numOfsamples =4096;
            sampleBin =1101;
            LOOffset =1.1010e6; 
           
            IF_Amplifiers_U58.X_Data_Size=0;
            for (int frequencyIndex =0; frequencyIndex < testFrequencyVector.size();  frequencyIndex++)                             //Normal is 1 frequency (1Ghz)
            {

                if( TaskTrace ) cout<<"DCV Debug:Frequency " << testFrequencyVector[frequencyIndex] <<endl;

                if (testFrequencyVector[frequencyIndex] <= 6e9)
                    level_1= -55.0; 
                else //using external source
                    level_1= -15.0; 

                if( TaskTrace ) cout<<"DCV Debug:U58 Setup Port Amplifier On" << endl;
                RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_BAND_PASS, 1.0e6,7.0e6);
                PortModuleSetSource(brickIndex,srcPortModule,pinSrc,pinMsr, testFrequencyVector[frequencyIndex],level_1,RF_PORT_SRC_MODE_A,1 );
                RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
                //Amplifier U58 On
                RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,true, RF_PORT_DISCRIMINATOR_BYPASS, false);
                RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex,RF_PORT_DIPLEXER_7MHZ,0.0, RF_PORT_FILTER_BP_1MHZ);
                ampOn =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);
                if( TaskTrace ) cout<<"DCV Debug:U58 Measure Amplifier On = "<<ampOn << endl;
                //Amplifier U58 Off

                if( TaskTrace ) cout<<"DCV Debug:U58 Setup Port Amplifier Off" << endl;
                RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                ampOff =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);
                if( TaskTrace ) cout<<"DCV Debug:U58 Measure Amplifier Off = "<<ampOff << endl;
                gain = ampOn -ampOff;  
                //datalog and save data
                testID  = IF_Amplifiers_U58.BaseTestId +  int(testFrequencyVector[frequencyIndex]/100.0e6);
                    
                limitString = IF_Amplifiers_U58.name + "_Lim1";
                GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                IO.Print( commentString,  "\t%s Brick %i Module %i Src %s Msr %s Freq %.2eHz",IF_Amplifiers_U58.name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );
                if (bPlotData)
                {                    
                    limitLow = 0.8 * limitLow;
                    limitHigh = 1.2 * limitHigh;
                }
                
                if( using_sim ) gain = limitTarget;
                DlogBool &= pDatalogger->DLog( testID, pinSrc,gain, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
                IF_Amplifiers_U58.Y_Data[IF_Amplifiers_U58.X_Data_Size][IF_Amplifiers_U58.Y_Data_Size] = gain;
                IF_Amplifiers_U58.X_Data[IF_Amplifiers_U58.X_Data_Size] = testFrequencyVector[frequencyIndex];
                IF_Amplifiers_U58.X_Data_Size++;

                if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
            }//End for frequency            
            IO.Print(tempString,"U58 Br: %d Mod: %d. ", brickIndex, portModuleIndex);
            IF_Amplifiers_U58.Y_DataLabels[ IF_Amplifiers_U58.Y_Data_Size] = tempString;
            IF_Amplifiers_U58.Y_Data_Size++;


            //Amplifier U72
            IF_Amplifiers_U72.X_Data_Size=0;
            for (int frequencyIndex =0; frequencyIndex < testFrequencyVector.size();  frequencyIndex++)  
            {
                 if (testFrequencyVector[frequencyIndex] <= 6e9)
                    level_1= -55.0; 
                else //using external source
                    level_1= -15.0; 

                if( TaskTrace ) cout<<"DCV Debug:U72 Setup Port Amplifier On" << endl;
                RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_BAND_PASS, 1.0e6,200.0e6);
                //Select up to 6Ghz generator or LB 6-8Ghz
                PortModuleSetSource(brickIndex,srcPortModule,pinSrc,pinMsr, testFrequencyVector[frequencyIndex],level_1,RF_PORT_SRC_MODE_A,1 );
                RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
                //amplifier U72 On
                RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, RF_PORT_DISCRIMINATOR_BYPASS, true);
                RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex,RF_PORT_DIPLEXER_7MHZ,0.0, RF_PORT_FILTER_BP_1MHZ);   
                ampOn =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);
                if( TaskTrace ) cout<<"DCV Debug:U72 Measure Amplifier On = "<<ampOn << endl;

                //amplifier U72 Off                  
                if( TaskTrace ) cout<<"DCV Debug:U72 Setup Port Amplifier Off" << endl;
                RFDIAG.SetPortRcvRF(brickIndex,  portModuleIndex, false , RF_PORT_DISCRIMINATOR_BYPASS, false);
                ampOff =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);

                if( TaskTrace ) cout<<"DCV Debug:U72 Measure Amplifier Off = "<<ampOff << endl;

                gain = ampOn - ampOff;                                   
                //datalog and save data
                testID  = IF_Amplifiers_U72.BaseTestId  + int(testFrequencyVector[frequencyIndex]/100.0e6);
                
                limitString = IF_Amplifiers_U72.name + "_Lim1";
                GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                IO.Print( commentString,  "\t%s Brick %i Module %i Src %s,Msr %s Freq %.2eHz  ",IF_Amplifiers_U72.name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName() ,(FloatS)testFrequencyVector[frequencyIndex]);
                if (bPlotData)
                {
                    limitLow = 0.8 * limitLow;
                    limitHigh = 1.2 * limitHigh;
                }
                if( using_sim ) gain = limitTarget;
                DlogBool &= pDatalogger->DLog( testID, pinSrc,gain, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
                IF_Amplifiers_U72.Y_Data[IF_Amplifiers_U72.X_Data_Size][IF_Amplifiers_U72.Y_Data_Size] = gain;
                IF_Amplifiers_U72.X_Data[IF_Amplifiers_U72.X_Data_Size] = testFrequencyVector[frequencyIndex];
                IF_Amplifiers_U72.X_Data_Size++;

                if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
            }//for frequencyIndex
    
            IO.Print(tempString,"U72 Br: %d Mod: %d. ", brickIndex, portModuleIndex);
            IF_Amplifiers_U72.Y_DataLabels[ IF_Amplifiers_U72.Y_Data_Size] = tempString;                                        
            IF_Amplifiers_U72.Y_Data_Size++;
    
            pDatalogger->DLogSubtitle( (char*)"Check Port Module Discriminators" );

            //*****************************************************
            //************   Test Descriminators       ************
            //***************************************************** 
           
            for (int discriminator = (int)RF_PORT_DISCRIMINATOR_3_2GHZ; discriminator <=(int)RF_PORT_DISCRIMINATOR_BYPASS; discriminator++)
            {
                LOOffset =1.1010e6;

                if (discriminator == (int) RF_PORT_DISCRIMINATOR_3_2GHZ)  
                    GetTestFrequencies(3.2e9,Filter,bExtendedFrequency,100e6,8e9,100e6);
                else                                                       
                    GetTestFrequencies(1.6e9,Filter,bExtendedFrequency,100e6,8e9,100e6);

                //silence port b
                RFDIAG.SetSourcePort(brickIndex, srcPortModule, testRefFrequency, -80.0, RF_PORT_SRC_MODE_B);
                Discrim[discriminator].X_Data_Size=0;

                if( TaskTrace ) cout<<"DCV Debug:Discriminator Setup" << endl;
                
                FloatS disReffFreq = 8e9;
                level_1 = 0.0;
                //Descriminators on
                RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, disReffFreq,LOOffset, RF_FILTER_BAND_PASS, 1.0e6,200.0e6);                                    
                //Select up to 6Ghz generator or LB 6-8Ghz
                PortModuleSetSource(brickIndex,srcPortModule,pinSrc,pinMsr, disReffFreq,level_1,RF_PORT_SRC_MODE_A,1 );
                RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
                RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, (RF_PORT_DISCRIMINATOR)discriminator, false);
                RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex,RF_PORT_DIPLEXER_7MHZ,0.0, RF_PORT_FILTER_BP_1MHZ);
                
                double discrimOndBm =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);
                //datalog and savedata
                
                IntS discrimnum = 2;
                IO.Print(limitString,"%s_Ref",Discrim[discriminator].name);
                if (bExtendedFrequency)
                    limitString = "NoLimitsdB";
                GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 0, 0, 0);
                level_1 = -17 + (limitTarget - discrimOndBm);
                
                
                if (level_1 > maxGeneratorLevel)
                    level_1 = maxGeneratorLevel;
                if (level_1 < minGeneratorLevel)
                    level_1 = minGeneratorLevel;
                
                if( TaskTrace )  cout << "Source Level:"<< level_1 << "\tDiscrim 1st Ref Level " << discrimOndBm << endl;
                
                
                
                testID  = Discrim[discriminator].BaseTestId;
                IO.Print( commentString,  "\tRefUsingVaunix %s Brick %i Module %i Src %s, Msr %s, Freq %.2eHz",Discrim[discriminator].name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),disReffFreq );
                BoolS tempBool = true;
                
                
                tempBool &= pDatalogger->DLog( testID, pinSrc,level_1, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
                DlogBool &= tempBool;
                if (!tempBool)
                { 
                    cout <<"-F-    Failing Vaunix Source Ref Measurement. Check 10Mhz Reference Clock. Skipping Test."<<endl;
                    continue;
                }


                bool firstfreqAbove6Ghz = true;
                for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                         //Default is 3 frequencies
                { 
                    double discrimOff,discrimOn;

                    
                    if (testFrequencyVector[frequencyIndex] > 6e9 && firstfreqAbove6Ghz == true)
                    {
                        level_1= level_1 + 40.0; 
                        firstfreqAbove6Ghz = false;
                    }
                    
                    if( TaskTrace ) cout<<"DCV Debug:Discriminator Setup" << endl;

                    //Descriminators on
                    RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex],LOOffset, RF_FILTER_BAND_PASS, 1.0e6,200.0e6);                                    
                    //Select up to 6Ghz generator or LB 6-8Ghz
                    PortModuleSetSource(brickIndex,srcPortModule,pinSrc,pinMsr, testFrequencyVector[frequencyIndex],level_1,RF_PORT_SRC_MODE_A,1 );
                    RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
                    RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, (RF_PORT_DISCRIMINATOR)discriminator, false);
                    RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex,RF_PORT_DIPLEXER_7MHZ,0.0, RF_PORT_FILTER_BP_1MHZ);
                    
                    double discrimOndBm =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);
                    if( TaskTrace ) cout<<"DCV Debug:Discriminator Measure = " <<  discrimOndBm << "\tFrequency= "<< testFrequencyVector[frequencyIndex]<<endl;
                    //datalog and savedata
                    testID  = Discrim[discriminator].BaseTestId +  int(testFrequencyVector[frequencyIndex]/100.0e6);
                    if (bExtendedFrequency)
                        limitString = "NoLimitsdB";
                    else
                         IO.Print(limitString,"%s_%d",Discrim[discriminator].name,frequencyIndex);

                    GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 0, 0, 0);
                    IO.Print( commentString,  "\t%s Brick %i Module %i Src %s, Msr %s, Freq %.2eHz",Discrim[discriminator].name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );
                    if( using_sim ) discrimOndBm = limitTarget;

                    //for cpk clip when below target limit only for reject band
                    if (frequencyIndex == 0 && (discrimOndBm < limitTarget))
                    {
                      discrimOndBm = limitTarget;   
                    }



                    DlogBool &= pDatalogger->DLog( testID, pinSrc,discrimOndBm, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );


                    Discrim[discriminator].Y_Data[Discrim[discriminator].X_Data_Size][Discrim[discriminator].Y_Data_Size] = discrimOndBm;
                    Discrim[discriminator].X_Data[Discrim[discriminator].X_Data_Size] = testFrequencyVector[frequencyIndex];
                    Discrim[discriminator].X_Data_Size++;


                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
               }//for frequency vector 
 
                IO.Print(tempString,"%s Br: %d Mod: %d. ",Discrim[discriminator].name, brickIndex, portModuleIndex);
                Discrim[discriminator].Y_DataLabels[ Discrim[discriminator].Y_Data_Size] = tempString;                                        
                Discrim[discriminator].Y_Data_Size++;
            }//for discriminator
    

            pDatalogger->DLogSubtitle( (char*)"Check Port Module Diplexers" );
            //*****************************************************
            //************     Test Diplexers       ***************
            //*****************************************************      
            for (int diplexer = (int)RF_PORT_DIPLEXER_7MHZ; diplexer <= (int)RF_PORT_DIPLEXER_BYPASS; diplexer++)
            {
                switch ((RF_PORT_DIPLEXER)diplexer)
                {
                    case RF_PORT_DIPLEXER_BYPASS:   GetTestFrequencies(200.0e6,Filter,bExtendedFrequency, 10e6,300e6,10e6);  break;                //get wide band frequencies; NumPeriods=3;    break;
                    case RF_PORT_DIPLEXER_200MHZ:   GetTestFrequencies(200.0e6,Filter,bExtendedFrequency, 10e6,300e6,10e6);  break;
                    case RF_PORT_DIPLEXER_50MHZ:    GetTestFrequencies(50.0e6,Filter,bExtendedFrequency, 5e6,300e6,5e6);   break;    
                    case RF_PORT_DIPLEXER_7MHZ:     GetTestFrequencies(7.0e6,Filter,bExtendedFrequency, 0.7e6,70e6,2e6);    break;  
                }

                RF.ConnectAutoCalLoadBoard (pinMsr,pinSrc, RF_AUTOCAL_THRU);
                TIME.Wait(ALBConnectDelay);
                Diplexer[diplexer].X_Data_Size=0;
                level_1=-45.0;
                for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)
                {    
                    if (testFrequencyVector[frequencyIndex] > 6e9) continue;
					if ( RFDIAG.IsHummingbird() )
					{
						digSampleRate = 163.84e6;
						numOfsamples = 16384;
					}
					else
					{
						digSampleRate =4.096e6;
						numOfsamples = 4096;
					}

                    sampleBin =  CalculateBin(numOfsamples, digSampleRate,&testFrequencyVector[frequencyIndex]);	           

                    if( TaskTrace ) cout<<"DCV Debug:Diplexer. Sample Bin" << sampleBin << endl;

                    FloatS testRefFrequency = 3.0e9;
                    FloatS  diplixerOn,diplixerOff;
                    

                    if( TaskTrace ) cout<<"DCV Debug:Diplexer Setup" << endl;
                    RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, testRefFrequency,testFrequencyVector[frequencyIndex], RF_FILTER_LOW_PASS, 200.0e6,200.0e6);
                    RFDIAG.SetSourcePort(brickIndex, srcPortModule, testRefFrequency, level_1, RF_PORT_SRC_MODE_A);
                    RFDIAG.SetPortSrcInput (brickIndex, srcPortModule, RF_PORT_SRC_MODE_A, 0.0, false);
                    RFDIAG.SetPortSrc (brickIndex, srcPortModule,RF_PORT_SRC_MODE_A, 0.0, false, 1, 0.0);

                    // if bypass turn on all Receive gains
                    if (diplexer == (int)RF_PORT_DIPLEXER_BYPASS)
                    {   
                        RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, true);
                        RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,true, RF_PORT_DISCRIMINATOR_BYPASS, true);
                    }
                    else
                    {   
                        RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
                        RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                    }

                    RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex,(RF_PORT_DIPLEXER)diplexer,0.0, RF_PORT_FILTER_LP_200MHZ); 
                    diplixerOn =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);      

                    if( TaskTrace ) cout<<"DCV Debug:Diplexer Measure = " <<  diplixerOn << "\tFrequency= "<< testFrequencyVector[frequencyIndex]<<endl;

                    //datalog and save data
                    testID  = Diplexer[diplexer].BaseTestId  + int(testFrequencyVector[frequencyIndex]/1.0e6);
                    if (bExtendedFrequency)
                        limitString = "NoLimitsdB";
                    else
                         IO.Print(limitString,"%s_%d",Diplexer[diplexer].name,frequencyIndex);
                    GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 0, 0, 0);
                    IO.Print( commentString,  "\t%s Brick %i Module %i Src %s Msr %s Freq %.2eHz",Diplexer[diplexer].name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );
                    if( using_sim ) diplixerOn = limitTarget;


                    //for cpk clip when below target limit only for reject band
                    if (frequencyIndex == ((IntS)testFrequencyVector.size()-1) && (diplixerOn < limitTarget))
                    {
                      diplixerOn = limitTarget;   
                    }


                    DlogBool &= pDatalogger->DLog( testID, pinSrc,diplixerOn, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );

                    Diplexer[diplexer].Y_Data[Diplexer[diplexer].X_Data_Size][Diplexer[diplexer].Y_Data_Size] = diplixerOn;
                    Diplexer[diplexer].X_Data[Diplexer[diplexer].X_Data_Size] = testFrequencyVector[frequencyIndex];
                    Diplexer[diplexer].X_Data_Size++;


                    if( TaskTrace )  cout <<"Old Level " << level_1 << endl;
                    //adjust level based on first reading
                    if (frequencyIndex == 0)
                    {
                        level_1 = level_1 + (limitTarget - diplixerOn);
                    }
                    if (level_1 > maxGeneratorLevel)
                        level_1 = maxGeneratorLevel;
                    if (level_1 < minGeneratorLevel)
                        level_1 = minGeneratorLevel;

                    if( TaskTrace )  cout <<"New Level " << level_1 << endl;
                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
    
                }//end for frequency
                IO.Print(tempString,"%s Br: %d Mod: %d. ",Diplexer[diplexer].name, brickIndex, portModuleIndex);
                Diplexer[diplexer].Y_DataLabels[ Diplexer[diplexer].Y_Data_Size] = (StringS)tempString;
                Diplexer[diplexer].Y_Data_Size++;

            }//for diplexer

            pDatalogger->DLogSubtitle( (char*)"Check Port Module IF Filters" );

            //****************************************************
            //*****         Test LowPass filters           *******
            //****************************************************
            for (int filter = (int)RF_PORT_FILTER_LP_25MHZ; filter <= (int)RF_PORT_FILTER_LP_200MHZ; filter++)
            {
                //Get Test Frequencies
                switch ((RF_PORT_FILTER)filter)
                {
                    case RF_PORT_FILTER_BP_1MHZ:    GetTestFrequencies(1.0e6,Filter,bExtendedFrequency,0.5e6,10e6,0.5e6);          break;
                    case RF_PORT_FILTER_LP_25MHZ:   GetTestFrequencies(25.0e6,Filter,bExtendedFrequency,2.5e6,100e6,10e6);         break;
                    case RF_PORT_FILTER_LP_50MHZ:   GetTestFrequencies(50.0e6,Filter,bExtendedFrequency,5e6,100e6,10e6);         break;          
                    case RF_PORT_FILTER_LP_100MHZ:  GetTestFrequencies(100.0e6,Filter,bExtendedFrequency,10e6,300e6,10e6);        break;   
                    case RF_PORT_FILTER_LP_200MHZ:  GetTestFrequencies(200.0e6,Filter,bExtendedFrequency,20e6,300e6,10e6);        break;
                    default:                        GetTestFrequencies(200.0e6,Filter,bExtendedFrequency,20e6,300e6,10e6);
                }

                IF_FILTER[filter].X_Data_Size=0;
                level_1=-45.0; 
                for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)
                {
                    if (testFrequencyVector[frequencyIndex] > 6e9) continue;
                    sampleBin =  CalculateBin(numOfsamples, digSampleRate,&testFrequencyVector[frequencyIndex]);	           
                    double testRefFrequency = 3e9;
                    double filterOn;
                          
                    if( TaskTrace ) cout<<"DCV Debug:Filter Setup:   testRefFrequency = " << testRefFrequency<< "\tLO Offset " << testFrequencyVector[frequencyIndex]  << endl;

                    RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, testRefFrequency,testFrequencyVector[frequencyIndex], RF_FILTER_LOW_PASS, 200.0e6,200e6);
                    RFDIAG.SetSourcePort(brickIndex, srcPortModule, testRefFrequency, level_1, RF_PORT_SRC_MODE_A);
                    RFDIAG.SetPortSrc (brickIndex, srcPortModule,RF_PORT_SRC_MODE_A, 0.0, false, 1, 0.0);               
                    RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
                    RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                    RFDIAG.SetPortRcvIF(brickIndex, portModuleIndex,RF_PORT_DIPLEXER_200MHZ,0.0, (RF_PORT_FILTER)filter);
                    filterOn =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);

                    if( TaskTrace ) cout<<"DCV Debug:Filter Measure = " <<  filterOn << "\tFrequency= "<< testFrequencyVector[frequencyIndex]<<endl;
                    //datalog and save data
                    testID  = IF_FILTER[filter].BaseTestId +  int(testFrequencyVector[frequencyIndex]/10.0e6);
                    if (bExtendedFrequency)
                        limitString = "NoLimitsdB";
                    else
                        IO.Print(limitString,"%s_%d",IF_FILTER[filter].name,frequencyIndex);
                    GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 0, 0, 0);
                    IO.Print( commentString,  "\t%s Brick %i Module %i Src %s Msr %s Freq %.2eHz",IF_FILTER[filter].name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );
                    if( using_sim ) filterOn = limitTarget;

                    //for cpk clip when below target limit only for reject band
                    if (frequencyIndex == ((IntS)testFrequencyVector.size()-1) && (filterOn < limitTarget))
                    {
                      filterOn = limitTarget;   
                    }
                    DlogBool &= pDatalogger->DLog( testID, pinSrc,filterOn, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
                    IF_FILTER[filter].Y_Data[IF_FILTER[filter].X_Data_Size][IF_FILTER[filter].Y_Data_Size] = filterOn;
                    IF_FILTER[filter].X_Data[IF_FILTER[filter].X_Data_Size] = testFrequencyVector[frequencyIndex];
                    IF_FILTER[filter].X_Data_Size++;


//cout <<"Old Level " << level_1 << endl;
                    //adjust level based on first reading
                    if (frequencyIndex == 0)
                    {
                        level_1 = level_1 + (limitTarget - filterOn);
                    }

//cout <<"New Level " << level_1 << endl;


                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                }//end for frequency
                
                //Store data
                IO.Print(tempString,"%s Br: %d Mod: %d. ",IF_FILTER[filter].name, brickIndex, portModuleIndex);
                IF_FILTER[filter].Y_DataLabels[ IF_FILTER[filter].Y_Data_Size] = tempString;                                        
                IF_FILTER[filter].Y_Data_Size++;
            }//for filter


            pDatalogger->DLogSubtitle( (char*)"Check Port Module 1Mhz BP filter" );
             //*****************************************************
            //*****             Test 1Mhz BP filter          *******
            //***************************************************** 
            level_1=-45.0; 
            GetTestFrequencies(1.0e6,BandPass,bExtendedFrequency,0.5e6,10e6,0.5e6);
            IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].X_Data_Size=0;
            for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
                {
                    if (testFrequencyVector[frequencyIndex] > 6e9) continue;
                    sampleBin =  CalculateBin(numOfsamples, digSampleRate,&testFrequencyVector[frequencyIndex]);	           
                    double testRefFrequency = 4e9;
                    double filterOn;



                    if( TaskTrace ) cout<<"DCV Debug:1Mhz BP Filter Setup" << endl;
                    RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, testRefFrequency,testFrequencyVector[frequencyIndex], RF_FILTER_BAND_PASS, 200.0e6,200e6);
                    RFDIAG.SetSourcePort(brickIndex, srcPortModule, testRefFrequency, level_1, RF_PORT_SRC_MODE_A);
                    RFDIAG.SetPortSrc (brickIndex, srcPortModule,RF_PORT_SRC_MODE_A, 0.0, false, 1, 0.0);
                    RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
                    RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                    RFDIAG.SetPortRcvIF(brickIndex,  portModuleIndex, RF_PORT_DIPLEXER_7MHZ, 0.0, RF_PORT_FILTER_BP_1MHZ);
                    filterOn =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);

                    if( TaskTrace ) cout<<"DCV Debug:1Mhz BP Filter Measure = " <<  filterOn << "\tFrequency= "<< testFrequencyVector[frequencyIndex]<<endl;

                    //Datalog and Store Data
                    testID  = IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].BaseTestId + int(testFrequencyVector[frequencyIndex]/10e3);
                    if (bExtendedFrequency)
                        limitString = "NoLimitsdB";
                    else
                         IO.Print(limitString,"%s_%d",IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].name,frequencyIndex);
                    GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 0, 0, 0);
                    IO.Print( commentString,  "\t%s Brick %i Module %i Src %s Msr %s Freq %.2eHz",IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );
                    
                    if( using_sim ) filterOn = limitTarget;


                    //for cpk clip when below target limit only for reject band
                    if (((frequencyIndex == 0) ||( frequencyIndex ==(IntS)testFrequencyVector.size()-1)) && (filterOn < limitTarget))
                    {
                      filterOn = limitTarget;   
                    }



                    DlogBool &= pDatalogger->DLog( testID, pinSrc,filterOn, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );




                    IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].Y_Data[IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].X_Data_Size][IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].Y_Data_Size] = filterOn;
                    IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].X_Data[IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].X_Data_Size] = testFrequencyVector[frequencyIndex];
                    IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].X_Data_Size++;


                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                }
                IO.Print(tempString,"%s Br: %d Mod: %d. ",IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].name, brickIndex, portModuleIndex);
                IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].Y_DataLabels[ IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].Y_Data_Size] = tempString;
                IF_FILTER[(int)RF_PORT_FILTER_BP_1MHZ].Y_Data_Size++;


            //*****************************************************
            //*****             Test Detector 5             *******
            //*****************************************************
    		//---------------------------------- 
    		// Detector to Digitizer Slope Test
    		//---------------------------------- 
                
            pDatalogger->DLogSubtitle( (char*)"Check Port Module IF Detector 5" );
    		RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL);	// don't use calfactors
    
    		RF_RCV_PATH path = RF_RCV_PATH_4;  // same path as Cal and Verify
    
            //Set RF Hardware to a known default condition
            RF.Initialize(RF_INITIALIZE_PARTIAL);
            PinML msrPin = pinMsr;
            PinML srcPin = pinSrc;

            // Connect source to measure through the loadboard
            if( TaskTrace ) cout << "RF.ConnectAutoCalLoadBoard( " << pinMsr << ", RF_AUTOCAL_THRU_10DB);" << endl;
            RF.ConnectAutoCalLoadBoard( pinSrc, pinMsr, RF_AUTOCAL_THRU_10DB);
            TIME.Wait( ALBConnectDelay ); 

           // double deltaSlope = RF32Base::CheckDetVsDigDeltaSlope( path, srcPin, msrPin, -55.0, -45.0, -35.0, bPlotDetector5Data);

            double deltaSlope = RF32Base::CheckDetVsDigDeltaSlope( path, srcPin, msrPin, -55.0, -40.0, -35.0, bPlotDetector5Data);
    
            FloatS dlogValue = deltaSlope;

                testID  = Detector5_BaseTestID;
            GetTaskLimits ("RF32_Port_Detector 5_1",  limitTarget,limitLow, limitHigh, 0.0, -0.150, 0.350);
    

            IO.Print( commentString,  "\tIF Detector 5 slope. Brick %i Module %i Src %s Msr %s Freq %.2eHz",brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),testRefFrequency );
            DlogBool &= pDatalogger->DLog( testID, pinSrc,dlogValue, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_NONE, commentString, numDigits );

                ++testID;
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testRefFrequency, level_2, RF_PORT_SRC_MODE_A);
                
                power_3=RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_5);
                ++testID;
                GetTaskLimits ("RF32_Port_Detector 5_2",  limitTarget,limitLow, limitHigh, 0.0, 2.0, 2.0);
                IO.Print( commentString,  "\tDetector 5 level = %.2fdB Brick %i Module %i Src %s Msr %s Freq %.2eHz",level_2,brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),testRefFrequency );
                DlogBool &= pDatalogger->DLog( testID, pinSrc,power_3, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits );
                
                
             //*****************************************************
            //*****             Test DSA_7                  *******
            //*****************************************************
            pDatalogger->DLogSubtitle( (char*)"Check Port Module Source Output DSA(7)" );

            GetTestFrequencies(0.0,Wideband,bExtendedFrequency,freqStartValue,freqStopValue,freqStepValue);      //get test frequencies    

            dsaStepSize=4.0;
            level_1=-30.0; 
            DSA_7.X_Data_Size=0;
            for (double dsaValue = 0.0; dsaValue <32.0; dsaValue += dsaStepSize)              //tests every combination, may need to just test bits for speed
            {
                FloatM1D dataArray1;
                FloatM1D dataArray2;
                double refMeasurement;
                LOOffset =1.101e6;

                if( TaskTrace ) cout<<"DCV Debug:DSA 7 Setup" << endl;
                RF.SetMeasureUser(pinMsr, RF_REFLECTED, -10.0, testRefFrequency,LOOffset, RF_FILTER_LOW_PASS,200.0e6,200.0e6);                   
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testRefFrequency, level_1, RF_PORT_SRC_MODE_A);
                RFDIAG.SetPortSrc (brickIndex, portModuleIndex,RF_PORT_SRC_MODE_A, 0.0, true, 1, 0.0);
                RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
                RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                RFDIAG.SetPortRcvIF(brickIndex,  portModuleIndex, RF_PORT_DIPLEXER_7MHZ,dsaValue, RF_PORT_FILTER_BP_1MHZ);
               // power_3=RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_5);
 
                digSampleRate =  4.096e6;
                numOfsamples =4096;
                sampleBin =1101;
                power_3 =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,sampleBin);
                if( TaskTrace ) cout<<"DCV Debug:DSA 7 Measure = " <<  power_3 << "\tFrequency= "<< testRefFrequency<<endl;

                if (dsaValue == 0.0) //Ref Measurement
                {
                    //datalog
                    testID  = DSA_7.BaseTestId +  100;
                    GetTaskLimits ("RF32_Port_DSA7_REF",  limitTarget,limitLow, limitHigh, 0.0, 2.0, 2.0);
                    //Uses DSA set value as target, limits come from xml file
                    IO.Print( commentString,  "\tDSA7_Ref Brick %i Module %i Src %s Msr %s Freq %.2eHz", brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),testRefFrequency );
                    if( using_sim ) power_3 = limitTarget;
                    DlogBool &= pDatalogger->DLog( testID, pinSrc,power_3, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );

                    refMeasurement =power_3;
                }
                power_3 = refMeasurement - power_3;

                //datalog and save data
                testID  = DSA_7.BaseTestId  + (int)dsaValue;
                GetTaskLimits (DSA_7.name, limitTarget, limitLow, limitHigh, 0.0, 2.0, 2.0);
                //Uses DSA set value as target, limits come from xml file
                IO.Print( commentString,  "\t%s Brick %i Module %i Src %s Msr %s Freq %.2eHz",DSA_7.name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),GetGabPin(ports[portNum-1]).GetName(),testRefFrequency );

                if( using_sim ) power_3 = limitTarget;
                DlogBool &= pDatalogger->DLog( testID,pinSrc,power_3, dsaValue, dsaValue-limitLow, dsaValue+limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
                DSA_7.Y_Data[DSA_7.X_Data_Size][DSA_7.Y_Data_Size] = power_3;
                DSA_7.X_Data[DSA_7.X_Data_Size] = dsaValue;
                DSA_7.X_Data_Size++;
            }//dsaValue

            IO.Print(tempString,"%s Br: %d Mod: %d. ",DSA_7.name, brickIndex, portModuleIndex);
            DSA_7.Y_DataLabels[DSA_7.Y_Data_Size] = tempString;                
            DSA_7.Y_Data_Size++;
            RFDIAG.SetPortRcvIF(brickIndex,portModuleIndex, RF_PORT_DIPLEXER_BYPASS, 0.0,RF_PORT_FILTER_BP_1MHZ);
            RFDIAG.SetLO(brickIndex,  portModuleIndex, 4e9, false, RF_PORT_SRC_MODE_A);
            RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testRefFrequency, -80.0, RF_PORT_SRC_MODE_A);

        }//for port module
    }//for brick

    if (bPlotData == true)
    {
        PlotData(&IF_Amplifiers_U58,"dB");
        PlotData(&IF_Amplifiers_U72,"dB");    
        PlotData(&Discrim[0],"dB");    //3.2Ghz
        PlotData(&Discrim[1],"dB");    //1.6Ghz
        PlotData(&Discrim[2],"dB");    //Bypass
        PlotData(&Diplexer[0],"dB");    //7mhz
        PlotData(&Diplexer[1],"dB");    //50mhz
        PlotData(&Diplexer[2],"dB");    //200mhz
        PlotData(&Diplexer[3],"dB");    //bypass
        PlotData(&IF_FILTER[0],"dB");    //1Mhz BP
        PlotData(&IF_FILTER[1],"dB");    //25Mhz 
        PlotData(&IF_FILTER[2],"dB");    //50Mhz
        PlotData(&IF_FILTER[3],"dB");    //100Mhz
        PlotData(&IF_FILTER[4],"dB");    //200Mhz
        PlotData(&DSA_7,"dB");           

    }//if Plot Data    
}//End of test IF circuit


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                              Port Module LO Circuit test                           
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CheckPortModule::PortModule_LO_Circuit()
{
    UnsignedS MaxBricks = RFDIAG.GetNumBricks();
    UnsignedS defaultPort =1;
    UnsignedS BaseTestId = 0;
    UnsignedS testID;
    UnsignedS numDigits =4;

    PinM datalogpin;
    
    StringS  tempString;
    StringS limitString;
    StringS commentString;
    FloatS limitTarget, limitLow, limitHigh;

    FloatS power_1,power_2;
    FloatS level_1=  10.0;
    FloatS level_2= -10.0;
    FloatS gain;
    FloatS logAmpGain,logAmpOffset;
    FloatS LOOffset = 1.101E6;
    FloatS LoAmp=-10.0;
 
    //Struct_SaveDataPortModule LODetector; << moved to header becaused of crash in U1703 with tester booted in Centos7 -- SPR166709
    LODetector.name = "RF32_Port_LODetector";
    LODetector.X_DataLabel = "Frequency";
    LODetector.X_Data_Size=0;
    LODetector.Y_Data_Size=0;
    LODetector.BaseTestId = 0;

/*
    cout <<  endl << endl <<"********************************************************" <<  endl;
    cout <<                 "************     Check Port LO Input       *************" <<  endl;
    cout <<                 "********************************************************" <<  endl<<endl;
*/
    StringS rfTitle = "RF32CheckPortModule_LO";
    pDatalogger->DLogTestTitle( rfTitle );
    for (UnsignedS brickIndex = 1; brickIndex <= MaxBricks; ++brickIndex)
    {

        if (brickIndex ==1 )
            datalogpin = GetGabPin(1);
        else
            datalogpin = GetGabPin(2);


        for (UnsignedS  portModuleIndex = 1; portModuleIndex <=4 ;++portModuleIndex)
        {

            GetTestFrequencies(0.0,Wideband,bExtendedFrequency,freqStartValue,freqStopValue,freqStepValue);                    //get wide band frequencies

            level_1=  10.0;
            level_2= -10.0;
            LOOffset = 1.101E6;

            //RFDIAG.SetLO(brickIndex,  portModuleIndex, testRefFrequency, level_1, RF_PORT_SRC_MODE_A);
            RFDIAG.SetPortRcvRF(brickIndex,  portModuleIndex, false, RF_PORT_DISCRIMINATOR_BYPASS, false,true, true);
            RFDIAG.SetSourceMux (brickIndex, 3, testRefFrequency,level_1, RF_MUX_INPUT_A);
            RFDIAG.SetMuxOutput (brickIndex, 3, portModuleIndex,0.0, true);

            power_1=RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_4); 
            RFDIAG.SetSourceMux (brickIndex, 3, testRefFrequency,level_2, RF_MUX_INPUT_A);
            power_2 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_4); 

            logAmpGain = (power_1-power_2)/(level_1-level_2);
            logAmpOffset = level_1 - power_1/logAmpGain;  


            testID  = BaseTestId +  int(testRefFrequency/10e6);
            GetTaskLimits ("RF32_Port_LODetectorGain", limitTarget, limitLow, limitHigh, -0.024, -0.025, -0.023);
            IO.Print( commentString,  "\tLODetectorGain Brick %i Module %i Freq %.2eHz ", brickIndex , portModuleIndex,testRefFrequency );

            if( using_sim ) logAmpGain = limitTarget;
            DlogBool &= pDatalogger->DLog( testID,datalogpin,logAmpGain, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_NONE, commentString, numDigits );
            testID +=100000;
            GetTaskLimits ("RF32_Port_LODetectorOffset", limitTarget, limitLow, limitHigh, -30.0, -33.0, -27.0);
            IO.Print( commentString,  "\tLODetectorOffset Brick %i Module %i Freq %.2eHz", brickIndex , portModuleIndex,testRefFrequency );
            
            if( using_sim ) power_3 = limitTarget;
            DlogBool &= pDatalogger->DLog( testID, datalogpin,logAmpOffset, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_NONE, commentString, numDigits );

            LODetector.X_Data_Size=0;
            testID +=100000;
            for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
            {   
                level_1=13.0;
                RFDIAG.SetSourceMux (brickIndex, 3, testFrequencyVector[frequencyIndex],level_1, RF_MUX_INPUT_A);
                power_4 =RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_4)/logAmpGain + logAmpOffset;

                //savedata
                if (bExtendedFrequency)
                    limitString = "NoLimitsdB";
                else
                     IO.Print(limitString,"%s_%d",LODetector.name,frequencyIndex);
    
                testID  = testID +  int(testFrequencyVector[frequencyIndex]/10e6);
                GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, -28.0, -31.0, -25.0);  
                //Uses DSA set value as target, limits come from xml file
                IO.Print( commentString,  "\t%s Brick %i Module %i Freq %.2eHz ",LODetector.name,brickIndex,portModuleIndex,(FloatS)testFrequencyVector[frequencyIndex] );

                if( using_sim ) power_4 = limitTarget;
                DlogBool &= pDatalogger->DLog( testID, datalogpin,power_4, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );

                LODetector.Y_Data[LODetector.X_Data_Size][LODetector.Y_Data_Size] = power_4;     
                LODetector.X_Data[LODetector.X_Data_Size] = testFrequencyVector[frequencyIndex];
                LODetector.X_Data_Size++;
                if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
            }
            
            
            IO.Print(tempString,"%s Br: %d Mod: %d. ",LODetector.name, brickIndex, portModuleIndex);
            LODetector.Y_DataLabels[LODetector.Y_Data_Size] = tempString;                
            LODetector.Y_Data_Size++;

        }//for port module
    }//for Brick

    //Plot data if enabled
    if (bPlotData == true)
    {
        PlotData(&LODetector,"dB");
    }

}//end LO test


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                              Port Module Noise Source test                           
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CheckPortModule::PortModule_NoiseSource()
{
    FloatS limitTarget, limitLow, limitHigh;
    FloatS power_1,power_2;
    FloatS noiseOn,noiseOff;
    FloatS mean;
    FloatS level_1=  -30.0;
    FloatS level_2= -10.0;
    FloatS LOOffset = 1.101e6;
	FloatS digSampleRate;
	if ( RFDIAG.IsHummingbird() )
	{
		digSampleRate = 4.096e6;// 3.072e6; //1.024e6;//
	}
	else
	{
		digSampleRate = 1.024e6;// 4.096e6;
	}
    UnsignedS digNumSamples = 1024;
    int numofAverages = 32;
    FloatS samplingWaitTime = 1.1 * digNumSamples/digSampleRate;


    FloatS gain;
    FloatM1D dataArray1(digNumSamples);
    FloatM1D dataArray2(digNumSamples*numofAverages);
    FloatM2D LB_NoiseCalFactors(1,17);
	FloatS pinSrc_pinMsr_LB_S21Abs;	   //Load Board S21 cal Factor for pinMsr to pinSrc from LB Cal File

    FloatS  ExTarget, LoTarget, HiTarget;
    BoolS rtnBool;

    FloatM2D LB_CalFactors(1,13);
    FloatM1D FrequencyM1D(1);
    FloatS pinMsr_pinSrc_LB_S21;
    FloatS NS_to_MsrPin_loss;
    FloatS LBnsENRdB;
    FloatS LBnsENR;
    FloatS Fsys;
    FloatS Rx_Ycal;

    FloatS          pinSrc_ENR;
    FloatS          pinSrc_ENR_dB;

    UnsignedS numDigits = 4;
    UnsignedS baseTestId = 0;
    UnsignedS testID;

    StringS tempString;
    StringS commentString;
    StringS limitString;
    
    double LBNoiseOnArray[800];
    double LBNoiseOffArray[800];
    double PortnoiseOffArray[800];
    double PortnoiseOnArray[800];
    double FsysArray[800];

    
    UnsignedS MaxBricks = RFDIAG.GetNumBricks();
    UnsignedS defaultPort =1;
    
    PinM pinSrc;
    PinM pinMsr;

    FloatM2D SimData_M2D;

    UnsignedS baseTesID = 0;


    LBNoiseSourceOff.name ="RF32_Port_LB_NoiseSourceOff" ;
    LBNoiseSourceOff.X_DataLabel = "Frequency";
    LBNoiseSourceOff.Y_Data_Size=2;
    LBNoiseSourceOff.BaseTestId = baseTesID + 0000;

    LBNoisesSourceOn.name ="RF32_Port_LB_NoiseSourceOn" ;
    LBNoisesSourceOn.X_DataLabel = "Frequency";
    LBNoisesSourceOn.Y_Data_Size=2;
    LBNoisesSourceOn.BaseTestId = baseTesID + 100000;

    NFsysdB.name ="RF32_Port_NFSys" ;
    NFsysdB.X_DataLabel = "Frequency";
    NFsysdB.Y_Data_Size=2;
    NFsysdB.BaseTestId = baseTesID + 200000;

    NoiseSourceOff.name ="RF32_Port_NoiseSourceOff" ;
    NoiseSourceOff.X_DataLabel = "Frequency";
    NoiseSourceOff.Y_Data_Size=2;
    NoiseSourceOff.BaseTestId = baseTesID + 300000;

    NoisesSourceOn.name ="RF32_Port_NoiseSourceOn" ;
    NoisesSourceOn.X_DataLabel = "Frequency";
    NoisesSourceOn.Y_Data_Size=2;
    NoisesSourceOn.BaseTestId = baseTesID +  400000;

    NoisesSourceENR.name ="RF32_Port_NoiseSourceENR" ;
    NoisesSourceENR.X_DataLabel = "Frequency";
    NoisesSourceENR.Y_Data_Size=2;
    NoisesSourceENR.BaseTestId = baseTesID + 500000;

    

    //****** The code below was added to handle the different noise characteristics between Diamondx and xseries testers **********
    PinM DutPowerPin;
    DutPowerPin = "SDUP48V1";
    if (DutPowerPin.Valid())  //pin is only valid on DiamondX
    {
        NoisesSourceENR.name ="DiamondX_RF32_Port_NoiseSourceENR" ;
        NoiseSourceOff.name ="DiamondX_RF32_Port_NoiseSourceOff" ;
        NoisesSourceOn.name ="DiamondX_RF32_Port_NoiseSourceOn" ;
        LBNoisesSourceOn.name ="DiamondX_RF32_Port_LB_NoiseSourceOn" ;
        LBNoiseSourceOff.name ="DiamondX_RF32_Port_LB_NoiseSourceOff" ;
        NFsysdB.name ="DiamondX_RF32_Port_NFSys" ;
    }
    else
    {
        NoisesSourceENR.name ="XSeries_RF32_Port_NoiseSourceENR" ;
        NoiseSourceOff.name ="XSeries_RF32_Port_NoiseSourceOff" ;
        NoisesSourceOn.name ="XSeries_RF32_Port_NoiseSourceOn" ;
        LBNoisesSourceOn.name ="XSeries_RF32_Port_LB_NoiseSourceOn" ;
        LBNoiseSourceOff.name ="XSeries_RF32_Port_LB_NoiseSourceOff" ;
        NFsysdB.name ="XSeries_RF32_Port_NFSys" ;
    }



//********************************************************************
//***************        Check Port Noise          *******************
//********************************************************************
    StringS rfTitle = "RF32CheckPortModule_NoiseSource";
    pDatalogger->DLogTestTitle( rfTitle );


     if ( TaskTrace )   cout << "*****        RF32 IF Diplexer Value = "<< diplexerValue<<endl;
     if ( TaskTrace )   cout << "*****        RF32 IF Filter Value = "<<    filterValue <<endl;

    GetTestFrequencies(0.0,Wideband,bExtendedFrequency,freqStartValue,freqStopValue,freqStepValue); 
    if ( TaskTrace ) cout << "Got Test frequencies"<<endl;

    for (UnsignedS brickIndex = 1; brickIndex <= MaxBricks; ++brickIndex)
    {
        for (UnsignedS  portModuleIndex = 1; portModuleIndex <=4 ;++portModuleIndex)
        {
            for (IntS PortModuleInput = 1; PortModuleInput <= 4; ++PortModuleInput)
            {
                if (TaskTrace) cout << "DCV Debug:Reset All Modules" << endl;
                ResetMuxesAndPorts();




                for (int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++) for (UnsignedS mux = 1; mux <= 2; ++mux)
                    {
                        RFDIAG.ResetMux(brickNum, mux);
                        RFDIAG.SetSourceMux(brickNum, mux, 100e6, -120, RF_MUX_ISOLATED);

                    }



                for (int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++) if (AutoCalLBType = RF_AUTOCAL_32)
                    {
                        if (TaskTrace) cout << "DCV Debug:Turn Off Vaunix Source" << endl;
                        RF.SetAutoCalLoadBoardExternalSourceOn();
                        RF.SetAutoCalLoadBoardExternalSourceOff();
                    }
                if (TaskTrace) cout << "DCV Debug:Turn Off Generators" << endl;

                //get the RF32  port number based on brick port mod and port
                int portNum = (brickIndex - 1) + (portModuleIndex - 1) * 2 + (PortModuleInput - 1) * 8 + 1;
                //int portNum =(brickIndex-1) + (portModuleIndex-1)*2 + 8 +1;
                pinSrc = GetGabPin(ports[portNum - 1]);
                pinMsr = GetGabPin(pairports[portNum - 1]);



                // if (portNum != 1 ) continue;

//For repeatibilty purposes
//pinSrc = GetGabPin(ports[0]);
//pinMsr = GetGabPin(pairports[0]);
                if ( TaskTrace ) cout<<"DCV Debug:Brick " << brickIndex << "    portModuleIndex " << portModuleIndex <<"   PinSrc "   <<pinSrc   <<"   pinMsr "   <<pinMsr    <<endl;

                /*int msrPortModule;
                switch (portModuleIndex)
                {
                case 1: msrPortModule = 2; break;
                case 2: msrPortModule = 1; break;
                case 3: msrPortModule = 4; break;
                case 4: msrPortModule = 3; break;
                }*/
                if ( TaskTrace ) cout<<"DCV Debug:Resolve Setup" << endl;
                RF.DefineSetup ("MySetup", pinSrc,RF_SOURCE_CW);
                RF.DefineSetup ("MySetup", pinMsr,RF_MEASURE);
                RF.ResolveSetup("MySetup");

                NoisesSourceENR.X_Data_Size=0;
                NoiseSourceOff.X_Data_Size=0;
                NoisesSourceOn.X_Data_Size=0;
                LBNoiseSourceOff.X_Data_Size=0;
                LBNoisesSourceOn.X_Data_Size=0;
                NFsysdB.X_Data_Size=0;

                if ( TaskTrace ) cout<<"DCV Debug:Connect RF32 LB" << endl;
                RF.ConnectAutoCalLoadBoard (pinMsr, RF_AUTOCAL_NOISE_SOURCE);

                //*****************************************************
                //******               Calculate NFsys        *********
                //***************************************************** 
                if ( TaskTrace ) cout<<"DCV Debug:NFSys Noise Off Measurement" << endl;            // 
                //Noise Off
                RF.SetAutoCalLoadBoardNoiseSource (RF_NOISE_OFF);
                level_1=-76.0; 

                RFDIAG.ConnectTrigger(pinMsr);
                RF.SetDigitizer (pinMsr, digSampleRate, digNumSamples, 100e6, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numofAverages, true);
                TIME.Wait(ALBConnectDelay);

                for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
                {
                    if ( TaskTrace ) cout <<" Set Measure User. Frequency " <<testFrequencyVector[frequencyIndex]<< "noiseFilterType " << filterValue << "\tfilterValue: "<< filterValue <<"\tDiplexerValue "<<diplexerValue <<endl;
                    //RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_1 ,RF_SCALAR, level_1, testFrequencyVector[frequencyIndex],LOOffset, noiseFilterType, filterValue,diplexerValue);

                    RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_1 ,RF_SCALAR, level_1, testFrequencyVector[frequencyIndex],LOOffset, RF_FILTER_BAND_PASS, 1e6,7e6);

                    if ( TaskTrace ) cout <<" Set Digitizer" <<endl;
                    RF.Prepare();
                    if( frequencyIndex==0)
                        TIME.Wait( DigitizerDelay);
                    else
                        TIME.Wait( FrequencyDelay );

                    noiseOff=0.0;
                    if ( TaskTrace ) cout <<" Start Digitizer" <<endl;
                    RF.StartMeasure(pinMsr);
                   // RF.SetQuietMode (true);
                    for (int n = 0; n< numofAverages;n++)
                    {
                        RFDIAG.GenerateTrigger(pinMsr);
                        ForceTrigger(pinMsr);   //Force the trigger to happen now by reading a test registerin the DigHsb
                        TIME.Wait(samplingWaitTime*2);
                    }


                    if(RFDumpTrace) 
                        for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                         RFDIAG.Dump(brick);

                    RF.ReadTimeDomain (pinMsr, RF_DATA_RAW, dataArray2, UTL_VOID);
                    noiseOff=0;
                    for (int n = 0; n< numofAverages;n++)
                    {
                        IntS start = n * digNumSamples;
                        IntS stop = start + digNumSamples-1;
                        dataArray1[SITE_1] = dataArray2[SITE_1].Slice(start,stop);
                        FloatS average = MATH.Average(dataArray1[SITE_1]);
                        dataArray1[SITE_1] = dataArray1[SITE_1] - average;
                        noiseOff += MATH.SumOfSquares(dataArray1[SITE_1]) / digNumSamples;
                        if ( TaskTrace ) cout<< "DCV Debug: LB Noise off "<< MATH.SumOfSquares(dataArray1[SITE_1]) / digNumSamples <<endl;
                    }

                    LBNoiseOffArray[frequencyIndex] = noiseOff/numofAverages;

                    if ( TaskTrace )  cout<<"DCV Debug:NFSys Noise Off= " << LBNoiseOffArray[frequencyIndex]<<endl;
                    if ( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();

                }  

                DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);
                if ( TaskTrace )  cout<<"DCV Debug:NFSys Noise On Mesurement" << endl;
                //Noise On
                RF.SetAutoCalLoadBoardNoiseSource (RF_NOISE_ON);  
                RFDIAG.ConnectTrigger(pinMsr);
                RF.SetDigitizer (pinMsr, digSampleRate, digNumSamples, 100e6, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numofAverages, true);
                RF.Prepare();
                TIME.Wait( ALBConnectDelay );

                for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
                {
                    RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_1 ,RF_SCALAR, level_1, testFrequencyVector[frequencyIndex],LOOffset, RF_FILTER_BAND_PASS, 1e6,7e6);
                    noiseOff=0.0;
                    if( frequencyIndex==0)
                        TIME.Wait( DigitizerDelay);
                    else
                        TIME.Wait( SourceDelay );
                    RF.StartMeasure(pinMsr);

                   // RF.SetQuietMode (true);
                    for (int n = 0; n< numofAverages;n++)
                    {
                        RFDIAG.GenerateTrigger(pinMsr);
                        ForceTrigger(pinMsr);   //Force the trigger to happen now by reading a test registerin the DigHsb
                        TIME.Wait(samplingWaitTime*2);
                    }
                  //  RF.SetQuietMode (false);
                    RF.ReadTimeDomain (pinMsr, RF_DATA_RAW, dataArray2, UTL_VOID);

                    noiseOn=0;

                    for (int n = 0; n< numofAverages;n++)
                    {
                        IntS start = n * digNumSamples;
                        IntS stop = start + digNumSamples-1;
                        dataArray1[SITE_1] = dataArray2[SITE_1].Slice(start,stop);
                        FloatS average = MATH.Average(dataArray1[SITE_1]);
                        dataArray1[SITE_1] = dataArray1[SITE_1] - average;
                        noiseOn += MATH.SumOfSquares(dataArray1[SITE_1]) / digNumSamples;
                        if ( TaskTrace ) cout<< "DCV Debug:LB Noise on  "<< MATH.SumOfSquares(dataArray1[SITE_1]) / digNumSamples <<endl;
                    }

                    LBNoiseOnArray[frequencyIndex] = noiseOn/numofAverages;
                    if ( TaskTrace )  cout<<"DCV Debug:NFSys Noise On= " << LBNoiseOnArray[frequencyIndex]<<endl;
                    if ( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                }

                DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);

                if ( TaskTrace )  cout<<"DCV Debug:NFSys Calculations" << endl;
                for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
                {
                    FrequencyM1D[SITE_1][0] = testFrequencyVector[frequencyIndex];
                    if ( TaskTrace ) cout  <<"DCV Debug:NFSys Read RF32 LB cal factors" << endl;
                    RF.ReadAutoCalLoadBoardFactors (pinSrc,RF_AUTOCAL_NOISE_SOURCE, FrequencyM1D, LB_NoiseCalFactors,SimData_M2D);
                    if ( TaskTrace ) cout  <<"DCV Debug:NFSys RF32 LB cal factors Read" << endl;

                    //Check for bad cal factors
                    if( !using_sim )
                    {
                        if (pow(LB_NoiseCalFactors[SITE_1][0][2],2) + pow(LB_NoiseCalFactors[SITE_1][0][3],2)== 0)
                            NS_to_MsrPin_loss = 1;
                        else
                            NS_to_MsrPin_loss = 1/  (pow(LB_NoiseCalFactors[SITE_1][0][2],2) + pow(LB_NoiseCalFactors[SITE_1][0][3],2));

                        if (LB_NoiseCalFactors[SITE_1][0][8] == 0)
                            LBnsENR =32.0;
                        else
                            LBnsENR = LB_NoiseCalFactors[SITE_1][0][8]; //RF16 LB NS ENR is in linear unit
                    }
                    else
                    {
                        NS_to_MsrPin_loss = 1;
                        LBnsENR =32.0;
                    }

                    Rx_Ycal = LBNoiseOnArray[frequencyIndex] / LBNoiseOffArray[frequencyIndex];   
                    if (Rx_Ycal== 1)    //avoid divide by zero
                        Fsys = 1e21;
                    else
                        Fsys  = LBnsENR/(NS_to_MsrPin_loss *(Rx_Ycal -1.0));

                    FsysArray[frequencyIndex] =Fsys;
                    if ( TaskTrace ) cout <<"DCV Debug:NFSys  NS_to_MsrPin_loss= " << NS_to_MsrPin_loss <<"     LBnsENR= "<< LBnsENR <<"    pinMsr_pinSrc_LB_S21 =" << pinMsr_pinSrc_LB_S21<<endl;

                    //Datalog LB Noise Off
                    limitString=LBNoiseSourceOff.name;
                    testID = LBNoiseSourceOff.BaseTestId + int(testFrequencyVector[frequencyIndex]/10e6);
                    //LBNoiseSourceOff.BaseTestId +=1000;
                    rtnBool = GetPWLTaskLimits(limitString, testFrequencyVector[frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    if ( TaskTrace ) cout <<"Target " << limitTarget << "\tLow Limit " << limitLow << "\tHigh Limit " << limitHigh<<endl; 
                    LBNoiseSourceOff.Y_Data[LBNoiseSourceOff.X_Data_Size][0] = 0;     
                    LBNoiseSourceOff.Y_Data[LBNoiseSourceOff.X_Data_Size][1] = limitHigh;
                    IO.Print( commentString,  "\t%s Brick %i  Module %i LB Noise Source Rec %s Freq %.3eHz ",LBNoiseSourceOff.name ,brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );                    
                    if( using_sim ) LBNoiseOffArray[frequencyIndex] = limitTarget;
                    DlogBool &= pDatalogger->DLog( testID, pinMsr,LBNoiseOffArray[frequencyIndex], limitTarget, limitLow, limitHigh, DLOG_SCALE_MICRO, DLOG_UNIT_WATT, commentString, numDigits );

                    //Datalog LB Noise On
                    limitString = LBNoisesSourceOn.name;
                    testID = LBNoisesSourceOn.BaseTestId + int(testFrequencyVector[frequencyIndex]/10e6);
                    //LBNoisesSourceOn.BaseTestId +=1000;
                    rtnBool = GetPWLTaskLimits(limitString, testFrequencyVector[frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    LBNoisesSourceOn.Y_Data[LBNoisesSourceOn.X_Data_Size][0] = 0;     
                    LBNoisesSourceOn.Y_Data[LBNoisesSourceOn.X_Data_Size][1] = limitHigh;
                    IO.Print( commentString,  "\t%s Brick %i Module %i LB Noise Source Rec %s Freq %.3eHz ",LBNoisesSourceOn.name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );
                    if( using_sim ) LBNoiseOnArray[frequencyIndex] = limitTarget;
                    DlogBool &= pDatalogger->DLog( testID, pinMsr,LBNoiseOnArray[frequencyIndex], limitTarget, limitLow, limitHigh, DLOG_SCALE_MICRO, DLOG_UNIT_WATT, commentString, numDigits );

                    //Datalog NFSys
                    limitString=NFsysdB.name;
                    testID = NFsysdB.BaseTestId + int(testFrequencyVector[frequencyIndex]/10e6);
                    //NFsysdB.BaseTestId +=1000;
                    rtnBool = GetPWLTaskLimits(limitString, testFrequencyVector[frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    NFsysdB.Y_Data[NFsysdB.X_Data_Size][0] = limitLow;     
                    NFsysdB.Y_Data[NFsysdB.X_Data_Size][1] = limitHigh;
                    IO.Print( commentString,  "\t%s Brick %i  Module %i LB Noise Source Rec %s Freq %.3eHz ",NFsysdB.name, brickIndex , portModuleIndex,GetGabPin(pairports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );
                    FloatS fsysdb = 10*log10(Fsys);
                    if( using_sim )fsysdb = limitTarget;
                    DlogBool &= pDatalogger->DLog( testID, pinMsr,fsysdb, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_NONE, commentString, numDigits );
                    LBNoiseSourceOff.Y_Data[LBNoiseSourceOff.X_Data_Size][LBNoiseSourceOff.Y_Data_Size] = LBNoiseOffArray[frequencyIndex];     
                    LBNoiseSourceOff.X_Data[LBNoiseSourceOff.X_Data_Size] = testFrequencyVector[frequencyIndex];
                    LBNoiseSourceOff.X_Data_Size++;

                    LBNoisesSourceOn.Y_Data[LBNoisesSourceOn.X_Data_Size][LBNoisesSourceOn.Y_Data_Size] = LBNoiseOnArray[frequencyIndex];     
                    LBNoisesSourceOn.X_Data[LBNoisesSourceOn.X_Data_Size] = testFrequencyVector[frequencyIndex];
                    LBNoisesSourceOn.X_Data_Size++;

                    NFsysdB.Y_Data[NFsysdB.X_Data_Size][NFsysdB.Y_Data_Size] = 10*log10(Fsys + 1.0e-21);     
                    NFsysdB.X_Data[NFsysdB.X_Data_Size] = testFrequencyVector[frequencyIndex];
                    NFsysdB.X_Data_Size++;

                    if ( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();

                }

            //***************************************************************
            //******               Calculate Noise Source ENR        *********
            //**************************************************************** 
            RF.ConnectAutoCalLoadBoard (pinSrc, pinMsr, RF_AUTOCAL_THRU);
            TIME.Wait(ALBConnectDelay);
            level_1=-76.0;  

            //Noise Off
            if( TaskTrace ) cout  <<"DCV Debug:ENR Measure Internal Noise Source Off" << endl;
            RFDIAG.ConnectTrigger(pinMsr);
            RF.SetDigitizer (pinMsr, digSampleRate, digNumSamples, 100e6, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numofAverages, true);
            RF.Prepare();

            for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
            {             
                RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_1 ,RF_SCALAR, level_1, testFrequencyVector[frequencyIndex],LOOffset, RF_FILTER_BAND_PASS, 1e6,7e6);
                RF.SetSourceNoise(pinSrc, 10e6); 
                RF.SetNoiseSource(pinSrc,RF_NOISE_OFF);
                RF.StartMeasure(pinMsr);
                if( frequencyIndex==0)
                    TIME.Wait( DigitizerDelay);
                else
                    TIME.Wait( FilterDelay );

                for (int n = 0; n< numofAverages;n++)
                {
                    RFDIAG.GenerateTrigger(pinMsr);
                    ForceTrigger(pinMsr);   //Force the trigger to happen now by reading a test registerin the DigHsb
                    TIME.Wait(samplingWaitTime*2);
                }

                if( RFDumpTrace)
                {
                    cout << "Cold Noise" <<endl;
                    cout<< "Frequency: "<< testFrequencyVector[frequencyIndex]  <<endl;
                    for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)     
                        RFDIAG.Dump( brickNum);
                }

                RF.ReadTimeDomain (pinMsr, RF_DATA_RAW, dataArray2, UTL_VOID);
                noiseOff=0;
                for (int n = 0; n< numofAverages;n++)
                {
                    IntS start = n * digNumSamples;
                    IntS stop = start + digNumSamples-1;
                    if ( TaskTrace ) cout <<" Start " <<start << "   Stop " << stop <<endl;                        
                    dataArray1[SITE_1] = dataArray2[SITE_1].Slice(start,stop);
                    FloatS average = MATH.Average(dataArray1[SITE_1]);
                    dataArray1[SITE_1] = dataArray1[SITE_1] - average;
                    
                    if ( TaskTrace ) cout<< "Port Noise off "<< MATH.SumOfSquares(dataArray1[SITE_1]) / digNumSamples <<endl;
                    noiseOff += MATH.SumOfSquares(dataArray1[SITE_1]) / digNumSamples;
                }

                PortnoiseOffArray[frequencyIndex] = noiseOff/numofAverages;
                if( TaskTrace ) cout  <<"DCV Debug:ENR Internal Noise Source Off= " <<PortnoiseOffArray[frequencyIndex] <<endl;
                if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
            }

            DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);
            //Noise On
            if( TaskTrace ) cout  <<"DCV Debug:ENR Measure Internal Noise Source On" << endl;
            RF.SetSourceNoise(pinSrc, 10e6); 
            RF.SetNoiseSource(pinSrc,RF_NOISE_ON);
            noiseOn=0.0;    
            RFDIAG.ConnectTrigger(pinMsr);
            RF.SetDigitizer (pinMsr, digSampleRate, digNumSamples, 100e6, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numofAverages, true);
            RF.Prepare();
            for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
            { 
                RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_1 ,RF_SCALAR, level_1, testFrequencyVector[frequencyIndex],LOOffset, RF_FILTER_BAND_PASS, 1e6,7e6);
                RF.SetSourceNoise(pinSrc, 10e6); 
                RF.SetNoiseSource(pinSrc,RF_NOISE_ON);
                RF.StartMeasure(pinMsr);
                 if( frequencyIndex==0)
                    TIME.Wait( DigitizerDelay);
                else
                    TIME.Wait( FilterDelay );

                for (int n = 0; n< numofAverages;n++)
                {
                    RFDIAG.GenerateTrigger(pinMsr);
                    ForceTrigger(pinMsr);   //Force the trigger to happen now by reading a test registerin the DigHsb
                    TIME.Wait(samplingWaitTime*2);
                }

                if( RFDumpTrace)
                {
                    cout << "Hot Noise" <<endl;
                    cout<< "Frequency: "<< testFrequencyVector[frequencyIndex]  <<endl;
                    for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)     
                        RFDIAG.Dump( brickNum);
                }
                RF.ReadTimeDomain (pinMsr, RF_DATA_RAW, dataArray2, UTL_VOID);
                if ( TaskTrace ) cout   << "Number of averages: " << numofAverages << "   Size of array needed:"<< digNumSamples * numofAverages <<  endl;
                noiseOn=0;
                for (int n = 0; n< numofAverages;n++)
                {
                    IntS start = n * digNumSamples;
                    IntS stop = start + digNumSamples-1;
                    if ( TaskTrace ) cout <<" Start " <<start << "   Stop " << stop <<endl;                        
                    dataArray1[SITE_1] = dataArray2[SITE_1].Slice(start,stop);
                    FloatS average = MATH.Average(dataArray1[SITE_1]);
                    dataArray1[SITE_1] = dataArray1[SITE_1] - average;
                    if ( TaskTrace ) cout<< "Port  Noise on  "<< MATH.SumOfSquares(dataArray1[SITE_1]) / digNumSamples <<endl;
                    noiseOn += MATH.SumOfSquares(dataArray1[SITE_1]) / digNumSamples;
               }
               PortnoiseOnArray[frequencyIndex] = noiseOn/numofAverages;

               if( TaskTrace ) cout  <<"DCV Debug:ENR Internal Noise Source On= " <<PortnoiseOnArray[frequencyIndex] <<endl;
               if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();

            }
            RF.SetNoiseSource(pinSrc,RF_NOISE_OFF);
            DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);


            if( TaskTrace ) cout  <<"DCV Debug:ENR Calculations" << endl;
            for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
            {
                FrequencyM1D[SITE_1][0] = testFrequencyVector[frequencyIndex];
                RF.ReadAutoCalLoadBoardFactors (pinSrc,RF_AUTOCAL_NOISE_SOURCE, FrequencyM1D, LB_NoiseCalFactors,SimData_M2D);
                RF.ReadAutoCalLoadBoardFactors (pinSrc, pinMsr, RF_AUTOCAL_THRU, FrequencyM1D, LB_CalFactors,SimData_M2D);

                if( !using_sim )
                {
                    if (pow(LB_CalFactors[SITE_1][0][2],2) + pow(LB_CalFactors[SITE_1][0][3],2)== 0)
                        pinMsr_pinSrc_LB_S21 = 1;
                    else
                        pinMsr_pinSrc_LB_S21 =  FloatS(pow(LB_CalFactors[SITE_1][0][2],2) + pow(LB_CalFactors[SITE_1][0][3],2)); 
                }
                else
                {
                    pinMsr_pinSrc_LB_S21 = 1;
                }

                pinSrc_ENR = ( PortnoiseOnArray[frequencyIndex]/ PortnoiseOffArray[frequencyIndex]-1) * FsysArray[frequencyIndex] /pinMsr_pinSrc_LB_S21;
                if (pinSrc_ENR>0.0)
                pinSrc_ENR_dB = 10*log10(pinSrc_ENR +1.0e-21);
                else
                    pinSrc_ENR_dB = -999.0;

                limitString=NoiseSourceOff.name;
                testID = NoiseSourceOff.BaseTestId + int(testFrequencyVector[frequencyIndex]/10e6);
                rtnBool = GetPWLTaskLimits(limitString, testFrequencyVector[frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                NoiseSourceOff.Y_Data[NoiseSourceOff.X_Data_Size][0] = 0;     
                NoiseSourceOff.Y_Data[NoiseSourceOff.X_Data_Size][1] = limitHigh;
                IO.Print( commentString,  "\t%s Brick %i Module %i Src %s Rec %s Freq %.3eHz",NoiseSourceOff.name,brickIndex,portModuleIndex ,GetGabPin(ports[portNum-1]).GetName(),GetGabPin(pairports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );
                if( using_sim ) PortnoiseOffArray[frequencyIndex] = limitTarget;
                DlogBool &= pDatalogger->DLog( testID, pinSrc,PortnoiseOffArray[frequencyIndex], limitTarget, limitLow, limitHigh, DLOG_SCALE_MICRO, DLOG_UNIT_WATT, commentString, numDigits );
                NoiseSourceOff.Y_Data[NoiseSourceOff.X_Data_Size][NoiseSourceOff.Y_Data_Size] = PortnoiseOffArray[frequencyIndex];     
                NoiseSourceOff.X_Data[NoiseSourceOff.X_Data_Size] = testFrequencyVector[frequencyIndex];
                NoiseSourceOff.X_Data_Size++;

                limitString=NoisesSourceOn.name;
                testID = NoisesSourceOn.BaseTestId + int(testFrequencyVector[frequencyIndex]/10e6);
                rtnBool = GetPWLTaskLimits(limitString, testFrequencyVector[frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                IO.Print( commentString,  "\t%s Brick %i Module %i Src %s Rec %s Freq %.3eHz ",NoisesSourceOn.name, brickIndex , portModuleIndex,GetGabPin(ports[portNum-1]).GetName(),GetGabPin(pairports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex] );
                NoisesSourceOn.Y_Data[NoisesSourceOn.X_Data_Size][0] = 0;     
                NoisesSourceOn.Y_Data[NoisesSourceOn.X_Data_Size][1] = limitHigh;
                if( using_sim ) PortnoiseOnArray[frequencyIndex] = limitTarget;
                DlogBool &= pDatalogger->DLog( testID, pinSrc,PortnoiseOnArray[frequencyIndex], limitTarget, limitLow, limitHigh, DLOG_SCALE_MICRO, DLOG_UNIT_WATT, commentString, numDigits );
                NoisesSourceOn.Y_Data[NoisesSourceOn.X_Data_Size][NoisesSourceOn.Y_Data_Size] = PortnoiseOnArray[frequencyIndex];     
                NoisesSourceOn.X_Data[NoisesSourceOn.X_Data_Size] = testFrequencyVector[frequencyIndex];
                NoisesSourceOn.X_Data_Size++;
   
                limitString=NoisesSourceENR.name;
                testID = NoisesSourceENR.BaseTestId + int(testFrequencyVector[frequencyIndex]/10e6);
                rtnBool = GetPWLTaskLimits(limitString, testFrequencyVector[frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                IO.Print( commentString,  "\t%s Brick %i Port %i Src %s Rec %s Freq %.3eHz",NoisesSourceENR.name, brickIndex , portModuleIndex, GetGabPin(ports[portNum-1]).GetName(),GetGabPin(pairports[portNum-1]).GetName(),(FloatS)testFrequencyVector[frequencyIndex]);
                NoisesSourceENR.Y_Data[NoisesSourceENR.X_Data_Size][0] = limitLow;     
                NoisesSourceENR.Y_Data[NoisesSourceENR.X_Data_Size][1] = limitHigh;
                if( using_sim )pinSrc_ENR_dB= limitTarget;

                //disable log to stdf file
                DcvDlogControl::SetStdfEnable(false);
                DlogBool &= pDatalogger->DLog( testID, pinSrc,pinSrc_ENR_dB, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
                DcvDlogControl::SetStdfEnable(true);
                DlogBool &= pDatalogger->DLog( testID, pinSrc,pinSrc_ENR_dB, 0, -1000, 1000, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );

                NoisesSourceENR.Y_Data[NoisesSourceENR.X_Data_Size][NoisesSourceENR.Y_Data_Size] = pinSrc_ENR_dB;     
                NoisesSourceENR.X_Data[NoisesSourceENR.X_Data_Size] = testFrequencyVector[frequencyIndex];
                NoisesSourceENR.X_Data_Size++;
                RF.SetNoiseSource(pinSrc,RF_NOISE_OFF);
                if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
            }//end for frequency

            StringS pinSrcS = pinSrc.GetName();
            StringS pinMsrS = pinMsr.GetName();

            LBNoiseSourceOff.Y_DataLabels[0] = "Low Limit";
            LBNoiseSourceOff.Y_DataLabels[1] = "High Limit";    
            LBNoiseSourceOff.Y_DataLabels[LBNoiseSourceOff.Y_Data_Size] = pinMsrS;           
            LBNoiseSourceOff.Y_Data_Size++;

            LBNoisesSourceOn.Y_DataLabels[0] = "Low Limit";
            LBNoisesSourceOn.Y_DataLabels[1] = "High Limit";
            LBNoisesSourceOn.Y_DataLabels[LBNoisesSourceOn.Y_Data_Size] =pinMsrS;                
            LBNoisesSourceOn.Y_Data_Size++;

            NFsysdB.Y_DataLabels[0] = "Low Limit";
            NFsysdB.Y_DataLabels[1] = "High Limit";
            NFsysdB.Y_DataLabels[NFsysdB.Y_Data_Size] = pinMsrS;                
            NFsysdB.Y_Data_Size++;

            NoisesSourceENR.Y_DataLabels[0] = "Low Limit";
            NoisesSourceENR.Y_DataLabels[1] = "High Limit";
            NoisesSourceENR.Y_DataLabels[NoisesSourceENR.Y_Data_Size] = pinSrcS; 
            NoisesSourceENR.Y_Data_Size++;

            NoiseSourceOff.Y_DataLabels[0] = "Low Limit";
            NoiseSourceOff.Y_DataLabels[1] = "High Limit";  
            NoiseSourceOff.Y_DataLabels[NoiseSourceOff.Y_Data_Size] = pinSrcS;                
            NoiseSourceOff.Y_Data_Size++;

            NoisesSourceOn.Y_DataLabels[0] = "Low Limit";
            NoisesSourceOn.Y_DataLabels[1] = "High Limit"; 
            NoisesSourceOn.Y_DataLabels[NoisesSourceOn.Y_Data_Size] = pinSrcS;                
            NoisesSourceOn.Y_Data_Size++;

            }//for port module input
            pDatalogger->DLogTestMessage( 0,""); // add blank line to dataviewer        }//for Port Module
        }//For port Module
    }//for Brick




    if (bPlotData == true)
    {
        //PlotData(&NoisesSourceENR);
        PlotData(&LBNoiseSourceOff,"W");
        PlotData(&LBNoisesSourceOn,"W");
        PlotData(&NFsysdB,"dB");
        PlotData(&NoiseSourceOff,"W");
        PlotData(&NoisesSourceOn,"W");
        PlotData(&NoisesSourceENR,"dB");

    }
}//end Noise Test


/*********************************************************************************/
/***************             Port Module Isolation Test       ********************/
/*********************************************************************************/
void RF32CheckPortModule::PortModule_Isolation()
{

double testRefFrequency = 1e9;
FloatS LOOffset= 1.101e6;
IntS dataBin =1101;
FloatS testLevel =-40.0;
FloatS digSampleRate =4.096e6;
IntS numOfsamples = 4096;
FloatS Isolation;
FloatS Reference;
PinM pinSrc,pinMsr;
IntS DataLogID = 0;
FloatS limitTarget, limitLow, limitHigh;
StringS commentString;

  int InputA_Switch[] =   {RF_PORT_U1,RF_PORT_U37,RF_PORT_U14,RF_PORT_U19,RF_PORT_U20,RF_PORT_U25}; int InputA_Switch_Size =6;       //Port Source Input Section A
  int InputB_Switch[] =   {RF_PORT_U8,RF_PORT_U37,RF_PORT_U14}; int InputB_Switch_Size = 3;                                         //Port Source Input Section B

  int Receive_SwitchPortA[] = {RF_PORT_U31,RF_PORT_U43,RF_PORT_U42,RF_PORT_U40,RF_PORT_U39,RF_PORT_U55,RF_PORT_U54}; int  Receive_SwitchPort_Size = 7;       //Receive Input Section A                                                                                                                                   
  int Receive_SwitchPortB[] = {RF_PORT_U7, RF_PORT_U67,RF_PORT_U4, RF_PORT_U2, RF_PORT_U29,RF_PORT_U13,RF_PORT_U54};         //Receive Input Section B
  int Receive_SwitchPortC[] = {RF_PORT_U34,RF_PORT_U48,RF_PORT_U47,RF_PORT_U45,RF_PORT_U44,RF_PORT_U55,RF_PORT_U54};         //Receive Input Section C
  int Receive_SwitchPortD[] = {RF_PORT_U26,RF_PORT_U53,RF_PORT_U52,RF_PORT_U50,RF_PORT_U49,RF_PORT_U13,RF_PORT_U54};         //Receive Input Section D




  int RFandIF_Switch[] = {RF_PORT_U59,RF_PORT_U56,RF_PORT_U57,RF_PORT_U63,RF_PORT_U60,RF_PORT_U73,RF_PORT_U71,RF_PORT_U70,RF_PORT_U88,RF_PORT_U89,RF_PORT_U90,RF_PORT_U92,RF_PORT_U91,RF_PORT_U87,RF_PORT_U93,RF_PORT_U5}; int RFandIF_Switch_Size =  16;          

  int Discriminator_Switch[] = {RF_PORT_U61 ,RF_PORT_U62}; int Discriminator_Switch_Size =2;
//Need Coupler
//Need Descriminator
//Need Filters **************Cant flip switches


    GetTestFrequencies(0.0,Wideband,false,freqStartValue,freqStopValue,freqStepValue);   

    StringS rfTitle = "RF32CheckPortModule_Isolation";
    pDatalogger->DLogTestTitle( rfTitle );

    IntS MaxBricks = RFDIAG.GetNumBricks();
    for (IntS brickIndex = 1; brickIndex <= MaxBricks; ++brickIndex)
    {
        for (IntS  portModuleIndex = 1; portModuleIndex <=4 ;portModuleIndex=portModuleIndex+1)
        {     
            
            ResetMuxesAndPorts(); 
            if (AutoCalLBType == RF_AUTOCAL_32 )
            {
                if ( TaskTrace ) cout<<"DCV Debug:Turn Off Vaunix Source" << endl;
                RF.SetAutoCalLoadBoardExternalSourceOn();
                RF.SetAutoCalLoadBoardExternalSourceOff();
            }
            if ( TaskTrace ) cout<<"DCV Debug:Turn Off Generators" << endl;
            for ( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
            {
                for (UnsignedS mux = 1; mux <= 2; ++mux  )
                {
                    RFDIAG.ResetMux(brickNum,mux);
                    RFDIAG.SetSourceMux (brickNum, mux,offGeneratorFrequency, minGeneratorLevel,RF_MUX_ISOLATED);
    
                }
            }


           //get the RF32  port number based on brick port mod and port
            int portNum =(brickIndex-1) + (portModuleIndex-1)*2 +1;
            pinSrc = GetGabPin( ports[portNum-1]);
            pinMsr = GetGabPin( pairports[portNum-1]);

            int msrPortModule;
            switch (portModuleIndex)
            {
                case 1: msrPortModule = 2; break;
                case 2: msrPortModule = 1; break;
                case 3: msrPortModule = 4; break;
                case 4: msrPortModule = 3; break;
            }
            if ( TaskTrace ) cout<< "Src :"<< pinSrc << "  Msr :"  << pinMsr  << endl;
            RF.DefineSetup ("MySetup", pinSrc,RF_SOURCE_CW);
            RF.DefineSetup ("MySetup", pinMsr,RF_MEASURE);
            RF.ResolveSetup("MySetup");
            RF.ConnectAutoCalLoadBoard (pinSrc, pinMsr, RF_AUTOCAL_THRU);
            TIME.Wait(ALBConnectDelay);

            testLevel =-40;
            for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
            {   //path 0
                RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex],LOOffset, RF_FILTER_BAND_PASS, 1.0e6,7e6);
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], testLevel, RF_PORT_SRC_MODE_A);
                RFDIAG.SetPortSrc (brickIndex, portModuleIndex,RF_PORT_SRC_MODE_A, 0.0, false, 1, 0.0);
                RFDIAG.SetPortRcvInput(brickIndex, msrPortModule, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
                RFDIAG.SetPortRcvRF(brickIndex, msrPortModule,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                RFDIAG.SetPortRcvIF(brickIndex,  msrPortModule, RF_PORT_DIPLEXER_7MHZ, 0.0, RF_PORT_FILTER_BP_1MHZ);
                Reference =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,dataBin);
                pDatalogger->DLogSubtitle( (char*)"Check Isolation Port Module Input A" );
                //Input A
                for (int switchIndex =0; switchIndex < InputA_Switch_Size;  switchIndex++)
                {
                    //Flip switch
                    RFDIAG.FlipPortSwitches (brickIndex, portModuleIndex,(RF_PORT_SWITCH) InputA_Switch[switchIndex]);
                    Isolation  = Reference - GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,dataBin);
                    RFDIAG.FlipPortSwitches (brickIndex, portModuleIndex, (RF_PORT_SWITCH)InputA_Switch[switchIndex]);             //reset switch
                    DataLogID =  int((switchIndex *10000) + int(testFrequencyVector[frequencyIndex]/10e6));
                    Isolation_DataLog((RF_PORT_SWITCH)InputA_Switch[switchIndex],Isolation ,DataLogID,brickIndex,portModuleIndex);

                    if ( TaskTrace ) cout<< "Ref MeasureMent : "<< Reference << "   Switch off  MeasureMent : "<< Reference - Isolation <<"\tFreq : "<< testFrequencyVector[frequencyIndex] <<endl;

                }
                //set generator off


                for ( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
                {
                    for (UnsignedS mux = 1; mux <= 2; ++mux  )
                    {
                        RFDIAG.ResetMux(brickNum,mux);
                        RFDIAG.SetSourceMux (brickNum, mux,offGeneratorFrequency, minGeneratorLevel,RF_MUX_ISOLATED);
        
                    }
                }


                //RFDIAG.SetSourcePort(brickIndex, portModuleIndex, 1e9, -80.0, RF_PORT_SRC_MODE_A);

                //Input B
                pDatalogger->DLogSubtitle( (char*)"Check Isolation Port Module Input B" );
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], testLevel, RF_PORT_SRC_MODE_B);
                RFDIAG.SetPortSrc (brickIndex, portModuleIndex,RF_PORT_SRC_MODE_B, 0.0, false, 1, 0.0);
                for (int switchIndex =0; switchIndex <InputB_Switch_Size;  switchIndex++)
                {
                    //Flip switch
                    RFDIAG.FlipPortSwitches (brickIndex, portModuleIndex, (RF_PORT_SWITCH)InputB_Switch[switchIndex]);
                    Isolation  = Reference - GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,dataBin);
                    RFDIAG.FlipPortSwitches (brickIndex, portModuleIndex, (RF_PORT_SWITCH)InputB_Switch[switchIndex]);  
                    DataLogID = ((switchIndex +InputA_Switch_Size)  *10000) +  int(testFrequencyVector[frequencyIndex]/10e6);
                    Isolation_DataLog((RF_PORT_SWITCH)InputB_Switch[switchIndex],Isolation ,DataLogID,brickIndex,portModuleIndex);
                }//for switch index
                //set generator off


                for ( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
                {
                    for (UnsignedS mux = 1; mux <= 2; ++mux  )
                    {
                        RFDIAG.ResetMux(brickNum,mux);
                        RFDIAG.SetSourceMux (brickNum, mux,offGeneratorFrequency, minGeneratorLevel,RF_MUX_ISOLATED);
        
                    }
                }
               // RFDIAG.SetSourcePort(brickIndex, portModuleIndex, 1e9, -80.0, RF_PORT_SRC_MODE_B);
                

                //RF and IF Circuits
                pDatalogger->DLogSubtitle( (char*)"Check Isolation Port Module RF & IF" );
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], testLevel, RF_PORT_SRC_MODE_A);
                RFDIAG.SetPortSrc (brickIndex, portModuleIndex,RF_PORT_SRC_MODE_A, 0.0, false, 1, 0.0);
                for (int switchIndex =0; switchIndex <RFandIF_Switch_Size;  switchIndex++)
                {
                    //Flip switch
                    RFDIAG.FlipPortSwitches (brickIndex, msrPortModule, (RF_PORT_SWITCH)RFandIF_Switch[switchIndex]);
                    Isolation  = Reference - GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,dataBin);
                    RFDIAG.FlipPortSwitches (brickIndex, msrPortModule, (RF_PORT_SWITCH)RFandIF_Switch[switchIndex]);  
                    DataLogID = ((switchIndex + 9)  * 10000) +  int(testFrequencyVector[frequencyIndex]/10e6);
                    Isolation_DataLog((RF_PORT_SWITCH)RFandIF_Switch[switchIndex],Isolation ,DataLogID,brickIndex,portModuleIndex);

                }//for switch index


                //Discriminator
                pDatalogger->DLogSubtitle( (char*)"Check Isolation Port Module Discriminator" );
                FloatS testFreq = 4.0e9;
                RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, testFreq,LOOffset, RF_FILTER_BAND_PASS, 1.0e6,7e6);
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFreq, testLevel, RF_PORT_SRC_MODE_A);
                RFDIAG.SetPortRcvRF(brickIndex, msrPortModule,false, RF_PORT_DISCRIMINATOR_1_6GHZ, false);
                for (int switchIndex =0; switchIndex <Discriminator_Switch_Size;  switchIndex++)
                {
                    //Flip switch
                    RFDIAG.FlipPortSwitches (brickIndex, msrPortModule, (RF_PORT_SWITCH)Discriminator_Switch[switchIndex]);
                    Isolation  = Reference - GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,dataBin);
                    RFDIAG.FlipPortSwitches (brickIndex, msrPortModule, (RF_PORT_SWITCH)Discriminator_Switch[switchIndex]);  
                    DataLogID = ((switchIndex + 30)  * 10000) +  int(testFrequencyVector[frequencyIndex]/10e6);
                    Isolation_DataLog((RF_PORT_SWITCH)Discriminator_Switch[switchIndex],Isolation ,DataLogID,brickIndex,portModuleIndex);
                }//for switch index

                if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
            }//for Freq index
            //Reset Source


            for ( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
            {
                for (UnsignedS mux = 1; mux <= 2; ++mux  )
                {
                    RFDIAG.ResetMux(brickNum,mux);
                    RFDIAG.SetSourceMux (brickNum, mux,offGeneratorFrequency, minGeneratorLevel,RF_MUX_ISOLATED);
    
                }
            }
           // RFDIAG.SetSourcePort(brickIndex, portModuleIndex, 1e9, -80.0, RF_PORT_SRC_MODE_A);
            pDatalogger->DLogTestMessage( 0,""); // add blank line to dataviewer
        }//for Source port module


        //receive circuit 
        pDatalogger->DLogSubtitle( (char*)"Check Isolation Port Module Receive Circuit" );
        for (UnsignedS  portModuleIndex = 1; portModuleIndex <=4 ;portModuleIndex=portModuleIndex+1)
        {
            for (IntS PortModuleInput=1;PortModuleInput<=4;++PortModuleInput)
            {
                ResetMuxesAndPorts(); 
                if (AutoCalLBType = RF_AUTOCAL_32 )
                {
                    if ( TaskTrace ) cout<<"DCV Debug:Turn Off Vaunix Source" << endl;
                    RF.SetAutoCalLoadBoardExternalSourceOn();
                    RF.SetAutoCalLoadBoardExternalSourceOff();
                }
                if ( TaskTrace ) cout<<"DCV Debug:Turn Off Generators" << endl;
                for ( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
                {
                    for (UnsignedS mux = 1; mux <= 2; ++mux  )
                    {
                        RFDIAG.ResetMux(brickNum,mux);
                        RFDIAG.SetSourceMux (brickNum, mux,offGeneratorFrequency, minGeneratorLevel,RF_MUX_ISOLATED);
        
                    }
                }
 

                //get the RF32  port number based on brick port mod and port
                int portNum =(brickIndex-1) + (portModuleIndex-1)*2 + (PortModuleInput-1)*8 +1;
                pinMsr = GetGabPin( ports[portNum-1]);
                pinSrc  = GetGabPin( pairports[portNum-1]);
    
                int srcPortModule;
                switch (portModuleIndex)
                {
                    case 1: srcPortModule = 2; break;
                    case 2: srcPortModule = 1; break;
                    case 3: srcPortModule = 4; break;
                    case 4: srcPortModule = 3; break;
                }
                RF.DefineSetup ("MySetup", pinSrc,RF_SOURCE_CW);
                RF.DefineSetup ("MySetup", pinMsr,RF_MEASURE);
                RF.ResolveSetup("MySetup");
                RF.ConnectAutoCalLoadBoard (pinSrc, pinMsr, RF_AUTOCAL_THRU);
                TIME.Wait(ALBConnectDelay);
                for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
                {
                    RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex],LOOffset, RF_FILTER_BAND_PASS, 1.0e6,7e6);
                    RFDIAG.SetSourcePort(brickIndex, srcPortModule, testFrequencyVector[frequencyIndex], testLevel, RF_PORT_SRC_MODE_A);
                    RFDIAG.SetPortSrc (brickIndex,srcPortModule,RF_PORT_SRC_MODE_A, 0.0, false, PortModuleInput, 0.0);
                    RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, PortModuleInput, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
                    RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                    RFDIAG.SetPortRcvIF(brickIndex,  portModuleIndex, RF_PORT_DIPLEXER_7MHZ, 0.0, RF_PORT_FILTER_BP_1MHZ);
                    Reference =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,dataBin);
    
//cout<< "Ref MeasureMent : "<< Reference <<"\tFreq : "<< testFrequencyVector[frequencyIndex] <<endl;
                    for (int switchIndex =0; switchIndex <Receive_SwitchPort_Size;  switchIndex++)
                    {
                        int  testswitch;
                        switch (PortModuleInput)
                        {
                            case 1: testswitch = Receive_SwitchPortA[switchIndex]; break;
                            case 2: testswitch = Receive_SwitchPortB[switchIndex]; break;
                            case 3: testswitch = Receive_SwitchPortC[switchIndex]; break;
                            case 4: testswitch = Receive_SwitchPortD[switchIndex]; break;
                        }
                        //Flip switch
                        RFDIAG.FlipPortSwitches (brickIndex, portModuleIndex,(RF_PORT_SWITCH) testswitch);
                        Isolation  = Reference - GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,dataBin);
                        RFDIAG.FlipPortSwitches (brickIndex, portModuleIndex, (RF_PORT_SWITCH)testswitch);             //reset switch

                        DataLogID = (switchIndex + 40)  * 10000 +  int(testFrequencyVector[frequencyIndex]/10e6);
                        Isolation_DataLog((RF_PORT_SWITCH)testswitch,Isolation ,DataLogID,brickIndex,portModuleIndex);
                    }//for switch index

                    //Test U30 and U119
                    int  testswitch;
                    switch (PortModuleInput)
                    {
                        case 1: testswitch = RF_PORT_U30; break;
                        case 2: testswitch = RF_PORT_U119; break;
                        case 3: testswitch = RF_PORT_U30; break;
                        case 4: testswitch = RF_PORT_U119; break;
                    }
                    //Flip switch
                    RFDIAG.FlipPortSwitches (brickIndex, srcPortModule,(RF_PORT_SWITCH) testswitch);
                    Isolation  = Reference - GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,dataBin);
                    RFDIAG.FlipPortSwitches (brickIndex, srcPortModule, (RF_PORT_SWITCH)testswitch);             //reset switch
                    DataLogID = (50)  * 10000 +  int(testFrequencyVector[frequencyIndex]/10e6);
                    Isolation_DataLog((RF_PORT_SWITCH)testswitch,Isolation ,DataLogID,brickIndex,portModuleIndex);

                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                }//for frequency
                pDatalogger->DLogTestMessage( 0,""); // add blank line to dataviewer
            }//for portmoduleinput index
        }//for port module index
        pDatalogger->DLogTestMessage( 0,""); // add blank line to dataviewer

        /*********************************************************************************/
        /***************             Port Module Isolation Test       ********************/
        /*********************************************************************************/
        pDatalogger->DLogSubtitle( (char*)"Check Port Module Port to Port Isolation" );
        int testIDIndex = 0;
        for (UnsignedS  portModuleIndex = 1; portModuleIndex <=4 ;portModuleIndex=portModuleIndex+1)
        {
           
           for (UnsignedS  portSrcIndex = 1; portSrcIndex <=4 ;portSrcIndex=portSrcIndex+1)
           {
                IntS srcportNum =(brickIndex-1) + (portModuleIndex-1)*2 + (portSrcIndex-1)*8 +1;
                pinSrc  = GetGabPin(ports[srcportNum-1]);
                for (UnsignedS  portMsrIndex = 1; portMsrIndex <=4 ;portMsrIndex=portMsrIndex+1)
                {     
                    IntS portNum =(brickIndex-1) + (portModuleIndex-1)*2 + (portMsrIndex-1)*8 +1;
                    pinMsr  = GetGabPin( ports[portNum-1]);

                    if (pinMsr == pinSrc)
                        continue;       //goto next receive port

                    RF.DefineSetup ("MySetup", pinMsr,RF_MEASURE);
                    RF.ResolveSetup("MySetup");

                    //Connect 
                    RF.ConnectAutoCalLoadBoard (pinMsr, RF_AUTOCAL_50OHM);
                    TIME.Wait(ALBConnectDelay);
                    testLevel =  0.0;
                    for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
                    {
                        FloatS testfreq = testFrequencyVector[frequencyIndex];
                        RF.SetMeasureUser(pinMsr, RF_SCALAR, 0.0, testfreq,LOOffset, RF_FILTER_BAND_PASS, 1.0e6,7e6);
                        RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testfreq, testLevel, RF_PORT_SRC_MODE_A);
                        RFDIAG.SetPortSrc (brickIndex,portModuleIndex,RF_PORT_SRC_MODE_A, 0.0, false, portSrcIndex, 0.0);
                        RFDIAG.SetPortRcvInput(brickIndex, portModuleIndex, portMsrIndex, RF_PORT_RCV_MODE_SCALAR, 0.0, false);
                        RFDIAG.SetPortRcvRF(brickIndex, portModuleIndex,false, RF_PORT_DISCRIMINATOR_BYPASS, false);
                        RFDIAG.SetPortRcvIF(brickIndex,  portModuleIndex, RF_PORT_DIPLEXER_7MHZ, 0.0, RF_PORT_FILTER_BP_1MHZ);
 
                        Isolation =  GetMeasure_dbM(pinMsr,digSampleRate,numOfsamples,dataBin);
                        StringS LimitName = "RF32_Port_IsolationLimit_3";
                        DataLogID = 600000 + (testIDIndex *  1000 )  + int(testFrequencyVector[frequencyIndex]/10e6);
                        testIDIndex++;
                        if (MATH.Abs(srcportNum-portNum) == 16 )
                        {
                            LimitName = "RF32_Port_IsolationLimit_1";
                        }

                         if (!GetTaskLimits (LimitName, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0))
                         cout << "Limit Parameter " << LimitName<< " not found." << endl;
                         IO.Print(commentString, "PortToPort Isolation Brick %i Port Module %i  Src %s  Msr %s", brickIndex, portModuleIndex, GetGabPin(ports[srcportNum - 1]).GetName(), GetGabPin(ports[portNum - 1]).GetName()); 
    
                         if( using_sim ) Isolation = -limitTarget;
                         DcvDlogControl::SetStdfEnable(false);
                         DlogBool &= pDatalogger->DLog( DataLogID, pinSrc,-Isolation, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 4);
                         DcvDlogControl::SetStdfEnable(true);
                         DlogBool &= pDatalogger->DLog( DataLogID, pinSrc,-Isolation, -50, -1000, 1000, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 4);



                         
                         if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();


                         
                    }//for Freqindex
                }//for port Msr index
               
           }//for portSrcIndex


            for ( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
            {
                for (UnsignedS mux = 1; mux <= 2; ++mux  )
                {
                    RFDIAG.ResetMux(brickNum,mux);
                    RFDIAG.SetSourceMux (brickNum, mux,offGeneratorFrequency, minGeneratorLevel,RF_MUX_ISOLATED);
    
                }
            }
            pDatalogger->DLogTestMessage( 0,""); // add blank line to dataviewer
        }//for port module Index
    }//for Brick
}//end isolation test



/*
    cout <<  endl << endl <<"********************************************************" <<  endl;
    cout <<                 "***********     PortModule_CheckInterConnect   *********" <<  endl;
    cout <<                 "********************************************************" <<  endl<<endl;
*/
void RF32CheckPortModule::PortModule_CheckInterConnect()
{
    UnsignedS MaxBricks = RFDIAG.GetNumBricks();
    UnsignedS defaultPort =1;
    UnsignedS BaseTestId = 0;
    UnsignedS testID;
    UnsignedS numDigits =4;
    
    StringS  tempString;
    StringS limitString;
    StringS commentString;
    FloatS limitTarget, limitLow, limitHigh;

    FloatS power_1,power_2;
    FloatS level_1=  -3.0;
    FloatS level_2= -15.0;
    FloatS gain;
    FloatS logAmpGain,logAmpOffset;
    FloatS LoAmp=-10.0;


    StringS rfTitle = "RF32 Check Connections";
    pDatalogger->DLogTestTitle( rfTitle );
    bPlotData = false;
    int NumberOfTests =0;
    GetTestFrequencies(0.0,Wideband,bExtendedFrequency,freqStartValue,freqStopValue,freqStepValue);

    double MuxDataArray[12][800];


    Struct_MuxInterConnect.name ="MuxInterConnect" ;
    Struct_MuxInterConnect.X_DataLabel = "DetLevel";
    Struct_MuxInterConnect.Y_Data_Size=0;
    Struct_MuxInterConnect.BaseTestId = 600000;

    Struct_PortInterConnect.name ="PortInterConnect" ;
    Struct_PortInterConnect.X_DataLabel = "DetLevel";
    Struct_PortInterConnect.Y_Data_Size=0;
    Struct_PortInterConnect.BaseTestId = 700000;

    Struct_PortToLBInterConnect.name ="PortToLBInterConnect" ;
    Struct_PortToLBInterConnect.X_DataLabel = "DetLevel";
    Struct_PortToLBInterConnect.Y_Data_Size=0;
    Struct_PortToLBInterConnect.BaseTestId = 700000;

    Struct_DigitizerInterConnect.name ="DigitizerInterConnect" ;
    Struct_DigitizerInterConnect.X_DataLabel = "DetLevel";
    Struct_DigitizerInterConnect.Y_Data_Size=0;
    Struct_DigitizerInterConnect.BaseTestId = 700000;



    //Mux/Distribution Modules Inputs
    StringS muxDetector;
    for (UnsignedS brickIndex = 1; brickIndex <= MaxBricks; ++brickIndex)
    {
        for (UnsignedS  muxModuleIndex = 1; muxModuleIndex <=3 ;++muxModuleIndex)
        {
    
                for (int inputPort = (UnsignedS)RF_MUX_INPUT_A; inputPort <= (UnsignedS)RF_MUX_INPUT_B;inputPort=inputPort+1)
                {
                    IntS generatorID = RFDIAG.GetGeneratorID( brickIndex, muxModuleIndex, (RF_MUX_MODE) inputPort );
                int generatorIDInt = generatorID;
                    //Skip invalid connections for 1 brick system 2 generators
                    if (generatorID == 0) continue;
                

                Struct_MuxInterConnect.X_Data_Size=0;
                for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
                { 

                    if (testFrequencyVector[frequencyIndex] > 6e9 )
                        continue;

                    if (inputPort == (UnsignedS)RF_MUX_INPUT_A)
                        muxDetector = "RF_MUX_INPUT_A";
                    else
                        muxDetector = "RF_MUX_INPUT_B";

                    level_1=   -6.0;


if (inputPort == (UnsignedS)RF_MUX_INPUT_B && muxModuleIndex == 2) continue;


                    if (generatorID == 5)
                        level_1=  3.0;

                    RFDIAG.SetSourceMux (brickIndex, muxModuleIndex, testFrequencyVector[frequencyIndex],level_1,(RF_MUX_MODE) inputPort);
                    power_1=RFDIAG.ReadMuxDetector (brickIndex, muxModuleIndex, (RF_MUX_MODE) inputPort);

                    limitString="CheckConnectionsDetectors";
                    GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 1.35,1.25, 1.45);
                    testID = BaseTestId + brickIndex*100000 + muxModuleIndex *10000 + inputPort*1000 + int(testFrequencyVector[frequencyIndex]/10e6);
                    IO.Print( commentString,"Brick %i Mux Module %i %s Generator: %i Freq %.2eHz",brickIndex , muxModuleIndex,muxDetector,generatorID,(FloatS)testFrequencyVector[frequencyIndex]);
                    DlogBool &= pDatalogger->DLog( testID,GetGabPin(1).GetName(),power_1, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits );

                    Struct_MuxInterConnect.Y_Data[Struct_MuxInterConnect.X_Data_Size][Struct_MuxInterConnect.Y_Data_Size] = power_1;     
                    Struct_MuxInterConnect.X_Data[Struct_MuxInterConnect.X_Data_Size] = testFrequencyVector[frequencyIndex];
                    Struct_MuxInterConnect.X_Data_Size++;

  

                    RFDIAG.SetSourceMux (brickIndex, muxModuleIndex, offGeneratorFrequency,minGeneratorLevel,RF_MUX_ISOLATED);

                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                } //end of frequency index
                IO.Print(tempString,"%s Br: %d Mod: %d Input: %d Generator : %d",Struct_MuxInterConnect.name, brickIndex, muxModuleIndex,(UnsignedS)inputPort,generatorID);
                Struct_MuxInterConnect.Y_DataLabels[Struct_MuxInterConnect.Y_Data_Size] = tempString;                
                Struct_MuxInterConnect.Y_Data_Size++;


                }//for input port 
        }//End of mux module

        pDatalogger->DLogTestMessage( 0,""); // add blank line to dataviewer
        RF_PORT_MONITOR   portDetector; 
        StringS detector;
        for (UnsignedS  portModuleIndex = 1; portModuleIndex <=4 ;++portModuleIndex)
        {

                Struct_PortInterConnect.X_Data_Size=0;
            for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)                             //Normal is 1 frequency (1Ghz)
            {                    
                if (testFrequencyVector[frequencyIndex] > 6e9 )
                    continue;

                level_1 =  -25.0;
                //Detector 1
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_A);
                RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
                
                power_1 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, portDetector);
                limitString="CheckConnectionsDetectors";
                GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 1.35,1.25, 1.45);
                testID = BaseTestId + brickIndex*100000 + portModuleIndex *10000 + int(testFrequencyVector[frequencyIndex]/10e6);
                IO.Print( commentString,"Brick %i Port Module %i Detector 1 Freq %.2eHz",brickIndex , portModuleIndex,(FloatS)testFrequencyVector[frequencyIndex]);
                DlogBool &= pDatalogger->DLog( testID,GetGabPin(1).GetName(),power_1, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits );

                Struct_PortInterConnect.Y_Data[Struct_PortInterConnect.X_Data_Size][Struct_PortInterConnect.Y_Data_Size] = power_1;     
                Struct_PortInterConnect.X_Data[Struct_PortInterConnect.X_Data_Size] = testFrequencyVector[frequencyIndex];
                

                //Detector 2
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_B);
                RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_ISOLATED, 0.0, false);
                
                power_1 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, portDetector);
                limitString="CheckConnectionsDetectors";
                GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 1.35,1.25, 1.45);
                testID = BaseTestId + brickIndex*100000 + portModuleIndex *10000  + int(testFrequencyVector[frequencyIndex]/10e6);
                IO.Print( commentString,"Brick %i Port Module %i Detector 2 Freq %.2eHz",brickIndex , portModuleIndex,(FloatS)testFrequencyVector[frequencyIndex]);
                DlogBool &= pDatalogger->DLog( testID,GetGabPin(1).GetName(),power_1, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits );

                Struct_PortInterConnect.Y_Data[Struct_PortInterConnect.X_Data_Size][Struct_PortInterConnect.Y_Data_Size+1] = power_1;     
                Struct_PortInterConnect.X_Data[Struct_PortInterConnect.X_Data_Size] = testFrequencyVector[frequencyIndex];
                


                //Port Detector 3
                level_1 =  -22.0;
                RFDIAG.SetPortSrcInput (brickIndex, portModuleIndex, RF_PORT_SRC_MODE_B, 0.0, false);
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_B);
                
                power_1 = RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_3);

                detector = "RF_PORT_DETECTOR_3";
                limitString="CheckConnectionsDetectors";
                GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 1.35,1.25, 1.45);
                testID = BaseTestId + brickIndex*100000 + portModuleIndex *10000 +  int(testFrequencyVector[frequencyIndex]/10e6);
                IO.Print( commentString,"Brick %i Port Module %i Detector 3 Freq %.2eHz",brickIndex , portModuleIndex,(FloatS)testFrequencyVector[frequencyIndex]);
                    DlogBool &= pDatalogger->DLog( testID,GetGabPin(1).GetName(),power_1, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits );

                Struct_PortInterConnect.Y_Data[Struct_PortInterConnect.X_Data_Size][Struct_PortInterConnect.Y_Data_Size+2] = power_1;     
                Struct_PortInterConnect.X_Data[Struct_PortInterConnect.X_Data_Size] = testFrequencyVector[frequencyIndex];
                //reset generator and Isolate port
                RFDIAG.SetSourcePort(brickIndex, portModuleIndex, 10e6, -130.0, RF_PORT_SRC_MODE_ISOLATED);

            

            //Test LO input 
                level_1=  7.0;
                RFDIAG.SetLO(brickIndex,  portModuleIndex, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_ISOLATED);
                RFDIAG.SetSourceMux (brickIndex, 3, testFrequencyVector[frequencyIndex],level_1, RF_MUX_INPUT_A);
                RFDIAG.SetMuxOutput (brickIndex, 3, portModuleIndex,0.0, true);

                power_1=RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_4); 

                detector = "RF_PORT_DETECTOR_4";
                limitString="CheckConnectionsDetectors";
                GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, 1.35,1.25, 1.45);
                testID = BaseTestId + brickIndex*100000 + portModuleIndex *10000 + int(testFrequencyVector[frequencyIndex]/10e6);
                    IO.Print( commentString,"Brick %i Port Module %i Detector 4 Freq %.2eHz",brickIndex , portModuleIndex,(FloatS)testFrequencyVector[frequencyIndex]);
                DlogBool &= pDatalogger->DLog( testID,GetGabPin(1).GetName(),power_1, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits );

                    Struct_PortInterConnect.Y_Data[Struct_PortInterConnect.X_Data_Size][Struct_PortInterConnect.Y_Data_Size+3] = power_1;     
                    Struct_PortInterConnect.X_Data[Struct_PortInterConnect.X_Data_Size] = testFrequencyVector[frequencyIndex];
                    Struct_PortInterConnect.X_Data_Size++;
                    //cout <<"Brick: "<<brickIndex <<"\t,Port Module: "  << portModuleIndex<<"\t,RF_PORT_DETECTOR_4" <<"\t,Frequency: "<< testFrequencyVector[frequencyIndex]  <<"\t,Power: " << power_1  <<endl;
                //reset generator and Isolate port
                RFDIAG.SetLO(brickIndex,  portModuleIndex, offLOFrequency,minLOLevel, RF_PORT_SRC_MODE_ISOLATED);

                if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
            }//for Frequency index

                IO.Print(tempString,"%s Br: %d Port Mod: %d  Detector 1",Struct_PortInterConnect.name, brickIndex, portModuleIndex);
                Struct_PortInterConnect.Y_DataLabels[Struct_PortInterConnect.Y_Data_Size] = tempString;                
                Struct_PortInterConnect.Y_Data_Size++;
                
                IO.Print(tempString,"%s Br: %d Port Mod: %d  Detector 2",Struct_PortInterConnect.name, brickIndex, portModuleIndex);
                Struct_PortInterConnect.Y_DataLabels[Struct_PortInterConnect.Y_Data_Size] = tempString;                
                Struct_PortInterConnect.Y_Data_Size++;
                
                IO.Print(tempString,"%s Br: %d Port Mod: %d  Detector 3",Struct_PortInterConnect.name, brickIndex, portModuleIndex);
                Struct_PortInterConnect.Y_DataLabels[Struct_PortInterConnect.Y_Data_Size] = tempString;                
                Struct_PortInterConnect.Y_Data_Size++;
                
                IO.Print(tempString,"%s Br: %d Port Mod: %d  Detector 4",Struct_PortInterConnect.name, brickIndex, portModuleIndex);
                Struct_PortInterConnect.Y_DataLabels[Struct_PortInterConnect.Y_Data_Size] = tempString;                
                Struct_PortInterConnect.Y_Data_Size++;

        }//for Port Module Index
        pDatalogger->DLogTestMessage( 0,""); // add blank line to dataviewer
        PinM pinSrc;
        //Check port module to loadboard Connections
        level_1=  -15.0;
        for (UnsignedS  portModuleIndex = 1; portModuleIndex <=4 ;portModuleIndex=portModuleIndex+1)
        {
            for (UnsignedS  portModulePortIndex = 1; portModulePortIndex <=4;++portModulePortIndex)
            {
                for (UnsignedS Brinckindex = 1; Brinckindex <=MaxBricks; ++Brinckindex )
                    for (UnsignedS ModuleIndex = 1; ModuleIndex <=4; ++ModuleIndex )
                        RFDIAG.ResetPort(Brinckindex,ModuleIndex);
                for (UnsignedS Brinckindex = 1; Brinckindex <=MaxBricks; ++Brinckindex )
                    for (UnsignedS ModuleIndex = 1; ModuleIndex <=3; ++ModuleIndex )
                        RFDIAG.ResetMux(Brinckindex,ModuleIndex);

                //get the RF32  port number based on brick port mod and port
                int portNum =(brickIndex-1) + (portModuleIndex-1)*2 + (portModulePortIndex-1)*8 +1;
                pinSrc = GetGabPin( ports[portNum-1]);

                RFDIAG.DefineSetup("CheckConn_Setup", pinSrc, RF_SOURCE_CW,RF_GEN_PER_PORT, 1);
                RF.ResolveSetup("CheckConn_Setup");
                RF.ConnectAutoCalLoadBoard (pinSrc,RF_AUTOCAL_POWER_SENSOR);
                TIME.Wait(ALBConnectDelay);

                if ( RFDIAG.GetSetupResolved() == false)
                {
                    cout<< "RF32 Connection check: Setup did not resolve"<<endl;
                    continue;
                }


                Struct_PortToLBInterConnect.X_Data_Size=0;
                for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)
                {
                    if (testFrequencyVector[frequencyIndex] > 6e9 )
                        continue;
                    RFDIAG.SetSourcePort(brickIndex, portModuleIndex, testFrequencyVector[frequencyIndex], level_1, RF_PORT_SRC_MODE_A);
                    RFDIAG.SetPortSrc (brickIndex, portModuleIndex,RF_PORT_SRC_MODE_A, 0.0, false, portModulePortIndex, 0.0);
                    double DutPower=0.0;
                    FloatM simData;
                    FloatM result;
//TIME.Wait(0.015);  1890 33:                power_4 =RFDIAG.ReadPortMonitor (brickIndex, portModuleIndex, RF_PORT_DETECTOR_4)/logAmpGain + logAmpOffset;

                    RF.MeasureAutoCalLoadBoardPower (pinSrc, FloatM(DutPower), FloatM(testFrequencyVector[frequencyIndex]),result,simData);
                    power_1 = result[SITE_1];

                    limitString="CheckConnectionsLBPowerSensor";
                    detector = "LBPowerSensor";
                    GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, -5.5,-6.5, -4.5);
                    testID = BaseTestId + brickIndex*100000 + portModuleIndex *10000 + portModulePortIndex*1000 + int(testFrequencyVector[frequencyIndex]/10e6);
                    IO.Print( commentString,"Brick %i Port Module %i Port %i %s Freq %.2eHz",brickIndex , portModuleIndex,portModulePortIndex ,detector,(FloatS)testFrequencyVector[frequencyIndex]);
                    DlogBool &= pDatalogger->DLog( testID,pinSrc,power_1, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );

                    Struct_PortToLBInterConnect.Y_Data[Struct_PortToLBInterConnect.X_Data_Size][Struct_PortToLBInterConnect.Y_Data_Size] = power_1;     
                    Struct_PortToLBInterConnect.X_Data[Struct_PortToLBInterConnect.X_Data_Size] = testFrequencyVector[frequencyIndex];
                    Struct_PortToLBInterConnect.X_Data_Size++;

                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                    //cout <<"Brick: "<<brickIndex <<"\t,Port Module: "  << portModuleIndex<<"\t,Port Module Port: "<<portModulePortIndex  <<"\t,Frequency: "<< testFrequencyVector[frequencyIndex]  <<"\t,Power: " << power_1  <<endl;
                    }//for Frequency

                IO.Print(tempString,"%s Br: %d Port Mod: %d  Port %d",Struct_PortToLBInterConnect.name, brickIndex, portModuleIndex,portModulePortIndex);
                Struct_PortToLBInterConnect.Y_DataLabels[Struct_PortToLBInterConnect.Y_Data_Size] = tempString;                
                Struct_PortToLBInterConnect.Y_Data_Size++;


            }//For port module port index
        }//for port module index        
    }//for Brick

        pDatalogger->DLogTestMessage( 0,""); // add blank line to dataviewer
        //only do one port from each port module
        FloatS LOOffset = 1.101e6;
        FloatS DigitizerSampleRate = 4.096e6;
        UnsignedS DigitizerSampleNumber = 4096;
        UnsignedS MaxDigitizers = RFDIAG.GetNumDIGs ();
        FloatM1D dataArray;
        PinML  DigPin;
        PinM pinSrc,pinMsr;
        level_1=  -55.0;

        for (UnsignedS Brinckindex = 1; Brinckindex <=MaxBricks; ++Brinckindex ) 
            for (UnsignedS ModuleIndex = 1; ModuleIndex <=4; ++ModuleIndex )
                RFDIAG.ResetPort(Brinckindex,ModuleIndex);
        for (UnsignedS Brinckindex = 1; Brinckindex <=MaxBricks; ++Brinckindex )
            for (UnsignedS ModuleIndex = 1; ModuleIndex <=3; ++ModuleIndex )
                RFDIAG.ResetMux(Brinckindex,ModuleIndex);

        for (int pinIndex=0;pinIndex<8;pinIndex++)
        {
            pinMsr = GetGabPin(ports[pinIndex]);
            pinSrc = GetGabPin(pairports[pinIndex]); 

            if (!pinMsr.Valid()) continue;
            if (!pinSrc.Valid()) continue;


            for(UnsignedS digitizerIndex =0; digitizerIndex <= MaxDigitizers;++digitizerIndex)
    		{
    			RF.DefineSetup ("DigitizerConnectionSetup", pinSrc,RF_SOURCE_CW);
    			RFDIAG.DefineSetup("DigitizerConnectionSetup", pinMsr, RF_MEASURE, RF_DEFAULT_MODE, digitizerIndex);
                RF.ConnectAutoCalLoadBoard (pinMsr,pinSrc, RF_AUTOCAL_THRU);
                TIME.Wait(ALBConnectDelay);
                RFDIAG.ResolveSetup("DigitizerConnectionSetup");
    
    			if( RFDIAG.GetSetupResolved() )		//if a valid Setup
    			{

                    Struct_DigitizerInterConnect.X_Data_Size=0;
                    for (IntS frequencyIndex =0; frequencyIndex < (IntS)testFrequencyVector.size();  ++frequencyIndex)
                    {
                        if (testFrequencyVector[frequencyIndex] > 6e9 )
                            continue;
                        DigPin =  RFDIAG.GetDIGPins(pinMsr);
                        
                        RF.SetDigitizer(pinMsr, DigitizerSampleRate, DigitizerSampleNumber, 50e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
                        RFDIAG.SetSource(pinSrc, RF_SRC_PATH_12,level_1,testFrequencyVector[frequencyIndex]);
                        RFDIAG.SetMeasureUser(pinMsr,RF_RCV_PATH_4 ,RF_SCALAR, 0.0, testFrequencyVector[frequencyIndex], LOOffset, RF_FILTER_BAND_PASS, 1.0e6,7.0e6);
                        
                        RF.Prepare();
                        if( frequencyIndex==0)
                            TIME.Wait( DigitizerDelay);
                        else
                            TIME.Wait( FrequencyDelay );

                        RF.StartMeasure(pinMsr);
                        TIME.Wait( SourceDelay );
                        RF.ReadFrequencyDomain (pinMsr, RF_LOG_DBM, RF_DATA_RAW,dataArray, UTL_VOID);
                        power_1 = dataArray[SITE_1][1101];
                        
                        
                        
                        limitString="CheckConnectionsDigitizer";
                        GetTaskLimits (limitString, limitTarget, limitLow, limitHigh, -8.0,-9.0, -7.0);
                        testID = BaseTestId + pinIndex*100000+ digitizerIndex*10000 + int(testFrequencyVector[frequencyIndex]/10e6);
                        IO.Print(commentString, "Digitizer Connections: Source %s,Measure %s,Digitizer %i,Freq %.2eHz", GetGabPin(pairports[pinIndex]).GetName(), GetGabPin(ports[pinIndex]).GetName(), digitizerIndex, (FloatS)testFrequencyVector[frequencyIndex]); 
                        DlogBool &= pDatalogger->DLog( testID,pinMsr,power_1, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
                        
                        Struct_DigitizerInterConnect.Y_Data[Struct_DigitizerInterConnect.X_Data_Size][Struct_DigitizerInterConnect.Y_Data_Size] = power_1;     
                        Struct_DigitizerInterConnect.X_Data[Struct_DigitizerInterConnect.X_Data_Size] = testFrequencyVector[frequencyIndex];
                        Struct_DigitizerInterConnect.X_Data_Size++;

                        if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();

                    }


                    IO.Print(tempString, "%s, Source %s, Measure %s, Digitizer %i", Struct_DigitizerInterConnect.name, GetGabPin(pairports[pinIndex]).GetName(), GetGabPin(ports[pinIndex]).GetName(), digitizerIndex); 
                    Struct_DigitizerInterConnect.Y_DataLabels[Struct_DigitizerInterConnect.Y_Data_Size] = tempString;                
                    Struct_DigitizerInterConnect.Y_Data_Size++;



                }//if resolve setup
            }//For Digitizer   
        }//For pin Index


bPlotData=true;
if (bPlotData == true)
{  

    PlotData(&Struct_MuxInterConnect,"V");
    PlotData(&Struct_PortInterConnect,"V");
    PlotData(&Struct_PortToLBInterConnect,"dBm");
    PlotData(&Struct_DigitizerInterConnect,"dBm");
}






}//end CheckInterConnect


 
//------------------------------------------------------------------------------------------------------------------------------
//-------------------------       DataLog preprocessor For Isolation Test               ----------------------------------------
// -----------------------------------------------------------------------------------------------------------------------------

void RF32CheckPortModule::Isolation_DataLog(RF_PORT_SWITCH Switch,FloatS Value ,IntS DataLogID,IntS Brick,IntS PortModule)
{

      StringS LimitName,commentString;
      FloatS limitTarget, limitLow, limitHigh;
      RF_PORT_SWITCH SwitchIsolationLimit_1[] =  {RF_PORT_U2,RF_PORT_U14,RF_PORT_U20,RF_PORT_U40,RF_PORT_U43,RF_PORT_U45,RF_PORT_U48,RF_PORT_U50,RF_PORT_U53,RF_PORT_U56,RF_PORT_U59,RF_PORT_U67,RF_PORT_U70,RF_PORT_U73}; 
      int SwitchIsolationLimit_1_Size = 14;
      RF_PORT_SWITCH SwitchIsolationLimit_2[] =  {RF_PORT_U29,RF_PORT_U39,RF_PORT_U44,RF_PORT_U49}; 
      int SwitchIsolationLimit_2_Size = 4;


      StringS SwitchNames[] = {"RF_PORT_U1", "RF_PORT_U2", "RF_PORT_U4", "RF_PORT_U5", "RF_PORT_U7", "RF_PORT_U8", "RF_PORT_U9",  "RF_PORT_U10", "RF_PORT_U11", "RF_PORT_U12",
                               "RF_PORT_U13","RF_PORT_U14","RF_PORT_U19","RF_PORT_U20","RF_PORT_U25","RF_PORT_U26","RF_PORT_U27", "RF_PORT_U29", "RF_PORT_U30", "RF_PORT_U31",
                               "RF_PORT_U32","RF_PORT_U34","RF_PORT_U35","RF_PORT_U37","RF_PORT_U39","RF_PORT_U40","RF_PORT_U42", "RF_PORT_U43", "RF_PORT_U44", "RF_PORT_U45",
                               "RF_PORT_U47","RF_PORT_U48","RF_PORT_U49","RF_PORT_U50","RF_PORT_U52","RF_PORT_U53","RF_PORT_U54", "RF_PORT_U55", "RF_PORT_U56", "RF_PORT_U57",
                               "RF_PORT_U59","RF_PORT_U60","RF_PORT_U61","RF_PORT_U62","RF_PORT_U63","RF_PORT_U67","RF_PORT_U70", "RF_PORT_U71", "RF_PORT_U73", "RF_PORT_U87",
                               "RF_PORT_U88","RF_PORT_U89","RF_PORT_U90","RF_PORT_U91","RF_PORT_U92","RF_PORT_U93","RF_PORT_U100","RF_PORT_U104","RF_PORT_U119","RF_PORT_U120"};

      LimitName = "RF32_Port_IsolationLimit_3";
      for (IntS SwitchIndex =0; SwitchIndex < SwitchIsolationLimit_1_Size;  ++SwitchIndex)       
          if (Switch == (int) SwitchIsolationLimit_1[SwitchIndex])
                LimitName = "RF32_Port_IsolationLimit_1";
                                
      for (IntS SwitchIndex =0; SwitchIndex < SwitchIsolationLimit_2_Size;  ++SwitchIndex)       
          if (Switch == (int) SwitchIsolationLimit_2[SwitchIndex])
                LimitName = "RF32_Port_IsolationLimit_2";    

      if (!GetTaskLimits (LimitName, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0))
          std::cout << "Limit Parameter " << LimitName<< " not found." << endl;

      IO.Print( commentString,"Isolation Brick %i Port %i Switch %s", Brick , PortModule, SwitchNames[Switch]);

      if( using_sim ) Value = limitTarget;
      DcvDlogControl::SetStdfEnable(false);
      DlogBool &= pDatalogger->DLog( DataLogID, GetGabPin(1).GetName(),Value, limitTarget, limitLow, limitHigh, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 4);
      DcvDlogControl::SetStdfEnable(true);



      DlogBool &= pDatalogger->DLog( DataLogID, GetGabPin(1).GetName(),Value, -50, -1000, +1000, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 4);























}//end Isolation_DataLog





//------------------------------------------------------------------------------------------------------------------------------
//-------------------------          Plot data from Struct_SaveDataPortModule               ----------------------------------------------
// -----------------------------------------------------------------------------------------------------------------------------
void RF32CheckPortModule::PlotData (Struct_SaveDataPortModule *SaveData_ptr, StringS units=" ")
{
int numPoints = 2048;
int numParams =32;    
const int MaxNumParams =100;

Struct_SaveDataPortModule testData = *SaveData_ptr;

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
    freqResponsePlot.SetXLabel("Frequency");
    freqResponsePlot.SetYLabel(units);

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
    freqResponsePlot.Close();

    WriteSVArray(plotData, headers, "/tmp/"+testData.name+".txt");

}








//------------------------------------------------------------------------------------------------------------------------------
//-------------------------        Get the Frequencies for the test               ----------------------------------------------
// -----------------------------------------------------------------------------------------------------------------------------

void RF32CheckPortModule::GetTestFrequencies(double frequency,Circuit_Type circuit_type,BoolS bExtendedFrequency ,double startfreq ,double stopfreq,double stepsize)
{
 
FloatS FreqStep = 10e6;
FloatS MaxGeneratorFrequency  = 8.0e9; 

    
    if ( AutoCalLBType != RF_AUTOCAL_32)
        MaxGeneratorFrequency = 6.0e9;

    enum executeMode
    {
        normal,
        factorymode
    };

    executeMode testmode = normal;
    if (bExtendedFrequency)
         testmode = factorymode;
   
    testFrequencyVector.clear();    //empty the vector
    if (circuit_type == Filter)
    {   
        switch (testmode)
        {
            case normal:       testFrequencyVector.push_back(startfreq);testFrequencyVector.push_back(frequency);testFrequencyVector.push_back(stopfreq); break;
            case factorymode: 
                for (double n = startfreq; n <= stopfreq;n=n+stepsize)
                    if (n < MaxGeneratorFrequency)
                          testFrequencyVector.push_back(n); 
                    break;
            default: testFrequencyVector.push_back(TestRefFrequency);
        }
    }//end if filter type

    else if (circuit_type == BandPass)
    {   
        switch (testmode)
        {
            case normal:       testFrequencyVector.push_back(frequency*0.1); testFrequencyVector.push_back(frequency);testFrequencyVector.push_back(frequency*10.0); break;
            case factorymode: 
                for (double n = frequency/10.0; n <= 2.0*frequency;n=n+frequency/20.0)
                    if (n < MaxGeneratorFrequency)
                          testFrequencyVector.push_back(n); 
                    break;
            default: testFrequencyVector.push_back(TestRefFrequency);
        }
    }//end if BandPass type
 

    else if (circuit_type == Wideband)  //wideband measurement
    {
        switch (testmode)
        {
            case normal:       testFrequencyVector.push_back(TestRefFrequency); break;
            case factorymode:
                for (FloatS n = startfreq; n <= stopfreq;n=n + stepsize)
                     testFrequencyVector.push_back(n);
                break; 
            default: testFrequencyVector.push_back(TestRefFrequency);                                                          //Default is a single frequency 
        }
    }//else if wideband
    else //amplifier
        switch (testmode)
        {
            case normal:       testFrequencyVector.push_back(startfreq); testFrequencyVector.push_back(stopfreq); break;
            case factorymode:  for (FloatS n = startfreq; n <= stopfreq;n=n + stepsize)    testFrequencyVector.push_back(n);break;         //500Mhz to 6Ghz in 500Mhz steps
            default:            testFrequencyVector.push_back(startfreq); testFrequencyVector.push_back(stopfreq); break;                  //Default is a 2  frequencies
        }

        for (int n =0; n < testFrequencyVector.size(); n++)
            if (testFrequencyVector[n] > MaxGeneratorFrequency)
                testFrequencyVector[n] = MaxGeneratorFrequency;


}//end of get test frequencies





//------------------------------------------------------------------------------------------------------------------------------
//-------------------------                      Calculate the FFT Bin            ----------------------------------------------
// -----------------------------------------------------------------------------------------------------------------------------
int RF32CheckPortModule::CalculateBin(int    N,		// (in)    number of samples
				 double  Fs,	// (in)    sampling frequency (in kHz)
				 double *Ftone)	// (inout) desired tone frequency (in kHz) 
{
	double Mtemp     = 0.0;
	double M_local   = 0.0;
	int    M         = 0;	// (out)   bin number
	int    NyqRegion = 1;	//  0< Region1 <F2/2 ,  Fs/2<Region2<1Fs;
							// Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs;
							//2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
							//3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs;
	M_local =  (*Ftone *(double)(N))/Fs;		 // calculate fractional M: 
	M  =  (int)(M_local + 0.5);					 // round to get an integer value for M:
	Mtemp = M;

	*Ftone = ((double) (M)) * Fs / ((double) N); // calculate actual bin tone 
	while (Mtemp > (N/2))
	{
		Mtemp = N - Mtemp;
		NyqRegion = NyqRegion + 1;
		if (Mtemp<0)
		{                          
			Mtemp = (Mtemp * (-1));
		}
	}           
	M = (int)Mtemp;
	return M;
}




//------------------------------------------------------------------------------------------------------------------------------
//-------------------------           Start the measure and return the data       ----------------------------------------------
// -----------------------------------------------------------------------------------------------------------------------------

FloatS RF32CheckPortModule::GetMeasure_dbM(PinM pinMsr,FloatS digSampleRate,UnsignedS numOfsamples,UnsignedS sampleBin)
{
    FloatM1D dataArray1(numOfsamples/2+1);
    //FloatM1D simdata(numOfsamples);

//RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
 //    cout<<"DCV Debug:Get Measure dbM.\tpinMsr =" <<pinMsr  <<"\tdigSampleRate =" << digSampleRate << "\tnumOfsamples "<< numOfsamples << "\tsampleBin " << sampleBin <<endl;

//RFDIAG.DumpPort(1,1);

    RF.SetDigitizer(pinMsr,digSampleRate, numOfsamples, 200.0e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, true);
    RF.Prepare();
    TIME.Wait( SourceDelay + DigitizerDelay );
    RF.StartMeasure(pinMsr);
    TIME.Wait( 0.0020 ); // capture 4096 samples at 4.096MHz
    RF.ReadFrequencyDomain (pinMsr, RF_LOG_DBM, RF_DATA_RAW,dataArray1, UTL_VOID/*simdata*/);
    return dataArray1[SITE_1][sampleBin]; 

}





//------------------------------------------------------------------------------------------------------------------------------
//-------------------------        Get the Charaacterisation parameters           ----------------------------------------------
// -----------------------------------------------------------------------------------------------------------------------------
void RF32CheckPortModule::GetCharParameters()
{

StringS OpvarString;


/*
    TaskTrace=false;
    BoolS defaultTaskTrace = TaskTrace;
    OpvarString = "RF32_TASK_TRACE";
    if( !GetCharParameter("RF32_TASK_TRACE", defaultTaskTrace )) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) TaskTrace = GetBoolOpVar (OpvarString);
*/

    OpvarString = "PORT_MODULE_ENABLE_ALL_TESTS";
    if( !GetCharParameter("PORT_MODULE_ENABLE_ALL_TESTS",bPortModuleEnableAllTests)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars )    bPortModuleEnableAllTests = GetBoolOpVar (OpvarString);
    if (TaskTrace) cout << "Enable All tests = "<<bPortModuleEnableAllTests <<endl;

    bExtendedFrequency =false;  
    StringS bExtendedFrequencyString = "PORT_MODULE_RF_ENABLE_EXTENDED_CHECK"; 
    if( !GetCharParameter("PORT_MODULE_RF_ENABLE_EXTENDED_CHECK",bExtendedFrequency))  if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;  
    if( UseOpToolOpVars )    bExtendedFrequency = GetBoolOpVar (bExtendedFrequencyString);
    bPlotData =bExtendedFrequency;
    if (TaskTrace) cout << "Extended frequency = "<<bExtendedFrequency <<endl;

    bPlotDetector5Data = false;
    OpvarString = "Plot_Detector5_Data";
    if( !GetCharParameter("PLOT_DETECTOR5_DATA", bPlotDetector5Data )) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bPlotDetector5Data = GetFloatOpVar (OpvarString);









    OpvarString = "PORT_MODULE_RF_TEST_FREQUENCY";
TestRefFrequency=1e9;
    if( !GetCharParameter("PORT_MODULE_RF_TEST_FREQUENCY", TestRefFrequency )) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;   
    if( UseOpToolOpVars ) TestRefFrequency = GetFloatOpVar (OpvarString);
    if (TestRefFrequency < 10e6)
    {
        cout <<" RF32 Port Module Test Frequency less then 10Mhz, setting to 1Ghz"<<endl;
        TestRefFrequency = 1.0e9;
    }
    if (TestRefFrequency > 8.0e9)
    {
        cout <<" RF32 Port Module Test Frequency greater then 6Ghz, setting to 1Ghz"<<endl;
        TestRefFrequency = 1.0e9;
    }
    if (TaskTrace) cout << "Test Ref frequency = "<<TestRefFrequency <<endl;


/*
    OpvarString = "PORT_MODULE_CouplerDSA_Use_Power_Meter";
    if( !GetCharParameter("PORT_MODULE_CouplerDSA_Use_Power_Meter",UsePowerMeter)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl; 
    if( UseOpToolOpVars ) UsePowerMeter = GetBoolOpVar (OpvarString);
    if (TaskTrace)  cout << "UsePowerMeter = "<<UsePowerMeter <<endl;
*/



    OpvarString = "PORT_MODULE_CHECK_CPLD";
    bPortModuleEnableCPLDTests = false;
    if( !GetCharParameter("PORT_MODULE_CHECK_CPLD",bPortModuleEnableCPLDTests)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bPortModuleEnableCPLDTests = GetBoolOpVar (OpvarString);
    if (TaskTrace) cout << "Enable CPLD tests = "<<bPortModuleEnableCPLDTests <<endl;

    OpvarString = "PORT_MODULE_MONITOR_VOLTAGES";
    bPortModuleEnableMonitorTests =false;
    if( !GetCharParameter("PORT_MODULE_MONITOR_VOLTAGES",bPortModuleEnableMonitorTests)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bPortModuleEnableMonitorTests = GetBoolOpVar (OpvarString);
    if (TaskTrace) cout << "Enable Port Monitior Voltages = "<< bPortModuleEnableMonitorTests <<endl;


    OpvarString = "PORT_MODULE_INPUT_CIRCUIT";
    bPortModuleEnableInputCircuitTests =false;
    if( !GetCharParameter("PORT_MODULE_INPUT_CIRCUIT",bPortModuleEnableInputCircuitTests)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bPortModuleEnableInputCircuitTests = GetBoolOpVar (OpvarString);
    if (TaskTrace) cout << "PORT_MODULE_INPUT_CIRCUIT = "<< bPortModuleEnableInputCircuitTests <<endl;


    OpvarString = "PORT_MODULE_RECEIVE_CIRCUIT";
    bPortModuleEnableReceiveCircuitTests =false;
    if( !GetCharParameter("PORT_MODULE_RECEIVE_CIRCUIT",bPortModuleEnableReceiveCircuitTests)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bPortModuleEnableReceiveCircuitTests = GetBoolOpVar (OpvarString);
    if (TaskTrace) cout << "Enable Port Receive Circuit = "<<bPortModuleEnableReceiveCircuitTests <<endl;


    OpvarString = "PORT_MODULE_IF";
    bPortModuleEnableIFCircuitTests =false;
    if( !GetCharParameter("PORT_MODULE_IF_RF",bPortModuleEnableIFCircuitTests)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bPortModuleEnableIFCircuitTests = GetBoolOpVar (OpvarString);  

    if (TaskTrace) cout << "Enable Port IF RF Circuit = "<<bPortModuleEnableIFCircuitTests <<endl;

    OpvarString = "PORT_MODULE_LO";
    bPortModuleEnableLOTests =false;
    if( !GetCharParameter("PORT_MODULE_LO",bPortModuleEnableLOTests)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bPortModuleEnableLOTests = GetBoolOpVar (OpvarString);
    if (TaskTrace) cout << "Enable Port LO Circuit = "<<bPortModuleEnableIFCircuitTests <<endl;

    OpvarString = "PORT_MODULE_NOISE";
    bPortModuleEnableNoiseTests =false;
    if( !GetCharParameter("PORT_MODULE_NOISE",bPortModuleEnableNoiseTests)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bPortModuleEnableNoiseTests = GetBoolOpVar (OpvarString);
    if (TaskTrace) cout << "Enable Port Noise = "<<bPortModuleEnableNoiseTests <<endl;


    OpvarString = "PORT_MODULE_ISOLATION";
    bPortModuleEnableIsolationTests =false;
    if( !GetCharParameter("PORT_MODULE_ISOLATION",bPortModuleEnableIsolationTests)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bPortModuleEnableIsolationTests = GetBoolOpVar (OpvarString);
    if (TaskTrace) cout << "Enable Port Isolation = "<<bPortModuleEnableIsolationTests <<endl;


    OpvarString = "PortModule_CheckInterConnect";
    bPortModuleEnableInterConnect =false;
//    if( !GetCharParameter("PortModule_CheckInterConnect",bPortModuleEnableInterConnect)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
//    if( UseOpToolOpVars ) bPortModuleEnableInterConnect = GetBoolOpVar (OpvarString);
//    if (TaskTrace) cout << "Enable Port Noise = "<<bPortModuleEnableNoiseTests <<endl;


BoolS use1MhzBPFilter;

    OpvarString = "PORT_MODULE_NOISE_1MHZ_BP_FILTER";
    if( !GetCharParameter("PORT_MODULE_NOISE_1MHZ_BP_FILTER",use1MhzBPFilter)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) use1MhzBPFilter = GetBoolOpVar (OpvarString);

    if (use1MhzBPFilter)
        noiseFilterType = RF_FILTER_BAND_PASS;
    else
        noiseFilterType = RF_FILTER_LOW_PASS;
    if (TaskTrace) cout << "PORT_MODULE_NOISE_1MHZ_BP_FILTER = "<<use1MhzBPFilter <<endl;



/*
    OpvarString = "PORT_MODULE_NOISE_DIPLEXER";
    if( !GetCharParameter("PORT_MODULE_NOISE_DIPLEXER",diplexerValue)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) diplexerValue = GetFloatOpVar (OpvarString);
    if (diplexerValue < 7e6) diplexerValue = 7e6;
    if (diplexerValue > 200e6) diplexerValue = 200e6;
    if (TaskTrace) cout << "Port Module Diplexer Value = "<<diplexerValue <<endl;

    OpvarString = "PORT_MODULE_NOISE_FILTER";
    if( !GetCharParameter("PORT_MODULE_NOISE_FILTER",filterValue)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) filterValue = GetFloatOpVar (OpvarString);
    if (filterValue == 0)   filterValue = 1e6;
    if (filterValue == 1e6) noiseFilterType = RF_FILTER_BAND_PASS;
    if (filterValue > 200e6)   filterValue = 200e6;

    else  noiseFilterType = RF_FILTER_LOW_PASS;
    if (TaskTrace) cout << "Port Module Filter Value = "<<filterValue <<endl;

*/





    OpvarString = "PORT_MODULE_FREQUENCY_START";
    if( !GetCharParameter("PORT_MODULE_FREQUENCY_START",freqStartValue)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) freqStartValue = GetFloatOpVar (OpvarString);
    if (TaskTrace) cout << "Port Module Frequency Start = "<<freqStartValue <<endl;

    OpvarString = "PORT_MODULE_FREQUENCY_STOP";
    if( !GetCharParameter("PORT_MODULE_FREQUENCY_STOP",freqStopValue)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if ( UseOpToolOpVars ) freqStopValue = GetFloatOpVar (OpvarString);
    if (TaskTrace) cout << "Port Module Frequency Stop = "<<freqStopValue <<endl;


    OpvarString = "PORT_MODULE_FREQUENCY_STEPSIZE";
    if( !GetCharParameter("PORT_MODULE_FREQUENCY_STEPSIZE",freqStepValue)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) freqStepValue = GetFloatOpVar (OpvarString); 
    if (freqStartValue < 10e6)   freqStartValue=10e6;
    if (freqStopValue >8e9)   freqStopValue=8e9;
    if ((freqStopValue-freqStartValue)/freqStepValue > 800) freqStepValue = 10e6;
    if (TaskTrace) cout << "Port Module Frequency Step = "<<freqStepValue <<endl;



    OpvarString = "PORT_MODULE_CALIBRATE_PA";
    if( !GetCharParameter("PORT_MODULE_CALIBRATE_PA",bPortModuleEnableCalibratePA)) if (TaskTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bPortModuleEnableCalibratePA = GetBoolOpVar (OpvarString);
    if (TaskTrace) cout << "Enable Port PORT_MODULE_CALIBRATE_PA = "<<bPortModuleEnableCalibratePA <<endl;








}





//------------------------------------------------------------------------------------------------------------------------------
//-------------------------        Make the connections and Set  the level and freq at specified port           ----------------
// -----------------------------------------------------------------------------------------------------------------------------

void RF32CheckPortModule::PortModuleSetSource(IntS Brick,IntS SourcePortModule,PinM pinSrc,PinM pinMsr, FloatS Frequency,FloatS Level,RF_PORT_SRC_MODE SourcePortMode,IntS OutPutPort )
{
    if (Frequency <= 6e9)
    {
        if (TaskTrace)cout<<"Set Source Port: "<<pinSrc <<"\tLevel: " << Level <<"\tFrequency: "<< Frequency<<endl;
        RF.ConnectAutoCalLoadBoard (pinMsr, pinSrc,RF_AUTOCAL_THRU);
        RFDIAG.SetSourcePort(Brick, SourcePortModule, Frequency, Level, SourcePortMode);
        RFDIAG.SetPortSrc (Brick, SourcePortModule,SourcePortMode, 0.0, false, OutPutPort, 0.0);




    }
    else //Frequency > 6e9
        if (AutoCalLBType == RF_AUTOCAL_32 )
        {    
            if (Level > 10)
                Level = 10;
            if (Level < -40)
                Level = -40;
            

            RF.ConnectAutoCalLoadBoard (pinMsr,RF_AUTOCAL_EXTERNAL_SOURCE);
            RF.SetAutoCalLoadBoardExternalSource(Level,Frequency);
            RF.SetAutoCalLoadBoardExternalSourceOn();
        }
   TIME.Wait(ALBConnectDelay);
}





UDSTASK_CLASS(RF32CheckPortModule)
