// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalModulationAwg.cpp
// Description: RF32 DCV source file
// 


#include "RF32CalModulationAwg.h"
#include "GNUplotSV.h"                  // for GNUPlotSV
#include "DcvDlogControl.h"

using namespace DCV;
using namespace std;


void RF32CalModulationAwg::InitParams()               // Used to initialize Task data
{
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    AddCharParameter("RF32_AWG_PLOT_ENABLE","RF32_AWG_PLOT_ENABLE",BoolS(false));         
 }

void RF32CalModulationAwg::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    // Default to the Cal Mode if there is no CheckMode Task Parameter specified in the xml file.
    GetTaskParameter("CheckMode", CheckMode, false);
}

void RF32CalModulationAwg::DCVTaskExecute()        // Used to execute a Task
{  
    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    // task start time
    StartTaskTimeTrace(); 
    BoolS DlogBool;

    if( CheckMode)
    {
        // Indicate that Check Mode is being used
        // In the Check Mode only one RF Frequency (2.408GHz) is calibrated,for the subsequent AWG Conncections check.
        pDatalogger->DLogTestMessage( 0, "CHECK MODE\n" );
    }

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time

	// Use generic datalogger
	StringS rfTitle = "RF32CalModulationAwg";
	pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( rfTitle );


        //Exit if no AwGs installed
    if (!SWGsAreInstalled  && !using_sim) 
    {
        DlogBool &= pDatalogger->DLogPassMessage(RFDIAG.GetBrickSlot( RF_BRICK_1), 1, 0, "Exit: No AWGs Insalled for RF32 Brick1", "");
        DlogBool &= pDatalogger->DLogPassMessage(RFDIAG.GetBrickSlot( RF_BRICK_2), 2, 0, "Exit: No AWGs Insalled for RF32 Brick2", "");
        return;
    }
        
    StringS OpvarString  = "RF32_AWG_PLOT_ENABLE";
    if( !GetCharParameter("RF32_AWG_PLOT_ENABLE",bAWGCAL_PlotEnable) ) cout<<"Internal Error: Characaterization Parameter "<< OpvarString <<endl;
    if( UseOpToolOpVars ) bAWGCAL_PlotEnable = GetBoolOpVar (OpvarString);
    if( TaskTrace || bAWGCAL_PlotEnable!=false) cout << "bAWGCAL_PlotEnable = " << bAWGCAL_PlotEnable <<  endl;

    RF32_AwgCalibration(); 
    // restore cal mode
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );

    //mark task end time
    EndTaskTimeTrace();
}

  
// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CalModulationAwg::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // restore cal mode
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );
}

void RF32CalModulationAwg::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
        StringS OpvarString  = "RF32_AWG_PLOT_ENABLE";
    if( !GetCharParameter("RF32_AWG_PLOT_ENABLE",bAWGCAL_PlotEnable) ) cout<<"Internal Error: Characaterization Parameter "<< OpvarString <<endl;
    if( UseOpToolOpVars ) bAWGCAL_PlotEnable = GetBoolOpVar (OpvarString);
    if( TaskTrace || bAWGCAL_PlotEnable!=false) cout << "bAWGCAL_PlotEnable = " << bAWGCAL_PlotEnable <<  endl;

}


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                  AWG gain and offset calibration 
//                  maximize carrier and sideband suppression                 
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalModulationAwg::RF32_AwgCalibration()
{  
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::RF32_AwgCalibration()" << endl;

    //UTL_RFDIAG      RFDIAG;
    FloatS          limitTarget;        
    FloatS          limitLow;         
    FloatS          limitHigh;         
    unsigned        testID;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE; 
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE; 
    StringS         commentString = "";
    int             numDigits = 4;
    PinM            msrPin;
    PinM            srcPin;
    PinML           DigPin;
    int             numBricks = RFDIAG.GetNumBricks();
    UnsignedS       MaxPins = 32;
    RFGeneratorM1D  generatorID;
    int             generatorID_int;
    const int       maxNumFilters = 3;
    double          awgFilterValue[maxNumFilters] ={9.0e6,49.0e6,99.0e6}; 
    double          sampleRate =  4.096e6;        //1.024e6;
    int             numOfSamples = 4096;   //1024;//
    int             numUTPs = 12;
    FloatS          samplingWait = numUTPs*1.1*sampleRate/numOfSamples;
    int             dataBin;
    double          LOOffset = 1.101e6;
    double          awgSampleRate =  204.8e6;

    BoolS           DlogBool = true;
    unsigned        AWG_I_Gain_BaseTestID = 00000000;
    double          I_Gain_Array[800];
    double          I_Gain_Error_Array[800];

    unsigned        AWG_Q_Gain_BaseTestID = 10000000;
    double          Q_Gain_Array[800];
    double          Q_Gain_Error_Array[800];

    unsigned        AWG_I_Offset_BaseTestID = 20000000;
    double          I_Offset_Array[800];
    double          I_Offset_Error_Array[800];

    unsigned        AWG_Q_Offset_BaseTestID = 30000000;
    double          Q_Offset_Array[800];
    double          Q_Offset_Error_Array[800];

    unsigned        CarrierSuppression_BaseTestID = 40000000;
    unsigned        USBSuppression_BaseTestID = 50000000;

    unsigned int    plotsize;
    double          plotData[65536];

    double          minOffset=-0.030;             //Start level for Offset iteration
    double          maxOffset = 0.030;            ////Start level for Offset iteration
    double          offsetStepSize =0.000150;      //Offset iteration step size

    double          minGain  = 0.40;             //Start level for gain iteration
    double          maxGain  = 0.60;            //Stop level for gain iteration
    double          GainStepSize = 0.000150;        //Gain iteration stepsize 
    double          Gain;

    double          targetLevel = 6.0;
    double          plot_OffsetArray[2000];

    double          I_Gain;
    FloatS          I_GainMin;
    double          I_Offset;
    FloatS          I_OffsetMin;

    double          Q_Gain;
    FloatS          Q_GainMin;
    double          Q_Offset;
    FloatS          Q_OffsetMin;

    //int             plotIndex = 0;

    int             Carrier_Freq_Bin;
    double          Ref_Carrier_Power; 

    double          USB_Freq;
    int             USB_Data_Bin;
    double          USB_Power;

    double          LSB_Freq;
    int             LSB_Data_Bin;
    double          LSB_Power;

    double          Carrier_Power;

    RFRcvPathS      measurePath = RF_RCV_PATH_5;
    RFSrcPathS      SourcePath = RF_SRC_PATH_11;

    double          IF_DSA = 0.0;
    double          awgPatternGain = 1.00;
    FloatM          ModulatingLevel = 1.00;
    FloatM          genLevel =-60.0;             //Amplitude of generator in dB
    FloatM          MeasureLevel = -10.0;
    FloatM1D        dataArray1(numOfSamples/2+1);
    FloatM2D        CalFactorArray(1,4);

    RFCalPortFreqList PortFrequencyStructurelist;
    RFCalPortFreqList::iterator  PortFrequencyStructurelistIterator;

    FloatM1D         carrierFrequencyVector;    
    PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_MOD, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP,&MapFFFRemoveAbove6GHz);
    UnsignedS numPinSets = PortFrequencyStructurelist.size();
    carrierFrequencyVector = (*PortFrequencyStructurelist.begin()).FrequencyList;
          
    // In Check Mode override what the calobject and use only one frequency 2.408GHz
    if( CheckMode)
    {
        FloatM FreqM = 2.408e9;
        carrierFrequencyVector = FloatM1D( 1, FreqM );
    }

    vector<double> modulationFrequencyVector;   
    modulationFrequencyVector.push_back(10.0e3);

    RF.Initialize ();
    TIME.Wait( InitializeDelay);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);


    BoolS setupResolved = false;
    BoolS1D testedGenerators(4);
    testedGenerators = false;

    for( unsigned generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); generatorOption++ )
    {
        for( int brick =1; brick <= numBricks; brick++ )
        {
            IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)brick );
            if( TaskTrace )  cout<<"Brick=" << brick <<endl;
            setupResolved = false;
            if( brick == 1 )
            {
                srcPin = GetGabPin(ports[0]);
                msrPin = GetGabPin(pairports[0]);
            }

            else
            {
                srcPin = GetGabPin(ports[1]);
                msrPin = GetGabPin(pairports[1]);
            }

            if( TaskTrace )  cout<<"//Resolve Setup Measure Pin "<< msrPin << "   Source Pin "<< srcPin<< "   Gen Option " <<generatorOption << endl;
            if( (msrPin.ValidPin()) && (srcPin.ValidPin()) )
            {
                RFDIAG.DefineSetup("AWG_Setup", srcPin, RF_SOURCE_MOD, RF_GEN_PER_PORT,generatorOption);
                RF.DefineSetup("AWG_Setup", msrPin, RF_MEASURE);
                RF.ResolveSetup("AWG_Setup");
                setupResolved =  RFDIAG.GetSetupResolved(); 
                if( TaskTrace )  cout<<"//setupResolved =  RFDIAG.GetSetupResolved(); = "<< setupResolved << endl;
            }

            if ( RFDIAG.GetSetupResolved() )
            {
                if( TaskTrace )  cout << "//Inside if ( RFDIAG.GetSetupResolved() ) " << endl;

                generatorID = RFDIAG.GetGeneratorID(srcPin);
                generatorID_int = generatorID[SITE_1][0];
                if( TaskTrace )  cout << "//generatorID = RFDIAG.GetGeneratorID(srcPin); = " << generatorID << endl;
                if( TaskTrace )  cout << "//generatorID_int = generatorID[SITE_1][0]; = " << generatorID_int << endl;

                if( TaskTrace )  cout << "//testedGenerators[" << generatorID_int-1 << "] = " << testedGenerators[generatorID_int-1] << endl;
                if( TaskTrace )  cout << "Cal'd Gen  = (testedGenerators[generatorID_int-1] != true) = " << (testedGenerators[generatorID_int-1] != true) << endl;
// CHECK                if( testedGenerators[generatorID_int-1] != true )
                {
                    testedGenerators[generatorID_int-1] = true;
                     if( TaskTrace )  cout << "//testedGenerators[" << generatorID_int-1 << "] = " << testedGenerators[generatorID_int-1] << endl;
    
                    if( TaskTrace )  cout << "//Iterate through bricks/mux/port and ResetMux, SetSourceMux and ResetPort " << endl;
                    for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                    {
                        for (UnsignedS mux = 1; mux <= 2; ++mux  )
                        {
                            RFDIAG.ResetMux(brick,mux);
                            RFDIAG.SetSourceMux (brick, mux, offGeneratorFrequency, minGeneratorLevel,RF_MUX_ISOLATED);
                        }
                        RFDIAG.ResetMux(brick,3);
                        for (UnsignedS port = 1; port <= 4; ++port  )
                            RFDIAG.ResetPort(brick,port);
                    }
                    if( TaskTrace )  cout << "//RF.SetAutoCalLoadBoardExternalSourceOn();Park;Off" << endl;
                    RF.SetAutoCalLoadBoardExternalSourceOn ();  
                    RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,parkVaunixFreq);
                    RF.SetAutoCalLoadBoardExternalSourceOff (); 
    
                    if( TaskTrace )  cout<<"generatorID_int "<<generatorID_int  << "\tPin  "<< srcPin<< endl;
                    if( TaskTrace )  cout<<"After Generator" << endl;
                        DigPin =  RFDIAG.GetDIGPins(msrPin);
                        RF.ConnectAutoCalLoadBoard (srcPin, msrPin, RF_AUTOCAL_THRU);
                        TIME.Wait( ALBConnectDelay );
        
                        if( TaskTrace )  cout<<"RF32 Cal AWG:Setup Resolve "<<endl;
                        if( TaskTrace ) cout<<"Source Pin: " << srcPin << "\tMeasure Pin: "<<   msrPin<< "   DigHSB Pin: " << DigPin << "     Generator Id: "<< generatorID<<endl;
    
                        //double arrayI_GainMin[carrierFrequencyVector.GetSize()];
                        //double arrayQ_GainMin[carrierFrequencyVector.GetSize()];
                        //double arrayI_OffsetMin[carrierFrequencyVector.GetSize()];
                        //double arrayQ_OffsetMin[carrierFrequencyVector.GetSize()];
    
                        for( unsigned awgFilterIndex =0; awgFilterIndex < (int)RF_AWG_FILTER_NUM; awgFilterIndex++ )
                        {
                            for( int carrierIndex = 0; carrierIndex < carrierFrequencyVector.GetSize(); carrierIndex=carrierIndex +1 )
                            {
                                if( carrierFrequencyVector[SITE_1][carrierIndex] > 6.0e9 ) continue;
                                //adjust generator level based on frequency
                                genLevel = 5.0e-9*carrierFrequencyVector[SITE_1][carrierIndex]  - 40.0;//50.00;
                                if( carrierFrequencyVector[SITE_1][carrierIndex] < 100e6 ) continue;
                                if( TaskTrace )  cout<<"RF32 Cal AWG:Generator Level "<< genLevel <<endl;

                                for( int modulationIndex = 0; modulationIndex < modulationFrequencyVector.size();modulationIndex= modulationIndex+1 )
                                {
                                    int saveIndex =0;
                                    //Only Execute if carrier frequency is greater than 10 * Modulating Frequency and mod freq < AWG filter setting
                                    if( TaskTrace )   cout << "modulationFrequencyVector[modulationIndex]=" << modulationFrequencyVector[modulationIndex] << endl;
                                    if( TaskTrace )   cout << "carrierFrequencyVector[SITE_1][carrierIndex]=" << carrierFrequencyVector[SITE_1][carrierIndex] << endl;
                                    if( TaskTrace )   cout << "modulationFrequencyVector[modulationIndex]=" << modulationFrequencyVector[modulationIndex] << endl;
                                    if( TaskTrace )   cout << "awgFilterValue[awgFilterIndex]=" << awgFilterValue[awgFilterIndex] << endl;
                                    if( (10.0  * modulationFrequencyVector[modulationIndex] < carrierFrequencyVector[SITE_1][carrierIndex]) && (modulationFrequencyVector[modulationIndex] < awgFilterValue[awgFilterIndex]) )
                                    {
                                        double filterFreq = 50.0e3;
                                        if( TaskTrace )   cout << "RF.SetDigitizer( " << msrPin<< ", " << sampleRate << ", " << numOfSamples << ", " << filterFreq << ",RF_HIGH_PRECISION, " << numUTPs << ",RF_AVERAGE_UTP, 1, false);" <<  endl;
                                        RF.SetDigitizer(msrPin, sampleRate, numOfSamples, filterFreq, RF_HIGH_PRECISION,numUTPs,RF_AVERAGE_UTP, 1, false);
                                        USB_Freq = LOOffset + modulationFrequencyVector[modulationIndex];
                                        LSB_Freq = LOOffset - modulationFrequencyVector[modulationIndex];
        
                                        Carrier_Freq_Bin = CalculateBin(numOfSamples, sampleRate, &LOOffset); 
                                        if( TaskTrace )   cout << "Carrier_Freq_Bin=" << Carrier_Freq_Bin << endl;
                                        LSB_Data_Bin = CalculateBin(numOfSamples, sampleRate, &LSB_Freq); 
                                        if( TaskTrace )   cout << "LSB_Data_Bin=" << LSB_Data_Bin << endl;
                                        USB_Data_Bin = CalculateBin(numOfSamples, sampleRate, &USB_Freq); 
                                        if( TaskTrace )   cout << "USB_Data_Bin=" << USB_Data_Bin << endl;
        
                                        if( TaskTrace )   cout<<"RF32 Cal AWG:Disconnect AWG "<<endl;
                                        RF.DisconnectAWG(srcPin);
                                        //****************************************************************
                                        //***                          Gain                            ***
                                        //****************************************************************
                                        RF.DeleteWaveform ("WaveForm");   
                                        for( int modulationmode = (int)RF_MODULATION_I;modulationmode <= (int)RF_MODULATION_Q; modulationmode++ )
                                        {
                                            FloatS minCarrier = 20.0;
                                            //plotIndex=0;
    
                                            //Setup AWG
                                            if( TaskTrace )  cout<< "RF32 Cal AWG:Setup the AWG " <<endl;
                                            RF.DisableModulation(srcPin);
                                            RF.DisconnectAWG(srcPin);
                                            RF.DefineSineWaveform ("WaveForm", srcPin, awgFilterValue[awgFilterIndex], modulationFrequencyVector[modulationIndex], 0.0, (RF_MODULATION_MODE)modulationmode);
                                            RF.LoadWaveform ("WaveForm", RF_TONE_1);
                                            RF.SelectWaveform("WaveForm", srcPin,(RF_MODULATION_MODE)modulationmode);
                                            RF.SelectSetup("AWG_Setup");
                                            RFDIAG.SetSource (srcPin, SourcePath, genLevel, (FloatM)carrierFrequencyVector[SITE_1][carrierIndex]);
                                            if( TaskTrace )  cout<< "RF32 Cal AWG:Prepare " <<endl;
                                            RF.Prepare();
    
                                            RF.SetAWGGain (srcPin, 0.5, DSP_ANALOG_GAIN, (RF_MODULATION_MODE)modulationmode);
                                            RF.SetAWGCommonModeOffset (srcPin,0.0, (RF_MODULATION_MODE)modulationmode);
    
                                            if( TaskTrace )  cout<< "RF32 Cal AWG:Start AWG" <<endl;
                                            RF.StartAWG(srcPin,(RF_MODULATION_MODE)modulationmode);
    
                                            if( TaskTrace )  cout<< "RF32 Cal AWG:Setup the Measure" <<endl;
                                            RFDIAG.SetMeasureUser(msrPin,measurePath  , RF_SCALAR, MeasureLevel, carrierFrequencyVector[SITE_1][carrierIndex], LOOffset, RF_FILTER_BAND_PASS, 1e6, 6.99e6);
    
                                            RF.SetDigitizer(msrPin, sampleRate, numOfSamples, filterFreq,RF_HIGH_PRECISION,numUTPs,RF_AVERAGE_UTP, 1, false);
                                            if( TaskTrace )  cout<< "RF32 Cal AWG:Prepare the Measure" <<endl;
                                            RF.Prepare();
                                            TIME.Wait( AwgDelay );
                                            if( TaskTrace )  cout<< "RF32 Cal AWG:Start Measure" <<endl;
                                            RF.StartMeasure(msrPin);

                                            if( TaskTrace )  cout<< "RF.ReadFrequencyDomain( " << msrPin << ", RF_LOG_DBM, RF_DATA_RAW, " << dataArray1 << ", UTL_VOID);" <<endl;
                                            RF.ReadFrequencyDomain (msrPin, RF_LOG_DBM, RF_DATA_RAW, dataArray1, UTL_VOID); 
                                            
                                            if( TaskTrace )  cout<< "Carrier_Freq_Bin=" << Carrier_Freq_Bin <<endl;
                                            Ref_Carrier_Power = dataArray1[SITE_1][Carrier_Freq_Bin]; 
        
                                            if( TaskTrace )  cout<< "Ref_Carrier_Power " <<Ref_Carrier_Power<<endl;
                                            RF.ConnectAWG(srcPin,(RF_MODULATION_MODE)modulationmode);
                                            RF.EnableModulation(srcPin); 
                                            RF.Prepare();
        
                                            RF.SetAWGGain (srcPin, 0.5, DSP_ANALOG_GAIN, (RF_MODULATION_MODE)modulationmode);
                                            RF.SetAWGCommonModeOffset (srcPin,0.0, (RF_MODULATION_MODE)modulationmode);
    
                                            double y1,y2,xintercept,lineSlope,lineOffset;
                                            xintercept = 0.5;
                                            double step = 0.3;
                                            maxGain = 0.6;
                                            minGain = 0.4;
                                            //core diag code
                                            for( int n=0; n  < 1; n++ )
                                            {
                                                if( TaskTrace )  cout<< "RF32 Cal AWG:AWG Gain  " << maxGain <<endl;
                                                RF.SetAWGGain (srcPin, maxGain, DSP_ANALOG_GAIN, (RF_MODULATION_MODE)modulationmode);
    
                                                TIME.Wait(AwgDelay);
                                                RF.StartMeasure(msrPin);
                                                RF.ReadFrequencyDomain (msrPin, RF_LOG_DBM, RF_DATA_RAW, dataArray1, UTL_VOID);
                                                USB_Power = dataArray1[SITE_1][USB_Data_Bin];
                                                Carrier_Power = dataArray1[SITE_1][Carrier_Freq_Bin];
        
                                                y1 = Ref_Carrier_Power - (USB_Power+targetLevel);
                                                RF.SetAWGGain (srcPin, minGain, DSP_ANALOG_GAIN, (RF_MODULATION_MODE)modulationmode);
                                                TIME.Wait(AwgDelay);
                                                RF.StartMeasure(msrPin);
                                                RF.ReadFrequencyDomain (msrPin, RF_LOG_DBM, RF_DATA_RAW, dataArray1, UTL_VOID);
        
                                                USB_Power = dataArray1[SITE_1][USB_Data_Bin];
                                                Carrier_Power = dataArray1[SITE_1][Carrier_Freq_Bin];
                                                y2 = Ref_Carrier_Power- (USB_Power+targetLevel);
        
                                                if( TaskTrace )  cout<< "RF32 Cal AWG: Ref_Carrier_Power  " <<Ref_Carrier_Power << "  USB_Power " <<  USB_Power << "   targetLevel " << targetLevel<< endl;
                                                if( TaskTrace )  cout <<"RF32 Cal AWG: y1=" << y1 << "    Y2="<< y2<< "   X1=" << maxGain<< "    X2=" << minGain<< endl;
        
                                                //extrapolate and find x axis intercept
                                                if( using_sim )
                                                {
                                                    minGain = 0.45;
                                                    maxGain = 0.55;
                                                    xintercept = 0.5;
                                                }
												else
												{
                                                GetLineParameters (maxGain,y1,minGain,y2,&lineSlope,&lineOffset,&xintercept);
												}
                                                if( TaskTrace ) cout<<"Target "<< xintercept << "    maxGain "<< maxGain  << "   minGain " << minGain  << endl;
    
                                                RF.SetAWGGain (srcPin, xintercept, DSP_ANALOG_GAIN, (RF_MODULATION_MODE)modulationmode);
                                                TIME.Wait(AwgDelay);
                                                RF.StartMeasure(msrPin);
                                                RF.ReadFrequencyDomain (msrPin, RF_LOG_DBM, RF_DATA_RAW, dataArray1, UTL_VOID);
                                                USB_Power = dataArray1[SITE_1][USB_Data_Bin];
                                                Carrier_Power = dataArray1[SITE_1][Carrier_Freq_Bin];
    
                                                if( TaskTrace )  cout<<"USB Power - Ref_Carrier_Power = " << USB_Power - Ref_Carrier_Power <<endl;
    
                                                step  = step/2;
                                                minGain =xintercept - step;
                                                maxGain =xintercept + step;
    

                                                //keep gains within bounds
                                                if( maxGain > 0.6 )
                                                    maxGain = 0.6;
                                                if( minGain < 0.2 )
                                                    minGain = 0.2;
                                                if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                                            }//for n
        
                                            if( (RF_MODULATION_MODE)modulationmode == RF_MODULATION_I )
                                                I_GainMin = xintercept;
                                            else
                                                Q_GainMin = xintercept;
                                            
                                            //arrayI_GainMin[carrierIndex]=I_GainMin;
                                            //arrayQ_GainMin[carrierIndex]=Q_GainMin;
            
                                        }//end of Gain calc 
        
                                        if( TaskTrace ) cout<<"RF32 Cal AWG:RF32 Cal AWG:I_Gain "<< I_GainMin << "    Q_GainMin "<< Q_Gain << endl;
    
                                        //disable log to stdf file
                                        DcvDlogControl::SetStdfEnable(false);
                                        //Datalog IGain
                                        testID = AWG_I_Gain_BaseTestID + 100000* generatorOption +   10000*(awgFilterIndex+1) + unsigned(carrierFrequencyVector[SITE_1][carrierIndex]/1e6);
                                        GetTaskLimits ("AWG_Gain", limitTarget, limitLow, limitHigh, 0.5, 0.45, 0.55);
                                        IO.Print(  commentString, "AWG_I_Gain,Generator ID: %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
                                        DlogBool &= pDatalogger->DLog( testID,srcPin,  I_GainMin,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_VOLT,  commentString, numDigits );
                                        //Datalog IGain   
                                        testID = AWG_Q_Gain_BaseTestID + 100000* generatorOption +   10000*(awgFilterIndex+1) + int(carrierFrequencyVector[SITE_1][carrierIndex]/1e6);
                                        GetTaskLimits ("AWG_Gain", limitTarget, limitLow, limitHigh, 0.5, 0.45, 0.55);
                                        IO.Print(  commentString, "AWG_Q_Gain,Generator ID: %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
                                        DlogBool &= pDatalogger->DLog( int(testID),srcPin,  Q_GainMin,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_VOLT,  commentString, numDigits );
                                        //enable log to stdf file
                                        DcvDlogControl::SetStdfEnable(true);
    
    
    
    
                                        //Datalog IGain With wide limits
                                        testID = AWG_I_Gain_BaseTestID  +   10000*(awgFilterIndex+1) + unsigned(carrierFrequencyVector[SITE_1][carrierIndex]/1e6);
                                        GetTaskLimits ("AWG_Gain_STDF", limitTarget, limitLow, limitHigh, 0.5, 0.45, 0.55);
                                        IO.Print(  commentString, "AWG_I_Gain_STDF,Generator ID: %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
                                        DlogBool &= pDatalogger->DLog( testID,srcPin,  I_GainMin,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_VOLT,  commentString, numDigits );
                                        //Datalog IGain With wide limits
                                        testID = AWG_Q_Gain_BaseTestID +   10000*(awgFilterIndex+1) + int(carrierFrequencyVector[SITE_1][carrierIndex]/1e6);
                                        GetTaskLimits ("AWG_Gain_STDF", limitTarget, limitLow, limitHigh, 0.5, 0.45, 0.55);
                                        IO.Print(  commentString, "AWG_Q_Gain_STDF,Generator ID: %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
                                        DlogBool &= pDatalogger->DLog( int(testID),srcPin,  Q_GainMin,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_VOLT,  commentString, numDigits );
    
    
    
                                        //****************************************************************
                                        //***                           Offset                         ***
                                        //****************************************************************
                                        double bestOffset;
                                        int numiterations = 4; //6
                                        double minCarrier;
                                        double suppression/*, I_Suppression,Q_Suppression*/;
    
                                        RF.ConnectAWG(srcPin,RF_MODULATION_I_Q);
                                        RF.EnableModulation(srcPin); 

                                        RF.SetDigitizer(msrPin, sampleRate, numOfSamples, filterFreq,RF_HIGH_PRECISION,numUTPs,RF_AVERAGE_UTP, 1, false);
                                        RF.Prepare();
                                        TIME.Wait( DigitizerDelay );
                                        RF.StartAWG(srcPin,RF_MODULATION_I_Q); 
                                        RFDIAG.SetSource (srcPin, SourcePath, genLevel, (FloatM)carrierFrequencyVector[SITE_1][carrierIndex]);
                                        RFDIAG.SetMeasureUser(msrPin,measurePath  , RF_SCALAR, MeasureLevel, carrierFrequencyVector[SITE_1][carrierIndex], LOOffset, RF_FILTER_BAND_PASS, 1e6, 6.99e6);
                                        RF.SetAWGGain (srcPin, I_GainMin, DSP_ANALOG_GAIN, RF_MODULATION_I,RF_TONE_1);
                                        RF.SetAWGGain (srcPin, Q_GainMin, DSP_ANALOG_GAIN, RF_MODULATION_Q,RF_TONE_1);
                                        RF.SetAWGCommonModeOffset (srcPin,0.0, RF_MODULATION_Q);
    
                            
                                        double lineSlope1;
                                        double lineOffset1;
                                        double lineSlope2;
                                        double lineOffset2;
                                        double y[4];
                                        double xintercept;
                                        double offset[4]={-0.040,-0.030,0.030,0.040};
                                        I_OffsetMin =0;
                                        Q_OffsetMin=0;
    
    
                                        for( int modulationmode = (int)RF_MODULATION_I;modulationmode <= (int)RF_MODULATION_Q; modulationmode++ )
                                        {
                                            if( (RF_MODULATION_MODE)modulationmode == RF_MODULATION_Q )
                                                RF.SetAWGCommonModeOffset (srcPin,I_OffsetMin, RF_MODULATION_I,RF_TONE_1);

                                            double offset;
                                            double lastsuppression = 100;
                                            suppression=0;
                                            minOffset = -0.030;
                                            maxOffset =0.030;
                                            double stepSize = (maxOffset-minOffset)/4;;
                                            double targetSuppression = -60.0;                                        

                                            for( int iteration =0;iteration<6;iteration++ )
                                            {
                                                lastsuppression = 100;
                                                suppression=0;
                                                for( offset = minOffset; offset<=maxOffset; offset+= stepSize )
                                                {
                                                    RF.SetAWGCommonModeOffset (srcPin,offset, (RF_MODULATION_MODE)modulationmode,RF_TONE_1);
                                                    TIME.Wait(AwgDelay);
                                                    RF.StartMeasure(msrPin);
                                                    RF.ReadFrequencyDomain (msrPin, RF_LOG_DBM, RF_DATA_RAW, dataArray1, UTL_VOID);
                                                    Carrier_Power = dataArray1[SITE_1][Carrier_Freq_Bin];     
                                                    USB_Power = dataArray1[SITE_1][USB_Data_Bin];
                                                    suppression =Carrier_Power-USB_Power; 
                                                    
                                                    if( TaskTrace ) cout<<"Offset: "<<offset  << "\tsuppression: "<<suppression  <<"\tlastsuppression: "<< lastsuppression <<" "<<endl;
                                                    //exit whenit stops getting less or is better than targetSuppression
                                                    if( (suppression < lastsuppression) && (suppression >  targetSuppression) )
                                                    {
                                                         lastsuppression = suppression;
                                                         bestOffset = offset;
                                                    }
                                                       
                                                   /* else
                                                    {   
                                                        if( (offset>=maxOffset) || (suppression < targetSuppression) )
                                                            bestOffset = offset;           //last offset and the best 
                                                        else
                                                            bestOffset = offset-stepSize; //save the previous offset it was the best
                                                        offset = maxOffset;
                                                    }
                                                    */
                                                }
                                                minOffset = bestOffset - stepSize;
                                                maxOffset = bestOffset + stepSize;
                                                stepSize = (maxOffset-minOffset)/4;
    
                                                if( TaskTrace ) cout<<"minOffset: "<<minOffset  << "\tmaxOffset: "<<maxOffset  <<"\tstepSize: "<< stepSize <<" "<<endl;
                                            }
                                            if( (RF_MODULATION_MODE)modulationmode == RF_MODULATION_I )
                                            {
                                                I_OffsetMin = bestOffset;
                                                //I_Suppression = USB_Power-minCarrier;
                                            }
                                            else
                                            {
                                                Q_OffsetMin = bestOffset;
                                                //Q_Suppression = USB_Power-minCarrier;
                                            }                                
                                            if( TaskTrace ) cout<<"I_Offset "<< I_OffsetMin << "    Q_Offset "<< Q_OffsetMin << endl<<endl;
                                        }//end of for modulation mode
    
                                        //arrayI_OffsetMin[carrierIndex]=I_OffsetMin;
                                        //arrayQ_OffsetMin[carrierIndex]=Q_OffsetMin;
                                        //disable log to stdf file
                                        DcvDlogControl::SetStdfEnable(false);
    
                                        //datalog and save data
                                        //i offset
                                        testID = AWG_I_Offset_BaseTestID + 100000* generatorOption +   10000*(awgFilterIndex+1) + int(carrierFrequencyVector[SITE_1][carrierIndex]/1e6);
                                        GetTaskLimits ("AWG_Offset", limitTarget, limitLow, limitHigh, 0.0, -0.1, 0.1);
                                        IO.Print(  commentString, "AWG_I_Offset,Generator ID: %d, Carrier Freq: %.4eHz, AWG I Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
                                        DlogBool &= pDatalogger->DLog( int(testID),srcPin,  I_OffsetMin,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_VOLT,  commentString, numDigits );
        
                                        //q offset
                                        testID = AWG_Q_Offset_BaseTestID + 100000* generatorOption +   10000*(awgFilterIndex+1) + int(carrierFrequencyVector[SITE_1][carrierIndex]/1e6);
                                        GetTaskLimits ("AWG_Offset", limitTarget, limitLow, limitHigh,  0.0, -0.1, 0.1);
                                        IO.Print(  commentString, "AWG_Q_Offset,Generator ID: %d, Carrier Freq: %.4eHz, AWG I Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
                                        DlogBool &= pDatalogger->DLog( int(testID),srcPin,  Q_OffsetMin,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_VOLT,  commentString, numDigits );
                                        //enable log to stdf file
                                        DcvDlogControl::SetStdfEnable(true);
    
                                        testID = AWG_I_Offset_BaseTestID  +   10000*(awgFilterIndex+1) + int(carrierFrequencyVector[SITE_1][carrierIndex]/1e6);
                                        GetTaskLimits ("AWG_Offset_STDF", limitTarget, limitLow, limitHigh, 0.0, -0.1, 0.1);
                                        IO.Print(  commentString, "AWG_I_Offset_STDF,Generator ID: %d, Carrier Freq: %.4eHz, AWG I Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
                                        DlogBool &= pDatalogger->DLog( int(testID),srcPin,  I_OffsetMin,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_VOLT,  commentString, numDigits );
    
                                        //q offset
                                        testID = AWG_Q_Offset_BaseTestID  +   10000*(awgFilterIndex+1) + int(carrierFrequencyVector[SITE_1][carrierIndex]/1e6);
                                        GetTaskLimits ("AWG_Offset_STDF", limitTarget, limitLow, limitHigh,  0.0, -0.1, 0.1);
                                        IO.Print(  commentString, "AWG_Q_Offset_STDF,Generator ID: %d, Carrier Freq: %.4eHz, AWG I Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
                                        DlogBool &= pDatalogger->DLog( int(testID),srcPin,  Q_OffsetMin,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_VOLT,  commentString, numDigits );
 
                                        BoolM1D calFactorPassed(1);
                                        calFactorPassed[SITE_1] = true;
        
                                        //Set Cal Factors
                                        CalFactorArray[SITE_1][0][0] = I_GainMin;
                                        CalFactorArray[SITE_1][0][1] = Q_GainMin;
                                        CalFactorArray[SITE_1][0][2] = I_OffsetMin;
                                        CalFactorArray[SITE_1][0][3] = Q_OffsetMin;
        
                                        if( TaskTrace )   cout <<"Saved Calfactors    I Gain= "<< I_GainMin << "  Q Gain= "<<Q_GainMin   << "   I Offset= " << I_OffsetMin << "    Q Offset= " << Q_OffsetMin << endl;
                                        FloatM1D FrequencyM1D(1);
                                        FrequencyM1D[SITE_1] = carrierFrequencyVector[SITE_1][carrierIndex];
                                        pRF32CalObj->Set(RF32_AWG_MODULATION,srcPin ,generatorID, (RF_AWG_FILTER)awgFilterIndex ,FrequencyM1D,CalFactorArray);
        
        
                                        //****************************************************************
                                        //***                          I and Q Quadature               ***
                                        //****************************************************************
                                        //plotIndex=0;

                                        RF.Prepare();
                                        RF.StartAWG(srcPin,RF_MODULATION_I_Q);
                                        RFDIAG.SetSource (srcPin, SourcePath, genLevel, (FloatM)carrierFrequencyVector[SITE_1][carrierIndex]);
                                        RF.EnableModulation(srcPin); 
                                        
                                        RF.SetAWGGain (srcPin, Q_GainMin, DSP_ANALOG_GAIN, RF_MODULATION_Q);
                                        RF.SetAWGGain (srcPin, I_GainMin, DSP_ANALOG_GAIN, RF_MODULATION_I);
        
                                        RF.SetAWGCommonModeOffset (srcPin,Q_OffsetMin, RF_MODULATION_Q);
                                        RF.SetAWGCommonModeOffset (srcPin,I_OffsetMin, RF_MODULATION_I);
                                        TIME.Wait( AwgDelay );
                                        RF.StartMeasure(msrPin);
                                        RF.ReadFrequencyDomain (msrPin, RF_LOG_DBM, RF_DATA_RAW, dataArray1, UTL_VOID);
        
                                        Carrier_Power = dataArray1[SITE_1][Carrier_Freq_Bin]; 
                                        USB_Power = dataArray1[SITE_1][USB_Data_Bin];
                                        LSB_Power = dataArray1[SITE_1][LSB_Data_Bin];
        
                                        if( TaskTrace ) cout<< "\tCarrier : " << Carrier_Power << "\t USB : " << USB_Power << "\t LSB: " << LSB_Power <<endl;
        
                                        plotsize = int(numOfSamples/2)-1;
                                        for( int n = 0; n < plotsize; n++ )
                                        {
                                            plotData[n] = dataArray1[SITE_1][n];
                                        }
        
                                        //datalog and save data
                                        testID = CarrierSuppression_BaseTestID + 100000 +   10000*(awgFilterIndex+1) + int(carrierFrequencyVector[SITE_1][carrierIndex]/1e6);
                                        GetTaskLimits ("AWG_Carrier_Suppression", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                                        IO.Print(  commentString, "AWG_Carrier_Suppression,Generator ID: %d, Carrier Freq: %.4eHz, AWG I Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
        
                                        FloatS Carrier_Suppression = Carrier_Power - Ref_Carrier_Power;
                                        if( using_sim ) Carrier_Suppression = limitTarget;
    
                                        //disable log to stdf file
                                        DcvDlogControl::SetStdfEnable(false);
                                        DlogBool &= pDatalogger->DLog( testID, srcPin,  Carrier_Suppression,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits );
                                        //Enable Log to stdf file.
                                        DcvDlogControl::SetStdfEnable(true);
    
                                        FloatS CarrierSuppressionLinear20 = pow(10,(Carrier_Suppression/20));
                                        FloatS CarrierSuppressionLinear10 = pow(10,(Carrier_Suppression/10));   
                                      
                                        //linear ratio 10Log
                                        FloatS limitHigh10 = pow(10,(limitHigh/10));
                                        FloatS limitLow10 = - limitHigh10;
                                        FloatS limitTarget10 =0;
                                        IO.Print(  commentString, "AWG_Carrier_Suppression_ZeroBasedLinear10Log,Generator ID: %d, Carrier Freq: %.4eHz, AWG I Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
                                        testID = CarrierSuppression_BaseTestID + 400000 +   10000*(awgFilterIndex+1) + int(carrierFrequencyVector[SITE_1][carrierIndex]/1e6);
                                        DlogBool &= pDatalogger->DLog( testID, srcPin,  CarrierSuppressionLinear10,  limitTarget10,  limitLow10,  limitHigh10, DLOG_SCALE_NANO,  DLOG_UNIT_NONE,  commentString, 8 );
    
                                        pDatalogger->DLogTestMessage( 0, "\n" );
                                        //Plot the Result
                                        if( bAWGCAL_PlotEnable )
                                        {
                                            IO.Print(  commentString, "AWG_IQ_Modulation,Generator ID: %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
                                            PlotFreqDomainData( plotData,plotsize-1,"AWG_IQ_Modulation",commentString);
                                        }
                                    }//if valid moulation index

                                    saveIndex++; 

                                    // Check for reset until generic datalogger or system throws an exception
                                    if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();

                                } //for modulation Index
                            }//For Carrier Index   
                        }//For AWG Filter
    
                        RF.StopAWG (srcPin, RF_MODULATION_I_Q);
                        RF.DisableModulation(srcPin); 
                        RF.DisconnectAWG(srcPin);
                        RFDIAG.SetSource (srcPin, SourcePath, minGeneratorLevel, offGeneratorFrequency);
    
                    }//if valid generator option
            } // if RFDIAG.GetSetupResolved()
        } // for generatorOption
    }//for brick

} // RF32_AwgCalibration()


UDSTASK_CLASS(RF32CalModulationAwg)


//=================================Calculate Bin===================================================
int RF32CalModulationAwg::CalculateBin(int    N,       // (in)    number of samples
                                          double Fs,      // (in)    sampling frequency
                                          double *Ftone)  // (inout) desired tone frequency
{
    double Mtemp     = 0.0;
    double M_local   = 0.0;
    int    M         = 0;   // (out)   bin number
    int    NyqRegion = 1;   //  0< Region1 <F2/2 ,  Fs/2<Region2<1Fs;
                            // Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs;
                            //2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
                            //3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs;
    M_local =  (*Ftone *(double)(N))/Fs;         // calculate fractional M: 
    M  =  (int)(M_local + 0.5);                  // round to get an integer value for M:
    Mtemp = M;

    *Ftone = ((double) (M)) * Fs / ((double) N); // calculate actual bin tone 
    while( Mtemp > (N/2) )
    {
        Mtemp = N - Mtemp;
        NyqRegion = NyqRegion + 1;
        if( Mtemp<0 )
        {
            Mtemp = (Mtemp * (-1));
        }
    }           
    M = (int)Mtemp;
    return M;
}// RF32CheckAwgToGenerator::CalculateBin()


//calculate where the x axis interept is where the 
void RF32CalModulationAwg::GetLineParameters (double x1,double y1,double x2,double y2,double *slope,double *offset,double *xintercept)
{
        *slope = (y1-y2)/(x1-x2);
        *offset = y1-*slope*x1;
        *xintercept = -*offset/ *slope;
}

/*********************************************************************************/
/***************             Plot data from Struct_SaveData       ****************/
/*********************************************************************************/
void RF32CalModulationAwg::PlotFreqDomainData (const double PlotDataArray[],unsigned int arraySize,StringS filename ,StringS commentString)
{
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::PlotFreqDomainData()" << endl;

    const unsigned int MaxSize = 1000000;
    FloatS1D PlotData(MaxSize);
    
    if( arraySize > MaxSize )
        arraySize = MaxSize;

    PlotData.Resize(arraySize);
    for( int n =0;n<arraySize-1;n++ )
    {
        PlotData[n]= PlotDataArray[n];
    }
    BoolS Persist_Mode = true;
    GNUPlotSV  freqResponsePlot(filename, commentString);
    freqResponsePlot.SetBinaryDataFileMode(false);
    freqResponsePlot.SetPersist(Persist_Mode);
    freqResponsePlot.SetXLabel("Freq (MHz)");
    freqResponsePlot.PlotYSeries(0,PlotData);
    freqResponsePlot.Close();
} // PlotFreqDomainData
