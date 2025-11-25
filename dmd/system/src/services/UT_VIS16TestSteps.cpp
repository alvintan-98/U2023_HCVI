
// ***********************************************************************************
// ***********************************************************************************
// *****
// *****  VIS16 Evaluation and Selftest
// *****
// *****


#include "UT_VIS16DiagUtil.h"
#include <Util.h>
#include <cstdio>
#include <string.h>
#include <time.h>
// #include <conio.h>
#include "DspWaveform.h"
#include "UtilImpl.h"

#include <cmath>
#include <iostream>
#include <sstream> 

using namespace std;
using namespace csc;
using namespace vis16;
using namespace CSC::DMD;

const csc::UINT32 invalidSigID = (keInstrumentType_VIS16 << 24) | 0x01; // undefined signal


// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// *****    Subroutines for Tests
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************



// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// *****    Selftests with measurement
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************



//  ***************************************************************************
//  ***************************************************************************
//  check VersionRegisters  of Board, FPGAs
//
//
//
//  ***************************************************************************
//  ***************************************************************************

class TestVersionRegister : public VIS16Test
{
   public:
       TestVersionRegister ()
        : VIS16Test(10, "TestVersionRegister") {};

      virtual bool test();
};

static TestVersionRegister TestVersionRegister;

bool TestVersionRegister::test()
{
const  long	selftestVersion =  1000+8;		// version of selftest;  > 1000 if internal

struct  versions_t   { const csc::UINT32 registerAdr;
			csc::UINT32	loLimit;
			csc::UINT32	hiLimit;
			char*		resultName;
				};

const  versions_t   versions[]  =   {
		{ 	0x000030,    0,	16,	"VIS16 Board Version"},
		{ 	0x000030,    0,	16,	"VIS16 Board Revision"},
		{ 	0x000034,    0,	0xFF,   "FPGA Revision PCI_IF" },
		{ 	0x000034,    0,	0xFF,   "FPGA Version PCI_IF" },
		{ 	0x0000EC,    0, 0xFFFF, "FPGA Build     PCI_IF" },
		{ 	0x178034,    0,	0xFF,   "FPGA Revision Levelshift" },
		{ 	0x178034,    0,	0xFF,   "FPGA Version Levelshift" },
		{ 	0x1780EC,    0, 0xFFFF, "FPGA Build     Levelshift" },
		{ 	0x180034,    0,	0xFF,   "FPGA Revision Channel " },
		{ 	0x180034,    0,	0xFF,   "FPGA Version Channel" },
		{ 	0x1800EC,    0, 0xFFFF, "FPGA Build     Channel" },

		{ 	0x000034,    0,	0x7FFF,		"FPGA PCI_IF svn Version" },
		//{ 	0x000034,    0,	0xFFFF,		"FPGA PCI_IF svn Version" },
		{ 	0x000034,    0,	0x1FFFFFFF,	"FPGA PCI_IF svn commit date" },
		{ 	0x000034,    0,	0x2FFF,		"FPGA PCI_IF svn commit time" },
		{ 	0x000034,    0,	0x1FFFFFFF,	"FPGA PCI_IF svn build  date" },
		{ 	0x000034,    0,	0x2FFF,		"FPGA PCI_IF svn build  time" },

		{ 	0x178034,    0,	0x7FFF,		"FPGA Levels. svn Version" },
		//{ 	0x178034,    0,	0xFFFF,		"FPGA Levels. svn Version" },
		{ 	0x178034,    0,	0x1FFFFFFF,	"FPGA Levels. svn commit date" },
		{ 	0x178034,    0,	0x2FFF,		"FPGA Levels. svn commit time" },
		{ 	0x178034,    0,	0x1FFFFFFF,	"FPGA Levels. svn build  date" },
		{ 	0x178034,    0,	0x2FFF,		"FPGA Levels. svn build  time" },

		{ 	0x180034,    0,	0x7FFF,		"FPGA Channel svn Version" },
		//{ 	0x180034,    0,	0xFFFF,		"FPGA Channel svn Version" },
		{ 	0x180034,    0,	0x1FFFFFFF,	"FPGA Channel svn commit date" },
		{ 	0x180034,    0,	0x2FFF,		"FPGA Channel svn commit time" },
		{ 	0x180034,    0,	0x1FFFFFFF,	"FPGA Channel svn build  date" },
		{ 	0x180034,    0,	0x2FFF,		"FPGA Channel svn build  time" },
	};

	csc::UINT32	yearSvnCommit;
	csc::UINT32     dateSvnCommit;
	csc::UINT32	timeSvnCommit;
	csc::UINT32	yearLastBuild;
	csc::UINT32     dateLastBuild;
	csc::UINT32	timeLastBuild;

							// coding of fpga versions
//      0: rev/version
//      1: build (=register 0xec)
//      2: bit 15='1'->local modified version, bits 14:0->svn repo version number
// 	3: year of last svn commit (0x2005 means year 2005)
//   	4: date of last svn commit (format mmdd: 0x0419 means 04/19)
//	5: time of last svn commit (format hhmm: 0x0947 means 9:47)
//	6: year of last build (0x2005 means year 2005)
//	7: date of last build (format mmdd: 0x0419 means 04/19)
//	8: time of last build (format hhmm: 0x0947 means 9:47)


int 	adr = 0;
UINT32 	readData = 0;
int	hdrFlag = 0;
int	testNameflag = 0;
std::string	testName = "Versions";

   dispTestHeader(-1, 10, "Versions of Software / Hardware");

//   LOGFILE <<  ctime(time()) << "  "  << cdate(date())  << endl;
 										// display software version of selftest
										// must edit in this textfile
  std::string	rname = "Selftest Version";
  displayRegData( -1,  testName ,  testNameflag, rname,  "", 0,  selftestVersion, 0, 0xFFFF, hdrFlag, 0);

  adr =0; 									 // read Board Version
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  displayRegData( -1,  testName ,  testNameflag, versions[adr].resultName,  "", 0,
			readData, versions[adr].loLimit, versions[adr].hiLimit, hdrFlag, 0);

  adr = 1;  									// read Board Revision
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  displayRegData( -1,  testName ,  testNameflag, versions[adr].resultName,  "", 0,
			readData, versions[adr].loLimit, versions[adr].hiLimit, hdrFlag, 0);

  adr =2; 									 // read FPGA Revision  PCI IF
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  displayRegData( -1,  testName ,  testNameflag, versions[adr].resultName,  "", 0,
			readData, versions[adr].loLimit, versions[adr].hiLimit, hdrFlag, 0);

  adr = 3;  									// read FPGA Version
   inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  displayRegData( -1,  testName ,  testNameflag, versions[adr].resultName,  "", 0,
			readData, versions[adr].loLimit, versions[adr].hiLimit, hdrFlag, 0);

  adr = 4;  									// read FPGA Build
   inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFFFF );		// revision  bit 0..7
  displayRegData( -1,  testName ,  testNameflag, versions[adr].resultName,  "", 0,
			readData, versions[adr].loLimit, versions[adr].hiLimit, hdrFlag, 0);

  adr =5; 									 // read FPGA Revision   Levelshift
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  displayRegData( -1,  testName ,  testNameflag, versions[adr].resultName,  "", 0,
			readData, versions[adr].loLimit, versions[adr].hiLimit, hdrFlag, 0);

  adr = 6;  									// read FPGA Version
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  displayRegData( -1,  testName ,  testNameflag, versions[adr].resultName,  "", 0,
			readData, versions[adr].loLimit, versions[adr].hiLimit, hdrFlag, 0);

  adr = 7;  									// read FPGA Build
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFFFF );		// revision  bit 0..7
  displayRegData( -1,  testName ,  testNameflag, versions[adr].resultName,  "", 0,
			readData, versions[adr].loLimit, versions[adr].hiLimit, hdrFlag, 0);



  adr =8; 									 // read FPGA Revision   Channel
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  displayRegData( -1,  testName ,  testNameflag, versions[adr].resultName,  "", 0,
			readData, versions[adr].loLimit, versions[adr].hiLimit, hdrFlag, 0);

  adr = 9;  									// read FPGA Version
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  displayRegData( -1,  testName ,  testNameflag, versions[adr].resultName,  "", 0,
			readData, versions[adr].loLimit, versions[adr].hiLimit, hdrFlag, 0);

  adr = 10;  									// read FPGA Build
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFFFF );		// revision  bit 0..7
  displayRegData( -1,  testName ,  testNameflag, versions[adr].resultName,  "", 0,
			readData, versions[adr].loLimit, versions[adr].hiLimit, hdrFlag, 0);



 for ( adr = 11; adr < 26 ; adr=adr+5 )					// read Fpga Version and buld dates
	 {
         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 2,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 3,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, yearSvnCommit,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 4,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, dateSvnCommit,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 5,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, timeSvnCommit,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 6,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, yearLastBuild,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 7,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, dateLastBuild,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 8,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, timeLastBuild,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 0,  0);

	dateSvnCommit = (dateSvnCommit<<16) +  yearSvnCommit;
	dateLastBuild = (dateLastBuild<<16) +  yearLastBuild;

	displayRegData( -1,  testName ,  testNameflag, versions[adr].resultName,  "", 0,
			readData, versions[adr].loLimit, versions[adr].hiLimit, hdrFlag, 0);
	displayRegData( -1,  testName ,  testNameflag, versions[adr+1].resultName,  "", -8,
			dateSvnCommit, versions[adr+1].loLimit, versions[adr+1].hiLimit, hdrFlag, 0);
	displayRegData( -1,  testName ,  testNameflag, versions[adr+2].resultName,  "", -4,
			timeSvnCommit, versions[adr+2].loLimit, versions[adr+2].hiLimit, hdrFlag, 0);
	displayRegData( -1,  testName ,  testNameflag, versions[adr+3].resultName,  "", -8,
			dateLastBuild, versions[adr+3].loLimit, versions[adr+3].hiLimit, hdrFlag, 0);
	displayRegData( -1,  testName ,  testNameflag, versions[adr+4].resultName,  "", -4,
			timeLastBuild, versions[adr+4].loLimit, versions[adr+4].hiLimit, hdrFlag, 0);
	}

	return result();
}	// TestVersionRegister::test()





//  ***************************************************************************
//  ***************************************************************************
//  check TempSensor of Mainboard and Addon
//
//  temporary direct register read
//
//  ***************************************************************************
//  ***************************************************************************

class TestTempSensor : public VIS16Test
{
   public:
      TestTempSensor ()
        : VIS16Test(11, "TestTempSensor") {};

      virtual bool test();
};

static TestTempSensor TestTempSensor;

bool TestTempSensor::test()
{

     struct  sensor_t   { const csc::UINT32 TempSensorRegister;
     				double		LL;
				double		UL;
				char*		unit;
				char*		resultName;
				};

	const  sensor_t   sensor[]  =   {
					{ 0x000100,    15,	73,	"C",	"Sensor1 MB - B4 Channel 15"},
					{ 0x000110,    15,	55,	"C",   "Sensor2 MB - B1 Channel 0"},
					{ 0x000120,    15,	73,	"C",   "Sensor3 MB - B3 Supply" },
					{ 0x000130,    15,	55,	"C",   "Sensor4 MB - B2 PCI_IF" },
					{ 0x178100,    15,	65,	"C",   "Sensor1 Add-On" },
					{ 0x178110,    15,	65,	"C",   "Sensor2 Add-On" },
					{ 0x178120,    15,	65,	"C",   "Sensor3 Add-On" },
					{ 0x178130,    15,	65,	"C",   "Sensor4 Add-On" },
					};

int 	adr = 0;
UINT32 	readData = 0;
double  temperatur =0;
int	hdrFlag = 0;
int	testNameflag = 0;
std::string	testName = "Tempsensors";

  dispTestHeader(-1, 11, "TempSensors - Read actual temperature");

  for ( adr = 0; adr < 8 ; adr++ )
	   {
    		inst()-> readReg(module(), slot(),  sensor[adr].TempSensorRegister, readData,  0);

		// bit 7..15  /  0.5Grad LSB
		temperatur = readData / 128 * 0.5;

		displayDcDataAbslimit( -1, testName, testNameflag, sensor[adr].resultName, sensor[adr].unit, 1,
					temperatur, sensor[adr].LL, sensor[adr].UL, hdrFlag, 0);
	   }
	return result();
}	// TestTempSensor





//  ***************************************************************************
//  ***************************************************************************
//  check TestRegister write/read for all FPGAs
//
//  register read is complement to write
//
//  ***************************************************************************
//  ***************************************************************************

class TestTestRegister : public VIS16Test
{
   public:
      TestTestRegister ()
        : VIS16Test(12, "TestTestRegister") {};

      virtual bool test();
};

static TestTestRegister TestTestRegister;

bool TestTestRegister::test()
{

   const csc::UINT32 TestRegisterMap[] = { 0x000038, 0x178038,
                                 0x180038, 0x188038,  0x190038, 0x198038,  0x1A0038, 0x1A8038,  0x1B0038, 0x1B8038,
				 0x1C0038, 0x1C8038,  0x1D0038, 0x1D8038,  0x1E0038, 0x1E8038,  0x1F0038, 0x1F8038 };

   const csc::UINT32 TestRegister16bitWrite[] = {
                                 0x0000,
				 0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0020, 0x0040, 0x0080,
				 0x0100, 0x0200, 0x0400, 0x0800, 0x1000, 0x2000, 0x4000, 0x8000,
   				 0xFFFF};

    const csc::UINT32 TestRegister32bitWrite[] = {
                                 0x00000000,
				 0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
				 0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
				 0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
				 0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
   				 0xFFFFFFFF};

int 	adr = 0;
UINT32 	data =0;
UINT32 	dataComp =0;
UINT32 	readData = 0;
int 	hdrFlag=0;
int 	testNameflag=0;
char  	resultName[1024];   // ="result";
std::string  	testName = "Testregister";

   dispTestHeader(-1, 12, "TestRegister - test all testregister of PCI_IF, Levelshift and each Channel");

 adr = 0;			// test pci testregister
 for ( int i = 0; i < 34 ; i++ )	// test different 32bit data
	 {
	 data = TestRegister32bitWrite[i];
	 dataComp = ~data;
	 inst()-> writeReg(module(), slot(),  TestRegisterMap[adr], data,  0);
	 inst()-> readReg(module(), slot(),  TestRegisterMap[adr], readData,  0);

         sprintf(resultName,"PCI Adr:0x%06X Wr:0x%08X", (unsigned int) TestRegisterMap[adr], (unsigned int) data );

	 displayRegData( -1,  testName ,  testNameflag, resultName,  "", -8,  readData, dataComp, dataComp, hdrFlag, 0);
	  }


adr = 1;			// test levelshift testregister
for ( int i = 0; i < 18 ; i++ )
    {
 	data = TestRegister16bitWrite[i];
	dataComp = ~data & 0x0000FFFF;
 	inst()-> writeReg(module(), slot(),  TestRegisterMap[adr], data,  0);
 	inst()-> readReg(module(), slot(),  TestRegisterMap[adr], readData,  0);

         sprintf(resultName,"Level Adr:0x%06X Wr:0x%04X", (unsigned int) TestRegisterMap[adr], (unsigned int) data );

	 displayRegData( -1,  testName ,  testNameflag, resultName,  "", -4,  readData, dataComp, dataComp, hdrFlag, 0);
	}


  for ( adr = 2; adr < 18 ; adr++ )		// test all chennels testregister
	   {
    		for ( int i = 0; i < 18 ; i++ )
    		 {
 	     		data = TestRegister16bitWrite[i];
	    		dataComp = ~data & 0x0000FFFF;
 	     		inst()-> writeReg(module(), slot(),  TestRegisterMap[adr], data,  0);
 	    		inst()-> readReg(module(), slot(),  TestRegisterMap[adr], readData,  0);


         		sprintf(resultName,"Channel Adr:0x%06X Wr:0x%04X",(unsigned int) TestRegisterMap[adr], (unsigned int) data );

	 		displayRegData( adr-2,  testName ,  testNameflag, resultName,  "", -4,  readData, dataComp, dataComp, hdrFlag, 0);
		}

	   }   // test all channels

   return result();

}	// TestTestRegister::test()





class TestReadDefaults : public VIS16Test
{
   public:
      TestReadDefaults ()
        : VIS16Test(13, "TestReadDefaults") {};

      virtual bool test();
};

static TestReadDefaults testReadDefaults;



bool TestReadDefaults::test()
{
   double dValue = 0.0;
   inst()->getVRange(sig(), dValue);
   LOGFILE << "getVRange          " << "// vRange=" << dValue << endl;

   inst()->getVForce(sig(), dValue);
   LOGFILE << "getVForce          " << "// vForce=" << dValue << endl;

   inst()->getVPosSupplyRange(sig(), dValue);
   LOGFILE << "getVPosSupplyRange " << "// vPosSupplyRange=" << dValue << endl;

   inst()->getVNegSupplyRange(sig(), dValue);
   LOGFILE << "getVNegSupplyRange " << "// vNegSupplyRange=" << dValue << endl;

   inst()->getIClampRange(sig(), dValue);
   LOGFILE << "getIClampRange     " << "// iClampRange=" << dValue << endl;

   inst()->getIPosClamp(sig(), dValue);
   LOGFILE << "getIPosClamp       " << "// iPosClamp=" << dValue << endl;

   inst()->getINegClamp(sig(), dValue);
   LOGFILE << "getINegClamp       " << "// iNegClamp=" << dValue << endl;

   vis16::CSCVIS16Timing timingValue;
   inst()->getSlewRate(sig(), timingValue);
   LOGFILE << "getSlewRate        " << "// slewRate=" << timingValue << endl;

   inst()->getSettlingTime(sig(), timingValue);
   LOGFILE << "getSettlingTime    " << "// settlingTime=" << timingValue << endl;

   vis16::CSCVIS16GateState gateMode;
   inst()->getMGate(sig(), gateMode);
   LOGFILE << "getMGate           " << "// gateMode=" << gateMode << endl;

   vis16::CSCVIS16TriggerLine triggerLine;
   inst()->getMGateTrigger(sig(), triggerLine);
   LOGFILE << "getMGateTrigger    " << "// triggerLine=" << triggerLine << endl;

   vis16::CSCVIS16TriggerSource triggerSource;
   double duration, delay;
   inst()->getMGateTimer(sig(), delay, duration, triggerSource);
   LOGFILE << "getMGateTimer      " << "// delay=" << delay;
   LOGFILE << "  duration=" << duration;
   LOGFILE << "  triggerSource=" << triggerSource <<  endl;

   inst()->getVGate(sig(), gateMode);
   LOGFILE << "getVGate           " << "// gateMode=" << gateMode << endl;

   inst()->getIGate(sig(), gateMode);
   LOGFILE << "getIGate           " << "// gateMode=" << gateMode << endl;

   inst()->getVGateTrigger(sig(), triggerLine);
   LOGFILE << "getVGateTrigger    " << "// triggerLine=" << triggerLine << endl;

   inst()->getVGateTimer(sig(), delay, duration, triggerSource);
   LOGFILE << "getVGateTimer      " << "// delay=" << delay;
   LOGFILE << "  duration=" << duration;
   LOGFILE << "  triggerSource=" << triggerSource << endl;

   inst()->getIGateTrigger(sig(), triggerLine);
   LOGFILE << "getIGateTrigger    " << "// triggerLine=" << triggerLine << endl;

   inst()->getIGateTimer(sig(), delay, duration, triggerSource);
   LOGFILE << "getIGateTimer      " << "// delay=" << delay;
   LOGFILE << "  duration=" << duration;
   LOGFILE << "  triggerSource=" << triggerSource << endl;

   inst()->getOGateHigh(sig(), gateMode);
   LOGFILE << "getOGateHigh       " << "// gateMode=" << gateMode << endl;

   inst()->getOGateHighTrigger(sig(), triggerLine);
   LOGFILE << "getOGateHighTrigger" << "// triggerLine=" << triggerLine << endl;

   inst()->getOGateHighTimer(sig(), delay, duration, triggerSource);
   LOGFILE << "getOGateHighTimer  " << "// delay=" << delay;
   LOGFILE << "  duration=" << duration;
   LOGFILE << "  triggerSource=" << triggerSource << endl;

   inst()->getOGateLow(sig(), gateMode);
   LOGFILE << "getOGateLow        " << "// gateMode=" << gateMode << endl;

   inst()->getOGateLowTrigger(sig(), triggerLine);
   LOGFILE << "getOGateLowTrigger " << "// triggerLine=" << triggerLine << endl;

   inst()->getOGateLowTimer(sig(), delay, duration, triggerSource);
   LOGFILE << "getOGateLowTimer   " << "// delay=" << delay;
   LOGFILE << "  duration=" << duration;
   LOGFILE << "  triggerSource=" << triggerSource << endl;
   
   bool link;
   inst()->getLinkFS(sig(), link);
   LOGFILE << "getLinkFS          " << "// link=" << link << endl;

   bool clamp;
   inst()->getClampFS(sig(), link);
   LOGFILE << "getClampFS         " << "// clamp=" << clamp << endl;

   vis16::CSCVIS16MeasMode measMode;
   inst()->getMeasMode(sig(), measMode);
   LOGFILE << "getMeasMode        " << "// measMode=" << measMode << endl;

   double diffVmRange;
   inst()->getDiffVMRange(sig(), diffVmRange);
   LOGFILE << "getDiffVMRange        " << "// diffVmRange=" << diffVmRange << endl;

   double filter;
   inst()->getMeasFilter(sig(), filter);
   LOGFILE << "getMeasFilter         " << "// filter=" << filter << endl;

   inst()->getDelay(sig(), delay);
   LOGFILE << "getDelay        " << "// delay=" << delay << endl;

   double frequency;
   inst()->getSampleFrequency(sig(), frequency);
   LOGFILE << "getSampleFrequency   " << "// frequency=" << frequency << endl;

   unsigned long multiple;
   inst()->getMultiple(sig(), multiple);
   LOGFILE << "getMultiple          " << "// multiple=" << multiple << endl;

   unsigned long periods;
   inst()->getPeriods(sig(), periods);
   LOGFILE << "getPeriods           " << "// periods=" << periods << endl;

   unsigned long sampleCount;
   inst()->getSampleCount(sig(),0,sampleCount);
   LOGFILE << "getSampleCount       " << "// sampleCount=" << sampleCount << endl;

   
   inst()->getExtMeasTrigger(sig(), triggerSource);
   LOGFILE << "getExtMeasTrigger    " << "// triggerSource=" << triggerSource << endl;

   inst()->getGenerator(sig(), gateMode);
   LOGFILE << "getGenerator         " << "// gateMode=" << gateMode << endl;

   inst()->getGeneratorTrigger(sig(), triggerLine);
   LOGFILE << "getGeneratorTrigger  " << "// triggerLine=" << triggerLine << endl;

   inst()->getGeneratorTimer(sig(), delay, duration, triggerSource);
   LOGFILE << "getGeneratorTimer    " << "// delay=" << delay;
   LOGFILE << "  duration=" << duration;
   LOGFILE << "  triggerSource=" << triggerSource << endl;

//   vis16::CSCVIS16ModulationMode modulationMode;
//   inst()->getModulationMode(sig(), modulationMode);
//   LOGFILE << "getModulationMode    " << "// modulationMode=" << modulationMode << endl;

//   vis16::CSCVIS16Waveforms waveform;
//   inst()->getWaveform(sig(), waveform);
//   LOGFILE << "getWaveform          " << "// waveform=" << modulationMode << endl;

 //  inst()->getFrequency(sig(), frequency);
//   LOGFILE << "getFrequency         " << "// frequency=" << modulationMode << endl;

 //  double phase;
 //  inst()->setPhaseOffset(sig(), phase);
//   LOGFILE << "setPhaseOffset       " << "// phase=" << phase << endl;

//   double amplitude;
//   inst()->getAmplitude(sig(), amplitude);
 //  LOGFILE << "getAmplitude         " << "// amplitude=" << amplitude << endl;

//   bool hold;
 //  inst()->getHold(sig(), hold);
 //  LOGFILE << "getHold              " << "// hold=" << hold << endl;

 //  double minValue;
 //  inst()->getMinValue(sig(), minValue);
 //  LOGFILE << "getMinValue          " << "// minValue=" << minValue << endl;

 //  double maxValue;
 //  inst()->getMaxValue(sig(), maxValue);
 //  LOGFILE << "getMaxValue          " << "// maxValue=" << maxValue << endl;

//   double slewRate;
//   inst()->getSlewRate(sig(), slewRate);
//   LOGFILE << "getSlewRate          " << "// slewRate=" << slewRate << endl;


   return result();

}	// TestReadDefaults::test()




//  ***************************************************************************
//  ***************************************************************************
//  Kelvin Test
//
//  - firmware min. Firmware Version from VIS16 V04
//  ***************************************************************************
//  ***************************************************************************
// testStart
class VITestKelvintest : public VIS16Test
{
   public:
      VITestKelvintest()
        : VIS16Test(20, "Kelvin Test digital") {};

      virtual bool test();
};


static VITestKelvintest testVITestKelvintest;

bool VITestKelvintest::test()
{
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	nClamp = -0.020;
   long		testNr	= 1;			// number of  measurements per voltage

   int		hdrFlag = 0;
   int		testNameflag = 0;
   int 		breakLevel = 5;
   char		breakMsg[255];
   char*	breakMsg1 = "Kelvintest - ";
   std::string	testName = "Kelvintest dig";
   CSC::DMD::CSCKelvinResult	res;
//   enum CSCOpenShortResult { OS_PASSED, OS_FAILED_LOW, OS_FAILED_HIGH, OS_FAILED  };
   csc::UINT32	readData = 0;

   struct  setup_t   { 	char*		resultgrpName;
   			char*		resultName;
			double		waitTime;	// waittime before measurement in s
			csc::UINT32	loLimit;
			csc::UINT32	hiLimit;
			char*		unit;
			char*		breaktxt;
 		};

  //		resultname				wait, 	loLim, hiLim,  unit,  breaktxt
     const  setup_t   setupPar[]  =   {
   	{"",  "FS=on check open Kelv         ", 	0.5e-3,	3,	3,	"",	""	},
  	{"",  "FS=on check Kelvin on         ", 	0.5e-3,	0,	0,	"",	""	},
   	{"",  "FS=off check open FS Link     ", 	0.5e-3,	3,	3,	"",	""	},
 	{"",  "CLP=on check closed Clamp     ", 	0.5e-3,	0,	0,	"",	""	},
  	{"",  "CLP=off check open  Clamp     ", 	0.5e-3,	3,	3,	"",	""	},
 	{"",  "FS=on  check doKelvinTest     ", 	0.5e-3,	0,	0,	"",	""	},
 	{"",  "FS=On check after doKelvinTest", 	0.5e-3,	3,	3,	"",	""	},
	};

   dispTestHeader(channel(), 20, "Kelvintest digital");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);
   inst()->setVForce(sig(), 6, 2);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   waitms(5);
   inst()->setVIGates(sig(), On, On);

   // init all off for test loop
   inst()->setKelvinLink(sig(),false);
   inst()->unlinkFS(sig());
   inst()->setClampFS(sig(),false);


   for ( int input = 0; input < 7 ; input++ ) {		// loop over all tests

	strcpy(breakMsg,breakMsg1);
	strcat(breakMsg,setupPar[input].resultName);

	switch (input) {
	case 0:	// kelvin test off; 100R on -> test open kelvin path
   		inst()->linkFS(sig());
		CSCUtilImpl::DMD_wait(setupPar[input].waitTime);
		breakpoint(breakMsg, breakLevel);
		inst()->latchKelvinStatus(sig());
       		break;
	case 1:	// kelvin test on, 100R still on -> test activ kelvin path with 100R
		inst()->setKelvinLink(sig(),true);
  		CSCUtilImpl::DMD_wait(setupPar[input].waitTime);
		breakpoint(breakMsg, breakLevel);
		inst()->latchKelvinStatus(sig());
//		inst()->setKelvinLink(sig(),false);
       		break;
	case 2:	// kelvin test still on; 100R off -> test to open 100R path
   		inst()->unlinkFS(sig());
		CSCUtilImpl::DMD_wait(setupPar[input].waitTime);
		breakpoint(breakMsg, breakLevel);
		inst()->latchKelvinStatus(sig());
       		break;
	case 3:	// kelvin test still on; 100R off; clamp on -> test to close kelvin clamp
 		inst()->setClampFS(sig(),true);
		CSCUtilImpl::DMD_wait(setupPar[input].waitTime);
		breakpoint(breakMsg, breakLevel);
		inst()->latchKelvinStatus(sig());
       		break;
	case 4:	// kelvin test still on; 100R off; clamp off -> test to open kelvin clamp
 		inst()->setClampFS(sig(),false);
		CSCUtilImpl::DMD_wait(setupPar[input].waitTime);
		breakpoint(breakMsg, breakLevel);
		inst()->latchKelvinStatus(sig());
       		break;
	case 5:	// test with topLevel function doKelvinTest, 100R on
 		inst()->setClampFS(sig(),false);
		inst()->setKelvinLink(sig(),false);
  		inst()->linkFS(sig());
		CSCUtilImpl::DMD_wait(setupPar[input].waitTime);
		breakpoint(breakMsg, breakLevel);
		inst()->doKelvinTest(sig());
// is identical to single calls of
//inst()->setKelvinLink(sig(),true);
//CSCUtilImpl::DMD_wait(1e-3);
//inst()->latchKelvinStatus(sig());
//inst()->setKelvinLink(sig(),false);
       		break;
	case 6:	// test kelvintest off after doKelvinTest for check open
		CSCUtilImpl::DMD_wait(setupPar[input].waitTime);
		breakpoint(breakMsg, breakLevel);
		inst()->latchKelvinStatus(sig());
       		break;
      	default: ;
   	}

 	for ( int i = 0; i < testNr ; i++ ) {

	   if (channel() != allChannels()) {
	   	inst()->getKelvin(sig(),0,res);
		readData = res;
		displayRegData( channel(),  testName ,  testNameflag, setupPar[input].resultName,  "", 0,  readData, setupPar[input].loLimit, 					setupPar[input].hiLimit, hdrFlag, 0);
	   }
	   else {
		for ( int ch = 0; ch < 16 ; ch++ )   {
			inst()->getKelvin(sig(ch),0,res);
			readData = res;
			displayRegData( ch,  testName ,  testNameflag, setupPar[input].resultName,  "", 0,  readData, setupPar[input].loLimit, 					setupPar[input].hiLimit, hdrFlag, 0);
			}	// read each channel
	  } // for i=0.. nr of tests
	}  // for
  }	// for all input parameter


   inst()->setKelvinLink(sig(),false);
   inst()->unlinkFS(sig());
   inst()->setClampFS(sig(),false);
   CSCUtilImpl::DMD_wait(0.5e-3);

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();
   return true;
}
















//  ***************************************************************************
//  ***************************************************************************
//  check all selftest voltages over selftestmux
//  measure over Channel ADC  -
//  run tests in parallel
//
//   not included:
//	force DAC voltage
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class stMuxTest2 : public VIS16Test
{
   public:
      stMuxTest2()
        : VIS16Test(50, "stMuxTest") {};

      virtual bool test();
};

static stMuxTest2 testStMux2;

bool stMuxTest2::test()
{
double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
long	sampleCount  = 10;
double	sampleFreq    = 100000;
double 	measVoltage = 0.0;
double	waitMeasureReady=0;
int	hdrFlag = 0;
int	testNameflag = 0;
int 	breakLevel = 5;
char	breakMsg[255];
char*	breakMsg1 = "ADC switched to StMux - ";
std::string	testName = "SelftestMux2";

  
//   enum CSCVIS16StMux {StMuxNone, StP3V3, StP2V5, StP1V8, StP1V2, StPCI_GND,
//                       StP72V, StP36V, StP24V, StN72V, StN36V, StN24V,
//                       StP15V0, StN15V0, StP6V0, StREF2V5, StSPCAL, StDAC_CH0,
//                       StN6V0_CH0_3, StN6V0_CH4_7, StN6V0_CH8_11,
//                       StN6V0_CH12_15, StREF3V0};
	
   struct  setup_t   { 	char*		resultgrpName;
   			char*		resultName;
			CSCVIS16StMux	stMuxInput;
			double		waitTime;	// waittime before measurment in s
			double		expectValue;
			char*		unit;
			double		fsRange;	//fsr Range for limit calculation
			double		fsrError;	//fsr error regarding fsrRange
			char*		breaktxt;
 		};
   

   const  setup_t   setupPar[]  =   {  
   	{"",  "ADC direct GND", 	StMuxNone, 		2e-3,	0.0, "mV", 1000.0, 	0.5, 	""	},
   	{"",  "StMux open", 		StMuxNone, 		5e-3,	0.0, "mV", 1000.0, 	1, 	""	},
   	{"",  "StP6V0", 		StP6V0,			2e-3,	6.0, "V", 	5.9, 	5, 	""	},
   	{"",  "StREF2V5", 		StREF2V5,		2e-3,	2.5, "V", 	2.5, 	2, 	""	},
   	{"",  "StSPCAL", 		StSPCAL,		2e-3,	0.0, "mV", 1000.0, 	0.5, 	""	},
   	{"",  "StN6V0_CH0_3", 		StN6V0_CH0_3,		2e-3,	-6.1, "V", 	6.1, 	5, 	""	},
   	{"",  "StN6V0_CH4_7", 		StN6V0_CH4_7,		2e-3,	-6.1, "V", 	6.1, 	5, 	""	},
   	{"",  "StN6V0_CH8_11", 		StN6V0_CH8_11,		2e-3,	-6.1, "V", 	6.1, 	5, 	""	},
   	{"",  "StN6V0_CH12_15", 	StN6V0_CH12_15,		2e-3,	-6.1, "V", 	6.1, 	5, 	""	},
   	{"",  "StP3V3", 		StP3V3,			2e-3,	3.42, "V", 	3.42, 	5, 	""	},
   	{"",  "StP2V5", 		StP2V5,			2e-3,	2.54, "V", 	2.54, 	5, 	""	},
   	{"",  "StP1V8", 		StP1V8,			2e-3,	1.88, "V", 	1.88, 	5, 	""	},
   	{"",  "StP1V2", 		StP1V2,			2e-3,	1.22, "V", 	1.22, 	5, 	""	},
   	{"",  "StPCI_GND", 		StPCI_GND,		2e-3,	0.0, "V", 	10.0, 	5, 	""	},
   	{"",  "StP72V", 		StP72V,			2e-3,	72, "V", 	72, 	5, 	""	},
   	{"",  "StN72V", 		StN72V,			2e-3,	-72, "V", 	-72, 	5, 	""	},
   	{"",  "StP36V", 		StP36V,			2e-3,	33.6, "V", 	33.6, 	5, 	""	},
   	{"",  "StN36V", 		StN36V,			2e-3,	-33.6, "V", 	-33.6, 	5, 	""	},
   	{"",  "StP24V", 		StP24V,			2e-3,	24.0, "V", 	24.0, 	5, 	""	},
   	{"",  "StN24V", 		StN24V,			2e-3,	-24.0, "V", 	-24.0, 	5, 	""	},
   	{"",  "StP15V0", 		StP15V0,		2e-3,	15.0, "V", 	15.0, 	5, 	""	},
   	{"",  "StN15V0", 		StN15V0,		2e-3,	-15.0, "V", 	-15.0, 	5, 	""	},
   	{"",  "StREF3V0", 		StREF3V0,		2e-3,	3.0, "V", 	3.0, 	2, 	""	},
   	{"",  "StMux open", 		StMuxNone, 		10e-3,	0.0, "mV", 1000.0, 	5, 	""	}
	};		
				 
  
   

   dispTestHeader(channel(), 50, "stMuxTest - Test all Selftestvoltages parallel");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );


   inst()->setMeasMode(sig(), ST_MUX);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);

   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);

   inst()->setExtMeasTrigger(sig(), T_Soft);
   waitms(1);

	// --------------------------   measure direct Ground at ADC input							
   inst()->setMeasFilter(sig(), -1);			// set measfilter input to GND
   waitms(0.1);

   strcpy(breakMsg,breakMsg1);
   strcat(breakMsg,setupPar[0].resultName);
   measVoltage = triggerAndMeasure(breakMsg,  breakLevel, sig(), setupPar[0].waitTime , waitMeasureReady);
   if (channel() != allChannels()) {		// single channel
	   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	   measVoltage = normToUnit ( setupPar[0].unit, measVoltage);
	   displayDcData(channel(), testName, testNameflag, setupPar[0].resultName, setupPar[0].unit, 3,
	   		setupPar[0].expectValue, measVoltage,
		   	100,100,0,0,1, setupPar[0].fsrError, setupPar[0].fsRange, hdrFlag, 0);
   }
   else {
   	for ( int ch = 0; ch < 15 ; ch++ )   {	// all 16 channels
 		inst()->getMeasuredValue( sig(ch),0,measVoltage);
		measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	        measVoltage = normToUnit ( setupPar[0].unit, measVoltage);
	   	displayDcData(ch, testName, testNameflag, setupPar[0].resultName, setupPar[0].unit, 3,
			setupPar[0].expectValue, measVoltage,
			100,100,0,0,1, setupPar[0].fsrError, setupPar[0].fsRange, hdrFlag, 0);
		}	// read each channel
   }

   inst()->setMeasFilter(sig(), measFilter);
   
   for ( int input = 1; input < 24 ; input++ )   {
   
      	strcpy(breakMsg,breakMsg1);
   	strcat(breakMsg,setupPar[input].resultName);

   	inst()->setStMux(module(), slot(), setupPar[input].stMuxInput);

	measVoltage = triggerAndMeasure(breakMsg,  breakLevel, sig(), setupPar[input].waitTime , waitMeasureReady);

	if (channel() != allChannels()) {
		measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
		measVoltage = normToUnit ( setupPar[input].unit, measVoltage);

		displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
			setupPar[input].expectValue, measVoltage,
			100,100,0,0,1, setupPar[input].fsrError, setupPar[input].fsRange, hdrFlag, 0);
	}
	else {
   	     for ( int ch = 0; ch < 16 ; ch++ )   {
 		     inst()->getMeasuredValue( sig(ch),0,measVoltage);
		     measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	     	     measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
	   	     displayDcData( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
		     		setupPar[input].expectValue, measVoltage,
				100,100,0,0,1, setupPar[input].fsrError, setupPar[input].fsRange, hdrFlag, 0);
		     }	// read each channel
	}
  }	// for all inputs
   
      
   inst()->setStMux(module(), slot(), StMuxNone);

   setdown();

   return true;
}




//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Voltage with onboard ADC
//
//  V-Range   2V, 6V, 20V,  60V
//  I-Range fix  30mA
//
//  measure with Single Measurement
//
//  changes;   sampleFrq to 100kHz,  filter


//  ***************************************************************************
//  ***************************************************************************
// testStart
class VITestMeasureTestParallelSingle : public VIS16Test
{
   public:
      VITestMeasureTestParallelSingle()
        : VIS16Test(60, "VITestMeasureTestParallelSingle") {};

      virtual bool test();
};


static VITestMeasureTestParallelSingle testVITestMeasureTestParallelSingle;


bool VITestMeasureTestParallelSingle::test()
{
   long 	shortForceSense = 1;	
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	nClamp = -0.020;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		sampleCount  = 1;		// single measurement
   double	sampleFreq  = 100000;		// in Hz
   double	maxFsrError;
   double	waitMeasureReady =0;
   long		testNr	= 1;			// number of  measurements per voltage
   double 	measVoltage = 0.0;

   int		hdrFlag = 0;
   int		testNameflag = 0;
   int 		breakLevel = 5;
   char		breakMsg[255];
   char*	breakMsg1 = "ForceVoltage - meas with ADC single - ";
   std::string 	testName = "ForceV measSingle";

   
   struct  setup_t   { 	char*		resultgrpName;
   			char*		resultName;
			double		voltage;
			double		vRange;
			double		waitTime;	// waittime before measurement in s
			double		expectValue;
			char*		unit;
			double		fsRange;	//fsr Range for limit calculation
			double		fsrError;	//fsr error regarding fsrRange
			double		fsrErrorInt;	//fsr error regarding fsrRange
			char*		breaktxt;
 		};

  //		resultname			volt, 	VR	wait, 	expect, unit, FSR, 	error,	errorInt,	message

   const  setup_t   setupPar[]  =   {
   	{"",  "V= +2.0V  VR= 2V IR=30mA", 	2.0,	2.0,	10e-3,	2.0,	"V",	4.0,	0.2,	0.1, 	""	},
  	{"",  "V= +1.0V  VR= 2V IR=30mA", 	1.0,	2.0,	10e-3,	1.0,	"V",	4.0,	0.2,	0.1, 	""	},
  	{"",  "V= +0.0V  VR= 2V IR=30mA", 	0.0,	2.0,	10e-3,	0.0,	"mV",4000.0,	0.2,	0.1, 	""	},
   	{"",  "V= -1.0V  VR= 2V IR=30mA", 	-1.0,	2.0,	10e-3,	-1.0,	"V",	4.0,	0.2,	0.1, 	""	},
   	{"",  "V= -2.0V  VR= 2V IR=30mA", 	-2.0,	2.0,	10e-3,	-2.0,	"V",	4.0,	0.2,	0.1, 	""	},

   	{"",  "V= +6.0V  VR= 6V IR=30mA", 	6.0,	6.0,	10e-3,	6.0,	"V",	12.0,	0.2,	0.1, 	""	},
    	{"",  "V= +5.0V  VR= 6V IR=30mA", 	5.0,	6.0,	10e-3,	5.0,	"V",	12.0,	0.2,	0.1, 	""	},
  	{"",  "V= +0.0V  VR= 6V IR=30mA", 	0.0,	6.0,	10e-3,	0.0,	"mV",12000.0,	0.2,	0.1, 	""	},
   	{"",  "V= -5.0V  VR= 6V IR=30mA", 	-5.0,	6.0,	10e-3,	-5.0,	"V",	12.0,	0.2,	0.1, 	""	},
    	{"",  "V= -6.0V  VR= 6V IR=30mA", 	-6.0,	6.0,	10e-3,	-6.0,	"V",	12.0,	0.2,	0.1, 	""	},

   	{"",  "V=+20.0V  VR=20V IR=30mA", 	20.0,	20.0,	10e-3,	20.0,	"V",	40.0,	0.2,	0.1, 	""	},
    	{"",  "V=+19.0V  VR=20V IR=30mA", 	19.0,	20.0,	10e-3,	19.0,	"V",	40.0,	0.2,	0.1, 	""	},
 	{"",  "V= +0.0V  VR=20V IR=30mA", 	0.0,	20.0,	10e-3,	0.0,	"mV",40000.0,	0.2,	0.1, 	""	},
    	{"",  "V=-19.0V  VR=20V IR=30mA", 	-19.0,	20.0,	10e-3,	-19.0,	"V",	40.0,	0.2,	0.1, 	""	},
  	{"",  "V=-20.0V  VR=20V IR=30mA", 	-20.0,	20.0,	10e-3,	-20.0,	"V",	40.0,	0.2,	0.1, 	""	},

   	{"",  "V=+60.0V  VR=60V IR=30mA", 	60.0,	60.0,	10e-3,	60.0,	"V",	120.0,	0.2,	0.1, 	""	},
   	{"",  "V=+55.0V  VR=60V IR=30mA", 	55.0,	60.0,	10e-3,	55.0,	"V",	120.0,	0.2,	0.1, 	""	},
   	{"",  "V= +0.0V  VR=60V IR=30mA", 	0.0,	60.0,	10e-3,	0.0,	"mV",120000.0,	0.2,	0.1, 	""	},
   	{"",  "V=-55.0V  VR=60V IR=30mA", 	-55.0,	60.0,	10e-3,	-55.0,	"V",	120.0,	0.2,	0.1, 	""	},
  	{"",  "V=-60.0V  VR=60V IR=30mA", 	-60.0,	60.0,	10e-3,	-60.0,	"V",	120.0,	0.2,	0.1, 	""	}
	};


   dispTestHeader(channel(), 60, "VITestMeasureTestSingle - Force Voltage & parallel Measure Voltage");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   if (shortForceSense==1)
    	inst()->linkFS(sig());
	else    inst()->unlinkFS(sig());

   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);

   inst()->setVForce(sig(), 2, 0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   waitms(5);
   inst()->setVIGates(sig(), On, On);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);
   inst()->setExtMeasTrigger(sig(), T_Soft);


   for ( int input = 0; input < 20 ; input++ ) {		// loop over all voltages and ranges

	strcpy(breakMsg,breakMsg1);
	strcat(breakMsg,setupPar[input].resultName);

   	inst()->setVForce(sig(), setupPar[input].vRange, setupPar[input].voltage);

 	for ( int i = 0; i < testNr ; i++ ) {

	   measVoltage = triggerAndMeasure(breakMsg,  breakLevel, sig(), setupPar[input].waitTime , waitMeasureReady);
	   maxFsrError = setupPar[input].fsrError;			// temp later with internal error

	   if (channel() != allChannels()) {
		   measVoltage = normToUnit ( setupPar[input].unit, measVoltage);

		   displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
			   setupPar[input].expectValue, measVoltage,
			   100,100,0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
	   }
	   else {
   		for ( int ch = 0; ch < 16 ; ch++ )   {
 			inst()->getMeasuredValue( sig(ch),0,measVoltage);
			measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	     		measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
	   		displayDcData( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
		     		   setupPar[input].expectValue, measVoltage,
				   100,100,0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
			}	// read each channel
	  } // for i=0.. nr of tests
	}  // for
  }	// for all input parameter


   gateOffVMode(sig());
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());



   setdown();
   return true;
}





//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Voltage with onboard ADC
//
//  V-Range   2V, 6V, 20V,  60V
//  I-R000ange fix  30mA
//
//  measure with Single Measurement
//
//  changes;   sampleFrq to 100kHz,  filter


//  ***************************************************************************
//  ***************************************************************************
// test000Start
class VITestMeasureTestParallelMultiple : public VIS16Test
{
   public:
      VITestMeasureTestParallelMultiple()
        : VIS16Test(61, "VITestMeasureTestParallelMultiple") {};

      virtual bool test();
};


static VITestMeasureTestParallelMultiple testVITestMeasureTestParallelMultiple;


bool VITestMeasureTestParallelMultiple::test()
{
   long 	shortForceSense = 1;
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	nClamp = -0.020;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		sampleCount  = 10;		// single measurement
   double	sampleFreq  = 100000;		// in Hz
   double	maxFsrError;
   double	waitMeasureReady =0;
   long		testNr	= 1;			// number of  measurements per voltage
   double 	measVoltage = 0.0;

   int		hdrFlag = 0;
   int		testNameflag = 0;
   int 		breakLevel = 5;
   char		breakMsg[255];
   char*	breakMsg1 = "ForceVoltage - meas with ADC multiple - ";
   std::string 	testName = "V measMultiple";

   
   struct  setup_t   { 	char*		resultgrpName;
   			char*		resultName;
			double		voltage;
			double		vRange;
			double		waitTime;	// waittime before measurement in s
			double		expectValue;
			char*		unit;
			double		fsRange;	//fsr Range for limit calculation
			double		fsrError;	//fsr error regarding fsrRange
			double		fsrErrorInt;	//fsr error regarding fsrRange
			char*		breaktxt;
 		};

  //		resultname			volt, 	VR	wait, 	expect, unit, FSR, 	error,	errorInt,	message

   const  setup_t   setupPar[]  =   {
 	{"",  "V= +2.0V  VR= 2V IR=30mA", 	2.0,	2.0,	10e-3,	2.0,	"V",	4.0,	0.2,	0.1, 	""	},
  	{"",  "V= +1.0V  VR= 2V IR=30mA", 	1.0,	2.0,	10e-3,	1.0,	"V",	4.0,	0.2,	0.1, 	""	},
  	{"",  "V= +0.0V  VR= 2V IR=30mA", 	0.0,	2.0,	10e-3,	0.0,	"mV",4000.0,	0.2,	0.1, 	""	},
   	{"",  "V= -1.0V  VR= 2V IR=30mA", 	-1.0,	2.0,	10e-3,	-1.0,	"V",	4.0,	0.2,	0.1, 	""	},
   	{"",  "V= -2.0V  VR= 2V IR=30mA", 	-2.0,	2.0,	10e-3,	-2.0,	"V",	4.0,	0.2,	0.1, 	""	},

   	{"",  "V= +6.0V  VR= 6V IR=30mA", 	6.0,	6.0,	10e-3,	6.0,	"V",	12.0,	0.2,	0.1, 	""	},
    	{"",  "V= +5.0V  VR= 6V IR=30mA", 	5.0,	6.0,	10e-3,	5.0,	"V",	12.0,	0.2,	0.1, 	""	},
  	{"",  "V= +0.0V  VR= 6V IR=30mA", 	0.0,	6.0,	10e-3,	0.0,	"mV",12000.0,	0.2,	0.1, 	""	},
   	{"",  "V= -5.0V  VR= 6V IR=30mA", 	-5.0,	6.0,	10e-3,	-5.0,	"V",	12.0,	0.2,	0.1, 	""	},
    	{"",  "V= -6.0V  VR= 6V IR=30mA", 	-6.0,	6.0,	10e-3,	-6.0,	"V",	12.0,	0.2,	0.1, 	""	},

   	{"",  "V=+20.0V  VR=20V IR=30mA", 	20.0,	20.0,	10e-3,	20.0,	"V",	40.0,	0.2,	0.1, 	""	},
    	{"",  "V=+19.0V  VR=20V IR=30mA", 	19.0,	20.0,	10e-3,	19.0,	"V",	40.0,	0.2,	0.1, 	""	},
 	{"",  "V= +0.0V  VR=20V IR=30mA", 	0.0,	20.0,	10e-3,	0.0,	"mV",40000.0,	0.2,	0.1, 	""	},
    	{"",  "V=-19.0V  VR=20V IR=30mA", 	-19.0,	20.0,	10e-3,	-19.0,	"V",	40.0,	0.2,	0.1, 	""	},
  	{"",  "V=-20.0V  VR=20V IR=30mA", 	-20.0,	20.0,	10e-3,	-20.0,	"V",	40.0,	0.2,	0.1, 	""	},

   	{"",  "V=+60.0V  VR=60V IR=30mA", 	60.0,	60.0,	10e-3,	60.0,	"V",	120.0,	0.2,	0.1, 	""	},
   	{"",  "V=+55.0V  VR=60V IR=30mA", 	55.0,	60.0,	10e-3,	55.0,	"V",	120.0,	0.2,	0.1, 	""	},
   	{"",  "V= +0.0V  VR=60V IR=30mA", 	0.0,	60.0,	10e-3,	0.0,	"mV",120000.0,	0.2,	0.1, 	""	},
   	{"",  "V=-55.0V  VR=60V IR=30mA", 	-55.0,	60.0,	10e-3,	-55.0,	"V",	120.0,	0.2,	0.1, 	""	},
  	{"",  "V=-60.0V  VR=60V IR=30mA", 	-60.0,	60.0,	10e-3,	-60.0,	"V",	120.0,	0.2,	0.1, 	""	}
	};


   dispTestHeader(channel(), 61, "VITestMeasureTestMultiple - Force Voltage & parallel Measure Voltage");

   setup();
//inst()->setMemoryConfiguration(sig(),4,1,1,2);	// set wavememory   !!!!!! temp
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   if (shortForceSense==1)
    	inst()->linkFS(sig());
	else    inst()->unlinkFS(sig());

   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);

   inst()->setVForce(sig(), 2, 0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   waitms(5);
   inst()->setVIGates(sig(), On, On);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);
   inst()->setExtMeasTrigger(sig(), T_Soft);


   for ( int input = 0; input < 20 ; input++ ) {		// loop over all voltages and ranges

	strcpy(breakMsg,breakMsg1);
	strcat(breakMsg,setupPar[input].resultName);

   	inst()->setVForce(sig(), setupPar[input].vRange, setupPar[input].voltage);

 	for ( int i = 0; i < testNr ; i++ ) {

	   measVoltage = triggerAndMeasure(breakMsg,  breakLevel, sig(), setupPar[input].waitTime , waitMeasureReady);
	   maxFsrError = setupPar[input].fsrError;			// temp later with internal error

	   if (channel() != allChannels()) {
		   measVoltage = normToUnit ( setupPar[input].unit, measVoltage);

		   displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
			   setupPar[input].expectValue, measVoltage,
			   100,100,0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
	   }
	   else {
   		for ( int ch = 0; ch < 16 ; ch++ )   {
 			inst()->getMeasuredValue( sig(ch),0,measVoltage);
			measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	     		measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
	   		displayDcData( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
		     		   setupPar[input].expectValue, measVoltage,
				   100,100,0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
			}	// read each channel
	  } // for i=0.. nr of tests
	}  // for
  }	// for all input parameter


   gateOffVMode(sig());
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());

   setdown();
   return true;
}





//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Voltage with onboard ADC
//
//  V-Range   2V, 6V, 20V,  60V
//  I-Range fix  30mA
//
//  measure with Single Measurement
//
//  changes;   sampleFrq to 100kHz,  filter


//  ***************************************************************************
//  ***************************************************************************
// testStart
class VITestMeasureTestParallelPeriod : public VIS16Test
{
   public:
      VITestMeasureTestParallelPeriod()
        : VIS16Test(62, "VITestMeasureTestParallelPeriodic") {};

      virtual bool test();
};


static VITestMeasureTestParallelPeriod testVITestMeasureTestParallelPeriod;


bool VITestMeasureTestParallelPeriod::test()
{
   long 	shortForceSense = 1;
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	nClamp = -0.020;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
//   long		sampleCount  = 10;		// single measurement
   long		periodCount  = 1;
   double	sampleFreq  = 100000;		// in Hz
   double	maxFsrError;
   double	waitMeasureReady =0;
   long		testNr	= 1;			// number of  measurements per voltage
   double 	measVoltage = 0.0;

   int		hdrFlag = 0;
   int		testNameflag = 0;
   int 		breakLevel = 5;
   char		breakMsg[255];
   char*	breakMsg1 = "ForceVoltage - meas with ADC multiple - ";
   std::string	testName = "V measPeriod";

   
   struct  setup_t   { 	char*		resultgrpName;
   			char*		resultName;
			double		voltage;
			double		vRange;
			double		waitTime;	// waittime before measurement in s
			double		expectValue;
			char*		unit;
			double		fsRange;	//fsr Range for limit calculation
			double		fsrError;	//fsr error regarding fsrRange
			double		fsrErrorInt;	//fsr error regarding fsrRange
			char*		breaktxt;
 		};

  //		resultname			volt, 	VR	wait, 	expect, unit, FSR, 	error,	errorInt,	message

   const  setup_t   setupPar[]  =   {
 	{"",  "V= +2.0V  VR= 2V IR=30mA", 	2.0,	2.0,	10e-3,	2.0,	"V",	4.0,	0.2,	0.1, 	""	},
  	{"",  "V= +1.0V  VR= 2V IR=30mA", 	1.0,	2.0,	10e-3,	1.0,	"V",	4.0,	0.2,	0.1, 	""	},
  	{"",  "V= +0.0V  VR= 2V IR=30mA", 	0.0,	2.0,	10e-3,	0.0,	"mV",4000.0,	0.2,	0.1, 	""	},
   	{"",  "V= -1.0V  VR= 2V IR=30mA", 	-1.0,	2.0,	10e-3,	-1.0,	"V",	4.0,	0.2,	0.1, 	""	},
   	{"",  "V= -2.0V  VR= 2V IR=30mA", 	-2.0,	2.0,	10e-3,	-2.0,	"V",	4.0,	0.2,	0.1, 	""	},

   	{"",  "V= +6.0V  VR= 6V IR=30mA", 	6.0,	6.0,	10e-3,	6.0,	"V",	12.0,	0.2,	0.1, 	""	},
    	{"",  "V= +5.0V  VR= 6V IR=30mA", 	5.0,	6.0,	10e-3,	5.0,	"V",	12.0,	0.2,	0.1, 	""	},
  	{"",  "V= +0.0V  VR= 6V IR=30mA", 	0.0,	6.0,	10e-3,	0.0,	"mV",12000.0,	0.2,	0.1, 	""	},
   	{"",  "V= -5.0V  VR= 6V IR=30mA", 	-5.0,	6.0,	10e-3,	-5.0,	"V",	12.0,	0.2,	0.1, 	""	},
    	{"",  "V= -6.0V  VR= 6V IR=30mA", 	-6.0,	6.0,	10e-3,	-6.0,	"V",	12.0,	0.2,	0.1, 	""	},

   	{"",  "V=+20.0V  VR=20V IR=30mA", 	20.0,	20.0,	10e-3,	20.0,	"V",	40.0,	0.2,	0.1, 	""	},
    	{"",  "V=+19.0V  VR=20V IR=30mA", 	19.0,	20.0,	10e-3,	19.0,	"V",	40.0,	0.2,	0.1, 	""	},
 	{"",  "V= +0.0V  VR=20V IR=30mA", 	0.0,	20.0,	10e-3,	0.0,	"mV",40000.0,	0.2,	0.1, 	""	},
    	{"",  "V=-19.0V  VR=20V IR=30mA", 	-19.0,	20.0,	10e-3,	-19.0,	"V",	40.0,	0.2,	0.1, 	""	},
  	{"",  "V=-20.0V  VR=20V IR=30mA", 	-20.0,	20.0,	10e-3,	-20.0,	"V",	40.0,	0.2,	0.1, 	""	},

   	{"",  "V=+60.0V  VR=60V IR=30mA", 	60.0,	60.0,	10e-3,	60.0,	"V",	120.0,	0.2,	0.1, 	""	},
   	{"",  "V=+55.0V  VR=60V IR=30mA", 	55.0,	60.0,	10e-3,	55.0,	"V",	120.0,	0.2,	0.1, 	""	},
   	{"",  "V= +0.0V  VR=60V IR=30mA", 	0.0,	60.0,	10e-3,	0.0,	"mV",120000.0,	0.2,	0.1, 	""	},
   	{"",  "V=-55.0V  VR=60V IR=30mA", 	-55.0,	60.0,	10e-3,	-55.0,	"V",	120.0,	0.2,	0.1, 	""	},
  	{"",  "V=-60.0V  VR=60V IR=30mA", 	-60.0,	60.0,	10e-3,	-60.0,	"V",	120.0,	0.2,	0.1, 	""	}
	};


   dispTestHeader(channel(), 62, "VITestMeasureTestPeriod - Force Voltage & parallel Measure Voltage");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   if (shortForceSense==1)
    	inst()->linkFS(sig());
	else    inst()->unlinkFS(sig());

   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);

   inst()->setVForce(sig(), 2, 0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   waitms(5);
   inst()->setVIGates(sig(), On, On);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
//   inst()->setMultiple(sig(), sampleCount);
   inst()->setPeriods(sig(), periodCount);
   inst()->setExtMeasTrigger(sig(), T_Soft);


   for ( int input = 0; input < 20 ; input++ ) {		// loop over all voltages and ranges

	strcpy(breakMsg,breakMsg1);
	strcat(breakMsg,setupPar[input].resultName);

   	inst()->setVForce(sig(), setupPar[input].vRange, setupPar[input].voltage);

 	for ( int i = 0; i < testNr ; i++ ) {

	   measVoltage = triggerAndMeasure(breakMsg,  breakLevel, sig(), setupPar[input].waitTime , waitMeasureReady);
	   maxFsrError = setupPar[input].fsrError;			// temp later with internal error

	   if (channel() != allChannels()) {
		   measVoltage = normToUnit ( setupPar[input].unit, measVoltage);

		   displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
			   setupPar[input].expectValue, measVoltage,
			   100,100,0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
	   }
	   else {
   		for ( int ch = 0; ch < 16 ; ch++ )   {
 			inst()->getMeasuredValue( sig(ch),0,measVoltage);
			measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	     		measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
	   		displayDcData( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
		     		   setupPar[input].expectValue, measVoltage,
				   100,100,0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
			}	// read each channel
	  } // for i=0.. nr of tests
	}  // for
  }	// for all input parameter


   gateOffVMode(sig());
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());

   setdown();
   return true;
}









//  ***************************************************************************
//  check to switch source to cal-mux   - work with one channel
//  - force Voltage to calbus load and measure current
//
//  - 10MOhm,     2.90V-> 290nA			use 300nA Range
//  - 1MOhm,     290mV-> 290nA			use 300nA Range
//  - 1MOhm,    290mV -> 2.9uA  		  	 use 3uA Range
//  - 10kOhm,   2.9V -> 290uA  			use 300uA Range
//  - 100R,        2.9V -> 29mA  			use 30mA Range
// -  10R,	    1.5V -> 150mA  		  use 300mA Range
//
//  ***************************************************************************
// testStart
class calMuxTest_ForceVoltage : public VIS16Test
{
   public:
      calMuxTest_ForceVoltage()
        : VIS16Test(70, "calMuxTest_ForceVoltage") {};

      virtual bool test();
};

static calMuxTest_ForceVoltage testcalMuxTest_ForceVoltage;

bool calMuxTest_ForceVoltage::test()
{
   long		testNr	= 1;		// number of  measurements per setup
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   double 	measValue = 0.0;
   CSCVIS16StCalLoad	lastLoad = StLoadNone;

   double	absError = 0;
   double	waitTime = 0;
   int		hdrFlag = 0;
   int		testNameflag = 0;
   int 		breakLevel = 5;
   std::string	testName = "ForceV MeasI";

   struct  setup_t   { 	char*		resultName;
			double		voltage;
			double		vRange;
			double		current;
			double		iRange;
			CSCVIS16StCalLoad	load;	//   StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
			double		waitTime;	// waittime before measurement in s
			double		expectValue;
			char*		unit;
			double		sampleFreq;
			int		sampleCount;
			double		absError;	//fsr error regarding fsrRange
			double		absErrorInt;	//fsr error regarding fsrRange
 		};

  //	resultname		volt, 	VR, 	curr, CR, 	wait, expect, unit, frq, samplenr,	error,	errorInt,

   const  setup_t   setupPar[]  =   {
//   	 "                              "
{" 2.90V @10MOhm IR=300nA VR= 6V", 2.9,	6.0,	300e-9,	300e-9,	St10M,	50e-3,	290e-9,	"nA",100e3, 100,1.0,	1.0},
{"-2.90V @10MOhm IR=300nA VR= 6V",-2.9,	6.0,	300e-9,	300e-9,	St10M,	50e-3,-290e-9,	"nA",100e3, 100,1.0,	1.0},

{" 290mV @1MOhm  IR=300nA VR= 2V", 0.29,2.0,	300e-9,	300e-9,	St1M,	50e-3,	290e-9,	"nA",100e3, 100,1.0,	1.0},
{"-290mV @1MOhm  IR=300nA VR= 2V",-0.29,2.0,	300e-9,	300e-9,	St1M,	50e-3,-290e-9,	"nA",100e3, 100,1.0,	1.0},

{" 2.90V @1MOhm  IR=3uA   VR= 6V", 2.9,	6.0,	3e-6,	3e-6,	St1M,	20e-3,	2.9e-6,	"uA",100e3, 50,	1.0,	1.0},
{"-2.90V @1MOhm  IR=3uA   VR= 6V",-2.9,	6.0,	3e-6,	3e-6,	St1M,	20e-3,-2.9e-6,	"uA",100e3, 50,	1.0,	1.0},

{" 2.90V @10kOhm IR=300uA VR= 6V", 2.9,	6.0,	300E-6,	300E-6,	St10K,	10e-3,	290e-6,	"uA",100e3, 50,	1.0,	1.0},
{"-2.90V @10kOhm IR=300uA VR= 6V",-2.9,	6.0,	300E-6,	300E-6,	St10K,	10e-3,-290e-6,	"uA",100e3, 50,	1.0,	1.0},

{" 10.0V @10kOhm IR=3mA   VR=20V",10.0,20.0,	30E-3,	30E-3,	St10K,	5e-3,	1e-3,	"mA",100e3, 50,	1.0,	1.0},
{"-10.0V @10kOhm IR=3mA   VR=20V",-10.0,20.0,	30E-3,	30E-3,	St10K,	5e-3,	-1e-3,	"mA",100e3, 50,	1.0,	1.0},

{" 10.0V @10kOhm IR=30mA  VR=20V",20.0,20.0,	30E-3,	30E-3,	St10K,	10e-3,	2e-3,	"mA",100e3, 50,	1.0,	1.0},
{"-10.0V @10kOhm IR=30mA  VR=20V",-20.0,20.0,	30E-3,	30E-3,	St10K,	10e-3,	-2e-3,	"mA",100e3, 50,	1.0,	1.0},

{" 20.0V @10kOhm IR=30mA  VR=60V",20.0,60.0,	20E-3,	30E-3,	St10K,	10e-3,	2e-3,	"mA",100e3, 50,	1.0,	1.0},
{"-20.0V @10kOhm IR=30mA  VR=60V",-20.0,60.0,	20E-3,	30E-3,	St10K,	10e-3,	-2e-3,	"mA",100e3, 50,	1.0,	1.0},

{" 2.90V @1kOhm  IR=3mA   VR= 6V",2.8,6.0,	3E-3,	3E-3,	St1K,	5e-3,	2.8e-3,	"mA",100e3, 50,	1.0,	1.0},
{"-2.90V @1kOhm  IR=3mA   VR= 6V",-2.8,6.0,	3E-3,	3E-3,	St1K,	5e-3,	-2.8e-3,"mA",100e3, 50,	1.0,	1.0},

{" 2.90V @100Ohm IR=30mA  VR= 6V",2.8,6.0,	30E-3,	30E-3,	St100R,	10e-3,	28e-3,	"mA",100e3, 50,	1.0,	1.0},
{"-2.90V @100Ohm IR=30mA  VR= 6V",-2.8,6.0,	30E-3,	30E-3,	St100R,	10e-3,-28e-3,	"mA",100e3, 50,	1.0,	1.0},

{" 1.50V @10Ohm  IR=300mA VR= 6V",1.5,6.0,	300E-3,	300E-3,	St10R,	5e-3,	150e-3,	"mA",100e3, 50,	1.0,	1.0},
{"-1.50V @10Ohm  IR=300mA VR= 6V",-1.5,6.0,	300E-3,	300E-3,	St10R,	5e-3,-150e-3,	"mA",100e3, 50,	1.0,	1.0},

	};

   dispTestHeader(channel(), 70, "calMuxTest_ForceVoltage      force Voltage at different CAL Loads, measure Current");

   setup();

   inst()->setIClamp(sig(), 30e-3, 30e-3, -30e-3);
   inst()->setVForce(sig(), 6.0, 0);
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   waitms(5);

   inst()->setMeasMode(sig(), Current);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
//     inst()->setPeriods(sig(), 1);
   inst()->setExtMeasTrigger(sig(), T_Soft);

   inst()->setAGNDToCalBus(module(), slot(), true, true);	// connect calbus to AGND

   for ( int input = 0; input < 20 ; input++ ) {		// loop over all tests

	if (lastLoad != setupPar[input].load) {
		inst()->setCalibrationLoads(module(), slot(), setupPar[input].load);      // select load
					// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
		inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
		waitms(1);
	}
					// set voltage and current ranges
	inst()->setIClamp(sig(), setupPar[input].iRange, setupPar[input].current, -setupPar[input].current);
	inst()->setVForce(sig(), setupPar[input].vRange, setupPar[input].voltage);

//		for wave test
//	inst()->setSampleFrequency(sig(), 10e3);
//	inst()->setMultiple(sig(), 1000);
//	waitTime=0;

	inst()->setSampleFrequency(sig(), setupPar[input].sampleFreq);
	inst()->setMultiple(sig(), setupPar[input].sampleCount);
	waitTime = setupPar[input].waitTime;

	for ( int i = 0; i < testNr ; i++ ) {

	  measValue = VIonMeasureAndOff(setupPar[input].resultName,breakLevel, sig(), waitTime, 0);
	  measValue = normToUnit ( setupPar[input].unit, measValue);

	  absError = setupPar[input].absError;	// later also pr Limits
	  displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
		normToUnit ( setupPar[input].unit, setupPar[input].expectValue), measValue,
		100,100,0 , absError, 0,0,0, hdrFlag, 0);
	}  // for i
   }  // for input


// *******   open channel to calbus and cal Load   ******************
   inst()->setCalibrationLoads(module(), slot(), StLoadNone);
   inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
   inst()->setAGNDToCalBus(module(), slot(), false, false);		// open AGND from Calbus

   gateOffVMode(sig());
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();

   return true;
}




//  ***************************************************************************
//  check to switch source to cal-mux   - work with one channel
//  - force current to calbus load and measure voltage
//
//  - 1MOhm,   290nA  -> 290mV			use 300nA Range
//  - 1MOhm,   2.9uA  -> 2.9V		  	 use 3uA Range
//  - 10kOhm,  290uA  -> 2.9V			use 300uA Range
//  - 100R,       29mA   -> 2.9V			use 30mA Range
// -  10R,	   290/280mA  -> 2.9/2.8V		  use 300mA Range
//
//  ***************************************************************************
// testStart
class calMuxTest_ForceCurrent : public VIS16Test
{
   public:
      calMuxTest_ForceCurrent()
        : VIS16Test(80, "calMuxTest_ForceCurrent") {};

      virtual bool test();
};

static calMuxTest_ForceCurrent testcalMuxTest_ForceCurrent;

bool calMuxTest_ForceCurrent::test()
{

  long		testNr	= 1;		// number of  measurements per setup
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   double 	measValue = 0.0;
   CSCVIS16StCalLoad	lastLoad = StLoadNone;

   double	absError = 0;
   double	waitTime = 0;
   int		hdrFlag = 0;
   int		testNameflag = 0;
   int 		breakLevel = 5;
   std::string	testName = "ForceV MeasI";

   struct  setup_t   { 	char*		resultName;
			double		voltage;
			double		vRange;
			double		current;
			double		iRange;
			CSCVIS16StCalLoad	load;	//   StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
			double		waitTime;	// waittime before measurement in s
			double		expectValue;
			char*		unit;
			double		sampleFreq;
			int		sampleCount;
			double		absError;	//fsr error regarding fsrRange
			double		absErrorInt;	//fsr error regarding fsrRange
 		};

  //	resultname		volt, 	VR, 	curr, CR, 	wait, expect, unit, frq, samplenr,	error,	errorInt,

   const  setup_t   setupPar[]  =   {
//   	 "                              "
{" 290nA @10MOhm IR=300nA VR= 6V", 5.0,	6.0,	290e-9,	300e-9,	St10M,	50e-3,	2.9,	"V",100e3, 100,1.0,	1.0},
{"-290nA @10MOhm IR=300nA VR= 6V",-5.0,	6.0,	290e-9,	300e-9,	St10M,	50e-3,	-2.9,	"V",100e3, 100,1.0,	1.0},

{" 290nA @1MOhm  IR=300nA VR= 2V", 2.0,2.0,	290e-9,	300e-9,	St1M,	50e-3,	290e-3,	"mV",100e3, 100,1.0,	1.0},
{"-290nA @1MOhm  IR=300nA VR= 2V",-2.0,2.0,	290e-9,	300e-9,	St1M,	50e-3,-290e-3,	"mV",100e3, 100,1.0,	1.0},

{" 2.9uA @1MOhm  IR=3uA   VR= 6V", 5.0,	6.0,	2.9e-6,	3e-6,	St1M,	20e-3,	2.9,	"V",100e3, 50,	1.0,	1.0},
{"-2.9uA @1MOhm  IR=3uA   VR= 6V",-5.0,	6.0,	2.9e-6,	3e-6,	St1M,	20e-3,	-2.9,	"V",100e3, 50,	1.0,	1.0},

{" 290uA @10kOhm IR=300uA VR= 6V", 5.0,	6.0,	290E-6,	300E-6,	St10K,	10e-3,	2.9,	"V",100e3, 50,	1.0,	1.0},
{"-290uA @10kOhm IR=300uA VR= 6V",-5.0,	6.0,	290E-6,	300E-6,	St10K,	10e-3,	-2.9,	"V",100e3, 50,	1.0,	1.0},

{" 2.9mA @1kOhm  IR=3mA   VR= 6V",5.0,	6.0,	2.9E-3,	3E-3,	St1K,	5e-3,	2.9,	"V",100e3, 50,	1.0,	1.0},
{"-2.9mA @1kOhm  IR=3mA   VR= 6V",-5.0,	6.0,	2.9E-3,	3E-3,	St1K,	5e-3,	-2.9,	"V",100e3, 50,	1.0,	1.0},

{" 29mA  @100Ohm IR=30mA  VR= 6V",5.0,	6.0,	29E-3,	30E-3,	St100R,	10e-3,	2.9,	"V",100e3, 50,	1.0,	1.0},
{"-29mA  @100Ohm IR=30mA  VR= 6V",-5.0,	6.0,	29E-3,	30E-3,	St100R,	10e-3,	-2.9,	"V",100e3, 50,	1.0,	1.0},

{" 290mA @10Ohm  IR=300mA VR= 6V",5.0,	6.0,	290E-3,	300E-3,	St10R,	5e-3,	2.9,	"V",100e3, 50,	1.0,	1.0},
{"-290mA @10Ohm  IR=300mA VR= 6V",-5.0,	6.0,	290E-3,	300E-3,	St10R,	5e-3,	-2.9,	"V",100e3, 50,	1.0,	1.0},

	};

   dispTestHeader(channel(), 80, "calMuxTest_ForceCurrent      force Current at different CAL Loads, measure Voltage");

   setup();

   inst()->setIClamp(sig(), 30e-3, 30e-3, -30e-3);
   inst()->setVForce(sig(), 6.0, 0);
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   waitms(5);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
//     inst()->setPeriods(sig(), 1);
   inst()->setExtMeasTrigger(sig(), T_Soft);

   inst()->setAGNDToCalBus(module(), slot(), true, true);	// connect calbus to AGND

   for ( int input = 0; input < 14 ; input++ ) {		// loop over all tests

	if (lastLoad != setupPar[input].load) {
		inst()->setCalibrationLoads(module(), slot(), setupPar[input].load);      // select load
					// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
		inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
		waitms(1);
	}
					// set voltage and current ranges
	inst()->setIClamp(sig(), setupPar[input].iRange, setupPar[input].current, -setupPar[input].current);
	inst()->setVForce(sig(), setupPar[input].vRange, setupPar[input].voltage);

//		for wave test
//	inst()->setSampleFrequency(sig(), 10e3);
//	inst()->setMultiple(sig(), 1000);
//	waitTime=0;

	inst()->setSampleFrequency(sig(), setupPar[input].sampleFreq);
	inst()->setMultiple(sig(), setupPar[input].sampleCount);
	waitTime = setupPar[input].waitTime;

	for ( int i = 0; i < testNr ; i++ ) {

	  measValue = VIonMeasureAndOff(setupPar[input].resultName,breakLevel, sig(), waitTime, 0);
	  measValue = normToUnit ( setupPar[input].unit, measValue);

	  absError = setupPar[input].absError;	// later also pr Limits
	  displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
		normToUnit ( setupPar[input].unit, setupPar[input].expectValue), measValue,
		100,100,0 , absError, 0,0,0, hdrFlag, 0);
	}  // for i
   }  // for input


// *******   open channel to calbus and cal Load   ******************
   inst()->setCalibrationLoads(module(), slot(), StLoadNone);
   inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
   inst()->setAGNDToCalBus(module(), slot(), false, false);		// open AGND from Calbus

   gateOffVMode(sig());
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();

   return true;
}






//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Voltage with onboard ADC in pulsed mode
//
//  V-Range  6V
//  I-Range fix  30mA
//
//  measure with pulsed Measurement
//  ***************************************************************************
//  ***************************************************************************
// testStart
class TestParallelVpulsed : public VIS16Test
{
   public:
      TestParallelVpulsed()
        : VIS16Test(90, "TestParallelVpulsed") {};

      virtual bool test();
};


static TestParallelVpulsed testTestParallelVpulsed;


bool TestParallelVpulsed::test()
{
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	nClamp = -0.020;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		sampleCount  = 1;
   double	sampleFreq  = 20000;		// in kHz
   //double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation

    double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;   // s
    double expectResult = 0.0;
    double vgtDelay = 0;
    double vgtPulse = 0;
    double igtDelay = 0;
    double igtPulse = 0;
    double measDelay =0;

  struct  setup_t   { 	char*		resultName;
			double		measDelay;	// delaytime for measurement
			double		LL;
			double		UL;
			char*		unit;
 		};

  const  setup_t   setupPar[]  =   {
 	{"5V Pulse  before Pulse", 	0.7e-3,	-25.0,	25.0,	"mV"},
  	{"5V Pulse  mid    Pulse", 	1.5e-3,	4.930,	5.030,	"V"},
  	{"5V Pulse  after  Pulse", 	3.4e-3,	-25.0,	25.0,	"mV"},
	};

   long		testNr	= 3;		// number of  measurements per voltage
   double 	measVoltage = 0.0;
   int		hdrFlag = 0;
   int		testNameflag = 0;
   std::string 	testName = "VPulse Timer";


   dispTestHeader(channel(), 90, "TestParallelVpulse - Force Voltage & Measure Voltage");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   double vRange = 6.0;
   double voltage = 0;
   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   CSCUtilImpl::DMD_wait(5e-3);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);

   inst()->linkFS(sig());			// short internal force & sense
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), VeryFast);
									// set all to pulsed and delayed mode
   inst()->setVIGates(sig(), Timer, Timer);
   inst()->setExtMeasTrigger(sig(), T_Soft);

// ******************** Prepare Single Test  **************

					// select voltage, current and ranges
    //   t0_____|_________________________
    //   vgt   _______|-------------|___          identical output pulse
    //   igt   _____|-------------------|______
    //   meas1   ___|_____________________________   measure before pulse
    //   meas2   ________|____________________   measure mid of pulse
    //   meas3   ________________|_________   measure after pulse


    voltage=5; vRange=6;  pClamp=  25E-3; nClamp=-25E-3 ; iRange=30E-3;
    expectResult=(5);	      measDelay = 2e-3;
    vgtDelay = 1e-3;  vgtPulse = 2e-3;
    igtDelay = 0.5e-3;  igtPulse = 3e-3;
    waitMeasureReady = 10e-3+measDelay + (sampleCount * (1/sampleFreq)) ;   // s

    inst()->setIClamp(sig(), iRange, pClamp, nClamp);
    inst()->setVForce(sig(), vRange, voltage);
    inst()->setDelay(sig(), measDelay);
    inst()->setVGateTimer(sig(), vgtDelay, vgtPulse,T_Soft);
    inst()->setIGateTimer(sig(), igtDelay, igtPulse,T_Soft);


			// open source and measure voltage
  for ( int i = 0; i < testNr ; i++ )   {

     for ( int input = 0; input < 3 ; input++ ) {		// loop over all tests

        expectResult=(0);	      measDelay = 0.7e-3;	// before pulse
	inst()->setDelay(sig(), setupPar[input].measDelay);
    	measVoltage = triggerAndMeasure(setupPar[input].resultName, 5, sig(), 0.0, waitMeasureReady);

	if (channel() != allChannels()) {
		measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
		displayDcDataAbslimit( channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
				measVoltage, setupPar[input].LL, setupPar[input].UL, hdrFlag, 0);
	}
	else {
		for ( int ch = 0; ch < 16 ; ch++ )   {
			inst()->getMeasuredValue( sig(ch),0,measVoltage);
			measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
			displayDcDataAbslimit( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
					measVoltage, setupPar[input].LL, setupPar[input].UL, hdrFlag, 0);
			}	// read each channel
		}
	waitms(25);
  	}  // for input

	if ((BREAK==1) or (BREAK==2) or (BREAK==3))	{			// sample whole pulse and read sample RAM
   		inst()->setMultiple(sig(), 80);		// 4ms at 20kHz
		inst()->setDelay(sig(), 0.0);
    		measVoltage = triggerAndMeasure("", 6, sig(), 0.0, 4e-3);
		inst()->setMultiple(sig(), sampleCount);
		waitms(2);
		}

   }   // for testNr

   inst()->setDelay(sig(), 0.0);
   inst()->setExtMeasTrigger(sig(), T_Soft);
   gateOffVMode(sig());
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());			// short internal force & sense

   setdown();
   return result();
}









//  ***************************************************************************
//  ***************************************************************************
//  Check slewrate/settlingtime with onboard ADC
//   Force Voltage and Measure Voltage with onboard ADC in pulsed mode
//
//
//  I-Range fix  30mA
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class TestMeasureSlewRateParallel : public VIS16Test
{
   public:
      TestMeasureSlewRateParallel()
        : VIS16Test(100, "TestMeasureSlewRateParallel") {};

      virtual bool test();
};


static TestMeasureSlewRateParallel testTestMeasureSlewRateParallel;


bool TestMeasureSlewRateParallel::test()
{
struct  setup_t  {
		double		vRange;
		double		sampleFreq;
		CSCVIS16Timing  slewRate;
		CSCVIS16Timing  settlingTime;
		double		pulseTime;
		double		expectValue;
		char*		unit;
		double		fsRange;	//fsr Range for limit calculation
		double		fsrError;	//fsr error regarding fsrRange
		double		fsrErrorInt;	//fsr error regarding fsrRange
		char*		resultName;
		};

      const setup_t   setupPar[]  =   {
      // VRange, frq,  slewr,  settlingt	pulseT,  expect, unit, FSR, error,	errorInt, resultname
{2.0, 	250e3,	Fast,  	VeryFast,	0.5e-3,	1.98,	"V",4.0,  3.0,	0.0,"VR=2V,   SR=Fast  ST=VeryFast"},
{2.0,	250e3,	Fast,  	 Fast,		0.5e-3,	1.96,	"V",4.0,  3.0,	0.0,"VR=2V,   SR=Fast  ST=Fast"},
{2.0, 	250e3,	Fast,  	 Slow,		1e-3,	1.91,	"V",4.0,  3.0,	0.0,"VR=2V,   SR=Fast  ST=Slow"},
{2.0,	250e3,	Fast,  	 VerySlow,	1.5e-3,	1.40,	"V",4.0,  3.0,	0.0,"VR=2V,   SR=Fast  ST=VerySlow"},
{2.0,	250e3,	Slow,  	 VeryFast,	0.5e-3,	1.91,	"V",4.0,  3.0,	0.0,"VR=2V,   SR=Slow  ST=VeryFast"},
{2.0,	250e3,	Slow,  	 Fast,		0.5e-3,	1.80,	"V",4.0,  3.0,	0.0,"VR=2V,   SR=Slow  ST=Fast"},
{2.0,	250e3,	Slow,  	 Slow,		1e-3,	1.57,	"V",4.0,  3.0,	0.0,"VR=2V,   SR=Slow  ST=Slow"},
{2.0,	250e3,	Slow,  	 VerySlow,	2e-3,	0.65,	"V",4.0,  3.0,	0.0,"VR=2V,   SR=Slow  ST=VerySlow"},

{6.0, 	250e3,	Fast,  	VeryFast,	0.5e-3,	5.98,	"V",12.0, 3.0,	0.0,"VR=6V,   SR=Fast  ST=VeryFast"},
{6.0,	250e3,	Fast,  	 Fast,		0.5e-3,	5.74,	"V",12.0, 3.0,	0.0,"VR=6V,   SR=Fast  ST=Fast"},
{6.0, 	250e3,	Fast,  	 Slow,		1e-3,	5.17,	"V",12.0, 3.0,	0.0,"VR=6V,   SR=Fast  ST=Slow"},
{6.0,	250e3,	Fast,  	 VerySlow,	3e-3,	2.38,	"V",12.0, 3.0,	0.0,"VR=6V,   SR=Fast  ST=VerySlow"},
{6.0,	250e3,	Slow,  	 VeryFast,	0.5e-3,	5.91,	"V",12.0, 3.0,	0.0,"VR=6V,   SR=Slow  ST=VeryFast"},
{6.0,	250e3,	Slow,  	 Fast,		1.5e-3,	4.78,	"V",12.0, 3.0,	0.0,"VR=6V,   SR=Slow  ST=Fast"},
{6.0,	250e3,	Slow,  	 Slow,		2e-3,	3.16,	"V",12.0, 3.0,	0.0,"VR=6V,   SR=Slow  ST=Slow"},
{6.0,	250e3,	Slow,  	 VerySlow,	5e-3,	0.85,	"V",12.0, 3.0,	0.0,"VR=6V,   SR=Slow  ST=VerySlow"},

{20.0, 	250e3,	Fast,  	VeryFast,	0.5e-3,	19.97,	"V",40.0, 3.0,	0.0,"VR=20V,  SR=Fast  ST=VeryFast"},
{20.0,	250e3,	Fast,  	 Fast,		1e-3,	16.18,	"V",40.0, 3.0,	0.0,"VR=20V,  SR=Fast  ST=Fast"},
{20.0, 	250e3,	Fast,  	 Slow,		2e-3,	11.18,	"V",40.0, 3.0,	0.0,"VR=20V,  SR=Fast  ST=Slow"},
{20.0,	250e3,	Fast,  	 VerySlow,	10e-3,	3.04,	"V",40.0, 3.0,	0.0,"VR=20V,  SR=Fast  ST=VerySlow"},
{20.0,	250e3,	Slow,  	 VeryFast,	0.5e-3,	19.95,	"V",40.0, 3.0,	0.0,"VR=20V,  SR=Slow  ST=VeryFast"},
{20.0,	250e3,	Slow,  	 Fast,		1e-3,	8.73,	"V",40.0, 3.0,	0.0,"VR=20V,  SR=Slow  ST=Fast"},
{20.0,	250e3,	Slow,  	 Slow,		3e-3,	4.39,	"V",40.0, 3.0,	0.0,"VR=20V,  SR=Slow  ST=Slow"},
{20.0,	250e3,	Slow,  	 VerySlow,	15e-3,	0.90,	"V",40.0, 3.0,	0.0,"VR=20V,  SR=Slow  ST=VerySlow"},

{60.0, 	250e3,	Fast,  	VeryFast,	0.5e-3,	56.1,	"V",120.0,3.0,	0.0,"VR=60V,  SR=Fast  ST=VeryFast"},
{60.0,	250e3,	Fast,  	 Fast,		3e-3,	25.3 ,	"V",120.0,3.0,	0.0,"VR=60V,  SR=Fast  ST=Fast"},
{60.0, 	250e3,	Fast,  	 Slow,		5e-3,	14.2,	"V",120.0,3.0,	0.0,"VR=60V,  SR=Fast  ST=Slow"},
{60.0,	250e3,	Fast,  	 VerySlow,	30e-3,	3.1,	"V",120.0,3.0,	0.0,"VR=60V,  SR=Fast  ST=VerySlow"},
{60.0,	250e3,	Slow,  	 VeryFast,	1.5e-3,	42.3 ,	"V",120.0,3.0,	0.0,"VR=60V,  SR=Slow  ST=VeryFast"},
{60.0,	250e3,	Slow,  	 Fast,		4e-3,	8.76 ,	"V",120.0,3.0,	0.0,"VR=60V,  SR=Slow  ST=Fast"},
{60.0,	250e3,	Slow,  	 Slow,		10e-3,	4.3 ,	"V",120.0,3.0,	0.0,"VR=60V,  SR=Slow  ST=Slow"},
{60.0,	250e3,	Slow,  	 VerySlow,	40e-3,	0.8 ,	"V",120.0,3.0,	0.0,"VR=60V,  SR=Slow  ST=VerySlow"},
                     };

double vgtDelay = 0;
double vgtPulse = 0;
double igtDelay = 0;
double igtPulse = 0;

double 	iRange = 0.030;
double	vRange =0;
double 	pClamp = 0.0250;
double	nClamp = -0.020;
double	measFilter	= 0.0;		//   open filter
long	sampleCount  	= 2;
double	sampleFreq 	= 0;		// only for display waves
double	maxFsrError 	= 0;
int	testNr = 1;	// nr of measurements per setup  - normal 1   !!!!!!!!!!  temp

double	waitMeasureReady = 0;   // s
double 	measVoltage = 0.0;

int	hdrFlag = 0;
int	testNameflag = 0;
int 	breakLevel = 5;
char	breakMsg[255];
char*	breakMsg1 = "Slewratetest at rising Edge : ";
std::string 	testName = "Slewrate";


   dispTestHeader(channel(), 100, "Test Slewrates Parallel");

   inst()->linkFS(sig());			// short internal force & sense
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), 2, 0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   waitms(5);
   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0);
									// set all to pulsed and delayed mode

					// select voltage, current and ranges
    //   t0_______|_________________________
    //   vgt   _______|-------------|___          identical output pulse
    //   igt   _____|----------------------|______
    //   meas1  __|_____________________________   start measurement for whole pulse


   inst()->setVIGates(sig(), Timer, Timer);
   inst()->setExtMeasTrigger(sig(), T_Soft);

// ******************** Prepare Single Test  **************
   vgtDelay = 0.5e-3;
   igtDelay = 0;
   inst()->setDelay(sig(), 0.75e-3);

   for ( int input = 0; input < 32; input++ )				  // test for all slewrates & settlingtimes
        {
	vRange = setupPar[input].vRange;

	vgtPulse = setupPar[input].pulseTime;
	igtPulse = igtDelay + vgtDelay + vgtPulse +  vgtPulse;
	waitMeasureReady = igtPulse;   // s

	sampleFreq = setupPar[input].sampleFreq;
	if ((BREAK==2) or (BREAK==3)) {		// to sample and display the whole wave - only for debug
		sampleCount = static_cast<long>( igtPulse / (1/sampleFreq));
		if (sampleCount>1023) {
			sampleCount=1023;
			sampleFreq = (sampleCount/igtPulse);
		}
		if (sampleCount<1) sampleCount=1;
		inst()->setDelay(sig(), 0);
	}
   	inst()->setSampleFrequency(sig(), sampleFreq);
   	inst()->setMultiple(sig(), sampleCount);

	strcpy(breakMsg,breakMsg1);
	strcat(breakMsg,setupPar[input].resultName);

	inst()->setVForce(sig(), vRange, vRange);

	inst()->setVGateTimer(sig(), vgtDelay, vgtPulse,T_Soft);
	inst()->setIGateTimer(sig(), igtDelay, igtPulse,T_Soft);

	inst()->setSlewRate(sig(), setupPar[input].slewRate);
	inst()->setSettlingTime(sig(), setupPar[input].settlingTime);

	maxFsrError = setupPar[input].fsrError;			// temp later with internal error

	for ( int i = 0; i < testNr ; i++ ) {

	   measVoltage = triggerAndMeasure(breakMsg,  breakLevel, sig(), 0 , waitMeasureReady);

	   if (channel() != allChannels()) {
         measVoltage = normToUnit ( setupPar[input].unit, measVoltage);

         displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
            setupPar[input].expectValue, measVoltage,
            100,100,0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
	   }
	   else {
         for ( int ch = 0; ch < 16 ; ch++ )   {
         inst()->getMeasuredValue( sig(ch),0,measVoltage);
            measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
            displayDcData( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
                  setupPar[input].expectValue, measVoltage,
               100,100,0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
         }	// read each channel
		}
	  } // for i=0.. nr of tests
	}  // for input speed

   inst()->setDelay(sig(), 0.0);
   inst()->setExtMeasTrigger(sig(), T_Soft);
   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());			// short internal force & sense
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);

   setdown();
   return result();
}
// TestMeasureSlewRateParallel






//  ***************************************************************************
//  ***************************************************************************
//  Check slewrate/settlingtime with onboard TMU
//  Force a Voltage pulse at open load and read with onboard comperators the
//  risetime at 10/90%
//  calculate slewrate to V/us
//
//  I-Range fix  30mA / clamp 25mA
//
//  ***************************************************************************
//  ***************************************************************************
// testStart

#if 1
class TestMeasSlewRateTMU : public VIS16Test
{
   public:
      TestMeasSlewRateTMU()
        : VIS16Test(101, "TestMeasSlewRateTMU") {};

      virtual bool test();
};


static TestMeasSlewRateTMU testTestMeasSlewRateTMU;


bool TestMeasSlewRateTMU::test()
{
struct  setup_t  {
   double		vRange;
   double		sampleFreq;
   CSCVIS16Timing  slewRate;
   CSCVIS16Timing  settlingTime;
   double		pulseTime;
   double		expectValue;
   char*		   unit;
   double		ofsError;	//offset error for limit calculation
   double		rngError;	// error regarding value
   double		rngErrorInt;	// error regarding value - production intern
   char*		resultName;
   };

      const setup_t   setupPar[]  =   {
      // VRange, frq,  slewr,  settlingt	pulseT,  expect, unit, abserror, rngerror,	errorInt, resultname
{2.0,250e3,Fast,  VeryFast,   0.5e-3,  15.0,"V/ms",0.0,  10.0,	0.0,"VR=2V,   SR=Fast  ST=VeryFast"},
{2.0,250e3,Fast,  Fast,		   0.5e-3,  12.0,"V/ms",0.0,  10.0,	0.0,"VR=2V,   SR=Fast  ST=Fast"},
{2.0,250e3,Fast,  Slow,       1e-3,    9.6,"V/ms",0.0,  10.0,	0.0,"VR=2V,   SR=Fast  ST=Slow"},
{2.0,250e3,Fast,  VerySlow,	1.5e-3,  3.7,"V/ms",0.0,  10.0,	0.0,"VR=2V,   SR=Fast  ST=VerySlow"},
{2.0,250e3,Slow,  VeryFast,	0.5e-3,  9.1,"V/ms",0.0,  10.0,	0.0,"VR=2V,   SR=Slow  ST=VeryFast"},
{2.0,250e3,Slow,  Fast,		   0.5e-3,  7.4,"V/ms",0.0,  10.0,	0.0,"VR=2V,   SR=Slow  ST=Fast"},
{2.0,250e3,Slow,  Slow,		   1e-3,    6.0,"V/ms",0.0,  10.0,	0.0,"VR=2V,   SR=Slow  ST=Slow"},
{2.0,250e3,Slow,  VerySlow,	2e-3,    2.3,"V/ms",0.0,  10.0,	0.0,"VR=2V,   SR=Slow  ST=VerySlow"},

{6.0,250e3,Fast,  VeryFast,	0.5e-3,  54.0,"V/ms",0.0, 10.0,	0.0,"VR=6V,   SR=Fast  ST=VeryFast"},
{6.0,250e3,Fast,  Fast,		   0.5e-3,  29.0,"V/ms",0.0, 10.0,	0.0,"VR=6V,   SR=Fast  ST=Fast"},
{6.0,250e3,Fast,  Slow,		   1e-3,    18.2,"V/ms",0.0, 10.0,	0.0,"VR=6V,   SR=Fast  ST=Slow"},
{6.0,250e3,Fast,  VerySlow,	3e-3,    4.6,"V/ms",0.0, 10.0,	0.0,"VR=6V,   SR=Fast  ST=VerySlow"},
{6.0,250e3,Slow,  VeryFast,	0.5e-3,  33.6,"V/ms",0.0, 10.0,	0.0,"VR=6V,   SR=Slow  ST=VeryFast"},
{6.0,250e3,Slow,  Fast,		   1.5e-3,  18.2,"V/ms",0.0, 10.0,	0.0,"VR=6V,   SR=Slow  ST=Fast"},
{6.0,250e3,Slow,  Slow,		   2e-3,    11.5,"V/ms",0.0, 10.0,	0.0,"VR=6V,   SR=Slow  ST=Slow"},
{6.0,250e3,Slow,  VerySlow,	5e-3,    2.9,"V/ms",0.0, 10.0,	0.0,"VR=6V,   SR=Slow  ST=VerySlow"},

{20.0,250e3,Fast,  VeryFast,	0.5e-3,	256.0,	"V/ms",0.0, 10.0,	0.0,"VR=20V,  SR=Fast  ST=VeryFast"},
{20.0,250e3,Fast,  Fast,		1e-3,	   50.0,	"V/ms",0.0, 10.0,	0.0,"VR=20V,  SR=Fast  ST=Fast"},
{20.0,250e3,Fast,  Slow,		2e-3,	   24.8,	"V/ms",0.0, 10.0,	0.0,"VR=20V,  SR=Fast  ST=Slow"},
{20.0,250e3,Fast,  VerySlow,	10e-3,	4.9,	"V/ms",0.0, 10.0,	0.0,"VR=20V,  SR=Fast  ST=VerySlow"},
{20.0,250e3,Slow,  VeryFast,	0.5e-3,	158.5,	"V/ms",0.0, 10.0,	0.0,"VR=20V,  SR=Slow  ST=VeryFast"},
{20.0,250e3,Slow,  Fast,		1e-3,	   31.7,	"V/ms",0.0, 10.0,	0.0,"VR=20V,  SR=Slow  ST=Fast"},
{20.0,250e3,Slow,  Slow,		3e-3,	   15.7,	"V/ms",0.0, 10.0,	0.0,"VR=20V,  SR=Slow  ST=Slow"},
{20.0,250e3,Slow,  VerySlow,	15e-3,	3.1,	"V/ms",0.0, 10.0,	0.0,"VR=20V,  SR=Slow  ST=VerySlow"},

{60.0,250e3,Fast,  VeryFast,	0.5e-3,	248.0,	"V/ms",0.0,10.0,	0.0,"VR=60V,  SR=Fast  ST=VeryFast"},
{60.0,250e3,Fast,  Fast,		3e-3,	   49.6 ,	"V/ms",0.0,10.0,	0.0,"VR=60V,  SR=Fast  ST=Fast"},
{60.0,250e3,Fast,  Slow,		5e-3,	   24.6,	"V/ms",0.0,10.0,	0.0,"VR=60V,  SR=Fast  ST=Slow"},
{60.0,250e3,Fast,  VerySlow,	30e-3,	4.9,	"V/ms",0.0,10.0,	0.0,"VR=60V,  SR=Fast  ST=VerySlow"},
{60.0,250e3,Slow,  VeryFast,	1.5e-3,	157.3 ,	"V/ms",0.0,10.0,	0.0,"VR=60V,  SR=Slow  ST=VeryFast"},
{60.0,250e3,Slow,  Fast,		4e-3,	   31.7 ,	"V/ms",0.0,10.0,	0.0,"VR=60V,  SR=Slow  ST=Fast"},
{60.0,250e3,Slow,  Slow,		10e-3,	15.7 ,	"V/ms",0.0,10.0,	0.0,"VR=60V,  SR=Slow  ST=Slow"},
{60.0,250e3,Slow,  VerySlow,	40e-3,	3.1 ,	"V/ms",0.0,10.0,	0.0,"VR=60V,  SR=Slow  ST=VerySlow"},
                     };

double vgtDelay = 0;
double vgtPulse = 0;
double igtDelay = 0;
double igtPulse = 0;

double 	iRange = 0.030;
double	vRange =0;
double 	pClamp = 0.025;
double	nClamp = -0.025;
double	measFilter  = 0.0;	//   open filter
long	sampleCount    = 2;
double	sampleFreq  = 0;	// only for display waves
double	maxrngError = 0;
int	testNr = 1;	// nr of measurements per setup  - normal 1   !!!!!!!!!!  temp

double	waitMeasureReady = 0;   // s
double 	measVoltage = 0.0;
double   measSlewrate = 0.0;
double   startLevel = 0.1;    // 10% VRange
double   stopLevel = 0.9;     // 90% VRange

int	hdrFlag = 0;
int	testNameflag = 0;
int 	breakLevel = 5;
char	breakMsg[255];
char*	breakMsg1 = "Slewratetest at rising Edge with TMU : ";
std::string 	testName = "Slewrate";


   dispTestHeader(channel(), 101, "Test Slewrates with TMU Parallel");

   inst()->linkFS(sig());			// short internal force & sense
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), 2, 0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   waitms(5);
   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0);
									// set all to pulsed and delayed mode

					// select voltage, current and ranges
    //   t0_______|_________________________
    //   vgt   _______|-------------|___          identical output pulse
    //   igt   _____|----------------------|______
    //   meas1  __|_____________________________   start measurement for whole pulse



   inst()->setVIGates(sig(), Timer, Timer);
   inst()->setExtMeasTrigger(sig(), T_Soft);

// ******************** Prepare Single Test  **************
   vgtDelay = 0.5e-3;
   igtDelay = 0;
   inst()->setDelay(sig(), 0.75e-3);

   for ( int input = 0; input < 32; input++ )				  // test for all slewrates & settlingtimes
        {
   vRange = setupPar[input].vRange;

   vgtPulse = setupPar[input].pulseTime;
   igtPulse = igtDelay + vgtDelay + vgtPulse +  vgtPulse;
   waitMeasureReady = igtPulse;   // s

   sampleFreq = setupPar[input].sampleFreq;
   if ((BREAK==2) or (BREAK==3)) {		// to sample and display the whole wave - only for debug
      sampleCount = static_cast<long>( igtPulse / (1/sampleFreq));
      if (sampleCount>1023) {
         sampleCount=1023;
         sampleFreq = (sampleCount/igtPulse);
      }
      if (sampleCount<1) sampleCount=1;
      inst()->setDelay(sig(), 0);
   }
      inst()->setSampleFrequency(sig(), sampleFreq);
      inst()->setMultiple(sig(), sampleCount);

   strcpy(breakMsg,breakMsg1);
   strcat(breakMsg,setupPar[input].resultName);

   inst()->setVForce(sig(), vRange, vRange);

   inst()->setVGateTimer(sig(), vgtDelay, vgtPulse,T_Soft);
   inst()->setIGateTimer(sig(), igtDelay, igtPulse,T_Soft);

   inst()->setSlewRate(sig(), setupPar[input].slewRate);
   inst()->setSettlingTime(sig(), setupPar[input].settlingTime);

   // setup comperators
   inst()->setVLimitLo(sig(),startLevel*vRange,vRange);    // VOL = V2_COMP
   inst()->setVLimitHi(sig(),stopLevel*vRange,vRange);   // VOH = V1_COMP

   // setup tmu to delaycounter to software and software trigger
   inst()->tmsSetStartLine(sig(),CompV2Trg);
   inst()->tmsIcSetStartSlope(sig(),POSITIVE);
   inst()->tmsSetStopLine(sig(),CompV1Trg);
   inst()->tmsIcSetStopSlope(sig(),POSITIVE);
//   inst()->tmsIcSetArmTimer(sig(),igtDelay, igtPulse,T_Soft);
   inst()->tmsIcSetArmTimer(sig(),vgtDelay, vgtPulse,T_Soft);
   inst()->tmsIcSetArm(sig(), Timer);

   // wait for soft trigger

	maxrngError = setupPar[input].rngError;	// temp later with internal error

	for ( int i = 0; i < testNr ; i++ ) {

	   measVoltage = triggerAndMeasure(breakMsg,  breakLevel, sig(), 0 , waitMeasureReady);

	   if (channel() != allChannels()) {
         measSlewrate = inst()->tmsIcGetMeasData(sig());    // s
         measSlewrate = (stopLevel-startLevel)*vRange / (measSlewrate*1e3);  // V/ms

         displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
            setupPar[input].expectValue, measSlewrate,
            100,100,setupPar[input].ofsError, maxrngError,0, 0, 0, hdrFlag, 0);
      }
      else {
         for ( int ch = 0; ch < 16 ; ch++ )   {
            measSlewrate = inst()->tmsIcGetMeasData(sig(ch));
            measSlewrate = (stopLevel-startLevel)*vRange / (measSlewrate*1e3);  // V/ms

            displayDcData( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
                  setupPar[input].expectValue, measSlewrate,
                  100,100,setupPar[input].ofsError, maxrngError,0, 0, 0, hdrFlag, 0);
         }	// read each channel
      }
   } // for i=0.. nr of tests
   }  // for input speed

   inst()->setDelay(sig(), 0.0);
   inst()->setExtMeasTrigger(sig(), T_Soft);
   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());			// short internal force & sense
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);

   setdown();
   return result();
}
// TestMeasureSlewRateParallel

#endif


//  ***************************************************************************
//  ***************************************************************************
//  check DiffAmp
//
//  external:    no external Load allowed
//  check Ranges                                        offset   20mV,   200mV,   2V,    10V
//  force Channel  0 (14) with Voltage        0mV,   10mV    150mV,   1,5V,   9V
// force Channel 1 (15) with Voltage           short,   0mV,   100mV    1V,     8V
//  measure over Channel ADC  0 (14)
//
//  both source are setup parallel
//  for offset test source+1 OGTH is open and channel+1 output is connected via calbus to channel+0
//
//   this means, this test work only with channelparamter  24  Channel 0 and 1
//                                 							25  Channel  2 and 3
//                                 							26  Channel  4 and 5
//                                 							27  Channel  6 and 7
//                                 							28  Channel  8 and 9
//                                 							29  Channel 10 and 11
//                                 							30  Channel 12 and 13
//                                 							31  Channel 14 and 15
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class diffAmpTest : public VIS16Test
{
   public:
      diffAmpTest()
        : VIS16Test(110, "diffAmpTest") {};

      virtual bool test();
};

static diffAmpTest testdiffAmpTest;

bool diffAmpTest::test()
{

   double 	iRange = 0.030;
   double 	pClamp = 0.0050;
   double	nClamp = -0.0050;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		channelDiff=0;
   double	lowLim, highLim;

   long		testNr	= 1;		// number of  measurements per voltage  temp
   double 	measVoltage = 0.0;

//   double	maxErrorFS = (0.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation
// double	maxErrorOff = 0.015;	//  max Offset error for limit calculation
   double	absError = 0;
   double	waitTime = 0;
   int		hdrFlag = 0;
   int		testNameflag = 0;
   int 		breakLevel = 5;
   std::string	testName = "DiffVm Test";


   struct  setup_t   { 	char*		resultName;
			double		voltage1;
			double		vRange1;
			double		voltage2;
			double		vRange2;
			double		diffRange;
			double		waitTime;	// waittime before measurement in s
			double		expectValue;
			char*		unit;
			double		sampleFreq;
			int		sampleCount;
			double		absError;	//+-offset error regarding expected value
			double		absErrorInt;	//f-offset error regarding expected value production limit
 		};

  //	resultname		volt1, VR1, volt2, VR2, diffR, 	wait, expect, unit, frq, samplenr,	error,	errorInt,
#if 0
   const  setup_t   setupPar[]  =   {									// offset 10lsb, 5lsb
	{"Offset   VdiffR= 20mV    ", 0.0, 2.0, 0.1, 2.0,	20e-3,	100e-3, 0.0,	"uV",	100e3, 1000,  100e-6,  80e-6},
	{"Offset   VdiffR=200mV    ", 0.0, 2.0, 0.1, 2.0, 	200e-3,	100e-3, 0.0,	"uV",	100e3, 1000,  100e-6,  80e-6},
	{"Offset   VdiffR=  2V     ", 0.0, 2.0, 0.1, 2.0,  	2.0,	50e-3, 0.0,	"mV",	100e3, 100,  366e-6,  183e-6},
	{"Offset   VdiffR=  5V     ", 0.0, 2.0, 0.1, 2.0, 	5.0,	50e-3, 0.0,	"mV",	100e3, 100,  3.66e-3,  1.83e-3},
													// tbd spec
	{"Vdiff=+10mV  VdiffR= 20mV  ", 0.0, 2.0, 10e-3, 2.0, 	20e-3,	50e-3, -10e-3,	"mV",	100e3, 1000,  600e-6,  80e-6},
	{"Vdiff=+100mV VdiffR=200mV  ", 0.0, 2.0, 100e-3, 2.0, 	200e-3,	50e-3, -100e-3,	"mV",	100e3, 1000,  600e-6,  80e-6},
	{"Vdiff=+1V    VdiffR=  2V   ", 0.0, 2.0, 1.0, 	2.0, 	2.0,	50e-3, -1.0,	"mV",	100e3, 100,  3e-3,   80e-6},
	{"Vdiff=+2V    VdiffR=  5V   ", 0.0, 2.0, 2.0, 2.0, 	5.0,	50e-3, -2.0,	"mV",	100e3, 100,  5e-3,  80e-6},
	};
#endif
   const  setup_t   setupPar[]  =   {									// offset 10lsb, 5lsb
	{"Offset   VdiffR= 20mV    ", 0.0, 2.0, 0.1, 2.0,	20e-3,	100e-3, 0.0,	"uV",	100e3, 1000,  150e-6,  80e-6},
	{"Offset   VdiffR=200mV    ", 0.0, 2.0, 0.1, 2.0, 	200e-3,	100e-3, 0.0,	"uV",	100e3, 1000,  150e-6,  80e-6},
	{"Offset   VdiffR=  2V     ", 0.0, 2.0, 0.1, 2.0,  	2.0,	50e-3, 0.0,	"mV",	100e3, 100,  366e-6,  183e-6},
	{"Offset   VdiffR=  5V     ", 0.0, 2.0, 0.1, 2.0, 	5.0,	50e-3, 0.0,	"mV",	100e3, 100,  3.66e-3,  1.83e-3},
													// tbd spec
	{"Vdiff=+10mV  VdiffR= 20mV  ", 0.0, 2.0, 10e-3, 2.0, 	20e-3,	50e-3, -10e-3,	"mV",	100e3, 1000,  800e-6,  80e-6},
	{"Vdiff=+100mV VdiffR=200mV  ", 0.0, 2.0, 100e-3, 2.0, 	200e-3,	50e-3, -100e-3,	"mV",	100e3, 1000,  800e-6,  80e-6},
	{"Vdiff=+1V    VdiffR=  2V   ", 0.0, 2.0, 1.0, 	2.0, 	2.0,	50e-3, -1.0,	"mV",	100e3, 100,  3e-3,   80e-6},
	{"Vdiff=+2V    VdiffR=  5V   ", 0.0, 2.0, 2.0, 2.0, 	5.0,	50e-3, -2.0,	"mV",	100e3, 100,  5e-3,  80e-6},
	};




   dispTestHeader(channel(), 110, "diffAmpTest between 2 Channels");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

// select single channel for measurement
   channelDiff = ((channel()-24)*2);

   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
//   inst()->setIClamp(sig(channelDiff+1), 300e-9, 10e-9, -10e-9);
   inst()->setIClamp(sig(channelDiff+1), 3e-6, 0.1e-6, -0.1e-6);	// try to force !!!!

   inst()->setVForce(sig(), 2.0, 0.0);
//   inst()->setVForce(sig(channelDiff+1), 2.0, 0.1);		// try
//   inst()->setOGateLow(sig(), On);
//   inst()->setOGateHigh(sig(), On);
//   waitms(5);

   inst()->setMeasMode(sig(), DiffVM);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setExtMeasTrigger(sig(), T_Soft);


//  ***********************     begin of offset tests, open OGTH of channel+1
//						close channel+ sense short lines
   inst()->linkFS(sig());			// short internal force & sense
   inst()->unlinkFS(sig(channelDiff+1));	// open second force/sense connection
						// to ensure regulation
						// short senselines to have same inputvoltage
//   inst()->setChannelToCalBus(module(), slot(), channelDiff, Off, On, Off, On, true);  // close high&low sense to calbus
//   inst()->setChannelToCalBus(module(), slot(), channelDiff+1, Off, On, Off,On, false);    // close high&low sense to calbus

	// try also with force line
   inst()->setChannelToCalBus(module(), slot(), channelDiff, On, On, Off, On, true);  // close high&low sense to calbus
   inst()->setChannelToCalBus(module(), slot(), channelDiff+1, On, On, Off,On, false);    // close high&low sense to calbus
   waitms(1);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   waitms(5);



//  ***********************      test all offset of the ranges

  for ( int input = 0; input < 4 ; input++ ) {		// loop over all tests

	inst()->setVForce(sig(channelDiff),   setupPar[input].vRange1, setupPar[input].voltage1);
	inst()->setVForce(sig(channelDiff+1), setupPar[input].vRange2, setupPar[input].voltage2);
	setPowerAmpVolt(channelDiff+1);   // set supply to 72V because of force wrong sensing
	inst()->setDiffVMRange(sig(), setupPar[input].diffRange);

	inst()->setSampleFrequency(sig(), setupPar[input].sampleFreq);
	inst()->setMultiple(sig(), setupPar[input].sampleCount);
	waitTime = setupPar[input].waitTime;
//	lowLim = voltage - (diffRange*maxErrorFS+maxErrorOff);
//	highLim = voltage + (diffRange*maxErrorFS+maxErrorOff);
	absError = setupPar[input].absError;		// later with production limits
	lowLim = normToUnit ( setupPar[input].unit, setupPar[input].expectValue - absError);
	highLim = normToUnit ( setupPar[input].unit, setupPar[input].expectValue + absError);

	for ( int i = 0; i < testNr ; i++ ) {
		measVoltage = VIonMeasureAndOff(setupPar[input].resultName,breakLevel, sig(), waitTime, 0);
		measVoltage = normToUnit ( setupPar[input].unit, measVoltage);

		displayDcDataAbslimit( channelDiff, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
				measVoltage, lowLim, highLim, hdrFlag, 0);
		}  // for i
 	} // for input  - offset ranges


 //  ***********************     end of offset tests, open OGTH of channel+1
//						open  channel+ sense short lines
   inst()->setChannelToCalBus(module(), slot(), channelDiff, Off, Off, Off, Off, true);
   waitms(1);
   inst()->linkFS(sig());
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   waitms(10);    // for test


 //  ***********************      test function of the ranges

 for ( int input = 4; input < 8 ; input++ ) {		// loop over all tests

	inst()->setVForce(sig(channelDiff), setupPar[input].vRange1, setupPar[input].voltage1);
	inst()->setVForce(sig(channelDiff+1), setupPar[input].vRange2, setupPar[input].voltage2);
	inst()->setDiffVMRange(sig(), setupPar[input].diffRange);

	inst()->setSampleFrequency(sig(), setupPar[input].sampleFreq);
	inst()->setMultiple(sig(), setupPar[input].sampleCount);
	waitTime = setupPar[input].waitTime;
//	lowLim = voltage - (diffRange*maxErrorFS+maxErrorOff);
//	highLim = voltage + (diffRange*maxErrorFS+maxErrorOff);
	absError = setupPar[input].absError;		// later with production limits
	lowLim = normToUnit ( setupPar[input].unit, setupPar[input].expectValue - absError);
	highLim = normToUnit ( setupPar[input].unit, setupPar[input].expectValue + absError);

	for ( int i = 0; i < testNr ; i++ ) {
		measVoltage = VIonMeasureAndOff(setupPar[input].resultName,breakLevel, sig(), waitTime, 0);
		measVoltage = normToUnit ( setupPar[input].unit, measVoltage);

		displayDcDataAbslimit( channelDiff, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
				measVoltage, lowLim, highLim, hdrFlag, 0);
		}  // for i
 	} // for input  - offset ranges



   inst()->unlinkFS(sig());			// short internal force & sense

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();

   return result();
}



// ***********************************************************************************
//   run tests for all 16 channels
//
// ***********************************************************************************

class diffAmpTestAllChannels : public VIS16Test
{
   public:
      diffAmpTestAllChannels ()
        : VIS16Test(119, "DiffAmp Test - all channels") {};

      virtual bool test();
};

static diffAmpTestAllChannels testdiffAmpTestAllChannels;

bool diffAmpTestAllChannels::test()
{
      //int loops=10000;
      int ch = 0;

	// test all diffamp channels
      	for ( ch = 0; ch <= 7; ch++ )
	    {
		cout << "Run Test difAmp                        Channel: " << ch << endl;
    		testdiffAmpTest.run(ch+24);			// channel 0/1 .. 14/15
             }

      return true;
}	// TestsequenceAllChannelsStartup::test()




class TestADCInputfilter : public VIS16Test
{
   public:
      TestADCInputfilter ()
        : VIS16Test(120, "Test ADC InputFilter") {};		// !!!!!!!!!!!!! in work

      virtual bool test();
};

static TestADCInputfilter testTestADCInputfilter;

bool TestADCInputfilter::test()
{
   VISWaveform* w1 = inst()->createSineWave("W1", MODULATION_VOLTAGE);

   long 	 shortForceSense = 1;
   double 	iRange = 0.030;
   double 	pClamp = 0.025;
   double	nClamp = -0.025;
   long		sampleCount=0;
   double	maxError;
   double	waitMeasureReady =0;
   double	generatorTime=0;

   long		testNr	= 1;		// number of  measurements per voltage
   double 	measVoltage = 0.0;
   double 	vRange = 2.0;
   double 	dcVoltage = 0;
   double 	acVoltage = 0;
   double 	acFrequency = 0;
   double 	acPhase = 0;
   int		hdrFlag = 0;
   int		testNameflag = 0;
   int 		breakLevel = 5;
   char		breakMsg[255];
   char*	breakMsg1 = "Test ADC InputFilter";
   std::string	testName = "ADC Inp.Filter";

	// definiton for samplewaves
   vector<double> samples ;

  struct  setup_t   { 	char*		resultgrpName;
			double		vRange;
			double		dcVoltage;
			double		acVoltage;	// pk/pk voltage from sinus
			double		acFrequency;
			double		acPhase;
			CSCVIS16Timing  slewRate;
   			CSCVIS16Timing  settlingTime;
			double		measPeriods;
			double		measFrq;
							// first reference Measurement with open ADC filter
			char*		resultName1;
			double		measFilter1;
			double		expectValue1;
			char*		unit1;
			double		error1;		// error regarding expected Value
			double		errorInt1;	// production limit error regarding expected Value

							// 2. Measurement with ADC filter 21kHz RMS
			char*		resultName2;
			double		measFilter2;
			double		expectValue2;
			char*		unit2;
			double		error2;		// error regarding expected Value			int		acOn;
			double		errorInt2;	// production limit error regarding expected Value
			double		expectValue2rel; // relative values compare to first measurement
			char*		unit2rel;
			double		error2rel;		// error regarding expected Value
			double		errorInt2rel;	// production limit error regarding expected Value

							// 3. Measurement with ADC filter 21kHz RMS
			char*		resultName3;
			double		measFilter3;
			double		expectValue3;
			char*		unit3;
			double		error3;		// error regarding expected Value
			double		errorInt3;	// production limit error regarding expected Value
			double		expectValue3rel; // relative values compare to first measurement
			char*		unit3rel;
			double		error3rel;		// error regarding expected Value
			double		errorInt3rel;	// production limit error regarding expected Value
 		};


  //	grpname		VR,  	dcV , 	acV, 		ACfrq, phase, sl, st, 	  mPeriod, 	mFrq,
  //		resultname, 			mFilter, expect, unit, error,errorInt, expcectrel, unit, error,errorint

   const  setup_t   setupPar[]  =   {
{"",2.0,	0.0, 	2.0, 	5000.0, 0, Fast, Fast, 		3.0,	100e3,
		"VR=2V  5kHz 2Vp     no Fltr  ", 0.0, 	653.0, 	"mV",	3.0,	1.0,
		"VR=2V  5kHz 2Vp  21kHz Fltr  ", 21e3, 	653*0.97, "mV",	3.0,	1.0,		0.97, " ",	5.0,	2.0,
		"VR=2V  5kHz 2Vp   5kHz Fltr  ", 5e3, 	653*0.7, "mV",	3.0,	1.0,		0.7, " ",	5.0,	2.0,},

{"",2.0,	0.0, 	2.0, 	10000.0, 0, Fast, VeryFast, 	3.0,	100e3,
		"VR=2V 10kHz 2Vp     no Fltr  ", 0.0, 	425.0, "mV",	3.0,	1.0,
		"VR=2V 10kHz 2Vp  21kHz Fltr  ", 21e3, 	380.0, "mV",	3.0,	1.0,		0.97, " ",	5.0,	2.0,
		"VR=2V 10kHz 2Vp   5kHz Fltr  ", 5e3, 	195.0, "mV",	3.0,	1.0,		0.7, " ",	5.0,	2.0,},

	};



   dispTestHeader(channel(), 120, "ADC Inputfilter - force sinewave and measure RMS");

   setup();

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   if (shortForceSense==1)
    	inst()->linkFS(sig());

   inst()->setVForce(sig(), 2.0 , 0.0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   inst()->setExtMeasTrigger(sig(), T_Soft);
   inst()->setMeasMode(sig(), Voltage);
   inst()->setExtMeasTrigger(sig(), T_Soft);

   for ( int input = 0; input < 2 ; input++ ) 		// loop over all freqency
    {
 	vRange	= setupPar[input].vRange;
	dcVoltage = setupPar[input].dcVoltage;
	acVoltage = setupPar[input].acVoltage;
	acFrequency = setupPar[input].acFrequency;
	acPhase = setupPar[input].acPhase;

   	inst()->setSlewRate(sig(), setupPar[input].slewRate);
   	inst()->setSettlingTime(sig(), setupPar[input].settlingTime);
	inst()->setVForce(sig(), vRange, dcVoltage);

   	inst()->setSampleFrequency(sig(), setupPar[input].measFrq);
   	inst()->setDelay(sig(), 0.0);
				// calculate nr of needed samples   2x temp
	sampleCount = static_cast<int>((setupPar[input].measPeriods/setupPar[input].acFrequency) / 									(1/setupPar[input].measFrq));
	inst()->setMultiple(sig(), sampleCount);
	waitMeasureReady = (setupPar[input].measPeriods/setupPar[input].acFrequency);

				// load generator Timer
	inst()->setGeneratorTimer(sig(), 0.0, generatorTime, T_Soft);
	inst()->setMGateTimer(sig(), 0.0, generatorTime*2, T_Soft);

				// define sine wave
	w1->setFrequency(acFrequency);
	w1->setPhaseOffset(acPhase);
	w1->setRange(vRange);
	w1->setAmplitude(acVoltage);
	inst()->setGeneratorWaveform(sig(), "W1");

				// set voltages on
    	inst()->setMGate(sig(), On);
    	inst()->setGenerator(sig(), On);

	// -------------------------------------------     1 measurement - reference measurement

        strcpy(breakMsg,breakMsg1);
        strcat(breakMsg,setupPar[input].resultName1);

	inst()->setMeasFilter(sig(), setupPar[input].measFilter1);
	inst()->setExtMeasTrigger(sig(), T_Soft);
    	waitms(1);

	for ( int i = 0; i <   testNr ; i++ ) {
    	  measVoltage = triggerAndMeasure(breakMsg, breakLevel, sig(), 0.0, waitMeasureReady);

	  maxError = setupPar[input].error1;			// temp later with internal error
	  if (channel() != allChannels()) {
	  // measure RMS value over sampleram and dsp function
	  	// read sampled Wave in memory and get needed Measurement value
	  	inst()->getSampledValues(sig(), 0, 0, sampleCount, samples);
	  	DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
		double mean, std, var, rms;
		sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
//		double minVal,maxVal;
//		int	minLoc,maxLoc;
//		sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
		delete sampleWave;

		measVoltage = normToUnit ( setupPar[input].unit1, rms);
		displayDcData(channel(), testName, testNameflag, setupPar[input].resultName1, setupPar[input].unit1, 2,
			   setupPar[input].expectValue1, measVoltage,
				   100,100,0,maxError, 0, 0, 0, hdrFlag, 0);
	   }
	  else {
   		for ( int ch = 0; ch < 16 ; ch++ )   {
		// measure RMS value over sampleram and dsp function
			// read sampled Wave in memory and get needed Measurement value
			inst()->getSampledValues(sig(ch), 0, 0, sampleCount, samples);
			DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
			double mean, std, var, rms;
			sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
	//		double minVal,maxVal;
	//		int	minLoc,maxLoc;
	//		sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
			delete sampleWave;
	     		measVoltage = normToUnit ( setupPar[input].unit1, rms);
	   		displayDcData( ch, testName, testNameflag, setupPar[input].resultName1, setupPar[input].unit1, 2,
		     		   setupPar[input].expectValue1, measVoltage,
				   100,100,0,maxError, 0, 0, 0, hdrFlag, 0);
			}	// read each channel
		}

	// -------------------------------------------     2.nd  measurement

        strcpy(breakMsg,breakMsg1);
        strcat(breakMsg,setupPar[input].resultName2);

	inst()->setMeasFilter(sig(), setupPar[input].measFilter2);
	inst()->setExtMeasTrigger(sig(), T_Soft);
    	waitms(1);

    	  measVoltage = triggerAndMeasure(breakMsg, breakLevel, sig(), 0.0, waitMeasureReady);

	  maxError = setupPar[input].error2;			// temp later with internal error
	  if (channel() != allChannels()) {
	  // measure RMS value over sampleram and dsp function
	  	// read sampled Wave in memory and get needed Measurement value
	  	inst()->getSampledValues(sig(), 0, 0, sampleCount, samples);
	  	DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
		double mean, std, var, rms;
		sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
//		double minVal,maxVal;
//		int	minLoc,maxLoc;
//		sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
		delete sampleWave;

		measVoltage = normToUnit ( setupPar[input].unit2, rms);

		displayDcData(channel(), testName, testNameflag, setupPar[input].resultName2, setupPar[input].unit2, 2,
			   setupPar[input].expectValue2, measVoltage,
				   100,100,0,maxError, 0, 0, 0, hdrFlag, 0);
	   }
	  else {
   		for ( int ch = 0; ch < 16 ; ch++ )   {
		// measure RMS value over sampleram and dsp function
			// read sampled Wave in memory and get needed Measurement value
			inst()->getSampledValues(sig(ch), 0, 0, sampleCount, samples);
			DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
			double mean, std, var, rms;
			sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
	//		double minVal,maxVal;
	//		int	minLoc,maxLoc;
	//		sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
			delete sampleWave;
	     		measVoltage = normToUnit ( setupPar[input].unit2, rms);

			displayDcData( ch, testName, testNameflag, setupPar[input].resultName2, setupPar[input].unit2, 2,
		     		   setupPar[input].expectValue2, measVoltage,
				   100,100,0,maxError, 0, 0, 0, hdrFlag, 0);
			}	// read each channel
		}

	// -------------------------------------------     3 . measurement

        strcpy(breakMsg,breakMsg1);
        strcat(breakMsg,setupPar[input].resultName3);

	inst()->setMeasFilter(sig(), setupPar[input].measFilter3);
	inst()->setExtMeasTrigger(sig(), T_Soft);
    	waitms(1);

    	  measVoltage = triggerAndMeasure(breakMsg, breakLevel, sig(), 0.0, waitMeasureReady);

	  maxError = setupPar[input].error3;			// temp later with internal error
	  if (channel() != allChannels()) {
	  // measure RMS value over sampleram and dsp function
	  	// read sampled Wave in memory and get needed Measurement value
	  	inst()->getSampledValues(sig(), 0, 0, sampleCount, samples);
	  	DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
		double mean, std, var, rms;
		sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
//		double minVal,maxVal;
//		int	minLoc,maxLoc;
//		sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
		delete sampleWave;

		measVoltage = normToUnit ( setupPar[input].unit3, rms);
		displayDcData(channel(), testName, testNameflag, setupPar[input].resultName3, setupPar[input].unit3, 2,
			   setupPar[input].expectValue3, measVoltage,
				   100,100,0,maxError, 0, 0, 0, hdrFlag, 0);
	   }
	  else {
   		for ( int ch = 0; ch < 16 ; ch++ )   {
		// measure RMS value over sampleram and dsp function
			// read sampled Wave in memory and get needed Measurement value
			inst()->getSampledValues(sig(ch), 0, 0, sampleCount, samples);
			DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
			double mean, std, var, rms;
			sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
	//		double minVal,maxVal;
	//		int	minLoc,maxLoc;
	//		sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
			delete sampleWave;
	     		measVoltage = normToUnit ( setupPar[input].unit3, rms);

	   		displayDcData( ch, testName, testNameflag, setupPar[input].resultName3, setupPar[input].unit3, 2,
		     		   setupPar[input].expectValue3, measVoltage,
				   100,100,0,maxError, 0, 0, 0, hdrFlag, 0);
			}	// read each channel
		}

	}  // for i= .. testnr

    	inst()->setMGate(sig(), Off);
    	inst()->setGenerator(sig(), Off);

    }  // for input loop


   inst()->setGenerator(sig(), Off);
   inst()->setMGate(sig(), Off);
   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());

   setdown();
   return result();

}	// TestADCInputFilter







class TestSinewaveGenerator : public VIS16Test
{
   public:
      TestSinewaveGenerator ()
        : VIS16Test(121, "Test Sinewave Modulation") {};		// !!!!!!!!!!!!! in work

      virtual bool test();
};

static TestSinewaveGenerator testTestSinewaveGenerator;

bool TestSinewaveGenerator::test()
{
   VISWaveform* w1 = inst()->createSineWave("W1", MODULATION_VOLTAGE);

   long 	 shortForceSense = 1;
   double 	iRange = 0.030;
   double 	pClamp = 0.025;
   double	nClamp = -0.025;
   long		sampleCount;
   double	maxError;
   double	waitMeasureReady =0;
   double	generatorTime=0;

   long		testNr	= 1;		// number of  measurements per voltage
   double 	measVoltage = 0.0;
   double 	vRange = 2.0;
   double 	dcVoltage = 0;
   double 	acVoltage = 0;
   double 	acFrequency = 0;
   double 	acPhase = 0;
   vector<double> samples ;
   int		hdrFlag = 0;
   int		testNameflag = 0;
   int 		breakLevel = 5;
   char		breakMsg[255];
   char*	breakMsg1 = "Test Sinus ";
   std::string	testName = "Sinewave";


  struct  setup_t   { 	char*		resultgrpName;
   			char*		resultName;
			double		vRange;
			int		dcOn;
			double		dcVoltage;
			int		acOn;
			double		acVoltage;	// pk/pk voltage from sinus
			double		acFrequency;
			double		acPhase;
			CSCVIS16Timing  slewRate;
   			CSCVIS16Timing  settlingTime;
			double		measPeriods;
			double		measFrq;
			double		measFilter;

			int		measMode;	// 0=mean, 1=rms
			double		expectValue;
			char*		unit;
			double		error;		// error regarding fsrRange
			double		errorInt;	//fsr error regarding  production limits
			char*		breaktxt;
 		};


  //	resultname		VR,  dcon,dcV acon, acV, ACfrq, phase, sl, st, 		mPeriod, mFrq, mFilter, mm, expect, unit, error,errorInt,message

   const  setup_t   setupPar[]  =   {
{"","VR=2V 100Hz 1.0Vp 0 Grad      ", 2.0,	1, 0.0, 1, 1.0, 100.0, 0, Fast, Fast, 0.5,	50e3, 0.0,  0, 636.0, "mV",	5.0,	1.0,""	},
//{"","VR=2V 100Hz 1.0Vp 90 Grad    ", 2.0,	1, 0.0, 1, 1.0, 100.0, 90, Fast, Fast, 0.5,	50e3, 0.0,  0, 0.0,   "mV",	5.0,	1.0,""	},
{"","VR=2V 100Hz 1.0Vp 180 Grad    ", 2.0,	1, 0.0, 1, 1.0, 100.0, 180, Fast, Fast, 0.5,	50e3, 0.0,  0, -636.0, "mV",	5.0,	1.0,""	},

{"","VR=2V 100Hz 0.2Vp             ", 2.0,	1, 0.0, 1, 0.2, 100.0, 0, Fast, Fast, 3.0,	10e3, 0.0,  1, 141.0, "mV",	5.0,	1.0,""	},
{"","VR=2V 100Hz 0.5Vp             ", 2.0,	1, 0.0, 1, 0.5, 100.0, 0, Fast, Fast, 3.0,	10e3, 0.0,  1, 353.0, "mV",	5.0,	1.0,""	},
{"","VR=2V 100Hz 1.0Vp             ", 2.0,	1, 0.0, 1, 1.0, 100.0, 0, Fast, Fast, 3.0,	10e3, 0.0,  1, 706.0, "mV",	5.0,	1.0,""	},
{"","VR=2V 100Hz 2.0Vp             ", 2.0,	1, 0.0, 1, 2.0, 100.0, 0, Fast, Fast, 3.0,	10e3, 0.0,  1, 1400.0, "mV",	5.0,	1.0,""	},

{"","VR=2V 100Hz 0.5Vp             ", 2.0,	1, 0.0, 1, 0.5, 100.0, 0, Fast, Fast, 	3.0,	50e3, 0.0,  1, 353.0, "mV",	5.0,	1.0,""	},
{"","VR=2V 500Hz 0.5Vp             ", 2.0,	1, 0.0, 1, 0.5, 500.0, 0, Fast, Fast, 	3.0,	50e3, 0.0,  1, 347.0, "mV",	5.0,	1.0,""	},
{"","VR=2V  1kHz 0.5Vp             ", 2.0,	1, 0.0, 1, 0.5, 1000.0, 0, Fast, Fast, 	3.0,	100e3, 0.0, 1, 331.0, "mV",	10.0,	1.0,""	},
{"","VR=2V  2kHz 0.5Vp             ", 2.0,	1, 0.0, 1, 0.5, 2000.0, 0, Fast, VeryFast, 5.0,	250e3, 0.0,  1, 302.0, "mV",	10.0,	1.0,""	},
{"","VR=2V  5kHz 0.5Vp             ", 2.0,	1, 0.0, 1, 0.5, 5000.0, 0, Fast, VeryFast, 5.0,	250e3, 0.0,  1, 200.0, "mV",	10.0,	1.0,""	},
{"","VR=2V 10kHz 0.5Vp             ", 2.0,	1, 0.0, 1, 0.5,10000.0, 0, Fast, VeryFast, 5.0,	250e3, 0.0,  1, 122.0, "mV",	15.0,	1.0,""	},

{"","VR=2V 100Hz 0.2Vp             ", 2.0,	1, 0.0, 1, 0.2, 100.0, 0,  Fast, Fast, 3.0,	10e3, 0.0,  1, 141.0, "mV",	5.0,	1.0,""	},
{"","VR=2V  1kHz 0.2Vp             ", 2.0,	1, 0.0, 1, 0.2, 5000.0, 0, Fast, VeryFast, 3.0,	100e3, 0.0,  1, 78.0, "mV",	15.0,	1.0,""	},
{"","VR=2V 10kHz 0.2Vp             ", 2.0,	1, 0.0, 1, 0.2,10000.0, 0, Fast, VeryFast, 10.0,250e3, 0.0,  1, 45.0, "mV",	15.0,	1.0,""	},
{"","VR=2V 20kHz 0.2Vp             ", 2.0,	1, 0.0, 1, 0.2,20000.0, 0, Fast, VeryFast, 10.0,250e3, 0.0,  1, 24.0, "mV",	15.0,	1.0,""	},
{"","VR=2V 30kHz 0.2Vp             ", 2.0,	1, 0.0, 1, 0.2,30000.0, 0, Fast, VeryFast, 10.0,250e3, 0.0,  1, 16.0, "mV",	15.0,	1.0,""	},

{"","VR=6V 100Hz 0.6Vp             ", 6.0,	1, 0.0, 1, 0.6, 100.0, 0, Fast, Fast, 	3.0,	10e3, 0.0,  1, 425.0, "mV",	5.0,	1.0,""	},
{"","VR=6V  1kHz 0.6Vp             ", 6.0,	1, 0.0, 1, 0.6, 1000.0, 0, Fast, Fast, 	3.0,	100e3, 0.0,  1, 385.0, "mV",	10.0,	1.0,""	},
{"","VR=6V  5kHz 0.6Vp             ", 6.0,	1, 0.0, 1, 0.6, 5000.0, 0, Fast, Fast, 5.0,	250e3, 0.0,  1, 170.0, "mV",	10.0,	1.0,""	},
{"","VR=6V 10kHz 0.6Vp             ", 6.0,	1, 0.0, 1, 0.6,10000.0, 0, Fast, Fast, 10.0,	250e3, 0.0,  1, 90.0, "mV",	15.0,	1.0,""	},

{"","VR=20V 100Hz 2Vp             ", 20.0,	1, 0.0, 1, 2.0, 100.0, 0, Fast, Fast, 	3.0,	10e3, 0.0,  1, 1400.0, "mV",	5.0,	1.0,""	},
{"","VR=20V  1kHz 2Vp             ", 20.0,	1, 0.0, 1, 2.0, 1000.0, 0, Fast, Fast, 	3.0,	100e3, 0.0,  1, 1050.0, "mV",	10.0,	1.0,""	},
{"","VR=20V  5kHz 2Vp             ", 20.0,	1, 0.0, 1, 2.0, 5000.0, 0, Fast, Fast, 5.0,	250e3, 0.0,  1, 320.0, "mV",	10.0,	1.0,""	},
{"","VR=20V 10kHz 2Vp             ", 20.0,	1, 0.0, 1, 2.0,10000.0, 0, Fast, Fast, 10.0,	250e3, 0.0,  1, 160.0, "mV",	15.0,	1.0,""	},

{"","VR=60V 100Hz 6Vp             ", 60.0,	1, 0.0, 1, 6.0, 100.0, 0, Fast, Fast, 	3.0,	10e3, 0.0,  1, 4090.0, "mV",	5.0,	1.0,""	},
{"","VR=60V  1kHz 6Vp             ", 60.0,	1, 0.0, 1, 6.0, 1000.0, 0, Fast, Fast, 	3.0,	100e3, 0.0,  1, 1520.0, "mV",	10.0,	1.0,""	},
{"","VR=60V  5kHz 6Vp             ", 60.0,	1, 0.0, 1, 6.0, 5000.0, 0, Fast, Fast, 5.0,	250e3, 0.0,  1, 360.0, "mV",	10.0,	1.0,""	},

	};


//					hiF,HiS,Hg,LoF,LoS,LoG
//  inst()->setDMMToCalSBus(module(),slot(), Off, Off, Off, Off, Off, Off);
//  inst()->setDMMToCalSBus(module(),slot(), On, 	On,  On,  On,  On,  On);
//  inst()->setDMMToCalSBus(module(),slot(), On, Off, Off, Off, Off, Off);
//  inst()->setDMMToCalSBus(module(),slot(), Off, On, Off, Off, Off, Off);
//  inst()->setDMMToCalSBus(module(),slot(), Off, Off, On, Off, Off, Off);
//  inst()->setDMMToCalSBus(module(),slot(), Off, Off, Off, On, Off, Off);
//  inst()->setDMMToCalSBus(module(),slot(), Off, Off, Off, Off, On, Off);
//  inst()->setDMMToCalSBus(module(),slot(), Off, Off, Off, Off, Off, On);
//  inst()->setDMMToCalSBus(module(),slot(), Off, Off, Off, Off, Off, Off);





   dispTestHeader(channel(), 121, "Sinewave Generator - Force Sinewave Voltage and measure");

   setup();

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   if (shortForceSense==1)
    	inst()->linkFS(sig());

   inst()->setVForce(sig(), 2.0 , 0.0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setExtMeasTrigger(sig(), T_Soft);

   for ( int input = 0; input < 28 ; input++ ) 		// loop over all freqency
    {
        strcpy(breakMsg,breakMsg1);
        strcat(breakMsg,setupPar[input].resultName);

	vRange	= setupPar[input].vRange;
	dcVoltage = setupPar[input].dcVoltage;
	acVoltage = setupPar[input].acVoltage;
	acFrequency = setupPar[input].acFrequency;
	acPhase = setupPar[input].acPhase;

   	inst()->setSlewRate(sig(), setupPar[input].slewRate);
   	inst()->setSettlingTime(sig(), setupPar[input].settlingTime);

	if (setupPar[input].dcOn==1)
		inst()->setVForce(sig(), vRange, dcVoltage);
	else	inst()->setVForce(sig(), vRange, 0);

	inst()->setMeasFilter(sig(), setupPar[input].measFilter);
   	inst()->setSampleFrequency(sig(), setupPar[input].measFrq);
   	inst()->setDelay(sig(), 0.0);
				// calculate nr of needed samples   2x temp
	sampleCount = static_cast<int>(floor((setupPar[input].measPeriods/setupPar[input].acFrequency) / 									(1/setupPar[input].measFrq))+0.5);
	inst()->setMultiple(sig(), sampleCount);

				// generator runs 10 times the meastime
	generatorTime = 2 * (setupPar[input].measPeriods/setupPar[input].acFrequency);
	waitMeasureReady = generatorTime;

				// load generator Timer
	inst()->setGeneratorTimer(sig(), 0.0, generatorTime, T_Soft);
	inst()->setMGateTimer(sig(), 0.0, generatorTime*2, T_Soft);

				// define sine wave
	w1->setFrequency(acFrequency);
	w1->setPhaseOffset(acPhase);
	w1->setRange(vRange);
	w1->setAmplitude(acVoltage);
	inst()->setGeneratorWaveform(sig(), "W1");

				// set voltages on
    	inst()->setMGate(sig(), Timer);
    	inst()->setGenerator(sig(), Timer);
	inst()->setExtMeasTrigger(sig(), T_Soft);
    	waitms(1);

	for ( int i = 0; i < testNr ; i++ ) {
    	  measVoltage = triggerAndMeasure(breakMsg, breakLevel, sig(), 0.0, waitMeasureReady);

	  maxError = setupPar[input].error;			// temp later with internal error
	  if (channel() != allChannels()) {
	  	   if (setupPar[input].measMode==0) {   // read mean Value
		   measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
		   	}
		   else {		// read RMS value
		// measure RMS value over sampleram and dsp function
			// read sampled Wave in memory and get needed Measurement value
			inst()->getSampledValues(sig(), 0, 0, sampleCount, samples);
			DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
			if (BREAK==4) {
				PLOTTER->display(sampleWave);
				breakpoint("", 4);	// break on each step
				}
			double mean, std, var, rms;
			sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
			delete sampleWave;
			measVoltage = normToUnit ( setupPar[input].unit, rms);
		   	}

		   displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 2,
			   setupPar[input].expectValue, measVoltage,
				   100,100,0,maxError, 0, 0, 0, hdrFlag, 0);
	   }
	  else {
   		for ( int ch = 0; ch < 16 ; ch++ )   {
	  	   if (setupPar[input].measMode==0) {   // read mean Value
 			inst()->getMeasuredValue( sig(ch),0,measVoltage);
		   	measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
		   	}
		   else {		// read RMS value
		// measure RMS value over sampleram and dsp function
			// read sampled Wave in memory and get needed Measurement value
			inst()->getSampledValues(sig(ch), 0, 0, sampleCount, samples);
			DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
			if (BREAK==4) {
				PLOTTER->display(sampleWave);
				breakpoint("", 4);	// break on each step
				}
			double mean, std, var, rms;
			sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
			delete sampleWave;
			measVoltage = normToUnit ( setupPar[input].unit, rms);
		   	}
	   		displayDcData( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 2,
		     		   setupPar[input].expectValue, measVoltage,
				   100,100,0,maxError, 0, 0, 0, hdrFlag, 0);
			}	// read each channel
		}
	}  // for i= .. testnr

    	inst()->setMGate(sig(), Off);
    	inst()->setGenerator(sig(), Off);

    }  // for input loop

   inst()->removeWaveform("W1");

   inst()->setGenerator(sig(), Off);
   inst()->setMGate(sig(), Off);
   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());

   setdown();
   return result();

}	// TestGenerator::test()





// basic debug test to generate a modulation voltage


class TestGenerator : public VIS16Test
{
   public:
      TestGenerator ()
        : VIS16Test(122, "TestGenerator") {};

      virtual bool test();
};

static TestGenerator testGenerator;

bool TestGenerator::test()
{
   VISWaveform* w1 = inst()->createSineWave("W1", MODULATION_VOLTAGE);


    long 	  shortForceSense = 1;
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	 nClamp = -0.020;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		  sampleCount  = 10;
 double	sampleFreq  = 20000;		// in kHz
//   double	maxErrorFS = 0.003;	//  = x *0.5 / 100       max FSR error for limit calculation

    double	waitMeasureReady = (sampleCount * (1/sampleFreq));  // s
  waitMeasureReady =0;

   double measVoltage = 0.0;
      double vRange = 2.0;
   double dcVoltage = 0;
   double acVoltage = 0;
   double frequency = 1000;
   double phase = 0;


   vector<double> samples ;

   dispTestHeader(channel(), 122, "Testgenerator  - Force modulatet Voltage & Measure Voltage - not ready");

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   if (shortForceSense==1)
    	inst()->linkFS(sig());

   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);
   inst()->setVForce(sig(), 2.0 , 1.0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);
    inst()->setExtMeasTrigger(sig(), T_Soft);



//  ***************** 2 V force/measure Range   *************************************
    vRange = 2.0;
    dispString("V-Range = 2.0V");

 vRange	= 2.0;     dcVoltage = 0.0;
 frequency = 1000;  	acVoltage = 1.0;	 phase = 0;
 inst()->setVForce(sig(), vRange, dcVoltage);
 waitms(10);

   w1->setFrequency(frequency);
   w1->setPhaseOffset(phase);
   w1->setRange(vRange);
   w1->setAmplitude(acVoltage);
   inst()->setGeneratorWaveform(sig(), "W1");

    inst()->setGenerator(sig(), On);
   inst()->setMGate(sig(), On);
    waitms(10);
    breakpoint("Modulation On", 5);

    inst()->setMGate(sig(), Off);
    inst()->setGenerator(sig(), Off);
    breakpoint("Modulation Off", 5);

    waitms(10);
   inst()->setMGate(sig(), On);
   inst()->setGenerator(sig(), On);
    waitms(10);
    breakpoint("Modulation On   VR=2V  1kHz 1VAC ", 5);


 //  ------------------------------------------------------------------------------------------------------
 vRange	= 2.0;     dcVoltage = 0.0;
 frequency = 1000;  	acVoltage = vRange*0.1;	 phase = 0;
 inst()->setVForce(sig(), vRange, dcVoltage);
 waitms(10);

   w1->setFrequency(frequency);
   w1->setPhaseOffset(phase);
   w1->setRange(vRange);
   w1->setAmplitude(acVoltage);
   inst()->setGeneratorWaveform(sig(), "W1");
    breakpoint("Modulation On  VR=2V  1kHz 10%AC  ", 5);

  //  ------------------------------------------------------------------------------------------------------
 vRange	= 2.0;     dcVoltage = 0.0;
 frequency = 5000;  	acVoltage = vRange*0.1;	 phase = 0;
 inst()->setVForce(sig(), vRange, dcVoltage);
 waitms(10);

   w1->setFrequency(frequency);
   w1->setPhaseOffset(phase);
   w1->setRange(vRange);
   w1->setAmplitude(acVoltage);
   inst()->setGeneratorWaveform(sig(), "W1");
    breakpoint("Modulation On  VR=2V  5kHz 10%AC  ", 5);

 //  ------------------------------------------------------------------------------------------------------
 vRange	= 2.0;     dcVoltage = 0.0;
 frequency = 10000;  	acVoltage = vRange*0.1;	 phase = 0;
 inst()->setVForce(sig(), vRange, dcVoltage);
 waitms(10);

   w1->setFrequency(frequency);
   w1->setPhaseOffset(phase);
   w1->setRange(vRange);
   w1->setAmplitude(acVoltage);
   inst()->setGeneratorWaveform(sig(), "W1");
    breakpoint("Modulation On  VR=2V  10kHz 10%AC  ", 5);

  //  ------------------------------------------------------------------------------------------------------
 vRange	= 2.0;     dcVoltage = 0.0;
 frequency = 20000;  	acVoltage = vRange*0.1;	 phase = 0;
 inst()->setVForce(sig(), vRange, dcVoltage);
 waitms(10);

   w1->setFrequency(frequency);
   w1->setPhaseOffset(phase);
   w1->setRange(vRange);
   w1->setAmplitude(acVoltage);
   inst()->setGeneratorWaveform(sig(), "W1");
    breakpoint("Modulation On  VR=2V  20kHz 10%AC  ", 5);


    inst()->setGenerator(sig(), Off);
    inst()->setMGate(sig(), Off);
    breakpoint("Modulation On", 5);


    measVoltage = triggerAndMeasure("", 5, sig(), 0.0, waitMeasureReady);
//    checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	//  		 													"V= 2.00V;  VR=2V; IR=30mA");


   delete w1;

   inst()->setGenerator(sig(), Off);
   inst()->setMGate(sig(), Off);
   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   if (shortForceSense==1)
    	inst()->unlinkFS(sig());

   setdown();
   return result();




}	// TestGenerator::test()








// ***********************************************************************************
// ***********************************************************************************
// Here follow tests for pattern triggered stuff
// ***********************************************************************************
// ***********************************************************************************


//  ***************************************************************************
//  ***************************************************************************
//  basic check of trigger out to trigger in connection over backplane
//
//  VIS16 generates a static or dynamic trigger singnal on the TRIGGER_OUTx line and read the TRIGGER_INx line
//  The backplane have to route the TRIGGER_OUT to the TRIGGER_IN line
//
//  ***************************************************************************
//  ***************************************************************************

class TestTrigOutInConnection : public VIS16Test
{
   public:
      TestTrigOutInConnection ()
        : VIS16Test(130, "TestTrigOutInConnection") {};

      virtual bool test();
};

static TestTrigOutInConnection testTestTrigOutInConnection;

bool TestTrigOutInConnection::test()
{
#if 0
   const csc::UINT32 TestRegisterMap[] = { 0x000038, 0x178038,
                                 0x180038, 0x188038,  0x190038, 0x198038,  0x1A0038, 0x1A8038,  0x1B0038, 0x1B8038,
				 0x1C0038, 0x1C8038,  0x1D0038, 0x1D8038,  0x1E0038, 0x1E8038,  0x1F0038, 0x1F8038 };

   const csc::UINT32 TestRegister16bitWrite[] = {
                                 0x0000,
				 0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0020, 0x0040, 0x0080,
				 0x0100, 0x0200, 0x0400, 0x0800, 0x1000, 0x2000, 0x4000, 0x8000,
   				 0xFFFF};

    const csc::UINT32 TestRegister32bitWrite[] = {
                                 0x00000000,
				 0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
				 0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
				 0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
				 0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
   				 0xFFFFFFFF};
#endif

   const csc::UINT32 WalkingOne8bit[] = { 0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0xFF};


UINT32 	data =0;
UINT32 	dataComp =0;
UINT32 	readData = 0;
UINT32 	readFloatData = 0;
UINT32 	readShiftData = 0;

int 	hdrFlag=0;
int 	testNameflag=0;
char  	resultName[100];   // ="result";
std::string  	testName = "TrigOutIn BP";

UINT32 	trigTristateReg = 0xA00;
UINT32 	trigWriteDataReg = 0xA04;		//
UINT32 	trigReadDataReg = 0xA08;		// static read of trigger in data
UINT32 	trigReadFFDataReg = 0xA0C;	// read latched trigger in data, reset with a read
UINT32 	trigReadFloatDataReg = 0x1780B4;	// static read of the 16 VIS16 internal trigger lines

dispTestHeader(-1, 130, "Static BPM Trigger Out to In Connection");

		 // test static connection of TRIGGER_OUT lines through BPM to TRIGGER_IN

inst()-> writeReg(module(), slot(),  trigTristateReg, 0xFF00FF, 0);	// disable Levelshift Trigout
									// enable Trigin to Levelshift
									// switch on LVDS output driver

for ( int i = 0; i < 10 ; i++ )
	 {
	 data = WalkingOne8bit[i] << 8;

	 inst()-> writeReg(module(), slot(),  trigWriteDataReg, data,  0);	// static output
	 inst()-> readReg(module(), slot(),  trigReadDataReg, readData,  0);	// read static data
								// read bit[7..0]	read write Data at Trigin Input Buffer
								// read bit[15..8]	read write Data after output driver at TrigOut
								// read bit[23..16]	read write Data at Trigin Serialbuffinput
								// read bit[31..24]	internal write Data before output driver
	 inst()-> readReg(module(), slot(),  trigReadFloatDataReg, readFloatData,  0);// read static data of internal 16 lines

						// check for intern output and after output driver
	 dataComp = (WalkingOne8bit[i] <<24) + (WalkingOne8bit[i] <<8);
	 readShiftData = (readData ) & 0xFF00FF00;	// read bit[31..24 and 15..8]
         sprintf(resultName,"Out 0x%02X stat,Read Output ", (unsigned int) WalkingOne8bit[i] );
	 displayRegData( -1,  testName ,  testNameflag, resultName,  "", -8,  readShiftData, dataComp, dataComp, hdrFlag, 0);

						// check for retouted TriggerOut over BPM to TRIGIN1..8
						// and routing ti internal triggerlines Trig1..8
	 dataComp = (WalkingOne8bit[i] <<0) + (WalkingOne8bit[i] <<16);
	 readShiftData = (readData ) & 0x00FF00FF;	// read bit[23..16 and 7..0]
         sprintf(resultName,"Out 0x%02X stat,Read Input ", (unsigned int) WalkingOne8bit[i] );
	 displayRegData( -1,  testName ,  testNameflag, resultName,  "", -8,  readShiftData, dataComp, dataComp, hdrFlag, 0);


	 						// read internal Triggerlines after Trigerlines
	 dataComp = (WalkingOne8bit[i]);
	 readShiftData = (readFloatData) & 0xFFFF;		// read bit[15..0]
         sprintf(resultName,"Out 0x%02X stat,Read 16 int Trig", (unsigned int) WalkingOne8bit[i] );
	 displayRegData( -1,  testName ,  testNameflag, resultName,  "", -4,  readShiftData, dataComp, dataComp, hdrFlag, 0);
	 }
	inst()-> writeReg(module(), slot(),  trigWriteDataReg, 0,  0);	// no data at output


		 // test 10ns pulse connection of TRIGGER_OUT lines through BPM to TRIGGER_IN
for ( int i = 0; i < 10 ; i++ )
	 {
	 inst()-> writeReg(module(), slot(),  trigReadFFDataReg, 0,  0);	// clear latched dataregister

	 data = WalkingOne8bit[i] << 24;
	 dataComp = WalkingOne8bit[i];

	 inst()-> writeReg(module(), slot(),  trigWriteDataReg, data,  0);	// 10ns output
	 inst()-> readReg(module(), slot(),  trigReadFFDataReg, readData,  0);	// read latched data

	 						// read internal write Data before output driver
	 readShiftData = (readData >>8) & 0xFF;	// read bit[15..8]
         sprintf(resultName,"Out 0x%02X 10ns,Read Output", (unsigned int) WalkingOne8bit[i] );
	 displayRegData( -1,  testName ,  testNameflag, resultName,  "", -4,  readShiftData, dataComp, dataComp, hdrFlag, 0);

	 						// read write Data after output driver at TrigOut
	 readShiftData = (readData >>0) & 0xFF;		// read bit[7..0]
         sprintf(resultName,"Out 0x%02X 10ns,Read Input.  ", (unsigned int) WalkingOne8bit[i] );
	 displayRegData( -1,  testName ,  testNameflag, resultName,  "", -4,  readShiftData, dataComp, dataComp, hdrFlag, 0);
	 }
	inst()-> writeReg(module(), slot(),  trigWriteDataReg, 0,  0);	// no data at output



// prepare internal Trigger path from  Levelshift Input over internal Triggerlines 9..16 and return on Triggerout path
// read back before Trigout buffer
testName = "Trig internal";	// show new testname
testNameflag=0;

inst()-> writeReg(module(), slot(),  trigTristateReg, 0x00ffff00);	// 0..7 disable trigin
									// 8..15 enable Trigout from levelshift
									// 16..23 enable LVDS output driver - for debug
									// 24..31 mux to Trigin

			// connect Triggerline 9..16 to TRIGIN 1..8   temp later with api
inst()-> writeReg(module(), slot(),  0x178a60, 0, 0);
inst()-> writeReg(module(), slot(),  0x178a64, 1, 0);
inst()-> writeReg(module(), slot(),  0x178a68, 2, 0);
inst()-> writeReg(module(), slot(),  0x178a6C, 3, 0);
inst()-> writeReg(module(), slot(),  0x178a70, 4, 0);
inst()-> writeReg(module(), slot(),  0x178a74, 5, 0);
inst()-> writeReg(module(), slot(),  0x178a78, 6, 0);
inst()-> writeReg(module(), slot(),  0x178a7C, 7, 0);


		 // test static connection of internal trigger lines
for ( int i = 0; i < 10 ; i++ )
	 {
	 data = WalkingOne8bit[i] << 0;
	 dataComp = (WalkingOne8bit[i]<<16) + (WalkingOne8bit[i]<<24);

//if (i==0) {
//inst()-> readReg(module(), slot(),  0x1780b8, counterData1,  0);	// read static data
//inst()-> readReg(module(), slot(),  0xa10, counterData2,  0);	// read static data
//LOGFILE << "data1: " << (counterData1 >> 0) << endl;
//LOGFILE << "data2: " << (counterData2 >> 16) << endl;
//}

	 inst()-> writeReg(module(), slot(),  trigWriteDataReg, data,  0);	// static output
	 inst()-> readReg(module(), slot(),  trigReadDataReg, readData,  0);	// read static data
	 inst()-> readReg(module(), slot(),  trigReadFloatDataReg, readFloatData,  0);// read static data of internal 16 lines


	 						// read internal data before output buffer
							// read bit [23..16] static input before levelshift
	 readShiftData = (readData) & 0xFFFF0000;	// read bit[31..24] static output before outputbuffer
         sprintf(resultName,"In 0x%02X stat,Read static   ", (unsigned int) WalkingOne8bit[i] );
	 displayRegData( -1,  testName ,  testNameflag, resultName,  "", -8,  readShiftData, dataComp, dataComp, hdrFlag, 0);

 	 dataComp = (WalkingOne8bit[i]<<8) + (WalkingOne8bit[i]<<0);
	 readShiftData = (readFloatData) & 0xFFFF;		// read bit[15..0]
         sprintf(resultName,"Out 0x%02X stat,Read 16 int Trig", (unsigned int) WalkingOne8bit[i] );
	 displayRegData( -1,  testName ,  testNameflag, resultName,  "", -4,  readShiftData, dataComp, dataComp, hdrFlag, 0);

//if (i==0) {
//inst()-> readReg(module(), slot(),  0x1780b8, counterData1,  0);	// read static data
//inst()-> readReg(module(), slot(),  0xa10, counterData2,  0);	// read static data
//LOGFILE << "data1: " << (counterData1 >> 0) << endl;
//LOGFILE << "data2: " << (counterData2 >> 16) << endl;
//}
	}
	inst()-> writeReg(module(), slot(),  trigWriteDataReg, 0,  0);	// no data at output

		 // test 10ns pulse connection of internal trigger lines
for ( int i = 0; i < 10 ; i++ )
	 {
	 data = WalkingOne8bit[i] << 16;
	 dataComp = (WalkingOne8bit[i]<<0) + (WalkingOne8bit[i]<<8);


	 inst()-> writeReg(module(), slot(),  trigReadFFDataReg, 0,  0);	// clear latched dataregister

	 inst()-> writeReg(module(), slot(),  trigWriteDataReg, data,  0);	// static output
	 inst()-> readReg(module(), slot(),  trigReadFFDataReg, readData,  0);	// read latched data
	 inst()-> readReg(module(), slot(),  trigReadFloatDataReg, readFloatData,  0);// read static data of internal 16 lines

	 						// read internal latched data before output buffer
							// read bit [7..0] input before levelshift
	 readShiftData = (readData) & 0xFFFF;		// read bit[15..8] output before outputbuffer
         sprintf(resultName,"In 0x%02X 10ns,Read latch   ", (unsigned  int) WalkingOne8bit[i] );
	 displayRegData( -1,  testName ,  testNameflag, resultName,  "", -4,  readShiftData, dataComp, dataComp, hdrFlag, 0);
	 						// read write Data after output driver at TrigOut
	 }
	inst()-> writeReg(module(), slot(),  trigWriteDataReg, 0,  0);	// no data at output

			// Set default Triggerline 9..16 to 0   temp later with api
inst()-> writeReg(module(), slot(),  0x178a60, 0x20, 0);
inst()-> writeReg(module(), slot(),  0x178a64, 0x20, 0);
inst()-> writeReg(module(), slot(),  0x178a68, 0x20, 0);
inst()-> writeReg(module(), slot(),  0x178a6C, 0x20, 0);
inst()-> writeReg(module(), slot(),  0x178a70, 0x20, 0);
inst()-> writeReg(module(), slot(),  0x178a74, 0x20, 0);
inst()-> writeReg(module(), slot(),  0x178a78, 0x20, 0);
inst()-> writeReg(module(), slot(),  0x178a7C, 0x20, 0);

inst()-> writeReg(module(), slot(),  trigTristateReg, 0xFFFF, 0);	// switch off LVDS output driver

return result();

}	// TestTestRegister::test()







//  ***************************************************************************
//  check output leakage currents on each channel regarding other channels and CAL_BUS
//
//  -  switch each channel to 0V on output
//  -  set CAL_BUS to AGND;  short calbus to over 10R and Force and Sense
//
//  goal:   find worce relays to CAL_BUS and worce output connectors regarding leakage currents
//  ***************************************************************************
// testStart
class outputLeakageCurrent : public VIS16Test
{
   public:
      outputLeakageCurrent()
        : VIS16Test(150, "Output Leakage Current") {};

      virtual bool test();
};

static outputLeakageCurrent testoutputLeakageCurrent;

bool outputLeakageCurrent::test()
{
   double 	iRange = 300e-9;
   double 	pClamp = 300e-9;
   double	nClamp = -300e-9;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		samplePeriods  = 1;
   double	sampleFreq  = 20000;
   double	absMaxLim = 12e-9;	// 5GOhm @ 60V -
//  double	absMaxLim = 6e-9;	// 10GOhm @ 60V - Production intern
 
   double measCurrent = 0.0;
   int	ch=0;
   char strBpMessage[255];
   int	hdrFlag = 0;
   int	testNameflag = 0;
   std::string	testName = "Output Leakage";
   std::string	unit = "nA";

   dispTestHeader(-1, 150, "outputLeakageCurrent  - Force +-60V per Channel and measure Current");

						// setup all channels to 0V and measurements
   inst()->setIClamp(sig(allChannels()), iRange, pClamp, nClamp);
   inst()->setVForce(sig(allChannels()), 60.0, 0.0);
   inst()->linkFS(sig(allChannels()));			// short internal force & sense
     
   inst()->setMeasMode(sig(allChannels()), Current);
   inst()->setMeasFilter(sig(allChannels()), measFilter);
    inst()->setDelay(sig(allChannels()), 0.0);
   inst()->setSampleFrequency(sig(allChannels()), sampleFreq);
   inst()->setPeriods(sig(allChannels()), samplePeriods);
    inst()->setExtMeasTrigger(sig(allChannels()), T_Soft);

   inst()->setAGNDToCalBus(module(), slot(), true, true);	// connect calbus to AGND
   inst()->setCalibrationLoads(module(), slot(), St10R);      // select load
   inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off,  true);
   waitms(1);
      
   inst()->setOGateLow(sig(allChannels()), On);
   inst()->setOGateHigh(sig(allChannels()), On);
   inst()->setVIGates(sig(allChannels()), On, On);	  

// loop for all Channels to +/-60V and measure current

 	for ( ch = 0; ch <= 15 ; ch++ )
	{
 		inst()->setVForce(sig(ch), 60.0, 60.0);

		sprintf(strBpMessage,"+60V at Channel %2d", ch);
    		measCurrent = triggerAndMeasure(strBpMessage, 5, sig(ch), 50e-3 , 0.0);
		measCurrent = normToUnit ( unit, measCurrent);

//   		checkAndDispResultCurr(measCurrent, -absMaxLim*0.1, absMaxLim, strBpMessage);
		displayDcDataAbslimit( ch, testName, testNameflag, strBpMessage, unit, 2, measCurrent,
				normToUnit (unit,-absMaxLim*0.1), normToUnit (unit,absMaxLim), hdrFlag, 0);

  		inst()->setVForce(sig(ch), 60.0, -60.0);
		sprintf(strBpMessage,"-60V at Channel %2d", ch);
   		measCurrent = triggerAndMeasure(strBpMessage, 5, sig(ch), 100e-3 , 0.0);
		measCurrent = normToUnit ( unit, measCurrent);

//   		checkAndDispResultCurr(measCurrent, -absMaxLim, absMaxLim*0.1, strBpMessage);
		displayDcDataAbslimit( ch, testName, testNameflag, strBpMessage, unit, 2, measCurrent,
				normToUnit (unit,-absMaxLim), normToUnit (unit,absMaxLim*0.1), hdrFlag, 0);

  		inst()->setVForce(sig(ch), 60.0, 0.0);
		CSCUtilImpl::DMD_wait(50e-3);

	}  // for channel
	

// *******   open channel to calbus and cal Load   ******************
   inst()->setCalibrationLoads(module(), slot(), StLoadNone);
   inst()->setChannelToCalBus(module(), slot(), 0, Off, Off, Off, Off, true);
   inst()->setAGNDToCalBus(module(), slot(), false, false);		// open AGND from Calbus

   inst()->setVIGates(sig(allChannels()), Off, Off);
   inst()->setOGateHigh(sig(allChannels()), Off);
   inst()->setOGateLow(sig(allChannels()), Off);

   setdown();

   return result();
}





//  ***************************************************************************
//  ***************************************************************************
//  VComp Test   go/nogo Test of Voltage Comparators
//  ***************************************************************************
//  ***************************************************************************
// testStart
class VCompTestGoNogo : public VIS16Test
{
   public:
      VCompTestGoNogo()
        : VIS16Test(160, "VCompTestGoNogo") {};

      virtual bool test();
};


static VCompTestGoNogo testVCompTestGoNogo;


bool VCompTestGoNogo::test()
{
double	iRange = 0.030;
double 	pClamp = 0.0250;
double	nClamp = -0.020;

double  compVoltageAtEnd;
long	readCompSwiched;
int	testNr = 1;
int	nrOfReadings = 10;
int	hystereseOn = 0;
int	nrOfIntegrations = 1;


 struct  setup_t   { 	long		CompNr;		//	1=Voh,   2 Vol
			double		forceRange;
			double		forceValue;
			char*		unit;
			double		fsrError;	// limit in % FSR
			char*		resultName;
			};

				     			// vRange, voltage, delay, load,  adr,  limit,  limitrange  
    const  setup_t   setupPar[]  =   {
	//   CompNr,  vRange,  voltage,  fsrError,   resultname
		{1,	2.0,	-2.0,	"V",	1.0,	"V1 - Voh  @-2.0V  VR=2V" 	},
		{1,	2.0,	0.0,	"V",	1.0,	"V1 - Voh  @ 0.0V  VR=2V" 	},
		{1,	2.0,	2.0,	"V",	1.0,	"V1 - Voh  @ 2.0V  VR=2V" 	},
		{2,	2.0,	-2.0,	"V",	1.0,	"V2 - Vol  @-2.0V  VR=2V" 	},
		{2,	2.0,	0.0,	"V",	1.0,	"V2 - Vol  @ 0.0V  VR=2V" 	},
		{2,	2.0,	2.0,	"V",	1.0,	"V2 - Vol  @ 2.0V  VR=2V" 	},

		{1,	6.0,	-6.0,	"V",	1.0,	"V1 - Voh  @-6.0V  VR=6V" 	},
		{1,	6.0,	0.0,	"V",	1.0,	"V1 - Voh  @ 0.0V  VR=6V" 	},
		{1,	6.0,	6.0,	"V",	1.0,	"V1 - Voh  @ 6.0V  VR=6V" 	},
		{2,	6.0,	-6.0,	"V",	1.0,	"V2 - Vol  @-6.0V  VR=6V" 	},
		{2,	6.0,	0.0,	"V",	1.0,	"V2 - Vol  @ 0.0V  VR=6V" 	},
		{2,	6.0,	6.0,	"V",	1.0,	"V2 - Vol  @ 6.0V  VR=6V" 	},

		{1,	20.0,	-20.0,	"V",	1.0,	"V1 - Voh  @-20.0V  VR=20V" 	},
		{1,	20.0,	0.0,	"V",	1.0,	"V1 - Voh  @ 0.0V   VR=20V" 	},
		{1,	20.0,	20.0,	"V",	1.0,	"V1 - Voh  @ 20.0V  VR=20V" 	},
		{2,	20.0,	-20.0,	"V",	1.0,	"V2 - Vol  @-20.0V  VR=20V" 	},
		{2,	20.0,	0.0,	"V",	1.0,	"V2 - Vol  @ 0.0V   VR=20V" 	},
		{2,	20.0,	20.0,	"V",	1.0,	"V2 - Vol  @ 20.0V  VR=20V" 	},

		{1,	60.0,	-60.0,	"V",	1.0,	"V1 - Voh  @-60.0V  VR=60V" 	},
		{1,	60.0,	0.0,	"V",	1.0,	"V1 - Voh  @  0.0V  VR=60V" 	},
		{1,	60.0,	60.0,	"V",	1.0,	"V1 - Voh  @ 60.0V  VR=60V" 	},
		{2,	60.0,	-60.0,	"V",	1.0,	"V2 - Vol  @-60.0V  VR=60V" 	},
		{2,	60.0,	0.0,	"V",	1.0,	"V2 - Vol  @  0.0V  VR=60V" 	},
		{2,	60.0,	60.0,	"V",	1.0,	"V2 - Vol  @ 60.0V  VR=60V" 	},
		};
		
	int 	maxSteps = 24;
	int	hdrFlag = 0;
	int	testNameflag = 0;
	std::string	testName = "V-Comparator";




   dispTestHeader(channel(), 160, "VCompTestGoNogo - Test Voltage Comparators");

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->linkFS(sig());
   inst()->setSlewRate(sig(), Fast);		
   inst()->setSettlingTime(sig(), Fast);
   inst()->setVForce(sig(), 2.0, 0.0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);


 	for ( int i = 0; i < testNr ; i++ )
 {
	for ( int step = 0; step < maxSteps ; step++ )
	{

	 checkVCompBinarySearch(sig(),
					setupPar[step].CompNr, 		// number of Comp 1=V1,   2=V2
					setupPar[step].forceRange, 	// force and meas range  2V,6V, 20V, 60V
					setupPar[step].forceValue, 	// forced voltage = expected comparator switch voltage
					nrOfReadings,			// number of digital reading per voltage
			 		nrOfIntegrations,		// number of complete measurements
					hystereseOn,			// measure without hysterese
					readCompSwiched,
					compVoltageAtEnd ,
					setupPar[step].resultName	// message for breakpoint
					);

	displayDcData(channel(), testName, testNameflag, setupPar[step].resultName, setupPar[step].unit, 3,
	   		setupPar[step].forceValue, compVoltageAtEnd,
		   	100,100,0,0,1, setupPar[step].fsrError, 2*setupPar[step].forceRange, hdrFlag, 0);

  }		// for steps - run all ranges
  }	// for testNr

   inst()->setVLimitHi(sig(), 2.1, 2.0);	 // 	set voh comparator to fs
   inst()->setVLimitLo(sig(), 2.1, 2.0);	 // 	set vol comparator to fs

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   

   return result();
}




//  ***************************************************************************
//  ***************************************************************************
//  VComp Test   go/nogo Test of Voltage Comparators
//  ***************************************************************************
//  ***************************************************************************
// testStart
class ICompTestGoNogo : public VIS16Test
{
   public:
      ICompTestGoNogo()
        : VIS16Test(161, "IComparatorTestGoNogo") {};

      virtual bool test();
};


static ICompTestGoNogo testICompTestGoNogo;


bool ICompTestGoNogo::test()
{
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	 nClamp = -0.020;
   double vRange =6;			// select  voltage range
   double voltage = 5;			// select  voltage
   
   double     compVoltageAtEnd;
   long		readCompSwiched;
   
	int	testNr = 1;
	int	nrOfReadings = 10;
	int	hystereseOn = 0;
	int	nrOfIntegrations = 1;
	

 struct  setup_t   { 	long			CompNr;		//	1=Voh,   2 Vol
			double			forceRange;
			double		 	forceValue;
			char*		unit;
			double			fsrError;	// limit in % FSR
			CSCVIS16StCalLoad	load;              //   StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
			char*			resultName;
			};
				     
				     			// vRange, voltage, delay, load,  adr,  limit,  limitrange  
    const  setup_t   setupPar[]  =   {
		//   CompNr,  vRange,  voltage,    fsrlimit,   helptext

		{3,	300e-9,	-300e-9,	"nA",	0.5,	St10M,	"I1 - IOH  @ -300nA  IR=300nA" 	},
		{3,	300e-9,	300e-9*0.01,	"nA",	0.5,	St10M,	"I1 - IOH  @    0nA  IR=300nA" 	},
		{3,	300e-9,	300e-9,		"nA",	0.5,	St10M,	"I1 - IOH  @ -300nA  IR=300nA" 	},
		{4,	300e-9,	-300e-9,	"nA",	0.5,	St10M,	"I2 - IOL  @ -300nA  IR=300nA" 	},
		{4,	300e-9,	300e-9*0.01,	"nA",	0.5,	St10M,	"I2 - IOL  @    0nA  IR=300nA" 	},
		{4,	300e-9,	300e-9,		"nA",	0.5,	St10M,	"I2 - IOL  @ -300nA  IR=300nA" 	},

		{3,	3e-6,	-3e-6,		"uA",	0.5,	St1M,	"I1 - IOH  @   -3uA  IR=3uA" 	},
		{3,	3e-6,	3e-6*0.01,	"uA",	0.5,	St1M,	"I1 - IOH  @    0uA  IR=3uA" 	},
		{3,	3e-6,	3e-6,		"uA",	0.5,	St1M,	"I1 - IOH  @   -3uA  IR=3uA" 	},
		{4,	3e-6,	-3e-6,		"uA",	0.5,	St1M,	"I2 - IOL  @   -3uA  IR=3uA" 	},
		{4,	3e-6,	3e-6*0.01,	"uA",	0.5,	St1M,	"I2 - IOL  @    0uA  IR=3uA" 	},
		{4,	3e-6,	3e-6,		"uA",	0.5,	St1M,	"I2 - IOL  @   -3uA  IR=3uA" 	},

		{3,	300e-6,	-300e-6,	"uA",	0.5,	St10K,	"I1 - IOH  @ -300uA  IR=300uA" 	},
		{3,	300e-6,	300e-6*0.01,	"uA",	0.5,	St10K,	"I1 - IOH  @    0uA  IR=300uA" 	},
		{3,	300e-6,	300e-6,		"uA",	0.5,	St10K,	"I1 - IOH  @ -300uA  IR=300uA" 	},
		{4,	300e-6,	-300e-6,	"uA",	0.5,	St10K,	"I2 - IOL  @ -300uA  IR=300uA" 	},
		{4,	300e-6,	300e-6*0.01,	"uA",	0.5,	St10K,	"I2 - IOL  @    0uA  IR=300uA" 	},
		{4,	300e-6,	300e-6,		"uA",	0.5,	St10K,	"I2 - IOL  @ -300uA  IR=300uA" 	},

   		{3,	3e-3,	-3e-3,		"mA",	0.5,	St1K,	"I1 - IOH  @   -3mA  IR=3mA" 	},
		{3,	3e-3,	3e-3*0.01,	"mA",	0.5,	St1K,	"I1 - IOH  @    0mA  IR=3mA" 	},
		{3,	3e-3,	3e-3,		"mA",	0.5,	St1K,	"I1 - IOH  @   -3mA  IR=3mA" 	},
		{4,	3e-3,	-3e-3,		"mA",	0.5,	St1K,	"I2 - IOL  @   -3mA  IR=3mA" 	},
		{4,	3e-3,	3e-3*0.01,	"mA",	0.5,	St1K,	"I2 - IOL  @    0mA  IR=3mA" 	},
		{4,	3e-3,	3e-3,		"mA",	0.5,	St1K,	"I2 - IOL  @   -3mA  IR=3mA" 	},

		{3,	30e-3,	-30e-3,		"mA",	0.5,	St100R,	"I1 - IOH  @  -30mA  IR=30mA" 	},
		{3,	30e-3,	30e-3*0.01,	"mA",	0.5,	St100R,	"I1 - IOH  @    0mA  IR=30mA" 	},
		{3,	30e-3,	30e-3,		"mA",	0.5,	St100R,	"I1 - IOH  @  -30mA  IR=30mA" 	},
		{4,	30e-3,	-30e-3,		"mA",	0.5,	St100R,	"I2 - IOL  @  -30mA  IR=30mA" 	},
		{4,	30e-3,	30e-3*0.01,	"mA",	0.5,	St100R,	"I2 - IOL  @    0mA  IR=30mA" 	},
		{4,	30e-3,	30e-3,		"mA",	0.5,	St100R,	"I2 - IOL  @  -30mA  IR=30mA" 	},

		{3,	300e-3,	-300e-3,	"mA",	0.5,	St10R,	"I1 - IOH  @ -300mA  IR=300mA" 	},
		{3,	300e-3,	300e-3*0.01,	"mA",	0.5,	St10R,	"I1 - IOH  @    0mA  IR=300mA" 	},
		{3,	300e-3,	300e-3,		"mA",	0.5,	St10R,	"I1 - IOH  @ -300mA  IR=300mA" 	},
		{4,	300e-3,	-300e-3,	"mA",	0.5,	St10R,	"I2 - IOL  @ -300mA  IR=300mA" 	},
		{4,	300e-3,	300e-3*0.01,	"mA",	0.5,	St10R,	"I2 - IOL  @    0mA  IR=300mA" 	},
		{4,	300e-3,	300e-3,		"mA",	0.5,	St10R,	"I2 - IOL  @ -300mA  IR=300mA" 	},
		};

	int 	maxSteps = 36;
	int	hdrFlag = 0;
	int	testNameflag = 0;
	std::string	testName = "I-Comparator";


   dispTestHeader(channel(), 161, "ICompTestGoNogo - Test Current Comparators");

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->linkFS(sig());
   inst()->setSlewRate(sig(), Fast);		
   inst()->setSettlingTime(sig(), Fast);
   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
//     inst()->setVIGates(sig(), On, On);

 					// connect output to loads and low to AGND	   
   inst()->setAGNDToCalBus(module(), slot(), true, true);		// connect calbus to AGND
   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);


 	for ( int i = 0; i < testNr ; i++ )
 {

	for ( int step = 0; step < maxSteps ; step++ )
	{

	inst()->setVIGates(sig(), Off, Off);
	inst()->setCalibrationLoads(module(), slot(), setupPar[step].load);      // select load
   	waitms(1);

	 checkVCompBinarySearch(sig(), 
					setupPar[step].CompNr, 		// number of Comp 1=V1,   2=V2
					setupPar[step].forceRange, 	// force and meas range  2V,6V, 20V, 60V
					setupPar[step].forceValue, 	// forced voltage = expected comparator switch voltage
					nrOfReadings,			// number of digital reading per voltage
			 		nrOfIntegrations,		// number of complete measurements
					hystereseOn,			 // measure without hysterese
					readCompSwiched,
					compVoltageAtEnd,
			 		setupPar[step].resultName	// message for breakpoint
					);

	displayDcData(channel(), testName, testNameflag, setupPar[step].resultName, setupPar[step].unit, 3,
	   		normToUnit ( setupPar[step].unit, setupPar[step].forceValue),
			normToUnit ( setupPar[step].unit, compVoltageAtEnd),
		   	100,100,0,0,1, setupPar[step].fsrError,
			2*normToUnit ( setupPar[step].unit, setupPar[step].forceRange),
			hdrFlag, 0);

//	  	  checkAndDisp(readCompSwiched, 1,1,  	"CompV1 switched ok at level @1V");

  }		// for steps - run all ranges

 }	// for testNr

   // *******   open channel to calbus and cal Load   ******************
   inst()->setVIGates(sig(), Off, Off);

   inst()->setCalibrationLoads(module(), slot(), StLoadNone);
   inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
   inst()->setAGNDToCalBus(module(), slot(), false, false);		// open AGND from Calbus
      
   inst()->setVLimitHi(sig(), -2.1, 2.0);	 // 	set voh comparator to fs
   inst()->setVLimitLo(sig(), -2.1, 2.0);	 // 	set vol comparator to fs
   inst()->setILimitHi(sig(), -3.3e-6,3e-6);	 // 	set ioh comparator to fs
   inst()->setILimitLo(sig(), -3.3e-6,3e-6);	 // 	set iol comparator to fs

   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   

   return result();
}




// ***********************************************************************************
//   run comparator tests for all 16 channels
//
// ***********************************************************************************

class Testsequence_AllComparators : public VIS16Test
{
   public:
      Testsequence_AllComparators ()
        : VIS16Test(169, "Run all Comparator Tests") {};

      virtual bool test();
};

static Testsequence_AllComparators testTestsequence_AllComparators;

bool Testsequence_AllComparators::test()
{
      int startCh = 0;
      int stopCh = 15;
      int ch = 0;


   //	for ( int i = 0; i < loops ; i++ )
      {
      	for ( ch = startCh; ch <= stopCh; ch++ )
	{
		cout << "Run Voltage Comparator Tests         Channel: " << ch << endl;
 		testVCompTestGoNogo.run(ch);

		cout << "Run Current Comparator Tests         Channel: " << ch << endl;
 		testICompTestGoNogo.run(ch);

	}    // for ch
}
   return result();
}






//  ***************************************************************************
//  ***************************************************************************
//  VComp Test   go/nogo Test of Voltage Comparators
//  ***************************************************************************
//  ***************************************************************************
// testStart
class tmsBaseTest : public VIS16Test
{
   public:
      tmsBaseTest()
        : VIS16Test(170, "tmsBaseTest") {};

      virtual bool test();
};


static tmsBaseTest testtmsBaseTest;


bool tmsBaseTest::test()
{

int	testNr = 1;


 struct  setup_t   {
      int      nr;
      char*    testName;
      char*    resultName;
      char*    mode;                      //  F=FC;   I=IC
      double   period;                         // gatetime
      vis16::CSCVIS16TriggerLine busInput;     // switch trigger to local trigger bus
      vis16::CSCVIS16TriggerLine startInput;
      CSC::DMD::CSCPolarity      startSlope;  // only for IC
      vis16::CSCVIS16TriggerLine stopInput;  // only for IC
      CSC::DMD::CSCPolarity      stopSlope;  // only for IC
      vis16::CSCVIS16TriggerLine armInput;
      CSC::DMD::CSCPolarity      armSlope;  // only for IC
      char*		unit;
      double   LL;       // lower limit
      double   UL;      // upper limit
   };

   // vRange, voltage, delay, load,  adr,  limit,  limitrange
    const  setup_t   setupPar[]  =   {
	//   tn,  resName,     startIn,   startSlope, stopIn, stopSlope, armIn, armSlope,
{1,"FC Countbase",
      "100Hz  CHint->FC, tm=100ms",   "F", 100e-3, TrgNone, Sync100Hz, POSITIVE, Sync100Hz, POSITIVE, TrgNone, POSITIVE, "Hz" , 99.9999, 100.0001  },
{2,"","100kHz CHint->FC, tm=1ms",    "F", 1e-3,  TrgNone, Sync100kHz, POSITIVE, Sync100kHz, POSITIVE, TrgNone, POSITIVE, "Hz" , 99999.9, 100000.1  },
{3,"","100Hz Trg0 local->FC, tm=100ms",   "F", 100e-3, Sync100Hz, Trg0, POSITIVE, Trg0, POSITIVE, TrgNone, POSITIVE, "Hz" , 99.9999, 100.0001  },

{4,"","100kHz Trg0 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg0, POSITIVE,  Trg0, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{5,"","100kHz Trg1 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg1, POSITIVE,  Trg1, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{6,"","100kHz Trg2 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg2, POSITIVE,  Trg2, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{7,"","100kHz Trg3 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg3, POSITIVE,  Trg3, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{8,"","100kHz Trg4 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg4, POSITIVE,  Trg4, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{9,"","100kHz Trg5 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg5, POSITIVE,  Trg5, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{10,"","100kHz Trg6 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg6, POSITIVE,  Trg6, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{11,"","100kHz Trg7 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg7, POSITIVE,  Trg7, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{12,"","100kHz Trg8 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg8, POSITIVE,  Trg8, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{13,"","100kHz Trg9 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg9, POSITIVE,  Trg9, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{14,"","100kHz Trg10 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg10, POSITIVE,  Trg10, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{15,"","100kHz Trg11 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg11, POSITIVE,  Trg11, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{16,"","100kHz Trg12 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg12, POSITIVE,  Trg12, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{17,"","100kHz Trg13 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg13, POSITIVE,  Trg13, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{18,"","100kHz Trg14 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg14, POSITIVE,  Trg14, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },
{19,"","100kHz Trg15 local->FC, tm=1ms",   "F", 1e-3,   Sync100kHz,  Trg15, POSITIVE,  Trg15, POSITIVE, TrgNone, POSITIVE, "Hz" , 100000.0, 100000.0   },

{20,"IC Countbase",
      "100kHz Sync CHint->IC, rise/rise",   "I",   50e-6 , TrgNone, Sync100kHz, POSITIVE, Sync100kHz, POSITIVE, TrgNone, NEGATIVE, "us" , 10.0, 10.0  },
{21,"","100kHz Sync CHint->IC, rise/fall",   "I",  50e-6 , TrgNone, Sync100kHz, POSITIVE, Sync100kHz, NEGATIVE, TrgNone, NEGATIVE, "us" , 0.01,  0.01  },
{22,"","100kHz Sync CHint->IC, fall/rise",   "I",  50e-6, TrgNone, Sync100kHz, NEGATIVE, Sync100kHz, POSITIVE, TrgNone, NEGATIVE, "us" , 9.99,  9.99  },

  };
   int 	maxSteps = 22;
   int	hdrFlag = 0;
   int	testNameflag = 0;
//	std::string	testName = "V-Comparator";
   double   measValue;


   dispTestHeader(channel(), 170, "tmsBaseTest - TMS basic tests");

#if 0

tmsSetStartLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line)
void CSCVIS16Type::tmsSignalClear(csc::SignalID sigID)
void CSCVIS16Type::tmsSetStartLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line)
void CSCVIS16Type::tmsSetStopLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line)
void CSCVIS16Type::tmsFcTrigger(csc::SignalID sigID)
unsigned long CSCVIS16Type::tmsFcGetStatus(csc::SignalID sigID)
double CSCVIS16Type::tmsFcGetMeasData(csc::SignalID sigID)
void CSCVIS16Type::tmsFcSetMeasPeriod(csc::SignalID sigID, const double period)
void CSCVIS16Type::setTriggerSource(csc::UINT32 module, csc::UINT32 slot, int internalLine, int source, csc::UINT32 channel)

#endif

 	for ( int i = 0; i < testNr ; i++ )
 {
	for ( int step = 0; step < maxSteps ; step++ )
	{

   if (setupPar[step].testName!="")  testNameflag = 0;  // enable new testname

   if  (setupPar[step].mode=="F")      // FC counter
      {
         if  (setupPar[step].busInput!=TrgNone)       // switch signal from channel 0 to local trigger bus
            inst()->setTriggerSource(module(), slot(), setupPar[step].startInput, setupPar[step].busInput, 0);
         inst()->tmsSetStartLine(sig(),setupPar[step].startInput);
         inst()->tmsFcSetMeasPeriod(sig(),setupPar[step].period);

         inst()->tmsFcTrigger(sig());
         CSCUtilImpl::DMD_wait(setupPar[step].period *1.1);

         if (channel() != allChannels()) {
            measValue = inst()->tmsFcGetMeasData(sig());
            measValue = normToUnit ( setupPar[step].unit, measValue);
            displayDcDataAbslimit( channel(), setupPar[step].testName, testNameflag, setupPar[step].resultName,                     setupPar[step].unit, 3,
                  measValue, setupPar[step].LL, setupPar[step].UL, hdrFlag, 0);
         }
         else {
            for ( int ch = 0; ch < 16 ; ch++ )   {
               measValue = inst()->tmsFcGetMeasData(sig(ch));
               measValue = normToUnit ( setupPar[step].unit, measValue);
               displayDcDataAbslimit( ch,  setupPar[step].testName, testNameflag, setupPar[step].resultName,                           setupPar[step].unit, 3,
                     measValue, setupPar[step].LL, setupPar[step].UL, hdrFlag, 0);
               }	// read each channel
            }


      }
   if  (setupPar[step].mode=="I")      // IC counter
      {
         if  (setupPar[step].busInput!=TrgNone)       // switch signal from channel 0 to local trigger bus
           inst()->setTriggerSource(module(), slot(), setupPar[step].startInput, setupPar[step].busInput, 0);
         inst()->tmsSetStartLine(sig(),setupPar[step].startInput);
         inst()->tmsIcSetStartSlope(sig(),setupPar[step].startSlope);
         inst()->tmsSetStopLine(sig(),setupPar[step].stopInput);
         inst()->tmsIcSetStopSlope(sig(),setupPar[step].stopSlope);
 //        tmsSetStopSlope(sig(),setupPar[step].armSlope);

         {         // softarm mit max 5s timeout
         inst()->tmsIcTrigger(sig());
         CSCUtilImpl::DMD_wait(setupPar[step].period *1.1);
         }

         {            // hardware armTimer
        // inst()->tmsIcSetArmTrigger(sig(),setupPar[step].armInput,false);
        // inst()->tmsIcSetArmTimer(sig(),0.0,setupPar[step].period,T_Line);
         // wait for trigger
         }
        if (channel() != allChannels()) {
            measValue = inst()->tmsIcGetMeasData(sig());
            measValue = normToUnit ( setupPar[step].unit, measValue);
            displayDcDataAbslimit( channel(), setupPar[step].testName, testNameflag, setupPar[step].resultName, setupPar[step].unit, 3,
                  measValue, setupPar[step].LL, setupPar[step].UL, hdrFlag, 0);
         }
         else {
            for ( int ch = 0; ch < 16 ; ch++ )   {
               measValue = inst()->tmsIcGetMeasData(sig(ch));
               measValue = normToUnit ( setupPar[step].unit, measValue);
               displayDcDataAbslimit( ch,  setupPar[step].testName, testNameflag, setupPar[step].resultName, setupPar[step].unit, 3,
                     measValue, setupPar[step].LL, setupPar[step].UL, hdrFlag, 0);
               }	// read each channel
            }

      }

  }		// for steps - run all ranges
  }	// for testNr


   // event future reset local Triggerbus

   return result();
}






//  ***************************************************************************
//  ***************************************************************************
//  Current CMRR Test
//
//  Measure Current in 300nA Range at Voltages  -60V, 0V and +60V
//
//  measure with Multiple Measurement in parallel mode
//
//  changes;   sampleFrq to 100kHz,  filter 21kHz
//  ***************************************************************************
//  ***************************************************************************
// test000Start

class checkCurrentCMRR : public VIS16Test
{
   public:
      checkCurrentCMRR()
        : VIS16Test(180, "Current CMRR Test") {};

      virtual bool test();
};

static checkCurrentCMRR testcheckCurrentCMRR;

bool checkCurrentCMRR::test()
{
   long 	shortForceSense = 1;
   double 	iRange = 300e-9;
   double 	pClamp = 300e-9;
   double	nClamp = -300e-9;
   double   vRange = 60.0;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		sampleCount  = 100;		// numeric measurement
   double	sampleFreq  = 100e3;		// in Hz
   double	absMaxLim, relMaxLim;
   double	waitMeasureReady =0;
   long		testNr	= 1;			// number of  measurements per voltage
   double 	measCurrent, CMRRCurrent, absCurrent;

   int		hdrFlag = 0;
   int		testNameflag = 0;
   int 		breakLevel = 5;
   char		breakMsg[255];
   char*	breakMsg1 = "ForceVoltage - meas with ADC multiple - ";
   std::string 	testName = "Current CMRR / Output Leakage Test";


struct  setup_t   {
   const char*		resultName;
   double	voltage;
   double	waitTime;	// waittime before measurement in s
   double	expectValue;
   const char*		absUnit;
   double	absError;	// nA/V  error
   double	absErrorInt;	//fsr error
   const char*		relUnit;
   double	relError;	// nA/V  error
   double	relErrorInt;	//fsr error
   };

  //		resultname			volt, 	VR	wait, 	expect, unit, error,	errorInt,	message

   const  setup_t   setupPar[]  =   {
     {"CMRR @V=-60V ", -60.0,	50e-3,	0.0,	"nA",	   12e-9 ,	6e-9,  "pA/V",	 12e-9/30 ,	12e-9/60},
     {"CMRR @V=  0V ",   0.0,	50e-3,	0.0,	"nA",	   5e-9 ,	3e-9,  "pA/V",	 0.5e-9 ,	0.5e-9},
     {"CMRR @V= 60V ",  60.0,	50e-3,	0.0,	"nA",	   12e-9 ,	6e-9,  "pA/V",	 12e-9/30 ,	12e-9/60},
 	};


   dispTestHeader(channel(), 180, "Current CMRR Test");

   setup();

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   if (shortForceSense==1)
      inst()->linkFS(sig());
   else    inst()->unlinkFS(sig());

   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);

   inst()->setVForce(sig(), 60, 0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   waitms(5);
   inst()->setVIGates(sig(), On, On);

   inst()->setMeasMode(sig(), Current);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);
   inst()->setExtMeasTrigger(sig(), T_Soft);


   for ( int input = 0; input < 3 ; input++ ) {		// loop over all voltages and ranges

   strcpy(breakMsg,breakMsg1);
   strcat(breakMsg,setupPar[input].resultName);

   inst()->setVForce(sig(), vRange, setupPar[input].voltage);

   for ( int i = 0; i < testNr ; i++ ) {

      measCurrent = triggerAndMeasure(breakMsg,  breakLevel, sig(), setupPar[input].waitTime , waitMeasureReady);
      absMaxLim = setupPar[input].absError;  // temp later with internal error
      relMaxLim = setupPar[input].relError;  // temp later with internal error

      if (channel() != allChannels()) {
         absCurrent = measCurrent; // absolute current

         displayDcDataAbslimit( channel(), testName, testNameflag, breakMsg, setupPar[input].absUnit, 3, absCurrent,
            -absMaxLim, absMaxLim, hdrFlag, 0);

         if (setupPar[input].voltage != 0) {
         CMRRCurrent = measCurrent;
         CMRRCurrent =CMRRCurrent / setupPar[input].voltage;            // current per Volt
         displayDcDataAbslimit( channel(), testName, testNameflag, breakMsg, setupPar[input].relUnit, 3, CMRRCurrent,
            -relMaxLim, relMaxLim, hdrFlag, 0);
            }
      }
      else {
         for ( int ch = 0; ch < 16 ; ch++ )   {
            inst()->getMeasuredValue( sig(ch),0,measCurrent);
            absCurrent = measCurrent;

            displayDcDataAbslimit( ch, testName, testNameflag, breakMsg, setupPar[input].absUnit, 3, absCurrent,
            -absMaxLim, absMaxLim, hdrFlag, 0);

            if (setupPar[input].voltage != 0) {
            CMRRCurrent = measCurrent;
            CMRRCurrent = CMRRCurrent / setupPar[input].voltage;            // current per Volt
            displayDcDataAbslimit( ch, testName, testNameflag, breakMsg, setupPar[input].relUnit, 3, CMRRCurrent,
            -relMaxLim, relMaxLim, hdrFlag, 0);
            }
         }	// read each channel
   } // for i=0.. nr of tests
   }  // for
}	// for all input parameter


   gateOffVMode(sig());
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());

   setdown();
   return true;
}




//  ***************************************************************************
// test runs 2 basic tests
// a)test current clamp in HI_S and LO_S line
// b)test poweramp Clamp diod rework - run only if current clamp befor passed
//
// a)test current clamp in HI_S and LO_S line
//    only integrated in version higher than V10;
// HI_S Test:
//    force +/-5mA over intern FS-Clamp (100R) through HI_S over CAL_BUS 100R Load to AGND (LO_F)
//    measure current to limits 1..3mA
// LO_S Test:
//    force +/-5mA over HI_F though CAL_BUS 100R Load and LO_S over intern FS-Clamp to LO_F
//    measure current to limits 1..3mA
//
// b) test voltage Clamp of Poweramp
//    tests only done if test a) passed before
//    testchannel force 2V/10uA to output over Sense Relay to Calbus
//       no internal Clamp
//    holdChannel force 0V/3mA to output over Sense Relay to Calbus  -> force 0V at Senseline on //   // //       TestChannel board
//    measChannel measure with 0V/10nA in 300nA Range at forceline at chalbus; senseline not connected
//       intern FS_LINK
//       -> measure testchannel forceline = output of Poweramp
// for CH0..7:  measChannel=CH9;  holdChannel=CH9
// for CH8..15: measChannel=CH1;  holdChannel=CH0
// test must be called with chmask 32
//
//  ***************************************************************************
// testStart
class senseAmpClampTest : public VIS16Test
{
   public:
      senseAmpClampTest()
        : VIS16Test(190, "senseAmpClampTest") {};

      virtual bool test();
};

static senseAmpClampTest testsenseAmpClampTest;

bool senseAmpClampTest::test()
{
   int	   ch,measCH,holdCH;
//   long	   testNr	= 1;		// number of  measurements per setup
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   double   measValue = 0.0;
   char strBpMessage[255];
   int	   hdrFlag = 0;
   int	   testNameflag = 0;
   int 	   breakLevel = 5;
   bool	   testPassed[16];

// for test part 1
struct  setup_t   { const char*  resultName;
      int      mode;       // 0: high sense test;   1: low sense test
      double	voltage;
      double	vRange;
      double	current;
      double	iRange;
      CSCVIS16StCalLoad	load;	//   StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
      double	waitTime;	// waittime before measurement in s
      const char* unit;
      double   lowLimit;
      double   highLimit;
   };
  //	resultname		volt, 	VR, 	curr, CR, 	wait, unit, lowLim, highLim
   const  setup_t   setupPar[]  =   {
//   	 "                              "
{"HI_S IClamp I=+5mA ", 0, 5.0,	6.0,	5e-3,	30e-3,   St100R,  1e-3, "mA",  1e-3, 2.5e-3},
{"HI_S IClamp I=-5mA ", 0,-5.0,	6.0,	5e-3,	30e-3,   St100R,  1e-3, "mA", -2.5e-3,-1e-3},  // setup like +5mA
{"LO_S IClamp I=+5mA ", 1, 5.0,	6.0,	5e-3,	30e-3,   St100R,  1e-3, "mA",  1e-3, 2.5e-3},
{"LO_S IClamp I=-5mA ", 1,-5.0,	6.0,	5e-3,	30e-3,   St100R,  1e-3, "mA", -2.5e-3,-1e-3},  // setup like +5mA
};


// for testpart 2
struct  setup_t2   { const char*  resultName;
      int      mode;       // 0: high sense test;   1: low sense test
      double	voltage;
      double	vRange;
      double	current;
      double	iRange;
      double	waitTime;	// waittime before measurement in s
      const char* unit;
      double   lowLimit;
      double   highLimit;
   };
  //	resultname		volt, 	VR, 	curr, CR, 	wait, unit, lowLim, highLim
   const  setup_t2   setupPar2[]  =   {
//   	 "                              "
{"pAmp VClamp pos 10uA/20VRng   ", 0, 2.0, 20.0, 100e-6,	 300e-6, 30e-3, "V",  30.0, 34.0},
{"pAmp VClamp neg 10uA/20VRng   ", 0,-2.0, 20.0, 100e-6,	 300e-6, 30e-3, "V", -34.0,-30.0},
{"pAmp VClamp pos 10uA/60VRng   ", 0, 2.0, 60.0, 100e-6,	 300e-6, 30e-3, "V",  40.0, 65.0},
{"pAmp VClamp neg 10uA/60VRng   ", 0,-2.0, 60.0, 100e-6,	 300e-6, 30e-3, "V", -65.0,-40.0},
{"pAmp VClamp pos 2.5mA/60VRng  ", 0, 2.0, 60.0, 2500e-6,3000e-6, 30e-3, "V",  40.0, 65.0},
{"pAmp VClamp neg 2.5mA/60VRng  ", 0,-2.0, 60.0, 2500e-6,3000e-6, 30e-3, "V", -65.0,-40.0},
};

  if (getVersion() >=10)  {
   dispTestHeader(channel(), 190, "senseClamp & powerAmpClamp - check Sense Current Limiter");

   setup();

   for ( ch = 0; ch <= 15 ; ch++ )
      testPassed[ch]=true;

   std::string	testName = "senseIClamp";

   inst()->linkFS(allChannels());
   inst()->setIClamp(sig(), 30e-3, 30e-3, -30e-3);  // allchannels geht nicht !!! ???
   inst()->setVForce(allChannels(), 6.0, 0);
   inst()->setSlewRate(allChannels(), Fast);
   inst()->setSettlingTime(allChannels(), Fast);
   inst()->setOGateLow(allChannels(), Off);
   inst()->setOGateHigh(allChannels(), Off);
   waitms(5);

   inst()->setMeasMode(allChannels(), Current);
   inst()->setMeasFilter(allChannels(), measFilter);
   inst()->setDelay(allChannels(), 0.0);
   inst()->setExtMeasTrigger(allChannels(), T_Soft);

  // run sense Clamp Test
  for ( int input = 0; input < 4 ; input++ ) {		// loop over all tests

      inst()->setCalibrationLoads(module(), slot(), setupPar[input].load);      // select load
      inst()-> writeReg(module(), slot(),  0x17804C, 0x1A2,  0);     // !!! 100R + short LS/LF

      for ( ch = 0; ch <= 15 ; ch++ ) {

         if (setupPar[input].mode==0) {   // HI_S test    channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
            sprintf(strBpMessage,"HI_S at Channel %2d", ch);
            inst()->setChannelToCalBus(module(), slot(), ch, Off, On, Off, On, true);
            inst()->setAGNDToCalBus(module(), slot(), true, true);	// connect calbus to AGND
            }
         if (setupPar[input].mode==1) {  // LO_S test    channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
            sprintf(strBpMessage,"LO_S at Channel %2d", ch);
            inst()->setChannelToCalBus(module(), slot(), ch, On, On, On, On, true);
            inst()->setAGNDToCalBus(module(), slot(), false, false);	//  return current over lowSense
            }
         waitms(1);

         inst()->setIClamp(sig(ch), setupPar[input].iRange, setupPar[input].current, -setupPar[input].current);
         inst()->setVForce(sig(ch), setupPar[input].vRange, setupPar[input].voltage);
         inst()->setOGateLow(sig(ch), On);
         inst()->setOGateHigh(sig(ch), On);
         waitms(5);

         measValue = VIonMeasureAndOff(strBpMessage,breakLevel, sig(ch), setupPar[input].waitTime, 0);
         displayDcDataAbslimit( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 2, measValue,                  setupPar[input].lowLimit, setupPar[input].highLimit, hdrFlag, 0);
         if ((measValue>setupPar[input].highLimit) or (measValue<setupPar[input].lowLimit))
            testPassed[ch]=false;

         // same for negative current
         inst()->setVForce(sig(ch), setupPar[input+1].vRange, setupPar[input+1].voltage);
         measValue = VIonMeasureAndOff(strBpMessage, breakLevel, sig(ch), setupPar[input+1].waitTime, 0);
         displayDcDataAbslimit( ch, testName, testNameflag, setupPar[input+1].resultName, setupPar[input].unit, 2, measValue,
                                setupPar[input+1].lowLimit, setupPar[input+1].highLimit, hdrFlag, 0);
         if ((measValue>setupPar[input+1].highLimit) or (measValue<setupPar[input+1].lowLimit))
            testPassed[ch]=false;

         inst()->setOGateHigh(sig(ch), Off);
         inst()->setOGateLow(sig(ch), Off);
         waitms(5);
         }  // for ch

      input = input +1;    // increment loop cause of +- current test
   }  // for input

// *******   open channel to calbus and cal Load   ******************
   inst()->setCalibrationLoads(module(), slot(), StLoadNone);
   inst()->setChannelToCalBus(module(), slot(), 0, Off, Off, Off, Off, true);
   inst()->setAGNDToCalBus(module(), slot(), false, false);		// open AGND from Calbus


// test part 2 - run only if clamptest passed

   testName = "powerAmp VClamp"; // show new testname
   testNameflag=0;

   inst()->linkFS(allChannels());
   inst()->setIClamp(sig(), 300e-6, 10e-6, -10e-6);  // allchannels geht nicht !!! ???
   inst()->setVForce(allChannels(), 6.0, 0);
   inst()->setOGateLow(allChannels(), Off);
   inst()->setOGateHigh(allChannels(), Off);
   waitms(5);

   inst()->setMeasMode(allChannels(), Voltage);

  // run sense Clamp Test
  for ( int input = 0; input < 6 ; input++ ) {		// loop over all tests

    for ( ch = 0; ch <= 15 ; ch++ ) {
    if (testPassed[ch]==true) {
      if (ch>7) {
         measCH=0;
         holdCH=1;
         }
      else
         {
         measCH=8;
         holdCH=9;
         };
                                          // setup voltage meas Channel to Calbus force line
      inst()->linkFS(sig(measCH));
      inst()->setIClamp(sig(measCH), 300e-9, 100e-9, -100e-9);
      inst()->setVForce(sig(measCH), 60.0, 0.0);
                     //  channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
      inst()->setChannelToCalBus(module(), slot(), measCH, On, Off, Off, Off, true);
      waitms(1);
      inst()->setOGateLow(sig(measCH), On);
      inst()->setOGateHigh(sig(measCH), On);
      waitms(5);
                                          // setup hold Channel to Calbus Sense line
      inst()->linkFS(sig(holdCH));
      inst()->setIClamp(sig(holdCH), 3000e-6, 3000e-6, -3000e-6);
      inst()->setVForce(sig(holdCH), 20.0, 0.0);
                     //  channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
      inst()->setChannelToCalBus(module(), slot(), holdCH, Off, On, Off, Off, false);
      waitms(1);
      inst()->setOGateLow(sig(holdCH), On);
      inst()->setOGateHigh(sig(holdCH), On);
      waitms(5);
                                            // setup test Channel to Calbus Force and Sense line
      inst()->unlinkFS(sig(ch));
      inst()->setIClamp(sig(ch), setupPar2[input].iRange, setupPar2[input].current, -setupPar2[input].current);
      inst()->setVForce(sig(ch), setupPar2[input].vRange, setupPar2[input].voltage);
                     //  channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
      inst()->setChannelToCalBus(module(), slot(), ch, On, On, Off, Off, false);
      waitms(1);
      inst()->setOGateLow(sig(ch), On);
      inst()->setOGateHigh(sig(ch), On);
      waitms(5);

      sprintf(strBpMessage,"pos Vclamp Test Channel %2d", ch);
      inst()->setVIGates(sig(holdCH), On, On);
      inst()->setVIGates(sig(ch), On, On);

      measValue = VIonMeasureAndOff(strBpMessage, breakLevel, sig(measCH), setupPar2[input].waitTime, 0);
      displayDcDataAbslimit( ch, testName, testNameflag, setupPar2[input].resultName, setupPar2[input].unit, 2, measValue,                  setupPar2[input].lowLimit, setupPar2[input].highLimit, hdrFlag, 0);

      // same for negative voltage
      sprintf(strBpMessage,"neg Vclamp Test Channel %2d", ch);
      inst()->setVForce(sig(ch), setupPar2[input+1].vRange, setupPar2[input+1].voltage);
      measValue = VIonMeasureAndOff(strBpMessage, breakLevel, sig(measCH), setupPar2[input+1].waitTime, 0);
      displayDcDataAbslimit( ch, testName, testNameflag, setupPar2[input+1].resultName, setupPar2[input].unit, 2, measValue,
                           setupPar2[input+1].lowLimit, setupPar2[input+1].highLimit, hdrFlag, 0);

      gateOffVMode(allChannels());
      inst()->setOGateHigh(sig(allChannels()), Off);
      inst()->setOGateLow(sig(allChannels()), Off);
      waitms(5);
      }  // run only if channel test before passed
      else {   // return magic result
         displayDcDataAbslimit( ch, testName, testNameflag, setupPar2[input].resultName, setupPar2[input].unit, 2, -99999.0,                  setupPar2[input].lowLimit, setupPar2[input].highLimit, hdrFlag, 0);
         displayDcDataAbslimit( ch, testName, testNameflag, setupPar2[input+1].resultName, setupPar2[input].unit, 2, -99999.0,
                              setupPar2[input+1].lowLimit, setupPar2[input+1].highLimit, hdrFlag, 0);
         }
      }  // for ch

      input = input +1;    // increment loop cause of +- current test
   }  // for input

// *******   open channel to calbus and cal Load   ******************
   inst()->setChannelToCalBus(module(), slot(), 0, Off, Off, Off, Off, true);

   gateOffVMode(allChannels());
   inst()->setOGateHigh(allChannels(), Off);
   inst()->setOGateLow(allChannels(), Off);
   inst()->unlinkFS(allChannels());

   setdown();
   }
   else  // if (getVersion <10)
   dispTestHeader(channel(), 190, "senseClamp & powerAmpClamp - run only on BoardVersion =>10");

   return true;
}





//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Voltage with onboard ADC
//
//  V-Range   2V, 6V, 20V,  60V
//  I-Range fix  300mA,100mA
//
//  force single voltages
//	2V,0V,-2V in 2V-Range
//	6V,0V,-6V in 6V Range
//      20V,0V,-20V in 20V Range
//  	60V,0V,-60V in 60V Range
//	for noise test run   UT_VIS16 --test=400 --channel=32 --break=5
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class VITestNoise : public VIS16Test
{
   public:
      VITestNoise()
        : VIS16Test(400, "VITestNoise") {};

      virtual bool test();
};


static VITestNoise  testVITestNoise;


bool VITestNoise::test()
{
   long 	shortForceSense = 1;
   double 	iRange = 0.300;
   double 	pClamp = 0.300;
   double	nClamp = -0.300;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		sampleCount  = 1;
   double	sampleFreq  = 20000;		// in kHz
//   double	maxErrorFS = 0.005;	//  = x *0.5 / 100       max FSR error for limit calculation
   double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation

    double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;   // s
  waitMeasureReady =0;

   double measVoltage = 0.0;

   dispTestHeader(channel(), 400, "VITestNoise - Force Voltage and measure extern Noise");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   double vRange = 6.0;
   double voltage = 5.99;

   if (shortForceSense==1)
    	inst()->linkFS(sig());

   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);


   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   voltage = 5.0;
   inst()->setVForce(sig(), vRange, voltage);

   inst()->setMeasMode(sig(), Voltage);

   inst()->setMeasFilter(sig(), measFilter);
// inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);
    inst()->setExtMeasTrigger(sig(), T_Soft);




 //  ******************* force voltage and measue  *************
   voltage = 2.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 2V in 2V Range - Measure Voltage with ADC", 5);

   measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);

  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
 															"V= 2.00V;  VR=2V; IR=300mA");


  //  ******************* force voltage and measue  *************
   voltage = 0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

  breakpoint("Force 0V in 2V Range - Measure Voltage with ADC", 5);
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
 															"V= 0.00V;  VR=2V; IR=300mA");

    //  ******************* force voltage and measue  *************
   voltage = -2.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

  breakpoint("Force -2V in 2V Range - Measure Voltage with ADC", 5);

 	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
 															"V= -2.00V;  VR=2V; IR=300mA");

   dispString("");


//  ***************** 6 V force/measure Range   *************************************
    vRange =6.0;
    dispString("V-Range = 6.0V");
 //  ******************* force voltage and measue  *************
   voltage = 6.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 6V in 6V Range - Measure Voltage with ADC", 5);

   	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 6.00V;  VR=6V; IR=300mA");

    //  ******************* force voltage and measue  *************
   voltage = 0.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);
   breakpoint("Force 0V in 6V Range - Measure Voltage with ADC", 5);

  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 0.00V;  VR=6V; IR=300mA");

    //  ******************* force voltage and measue  *************
   voltage = -6.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force -6V in 6V Range - Measure Voltage with ADC", 5);
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= -6.00V;  VR=6V; IR=300mA");

    dispString("");



//  ***************** 20 V force/measure Range   *************************************
    vRange = 20.0;
    dispString("V-Range = 20.0V");
 //  ******************* force voltage and measue  *************
   voltage = 20.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 20V in 20V Range - Measure Voltage with ADC", 5);

   	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 20.0V;  VR=20V; IR=300mA");

    //  ******************* force voltage and measue  *************
   voltage = 0.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 0V in 20V Range - Measure Voltage with ADC", 5);

   	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 0.00V;  VR=20V; IR=300mA");

    //  ******************* force voltage and measue  *************
   voltage = -20.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force -20V in 20V Range - Measure Voltage with ADC", 5);

  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= -20.00V;  VR=20V; IR=300mA");

   dispString("");


//  ***************** 60 V force/measure Range   *************************************
    vRange = 60.0;
    dispString("V-Range = 60.0V");
 //  ******************* force voltage and measue  *************
   voltage = 60.0;
   inst()->setIClamp(sig(), 0.1, 0.1, -0.1);
   inst()->setVIGates(sig(), On, On);

   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 60V in 60V Range - Measure Voltage with ADC", 5);

   	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 60.00V;  VR=60V; IR=300mA");

    //  ******************* force voltage and measue  *************
   voltage = 0.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 0V in 60V Range - Measure Voltage with ADC", 5);

   	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 0.00V;  VR=60V; IR=300mA");
 
    //  ******************* force voltage and measue  *************
   voltage = -60.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force -60V in 60V Range - Measure Voltage with ADC", 5);

 
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-60.0V;  VR=60V; IR=300mA");

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();
   return result();
}




//  ***************************************************************************
//  ***************************************************************************
//  Check extern connection to VIS
//  force current and measure voltage with differnt ogt connections
//
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class VITestCheckOutputConnecter: public VIS16Test
{
   public:
      VITestCheckOutputConnecter()
        : VIS16Test(401, "VITestCheckOutputConnecter") {};

      virtual bool test();
};


static VITestCheckOutputConnecter	testVITestCheckOutputConnecter;


bool VITestCheckOutputConnecter::test()
{
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	nClamp = -0.020;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		sampleCount  = 10;		// single measurement
   double	sampleFreq  = 100000;		// in kHz
   double	maxError;
   double	waitMeasureReady =0;
   double 	measVoltage = 0.0;

   int		hdrFlag = 0;
   int		testNameflag = 0;
   int 		breakLevel = 5;
   char		breakMsg[255];
   char*	breakMsg1 = "ForceCurrent MeasVolt - ";
   std::string	testName = "OutputConTest";

   const csc::UINT32 addBase[] = {
                                 0x180000, 0x188000,  0x190000, 0x198000,  0x1A0000, 0x1A8000,  0x1B0000, 0x1B8000,
				 0x1C0000, 0x1C8000,  0x1D0000, 0x1D8000,  0x1E0000, 0x1E8000,  0x1F0000, 0x1F8000 };


   struct  setup_t   { 	char*		resultgrpName;
   			char*		resultName;
			double		current;
			double		iRange;
			double		voltage;
			double		vRange;
			int		fsLinkOn;
			int		fsClampOn;
			csc::UINT32	ogtData;
			double		waitTime;	// waittime before measurement in s
			double		expectValue;
			char*		unit;
			double		error;	//fsr error regarding fsrRange
			double		errorInt;	//fsr error regarding fsrRange on internal ranges
			char*		breaktxt;
 		};

  //		resultname			curr,	cR,	volt, 	VR	link,	wait, 	expect, unit, FSR, 	error,	errorInt,	message
//										clamp,data
   const  setup_t   setupPar[]  =   {
 	{"",  "100mA @25R            , ", 	100e-3,	300e-3,	6.0,	6.0,	0,0,0x1F,	5e-3,	2500.0,	"mV",	2.0,	0.2, 	""	},
 	{"",  "10mA @25R             , ", 	 10e-3,	30e-3,	1.0,	2.0,	0,0,0x1F,	10e-3,	250.0,	"mV",	2.0,	0.2, 	""	},
 	{"",  "10mA @25R LoS open            ",  10e-3,	30e-3,	1.0,	2.0,	0,0,0x0F,	10e-3,	350.0,	"mV",	2.0,	0.2, 	""	},
 	{"",  "100mA@25R LoS open            ",  100e-3,300e-3,	4.0,	6.0,	0,0,0x0F,	5e-3,	3500.0,	"mV",	2.0,	0.2, 	""	},
	{"",  "10mA @25R LoS open, FSlink on ",  10e-3,	30e-3,	1.0,	2.0,	1,0,0x0F,	10e-3,	356.0,	"mV",	3.0,	0.2, 	""	},
	{"",  "10mA @25R HiS open            ", 10e-3,	30e-3,	1.0,	2.0,	0,0,0x1B,	10e-3,	315.0,	"mV",	5.0,	0.2, 	""	},
	{"",  "100mA @25R HiS open           ", 100e-3,	300e-3,	4.0,	6.0,	0,0,0x1B,	10e-3,	3300.0,	"mV",	5.0,	0.2, 	""	},
 	{"",  "10mA @25R HiS open, FSlink on ",  10e-3,	30e-3,	1.0,	2.0,	1,0,0x1B,	10e-3,	300.0,	"mV",	10.0,	0.2, 	""	},
 	{"",  "10mA @25R HiF open            ",  10e-3,	30e-3,	2.0,	2.0,	0,0,0x1D,	10e-3,	315.0,	"mV",	30.0,	0.2, 	""	},
 	{"",  "10mA @25R HiF open, FSlink on ",  10e-3,	30e-3,	2.0,	2.0,	1,0,0x1D,	10e-3,	510.0,	"mV",	10.0,	0.2, 	""	},
 	{"",  "10mA @25R HiF open, FSclamp on",  10e-3,	30e-3,	2.0,	2.0,	0,1,0x1D,	10e-3,	510.0,	"mV",	10.0,	0.2, 	""	},
 	{"",  "10mA @25R             , ", 	 10e-3,	30e-3,	1.0,	2.0,	0,0,0x1F,	10e-3,	250.0,	"mV",	3.0,	0.2, 	""	},
	};


   dispTestHeader(channel(), 300, "OutputConnectortest X8,X9 - with external Load");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );


   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);
   inst()->setExtMeasTrigger(sig(), T_Soft);


   for ( int input = 0; input < 12 ; input++ ) {		// loop over all voltages and ranges

	strcpy(breakMsg,breakMsg1);
	strcat(breakMsg,setupPar[input].resultName);

 	iRange = setupPar[input].iRange;
	pClamp = fabs(setupPar[input].current);
	nClamp = fabs(setupPar[input].current) *(-1);

	inst()->setIClamp(sig(), iRange, pClamp, nClamp);
	inst()->setVForce(sig(), setupPar[input].vRange, setupPar[input].voltage);

	if (setupPar[input].fsLinkOn==1)
		inst()->linkFS(sig());
	   else    inst()->unlinkFS(sig());
	if (setupPar[input].fsClampOn==1)
 		inst()->setClampFS(sig(),true);
	   else	   inst()->setClampFS(sig(),false);


						// set direct ogts in selftest mode
	if (channel() != allChannels())
		inst()-> writeReg(module(), slot(), (addBase[channel()]+0x208),   setupPar[input].ogtData,  5e-3);

	else {	// set for all channels
 		for ( int ch = 0; ch < 16 ; ch++ )
			inst()-> writeReg(module(), slot(), (addBase[ch]+0x208),   setupPar[input].ogtData,  5e-3);
		}
   	inst()->setVIGates(sig(), On, On);		// current on
	measVoltage = triggerAndMeasure(breakMsg,  breakLevel, sig(), setupPar[input].waitTime , waitMeasureReady);
	inst()->setVIGates(sig(), Off, Off);		// current off

	maxError = setupPar[input].error;			// temp later with internal error
	if (channel() != allChannels()) {
		   measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
		   displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
			   setupPar[input].expectValue, measVoltage,
				   100,100,0,maxError, 0, 0, 0, hdrFlag, 0);
	   }
	else {
   		for ( int ch = 0; ch < 16 ; ch++ )   {
 			inst()->getMeasuredValue( sig(ch),0,measVoltage);
	     		measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
	   		displayDcData( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
		     		   setupPar[input].expectValue, measVoltage,
				   100,100,0,maxError, 0, 0, 0, hdrFlag, 0);
			}	// read each channel
		}
     }  // for input =

   for ( int ch = 0; ch < 16 ; ch++ )		// reset st-mode for all channels
		inst()-> writeReg(module(), slot(), (addBase[ch]+0x208),   0,  5e-3);

   inst()->unlinkFS(sig());
   inst()->setClampFS(sig(),false);

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);


   setdown();
   return result();
}






//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and log temperature and tov flags
//
//
//  V-Range   20V,
//  I-Range    fix  300mA,100mA
//
//      
//  ***************************************************************************
// addresses
// 0x80  bit0:	tov MB sum alarm
// 0x88  bit0:  tov MB stored sum alarm

// 0x5c bit4   tov force alarm for selftest
// 0x60 bit4:   tov PowAmp read alarm
// 0x64 bit4:   tov PowAmp read stored alarm



//  ***************************************************************************
// testStart
class VITestTempStress : public VIS16Test
{
   public:
      VITestTempStress()
        : VIS16Test(501, "VITestTempStress") {};

      virtual bool test();

      private:
      		void	logTime();
		void	logTemperatures();
		void	logMeasValues();
};


static VITestTempStress  testVITestTempStress;

void VITestTempStress::logTime()
{
  struct tm t;
  time_t 	timeVal = time(NULL);

   localtime_r(&timeVal, &t);
    LOGFILE << endl;
    LOGFILE << setw(20) << "Act. Date:"   <<  setw(2) << t.tm_mon+1 << "." << t.tm_mday << "." << setw(4)   << t.tm_year+1900 << "   " ;
    LOGFILE  << "Act Time: " << setw(2) << t.tm_hour << ":" << t.tm_min << "." << t.tm_sec << " " << endl;

// example with localtime_r
// 	 struct tm t;
//   time_t 	timeVal = time(NULL);
//	localtime_r(&timeVal, &t);

//    cout  << "date " << setw(2) << t.tm_mon+1 << "." << t.tm_mday << "." << setw(4)    << t.tm_year+1900 << ";" << endl;
//    cout  << "time " << setw(2) << t.tm_hour << ":" << t.tm_min << "." << t.tm_sec << ";" << endl;
 
 // example with ctime - display complete time string in form:  	Thu Mar  9 15:19:00 2006
//    time_t 	timeVal = time(NULL);
//	 time(&timeVal);
//   	cout  <<    ctime(&timeVal);
//
}	// 	void VITestTempStress::logTime()


void VITestTempStress::logTemperatures()
{
     const csc::UINT32 addBase[] = { 0x000000, 0x178000,
                                 0x180000, 0x188000,  0x190000, 0x198000,  0x1A0000, 0x1A8000,  0x1B0000, 0x1B8000,
				 0x1C0000, 0x1C8000,  0x1D0000, 0x1D8000,  0x1E0000, 0x1E8000,  0x1F0000, 0x1F8000 };

     struct  sensor_t   { const csc::UINT32 TempSensorRegister;
     				double		LL;
				double		UL;
				char*			   helptext;
				};

	const  sensor_t   sensor[]  =   {
								{ 	0x000100,    15,	73,   "Sensor1 MB - B4 Channel 15"},
								{ 	0x000110,    15,	55,   "Sensor2 MB - B1 Channel 0"},
								{ 	0x000120,    15,	73,   "Sensor3 MB - B3 Supply" },
								{ 	0x000130,    15,	55,   "Sensor4 MB - B2 PCI_IF" },
								{    	0x178100,    15,	65,   "Sensor1 Add-On" },
								{ 	0x178110,    15,	65,   "Sensor2 Add-On" },
								{ 	0x178120,    15,	65,   "Sensor3 Add-On" },
								{ 	0x178130,    15,	65,   "Sensor4 Add-On" },
							};

  long	readAlarmPAMP = 0x60;			// 0x60 bit4:   tov PowAmp read alarm
  long	readStoredAlarmPAMP = 0x64;	   // 0x64 bit4:   tov PowAmp read stored alarm

  
  int adr = 0;
  UINT32 readData = 0;
  double  temperatur[15];
  UINT32 readAlarmData[15], readStoredAlarmData[15], readTovData[15], readStoredTovData[15]  ;
  bool	tempFail[15];
  bool  failFlag = false;


//   =====================================================================
//   read all 8 temperature sensors of the board, compare to limit and print temperature
//   =====================================================================

    failFlag = false;
    for ( adr = 0; adr < 8 ; adr++ )
	   {
    		inst()-> readReg(module(), slot(),  sensor[adr].TempSensorRegister, readData,  0);

		temperatur[adr] = readData / 128 * 0.5;			// bit 7..15  /  0.5Grad LSB
		if (( temperatur[adr]<sensor[adr].LL) or ( temperatur[adr]>sensor[adr].UL))
			{   tempFail[adr]=true;
   			     failFlag = true;
   			     setFail();
			}
			else tempFail[adr]=false;
	   }

    LOGFILE << setw(20) << "Sensor:"    << setw(10) << "MB CH15"  << setw(10) << "MB CH0"  << setw(10) << "MB Sup." << setw(10) << "MB PCI";
    LOGFILE << setw(10) << "AO 1" << setw(10) << "AO 2" << setw(10) << "AO 3" << setw(10) << "AO 4" << endl;


    LOGFILE << setw(20) << "Temperature:";
    for ( adr = 0; adr < 8 ; adr++ )  {
	LOGFILE << setw(10-1) << setprecision(3)  <<  temperatur[adr];
	if  (tempFail[adr]==true)  LOGFILE  << "F";
		else 	cout << " " ;
	}

    if 	(failFlag == true) {
         cout <<  " Temperaturesensor Fail" << endl;
         LOGFILE << setw(10) << " *FAIL*";
	 }
    LOGFILE << endl;


//   =====================================================================
//   read all 16 tov and stored tov statusregister
//  =====================================================================

    for ( adr = 0; adr < 16 ; adr++ )			// read tov, stored tov
	   {
    		inst()-> readReg(module(), slot(),  addBase[adr]+readAlarmPAMP, readData,  0);
  		readAlarmData[adr] = (readData  & 0xFFFF );
  		readTovData[adr] = ((readData >> 3) & 0x1 );		// version  bit 4

    		inst()-> readReg(module(), slot(),  addBase[adr]+readStoredAlarmPAMP, readData,  0);
 		readStoredAlarmData[adr] = (readData  & 0xFFFF );	
  		readStoredTovData[adr] = ((readData >> 3) & 0x1 );		// version  bit 4
	   }

    LOGFILE << setw(20) << "Channels:";			// print channel header
    for ( adr = 0; adr < 16 ; adr++ )
	       LOGFILE << setw(8-2) <<  "CH" << setw(2) << adr;
    LOGFILE << endl;

    LOGFILE << setw(20) << "alarm reg:" << hex;		// print  alarm register for all channels
    for ( adr = 0; adr < 16 ; adr++ )  {
	   LOGFILE << setw(8) <<  readAlarmData[adr] ;
	   }
    LOGFILE << dec << endl;
   

    failFlag = false;					// print tov alarm for all channels
    LOGFILE << setw(20) << "tov alarm: "  ;
    for ( adr = 0; adr < 16 ; adr++ )  {
	   LOGFILE << setw(8-1) <<  readTovData[adr] ;
    	   if (readTovData[adr]!=0) {
	       	    LOGFILE <<  "F" ;
		    failFlag = true;
		    setFail();
		    }
		else 	LOGFILE  << setw(1)  << " " ;
	   }
    if 	(failFlag == true)
         LOGFILE << setw(10) << " *FAIL*";
    LOGFILE << endl;

    LOGFILE << setw(20) << "stored alarm reg:" << hex;			// print  stored alarm register  for all channels
    for ( adr = 0; adr < 16 ; adr++ )  {
	   LOGFILE << setw(8) <<  readStoredAlarmData[adr] ;
	   }
    LOGFILE << dec << endl;


    failFlag = false;							// print tov stored alarm for all channels
    LOGFILE << setw(20) << "tov stored alarm: ";
    for ( adr = 0; adr < 16 ; adr++ )  {
	   LOGFILE << setw(8-1) <<  readStoredTovData[adr] ;
    	   if (readStoredTovData[adr]!=0) {
	       	    LOGFILE <<  "F" ;
		    failFlag = true;
		    setFail();
		    }
		else 	LOGFILE  << setw(1)  << " " ;
	   }
    if 	(failFlag == true) 
         LOGFILE << setw(10) << " *FAIL*";
    LOGFILE << endl;

}	// void VITestTempStress::logTemperatures()


void	VITestTempStress::logMeasValues()
{
   double	waitMeasureReady =0;
   double 	measVoltage = 0.0;
   string 	unit = "V",  resultStr;
   double  measValue[15];
   int 		adr = 0;

//   =====================================================================
//   read all 1.16 voltage measurement values
//  =====================================================================

   inst()->setMeasMode(sig(), Voltage);
   CSCUtilImpl::DMD_wait(100e-6);
   unit = "V";

   measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
   if  (channel()==32) 	{		// measure all 16 channels
    	for ( adr = 0; adr < 16 ; adr++ )
 		inst()->getMeasuredValue(sig(adr),0,measValue[adr]);
	}
	else {
		for ( adr = 0; adr < 16 ; adr++ )
 			measValue[adr] = 0;
 		inst()->getMeasuredValue(sig(),0,measValue[channel()]);
		}

    LOGFILE << setw(20) << "meas Voltage:";
    for ( adr = 0; adr < 16 ; adr++ )  {
	   CSCUtil::dblToEng( measValue[adr] , unit , resultStr);
//  	  CSCUtil::dblToEng(measValue[adr], unit, resultStr, 6, -3);
     	   LOGFILE << setw(8) <<  resultStr ;
	   }
    LOGFILE << endl;

//   =====================================================================
//   read all 1.16 current measurement values 
//  =====================================================================

   inst()->setMeasMode(sig(), Current);
   CSCUtilImpl::DMD_wait(100e-6);
   unit = "A";
   measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
   if  (channel()==32) 	{		// measure all 16 channels
    	for ( adr = 0; adr < 16 ; adr++ )
 		inst()->getMeasuredValue(sig(adr),0,measValue[adr]);
	}
	else {
		for ( adr = 0; adr < 16 ; adr++ )
 			measValue[adr] = 0;
 		inst()->getMeasuredValue(sig(),0,measValue[channel()]);
		}

    LOGFILE << setw(20) << "meas Current:";
    for ( adr = 0; adr < 16 ; adr++ )  {
	   CSCUtil::dblToEng( measValue[adr] , unit , resultStr);
//  	  CSCUtil::dblToEng(measValue[adr], unit, resultStr, 6, -3);
     	   LOGFILE << setw(8) <<  resultStr ;
	   }
    LOGFILE << endl;

}




bool VITestTempStress::test()
{


   long 	  shortForceSense = 1;
   double 	iRange = 0.300;
   double 	pClamp = 0.300;
   double	 nClamp = -0.300;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		  sampleCount  = 1;
   double	sampleFreq  = 20000;		// in kHz
   double	waitTime = 5;				// waittime between logs
   char cin = ' ';
  

   dispTestHeader(channel(), 501, "VITestTempStress - Force 20V/300mA (ext 0R) and measure status until quit by user !!!");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   double vRange = 6.0;
   double voltage = 1;

   if (shortForceSense==1)
    	inst()->linkFS(sig());

   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);


   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);


   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
// inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);
    inst()->setExtMeasTrigger(sig(), T_Soft);



//  ***************** 20 V force/measure Range   *************************************
    vRange = 20.0;
    dispString("V-Range = 20.0V");
 //  ******************* force voltage and measue  *************
   voltage = 20.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   cout << "Force 20V / 300mA and log status every 5 seconds" << endl;
   cout << "Abort with 'q and Return' " << endl;


	   	  
    while(cin != 'q')
    {
       // std::cin.pubsetbuf(0,0);
   logTime();
   logTemperatures();
   logMeasValues();
   CSCUtilImpl::DMD_wait(waitTime);
        
     	if (std::cin.readsome(&cin, 1) > 0)
        {
         	std::cout << "Value " << (int) cin << std::endl;
        }
    }

   gateOffVMode(sig());
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();
   return result();
}





//***********************************************************************************
// power output test for pulsed of continous mode
// force current and measure voltage
// 300mA  out;   V-Range = 20V;  10ms
//   30mA  out;   V-Range = 60V;   10ms

// Breakpoints in the test let current flow
// testStart
class PowerForceCurrentMeasureVoltage : public VIS16Test
{
   public:
      PowerForceCurrentMeasureVoltage()
        : VIS16Test(503, "PowerForceCurrentMeasureVoltage") {};

      virtual bool test();
};

static PowerForceCurrentMeasureVoltage testPowerForceCurrentMeasureVoltage;

bool PowerForceCurrentMeasureVoltage::test()
{
   double 	iRange = 0.030;
   double 	pClamp = 0.030;
   double	nClamp = -0.030;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		sampleCount  = 50;
   double	sampleFreq  = 20000;
   double vRange = 6.0;
   double voltage = 5.99;

   long		testNr	= 5;		// number of  measurements per voltage
   double measVoltage = 0.0;
   double expectResult = 0.0;
   double waitTime = 0.0;
   double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;  // s

   dispTestHeader(channel(), 503, "ForceCurrentMeasureVoltage on extern Load 0R");

   setup();

//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setSlewRate(sig(), Fast);			
   inst()->setSettlingTime(sig(), Fast);


   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
//   inst()->setVIGates(sig(), On, On);	  open gates before measurement

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
  // inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);

   inst()->setMultiple(sig(), sampleCount);
//     inst()->setPeriods(sig(), 1);

    inst()->setExtMeasTrigger(sig(), T_Soft);



// ******************** Prepare Single Test  **************

					// select voltage, current and ranges
   voltage=20; vRange=20;  pClamp=  200e-3; nClamp=-300e-3 ; iRange=300e-3;
   expectResult=(47 * pClamp);	waitTime=10E-3; 
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

			// open source and measure voltage
  for ( int i = 0; i < testNr ; i++ )   {
	 measVoltage = VIonMeasureAndOff(" ",5, sig(), waitTime, waitMeasureReady);
     	checkAndDispResult(measVoltage, expectResult *0.95, expectResult *1.05,"300mA at 47Ohm    IR= 300mA;  VR=20V");
   }
   
   
// ******************** Prepare Single Test  **************

					// select voltage, current and ranges
   voltage=60; vRange=60;  pClamp=  100e-3; nClamp=-100e-3 ; iRange=100e-3;
   expectResult=(47 * pClamp);	waitTime=10E-3; 
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

			// open source and measure voltage
  for ( int i = 0; i < testNr ; i++ )   {
	 measVoltage = VIonMeasureAndOff(" ",5, sig(), waitTime, waitMeasureReady);
     	checkAndDispResult(measVoltage, expectResult *0.95, expectResult *1.05,"300mA at 47Ohm    IR= 300mA;  VR=20V");
   }

// **********************************************

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();

   return result();
}





// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// *****    Test for debugging - without measurements or for debuggung
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
//  ***************************************************************************

#if 0

class VITestCurrentRanges : public VIS16Test
{
   public:
      VITestCurrentRanges()
        : VIS16Test(1000, "VITestCurrentRanges") {};

      virtual bool test();
};

static VITestCurrentRanges testCurrentRanges;


//  ***************************************************************************
//  test basic current with different current ranges
//  test all ranges with 0V, -FS , +FS
//
//  ***************************************************************************
// testStart
bool VITestCurrentRanges::test()
{
   double vRange =2;			// select  voltage range
   double voltage = 10;			// select  voltage

   double iRange = 3e-6;		// select start current range
   double clamp = 0.25e-6;		// select start current clamp

   double pulseTime = 100;			  // voltage pulstime in ms

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, clamp, -1*clamp);
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), VeryFast);

   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   waitms(5);
   inst()->setVIGates(sig(), On, On);


   //  =============  3uA Range
   iRange = 3E-6;
   inst()->setVForce(sig(), vRange, (1)*vRange);   			 // set positive voltage
   inst()->setIClamp(sig(), iRange, (0)*iRange, (-0)*clamp);		// set current to 0
   waitms(pulseTime);
   inst()->setIClamp(sig(), iRange, (1)*iRange, (-1)*clamp);		// set current to +/- FS, -> positive current
   waitms(pulseTime);
   inst()->setVForce(sig(), vRange, (-1)*vRange);   			 // set negative voltage , -> negative current
   waitms(pulseTime);

   gateOffVMode(sig());
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();
   return result();
}





// V-Comp Test
//  ***************************************************************************
//  ***************************************************************************
//  V-Comparator Test - linear search - only for internal debug
//  ***************************************************************************
//  ***************************************************************************
// testStart
class VCompTestLinear : public VIS16Test
{
   public:
      VCompTestLinear()
        : VIS16Test(1002, "VCompTestLinear") {};

      virtual bool test();
};


static VCompTestLinear testVCompTestLinear;


bool VCompTestLinear::test()
{
   long 	  shortForceSense = 1;
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	 nClamp = -0.020;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		  sampleCount  = 1;
   double	sampleFreq  = 20000;		// in kHz
   double measVoltage = 0.0;
   bool		found;
   double  readCompAtBreak,  voltageAtBreak;
   long		readCompSwiched;

   dispTestHeader(channel(), 1002, "VCompTestLinear - Test Voltage Comparators");

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->linkFS(sig());
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);
   inst()->setVForce(sig(), 2.0, 0.0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);


//    vRange = 2.0;

    dispString("V-Range = 2.0V");

//   breakpoint("","Force 2V in 2V Range - Measure Voltage with ADC", 5);

 //  for ( int i = 0; i < testNr ; i++ )
 {

	 found =  checkVComp(inst(), sig(), 
					1, 					// number of Comp 1=V1,   2=V2
					1.0, 			// forced voltage = expected comparator switch voltage
					2.0, 				// force and meas range  2V,6V, 20V, 60V
					0.05,  			// +-volage for comparator voltage regarding vExpect
											// start = vRange-vDelta;  stop= vRange+vDelta
					100,				// number of voltage steps
					10,		// number of reading per voltage
					0.5,		// reading limit for break , typ 0.5
					readCompSwiched,
					readCompAtBreak,
					voltageAtBreak ,
					module(),slot());

	  checkAndDispResult(readCompSwiched, 1,1,  	"CompV1 switched at level @1V");
	  checkAndDispResult(voltageAtBreak, 0.5, 1.5,  	"CompV1 switch level @1V");

// 	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
//	  															"V= 2.00V;  VR=2V; IR=30mA");
 }

   inst()->setVLimitHi(sig(), 2.0, 2.0);	 // 	set voh comparator to fs
   inst()->setVLimitLo(sig(), 2.0, 2.0);	 // 	set vol comparator to fs

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   return result();
}





//  ***************************************************************************
//  make voltage Ramp Test to verify with scope
//
//  use 30mA Range
//  fix voltage
// sequence:
//      slewrate  fast
//	settlingtime very fast
//  ***************************************************************************
//  ***************************************************************************
// testStart
class VITestRamp : public VIS16Test
{
   public:
      VITestRamp()
        : VIS16Test(1003, "VITestRamp") {};

      virtual bool test();
};

static VITestRamp testVITestRamp;


bool VITestRamp::test()
{
   static const double ranges[] = {2.0, 6.0, 20.0, 60.0};		// voltage ranges

   double iRange = 0.030;		// select current range
   double clamp = 0.0250;		// select current clamp

   double vRange = 6.0;			// select voltage range
   double startVolt =  0.0;		// select voltage
   double stopVolt =  0.5;
   double stepWidth = 0.1;
   double delay = 1.0;				
   double voltage = 0;	
   
   inst()->setSlewRate(sig(), Slow);
   inst()->setSettlingTime(sig(), VeryFast);
   inst()->linkFS(sig());
  
   inst()->setIClamp(sig(), iRange, clamp, -1*clamp);
   inst()->setVForce(sig(), vRange, 0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

    for ( int rng = 0; rng <= 3; rng++ )
    {     // test all voltage ranges

      voltage = startVolt;
      inst()->setVForce(sig(), ranges[rng], 0);
      waitms(1);

      while (voltage <= stopVolt)
      	{
   	   inst()->setVForce(sig(), ranges[rng], voltage);
	   waitms(delay);
	   voltage = voltage+stepWidth;
	}      	 

   }    // for all voltages ranges

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());

   return result();
}



class VITestForceVoltageRanges : public VIS16Test
{
   public:
      VITestForceVoltageRanges()
        : VIS16Test(1004, "VITestForceVoltageRanges") {};

      virtual bool test();
};

static VITestForceVoltageRanges testForceVoltageRanges;


//  ***************************************************************************
//  ***************************************************************************
//  test basic voltages with different voltage ranges
//  test all ranges with 0V, -FS , +FS
//
//  do only force voltage , no measurement
//
//  use 30mA Range
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
bool VITestForceVoltageRanges::test()
{
   double iRange = 0.030;		// select current range
   double clamp = 0.0250;		// select current clamp

   double vRange =2;			// select start voltage range
   double voltage = 0;			// select start voltage
   long pulseTime = 1;			  // voltage pulstime in ms

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, clamp, -1*clamp);
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), VeryFast);

   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   //  =============  2V Range
   vRange = 2.0;
   inst()->setVForce(sig(), vRange, (0)*vRange);
   waitms(pulseTime);
   inst()->setVForce(sig(), vRange, (-1)*vRange);
   waitms(pulseTime);
   inst()->setVForce(sig(), vRange, (1)*vRange);
   waitms(pulseTime);

   //  =============  6V Range
   vRange = 6.0;
   inst()->setVForce(sig(), vRange, (0)*vRange);
   waitms(pulseTime);
   inst()->setVForce(sig(), vRange, (-1)*vRange);
   waitms(pulseTime);
   inst()->setVForce(sig(), vRange, (1)*vRange);
   waitms(pulseTime);

   //  =============  20V Range
   vRange = 20.0;
   inst()->setVForce(sig(), vRange, (0)*vRange);
   waitms(pulseTime);
   inst()->setVForce(sig(), vRange, (-1)*vRange);
   waitms(pulseTime);
   inst()->setVForce(sig(), vRange, (1)*vRange);
   waitms(pulseTime);

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

    setdown();

    return result();
}



//  ***************************************************************************
//  ***************************************************************************
//  test basic current ranges with different voltage ranges
//  test all ranges with 0V, -FS , +FS
//
//  do only force voltage , no measurement
//
//  use 30mA Range
//
//  ***************************************************************************
//  ***************************************************************************
// testStart

class VITestForceCurrentRanges : public VIS16Test
{   public:
      VITestForceCurrentRanges()
        : VIS16Test(1005, "VITestForceCurrentRanges") {};

      virtual bool test();
};

static VITestForceCurrentRanges testFourceCurrentRanges;


bool VITestForceCurrentRanges::test()
{
   double vRange =2;			// select  voltage range
   double voltage = 10;			// select  voltage

   double iRange = 3e-6;		// select start current range
   double clamp = 0.25e-6;		// select start current clamp

   long pulseTime = 1;			  // voltage pulstime in ms
   pulseTime = pulseTime * 1000;

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, clamp, -1*clamp);
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), VeryFast);

   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);


   //  =============  3uA Range
   iRange = 3E-6;
   inst()->setVForce(sig(), vRange, (1)*vRange);   			 // set positive voltage
   inst()->setIClamp(sig(), iRange, (0)*iRange, (-0)*clamp);		// set current to 0
   waitms(pulseTime);
   inst()->setIClamp(sig(), iRange, (1)*iRange, (-1)*clamp);		// set current to +/- FS, -> positive current
   waitms(pulseTime);
   inst()->setVForce(sig(), vRange, (-1)*vRange);   			 // set negative voltage , -> negative current
   waitms(pulseTime);

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();
   return result();
}



//  ***************************************************************************
//  ***************************************************************************
//  check selftest voltages over selftestmux
//  measure over Channel ADC  -
//
//   force DAC voltage work only with channel 0 - actual
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class stMuxTestStability : public VIS16Test
{
   public:
      stMuxTestStability()
        : VIS16Test(1006, "stMuxTest - stability Test") {};

      virtual bool test();
};

static stMuxTestStability testStMuxTestStability;

bool stMuxTestStability::test()
{

   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	 nClamp = -0.010;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		  sampleCount  = 1;
   double	sampleFreq  = 1000;
   double vRange = 6.0;
   double voltage = 3;
   double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;  // s

   long		testNr	= 1;		// number of  measurements per voltage
   double measVoltage = 0.0;

   bool	 enableAllSTTests = false;		// enable also non ready inputs for tests


   dispTestHeader(channel(), 1006, "stMuxTestStability - Test all Selftestvoltages");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);		// open:  check output voltage

   inst()->setVForce(sig(), vRange, voltage);

   inst()->setMeasMode(sig(), ST_MUX);

   inst()->setMeasFilter(sig(), measFilter);

   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);

   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);

     inst()->setExtMeasTrigger(sig(), T_Soft);
   inst()->setMeasMode(sig(), ST_MUX);
   waitms(1);

   inst()->setMeasFilter(sig(), -1);			// set measfilter input to GND
   for ( int i = 0; i < testNr ; i++ )   {
          breakpoint("ADC switched to AGND over measmux", 5);
  	  measVoltage = triggerAndMeasure("", 5, sig(), 5e-3 , waitMeasureReady);
   // 	  measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	  checkAndDispResult(measVoltage, -0.1, 0.1,"AGND");
   }


   inst()->setMeasFilter(sig(), measFilter);

   voltage = 0;
   inst()->setStMux(module(), slot(), StMuxNone);
   waitms(5);

   for ( int i = 0; i < testNr ; i++ )   {
          breakpoint("ADC switched to StMux, StMux is open", 5);
  	  measVoltage = triggerAndMeasure("", 5, sig(), 5e-3 , waitMeasureReady);
   	  measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	  checkAndDispResult(measVoltage, -0.1, 0.1,"StMuxNone");
   }


   // ***************************       check next STMUX
   voltage = 6.0;
   inst()->setStMux(module(), slot(), StP6V0);
   waitms(1);
   for ( int i = 0; i < testNr ; i++ )   {
       breakpoint("ADC switched to StMux,  to StP6V0", 5);
       measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
       measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
       checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP6V0");
   }

   // ***************************       check next STMUX
   voltage = 2.5;
   inst()->setStMux(module(), slot(), StREF2V5);
   breakpoint("ADC switched to StMux,  to StREF2V5", 5);
   measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StREF2V5");

   // ***************************       check next STMUX
   voltage = 0;
   inst()->setStMux(module(), slot(), StSPCAL);
	for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StSPCAL", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, -0.1, 0.1,"StSPCAL");
	}

   // ***************************       check next STMUX
if (enableAllSTTests==true)  {
   voltage = -1.25;	// from DAC 0
   inst()->setStMux(module(), slot(), StDAC_CH0);
   measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *1.05, voltage *0.95,"StDAC_CH0");
   }

   // ***************************       check next STMUX
   voltage = -6.1;
   inst()->setStMux(module(), slot(), StN6V0_CH0_3);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StN6V0_CH0_3", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, voltage *1.05, voltage *0.95,"StN6V0_CH0_3");
	}

   // ***************************       check next STMUX
   voltage = -6.1;
   inst()->setStMux(module(), slot(), StN6V0_CH4_7);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StN6V0_CH4_7", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, voltage *1.05, voltage *0.95,"StN6V0_CH4_7");
	}


   // ***************************       check next STMUX
   voltage = -6.1;
   inst()->setStMux(module(), slot(), StN6V0_CH8_11);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StN6V0_CH8_11", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, voltage *1.05, voltage *0.95,"StN6V0_CH8_11");
	}

   // ***************************       check next STMUX
   voltage = -6.1;
   inst()->setStMux(module(), slot(), StN6V0_CH12_15);
   for ( int i = 0; i < testNr ; i++ )   {
       breakpoint("ADC switched to StMux,  to StN6V0_CH12_15", 5);
       measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
       measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
       checkAndDispResult(measVoltage, voltage *1.05, voltage *0.95,"StN6V0_CH12_15");
       }


   // ***************************       check next STMUX
   voltage = 3.42;
   inst()->setStMux(module(), slot(), StP3V3);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StP3V3", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP3V3");
	}

   // ***************************       check next STMUX
   voltage = 2.54;
   inst()->setStMux(module(), slot(), StP2V5);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StP2V5", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP2V5");
	}

   // ***************************       check next STMUX
   voltage = 1.88;
   inst()->setStMux(module(), slot(), StP1V8);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StP1V8", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP1V8");
	}

   // ***************************       check next STMUX
   voltage = 1.22;
   inst()->setStMux(module(), slot(), StP1V2);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StP1V2", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP1V2");
	}

   // ***************************       check next STMUX
   voltage = 0;
   inst()->setStMux(module(), slot(), StPCI_GND);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StPCI_Gnd", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, -0.5 , 0.5,"StPCI_Gnd");
	}


   // ***************************       check next STMUX
   voltage = 72;	// unregulated, depend on 48V input
   inst()->setStMux(module(), slot(), StP72V);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StP6V0", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP72V");
	}

   // ***************************       check next STMUX
   voltage = -72;	// unregulated, depend on 48V input
   inst()->setStMux(module(), slot(), StN72V);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StP6V0", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, voltage *1.05, voltage *0.95,"StN72V");
	}

   // ***************************       check next STMUX
   voltage = 33.6;	// unregulated , depend on 48V input
   inst()->setStMux(module(), slot(), StP36V);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StP36V", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP36V");
	}

   // ***************************       check next STMUX
   voltage = -33.6;	// unregulated, depend on 48V input
   inst()->setStMux(module(), slot(), StN36V);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StN36V", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage,  voltage *1.05, voltage *0.95,"StN36V");
	}

   // ***************************       check next STMUX
   voltage = 24;	// unregulated, depend on 48V input
   inst()->setStMux(module(), slot(), StP24V);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StP24V", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP24V");
	}

   // ***************************       check next STMUX
   voltage = -24;	// unregulated, depend on 48V input
   inst()->setStMux(module(), slot(), StN24V);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StN24V", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage,  voltage *1.05, voltage *0.95,"StN24V");
	}

  // ***************************       check next STMUX
   voltage = 15;
   inst()->setStMux(module(), slot(), StP15V0);
   for ( int i = 0; i < testNr ; i++ )   {
       breakpoint("ADC switched to StMux,  to StP15V0", 5);
       measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
       measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
       checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP15V0");
       }

  // ***************************       check next STMUX
   voltage = -15;
   inst()->setStMux(module(), slot(), StN15V0);
   for ( int i = 0; i < testNr ; i++ )   {
	breakpoint("ADC switched to StMux,  to StN15V0", 5);
	measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage,  voltage *1.05, voltage *0.95,"StN15V0");
	}
	


   // ***************************       check next STMUX
   voltage = 3.0;
   for ( int i = 0; i < testNr ; i++ )   {
       inst()->setStMux(module(), slot(), StREF3V0);
       breakpoint("ADC switched to StMux,  to StREF3V0", 5);
       measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
       measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
       }
   
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StREF3V0");



   // ***************************       check next STMUX
   voltage = 0;
   inst()->setStMux(module(), slot(), StMuxNone);
   waitms(10);
   breakpoint("ADC switched to StMux,  StMux is open", 5);
   measVoltage = triggerAndMeasure("", 5, sig(), 5e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, -0.1, 0.1, "StMuxNone");


   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();

   return result();
}



//  ***************************************************************************
//  ***************************************************************************
//  make slewrate Test to verify with scope
//
//  use 30mA Range
//  fix voltage
// sequence:
//       slewrate fast
//            settlingtime very fast
//            settlingtime fast
//            settlingtime slow
//            settlingtime very slow
//       slewrate slow
//            settlingtime very fast
//            settlingtime fast
//            settlingtime slow
//            settlingtime very slow
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class VITestSlewRate : public VIS16Test
{
   public:
      VITestSlewRate()
        : VIS16Test(1007, "VITestSlewRate") {};		// only for debug

      virtual bool test();
};

static VITestSlewRate testSlewRate;


bool VITestSlewRate::test()
{
//   double iRange = 0.030;		// select current range
 //  double clamp = 0.0250;		// select current clamp
   double iRange = 0.30;		// select current range
   double clamp = 0.30;		// select current clamp

   static const double ranges[] = {2.0, 6.0, 20.0, 60.0};		// voltage ranges
   //static const double voltages[] = {2.0, 6.0, 20.0, 60.0};		// voltage per range


   double vRange = 6.0;			// select voltage range
   double voltage = 2.0;		// select voltage
   double measFilter = 0.0;
   long  rng = 0;

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->linkFS(sig());
   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);

   inst()->setIClamp(sig(), iRange, clamp, -1*clamp);

   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);


      for ( rng = 0; rng <= 3; rng++ )

    {     // test all voltage ranges

//      inst()->setVForce(sig(), ranges[rng], voltages[rng]);
       inst()->setVForce(sig(), ranges[rng], 2.0);
        waitms(1);

   //  =============  slewrate fast    * setlingtime VeryFast to Veryslow

   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), VeryFast);
   VIonOff(inst(), sig());

   inst()->setSettlingTime(sig(), Fast);
   VIonOff(inst(), sig());


   inst()->setSettlingTime(sig(), Slow);
   VIonOff(inst(), sig());


   inst()->setSettlingTime(sig(), VerySlow);
   VIonOff(inst(), sig());

   //  =============  slewrate Slow    * setlingtime VeryFast to Veryslow

   inst()->setSlewRate(sig(), Slow);
   inst()->setSettlingTime(sig(), VeryFast);
   VIonOff(inst(), sig());

   inst()->setSettlingTime(sig(), Fast);
   VIonOff(inst(), sig());

   inst()->setSettlingTime(sig(), Slow);
   VIonOff(inst(), sig());

   inst()->setSettlingTime(sig(), VerySlow);
   VIonOff(inst(), sig());

   }    // for all voltages ranges

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());

    setdown();

   return result();
}



//  ***************************************************************************
///  ***************************************************************************
//  general force Current and measure Voltage test
//  switch to extern load
//
//  ***************************************************************************
// testStart
class ForceCurrentMeasureVoltage : public VIS16Test
{
   public:
      ForceCurrentMeasureVoltage()
        : VIS16Test(1010, "ForceCurrentMeasureVoltage") {};

      virtual bool test();
};

static ForceCurrentMeasureVoltage testForceCurrentMeasureVoltage;

bool ForceCurrentMeasureVoltage::test()
{
   double 	iRange = 0.030;
   double 	pClamp = 0.030;
   double	 nClamp = -0.030;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		  sampleCount  = 50;
   double	sampleFreq  = 20000;
   double vRange = 6.0;
   double voltage = 5.99;

   long		testNr	= 5;		// number of  measurements per voltage
   double measVoltage = 0.0;
   double expectResult = 0.0;
   double waitTime = 0.0;
   double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;  // s

   dispTestHeader(channel(), 1010, "ForceCurrentMeasureVoltage on extern Load - debugtest");

   setup();

//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
//   inst()->setVIGates(sig(), On, On);	  open gates before measurement

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
  // inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);

   inst()->setMultiple(sig(), sampleCount);
//     inst()->setPeriods(sig(), 1);

    inst()->setExtMeasTrigger(sig(), T_Soft);



// ******************** Prepare Single Test  **************

					// select voltage, current and ranges
   voltage=5; vRange=6;  pClamp=  25E-3; nClamp=-25E-3 ; iRange=30E-3;
   expectResult=(25E-3*64);	waitTime=10E-3;  //
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

			// open source and measure voltage
  for ( int i = 0; i < testNr ; i++ )   {
	 measVoltage = VIonMeasureAndOff(" ",5, sig(), waitTime, waitMeasureReady);
     	checkAndDispResult(measVoltage, expectResult *0.95, expectResult *1.05,"25mA at 64Ohm    IR= 30mA;  VR=6V");
   }


// **********************************************

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();

   return result();
}




//  ***************************************************************************
///  ***************************************************************************
//  general force Voltage and measure Current test
//  switch to extern load
//
//  ***************************************************************************
// testStart
class ForceVoltageMeasureCurrent : public VIS16Test
{
   public:
      ForceVoltageMeasureCurrent()
        : VIS16Test(1011, "ForceVoltageMeasureCurrent") {};

      virtual bool test();
};

static ForceVoltageMeasureCurrent testForceVoltageMeasureCurrent;

bool ForceVoltageMeasureCurrent::test()
{
   double 	iRange = 0.030;
   double 	pClamp = 0.030;
   double	 nClamp = -0.030;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		  sampleCount  = 50;
   double	sampleFreq  = 20000;
   double vRange = 6.0;
   double voltage = 5.99;

   long		testNr	= 5;		// number of  measurements per voltage
   double measCurrent = 0.0;
   double expectResult = 0.0;
   double waitTime = 0.0;
   double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;  // s

   dispTestHeader(channel(), 1011, "ForceVoltageMeasureCurrent on extern Load - debug test");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
//   inst()->setVIGates(sig(), On, On);	  open gates before measurement

   inst()->setMeasMode(sig(), Current);
   inst()->setMeasFilter(sig(), measFilter);
  // inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);

   inst()->setMultiple(sig(), sampleCount);
//     inst()->setPeriods(sig(), 1);

    inst()->setExtMeasTrigger(sig(), T_Soft);



// ******************** Prepare Single Test  **************

					// select voltage, current and ranges
   voltage=3.5; vRange=6;  pClamp=  300E-3; nClamp=-300E-3 ; iRange=300E-3;
   expectResult=(voltage/32);	waitTime=50E-3;  //
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);



//   inst()->setVIGates(sig(), On, On);	   //  open gates before measurement

   //  =============  slewrate fast    * setlingtime VeryFast to Veryslow

   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), VeryFast);
   VIonOff(inst(), sig());

   inst()->setSettlingTime(sig(), Fast);
   VIonOff(inst(), sig());


   inst()->setSettlingTime(sig(), Slow);
 VIonOff(inst(), sig());


   inst()->setSettlingTime(sig(), VerySlow);
  VIonOff(inst(), sig());

   //  =============  slewrate Slow    * setlingtime VeryFast to Veryslow

   inst()->setSlewRate(sig(), Slow);
   inst()->setSettlingTime(sig(), VeryFast);
  VIonOff(inst(), sig());

   inst()->setSettlingTime(sig(), Fast);
  VIonOff(inst(), sig());

   inst()->setSettlingTime(sig(), Slow);
  VIonOff(inst(), sig());

   inst()->setSettlingTime(sig(), VerySlow);
   VIonOff(inst(), sig());


					// open source and measure voltage
   for ( int i = 0; i < testNr ; i++ )   {
  	   measCurrent = VIonMeasureAndOff(" ",5, sig(), waitTime, waitMeasureReady);
           checkAndDispResultCurr(measCurrent, expectResult *0.95, expectResult *1.05,"25mA at 32Ohm    IR= 30mA;  VR=6V");
   }






   
#if 0

// ******************** Prepare Single Test  **************

					// select voltage, current and ranges
   voltage=0.8; vRange=6;  pClamp=  30E-3; nClamp=-30E-3 ; iRange=30E-3;
   expectResult=(voltage/32);	waitTime=50E-3;  //
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   for ( int i = 0; i < testNr ; i++ )   {
  	   measCurrent = VIonMeasureAndOff(" ",5, sig(), waitTime, waitMeasureReady);
           checkAndDispResultCurr(measCurrent, expectResult *0.95, expectResult *1.05,"25mA at 32Ohm    IR= 30mA;  VR=6V");
   }
// ******************** Prepare Single Test  **************

					// select voltage, current and ranges
   voltage=-0.8; vRange=6;  pClamp=  30E-3; nClamp=-30E-3 ; iRange=30E-3;
   expectResult=(voltage/32);	waitTime=50E-3;  //
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   for ( int i = 0; i < testNr ; i++ )   {
  	   measCurrent = VIonMeasureAndOff(" ",5, sig(), waitTime, waitMeasureReady);
           checkAndDispResultCurr(measCurrent, expectResult *1.05, expectResult *0.95,"-25mA at 32Ohm    IR= 30mA;  VR=6V");
   }

// ******************** Prepare Single Test  **************

					// select voltage, current and ranges
   voltage=18.0; vRange=20;  pClamp=  300E-3; nClamp=-300E-3 ; iRange=300E-3;
   expectResult=(voltage/32);	waitTime=50E-3;  //
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   for ( int i = 0; i < testNr ; i++ )   {
  	   measCurrent = VIonMeasureAndOff(" ",5, sig(), waitTime, waitMeasureReady);
           checkAndDispResultCurr(measCurrent, expectResult *0.95, expectResult *1.05,"150mA at 32Ohm    IR= 300mA;  VR=20V");
   }

// ******************** Prepare Single Test  **************

					// select voltage, current and ranges
   voltage=-18.0; vRange=20;  pClamp=  300E-3; nClamp=-300E-3 ; iRange=300E-3;
   expectResult=(voltage/32);	waitTime=50E-3;  //
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   for ( int i = 0; i < testNr ; i++ )   {
  	   measCurrent = VIonMeasureAndOff(" ",5, sig(), waitTime, waitMeasureReady);
           checkAndDispResultCurr(measCurrent, expectResult *1.05, expectResult *0.95,"150mA at 32Ohm    IR= 300mA;  VR=20V");
   }

#endif
// **********************************************

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();

   return result();
}



//  ***************************************************************************
//  ***************************************************************************
//  check consistance of supply off / on
//  
//  write reset and wait until supply is up again
//
//  ***************************************************************************
//  ***************************************************************************

class TestResetSupply : public VIS16Test
{
   public:
      TestResetSupply ()
        : VIS16Test(1100, "TestResetSupply") {};

      virtual bool test();
};

static TestResetSupply TestResetSupply;

bool TestResetSupply::test()
{
  int adr = 0; 
  //UINT32 data =0;
  //UINT32 dataComp =0;
  UINT32 readData = 0;
  long j=0;
  
  dispTestHeader(channel(), 1100, "Reset Supplies and check until supply is on - debug test");

 adr = 0;			// test pci testregister
 for ( int i = 0; i < 10000 ; i++ )
	 {
	 inst()-> writeReg(module(), slot(),  0x74, 0xff,  0);

	waitms(100.0);

	 readData=0;
	 j=1;
	 while ((readData&0x80)==0)
	 {
	 	inst()-> readReg(module(), slot(),  0x74, readData,  0);
		if ((readData&0x80)==0)
		{
	      		waitms(100.0);
			std::cout << "   Test " << j << " nok " << readData<<std::endl;
			j++;
		}
		else
		{
			std::cout << "   Test " << j << " ok " << readData<<std::endl;
		}
	
	}
	LOGFILE << "Run " << i << " ok" << std::endl;
	
	waitms(10000);

	  }

    return result();
}	// TestTestRegister::test()





//  ***************************************************************************
//  ***************************************************************************
//  make command tests for software tests
//
//
//
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class commandTest : public VIS16Test
{
   public:
      commandTest()
        : VIS16Test(1101, "commandTest") {};

      virtual bool test();
};

static commandTest testCommandTest;


bool commandTest::test()
{
   //double 	iRange = 0.030;
   //double 	pClamp = 0.030;
   //double	 nClamp = -0.030;
   //double	measFilter	= 12500;		// -1.0,   0.0,  12500,  25000
   //long		  sampleCount  = 1;
   //double	sampleFreq  = 20000;
   //double vRange = 6.0;
   //double voltage = 5.99;

   //long		testNr	= 5;		// number of  measurements per voltage
   //double measVoltage = 0.0;

   dispTestHeader(channel(), 1101, "commandtest");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );


  // selftest commands
	 //inst()->setPowerSupply(module(), slot(), StV0,   StV0);
	 //inst()->setPowerSupply(module(), slot(), StV30, StVDNC);
	 //inst()->setPowerSupply(module(), slot(), StVDNC, StV30);
// inst()->setPowerSupply(module(), slot(), StV25,  StV70);
// inst()->setPowerSupply(module(), slot(), StV25,  StV65);
//  inst()->setPowerSupply(module(), slot(), StV30,  StV45);
//   inst()->setPowerSupply(module(), slot(), StV40,  StV40);
//   inst()->setPowerSupply(module(), slot(), StV45,  StV30);
//   inst()->setPowerSupply(module(), slot(), StV65,  StV25);
//   inst()->setPowerSupply(module(), slot(), StV70,  StV25);
//   inst()->setPowerSupply(module(), slot(), StV75,  StVDNC);
//   inst()->setPowerSupply(module(), slot(), StV70,  StV70);

   inst()->setDMMToCalSBus(module(), slot(), Off, Off,
                                           Off, Off,
                                           Off, Off);

   inst()->setDMMToCalSBus(module(), slot(), On,  On,
                                           On,  On,
                                           On,  On);

   inst()->setDMMToCalSBus(module(), slot(), On,  On,
                                           On,  On,
                                           On,  Off);

   inst()->setDMMToCalSBus(module(), slot(), On,  On,
                                           On,  On,
                                           Off, Off);

   inst()->setDMMToCalSBus(module(), slot(), On,  On,
                                           On,  Off,
                                           Off, Off);

   inst()->setDMMToCalSBus(module(), slot(), On,  On,
                                           Off, Off,
                                           Off, Off);

   inst()->setDMMToCalSBus(module(), slot(), On,  Off,
                                           Off, Off,
                                           Off, Off);

   inst()->setDMMToCalSBus(module(), slot(), Off, Off,
                                           Off, Off,
                                           Off, On);

   inst()->setDMMToCalSBus(module(), slot(), Off, Off,
                                           Off, Off,
                                           Off, Off);

   inst()->setCalibrationLoads(module(), slot(), StLoadNone);
   inst()->setCalibrationLoads(module(), slot(), St10R);
   inst()->setCalibrationLoads(module(), slot(), St100R);
   inst()->setCalibrationLoads(module(), slot(), St10K);
   inst()->setCalibrationLoads(module(), slot(), St1M);
   inst()->setCalibrationLoads(module(), slot(), StLoadNone);

   inst()->setCalBusFsLink(module(), slot(), Off, Off);
   inst()->setCalBusFsLink(module(), slot(), On,  DNC);
   inst()->setCalBusFsLink(module(), slot(), DNC, On);
   inst()->setCalBusFsLink(module(), slot(), Off, DNC);
   inst()->setCalBusFsLink(module(), slot(), DNC, Off);
   inst()->setCalBusFsLink(module(), slot(), Off, Off);

   inst()->setChannelToCalBus(module(), slot(), 0, Off, Off, Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 0, On,  Off, Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 0, Off, On,  Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 0, Off, Off, On,  On,  false);
   inst()->setChannelToCalBus(module(), slot(), 1, On,  Off, Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 0, Off, Off, Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 0, On,  Off, Off, Off, true);
   inst()->setChannelToCalBus(module(), slot(), 0, Off, Off, On, Off,  true);
   inst()->setChannelToCalBus(module(), slot(), 0, Off, Off, Off, Off, true);
   inst()->setChannelToCalBus(module(), slot(), 1, Off, Off, Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 1, On,  Off, Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 1, Off, On,  Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 1, Off, Off, On,  On,  false);
   inst()->setChannelToCalBus(module(), slot(), 1, Off, Off, Off, Off, true);
   inst()->setChannelToCalBus(module(), slot(), 1, On,  Off, Off, Off, true);
   inst()->setChannelToCalBus(module(), slot(), 1, Off, Off, On, Off,  true);
   inst()->setChannelToCalBus(module(), slot(), 1, Off, Off, Off, Off, true);
   inst()->setChannelToCalBus(module(), slot(), 14, Off, Off, Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 14, On,  Off, Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 14, Off, On,  Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 14, Off, Off, On,  On,  false);
   inst()->setChannelToCalBus(module(), slot(), 14, Off, Off, Off, Off, true);
   inst()->setChannelToCalBus(module(), slot(), 14, On,  Off, Off, Off, true);
   inst()->setChannelToCalBus(module(), slot(), 14, Off, Off, On, Off,  true);
   inst()->setChannelToCalBus(module(), slot(), 14, Off, Off, Off, Off, true);
   inst()->setChannelToCalBus(module(), slot(), 15, Off, Off, Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 15, On,  Off, Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 15, Off, On,  Off, Off, false);
   inst()->setChannelToCalBus(module(), slot(), 15, Off, Off, On,  On,  false);
   inst()->setChannelToCalBus(module(), slot(), 15, Off, Off, Off, Off, true);
   inst()->setChannelToCalBus(module(), slot(), 15, On,  Off, Off, Off, true);
   inst()->setChannelToCalBus(module(), slot(), 15, Off, Off, On, Off,  true);
   inst()->setChannelToCalBus(module(), slot(), 15, Off, Off, Off, Off, true);


   inst()->setStMux(module(), slot(), StMuxNone);
   inst()->setStMux(module(), slot(), StP3V3);
   inst()->setStMux(module(), slot(), StP2V5);
   inst()->setStMux(module(), slot(), StP1V8);
   inst()->setStMux(module(), slot(), StP1V2);
   inst()->setStMux(module(), slot(), StPCI_GND);
   inst()->setStMux(module(), slot(), StP72V);
   inst()->setStMux(module(), slot(), StP36V);
   inst()->setStMux(module(), slot(), StP24V);
   inst()->setStMux(module(), slot(), StN72V);
   inst()->setStMux(module(), slot(), StN36V);
   inst()->setStMux(module(), slot(), StN24V);
   inst()->setStMux(module(), slot(), StP15V0);
   inst()->setStMux(module(), slot(), StN15V0);
   inst()->setStMux(module(), slot(), StP6V0);
   inst()->setStMux(module(), slot(), StREF2V5);
   inst()->setStMux(module(), slot(), StSPCAL);
   inst()->setStMux(module(), slot(), StDAC_CH0);
   inst()->setStMux(module(), slot(), StN6V0_CH0_3);
   inst()->setStMux(module(), slot(), StN6V0_CH4_7);
   inst()->setStMux(module(), slot(), StN6V0_CH8_11);
   inst()->setStMux(module(), slot(), StN6V0_CH12_15);
   inst()->setStMux(module(), slot(), StMuxNone);


   inst()->setStMuxToCalBus(module(), slot(), true);
   inst()->setStMuxToCalBus(module(), slot(), false);

   inst()->setAGNDToCalBus(module(), slot(), true, true);
   inst()->setAGNDToCalBus(module(), slot(), false, false);






   setdown();

   return result();
}









// ******************************************************************************************
// old tests with are now available 2xxx where xxx is the old number
//
//
// ******************************************************************************************



//  ***************************************************************************
//  ***************************************************************************
//  check VersionRegisters  of Board, FPGAs
//
//
//
//  ***************************************************************************
//  ***************************************************************************

#if 0
class TestVersionRegisterOld : public VIS16Test
{
   public:
       TestVersionRegisterOld ()
        : VIS16Test(2010, "OldTestVersionRegister") {};

      virtual bool test();
};

static TestVersionRegisterOld TestVersionRegisterOld;

bool TestVersionRegisterOld::test()
{
	const  long	selftestVersion =  1000+8;		// version of selftest;  > 1000 if internal

     struct  versions_t   { const csc::UINT32 registerAdr;
     				double		LL;
				double		UL;
				char*			   helptext;
				};

	const  versions_t   versions[]  =   {
								{ 	0x000030,    0,	16,   "VIS16 BoardVersion"},
								{ 	0x000030,    0,	16,   "VIS16 Board Revision"},
								{ 	0x000034,    0,	0xFF,   	"FPGA Revision PCI_IF" },
								{ 	0x000034,    0,	0xFF,   	"FPGA Version PCI_IF" },
								{ 	0x0000EC,   0, 0xFFFF,   "FPGA Build     PCI_IF" },
								{ 	0x178034,    0,	0xFF,   	"FPGA Revision Levelshift" },
								{ 	0x178034,    0,	0xFF,   	"FPGA Version Levelshift" },
								{ 	0x1780EC,   0, 0xFFFF,    "FPGA Build     Levelshift" },
								{ 	0x180034,    0,	0xFF,   	"FPGA Revision Channel " },
								{ 	0x180034,    0,	0xFF,   	"FPGA Version Channel" },
								{ 	0x1800EC,   0, 0xFFFF,    "FPGA Build     Channel" },
								{ 	0x000034,    0,	0x7FFF,   "FPGA svn Version PCI_IF" },
								{ 	0x178034,    0,	0x7FFF,   "FPGA svn Version Levelshift" },
								{    	0x180034,    0,	0x7FFF,   "FPGA svn Version Channel" },

							};


	const  versions_t   versionsRev0[]  =   {
								{ 	0x000030,    0,	16,   "VIS16 BoardVersion"},
								{ 	0x000030,    0,	16,   "VIS16 Board Revision"},
								{ 	0x000034,    0,	0x7FFF,   "FPGA svn Version PCI_IF" },
								{ 	0x178034,    0,	0x7FFF,   "FPGA svn Version Levelshift" },
								{    	0x180034,    0,	0x7FFF,   "FPGA svn Version Channel" },
								
							};

	csc::UINT32	yearSvnCommit;
	csc::UINT32     dateSvnCommit;
	csc::UINT32	timeSvnCommit;
	csc::UINT32	yearLastBuild;
	csc::UINT32     dateLastBuild;
	csc::UINT32	timeLastBuild;

							// coding of fpga versions
//      0: rev/version
//      1: build (=register 0xec)
//      2: bit 15='1'->local modified version, bits 14:0->svn repo version number
// 	3: year of last svn commit (0x2005 means year 2005)
//   	4: date of last svn commit (format mmdd: 0x0419 means 04/19)
//	5: time of last svn commit (format hhmm: 0x0947 means 9:47)
//	6: year of last build (0x2005 means year 2005)
//	7: date of last build (format mmdd: 0x0419 means 04/19)
//	8: time of last build (format hhmm: 0x0947 means 9:47)


  int adr = 0;
  UINT32 readData = 0;

   dispTestHeader(channel(), 2010, "Versions of Software / Hardware - old version");

 										// display software version of selftest
										// must edit in this textfile
  checkAndDisp(selftestVersion, 0, 0xFFFF,  "Selftest Version");

  adr =0; 									 // read Board Version
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);

  adr = 1;  									// read Board Revision
   inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);




  adr =2; 									 // read FPGA Revision  PCI IF
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);

  adr = 3;  									// read FPGA Version
   inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);

  adr = 4;  									// read FPGA Build
   inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFFFF );		// revision  bit 0..7
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);



  adr =5; 									 // read FPGA Revision   Levelshift
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);
  
  adr = 6;  									// read FPGA Version
   inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);

  adr = 7;  									// read FPGA Build
   inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFFFF );		// revision  bit 0..7
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);



  adr =8; 									 // read FPGA Revision   Channel
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);

  adr = 9;  									// read FPGA Version
   inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);

  adr = 10;  									// read FPGA Build
   inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFFFF );		// revision  bit 0..7
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);



 for ( adr = 11; adr < 14 ; adr++ )					// read Fpga Version and buld dates
	 {
         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 2,  0);	
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
	 checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 3,  0);	
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, yearSvnCommit,  0);
	 
         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 4,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, dateSvnCommit,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 5,  0);	
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, timeSvnCommit,  0);
	 
         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 6,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, yearLastBuild,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 7,  0);	
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, dateLastBuild,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 8,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, timeLastBuild,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 0,  0);

 	LOGFILE << hex ;

	if (adr==11)    LOGFILE << "Pass   // FPGA PCI_IF      svn commit date:   "   ;
	if (adr==12)    LOGFILE << "Pass   // FPGA Levelshift  svn commit date:   "   ;
	if (adr==13)    LOGFILE << "Pass   // FPGA Channel    svn commit date:   "   ;
	 LOGFILE  << dateSvnCommit  <<  yearSvnCommit <<  "  time: "  <<  timeSvnCommit  <<    endl;

	if (adr==11)    LOGFILE << "Pass   // FPGA PCI_IF      last build date:   "   ;
	if (adr==12)    LOGFILE << "Pass   // FPGA Levelshift  last build date:   "   ;
	if (adr==13)    LOGFILE << "Pass   // FPGA Channel    last build date:   "   ;
	 LOGFILE  << dateLastBuild  <<  yearLastBuild <<  "  time: "  <<    timeLastBuild  <<    endl;

	LOGFILE << dec ;

	}
   return result();
}
#endif

//  ***************************************************************************
//  ***************************************************************************
//  check TestRegister write/read for all FPGAs
//
//  register read is complement to write
//
//  ***************************************************************************
//  ***************************************************************************

class TestTestRegister1 : public VIS16Test
{
   public:
      TestTestRegister1 ()
        : VIS16Test(2012, "TestTestRegister") {};

      virtual bool test();
};

static TestTestRegister1 TestTestRegister1;

bool TestTestRegister1::test()
{

   const csc::UINT32 TestRegisterMap[] = { 0x000038, 0x178038,
                                 0x180038, 0x188038,  0x190038, 0x198038,  0x1A0038, 0x1A8038,  0x1B0038, 0x1B8038,
				 0x1C0038, 0x1C8038,  0x1D0038, 0x1D8038,  0x1E0038, 0x1E8038,  0x1F0038, 0x1F8038 };

   const csc::UINT32 TestRegister16bitWrite[] = {
                                 0x0000,
				 0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0020, 0x0040, 0x0080,
				 0x0100, 0x0200, 0x0400, 0x0800, 0x1000, 0x2000, 0x4000, 0x8000,
   				 0xFFFF};

    const csc::UINT32 TestRegister32bitWrite[] = {
                                 0x00000000,
				 0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
				 0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
				 0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
				 0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
   				 0xFFFFFFFF};

  int adr = 0;
  UINT32 data =0;
  UINT32 dataComp =0;
  UINT32 readData = 0;


   dispTestHeader(-1, 2012, "TestRegister - test all testregister of each Channel - old version");

  LOGFILE << hex ;

 adr = 0;			// test pci testregister
 for ( int i = 0; i < 34 ; i++ )
	 {
	 data = TestRegister32bitWrite[i];
	 dataComp = ~data;
	 inst()-> writeReg(module(), slot(),  TestRegisterMap[adr], data,  0);
	 inst()-> readReg(module(), slot(),  TestRegisterMap[adr], readData,  0);

	 if  (readData == dataComp)
	      LOGFILE << "Pass    // Adr: " << "0x" << TestRegisterMap[adr]  << " Read:  0x" <<  readData  <<   " Expect:  0x"  <<  dataComp <<
	      						" Write: 0x" << data <<    endl;
	 else
	      LOGFILE << "Fail    // Adr: " << "0x" << TestRegisterMap[adr]  << " Read:  0x" <<  readData  <<   " Expect:  0x"  <<  dataComp <<
	      						" Write: 0x" << data <<    endl;
	      setFail();
	  }

  for ( adr = 1; adr < 18 ; adr++ )
	   {
    		for ( int i = 0; i < 18 ; i++ )
    		 {
 	     		data = TestRegister16bitWrite[i];
	    		dataComp = ~data & 0x0000FFFF;
 	     		inst()-> writeReg(module(), slot(),  TestRegisterMap[adr], data,  0);
 	    		inst()-> readReg(module(), slot(),  TestRegisterMap[adr], readData,  0);

	 if  (readData == dataComp)
	      LOGFILE << "Pass    // Adr: " << "0x" << TestRegisterMap[adr]  << " Read:  0x" <<  readData  <<   " Expect:  0x"  <<  dataComp <<
	      						" Write: 0x" << data <<    endl;
	 else
	      LOGFILE << "Fail    // Adr: " << "0x" << TestRegisterMap[adr]  << " Read:  0x" <<  readData  <<   " Expect:  0x"  <<  dataComp <<
	      						" Write: 0x" << data <<    endl;
	      setFail();
	       }
	   }   // test level shift and all channels

  LOGFILE << dec ;

    return result();

}	// TestTestRegister::test()




class TestVersionRegisterRev1 : public VIS16Test
{
   public:
       TestVersionRegisterRev1 ()
        : VIS16Test(2016, "TestVersionRegister Rev1/A") {};

      virtual bool test();
};

static TestVersionRegisterRev1 TestVersionRegisterRev1;

bool TestVersionRegisterRev1::test()
{
	const  long	selftestVersion =  5;		// version of selftest

     struct  versions_t   { const csc::UINT32 registerAdr;
     				double		LL;
				double		UL;
				char*			   helptext;
				};

	const  versions_t   versions[]  =   {
								{ 	0x000030,    0,	16,   "VIS16 BoardVersion"},
								{ 	0x000030,    0,	16,   "VIS16 Board Revision"},
								{ 	0x000034,    0,	0x7FFF,   "FPGA svn Version PCI_IF" },
								{ 	0x178034,    0,	0x7FFF,   "FPGA svn Version Levelshift" },
								{    	0x180034,    0,	0x7FFF,   "FPGA svn Version Channel" },

							};	

	csc::UINT32	yearSvnCommit;
	csc::UINT32     dateSvnCommit;
	csc::UINT32	timeSvnCommit;
	csc::UINT32	yearLastBuild;
	csc::UINT32     dateLastBuild;
	csc::UINT32	timeLastBuild;
								
							// coding of fpga versions
//      0: bit 15='1'->local modified version, bits 14:0->svn repo version number
// 	1: year of last svn commit (0x2005 means year 2005)
//   	2: date of last svn commit (format mmdd: 0x0419 means 04/19)
//	3: time of last svn commit (format hhmm: 0x0947 means 9:47)
//	4: year of last build (0x2005 means year 2005)
//	5: date of last build (format mmdd: 0x0419 means 04/19)
//	6: time of last build (format hhmm: 0x0947 means 9:47)


  int adr = 0;
  UINT32 readData = 0;

  dispTestHeader(channel(), 2016, "Versions of Software / Hardware - VIS16 01 REVA");

 										// display software version of selftest
										// must edit in this textfile
  checkAndDisp(selftestVersion, 0, 0xFFFF,  "Selftest Version");

  adr =0; 									 // read Board Version
  inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );		// version  bit 8..15
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);
  
  adr = 1;  									// read Board Revision
   inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );		// revision  bit 0..7
  checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);


 for ( adr = 2; adr < 5 ; adr++ )					// read Fpga Version and buld dates
	 {
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, readData,  0);
	 checkAndDisp(readData, versions[adr].LL, versions[adr].UL,  versions[adr].helptext);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 1,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, yearSvnCommit,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 2,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, dateSvnCommit,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 3,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, timeSvnCommit,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 4,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, yearLastBuild,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 5,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, dateLastBuild,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 6,  0);
	 inst()-> readReg(module(), slot(),  versions[adr].registerAdr, timeLastBuild,  0);

         inst()-> writeReg(module(), slot(),  versions[adr].registerAdr, 0,  0);

 	LOGFILE << hex ;

	if (adr==2)    LOGFILE << "Pass   // FPGA PCI_IF      svn commit date:   "   ;
	if (adr==3)    LOGFILE << "Pass   // FPGA Levelshift  svn commit date:   "   ;
	if (adr==4)    LOGFILE << "Pass   // FPGA Channel    svn commit date:   "   ;
	 LOGFILE  << dateSvnCommit  <<  yearSvnCommit <<  "  time: "  <<  timeSvnCommit  <<    endl;

	if (adr==2)    LOGFILE << "Pass   // FPGA PCI_IF      last build date:   "   ;
	if (adr==3)    LOGFILE << "Pass   // FPGA Levelshift  last build date:   "   ;
	if (adr==4)    LOGFILE << "Pass   // FPGA Channel    last build date:   "   ;
	 LOGFILE  << dateLastBuild  <<  yearLastBuild <<  "  time: "  <<    timeLastBuild  <<    endl;

	LOGFILE << dec ;

	}

   return result();


}	// TestVersionRegister::test()



//  ***************************************************************************
//  ***************************************************************************
//  check selftest voltages over selftestmux
//  measure over Channel ADC  -
//
//   force DAC voltage work only with channel 0 - actual
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class stMuxTest : public VIS16Test
{
   public:
      stMuxTest()
        : VIS16Test(2050, "stMuxTest") {};

      virtual bool test();
};

static stMuxTest testStMux;

bool stMuxTest::test()
{

   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	 nClamp = -0.010;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		  sampleCount  = 10;
   double	sampleFreq    = 100000;
   double vRange = 6.0;
   double voltage = 3;
   double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;  // s

   long		testNr	= 1;		// number of  measurements per voltage
   double measVoltage = 0.0;

   bool	 enableAllSTTests = false;		// enable also non ready inputs for tests


   dispTestHeader(channel(), 2050, "stMuxTest - Test all Selftestvoltages old serial version");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);		// open:  check output voltage

   inst()->setVForce(sig(), vRange, voltage);

   inst()->setMeasMode(sig(), ST_MUX);

   inst()->setMeasFilter(sig(), measFilter);

   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);

   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);

     inst()->setExtMeasTrigger(sig(), T_Soft);
   inst()->setMeasMode(sig(), ST_MUX);
   waitms(1);

   inst()->setMeasFilter(sig(), -1);			// set measfilter input to GND
   for ( int i = 0; i < testNr ; i++ )   {
   	  measVoltage = triggerAndMeasure("ADC switched to AGND over measmux", 5, sig(), 5e-3 , waitMeasureReady);
   // 	  measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	  checkAndDispResult(measVoltage, -0.1, 0.1,"AGND");
   }

   inst()->setMeasFilter(sig(), measFilter);

   voltage = 0;
   inst()->setStMux(module(), slot(), StMuxNone);
   waitms(5);

   for ( int i = 0; i < testNr ; i++ )   {
    	  measVoltage = triggerAndMeasure("ADC switched to StMux, StMux is open", 5, sig(), 5e-3 , waitMeasureReady);
   	  measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	  checkAndDispResult(measVoltage, -0.1, 0.1,"StMuxNone");
   }


   // ***************************       check next STMUX
   voltage = 6.0;
   inst()->setStMux(module(), slot(), StP6V0);
   waitms(1);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StP6V0", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP6V0");

   // ***************************       check next STMUX
   voltage = 2.5;
   inst()->setStMux(module(), slot(), StREF2V5);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StREF2V5", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StREF2V5");

   // ***************************       check next STMUX
   voltage = 0;
   inst()->setStMux(module(), slot(), StSPCAL);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StSPCAL", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, -0.1, 0.1,"StSPCAL");

   // ***************************       check next STMUX   not done
if (enableAllSTTests==true)  {
   voltage = -1.25;	// from DAC 0
   inst()->setStMux(module(), slot(), StDAC_CH0);
   measVoltage = triggerAndMeasure("", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *1.05, voltage *0.95,"StDAC_CH0");
   }

   // ***************************       check next STMUX
   voltage = -6.1;
   for ( int i = 0; i < testNr ; i++ )   {
	inst()->setStMux(module(), slot(), StN6V0_CH0_3);
	measVoltage = triggerAndMeasure("ADC switched to StMux,  to StN6V0_CH0_3", 5, sig(), 2e-3 , waitMeasureReady);
	measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
	checkAndDispResult(measVoltage, voltage *1.05, voltage *0.95,"StN6V0_CH0_3");
   }

   // ***************************       check next STMUX
   voltage = -6.1;
   inst()->setStMux(module(), slot(), StN6V0_CH4_7);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StN6V0_CH4_7", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *1.05, voltage *0.95,"StN6V0_CH4_7");

   // ***************************       check next STMUX
   voltage = -6.1;
   inst()->setStMux(module(), slot(), StN6V0_CH8_11);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StN6V0_CH8_11", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *1.05, voltage *0.95,"StN6V0_CH8_11");

   // ***************************       check next STMUX
   voltage = -6.1;
   inst()->setStMux(module(), slot(), StN6V0_CH12_15);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StN6V0_CH12_15", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *1.05, voltage *0.95,"StN6V0_CH12_15");



   // ***************************       check next STMUX
   voltage = 3.42;
   inst()->setStMux(module(), slot(), StP3V3);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StP3V3", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP3V3");

   // ***************************       check next STMUX
   voltage = 2.54;
   inst()->setStMux(module(), slot(), StP2V5);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StP2V5", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP2V5");

   // ***************************       check next STMUX
   voltage = 1.88;
   inst()->setStMux(module(), slot(), StP1V8);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StP1V8", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP1V8");

   // ***************************       check next STMUX
   voltage = 1.22;
   inst()->setStMux(module(), slot(), StP1V2);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StP1V2", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP1V2");

   // ***************************       check next STMUX
   voltage = 0;
   inst()->setStMux(module(), slot(), StPCI_GND);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StPCI_Gnd", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, -0.5 , 0.5,"StPCI_Gnd");




   // ***************************       check next STMUX
   voltage = 72;	// unregulated, depend on 48V input
   inst()->setStMux(module(), slot(), StP72V);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StP72", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP72V");

   // ***************************       check next STMUX
   voltage = -72;	// unregulated, depend on 48V input
   inst()->setStMux(module(), slot(), StN72V);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StN72", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *1.05, voltage *0.95,"StN72V");

   // ***************************       check next STMUX
   voltage = 33.6;	// unregulated , depend on 48V input
   inst()->setStMux(module(), slot(), StP36V);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StP36V", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP36V");

   // ***************************       check next STMUX
   voltage = -33.6;	// unregulated, depend on 48V input
   inst()->setStMux(module(), slot(), StN36V);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StN36V", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage,  voltage *1.05, voltage *0.95,"StN36V");

   // ***************************       check next STMUX
   voltage = 24;	// unregulated, depend on 48V input
   inst()->setStMux(module(), slot(), StP24V);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StP24V", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP24V");

   // ***************************       check next STMUX
   voltage = -24;	// unregulated, depend on 48V input
   inst()->setStMux(module(), slot(), StN24V);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StN24V", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage,  voltage *1.05, voltage *0.95,"StN24V");

  // ***************************       check next STMUX
   voltage = 15;
   inst()->setStMux(module(), slot(), StP15V0);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StP15V0", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StP15V0");

  // ***************************       check next STMUX
   voltage = -15;
   inst()->setStMux(module(), slot(), StN15V0);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StN15V0", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage,  voltage *1.05, voltage *0.95,"StN15V0");



   // ***************************       check next STMUX
   voltage = 3.0;
   inst()->setStMux(module(), slot(), StREF3V0);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  to StREF3V0", 5, sig(), 2e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   
   checkAndDispResult(measVoltage, voltage *0.95, voltage *1.05,"StREF3V0");



   // ***************************       check next STMUX
   voltage = 0;
   inst()->setStMux(module(), slot(), StMuxNone);
   measVoltage = triggerAndMeasure("ADC switched to StMux,  StMux is open", 5, sig(), 5e-3 , waitMeasureReady);
   measVoltage = measVoltage * inst()->getStMuxFactor(module(),slot());
   checkAndDispResult(measVoltage, -0.1, 0.1, "StMuxNone");


   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();

   return result();
}



// ***********************************************************************************
//   run tests for all 16 channels - only selftest mux
//
// ***********************************************************************************

class TestsequenceAllChannelsStartup1 : public VIS16Test
{
   public:
      TestsequenceAllChannelsStartup1 ()
        : VIS16Test(2059, "Test STMux of all channels - serial") {};

      virtual bool test();
};

static TestsequenceAllChannelsStartup1 testTestsequenceAllChannelsStartup1;

bool TestsequenceAllChannelsStartup1::test()
{
      //int loops=10000;
      int startCh = 0;
      int stopCh = 15;
      int ch = 0;

   //	for ( int i = 0; i <= loops ; i++ )
      {
      	for ( ch = startCh; ch <= stopCh; ch++ )
	{
		cout << "Run Test Measure STMUX       Channel: " << ch << endl;
 		testStMux.run(ch);

	}    // for ch

   }    // for i

   return result();
}	// TestsequenceAllChannelsStartup::test()





//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Voltage with onboard ADC
//
//  V-Range   2V, 6V, 20V,  60V
//  I-Range fix  30mA
//
//  measure with Single Measurement
//  ***************************************************************************
//  ***************************************************************************
// testStart
class VITestMeasureTestSingle : public VIS16Test
{
   public:
      VITestMeasureTestSingle()
        : VIS16Test(2060, "VITestMeasureTestSingle") {};

      virtual bool test();
};


static VITestMeasureTestSingle testVITestMeasureTestSingle;


bool VITestMeasureTestSingle::test()
{
   long 	  shortForceSense = 0;	// org 0  temp
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	 nClamp = -0.020;
   double	measFilter	= 12500;		// -1.0,   0.0,  12500,  25000
   long		  sampleCount  = 1;
   double	sampleFreq  = 20000;		// in kHz
//   double	maxErrorFS = 0.005;	//  = x *0.5 / 100       max FSR error for limit calculation
   double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation

    double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;   // s
  waitMeasureReady =0;

   long		testNr	= 5;		// number of  measurements per voltage
   double measVoltage = 0.0;

   dispTestHeader(channel(), 2060, "VITestMeasureTestSingle - Force Voltage & Measure Voltage - old version");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   double vRange = 6.0;
   double voltage = 5.99;

   if (shortForceSense==1)
    	inst()->linkFS(sig());
	
   if (shortForceSense==1)
    	inst()->linkFS(sig());
	else    inst()->unlinkFS(sig());


   inst()->setSlewRate(sig(), Fast);			//!!!!! temp
   inst()->setSettlingTime(sig(), Fast);


   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   voltage = 5.0;
   inst()->setVForce(sig(), vRange, voltage);

   inst()->setMeasMode(sig(), Voltage);

   inst()->setMeasFilter(sig(), measFilter);
// inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);
    inst()->setExtMeasTrigger(sig(), T_Soft);





//  ***************** 2 V force/measure Range   *************************************
    vRange = 2.0;
    dispString("V-Range = 2.0V");

 //  ******************* force voltage and measue  *************
   voltage = 2.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 2V in 2V Range - Measure Voltage with ADC", 5);

 	for ( int i = 0; i < testNr ; i++ )
 {
 	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);

	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 2.00V;  VR=2V; IR=30mA");
 }

 //  ******************* force voltage and measue  *************
   voltage = 1.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 1V in 2V Range - Measure Voltage with ADC", 5);
 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 1.00V;  VR=2V; IR=30mA");
 }

  //  ******************* force voltage and measue  *************
   voltage = 0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

  breakpoint("Force 0V in 2V Range - Measure Voltage with ADC", 5);
 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 0.00V;  VR=2V; IR=30mA");
 }


    //  ******************* force voltage and measue  *************
 voltage = -1.0;

   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

  breakpoint("Force -1V in 2V Range - Measure Voltage with ADC", 5);
 	for ( int i = 0; i < testNr ; i++ )
 {
	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-1.00V;  VR=2V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -2.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

  breakpoint("Force -2V in 2V Range - Measure Voltage with ADC", 5);

 	for ( int i = 0; i < testNr ; i++ )
 {
	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-2.00V;  VR=2V; IR=30mA");
 }

   dispString("");



//  ***************** 6 V force/measure Range   *************************************
    vRange =6.0;
    dispString("V-Range = 6.0V");
 //  ******************* force voltage and measue  *************
   voltage = 6.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 6V in 6V Range - Measure Voltage with ADC", 5);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 6.00V;  VR=6V; IR=30mA");
 }

   voltage = 5.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 5.00V;  VR=6V; IR=30mA");
 }

  //  ******************* force voltage and measue  *************
   voltage = 2.5;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 2.50V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = 0.05;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=0.05V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = 0.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);
   breakpoint("Force 0V in 6V Range - Measure Voltage with ADC", 5);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=0.00V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -0.05;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-0.05V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -2.5;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-2.50V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -5.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-5.00V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -6.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force -6V in 6V Range - Measure Voltage with ADC", 5);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-6.00V;  VR=6V; IR=30mA");
 }

    dispString("");



//  ***************** 20 V force/measure Range   *************************************
    vRange = 20.0;
    dispString("V-Range = 20.0V");
 //  ******************* force voltage and measue  *************
   voltage = 20.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 20V in 20V Range - Measure Voltage with ADC", 5);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 20.0V;  VR=20V; IR=30mA");
 }

 //  ******************* force voltage and measue  *************
   voltage = 19.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 19.0V;  VR=20V; IR=30mA");
 }

  //  ******************* force voltage and measue  *************
   voltage = 10.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
 	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 10.0V;  VR=20V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = 0.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 0V in 20V Range - Measure Voltage with ADC", 5);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 0.00V;  VR=20V; IR=30mA");
 }


    //  ******************* force voltage and measue  *************
   voltage = -10.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-10.0V;  VR=20V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -19.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-19.0V;  VR=20V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -20.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force -20V in 20V Range - Measure Voltage with ADC", 5);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-20.0V;  VR=20V; IR=30mA");
 }

   dispString("");

//  ***************** 60 V force/measure Range   *************************************
    vRange = 60.0;
    dispString("V-Range = 60.0V");
 //  ******************* force voltage and measue  *************
   voltage = 60.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 60V in 60V Range - Measure Voltage with ADC", 5);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 60.0V;  VR=20V; IR=30mA");
 }


 //  ******************* force voltage and measue  *************
   voltage = 55.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 55.0V;  VR=60V; IR=30mA");
 }

  //  ******************* force voltage and measue  *************
   voltage = 30.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
 	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 30.0V;  VR=60V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = 0.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force 0V in 60V Range - Measure Voltage with ADC", 5);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 0.00V;  VR=60V; IR=30mA");
 }


    //  ******************* force voltage and measue  *************
   voltage = -30.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-30.0V;  VR=60V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -55.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-55.0V;  VR=60V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -60.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

   breakpoint("Force -60V in 60V Range - Measure Voltage with ADC", 5);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-60.0V;  VR=60V; IR=30mA");
 }

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();
   return result();
}







//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Voltage with onboard ADC
//
//  V-Range   2V, 6V, 20V,  60V
//  I-Range fix  30mA
//
//  measure with Multiple Measurement
//  ***************************************************************************
//  ***************************************************************************
// testStart
class VITestMeasureTestMultiple : public VIS16Test
{
   public:
      VITestMeasureTestMultiple()
        : VIS16Test(2061, "VITestMeasureTestMultiple") {};

      virtual bool test();
};


static VITestMeasureTestMultiple    testVITestMeasureTestMultiple;


bool VITestMeasureTestMultiple::test()
{
   long 	  shortForceSense = 1;
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	 nClamp = -0.020;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		  sampleCount  = 10;
 double	sampleFreq  = 20000;		// in kHz
//   double	maxErrorFS = 0.003;	//  = x *0.5 / 100       max FSR error for limit calculation
   double	maxErrorFS = (1.4  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation
   //double	posSupply	= 60;
   //double	negSupply	= -60;

    double	waitMeasureReady = (sampleCount * (1/sampleFreq));  // s
  waitMeasureReady =0;

   long		testNr	= 5;		// number of  measurements per voltage
   double measVoltage = 0.0;
   vector<double> samples ;

   dispTestHeader(channel(), 2061, "VITestMeasureTestMultiple - Force Voltage & Measure Voltage old version");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   double vRange = 6.0;
   double voltage = 5.99;

   if (shortForceSense==1)
    	inst()->linkFS(sig());

   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   voltage = 5.0;
   inst()->setVForce(sig(), vRange, voltage);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
// inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);
    inst()->setExtMeasTrigger(sig(), T_Soft);





//  ***************** 2 V force/measure Range   *************************************
    vRange = 2.0;
    dispString("V-Range = 2.0V");

 //  ******************* force voltage and measue  *************
   voltage = 2.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

	for ( int i = 0; i < testNr ; i++ )
 {
 	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 2.00V;  VR=2V; IR=30mA");

 }

 //  ******************* force voltage and measue  *************
   voltage = 1.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 1.00V;  VR=2V; IR=30mA");
 }

  //  ******************* force voltage and measue  *************
   voltage = 0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 0.00V;  VR=2V; IR=30mA");
 }


    //  ******************* force voltage and measue  *************
   voltage = -1.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-1.00V;  VR=2V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -2.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-2.00V;  VR=2V; IR=30mA");
 }

   dispString("");



//  ***************** 6 V force/measure Range   *************************************
    vRange =6.0;
    dispString("V-Range = 6.0V");
 //  ******************* force voltage and measue  *************
   voltage = 6.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 6.00V;  VR=6V; IR=30mA");
 }

   voltage = 5.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 5.00V;  VR=6V; IR=30mA");
 }

  //  ******************* force voltage and measue  *************
   voltage = 2.5;
   inst()->setVForce(sig(), vRange, voltage); 
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  														"V= 2.50V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = 0.05;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=0.05V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = 0.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=0.00V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -0.05;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-0.05V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -2.5;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-2.50V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -5.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-5.00V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -6.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-6.00V;  VR=6V; IR=30mA");
 }

    dispString("");



//  ***************** 20 V force/measure Range   *************************************
    vRange = 20.0;
    dispString("V-Range = 20.0V");
 //  ******************* force voltage and measue  *************
   voltage = 20.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 20.0V;  VR=20V; IR=30mA");
 }

 //  ******************* force voltage and measue  *************
   voltage = 19.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 19.0V;  VR=20V; IR=30mA");
 }

  //  ******************* force voltage and measue  *************
   voltage = 10.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
 	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 10.0V;  VR=20V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = 0.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 0.00V;  VR=20V; IR=30mA");
 }


    //  ******************* force voltage and measue  *************
   voltage = -10.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-10.0V;  VR=20V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -19.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-19.0V;  VR=20V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -20.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-20.0V;  VR=20V; IR=30mA");
 }

   dispString("");

//  ***************** 60 V force/measure Range   *************************************
    vRange = 60.0;
    dispString("V-Range = 60.0V");
 //  ******************* force voltage and measue  *************
   voltage = 60.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 60.0V;  VR=20V; IR=30mA");
 }

 //  ******************* force voltage and measue  *************
   voltage = 55.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 55.0V;  VR=60V; IR=30mA");
 }

  //  ******************* force voltage and measue  *************
   voltage = 30.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
 	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 30.0V;  VR=60V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = 0.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 0.00V;  VR=60V; IR=30mA");
 }


    //  ******************* force voltage and measue  *************
   voltage = -30.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-30.0V;  VR=60V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -55.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-55.0V;  VR=60V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -60.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-60.0V;  VR=60V; IR=30mA");
 }

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   if (shortForceSense==1)
    	inst()->unlinkFS(sig());

   setdown();
   return result();
}




//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Voltage with onboard ADC
//
//  V-Range   2V, 6V, 20V,  60V
//  I-Range fix  30mA
//
//  measure with Periodic Measurement
//  ***************************************************************************
//  ***************************************************************************
// testStart
class VITestMeasureTestPeriod : public VIS16Test
{
   public:
      VITestMeasureTestPeriod()
        : VIS16Test(2062, "VITestMeasureTestPeriod") {};

      virtual bool test();
};


static VITestMeasureTestPeriod    testVITestMeasureTestPeriod;


bool VITestMeasureTestPeriod::test()
{
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	 nClamp = -0.020;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   //long		  sampleCount  = 1;
   long		  periodCount  = 1;
   //double	sampleFreq  = 20000;		// in kHz
//   double	maxErrorFS = 0.003;	//  = x *0.5 / 100       max FSR error for limit calculation
   double	maxErrorFS = (1.4  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation

 //   double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;  // s  for multiple
   double	linefrq = 50;
   double	waitMeasureReady = (periodCount  / linefrq +0.001);  // ms  for period
   waitMeasureReady =0;


   long		testNr	= 5;		// number of  measurements per voltage
   double measVoltage = 0.0;

   dispTestHeader(channel(), 2062, "VITestMeasureTestPeriod - Force Voltage & Measure Voltage old version");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   double vRange = 6.0;
   double voltage = 5.99;

   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   voltage = 5.0;
   inst()->setVForce(sig(), vRange, voltage);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
// inst()->setDelay(sig(), 0.0);
//   inst()->setSampleFrequency(sig(), sampleFreq);
   // inst()->setMultiple(sig(), sampleCount);
   inst()->setPeriods(sig(), 1);
    inst()->setExtMeasTrigger(sig(), T_Soft);




//  ***************** 2 V force/measure Range   *************************************
    vRange = 2.0;
    dispString("V-Range = 2.0V");

 //  ******************* force voltage and measue  *************
   voltage = 2.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 2.00V;  VR=2V; IR=30mA");
 }

 //  ******************* force voltage and measue  *************
   voltage = 1.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 1.00V;  VR=2V; IR=30mA");
 }

  //  ******************* force voltage and measue  *************
   voltage = 0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 0.00V;  VR=2V; IR=30mA");
 }


    //  ******************* force voltage and measue  *************
   voltage = -1.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-1.00V;  VR=2V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -2.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-2.00V;  VR=2V; IR=30mA");
 }

   dispString("");



//  ***************** 6 V force/measure Range   *************************************
    vRange =6.0;
    dispString("V-Range = 6.0V");
 //  ******************* force voltage and measue  *************
   voltage = 6.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 6.00V;  VR=6V; IR=30mA");
 }

   voltage = 5.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 5.00V;  VR=6V; IR=30mA");
 }

  //  ******************* force voltage and measue  *************
   voltage = 2.5;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 2.50V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = 0.05;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=0.05V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = 0.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=0.00V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -0.05;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-0.05V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -2.5;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-2.50V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -5.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-5.00V;  VR=6V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -6.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-6.00V;  VR=6V; IR=30mA");
 }

    dispString("");



//  ***************** 20 V force/measure Range   *************************************
    vRange = 20.0;
    dispString("V-Range = 20.0V");
 //  ******************* force voltage and measue  *************
   voltage = 20.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 20.0V;  VR=20V; IR=30mA");
 }

 //  ******************* force voltage and measue  *************
   voltage = 19.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 19.0V;  VR=20V; IR=30mA");
 }

  //  ******************* force voltage and measue  *************
   voltage = 10.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
 	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 10.0V;  VR=20V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = 0.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V= 0.00V;  VR=20V; IR=30mA");
 }


    //  ******************* force voltage and measue  *************
   voltage = -10.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-10.0V;  VR=20V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -19.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-19.0V;  VR=20V; IR=30mA");
 }

    //  ******************* force voltage and measue  *************
   voltage = -20.0;
   inst()->setVForce(sig(), vRange, voltage);
   waitms(20);

 	for ( int i = 0; i < testNr ; i++ )
 {
  	  measVoltage = triggerAndMeasure("", 6, sig(), 0.0, waitMeasureReady);
	  checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  															"V=-20.0V;  VR=20V; IR=30mA");
 }


   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();
   return result();
}




// ***********************************************************************************
//   run tests for all 16 channels - only Test single
//
// ***********************************************************************************

class TestsequenceAllChannelsStartup2 : public VIS16Test
{
   public:
      TestsequenceAllChannelsStartup2 ()
        : VIS16Test(2069, "Test all ForceVoltages for all Channels - serial") {};

      virtual bool test();
};

static TestsequenceAllChannelsStartup2 testTestsequenceAllChannelsStartup2;

bool TestsequenceAllChannelsStartup2::test()
{
      //int loops=1000;
      int startCh = 0;
      int stopCh = 15;
      int ch = 0;

//	for ( int i = 0; i < loops ; i++ )
	while (true)
      {
      	for ( ch = startCh; ch <= stopCh; ch++ )
	{
		cout << "Run Test MeasureTestSingle     Channel: " << ch << endl;
 		testVITestMeasureTestSingle.run(ch);

		cout << "Run Test MeasureTestMultiple  Channel: " << ch << endl;
 		testVITestMeasureTestMultiple.run(ch);

		cout << "Run Test MeasureTestPeriod     Channel: " << ch << endl;
 		testVITestMeasureTestPeriod.run(ch);




	}    // for ch

   }    // for i
   return result();
}	// TestsequenceAllChannelsStartup::test()





//  ***************************************************************************
//  check to switch source to cal-mux   - work with one channel
//  - force Voltage to calbus load and measure current
//
//  - 10MOhm,     2.90V-> 290nA			use 300nA Range
//  - 1MOhm,     290mV-> 290nA			use 300nA Range
//  - 1MOhm,    290mV -> 2.9uA  		  	 use 3uA Range
//  - 10kOhm,   2.9V -> 290uA  			use 300uA Range
//  - 100R,        2.9V -> 29mA  			use 30mA Range
// -  10R,	    1.5V -> 150mA  		  use 300mA Range
//
//  ***************************************************************************
// testStart
class calMuxTest_ForceVoltageOld : public VIS16Test
{
   public:
      calMuxTest_ForceVoltageOld()
        : VIS16Test(2070, "calMuxTest_ForceVoltageOld old") {};

      virtual bool test();
};

static calMuxTest_ForceVoltageOld testcalMuxTest_ForceVoltageOld;

bool calMuxTest_ForceVoltageOld::test()
{
   double 	iRange = 0.030;
   double 	pClamp = 0.030;
   double	 nClamp = -0.030;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		  sampleCount  = 50;
   double	sampleFreq  = 20000;
   double vRange = 6.0;
   double voltage = 5.99;

   //long		testNr	= 5;		// number of  measurements per voltage
   double measCurrent = 0.0;
   double expectResult = 0.0;
   double waitTime = 0.0;
   double waitMeasureReady = (sampleCount * (1/sampleFreq)) ;  // s

   dispTestHeader(channel(), 70, "calMuxTest_ForceVoltage      force Voltage at different CAL Loads, measure Current");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);
   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
//   inst()->setVIGates(sig(), On, On);	  open gates before measurement

   inst()->setMeasMode(sig(), Current);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);

   inst()->setMultiple(sig(), sampleCount);
//     inst()->setPeriods(sig(), 1);

    inst()->setExtMeasTrigger(sig(), T_Soft);

   inst()->setAGNDToCalBus(module(), slot(), true, true);	// connect calbus to AGND


// *********   switch channel to 10MOhm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St10M);      // select load

   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=2.90; vRange=6;  pClamp=  300E-9; nClamp=-300E-9 ; iRange=300E-9;
   expectResult=290E-9;	waitTime=100E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("2.90V at 10MOhm    IR=300nA;  VR=6V",5,
   														sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *0.95, expectResult *1.05,"2.90V at 10MOhm    IR=300nA;  VR=6V");

					// select voltage, current and ranges
   voltage=-2.90;
   expectResult=-290E-9;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("-2.90V at 10MOhm    IR=300nA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *1.05, expectResult *0.95,"-2.90V at 10MOhm    IR=300nA;  VR=6V");



// *********   switch channel to 1MOhm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St1M);      // select load

   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=290e-3; vRange=2;  pClamp=  300E-9; nClamp=-300E-9 ; iRange=300E-9;
   expectResult=300E-9;	waitTime=100E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("290mV at 1MOhm    IR=300nA;  VR=2V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *0.90, expectResult *1.10,"290mV at 1MOhm    IR=300nA;  VR=2V");

					// select voltage, current and ranges
   voltage=-290e-3;
   expectResult=-300E-9;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("-290mV at 1MOhm    IR=300nA;  VR=2V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *1.10, expectResult *0.90,"-290mV at 1MOhm    IR=300nA;  VR=2V");

// *********   switch channel to 1MOhm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St1M);      // select load

   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=2.9; vRange=6;  pClamp=  3E-6; nClamp=-3E-6 ; iRange=3E-6;
   expectResult=2.9E-6;	waitTime=100E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("2.9V at 1MOhm    IR=  3uA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
   checkAndDispResultCurr(measCurrent, expectResult *0.95, expectResult *1.05,"2.9V at 1MOhm    IR=  3uA;  VR=6V");

					// select voltage, current and ranges
   voltage=-2.9;
   expectResult=-2.9E-6;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("-2.9V at 1MOhm    IR=  3uA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
   checkAndDispResultCurr(measCurrent, expectResult *1.05, expectResult *0.95,"-2.9V at 1MOhm    IR=  3uA;  VR=6V");


// *********   switch channel to 10kOhm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St10K);      // select load

   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges  6V Range
   voltage=2.9; vRange=6;  pClamp=  300E-6; nClamp=-300E-6 ; iRange=300E-6;
   expectResult=290E-6;	waitTime=100E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("2.9V at 10kOhm    IR=300uA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *0.95, expectResult *1.05,"2.9V at 10kOhm    IR=300uA;  VR=6V");

					// select voltage, current and ranges
   voltage=-2.9;
   expectResult=-290E-6;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("-2.9V at 10kOhm    IR=300uA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *1.05, expectResult *0.95,"-2.9V at 10kOhm    IR=300uA;  VR=6V");


					// ----------20V Range,  10V, 10k, 1mA , 3mA Range
  
   voltage=10; vRange=20;  pClamp=  2E-3; nClamp=-2E-3 ; iRange=3E-3;
   expectResult=1E-3;	waitTime=10E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("10V at 10kOhm    IR=3mA;  VR=20V",5, sig(), waitTime, waitMeasureReady);
   checkAndDispResultCurr(measCurrent, expectResult *0.90, expectResult *1.10,"10V at 10kOhm    IR=3mA;  VR=20V");

					// select voltage, current and ranges
   voltage=-10;      expectResult=-1E-3;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("-10V at 10kOhm    IR=3mA;  VR=20V",5, sig(), waitTime, waitMeasureReady);
   checkAndDispResultCurr(measCurrent, expectResult *1.10, expectResult *0.90,"-10V at 10kOhm    IR=3mA;  VR=20V");

					// ----------20V Range,  20V, 10k, 2mA
   voltage=20; vRange=20;  pClamp=  20E-3; nClamp=-20E-3 ; iRange=30E-3;
   expectResult=2E-3;	waitTime=10E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("20V at 10kOhm    IR=30mA;  VR=20V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *0.90, expectResult *1.10,"20V at 10kOhm    IR=30mA;  VR=20V");

					// select voltage, current and ranges
   voltage=-20;      expectResult=-2E-3;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("-20V at 10kOhm    IR=30mA;  VR=20V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *1.10, expectResult *0.90,"-20V at 10kOhm    IR=30mA;  VR=20V");


					// ----------60V Range, 20V, 10k, 2mA
   voltage=20; vRange=60;  pClamp=  20E-3; nClamp=-20E-3 ; iRange=30E-3;
   expectResult=2E-3;	waitTime=10E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("20V at 10kOhm    IR=30mA;  VR=60V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *0.90, expectResult *1.10,"20V at 10kOhm    IR=30mA;  VR=60V");

					// select voltage, current and ranges
   voltage=-20;      expectResult=-2E-3;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("-20V at 10kOhm    IR=30mA;  VR=60V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *1.10, expectResult *0.90,"-20V at 10kOhm    IR=30mA;  VR=60V");


// *********   switch channel to 1kOhm load   ********************

   inst()->setCalibrationLoads(module(), slot(), St1K);      // select load

   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=2.8; vRange=6;  pClamp=  3E-3; nClamp=-3E-3 ; iRange=3E-3;
   expectResult=2.8E-3;	waitTime=10E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("2.8V at 1kOhm    IR= 3mA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *0.95, expectResult *1.05,"2.8 at 1kOhm    IR= 3mA;  VR=6V");

 					// select voltage, current and ranges
   voltage=-2.8;
   expectResult=-2.8E-3;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("-2.8V at 1kOhm    IR= 3mA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
   checkAndDispResultCurr(measCurrent, expectResult *1.05, expectResult *0.95,"-2.8 at 1kOhm    IR= 3mA;  VR=6V");

// *********   switch channel to 100Ohm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St100R);      // select load

   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=2.8; vRange=6;  pClamp=  30E-3; nClamp=-30E-3 ; iRange=30E-3;
   expectResult=28E-3;	waitTime=100E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("2.8V at 100Ohm    IR= 30mA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *0.95, expectResult *1.05,"2.9 at 100Ohm    IR= 30mA;  VR=6V");

 					// select voltage, current and ranges
   voltage=-2.8;
   expectResult=-28E-3;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("-2.9V at 100Ohm    IR= 30mA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResultCurr(measCurrent, expectResult *1.05, expectResult *0.95,"-2.9V at 100Ohm    IR= 30mA;  VR=6V");



// *********   switch channel to 10Ohm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St10R);      // select load
   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=1.5; vRange=6;  pClamp=  300E-3; nClamp=-300E-3 ; iRange=300E-3;
   expectResult=150E-3;	waitTime=10E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("1.5V at 10Ohm    IR=300mA;  VR=6V",4, sig(), waitTime, waitMeasureReady);
   checkAndDispResultCurr(measCurrent, expectResult *0.95, expectResult *1.05,"1.5V at 10Ohm    IR=300mA;  VR=6V");

					// select voltage, current and ranges
   voltage=-1.5;
   expectResult=-150E-3;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measCurrent = VIonMeasureAndOff("-1.5V at 10Ohm    IR=300mA;  VR=6V",1, sig(), waitTime, waitMeasureReady);
   checkAndDispResultCurr(measCurrent, expectResult *1.05, expectResult *0.95,"-1.5V at 10Ohm    IR=300mA;  VR=6V");


// *******   open channel to calbus and cal Load   ******************
   inst()->setCalibrationLoads(module(), slot(), StLoadNone);
   inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
   inst()->setAGNDToCalBus(module(), slot(), false, false);		// open AGND from Calbus

   gateOffVMode(sig());
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();

   return result();
}




//  ***************************************************************************
//  check to switch source to cal-mux   - work with one channel
//  - force current to calbus load and measure voltage
//
//  - 1MOhm,   290nA  -> 290mV			use 300nA Range
//  - 1MOhm,   2.9uA  -> 2.9V		  	 use 3uA Range
//  - 10kOhm,  290uA  -> 2.9V			use 300uA Range
//  - 100R,       29mA   -> 2.9V			use 30mA Range
// -  10R,	   290/280mA  -> 2.9/2.8V		  use 300mA Range
//
//  ***************************************************************************
// testStart
class calMuxTest_ForceCurrentOld : public VIS16Test
{
   public:
      calMuxTest_ForceCurrentOld()
        : VIS16Test(2080, "calMuxTest_ForceCurrentOld") {};

      virtual bool test();
};

static calMuxTest_ForceCurrentOld testcalMuxTest_ForceCurrentOld;

bool calMuxTest_ForceCurrentOld::test()
{
   double 	iRange = 0.030;
   double 	pClamp = 0.030;
   double	 nClamp = -0.030;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		  sampleCount  = 50;
   double	sampleFreq  = 20000;
   double vRange = 6.0;
   double voltage = 5.99;

   //long		testNr	= 5;		// number of  measurements per voltage
   double measVoltage = 0.0;
   double expectResult = 0.0;
   double waitTime = 0.0;
   double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;  // s

   dispTestHeader(channel(), 80, "calMuxTest_ForceCurrent      force Current at different CAL Loads, measure Voltage");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);
   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
//   inst()->setVIGates(sig(), On, On);	  open gates before measurement

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);

   inst()->setMultiple(sig(), sampleCount);
//     inst()->setPeriods(sig(), 1);

    inst()->setExtMeasTrigger(sig(), T_Soft);

   inst()->setAGNDToCalBus(module(), slot(), true, true);		// connect calbus to AGND

// *********   switch channel to 10MOhm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St10M);      // select load

   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=5; vRange=6;  pClamp=  290E-9; nClamp=-290E-9 ; iRange=300E-9;
   expectResult=2.9;	waitTime=100E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("290nA at 10MOhm    IR=300nA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResult(measVoltage, expectResult *0.95, expectResult *1.05,"290nA at 10MOhm    IR=300nA;  VR=6V");

					// select voltage, current and ranges
   voltage=-5;
   expectResult=-2.9;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("-290nA at 1MOhm    IR=300nA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResult(measVoltage, expectResult *1.05, expectResult *0.95,"-290nA at 1MOhm    IR=300nA;  VR=6V");


// *********   switch channel to 1MOhm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St1M);      // select load

   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=2; vRange=2;  pClamp=  290E-9; nClamp=-290E-9 ; iRange=300E-9;
   expectResult=0.29;	waitTime=100E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("290nA at 1MOhm    IR=300nA;  VR=2V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResult(measVoltage, expectResult *0.90, expectResult *1.10,"290nA at 1MOhm    IR=300nA;  VR=2V");

					// select voltage, current and ranges
   voltage=-2;
   expectResult=-0.29;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("-290nA at 1MOhm    IR=300nA;  VR=2V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResult(measVoltage, expectResult *1.10, expectResult *0.90,"-290nA at 1MOhm    IR=300nA;  VR=2V");



// *********   switch channel to 1MOhm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St1M);      // select load

   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=5; vRange=6;  pClamp=  2.9E-6; nClamp=-2.9E-6 ; iRange=3E-6;
   expectResult=2.9;	waitTime=100E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("2.9uA at 1MOhm    IR=  3uA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
   checkAndDispResult(measVoltage, expectResult *0.95, expectResult *1.05,"2.9uA at 1MOhm    IR=  3uA;  VR=6V");

					// select voltage, current and ranges
   voltage=-5;
   expectResult=-2.9;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("-2.9uA at 1MOhm    IR=  3uA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
   checkAndDispResult(measVoltage, expectResult *1.05, expectResult *0.95,"-2.9uA at 1MOhm    IR=  3uA;  VR=6V");



// *********   switch channel to 10kOhm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St10K);      // select load
   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=5; vRange=6;  pClamp=  290E-6; nClamp=-290E-6 ; iRange=300E-6;
   expectResult=2.9;	waitTime=100E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("290uA at 10kOhm    IR=300uA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResult(measVoltage, expectResult *0.95, expectResult *1.05,"290uA at 10kOhm    IR=300uA;  VR=6V");

					// select voltage, current and ranges
   voltage=-5;
   expectResult=-2.9;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("-290uA at 10kOhm    IR=300uA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResult(measVoltage, expectResult *1.05, expectResult *0.95,"-290uA at 10kOhm    IR=300uA;  VR=6V");



// *********   switch channel to 1kOhm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St1K);      // select load
   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=5; vRange=6;  pClamp=  2.8E-3; nClamp=-2.8E-3 ; iRange=3E-3;
   expectResult=2.8;	waitTime=10E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("2.8mA at 1kOhm    IR= 3mA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResult(measVoltage, expectResult *0.95, expectResult *1.05,"2.8mA at 1kOhm    IR= 3mA;  VR=6V");

 					// select voltage, current and ranges
   voltage=-5;
   expectResult=-2.8;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("-2.8mA at 1kOhm    IR= 3mA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResult(measVoltage, expectResult *1.05, expectResult *0.95,"-2.8mA at 1kOhm    IR= 3mA;  VR=6V");

// *********   switch channel to 100Ohm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St100R);      // select load
   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=5; vRange=6;  pClamp=  29E-3; nClamp=-29E-3 ; iRange=30E-3;
   expectResult=2.9;	waitTime=100E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("29mA at 100Ohm    IR= 30mA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResult(measVoltage, expectResult *0.95, expectResult *1.05,"29mA at 100Ohm    IR= 30mA;  VR=6V");

 					// select voltage, current and ranges
   voltage=-5;
   expectResult=-2.9;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("29mA at 100Ohm    IR= 30mA;  VR=6V",5, sig(), waitTime, waitMeasureReady);
    checkAndDispResult(measVoltage, expectResult *1.05, expectResult *0.95,"-29mA at 100Ohm    IR= 30mA;  VR=6V");



// *********   switch channel to 10Ohm load   ********************
   inst()->setCalibrationLoads(module(), slot(), St10R);      // select load
   			// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

					// select voltage, current and ranges
   voltage=5; vRange=6;  pClamp=  290E-3; nClamp=-280E-3 ; iRange=300E-3;
   expectResult=2.8;	waitTime=10E-3;
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("290mA at 10Ohm    IR=300mA;  VR=6V",1, sig(), waitTime, waitMeasureReady);
   checkAndDispResult(measVoltage, expectResult *0.95, expectResult *1.05,"290mA at 10Ohm    IR=300mA;  VR=6V");

					// select voltage, current and ranges
   voltage=-5;
   expectResult=-2.9;
   inst()->setVForce(sig(), vRange, voltage);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("-280mA at 10Ohm    IR=300mA;  VR=6V",4, sig(), waitTime, waitMeasureReady);
   checkAndDispResult(measVoltage, expectResult *1.05, expectResult *0.95,"-280mA at 10Ohm    IR=300mA;  VR=6V");


// *******   open channel to calbus and cal Load   ******************
   inst()->setCalibrationLoads(module(), slot(), StLoadNone);
   inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
   inst()->setAGNDToCalBus(module(), slot(), false, false);		// open AGND from Calbus

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();

   return result();
}





//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Voltage with onboard ADC in pulsed mode
//
//  V-Range  6V
//  I-Range fix  30mA
//
//  measure with pulsed Measurement
//  ***************************************************************************
//  ***************************************************************************
// testStart
class VITestMeasureTestPulsed : public VIS16Test
{
   public:
      VITestMeasureTestPulsed()
        : VIS16Test(2090, "VITestMeasureTestPulsed old") {};

      virtual bool test();
};


static VITestMeasureTestPulsed testVITestMeasureTestPulsed;


bool VITestMeasureTestPulsed::test()
{
   double 	iRange = 0.030;
   double 	pClamp = 0.0250;
   double	 nClamp = -0.020;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		  sampleCount  = 1;
   double	sampleFreq  = 20000;		// in kHz
   //double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation

    double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;   // s
    double expectResult = 0.0;
    double vgtDelay = 0;
    double vgtPulse = 0;
    double igtDelay = 0;
    double igtPulse = 0;
    double measDelay =0;

   long		testNr	= 5;		// number of  measurements per voltage
   double measVoltage = 0.0;

   dispTestHeader(channel(), 2090, "VITestMeasureTestPulsed - Force Voltage & Measure Voltage");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   double vRange = 6.0;
   double voltage = 0;
   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   //  inst()->setVIGates(sig(), On, On);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);

   inst()->linkFS(sig());			// short internal force & sense
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), VeryFast);
									// set all to pulsed and delayed mode
   inst()->setVIGates(sig(), Timer, Timer);
   inst()->setExtMeasTrigger(sig(), T_Soft);

// ******************** Prepare Single Test  **************

					// select voltage, current and ranges
    //   t0_____|_________________________
    //   vgt   _______|-------------|___          identical output pulse
    //   igt   _____|-------------------|______
    //   meas1   ___|_____________________________   measure before pulse
    //   meas2   ________|____________________   measure mid of pulse
    //   meas3   ________________|_________   measure after pulse


    voltage=5; vRange=6;  pClamp=  25E-3; nClamp=-25E-3 ; iRange=30E-3;
    expectResult=(5);	      measDelay = 2e-3;
    vgtDelay = 1e-3;  vgtPulse = 2e-3;
    igtDelay = 0.5e-3;  igtPulse = 3e-3;
    waitMeasureReady = 10e-3+measDelay + (sampleCount * (1/sampleFreq)) ;   // s

    inst()->setIClamp(sig(), iRange, pClamp, nClamp);
    inst()->setVForce(sig(), vRange, voltage);
    inst()->setDelay(sig(), measDelay);
    inst()->setVGateTimer(sig(), vgtDelay, vgtPulse,T_Sof);
    inst()->setIGateTimer(sig(), igtDelay, igtPulse,T_Soft);


			// open source and measure voltage
  for ( int i = 0; i < testNr ; i++ )   {

        expectResult=(0);	      measDelay = 0.7e-3;	// before pulse
	inst()->setDelay(sig(), measDelay);
    	measVoltage = triggerAndMeasure("Voltagepulse - Measure Voltage with ADC before Pulse", 5, sig(), 0.0, waitMeasureReady);
     	checkAndDispResult(measVoltage, -0.025, 0.025,"pulsed    IR= 30mA;  VR=6V");
	waitms(25);

        expectResult=(5);	      measDelay = 1.5e-3;	// mid of pulse
	inst()->setDelay(sig(), measDelay);
    	measVoltage = triggerAndMeasure("Voltagepulse - Measure Voltage with ADC during Pulse", 5, sig(), 0.0, waitMeasureReady);
     	checkAndDispResult(measVoltage, expectResult *0.95, expectResult *1.05,"pulsed    IR= 30mA;  VR=6V");
	waitms(25);

        expectResult=(0);	      measDelay = 3.4e-3;	// after pulse
	inst()->setDelay(sig(), measDelay);
    	measVoltage = triggerAndMeasure("Voltagepulse - Measure Voltage with ADC after Pulse", 5, sig(), 0.0, waitMeasureReady);
     	checkAndDispResult(measVoltage, -0.05, 0.100,"pulsed    IR= 30mA;  VR=6V");
	waitms(25);

	if ((BREAK==1) or (BREAK==2) or (BREAK==3))	{			// sample whole pulse and read sample RAM

   		inst()->setMultiple(sig(), 80);		// 4ms at 20kHz
		inst()->setDelay(sig(), 0.0);
    		measVoltage = triggerAndMeasure("", 6, sig(), 0.0, 4e-3);
     		checkAndDispResult(measVoltage, 2.4, 2.8,"pulsed    IR= 30mA;  VR=6V");
		inst()->setMultiple(sig(), sampleCount);
		waitms(2);
	}

   }


   inst()->setDelay(sig(), 0.0);
   inst()->setExtMeasTrigger(sig(), T_Soft);
   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());			// short internal force & sense

   setdown();
   return result();
}





//  ***************************************************************************
//  ***************************************************************************
//  Check slewrate/settlingtime with onboard ADC
//   Force Voltage and Measure Voltage with onboard ADC in pulsed mode
//
//  
//  I-Range fix  30mA
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class TestMeasureSlewRate : public VIS16Test
{
   public:
      TestMeasureSlewRate()
        : VIS16Test(2100, "TestMeasureSlewRate_Single") {};

      virtual bool test();
};


static TestMeasureSlewRate testTestMeasureSlewRate;


bool TestMeasureSlewRate::test()
{
   //static const double ranges[] = {2.0, 6.0, 20.0, 60.0};		// voltage ranges
   //static const double voltages[] = {2.0, 6.0, 20.0, 60.0};		// voltage per range

   struct  speed_t   { double			vRange;
   				double			  frq;
   				CSCVIS16Timing  slewRate;
   				CSCVIS16Timing  settlingTime;
				double			  pulseTime;
				double			limitTr;
				double			limitTf;
				double			limitRange;		// in %
				char*			   helptext;
				};
				     
				     		// VRange,  Frq,	slewRate,  settlingTime,  pulseTime,  limit tr, dummy , limitrange
      const  speed_t   speed[]  =   {  
    							{2.0, 	250e3,	Fast,  	VeryFast,	1e-3,	1.99,	0.0,	6.0,	"VR=2V,   SR=Fast  ST=VeryFast"},
 							{2.0,	250e3,	Fast,  	 Fast,		1e-3,	1.98,	0.0,	6.0,	"VR=2V,   SR=Fast  ST=Fast"},
							{2.0, 	250e3,	Fast,  	 Slow,		1e-3,	1.95,	0.0,	6.0,	"VR=2V,   SR=Fast  ST=Slow"},
    							{2.0,	250e3,	Fast,  	 VerySlow,	1.5e-3,	1.39,	0.0,	6.0,	"VR=2V,   SR=Fast  ST=VerySlow"},
        						{2.0,	250e3,	Slow,  	 VeryFast,	1e-3,	1.89,	0.0,	6.0,	"VR=2V,   SR=Slow  ST=VeryFast"},
 							{2.0,	250e3,	Slow,  	 Fast,		1e-3,	1.76,	0.0,	6.0,	"VR=2V,   SR=Slow  ST=Fast"},
							{2.0,	250e3,	Slow,  	 Slow,		1e-3,	1.46,	0.0,	6.0,	"VR=2V,   SR=Slow  ST=Slow"},
    							{2.0,	250e3,	Slow,  	 VerySlow,	2e-3,	0.61,	0.0,	6.0,	"VR=2V,   SR=Slow  ST=VerySlow"},
 
     							{6.0, 	250e3,	Fast,  	VeryFast,	1e-3,	5.75,	0.0,	4.0,	"VR=6V,   SR=Fast  ST=VeryFast"},
 							{6.0,	250e3,	Fast,  	 Fast,		1e-3,	5.32,	0.0,	4.0,	"VR=6V,   SR=Fast  ST=Fast"},
							{6.0, 	250e3,	Fast,  	 Slow,		1.5e-3,	4.72,	0.0,	4.0,	"VR=6V,   SR=Fast  ST=Slow"},
    							{6.0,	250e3,	Fast,  	 VerySlow,	3e-3,	2.24,	0.0,	4.0,	"VR=6V,   SR=Fast  ST=VerySlow"},
        						{6.0,	250e3,	Slow,  	 VeryFast,	1e-3,	4.76,	0.0,	4.0,	"VR=6V,   SR=Slow  ST=VeryFast"},
 							{6.0,	250e3,	Slow,  	 Fast,		1.5e-3,	3.36,	0.0,	4.0,	"VR=6V,   SR=Slow  ST=Fast"},
							{6.0,	250e3,	Slow,  	 Slow,		2e-3,	2.42,	0.0,	4.0,	"VR=6V,   SR=Slow  ST=Slow"},
    							{6.0,	250e3,	Slow,  	 VerySlow,	5e-3,	0.77,	0.0,	4.0,	"VR=6V,   SR=Slow  ST=VerySlow"},

							{20.0, 	250e3,	Fast,  	VeryFast,	2e-3,	19.27,	0.0,	4.0,	"VR=20V,   SR=Fast  ST=VeryFast"},
 							{20.0,	250e3,	Fast,  	 Fast,		2e-3,	14.36,	0.0,	4.0,	"VR=20V,   SR=Fast  ST=Fast"},
							{20.0, 	250e3,	Fast,  	 Slow,		3e-3,	10.15,	0.0,	4.0,	"VR=20V,   SR=Fast  ST=Slow"},
    							{20.0,	250e3,	Fast,  	 VerySlow,	10e-3,	2.95,	0.0,	4.0,	"VR=20V,   SR=Fast  ST=VerySlow"},
        						{20.0,	250e3,	Slow,  	 VeryFast,	2e-3,	16.49,	0.0,	4.0,	"VR=20V,   SR=Slow  ST=VeryFast"},
 							{20.0,	250e3,	Slow,  	 Fast,		2e-3,	6.72,	0.0,	4.0,	"VR=20V,   SR=Slow  ST=Fast"},
							{20.0,	250e3,	Slow,  	 Slow,		3e-3,	3.82,	0.0,	4.0,	"VR=20V,   SR=Slow  ST=Slow"},
    							{20.0,	250e3,	Slow,  	 VerySlow,	10e-3,	0.90,	0.0,	4.0,	"VR=20V,   SR=Slow  ST=VerySlow"},
 							
     							{60.0, 	250e3,	Fast,  	VeryFast,	2e-3,	56.20,	0.0,	4.0,	"VR=60V,   SR=Fast  ST=VeryFast"},
 							{60.0,	250e3,	Fast,  	 Fast,		3e-3,	25.33,	0.0,	4.0,	"VR=60V,   SR=Fast  ST=Fast"},
							{60.0, 	250e3,	Fast,  	 Slow,		5e-3,	14.32,	0.0,	4.0,	"VR=60V,   SR=Fast  ST=Slow"},
    							{60.0,	250e3,	Fast,  	 VerySlow,	20e-3,	3.24,	0.0,	4.0,	"VR=60V,   SR=Fast  ST=VerySlow"},
        						{60.0,	250e3,	Slow,  	 VeryFast,	2e-3,	42.41,	0.0,	4.0,	"VR=60V,   SR=Slow  ST=VeryFast"},
 							{60.0,	250e3,	Slow,  	 Fast,		4e-3,	8.86,	0.0,	4.0,	"VR=60V,   SR=Slow  ST=Fast"},
							{60.0,	250e3,	Slow,  	 Slow,		10e-3,	4.45,	0.0,	4.0,	"VR=60V,   SR=Slow  ST=Slow"},
    							{60.0,	250e3,	Slow,  	 VerySlow,	30e-3,	0.95,	0.0,	4.0,	"VR=60V,   SR=Slow  ST=VerySlow"},   
         					};


      const speed_t   speed_V01[]  =   {
    							{2.0, 	250e3,	Fast,  	VeryFast,	0.5e-3,	1.98,	0.0,	6.0,	"VR=2V,   SR=Fast  ST=VeryFast"},
 							{2.0,	250e3,	Fast,  	 Fast,		0.5e-3,	1.96,	0.0,	6.0,	"VR=2V,   SR=Fast  ST=Fast"},
							{2.0, 	250e3,	Fast,  	 Slow,		1e-3,	1.91,	0.0,	6.0,	"VR=2V,   SR=Fast  ST=Slow"},
    							{2.0,	250e3,	Fast,  	 VerySlow,	1.5e-3,	1.40,	0.0,	6.0,	"VR=2V,   SR=Fast  ST=VerySlow"},
        						{2.0,	250e3,	Slow,  	 VeryFast,	0.5e-3,	1.91,	0.0,	6.0,	"VR=2V,   SR=Slow  ST=VeryFast"},
 							{2.0,	250e3,	Slow,  	 Fast,		0.5e-3,	1.80,	0.0,	6.0,	"VR=2V,   SR=Slow  ST=Fast"},
							{2.0,	250e3,	Slow,  	 Slow,		1e-3,	1.57,	0.0,	6.0,	"VR=2V,   SR=Slow  ST=Slow"},
    							{2.0,	250e3,	Slow,  	 VerySlow,	2e-3,	0.65,	0.0,	6.0,	"VR=2V,   SR=Slow  ST=VerySlow"},

     							{6.0, 	250e3,	Fast,  	VeryFast,	0.5e-3,	5.98,	0.0,	6.0,	"VR=6V,   SR=Fast  ST=VeryFast"},
 							{6.0,	250e3,	Fast,  	 Fast,		0.5e-3,	5.74,	0.0,	6.0,	"VR=6V,   SR=Fast  ST=Fast"},
							{6.0, 	250e3,	Fast,  	 Slow,		1e-3,	5.17,	0.0,	6.0,	"VR=6V,   SR=Fast  ST=Slow"},
    							{6.0,	250e3,	Fast,  	 VerySlow,	3e-3,	2.38,	0.0,	6.0,	"VR=6V,   SR=Fast  ST=VerySlow"},
        						{6.0,	250e3,	Slow,  	 VeryFast,	0.5e-3,	5.91,	0.0,	6.0,	"VR=6V,   SR=Slow  ST=VeryFast"},
 							{6.0,	250e3,	Slow,  	 Fast,		1.5e-3,	4.78,	0.0,	6.0,	"VR=6V,   SR=Slow  ST=Fast"},
							{6.0,	250e3,	Slow,  	 Slow,		2e-3,	3.16,	0.0,	6.0,	"VR=6V,   SR=Slow  ST=Slow"},
    							{6.0,	250e3,	Slow,  	 VerySlow,	5e-3,	0.85,	0.0,	6.0,	"VR=6V,   SR=Slow  ST=VerySlow"},
							
     							{20.0, 	250e3,	Fast,  	VeryFast,	0.5e-3,	19.97,	0.0,	6.0,	"VR=20V,   SR=Fast  ST=VeryFast"},
 							{20.0,	250e3,	Fast,  	 Fast,		1e-3,	16.18,	0.0,	6.0,	"VR=20V,   SR=Fast  ST=Fast"},
							{20.0, 	250e3,	Fast,  	 Slow,		2e-3,	11.18,	0.0,	6.0,	"VR=20V,   SR=Fast  ST=Slow"},
    							{20.0,	250e3,	Fast,  	 VerySlow,	10e-3,	3.04,	0.0,	6.0,	"VR=20V,   SR=Fast  ST=VerySlow"},
        						{20.0,	250e3,	Slow,  	 VeryFast,	0.5e-3,	19.95,	0.0,	6.0,	"VR=20V,   SR=Slow  ST=VeryFast"},
 							{20.0,	250e3,	Slow,  	 Fast,		1e-3,	8.73,	0.0,	6.0,	"VR=20V,   SR=Slow  ST=Fast"},
							{20.0,	250e3,	Slow,  	 Slow,		3e-3,	4.39,	0.0,	6.0,	"VR=20V,   SR=Slow  ST=Slow"},
    							{20.0,	250e3,	Slow,  	 VerySlow,	15e-3,	0.90,	0.0,	6.0,	"VR=20V,   SR=Slow  ST=VerySlow"},

     							{60.0, 	250e3,	Fast,  	VeryFast,	0.5e-3,	56.1,	0.0,	6.0,	"VR=60V,   SR=Fast  ST=VeryFast"},
 							{60.0,	250e3,	Fast,  	 Fast,		3e-3,	25.3 ,	0.0,	6.0,	"VR=60V,   SR=Fast  ST=Fast"},
							{60.0, 	250e3,	Fast,  	 Slow,		5e-3,	14.2,	0.0,	6.0,	"VR=60V,   SR=Fast  ST=Slow"},
    							{60.0,	250e3,	Fast,  	 VerySlow,	30e-3,	3.1,	0.0,	6.0,	"VR=60V,   SR=Fast  ST=VerySlow"},
        						{60.0,	250e3,	Slow,  	 VeryFast,	1.5e-3,	42.3 ,	0.0,	6.0,	"VR=60V,   SR=Slow  ST=VeryFast"},
 							{60.0,	250e3,	Slow,  	 Fast,		4e-3,	8.76 ,	0.0,	6.0,	"VR=60V,   SR=Slow  ST=Fast"},
							{60.0,	250e3,	Slow,  	 Slow,		10e-3,	4.3 ,	0.0,	6.0,	"VR=60V,   SR=Slow  ST=Slow"},
    							{60.0,	250e3,	Slow,  	 VerySlow,	40e-3,	0.8 ,	0.0,	6.0,	"VR=60V,   SR=Slow  ST=VerySlow"},
         					};

double vgtDelay = 0;
double vgtPulse = 0;
double igtDelay = 0;
double igtPulse = 0;

double 	iRange = 0.030;
int	maxLoops = 5;	// nr of measurements per setup  - normal 1
double	vRange =0;
double 	pClamp = 0.0250;
double	nClamp = -0.020;
double	measFilter	= 0.0;		//   open filter
long	sampleCount  	= 2;
double	sampleFreq  	= 250000;	// in Hz
double	maxErrorFS 	= 0;
int	spd =0;
int 	loops = 0;

double	waitMeasureReady = 0;   // s
double 	measVoltage = 0.0;

char	breakMsg[255];
char*	breakMsg1 = "Voltagepulse: ";


   dispTestHeader(channel(), 2100, "Measure Slewrates  old version");

   inst()->linkFS(sig());			// short internal force & sense
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), 2, 0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);

									// set all to pulsed and delayed mode

					// select voltage, current and ranges
    //   t0_______|_________________________
    //   vgt   _______|-------------|___          identical output pulse
    //   igt   _____|----------------------|______
    //   meas1  __|_____________________________   start measurement for whole pulse


   inst()->setVIGates(sig(), Timer, Timer);
   inst()->setExtMeasTrigger(sig(), T_Soft);

// ******************** Prepare Single Test  **************

   vgtDelay = 0.5e-3;
   igtDelay = 0;
   inst()->setDelay(sig(), 0.75e-3);

       for ( spd = 0; spd < 32; spd++ )				  // test for all slewrates & settlingtimes
          {
	   vRange = speed_V01[spd].vRange;

	   vgtPulse = speed_V01[spd].pulseTime;
	   igtPulse = igtDelay + vgtPulse +  vgtPulse;
	   waitMeasureReady = igtPulse;   // s

	   strcpy(breakMsg,breakMsg1);
	   strcat(breakMsg,speed_V01[spd].helptext);

		 maxErrorFS = (speed_V01[spd].vRange  *speed_V01[spd].limitRange/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation

	   inst()->setVForce(sig(), vRange, vRange);

	   inst()->setVGateTimer(sig(), vgtDelay, vgtPulse,T_Soft);
	   inst()->setIGateTimer(sig(), igtDelay, igtPulse,T_Soft);
	  
           inst()->setSlewRate(sig(), speed_V01[spd].slewRate);
   	   inst()->setSettlingTime(sig(), speed_V01[spd].settlingTime);

           for   ( loops = 0; loops < maxLoops; loops++ )
	   {
//		   measVoltage = triggerAndMeasure("Voltagepulse -  SL=   ST=  ", 5, sig(), 0.0, waitMeasureReady);
		   measVoltage = triggerAndMeasure(breakMsg, 5, sig(), 0.0, waitMeasureReady);

			 checkAndDispResult(measVoltage, speed_V01[spd].limitTr-maxErrorFS , speed_V01[spd].limitTr+maxErrorFS ,  speed[spd].helptext);

//		   waitms(100);
	   }   // for loops
	   waitms(50);
           }   // for spd

    inst()->setDelay(sig(), 0.0);
   inst()->setExtMeasTrigger(sig(), T_Soft);
   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());			// short internal force & sense

   setdown();
   return result();
}




//  ***************************************************************************
//  ***************************************************************************
//  check DiffAmp
//
//  external:    no external Load allowed
//  check Ranges                                        offset   20mV,   200mV,   2V,    10V
//  force Channel  0 (14) with Voltage        0mV,   10mV    150mV,   1,5V,   9V
// force Channel 1 (15) with Voltage           short,   0mV,   100mV    1V,     8V
//  measure over Channel ADC  0 (14)
//
//  both source are setup parallel
//  for offset test source+1 OGTH is open and channel+1 output is connected via calbus to channel+0
//
//   this means, this test work only with channelparamter  24  Channel 0 and 1
//                                 							25  Channel  2 and 3
//                                 							26  Channel  4 and 5
//                                 							27  Channel  6 and 7
//                                 							28  Channel  8 and 9
//                                 							29  Channel 10 and 11
//                                 							30  Channel 12 and 13
//                                 							31  Channel 14 and 15
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class diffAmpTestOld : public VIS16Test
{
   public:
      diffAmpTestOld()
        : VIS16Test(2110, "diffAmpTestOld old") {};

      virtual bool test();
};

static diffAmpTestOld testdiffAmpTestOld;

bool diffAmpTestOld::test()
{

   double 	iRange = 0.030;
   double 	pClamp = 0.0050;
   double	nClamp = -0.0050;
   double	measFilter= 21000;		// -1.0,   0.0,  5000,  21000
   long		sampleCount  = 10;
   double	sampleFreq  = 20000;
   double vRange = 2.0;
   double voltage =  0.0;
   double voltage1 = 0.0;
   double waitTime = 0.0;
   long		  channelDiff=0;
   double 	diffRange=0;
   double	expectResult=0.0;
    double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;  // s

   //long		testNr	= 5;		// number of  measurements per voltage
   double measVoltage = 0.0;
//   double	maxErrorFS = 0.01;	//  = x *0.5 / 100       max FSR error for limit calculation
   double	maxErrorFS = (0.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation
   double	maxErrorOff = 0.015;	//  max Offset error for limit calculation

   dispTestHeader(channel(), 110, "diffAmpTest between 2 Channels");

   setup();
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

// select single channel for measurement
  channelDiff = ((channel()-24)*2);

//  if (channel()==31)
//        channelDiff=14;


   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setIClamp(sig(channelDiff+1), 300e-9, 10e-9, -10e-9);	// new

   inst()->setVForce(sig(), vRange, voltage);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
//   inst()->setVIGates(sig(), On, On);


   inst()->setMeasMode(sig(), DiffVM);

   inst()->setMeasFilter(sig(), measFilter);

  // inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);

   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);

     inst()->setExtMeasTrigger(sig(), T_Soft);

    inst()->linkFS(sig());			// short internal force & sense


//  ***********************     begin of offset tests, open OGTH of channel+1
//						close channel+ sense short lines

    inst()->unlinkFS(sig(channelDiff)+1);				// open second force/sense connection
    											// to ensure regulation
											// short senselines to have same inputvoltage
    inst()->setChannelToCalBus(module(), slot(), channelDiff, Off, On, Off, On, true);  	// close high&low sense to calbus
    inst()->setChannelToCalBus(module(), slot(), channelDiff+1, Off, On, Off,On, false);    // close high&low sense to calbus
    waitms(1);

//  ***********************      test all offset of the ranges

//  ********************** 20mV Range - offset
   voltage = 0;    voltage1=0;     vRange=2;
   diffRange = 20E-3;    waitTime=10e-3;

   expectResult=0;	waitTime=100E-3;
   inst()->setVForce(sig(), vRange, voltage);
   setPowerAmpVolt(channelDiff+1);   // set supply to 72V because of force wrong sensing

   inst()->setDiffVMRange(sig(), diffRange);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("Offset   VdiffR=20mV;  IR=30mA",5, sig(), waitTime, waitMeasureReady);

   checkAndDispResult(measVoltage, voltage - (diffRange*maxErrorFS+maxErrorOff), voltage + (diffRange*maxErrorFS+maxErrorOff),
	  															"Offset   VdiffR=20mV;  IR=30mA");

 //  ********************** 200mV Range - offset
   voltage = 0;    voltage1=0;     vRange=2;
   diffRange = 200E-3;    waitTime=10e-3;

   expectResult=0;	waitTime=100E-3;
   inst()->setVForce(sig(), vRange, voltage);
   setPowerAmpVolt(channelDiff+1);   // set supply to 72V because of force wrong sensing

   inst()->setDiffVMRange(sig(), diffRange);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("Offset   VdiffR=200mV;  IR=30mA",5, sig(), waitTime, waitMeasureReady);

   checkAndDispResult(measVoltage, voltage - (diffRange*maxErrorFS+maxErrorOff), voltage + (diffRange*maxErrorFS+maxErrorOff),
	  															"Offset   VdiffR=200mV;  IR=30mA");

 //  ********************** 2V Range - offset
   voltage = 0;    voltage1=0;     vRange=2;
   diffRange = 2.0;    waitTime=10e-3;

   expectResult=0;	waitTime=100E-3;
   inst()->setVForce(sig(), vRange, voltage);
   setPowerAmpVolt(channelDiff+1);   // set supply to 72V because of force wrong sensing

   inst()->setDiffVMRange(sig(), diffRange);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("Offset   VdiffR=2V;  IR=30mA",5, sig(), waitTime, waitMeasureReady);

   checkAndDispResult(measVoltage, voltage - (diffRange*maxErrorFS+maxErrorOff), voltage + (diffRange*maxErrorFS+maxErrorOff),
	  															"Offset   VdiffR=2V;  IR=30mA");

 //  ********************** 10V Range - offset
   voltage = 0;    voltage1=0;     vRange=2;
   diffRange = 10.0;    waitTime=10e-3;

   expectResult=0;	waitTime=100E-3;
   inst()->setVForce(sig(), vRange, voltage);
   setPowerAmpVolt(channelDiff+1);   // set supply to 72V because of force wrong sensing

   inst()->setDiffVMRange(sig(), diffRange);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("Offset   VdiffR=10V;  IR=30mA",5, sig(), waitTime, waitMeasureReady);

   checkAndDispResult(measVoltage, voltage - (diffRange*maxErrorFS+maxErrorOff), voltage + (diffRange*maxErrorFS+maxErrorOff),
	  															"Offset   VdiffR=10V;  IR=30mA");


 //  ***********************     end of offset tests, open OGTH of channel+1
//						open  channel+ sense short lines
   inst()->setChannelToCalBus(module(), slot(), channelDiff, Off, Off, Off, Off, true);
   waitms(1);

   inst()->linkFS(sig());
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   waitms(10);    // for test


 //  ***********************      test function of the ranges

//  ********************** 20mV Range - offset
   voltage = 0;    voltage1=10e-3;     vRange=2;
   diffRange = 20E-3;    waitTime=10e-3;
   expectResult=  voltage-voltage1;

   inst()->setVForce(sig(channelDiff), vRange, voltage);
   inst()->setVForce(sig(channelDiff+1), vRange, voltage1);
   inst()->setDiffVMRange(sig(), diffRange);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("DiffVm   VdiffR=20mV;  Vdiff=10mV; IR=30mA",5, sig(), waitTime, waitMeasureReady);

   checkAndDispResult(measVoltage, expectResult - (diffRange*maxErrorFS+maxErrorOff), expectResult + (diffRange*maxErrorFS+maxErrorOff),
	  															"DiffVm   VdiffR=20mV;  Vdiff=10mV; IR=30mA");

 //  ********************** 200mV Range - offset
   voltage = 0;    voltage1=100e-3;     vRange=2;
   diffRange = 200E-3;    waitTime=10e-3;
   expectResult=  voltage-voltage1;

   inst()->setVForce(sig(channelDiff), vRange, voltage);
   inst()->setVForce(sig(channelDiff+1), vRange, voltage1);
   inst()->setDiffVMRange(sig(), diffRange);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("DiffVm   VdiffR=200mV;  Vdiff=100mV; IR=30mA",5, sig(), waitTime, waitMeasureReady);

   checkAndDispResult(measVoltage, expectResult - (diffRange*maxErrorFS+2*maxErrorOff), expectResult + (diffRange*maxErrorFS+2*maxErrorOff),
	  															"DiffVm   VdiffR=200mV;  Vdiff=100mV; IR=30mA");

 //  ********************** 2V Range - offset
   voltage = 0;    voltage1=1.0;     vRange=2;
   diffRange = 2.0;    waitTime=10e-3;
   expectResult=  voltage-voltage1;

   inst()->setVForce(sig(channelDiff), vRange, voltage);
   inst()->setVForce(sig(channelDiff+1), vRange, voltage1);
   inst()->setDiffVMRange(sig(), diffRange);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("DiffVm   VdiffR=2V;  Vdiff=1V; IR=30mA",5, sig(), waitTime, waitMeasureReady);

   checkAndDispResult(measVoltage, expectResult - (diffRange*maxErrorFS+5*maxErrorOff), expectResult + (diffRange*maxErrorFS+5*maxErrorOff),
	  															"DiffVm   VdiffR=2V;  Vdiff=1V; IR=30mA");

 //  ********************** 10V Range - offset
   voltage = 0;    voltage1=2.0;     vRange=2;
   diffRange = 10.0;    waitTime=10e-3;
   expectResult=  voltage-voltage1;

   inst()->setVForce(sig(channelDiff), vRange, voltage);
   inst()->setVForce(sig(channelDiff+1), vRange, voltage1);
   inst()->setDiffVMRange(sig(), diffRange);

					// open source and measure voltage
   measVoltage = VIonMeasureAndOff("DiffVm   VdiffR=10mV;  Vdiff=2V; IR=30mA",5, sig(), waitTime, waitMeasureReady);

   checkAndDispResult(measVoltage, expectResult - (diffRange*maxErrorFS+maxErrorOff), expectResult + (diffRange*maxErrorFS+maxErrorOff),
	  															"DiffVm   VdiffR=10mV;  Vdiff=2V; IR=30mA");


   inst()->unlinkFS(sig());			// short internal force & sense

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);

   setdown();

   return result();
}


#endif


class TestMemoryDump : public VIS16Test
{
   public:
      TestMemoryDump ()
        : VIS16Test(3000, "MemoryDump") {};

      virtual bool test();
};

static TestMemoryDump TestMemoryDump;

bool TestMemoryDump::test()
{
  UINT32 readData1;
  UINT32 readData2;
  UINT32 ramBase = 0x1804a0 + (channel()* 0x8000);

  dispTestHeader(-1, 3000, "MemoryDump");

  LOGFILE << hex ;

	inst()-> writeReg(module(), slot(),  ramBase, 0,  0);	// set first address

for ( int i = 0; i < 0x2000 ; i++ )
	 {
	 inst()-> readReg(module(), slot(),  ramBase+4, readData2,  0);
	 inst()-> readReg(module(), slot(),  ramBase+8, readData1,  0);

      LOGFILE << "Pass    // Adr: " << "0x" << i  << "  : 0x" <<  readData1  <<   "   "  <<  readData2  <<    endl;
	  }


  LOGFILE << dec ;

   return result();

}	// TestTestRegister::test()


class TestMemoryClear : public VIS16Test
{
   public:
      TestMemoryClear ()
        : VIS16Test(3001, "MemoryClear") {};

      virtual bool test();
};

static TestMemoryClear TestMemoryClear;

bool TestMemoryClear::test()
{
  UINT32 ramBase = 0x1804a0 + (channel()* 0x8000);

  dispTestHeader(-1, 3001, "MemoryClear");

	inst()-> writeReg(module(), slot(),  ramBase, 0,  0);	// set first address

for ( int i = 0; i < 0x2000 ; i++ )
	 {
	 inst()-> writeReg(module(), slot(),  ramBase+8, 0,  0);
	 inst()-> writeReg(module(), slot(),  ramBase+4, 0,  0);
	  }


   return result();

}	// TestMemoryClear::test()

class TestMemoryConfiguration : public VIS16Test
{
public:
  TestMemoryConfiguration() : VIS16Test(3002, "MemoryConfiguration") {}

  virtual bool test();
};

static TestMemoryConfiguration TestMemoryConfiguration;

bool TestMemoryConfiguration::test()
{
//  dispTestHeader(-1, 3002, "MemoryConfiguration");

  for (csc::UINT32 w = 0; w <= 9; ++w)
    for (csc::UINT32 m = 0; m <= 9; ++m)
      for (csc::UINT32 s = 0; s <= 9; ++s)
        for (csc::UINT32 t = 0; t <= 9; ++t) {
          if (w + t + s + m <= 8) {
            inst()->setMemoryConfiguration(sig(), w, m, s, t);
            csc::UINT32 ww, ss, mm, tt;
            inst()->getMemoryConfiguration(sig(), ww, mm, ss, tt);
            if (ww != w || tt != t || mm != m || ss != (8 - w - t - m)) {
              std::ostringstream msg;
              msg << "Fail MemoryConfiguration: set w=" << w << " m=" << m << " s=" << s << " t=" << t
                  << ", but get w=" << ww << " m=" << mm << " s=" << ss << " t=" << tt << std::endl;
              MSG->output(csc::Error_T, msg.str().c_str());
              LOGFILE << msg.str().c_str();
            }
//            else
//              LOGFILE << "Pass set/get MemoryConfiguration" << std::endl;
          }
          else if (w + t + s + m == 9)
            try {
              inst()->setMemoryConfiguration(sig(), w, m, s, t);
              std::ostringstream msg;
              msg << "Fail expecting exception for setMemoryConfiguration w=" << w << " m=" << m << " s=" << s << " t=" << t << std::endl;
              MSG->output(csc::Error_T, msg.str().c_str());
              LOGFILE << msg.str().c_str();
            }
            catch (CSCException &exc) {
//              std::string msg("Pass caught expected exception ");
//              msg.append(exc.getMessage());
//              MSG->output(csc::Error_T, msg.c_str());
//              LOGFILE << msg.c_str();
            }
        }
  return result();
}



// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// *****    Combinded tests for complex test sequences
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************
// ***********************************************************************************


// ***********************************************************************************
//   run tests for all 16 channels
//
// ***********************************************************************************

class Testsequence1 : public VIS16Test
{
   public:
      Testsequence1 ()
        : VIS16Test(1, "Full Selftest") {};

      virtual bool test();
};

static Testsequence1 testTestsequence1;

bool Testsequence1::test()
{
      //int loops=10000;
      int startCh = 0;
      int stopCh = 15;
      int ch = 0;


	cout << "Run Test Read Versions " << endl;
 	TestVersionRegister.run(0);

	cout << "Run Test Registertest " << endl;
 	TestTestRegister.run(0);

	cout << "Run Test Temperatursensortest " << endl;
 	TestTempSensor.run(0);

   //	for ( int i = 0; i < loops ; i++ )
     {
	cout << "Run parallel STMux Test       " << endl;
 	testStMux2.run(32);

	cout << "Run parallel MeasureTestSingle" << endl;
	testVITestMeasureTestParallelSingle.run(32);

	cout << "Run parallel MeasureTestMultiple" << endl;
	testVITestMeasureTestParallelMultiple.run(32);

	cout << "Run parallel MeasureTestPeriod" << endl;
	testVITestMeasureTestParallelPeriod.run(32);

	cout << "Run parallel Pulsed Test" << ch << endl;
	testTestParallelVpulsed.run(32);

   cout << "Run parallel Kelvintest" << endl;
      testVITestKelvintest.run(32);
//   cout << "Run BPM Trigger Out/In Connection" << endl;
//      testTestTrigOutInConnection.run(0);
   cout << "Run parallel TMU Base Test" << endl;
      testtmsBaseTest.run(32);
   if (getVersion() >= 11)
   {
     cout << "Run parallel senseClamp and powerAmpClamp Test" << endl;
     testsenseAmpClampTest.run(32);
   }
   cout << "Run parallel Current CMRR Test" << endl;
       testcheckCurrentCMRR.run(32);
   
   cout << "Run parallel Slewrate Measurement" << endl;
      testTestMeasSlewRateTMU.run(32);

	cout << "Run Test SlewrateTest " << endl;
	testTestMeasureSlewRateParallel.run(32);


       	for ( ch = startCh; ch <= stopCh; ch++ )
	{
		cout << "Run Test calForce Current        Channel: " << ch << endl;
 		testcalMuxTest_ForceCurrent.run(ch);

		cout << "Run Test calForce Voltage        Channel: " << ch << endl;
 		testcalMuxTest_ForceVoltage.run(ch);

		cout << "Run Voltage Comparator Tests     Channel: " << ch << endl;
 		testVCompTestGoNogo.run(ch);

		cout << "Run Current Comparator Tests     Channel: " << ch << endl;
		testICompTestGoNogo.run(ch);

	}    // for ch

	// test all diffamp channels
      	for ( ch = 0; ch <= 7; ch++ )
	    {
		cout << "Run Test difAmp                  Channel: " << ch << endl;
    		testdiffAmpTest.run(ch+24);			// channel 0/1 .. 14/15
             }

	cout << "Run parallel ADC InputFilter" << endl;
	testTestADCInputfilter.run(32);
	cout << "Run parallel Sinewave Voltage Modulation " << endl;
	testTestSinewaveGenerator.run(32);

	cout << "Run Test Output Leakage Current " << endl;
 	testoutputLeakageCurrent.run(0);

  std::cout << "Run Test Memory Configuration" << std::endl;
 	TestMemoryConfiguration.run(0);
}
      return result();

}


