// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalNoiseReceive.cpp
// Description: RAVEN DCV source file
//

#include "RAVENCalNoiseReceive.h"
#include "RAVENCalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;


void RAVENCalNoiseReceive::InitParams()              // Used to initialize Task data
{
    BoolS boolCharParameterTrue = true;
    BoolS boolCharParameterFalse = false;

    // characterization parameters added here.
    if(RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter("SELECT_PORT", "Select Port. 0 = all ports", IntS(0));
    AddCharParameter("NOISE_CAL_PLOT", "Plot Cal Factors", boolCharParameterFalse);
    AddCharParameter("NOISE_CAL_RECEIVE", "Run Noise Receive Cal", boolCharParameterTrue);
    AddCharParameter("NOISE_CAL_SOURCE", "Run Noise Source Cal", boolCharParameterTrue);

}

void RAVENCalNoiseReceive::TaskSetup()               // Hardware setup
{
    // Hardware setup should be done here.
    if(RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RAVENCalNoiseReceive::DCVTaskExecute()       // Used to execute a Task
{
    // Basic task attributes
    if(RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    // task start time
    StartTaskTimeTrace();

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRAVENCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    //PortFrequencyStructurelist = *pRAVENCalObj->GetPortList(RF_SOURCE_NOISE, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);


//TODO Fix this for noise
PortFrequencyStructurelist = *pRAVENCalObj->GetPortList(RF_SOURCE_MOD, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP);



    UnsignedS numPinSets = PortFrequencyStructurelist.size();
    RAVEN_TRACE("Noise Receive numPinSets = ",  numPinSets)
    if(numPinSets < 1) throw TaskIncompleteException("Noise Receive Cal Port List Has No Ports");

    if( (AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim ) throw TaskIncompleteException("Noise Receive Auto Cal Loadboard Not Open");

    //Dump the pins and freqs
    if(RavenTrace)
    {
        FloatM1D GenFrequencyArray(8000);
        for( PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin(); PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end(); ++PortFrequencyStructurelistIterator )
        {
            PinM pinMsr = (*PortFrequencyStructurelistIterator).Ports[0];
            IntS GenFrequencyArraySize = (*PortFrequencyStructurelistIterator).FrequencyList.GetSize();
            GenFrequencyArray = (*PortFrequencyStructurelistIterator).FrequencyList;
            pinMsr.Print();
            GenFrequencyArraySize.Print();
            GenFrequencyArray.Print();

            cout << "Cal Freq List  " << endl;
            for( int GenFrequencyIndex = 0; GenFrequencyIndex < GenFrequencyArraySize; GenFrequencyIndex++ )
            {
                cout << GenFrequencyArray[SITE_1][GenFrequencyIndex] << "  ";
            }
            cout << endl;
        }
    }



    RAVEN_TRACE("Getting Char Parameter Selected Port", "")

    bPlotData = false;
    StringS OpvarString = "NOISE_CAL_PLOT";
    if(!GetCharParameter(OpvarString, bPlotData))  cout << "Error Getting char Parameter " << OpvarString   << endl;
    RAVEN_TRACE("bPlotData = ",  bPlotData)

    bRunReceiveCal = true;
    OpvarString = "NOISE_CAL_RECEIVE";
    if(!GetCharParameter("NOISE_CAL_RECEIVE", bRunReceiveCal))  cout << "Error Getting char Parameter " << OpvarString   << endl;
    RAVEN_TRACE("bRunReceiveCal = ",  bRunReceiveCal)

    bRunSourceCal = true;
    OpvarString = "NOISE_CAL_SOURCE";
    if(!GetCharParameter("NOISE_CAL_SOURCE", bRunSourceCal))  cout << "Error Getting char Parameter " << OpvarString   << endl;
    RAVEN_TRACE("bRunSourceCal = ",  bRunSourceCal)


    selectedPort = 0;
    OpvarString = "SELECT_PORT";
    if(!GetCharParameter("SELECT_PORT", selectedPort)) cout << "Error Getting char Parameter " << OpvarString   << endl;
    RAVEN_TRACE("Selected Port = ",  selectedPort)




    if(bRunReceiveCal)
    {
            RAVEN_TRACE("Running Noise Receive Cal", "") 
        RAVEN_TRACE("ResetAll", "") 
        ResetAll();
        TIME.Wait(InitializeDelay);
        // Use generic datalogger
        StringS rfTitle = "RAVENCalNoiseReceive";
        pDatalogger->DLogTestTitle(rfTitle);
        pDatalogger->useRegistry(localRegistry);
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
        RAVENCal_NoiseRecieve();
    }

/*
    if(bRunSourceCal)
    {
        ResetAll();
        StringS rfTitle = "RAVENCalNoiseSource";
        pDatalogger->DLogTestTitle(rfTitle);
        pDatalogger->useRegistry(localRegistry);
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
        RAVENCal_NoiseSource();
    }
    */
    ResetAll();

    // restore cal mode
    pRAVENCalObj->LoadEngineeringCalMode(PreviousCalMode);

    // mark task end time
    EndTaskTimeTrace();
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCalNoiseReceive::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    // restore cal mode
    pRAVENCalObj->LoadEngineeringCalMode(PreviousCalMode);



}

void RAVENCalNoiseReceive::UpdateCharParams()        // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if(RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    bPlotData = false;
    if(!GetCharParameter("NOISE_CAL_PLOT", bPlotData))  cout << "Error Getting char Parameter NOISE_CAL_PLOT"   << endl;
    RAVEN_TRACE("bPlotData = ",  bPlotData)

    bRunReceiveCal = true;
    if(!GetCharParameter("NOISE_CAL_RECEIVE", bRunReceiveCal)) cout << "Error Getting char Parameter NOISE_CAL_RECEIVE"  << endl;
    RAVEN_TRACE("bRunReceiveCal = ",  bRunReceiveCal)

    bRunSourceCal = true;
    if(!GetCharParameter("NOISE_CAL_SOURCE", bRunSourceCal)) cout << "Error Getting char Parameter NOISE_CAL_SOURCE"   << endl;
    RAVEN_TRACE("bRunSourceCal = ",  bRunSourceCal)

    selectedPort = 0;
    if(!GetCharParameter("SELECT_PORT", selectedPort)) cout << "Error Getting char Parameter SELECT_PORT"  << endl;
    RAVEN_TRACE("Selected Port = ",  selectedPort)

}


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//
//                          RAVEN Noise Receive Calibration
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalNoiseReceive::RAVENCal_NoiseRecieve()
{
    double measureLevel = -64.0;  //db //used to set recieve path to highest gain level

    PinM pinMsr;
    PinML  digPin;

    

    FloatM1D GenFrequencyArray(8000);
    UnsignedS GenFrequencyArraySize;
    FloatM2D LB_NoiseCalFactors;
    FloatM2D LBSimData(1, 13);
    LBSimData = 1.0;
    FloatS measureAverage;
    UnsignedS oldNumAverages;

    UnsignedS testID;
    UnsignedS baseTestId = 0;
    UnsignedS numDigits = 4;
   

    struct_Rx_Noise_Cold_Power.name = "RAVEN_Measure_Noise_Cold";
    struct_Rx_Noise_Cold_Power.fileName = "/tmp/Rx_Noise_Cold_Power.csv";
    struct_Rx_Noise_Cold_Power.X_DataLabel = "Frequency";
    struct_Rx_Noise_Cold_Power.X_Data_Size = 0;
    struct_Rx_Noise_Cold_Power.Y_Data_Size = 2;
    struct_Rx_Noise_Cold_Power.BaseTestId = baseTestId + 100000;


    struct_Rx_Noise_Hot_Power.name = "RAVEN_Measure_Noise_Hot";
    struct_Rx_Noise_Hot_Power.fileName = "/tmp/Noise_Hot_Power_50ohm.csv";
    struct_Rx_Noise_Hot_Power.X_DataLabel = "Frequency";
    struct_Rx_Noise_Hot_Power.X_Data_Size = 0;
    struct_Rx_Noise_Hot_Power.Y_Data_Size = 2;
    struct_Rx_Noise_Hot_Power.BaseTestId = baseTestId + 200000;

    struct_Rx_Ycal.name = "RAVEN_Measure_Rx_Ycal";
    struct_Rx_Ycal.fileName = "/tmp/Rx_Ycal.csv";
    struct_Rx_Ycal.X_DataLabel = "Frequency";
    struct_Rx_Ycal.X_Data_Size = 0;
    struct_Rx_Ycal.Y_Data_Size = 2;
    struct_Rx_Ycal.BaseTestId = baseTestId + 300000;

    struct_NFSys.name = "RAVEN_Measure_NFSys";
    struct_NFSys.fileName = "/tmp/ReceiveNoise_NFSys.csv";
    struct_NFSys.X_DataLabel = "Frequency";
    struct_NFSys.X_Data_Size = 0;
    struct_NFSys.Y_Data_Size = 2;
    struct_NFSys.BaseTestId = baseTestId + 400000;


    struct_Receiver_GBW.name = "RAVEN_Measure_GainBW";
    struct_Receiver_GBW.fileName = "/tmp/ReceiveNoise_GainBW.csv";
    struct_Receiver_GBW.X_DataLabel = "Frequency";
    struct_Receiver_GBW.X_Data_Size = 0;
    struct_Receiver_GBW.Y_Data_Size = 2;
    struct_Receiver_GBW.BaseTestId = baseTestId + 500000;

    bool timeTraceLocal = false;


   struct_Rx_Noise_Cold_Power.name = "RAVEN_Measure_Noise_Cold";
   struct_Rx_Noise_Hot_Power.name  = "RAVEN_Measure_Noise_Hot";
   struct_Rx_Ycal.name             = "RAVEN_Measure_Rx_Ycal";
   struct_NFSys.name               = "RAVEN_Measure_NFSys";
   struct_Receiver_GBW.name        = "RAVEN_Measure_GainBW";


//******************************************************************************************************************************

    pDatalogger->DLogSubtitle((char *)"Receive Noise Calibration");

    //Nosie DSP settings
    msrNoiseParams.digNumSamples = 102400;
    msrNoiseParams.digSampleRate = 102.4e6;
    msrNoiseParams.digFilter = 45e6;
    msrNoiseParams.numofAverages = 8;
    msrNoiseParams.receivePath =  RF_RCV_PATH_2;
    msrNoiseParams.receiveLevel = -76;
    msrNoiseParams.frequency = RAVENBase::minFrequency;
    msrNoiseParams.LoOffset = 22.5e6;
    msrNoiseParams.msrFilterType =   RF_FILTER_LOW_PASS;
    msrNoiseParams.msrFilter = 45e6;
    //noise algorithm 
    msrNoiseParams.processHotCold = 0;  //= 0 for just hot or cold. = 1 for both. Use 1 for cal and check 
    msrNoiseParams.startBin = 1;        //start bin for data calc. Bin 0 is DC
    msrNoiseParams.stopBin =msrNoiseParams.digNumSamples/2 -10; //msrNoiseParams.digNumSamples/2 +1 = last bin       
    msrNoiseParams.numSpursToRemove = 0;

    msrNoiseParams.LoOffsetIndex = static_cast<unsigned int>(static_cast<int>(msrNoiseParams.LoOffset[SITE_1] /msrNoiseParams.digSampleRate * msrNoiseParams.digNumSamples)) - msrNoiseParams.startBin;


   FloatS1D LBNoiseOffArray;
   FloatS1D LBNoiseOnArray;
   FloatS1D LB_ENR_Array;
   FloatS1D NS_to_MsrPin_loss;
   FloatS1D Term50Ohm_to_MsrPin_Loss;
   FloatS1D FsysArray;
   FloatM1D frequencyArray;
   IntS frequencyArraySize;
   FloatS1D Rx_Ycal;
   FloatS1D ReceiverGainBandwidth;
   FloatS Fsys;

bool useLBTermination = false;
if (useLBTermination)
   cout<<"Receive Port terminated to 50Ohm Load on the loadboard for cold noise. " <<endl;
else
   cout<<"Receive Port terminated to Noise Source on the loadboard for cold noise. " <<endl;




           //reset muxes and port modules. MSB not reset TODO put MSB reset in here also
    ResetAll();

    UnsignedS MaxDigitizers = RFDIAG.GetNumDIGs();
    UnsignedS pinIndex = 0;
    for( PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin(); PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end(); ++PortFrequencyStructurelistIterator )
    {

        pinMsr = (*PortFrequencyStructurelistIterator).Ports[0];
        msrNoiseParams.msrPin = pinMsr;
        IntS msrPortNum = IntS(GetChanFromPinM(pinMsr));

        frequencyArraySize = (*PortFrequencyStructurelistIterator).FrequencyList.GetSize();
        frequencyArray = (*PortFrequencyStructurelistIterator).FrequencyList;
        
        LBNoiseOffArray.Resize(frequencyArraySize);
        LBNoiseOnArray.Resize(frequencyArraySize);
        FsysArray.Resize(frequencyArraySize);
        LB_ENR_Array.Resize(frequencyArraySize);
        NS_to_MsrPin_loss.Resize(frequencyArraySize);
        Term50Ohm_to_MsrPin_Loss .Resize(frequencyArraySize);
        Rx_Ycal.Resize(frequencyArraySize);
        ReceiverGainBandwidth.Resize(frequencyArraySize);

        for( UnsignedS digitizerIndex = 1; digitizerIndex <= MaxDigitizers; ++digitizerIndex )
        {

            RAVEN_TRACE("Use Nominal Cal Factors", "") 
            RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
            RAVEN_TRACE("Define NoiseSetup", "") 
            RFDIAG.DefineSetup("NoiseSetup", pinMsr, RF_MEASURE, RF_DEFAULT_MODE, digitizerIndex);
            RAVEN_TRACE("Resolve NoiseSetup", "") 
            RFDIAG.ResolveSetup("NoiseSetup");

            if(RFDIAG.GetSetupResolved())
            {
                if(RavenTrace) cout << endl << "Setup Resolved, Msr Pin=" << pinMsr << "\tDigitizer =" << RFDIAG.GetDIGPins(pinMsr) << endl;
                digPin =  RFDIAG.GetDIGPins(pinMsr);


                //GET THE LOADBOARD CAL FACTORS
                if(!using_sim)
                {
                    for( int frequencyIndex = 0; frequencyIndex < frequencyArraySize; frequencyIndex++ )
                    {
                        FloatM1D f(1) ;
                        f = frequencyArray[frequencyIndex];
                        RF.ReadAutoCalLoadBoardFactors(pinMsr, RF_AUTOCAL_NOISE_SOURCE, f, LB_NoiseCalFactors, LBSimData);
                        /*
                        cout<< frequencyArray[frequencyIndex] <<", ";
                        for (int n = 0; n < LB_NoiseCalFactors.GetSize(); ++n) 
                           cout<<LB_NoiseCalFactors[SITE_1][0][n] << ", " ;
                        cout<<endl;
                        */
                        LB_ENR_Array[frequencyIndex] = LB_NoiseCalFactors[SITE_1][0][8];
                        RAVEN_TRACE("LB Noise Source ENR:",  LB_NoiseCalFactors[SITE_1][0][8])
                        NS_to_MsrPin_loss[frequencyIndex]=(1/(pow(LB_NoiseCalFactors[SITE_1][0][2], 2) + pow(LB_NoiseCalFactors[SITE_1][0][3], 2)));


                        //for measureing cold noise 50 Ohm Term
                        RF.ReadAutoCalLoadBoardFactors(pinMsr, RF_AUTOCAL_50OHM, f, LB_NoiseCalFactors, LBSimData);
                        Term50Ohm_to_MsrPin_Loss[frequencyIndex] = (1/(pow(LB_NoiseCalFactors[SITE_1][0][2], 2) + pow(LB_NoiseCalFactors[SITE_1][0][3], 2)));

                        if(RavenTrace) cout << "LB ENR=" << LB_ENR_Array[frequencyIndex] << "\tNS to pin S21 Loss= " << NS_to_MsrPin_loss[frequencyIndex] << "\t50Ohm to pin S21 Loss= " << Term50Ohm_to_MsrPin_Loss[frequencyIndex] <<   endl;
                    }
                }
                else
                {
                    RAVEN_TRACE("Using Sim Data for LB cal factors", "")
                    for( int frequencyIndex = 0; frequencyIndex < frequencyArraySize; frequencyIndex++ )
                    {
                        LB_ENR_Array[frequencyIndex] = 15.0;
                        NS_to_MsrPin_loss[frequencyIndex]= 1.0;
                        Term50Ohm_to_MsrPin_Loss[frequencyIndex] = 1.0;
                    }
                }

                //------------------------------------------------------------------------------------------
                //------------------------------   Cold Measurement  ---------------------------------------
                //------------------------------------------------------------------------------------------
               if (!useLBTermination) 
               {
                   RF.ConnectAutoCalLoadBoard(pinMsr, RF_AUTOCAL_NOISE_SOURCE);
                   RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_OFF);
               }
               else
                  RF.ConnectAutoCalLoadBoard(pinMsr, RF_AUTOCAL_50OHM);


                RFDIAG.ConnectTrigger(pinMsr);
                RF.Prepare();
                TIME.Wait(ALBConnectDelay);

                for( IntS frequencyIndex = 0; frequencyIndex < frequencyArray.GetSize();  ++frequencyIndex )
                {
                    msrNoiseParams.frequency = frequencyArray[SITE_1][frequencyIndex];  
                    msrNoiseParams.plotName = "LBColdNoise.RF_" + CONV.FloatToString( msrNoiseParams.frequency) ;  
                    FloatS measureNoise = MeasureNoise(msrNoiseParams);
                    LBNoiseOffArray[frequencyIndex] = measureNoise;
                    RAVEN_TRACE("DCV Debug:NFSys Noise Off= ",  LBNoiseOffArray[frequencyIndex])
                    if(RavenTrace) std::cout<<"LB Noise Off: " << LBNoiseOffArray[frequencyIndex]   <<endl;
                }

                //------------------------------------------------------------------------------------------
                //------------------------------   Hot Measurement   ---------------------------------------
                //------------------------------------------------------------------------------------------
                RAVEN_TRACE("DCV Debug:NFSys Noise On Mesurement", "")

                RF.ConnectAutoCalLoadBoard(pinMsr, RF_AUTOCAL_NOISE_SOURCE);
                RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_ON);
                TIME.Wait(ALBConnectDelay);
                for( IntS frequencyIndex = 0; frequencyIndex < frequencyArray.GetSize();  ++frequencyIndex )
                {
                    msrNoiseParams.frequency = frequencyArray[SITE_1][frequencyIndex];
                    msrNoiseParams.plotName = "LBHotNoise.RF_" + CONV.FloatToString( msrNoiseParams.frequency) ;  
                    FloatS measureNoise = MeasureNoise(msrNoiseParams);
                    LBNoiseOnArray[frequencyIndex] = measureNoise;
                    RAVEN_TRACE("DCV Debug:NFSys Noise On= ",  LBNoiseOnArray[frequencyIndex])
                    if(RavenTrace)  std::cout<<"LB Noise On: " << LBNoiseOnArray[frequencyIndex]   <<endl;
                }
                RF.SetAutoCalLoadBoardNoiseSource(RF_NOISE_OFF);
                DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);





                //------------------------------------------------------------------------------------------
                //------------------------------    CALCULATIONS     ---------------------------------------
                //------------------------------------------------------------------------------------------
                struct_Rx_Noise_Cold_Power.X_Data_Size = 0;
                struct_Rx_Noise_Hot_Power.X_Data_Size = 0;
                struct_Rx_Ycal.X_Data_Size = 0;
                struct_NFSys.X_Data_Size = 0;
                struct_Receiver_GBW.X_Data_Size = 0;
                for( int frequencyIndex = 0; frequencyIndex < frequencyArray.GetSize(); frequencyIndex++ )
                {
                   if (!useLBTermination)
                   {
                      //Calculations
                      Rx_Ycal[frequencyIndex] = LBNoiseOnArray[frequencyIndex] / LBNoiseOffArray[frequencyIndex];
                      if(Rx_Ycal[frequencyIndex] == 1)    //avoid divide by zero
                          Fsys = 1e21;
                      else Fsys  = LB_ENR_Array[frequencyIndex] / (NS_to_MsrPin_loss[frequencyIndex] * (Rx_Ycal[frequencyIndex] - 1.0));
                   }
                   else  //Using 50 Ohm Load on LB for termination
                  {
                      //Calculations
                      Rx_Ycal[frequencyIndex] = (LBNoiseOnArray[frequencyIndex] ) / (LBNoiseOffArray[frequencyIndex] );
                      if(Rx_Ycal[frequencyIndex] == 1)    //avoid divide by zero
                          Fsys = 1e21;
                      else Fsys  = LB_ENR_Array[frequencyIndex] / (NS_to_MsrPin_loss[frequencyIndex] * (Rx_Ycal[frequencyIndex] - 1.0));
                   }








                   FloatS Fsysdb = 10 * log10(Fsys);
                   FsysArray[frequencyIndex] = 10 * log10(Fsys);








                   //Reciever GBW 
                    FloatS Te = 290.0 * (Fsys - 1.0);
                   FloatS Receiver_kB_cold = LBNoiseOffArray[frequencyIndex] / (Te + 290.0);    // Derive kB from the cold noise measurement
                   FloatS Receiver_kB_hot = LBNoiseOnArray[frequencyIndex] / ( 290.0 * (LB_ENR_Array[frequencyIndex] + (Fsys - 1.0)) );     // Derive kB from the hot noise measurement  (should be the same as from cold noise)
                   ReceiverGainBandwidth[frequencyIndex] = Receiver_kB_cold;

                   if(RavenTrace) cout << "RxYCal: " << Rx_Ycal[frequencyIndex]   <<"\tFSysDB: " << FsysArray[frequencyIndex] << "\tNoise Cold: " << LBNoiseOffArray[frequencyIndex] << "\tHot Noise: " << LBNoiseOnArray[frequencyIndex] <<"\tGBw: " << ReceiverGainBandwidth  <<endl;



                //------------------------------------------------------------------------------------------
                //------------------------------   Dlog Measurement  ---------------------------------------
                //------------------------------------------------------------------------------------------
                    RAVEN_TRACE("Calculate Test ID", "")
                    testID  = struct_Rx_Noise_Cold_Power.BaseTestId  + int(frequencyArray[SITE_1][frequencyIndex] / 1e6);
                    //GetTaskLimits (struct_Rx_Noise_Cold_Power.name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);

                    digPin =  RFDIAG.GetDIGPins(pinMsr);
                    FloatS ExTarget, LoTarget, HiTarget;
                    BoolS rtnBool;
                    StringS  limitString;
                    StringS digInfoString;
                    GetDigitizerInfoString(pinMsr, digInfoString);
                    limitString = struct_Rx_Noise_Cold_Power.name;
                    FloatS limitLow,limitTarget,limitHigh;
                    StringS commentString;

                    RAVEN_TRACE("GetPWLTaskLimits for ", limitString)
                    rtnBool = GetPWLTaskLimits(struct_Rx_Noise_Cold_Power.name, frequencyArray[SITE_1][frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    struct_Rx_Noise_Cold_Power.Y_Data[struct_Rx_Noise_Cold_Power.X_Data_Size][0] = 0.0;
                    struct_Rx_Noise_Cold_Power.Y_Data[struct_Rx_Noise_Cold_Power.X_Data_Size][1] = limitHigh;
                    RAVEN_TRACE("Print comment String", "")
                    IO.Print(commentString, "\t%s,Msr Pin %s,%s ,Freq %.4eHz", struct_Rx_Noise_Cold_Power.name, pinMsr.GetName(), digInfoString, FloatS(frequencyArray[SITE_1][frequencyIndex]));
                    DlogBool &= pDatalogger->DLog(testID, pinMsr,  LBNoiseOffArray[frequencyIndex],  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_WATT,  commentString, numDigits);
                    struct_Rx_Noise_Cold_Power.Y_Data[struct_Rx_Noise_Cold_Power.X_Data_Size][struct_Rx_Noise_Cold_Power.Y_Data_Size] = LBNoiseOffArray[frequencyIndex];
                    struct_Rx_Noise_Cold_Power.X_Data[struct_Rx_Noise_Cold_Power.X_Data_Size] = frequencyArray[SITE_1][frequencyIndex];
                    struct_Rx_Noise_Cold_Power.X_Data_Size++;


                    testID  = struct_Rx_Noise_Hot_Power.BaseTestId  + int(frequencyArray[SITE_1][frequencyIndex] / 1e6);
                    rtnBool = GetPWLTaskLimits(struct_Rx_Noise_Hot_Power.name, frequencyArray[SITE_1][frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    struct_Rx_Noise_Hot_Power.Y_Data[struct_Rx_Noise_Hot_Power.X_Data_Size][0] = 0.0;
                    struct_Rx_Noise_Hot_Power.Y_Data[struct_Rx_Noise_Hot_Power.X_Data_Size][1] = limitHigh;
                    IO.Print(commentString, "\t%s, Msr Pin %s,Digitizer %s ,Freq %.4eHz", struct_Rx_Noise_Hot_Power.name, pinMsr.GetName(), digInfoString, FloatS(frequencyArray[SITE_1][frequencyIndex]));
                    DlogBool &= pDatalogger->DLog(testID, pinMsr,  LBNoiseOnArray[frequencyIndex],  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_WATT,  commentString, numDigits);
                    struct_Rx_Noise_Hot_Power.Y_Data[struct_Rx_Noise_Hot_Power.X_Data_Size][struct_Rx_Noise_Hot_Power.Y_Data_Size] = LBNoiseOnArray[frequencyIndex];
                    struct_Rx_Noise_Hot_Power.X_Data[struct_Rx_Noise_Hot_Power.X_Data_Size] = frequencyArray[SITE_1][frequencyIndex];
                    struct_Rx_Noise_Hot_Power.X_Data_Size++;



                    testID  = struct_Rx_Ycal.BaseTestId  + int(frequencyArray[SITE_1][frequencyIndex] / 1e6);
                    //GetTaskLimits (struct_Rx_Ycal.name, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                    rtnBool = GetPWLTaskLimits(struct_Rx_Ycal.name, frequencyArray[SITE_1][frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    struct_Rx_Ycal.Y_Data[struct_Rx_Ycal.X_Data_Size][0] = limitLow;
                    struct_Rx_Ycal.Y_Data[struct_Rx_Ycal.X_Data_Size][1] = limitHigh;
                    IO.Print(commentString, "\t%s, Msr Pin %s,Digitizer %s ,Freq %.4eHz", struct_Rx_Ycal.name, pinMsr.GetName(), digInfoString,FloatS(frequencyArray[SITE_1][frequencyIndex]));
                    DlogBool &= pDatalogger->DLog(testID, pinMsr,  Rx_Ycal[frequencyIndex],  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_NONE,  commentString, numDigits);
                    struct_Rx_Ycal.Y_Data[struct_Rx_Ycal.X_Data_Size][struct_Rx_Ycal.Y_Data_Size] = Rx_Ycal[frequencyIndex];
                    struct_Rx_Ycal.X_Data[struct_Rx_Ycal.X_Data_Size] = frequencyArray[SITE_1][frequencyIndex];
                    struct_Rx_Ycal.X_Data_Size++;


                    testID  = struct_NFSys.BaseTestId  + int(frequencyArray[SITE_1][frequencyIndex] / 1e6);
                    IO.Print(commentString, "\t%s, Msr Pin %s,Digitizer %s ,Freq %.4eHz", struct_NFSys.name, pinMsr.GetName(), digInfoString, FloatS(frequencyArray[SITE_1][frequencyIndex]));
                    rtnBool = GetPWLTaskLimits(struct_NFSys.name, frequencyArray[SITE_1][frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    struct_NFSys.Y_Data[struct_NFSys.X_Data_Size][0] = limitLow;
                    struct_NFSys.Y_Data[struct_NFSys.X_Data_Size][1] = limitHigh;
                    DlogBool &= pDatalogger->DLog(testID, pinMsr,  FsysArray[frequencyIndex],  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_DB,  commentString, numDigits);
                    struct_NFSys.Y_Data[struct_NFSys.X_Data_Size][struct_NFSys.Y_Data_Size] = FsysArray[frequencyIndex];
                    struct_NFSys.X_Data[struct_NFSys.X_Data_Size] = frequencyArray[SITE_1][frequencyIndex];
                    struct_NFSys.X_Data_Size++;


                    testID  = struct_Receiver_GBW.BaseTestId  + int(frequencyArray[SITE_1][frequencyIndex] / 1e6);
                    rtnBool = GetPWLTaskLimits(struct_Receiver_GBW.name, frequencyArray[SITE_1][frequencyIndex], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                    struct_Receiver_GBW.Y_Data[struct_Receiver_GBW.X_Data_Size][0] = 0.0;
                    struct_Receiver_GBW.Y_Data[struct_Receiver_GBW.X_Data_Size][1] = limitHigh;
                    IO.Print(commentString, "\t%s, Msr Pin %s,Digitizer %s ,Freq %.4eHz", struct_Receiver_GBW.name, pinMsr.GetName(), digInfoString, FloatS(frequencyArray[SITE_1][frequencyIndex]));
                    DlogBool &= pDatalogger->DLog(testID, pinMsr,  ReceiverGainBandwidth[frequencyIndex],  limitTarget,  limitLow, limitHigh, DLOG_SCALE_AUTO,  DLOG_UNIT_WATT,  commentString, numDigits);
                    struct_Receiver_GBW.Y_Data[struct_Receiver_GBW.X_Data_Size][struct_Receiver_GBW.Y_Data_Size] = ReceiverGainBandwidth[frequencyIndex];
                    struct_Receiver_GBW.X_Data[struct_Receiver_GBW.X_Data_Size] = frequencyArray[SITE_1][frequencyIndex];
                    struct_Receiver_GBW.X_Data_Size++;

                    pDatalogger->DLogTestMessage(0, "\n");




                   //------------------------------------------------------------------------------------------
                   //-------------------------------   Set Cal Factors ------------------------------- ---------
                   //------------------------------------------------------------------------------------------

                    static std::vector<double> CalFactorArray;
                    CalFactorArray.clear();
                    CalFactorArray.push_back(LBNoiseOffArray[frequencyIndex]);
                    CalFactorArray.push_back(ReceiverGainBandwidth[frequencyIndex]);    
                    CalFactorArray.push_back(Rx_Ycal[frequencyIndex]);
                    CalFactorArray.push_back(FsysArray[frequencyIndex]);


                    if(RavenTrace)  
                    {
                        cout << "Saving CalFactor Cold Noise: "<<    CalFactorArray[0]  <<  endl;
                        cout << "Saving CalFactor GBW: "<<   CalFactorArray[1]  <<  endl;
                        cout << "Saving CalFactor RxYcal: "<<   CalFactorArray[2]  <<  endl;
                        cout << "Saving CalFactor NFsys: "<<   CalFactorArray[3]  <<  endl;
                    }

                    int msrPortNum = GetChanFromPinM(pinMsr); 
                    double f = frequencyArray[SITE_1][frequencyIndex];
//TODO Fix
int digPortNum =1;
                    if(RavenTrace)  cout<<"Saving cal Data. Measure port number: " << msrPortNum << "\tDig Port Num: " <<  digPortNum  <<"\tFrequncynd: "<< f  <<endl;
//TODO Fix the factor type
                    pRAVENCalObj->Set(RFFactorTypeS(9),msrPortNum ,digPortNum,0,0,0,0,0,0, f,CalFactorArray);

                } //For freq index

                StringS digInfoString;
                GetDigitizerInfoString(pinMsr, digInfoString);
                StringS tempString;
                struct_Rx_Noise_Cold_Power.Y_DataLabels[0] = "Low Limit";
                struct_Rx_Noise_Cold_Power.Y_DataLabels[1] = "High Limit";
                IO.Print(tempString, "%s %s", pinMsr.GetName(), digInfoString);
                struct_Rx_Noise_Cold_Power.Y_DataLabels[struct_Rx_Noise_Cold_Power.Y_Data_Size] = tempString;
                struct_Rx_Noise_Cold_Power.Y_Data_Size++;

                struct_Rx_Noise_Hot_Power.Y_DataLabels[0] = "Low Limit";
                struct_Rx_Noise_Hot_Power.Y_DataLabels[1] = "High Limit";
                IO.Print(tempString, "%s %s", pinMsr.GetName(), digInfoString);
                struct_Rx_Noise_Hot_Power.Y_DataLabels[struct_Rx_Noise_Hot_Power.Y_Data_Size] = tempString;
                struct_Rx_Noise_Hot_Power.Y_Data_Size++;

                struct_Rx_Ycal.Y_DataLabels[0] = "Low Limit";
                struct_Rx_Ycal.Y_DataLabels[1] = "High Limit";
                IO.Print(tempString, "%s %s", pinMsr.GetName(), digInfoString);
                struct_Rx_Ycal.Y_DataLabels[struct_Rx_Ycal.Y_Data_Size] = tempString;
                struct_Rx_Ycal.Y_Data_Size++;

                struct_NFSys.Y_DataLabels[0] = "Low Limit";
                struct_NFSys.Y_DataLabels[1] = "High Limit";
                IO.Print(tempString, "%s %s", pinMsr.GetName(), digInfoString);
                struct_NFSys.Y_DataLabels[struct_NFSys.Y_Data_Size] = tempString;
                struct_NFSys.Y_Data_Size++;

                struct_Receiver_GBW.Y_DataLabels[0] = "Low Limit";
                struct_Receiver_GBW.Y_DataLabels[1] = "High Limit";
                IO.Print(tempString, "%s %s", pinMsr.GetName(), digInfoString);
                struct_Receiver_GBW.Y_DataLabels[struct_Receiver_GBW.Y_Data_Size] = tempString;
                struct_Receiver_GBW.Y_Data_Size++;

            } //If resolve setup
        } //For digitizer
        ++pinIndex;
    } //For Pin index

    if(bPlotData == true)
    {
        PlotData(&struct_Rx_Noise_Cold_Power, "Hz", "Watts");
        PlotData(&struct_Rx_Noise_Hot_Power, "Hz", "Watts");
        PlotData(&struct_Rx_Ycal, "Hz", "");
        PlotData(&struct_NFSys, "Hz", "dB");
        PlotData(&struct_Receiver_GBW, "Hz", "");

    }

} // end RAVENCal_NoiseRecieve





void RAVENCalNoiseReceive::RAVENCal_NoiseSource()
{

    FloatS measureLevel = -64.0;  //db //used to set recieve path to highest gain level
    FloatS MAXFreq = 14.7e9;
    PinM pinMsr, pinSrc;
    PinM lastPin = "RAVEN_31";
    PinML  DigPin;

    FloatS1D receiverFsys;
    FloatS1D pinSrc_pinMsr_LB_loss;
    FloatS1D PortNoiseOffArray;
    FloatS1D PortNoiseOnArray;

    FloatM1D frequencyArray(8000);
    UnsignedS GenFrequencyArraySize;

    IntS baseTestId =0;

    Struct_SOURCE_NOISE_ENRrx_TCT0.name = "RAVEN_SOURCE_NOISE_ENR_Rx";
    Struct_SOURCE_NOISE_ENRrx_TCT0.fileName = "/tmp/RAVEN_SOURCE_NOISE_ENR_Rx.csv";
    Struct_SOURCE_NOISE_ENRrx_TCT0.X_DataLabel = "Frequency";
    Struct_SOURCE_NOISE_ENRrx_TCT0.X_Data_Size = 0;
    Struct_SOURCE_NOISE_ENRrx_TCT0.Y_Data_Size = 2;
    Struct_SOURCE_NOISE_ENRrx_TCT0.BaseTestId = baseTestId + 100000;

    Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.name = "RAVEN_SOURCE_ENR_SOURCE_Port_dB";
    Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.fileName = "/tmp/ENR_SOURCE_Port_dB.csv";
    Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_DataLabel = "Frequency";
    Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size = 0;
    Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data_Size = 0;
    Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.BaseTestId = baseTestId + 200000;

    Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.name = "RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA";
    Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.fileName = "/tmp/RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.csv";
    Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.X_DataLabel = "Frequency";
    Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size = 0;
    Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data_Size = 2;
    Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.BaseTestId = baseTestId + 300000;

    Struct_Noise_Hot_Power.name = "RAVEN_SOURCE_NOISE_HOT";
    Struct_Noise_Hot_Power.fileName = "/tmp/RAVEN_SOURCE_NOISE_HOT.csv";
    Struct_Noise_Hot_Power.X_DataLabel = "Frequency";
    Struct_Noise_Hot_Power.X_Data_Size = 0;
    Struct_Noise_Hot_Power.Y_Data_Size = 2;
    Struct_Noise_Hot_Power.BaseTestId = baseTestId + 400000;

    Struct_Noise_Cold_Power.name = "RAVEN_SOURCE_NOISE_COLD";
    Struct_Noise_Cold_Power.fileName = "/tmp/RAVEN_SOURCE_NOISE_COLD.csv";
    Struct_Noise_Cold_Power.X_DataLabel = "Frequency";
    Struct_Noise_Cold_Power.X_Data_Size = 0;
    Struct_Noise_Cold_Power.Y_Data_Size = 2;
    Struct_Noise_Cold_Power.BaseTestId = baseTestId + 500000;

    Struct_YRX.name = "RAVEN_Source_YRX";
    Struct_YRX.fileName = "/tmp/RAVEN_Source_YRX.csv";
    Struct_YRX.X_DataLabel = "Frequency";
    Struct_YRX.X_Data_Size = 0;
    Struct_YRX.Y_Data_Size = 2;
    Struct_YRX.BaseTestId = baseTestId + 600000;


   Struct_SOURCE_NOISE_ENRrx_TCT0.name = "RAVEN_SOURCE_NOISE_ENR_Rx";
   Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.name = "RAVEN_SOURCE_ENR_SOURCE_Port_dB";
   Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.name = "RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA";
   Struct_Noise_Hot_Power.name = "RAVEN_SOURCE_NOISE_HOT";
   Struct_Noise_Cold_Power.name = "RAVEN_SOURCE_NOISE_COLD";
   Struct_YRX.name = "RAVEN_Source_YRX";


//******************************************************************************************************************************


    PortFrequencyStructurelist = *pRAVENCalObj->GetPortList(RF_SOURCE_NOISE, RF_AUTOCAL_NOISE_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);
    UnsignedS numPinSets = PortFrequencyStructurelist.size();
    RAVEN_TRACE("Noise Source numPinSets = ",  numPinSets)
    if(numPinSets < 1) throw TaskIncompleteException("Noise Source Port List Has No Ports");

    for( PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin(); PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end(); ++PortFrequencyStructurelistIterator )
    {
        RF.Initialize();    
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

        pinSrc = (*PortFrequencyStructurelistIterator).Ports[0];
        pinMsr =  (*PortFrequencyStructurelistIterator).PairedPort[0];


        GenFrequencyArraySize = (*PortFrequencyStructurelistIterator).FrequencyList.GetSize();
        frequencyArray = (*PortFrequencyStructurelistIterator).FrequencyList;




        //TODO Put Digitizer Loop here
        UnsignedS digitizerIndex = 1;
        RF.DefineSetup("SourceNoiseSetup", pinSrc, RF_SOURCE_NOISE);
        RFDIAG.DefineSetup("SourceNoiseSetup", pinMsr, RF_MEASURE, RF_DEFAULT_MODE, digitizerIndex);
        RFDIAG.ResolveSetup("SourceNoiseSetup");
        if(RFDIAG.GetSetupResolved())     //if a valid Setup
        {
            if(RavenTrace) cout << endl << "Setup Resolved, Msr Pin=" << pinMsr << "/tDigitizer =" << RFDIAG.GetDIGPins(pinMsr) << endl;

            Struct_SOURCE_NOISE_ENRrx_TCT0.X_Data_Size = 0;
            Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size = 0;
            Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size = 0;
            Struct_Noise_Hot_Power.X_Data_Size = 0;
            Struct_Noise_Cold_Power.X_Data_Size = 0;
            Struct_YRX.X_Data_Size = 0;

            DigPin =  RFDIAG.GetDIGPins(pinMsr);



                //------------------------------------------------------------------------------------------
                //------------------------------   Get LB and Receiver Cal Factors  ------------------------
                //------------------------------------------------------------------------------------------

            //Get Relevant calfactors LB and Receiverr
            for( UnsignedS frequencyIndex = 0; frequencyIndex < GenFrequencyArraySize; ++frequencyIndex )
            {
    FloatM1D LB_NoiseCalFactors;
    FloatM1D LBSimData;
    LBSimData = 1;



               //LB cal factors
               RF.ReadAutoCalLoadBoardFactors(pinSrc, pinMsr, RF_AUTOCAL_THRU, frequencyArray[SITE_1][frequencyIndex], LB_NoiseCalFactors, LBSimData);
               pinSrc_pinMsr_LB_loss[frequencyIndex] = 1/(FloatS(pow(LB_NoiseCalFactors[SITE_1][2], 2) + pow(LB_NoiseCalFactors[SITE_1][3], 2)));

               //Receive port calfactors
//TODO Fix the factor type
               //Receiver NFSys. msrPin and digPins need to be 1 based port numbers


               RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)(9);
               IntS msrPortNum = GetChanFromPinM(pinMsr); 
               IntS digIndexNumber = 1;
               double  *MeasureCalfactors;
               MeasureCalfactors = pRAVENCalObj->Get(factorTypeS, msrPortNum,digIndexNumber,0,0,0,0,0,0,frequencyArray[SITE_1][frequencyIndex]);

//** TODO should not have to do this both F an NF are returned.
               receiverFsys[frequencyIndex] = pow(10.0, MeasureCalfactors[3] / 10.0);

               cout<<"Cal Factors. LB Loss: " << pinSrc_pinMsr_LB_loss[frequencyIndex]  <<"\tReceiver Fsys: " << receiverFsys[frequencyIndex] << "\tNFsys(dB): " << MeasureCalfactors[3] << endl;   


            }//Get LB and Receiver Cal Factors




          //Make the loadboard connection
          RF.ConnectAutoCalLoadBoard(pinSrc, pinMsr, RF_AUTOCAL_THRU);

          //------------------------------------------------------------------------------------------
          //------------------------------   Cold Measurement  ---------------------------------------
          //------------------------------------------------------------------------------------------
            RF.SetSourceNoise(pinSrc, msrNoiseParams.frequency);
            RF.SetNoiseSource(pinSrc, RF_NOISE_OFF);
            RFDIAG.ConnectTrigger(pinMsr);
            RF.Prepare();
            TIME.Wait(ALBConnectDelay);

            for( IntS frequencyIndex = 0; frequencyIndex < frequencyArray.GetSize();  ++frequencyIndex )
            {
                msrNoiseParams.frequency = frequencyArray[SITE_1][frequencyIndex];  
                msrNoiseParams.plotName = "LBColdNoise.RF_" + CONV.FloatToString( msrNoiseParams.frequency) ;  
                FloatS measureNoise = MeasureNoise(msrNoiseParams);
                PortNoiseOffArray[frequencyIndex] = measureNoise;
                if(RavenTrace) std::cout<<"LB Noise Off: " << PortNoiseOffArray[frequencyIndex]   <<endl;
            }



            //------------------------------------------------------------------------------------------
            //------------------------------   Hot Measurement   ---------------------------------------
            //------------------------------------------------------------------------------------------
                    RF.SetNoiseSource(pinSrc, RF_NOISE_ON);
            TIME.Wait(ALBConnectDelay);


//***** TODO This needs to go in the mesureNoise Function one of these 
            //RFDIAG.SetPortRcvIF(sourceBrick,  SourceModule, UTL_VOID, NoiseIFdsaValue, RF_PORT_FILTER_LP_45MHZ);
            // RFDIAG.SetPortOutputDSA(pinSrc, DSAValue);


            for( IntS frequencyIndex = 0; frequencyIndex < frequencyArray.GetSize();  ++frequencyIndex )
            {
                msrNoiseParams.frequency = frequencyArray[SITE_1][frequencyIndex];
                msrNoiseParams.plotName = "LBHotNoise.RF_" + CONV.FloatToString( msrNoiseParams.frequency) ;  
                FloatS measureNoise = MeasureNoise(msrNoiseParams);
                PortNoiseOnArray[frequencyIndex] = measureNoise;
                if(RavenTrace)  std::cout<<"LB Noise On: " << PortNoiseOnArray[frequencyIndex]   <<endl;
            }
            DSP.DisconnectTrigger(RFDIAG.GetDIGPins(pinMsr), DSP_TRIGGER_START);
            RF.SetNoiseSource(pinSrc, RF_NOISE_OFF);

























            for( UnsignedS frequencyIndex = 0; frequencyIndex < GenFrequencyArraySize; ++frequencyIndex )
            {





























                    //------------------------------------------------------------------------------------------
                    //-----------------------------      CALCULATIONS    ---------------------------------------
                    //------------------------------------------------------------------------------------------
                    
                    //    Yrx = Nc/(RxNocal/Lp) 					Equation (10)
                    //    Fsys = ENRrx /(Yrx-1)                   Equation (11)
                    //    ENRrx = (Tc/T0-1) = (Fsys*(Yrx-1)) 		Equation (12)
                    //    ENRp = Lp*Fsys*(Yp-1)+Yp*(Tc/T0 - 1)    Equation (15)

                    // Get Modified System Noise Factor:
                    FloatS  Fsys_wALB = pinSrc_pinMsr_LB_loss[frequencyIndex] * receiverFsys[frequencyIndex];

                    FloatS Yport = PortNoiseOnArray[frequencyIndex] / PortNoiseOffArray[frequencyIndex];

                    FloatS ENRsourceport = Fsys_wALB * (Yport - 1);

                    FloatS RAVEN_SOURCE_NOISE_ENR_Port_dB  = 10 * log10(ENRsourceport + 1.0e-21);











                    //------------------------------------------------------------------------------------------
                    //-------------------------------------      dLog    ---------------------------------------
                    //------------------------------------------------------------------------------------------

/*
                        StringS commentString;
                        FloatS ExTarget, LoTarget, HiTarget;
                        BoolS rtnBool;
                        IntS numDigits = 4;
                            FloatS limitTarget, limitLow, limitHigh;
                        UnsignedS baseTestId = 10000000;
                         UnsignedS testID;


                        testID  = Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.BaseTestId  + int(GenFrequencyArray[SITE_1][frequencyIndex] / 1e6);
                        rtnBool = GetPWLTaskLimits(Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                        Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data[Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size][0] = limitLow;
                        Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data[Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size][1] = limitHigh;
                        IO.Print(commentString, "\t%s,Src Pin %s , Msr Pin %s,Digitizer %s ,Freq %.4eHz", Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.name, pinSrc.GetName(), pinMsr.GetName(), DigPin[0].GetName(), Frequency);
                        DlogBool &= pDatalogger->DLog(testID, pinSrc,  RAVEN_SOURCE_NOISE_ENR_Port_dB,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits);
                        Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data[Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size][Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data_Size] = RAVEN_SOURCE_NOISE_ENR_Port_dB;
                        Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data[Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size] = GenFrequencyArray[SITE_1][frequencyIndex];
                        Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.X_Data_Size++;


frequencyIndex
                        testID  = Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.BaseTestId  + int(GenFrequencyArray[SITE_1][frequencyIndex] / 1e6);
                        rtnBool = GetPWLTaskLimits(Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                        Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data[Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size][0] = limitLow;
                        Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data[Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size][1] = limitHigh;
                        IO.Print(commentString, "\t%s,Src Pin %s , Msr Pin %s,Digitizer %s ,Freq %.4eHz", Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.name, pinSrc.GetName(), pinMsr.GetName(), DigPin[0].GetName(), Frequency);
                        DlogBool &= pDatalogger->DLog(testID, pinSrc,  RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits);
                        Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data[Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size][Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data_Size] = RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA;
                        Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data[Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size] = GenFrequencyArray[SITE_1][frequencyIndex];
                        Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.X_Data_Size++;





frequencyIndex
                        testID  = Struct_Noise_Hot_Power.BaseTestId  + int(GenFrequencyArray[SITE_1][frequencyIndex] / 1e6);
                        rtnBool = GetPWLTaskLimits(Struct_Noise_Hot_Power.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                        Struct_Noise_Hot_Power.Y_Data[Struct_Noise_Hot_Power.X_Data_Size][0] = 0.0;
                        Struct_Noise_Hot_Power.Y_Data[Struct_Noise_Hot_Power.X_Data_Size][1] = limitHigh;
                        IO.Print(commentString, "\t%s,Src Pin %s , Msr Pin %s,Digitizer %s ,Freq %.4eHz", Struct_Noise_Hot_Power.name, pinSrc.GetName(), pinMsr.GetName(), DigPin[0].GetName(), Frequency);
                        DlogBool &= pDatalogger->DLog(testID, pinSrc,  Noise_Hot_Power,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_PICO,  DLOG_UNIT_WATT,  commentString, numDigits);
                        Struct_Noise_Hot_Power.Y_Data[Struct_Noise_Hot_Power.X_Data_Size][Struct_Noise_Hot_Power.Y_Data_Size] = Noise_Hot_Power;
                        Struct_Noise_Hot_Power.X_Data[Struct_Noise_Hot_Power.X_Data_Size] = GenFrequencyArray[SITE_1][frequencyIndex];
                        Struct_Noise_Hot_Power.X_Data_Size++;

                        testID  = Struct_Noise_Cold_Power.BaseTestId  + int(GenFrequencyArray[SITE_1][frequencyIndex] / 1e6);
                        rtnBool = GetPWLTaskLimits(Struct_Noise_Cold_Power.name, Frequency[SITE_1][0], limitTarget, limitLow, limitHigh, ExTarget, LoTarget, HiTarget);
                        Struct_Noise_Cold_Power.Y_Data[Struct_Noise_Cold_Power.X_Data_Size][0] = 0.0;
                        Struct_Noise_Cold_Power.Y_Data[Struct_Noise_Cold_Power.X_Data_Size][1] = limitHigh;
                        IO.Print(commentString, "\t%s,Src Pin %s , Msr Pin %s,Digitizer %s ,Freq %.4eHz", Struct_Noise_Cold_Power.name, pinSrc.GetName(), pinMsr.GetName(), DigPin[0].GetName(), Frequency);
                        DlogBool &= pDatalogger->DLog(testID, pinSrc,  Noise_Cold_Power,  limitTarget,  limitLow, limitHigh, DLOG_SCALE_PICO,  DLOG_UNIT_WATT,  commentString, numDigits);
                        Struct_Noise_Cold_Power.Y_Data[Struct_Noise_Cold_Power.X_Data_Size][Struct_Noise_Cold_Power.Y_Data_Size] = Noise_Cold_Power;
                        Struct_Noise_Cold_Power.X_Data[Struct_Noise_Cold_Power.X_Data_Size] = GenFrequencyArray[SITE_1][frequencyIndex];
                        Struct_Noise_Cold_Power.X_Data_Size++;


                        CalFactorArray.Resize(1, 2);
                        FloatM1D TempFreqArray(1);
                        TempFreqArray[SITE_1][0] = GenFrequencyArray[SITE_1][frequencyIndex];
                        CalFactorArray[SITE_1][0][0] = Noise_Cold_Power;
                        CalFactorArray[SITE_1][0][1] = Noise_Hot_Power;
//TODO FIX                        pRAVENCalObj->Set(RAVEN_NOISE_SOURCE_AND_MEASURE,    pinSrc,   pinMsr,   DigPin,     TempFreqArray,     CalFactorArray);

                        CalFactorArray.Resize(1, 3);
                        CalFactorArray[SITE_1][0][0] = RAVEN_SOURCE_NOISE_ENR_Port_dB;
                        CalFactorArray[SITE_1][0][1] = RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA;
//TODO FIX                        pRAVENCalObj->Set(RAVEN_NOISE_SOURCE,    pinSrc,  TempFreqArray, CalFactorArray);






                pDatalogger->DLogTestMessage(0, "\n");
 */
 
 
 
 
 
            } //For carrier frequency










            StringS tempString;
            Struct_SOURCE_NOISE_ENRrx_TCT0.Y_DataLabels[0] = "Low Limit";
            Struct_SOURCE_NOISE_ENRrx_TCT0.Y_DataLabels[1] = "High Limit";
            IO.Print(tempString, "%s %s", pinMsr.GetName(), DigPin.GetName());
            Struct_SOURCE_NOISE_ENRrx_TCT0.Y_DataLabels[Struct_SOURCE_NOISE_ENRrx_TCT0.Y_Data_Size] = tempString;
            Struct_SOURCE_NOISE_ENRrx_TCT0.Y_Data_Size++;

            IO.Print(tempString, "%s %s", pinMsr.GetName(), DigPin.GetName());
            Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_DataLabels[0] = "Low Limit";
            Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_DataLabels[1] = "High Limit";
            Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_DataLabels[Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data_Size] = tempString;
            Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB.Y_Data_Size++;

            IO.Print(tempString, "%s %s", pinMsr.GetName(), DigPin.GetName());
            Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.Y_DataLabels[0] = "Low Limit";
            Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.Y_DataLabels[1] = "High Limit";
            Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.Y_DataLabels[Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data_Size] = tempString;
            Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA.Y_Data_Size++;


            IO.Print(tempString, "%s %s", pinMsr.GetName(), DigPin.GetName());
            Struct_Noise_Hot_Power.Y_DataLabels[0] = "Low Limit";
            Struct_Noise_Hot_Power.Y_DataLabels[1] = "High Limit";
            Struct_Noise_Hot_Power.Y_DataLabels[Struct_Noise_Hot_Power.Y_Data_Size] = tempString;
            Struct_Noise_Hot_Power.Y_Data_Size++;

            IO.Print(tempString, "%s %s", pinMsr.GetName(), DigPin.GetName());
            Struct_Noise_Cold_Power.Y_DataLabels[0] = "Low Limit";
            Struct_Noise_Cold_Power.Y_DataLabels[1] = "High Limit";
            Struct_Noise_Cold_Power.Y_DataLabels[Struct_Noise_Cold_Power.Y_Data_Size] = tempString;
            Struct_Noise_Cold_Power.Y_Data_Size++;

            IO.Print(tempString, "%s %s", pinMsr.GetName(), DigPin.GetName());
            Struct_YRX.Y_DataLabels[0] = "Low Limit";
            Struct_YRX.Y_DataLabels[1] = "High Limit";
            Struct_YRX.Y_DataLabels[Struct_YRX.Y_Data_Size] = tempString;
            Struct_YRX.Y_Data_Size++;

        } //if resolve setup
    } //for Pin index


    pRAVENCalObj->Save(false);  //done in cleanup
    if(bPlotData == true)
    {
        RAVEN_TRACE("Plotting Struct_SOURCE_NOISE_ENRrx_TCT0 ", "")
        //      PlotData(&Struct_SOURCE_NOISE_ENRrx_TCT0,"Hz","");
        RAVEN_TRACE("Plotting Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB ", "")
        PlotData(&Struct_RAVEN_SOURCE_NOISE_ENR_SOURCE_Port_dB, "Hz", "dB");
        RAVEN_TRACE("Plotting Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA ", "")
        PlotData(&Struct_RAVEN_SOURCE_NOISE_SOURCE_PORT_DSA, "Hz", "dB");
        RAVEN_TRACE("Plotting Struct_Noise_Hot_Power ", "")
        PlotData(&Struct_Noise_Hot_Power, "Hz", "Watts");
        RAVEN_TRACE("Plotting Struct_Noise_Cold_Power ", "")
        PlotData(&Struct_Noise_Cold_Power, "Hz", "Watts");
        RAVEN_TRACE("Plotting Struct_YRX ", "")
        //      PlotData(&Struct_YRX,"Hz","");
    }

} //end Source Noise



void RAVENCalNoiseReceive::ResetAll()
{
/*
    for( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++ )
    {
        // set input A and B of Mux A source to low power level - this will set all possible generator options
        RFDIAG.SetSourceMux(brickNum, 1, offGeneratorFrequency, minGeneratorLevel, RF_MUX_INPUT_B);
        RFDIAG.SetSourceMux(brickNum, 1, offGeneratorFrequency, minGeneratorLevel, RF_MUX_INPUT_A);
    }
*/

   // SPR175917 RAVEN_TRACE("Resetting muxes and Ports", "") 
   // SPR175917 ResetMuxesAndPorts();
}



/*********************************************************************************/
/***************         Plot data from Struct_NoiseReceive       ****************/
/*********************************************************************************/
void RAVENCalNoiseReceive::PlotData(Struct_SaveDataCalNoiseReceive *SaveData_ptr, StringS xLabel, StringS yLabel)
{
    int numPoints = 2048;
    int numParams = 32;
    const int MaxPoints = 4000;
    const int MaxNumParams = 274; //one digitizer

    Struct_SaveDataCalNoiseReceive testData = *SaveData_ptr;

    if(testData.X_Data_Size > MaxPoints) numPoints = MaxPoints;
    else numPoints = testData.X_Data_Size;

    if(testData.Y_Data_Size > MaxNumParams) numParams = MaxNumParams;
    else numParams = testData.Y_Data_Size + 1;
    StringS1D headers(numParams, "");
    FloatS2D plotData(numPoints, numParams);
    BoolS Persist_Mode = true;



    GNUPlotSV  NoisePlot(testData.name);

    NoisePlot.SetBinaryDataFileMode(false);
    NoisePlot.SetPersist(Persist_Mode);
    NoisePlot.SetXLabel(xLabel);
    NoisePlot.SetYLabel(yLabel);
    NoisePlot.SetTitle(StringS(SystemIdentificationString + " " + testData.name));


    if(bDumpPlotData) cout << endl << endl << testData.name << endl;
    headers[0] = "Freq MHz";
    if(bDumpPlotData) cout << headers[0];
    for( int m = 1; m < numParams; m++ )
    {
        headers[m] = testData.Y_DataLabels[m - 1];
        if(bDumpPlotData) cout << "," << headers[m];
    }
    pDatalogger->DLogTestMessage(0, "\n");
    for( int n = 0; n < numPoints; n++ )
    {
        plotData[n][0] = testData.X_Data[n];
        if(bDumpPlotData) cout << plotData[n][0];
        for( int m = 1; m < numParams; m++ )
        {
            plotData[n][m] = testData.Y_Data[n][m - 1];
            if(bDumpPlotData) cout << "," << plotData[n][m];
        }
        if(bDumpPlotData) cout << endl;
    }
    NoisePlot.PlotXY(plotData, headers);

    WriteSVArray(plotData, headers, "/tmp/" + testData.name + ".txt", ",");
    //Set breakpoint here
    NoisePlot.Close();
}



UnsignedS RAVENCalNoiseReceive::Get_numaverages(double frequency)
{
    int numaverages = 32;

    if(frequency < 300e6) numaverages = 64;
    else if(frequency < 2e9) numaverages = 32;
    else if(frequency < 4e9) numaverages = 16;
    else if(frequency < 5e9) numaverages = 32;
    else if(frequency < 5.5e9) numaverages = 64;
    else numaverages = 128;

    numaverages = 128;

    return( numaverages );
}








bool RAVENCalNoiseReceive::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{

    bool rtnBool = true;

    if(RFDIAG.GetSetupResolved())
    {
        PinML digPin = RFDIAG.GetDIGPins(rfPin);
        //StringS digPinNameString = digPin.GetName();  // currently returns an empty string
        //cout << "\t\t\trfPinML name = " << rfPin.GetName() << ", digPinNameString = " << digPinNameString << endl;
        utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
        utl_IPinMLIter ipinsIter = internal_pin.Begin();
        if(!ipinsIter.End())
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
            UnsignedS instance = (*ipinsIter).GetInstance();
            //cout << "\t\t\tDigInstance = " << instance << endl;
            IO.Print(digInfoString, "Dig Slot%i Ch%i %s", slot, channel, coaxS);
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

    return( rtnBool );
}



void RAVENCalNoiseReceive::Plot_NoisePower(FloatS1D TimeDomainData, FloatS Sample_Freq, StringS PlotTitle, BoolS Plot_FreqDomain, BoolS Plot_TimeDomain, BoolS DisplayOnScreen, BoolS SaveImages)
{
    PlotTitle += "Fs" + FloatS(Sample_Freq / 1.0e3).GetText() + "kHz";
    StringS FreqTitle = PlotTitle + "_FreqDomain";
    StringS TimeTitle = PlotTitle + "_TimeDomain";

    if(Plot_TimeDomain)
    {
        GNUPlotSV TimeDomainPlot(TimeTitle, TimeTitle);
        TimeDomainPlot.SetTerminal();
        TimeDomainPlot.SetPersist();
        TimeDomainPlot.SetBinaryDataFileMode(false);
        TimeDomainPlot.SetTitle(PlotTitle);
        TimeDomainPlot.PlotTimeDomain(0, TimeDomainData, Sample_Freq, PlotTitle, TimeTitle, false);
        if(DisplayOnScreen)    TimeDomainPlot.DoPlot();
        if(SaveImages)         TimeDomainPlot.DoPlot("/tmp/" + TimeTitle + ".png");
        TimeDomainPlot.Close();
    }

    if(Plot_FreqDomain)
    {
        GNUPlotSV FreqDomainPlot(FreqTitle, FreqTitle);
        FreqDomainPlot.SetTerminal();
        FreqDomainPlot.SetPersist();
        FreqDomainPlot.SetBinaryDataFileMode(false);
        FreqDomainPlot.SetTitle(PlotTitle);
        FreqDomainPlot.PlotdBm(0, TimeDomainData, Sample_Freq, PlotTitle, PlotTitle, false);
        if(DisplayOnScreen)    FreqDomainPlot.DoPlot();
        if(SaveImages)         FreqDomainPlot.DoPlot("/tmp/" + FreqTitle + ".png");
        FreqDomainPlot.Close();
    }

    return;
}



UDSTASK_CLASS(RAVENCalNoiseReceive)



