/*************************************************************************\
* (c) Copyright 2020, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "HMMLoadboardCal.h"
#include "HMMUtilTestIDRegistry.h"
#include "genericDlog.h"
#include "UDSDiagSupport.h" 
#include <string>       // std::string
#include <iostream>     // std::cout
#include <sstream>      // std::stringstrea
#include <fstream>      // std::ifstream
#include "GNUplotSV.h"

using namespace std;
using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;


GeneratorSupport::GeneratorSupport(std::string &errCode)
{
   // get S/N
    system("lsusb -d 0AAD:0088 -v | grep iSerial | awk '{print $(NF)}' > /tmp/hmm_lb_gen_serial");
    std::ifstream file_sgs_serial("/tmp/hmm_lb_gen_serial");
    std::string serial((std::istreambuf_iterator<char>(file_sgs_serial)), std::istreambuf_iterator<char>());
    
    // if valid S/N
    if (serial.size() == 7)
    {
      // store it and print it
      serialNum = std::stoi(serial);
      std::cout << "SGS S/N: " << serialNum << std::endl;

      // talk to sgs
      std::stringstream usb_str;
      usb_str << "USB::0x0AAD::0x0088::" << serialNum << "::INSTR";
      ViStatus status = rssgs_init((char*)(usb_str.str().c_str()), 1, 0, &sgs_handle);

      // if sgs alive
      if (status == VI_SUCCESS){
        std::cout << "SGS Init Success" << std::endl;
        rssgs_ConfigureIQ(sgs_handle, VI_FALSE, VI_FALSE); // Modulation Off
        rssgs_SetROSCSource(sgs_handle, RSSGS_SOURCE_EXT); // External Ref On  
        rssgs_SetRFState(sgs_handle, VI_TRUE); // Turn Output On
        errCode = "Success";
      }
      else {
        printf("SGS Init Failed (%08X).\n", status);
        errCode = "Failed to initiate the SGMA Generator (USB)";
      }
    }
    else {
      printf("Failed to detect a valid SGMA Generator (USB)");
      errCode = "Failed to detect a valid SGMA Generator (USB)";
    }
}

ViSession GeneratorSupport::GetHandle(){
  return sgs_handle;
}

GeneratorSupport::~GeneratorSupport()
{
  // Always close connection when going out of scope (i.e. end of program,
  // reset, exception)
  rssgs_close(sgs_handle);        
}


// This method is where parameters are initialized.
void HMMLoadboardCal::InitParams()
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
void HMMLoadboardCal::TaskSetup()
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

void HMMLoadboardCal::DCVTaskExecute()
{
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

  // Initilaize power sensor and generator
  NhPowerMeter meter;
  std::string errCode;
  GeneratorSupport gen(errCode);
  if((errCode != "Success") && !isSim) {
    GenericDlog::DLogFailMessage(240, 0, 99999, "", errCode.c_str());
    return;
  }
  ViSession sgsHandle = gen.GetHandle();

  DCV::GenericDlog::useRegistry(localRegistry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
  
  bool generatorCal(!strcmp(DCVAPI::DiagSupportAPI::GetExternalName(), "HMM Loadboard Level Cal"));
  bool portCal(!strcmp(DCVAPI::DiagSupportAPI::GetExternalName(), "HMM Loadboard Port Cal"));

  // Calibration of  generator level error
  if (generatorCal) {
  
  FloatS dlogTarget(0.0);
  FloatS dlogLoLim(-1.0);
  FloatS dlogHiLim(1.0);
  GetTaskLimits("HMM_LB_LEVEL_CAL", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);

  //TIME.Wait(0.25);
  IO.Print(IO.Stdout,"\n Connect Power Sensor to Generator\n");

  std::string message;
  IntS Result = PromptUserForOk(message);
  if(!Result){ 
    DLOG.Text("Program Quit by Operator\n"); 
    return;
  }
  
  int numOfLevels(24);
  int refLevel(srcLevel);
  int verLevels[4] = {5, 0, -4, -10};
  //int debugLoopLevels[5] = {13, 5, 0, -4, -10};
  std::map<FloatS, FloatS> referenceMapSParam;
  std::map<FloatS, FloatS> referenceMapdBM;
  std::map<int, std::map<FloatS, FloatS>> sParamsForVer;
  for( IntS loop = 0; loop < numOfLevels; ++loop){
    const int level(refLevel-loop);
  //for( IntS loop = 0; loop < sizeof(debugLoopLevels)/sizeof(debugLoopLevels[0]); ++loop){
    //const int level(debugLoopLevels[loop]); 
    const int chan(0);   
    
    FloatS lastPowerReading = 0;

    GeneratorCalObject =  new HMMRFUserCal(chan,1);
    GeneratorCalObject->turnOff();

    //TIME.Wait(0.25);

    // Do a dummy measurement to figure out the source level level
    rssgs_SetFrequencyAndLevel(sgsHandle, StartFreq, refLevel);
    TIME.Wait(SettlingDelay);
    if(!isSim)
      powerMeterVal = meter.MeasurePowerDbm(StartFreq, lastPowerReading);

    // Frequency Loop
    for (FloatS srcFrequency = StartFreq; srcFrequency <= StopFreq; srcFrequency = srcFrequency + FreqStep)
    {
      rssgs_SetFrequencyAndLevel(sgsHandle, srcFrequency, level);
      TIME.Wait(SettlingDelay);
      if(!isSim)
        powerMeterVal = meter.MeasurePowerDbm(srcFrequency, lastPowerReading); 
      else
        powerMeterVal = -40.0 - level;

      FloatS measureValue = MATH.Pow(10.0, (powerMeterVal - level)/20.0);
      if (level == refLevel) {
        referenceMapSParam[srcFrequency] = measureValue;
        referenceMapdBM[srcFrequency] = powerMeterVal - level;
      }
      FloatS calValue = measureValue / referenceMapSParam[srcFrequency]; // measured / ref
      lastPowerReading  = powerMeterVal;

      dlogID = level >= 0 ? floor(srcFrequency/1e6) + 2e8 + level*1e6 : floor(srcFrequency/1e6) + 3e8 + -1*level*1e6;          
      dLogString = "Level " + CONV.IntToString(level) + " HMM Generator Cal. Frequency: " + CONV.FloatToString( srcFrequency);
      double dlogVal = powerMeterVal - level - referenceMapdBM[srcFrequency];
      
      for (int i = 0; i < sizeof(verLevels)/sizeof(verLevels[0]); i++)
        if (level == verLevels[i])
            sParamsForVer[level][srcFrequency] = calValue;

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

      // Update Cal structure
      GeneratorCalObject->SetRIPair(SITE_1, 0, srcFrequency, HMMRFUserCal::HMM_RF_S21, calValue, 0.0);
    } //Frequency Loop

    // Turn down source
    rssgs_SetFrequencyAndLevel(sgsHandle, 1000000, -20);

    TIME.Wait(0.003); // was 0.5
    cout<< "Saving Generator Calfile"  <<endl;  
    pathName = "/tmp";
    GeneratorCalObject->Write(pathName, HMM_RF_RI, false);
    delete GeneratorCalObject;
    StringS HmmCalStr = "Level" + CONV.IntToString(level) + "_HMM_"+BoardSer;

    StringS Hmmcal = "/tmp/"+HmmCalStr+".s2p";
    StringS RF_S = "/tmp/RF_0.s2p";

    int result;
    result = rename(RF_S , Hmmcal);
    if (result == 0) {
      std::cout << RF_S << " successfully renamed to " << Hmmcal << std::endl;
      chmod(Hmmcal, 0777);
    }
    else
      perror( "Error renaming file" );
    //TIME.Wait(0.1);
  } // level loop
  // end of Calibration of generator level error
  
  // Generator level error calibration check
  GetTaskLimits("HMM_LB_LEVEL_CAL_CHECK", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
  
  for( IntS loop = 0; loop < sizeof(verLevels)/sizeof(verLevels[0]); ++loop){
    const int level(verLevels[loop]); 
    const int chan(0);   
    
    FloatS lastPowerReading = 0;
    
    // Do a dummy measurement to figure out the source level level
    rssgs_SetFrequencyAndLevel(sgsHandle, StartFreq, refLevel);
    TIME.Wait(SettlingDelay);
    if(!isSim)
      powerMeterVal = meter.MeasurePowerDbm(StartFreq, lastPowerReading);

    // Frequency Loop
    for (FloatS srcFrequency = StartFreq; srcFrequency <= StopFreq; srcFrequency = srcFrequency + FreqStep)
    {
      double correction = 20*MATH.Log(sParamsForVer[level][srcFrequency]) ;
      rssgs_SetFrequencyAndLevel(sgsHandle, srcFrequency, level - correction);
      TIME.Wait(SettlingDelay);
      if(!isSim)
        powerMeterVal = meter.MeasurePowerDbm(srcFrequency, lastPowerReading); 
      else
        powerMeterVal = -40.0 - level;
        
      lastPowerReading  = powerMeterVal;

      dlogID = level >= 0 ? floor(srcFrequency/1e6) + 4e8 + level*1e6 : floor(srcFrequency/1e6) + 5e8 + -1*level*1e6;          
      dLogString = "Level " + CONV.IntToString(level) + " HMM Generator Cal. Check Frequency: " + CONV.FloatToString( srcFrequency);

      double dlogVal = powerMeterVal - referenceMapdBM[srcFrequency] - level;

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
    } //Frequency Loop

    // Turn down source
    rssgs_SetFrequencyAndLevel(sgsHandle, 1000000, -20);
    TIME.Wait(0.003);
  } 
  // end of generator level error calibration check
  
  } // if (generatorCal)

  // Calibration of ports
  if (portCal) {
  
  FloatS dlogTarget = -40.0;
  FloatS dlogLoLim = -60.0;
  FloatS dlogHiLim = -30.0;
  
  int totalFreq(((StopFreq-StartFreq)/FreqStep)+1);
  int numOfPorts(8);
  FloatS2D plotArray(numOfPorts, totalFreq);
  for( IntS loop = 0; loop < numOfPorts; ++loop){
    const int chan(loop+1);  
    std::map<FloatS, FloatS> sParamsForVer;
    
    // If SelectedPort is 0, run all ports, else only run requested chan
    if (SelectedPort != 0) {
      if (chan != SelectedPort)
        continue;
    }
    
    GetTaskLimits("HMM_LB_PORT_CAL", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);

    FloatS lastPowerReading = 0;
    //TIME.Wait(0.25);
    IO.Print(IO.Stdout,"\n Connect Power Sensor to M%d --> Terminate all other ports with 50 ohm term \n", loop+9);

    GeneratorCalObject =  new HMMRFUserCal(chan,1);
    GeneratorCalObject->turnOff();

    //TIME.Wait(0.25);
    std::string message;
    IntS Result = PromptUserForOk(message);
    if(!Result){ 
      DLOG.Text("Program Quit by Operator\n"); 
      return;
    }

    // Do a dummy measurement to figure out the source level level
    rssgs_SetFrequencyAndLevel(sgsHandle, StartFreq, srcLevel);
    TIME.Wait(SettlingDelay);
    if(!isSim)
      powerMeterVal = meter.MeasurePowerDbm(StartFreq, lastPowerReading);

    // Frequency Loop
    int freqIdx(0);
    for (FloatS srcFrequency = StartFreq; srcFrequency <=StopFreq; srcFrequency = srcFrequency + FreqStep)
    {
      rssgs_SetFrequencyAndLevel(sgsHandle, srcFrequency, srcLevel);
      TIME.Wait(SettlingDelay);
      if(!isSim)
        powerMeterVal = meter.MeasurePowerDbm(srcFrequency, lastPowerReading); 
      else
        powerMeterVal = -40.0;

      FloatS calValue = MATH.Pow(10.0, (powerMeterVal - srcLevel)/20.0); 
      plotArray[loop][freqIdx] = calValue;
      lastPowerReading  = powerMeterVal;
      sParamsForVer[srcFrequency] = calValue;

      dlogID = floor(srcFrequency/1e6) + 1e9;          
      dLogString = RFPorts[loop] + " HMM Generator Cal. Frequency: " + CONV.FloatToString( srcFrequency);
      double dlogVal = powerMeterVal - srcLevel;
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

      // Update Cal structure
      GeneratorCalObject->SetRIPair(SITE_1, 0, srcFrequency, HMMRFUserCal::HMM_RF_S21, calValue, 0.0);
      ++freqIdx;
    } //Frequency Loop

    // Turn down source
    rssgs_SetFrequencyAndLevel(sgsHandle, 1000000, -20);

    TIME.Wait(0.003);
    cout<< "Saving Generator Calfile"  <<endl;  
    pathName = "/tmp";
    GeneratorCalObject->Write(pathName, HMM_RF_RI, false);
    delete GeneratorCalObject;
    // End of Port Calibration
    
    // Port calibration Check
    GetTaskLimits("HMM_LB_PORT_CAL_CHECK", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
    for (FloatS srcFrequency = StartFreq; srcFrequency <=StopFreq; srcFrequency = srcFrequency + FreqStep)
    {
      rssgs_SetFrequencyAndLevel(sgsHandle, srcFrequency, verLevel);
      TIME.Wait(SettlingDelay);
      if(!isSim)
        powerMeterVal = meter.MeasurePowerDbm(srcFrequency, lastPowerReading); 
      else
        powerMeterVal = -40.0;
      lastPowerReading  = powerMeterVal;

      dlogID = floor(srcFrequency/1e6) + 1e8 + 1e9;          
      dLogString = RFPorts[loop] + " HMM Generator Cal. Check Frequency: " + CONV.FloatToString( srcFrequency);
      double correction = 20*MATH.Log(sParamsForVer[srcFrequency]) ;
      double dlogVal = powerMeterVal - correction - verLevel;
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
  rssgs_SetRFState(sgsHandle, VI_FALSE);

  for(IntS i = 0 ; i< numOfPorts; ++i){
    if (SelectedPort != 0) {
      if ((i+1) != SelectedPort)
        continue;
    }

    StringS HmmCalStr = "HMM_"+BoardSer+"_"+HMMPorts[i];
    StringS RF_Str = RFS2P[i];

    StringS Hmmcal = "/tmp/"+HmmCalStr+".s2p";
    StringS RF_S = "/tmp/"+RF_Str+".s2p";

    int result;
    result = rename(RF_S , Hmmcal);
    if (result == 0) {
      std::cout << RF_S << " successfully renamed to " << Hmmcal << std::endl;
      chmod(Hmmcal, 0777);
    }
    else
      perror( "Error renaming file" );
    //TIME.Wait(0.1);
  }

  if (EnablePlot) {
    GetTaskLimits("HMM_LB_PORT_CAL", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
    FloatS2D PlotData(11,totalFreq);
    int i(0);
    double lowLim = MATH.Pow(10.0, (dlogLoLim)/20.0);
    double highLim = MATH.Pow(10.0, (dlogHiLim)/20.0);
    for (FloatS x = StartFreq; x <=StopFreq; x = x + FreqStep, ++i){
      PlotData[0][i] = x; // x-axis (frequency)
      PlotData[9][i] = lowLim; // Low-limit
      PlotData[10][i] = highLim; // High-limit
    }
    
    for (int i(0); i < numOfPorts; ++i)
      PlotData[i+1] = plotArray[i]; 

    // plot the data
    std::stringstream title;
    title << "HMM Loaboard Cal";
    StringS plotTitle = title.str().c_str();
    GNUPlotSV  plotSV( "HMMLoadboardCal");
    plotSV.SetTitle( plotTitle );
    plotSV.SetXLabel(StringS("Frequency(Hz)"));
    plotSV.SetBinaryDataFileMode(false);
    plotSV.SetPersist(true);
    plotSV.SetGrid(true);
    StringS1D headers(11);
    headers[0] = "Frequency(Hz)";
    headers[1] = "Port 1 (M9)";
    headers[2] = "Port 2 (M10)";
    headers[3] = "Port 3 (M11)";
    headers[4] = "Port 4 (M12)";
    headers[5] = "Port 5 (M13)";
    headers[6] = "Port 6 (M14)";
    headers[7] = "Port 7 (M15)";
    headers[8] = "Port 8 (M16)";
    headers[9] = "Low Limit";
    headers[10] = "High Limit";
    plotSV.PlotXY( PlotData, headers, "", "", true); // FloatsS1D data, StringS1D headers, StringS outputFile, StringS savePlotToPngPath, BoolS PlotNow
    // Replot to save .png
    plotSV.PlotXY( PlotData, headers, "/tmp/HMMLoadboardCal.txt", "/tmp/HMMLoadboardCal.png", true); //  // FloatsS1D data, StringS1D headers, StringS outputFile, StringS savePlotToPngPath, BoolS PlotNow    
    plotSV.Close();
  }
  } // if(portCal)
}

void HMMLoadboardCal::UpdateCharParams()
{
  // Validate and respond to Characterization Parameter updates
}

//******************Adding User input Prompts******************
IntS PromptUserForOk(std::string message)
{
  int returnval = 0;
  StringS stringval;
  IO.Print(IO.Stdout, "\n");
  IO.Print(IO.Stdout, "***********************************\n");
  IO.Print(IO.Stdout, StringS(message.c_str()));
  IO.Print(IO.Stdout, "***********************************\n");
  while(!(stringval=="ok" || stringval == "OK" || stringval == "q" || stringval == "Q"))
  {
    IO.Print(IO.Stdout, "Type \"OK\"  and hit ENTER to continue or \"Q\" to Quit\n");
    IO.Print(IO.Stdout, "");
    returnval = IO.Scan(IO.Stdin, "%s", stringval);
    if(stringval == "q" || stringval == "Q"){
      returnval = 0;}
  }
  return(returnval);
}

BoolS ContinueMessagePrompt(StringS OperatorString, BoolS NoNeedToPromptUser, BoolS& PreviousQuit)
{
  StringS 	MyReturnString;
  BoolS 		ContinueStatus = true;
  if(PreviousQuit)    /// NO NEED to Ask again if already quit
  {
    ContinueStatus = false;
    return ContinueStatus;
  }

  if (NoNeedToPromptUser)
  {
    ContinueStatus = true;
    return ContinueStatus;
  }

  IO.Flush(IO.Stdout);
  IO.Flush(IO.Stdin);

  DLOG.Text("\n");
  DLOG.Text(OperatorString);

  IO.Flush(IO.Stdout);
  IO.Scan(IO.Stdin, "%s",MyReturnString);

  if(MyReturnString == "q" || MyReturnString == "Q")
  {
    IO.Print(IO.Stdout, "Program Quit by Operator");
    ContinueStatus = false;
    PreviousQuit = true;
  }

  IO.Flush(IO.Stdout);
  IO.Flush(IO.Stdin);

  return ContinueStatus;
}

UDSTASK_CLASS(HMMLoadboardCal)
