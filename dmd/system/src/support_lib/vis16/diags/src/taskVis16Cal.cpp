#include <iostream>
#include <string>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include "DcvDlogControl.h"
#include "CSCTHConfigMap.h"

#include "taskVis16Cal.h"
#include <cmath>

#include "PhxUtils.h"
#include "DcvPmu.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "dev/PinSupport.h"
#include "system/include/hpmeter/CSCHP34401AMeter.h"


// Note that this code is shared for VIS16 and VI1

using namespace csc;
using namespace vis16;
using namespace std;
using namespace CSC::DMD;
using namespace LTXC;

#define CR240983_FIX_ENABLE     1

#define	TOOL_DMM_ENABLE		0

#define DEBUG_CAL_OUTPUT   0

const csc::UINT32 ALL_VIS16_CH = 0x000fffff;

// CR 240943
#define CLEAR(x)  { \
      for(int _i_ = 0;_i_ < (x);++_i_) \
      {\
         inst()->writeCalReg(slot(), ch, reg, 0);\
         reg+=4;\
      }\
   }

void Vis16ResetEeprom::registerTask()
{
	// Register("CAL EEPROM Reset", keTSKTYPE_CALIBRATION, "20", "001", 
    //                        "CAL EEPROM Reset.");
	// DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
} 

void Vis16ResetEeprom::initTestName()
{
    setTestName("CAL EEPROM Reset");
}

bool Vis16ResetEeprom::test()
{
    inst()->resetCalValues(slot(), ALL_VIS16_CH);
    inst()->loadCalValues(slot(), ALL_VIS16_CH);
    for(int ch=0;ch < 16;++ch) {
        csc::UINT32 reg = ForceOffset[0];
       CLEAR(4);
        reg = ForceGain[0];
        CLEAR(4);
        reg = ClampPOffset[0];
        CLEAR(6);
        reg = ClampPGain[0];
        CLEAR(6);
        reg = ClampNOffset[0];
        CLEAR(6);
        reg = ClampNGain[0];
        CLEAR(6);
        reg = UMeasOffset[0];
        CLEAR(4);
        reg = UMeasGain[0];
        CLEAR(4);
        reg = IMeasOffset[0];
        CLEAR(6);
        reg = IMeasGain[0];
        CLEAR(6);
        reg = CompV1Offset[0];
        CLEAR(4);
        reg = CompV1Gain[0];
        CLEAR(4);
        reg = CompV2Offset[0];
        CLEAR(4);
        reg = CompV2Gain[0];
        CLEAR(4);
        reg = CompI1Offset[0];
        CLEAR(6);
        reg = CompI1Gain[0];
        CLEAR(6);
        reg = CompI2Offset[0];
        CLEAR(6);
        reg = CompI2Gain[0];
        CLEAR(6);
        reg = VDiffOffset[0];
        CLEAR(4);
        reg = VDiffGain[0];
        CLEAR(4);
        inst()->writeCalReg(slot(), ch, VoltageCMRR, 0x40);
        inst()->writeCalReg(slot(), ch, CurrentCMRR, 0xc0);
    }
   
    inst()->setResistorCalValue(slot(),CalR1, 10.0);
    inst()->setResistorCalValue(slot(),CalR2, 100.0);
    inst()->setResistorCalValue(slot(),CalR3, 1000.0);
    inst()->setResistorCalValue(slot(),CalR4, 10000.0);
    inst()->setResistorCalValue(slot(),CalR6, 1e6);
    inst()->setResistorCalValue(slot(),CalR7, 10e6);
   
    inst()->storeCalValues(slot(), ALL_VIS16_CH);
    // SPR 154732: verify EEPROM checksum every time cal data is saved.  The
    // history on this board shows that the EEPROM interface has never been
    // completely robust.
    if (! inst()->verifyCalChecksum(slot(), ALL_VIS16_CH)) {
      m_dLog->DLogFailMessage( slot(), 0, 0,
                               "Reset EEPROM", "Checksum verify failure" );
      cout << "Re-try saving cal data to EEPROM." << endl;
      PhxUtils::DmdBus_waitSecDly(slot(),0.1);
      inst()->storeCalValues(slot(), ALL_VIS16_CH);
    }

	checkAndDispInt(0,0,0,"Cal reset", 0 ); // datalog a pass for this test

    return true;
}
// CR 240943

void Vis16CalTestVersionRegister::initTestName()
{
    setTestName("Cal Test Version Register");
}

void Vis16CalTestVersionRegister::registerTask()
{
    // First register the task in Diag.Controller's task repository
    
    // Parameters used:
    // 1) "XXX" is the human readable task name (replace it with a proper name)
    // 2) the task type, either keTSKTYPE_CALIBRATION, 
    // keTSKTYPE_DIAGNOSTICS or keTSKTYPE_VERIFICATION. Do not use other values for 1st version.
    // 3) "11111" stands for task serial number
    // 4) "012" stands for task revision number
    // 5) The last parameter is a short description of the task
    ////Register("Cal Test Version Register", keTSKTYPE_CALIBRATION, "10", "001", 
    ////                        "Test Version Registers of a VIS16 board.");

    // Then declare target instrument type (in this example - "DPIN96").
    // For this version use single call. Multiple targets are not supported yet.
    ////DeclareTargetType(csc::keInstrumentType_VIS16);
    ////DisableFlowControl();

    // Attention! Not implemented in current version
//    // Declare dependencies from other tasks
//    DeclareDependency("Task 1");
//    DeclareDependency("Task 2");
//    DeclareDependency("Task 3");
}

bool Vis16CalTestVersionRegister::test()
{
const  signed int	selftestVersion =  10;		// version of selftest;  > 1000 if internal
    const int selftestTestId = 1000;

    struct  versions_t   { int testId; const csc::UINT32 registerAdr;
				int		LL;
				int		UL;
				const char*			   helptext;
		};
				     
	const  versions_t   versions[]  =   {  	
								{ 	2000, 0x000030,   0,	16,     "Board Version"},
								{ 	3000, 0x000030,   0,	16,     "Board Revision"},
								{ 	4000, 0x000034,   0,	0xFF,   "FPGA Revision PCI_IF" },
								{ 	5000, 0x000034,   0,	0xFF,   "FPGA Version PCI_IF" },
								{ 	6000, 0x0000EC,   0,	0xFFFF, "FPGA Build PCI_IF" },
								{ 	7000, 0x178034,   0,	0xFF,   "FPGA Revision Levelshift" },
								{ 	8000, 0x178034,   0,	0xFF,   "FPGA Version Levelshift" },
								{ 	9000, 0x1780EC,   0,	0xFFFF, "FPGA Build Levelshift" },
								{ 	10000, 0x180034,  0,	0xFF,   "FPGA Revision Channel " },
								{ 	11000, 0x180034,  0,	0xFF,   "FPGA Version Channel" },
								{ 	12000, 0x1800EC,  0,	0xFFFF, "FPGA Build Channel" },
								{ 	13000, 0x000034,  0,	0x7FFF, "FPGA svn Version PCI_IF" },
								{ 	14000, 0x178034,  0,	0x7FFF, "FPGA svn Version Levelshift" },
								{ 	15000, 0x180034,  0,	0x7FFF, "FPGA svn Version Channel" },
							};
							
	csc::UINT32	yearSvnCommit;
	csc::UINT32 dateSvnCommit;
	csc::UINT32	timeSvnCommit;
	csc::UINT32	yearLastBuild;
	csc::UINT32 dateLastBuild;
	csc::UINT32	timeLastBuild;

	int yearSvnCommit_int;
	int dateSvnCommit_int;
	int timeSvnCommit_int;
	int yearLastBuild_int;
	int dateLastBuild_int;
	int timeLastBuild_int;
	char			comment[256];
								
// coding of fpga versions	     
//  0: rev/version
//  1: build (=register 0xec)
//  2: bit 15='1'->local modified version, bits 14:0->svn repo version number
// 	3: year of last svn commit (0x2005 means year 2005)
// 	4: date of last svn commit (format mmdd: 0x0419 means 04/19)
//	5: time of last svn commit (format hhmm: 0x0947 means 9:47)
//	6: year of last build (0x2005 means year 2005)
//	7: date of last build (format mmdd: 0x0419 means 04/19)
//	8: time of last build (format hhmm: 0x0947 means 9:47)

  int adr = 0;
  UINT32 readData = 0;
   
//   newMsg();
//   msg() <<  ctime(time()) << "  "  << cdate(date())  << endl;
//   log(msg(), LOG_PASS);
 										// display software version of selftest
										// must edit in this textfile
  checkAndDispInt(selftestVersion, 0, 0xFFFF,  "Calibration Version", selftestTestId);
  
  adr = 0; 									 // read Board Version
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  checkAndDispInt(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext,  versions[adr].testId);
  
  adr = 1;  									// read Board Revision
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  checkAndDispInt(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext,  versions[adr].testId);

  adr = 2; 									 // read FPGA Revision  PCI IF
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  checkAndDispInt(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext,  versions[adr].testId);
  
  adr = 3;  									// read FPGA Version
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  checkAndDispInt(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext,  versions[adr].testId);

  adr = 4;  									// read FPGA Build
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFFFF );		// revision  bit 0..7
  checkAndDispInt(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext,  versions[adr].testId);

  adr = 5; 									 // read FPGA Revision   Levelshift
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  checkAndDispInt(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext,  versions[adr].testId);
  
  adr = 6;  									// read FPGA Version
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  checkAndDispInt(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext,  versions[adr].testId);

  adr = 7;  									// read FPGA Build
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFFFF );		// revision  bit 0..7
  checkAndDispInt(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext,  versions[adr].testId);

  adr = 8; 									 // read FPGA Revision   Channel
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  checkAndDispInt(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext,  versions[adr].testId);
  
  adr = 9;  									// read FPGA Version
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  checkAndDispInt(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext,  versions[adr].testId);

  adr = 10;  									// read FPGA Build
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFFFF );		// revision  bit 0..7
  checkAndDispInt(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext,  versions[adr].testId);

 newMsg();  
 for ( adr = 11; adr < 14 ; adr++ )					// read Fpga Version and buld dates
	 {
         inst()-> writeReg(slot(),  versions[adr].registerAdr, 2,  0);	
	 inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
	  checkAndDispInt(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext,  versions[adr].testId);
	 	 
         inst()-> writeReg(slot(),  versions[adr].registerAdr, 3,  0);	
	 inst()-> readReg(slot(),  versions[adr].registerAdr, yearSvnCommit,  0);
	 
         inst()-> writeReg(slot(),  versions[adr].registerAdr, 4,  0);	
	 inst()-> readReg(slot(),  versions[adr].registerAdr, dateSvnCommit,  0);
	 
         inst()-> writeReg(slot(),  versions[adr].registerAdr, 5,  0);	
	 inst()-> readReg(slot(),  versions[adr].registerAdr, timeSvnCommit,  0);
	 
         inst()-> writeReg(slot(),  versions[adr].registerAdr, 6,  0);	
	 inst()-> readReg(slot(),  versions[adr].registerAdr, yearLastBuild,  0);
	 
         inst()-> writeReg(slot(),  versions[adr].registerAdr, 7,  0);	
	 inst()-> readReg(slot(),  versions[adr].registerAdr, dateLastBuild,  0);
	 
         inst()-> writeReg(slot(),  versions[adr].registerAdr, 8,  0);	
	 inst()-> readReg(slot(),  versions[adr].registerAdr, timeLastBuild,  0);
	 
         inst()-> writeReg(slot(),  versions[adr].registerAdr, 0,  0);	

		 // type casting to int
	dateSvnCommit_int = dateSvnCommit;
	yearSvnCommit_int = yearSvnCommit;
	timeSvnCommit_int= timeSvnCommit;

	sprintf(comment, "%s: svn commit date: 0x%4x  0x%4x time 0x%4x ",versions[adr].helptext, dateSvnCommit_int , yearSvnCommit_int, timeSvnCommit_int);
	
	checkAndDispInt(0,0,0,comment, versions[adr].testId+40 );
	
	// type casting to int
	dateLastBuild_int = dateLastBuild;
	yearLastBuild_int = yearLastBuild;
	timeLastBuild_int = timeLastBuild;

	sprintf(comment, "%s: last Build date: 0x%4x  0x%4x time 0x%4x ", versions[adr].helptext, dateLastBuild_int ,yearLastBuild_int, timeLastBuild_int);
	checkAndDispInt(0,0,0,comment, versions[adr].testId+50 );

	}

   return result();  // for warning only...

}	// TestVersionRegister::test()


void Vis16VRangeCalibration::initTestName()
{
    setTestName("Voltage Range Calibration");
}

void Vis16VRangeCalibration::registerTask()
{
    //Register("Voltage Range Calibration", keTSKTYPE_CALIBRATION, "20", "001", 
    //                        "Voltage Range Calibration.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
} 

bool Vis16VRangeCalibration::test()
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
		{1000, V2,    2.0, 	0.0,	12e-3,	StLoadNone,	ForceOffset[CalRange2V],    1.5,  	0.03,	"VR=2V Offset Calibration",
										UMeasOffset[CalRange2V],    1.5,  	0.03,	"VR=2V UMeas Offset Calibration" 	},
		{2000, V2,    2.0, 	2.0,	12e-3,	StLoadNone,	ForceGain[CalRange2V],       1.5,	 0.03,	   "VR=2V Gain Calibration",
										UMeasGain[CalRange2V],       1.5,	 0.03,	   "VR=2V UMeas Gain Calibration"},
		{3000, V6,    6.0, 	0.0,	12e-3,	StLoadNone,	ForceOffset[CalRange6V],       1.5,	 0.03,	   "VR=6V Offset Calibration",
										UMeasOffset[CalRange6V],       1.5,	 0.03,	   "VR=6V UMeas Offset Calibration" },
		{4000, V6,    6.0, 	6.0,	12e-3,	StLoadNone,	ForceGain[CalRange6V],         1.5 ,	 0.03,	   "VR=6V Gain Calibration",
										UMeasGain[CalRange6V],         1.5 ,	  0.03,	   "VR=6V UMeas Gain Calibration" },
		{5000, V20,   20.0,	0.0,	24e-3,	StLoadNone,	ForceOffset[CalRange20V],    1.5,   0.03,	"VR=20V Offset Calibration",
										UMeasOffset[CalRange20V],    1.5,  	0.03,	"VR=20V UMeas Offset Calibration" },
		{6000, V20,   20.0,	20.0,	24e-3,	StLoadNone,	ForceGain[CalRange20V],     1.5,  	0.03,	   "VR=20V Gain Calibration",
										UMeasGain[CalRange20V],     1.5,  	0.03,	   "VR=20V UMeas Gain Calibration"  },
		{7000, V60,   60.0,	0.0,	24e-3,	StLoadNone,	ForceOffset[CalRange60V],    1.5,  	0.03,	"VR=60V Offset Calibration",
										UMeasOffset[CalRange60V],    1.5,  	0.03,	"VR=60V UMeas Offset Calibration" },
		{8000, V60,   60.0, 60.0,	24e-3,	StLoadNone,	ForceGain[CalRange60V],     1.5,  	0.03,	   "VR=60V Gain Calibration",
										UMeasGain[CalRange60V],     1.5,  	0.03,	   "VR=60V UMeas Gain Calibration" },
						};
						
    // force setups
    // bool	 	  withCalibration = true;  	// set false for calibration check only   !!!!!

    double 		iRange = 0.030;
    double 		pClamp = 0.025;
    double		nClamp = -0.025;
    CSCVIS16Timing  slewRate = Fast;
    CSCVIS16Timing  settlingTime = Fast;
    int       ch = 0;
    int       prev_ch = 16;

    // measure setups 
    double	measFilter	= 5000;		
    //signed int		sampleCount  = 1000;
    double		sampleFreq  = 100000;		// in kHz
    //   	double	maxErrorFS = 0.005;	//  = x *0.5 / 100       max FSR error for limit calculation
    //double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation

    double waitDMMReady = 0;
    //signed int		testNr	= 5;		// number of  measurements per voltage

    int	rng=0 , row=0;
    double rangeLSB=0.0,  rangeFS=0.0,  voltage=0.0, measRangeFS=0.0;
    double measDMMOffset=0.0,  measDMMNFS=0.0,  measDMMPFS=0.0;
    double measOffset=0.0,  measNFS=0.0,  measPFS=0.0;
    double errorOffset=0.0,  errorGain=0.0,  errorGain1=0.0,  errorMeasOffset=0.0, errorMeasGain=0.0,  errorMeasGain1=0.0;
    UINT32  data=0;
    int tc=0, to=0; // for datalogger testId

SERIAL_CHANNEL_LOOP_BEGIN

if(prev_ch != ch) // Iterate through each selected iPin
{
   setChannel(ch);

   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(slot(), ALL_VIS16_CH);
   inst()->loadCalValues(slot(), ALL_VIS16_CH);
   //m_dLog->DLogTestMessage( 1, "Calibration values after reset and load:" );   
   //printCalValues();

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
	
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   	inst()->setChannelToCalBus(slot(), channel(), On, On,  On, On, true);
   	PhxUtils::DmdBus_waitSecDly(slot(),0.001);
	
 	for ( rng = 0; rng < 4 ; rng++ )			// test 4 ranges
	{
	   row = rng*2;		// row in table for offset
	   tc = 0;// Sub test count
	   to = 25;// Sub test count offset
	   
   	   // inst()->setCalibrationLoads(slot(),setup[row].load );      // select load
		
	   rangeLSB = inst()->getVRangeLSB(setup[row].vRng);
	   rangeFS = inst()->getVRangeValue(setup[row].vRng);		// full scale of range 
	   measRangeFS = rangeFS  * (1.0 * ((2.5*11.5)/(4.0 * 7.1)) );

	  if (!noStoreCal())
	  {	   
					// ----------------- clear offset/ gain calibration register of this range before recalibration
	   inst()->writeCalReg(slot(), channel(), setup[row].calRegister, 0);
	   inst()->writeCalReg(slot(), channel(), setup[row+1].calRegister, 0);
	   inst()->writeCalReg(slot(), channel(), setup[row].measCalRegister, 0);
	   inst()->writeCalReg(slot(), channel(), setup[row+1].measCalRegister, 0);

					//  ----------------   calibrate force gain of one range  ---------------------- 
	   voltage = setup[row+1].voltage;

	   inst()->setVForce(sig(), setup[row].vRange, 0.0);
	   setDMMVoltMode(voltage, 0, 1, waitDMMReady);

	   inst()->setVForce(sig(), setup[row+1].vRange, voltage);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[row].delayTime);
	   breakpoint(string("Uncal +FS") + setup[row+1].helptext, 5);
	   measDMMPFS = vis16measDMM(waitDMMReady);					
	   checkAndDispCalError("",measDMMPFS, U_V, 0,  
							 setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
							 setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].limitBefore/100) , 
							"Uncal +FS Voltage", setup[row+1].helptext, setup[row+1].testId + (tc+=2)*to);
	   checkAndDispCalError("",setup[row+1].voltage-measDMMPFS, U_V, 2*setup[row+1].vRange,  
							-(2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
							(2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
							"Uncal +FS Error", setup[row+1].helptext, setup[row+1].testId + (tc+=2)*to);
	   inst()->setVForce(sig(), setup[row+1].vRange, (-1)*voltage);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[row].delayTime);
	   breakpoint(string("Uncal -FS") + setup[row+1].helptext, 5);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   checkAndDispCalError("",measDMMNFS, U_V, 0,  
							-setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
							-setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
							"Uncal -FS Voltage", setup[row+1].helptext, setup[row+1].testId + (tc+=2)*to);
	   checkAndDispCalError("",-setup[row+1].voltage-measDMMNFS, U_V, 2*setup[row+1].vRange, 
							-(2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
							(2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
							"Uncal -FS Error", setup[row+1].helptext, setup[row+1].testId + (tc+=2)*to);
	   
	   errorGain =  (measDMMPFS-measDMMNFS) / (2*voltage);     // gain 
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    errorGain: %f",slot(),channel(),errorGain); // added output
#endif

	   errorGain1 = (1.0-errorGain) * 65536;
	   data = convert2twoComp_12bit(errorGain1);
	   	   										// write gain Data in FPGA   
	   inst()->writeCalReg(slot(), channel(), setup[row+1].calRegister, data);

					//  ----------------   calibrate force offset of one range  ---------------------- 
	   voltage = setup[row].voltage;

	   inst()->setVForce(sig(), setup[row].vRange, 0.0);
	   setDMMVoltMode((setup[row+1].vRange*setup[row].limitBefore/100) , 0, 1, waitDMMReady);  	 	// max expected offset

	   inst()->setVForce(sig(), setup[row].vRange, voltage);        // +FS of customer range
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[row].delayTime);

	   breakpoint(string("Uncal Offset") + setup[row].helptext, 5);
	   measDMMOffset = vis16measDMM(waitDMMReady);
	   errorOffset  =  -1*(voltage - measDMMOffset) /  rangeFS * 32768;
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    errorOffset: %f",slot(),channel(),(voltage - measDMMOffset)); // added output
#endif
	   checkAndDispCalError("",measDMMOffset, U_V, 0,  
							setup[row].voltage - (2*setup[row].vRange*setup[row].limitBefore/100), 
							setup[row].voltage + (2*setup[row].vRange*setup[row].limitBefore/100), 
							"Uncal Offset Voltage", setup[row].helptext, setup[row].testId + (tc+=2)*to);

	   checkAndDispCalError("",setup[row].voltage-measDMMOffset, U_V, 2*setup[row].vRange, 
							-(2*setup[row].vRange*setup[row].limitBefore/100), 
							(2*setup[row].vRange*setup[row].limitBefore/100), 
							"Uncal Offset Error", setup[row].helptext, setup[row].testId + (tc+=2)*to);
	   data = convert2twoComp_15bit(errorOffset);	   
	   										// write offset Data in FPGA  
	   inst()->writeCalReg(slot(), channel(), setup[row].calRegister, data);

								// error,   unit,  fsr,   lowLim,  upLim,  text

					// -------------  set voltage with calibration data and calibrate V-Measranges

					// calibrate gain of ADC
	   voltage = setup[row+1].voltage;
		        
	   inst()->setVForce(sig(), setup[row].vRange, 0.0);
	   setDMMVoltMode(voltage, 0, 1, waitDMMReady);
	   
	   inst()->setVForce(sig(), setup[row+1].vRange, voltage);		// set positive FS
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[row+1].delayTime);
	   breakpoint(string("Uncal +FS") + setup[row+1].measHelptext, 5);  
	   measDMMPFS = vis16measDMM(waitDMMReady);

	   checkAndDispCalError("",measDMMPFS, U_V, 0,  
							setup[row+1].voltage - (voltage *0.3), 
							setup[row+1].voltage + (voltage *0.3) , 
							"Uncal +FS DMM raw ADC Voltage", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);

	   measPFS = triggerAndMeasure(sig(), 0.0, 0);

	   checkAndDispCalError("",measPFS, U_V, 0,  
							setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].measLimitBefore/100), 
							setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].measLimitBefore/100), 
							"Uncal +FS ADC Voltage", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);

	   checkAndDispCalError("",measDMMPFS-measPFS, U_V, 2*setup[row+1].vRange,  
							-(2*setup[row+1].vRange*setup[row+1].measLimitBefore/100), 
							(2*setup[row+1].vRange*setup[row+1].measLimitBefore/100), 
							"Uncal +FS ADC Error", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);
	   
	   inst()->setVForce(sig(), setup[row+1].vRange, (-1)*voltage);		// set negative FS
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[row+1].delayTime);
	   breakpoint(string("Uncal -FS") + setup[row+1].measHelptext, 5);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   checkAndDispCalError("",measDMMNFS, U_V, 0,  
							-voltage - (voltage*0.3), 
							-voltage +(voltage*0.3) , 
							"Uncal -FS DMM raw ADC Voltage", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);

	   measNFS = triggerAndMeasure(sig(), 0.0, 0);
	   checkAndDispCalError("",measNFS, U_V, 0,  
							-setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].measLimitBefore/100), 
							-setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].measLimitBefore/100), 
							"Uncal -FS ADC Voltage", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);

	   checkAndDispCalError("",measDMMNFS-measNFS, U_V, 2*setup[row+1].vRange, 
							-(2*setup[row+1].vRange*setup[row+1].measLimitBefore/100), 
							(2*setup[row+1].vRange*setup[row+1].measLimitBefore/100), 
							"Uncal -FS ADC Error", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);
	   errorMeasGain =  (measPFS-measNFS) / (measDMMPFS-measDMMNFS);     // gain should be 1
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    errorMeasGain: %f",slot(),channel(),errorMeasGain); // added output
#endif
	   errorMeasGain1 = (1.0-errorMeasGain) * 65536;
	   data = convert2twoComp_12bit(errorMeasGain1);
	   										// write gain Data in FPGA  
	   inst()->writeCalReg(slot(), channel(), setup[row+1].measCalRegister, data);

					// calibrate offset of ADC
					
	   voltage = setup[row].voltage;

	   inst()->setVForce(sig(), setup[row].vRange, 0.0);
	   setDMMVoltMode(voltage, 0, 1, waitDMMReady);
	   inst()->setVForce(sig(), setup[row].vRange, voltage);	
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[row].delayTime);
	   breakpoint(string("Uncal Offset") + setup[row].measHelptext, 5);
	   measDMMOffset = vis16measDMM(waitDMMReady);	
	   // adding this datalog to display the raw value of measDMMOffset. The limits are loose (+/-30%)
	   checkAndDispCalError("",measDMMOffset, U_V, 0, 
							voltage - ((2*setup[row].vRange*setup[row].measLimitBefore/100)*1.3), 
							voltage + ((2*setup[row].vRange*setup[row].measLimitBefore/100)*1.3), 
							"Uncal Offset DMM raw ADC Voltage", setup[row].measHelptext, setup[row].testId + (tc+=2)*to);

	   measOffset = triggerAndMeasure(sig(), 0.0, 0);
	   checkAndDispCalError("",measOffset, U_V, 0, 
							setup[row].voltage - (2*setup[row].vRange*setup[row].measLimitBefore/100), 
							setup[row].voltage + (2*setup[row].vRange*setup[row].measLimitBefore/100), 
							"Uncal Offset ADC Voltage", setup[row].measHelptext, setup[row].testId + (tc+=2)*to);

	   checkAndDispCalError("",measDMMOffset-measOffset, U_V, 2*setup[row].vRange, 
							-(2*setup[row].vRange*setup[row].measLimitBefore/100), 
							(2*setup[row].vRange*setup[row].measLimitBefore/100), 
							"Uncal Offset ADC Error", setup[row].measHelptext, setup[row].testId + (tc+=2)*to);

	   errorMeasOffset  =  -1*(measDMMOffset - measOffset) /  measRangeFS * 32768;
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    errorMeasOffset: %f",slot(),channel(),(measDMMOffset - measOffset)); // added output
#endif
	   data = convert2twoComp_15bit(errorMeasOffset);
	   
	   										// write offset Data in FPGA   
	   inst()->writeCalReg(slot(), channel(), setup[row].measCalRegister, data);   
	  }     //  withCalibration
	  else{
		  inst()->setVForce(sig(), setup[row].vRange, 0.0);
		  setDMMVoltMode(voltage, 0, 1, waitDMMReady);
    }
	  
	  tc = 1;// Sub test count
					// -------------  set voltage with calibration data, recheck calibration

	   voltage = setup[row].voltage;

	   if (noStoreCal()){
		  inst()->setVForce(sig(), setup[row].vRange, 0.0);
		  setDMMVoltMode(voltage, 0, 1, waitDMMReady);
     }
	   
	   inst()->setVForce(sig(), setup[row].vRange, voltage);	
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[row].delayTime);
	   breakpoint(string("Cal Offset") + setup[row].helptext, 5);
	   measDMMOffset = vis16measDMM(waitDMMReady);	
	   checkAndDispCalError("",measDMMOffset, U_V, 0,  
							setup[row].voltage - (2*setup[row].vRange*setup[row].limitAfter/100), 
							setup[row].voltage + (2*setup[row].vRange*setup[row].limitAfter/100), 
							"Cal Offset Voltage", setup[row].helptext, setup[row].testId + (tc+=2)*to);
	   checkAndDispCalError("",setup[row].voltage-measDMMOffset, U_V, 2*setup[row].vRange, 
							-(2*setup[row].vRange*setup[row].limitAfter/100), 
							(2*setup[row].vRange*setup[row].limitAfter/100), 
							"Cal Offset Error", setup[row].helptext, setup[row].testId + (tc+=2)*to);
	   
	   measOffset = triggerAndMeasure(sig(), 0.0, 0);
	   checkAndDispCalError("",measOffset, U_V, 0, 
							setup[row].voltage - (2*setup[row].vRange*setup[row].measLimitAfter/100), 
							setup[row].voltage + (2*setup[row].vRange*setup[row].measLimitAfter/100), 
							"Cal Offset ADC Voltage", setup[row].measHelptext, setup[row].testId + (tc+=2)*to);
	   
	   checkAndDispCalError("",measDMMOffset-measOffset, U_V, 2*setup[row].vRange, 
							-(2*setup[row].vRange*setup[row].measLimitAfter/100), 
							(2*setup[row].vRange*setup[row].measLimitAfter/100), 
							"Cal Offset ADC Error", setup[row].measHelptext, setup[row].testId + (tc+=2)*to);

	   voltage = setup[row+1].voltage;
	   inst()->setVForce(sig(), setup[row].vRange, 0.0);
	   setDMMVoltMode(voltage, 0, 1, waitDMMReady);  	 	// standard precision mode
	   
	   inst()->setVForce(sig(), setup[row+1].vRange, voltage);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[row+1].delayTime);
  	   breakpoint(string("Cal +FS") + setup[row+1].helptext, 5);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   checkAndDispCalError("",measDMMPFS, U_V, 0,  
							setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].limitAfter/100), 
							setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].limitAfter/100), 
							"Cal +FS Voltage", setup[row+1].helptext, setup[row+1].testId + (tc+=2)*to);
	   checkAndDispCalError("",setup[row+1].voltage-measDMMPFS, U_V, 2*setup[row+1].vRange,  
							-(2*setup[row+1].vRange*setup[row+1].limitAfter/100), 
							(2*setup[row+1].vRange*setup[row+1].limitAfter/100), 
							"Cal +FS Error", setup[row+1].helptext, setup[row+1].testId + (tc+=2)*to);
	   
	   measPFS = triggerAndMeasure(sig(), 0.0, 0);
	   // error,   unit,  fsr,   lowLim,  upLim,  text
	   checkAndDispCalError("",measPFS, U_V, 0,  
							setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].measLimitAfter/100), 
							setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].measLimitAfter/100), 
							"Cal +FS ADC Voltage", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);
	   checkAndDispCalError("",measDMMPFS-measPFS, U_V, 2*setup[row+1].vRange,  
							-(2*setup[row+1].vRange*setup[row+1].measLimitAfter/100), 
							(2*setup[row+1].vRange*setup[row+1].measLimitAfter/100), 
							"Cal +FS ADC Error", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);
	   
	   inst()->setVForce(sig(), setup[row+1].vRange, (-1)*voltage);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[row+1].delayTime);
	   breakpoint(string("Cal -FS") + setup[row+1].helptext, 5);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   checkAndDispCalError("",measDMMNFS, U_V, 0,  
							-setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].limitAfter/100), 
							-setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].limitAfter/100), 
							"Cal -FS Voltage", setup[row+1].helptext, setup[row+1].testId + (tc+=2)*to);
	   checkAndDispCalError("",-setup[row+1].voltage-measDMMNFS, U_V, 2*setup[row+1].vRange, 
							-(2*setup[row+1].vRange*setup[row+1].limitAfter/100), 
							(2*setup[row+1].vRange*setup[row+1].limitAfter/100), 
							"Cal -FS Error", setup[row+1].helptext, setup[row+1].testId + (tc+=2)*to);

	   measNFS = triggerAndMeasure(sig(), 0.0, 0);
	   checkAndDispCalError("",measNFS, U_V, 0,  
							-setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].measLimitAfter/100), 
							-setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].measLimitAfter/100), 
							"Cal -FS ADC Voltage", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);
	   checkAndDispCalError("",measDMMNFS-measNFS, U_V, 2*setup[row+1].vRange, 
							-(2*setup[row+1].vRange*setup[row+1].measLimitAfter/100), 
							(2*setup[row+1].vRange*setup[row+1].measLimitAfter/100), 
							"Cal -FS ADC Error", setup[row+1].measHelptext, setup[row+1].testId + (tc+=2)*to);
	   
	   errorGain =  (measDMMPFS-measDMMNFS) / (2*voltage);     // gain should be 1
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    errorGain: %f",slot(),channel(),errorGain); // added output
#endif
	   errorMeasGain =  (measPFS-measNFS) / (measDMMPFS-measDMMNFS);     // gain should be 1
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    errorMeasGain: %f",slot(),channel(),errorMeasGain); // added output
#endif
											   
	}	// for rng

        // SPR 134559:  ret_val undefined, store cal values always.
	if (!noStoreCal())		// and pass calibration !!!
	{
		 inst()->storeCalValues(slot(), ALL_VIS16_CH);
     // SPR 154732: verify EEPROM checksum every time cal data is saved.  The
     // history on this board shows that the EEPROM interface has never been
     // completely robust.
     if (! inst()->verifyCalChecksum(slot(), ALL_VIS16_CH)) {
       m_dLog->DLogFailMessage( slot(), ch, 0,
           "VRangeCalibration", "Checksum verify failure" );
      cout << "Re-try saving cal data to EEPROM." << endl;
      PhxUtils::DmdBus_waitSecDly(slot(),0.1);
      inst()->storeCalValues(slot(), ALL_VIS16_CH);
      PhxUtils::DmdBus_waitSecDly(slot(),0.1);
     }
  }

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

   	inst()->unlinkFS(sig());
	setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(slot(), StLoadNone);     
   	inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off, true);
  	inst()->setAGNDToCalBus(slot(), false, false);
	PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
  prev_ch = ch;
}
SERIAL_CHANNEL_LOOP_END
   return result();
}

void Vis16VoltageChk::initTestName()
{
    setTestName("Voltage Check");
}

void Vis16VoltageChk::registerTask()
{
} 

bool Vis16VoltageChk::test()
{
   struct  setup_t   { int testId; CSCVIS16VRange	    vRng;
   				double				vRange;
   				double		 		voltage;
 				double				delayTime;
				CSCVIS16StCalLoad	load;           	//   StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
				UINT32				calRegister;		//  register description for calibration  
				double				limitBefore;		// in %, if limitValue =0 than absolute value
				double				limitAfter;			// in %, if limitValue =0 than absolute value
				const char*			   	helptext;
				UINT32				measCalRegister;	//  register description for calibration  
				double				measLimitBefore;	// in %, if limitValue =0 than absolute value
				double				measLimitAfter;		// in %, if limitValue =0 than absolute value
				const char*			   	measHelptext;
				};
	
				     			// vRange, voltage, delay, load,  adr,  limit,  limitrange  
    const  setup_t   setup[]  =   {  
		{1000, V2,   2.0, 	0.50,		10e-3,	StLoadNone,	ForceOffset[CalRange2V],    1.5,  	0.03,	"VR=2V Force=",
										UMeasOffset[CalRange2V],    1.5,  	0.03,	"VR=2V UMeas Offset Calibration" 	},
		{1000, V2,   2.0, 	0.05,		10e-3,	StLoadNone,	ForceGain[CalRange2V],      1.5,	0.03,	"VR=2V Force=",
										UMeasGain[CalRange2V],      1.5,	0.03,	   "VR=2V UMeas Gain Calibration"},
		{2000, V6,   6.0, 	0.50,		10e-3,	StLoadNone,	ForceOffset[CalRange6V],    1.5,	0.03,	"VR=6V Force=",
										UMeasOffset[CalRange6V],    1.5,	0.03,	   "VR=6V UMeas Offset Calibration" },
		{2000, V6,   6.0, 	0.05,		10e-3,	StLoadNone,	ForceGain[CalRange6V],      1.5 ,	0.03,	"VR=6V Force=",
										UMeasGain[CalRange6V],      1.5 ,	0.03,	   "VR=6V UMeas Gain Calibration" },
		{3000, V20,  20.0, 	0.50,		20e-3,	StLoadNone,	ForceOffset[CalRange20V],   1.5,    0.03,	"VR=20V Force=",
										UMeasOffset[CalRange20V],   1.5,  	0.03,	   "VR=20V UMeas Offset Calibration" },
		{3000, V20,  20.0, 	0.05,		20e-3,	StLoadNone,	ForceGain[CalRange20V],     1.5,  	0.03,	 "VR=20V Force=",
										UMeasGain[CalRange20V],     1.5,  	0.03,	   "VR=20V UMeas Gain Calibration"  },
		{4000, V60,  60.0, 	0.50,		20e-3,	StLoadNone,	ForceOffset[CalRange60V],   1.5,  	0.03,	"VR=60V Force=",
										UMeasOffset[CalRange60V],   1.5,  	0.03,	"VR=60V UMeas Offset Calibration" },
		{4000, V60,  60.0, 	0.05,		20e-3,	StLoadNone,	ForceGain[CalRange60V],     1.5,  	0.03,	"VR=60V Force=",
										UMeasGain[CalRange60V],     1.5,  	0.03,	   "VR=60V UMeas Gain Calibration" },
						};
						
    double 		iRange = 0.030;
    CSCVIS16Timing  slewRate = Fast;
    CSCVIS16Timing  settlingTime = Fast;

    // measure setups 
    double	measFilter	= 5000;		
    double	sampleFreq  = 100000;		// in kHz

#	if (TOOL_DMM_ENABLE)
    double 	waitDMMReady = 0;
    double 	measDMMNFS,  measDMMPFS;
	char	comments[256];
#	endif

    int		rng , row;
    double 	rangeLSB,  rangeFS,  voltage, measRangeFS;
    int 	tc, to; // for datalogger testId

	int		loop_cntr 	= 3;
	int		chan		= 0;
	int		range		= 0;
	int		slew		= 0;
	double	hi_v 		= 0.5;
	double	lo_v 		= 0.05;
	double	wait_time	= 0.00001;
	double	iclamp		= 0.025;
  int   ch = 0;
  int   prev_ch = 16;

	DiagSupportLib::GetCharParameter("LOOP_COUNT", 	loop_cntr);
	DiagSupportLib::GetCharParameter("HIGH_VOLTAGE",hi_v);
	DiagSupportLib::GetCharParameter("LOW_VOLTAGE", lo_v);
	DiagSupportLib::GetCharParameter("WAIT_PERIOD", wait_time);
	DiagSupportLib::GetCharParameter("CHANNEL", 	chan);
	DiagSupportLib::GetCharParameter("V_RANGE", 	range);
	DiagSupportLib::GetCharParameter("SLEW_RATE", 	slew);
	DiagSupportLib::GetCharParameter("I_CLAMP", 	iclamp);

	slewRate = (CSCVIS16Timing)slew;

SERIAL_CHANNEL_LOOP_BEGIN
if(prev_ch != ch) // Iterate through each selected iPin
{
   setChannel(ch);
    if (chan != ch) continue;

   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(slot(), ALL_VIS16_CH);
   inst()->loadCalValues(slot(), ALL_VIS16_CH);
   //m_dLog->DLogTestMessage( 1, "Calibration values after reset and load:" );   
   //printCalValues();

    inst()->setIClamp(sig(), iRange, iclamp, -iclamp);
    inst()->setSlewRate(sig(), slewRate);
    inst()->setSettlingTime(sig(), settlingTime);

   inst()->linkFS(sig());

   inst()->setVForce(sig(), 2.0, 0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setPeriods(sig(), 1);
   inst()->setExtMeasTrigger(sig(), T_Soft);

	// setup DMM path to 2-wire mode with busDMM
    // setDMMPath(2, 1, 1);
	
	// set channel of souce to CAL_BUS and LO_F to AGND  =======================
  	inst()->setAGNDToCalBus(slot(), true, true);
	
   	// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   	inst()->setChannelToCalBus(slot(), channel(), On, On,  On, On, true);
   	PhxUtils::DmdBus_waitSecDly(slot(),0.001);
	
 	for ( rng = 0; rng < 4 ; rng++ )			// test 4 ranges
	{
		if (rng != range) continue;

	   row = rng*2;		// row in table for offset
	   tc = 0;// Sub test count
	   to = 25;// Sub test count offset
	   
   	   // inst()->setCalibrationLoads(slot(),setup[row].load );      // select load
		
	   rangeLSB = inst()->getVRangeLSB(setup[row].vRng);
	   rangeFS  = inst()->getVRangeValue(setup[row].vRng);		// full scale of range 
	   measRangeFS = rangeFS  * (1.0 * ((2.5*11.5)/(4.0 * 7.1)) );

	   // ----------------- clear offset/ gain calibration register of this range before recalibration
	   // inst()->writeCalReg(slot(), channel(), setup[row].calRegister, 0);
	   // inst()->writeCalReg(slot(), channel(), setup[row+1].calRegister, 0);
	   // inst()->writeCalReg(slot(), channel(), setup[row].measCalRegister, 0);
	   // inst()->writeCalReg(slot(), channel(), setup[row+1].measCalRegister, 0);
	   
	   voltage = hi_v;

#	   if (TOOL_DMM_ENABLE)
	   setDMMVoltMode(voltage, 0, 1, waitDMMReady);
#	   endif

	   for (int loop = 0; loop < loop_cntr; loop++)
	   {
	   voltage = hi_v;
	   inst()->setVForce(sig(), setup[row].vRange, voltage);
   	   PhxUtils::DmdBus_waitSecDly(slot(),wait_time);
#	   if (TOOL_DMM_ENABLE)
	   measDMMPFS = vis16measDMM(waitDMMReady);					
	   sprintf(comments, "%s%fV", setup[row].helptext, voltage);
	   checkAndDispCalError("",measDMMPFS, U_V, 0,  
							 voltage - (2*setup[row].vRange*setup[row].limitBefore/100), 
							 voltage + (2*setup[row].vRange*setup[row].limitBefore/100) , 
							"", comments, setup[row].testId+(ch)*10);
#	   endif  // TOOL_DMM_ENABLE

   //    GetAnswer("Continue?", keDlgType_YESNO, keDC_YES);

	   voltage = lo_v;
	   inst()->setVForce(sig(), setup[row+1].vRange, voltage);
   	   PhxUtils::DmdBus_waitSecDly(slot(),wait_time);
#	   if (TOOL_DMM_ENABLE)
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   sprintf(comments, "%s%fV", setup[row+1].helptext, voltage);
	   checkAndDispCalError("",measDMMNFS, U_V, 0,  
							voltage - (2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
							voltage + (2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
							"", comments, setup[row+1].testId+(ch)*10+2);
#	   endif  // TOOL_DMM_ENABLE
	   }
	  
	}	// for rng

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
   	inst()->setOGateLow(sig(), Off);
    inst()->setVForce(sig(), 2.0, 0);

   	inst()->unlinkFS(sig());
	setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(slot(), StLoadNone);     
   	inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off, true);
  	inst()->setAGNDToCalBus(slot(), false, false);
	PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
  prev_ch = ch;
}
SERIAL_CHANNEL_LOOP_END
   return result();
}

void Vis16CMRRICalibration::initTestName()
{
    setTestName("CMRR_I_Calibration");
}

void Vis16CMRRICalibration::registerTask()
{
    //Register("CMRR I Calibration", keTSKTYPE_CALIBRATION, "32", "001", 
    //                        "CMRR I Calibration.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
}

bool Vis16CMRRICalibration::test()
{
     // SPR 154732:  The proper acronym is CMRR, not CMMR.  However, only
     // user-visible string names have been changed at this time.
     const  UINT32   cmmr_reg[]  =   {  0x80,  0xC0, 0xA0, 0x90, 0x88, 0x84, 0x82, 0x81 };
  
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
    double	delayTime = 50e-3;			// delaytime before measurement
    //double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation

    //long		testNr	= 5;		// number of  measurements per voltage

    int	step;
   //double measDMMOffset;
   //double measDMMNFS, measDMMPFS;
    double measOffset, measNFS,  measPFS, lastErrorMeasCMMR(0.0);  
     UINT32  data, lastDataCMMR, oldCurrentCMMR;

	 double	errorMeasCMMR[256];

SERIAL_CHANNEL_LOOP_BEGIN
if(prev_ch != ch) // Iterate through each selected iPin
{
   setChannel(ch);
   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(slot(), ALL_VIS16_CH);
   inst()->loadCalValues(slot(), ALL_VIS16_CH);
   //m_dLog->DLogTestMessage( 1, "Calibration values after reset and load:" );
   //printCalValues();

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

   if (!noStoreCal()) {
	  	lastDataCMMR = cmmr_reg[0];			// set to start value
	      	inst()->writeCalReg(slot(), channel(), CurrentCMRR, lastDataCMMR);		
 		}

	 for (int i = 0; i < 256; i++)
	 {
		 errorMeasCMMR[i] = 1000000.0;
	 }

	 // -------   measure offset and first error
	 inst()->setVForce(sig(), vRange, 0);		
	 measOffset = triggerAndMeasure(sig(), 1e-3, 0);

	 inst()->setVForce(sig(), vRange, voltage);		// 
	 measPFS = triggerAndMeasure(sig(), 1e-3, 0) - measOffset;

	 inst()->setVForce(sig(), vRange, (-1)*voltage);		
	 measNFS = triggerAndMeasure(sig(), 1e-3, 0)  - measOffset;
	 errorMeasCMMR[lastDataCMMR] =  (measPFS-measNFS) ;     // error should be 0

   if (!noStoreCal()) {

      checkAndDispCalError("",errorMeasCMMR[lastDataCMMR], U_uA, 0,  -1000*1e-6, 1000*1e-6, "1. uncal Value", "", 1000);
      checkAndDispCalError("",measOffset, U_uA, 0,  -100*1e-6, 100*1e-6, "Offset", "", 2000);

      for ( step = 1; step < 8 ; step++ ) {
			data = lastDataCMMR | cmmr_reg[step];		// add one bit
	      	inst()->writeCalReg(slot(), channel(), CurrentCMRR, data);		
			
			inst()->setVForce(sig(), vRange, voltage);		
			measPFS = triggerAndMeasure(sig(), 1e-3, 0) - measOffset;

			inst()->setVForce(sig(), vRange, (-1)*voltage);		
			measNFS = triggerAndMeasure(sig(), 1e-3, 0)  - measOffset;

			errorMeasCMMR[data] =  (measPFS-measNFS) ;     // error should be 0
//	checkAndDispCalError("",errorMeasCMMR, " A", 0,  -100, 100, "Zwischenwert", "");

			// if delta near to 0 like last value
			if (errorMeasCMMR[lastDataCMMR] < 0)
				if ((errorMeasCMMR[data]>errorMeasCMMR[lastDataCMMR]) && (errorMeasCMMR[data]<=0))  {
					// use new data
					lastDataCMMR = data;
					}
			if (errorMeasCMMR[lastDataCMMR] > 0)
				if ((errorMeasCMMR[data]<errorMeasCMMR[lastDataCMMR]) && (errorMeasCMMR[data]>=0)) {
					// use new data
					lastDataCMMR = data;
					}
           if (step==7) 	// on last step lsb check for optimum
		   {
				double	min   = 9999999.999;
				double arr[3] = { min, min, min };
				UINT32 idx[3] = { 0, 0, 0 };

				idx[0] = lastDataCMMR;
				arr[0] = abs(errorMeasCMMR[lastDataCMMR]);
				for (int i = lastDataCMMR - 1; i >= 0; i--)
				{
					if (errorMeasCMMR[i] != 1000000.0)
					{
						idx[1] = i;
						arr[1] = abs(errorMeasCMMR[i]);
						break;
					}
				}
				for (UINT32 i = lastDataCMMR + 1; i < 256; i++)
				{
					if (errorMeasCMMR[i] != 1000000.0)
					{
						idx[2] = i;
						arr[2] = abs(errorMeasCMMR[i]);
						break;
					}
				}

			 	for (int index = 0; index < 3; index++)
			 	{
					if (arr[index] < min)
					{
						min = abs(arr[index]);
						lastDataCMMR = idx[index];
			 			lastErrorMeasCMMR = arr[index];
					}
				}
		 }

		 }   // for step
		 
		 // set value and recheck calibration
		 inst()->writeCalReg(slot(), channel(), CurrentCMRR, lastDataCMMR);		

	checkAndDispCalError("",lastErrorMeasCMMR, U_uA, 0,  -10.0*1e-6, 10.0*1e-6, "current CMRR error at +-60V / 30mA Range", "", 3000);
	checkAndDispCalError("",lastDataCMMR, U_NULL, 0, 128, 255, "current CMRR calibration Data", "", 4000);

        // later only if pass calibration
        // SPR 134559:  ret_val undefined, store cal values always.
        //if (ret_val)
        {
            inst()->storeCalValues(slot(), ALL_VIS16_CH);
            // SPR 154732: verify EEPROM checksum every time cal data is saved.  The
            // history on this board shows that the EEPROM interface has never been
            // completely robust.
            if (! inst()->verifyCalChecksum(slot(), ALL_VIS16_CH)) {
              m_dLog->DLogFailMessage( slot(), ch, 0,
                  "CMRRICalibration", "Checksum verify failure" );
              cout << "Re-try saving cal data to EEPROM." << endl;
              PhxUtils::DmdBus_waitSecDly(slot(),0.1);
              inst()->storeCalValues(slot(), ALL_VIS16_CH);
            }
        }
      }     //  withCalibration
   else  {
      checkAndDispCalError("",lastErrorMeasCMMR, U_uA, 0,  -10.0*1e-6, 10.0*1e-6, "current CMRR error at +-60V / 30mA Range", "", 3000);
      }

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

   	inst()->unlinkFS(sig());
	PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
  prev_ch = ch;
}
SERIAL_CHANNEL_LOOP_END
   return result();
}

void Vis16IRangeCalibration::initTestName()
{
    setTestName("Current Range Calibration");
}

void Vis16IRangeCalibration::registerTask()
{
    //Register("Current Range Calibration", keTSKTYPE_CALIBRATION, "30", "001", 
    //                        "Current Range Calibration.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
}

bool Vis16IRangeCalibration::test()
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
		//tstID  Irng  iRange   current  oc   delay   load    calRegName
		{1000, I300n,  300e-9,  298e-9,	0.0,	500e-3,	St10M,	CalRange300nA,    3.0,    0,
														0.2,	3e-9,
														3.0,	0,
                                       					0.2,	3e-9,
														54.0e-9, -18.0e-9,
														"300nA Calibration"		},
																
		{2000, I3u,  	3e-6,	2.98e-6, 	0.0,			100e-3,	St1M,	CalRange3uA,    3.0,    0,
														0.05,	3e-9,
														3.0,	0,
														0.05,	3e-9,
														540.0e-9, -180.0e-9,
														"3uA Calibration"		},
																
																
		{3000, I300u,  	300e-6, 298e-6,	0.0,	100e-3,	St10K,	CalRange300uA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														54.0e-6, -18.0e-6,
														"300uA Calibration"		},
																
		{4000, I3m,  	3e-3, 	2.98e-3, 	0.0,		20e-3,	St1K,	CalRange3mA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														540.0e-6, -180.0e-6,
														"3mA Calibration"		},
																
		{5000, I30m,  30e-3, 	29.8e-3, 	0.0,		20e-3,	St100R,	CalRange30mA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														5.40e-3, -1.80e-3,
														"30mA Calibration"		},
																
		{6000, I300m,  300e-3, 298e-3, 	0.0,		20e-3,	St10R,	CalRange300mA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														54.0e-3, -18.0e-3,
														"300mA Calibration"		},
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
    double  measDMMNFS,  measDMMPFS, measDMMNLC, measDMMPLC;
    double  measDMMPOffset,  measDMMNOffset;
    double measPOffset, measNOffset,  measNFS,  measPFS;
double errorPGain,  errorNGain;
double errorPGain1, errorNGain1;
    double errorPOffset, errorNOffset;
// double  errorPOffset1,  errorNOffset1;
    double  errorMeasOffset, errorMeasGain, errorMeasGain1;
    UINT32  data;

    int breakLevel;
    int stopLevel = 1;
    DiagSupportLib::GetCharParameter("BREAK_LEVEL", breakLevel);
    bool doBreak = ((breakLevel >= stopLevel) ? true : false);
    int breakpointTestId = 9999;

SERIAL_CHANNEL_LOOP_BEGIN
if(prev_ch != ch) // Iterate through each selected iPin
{
   setChannel(ch);
   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(slot(), ALL_VIS16_CH);
   inst()->loadCalValues(slot(), ALL_VIS16_CH);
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
   inst()->setExtMeasTrigger(sig(), T_Soft);   // software trigger

		// setup DMM path to 2-wire mode with busDMM
setDMMPath(2, 1, 1);
		// set channel of souce to CAL_BUS and LO_F to AGND  =======================
  	inst()->setAGNDToCalBus(slot(), true, true);
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   	inst()->setChannelToCalBus(slot(), channel(), On, On,  On, On, true);
   	PhxUtils::DmdBus_waitSecDly(slot(),0.001);
	
for ( rng = 0; rng < 6 ; rng++ ) {	// test all 6 current ranges
      inst()->setCalibrationLoads(slot(),setup[rng].load );      // select load
      load = getResistorValue(setup[rng].load );   // get exact (calibrated) resistor value
		
	   rangeFS = inst()->getIRangeValue(setup[rng].iRng);		// full scale of range 
	   measRangeFS = rangeFS  * (1.0 * ((2.5*11.5)/(4.0 * 7.1)) );   // const is 1.01232
	   
      current = setup[rng].current; //  +FS current
      iRange   = setup[rng].iRange; // current range

   if (!noStoreCal()) {
					// ----------------- clear offset/ gain calibration register of this range before recalibration
	   inst()->writeCalReg(slot(), channel(), ClampPOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(slot(), channel(), ClampNOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(slot(), channel(), ClampPGain[setup[rng].calRegName], 0);
	   inst()->writeCalReg(slot(), channel(), ClampNGain[setup[rng].calRegName], 0);
	   inst()->writeCalReg(slot(), channel(), IMeasOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(slot(), channel(), IMeasGain[setup[rng].calRegName], 0);

					//  ----------------   calibrate force gain of one range  ---------------------- 
	   setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS		 	
     if (doBreak)
       DCV::DcvDlogControl::SetStdfEnable(false); // turn off STDF logging if breakpoint enabled

	   inst()->setVForce(sig(), vRange, voltage);
	   inst()->setIClamp(sig(), iRange, current, -1*current);
   	   inst()->setVIGates(sig(), On, On);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load ;
     if (doBreak) {
       checkAndDispCalError("",measDMMPFS, U_A, 0, 
                 setup[rng].current - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 setup[rng].current + (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                                "Uncal +FS Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",current-measDMMPFS, U_A, 2*setup[rng].iRange,  
                 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                  (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                                 "Uncal +FS Error", setup[rng].helptext, breakpointTestId);
     }

	   inst()->setVForce(sig(), vRange, -1*voltage);		// -FS current 
   	   PhxUtils::DmdBus_waitSecDly(slot(),2*setup[rng].delayTime);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load ;
     if (doBreak) {
       checkAndDispCalError("",measDMMNFS, U_A, 0,  
                 -setup[rng].current - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 -setup[rng].current + (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                               "Uncal -FS Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",-current-measDMMNFS, U_A, 2*setup[rng].iRange,  
                 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                  (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                                 "Uncal -FS Error", setup[rng].helptext, breakpointTestId);
     }

	   setDMMVoltMode(0.1 , 0, 1, waitDMMReady);  			// max expected voltage at  nearly 0		 	

												// -low current
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMNLC = vis16measDMM(waitDMMReady);		
	   measDMMNLC = measDMMNLC /  load ;
     if (doBreak) {
       checkAndDispCalError("",measDMMNLC, U_A, 0,  
                 -(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 -(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                               "Uncal -lowCurrent ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",-current * iOffsetForce - measDMMNLC, U_A, 2*setup[rng].iRange,  
                  -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                                 "Uncal -LC Error", setup[rng].helptext, breakpointTestId);
     }
												// +low current
	   inst()->setVForce(sig(), vRange, voltage);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMPLC = vis16measDMM(waitDMMReady);
	   measDMMPLC = measDMMPLC /  load ;
     if (doBreak) {
       checkAndDispCalError("",measDMMPLC, U_A, 0,  
                 (setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 (setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                               "Uncal +lowCurrent ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",current * iOffsetForce - measDMMPLC, U_A, 2*setup[rng].iRange, 
                  -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                                 "Uncal +LC Error", setup[rng].helptext, breakpointTestId);
     }

	   errorPGain =  (measDMMPFS-measDMMPLC) / (current - (current * iOffsetForce));     // gain 
	   errorNGain =  (measDMMNFS-measDMMNLC) / ((-1*current) - (-1*current * iOffsetForce));     // gain 

	   errorPGain1 = (1.0-errorPGain) * 65536;
	   data = convert2twoComp_12bit(errorPGain1);					// write gain Data in FPGA   
	   inst()->writeCalReg(slot(), channel(), ClampPGain[setup[rng].calRegName], data);
	   
	   errorNGain1 = (1.0-errorNGain) * 65536;
	   data = convert2twoComp_12bit(errorNGain1);					// write gain Data in FPGA   
	   inst()->writeCalReg(slot(), channel(), ClampNGain[setup[rng].calRegName], data);

					//  ----------------   calibrate force offset of one range  ---------------------- 
	
												// + low current , gain calibrated
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMPOffset = vis16measDMM(waitDMMReady);
	   measDMMPOffset = measDMMPOffset /  load ;
     if (doBreak) {
       checkAndDispCalError("",measDMMPOffset, U_A, 0, 
                 (setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 (setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                               "Uncal +Offset Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",current * iOffsetForce - measDMMPOffset, U_A, 2*setup[rng].iRange,  
                  -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                               "Uncal +Offset Error", setup[rng].helptext, breakpointTestId);
     }

	   inst()->setVForce(sig(), vRange, -1*voltage);	 // - low current, gain calibratied
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMNOffset = vis16measDMM(waitDMMReady);
	   measDMMNOffset = measDMMNOffset /  load ;
     if (doBreak) {
       checkAndDispCalError("",measDMMNOffset, U_A, 0,  
                 -(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 -(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                               "Uncal -Offset Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",-current * iOffsetForce - measDMMNOffset, U_A, 2*setup[rng].iRange,  
                  -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                                 "Uncal -Offset Error", setup[rng].helptext, breakpointTestId);
     }
     if (doBreak)
       DCV::DcvDlogControl::SetStdfEnable(true); // turn off STDF logging if breakpoint enabled
	
	   errorPOffset  =  ((current * iOffsetForce) - measDMMPOffset) /  rangeFS * 65536;
	   errorNOffset  =  -1*(-1*(current * iOffsetForce) - measDMMNOffset) /  rangeFS * 65536;
	   
 	   data = convert2twoComp_15bit(errorPOffset);	   	// write offset Data in FPGA  
	   inst()->writeCalReg(slot(), channel(), ClampPOffset[setup[rng].calRegName], data);
 	   data = convert2twoComp_15bit(errorNOffset);	   	// write offset Data in FPGA  
	   inst()->writeCalReg(slot(), channel(), ClampNOffset[setup[rng].calRegName], data);

	   int tc = 0;// Sub test count
	   int to = 15;// Sub test count offset
								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measDMMPFS, U_A, 0, 
					setup[rng].current - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					setup[rng].current + (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				 "Uncal +FS Current ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMPLC, U_A, 0,  
					(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal +lowCurrent ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMPOffset, U_A, 0, 
					(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal +Offset Current ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNFS, U_A, 0,  
					-setup[rng].current - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					-setup[rng].current + (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal -FS Current ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNLC, U_A, 0,  
					-(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					-(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal -lowCurrent ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNOffset, U_A, 0,  
					-(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					-(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal -Offset Current ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);

checkAndDispCalError("",current-measDMMPFS, U_A, 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal +FS Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",current * iOffsetForce - measDMMPLC, U_A, 2*setup[rng].iRange, 
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal +LC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",current * iOffsetForce - measDMMPOffset, U_A, 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal +Offset Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",-current-measDMMNFS, U_A, 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal -FS Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",-current * iOffsetForce - measDMMNLC, U_A, 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal -LC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",-current * iOffsetForce - measDMMNOffset, U_A, 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal -Offset Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);

					// -------------  set current with calibration data and calibrate I-Measranges

	   setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS		 	
     if (doBreak)
       DCV::DcvDlogControl::SetStdfEnable(false); // turn off STDF logging if breakpoint enabled

	   inst()->setVForce(sig(), vRange, -1*voltage);		// -FS current 
	   inst()->setIClamp(sig(), iRange, current, -1*current);
//   	   inst()->setVIGates(sig(), On, On);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
double expI=setup[rng].current;
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load ;
	   measNFS = triggerAndMeasure(sig(), 0.0, 0.0);
     if (doBreak) {
       checkAndDispCalError("",measNFS, U_A, 0, 
                  -expI - (expI*0.3),
                  -expI + (expI*0.3),
                 "Uncal -FS ADC Raw Current", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measDMMNFS-measNFS, U_A, 2*setup[rng].iRange, 
                 -(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
                                             "Uncal -FS ADC Error", setup[rng].helptext, breakpointTestId);
     }

	   inst()->setVForce(sig(), vRange, voltage);				// +FS current 
   	   PhxUtils::DmdBus_waitSecDly(slot(),2*setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load ;
	   measPFS = triggerAndMeasure(sig(), 0.0, 0.0);
     if (doBreak) {
       checkAndDispCalError("",measPFS, U_A, 0, 
                  expI - (expI*0.3),
                  expI + (expI*0.3),
                  "Uncal +FS ADC Current", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measDMMPFS-measPFS, U_A, 2*setup[rng].iRange, 
                 -(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
                                             "Uncal +FS ADC Error", setup[rng].helptext, breakpointTestId);
     }

	   errorMeasGain =  (measPFS-measNFS) / (measDMMPFS-measDMMNFS);     // gain should be 1
	   errorMeasGain1 = (1.0-errorMeasGain) * 65536;
	   data = convert2twoComp_12bit(errorMeasGain1);
	   										// write gain Data in FPGA  
	   inst()->writeCalReg(slot(), channel(), IMeasGain[setup[rng].calRegName], data);

									// calibrate offset of ADC
      setDMMVoltMode((current * iOffsetForce) , 0, 1, waitDMMReady);  // max expected voltage at  nearly 0
												
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);							// +low current   - offset 
	   measDMMPOffset = vis16measDMM(waitDMMReady);
	   measDMMPOffset = measDMMPOffset /  load ;
	   measPOffset = triggerAndMeasure(sig(), 0.0, 0.0);
     if (doBreak) {
       checkAndDispCalError("",measPOffset, U_A, 0,  
#if (0) // New limits for Phoenix
                  (expI*iOffsetForce) - (expI*iOffsetForce*0.3),
                  (expI*iOffsetForce) + (expI*iOffsetForce*0.3),
#else
                  setup[rng].limitAdcRawOffsetLo,
                  setup[rng].limitAdcRawOffsetHi,
#endif
                  "Uncal Offset ADC Raw Current", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measDMMPOffset-measPOffset, U_A, 2*setup[rng].iRange,  
                 -(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
                                             "Uncal Offset ADC Error", setup[rng].helptext, breakpointTestId);
     }
     if (doBreak)
       DCV::DcvDlogControl::SetStdfEnable(true); // turn off STDF logging if breakpoint enabled
	   errorMeasOffset  =  -1*(measDMMPOffset - measPOffset) /  measRangeFS * 32768;
	   data = convert2twoComp_15bit(errorMeasOffset);
	   
	   										// write offset Data in FPGA   
	   inst()->writeCalReg(slot(), channel(), IMeasOffset[setup[rng].calRegName], data);

// The following datalog has been changed to datalog the the raw ADC measurements and the limits are set wide (30%).
// Also the limits should not vary from run to run.
							
checkAndDispCalError("",measPFS, U_A, 0, 
					 expI - (expI*0.3),
					 expI + (expI*0.3),
					 "Uncal +FS ADC Current", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measNFS, U_A, 0, 
					 -expI - (expI*0.3),
					 -expI + (expI*0.3),
					"Uncal -FS ADC Raw Current", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measPOffset, U_A, 0,  
#if (0) // New limits for Phoenix
					 (expI*iOffsetForce) - (expI*iOffsetForce*0.3),
					 (expI*iOffsetForce) + (expI*iOffsetForce*0.3),
#else
					 setup[rng].limitAdcRawOffsetLo,
					 setup[rng].limitAdcRawOffsetHi,
#endif
					 "Uncal Offset ADC Raw Current", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);

checkAndDispCalError("",measDMMPFS-measPFS, U_A, 2*setup[rng].iRange, 
					-(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal +FS ADC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNFS-measNFS, U_A, 2*setup[rng].iRange, 
					-(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal -FS ADC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMPOffset-measPOffset, U_A, 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal Offset ADC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);

	}     //  withCalibration
   else
      setDMMVoltMode((current * iOffsetForce) , 0, 1, waitDMMReady);  // max expected voltage at  nearly 0

					// -------------  set current  with calibration data, recheck calibration

	   							// check offsets, as basic programmed, DMM is in 100mV range

     if (doBreak)
       DCV::DcvDlogControl::SetStdfEnable(false); // turn off STDF logging if breakpoint enabled
												// + low current , gain calibrated
	   inst()->setVForce(sig(), vRange, voltage);	 //    low current, gain calibratied = offset checkpoint
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
 inst()->setVIGates(sig(), On, On);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMPOffset = vis16measDMM(waitDMMReady);
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    Measured measDMMPOffset: %f",slot(),channel(),measDMMPOffset); // added output
#endif
	   measDMMPOffset = measDMMPOffset /  load;
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    real measDMMPOffset: %f",slot(),channel(),measDMMPOffset); // added output
#endif
	   measPOffset = triggerAndMeasure(sig(), 0.0, 0.0);
	   
	   inst()->setVForce(sig(), vRange, -1*voltage);	 // - low current, gain calibratied
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMNOffset = vis16measDMM(waitDMMReady);
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    Measured measDMMPOffset: %f",slot(),channel(),measDMMPOffset); // added output
#endif
	   measDMMNOffset = measDMMNOffset /  load;
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    real measDMMPOffset: %f",slot(),channel(),measDMMPOffset); // added output
#endif
     if (doBreak) {
       checkAndDispCalError("",measDMMPOffset, U_A, 0, 
                 (setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                 (setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                               "Cal +Offset Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",current * iOffsetForce - measDMMPOffset, U_A, 2*setup[rng].iRange,  
                  -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                 (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                               "Cal +Offset Error", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measPOffset, U_A, 0,  
#if (0) // New limits for Phoenix
                   (expI*iOffsetForce) - (expI*iOffsetForce*0.3),
                   (expI*iOffsetForce) + (expI*iOffsetForce*0.3),
#else
                  setup[rng].limitAdcRawOffsetLo,
                  setup[rng].limitAdcRawOffsetHi,
#endif
                  "Cal Offset ADC Raw Current", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measDMMPOffset-measPOffset, U_A, 2*setup[rng].iRange,  
                 -(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
                 (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
                                             "Cal Offset ADC Error", setup[rng].helptext, breakpointTestId);
     }
	   
	   inst()->setVForce(sig(), vRange, -1*voltage);	 // - low current, gain calibratied
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMNOffset = vis16measDMM(waitDMMReady);
	   measDMMNOffset = measDMMNOffset /  load;
	   measNOffset = triggerAndMeasure(sig(), 0.0, 0.0);
     if (doBreak) {
       checkAndDispCalError("",measDMMNOffset, U_A, 0,  
                 -(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                 -(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                               "Cal -Offset Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",-current * iOffsetForce - measDMMNOffset, U_A, 2*setup[rng].iRange,  
                  -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                 (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                                 "Cal -Offset Error", setup[rng].helptext, breakpointTestId);
     }

	   							// check Full Scales, as basic programmed
      setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS

	   inst()->setIClamp(sig(), iRange, current, -1*current);	// check -FS
   	   inst()->setVIGates(sig(), On, On);
 double expI=setup[rng].current;
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load;
	   measNFS = triggerAndMeasure(sig(), 0.0, 0.0);
     if (doBreak) {
       checkAndDispCalError("",measDMMNFS, U_A, 0,  
                 -setup[rng].current - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                 -setup[rng].current + (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                               "Cal -FS Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",-current-measDMMNFS, U_A, 2*setup[rng].iRange,  
                 -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                  (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                                 "Cal -FS Error", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measNFS, U_A, 0, 
                   -expI - (expI*0.3),
                   -expI + (expI*0.3),
                  "Cal -FS ADC Raw Current", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measDMMNFS-measNFS, U_A, 2*setup[rng].iRange, 
                 -(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
                 (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
                                             "Cal -FS ADC Error", setup[rng].helptext, breakpointTestId);
     }

	   inst()->setVForce(sig(), vRange, voltage);		//  check +FS current 
   	   PhxUtils::DmdBus_waitSecDly(slot(),2*setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load;
	   measPFS = triggerAndMeasure(sig(), 0.0, 0.0);
     if (doBreak) {
       checkAndDispCalError("",measDMMPFS, U_A, 0, 
                 setup[rng].current - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                 setup[rng].current + (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                                "Cal +FS Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",current-measDMMPFS, U_A, 2*setup[rng].iRange,  
                 -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                  (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                                 "Cal +FS Error", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measPFS, U_A, 0, 
                  expI - (expI*0.3),
                  expI + (expI*0.3),
                  "Cal +FS ADC Raw Current", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measDMMPFS-measPFS, U_A, 2*setup[rng].iRange, 
                 -(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
                 (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
                  "Cal +FS ADC Error", setup[rng].helptext, breakpointTestId);
     }
     if (doBreak)
       DCV::DcvDlogControl::SetStdfEnable(true); // turn off STDF logging if breakpoint enabled

	inst()->setVIGates(sig(), Off, Off);

	   int tc = 1;// Sub test count
	   int to = 15;// Sub test count offset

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

if (!noStoreCal())		// and pass calibration !!!
		{
		 inst()->storeCalValues(slot(), ALL_VIS16_CH);
     // SPR 154732: verify EEPROM checksum every time cal data is saved.  The
     // history on this board shows that the EEPROM interface has never been
     // completely robust.
     if (! inst()->verifyCalChecksum(slot(), ALL_VIS16_CH)) {
       m_dLog->DLogFailMessage( slot(), ch, 0,
           "IRangeCalibration", "Checksum verify failure" );
       cout << "Re-try saving cal data to EEPROM." << endl;
       PhxUtils::DmdBus_waitSecDly(slot(),0.1);
       inst()->storeCalValues(slot(), ALL_VIS16_CH);
     }
		}
	
	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

   	inst()->unlinkFS(sig());
setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(slot(), StLoadNone);     
   	inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off, true);
   	inst()->setAGNDToCalBus(slot(), false, false);
       PhxUtils::DmdBus_waitSecDly(slot(),0.1);
  prev_ch = ch;
}
SERIAL_CHANNEL_LOOP_END
return result();
}

void Vis16IRangeCalibrationInt::initTestName()
{
    setTestName("Current Range Calibration Internal");
}

void Vis16IRangeCalibrationInt::registerTask()
{
    //Register("Current Range Calibration Internal", keTSKTYPE_CALIBRATION, "50", "001", 
    //                        "Current Range Calibration Internal.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
}

bool Vis16IRangeCalibrationInt::test()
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
																0.05,	1e-9,
																3.0,	0,
																0.05,	1e-9,
																54.0e-9, -18.0e-9,
																"300nA Calibration Int"		},
																		
				{2000, I3u,  	3e-6,	2.98e-6, 	0.0,			100e-3,	St1M,	CalRange3uA,    3.0,    0,
																0.05,	0,
																3.0,	0,
																0.05,	0,
																540.0e-9, -180.0e-9,
																"3uA Calibration Int"		},
																		
																		
				{3000, I300u,  	300e-6, 298e-6,	0.0,	100e-3,	St10K,	CalRange300uA,    3.0,    0,
																0.05,	0,
																3.0,	0,
																0.05,	0,
																54.0e-6, -18.0e-6,
																"300uA Calibration Int"		},
																		
				{4000, I3m,  	3e-3, 	2.98e-3, 	0.0,		20e-3,	St1K,	CalRange3mA,    3.0,    0,
																0.05,	0,
																3.0,	0,
																0.05,	0,
																540.0e-6, -180.0e-6,
																"3mA Calibration Int"		},
																		
				{5000, I30m,  30e-3, 	29.8e-3, 	0.0,		20e-3,	St100R,	CalRange30mA,    3.0,    0,
																0.05,	0,
																3.0,	0,
																0.05,	0,
																5.40e-3, -1.80e-3,
																"30mA Calibration Int"		},
																	
			{6000, I300m,  300e-3, 298e-3, 	0.0,		20e-3,	St10R,	CalRange300mA,    3.0,    0,
																0.05,	0,
																3.0,	0,
																0.05,	0,
																54.0e-3, -18.0e-3,
																"300mA Calibration Int"		},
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
    double  measDMMNFS,  measDMMPFS, measDMMNLC, measDMMPLC;
    double  measDMMPOffset,  measDMMNOffset;
    double measPOffset, measNOffset,  measNFS,  measPFS;
double errorPGain,  errorNGain;
double errorPGain1, errorNGain1;
    double errorPOffset, errorNOffset;
// double  errorPOffset1,  errorNOffset1;
    double  errorMeasOffset, errorMeasGain, errorMeasGain1;
    UINT32  data;

    int breakLevel;
    int stopLevel = 1;
    DiagSupportLib::GetCharParameter("BREAK_LEVEL", breakLevel);
    bool doBreak = ((breakLevel >= stopLevel) ? true : false);
    int breakpointTestId = 9999;

SERIAL_CHANNEL_LOOP_BEGIN
if(prev_ch != ch) // Iterate through each selected iPin
{
   setChannel(ch);
   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(slot(), ALL_VIS16_CH);
   inst()->loadCalValues(slot(), ALL_VIS16_CH);
   //m_dLog->DLogTestMessage( 1, "Calibration values after reset and load:" );
   //printCalValues();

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
   	PhxUtils::DmdBus_waitSecDly(slot(),0.001);
	
for ( rng = 0; rng < 6 ; rng++ ) {	// test all 6 current ranges
      inst()->setCalibrationLoads(slot(),setup[rng].load );      // select load
      load = getResistorValue(setup[rng].load );   // get exact resistor value
		
	   rangeFS = inst()->getIRangeValue(setup[rng].iRng);		// full scale of range 
	   measRangeFS = rangeFS  * (1.0 * ((2.5*11.5)/(4.0 * 7.1)) );
	   
      current = setup[rng].current; //  +FS current
      iRange   = setup[rng].iRange; // current range

   if (!noStoreCal()) {
					// ----------------- clear offset/ gain calibration register of this range before recalibration
	   inst()->writeCalReg(slot(), channel(), ClampPOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(slot(), channel(), ClampNOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(slot(), channel(), ClampPGain[setup[rng].calRegName], 0);
	   inst()->writeCalReg(slot(), channel(), ClampNGain[setup[rng].calRegName], 0);
	   inst()->writeCalReg(slot(), channel(), IMeasOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(slot(), channel(), IMeasGain[setup[rng].calRegName], 0);

					//  ----------------   calibrate force gain of one range  ---------------------- 
	   setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS		 	
     if (doBreak)
       DCV::DcvDlogControl::SetStdfEnable(false); // turn off STDF logging if breakpoint enabled

	   inst()->setVForce(sig(), vRange, voltage);
	   inst()->setIClamp(sig(), iRange, current, -1*current);
   	   inst()->setVIGates(sig(), On, On);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load ;
     if (doBreak) {
       checkAndDispCalError("",measDMMPFS, U_A, 0, 
                 setup[rng].current - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 setup[rng].current + (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                                "Uncal +FS Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",current-measDMMPFS, U_A, 2*setup[rng].iRange,  
                 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                  (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                                 "Uncal +FS Error", setup[rng].helptext, breakpointTestId);
     }

	   inst()->setVForce(sig(), vRange, -1*voltage);		// -FS current 
   	   PhxUtils::DmdBus_waitSecDly(slot(),2*setup[rng].delayTime);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load ;
     if (doBreak) {
       checkAndDispCalError("",measDMMNFS, U_A, 0,  
                 -setup[rng].current - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 -setup[rng].current + (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                               "Uncal -FS Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",-current-measDMMNFS, U_A, 2*setup[rng].iRange,  
                 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                  (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                                 "Uncal -FS Error", setup[rng].helptext, breakpointTestId);
     }

	   setDMMVoltMode(0.1 , 0, 1, waitDMMReady);  			// max expected voltage at  nearly 0		 	

												// -low current
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMNLC = vis16measDMM(waitDMMReady);		
	   measDMMNLC = measDMMNLC /  load ;
     if (doBreak) {
       checkAndDispCalError("",measDMMNLC, U_A, 0,  
                 -(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 -(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                               "Uncal -lowCurrent ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",-current * iOffsetForce - measDMMNLC, U_A, 2*setup[rng].iRange,  
                  -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                                 "Uncal -LC Error", setup[rng].helptext, breakpointTestId);
     }
												// +low current
	   inst()->setVForce(sig(), vRange, voltage);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMPLC = vis16measDMM(waitDMMReady);
	   measDMMPLC = measDMMPLC /  load ;
     if (doBreak) {
       checkAndDispCalError("",measDMMPLC, U_A, 0,  
                 (setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 (setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                               "Uncal +lowCurrent ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",current * iOffsetForce - measDMMPLC, U_A, 2*setup[rng].iRange, 
                  -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                                 "Uncal +LC Error", setup[rng].helptext, breakpointTestId);
     }

	   errorPGain =  (measDMMPFS-measDMMPLC) / (current - (current * iOffsetForce));     // gain 
	   errorNGain =  (measDMMNFS-measDMMNLC) / ((-1*current) - (-1*current * iOffsetForce));     // gain 

	   errorPGain1 = (1.0-errorPGain) * 65536;
	   data = convert2twoComp_12bit(errorPGain1);					// write gain Data in FPGA   
	   inst()->writeCalReg(slot(), channel(), ClampPGain[setup[rng].calRegName], data);
	   
	   errorNGain1 = (1.0-errorNGain) * 65536;
	   data = convert2twoComp_12bit(errorNGain1);					// write gain Data in FPGA   
	   inst()->writeCalReg(slot(), channel(), ClampNGain[setup[rng].calRegName], data);

					//  ----------------   calibrate force offset of one range  ---------------------- 
	
												// + low current , gain calibrated
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMPOffset = vis16measDMM(waitDMMReady);
	   measDMMPOffset = measDMMPOffset /  load ;
     if (doBreak) {
       checkAndDispCalError("",measDMMPOffset, U_A, 0, 
                 (setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 (setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                               "Uncal +Offset Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",current * iOffsetForce - measDMMPOffset, U_A, 2*setup[rng].iRange,  
                  -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                               "Uncal +Offset Error", setup[rng].helptext, breakpointTestId);
     }

	   inst()->setVForce(sig(), vRange, -1*voltage);	 // - low current, gain calibratied
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMNOffset = vis16measDMM(waitDMMReady);
	   measDMMNOffset = measDMMNOffset /  load ;
     if (doBreak) {
       checkAndDispCalError("",measDMMNOffset, U_A, 0,  
                 -(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 -(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                               "Uncal -Offset Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",-current * iOffsetForce - measDMMNOffset, U_A, 2*setup[rng].iRange,  
                  -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
                                                 "Uncal -Offset Error", setup[rng].helptext, breakpointTestId);
     }
     if (doBreak)
       DCV::DcvDlogControl::SetStdfEnable(true); // turn off STDF logging if breakpoint enabled
	
	   errorPOffset  =  ((current * iOffsetForce) - measDMMPOffset) /  rangeFS * 65536;
	   errorNOffset  =  -1*(-1*(current * iOffsetForce) - measDMMNOffset) /  rangeFS * 65536;
	   
 	   data = convert2twoComp_15bit(errorPOffset);	   	// write offset Data in FPGA  
	   inst()->writeCalReg(slot(), channel(), ClampPOffset[setup[rng].calRegName], data);
 	   data = convert2twoComp_15bit(errorNOffset);	   	// write offset Data in FPGA  
	   inst()->writeCalReg(slot(), channel(), ClampNOffset[setup[rng].calRegName], data);

	   int tc = 0;// Sub test count
	   int to = 15;// Sub test count offset

								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measDMMPFS, U_A, 0, 
					setup[rng].current - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					setup[rng].current + (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				 "Uncal +FS Current ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMPLC, U_A, 0,  
					(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal +lowCurrent ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMPOffset, U_A, 0, 
					(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal +Offset Current ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNFS, U_A, 0,  
					-setup[rng].current - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					-setup[rng].current + (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal -FS Current ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNLC, U_A, 0,  
					-(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					-(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal -lowCurrent ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNOffset, U_A, 0,  
					-(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					-(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal -Offset Current ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);

checkAndDispCalError("",current-measDMMPFS, U_A, 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal +FS Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",current * iOffsetForce - measDMMPLC, U_A, 2*setup[rng].iRange, 
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal +LC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",current * iOffsetForce - measDMMPOffset, U_A, 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal +Offset Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",-current-measDMMNFS, U_A, 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal -FS Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",-current * iOffsetForce - measDMMNLC, U_A, 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal -LC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",-current * iOffsetForce - measDMMNOffset, U_A, 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal -Offset Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);

					// -------------  set current with calibration data and calibrate I-Measranges

     if (doBreak)
       DCV::DcvDlogControl::SetStdfEnable(false); // turn off STDF logging if breakpoint enabled
	   setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS		 	

	   inst()->setVForce(sig(), vRange, -1*voltage);		// -FS current 
	   inst()->setIClamp(sig(), iRange, current, -1*current);
//   	   inst()->setVIGates(sig(), On, On);
 double expI=setup[rng].current;
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load ;
	   measNFS = triggerAndMeasure(sig(), 0.0, 0.0);
     if (doBreak) {
       checkAndDispCalError("",measNFS, U_A, 0, 
                   -expI - (expI*0.3),
                   -expI + (expI*0.3),
                  "Uncal -FS raw ADC Current", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measDMMNFS-measNFS, U_A, 2*setup[rng].iRange, 
                 -(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
                                             "Uncal -FS ADC Error", setup[rng].helptext, breakpointTestId);
     }

	   inst()->setVForce(sig(), vRange, voltage);				// +FS current 
   	   PhxUtils::DmdBus_waitSecDly(slot(),2*setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load ;
	   measPFS = triggerAndMeasure(sig(), 0.0, 0.0);
     if (doBreak) {
       checkAndDispCalError("",measPFS, U_A, 0, 
                  expI - (expI*0.3),
                  expI + (expI*0.3),
                  "Uncal +FS raw ADC Current", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measDMMPFS-measPFS, U_A, 2*setup[rng].iRange, 
                 -(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
                                             "Uncal +FS ADC Error", setup[rng].helptext, breakpointTestId);
     }

	   errorMeasGain =  (measPFS-measNFS) / (measDMMPFS-measDMMNFS);     // gain should be 1
	   errorMeasGain1 = (1.0-errorMeasGain) * 65536;
	   data = convert2twoComp_12bit(errorMeasGain1);
	   										// write gain Data in FPGA  
	   inst()->writeCalReg(slot(), channel(), IMeasGain[setup[rng].calRegName], data);

									// calibrate offset of ADC
      setDMMVoltMode((current * iOffsetForce) , 0, 1, waitDMMReady);  // max expected voltage at  nearly 0
												
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);							// +low current   - offset 
	   measDMMPOffset = vis16measDMM(waitDMMReady);
	   measDMMPOffset = measDMMPOffset /  load ;
	   measPOffset = triggerAndMeasure(sig(), 0.0, 0.0);
	   errorMeasOffset  =  -1*(measDMMPOffset - measPOffset) /  measRangeFS * 32768;
	   data = convert2twoComp_15bit(errorMeasOffset);
     if (doBreak) {
       checkAndDispCalError("",measPOffset, U_A, 0,  
#if (0) // New limits for Phoenix
                   (expI*iOffsetForce) - (expI*iOffsetForce*0.3),
                   (expI*iOffsetForce) + (expI*iOffsetForce*0.3),
#else
                  setup[rng].limitAdcRawOffsetLo,
                  setup[rng].limitAdcRawOffsetHi,
#endif
                   "Uncal Offset raw ADC Current", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measDMMPOffset-measPOffset, U_A, 2*setup[rng].iRange,  
                 -(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
                 (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
                                             "Uncal Offset ADC Error", setup[rng].helptext, breakpointTestId);
     }
     if (doBreak)
       DCV::DcvDlogControl::SetStdfEnable(true); // turn off STDF logging if breakpoint enabled
	   
	   										// write offset Data in FPGA   
	   inst()->writeCalReg(slot(), channel(), IMeasOffset[setup[rng].calRegName], data);

// The following datalog has been changed to datalog the raw ADC measurements and the limits are set wide (30%).
// Also the limits should not vary from run to run.

checkAndDispCalError("",measPFS, U_A, 0, 
					 expI - (expI*0.3),
					 expI + (expI*0.3),
					 "Uncal +FS raw ADC Current", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measNFS, U_A, 0, 
					  -expI - (expI*0.3),
					  -expI + (expI*0.3),
					 "Uncal -FS raw ADC Current", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measPOffset, U_A, 0,  
#if (0) // New limits for Phoenix
					  (expI*iOffsetForce) - (expI*iOffsetForce*0.3),
					  (expI*iOffsetForce) + (expI*iOffsetForce*0.3),
#else
					 setup[rng].limitAdcRawOffsetLo,
					 setup[rng].limitAdcRawOffsetHi,
#endif
					  "Uncal Offset raw ADC Current", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);

checkAndDispCalError("",measDMMPFS-measPFS, U_A, 2*setup[rng].iRange, 
					-(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal +FS ADC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMNFS-measNFS, U_A, 2*setup[rng].iRange, 
					-(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal -FS ADC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measDMMPOffset-measPOffset, U_A, 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal Offset ADC Error", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);

	}     //  withCalibration
   else
      setDMMVoltMode((current * iOffsetForce) , 0, 1, waitDMMReady);  // max expected voltage at  nearly 0

					// -------------  set current  with calibration data, recheck calibration

	   							// check offsets, as basic programmed, DMM is in 100mV range
     if (doBreak)
       DCV::DcvDlogControl::SetStdfEnable(false); // turn off STDF logging if breakpoint enabled

												// + low current , gain calibrated
	   inst()->setVForce(sig(), vRange, voltage);	 //    low current, gain calibratied = offset checkpoint
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
 inst()->setVIGates(sig(), On, On);
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMPOffset = vis16measDMM(waitDMMReady);
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    Measured measDMMPOffset: %f",slot(),channel(),measDMMPOffset); // added output
#endif
	   measDMMPOffset = measDMMPOffset /  load;
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    real measDMMPOffset: %f",slot(),channel(),measDMMPOffset); // added output
#endif
	   measPOffset = triggerAndMeasure(sig(), 0.0, 0.0);
	   
	   inst()->setVForce(sig(), vRange, -1*voltage);	 // - low current, gain calibratied
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMNOffset = vis16measDMM(waitDMMReady);
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    Measured measDMMNOffset: %f",slot(),channel(),measDMMNOffset); // added output
#endif
	   measDMMNOffset = measDMMNOffset /  load;
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    real measDMMNOffset: %f",slot(),channel(),measDMMNOffset); // added output
#endif
     if (doBreak) {
       checkAndDispCalError("",measDMMPOffset, U_A, 0, 
                 (setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                 (setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                               "Cal +Offset Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",current * iOffsetForce - measDMMPOffset, U_A, 2*setup[rng].iRange,  
                  -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                 (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                               "Cal +Offset Error", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measPOffset, U_A, 0,  
#if (0) // New limits for Phoenix
                  (expI*iOffsetForce) - (expI*iOffsetForce*0.3),
                  (expI*iOffsetForce) + (expI*iOffsetForce*0.3),
#else
                  setup[rng].limitAdcRawOffsetLo,
                  setup[rng].limitAdcRawOffsetHi,
#endif
                  "Cal Offset ADC Raw Current", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measDMMPOffset-measPOffset, U_A, 2*setup[rng].iRange,  
                 -(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
                 (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
                                             "Cal Offset ADC Error", setup[rng].helptext, breakpointTestId);
     }
	   
	   inst()->setVForce(sig(), vRange, -1*voltage);	 // - low current, gain calibratied
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMNOffset = vis16measDMM(waitDMMReady);
	   measDMMNOffset = measDMMNOffset /  load;
	   measNOffset = triggerAndMeasure(sig(), 0.0, 0.0);
     if (doBreak) {
       checkAndDispCalError("",measDMMNOffset, U_A, 0,  
                 -(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                 -(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                               "Cal -Offset Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",-current * iOffsetForce - measDMMNOffset, U_A, 2*setup[rng].iRange,  
                  -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                 (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                                 "Cal -Offset Error", setup[rng].helptext, breakpointTestId);
     }

	   							// check Full Scales, as basic programmed
      setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS

	   inst()->setIClamp(sig(), iRange, current, -1*current);	// check -FS
   	   inst()->setVIGates(sig(), On, On);
 double expI=setup[rng].current;
   	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load;
	   measNFS = triggerAndMeasure(sig(), 0.0, 0.0);
     if (doBreak) {
       checkAndDispCalError("",measDMMNFS, U_A, 0,  
                 -setup[rng].current - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                 -setup[rng].current + (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                               "Cal -FS Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",-current-measDMMNFS, U_A, 2*setup[rng].iRange,  
                 -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                  (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                                 "Cal -FS Error", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measNFS, U_A, 0, 
                  -expI - (expI*0.3),
                  -expI + (expI*0.3),
                  "Cal -FS ADC Raw Current", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measDMMNFS-measNFS, U_A, 2*setup[rng].iRange, 
                 -(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
                 (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
                                             "Cal -FS ADC Error", setup[rng].helptext, breakpointTestId);
     }

	   inst()->setVForce(sig(), vRange, voltage);		//  check +FS current 
   	   PhxUtils::DmdBus_waitSecDly(slot(),2*setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load;
	   measPFS = triggerAndMeasure(sig(), 0.0, 0.0);
     if (doBreak) {
       checkAndDispCalError("",measDMMPFS, U_A, 0, 
                 setup[rng].current - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                 setup[rng].current + (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                                "Cal +FS Current ", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",current-measDMMPFS, U_A, 2*setup[rng].iRange,  
                 -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
                  (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
                                                 "Cal +FS Error", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measPFS, U_A, 0, 
                  expI - (expI*0.3),
                  expI + (expI*0.3),
                  "Cal +FS ADC Raw Current", setup[rng].helptext, breakpointTestId);
       checkAndDispCalError("",measDMMPFS-measPFS, U_A, 2*setup[rng].iRange, 
                 -(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
                 (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
                                             "Cal +FS ADC Error", setup[rng].helptext, breakpointTestId);
     }
     if (doBreak)
       DCV::DcvDlogControl::SetStdfEnable(true); // turn off STDF logging if breakpoint enabled
	
	inst()->setVIGates(sig(), Off, Off);
	   
	   int tc = 1;// Sub test count
	   int to = 15;// Sub test count offset
	   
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

if (!noStoreCal())		// and pass calibration !!!
		{
		 inst()->storeCalValues(slot(), ALL_VIS16_CH);
     // SPR 154732: verify EEPROM checksum every time cal data is saved.  The
     // history on this board shows that the EEPROM interface has never been
     // completely robust.
     if (! inst()->verifyCalChecksum(slot(), ALL_VIS16_CH)) {
       m_dLog->DLogFailMessage( slot(), ch, 0,
           "IRangeCalibrationInt", "Checksum verify failure" );
       cout << "Re-try saving cal data to EEPROM." << endl;
       PhxUtils::DmdBus_waitSecDly(slot(),0.1);
       inst()->storeCalValues(slot(), ALL_VIS16_CH);
     }
		}
	
	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

   	inst()->unlinkFS(sig());
setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(slot(), StLoadNone);     
   	inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off, true);
  	inst()->setAGNDToCalBus(slot(), false, false);
       PhxUtils::DmdBus_waitSecDly(slot(),0.1);
  prev_ch = ch;
}
SERIAL_CHANNEL_LOOP_END
return result();
}

void Vis16VDiffRangeCalibration::initTestName()
{
    setTestName("Diff Voltage Range Calibration");
}

void Vis16VDiffRangeCalibration::registerTask()
{
    //Register("Diff Voltage Range Calibration", keTSKTYPE_CALIBRATION, "24", "001", 
    //                        "Diff Voltage Range Calibration.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
}

bool Vis16VDiffRangeCalibration::test()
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
														"20mV Calibration"		},
				 
   	{2000, DiffV200m,  200e-3,  2.0,  200e-3,    50e-3, 	CalRangeDiff200mV,      10.0,    0.0,
														0.3,	0.0,
														3.0,	0.1e-3,
														0.3,	0.0,
														"200mV Calibration"		},
				 
   	{3000, DiffV2,  2.0,  2.0,  2.0,    50e-3, 	CalRangeDiff2V,      10.0,    0.0,
														0.1,	0.0,
														3.0,	0.1e-3,
														0.1,	0.0,
														"2V Calibration"		},
				 
   	{4000, DiffV10,  5.0,  6.0, 5.0,   50e-3, 	CalRangeDiff10V,      10.0,    0.0,
														0.1,	0.0,
														3.0,	0.1e-3,
														0.1,	0.0,
														"5V Calibration"		},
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
    double errorOffset,  errorMeasGain,  errorMeasGain1;
    //double errorGain, errorOffset1,errorGain1,errorMeasOffset; 
    UINT32  data;

SERIAL_CHANNEL_LOOP_BEGIN
if(prev_ch != ch) // Iterate through each selected iPin
{
   //msg() << "CH=" << ch << "  ch % 1=" << (ch)%1 << endl;
   //lot(msg());
   if(((ch) % 2) != 0) continue;
   setChannel(((ch)/2)+24);

   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(slot(), ALL_VIS16_CH);
   inst()->loadCalValues(slot(), ALL_VIS16_CH);
   //m_dLog->DLogTestMessage( 1, "Calibration values after reset and load:" );
   //printCalValues();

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
  	PhxUtils::DmdBus_waitSecDly(slot(),0.001);
		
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
           PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
   setDMMVoltMode(0, 0, 1, waitDMMReady);
 	   inst()->setOGateHigh(sig(channelNDiff), On);
    	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   
	   measDMMNCH = vis16measDMM(waitDMMReady);
   breakpoint(string("Meas N-Channel 0V with DMM") +  setup[rng].helptext, 5);
   inst()->setOGateHigh(sig(channelNDiff), Off);
   PhxUtils::DmdBus_waitMilliSecDly(slot(),5);
   inst()->setChannelToCalBus(slot(), channelNDiff, Off, Off, Off, Off,  true);
   PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

                                    // prepare to check P-channel  with DMM
      // connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(slot(), channelPDiff, On, On,  On, On, true);
   PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

   if (!noStoreCal())   {
               // ----------------- clear offset/ gain calibration register of this range before recalibration
      inst()->writeCalReg(slot(), channelPDiff, VDiffOffset[setup[rng].calRegName], 0);
      inst()->writeCalReg(slot(), channelPDiff, VDiffGain[setup[rng].calRegName], 0);

               //  ----------------   calibrate gain of one range  ----------------------
      inst()->setDiffVMRange(sig(), setup[rng].diffvRange);

                                 // check P-channel  with DMM
      setDMMVoltMode(voltagePCH, 0, 1, waitDMMReady);
	   inst()->setOGateHigh(sig(), On);			// open both channels
      PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);

      measDMMPFS = vis16measDMM(waitDMMReady);
      measPFS = triggerAndMeasure(sig(), 0.0, 0);
      breakpoint(string("Meas P-Channel +FS diffVoltage with DMM and ADC; uncal mode") + setup[rng].helptext, 5);

      inst()->setVForce(sig(channelPDiff), setup[rng].vRange, -1*voltagePCH);
      PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);

      measDMMNFS = vis16measDMM(waitDMMReady);
      breakpoint(string("Meas P-Channel -FS diffVoltage with DMM and ADC; uncal mode") + setup[rng].helptext, 5);
	   measNFS = triggerAndMeasure(sig(), 0.0, 0);
	   inst()->setOGateHigh(sig(), Off);			// close both channels
 	   PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	   errorMeasGain =  (measPFS-measNFS) / (measDMMPFS-measDMMNFS);     // gain should be 1
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    errorMeasGain: %f",slot(),channel(),errorMeasGain); // added output
#endif
	   errorMeasGain1 = (1.0-errorMeasGain) * 65536;
	   data = convert2twoComp_12bit(errorMeasGain1);
	   										// write gain Data in FPGA  
	   inst()->writeCalReg(slot(), channelPDiff, VDiffGain[setup[rng].calRegName], data);   // range
      inst()->setDiffVMRange(sig(), setup[rng].diffvRange);    // update cal register for range
   } // noStoreCal==false
	   
					//  ---------------- Uncal  calibrate offset of one range  ---------------------- 
					// P-Channel program to 0V
					// N-Channel ist already programmed to 0V and measured
					
	   inst()->setVForce(sig(channelPDiff), 2.0, 0.0);
   setDMMVoltMode(0.01 , 0, 1, waitDMMReady);  //  use small DMM range
	   inst()->setOGateHigh(sig(), On);			// open force/sense to short sense lines over calbus
    	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   measDMMPOffset = vis16measDMM(waitDMMReady);
   breakpoint(string("Meas P-Channel 0V with DMM; 0V diffVoltage ADC; gain calibrated") + setup[rng].helptext, 5);

            // measure diffVm offset and adjust register
   if (!noStoreCal())   {
      measOffset  =  triggerAndMeasure(sig(), 0.0, 0);
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    Measured offset: %f",slot(),channel(),measOffset); // added output
#endif
      measOffset  =  (measOffset - (measDMMPOffset - measDMMNCH));
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    real measOffset: %f",slot(),channel(),measOffset); // added output
#endif
                     //
	   
	   errorOffset  =  measOffset /  measRangeLSB;
	   data = convert2twoComp_15bit(errorOffset);	   
	   										// write offset Data in FPGA  
	   inst()->writeCalReg(slot(), channelPDiff, VDiffOffset[setup[rng].calRegName], data);   // range
      inst()->setDiffVMRange(sig(), setup[rng].diffvRange);    // update cal register for range

	   int tc = 0;// Sub test count
	   int to = 25;// Sub test count offset

								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measPFS - (measDMMPFS-measDMMNCH), U_V, 2*setup[rng].diffvRange,  
					-(2*setup[rng].diffvRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].diffvRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				 "Uncal +FS DiffVoltage ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measNFS  - (measDMMNFS-measDMMNCH), U_V, 2*setup[rng].diffvRange, 
					-(2*setup[rng].diffvRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].diffvRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				 "Uncal -FS DiffVoltage ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
checkAndDispCalError("",measOffset, U_V, 2*setup[rng].diffvRange, 
					-(2*setup[rng].diffvRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].diffvRange*setup[rng].limitBeforePer/100+setup[rng].limitAfterOffset), 
																				 "Uncal Offset DiffVoltage ", setup[rng].helptext, setup[rng].testId + (tc+=2)*to);
      } // noStoreCal==false

                                 // check offset calibration

	   measOffset  =  triggerAndMeasure(sig(), 0.0, 0);
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    Measured measOffset: %f",slot(),channel(),measOffset); // added output
#endif
	   measOffset  =  measOffset - (measDMMPOffset - measDMMNCH);
#if DEBUG_CAL_OUTPUT
	   m_dLog->DLogTestMessage( 1, "slot: %d    channel: %d    real measOffset: %f",slot(),channel(),measOffset); // added output
#endif
	   inst()->setOGateHigh(sig(), Off);		//	open both channels
	   PhxUtils::DmdBus_waitMilliSecDly(slot(),5);
	   
	   										// check  FS Voltage   P-Channel high, N-Channel low
	   
 	   inst()->setVForce(sig(channelPDiff), setup[rng].vRange, voltagePCH);
	   inst()->setVForce(sig(channelNDiff), 2.0 , voltageNCH);
 		   											
											// check N-channel 0V with DMM
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
	   inst()->setChannelToCalBus(slot(), channelPDiff, Off, Off, Off, Off, true);   
  	   PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

           inst()->setChannelToCalBus(slot(), channelNDiff, On, On,  On, On, true);
   setDMMVoltMode(0, 0, 1, waitDMMReady);
 	   inst()->setOGateHigh(sig(channelNDiff), On);
    	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   
	   measDMMNCH = vis16measDMM(waitDMMReady);
   breakpoint(string("Remeas N-Channel 0V with DMM") + setup[rng].helptext, 5);
 	   inst()->setOGateHigh(sig(channelNDiff), Off);
           inst()->setChannelToCalBus(slot(), channelNDiff, Off, Off, Off, Off,  true);
	   
											// check P-channel  with DMM
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
           inst()->setChannelToCalBus(slot(), channelPDiff, On, On,  On, On, true);
   setDMMVoltMode(voltagePCH, 0, 1, waitDMMReady);
	   inst()->setOGateHigh(sig(), On);		//	open both channels
    	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);
	   
	   measDMMPFS = vis16measDMM(waitDMMReady);
   breakpoint(string("Meas P-Channel +FS diffVoltage with DMM and ADC; cal mode") + setup[rng].helptext, 5);
	   measPFS = triggerAndMeasure(sig(), 0.0, 0);
	   measPFS  =  measPFS - (measDMMPFS - measDMMNCH);  // norm to input voltage
	   	   	   
	   inst()->setVForce(sig(channelPDiff), setup[rng].vRange, -1*voltagePCH);
	   PhxUtils::DmdBus_waitSecDly(slot(),setup[rng].delayTime);

	   measDMMNFS = vis16measDMM(waitDMMReady);
   breakpoint(string("Meas P-Channel -FS diffVoltage with DMM and ADC; cal mode") + setup[rng].helptext, 5);
	   measNFS = triggerAndMeasure(sig(), 0.0, 0);
	   measNFS  =  measNFS - (measDMMNFS - measDMMNCH);  // norm to input voltage
	   
	   inst()->setOGateHigh(sig(), Off);			// close both channels
	   inst()->setChannelToCalBus(slot(), channelPDiff, Off, Off, Off, Off,  true);
	   PhxUtils::DmdBus_waitSecDly(slot(),0.001);

	   int tc = 1;// Sub test count
	   int to = 25;// Sub test count offset

	// display calibrated values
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

        // SPR 134559:  ret_val undefined, store cal values always.
    if (!noStoreCal()) {	      // and pass calibration !!!
        inst()->storeCalValues(slot(), ALL_VIS16_CH);
        // SPR 154732: verify EEPROM checksum every time cal data is saved.  The
        // history on this board shows that the EEPROM interface has never been
        // completely robust.
        if (! inst()->verifyCalChecksum(slot(), ALL_VIS16_CH)) {
          m_dLog->DLogFailMessage( slot(), (((ch)/2)+24), 0,
              "VDiffRangeCalibration", "Checksum verify failure" );
          cout << "Re-try saving cal data to EEPROM." << endl;
          PhxUtils::DmdBus_waitSecDly(slot(),0.1);
          inst()->storeCalValues(slot(), ALL_VIS16_CH);
        }
    }

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

  inst()->unlinkFS(sig());
  setDMMPath(0, 1, 1);
  inst()->setCalibrationLoads(slot(), StLoadNone);
   	inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off, true);
  inst()->setAGNDToCalBus(slot(), false, false);
  PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
  prev_ch = ch;
}
SERIAL_CHANNEL_LOOP_END
return result();
}

void Vis16RLoadCalibration::initTestName()
{
    setTestName("Load Resistor Calibration");
}

void Vis16RLoadCalibration::registerTask()
{
    //Register("Load Resistor Calibration", keTSKTYPE_CALIBRATION, "40", "001", 
    //                        "Load Resistor Calibration");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
    //DisableFlowControl();
}

bool Vis16RLoadCalibration::test()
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
 #endif  // false

                        // vRange, voltage, delay, load,  adr,  limit,  limitrange
const  setup_t   setup[]  =   {  
#   if (CR240983_FIX_ENABLE)
    // For 10 ohm and 100 ohm resistors, the limits are changed to 3 times wider.
   {1000, St10R,		10,    100e-3,     CalR1,    0.3,   0.3,  "10R Load Calibration"	},
#   else
   {1000, St10R,		10,    100e-3,     CalR1,    0.3,   0.1,  "10R Load Calibration"	},
#endif    // CR240983_FIX_ENABLE
   {2000, St100R,	   100,    100e-3,     CalR2,    0.25, 0.025,  "100R Load Calibration"	},
   {3000, St1K,		1000,    100e-3,     CalR3,    0.25, 0.025,  "1K Load Calibration"	},
   {4000, St10K,		10000,    200e-3,     CalR4,    0.25, 0.025, "10K Load Calibration"	},
   {5000, St1M,		1e6,    200e-3,     CalR6,    0.25, 0.025, "1M Load Calibration"	},
   {6000, St10M,		10e6,    200e-3,     CalR7,    0.25,  0.5,"10M Load Calibration"	},
   };

    // force setups
//     bool	 	  withCalibration = true;  	// set false for calibration check only   !!!!!

    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	int					start_idx = 0;;
	int					end_idx   = 6;;
	int					gpmu_slot;
    CSCHP34401AMeter* 	dvm=0;

    signed int	testNr	= 1;		// number of  measurements per voltage
    int		  runs=0,	rng=0;
    //bool	fail = false;

   double measDMM=0.0, normResistance=0.0, readValue=0.0, diffLoad=0.0;
   double oldCalData[6] = {0, 0, 0, 0, 0, 0};
   double measCalData[6] = {0, 0, 0, 0, 0, 0};

   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(slot(), ALL_VIS16_CH);
   inst()->loadCalValues(slot(), ALL_VIS16_CH);
   //m_dLog->DLogTestMessage( 1, "Calibration values after reset and load:" );
   //printCalValues();

   		// to make shure,  all channels are open
   	inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off,  true);
   	PhxUtils::DmdBus_waitSecDly(slot(),0.001);

	// Use Phx PMU to calibrate the 10 Ohm and 100 Ohm resistors
    if (testerType == "PHX")
	{
	double				iReading100 = 0.0;
	double				iReading10 = 0.0;
	double				vReading = 0.0;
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
	// Close relays K2, K4, K27
	PhxUtils::controlDvmMIRelay(gpmu_slot, true);
	PhxUtils::controlK1Relay(gpmu_slot, true);

	dvm->confIRng( hundredMiliAmp, 1);

	// Force 100 mA
	g_pmu->force(gpmu_slot, 1, 6.0, 16.0, 0.1, 0.1,  DcvPmu::ForceCurrent);
	// K17 close. 
	g_pmu->close_relay_cal_bus(gpmu_slot, 1);
	// Open K47, K5
	PhxUtils::controlK47K5Rlay(gpmu_slot, false);
 	  PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	// Activate the DAC value for the force.
	g_pmu->gate_on(gpmu_slot, 1);
 	  PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	dvm->readMeter(iReading100);

	g_pmu->gate_off(gpmu_slot, 1);
 	  PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	// Change force 10 mA
	g_pmu->force(gpmu_slot, 1, 6.0, 16.0, 0.01, 0.01,  DcvPmu::ForceCurrent);
	g_pmu->gate_on(gpmu_slot, 1);
 	  PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	dvm->readMeter(iReading10);

	g_pmu->gate_off(gpmu_slot, 1);
 	  PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	// Open K17
	g_pmu->open_relay_cal_bus(gpmu_slot, 1);
	// Open relays K2, K4, K27
	PhxUtils::controlDvmMIRelay(gpmu_slot, false);
 	  PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

    // Use DMM meter to measure the voltage drop of the cal resistor. 
    // Connect Cal Bus relay to the external dvm
    setDMMPath(4, 1, 1);
	// Open all DVM relays that are closed by setDMMPath
    PhxUtils::controlDVMRelays( gpmu_slot, false);

	// Close relays K27, K41 and K44
	PhxUtils::controlDvmMVRelay(gpmu_slot, true);

	// set channel of souce to CAL_BUS and LO_F to AGND  =======================
	// Write 0x03 to VIS16 Reg 0x178050
  	inst()->setAGNDToCalBus(slot(), true, true);

	dvm->confVoltRng( oneVolt, 1);
	dvm->setInputImpedance(10.0e+9);
 	  PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

    for ( rng = 0; rng < 2 ; rng++ )
    { 
      normResistance = setup[rng].normValue;
      inst()->setCalibrationLoads(slot(),setup[rng].load );      // select load
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	  g_pmu->force(gpmu_slot, 1, 6.0, 16.0, forceI[rng], IRange[rng],  DcvPmu::ForceCurrent);
	  // Close K17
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

      if (!noStoreCal())   {	// display measured value and write value to calibration array
	   		checkAndDispCalError("",measCalData[rng], U_Ohms, 0,  
					normResistance - (normResistance*setup[rng].limit/100), 
					normResistance + (normResistance*setup[rng].limit/100), 
					"", setup[rng].helptext, setup[rng].testId);
  			inst()->setResistorCalValue(slot(),setup[rng].calRegister, measCalData[rng]);
			PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
	  }     //  withCalibration
      else {
            // compare old value and new value
            diffLoad = measCalData[rng] - oldCalData[rng];  // difference
            diffLoad = diffLoad / (normResistance/100);  // convert difference in % of norm value

            checkAndDispCalError("",measCalData[rng], U_Ohms, 0,
               normResistance - (normResistance*setup[rng].limit/100),
               normResistance + (normResistance*setup[rng].limit/100),
               "Measurement Value ", setup[rng].helptext, setup[rng].testId + 50);

            checkAndDispCalError("",diffLoad, U_PERCENT, 0,
               -1*(setup[rng].diffLimit),  +1*(setup[rng].diffLimit),
               "Difference to stored ", setup[rng].helptext, setup[rng].testId + 100);
      }
    }

	g_pmu->init(gpmu_slot);
	PhxUtils::DmdBus_waitSecDly(slot(),0.1);

	dvm->confVoltRng(tenVolt, 2);
	dvm->confResRng(hundredKOhm, 1);
	dvm->setInputImpedance(10.0e+6);
  	PhxUtils::DmdBus_waitSecDly(slot(),0.01);

	// All the relays on THCTL are opened.

	} // end of PHX

    // setup DMM path to 4-wire mode with busDMM
    setDMMPath(4, 1, 1);
	if(vm() != 0){
		vm()->dmdFResConfig();						// auf R configuration
		vm()->setNPLC(FRes, 100);
	}
	
		// set channel of souce to CAL_BUS and LO_F to AGND  =======================
  	inst()->setAGNDToCalBus(slot(), true, true);
  	PhxUtils::DmdBus_waitSecDly(slot(),0.1);
	
   for ( rng = start_idx; rng < end_idx ; rng++ ) {  // test all restistance
      inst()->setCalibrationLoads(slot(),setup[rng].load );      // select load
      normResistance = setup[rng].normValue;
      inst()->getResistorCalValue(slot(),setup[rng].calRegister, readValue);
      oldCalData[rng] = readValue;

  	  // PhxUtils::DmdBus_waitSecDly(slot(), 200.0e-3);
      breakpoint(string("Calibrate") + setup[rng].helptext, 5);

      PhxUtils::DmdBus_waitMilliSecDly(slot(),50);
      for ( runs = 0; runs < testNr ; runs++ )  {
		  if(vm() != 0){
			  measDMM = vm()->measRes();
		  }else{
			  measDMM = 0;
		  }
         measCalData[rng] = measDMM;

         if (!noStoreCal())   {	// display measured value and write value to calibration array
                     // error,   unit,  fsr,   lowLim,  upLim,  text
			if (rng == 0)
			{
				char temp[256];

				sprintf(temp, "%s (10.0 Ohm nominal stored in EEPROM)", setup[rng].helptext);
	   			checkAndDispCalError("",measDMM, U_Ohms, 0,  
					normResistance - (normResistance*setup[rng].limit/100), 
					normResistance + (normResistance*setup[rng].limit/100), 
					"", temp, setup[rng].testId);
			}
			else
			{
	   			checkAndDispCalError("",measDMM, U_Ohms, 0,  
					normResistance - (normResistance*setup[rng].limit/100), 
					normResistance + (normResistance*setup[rng].limit/100), 
					"", setup[rng].helptext, setup[rng].testId);
			}

#           if (CR240983_FIX_ENABLE)
            // For 10 ohm resistors, the nominal value is applied to the cal value 
            // no matter what the test result is.
            if (rng == 0)
            {
                measDMM = 10.0;
                measCalData[rng] = measDMM;
            }
#           endif   // CR240983_FIX_ENABLE

  			 inst()->setResistorCalValue(slot(),setup[rng].calRegister, measDMM);
			 PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
	  	      }     //  withCalibration
         else {
            // compare old value and new value
            diffLoad = measCalData[rng] - oldCalData[rng];  // difference
            diffLoad = diffLoad / (normResistance/100);  // convert difference in % of norm value

            checkAndDispCalError("",measCalData[rng], U_Ohms, 0,
               normResistance - (normResistance*setup[rng].limit/100),
               normResistance + (normResistance*setup[rng].limit/100),
               "Measurement Value ", setup[rng].helptext, setup[rng].testId + 50);

            checkAndDispCalError("",diffLoad, U_PERCENT, 0,
               -1*(setup[rng].diffLimit),  +1*(setup[rng].diffLimit),
               "Difference to stored ", setup[rng].helptext, setup[rng].testId + 100);
            }
         } // for testNr
      }	// for rng

	// Use Phx PMU to calibrate the 10M Ohm resistor
    if (testerType == "PHX")
    {
	double	fi[]         = {  4.0e-6, 400.0e-9};
	double	wri[]	 	 = { 10.0e-3, 100.0e-3}; // Rise time waiting period
	double	wfi[]	 	 = {  1.0e-3,  10.0e-3}; // Fall time waiting period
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
	    g_pmu->init(gpmu_slot);

   		// to make shure,  all channels are open
   	    inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off,  true);
		// Write 0x03 to VIS16 Reg 0x178050
  	    inst()->setAGNDToCalBus(slot(), true, true);
  	    PhxUtils::DmdBus_waitSecDly(slot(),0.001);

		// Connect 80K Ohm reference resistor
		PhxUtils::PhxWriteReg(0x420, gpmu_slot, 2, 0x2000);
		// Close the relays to DMM
		// Relays K1, K2, K3, K45 and K46
		PhxUtils::controlDVMRelays(gpmu_slot, true);
		// Close the relays to ref resistors
		// Relays K18, K20, K21, K50 and K51
		PhxUtils::controlRefMuxRelays(gpmu_slot, true);
		dvm->confResRng(hundredKOhm, 1);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
		// Close state: K1, K46, K3, K2, K45, K21, K20, K50, K18, K51
	    dvm->readMeter(rReading);

		// Open the relays to DMM
		PhxUtils::controlDVMRelays(gpmu_slot, false);
		// Close DMM measure voltage connections
		// Relays K27, K41 and K44
		PhxUtils::controlDvmMVRelay(gpmu_slot, true);

		// Close K1
		PhxUtils::controlK1Relay(gpmu_slot, true);

		dvm->confVoltRng(dvm_vrange[rng-4], 1);
		dvm->setInputImpedance(10.0e+9);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

		for (int idx = 0; idx < numSamples; idx++){
			double sampleBuff = 0.0;
			// Close state: K1, K41, K44, K21, K20, K50, K18, K51, K27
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
			// Close state: K1, K41, K44, K21, K20, K50, K18, K51, K27, K17, S_VHS_I, S_VHF_I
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
  	    PhxUtils::DmdBus_waitSecDly(slot(),0.001);

		// Open DVM relays, K41 ,K44 and K27 stay close.
		PhxUtils::controlDVMRelays(gpmu_slot, false);
		// Close K1
		PhxUtils::controlK1Relay(gpmu_slot, true);

		// Close state: K1, K41, K44, K27

        inst()->setCalibrationLoads(slot(),setup[rng].load );      // select load
		dvm->confVoltRng(tenVolt, 1);
		dvm->setInputImpedance(10.0e+9);
		g_pmu->force(gpmu_slot, 1, 6.0, 16.0, fi[rng-4], 10.0e-6,  DcvPmu::ForceCurrent);
	  	g_pmu->close_relay_cal_bus(gpmu_slot, 1);
		PhxUtils::controlK47K5Rlay(gpmu_slot, false);
        PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

		g_pmu->gate_on(gpmu_slot, 1);
      PhxUtils::DmdBus_waitSecDly(slot(),wri[rng - 4]);

		vReading = 0.0;
		for (int idx = 0; idx < numSamples; idx++){
			double sampleBuff = 0.0;
			// Close state: K1, K41, K44, K27, K16, K17, S_VHS_I, SVHF_I
			dvm->readMeter(sampleBuff);
			vReading += sampleBuff;
		}
		vReading /= numSamples;

	    g_pmu->gate_off(gpmu_slot, 1);
        PhxUtils::DmdBus_waitSecDly(slot(),wfi[rng - 4]);

		dvm->setInputImpedance(10.0e+6);
	  	g_pmu->open_relay_cal_bus(gpmu_slot, 1);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

	    g_pmu->init(gpmu_slot);

        measCalData[rng] = vReading / iMeas;

        if (!noStoreCal())   {	// display measured value and write value to calibration array
	   		checkAndDispCalError("",measCalData[rng], U_Ohms, 0,  
					normResistance - (normResistance*setup[rng].limit/100), 
					normResistance + (normResistance*setup[rng].limit/100), 
					"", setup[rng].helptext, setup[rng].testId);
  			inst()->setResistorCalValue(slot(),setup[rng].calRegister, measCalData[rng]);
			PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
	    }     //  withCalibration
        else {
            // compare old value and new value
            diffLoad = measCalData[rng] - oldCalData[rng];  // difference
            diffLoad = diffLoad / (normResistance/100);  // convert difference in % of norm value

            checkAndDispCalError("",measCalData[rng], U_Ohms, 0,
               normResistance - (normResistance*setup[rng].limit/100),
               normResistance + (normResistance*setup[rng].limit/100),
               "Measurement Value ", setup[rng].helptext, setup[rng].testId + 50);

            checkAndDispCalError("",diffLoad, U_PERCENT, 0,
               -1*(setup[rng].diffLimit),  +1*(setup[rng].diffLimit),
               "Difference to stored ", setup[rng].helptext, setup[rng].testId + 100);
        }
	}

	delete dvm;
    }  //if testerType == "PHX"

   if (!noStoreCal()) {	// and pass calibration !!!
		 inst()->storeCalValues(slot(), ALL_VIS16_CH);	// store only load cal values
	     inst()->loadCalValues(slot(), ALL_VIS16_CH);
     // SPR 154732: verify EEPROM checksum every time cal data is saved.  The
     // history on this board shows that the EEPROM interface has never been
     // completely robust.
     if (! inst()->verifyCalChecksum(slot(), ALL_VIS16_CH)) {
       m_dLog->DLogFailMessage( slot(), 0, 0,
           "RLoadCalibration", "Checksum verify failure" );
       cout << "Re-try saving cal data to EEPROM." << endl;
       PhxUtils::DmdBus_waitSecDly(slot(),0.1);
       inst()->storeCalValues(slot(), ALL_VIS16_CH);
     }
       PhxUtils::DmdBus_waitSecDly(slot(),0.1);
     	}
		
   // check calibration write values
   for ( rng = 0; rng < 6 ; rng++ ) {	// test 6 ranges
	  	normResistance = setup[rng].normValue;
	 	inst()->getResistorCalValue(slot(),setup[rng].calRegister, readValue);
	   	checkAndDispCalError("",readValue, U_Ohms, 0,  
					normResistance - (normResistance*setup[rng].limit/100), 
					normResistance + (normResistance*setup[rng].limit/100), 
					"EEPROM Value after ", setup[rng].helptext, setup[rng].testId+5);
        }	

   setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(slot(), StLoadNone);     
  	inst()->setAGNDToCalBus(slot(), false, false);
	PhxUtils::DmdBus_waitMilliSecDly(slot(),2);
	if(vm() != 0){
		vm()->dmdVoltConfig();						// auf Vmeas configuration
	}

	return result();
}

void Vis16CheckTemperature::initTestName()
{
    setTestName("Check Temperature");
}

void Vis16CheckTemperature::registerTask()
{
    //Register("Check Temperature", keTSKTYPE_CALIBRATION, "9", "001", 
    //                        "Check Temperature");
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
								{ 	1000, 0x000100,    15,	75,   "Sensor1 MB - B4 Channel 15"},
								{ 	2000, 0x000110,    15,	75,   "Sensor2 MB - B1 Channel 0"},
								{ 	3000, 0x000120,    15,	85,   "Sensor3 MB - B3 Supply" },
								{ 	4000, 0x000130,    15,	65,   "Sensor4 MB - B2 PCI_IF" },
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

////////////////////////////////////////////////////////////////////////////////


/****************************SPR#142798 added August 10,2012*******************************
 The following methods store  cal data from EEPROM to a file and restore it from the file.
 Save and Restore cal data utility
 Use char parameter user interface to make the slot selection for Vis16 
******************************************************************************************/
void Vis16EEPRomStoreWrapper::registerTask()
{
}
void Vis16EEPRomStoreWrapper::initTestName()
{
    setTestName("Store EEPROM CAL Data");
}
/*******************************SPR#142798 added June 10,2012***************************
Method: 		int Vis16CalEEPRomStoreWrapper::test()
Description :	This method saves the cal data from EEPROM into a file
Input :       None
Output :      None
******************************************************************************************/	
bool Vis16EEPRomStoreWrapper::test()
{
	const char* 	testName 	= "Store EEPROM CAL Data";
	setTestName(testName);

	////////////////////////////////////////////////////////////////////////////////

	int				 fd;
	CSCVIS16CardImp *card_p;
	csc::UINT16		 buffer[2100];	// 2064 elements are used
	char			 string[256];
	std::string		 sn;
	int global_slot = slot();

    Core::Instrument *backPlaneObj = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(global_slot);
	if (backPlaneObj)
		sn = backPlaneObj->getId().serialNum();

	//DiagSupportLib::SetSlotNumber(global_slot);

card_p = inst()->getCardImp(global_slot);

	// Preserve the original cal data
	card_p->readCalData(buffer);
    
    int testerMode = CSCTesterMode::getInstance()->getTesterMode();
    if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
		char *tester_name;

		tester_name = getenv("LTX_TESTER");
		snprintf(string, 256, "/opt/ltx/testers/%s/calfiles/Vis16_Cal_S%d_SN%s", tester_name, global_slot, sn.c_str());
    }
	else
	{
		sprintf(string, "/opt/ltx_nic/calfiles/Vis16_Cal_S%d_SN%s", global_slot, sn.c_str());
	}

	fd = open(string, O_CREAT | O_RDWR, 0777);
	if (fd == -1)
	{
		checkAndDispInt(1,0,0,"Fail to open data file to save Cal data", 0 ); // datalog a fail for this test
		return false;
	}
	
	write(fd, buffer, sizeof(csc::UINT16) * 2100);

	close(fd);

	m_dLog->DLogTestMessage(1, "Cal data is saved in %s", string);
	checkAndDispInt(0,0,0,"Save Cal data", 0 ); // datalog a pass for this test

	return true;

	////////////////////////////////////////////////////////////////////////////////
}

/************************SPR#142798 Added June 10,2012**********************
The following methods are related to restoring data from a file into EEPROM
****************************************************************************/

void Vis16EEPRomRestoreWrapper::registerTask()
{	
}

void Vis16EEPRomRestoreWrapper::initTestName()
{
    setTestName("Restore EEPROM CAL Data");
}

/*******************************SPR#142798 added June 10, 2012****************
Method: 		int EEPRomRestoreWrapper::runTask()
Description :	This method restores the cal data from a file to EEPROM
Input :       None
Output :      None
*******************************************************************************/	
bool Vis16EEPRomRestoreWrapper::test()
{
	const char* 	testName 	= "Restore EEPROM CAL Data";
	setTestName(testName);
	
///////////////////////////////////////////////////////////////////////////////////////////////////////
	int				 fd;
	CSCVIS16CardImp *card_p;
	csc::UINT16		 buffer[2100];	// 2064 elements are used
	char			 string[256];
	std::string		 sn;
	int global_slot = slot();

    Core::Instrument *lbrdObj = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(global_slot);
	sn = lbrdObj->getId().serialNum();

    int testerMode = CSCTesterMode::getInstance()->getTesterMode();
    if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
		char *tester_name;

		tester_name = getenv("LTX_TESTER");
		snprintf(string, 256, "/opt/ltx/testers/%s/calfiles/Vis16_Cal_S%d_SN%s", tester_name, global_slot, sn.c_str());
    }
	else
	{
		sprintf(string, "/opt/ltx_nic/calfiles/Vis16_Cal_S%d_SN%s", global_slot, sn.c_str());
	}

	fd = open(string, O_RDONLY);
	if (fd == -1)
	{
		checkAndDispInt(1,0,0,"Fail to open data file to restore Cal data", 0 ); // datalog a fail for this test
		return false;
	}
	
	card_p = inst()->getCardImp(global_slot);

	read(fd, buffer, sizeof(csc::UINT16) * 2100);

	// Restore cal data
	card_p->writeCalData(buffer);
    
	close(fd);

    m_dLog->DLogTestMessage(1, "Cal data is restored.");
	checkAndDispInt(0,0,0,"Restore Cal data", 0 ); // datalog a pass for this test
 m_dLog->DLogTestMessage(1, "Cal data is restored from file %s", string);

	return true;
}
