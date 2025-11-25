// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalNoiseReceive.cpp
// Description: RF32 DCV source file
// 

#include "RF32CalNoiseReceive.h"
#include "RF32CalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;


void RF32CalNoiseReceive::InitParams()				 // Used to initialize Task data
{
	BoolS boolCharParameterTrue=true;
    BoolS boolCharParameterFalse=false;

	// characterization parameters added here.
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter ("SELECT_PORT","Select Port. 0 = all ports" ,IntS(0));
    AddCharParameter ("NOISE_CAL_PLOT","Plot Cal Factors" ,boolCharParameterFalse);
    AddCharParameter ("NOISE_CAL_RECEIVE","Run Noise Receive Cal" ,boolCharParameterTrue);
    AddCharParameter ("NOISE_CAL_SOURCE","Run Noise Source Cal" ,boolCharParameterTrue);

}

void RF32CalNoiseReceive::TaskSetup()				 // Hardware setup
{
	// Hardware setup should be done here.
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32CalNoiseReceive::DCVTaskExecute()		  // Used to execute a Task
{    
	// Basic task attributes
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    // task start time
    StartTaskTimeTrace();

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_NOISE, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);
    UnsignedS numPinSets = PortFrequencyStructurelist.size();
    if( TaskTrace ) cout << "Noise Receive numPinSets = " << numPinSets <<  endl;
    if( numPinSets<1 )
        throw TaskIncompleteException( "Noise Receive Cal Port List Has No Ports" );

    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
        throw TaskIncompleteException( "Noise Receive Auto Cal Loadboard Not Open" );

    //Dump the pins and freqs
    if( TaskTrace )
	{
        FloatM1D GenFrequencyArray(8000);
        for( PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin() ; PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end() ; ++PortFrequencyStructurelistIterator )
        {
            PinM pinMsr = (*PortFrequencyStructurelistIterator).Ports[0];
            IntS GenFrequencyArraySize = (*PortFrequencyStructurelistIterator).FrequencyList.GetSize();
            GenFrequencyArray=(*PortFrequencyStructurelistIterator).FrequencyList;
            pinMsr.Print();
            GenFrequencyArraySize.Print();
            GenFrequencyArray.Print();
        
                cout << "Cal Freq List  " <<endl;
            for( int GenFrequencyIndex = 0 ; GenFrequencyIndex < GenFrequencyArraySize ; GenFrequencyIndex++ )
                {  
                    cout << GenFrequencyArray[SITE_1][GenFrequencyIndex] << "  ";
                }
                cout << endl;
        }
    }



    if( TaskTrace ) cout << "Getting Char Parameter Selected Port"<<endl;

    bPlotData = false;
    StringS OpvarString = "NOISE_CAL_PLOT";
    if( !GetCharParameter(OpvarString,bPlotData)) if (DCVTrace) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bPlotData = GetBoolOpVar (OpvarString);
    if( TaskTrace || bPlotData!=false) cout << "bPlotData = "<< bPlotData << endl;

    bRunReceiveCal = true;
    OpvarString = "NOISE_CAL_RECEIVE";
    if( !GetCharParameter("NOISE_CAL_RECEIVE",bRunReceiveCal) ) if( DCVTrace ) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    //if( UseOpToolOpVars ) bRunReceiveCal = GetBoolOpVar (OpvarString);
    if( TaskTrace || bRunReceiveCal!=true) cout << "bRunReceiveCal = "<< bRunReceiveCal << endl;

    bRunSourceCal = true;
    OpvarString = "NOISE_CAL_SOURCE";
    if( !GetCharParameter("NOISE_CAL_SOURCE",bRunSourceCal) ) if( DCVTrace ) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    //if( UseOpToolOpVars ) bRunSourceCal = GetBoolOpVar (OpvarString);
    if( TaskTrace || bRunSourceCal!=true) cout << "bRunSourceCal = "<< bRunSourceCal << endl;


    selectedPort = 0;
    OpvarString = "SELECT_PORT";
    if( !GetCharParameter("SELECT_PORT",selectedPort) ) if( DCVTrace ) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    //if( UseOpToolOpVars ) bRunReceiveCal = GetBoolOpVar (OpvarString);
    if( TaskTrace || selectedPort!=0) cout << "Selected Port = "<< selectedPort << endl;








    RF.SetAutoCalLoadBoardExternalSourceOn();
    RF.SetAutoCalLoadBoardExternalSourceOff();

    if (bRunReceiveCal)
    {
        ResetAll();
        TIME.Wait( InitializeDelay );
    	// Use generic datalogger
    	StringS rfTitle = "RF32CalNoiseReceive";
    	pDatalogger->DLogTestTitle( rfTitle );
    	pDatalogger->useRegistry(localRegistry);
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
        RF32Cal_NoiseRecieve();
    }


    if (bRunSourceCal)
    {
        ResetAll();
    	StringS rfTitle = "RF32CalNoiseSource";
    	pDatalogger->DLogTestTitle( rfTitle );
    	pDatalogger->useRegistry(localRegistry);
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
        RF32Cal_NoiseSource();
    }
    ResetAll();

    // restore cal mode
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );

    // mark task end time
    EndTaskTimeTrace();
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CalNoiseReceive::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
	// Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    // restore cal mode
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );

    RF.SetAutoCalLoadBoardExternalSourceOff();

}

void RF32CalNoiseReceive::UpdateCharParams()		 // Used to update Char parameters
{
	// This function is called when the characterization parameters are
	// modified and should be used to validate the input values for the
	// characterization parameters.
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
        bPlotData = false;
    StringS OpvarString = "NOISE_CAL_PLOT";
    if( !GetCharParameter("NOISE_CAL_PLOT",bPlotData) ) if( DCVTrace ) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    if( UseOpToolOpVars ) bPlotData = GetBoolOpVar (OpvarString);
    if( TaskTrace || bPlotData!=false) cout << "bPlotData = "<< bPlotData << endl;



    bRunReceiveCal = true;
    OpvarString = "NOISE_CAL_RECEIVE";
    if( !GetCharParameter("NOISE_CAL_RECEIVE",bRunReceiveCal) ) if( DCVTrace ) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    //if( UseOpToolOpVars ) bRunReceiveCal = GetBoolOpVar (OpvarString);
    if( TaskTrace || bRunReceiveCal!=true) cout << "bRunReceiveCal = "<< bRunReceiveCal << endl;

    bRunSourceCal = true;
    OpvarString = "NOISE_CAL_SOURCE";
    if( !GetCharParameter("NOISE_CAL_SOURCE",bRunSourceCal) ) if( DCVTrace ) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    //if( UseOpToolOpVars ) bRunSourceCal = GetBoolOpVar (OpvarString);
    if( TaskTrace || bRunSourceCal!=true) cout << "bRunSourceCal = "<< bRunSourceCal << endl;

    selectedPort = 0;
    OpvarString = "SELECT_PORT";
    if( !GetCharParameter("SELECT_PORT",selectedPort) ) if( DCVTrace ) cout<<"Error Getting char Parameter " << OpvarString   <<endl;
    //if( UseOpToolOpVars ) bRunReceiveCal = GetBoolOpVar (OpvarString);
    if( TaskTrace || selectedPort!=0) cout << "Selected Port = "<< selectedPort << endl;





}


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                  
//                          RF32 Noise Receive Calibration 
//                                           
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalNoiseReceive::RF32Cal_NoiseRecieve()
{
	double measureLevel=-64.0;	//db //used to set recieve path to highest gain level

	PinM pinMsr;
    PinM lastPin = GetGabPin(31);
    PinML  DigPin;

	FloatS PortCable_S21_Abs;
	FloatS NS_to_MsrPin_loss;
	FloatS NoisePower_50Ohm;
	FloatS Rx_Noise_Cold_Power;
	FloatS Rx_Noise_Hot_Power;
	FloatS nsENR;
	FloatS Rx_Ycal;
	FloatS Fsys;
	FloatS NFSys_db;
	FloatM1D Frequency(1); 
	FloatM1D GenFrequencyArray(8000);
	UnsignedS GenFrequencyArraySize;
	FloatM2D LB_NoiseCalFactors(1,17);
	LB_NoiseCalFactors = 1.0;
    FloatM2D LBSimData(1,13);
	LBSimData = 1.0;
    FloatS measureAverage;
    UnsignedS oldNumAverages;
	
	UnsignedS testID;
	UnsignedS baseTestId = 0;
	UnsignedS numDigits=4;
	FloatM2D CalFactorArray(1,4);//[4];

	struct_Rx_Noise_Cold_Power.name = "RF32_Measure_Noise_Cold";
	struct_Rx_Noise_Cold_Power.fileName = "/tmp/Rx_Noise_Cold_Power.csv";                  
	struct_Rx_Noise_Cold_Power.X_DataLabel = "Frequency";
	struct_Rx_Noise_Cold_Power.X_Data_Size=0;
	struct_Rx_Noise_Cold_Power.Y_Data_Size=2;
	struct_Rx_Noise_Cold_Power.BaseTestId = baseTestId+10000;


	struct_Rx_Noise_Hot_Power.name = "RF32_Measure_Noise_Hot";
	struct_Rx_Noise_Hot_Power.fileName = "/tmp/Noise_Hot_Power_50ohm.csv";                  
	struct_Rx_Noise_Hot_Power.X_DataLabel = "Frequency";
	struct_Rx_Noise_Hot_Power.X_Data_Size=0;
	struct_Rx_Noise_Hot_Power.Y_Data_Size=2;
	struct_Rx_Noise_Hot_Power.BaseTestId = baseTestId+20000;

	struct_Rx_Ycal.name = "RF32_Measure_Rx_Ycal";
	struct_Rx_Ycal.fileName = "/tmp/Rx_Ycal.csv";                  
	struct_Rx_Ycal.X_DataLabel = "Frequency";
	struct_Rx_Ycal.X_Data_Size=0;
	struct_Rx_Ycal.Y_Data_Size=2;
	struct_Rx_Ycal.BaseTestId = baseTestId+30000;

	struct_NFSys.name = "RF32_Measure_NFSys";
	struct_NFSys.fileName = "/tmp/ReceiveNoise_NFSys.csv";                  
	struct_NFSys.X_DataLabel = "Frequency";
	struct_NFSys.X_Data_Size=0;
	struct_NFSys.Y_Data_Size=2;
	struct_NFSys.BaseTestId = baseTestId+40000;


	struct_Receiver_GBW.name = "RF32_Measure_GainBW";
	struct_Receiver_GBW.fileName = "/tmp/ReceiveNoise_GainBW.csv";                  
	struct_Receiver_GBW.X_DataLabel = "Frequency";
	struct_Receiver_GBW.X_Data_Size=0;
	struct_Receiver_GBW.Y_Data_Size=2;
	struct_Receiver_GBW.BaseTestId = baseTestId+50000;

    bool timeTraceLocal = false;


    //****** The code below was added to handle the different noise characteristics between Diamondx and xseries testers **********
/*    PinM DutPowerPin;
    DutPowerPin = "SDUP48V1";
    if( DutPowerPin.Valid() )  //pin is only valid on DiamondX
    {
    	struct_Rx_Noise_Cold_Power.name = "DiamondX_RF32_Measure_Noise_Cold";
    	struct_Rx_Noise_Hot_Power.name  = "DiamondX_RF32_Measure_Noise_Hot";
    	struct_Rx_Ycal.name             = "DiamondX_RF32_Measure_Rx_Ycal";
    	struct_NFSys.name               = "DiamondX_RF32_Measure_NFSys";
    	struct_Receiver_GBW.name        = "DiamondX_RF32_Measure_GainBW";
    }
    else
*/
    {
    	struct_Rx_Noise_Cold_Power.name = "RF32_Measure_Noise_Cold";
    	struct_Rx_Noise_Hot_Power.name  = "RF32_Measure_Noise_Hot";
    	struct_Rx_Ycal.name             = "RF32_Measure_Rx_Ycal";
    	struct_NFSys.name               = "RF32_Measure_NFSys";
    	struct_Receiver_GBW.name        = "RF32_Measure_GainBW";
    }

//******************************************************************************************************************************



	vector<double>  LB_ENR_Vector;
	vector<double>  PortCable_S21_Abs_Vector;
	vector<double>  coldNoiseVector;
	vector<double>  hotNoiseVector;
	vector<double>  testFrequencyVector;
	testFrequencyVector.clear();

	pDatalogger->DLogSubtitle( (char*)"Receive Noise Calibration" );
    UnsignedS numaverages = 16;

    TIME.StopTimer();
	TIME.StartTimer();
	FloatS startTime1,stopTime1;
    FloatS startTime2,stopTime2;
    FloatS startTime3,stopTime3;
    FloatM1D dataArray2(NoiseNumsamples*256);
    FloatM1D digSimData(NoiseNumsamples*256);
    digSimData=10e-6;     
	    

    UnsignedS MaxDigitizers = RFDIAG.GetNumDIGs();
    UnsignedS pinIndex=0;
    for( PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin() ; PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end() ; ++PortFrequencyStructurelistIterator )
    {

        pinMsr = (*PortFrequencyStructurelistIterator).Ports[0];
        if( TaskTrace ) cout << "Measure Pin " <<pinMsr  << "\tLast Pin "<< lastPin <<endl;
        if( pinMsr == lastPin ) continue;
        lastPin = pinMsr;

        IntS msrPortNum=IntS(GetChanFromPinM(pinMsr));
        if( TaskTrace ) cout << "Selevted Port " <<selectedPort  << "\tMeasure Port "<< msrPortNum <<endl;
        //only run selected port
		if( selectedPort!=0  && (msrPortNum != selectedPort)) continue;

        //reset muxes and port modules. MSB not reset TODO put MSB reset in here also
        ResetAll();

 
        GenFrequencyArraySize = (*PortFrequencyStructurelistIterator).FrequencyList.GetSize();
        GenFrequencyArray=(*PortFrequencyStructurelistIterator).FrequencyList;
        CalFactorArray.Resize(GenFrequencyArraySize, 4);
        UnsignedS digitizerIndex =1;
        UnsignedS maxdigitizerchannels = 6;
        if( TaskTrace )
        {
            for( UnsignedS digitizerIndex =1; digitizerIndex <= maxdigitizerchannels;++digitizerIndex )
            {
                RFDIAG.DefineSetup("NoiseSetup", pinMsr, RF_MEASURE, RF_DEFAULT_MODE, digitizerIndex);
                RFDIAG.ResolveSetup("NoiseSetup");
                if( RFDIAG.GetSetupResolved() )
                {
                    cout << "Setup resolved for Dig index "<< digitizerIndex <<endl;
                }
                else 
                    cout << "Setup NOT resolved for Dig index "<< digitizerIndex <<endl;
            }
        }
        for( UnsignedS digitizerIndex =1; digitizerIndex <= maxdigitizerchannels;++digitizerIndex )
        {
           // RF.Initialize(); //TODO dont use this here but need it for now
            RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
            TIME.Wait(SourceDelay);
            RFDIAG.DefineSetup("NoiseSetup", pinMsr, RF_MEASURE, RF_DEFAULT_MODE, digitizerIndex);
            RFDIAG.ResolveSetup("NoiseSetup");

            if( RFDIAG.GetSetupResolved() )
            {
                if( TaskTrace ) cout << endl << "Setup Resolved, Msr Pin=" <<pinMsr<< "/tDigitizer ="<< RFDIAG.GetDIGPins(pinMsr)<< endl;
                DigPin =  RFDIAG.GetDIGPins(pinMsr);
                if( TaskTrace ) cout<< "*********        pinMsr " << pinMsr << "      **********" << endl;
                if( TaskTrace ) cout << "Number of Frequencies =" <<GenFrequencyArraySize<< endl;
                PortCable_S21_Abs_Vector.clear();
                LB_ENR_Vector.clear();
                if( !using_sim )
                {
                    if( timeTraceLocal ) startTime3=TIME.GetTimer();
                    for( int GenFrequencyIndex = 0 ; GenFrequencyIndex < GenFrequencyArraySize ; GenFrequencyIndex++ )
                    {  
                        if( GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9 ) continue;
                        Frequency[SITE_1][0]=GenFrequencyArray[SITE_1][GenFrequencyIndex];
                        RF.ReadAutoCalLoadBoardFactors (pinMsr,RF_AUTOCAL_NOISE_SOURCE,Frequency, LB_NoiseCalFactors, LBSimData);
                        LB_ENR_Vector.push_back(LB_NoiseCalFactors[SITE_1][0][8]);
                        if( TaskTrace ) cout << "LB Noise Source ENR:"<< LB_NoiseCalFactors[SITE_1][0][8]<< endl;
                        PortCable_S21_Abs_Vector.push_back(pow(LB_NoiseCalFactors[SITE_1][0][2],2) + pow(LB_NoiseCalFactors[SITE_1][0][3],2)); 
                        if( TaskTrace ) cout << "LB ENR=" <<LB_NoiseCalFactors[SITE_1][0][8]<<"\tNS to pin S21^2="<<pow(LB_NoiseCalFactors[SITE_1][0][2],2) + pow(LB_NoiseCalFactors[SITE_1][0][3],2)<<    endl;
                    }
                    if( timeTraceLocal ) cout <<"Time ReadAutocal LB factors: " << TIME.GetTimer()- startTime3 <<endl;
                }
                else 
				{
					if( TaskTrace ) cout << "Using Sim Data for LB cal factors"<< endl;
					for( int GenFrequencyIndex = 0 ; GenFrequencyIndex < GenFrequencyArraySize ; GenFrequencyIndex++ )
                    {  
                        if( GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9 ) continue;
                        Frequency[SITE_1][0]=GenFrequencyArray[SITE_1][GenFrequencyIndex];
                        LB_ENR_Vector.push_back( 15.0 );
						PortCable_S21_Abs_Vector.push_back( 1.0 ); 
                     }
				}

RF_BRICK sourceBrick;    
RF_MODULE SourceModule;
GetBrickAndModule( pinMsr, sourceBrick, SourceModule );








                coldNoiseVector.clear();
                hotNoiseVector.clear();
                //------------------------------------------------------------------------------------------
                //------------------------------   Cold Measurement  ---------------------------------------
                //------------------------------------------------------------------------------------------
                RF.ConnectAutoCalLoadBoard (pinMsr, RF_AUTOCAL_NOISE_SOURCE);
                RF.SetAutoCalLoadBoardNoiseSource (RF_NOISE_OFF);


                numaverages=Get_numaverages(10e6);
                oldNumAverages =numaverages;
                RF.SetDigitizer (pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numaverages, true);
                TIME.Wait(DigitizerDelay);
                RFDIAG.ConnectTrigger(pinMsr);
                RF.Prepare();
                TIME.Wait(ALBConnectDelay);





                for( int GenFrequencyIndex = 0 ; GenFrequencyIndex < GenFrequencyArraySize ; GenFrequencyIndex++ )
                {  
                    if( GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9 ) continue;
                    if( timeTraceLocal ) startTime3=TIME.GetTimer();
                    if( TaskTrace ) cout << "Num Averages: "<< numaverages << "oldNumAverages: " <<oldNumAverages <<endl;
                    numaverages=Get_numaverages(GenFrequencyArray[SITE_1][GenFrequencyIndex]);


                    if( numaverages != oldNumAverages )
                    {
                        if( timeTraceLocal ) startTime3=TIME.GetTimer();
                        RF.SetDigitizer (pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numaverages, true);
                        RF.Prepare();
                        TIME.Wait(DigitizerDelay);
                        oldNumAverages = numaverages;
                        if( timeTraceLocal ) cout << "Num averages: "<< numaverages  <<"\tTime SetDigitizer: " << TIME.GetTimer() - startTime3 << endl;
                    }


                    FloatM1D coldArray(NoiseNumsamples*numaverages);

                    if( timeTraceLocal ) startTime3=TIME.GetTimer();
                    RFDIAG.SetMeasureUser(pinMsr,RF_RCV_PATH_1 ,RF_SCALAR, measureLevel, GenFrequencyArray[SITE_1][GenFrequencyIndex], NoiseLOoffset, NoiseFilterType, NoiseFiltervalue, NoiseDiplexerValue);
                    
                    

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
                    
//experiment 
RFDIAG.SetPortOutputDSA (pinMsr,receiveDSAValue);                   //set receive DSA to Test Value

                    RF.StartMeasure(pinMsr); 
                    if( timeTraceLocal ) cout <<"Num averages: "<< numaverages  << "\tTime RFDIAG.SetMeasureUser + RF.Prepare +  RF.StartMeasure(pinMsr) " << TIME.GetTimer() - startTime3 << endl;;
                    TIME.Wait(NoiseDelay);
                    if( timeTraceLocal ) startTime3=TIME.GetTimer();
                    for( int n = 0; n< numaverages;n++ )
                    {
                        RFDIAG.GenerateTrigger(pinMsr);
                        ForceTrigger(pinMsr);   //Force the trigger to happen now by reading a test registerin the DigHsb
                        TIME.Wait(NoiseMeasureTime);
                    }

                    if( timeTraceLocal ) cout <<"Num averages: "<< numaverages  << "\tTime Capture Data: " << TIME.GetTimer() - startTime3 << endl;;

                     if( RFDumpTrace)
                     {
                        cout << "Cold Noise" <<endl;
                        for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)     
                            RFDIAG.Dump( brickNum);
                     }



                    if( timeTraceLocal ) startTime3=TIME.GetTimer();
                    RF.ReadTimeDomain (pinMsr, RF_DATA_RAW, coldArray, digSimData); 
                    if( timeTraceLocal ) cout <<"Num averages: "<< numaverages  << "\tTime ReadTimeDomain: " << TIME.GetTimer() - startTime3 << endl;

                    FloatS1D coldArraySpursRemoved(0);
                    StringS PlotTitle = pinMsr.GetName() + "_NFSys_Cold_Noise_" + FloatS(GenFrequencyArray[SITE_1][GenFrequencyIndex] / 1.0e6).GetText() + "MHz_" + DigPin.GetName();

                   // NoisePowerCalc(coldArray[SITE_1], PlotTitle, NoisePower_50Ohm, coldArraySpursRemoved,numaverages);

                   // cout<< "Original Noise Cold: "<< NoisePower_50Ohm<<endl;

                    FloatM NoisePower;
                    NoisePower = RFDIAG.PowerAverage(coldArray, numaverages);
                    coldNoiseVector.push_back(NoisePower[SITE_1]);

                   // cout<< "New  Noise Cold: "<< NoisePower[SITE_1]<<endl;









                    if( TaskTrace )
                    {
                        cout << endl;
                        cout << "Frequency:\t\t" << GenFrequencyArray[SITE_1][GenFrequencyIndex] / 1e6 << " MHz" << endl;
                        cout << "Cold Noise:\t\t" << coldNoiseVector[GenFrequencyIndex] << endl;
                        cout << "Cold Noise numaverages:\t" << numaverages << endl;
                        //cout << "First Noise Capture: \t" << coldNoiseArray[0] * 1e6 << " uW" << endl;
                        //cout << "Cold Noise (Mean):\t" << MATH.Average(coldNoiseArray) * 1e6 << " uW" << endl;
                        //cout << "Cold Noise MIN:\t\t" << MATH.Min(coldNoiseArray) * 1e6 << " uW" << endl;
                        //cout << "Cold Noise MAX:\t\t" << MATH.Max(coldNoiseArray) * 1e6 << " uW" << endl; 
                        //cout << "Cold Noise std dev:\t" << MATH.Sigma(coldNoiseArray) * 1e6 << " uW" << endl;
                        //cout << "Cold Noise std dev / MEAN:\t" << MATH.Sigma(coldNoiseArray) / MATH.Average(coldNoiseArray) <<  endl;
                        cout << endl;
                    }
                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                }
                DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);
                //------------------------------------------------------------------------------------------
                //------------------------------   Hot Measurement   ---------------------------------------
                //------------------------------------------------------------------------------------------
                RF.SetAutoCalLoadBoardNoiseSource (RF_NOISE_ON);
                TIME.Wait(ALBNoiseOnOffDelay);

                if( timeTraceLocal ) cout<<"LB On/Off Wait = " <<ALBNoiseOnOffDelay <<endl;
                oldNumAverages = numaverages=Get_numaverages(10e6);
                RF.SetDigitizer (pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numaverages, true);
                TIME.Wait(DigitizerDelay);
                RFDIAG.ConnectTrigger(pinMsr);
                RF.Prepare();
                TIME.Wait(DigitizerDelay);
                

                for( int GenFrequencyIndex = 0 ; GenFrequencyIndex < GenFrequencyArraySize ; GenFrequencyIndex++ )
                {
                    if( GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9 ) continue;
                    numaverages=Get_numaverages(GenFrequencyArray[SITE_1][GenFrequencyIndex]);
                    if( TaskTrace ) cout << "Number of averages: "<< numaverages<< endl;
                    if( numaverages != oldNumAverages )
                    {
                        RF.SetDigitizer (pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numaverages, true);
                        RF.Prepare();
                        TIME.Wait(DigitizerDelay);
                        oldNumAverages = numaverages;
                    }
                    
                    FloatM1D    hotArray(NoiseNumsamples*numaverages);
                    RFDIAG.SetMeasureUser(pinMsr,RF_RCV_PATH_1 ,RF_SCALAR, measureLevel, GenFrequencyArray[SITE_1][GenFrequencyIndex], NoiseLOoffset, NoiseFilterType, NoiseFiltervalue, NoiseDiplexerValue);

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
                    RFDIAG.SetPortOutputDSA (pinMsr,receiveDSAValue);                   //set receive DSA to Test Value
                    RF.StartMeasure(pinMsr);
                    TIME.Wait(NoiseDelay);
                    for( int n = 0; n< numaverages;n++ )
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

                    RF.ReadTimeDomain (pinMsr, RF_DATA_RAW, hotArray, digSimData);

                    StringS PlotTitle = pinMsr.GetName() + "_NFSys_Hot_Noise_" + FloatS(GenFrequencyArray[SITE_1][GenFrequencyIndex] / 1.0e6).GetText() + "MHz_" + DigPin.GetName();
                    Plot_NoisePower(hotArray[SITE_1], NoiseSampleRate, PlotTitle);

                    FloatS1D hotArraySpursRemoved(0);
                   // NoisePowerCalc(hotArray[SITE_1], PlotTitle, NoisePower_50Ohm, hotArraySpursRemoved,numaverages);



                   

                   // cout<< "Original Noise Hot: "<< NoisePower_50Ohm<<endl;
                    FloatM NoisePower;
                    NoisePower = RFDIAG.PowerAverage(hotArray, numaverages);
                    hotNoiseVector.push_back(NoisePower[SITE_1]);

                 //   cout<< "New  Noise Hot: "<< NoisePower[SITE_1]<<endl;




                    if( TaskTrace )
                    {
                        cout << endl;
                        cout << "Frequency:\t\t" << GenFrequencyArray[SITE_1][GenFrequencyIndex] / 1e6 << " MHz" << endl;
                        cout << "Hot Noise:\t\t" << hotNoiseVector[GenFrequencyIndex] << endl;
                        cout << "Hot Noise numaverages:\t" << numaverages << endl;
                        //cout << "First Noise Capture: \t" << hotArray[0] * 1e6 << " uW" << endl;
                        //cout << "Hot Noise (Mean):\t" << MATH.Average(hotArray) * 1e6 << " uW" << endl;
                        cout << "Hot Noise MIN:\t\t" << MATH.Min(hotArray) * 1e6 << " uW" << endl;
                        cout << "Hot Noise MAX:\t\t" << MATH.Max(hotArray) * 1e6 << " uW" << endl; 
                        //cout << "Hot Noise std dev:\t" << MATH.Sigma(hotArray) * 1e6 << " uW" << endl;
                        //cout << "Hot Noise std dev / MEAN:\t" << MATH.Sigma(hotArray) / MATH.Average(hotArray) <<  endl;
                        cout << endl;
                    }
                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                }//end For GenFrequencyIndex

                RF.SetAutoCalLoadBoardNoiseSource (RF_NOISE_OFF);
                DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);
                //------------------------------------------------------------------------------------------
                //------------------------------    CALCULATIONS     ---------------------------------------
                //------------------------------------------------------------------------------------------
                struct_Rx_Noise_Cold_Power.X_Data_Size=0;
                struct_Rx_Noise_Hot_Power.X_Data_Size=0;
                struct_Rx_Ycal.X_Data_Size=0;
                struct_NFSys.X_Data_Size=0;

                struct_Receiver_GBW.X_Data_Size=0;
                for( int GenFrequencyIndex = 0; GenFrequencyIndex < hotNoiseVector.size(); GenFrequencyIndex++ )
                {

                    if( GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9 ) continue;
                    nsENR = LB_ENR_Vector[GenFrequencyIndex];

                    PortCable_S21_Abs = PortCable_S21_Abs_Vector[GenFrequencyIndex];
                    NS_to_MsrPin_loss = 1/ PortCable_S21_Abs;	//loss = 1/gain

                    FloatS ENR_ALB = nsENR * PortCable_S21_Abs;     // ENR_ALB -->  ENR referenced to the DUT plane of the ALB

                    Rx_Noise_Hot_Power   = hotNoiseVector[GenFrequencyIndex] ;
                    Rx_Noise_Cold_Power  =   coldNoiseVector[GenFrequencyIndex];

                    if( TaskTrace ) cout<<"Hot " << Rx_Noise_Hot_Power <<  "  Cold "<< Rx_Noise_Cold_Power << endl;

                    //prevent divide by 0 and Log10(<=0) errors
                    if( Rx_Noise_Cold_Power <= 0.0 )
                        Rx_Noise_Cold_Power = 1e-9;

                    //Todo need to adjust hot noise only for LB Loss
                    Rx_Ycal = Rx_Noise_Hot_Power / Rx_Noise_Cold_Power;     
                    if( TaskTrace ) cout<<"Calculated RxYcal: " << Rx_Ycal <<endl;

                    //FloatS Fsys_Aaren = 0.0;
                    
                    if( Rx_Ycal== 1 )    //avoid divide by zero
                        Fsys = 1e21;
                    else
                    {
                       //Fsys  = nsENR/(NS_to_MsrPin_loss *(Rx_Ycal -1.0)); //TODO LB loss is here and in RXcal is this correct.
                        Fsys = ENR_ALB / (Rx_Ycal -1.0);
                    }
                    
                    if( TaskTrace ) cout<<"Calculated Fsys: " << Fsys  << endl;
                    NFSys_db = 10*log10f(Fsys + 1.0e-21);

                    StringS digInfoString;
                    GetDigitizerInfoString(pinMsr, digInfoString);

                    //G*B = (RxNhcal-RxNocal)/(4e-21*10.0^(ENRdB/10.0))     Equation 8e
                    //
                    // FloatS ReceiverGainBandwidth = 10*log10f((Rx_Noise_Hot_Power*NS_to_MsrPin_loss - Rx_Noise_Cold_Power)/(4e-21 *  nsENR * 50.0));
                    // 
                    FloatS Te = 290.0 * (Fsys - 1.0);
                    FloatS Receiver_kB_cold = Rx_Noise_Cold_Power / (Te + 290.0);    // Derive kB from the cold noise measurement
                    FloatS Receiver_kB_hot = Rx_Noise_Hot_Power / ( 290.0 * (ENR_ALB + (Fsys - 1.0)) );     // Derive kB from the hot noise measurement  (should be the same as from cold noise)
                    if( TaskTrace ) cout<<"                 Te: " << Te  << endl;
                    if( TaskTrace ) cout<<"   Receiver_kB_cold: " << Receiver_kB_cold  << endl;
                    if( TaskTrace ) cout<<"    Receiver_kB_hot: " << Receiver_kB_hot  << endl;
                    if( TaskTrace ) cout<<"    Receiver_kB_hot/Receiver_kB_cold: " << Receiver_kB_hot/Receiver_kB_cold  << "***SHOULD BE 1.0" << endl;
                    FloatS ReceiverGainBandwidth = Receiver_kB_cold;

                    if( TaskTrace ) cout << Rx_Noise_Cold_Power << "," <<  Rx_Noise_Hot_Power<< "," << Rx_Ycal<< "," << NFSys_db << endl;
                    FloatS limitTarget,  limitLow, limitHigh;
                    StringS commentString;
                    Frequency[SITE_1][0]=GenFrequencyArray[SITE_1][GenFrequencyIndex];
                    if( TaskTrace ) cout<<"Calculate Test ID" << endl;
                    testID  = struct_Rx_Noise_Cold_Power.BaseTestId  + int(GenFrequencyArray[SITE_1][GenFrequencyIndex]/1e6);
                    //GetTaskLimits (struct_Rx_Noise_Cold_Power.name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                    
                    DigPin =  RFDIAG.GetDIGPins(pinMsr);
                    FloatS ExTarget, LoTarget, HiTarget;
                    BoolS rtnBool;
                    StringS  limitString;

                    limitString = struct_Rx_Noise_Cold_Power.name;

                    if( TaskTrace ) cout<<"GetPWLTaskLimits for " <<limitString <<endl;
                    rtnBool = GetPWLTaskLimits(struct_Rx_Noise_Cold_Power.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    struct_Rx_Noise_Cold_Power.Y_Data[struct_Rx_Noise_Cold_Power.X_Data_Size][0] = 0.0;     
                    struct_Rx_Noise_Cold_Power.Y_Data[struct_Rx_Noise_Cold_Power.X_Data_Size][1] = limitHigh;
                    if( TaskTrace ) cout<<"Print comment String" << endl;
                    IO.Print(  commentString, "\t%s,Msr Pin %s,%s ,Freq %.4eHz", struct_Rx_Noise_Cold_Power.name,pinMsr.GetName(),digInfoString ,Frequency );
                    DlogBool &= pDatalogger->DLog( testID, pinMsr,  Rx_Noise_Cold_Power,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_WATT,  commentString, numDigits );
                    struct_Rx_Noise_Cold_Power.Y_Data[struct_Rx_Noise_Cold_Power.X_Data_Size][struct_Rx_Noise_Cold_Power.Y_Data_Size] = Rx_Noise_Cold_Power;
                    struct_Rx_Noise_Cold_Power.X_Data[struct_Rx_Noise_Cold_Power.X_Data_Size] =GenFrequencyArray[SITE_1][GenFrequencyIndex];
                    struct_Rx_Noise_Cold_Power.X_Data_Size++;


                    testID  = struct_Rx_Noise_Hot_Power.BaseTestId  + int(GenFrequencyArray[SITE_1][GenFrequencyIndex]/1e6);
                    rtnBool = GetPWLTaskLimits(struct_Rx_Noise_Hot_Power.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    struct_Rx_Noise_Hot_Power.Y_Data[struct_Rx_Noise_Hot_Power.X_Data_Size][0] = 0.0;     
                    struct_Rx_Noise_Hot_Power.Y_Data[struct_Rx_Noise_Hot_Power.X_Data_Size][1] = limitHigh;
                    IO.Print(  commentString, "\t%s, Msr Pin %s,Digitizer %s ,Freq %.4eHz", struct_Rx_Noise_Hot_Power.name,pinMsr.GetName(),digInfoString ,Frequency );
                    DlogBool &= pDatalogger->DLog( testID, pinMsr,  Rx_Noise_Hot_Power,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_WATT,  commentString, numDigits );
                    struct_Rx_Noise_Hot_Power.Y_Data[struct_Rx_Noise_Hot_Power.X_Data_Size][struct_Rx_Noise_Hot_Power.Y_Data_Size] = Rx_Noise_Hot_Power;
                    struct_Rx_Noise_Hot_Power.X_Data[struct_Rx_Noise_Hot_Power.X_Data_Size] = GenFrequencyArray[SITE_1][GenFrequencyIndex];
                    struct_Rx_Noise_Hot_Power.X_Data_Size++;



                    testID  = struct_Rx_Ycal.BaseTestId  + int(GenFrequencyArray[SITE_1][GenFrequencyIndex]/1e6);
                    //GetTaskLimits (struct_Rx_Ycal.name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                    rtnBool = GetPWLTaskLimits(struct_Rx_Ycal.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    struct_Rx_Ycal.Y_Data[struct_Rx_Ycal.X_Data_Size][0] = limitLow;     
                    struct_Rx_Ycal.Y_Data[struct_Rx_Ycal.X_Data_Size][1] = limitHigh;
                    IO.Print(  commentString, "\t%s, Msr Pin %s,Digitizer %s ,Freq %.4eHz", struct_Rx_Ycal.name,pinMsr.GetName(),digInfoString ,Frequency  );
                    DlogBool &= pDatalogger->DLog( testID, pinMsr,  Rx_Ycal,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_NONE,  commentString, numDigits );
                    struct_Rx_Ycal.Y_Data[struct_Rx_Ycal.X_Data_Size][struct_Rx_Ycal.Y_Data_Size] = Rx_Ycal * NS_to_MsrPin_loss;
                    struct_Rx_Ycal.X_Data[struct_Rx_Ycal.X_Data_Size] = GenFrequencyArray[SITE_1][GenFrequencyIndex];
                    struct_Rx_Ycal.X_Data_Size++;


                    testID  = struct_NFSys.BaseTestId  + int(GenFrequencyArray[SITE_1][GenFrequencyIndex]/1e6);
                    IO.Print(  commentString, "\t%s, Msr Pin %s,Digitizer %s ,Freq %.4eHz", struct_NFSys.name,pinMsr.GetName(),digInfoString ,Frequency );
                    rtnBool = GetPWLTaskLimits(struct_NFSys.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    struct_NFSys.Y_Data[struct_NFSys.X_Data_Size][0] = limitLow;     
                    struct_NFSys.Y_Data[struct_NFSys.X_Data_Size][1] = limitHigh;
                    DlogBool &= pDatalogger->DLog( testID, pinMsr,  NFSys_db,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_DB,  commentString, numDigits );
                    struct_NFSys.Y_Data[struct_NFSys.X_Data_Size][struct_NFSys.Y_Data_Size] =NFSys_db;
                    struct_NFSys.X_Data[struct_NFSys.X_Data_Size] = GenFrequencyArray[SITE_1][GenFrequencyIndex];
                    struct_NFSys.X_Data_Size++;


                    testID  = struct_Receiver_GBW.BaseTestId  + int(GenFrequencyArray[SITE_1][GenFrequencyIndex]/1e6);
                    rtnBool = GetPWLTaskLimits(struct_Receiver_GBW.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    struct_Receiver_GBW.Y_Data[struct_Receiver_GBW.X_Data_Size][0] = 0.0;     
                    struct_Receiver_GBW.Y_Data[struct_Receiver_GBW.X_Data_Size][1] = limitHigh;


                    IO.Print(  commentString, "\t%s, Msr Pin %s,Digitizer %s ,Freq %.4eHz", struct_Receiver_GBW.name,pinMsr.GetName(),digInfoString ,Frequency );
                    DlogBool &= pDatalogger->DLog( testID, pinMsr,  ReceiverGainBandwidth,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_PICO,  DLOG_UNIT_WATT,  commentString, numDigits );
                    struct_Receiver_GBW.Y_Data[struct_Receiver_GBW.X_Data_Size][struct_Receiver_GBW.Y_Data_Size] = ReceiverGainBandwidth;
                    struct_Receiver_GBW.X_Data[struct_Receiver_GBW.X_Data_Size] = GenFrequencyArray[SITE_1][GenFrequencyIndex];
                    struct_Receiver_GBW.X_Data_Size++;

                    pDatalogger->DLogTestMessage( 0, "\n" );
                    FloatM1D TempFreqArray(1);
                    TempFreqArray[SITE_1] = GenFrequencyArray[SITE_1][GenFrequencyIndex];  

                    //Set Cal Factors
                    CalFactorArray[SITE_1][0][0] = Rx_Noise_Cold_Power;
                    CalFactorArray[SITE_1][0][1] = ReceiverGainBandwidth;    //Rx_Noise_Hot_Power;
                    CalFactorArray[SITE_1][0][2] = Rx_Ycal;
                    CalFactorArray[SITE_1][0][3] = NFSys_db;
                    pRF32CalObj->Set(RF32_NOISE_MEASURE,pinMsr ,DigPin, TempFreqArray,CalFactorArray);

                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                }//For freq index

                StringS digInfoString;
                GetDigitizerInfoString(pinMsr, digInfoString);
                StringS tempString;
                struct_Rx_Noise_Cold_Power.Y_DataLabels[0] = "Low Limit";
                struct_Rx_Noise_Cold_Power.Y_DataLabels[1] = "High Limit"; 
                IO.Print(tempString,"%s %s", pinMsr.GetName(), digInfoString);
                struct_Rx_Noise_Cold_Power.Y_DataLabels[struct_Rx_Noise_Cold_Power.Y_Data_Size] = tempString;
                struct_Rx_Noise_Cold_Power.Y_Data_Size++;

                struct_Rx_Noise_Hot_Power.Y_DataLabels[0] = "Low Limit";
                struct_Rx_Noise_Hot_Power.Y_DataLabels[1] = "High Limit"; 
                IO.Print(tempString,"%s %s", pinMsr.GetName(),digInfoString);
                struct_Rx_Noise_Hot_Power.Y_DataLabels[struct_Rx_Noise_Hot_Power.Y_Data_Size] = tempString;
                struct_Rx_Noise_Hot_Power.Y_Data_Size++;

                struct_Rx_Ycal.Y_DataLabels[0] = "Low Limit";
                struct_Rx_Ycal.Y_DataLabels[1] = "High Limit";                
                IO.Print(tempString,"%s %s", pinMsr.GetName(), digInfoString);
                struct_Rx_Ycal.Y_DataLabels[struct_Rx_Ycal.Y_Data_Size] = tempString;
                struct_Rx_Ycal.Y_Data_Size++;

                struct_NFSys.Y_DataLabels[0] = "Low Limit";
                struct_NFSys.Y_DataLabels[1] = "High Limit";  
                IO.Print(tempString,"%s %s", pinMsr.GetName(), digInfoString);
                struct_NFSys.Y_DataLabels[struct_NFSys.Y_Data_Size] = tempString;
                struct_NFSys.Y_Data_Size++;

                struct_Receiver_GBW.Y_DataLabels[0] = "Low Limit";
                struct_Receiver_GBW.Y_DataLabels[1] = "High Limit"; 
                IO.Print(tempString,"%s %s", pinMsr.GetName(), digInfoString);
                struct_Receiver_GBW.Y_DataLabels[struct_Receiver_GBW.Y_Data_Size] = tempString;
                struct_Receiver_GBW.Y_Data_Size++;

            }//If resolve setup
        }//For digitizer 
        ++pinIndex;
    }//For Pin index

    if( bPlotData == true )
    {
        PlotData(&struct_Rx_Noise_Cold_Power,"Hz","Watts");
        PlotData(&struct_Rx_Noise_Hot_Power,"Hz","Watts");
        PlotData(&struct_Rx_Ycal,"Hz","");
        PlotData(&struct_NFSys,"Hz","dB");
        PlotData(&struct_Receiver_GBW,"Hz","");

    }

} // end RF32Cal_NoiseRecieve





void RF32CalNoiseReceive::RF32Cal_NoiseSource()
{

	FloatS measureLevel=-64.0;	//db //used to set recieve path to highest gain level

	PinM pinMsr,pinSrc;
    PinM lastPin = GetGabPin(31);
    PinML  DigPin;

	FloatS pinSrc_pinMsr_LB_S21Abs;	   //Load Board S21 cal Factor for pinMsr to pinSrc from LB Cal File
	FloatS pinSrc_pinMsr_Loss;
	FloatS NFsys_dB,Fsys;
	FloatS YRx;
	FloatS Yport;
	FloatS Rxcal_Noise_Cold_50ohm;

	FloatS SOURCE_NOISE_ENRrx_TC_over_T0;
	FloatS Noise_Hot_Power;
	FloatS Noise_Cold_Power;
    FloatS NoisePower;
	FloatS ENRsourceport;
	FloatS RF32_SOURCE_NOISE_ENR_Port_dB;
	FloatS RF32_SOURCE_NOISE_SOURCE_PORT_DSA;

	FloatM2D SimData_M2D;
    FloatM1D digSimData(NoiseNumsamples*256);
    digSimData=10e-6;
    UnsignedS oldNumAverages;
    UnsignedS numaverages = 16;

	StringS commentString;
	IntS numDigits = 4;

//TODO Set baseTestId
	FloatS limitTarget, limitLow, limitHigh;
	UnsignedS baseTestId = 10000000;
	UnsignedS testID;

	FloatM1D Frequency(1); 
	FloatM1D GenFrequencyArray(8000);
    FloatM2D CalFactorArray(1,5);
	UnsignedS GenFrequencyArraySize;
	FloatM2D LB_NoiseCalFactors(1,17);
    FloatM2D LBSimData(1,13);
    FloatM2D MeasureCalfactors(1,4);

	Struct_SOURCE_NOISE_ENRrx_TCT0.name ="RF32_SOURCE_NOISE_ENR_Rx";                 
	Struct_SOURCE_NOISE_ENRrx_TCT0.fileName = "/tmp/RF32_SOURCE_NOISE_ENR_Rx.csv";
	Struct_SOURCE_NOISE_ENRrx_TCT0.X_DataLabel = "Frequency";
	Struct_SOURCE_NOISE_ENRrx_TCT0.X_Data_Size =0;
	Struct_SOURCE_NOISE_ENRrx_TCT0.Y_Data_Size =2;
	Struct_SOURCE_NOISE_ENRrx_TCT0.BaseTestId =baseTestId+10000;

	Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.name ="RF32_SOURCE_ENR_SOURCE_Port_dB";
	Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.fileName = "/tmp/ENR_SOURCE_Port_dB.csv";
	Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_DataLabel = "Frequency";
	Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size =0;
	Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data_Size =0;
	Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.BaseTestId =baseTestId+20000;

	Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.name ="RF32_SOURCE_NOISE_SOURCE_PORT_DSA";
	Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.fileName = "/tmp/RF32_SOURCE_NOISE_SOURCE_PORT_DSA.csv";
	Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.X_DataLabel = "Frequency";
	Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size =0;
	Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data_Size =2;
	Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.BaseTestId =baseTestId+30000;

	Struct_Noise_Hot_Power.name ="RF32_SOURCE_NOISE_HOT";
	Struct_Noise_Hot_Power.fileName = "/tmp/RF32_SOURCE_NOISE_HOT.csv";
	Struct_Noise_Hot_Power.X_DataLabel = "Frequency";
	Struct_Noise_Hot_Power.X_Data_Size =0;
	Struct_Noise_Hot_Power.Y_Data_Size =2;
	Struct_Noise_Hot_Power.BaseTestId =baseTestId+40000;

	Struct_Noise_Cold_Power.name ="RF32_SOURCE_NOISE_COLD";
	Struct_Noise_Cold_Power.fileName = "/tmp/RF32_SOURCE_NOISE_COLD.csv";
	Struct_Noise_Cold_Power.X_DataLabel = "Frequency";
	Struct_Noise_Cold_Power.X_Data_Size =0;
	Struct_Noise_Cold_Power.Y_Data_Size =2;
	Struct_Noise_Cold_Power.BaseTestId =baseTestId+50000;

	Struct_YRX.name ="RF32_Source_YRX";
	Struct_YRX.fileName = "/tmp/RF32_Source_YRX.csv";
	Struct_YRX.X_DataLabel = "Frequency";
	Struct_YRX.X_Data_Size =0;
	Struct_YRX.Y_Data_Size =2;
	Struct_YRX.BaseTestId =baseTestId+60000;





    //****** The code below was added to handle the different noise characteristics between Diamondx and xseries testers **********
/*
    PinM DutPowerPin;
    DutPowerPin = "SDUP48V1";
    if( DutPowerPin.Valid() )  //pin is only valid on DiamondX
    {

    	Struct_SOURCE_NOISE_ENRrx_TCT0.name ="DiamondX_RF32_SOURCE_NOISE_ENR_Rx";                 
    	Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.name ="DiamondX_RF32_SOURCE_ENR_SOURCE_Port_dB";
    	Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.name ="DiamondX_RF32_SOURCE_NOISE_SOURCE_PORT_DSA";
    	Struct_Noise_Hot_Power.name ="DiamondX_RF32_SOURCE_NOISE_HOT";
    	Struct_Noise_Cold_Power.name ="DiamondX_RF32_SOURCE_NOISE_COLD";
    	Struct_YRX.name ="DiamondX_RF32_Source_YRX";

    }
    else
*/
    {
        Struct_SOURCE_NOISE_ENRrx_TCT0.name ="RF32_SOURCE_NOISE_ENR_Rx";                 
    	Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.name ="RF32_SOURCE_ENR_SOURCE_Port_dB";
    	Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.name ="RF32_SOURCE_NOISE_SOURCE_PORT_DSA";
    	Struct_Noise_Hot_Power.name ="RF32_SOURCE_NOISE_HOT";
    	Struct_Noise_Cold_Power.name ="RF32_SOURCE_NOISE_COLD";
    	Struct_YRX.name ="RF32_Source_YRX";
    }

//******************************************************************************************************************************

    if( TaskTrace ) cout << "Initilizing LB Cal Data for Simulator"<< endl;
    LBSimData = 1;

        PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_NOISE, RF_AUTOCAL_NOISE_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);
    UnsignedS numPinSets = PortFrequencyStructurelist.size();
    if( TaskTrace ) cout << "Noise Source numPinSets = " << numPinSets <<  endl;
    if( numPinSets<1 )
        throw TaskIncompleteException( "Noise Source Port List Has No Ports" );

    for( PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin() ; PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end() ; ++PortFrequencyStructurelistIterator )
    {
        ResetAll();
        RF.Initialize();    //use this for now uuntil better termination soloution is available
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
        TIME.Wait(SourceDelay);
        //get the source pin,measure pin and frequencies
        if( TaskTrace ) cout << "Selecting Pins"<< endl;
        pinSrc = (*PortFrequencyStructurelistIterator).Ports[0];
        pinMsr =  (*PortFrequencyStructurelistIterator).PairedPort[0];
        GenFrequencyArraySize = (*PortFrequencyStructurelistIterator).FrequencyList.GetSize();
        GenFrequencyArray=(*PortFrequencyStructurelistIterator).FrequencyList;

        IntS srcPortNum=IntS(GetChanFromPinM(pinMsr));
        if( TaskTrace ) cout << "Selected Port " <<selectedPort  << "\tSource Port "<< srcPortNum <<endl;
        //only run selected port
		if( selectedPort!=0  && (srcPortNum != selectedPort)) continue;




        if( pinMsr == lastPin ) continue;
            lastPin = pinMsr;

        if( TaskTrace ) cout << "Number of Frequencies =" <<GenFrequencyArraySize<< endl;
        UnsignedS digitizerIndex =1;

        RF.DefineSetup ("SourceNoiseSetup", pinSrc,RF_SOURCE_NOISE);
        RFDIAG.DefineSetup("SourceNoiseSetup", pinMsr, RF_MEASURE, RF_DEFAULT_MODE, digitizerIndex);
        RFDIAG.ResolveSetup("SourceNoiseSetup");
        if( RFDIAG.GetSetupResolved() )		//if a valid Setup
        {   
            if( TaskTrace ) cout << endl << "Setup Resolved, Msr Pin=" <<pinMsr<< "/tDigitizer ="<< RFDIAG.GetDIGPins(pinMsr)<< endl;

            Struct_SOURCE_NOISE_ENRrx_TCT0.X_Data_Size =0;
            Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size =0;
            Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size =0;
            Struct_Noise_Hot_Power.X_Data_Size =0;
            Struct_Noise_Cold_Power.X_Data_Size =0;
            Struct_YRX.X_Data_Size =0;


//************* experiment only remove when done MC 
// RF.ConnectAutoCalLoadBoard (pinMsr,pinSrc, RF_AUTOCAL_THRU_10DB);


            DigPin =  RFDIAG.GetDIGPins(pinMsr);



            numaverages=Get_numaverages(10e6);
            oldNumAverages =numaverages;
            RF.SetDigitizer (pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numaverages, true);
            TIME.Wait(DigitizerDelay);
            RFDIAG.ConnectTrigger(pinMsr);
            RF.Prepare();
            RF.ConnectAutoCalLoadBoard (pinMsr,pinSrc, RF_AUTOCAL_THRU);
            TIME.Wait(ALBConnectDelay);

            RF_BRICK sourceBrick;    
            RF_MODULE SourceModule;
            GetBrickAndModule( pinMsr, sourceBrick, SourceModule );

            for( UnsignedS GenFrequencyIndex = 0; GenFrequencyIndex < GenFrequencyArraySize; ++GenFrequencyIndex )
            {
                for( int pass = 0; pass<=1; ++pass )
                {

                    if( GenFrequencyArray[SITE_1][GenFrequencyIndex] > 6e9 ) continue;
                        numaverages=Get_numaverages(GenFrequencyArray[SITE_1][GenFrequencyIndex]);
                    if( TaskTrace ) cout << "Number of averages: "<< numaverages<< endl;
    
                    if( numaverages != oldNumAverages )
                    {
                        RF.SetDigitizer (pinMsr, NoiseSampleRate, NoiseNumsamples, NoiseDigHsbFilter, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numaverages, true);
                        RF.Prepare();
                        TIME.Wait(DigitizerDelay);
                        oldNumAverages= numaverages; 
                    }
    
                    CalFactorArray.Resize(GenFrequencyArraySize,5);
                    Frequency[SITE_1][0]=GenFrequencyArray[SITE_1][GenFrequencyIndex];
                    FloatS testFrequency =  Frequency[SITE_1][0];   
  
                    RF.ReadAutoCalLoadBoardFactors (pinSrc, pinMsr, RF_AUTOCAL_THRU, Frequency, LB_NoiseCalFactors,LBSimData);
//************* experiment only remove when done MC 
//RF.ReadAutoCalLoadBoardFactors (pinSrc, pinMsr, RF_AUTOCAL_THRU_10DB, Frequency, LB_NoiseCalFactors,LBSimData);


                    pinSrc_pinMsr_LB_S21Abs = FloatS(pow(LB_NoiseCalFactors[SITE_1][0][2],2) + pow(LB_NoiseCalFactors[SITE_1][0][3],2)); 
                    FloatS  ALB_Path_NoiseFactor = 1.0 / pinSrc_pinMsr_LB_S21Abs;
    
                    MeasureCalfactors = pRF32CalObj->Get(RF32_NOISE_MEASURE, pinMsr,DigPin,Frequency);
                    NFsys_dB= MeasureCalfactors[SITE_1][0][3];
                    Fsys = pow(10.0,NFsys_dB/10.0);
    
                    Rxcal_Noise_Cold_50ohm = MeasureCalfactors[SITE_1][0][0];
    
                    if( TaskTrace )  cout<< "From Measure Cal NFsys_dB "<< NFsys_dB << "From Measure Cal Rxcal_Noise_Cold_50ohm  " << Rxcal_Noise_Cold_50ohm <<endl;
    
    
                    RFDIAG.SetMeasureUser(pinMsr,RF_RCV_PATH_1 ,RF_SCALAR, measureLevel, testFrequency, NoiseLOoffset, NoiseFilterType, NoiseFiltervalue, NoiseDiplexerValue);
                    TIME.Wait(SourceDelay);
    

                    //------------------------------------------------------------------------------------------
                    //------------------------------   Cold MeasureMent  ---------------------------------------
                    //------------------------------------------------------------------------------------------
                    Noise_Cold_Power =0.0;
                    RF.Terminate(pinSrc);


                    FloatM1D DSAValue(1);
                    if( pass == 1 )//set the output DSA to the cal factor calculated in pass 0
                        DSAValue[SITE_1] = RF32_SOURCE_NOISE_SOURCE_PORT_DSA;
                    else
                        DSAValue[SITE_1] = 31.75;

                    RFDIAG.SetPortOutputDSA (pinSrc, DSAValue);


                    if( GenFrequencyArray[SITE_1][GenFrequencyIndex] < 3e9) 
                        NoiseIFdsaValue = 20;
                    else 
                        NoiseIFdsaValue = 8;

                   
                    RFDIAG.SetPortRcvIF(sourceBrick,  SourceModule, RF_PORT_DIPLEXER_7MHZ,NoiseIFdsaValue, RF_PORT_FILTER_LP_25MHZ);
                    RFDIAG.SetPortOutputDSA (pinMsr,receiveDSAValue);                   //set receive DSA to Test Value
                    RF.StartMeasure(pinMsr);
                    TIME.Wait(NoiseDelay);
    
                    for( int n = 0; n< numaverages;n++ )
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
    
                    FloatM1D coldArray(NoiseNumsamples*numaverages);
                    RF.ReadTimeDomain (pinMsr, RF_DATA_RAW, coldArray, digSimData);
                    StringS PlotTitle = pinSrc.GetName() + "_ENR_Cold_Noise_" + FloatS(testFrequency / 1.0e6).GetText() + "MHz_" + DigPin.GetName() + "_Pass" + IntS(0).GetText();
                    FloatS1D ENRColdArraySpursRemoved(0);
                    FloatM NoisePower;
                    NoisePower = RFDIAG.PowerAverage(coldArray, numaverages);
                    Noise_Cold_Power = NoisePower[SITE_1];

                    if (TaskTrace) Plot_NoisePower(coldArray[SITE_1], NoiseSampleRate, PlotTitle);
    
       //         for( int pass = 0; pass<=1; ++pass )
        //        {

                    //------------------------------------------------------------------------------------------
                    //------------------------------   Hot Measurement   ---------------------------------------
                    //------------------------------------------------------------------------------------------
                    RF.SetSourceNoise (pinSrc, 10e6);
                    RF.SetNoiseSource (pinSrc,RF_NOISE_ON);
                    if( pass == 1 )//set the output DSA to the cal factor calculated in pass 0
                    {      
                        DSAValue[SITE_1] = RF32_SOURCE_NOISE_SOURCE_PORT_DSA;
                        RFDIAG.SetPortOutputDSA (pinSrc, DSAValue);
                    }

                    
                    if( GenFrequencyArray[SITE_1][GenFrequencyIndex] < 3e9) 
                        NoiseIFdsaValue = 20;
                    else 
                        NoiseIFdsaValue = 8;


                    RFDIAG.SetPortRcvIF(sourceBrick,  SourceModule, RF_PORT_DIPLEXER_7MHZ,NoiseIFdsaValue, RF_PORT_FILTER_LP_25MHZ);
                    RFDIAG.SetPortOutputDSA (pinMsr,receiveDSAValue);                   //set receive DSA to Test Value
                    RF.StartMeasure(pinMsr);
                    TIME.Wait(NoiseDelay);

                    for( int n = 0; n< numaverages;n++ )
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

                    FloatM1D hotArray(NoiseNumsamples*numaverages);
                    RF.ReadTimeDomain (pinMsr, RF_DATA_RAW, hotArray, digSimData);

                    PlotTitle = pinSrc.GetName() + "_ENR_Hot_Noise_" + FloatS(testFrequency / 1.0e6).GetText() + "MHz_" + DigPin.GetName();
                    FloatS1D ENRHotArraySpursRemoved(0);
                    NoisePower = RFDIAG.PowerAverage(hotArray, numaverages);
                    Noise_Hot_Power = NoisePower[SITE_1];
                    if (pass==0) Plot_NoisePower(hotArray[SITE_1], NoiseSampleRate, PlotTitle,false,false/*Time Domain*/,false/*Disaplay on Screen*/,false /*Save Plot*/);

                    if( TaskTrace ) cout << "Pass " << pass<< "\tRF32 NS Off=" <<  Noise_Cold_Power  <<"\tNoise Source On= " << Noise_Hot_Power  <<"\tFrequency="<< testFrequency <<endl;

                    if((TaskTrace) && (pass==0))
                    {
                        cout << endl;
                        cout << "Frequency:\t\t" << GenFrequencyArray[SITE_1][GenFrequencyIndex] / 1e6 << " MHz" << endl;
                        cout << "Hot Noise numaverages:\t" << numaverages << endl;
                        //cout << "First Noise Capture: \t" << hotArray[0] * 1e6 << " uW" << endl;
                        //cout << "Hot Noise (Mean):\t" << MATH.Average(hotArray) * 1e6 << " uW" << endl;
                        cout << "Hot Noise MIN:\t\t" << MATH.Min(hotArray) * 1e6 << " uW" << endl;
                        cout << "Hot Noise MAX:\t\t" << MATH.Max(hotArray) * 1e6 << " uW" << endl; 
                        //cout << "Hot Noise std dev:\t" << MATH.Sigma(hotArray) * 1e6 << " uW" << endl;
                        //cout << "Hot Noise std dev / MEAN:\t" << MATH.Sigma(hotArray) / MATH.Average(hotArray) <<  endl;
                        cout << endl;
                    }

                    RF.SetNoiseSource (pinSrc,RF_NOISE_OFF);
                    //------------------------------------------------------------------------------------------
                    //-----------------------------      CALCULATIONS    ---------------------------------------
                    //------------------------------------------------------------------------------------------
                    /*
                        Yrx = Nc/(RxNocal/Lp) 					Equation (10)
                        Fsys = ENRrx /(Yrx-1)                   Equation (11)
                        ENRrx = (Tc/T0-1) = (Fsys*(Yrx-1)) 		Equation (12)
                        ENRp = Lp*Fsys*(Yp-1)+Yp*(Tc/T0 - 1)    Equation (15)
                    */

                    if(Noise_Cold_Power <= 0.0)
                        Noise_Cold_Power = 1e-9;
                    if( Rxcal_Noise_Cold_50ohm == 0 )
                        Rxcal_Noise_Cold_50ohm =  1e-9;
                    if( pinSrc_pinMsr_LB_S21Abs == 0 )
                        pinSrc_pinMsr_LB_S21Abs =  1e-9;

                    // Get Modified System Noise Factor:
                    FloatS  Fsys_wALB = ALB_Path_NoiseFactor * Fsys;
                    Yport = Noise_Hot_Power / Noise_Cold_Power;
                    ENRsourceport = Fsys_wALB * (Yport-1);
                    RF32_SOURCE_NOISE_ENR_Port_dB  = 10*log10(ENRsourceport + 1.0e-21);

                    if(TaskTrace) 
                        cout <<
                        "Freq [MHz]: " << testFrequency / 1.0e6 <<
                        "\tNoise_Cold_Power TC: " << Noise_Cold_Power <<
                        "\tNoise_Hot_Power: " << Noise_Hot_Power <<
                        "\tNoise Receive Cold Power T0" << Rxcal_Noise_Cold_50ohm <<
                        "\tpinSrc_pinMsr_Loss: " << pinSrc_pinMsr_Loss <<
                        "\tYrx: " << YRx <<
                        "\tYport: " << Yport <<
                        "\tALB NoiseFactor: " << ALB_Path_NoiseFactor <<
                        "\tALB NoiseFiguredB: " << 10.0 * MATH.Log(ALB_Path_NoiseFactor) <<
                        "\tSource ENRdB: " << RF32_SOURCE_NOISE_ENR_Port_dB <<
                        endl;

                    //if first pass calculate DSA level
                    if( pass == 0 )
                    {
                       RF32_SOURCE_NOISE_SOURCE_PORT_DSA = RF32_SOURCE_NOISE_ENR_Port_dB -15.0;
                       if (RF32_SOURCE_NOISE_SOURCE_PORT_DSA  > 31.75)
                           RF32_SOURCE_NOISE_SOURCE_PORT_DSA = 31.75;
                       if (RF32_SOURCE_NOISE_SOURCE_PORT_DSA  < 0.0)
                           RF32_SOURCE_NOISE_SOURCE_PORT_DSA = 0.0;
                       
                       if(TaskTrace)
                           cout << "pass 0 RF32_SOURCE_NOISE_ENR_Port_dB " << RF32_SOURCE_NOISE_ENR_Port_dB <<"\tSOURCE_PORT_DSA setting to get ENR =15: "   << RF32_SOURCE_NOISE_SOURCE_PORT_DSA <<endl;
                    }//if pass = 0

                    if( pass == 1 )
                    {
                        StringS commentString;
                        FloatS ExTarget, LoTarget, HiTarget;
                        BoolS rtnBool;


                        testID  = Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.BaseTestId  + int(GenFrequencyArray[SITE_1][GenFrequencyIndex]/1e6);
                        rtnBool = GetPWLTaskLimits(Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                        Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data[Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size][0] = limitLow;     
                        Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data[Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size][1] = limitHigh;
                        IO.Print(  commentString, "\t%s,Src Pin %s , Msr Pin %s,Digitizer %s ,Freq %.4eHz", Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.name,pinSrc.GetName(),pinMsr.GetName(),DigPin[0].GetName() ,Frequency );
                        DlogBool &= pDatalogger->DLog( testID, pinSrc,  RF32_SOURCE_NOISE_ENR_Port_dB,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits );
                        Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data[Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size][Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data_Size] = RF32_SOURCE_NOISE_ENR_Port_dB;
                        Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data[Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size] = GenFrequencyArray[SITE_1][GenFrequencyIndex];
                        Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size++;



                        testID  = Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.BaseTestId  + int(GenFrequencyArray[SITE_1][GenFrequencyIndex]/1e6);
                        rtnBool = GetPWLTaskLimits(Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                        Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data[Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size][0] = limitLow;     
                        Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data[Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size][1] = limitHigh;
                        IO.Print(  commentString, "\t%s,Src Pin %s , Msr Pin %s,Digitizer %s ,Freq %.4eHz", Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.name,pinSrc.GetName(),pinMsr.GetName(),DigPin[0].GetName() ,Frequency );
                        DlogBool &= pDatalogger->DLog( testID, pinSrc,  RF32_SOURCE_NOISE_SOURCE_PORT_DSA,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits );
                        Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data[Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size][Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data_Size] = RF32_SOURCE_NOISE_SOURCE_PORT_DSA;
                        Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data[Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size] = GenFrequencyArray[SITE_1][GenFrequencyIndex];
                        Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size++;






                        testID  = Struct_Noise_Hot_Power.BaseTestId  + int(GenFrequencyArray[SITE_1][GenFrequencyIndex]/1e6);
                        rtnBool = GetPWLTaskLimits(Struct_Noise_Hot_Power.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                        Struct_Noise_Hot_Power.Y_Data[Struct_Noise_Hot_Power.X_Data_Size][0] = 0.0;     
                        Struct_Noise_Hot_Power.Y_Data[Struct_Noise_Hot_Power.X_Data_Size][1] = limitHigh;
                        IO.Print(  commentString, "\t%s,Src Pin %s , Msr Pin %s,Digitizer %s ,Freq %.4eHz", Struct_Noise_Hot_Power.name,pinSrc.GetName(),pinMsr.GetName(),DigPin[0].GetName() ,Frequency );
                        DlogBool &= pDatalogger->DLog( testID, pinSrc,  Noise_Hot_Power,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_PICO,  DLOG_UNIT_WATT,  commentString, numDigits );
                        Struct_Noise_Hot_Power.Y_Data[Struct_Noise_Hot_Power.X_Data_Size][Struct_Noise_Hot_Power.Y_Data_Size] = Noise_Hot_Power;
                        Struct_Noise_Hot_Power.X_Data[Struct_Noise_Hot_Power.X_Data_Size] = GenFrequencyArray[SITE_1][GenFrequencyIndex];
                        Struct_Noise_Hot_Power.X_Data_Size++;

                        testID  = Struct_Noise_Cold_Power.BaseTestId  + int(GenFrequencyArray[SITE_1][GenFrequencyIndex]/1e6);
                        rtnBool = GetPWLTaskLimits(Struct_Noise_Cold_Power.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                        Struct_Noise_Cold_Power.Y_Data[Struct_Noise_Cold_Power.X_Data_Size][0] = 0.0;     
                        Struct_Noise_Cold_Power.Y_Data[Struct_Noise_Cold_Power.X_Data_Size][1] = limitHigh;
                        IO.Print(  commentString, "\t%s,Src Pin %s , Msr Pin %s,Digitizer %s ,Freq %.4eHz", Struct_Noise_Cold_Power.name,pinSrc.GetName(),pinMsr.GetName(),DigPin[0].GetName() ,Frequency );
                        DlogBool &= pDatalogger->DLog( testID, pinSrc,  Noise_Cold_Power,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_PICO,  DLOG_UNIT_WATT,  commentString, numDigits);
                        Struct_Noise_Cold_Power.Y_Data[Struct_Noise_Cold_Power.X_Data_Size][Struct_Noise_Cold_Power.Y_Data_Size] = Noise_Cold_Power;
                        Struct_Noise_Cold_Power.X_Data[Struct_Noise_Cold_Power.X_Data_Size] =GenFrequencyArray[SITE_1][GenFrequencyIndex];
                        Struct_Noise_Cold_Power.X_Data_Size++;


                        CalFactorArray.Resize(1,2);
                        FloatM1D TempFreqArray(1);
                        TempFreqArray[SITE_1][0] = GenFrequencyArray[SITE_1][GenFrequencyIndex];
                        CalFactorArray[SITE_1][0][0] = Noise_Cold_Power;
                        CalFactorArray[SITE_1][0][1] = Noise_Hot_Power;
                        pRF32CalObj->Set(RF32_NOISE_SOURCE_AND_MEASURE,    pinSrc,   pinMsr,   DigPin,     TempFreqArray,     CalFactorArray);
                      
                        CalFactorArray.Resize(1,3);
                        CalFactorArray[SITE_1][0][0] = RF32_SOURCE_NOISE_ENR_Port_dB;
                        CalFactorArray[SITE_1][0][1] = RF32_SOURCE_NOISE_SOURCE_PORT_DSA;   
                        CalFactorArray[SITE_1][0][2] = (SOURCE_NOISE_ENRrx_TC_over_T0 < 1.0 ? FloatS(1.0) : SOURCE_NOISE_ENRrx_TC_over_T0);
                        pRF32CalObj->Set(RF32_NOISE_SOURCE,    pinSrc,  TempFreqArray, CalFactorArray);

                    }//if pass =1 
                        if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                }//For Pass

                pDatalogger->DLogTestMessage( 0, "\n" );
                if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
            }//For carrier frequency
            DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);

            StringS tempString;
            Struct_SOURCE_NOISE_ENRrx_TCT0.Y_DataLabels[0] = "Low Limit";
            Struct_SOURCE_NOISE_ENRrx_TCT0.Y_DataLabels[1] = "High Limit"; 
            IO.Print(tempString,"%s %s", pinMsr.GetName(), DigPin.GetName());
            Struct_SOURCE_NOISE_ENRrx_TCT0.Y_DataLabels[Struct_SOURCE_NOISE_ENRrx_TCT0.Y_Data_Size] = tempString;
            Struct_SOURCE_NOISE_ENRrx_TCT0.Y_Data_Size++;
        
            IO.Print(tempString,"%s %s", pinMsr.GetName(), DigPin.GetName());
            Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_DataLabels[0] = "Low Limit";
            Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_DataLabels[1] = "High Limit"; 
            Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_DataLabels[Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data_Size] = tempString;
            Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data_Size++;
        
            IO.Print(tempString,"%s %s", pinMsr.GetName(), DigPin.GetName());
            Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.Y_DataLabels[0] = "Low Limit";
            Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.Y_DataLabels[1] = "High Limit"; 
            Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.Y_DataLabels[Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data_Size] = tempString;
            Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data_Size++;
        
        
            IO.Print(tempString,"%s %s", pinMsr.GetName(), DigPin.GetName());
            Struct_Noise_Hot_Power.Y_DataLabels[0] = "Low Limit";
            Struct_Noise_Hot_Power.Y_DataLabels[1] = "High Limit"; 
            Struct_Noise_Hot_Power.Y_DataLabels[Struct_Noise_Hot_Power.Y_Data_Size] = tempString;
            Struct_Noise_Hot_Power.Y_Data_Size++;
        
            IO.Print(tempString,"%s %s", pinMsr.GetName(), DigPin.GetName());
            Struct_Noise_Cold_Power.Y_DataLabels[0] = "Low Limit";
            Struct_Noise_Cold_Power.Y_DataLabels[1] = "High Limit"; 
            Struct_Noise_Cold_Power.Y_DataLabels[Struct_Noise_Cold_Power.Y_Data_Size] = tempString;
            Struct_Noise_Cold_Power.Y_Data_Size++;
        
            IO.Print(tempString,"%s %s", pinMsr.GetName(), DigPin.GetName());
            Struct_YRX.Y_DataLabels[0] = "Low Limit";
            Struct_YRX.Y_DataLabels[1] = "High Limit"; 
            Struct_YRX.Y_DataLabels[Struct_YRX.Y_Data_Size] = tempString;
            Struct_YRX.Y_Data_Size++;

        }//if resolve setup
    }//for Pin index 
    	

    pRF32CalObj->Save(false);  //done in cleanup
    if( bPlotData == true )
    {
       // if( TaskTrace ) cout<< "Plotting Struct_SOURCE_NOISE_ENRrx_TCT0 "<<endl;
      //      PlotData(&Struct_SOURCE_NOISE_ENRrx_TCT0,"Hz","");
        if( TaskTrace ) cout<< "Plotting Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB "<<endl;
            PlotData(&Struct_RF32_SOURCE_NOISE_ENR_SOURCE_Port_dB,"Hz","dB");
        if( TaskTrace ) cout<< "Plotting Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA "<<endl;
            PlotData(&Struct_RF32_SOURCE_NOISE_SOURCE_PORT_DSA,"Hz","dB");
        if( TaskTrace ) cout<< "Plotting Struct_Noise_Hot_Power "<<endl;
            PlotData(&Struct_Noise_Hot_Power,"Hz","Watts");
        if( TaskTrace ) cout<< "Plotting Struct_Noise_Cold_Power "<<endl;
            PlotData(&Struct_Noise_Cold_Power,"Hz","Watts");
     //   if( TaskTrace ) cout<< "Plotting Struct_YRX "<<endl;
      //      PlotData(&Struct_YRX,"Hz","");
    }

}//end Source Noise



void RF32CalNoiseReceive::ResetAll()
{

    for( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++ )
    {
        // set input A and B of Mux A source to low power level - this will set all possible generator options
        RFDIAG.SetSourceMux( brickNum, 1,offGeneratorFrequency, minGeneratorLevel, RF_MUX_INPUT_B);
        RFDIAG.SetSourceMux( brickNum, 1, offGeneratorFrequency, minGeneratorLevel, RF_MUX_INPUT_A);
    }
    ResetMuxesAndPorts();
}



/*********************************************************************************/
/***************         Plot data from Struct_NoiseReceive       ****************/
/*********************************************************************************/
void RF32CalNoiseReceive::PlotData (Struct_SaveDataCalNoiseReceive *SaveData_ptr,StringS xLabel,StringS yLabel)
{
	int numPoints = 2048;
	int numParams =32;    
	const int MaxPoints = 4000;
	const int MaxNumParams =274; //one digitizer

    Struct_SaveDataCalNoiseReceive testData = *SaveData_ptr;

    if( testData.X_Data_Size > MaxPoints )
		numPoints = MaxPoints;
	else
		numPoints = testData.X_Data_Size;

    if( testData.Y_Data_Size > MaxNumParams )
		numParams = MaxNumParams;
	else
		numParams = testData.Y_Data_Size+1;
	StringS1D headers(numParams,"");
	FloatS2D plotData(numPoints,numParams);
	BoolS Persist_Mode = true;
    


	GNUPlotSV  NoisePlot(testData.name);

	NoisePlot.SetBinaryDataFileMode(false);
	NoisePlot.SetPersist(Persist_Mode);
	NoisePlot.SetXLabel(xLabel);
	NoisePlot.SetYLabel(yLabel);
    NoisePlot.SetTitle(StringS(SystemIdentificationString + " " + testData .name));


    if( bDumpPlotData ) cout<<endl<<endl<<testData.name<<endl;
	headers[0] = "Freq MHz";
    if( bDumpPlotData ) cout<<headers[0];
    for( int m = 1; m < numParams;m++ )
    {
        headers[m] = testData.Y_DataLabels[m-1];
        if( bDumpPlotData ) cout<<","<<headers[m];
    }
    pDatalogger->DLogTestMessage( 0, "\n" );
    for( int n = 0; n < numPoints;n++ )
	{
		plotData[n][0]= testData.X_Data[n];   
        if( bDumpPlotData ) cout<<plotData[n][0];
        for( int m = 1; m < numParams; m++ )
		{
			plotData[n][m]= testData.Y_Data[n][m-1];
            if( bDumpPlotData ) cout<<","<<plotData[n][m];
		}
        if( bDumpPlotData ) cout<<endl;
	}
	NoisePlot.PlotXY(plotData,headers);

    WriteSVArray(plotData, headers, "/tmp/"+testData.name+".txt",",");
	//Set breakpoint here
	NoisePlot.Close();
}                      



UnsignedS RF32CalNoiseReceive::Get_numaverages (double frequency)
{
    int numaverages = 32;

    if( frequency < 300e6 )
            numaverages = 64;
    else if( frequency < 2e9 )
            numaverages = 32;
    else if( frequency < 4e9 )
            numaverages = 16;
    else if( frequency < 5e9 )
            numaverages = 32;
    else if( frequency < 5.5e9 )
            numaverages = 64;
        else numaverages = 128;

numaverages = 128;

        return(numaverages);
}








bool RF32CalNoiseReceive::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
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



void RF32CalNoiseReceive::Plot_NoisePower(FloatS1D TimeDomainData, FloatS Sample_Freq, StringS PlotTitle, BoolS Plot_FreqDomain, BoolS Plot_TimeDomain, BoolS DisplayOnScreen, BoolS SaveImages)
{
    PlotTitle += "Fs" + FloatS(Sample_Freq/1.0e3).GetText() + "kHz";
    StringS FreqTitle = PlotTitle + "_FreqDomain";
    StringS TimeTitle = PlotTitle + "_TimeDomain";

    if (Plot_TimeDomain)
    {
        GNUPlotSV TimeDomainPlot(TimeTitle, TimeTitle);
        TimeDomainPlot.SetTerminal();
        TimeDomainPlot.SetPersist();
        TimeDomainPlot.SetBinaryDataFileMode(false);
        TimeDomainPlot.SetTitle(PlotTitle);
        TimeDomainPlot.PlotTimeDomain(0, TimeDomainData, Sample_Freq, PlotTitle, TimeTitle, false);
        if (DisplayOnScreen)    TimeDomainPlot.DoPlot();
        if (SaveImages)         TimeDomainPlot.DoPlot("/tmp/" + TimeTitle + ".png"); 
        TimeDomainPlot.Close();
    }

    if (Plot_FreqDomain)
    {
        GNUPlotSV FreqDomainPlot(FreqTitle, FreqTitle);
        FreqDomainPlot.SetTerminal();
        FreqDomainPlot.SetPersist();
        FreqDomainPlot.SetBinaryDataFileMode(false);
        FreqDomainPlot.SetTitle(PlotTitle);
        FreqDomainPlot.PlotdBm(0, TimeDomainData, Sample_Freq, PlotTitle, PlotTitle, false);
        if (DisplayOnScreen)    FreqDomainPlot.DoPlot();
        if (SaveImages)         FreqDomainPlot.DoPlot("/tmp/" + FreqTitle + ".png"); 
        FreqDomainPlot.Close();
    }

    return ;
}



UDSTASK_CLASS(RF32CalNoiseReceive)



