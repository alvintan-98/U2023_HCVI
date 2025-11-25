// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyNoiseReceive.cpp
// Description: RF32 DCV source file
// 

#include "RF32VerifyNoiseReceive.h"


using namespace DCV;
using namespace std;


void RF32VerifyNoiseReceive::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter ("SELECT_PORT","Select Port. 0 = all ports" ,IntS(0));
    AddCharParameter ("DSA_Level","0.0 = No Gain Change" ,FloatS(receiveDSAValue[SITE_1][0]));
    AddCharParameter ("NOISE_VERIFY_PLOT","Plot Noise Verify" ,bNOISE_VERIFY_PLOT);
 }  

void RF32VerifyNoiseReceive::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32VerifyNoiseReceive::DCVTaskExecute()        // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    if( DCVTrace )  cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // task start time
    StartTaskTimeTrace();



    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time

    if( TaskTrace )  cout <<"Turning External Source Off"<< endl;
    RF.SetAutoCalLoadBoardExternalSourceOff();

    FloatS noiseTime1,noiseTime2,noiseTime3,noiseTime4,noiseTime5;

    RF.Initialize();
    // Use generic datalogger
	StringS rfTitle = "RF32VerifyNoiseSource";
	pDatalogger->DLogTestTitle( rfTitle );
	pDatalogger->useRegistry(localRegistry);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
    RF32Verify_NoiseSourceReceive();
    ResetAll();
    if(TimeTrace) noiseTime3=TIME.GetTimer();

    if(TimeTrace)
    {
        cout <<"Task Times: RF32Verify_NoiseSourceReceive1(); : " << noiseTime3- noiseTime2 << endl;
    }
    // mark task end time
    EndTaskTimeTrace();

   
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32VerifyNoiseReceive::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
    RF.SetAutoCalLoadBoardExternalSourceOff();

    // restore cal mode
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );
}


void RF32VerifyNoiseReceive::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    //TODO fix this when opvars go away
    bNOISE_VERIFY_PLOT = false;
    GetCharParameter("NOISE_VERIFY_PLOT",bNOISE_VERIFY_PLOT);
    StringS OpvarString = "NOISE_VERIFY_PLOT";
    if( UseOpToolOpVars ) bNOISE_VERIFY_PLOT = GetBoolOpVar (OpvarString);
    if( TaskTrace || bNOISE_VERIFY_PLOT!=false)    cout <<"NOISE_VERIFY_PLOT ="<<  bNOISE_VERIFY_PLOT  << endl;

    selectedPort = 0;
    OpvarString = "SELECT_PORT";
    if( !GetCharParameter("SELECT_PORT",selectedPort) ) if( DCVTrace ) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( TaskTrace || selectedPort!=0)    cout <<"selectedPort ="<<  selectedPort  << endl;

    receiveDSAValueParam = receiveDSAValue[SITE_1][0];
    OpvarString = "DSA_Level";
    if( !GetCharParameter("DSA_Level",receiveDSAValueParam) ) if( DCVTrace ) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( TaskTrace || receiveDSAValueParam!=0.0)    cout <<"receiveDSAValueParam ="<<  receiveDSAValueParam  << endl;

    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}



void RF32VerifyNoiseReceive::RF32Verify_NoiseSourceReceive()
{

	double measureLevel=-64.0;	//db //used to set recieve path to highest gain level
    FloatS limitTarget, limitLow, limitHigh;
    StringS PlotTitle;

	PinM pinMsr,pinSrc;
    PinML  digPin;

    receiveDSAValue[SITE_1][0] = receiveDSAValueParam; //How Much NFsys should change by

    FloatS insertionLossGenLevelS=-70.0;
	FloatM1D GenFrequencyArray(8000);
    int genFrequencyArraySize;
	FloatM2D simData(1,13); // same dimensions as LB_CalFactors
	simData = 0.0;

    UnsignedS digitizerIndex =1;
	UnsignedS testID;
	UnsignedS baseTestId = 0;
	UnsignedS numDigits=4;
    UnsignedS numaverages = 16;
	
    FloatM2D LB_CalFactors(1,13);
    FloatM2D MeasureCalfactors(1,4);
    MeasureCalfactors =1.0;
    FloatM2D SourceCalfactors(1,3);
    SourceCalfactors = 1.0;

    FloatM1D arrayDigData1(NoiseNumsamples); //used for Noise
    FloatM1D digSimData;
    FloatS   noisePower;
    UnsignedS oldNumAverages;

	struct_VerifySourceDutGaindB.name ="RF32_VerifySourceDutGaindB";      
	struct_VerifySourceDutGaindB.fileName = "/tmp/RF32_VerifySourceDutGaindBB.csv";
	struct_VerifySourceDutGaindB.X_DataLabel = "Frequency";
	struct_VerifySourceDutGaindB.X_Data_Size =0;
	struct_VerifySourceDutGaindB.Y_Data_Size =0;
	struct_VerifySourceDutGaindB.BaseTestId =baseTestId+30000;

	struct_verifySourceNoiseCold.name ="struct_verifySourceNoiseCold";                 
	struct_verifySourceNoiseCold.fileName = "/tmp/struct_verifySourceNoiseCold.csv";
	struct_verifySourceNoiseCold.X_DataLabel = "Frequency";
	struct_verifySourceNoiseCold.X_Data_Size =0;
	struct_verifySourceNoiseCold.Y_Data_Size =0;
	struct_verifySourceNoiseCold.BaseTestId =0;

	struct_verifySourceNoiseHot.name ="struct_verifySourceNoiseHot";                 
	struct_verifySourceNoiseHot.fileName = "/tmp/struct_verifySourceNoiseHot.csv";
	struct_verifySourceNoiseHot.X_DataLabel = "Frequency";
	struct_verifySourceNoiseHot.X_Data_Size =0;
	struct_verifySourceNoiseHot.Y_Data_Size =0;
	struct_verifySourceNoiseHot.BaseTestId =0;


    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
    {
        if( TaskTrace ) cout << "OpenAutoCalLoadBoard" << endl;
        AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
        if( TaskTrace ) cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
        throw TaskIncompleteException( "Auto Cal Loadboard Not Open" );

    // proceed if the AutoCalLoadBord and CalObject are OK, otherwise skip the rest of the task.
    if( AutoCalLbStatus==RF_AUTOCAL_OK ) // TODO: resolve calConfigStatus with Katie!!!  && calConfigStatus==true,  currently it is false when ResumeCal is not capable.) 
    {
        PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_NOISE, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);
		for(PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin() ; PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end() ; ++PortFrequencyStructurelistIterator)
		{   
            pinSrc = (*PortFrequencyStructurelistIterator).Ports[0];
            pinMsr = (*PortFrequencyStructurelistIterator).PairedPort[0];
            IntS msrPortNum=IntS(GetChanFromPinM(pinMsr));
            if( selectedPort!=0  && (msrPortNum != selectedPort)) continue;

            UnsignedS maxdigitizerchannels = RFDIAG.GetNumDIGs();
            for(digitizerIndex =1; digitizerIndex <= maxdigitizerchannels;++digitizerIndex)
			{
                RF.DefineSetup ("NoiseSetup", pinSrc,RF_SOURCE_NOISE);
                RFDIAG.DefineSetup("NoiseSetup", pinMsr, RF_MEASURE, RF_DEFAULT_MODE, digitizerIndex);
                RFDIAG.ResolveSetup("NoiseSetup");
    
                if( TaskTrace ) cout <<"Pin Source "<<pinSrc <<"\tPin Meassure "<< pinMsr <<endl;
                genFrequencyArraySize = (*PortFrequencyStructurelistIterator).FrequencyList.GetSize();
                GenFrequencyArray=(*PortFrequencyStructurelistIterator).FrequencyList;
        
                if( TaskTrace ) cout<< "RF323 Verify Noise Source:Using Focused Frequency File :" <<  GenFrequencyArray<<endl;
    
                FloatS1D array_pinSrc_pinMsr_LB_S21Abs(genFrequencyArraySize);
                FloatS1D array_pinSrc_pinMsr_LB_S21Abs_Loss(genFrequencyArraySize);
              
                FloatS1D arraySource_nsENR(genFrequencyArraySize);
                FloatS1D arraySource_nsENRdB(genFrequencyArraySize);
                FloatS1D arrayFsysdBCal(genFrequencyArraySize);
                FloatS1D arrayFsysCal(genFrequencyArraySize);
                FloatS1D arraySourceNoiseCold(genFrequencyArraySize);
                FloatS1D array_kBG(genFrequencyArraySize);
                FloatS1D arraySourceNoiseHot(genFrequencyArraySize);

                FloatS1D arrayFsys(genFrequencyArraySize);

                FloatS1D arrayDUTGainAdjusted(genFrequencyArraySize);
                FloatS1D arrayCalDSAValue(genFrequencyArraySize);
                FloatS1D arraySOURCE_NOISE_ENRrx_TC_over_T0(genFrequencyArraySize);
                if( RFDIAG.GetSetupResolved() )		//if valid Setup
    			{

RF_BRICK sourceBrick;    
RF_MODULE SourceModule;

                    

GetBrickAndModule( pinMsr, sourceBrick, SourceModule );



                     //only connect here the first time. Other connections made at end of loop to save time
                    RF.ConnectAutoCalLoadBoard (pinMsr,pinSrc, RF_AUTOCAL_THRU); //takes the most time start it first
                    if( TaskTrace ) cout << endl << "RF323 Verify Noise Source: Setup Resolved, Src Pin= "<<pinSrc <<"\tMsr Pin=" <<pinMsr<< "\tDigitizer ="<< RFDIAG.GetDIGPins(pinMsr)<< endl;


                    RF.SetDigitizer (pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numaverages, true);
                    RF.Prepare();
                    TIME.Wait(ALBConnectDelay);
                    
                    digPin =  RFDIAG.GetDIGPins(pinMsr);
                    struct_VerifySourceDutGaindB.X_Data_Size=0;
                    RF.SetSourceNoise (pinSrc,10e6);
                    RF.SetNoiseSource (pinSrc,RF_NOISE_OFF);
                    //------------------------------------------------------------------------------------------
                    //-------------------                      Read calfactors                  ---------------
                    //------------------------------------------------------------------------------------------
    
                    for(int GenFrequencyIndex = 0 ; GenFrequencyIndex < genFrequencyArraySize ; GenFrequencyIndex++ )
                    {   
                        if(GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9) continue;
                        FloatM1D testFrequency(1);
                        testFrequency[SITE_1][0] = GenFrequencyArray[SITE_1][GenFrequencyIndex];
                        //Read Load Board Cal Factors
                        RF.ReadAutoCalLoadBoardFactors (pinSrc,pinMsr,RF_AUTOCAL_THRU,testFrequency, LB_CalFactors, simData);
                        if( TaskTrace ) cout << "RF323 Verify Noise Source: LB Cal Factors" <<  LB_CalFactors << endl;

                        array_pinSrc_pinMsr_LB_S21Abs[GenFrequencyIndex ] = pow(LB_CalFactors[SITE_1][0][2],2) + pow(LB_CalFactors[SITE_1][0][3],2); 
                        array_pinSrc_pinMsr_LB_S21Abs_Loss[GenFrequencyIndex ] =1/array_pinSrc_pinMsr_LB_S21Abs[GenFrequencyIndex ];


                        if( TaskTrace ) cout << "RF323 Verify Noise Source: Source to measure LB  Loss :" << array_pinSrc_pinMsr_LB_S21Abs_Loss[GenFrequencyIndex ] << "\tFrequency :"<< GenFrequencyArray[SITE_1][GenFrequencyIndex] <<   endl;                    



						if( !using_sim )
						{
                        MeasureCalfactors = pRF32CalObj->Get(RF32_NOISE_MEASURE, pinMsr,digPin,testFrequency);
						}

                        arrayFsysdBCal[GenFrequencyIndex ] = MeasureCalfactors[SITE_1][0][3];
                        if( TaskTrace ) cout << "RF323 Verify Noise Source: FsysdBCal Measure Cal Factor: FsysdBCal " <<  arrayFsysdBCal[GenFrequencyIndex ] << endl;

                        arrayFsysCal[GenFrequencyIndex ] =  pow(10.0, arrayFsysdBCal[GenFrequencyIndex ] / 10.0);
                        array_kBG[GenFrequencyIndex ] = MeasureCalfactors[SITE_1][0][1];
                        if( TaskTrace ) cout << "RF323 Verify Noise Source: Gain BandWidth:  " <<  array_kBG[GenFrequencyIndex ] << endl;

						if( !using_sim )
						{
                        SourceCalfactors = pRF32CalObj->Get(RF32_NOISE_SOURCE, pinSrc,testFrequency);
						}

                        arraySource_nsENRdB[GenFrequencyIndex] = SourceCalfactors[SITE_1][0][0];
                        arraySource_nsENR[GenFrequencyIndex] = pow(10,arraySource_nsENRdB[GenFrequencyIndex]/10.0);
                        arrayCalDSAValue[GenFrequencyIndex] =SourceCalfactors[SITE_1][0][1];
                        arraySOURCE_NOISE_ENRrx_TC_over_T0[GenFrequencyIndex] = SourceCalfactors[SITE_1][0][2];
        
                        if( TaskTrace ) cout << "RF323 Verify Noise Source:Source Cal Factors. ENRdB :" << arraySource_nsENRdB[GenFrequencyIndex] << "\tTc/T0: " << arraySOURCE_NOISE_ENRrx_TC_over_T0[GenFrequencyIndex] <<"\tCal DSA Value: " <<arrayCalDSAValue[GenFrequencyIndex]  <<  endl;                    
    
                        if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                    }//end of for loop get cal factors and peocess insertion loss data
    
                    //------------------------------------------------------------------------------------------
                    //------------------------------   Cold Measurement  ---------------------------------------
                    //------------------------------------------------------------------------------------------
                    FloatS tempPower;
                    numaverages = Get_numaverages (10e6);
                    oldNumAverages = numaverages;
                    RF.SetDigitizer (pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numaverages, true);
                    TIME.Wait(DigitizerDelay);
                    RFDIAG.ConnectTrigger(pinMsr);
                    RF.Prepare();
                    TIME.Wait(DigitizerDelay);
    






                    for(int GenFrequencyIndex = 0 ; GenFrequencyIndex < genFrequencyArraySize ; GenFrequencyIndex++ )
                    {   
                        if(GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9) continue;
                      //  RF.Initialize(RF_INITIALIZE_PARTIAL);
                        numaverages=Get_numaverages (GenFrequencyArray[SITE_1][GenFrequencyIndex]);
    
                        if (numaverages != oldNumAverages)
                        {
                            RF.SetDigitizer (pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numaverages, true);
                            RF.Prepare();
                            TIME.Wait(DigitizerDelay);
                            oldNumAverages =  numaverages;
                        }
    
                        FloatM1D arrayDigData3,digSimData; //Used for Noise
                        digSimData.Resize(numaverages*NoiseNumsamples);
    
                        if(TaskTrace) cout << "RF323 Verify Noise Source: Cold Measurement. Frequency :" <<GenFrequencyArray[SITE_1][GenFrequencyIndex]<<endl;;
                        RFDIAG.SetMeasureUser(pinMsr,RF_RCV_PATH_1 ,RF_SCALAR, measureLevel, GenFrequencyArray[SITE_1][GenFrequencyIndex], NoiseLOoffset, NoiseFilterType, NoiseFiltervalue, NoiseDiplexerValue);
                        FloatM1D dsaCalValue(1);
                        dsaCalValue[SITE_1][0] = arrayCalDSAValue[GenFrequencyIndex];

                        
                        RFDIAG.SetPortOutputDSA (pinMsr,receiveDSAValue);                   //set receive DSA to Test Value
                        TIME.Wait(SourceDelay);
                        RF.Terminate(pinSrc); //from ALs algorithm in cal
                        FloatM1D calDSAAtten(1); 
                        calDSAAtten[SITE_1][0] = arrayCalDSAValue[GenFrequencyIndex];
                        RFDIAG.SetPortOutputDSA (pinSrc,calDSAAtten);


                    if( GenFrequencyArray[SITE_1][GenFrequencyIndex] < 3e9) 
                    {
                        /*
                        if( GenFrequencyArray[SITE_1][GenFrequencyIndex] < 3.4e9) 
                            LOLowFrequencyAmp = true;
                        else
                             LOLowFrequencyAmp = false;

                        RFDIAG.SetPortRcvRF(sourceBrick, SourceModule, NoiseGain1, RF_PORT_DISCRIMINATOR_BYPASS, NoiseGain2,  false, LOLowFrequencyAmp);
                        */

                        NoiseIFdsaValue = 20;
                    }
                    else 
                        NoiseIFdsaValue = 8;

                    
                    RFDIAG.SetPortRcvIF(sourceBrick,  SourceModule, RF_PORT_DIPLEXER_7MHZ,NoiseIFdsaValue, RF_PORT_FILTER_LP_25MHZ);
                    RF.StartMeasure(pinMsr);
                       TIME.Wait(FilterDelay);
                        for (int n = 0; n< numaverages;n++)
                        {
                            RFDIAG.GenerateTrigger(pinMsr);
                            ForceTrigger(pinMsr);   //Force the trigger to happen now by reading a test registerin the DigHsb
                            TIME.Wait(NoiseMeasureTime);
                        }

                        if( RFDumpTrace)
                        {
                            cout << "Cold Noise" <<endl;
                            for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)     
                                RFDIAG.Dump( brickNum);
                        }

                        FloatM1D noiseArray(NoiseNumsamples*numaverages);
                        RF.ReadTimeDomain (pinMsr, RF_DATA_RAW, noiseArray, digSimData);

                        FloatS1D noiseArray1(NoiseNumsamples * numaverages);
                        noiseArray1 = noiseArray[SITE_1];

                        PlotTitle = pinSrc.GetName() + "_ENR_Hot_Noise_" + FloatS(GenFrequencyArray[SITE_1][GenFrequencyIndex] / 1.0e6).GetText() + "MHz_" + digPin.GetName();
                        FloatS1D ENRHotArraySpursRemoved(0);
                        FloatM NoisePower;
                        NoisePower = RFDIAG.PowerAverage(noiseArray1, numaverages); 
                        noisePower = NoisePower[SITE_1];

                        arraySourceNoiseCold[GenFrequencyIndex] =noisePower;                        
                        if( TaskTrace ) cout << "RF323 Verify Noise Receive:Noise Cold " << GenFrequencyArray[SITE_1][GenFrequencyIndex]<<"\tNoise Cold:"<< noisePower << endl;
                        
                        if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                    }//end of for frequency Clod Measurement
    
                    DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);
                    //------------------------------------------------------------------------------------------
                    //------------------------------   Hot Measurement  ---------------------------------------
                    //------------------------------------------------------------------------------------------
                    RF.SetSourceNoise (pinSrc, 10e6);
                    RF.SetNoiseSource (pinSrc,RF_NOISE_ON);

    
                    numaverages = Get_numaverages (10e6);
                    oldNumAverages = numaverages;

                    RF.SetDigitizer (pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numaverages, true);
                    TIME.Wait(DigitizerDelay);
                    RFDIAG.ConnectTrigger(pinMsr);
                    RF.Prepare();

                    TIME.Wait(DigitizerDelay);
                    for(int GenFrequencyIndex = 0 ; GenFrequencyIndex < genFrequencyArraySize ; GenFrequencyIndex++ )
                    {   
                        if(GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9) continue;
                        numaverages=Get_numaverages (GenFrequencyArray[SITE_1][GenFrequencyIndex]);
    
                        if (numaverages != oldNumAverages)
                        {

                            RF.SetDigitizer (pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numaverages, true);
                            RF.Prepare();
                            TIME.Wait(DigitizerDelay);
                            oldNumAverages =  numaverages;
                        }
                        FloatM1D arrayDigData3,digSimData; //Used for Noise
                        arrayDigData3.Resize(numaverages*NoiseNumsamples);
                        digSimData.Resize(numaverages*NoiseNumsamples);
    
                        if(TaskTrace) cout << "RF323 Verify Noise Source: Hot Measurement. Frequency :" <<GenFrequencyArray[SITE_1][GenFrequencyIndex];
                            
                        RFDIAG.SetMeasureUser(pinMsr,RF_RCV_PATH_1 ,RF_SCALAR, measureLevel, GenFrequencyArray[SITE_1][GenFrequencyIndex], NoiseLOoffset, NoiseFilterType, NoiseFiltervalue, NoiseDiplexerValue);
                        FloatM1D dsaCalValue(1);
                        dsaCalValue[SITE_1][0] = arrayCalDSAValue[GenFrequencyIndex];
                        RFDIAG.SetPortOutputDSA (pinSrc,dsaCalValue);
                        RFDIAG.SetPortOutputDSA (pinMsr,receiveDSAValue);                   //set receive DSA to Test Value
                        TIME.Wait(SourceDelay);

                        if( GenFrequencyArray[SITE_1][GenFrequencyIndex] < 3e9) 
                        {
                            NoiseIFdsaValue = 20;
                        }
                        else 
                            NoiseIFdsaValue = 8;
    
                        RFDIAG.SetPortRcvIF(sourceBrick,  SourceModule, RF_PORT_DIPLEXER_7MHZ,NoiseIFdsaValue, RF_PORT_FILTER_LP_25MHZ);
                        RF.StartMeasure(pinMsr);
                        TIME.Wait(FilterDelay);
                        for (int n = 0; n< numaverages;n++)
                        {
                            RFDIAG.GenerateTrigger(pinMsr);
                            ForceTrigger(pinMsr);   //Force the trigger to happen now by reading a test registerin the DigHsb
                            TIME.Wait(NoiseMeasureTime);
                        }
    
                         if( RFDumpTrace)
                         {
                            cout << "Hot Noise" <<endl;
                            for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)     
                                RFDIAG.Dump( brickNum);
                         }
    
                        FloatM1D noiseArray(NoiseNumsamples*numaverages);
                        RF.ReadTimeDomain (pinMsr, RF_DATA_RAW, noiseArray, digSimData); 
                        noisePower=0;
                        PlotTitle = pinSrc.GetName() + "_ENR_Hot_Noise_" + FloatS(GenFrequencyArray[SITE_1][GenFrequencyIndex] / 1.0e6).GetText() + "MHz_" + digPin.GetName();
                        FloatS1D ENRHotArraySpursRemoved(0);
                        FloatM NoisePower;
                        NoisePower = RFDIAG.PowerAverage(noiseArray, numaverages);
                        noisePower = NoisePower[SITE_1];


                        if( TaskTrace ) cout << "RF323 Verify Noise Receive: Frequency " << GenFrequencyArray[SITE_1][GenFrequencyIndex]<<"\tNoise Hot: "<< noisePower << endl;
                        arraySourceNoiseHot[GenFrequencyIndex] = noisePower;



                        if(bNOISE_VERIFY_PLOT == true)
                        {
                            StringS tempString;
                            IO.Print(tempString,"Measure pin %s, Digitizer Pin %s ,Frequency %0.2eHz ", pinMsr.GetName(),digPin.GetName(),FloatS(GenFrequencyArray[SITE_1][GenFrequencyIndex]));
                            struct_verifySourceNoiseHot.Y_DataLabels[struct_verifySourceNoiseHot.Y_Data_Size] = tempString;
                            struct_verifySourceNoiseHot.Y_Data_Size=1;
                        }
    
                        if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                    }//end of for frequency Hot Measurement
    
                    DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);
                    RF.SetNoiseSource (pinSrc,RF_NOISE_OFF);
                    //Connect here for next loop to save time 
    


                    //------------------------------------------------------------------------------------------
                    //------------------------------   Process Data and Datalog       --------------------------
                    //------------------------------------------------------------------------------------------
                    for(int GenFrequencyIndex = 0 ; GenFrequencyIndex < genFrequencyArraySize ; GenFrequencyIndex++ )
                    {  
                        if(GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9) continue;
                                             FloatM1D testFrequency;
                        testFrequency = GenFrequencyArray[GenFrequencyIndex];
                        if( TaskTrace ) cout<<"RF323 Verify Noise Source: Source Noise Source on " << arraySourceNoiseHot[GenFrequencyIndex] <<  "\tSource Noise Source off "<< arraySourceNoiseCold[GenFrequencyIndex] <<"\tYport: "  << arraySourceNoiseHot[GenFrequencyIndex]/arraySourceNoiseCold[GenFrequencyIndex]<< endl;
                        //prevent divide by 0 and Log10(<=0) errors
                        if(arraySourceNoiseCold[GenFrequencyIndex] <= 0.0)
                            arraySourceNoiseCold[GenFrequencyIndex] = 1e-9;
    
                        arraySource_nsENRdB[GenFrequencyIndex] = 10*log10f( arraySource_nsENR[GenFrequencyIndex] + 1.0e-21 );
    
                        if (arraySOURCE_NOISE_ENRrx_TC_over_T0[GenFrequencyIndex] < 1)
                            arraySOURCE_NOISE_ENRrx_TC_over_T0[GenFrequencyIndex] = 1;
    
   
                        FloatS Nh_Nc  = 290.0 * array_kBG[GenFrequencyIndex ]  * arraySource_nsENR[GenFrequencyIndex] ;    // This is the hypothetical Nh-Nc term for the calibration measurement,  this is required for the DUT gain calculation
                        if( TaskTrace ) cout <<"RF323 Verify Noise Source: Nh_Nc : "<< Nh_Nc << endl;
    
                        if (Nh_Nc==0)
                            Nh_Nc = 1.0e-21;

                        FloatS dut_gain   =  (arraySourceNoiseHot[GenFrequencyIndex] - arraySourceNoiseCold[GenFrequencyIndex]) /Nh_Nc;
    
                        //remove LoadBoard Loss
                        dut_gain = dut_gain * array_pinSrc_pinMsr_LB_S21Abs_Loss[GenFrequencyIndex ];
                        if( TaskTrace ) cout <<"RF323 Verify Noise Source: Dut Gain : "<< dut_gain << endl;
    
                        FloatS dut_gain_dB = log10(dut_gain) * 10.0;
                        if( TaskTrace ) cout <<"RF323 Verify Noise Source: Dut Gain dB : "<< dut_gain_dB << endl;
    
    					// calculate noise factor
    					double ytotal = arraySourceNoiseHot[GenFrequencyIndex] /arraySourceNoiseCold[GenFrequencyIndex];
                        if( TaskTrace ) cout <<"RF323 Verify Noise Source: ytotal : "<< ytotal << endl;
    
                        double ftotal =  arraySource_nsENR[GenFrequencyIndex]/ (ytotal - 1.0);
                        if( TaskTrace ) cout <<"RF323 Verify Noise Source: ftotal : "<< ftotal << endl;
    
    
    					double fsys_1 = arrayFsysCal[GenFrequencyIndex ] - 1.0;
    					FloatS factor = ftotal -  ( fsys_1 / dut_gain );
                        if( TaskTrace ) cout <<"RF323 Verify Noise Source: factor : "<< factor << endl;
                        arrayFsys[GenFrequencyIndex] = factor;
    

    
    
                        arrayDUTGainAdjusted[GenFrequencyIndex] = dut_gain_dB;
    
                        //DataLog and Save Data
                        FloatS testFrequencyS = GenFrequencyArray[SITE_1][GenFrequencyIndex];

                        StringS commentString,nameString;
                        nameString = struct_VerifySourceDutGaindB.name;
                        testID  = struct_VerifySourceDutGaindB.BaseTestId  + int(GenFrequencyArray[SITE_1][GenFrequencyIndex]/1e6);
                        GetTaskLimits ("RF32_VerifyFsysdB", limitTarget, limitLow, limitHigh, 0.0, -0.5, 0.5);

                        StringS digInfoString;
                        GetDigitizerInfoString(pinMsr, digInfoString);
                        BoolS tempDlogBool;
                        tempDlogBool = DlogBool;
                        IO.Print( commentString,  "\t%s,Source: %s, Measure: %s,Digitizer: %s,Frequency: %.4eHz ",nameString,pinSrc.GetName() ,pinMsr.GetName() ,digInfoString,testFrequencyS);
						FloatS dutGainAdjusted = arrayDUTGainAdjusted[GenFrequencyIndex];
                        tempDlogBool &= pDatalogger->DLog( testID,
														   pinSrc,
														   dutGainAdjusted, 
														   limitTarget, 
														   limitLow, 
														   limitHigh, 
														   DLOG_SCALE_NONE, 
														   DLOG_UNIT_DB, 
														   commentString, 
														   numDigits, 
														   STDF_RATIO_LINEAR );
                        
                        //only plot if fail
                        if((bNOISE_VERIFY_PLOT == true) && (tempDlogBool == true))
                        {
                            if( TaskTrace ) cout <<"Plotting. Noise Cold X data size "<< struct_verifySourceNoiseCold.X_Data_Size <<"\tYdata Size: "<< struct_verifySourceNoiseCold.Y_Data_Size << endl;
                            PlotData(&struct_verifySourceNoiseCold);
                            if( TaskTrace ) cout <<"Plotting. Noise Cold X data size "<< struct_verifySourceNoiseHot.X_Data_Size <<"\tYdata Size: "<< struct_verifySourceNoiseHot.Y_Data_Size << endl;
                            PlotData(&struct_verifySourceNoiseHot);
                        }
                        DlogBool = DlogBool &&  tempDlogBool;
    
                        struct_VerifySourceDutGaindB.Y_Data[struct_VerifySourceDutGaindB.X_Data_Size][struct_VerifySourceDutGaindB.Y_Data_Size] = arrayDUTGainAdjusted[GenFrequencyIndex];
                        struct_VerifySourceDutGaindB.X_Data[struct_VerifySourceDutGaindB.X_Data_Size] = GenFrequencyArray[SITE_1][GenFrequencyIndex];
                        struct_VerifySourceDutGaindB.X_Data_Size++;
    
                        if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                    }//end for. Process data and data log
                    ResetAll();
                }//if setup resolved
                StringS tempString;
                IO.Print(tempString,"%s %s", pinMsr.GetName(),digPin.GetName());
                struct_VerifySourceDutGaindB.Y_DataLabels[struct_VerifySourceDutGaindB.Y_Data_Size] = tempString;
                struct_VerifySourceDutGaindB.Y_Data_Size++;
            }

            pDatalogger->DLogTestMessage( 0, "\n" );
        }//for PortFrequencyStructurelistIterator


        
        if(bNOISE_VERIFY_PLOT == true)
        {
            PlotData(&struct_VerifySourceDutGaindB);
        }
    }   //if RF32Load board
}//Noise Source1


void RF32VerifyNoiseReceive::ResetAll()
{

    for ( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
    {
        // set input A and B of Mux A source to low power level - this will set all possible generator options
        RFDIAG.SetSourceMux( brickNum, 1, offGeneratorFrequency, minGeneratorLevel, RF_MUX_INPUT_B);
        RFDIAG.SetSourceMux( brickNum, 1, offGeneratorFrequency, minGeneratorLevel, RF_MUX_INPUT_A);
    }

    ResetMuxesAndPorts();
}


/*********************************************************************************/
/***************     Plot data from Struct_SaveDataVrfNoise       ****************/
/*********************************************************************************/
void RF32VerifyNoiseReceive::PlotData (Struct_SaveDataVrfNoise *SaveData_ptr)
{
	int numPoints = 2048;
	int numParams =32*6;
	const int MaxPoints = 700;
	const int MaxNumParams =32*6;


    Struct_SaveDataVrfNoise testData = *SaveData_ptr;


	if(testData.X_Data_Size > MaxPoints)
		numPoints = MaxPoints;
	else
		numPoints = testData.X_Data_Size;

	if(testData.Y_Data_Size > MaxNumParams)
		numParams = MaxNumParams;
	else
		numParams = testData.Y_Data_Size+1;
	StringS1D headers(numParams,"");
	FloatS2D plotData(numPoints,numParams);
	BoolS Persist_Mode = true;

	GNUPlotSV  NoisePlot(testData.name);

	NoisePlot.SetBinaryDataFileMode(false);
	NoisePlot.SetPersist(Persist_Mode);
	NoisePlot.SetXLabel("Freq MHz");
	NoisePlot.SetYLabel("dB");
    NoisePlot.SetTitle(testData.name);


    //Fill out the header array
	for(int m = 1; m < numParams;m++)
    {
        headers[m] = (testData).Y_DataLabels[m-1];
    }
    //fill out the data array
	for(int n = 0; n < numPoints;n++)
	{
		plotData[n][0]= testData.X_Data[n];   
		for(int m = 1; m < numParams; m++)
		{
			plotData[n][m]= testData.Y_Data[n][m-1];
		}
	}

	NoisePlot.PlotXY(plotData,headers);
	NoisePlot.Close();

    //Write the data to a file
    WriteSVArray(plotData, headers, "/tmp/"+testData.name+".txt",",");
}

UnsignedS RF32VerifyNoiseReceive::Get_numaverages (double frequency)
{
 
    int numaverages = 32;
        if (frequency < 300e6)
            numaverages = 64;
        else if (frequency < 2e9)
            numaverages = 32;
        else if (frequency < 4e9)
            numaverages = 16;
        else if (frequency < 5e9)
            numaverages = 32;
        else if (frequency < 5.5e9)
            numaverages = 64;
        else numaverages = 128;

        return(numaverages);
}

bool RF32VerifyNoiseReceive::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{

    bool rtnBool = true;

    if( RFDIAG.GetSetupResolved() )
    {
        PinML digPin = RFDIAG.GetDIGPins(rfPin);
        //StringS digPinNameString = digPin.GetName();  // currently returns an empty string
        //cout << "\t\t\trfPinML name = " << rfPin.GetName() << ", digPinNameString = " << digPinNameString << endl;
        utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
        utl_IPinMLIter ipinsIter = internal_pin.Begin();
        if( !ipinsIter.End() )
        {
            UnsignedS res = (*ipinsIter).GetResource();
            //cout << "\t\t\tDigResource = " << res << endl;
            UnsignedS slot = (*ipinsIter).GetBoardSlot();
            //cout << "\t\t\tDigSlot = " << slot << endl;
            UnsignedS channel = (*ipinsIter).GetBoardChannel();
            //RFDIAG.SetDebug(RF_DEBUG_ON);
            BoolM1D IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(rfPin);
            //RFDIAG.SetDebug(RF_DEBUG_OFF);
            IsSysCoax = IsSysCoaxM1D[SITE_1][0];
            StringS coaxS = IsSysCoax ? "SysCoax" : "UserCoax";
            //cout << "\t\t\tDigChan = " << channel << coaxS << endl;
            IO.Print(digInfoString, "Dig Slot%i Ch%i %s", slot, channel, coaxS );
            rtnBool = true;
        }
        else
        {
            rtnBool = false;
        } //if( !ipinsIter.End())
    }
    else
    {
        rtnBool = false;
    } // if( RFDIAG.GetSetupResolved())

    return( rtnBool);
}




UDSTASK_CLASS(RF32VerifyNoiseReceive);

