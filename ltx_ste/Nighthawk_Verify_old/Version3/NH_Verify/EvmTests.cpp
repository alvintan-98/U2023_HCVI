#include "Unison.h"
#include "ModDemod.h"

#include "NightHawkBox.h"
#include <vector>
#include "ScpiLan.h"


void InitEvmStuff()
{
  //  RFNH.LoadCalfactors();
 //     RFNH.AWG.Calibrate();
  RFNH.DIG.Initialize();
   RFNH.DIG.Calibrate();
    
    RFNH.DIG.SetIFDcNull();
    
    VSA.Library.AddLibPath(SYS.GetProgramPath()+"./ModDemodDev/DSP_LIBS");

}


void ZigBeeEvmTest()
{
    std::vector<unsigned> ports;
    std::vector<double> levels;
    
    ports.push_back(1);
    levels.push_back(-5.0);

    double RfFreq = 2.45GHz;
   
    RFNH.SetSourceLevel(ports, RfFreq, levels);
    
  
    
     RFNH.AWG.SetClockDelay(18, 0);  
     RFNH.AWG.SetCorrectionClockDelay(18, 0);

 
    UnsignedS N =  8192;
    FloatS    FS = 16MHz; //245.76MHz/2;
    FloatS    FF = FS/N;
    FloatS  IFFreq = 48MHz;

    FloatS1D iwave(N), qwave(N);

    VSA.Math.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/ZigBee/zigbee_1Msps_sfd_8192_x16_i.bin",   iwave);
    VSA.Math.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/ZigBee/zigbee_1Msps_sfd_8192_x16_q.bin",   qwave);

    MD_MATH.NormalizeToRss(iwave, qwave);

    //2.5GHz use these values with filter HI
    VSA.Math.QuadraturePhaseCorrection(iwave, qwave,0.490);   //1.5 degrees according to vsa
     qwave*=MATH.Pow(FloatS(10.0), FloatS(0.065/20.0));
    //  MD_MATH.SkewIQ(iwave, qwave, 80MHz, 12ps);
    MD_MATH.NormalizeToRss(iwave, qwave);

   //iwave*=0.94876;
    NHAWG.SetAwgMode(DAC_NORMAL);
    NHAWG.PlayWaveform(iwave, qwave ,FS, 0);

  
    RFNH.AWG.Connect(DAC_SRC);
   
 
    RFNH.AWG.SetPeakOutputVoltage(DAC_I, 0.45);
    RFNH.AWG.SetPeakOutputVoltage(DAC_Q, 0.45);
    
    
   
   
    
    RFNH.SetupReceiver(NH_P3, RfFreq, IFFreq, -18.0);
    RFNH.DIG.StartDigitizer(FS, N,1, IFFreq, DIG_FREQ_IF, 0.0);
    
    TIME.Wait(100ms);
    
    FloatS1D cap(N*2);
    
    RFNH.DIG.ReadWaveform(DIG_CHAN_3, N*2, cap);
    
    
    VSAPlotter::PLOT.BasicLine("Zigbee", "Capture", "cap", cap);
    
    cap = MATH.ComplexFFT(cap);
    cap[0] = 0.0;
    cap[1] = 0.0;
    cap = MATH.InverseComplexFFT(cap);
    
    ZigbeeEvmData results;
    VSA.ZIGBEE.Evm(cap, 0.0, FS, ZIGBEE_FREQ_CORR_OFF, results, true);
    
    
    
    


}
void AC80211EvmTest()
{
    std::vector<unsigned> ports;
    std::vector<double> levels;
    
    ports.push_back(1);
    levels.push_back(-0.0);

    double RfFreq =2.4GHz;
   
    //RFNH.SetSourceLevel(ports, RfFreq, levels);
    RFNH.SetSource(NH_P1, RfFreq, 0.0, 0.0, 0.0, NH_THRU_THRU);
    
  
    
     RFNH.AWG.SetClockDelay(18, 0);  
     RFNH.AWG.SetCorrectionClockDelay(18, 0);

 
 
 
    UnsignedS N =  8192*3;
    FloatS    FS = 80MHz*2; //245.76MHz/2;
    FloatS    FF = FS/N;
    FloatS IFFreq = 80MHz;

    FloatS1D iwave(N), qwave(N);

    VSA.Math.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/802_11/AC/Dot11AC_80MHzBW_160MHzFS_16000samples_win16032_i.bin",  iwave);
    VSA.Math.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/802_11/AC/Dot11AC_80MHzBW_160MHzFS_16000samples_win16032_q.bin",  qwave);
//    MD_MATH.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/802_11/AC/dot11ac_mcs_9_VHT160M_160MHz_16000_I.bin", BigEndianSingle, iwave);
//    MD_MATH.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/802_11/AC/dot11ac_mcs_9_VHT160M_160MHz_16000_Q.bin", BigEndianSingle, qwave);
    
    //   iwave = 1.0;
   //    qwave = 1.0;

    VSA.Math.NormalizeToRss(iwave, qwave);
    
   
       // VSA.Math.QuadraturePhaseCorrection(iwave, qwave,-1.45-2.0-2.0-0.3-0.1-0.1+0.1-0.01);   //1.5 degrees according to vsa
      // VSA.Math.QuadraturePhaseCorrection(iwave, qwave, 0.45);   //2.45GHz
     // qwave*=MATH.Pow(FloatS(10.0), FloatS((0.071-0.01)/20.0));           //2.45GHz
   // qwave*=MATH.Pow(FloatS(10.0), FloatS((0.02+0.034-0.02)/20.0));
      //  VSA.Math.SkewIQ(iwave, qwave, FS, -146ps);        //for 80MHz
     //  MD_MATH.SkewIQ(iwave, qwave, FS,8ps);        //for 80MHz

    //  NHAWG.QuadraturePhaseCorrection( 0.0);

    VSA.Math.NormalizeToRss(iwave, qwave);

  

   //iwave*=0.94876;
    NHAWG.SetAwgMode(DAC_NORMAL);
    NHAWG.PlayWaveform(iwave, qwave ,FS, 0);
    
    NHAWG.SetUpconverter(100MHz, POS_USB);
    RFNH.SRC.SetBBFilter(false);
  
    RFNH.AWG.Connect(DAC_SRC);
   
 
    RFNH.AWG.SetPeakOutputVoltage(DAC_I, 0.5);
    RFNH.AWG.SetPeakOutputVoltage(DAC_Q, 0.5);
    
    
   
   
    
    RFNH.SetupReceiver(NH_P3, RfFreq, IFFreq, -18.0);
//    RFNH.DIG.StartDigitizer(FS, N,1, IFFreq, DIG_FREQ_IF, 0.0);
//    
//    TIME.Wait(100ms);
//    
    FloatS1D cap(N*2);
//    
//    RFNH.DIG.ReadWaveform(DIG_CHAN_3, N*2, cap);
    
    
    VSAPlotter::PLOT.BasicLine("Zigbee", "Capture", "cap", cap);
    
    cap = MATH.ComplexFFT(cap);
    cap[0] = 0.0;
    cap[1] = 0.0;
    cap = MATH.InverseComplexFFT(cap);
    
//    ZigbeeEvmData results;
//    VSA.ZIGBEE.Evm(cap, 0.0, FS, ZIGBEE_FREQ_CORR_OFF, results, true);
//    
 
   


}

void A80211EvmTest()
{
    std::vector<unsigned> ports;
    std::vector<double> levels;
    
    RFNH.DIG.SetIFDcNull();
    
    ports.push_back(1);
    levels.push_back(5.0);

    double RfFreq = 2.4GHz;
   
      RFNH.SetSourceLevel(ports, RfFreq, levels);
  //  RFNH.SetSource(NH_P1, RfFreq, 0.0, 0.0, 0.0, NH_THRU_GAIN);
    
  
    
     RFNH.AWG.SetClockDelay(18, 0);  
     RFNH.AWG.SetCorrectionClockDelay(18, 0);

 
 
 
    UnsignedS N =  8192;
    FloatS    FS = 80MHz; //245.76MHz/2;
    FloatS    FF = FS/N;
    FloatS IFFreq = 20MHz;

    FloatS1D iwave(N), qwave(N);

    VSA.Math.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/802_11/A_G/bb_i_54Mbps.bin",  iwave);
    VSA.Math.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/802_11/A_G/bb_q_54Mbps.bin",  qwave);
    
    FloatS1D ideci(N/2), qdeci(N/2);
    FloatS1D cplxRef(N);
    
    ideci =  MATH.Decimate(iwave, 2);
    qdeci =  MATH.Decimate(qwave, 2);
    
    VSA.Math.InterleaveComplex(ideci, qdeci, cplxRef);
    FloatM1D cplxRefm = cplxRef.Slice(0, 6751);
    
    
    
//    MD_MATH.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/802_11/AC/dot11ac_mcs_9_VHT160M_160MHz_16000_I.bin", BigEndianSingle, iwave);
//    MD_MATH.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/802_11/AC/dot11ac_mcs_9_VHT160M_160MHz_16000_Q.bin", BigEndianSingle, qwave);
    
    //   iwave = 1.0;
   //    qwave = 1.0;

    VSA.Math.NormalizeToRss(iwave, qwave);
    
   
       // VSA.Math.QuadraturePhaseCorrection(iwave, qwave,-1.45-2.0-2.0-0.3-0.1-0.1+0.1-0.01);   //1.5 degrees according to vsa
       VSA.Math.QuadraturePhaseCorrection(iwave, qwave, 0.45-0.1-0.01+0.01+0.004);   //2.45GHz
      qwave*=MATH.Pow(FloatS(10.0), FloatS((0.071-0.01+0.00)/20.0));           //2.45GHz
   // qwave*=MATH.Pow(FloatS(10.0), FloatS((0.02+0.034-0.02)/20.0));
        VSA.Math.SkewIQ(iwave, qwave, FS, -146ps);        //for 80MHz
     //  MD_MATH.SkewIQ(iwave, qwave, FS,8ps);        //for 80MHz

    //  NHAWG.QuadraturePhaseCorrection( 0.0);

    VSA.Math.NormalizeToRss(iwave, qwave);

  

   //iwave*=0.94876;
    NHAWG.SetAwgMode(DAC_NORMAL);
    NHAWG.PlayWaveform(iwave, qwave ,FS, 0);

  
    RFNH.AWG.Connect(DAC_SRC);
   
 
    RFNH.AWG.SetPeakOutputVoltage(DAC_I, 0.5);
    RFNH.AWG.SetPeakOutputVoltage(DAC_Q, 0.5);
    
    
   
  
   
       FloatS1D cap(N);
   
    
    RFNH.SetupReceiver(NH_P3, RfFreq, IFFreq, -26.0);
    
    
    RFNH.DIG.StartDigitizer(FS , N,1);
    TIME.Wait(100ms);
    
    RFNH.DIG.ReadWaveform(DIG_CHAN_3, N, cap);
    
    FloatS1D spec = MATH.PowerFFT(cap);
    spec = MATH.Log(spec)*10.0;
    VSAPlotter::PLOT.BasicLine("Junk", "Test", "Junkk", spec);
    
    
   RFNH.DIG.StartDigitizer(FS/2, N/2,1, IFFreq, DIG_FREQ_IF, 0.0);
//    
     TIME.Wait(100ms);
//    
    
//    
    RFNH.DIG.ReadWaveform(DIG_CHAN_3, N, cap);
    
    
    VSAPlotter::PLOT.BasicLine("80211", "Capture", "cap", cap);
    
//    cap = MATH.ComplexFFT(cap);
//    cap[0] = 0.0;
//    cap[1] = 0.0;
//    cap = MATH.InverseComplexFFT(cap);
    
//    ZigbeeEvmData results;
//    VSA.ZIGBEE.Evm(cap, 0.0, FS, ZIGBEE_FREQ_CORR_OFF, results, true);
//    
    FloatM1D capm = cap;
    OfdmEvmData results;
    VSA.DOT11.A.Evm(capm, cplxRefm, AMP_ON_PHASE_ON, 0.0, FS/2.0,  LONG_TRAINING_ONLY,DOT11_FREE_RUN, results, true);
    


}

void A80211EvmLoop()
{
    ScpiLanConnection myinstrument;
    myinstrument.Connect("159.75.20.56", 5025);
    myinstrument.Talk("*IDN?\n");
    std::string ret;
    TIME.Wait(100ms);
    myinstrument.Listen(ret);
  
    std::cout<<ret<<std::endl;
    
    
//    myinstrument.Talk("*RST\n");
//    myinstrument.Talk("MMEM:LOAD:SET \"C:\\Users\\rfapps\\Desktop\\Dot11.setx\"\n");
//   TIME.Wait(10s);
     myinstrument.Talk(":TRACe4:DATA:TABLe:VALue? 2\n");
     myinstrument.Listen(ret);
 
   std::cout<<ret<<std::endl;
   
   
   
   
    FILE *calfile = NULL;
    std::string filename = "/u/jkondel/LCRF/DATA/EvmData_2p4GHz_Port1_15dbMaxPout.dat";
            
            calfile = fopen(filename.c_str(), "w");
            if(!calfile)
            {
                fprintf(stderr, "ERROR WRITING FILE!\n");
            }

   


    std::vector<unsigned> ports;
    std::vector<double> levels;
    
    RFNH.DIG.SetIFDcNull();
    
    ports.push_back(1);
    levels.push_back(-0.0);

    double RfFreq = 2.4GHz;
   
   for(double lvl = -30.0; lvl<20.0;lvl++)
   {
    levels.clear();
    levels.push_back(lvl);
   
        RFNH.SetSourceLevel(ports, RfFreq, levels);
   // RFNH.SetSource(NH_P1, RfFreq, 16.0, 0.0, 0.0, NH_GAIN_GAIN);
    
  
    
     RFNH.AWG.SetClockDelay(18, 0);  
     RFNH.AWG.SetCorrectionClockDelay(18, 0);

 
 
 
    UnsignedS N =  8192;
    FloatS    FS = 80MHz; //245.76MHz/2;
    FloatS    FF = FS/N;
    FloatS IFFreq = 20MHz;

    FloatS1D iwave(N), qwave(N);

    VSA.Math.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/802_11/A_G/bb_i_54Mbps.bin",  iwave);
    VSA.Math.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/802_11/A_G/bb_q_54Mbps.bin",  qwave);
    
    FloatS1D ideci(N/2), qdeci(N/2);
    FloatS1D cplxRef(N);
    
    ideci =  MATH.Decimate(iwave, 2);
    qdeci =  MATH.Decimate(qwave, 2);
    
    VSA.Math.InterleaveComplex(ideci, qdeci, cplxRef);
    FloatM1D cplxRefm = cplxRef.Slice(0, 6751);
    
    
    
//    MD_MATH.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/802_11/AC/dot11ac_mcs_9_VHT160M_160MHz_16000_I.bin", BigEndianSingle, iwave);
//    MD_MATH.GetFloatArray( "/u/jkondel/LCRF/NH_AWG/DemodExample/WAVES/802_11/AC/dot11ac_mcs_9_VHT160M_160MHz_16000_Q.bin", BigEndianSingle, qwave);
    
    //   iwave = 1.0;
   //    qwave = 1.0;

    VSA.Math.NormalizeToRss(iwave, qwave);
    
   
       // VSA.Math.QuadraturePhaseCorrection(iwave, qwave,-1.45-2.0-2.0-0.3-0.1-0.1+0.1-0.01);   //1.5 degrees according to vsa
       VSA.Math.QuadraturePhaseCorrection(iwave, qwave, 0.45-0.1-0.01+0.01+0.004);   //2.45GHz
      qwave*=MATH.Pow(FloatS(10.0), FloatS((0.071-0.01+0.00)/20.0));           //2.45GHz
   // qwave*=MATH.Pow(FloatS(10.0), FloatS((0.02+0.034-0.02)/20.0));
        VSA.Math.SkewIQ(iwave, qwave, FS, -146ps);        //for 80MHz
     //  MD_MATH.SkewIQ(iwave, qwave, FS,8ps);        //for 80MHz

    //  NHAWG.QuadraturePhaseCorrection( 0.0);

    VSA.Math.NormalizeToRss(iwave, qwave);

  

   //iwave*=0.94876;
    NHAWG.SetAwgMode(DAC_NORMAL);
    NHAWG.PlayWaveform(iwave, qwave ,FS, 0);

  
    RFNH.AWG.Connect(DAC_SRC);
   
 
    RFNH.AWG.SetPeakOutputVoltage(DAC_I, 0.5);
    RFNH.AWG.SetPeakOutputVoltage(DAC_Q, 0.5);
    
    myinstrument.Talk(":INP:ANAL:RANG:AUTO\n");
    TIME.Wait(3s);
    
    
    
     myinstrument.Talk(":TRACe4:DATA:TABLe:VALue? 2\n");
     myinstrument.Listen(ret);
 
        std::cout<<ret<<std::endl;
        
       double evm =  VSA.Math.string_to_double(ret.c_str());
       
       
       
       
       myinstrument.Talk(":TRACe2:MARKER1:BAND:POW?\n");
       myinstrument.Listen(ret);
       std::cout<<ret<<std::endl;
    
    
        printf("Power %f    EVM   %f\n", lvl, evm);
        fprintf(calfile, "%f    %f   %f\n", lvl, evm, VSA.Math.string_to_double(ret.c_str()) );
        fflush(calfile);   
   }
   

   fclose(calfile);
   
  
}



