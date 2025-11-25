#include <stdio.h>
#include <iostream>
#include <cmath>
#include <string>
#include "CSCKalosRT.h"
#include "UtilImpl.h"
// multiwave
#include "UT_MultiWave.h"
                             
using namespace multiwave;
using namespace std;
using namespace csc;
using namespace CSC::DMD;

//     zur Info :
//  Aufruf ohne   --channel=x -> AWG1
//  Aufruf mit    --channel=0 -> AWG1
//  Aufruf mit    --channel=1 -> AWG2
//  Aufruf mit    --channel=2 -> AWG3
//  Aufruf mit    --channel=3 -> AWG4
//  Aufruf mit    --channel=4 -> DIG1
//  Aufruf mit    --channel=5 -> DIG2
//  Aufruf mit    --channel=6 -> DIG3
//  Aufruf mit    --channel=7 -> DIG4
//                


#include "UT_CSimpleDiagDatalog.h"

extern UTDatalog * stdfDatalog;




///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////   HfSineLoopbackTest    //////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


bool HfSineloopbackTest::test()   // test 210
{
   
   double ddsFreq, awgFreq,acpFreq;
   long divider;
   long awgCh,acpCh,allCh;
//   double mgtFreq;
   char saveName[100];
   double SNR,SDR,SNDR,magFund,dcOffset;
   DspWaveform *acpDspWave;

   // debug log on
   
   enableMWLog(false);
  awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
  acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
  allCh = awgCh | acpCh ;
        
  
   //------------------------------------------------------------------------------------
   //--------------------------------- AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------  

   long bin = 5;
   awgFreq = 1E6/ (double)bin * 1024.0;
   divider=(long)( 3.75E9 / awgFreq);
   ddsFreq  = awgFreq * divider / 10.0;

//   awgFreq =200E6;

//   inst()->dds()->setRefFrequency(awgCh, CLOCK_1, ddsFreq);
//   inst()->clock()->setClockDivider(awgCh,CLOCK_1,divider);
//   inst()->clock()->setClockEnable(awgCh,true);
//   inst()->awg()->setAwgHfClock(awgCh,true);

   setClk( awgCh ,HIGH_FREQUENCY ,  awgFreq, CLOCK_1 ,true);


   // wave setup
   CSCMultiWaveSineWave sinWave("sin_wave");
   sinWave.setPath(HIGH_FREQUENCY);	// set Path
   sinWave.setPhaseOffset( 0  );			// set Pahse Offset (setOffset is obsolete)
   sinWave.setIncrement(bin);					// set Increment
   sinWave.setLoop(LOOP_FOREVER);	// loop forever
   sinWave.setAmplitude( 1.6 V);				// set Amplitude

   inst()->mux()->connect(awgCh,SIGNAL_PATH_HF, MUX_DIFFERENTIAL);
   inst()->setAwgHfFilter(awgCh, F_1P2_MHZ); // BYPASS F_1P2_MHZ F_12_MHZ F_50_MHZ




   //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup          -----------------------------
   //------------------------------------------------------------------------------------

   bin=137;
   acpFreq = 1E6/ (double)bin * 1024.0 * 16.0;
   acpFreq =awgFreq/2.0;

   setClk( acpCh ,HIGH_FREQUENCY ,  acpFreq, CLOCK_2 ,true);

   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(HIGH_FREQUENCY);  	          // set Path
   acpWave.setLength(1024*16);
   acpWave.setIncrement(1);	                         // 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);


   inst()->mux()->connect(acpCh,SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
   inst()->setAcpHfLowPassFilter(acpCh, F_50_MHZ); // F_1P2_MHZ F_12_MHZ F_50_MHZ BYPASS
   inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
   inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
   inst()->setAcpHfInputTermination(acpCh, DIFFERENTIAL );


//   inst()->mux()->connect(acpCh,SIGNAL_PATH_HF,MUX_LOOP_BACK);
//   inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
//   inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
//   inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );           //DIFFERENTIAL   SINGLE_END


 //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup  1V -> 1 V V -----------------------------
   //------------------------------------------------------------------------------------
   inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_500);
   inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_500);

   inst()->setAwgHfRange(awgCh,1 V );
   inst()->setAcpHfRange(acpCh, 1 V, DIFFERENTIAL);

   sinWave.setAmplitude( 0.9 V);				// set Amplitude
   inst()->armAwg(awgCh,&sinWave);
   inst()->startAwg(awgCh);

   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;
   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 1V ACP 1V diff HIZ fund "," V",3, 2.0 V  , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 1V ACP 1V diff HIZ offs ","mV",3,  0 mV , dcOffset,100,100,20 mV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 1V ACP 1V diff HIZ SNR  ","dB",3, 65 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 1V ACP 1V diff HIZ SDR  ","dB",3, 72 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 1V ACP 1V diff HIZ SNDR ","dB",3, 64 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   sprintf(saveName,"HF_lb_1MHz_1V_1V_diffHIZ_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->setName(saveName);
   sprintf(saveName,"./HF_lb_1MHz_1V_1V_diffHIZ_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   LOOP_END

 //  inst()->awg()->stopAwg( awgCh);


#if FALSE


  //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup  1V -> 0.5 V -----------------------------
   //------------------------------------------------------------------------------------

   inst()->setAwgHfRange(awgCh,1 V );
   inst()->setAcpHfRange(acpCh, 0.5 V, DIFFERENTIAL);

   sinWave.setAmplitude( 1 V);				// set Amplitude
   inst()->armAwg(awgCh,&sinWave);
   inst()->startAwg(awgCh);

   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;
   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 1V ACP 0V5 diff 50R fund "," V",3, 1.0 V  , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 1V ACP 0V5 diff 50R offs ","mV",3,  0 mV , dcOffset,100,100,20 mV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 1V ACP 0V5 diff 50R SNR  ","dB",3, 65 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 1V ACP 0V5 diff 50R SDR  ","dB",3, 72 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 1V ACP 0V5 diff 50R SNDR ","dB",3, 64 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   sprintf(saveName,"HF_lb_1MHz_1V_0V5_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->setName(saveName);
   sprintf(saveName,"./HF_lb_1MHz_1V_0V5_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   LOOP_END

 //  inst()->awg()->stopAwg( awgCh);


    //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup  2V -> 1 V -----------------------------
   //------------------------------------------------------------------------------------

   inst()->setAwgHfRange(awgCh,2 V );
   inst()->setAcpHfRange(acpCh, 1 V, DIFFERENTIAL);

   sinWave.setAmplitude( 2 V);				// set Amplitude
   inst()->armAwg(awgCh,&sinWave);
   inst()->startAwg(awgCh);

   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;
   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 2V ACP 1V diff 50R fund "," V",3, 2.0 V  , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 2V ACP 1V diff 50R offs ","mV",3,  0 mV , dcOffset,100,100,20 mV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 2V ACP 1V diff 50R SNR  ","dB",3, 65 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 2V ACP 1V diff 50R SDR  ","dB",3, 72 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 2V ACP 1V diff 50R SNDR ","dB",3, 64 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   sprintf(saveName,"HF_lb_1MHz_2V_1V_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->setName(saveName);
   sprintf(saveName,"./HF_lb_1MHz_2V_1V_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   LOOP_END

 //  inst()->awg()->stopAwg( awgCh);

    //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup  3V -> 3 V 50R -----------------------------
   //------------------------------------------------------------------------------------
   inst()->setAwgHfRange(awgCh,3 V );
   inst()->setAcpHfRange(acpCh, 3 V, DIFFERENTIAL);

   sinWave.setAmplitude( 3.3 V);				// set Amplitude
   inst()->armAwg(awgCh,&sinWave);
   inst()->startAwg(awgCh);

   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;
   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 diff 50R fund "," V",3, 3.3 V , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 diff 50R offs ","mV",3,  0 mV , dcOffset,100,100,20 mV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 diff 50R SNR  ","dB",3, 65 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 diff 50R SDR  ","dB",3, 72 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 diff 50R SNDR ","dB",3, 64 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   sprintf(saveName,"HF_lb_1MHz_2V_1V_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->setName(saveName);
   sprintf(saveName,"./HF_lb_1MHz_2V_1V_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   LOOP_END

 //  inst()->awg()->stopAwg( awgCh);


   //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup  3V -> 3 V  HIZ -----------------------------
   //------------------------------------------------------------------------------------

   inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_500);
   inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_500);
   inst()->setAcpHfInputTermination(acpCh, DIFFERENTIAL );
   inst()->setAwgHfRange(awgCh,3 V );
   inst()->setAcpHfRange(acpCh, 3 V, DIFFERENTIAL);

   sinWave.setAmplitude( 3.3 V);				// set Amplitude
   inst()->armAwg(awgCh,&sinWave);
   inst()->startAwg(awgCh);

   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;
   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 diff HIZ fund "," V",3, 6.6 V  , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 diff HIZ offs ","mV",3,  0 mV , dcOffset,100,100,20 mV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 diff HIZ SNR  ","dB",3, 65 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 diff HIZ SDR  ","dB",3, 72 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 diff HIZ SNDR ","dB",3, 64 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   sprintf(saveName,"HF_lb_1MHz_2V_1V_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->setName(saveName);
   sprintf(saveName,"./HF_lb_1MHz_2V_1V_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   LOOP_END





   //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup  3V -> 3 V HIZ single -----------------------------
   //------------------------------------------------------------------------------------

   inst()->mux()->connect(awgCh,SIGNAL_PATH_HF,MUX_SINGLE_P);
   inst()->mux()->connect(acpCh,SIGNAL_PATH_HF,MUX_SINGLE_P);

   inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
   inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_500);
   inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );
   inst()->setAwgHfRange(awgCh,3 V );
   inst()->setAcpHfRange(acpCh, 3 V, SINGLE_ENDED);

   sinWave.setAmplitude( 3.3 V);				// set Amplitude
   inst()->armAwg(awgCh,&sinWave);
   inst()->startAwg(awgCh);

   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;
   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 sing HIZ fund "," V",3, 3.3 V  , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 sing HIZ offs ","mV",3,  0 mV , dcOffset,100,100,20 mV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 sing HIZ SNR  ","dB",3, 65 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 sing HIZ SDR  ","dB",3, 72 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 sing HIZ SNDR ","dB",3, 64 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   sprintf(saveName,"HF_lb_1MHz_2V_1V_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->setName(saveName);
   sprintf(saveName,"./HF_lb_1MHz_2V_1V_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   LOOP_END






   //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup  3V -> 3 V 50R single -----------------------------
   //------------------------------------------------------------------------------------


   inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
   inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
   inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );
   inst()->setAwgHfRange(awgCh,3 V );
   inst()->setAcpHfRange(acpCh, 3 V, SINGLE_ENDED);

   sinWave.setAmplitude( 3.3 V);				// set Amplitude
   inst()->armAwg(awgCh,&sinWave);
   inst()->startAwg(awgCh);

   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;
   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 sing 50R fund "," V",3, 1.4 V  , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 sing 50R offs ","mV",3,  0 mV , dcOffset,100,100,20 mV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 sing 50R SNR  ","dB",3, 63 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 sing 50R SDR  ","dB",3, 72 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 3V3 ACP 3V3 sing 50R SNDR ","dB",3, 62 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   sprintf(saveName,"HF_lb_1MHz_2V_1V_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->setName(saveName);
   sprintf(saveName,"./HF_lb_1MHz_2V_1V_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   LOOP_END



   //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup  2V -> 1 V 50R single -----------------------------
   //------------------------------------------------------------------------------------


   inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
   inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
   inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );
   inst()->setAwgHfRange(awgCh,2 V );
   inst()->setAcpHfRange(acpCh, 1 V, SINGLE_ENDED);

   sinWave.setAmplitude( 2 V);				// set Amplitude
   inst()->armAwg(awgCh,&sinWave);
   inst()->startAwg(awgCh);

   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;
   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 2V ACP 1V sing 50R fund "," V",3, 1.0 V  , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 2V ACP 1V sing 50R offs ","mV",3,  0 mV , dcOffset,100,100,20 mV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 2V ACP 1V sing 50R SNR  ","dB",3, 65 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 2V ACP 1V sing 50R SDR  ","dB",3, 72 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 1MHz loop", hdr,"AWG 2V ACP 1V sing 50R SNDR ","dB",3, 64 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   sprintf(saveName,"HF_lb_1MHz_2V_1V_sing50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->setName(saveName);
   sprintf(saveName,"./HF_lb_1MHz_2V_1V_sing50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   LOOP_END


////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//		change frequ setting to 10 MHz
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    inst()->awg()->stopAwg( awgCh);
    sinWave.setIncrement(50);
					// set Increment
    inst()->mux()->connect(awgCh,SIGNAL_PATH_HF, MUX_DIFFERENTIAL);
    inst()->setAwgHfFilter(awgCh, F_12_MHZ); // BYPASS F_1P2_MHZ F_12_MHZ F_50_MHZ

   inst()->mux()->connect(acpCh,SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
   inst()->setAcpHfLowPassFilter(acpCh, F_50_MHZ); // F_1P2_MHZ F_12_MHZ F_50_MHZ BYPASS
   inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
   inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
   inst()->setAcpHfInputTermination(acpCh, DIFFERENTIAL );


  //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup  1V -> 0.5 V -----------------------------
   //------------------------------------------------------------------------------------

   inst()->setAwgHfRange(awgCh,1 V );
   inst()->setAcpHfRange(acpCh, 0.5 V, DIFFERENTIAL);

   sinWave.setAmplitude( 1 V);				// set Amplitude
   inst()->armAwg(awgCh,&sinWave);
   inst()->startAwg(awgCh);

   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;
   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"HF 10MHz loop", hdr,"AWG 1V ACP 0V5 diff 50R fund "," V",3, 1.0 V  , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 10MHz loop", hdr,"AWG 1V ACP 0V5 diff 50R offs ","mV",3,  0 mV , dcOffset,100,100,20 mV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 10MHz loop", hdr,"AWG 1V ACP 0V5 diff 50R SNR  ","dB",3, 63 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 10MHz loop", hdr,"AWG 1V ACP 0V5 diff 50R SDR  ","dB",3, 72 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 10MHz loop", hdr,"AWG 1V ACP 0V5 diff 50R SNDR ","dB",3, 63 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   sprintf(saveName,"HF_lb_10MHz_1V_0V5_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->setName(saveName);
   sprintf(saveName,"./HF_lb_10MHz_1V_0V5_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   LOOP_END


////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//		change frequ setting to 200 kHz
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    inst()->awg()->stopAwg( awgCh);
    sinWave.setIncrement(1);
					// set Increment
    inst()->mux()->connect(awgCh,SIGNAL_PATH_HF, MUX_DIFFERENTIAL);
    inst()->setAwgHfFilter(awgCh, F_1P2_MHZ); // BYPASS F_1P2_MHZ F_12_MHZ F_50_MHZ

   inst()->mux()->connect(acpCh,SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
   inst()->setAcpHfLowPassFilter(acpCh, F_12_MHZ); // F_1P2_MHZ F_12_MHZ F_50_MHZ BYPASS
   inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
   inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
   inst()->setAcpHfInputTermination(acpCh, DIFFERENTIAL );


   //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup  2V -> 1 V -----------------------------
   //------------------------------------------------------------------------------------

   inst()->setAwgHfRange(awgCh,2 V );
   inst()->setAcpHfRange(acpCh, 1 V, DIFFERENTIAL);

   sinWave.setAmplitude( 2 V);				// set Amplitude
   inst()->armAwg(awgCh,&sinWave);
   inst()->startAwg(awgCh);

   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;
   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"HF 200kHz loop", hdr,"AWG 2V ACP 1V diff 50R fund "," V",3, 2 V  , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 200kHz loop", hdr,"AWG 2V ACP 1V diff 50R offs ","mV",3,  0 mV , dcOffset,100,100,20 mV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 200kHz loop", hdr,"AWG 2V ACP 1V diff 50R SNR  ","dB",3, 64 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 200kHz loop", hdr,"AWG 2V ACP 1V diff 50R SDR  ","dB",3, 72 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF 200kHz loop", hdr,"AWG 2V ACP 1V diff 50R SNDR ","dB",3, 63 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   sprintf(saveName,"HF_lb_200kHz_2V_1V_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->setName(saveName);
   sprintf(saveName,"./HF_lb_200kHz_2V_1V_diff50R_CH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   LOOP_END

#endif

   //------------------------------------------------------------------------------------
   //--------------------------------- reset -----------------------------
   //------------------------------------------------------------------------------------


   inst()->awg()->stopAwg( awgCh);

   inst()->mux()->connect(awgCh,SIGNAL_PATH_HF, MUX_DISCONNECT);
    inst()->mux()->connect(acpCh,SIGNAL_PATH_HF,MUX_DISCONNECT);

   return( result());

}




///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////   LfSineLoopbackTest    //////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////






bool LfSineloopbackTest::test()  	// test 220
{

   double freq;
//   long  increment;
   char str[200];
   long awgCh,acpCh,allCh;
   double amplitude;
//   double fs;
   double fsAdc,fData;
   long bin,N;
   string wname;
//   double defaultFrequ,mgtFreq;


//   CSCRunStatus status1,status2,status3;

  awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
  acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
  allCh = awgCh | acpCh ;


   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------


   freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq
   setClk( awgCh ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);


   double range;
   range = 10.0;
   inst()->awg()->setAwgLfFilter(awgCh, F_1P4_KHZ); // F_1P4_KHZ F_5_KHZ F_10_KHZ F_25_KHZ F_110_KHZ BYPASS
   inst()->awg()->setAwgLfRange(awgCh,range);  // 10 V for optimum THD,

   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DIFFERENTIAL);
//   inst()->mux()->connect(awgCh  , LOW_FREQUENCY , KELVIN_P);

   amplitude = 7.5 V;
   CSCMultiWaveSineWave sinWave("sin_wave");
   sinWave.setPath(LOW_FREQUENCY);	// set Path
   sinWave.setPhaseOffset( M_PI / 2.0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setPhaseOffset(0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setIncrement(2);					// set Increment
   sinWave.setLoop(LOOP_FOREVER);	// loop forever
   sinWave.setAmplitude(amplitude);				// set Amplitude

   inst()->armAwg(awgCh,&sinWave);
  CSCUtilImpl::DMD_wait ( 50 ms );

   inst()->awg()->startAwg( awgCh );
   CSCUtilImpl::DMD_wait ( 10 ms );

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup ----------------------------------------
   //------------------------------------------------------------------------------------
   N=4096;

   fsAdc=20E6 ;   // max ADC clock frequency
   fData= fsAdc / 256.0; // osr = DIV64
   bin = ( long)(  ( 1E3 / ( fData /  (double)N  )) +1.0);
   if( bin |1 ) bin +=1;
   fData = 1E3 / ( double)bin *  (double)N;
   freq = fData * 256.0;

   setClk( acpCh ,LOW_FREQUENCY ,  freq, CLOCK_2 ,true);   // *2.0 weil clock divider auf ADC deactiviert !!!



   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(LOW_FREQUENCY);  	 // set Path
   acpWave.setLength(  N );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);

   inst()->mux()->connect(acpCh,SIGNAL_PATH_LF,MUX_DIFFERENTIAL);
   inst()->setAcpLfLowPassFilter(acpCh, F_25_KHZ); // NOTCH F_25_KHZ F_100_KHZ F_250_KHZ BYPASS
   inst()->setAcpLfRange(acpCh, 10 V, DIFFERENTIAL);
   inst()->setAcpLfOSRMode(acpCh, 256,  FULLY_FILTERED );
   CSCUtilImpl::DMD_wait ( 10 ms );

   inst()->armAcp(acpCh,&acpWave);
   CSCUtilImpl::DMD_wait ( 50 ms );

   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 10 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);


//   char saveName[100];
   double SNR,SDR,SNDR,magFund,dcOffset;
   hdr  =0;


   ACP_LOOP(acpCh)
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   sprintf(str,"LF_loopCaptureCH%d",(int) mw_chIdx+1   );
   acpDspWave->setName(str);

   sprintf(str,"./LF_loopCaptureCH%d%s",(int)( mw_chIdx+1),".awav" );
   acpDspWave->writeAwavFile(str);


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz mag fund  "," V",4,   15 V , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz DC offs   ","mV",3,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz SNR       ","dB",3, 95 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz SDR       ","dB",3, 90 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz SNDR      ","dB",3, 88 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   LOOP_END
 //  inst()->awg()->stopAwg( awgCh);


   if( !result())
   {
      cout << " Scheisse !! fail "<<endl;


   }




#if FALSE

      //------------------------------------------------------------------------------------
      //----------------------------------  NOTCH test ------------------------------------------
      //------------------------------------------------------------------------------------


   inst()->setAcpLfLowPassFilter(acpCh, NOTCH); // NOTCH F_25_KHZ F_100_KHZ F_250_KHZ BYPASS

   inst()->armAcp(acpCh,&acpWave);
  CSCUtilImpl::DMD_wait ( 5 ms );
   inst()->startAcp( acpCh);
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);


   DspWaveform *wf_td, *wf_fd_p, *wf_fd_cr,*wf_fd_p2;
   string wfname;
   wfname = "LHF_Notch";
   wf_fd_p  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, true);	    //create polar wf
   wf_fd_p2  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, true);	    //create polar wf

   wf_fd_cr = new DspWaveform(N/2+1, DspWaveform::wftCRect, wfname, true);     //create complex rectangular wf
   wf_td    = new DspWaveform(N, DspWaveform::wftRRect, wfname, false);	    //create time domain real wf



   ACP_LOOP(acpCh)
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   sprintf(str,"LF_loopCaptureNotchCH%d",(int) mw_chIdx+1   );
   acpDspWave->setName(str);

   sprintf(str,"./LF_loopCaptureNotchCH%d%s",(int)( mw_chIdx+1),".awav" );
   acpDspWave->writeAwavFile(str);


   acpDspWave->div(19.1818, &wf_td);
   wf_td->fft(&wf_fd_cr);
   wf_fd_cr->crect2polar(&wf_fd_p);
   wf_fd_p->setData(54, DspWaveform::wfcMag, 8.0);	//clear signal in polar wf
   wf_fd_p->writeAwavFile("./polar.awav");
   wf_fd_p->polar2crect(&wf_fd_cr);
   wf_fd_cr->ifft(false, &acpDspWave);	                       //IFFT to get sine wave
   acpDspWave->writeAwavFile("./newNotch.awav");



   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz NOTCH mag fund  "," V",4,   15 V , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz NOTCH DC offs   ","mV",3,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz NOTCH SNR       ","dB",3, 95 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz NOTCH SDR       ","dB",3, 90 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz NOTCH SNDR      ","dB",3, 88 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   LOOP_END
   
   
   #endif
   
   inst()->awg()->stopAwg( awgCh);












     //------------------------------------------------------------------------------------
      //----------------------------------  reset ------------------------------------------
      //------------------------------------------------------------------------------------


   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->mux()->connect(acpCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   
   
  setClk( awgCh ,LOW_FREQUENCY ,  100E6, CLOCK_1 ,false);
  setClk( acpCh ,LOW_FREQUENCY ,  100E6, CLOCK_1 ,false);

   
//   inst()->acp()->setAcpLfClock(acpCh ,false);
//   inst()->awg()->setAwgLfClock(awgCh,false);
//   inst()->acp()->clock()->setClockEnable(acpCh,false);
//   inst()->acp()->clock()->setClockEnable(awgCh,false);

       return( result());

}

#if false
class loopLfSineloopbackTest : public MultiWaveTest
{
public:
   loopLfSineloopbackTest() : MultiWaveTest(2200, "loop LF AWG/ACP sine endless") {};


   virtual bool test();
};

//static loopLfSineloopbackTest loopLfSineloopbackTest;



bool loopLfSineloopbackTest::test()
{

    long n=1;
    long failCnt = 0;
    dispPassRes = false;
    bool pass=true;


    while( pass)
    {
        cout << " LF sine Test run :"<< n ;
        pass=LfSineloopbackTest.run(sig());
	if (!pass )
	     failCnt++;
	     cout <<"\tFails : "<<failCnt << endl;
//	HfSineloopbackTest.run(sig());
	n++;
    }

}

#endif



///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////   HfArbloopbackTest    //////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class HfArbloopbackTest : public MultiWaveTest
{
public:
   HfArbloopbackTest() : MultiWaveTest(230, "HF AWG/ACP arb") {};

       

   virtual bool test();
};

static HfArbloopbackTest HfArbloopbackTest;

bool HfArbloopbackTest::test()
{
   
   double freq;
//   long divider, increment,n;
   long awgCh,acpCh,allCh;
//   double mgtFreq;

   // debug log on
   
   enableMWLog(false);
  awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
  acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
  allCh = awgCh | acpCh ;
        
  
   
   //------------------------------------------------------------------------------------
   //--------------------------------- wave setup ----------------------------------------
   //------------------------------------------------------------------------------------  
          
   // create wave
   long N=1024*1;

   DspWaveform *wf_td, *wf_fd_p, *wf_fd_cr;
//   CSCAWGWaveformId wfid;
   string wfname;
   wfname = "HF_AWG_arbSignal";
   wf_fd_p  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, true);	    //create polar wf
   wf_fd_cr = new DspWaveform(N/2+1, DspWaveform::wftCRect, wfname, true);     //create complex rectangular wf
   wf_td    = new DspWaveform(N, DspWaveform::wftRRect, wfname, false);	    //create time domain real wf

   wf_fd_p->setData(5, DspWaveform::wfcMag, 1.0);	//set signal in polar wf
   wf_fd_p->polar2crect(&wf_fd_cr);                       //convert to crect
   wf_fd_cr->ifft(false, &wf_td);	                       //IFFT to get sine wave
   wf_td->writeAwavFile((string) "./"+wfname+".awav");

   delete wf_fd_p;
   delete wf_fd_cr;

//    for( n=0;n<1024;n++)
//  {
//    wf_td->setData(n, DspWaveform::wfcValue, (double)(n-512) );
//  }


   //------------------------------------------------------------------------------------      
   //--------------------------------- AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------  

   long bin = 5;
   freq = 1E6/ (double)bin * 1024.0; 

   setClk( awgCh ,HIGH_FREQUENCY ,  freq, CLOCK_1 ,true);


    CSCMultiWaveArbitraryWave  awgArbWave("awg_wave");
    awgArbWave.setDspWaveform(wf_td);
    awgArbWave.setPath( HIGH_FREQUENCY);  	 // set Path
    awgArbWave.setIncrement(1);	// 0 is 1 word
    awgArbWave.setLoop( LOOP_FOREVER);	// loop forever
    awgArbWave.setAmplitude( 2 V);				// set Amplitude
    inst()->awg()->memory()->loadWaveform(awgCh,&awgArbWave);
   
   
   inst()->setAwgHfFilter(awgCh, BYPASS); // BYPASS F_1P2_MHZ F_12_MHZ F_50_MHZ
   inst()->setAwgHfRange(awgCh,2 V );
   inst()->mux()->connect(awgCh,SIGNAL_PATH_HF,MUX_DIFFERENTIAL);

   inst()->armAwg(awgCh,&awgArbWave);
   inst()->startAwg(awgCh);

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup  2V -> 1 V -----------------------------
   //------------------------------------------------------------------------------------         
  
   bin=41;
   freq = 1E6/ (double)bin * 1024.0 * 4.0; 

   setClk( acpCh ,HIGH_FREQUENCY ,  freq, CLOCK_2 ,true);

   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave"); 
   acpWave.setPath(HIGH_FREQUENCY);  	          // set Path
   acpWave.setLength(1024*4);
   acpWave.setIncrement(1);	                         // 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);

   // connect mux
   
   inst()->mux()->connect(acpCh,SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
   inst()->setAcpHfLowPassFilter(acpCh, F_50_MHZ); // F_1P2_MHZ F_12_MHZ F_50_MHZ BYPASS
   inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );           //DIFFERENTIAL   SINGLE_END
   inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
   inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
   inst()->setAcpHfRange(acpCh, 1 V, DIFFERENTIAL);
   
   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW 
   

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );  
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   char saveName[100];
   double SNR,SDR,SNDR,magFund,dcOffset;
   hdr  =0;
//   sprintf(resStr,"AWG/ACP R %5.2fV ",r);

   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();
     
   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"HF AWG->ACP arb", hdr,"1MHz mag fund  "," V",3,  2.0 V  , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP arb", hdr,"1MHz DC offs   ","mV",3,  0 mV , dcOffset,100,100,20 mV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP arb", hdr,"1MHz SNR       ","dB",3, 67 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP arb", hdr,"1MHz SDR       ","dB",3, 75 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP arb", hdr,"1MHz SNDR      ","dB",3, 67 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());



   sprintf(saveName,"./HF_ACP_arbSignal%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);
   LOOP_END
   
//   mw_chIdx<4;mw_chIdx++) { if( sig() & ( 1<<(mw_chIdx*2+1))) { loopSignal


   //------------------------------------------------------------------------------------      
   //--------------------------------- ACG setup  V -> 1 V -----------------------------
   //------------------------------------------------------------------------------------         

            
      //------------------------------------------------------------------------------------
      //----------------------------------  reset ------------------------------------------
      //------------------------------------------------------------------------------------

      inst()->awg()->stopAwg( awgCh);
      inst()->mux()->connect(awgCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);
       inst()->mux()->connect(acpCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);        
       setClk( allCh ,HIGH_FREQUENCY ,  freq, CLOCK_2 ,false);
       return( result());

}	
         
      
  
  
  
  
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class LfArbLoopbackTest : public MultiWaveTest
{
public:
   LfArbLoopbackTest() : MultiWaveTest(240, "LF AWG/ACP arb") {};
   virtual bool test();
};

static LfArbLoopbackTest LfArbLoopbackTest;



bool LfArbLoopbackTest::test()
{
   double freq;
//   long divider, increment;
   long awgCh,acpCh;
//   double fs; 
//   double fsAdc,fData;
//   long bin,n;
   string wname;
//   double defaultFrequ,mgtFreq;
   char str[200];
   long allCh;

   calVal=0;

  awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
  acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
  allCh = awgCh | acpCh ;

   
   //------------------------------------------------------------------------------------
   //--------------------------------- wave setup ----------------------------------------
   //------------------------------------------------------------------------------------  
          
   // create wave
   long N=1024;
   
   DspWaveform *wf_td, *wf_fd_p, *wf_fd_cr;
//   CSCAWGWaveformId wfid;
   string wfname;
   wfname = "LF_AWG_mTone";
   wf_fd_p  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, true);	    //create polar wf
   wf_fd_cr = new DspWaveform(N/2+1, DspWaveform::wftCRect, wfname, true);     //create complex rectangular wf
   wf_td    = new DspWaveform(N, DspWaveform::wftRRect, wfname, false);	    //create time domain real wf

   wf_fd_p->setData(2, DspWaveform::wfcMag, 1.0);	//set signal in polar wf
   wf_fd_p->polar2crect(&wf_fd_cr);                       //convert to crect
   wf_fd_cr->ifft(false, &wf_td);	                       //IFFT to get sine wave
   wf_td->writeAwavFile((string) "./"+wfname+".awav");



   delete wf_fd_p;
   delete wf_fd_cr;

//  for( n=0;n<1024;n++)
//  {
//    wf_td->setData(n, DspWaveform::wfcValue, (double)(n-512) );
//  }



   //------------------------------------------------------------------------------------      
   //--------------------------------- AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------

    freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq
 //   setClk( awgCh ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);
   setClk( awgCh ,LOW_FREQUENCY ,  freq, CLOCK_2 ,true);



    inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DIFFERENTIAL);
 
    inst()->awg()->setAwgLfFilter(awgCh, F_1P4_KHZ);
    inst()->awg()->setAwgLfRange(awgCh,10 V );  // 10 V for optimum THD,

    CSCMultiWaveArbitraryWave  awgWave("awg_wave");
    awgWave.setDspWaveform(wf_td);
    awgWave.setPath( LOW_FREQUENCY);  	 // set Path
    awgWave.setIncrement(1);	// 0 is 1 word
    awgWave.setLoop( LOOP_FOREVER);	// loop forever
    awgWave.setAmplitude( 9.5 V);				// set Amplitude
    inst()->awg()->memory()->loadWaveform(awgCh,&awgWave);


    inst()->armAwg(awgCh,&awgWave);
    inst()->awg()->startAwg( awgCh );


     
   //------------------------------------------------------------------------------------      
   //--------------------------------- ACP setup ----------------------------------------
   //------------------------------------------------------------------------------------         
  
   freq = 1E3 /19.0 * 4096 * 64.0;   // 1 kHz , bin 19 , 4096 points , OSR=64
//   setClk( acpCh ,LOW_FREQUENCY ,  freq, CLOCK_2 ,true);
   setClk( acpCh ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(LOW_FREQUENCY);  	 // set Path
   acpWave.setLength(  4096 );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);

   inst()->mux()->connect(acpCh,SIGNAL_PATH_LF,MUX_DIFFERENTIAL);
   inst()->setAcpLfLowPassFilter(acpCh, F_25_KHZ); // NOTCH F_25_KHZ F_100_KHZ F_250_KHZ BYPASS
   inst()->setAcpLfRange(acpCh, 10 V, DIFFERENTIAL);
   inst()->setAcpLfOSRMode(acpCh, 64,  FULLY_FILTERED );

   inst()->armAcp(acpCh,&acpWave);
   CSCUtilImpl::DMD_wait ( 10 ms );
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 10 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);


//   char saveName[100];
   double SNR,SDR,SNDR,magFund,dcOffset;
   hdr  =0;


   ACP_LOOP(acpCh)
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   sprintf(str,"LF_ARBloop_ACP_CH%d", (int)mw_chIdx+1   );
   acpDspWave->setName(str);

   sprintf(str,"./LF_ARBloop_ACP_CH%d%s",(int)( mw_chIdx+1),".awav" );
   acpDspWave->writeAwavFile(str);

   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"LF AWG->ACP arb", hdr,"1kHz mag fund  ","  V",4, 19.2 V , magFund ,100,100,      0, 10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP arb", hdr,"1kHz DC offs   "," mV",3,   0 mV , dcOffset,100,100,  50 mV,  0,0,0,0,hdr2,calVal,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP arb", hdr,"1kHz SNR       ","dBc",3,  72 dBc, SNR     ,100,  0,100 dBc,  0,0,0,0,hdr2,calVal,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP arb", hdr,"1kHz SDR       ","dBc",3,  80 dBc, SDR     ,100,  0,100 dBc,  0,0,0,0,hdr2,calVal,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP arb", hdr,"1kHz SNDR      ","dBc",3,  70 dBc, SNDR    ,100,  0,100 dBc,  0,0,0,0,hdr2,calVal,module(),slot());

   LOOP_END

      //------------------------------------------------------------------------------------
      //----------------------------------  reset ------------------------------------------
      //------------------------------------------------------------------------------------

   inst()->awg()->stopAwg( awgCh); 
   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->mux()->connect(acpCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->acp()->setAcpLfClock(acpCh ,false);
   inst()->awg()->setAwgLfClock(awgCh,false);
   inst()->acp()->clock()->setClockEnable(acpCh,false);
   inst()->acp()->clock()->setClockEnable(awgCh,false);
       return( result());


}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////   LfSineLoopbackTest    //////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class LfRampLoopbackTest1 : public MultiWaveTest
{
public:
   LfRampLoopbackTest1() : MultiWaveTest(260, "LF AWG/ACP ramp") {};


   virtual bool test();
};

static LfRampLoopbackTest1 LfRampLoopbackTest1;



bool LfRampLoopbackTest1::test()
{

   double freq;
   char str[200];
   long awgCh,acpCh,allCh;
   string wname;
   double min,max,pos,neg,off;
   double loopCnt;
   CSCMultiWaveRampWave::rampDirection_t rampDir;



  awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
  acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
  allCh = awgCh | acpCh ;


   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------

   freq = 100E3*32 ; 				// 100 KHz update rate
   setClk( awgCh ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

   

   CSCMultiWaveRampWave rampWave("ramp_wave");

   rampDir  =  CSCMultiWaveRampWave::DIRECTION_POSITIVE;
   rampDir  =  CSCMultiWaveRampWave::DIRECTION_NEGATIVE;
   loopCnt = LOOP_FOREVER;
   min = -2;
   max=9;
   pos= 10 mV;
   neg=20 mV;
   off=0;

   rampWave.setPath(LOW_FREQUENCY);  	 // set Path
   rampWave.setMin(min);
   rampWave.setMax( max);
   rampWave.setStartDirection( rampDir );
   rampWave.setSlewRatePositive( pos);
   rampWave.setSlewRateNegative( neg);
   rampWave.setStartOffset(off );
   rampWave.setLoop(loopCnt);


   double range;
   range = 5.0;
   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DIFFERENTIAL);
   inst()->awg()->setAwgLfFilter(awgCh, F_5_KHZ); // F_1P4_KHZ F_5_KHZ F_10_KHZ F_25_KHZ F_110_KHZ BYPASS
   inst()->awg()->setAwgLfRange(awgCh,range );  // 10 V for optimum THD,

   inst()->armAwg(awgCh,&rampWave);
   inst()->awg()->startAwg( awgCh );

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup ----------------------------------------
   //------------------------------------------------------------------------------------


  setClk( acpCh ,LOW_FREQUENCY ,  freq*4, CLOCK_2 ,true);



   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(LOW_FREQUENCY);  	 // set Path
   acpWave.setLength(0x40000); // 1 << 18
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);

   inst()->mux()->connect(acpCh,SIGNAL_PATH_LF,MUX_DIFFERENTIAL);
   inst()->setAcpLfLowPassFilter(acpCh, F_25_KHZ); // NOTCH F_25_KHZ F_100_KHZ F_250_KHZ BYPASS
   inst()->setAcpLfRange(acpCh, 5 V, DIFFERENTIAL);
   inst()->setAcpLfOSRMode(acpCh, 32*4,  FULLY_FILTERED );

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 10 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;
  ACP_LOOP(acpCh)
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(str,"LF_loopRAMP_ACP_CH%d", (int)mw_chIdx+1   );
   acpDspWave->setName(str);
   sprintf(str,"./LF_loopRAMP_ACP_CH%d%s",(int)( mw_chIdx+1),".awav" );
   acpDspWave->writeAwavFile(str);

   double minVal,maxVal;
   int	minLoc,maxLoc;

   //acpDspWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, int* maxLoc

    acpDspWave->minMaxMeas( DspWaveform::wfcValue, &minVal, &maxVal,&minLoc, &maxLoc);

//   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
//   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz mag fund  "," V",4,   9 V , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
//   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz DC offs   ","mV",3,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,hdr2,0,module(),slot());
//   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz SNR       ","dB",3, 72 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
//   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz SDR       ","dB",3, 80 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

     displayDcData(mw_chIdx*2,"LF AWG->ACP ranp", hdr,"max val      ","  V",4, max ,pos*2    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
     displayDcData(mw_chIdx*2,"LF AWG->ACP ranp", hdr,"max pos      ","idx",0,   0 ,maxLoc   ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
     displayDcData(mw_chIdx*2,"LF AWG->ACP ranp", hdr,"min val      ","  V",4, min ,neg*2    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
     displayDcData(mw_chIdx*2,"LF AWG->ACP ranp", hdr,"min pos      ","idx",0,   0 ,minLoc   ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   LOOP_END

      //------------------------------------------------------------------------------------
      //----------------------------------  reset ------------------------------------------
      //------------------------------------------------------------------------------------

   inst()->awg()->stopAwg( awgCh); 
   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->mux()->connect(acpCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->acp()->setAcpLfClock(acpCh ,false);
   inst()->awg()->setAwgLfClock(awgCh,false);
   inst()->acp()->clock()->setClockEnable(acpCh,false);
   inst()->acp()->clock()->setClockEnable(awgCh,false);

       return( result());

}









///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////   HffilterTest    //////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class HffilterTest : public MultiWaveTest
{
public:
   HffilterTest() : MultiWaveTest(270, "HF AWG/ACP filter") {m_seed = 1;};

       

   virtual bool test();

   unsigned int m_seed;
};

static HffilterTest HffilterTest;

bool HffilterTest::test()
{

   double freq, phase;
//   long divider, increment;
   long awgCh,acpCh,allCh;
//   double mgtFreq;
   long /*bin,*/n;

   // debug log on
   
   enableMWLog(false);
  awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
  acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
  allCh = awgCh | acpCh ;
        
  
   
   //------------------------------------------------------------------------------------
   //--------------------------------- wave setup ----------------------------------------
   //------------------------------------------------------------------------------------  
   // DspWaveform    *dspWf;

  // create wave
   long N=1024*8;

   DspWaveform *wf_td, *wf_fd_p, *wf_fd_cr;
   string wfname;
   wfname = "HF_AWG_filtTestSignal";
   wf_fd_p  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, true);	    //create polar wf
   wf_fd_cr = new DspWaveform(N/2+1, DspWaveform::wftCRect, wfname, true);     //create complex rectangular wf
   wf_td    = new DspWaveform(N, DspWaveform::wftRRect, wfname, false);	    //create time domain real wf
   double corr=1;

   for( n=1;n<=2046;n++)
   {
    phase=rand_r(&m_seed)/(double)RAND_MAX;
    phase*=2*M_PI;

   corr = sin((n/4096.0) * M_PI) / (2*((n/4096.0) * M_PI));   // sine(x) over x correction

    wf_fd_p->setData(n, DspWaveform::wfcMag, 1.0 / corr);	//set signal in polar wf
    wf_fd_p->setData(n, DspWaveform::wfcPhase, phase);	//set signal in polar wf
   }

   wf_fd_p->polar2crect(&wf_fd_cr);                       //convert to crect
   wf_fd_cr->ifft(false, &wf_td);	                       //IFFT to get sine wave
   wf_td->writeAwavFile((string) "./"+wfname+".awav");

   delete wf_fd_p;
   delete wf_fd_cr;


   //------------------------------------------------------------------------------------      
   //--------------------------------- AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------

   freq = 204.8E6;
   freq = 260.0E6;

   setClk( awgCh ,HIGH_FREQUENCY ,  freq, CLOCK_1 ,true);


    CSCMultiWaveArbitraryWave  awgRectWave("awg_wave");
    awgRectWave.setDspWaveform(wf_td);
    awgRectWave.setPath( HIGH_FREQUENCY );  	 // set Path
    awgRectWave.setIncrement(1);	// 0 is 1 word
    awgRectWave.setLoop( LOOP_FOREVER);	// loop forever
    awgRectWave.setAmplitude( 2 V);				// set Amplitude
    inst()->awg()->memory()->loadWaveform(awgCh,&awgRectWave);

   
   inst()->setAwgHfFilter(awgCh, BYPASS); // BYPASS F_1P2_MHZ F_12_MHZ F_50_MHZ
   inst()->setAwgHfRange(awgCh,2 V );
   inst()->mux()->connect(awgCh,SIGNAL_PATH_HF,MUX_DIFFERENTIAL);

   inst()->armAwg(awgCh,&awgRectWave);
   inst()->startAwg(awgCh);

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup  2V -> 1 V -----------------------------
   //--------------------------------- BYP -> BYP           -----------------------------
   //------------------------------------------------------------------------------------

   freq /= 2.0;
   N /=2;
   setClk( acpCh ,HIGH_FREQUENCY ,  freq, CLOCK_2 ,true);
  // double res=freq / ( double)N;

   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave"); 
   acpWave.setPath(HIGH_FREQUENCY);  	          // set Path
   acpWave.setLength(N);
   acpWave.setIncrement(1);	                         // 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);

   inst()->mux()->connect(acpCh,SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
   inst()->setAcpHfLowPassFilter(acpCh, BYPASS); // F_1P2_MHZ F_12_MHZ F_50_MHZ BYPASS
   inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );           //DIFFERENTIAL   SINGLE_END
   inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
   inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
   inst()->setAcpHfRange(acpCh, 1 V, DIFFERENTIAL);

   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW


   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   char saveName[100];
  // double SNR,SDR,SNDR,magFund,dcOffset;
   hdr  =0;
   DspError::ErrorType sub(DspWaveform& wfSub, DspWaveform** ppTarget = NULL);

   DspWaveform *wfFFT,*wfPol,*wfPol1,*wfPol2,*wfPol3,*wfPol4;
   wfname = "LHF_Notch";
   wfPol  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, false);	    //create polar wf
   wfPol1  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, false);	    //create polar wf
   wfPol2  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, false);	    //create polar wf
   wfPol3  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, false);	    //create polar wf
   wfPol4  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, false);	    //create polar wf
   wfFFT = new DspWaveform(N/2+1, DspWaveform::wftCRect, wfname, true);     //create complex rectangular wf



//   sprintf(resStr,"AWG/ACP R %5.2fV ",r);
  double /*mag,*/mag1,mag40,mag400,mag2000;
  long calib=1;
  int/* elCnt , elSize,*/ pCnt;
 // double *data;
  double ref1[4096];
  double ref2[4096];
  double ref3[4096];
  double ref4[4096];

   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"./HF_ACP_filterTestBYP_BYP%d_%d",(int)(mw_chIdx*2+1),((int)mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   acpDspWave->fft(&wfFFT);
   wfFFT->crect2polar(&wfPol1);

   pCnt=wfPol1->getPointCount();
   for( n=0;n<pCnt;n++)
   {
       wfPol1->getData(n,DspWaveform::wfcMag ,ref1[n] );
   }

   wfPol1->getData( 1 ,   DspWaveform::wfcMag,mag1);
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=BYP;ACP=BYP  mag@25kHz","mV",3,  6 mV  , mag1 ,100,100, 2.0 mV,0,0,0,0,hdr2,calib,module(),slot());
   wfPol1->getData( 40 ,   DspWaveform::wfcMag,mag40);
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=BYP;ACP=BYP  mag@ 1MHz"," dB",3,  0  , 20*log10( mag40/mag1) ,100,100,  0.1,0,0,0,0,hdr2,calib,module(),slot());
   wfPol1->getData( 400 ,   DspWaveform::wfcMag,mag400);
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=BYP;ACP=BYP  mag@10MHz"," dB",3,  -0.6  , 20*log10( mag400/mag1) ,100,100, 0.2,0,0,0,0,hdr2,calib,module(),slot());
   wfPol1->getData( 2000 ,   DspWaveform::wfcMag,mag2000);
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=BYP;ACP=BYP  mag@50MHz"," dB",3,  -6  , 20*log10( mag2000/mag1) ,100,100,  0.5,0,0,0,0,hdr2,calib,module(),slot());

   LOOP_END



   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup  2V -> 1 V -----------------------------
   //--------------------------------- 1p2MHz -> BYP           -----------------------------
   //------------------------------------------------------------------------------------
   inst()->setAwgHfFilter(awgCh, F_1P2_MHZ); // BYPASS F_1P2_MHZ F_12_MHZ F_50_MHZ
   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;

   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"./HF_ACP_filterTest_DAC1P2MHz_%d_%d",(int)(mw_chIdx*2+1),((int)mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   acpDspWave->fft(&wfFFT);
   wfFFT->crect2polar(&wfPol2);

   for( n=0;n<pCnt;n++)
   {
       wfPol2->getData(n,DspWaveform::wfcMag ,ref2[n] );
   }

   mag1=ref2[1];
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=1P2;ACP=BYP  mag@25kHz" ,"mV",3,  6 mV  , mag1 ,100,100, 2.0 mV,0,0,0,0,hdr2,calib,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=1P2;ACP=BYP  dB@25kHz"  , "dB",3,     0  , 20*log10( ref2[1]/ref1[1])   ,100,100, 0.1,0,0,0,0,hdr2,calib,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=1P2;ACP=BYP  dB@ 1.0MHz"," dB",3,  -0.2  , 20*log10( ref2[40]/ref1[40]) ,100,100, 0.2,0,0,0,0,hdr2,calib,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=1P2;ACP=BYP  dB@ 1.3MHz"," dB",3,    -2  , 20*log10( ref2[52]/ref1[52]) ,100,100, 1  ,0,0,0,0,hdr2,calib,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=1P2;ACP=BYP  dB@ 1.6MHz"," dB",3,    -6  , 20*log10( ref2[64]/ref1[64]) ,100,100, 1.0,0,0,0,0,hdr2,calib,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=1P2;ACP=BYP  dB@ 10 MHz"," dB",3,  -60  , 20*log10(ref2[400]/ref1[400]) ,100,100, 20 ,0,0,0,0,hdr2,calib,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=1P2;ACP=BYP  dB@ 50 MHz"," dB",3,  -60  , 20*log10( ref2[2000]/ref1[200]),100,100,20 ,0,0,0,0,hdr2,calib,module(),slot());
   LOOP_END

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup  2V -> 1 V -----------------------------
   //--------------------------------- 12MHz -> BYP           -----------------------------
   //------------------------------------------------------------------------------------
   inst()->setAwgHfFilter(awgCh, F_12_MHZ); // BYPASS F_1P2_MHZ F_12_MHZ F_50_MHZ
   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;

   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"./HF_ACP_filterTest_DAC12MHz_%d_%d",(int)(mw_chIdx*2+1),((int)mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   acpDspWave->fft(&wfFFT);
   wfFFT->crect2polar(&wfPol3);
   for( n=0;n<pCnt;n++)
   {
       wfPol3->getData(n,DspWaveform::wfcMag ,ref3[n] );
   }


   mag1= ref3[1];
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=12;ACP=BYP  mag@25kHz" ,"mV",3,  6 mV  , mag1 ,100,100, 2.0 mV,0,0,0,0,hdr2,calib,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=12;ACP=BYP  dB@25kHz"  , "dB",3,     0  , 20*log10( ref3[1]/ref1[1])   ,100,100, 0.1,0,0,0,0,hdr2,calib,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=12;ACP=BYP  dB@ 1.0MHz"," dB",3,  -0.1  , 20*log10( ref3[40]/ref1[40]) ,100,100, 0.1,0,0,0,0,hdr2,calib,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=12;ACP=BYP  dB@ 10 MHz"," dB",3,  -0.3  , 20*log10(ref3[400]/ref1[400]) ,100,100, 0.2 ,0,0,0,0,hdr2,calib,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=12;ACP=BYP  dB@ 13 MHz"," dB",3,  -1.5  , 20*log10(ref3[520]/ref1[520]) ,100,100, 1.0 ,0,0,0,0,hdr2,calib,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=12;ACP=BYP  dB@ 15 MHz"," dB",3,  -6  , 20*log10(ref3[600]/ref1[600]) ,100,100, 1.0 ,0,0,0,0,hdr2,calib,module(),slot());
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=12;ACP=BYP  dB@ 50 MHz"," dB",3,  -60  , 20*log10( ref3[2000]/ref1[200]),100,100,20 ,0,0,0,0,hdr2,calib,module(),slot());
  LOOP_END
   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup  2V -> 1 V -----------------------------
   //--------------------------------- 50MHz -> BYP           -----------------------------
   //------------------------------------------------------------------------------------
   inst()->setAwgHfFilter(awgCh, F_50_MHZ); // BYPASS F_1P2_MHZ F_12_MHZ F_50_MHZ
   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;

   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"./HF_ACP_filterTest_DAC50MHz_%d_%d",(int)(mw_chIdx*2+1),((int)mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);

   acpDspWave->fft(&wfFFT);
   wfFFT->crect2polar(&wfPol4);
   for( n=0;n<pCnt;n++)
   {
       wfPol4->getData(n,DspWaveform::wfcMag ,ref4[n] );
   }


   mag1= ref4[1];
   displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=50 ;ACP=BYP  mag@25kHz","mV",3,  6 mV  , mag1 ,100,100, 2.0 mV,0,0,0,0,hdr2,calib,module(),slot());
    mag40= ref4[40]  + ( ref1[1]-ref1[40]) ;
  displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=50 ;ACP=BYP  mag@ 1MHz"," dB",3,  0  , 20*log10(  mag40/ref4[1]) ,100,100,  0.1,0,0,0,0,hdr2,calib,module(),slot());
   mag400= ref4[400]  + ( ref1[1]-ref1[400]) ;
  displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=50 ;ACP=BYP  mag@10MHz"," dB",3,  -0.4  , 20*log10(mag400/ref4[1]) ,100,100, 0.2,0,0,0,0,hdr2,calib,module(),slot());
   mag2000= ref4[2000]  + ( ref1[1]-ref1[2000]) ;
  displayDcData(mw_chIdx*2,"HF AWG->ACP LPF", hdr,"AWG=50 ;ACP=BYP  mag@50MHz"," dB",3,  -6  , 20*log10( mag2000/ref4[1]) ,100,100,  0.5,0,0,0,0,hdr2,calib,module(),slot());
   LOOP_END
      //------------------------------------------------------------------------------------
      //----------------------------------  reset ------------------------------------------
      //------------------------------------------------------------------------------------

      inst()->awg()->stopAwg( awgCh);
      inst()->mux()->connect(awgCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);
       inst()->mux()->connect(acpCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);        
       setClk( allCh ,HIGH_FREQUENCY ,  freq, CLOCK_2 ,false);
       return( result());

}	
         

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////   HfSineLoopbackTest    //////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class HfACPnoiseTest : public MultiWaveTest
{
public:
   HfACPnoiseTest() : MultiWaveTest(310, "HF ACP GND sampl") {};

       

   virtual bool test();
};

static HfACPnoiseTest HfACPnoiseTest;

bool HfACPnoiseTest::test()
{
   
   double freq;
//   long divider, increment;
   long awgCh,acpCh,allCh;
//   double mgtFreq;
   DspWaveform  *wf_fd_p, *wf_fd_cr;

   // debug log on
   
   enableMWLog(false);
  awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
  acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
  allCh = awgCh | acpCh ;
        
  

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup  2V -> 1 V -----------------------------
   //------------------------------------------------------------------------------------         
   long N=4096;
   long bin=41;
   freq = 1E6/ (double)bin * 1024.0 * 4.0; 

   setClk( acpCh ,HIGH_FREQUENCY ,  freq, CLOCK_2 ,true);

   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave"); 
   acpWave.setPath(HIGH_FREQUENCY);  	          // set Path
   acpWave.setLength( N );
   acpWave.setIncrement(1);	                         // 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);
   
// inst()->mux()->connect(acpCh,SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
   inst()->setAcpHfLowPassFilter(acpCh, F_50_MHZ); // F_1P2_MHZ F_12_MHZ F_50_MHZ BYPASS
   inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );           //DIFFERENTIAL   SINGLE_END
   inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
   inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);


   char saveName[100];
   double rmsNoise,SNR,SDR,SNDR,magFund,dcOffset;
  double *data;
   long n;
  wf_fd_cr = new DspWaveform(N/2+1, DspWaveform::wftCRect, "complexWave", true);     //create complex rectangular wf
   wf_fd_p  = new DspWaveform(N/2+1, DspWaveform::wftPolar, "polarWave", true);	    //create polar wf


   inst()->setAcpHfRange(acpCh, 1 V, DIFFERENTIAL);
   
   CSCUtilImpl::DMD_wait ( 10 ms ); // settling time for HW 
   

   inst()->armAcp(acpCh,&acpWave);
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );  
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);

   hdr  =0;

   ACP_LOOP(acpCh )
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();
    
   acpDspWave->fft(&wf_fd_cr);
   wf_fd_cr->crect2polar(&wf_fd_p);
   data= wf_fd_p->getDoubleDataPtr();
   wf_fd_p->writeAwavFile("polarWave.awav");
   rmsNoise=0;
   for( n=1;n<=(N/2);n++)
   {
    rmsNoise+=   data[n*2] * data[n*2];
   }
 //   rmsNoise /=(double)(N/2);
   rmsNoise= sqrt(rmsNoise);
   displayDcData(mw_chIdx*2,"HF ACP GND    ", hdr," myNoise 1VR diff RMS noise   ","uV",3,  0 uV , rmsNoise,100,100,20 uV,  1.0,0,0,0,hdr2,0,module(),slot());
   double maxDb;
   acpDspWave->ratiosMeas(-1, &maxDb, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   rmsNoise=   pow(10, (maxDb / 20.0 ));
   displayDcData(mw_chIdx*2,"HF ACP GND    ", hdr," 1VR diff RMS noise   ","uV",3,  0 uV , rmsNoise,100,100,20 uV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF ACP GND    ", hdr," 1VR diff DC offs     ","mV",3,  0 mV , dcOffset,100,100,20 mV,  1.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"HF ACP GND    ", hdr," 1VR diff max SNR     ","dB",3,  0 mV , maxDb,100,100,20 dB,  1.0,0,0,0,hdr2,0,module(),slot());
   sprintf(saveName,"./HF_ACPnoiseCH%d_%d",(int)(mw_chIdx*2+1),(int)(mw_chIdx*2+2));
   acpDspWave->writeAwavFile(saveName);
   LOOP_END
   
//   mw_chIdx<4;mw_chIdx++) { if( sig() & ( 1<<(mw_chIdx*2+1))) { loopSignal


   //------------------------------------------------------------------------------------      
   //--------------------------------- ACG setup  V -> 1 V -----------------------------
   //------------------------------------------------------------------------------------         

            
      //------------------------------------------------------------------------------------
      //----------------------------------  reset ------------------------------------------
      //------------------------------------------------------------------------------------

       inst()->mux()->connect(acpCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);        
       setClk( allCh ,HIGH_FREQUENCY ,  freq, CLOCK_2 ,false);

       return( result());
       
}	
         






///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////   LfSineLoopbackTest    //////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class LfAcPerformanceTest : public MultiWaveTest
{
public:
   LfAcPerformanceTest() : MultiWaveTest(420, "LF AWG/ACP performance") {};


   virtual bool test();
};

static LfAcPerformanceTest LfAcPerformanceTest;



bool LfAcPerformanceTest::test()
{

   double freq;
//   long  increment;
   char str[200];
   long awgCh,acpCh,allCh;
   double amplitude;
//   double fs;
   double fsAdc,fData;
   long bin;
   string wname;
//   double defaultFrequ,mgtFreq;


//   CSCRunStatus status1,status2,status3;

  awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
  acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
  allCh = awgCh | acpCh ;


   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------


   freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq

   setClk( awgCh ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);


   double range;
   range = 4.8;
   inst()->awg()->setAwgLfFilter(awgCh, F_1P4_KHZ); // F_1P4_KHZ F_5_KHZ F_10_KHZ F_25_KHZ F_110_KHZ BYPASS
   inst()->awg()->setAwgLfRange(awgCh,range);  // 10 V for optimum THD,

   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DIFFERENTIAL);
//   inst()->mux()->connect(awgCh  , LOW_FREQUENCY , KELVIN_P);

   amplitude = 2.5 V;
   CSCMultiWaveSineWave sinWave("sin_wave");
   sinWave.setPath(LOW_FREQUENCY);	// set Path
   sinWave.setPhaseOffset( M_PI / 2.0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setPhaseOffset(0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setIncrement(2);					// set Increment
   sinWave.setLoop(LOOP_FOREVER);	// loop forever
   sinWave.setAmplitude(amplitude);				// set Amplitude

   inst()->armAwg(awgCh,&sinWave);
   inst()->awg()->startAwg( awgCh );

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup ----------------------------------------
   //------------------------------------------------------------------------------------


   fsAdc=20E6 ;   // max ADC clock frequency
   fData= fsAdc / 256.0; // osr = DIV64
   bin = ( long)(  ( 1E3 / ( fData /  4096.0  )) +1.0);
   if( bin |1 ) bin +=1;
   fData = 1E3 / ( double)bin *  4096.0;
   freq = fData * 256.0;

   setClk( acpCh ,LOW_FREQUENCY ,  freq, CLOCK_2 ,true);



   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(LOW_FREQUENCY);  	 // set Path
   acpWave.setLength(  4096 );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);

   inst()->mux()->connect(acpCh,SIGNAL_PATH_LF,MUX_DIFFERENTIAL);
   inst()->setAcpLfLowPassFilter(acpCh, F_25_KHZ); // NOTCH F_25_KHZ F_100_KHZ F_250_KHZ BYPASS
   inst()->setAcpLfRange(acpCh, 10 V, DIFFERENTIAL);
   inst()->setAcpLfOSRMode(acpCh, 256,  FULLY_FILTERED );

   inst()->armAcp(acpCh,&acpWave);
   CSCUtilImpl::DMD_wait ( 100 ms );
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 10 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);


//   char saveName[100];
   double SNR,SDR,SNDR,magFund,dcOffset;
   hdr  =0;


   ACP_LOOP(acpCh)
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   sprintf(str,"LF_loopCaptureCH%d",(int) mw_chIdx+1   );
   acpDspWave->setName(str);

   sprintf(str,"./LF_loopCaptureCH%d%s",(int)( mw_chIdx+1),".awav" );
   acpDspWave->writeAwavFile(str);


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz mag fund  "," V",4,   15 V , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz DC offs   ","mV",3,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz SNR       ","dB",3, 95 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz SDR       ","dB",3, 90 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz SNDR      ","dB",3, 88 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   LOOP_END
   inst()->awg()->stopAwg( awgCh);



  //------------------------------------------------------------------------------------
   //--------------------------------- 75 kHz LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------


   freq = 75E3/ 101.0 * 1024.0 *32.0 ; // bit clk freq
   setClk( awgCh ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

   inst()->awg()->setAwgLfFilter(awgCh, F_110_KHZ); // F_1P4_KHZ F_5_KHZ F_10_KHZ F_25_KHZ F_110_KHZ BYPASS
   inst()->awg()->setAwgLfRange(awgCh,5.0 V);  // 10 V for optimum THD,


   amplitude = 2.3 V;
   sinWave.setIncrement(101);					// set Increment
   sinWave.setAmplitude(amplitude);				// set Amplitude

   inst()->armAwg(awgCh,&sinWave);
   inst()->awg()->startAwg( awgCh );




  //------------------------------------------------------------------------------------
   //--------------------------------- 75 kHz ACG setup ----------------------------------------
   //------------------------------------------------------------------------------------

   long osr;

   osr=8;

   fsAdc=20E6 ;   // max ADC clock frequency
   fData= fsAdc / (double)osr; // osr = DIV64
   bin = ( long)(  ( 75E3 / ( fData /  4096.0  )) +1.0);
//   if( bin |1 ) bin +=1;
   fData = 75E3 / ( double)bin *  4096.0;
   freq = fData * (double)osr;

   setClk( acpCh ,LOW_FREQUENCY ,  freq, CLOCK_2 ,true);



   // wave setup
   CSCMultiWaveArbitraryWave  acpWave75kHz("acp_wave75kHz");
   acpWave75kHz.setPath(LOW_FREQUENCY);  	 // set Path
   acpWave75kHz.setLength(  4096 );
   acpWave75kHz.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave75kHz);

   inst()->setAcpLfLowPassFilter(acpCh, F_250_KHZ); // NOTCH F_25_KHZ F_100_KHZ F_250_KHZ BYPASS
   inst()->setAcpLfRange(acpCh, 5.0 V, DIFFERENTIAL);
   inst()->setAcpLfOSRMode(acpCh, osr,  FULLY_FILTERED );

   inst()->armAcp(acpCh,&acpWave);
   CSCUtilImpl::DMD_wait ( 100 ms );
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 10 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);


//   char saveName[100];
   hdr  =0;


   ACP_LOOP(acpCh)
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   sprintf(str,"LF_loopCaptureCH%d75kHz",(int) mw_chIdx+1   );
   acpDspWave->setName(str);

   sprintf(str,"./LF_loopCaptureCH%d75kHz%s",(int)( mw_chIdx+1),".awav" );
   acpDspWave->writeAwavFile(str);


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"75kHz mag fund  "," V",4,   15 V , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"75kHz DC offs   ","mV",3,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"75kHz SNR       ","dB",3, 95 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"75kHz SDR       ","dB",3, 90 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"75kHz SNDR      ","dB",3, 88 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   LOOP_END
   inst()->awg()->stopAwg( awgCh);









     //------------------------------------------------------------------------------------
      //----------------------------------  set back ------------------------------------------
      //------------------------------------------------------------------------------------


  inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->mux()->connect(acpCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->acp()->setAcpLfClock(acpCh ,false);
   inst()->awg()->setAwgLfClock(awgCh,false);
   inst()->acp()->clock()->setClockEnable(acpCh,false);
   inst()->acp()->clock()->setClockEnable(awgCh,false);

       return( result());

}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////   LfSineLoopbackTest    //////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class LfAcRnRTest : public MultiWaveTest
{
public:
   LfAcRnRTest() : MultiWaveTest(1420, "LF AWG/ACP R&R") {};


   virtual bool test();
};

static LfAcRnRTest LfAcRnRTest;



bool LfAcRnRTest::test()
{

   double freq;
//   long  increment;
   char str[200];
   long awgCh,acpCh,allCh;
   double amplitude;
//   double fs;
   double fsAdc,fData;
   long bin;
   string wname;
//   double defaultFrequ,mgtFreq;


//   CSCRunStatus status1,status2,status3;

  awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
  acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
  allCh = awgCh | acpCh ;


   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------


   freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq
   setClk( awgCh ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);


   double range;
   range = 10;
   inst()->awg()->setAwgLfFilter(awgCh, F_1P4_KHZ); // F_1P4_KHZ F_5_KHZ F_10_KHZ F_25_KHZ F_110_KHZ BYPASS
   inst()->awg()->setAwgLfRange(awgCh,range);  // 10 V for optimum THD,

   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DIFFERENTIAL);

   amplitude = 7.5 V;
   CSCMultiWaveSineWave sinWave("sin_wave");
   sinWave.setPath(LOW_FREQUENCY);	// set Path
   sinWave.setPhaseOffset( M_PI / 2.0);			// set rampPahse Offset (setOffset is obsolete)
   sinWave.setPhaseOffset(0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setIncrement(2);					// set Increment
   sinWave.setLoop(LOOP_FOREVER);	// loop forever
   sinWave.setAmplitude(amplitude);				// set Amplitude

   inst()->armAwg(awgCh,&sinWave);
   inst()->awg()->startAwg( awgCh );

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup ----------------------------------------
   //------------------------------------------------------------------------------------


   fsAdc=20E6 ;   // max ADC clock frequency
   fData= fsAdc / 256.0; // osr = DIV64
   bin = ( long)(  ( 1E3 / ( fData /  4096.0  )) +1.0);
   if( bin |1 ) bin +=1;
   fData = 1E3 / ( double)bin *  4096.0;
   freq = fData * 256.0;

   setClk( acpCh ,LOW_FREQUENCY ,  freq, CLOCK_2 ,true);



   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(LOW_FREQUENCY);  	 // set Path
   acpWave.setLength(  4096 );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);

   inst()->mux()->connect(acpCh,SIGNAL_PATH_LF,MUX_DIFFERENTIAL);
   inst()->setAcpLfLowPassFilter(acpCh, F_25_KHZ); // NOTCH F_25_KHZ F_100_KHZ F_250_KHZ BYPASS
   inst()->setAcpLfRange(acpCh, 10 V, DIFFERENTIAL);
   inst()->setAcpLfOSRMode(acpCh, 256,  FULLY_FILTERED );


long loopCnt=0;
dispPassRes = false;
bool pass=true;


for(   loopCnt =0 ;loopCnt< 10 && pass ;loopCnt++)
{

   inst()->armAcp(acpCh,&acpWave);
  CSCUtilImpl::DMD_wait ( 10 ms );
    inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 1 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);


//   char saveName[100];
   double SNR,SDR,SNDR,magFund,dcOffset;
   hdr  =0;


   ACP_LOOP(acpCh)
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   sprintf(str,"LF_RnR_CH%d",(int) mw_chIdx+1   );
   acpDspWave->setName(str);

   sprintf(str,"./LF_RnR_CH%d_run%ld%s",(int)( mw_chIdx+1),loopCnt,".awav" );
   acpDspWave->writeAwavFile(str);

   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz mag fund  "," V",4,   15 V , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz DC offs   ","mV",3,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz SNR       ","dB",3, 95 dB , SNR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz SDR       ","dB",3, 90 dB , SDR     ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());
   displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz SNDR      ","dB",3, 88 dB , SNDR    ,100,  0,0,100.0,0,0,0,hdr2,0,module(),slot());

   LOOP_END
   pass=result();
   cout << "run   "<< loopCnt << endl;

 }
   inst()->awg()->stopAwg( awgCh);





     //------------------------------------------------------------------------------------
      //----------------------------------  set back ------------------------------------------
      //------------------------------------------------------------------------------------


    inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->mux()->connect(acpCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->acp()->setAcpLfClock(acpCh ,false);
   inst()->awg()->setAwgLfClock(awgCh,false);
//   inst()->acp()->clock()->setClockEnable(acpCh,false);
//   inst()->acp()->clock()->setClockEnable(awgCh,false);

       return( result());

}




class LfAcRnRLoopTest : public MultiWaveTest
{
public:
   LfAcRnRLoopTest() : MultiWaveTest(1500, "LF AWG/ACP R&R loop") {};


   virtual bool test();
};

static LfAcRnRLoopTest LfAcRnRLoopTest;



bool LfAcRnRLoopTest::test()
{
     long n=0;
      bool pass=true;

     dispPassRes = false;

        cout << "running R&R loop test     ............................. "<< flush ;

      while( pass)
      {
      cout << "Mainloop  :    "<< n << endl;
            pass=LfAcRnRTest.run(sig());
	    n++;
      }


//   while(pass && n<100)
//   {
//      pass=LfAcRnRTest.run(sig());
//      if(pass )   cout << "run   "<< n <<"    PASS" << endl;
//      else cout << "run   "<< n <<"    FAIL" << endl;
//      n++;
//   }

    return( result());
}





///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////   LfSineLoopbackTest    //////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////



class triggerDebug : public MultiWaveTest
{
public:
   triggerDebug() : MultiWaveTest(1234, "LF AWGtrigger debug") {};


   void enableLineDriver( long line ,bool mode)
   {
      long data=0x10000;
      if (mode==true)
         data=1;
      inst()->writeReg(module(),slot(),    0x1540+(line*4),  data   ,0);
   }

   void setLineDriver( long line ,bool mode)
   {
      long data=0x1000000;
      if (mode==true)
         data=0x100;
      inst()->writeReg(module(),slot(),    0x1540+(line*4),  data   ,0);
   }

   UINT32  readLines( void )
   {
      csc::UINT32 data;
       inst()->readReg(module(),slot(),0x10B0,data,0.0);
       data &= 0xFF;
       return(data);
   }




   virtual bool test();
};

static triggerDebug triggerDebug;


bool triggerDebug::test()  	// test 220
{

   double freq;
//   long  increment;
   char str[200];
   long awgCh,acpCh,allCh;
   double amplitude;
//   double fs;
   //double fsAdc,fData;
   //long bin,N;
   string wname;
//   double defaultFrequ,mgtFreq;


//   CSCRunStatus status1,status2,status3;

  awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
  acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
  allCh = awgCh | acpCh ;


   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------

   freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq
   setClk( awgCh ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

   double range;
   range = 10.0;
   inst()->awg()->setAwgLfFilter(awgCh, BYPASS); // F_1P4_KHZ F_5_KHZ F_10_KHZ F_25_KHZ F_110_KHZ BYPASS
   inst()->awg()->setAwgLfRange(awgCh,range);  // 10 V for optimum THD,

   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DIFFERENTIAL);
//   inst()->mux()->connect(awgCh  , LOW_FREQUENCY , KELVIN_P);

   amplitude = 7.5 V;
   CSCMultiWaveSineWave sinWave("sin_wave");
   sinWave.setPath(LOW_FREQUENCY);	// set Path
   sinWave.setPhaseOffset( M_PI / 2.0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setPhaseOffset(0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setIncrement(2);					// set Increment
   sinWave.setLoop(LOOP_FOREVER);	// loop forever
   sinWave.setAmplitude(amplitude);				// set Amplitude



   CSCMultiWaveRampWave rampWave("ramp_wave");
   rampWave.setPath(LOW_FREQUENCY);  	 // set Path
   rampWave.setMin(-4);
   rampWave.setMax( 9);
   rampWave.setStartDirection( CSCMultiWaveRampWave::DIRECTION_POSITIVE );
   rampWave.setSlewRatePositive( 10 mV);
   rampWave.setSlewRateNegative( 10 mV);
   rampWave.setStartOffset(0 );
   rampWave.setLoop(LOOP_FOREVER);




   //------------------------------------------------------------------------------------
   //--------------------------------- start LF AWG by SW   -----------------------------
   //------------------------------------------------------------------------------------

   inst()->armAwg(awgCh,&sinWave);
   CSCUtilImpl::DMD_wait ( 10 ms );
   inst()->awg()->startAwg( awgCh );
   CSCUtilImpl::DMD_wait ( 1000 ms );
   inst()->awg()->stopAwg( awgCh);



   //------------------------------------------------------------------------------------
   //--------------------------------- start LF AWG by trigger event   ------------------
   //------------------------------------------------------------------------------------
   csc::UINT32 data;

     inst()->awg()->setEventDestination( module(),slot() , awgCh  , 0 /*line*/ ,EVTTYPE_MW_AWG_START )  ;

	 inst()->selectStartInput( awgCh , TQ_RISING_EDGE_BP );
	 
  /*   inst()->awg()->setTriggerMode(    awgCh	, TR_START );   // start on single event
     inst()->awg()->connectTriggerEvent(awgCh	, EVTTYPE_MW_AWG_START ,TS_BACKPLANE , TC_RISING_EDGE) ;  */


    // enable  trigger line 0 driver to BP
    enableLineDriver(0  ,true);
    data =  readLines(  );

  //set trigger line high
    setLineDriver( 0 ,true);
    data =  readLines(  );

   //set trigger line low
   setLineDriver( 0 ,false);
   data =  readLines(  );

  inst()->armAwg(awgCh,&sinWave);
   CSCUtilImpl::DMD_wait ( 3.2 ms );

   setLineDriver( 0 ,true);
   data =  readLines(  );
     CSCUtilImpl::DMD_wait ( 1 ms );

   setLineDriver( 0 ,false);
   data =  readLines(  );

  CSCUtilImpl::DMD_wait ( 100 ms );
   inst()->awg()->stopAwg( awgCh);


   //------------------------------------------------------------------------------------
   //--------------------------------- start LF AWG by gate event   ------------------
   //------------------------------------------------------------------------------------

   long loopCnt;

    inst()->awg()->setEventDestination( module(),slot() , awgCh  , 0 /*line*/ ,EVTTYPE_MW_AWG_START )  ;
	
	 inst()->selectStartInput( awgCh , TQ_GATE_BP );
	
    /* inst()->awg()->setTriggerMode(    awgCh	, TR_START );   // start on single event
     inst()->awg()->connectTriggerEvent(awgCh	, EVTTYPE_MW_AWG_START ,TS_BACKPLANE , TC_DIRECT ) ;*/

  //set trigger line low
   setLineDriver( 0 ,false);
   data =  readLines(  );


   inst()->armAwg(awgCh,&sinWave);


  for(loopCnt=0;loopCnt<10;loopCnt++)
  {
      setLineDriver( 0 ,true);
      CSCUtilImpl::DMD_wait ( 3.2 ms );

      setLineDriver( 0 ,false);
      CSCUtilImpl::DMD_wait ( 1 ms );
 }

    inst()->awg()->stopAwg( awgCh);

    setLineDriver( 0 ,false);
    data =  readLines(  );


   //------------------------------------------------------------------------------------
   //--------------------------------- start LF AWG by SW step on trigger event   ------------------
   //------------------------------------------------------------------------------------


   inst()->pmu()->linkFS(awgCh,  true );
   inst()->pmu()->turnOff(awgCh);
   inst()->pmu()->setForceMode(awgCh,IFVM );
   inst()->pmu()->setMultiple(awgCh, 10 );
   inst()->pmu()->setVClampPositive(awgCh,15 V) ;
   inst()->pmu()->setVClampNegative(awgCh,-5 V) ;
   inst()->pmu()->setVMeasRange(awgCh,11,-4);
   inst()->mux()->connect(awgCh  , GND_SENSE , MUX_INTERN);
   inst()->mux()->connect(awgCh  , PMU_PATH , MUX_SINGLE_P);


   // enable  trigger line 0 driver to BP
    enableLineDriver(1  ,true);
    setLineDriver( 1 ,false);
    data =  readLines(  );


    inst()->awg()->setEventDestination( module(),slot() , awgCh  , 1 /*line*/ ,EVTTYPE_MW_AWG_TRIG )  ;
	
	 inst()->selectStartInput( awgCh , TQ_SOFTWARE );
	 inst()->selectStepTrigger( awgCh, TQ_RISING_EDGE_BP );
	
    /*inst()->awg()->connectTriggerEvent(awgCh	, EVTTYPE_MW_AWG_START ,TS_SOFTWARE  ) ;
    inst()->awg()->connectTriggerEvent(awgCh	, EVTTYPE_MW_AWG_TRIG ,TS_BACKPLANE, TC_RISING_EDGE ) ;
    inst()->awg()->setTriggerMode(    awgCh	, TR_SINGLE );   // start on single event     */
	
	
  //set trigger line low


  double /*v2,*/ v1;

   inst()->armAwg(awgCh,&rampWave);
   inst()->awg()->startAwg( awgCh );


   inst()->pmu()->trigger(awgCh);
   inst()->pmu()->getMeasValueV(awgCh,v1);

//long cnt=0;

#if false
  while( true)
  {
     cnt++;
      setLineDriver( 1 ,true);
      //CSCUtilImpl::DMD_wait ( 0.01 ms );
      setLineDriver( 1 ,false);
      CSCUtilImpl::DMD_wait ( 0.1 ms );

     inst()->pmu()->trigger(awgCh);
     inst()->pmu()->getMeasValueV(awgCh,v2);

     if( fabs( v1-v2) < ( 8 mV ))
     {
        cout << "Stepfehler  @"<< cnt <<" : v1="<< v1 <<"    v2="<<v2<<endl;
     }
     v1=v2;


  }
#endif

  for(loopCnt=0;loopCnt<1024;loopCnt++)
  {
      setLineDriver( 1 ,true);
      CSCUtilImpl::DMD_wait ( 0.01 ms );

      setLineDriver( 1 ,false);
      CSCUtilImpl::DMD_wait ( 0.01 ms );
 }

    inst()->awg()->stopAwg( awgCh);

    setLineDriver( 1 ,false);
    data =  readLines(  );






   //------------------------------------------------------------------------------------
   //--------------------------------- DIG trigger   ------------------
   //------------------------------------------------------------------------------------

   /* inst()->awg()->setTriggerMode(    awgCh	, TR_START );   // start on single event
    inst()->awg()->connectTriggerEvent(awgCh	, EVTTYPE_MW_AWG_START ,TS_SOFTWARE );*/
	
	inst()->selectStartInput( awgCh , TQ_SOFTWARE );
	
	
    inst()->mux()->connect(awgCh,SIGNAL_PATH_LF,MUX_DIFFERENTIAL);
    inst()->armAwg(awgCh,&rampWave);
    inst()->awg()->startAwg( awgCh );








   setClk( acpCh ,LOW_FREQUENCY ,  freq, CLOCK_2 ,true);   // *2.0 weil clock divider auf ADC deactiviert !!!
   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(LOW_FREQUENCY);  	 // set Path
   acpWave.setLength(  1024 );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);
   inst()->mux()->connect(acpCh,SIGNAL_PATH_LF,MUX_DIFFERENTIAL);
   inst()->setAcpLfLowPassFilter(acpCh, F_25_KHZ); // NOTCH F_25_KHZ F_100_KHZ F_250_KHZ BYPASS
   inst()->setAcpLfRange(acpCh, 10 V, DIFFERENTIAL);
   inst()->setAcpLfOSRMode(acpCh, 32,  FULLY_FILTERED );

   CSCUtilImpl::DMD_wait ( 10 ms );
   inst()->armAcp(acpCh,&acpWave);
   CSCUtilImpl::DMD_wait ( 5 ms );
   inst()->startAcp( acpCh);
   CSCUtilImpl::DMD_wait ( 10 ms );
   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);



   //double SNR,SDR,SNDR,magFund,dcOffset;
   hdr  =0;
   ACP_LOOP(acpCh)
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   sprintf(str,"triggerADC_CH%d",(int) mw_chIdx+1   );
   acpDspWave->setName(str);

   sprintf(str,"./triggerADC_CH%d%s",(int)( mw_chIdx+1),".awav" );
   acpDspWave->writeAwavFile(str);
   LOOP_END






//////////////////////////////////////////  start dig with event  ////////////////////////////

    enableLineDriver(3  ,true);
    setLineDriver( 3 ,false);

	inst()->selectStartInput( acpCh , TQ_RISING_EDGE_BP );
	
   /* inst()->acp()->setTriggerMode(    acpCh	, TR_START );   // start on single event
    inst()->acp()->connectTriggerEvent(acpCh	, EVTTYPE_MW_ADC_START ,TS_BACKPLANE, TC_RISING_EDGE ) ;  */

   inst()->armAcp(acpCh,&acpWave);
   CSCUtilImpl::DMD_wait ( 5 ms );
    setLineDriver( 3 ,true);
    setLineDriver( 3 ,false);

   CSCUtilImpl::DMD_wait ( 5 ms );

   wait4Digitizer( acpCh );
   inst()->stopAcp(acpCh);



   hdr  =0;
   ACP_LOOP(acpCh)
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   sprintf(str,"triggerADC_CH%d",(int) mw_chIdx+1   );
   acpDspWave->setName(str);

   sprintf(str,"./triggerADC_CH%d%s",(int)( mw_chIdx+1),".awav" );
   acpDspWave->writeAwavFile(str);
   LOOP_END















   inst()->awg()->stopAwg( awgCh);





     //------------------------------------------------------------------------------------
      //----------------------------------  set back ------------------------------------------
      //------------------------------------------------------------------------------------










    inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->awg()->setAwgLfClock(awgCh,false);
    inst()->mux()->connect(awgCh  , PMU_PATH , MUX_DISCONNECT);

       return( result());

}





///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////   LfAWGstartIssueDebugTest    //////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////






bool LfAWGstartIssueDebugTest::test()  	// test 8765
{

   double freq;
   char str[200];
   long awgCh,acpCh,allCh;
   double amplitude;
   double fsAdc,fData;
   long bin,N,increment;
   string wname;
   bool	pass=true;
   long loopcnt=0;



  awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
  acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
  allCh = awgCh | acpCh ;


   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------

   freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq
   setClk( awgCh ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

   double range;
   range = 10.0;
   inst()->awg()->setAwgLfFilter(awgCh, F_1P4_KHZ); 
   inst()->awg()->setAwgLfRange(awgCh,range);

   amplitude = 7.5 V;
   increment = 2;
   CSCMultiWaveSineWave sinWave("sin_wave");
   sinWave.setPath(LOW_FREQUENCY);			// set Path
   sinWave.setPhaseOffset( M_PI / 2.0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setPhaseOffset(0);				// set Pahse Offset (setOffset is obsolete)
   sinWave.setIncrement(increment);			// set Increment
   sinWave.setLoop(LOOP_FOREVER);			// loop forever
   sinWave.setAmplitude(amplitude);			// set Amplitude
   
   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_LOOP_BACK);

  //------------------------------------------------------------------------------------
   //--------------------------------- LF DIG setup ----------------------------------------
   //------------------------------------------------------------------------------------
   N=4096;
   fsAdc=20E6 ;   						// max ADC clock frequency
   fData= fsAdc / 256.0; 					// osr = DIV64
   bin = ( long)(  ( 1E3 / ( fData /  (double)N  )) +1.0);
   if( bin |1 ) bin +=1;
   fData = 1E3 / ( double)bin *  (double)N;
   freq = fData * 256.0;

   setClk( acpCh ,LOW_FREQUENCY ,  freq, CLOCK_2 ,true);   	// *2.0 weil clock divider auf ADC deactiviert !!!



   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(LOW_FREQUENCY);  	 
   acpWave.setLength(  N );
   acpWave.setIncrement(1);					
   inst()->memory()->createWaveform(acpCh,&acpWave);
   inst()->setAcpLfLowPassFilter(acpCh, F_25_KHZ);     		//FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_BYPASS
   inst()->setAcpLfRange(acpCh, 10 V, DIFFERENTIAL);
   inst()->setAcpLfOSRMode(acpCh, 256,  FULLY_FILTERED );
   inst()->mux()->connect(acpCh,SIGNAL_PATH_LF,MUX_LOOP_BACK);


   //------------------------------------------------------------------------------------
   //--------------------------------- start and sample ---------------------------------
   //------------------------------------------------------------------------------------
   double SNR,SDR,SNDR,magFund,dcOffset;
   hdr  =0;
//   char cmap[]={'.','o','O','o'};
   char cmap[]={'/','-','\\','|'};
   cout << "test looping    " << cmap[0]<<flush; 
   while ( pass )
   {
        loopcnt++;
        
        cout << "\b"<<cmap[loopcnt&3]<<flush;
        
        // cout << " LF AWG start issue run :" << loopcnt <<endl;
   
   
   	inst()->armAwg(awgCh,&sinWave);
   	inst()->armAcp(acpCh,&acpWave);
   
   	CSCUtil::wait ( 10 ms );
   
   	inst()->awg()->startAwg( awgCh );
   
   	CSCUtil::wait ( 10 ms );
   
   	inst()->startAcp( acpCh);
   	CSCUtil::wait ( 10 ms );
   	wait4Digitizer( acpCh );
   	inst()->stopAcp(acpCh);


 

   ACP_LOOP(acpCh)
      	inst()->memory()->getWaveform(loopSignal,&acpWave);
   	DspWaveform *acpDspWave = acpWave.getDspWaveform();

   	sprintf(str,"LF_loopCaptureCH%d",(int) mw_chIdx+1   );
   	acpDspWave->setName(str);

   	sprintf(str,"./LF_loopCaptureCH%d%s",(int)( mw_chIdx+1),".awav" );
   	acpDspWave->writeAwavFile(str);


   	acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
        
        if( magFund <10 )
        {
            pass=false;
   	    // displayDcData(mw_chIdx*2,"LF AWG->ACP sin", hdr,"1kHz mag fund  "," V",4,   15 V , magFund ,100,100,0,  10.0,0,0,0,hdr2,0,module(),slot());
            inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DIFFERENTIAL);
           
            
            
            cout << endl<< endl;
            cout<<" Problem found !! "<< endl;
            cout<<" loop "<<loopcnt<<endl;
            cout<<" CH   "<< mw_chIdx+1 <<" not running correctly !!!"<< endl;
            cout << " loop halted "<<endl;
            cout << " signals can be measured at outputs " << endl;
            cout << endl <<" press ENTER  to exit " << endl;
            
            cin.get();
      
      
      
            inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_LOOP_BACK);
     
        
        }
        

   LOOP_END

   inst()->awg()->stopAwg( awgCh);

}
   

    //------------------------------------------------------------------------------------
     //----------------------------------  reset ------------------------------------------
     //------------------------------------------------------------------------------------


   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->mux()->connect(acpCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   
  	setClk( awgCh ,LOW_FREQUENCY ,  100E6, CLOCK_1 ,false);
  setClk( acpCh ,LOW_FREQUENCY ,  100E6, CLOCK_1 ,false);

   inst()->acp()->setAcpLfClock(acpCh ,false);
   inst()->awg()->setAwgLfClock(awgCh,false);
       return( result());

}
