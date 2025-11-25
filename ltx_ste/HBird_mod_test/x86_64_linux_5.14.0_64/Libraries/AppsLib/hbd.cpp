#include <UnisonDiag.h>
#include <UnisonIncludeDiag.h>
#include "Testcase.h"
#include <iostream>
#include <iomanip>
#include <sys/time.h>

//#include "RF32Base.h"
//#include "DcvReg.h"


//#include "/u/bring/HBDIG.h"
//#include "DIGHBCheck.h"
//include "RF32CheckTestIDRegistry.h"      // for localRegistry[]
//#include "XDB/Phoenix/derived/registers/HBDIG.h"               // HB registers
//#include "/u/bring/HBDIG.h"
//#include "config/icpi_dighb/DIGHBGlobals.h"                     // for CHANNELS_PER_SEGMENT
//#include "DcvMemory.h"
//#include "PinGroupFilter.h"
//#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
//#include "genericDlog.h"                                        // for DCV::GenericDlog::
//#include "system/diag/SYSTEMDiag.h"                             // for UTL_SYSTEMDIAG
//#include "testerbus/manager/TesterBusIf.h"                 // for TesterBusIf

using namespace std;
void dsptest(PinM pin)
{
  DSP.DefineWaveform("wave", pin);
  DSP.SetSampleRate("wave", 245.76MHz);
  DSP.SetPoints("wave", 1024);
  DSP.SetLoopCount("wave", 1);
  DSP.Select("wave", pin);
  DSP.Prepare();
  TIME.Wait(1.0);
  DSPDIAG.DumpRegisters(pin);
//  DSPDIAG.Write(pin, 0x518, 4);
//  std::cout << DSPDIAG.Read(pin, 0x518) << std::endl;
//  std::cout << DSPDIAG.GetFPGARevision(pin) << std::endl;
}
//==========================================================================================================
void dsptest_dual(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS inputFreq)
{
  //rev(pin);
  UnsignedS loops = 1;
  FloatS Res = 1000;
  FloatM rate = ClkRate;
  FloatS ddsClk = ClkRate;
  UnsignedS point = ClkRate/Res;
  //point = 4096;
  BoolS extClk = false;
  PinM pinslot = pin.GetPinM();//"DIGHB45";
  PinM pinNext  ;//"DIGHB22";HBIRD.WW20140826
  
  //PinML otherpin  = "+DIGHB22+DIGHB23+DIGHB24";
  //DSP.Initialize(otherpin);
  
  
  
  DSP.Initialize(pin);
  
  DSP.Connect(pin, DSP_TO_COAX1, DSP_MODE_SE);
     //DSP.SetOffsetMode      (pin, DSP_OFFSET_GROUND); //for HSB
     //DSP.SetCommonModeOffset(pin, 0.0);               //for HSB
  
  //DSPDIAG.Write(pinslot, 0x0304, 0x2300000); //connect other opamp on the same adc to ground
  if (loops > 1)
    DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
  DSP.DefineWaveform("wave", pin);
  DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, inputFreq); //for HSB
     //DSP.SetRange("wave", 1.0); //for HSB
  DSP.SetSampleRate("wave", rate); //163.84e6

  DSP.SetUTPAveraging("wave", avg);
  DSP.SetPoints("wave", point*loops);
  DSP.Select("wave", pin);
  DSP.Prepare();
  //DSPDIAG.Write(pinslot, 0x0304, 0x2100000); //connect other opamp on the same adc to ground
  //unsigned long readReg = DSPDIAG.Read(pinslot, 0x0304);
  if(extClk == true)
  {
    ddsClk = ClkRate;//100.0e6;
    DSPDIAG.SetDDS(pinslot, ddsClk);  
    DSPDIAG.Write(pinslot, 0x210, 0x700); //ext
    
   
  }
  //====will remove=================================
    pinslot = pin[0].GetPinM();
    PinM pinslot1 = pin[1].GetPinM();
   BoolS MMCX = true;
   DSPConnectPathS Connect = DSP_TO_COAX1;
   
   if(MMCX == true){
    ConnectMMCX( pin,  Connect);
  
  }
   
  
  //=================================================
  //DSP.Connect("DIGHB22", DSP_TO_COAX2, DSP_MODE_SE);
  //DSPDIAG.SetDDS(pinslot, ddsClk);
  //DSPDIAG.Write(pinslot, 0x210, 0x40A); //less than 200MHz
  TIME.Wait(1);
  DSP.Start(pin);
 // DSPDIAG.DumpRegisters(pinslot);
 // DSPDIAG.DumpRegisters(pinNext);
  TIME.Wait(avg/Res);
  FloatM2D data, data_sim(2, point*loops);
  DSP.Wait(pin);
  //cout << DSP.Wait(pin) <<endl;
  
  DSP.ReadWaveform("wave", pin, data, data_sim);
   //FloatS1D data(DigNumSamples);
  FloatS1D c1(point*loops);
  FloatS1D c2(point*loops);
  c1= data[SITE_1][0];
  //c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c1, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
    //my2ndPlot.Close();
  }
  IntS pincount = pin.GetNumPins();
  if(pincount >1)
  {
  c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c2, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c2, ClkRate);
    //my2ndPlot.Close();
  }
  
  }
  double chFreq = inputFreq;//10.0e6;
  FloatS outTHD_dB = 0;
  FloatS outSINAD_dB = 0;
  FloatS outSNHR_dB = 0;
  FloatS outSFDR_dB = 0;
  FloatS fundAmp    = 999.99;
  AC(point, c1, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);     
  //std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
  //std::cout <<"channel " << pin.GetText() << ": SINAD at  " <<chFreq << "Hz is "<< outSINAD_dB <<"dBm"<<endl;
  //---Define and Delare Dlog variable----------------------------------------------------------------------------------------------------------------------
    TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Pass";
    BoolS			UserQuit        = false;  
    StringS		OperatorString  = "";
    StringS		DlogTestName    = "";
    UnsignedS TNum            = 0;
    FloatS sinadLLimit = 57.0;
    FloatS sinadHLimit = 120.0;
    if(ClkRate > 250e6)
    {sinadLLimit = 50;}
    
    DlogTestName = pin[0].GetText() + " Ampl at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
    DLOG.Value(fundAmp, (-10) , (10), "", DlogTestName, bin, Test_Failed, ++TNum);
    DlogTestName = pin[1].GetText() + " SINAD at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
    DLOG.Value(outSINAD_dB, sinadLLimit , sinadHLimit, "", DlogTestName, bin, Test_Failed, ++TNum);
  if(pincount >1)
  {
      AC(point, c2, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);   
      DlogTestName = pin[1].GetText() + " Ampl at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
      DLOG.Value(fundAmp, (-10) , (10), "", DlogTestName, bin, Test_Failed, ++TNum);
      DlogTestName = pin[1].GetText() + " SINAD at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
      DLOG.Value(outSINAD_dB, sinadLLimit , sinadHLimit, "", DlogTestName, bin, Test_Failed, ++TNum);
      
     // std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
  }
  //std::cout << "--------------------------------------------"<<endl;
//   DLOG.Text(""); 
// 
//    if (Test_Failed == true)
//        TestResult= TM_FAIL;    
//    else
//        TestResult= TM_PASS; 
//        
//    return TestResult;
}
  

//==========================================================================================================
void dsptestwithloop (PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS inputFreq, UnsignedS loops)
{
  //rev(pin);
  
  FloatS Res = 1000;
  FloatM rate = ClkRate;
  FloatS ddsClk = ClkRate;
  UnsignedS point = ClkRate/Res;
  //point =4096;
  BoolS extClk = false;
  PinM pinslot = "Slot3_DIG_1";
  DSP.Initialize(pin);
  DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE);
  if (loops > 1)
    DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
  DSP.DefineWaveform("wave", pin);
  //DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 100e6);
  DSP.SetSampleRate("wave", rate); //163.84e6

  DSP.SetUTPAveraging("wave", avg);
  DSP.SetPoints("wave", point*loops);
  DSP.Select("wave", pin);
  DSP.Prepare();
   if(extClk == true)
  {
    ddsClk = ClkRate;//100.0e6;
    DSPDIAG.SetDDS(pinslot, ddsClk);  
    DSPDIAG.Write(pinslot, 0x210, 0x700); //ext
    
   
  }
  //DSPDIAG.SetDDS(pinslot, ddsClk);
  //DSPDIAG.Write(pinslot, 0x210, 0x40A); //less than 200MHz
  DSP.Start(pin);
//  dump(pin);
//  rev(pin);
  TIME.Wait(1);
   if (loops > 1)
    for (short i = 0 ; i < loops ; i++)
    {
      DSP.GenerateInternalTriggers(pin);
      TIME.Wait((avg/Res) + (loops/Res) + 200e-3);
      //TIME.Wait(500e-3);
    }
    else
    {
     //DSP.Start(pin);
    }
  TIME.Wait(avg/Res);
  FloatM2D data(2, point*loops), data_sim(2, point*loops);
  cout << DSP.Wait(pin) <<endl;
  DSP.ReadWaveform("wave", pin, data, data_sim);
   //FloatS1D data(DigNumSamples);
  FloatS1D c1(point*loops);
  FloatS1D c2(point*loops);
  c1= data[SITE_1][0];
  //c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c1, ClkRate);   
    myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
    //my2ndPlot.Close();
  }

  int k = 0;
  int m = 0;
  int i = 0;
  int loopcount = 0;
  FloatS1D sliceData(point, 0.0);
  for(loopcount = 0; loopcount<loops; loopcount = loopcount +1)
  {
 
      sliceData = sliceData + c1.Slice((loopcount*point),(((loopcount+1)*point)-1)); 
      //sliceData = rawdata.Slice((loopcount*samples*2),(((loopcount+1)*samples*2)-1)); 
      
  }
   sliceData = sliceData/(loops*1.0);
   if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, sliceData, ClkRate);   
    myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, sliceData, ClkRate);
    //my2ndPlot.Close();
  }
  
 
  double chFreq = inputFreq;//10.0e6;
  FloatS outTHD_dB = 0;
  FloatS outSINAD_dB = 0;
  FloatS outSNHR_dB = 0;
  FloatS outSFDR_dB = 0;
  FloatS fundAmp    = 999.99;
 // AC(point, c1, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);     
  std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
 /* 
  if(saveFile == true)
  {
   FloatS2D Results(3,NumSamples,0.0);
   FloatS2D Results2(3,(NumSamples/2),0.0);
   StringS1D Header(3,"");
   StringS1D Header2(3,"");
   Header[0] = "Freq(kHz)";
   Header[1] = "Chan1(v)";
   Header[2] = "Chan2(v)";
   StringS testName = "";
   testName = "DigHsb"+ Tester +"Spec_CLKRate_" + clkRate.GetText();
   Results[0][i] = i * binRes;
   Results[1][i] = data[i]; //chan1 data
   Results[2][i] = data2[i];//chan2 data       
  //WriteSVArray(Results, Header, "/tmp/" + testName+ "Hz_v.txt");  //save TimeDomain 
    Header[1] = "Chan1(dBm)";
    Header[2] = "Chan2(dBm)";
    WriteSVArray(Results, Header, "/tmp/" + testName+ "Hz_dBm.txt");  //save FreqDomain
   }*/
  //data.Print();
  //dump(pin[0]);
  std::cout << "--------------------------------------------"<<endl;
  //dump(pin[1]);
  //FloatS1D c1 = data[SITE_1][0];
 // FloatS1D c2 = data[SITE_1][1];
  //DSP.Disconnect(pin,DSP_TO_COAX1);
  //DSP.Disconnect(pin,DSP_TO_COAX2);
 /* 
   DSP.Initialize(pin);
  FloatS1D data(2);
  data[0] = 10e6;
  data[1] = 0.0;
  RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, data);
  DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE);
  if (loops > 1)
    DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
  DSP.DefineWaveform("wave", pin);
  DSP.SetSampleRate("wave", rate);
  DSP.SetPoints("wave", samples);
  DSP.SetLoopCount("wave", loops);
  DSP.Select("wave", pin);
  DSP.Prepare();
  DSP.Start(pin);
  dump(pin);
  rev(pin);
  if (loops > 1)
    for (short i = 0 ; i < loops ; i++)
      DSP.GenerateInternalTriggers(pin);
  TIME.Wait(100e-3);
  if (DSP.Wait(pin) == false)
  {
    FloatM1D data, data_sim(128*2);
    DSP.ReadWaveform("wave", pin, data, data_sim);
    FloatS1D fft = MATH.PowerFFT(data[SITE_1]);
    data.Print();
   
  }
  else
    std::cout << "timeout" << std::endl;
  DSP.DisconnectTrigger(pin, DSP_TRIGGER_START);
  DSP.Disconnect(pin,DSP_TO_COAX1);
  DSP.Disconnect(pin,DSP_TO_COAX2);*/
}
  




//=======================================================================================================
void HBclockTest(PinM pin, FloatS1D clkStartStepStop)
{
  FloatS clkStart = clkStartStepStop[0];
  FloatS clkStep  = clkStartStepStop[1];
  FloatS clkStop  = clkStartStepStop[2];
  FloatM rate = 300.0e6;
  FloatS ddsClk = 125e6;//200e6;
  for(rate = clkStart; rate <= clkStop; rate = rate + clkStep)
  {
      DSP.Initialize(pin);
      DSPDIAG.SetDDS(pin, ddsClk);
      DSP.DefineWaveform("wave", pin);
      DSP.SetSampleRate("wave", rate);
      DSP.SetPoints("wave", 1024);
      DSP.SetLoopCount("wave", 1);
      DSP.Select("wave", pin);
      DSP.Prepare();
      //TIME.Wait(1.0);
      unsigned short regAddr = 0x210;
      unsigned long  regData = 0x0;
      TIME.Wait(1.0);
      //DSPDIAG.DumpRegisters(pin);
      std::cout <<"Clock frequecny = " << rate<< std::endl;
      std::cout <<"Read Data Switch Reg = " <<DSPDIAG.Read(pin, 0x210) << std::endl;
      
      DSPDIAG.SetDDS(pin, ddsClk);
      
      
     //if(rate<=200e6)
     // {
        DSPDIAG.Write(pin, 0x210, 0x40A); //less than 200MHz
        DSPDIAG.Write(pin, 0x210, 0x429); //force for 300MHz
        DSPDIAG.Write(pin, 0x210, 0x419); //force for 300MHz
     // }
   /*  else if (rate>200e6 && rate <=300e6)
      {
        DSPDIAG.Write(pin, 0x210, 0x429); //less than 300MHz
      }
      else if (rate>300e6 && rate <=400e6)
      {
        DSPDIAG.Write(pin, 0x210, 0x019); //less than 400MHz
      }
      else if (rate>400e6 && rate <=600e6)
      {
        DSPDIAG.Write(pin, 0x210, 0x4A5); //less than 600MHz
      }
      else
      {
        DSPDIAG.Write(pin, 0x210, 0x455); //less than 800MHz
      }
      std::cout <<"Data Just Wrote to Switch Reg = " <<(DSPDIAG.Read(pin, 0x210)) << std::endl;
 */   std::cout <<"FPGA Rev = "<< DSPDIAG.GetFPGARevision(pin) << std::endl;
      TIME.Wait(5);
      //DSPDIAG.DumpRegisters(pin);
  }
}


//==========================================================================================================
void dspTest_inputFreqArray(PinM pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS1D inputStartStepStop, BoolS saveFile)
{
  //Generator variable
  FloatS1D FreqLevel(2,0.0);   
  FloatS inputStart = inputStartStepStop[0];
  FloatS inputStep  = inputStartStepStop[1];
  FloatS inputStop  = inputStartStepStop[2];
  FloatS inputFreq  = inputStart;
  FloatS startLevel = 0.0;
  FloatS testLevel  = 0.0; //dBm
  
  IntS count = ((inputStop - inputStart)/inputStep) + 1;
  FloatS levelComp  = 2.0/count; //dBm
  
  //Save file variable
  FloatS2D Results(6,count,0.0);
  FloatS2D Results2(6,count,0.0);
  StringS1D Header(6,"");
  StringS1D Header2(6,"");
  Header[0] = "Freq(Hz)";
  Header[1] = "AmpdBm";
  Header[2] = "THDdB";
  Header[3] = "SINADdB";
  Header[4] = "SNHRdB";
  Header[5] = "SFDRdB";
  
  //HB DSP setup variable
  FloatS Res = 1000;
  FloatM rate = ClkRate;
  FloatS ddsClk = ClkRate;
  UnsignedS point = ClkRate/Res;
  BoolS extClk = false;
  PinM pinslot = "DIGHB74";
  DSP.Initialize(pin);
  DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE);
  DSP.DefineWaveform("wave", pin);
  DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 100e6);
  DSP.SetSampleRate("wave", rate); //163.84e6
  DSP.SetUTPAveraging("wave", avg);
  DSP.SetPoints("wave", point);
  DSP.Select("wave", pin);
  DSP.Prepare();
  TIME.Wait(1);
  IntS i = 0;
  for(inputFreq = inputStart, testLevel = startLevel, i =0; inputFreq <= inputStop; inputFreq = inputFreq + inputStep, testLevel = testLevel + levelComp, i=i+1)
  {  
       FreqLevel[0] = inputFreq;
       FreqLevel[1] = testLevel;
       RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, FreqLevel);
       /*DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 100.0e6);
       if(inputFreq <22.0e6)
       {
        DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 22.0e6);
       }
       DSP.Prepare();*/
       TIME.Wait(200msec);
       //dsptest_dual(pin, ClkRate, avg, debugPlot, inputFreq);
      
      DSP.Start(pin);
      TIME.Wait(avg/Res);
      FloatM2D data, data_sim(2, point);
      DSP.Wait(pin);
      TIME.Wait(200msec);
      DSP.ReadWaveform("wave", pin, data, data_sim);
       //FloatS1D data(DigNumSamples);
      FloatS1D c1(point);
      FloatS1D c2(point);
      c1= data[SITE_1][0];
      //c2= data[SITE_1][1];
      if(debugPlot == true)
      {
        BoolS Persist_Mode = true;
        GNUPlotSV  myPlot("MeasureData", "TimeDomain");
        myPlot.SetPersist(Persist_Mode);
        IntS mySeries = 0;
        //myPlot.PlotTimeDomain(mySeries, c1, ClkRate);   
        //myPlot.Close();  
        
        GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
        my2ndPlot.SetPersist(Persist_Mode);    
        my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
        //my2ndPlot.Close();
      }
    
    
      double chFreq = inputFreq;//10.0e6;
      FloatS outTHD_dB = 0;
      FloatS outSINAD_dB = 0;
      FloatS outSNHR_dB = 0;
      FloatS outSFDR_dB = 0;
      FloatS fundAmp    = 999.99;
      AC(point, c1, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);     
       Results[0][i] = chFreq;
       Results[1][i] = fundAmp;
       Results[2][i] = outTHD_dB;
       Results[3][i] = outSINAD_dB;
       Results[4][i] = outSNHR_dB;
       Results[5][i] = outSFDR_dB;
      std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  "<<chFreq << "Hz is "<< fundAmp     <<"dBm"<<endl;
      std::cout <<"channel " << pin.GetText() << ": THD at  "           <<chFreq << "Hz is "<< outTHD_dB   <<"dBc"<<endl;
      std::cout <<"channel " << pin.GetText() << ": SINAD at  "         <<chFreq << "Hz is "<< outSINAD_dB <<"dB"<<endl;
      std::cout <<"channel " << pin.GetText() << ": SNHR at  "          <<chFreq << "Hz is "<< outSNHR_dB  <<"dB"<<endl;
      std::cout <<"channel " << pin.GetText() << ": SFDR at  "          <<chFreq << "Hz is "<< outSFDR_dB  <<"dB"<<endl;
  } 
  if(saveFile == true)
  {
    IntS slot = 21;
    StringS testName = BoardSerVerRev(slot) +"_HBflatness_" + pin.GetText() + "_" + DateTimeStamp();
     //testName = "DigHsb"+ Tester +"Spec_CLKRate_" + clkRate.GetText();
    WriteSVArray(Results, Header, "/DIGHB_DATA/" + testName+ ".txt");  //save TimeDomain 
  }
  std::cout << "--------------------------------------------"<<endl;
  
  TIME.Wait(1);
}
//================================================================================================



TMResultS CoaxPathTest(PinML pin, 
                               DSPConnectPathS Connect, 
                               FloatS ClkRate, 
                               UnsignedS avg, 
                               BoolS debugPlot, 
                              // FloatS1D inputStartStepStop,
                              FloatS1D Freqs,
                               BoolS MMCX,
                               BoolS OperInteractive,
                               BoolS CoaxFilter,
                               BoolS Factory  )
{ 
   FloatS1D FreqLevel(2,0.0);   
//   FloatS inputStart = inputStartStepStop[0];
//   FloatS inputStep  = inputStartStepStop[1];
//   FloatS inputStop  = inputStartStepStop[2];
//   FloatS inputFreq  = inputStart;
   FloatS inputFreq;
   FloatS startLevel = 11.0; //12.0; //8.0; //9.0;  
   FloatS testLevel  = 11.0; //12.0 ; //8.0; //9.0; 
   FloatS levelComp; //= 0.0625; //dBm
   FloatS tilt = 2.0; //Account for 
   StringS1D               Headers(3);
   StringS                 testName; 
   TMResultS TestResult      = TM_FAIL;
   BoolM     Test_Failed     = false;
   StringS 		bin             = "Pass";
   BoolS			UserQuit        = false;  
   StringS		OperatorString  = "";
   StringS		DlogTestName    = "";
   UnsignedS TNum            = 0;
    //FloatS sinadLLimit = 57.0;
   //PinM pinslot;
   PinM pinslot1;
   IntS channel;
   //IntS sIZE =(((inputStop-inputStart)+1)/inputStep +1);
   IntS sIZE =Freqs.GetSize();//(((inputStop-inputStart)+1)/inputStep +1);
   
   FloatS2D FundAMP(0.0,0.0);
   FundAMP.Resize(3, sIZE);
   
   FloatS2D ACResults(6,sIZE,0.0);
   StringS1D Header(6,"");
   StringS1D Header2(6,"");
   Header[0] = "SampleFreq(MHz)";
   Header[1] = "dBm";
   Header[2] = "THD"; 
   Header[3] = "SINAD";
   Header[4] = "SNHR";
   Header[5] = "SFDR";
   
   StringS programPath = SYS.GetProgramPath();
   
   //This function makes the correct Connections, prints to Dataviewer and returns the J number
    StringS JConn;
    PinM pinslot = JConnections(pin,  MMCX,  Connect, JConn);
   
   IntS digSlotNum;

    for( PinMLIter pinIter = pin.Begin(); !pinIter.End(); pinIter += 1)
        {
            digSlotNum = (*pinIter).GetSlotNumber()[SITE_1];
        }
      
       StringS boardSer = SYSTEMDIAG.ReadSerialNumber(digSlotNum);
       
    if(OperInteractive){
       std::string message;
       IntS Result = PromptUserForOk(message);
       if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
       TestResult= TM_NOTEST;
       return TestResult;}
       }
  
   IntS loopIndex = 0;
   //levelComp = tilt/((inputStop-inputStart)/inputStep);
   levelComp =tilt/1000.0;
        
  UnsignedS loops = 1;
  FloatS Res = 4000;
  FloatM rate = ClkRate;
  FloatS ddsClk = ClkRate;
  UnsignedS point = ClkRate/Res;
  //point = 4096;
  BoolS extClk = false;
 
  PinM pinNext  ;
  
  DSP.Initialize(pin);
  
  if(MMCX != true){  
  DSP.Connect(pin, Connect, DSP_MODE_SE);}

     if (loops > 1)
  DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
    
  DSP.DefineWaveform("wave", pin);
  //DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, inputFreq); //for HSB //////////////////////////////////////////
  
     DSP.SetRange("wave", 1.0); //for HSB

  DSP.SetSampleRate("wave", rate); //163.84e6
    
  DSP.SetUTPAveraging("wave", avg);
   
  DSP.SetPoints("wave", point*loops);
  
  DSP.Select("wave", pin);
  
  DSP.Prepare();
  
    DLOG.Text("");
    DLOG.Text("\t\t\t\t**********TESTING COAX PATH PERFORMANCE**********");
    DLOG.Text("");

    if(MMCX == true){
    ConnectMMCX( pin,  Connect);
    }
  
   //ConnectSDUPower();  // Connect SDU to apply +12V to Ext Coax relays
   
   
   //for(inputFreq = inputStart, testLevel = startLevel; inputFreq <= inputStop; inputFreq = inputFreq + inputStep, testLevel)// = testLevel + levelComp)
   //for(inputFreq = inputStart, testLevel = startLevel; inputFreq <= inputStop; inputFreq = inputFreq + inputStep, testLevel)// = testLevel + levelComp)
   for ( UnsignedS Freq_Index = 0, testLevel = startLevel ; Freq_Index < Freqs.GetSize(); ++Freq_Index ) // 
    {  
        FloatS Freq = Freqs[Freq_Index];       
        FloatS inputFreq = Freq;
        FreqLevel[0] = Freq;
        //FreqLevel[1] = testLevel+  ((inputStart/1e6)*levelComp) +((levelComp*inputStep/1e6)*loopIndex);
        if (Freq_Index == 0){
        FreqLevel[1] = testLevel+  ((Freqs[0]/1e6)*levelComp) +((levelComp*((Freqs[Freq_Index]-Freqs[Freq_Index]))/1e6)*loopIndex);}
        else
        FreqLevel[1] = testLevel+  ((Freqs[0]/1e6)*levelComp) +((levelComp*((Freqs[Freq_Index]-Freqs[Freq_Index-1]))/1e6)*loopIndex);
        
        
        RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, FreqLevel);
       
        //setup external coax filter with ovi control here
        ExtCoaxControl(inputFreq, true, CoaxFilter, Factory); //use bypass only
        TIME.Wait(0.5);
  
  if(extClk == true)
  {
    ddsClk = ClkRate;//100.0e6;
    DSPDIAG.SetDDS(pinslot, ddsClk);  
    DSPDIAG.Write(pinslot, 0x210, 0x700); //ext
  }
  
  TIME.Wait(0.05);
  //TIME.Wait(0.001);
  DSP.Start(pin);
 
  TIME.Wait(avg/Res);
  FloatM2D data, data_sim(2, point*loops);
  DSP.Wait(pin);
 ///// 
//DSPDIAG.DumpRegisters(pinslot);
  //IntS readdata = DSPDIAG.Read( pinslot, 0x0304);
  
  /////
  DSP.ReadWaveform("wave", pin, data, data_sim);
   //FloatS1D data(DigNumSamples);
  FloatS1D c1(point*loops);
  FloatS1D c2(point*loops);
  c1= data[SITE_1][0];
  //c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c1, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
    //my2ndPlot.Close();
  }
  IntS pincount = pin.GetNumPins();
  if(pincount >1)
  {
  c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c2, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c2, ClkRate);
    //my2ndPlot.Close();
  }
  
  }
  //double chFreq = inputFreq;//10.0e6;
  double chFreq = Freq;//10.0e6;
  FloatS outTHD_dB = 0;
  FloatS outSINAD_dB = 0;
  FloatS outSNHR_dB = 0;
  FloatS outSFDR_dB = 0;
  FloatS fundAmp    = 999.99;
  //FloatS2D FundAMP(0.0,0.0);
  
 //  FundAMP.Resize(2, 100);
  
  /////////////////////////////////////////  
   FloatS loLimit      = 1.0;      FloatS hiLimit      = 5;
   FloatS loLimitTHD   = -140;   FloatS hiLimitTHD   = -50;
   FloatS loLimitSINAD = 57;     FloatS hiLimitSINAD = 120;
   FloatS loLimitSNHR  = 45;     FloatS hiLimitSNHR  = 100;
   FloatS loLimitSFDR  = 80;     FloatS hiLimitSFDR  = 120; 
  /////////////////////////////////////////  
  
  
                
  AC(point, c1, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);     
  FundAMP[0][loopIndex] = inputFreq;
  FundAMP[1][loopIndex] = fundAmp;
    if(ClkRate > 250e6)
    //{sinadLLimit = 50;}
    {loLimitSINAD = 50;
     loLimitSINAD = 45;}
    FloatS templevel = FreqLevel[1];
    
        ACResults[0][loopIndex] = inputFreq/1e6; 
        ACResults[1][loopIndex] = fundAmp; 
        ACResults[2][loopIndex] = outTHD_dB;
        ACResults[3][loopIndex] = outSINAD_dB; 
        ACResults[4][loopIndex] = outSNHR_dB; 
        ACResults[5][loopIndex] = outSFDR_dB;  
    
    //New DLOGGING
        DlogTestName = pin[0].GetText() + " AMPL  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz RFlevel = "  +templevel;
        DLOG.Value(fundAmp, (loLimit) , (hiLimit), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = pin[0].GetText() + " THD   at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
        DLOG.Value(outTHD_dB, (loLimitTHD) , (hiLimitTHD), "", DlogTestName, bin, Test_Failed,++TNum);
        DlogTestName = pin[0].GetText() + " SINAD at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
        DLOG.Value(outSINAD_dB, (loLimitSINAD) , (hiLimitSINAD), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = pin[0].GetText() + " SNHR  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
        DLOG.Value(outSNHR_dB, (loLimitSNHR) , (hiLimitSNHR), "", DlogTestName, bin, Test_Failed, ++TNum);
        DlogTestName = pin[0].GetText() + " SFDR  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
        DLOG.Value(outSFDR_dB, (loLimitSFDR) , (hiLimitSFDR), "", DlogTestName, bin, Test_Failed,++TNum);
        
    
 
  if(pincount >1)
  {
  
      AC(point, c2, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);  
      FundAMP[2][loopIndex] = fundAmp;
      //2nd Chan
       // DLOG.Text("-------------------------------------------------------------------------------");
        DlogTestName = pin[1].GetText() + " AMPL  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
        DLOG.Value(fundAmp, (loLimit) , (hiLimit), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[1].GetText() + " THD   at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outTHD_dB, (loLimitTHD) , (hiLimitTHD), "", DlogTestName, bin, Test_Failed,++TNum);
//        DlogTestName = pin[1].GetText() + " SINAD at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSINAD_dB, (loLimitSINAD) , (hiLimitSINAD), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[1].GetText() + " SNHR  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSNHR_dB, (loLimitSNHR) , (hiLimitSNHR), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[1].GetText() + " SFDR  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSFDR_dB, (loLimitSFDR) , (hiLimitSFDR), "", DlogTestName, bin, Test_Failed,++TNum);
    

    }
  ++loopIndex;
  
  
 TIME.Wait(1msec); 
 
   
}

if(!MMCX){
      testName = "MCX-CoaxPath";}
      else {
      testName = "MMCX-CoaxPath";}
      StringS date = DateTimeStamp();
      
StringS OutputFileName = "/DIGHB_DATA/"+testName+"_"+JConn+"_"+pin[0].GetText()+"_"+boardSer+"_"+ date +".txt";

WriteSVArray(ACResults, Header, OutputFileName );  //save FreqDomain*/

    DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult;   
       
       //**********************************************************************
       //*********************Try insert end sptest_dual here ********************
  
}   

//////////////////////////////insert flatness function
TMResultS CoaxPathFlatnessTest(PinML pin, 
                               DSPConnectPathS Connect, 
                               FloatS ClkRate, 
                               UnsignedS avg, 
                               BoolS debugPlot, 
                               FloatS1D inputStartStepStop,
                               BoolS MMCX,
                               BoolS OperInteractive, 
                               BoolS Factory
                             )
{ 
   FloatS1D FreqLevel(2,0.0);   
   FloatS inputStart = inputStartStepStop[0];
   FloatS inputStep  = inputStartStepStop[1];
   FloatS inputStop  = inputStartStepStop[2];
   FloatS inputFreq  = inputStart;
   FloatS startLevel = 11.5;    
   FloatS testLevel  = 11.5;
   FloatS levelComp; //= 0.0625; //dBm
   FloatS tilt = 2.0; //Account for 
   StringS1D               Headers(3);
   StringS                 testName; 
   TMResultS TestResult      = TM_FAIL;
   BoolM     Test_Failed     = false;
   StringS 		bin             = "Pass";
   BoolS			UserQuit        = false;  
   StringS		OperatorString  = "";
   StringS		DlogTestName    = "";
   UnsignedS TNum            = 0;
    //FloatS sinadLLimit = 57.0;
   //PinM pinslot;
   PinM pinslot1;
   IntS channel;
   IntS sIZE =(((inputStop-inputStart)+1)/inputStep +1);
   FloatS2D FundAMP(0.0,0.0);
   FundAMP.Resize(3, sIZE);
   
   StringS programPath = SYS.GetProgramPath();
   
   //This function makes the correct Connections, prints to Dataviewer and returns the J number
    StringS JConn;
    PinM pinslot = JConnections(pin,  MMCX,  Connect, JConn);
   
       Headers[0]  = "Freq [MHz]";     
       Headers[1] = "1st DigHB CH";
       Headers[2] = "2nd DigHB CH";
   
      IntS digSlotNum;

      for( PinMLIter pinIter = pin.Begin(); !pinIter.End(); pinIter += 1)
        {
            digSlotNum = (*pinIter).GetSlotNumber()[SITE_1];
        }
      
       StringS boardSer = SYSTEMDIAG.ReadSerialNumber(digSlotNum);
       
    if(OperInteractive){
       std::string message;
       IntS Result = PromptUserForOk(message);
       if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
       TestResult= TM_NOTEST;
       return TestResult;}
       }
    //********************************************************
    StringS Clock;
    if(ClkRate<= 250e6){
       Clock ="250_";}
    else
       Clock ="400_";
    
    if(!MMCX){
      testName = "MCX-CoaxPathFlatness_"+Clock+"MHz";}
      else {
      testName = "MMCX-CoaxPathFlatness_"+Clock+"MHz";}
      StringS date = DateTimeStamp();
      
     const char* testNames[2] = {"CoaxPathFlatness_250",
                                "CoaxPathFlatness_400"
                                }; 
      
      
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
                                                                
    FloatS2D FreqAndLimits_250,FreqAndLimits_400 ; // Index 0 -> Etc Freq, LowLim, HighLim  
    if(ClkRate<= 250e6){
    FreqAndLimits_250 = Globals::ReadSrcFile(freqFiles[0]); }
    else
    FreqAndLimits_400 = Globals::ReadSrcFile(freqFiles[1]);   
  
   IntS loopIndex = 0;
   //levelComp = tilt/((inputStop-inputStart)/inputStep);
   levelComp =tilt/1000.0;
        
  UnsignedS loops = 1;
  FloatS Res = 1000;
  FloatM rate = ClkRate;
  FloatS ddsClk = ClkRate;
  UnsignedS point = ClkRate/Res;
  //point = 4096;
  BoolS extClk = false;
 
  PinM pinNext  ;
  
  DSP.Initialize(pin);
  if(MMCX != true){ 
  
  DSP.Connect(pin, Connect, DSP_MODE_SE);}

  
  if (loops > 1)
    DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
  DSP.DefineWaveform("wave", pin);
  //DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, inputFreq); //for HSB
     DSP.SetRange("wave", 1.0); //for HSB
  DSP.SetSampleRate("wave", rate); //163.84e6

  DSP.SetUTPAveraging("wave", avg);
  DSP.SetPoints("wave", point*loops);
  DSP.Select("wave", pin);
  DSP.Prepare();
  
    if(MMCX == true){
    ConnectMMCX( pin,  Connect);
  
  }
  
  
    DLOG.Text("");
    DLOG.Text("\t\t\t\t**********TESTING COAX PATH FLATNESS**********");
    DLOG.Text("");
 
   for(inputFreq = inputStart, testLevel = startLevel; inputFreq <= inputStop; inputFreq = inputFreq + inputStep, testLevel)// = testLevel + levelComp)
   
   {  
               
        FreqLevel[0] = inputFreq;
        FreqLevel[1] = testLevel+  ((inputStart/1e6)*levelComp) +((levelComp*inputStep/1e6)*loopIndex);
        //FreqLevel[1] = testLevel;
        RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, FreqLevel);
       
        //setup external coax filter with ovi control here
        ExtCoaxControl(inputFreq, false, false, Factory); //use bypass only
        
        
  if(extClk == true)
  {
    ddsClk = ClkRate;//100.0e6;
    //DSPDIAG.SetDDS(pinslot, ddsClk);  
    DSPDIAG.Write("Slot3_DIG_1", 0x210, 0x700); //ext
    
//    if(digSlotNum == 8){
//    
//    DSPDIAG.Write("DIGHB21", 0x210, 0x700); //ext
//    }
//    else 
//    DSPDIAG.Write("DIGHB17", 0x210, 0x700); //ext
  }
  
  TIME.Wait(0.05);
  DSP.Start(pin);
 
  TIME.Wait(avg/Res);
  FloatM2D data, data_sim(2, point*loops);
  DSP.Wait(pin);
 ///// 
//DSPDIAG.DumpRegisters(pinslot);
  //IntS readdata = DSPDIAG.Read( pinslot, 0x0304);
  
  /////
  DSP.ReadWaveform("wave", pin, data, data_sim);
   //FloatS1D data(DigNumSamples);
  FloatS1D c1(point*loops);
  FloatS1D c2(point*loops);
  c1= data[SITE_1][0];
  //c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c1, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
    //my2ndPlot.Close();
  }
  IntS pincount = pin.GetNumPins();
  if(pincount >1)
  {
  c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c2, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c2, ClkRate);
    //my2ndPlot.Close();
  }
  
  }
  double chFreq = inputFreq;//10.0e6;
  FloatS outTHD_dB = 0;
  FloatS outSINAD_dB = 0;
  FloatS outSNHR_dB = 0;
  FloatS outSFDR_dB = 0;
  FloatS fundAmp    = 999.99;
  
  
  /////////////////////////////////////////  
   FloatS loLimit      = -10;      FloatS hiLimit      = 10;
   FloatS loLimitTHD   = -140;   FloatS hiLimitTHD   = -50;
   FloatS loLimitSINAD = 57;     FloatS hiLimitSINAD = 120;
   FloatS loLimitSNHR  = 45;     FloatS hiLimitSNHR  = 100;
   FloatS loLimitSFDR  = 80;     FloatS hiLimitSFDR  = 120; 
  /////////////////////////////////////////  
  
  
                
  AC(point, c1, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);     
  FundAMP[0][loopIndex] = inputFreq;
  FundAMP[1][loopIndex] = fundAmp;
    if(ClkRate > 250e6)
    //{sinadLLimit = 50;}
    {loLimitSINAD = 50;
     loLimitSINAD = 45;}
    FloatS templevel = FreqLevel[1];
    //New DLOGGING
    
    
        DlogTestName = pin[0].GetText() + " AMPL  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz RFlevel = "  +templevel;
        //DLOG.Value(fundAmp, (loLimit) , (hiLimit), "", DlogTestName, bin, Test_Failed, ++TNum);
        if(ClkRate <=250e6){
                DLOG.Value(fundAmp, FloatS(FreqAndLimits_250[loopIndex][1]), FloatS(FreqAndLimits_250[loopIndex][2]), "", DlogTestName, bin, Test_Failed, ++TNum);
        }
        else
        DLOG.Value(fundAmp, FloatS(FreqAndLimits_400[loopIndex][1]), FloatS(FreqAndLimits_400[loopIndex][2]), "", DlogTestName, bin, Test_Failed, ++TNum);
      
        
       // FloatS(FreqAndLimits[i][1]), FloatS(FreqAndLimits[i][2])
//        DlogTestName = pin[0].GetText() + " THD   at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outTHD_dB, (loLimitTHD) , (hiLimitTHD), "", DlogTestName, bin, Test_Failed,++TNum);
//        DlogTestName = pin[0].GetText() + " SINAD at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSINAD_dB, (loLimitSINAD) , (hiLimitSINAD), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[0].GetText() + " SNHR  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSNHR_dB, (loLimitSNHR) , (hiLimitSNHR), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[0].GetText() + " SFDR  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSFDR_dB, (loLimitSFDR) , (hiLimitSFDR), "", DlogTestName, bin, Test_Failed,++TNum);
        
    
 
  if(pincount >1)
  {
  
      AC(point, c2, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);  
      FundAMP[2][loopIndex] = fundAmp;
      //2nd Chan
       // DLOG.Text("-------------------------------------------------------------------------------");
        DlogTestName = pin[1].GetText() + " AMPL  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
        DLOG.Value(fundAmp, (loLimit) , (hiLimit), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[1].GetText() + " THD   at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outTHD_dB, (loLimitTHD) , (hiLimitTHD), "", DlogTestName, bin, Test_Failed,++TNum);
//        DlogTestName = pin[1].GetText() + " SINAD at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSINAD_dB, (loLimitSINAD) , (hiLimitSINAD), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[1].GetText() + " SNHR  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSNHR_dB, (loLimitSNHR) , (hiLimitSNHR), "", DlogTestName, bin, Test_Failed, ++TNum);
//        DlogTestName = pin[1].GetText() + " SFDR  at " + (inputFreq/1e6).GetText() +" MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz";
//        DLOG.Value(outSFDR_dB, (loLimitSFDR) , (hiLimitSFDR), "", DlogTestName, bin, Test_Failed,++TNum);
    

    }
  ++loopIndex;
  
  
 TIME.Wait(1msec); 
 
   
}

//if(!MMCX){
//      testName = "MCX-CoaxPathFlatness_"+ClkRate/1e6+"MHz";}
//      else {
//      testName = "MMCX-CoaxPathFlatness_"+ClkRate/1e6+"MHz";}
//      StringS date = DateTimeStamp();
      
StringS OutputFileName = "/DIGHB_DATA/"+testName+"_"+JConn+"_"+pin[0].GetText()+"_"+boardSer+"_"+ date +".txt";

WriteSVArray(FundAMP, Headers, OutputFileName );  //save FreqDomain*/

    DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult;   
     
}   


//////////////////////////
//==========================================================================================================
void dsptest_dualFilterTest(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS inputFreq, FloatS loLim, FloatS hiLim)
{
  //rev(pin);
  UnsignedS loops = 1;
  FloatS Res = 1000;
  FloatM rate = ClkRate;
  FloatS ddsClk = ClkRate;
  UnsignedS point = ClkRate/Res;
  //point = 4096;
  BoolS extClk = false;
  PinM pinslot = pin.GetPinM();//"DIGHB45";
  PinM pinNext  ;//"DIGHB22";HBIRD.WW20140826
  
  //PinML otherpin  = "+DIGHB22+DIGHB23+DIGHB24";
  //DSP.Initialize(otherpin);
  DSP.Initialize(pin);
  
  DSP.Connect(pin, DSP_TO_COAX1, DSP_MODE_SE);
  //DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE);
     //DSP.SetOffsetMode      (pin, DSP_OFFSET_GROUND); //for HSB
     //DSP.SetCommonModeOffset(pin, 0.0);               //for HSB
  
  //DSPDIAG.Write(pinslot, 0x0304, 0x2300000); //connect other opamp on the same adc to ground
  if (loops > 1)
    DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
  DSP.DefineWaveform("wave", pin);
  DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 22e6); //for HSB
     //DSP.SetRange("wave", 1.0); //for HSB
  DSP.SetSampleRate("wave", rate); //163.84e6

  DSP.SetUTPAveraging("wave", avg);
  DSP.SetPoints("wave", point*loops);
  DSP.Select("wave", pin);
  DSP.Prepare();
  //DSPDIAG.Write(pinslot, 0x0304, 0x2100000); //connect other opamp on the same adc to ground
  //unsigned long readReg = DSPDIAG.Read(pinslot, 0x0304);
  if(extClk == true)
  {
    ddsClk = ClkRate;//100.0e6;
    DSPDIAG.SetDDS(pinslot, ddsClk);  
    DSPDIAG.Write(pinslot, 0x210, 0x700); //ext   
  }
  //DSP.Connect("DIGHB22", DSP_TO_COAX2, DSP_MODE_SE);
  //DSPDIAG.SetDDS(pinslot, ddsClk);
  //DSPDIAG.Write(pinslot, 0x210, 0x40A); //less than 200MHz
  TIME.Wait(1);
  DSP.Start(pin);
 // DSPDIAG.DumpRegisters(pinslot);
 // DSPDIAG.DumpRegisters(pinNext);
  TIME.Wait(avg/Res);
  FloatM2D data, data_sim(2, point*loops);
  DSP.Wait(pin);
  //cout << DSP.Wait(pin) <<endl;
  
  DSP.ReadWaveform("wave", pin, data, data_sim);
   //FloatS1D data(DigNumSamples);
  FloatS1D c1(point*loops);
  FloatS1D c2(point*loops);
  c1= data[SITE_1][0];
  //c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c1, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
    //my2ndPlot.Close();
  }
  IntS pincount = pin.GetNumPins();
  if(pincount >1)
  {
  c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c2, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c2, ClkRate);
    //my2ndPlot.Close();
  }
  
  }
  double chFreq = inputFreq;//10.0e6;
  FloatS outTHD_dB = 0;
  FloatS outSINAD_dB = 0;
  FloatS outSNHR_dB = 0;
  FloatS outSFDR_dB = 0;
  FloatS fundAmp    = 999.99;
 // for (int index=0 ; index < pin.GetNumPins() ; ++index)  //This will work bring 20140911
  //  pin[index].Print();
   
  AC(point, c1, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);  
  
  TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Pass";
    BoolS			UserQuit        = false;  
    StringS		OperatorString  = "";
    StringS		DlogTestName    = "";
    UnsignedS TNum            ;//= 0;
    FloatS sinadLLimit = 57.0;
    FloatS sinadHLimit = 120.0;
    if(ClkRate > 250e6)
    {sinadLLimit = 50;}
    


    DlogTestName =  pin[0].GetText() + " Ampl at " + (inputFreq/1E6).GetText() +"MHz at Sample Clock " + (ClkRate/1e6).GetText() + "MHz";
   DLOG.Value(fundAmp, loLim , hiLim, "", DlogTestName, bin, Test_Failed, ++TNum);
   // DLOG.Value(fundAmp, (-10) , (10), "", DlogTestName, bin, Test_Failed, ++TNum);
    //DlogTestName = "Chan1 SINAD at " + inputFreq.GetText() +"Hz at Sample Clock " + ClkRate.GetText() + "MHz";
    //DLOG.Value(outSINAD_dB, sinadLLimit , sinadHLimit, "", DlogTestName, bin, Test_Failed, ++TNum);
  if(pincount >1)
  {
      AC(point, c2, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp); 
      
      //DlogTestName =  pin[index+1].Print()+ " Ampl at " + inputFreq.GetText() +"Hz at Sample Clock " + ClkRate.GetText() + "MHz";
      
      DlogTestName = pin[1].GetText() + " Ampl at " + (inputFreq/1E6).GetText() +"MHz at Sample Clock " + (ClkRate/1e6).GetText() + "MHz";
      DLOG.Value(fundAmp, loLim , hiLim, "", DlogTestName, bin, Test_Failed, ++TNum);
    //DLOG.Value(fundAmp, (-10) , (10), "", DlogTestName, bin, Test_Failed, ++TNum);
     // std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
  }
  
 

  
}

TMResultS Test22MHZ_LPF(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS1D inputStartStepStop,BoolS MMCX,
                               BoolS OperInteractive,DSPConnectPathS Connect, BoolS Factory)
{ 
   FloatS1D FreqLevel(2,0.0);   
   FloatS inputStart = inputStartStepStop[0];
   FloatS inputStep  = inputStartStepStop[1];
   FloatS inputStop  = inputStartStepStop[2];
   FloatS inputFreq  = inputStart;
   FloatS startLevel = 9.0;   //changed to 9 to account for 3dB pad on splitter was 6
   FloatS testLevel  = 9.0; //dBm
   
   FloatS levelComp; //= 0.0625; //dBm
   FloatS tilt = 2.0; //Account for 
   StringS1D               Headers(3);
   StringS                 testName; 
   
    TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Pass";
    BoolS			UserQuit        = false;  
    StringS		OperatorString  = "";
    StringS		DlogTestName    = "";
    UnsignedS TNum            ;//= 0;
   
   unsigned long revision,rev1,rev2,rev3 = 0;
   StringS  commentString;
   IntS FreqIndexStep = 1;
   IntS sIZE =(((inputStop-inputStart)+1)/inputStep +1);
   FloatS2D FundAMP(0.0,0.0);
   FundAMP.Resize(3, sIZE);
   
  
   IntS channel, digSlotNum;
   
   //Display Connections to Dataviewer and return the J number
   StringS JConn;
   PinM pinslot = JConnections(pin,  MMCX,  Connect, JConn);
  
   Headers[0]  = "Freq [MHz]";     
   Headers[1] = "1st DigHB CH";
   Headers[2] = "2nd DigHB CH";
   
     for( PinMLIter pinIter = pin.Begin(); !pinIter.End(); pinIter += 1)
        {
            digSlotNum = (*pinIter).GetSlotNumber()[SITE_1];
        }
      
       StringS boardSer = SYSTEMDIAG.ReadSerialNumber(digSlotNum);
 
      if(OperInteractive){  
        std::string message;
       IntS Result = PromptUserForOk(message);
       if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
       TestResult= TM_NOTEST;
       return TestResult;}
        }
      // PromptUserForOk(message);
    //********************************************************
    
    IntS loopIndex = 0;
    const char* testNames[1] = {"22_LPF"};
                            
    const char* Comment = "";
    
    Headers[0]  = "Freq [MHz]";
                                
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
                                                                
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim    
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);   
    FundAMP.Resize(3, FreqAndLimits.GetSize(2));
   //*************************************************     
    DLOG.Text("");
    DLOG.Text("\t\t\t\t**********TESTING 22 MHz LPF**********");
    DLOG.Text("");
   
  
   
   for (int i = 0, testLevel = startLevel; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep,testLevel = testLevel + levelComp)
            {
                //FloatS SourceFrequency = FreqAndLimits[i][0];
    inputFreq = FreqAndLimits[i][0];
   
  // for(inputFreq = inputStart, testLevel = startLevel; inputFreq <= inputStop; inputFreq = inputFreq + inputStep, testLevel = testLevel + levelComp)
  // {  
        FreqLevel[0] = inputFreq;
        FreqLevel[1] = testLevel;
        RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, FreqLevel);
        //setup external coax filter with ovi control here
        //if testing onboard 22mhz filter the external coax alway bypass
        //end--------
        ExtCoaxControl(inputFreq, false, false, Factory);
        TIME.Wait(50msec);
        FloatS loLim = FloatS(FreqAndLimits[i][1]);
        FloatS hiLim = FloatS(FreqAndLimits[i][2]);
        //*********************
  UnsignedS loops = 1;
  
  FloatS Res = 1000;
  FloatM rate = ClkRate;
  FloatS ddsClk = ClkRate;
  UnsignedS point = ClkRate/Res;
  //point = 4096;
  BoolS extClk = false;
  PinM pinslot1 = pin.GetPinM();//"DIGHB45";
  PinM pinNext  ;//"DIGHB22";HBIRD.WW20140826
  
  
  DSP.Initialize(pin);
  if(MMCX != true){ 
    DSP.Connect(pin, Connect, DSP_MODE_SE);}
  
  
  //DSPDIAG.Write(pinslot, 0x0304, 0x2300000); //connect other opamp on the same adc to ground
  if (loops > 1)
    DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
  DSP.DefineWaveform("wave", pin);
  //DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 22e6); //for HSB
  //DSP.SetFilter("wave",DSP_FILTER_BANDPASS,300e6);
     //DSP.SetRange("wave", 1.0); //for HSB
  DSP.SetSampleRate("wave", rate); //163.84e6

  DSP.SetUTPAveraging("wave", avg);
  DSP.SetPoints("wave", point*loops);
  DSP.Select("wave", pin);
  DSP.Prepare();
  //DSPDIAG.Write(pinslot, 0x0304, 0x2100000); //connect other opamp on the same adc to ground
  //unsigned long readReg = DSPDIAG.Read(pinslot, 0x0304);
  
  
  if(MMCX == true){
    ConnectMMCX( pin,  Connect);
  
  }
  
  
  if(extClk == true)
  {
    ddsClk = ClkRate;//100.0e6;
    DSPDIAG.SetDDS(pinslot, ddsClk);  
    DSPDIAG.Write(pinslot, 0x210, 0x700); //ext   
  }
  //DSP.Connect("DIGHB22", DSP_TO_COAX2, DSP_MODE_SE);
  //DSPDIAG.SetDDS(pinslot, ddsClk);
  //DSPDIAG.Write(pinslot, 0x210, 0x40A); //less than 200MHz
  //TIME.Wait(1);
   TIME.Wait(0.05);
  DSP.Start(pin);
 // DSPDIAG.DumpRegisters(pinslot);
 // DSPDIAG.DumpRegisters(pinNext);
  TIME.Wait(avg/Res);
  FloatM2D data, data_sim(2, point*loops);
  DSP.Wait(pin);
  //cout << DSP.Wait(pin) <<endl;
  
  DSP.ReadWaveform("wave", pin, data, data_sim);
   //FloatS1D data(DigNumSamples);
  FloatS1D c1(point*loops);
  FloatS1D c2(point*loops);
  c1= data[SITE_1][0];
  //c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c1, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
    //my2ndPlot.Close();
  }
  IntS pincount = pin.GetNumPins();
  if(pincount >1)
  {
  c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c2, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c2, ClkRate);
    //my2ndPlot.Close();
  }
  
  }
  double chFreq = inputFreq;//10.0e6;
  FloatS outTHD_dB = 0;
  FloatS outSINAD_dB = 0;
  FloatS outSNHR_dB = 0;
  FloatS outSFDR_dB = 0;
  FloatS fundAmp    = 999.99;
 // for (int index=0 ; index < pin.GetNumPins() ; ++index)  //This will work bring 20140911
  //  pin[index].Print();
   
  AC(point, c1, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);
  FundAMP[0][loopIndex] = inputFreq;
  FundAMP[1][loopIndex] = fundAmp;
  
    FloatS sinadLLimit = 57.0;
    FloatS sinadHLimit = 120.0;
    if(ClkRate > 250e6)
    {sinadLLimit = 50;}
    
    
    

    DlogTestName =  pin[0].GetText() + " Ampl at " + (inputFreq/1E6).GetText() +"MHz at Sample Clock " + (ClkRate/1e6).GetText() + "MHz";
   DLOG.Value(fundAmp, loLim , hiLim, "", DlogTestName, bin, Test_Failed, ++TNum);
   // DLOG.Value(fundAmp, (-10) , (10), "", DlogTestName, bin, Test_Failed, ++TNum);
    //DlogTestName = "Chan1 SINAD at " + inputFreq.GetText() +"Hz at Sample Clock " + ClkRate.GetText() + "MHz";
    //DLOG.Value(outSINAD_dB, sinadLLimit , sinadHLimit, "", DlogTestName, bin, Test_Failed, ++TNum);
  if(pincount >1)
  {
      AC(point, c2, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp); 
      FundAMP[2][loopIndex] = fundAmp;
      //DlogTestName =  pin[index+1].Print()+ " Ampl at " + inputFreq.GetText() +"Hz at Sample Clock " + ClkRate.GetText() + "MHz";
      
      DlogTestName = pin[1].GetText() + " Ampl at " + (inputFreq/1E6).GetText() +"MHz at Sample Clock " + (ClkRate/1e6).GetText() + "MHz";
      DLOG.Value(fundAmp, loLim , hiLim, "", DlogTestName, bin, Test_Failed, ++TNum);
    //DLOG.Value(fundAmp, (-10) , (10), "", DlogTestName, bin, Test_Failed, ++TNum);
     // std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
  }
  
 
  //std::cout << "--------------------------------------------"<<endl;
  ++loopIndex;
  
}

        
      if(!MMCX){
      testName = "MMCX-22MHz_LPF";}
      else {
      testName = "MCX-22MHz LPF";}
      StringS date = DateTimeStamp();
      
StringS OutputFileName = "/DIGHB_DATA/"+testName+"_"+JConn+"_"+pin[0].GetText()+"_"+boardSer+"_"+ date +".txt";

WriteSVArray(FundAMP, Headers, OutputFileName ); 
        
           DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult;   
   }
   
 TMResultS TestBPF(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS1D inputStartStepStop,BoolS MMCX,
                               BoolS OperInteractive,DSPConnectPathS Connect, IntS BPF, BoolS Factory)
{ 
   FloatS1D FreqLevel(2,0.0);   
   FloatS inputStart = inputStartStepStop[0];
   FloatS inputStep  = inputStartStepStop[1];
   FloatS inputStop  = inputStartStepStop[2];
   FloatS inputFreq  = inputStart;
   FloatS startLevel = 9;   //changed to 9 to account for 3dB pad on splitter was 6
   //FloatS testLevel  = 9.0; //dBm
   
   FloatS levelComp; //= 0.0625; //dBm
   FloatS tilt = 2.0; //Account for 
   StringS1D               Headers(3);
   StringS                 testName; 
   
    TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Pass";
    BoolS			UserQuit        = false;  
    StringS		OperatorString  = "";
    StringS		DlogTestName    = "";
    UnsignedS TNum            ;//= 0;
   
   unsigned long revision,rev1,rev2,rev3 = 0;
   StringS  commentString;
   IntS FreqIndexStep = 1;
   IntS sIZE =(((inputStop-inputStart)+1)/inputStep +1);
   FloatS2D FundAMP(0.0,0.0);
   FundAMP.Resize(3, sIZE);
   FloatS2D tempArray(0.0,0.0);
   FloatS1D tempArray2(0.0);
   //tempArray.Resize(2,sIZE);
   FloatS tempData;
   IntS channel, digSlotNum;
   
   //Display Connections to Dataviewer and return the J number
   StringS JConn;
   PinM pinslot = JConnections(pin,  MMCX,  Connect, JConn);
  
   Headers[0]  = "Freq [MHz]";     
   Headers[1] = "1st DigHB CH";
   Headers[2] = "2nd DigHB CH";
   
     for( PinMLIter pinIter = pin.Begin(); !pinIter.End(); pinIter += 1)
        {
            digSlotNum = (*pinIter).GetSlotNumber()[SITE_1];
        }
      
       StringS boardSer = SYSTEMDIAG.ReadSerialNumber(digSlotNum);
 
      if(OperInteractive){  
        std::string message;
       IntS Result = PromptUserForOk(message);
       if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
       TestResult= TM_NOTEST;
       return TestResult;}
        }
      // PromptUserForOk(message);
    //********************************************************
    
    IntS loopIndex = 0;
       
    const char* testNames[2] = {"150BPFLimits",
                                "300BPFLimits"
                                }; 
                            
    const char* Comment = "";
    
    Headers[0]  = "Freq [MHz]";
    
   
                                
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
      
     FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim  
    if(BPF == 150){
    startLevel = 8.5; //9.0;
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);
    
        }
    else
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[1]); 
    
      
      
    //FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim    
   // FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);   
   FundAMP.Resize(3, FreqAndLimits.GetSize(2));
   tempArray.Resize(2,FreqAndLimits.GetSize(2));
   //tempArray2.Resize(1,FreqAndLimits.GetSize());
  
   //*************************************************     
    DLOG.Text("");
      if(MMCX){
      testName = "MMCX "+JConn+" "+BPF+"MHz BPF";}
      else
      testName = "MCX "+JConn+" "+BPF+"MHz BPF";
    DLOG.Text("\t\t\t\t**********TESTING "+ testName+ "**********");
    DLOG.Text("");
   
  for (int i = 0; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep)      {
   //for (int i = 0, testLevel = startLevel; i < FreqAndLimits.GetSize(2); i+=FreqIndexStep,testLevel = testLevel + levelComp)            {
                //FloatS SourceFrequency = FreqAndLimits[i][0];
    inputFreq = FreqAndLimits[i][0];
   
  // for(inputFreq = inputStart, testLevel = startLevel; inputFreq <= inputStop; inputFreq = inputFreq + inputStep, testLevel = testLevel + levelComp)
  // {  
        FreqLevel[0] = inputFreq;
        FreqLevel[1] = startLevel; //testLevel;
        RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, FreqLevel);
        //setup external coax filter with ovi control here
        //if testing onboard baqndpass filters, the external coax alway bypass
        //end--------
        ExtCoaxControl(inputFreq, false, false, Factory);
        TIME.Wait(50msec);
        FloatS loLim = FloatS(FreqAndLimits[i][1]);
        FloatS hiLim = FloatS(FreqAndLimits[i][2]);
        //*********************
  UnsignedS loops = 1;
  FloatS Res = 1000;
  FloatM rate = ClkRate;
  FloatS ddsClk = ClkRate;
  UnsignedS point = ClkRate/Res;
  //point = 4096;
  BoolS extClk = false;
  PinM pinslot = pin.GetPinM();//"DIGHB45";
  PinM pinNext  ;//"DIGHB22";HBIRD.WW20140826
  
  
  DSP.Initialize(pin);
  
  if(MMCX != true){ 
  DSP.Connect(pin, Connect, DSP_MODE_SE);}
  
  
  //DSPDIAG.Write(pinslot, 0x0304, 0x2300000); //connect other opamp on the same adc to ground
  if (loops > 1)
    DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
  DSP.DefineWaveform("wave", pin);
  
  //ENTER THE PROPER SYNTAX HERE? For BandPass Filters
  
 //DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 22e6); //for HSB
  DSP.SetFilter("wave",DSP_FILTER_BANDPASS,(BPF*1e6));
     //DSP.SetRange("wave", 1.0); //for HSB
  //***************************************************   
     
     
  DSP.SetSampleRate("wave", rate); //163.84e6

  DSP.SetUTPAveraging("wave", avg);
  DSP.SetPoints("wave", point*loops);
  DSP.Select("wave", pin);
  DSP.Prepare();
  
  if(MMCX == true){
    ConnectMMCX( pin,  Connect);
  
  }
  
  if(extClk == true)
  {
    ddsClk = ClkRate;//100.0e6;
    DSPDIAG.SetDDS(pinslot, ddsClk);  
    DSPDIAG.Write(pinslot, 0x210, 0x700); //ext   
  }
  //DSP.Connect("DIGHB22", DSP_TO_COAX2, DSP_MODE_SE);
  //DSPDIAG.SetDDS(pinslot, ddsClk);
  //DSPDIAG.Write(pinslot, 0x210, 0x40A); //less than 200MHz
  //TIME.Wait(1);
   TIME.Wait(0.05);
  DSP.Start(pin);
 // DSPDIAG.DumpRegisters(pinslot);
 // DSPDIAG.DumpRegisters(pinNext);
  TIME.Wait(avg/Res);
  FloatM2D data, data_sim(2, point*loops);
  DSP.Wait(pin);
  //cout << DSP.Wait(pin) <<endl;
  
  DSP.ReadWaveform("wave", pin, data, data_sim);
   //FloatS1D data(DigNumSamples);
  FloatS1D c1(point*loops);
  FloatS1D c2(point*loops);
  c1= data[SITE_1][0];
  //c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c1, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
    //my2ndPlot.Close();
  }
  IntS pincount = pin.GetNumPins();
  if(pincount >1)
  {
  c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c2, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c2, ClkRate);
    //my2ndPlot.Close();
  }
  
  }
  double chFreq = inputFreq;//10.0e6;
  FloatS outTHD_dB = 0;
  FloatS outSINAD_dB = 0;
  FloatS outSNHR_dB = 0;
  FloatS outSFDR_dB = 0;
  FloatS fundAmp    = 999.99;
  
 // for (int index=0 ; index < pin.GetNumPins() ; ++index)  //This will work bring 20140911
  //  pin[index].Print();
   
  AC(point, c1, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp);
  FundAMP[0][loopIndex] = inputFreq;
  FundAMP[1][loopIndex] = fundAmp;
  tempData = MATH.Abs(fundAmp+3.0);
  tempArray[0][loopIndex] = inputFreq;
  tempArray[1][loopIndex] = tempData;
 
  
    FloatS sinadLLimit = 57.0;
    FloatS sinadHLimit = 120.0;
    if(ClkRate > 250e6)
    {sinadLLimit = 50;}
    
    
    

    DlogTestName =  pin[0].GetText() + " Ampl at " + (inputFreq/1E6).GetText() +"MHz at Sample Clock " + (ClkRate/1e6).GetText() + "MHz";
   DLOG.Value(fundAmp, loLim , hiLim, "", DlogTestName, bin, Test_Failed, ++TNum);
   // DLOG.Value(fundAmp, (-10) , (10), "", DlogTestName, bin, Test_Failed, ++TNum);
    //DlogTestName = "Chan1 SINAD at " + inputFreq.GetText() +"Hz at Sample Clock " + ClkRate.GetText() + "MHz";
    //DLOG.Value(outSINAD_dB, sinadLLimit , sinadHLimit, "", DlogTestName, bin, Test_Failed, ++TNum);
  if(pincount >1)
  {
      AC(point, c2, ClkRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp); 
      FundAMP[2][loopIndex] = fundAmp;
      //DlogTestName =  pin[index+1].Print()+ " Ampl at " + inputFreq.GetText() +"Hz at Sample Clock " + ClkRate.GetText() + "MHz";
      
      DlogTestName = pin[1].GetText() + " Ampl at " + (inputFreq/1E6).GetText() +"MHz at Sample Clock " + (ClkRate/1e6).GetText() + "MHz";
      DLOG.Value(fundAmp, loLim , hiLim, "", DlogTestName, bin, Test_Failed, ++TNum);
    //DLOG.Value(fundAmp, (-10) , (10), "", DlogTestName, bin, Test_Failed, ++TNum);
     // std::cout <<"channel " << pin.GetText() << ": fund Amplitude at  " <<chFreq << "Hz is "<< fundAmp <<"dBm"<<endl;
  }
  
 
  //std::cout << "--------------------------------------------"<<endl;
  ++loopIndex;
  
}


  
FloatS1D Upper3dB ;
FloatS1D Lower3dB ;
FloatS1D Slice1,Slice2;
FloatS Lower3dBFreq, Upper3dBFreq;

IntS ArraySize = FreqAndLimits.GetSize(2);

Slice1 = tempArray[1].Slice(0,(ArraySize/3)); 

if(BPF == 300){ 
    Slice1 = tempArray[1].Slice(0,((ArraySize/3)-15));  
    Slice2 = tempArray[1].Slice(((ArraySize/2)+35),(ArraySize-1)); 
    }
else     
    Slice2 = tempArray[1].Slice((ArraySize/2),(ArraySize-1));
     
//FloatS1D Slice1 = tempArray[1].Slice(0,49); 
//FloatS1D Slice2 = tempArray[1].Slice(50,99); 

Lower3dB = MATH.Xtrm(Slice1);
Upper3dB = MATH.Xtrm(Slice2);

Lower3dBFreq = FreqAndLimits[(Lower3dB[3])][0];

if (BPF == 300){

Upper3dBFreq = FreqAndLimits[(Upper3dB[3]+((ArraySize/2)+35))][0]; 
}
else
Upper3dBFreq = FreqAndLimits[(Upper3dB[3]+(ArraySize/2))][0];

   
FloatS Lower3dBVal = Lower3dB[2];
FloatS Upper3dBVal = Upper3dB[2];

FloatS LowLim150L = 90.0e6;
FloatS HiLim150L = 109e6;
FloatS LowLim300L = 200.0e6;
FloatS HiLim300L = 219.0e6;

FloatS LowLim150H = 191.0e6;
FloatS HiLim150H = 200e6;
FloatS LowLim300H = 381.0e6;
FloatS HiLim300H = 400.0e6;

   if (BPF == 300){
      DlogTestName = pin[0].GetText() + " Lower 3dB Point in MHz";
      DLOG.Value((Lower3dBFreq/1e6), (LowLim300L/1e6) ,(HiLim300L/1e6) , "", DlogTestName, bin, Test_Failed, ++TNum);
      DlogTestName = pin[0].GetText() + " Upper 3dB Point in MHz"; 
      DLOG.Value((Upper3dBFreq/1e6), (LowLim300H/1e6) ,(HiLim300H/1e6) , "", DlogTestName, bin, Test_Failed, ++TNum);  
      } 
      else if (BPF ==150){
      DlogTestName = pin[0].GetText() + " Lower 3dB Point in MHz";
      DLOG.Value((Lower3dBFreq/1e6), (LowLim150L/1e6) ,(HiLim150L/1e6) , "", DlogTestName, bin, Test_Failed, ++TNum);
      DlogTestName = pin[0].GetText() + " Upper 3dB Point in MHz"; 
      DLOG.Value((Upper3dBFreq/1e6), (LowLim150H/1e6) ,(HiLim150H/1e6) , "", DlogTestName, bin, Test_Failed, ++TNum);    
      }
      
      if(!MMCX){
      testName = "MCX_"+BPF+"MHz_BPF";}
      else {
      testName = "MMCX_"+BPF+"MHz_BPF";}
      StringS date = DateTimeStamp();
      
StringS OutputFileName = "/DIGHB_DATA/"+testName+"_"+JConn+"_"+pin[0].GetText()+"_"+boardSer+"_"+ date +".txt";

WriteSVArray(FundAMP, Headers, OutputFileName ); 
        
           DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult;   
   }
   
   


//================================================================================================
void LoopSampleFreq(PinML pin, FloatS inputFreq, UnsignedS avg, BoolS debugPlot, FloatS1D clkStartStepStop)
{ 
   FloatS1D FreqLevel(2,0.0);   
   FloatS clkStart = clkStartStepStop[0];
   FloatS clkStep  = clkStartStepStop[1];
   FloatS clkStop  = clkStartStepStop[2];
   FloatS ClkRate  = clkStart;
   FloatS startLevel = 4.0;
   FloatS testLevel  = 0.0; //dBm
   FloatS levelComp  = 0.0625; //dBm
   FreqLevel[0] = inputFreq;
   FreqLevel[1] = testLevel;
   RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, RF_GENERATOR_FREQUENCY_AND_LEVEL, FreqLevel);
   TIME.Wait(200msec);
   for(ClkRate = clkStart; ClkRate <= clkStop; ClkRate = ClkRate + clkStep)
   {  
      dsptest_dual(pin, ClkRate, avg, debugPlot, inputFreq);
   }
}
//================================================================================================
void DDCTest(PinM pin, UnsignedS samples, FloatS rate, UnsignedS averages, UnsignedS loops)
{
  //Save file variable
  FloatS2D Results(loops+1,samples,0.0);
  FloatS2D Results2(loops+1,samples,0.0);
  StringS1D Header(loops+1,"");
  StringS1D Header2(loops+1,"");
  Header[0] = "Index";
  IntS j = 1;
  for(j = 1; j<=loops; j= j+1)
  {
      Header[j] = "Loop" + j.GetText();
  }
 
//--------------------------------------------------------------
  FloatS1D fftdata(samples*2*loops);  //complex point and loop
  FloatS1D rawdata(samples*2*loops);  //complex point and loop
  FloatM1D data, data_sim(samples*2*loops);
   FloatS1D odd(samples*loops);
   FloatS1D even(samples*loops);
  DSP.Initialize(pin);
  DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE);
  if (loops > 1)
    DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
  //DSP.DefineComplexWaveform("wave", pin);
  DSP.DefineWaveform("wave", pin);
  DSP.SetSampleRate("wave", rate);//3.53232e6
  DSP.SetUTPAveraging("wave", averages);
  DSP.SetPoints("wave", samples);
  DSP.SetLoopCount("wave", loops);
  DSP.Select("wave", pin);
  FloatS carriesFreq = 1.101e6;//rate;
  FloatS ifFreq = 0;// 1.101e6;
  DSP.EnableDownconversionMode(pin, carriesFreq, ifFreq);
  DSP.Prepare();
  
  //utp sync
  unsigned short address = 0x528 ;
  unsigned long  value  = 0xD0000800;
  DSPDIAG.Write(pin, address, value);
  TIME.Wait(100e-3);
  DSP.Start(pin);
//  dump(pin);
//  rev(pin);
  if (loops > 1)
    for (short i = 0 ; i < loops ; i++)
    {
      DSP.GenerateInternalTriggers(pin);
      TIME.Wait(300e-3);
     }
  
  if (DSP.Wait(pin) == false)
  {
    FloatM1D data, data_sim(samples*2*loops);
    DSP.ReadWaveform("wave", pin, data, data_sim);
    data.Print();
    rawdata =  2*(data[SITE_1]);//; MATH.PowerFFT(data[SITE_1]);
    //fftdata = (MATH.Log((MATH.PowerFFT(rawdata.Slice(0,32)))*10)) * 10;
    rawdata.Slice(0,32);
  }
  else
    std::cout << "timeout" << std::endl; 
    
  int k = 0;
  int m = 0;
  int i = 0;
  int loopcount = 0;
  FloatS1D sliceData(samples*2);
  for(loopcount = 0; loopcount<loops; loopcount = loopcount +1)
  {
 
      sliceData = rawdata.Slice((loopcount*samples*2),(((loopcount+1)*samples*2)-1)); 
      //sliceData = rawdata.Slice((loopcount*samples*2),(((loopcount+1)*samples*2)-1)); 
      fftdata = (MATH.Log((MATH.PowerFFT(sliceData))*10)) * 10;
      std::cout << "------------------------------Data loop number------------------------------- " << loopcount <<std::endl;  
      k = 0;
      m = 0;
      std::cout << "---real data at loop---" << loopcount << std::endl;  
      for(i = 0; i<samples*2 ; i = i+2)
      {
            if(loopcount == 0)
            {
                Results[0][k] = k;
                Results2[0][k] = k;
            }
        //plot odd
            odd[k] = sliceData[i];
            std::cout << "real data at index " << k << " = " << odd[k] <<std::endl;  
            Results[loopcount+1][k] = odd[k] ;
            k = k+1;
      }
      std::cout << "---img data at loop--- " << loopcount << std::endl;  
      for(i = 1; i<samples*2 ; i = i+2)  
      {   //plot even
            even[m] = sliceData[i];
            std::cout << "img data at index    " << m << " = " << even[m] <<std::endl;  
            Results2[loopcount+1][m] = even[m] ;
            m = m +1;
      } 
      
  
   BoolS debugPlot = false; 
   if(debugPlot == true)
      {
        BoolS Persist_Mode = true;
        GNUPlotSV  myPlot("MeasureData", "TimeDomain");
        myPlot.SetPersist(Persist_Mode);
        IntS mySeries = 0;
        myPlot.PlotTimeDomain(mySeries, odd, rate);   
        //myPlot.Close();  
        
        GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
        my2ndPlot.SetPersist(Persist_Mode);    
        my2ndPlot.PlotdBm(mySeries, odd, rate);
        //my2ndPlot.Close();
      }  
  }
  BoolS saveFile = true;
  if(saveFile == true)
  {
    IntS slot = 21;
    StringS testName = "UTPavg" + averages.GetText() + "_sn" + BoardSerVerRev(slot) + pin.GetText() + "_" + DateTimeStamp();
     //testName = "DigHsb"+ Tester +"Spec_CLKRate_" + clkRate.GetText();
    WriteSVArray(Results, Header, "/tmp/DDCRealData_" + testName+ ".txt");  //save Real TimeDomain 
    WriteSVArray(Results2, Header, "/tmp/DDCImgData_" + testName+ ".txt");  //save Img TimeDomain 
  }
  DSP.DisconnectTrigger(pin, DSP_TRIGGER_START);
  //DSP.Disconnect(pin,DSP_TO_COAX1);
 // DSP.Disconnect(pin,DSP_TO_COAX2);
  std::cout << "-------------------------------End of test---------------------------- " <<std::endl;  
}

//================================================================================================
void DebugDDCTest(PinM pin, UnsignedS samples, FloatS rate, FloatS inputFreq, UnsignedS averages, UnsignedS loops, BoolS saveFile, BoolS debugPlot)
{
  //Save file variable
  FloatS2D Results(loops+1,samples,0.0);
  FloatS2D Results2(loops+1,samples,0.0);
  StringS1D Header(loops+1,"");
  StringS1D Header2(loops+1,"");
  Header[0] = "Index";
  IntS j = 1;
  for(j = 1; j<=loops; j= j+1)
  {
      Header[j] = "Loop" + j.GetText();
  }
 
//--------------------------------------------------------------
  FloatS1D fftdata(samples*2*loops);  //complex point and loop
  FloatS1D rawdata(samples*2*loops);  //complex point and loop
  FloatM1D data, data_sim(samples*2*loops);
  FloatS1D odd(samples*loops);
  FloatS1D even(samples*loops);
  IntS fundBin = 1;
  double *fundTone = new double[1];
  fundTone[0] = inputFreq;
  if(inputFreq != 0)
 {
  fundBin = CalculateBin (samples, rate, fundTone);
 }
  
  
  DSP.Initialize(pin);
  DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE);
  if (loops > 1)
    DSP.ConnectTrigger(pin, DSP_TRIGGER_START);
  //DSP.DefineComplexWaveform("wave", pin);
  DSP.DefineWaveform("wave", pin);
  DSP.SetSampleRate("wave", rate);//3.53232e6
  DSP.SetUTPAveraging("wave", averages);
  DSP.SetPoints("wave", samples);
  DSP.SetLoopCount("wave", loops);
  DSP.Select("wave", pin);
  FloatS carriesFreq = 1.101e6;//rate;
  FloatS ifFreq = 0;// 1.101e6;
  //DSP.EnableDownconversionMode(pin, carriesFreq, ifFreq);
  DSP.Prepare();
  
  //utp sync
  unsigned short address = 0x528 ;
  unsigned long  value  = 0xD0000800;
  DSPDIAG.Write(pin, address, value);
  TIME.Wait(100e-3);
  DSP.Start(pin);
//  dump(pin);
//  rev(pin);
  if (loops > 1)
    for (short i = 0 ; i < loops ; i++)
    {
      DSP.GenerateInternalTriggers(pin);
      TIME.Wait(300e-3);
     }
  
  if (DSP.Wait(pin) == false)
  {
    FloatM1D data, data_sim(samples*2*loops);
    DSP.ReadWaveform("wave", pin, data, data_sim);
    data.Print();
    rawdata =  2*(data[SITE_1]);//; MATH.PowerFFT(data[SITE_1]);
    //fftdata = (MATH.Log((MATH.PowerFFT(rawdata.Slice(0,32)))*10)) * 10;
    //rawdata.Slice(0,32);
  }
  else
    std::cout << "timeout" << std::endl; 
    
  int k = 0;
  int m = 0;
  int i = 0;
  int loopcount = 0;
  FloatS1D sliceData(samples*2);
  for(loopcount = 0; loopcount<loops; loopcount = loopcount +1)
  {
 
      sliceData = rawdata.Slice((loopcount*samples),(((loopcount+1)*samples)-1)); 
      //sliceData = rawdata.Slice((loopcount*samples*2),(((loopcount+1)*samples*2)-1)); 
      fftdata = (MATH.Log((MATH.PowerFFT(sliceData))*10)) * 10;
      std::cout << "------------------------------Data loop number------------------------------- " << loopcount <<std::endl;  
     // k = 0;
     // m = 0;
      std::cout << "---real data at loop---" << loopcount << std::endl;  
         
      if(loopcount == 0)
      {
          Results[0][k] = k;
          Results2[0][k] = k;
      }
    //plot 
      odd[k] = fftdata[fundBin];
      std::cout << "real data at index " << k << " = " << odd[k] <<std::endl;  
      Results[loopcount+1][k] = odd[k] ;
      even[k] = fftdata[fundBin+1];
      std::cout << "img data at index    " << m << " = " << even[k] <<std::endl;  
      Results2[loopcount+1][k] = even[k] ;
    
      k = k+1;

      //BoolS debugPlot = false; 
      if(debugPlot == true)
      {
        BoolS Persist_Mode = true;
        GNUPlotSV  myPlot("MeasureData", "TimeDomain");
        myPlot.SetPersist(Persist_Mode);
        IntS mySeries = 0;
        myPlot.PlotTimeDomain(mySeries, sliceData, rate);   
        myPlot.Close();  
        
        GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
        my2ndPlot.SetPersist(Persist_Mode);    
        my2ndPlot.PlotdBm(mySeries, sliceData, rate);
        //my2ndPlot.Close();
      }  
  }
  //BoolS saveFile = true;
  if(saveFile == true)
  {
    IntS slot = 21;
    StringS testName = "UTPavg" + averages.GetText() + "_sn" + BoardSerVerRev(slot) + pin.GetText() + "_" + DateTimeStamp();
     //testName = "DigHsb"+ Tester +"Spec_CLKRate_" + clkRate.GetText();
    WriteSVArray(Results, Header, "/tmp/DDCRealData_" + testName+ ".txt");  //save Real TimeDomain 
    WriteSVArray(Results2, Header, "/tmp/DDCImgData_" + testName+ ".txt");  //save Img TimeDomain 
  }
  DSP.DisconnectTrigger(pin, DSP_TRIGGER_START);
  //DSP.Disconnect(pin,DSP_TO_COAX1);
 // DSP.Disconnect(pin,DSP_TO_COAX2);
  std::cout << "-------------------------------End of test---------------------------- " <<std::endl;  
}



//=======================================================================================
/*
void DDCTest(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS1D inputStartStepStop)
{ 
   FloatS1D FreqLevel(2,0.0);   
   FloatS inputStart = inputStartStepStop[0];
   FloatS inputStep  = inputStartStepStop[1];
   FloatS inputStop  = inputStartStepStop[2];
   FloatS inputFreq  = inputStart;
   FloatS startLevel = 0.0;
   FloatS testLevel  = 0.0; //dBm
   FloatS levelComp  = 0.0625; //dBm
   IntS point =16;
   FloatS rate = 3.5323e6;
   for(inputFreq = inputStart, testLevel = startLevel; inputFreq <= inputStop; inputFreq = inputFreq + inputStep, testLevel = testLevel + levelComp)
   {  
        FreqLevel[0] = inputFreq;
        FreqLevel[1] = testLevel;
        RFDIAG.SendGeneratorCommand(RF_GENERATOR_5, RF_GENERATOR_FREQUENCY_AND_LEVEL, FreqLevel);
        TIME.Wait(200msec);
        //dsptest_dual(pin, ClkRate, avg, debugPlot, inputFreq);
        DSP.Initialize(pin);
        DSP.Connect(pin, DSP_TO_COAX2, DSP_MODE_SE);
        DSP.DefineWaveform("wave", pin);
        DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 100e6);
        DSP.SetSampleRate("wave", rate); //163.84e6
        DSP.SetUTPAveraging("wave", avg);
        DSP.SetPoints("wave", point);
        DSP.Select("wave", pin);
        DSP.Prepare();
        TIME.Wait(1);
        IntS i = 0;
   }
}
*/


//================================================================================================
/*
		// program DDS tunning word
		double dds_frequency = converter_rate / (converter_rate <= 200e6 ? 1 : 2);
		unsigned long long tw = (unsigned long long)(dds_frequency * (double)(1LL << 18));
		DIGHBDRV->SetResource(reg, segment_resources);
		DIGHBDRV->Write(reg, DDSDAT0, tw & (unsigned long long)0xFFFFFFFF);
		DIGHBDRV->Write(reg, DDSDAT1, (tw >> 32) & (unsigned long long)0xFFFFFFFF);
		DIGHBDRV->Write(reg, DDSINST, DDSINST_INST_WE | 0x14);
		if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  DDS=%13.3f TW=%016llX\n", dds_frequency, tw);
*/



TMResultS BistMemory(BoolS Reset)
{
#define DDR_BIST_DPTH 0x418
#define DDR_BIST_DPTH_DEPTH_RESET 0x3ffffff0
//#define DDR_BIST_DPTH_DEPTH_RESET 0x7f0
#define DDR_BIST_CSR 0x414 
#define DDR_BIST_CSR_DAT_SEL_WE 0x8
#define DDR_BIST_CSR_START_RESET 0x1
#define DDR_BIST_CSR_ERR 0x10
#define RST 0x104
#define STAT 0x100


//==================================================
	// Vector Memory SoDimm Test using BIST
	//==================================================
PinML dighbpins("ALL_DIGHB"); // All pins from adapter board.
	unsigned long ddrBistStatus[2];
	struct ddrBistDatSel
    
    
	{
		StringS   name;
		const int  mode; 
	}
	ddrBistDatSel [] =
	{
		{ "DDR BIST All ones",							0x6},
		{ "DDR BIST All zeros",							0x4},
		{ "DDR BIST LFSR32 - random shift register",	0x2},
		{ "DDR BIST Alternating Ones and Zeros",		0x0},
	};
 
 UnsignedS TNum = 9990000 ;
 
 TMResultS TestResult      = TM_FAIL;
 BoolM     Test_Failed     = false;
 StringS 		bin             = "Pass";
 
 //DSP.Initialize (dighbpins);

 cout << "First Test - Check Entire memory - Reset 2x, 10 loops per reset (each loop tests 4 patterns)" << endl;
 IntS reset_count;
 IntS loop_count;
 IntS temp_rdat;
 IntS iii;
 IntS failcnt[2];
 
 failcnt[0] = 0; failcnt[1]=0;
 /*
 for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2) {
   		  DSPDIAG.Write(*pinIter, 0x52C, 0x30000000 );  // Disable Randomn Rd Generator (Only need on rev < 1.1.27)
    }
   */ 
 
 for (reset_count=0; reset_count<2; ++reset_count) {
    // Reset Memory Domain, Re-train DDR Interface
    for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2) {
   		  DSPDIAG.Write(*pinIter, (const unsigned short)RST, 0x2); 
    }
    // Poll for done. If time out expires during read status, exit poll loop and print warning message.
    for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2) {
        temp_rdat  = 0xFC;
        bool timedOut = false;
        bool done = !(DSPDIAG.Read( *pinIter, (const unsigned short)STAT) & 0xFC);
        if (!done)
        {
            timeval t0, t1;
            gettimeofday(&t0, NULL);
            double waitTime = 1.0; // seconds
            while (!done && !timedOut)
            {
                done = !(DSPDIAG.Read( *pinIter, (const unsigned short)STAT) & 0xFC);
                gettimeofday(&t1, NULL); 
                timedOut = ((t1.tv_sec + t1.tv_usec / 1e6) - (t0.tv_sec + t0.tv_usec / 1e6)) > waitTime;
            }
        }
        if( timedOut) {
            cout << "WARNING : 1 second time out, DDR memory domain not ready reg stat = " << temp_rdat << ", pin " << *pinIter << endl;
            }
    }
    for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2) {
       DSPDIAG.Write(*pinIter, (const unsigned short)DDR_BIST_DPTH, DDR_BIST_DPTH_DEPTH_RESET); // reset memory depth = 0x3ffffff0
    }
	  for (loop_count=0; loop_count<(10); ++loop_count) {
      cout << "Reset " << reset_count << ", Loop " << loop_count << endl;
      for (int bistIdx = 0; bistIdx < sizeof(ddrBistDatSel)/sizeof(ddrBistDatSel[0]); ++bistIdx ) {
        for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2) {
   	      DSPDIAG.Write(*pinIter, (const unsigned short)DDR_BIST_CSR, DDR_BIST_CSR_DAT_SEL_WE | ddrBistDatSel[bistIdx].mode | DDR_BIST_CSR_START_RESET);
         }
        iii=0;
        for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2) {
				    ddrBistStatus[iii] = 1;
            while (ddrBistStatus[iii] & 0x1) {
                ddrBistStatus[iii] = DSPDIAG.Read(*pinIter, (const unsigned short)DDR_BIST_CSR);
              }
            failcnt[iii] = failcnt[iii] + ((ddrBistStatus[iii]&0x10)/0x10);
            iii = iii + 1;
            StringS DlogTestName = ddrBistDatSel[bistIdx].name; 
        
         DLOG.Value(failcnt[0],0, 0, "", +DlogTestName, bin, Test_Failed, ++TNum);
          
         }       
         
      }
    }
		
 }
 if (Reset){
 cout << "Second Test- Check small portion of memory- Reset 500x, 1000 loops per reset (each loop tests 4 patterns)" << endl;
 IntS max_reset = 500;
 for (reset_count=0; reset_count<max_reset ; ++reset_count) {
    // Reset Memory Domain, Re-train DDR Interface
    for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2) {
   		  DSPDIAG.Write(*pinIter, (const unsigned short)RST, 0x2); 
    }
    // Poll for done. If time out expires during read status, exit poll loop and print warning message.
    for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2) {
        temp_rdat  = 0xFC;
        bool timedOut = false;
        bool done = !(DSPDIAG.Read( *pinIter, (const unsigned short)STAT) & 0xFC);
        if (!done)
        {
            timeval t0, t1;
            gettimeofday(&t0, NULL);
            double waitTime = 1.0; // seconds
            while (!done && !timedOut)
            {
                done = !(DSPDIAG.Read( *pinIter, (const unsigned short)STAT) & 0xFC);
                gettimeofday(&t1, NULL); 
                timedOut = ((t1.tv_sec + t1.tv_usec / 1e6) - (t0.tv_sec + t0.tv_usec / 1e6)) > waitTime;
            }
        }
        if( timedOut) {
            cout << "WARNING : 1 second time out, DDR memory domain not ready reg stat = " << temp_rdat << ", pin " << *pinIter << endl;
            }
    }
    for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2) {
       DSPDIAG.Write(*pinIter, (const unsigned short)DDR_BIST_DPTH,0xFF0); // memory depth = short
    }
    if (reset_count%50 ==reset_count/50) {
	  cout << "reset count " << reset_count << "/" << max_reset << endl;
      }
    for (loop_count=0; loop_count<(1000); ++loop_count) {
      for (int bistIdx = 0; bistIdx < sizeof(ddrBistDatSel)/sizeof(ddrBistDatSel[0]); ++bistIdx ) {
        for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2) {
   	      DSPDIAG.Write(*pinIter, (const unsigned short)DDR_BIST_CSR, DDR_BIST_CSR_DAT_SEL_WE | ddrBistDatSel[bistIdx].mode | DDR_BIST_CSR_START_RESET);
         }
        iii=0;
        for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2) {
				    ddrBistStatus[iii] = 1;
            while (ddrBistStatus[iii] & 0x1) {
                ddrBistStatus[iii] = DSPDIAG.Read(*pinIter, (const unsigned short)DDR_BIST_CSR);
              }
            failcnt[iii] = failcnt[iii] + ((ddrBistStatus[iii]&0x10)/0x10);
            iii = iii + 1;
         }       
         
      }
    }
		
 }
}
 for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2) {
   		  DSPDIAG.Write(*pinIter, 0x52C, 0x20000000 );  // EnableRandomn Rd Generator (Default)
    }
 
 /*
	for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 2)
    //for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += DIGHB::CHANNELS_PER_SEGMENT)
	{
		IntS slot = (*pinIter).GetSlotNumber()[SITE_1];
		IntS channel = (*pinIter).GetSlotChannel()[SITE_1];
    //DSP.Initialize (dighbpins);
 
		for (int bistIdx = 0; bistIdx < sizeof(ddrBistDatSel)/sizeof(ddrBistDatSel[0]); ++bistIdx )
		{
			
		  DSPDIAG.Write(*pinIter, (const unsigned short)DDR_BIST_DPTH, DDR_BIST_DPTH_DEPTH_RESET); // reset memory depth = 0x3ffffff0
			DSPDIAG.Write(*pinIter, (const unsigned short)DDR_BIST_CSR, DDR_BIST_CSR_DAT_SEL_WE | ddrBistDatSel[bistIdx].mode );
      int temp_data_alpha = DSPDIAG.Read( *pinIter, (const unsigned short)DDR_BIST_CSR);
			DSPDIAG.Write(*pinIter, (const unsigned short)DDR_BIST_CSR, DDR_BIST_CSR_START_RESET);
		
        
      int cnt;
			for (cnt = 0; cnt < 5000; ++cnt)  //was 1000
			{
				ddrBistStatus = DSPDIAG.Read(*pinIter, (const unsigned short)DDR_BIST_CSR);
				if (~ddrBistStatus & DDR_BIST_CSR_START_RESET) break;
				TIME.Wait(1e-3);
			}
        if (cnt > 4998){
        cout << "Timeout";
        }
			 //cout << "\t cnt: " << cnt << "\t DDR_BIST_CSR: " << hex << uppercase << ddrBistStatus << nouppercase << dec << "\t" << ddrBistDatSel[bistIdx].name << endl;
			int bistResult = (ddrBistStatus & DDR_BIST_CSR_ERR) ? 1 : 0;
          if( bistResult ){  
          int temp_data = DSPDIAG.Read( *pinIter, 0x041C);
          cout << "EADR " << temp_data << endl;
          
          int a0 [16];
          int a1 [16];
          int a2 [16];
          int a3 [16];
          int countme;
          for (countme=0;countme<16;countme++) {
            DSPDIAG.Write(*pinIter, (const unsigned short)DDR_BIST_CSR, 0x200 | countme << 5);
		        a0[countme] = DSPDIAG.Read( *pinIter, 0x0420); //Xor
		        a1[countme] = DSPDIAG.Read( *pinIter, 0x0428); //exp
		        a2[countme] = DSPDIAG.Read( *pinIter, 0x042c); //last
		        a3[countme] = DSPDIAG.Read( *pinIter, 0x0424); //ACT
          }
          printf("XOR : ");
          for (countme=16;countme>0;countme--) {
            printf("%8x",a0[countme-1]);
          }
          printf("\n");
          */ /*
          printf("ACT : ");
          for (countme=16;countme>0;countme--) {
            printf("%8x",a3[countme-1]);
          }
          printf("\n");
          printf("EXP : ");
          for (countme=16;countme>0;countme--) {
            printf("%8x",a1[countme-1]);
          }
          printf("\n");
          printf("LAST: ");
          for (countme=16;countme>0;countme--) {
            printf("%8x",a2[countme-1]);
          }
          printf("\n");
          */ /*
          temp_data = DSPDIAG.Read( *pinIter, 0x0420);
          cout << "EDAT " << temp_data << endl;}
			int testID = bistIdx * 100 + 30; 
     
			//TaskPass &= GenericDlog::DLog(testID, slot, channel, bistResult, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, ddrBistDatSel[bistIdx].name);
		   
         StringS DlogTestName = "CH " +channel+ " "+ddrBistDatSel[bistIdx].name;
         DLOG.Value(FloatM(bistResult),IntS(0), IntS(0), "", DlogTestName, bin, Test_Failed, ++testID);
         
        }
	}
    */
	TIME.Wait(10e-3);
    
     DLOG.Text(""); 
    for (iii=0;iii<2;++iii) {
      if (failcnt[iii]==0 )
         cout << "Seg" << iii <<  "PASS" << endl;
       else
         cout << "Seg" << iii << " Fail, cnt=" << failcnt[iii] << endl;
     }
     
    DLOG.Text("===============TestFunction Done============================================================");
    DLOG.Text(""); 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult; 
}
TMResultS fpgaRevision()
{
PinML dighbpins("ALL_DIGHB"); 
DSP.Initialize(dighbpins);
//DSP.Initialize("DIGHB21");
  IntS channel, digSlotNum;
  PinM  pinslot, pinslot1;

    for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 1)
        {
            digSlotNum = (*pinIter).GetSlotNumber()[SITE_1];
        }

UnsignedS TNum = 999900000 ;
 
 TMResultS TestResult      = TM_FAIL;
 BoolM     Test_Failed     = false;
 StringS 		bin             = "Pass";

   unsigned long revision1, revision2, rev1,rev2,rev3 = 0;
   
   StringS  commentString;
   
   
   for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 1)
        {
            channel = (*pinIter).GetSlotChannel()[SITE_1];
        }
        
        if(dighbpins.GetNumPins() >=2){
        
        //if(channel > 1 ){
        pinslot = dighbpins[0].GetPinM();
        pinslot1 = dighbpins[2].GetPinM();}
        else{
            pinslot = dighbpins[0].GetPinM();
            }
   
//CPLD has been disabled   
//	 revision1 = DSPDIAG.GetCPLDRevision(pinslot);
//     //revision1 = DSPDIAG.GetCPLDRevision("DIGHB21");
//	
//	 IO.Print(commentString, "CPLD Revision %hu.%hu.%hu, DigHBSlot%u  ", (UnsignedS)((revision1 >> 16) & 0xFF), (UnsignedS)((revision1 >> 8) & 0xFF), (UnsignedS)(revision1 & 0xFF), digSlotNum);
//        rev1 = (UnsignedS)((revision1 >> 16) & 0xFF);
//        rev2 = (UnsignedS)((revision1 >> 8) & 0xFF);
//        rev3 = (UnsignedS)revision1  & 0xFF;
//   
//   DLOG.Value(IntS(rev3), 0x0 ,0x00096 , "", commentString, bin, Test_Failed, ++TNum);
   
    revision1 = DSPDIAG.GetFPGARevision(pinslot);
		revision2 = DSPDIAG.GetFPGARevision(pinslot1);
        
       // revision1 = DSPDIAG.GetFPGARevision("DIGHB21");
		//revision2 = DSPDIAG.GetFPGARevision("DIGHB23");
        
    IO.Print(commentString, "FPGA Revision %hu.%hu.%hu, DigHBSlot%u CH1&2 ", (UnsignedS)((revision1 >> 16) & 0xFF), (UnsignedS)((revision1 >> 8) & 0xFF), (UnsignedS)(revision1 & 0xFF), digSlotNum);
   
        rev1 = (UnsignedS)((revision1 >> 16) & 0xFF);
        rev2 = (UnsignedS)((revision1 >> 8) & 0xFF);
        rev3 = (UnsignedS)revision1 & 0xFF;
               
    //DLOG.Value(IntS(rev3), 28 , 40, "", commentString, bin, Test_Failed, ++TNum);
    //DLOG.Value(IntS(revision1), 0x10314 , 0x10328, "", commentString, bin, Test_Failed, ++TNum);
    //DLOG.Value(IntS(revision1), 0x10314 , 0x10810, "", commentString, bin, Test_Failed, ++TNum);
    
    DLOG.Value(IntS(revision1), 0x10806 , 0x10828, "", commentString, bin, Test_Failed, ++TNum);
    
    IO.Print(commentString, "FPGA Revision %hu.%hu.%hu, DigHBSlot%u CH3&4 ", (UnsignedS)((revision2 >> 16) & 0xFF), (UnsignedS)((revision2 >> 8) & 0xFF), (UnsignedS)(revision2 & 0xFF), digSlotNum);
   
        rev1 = (UnsignedS)((revision2 >> 16) & 0xFF);
        rev2 = (UnsignedS)((revision2 >> 8) & 0xFF);
        rev3 = (UnsignedS)revision2  & 0xFF;
//               
//    //DLOG.Value(IntS(rev3), 28 , 40, "", commentString, bin, Test_Failed, ++TNum);
//    //DLOG.Value(IntS(revision2), 0x10314 , 0x10328, "", commentString, bin, Test_Failed, ++TNum);
//    DLOG.Value(IntS(revision2), 0x10314 , 0x10810, "", commentString, bin, Test_Failed, ++TNum);
    DLOG.Value(IntS(revision2), 0x10806 , 0x10828, "", commentString, bin, Test_Failed, ++TNum);
    
    DLOG.Text("===============TestFunction Done============================================================");
    DLOG.Text(""); 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult; 
    
 }   
 
TMResultS BoardInfo( StringS& PartNumber, StringS& Version , StringS&  Rev, StringS&  BoardSerNum )
{

PinML dighbpins("ALL_DIGHB"); // All pins from adapter board.
IntS digSlotNum;

for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += 1)
        {
            digSlotNum = (*pinIter).GetSlotNumber()[SITE_1];
        }

PartNumber =SYSTEMDIAG.ReadPartNumber(digSlotNum);
Version = SYSTEMDIAG.ReadBoardVersion(digSlotNum);
Rev = SYSTEMDIAG.ReadBoardRevision(digSlotNum);
BoardSerNum = SYSTEMDIAG.ReadSerialNumber(digSlotNum);
UnsignedS TNum = 99999999 ;

StringS date = DateTimeStamp();

TMResultS TestResult      = TM_FAIL;
 BoolM     Test_Failed     = true;
 StringS 		bin             = "Pass";

    if(PartNumber =="974-1616")
    {
        if(Rev >= "EA"){ Test_Failed = false;}
        }
    else

    if(Rev >= "BA") {                     //Minimum rev is EA 8/25/15
        Test_Failed = false;}


    if (Test_Failed == true)
        TestResult= TM_FAIL;  
        
    else 
        TestResult= TM_PASS; 
        
        DLOG.Text("Testing "+PartNumber+"-"+Version+" "+Rev+" "+BoardSerNum + "   "+date);
      
        
    return TestResult ; 
    
 }   

TMResultS SyncTest(PinM src, PinM dst, BoolS debugPlot)
{


//---Define and Delare Dlog variable----------------------------------------------------------------------------------------------------------------------
    TMResultS TestResult      = TM_FAIL;
    BoolM     Test_Failed     = false;
    StringS 		bin             = "Pass";
    BoolS			UserQuit        = false;  
    StringS		OperatorString  = "";
    StringS		DlogTestName    = "";
    UnsignedS TNum            = 0;
//--------------------------------------------------------------------------------------------------------------------------    
    DLOG.Text("");
    DLOG.Text("\t\t\t\t**********TESTING SYNCBUS**********");
    DLOG.Text(""); 
//----------------------------------------------------------------------------------------------------------------------------   

      IO.Print(IO.Stdout,"Connect SMP Cable from 10MHz Xtal with InLine Filter to J013 \n");
               std::string message;
               IntS Result = PromptUserForOk(message);
               if(!Result){ DLOG.Text("Program Quit by Operator\n"); 
               TestResult= TM_NOTEST;
               return TestResult;}
  //DSP.Initialize (dst);  
  
  IntS point =1024;
  IntS loops =1;
  IntS NumAverages =1;
  FloatS ClkRate = 204.8MHz;
  DSP.DefineWaveform("wave", dst);
  DSP.SetSampleRate("wave", ClkRate);
  DSP.SetDecimationRatio("wave",1);
  DSP.SetPoints("wave", 1024);
  DSP.SetFilter      ("wave", DSP_FILTER_LOW_PASS, 40MHz); //FilterFreq =50e6;
  DSP.SetRange       ("wave", 1.0 );	
//  if (dst == "Slot17_DIG_1"){
//        SYS.ConnectSyncRef(src, "hb1", SYNC_REF_SOURCE_CPU);}
//  else if (dst == "Slot17_DIG_2"){
//        SYS.ConnectSyncRef(src, "hb2", SYNC_REF_SOURCE_CPU);}
//  else if       
//          (dst == "Slot17_DIG_3"){
//        SYS.ConnectSyncRef(src, "hb3", SYNC_REF_SOURCE_CPU);}
//  else      
  SYS.ConnectSyncRef(src, "hb", SYNC_REF_SOURCE_CPU);
  
  DSP.ConnectTrigger(dst, DSP_TRIGGER_START, "hb");
  DSP.Connect(dst, DSP_TO_COAX2, DSP_MODE_SE);
  //DSP.SetUTPAveraging ("wave", NumAverages);
  DSP.Select("wave", dst);
  DSP.Prepare();
  DSP.Start(dst);
  FloatM1D data, data_sim(1024);
  
   if (DSP.Wait(dst).AnyEqual(true))
    std::cout << "TIMEOUT (GOOD)" << std::endl;
 // TIME.Wait(0.001);
  SYS.GenerateTrigger(src);
  if (DSP.Wait(dst).AnyEqual(true)){
    std::cout << "TIMEOUT (BAD)" << std::endl;
    
    TestResult= TM_FAIL;
               return TestResult;}
  else


  {
    //FloatM1D data, data_sim(1024);
    DSP.ReadWaveform("wave", dst, data, data_sim);
    data.Print();
  }
  
  FloatS1D c1(point*loops);
  FloatS1D c2(point*loops);
  c1= data[SITE_1];
  //c2= data[SITE_1][1];
  if(debugPlot == true)
  {
    BoolS Persist_Mode = true;
    GNUPlotSV  myPlot("MeasureData", "TimeDomain");
    myPlot.SetPersist(Persist_Mode);
    IntS mySeries = 0;
    myPlot.PlotTimeDomain(mySeries, c1, ClkRate);   
    //myPlot.Close();  
    
    GNUPlotSV  my2ndPlot("logdBmdata", "FreqDomain");
    my2ndPlot.SetPersist(Persist_Mode);    
    my2ndPlot.PlotdBm(mySeries, c1, ClkRate);
    //my2ndPlot.Close();
  }
   
//   TMResultS TestResult      = TM_FAIL;
//   BoolM     Test_Failed     = false;
//   StringS 		bin            = "Pass";
//   BoolS			UserQuit       = false;  
//   StringS		OperatorString = "";
//   StringS		DlogTestName   = "";
//   UnsignedS TNum            = 0;
 
   FloatS loLimit      = 2;      FloatS hiLimit      = 4;
   FloatS loLimitTHD   = -140;   FloatS hiLimitTHD   = -50;
   FloatS loLimitSINAD = 57;     FloatS hiLimitSINAD = 120;
   FloatS loLimitSNHR  = 45;     FloatS hiLimitSNHR  = 100;
   FloatS loLimitSFDR  = 80;     FloatS hiLimitSFDR  = 120; 
     
   double chFreq = 10.0e6;
   FloatS outTHD_dB1, outTHD_dB2 = 0;
   FloatS outSINAD_dB1, outSINAD_dB2 = 0;
   FloatS outSNHR_dB1, outSNHR_dB2 = 0;
   FloatS outSFDR_dB1, outSFDR_dB2 = 0;
   FloatS fundAmp1 , fundAmp2   = -999.9;

   AC(point, c1, ClkRate, chFreq, outTHD_dB1, outSINAD_dB1, outSNHR_dB1, outSFDR_dB1, fundAmp1); 
   TIME.Wait(0.05);
   DlogTestName = " AMPL  at 10MHz at Sample Clock " + (ClkRate/1e6).GetText() + " MHz RFlevel = "  +fundAmp1;
   //DLOG.Value(fundAmp, (loLimit) , (hiLimit), "", DlogTestName, bin, Test_Failed, ++TNum);
   if(ClkRate <=250e6)
   {
    
     DLOG.Value(fundAmp1, loLimit, hiLimit, "", DlogTestName, bin, Test_Failed, ++TNum);
   }
   else
     DLOG.Value(fundAmp1, loLimit, hiLimit, "", DlogTestName, bin, Test_Failed, ++TNum);
     
    DLOG.Text("===============TestFunction Done============================================================");
    DLOG.Text(""); 
 
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS; 
        
    return TestResult;
    //TestResult= TM_PASS; 
  //return TestResult; 
}   
