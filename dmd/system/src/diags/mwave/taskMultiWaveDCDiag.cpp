#include <iostream>
#include <string>
#include <stdlib.h>
#include <cmath>

#include <taskMultiWaveDCDiag.h>
#include "PhxUtils.h"

#include "TestIDRegistry_chk.h"
static int autoIncr_mw = -10;
static int idStep_mw   = -autoIncr_mw;
static double extra_wait = 0.002;

using namespace std;
using namespace csc;
using namespace CSC::DMD;

using namespace multiwave; 
using namespace multiwave::alarm;
using namespace multiwave::cal;
using namespace multiwave::eeprom;

void MultiWaveDCLFAwgBaselineTest::registerTask()
{
}        

void MultiWaveDCLFAwgBaselineTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);
}

bool MultiWaveDCLFAwgBaselineTest::test()
{
	double freq;
	signed int divider;
	double amplitude;
	string wname;
	double defaultFrequ,mgtFreq;
	
	csc::UINT32	brdVersion = inst()->getBoardVersion(sig());
	bool localFail;
	
	const char *testName = "LF AWG Baseline";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;
    int ml_testId;
    int chan_testId;
    int main_testId = 0;
		
	bool breakEnable = false;
	char breakMessageSrt[2000];
	char breakMessageTest[2000];
	char breakMessageLine[2000];
	char breakMessageSetup[2000];
	char breakMessageResults[2000];
	char breakMessageConnection[2000];

    DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);

	if( m_breakEnablePar )
	{
		breakEnable =true;
	}

	//------------------------------------------------------------------------------------
	//--------------------------------- power up DDS and LF_ADC    -----------------------
	//------------------------------------------------------------------------------------
	
	setChannel( allAwgChannels() );	// enable awg channels
	
	defaultFrequ = 570E6;
	if(brdVersion >=2)
	{
		defaultFrequ = 356E6;
	}
	int mgtMultiplier=10;
	
	mgtFreq = defaultFrequ * mgtMultiplier;
	

	//------------------------------------------------------------------------------------      
	//--------------------------------- LF AWG setup ----------------------------------------
	//------------------------------------------------------------------------------------  
		
	inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DIFFERENTIAL);
		
	freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq
	divider = (signed int)(mgtFreq /freq +0.5 );
	freq *= divider ;                        // mgt freq
	freq = freq / (double)mgtMultiplier;

	inst()->awg()->clock()->setClockEnable(sig(),false);
	inst()->dds()->setRefFrequency(sig(),CLOCK_1,freq);
	inst()->awg()->clock()->setClockDivider(sig(),CLOCK_1,divider);
	inst()->awg()->clock()->setClockEnable(sig(),true);
	inst()->awg()->setAwgLfClock(sig(),true);
	inst()->awg()->setAwgLfFilter(sig(), F_1P4_KHZ);     // F_1_KHZ,CSC::DMD::BYPASS
	PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
	inst()->awg()->setAwgLfRange(sig(),10 V );  // 10 V for optimum THD, 
	PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
	
	
	amplitude = 1 V;
	amplitude = 0 V;
	CSCMultiWaveSineWave sinWave("sin_wave");
	sinWave.setPath(LOW_FREQUENCY);	// set Path
	sinWave.setPhaseOffset( 0 );			// set Pahse Offset (setOffset is obsolete)	
	sinWave.setAmplitude(amplitude);				// set Amplitude
	inst()->armAwg(sig(),&sinWave);
	inst()->awg()->stopAwg( sig() );      // force 0V DC
	
	double baseP,baseN;
	
	baseP=   0 V;
	baseN = -0 V;
	
	inst()->awg()->setAwgLfBaseline(sig(), baseP,  baseN );
	
	//------------------------------------------------------------------------------------      
	//--------------------------------- PMU setup ----------------------------------------
	//------------------------------------------------------------------------------------
	  
	inst()->pmu()->linkFS(sig(),  true );   
	inst()->pmu()->turnOff(sig());  
	inst()->pmu()->setForceMode(sig(),IFVM );
	inst()->pmu()->setMultiple(sig(), 100 );
	inst()->pmu()->setVClampPositive(sig(),15 V) ;   
	inst()->pmu()->setVClampNegative(sig(),- 5 V) ;   
	inst()->pmu()->setVMeasRange(sig(),11,-4);
	inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);
		
	//////////////////////////////////////////////////////////////////////////////////////////////////////////        
	double results[8];  
	
	inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_P);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	
    ml_testId = main_testId;
	ML_BEGIN;	 
	localFail = false;	 
	inst()->awg()->setAwgLfBaseline(sig(), 0 V,  baseN );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	inst()->pmu()->trigger(sig());
    chan_testId = ml_testId;
	AWG_LOOP;
        testId = chan_testId;
		inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
		localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG baseline","baseP  0 V",U_V,0,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	LOOP_END;
	if( breakEnable )
	{
		sprintf(breakMessageTest,      "LF AWG baseline -> baseP  0 V\n");
		sprintf(breakMessageLine,      "________________________________________________________________________________\n");
		sprintf(breakMessageConnection,"Connection: LF AWG -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
		sprintf(breakMessageSetup,     "Setup     :\tLF AWG: FV 0Vdc, PMU: MV\n");
		sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
		snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
		if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
	}
	ML_END(localFail);
	
    ml_testId = main_testId + 4 * idStep_mw;
	ML_BEGIN;	 
	localFail = false;	 
	inst()->awg()->setAwgLfBaseline(sig(), -4 V,  baseN );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	inst()->pmu()->trigger(sig());
    chan_testId = ml_testId;
	AWG_LOOP;
        testId = chan_testId;
		inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
		localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG baseline","baseP -4 V",U_V,-4,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	LOOP_END;
	if( breakEnable )
	{
		sprintf(breakMessageTest,      "LF AWG baseline -> baseP -4 V\n");
		sprintf(breakMessageLine,      "________________________________________________________________________________\n");
		sprintf(breakMessageConnection,"Connection: LF AWG -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
		sprintf(breakMessageSetup,     "Setup     :\tLF AWG: FV 0Vdc, PMU: MV\n");
		sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
		snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
		if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
	}
	ML_END(localFail);
	
    ml_testId = main_testId + 8 * idStep_mw;
	ML_BEGIN;	 
	localFail = false;	 
	inst()->awg()->setAwgLfBaseline(sig(), 10 V,  baseN );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	inst()->pmu()->trigger(sig());
    chan_testId = ml_testId;
	AWG_LOOP;
        testId = chan_testId;
		inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
		localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG baseline","baseP 10 V",U_V,10,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	LOOP_END;
	if( breakEnable )
	{
		sprintf(breakMessageTest,      "LF AWG baseline -> baseP 10 V\n");
		sprintf(breakMessageLine,      "________________________________________________________________________________\n");
		sprintf(breakMessageConnection,"Connection: LF AWG -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
		sprintf(breakMessageSetup,     "Setup     :\tLF AWG: FV 0Vdc, PMU: MV\n");
		sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
		snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
		if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
	}
	ML_END(localFail);
	
	inst()->awg()->setAwgLfBaseline(sig(), 0 V,  baseN );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
		
	inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_N);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
		
    ml_testId = main_testId + 12 * idStep_mw;
	ML_BEGIN;	 
	localFail = false;	 
	inst()->awg()->setAwgLfBaseline(sig(), baseP,  0 V );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	inst()->pmu()->trigger(sig());
    chan_testId = ml_testId;
	AWG_LOOP;
        testId = chan_testId;
		inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
		localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG baseline","baseN 0 V",U_V,0,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	LOOP_END;
	if( breakEnable )
	{
		sprintf(breakMessageTest,      "LF AWG baseline -> baseN  0 V\n");
		sprintf(breakMessageLine,      "________________________________________________________________________________\n");
		sprintf(breakMessageConnection,"Connection: LF AWG -> DIFFERENTIAL, PMU -> SINGLE_N, GNDsense -> AGND\n");
		sprintf(breakMessageSetup,     "Setup     :\tLF AWG: FV 0Vdc, PMU: MV\n");
		sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
		snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
		if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
	}
	ML_END(localFail);
	
    ml_testId = main_testId + 16 * idStep_mw;
	ML_BEGIN;	 
	localFail = false;	 
	inst()->awg()->setAwgLfBaseline(sig(), baseP,  -4 V );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	inst()->pmu()->trigger(sig());
    chan_testId = ml_testId;
	AWG_LOOP;
        testId = chan_testId;
		inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
		localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG baseline","baseN -4 V",U_V,-4,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	LOOP_END;
	if( breakEnable )
	{
		sprintf(breakMessageTest,      "LF AWG baseline -> baseN -4 V\n");
		sprintf(breakMessageLine,      "________________________________________________________________________________\n");
		sprintf(breakMessageConnection,"Connection: LF AWG -> DIFFERENTIAL, PMU -> SINGLE_N, GNDsense -> AGND\n");
		sprintf(breakMessageSetup,     "Setup     :\tLF AWG: FV 0Vdc, PMU: MV\n");
		sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
		snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
		if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
	}
	ML_END(localFail);
	
    ml_testId = main_testId + 20 * idStep_mw;
	ML_BEGIN;	 
	localFail = false;	 
	inst()->awg()->setAwgLfBaseline(sig(), baseP,  10 V );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	inst()->pmu()->trigger(sig());
    chan_testId = ml_testId;
	AWG_LOOP;
        testId = chan_testId;
		inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
		localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG baseline","baseN 10 V",U_V,10,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	LOOP_END;
	if( breakEnable )
	{
		sprintf(breakMessageTest,      "LF AWG baseline -> baseN 10 V\n");
		sprintf(breakMessageLine,      "________________________________________________________________________________\n");
		sprintf(breakMessageConnection,"Connection: LF AWG -> DIFFERENTIAL, PMU -> SINGLE_N, GNDsense -> AGND\n");
		sprintf(breakMessageSetup,     "Setup     :\tLF AWG: FV 0Vdc, PMU: MV\n");
		sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
		snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
		if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
	}
	ML_END(localFail);
	
	//------------------------------------------------------------------------------------      
	//----------------------------------  LF AWG reset ------------------------------------------
	//------------------------------------------------------------------------------------         
	
	inst()->awg()->setAwgLfBaseline(sig(), 0 V,  0 V );
	inst()->mux()->connect(sig()  , PMU_PATH , MUX_DISCONNECT);
	
		inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);
	inst()->awg()->setAwgLfClock(sig(),false);
	inst()->awg()->clock()->setClockEnable(sig(),false);
	
	return( result());
}

void MultiWaveDCHFAwgBaselineTest::registerTask()
{
}


void MultiWaveDCHFAwgBaselineTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);
}


bool MultiWaveDCHFAwgBaselineTest::test()
{
	
	double freq;
	signed int divider;	
	double amplitude;
	string wname;
	double defaultFrequ,mgtFreq;
	
	const char *testName = "HF AWG Baseline";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int main_testId = 0;
	int ml_testId = 0;
	int chan_testId = 0;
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

	//------------------------------------------------------------------------------------      
	//--------------------------------- power up DDS and LF_ADC    -----------------------
	//------------------------------------------------------------------------------------  
	
	defaultFrequ = 570E6;
	if(brdVersion >=2)
	{
		defaultFrequ = 356E6;
	}
	int mgtMultiplier = 10;
	mgtFreq = defaultFrequ * mgtMultiplier;

	setChannel( allAwgChannels() );	// enable awg channels

	//------------------------------------------------------------------------------------      
	//--------------------------------- PMU setup ----------------------------------------
	//------------------------------------------------------------------------------------  
	
	inst()->pmu()->linkFS(sig(),  true );   
	inst()->pmu()->turnOff(sig());  
	inst()->pmu()->setForceMode(sig(),IFVM );
	
	inst()->pmu()->setMultiple(sig(), 100 );
	inst()->pmu()->setVClampPositive(sig(),15 V) ;   
	inst()->pmu()->setVClampNegative(sig(),- 5 V) ;   
	inst()->pmu()->setVMeasRange(sig(),11,-4);
	inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);

	//------------------------------------------------------------------------------------      
	//--------------------------------- HF AWG setup ----------------------------------------
	//------------------------------------------------------------------------------------  
		
	inst()->mux()->connect(sig()  , SIGNAL_PATH_HF , MUX_DIFFERENTIAL);
		
	freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq
	divider = (signed int)(mgtFreq /freq +0.5 );
	freq *= divider ;                        // mgt freq
	freq = freq / (double)mgtMultiplier;
			
	inst()->awg()->clock()->setClockEnable(sig(),false);
	inst()->dds()->setRefFrequency(sig(),CLOCK_1,freq);
	inst()->awg()->clock()->setClockDivider(sig(),CLOCK_1,divider);
	inst()->awg()->clock()->setClockEnable(sig(),true);
	inst()->awg()->setAwgHfClock(sig(),true);
	inst()->awg()->setAwgHfFilter(sig(), F_1P2_MHZ);     // F_1_KHZ,CSC::DMD::BYPASS
	PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
	inst()->awg()->setAwgHfRange(sig(),3 V );  // 3 V for optimum THD, 
	PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
	
	amplitude = 1 V;
	CSCMultiWaveSineWave sinWaveHF("sin_waveHF");
	sinWaveHF.setPath(HIGH_FREQUENCY);	// set Path
	sinWaveHF.setPhaseOffset( 0 );			// set Pahse Offset (setOffset is obsolete)	
	sinWaveHF.setAmplitude(amplitude);				// set Amplitude
	inst()->armAwg(sig(),&sinWaveHF);
	inst()->awg()->stopAwg( sig() );      // force 0V DC
	
	double baseP,baseN;
	
	baseP=   0 V;
	baseN = -0 V;
	
	inst()->awg()->setAwgHfBaseline(sig(), baseP,  baseN );
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////////        
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////////        
	double results[8];  

	inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_P);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	
    ml_testId = main_testId;
	ML_BEGIN;	 
	localFail = false;	 
	inst()->awg()->setAwgHfBaseline(sig(), 0 V,  baseN );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	inst()->pmu()->trigger(sig());
    chan_testId = ml_testId;
	AWG_LOOP;
        testId = chan_testId;
		inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
		localFail += displayDcDataOSI(testId,mw_chIdx,"HF AWG baseline","baseP  0 V",U_V,0,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	LOOP_END;
	if( breakEnable )
	{
		sprintf(breakMessageTest,      "HF AWG baseline -> baseP  0 V\n");
		sprintf(breakMessageLine,      "________________________________________________________________________________\n");
		sprintf(breakMessageConnection,"Connection: HF AWG -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
		sprintf(breakMessageSetup,     "Setup     :\tHF AWG: FV 0Vdc, PMU: MV\n");
		sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
		snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
		if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
	}
	ML_END(localFail);
	
    ml_testId = main_testId + 4 * idStep_mw;
	ML_BEGIN;	 
	localFail = false;	 
	inst()->awg()->setAwgHfBaseline(sig(), -3 V,  baseN );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	inst()->pmu()->trigger(sig());
    chan_testId = ml_testId;
	AWG_LOOP;
        testId = chan_testId;
		inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
		localFail += displayDcDataOSI(testId,mw_chIdx,"HF AWG baseline","baseP  -3 V",U_V,-3,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	LOOP_END;
	if( breakEnable )
	{
		sprintf(breakMessageTest,      "HF AWG baseline -> baseP -3 V\n");
		sprintf(breakMessageLine,      "________________________________________________________________________________\n");
		sprintf(breakMessageConnection,"Connection: HF AWG -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
		sprintf(breakMessageSetup,     "Setup     :\tHF AWG: FV 0Vdc, PMU: MV\n");
		sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
		snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
		if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
	}
	ML_END(localFail);
	
    ml_testId = main_testId + 8 * idStep_mw;
	ML_BEGIN;	 
	localFail = false;	 
	inst()->awg()->setAwgHfBaseline(sig(), 3 V,  baseN );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	inst()->pmu()->trigger(sig());
    chan_testId = ml_testId;
	AWG_LOOP;
        testId = chan_testId;
		inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
		localFail += displayDcDataOSI(testId,mw_chIdx,"HF AWG baseline","baseP  3 V",U_V,3,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	LOOP_END;
	if( breakEnable )
	{
		sprintf(breakMessageTest,      "HF AWG baseline -> baseP  3 V\n");
		sprintf(breakMessageLine,      "________________________________________________________________________________\n");
		sprintf(breakMessageConnection,"Connection: HF AWG -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
		sprintf(breakMessageSetup,     "Setup     :\tHF AWG: FV 0Vdc, PMU: MV\n");
		sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
		snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
		if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
	}
	ML_END(localFail);
	
	inst()->awg()->setAwgHfBaseline(sig(), 0 V,  baseN );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
		
	inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_N);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
		
    ml_testId = main_testId + 12 * idStep_mw;
	ML_BEGIN;	 
	localFail = false;	 
	inst()->awg()->setAwgHfBaseline(sig(), baseP,  0 V );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	inst()->pmu()->trigger(sig());
    chan_testId = ml_testId;
	AWG_LOOP;
        testId = chan_testId;
		inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
		localFail += displayDcDataOSI(testId,mw_chIdx,"HF AWG baseline","baseN  0 V",U_V,0,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	LOOP_END;
	if( breakEnable )
	{
		sprintf(breakMessageTest,      "HF AWG baseline -> baseN  0 V\n");
		sprintf(breakMessageLine,      "________________________________________________________________________________\n");
		sprintf(breakMessageConnection,"Connection: HF AWG -> DIFFERENTIAL, PMU -> SINGLE_N, GNDsense -> AGND\n");
		sprintf(breakMessageSetup,     "Setup     :\tHF AWG: FV 0Vdc, PMU: MV\n");
		sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
		snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
		if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
	}
	ML_END(localFail);
	
    ml_testId = main_testId + 16 * idStep_mw;
	ML_BEGIN;	 
	localFail = false;	 
	inst()->awg()->setAwgHfBaseline(sig(), baseP,  -3 V );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	inst()->pmu()->trigger(sig());
    chan_testId = ml_testId;
	AWG_LOOP;
        testId = chan_testId;
		inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
		localFail += displayDcDataOSI(testId,mw_chIdx,"HF AWG baseline","baseN  -3 V",U_V,-3,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	LOOP_END;
	if( breakEnable )
	{
		sprintf(breakMessageTest,      "HF AWG baseline -> baseN -3 V\n");
		sprintf(breakMessageLine,      "________________________________________________________________________________\n");
		sprintf(breakMessageConnection,"Connection: HF AWG -> DIFFERENTIAL, PMU -> SINGLE_N, GNDsense -> AGND\n");
		sprintf(breakMessageSetup,     "Setup     :\tHF AWG: FV 0Vdc, PMU: MV\n");
		sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
		snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
		if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
	}
	ML_END(localFail);
	
    ml_testId = main_testId + 20 * idStep_mw;
	ML_BEGIN;	 
	localFail = false;	 
	inst()->awg()->setAwgHfBaseline(sig(), baseP,  3 V );
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	inst()->pmu()->trigger(sig());
    chan_testId = ml_testId;
	AWG_LOOP;
        testId = chan_testId;
		inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
		localFail += displayDcDataOSI(testId,mw_chIdx,"HF AWG baseline","baseN  3 V",U_V,3,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
	LOOP_END;
	if( breakEnable )
	{
		sprintf(breakMessageTest,      "HF AWG baseline -> baseN  3 V\n");
		sprintf(breakMessageLine,      "________________________________________________________________________________\n");
		sprintf(breakMessageConnection,"Connection: HF AWG -> DIFFERENTIAL, PMU -> SINGLE_N, GNDsense -> AGND\n");
		sprintf(breakMessageSetup,     "Setup     :\tHF AWG: FV 0Vdc, PMU: MV\n");
		sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
		snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
		if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
	}
	ML_END(localFail);
	
	inst()->awg()->setAwgHfBaseline(sig(), baseP,  baseP );
	inst()->mux()->connect(sig()  , PMU_PATH , MUX_DISCONNECT);
	
	//------------------------------------------------------------------------------------      
	//----------------------------------  HF AWG reset -----------------------------------
	//------------------------------------------------------------------------------------ 
	        
	inst()->mux()->connect(sig()  , SIGNAL_PATH_HF , MUX_DISCONNECT);
	inst()->awg()->setAwgHfClock(sig(),false);  
	inst()->awg()->clock()->setClockEnable(sig(),false);  		

	return( result());
}

void MultiWaveDCLFAwgTest::registerTask()
{
}

void MultiWaveDCLFAwgTest::setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
{
	csc::UINT32	brdVersion = inst()->getBoardVersion(sig());
	
	double midDDS = 570E6;
	double maxDDS= 600E6;
	double minDDS= 550E6;
	double mgtMultiplier=4;
	signed int divider;
	double ddsFreq;

	if(brdVersion >=2)
	{
		maxDDS= 400E6;
		minDDS= 350E6;
		mgtMultiplier=10;
		midDDS = 356E6;
	}
	
		
	divider = (signed int)(  ( midDDS *mgtMultiplier)  /freq +0.5 );
	ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq
	
	inst()->clock()->setClockEnable(signals,false);
	inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
	inst()->clock()->setClockDivider(signals,dds,divider);
	inst()->clock()->setClockEnable(signals,true);


	if( sigPath == HIGH_FREQUENCY )
	{
		inst()->setAwgHfClock(signals,onOff);
		//inst()->setAcpHfClock(signals,onOff);    
	}
	else if ( sigPath == LOW_FREQUENCY )
	{
		inst()->setAwgLfClock(signals,onOff);  
		//inst()->setAcpLfClock(signals,onOff);  
	}
}

void MultiWaveDCLFAwgTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);
}


bool MultiWaveDCLFAwgTest::test()
{
	char str[200];
	signed int n;
	string wname;
	double polCorr=1;
	bool localFail;
	
	bool breakEnable = false;
	char breakMessageSrt[2000];
	char breakMessageTest[2000];
	char breakMessageLine[2000];
	char breakMessageSetup[2000];
	char breakMessageResults[2000];
	char breakMessageConnection[2000];

	const char *testName = "LF AWG DC Test";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;

    DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);

	if( m_breakEnablePar )
	{
			breakEnable =true;
	}

	setChannel( allAwgChannels() );	// enable awg channels
	
	signed int N=64;
	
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
	
	inst()->awg()->memory()->loadWaveform(sig(),&pFS);
	
	
	CSCMultiWaveArbitraryWave  nFS("nFSwave");
	nFS.setDspWaveform(wf_nFS);
	nFS.setPath( LOW_FREQUENCY);  	 // set Path
	nFS.setIncrement(1);	// 0 is 1 word
	nFS.setLoop( LOOP_FOREVER);	// loop forever
	nFS.setAmplitude( 2 V);				// set Amplitude
	
	inst()->awg()->memory()->loadWaveform(sig(),&nFS);
	
	//------------------------------------------------------------------------------------
	//--------------------------------- LF AWG setup -------------------------------------
	//------------------------------------------------------------------------------------
		
	pFS.setAmplitude( 0 V);				// set Amplitude
	inst()->setGain(sig(), LOW_FREQUENCY, 0, 1);
	inst()->armAwg(sig(),&pFS);
	inst()->awg()->stopAwg( sig() );      // force 0V DC
	
	double baseP=0 ,baseN=0;
	
	inst()->awg()->setAwgLfBaseline(sig(), baseP,  baseN );
	inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DIFFERENTIAL);
	setClk( sig() ,LOW_FREQUENCY ,  10E6, CLOCK_1 ,true);
	
	//------------------------------------------------------------------------------------      
	//--------------------------------- PMU setup ----------------------------------------
	//------------------------------------------------------------------------------------  
	
	inst()->pmu()->linkFS(sig(),  true );
	inst()->pmu()->turnOff(sig());
	inst()->pmu()->setForceMode(sig(),IFVM );
	inst()->pmu()->setMultiple(sig(), 100 );
	inst()->pmu()->setVClampPositive(sig(),15 V) ;   
	inst()->pmu()->setVClampNegative(sig(),- 5 V) ;   
	inst()->pmu()->setVMeasRange(sig(),11,-4);
	inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);
		
	//////////////////////////////////////////////////////////////////////////////////////////////////////////        
	
	double results[8];
	
	double ranges[]={10,5,2.5,1.25};
	double pFSval[]={ 10.0, 5.0 , 2.5 , 1.25};
	double nFSval[]={ -4.0, -4.0 , -2.5 , -1.25};

	CSCFilterSelections lfFilter[]= {    CSC::DMD::BYPASS,
																F_1P4_KHZ,
																F_5_KHZ,
																F_10_KHZ,
																F_25_KHZ,
																F_110_KHZ};
	double lfFilterVal[]={ 0 , 1.4 , 5.0 , 10 , 25 , 110 };
	CSCMuxPath sigPath[] =  {MUX_SINGLE_P , MUX_SINGLE_N };
	
	// disconnect everything
	
	signed int rangeIdx,filtIdx, sigPathIdx;
	
	sigPathIdx = 0;
	for ( filtIdx =0 ; filtIdx < 6 ;filtIdx++)
	{

		for (rangeIdx = 0 ; rangeIdx < 4 ; rangeIdx ++)
		{
			inst()->awg()->setAwgLfFilter(sig(), lfFilter[filtIdx] );     // F_1_KHZ,CSC::DMD::BYPASS
			PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
			inst()->awg()->setAwgLfRange(sig(),ranges[rangeIdx] );  // 10 V for optimum THD,
			PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
			inst()->mux()->connect(sig()  , PMU_PATH , sigPath[sigPathIdx]);

			pFS.setAmplitude(pFSval[rangeIdx]);		// set Amplitude

			inst()->setGain(sig(), LOW_FREQUENCY, pFS.getAmplitude(), 1);
			inst()->armAwg(sig(),&pFS);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
			inst()->startAwg(sig());
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			ML_BEGIN;	 
			localFail = false;	 
			sprintf(str,"R%5.2fV LPF%5.1fkHz %5.2fV",ranges[rangeIdx] , lfFilterVal[filtIdx] ,pFSval[rangeIdx]);
			inst()->pmu()->trigger(sig());

            testId = ((4 * filtIdx +  rangeIdx) * 3) * idStep_mw;
			AWG_LOOP;
				inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
				results[mw_chIdx]*=polCorr;
				localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG DC pos",str   ,U_V, pFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			LOOP_END;

			if( breakEnable )
			{
				sprintf(breakMessageTest,      "LF AWG DC pos -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: LF AWG -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tLF AWG: FV=%3.1fV Range=%3.1fV LPF=%3.1fkHz, PMU: MV\n",pFSval[rangeIdx],ranges[rangeIdx],lfFilterVal[filtIdx]);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	
			inst()->stopAwg(sig());
			
			nFS.setAmplitude(nFSval[rangeIdx]);		// set Amplitude
			inst()->setGain(sig(), LOW_FREQUENCY, nFS.getAmplitude(), 1);
			inst()->armAwg(sig(),&nFS);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
			inst()->startAwg(sig());
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

			ML_BEGIN;	 
			localFail = false;	 
			sprintf(str,"R%5.2fV LPF%5.1fkHz %5.2fV",ranges[rangeIdx] , lfFilterVal[filtIdx] ,nFSval[rangeIdx]);
			inst()->pmu()->trigger(sig());

            testId = ((4 * filtIdx +  rangeIdx) * 3 + 1) * idStep_mw;
			AWG_LOOP;
				inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
				results[mw_chIdx]*=polCorr;
				localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG DC pos",str   ,U_V, nFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			LOOP_END;

			if( breakEnable )
			{
				sprintf(breakMessageTest,      "LF AWG DC pos -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: LF AWG -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tLF AWG: FV=%3.1fV Range=%3.1fV LPF=%3.1fkHz, PMU: MV\n",nFSval[rangeIdx],ranges[rangeIdx],lfFilterVal[filtIdx]);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	
			inst()->stopAwg(sig());

			pFS.setAmplitude( 0 V);		// set Amplitude
			inst()->setGain(sig(), LOW_FREQUENCY, pFS.getAmplitude(), 1);
			inst()->armAwg(sig(),&pFS);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
			inst()->startAwg(sig());
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
	
			ML_BEGIN;	 
			localFail = false;	 
			sprintf(str,"R%5.2fV LPF%5.1fkHz %5.2fV",ranges[rangeIdx] , lfFilterVal[filtIdx] ,0.0 V);
			inst()->pmu()->trigger(sig());
            testId = ((4 * filtIdx +  rangeIdx) * 3 + 2) * idStep_mw;
			AWG_LOOP;
				inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
				results[mw_chIdx]*=polCorr;
				localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG DC pos",str   ,U_V, 0 V ,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			LOOP_END;

			if( breakEnable )
			{
				sprintf(breakMessageTest,      "LF AWG DC pos -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: LF AWG -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tLF AWG: FV=%3.1fV Range=%3.1fV LPF=%3.1fkHz, PMU: MV\n",0.0,ranges[rangeIdx],lfFilterVal[filtIdx]);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	
			inst()->stopAwg(sig());

		}
	}

       //////////////////////////////////////////////   neg output /////////////////////////////////////////////////////////////

	sigPathIdx = 1;
	for ( filtIdx =0 ; filtIdx < 6 ;filtIdx++)
	{

		for (rangeIdx = 0 ; rangeIdx < 4 ; rangeIdx ++)
		{
			inst()->awg()->setAwgLfFilter(sig(), lfFilter[filtIdx] );     // F_1_KHZ,CSC::DMD::BYPASS
			PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
			inst()->awg()->setAwgLfRange(sig(),ranges[rangeIdx] );  // 10 V for optimum THD,
			PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
			inst()->mux()->connect(sig()  , PMU_PATH , sigPath[sigPathIdx]);

			pFS.setAmplitude(-pFSval[rangeIdx]);		// set Amplitude

			inst()->setGain(sig(), LOW_FREQUENCY, pFS.getAmplitude(), 1);
			inst()->armAwg(sig(),&pFS);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
			inst()->startAwg(sig());
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

			ML_BEGIN;	 
			localFail = false;	 
			sprintf(str,"R%5.2fV LPF%5.1fkHz %5.2fV",ranges[rangeIdx] , lfFilterVal[filtIdx] ,pFSval[rangeIdx]);
			inst()->pmu()->trigger(sig());

            testId = ((4 * filtIdx +  rangeIdx) + 100) * idStep_mw;
			AWG_LOOP;
				inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
				results[mw_chIdx]*=polCorr;
				localFail += displayDcDataOSI(testId,mw_chIdx,"LF AWG DC neg",str   ,U_V, pFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			LOOP_END;

			if( breakEnable )
			{
				sprintf(breakMessageTest,      "LF AWG DC neg -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: LF AWG -> DIFFERENTIAL, PMU -> SINGLE_N, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tLF AWG: FV=%3.1fV Range=%3.1fV LPF=%3.1fkHz, PMU: MV\n",pFSval[rangeIdx],ranges[rangeIdx],lfFilterVal[filtIdx]);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	
			inst()->stopAwg(sig());
			
			}
			}
	
	inst()->mux()->connect(sig()  , PMU_PATH    , MUX_DISCONNECT);
	inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);

	inst()->awg()->memory()->removeWaveform(sig(),&pFS);
	inst()->awg()->memory()->removeWaveform(sig(),&nFS);

	delete wf_pFS;
	delete wf_nFS;

	return( result());

}

void MultiWaveDCHFAwgTest::registerTask()
{
}

void MultiWaveDCHFAwgTest::setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
 {
	csc::UINT32	brdVersion = inst()->getBoardVersion(sig());

	double midDDS = 570E6;
	double maxDDS= 600E6;
	double minDDS= 550E6;
	double mgtMultiplier=4;
	signed int divider;
	double ddsFreq;
	
	if(brdVersion >=2)
	{
		maxDDS= 400E6;
		minDDS= 350E6;
		mgtMultiplier=10;
		midDDS = 356E6;
	}

	divider = (signed int)(  ( midDDS *mgtMultiplier)  /freq +0.5 );
	ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq
	
	inst()->clock()->setClockEnable(signals,false);
	inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
	inst()->clock()->setClockDivider(signals,dds,divider);
	inst()->clock()->setClockEnable(signals,true);  		
	

	if( sigPath == HIGH_FREQUENCY )
	{
		inst()->setAwgHfClock(signals,onOff);
		//inst()->setAcpHfClock(signals,onOff);    
	}
	else if ( sigPath == LOW_FREQUENCY )
	{
		inst()->setAwgLfClock(signals,onOff);  
		//inst()->setAcpLfClock(signals,onOff);  
	}   
}

void MultiWaveDCHFAwgTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);
}

bool MultiWaveDCHFAwgTest::test()
{

	char str[200];
	signed int n;
	string wname;
	bool localFail;
	
	const char *testName = "HF AWG DC Test";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;	
	bool breakEnable = false;
	char breakMessageSrt[2000];
	char breakMessageTest[2000];
	char breakMessageLine[2000];
	char breakMessageSetup[2000];
	char breakMessageResults[2000];
	char breakMessageConnection[2000];

    DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);

	if( m_breakEnablePar )
	{
			breakEnable =true;
	}

	setChannel( allAwgChannels() );	// enable awg channels
	
	//------------------------------------------------------------------------------------
	//--------------------------------- power up DDS and LF_ADC    -----------------------
	//------------------------------------------------------------------------------------

	signed int N=64;
	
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
	
	inst()->awg()->memory()->loadWaveform(sig(),&pFS);
	
	
	CSCMultiWaveArbitraryWave  nFS("nFSwave");
	nFS.setDspWaveform(wf_nFS);
	nFS.setDspWaveform(wf_pFS);
	nFS.setPath( HIGH_FREQUENCY);  	 // set Path
	nFS.setIncrement(1);	// 0 is 1 word
	nFS.setLoop( LOOP_FOREVER);	// loop forever
	nFS.setAmplitude( 2 V);				// set Amplitude
	
	inst()->awg()->memory()->loadWaveform(sig(),&nFS);
	
	//------------------------------------------------------------------------------------
	//--------------------------------- LF AWG setup ----------------------------------------
	//------------------------------------------------------------------------------------  
	
	inst()->mux()->connect(sig()  , SIGNAL_PATH_HF , MUX_DIFFERENTIAL);
	setClk( sig() ,HIGH_FREQUENCY ,  100E6, CLOCK_1 ,true);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
	
	pFS.setAmplitude(0 V);				// set Amplitude
	inst()->setGain(sig(), HIGH_FREQUENCY, pFS.getAmplitude(), 1);
	inst()->armAwg(sig(),&pFS);
	inst()->awg()->stopAwg( sig() );      // force 0V DC	
	inst()->awg()->setAwgHfBaseline(sig(), 0 V,  0 V );
	
	
	//------------------------------------------------------------------------------------      
	//--------------------------------- PMU setup ----------------------------------------
	//------------------------------------------------------------------------------------
	
	inst()->pmu()->linkFS(sig(),  true );   
	inst()->pmu()->turnOff(sig());
	inst()->pmu()->setForceMode(sig(),IFVM );
	inst()->pmu()->setMultiple(sig(), 100 );
	inst()->pmu()->setVClampPositive(sig(),15 V) ;
	inst()->pmu()->setVClampNegative(sig(),- 5 V) ;   
	inst()->pmu()->setVMeasRange(sig(),11,-4);
	inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);
	
			
	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	double results[8];
	
	double ranges[]={3.3, 2.0 , 1.0 , 0.50 };
	double pFSval[]={3.0, 2.0 , 1.0 , 0.50 };
	double nFSval[]={-3.0, -2.0 , -1.0 , -0.50 };
		
	CSCFilterSelections hfFilter[]= {    CSC::DMD::BYPASS,
																F_1P2_MHZ,
																F_12_MHZ,
																F_100_MHZ};
	double hfFilterVal[]={ 0 , 1.2 , 12 , 50  }; 
	
	CSCMuxPath sigPath[] =  {MUX_SINGLE_P , MUX_SINGLE_N };
	// disconnect everything
	signed int rangeIdx,filtIdx, sigPathIdx;
	
	sigPathIdx = 0;
	for ( filtIdx =0 ; filtIdx < 4 ;filtIdx++)
	{

		for (rangeIdx = 0 ; rangeIdx < 4 ; rangeIdx ++)
		{
			inst()->awg()->setAwgHfFilter(sig(), hfFilter[filtIdx] );     // F_1_KHZ,CSC::DMD::BYPASS
			PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
			inst()->awg()->setAwgHfRange(sig(),ranges[rangeIdx] );  // 10 V for optimum THD,
			PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
			inst()->mux()->connect(sig()  , PMU_PATH , sigPath[sigPathIdx]);

			pFS.setAmplitude(pFSval[rangeIdx]);		// set Amplitude
			inst()->setGain(sig(), HIGH_FREQUENCY, pFS.getAmplitude(), 1);
			inst()->armAwg(sig(),&pFS);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
			inst()->startAwg(sig());
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

			ML_BEGIN;	 
			localFail = false;	 
			inst()->pmu()->trigger(sig());
			sprintf(str,"R%5.2fV LPF%5.1fMHz %5.2fV",ranges[rangeIdx] , hfFilterVal[filtIdx] ,pFSval[rangeIdx]);

            testId = ((4 * filtIdx +  rangeIdx) * 3 + 0) * idStep_mw;
			AWG_LOOP;
				inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
				localFail += displayDcDataOSI(testId,mw_chIdx,"HF AWG DC pos",str   ,U_V, pFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			LOOP_END;

			if( breakEnable )
			{
				sprintf(breakMessageTest,      "HF AWG DC pos -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: HF AWG -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tHF AWG: FV=%3.1fV Range=%3.1fV LPF=%3.1fMHz, PMU: MV\n",pFSval[rangeIdx],ranges[rangeIdx],hfFilterVal[filtIdx]);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	
			inst()->stopAwg(sig());

			nFS.setAmplitude(nFSval[rangeIdx]);		// set Amplitude
			inst()->setGain(sig(), HIGH_FREQUENCY, nFS.getAmplitude(), 1);
			inst()->armAwg(sig(),&nFS);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
			inst()->startAwg(sig());
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			
			ML_BEGIN;	 
			localFail = false;	 
			inst()->pmu()->trigger(sig());
			sprintf(str,"R%5.2fV LPF%5.1fMHz %5.2fV",ranges[rangeIdx] , hfFilterVal[filtIdx] ,nFSval[rangeIdx]);

            testId = ((4 * filtIdx +  rangeIdx) * 3 + 1) * idStep_mw;
			AWG_LOOP;
				inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
				localFail += displayDcDataOSI(testId,mw_chIdx,"HF AWG DC pos",str   ,U_V, nFSval[rangeIdx],results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			LOOP_END;

			if( breakEnable )
			{
				sprintf(breakMessageTest,      "HF AWG DC pos -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: HF AWG -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tHF AWG: FV=%3.1fV Range=%3.1fV LPF=%3.1fMHz, PMU: MV\n",nFSval[rangeIdx],ranges[rangeIdx],hfFilterVal[filtIdx]);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	
			inst()->stopAwg(sig());


			pFS.setAmplitude(0 );		// set Amplitude
			inst()->setGain(sig(), HIGH_FREQUENCY, pFS.getAmplitude(), 1);
			inst()->armAwg(sig(),&pFS);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 10 ms );
			inst()->startAwg(sig());
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			
			ML_BEGIN;	 
			localFail = false;	 
			inst()->pmu()->trigger(sig());
			sprintf(str,"R%5.2fV LPF%5.1fMHz %5.2fV",ranges[rangeIdx] , hfFilterVal[filtIdx] ,0.0 V);

            testId = ((4 * filtIdx +  rangeIdx) * 3 + 2) * idStep_mw;
			AWG_LOOP;
				inst()->pmu()->getMeasValueV(loopSignal,results[mw_chIdx]);
				localFail += displayDcDataOSI(testId,mw_chIdx,"HF AWG DC pos",str   ,U_V, 0 V ,results[mw_chIdx],100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			LOOP_END;
			
			if( breakEnable )
			{
				sprintf(breakMessageTest,      "HF AWG DC pos -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: HF AWG -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tHF AWG: FV=%3.1fV Range=%3.1fV LPF=%3.1fMHz, PMU: MV\n",0.0,ranges[rangeIdx],hfFilterVal[filtIdx]);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[0],results[2],results[4],results[6]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	
			inst()->stopAwg(sig());
	
		}
	}

	inst()->mux()->connect(sig()  , PMU_PATH    , MUX_DISCONNECT);
	inst()->mux()->connect(sig()  , SIGNAL_PATH_HF , MUX_DISCONNECT);

	delete wf_pFS;
	delete wf_nFS;

	return( result());
}

void MultiWaveDCLFAdcTest::registerTask()
{
}

void MultiWaveDCLFAdcTest::setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
 {
	csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


	double midDDS = 570E6;
	double maxDDS= 600E6;
	double minDDS= 550E6;
	double mgtMultiplier=4;
	signed int divider;
	double ddsFreq;

	if(brdVersion >=2)
	{
		maxDDS= 400E6;
		minDDS= 350E6;
		mgtMultiplier=10;
		midDDS = 356E6;
	}

	divider = (signed int)(  ( midDDS *mgtMultiplier)  /freq +0.5 );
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

void MultiWaveDCLFAdcTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);
}

bool MultiWaveDCLFAdcTest::test()
{
	double freq;
	char str[200];	
	string wname;
	double results[8];
	bool localFail;
	
	const char *testName = "LF ADC DC Test";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;	
	
	bool breakEnable = false;
	char breakMessageSrt[2000];
	char breakMessageTest[2000];
	char breakMessageLine[2000];
	char breakMessageSetup[2000];
	char breakMessageResults[2000];
	char breakMessageConnection[2000];
	
    DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);

	if( m_breakEnablePar )
	{
			breakEnable =true;
	}

	setChannel( allAcpChannels() );	// enable acp channels
	
	//------------------------------------------------------------------------------------
	//--------------------------------- LF ACP setup ----------------------------------------
	//------------------------------------------------------------------------------------
	
	freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq

	setClk( sig() ,LOW_FREQUENCY ,  20E6 , CLOCK_1 ,true);
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 50 ms );  // new FX

	
		// wave setup
	CSCMultiWaveArbitraryWave  acpWave("acp_wave");
	acpWave.setPath(LOW_FREQUENCY);  	 // set Path
	acpWave.setLength(  1024 );
	acpWave.setIncrement(1);	// 0 is 1 word
	inst()->memory()->createWaveform(sig(),&acpWave);
	inst()->setAcpLfOSRMode(sig(), 256,  FULLY_FILTERED );
	
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 50 ms );  // new FX

	inst()->armAcp(sig(),&acpWave);		// dummy capture to flush pipe
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );
	inst()->startAcp( sig());
	PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );
	inst()->waitForAcpCaptureFinish(sig());
	inst()->stopAcp(sig());

	
	//------------------------------------------------------------------------------------
	//--------------------------------- PMU setup ----------------------------------------
	//------------------------------------------------------------------------------------
	inst()->pmu()->turnOff(sig());  
	inst()->pmu()->linkFS(sig(),  true );
	inst()->pmu()->setForceMode(sig(),VFIM );
	inst()->pmu()->setMultiple(sig(), 100 );
	inst()->pmu()->setVClampPositive(sig(),15 V) ;   
	inst()->pmu()->setVClampNegative(sig(),- 5 V) ;
	inst()->pmu()->setVMeasRange(sig(),11,-4);
	inst()->pmu()->setIMeasRange(sig(),0.02 );
	inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);
	
			
	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//   double results[8];
	
	double ranges[]={10,5,2.5,1.25};
	double pFSval[]={ 10.0, 5.0 , 2.5 , 1.25};
	double nFSval[]={ -4.0, -4.0 , -2.5 , -1.25};
	
	
	CSCFilterSelections lfFilter[]= {    CSC::DMD::BYPASS,
																F_25_KHZ,
																F_100_KHZ,    
																F_250_KHZ,
																NOTCH  };
	//double lfFilterVal[]={ 0 , 22 , 100 , 250, -1  };
	
	char filtStr[5][12]={"bypass","25kHz ","100kHz","250kHz","NOTCH "};
	//  CSCMuxPath sigPath[] =  {MUX_SINGLE_P , MUX_SINGLE_N };
	// disconnect everything   
	signed int rangeIdx,filtIdx, sigPathIdx;
	double dcOffset;
	sigPathIdx = 0;
	double pathGain=1.0;
	double forceGain=1.0;

	
		inst()->mux()->connect(sig(),SIGNAL_PATH_LF,MUX_SINGLE_P);
		inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_P);
	
		for ( filtIdx =0 ; filtIdx < 5 ;filtIdx++)
		{
			inst()->setAcpLfLowPassFilter(sig(), lfFilter[filtIdx] );     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_CSC::DMD::BYPASS
			if( lfFilter[filtIdx] != NOTCH )
			{
				pathGain = 1.0;
				forceGain= 1.0;
			}
			else
			{
				pathGain = 2110.0/ 110.0;
				forceGain= 0.7;
			}
	
			for (rangeIdx = 0 ; rangeIdx < 4 ; rangeIdx ++)
			{
			inst()->setAcpLfRange(sig(), ranges[rangeIdx] , SINGLE_ENDED);
			PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
			inst()->pmu()->setVForce(sig(), pFSval[rangeIdx]/pathGain* forceGain,14 V);
			inst()->pmu()->turnOn(sig());
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 40 ms );
			
			ML_BEGIN;	 
			localFail = false;	 
			inst()->armAcp(sig(),&acpWave);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );
			inst()->startAcp( sig());
			inst()->waitForAcpCaptureFinish(sig());
			inst()->stopAcp(sig());

            testId = ((4 * filtIdx +  rangeIdx) * 3 + 0) * idStep_mw;
			ACP_LOOP
			inst()->memory()->getWaveform(loopSignal,&acpWave);
			DspWaveform *acpDspWave = acpWave.getDspWaveform();
			// acpDspWave->writeAwavFile("./dcInpPos.awav");

			acpDspWave->ratiosMeas(9, NULL, NULL, NULL, NULL, NULL, &dcOffset ) ;
		    acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
	
			sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,pFSval[rangeIdx]);
			localFail += displayDcDataOSI(testId,mw_chIdx,"LF ACP DC sPos",str   ,U_V, pFSval[rangeIdx],dcOffset/ forceGain,100,100,100 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			results[mw_chIdx] = dcOffset/ forceGain;

			if (localFail )
			{
				acpDspWave->writeAwavFile("./dcInpPos.awav");
			}
			LOOP_END

			if( breakEnable )
			{
				sprintf(breakMessageTest,      "LF ACP DC sPos -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: LF ACP -> SINGLE_P, PMU -> SINGLE_P, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tLF ACP: MV Range=%3.1fV LPF=%s, PMU: FV=%3.1fV\n",ranges[rangeIdx],filtStr[filtIdx],pFSval[rangeIdx]);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[1],results[3],results[5],results[7]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	
	
			inst()->pmu()->setVForce(sig(), nFSval[rangeIdx]/pathGain* forceGain,14 V);
			inst()->pmu()->turnOn(sig());
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			
			ML_BEGIN;	 
			localFail = false;	 
			inst()->armAcp(sig(),&acpWave);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
			inst()->startAcp( sig());
			inst()->waitForAcpCaptureFinish(sig());
			inst()->stopAcp(sig());
	

            testId = ((4 * filtIdx +  rangeIdx) * 3 + 1) * idStep_mw;
			ACP_LOOP
			inst()->memory()->getWaveform(loopSignal,&acpWave);
			DspWaveform *acpDspWave = acpWave.getDspWaveform();
			//acpDspWave->writeAwavFile("./dcInpPos.awav");
		        acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
	
			sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,nFSval[rangeIdx]);
			localFail += displayDcDataOSI(testId,mw_chIdx,"LF ACP DC sPos",str   ,U_V, nFSval[rangeIdx],dcOffset/ forceGain,100,100,100 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			results[mw_chIdx] = dcOffset/ forceGain;
			LOOP_END
	
			if( breakEnable )
			{
				sprintf(breakMessageTest,      "LF ACP DC sPos -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: LF ACP -> SINGLE_P, PMU -> SINGLE_P, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tLF ACP: MV Range=%3.1fV LPF=%s, PMU: FV=%3.1fV\n",ranges[rangeIdx],filtStr[filtIdx],nFSval[rangeIdx]);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[1],results[3],results[5],results[7]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	

			inst()->pmu()->setVForce(sig(), 0 V ,14 V);
			inst()->pmu()->turnOn(sig());
		        PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			
			ML_BEGIN;	 
			localFail = false;	 
			inst()->armAcp(sig(),&acpWave);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
			inst()->startAcp( sig());
			inst()->waitForAcpCaptureFinish(sig());
			inst()->stopAcp(sig());
	
            testId = ((4 * filtIdx +  rangeIdx) * 3 + 2) * idStep_mw;
			ACP_LOOP
			inst()->memory()->getWaveform(loopSignal,&acpWave);
			DspWaveform *acpDspWave = acpWave.getDspWaveform();
			//acpDspWave->writeAwavFile("./dcInpPos.awav");
		        acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
	
			sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] , 0.0 V);
			localFail += displayDcDataOSI(testId,mw_chIdx,"LF ACP DC sPos",str   ,U_V, 0 V ,dcOffset,100,100,100 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			results[mw_chIdx] = dcOffset;
			LOOP_END

			if( breakEnable )
			{
				sprintf(breakMessageTest,      "LF ACP DC sPos -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: LF ACP -> SINGLE_P, PMU -> SINGLE_P, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tLF ACP: MV Range=%3.1fV LPF=%s, PMU: FV=%3.1fV\n",ranges[rangeIdx],filtStr[filtIdx],0.0);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[1],results[3],results[5],results[7]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	
	
			inst()->pmu()->turnOff(sig());
	
			}
		}
	
	
		inst()->mux()->connect(sig(),SIGNAL_PATH_LF,MUX_SINGLE_N);
		inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_N);
	
	
	
		for ( filtIdx =0 ; filtIdx < 5 ;filtIdx++)
		{
			inst()->setAcpLfLowPassFilter(sig(), lfFilter[filtIdx] );     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_CSC::DMD::BYPASS
				if( lfFilter[filtIdx] != NOTCH )
			{
				pathGain = 1.0;
				forceGain= 1.0;
			}
			else
			{
				pathGain = 2110.0/110.0;
				forceGain= 0.7;
				}
	
			for (rangeIdx = 0 ; rangeIdx < 4 ; rangeIdx ++)
			{
			inst()->setAcpLfRange(sig(), ranges[rangeIdx] , SINGLE_ENDED);
			PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
			inst()->pmu()->setVForce(sig(), pFSval[rangeIdx]/pathGain* forceGain,14 V);
			inst()->pmu()->turnOn(sig());
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			
			ML_BEGIN;	 
			localFail = false;	 
			inst()->armAcp(sig(),&acpWave);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
			inst()->startAcp( sig());
			inst()->waitForAcpCaptureFinish(sig());
			inst()->stopAcp(sig());
	
			
            testId = ((4 * filtIdx +  rangeIdx) * 3 + 100) * idStep_mw;
			ACP_LOOP
			inst()->memory()->getWaveform(loopSignal,&acpWave);
			DspWaveform *acpDspWave = acpWave.getDspWaveform();
			//acpDspWave->writeAwavFile("./dcInpPos.awav");
		        acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
	
			sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,pFSval[rangeIdx]);
			localFail += displayDcDataOSI(testId,mw_chIdx,"LF ACP DC sNeg",str   ,U_V, -pFSval[rangeIdx],dcOffset/ forceGain,100,100,100 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			results[mw_chIdx] = dcOffset/ forceGain;
			LOOP_END
	
			if( breakEnable )
			{
				sprintf(breakMessageTest,      "LF ACP DC sNeg -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: LF ACP -> SINGLE_N, PMU -> SINGLE_N, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tLF ACP: MV Range=%3.1fV LPF=%s, PMU: FV=%3.1fV\n",ranges[rangeIdx],filtStr[filtIdx],pFSval[rangeIdx]);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[1],results[3],results[5],results[7]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	

			inst()->pmu()->setVForce(sig(), nFSval[rangeIdx]/pathGain* forceGain,14 V);
			inst()->pmu()->turnOn(sig());
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			
			ML_BEGIN;	 
			localFail = false;	 
			inst()->armAcp(sig(),&acpWave);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
			inst()->startAcp( sig());
			inst()->waitForAcpCaptureFinish(sig());
			inst()->stopAcp(sig());
	
	
            testId = ((4 * filtIdx +  rangeIdx) * 3 + 101) * idStep_mw;
			ACP_LOOP
			inst()->memory()->getWaveform(loopSignal,&acpWave);
			DspWaveform *acpDspWave = acpWave.getDspWaveform();
			//acpDspWave->writeAwavFile("./dcInpPos.awav");
		        acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
	
			sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,nFSval[rangeIdx]);
			localFail += displayDcDataOSI(testId,mw_chIdx,"LF ACP DC sNeg",str   ,U_V, -nFSval[rangeIdx],dcOffset/ forceGain,100,100,100 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			results[mw_chIdx] = dcOffset/ forceGain;
			LOOP_END
	
			if( breakEnable )
			{
				sprintf(breakMessageTest,      "LF ACP DC sNeg -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: LF ACP -> SINGLE_N, PMU -> SINGLE_N, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tLF ACP: MV Range=%3.1fV LPF=%s, PMU: FV=%3.1fV\n",ranges[rangeIdx],filtStr[filtIdx],nFSval[rangeIdx]);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[1],results[3],results[5],results[7]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	
	
			inst()->pmu()->setVForce(sig(), 0 V,14 V);
			inst()->pmu()->turnOn(sig());
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			
			ML_BEGIN;	 
			localFail = false;	 
			inst()->armAcp(sig(),&acpWave);
			PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 1 ms );
			inst()->startAcp( sig());
			inst()->waitForAcpCaptureFinish(sig());
			inst()->stopAcp(sig());
			
            testId = ((4 * filtIdx +  rangeIdx) * 3 + 102) * idStep_mw;
			ACP_LOOP
			inst()->memory()->getWaveform(loopSignal,&acpWave);
			DspWaveform *acpDspWave = acpWave.getDspWaveform();
			//acpDspWave->writeAwavFile("./dcInpPos.awav");
			acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
	
			sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] , 0.0 V);
			localFail += displayDcDataOSI(testId,mw_chIdx,"LF ACP DC sNeg",str   ,U_V, 0 V ,dcOffset,100,100,100 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
			results[mw_chIdx] = dcOffset;
			LOOP_END
	
			if( breakEnable )
			{
				sprintf(breakMessageTest,      "LF ACP DC sNeg -> %s\n", str);
				sprintf(breakMessageLine,      "________________________________________________________________________________\n");
				sprintf(breakMessageConnection,"Connection: LF ACP -> SINGLE_N, PMU -> SINGLE_N, GNDsense -> AGND\n");
				sprintf(breakMessageSetup,     "Setup     :\tLF ACP: MV Range=%3.1fV LPF=%s, PMU: FV=%3.1fV\n",ranges[rangeIdx],filtStr[filtIdx],0.0);
				sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[1],results[3],results[5],results[7]);
				snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
				if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
			}
			ML_END(localFail);
	
	
			inst()->pmu()->turnOff(sig());
	
			}
		}
	inst()->mux()->connect(sig()  , PMU_PATH    , MUX_DISCONNECT);
	inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);
	inst()->setAcpLfLowPassFilter(sig(), lfFilter[0] );     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_CSC::DMD::BYPASS
	
	return( result());
}

void MultiWaveDCHFAdcTest::registerTask()
{
}

void MultiWaveDCHFAdcTest::setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
 {
	csc::UINT32	brdVersion = inst()->getBoardVersion(sig());
	
		
	double midDDS = 570E6;
	double maxDDS= 600E6;
	double minDDS= 550E6;
	double mgtMultiplier=4;
	signed int divider;
	double ddsFreq;
	
	
	if(brdVersion >=2)
	{
			maxDDS= 400E6;
			minDDS= 350E6;
			mgtMultiplier=10;
			midDDS = 356E6;
	}
	
		
	divider = (signed int)(  ( midDDS *mgtMultiplier)  /freq +0.5 );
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

void MultiWaveDCHFAdcTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);
}

bool MultiWaveDCHFAdcTest::test()
{
    setChannel( allAcpChannels() );	// enable acp channels
	double freq;
//   long divider, increment;
   char str[200];
	const char *testName = "HF ADC DC Test";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;	
//   double amplitude;
//   double fs;
//   double fsAdc,fData;
//   long bin;
   string wname;

   	double results[8];
	bool localFail;
	
	bool breakEnable = false;
	char breakMessageSrt[2000];
	char breakMessageTest[2000];
	char breakMessageLine[2000];
	char breakMessageSetup[2000];
	char breakMessageResults[2000];
	char breakMessageConnection[2000];

    DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);

	if( m_breakEnablePar )
	{
		breakEnable =true;
	}

   //------------------------------------------------------------------------------------
   //--------------------------------- HF ACP setup ----------------------------------------
   //------------------------------------------------------------------------------------


   freq = 1000/ 2.0 * 1024.0 *32.0 ; // bit clk freq

   setClk( sig() ,HIGH_FREQUENCY ,  100E6 , CLOCK_1 ,true);


     // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(HIGH_FREQUENCY);  	 // set Path
   acpWave.setLength(  1024 );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(sig(),&acpWave);




   //------------------------------------------------------------------------------------
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------
   inst()->pmu()->turnOff(sig());
   inst()->pmu()->linkFS(sig(),  true );
   inst()->pmu()->setForceMode(sig(),VFIM );
   inst()->pmu()->setMultiple(sig(), 100 );
   inst()->pmu()->setVClampPositive(sig(),15 V) ;
   inst()->pmu()->setVClampNegative(sig(),- 5 V) ;
   inst()->pmu()->setVMeasRange(sig(),11,-4);
   inst()->pmu()->setIMeasRange(sig(),0.02 );
   inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);


//////////////////////////////////////////////////////////////////////////////////////////////////////////
//   double results[8];

   double ranges[]={3.0,1.0, 0.5 };
   double pFSval[]={3.0,1.0, 0.5 };
   double nFSval[]={-3.0,-1.0, -0.5 };


  CSCFilterSelections hfFilter[]= {    CSC::DMD::BYPASS,
                                       F_1P2_MHZ,
                                       F_12_MHZ,
                                       F_50_MHZ
				       };
  //double hfFilterVal[]={ 0 , 1.2 , 12 , 50  };

  char filtStr[4][12]={"BYP  ","1.2MHz ","12MHz","50MHz"};
//  CSCMuxPath sigPath[] =  {MUX_SINGLE_P , MUX_SINGLE_N };
   // disconnect everything
  signed int rangeIdx,filtIdx, sigPathIdx;
  double dcOffset;
  sigPathIdx = 0;
  double notchGain=1.0;

     inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_P);


     inst()->mux()->connect(sig(),SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
     inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_50);
     inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_500);
     inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED );

     for ( filtIdx =0 ; filtIdx < 4 ;filtIdx++)
     {
         inst()->setAcpHfLowPassFilter(sig(), hfFilter[filtIdx] );     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_CSC::DMD::BYPASS

        for (rangeIdx = 0 ; rangeIdx < 3 ; rangeIdx ++)
        {
           inst()->setAcpHfRange(sig(), ranges[rangeIdx] , SINGLE_ENDED);
           inst()->pmu()->setVForce(sig(), pFSval[rangeIdx],14 V);
           inst()->pmu()->turnOn(sig());
           PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
		
           ML_BEGIN;	 
           localFail = false;	 
           inst()->armAcp(sig(),&acpWave);
           inst()->startAcp( sig());
           inst()->waitForAcpCaptureFinish(sig());
           inst()->stopAcp(sig());


           testId = ((3 * filtIdx +  rangeIdx) * 3 + 0) * idStep_mw;
           ACP_LOOP
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           //acpDspWave->writeAwavFile("./dcInpPos.awav");
		
           acpDspWave->ratiosMeas(9, NULL, NULL, NULL, NULL, NULL, &dcOffset ) ;
           acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
           delete acpWave.getDspWaveform();

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,pFSval[rangeIdx]);
           localFail &= displayDcDataOSI(testId,mw_chIdx,"HF ACP DC sPos",str   ,U_V, pFSval[rangeIdx],dcOffset,100,100,50 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
           results[mw_chIdx] = dcOffset;
           LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC sPos -> %s\n", str);
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: MV Range=%3.1fV LPF=%s, PMU: FV=%3.1fV\n",ranges[rangeIdx],filtStr[filtIdx],pFSval[rangeIdx]);
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[1],results[3],results[5],results[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
           ML_END(localFail);
	

           inst()->pmu()->setVForce(sig(), nFSval[rangeIdx]/notchGain,14 V);
           inst()->pmu()->turnOn(sig());
           PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			
           ML_BEGIN;	 
           localFail = false;	 
           inst()->armAcp(sig(),&acpWave);
           inst()->startAcp( sig());
            inst()->waitForAcpCaptureFinish(sig());
           inst()->stopAcp(sig());


           testId = ((3 * filtIdx +  rangeIdx) * 3 + 1) * idStep_mw;
           ACP_LOOP
           inst()->memory()->getWaveform(loopSignal,&acpWave);

           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           //acpDspWave->writeAwavFile("./dcInpPos.awav");
	       acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
           delete acpWave.getDspWaveform();

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,nFSval[rangeIdx]);
           localFail &= displayDcDataOSI(testId,mw_chIdx,"HF ACP DC sPos",str   ,U_V, nFSval[rangeIdx],dcOffset,100,100,50 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
           results[mw_chIdx] = dcOffset;
           LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC sPos -> %s\n", str);
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: MV Range=%3.1fV LPF=%s, PMU: FV=%3.1fV\n",ranges[rangeIdx],filtStr[filtIdx],nFSval[rangeIdx]);
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[1],results[3],results[5],results[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
           ML_END(localFail);
	

           inst()->pmu()->setVForce(sig(), 0 V/notchGain ,14 V);
           inst()->pmu()->turnOn(sig());
	   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			
           ML_BEGIN;	 
           localFail = false;	 
           inst()->armAcp(sig(),&acpWave);
           inst()->startAcp( sig());
            inst()->waitForAcpCaptureFinish(sig());
           inst()->stopAcp(sig());


           testId = ((3 * filtIdx +  rangeIdx) * 3 + 2) * idStep_mw;
           ACP_LOOP
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           //acpDspWave->writeAwavFile("./dcInpPos.awav");
 	       acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
           delete acpWave.getDspWaveform();

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] , 0.0 V);
           localFail &= displayDcDataOSI(testId,mw_chIdx,"HF ACP DC sPos",str   ,U_V, 0 V ,dcOffset,100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
           results[mw_chIdx] = dcOffset;
           LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC sPos -> %s\n", str);
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> DIFFERENTIAL, PMU -> SINGLE_P, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: MV Range=%3.1fV LPF=%s, PMU: FV=%3.1fV\n",ranges[rangeIdx],filtStr[filtIdx],0.0);
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[1],results[3],results[5],results[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
           ML_END(localFail);
	

           inst()->pmu()->turnOff(sig());

         }
     }


     inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_N);

     inst()->mux()->connect(sig(),SIGNAL_PATH_HF,MUX_DIFFERENTIAL);
     inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_500);
     inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_50);
     inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED );


     for ( filtIdx =0 ; filtIdx < 4 ;filtIdx++)
     {
         inst()->setAcpHfLowPassFilter(sig(), hfFilter[filtIdx] );     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_CSC::DMD::BYPASS
        for (rangeIdx = 0 ; rangeIdx < 3 ; rangeIdx ++)
        {
           inst()->setAcpHfRange(sig(), ranges[rangeIdx] , SINGLE_ENDED);
           inst()->pmu()->setVForce(sig(), pFSval[rangeIdx]/notchGain,14 V);
           inst()->pmu()->turnOn(sig());
           PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			
           ML_BEGIN;	 
           localFail = false;	 
           inst()->armAcp(sig(),&acpWave);
           inst()->startAcp( sig());
            inst()->waitForAcpCaptureFinish(sig());
           inst()->stopAcp(sig());


           testId = ((3 * filtIdx +  rangeIdx) * 3 + 100) * idStep_mw;
           ACP_LOOP
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           //acpDspWave->writeAwavFile("./dcInpPos.awav");
 	       acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
           delete acpWave.getDspWaveform();

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,pFSval[rangeIdx]);
           localFail &= displayDcDataOSI(testId,mw_chIdx,"HF ACP DC sNeg",str   ,U_V, -pFSval[rangeIdx],dcOffset,100,100,50 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
           results[mw_chIdx] = dcOffset;
           LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC sNeg -> %s\n", str);
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> DIFFERENTIAL, PMU -> SINGLE_N, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: MV Range=%3.1fV LPF=%s, PMU: FV=%3.1fV\n",ranges[rangeIdx],filtStr[filtIdx],pFSval[rangeIdx]);
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[1],results[3],results[5],results[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
           ML_END(localFail);
	

           inst()->pmu()->setVForce(sig(), nFSval[rangeIdx]/notchGain,14 V);
           inst()->pmu()->turnOn(sig());
           PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			
           ML_BEGIN;	 
           localFail = false;	 
           inst()->armAcp(sig(),&acpWave);
           inst()->startAcp( sig());
            inst()->waitForAcpCaptureFinish(sig());
           inst()->stopAcp(sig());


           testId = ((3 * filtIdx +  rangeIdx) * 3 + 101) * idStep_mw;
           ACP_LOOP
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           //acpDspWave->writeAwavFile("./dcInpPos.awav");
 	       acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
           delete acpWave.getDspWaveform();

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,nFSval[rangeIdx]);
           localFail &= displayDcDataOSI(testId,mw_chIdx,"HF ACP DC sNeg",str   ,U_V, -nFSval[rangeIdx],dcOffset,100,100,50 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
           results[mw_chIdx] = dcOffset;
           LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC sNeg -> %s\n", str);
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> DIFFERENTIAL, PMU -> SINGLE_N, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: MV Range=%3.1fV LPF=%s, PMU: FV=%3.1fV\n",ranges[rangeIdx],filtStr[filtIdx],nFSval[rangeIdx]);
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[1],results[3],results[5],results[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
           ML_END(localFail);
	

           inst()->pmu()->setVForce(sig(), 0 V/notchGain ,14 V);
           inst()->pmu()->turnOn(sig());
           PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
			
           ML_BEGIN;	 
           localFail = false;	 
           inst()->armAcp(sig(),&acpWave);
           inst()->startAcp( sig());
            inst()->waitForAcpCaptureFinish(sig());
           inst()->stopAcp(sig());


           testId = ((3 * filtIdx +  rangeIdx) * 3 + 102) * idStep_mw;
           ACP_LOOP
           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           //acpDspWave->writeAwavFile("./dcInpPos.awav");
  	       acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
           delete acpWave.getDspWaveform();

           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] , 0.0 V);
           localFail &= displayDcDataOSI(testId,mw_chIdx,"HF ACP DC sNeg",str   ,U_V, 0 V ,dcOffset,100,100,20 mV,0,0,0,0,0,DiagSupportLib::GetSlotNumber());
           results[mw_chIdx] = dcOffset;
           LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC sNeg -> %s\n", str);
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> DIFFERENTIAL, PMU -> SINGLE_N, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: MV Range=%3.1fV LPF=%s, PMU: FV=%3.1fV\n",ranges[rangeIdx],filtStr[filtIdx],0.0);
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",results[1],results[3],results[5],results[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
           ML_END(localFail);
	

           inst()->pmu()->turnOff(sig());

         }
     }
   inst()->mux()->connect(sig()  , PMU_PATH    , MUX_DISCONNECT);
   inst()->mux()->connect(sig()  , SIGNAL_PATH_HF , MUX_DISCONNECT);
    inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_50);
     inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_50);
     inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED );

   inst()->setAcpHfLowPassFilter(sig(), hfFilter[0] );     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_CSC::DMD::BYPASS

   return( result());
}












void MultiWaveDCHFAdcDriftTest::registerTask()
{
}

void MultiWaveDCHFAdcDriftTest::setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
 {
	csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


	double midDDS = 570E6;
	double maxDDS= 600E6;
	double minDDS= 550E6;
	double mgtMultiplier=4;
	signed int divider;
	double ddsFreq;

	if(brdVersion >=2)
	{
		maxDDS= 400E6;
		minDDS= 350E6;
		mgtMultiplier=10;
		midDDS = 356E6;
	}

	divider = (signed int)(  ( midDDS *mgtMultiplier)  /freq +0.5 );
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


bool MultiWaveDCHFAdcDriftTest::test()
{
   double fsample;
   string wname;
  double dcOffset;
  double min,max,minF,maxF;

	const char *testName = "HF ADC DC drift Test";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;	
	int main_testId = 0;	

   setChannel( allAcpChannels() );	// enable acp channels

   //------------------------------------------------------------------------------------
   //--------------------------------- HF ACP setup ----------------------------------------
   //------------------------------------------------------------------------------------



   setClk( sig() ,HIGH_FREQUENCY ,  100E6 , CLOCK_1 ,true);


     // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(HIGH_FREQUENCY);  	 // set Path
   acpWave.setLength(  1024 );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(sig(),&acpWave);




   //------------------------------------------------------------------------------------
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------
   inst()->pmu()->turnOff(sig());
   inst()->pmu()->linkFS(sig(),  true );
   inst()->pmu()->setForceMode(sig(),VFIM );
   inst()->pmu()->setMultiple(sig(), 100 );
   inst()->pmu()->setVClampPositive(sig(),15 V) ;
   inst()->pmu()->setVClampNegative(sig(),- 5 V) ;
   inst()->pmu()->setVMeasRange(sig(),11,-4);
   inst()->pmu()->setIMeasRange(sig(),0.02 );
   inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);


//////////////////////////////////////////////////////////////////////////////////////////////////////////


     inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_P);


     inst()->mux()->connect(sig(),SIGNAL_PATH_HF,MUX_SINGLE_P);
     inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_50);
     inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_500);
     inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED );
     inst()->setAcpHfLowPassFilter(sig(), F_1P2_MHZ );     //FILTER_1P2MHZ  FILTEDIG_HF_TERMINATION_50MHZ FILTER_CSC::DMD::BYPASS
     inst()->setAcpHfRange(sig(), 3 V , SINGLE_ENDED);

     inst()->pmu()->setVForce(sig(), 0 V,14 V);
     inst()->pmu()->turnOn(sig());
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

      ACP_LOOP
      testId = main_testId;
      min=1E100;
      max=-1E100;

      for( fsample=1 MHz ; fsample<= 130 MHz ; )
      {

           setClk( sig() ,HIGH_FREQUENCY ,  fsample , CLOCK_1 ,true);
           PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );
           inst()->armAcp(sig(),&acpWave);
	   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),   100.0 /fsample  );
           inst()->startAcp( sig());
	   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),   1024.0 /fsample  );
           inst()->waitForAcpCaptureFinish(sig());
           inst()->stopAcp(sig());


           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
	       acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
           delete acpWave.getDspWaveform();

           if( dcOffset >max )
	   {
               max=dcOffset;
	       maxF=fsample;
	   }

           if( dcOffset <min )
	   {
               min=dcOffset;
	       minF=fsample;
	   }

//	   cout << "CH"<< mw_chIdx <<"  HFADC 3VR @"<< fsample/1E6 << "MHz     DC offset : "<< dcOffset <<U_V <<endl;
//           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,pFSval[rangeIdx]);

	   if( fsample < 1 MHz)
	   	fsample+=0.1 MHz;
	   else if( fsample < 5 MHz)
	   	fsample+=1 MHz;
	   else
	   	fsample+=5 MHz;
      }

      displayDcDataOSI(testId,mw_chIdx,"HF ACP DC drift","Fs 1..130 MHz min off  "   ,  U_V,0  mV ,min,100,100,50 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      displayDcDataOSI(testId+idStep_mw,mw_chIdx,"HF ACP DC drift","Fs 1..130 MHz min off@ "   ,U_MHz,65 MHz ,minF,100,100,65 MHz,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      displayDcDataOSI(testId+2*idStep_mw,mw_chIdx,"HF ACP DC drift","Fs 1..130 MHz max off  "   ,  U_V, 0  mV ,max,100,100,50 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      displayDcDataOSI(testId+3*idStep_mw,mw_chIdx,"HF ACP DC drift","Fs 1..130 MHz max off @"   ,U_MHz,65 MHz ,maxF,100,100,65 MHz,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      displayDcDataOSI(testId+4*idStep_mw,mw_chIdx,"HF ACP DC drift","Fs 1..130 MHz off delta"   ,  U_V, 0  mV ,max-min,100,100,20 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
    LOOP_END

    inst()->pmu()->setVForce(sig(), 3 V,14 V);
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

     ACP_LOOP
     testId = main_testId + 10*idStep_mw;
     min=1E100;
     max=-1E100;

     for( fsample=1 MHz ; fsample<= 130 MHz ;)
      {
           setClk( sig() ,HIGH_FREQUENCY ,  fsample , CLOCK_1 ,true);


           PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
           inst()->armAcp(sig(),&acpWave);
	   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),   100.0 /fsample  );
           inst()->startAcp( sig());
	   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),   1024.0 /fsample  );
           inst()->waitForAcpCaptureFinish(sig());
           inst()->stopAcp(sig());


           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
	       acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
           delete acpWave.getDspWaveform();
//	   cout << "CH"<< mw_chIdx <<"  HFADC 3VR @"<< fsample/1E6 << "MHz     DC 3V : "<< dcOffset <<U_V <<endl;

          if( dcOffset >max )
	   {
               max=dcOffset;
	       maxF=fsample;
	   }

           if( dcOffset <min )
	   {
               min=dcOffset;
	       minF=fsample;
	   }



//           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,pFSval[rangeIdx]);

	   if( fsample < 1 MHz)
	   	fsample+=0.1 MHz;
	   else if( fsample < 5 MHz)
	   	fsample+=1 MHz;
	   else
	   	fsample+=5 MHz;



      }

     displayDcDataOSI(testId,mw_chIdx,"HF ACP DC drift","Fs 1..130 MHz min ampl  "   ,  U_V, 3  V ,min,100,100,50 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     displayDcDataOSI(testId+idStep_mw,mw_chIdx,"HF ACP DC drift","Fs 1..130 MHz min ampl  "   ,U_MHz,65 MHz ,minF,100,100,65 MHz,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     displayDcDataOSI(testId+2*idStep_mw,mw_chIdx,"HF ACP DC drift","Fs 1..130 MHz max ampl  "   ,  U_V, 3 V ,max,100,100,50 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     displayDcDataOSI(testId+3*idStep_mw,mw_chIdx,"HF ACP DC drift","Fs 1..130 MHz max ampl @"   ,U_MHz,65 MHz ,maxF,100,100,65 MHz,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     displayDcDataOSI(testId+4*idStep_mw,mw_chIdx,"HF ACP DC drift","Fs 1..130 MHz ampl delta"   ,  U_V, 0  mV ,max-min,100,100,20 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      LOOP_END

           inst()->pmu()->turnOff(sig());

   inst()->mux()->connect(sig()  , PMU_PATH    , MUX_DISCONNECT);
   inst()->mux()->connect(sig()  , SIGNAL_PATH_HF , MUX_DISCONNECT);
    inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_50);
     inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_50);
     inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED );


   return( result());
}




///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void MultiWaveDCHFAdcImpTest::registerTask()
{
}


void MultiWaveDCHFAdcImpTest::UpdateCharParams()
{
   DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);
}

bool MultiWaveDCHFAdcImpTest::test()
{
   string wname;
  double pmuRes[8];
  bool localFail;

	bool breakEnable = false;
	char breakMessageSrt[2000];
	char breakMessageTest[2000];
	char breakMessageLine[2000];
	char breakMessageSetup[2000];
	char breakMessageResults[2000];
	char breakMessageConnection[2000];

	const char *testName = "HF ADC DC imp Test";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;		

   DiagSupportLib::GetCharParameter("BREAK", m_breakEnablePar);

   if( m_breakEnablePar )
   {
		breakEnable =true;
   }


   setChannel( allAcpChannels() );	// enable acp channels


  //------------------------------------------------------------------------------------
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------
   inst()->pmu()->turnOff(sig());
   inst()->pmu()->linkFS(sig(),  true );
   inst()->pmu()->setForceMode(sig(),VFIM );
   inst()->pmu()->setVForce(sig(), 0 V,14 V);
   inst()->pmu()->setMultiple(sig(), 100 );
   inst()->pmu()->setVClampPositive(sig(),15 V) ;
   inst()->pmu()->setVClampNegative(sig(),- 5 V) ;
   inst()->pmu()->setVMeasRange(sig(),11,-4);
   inst()->pmu()->setIMeasRange(sig(),0.02 );
   inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);
   inst()->mux()->connect(sig()  , PMU_PATH , MUX_LOOP_BACK_P);


   //------------------------------------------------------------------------------------
   //--------------------------------- HF ACP setup ----------------------------------------
   //------------------------------------------------------------------------------------

    inst()->mux()->connect(sig(),SIGNAL_PATH_HF,MUX_LOOP_BACK_P);
     inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_500);
     inst()->setAcpHfTermPlus (sig(), DIG_HF_TERMINATION_500);
     inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED );
     inst()->setAcpHfRange(sig(), 3 V , SINGLE_ENDED);

     inst()->pmu()->turnOn(sig());
     inst()->pmu()->setIMeasRange(sig(),0.00002 );

     inst()->pmu()->setVForce(sig(), 0 V,14 V);
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
     
     ML_BEGIN;	 
     localFail = false;	 
     inst()->pmu()->trigger(sig());
     ACP_LOOP
     inst()->pmu()->getMeasValueI(loopSignal,pmuRes[mw_chIdx]);
     localFail += displayDcDataOSI(testId,mw_chIdx,"HF ACP DC imp","leak INP POS HIZ I@0V"   ,  U_uA,0  uA ,pmuRes[mw_chIdx] ,100,100,20 uA,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC imp -> leak INP POS HIZ I@0V\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> LOOP_BACK_P, PMU -> LOOP_BACK_P, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: TERMINATION=HIZ, PMU: FV=0.0V MC Range=20uA\n");
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",pmuRes[1],pmuRes[3],pmuRes[5],pmuRes[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
     ML_END(localFail);

     inst()->pmu()->setVForce(sig(), 3 V,14 V);
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

     testId  += 2 * idStep_mw;
     ML_BEGIN;	 
     localFail = false;	 
     inst()->pmu()->trigger(sig());
     ACP_LOOP
     inst()->pmu()->getMeasValueI(loopSignal,pmuRes[mw_chIdx]);
     localFail += displayDcDataOSI(testId,mw_chIdx,"HF ACP DC imp","leak INP POS HIZ I@3V" ,  U_uA,0  uA , pmuRes[mw_chIdx] ,100,100,20 uA,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC imp -> leak INP POS HIZ I@3V\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> LOOP_BACK_P, PMU -> LOOP_BACK_P, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: TERMINATION=HIZ, PMU: FV=3.0V MC Range=20uA\n");
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",pmuRes[1],pmuRes[3],pmuRes[5],pmuRes[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
     ML_END(localFail);

     inst()->pmu()->setVForce(sig(), -3 V,14 V);
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
     
     testId  += 2 * idStep_mw;
     ML_BEGIN;	 
     localFail = false;	 
     inst()->pmu()->trigger(sig());
     ACP_LOOP
     inst()->pmu()->getMeasValueI(loopSignal,pmuRes[mw_chIdx]);
     localFail += displayDcDataOSI(testId,mw_chIdx,"HF ACP DC imp","leak INP POS HIZ I@-3V" ,  U_uA,0  uA ,pmuRes[mw_chIdx] ,100,100,20 uA,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC imp -> leak INP POS HIZ I@-3V\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> LOOP_BACK_P, PMU -> LOOP_BACK_P, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: TERMINATION=HIZ, PMU: FV=-3.0V MC Range=20uA\n");
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",pmuRes[1],pmuRes[3],pmuRes[5],pmuRes[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
     ML_END(localFail);

     inst()->pmu()->setVForce(sig(), 0 V,14 V);
     inst()->pmu()->setIMeasRange(sig(),0.02 );

    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 2 ms );
    inst()->setAcpHfTermPlus (sig(), DIG_HF_TERMINATION_50);
    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 2 ms );

     inst()->pmu()->setVForce(sig(), 1 V,14 V);
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
     
     testId  += 2 * idStep_mw;
     ML_BEGIN;	 
     localFail = false;	 
     inst()->pmu()->trigger(sig());
     ACP_LOOP
     inst()->pmu()->getMeasValueI(loopSignal,pmuRes[mw_chIdx]);
     localFail += displayDcDataOSI(testId,mw_chIdx,"HF ACP DC imp","INP POS 50R I@1V" ,U_Ohms,52.0 ,  1.0 / pmuRes[mw_chIdx] ,100,100,2.0 ,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC imp -> INP POS 50R I@1V\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> LOOP_BACK_P, PMU -> LOOP_BACK_P, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: TERMINATION=50R, PMU: FV=1.0V MC Range=20mA\n");
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",pmuRes[1],pmuRes[3],pmuRes[5],pmuRes[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
     ML_END(localFail);

     inst()->pmu()->setVForce(sig(), 0 V,14 V);


     inst()->setAcpHfInputTermination(sig(), DIFFERENTIAL );


     inst()->pmu()->setVForce(sig(), -1 V,14 V);
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
     
     testId  += 2 * idStep_mw;
     ML_BEGIN;	 
     localFail = false;	 
     inst()->pmu()->trigger(sig());
     ACP_LOOP
     inst()->pmu()->getMeasValueI(loopSignal,pmuRes[mw_chIdx]);
     localFail += displayDcDataOSI(testId,mw_chIdx,"HF ACP DC imp","INP POS DIFF I@-1V" ,  U_uA,-6  uA ,pmuRes[mw_chIdx] ,100,100,20 uA,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC imp -> INP POS 50R I@1V\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> LOOP_BACK_P, PMU -> LOOP_BACK_P, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: TERMINATION=DIFFERENTIAL, PMU: FV=-1.0V MC Range=20mA\n");
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",pmuRes[1],pmuRes[3],pmuRes[5],pmuRes[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
     ML_END(localFail);


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    inst()->pmu()->setVForce(sig(), 0 V,14 V);
    inst()->pmu()->turnOff(sig());

   inst()->mux()->connect(sig()  , PMU_PATH , MUX_LOOP_BACK_N);


   //------------------------------------------------------------------------------------
   //--------------------------------- HF ACP setup ----------------------------------------
   //------------------------------------------------------------------------------------

     inst()->mux()->connect(sig(),SIGNAL_PATH_HF,MUX_LOOP_BACK_N);
     inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_500);
     inst()->setAcpHfTermPlus (sig(), DIG_HF_TERMINATION_500);
     inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED );
     inst()->setAcpHfRange(sig(), 3 V , SINGLE_ENDED);

     inst()->pmu()->turnOn(sig());
     inst()->pmu()->setIMeasRange(sig(),0.00002 );

     inst()->pmu()->setVForce(sig(), 0 V,14 V);
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
     
     testId  += 2 * idStep_mw;
     ML_BEGIN;	 
     localFail = false;	 
     inst()->pmu()->trigger(sig());
     ACP_LOOP
     inst()->pmu()->getMeasValueI(loopSignal,pmuRes[mw_chIdx]);
     localFail += displayDcDataOSI(testId,mw_chIdx,"HF ACP DC imp","leak INP NEG HIZ I@0V"   ,  U_uA,0  uA ,pmuRes[mw_chIdx] ,100,100,20 uA,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC imp -> leak INP NEG HIZ I@0V\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> LOOP_BACK_N, PMU -> LOOP_BACK_N, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: TERMINATION=HIZ, PMU: FV=0.0V MC Range=20uA\n");
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",pmuRes[1],pmuRes[3],pmuRes[5],pmuRes[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
     ML_END(localFail);

     inst()->pmu()->setVForce(sig(), 3 V,14 V);
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
     
     testId  += 2 * idStep_mw;
     ML_BEGIN;	 
     localFail = false;	 
     inst()->pmu()->trigger(sig());
     ACP_LOOP
     inst()->pmu()->getMeasValueI(loopSignal,pmuRes[mw_chIdx]);
     localFail += displayDcDataOSI(testId,mw_chIdx,"HF ACP DC imp","leak INP NEG HIZ I@3V" ,  U_uA,0  uA ,pmuRes[mw_chIdx] ,100,100,20 uA,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC imp -> leak INP NEG HIZ I@3V\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> LOOP_BACK_N, PMU -> LOOP_BACK_N, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: TERMINATION=HIZ, PMU: FV=3.0V MC Range=20uA\n");
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",pmuRes[1],pmuRes[3],pmuRes[5],pmuRes[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
     ML_END(localFail);

     inst()->pmu()->setVForce(sig(), -3 V,14 V);
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
     
     testId  += 2 * idStep_mw;
     ML_BEGIN;	 
     localFail = false;	 
     inst()->pmu()->trigger(sig());
     ACP_LOOP
     inst()->pmu()->getMeasValueI(loopSignal,pmuRes[mw_chIdx]);
     localFail += displayDcDataOSI(testId,mw_chIdx,"HF ACP DC imp","leak INP NEG HIZ I@-3V" ,  U_uA,0  uA ,pmuRes[mw_chIdx] ,100,100,20 uA,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC imp -> leak INP NEG HIZ I@-3V\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> LOOP_BACK_N, PMU -> LOOP_BACK_N, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: TERMINATION=HIZ, PMU: FV=-3.0V MC Range=20uA\n");
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",pmuRes[1],pmuRes[3],pmuRes[5],pmuRes[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
     ML_END(localFail);

     inst()->pmu()->setVForce(sig(), 0 V,14 V);
     inst()->pmu()->setIMeasRange(sig(),0.02 );

    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 2 ms );
    inst()->setAcpHfTermMinus (sig(), DIG_HF_TERMINATION_50);
    PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 2 ms );


     inst()->pmu()->setVForce(sig(), 1 V,14 V);
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
     
     testId  += 2 * idStep_mw;
     ML_BEGIN;	 
     localFail = false;	 
     inst()->pmu()->trigger(sig());
     ACP_LOOP
     inst()->pmu()->getMeasValueI(loopSignal,pmuRes[mw_chIdx]);
     localFail += displayDcDataOSI(testId,mw_chIdx,"HF ACP DC imp","INP NEG 50R I@1V" ,U_Ohms,52.0 , 1.0 / pmuRes[mw_chIdx] ,100,100,2.0  ,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     LOOP_END

		if( breakEnable )
		{
			sprintf(breakMessageTest,      "HF ACP DC imp -> INP NEG 50R I@1V\n");
			sprintf(breakMessageLine,      "________________________________________________________________________________\n");
			sprintf(breakMessageConnection,"Connection: HF ACP -> LOOP_BACK_N, PMU -> LOOP_BACK_N, GNDsense -> AGND\n");
			sprintf(breakMessageSetup,     "Setup     :\tHF ACP: TERMINATION=50R, PMU: FV=1.0V MC Range=20mA\n");
			sprintf(breakMessageResults,   "Results   :\t%f, %f, %f, %f",pmuRes[1],pmuRes[3],pmuRes[5],pmuRes[7]);
			snprintf(breakMessageSrt,sizeof(breakMessageSrt),"%s%s%s%s%s",breakMessageTest,breakMessageLine,breakMessageConnection,breakMessageSetup,breakMessageResults);
			if ( GetAnswer(breakMessageSrt ,keDlgType_OKCANCEL, keDC_OK)== keDC_CANCEL ) breakEnable=false;
		}
     ML_END(localFail);


   inst()->mux()->connect(sig()  , PMU_PATH    , MUX_DISCONNECT);
   inst()->mux()->connect(sig()  , SIGNAL_PATH_HF , MUX_DISCONNECT);
    inst()->setAcpHfTermMinus(sig(), DIG_HF_TERMINATION_50);
     inst()->setAcpHfTermPlus(sig(),DIG_HF_TERMINATION_50);
     inst()->setAcpHfInputTermination(sig(), SINGLE_ENDED );


   return( result());
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void MultiWaveDCLFAdcDriftTest::registerTask()
{
}

void MultiWaveDCLFAdcDriftTest::setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq,CSC::DMD::CSCClockSelection dds ,bool onOff)
 {
	csc::UINT32	brdVersion = inst()->getBoardVersion(sig());


	double midDDS = 570E6;
	double maxDDS= 600E6;
	double minDDS= 550E6;
	double mgtMultiplier=4;
	signed int divider;
	double ddsFreq;

	if(brdVersion >=2)
	{
		maxDDS= 400E6;
		minDDS= 350E6;
		mgtMultiplier=10;
		midDDS = 356E6;
	}

	divider = (signed int)(  ( midDDS *mgtMultiplier)  /freq +0.5 );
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


bool MultiWaveDCLFAdcDriftTest::test()
{
   double fsample;
   string wname;
  double dcOffset;
  double min,max,minF,maxF;

	const char *testName = "LF ADC DC drift Test";
	if (!m_title)
	{
		m_dlog->useRegistry(localRegistryMW);
		m_dlog->DLogTestTitle(testName); 
	}
	setTestName(testName);
	int testId = 0;	
   setChannel( allAcpChannels() );	// enable acp channels

   //------------------------------------------------------------------------------------
   //--------------------------------- HF ACP setup ----------------------------------------
   //------------------------------------------------------------------------------------



   setClk( sig() ,LOW_FREQUENCY ,  20E6 , CLOCK_1 ,true);


     // wave setup
   CSCMultiWaveArbitraryWave  acpWave("acp_wave");
   acpWave.setPath(LOW_FREQUENCY);  	 // set Path
   acpWave.setLength(  1024 );
   acpWave.setIncrement(1);	// 0 is 1 word
   inst()->memory()->createWaveform(sig(),&acpWave);




   //------------------------------------------------------------------------------------
   //--------------------------------- PMU setup ----------------------------------------
   //------------------------------------------------------------------------------------
   inst()->pmu()->turnOff(sig());
   inst()->pmu()->linkFS(sig(),  true );
   inst()->pmu()->setForceMode(sig(),VFIM );
   inst()->pmu()->setMultiple(sig(), 100 );
   inst()->pmu()->setVClampPositive(sig(),15 V) ;
   inst()->pmu()->setVClampNegative(sig(),- 5 V) ;
   inst()->pmu()->setVMeasRange(sig(),11,-4);
   inst()->pmu()->setIMeasRange(sig(),0.02 );
   inst()->mux()->connect(sig()  , GND_SENSE , MUX_INTERN);


//////////////////////////////////////////////////////////////////////////////////////////////////////////


     inst()->mux()->connect(sig()  , PMU_PATH , MUX_SINGLE_P);


     inst()->mux()->connect(sig(),SIGNAL_PATH_LF,MUX_SINGLE_P);
     inst()->setAcpLfLowPassFilter(loopSignal, F_25_KHZ);
     inst()->setAcpLfRange(sig(), 10 V , SINGLE_ENDED);
     PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), extra_wait );
     inst()->setAcpLfOSRMode(sig(), 32,  PARTIAL_FILTERED );



     inst()->pmu()->setVForce(sig(), 0 V,14 V);
     inst()->pmu()->turnOn(sig());
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

      ACP_LOOP
      min=1E100;
      max=-1E100;

      for( fsample=500 kHz ; fsample<= 20 MHz ; )
      {

           setClk( sig() ,LOW_FREQUENCY ,  fsample , CLOCK_1 ,true);
           PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 5 ms );
           inst()->armAcp(sig(),&acpWave);
	   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),   100.0 /fsample *32 );
           inst()->startAcp( sig());
	   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),   1024.0 /fsample *32 );
           inst()->waitForAcpCaptureFinish(sig());
           inst()->stopAcp(sig());


           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
	       acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
           delete acpWave.getDspWaveform();

           if( dcOffset >max )
	   {
               max=dcOffset;
	       maxF=fsample;
	   }

           if( dcOffset <min )
	   {
               min=dcOffset;
	       minF=fsample;
	   }

//	   cout << "CH"<< mw_chIdx <<"  HFADC 3VR @"<< fsample/1E6 << "MHz     DC offset : "<< dcOffset <<U_V <<endl;
//           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,pFSval[rangeIdx]);

	   if( fsample < 1 MHz)
	   	fsample+=100 kHz;
	   else
	   	fsample+=1 MHz;
      }

      displayDcDataOSI(testId,mw_chIdx,"LF ACP DC drift","Fs 0.5 .. 20 MHz min off  "   ,  U_V,0  mV ,min,100,100,50 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      displayDcDataOSI(testId+idStep_mw,mw_chIdx,"LF ACP DC drift","Fs 0.5 .. 20 MHz min off@ "   ,U_MHz,10 MHz ,minF,100,100,10 MHz,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      displayDcDataOSI(testId+2*idStep_mw,mw_chIdx,"LF ACP DC drift","Fs 0.5 .. 20 MHz max off  "   ,  U_V, 0  mV ,max,100,100,50 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      displayDcDataOSI(testId+3*idStep_mw,mw_chIdx,"LF ACP DC drift","Fs 0.5 .. 20 MHz max off @"   ,U_MHz,10 MHz ,maxF,100,100,10 MHz,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      displayDcDataOSI(testId+4*idStep_mw,mw_chIdx,"LF ACP DC drift","Fs 0.5 .. 20 MHz off delta"   ,  U_V, 0  mV ,max-min,100,100,20 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
    LOOP_END

    inst()->pmu()->setVForce(sig(), 10 V,14 V);
     PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );

     testId += (10 * idStep_mw);
     ACP_LOOP
     min=1E100;
     max=-1E100;

     for( fsample=500 kHz ; fsample<= 20 MHz ;)
      {
           setClk( sig() ,LOW_FREQUENCY ,  fsample , CLOCK_1 ,true);


           PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(), 20 ms );
           inst()->armAcp(sig(),&acpWave);
	   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),   100.0 /fsample *32 );
           inst()->startAcp( sig());
	   PhxUtils::DmdBus_waitSecDly( DiagSupportLib::GetSlotNumber(),   1024.0 /fsample  *32);
           inst()->waitForAcpCaptureFinish(sig());
           inst()->stopAcp(sig());


           inst()->memory()->getWaveform(loopSignal,&acpWave);
           DspWaveform *acpDspWave = acpWave.getDspWaveform();
           acpDspWave->writeAwavFile("./dcInpPos.awav");
	       acpDspWave->meanStdMeas(DspWaveform::wfcValue,&dcOffset, NULL, NULL, NULL );
           delete acpWave.getDspWaveform();
//	   cout << "CH"<< mw_chIdx <<"  HFADC 3VR @"<< fsample/1E6 << "MHz     DC 3V : "<< dcOffset <<U_V <<endl;

          if( dcOffset >max )
	   {
               max=dcOffset;
	       maxF=fsample;
	   }

           if( dcOffset <min )
	   {
               min=dcOffset;
	       minF=fsample;
	   }



//           sprintf(str,"R%6.2fV LPF %s %5.2fV",ranges[rangeIdx] , filtStr[filtIdx] ,pFSval[rangeIdx]);

	   if( fsample < 1 MHz)
	   	fsample+=100 kHz;
	   else
	   	fsample+=1 MHz;



      }

     displayDcDataOSI(testId,mw_chIdx,"LF ACP DC drift","Fs 0.5 .. 20 MHz min ampl  "   ,  U_V, 10  V ,min,100,100,50 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     displayDcDataOSI(testId+idStep_mw,mw_chIdx,"LF ACP DC drift","Fs 0.5 .. 20 MHz min ampl  "   ,U_MHz,10 MHz ,minF,100,100,10 MHz,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     displayDcDataOSI(testId+2*idStep_mw,mw_chIdx,"LF ACP DC drift","Fs 0.5 .. 20 MHz max ampl  "   ,  U_V, 10 V ,max,100,100,50 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     displayDcDataOSI(testId+3*idStep_mw,mw_chIdx,"LF ACP DC drift","Fs 0.5 .. 20 MHz max ampl @"   ,U_MHz,10 MHz ,maxF,100,100,10 MHz,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
     displayDcDataOSI(testId+4*idStep_mw,mw_chIdx,"LF ACP DC drift","Fs 0.5 .. 20 MHz ampl delta"   ,  U_V, 0  mV ,max-min,100,100,20 mV,0,0,0,0,1,DiagSupportLib::GetSlotNumber());
      LOOP_END

           inst()->pmu()->turnOff(sig());

   inst()->mux()->connect(sig()  , PMU_PATH    , MUX_DISCONNECT);
   inst()->mux()->connect(sig()  , SIGNAL_PATH_LF , MUX_DISCONNECT);


   return( result());
}







