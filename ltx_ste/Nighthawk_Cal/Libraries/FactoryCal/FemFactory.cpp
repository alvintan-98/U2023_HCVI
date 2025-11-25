#include "FemFactory.h"
#include "FemFactory.h"
#include "PlotWrapper.h"
#include "DetectorCalfactor.h"
//80-110
//300-440
//470-920
//1.2-1.6
//2.1-2.5
//4.2-6

#include <string>
#include <sstream>
#include <stdlib.h>
#include <algorithm>

#include "ModDemodMath.h"
#include "DigitizerSocket.h"
#include "PlotWrapper.h"
//#include "ModDemod.h"
#include "FactoryCal.h"

#include "NightHawkBox.h"

#define DET_DSA2_LVL    10.75
#define DET_DSA_LVL     25.75       //15.75
#define DET_DSA_START   24.25   //14.25    //14.25
#define DET_DSA_STOP    27.25   //17.25
#define DET_DSA_STEP    0.25

#define USE_DSA_OFFSET true //true

#define REFERENCE_PORT 4
 

//#include "ModDemodZigbee.h"

//#include "ScpiLan.h"

//#include "TekMdo.h"

 

Dsa3Caltable dsa3table;
 



 static unsigned  counter=1;
 
void SourceLoop(FloatS freq, FloatS level)
{

    FILE *datfile = NULL;
    std::string filename = "../DATA/SourceDrift_COOL_withRNS.dat";
   
    datfile = fopen(filename.c_str(), "w");
    if(!datfile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }

    NhPowerMeter meter;
    level+=0;  //Cable loss factor

    std::vector<double> levels;
    std::vector<unsigned> ports;

      ports.push_back(1);
       ports.push_back(2);
       ports.push_back(3);
    ports.push_back(4);
    levels.push_back(level.GetScalarValue());
       levels.push_back(level.GetScalarValue()+0);
      levels.push_back(level.GetScalarValue()+0);
      levels.push_back(level.GetScalarValue()+0);
//cables, source disconnected, retake data at 2.5GHz, look at low levels, LO drive lower and recheck evm.

    RFNH.SetSourceLevel( ports, freq.GetScalarValue(),  levels);
    
    TIME.StartTimer();
    FloatS timeval = TIME.GetTimer();

    while(timeval<86400)
    {
        double synthtemp = NHSYNTH.ReadTemperature();
        double sourcetemp = NHSRC.ReadTemperature();

        double dbmval = meter.MeasurePowerDbm(freq, 0.0);
        double dbmrms = RFNH.FEM.ReadPowerDetector(NH_P1, 10);
        fprintf(datfile, "%f  %f  %f  %f   %f\n", timeval.GetScalarValue(), synthtemp, sourcetemp, dbmval, dbmrms);
        fflush(datfile);
        TIME.Wait(500ms);
        timeval = TIME.GetTimer();
    }

    fclose(datfile);

}


 

void DebugSetSourceRamp(FloatS freq, FloatS level)
{

   //  RFNH.LoadCalfactors();

    //SetSourceLevel (freq, level);
    level+=0.0;  //Cable loss factor

    std::vector<double> levels;
    std::vector<unsigned> ports;

      ports.push_back(1);
   //   ports.push_back(2);
     //  ports.push_back(3);
  //  ports.push_back(4);
    levels.push_back(level.GetScalarValue());
   //    levels.push_back(level.GetScalarValue()+0);
   //   levels.push_back(level.GetScalarValue()+0);
   //   levels.push_back(level.GetScalarValue()+0);
//cables, source disconnected, retake data at 2.5GHz, look at low levels, LO drive lower and recheck evm.

    RFNH.SetSourceLevel( ports, freq.GetScalarValue()-20MHz,  levels);


    NHSYNTH.ReadTemperature();
    NHSRC.ReadTemperature();

 
 
    UnsignedS N =   2052096;
    FloatS    FS = 128MHz; //245.76MHz/2;
    FloatS    FF = FS/N;

    FloatS1D iwave(N), qwave(N);

    MD_MATH.GetFloatArray( SYS.GetProgramPath()+"../Waves/ramp_50db__rssi_blks_16_size_2052096_Fs_128Mhz_i.bin", BigEndianSingle, iwave);
    MD_MATH.GetFloatArray( SYS.GetProgramPath()+"../Waves/ramp_50db__rssi_blks_16_size_2052096_Fs_128Mhz_q.bin", BigEndianSingle, qwave);
    
   // iwave = iwave[1];   //0.707;
  //  qwave =qwave[1];   //0.0;  // qwave[1];

   NHAWG.SetAwgMode(DAC_NORMAL);
     NHAWG.PlayWaveform(iwave, qwave ,FS, 0);
   // RFNH.SRC.SetBBFilter(false);
    RFNH.AWG.Connect(DAC_SRC);
    
      //RFNH.AWG.SetAwgMode(DAC_UPCONVERSION);
  //  RFNH.AWG.SetStaticOutput(DAC_I, 0.707);
  //  RFNH.AWG.SetStaticOutput(DAC_Q, 0.0);
    
   RFNH.AWG.SetSampleRate(FS);
    RFNH.AWG.SetUpconverter(20MHz, POS_USB);
   // RFNH.AWG.SetClockDelay(15,0);
   
//   FloatS DIG_FF = FF;
//   FloatS DIG_FS = FS/8.0;
//   UnsignedS DIG_N = (unsigned)(DIG_FS/DIG_FF)*2;
//   FloatS ifreq = FS/4.0;
//   UnsignedS DIG_N_CPLX = DIG_N*2;
//   UnsignedS AVERAGES = 1 ;

   FloatS DIG_FF = FF;  //1KHz;
   FloatS DIG_FS = FS/256.0;
   UnsignedS DIG_N = (unsigned)(DIG_FS/DIG_FF)*2;
   FloatS ifreq = 48MHz;
   UnsignedS DIG_N_CPLX = DIG_N*2;
   UnsignedS AVERAGES = 1 ;
   
   printf("****DigN = %u   DigFs  = %f   %f\n", DIG_N.GetScalarValue(), DIG_FS.GetScalarValue() ,  (1/FF).GetScalarValue());
   FloatS1D capCplx(DIG_N_CPLX);
   FloatS1D envelope(DIG_N_CPLX);
   
   RFNH.SetupReceiver(NH_P3, freq, ifreq, -0.0);
    TIME.Wait(100ms);
   RFNH.DIG.StartDigitizer(DIG_FS, DIG_N, AVERAGES, ifreq, DIG_FREQ_IF,0.0);
   TIME.Wait((1.0/(DIG_FF)*AVERAGES*4));
 
    RFNH.DIG.ReadWaveform(DIG_CHAN_3, DIG_N_CPLX, capCplx);
    
    MD_MATH.Envelope(capCplx, envelope);
     envelope/=MATH.Max(envelope);
    envelope = MATH.Log(envelope+1e-18)*20.0;
    
    FloatS1D spectrum(DIG_N);
    spectrum = MATH.ComplexPowerFFT(capCplx);
    spectrum = MATH.Log(spectrum + 0.001e-18)*10;
    
    PLOT.TimeArray("RampSource", "ComplexCap", "capCplx", capCplx);
    PLOT.TimeArray("RampSource", "EnvelopeCap", "envelope", envelope);
    PLOT.TimeArray("RampSource", "spectrum", "spectrum", spectrum);


}
void MonitorFrequency(FloatS freq)
{

    FloatS level =0;
    
    
    level+=0;  //Cable loss factor

    std::vector<double> levels;
    std::vector<unsigned> ports;

    ports.push_back(1);
    ports.push_back(2);
    ports.push_back(3);
    ports.push_back(4);
    
    levels.push_back(level.GetScalarValue());
    levels.push_back(level.GetScalarValue()+0);
    levels.push_back(level.GetScalarValue()+0);
    levels.push_back(level.GetScalarValue()+0);
    
 

    RFNH.SetSourceLevel( ports, freq.GetScalarValue(),  levels);
     printf("SYNTH 1074 VTUNE = %10f\n" ,NHSYNTH.ReadAdcVoltage(VTUNE_1074, 10));
     
 #if 0
    GPIB.Initialize(3,GPIB_EOS_DEFAULT,0x0A );
    
    GPIB.Talk(3, "*RST");
    TIME.Wait(5s);
    GPIB.Talk(3, ":INIT:CONT ON");
  
    TIME.Wait(100ms);
    GPIB.Talk(3, ":FETCH?");
    
    StringS frequencystr = GPIB.Listen (3);
    frequencystr.Print();
    
    
    ScpiLanConnection specAn;   
    specAn.Connect("159.75.112.30", 5025);    
    specAn.Talk	(":CALC:MARK1:STAT OFF " );  //perform a max search       
    specAn.Talk	(":CALC:MARK:MAX " );  //perform a max search
     

	    specAn.Talk	(":CALC:MARK:X? "  );  
	
	    std::string resp;
	    specAn.Listen(resp);
	    printf("Rep = %s\n", resp.c_str());
	
	    specAn.Talk (":CAL:AUTO OFF");
    

        printf("SYNTH Temperature = %10f\n", NHSYNTH.ReadTemperature());
    
    
    
     printf("SYNTH 1074 VTUNE = %10f\n" ,NHSYNTH.ReadAdcVoltage(VTUNE_1074, 10));
    
    FILE *calfile = NULL;
    std::string filename = "../DATA/FreqMonitor_oven.dat";
    calfile = fopen(filename.c_str(), "w");
    if(!calfile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }
 
     for(int i= 0;i<28800;i++)
     {
     	double temperature = NHSYNTH.ReadTemperature();
	    double vtune = NHSYNTH.ReadAdcVoltage(VTUNE_1074, 10);
	    specAn.Talk	(":CALC:MARK:MAX " );  //perform a max search
	    specAn.Talk	(":CALC:MARK:X? "  );
      
      GPIB.Talk(3, ":FETCH?");
    
      StringS frequencystr = GPIB.Listen (3);
      std::string fstr = (std::string)frequencystr;
      fstr.resize(fstr.length()-1);
    cout<<fstr<<endl;
	    sleep(1);
	
	    size_t loc;
	
	    std::string resp;
	 
	    specAn.Listen(resp);
	
	    loc = resp.find('\n');
	    if(loc!=-1){
	        char junk[255];
	        resp.copy(junk, loc);
	        fprintf(calfile, "%f   %f   %s    %s\n", temperature, vtune,junk, fstr.c_str());
	        fflush(calfile);
	        }
            
            
            
            
            
	
     	//sleep(1);
     
     
     
     }
     
     
     
     
     fclose(calfile);
    

#endif

}

 

void DebugSetSourceSweep(FloatS freq, FloatS level)
{

    //SetSourceLevel (freq, level);
    level+=0.0;  //Cable loss factor

    std::vector<double> levels;
    std::vector<unsigned> ports;

    // ports.push_back(1);
    //  ports.push_back(2);
    //  ports.push_back(3);
    ports.push_back(4);
    RFNH.SetupReceiver(NH_P2, freq, 16MHz+0Hz, NH_GAIN_GAIN, 0.0,10.0);
    FloatS1D cap(8388608*2);
	RFNH.DIG.SetSampleRate(40MHz);
	RFNH.DIG.SetDecimation(0, 0);
//    RFNH.DIG.StartCapture(8388608*2, 1, 0);
//    
//   // RFNH.DIG.CaptureCW(DIG_CHAN_2, 64MHz, 32768, 1, cap);
//   
//  
//    
//    for(double lv = -55.0;lv<-10.0;lv+=1)
//    {
//    
//    levels.push_back(lv);
// 
//    RFNH.SetSourceLevel( ports, freq.GetScalarValue(),  levels);
//    levels.clear();
//    }
//  RFNH.DIG.ReadWaveform(DIG_CHAN_2, 8388608*2, cap);
// 
//PLOT.TimeArray("Sweep", "Time", "cap", cap);

//      FloatS1D cap2(8388608*3);
//     RFNH.DIG.StartCapture(8388608*2, 1, 0);
//    
//   // RFNH.DIG.CaptureCW(DIG_CHAN_2, 64MHz, 32768, 1, cap);
//   
//  
//    for(double lv = -15.0;lv>-55.0;lv-=1)
//    {
//    
//    levels.push_back(lv);
// 
//    RFNH.SetSourceLevel( ports, freq.GetScalarValue(),  levels);
//    levels.clear();
//    }
//  RFNH.DIG.ReadWaveform(DIG_CHAN_2, 8388608*2, cap2);
// 
//PLOT.TimeArray("Sweep", "Time2", "capnegative", cap2);


      UnsignedS Ncap = 65536*2;
      FloatS1D bigcap(1);
      FloatS1D mark(1);
      FloatS1D slicecap(Ncap);
    
   // RFNH.DIG.CaptureCW(DIG_CHAN_2, 64MHz, 32768, 1, cap);
     RFNH.SetupReceiver(NH_P2, freq, 1MHz+0Hz, NH_GAIN_GAIN, 0.0,28.0);
  TIME.Wait(1ms);
  levels.push_back(-45.0);
   RFNH.SetSourceLevel( ports, freq.GetScalarValue(),  levels);
   levels.clear();
   TIME.Wait(10ms);
  // for(double lv = -55.0;lv<-10.0;lv+=0.5)
  //  for(double lv = -10.0;lv>-55.0;lv-=0.5)
    //for(double lv = -10.0;lv>-25.0;lv-=3.0)
    for(double lv = -45.0;lv<-5.0;lv+=0.25)
    {
    
        levels.push_back(lv);
        RFNH.DIG.StartCapture(Ncap, 1, 0);
        RFNH.SetSourceLevel( ports, freq.GetScalarValue(),  levels);
        levels.clear();
        TIME.Wait(10ms);
        RFNH.DIG.ReadWaveform(DIG_CHAN_2,Ncap, slicecap);
        bigcap.Resize(bigcap.GetSize()+Ncap, SV_CONTENT_KEEP);
        mark.Resize(bigcap.GetSize()+Ncap, SV_CONTENT_KEEP);
        bigcap.Slice(bigcap.GetSize()-Ncap, bigcap.GetSize()-1) = slicecap;
        mark[bigcap.GetSize()-Ncap] = 1;
    }
 
 
PLOT.TimeArray("Sweep", "sliced", "bogcap", bigcap);
PLOT.TimeArray("Sweep", "sliced", "mark", mark);


}

 
 
 void DebugSetSource4(FloatS freq, FloatS level)
{

    //SetSourceLevel (freq, level);
    level+=0.0;  //Cable loss factor

    std::vector<double> levels;
    std::vector<unsigned> ports;

      //ports.push_back(1);
    //  ports.push_back(2);
    //  ports.push_back(3);
     ports.push_back(4);
    levels.push_back(level.GetScalarValue());
    //  levels.push_back(level.GetScalarValue()+0);
    //  levels.push_back(level.GetScalarValue()+0);
    //  levels.push_back(level.GetScalarValue()+0);
//cables, source disconnected, retake data at 2.5GHz, look at low levels, LO drive lower and recheck evm.

    RFNH.SetSourceLevel( ports, freq.GetScalarValue(),  levels);

  
    NHSYNTH.ReadTemperature();
    NHSRC.ReadTemperature(); 


    RFNH.AWG.SetClockDelay(15,0);
 
 return;

#if 0
    UnsignedS N =  8192;
    FloatS    FS = 16MHz; //245.76MHz/2;
    FloatS    FF = FS/N;

    FloatS1D iwave(N), qwave(N);

    MD_MATH.GetFloatArray( "../Waves/zigbee_1Msps_sfd_8192_x16_i.bin", BigEndianSingle, iwave);
    MD_MATH.GetFloatArray( "../Waves/zigbee_1Msps_sfd_8192_x16_q.bin", BigEndianSingle, qwave);

    MD_MATH.NormalizeToRss(iwave, qwave);

    //2.5GHz use these values with filter HI
    MD_MATH.QuadraturePhaseCorrection(iwave, qwave,0.443);   //1.5 degrees according to vsa
    qwave*=MATH.Pow(FloatS(10.0), FloatS((0.09)/20.0));
    //  MD_MATH.SkewIQ(iwave, qwave, 80MHz, 12ps);
    MD_MATH.NormalizeToRss(iwave, qwave);

    //iwave*=0.98;
    //qwave*=0.98;
 
    NHAWG.SetAwgMode(DAC_NORMAL);
    iwave.Resize(32768, SV_CONTENT_KEEP);
    qwave.Resize(32768, SV_CONTENT_KEEP);
    
    iwave.Slice(8192, 16383) = 0.0;
    qwave.Slice(8192, 16383) = 0.0;
    
   NHAWG.PlayWaveform(iwave, qwave ,FS, 0);

    //   RFNH.SRC.SetBBFilter(false);
    RFNH.AWG.Connect(DAC_SRC);
    RFNH.AWG.SetClockDelay(15,0);

    //RFNH.AWG.SetPeakOutputVoltage(DAC_I, 0.5);
 //NHAWG.StopWaveform();
#endif
  
    FloatS FS = 64MHz;
    UnsignedS DECI_RATIO =4;
    FloatS EffectiveFs = FS/FloatS((double)DECI_RATIO);
    UnsignedS N = 8192/DECI_RATIO;
    FloatS FF = EffectiveFs/FloatS((double)N);
    FloatS tonef = FF*5.0;
    
    printf("Eff FS = %f\n", EffectiveFs.GetScalarValue());
     
     

    RFNH.SetupReceiver(NH_P4, freq,tonef , NH_GAIN_THRU, 15.0, 10.0);
 
 if(MD_MATH.IsPowerOfTwo(DECI_RATIO))
 {
      
  
 }else
 {
    printf("NOT POWER OF TWO!\n");
    return;
 }
 printf("Tone Freq = %f\n", tonef.GetScalarValue());
 
    FloatS1D cap(N);
    // int returnval = system("xmessage -buttons OK Please connect power meter to USB port and press OK when ready\n");
RFNH.DIG.SetSampleRate(FS);

RFNH.DIG.SetDecimation(0MHz, DECI_RATIO);
TIME.Wait(100ms);
    RFNH.DIG.StartCapture(N,1, 1s);
    
   // RFNH.DIG.CaptureCW(DIG_CHAN_2, 64MHz, 32768, 1, cap);
   
   RFNH.DIG.ReadWaveform(DIG_CHAN_4, N, cap);
   
 
    FloatS1D spectrum(N/2+1);
    spectrum = MATH.Log(MATH.PowerFFT(cap)+1e-18)*10.0;
    PLOT.Spectrum("Decimation", "Debug", "spectrum", spectrum, 1, 0);
    PLOT.TimeArray("Decimation", "Debug3", "tme", cap);



}

 

//void SetSourceLevel(double frequency, double level)
//{
//    GainPath pathToUse;
//
//
//    SourceCaltable srccaltable;
//    StringS testername = SYS.GetTesterName();
//    std::string filename = "../DATA/Calib_Factory_SRC"+(std::string)testername;
//    srccaltable.ReadCalfactors(filename);
//
//
//    double maxpoutdsa = 16.0;
//    pathToUse = NH_GAIN_GAIN;
//    if(level<=-20.0)
//    {
//        pathToUse = NH_THRU_GAIN;
//        maxpoutdsa = 0.0;
//        printf("NH_THRU_GAIN\n");
//    }
//     if(level<=-50.0)
//   // if(level<=-35.0)
//    {
//        pathToUse = NH_THRU_THRU;
//        maxpoutdsa = 0.0;
//        printf("NH_THRU_THRU\n");
//    }
//
//
//
//    unsigned long key = srccaltable.MakeRangeKey( pathToUse,maxpoutdsa, 0.0);
//    printf("Max Pout DSA = %f\n", maxpoutdsa);
//
//    double maxPout = srccaltable.GetCalfactor(frequency, key);//Max Pout with the nominal DSA3 value
//    printf("MaxPout = %f\n", maxPout);
//    //GetDsa3Value(frequency, dsavalue);
//
//    double totalAtten = maxPout - level;
//
//    printf("Total Atten = %f\n", totalAtten);
//    double dsa1val = 0.0;
//    double dsa2val = 0.0;
//    if(totalAtten< 0.0) //Less attenuation at dsa3 (We need more signal)
//    {
//        dsa1val = maxpoutdsa;
//        dsa2val = 0.0;
//
//    }
//    else
//    {
//        //else all attenuation
//        double attenToUse = round(totalAtten)+maxpoutdsa;  //we are using 1dB steps
//        printf("Atten To Use = %f\n", attenToUse);
//
//
//        dsa1val = attenToUse;
//        dsa2val = 0.0;
//        if(attenToUse >31)
//        {
//
//            attenToUse =floor(totalAtten-31);
//            dsa1val = 31.0;
//            dsa2val = attenToUse;
//        }
//    }
//    //Lookup calfactor
//    double calf = srccaltable.GetCalfactor(frequency, srccaltable.MakeRangeKey( pathToUse,dsa1val,dsa2val));
//
//
//    double outputdsa = level-calf;
//
//    printf("DSA1 = %f  DSA2 = %f  Calf = %f  Output DSA = %f\n", dsa1val, dsa2val, calf, outputdsa);
//
//
////unsigned dsa3valuetouse = dsa3table.GetDsaValue(frequency, outputdsa);
//    unsigned dsa3valuetouse = srccaltable.GetFeDsaCalfactor(4, frequency, outputdsa); //           .GetDsaValue(frequency, outputdsa);
//
//    double dd = dsa3valuetouse*0.25;
//
//    printf("DSA3 Value Picked = %f\n", dd);
//
//    RFNH.SetSource(NHMSR.IndexToPort(4), frequency,  dsa1val,  dsa2val,  dd,pathToUse );
//
//
//}


////USE THIS ONE!
//IntS SourceCalibrationV1()
//{
//#define IF_DSA 15.75
//    //std::vector<double>calfreqs;
//    std::vector<double> calfreqs = RFNH.BuildFreqList(false, false, false, false, true, false);
//    //CreateDefaultFreqList(calfreqs);
//
//    NhPowerMeter meter;
//    SourceCaltable srccaltable;    //create the caltable
//    std::sort(calfreqs.begin(), calfreqs.end());
//    RFNH.DIG.SetDecimation(0.0, 0);
//    unsigned long freqindex, numfreqs = calfreqs.size();
//    double detectorvoltage;
//    FloatS waittime;
//    double previous_freq = 0.0;
//
//
//    UnsignedS N = 8192;
//    // FloatS  IF_F = 20.48MHz;   //16.384MHz;
//    FloatS  FS = 81.92MHz;   //4.096MHz;
//    unsigned AVGS = 1;
//    FloatS FF = FS/N;
//    FloatS IF_F= (FloatS((unsigned)((41MHz)/FF))*FF);
//    UnsignedS bin = MD_MATH.BinNumberReal(IF_F, FS, N);
//
//    FloatS DIG_IF = 0.0;
//    FloatS DIG_CARRIER = IF_F;
//    FloatS1D cap(N);
//    FloatS1D fd(N/2+1);
//
//    FloatS1D cplxCap(N*2);
//    FloatS1D spectrum(N);
//    FloatS1D envelope(N);
//    double digpowersrc, rxcalfactor_gt, rxcalfactor_tt;
//
//    unsigned portnum = REFERENCE_PORT;  //4;    //Reference PORT
//
//    FILE *calfile = NULL;
//    std::string filename = "../DATA/Calib_Source.cal_Run_";
//    filename+=unsigned_to_string(counter)+"_Port_"+unsigned_to_string(portnum);
//    calfile = fopen(filename.c_str(), "w");
//    if(!calfile)
//    {
//        fprintf(stderr, "ERROR WRITING FILE!\n");
//    }
//
//
//    NhPort theport = NHMSR.IndexToPort(portnum);
//
//
//    //Load caltable from file
//    DetectorCaltable caltable;
//    StringS testername = SYS.GetTesterName();
//    std::string factfilename = "../DATA/Calib_Factory"+(std::string)testername;
//    factfilename+="_Port_"+unsigned_to_string(portnum);
//    caltable.ReadFactoryCalfactors(factfilename);
//
//    std::vector< double> rxcalf_gt;
//    std::vector< double> rxcalf_gtl;
//    std::vector< double> rxcalf_tt;
//
//    SourceCalPath thedefaultpath = GetDefaultCalPathSource(calfreqs[0]);
//    SourceCalPath thecalpath = thedefaultpath;
//    SetupCWSource(theport, calfreqs[0],  thedefaultpath );
//
//
//    //Get the receiver calfactor for each freq
//    for(freqindex = 0; freqindex<numfreqs; freqindex++)
//    {
//        printf("\n\n");
//        printf("############################################\n");
//
//        waittime = 50ms;
//
//        thedefaultpath = GetDefaultCalPathSource(calfreqs[freqindex]);
//        thecalpath = thedefaultpath;
//        SetupCWSource(theport, calfreqs[freqindex], thedefaultpath);        //This puts it in source mode
//
//        printf("FREQ = %f\n", calfreqs[freqindex]);
//
//        //Gain Gain First
//        //Transfer RMS to receiver
//
//        //Take measurement with RMS detector
//        detectorvoltage = NHMSR.ReadPowerDetector(theport, 10);
//
//        //Calibrate value
//        double sourceDbm = 10.0*log10(caltable.GetDbmValue(calfreqs[freqindex],detectorvoltage));
//
//        //Flip to receiver
//        // SetupReceiver(theport, calfreqs[freqindex],IF_F, NH_GAIN_GAIN, 0.0, 20.0);
//        RFNH.SetupReceiver(theport, calfreqs[freqindex],IF_F, NH_GAIN_THRU, 0.0, IF_DSA*1.5);
//        NHMSR.SetFeMode (theport, MSR_FE_LPBK);
//        TIME.Wait(100ms);
//
//        //Take reference measurement
//        printf("##Loopback Source port to Measure##\n");
//        printf("Dsa1 = %f   Dsa2 = %f    Path = %u\n", thedefaultpath.dsa1val, thedefaultpath.dsa2val, (unsigned)thedefaultpath.path);
// 
//        RFNH.DIG.CaptureCW((DigChannel)portnum, FS, N, 8, cap);
//        fd = MATH.PowerFFT(cap)+1e-18;
//        digpowersrc = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
//
//        rxcalfactor_gt = MATH.Log(MATH.Pow(FloatS(10.0), FloatS(sourceDbm/10.0))/MATH.Pow(FloatS(10.0), FloatS(digpowersrc/10.0)))*10.0;
//        printf("Dig Power = %f dBm    RMS Power = %f  dBm DetVoltage = %f V Max Dig = %f   RX Calfactor = %f dBm\n", digpowersrc, sourceDbm, detectorvoltage,MATH.Max(MATH.Abs(cap)).GetScalarValue(), rxcalfactor_gt);
//
//        rxcalf_gt.push_back(rxcalfactor_gt);
//
//
//       
//
//
//        //Measure Thru-Thru
//        RFNH.SetupReceiver(theport, calfreqs[freqindex],IF_F, NH_THRU_THRU, 0.0, IF_DSA);   //*2);
//        NHMSR.SetFeMode (theport, MSR_FE_LPBK);
//        TIME.Wait(100ms);
//
//        //Take reference measurement
//        printf("##Loopback Source port to Measure Thru Thru##\n");
// 
//
//        RFNH.DIG.CaptureCW((DigChannel)portnum, FS, N, 8, cap);
//        fd = MATH.PowerFFT(cap)+1e-18;
//        digpowersrc = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
//
//
//        rxcalfactor_tt = MATH.Log(MATH.Pow(FloatS(10.0), FloatS(sourceDbm/10.0))/MATH.Pow(FloatS(10.0), FloatS(digpowersrc/10.0)))*10.0;
//        printf("Dig Power = %f dBm    RMS Power = %f  dBm DetVoltage = %f V Max Dig = %f  RX Calfactor GT = %f dBm RX Calfactor TT = %f dBm\n", digpowersrc, sourceDbm, detectorvoltage,MATH.Max(MATH.Abs(cap)).GetScalarValue(), rxcalfactor_gt, rxcalfactor_tt);
//
//        rxcalf_tt.push_back(rxcalfactor_tt);
//        
//        
//        
//        
//         //Measure Gain-THRU_LESS_IF
//        thedefaultpath.path = NH_THRU_GAIN; //change the path
//        
//        printf("Dsa1 = %f   Dsa2 = %f    Path = %u\n", thedefaultpath.dsa1val, thedefaultpath.dsa2val, (unsigned)thedefaultpath.path);
//
//        SetupCWSource(theport, calfreqs[freqindex], thedefaultpath);        //This puts it in source mode
//        RFNH.SetupReceiver(theport, calfreqs[freqindex],IF_F, NH_GAIN_THRU, 0.0, IF_DSA*1.5);
//        NHMSR.SetFeMode (theport, MSR_FE_LPBK);
//        
//        //Capture in the old range
//        RFNH.DIG.CaptureCW((DigChannel)portnum, FS, N, 8, cap);
//        fd = MATH.PowerFFT(cap)+1e-18;
//        digpowersrc = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
//        sourceDbm = digpowersrc+rxcalfactor_gt;
//  
//        printf("New source dbm = %f\n", sourceDbm);
//        //Now setup receiver in the new range
//        RFNH.SetupReceiver(theport, calfreqs[freqindex],IF_F, NH_GAIN_THRU, 0.0, IF_DSA/2);
//        NHMSR.SetFeMode (theport, MSR_FE_LPBK);
//        TIME.Wait(100ms);
//
//        //Take reference measurement
//        printf("##Loopback Source port to Measure Gain Thru Less IF##\n");
// 
//
//        RFNH.DIG.CaptureCW((DigChannel)portnum, FS, N, 8, cap);
//        fd = MATH.PowerFFT(cap)+1e-18;
//        digpowersrc = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
//
//        rxcalfactor_tt = MATH.Log(MATH.Pow(FloatS(10.0), FloatS(sourceDbm/10.0))/MATH.Pow(FloatS(10.0), FloatS(digpowersrc/10.0)))*10.0;
//        printf("Dig Power = %f dBm    RMS Power = %f  dBm DetVoltage = %f V Max Dig = %f  RX Calfactor GT = %f dBm RX Calfactor TT = %f dBm\n", digpowersrc, sourceDbm, detectorvoltage, MATH.Max(MATH.Abs(cap)).GetScalarValue(), rxcalfactor_gt, rxcalfactor_tt);
//
//        rxcalf_gtl.push_back(rxcalfactor_tt);
//        
//        
//        
//
//
//        fprintf(calfile, "%f    %f   %f  %f  %f  %f\n",calfreqs[freqindex], digpowersrc, sourceDbm, detectorvoltage, rxcalfactor_gt, rxcalfactor_tt);
//
//        PLOT.Basic("Src Loopback", "ReferenceMeasure", StringS(unsigned_to_string(freqindex).c_str()), MATH.Log(fd)*10.0, PLOT.GetConfigLine());
//        //  PLOT.Basic("Src Loopback", "ReferenceTime", StringS(unsigned_to_string(freqindex).c_str()), cplxCap, PLOT.GetConfigLine());
//        //  PLOT.Basic("Src Loopback", "ReferenceEnvelope", StringS(unsigned_to_string(freqindex).c_str()), envelope, PLOT.GetConfigLine());
//        //  printf("Max Envelope = %f\n", MATH.Max(envelope).GetScalarValue());
//
//
//    }
//    fclose(calfile);
//
// 
//    SourceCalPath calpath;
//    unsigned averagez = 1;
//    double meterdbm;
//    for(int pathindex = 0; pathindex<3; pathindex++)
//    {
//        GainPath PATH_TO_CAL = NH_THRU_THRU;
//        switch(pathindex)
//        {
//        case(0):
//            printf("Gain Gain\n");
//            PATH_TO_CAL = NH_GAIN_GAIN;
//            break;
//        case(1):
//            printf("Thru Gain\n");
//            PATH_TO_CAL = NH_THRU_GAIN;
//            break;
//        case(2):
//            printf("Thru Thru\n");
//            PATH_TO_CAL = NH_THRU_THRU;
//            break;
//
//        default:
//            break;
//
//        }
//
//
//        //Calibrate the source
//        for(freqindex = 0; freqindex<numfreqs; freqindex++)
//        {
//
//
//            GainPath RX_PATH = NH_GAIN_THRU;
//            double ifdsamultiplier =1.0;
//            double rx_calf;
//            if(PATH_TO_CAL == NH_GAIN_GAIN)
//            {
//                rx_calf = rxcalf_tt[freqindex];
//                RX_PATH = NH_THRU_THRU;
//                ifdsamultiplier = 1.0;   //2.0;
//            }
//            else
//            {   if(PATH_TO_CAL == NH_THRU_THRU)
//                {
//
//                    rx_calf = rxcalf_gtl[freqindex];
//                    RX_PATH = NH_GAIN_THRU;
//                    ifdsamultiplier = 0.5;
//                }
//                else
//                {
//                    rx_calf = rxcalf_gt[freqindex];
//                    ifdsamultiplier = 1.5;
//                }
//            }
//            calpath =GetDefaultCalPathSource(calfreqs[freqindex]);  //this is gain gain
//            printf("RX Calfactor = %f\n", rx_calf);
//
//            calfile = NULL;
//            filename = "../DATA/Calib_Source_LoopBack.cal_Run_";
//            filename+=unsigned_to_string(counter)+"_Port_"+unsigned_to_string(portnum);
//            filename+="_freq_"+double_to_string(calfreqs[freqindex])+"_path_"+unsigned_to_string(PATH_TO_CAL)+".dat_July15";
//            calfile = fopen(filename.c_str(), "w");
//            if(!calfile)
//            {
//                fprintf(stderr, "ERROR WRITING FILE!\n");
//                return(0);
//            }
//
//
//
//            for(double totalatten = 0; totalatten<63; totalatten+=1.0) //1dB steps
//            {
//
//
//                if(totalatten  < 31.75)
//                {   calpath.dsa1val = totalatten;
//                    calpath.dsa2val = 0.0;
//
//
//                } else
//                {
//                    calpath.dsa2val = totalatten-calpath.dsa1val;
//
//                }
//
//                calpath.path = PATH_TO_CAL;
//                SetupCWSource(theport, calfreqs[freqindex], calpath);
//
//
//                //Measure
//                RFNH.SetupReceiver(theport, calfreqs[freqindex],IF_F, RX_PATH, 0.0, IF_DSA*ifdsamultiplier);
//                NHMSR.SetFeMode (theport, MSR_FE_LPBK);
//                //TIME.Wait(100ms);
//                TIME.Wait(10ms);
//                averagez = 1;
//                if ((calpath.dsa1val + calpath.dsa2val)>15.0)
//                    averagez = 10;
//                if ((calpath.dsa1val + calpath.dsa2val)>25.0)
//                    averagez = 32;
//
//                if((calpath.dsa1val> 10))
//                    averagez = 512;
//
//averagez = 512;
//                //Take reference measurement
//                //printf("##Loopback Source port to Measure##\n");
//#if 0
//                ComplexCapture(FS,  N, DIG_IF, DIG_CARRIER, averagez, 280MHz,  cplxCap);
//                spectrum = MATH.ComplexPowerFFT(cplxCap);
//                VP.Mgsq(cplxCap, 1, envelope , 0, envelope.GetSize()-1);
//                envelope = MATH.Sqrt(envelope);
//
//                if(MATH.Max(envelope) > 1.0)
//                    printf("WARNING:WAVEFORM CLIPPING !!!!!!!!!!!!!!\n");
//
//                digpowersrc = CONV.VoltsTodBm(MATH.Sqrt( FloatS(spectrum[0]/2.0)), 50.0);
//                double noisepower = CONV.VoltsTodBm(MATH.Sqrt( FloatS(MATH.Sum(spectrum.Slice(1, spectrum.GetSize()-1))/2.0)), 50.0);
//                noisepower -=MATH.Log(FS-FF)*10.0;
//#endif
//                RFNH.DIG.CaptureCW((DigChannel)portnum, FS, N, 8, cap);
//                fd = MATH.PowerFFT(cap)+1e-18;
//                digpowersrc = CONV.VoltsTodBm(MATH.Sqrt(FloatS(fd[bin])/2.0), 50.0);
//
//                double sourcepower = digpowersrc+rx_calf;
//
//                srccaltable.AddCalfactor(calfreqs[freqindex], srccaltable.MakeRangeKey(calpath.path, calpath.dsa1val, calpath.dsa2val), sourcepower);
//                double getcheck = srccaltable.GetCalfactor(calfreqs[freqindex], srccaltable.MakeRangeKey(calpath.path, calpath.dsa1val, calpath.dsa2val));
//#if 0
//                NHMSR.SetFeMode (theport, MSR_FE_SOURCE);
//                meterdbm = meter.MeasurePowerDbm(calfreqs[freqindex], 0.0);
//#endif
//
//                //  printf("Freq = %f  dsa1 = %f  dsa2 = %f  dsa3 = %f sourcepower = %f maxenvelope = %f  meterdbm = %f  error = %f  NoisePower = %f dBm/Hz  GetCheck = %f\n", calfreqs[freqindex], calpath.dsa1val, calpath.dsa2val, calpath.dsa3val, sourcepower, MATH.Max(envelope).GetScalarValue(), meterdbm, meterdbm-sourcepower, noisepower, getcheck);
//                printf("Freq = %f  dsa1 = %f  dsa2 = %f  dsa3 = %f Max = %f  Min = %f averages = %u sourcepower = %f maxenvelope = %f  meterdbm = %f  error = %f  NoisePower = %f dBm/Hz  GetCheck = %f\n", calfreqs[freqindex], calpath.dsa1val, calpath.dsa2val, calpath.dsa3val,MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue(), averagez, sourcepower, MATH.Max(envelope).GetScalarValue(), meterdbm, meterdbm-sourcepower, 0.0, getcheck);
//
//                // fprintf(calfile, "  %f    %f   %f    %f   %f   %f   %f   %f %f\n", calfreqs[freqindex], calpath.dsa1val, calpath.dsa2val, calpath.dsa3val, sourcepower, MATH.Max(envelope).GetScalarValue(), meterdbm, meterdbm-sourcepower, noisepower);
//                fprintf(calfile, "  %f    %f   %f    %f   %f   %f   %f   %f %f\n", calfreqs[freqindex], calpath.dsa1val, calpath.dsa2val, calpath.dsa3val, sourcepower, MATH.Max(envelope).GetScalarValue(), meterdbm, meterdbm-sourcepower, 0.0);
//                fflush(calfile);
//
//
//
//            }
//            fclose(calfile);
//        }
//
//
//
//
//    }
//
//    counter++;
//    testername = SYS.GetTesterName();
//    std::string calfilename = "../DATA/Calib_Factory_SRC"+(std::string)testername;
//    srccaltable.WriteCalfactors(calfilename);
//
//
//    return(0);
//}



//Get the calibration path used to calibrate the RMS detector on the source side
SourceCalPath GetDefaultCalPathSource(double CarrierFreq)
{
#if 0
    //Trying to equalize the source power over freq
    double dsaoffset = GetDsa1EqualizationValue(CarrierFreq);
    SourceCalPath path;

    path.dsa3val = 10.0;  //10dB on the FEM DSA
    path.dsa2val = 10.75;
    path.dsa1val = 25.75+dsaoffset;   //Use dsa1 as the equalizer;
    path.path = NH_GAIN_GAIN;
#endif

     double freq = CarrierFreq;
     double mindsaval;
     SourceCalPath path;

#if 0   //Min DSA1 value, Old V3 calibration
     if(freq<3.7GHz) 
            {
            //mindsaval = round(freq*-4.52108e-9 + 15.77039 +3);
              mindsaval =   round((pow(freq/1e6, 5.0)*1.8948e-16) + (powf(freq/1e6, 4.0)*-2.69697e-12)+(powf(freq/1e6, 3.0)*1.31706e-8)+(powf(freq/1e6, 2.0)*-2.63757e-5)+((freq/1e6)*0.014890935)+17.57245736);
           
           }
           else
           {
                  if((freq>5.2GHz) )  //Commented Fri Mar29, 2013
                    mindsaval = 4.0;
                  else 
                    mindsaval = 0.0;
            
           }
 #endif
 mindsaval = min_dsa1_table[FREQINDEXMINDSA(freq)];     //newv4
 
      path.dsa3val = 10.0;
      path.dsa2val = 0.0;
   //printf("Mindsaval = %f\n", mindsaval);
      path.dsa1val = mindsaval + 6.0;
      path.path = NH_GAIN_GAIN;

    return(path);
}

 
 

