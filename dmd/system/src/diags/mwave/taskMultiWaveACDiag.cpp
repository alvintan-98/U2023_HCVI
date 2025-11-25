#include <iostream>
#include <string>
#include <stdlib.h>
#include <cmath>

#include <taskMultiWaveDCDiag.h>
#include "PhxUtils.h"

#include "TestIDRegistry_chk.h"
static const int autoIncr_mw = -10;
static const int idStep_mw   = -autoIncr_mw;

static const double extra_wait = 0.002;

#define	AWG_SIG		setChannel( allAwgChannels())
#define	DIG_SIG		setChannel( allAcpChannels())
#define	ALL_SIG		setChannel( allChannels())




using namespace std;
using namespace csc;
using namespace CSC::DMD;

using namespace multiwave;
using namespace multiwave::alarm;
using namespace multiwave::cal;
using namespace multiwave::eeprom;





///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////   MultiWaveAC_HFTest    ///////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////




CSC::DMD::CSCRunStatus MultiWaveAC_HFTest::wait4Digitizer( signed int signals )
{
   CSCRunStatus status;
   signed int loopCnt=0;

   inst()->getAcpStatus(signals ,status);
   while ( status != READY  && loopCnt<2000 )
   {
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
      loopCnt++;
      inst()->getAcpStatus(signals ,status);
   }
   if( status != READY )
   {
      m_dlog->DLogTestMessage(0,"timeout runs = %d",loopCnt);
   }
   return status;
}


void MultiWaveAC_HFTest::setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 375E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      inst()->setAcpLfClock(signals,onOff);
   }

}


void MultiWaveAC_HFTest::setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 356E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      inst()->setAwgHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      inst()->setAwgLfClock(signals,onOff);
   }
}

void MultiWaveAC_HFTest::registerTask()
{
}

void MultiWaveAC_HFTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/BREAK", m_breakEnablePar);
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/STORE_WAVES", m_storeWavesPar);
}


bool MultiWaveAC_HFTest::test()   // test 210
{

   double  awgFreq,acpFreq;
   signed int awgBin,acpBin;
   char saveName[100];
   double SNR,SDR,SNDR,magFund,dcOffset;
   DspWaveform *acpDspWave;
   CSC::DMD::CSCMuxPath connectionMode=MUX_LOOP_BACK;
   
	const char *testName = "HF AC sine loopback";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;	

   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());

   bool localFail;

	bool breakEnable = false;
	char breakMessageSrt[2000];
	char breakMessageTest[2000];
	char breakMessageLine[2000];
	char breakMessageSetup[2000];
	char breakMessageResults[2000];
	char breakMessageConnection[2000];
	
    DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);
	if(m_breakEnablePar)
	{
		breakEnable =true;
	}

    //cout << "EXTERN_AC_LOOP_BACK  ="<<m_extAcLoopBackPar<<endl;
    DiagSupportLib::GetCharParameter("EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
    if(m_extAcLoopBackPar )
    {
    	connectionMode =MUX_DIFFERENTIAL;
    }
    else
    {
    	connectionMode =MUX_LOOP_BACK;
    }
   

   //------------------------------------------------------------------------------------
   //--------------------------------- AWG setup  100 KHz ---------------------------------
   //------------------------------------------------------------------------------------
   setChannel( allAwgChannels() );	// enable acp channels

   awgBin=1;
   awgFreq = 100E3/ (double)awgBin * 1024.0;
   setAwgClk( sig() ,HIGH_FREQUENCY ,  awgFreq, CLOCK_1 ,true);

   // wave setup
   CSCMultiWaveSineWave sinWave("sin_wave");
   sinWave.setPath(HIGH_FREQUENCY);	// set Path
   sinWave.setPhaseOffset( 0  );			// set Pahse Offset (setOffset is obsolete)
   sinWave.setIncrement(awgBin);					// set Increment2
   sinWave.setLoop(LOOP_FOREVER);	// loop forever
   sinWave.setAmplitude( 3.0 V);				// set Amplitude

   // These are debugging statements, leave here for future's reference
   //inst()->mux()->connect(sig(), GND_SENSE,		MUX_INTERN);
   //inst()->mux()->connect(sig(), CAL_BUS , 		MUX_DISCONNECT);
   //inst()->mux()->connect(sig(), PMU_PATH , 	MUX_DISCONNECT);
   //inst()->mux()->connect(sig(), SIGNAL_PATH_LF,MUX_DISCONNECT);
   //inst()->mux()->connect(sig(), SIGNAL_PATH_HF,MUX_DISCONNECT);

   inst()->mux()->connect(sig(), SIGNAL_PATH_HF, connectionMode);   //MUX_LOOP_BACK MUX_DIFFERENTIAL
   inst()->setAwgHfFilter(sig(), F_1P2_MHZ); //F_1P2_MHZ  BYPASS
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  10 ms ); // settling time for HW
   inst()->setAwgHfRange(sig(),3.3 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait );

   // For Unison only, If the gain is not set again, the wave form amplitude will be 0.0.
   inst()->awg()->setGain(sig(),sinWave.getPath(), sinWave.getAmplitude(), 1.0);

   inst()->armAwg(sig(),&sinWave);
   inst()->startAwg(sig());



   //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup          -----------------------------
   //------------------------------------------------------------------------------------
   setChannel( allAcpChannels() );	// enable acp channels

   acpBin=13;
   acpFreq = 100E3/ (double)acpBin * 1024.0 * 16.0;
   setAcpClk( sig() ,HIGH_FREQUENCY ,  acpFreq, CLOCK_2 ,true);

   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(HIGH_FREQUENCY);  	          // set Path
   acpWave.setLength(1024*16);
   acpWave.setIncrement(1);	                         // 0 is 1 word
   inst()->memory()->createWaveform(sig(),&acpWave);

   inst()->mux()->connect(sig(),SIGNAL_PATH_HF,connectionMode);  //MUX_LOOP_BACK MUX_DIFFERENTIAL
   inst()->setAcpHfLowPassFilter(sig(), F_12_MHZ);     //F_1P2MHZ  BYPASS F_50_MHZ F_12_MHZ
   inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_500);
   inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_500);
   inst()->setAcpHfInputTermination(sig(), DIFFERENTIAL );
   inst()->setAcpHfRange(sig(), 3 V, DIFFERENTIAL);

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms ); // settling time for HW

   ML_BEGIN;	 
   localFail = false;	 
   inst()->armAcp(sig(),&acpWave);
   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());

   ACP_LOOP
     inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();

    //SPR167977: the lower limits values of SNR,SDR,SNDR tests are reduced by 10dB while the upper limits remain unchanged.
    //           The lower limit is the value passed to expectValue parameter in displaydBDataOSI function.
    //          The upper limit is calculated using the following formula: vHiLimit = (expectValue) + ((fabs (expectValue) + fabs(4 * offsetAdj)))
    //          where offsetAdj is 5 to compensate the lower limit change. This change applies for all HF and LF Loopback tests where SPR167977 is referenced.
   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   localFail += displayDcDataOSI(testId,mw_chIdx,"HF 100KHz loop", "AWG 4V ACP 3V diff HIZ fund ",U_V, 6.0 V  , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId + idStep_mw,mw_chIdx,"HF 100KHz loop", "AWG 4V ACP 3V diff HIZ offs ",U_mV,  0 mV , dcOffset,100,100,10 mV,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 2 * idStep_mw,mw_chIdx,"HF 100KHz loop", "AWG 4V ACP 3V diff HIZ SNR  ",U_dB, 57 dB , SNR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 3 * idStep_mw,mw_chIdx,"HF 100KHz loop", "AWG 4V ACP 3V diff HIZ SDR  ",U_dB, 67 dB , SDR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 4 * idStep_mw,mw_chIdx,"HF 100KHz loop", "AWG 4V ACP 3V diff HIZ SNDR ",U_dB, 56 dB , SNDR    ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

   DiagSupportLib::GetCharParameter("STORE_WAVES", m_storeWavesPar);
   if( m_storeWavesPar)
   {
      sprintf(saveName,"HF_lb_100KHz_4V_3V_diffHIZ_CH%d",(int)mw_chIdx);
      acpDspWave->setName(saveName);
      sprintf(saveName,"./HF_lb_100KHz_4V_3V_diffHIZ_CH%d",(int)mw_chIdx);
      acpDspWave->writeAwavFile(saveName);
   }
   
		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF 100KHz sine loop -> AWG 4V ACP 3V diff HIZ\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			if(connectionMode == MUX_DIFFERENTIAL)
				sprintf(breakMessageConnection,"Connection: HF AWG -> HF ACP, DIFFERENTIAL\n");
			else
				sprintf(breakMessageConnection,"Connection: HF AWG -> HF ACP, LOOP_BACK\n");
			sprintf(breakMessageSetup,     "Setup     :\tMeasurement results of CH%u\n",mw_chIdx);
			sprintf(breakMessageResults,   "Results   :\tfund=%fV, offs=%fmV, SNR=%fdb, SDR=%fdb, SNDR=%fdb",magFund,dcOffset*1000,SNR,SDR,SNDR);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}

   LOOP_END
   ML_END(localFail);

      setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->stopAwg( sig());



   //------------------------------------------------------------------------------------
   //--------------------------------- AWG setup  1 MHz ---------------------------------
   //------------------------------------------------------------------------------------
   setChannel( allAwgChannels() );	// enable acp channels

   awgBin = 5;
   awgFreq = 1E6/ (double)awgBin * 1024.0;
   setAwgClk( sig() ,HIGH_FREQUENCY ,  awgFreq, CLOCK_1 ,true);

   sinWave.setIncrement(awgBin);					// set Increment
   sinWave.setAmplitude( 2.0 V);				// set Amplitude2

   inst()->setAwgHfFilter(sig(), F_1P2_MHZ); //F_1P2_MHZ  BYPASS
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait); // settling time for HW
   inst()->setAwgHfRange(sig(),2 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);

   // For Unison only, If the gain is not set again, the wave form amplitude will be 0.0.
   inst()->awg()->setGain(sig(),sinWave.getPath(), sinWave.getAmplitude(), 1.0);

   inst()->armAwg(sig(),&sinWave);
   inst()->startAwg(sig());

   //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup          -----------------------------
   //------------------------------------------------------------------------------------
   setChannel( allAcpChannels() );	// enable acp channels

   acpBin=137;
   acpFreq = 1E6/ (double)acpBin * 1024.0 * 16.0;
   setAcpClk( sig() ,HIGH_FREQUENCY ,  acpFreq, CLOCK_2 ,true);
   inst()->setAcpHfLowPassFilter(sig(), F_12_MHZ);     //F_1P2MHZ  BYPASS F_50_MHZ F_12_MHZ
   inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_50);
   inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_50);
   inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED ); //DIFFERENTIAL SINGLE_ENDED
   inst()->setAcpHfRange(sig(), 1 V, DIFFERENTIAL);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);


   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms ); // settling time for HW

   // Reserve some space for future expansion
   testId = testId + 10 * idStep_mw;
   ML_BEGIN;	 
   localFail = false;	 
   inst()->armAcp(sig(),&acpWave);
   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 2 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());

   ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();

    //SPR167977
   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   localFail += displayDcDataOSI(testId,mw_chIdx,"HF 1MHz loop", "AWG 2V ACP 1V diff 50R fund ",U_V, 1.9 V  , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId + idStep_mw,mw_chIdx,"HF 1MHz loop", "AWG 2V ACP 1V diff 50R offs ",U_mV,  0 mV , dcOffset,100,100,10 mV,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 2 * idStep_mw,mw_chIdx,"HF 1MHz loop", "AWG 2V ACP 1V diff 50R SNR  ",U_dB, 57 dB , SNR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 3 * idStep_mw,mw_chIdx,"HF 1MHz loop", "AWG 2V ACP 1V diff 50R SDR  ",U_dB, 68 dB , SDR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 4 * idStep_mw,mw_chIdx,"HF 1MHz loop", "AWG 2V ACP 1V diff 50R SNDR ",U_dB, 56 dB , SNDR    ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

   DiagSupportLib::GetCharParameter("STORE_WAVES", m_storeWavesPar);
   if( m_storeWavesPar)
   {
      sprintf(saveName,"HF_lb_1MHz_2V_1V_diff50R_CH%d",(int)mw_chIdx);
      acpDspWave->setName(saveName);
      sprintf(saveName,"./HF_lb_1MHz_2V_1V_diff50R_CH%d",(int)mw_chIdx);
      acpDspWave->writeAwavFile(saveName);
   }
   
		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF 1MHz sine loop -> AWG 2V ACP 1V diff 50R\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			if(connectionMode == MUX_DIFFERENTIAL)
				sprintf(breakMessageConnection,"Connection: HF AWG -> HF ACP, DIFFERENTIAL\n");
			else
				sprintf(breakMessageConnection,"Connection: HF AWG -> HF ACP, LOOP_BACK\n");
			sprintf(breakMessageSetup,     "Setup     :\tMeasurement results of CH%u\n",mw_chIdx);
			sprintf(breakMessageResults,   "Results   :\tfund=%fV, offs=%fmV, SNR=%fdb, SDR=%fdb, SNDR=%fdb",magFund,dcOffset*1000,SNR,SDR,SNDR);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}

   LOOP_END;
   ML_END(localFail);

   setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->stopAwg( sig());



   //------------------------------------------------------------------------------------
   //--------------------------------- AWG setup  10 MHz ---------------------------------
   //------------------------------------------------------------------------------------
   setChannel( allAwgChannels() );	// enable acp channels

   awgBin = 33;
   awgFreq = 10E6/ (double)awgBin * 1024.0;
   setAwgClk( sig() ,HIGH_FREQUENCY ,  awgFreq, CLOCK_1 ,true);

   sinWave.setIncrement(awgBin);					// set Increment2
   sinWave.setAmplitude( 1.0 V);				// set Amplitude

   inst()->setAwgHfFilter(sig(), F_12_MHZ); //F_1P2_MHZ  BYPASS
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait); // settling time for HW
   inst()->setAwgHfRange(sig(),1 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);

   // For Unison only, If the gain is not set again, the wave form amplitude will be 0.0.
   inst()->awg()->setGain(sig(),sinWave.getPath(), sinWave.getAmplitude(), 1.0);

   inst()->armAwg(sig(),&sinWave);
   inst()->startAwg(sig());

   //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup          -----------------------------
   //------------------------------------------------------------------------------------
   setChannel( allAcpChannels() );	// enable acp channels

   acpBin=1261;
   acpFreq = 10E6/ (double)acpBin * 1024.0 * 16.0;
   setAcpClk( sig() ,HIGH_FREQUENCY ,  acpFreq, CLOCK_2 ,true);
   inst()->setAcpHfLowPassFilter(sig(), F_50_MHZ);     //F_1P2MHZ  BYPASS F_50_MHZ F_12_MHZ
   inst()->setAcpHfRange(sig(), 0.5, DIFFERENTIAL);

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms ); // settling time for HW

   testId = testId + idStep_mw * 10;
   ML_BEGIN;	 
   localFail = false;	 
   inst()->armAcp(sig(),&acpWave);
   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());

   ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();

    //SPR167977
   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   localFail += displayDcDataOSI(testId,mw_chIdx,"HF 10MHz loop", "AWG 1V ACP 0V5 diff 50R fund ",U_V, 0.9 V  , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId + idStep_mw,mw_chIdx,"HF 10MHz loop", "AWG 1V ACP 0V5 diff 50R offs ",U_mV,  0 mV , dcOffset,100,100,10 mV,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 2 * idStep_mw,mw_chIdx,"HF 10MHz loop", "AWG 1V ACP 0V5 diff 50R SNR  ",U_dB, 45 dB , SNR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 3 * idStep_mw,mw_chIdx,"HF 10MHz loop", "AWG 1V ACP 0V5 diff 50R SDR  ",U_dB, 58 dB , SDR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 4 * idStep_mw,mw_chIdx,"HF 10MHz loop", "AWG 1V ACP 0V5 diff 50R SNDR ",U_dB, 44 dB , SNDR    ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

   DiagSupportLib::GetCharParameter("STORE_WAVES", m_storeWavesPar);
   if( m_storeWavesPar)
   {
      sprintf(saveName,"HF_lb_10MHz_1V_0V5_diff50R_CH%d",(int)mw_chIdx);
      acpDspWave->setName(saveName);
      sprintf(saveName,"./HF_lb_10MHz_1V_0V5_diff50R_CH%d",(int)mw_chIdx);
      acpDspWave->writeAwavFile(saveName);
   }
   
		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF 10MHz sine loop -> AWG 1V ACP 0V5 diff 50R\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			if(connectionMode == MUX_DIFFERENTIAL)
				sprintf(breakMessageConnection,"Connection: HF AWG -> HF ACP, DIFFERENTIAL\n");
			else
				sprintf(breakMessageConnection,"Connection: HF AWG -> HF ACP, LOOP_BACK\n");
			sprintf(breakMessageSetup,     "Setup     :\tMeasurement results of CH%u\n",mw_chIdx);
			sprintf(breakMessageResults,   "Results   :\tfund=%fV, offs=%fmV, SNR=%fdb, SDR=%fdb, SNDR=%fdb",magFund,dcOffset*1000,SNR,SDR,SNDR);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}

   LOOP_END
   ML_END(localFail);

      setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->stopAwg( sig());


   setChannel( allAcpChannels() );	// enable acp channels
//   setAcpClk( sig() ,HIGH_FREQUENCY ,  acpFreq, CLOCK_2 ,false);


   //------------------------------------------------------------------------------------
   //--------------------------------- AWG setup  50 MHz ---------------------------------
   //------------------------------------------------------------------------------------
   setChannel( allAwgChannels() );	// enable acp channels

     awgBin *=4;
//   awgBin = 137;   if( m_storeWavesPar)
//   awgBinn = 136;
//   awgFreq = 40E6/ (double)awgBin * 1024.0;
//   setAwgClk( sig() ,HIGH_FREQUENCY ,  awgFreq, CLOCK_1 ,true);

   sinWave.setIncrement(awgBin);					// set Increment
   sinWave.setAmplitude( 0.5 V);				// set Amplitude

   inst()->setAwgHfFilter(sig(), F_100_MHZ); //F_1P2_MHZ  BYPASS F_100_MHZ
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait); // settling time for HW
   inst()->setAwgHfRange(sig(),0.5 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);

   // For Unison only, If the gain is not set again, the wave form amplitude will be 0.0.
   inst()->awg()->setGain(sig(),sinWave.getPath(), sinWave.getAmplitude(), 1.0);

   inst()->armAwg(sig(),&sinWave);
   inst()->startAwg(sig());

   //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup          -----------------------------
   //------------------------------------------------------------------------------------
   setChannel( allAcpChannels() );	// enable acp channels

//   acpBin=5041;  // pass
   acpBin=6527;   // fail
//   bin=5041;   // try
   acpFreq = 40E6/ (double)acpBin * 1024.0 * 16.0;
//   setAcpClk( sig() ,HIGH_FREQUENCY ,  acpFreq, CLOCK_2 ,true);
   inst()->setAcpHfLowPassFilter(sig(), CSC::DMD::BYPASS);     //F_1P2MHZ  BYPASS F_50_MHZ F_12_MHZ
   inst()->setAcpHfRange(sig(), 0.5, DIFFERENTIAL);

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms); // settling time for HW

   testId = testId + idStep_mw * 10;
   ML_BEGIN;	 
   localFail = false;	 
   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms); // settling time for HW
   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());

   ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   acpDspWave = acpWave.getDspWaveform();


   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   if( brdVersion <=6)
       {
          localFail += displayDcDataOSI(testId,mw_chIdx,"HF 40MHz loop", "AWG 0V5 ACP 0V5 diff 50R fund ",U_V, 0.285 V  , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
        }
        else
        {
           localFail += displayDcDataOSI(testId,mw_chIdx,"HF 40MHz loop", "AWG 0V5 ACP 0V5 diff 50R fund ",U_V, 0.400 V  , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

        }
        
    //SPR167977
   localFail += displayDcDataOSI(testId + idStep_mw,mw_chIdx,"HF 40MHz loop", "AWG 0V5 ACP 0V5 diff 50R offs ",U_mV,  0 mV , dcOffset,100,100,10 mV,  1.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 2 * idStep_mw,mw_chIdx,"HF 40MHz loop", "AWG 0V5 ACP 0V5 diff 50R SNR  ",U_dB, 33 dB , SNR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   // SPR 145126: Modify the lower limit from 55dB to 50dB
   localFail += displaydBDataOSI(testId + 3 * idStep_mw,mw_chIdx,"HF 40MHz loop", "AWG 0V5 ACP 0V5 diff 50R SDR  ",U_dB, 40 dB , SDR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 4 * idStep_mw,mw_chIdx,"HF 40MHz loop", "AWG 0V5 ACP 0V5 diff 50R SNDR ",U_dB, 32 dB , SNDR    ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
 

   DiagSupportLib::GetCharParameter("STORE_WAVES", m_storeWavesPar);
   if( m_storeWavesPar)
   {
      sprintf(saveName,"HF_lb_40MHz_0V5_0V5_diff50R_CH%d",(int)mw_chIdx);
      acpDspWave->setName(saveName);
      sprintf(saveName,"./HF_lb_40MHz_0V5_0V5_diff50R_CH%d",(int)mw_chIdx);
      acpDspWave->writeAwavFile(saveName);
   }
   
		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HHF 40MHz sine loop -> AWG 0V5 ACP 0V5 diff 50R\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			if(connectionMode == MUX_DIFFERENTIAL)
				sprintf(breakMessageConnection,"Connection: HF AWG -> HF ACP, DIFFERENTIAL\n");
			else
				sprintf(breakMessageConnection,"Connection: HF AWG -> HF ACP, LOOP_BACK\n");
			sprintf(breakMessageSetup,     "Setup     :\tMeasurement results of CH%u\n",mw_chIdx);
			sprintf(breakMessageResults,   "Results   :\tfund=%fV, offs=%fmV, SNR=%fdb, SDR=%fdb, SNDR=%fdb",magFund,dcOffset*1000,SNR,SDR,SNDR);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}

   LOOP_END
   ML_END(localFail);

      setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->stopAwg( sig());



   //------------------------------------------------------------------------------------
   //--------------------------------- reset -----------------------------
   //------------------------------------------------------------------------------------

   setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->stopAwg( sig());

   setChannel( allChannels() );	// enable acp channels
   inst()->mux()->connect(sig(),SIGNAL_PATH_HF,MUX_DISCONNECT);

   return( result());

}











///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////   MultiWaveAC_LFTest       ///////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////





CSC::DMD::CSCRunStatus MultiWaveAC_LFTest::wait4Digitizer( signed int signals )
{
   CSCRunStatus status;
   signed int loopCnt=0;

   inst()->getAcpStatus(signals ,status);
   while ( status != READY  && loopCnt<2000 )
   {
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
      loopCnt++;
      inst()->getAcpStatus(signals ,status);
   }
   if( status != READY )
   {
      m_dlog->DLogTestMessage(0,"timeout runs = %d",loopCnt);
   }
   return status;
}


void MultiWaveAC_LFTest::setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 374E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      inst()->setAcpLfClock(signals,onOff);
   }
}


void MultiWaveAC_LFTest::setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 375E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      inst()->setAwgHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      inst()->setAwgLfClock(signals,onOff);
   }
}

void MultiWaveAC_LFTest::registerTask()
{
}


void MultiWaveAC_LFTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/BREAK", m_breakEnablePar);
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/STORE_WAVES", m_storeWavesPar);
}

bool MultiWaveAC_LFTest::test()  	// test 220
{

   double freq;
   char str[200],saveName[200];
   double amplitude;
   double fsAdc,fData;
   signed int bin,N;
   string wname;
   double awgFreq,acpFreq;
   CSC::DMD::CSCMuxPath connectionMode;
   	const char *testName = "LF AC sine loopback";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;	
   bool localFail;
   m_storeWavesPar=1;
	bool breakEnable = false;
	char breakMessageSrt[2000];
	char breakMessageTest[2000];
	char breakMessageLine[2000];
	char breakMessageSetup[2000];
	char breakMessageResults[2000];
	char breakMessageConnection[2000];
	
    DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);

	if(m_breakEnablePar)
	{
		breakEnable =true;
	}

    //cout << "EXTERN_AC_LOOP_BACK  ="<<m_extAcLoopBackPar<<endl;
    DiagSupportLib::GetCharParameter("EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
    if(m_extAcLoopBackPar )
    {
    	connectionMode =MUX_DIFFERENTIAL;
    }
    else
    {
    	connectionMode =MUX_LOOP_BACK;
    }
   
    DiagSupportLib::GetCharParameter("STORE_WAVES", m_storeWavesPar);
    if (m_storeWavesPar > 0)
    {
    	m_storeWavesPar = 1;
    }


   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup  1 KHz  -----------------------------
   //------------------------------------------------------------------------------------

   setChannel( allAwgChannels() );	// enable acp channels

   freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq
   setAwgClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);
   double range;
   range = 10.0;
   inst()->awg()->setAwgLfFilter(sig(), F_1P4_KHZ);     // F_1_KHZ,BYPASS
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->awg()->setAwgLfRange(sig(),range);  // 10 V for optimum THD,
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);

   // These are debugging statements, leave here for future's reference
   //inst()->mux()->connect(sig(), GND_SENSE,		MUX_INTERN);
   //inst()->mux()->connect(sig(), CAL_BUS , 		MUX_DISCONNECT);
   //inst()->mux()->connect(sig(), PMU_PATH , 	MUX_DISCONNECT);
   //inst()->mux()->connect(sig(), SIGNAL_PATH_LF,MUX_DISCONNECT);
   //inst()->mux()->connect(sig(), SIGNAL_PATH_HF,MUX_DISCONNECT);

   inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , connectionMode );// MUX_DIFFERENTIAL MUX_LOOP_BACK

   amplitude = 7.5 V;
   CSCMultiWaveSineWave sinWave("sin_wave");
   sinWave.setPath(LOW_FREQUENCY);	// set Path
   sinWave.setPhaseOffset( M_PI / 2.0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setPhaseOffset(0);			// set Pahse Offset (setOffset is obsolete)
   sinWave.setIncrement(2);					// set Increment
   sinWave.setLoop(LOOP_FOREVER);	// loop forever
   sinWave.setAmplitude(amplitude);				// set Amplitude

   // For Unison only, If the gain is not set again, the wave form amplitude will be 0.0.
   inst()->awg()->setGain(sig(),sinWave.getPath(), sinWave.getAmplitude(), 1.0);

   inst()->armAwg(sig(),&sinWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1000 us );
   inst()->awg()->startAwg( sig() );

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup ----------------------------------------
   //------------------------------------------------------------------------------------
   setChannel( allAcpChannels() );	// enable acp channels

   N=4096;

   fsAdc=20E6 ;   // max ADC clock frequency
   fData= fsAdc / 256.0; // osr = DIV64
   bin = ( signed int)(  ( 1E3 / ( fData /  (double)N  )) +1.0);
   if( bin |1 ) bin +=1;
   fData = 1E3 / ( double)bin *  (double)N;
   freq = fData * 256.0;

   setAcpClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_2 ,true);   // *2.0 weil clock divider auf ADC deactiviert !!!



   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(LOW_FREQUENCY);  	 // set Path
   acpWave.setLength(  N );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(sig(),&acpWave);

   inst()->mux()->connect(sig(),SIGNAL_PATH_LF,connectionMode); // MUX_DIFFERENTIAL MUX_LOOP_BACK
   inst()->setAcpLfLowPassFilter(sig(), F_25_KHZ);     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_BYPASS
   inst()->setAcpLfRange(sig(), 10 V, DIFFERENTIAL);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->setAcpLfOSRMode(sig(), 256,  FULLY_FILTERED );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );


//   char saveName[100];
   double SNR,SDR,SNDR,magFund,dcOffset;
   double fundArr[8];


   ML_BEGIN;	 
   localFail = false;	 
   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());

   ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   DiagSupportLib::GetCharParameter("STORE_WAVES", m_storeWavesPar);
   if ( m_storeWavesPar )
   {
      sprintf(saveName,"LF_lb_1KHz_10VR_diff_CH%d",(int)mw_chIdx);
      acpDspWave->setName(saveName);

      sprintf(str,"./LF_lb_1KHz_10VR_diff_CH%d",(int)mw_chIdx);
      acpDspWave->writeAwavFile(str);
   }
   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   fundArr[mw_chIdx] =magFund;
    //SPR167977
   localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG->ACP sin", "1kHz mag fund  ",U_V,   15 V , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId + idStep_mw,mw_chIdx,"LF AWG->ACP sin", "1kHz DC offs   ",U_mV,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 2 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "1kHz SNR       ",U_dB, 85 dB , SNR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 3 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "1kHz SDR       ",U_dB, 80 dB , SDR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 4 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "1kHz SNDR      ",U_dB, 78 dB , SNDR    ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());


		if( breakEnable )
		{
			sprintf(breakMessageTest,      "LF AWG->ACP sine loop -> 1kHz\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			if(connectionMode == MUX_DIFFERENTIAL)
				sprintf(breakMessageConnection,"Connection: LF AWG -> LF ACP, DIFFERENTIAL\n");
			else
				sprintf(breakMessageConnection,"Connection: LF AWG -> LF ACP, LOOP_BACK\n");
			sprintf(breakMessageSetup,     "Setup     :\tMeasurement results of CH%u\n",mw_chIdx);
			sprintf(breakMessageResults,   "Results   :\tfund=%fV, offs=%fmV, SNR=%fdb, SDR=%fdb, SNDR=%fdb",magFund,dcOffset*1000,SNR,SDR,SNDR);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
   LOOP_END
   ML_END(localFail);





      //------------------------------------------------------------------------------------
      //----------------------------------  NOTCH test ------------------------------------------
      //------------------------------------------------------------------------------------
   inst()->setAcpLfLowPassFilter(sig(), NOTCH);     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_BYPASS

   testId = testId + idStep_mw * 10;
   ML_BEGIN;	 
   localFail = false;	 
   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   inst()->startAcp( sig());
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());


   DspWaveform *wf_td, *wf_fd_p, *wf_fd_cr,*wf_fd_p2;
   string wfname;
   wfname = "LHF_Notch";
   wf_fd_p  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, true);	    //create polar wf
   wf_fd_p2  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, true);	    //create polar wf

   wf_fd_cr = new DspWaveform(N/2+1, DspWaveform::wftCRect, wfname, true);      //create complex rectangular wf
   wf_td    = new DspWaveform(N, DspWaveform::wftRRect, wfname, false);	        //create time domain real wf



   ACP_LOOP
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   DiagSupportLib::GetCharParameter("STORE_WAVES", m_storeWavesPar);
   if( m_storeWavesPar)
   {
      sprintf(saveName,"LF_lb_1KHz_10VR_NOTCH_diff_CH%d_",(int)(mw_chIdx));
      acpDspWave->setName(saveName);

      sprintf(str,"./LF_lb_1KHz_10VR_NOTCH_diff_CH%d",(int)mw_chIdx);
      acpDspWave->writeAwavFile(str);
   }


   acpDspWave->div(19.1818, &wf_td);
   wf_td->fft(&wf_fd_cr);
   wf_fd_cr->crect2polar(&wf_fd_p);
   wf_fd_p->setData(54, DspWaveform::wfcMag, fundArr[mw_chIdx] / 2.0 );	//clear signal in polar wf
   wf_fd_p->polar2crect(&wf_fd_cr);
   wf_fd_cr->ifft(false, &acpDspWave);	                       //IFFT to get sine wave

   if( m_storeWavesPar)
   {
      acpDspWave->writeAwavFile("./newNotch.awav");
      wf_fd_p->writeAwavFile("./polar.awav");
   }
   
    //SPR167977
   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG->ACP sin", "1kHz NOTCH mag fund  ",U_V,   15 V , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId + idStep_mw,mw_chIdx,"LF AWG->ACP sin", "1kHz NOTCH DC offs   ",U_mV,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 2 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "1kHz NOTCH SNR       ",U_dB, 85 dB , SNR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 3 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "1kHz NOTCH SDR       ",U_dB, 80 dB , SDR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 4 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "1kHz NOTCH SNDR      ",U_dB, 78 dB , SNDR    ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

   LOOP_END

   delete wf_td;
   delete wf_fd_p;
   delete wf_fd_cr;
   delete wf_fd_p2;

   ML_END(localFail);


      setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->stopAwg( sig());




   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup  5 KHz  -----------------------------
   //------------------------------------------------------------------------------------

   setChannel( allAwgChannels() );	// enable acp channels

   bin = 7;
   awgFreq = 5E3/ (double)bin * 1024.0;
   setAwgClk( sig() ,LOW_FREQUENCY ,  awgFreq * 32.0, CLOCK_1 ,true);

   inst()->awg()->setAwgLfFilter(sig(), F_5_KHZ);     // F_1_KHZ,BYPASS
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->awg()->setAwgLfRange(sig(), 5 V);  // 10 V for optimum THD,
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);

   sinWave.setIncrement(bin);					// set Increment
   sinWave.setAmplitude(3.5 V);				// set Amplitude

   // For Unison only, If the gain is not set again, the wave form amplitude will be 0.0.
   inst()->awg()->setGain(sig(),sinWave.getPath(), sinWave.getAmplitude(), 1.0);

   inst()->armAwg(sig(),&sinWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1000 us );
   inst()->awg()->startAwg( sig() );

   //------------------------------------------------------------------------------------
   //--------------------------------- ACP setup ----------------------------------------
   //------------------------------------------------------------------------------------


   setChannel( allAcpChannels() );	// enable acp channels

   bin = 243;
   acpFreq = 5E3/ (double)bin * 4096.0;

   setAcpClk( sig() ,LOW_FREQUENCY ,  acpFreq * 256.0, CLOCK_2 ,true);   // *2.0 weil clock divider auf ADC deactiviert !!!

   inst()->setAcpLfLowPassFilter(sig(), F_25_KHZ);     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_BYPASS
   inst()->setAcpLfRange(sig(), 5 V, DIFFERENTIAL);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->setAcpLfOSRMode(sig(), 256,  FULLY_FILTERED );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);

   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly(slot(),  10 ms );

   testId = testId + idStep_mw * 10;
   ML_BEGIN;	 
   localFail = false;	 
   inst()->startAcp( sig());

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());


//   char saveName[100];


   ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   if( m_storeWavesPar)
   {
      sprintf(saveName,"LF_lb_5KHz_5VR_diff_CH%d_",(int)(mw_chIdx));
      acpDspWave->setName(saveName);

      sprintf(str,"./LF_lb_5KHz_5VR_diff_CH%d",(int)mw_chIdx );
      acpDspWave->writeAwavFile(str);
   }
   
    //SPR167977
   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG->ACP sin", "5kHz mag fund  ",U_V,   6 V , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId + idStep_mw,mw_chIdx,"LF AWG->ACP sin", "5kHz DC offs   ",U_mV,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 2 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "5kHz SNR       ",U_dB, 83 dB , SNR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 3 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "5kHz SDR       ",U_dB, 80 dB , SDR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 4 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "5kHz SNDR      ",U_dB, 78 dB , SNDR    ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "LF AWG->ACP sine loop -> 5kHz\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			if(connectionMode == MUX_DIFFERENTIAL)
				sprintf(breakMessageConnection,"Connection: LF AWG -> LF ACP, DIFFERENTIAL\n");
			else
				sprintf(breakMessageConnection,"Connection: LF AWG -> LF ACP, LOOP_BACK\n");
			sprintf(breakMessageSetup,     "Setup     :\tMeasurement results of CH%u\n",mw_chIdx);
			sprintf(breakMessageResults,   "Results   :\tfund=%fV, offs=%fmV, SNR=%fdb, SDR=%fdb, SNDR=%fdb",magFund,dcOffset*1000,SNR,SDR,SNDR);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
   LOOP_END
   ML_END(localFail);




      //------------------------------------------------------------------------------------
      //--------------------------------- LF AWG setup  10 KHz  ---------------------------
      //------------------------------------------------------------------------------------

      setChannel( allAwgChannels() );	// enable acp channels

   bin = 13;
   awgFreq = 10E3/ (double)bin * 1024.0;
   setAwgClk( sig() ,LOW_FREQUENCY ,  awgFreq * 32.0, CLOCK_1 ,true);

   inst()->awg()->setAwgLfFilter(sig(), F_10_KHZ);     // F_1_KHZ,BYPASS F_10_KHZ
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->awg()->setAwgLfRange(sig(), 2.5 V);  // 10 V for optimum THD,
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);

   sinWave.setIncrement(bin);					// set Increment
   sinWave.setAmplitude(2.0 V);				// set Amplitude

   // For Unison only, If the gain is not set again, the wave form amplitude will be 0.0.
   inst()->awg()->setGain(sig(),sinWave.getPath(), sinWave.getAmplitude(), 1.0);

   inst()->armAwg(sig(),&sinWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1000 us );
   inst()->awg()->startAwg( sig() );

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup ----------------------------------------
   //------------------------------------------------------------------------------------


   setChannel( allAcpChannels() );	// enable acp channels
   bin = 261;
   acpFreq = 10E3/ (double)bin * 4096.0;
   setAcpClk( sig() ,LOW_FREQUENCY ,  acpFreq * 128.0, CLOCK_2 ,true);   // *2.0 weil clock divider auf ADC deactiviert !!!

   inst()->setAcpLfLowPassFilter(sig(), F_100_KHZ);     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_BYPASS
   inst()->setAcpLfRange(sig(), 2.5 V, DIFFERENTIAL);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->setAcpLfOSRMode(sig(), 128,  FULLY_FILTERED );
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

   testId = testId + idStep_mw * 10;
   ML_BEGIN;	 
   localFail = false;	 
   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());


//   char saveName[100];


   ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   if( m_storeWavesPar)
   {
      sprintf(saveName,"LF_lb_10KHz_2V5R_diff_CH%d_",(int)mw_chIdx);
      acpDspWave->setName(saveName);

      sprintf(str,"./LF_lb_10KHz_2V5R_diff_CH%d",(int)mw_chIdx );
      acpDspWave->writeAwavFile(str);
   }
   
    //SPR167977
   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG->ACP sin", "10kHz mag fund  ",U_V,   3.5 V , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId + idStep_mw,mw_chIdx,"LF AWG->ACP sin", "10kHz DC offs   ",U_mV,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 2 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "10kHz SNR       ",U_dB, 80 dB , SNR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 3 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "10kHz SDR       ",U_dB, 77 dB , SDR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 4 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "10kHz SNDR      ",U_dB, 76 dB , SNDR    ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "LF AWG->ACP sine loop -> 10kHz\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			if(connectionMode == MUX_DIFFERENTIAL)
				sprintf(breakMessageConnection,"Connection: LF AWG -> LF ACP, DIFFERENTIAL\n");
			else
				sprintf(breakMessageConnection,"Connection: LF AWG -> LF ACP, LOOP_BACK\n");
			sprintf(breakMessageSetup,     "Setup     :\tMeasurement results of CH%u\n",mw_chIdx);
			sprintf(breakMessageResults,   "Results   :\tfund=%fV, offs=%fmV, SNR=%fdb, SDR=%fdb, SNDR=%fdb",magFund,dcOffset*1000,SNR,SDR,SNDR);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
   LOOP_END
   ML_END(localFail);



      //------------------------------------------------------------------------------------
      //--------------------------------- LF AWG setup  20 KHz  -----------------------------
      //------------------------------------------------------------------------------------

      setChannel( allAwgChannels() );	// enable acp channels

   bin = 25;
   awgFreq = 20E3/ (double)bin * 1024.0;
   setAwgClk( sig() ,LOW_FREQUENCY ,  awgFreq * 32.0, CLOCK_1 ,true);

   inst()->awg()->setAwgLfFilter(sig(), F_25_KHZ);     // F_1_KHZ,F_25_KHZ
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->awg()->setAwgLfRange(sig(), 1.25 V);  // 10 V for optimum THD,
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);

   sinWave.setIncrement(bin);					// set Increment
   sinWave.setAmplitude(1.0 V);				// set Amplitude

   // For Unison only, If the gain is not set again, the wave form amplitude will be 0.0.
   inst()->awg()->setGain(sig(),sinWave.getPath(), sinWave.getAmplitude(), 1.0);

   inst()->armAwg(sig(),&sinWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1000 us );
   inst()->awg()->startAwg( sig() );

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup ----------------------------------------
   //------------------------------------------------------------------------------------


   setChannel( allAcpChannels() );	// enable acp channels

   bin = 523;
   acpFreq = 20E3/ (double)bin * 4096.0;
   setAcpClk( sig() ,LOW_FREQUENCY ,  acpFreq * 128.0, CLOCK_2 ,true);   // *2.0 weil clock divider auf ADC deactiviert !!!

   inst()->setAcpLfLowPassFilter(sig(), F_100_KHZ);     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_BYPASS
   inst()->setAcpLfRange(sig(), 1.25 V, DIFFERENTIAL);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->setAcpLfOSRMode(sig(), 256,  FULLY_FILTERED );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  10 ms);

   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

   testId = testId + idStep_mw * 10;
   ML_BEGIN;	 
   localFail = false;	 
   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());


//   char saveName[100];


   ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   if( m_storeWavesPar)
   {
      sprintf(saveName,"LF_lb_20KHz_1V25R_diff_CH%d_",(int)mw_chIdx);
      acpDspWave->setName(saveName);

      sprintf(str,"./LF_lb_20KHz_1V25R_diff_CH%d",(int)mw_chIdx );
      acpDspWave->writeAwavFile(str);
   }
   
    //SPR167977
   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG->ACP sin", "20kHz mag fund  ",U_V,   1.8 V , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId + idStep_mw,mw_chIdx,"LF AWG->ACP sin", "20kHz DC offs   ",U_mV,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 2 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "20kHz SNR       ",U_dB, 80 dB , SNR      ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 3 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "20kHz SDR       ",U_dB, 85 dB , SDR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 4 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "20kHz SNDR      ",U_dB, 70 dB , SNDR    ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "LF AWG->ACP sine loop -> 20kHz\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			if(connectionMode == MUX_DIFFERENTIAL)
				sprintf(breakMessageConnection,"Connection: LF AWG -> LF ACP, DIFFERENTIAL\n");
			else
				sprintf(breakMessageConnection,"Connection: LF AWG -> LF ACP, LOOP_BACK\n");
			sprintf(breakMessageSetup,     "Setup     :\tMeasurement results of CH%u\n",mw_chIdx);
			sprintf(breakMessageResults,   "Results   :\tfund=%fV, offs=%fmV, SNR=%fdb, SDR=%fdb, SNDR=%fdb",magFund,dcOffset*1000,SNR,SDR,SNDR);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
   LOOP_END
   ML_END(localFail);





      //------------------------------------------------------------------------------------
      //--------------------------------- LF AWG setup  80 KHz  -----------------------------
      //------------------------------------------------------------------------------------

      setChannel( allAwgChannels() );	// enable acp channels

   bin = 107;
   awgFreq = 80E3/ (double)bin * 1024.0;
   setAwgClk( sig() ,LOW_FREQUENCY ,  awgFreq * 32.0, CLOCK_1 ,true);

   inst()->awg()->setAwgLfFilter(sig(), F_110_KHZ);     // F_1_KHZ,BYPASS
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->awg()->setAwgLfRange(sig(), 5 V);  // 10 V for optimum THD,
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);

   sinWave.setIncrement(bin);					// set Increment
   sinWave.setAmplitude(2.5 V);				// set Amplitude

   // For Unison only, If the gain is not set again, the wave form amplitude will be 0.0.
   inst()->awg()->setGain(sig(),sinWave.getPath(), sinWave.getAmplitude(), 1.0);

   inst()->armAwg(sig(),&sinWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1000 us );
   inst()->awg()->startAwg( sig() );

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup ----------------------------------------

   //------------------------------------------------------------------------------------


   setChannel( allAcpChannels() );	// enable acp channels

   bin = 523;
   acpFreq = 80E3/ (double)bin * 4096.0;
   setAcpClk( sig() ,LOW_FREQUENCY ,  acpFreq * 32.0, CLOCK_2 ,true);   // *2.0 weil clock divider auf ADC deactiviert !!!

   inst()->setAcpLfLowPassFilter(sig(), CSC::DMD::BYPASS);     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_BYPASS
   inst()->setAcpLfRange(sig(), 5 V, DIFFERENTIAL);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->setAcpLfOSRMode(sig(), 32,  FULLY_FILTERED );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  10 ms);

   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

   testId = testId + idStep_mw * 10;
   ML_BEGIN;	 
   localFail = false;	 
   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());


//   char saveName[100];


   ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   if( m_storeWavesPar)
   {
      sprintf(saveName,"LF_lb_80KHz_5VR_diff_CH%d_",(int)mw_chIdx);
      acpDspWave->setName(saveName);

      sprintf(str,"./LF_lb_80KHz_5VR_diff_CH%d",(int)mw_chIdx );
      acpDspWave->writeAwavFile(str);
   }
   
    //SPR167977
   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG->ACP sin", "80kHz mag fund  ",U_V,   4.4 V , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId + idStep_mw,mw_chIdx,"LF AWG->ACP sin", "80kHz DC offs   ",U_mV,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 2 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "80kHz SNR       ",U_dB, 72 dB , SNR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 3 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "80kHz SDR       ",U_dB, 72 dB , SDR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 4 * idStep_mw,mw_chIdx,"LF AWG->ACP sin", "80kHz SNDR      ",U_dB, 71 dB , SNDR    ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "LF AWG->ACP sine loop -> 80kHz\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			if(connectionMode == MUX_DIFFERENTIAL)
				sprintf(breakMessageConnection,"Connection: LF AWG -> LF ACP, DIFFERENTIAL\n");
			else
				sprintf(breakMessageConnection,"Connection: LF AWG -> LF ACP, LOOP_BACK\n");
			sprintf(breakMessageSetup,     "Setup     :\tMeasurement results of CH%u\n",mw_chIdx);
			sprintf(breakMessageResults,   "Results   :\tfund=%fV, offs=%fmV, SNR=%fdb, SDR=%fdb, SNDR=%fdb",magFund,dcOffset*1000,SNR,SDR,SNDR);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
   LOOP_END


   ML_END(localFail);



      //------------------------------------------------------------------------------------
      //----------------------------------  reset ------------------------------------------
      //------------------------------------------------------------------------------------
      setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->stopAwg( sig());
   setAwgClk( sig() ,LOW_FREQUENCY ,  100E6, CLOCK_1 ,false);


   setChannel( allAcpChannels() );	// enable acp channels
   setAcpClk( sig() ,LOW_FREQUENCY ,  100E6, CLOCK_1 ,false);

   setChannel( allChannels() );	// enable acp channels
   inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);


   return( result());

}






//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////          test LF ARB mode        /////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



CSC::DMD::CSCRunStatus MultiWaveAC_LF_ArbTest::wait4Digitizer( signed int signals )
{
   CSCRunStatus status;
   signed int loopCnt=0;

   inst()->getAcpStatus(signals ,status);
   while ( status != READY  && loopCnt<2000 )
   {
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
      loopCnt++;
      inst()->getAcpStatus(signals ,status);
   }
   if( status != READY )
   {
      m_dlog->DLogTestMessage(0,"timeout runs = %d",loopCnt);
   }
   return status;
}


void MultiWaveAC_LF_ArbTest::setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 374E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      inst()->setAcpLfClock(signals,onOff);
   }
}


void MultiWaveAC_LF_ArbTest::setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 375E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      inst()->setAwgHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      inst()->setAwgLfClock(signals,onOff);
   }
}

void MultiWaveAC_LF_ArbTest::registerTask()
{
}


void MultiWaveAC_LF_ArbTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/BREAK", m_breakEnablePar);
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/STORE_WAVES", m_storeWavesPar);
}


bool MultiWaveAC_LF_ArbTest::test()  	// test 220
{

   double freq;
   char str[200],saveName[200];
   double amplitude;
   double fsAdc,fData;
   signed int bin,N;
   string wname;
   CSC::DMD::CSCMuxPath connectionMode;

	const char *testName = "LF AC arb loopback";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;	
  
   bool localFail;

	bool breakEnable = false;
	char breakMessageSrt[2000];
	char breakMessageTest[2000];
	char breakMessageLine[2000];
	char breakMessageSetup[2000];
	char breakMessageResults[2000];
	char breakMessageConnection[2000];
	
    DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);
	if(m_breakEnablePar)
	{
		breakEnable =true;
	}

    //cout << "EXTERN_AC_LOOP_BACK  ="<<m_extAcLoopBackPar<<endl;
    DiagSupportLib::GetCharParameter("EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
    if(m_extAcLoopBackPar )
    {
    	connectionMode =MUX_DIFFERENTIAL;
    }
    else
    {
    	connectionMode =MUX_LOOP_BACK;
    }
   

   // create wave
   N=1024;

   DspWaveform *wf_td, *wf_fd_p, *wf_fd_cr;
//   CSCAWGWaveformId wfid;
   string wfname;
   wfname = "LF_AWG_arbSignal";
   wf_fd_p  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, true);	    //create polar wf
   wf_fd_cr = new DspWaveform(N/2+1, DspWaveform::wftCRect, wfname, true);     //create complex rectangular wf
   wf_td    = new DspWaveform(N, DspWaveform::wftRRect, wfname, false);	    //create time domain real wf

   wf_fd_p->setData(1, DspWaveform::wfcMag, 1.0);	//set signal in polar wf
   wf_fd_p->polar2crect(&wf_fd_cr);                       //convert to crect
   wf_fd_cr->ifft(false, &wf_td);	                       //IFFT to get sine wave

   delete wf_fd_p;
   delete wf_fd_cr;






   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup  1 KHz  -----------------------------
   //------------------------------------------------------------------------------------

   setChannel( allAwgChannels() );	// enable acp channels

   freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq
   setAwgClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

   double range;
   range = 10.0;
   inst()->awg()->setAwgLfFilter(sig(), F_1P4_KHZ);     // F_1_KHZ,BYPASS
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->awg()->setAwgLfRange(sig(),range);  // 10 V for optimum THD,
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , connectionMode );// MUX_DIFFERENTIAL MUX_LOOP_BACK

   amplitude = 7.5 V;
   CSCMultiWaveArbitraryWave  awgArbWave("awg_wave");
   awgArbWave.setDspWaveform(wf_td);
   awgArbWave.setPath( LOW_FREQUENCY);  	 // set Path
   awgArbWave.setIncrement(2);	// 0 is 1 word
   awgArbWave.setLoop( LOOP_FOREVER);	// loop forever
   awgArbWave.setAmplitude( amplitude);	// loop forever
   inst()->awg()->memory()->loadWaveform(sig(),&awgArbWave);

   // For Unison only, If the gain is not set again, the wave form amplitude will be 0.0.
   inst()->awg()->setGain(sig(),awgArbWave.getPath(), awgArbWave.getAmplitude(), 1.0);

   inst()->armAwg(sig(),&awgArbWave);
//   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 us );
   inst()->awg()->startAwg( sig() );


   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup ----------------------------------------
   //------------------------------------------------------------------------------------
   setChannel( allAcpChannels() );	// enable acp channels

   N=4096;

   fsAdc=20E6 ;   // max ADC clock frequency
   fData= fsAdc / 256.0; // osr = DIV64
   bin = ( signed int)(  ( 1E3 / ( fData /  (double)N  )) +1.0);
   if( bin |1 ) bin +=1;
   fData = 1E3 / ( double)bin *  (double)N;
   freq = fData * 256.0;

   setAcpClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_2 ,true);   // *2.0 weil clock divider auf ADC deactiviert !!!



   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(LOW_FREQUENCY);  	 // set Path
   acpWave.setLength(  N );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(sig(),&acpWave);

   inst()->mux()->connect(sig(),SIGNAL_PATH_LF,connectionMode); // MUX_DIFFERENTIAL MUX_LOOP_BACK
   inst()->setAcpLfLowPassFilter(sig(), F_25_KHZ);     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_BYPASS
   inst()->setAcpLfRange(sig(), 10 V, DIFFERENTIAL);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->setAcpLfOSRMode(sig(), 256,  FULLY_FILTERED );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );


//   char saveName[100];
   double SNR,SDR,SNDR,magFund,dcOffset;

   ML_BEGIN;	 
   localFail = false;	 
   inst()->armAcp(sig(),&acpWave);

   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());

   ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   sprintf(saveName,"LF_lb_1KHzArb_10VR_diff_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);

   sprintf(str,"./LF_lb_1KHzArb_10VR_diff_CH%d",(int)mw_chIdx);
   acpDspWave->writeAwavFile(str);

    //SPR167977
   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG->ACP arb", "1kHz mag fund  ",U_V,   15 V , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId + idStep_mw,mw_chIdx,"LF AWG->ACP arb", "1kHz DC offs   ",U_mV,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 2 * idStep_mw,mw_chIdx,"LF AWG->ACP arb", "1kHz SNR       ",U_dB, 85 dB , SNR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 3 * idStep_mw,mw_chIdx,"LF AWG->ACP arb", "1kHz SDR       ",U_dB, 80 dB , SDR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 4 * idStep_mw,mw_chIdx,"LF AWG->ACP arb", "1kHz SNDR      ",U_dB, 78 dB , SNDR    ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "LF AWG->ACP arb loop -> 1kHz\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			if(connectionMode == MUX_DIFFERENTIAL)
				sprintf(breakMessageConnection,"Connection: LF AWG -> LF ACP, DIFFERENTIAL\n");
			else
				sprintf(breakMessageConnection,"Connection: LF AWG -> LF ACP, LOOP_BACK\n");
			sprintf(breakMessageSetup,     "Setup     :\tMeasurement results of CH%u\n",mw_chIdx);
			sprintf(breakMessageResults,   "Results   :\tfund=%fV, offs=%fmV, SNR=%fdb, SDR=%fdb, SNDR=%fdb",magFund,dcOffset*1000,SNR,SDR,SNDR);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
   LOOP_END
   ML_END(localFail);





      //------------------------------------------------------------------------------------
      //----------------------------------  reset ------------------------------------------
      //------------------------------------------------------------------------------------
      setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->stopAwg( sig());
   setAwgClk( sig() ,LOW_FREQUENCY ,  100E6, CLOCK_1 ,false);


   setChannel( allAcpChannels() );	// enable acp channels
   setAcpClk( sig() ,LOW_FREQUENCY ,  100E6, CLOCK_1 ,false);

   setChannel( allChannels() );	// enable acp channels
   inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);

   delete wf_td;

   return( result());

}



//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////          test HF ARB mode        /////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



CSC::DMD::CSCRunStatus MultiWaveAC_HF_ArbTest::wait4Digitizer( signed int signals )
{
   CSCRunStatus status;
   signed int loopCnt=0;

   inst()->getAcpStatus(signals ,status);
   while ( status != READY  && loopCnt<2000 )
   {
      PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
      loopCnt++;
      inst()->getAcpStatus(signals ,status);
   }
   if( status != READY )
   {
      m_dlog->DLogTestMessage(0,"timeout runs = %d",loopCnt);
   }
   return status;
}


void MultiWaveAC_HF_ArbTest::setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 374E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      //inst()->setAwgHfClock(signals,onOff);
      inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      //inst()->setAwgLfClock(signals,onOff);
      inst()->setAcpLfClock(signals,onOff);
   }
}


void MultiWaveAC_HF_ArbTest::setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 375E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      inst()->setAwgHfClock(signals,onOff);
//		inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      inst()->setAwgLfClock(signals,onOff);
//		inst()->setAcpLfClock(signals,onOff);
   }
}

void MultiWaveAC_HF_ArbTest::registerTask()
{
}


void MultiWaveAC_HF_ArbTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/BREAK", m_breakEnablePar);
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/STORE_WAVES", m_storeWavesPar);
}

bool MultiWaveAC_HF_ArbTest::test()  	// test 220
{

   double freq;
   char str[200],saveName[200];
   double amplitude;
   signed int N;
   string wname;
   CSC::DMD::CSCMuxPath connectionMode;

    const char *testName = "HF AC arb loopback";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;	

   bool localFail;

	bool breakEnable = false;
	char breakMessageSrt[2000];
	char breakMessageTest[2000];
	char breakMessageLine[2000];
	char breakMessageSetup[2000];
	char breakMessageResults[2000];
	char breakMessageConnection[2000];
	
    DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);
	if(m_breakEnablePar)
	{
		breakEnable =true;
	}

    //cout << "EXTERN_AC_LOOP_BACK  ="<<m_extAcLoopBackPar<<endl;
    DiagSupportLib::GetCharParameter("EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
    if(m_extAcLoopBackPar )
    {
    	connectionMode =MUX_DIFFERENTIAL;
    }
    else
    {
    	connectionMode =MUX_LOOP_BACK;
    }
   
	
   // create wave
   N=1024;

   DspWaveform *wf_td, *wf_fd_p, *wf_fd_cr;
//   CSCAWGWaveformId wfid;
   string wfname;
   wfname = "HF_AWG_arbSignal";
   wf_fd_p  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, true);	    //create polar wf
   wf_fd_cr = new DspWaveform(N/2+1, DspWaveform::wftCRect, wfname, true);     //create complex rectangular wf
   wf_td    = new DspWaveform(N, DspWaveform::wftRRect, wfname, false);	    //create time domain real wf

   wf_fd_p->setData(3, DspWaveform::wfcMag, 1.0);	//set signal in polar wf
   wf_fd_p->polar2crect(&wf_fd_cr);                       //convert to crect
   wf_fd_cr->ifft(false, &wf_td);	                       //IFFT to get sine wave

   delete wf_fd_p;
   delete wf_fd_cr;






   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup  1 KHz  -----------------------------
   //------------------------------------------------------------------------------------

   setChannel( allAwgChannels() );	// enable acp channels

   freq = 1E6/ 3.0 * 1024.0           ; // bit clk freq
   setAwgClk( sig() ,HIGH_FREQUENCY ,  freq, CLOCK_1 ,true);

   inst()->mux()->connect(sig(),SIGNAL_PATH_HF, connectionMode);   //MUX_LOOP_BACK MUX_DIFFERENTIAL
   inst()->setAwgHfFilter(sig(), F_1P2_MHZ); //F_1P2_MHZ  BYPASS
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait); // settling time for HW
   inst()->setAwgHfRange(sig(),2 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);

   amplitude = 2 V;
   CSCMultiWaveArbitraryWave  awgArbWave("hfawg_wave");
   awgArbWave.setDspWaveform(wf_td);
   awgArbWave.setPath( HIGH_FREQUENCY);  	 // set Path
   awgArbWave.setIncrement(1);	// 0 is 1 word
   awgArbWave.setLoop( LOOP_FOREVER);	// loop forever
   awgArbWave.setAmplitude( amplitude);	// loop forever
   inst()->awg()->memory()->loadWaveform(sig(),&awgArbWave);

   // For Unison only, If the gain is not set again, the wave form amplitude will be 0.0.
   inst()->awg()->setGain(sig(),awgArbWave.getPath(), awgArbWave.getAmplitude(), 1.0);

   inst()->armAwg(sig(),&awgArbWave);
   inst()->startAwg(sig());


   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup ----------------------------------------
   //------------------------------------------------------------------------------------
   setChannel( allAcpChannels() );	// enable acp channels

   N=4096;

   freq = 1E6/ 33.0 * 4096.0           ; // bit clk freq
   setAcpClk( sig() ,HIGH_FREQUENCY ,  freq, CLOCK_2 ,true);   // *2.0 weil clock divider auf ADC deactiviert !!!



   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(HIGH_FREQUENCY);  	 // set Path
   acpWave.setLength(  N );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(sig(),&acpWave);

   inst()->mux()->connect(sig(),SIGNAL_PATH_HF,connectionMode); // MUX_DIFFERENTIAL MUX_LOOP_BACK
   inst()->setAcpHfLowPassFilter(sig(), F_12_MHZ);     //F_1P2MHZ  BYPASS F_50_MHZ F_12_MHZ
   inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_50);
   inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_50);
   inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED ); //DIFFERENTIAL SINGLE_ENDED
   inst()->setAcpHfRange(sig(), 1 V, DIFFERENTIAL);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);


   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms ); // settling time for HW


//   char saveName[100];
   double SNR,SDR,SNDR,magFund,dcOffset;


   ML_BEGIN;	 
   localFail = false;	 
   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());

   ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   sprintf(saveName,"HF_lb_1MHzArb_10VR_diff_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);

   sprintf(str,"./HF_lb_1MHzArb_10VR_diff_CH%d",(int)mw_chIdx);
   acpDspWave->writeAwavFile(str);

    //SPR167977
   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   localFail += displayDcDataOSI(testId,mw_chIdx,"HF AWG->ACP arb", "1MHz mag fund  ",U_V,   1.8 V , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displayDcDataOSI(testId + idStep_mw,mw_chIdx,"HF AWG->ACP arb", "1MHz DC offs   ",U_mV,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 2 * idStep_mw,mw_chIdx,"HF AWG->ACP arb", "1MHz SNR       ",U_dB, 58 dB , SNR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 3 * idStep_mw,mw_chIdx,"HF AWG->ACP arb", "1MHz SDR       ",U_dB, 68 dB , SDR     ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   localFail += displaydBDataOSI(testId + 4 * idStep_mw,mw_chIdx,"HF AWG->ACP arb", "1MHz SNDR      ",U_dB, 57 dB , SNDR    ,100,  0,5,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF AWG->ACP arb loop -> 1MHz\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			if(connectionMode == MUX_DIFFERENTIAL)
				sprintf(breakMessageConnection,"Connection: HF AWG -> HF ACP, DIFFERENTIAL\n");
			else
				sprintf(breakMessageConnection,"Connection: HF AWG -> HF ACP, LOOP_BACK\n");
			sprintf(breakMessageSetup,     "Setup     :\tMeasurement results of CH%u\n",mw_chIdx);
			sprintf(breakMessageResults,   "Results   :\tfund=%fV, offs=%fmV, SNR=%fdb, SDR=%fdb, SNDR=%fdb",magFund,dcOffset*1000,SNR,SDR,SNDR);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
   LOOP_END
   ML_END(localFail);





      //------------------------------------------------------------------------------------
      //----------------------------------  reset ------------------------------------------
      //------------------------------------------------------------------------------------
      setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->stopAwg( sig());
   setAwgClk( sig() ,HIGH_FREQUENCY ,  100E6, CLOCK_1 ,false);


   setChannel( allAcpChannels() );	// enable acp channels
   setAcpClk( sig() ,HIGH_FREQUENCY ,  100E6, CLOCK_1 ,false);

   setChannel( allChannels() );	// enable acp channels
   inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);

   delete wf_td;

   return  (result());

	}




//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////          test LF filters         /////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



CSC::DMD::CSCRunStatus MultiWaveAC_LF_AWG_filterTest::wait4Digitizer( signed int signals )
{
   CSCRunStatus status;
   signed int loopCnt=0;

   inst()->getAcpStatus(signals ,status);
   while ( status != READY  && loopCnt<2000 )
   {
	    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
      loopCnt++;
      inst()->getAcpStatus(signals ,status);
   }
   if( status != READY )
   {
       m_dlog->DLogTestMessage(0,"timeout runs = %d",loopCnt);
   }
   return status;
}


void MultiWaveAC_LF_AWG_filterTest::setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 374E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      //inst()->setAwgHfClock(signals,onOff);
      inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      //inst()->setAwgLfClock(signals,onOff);
      inst()->setAcpLfClock(signals,onOff);
   }
}


void MultiWaveAC_LF_AWG_filterTest::setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 375E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      inst()->setAwgHfClock(signals,onOff);
//		inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      inst()->setAwgLfClock(signals,onOff);
//		inst()->setAcpLfClock(signals,onOff);
   }
}

void MultiWaveAC_LF_AWG_filterTest::registerTask()
{
}

void MultiWaveAC_LF_AWG_filterTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/STORE_WAVES", m_storeWavesPar);
}


bool MultiWaveAC_LF_AWG_filterTest::test()  	// test 220
{

   double freq;
   char str[200],saveName[200];
   signed int N,bin;
   string wname;
   double phase;
   int calFlag = 1;
   double gbH=100,gbL=100;
   CSC::DMD::CSCMuxPath connectionMode;
   double wave[1024*16];
   double Fc;

    const char *testName = "LF AWG filter test";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;	

   //cout << "EXTERN_AC_LOOP_BACK  ="<<m_extAcLoopBackPar<<endl;
    DiagSupportLib::GetCharParameter("EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
   if(m_extAcLoopBackPar )
   {
	 connectionMode =MUX_DIFFERENTIAL;
   }
   else
   {
	 connectionMode =MUX_LOOP_BACK;
   }


   // create wave
   N=1024;

   DspWaveform *wf_td, *wf_fd_p, *wf_fd_cr;
//   CSCAWGWaveformId wfid;
   string wfname;
   wfname = "HF_AWG_arbSignal";
   wf_fd_p  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, true);	    //create polar wf
   wf_fd_cr = new DspWaveform(N/2+1, DspWaveform::wftCRect, wfname, true);     //create complex rectangular wf
   wf_td    = new DspWaveform(N, DspWaveform::wftRRect, wfname, false);	    //create time domain real wf

   time_t currTime;
   time(&currTime);
   struct tm gmtimeBuf;
   struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
   unsigned int seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;

   double corr;
   for( bin=1;bin< (N/2-1) ; bin++)
   {
     phase=rand_r(&seed)/(double)RAND_MAX;
     phase*=2*M_PI;
      corr = sin((bin/(double)N) * M_PI) / (((bin/(double)N) * M_PI));   // sine(x) over x correction
     wf_fd_p->setData(bin, DspWaveform::wfcMag, 1.0 / corr);	//set signal in polar wf
     wf_fd_p->setData(bin, DspWaveform::wfcPhase, phase);	//set signal in polar wf
   }
   wf_fd_p->polar2crect(&wf_fd_cr);                       //convert to crect
   wf_fd_cr->ifft(false, &wf_td);	                       //IFFT to get sine wave
   if(m_storeWavesPar) wf_td->writeAwavFile("./LF_AWG_MTONE");
   delete wf_fd_p;
   delete wf_fd_cr;






   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG BYPASS        -----------------------------
   //------------------------------------------------------------------------------------

    setChannel( allAwgChannels() );	// enable acp channels

   freq = 20E6; // bit clk freq
   setAwgClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

   inst()->awg()->setAwgLfFilter(sig(), CSC::DMD::BYPASS);     // F_1_KHZ,BYPASS F_1P4_KHZ
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  10 us );
   inst()->awg()->setAwgLfRange(sig(),10 V);  // 10 V for optimum THD,
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , connectionMode );// MUX_DIFFERENTIAL MUX_LOOP_BACK

   CSCMultiWaveArbitraryWave  awgArbWave("awg_wave");
   awgArbWave.setDspWaveform(wf_td);
   awgArbWave.setPath( LOW_FREQUENCY);  	 // set Path
   awgArbWave.setIncrement(1);	// 0 is 1 word
   awgArbWave.setLoop( LOOP_FOREVER);	// loop forever
   awgArbWave.setAmplitude( 7.5);	// loop forever
   inst()->awg()->memory()->loadWaveform(sig(),&awgArbWave);

   inst()->armAwg(sig(),&awgArbWave);
   inst()->awg()->startAwg( sig() );

   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup ----------------------------------------
   //------------------------------------------------------------------------------------


     setChannel( allAcpChannels() );	// enable acp channels
     setAcpClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_2 ,true);   // *2.0 weil clock divider auf ADC deactiviert !!!



   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(LOW_FREQUENCY);  	 // set Path
   acpWave.setLength(  N );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(sig(),&acpWave);

   inst()->mux()->connect(sig(),SIGNAL_PATH_LF,connectionMode); // MUX_DIFFERENTIAL MUX_LOOP_BACK
   inst()->setAcpLfLowPassFilter(sig(), CSC::DMD::BYPASS);     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_BYPASS
   inst()->setAcpLfRange(sig(), 10 V, DIFFERENTIAL);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   inst()->setAcpLfOSRMode(sig(), 32,  FULLY_FILTERED );
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

      inst()->armAcp(sig(),&acpWave);
      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
   wait4Digitizer( sig() );
      inst()->stopAcp(sig());



   wf_fd_cr = new DspWaveform(N/2+1, DspWaveform::wftCRect, "crect", true);     //create complex rectangular wf
   wf_fd_p  = new DspWaveform(N/2+1, DspWaveform::wftPolar, "polar", true);	    //create polar wf
   DspWaveform *tmpwf;
   tmpwf  = new DspWaveform();	    //create polar wf


   double val;
   double ref[1024*16];
   signed int length = N/2;
   //long coeff;



      ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_AWG_ADC_FBYP_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_AWG_ADC_FBYP_CH%d",(int)mw_chIdx);
   if(m_storeWavesPar) acpDspWave->writeAwavFile(str);


   acpDspWave->fft(&wf_fd_cr);
   wf_fd_cr->crect2polar(&wf_fd_p);
   length =wf_fd_p->getPointCount();

   for( bin=0;bin< length ; bin++)
   {
       wf_fd_p->getData(bin,DspWaveform::wfcMag, ref[bin]);
   }

   // smooth wave
   for( bin=4;bin< length-3 ; bin++)
   {
       wave[bin] = ( wave[bin-3]+wave[bin-2]+wave[bin-1]+wave[bin]+wave[bin+1]+wave[bin+2]+wave[bin+3])/7.0;
   }

   for( bin=0;bin< length ; bin++)
   {
       wf_fd_p->setData(bin,DspWaveform::wfcMag, ref[bin]);
      }
   wf_fd_p->polar2crect(&wf_fd_cr);
   wf_fd_cr->ifft(false, &acpDspWave);	                       //IFFT to get sine wave
   if(m_storeWavesPar) acpDspWave->writeAwavFile("./smoothRef.awav");

   LOOP_END


     //------------------------------------------------------------------------------------
      //----------------------------------  1 kHz AWG filter ------------------------------------------
      //------------------------------------------------------------------------------------


   setChannel( allAwgChannels() );	// enable acp channels
   freq  = 640 kHz;
   setAwgClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);
   inst()->awg()->setAwgLfFilter(sig(), F_1P4_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

   setChannel( allAcpChannels() );	// enable acp channels
   setAwgClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);
   inst()->setAcpLfOSRMode(sig(), 32,  PARTIAL_FILTERED );
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
      inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
      inst()->stopAcp(sig());


      ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_AWG_F_1P4_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_AWG_F_1P4_KHZ_CH%d",(int)mw_chIdx);
   if(m_storeWavesPar) acpDspWave->writeAwavFile(str);

   acpDspWave->fft(&wf_fd_cr);
   wf_fd_cr->crect2polar(&wf_fd_p);

   length =wf_fd_p->getPointCount();

   for( bin=0;bin< length ; bin++)
   {
       wf_fd_p->getData(bin,DspWaveform::wfcMag, wave[bin]);
//       wave[bin] = wave[bin] + ( ref[1] - ref[bin]   );
   }

   // smooth wave
   for( bin=4;bin< length-3 ; bin++)
   {
       wave[bin] = ( wave[bin-3]+wave[bin-2]+wave[bin-1]+wave[bin]+wave[bin+1]+wave[bin+2]+wave[bin+3])/7.0;
   }

   bin=1;
   val =wave[bin] * 0.944;    // -0.5 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(testId,mw_chIdx,"LF AWG LPF", "LPF  1.4 kHz -0.5dB Fc",U_kHz,   1.200 kHz, Fc ,gbH,gbL, 100 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.7079; // -3 dB1
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF AWG LPF", "LPF  1.4 kHz -3dB Fc",U_kHz,   1.400 kHz , Fc ,gbH,gbL,100 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());


   val =wave[bin] * 0.1; // -20 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
      }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF AWG LPF", "LPF  1.4 kHz -20dB Fc",U_kHz,   2.2  kHz, Fc ,gbH,gbL,400 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());
   LOOP_END



     //------------------------------------------------------------------------------------
      //----------------------------------  5 kHz AWG filter ------------------------------------------
      //------------------------------------------------------------------------------------

   freq  = 1.6 MHz;

   setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->setAwgLfFilter(sig(), F_5_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   setAwgClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

   setChannel( allAcpChannels() );	// enable acp channels
   setAcpClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);
      inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
      inst()->stopAcp(sig());

   testId = testId + idStep_mw * 10;
      ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_AWG_F_5_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_AWG_F_5_KHZ_CH%d",(int)mw_chIdx);
   if(m_storeWavesPar)acpDspWave->writeAwavFile(str);

   acpDspWave->fft(&wf_fd_cr);
   wf_fd_cr->crect2polar(&wf_fd_p);


   for( bin=0;bin< length ; bin++)
   {
       wf_fd_p->getData(bin,DspWaveform::wfcMag, wave[bin]);
//       wave[bin] = wave[bin] + ( ref[0] - ref[bin]   );
   }

   // smooth wave
    for( bin=4;bin< length-3 ; bin++)
   {
       wave[bin] = ( wave[bin-3]+wave[bin-2]+wave[bin-1]+wave[bin]+wave[bin+1]+wave[bin+2]+wave[bin+3])/7.0;
   }

   bin=1;
   val =wave[bin] * 0.944;    // -0.5 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(testId,mw_chIdx,"LF AWG LPF", "LPF  5kHz -0.5dFc",U_kHz,   4.650  kHz, Fc ,gbH,gbL, 300 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.7079; // -3 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF AWG LPF", "LPF  5kHz -3d Fc",U_kHz,   5.500  kHz, Fc ,gbH,gbL, 300 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.1; // -20 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
      }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF AWG LPF", "LPF  5kHz -20dB Fc",U_kHz,   8.5  kHz, Fc ,gbH,gbL, 500 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());
  LOOP_END




     //------------------------------------------------------------------------------------
      //----------------------------------  10 kHz AWG filter ------------------------------------------
      //------------------------------------------------------------------------------------

   freq  = 3.2 MHz;

   setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->setAwgLfFilter(sig(), F_10_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   setAwgClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

   setChannel( allAcpChannels() );	// enable acp channels
   setAcpClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);
   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );

      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
      inst()->stopAcp(sig());

   testId = testId + idStep_mw * 10;
      ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_AWG_F_10_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_AWG_F_10_KHZ_CH%d",(int)mw_chIdx);
   if(m_storeWavesPar)acpDspWave->writeAwavFile(str);

  acpDspWave->fft(&wf_fd_cr);
   wf_fd_cr->crect2polar(&wf_fd_p);


   for( bin=0;bin< length ; bin++)
   {
       wf_fd_p->getData(bin,DspWaveform::wfcMag, wave[bin]);
//       wave[bin] = wave[bin] + ( ref[0] - ref[bin]   );
   }
   // smooth wave
    for( bin=4;bin< length-3 ; bin++)
   {
       wave[bin] = ( wave[bin-3]+wave[bin-2]+wave[bin-1]+wave[bin]+wave[bin+1]+wave[bin+2]+wave[bin+3])/7.0;
   }

   bin=1;
   val =wave[bin] * 0.944;    // -0.5 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
      }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(testId,mw_chIdx,"LF AWG LPF", "LPF  10kHz -0.5dFc",U_kHz,   9.0  kHz, Fc ,gbH,gbL, 1000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.7079; // -3 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;   wave[0]=wave[1];

   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF AWG LPF", "LPF  10kHz -3d Fc",U_kHz,   12.0 kHz , Fc ,gbH,gbL, 1000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.1; // -20 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF AWG LPF", "LPF  10kHz -20dB Fc",U_kHz,   23.0 kHz , Fc ,gbH,gbL, 2000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

    LOOP_END


     //------------------------------------------------------------------------------------
      //----------------------------------  25 kHz AWG filter ------------------------------------------
      //------------------------------------------------------------------------------------

   freq  = 8 MHz;

   setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->setAwgLfFilter(sig(), F_25_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   setAwgClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );

   setChannel( allAcpChannels() );	// enable acp channels
   setAcpClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);
   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );

      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
      inst()->stopAcp(sig());

   testId = testId + idStep_mw * 10;
      ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_AWG_F_25_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_AWG_F_25_KHZ_CH%d",(int)mw_chIdx);
   if(m_storeWavesPar) acpDspWave->writeAwavFile(str);

      acpDspWave->fft(&wf_fd_cr);
      wf_fd_cr->crect2polar(&wf_fd_p);


   for( bin=0;bin< length ; bin++)
      {
       wf_fd_p->getData(bin,DspWaveform::wfcMag, wave[bin]);
//       wave[bin] = wave[bin] + ( ref[0] - ref[bin]   );
      }
//   wave[0]=wave[1];

   // smooth wave
   for( bin=4;bin< length-3 ; bin++)
       {
       wave[bin] = ( wave[bin-3]+wave[bin-2]+wave[bin-1]+wave[bin]+wave[bin+1]+wave[bin+2]+wave[bin+3])/7.0;
       }


   bin=1;
   val =wave[bin] * 0.944;    // -0.5 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
     }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(testId,mw_chIdx,"LF AWG LPF", "LPF  25kHz -0.5dFc",U_kHz,   20.000  kHz, Fc ,gbH,gbL, 2000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.7079; // -3 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF AWG LPF", "LPF  25kHz -3d Fc",U_kHz,   25.0000 kHz , Fc,gbH,gbL, 2000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.1; // -20 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF AWG LPF", "LPF  25kHz -20dB Fc",U_kHz,  48.0  kHz, Fc ,gbH,gbL, 2000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

LOOP_END


     //------------------------------------------------------------------------------------
      //----------------------------------  110 kHz AWG filter ------------------------------------------
      //------------------------------------------------------------------------------------
  freq  = 20 MHz;


   setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->setAwgLfFilter(sig(), F_110_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   setAwgClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );

   setChannel( allAcpChannels() );	// enable acp channels
   setAcpClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);
   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );

      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
      inst()->stopAcp(sig());

   testId = testId + idStep_mw * 10;
      ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_AWG_F_110_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_AWG_F_110_KHZ_CH%d",(int)mw_chIdx);
   if(m_storeWavesPar)acpDspWave->writeAwavFile(str);

      acpDspWave->fft(&wf_fd_cr);
      wf_fd_cr->crect2polar(&wf_fd_p);


   for( bin=0;bin< length ; bin++)
      {
       wf_fd_p->getData(bin,DspWaveform::wfcMag, wave[bin]);
//       wave[bin] = wave[bin] + ( ref[0] - ref[bin]   );
      }

   // smooth wave
   for( bin=4;bin< length-3 ; bin++)
       {
       wave[bin] = ( wave[bin-3]+wave[bin-2]+wave[bin-1]+wave[bin]+wave[bin+1]+wave[bin+2]+wave[bin+3])/7.0;
       }


   bin=1;
   val =wave[bin] * 0.944;    // -0.5 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(testId,mw_chIdx,"LF AWG LPF", "LPF  110kHz -0.5dFc",U_kHz,   80.000  kHz, Fc ,gbH,gbL, 10000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.7079; // -3 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF AWG LPF", "LPF  110kHz -3d Fc",U_kHz,   110.0000  kHz, Fc,gbH,gbL, 10000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.1; // -20 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF AWG LPF", "LPF  110kHz -20dB Fc",U_kHz,   220.0 kHz , Fc,gbH,gbL, 10000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());
   LOOP_END




//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
/////////////////////////    DIG Filter test            //////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////


  freq  = 6.4 MHz;



   setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->setAwgLfFilter(sig(), CSC::DMD::BYPASS);     // F_1_KHZ,BYPASS F_1P4_KHZ
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);
   setAwgClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

     //------------------------------------------------------------------------------------
      //----------------------------------  25 kHz DIG filter ------------------------------------------
      //------------------------------------------------------------------------------------

   setChannel( allAcpChannels() );	// enable acp channels
  inst()->acp()->setAcpLfLowPassFilter(sig(), F_25_KHZ);     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_BYPASS
   setAcpClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);

  PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );

   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );

      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
      inst()->stopAcp(sig());

   testId = testId + idStep_mw * 10;
      ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_DIG_F_25_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_DIG_F_25_KHZ_CH%d",(int)mw_chIdx);
   if(m_storeWavesPar)acpDspWave->writeAwavFile(str);


      acpDspWave->fft(&wf_fd_cr);
      wf_fd_cr->crect2polar(&wf_fd_p);

   for( bin=0;bin< length ; bin++)
      {
       wf_fd_p->getData(bin,DspWaveform::wfcMag, wave[bin]);
//       wave[bin] = wave[bin] + ( ref[0] - ref[bin]   );
      }

   // smooth wave
   for( bin=4;bin< length-3 ; bin++)
       {
       wave[bin] = ( wave[bin-3]+wave[bin-2]+wave[bin-1]+wave[bin]+wave[bin+1]+wave[bin+2]+wave[bin+3])/7.0;
       }



   for( bin=0;bin< length ; bin++)
       wf_fd_p->setData(bin,DspWaveform::wfcMag, wave[bin]);

    wf_fd_p->polar2crect(&wf_fd_cr);                       //convert to crect
   wf_fd_cr->ifft(false, &wf_td);	                       //IFFT to get sine wave
   wf_td->writeAwavFile("./LF_ADC_LPF_25kHz_smoothe");




   bin=1;
   val =wave[bin] * 0.944;    // -0.5 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(testId,mw_chIdx,"LF ADC LPF", "LPF  25kHz -0.5dFc",U_kHz,   15.000  kHz, Fc ,gbH,gbL, 10000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.7079; // -3 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
      }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF ADC LPF", "LPF  25kHz -3d Fc",U_kHz,   25.0000  kHz, Fc,gbH,gbL, 10000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.1; // -20 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF ADC LPF", "LPF  25kHz -20dB Fc",U_kHz,   70.0 kHz , Fc,gbH,gbL, 10000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());


   LOOP_END


     //------------------------------------------------------------------------------------
      //----------------------------------  100 kHz DIG filter ------------------------------------------
      //------------------------------------------------------------------------------------
  freq  = 20 MHz;

   setChannel( allAwgChannels() );	// enable acp channels
   setAwgClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);


   setChannel( allAcpChannels() );	// enable acp channels
  inst()->acp()->setAcpLfLowPassFilter(sig(), F_100_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ
  setAcpClk( sig() ,LOW_FREQUENCY ,  freq, CLOCK_1 ,true);
  PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );

   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );

      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
      inst()->stopAcp(sig());

   testId = testId + idStep_mw * 10;
      ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_DIG_F_100_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_DIG_F_100_KHZ_CH%d",(int)mw_chIdx);
   if(m_storeWavesPar)acpDspWave->writeAwavFile(str);

  acpDspWave->fft(&wf_fd_cr);
   wf_fd_cr->crect2polar(&wf_fd_p);

   for( bin=0;bin< length ; bin++)
       {
       wf_fd_p->getData(bin,DspWaveform::wfcMag, wave[bin]);
//       wave[bin] = wave[bin] + ( ref[0] - ref[bin]   );
       }

   // smooth wave
   for( bin=4;bin< length-3 ; bin++)
   {
       wave[bin] = ( wave[bin-3]+wave[bin-2]+wave[bin-1]+wave[bin]+wave[bin+1]+wave[bin+2]+wave[bin+3])/7.0;
     }

   for( bin=0;bin< length ; bin++)
       wf_fd_p->setData(bin,DspWaveform::wfcMag, wave[bin]);

    wf_fd_p->polar2crect(&wf_fd_cr);                       //convert to crect
   wf_fd_cr->ifft(false, &wf_td);	                       //IFFT to get sine wave
   wf_td->writeAwavFile("./LF_ADC_LPF_110kHz_smoothe");

   bin=1;
   val =wave[bin] * 0.944;    // -0.5 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(testId,mw_chIdx,"LF ADC LPF", "LPF  100kHz -0.5dFc",U_kHz,   45.000  kHz, Fc ,gbH,gbL, 10000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.7079; // -3 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF ADC LPF", "LPF  100kHz -3d Fc",U_kHz,   110.0000  kHz, Fc,gbH,gbL, 20000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.1; // -20 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
      }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF ADC LPF", "LPF  100kHz -20dB Fc",U_kHz,   260.0 kHz , Fc,gbH,gbL, 40000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   LOOP_END


     //------------------------------------------------------------------------------------
      //----------------------------------  250 kHz DIG filter ------------------------------------------
      //------------------------------------------------------------------------------------

   setChannel( allAcpChannels() );	// enable acp channels
  inst()->acp()->setAcpLfLowPassFilter(sig(), F_250_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ

  PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

      setChannel( allAcpChannels() );	// enable acp channels
      inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
      inst()->stopAcp(sig());

   testId = testId + idStep_mw * 10;
      ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_DIG_F_250_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_DIG_F_250_KHZ_CH%d",(int)mw_chIdx);
   if(m_storeWavesPar)acpDspWave->writeAwavFile(str);



  acpDspWave->fft(&wf_fd_cr);
   wf_fd_cr->crect2polar(&wf_fd_p);

   for( bin=0;bin< length ; bin++)
   {
       wf_fd_p->getData(bin,DspWaveform::wfcMag, wave[bin]);
//       wave[bin] = wave[bin] + ( ref[0] - ref[bin]   );
   }

   // smooth wave
    for( bin=4;bin< length-3 ; bin++)
   {
       wave[bin] = ( wave[bin-3]+wave[bin-2]+wave[bin-1]+wave[bin]+wave[bin+1]+wave[bin+2]+wave[bin+3])/7.0;
   }

   for( bin=0;bin< length ; bin++)
       wf_fd_p->setData(bin,DspWaveform::wfcMag, wave[bin]);

    wf_fd_p->polar2crect(&wf_fd_cr);                       //convert to crect
   wf_fd_cr->ifft(false, &wf_td);	                       //IFFT to get sine wave
   wf_td->writeAwavFile("./LF_ADC_LPF_250kHz_smoothe");

   bin=1;
   val =wave[bin] * 0.944;    // -0.5 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
      }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(testId,mw_chIdx,"LF ADC LPF", "LPF  250kHz -0.5dFc",U_kHz,   85.000  kHz, Fc ,gbH,gbL, 20000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.7079; // -3 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF ADC LPF", "LPF  250kHz -3d Fc",U_kHz,   220.0000  kHz, Fc,gbH,gbL, 20000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());

   val =wave[bin] * 0.1; // -20 dB
   while(wave[bin] > val && bin < length )
   {
      bin++;
   }
   Fc=(freq / 32.0 / (double)N ) *bin;
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF ADC LPF", "LPF  250kHz -20dB Fc",U_kHz,   300.0 kHz , Fc,gbH,gbL, 50000 Hz,  0,0,0,0,calFlag,DiagSupportLib::GetSlotNumber());
  LOOP_END



      //------------------------------------------------------------------------------------
      //----------------------------------  reset ------------------------------------------
      //------------------------------------------------------------------------------------
      setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->stopAwg( sig());
    setAwgClk( sig() ,LOW_FREQUENCY ,  100E6, CLOCK_1 ,false);


   setChannel( allAcpChannels() );	// enable acp channels
   setAcpClk( sig() ,LOW_FREQUENCY ,  100E6, CLOCK_1 ,false);

    setChannel( allChannels() );	// enable acp channels
   inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);

  delete wf_td;
  delete wf_fd_cr;
  delete wf_fd_p; 
  delete tmpwf;

  return( result());

}








//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////          test HF Filter mode        /////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



CSC::DMD::CSCRunStatus MultiWaveAC_HF_AWG_filterTest::wait4Digitizer( signed int signals )
      {
   CSCRunStatus status;
   signed int loopCnt=0;

   inst()->getAcpStatus(signals ,status);
   while ( status != READY  && loopCnt<2000 )
   {
	    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
      loopCnt++;
      inst()->getAcpStatus(signals ,status);
   }
   if( status != READY )
   {
      m_dlog->DLogTestMessage(0,"timeout runs = %d",loopCnt);
   }
   return status;
      }


void MultiWaveAC_HF_AWG_filterTest::setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
 {
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 374E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      //inst()->setAwgHfClock(signals,onOff);
      inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      //inst()->setAwgLfClock(signals,onOff);
      inst()->setAcpLfClock(signals,onOff);
   }
}


void MultiWaveAC_HF_AWG_filterTest::setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
 {
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 375E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      inst()->setAwgHfClock(signals,onOff);
//		inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      inst()->setAwgLfClock(signals,onOff);
//		inst()->setAcpLfClock(signals,onOff);
   }
}

void MultiWaveAC_HF_AWG_filterTest::registerTask()
{
}


void MultiWaveAC_HF_AWG_filterTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/STORE_WAVES", m_storeWavesPar);
}

bool MultiWaveAC_HF_AWG_filterTest::test()  	// test 220
{

   double freq;
   char str[200],saveName[200];
   signed int bin,N;
   string wname;
   double phase;
   CSC::DMD::CSCMuxPath connectionMode;
    const char *testName = "HF AWG filter test";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);

   //cout << "EXTERN_AC_LOOP_BACK  ="<<m_extAcLoopBackPar<<endl;
    DiagSupportLib::GetCharParameter("EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
   if(m_extAcLoopBackPar )
   {
	 connectionMode =MUX_DIFFERENTIAL;
   }
   else
   {
	 connectionMode =MUX_LOOP_BACK;
   }

   // create wave
   N=1024*16;

   DspWaveform *wf_td, *wf_fd_p, *wf_fd_cr;
//   CSCAWGWaveformId wfid;
      string wfname;
      wfname = "HF_AWG_arbSignal";
      wf_fd_p  = new DspWaveform(N/2+1, DspWaveform::wftPolar, wfname, true);	    //create polar wf
      wf_fd_cr = new DspWaveform(N/2+1, DspWaveform::wftCRect, wfname, true);     //create complex rectangular wf
   wf_td    = new DspWaveform(N, DspWaveform::wftRRect, wfname, false);	    //create time domain real wf

   time_t currTime;
   time(&currTime);
   struct tm gmtimeBuf;
   struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
   unsigned int seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;

      double corr;
   for( bin=1;bin< 1024*7 ; bin++)
      {
         phase=rand_r(&seed)/(double)RAND_MAX;
	 phase*=2*M_PI;
     corr = sin((bin/16384.0) * M_PI) / (((bin/16384.0) * M_PI));   // sine(x) over x correction
	 wf_fd_p->setData(bin, DspWaveform::wfcMag, 1.0 / corr);	//set signal in polar wf
	 wf_fd_p->setData(bin, DspWaveform::wfcPhase, phase);	//set signal in polar wf
      }
      wf_fd_p->polar2crect(&wf_fd_cr);                       //convert to crect
      wf_fd_cr->ifft(false, &wf_td);	                       //IFFT to get sine wave
   wf_td->writeAwavFile("./HF_AWG_MTONE");
   delete wf_fd_p;
   delete wf_fd_cr;






      //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG BYPASS        -----------------------------
      //------------------------------------------------------------------------------------

      setChannel( allAwgChannels() );	// enable acp channels

   freq = 260E6; // bit clk freq
      setAwgClk( sig() ,HIGH_FREQUENCY ,  freq, CLOCK_1 ,true);
   inst()->mux()->connect(sig(),SIGNAL_PATH_HF, MUX_LOOP_BACK);   //MUX_LOOP_BACK MUX_DIFFERENTIAL
      inst()->setAwgHfFilter(sig(), CSC::DMD::BYPASS); //F_1P2_MHZ  BYPASS
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  10 ms ); // settling time for HW
      inst()->setAwgHfRange(sig(),2 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);





      CSCMultiWaveArbitraryWave  awgArbWave("awg_wave");
      awgArbWave.setDspWaveform(wf_td);
      awgArbWave.setPath( HIGH_FREQUENCY);  	 // set Path
      awgArbWave.setIncrement(1);	// 0 is 1 word
      awgArbWave.setLoop( LOOP_FOREVER);	// loop forever
      awgArbWave.setAmplitude( 2.0);	// loop forever
      inst()->awg()->memory()->loadWaveform(sig(),&awgArbWave);

      inst()->armAwg(sig(),&awgArbWave);
      inst()->awg()->startAwg( sig() );

      //------------------------------------------------------------------------------------
      //--------------------------------- ACG setup ----------------------------------------
      //------------------------------------------------------------------------------------
      setChannel( allAcpChannels() );	// enable acp channels
      setAcpClk( sig() ,HIGH_FREQUENCY ,  freq/2.0, CLOCK_2 ,true);   // *2.0 weil clock divider auf ADC deactiviert !!!

     inst()->mux()->connect(sig(),SIGNAL_PATH_HF,MUX_LOOP_BACK); // MUX_DIFFERENTIAL MUX_LOOP_BACK
      inst()->setAcpHfLowPassFilter(sig(), CSC::DMD::BYPASS);     //F_1P2MHZ  BYPASS F_50_MHZ F_12_MHZ
      inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_50);
      inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_50);
      inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED ); //DIFFERENTIAL SINGLE_ENDED
      inst()->setAcpHfRange(sig(), 1 V, DIFFERENTIAL);
      PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);



   // wave setup
      CSCMultiWaveArbitraryWave  acpWave("acp_wave");
      acpWave.setPath(HIGH_FREQUENCY);  	 // set Path
      acpWave.setLength(  (signed int)(N/2.0) );
      acpWave.setIncrement(1);	// 0 is 1 word
      inst()->memory()->createWaveform(sig(),&acpWave);

    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

      inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
      wait4Digitizer( sig() );
      inst()->stopAcp(sig());


//   char saveName[100];

   wf_fd_cr = new DspWaveform(N/2+1, DspWaveform::wftCRect, "crect", true);     //create complex rectangular wf
   wf_fd_p  = new DspWaveform(N/2+1, DspWaveform::wftPolar, "polar", true);	    //create polar wf

   DspWaveform *tmpwf;
   tmpwf  = new DspWaveform();	    //create polar wf
	int testId;
	testId = 0;
      ACP_LOOP
	 inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
      sprintf(saveName,"HF_AWG_FBYP_CH%d",(int)mw_chIdx);
      acpDspWave->setName(saveName);
   sprintf(str,"./HF_AWG_FBYP_CH%d",(int)mw_chIdx);
   acpDspWave->writeAwavFile(str);
#if FALSE

   acpDspWave->fft(&wf_fd_cr);
   wf_fd_cr->crect2polar(&wf_fd_p);


   max=0;
   min=1E10;

   for( bin=0;bin< 1024*8 ; bin++)
      {
       wf_fd_p->getData(bin,DspWaveform::wfcMag, tmpWave[bin]);
      }
   tmpWave[0]=tmpWave[1];

    avrg=0;
   for( bin=1;bin<= 128 ; bin++)
      avrg+=tmpWave[bin];
   avrg /=128.0;

   bin=2;
   while( ( fabs(tmpWave[bin]-avrg ) <  (0.05925*avrg)) && bin < ( 1024*8) )			// 0.5 dB
      bin++;
   freq=bin*( freq/32.0/(1024*16.0));
   displayDcDataOSI(testId,mw_chIdx,"LF AWG->ACP FLT", "BYPASS 0.5 dB ripple  ",U_kHz, 200E3 , freq ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

   while( ( fabs(tmpWave[bin]-avrg ) <  (0.707 *avrg)) && bin < ( 1024*8) )			// 3 dB
      bin++;
   freq=bin*( freq/32.0/(1024*16.0));
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"LF AWG->ACP FLT", "BYPASS 3 dB Fc  ",U_kHz, 200E3 , freq ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());





   acpDspWave->fft(&wf_fd_cr);
   wf_fd_cr->crect2polar(&wf_fd_p);
   for( bin=0;bin<N/2 ;bin++)
      {
       wf_fd_p->getData(bin,DspWaveform::wfcMag, tmpWave[mw_chIdx/2][bin]);
      }
   tmpwf->create(N/2,DspWaveform::wftRRect,tmpWave[mw_chIdx/2],"lol");
   sprintf(ddd,"./FilterRef_CH%d",mw_chIdx/2);
   tmpwf->writeAwavFile(ddd);


   #endif
      LOOP_END

#if FALSE
	 //------------------------------------------------------------------------------------
      //----------------------------------  1 kHz AWG filter ------------------------------------------
	 //------------------------------------------------------------------------------------


      setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->setAwgLfFilter(sig(), F_1P4_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

      setChannel( allAcpChannels() );	// enable acp channels
      inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
      wait4Digitizer( sig() );
      inst()->stopAcp(sig());

      ACP_LOOP
	 inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_AWG_F_1P4_KHZ_CH%d",(int)mw_chIdx);
      acpDspWave->setName(saveName);
   sprintf(str,"./LF_AWG_F_1P4_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->writeAwavFile(str);
   LOOP_END



     //------------------------------------------------------------------------------------
      //----------------------------------  5 kHz AWG filter ------------------------------------------
      //------------------------------------------------------------------------------------


   setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->setAwgLfFilter(sig(), F_5_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

   setChannel( allAcpChannels() );	// enable acp channels
   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());

   ACP_LOOP
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_AWG_F_5_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_AWG_F_5_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->writeAwavFile(str);
      LOOP_END



	 //------------------------------------------------------------------------------------
      //----------------------------------  10 kHz AWG filter ------------------------------------------
	 //------------------------------------------------------------------------------------


	 setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->setAwgLfFilter(sig(), F_10_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

      setChannel( allAcpChannels() );	// enable acp channels
      inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
      wait4Digitizer( sig() );
      inst()->stopAcp(sig());

      ACP_LOOP
	 inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_AWG_F_10_KHZ_CH%d",(int)mw_chIdx);
      acpDspWave->setName(saveName);
   sprintf(str,"./LF_AWG_F_10_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->writeAwavFile(str);
      LOOP_END



	 //------------------------------------------------------------------------------------
      //----------------------------------  25 kHz AWG filter ------------------------------------------
	 //------------------------------------------------------------------------------------


	 setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->setAwgLfFilter(sig(), F_25_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

      setChannel( allAcpChannels() );	// enable acp channels
      inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

      inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
      wait4Digitizer( sig() );
      inst()->stopAcp(sig());

      ACP_LOOP
	 inst()->memory()->getWaveform(loopSignal,&acpWave);
      DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_AWG_F_25_KHZ_CH%d",(int)mw_chIdx);
      acpDspWave->setName(saveName);
   sprintf(str,"./LF_AWG_F_25_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->writeAwavFile(str);
      LOOP_END


     //------------------------------------------------------------------------------------
      //----------------------------------  110 kHz AWG filter ------------------------------------------
      //------------------------------------------------------------------------------------


   setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->setAwgLfFilter(sig(), F_110_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ

   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

   setChannel( allAcpChannels() );	// enable acp channels
   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());

   ACP_LOOP
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_AWG_F_110_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_AWG_F_110_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->writeAwavFile(str);
   LOOP_END




//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
/////////////////////////    DIG Filter test            //////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
 setChannel( allAwgChannels() );	// enable acp channels
 inst()->awg()->setAwgLfFilter(sig(), CSC::DMD::BYPASS);     // F_1_KHZ,BYPASS F_1P4_KHZ
 PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);

	 //------------------------------------------------------------------------------------
      //----------------------------------  25 kHz DIG filter ------------------------------------------
      //------------------------------------------------------------------------------------

  setChannel( allAcpChannels() );	// enable acp channels
  inst()->acp()->setAcpLfLowPassFilter(sig(), F_25_KHZ);     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_BYPASS

  PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

   setChannel( allAcpChannels() );	// enable acp channels
   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());

   ACP_LOOP
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_DIG_F_25_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_DIG_F_25_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->writeAwavFile(str);
   LOOP_END


     //------------------------------------------------------------------------------------
      //----------------------------------  100 kHz DIG filter ------------------------------------------
      //------------------------------------------------------------------------------------

  setChannel( allAcpChannels() );	// enable acp channels
  inst()->acp()->setAcpLfLowPassFilter(sig(), F_100_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ

  PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

   setChannel( allAcpChannels() );	// enable acp channels
   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());

   ACP_LOOP
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_DIG_F_100_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_DIG_F_100_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->writeAwavFile(str);
   LOOP_END


     //------------------------------------------------------------------------------------
      //----------------------------------  250 kHz DIG filter ------------------------------------------
      //------------------------------------------------------------------------------------

  setChannel( allAcpChannels() );	// enable acp channels
  inst()->acp()->setAcpLfLowPassFilter(sig(), F_250_KHZ);     // F_1_KHZ,BYPASS F_1P4_KHZ

  PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );

   setChannel( allAcpChannels() );	// enable acp channels
   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   wait4Digitizer( sig() );
   inst()->stopAcp(sig());

   ACP_LOOP
   inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();
   sprintf(saveName,"LF_DIG_F_250_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);
   sprintf(str,"./LF_DIG_F_250_KHZ_CH%d",(int)mw_chIdx);
   acpDspWave->writeAwavFile(str);
   LOOP_END

  #endif


     //------------------------------------------------------------------------------------
	 //----------------------------------  reset ------------------------------------------
	 //------------------------------------------------------------------------------------
	 setChannel( allAwgChannels() );	// enable acp channels
      inst()->awg()->stopAwg( sig());
      setAwgClk( sig() ,LOW_FREQUENCY ,  100E6, CLOCK_1 ,false);


      setChannel( allAcpChannels() );	// enable acp channels
      setAcpClk( sig() ,LOW_FREQUENCY ,  100E6, CLOCK_1 ,false);

      setChannel( allChannels() );	// enable acp channels
   inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);

    delete wf_td;
   	delete wf_fd_cr;
   	delete wf_fd_p; 
   	delete tmpwf; 

      return( result());

}


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////          test HF SQARE test      /////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



void MultiWaveAC_HF_SquareTest::setAcpClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
 {
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 374E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      //inst()->setAwgHfClock(signals,onOff);
      inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      //inst()->setAwgLfClock(signals,onOff);
      inst()->setAcpLfClock(signals,onOff);
   }
}


void MultiWaveAC_HF_SquareTest::setAwgClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
 {
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   signed int divider;
   double ddivider;
   double ddsFreq;

   if(brdVersion >=2)
   {
      maxDDS= 390E6;
      minDDS= 350E6;
      mgtMultiplier=10;
      midDDS = 375E6;
   }

   ddivider = (maxDDS*(double)mgtMultiplier)  /freq;
   divider = (signed int)floor(ddivider );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq

   inst()->clock()->setClockEnable(signals,false);
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);


   if( sigPath == HIGH_FREQUENCY )
   {
      inst()->setAwgHfClock(signals,onOff);
//		inst()->setAcpHfClock(signals,onOff);
   }
   else if ( sigPath == LOW_FREQUENCY )
   {
      inst()->setAwgLfClock(signals,onOff);
//		inst()->setAcpLfClock(signals,onOff);
   }
}

void MultiWaveAC_HF_SquareTest::registerTask()
{
}


void MultiWaveAC_HF_SquareTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("General Parameters/MULTI_WAVE_DIAGS/EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
}


bool MultiWaveAC_HF_SquareTest::test()  	// test 220
{

   double freq;
   char str[200],saveName[200];
   double amplitude;
   signed int N,n;
   string wname;
   CSC::DMD::CSCMuxPath connectionMode;
   int inc;
    const char *testName = "HF square loopback";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;	

   DiagSupportLib::GetCharParameter("EXTERN_AC_LOOP_BACK", m_extAcLoopBackPar);
   if(m_extAcLoopBackPar )
   {
	 connectionMode =MUX_DIFFERENTIAL;
   }
   else
   {
	 connectionMode =MUX_LOOP_BACK;
   }


   // create wave
   N=1024;

   DspWaveform *wf_td;
//   CSCAWGWaveformId wfid;
   string wfname;
   wfname = "HF_AWG_squareSignal";
   wf_td    = new DspWaveform(N, DspWaveform::wftRRect, wfname, false);	    //create time domain real wf

   for( n=0;n<(N/2);n++)
   {
      wf_td->setData(n, DspWaveform::wfcValue, 1.0);
      wf_td->setData(n+N/2, DspWaveform::wfcValue, -1.0);
   }






   //------------------------------------------------------------------------------------
   //--------------------------------- LF AWG setup  1 KHz  -----------------------------
   //------------------------------------------------------------------------------------

   setChannel( allAwgChannels() );	// enable acp channels

   freq = 200E6;
   setAwgClk( sig() ,HIGH_FREQUENCY ,  freq, CLOCK_1 ,true);

   inst()->mux()->connect(sig(),SIGNAL_PATH_HF, connectionMode);   //MUX_LOOP_BACK MUX_DIFFERENTIAL
   inst()->setAwgHfFilter(sig(), CSC::DMD::BYPASS); //F_1P2_MHZ  BYPASS
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait); // settling time for HW
   inst()->setAwgHfRange(sig(),2 V );
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);

   amplitude = 2 V;
   inc = 1;
   CSCMultiWaveArbitraryWave  awgArbWave("hfawg_wave");
   awgArbWave.setDspWaveform(wf_td);
   awgArbWave.setPath( HIGH_FREQUENCY);  	 // set Path
   awgArbWave.setIncrement(inc);	// 0 is 1 word
   awgArbWave.setLoop( LOOP_FOREVER);	// loop forever
   awgArbWave.setAmplitude( amplitude);	// loop forever
   inst()->awg()->memory()->loadWaveform(sig(),&awgArbWave);


   inst()->armAwg(sig(),&awgArbWave);
   inst()->startAwg(sig());


   //------------------------------------------------------------------------------------
   //--------------------------------- ACG setup ----------------------------------------
   //------------------------------------------------------------------------------------
   setChannel( allAcpChannels() );	// enable acp channels

   N=4096;

   freq = 100E6; // bit clk freq
   setAcpClk( sig() ,HIGH_FREQUENCY ,  freq, CLOCK_2 ,true);   // *2.0 weil clock divider auf ADC deactiviert !!!

   // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(HIGH_FREQUENCY);  	 // set Path
   acpWave.setLength(  N );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(sig(),&acpWave);

   inst()->mux()->connect(sig(),SIGNAL_PATH_HF,connectionMode); // MUX_DIFFERENTIAL MUX_LOOP_BACK
   inst()->setAcpHfLowPassFilter(sig(), CSC::DMD::BYPASS);     //F_1P2MHZ  BYPASS F_50_MHZ F_12_MHZ
   inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_50);
   inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_50);
   inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED ); //DIFFERENTIAL SINGLE_ENDED
   inst()->setAcpHfRange(sig(), 1 V, DIFFERENTIAL);
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(),  extra_wait);


   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 100 ms ); // settling time for HW


   inst()->armAcp(sig(),&acpWave);
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );

   inst()->startAcp( sig());
   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
   inst()->waitForAcpCaptureFinish(sig(),100);   // wait max 100 ms

   inst()->stopAcp(sig());


//   char saveName[100];
   double SNR,SDR,SNDR,magFund,dcOffset;


   ACP_LOOP
      inst()->memory()->getWaveform(loopSignal,&acpWave);
   DspWaveform *acpDspWave = acpWave.getDspWaveform();

   sprintf(saveName,"HF_lb_square_CH%d",(int)mw_chIdx);
   acpDspWave->setName(saveName);

   sprintf(str,"./HF_lb_square_CH%d",(int)mw_chIdx);
   acpDspWave->writeAwavFile(str);

   acpDspWave->ratiosMeas(9, NULL, &SNR, &SDR, &SNDR, &magFund, &dcOffset ) ;
   displayDcDataOSI(testId,mw_chIdx,"HF AWG->ACP arb", "1MHz mag fund  ",U_V,   1.8 V , magFund ,100,100,0,  10.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   displayDcDataOSI(autoIncr_mw,mw_chIdx,"HF AWG->ACP arb", "1MHz DC offs   ",U_mV,    0 mV , dcOffset,100,100,50 mV,   0.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   displaydBDataOSI(autoIncr_mw,mw_chIdx,"HF AWG->ACP arb", "1MHz SNR       ",U_dB, 68 dB , SNR     ,100,  0,0,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   displaydBDataOSI(autoIncr_mw,mw_chIdx,"HF AWG->ACP arb", "1MHz SDR       ",U_dB, 78 dB , SDR     ,100,  0,0,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());
   displaydBDataOSI(autoIncr_mw,mw_chIdx,"HF AWG->ACP arb", "1MHz SNDR      ",U_dB, 67 dB , SNDR    ,100,  0,0,100.0,0,0,0,0,DiagSupportLib::GetSlotNumber());

   LOOP_END





      //------------------------------------------------------------------------------------
      //----------------------------------  reset ------------------------------------------
      //------------------------------------------------------------------------------------
      setChannel( allAwgChannels() );	// enable acp channels
   inst()->awg()->stopAwg( sig());
   setAwgClk( sig() ,HIGH_FREQUENCY ,  100E6, CLOCK_1 ,false);


   setChannel( allAcpChannels() );	// enable acp channels
   setAcpClk( sig() ,HIGH_FREQUENCY ,  100E6, CLOCK_1 ,false);

   setChannel( allChannels() );	// enable acp channels
   inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);

   delete wf_td;

   return( result());

}










