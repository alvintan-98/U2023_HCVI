// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMVrfHarmIF.cpp
// Description: HMM DCV source file
//

#include "HMMVrfLoadboard.h"
#include "HMMVrfHarmTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

// This method is where parameters are initialized.
void HMMVrfLoadboardTask::InitParams()
{
    // Add characterization parameters here.
    AddCharParameter("SelectedPort",  "0 = All Channels, Num = ChanNum", IntS(0));
    AddCharParameter("StartFreq",     "Freq to start sweep (in Hz)", FloatS(50e6));
    AddCharParameter("StopFreq",      "Freq to stop sweep (in Hz)", FloatS(18e9));
    AddCharParameter("FreqStep",      "Freq steps to use in sweep (in Hz)", FloatS(5e6));
    AddCharParameter("BoardSer",      "Loadboard Serial Number", StringS("00000000"));
    AddCharParameter("SettlingDelay", "Settling delay for the generator (in Secs)", FloatS(0.003));
    AddCharParameter("EnablePlot", "Enable calfactor plots", BoolS(true));
}

// This method is where Hardware setup is done.
void HMMVrfLoadboardTask::TaskSetup()
{
    // Get CharParameters and Opvars here
    if( !GetCharParameter("SelectedPort", SelectedPort) ) cout << "Internal Error: Characaterization Parameter SelectedPort not found, defaulting to " << SelectedPort << endl;
    if( SelectedPort < 0 || SelectedPort > 8 ) 
    {
        cout << endl 
            << "------------------------------------------------------------------------------" << endl
            << "Invalid Port Selection: Select port between 1 and 8, defaulting to 0 for All." << endl
            << "------------------------------------------------------------------------------" << endl << endl;
        SelectedPort = 0;
        cout << "SelectedPort = " << SelectedPort <<  endl;
    }

    if( !GetCharParameter("StartFreq", StartFreq) ) cout << "Internal Error: Characaterization Parameter StartFreq not found, defaulting to " << StartFreq << "Hz" << endl;
    if( StartFreq < 0 || StartFreq > 18e9 ) 
    {
      cout << endl 
        << "------------------------------------------------------------------------------" << endl
        << "Invalid Start Freq Selection: Select freq between 0 and 18GHz, defaulting to 50MHz." << endl
        << "------------------------------------------------------------------------------" << endl << endl;
      StartFreq = 50e6;
      cout << "StartFreq = " << StartFreq <<  endl;
    }
    
    if( !GetCharParameter("StopFreq", StopFreq) ) cout << "Internal Error: Characaterization Parameter StopFreq not found, defaulting to " << StopFreq << "Hz" << endl;
    if( StopFreq < 0 || StopFreq > 18e9 ) 
    {
      cout << endl 
        << "------------------------------------------------------------------------------" << endl
        << "Invalid Stop Freq Selection: Select freq between 0 and 18GHz, defaulting to 18GHz." << endl
        << "------------------------------------------------------------------------------" << endl << endl;
      StopFreq = 18e9;
      cout << "StopFreq = " << StopFreq <<  endl;
    }

    if( !GetCharParameter("FreqStep", FreqStep) ) cout << "Internal Error: Characaterization Parameter FreqStep not found, defaulting to " << FreqStep << "Hz" << endl;
    if( FreqStep < 0 || FreqStep > 18e9 ) 
    {
      cout << endl 
        << "------------------------------------------------------------------------------" << endl
        << "Invalid Freq Step Selection: Select freq between 0 and 18GHz, defaulting to 5MHz." << endl
        << "------------------------------------------------------------------------------" << endl << endl;
      FreqStep = 5e6;
      cout << "FreqStep = " << FreqStep <<  endl;
    }
    
    if( !GetCharParameter("BoardSer", BoardSer) ) cout << "Internal Error: Characaterization Parameter BoardSer not found, defaulting to " << BoardSer << endl;
    if( !GetCharParameter("SettlingDelay", SettlingDelay) ) cout << "Internal Error: Characaterization Parameter SettlingDelay not found, defaulting to " << SettlingDelay << endl;
    if( !GetCharParameter("EnablePlot", EnablePlot) ) cout << "Internal Error: Characaterization Parameter EnablePlot not found, defaulting to " << EnablePlot << endl;
}

// This method is where the task is performed.
void HMMVrfLoadboardTask::DCVTaskExecute()
{
    HMM_TRACE_BEGIN("DCVTaskExecute")
  bool testPassed(true);
  FloatS srcLevel = 13.0;
  FloatS verLevel = 10.0;
  FloatS  powerMeterVal;
  bool isSim(SYS.TesterSimulated());
  if (isSim)
    SettlingDelay = 0.0005;

  const char* HMM_ports[9] =	{
    "M1", 
    "M2",
    "M3",
    "M4",
    "M5",
    "M6",
    "M7",
    "M8",           
    ""};

  const char* RF_ports[9] =	{
    "Slot228_RF_1", 
    "Slot229_RF_2",
    "Slot228_RF_3",
    "Slot229_RF_4",
    "Slot228_RF_5",
    "Slot229_RF_6",
    "Slot228_RF_7",
    "Slot229_RF_8",           
    ""};

  const char* RF_S2P[9] =	{
    "RF_1",
    "RF_2",
    "RF_3",
    "RF_4",
    "RF_5",
    "RF_6",
    "RF_7", 
    "RF_8",                    
    ""};                           

  StringS1D   HMMPorts(HMM_ports);
  StringS1D   RFPorts(RF_ports);
  StringS1D   RFS2P(RF_S2P);

  StringS pathName = "/tmp";
  StringS dLogString;    
  IntS dlogID;    

  // Initilaize power sensor
  NhPowerMeter meter;
  std::string errCode;
  
  // Open cal loadboard if not opened already
  if( HMMBase::CalLbStatus != RF_AUTOCAL_OK )
    if (!isSim) HMMBase::CalLbStatus = RF.OpenAutoCalLoadBoard();
  if( IS_TESTER && CalLbStatus!=RF_AUTOCAL_OK ) 
    throw TaskIncompleteException("HMMVrfLoadboard Cal Loadboard Not Open", __FILE__, __LINE__);


  DCV::GenericDlog::useRegistry(localRegistry);
  DCV::GenericDlog::DLogTestTitle(GetExternalName());
  
  RF.SetAutoCalLoadBoardExternalSourceOn();

  FloatS dlogTarget = 0;
  FloatS dlogLoLim = -0.1;
  FloatS dlogHiLim = 0.1;
  
  int totalFreq(((StopFreq-StartFreq)/FreqStep)+1);
  int numOfPorts(8);
  for( IntS loop = 0; loop < numOfPorts; loop += 2){
    const int chan(loop+1);
    PinML port("Slot230_HMM_" + CONV.IntToString(chan));
    
    // If SelectedPort is 0, run all ports, else only run requested chan
    if (SelectedPort != 0) {
      if (chan != SelectedPort)
        continue;
    }
    
    GetTaskLimits("HMMVrfLoadboardLimits", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);

    FloatS lastPowerReading = 0;
    
    IO.Print(IO.Stdout,"\n Connect Power Sensor to M%d \n", loop+9);
    
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ 
      DLOG.Text("Program Quit by Operator\n"); 
      return;
    }

    // Do a dummy measurement to figure out the source level level
//    rssgs_SetFrequencyAndLevel(sgsHandle, StartFreq, srcLevel);
    RF.SetAutoCalLoadBoardExternalSource( srcLevel, StartFreq );
    TIME.Wait(SettlingDelay);
    if(!isSim)
      powerMeterVal = meter.MeasurePowerDbm(StartFreq, lastPowerReading);

    for (FloatS srcFrequency = StartFreq; srcFrequency <=StopFreq; srcFrequency = srcFrequency + FreqStep)
    {
//      rssgs_SetFrequencyAndLevel(sgsHandle, srcFrequency, verLevel);
      RF.SetAutoCalLoadBoardExternalSource( verLevel, srcFrequency );
      TIME.Wait(SettlingDelay);
      if(!isSim)
        powerMeterVal = meter.MeasurePowerDbm(srcFrequency, lastPowerReading); 
      else
        powerMeterVal = -40.0;
      lastPowerReading  = powerMeterVal;

      dlogID = floor(srcFrequency/1e6) + 1e8 + 1e9;          
      dLogString = RFPorts[loop] + " HMM Generator Cal. Check Frequency: " + CONV.FloatToString( srcFrequency );
      FloatM1D lb_factors(1, 0.0);
      FloatM1D freqM1D(1, (double)srcFrequency);
      lb_factors = GetCalLbS12Mag(port, freqM1D);
      double dlogVal = powerMeterVal - (double)lb_factors[SITE_1][0] - verLevel;
      if(isSim)
        dlogVal = -40;

      testPassed &= DCV::GenericDlog::DLog(
          dlogID, 
          240, // lb slot number
          chan,
          dlogVal,
          dlogTarget,
          dlogLoLim,
          dlogHiLim,
          DCV::DLOG_SCALE_AUTO,
          DCV::DLOG_UNIT_DB,
          dLogString,
          DCV::DlogDefaultPrecision,
          DCV::STDF_RATIO_LINEAR );

    } // End port calibration check

  }

  // Turn Output Off
//  rssgs_SetRFState(sgsHandle, VI_FALSE);
    RF.CloseAutoCalLoadBoard();
    HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMVrfLoadboardTask::TaskCleanup(bool is_reset)
{
    HMM_TRACE_BEGIN("TaskCleanup")
    HMM_TRACE("is_reset", is_reset)

    HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate
// the input values for the characterization parameters.
void HMMVrfLoadboardTask::UpdateCharParams()
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}


UDSTASK_CLASS(HMMVrfLoadboardTask)