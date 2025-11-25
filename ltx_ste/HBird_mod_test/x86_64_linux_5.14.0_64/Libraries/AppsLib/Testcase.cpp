 #include "Testcase.h"
/////////////////////////////////////////////////////////////////////
#include <UnisonDiag.h>
#include "DiagCommonSupport.h"

#include "dspFunctionsSV.h"
#include "dspMeasurementSV.h"

//using namespace std;

//=================================================================
void thctl_gnd_cal(){
    const unsigned int X_Register_Test = 0;
    const unsigned int segment1 = 1;
    const unsigned int segment2 = 2;
    const unsigned int thctl_slot = 30;   // This will work in IMA0 only.
    unsigned int relays_closed = 0;
    unsigned int address = 0;
/*
//close relays on THCTL for DMM
//this will close the HF, LF and Guard.  all other relays are opened.
    using namespace LTXC::THCTL::SEG2::THC;//namespace for addresses.  See the register header files if you want to use the names.
    relays_closed = 0x000AEAFA;
    address = 0x40c;
    UTL_SYSTEMDIAG::WriteRegister(address, thctl_slot, segment2, relays_closed);
//close kelvin on THCTL
//also close LF, LS, and Guard to GND
    relays_closed = 0x0002BCBF;

    address = 0x410;
    UTL_SYSTEMDIAG::WriteRegister(address, thctl_slot, segment2, relays_closed);
    TIME.Wait(10); //wait 10 seconds

//read the register
    UTL_SYSTEMDIAG::ReadRegister(address, thctl_slot, segment2, relays_closed);
//print out to dataviewer using hex value
   cout <<  hex << relays_closed << endl;*/
}      

//======================================================================
void rfAdapterRegW_R(IntS segment, IntS slot, IntS address, IntS data)
{
 /*
    IntS readData = 0x0;
    //const unsigned int thctl_slot = 30;   // This will work in IMA0 only.
   
    using namespace LTXC::PHX_XADAPTER;//namespace for addresses.  See the register header files if you want to use the names.
 
    UTL_SYSTEMDIAG::WriteRegister(address, slot, segment, data);
    //TIME.Wait(10); //wait 10 seconds

//read the register
    //UTL_SYSTEMDIAG::ReadRegister(address, slot, segment, readData);
 
//print out to dataviewer using hex value
   cout <<"0x"<<  hex << readData << endl;

*/

}

//For RF Adapterthe segment variable seg1=0; seg2=1; bigBus1=2; bigBus2=3

void rfAdapterRegR(IntS segment, IntS slot, IntS address)
{
//    DCV::GenericDlog dlog;
//    DCV::GenericDlog *pDlog = &dlog;
    UnsignedS limitTarget, limitLow, limitHigh;
    UnsignedS RF32_Port_test_reg;
    int             testID;
//    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    IntS            numDigits = 3;
    StringS         commentString;// = "";
    bool            DlogBool = false;
    
    unsigned long readData = 0x99;
    IntS simreadData = 0x99;
    //using namespace LTXC::PHX_XADAPTER;//namespace for addresses.  See the register header files if you want to use the names.
 
//read the register
//    readData = UTL_SYSTEMDIAG::ReadRegister(address, slot, segment, simreadData);
    //pDlog->DLogTestTitle("Read register");
    //DlogBool &= pDlog->DLog( testID, "RF32_1", RF32_Port_test_reg, limitTarget, limitLow, limitHigh, displayScaling, DLOG_UNIT_INT, commentString, numDigits );
//print out to dataviewer using hex value
    std::cout <<"Date at Register" <<"0x" << std::hex << address << " IS HEX "<< "0x"<<  std::hex << readData << std::endl;
}

//========================================================================
void DigitizerStart(PinML InputPin,
                        DSPConnectPathS Connect, 
                        DSPConnectModeS ConnectMode,
                        FloatS FilterFreq,
                        StringS WaveformName, 
			                   UnsignedS NumSamples, 
                        FloatS SampleRate, 
                        FloatS Range, 
                        FloatS Offset,
                        UnsignedS NumAverages,
                        BoolS  Utp,
                        StringS Tester,
                        StringS plotHeader,
                        BoolS debugPlot
                     ) 
{
    //DCV::GenericDlog dlog;meister_UOPSB_L26
    //DCV::GenericDlog *pDlog = &dlog;
    //UnsignedS limitTarget, limitLow, limitHigh;
    //UnsignedS RF32_Port_test_reg;
    //int             testID;
    //DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    //IntS            numDigits = 3;
    //StringS         commentString;// = "";
    //bool            DlogBool = false;
    
    //unsigned long readData = 0x99;
    //IntS simreadData = 0x99;
    //using namespace LTXC::PHX_XADAPTER;//namespace for addresses.  See the register header files if you want to use the names.
   
   //PinM pinMsr = "DIGHSB_1";//"SWGHSB_1";
   //XYheader[portLoop] = pinMsr.GetText(); 
   FloatS binRes = SampleRate/NumSamples;
   IntS clkRate = SampleRate; 
   FloatS2D Results(3,NumSamples,0.0);
   FloatS2D Results2(3,(NumSamples/2),0.0);
   StringS1D Header(3,"");
   StringS1D Header2(3,"");
   Header[0] = "Freq(kHz)";
   Header[1] = "Chan1(v)";
   Header[2] = "Chan2(v)";
   StringS testName = "";
   testName = "DigHsb"+ Tester +"Spec_CLKRate_" + clkRate.GetText();
   //InputPin = "DIGHSB25AP";
    //UnsignedS NumAverages = 128;
   std::cout <<"TEST Function BEGIN"<<std::endl;
    DSP.Initialize (InputPin);
//--------------------------------------------------------------------------------------------------------------------------
// Uses the DIGHSB to start digitizing signals on the input pins.
//--------------------------------------------------------------------------------------------------------------------------


    // Establish DIGHSB connections to input pins
    //DSP.Connect(InputPin, DSP_TO_COAX1, DSP_MODE_SE);
    //DSP.Connect(InputPin, Connect, DSP_MODE_SE);
    //DSP.Connect(InputPin, Connect, DSP_MODE_DIFF);
	 DSP.Connect(InputPin,  Connect, ConnectMode);
    // Define a waveform to contain the digitized input signal
 
    DSP.DefineWaveform (WaveformName, InputPin );
    if(SampleRate<50e6)
    {
        DSP.EnableLowSamplingMode(InputPin);  
    }
    else{
        DSP.DisableLowSamplingMode(InputPin);               
    }
    DSP.SetSampleRate  (WaveformName, SampleRate); 
    FloatS SamplePerPoint = DSP.GetSamplesPerPoint (WaveformName);
    DSP.SetRange       (WaveformName, Range);					 
    DSP.SetPoints      (WaveformName, NumSamples); 
    DSP.SetFilter      (WaveformName, DSP_FILTER_LOW_PASS, FilterFreq); //FilterFreq =50e6;
    if(Utp == true)
    {
        DSP.SetUTPAveraging (WaveformName, NumAverages);
    }
    DSP.SetOffsetMode      (InputPin, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset(InputPin, 0.0);              

    // Select and prepare waveform
    DSP.Select(WaveformName, InputPin);
    DSP.Prepare();
	
	// A delay of at least 50 uS is needed for hardware to settle, why I don't know, but it's needed
    TIME.Wait(0.01);														                                  

    // Start the digitizer and wait for capture to finish
  	 DSP.SetTimeout(((float)NumSamples/(float)SampleRate) * 1.05);
    DSP.Start(InputPin);
    DSP.Wait(InputPin);
    TIME.Wait(((float)NumSamples/(float)SampleRate) *(float)NumAverages);  //add more time for LowSamplingRate mode SPR need

    //FloatM1D simDataM1D (NumSamples); 
    //FloatM1D waveDataM1D(NumSamples); 
   
    //DSP.ReadWaveform(WaveformName, inputPin, waveDataM1D, simDataM1D); 
    //DSP.ReadWaveform(WaveformName, InputPin, UnsignedM(0), UnsignedM(NumSamples), waveDataM1D, simDataM1D); 
    FloatM2D simData(InputPin.GetNumPins(), NumSamples);

    // Read back data using sized SV array
    FloatM2D waveData(InputPin.GetNumPins(), NumSamples);
    FloatS1D data(NumSamples);
    FloatS1D data2(NumSamples,0.0);
    FloatS1D MagTempSV(NumSamples);
    FloatS1D MagTempSV2(NumSamples);
    DSP.ReadWaveform(WaveformName, InputPin, waveData, simData); 
    
    data = waveData[SITE_1][0];
   double chFreq = 10.0e6;
   FloatS outTHD_dB   = 0; 
   FloatS outSINAD_dB = 0; 
   FloatS outSNHR_dB  = 0; 
   FloatS outSFDR_dB  = 0;
   FloatS fundAmp     = -999;
   AC(NumSamples, data, SampleRate, chFreq, outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp); 
   
   if(InputPin.GetNumPins() >=2)
    {
        data2= waveData[SITE_1][1];
    }
   
    if(debugPlot == true)
    {
        BoolS Persist_Mode = true;
        //GNUPlotSV  myPlot("MeasureData", "TimeDomain");
        //  myPlot.SetPersist(Persist_Mode);
        IntS mySeries = 0;
          //myPlot.PlotTimeDomain(mySeries, data, SampleRate);   
        //myPlot.Close();  
        
        GNUPlotSV  my2ndPlot("logdBmdata", plotHeader);
        my2ndPlot.SetPersist(Persist_Mode);    
        my2ndPlot.PlotdBm(mySeries, data, SampleRate);
        //my2ndPlot.Close();
        
        if(InputPin.GetNumPins() >=2)
        {

            //GNUPlotSV  my3rdPlot("MeasureData", "TimeDomain");
              //IntS mySeries1 = 0; 
            //myPlot.SetPersist(Persist_Mode);
              //myPlot.PlotTimeDomain(mySeries, data2, SampleRate);   //plot second channel timedomain overlay chan1
            //my3rdPlot.Close();  
            
            //GNUPlotSV  myPlot("logdBmdata", "FreqDomain");  
            my2ndPlot.SetPersist(Persist_Mode);    
            my2ndPlot.PlotdBm(mySeries, data2, SampleRate); //plot second channel freq domain overlay chan1
            //my2ndPlot.Close();
        }
    }
    //save DATA to file
    LogdBm(NumSamples, 50.0, data,  MagTempSV);
    LogdBm(NumSamples, 50.0, data2, MagTempSV2);
    for (IntS i =0; i<(NumSamples/1); ++i) 
    {
       //Results[0][i] = i * binRes;
       //Results[1][i] = data[i]; //chan1 data
       //Results[2][i] = data2[i];//chan2 data       

       if(i<(NumSamples/2))
       {
           Results2[0][i] = i * binRes;
           Results2[1][i] = MagTempSV[i]; //chan1 data
           Results2[2][i] = MagTempSV2[i];//chan2 data       
       }
    }
    //WriteSVArray(Results, Header, "/tmp/" + testName+ "Hz_v.txt");  //save TimeDomain 
    Header[1] = "Chan1(dBm)";
    Header[2] = "Chan2(dBm)";
    WriteSVArray(Results2, Header, "/tmp/" + testName+ "Hz_dBm.txt");  //save FreqDomain
    std::cout<<"TestFunction Done"<<std::endl;
}


//=======================================================
void SetRFMSBPath(IntS Brick, UnsignedS msbIn, UnsignedS msbOut,UnsignedS msbPort, BoolS msbGain)
{
      //SETUP IF PATH ON MSB
     //BoolS msbGain   = false;
     //UnsignedS msbIn = 1;
     //UnsignedS msbOut= 1; 
     //UnsignedS msbPort= 1;
//     RFDIAG.SetIFMatrix(Brick, msbIn, msbOut, msbGain, msbPort); 
     //SYSTEMDIAG.ReadTemperature(const UnsignedS& Slot, const UnsignedS& Device = 1, const UnsignedS& Offset = 1);
     

}

void SetRFMSBPathMan(IntS segment, IntS slot)
{
       rfAdapterRegW_R(segment, slot, 0x30, 0x00C0);
       rfAdapterRegW_R(segment, slot, 0x31, 0x0006);     
       rfAdapterRegW_R(segment, slot, 0x34,0x444E);
}

FloatS ReadTemperature(IntS Slot, const UnsignedS& Device = 1, const UnsignedS& Offset = 1)
{
    FloatS loLimit = 25;
    FloatS hiLimit = 100;
    FloatS temp ;//= SYSTEMDIAG.ReadTemperature(Slot, Device , Offset);
    StringS TestName = "Temperature on MSB";
    DLOG.Value(temp, (loLimit) , (hiLimit),  "degreeC", TestName);  
    
    return temp;
}

//======================================
