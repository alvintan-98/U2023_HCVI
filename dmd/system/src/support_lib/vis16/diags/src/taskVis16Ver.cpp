#include <iostream>
#include <string>
#include <stdlib.h>

#include "taskVis16Ver.h"
#include <cmath>

#include "PhxUtils.h"
#include "DcvPmu.h"
#include "dev/PinSupport.h"

#include "testerbus/manager/TesterBusIf.h"
#include "XDB/Phoenix/derived/registers/PHX_VI1.h"
#include "XDB/Phoenix/derived/registers/PHX_DADAPTER.h"
#include "system/include/hpmeter/CSCHP34401AMeter.h"

#define MEASURE_CURRENT_LEAKAGE_ALL_PATHS   0

using namespace csc;
using namespace vis16;
using namespace std;
using namespace CSC::DMD;
using namespace LTXC;

namespace {
  bool isSim()
  {
    return LTXC::Core::TesterBusIf().isSimMode();
  }
}

const csc::UINT32 ALL_VIS16_CH = 0x000fffff;

void Vis16VRangeVerification::initTestName()
{
    setTestName("Voltage Range Verification");
}

void Vis16VRangeVerification::registerTask()
{
    //Register("Voltage Range Verification", keTSKTYPE_VERIFICATION, "20", "001", 
    //                        "Voltage Range Verification.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
} 

bool Vis16VRangeVerification::test()
{

   struct  setup_t   { int testId; CSCVIS16VRange	    vRng;
   				double				vRange;
   				double		 		voltage;
 				double				delayTime;
				CSCVIS16StCalLoad	load;               //   StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
				UINT32			calRegister;		//  register description for calibration
				double			limitBefore;		// in %, if limitValue =0 than absolute value
				double			limitAfter;		// in %, if limitValue =0 than absolute value
				const char*			   helptext;
				UINT32			measCalRegister;		//  register description for calibration
				double			measLimitBefore;		// in %, if limitValue =0 than absolute value
				double			measLimitAfter;		// in %, if limitValue =0 than absolute value
				const char*			   measHelptext;
				};

				     			// vRange, voltage, delay, load,  adr,  limit,  limitrange
    const  setup_t   setup[]  =   {
		{1000, V2,   2.0, 	0.0,	10e-3,	StLoadNone,	ForceOffset[CalRange2V],    0.5,  	0.03,	"VR=2V Offset Verification",
										UMeasOffset[CalRange2V],    0.5,  	0.03,	"VR=2V UMeas Offset Verification" 	},
		{2000, V2,   2.0, 	2.0,	10e-3,	StLoadNone,	ForceGain[CalRange2V],      0.5,	0.03,	   "VR=2V Gain Verification",
										UMeasGain[CalRange2V],      0.5,	0.03,	   "VR=2V UMeas Gain Verification"},
		{3000, V6,   6.0, 	0.0,	10e-3,	StLoadNone,	ForceOffset[CalRange6V],    0.5,	0.03,	   "VR=6V Offset Calibration",
										UMeasOffset[CalRange6V],    0.5,	0.03,	   "VR=6V UMeas Offset Verification" },
		{4000, V6,   6.0, 	6.0,	10e-3,	StLoadNone,	ForceGain[CalRange6V],      0.5 ,	0.03,	   "VR=6V Gain Verification",
										UMeasGain[CalRange6V],      0.5 ,	0.03,	   "VR=6V UMeas Gain Verification" },
		{5000, V20,  20.0, 	0.0,	20e-3,	StLoadNone,	ForceOffset[CalRange20V],   0.5,    0.03,	"VR=20V Offset Verification",
										UMeasOffset[CalRange20V],   0.5,  	0.03,	"VR=20V UMeas Offset Verification" },
		{6000, V20,  20.0, 	20.0,	20e-3,	StLoadNone,	ForceGain[CalRange20V],     0.5,  	0.03,	   "VR=20V Gain Verification",
										UMeasGain[CalRange20V],     0.5,  	0.03,	   "VR=20V UMeas Gain Verification"  },
		{7000, V60,  60.0, 	0.0,	20e-3,	StLoadNone,	ForceOffset[CalRange60V],   0.5,  	0.03,	"VR=60V Offset Verification",
										UMeasOffset[CalRange60V],   0.5,  	0.03,	"VR=60V UMeas Offset Verification" },
		{8000, V60,  60.0, 	60.0,	20e-3,	StLoadNone,	ForceGain[CalRange60V],     0.5,  	0.03,	   "VR=60V Gain Verification",
										UMeasGain[CalRange60V],     0.5,  	0.03,	   "VR=60V UMeas Gain Verification" },


						};

    // force setups
    // bool	 	  withCalibration = true;  	// set false for calibration check only   !!!!!

    double 		iRange = 0.030;
    double 		pClamp = 0.025;
    double		nClamp = -0.025;
    double		delayTime = 50e-3;
    CSCVIS16Timing  slewRate = Fast;
    CSCVIS16Timing  settlingTime = Fast;
    int       ch = 0;
    int       prev_ch = 16;

    // measure setups
    double	measFilter	= 5000;
    //long		sampleCount  = 1000;
    double		sampleFreq  = 100000;		// in kHz
    //   	double	maxErrorFS = 0.005;	//  = x *0.5 / 100       max FSR error for limit calculation
    //double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation

    double waitDMMReady = 0;
    //long		testNr	= 5;		// number of  measurements per voltage

    int	rng , row;
    double rangeLSB,  rangeFS,  voltage, measRangeFS;
    double measDMMOffset,  measDMMNFS,  measDMMPFS;
    double measOffset,  measNFS,  measPFS;
   // double errorOffset,  errorGain,  errorGain1,  errorMeasOffset, errorMeasGain,  errorMeasGain1;
   double  errorGain,errorMeasGain;;

SERIAL_CHANNEL_LOOP_BEGIN
if(prev_ch != ch) // Iterate through each selected iPin
{
   setChannel(ch);
   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(slot(), ALL_VIS16_CH);
   loadChkCalValues(slot(), ALL_VIS16_CH);
   //m_dLog->DLogTestMessage( 1, "Calibration values after reset and load:" );
   //  printCalValues();


    inst()->setIClamp(sig(), iRange, pClamp, nClamp);
    inst()->setSlewRate(sig(), slewRate);
    inst()->setSettlingTime(sig(), settlingTime);

   inst()->linkFS(sig());

   inst()->setVForce(sig(), 2.0, 0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), delayTime);
   inst()->setSampleFrequency(sig(), sampleFreq);
//   inst()->setMultiple(sig(), sampleCount);
   inst()->setPeriods(sig(), 1);
   inst()->setExtMeasTrigger(sig(), T_Soft);

    // setup DMM path to 2-wire mode with busDMM
   	setDMMPath(2, 1, 1);

		// setup DMM to  range like stopvoltage is
//	measDMMOffset = vm()->dmdInit();					// done only once

		// set channel of souce to CAL_BUS and LO_F to AGND  =======================
  	inst()->setAGNDToCalBus(slot(), true, true);

   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   	inst()->setChannelToCalBus(slot(), channel(), On, On,  On, On, true);
   	PhxUtils::DmdBus_waitSecDly(slot(), 0.001);


 	for ( rng = 0; rng < 4 ; rng++ )			// test 4 ranges
	{
	   row = rng*2;		// row in table for offset

   	   // inst()->setCalibrationLoads(slot(),setup[row].load );      // select load

	   rangeLSB = inst()->getVRangeLSB(setup[row].vRng);
	   rangeFS = inst()->getVRangeValue(setup[row].vRng);		// full scale of range
	   measRangeFS = rangeFS  * (1.0 * ((2.5*11.5)/(4.0 * 7.1)) );


	   voltage = setup[row].voltage;
	   setDMMVoltMode(voltage, 0, 1, waitDMMReady);

	   inst()->setVForce(sig(), setup[row].vRange, voltage);
   	   PhxUtils::DmdBus_waitSecDly(slot(), setup[row].delayTime);
	   breakpoint(string("Cal Offset") + setup[row].helptext, 5);
	   measDMMOffset = vis16measDMM(waitDMMReady);
	   measOffset = triggerAndMeasure(sig(), 0.0, 0);

	   voltage = setup[row+1].voltage;
	   setDMMVoltMode(voltage, 0, 1, waitDMMReady);  	 	// standard precision mode

	   inst()->setVForce(sig(), setup[row+1].vRange, voltage);
   	   PhxUtils::DmdBus_waitSecDly(slot(), setup[row+1].delayTime);
  	   breakpoint(string("Cal +FS") + setup[row+1].helptext, 5);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measPFS = triggerAndMeasure(sig(), 0.0, 0);

	   inst()->setVForce(sig(), setup[row+1].vRange, (-1)*voltage);
   	   PhxUtils::DmdBus_waitSecDly(slot(), setup[row+1].delayTime);
	   breakpoint(string("Cal -FS") + setup[row+1].helptext, 5);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measNFS = triggerAndMeasure(sig(), 0.0, 0);

	   errorGain =  (measDMMPFS-measDMMNFS) / (2*voltage);     // gain should be 1
	   errorMeasGain =  (measPFS-measNFS) / (measDMMPFS-measDMMNFS);     // gain should be 1

	   int tc = 0;// Sub test count
	   int to = 25;// Sub test count offset


checkAndDispCalError("",measDMMPFS, U_V, 0,
					setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].limitAfter/100),
					setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].limitAfter/100),
																				"Cal +FS Voltage", setup[row+1].helptext, setup[row+1].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNFS, U_V, 0,
					-setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].limitAfter/100),
					-setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].limitAfter/100),
																				"Cal -FS Voltage", setup[row+1].helptext, setup[row+1].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMOffset, U_V, 0,
					 setup[row].voltage - (2*setup[row].vRange*setup[row].limitAfter/100),
				 	 setup[row].voltage + (2*setup[row].vRange*setup[row].limitAfter/100),
																				"Cal Offset Voltage", setup[row].helptext, setup[row].testId + (tc+=2)*to);
checkAndDispCalError("",setup[row+1].voltage-measDMMPFS, U_V, 2*setup[row+1].vRange,
					-2*setup[row+1].vRange*setup[row+1].limitAfter/100,
					2*setup[row+1].vRange*setup[row+1].limitAfter/100,
																				 "Cal +FS Error", setup[row+1].helptext, setup[row+1].testId + (tc+=2)*to);
checkAndDispCalError("",-setup[row+1].voltage-measDMMNFS, U_V, 2*setup[row+1].vRange,
					-2*setup[row+1].vRange*setup[row+1].limitAfter/100,
					2*setup[row+1].vRange*setup[row+1].limitAfter/100,
																				 "Cal -FS Error", setup[row+1].helptext, setup[row+1].testId + (tc+=2)*to);
checkAndDispCalError("",setup[row].voltage-measDMMOffset, U_V, 2*setup[row].vRange,
					 -2*setup[row].vRange*setup[row].limitAfter/100,
				 	 2*setup[row].vRange*setup[row].limitAfter/100,
																				 "Cal Offset Error", setup[row].helptext, setup[row].testId + (tc+=2)*to);



	   								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measPFS, U_V, 0,
					setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].measLimitAfter/100),
					setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].measLimitAfter/100),
																	 "Cal +FS ADC Voltage", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);
checkAndDispCalError("",measNFS, U_V, 0,
					-setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].measLimitAfter/100),
					-setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].measLimitAfter/100),
																	 "Cal -FS ADC Voltage", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);
checkAndDispCalError("",measOffset, U_V, 0,
					setup[row].voltage - (2*setup[row].vRange*setup[row].measLimitAfter/100),
					setup[row].voltage + (2*setup[row].vRange*setup[row].measLimitAfter/100),
																	"Cal Offset ADC Voltage", setup[row].measHelptext, setup[row].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMPFS-measPFS, U_V, 2*setup[row+1].vRange,
					-2*setup[row+1].vRange*setup[row+1].measLimitAfter/100,
					2*setup[row+1].vRange*setup[row+1].measLimitAfter/100,
																	"Cal +FS ADC Error", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNFS-measNFS, U_V, 2*setup[row+1].vRange,
					-2*setup[row+1].vRange*setup[row+1].measLimitAfter/100,
					2*setup[row+1].vRange*setup[row+1].measLimitAfter/100,
																	"Cal -FS ADC Error", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMOffset-measOffset, U_V, 2*setup[row].vRange,
					-2*setup[row].vRange*setup[row].measLimitAfter/100,
					2*setup[row].vRange*setup[row].measLimitAfter/100,
																	"Cal Offset ADC Error", setup[row].measHelptext, setup[row].testId + (tc+=2)*to);

	}	// for rng


	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

   	inst()->unlinkFS(sig());
	setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(slot(), StLoadNone);
   	inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off, true);
  	inst()->setAGNDToCalBus(slot(), false, false);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
  prev_ch = ch;
}
SERIAL_CHANNEL_LOOP_END
   return result();
}

void Vis16CMRRIVerification::initTestName()
{
    setTestName("CMRR I Verification");
}

void Vis16CMRRIVerification::registerTask()
{
    //Register("CMRR I Verification", keTSKTYPE_VERIFICATION, "32", "001",
    //                        "CMRR I Verification.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
}


bool Vis16CMRRIVerification::test()
{
\
    double		vRange = 60;
    double		voltage = 60;
    double 		iRange = 0.030;
    double 		pClamp = 0.025;
    double		nClamp = -0.025;
    CSCVIS16Timing  slewRate = Fast;
    CSCVIS16Timing  settlingTime = Fast;
    int       ch = 0;
    int       prev_ch = 16;

    // measure setups
    double	measFilter	= 5000;
    //  long		sampleCount  = 1000;
    double		sampleFreq  = 100000;		// in kHz
    //double	delayTime = 50e-3;			// delaytime before measurement
    double	delayTime = 300e-3;			// delaytime before measurement
    //double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation

    //long		testNr	= 5;		// number of  measurements per voltage

    //double measDMMOffset;
   //double measDMMNFS, measDMMPFS;
    // SPR 154732:  The proper acronym is CMRR, not CMMR.  However, only
    // user-visible string names have been changed at this time.
    double measOffset, measNFS,  measPFS, lastErrorMeasCMMR;
    UINT32   oldCurrentCMMR;

SERIAL_CHANNEL_LOOP_BEGIN
if(prev_ch != ch) // Iterate through each selected iPin
{
   setChannel(ch);
   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(slot(), ALL_VIS16_CH);
   loadChkCalValues(slot(), ALL_VIS16_CH);
   //m_dLog->DLogTestMessage( 1, "Calibration values after reset and load:" );
   //  printCalValues();

	inst()->setIClamp(sig(), iRange, pClamp, nClamp);
	inst()->setSlewRate(sig(), slewRate);
	inst()->setSettlingTime(sig(), settlingTime);

	inst()->linkFS(sig());

	inst()->setVForce(sig(), vRange, voltage);
	inst()->setOGateLow(sig(), On);
	inst()->setOGateHigh(sig(), On);
	inst()->setVIGates(sig(), On, On);

	inst()->setMeasMode(sig(), Current);
	inst()->setMeasFilter(sig(), measFilter);
	inst()->setDelay(sig(), delayTime);
	inst()->setSampleFrequency(sig(), sampleFreq);
	//   inst()->setMultiple(sig(), sampleCount);
	inst()->setPeriods(sig(), 3);
	inst()->setExtMeasTrigger(sig(), T_Soft);

	inst()->readCalReg(slot(), channel(), CurrentCMRR, oldCurrentCMMR);

   	 // -------   measure offset and first error
	 inst()->setVForce(sig(), vRange, 0);
	 measOffset = triggerAndMeasure(sig(), 0.0, 0);

	 inst()->setVForce(sig(), vRange, voltage);		//
	 measPFS = triggerAndMeasure(sig(), 0.0, 0) - measOffset;

	 inst()->setVForce(sig(), vRange, (-1)*voltage);
	 measNFS = triggerAndMeasure(sig(), 0.0, 0)  - measOffset;
	 lastErrorMeasCMMR =  (measPFS-measNFS) ;     // error should be 0


      checkAndDispCalError("",lastErrorMeasCMMR, U_uA, 0,  -30.0e-6, 30.0e-6, "current CMRR error at +-60V / 30mA Range", "", 1000);


	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

   	inst()->unlinkFS(sig());
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
  prev_ch = ch;
}
SERIAL_CHANNEL_LOOP_END
   return result();
}

void Vis16IRangeVerification::initTestName()
{
    setTestName("Current Range Verification");
}

void Vis16IRangeVerification::registerTask()
{
    //Register("Current Range Verification", keTSKTYPE_VERIFICATION, "30", "001", 
    //                        "Current Range Verification.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
}


bool Vis16IRangeVerification::test()
{

   const   double 	iOffsetForce   = 0.03;			// value factor of FS value for offset current measurement

   struct  setup_t   { int testId; CSCVIS16IRange	    iRng;
   				double				iRange;
   				double		 		current;		// current for FS measurement
				double				oc;			// current for offset  - not used 
 				double				delayTime;	  // delaytime after value set
				CSCVIS16StCalLoad	load;              //   StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
				int				calRegName;	//  register description for calibration  
				double			limitBeforePer;		// in % of measValue 
				double			limitBeforeOffset;		//  offset to meas Value
				double			limitAfterPer;		// in % of measValue 
				double			limitAfterOffset;		//  offset to meas Value
				double			limitMeasBeforePer;		// in % of measValue 
				double			limitMeasBeforeOffset;		//  offset to meas Value
				double			limitMeasAfterPer;		// in % of measValue 
				double			limitMeasAfterOffset;		//  offset to meas Value
				double			limitAdcRawOffsetHi;	// Additional limits to take care new limits from Dave Leip
				double			limitAdcRawOffsetLo;
				const char*			   helptext;
				};

				     			// vRange, voltage, delay, load,  adr,  limit,  limitrange
    const  setup_t   setup[]  =   {
		{1000, I300n,  300e-9,  298e-9,	0.0,	500e-3,	St10M,	CalRange300nA,    3.0,    0,
														0.2,	3e-9,
														3.0,	0,
                                       					0.2,	3e-9,
														54.0e-9, -18.0e-9,
														"300nA Verification"		},
																
		{2000, I3u,  	3e-6,	2.98e-6, 	0.0,			100e-3,	St1M,	CalRange3uA,    3.0,    0,
														0.05,	3e-9,
														3.0,	0,
														0.05,	3e-9,
														540.0e-9, -180.0e-9,
														"3uA Verification"		},
																
																
		{3000, I300u,  	300e-6, 298e-6,	0.0,	100e-3,	St10K,	CalRange300uA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														54.0e-6, -18.0e-6,
														"300uA Verification"		},
																
		{4000, I3m,  	3e-3, 	2.98e-3, 	0.0,		20e-3,	St1K,	CalRange3mA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														540.0e-6, -180.0e-6,
														"3mA Verification"		},
																
		{5000, I30m,  30e-3, 	29.8e-3, 	0.0,		20e-3,	St100R,	CalRange30mA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														5.40e-3, -1.80e-3,
														"30mA Verification"		},
																
		{6000, I300m,  300e-3, 298e-3, 	0.0,		20e-3,	St10R,	CalRange300mA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														54.0e-3, -18.0e-3,
														"300mA Verification"		},
		};	

    double 		vRange = 6.0;
    double 		voltage = 6.0;
    CSCVIS16Timing  slewRate = Fast;
    CSCVIS16Timing  settlingTime = Fast;
    int       ch = 0;
    int       prev_ch = 16;

    // measure setups
    double		measFilter	= 5000;
    //long		sampleCount  = 1000;
    double		sampleFreq  = 100000;		// in kHz
    signed int		periods	= 3;
    //double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation
    double  waitDMMReady = 0;
    int	rng ;
    double  rangeFS,  measRangeFS, current, iRange, load;
// double rangeLSB;
    double  measDMMNFS,  measDMMPFS;
    double  measDMMPOffset,  measDMMNOffset;
    double measPOffset, measNOffset,  measNFS,  measPFS;
// double  errorPOffset1,  errorNOffset1;

SERIAL_CHANNEL_LOOP_BEGIN
if(prev_ch != ch) // Iterate through each selected iPin
{
   setChannel(ch);
   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(slot(), ALL_VIS16_CH);
   loadChkCalValues(slot(), ALL_VIS16_CH);
   //m_dLog->DLogTestMessage( 1, "Calibration values after reset and load:" );
   //  printCalValues();


 //   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
    inst()->setSlewRate(sig(), slewRate);
    inst()->setSettlingTime(sig(), settlingTime);
     inst()->setVForce(sig(), vRange, voltage);

   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), Off, Off);

   inst()->setMeasMode(sig(), Current);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
//   inst()->setMultiple(sig(), sampleCount);
   inst()->setPeriods(sig(), periods);
   inst()->setExtMeasTrigger(sig(), T_Soft);


		// setup DMM path to 2-wire mode with busDMM
setDMMPath(2, 1, 1);
		// set channel of souce to CAL_BUS and LO_F to AGND  =======================
  	inst()->setAGNDToCalBus(slot(), true, true);
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   	inst()->setChannelToCalBus(slot(), channel(), On, On,  On, On, true);
   	PhxUtils::DmdBus_waitSecDly(slot(), 0.001);


for ( rng = 0; rng < 6 ; rng++ ) {	// test all 6 current ranges
      inst()->setCalibrationLoads(slot(),setup[rng].load );      // select load
      load = getResistorValue(setup[rng].load );   // get exact resistor value

	   rangeFS = inst()->getIRangeValue(setup[rng].iRng);		// full scale of range
	   measRangeFS = rangeFS  * (1.0 * ((2.5*11.5)/(4.0 * 7.1)) );

      current = setup[rng].current; //  +FS current
      iRange   = setup[rng].iRange; // current range

      setDMMVoltMode((current * iOffsetForce) , 0, 1, waitDMMReady);  // max expected voltage at  nearly 0

					// -------------  set current  with calibration data, recheck calibration

	   							// check offsets, as basic programmed, DMM is in 100mV range

												// + low current , gain calibrated
	   inst()->setVForce(sig(), vRange, voltage);	 //    low current, gain calibratied = offset checkpoint
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
           inst()->setVIGates(sig(), On, On);
   	   PhxUtils::DmdBus_waitSecDly(slot(), setup[rng].delayTime);
	   measDMMPOffset = vis16measDMM(waitDMMReady);
	   measDMMPOffset = measDMMPOffset /  load;
	   measPOffset = triggerAndMeasure(sig(), 0.0, 0.0);

	   inst()->setVForce(sig(), vRange, -1*voltage);	 // - low current, gain calibratied
   	   PhxUtils::DmdBus_waitSecDly(slot(), setup[rng].delayTime);
	   measDMMNOffset = vis16measDMM(waitDMMReady);
	   measDMMNOffset = measDMMNOffset /  load;
	   measNOffset = triggerAndMeasure(sig(), 0.0, 0.0);

	   							// check Full Scales, as basic programmed
           setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS

	   inst()->setIClamp(sig(), iRange, current, -1*current);	// check -FS
   	   inst()->setVIGates(sig(), On, On);
   	   PhxUtils::DmdBus_waitSecDly(slot(), setup[rng].delayTime);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load;
	   measNFS = triggerAndMeasure(sig(), 0.0, 0.0);

	   inst()->setVForce(sig(), vRange, voltage);		//  check +FS current
   	   PhxUtils::DmdBus_waitSecDly(slot(), 2*setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load;
	   measPFS = triggerAndMeasure(sig(), 0.0, 0.0);


	inst()->setVIGates(sig(), Off, Off);
	   int tc = 0;// Sub test count
	   int to = 25;// Sub test count offset
								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measDMMPFS, U_A, 0,
					setup[rng].current - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
					setup[rng].current + (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
																				 "Cal +FS Current ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMPOffset, U_A, 0,
					(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
					(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
																				"Cal +Offset Current ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNFS, U_A, 0,
					-setup[rng].current - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
					-setup[rng].current + (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
																				"Cal -FS Current ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNOffset, U_A, 0,
					-(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
					-(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
																				"Cal -Offset Current ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);


checkAndDispCalError("",current-measDMMPFS, U_A, 2*setup[rng].iRange,
					-(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
					 (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
																					"Cal +FS Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",current * iOffsetForce - measDMMPOffset, U_A, 2*setup[rng].iRange,
					 -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
					(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
																				"Cal +Offset Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",-current-measDMMNFS, U_A, 2*setup[rng].iRange,
					-(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
					 (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
																					"Cal -FS Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",-current * iOffsetForce - measDMMNOffset, U_A, 2*setup[rng].iRange,
					 -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
					(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),
																					"Cal -Offset Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);

// The following datalog has been changed to datalog the the raw ADC measurements and the limits are set wide (30%).
// Also the limits should not vary from run to run.
 double expI=setup[rng].current;
 checkAndDispCalError("",measPFS, U_A, 0,
					 expI - (expI*0.3),
					 expI + (expI*0.3),
					 "Cal +FS ADC Raw Current", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);

 checkAndDispCalError("",measNFS, U_A, 0,
					  -expI - (expI*0.3),
					  -expI + (expI*0.3),
					  "Cal -FS ADC Raw Current", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);

 checkAndDispCalError("",measPOffset, U_A, 0,
#if (0) // New limits for Phoenix
					  (expI*iOffsetForce) - (expI*iOffsetForce*0.3),
					  (expI*iOffsetForce) + (expI*iOffsetForce*0.3),
#else
					  setup[rng].limitAdcRawOffsetLo,
					  setup[rng].limitAdcRawOffsetHi,
#endif
					  "Cal Offset ADC Raw Current", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
 

checkAndDispCalError("",measDMMPFS-measPFS, U_A, 2*setup[rng].iRange,
					-(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),
					(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),
																			"Cal +FS ADC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNFS-measNFS, U_A, 2*setup[rng].iRange,
					-(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),
					(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),
																			"Cal -FS ADC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMPOffset-measPOffset, U_A, 2*setup[rng].iRange,
					-(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),
					(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),
																			"Cal Offset ADC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
	}	// for rng

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

   	inst()->unlinkFS(sig());
setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(slot(), StLoadNone);
   	inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off, true);
  	inst()->setAGNDToCalBus(slot(), false, false);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
  prev_ch = ch;
}
SERIAL_CHANNEL_LOOP_END
return result();
}

void Vis16VDiffRangeVerification::initTestName()
{
    setTestName("Diff Voltage Range Verification");
}

void Vis16VDiffRangeVerification::registerTask()
{
    //Register("Diff Voltage Range Verification", keTSKTYPE_VERIFICATION, "24", "001", 
    //                        "Diff Voltage Range Verification.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
}

bool Vis16VDiffRangeVerification::test()
{

   struct  setup_t   { int testId; CSCVIS16VDiffRange	diffvRng;
   				double			diffvRange;
   				double			vRange;
   				double		 	voltageHigh;
 				double			delayTime;
				int			calRegName;	//  register description for calibration  
				double			limitBeforePer;		// in % of measValue 
				double			limitBeforeOffset;		//  offset to meas Value
				double			limitAfterPer;		// in % of measValue 
				double			limitAfterOffset;		//  offset to meas Value
				double			limitMeasBeforePer;		// in % of measValue 
				double			limitMeasBeforeOffset;		//  offset to meas Value
				double			limitMeasAfterPer;		// in % of measValue 
				double			limitMeasAfterOffset;		//  offset to meas Value
				const char*			   helptext;
				};


#if false
   const int CalRangeDiff10V   = 0;
   const int CalRangeDiff2V    = 1;
   const int CalRangeDiff200mV = 2;
   const int CalRangeDiff20mV  = 3;

   const csc::UINT32 VDiffOffset[]        = {0x9c0, 0x9c4, 0x9c8, 0x9cc};
   const csc::UINT32 VDiffGain[]          = {0x9d0, 0x9d4, 0x9d8, 0x9dc};

  enum CSCVIS16VRange {V2, V6, V20, V60};

   enum CSCVIS16VDiffRange {DiffV20m, DiffV200m, DiffV2, DiffV10};
   double getVDiffRangeValue(vis16::CSCVIS16VDiffRange rng);
   double getVDiffRangeLSB(vis16::CSCVIS16VDiffRange rng);


#endif

				     			// vRange, voltage, delay, load,  adr,  limit,  limitrange  
    const  setup_t   setup[]  =   {  
   	{1000, DiffV20m,  20e-3,  2.0,  20e-3,    50e-3, 	CalRangeDiff20mV,      10.0,    0.0,
														0.5,	0.0,
														3.0,	0.1e-3,
														0.5,	0.0,
														"20mV Verification"		},
				 
   	{2000, DiffV200m,  200e-3,  2.0,  200e-3,    50e-3, 	CalRangeDiff200mV,      10.0,    0.0,
														0.1,	0.0,
														3.0,	0.1e-3,
														0.3,	0.0,
														"200mV Verification"		},
				 
   	{3000, DiffV2,  2.0,  2.0,  2.0,    50e-3, 	CalRangeDiff2V,      10.0,    0.0,
														0.1,	0.0,
														3.0,	0.1e-3,
														0.1,	0.0,
														"2V Verification"		},
				 
   	{4000, DiffV10,  5.0,  6.0, 5.0,   50e-3, 	CalRangeDiff10V,      10.0,    0.0,
														0.1,	0.0,
														3.0,	0.1e-3,
														0.1,	0.0,
														"5V Verification"		},
				 
						};
						
						
    // force setups
//     bool	 	  withCalibration = true;  	// set false for calibration check only   !!!!!

    double 		iRange = 0.0003;
    double 		pClamp = 0.0003;
    double		nClamp = -0.0003;
    CSCVIS16Timing  slewRate = Fast;
    CSCVIS16Timing  settlingTime = Fast;
    int       ch = 0;
    int       prev_ch = 16;

    // measure setups 
    double	measFilter	= 5000;		
    //long		sampleCount  = 1000;
    //long		periods		=1;
    double		sampleFreq  = 100000;		// in kHz
 
    double waitDMMReady = 0;
    signed int		  channelPDiff, channelNDiff;
    // long channelDiff = 0; 
    int	rng;
    double voltagePCH, voltageNCH, measRangeFS, measRangeLSB;
    double measDMMNFS,  measDMMPFS, measDMMNCH, measDMMPOffset;
    //double measDMMOffset; 
    double measOffset,  measNFS,  measPFS;
    //double errorGain, errorOffset1,errorGain1,errorMeasOffset; 

SERIAL_CHANNEL_LOOP_BEGIN
if(prev_ch != ch) // Iterate through each selected iPin
{
   //msg() << "CH=" << ch << "  ch % 1=" << (ch)%1 << endl;
   //lot(msg());
   if(((ch) % 2) != 0) continue;
   setChannel(((ch)/2)+24);

   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(slot(), ALL_VIS16_CH);
   loadChkCalValues(slot(), ALL_VIS16_CH);
   //m_dLog->DLogTestMessage( 1, "Calibration values after reset and load:" );
   //  printCalValues();
   


   channelPDiff = ((channel()-24)*2);
   channelNDiff = channelPDiff+1;

    inst()->linkFS(sig());
    inst()->setSlewRate(sig(), slewRate);
    inst()->setSettlingTime(sig(), settlingTime);

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   inst()->setVForce(sig(), 2.0, 0);	

   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), Off);
   inst()->setVIGates(sig(), On, On);

   inst()->setMeasMode(sig(), DiffVM);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
//   inst()->setMultiple(sig(), sampleCount);
   inst()->setPeriods(sig(), 1);
   inst()->setExtMeasTrigger(sig(), T_Soft);


		// setup DMM path to 2-wire mode with busDMM
setDMMPath(2, 1, 1);
	
		// setup DMM to  range like stopvoltage is	
//	measDMMOffset = vm()->dmdInit();					// done only once
	
		// set channel of souce to CAL_BUS and LO_F to AGND  =======================
  	inst()->setAGNDToCalBus(slot(), true, true);
  	PhxUtils::DmdBus_waitSecDly(slot(), 0.001);
		
for ( rng = 0; rng < 4 ; rng++ )  { // test 4 ranges
   inst()->setDiffVMRange(sig(), setup[rng].diffvRange);

	   measRangeFS = inst()->getVDiffRangeValue(setup[rng].diffvRng);		// full scale of range 
	   measRangeLSB = inst()->getVDiffRangeLSB(setup[rng].diffvRng);
   measRangeLSB = measRangeLSB * 1.2;      //  10k+50k devider before ADC;
	   
   //	   inst()->setDiffVMRange(sig(), setup[rng].diffvRange);
					
	   voltagePCH = setup[rng].voltageHigh;			// P-channel to +FS voltage
	   voltageNCH = 0;					        //   N-channel to 0V
					
	   inst()->setVForce(sig(channelPDiff), setup[rng].vRange, voltagePCH);
	   inst()->setVForce(sig(channelNDiff), 2.0 , voltageNCH);
						   	
											// check N-channel 0V with DMM
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
           inst()->setChannelToCalBus(slot(), channelNDiff, On, On,  On, On, true);
           PhxUtils::DmdBus_waitSecDly(slot(), 0.001);
   setDMMVoltMode(0, 0, 1, waitDMMReady);
 	   inst()->setOGateHigh(sig(channelNDiff), On);
    	   PhxUtils::DmdBus_waitSecDly(slot(), setup[rng].delayTime);
	   
	   measDMMNCH = vis16measDMM(waitDMMReady);
   breakpoint(string("Meas N-Channel 0V with DMM") +  setup[rng].helptext, 5);
   inst()->setOGateHigh(sig(channelNDiff), Off);
   PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
   inst()->setChannelToCalBus(slot(), channelNDiff, Off, Off, Off, Off,  true);
   PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

                                    // prepare to check P-channel  with DMM
      // connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(slot(), channelPDiff, On, On,  On, On, true);
   PhxUtils::DmdBus_waitSecDly(slot(), 0.001);


					//  ---------------- Uncal  calibrate offset of one range  ---------------------- 
					// P-Channel program to 0V
					// N-Channel ist already programmed to 0V and measured
					
	   inst()->setVForce(sig(channelPDiff), 2.0, 0.0);
   setDMMVoltMode(0.01 , 0, 1, waitDMMReady);  //  use small DMM range
	   inst()->setOGateHigh(sig(), On);			// open force/sense to short sense lines over calbus
    	   PhxUtils::DmdBus_waitSecDly(slot(), setup[rng].delayTime);
	   measDMMPOffset = vis16measDMM(waitDMMReady);
   breakpoint(string("Meas P-Channel 0V with DMM; 0V diffVoltage ADC; gain calibrated") + setup[rng].helptext, 5);

                                 // check offset calibration

	   measOffset  =  triggerAndMeasure(sig(), 0.0, 0);
	   measOffset  =  measOffset - (measDMMPOffset - measDMMNCH);
	   inst()->setOGateHigh(sig(), Off);		//	open both channels
	   PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
	   
	   										// check  FS Voltage   P-Channel high, N-Channel low
	   
 	   inst()->setVForce(sig(channelPDiff), setup[rng].vRange, voltagePCH);
	   inst()->setVForce(sig(channelNDiff), 2.0 , voltageNCH);
 		   											
											// check N-channel 0V with DMM
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
	   inst()->setChannelToCalBus(slot(), channelPDiff, Off, Off, Off, Off, true);   
  	   PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

           inst()->setChannelToCalBus(slot(), channelNDiff, On, On,  On, On, true);
   setDMMVoltMode(0, 0, 1, waitDMMReady);
 	   inst()->setOGateHigh(sig(channelNDiff), On);
    	   PhxUtils::DmdBus_waitSecDly(slot(), setup[rng].delayTime);
	   
	   measDMMNCH = vis16measDMM(waitDMMReady);
   breakpoint(string("Remeas N-Channel 0V with DMM") + setup[rng].helptext, 5);
 	   inst()->setOGateHigh(sig(channelNDiff), Off);
           inst()->setChannelToCalBus(slot(), channelNDiff, Off, Off, Off, Off,  true);
	   
											// check P-channel  with DMM
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
           inst()->setChannelToCalBus(slot(), channelPDiff, On, On,  On, On, true);
   setDMMVoltMode(voltagePCH, 0, 1, waitDMMReady);
	   inst()->setOGateHigh(sig(), On);		//	open both channels
    	   PhxUtils::DmdBus_waitSecDly(slot(), setup[rng].delayTime);
	   
	   measDMMPFS = vis16measDMM(waitDMMReady);
   breakpoint(string("Meas P-Channel +FS diffVoltage with DMM and ADC; cal mode") + setup[rng].helptext, 5);
	   measPFS = triggerAndMeasure(sig(), 0.0, 0);
	   measPFS  =  measPFS - (measDMMPFS - measDMMNCH);  // norm to input voltage
	   	   	   
	   inst()->setVForce(sig(channelPDiff), setup[rng].vRange, -1*voltagePCH);
	   PhxUtils::DmdBus_waitSecDly(slot(), setup[rng].delayTime);

	   measDMMNFS = vis16measDMM(waitDMMReady);
   breakpoint(string("Meas P-Channel -FS diffVoltage with DMM and ADC; cal mode") + setup[rng].helptext, 5);
	   measNFS = triggerAndMeasure(sig(), 0.0, 0);
	   measNFS  =  measNFS - (measDMMNFS - measDMMNCH);  // norm to input voltage
	   
	   inst()->setOGateHigh(sig(), Off);			// close both channels
	   inst()->setChannelToCalBus(slot(), channelPDiff, Off, Off, Off, Off,  true);
     PhxUtils::DmdBus_waitSecDly(slot(), 0.001);



	// display calibrated values
	   int tc = 0;// Sub test count
	   int to = 25;// Sub test count offset
checkAndDispCalError("",measPFS, U_V, 2*setup[rng].diffvRange, 
					-(2*setup[rng].diffvRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					(2*setup[rng].diffvRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				 "Cal +FS DiffVoltage ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measNFS, U_V, 2*setup[rng].diffvRange, 
					-(2*setup[rng].diffvRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					(2*setup[rng].diffvRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				 "Cal -FS DiffVoltage ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measOffset, U_V, 2*setup[rng].diffvRange, 
					-(2*setup[rng].diffvRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					(2*setup[rng].diffvRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				 "Cal Offset DiffVoltage ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);

   }	// for rng


	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

  inst()->unlinkFS(sig());
  setDMMPath(0, 1, 1);
  inst()->setCalibrationLoads(slot(), StLoadNone);
      inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off, true);
  inst()->setAGNDToCalBus(slot(), false, false);
  PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
  prev_ch = ch;
} // end channel loop
SERIAL_CHANNEL_LOOP_END
return result();
}

void Vis16RLoadVerification::initTestName()
{
    setTestName("Load Resistor Verification");
}

void Vis16RLoadVerification::registerTask()
{
    //Register("Load Resistor Verification", keTSKTYPE_VERIFICATION, "40", "001", 
    //                        "Load Resistor Verification");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
}


bool Vis16RLoadVerification::test()
{
      struct  setup_t   { int testId; CSCVIS16StCalLoad	load;               //   StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
   				double			normValue;
				double			delayTime;
				CSCVIS16EepromData	calRegister;		//  register description for calibration  
				double			limit;		// in %,
				double         diffLimit;  // in % used for a check of resistance values
				const char*			   helptext;
				};

#if false
   enum CSCVIS16EepromData {EepromVersion, CalDateHigh, CalDateLow,
                    BoardVersionHigh, BoardVersionLow,
                    CalR1=BoardVersionLow+2, CalR2, CalR3, CalR4, CalR5,
                    CalR6, CalR7, CalR8, CalR9, CalR10, RefValue, EepromDataEnd};
		    
		       enum CSCVIS16StCalLoad {StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M};
#endif

                        // vRange, voltage, delay, load,  adr,  limit,  limitrange
const  setup_t   setup_phx[]  =   {
   // Original of 10 Ohm setting and checking
   {1000, St10R,	10,		100e-3,     CalR1,    0.3,   0.13,  "10R Load Verification"	},
   {2000, St100R,	100,	100e-3,     CalR2,    0.25,  0.025, "100R Load Verification"},
   {3000, St1K,		1000,	100e-3,     CalR3,    0.25,  0.025, "1K Load Verification"	},
   {4000, St10K,	10000,	200e-3,     CalR4,    0.25,  0.025, "10K Load Verification"	},
   {5000, St1M,		1e6,	200e-3,     CalR6,    0.25,  0.025, "1M Load Verification"	},
   {6000, St10M,	10e6,	200e-3,     CalR7,    0.25,  0.5,   "10M Load Verification"	},
   };

const  setup_t   setup[]  =   {
   // Original of 10 Ohm setting and checking
   {1000, St10R,	10,    100e-3,     CalR1,    1.0,   0.13,   "10R Load Verification"	},
   {2000, St100R,	100,   100e-3,     CalR2,    0.25,  0.025,  "100R Load Verification"},
   {3000, St1K,		1000,  100e-3,     CalR3,    0.25,  0.025,  "1K Load Verification"	},
   {4000, St10K,	10000, 200e-3,     CalR4,    0.25,  0.025,  "10K Load Verification"	},
   {5000, St1M,		1e6,   200e-3,     CalR6,    0.25,  0.025,  "1M Load Verification"	},
   {6000, St10M,	10e6,  200e-3,     CalR7,    0.25,  0.5,    "10M Load Verification"	},
   };


    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());

    // force setups
//     bool	 	  withCalibration = true;  	// set false for calibration check only   !!!!!

    double waitDMMReady = 0;
    signed int	testNr	= 1;		// number of  measurements per voltage
    int		runs,	rng;
    int 	start_idx = 0;
    int 	end_idx   = 6;
    int		gpmu_slot;
    //bool	fail = false;

    CSCHP34401AMeter* 	dvm;

    double measDMM, normResistance, readValue, diffLoad;
    double oldCalData[6];
    double measCalData[6];


    // reset calvalues in hardware to eeprom values and read eeprom values in software
    inst()->resetCalValues(slot(), ALL_VIS16_CH);
    loadChkCalValues(slot(), ALL_VIS16_CH);
    //m_dLog->DLogTestMessage( 1, "Calibration values after reset and load:" );
    //  printCalValues();

    // to make shure,  all channels are open
    inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off,  true);
    PhxUtils::DmdBus_waitSecDly(slot(), 0.001);

    if (testerType == "PHX")
    {
	int 				to = 25;		// Sub test count offset
	double				iReading100;
	double				iReading10;
	double				vReading;
	double				forceI[2] = { 0.1, 0.01};
	double				IRange[2] = { 0.1, 0.01};

    start_idx = 2;
    end_idx   = 4;

	Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	int module;
	translator.systemSlot2physicalCageSlot(slot(), module);
	gpmu_slot = translator.physicalCageSlot2systemSlot(module, 30);
	g_pmu->init(gpmu_slot);

    dvm = new CSCHP34401AMeter();

    // Start with current source reading. Use DMM to get accurate current source output
	PhxUtils::controlDvmMIRelay(gpmu_slot, true);
	PhxUtils::controlK1Relay(gpmu_slot, true);

	dvm->confIRng( hundredMiliAmp, 1);
	g_pmu->force(gpmu_slot, 1, 6.0, 16.0, 0.1, 0.1,  DcvPmu::ForceCurrent);
	g_pmu->close_relay_cal_bus(gpmu_slot, 1);
	// Open K47, K5
	PhxUtils::controlK47K5Rlay(gpmu_slot, false);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	g_pmu->gate_on(gpmu_slot, 1);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
	dvm->readMeter(iReading100);

	g_pmu->gate_off(gpmu_slot, 1);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	g_pmu->force(gpmu_slot, 1, 6.0, 16.0, 0.01, 0.01,  DcvPmu::ForceCurrent);
	g_pmu->gate_on(gpmu_slot, 1);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
	dvm->readMeter(iReading10);
	g_pmu->gate_off(gpmu_slot, 1);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	g_pmu->open_relay_cal_bus(gpmu_slot, 1);
	PhxUtils::controlDvmMIRelay(gpmu_slot, false);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

    // Use DMM meter to measure the voltage drop of the cal resistor. 
    // Connect Cal Bus relay to the external dvm
    setDMMPath(4, 1, 1);
    PhxUtils::controlDVMRelays( gpmu_slot, false);
	PhxUtils::controlDvmMVRelay(gpmu_slot, true);

	// set channel of souce to CAL_BUS and LO_F to AGND  =======================
  	inst()->setAGNDToCalBus(slot(), true, true);
  	PhxUtils::DmdBus_waitSecDly(slot(), 0.001);

	dvm->confVoltRng( oneVolt, 1);
	dvm->setInputImpedance(10.0e+9);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

    for ( rng = 0; rng < 2 ; rng++ )
    { 
      normResistance = setup[rng].normValue;
      inst()->setCalibrationLoads(slot(),setup[rng].load );      // select load
      inst()->getResistorCalValue(slot(),setup[rng].calRegister, readValue);
      oldCalData[rng] = readValue;

      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	  g_pmu->force(gpmu_slot, 1, 6.0, 16.0, forceI[rng], IRange[rng],  DcvPmu::ForceCurrent);
	  g_pmu->close_relay_cal_bus(gpmu_slot, 1);

	  // Open K47, K5
	  PhxUtils::controlK47K5Rlay(gpmu_slot, false);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
	  g_pmu->gate_on(gpmu_slot, 1);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	  dvm->readMeter(vReading);

	  g_pmu->gate_off(gpmu_slot, 1);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	  g_pmu->open_relay_cal_bus(gpmu_slot, 1);
	  if (rng == 0)
	  {
      	measCalData[rng] = vReading / iReading100;
	  }
	  else
	  {
      	measCalData[rng] = vReading / iReading10;
	  }

      diffLoad = measCalData[rng] - oldCalData[rng];  // difference
      diffLoad = diffLoad / (normResistance/100);  // convert difference in % of norm value

      checkAndDispCalError("",measCalData[rng], U_Ohms, 0,
               		normResistance - (normResistance*setup_phx[rng].limit/100),
               		normResistance + (normResistance*setup_phx[rng].limit/100),
               		"Measurement Value ", setup_phx[rng].helptext, setup_phx[rng].testId + to);

      char message[80];
      snprintf(message, sizeof(message), "(%f)Difference to stored ", oldCalData[rng]);
      checkAndDispCalError("",diffLoad, U_PERCENT, 0,
               		-1*(setup_phx[rng].diffLimit),  +1*(setup_phx[rng].diffLimit),
               		message, setup_phx[rng].helptext, setup_phx[rng].testId + 2*to);
			
	  g_pmu->gate_off(gpmu_slot, 1);
	  g_pmu->force(gpmu_slot, 1, 6.0, 16.0, 0.0001, 0.1, DcvPmu::ForceCurrent);
    }

	PhxUtils::controlDvmMVRelay(gpmu_slot, false);
	g_pmu->init(gpmu_slot);
  	PhxUtils::DmdBus_waitSecDly(slot(), 0.1);

	// dvm->confVoltRng( oneVolt, 1);
	// dvm->setInputImpedance(10.0e+9);

	dvm->confVoltRng(tenVolt, 2);
	dvm->confResRng(hundredKOhm, 1);
	dvm->setInputImpedance(10.0e+6);
  	PhxUtils::DmdBus_waitSecDly(slot(),0.01);

    }  //if testerType == "PHX"

		// setup DMM path to 4-wire mode with busDMM
   setDMMPath(4, 1, 1);
   if(vm() != 0){
	   vm()->dmdFResConfig();						// auf R configuration
        vm()->setNPLC(FRes, 100);
   }
	
		// set channel of souce to CAL_BUS and LO_F to AGND  =======================
  	inst()->setAGNDToCalBus(slot(), true, true);
  	PhxUtils::DmdBus_waitSecDly(slot(), 0.1);
	
   for ( rng = start_idx; rng < end_idx ; rng++ ) {  // test all restistance
	   // Skip 10-Ohm resistor verify

      inst()->setCalibrationLoads(slot(),setup[rng].load );      // select load
      normResistance = setup[rng].normValue;
      inst()->getResistorCalValue(slot(),setup[rng].calRegister, readValue);
      oldCalData[rng] = readValue;

 	  waitDMMReady = 200e-3;
      breakpoint(string("Calibrate") + setup[rng].helptext, 5);

	  //int tc = 0;// Sub test count
	  int to = 25;// Sub test count offset

      for ( runs = 0; runs < testNr ; runs++ )  {
		  if(vm() != 0){
			  measDMM = vm()->measRes();
		  }else{
			  measDMM = 0;
		  }

         measCalData[rng] = measDMM;
         PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);  
            // compare old value and new value
         diffLoad = measCalData[rng] - oldCalData[rng];  // difference
         diffLoad = diffLoad / (normResistance/100);  // convert difference in % of norm value

         checkAndDispCalError("",measCalData[rng], U_Ohms, 0,
               		normResistance - (normResistance*setup[rng].limit/100),
               		normResistance + (normResistance*setup[rng].limit/100),
               		"Measurement Value ", setup[rng].helptext, setup[rng].testId + to);

		// Disable 10 Ohm data to be logged.
		 if (rng != 0)
		 {
			      char message[80];
            snprintf(message, sizeof(message), "(%f)Difference to stored ", oldCalData[rng]);
         	checkAndDispCalError("",diffLoad, U_PERCENT, 0,
               		-1*(setup[rng].diffLimit),  +1*(setup[rng].diffLimit),
               		message, setup[rng].helptext, setup[rng].testId + 2*to);
		 }
			
         } // for testNr
      }	// for rng


	// Use Phx PMU to calibrate the 10M Ohm resistor
    if (testerType == "PHX")
	{
	int 	to 			 = 25;// Sub test count offset
	double	fi[]         = { 4.0e-6, 400.0e-9};
    eVrng   dvm_vrange[] = { oneVolt, hundredMiliVolt };

	for (rng = 4; rng < 6; rng++)
	{
		double	rReading=0.0;
		double	vReading=0.0;
		double	offsetReading=0.0;
		double	iMeas=0.0;

		int numSamples = 1;
		if (rng == 4)
			numSamples = 5;

        normResistance = setup[rng].normValue;
        inst()->setCalibrationLoads(slot(),setup[rng].load );      // select load
        inst()->getResistorCalValue(slot(),setup[rng].calRegister, readValue);
        oldCalData[rng] = readValue;

	    g_pmu->init(gpmu_slot);

   		// to make shure,  all channels are open
   	    inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off,  true);
  	    inst()->setAGNDToCalBus(slot(), true, true);
        PhxUtils::DmdBus_waitSecDly(slot(), 0.001);

		// Connect 80K Ohm reference resistor
		PhxUtils::PhxWriteReg(0x420, gpmu_slot, 2, 0x2000);
		// Close the relays to DMM
		PhxUtils::controlDVMRelays(gpmu_slot, true);
		// Close the relays to ref resistors
		PhxUtils::controlRefMuxRelays(gpmu_slot, true);
		dvm->confResRng(hundredKOhm, 1);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
	    dvm->readMeter(rReading);

		// Open the relays to DMM
		PhxUtils::controlDVMRelays(gpmu_slot, false);
		PhxUtils::controlDvmMVRelay(gpmu_slot, true);

		// Close K1
		PhxUtils::controlK1Relay(gpmu_slot, true);

		dvm->confVoltRng(dvm_vrange[rng-4], 1);
		dvm->setInputImpedance(10.0e+9);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

		for (int idx = 0; idx < numSamples; idx++){
			double sampleBuff = 0.0;
			dvm->readMeter(sampleBuff);
			offsetReading += sampleBuff;
		}
		offsetReading /= numSamples;

		g_pmu->force(gpmu_slot, 1, 6.0, 16.0, fi[rng-4], 10.0e-6,  DcvPmu::ForceCurrent);
	    g_pmu->close_relay_cal_bus(gpmu_slot, 1);

		// Open K47, K5 and K16
		PhxUtils::controlK47K5Rlay(gpmu_slot, false);
		PhxUtils::controlK16Relay(gpmu_slot, false);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

		g_pmu->gate_on(gpmu_slot, 1);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

		for (int idx = 0; idx < numSamples; idx++){
			double sampleBuff = 0.0;
			dvm->readMeter(sampleBuff);
			vReading += sampleBuff;
		}
		vReading /= numSamples;

		g_pmu->gate_off(gpmu_slot, 1);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

		g_pmu->open_relay_cal_bus(gpmu_slot, 1);
		dvm->setInputImpedance(10.0e+6);

		vReading -= offsetReading;
		iMeas = vReading / rReading;

		//*********************************************
		// Measure the voltage drop of 10M/1M Ohms resistor
		//*********************************************
		PhxUtils::controlRefMuxRelays(gpmu_slot, false);

        setDMMPath(4, 1, 1);
  	    inst()->setAGNDToCalBus(slot(), true, true);
  	    PhxUtils::DmdBus_waitSecDly(slot(), 0.001);

		// Open DVM relays
		PhxUtils::controlDVMRelays(gpmu_slot, false);

		PhxUtils::controlK1Relay(gpmu_slot, true);

        inst()->setCalibrationLoads(slot(),setup[rng].load );      // select load

		dvm->confVoltRng(tenVolt, 1);
		dvm->setInputImpedance(10.0e+9);
		g_pmu->force(gpmu_slot, 1, 6.0, 16.0, fi[rng-4], 10.0e-6,  DcvPmu::ForceCurrent);
		g_pmu->close_relay_cal_bus(gpmu_slot, 1);
		PhxUtils::controlK47K5Rlay(gpmu_slot, false);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

		g_pmu->gate_on(gpmu_slot, 1);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),200);

		vReading = 0.0;
		for (int idx = 0; idx < numSamples; idx++){
			double sampleBuff = 0.0;
			dvm->readMeter(sampleBuff);
			vReading += sampleBuff;
		}
		vReading /= numSamples;

		g_pmu->gate_off(gpmu_slot, 1);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),200);
		dvm->setInputImpedance(10.0e+6);
		g_pmu->open_relay_cal_bus(gpmu_slot, 1);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	    g_pmu->init(gpmu_slot);

        measCalData[rng] = vReading / iMeas;

        diffLoad = measCalData[rng] - oldCalData[rng];  // difference
        diffLoad = diffLoad / (normResistance/100);  // convert difference in % of norm value

        checkAndDispCalError("",measCalData[rng], U_Ohms, 0,
               		normResistance - (normResistance*setup_phx[rng].limit/100),
               		normResistance + (normResistance*setup_phx[rng].limit/100),
               		"Measurement Value ", setup_phx[rng].helptext, setup_phx[rng].testId + to);

        char message[80];
        snprintf(message, sizeof(message), "(%f)Difference to stored ", oldCalData[rng]);
        checkAndDispCalError("",diffLoad, U_PERCENT, 0,
               		-1*(setup[rng].diffLimit),  +1*(setup[rng].diffLimit),
               		message, setup_phx[rng].helptext, setup_phx[rng].testId + 2*to);

	}

    delete dvm;
	}

   // check calibration write values
   for ( rng = 0; rng < 6 ; rng++ ) {	// test 6 ranges
		
	   // Skip 10-Ohm resistor verify
	   // if (rng == 0) continue;

	    //int tc = 0;// Sub test count
	    int to = 25;// Sub test count offset

	  	normResistance = setup[rng].normValue;
	 	inst()->getResistorCalValue(slot(),setup[rng].calRegister, readValue);
	   	checkAndDispCalError("",readValue, U_Ohms, 0,  
					normResistance - (normResistance*setup[rng].limit/100), 
					normResistance + (normResistance*setup[rng].limit/100), 
					"EEPROM Value after ", setup[rng].helptext, setup[rng].testId + 3*to);
        }	


   setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(slot(), StLoadNone);     
  	inst()->setAGNDToCalBus(slot(), false, false);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
	if(vm() != 0){
		vm()->dmdVoltConfig();						// auf Vmeas configuration
	}


	return result();
}

void Vis16CheckTemperature::initTestName()
{
    setTestName("Verify Temperature");
}

void Vis16CheckTemperature::registerTask()
{
    //Register("Verify Temperature", keTSKTYPE_VERIFICATION, "9", "001", 
    //                        "Verify Temperature");
    //DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
}


bool Vis16CheckTemperature::test()
{
        struct  sensor_t   { int testId; const csc::UINT32 TempSensorRegister;
     				double		LL;
				double		UL;
				const char*			   helptext;
				};

	const  sensor_t   sensor[]  =   {
								{ 	1000, 0x000100,    15,	73,   "Sensor1 MB - B4 Channel 15"},
								{ 	2000, 0x000110,    15,	55,   "Sensor2 MB - B1 Channel 0"},
								{ 	3000, 0x000120,    15,	73,   "Sensor3 MB - B3 Supply" },
								{ 	4000, 0x000130,    15,	55,   "Sensor4 MB - B2 PCI_IF" },
								{ 	5000, 0x178100,    15,	65,   "Sensor1 Add-On" },
								{ 	6000, 0x178110,    15,	65,   "Sensor2 Add-On" },
								{ 	7000, 0x178120,    15,	65,   "Sensor3 Add-On" },
								{ 	8000, 0x178130,    15,	65,   "Sensor4 Add-On" },
							};

  int adr = 0;
  UINT32 readData = 0;
  double  temperatur =0;


  for ( adr = 0; adr < 8 ; adr++ )
	   {
    		inst()-> readReg(slot(),  sensor[adr].TempSensorRegister, readData,  0);

		// bit 7..15  /  0.5Grad LSB
		temperatur = readData / 128 * 0.5;

	  checkAndDispResultTemp(temperatur, sensor[adr].LL, sensor[adr].UL,  sensor[adr].helptext, sensor[adr].testId);

	   }
  return result();  // for warning only...
}

void Vi1xMeasureCurrentLeakage::initTestName()
{
  setTestName(DiagSupportLib::GetExternalName());
} // end Vi1xMeasureCurrentLeakage::initTestName()

void Vi1xMeasureCurrentLeakage::registerTask()
{
} // end Vi1xMeasureCurrentLeakage::registerTask()

bool Vi1xMeasureCurrentLeakage::test()
{
  using namespace UTL;
  using namespace LTXC::PHX_DADAPTER::SEG1::CPID;
  using namespace PHX_VI1x::SPIBUS::SMTX;

  unsigned short channel = 0;
  csc::UINT32 addr;
  const UINT32 relayOpen = 0x000;
  const UINT32 relayMeasCurrent = 0x01F; // close relays K1-K6
  const UINT32 relayAltPath = 0x017; // close relays K2-K6
  const double vForceMeasCurrentPos = 60.0; // Voltage = 60.0V
  const double vForceMeasCurrentNeg = -60.0; // Voltage = -60.0V
  const double vForceMeasCurrentPosRange = 60.0; // Voltage Range = 60.0V
  const double vForceMeasCurrentNegRange = -60.0; // Voltage Range = -60.0V
  const double vForceMeasCurrentZero = 0.0; // Voltage = 0.0V
  double currentLeakagePos = 0.0;
  double currentLeakageNeg = 0.0;
  const double measCurrentRange = 300.0e-9;
  const double measCurrent = 300.0e-9;
  const double measCurrent30mA = 30.0e-3;

  const double loLimitCurrentZero = -1.2e-9;
  const double hiLimitCurrentZero = 1.2e-9;
  const double loLimitCurrentPos = -61.2e-9;
  const double hiLimitCurrentPos = 61.2e-9;
  const double loLimitCurrentNeg = -61.2e-9;
  const double hiLimitCurrentNeg = 61.2e-9;
  const double loLimitVoltageZero = -10.0e-3;
  const double hiLimitVoltageZero = 10.0e-3;
  const double loLimitVoltagePos = 58.0;
  const double hiLimitVoltagePos = 62.0;
  const double loLimitVoltageNeg = -62.0;
  const double hiLimitVoltageNeg = -58.0;
  const double loLimitCalc = -1.0e-9;
  const double hiLimitCalc = 1.0e-9;
  char commentZero[] = "Measure Current 0V";
  char commentPos[] = "Measure Current +60V";
  char commentNeg[] = "Measure Current -60V";
  char commentZeroVoltage[] = "Measure Voltage 0V";
  char commentPosVoltage[] = "Measure Voltage +60V";
  char commentNegVoltage[] = "Measure Voltage -60V";
  char commentPosCalc[] = "Leakage Current per Volt +60V";
  char commentNegCalc[] = "Leakage Current per Volt -60V";
  double meas_CurrentZero = 0.0;
  double meas_CurrentPos = 0.0;
  double meas_CurrentNeg = 0.0;
  double meas_VoltageZero = 0.0;
  double meas_VoltagePos = 0.0;
  double meas_VoltageNeg = 0.0;
  CSCVIS16Timing  slewRate = Slow;
  CSCVIS16Timing  settlingTime = Slow;
  unsigned int testId = 0;
  char commentPath[10];
  int prev_ch = 16;

  utl_IPinML iPins = DiagSupportLib::GetTaskConfiguredPins();
  PinML filteredPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

  PhxUtils::PhxWriteReg(INST_CSR, slot(), 1, 0x03); // interlock override bit, enable 60V

#if (MEASURE_CURRENT_LEAKAGE_ALL_PATHS) // Do not have to run test for all paths. Since Smart Matrix relays are open,
// all the output should be same. Enable for debug purposes. 
  for (utl_IPinMLIter pIter = iPins.Begin(); !pIter.End(); pIter++) { // Iterate through each selected iPin
    int chanId((*pIter).GetTesterBusResourceItem().getInstrRelativeId()); // returns ResourceID
    unsigned int type = (chanId/16); // 0 = A; 1 = B; 2 = C; 3 = D; 4 = HG/Alt;
    channel =  (*pIter).GetBoardChannel(); 
    setChannel(channel);
    addr = OgtSelftestReg + 0x180000 + (channel) * 0x8000; // Sets the address for the instrument relays

    if (type != 4) {
      switch(type) {
        case 0:
          strcpy(commentPath, "A Path ");
          break;
        case 1:
          strcpy(commentPath, "B Path ");
          break;
        case 2:
          strcpy(commentPath, "C Path ");
          break;
        case 3:
          strcpy(commentPath, "D Path ");
          break;
        default:
          strcpy(commentPath, "Bad Path ");
          break;
      }
      inst()->writeReg(slot(), addr, relayMeasCurrent, 10.0e-6); // close all relays: HF, HS, LS, Guard
    } else {
      strcpy(commentPath, "Alt Path ");
      inst()->writeReg(slot(), addr, relayAltPath, 10.0e-6); // close relays when testing Alt path: HF, HS, LS
    }

    inst()->setIClamp(sig(channel), measCurrentRange, measCurrent, (-1.0) * measCurrent);
    inst()->linkFS(sig(channel));
    inst()->setSlewRate(sig(channel), slewRate);
    inst()->setSettlingTime(sig(channel), settlingTime);
    inst()->setVForce(sig(channel), vForceMeasCurrentZero, 0);
    inst()->connect(sig(channel));
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
    inst()->setVIGates(sig(channel), On, On);

    inst()->setMeasMode(sig(channel), Current);
    inst()->setMeasFilter(sig(channel), 5000.0); // 5000
    inst()->setDelay(sig(channel), 0.0); // 1.0e-3
    inst()->setSampleFrequency(sig(channel), 100000);
    inst()->setExtMeasTrigger(sig(channel), T_Soft);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 0.5);
    
    inst()->setVForce(sig(channel), vForceMeasCurrentZero, vForceMeasCurrentZero);
    inst()->setMultiple(sig(channel), 1000);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

    testId = 10;
    ostringstream commentZeroStream;
    commentZeroStream << commentPath << commentZero;
    if (isSim()) {
      meas_CurrentZero = 0.0;
    } else {
      meas_CurrentZero = triggerAndMeasure(sig(channel), 0.0, 1.0e-3); // Measure current
    }
    displayDcDataAbslimit(channel, commentZeroStream.str(), U_nA, meas_CurrentZero, loLimitCurrentZero, hiLimitCurrentZero, testId); // BREAK
    testId = 20;
    ostringstream commentZeroVoltageStream;
    commentZeroVoltageStream << commentPath << commentZeroVoltage;
    inst()->setMeasMode(sig(channel), Voltage);
    if (isSim()) {
      meas_VoltageZero = 0.0;
    } else {
      meas_VoltageZero = triggerAndMeasure(sig(channel), 0.0, 1.0e-3); // Measure voltage
    }
    displayDcDataAbslimit(channel, commentZeroVoltageStream.str(), U_V, meas_VoltageZero, loLimitVoltageZero, hiLimitVoltageZero, testId); // BREAK
    inst()->setMeasMode(sig(channel), Current);

    testId = 110;
    ostringstream commentPosStream;
    commentPosStream << commentPath << commentPos;
    inst()->setIClamp(sig(channel), measCurrent30mA, measCurrent30mA, (-1.0) * measCurrent30mA);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 0.5);
    inst()->setVForce(sig(channel), vForceMeasCurrentPosRange, vForceMeasCurrentPos);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
    inst()->setIClamp(sig(channel), measCurrentRange, measCurrent, (-1.0) * measCurrent);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
    if (isSim()) {
      meas_CurrentPos = 0.0;
    } else {
      meas_CurrentPos = triggerAndMeasure(sig(channel), 0.0, 1.0e-3); // Measure current
    }
    displayDcDataAbslimit(channel, commentPosStream.str(), U_nA, meas_CurrentPos, loLimitCurrentPos, hiLimitCurrentPos, testId); // BREAK
    testId = 120;
    ostringstream commentPosVoltageStream;
    commentPosVoltageStream << commentPath << commentPosVoltage;
    inst()->setMeasMode(sig(channel), Voltage);
    if (isSim()) {
      meas_VoltagePos = 60.0;
    } else {
      meas_VoltagePos = triggerAndMeasure(sig(channel), 0.0, 1.0e-3); // Measure voltage
    }
    displayDcDataAbslimit(channel, commentPosVoltageStream.str(), U_V, meas_VoltagePos, loLimitVoltagePos, hiLimitVoltagePos, testId); // BREAK
    inst()->setMeasMode(sig(channel), Current);

    testId = 210;
    ostringstream commentNegStream;
    commentNegStream << commentPath << commentNeg;
    inst()->setIClamp(sig(channel), measCurrent30mA, measCurrent30mA, (-1.0) * measCurrent30mA);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 0.5);
    inst()->setVForce(sig(channel), vForceMeasCurrentNegRange, vForceMeasCurrentNeg);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 20);
    inst()->setIClamp(sig(channel), measCurrentRange, measCurrent, (-1.0) * measCurrent);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
    if (isSim()) {
      meas_CurrentNeg = 0.0;
    } else {
      meas_CurrentNeg = triggerAndMeasure(sig(channel), 0.0, 1.0e-3); // Measure current
    }
    displayDcDataAbslimit(channel, commentNegStream.str(), U_nA, meas_CurrentNeg, loLimitCurrentNeg, hiLimitCurrentNeg, testId); // BREAK
    testId = 220;
    ostringstream commentNegVoltageStream;
    commentNegVoltageStream << commentPath << commentNegVoltage;
    inst()->setMeasMode(sig(channel), Voltage);
    if (isSim()) {
      meas_VoltageNeg = -60.0;
    } else {
      meas_VoltageNeg = triggerAndMeasure(sig(channel), 0.0, 1.0e-3); // Measure voltage
    }
    displayDcDataAbslimit(channel, commentNegVoltageStream.str(), U_V, meas_VoltageNeg, loLimitVoltageNeg, hiLimitVoltageNeg, testId); // BREAK
    inst()->setMeasMode(sig(channel), Current);

    testId = 310;
    ostringstream commentPosCalcStream;
    commentPosCalcStream << commentPath << commentPosCalc;
    inst()->setIClamp(sig(channel), measCurrent30mA, measCurrent30mA, (-1.0) * measCurrent30mA);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 0.5);
    inst()->setVForce(sig(channel), vForceMeasCurrentNegRange, 0);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
    if (isSim()) {
      currentLeakagePos = 0.0;
    } else {
      currentLeakagePos = ((meas_CurrentPos - meas_CurrentZero)/meas_VoltagePos); // [MI(+60V) - MI(0V)]/MV(+60V)
    }
    displayDcDataAbslimit(channel, commentPosCalcStream.str(), U_nA, currentLeakagePos, loLimitCalc, hiLimitCalc, testId); // BREAK
    testId = 320;
    ostringstream commentNegCalcStream;
    commentNegCalcStream << commentPath << commentNegCalc;
    if (isSim()) {
      currentLeakageNeg = 0.0;
    } else {
      currentLeakageNeg = ((meas_CurrentNeg - meas_CurrentZero)/meas_VoltageNeg); // [MI(-60V) - MI(0V)]/MV(-60V)
    }
    displayDcDataAbslimit(channel, commentNegCalcStream.str(), U_nA, currentLeakageNeg, loLimitCalc, hiLimitCalc, testId); // BREAK

    inst()->setVIGates(sig(channel), Off, Off);
    inst()->gateOff(sig(channel));
    inst()->disconnect(sig(channel));
    inst()->unlinkFS(sig(channel));
    inst()->writeReg(slot(), addr, relayOpen, 10.0e-6); // opens all relays K1-K6
  }
#else
  for (utl_IPinMLIter pIter = iPins.Begin(); !pIter.End(); pIter++) { // Iterate through each selected iPin
    channel =  (*pIter).GetBoardChannel(); 
    if(prev_ch != channel) {
      setChannel(channel);
      addr = OgtSelftestReg + 0x180000 + (channel) * 0x8000; // Sets the address for the instrument relays

      inst()->writeReg(slot(), addr, relayMeasCurrent, 10.0e-6); // close all relays: HF, HS, LS, Guard

      inst()->setIClamp(sig(channel), measCurrentRange, measCurrent, (-1.0) * measCurrent);
      inst()->linkFS(sig(channel));
      inst()->setSlewRate(sig(channel), slewRate);
      inst()->setSettlingTime(sig(channel), settlingTime);
      inst()->setVForce(sig(channel), vForceMeasCurrentZero, 0);
      inst()->connect(sig(channel));
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
      inst()->setVIGates(sig(channel), On, On);

      inst()->setMeasMode(sig(channel), Current);
      inst()->setMeasFilter(sig(channel), 5000.0); // 5000
      inst()->setDelay(sig(channel), 0.0); // 1.0e-3
      inst()->setSampleFrequency(sig(channel), 100000);
      inst()->setExtMeasTrigger(sig(channel), T_Soft);
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 0.5);
      
      inst()->setVForce(sig(channel), vForceMeasCurrentZero, vForceMeasCurrentZero);
      inst()->setMultiple(sig(channel), 1000);
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

      testId = 10;
      if (isSim()) {
        meas_CurrentZero = 0.0;
      } else {
        meas_CurrentZero = triggerAndMeasure(sig(channel), 0.0, 1.0e-3); // Measure current
      }
      displayDcDataAbslimit(channel, commentZero, U_nA, meas_CurrentZero, loLimitCurrentZero, hiLimitCurrentZero, testId); // BREAK
      testId = 20;
      inst()->setMeasMode(sig(channel), Voltage);
      if (isSim()) {
        meas_VoltageZero = 0.0;
      } else {
        meas_VoltageZero = triggerAndMeasure(sig(channel), 0.0, 1.0e-3); // Measure voltage
      }
      displayDcDataAbslimit(channel, commentZeroVoltage, U_V, meas_VoltageZero, loLimitVoltageZero, hiLimitVoltageZero, testId); // BREAK
      inst()->setMeasMode(sig(channel), Current);

      testId = 110;
      inst()->setIClamp(sig(channel), measCurrent30mA, measCurrent30mA, (-1.0) * measCurrent30mA);
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 0.5);
      inst()->setVForce(sig(channel), vForceMeasCurrentPosRange, vForceMeasCurrentPos);
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
      inst()->setIClamp(sig(channel), measCurrentRange, measCurrent, (-1.0) * measCurrent);
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
      if (isSim()) {
        meas_CurrentPos = 0.0;
      } else {
        meas_CurrentPos = triggerAndMeasure(sig(channel), 0.0, 1.0e-3); // Measure current
      }
      displayDcDataAbslimit(channel, commentPos, U_nA, meas_CurrentPos, loLimitCurrentPos, hiLimitCurrentPos, testId); // BREAK
      testId = 120;
      inst()->setMeasMode(sig(channel), Voltage);
      if (isSim()) {
        meas_VoltagePos = 60.0;
      } else {
        meas_VoltagePos = triggerAndMeasure(sig(channel), 0.0, 1.0e-3); // Measure voltage
      }
      displayDcDataAbslimit(channel, commentPosVoltage, U_V, meas_VoltagePos, loLimitVoltagePos, hiLimitVoltagePos, testId); // BREAK
      inst()->setMeasMode(sig(channel), Current);

      testId = 210;
      inst()->setIClamp(sig(channel), measCurrent30mA, measCurrent30mA, (-1.0) * measCurrent30mA);
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 0.5);
      inst()->setVForce(sig(channel), vForceMeasCurrentNegRange, vForceMeasCurrentNeg);
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 20);
      inst()->setIClamp(sig(channel), measCurrentRange, measCurrent, (-1.0) * measCurrent);
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
      if (isSim()) {
        meas_CurrentNeg = 0.0;
      } else {
        meas_CurrentNeg = triggerAndMeasure(sig(channel), 0.0, 1.0e-3); // Measure current
      }
      displayDcDataAbslimit(channel, commentNeg, U_nA, meas_CurrentNeg, loLimitCurrentNeg, hiLimitCurrentNeg, testId); // BREAK
      testId = 220;
      inst()->setMeasMode(sig(channel), Voltage);
      if (isSim()) {
        meas_VoltageNeg = -60.0;
      } else {
        meas_VoltageNeg = triggerAndMeasure(sig(channel), 0.0, 1.0e-3); // Measure voltage
      }
      displayDcDataAbslimit(channel, commentNegVoltage, U_V, meas_VoltageNeg, loLimitVoltageNeg, hiLimitVoltageNeg, testId); // BREAK
      inst()->setMeasMode(sig(channel), Current);

      testId = 310;
      inst()->setIClamp(sig(channel), measCurrent30mA, measCurrent30mA, (-1.0) * measCurrent30mA);
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 0.5);
      inst()->setVForce(sig(channel), vForceMeasCurrentNegRange, 0);
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
      if (isSim()) {
        currentLeakagePos = 0.0;
      } else {
        currentLeakagePos = ((meas_CurrentPos - meas_CurrentZero)/meas_VoltagePos); // [MI(+60V) - MI(0V)]/MV(+60V)
      }
      displayDcDataAbslimit(channel, commentPosCalc, U_nA, currentLeakagePos, loLimitCalc, hiLimitCalc, testId); // BREAK
      testId = 320;
      if (isSim()) {
        currentLeakageNeg = 0.0;
      } else {
        currentLeakageNeg = ((meas_CurrentNeg - meas_CurrentZero)/meas_VoltageNeg); // [MI(-60V) - MI(0V)]/MV(-60V)
      }
      displayDcDataAbslimit(channel, commentNegCalc, U_nA, currentLeakageNeg, loLimitCalc, hiLimitCalc, testId); // BREAK

      inst()->setVIGates(sig(channel), Off, Off);
      inst()->gateOff(sig(channel));
      inst()->disconnect(sig(channel));
      inst()->unlinkFS(sig(channel));
      inst()->writeReg(slot(), addr, relayOpen, 10.0e-6); // opens all relays K1-K6
      prev_ch = channel;
    }
  }
#endif
  setChannel(selectedChannels());
  PhxUtils::PhxWriteReg(INST_CSR, slot(), 1, 0x02); // interlock override bit, disable 60V

  return result();
} // end Vi1xMeasureCurrentLeakage

