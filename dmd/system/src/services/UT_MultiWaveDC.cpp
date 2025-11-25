#include <stdio.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <stdlib.h>

// includes

#include "CSCBasicTypes.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include "CSCRM_ResMap.h"
#include "CInstrumentManager.h"
#include "CException.h"
#include "CSCVFMManager.h"
#include "CSCRM_SigSiteMap.h"                //    CSCRM_SigSiteMap class
#include "CSCRM_ResourceInfo.h"              //    CSCRM_ResourceInfo clas
#include "CSCRM_ServicesResMapInterfaceImpl.h" //   CSCRM_ServicesResMapIn
#include "CInstrumentType.h"
#include "CSCMessageDriverInterface.h"
#include "idTranslations.h"                  //    ID translations
#include "UT_ServicesUtil.h"
#include "CSCKalosRT.h"
#include "UT_ServicesUtil.h"
#include <CSCHP34401AMeter.h>
#include <CSC34410AMeter.h>

#include "UT_MultiWaveDiagUtil.h"
#include <Util.h>
#include "MW_units.h"
#include "DspWaveform.h"
#include "DspMarkers.h"
 
// multiwave
#include "CSCMultiWaveTypeAll.h"
#include "UT_CSimpleDiagDatalog.h"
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



extern UTDatalog * stdfDatalog;


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////



//  LF_AWGdcTest() : MultiWaveTest(100, "LF AWG DC ") {};

bool LF_AWGdcTest::test()
{

   char str[200];
   long awgCh,acpCh,allCh,n;
   string wname;
   double polCorr=1;
   bool fail;

  awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
  acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
  allCh = awgCh | acpCh ;



  long N=64;

   DspWaveform *wf_pFS, *wf_nFS;
   string wfname;
   wfname = "LF_AWG_dcSignal";
   wf_pFS    = new DspWaveform(N, DspWaveform::wftRRect, wfname, true);	    //create time domain real wf
   wf_nFS    = new DspWaveform(N, DspWaveform::wftRRect, wfname, true);	    //create time domain real wf

   for( n=0;n<64;n++)
    {
        wf_pFS->setData(n, DspWaveform::wfcValue, 1 );
        wf_nFS->setData(n, DspWaveform::wfcValue, -1 );
    }
    CSCMultiWaveArbitraryWave  pFS("pFSwave");
    pFS.setDspWaveform(wf_pFS);
    pFS.setPath( LOW_FREQUENCY);  	 // set Path
    pFS.setIncrement(1);	// 0 is 1 word
    pFS.setLoop( LOOP_FOREVER);	// loop forever
    pFS.setAmplitude( 2 V);				// set Amplitude
    inst()->awg()->memory()->loadWaveform(awgCh,&pFS);


    CSCMultiWaveArbitraryWave  nFS("nFSwave");
    nFS.setDspWaveform(wf_nFS);
    nFS.setPath( LOW_FREQUENCY);  	 // set Path
    nFS.setIncrement(1);	// 0 is 1 word
    nFS.setLoop( LOOP_FOREVER);	// loop forever
    nFS.setAmplitude( 2 V);				// set Amplitude
    inst()->awg()->memory()->loadWaveform(awgCh,&nFS);


   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------
      
   pFS.setAmplitude( 0 V);				// set Amplitude
   inst()->armAwg(awgCh,&pFS);
   inst()->awg()->stopAwg( awgCh );      // force 0V DC


   double baseP=0 ,baseN=0;
   inst()->awg()->setAwgLfBaseline(awgCh, baseP,  baseN );
   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DIFFERENTIAL);
   setClk( awgCh ,LOW_FREQUENCY ,  10E6, CLOCK_1 ,true);

   
   //------------------------------------------------------------------------------------      
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------  
   inst()->pmu()->linkFS(awgCh,  true );
   inst()->pmu()->turnOff(awgCh);
   inst()->pmu()->setForceMode(awgCh,IFVM );
   inst()->pmu()->setMultiple(awgCh, 100 );
   inst()->pmu()->setVClampPositive(awgCh,15 V) ;   
   inst()->pmu()->setVClampNegative(awgCh,- 5 V) ;   
   inst()->pmu()->setVMeasRange(awgCh,11,-4);
   inst()->mux()->connect(awgCh  , GND_SENSE , MUX_INTERN);

        
//////////////////////////////////////////////////////////////////////////////////////////////////////////        
   hdr = 0;
   double results[8];  

   double ranges[]={10,5,2.5,1.25};
   double pFSval[]={ 10.0, 5.0 , 2.5 , 1.25};
   double nFSval[]={ -4.0, -4.0 , -2.5 , -1.25};
   
  
  CSCFilterSelections lfFilter[]= {    BYPASS,
                                                            F_1P4_KHZ,
                                                            F_5_KHZ,
                                                            F_10_KHZ,
                                                            F_25_KHZ,
                                                            F_110_KHZ};
  double lfFilterVal[]={ 0 , 1.4 , 5.0 , 10 , 25 , 110 };
  CSCMuxPath sigPath[] =  {MUX_SINGLE_P , MUX_SINGLE_N };
   // disconnect everything
  long rangeIdx,filtIdx, sigPathIdx;
   
  sigPathIdx = 0;
     for ( filtIdx =0 ; filtIdx < 6 ;filtIdx++)
     {

        for (rangeIdx = 0 ; rangeIdx < 4 ; rangeIdx ++)
        {
           inst()->awg()->setAwgLfFilter(awgCh, lfFilter[filtIdx]);
           inst()->awg()->setAwgLfRange(awgCh,ranges[rangeIdx] );  // 10 V for optimum THD,
           inst()->mux()->connect(awgCh  , PMU_PATH , sigPath[sigPathIdx]);


           pFS.setAmplitude(pFSval[rangeIdx]);		// set Amplitude
           inst()->armAwg(awgCh,&pFS);
           wait (10 ms );
           inst()->startAwg(awgCh);
           wait (20 ms );

           sprintf(str,"R%5.2fV LPF%5.1fkHz %5.2fV",ranges[rangeIdx] , lfFilterVal[filtIdx] ,pFSval[rangeIdx]);
           inst()->pmu()->trigger(sig());
           AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
           results[mw_chIdx]*=polCorr;
           fail=displayDcData((mw_chIdx*2),"LF AWG DC pos",hdr,str   ,"V",4, pFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           if( fail)
	   {
//	   cout << "fail " << endl;
            }
	   LOOP_END;
	   inst()->stopAwg(awgCh);

             
           nFS.setAmplitude(nFSval[rangeIdx]);		// set Amplitude
           inst()->armAwg(awgCh,&nFS);
           wait (10 ms );
           inst()->startAwg(awgCh);
           wait (20 ms );

           sprintf(str,"R%5.2fV LPF%5.1fkHz %5.2fV",ranges[rangeIdx] , lfFilterVal[filtIdx] ,nFSval[rangeIdx]);
 	   inst()->pmu()->trigger(sig());
           AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
           results[mw_chIdx]*=polCorr;
           fail=displayDcData((mw_chIdx*2),"LF AWG DC pos",hdr,str   ,"V",4, nFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           if( fail)
	   {
//	   cout << "fail " << endl;
            }
          LOOP_END;
	   inst()->stopAwg(awgCh);

           
           pFS.setAmplitude( 0 V);		// set Amplitude
           inst()->armAwg(awgCh,&pFS);
           wait (10 ms );
           inst()->startAwg(awgCh);
          wait (20 ms );


          sprintf(str,"R%5.2fV LPF%5.1fkHz %5.2fV",ranges[rangeIdx] , lfFilterVal[filtIdx] ,0.0 V);
	  inst()->pmu()->trigger(sig());
          AWG_LOOP;
          inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
          results[mw_chIdx]*=polCorr;
          fail=displayDcData((mw_chIdx*2),"LF AWG DC pos",hdr,str   ,"V",4, 0 V ,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           if( fail)
	   {
//	   cout << "fail " << endl;
            }
         LOOP_END;
	   inst()->stopAwg(awgCh);

         }
     }
#if false
    hdr = 0;

   sigPathIdx = 1;
     for ( filtIdx =0 ; filtIdx < 6 ;filtIdx++)
     {
      
        for (rangeIdx = 0 ; rangeIdx < 4 ; rangeIdx ++)
        {
           inst()->awg()->setAwgLfFilter(awgCh, lfFilter[filtIdx]);
           inst()->awg()->setAwgLfRange(awgCh,ranges[rangeIdx] );  // 10 V for optimum THD, 
           inst()->mux()->connect(awgCh  , PMU_PATH , sigPath[sigPathIdx]);
           
           
           sinWave.setAmplitude(pFSval[rangeIdx]);		// set Amplitude
           sinWave.setPhaseOffset( M_PI+M_PI / 2.0  );			// set Pahse Offset (setOffset is obsolete)
           inst()->armAwg(awgCh,&sinWave);
           wait (10 ms );
           inst()->pmu()->trigger(sig());

           sprintf(str,"R%5.2fV LPF%5.1fkHz %5.2fV",ranges[rangeIdx] , lfFilterVal[filtIdx] ,pFSval[rangeIdx]); 
           
           AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
           results[mw_chIdx]*=polCorr;
           displayDcData((mw_chIdx*2),"LF AWG DC inv",hdr,str   ,"V",4, pFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END;
          
             
           sinWave.setAmplitude(nFSval[rangeIdx]);		// set Amplitude
           sinWave.setPhaseOffset( M_PI / 2.0  );			// set Pahse Offset (setOffset is obsolete)
           
           inst()->armAwg(awgCh,&sinWave);
           wait (10 ms );
           inst()->pmu()->trigger(sig());
           
           sprintf(str,"R%5.2fV LPF%5.1fkHz %5.2fV",ranges[rangeIdx] , lfFilterVal[filtIdx] ,nFSval[rangeIdx]); 
           
           AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
           results[mw_chIdx]*=polCorr;
           displayDcData((mw_chIdx*2),"LF AWG DC inv",hdr,str   ,"V",4, nFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END;

           
           sinWave.setAmplitude(nFSval[rangeIdx]);		// set Amplitude
           sinWave.setPhaseOffset(  0  );			// set Pahse Offset (setOffset is obsolete)
           
           inst()->armAwg(awgCh,&sinWave);
           wait (10 ms );
           inst()->pmu()->trigger(sig());
           
           sprintf(str,"R%5.2fV LPF%5.1fkHz %5.2fV",ranges[rangeIdx] , lfFilterVal[filtIdx] ,0 V); 
           
           AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
            results[mw_chIdx]*=polCorr;
          displayDcData((mw_chIdx*2),"LF AWG DC inv",hdr,str   ,"V",4, 0 V ,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END;

         }
     }
#endif
   inst()->mux()->connect(awgCh  , PMU_PATH    , MUX_DISCONNECT);
   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
    
   inst()->awg()->memory()->removeWaveform(awgCh,&pFS);
   inst()->awg()->memory()->removeWaveform(awgCh,&nFS);




     return( result());

     
     
     
}    
   


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////




bool HF_AWGdcTest::test()
{

//   double freq;
//   long divider, increment,n;
   char str[200];
   long awgCh,acpCh,n;
//   double amplitude;
//   double fs;
//   double fsAdc,fData;
 //  long bin;
   string wname;
//   double mgtFreq;

//   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());

   csc::UINT32 signals = sig();

   csc::UINT32 awgSignal = signals & 0xFFFFFF55;  // only AWG
   csc::UINT32 acpSignal = signals & 0xFFFFFFAA;  // only ACP

   awgCh =  awgSignal | (( acpSignal & 0xAA )>>1); // add  AWG if the depending ACP is selected
   acpCh =  acpSignal | (( awgSignal & 0x55 )<<1); // add  ACP if the depending AWG is selected

   //------------------------------------------------------------------------------------
   //--------------------------------- power up DDS and LF_ADC    -----------------------
   //------------------------------------------------------------------------------------


   long N=64;

   DspWaveform *wf_pFS, *wf_nFS;
   string wfname;
   wfname = "LF_AWG_dcSignal";
   wf_pFS    = new DspWaveform(N, DspWaveform::wftRRect, wfname, true);	    //create time domain real wf
   wf_nFS    = new DspWaveform(N, DspWaveform::wftRRect, wfname, true);	    //create time domain real wf

   for( n=0;n<64;n++)
    {
        wf_pFS->setData(n, DspWaveform::wfcValue, 1 );
        wf_nFS->setData(n, DspWaveform::wfcValue, -1 );
    }
    CSCMultiWaveArbitraryWave  pFS("pFSwave");
    pFS.setDspWaveform(wf_pFS);
    pFS.setPath( HIGH_FREQUENCY);  	 // set Path
    pFS.setIncrement(1);	// 0 is 1 word
    pFS.setLoop( LOOP_FOREVER);	// loop forever
    pFS.setAmplitude( 2 V);				// set Amplitude
    inst()->awg()->memory()->loadWaveform(awgCh,&pFS);


    CSCMultiWaveArbitraryWave  nFS("nFSwave");
    nFS.setDspWaveform(wf_nFS);
    nFS.setDspWaveform(wf_pFS);
    nFS.setPath( HIGH_FREQUENCY);  	 // set Path
    nFS.setIncrement(1);	// 0 is 1 word
    nFS.setLoop( LOOP_FOREVER);	// loop forever
    nFS.setAmplitude( 2 V);				// set Amplitude
    inst()->awg()->memory()->loadWaveform(awgCh,&nFS);



   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------  

   inst()->mux()->connect(awgCh  , SIGNAL_PATH_HF , MUX_DIFFERENTIAL);
   setClk( awgCh ,HIGH_FREQUENCY ,  100E6, CLOCK_1 ,true);
   wait (10 ms );

   pFS.setAmplitude(0 V);				// set Amplitude
   inst()->armAwg(awgCh,&pFS);
   inst()->awg()->stopAwg( awgCh );      // force 0V DC

   inst()->awg()->setAwgHfBaseline(awgCh, 0 V,  0 V );


   //------------------------------------------------------------------------------------      
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------
   inst()->pmu()->linkFS(awgCh,  true );   
   inst()->pmu()->turnOff(awgCh);
   inst()->pmu()->setForceMode(awgCh,IFVM );
   inst()->pmu()->setMultiple(awgCh, 100 );
   inst()->pmu()->setVClampPositive(awgCh,15 V) ;
   inst()->pmu()->setVClampNegative(awgCh,- 5 V) ;   
   inst()->pmu()->setVMeasRange(awgCh,11,-4);
   inst()->mux()->connect(awgCh  , GND_SENSE , MUX_INTERN);

        
//////////////////////////////////////////////////////////////////////////////////////////////////////////
   hdr = 0;
   double results[8];

   double ranges[]={3.4, 2.0 , 1.0 , 0.5 };
   double pFSval[]={3.0, 2.0 , 1.0 , 0.50 };
   double nFSval[]={-3.0, -2.0 , -1.0 , -0.50 };
   

  CSCFilterSelections hfFilter[]= { BYPASS, F_1P2_MHZ, F_12_MHZ, F_50_MHZ};
  double hfFilterVal[]={ 0 , 1.2 , 12 , 50  }; 
  CSCMuxPath sigPath[] =  {MUX_SINGLE_P , MUX_SINGLE_N };
   // disconnect everything
  long rangeIdx,filtIdx, sigPathIdx;
   
  sigPathIdx = 0;
     for ( filtIdx =0 ; filtIdx < 4 ;filtIdx++)
     {
      
        for (rangeIdx = 0 ; rangeIdx < 4 ; rangeIdx ++)
        {
           inst()->awg()->setAwgHfFilter(awgCh, hfFilter[filtIdx]);
           inst()->awg()->setAwgHfRange(awgCh,ranges[rangeIdx] );  // 10 V for optimum THD,
           inst()->mux()->connect(awgCh  , PMU_PATH , sigPath[sigPathIdx]);
           



          pFS.setAmplitude(pFSval[rangeIdx]);		// set Amplitude
          inst()->armAwg(awgCh,&pFS);
          wait (10 ms );
          inst()->startAwg(awgCh);
          wait (20 ms );
           inst()->pmu()->trigger(sig());
           sprintf(str,"R%5.2fV LPF%5.1fMHz %5.2fV",ranges[rangeIdx] , hfFilterVal[filtIdx] ,pFSval[rangeIdx]);
          AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
           displayDcData((mw_chIdx*2),"HF AWG DC pos",hdr,str   ,"V",4, pFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END;
          inst()->stopAwg(awgCh);


             
          nFS.setAmplitude(nFSval[rangeIdx]);		// set Amplitude
          inst()->armAwg(awgCh,&nFS);
          wait (10 ms );
          inst()->startAwg(awgCh);
          wait (20 ms );
           inst()->pmu()->trigger(sig());
           sprintf(str,"R%5.2fV LPF%5.1fMHz %5.2fV",ranges[rangeIdx] , hfFilterVal[filtIdx] ,nFSval[rangeIdx]);
          AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
           displayDcData((mw_chIdx*2),"HF AWG DC pos",hdr,str   ,"V",4, nFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END;
           inst()->stopAwg(awgCh);

           
         pFS.setAmplitude(0 );		// set Amplitude
          inst()->armAwg(awgCh,&pFS);
          wait (10 ms );
          inst()->startAwg(awgCh);
          wait (20 ms );
           inst()->pmu()->trigger(sig());
           sprintf(str,"R%5.2fV LPF%5.1fMHz %5.2fV",ranges[rangeIdx] , hfFilterVal[filtIdx] ,0.0 V);
          AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
           displayDcData((mw_chIdx*2),"HF AWG DC pos",hdr,str   ,"V",4, 0 V ,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END;
          inst()->stopAwg(awgCh);

         }
     }
     
 #if false
    hdr = 0;

   sigPathIdx = 1;
     for ( filtIdx =0 ; filtIdx < 4 ;filtIdx++)
     {

        for (rangeIdx = 0 ; rangeIdx < 4 ; rangeIdx ++)
        {
           inst()->awg()->setAwgHfFilter(awgCh, hfFilter[filtIdx]);
           inst()->awg()->setAwgHfRange(awgCh,ranges[rangeIdx] );  // 10 V for optimum THD,
           inst()->mux()->connect(awgCh  , PMU_PATH , sigPath[sigPathIdx]);

           
           sinWave.setAmplitude(pFSval[rangeIdx]);		// set Amplitude
           sinWave.setPhaseOffset( M_PI+M_PI / 2.0  );			// set Pahse Offset (setOffset is obsolete)
           inst()->armAwg(awgCh,&sinWave);
           wait (10 ms );
           inst()->pmu()->trigger(sig());
           
           sprintf(str,"R%5.2fV LPF%5.1fMHz %5.2fV",ranges[rangeIdx] , hfFilterVal[filtIdx] ,pFSval[rangeIdx]);
           
           AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
           displayDcData((mw_chIdx*2),"HF AWG DC inv",hdr,str   ,"V",4, -pFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END;

             
           sinWave.setAmplitude(nFSval[rangeIdx]);		// set Amplitude
           sinWave.setPhaseOffset( M_PI / 2.0  );			// set Pahse Offset (setOffset is obsolete)

           inst()->armAwg(awgCh,&sinWave);
           wait (10 ms );
           inst()->pmu()->trigger(sig());

           sprintf(str,"R%5.2fV LPF%5.1fMHz %5.2fV",ranges[rangeIdx] , hfFilterVal[filtIdx] ,nFSval[rangeIdx]); 

           AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
           displayDcData((mw_chIdx*2),"HF AWG DC inv",hdr,str   ,"V",4, -nFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END;


           sinWave.setAmplitude(nFSval[rangeIdx]);		// set Amplitude
           sinWave.setPhaseOffset(  0  );			// set Pahse Offset (setOffset is obsolete)
           
           inst()->armAwg(awgCh,&sinWave);
           wait (10 ms );
           inst()->pmu()->trigger(sig());
           
           sprintf(str,"R%5.2fV LPF%5.1fMHz %5.2fV",ranges[rangeIdx] , hfFilterVal[filtIdx] ,0 V);
           
           AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
           displayDcData((mw_chIdx*2),"HF AWG DC inv",hdr,str   ,"V",4, 0 V ,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END;

         }
     }
     #endif

   inst()->mux()->connect(awgCh  , PMU_PATH    , MUX_DISCONNECT);
   inst()->mux()->connect(awgCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);
  
     return( result());



}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////




bool LF_ACPdcTest::test()
{

   double freq;
//   long divider, increment;
   char str[200];
   long awgCh,acpCh,allCh;
   long fail;
//   double amplitude;
//   double fs;
//   double fsAdc,fData;
//   long bin;
   string wname;

   awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
   acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
   allCh = awgCh | acpCh ;


   //------------------------------------------------------------------------------------
   //--------------------------------- LF ACP setup ----------------------------------------
   //------------------------------------------------------------------------------------


   freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq

   setClk( acpCh ,LOW_FREQUENCY ,  20E6 , CLOCK_1 ,true);


     // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(LOW_FREQUENCY);  	 // set Path
   acpWave.setLength(  1024 );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);
   inst()->setAcpLfOSRMode(acpCh, 256,  FULLY_FILTERED );




   //------------------------------------------------------------------------------------
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------
   inst()->pmu()->turnOff(acpCh);  
   inst()->pmu()->linkFS(acpCh,  true );
   inst()->pmu()->setForceMode(acpCh,VFIM );
   inst()->pmu()->setMultiple(acpCh, 100 );
   inst()->pmu()->setVClampPositive(acpCh,15 V) ;   
   inst()->pmu()->setVClampNegative(acpCh,- 5 V) ;
   inst()->pmu()->setVMeasRange(acpCh,11,-4);
   inst()->pmu()->setIMeasRange(acpCh,0.02 );
   inst()->mux()->connect(acpCh  , GND_SENSE , MUX_INTERN);

        
//////////////////////////////////////////////////////////////////////////////////////////////////////////
   hdr = 0;
//   double results[8];

   double ranges[]={10,5,2.5,1.25};
   double pFSval[]={ 10.0, 5.0 , 2.5 , 1.25};
   double nFSval[]={ -4.0, -4.0 , -2.5 , -1.25};
   

  CSCFilterSelections lfFilter[]= {    BYPASS,
                                                            F_25_KHZ,
                                                            F_100_KHZ,    
                                                            F_250_KHZ,
                                                            NOTCH  };
  //double lfFilterVal[]={ 0 , 22 , 100 , 250, -1  };

  char filtStr[5][12]={"bypass","25kHz ","100kHz","250kHz","NOTCH "};
//  CSCMuxPath sigPath[] =  {MUX_SINGLE_P , MUX_SINGLE_N };
   // disconnect everything   
  long rangeIdx,filtIdx, sigPathIdx;
  double dcOffset;
  sigPathIdx = 0;
  double notchGain=1.0;

     inst()->mux()->connect(acpCh,SIGNAL_PATH_LF,MUX_SINGLE_P);
     inst()->mux()->connect(acpCh  , PMU_PATH , MUX_SINGLE_P);

     for ( filtIdx =0 ; filtIdx < 5 ;filtIdx++)
     {
         inst()->setAcpLfLowPassFilter(acpCh, lfFilter[filtIdx]);
          if( lfFilter[filtIdx] != NOTCH )
           {
              notchGain = 1.0;
           }
           else
           {
              notchGain = 2110.0/ 110.0;
           }

        for (rangeIdx = 0 ; rangeIdx < 4 ; rangeIdx ++)
        {
           inst()->setAcpLfRange(acpCh, ranges[rangeIdx] , SINGLE_ENDED);
           inst()->pmu()->setVForce(acpCh, pFSval[rangeIdx]/notchGain,15 V);
           inst()->pmu()->turnOn(acpCh);
           wait (20 ms );
           inst()->armAcp(acpCh,&acpWave);
            inst()->startAcp( acpCh);
           wait4Digitizer( acpCh );
          inst()->stopAcp(acpCh);


           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
           acpDspWave->ratiosMeas(9, NULL, NULL, NULL, NULL, NULL, &dcOffset ) ;
	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,pFSval[rangeIdx]);
           fail=displayDcData((mw_chIdx*2)+1,"LF ACP DC sPos",hdr,str   ,"V",4, pFSval[rangeIdx],dcOffset,100,100,50 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END


           inst()->pmu()->setVForce(acpCh, nFSval[rangeIdx]/notchGain,15 V);
           inst()->pmu()->turnOn(acpCh);
           wait (20 ms );
           inst()->armAcp(acpCh,&acpWave);
          inst()->startAcp( acpCh);
          wait4Digitizer( acpCh );
           inst()->stopAcp(acpCh);


           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,nFSval[rangeIdx]);
           fail=displayDcData((mw_chIdx*2)+1,"LF ACP DC    ",hdr,str   ,"V",4, nFSval[rangeIdx],dcOffset,100,100,50 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END


           inst()->pmu()->setVForce(acpCh, 0 V/notchGain ,15 V);
           inst()->pmu()->turnOn(acpCh);
	   wait (20 ms );
           inst()->armAcp(acpCh,&acpWave);
           inst()->startAcp( acpCh);
           wait4Digitizer( acpCh );
           inst()->stopAcp(acpCh);


           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
 	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] , 0.0 V);
           fail=displayDcData((mw_chIdx*2)+1,"LF ACP DC    ",hdr,str   ,"V",4, 0 V ,dcOffset,100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END


           inst()->pmu()->turnOff(acpCh);

         }
     }
   hdr = 0;


     inst()->mux()->connect(acpCh,SIGNAL_PATH_LF,MUX_SINGLE_N);
     inst()->mux()->connect(acpCh  , PMU_PATH , MUX_SINGLE_N);



     for ( filtIdx =0 ; filtIdx < 5 ;filtIdx++)
     {
         inst()->setAcpLfLowPassFilter(acpCh, lfFilter[filtIdx]);
            if( lfFilter[filtIdx] != NOTCH )
           {
              notchGain = 1.0;
           }
           else
           {
             notchGain = 2110.0/110.0;
            }

        for (rangeIdx = 0 ; rangeIdx < 4 ; rangeIdx ++)
        {
           inst()->setAcpLfRange(acpCh, ranges[rangeIdx] , SINGLE_ENDED);
           inst()->pmu()->setVForce(acpCh, pFSval[rangeIdx]/notchGain,15 V);
           inst()->pmu()->turnOn(acpCh);
           wait (20 ms );
           inst()->armAcp(acpCh,&acpWave);
           inst()->startAcp( acpCh);
           wait4Digitizer( acpCh );
           inst()->stopAcp(acpCh);

           
           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
 	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,pFSval[rangeIdx]);
           fail=displayDcData((mw_chIdx*2)+1,"LF ACP DC sNeg",hdr,str   ,"V",4, -pFSval[rangeIdx],dcOffset,100,100,50 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END


           inst()->pmu()->setVForce(acpCh, nFSval[rangeIdx]/notchGain,15 V);
           inst()->pmu()->turnOn(acpCh);
           wait (20 ms );
           inst()->armAcp(acpCh,&acpWave);
           inst()->startAcp( acpCh);
           wait4Digitizer( acpCh );
           inst()->stopAcp(acpCh);


           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
 	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,nFSval[rangeIdx]);
           fail=displayDcData((mw_chIdx*2)+1,"LF ACP DC sNeg",hdr,str   ,"V",4, -nFSval[rangeIdx],dcOffset,100,100,50 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END


           inst()->pmu()->setVForce(acpCh, 0 V/notchGain ,15 V);
           inst()->pmu()->turnOn(acpCh);
           wait (20 ms );
           inst()->armAcp(acpCh,&acpWave);
           inst()->startAcp( acpCh);
           wait4Digitizer( acpCh );
           inst()->stopAcp(acpCh);
          

           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
  	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] , 0.0 V);
           fail=displayDcData((mw_chIdx*2)+1,"LF ACP DC sNeg",hdr,str   ,"V",4, 0 V ,dcOffset,100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END


           inst()->pmu()->turnOff(acpCh);

         }
     }
   inst()->mux()->connect(acpCh  , PMU_PATH    , MUX_DISCONNECT);
   inst()->mux()->connect(acpCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->setAcpLfLowPassFilter(acpCh, lfFilter[0]); // NOTCH F_25_KHZ F_100_KHZ F_250_KHZ BYPASS
   return( result());





}




///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//static LF_AWGbaseLineTest LF_AWGbaseLineTest;



bool LF_AWGbaseLineTest::test()
{

   double freq;
   long divider;
//   char str[200];
   long awgCh,acpCh;
   double amplitude;
//   double fs;
//   double fsAdc,fData;
//   long bin;
   string wname;
   double defaultFrequ,mgtFreq;

   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());

   csc::UINT32 signals = sig();

   csc::UINT32 awgSignal = signals & 0xFFFFFF55;  // only AWG
   csc::UINT32 acpSignal = signals & 0xFFFFFFAA;  // only ACP

   awgCh =  awgSignal | (( acpSignal & 0xAA )>>1); // add  AWG if the depending ACP is selected
   acpCh =  acpSignal | (( awgSignal & 0x55 )<<1); // add  ACP if the depending AWG is selected 

   //------------------------------------------------------------------------------------
   //--------------------------------- power up DDS and LF_ADC    -----------------------
   //------------------------------------------------------------------------------------

   defaultFrequ = 570E6;
   if(brdVersion >=2)
   {
      defaultFrequ = 356E6;
   }
   mgtFreq = defaultFrequ * mgtMultiplier;




   //------------------------------------------------------------------------------------      
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------  
      
   inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DIFFERENTIAL);
     
   freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq
   divider = (long)(mgtFreq /freq +0.5 );
   freq *= divider ;                        // mgt freq
   freq = freq / (double)mgtMultiplier;
        
   inst()->dds()->setRefFrequency(sig(),CLOCK_1,freq);
   inst()->awg()->clock()->setClockDivider(awgCh,CLOCK_1,divider);
   inst()->awg()->clock()->setClockEnable(awgCh,true);  		
   inst()->awg()->setAwgLfClock(awgCh,true);  
   inst()->awg()->setAwgLfFilter(awgCh, F_1P4_KHZ); // F_1P4_KHZ F_5_KHZ F_10_KHZ F_25_KHZ F_110_KHZ BYPASS
   inst()->awg()->setAwgLfRange(awgCh,10 V );  // 10 V for optimum THD, 


   amplitude = 1 V;
   CSCMultiWaveSineWave sinWave("sin_wave");
   sinWave.setPath(LOW_FREQUENCY);	// set Path
   sinWave.setPhaseOffset( 0 );			// set Pahse Offset (setOffset is obsolete)	
   sinWave.setAmplitude(amplitude);				// set Amplitude
   inst()->armAwg(awgCh,&sinWave);
   inst()->awg()->stopAwg( awgCh );      // force 0V DC


   double baseP,baseN;
   
   baseP=   0 V;
   baseN = -0 V;
   
   inst()->awg()->setAwgLfBaseline(awgCh, baseP,  baseN );

   
   //------------------------------------------------------------------------------------      
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------  
   inst()->pmu()->linkFS(awgCh,  true );   
   inst()->pmu()->turnOff(awgCh);  
   inst()->pmu()->setForceMode(awgCh,IFVM );
   inst()->pmu()->setMultiple(awgCh, 100 );
   inst()->pmu()->setVClampPositive(awgCh,15 V) ;   
   inst()->pmu()->setVClampNegative(awgCh,- 5 V) ;   
   inst()->pmu()->setVMeasRange(awgCh,11,-4);
   inst()->mux()->connect(awgCh  , GND_SENSE , MUX_INTERN);
     
        
//////////////////////////////////////////////////////////////////////////////////////////////////////////        
   hdr = 0;
   double results[8];  

   inst()->mux()->connect(awgCh  , PMU_PATH , MUX_SINGLE_P);
   wait (10 ms );
   
   inst()->awg()->setAwgLfBaseline(awgCh, 0 V,  baseN );
   wait (10 ms );
   inst()->pmu()->trigger(sig());
   AWG_LOOP;
   inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
   displayDcData((mw_chIdx*2),"LF AWG baseline",hdr,"baseP  0 V","V",4,0,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
   LOOP_END;

   inst()->awg()->setAwgLfBaseline(awgCh, -4 V,  baseN );
   wait (10 ms );
   inst()->pmu()->trigger(sig());
   AWG_LOOP;
   inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
   displayDcData((mw_chIdx*2),"LF AWG baseline",hdr,"baseP -4 V","V",4,-4,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
   LOOP_END;

   inst()->awg()->setAwgLfBaseline(awgCh, 10 V,  baseN );
   wait (10 ms );
   inst()->pmu()->trigger(sig());
   AWG_LOOP;
   inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
   displayDcData((mw_chIdx*2),"LF AWG baseline",hdr,"baseP 10 V","V",4,10,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
   LOOP_END;
   
   inst()->awg()->setAwgLfBaseline(awgCh, 0 V,  baseN );
   wait (10 ms );
     
   inst()->mux()->connect(awgCh  , PMU_PATH , MUX_SINGLE_N);
   wait (10 ms );
      
   inst()->awg()->setAwgLfBaseline(awgCh, baseP,  0 V );
   wait (10 ms );
   inst()->pmu()->trigger(sig());
   AWG_LOOP;
   inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
   displayDcData((mw_chIdx*2),"LF AWG baseline",hdr,"baseN 0 V","V",4,0,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
   LOOP_END;
   
   inst()->awg()->setAwgLfBaseline(awgCh, baseP,  -4 V );
   wait (10 ms );
   inst()->pmu()->trigger(sig());
   AWG_LOOP;
   inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
   displayDcData((mw_chIdx*2),"LF AWG baseline",hdr,"baseN -4 V","V",4,-4,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
   LOOP_END;

   inst()->awg()->setAwgLfBaseline(awgCh, baseP,  10 V );
   wait (10 ms );
   inst()->pmu()->trigger(sig());
   AWG_LOOP;
   inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
   displayDcData((mw_chIdx*2),"LF AWG baseline",hdr,"baseN 10 V","V",4,10,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
   LOOP_END;
  
   
   
  
      //------------------------------------------------------------------------------------      
      //----------------------------------  LF AWG reset ------------------------------------------
      //------------------------------------------------------------------------------------         
    inst()->awg()->setAwgLfBaseline(awgCh, 0 V,  0 V );
    inst()->mux()->connect(awgCh  , PMU_PATH , MUX_DISCONNECT);
 
       inst()->mux()->connect(awgCh  , SIGNAL_PATH_LF , MUX_DISCONNECT);
   inst()->awg()->setAwgLfClock(awgCh,false);
   inst()->awg()->clock()->setClockEnable(awgCh,false);

   return( result());

 }    
   

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


//static HF_AWGbaseLineTest HF_AWGbaseLineTest;


bool HF_AWGbaseLineTest::test()
{
   
   double freq;
   long divider;
//   char str[200];
   long awgCh,acpCh;
   double amplitude;
//   double fs; 
//   double fsAdc,fData;
//   long bin;
   string wname;
   double defaultFrequ,mgtFreq;

   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());
   
   csc::UINT32 signals = sig();
   
   csc::UINT32 awgSignal = signals & 0xFFFFFF55;  // only AWG
   csc::UINT32 acpSignal = signals & 0xFFFFFFAA;  // only ACP
   
   awgCh =  awgSignal | (( acpSignal & 0xAA )>>1); // add  AWG if the depending ACP is selected
   acpCh =  acpSignal | (( awgSignal & 0x55 )<<1); // add  ACP if the depending AWG is selected 
   
   //------------------------------------------------------------------------------------      
   //--------------------------------- power up DDS and LF_ADC    -----------------------
   //------------------------------------------------------------------------------------  

   defaultFrequ = 570E6;
   if(brdVersion >=2)
   {
      defaultFrequ = 356E6;
   }
   mgtFreq = defaultFrequ * mgtMultiplier;
 
   
 
   

   
   //------------------------------------------------------------------------------------      
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------  
   inst()->pmu()->linkFS(awgCh,  true );   
   inst()->pmu()->turnOff(awgCh);  
   inst()->pmu()->setForceMode(awgCh,IFVM );

   inst()->pmu()->setMultiple(awgCh, 100 );
   inst()->pmu()->setVClampPositive(awgCh,15 V) ;   
   inst()->pmu()->setVClampNegative(awgCh,- 5 V) ;   
   inst()->pmu()->setVMeasRange(awgCh,11,-4);
   inst()->mux()->connect(awgCh  , GND_SENSE , MUX_INTERN);
     
        
   
    
   
    //------------------------------------------------------------------------------------      
   //--------------------------------- HF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------  
      
   inst()->mux()->connect(awgCh  , SIGNAL_PATH_HF , MUX_DIFFERENTIAL);
     
   freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq
   divider = (long)(mgtFreq /freq +0.5 );
   freq *= divider ;                        // mgt freq
   freq = freq / (double)mgtMultiplier;
        
   inst()->dds()->setRefFrequency(sig(),CLOCK_1,freq);
   inst()->awg()->clock()->setClockDivider(awgCh,CLOCK_1,divider);
   inst()->awg()->clock()->setClockEnable(awgCh,true);  		
   inst()->awg()->setAwgHfClock(awgCh,true);  
   inst()->awg()->setAwgHfFilter(awgCh, F_1P2_MHZ); // BYPASS F_1P2_MHZ F_12_MHZ F_50_MHZ
   inst()->awg()->setAwgHfRange(awgCh,3 V );  // 3 V for optimum THD, 

 
   amplitude = 1 V;
   CSCMultiWaveSineWave sinWaveHF("sin_waveHF");
   sinWaveHF.setPath(HIGH_FREQUENCY);	// set Path
   sinWaveHF.setPhaseOffset( 0 );			// set Pahse Offset (setOffset is obsolete)	
   sinWaveHF.setAmplitude(amplitude);				// set Amplitude
   inst()->armAwg(awgCh,&sinWaveHF);
   inst()->awg()->stopAwg( awgCh );      // force 0V DC


   double baseP,baseN;
   
   baseP=   0 V;
   baseN = -0 V;
   
   inst()->awg()->setAwgHfBaseline(awgCh, baseP,  baseN );

   
        
//////////////////////////////////////////////////////////////////////////////////////////////////////////        

//////////////////////////////////////////////////////////////////////////////////////////////////////////        
   hdr = 0;
   double results[8];  

   inst()->mux()->connect(awgCh  , PMU_PATH , MUX_SINGLE_P);
   wait (10 ms );
   
   inst()->awg()->setAwgHfBaseline(awgCh, 0 V,  baseN );
   wait (10 ms );
   inst()->pmu()->trigger(sig());
   AWG_LOOP;
   inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
   displayDcData((mw_chIdx*2),"HF AWG baseline",hdr,"baseP  0 V","V",4,0,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
   LOOP_END;

   inst()->awg()->setAwgHfBaseline(awgCh, -3 V,  baseN );
   wait (10 ms );
   inst()->pmu()->trigger(sig());
   AWG_LOOP;
   inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
   displayDcData((mw_chIdx*2),"HF AWG baseline",hdr,"baseP  -3 V","V",4,-3,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
   LOOP_END;

   inst()->awg()->setAwgHfBaseline(awgCh, 3 V,  baseN );
   wait (10 ms );
   inst()->pmu()->trigger(sig());
   AWG_LOOP;
   inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
   displayDcData((mw_chIdx*2),"HF AWG baseline",hdr,"baseP  3 V","V",4
,3,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
   LOOP_END;
   
   inst()->awg()->setAwgHfBaseline(awgCh, 0 V,  baseN );
   wait (10 ms );
     
   inst()->mux()->connect(awgCh  , PMU_PATH , MUX_SINGLE_N);
   wait (10 ms );
      
   inst()->awg()->setAwgHfBaseline(awgCh, baseP,  0 V );
   wait (10 ms );
   inst()->pmu()->trigger(sig());
   AWG_LOOP;
   inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
   displayDcData((mw_chIdx*2),"HF AWG baseline",hdr,"baseN  0 V","V",4,0,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
   LOOP_END;
   
   inst()->awg()->setAwgHfBaseline(awgCh, baseP,  -3 V );
   wait (10 ms );
   inst()->pmu()->trigger(sig());
   AWG_LOOP;
   inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
   displayDcData((mw_chIdx*2),"HF AWG baseline",hdr,"baseN  -3 V","V",4,-3,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
   LOOP_END;

   inst()->awg()->setAwgHfBaseline(awgCh, baseP,  3 V );
   wait (10 ms );
   inst()->pmu()->trigger(sig());
   AWG_LOOP;
   inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
   displayDcData((mw_chIdx*2),"HF AWG baseline",hdr,"baseN  3 V","V",4,3,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
   LOOP_END;
  
   
   
    inst()->awg()->setAwgHfBaseline(awgCh, baseP,  baseP );
    inst()->mux()->connect(awgCh  , PMU_PATH , MUX_DISCONNECT);
   
      //------------------------------------------------------------------------------------      
      //----------------------------------  HF AWG reset ------------------------------------------
      //------------------------------------------------------------------------------------         
   inst()->mux()->connect(awgCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);
   inst()->awg()->setAwgHfClock(awgCh,false);  
   inst()->awg()->clock()->setClockEnable(awgCh,false);  		

   
      return( result());

   
   
   }    
   


      






///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////




bool HF_ACPdcTest::test()
{

   double freq;
//   long divider, increment;
   char str[200];
   long awgCh,acpCh,allCh;
   long fail;
//   double amplitude;
//   double fs;
//   double fsAdc,fData;
//   long bin;
   string wname;

   awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
   acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
   allCh = awgCh | acpCh ;


   //------------------------------------------------------------------------------------
   //--------------------------------- LF ACP setup ----------------------------------------
   //------------------------------------------------------------------------------------


   freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq

   setClk( acpCh ,HIGH_FREQUENCY ,  100E6 , CLOCK_1 ,true);


     // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(HIGH_FREQUENCY);  	 // set Path
   acpWave.setLength(  1024 );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);




   //------------------------------------------------------------------------------------
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------
   inst()->pmu()->turnOff(acpCh);
   inst()->pmu()->linkFS(acpCh,  true );
   inst()->pmu()->setForceMode(acpCh,VFIM );
   inst()->pmu()->setMultiple(acpCh, 100 );
   inst()->pmu()->setVClampPositive(acpCh,15 V) ;
   inst()->pmu()->setVClampNegative(acpCh,- 5 V) ;
   inst()->pmu()->setVMeasRange(acpCh,11,-4);
   inst()->pmu()->setIMeasRange(acpCh,0.02 );
   inst()->mux()->connect(acpCh  , GND_SENSE , MUX_INTERN);

        
//////////////////////////////////////////////////////////////////////////////////////////////////////////
   hdr = 0;
//   double results[8];

   double ranges[]={3.0,1.0, 0.5 };
   double pFSval[]={3.0,1.0, 0.5 };
   double nFSval[]={-3.0,-1.0, -0.5 };


  CSCFilterSelections hfFilter[]= {    BYPASS,
                                       F_1P2_MHZ,
                                       F_12_MHZ,
                                       F_50_MHZ
				       };
  //double hfFilterVal[]={ 0 , 1.2 , 12 , 50  };

  char filtStr[4][12]={"BYP  ","1.2MHz ","12MHz","50MHz"};
//  CSCMuxPath sigPath[] =  {MUX_SINGLE_P , MUX_SINGLE_N };
   // disconnect everything
  long rangeIdx,filtIdx, sigPathIdx;
  double dcOffset;
  sigPathIdx = 0;
  double notchGain=1.0;

     inst()->mux()->connect(acpCh  , PMU_PATH , MUX_SINGLE_P);


     inst()->mux()->connect(acpCh,SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
     inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
     inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_500);
     inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );





     for ( filtIdx =0 ; filtIdx < 4 ;filtIdx++)
     {
         inst()->setAcpHfLowPassFilter(acpCh, hfFilter[filtIdx]);
        for (rangeIdx = 0 ; rangeIdx < 3 ; rangeIdx ++)
        {
           inst()->setAcpHfRange(acpCh, ranges[rangeIdx] , SINGLE_ENDED);
           inst()->pmu()->setVForce(acpCh, pFSval[rangeIdx],15 V);
           inst()->pmu()->turnOn(acpCh);
           wait (20 ms );
           inst()->armAcp(acpCh,&acpWave);
            inst()->startAcp( acpCh);
           wait4Digitizer( acpCh );
          inst()->stopAcp(acpCh);


           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
           acpDspWave->ratiosMeas(9, NULL, NULL, NULL, NULL, NULL, &dcOffset ) ;
	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,pFSval[rangeIdx]);
           fail=displayDcData((mw_chIdx*2)+1,"HF ACP DC sPos",hdr,str   ,"V",4, pFSval[rangeIdx],dcOffset,100,100,50 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END


           inst()->pmu()->setVForce(acpCh, nFSval[rangeIdx]/notchGain,15 V);
           inst()->pmu()->turnOn(acpCh);
           wait (20 ms );
           inst()->armAcp(acpCh,&acpWave);
           inst()->startAcp( acpCh);
           wait4Digitizer( acpCh );
           inst()->stopAcp(acpCh);


           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);

           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,nFSval[rangeIdx]);
           fail=displayDcData((mw_chIdx*2)+1,"HF ACP DC    ",hdr,str   ,"V",4, nFSval[rangeIdx],dcOffset,100,100,50 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END


           inst()->pmu()->setVForce(acpCh, 0 V/notchGain ,15 V);
           inst()->pmu()->turnOn(acpCh);
	   wait (20 ms );
           inst()->armAcp(acpCh,&acpWave);
           inst()->startAcp( acpCh);
           wait4Digitizer( acpCh );
           inst()->stopAcp(acpCh);


           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
 	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] , 0.0 V);
           fail=displayDcData((mw_chIdx*2)+1,"HF ACP DC    ",hdr,str   ,"V",4, 0 V ,dcOffset,100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END


           inst()->pmu()->turnOff(acpCh);

         }
     }
   hdr = 0;


     inst()->mux()->connect(acpCh  , PMU_PATH , MUX_SINGLE_N);

     inst()->mux()->connect(acpCh,SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
     inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_500);
     inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
     inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );


     for ( filtIdx =0 ; filtIdx < 4 ;filtIdx++)
     {
         inst()->setAcpHfLowPassFilter(acpCh, hfFilter[filtIdx]);
        for (rangeIdx = 0 ; rangeIdx < 3 ; rangeIdx ++)
        {
           inst()->setAcpHfRange(acpCh, ranges[rangeIdx] , SINGLE_ENDED);
           inst()->pmu()->setVForce(acpCh, pFSval[rangeIdx]/notchGain,15 V);
           inst()->pmu()->turnOn(acpCh);
           wait (20 ms );
           inst()->armAcp(acpCh,&acpWave);
           inst()->startAcp( acpCh);
           wait4Digitizer( acpCh );
           inst()->stopAcp(acpCh);


           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
 	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,pFSval[rangeIdx]);
           fail=displayDcData((mw_chIdx*2)+1,"HF ACP DC sNeg",hdr,str   ,"V",4, -pFSval[rangeIdx],dcOffset,100,100,50 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END


           inst()->pmu()->setVForce(acpCh, nFSval[rangeIdx]/notchGain,15 V);
           inst()->pmu()->turnOn(acpCh);
           wait (20 ms );
           inst()->armAcp(acpCh,&acpWave);
           inst()->startAcp( acpCh);
           wait4Digitizer( acpCh );
           inst()->stopAcp(acpCh);


           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
 	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,nFSval[rangeIdx]);
           fail=displayDcData((mw_chIdx*2)+1,"HF ACP DC sNeg",hdr,str   ,"V",4, -nFSval[rangeIdx],dcOffset,100,100,50 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END


           inst()->pmu()->setVForce(acpCh, 0 V/notchGain ,15 V);
           inst()->pmu()->turnOn(acpCh);
           wait (20 ms );
           inst()->armAcp(acpCh,&acpWave);
           inst()->startAcp( acpCh);
           wait4Digitizer( acpCh );
           inst()->stopAcp(acpCh);


           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
  	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] , 0.0 V);
           fail=displayDcData((mw_chIdx*2)+1,"HF ACP DC sNeg",hdr,str   ,"V",4, 0 V ,dcOffset,100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END


           inst()->pmu()->turnOff(acpCh);

         }
     }
   inst()->mux()->connect(acpCh  , PMU_PATH    , MUX_DISCONNECT);
   inst()->mux()->connect(acpCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);
    inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
     inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
     inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );

   inst()->setAcpHfLowPassFilter(acpCh, hfFilter[0]); // F_1P2_MHZ F_12_MHZ F_50_MHZ BYPASS
   return( result());





}














///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////




bool HF_ACPmaxRangeTest::test()
{

  // double freq;
//   long divider, increment;
 //  char str[200];
   long awgCh,acpCh,allCh;
//   long fail;
   long step;
//   double amplitude;
//   double fs;
//   double fsAdc,fData;
//   long bin;
   string wname;

   awgCh = ( sig()& 0xFFFFFF55 )  |  (( sig()& 0xAA )>>1);
   acpCh = ( sig()& 0xFFFFFFAA )  |  (( sig()& 0x55 )<<1);
   allCh = awgCh | acpCh ;


   //------------------------------------------------------------------------------------
   //--------------------------------- LF ACP setup ----------------------------------------
   //------------------------------------------------------------------------------------
   setClk( acpCh ,HIGH_FREQUENCY ,  100E6 , CLOCK_1 ,true);


     // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(HIGH_FREQUENCY);  	 // set Path
   acpWave.setLength(  1024 );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(acpCh,&acpWave);




   //------------------------------------------------------------------------------------
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------
   inst()->pmu()->turnOff(acpCh);
   inst()->pmu()->linkFS(acpCh,  true );
   inst()->pmu()->setForceMode(acpCh,VFIM );
   inst()->pmu()->setMultiple(acpCh, 100 );
   inst()->pmu()->setVClampPositive(acpCh,15 V) ;
   inst()->pmu()->setVClampNegative(acpCh,- 5 V) ;
   inst()->pmu()->setVMeasRange(acpCh,11,-4);
   inst()->pmu()->setIMeasRange(acpCh,0.02 );
   inst()->mux()->connect(acpCh  , GND_SENSE , MUX_INTERN);

        
//////////////////////////////////////////////////////////////////////////////////////////////////////////
   hdr = 0;
//   double results[8];

   double ranges[]={3.0,1.0, 0.5 };
   double pFSval[]={3.0,1.0, 0.5 };
  // double nFSval[]={-3.0,-1.0, -0.5 };

  CSCFilterSelections hfFilter[]= {    BYPASS,
                                       F_1P2_MHZ,
                                       F_12_MHZ,
                                       F_50_MHZ
				       };
  //double hfFilterVal[]={ 0 , 1.2 , 12 , 50  };

 // char filtStr[4][12]={"BYP  ","1.2MHz ","12MHz","50MHz"};
//  CSCMuxPath sigPath[] =  {MUX_SINGLE_P , MUX_SINGLE_N };
   // disconnect everything
  long rangeIdx,/*filtIdx,*/ sigPathIdx;
  double dcOffset;
  sigPathIdx = 0;
 // double notchGain=1.0;

     inst()->mux()->connect(acpCh  , PMU_PATH , MUX_SINGLE_P);


     inst()->mux()->connect(acpCh,SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
     inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
     inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_500);
     inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );





        inst()->setAcpHfLowPassFilter(acpCh, BYPASS); // F_1P2_MHZ F_12_MHZ F_50_MHZ BYPASS

        for (rangeIdx = 0 ; rangeIdx < 3 ; rangeIdx ++)
        {
          inst()->setAcpHfRange(acpCh, ranges[rangeIdx] , SINGLE_ENDED);
          inst()->pmu()->setVForce(acpCh, 0 V,15 V);
          inst()->pmu()->turnOn(acpCh);




          for( step=0;step<50; step++)
	  {
	    inst()->pmu()->setVForce(acpCh, pFSval[rangeIdx]+pFSval[rangeIdx]/200.0  * step    ,15 V);

            wait (20 ms );
             inst()->armAcp(acpCh,&acpWave);
            inst()->startAcp( acpCh);
             wait4Digitizer( acpCh );
            inst()->stopAcp(acpCh);


           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
           acpDspWave->ratiosMeas(9, NULL, NULL, NULL, NULL, NULL, &dcOffset ) ;
	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           cout << " HF ADC Range : " <<ranges[rangeIdx] << "\t PMU : " <<  pFSval[rangeIdx]+100 mV * step << "\tADC : " <<  dcOffset<<endl;
          LOOP_END
	  }




           inst()->pmu()->setVForce(acpCh, 0 V ,15 V);
            inst()->pmu()->turnOff(acpCh);

         }

       for (rangeIdx = 0 ; rangeIdx < 3 ; rangeIdx ++)
        {
          inst()->setAcpHfRange(acpCh, ranges[rangeIdx] , DIFFERENTIAL);
          inst()->pmu()->setVForce(acpCh, 0 V,15 V);
          inst()->pmu()->turnOn(acpCh);




          for( step=0;step<50; step++)
	  {
	    inst()->pmu()->setVForce(acpCh, pFSval[rangeIdx]+pFSval[rangeIdx]/200.0  * step    ,15 V);

            wait (20 ms );
             inst()->armAcp(acpCh,&acpWave);
            inst()->startAcp( acpCh);
             wait4Digitizer( acpCh );
            inst()->stopAcp(acpCh);


           ACP_LOOP(acpCh)
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
           acpDspWave->ratiosMeas(9, NULL, NULL, NULL, NULL, NULL, &dcOffset ) ;
	   acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );

           cout << " HF ADC Range : " <<ranges[rangeIdx] << "\t PMU : " <<  pFSval[rangeIdx]+100 mV * step << "\tADC : " <<  dcOffset<<endl;
          LOOP_END
	  }




           inst()->pmu()->setVForce(acpCh, 0 V ,15 V);
            inst()->pmu()->turnOff(acpCh);

         }




   inst()->mux()->connect(acpCh  , PMU_PATH    , MUX_DISCONNECT);
   inst()->mux()->connect(acpCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);
    inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
     inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
     inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );

   inst()->setAcpHfLowPassFilter(acpCh, hfFilter[0]); // F_1P2_MHZ F_12_MHZ F_50_MHZ BYPASS
   return( result());





}










///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////




bool HF_AWGBitTest::test()
{

//   double freq;
//   long divider, increment,n;
  // char str[200];
   long awgCh,acpCh,n;
//   double amplitude;
//   double fs;
//   double fsAdc,fData;
 //  long bin;
   string wname;
//   double mgtFreq;

//   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());

   csc::UINT32 signals = sig();

   csc::UINT32 awgSignal = signals & 0xFFFFFF55;  // only AWG
   csc::UINT32 acpSignal = signals & 0xFFFFFFAA;  // only ACP

   awgCh =  awgSignal | (( acpSignal & 0xAA )>>1); // add  AWG if the depending ACP is selected
   acpCh =  acpSignal | (( awgSignal & 0x55 )<<1); // add  ACP if the depending AWG is selected

   //------------------------------------------------------------------------------------
   //--------------------------------- power up DDS and LF_ADC    -----------------------
   //------------------------------------------------------------------------------------


   long N=64;

   DspWaveform *wf_pFS, *wf_nFS;
   string wfname;
   wfname = "LF_AWG_dcSignal";
   wf_pFS    = new DspWaveform(N, DspWaveform::wftRRect, wfname, true);	    //create time domain real wf
   wf_nFS    = new DspWaveform(N, DspWaveform::wftRRect, wfname, true);	    //create time domain real wf

   for( n=0;n<64;n++)
    {
        wf_pFS->setData(n, DspWaveform::wfcValue, 1 );
        wf_nFS->setData(n, DspWaveform::wfcValue, -1 );
    }
    CSCMultiWaveArbitraryWave  pFS("pFSwave");
    pFS.setDspWaveform(wf_pFS);
    pFS.setPath( HIGH_FREQUENCY);  	 // set Path
    pFS.setIncrement(1);	// 0 is 1 word
    pFS.setLoop( LOOP_FOREVER);	// loop forever
    pFS.setAmplitude( 2 V);				// set Amplitude
    inst()->awg()->memory()->loadWaveform(awgCh,&pFS);


    CSCMultiWaveArbitraryWave  nFS("nFSwave");
    nFS.setDspWaveform(wf_nFS);
    nFS.setDspWaveform(wf_pFS);
    nFS.setPath( HIGH_FREQUENCY);  	 // set Path
    nFS.setIncrement(1);	// 0 is 1 word
    nFS.setLoop( LOOP_FOREVER);	// loop forever
    nFS.setAmplitude( 2 V);				// set Amplitude
    inst()->awg()->memory()->loadWaveform(awgCh,&nFS);



   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup ----------------------------------------
   //------------------------------------------------------------------------------------  

   inst()->mux()->connect(awgCh  , SIGNAL_PATH_HF , MUX_DIFFERENTIAL);
   setClk( awgCh ,HIGH_FREQUENCY ,  100E6, CLOCK_1 ,true);
   wait (10 ms );

   pFS.setAmplitude(0 V);				// set Amplitude
   inst()->armAwg(awgCh,&pFS);
   inst()->awg()->stopAwg( awgCh );      // force 0V DC

   inst()->awg()->setAwgHfBaseline(awgCh, 0 V,  0 V );


   //------------------------------------------------------------------------------------      
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------
   inst()->pmu()->linkFS(awgCh,  true );   
   inst()->pmu()->turnOff(awgCh);
   inst()->pmu()->setForceMode(awgCh,IFVM );
   inst()->pmu()->setMultiple(awgCh, 64000 );
   inst()->pmu()->setVClampPositive(awgCh,15 V) ;
   inst()->pmu()->setVClampNegative(awgCh,- 5 V) ;   
   inst()->pmu()->setVMeasRange(awgCh,14,-4);
   inst()->mux()->connect(awgCh  , GND_SENSE , MUX_INTERN);

        
//////////////////////////////////////////////////////////////////////////////////////////////////////////
   hdr = 0;
   double results[8];

   //double ranges[]={4.4, 2.2 , 1.1 , 0.55 };
  // double pFSval[]={3.0, 2.0 , 1.0 , 0.50 };
   //double nFSval[]={-3.0, -2.0 , -1.0 , -0.50 };
   

    inst()->awg()->setAwgHfFilter(awgCh, F_1P2_MHZ); // BYPASS F_1P2_MHZ F_12_MHZ F_50_MHZ
    inst()->awg()->setAwgHfRange(awgCh,   2 V );  // 10 V for optimum THD,
    inst()->mux()->connect(awgCh  , PMU_PATH , MUX_SINGLE_P);


  long loopCnt;

  double voltage;


   voltage=-500 uV;
   pFS.setAmplitude( voltage);		// set Amplitude
   inst()->armAwg(awgCh,&pFS);
   wait (10 ms );
   inst()->startAwg(awgCh);
   wait (100 ms );
   inst()->pmu()->trigger(sig());
          AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
           displayDcData((mw_chIdx*2),"HF AWG DC pos",hdr,"first"   ,"mV",5, 0,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END;
          inst()->stopAwg(awgCh);


  for(loopCnt = 0; loopCnt<100 ; loopCnt++)
  {
   voltage +=10 uV;

   pFS.setAmplitude( voltage);		// set Amplitude
   inst()->armAwg(awgCh,&pFS);
   inst()->startAwg(awgCh);
   wait (100 ms );
   inst()->pmu()->trigger(sig());
   wait (100 ms );

          AWG_LOOP;
           inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
           displayDcData((mw_chIdx*2),"HF AWG DC pos",hdr,"second"   ,"mV",5, 0,results[mw_chIdx],100,100,20 mV,0,0,0,0,hdr2,0,module(),slot());
           LOOP_END;
          inst()->stopAwg(awgCh);

}




   inst()->mux()->connect(awgCh  , PMU_PATH    , MUX_DISCONNECT);
   inst()->mux()->connect(awgCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);

     return( result());



}













