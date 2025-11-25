
// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyModulationAwg.cpp
// Description: RF32 DCV source file
// 

#include "RF32VerifyModulationAwg.h"
#include "GNUplotSV.h"                     // for GNUPlotSV
#include "DcvDlogControl.h"

using namespace DCV;
using namespace std;


void RF32VerifyModulationAwg::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
 }

void RF32VerifyModulationAwg::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32VerifyModulationAwg::DCVTaskExecute()        // Used to execute a Task
{

    if (RFDIAG.GetNumAWGs ()!=0)
    {
        
    
        // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
        if( TaskSetupPassed==false ) return;
    
        if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    
        // task start time
        StartTaskTimeTrace();
    
    
        StringS tempString = "RF32_VERIFY_PLOT_AWG";
        // TODO: GetCharParameter(tempString,bPlotResult);
        // TODO: bPlotResult = GetBoolOpVar (tempString);
    
        //Set to Serial measurement mode
        PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
        pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time
    
        pDatalogger->useRegistry(localRegistry);
        // Use generic datalogger
        StringS rfTitle = "RF32VerifyModulationAwg";
    	pDatalogger->DLogTestTitle( rfTitle );

        RF32_AwgVerify();

        // mark task end time
        EndTaskTimeTrace();
    }
 
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32VerifyModulationAwg::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // restore cal mode
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );
}

void RF32VerifyModulationAwg::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}



void RF32VerifyModulationAwg::RF32_AwgVerify()
{  // Use generic datalogger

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
    double          sampleRate =  4.096e6;
    int             numOfSamples = 4096;
    int             dataBin;
    double          LOOffset = 1.101e6;
    double          awgSampleRate =  204.8e6;

    BoolS           DlogBool;



    IntS AWG_Carrier_Suppression_BaseTestID = 1000000;
    IntS AWG_USB_Suppression_BaseTestID  = 2000000;


    unsigned int    plotsize;
    double          plotData[65536];
    double          targetLevel = 6.0;
    double          plot_OffsetArray[2000];

    int             numUTPs = 32;;

    double          USB_Freq;
    int             USB_Data_Bin;
    double          USB_Power;
    double          Carrier_Power;
    double          Ref_Carrier_Power;
    int             Carrier_Bin;

    RFRcvPathS      measurePath = RF_RCV_PATH_4;
    RFSrcPathS      SourcePath = RF_SRC_PATH_11;

    FloatM          ModulatingLevel = 1.00;
    FloatM          genLevel =0.0;             //Amplitude of generator in dB
    FloatM          MeasureLevel = 0.0;
    FloatM1D        dataArray1(numOfSamples/2+1);

    RFCalPortFreqList PortFrequencyStructurelist;
    RFCalPortFreqList::iterator  PortFrequencyStructurelistIterator;

    FloatM1D carrierFrequencyVector;    
    PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_MOD, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);
    carrierFrequencyVector = (*PortFrequencyStructurelist.begin()).FrequencyList;

    vector<double> modulationFrequencyVector;   
    modulationFrequencyVector.push_back(10.0e3);
    RF.Initialize ();
    TIME.Wait( InitializeDelay );

    for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
    {
        for (UnsignedS mux = 1; mux <= 2; ++mux  )
        {
            RFDIAG.ResetMux(brick,mux);
            RFDIAG.SetSourceMux (brick, mux, 100e6, -120,RF_MUX_ISOLATED);

        }
        RFDIAG.ResetMux(brick,3);
        for (UnsignedS port = 1; port <= 4; ++port  )
            RFDIAG.ResetPort(brick,port);
    }

    BoolS1D testedGenerators(4);
    testedGenerators = false;

    RF.SetAutoCalLoadBoardExternalSourceOn ();  
    RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,parkVaunixFreq);
    RF.SetAutoCalLoadBoardExternalSourceOff (); 

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    for ( UnsignedS generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++generatorOption )
    {
        for (int brick =1; brick <= RFDIAG.GetNumBricks(); brick++ )
        {
            BoolS setupResolved = false;
            if (brick == 1)
            {
                srcPin = GetGabPin(ports[0]);
                msrPin = GetGabPin(pairports[0]);
            }

            else
            {
                srcPin = GetGabPin(ports[1]);
                msrPin = GetGabPin(pairports[1]);
            }

            if ((msrPin.ValidPin()) && (srcPin.ValidPin()))
            {
                RFDIAG.DefineSetup("AWG_Setup", srcPin, RF_SOURCE_MOD, RF_DEFAULT_MODE, generatorOption);
                RF.DefineSetup("AWG_Setup", msrPin, RF_MEASURE);
                RFDIAG.ResolveSetup("AWG_Setup");
                setupResolved =  RFDIAG.GetSetupResolved(); 
            }


            //If setup resolved then verify AWG
            if ( RFDIAG.GetSetupResolved() )
            {
                generatorID = RFDIAG.GetGeneratorID(srcPin);
                generatorID_int = generatorID[SITE_1][0];
    
                //verify each AWG / Generator Combo once
                if (testedGenerators[generatorID_int-1] != true)
                {
                    testedGenerators[generatorID_int-1] = true;
                    IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)brick );

                    for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                    {
                        for (UnsignedS mux = 1; mux <= 3; ++mux  )
                        {
                            RFDIAG.ResetMux(brick,mux);
                            RFDIAG.SetSourceMux (brick, mux, 100e6, -120,RF_MUX_ISOLATED);
    
                        }
                        RFDIAG.ResetMux(brick,3);
                        for (UnsignedS port = 1; port <= 4; ++port  )
                            RFDIAG.ResetPort(brick,port);
                    }
    
                    RF.SetAutoCalLoadBoardExternalSourceOn ();  
                    RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,parkVaunixFreq);
                    RF.SetAutoCalLoadBoardExternalSourceOff (); 

                    RF.DisableModulation(srcPin); 
                    DigPin =  RFDIAG.GetDIGPins(msrPin);
                    RF.ConnectAutoCalLoadBoard (srcPin, msrPin, RF_AUTOCAL_THRU);
                    TIME.Wait( ALBConnectDelay );

                    generatorID = RFDIAG.GetGeneratorID(srcPin);
                    generatorID_int = generatorID[SITE_1][0];


                    if ( TaskTrace ) cout<<"Source Pin: " << srcPin << "\tMeasure Pin: "<<   msrPin<< "   DigHSB Pin: " << DigPin << "     Generator Id: "<< generatorID<<endl;
                    for (int awgFilterIndex =0; awgFilterIndex < maxNumFilters; awgFilterIndex++)
                    {
                        for (int carrierIndex = 0; carrierIndex < carrierFrequencyVector.GetSize(); carrierIndex=carrierIndex +1)
                        {

                            if (carrierFrequencyVector[SITE_1][carrierIndex] < 100e6) continue;
                            if (carrierFrequencyVector[SITE_1][carrierIndex] > 6e9) continue;
                            for (int modulationIndex = 0; modulationIndex < modulationFrequencyVector.size();modulationIndex= modulationIndex+1 )
                            {
                                int saveIndex =0;
                                //Only Execute if carrier frequency is greater than 10 * Modulating Frequency and mod freq < AWG filter setting
                                //     if ((10.0  * modulationFrequencyVector[modulationIndex] < carrierFrequencyVector[carrierIndex]) && (modulationFrequencyVector[modulationIndex] < awgFilterValue[awgFilterIndex]))
                                double phaseoffset =0;
                                //     for (phaseoffset = -0.01; phaseoffset <=0.01;phaseoffset=phaseoffset+.001)
                                {

                                    if ( TaskTrace )  cout<< "Disabling modulation - Begin Loop" <<endl;
                                    RF.DisableModulation(srcPin); 
                                    RF.DefineSineWaveform ("WaveForm", srcPin, awgFilterValue[awgFilterIndex], modulationFrequencyVector[modulationIndex], 0.0, RF_MODULATION_I_Q);

                                    //RFDIAG.SetMeasureUser(msrPin,measurePath  , RF_SCALAR, MeasureLevel, carrierFrequencyVector[SITE_1][carrierIndex], LOOffset, RF_FILTER_BAND_PASS, 1e6, 6.99e6);


                                    RF.SetMeasureUser (msrPin, RF_SCALAR, MeasureLevel, carrierFrequencyVector[SITE_1][carrierIndex], LOOffset, RF_FILTER_BAND_PASS, 1e6, 6.99e6);





                                    RF.LoadWaveform ("WaveForm", RF_TONE_1);
                                    RF.SelectWaveform("WaveForm", srcPin,RF_MODULATION_I_Q);
                                    RF.DisconnectAWG(srcPin);

                                    if ( TaskTrace )  cout<< "RF32 Cal AWG:Setup the Measure" <<endl;
                                    RF.SetDigitizer(msrPin, sampleRate, numOfSamples, 50.0e3,RF_HIGH_PRECISION,numUTPs,RF_AVERAGE_UTP, 1, false);
                                    //RFDIAG.SetSource (srcPin, SourcePath, genLevel, (FloatM)carrierFrequencyVector[SITE_1][carrierIndex]);


                                    RF.SetSource (srcPin, genLevel, (FloatM)carrierFrequencyVector[SITE_1][carrierIndex]);


                                    RF.Prepare();
                                    TIME.Wait( DigitizerDelay ); // SPR171888
                                    RF.StartAWG(srcPin,RF_MODULATION_I_Q);
                                    TIME.Wait( SourceDelay + AwgDelay);
                                    RF.StartMeasure(msrPin);
                                    BoolM waitStatus = RF.Wait(msrPin);
                                    if( waitStatus == false )
                                    {
                                        RF.ReadFrequencyDomain (msrPin, RF_LOG_DBM, RF_DATA_CALIBRATED, dataArray1, UTL_VOID);    
                                    }
                                    else
                                    {
                                        std::cout << "\tTimedOut: Digitizer Not Read!" << std::endl;
                                    }

                                    Carrier_Bin = CalculateBin(numOfSamples, sampleRate, &LOOffset); 
                                    Ref_Carrier_Power = dataArray1[SITE_1][Carrier_Bin]; 


                                    //****************************************************************
                                    //***                          I and Q Quadature               ***
                                    //****************************************************************
                                    //Setup AWG
                                    if ( TaskTrace )  cout<<"Define Waveforms" << endl;



                                    RF.DefineSineWaveform ("WaveForm", srcPin, awgFilterValue[awgFilterIndex], modulationFrequencyVector[modulationIndex], 0.0, RF_MODULATION_I);
                                    RF.DefineSineWaveform ("WaveForm", srcPin, awgFilterValue[awgFilterIndex], modulationFrequencyVector[modulationIndex], -3.1415926/2.0 +phaseoffset, RF_MODULATION_Q);
                                    //Setup AWG
                                    if ( TaskTrace )  cout<<"Load Waveforms" << endl;
                                    RF.LoadWaveform ("WaveForm", RF_TONE_1);
                                    if ( TaskTrace )  cout<<"Select Waveforms" << endl;

                                    RF.SelectWaveform("WaveForm", srcPin,RF_MODULATION_I_Q);
                                    if ( TaskTrace )  cout<<"Connect AWG" << endl;
                                    RF.ConnectAWG(srcPin,RF_MODULATION_I_Q);

                                    FloatM2D AWGCalfactors(1,4);


                                    FloatM1D FrequencyM1D(1);
                                    FrequencyM1D[SITE_1] = carrierFrequencyVector[SITE_1][carrierIndex];

                                    if ( TaskTrace )  
									{
                                        cout<<"Get Awg CalFactors" << endl;
                                        cout <<"Pin "<< srcPin << " generatorID  " << generatorID<< " RFAwgFilterS(awgFilterIndex) " << RFAwgFilterS(awgFilterIndex)  <<  " FrequencyM1D "<< FrequencyM1D<<endl;
                                    }

                                    if( !using_sim)
										AWGCalfactors = pRF32CalObj->Get(RF32_AWG_MODULATION, srcPin, generatorID,  RFAwgFilterS(awgFilterIndex) , FrequencyM1D);

									if ( TaskTrace )
                                    {
                                        cout<<"AWG Cal factors " << FrequencyM1D << " " << AWGCalfactors << endl;
                                    }

                                    FloatM I_GainMin;
                                    FloatM Q_GainMin ;

                                    FloatM I_OffsetMin;
                                    FloatM Q_OffsetMin;

                                    I_GainMin = AWGCalfactors[SITE_1][0][0];
                                    Q_GainMin = AWGCalfactors[SITE_1][0][1];

                                    I_OffsetMin = AWGCalfactors[SITE_1][0][2];
                                    Q_OffsetMin = AWGCalfactors[SITE_1][0][3];

                                    if ( TaskTrace )
                                    {

                                        FloatM awgGainTempI =  RF.GetAWGGain (srcPin, DSP_ANALOG_GAIN, RF_MODULATION_I,RF_TONE_1);
                                        FloatM awgGainTempQ =  RF.GetAWGGain (srcPin, DSP_ANALOG_GAIN, RF_MODULATION_Q,RF_TONE_1);
    
                                        FloatM awgOffsetTempI =  RF.GetAWGCommonModeOffset (srcPin,  RF_MODULATION_I,RF_TONE_1);
                                        FloatM awgOffsetTempQ =  RF.GetAWGCommonModeOffset (srcPin,  RF_MODULATION_Q,RF_TONE_1);
                                        cout<<" AwgGetGain I: " << awgGainTempI<< " AwgGetGain Q: " <<  awgGainTempQ << " AwgGetOffset I: " <<awgOffsetTempI << " AwgGetOffset I: " <<awgOffsetTempQ << endl;

                                    }

                                    if ( TaskTrace )  cout<<"Set Source" << endl;
                                    //RFDIAG.SetSource (srcPin, SourcePath, genLevel, (FloatM)carrierFrequencyVector[SITE_1][carrierIndex]);
                                    RF.SetSource (srcPin, genLevel, (FloatM)carrierFrequencyVector[SITE_1][carrierIndex]);

                                    if ( TaskTrace )  cout<<"Set Measure User" << endl;

                                    RF.EnableModulation(srcPin); 
                                    //Set up measure and start
                                    //RFDIAG.SetMeasureUser(msrPin,measurePath  , RF_SCALAR, MeasureLevel, carrierFrequencyVector[SITE_1][carrierIndex], LOOffset, RF_FILTER_BAND_PASS, 1e6, 6.99e6);


                                    RF.SetMeasureUser (msrPin, RF_SCALAR, MeasureLevel, carrierFrequencyVector[SITE_1][carrierIndex], LOOffset, RF_FILTER_BAND_PASS, 1e6, 6.99e6);



                                    if ( TaskTrace )  cout<<"Set digitizerr" << endl;
                                    RF.SetDigitizer(msrPin, sampleRate, numOfSamples, 50.0e3,RF_HIGH_PRECISION,numUTPs,RF_AVERAGE_UTP, 1, false);
                                    if ( TaskTrace )  cout<<"Prepare Modulation Enabled"<<endl;
                                    RF.Prepare();
                                    TIME.Wait( AwgDelay ); // SPR171888

                                    if ( TaskTrace )  cout<<"Start AWG" << endl;
                                    RF.StartAWG(srcPin,RF_MODULATION_I_Q);

                                    TIME.Wait( SourceDelay + AwgDelay );
                                    RF.StartMeasure(msrPin);
                                    waitStatus = RF.Wait(msrPin);
                                    if( waitStatus == false )
                                    {
                                        RF.ReadFrequencyDomain (msrPin, RF_LOG_DBM, RF_DATA_CALIBRATED, dataArray1, UTL_VOID);
                                    }
                                    else
                                    {
                                        std::cout << "\tTimedOut: Digitizer Not Read!" << std::endl;
                                    }

                                    Carrier_Bin = CalculateBin(numOfSamples, sampleRate, &LOOffset); 
                                    Carrier_Power = dataArray1[SITE_1][Carrier_Bin]; 

                                    USB_Freq = LOOffset + modulationFrequencyVector[modulationIndex];
                                    USB_Data_Bin = CalculateBin(numOfSamples, sampleRate, &USB_Freq); 
                                    USB_Power = dataArray1[SITE_1][USB_Data_Bin];

                                    double LSB_Freq = LOOffset - modulationFrequencyVector[modulationIndex];
                                    int LSB_Data_Bin = CalculateBin(numOfSamples, sampleRate, &LSB_Freq); 
                                    double LSB_Power = dataArray1[SITE_1][LSB_Data_Bin];
                                    if ( TaskTrace ) cout<< "\tCarrier : " << Carrier_Power << "\t USB : " << USB_Power << "\t LSB: " << LSB_Power <<endl;

                                    plotsize = int(numOfSamples/2)-1;
                                    for (int n = 0; n < plotsize; n++)
                                    {
                                        plotData[n] = dataArray1[SITE_1][n];
                                    }

                                    IO.Print(  commentString, "AWG_IQ_Modulation,Generator ID: %d, Carrier Freq: %.4eHz, AWG I Freq: %.4eHz",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex])) ;
                                    if ( bPlotResult) PlotFreqDomainData( plotData,plotsize,"AWG_IQ_Modulation",commentString);


                                    //datalog and save data
                                    testID = AWG_Carrier_Suppression_BaseTestID  + 100000 +   10000*(awgFilterIndex+1) + int(carrierFrequencyVector[SITE_1][carrierIndex]/1e6);
                                    GetTaskLimits ("AWG_Carrier_Suppression", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                                    IO.Print(  commentString, "AWG_Carrier_Suppression,Generator ID: %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
                                    FloatS Carrier_Suppression =  Carrier_Power - Ref_Carrier_Power;
                                    FloatS CarrierSuppressionLinear20 = pow(10,(Carrier_Suppression/20));
                                    FloatS CarrierSuppressionLinear10 = pow(10,(Carrier_Suppression/10));


                                    //disable log to stdf file
                                    DcvDlogControl::SetStdfEnable(false);
                                    DlogBool &= pDatalogger->DLog( testID, srcPin, Carrier_Suppression,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, numDigits, STDF_RATIO_LINEAR );
                                    //Enable Log to stdf file.
                                    DcvDlogControl::SetStdfEnable(true);


                                    //Linear Ratio 
                                    FloatS limitHigh10 = pow(10,(limitHigh/10));
                                    FloatS limitLow10 = - limitHigh10;
                                    FloatS limitTarget10 =0;
                                    testID = AWG_Carrier_Suppression_BaseTestID  + 400000 +   10000*(awgFilterIndex+1) + int(carrierFrequencyVector[SITE_1][carrierIndex]/1e6);
                                    IO.Print(  commentString, "AWG_Carrier_Suppression_CarrierSuppressionLinear10,Generator ID: %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d",IntS(generatorID_int) ,FloatS(carrierFrequencyVector[SITE_1][carrierIndex]),FloatS( modulationFrequencyVector[modulationIndex]),(IntS)awgFilterIndex) ;
                                    DlogBool &= pDatalogger->DLog( testID, srcPin, CarrierSuppressionLinear10,  limitTarget10,  limitLow10,  limitHigh10, DLOG_SCALE_MICRO,  DLOG_UNIT_NONE,  commentString, 8, STDF_RATIO_LINEAR );

                                    pDatalogger->DLogTestMessage( 0, "\n" );
                                }//if valid moulation index
                                saveIndex++; 
                            } //for modulation Index
                        }//For Carrier Index
                    }//For AWG Filter
  
                    RF.DisableModulation(srcPin); 
                    RF.DisconnectAWG(srcPin);
                    for ( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
                    {
                        for (UnsignedS mux = 1; mux <= 2; ++mux  )
                        {
                            RFDIAG.ResetMux(brickNum,mux);
                            RFDIAG.SetSourceMux (brickNum, mux, 100e6, -120,RF_MUX_ISOLATED);
            
                        }
                    }       
                } // if RFDIAG.GetSetupResolved()
            }//Generator Id
        } // for generatorOption
    }//For Brick
}

                       
//=================================Calculate Bin===================================================
int RF32VerifyModulationAwg::CalculateBin(int    N,       // (in)    number of samples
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
}// RF32VerifyModulationAwg::CalculateBin()


void RF32VerifyModulationAwg::PlotFreqDomainData (const double PlotDataArray[],unsigned int arraySize,StringS filename ,StringS commentString)
{

    const unsigned int MaxSize = 1000000;
    FloatS1D PlotData(MaxSize);
    

    if (arraySize > MaxSize)
        arraySize = MaxSize;

    PlotData.Resize(arraySize);
   for(int n =0;n<arraySize-1;n++)
   {
        PlotData[n]= PlotDataArray[n];
   }
    

   // StringS1D headers(2,"Data");

    BoolS Persist_Mode = true;
    GNUPlotSV  freqResponsePlot(filename, commentString);
    freqResponsePlot.SetBinaryDataFileMode(false);
    freqResponsePlot.SetPersist(Persist_Mode);
    freqResponsePlot.SetXLabel("Freq (MHz)");
    //freqResponsePlot.SetYLabel("dB");
    freqResponsePlot.PlotYSeries(0,PlotData);
    //Set breakpoint here
    freqResponsePlot.Close();
}

UDSTASK_CLASS(RF32VerifyModulationAwg)

