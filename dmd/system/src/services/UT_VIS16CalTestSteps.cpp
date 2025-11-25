
#include "UT_VIS16DiagUtil.h"
#include <Util.h>
#include <cmath>
#include "DspWaveform.h"


//  temp version
// -- check withCal
//  ungetestet:
//  - test 5002  ;  init total eeprom
//

#if false
Available Tests;

VIS16Test(1, "Run complete Calibration ") {};
VIS16Test(3, "FullCalibratenOneChannels") {};       test one channel without diffamp
VIS16Test(4, "Run complete Calibration without Loads") {};

VIS16Test(9, "TestTempSensor") {};
VIS16Test(10, "Display Calibration Data") {};
VIS16Test(11, "Init DMM") {};
VIS16Test(13, "TestVersionRegister") {};

VIS16Test(20, "VRangeCalibration") {};
VIS16Test(21, "VRangeCalibration Check") {};  not ready
VIS16Test(22, "CMMR Vmeas ") {};  not ready
VIS16Test(23, "CMMR Vmeas Check") {};  not ready
VIS16Test(24, "VDiffRangeCalibration") {};
VIS16Test(24, "VDiffRangeCalibration Check") {}; not ready

VIS16Test(30, "IRangeCalibration") {};
VIS16Test(40, "IRangeCalibration Internal") {};
VIS16Test(31, "IRangeCalibration Check") {};   not ready
VIS16Test(32, "CMMR Currentmeas Calibration") {};
VIS16Test(32, "CMMR Currentmeas Check") {};    not ready

VIS16Test(100, "ClearEEPROM") {};
VIS16Test(200, "ClearEEPROM Per Channel") {};


#endif

 


using namespace std;
using namespace csc;
using namespace vis16;

const csc::UINT32 invalidSigID = (keInstrumentType_VIS16 << 24) | 0x01; // undefined signal
const csc::UINT32 ALL_VIS16_CH =  0x000FFFFF;			// all channels and basics


typedef csc::UINT32 CalValues[16];





class VIS16HPMeterTest : public VIS16Test
{
   public:
      VIS16HPMeterTest()
        : VIS16Test(5001, "Basic Cal Functions Test") {};

      virtual bool test();
};

static VIS16HPMeterTest hpMeterTest;

bool VIS16HPMeterTest::test()
{
   char id[501];
   vm()->getMeterID(id, 500);
   
   double value = 0.0;
   value = vm()->measVoltFH();
   cout << "Voltage=" << value << endl;
   return result();
}


//  ***************************************************************************
//  ***************************************************************************




//  ***************************************************************************
//  ***************************************************************************
//  check TempSensor of Mainboard and Addon
//
//  temporary direct register read  - identical like in selftest
//
//  ***************************************************************************
//  ***************************************************************************

class TestTempSensor : public VIS16Test
{
   public:
      TestTempSensor ()
        : VIS16Test(9, "TestTempSensor") {};

      virtual bool test();
};

static TestTempSensor TestTempSensor;

bool TestTempSensor::test()
{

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

  int adr = 0;
  UINT32 readData = 0;
  double  temperatur =0;


//   dispChannel(channel(),"");
   dispString("Test:   TempSensors - test all tempsensors");
   dispString("=====================================================================");


  for ( adr = 0; adr < 8 ; adr++ )
	   {
    		inst()-> readReg(module(), slot(),  sensor[adr].TempSensorRegister, readData,  0);

		// bit 7..15  /  0.5Grad LSB
		temperatur = readData / 128 * 0.5;

	  checkAndDispResultTemp(temperatur, sensor[adr].LL, sensor[adr].UL,  sensor[adr].helptext);

	   }
    dispString("");
  return result();  // for warning only...
}	// TestTempSensor







//  ***************************************************************************
//  ***************************************************************************
//  display all calibration values to screen
//
//  -  Reset the working cal registers in the FPGAs to the values stored in the eeprom. 
//  -  Load the caibration values from the eeprom to the software shadow 
// 
//  ***************************************************************************
//  ***************************************************************************
// testStart

class DisplayCalValues : public VIS16Test
{
   public:
      DisplayCalValues()
        : VIS16Test(10, "Display Calibration Data") {};

      virtual bool test();
      void printCalValues();
      void printCalValue(const std::string& name, CalValues&  values);
      void getCalRegs(csc::UINT32 reg, CalValues& values);
};

static DisplayCalValues testDisplayCalValues;



bool DisplayCalValues::test()
{
   // display cal values
   inst()->resetCalValues(module(), slot(), ALL_VIS16_CH);
   inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
   printCalValues();
   return result();
}


void DisplayCalValues::printCalValues()
{
   csc::UINT32 calValues[16];
   double  readValue;
   LOGFILE << "Name                       1       2       3       4";
   LOGFILE << "       5       6       7       8       9      10";
   LOGFILE << "      11      12      13      14      15      16" << endl;
   LOGFILE << "----------------------------------------------------";
   LOGFILE << "------------------------------------------------";
   LOGFILE << "------------------------------------------------" << endl;
   
   
   //  -------    force V offset      ------------------------
   getCalRegs(ForceOffset[CalRange2V], calValues);
   printCalValue("ForceOffset 2V", calValues);
   getCalRegs(ForceOffset[CalRange6V], calValues);
   printCalValue("ForceOffset 6V", calValues);
   getCalRegs(ForceOffset[CalRange20V], calValues);
   printCalValue("ForceOffset 20V", calValues);
   getCalRegs(ForceOffset[CalRange60V], calValues);
   printCalValue("ForceOffset 60V", calValues);

   //  -------    force V gain      ------------------------
   getCalRegs(ForceGain[CalRange2V], calValues);
   printCalValue("ForceGain 2V", calValues);
   getCalRegs(ForceGain[CalRange6V], calValues);
   printCalValue("ForceGain 6V", calValues);
   getCalRegs(ForceGain[CalRange20V], calValues);
   printCalValue("ForceGain 20V", calValues);
   getCalRegs(ForceGain[CalRange60V], calValues);
   printCalValue("ForceGain 60V", calValues);
											
   //  -------    force ClampP  offset     ------------------------
   getCalRegs(ClampPOffset[CalRange300nA], calValues);			
   printCalValue("ClampPOffset 300nA", calValues);
   getCalRegs(ClampPOffset[CalRange3uA], calValues);				
   printCalValue("ClampPOffset 3uA", calValues);
   getCalRegs(ClampPOffset[CalRange300uA], calValues);
   printCalValue("ClampPOffset 300uA", calValues);
   getCalRegs(ClampPOffset[CalRange3mA], calValues);
   printCalValue("ClampPOffset 3mA", calValues);
   getCalRegs(ClampPOffset[CalRange30mA], calValues);
   printCalValue("ClampPOffset 30mA", calValues);
   getCalRegs(ClampPOffset[CalRange300mA], calValues);
   printCalValue("ClampPOffset 300mA", calValues);


   //  -------    force ClampN  offset     ------------------------
   getCalRegs(ClampNOffset[CalRange300nA], calValues);		
   printCalValue("ClampNOffset 300nA", calValues);
   getCalRegs(ClampNOffset[CalRange3uA], calValues);		
   printCalValue("ClampNOffset 3uA", calValues);
   getCalRegs(ClampNOffset[CalRange300uA], calValues);
   printCalValue("ClampNOffset 300uA", calValues);
	 getCalRegs(ClampNOffset[CalRange3mA], calValues);
	 printCalValue("ClampNOffset 3mA", calValues);
   getCalRegs(ClampNOffset[CalRange30mA], calValues);
   printCalValue("ClampNOffset 30mA", calValues);
   getCalRegs(ClampNOffset[CalRange300mA], calValues);
   printCalValue("ClampNOffset 300mA", calValues);


   //  -------    force ClampP  gain     ------------------------
   getCalRegs(ClampPGain[CalRange300nA], calValues);			
   printCalValue("ClampPGain 300nA", calValues);
   getCalRegs(ClampPGain[CalRange3uA], calValues);				
   printCalValue("ClampPGain 3uA", calValues);
   getCalRegs(ClampPGain[CalRange300uA], calValues);
   printCalValue("ClampPGain 300uA", calValues);
   getCalRegs(ClampPGain[CalRange3mA], calValues);
   printCalValue("ClampPGain 3mA", calValues);
   getCalRegs(ClampPGain[CalRange30mA], calValues);
   printCalValue("ClampPGain 30mA", calValues);
   getCalRegs(ClampPGain[CalRange300mA], calValues);
   printCalValue("ClampPGain 300mA", calValues);


   //  -------    force ClampP  offset     ------------------------
   getCalRegs(ClampNGain[CalRange300nA], calValues);		
   printCalValue("ClampNGain 300nA", calValues);
   getCalRegs(ClampNGain[CalRange3uA], calValues);			
   printCalValue("ClampNGain 3uA", calValues);
   getCalRegs(ClampNGain[CalRange300uA], calValues);
   printCalValue("ClampNGain 300uA", calValues);
	 getCalRegs(ClampNGain[CalRange3mA], calValues);
	 printCalValue("ClampNGain 3mA", calValues);
   getCalRegs(ClampNGain[CalRange30mA], calValues);
   printCalValue("ClampNGain 30mA", calValues);
   getCalRegs(ClampNGain[CalRange300mA], calValues);
   printCalValue("ClampNGain 300mA", calValues);

 
   //  -------    meas V   offset     ------------------------
   getCalRegs(UMeasOffset[CalRange2V], calValues);
   printCalValue("UMeasOffset 2V", calValues);
   getCalRegs(UMeasOffset[CalRange6V], calValues);
   printCalValue("UMeasOffset 6V", calValues);
   getCalRegs(UMeasOffset[CalRange20V], calValues);
   printCalValue("UMeasOffset 20V", calValues);
   getCalRegs(UMeasOffset[CalRange60V], calValues);
   printCalValue("UMeasOffset 60V", calValues);

   //  -------    meas V   gain     ------------------------
   getCalRegs(UMeasGain[CalRange2V], calValues);
   printCalValue("UMeasGain 2V", calValues);
   getCalRegs(UMeasGain[CalRange6V], calValues);
   printCalValue("UMeasGain 6V", calValues);
   getCalRegs(UMeasGain[CalRange20V], calValues);
   printCalValue("UMeasGain 20V", calValues);
   getCalRegs(UMeasGain[CalRange60V], calValues);
   printCalValue("UMeasGain 60V", calValues);


   //  -------    meas I  offset     ------------------------
   getCalRegs(IMeasOffset[CalRange300uA], calValues);
   printCalValue("IMeasOffset 300uA", calValues);
   getCalRegs(IMeasOffset[CalRange3uA], calValues);
   printCalValue("IMeasOffset 3nA", calValues);
   getCalRegs(IMeasOffset[CalRange300nA], calValues);
   printCalValue("IMeasOffset 300nA", calValues);
   getCalRegs(IMeasOffset[CalRange30mA], calValues);
   printCalValue("IMeasOffset 30mA", calValues);
   getCalRegs(IMeasOffset[CalRange300mA], calValues);
   printCalValue("IMeasOffset 300mA", calValues);

   //  -------    meas I  gain     ------------------------
   getCalRegs(IMeasGain[CalRange300uA], calValues);
   printCalValue("IMeasGain 300uA", calValues);
   getCalRegs(IMeasGain[CalRange3uA], calValues);
   printCalValue("IMeasGain 3nA", calValues);
   getCalRegs(IMeasGain[CalRange300nA], calValues);
   printCalValue("IMeasGain 300nA", calValues);
   getCalRegs(IMeasGain[CalRange30mA], calValues);
   printCalValue("IMeasGain 30mA", calValues);
   getCalRegs(IMeasGain[CalRange300mA], calValues);
   printCalValue("IMeasGain 300mA", calValues);


   //  -------    Comparator  V1    offset     ------------------------
   getCalRegs(CompV1Offset[CalRange2V], calValues);
   printCalValue("CompV1Offset 2V", calValues);
   getCalRegs(CompV1Offset[CalRange6V], calValues);
   printCalValue("CompV1Offset 6V", calValues);
   getCalRegs(CompV1Offset[CalRange20V], calValues);
   printCalValue("CompV1Offset 20V", calValues);
   getCalRegs(CompV1Offset[CalRange60V], calValues);
   printCalValue("CompV1Offset 60V", calValues);
   
    //  -------    Comparator  V1    gain     ------------------------
     getCalRegs(CompV1Gain[CalRange2V], calValues);
   printCalValue("CompV1Gain 2V", calValues);
   getCalRegs(CompV1Gain[CalRange6V], calValues);
   printCalValue("CompV1Gain 6V", calValues);
   getCalRegs(CompV1Gain[CalRange20V], calValues);
   printCalValue("CompV1Gain 20V", calValues);
   getCalRegs(CompV1Gain[CalRange60V], calValues);
   printCalValue("CompV1Gain 60V", calValues);


   //  -------    Comparator  V2    offset     ------------------------
   getCalRegs(CompV2Offset[CalRange2V], calValues);
   printCalValue("CompV2Offset 2V", calValues);
   getCalRegs(CompV2Offset[CalRange6V], calValues);
   printCalValue("CompV2Offset 6V", calValues);
   getCalRegs(CompV2Offset[CalRange20V], calValues);
   printCalValue("CompV2Offset 20V", calValues);
   getCalRegs(CompV2Offset[CalRange60V], calValues);
   printCalValue("CompV2Offset 60V", calValues);

   //  -------    Comparator  V2    gain     ------------------------
   getCalRegs(CompV2Gain[CalRange2V], calValues);
   printCalValue("CompV2Gain 2V", calValues);
   getCalRegs(CompV2Gain[CalRange6V], calValues);
   printCalValue("CompV2Gain 6V", calValues);
   getCalRegs(CompV2Gain[CalRange20V], calValues);
   printCalValue("CompV2Gain 20V", calValues);
   getCalRegs(CompV2Gain[CalRange60V], calValues);
   printCalValue("CompV2Gain 60V", calValues);


   //  -------    Comparator  I1    offset     ------------------------
   getCalRegs(CompI1Offset[CalRange300uA], calValues);
   printCalValue("CompI1Offset 300uA", calValues);
   getCalRegs(CompI1Offset[CalRange3uA], calValues);
   printCalValue("CompI1Offset 3nA", calValues);
   getCalRegs(CompI1Offset[CalRange300nA], calValues);
   printCalValue("CompI1Offset 300nA", calValues);
   getCalRegs(CompI1Offset[CalRange30mA], calValues);
   printCalValue("CompI1Offset 30mA", calValues);
   getCalRegs(CompI1Offset[CalRange300mA], calValues);
   printCalValue("CompI1Offset 300mA", calValues);

   //  -------    Comparator  I1    gain     ------------------------
   getCalRegs(CompI1Gain[CalRange300uA], calValues);
   printCalValue("CompI1Gain 300uA", calValues);
   getCalRegs(CompI1Gain[CalRange3uA], calValues);
   printCalValue("CompI1Gain 3nA", calValues);
   getCalRegs(CompI1Gain[CalRange300nA], calValues);
   printCalValue("CompI1Gain 300nA", calValues);
   getCalRegs(CompI1Gain[CalRange30mA], calValues);
   printCalValue("CompI1Gain 30mA", calValues);
   getCalRegs(CompI1Gain[CalRange300mA], calValues);
   printCalValue("CompI1Gain 300mA", calValues);


   //  -------    Comparator  I2    offset     ------------------------
   getCalRegs(CompI2Offset[CalRange300uA], calValues);
   printCalValue("CompI2Offset 300uA", calValues);
   getCalRegs(CompI2Offset[CalRange3uA], calValues);
   printCalValue("CompI2Offset 3nA", calValues);
   getCalRegs(CompI2Offset[CalRange300nA], calValues);
   printCalValue("CompI2Offset 300nA", calValues);
   getCalRegs(CompI2Offset[CalRange30mA], calValues);
   printCalValue("CompI2Offset 30mA", calValues);
   getCalRegs(CompI2Offset[CalRange300mA], calValues);
   printCalValue("CompI2Offset 300mA", calValues);

   //  -------    Comparator  I2    gain     ------------------------
   getCalRegs(CompI2Gain[CalRange300uA], calValues);
   printCalValue("CompI2Gain 300uA", calValues);
   getCalRegs(CompI2Gain[CalRange3uA], calValues);
   printCalValue("CompI2Gain 3nA", calValues);
   getCalRegs(CompI2Gain[CalRange300nA], calValues);
   printCalValue("CompI2Gain 300nA", calValues);
   getCalRegs(CompI2Gain[CalRange30mA], calValues);
   printCalValue("CompI2Gain 30mA", calValues);
   getCalRegs(CompI2Gain[CalRange300mA], calValues);
   printCalValue("CompI2Gain 300mA", calValues);


   //  -------    Vdiff    offset     ------------------------
   getCalRegs(VDiffOffset[CalRangeDiff10V], calValues);
   printCalValue("VDiffOffset 10V", calValues);
   getCalRegs(VDiffOffset[CalRangeDiff2V], calValues);
   printCalValue("VDiffOffset 2V", calValues);
   getCalRegs(VDiffOffset[CalRangeDiff200mV], calValues);
   printCalValue("VDiffOffset 200mV", calValues);
   getCalRegs(VDiffOffset[CalRangeDiff20mV], calValues);
   printCalValue("VDiffOffset 20mV", calValues);

   //  -------    Vdiff    gain     ------------------------
   getCalRegs(VDiffGain[CalRangeDiff10V], calValues);
   printCalValue("VDiffGain 10V", calValues);
   getCalRegs(VDiffGain[CalRangeDiff2V], calValues);
   printCalValue("VDiffGain 2V", calValues);
   getCalRegs(VDiffGain[CalRangeDiff200mV], calValues);
   printCalValue("VDiffGain 200mV", calValues);
   getCalRegs(VDiffGain[CalRangeDiff20mV], calValues);
   printCalValue("VDiffGain 20mV", calValues);

   // common mode register voltage und current  
   getCalRegs(VoltageCMRR, calValues);
   printCalValue("CMMR Voltage", calValues);
   getCalRegs(CurrentCMRR, calValues);
   printCalValue("CMMR Current", calValues);
 
    // print load resistors
   
      inst()->getResistorCalValue(module(), slot(),CalR1, readValue);
      LOGFILE << "Loadresitor   10R: " <<  readValue << endl;
      inst()->getResistorCalValue(module(), slot(),CalR2, readValue);
      LOGFILE << "Loadresitor   100R: " <<  readValue << endl;
      inst()->getResistorCalValue(module(), slot(),CalR3, readValue);
      LOGFILE << "Loadresitor   1K: " <<  readValue << endl;
      inst()->getResistorCalValue(module(), slot(),CalR4, readValue);
      LOGFILE << "Loadresitor   10K: " <<  readValue << endl;
      inst()->getResistorCalValue(module(), slot(),CalR6, readValue);
      LOGFILE << "Loadresitor   1M: " <<  readValue << endl;
      inst()->getResistorCalValue(module(), slot(),CalR7, readValue);
      LOGFILE << "Loadresitor   10M: " <<  readValue << endl;
   

}


void DisplayCalValues::printCalValue(const std::string& name, CalValues& values)
{
  LOGFILE << left << setw(20) << name << right;
  for(int i=0;i < 16;++i) {
     LOGFILE << setw(8) << values[i];
  }
  LOGFILE << endl;
}


void DisplayCalValues::getCalRegs(csc::UINT32 reg, CalValues& values)
{
   for(int i = 0;i < 16;++i) {
      inst()->readCalReg(module(), slot(), i, reg, values[i]);
   }
}




//  ***************************************************************************
//  ***************************************************************************
//  Init DMM to basis setup  - should run once
//
//  
//  ***************************************************************************
// testStart
class InitDMMOnce : public VIS16Test
{
   public:
      InitDMMOnce()
        : VIS16Test(11, "Init DMM") {};

      virtual bool test();
};


static InitDMMOnce testInitDMMOnce;


bool InitDMMOnce::test()
{
	double  dummyD;
  		// setup DMM to  range like stopvoltage is	
	dummyD = vm()->dmdInit();				
	
   return result();
}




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
        : VIS16Test(13, "TestVersionRegister") {};

      virtual bool test();
};

static TestVersionRegister TestVersionRegister;

bool TestVersionRegister::test()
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
    
   dispString("Test:   Versions of Software / Hardware");
   dispString("=====================================================================");
   
//   LOGFILE <<  ctime(time()) << "  "  << cdate(date())  << endl;

 										// display software version of selftest
										// must edit in this textfile
  checkAndDisp(selftestVersion, 0, 0xFFFF,  "Calibration Version");
  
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

   dispString("");

   return result();  // for warning only...
}	// TestVersionRegister::test()

 





//  ***************************************************************************
//  ***************************************************************************
//  V-Range Calibration
//
//  run calibration of al V-Ranges  in Force and Measurement with ADC  
//  
//  ***************************************************************************
// testStart
class VRangeCalibration : public VIS16Test
{
   public:
      VRangeCalibration()
        : VIS16Test(20, "VRangeCalibration") {};

      virtual bool test();
};


static VRangeCalibration testVRangeCalibration;


bool VRangeCalibration::test()
{
   struct  setup_t   { CSCVIS16VRange	    vRng;
   				double				vRange;
   				double		 		voltage;
 				double				delayTime;
				CSCVIS16StCalLoad	load;               //   StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
				UINT32			calRegister;		//  register description for calibration  
				double			limitBefore;		// in %, if limitValue =0 than absolute value
				double			limitAfter;		// in %, if limitValue =0 than absolute value
				char*			   helptext;
				UINT32			measCalRegister;		//  register description for calibration  
				double			measLimitBefore;		// in %, if limitValue =0 than absolute value
				double			measLimitAfter;		// in %, if limitValue =0 than absolute value
				char*			   measHelptext;
				};
				     
				     			// vRange, voltage, delay, load,  adr,  limit,  limitrange  
    const  setup_t   setup[]  =   {  
		{V2,   2.0, 	0.0,	10e-3,	StLoadNone,	ForceOffset[CalRange2V],    0.5,  	0.03,	"VR=2V Offset Calibration",
										UMeasOffset[CalRange2V],    0.5,  	0.03,	"VR=2V UMeas Offset Calibration" 	},
		{V2,    2.0, 	2.0,	10e-3,	StLoadNone,	ForceGain[CalRange2V],       0.5,	 0.03,	   "VR=2V Gain Calibration",
										UMeasGain[CalRange2V],       0.5,	 0.03,	   "VR=2V UMeas Gain Calibration"},
		{V6,   6.0, 	0.0,	10e-3,	StLoadNone,	ForceOffset[CalRange6V],       0.5,	 0.03,	   "VR=6V Offset Calibration",
										UMeasOffset[CalRange6V],       0.5,	 0.03,	   "VR=6V UMeas Offset Calibration" },
		{V6,    6.0, 	6.0,	10e-3,	StLoadNone,	ForceGain[CalRange6V],         0.5 ,	 0.03,	   "VR=6V Gain Calibration",
										UMeasGain[CalRange6V],         0.5 ,	  0.03,	   "VR=6V UMeas Gain Calibration" },
		{V20,   20.0, 	0.0,	20e-3,	StLoadNone,	ForceOffset[CalRange20V],    0.5,   0.03,	"VR=20V Offset Calibration",
										UMeasOffset[CalRange20V],    0.5,  	0.03,	"VR=20V UMeas Offset Calibration" },
		{V20,    20.0, 	20.0,	20e-3,	StLoadNone,	ForceGain[CalRange20V],     0.5,  	0.03,	   "VR=20V Gain Calibration",
										UMeasGain[CalRange20V],     0.5,  	0.03,	   "VR=20V UMeas Gain Calibration"  },
		{V60,   60.0, 	0.0,	20e-3,	StLoadNone,	ForceOffset[CalRange60V],    0.5,  	0.03,	"VR=60V Offset Calibration",
										UMeasOffset[CalRange60V],    0.5,  	0.03,	"VR=60V UMeas Offset Calibration" },
		{V60,    60.0, 	60.0,	20e-3,	StLoadNone,	ForceGain[CalRange60V],     0.5,  	0.03,	   "VR=60V Gain Calibration",
										UMeasGain[CalRange60V],     0.5,  	0.03,	   "VR=60V UMeas Gain Calibration" },

 
						};
						
    // force setups
     bool	 	  withCalibration = true;  	// set false for calibration check only   !!!!!

    double 		iRange = 0.030;
    double 		pClamp = 0.025;
    double		nClamp = -0.025;
    CSCVIS16Timing  slewRate = Fast;
    CSCVIS16Timing  settlingTime = Fast;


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
    double errorOffset,  errorGain,  errorGain1,  errorMeasOffset, errorMeasGain,  errorMeasGain1;
    UINT32  data;


    dispChannel(channel(),"");
    dispString("Test:   V-Range Force and Measurement Calibration");
    dispString("=====================================================================");

   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(module(), slot(), ALL_VIS16_CH);
   inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
   // cout << "Calibration values after reset and load:" << endl;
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
  	inst()->setAGNDToCalBus(module(), slot(), true, true);
	
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   	inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
		
	
 	for ( rng = 0; rng < 4 ; rng++ )			// test 4 ranges
	{
	   row = rng*2;		// row in table for offset
  
   	   // inst()->setCalibrationLoads(module(), slot(),setup[row].load );      // select load
		
	   rangeLSB = inst()->getVRangeLSB(setup[row].vRng);
	   rangeFS = inst()->getVRangeValue(setup[row].vRng);		// full scale of range 
	   measRangeFS = rangeFS  * (1.0 * ((2.5*11.5)/(4.0 * 7.1)) );
	   

	  if (withCalibration == true)
	  {	   
					// ----------------- clear offset/ gain calibration register of this range before recalibration
	   inst()->writeCalReg(module(), slot(), channel(), setup[row].calRegister, 0);
	   inst()->writeCalReg(module(), slot(), channel(), setup[row+1].calRegister, 0);
	   inst()->writeCalReg(module(), slot(), channel(), setup[row].measCalRegister, 0);
	   inst()->writeCalReg(module(), slot(), channel(), setup[row+1].measCalRegister, 0);
	   


					//  ----------------   calibrate force gain of one range  ---------------------- 
	   voltage = setup[row+1].voltage;
	   	
	   setDMMVoltMode(voltage, 0, 1, waitDMMReady);

	   inst()->setVForce(sig(), setup[row+1].vRange, voltage);
   	   wait(setup[row].delayTime);
	   breakpoint(string("Uncal +FS") + setup[row+1].helptext, 5);
	   measDMMPFS = vis16measDMM(waitDMMReady);

	   inst()->setVForce(sig(), setup[row+1].vRange, (-1)*voltage);
   	   wait(setup[row].delayTime);
	   breakpoint(string("Uncal -FS") + setup[row+1].helptext, 5);
	   measDMMNFS = vis16measDMM(waitDMMReady);

	   errorGain =  (measDMMPFS-measDMMNFS) / (2*voltage);     // gain 

	   errorGain1 = (1.0-errorGain) * 65536;
	   data = convert2twoComp_12bit(errorGain1);
	   	   										// write gain Data in FPGA   
	   inst()->writeCalReg(module(), slot(), channel(), setup[row+1].calRegister, data);


					//  ----------------   calibrate force offset of one range  ---------------------- 
	   voltage = setup[row].voltage;
	   
	   setDMMVoltMode((setup[row+1].vRange*setup[row].limitBefore/100) , 0, 1, waitDMMReady);  	 	// max expected offset

	   inst()->setVForce(sig(), setup[row].vRange, voltage);        // +FS of customer range
   	   wait(setup[row].delayTime);

	   breakpoint(string("Uncal Offset") + setup[row].helptext, 5);
	   measDMMOffset = vis16measDMM(waitDMMReady);
	   errorOffset  =  -1*(voltage - measDMMOffset) /  rangeFS * 32768;
	   
	   data = convert2twoComp_15bit(errorOffset);	   
	   										// write offset Data in FPGA  
	   inst()->writeCalReg(module(), slot(), channel(), setup[row].calRegister, data);

								// error,   unit,  fsr,   lowLim,  upLim,  text
								
								
checkAndDispCalError("",measDMMPFS, " V", 0,  
					setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
					setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
																				"Uncal +FS Voltage", setup[row+1].helptext);
checkAndDispCalError("",measDMMNFS, " V", 0,  
					-setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
					-setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].limitBefore/100), 
																				"Uncal -FS Voltage", setup[row+1].helptext);
checkAndDispCalError("",measDMMOffset, " V", 0,  
					 setup[row].voltage - (2*setup[row].vRange*setup[row].limitBefore/100), 
				 	 setup[row].voltage + (2*setup[row].vRange*setup[row].limitBefore/100), 
																				"Uncal Offset Voltage", setup[row].helptext);
checkAndDispCalError("",setup[row+1].voltage-measDMMPFS, " V", 2*setup[row+1].vRange,  
					-2*setup[row+1].vRange*setup[row+1].limitBefore/100, 
					2*setup[row+1].vRange*setup[row+1].limitBefore/100, 
																				 "Uncal +FS Error", setup[row+1].helptext);
checkAndDispCalError("",-setup[row+1].voltage-measDMMNFS, " V", 2*setup[row+1].vRange, 
					-2*setup[row+1].vRange*setup[row+1].limitBefore/100, 
					2*setup[row+1].vRange*setup[row+1].limitBefore/100, 
																				 "Uncal -FS Error", setup[row+1].helptext);
checkAndDispCalError("",setup[row].voltage-measDMMOffset, " V", 2*setup[row].vRange, 
					 -2*setup[row].vRange*setup[row].limitBefore/100, 
				 	 2*setup[row].vRange*setup[row].limitBefore/100, 
																				 "Uncal Offset Error", setup[row].helptext);


					// -------------  set voltage with calibration data and calibrate V-Measranges

					// calibrate gain of ADC
	   voltage = setup[row+1].voltage;
	   setDMMVoltMode(voltage, 0, 1, waitDMMReady);
	   
	   inst()->setVForce(sig(), setup[row+1].vRange, voltage);		// set positive FS
   	   wait(setup[row+1].delayTime);
	   breakpoint(string("Uncal +FS") + setup[row+1].measHelptext, 5);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measPFS = triggerAndMeasure(sig(), 0.0, 0);
	   
	   inst()->setVForce(sig(), setup[row+1].vRange, (-1)*voltage);		// set negative FS
   	   wait(setup[row+1].delayTime);
	   breakpoint(string("Uncal -FS") + setup[row+1].measHelptext, 5);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measNFS = triggerAndMeasure(sig(), 0.0, 0);

	   errorMeasGain =  (measPFS-measNFS) / (measDMMPFS-measDMMNFS);     // gain should be 1
	   errorMeasGain1 = (1.0-errorMeasGain) * 65536;
	   data = convert2twoComp_12bit(errorMeasGain1);
	   										// write gain Data in FPGA  
	   inst()->writeCalReg(module(), slot(), channel(), setup[row+1].measCalRegister, data);


					// calibrate offset of ADC
					
	   voltage = setup[row].voltage;
	   setDMMVoltMode(voltage, 0, 1, waitDMMReady);
	   inst()->setVForce(sig(), setup[row].vRange, voltage);	
   	   wait(setup[row].delayTime);
	   breakpoint(string("Uncal Offset") + setup[row].measHelptext, 5);
	   measDMMOffset = vis16measDMM(waitDMMReady);	
	   measOffset = triggerAndMeasure(sig(), 0.0, 0);

	   errorMeasOffset  =  -1*(measDMMOffset - measOffset) /  measRangeFS * 32768;
	   data = convert2twoComp_15bit(errorMeasOffset);
	   
	   										// write offset Data in FPGA   
	   inst()->writeCalReg(module(), slot(), channel(), setup[row].measCalRegister, data);

	   								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measPFS, " V", 0,  
					setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].measLimitBefore/100), 
					setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].measLimitBefore/100), 
																	 "Uncal +FS ADC Voltage", setup[row+1].measHelptext);
checkAndDispCalError("",measNFS, " V", 0,  
					-setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].measLimitBefore/100), 
					-setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].measLimitBefore/100), 
																	 "Uncal -FS ADC Voltage", setup[row+1].measHelptext);
checkAndDispCalError("",measOffset, " V", 0, 
					setup[row].voltage - (2*setup[row].vRange*setup[row].measLimitBefore/100), 
					setup[row].voltage + (2*setup[row].vRange*setup[row].measLimitBefore/100), 
																	"Uncal Offset ADC Voltage", setup[row].measHelptext);
checkAndDispCalError("",measDMMPFS-measPFS, " V", 2*setup[row+1].vRange,  
					-2*setup[row+1].vRange*setup[row+1].measLimitBefore/100, 
					2*setup[row+1].vRange*setup[row+1].measLimitBefore/100, 
																	"Uncal +FS ADC Error", setup[row+1].measHelptext);
checkAndDispCalError("",measDMMNFS-measNFS, " V", 2*setup[row+1].vRange, 
					-2*setup[row+1].vRange*setup[row+1].measLimitBefore/100, 
					2*setup[row+1].vRange*setup[row+1].measLimitBefore/100, 
																	"Uncal -FS ADC Error", setup[row+1].measHelptext);
checkAndDispCalError("",measDMMOffset-measOffset, " V", 2*setup[row].vRange, 
					-2*setup[row].vRange*setup[row].measLimitBefore/100, 
					2*setup[row].vRange*setup[row].measLimitBefore/100, 
																	"Uncal Offset ADC Error", setup[row].measHelptext);
	   
	}     //  withCalibration

					// -------------  set voltage with calibration data, recheck calibration

	   voltage = setup[row].voltage;
	   if (withCalibration != true) 	setDMMVoltMode(voltage, 0, 1, waitDMMReady);
	   
	   inst()->setVForce(sig(), setup[row].vRange, voltage);	
   	   wait(setup[row].delayTime);
	   breakpoint(string("Cal Offset") + setup[row].helptext, 5);
	   measDMMOffset = vis16measDMM(waitDMMReady);	
	   measOffset = triggerAndMeasure(sig(), 0.0, 0);

	   voltage = setup[row+1].voltage;
	   setDMMVoltMode(voltage, 0, 1, waitDMMReady);  	 	// standard precision mode
	   
	   inst()->setVForce(sig(), setup[row+1].vRange, voltage);
   	   wait(setup[row+1].delayTime);
  	   breakpoint(string("Cal +FS") + setup[row+1].helptext, 5);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measPFS = triggerAndMeasure(sig(), 0.0, 0);
	   
	   inst()->setVForce(sig(), setup[row+1].vRange, (-1)*voltage);
   	   wait(setup[row+1].delayTime);
	   breakpoint(string("Cal -FS") + setup[row+1].helptext, 5);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measNFS = triggerAndMeasure(sig(), 0.0, 0);

	   errorGain =  (measDMMPFS-measDMMNFS) / (2*voltage);     // gain should be 1
	   errorMeasGain =  (measPFS-measNFS) / (measDMMPFS-measDMMNFS);     // gain should be 1

								
checkAndDispCalError("",measDMMPFS, " V", 0,  
					setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].limitAfter/100), 
					setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].limitAfter/100), 
																				"Cal +FS Voltage", setup[row+1].helptext);
checkAndDispCalError("",measDMMNFS, " V", 0,  
					-setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].limitAfter/100), 
					-setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].limitAfter/100), 
																				"Cal -FS Voltage", setup[row+1].helptext);
checkAndDispCalError("",measDMMOffset, " V", 0,  
					 setup[row].voltage - (2*setup[row].vRange*setup[row].limitAfter/100), 
				 	 setup[row].voltage + (2*setup[row].vRange*setup[row].limitAfter/100), 
																				"Cal Offset Voltage", setup[row].helptext);
checkAndDispCalError("",setup[row+1].voltage-measDMMPFS, " V", 2*setup[row+1].vRange,  
					-2*setup[row+1].vRange*setup[row+1].limitAfter/100, 
					2*setup[row+1].vRange*setup[row+1].limitAfter/100, 
																				 "Cal +FS Error", setup[row+1].helptext);
checkAndDispCalError("",-setup[row+1].voltage-measDMMNFS, " V", 2*setup[row+1].vRange, 
					-2*setup[row+1].vRange*setup[row+1].limitAfter/100, 
					2*setup[row+1].vRange*setup[row+1].limitAfter/100, 
																				 "Cal -FS Error", setup[row+1].helptext);
checkAndDispCalError("",setup[row].voltage-measDMMOffset, " V", 2*setup[row].vRange, 
					 -2*setup[row].vRange*setup[row].limitAfter/100, 
				 	 2*setup[row].vRange*setup[row].limitAfter/100, 
																				 "Cal Offset Error", setup[row].helptext);



	   								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measPFS, " V", 0,  
					setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].measLimitAfter/100), 
					setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].measLimitAfter/100), 
																	 "Cal +FS ADC Voltage", setup[row+1].measHelptext);
checkAndDispCalError("",measNFS, " V", 0,  
					-setup[row+1].voltage - (2*setup[row+1].vRange*setup[row+1].measLimitAfter/100), 
					-setup[row+1].voltage + (2*setup[row+1].vRange*setup[row+1].measLimitAfter/100), 
																	 "Cal -FS ADC Voltage", setup[row+1].measHelptext);
checkAndDispCalError("",measOffset, " V", 0, 
					setup[row].voltage - (2*setup[row].vRange*setup[row].measLimitAfter/100), 
					setup[row].voltage + (2*setup[row].vRange*setup[row].measLimitAfter/100), 
																	"Cal Offset ADC Voltage", setup[row].measHelptext);
checkAndDispCalError("",measDMMPFS-measPFS, " V", 2*setup[row+1].vRange,  
					-2*setup[row+1].vRange*setup[row+1].measLimitAfter/100, 
					2*setup[row+1].vRange*setup[row+1].measLimitAfter/100, 
																	"Cal +FS ADC Error", setup[row+1].measHelptext);
checkAndDispCalError("",measDMMNFS-measNFS, " V", 2*setup[row+1].vRange, 
					-2*setup[row+1].vRange*setup[row+1].measLimitAfter/100, 
					2*setup[row+1].vRange*setup[row+1].measLimitAfter/100, 
																	"Cal -FS ADC Error", setup[row+1].measHelptext);
checkAndDispCalError("",measDMMOffset-measOffset, " V", 2*setup[row].vRange, 
					-2*setup[row].vRange*setup[row].measLimitAfter/100, 
					2*setup[row].vRange*setup[row].measLimitAfter/100, 
																	"Cal Offset ADC Error", setup[row].measHelptext);
	   
	}	// for rng


	if (withCalibration == true)		// and pass calibration !!!
	     {
		 inst()->storeCalValues(module(), slot(), ALL_VIS16_CH);
     		}
	
 	dispString("");

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

   	inst()->unlinkFS(sig());
	setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(module(), slot(), StLoadNone);     
   	inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
  	inst()->setAGNDToCalBus(module(), slot(), false, false);
	waitms(1);
	
   return result();
}




//  ***************************************************************************
//  ***************************************************************************
//  V-Range Calibration
//
//  run calibration of al diffVoltranges;  
//   this means, this test work only with channelparamter  24  Channel 0 and 1
//                                 							25  Channel  2 and 3
//                                 							26  Channel  4 and 5
//                                 							27  Channel  6 and 7
//                                 							28  Channel  8 and 9
//                                 							29  Channel 10 and 11
//                                 							30  Channel 12 and 13
//                                 							31  Channel 14 and 15
//
//  
//  ***************************************************************************
// testStart
class VDiffRangeCalibration : public VIS16Test
{
   public:
      VDiffRangeCalibration()
        : VIS16Test(24, "VDiffRangeCalibration") {};

      virtual bool test();
};


static VDiffRangeCalibration testVDiffRangeCalibration;


bool VDiffRangeCalibration::test()
{
   struct  setup_t   { CSCVIS16VDiffRange	diffvRng;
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
				char*			   helptext;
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
   	{DiffV20m,  20e-3,  2.0,  20e-3,    50e-3, 	CalRangeDiff20mV,      10.0,    0.0,
														0.5,	0.0,
														3.0,	0.1e-3,
														0.5,	0.0,
														"20mV Calibration"		},
				 
   	{DiffV200m,  200e-3,  2.0,  200e-3,    50e-3, 	CalRangeDiff200mV,      10.0,    0.0,
														0.3,	0.0,
														3.0,	0.1e-3,
														0.3,	0.0,
														"200mV Calibration"		},
				 
   	{DiffV2,  2.0,  2.0,  2.0,    50e-3, 	CalRangeDiff2V,      10.0,    0.0,
														0.1,	0.0,
														3.0,	0.1e-3,
														0.1,	0.0,
														"2V Calibration"		},
				 
   	{DiffV10,  5.0,  6.0, 5.0,   50e-3, 	CalRangeDiff10V,      10.0,    0.0,
														0.1,	0.0,
														3.0,	0.1e-3,
														0.1,	0.0,
														"5V Calibration"		},
				 
						};
						
    // force setups
     bool	 	  withCalibration = true;  	// set false for calibration check only   !!!!!

    double 		iRange = 0.0003;
    double 		pClamp = 0.0003;
    double		nClamp = -0.0003;
    CSCVIS16Timing  slewRate = Fast;
    CSCVIS16Timing  settlingTime = Fast;


    // measure setups 
    double	measFilter	= 5000;		
    //long		sampleCount  = 1000;
    //long		periods		=1;
    double		sampleFreq  = 100000;		// in kHz
 
    double waitDMMReady = 0;
    long		  channelPDiff, channelNDiff;
    // long channelDiff = 0; 
    int	rng;
    double voltagePCH, voltageNCH, measRangeFS, measRangeLSB;
    double measDMMNFS,  measDMMPFS, measDMMNCH, measDMMPOffset;
    //double measDMMOffset; 
    double measOffset,  measNFS,  measPFS;
    double errorOffset,  errorMeasGain,  errorMeasGain1;
    //double errorGain, errorOffset1,errorGain1,errorMeasOffset; 
    UINT32  data;


    dispChannel(channel(),"");
    dispString("Test:   DiffV-Range Measurement Calibration");
    dispString("=====================================================================");

   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(module(), slot(), ALL_VIS16_CH);
   inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
   // cout << "Calibration values after reset and load:" << endl;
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
  	inst()->setAGNDToCalBus(module(), slot(), true, true);
		
 	for ( rng = 0; rng < 4 ; rng++ )			// test 4 ranges
	{
	
	   measRangeFS = inst()->getVDiffRangeValue(setup[rng].diffvRng);		// full scale of range 
	   measRangeLSB = inst()->getVDiffRangeLSB(setup[rng].diffvRng);
	   measRangeLSB = measRangeLSB * 1.2;      //  10k+50k devider before ADC
	   
	   inst()->setDiffVMRange(sig(), setup[rng].diffvRange);

	
	  if (withCalibration == true)
	  {	   
					// ----------------- clear offset/ gain calibration register of this range before recalibration
	   inst()->writeCalReg(module(), slot(), channelPDiff, VDiffOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(module(), slot(), channelPDiff, VDiffGain[setup[rng].calRegName], 0);

					//  ----------------   calibrate gain of one range  ---------------------- 
					
	   voltagePCH = setup[rng].voltageHigh;			// P-channel to +FS voltage
	   voltageNCH = 0;					        //   N-channel to 0V
					
	   inst()->setVForce(sig(channelPDiff), setup[rng].vRange, voltagePCH);
	   inst()->setVForce(sig(channelNDiff), 2.0 , voltageNCH);
						   	
											// check N-channel 0V with DMM
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
           inst()->setChannelToCalBus(module(), slot(), channelNDiff, On, On,  On, On, true);
	   setDMMVoltMode(0, 0, 1, waitDMMReady);
 	   inst()->setOGateHigh(sig(channelNDiff), On);
    	   wait(setup[rng].delayTime);
	   
	   measDMMNCH = vis16measDMM(waitDMMReady);
	   breakpoint(string("Meas N-Channel 0V with DMM") +  setup[rng].helptext, 5);
 	   inst()->setOGateHigh(sig(channelNDiff), Off);
           inst()->setChannelToCalBus(module(), slot(), channelNDiff, Off, Off, Off, Off,  true);
	   waitms(1);
	   
	   
											// check P-channel  with DMM
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
           inst()->setChannelToCalBus(module(), slot(), channelPDiff, On, On,  On, On, true);
	   setDMMVoltMode(voltagePCH, 0, 1, waitDMMReady);
	   inst()->setOGateHigh(sig(), On);			// open both channels
    	   wait(setup[rng].delayTime);
	   
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measPFS = triggerAndMeasure(sig(), 0.0, 0);
	   breakpoint(string("Meas P-Channel +FS diffVoltage with DMM and ADC; uncal mode") + setup[rng].helptext, 5);
	   
	   inst()->setVForce(sig(channelPDiff), setup[rng].vRange, -1*voltagePCH);
	   wait(setup[rng].delayTime);

	   measDMMNFS = vis16measDMM(waitDMMReady);
	   breakpoint(string("Meas P-Channel -FS diffVoltage with DMM and ADC; uncal mode") + setup[rng].helptext, 5);
	   measNFS = triggerAndMeasure(sig(), 0.0, 0);
	   inst()->setOGateHigh(sig(), Off);			// close both channels
 	   waitms(1);
	   

	   errorMeasGain =  (measPFS-measNFS) / (measDMMPFS-measDMMNFS);     // gain should be 1
	   errorMeasGain1 = (1.0-errorMeasGain) * 65536;
	   data = convert2twoComp_12bit(errorMeasGain1);
	   										// write gain Data in FPGA  
	   inst()->writeCalReg(module(), slot(), channelPDiff, VDiffGain[setup[rng].calRegName], data);   // range
	   
	   
					//  ---------------- Uncal  calibrate offset of one range  ---------------------- 
					// P-Channel program to 0V
					// N-Channel ist already programmed to 0V and measured
					
	   inst()->setVForce(sig(channelPDiff), 2.0, 0.0);
	   setDMMVoltMode(0.01 , 0, 1, waitDMMReady);  //  use small DMM range
	   inst()->setOGateHigh(sig(), On);			// open force/sense to short sense lines over calbus
    	   wait(setup[rng].delayTime);
	   measDMMPOffset = vis16measDMM(waitDMMReady);
   	   breakpoint(string("Meas P-Channel 0V with DMM; 0V diffVoltage ADC; gain calibrated") + setup[rng].helptext, 5);
	   measOffset  =  triggerAndMeasure(sig(), 0.0, 0);
	   measOffset  =  measOffset - (measDMMPOffset - measDMMNCH);
	   
	   errorOffset  =  measOffset /  measRangeLSB;
	   data = convert2twoComp_15bit(errorOffset);	   
	   										// write offset Data in FPGA  
	   inst()->writeCalReg(module(), slot(), channelPDiff, VDiffOffset[setup[rng].calRegName], data);   // range

								// error,   unit,  fsr,   lowLim,  upLim,  text

																				 
checkAndDispCalError("",measPFS - (measDMMPFS-measDMMNCH), " V", 2*setup[rng].diffvRange,  
					-(2*setup[rng].diffvRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].diffvRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				 "Uncal +FS DiffVoltage ", setup[rng].helptext);
checkAndDispCalError("",measNFS  - (measDMMNFS-measDMMNCH), " V", 2*setup[rng].diffvRange, 
					-(2*setup[rng].diffvRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].diffvRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				 "Uncal -FS DiffVoltage ", setup[rng].helptext);
checkAndDispCalError("",measOffset, " V", 2*setup[rng].diffvRange, 
					-(2*setup[rng].diffvRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].diffvRange*setup[rng].limitBeforePer/100+setup[rng].limitAfterOffset), 
																				 "Uncal Offset DiffVoltage ", setup[rng].helptext);

						// check chalibration  

	   measOffset  =  triggerAndMeasure(sig(), 0.0, 0);
	   measOffset  =  measOffset - (measDMMPOffset - measDMMNCH);
	   inst()->setOGateHigh(sig(), Off);		//	open both channels
	   waitms(3);
	   
	   										// check  FS Voltage   P-Channel high, N-Channel low
	   
 	   inst()->setVForce(sig(channelPDiff), setup[rng].vRange, voltagePCH);
	   inst()->setVForce(sig(channelNDiff), 2.0 , voltageNCH);
 		   											
											// check N-channel 0V with DMM
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
	   inst()->setChannelToCalBus(module(), slot(), channelPDiff, Off, Off, Off, Off, true);   
  	   waitms(1);

           inst()->setChannelToCalBus(module(), slot(), channelNDiff, On, On,  On, On, true);
	   setDMMVoltMode(0, 0, 1, waitDMMReady);
 	   inst()->setOGateHigh(sig(channelNDiff), On);
    	   wait(setup[rng].delayTime);
	   
	   measDMMNCH = vis16measDMM(waitDMMReady);
	   breakpoint(string("Remeas N-Channel 0V with DMM") + setup[rng].helptext, 5);
 	   inst()->setOGateHigh(sig(channelNDiff), Off);
           inst()->setChannelToCalBus(module(), slot(), channelNDiff, Off, Off, Off, Off,  true);
	   
											// check P-channel  with DMM
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
           inst()->setChannelToCalBus(module(), slot(), channelPDiff, On, On,  On, On, true);
	   setDMMVoltMode(voltagePCH, 0, 1, waitDMMReady);
	   inst()->setOGateHigh(sig(), On);		//	open both channels
    	   wait(setup[rng].delayTime);
	   
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   breakpoint(string("Meas P-Channel +FS diffVoltage with DMM and ADC; cal mode") + setup[rng].helptext, 5);
	   measPFS = triggerAndMeasure(sig(), 0.0, 0);
	   measPFS  =  measPFS - (measDMMPFS - measDMMNCH);  // norm to input voltage
	   	   	   
	   inst()->setVForce(sig(channelPDiff), setup[rng].vRange, -1*voltagePCH);
	   wait(setup[rng].delayTime);

	   measDMMNFS = vis16measDMM(waitDMMReady);
	   breakpoint(string("Meas P-Channel -FS diffVoltage with DMM and ADC; cal mode") + setup[rng].helptext, 5);
	   measNFS = triggerAndMeasure(sig(), 0.0, 0);
	   measNFS  =  measNFS - (measDMMNFS - measDMMNCH);  // norm to input voltage
	   
	   inst()->setOGateHigh(sig(), Off);			// close both channels
	   inst()->setChannelToCalBus(module(), slot(), channelPDiff, Off, Off, Off, Off,  true);



	// display calibrated values
																				 
checkAndDispCalError("",measPFS, " V", 2*setup[rng].diffvRange, 
					-(2*setup[rng].diffvRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					(2*setup[rng].diffvRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				 "Cal +FS DiffVoltage ", setup[rng].helptext);
checkAndDispCalError("",measNFS, " V", 2*setup[rng].diffvRange, 
					-(2*setup[rng].diffvRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					(2*setup[rng].diffvRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				 "Cal -FS DiffVoltage ", setup[rng].helptext);
checkAndDispCalError("",measOffset, " V", 2*setup[rng].diffvRange, 
					-(2*setup[rng].diffvRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					(2*setup[rng].diffvRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				 "Cal Offset DiffVoltage ", setup[rng].helptext);

	   
	}     //  withCalibration

	}	// for rng


	if (withCalibration == true)		// and pass calibration !!!
	     {
		 inst()->storeCalValues(module(), slot(), ALL_VIS16_CH);
     		}
	
 	dispString("");

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

   	inst()->unlinkFS(sig());
	setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(module(), slot(), StLoadNone);     
   	inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
  	inst()->setAGNDToCalBus(module(), slot(), false, false);
	waitms(1);
	
   return result();
   
}




//  ***************************************************************************
//  ***************************************************************************
//  I-Range Calibration
//
//  run calibration of al I-Ranges  in Force and Measurement with ADC  
//  
//  ***************************************************************************
// testStart
class IRangeCalibration : public VIS16Test
{
   public:
      IRangeCalibration()
        : VIS16Test(30, "IRangeCalibration") {};

      virtual bool test();
};


static IRangeCalibration testIRangeCalibration;


bool IRangeCalibration::test()
{

//    enum CSCVIS16IRange {I300n, I3u, I300u, I3m, I30m, I300m, I100m};
//   enum CSCVIS16StCalLoad {StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M};
//    const int CalRange300nA = 0;


   const   double 	iOffsetForce   = 0.03;			// value factor of FS value for offset current measurement

   struct  setup_t   { CSCVIS16IRange	    iRng;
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
				char*			   helptext;
				};
				     
				     			// vRange, voltage, delay, load,  adr,  limit,  limitrange  
    const  setup_t   setup[]  =   {  
		{I300n,  300e-9,  298e-9,	0.0,	500e-3,	St10M,	CalRange300nA,    3.0,    0,
														0.2,	3e-9,
														3.0,	0,
														0.2,	3e-9,
														"300nA Calibration"		},
																
		{I3u,  	3e-6,	2.98e-6, 	0.0,			100e-3,	St1M,	CalRange3uA,    3.0,    0,
														0.05,	3e-9,
														3.0,	0,
														0.05,	3e-9,
														"3uA Calibration"		},
																
																
		{I300u,  	300e-6, 298e-6,	0.0,	100e-3,	St10K,	CalRange300uA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														"300uA Calibration"		},
																
		{I3m,  	3e-3, 	2.98e-3, 	0.0,		20e-3,	St1K,	CalRange3mA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														"3mA Calibration"		},
																
		{I30m,  30e-3, 	29.8e-3, 	0.0,		20e-3,	St100R,	CalRange30mA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														"30mA Calibration"		},
																
		{I300m,  300e-3, 298e-3, 	0.0,		20e-3,	St10R,	CalRange300mA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														"300mA Calibration"		},
		};	
																	
	    // force setups
     bool	 	  withCalibration = true;  	// set false for calibration check only   !!!!!

    double 		vRange = 6.0;
    double 		voltage = 6.0;
    CSCVIS16Timing  slewRate = Fast;
    CSCVIS16Timing  settlingTime = Fast;

    // measure setups 
    double		measFilter	= 5000;		
    //long		sampleCount  = 1000;		
    double		sampleFreq  = 100000;		// in kHz
    long		periods	= 3;
    //double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation
    double  waitDMMReady = 0;
    int	rng ;
    double rangeFS,  measRangeFS, current, iRange, load;
    // double rangeLSB; 
    double  measDMMNFS,  measDMMPFS, measDMMNLC, measDMMPLC;
    double  measDMMPOffset,  measDMMNOffset;
    double measPOffset, measNOffset,  measNFS,  measPFS;
    double errorPGain,  errorNGain;
    double errorPGain1, errorNGain1;
    double errorPOffset, errorNOffset;
    // double  errorPOffset1,  errorNOffset1;
    double  errorMeasOffset, errorMeasGain,   errorMeasGain1;
    UINT32  data;

    dispChannel(channel(),"");
    if (withCalibration == true) 
	    dispString("Test:   I-Range Force and Measurement Calibration");
    else
	    dispString("Test:   I-Range Force and Measurement Calibration Check");
    dispString("=====================================================================");

   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(module(), slot(), ALL_VIS16_CH);
   inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
   // cout << "Calibration values after reset and load:" << endl;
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
  	inst()->setAGNDToCalBus(module(), slot(), true, true);
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   	inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
		
	
 	for ( rng = 0; rng < 6 ; rng++ )			// test all 6 current ranges
	{
		 inst()->setCalibrationLoads(module(), slot(),setup[rng].load );      // select load
	   load = getResistorValue(setup[rng].load );		// get exact resistor value
		
	   rangeFS = inst()->getIRangeValue(setup[rng].iRng);		// full scale of range 
	   measRangeFS = rangeFS  * (1.0 * ((2.5*11.5)/(4.0 * 7.1)) );
	   

	  if (withCalibration == true)
	  {	   
					// ----------------- clear offset/ gain calibration register of this range before recalibration
	   inst()->writeCalReg(module(), slot(), channel(), ClampPOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(module(), slot(), channel(), ClampNOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(module(), slot(), channel(), ClampPGain[setup[rng].calRegName], 0);
	   inst()->writeCalReg(module(), slot(), channel(), ClampNGain[setup[rng].calRegName], 0);
	   inst()->writeCalReg(module(), slot(), channel(), IMeasOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(module(), slot(), channel(), IMeasGain[setup[rng].calRegName], 0);

					//  ----------------   calibrate force gain of one range  ---------------------- 
	   current = setup[rng].current;				//  +FS current
	   iRange   = setup[rng].iRange;				// current range
	   setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS

	   inst()->setVForce(sig(), vRange, voltage);
	   inst()->setIClamp(sig(), iRange, current, -1*current);
   	   inst()->setVIGates(sig(), On, On);
   	   wait(setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load ;


	   inst()->setVForce(sig(), vRange, -1*voltage);		// -FS current 
   	   wait(2*setup[rng].delayTime);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load ;

	   setDMMVoltMode(0.1 , 0, 1, waitDMMReady);  			// max expected voltage at  nearly 0

												// -low current
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   wait(setup[rng].delayTime);
	   measDMMNLC = vis16measDMM(waitDMMReady);		
	   measDMMNLC = measDMMNLC /  load ;
												// +low current
	   inst()->setVForce(sig(), vRange, voltage);
   	   wait(setup[rng].delayTime);
	   measDMMPLC = vis16measDMM(waitDMMReady);
	   measDMMPLC = measDMMPLC /  load ;

	   errorPGain =  (measDMMPFS-measDMMPLC) / (current - (current * iOffsetForce));     // gain 
	   errorNGain =  (measDMMNFS-measDMMNLC) / ((-1*current) - (-1*current * iOffsetForce));     // gain 

	   errorPGain1 = (1.0-errorPGain) * 65536;
	   data = convert2twoComp_12bit(errorPGain1);					// write gain Data in FPGA   
	   inst()->writeCalReg(module(), slot(), channel(), ClampPGain[setup[rng].calRegName], data);
	   
	   errorNGain1 = (1.0-errorNGain) * 65536;
	   data = convert2twoComp_12bit(errorNGain1);					// write gain Data in FPGA   
	   inst()->writeCalReg(module(), slot(), channel(), ClampNGain[setup[rng].calRegName], data);


					//  ----------------   calibrate force offset of one range  ---------------------- 
	
												// + low current , gain calibrated
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   wait(setup[rng].delayTime);
	   measDMMPOffset = vis16measDMM(waitDMMReady);
	   measDMMPOffset = measDMMPOffset /  load ;

	   inst()->setVForce(sig(), vRange, -1*voltage);	 // - low current, gain calibratied
   	   wait(setup[rng].delayTime);
	   measDMMNOffset = vis16measDMM(waitDMMReady);
	   measDMMNOffset = measDMMNOffset /  load ;
	
	   errorPOffset  =  ((current * iOffsetForce) - measDMMPOffset) /  rangeFS * 65536;
	   errorNOffset  =  -1*(-1*(current * iOffsetForce) - measDMMNOffset) /  rangeFS * 65536;
	   
	   
 	   data = convert2twoComp_15bit(errorPOffset);	   	// write offset Data in FPGA  
	   inst()->writeCalReg(module(), slot(), channel(), ClampPOffset[setup[rng].calRegName], data);
 	   data = convert2twoComp_15bit(errorNOffset);	   	// write offset Data in FPGA  
	   inst()->writeCalReg(module(), slot(), channel(), ClampNOffset[setup[rng].calRegName], data);

								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measDMMPFS, " A", 0, 
					setup[rng].current - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					setup[rng].current + (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				 "Uncal +FS Current ", setup[rng].helptext);
checkAndDispCalError("",measDMMPLC, " A", 0,  
					(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal +lowCurrent ", setup[rng].helptext);
checkAndDispCalError("",measDMMPOffset, " A", 0, 
					(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal +Offset Current ", setup[rng].helptext);
checkAndDispCalError("",measDMMNFS, " A", 0,  
					-setup[rng].current - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					-setup[rng].current + (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal -FS Current ", setup[rng].helptext);
checkAndDispCalError("",measDMMNLC, " A", 0,  
					-(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					-(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal -lowCurrent ", setup[rng].helptext);
checkAndDispCalError("",measDMMNOffset, " A", 0,  
					-(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					-(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal -Offset Current ", setup[rng].helptext);

checkAndDispCalError("",current-measDMMPFS, " A", 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal +FS Error", setup[rng].helptext);
checkAndDispCalError("",current * iOffsetForce - measDMMPLC, " A", 2*setup[rng].iRange, 
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal +LC Error", setup[rng].helptext);
checkAndDispCalError("",current * iOffsetForce - measDMMPOffset, " A", 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal +Offset Error", setup[rng].helptext);
checkAndDispCalError("",-current-measDMMNFS, " A", 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal -FS Error", setup[rng].helptext);
checkAndDispCalError("",-current * iOffsetForce - measDMMNLC, " A", 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal -LC Error", setup[rng].helptext);
checkAndDispCalError("",-current * iOffsetForce - measDMMNOffset, " A", 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal -Offset Error", setup[rng].helptext);

					// -------------  set current with calibration data and calibrate I-Measranges

	   setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS

	   inst()->setVForce(sig(), vRange, -1*voltage);		// -FS current 
	   inst()->setIClamp(sig(), iRange, current, -1*current);
//   	   inst()->setVIGates(sig(), On, On);
   	   wait(setup[rng].delayTime);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load ;
	   measNFS = triggerAndMeasure(sig(), 0.0, 0.0);

	   inst()->setVForce(sig(), vRange, voltage);				// +FS current 
   	   wait(2*setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load ;
	   measPFS = triggerAndMeasure(sig(), 0.0, 0.0);

	   errorMeasGain =  (measPFS-measNFS) / (measDMMPFS-measDMMNFS);     // gain should be 1
	   errorMeasGain1 = (1.0-errorMeasGain) * 65536;
	   data = convert2twoComp_12bit(errorMeasGain1);
	   										// write gain Data in FPGA  
	   inst()->writeCalReg(module(), slot(), channel(), IMeasGain[setup[rng].calRegName], data);


									// calibrate offset of ADC
	   setDMMVoltMode((current * iOffsetForce) , 0, 1, waitDMMReady);  	// max expected voltage at  nearly 0
												
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   wait(setup[rng].delayTime);							// +low current   - offset 
	   measDMMPOffset = vis16measDMM(waitDMMReady);
	   measDMMPOffset = measDMMPOffset /  load ;
	   measPOffset = triggerAndMeasure(sig(), 0.0, 0.0);
	   errorMeasOffset  =  -1*(measDMMPOffset - measPOffset) /  measRangeFS * 32768;
	   data = convert2twoComp_15bit(errorMeasOffset);
	   
	   										// write offset Data in FPGA   
	   inst()->writeCalReg(module(), slot(), channel(), IMeasOffset[setup[rng].calRegName], data);

	   								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measPFS, " A", 0, 
					measDMMPFS - (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					measDMMPFS + (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal +FS ADC Current", setup[rng].helptext);
checkAndDispCalError("",measNFS, " A", 0, 
					measDMMNFS - (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					measDMMNFS + (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal -FS ADC Voltage", setup[rng].helptext);
checkAndDispCalError("",measPOffset, " A", 0,  
					measDMMPOffset - (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					measDMMPOffset + (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal Offset ADC Voltage", setup[rng].helptext);
checkAndDispCalError("",measDMMPFS-measPFS, " A", 2*setup[rng].iRange, 
					-(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal +FS ADC Error", setup[rng].helptext);
checkAndDispCalError("",measDMMNFS-measNFS, " A", 2*setup[rng].iRange, 
					-(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal -FS ADC Error", setup[rng].helptext);
checkAndDispCalError("",measDMMPOffset-measPOffset, " A", 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal Offset ADC Error", setup[rng].helptext);

	}     //  withCalibration

					// -------------  set current  with calibration data, recheck calibration

	   							// check offsets, as basic programmed, DMM is in 100mV range

												// + low current , gain calibrated
	   inst()->setVForce(sig(), vRange, voltage);	 //    low current, gain calibratied = offset checkpoint
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   wait(setup[rng].delayTime);
	   measDMMPOffset = vis16measDMM(waitDMMReady);
	   measDMMPOffset = measDMMPOffset /  load;
	   measPOffset = triggerAndMeasure(sig(), 0.0, 0.0);
	   
	   inst()->setVForce(sig(), vRange, -1*voltage);	 // - low current, gain calibratied
   	   wait(setup[rng].delayTime);
	   measDMMNOffset = vis16measDMM(waitDMMReady);
	   measDMMNOffset = measDMMNOffset /  load;
	   measNOffset = triggerAndMeasure(sig(), 0.0, 0.0);

	   							// check Full Scales, as basic programmed
	   setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS

	   inst()->setIClamp(sig(), iRange, current, -1*current);	// check -FS
   	   inst()->setVIGates(sig(), On, On);
   	   wait(setup[rng].delayTime);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load;
	   measNFS = triggerAndMeasure(sig(), 0.0, 0.0);

	   inst()->setVForce(sig(), vRange, voltage);		//  check +FS current 
   	   wait(2*setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load;
	   measPFS = triggerAndMeasure(sig(), 0.0, 0.0);
	

	inst()->setVIGates(sig(), Off, Off);

								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measDMMPFS, " A", 0, 
					setup[rng].current - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					setup[rng].current + (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				 "Cal +FS Current ", setup[rng].helptext);
checkAndDispCalError("",measDMMPOffset, " A", 0, 
					(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				"Cal +Offset Current ", setup[rng].helptext);
checkAndDispCalError("",measDMMNFS, " A", 0,  
					-setup[rng].current - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					-setup[rng].current + (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				"Cal -FS Current ", setup[rng].helptext);
checkAndDispCalError("",measDMMNOffset, " A", 0,  
					-(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					-(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				"Cal -Offset Current ", setup[rng].helptext);
			
			
checkAndDispCalError("",current-measDMMPFS, " A", 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					 (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																					"Cal +FS Error", setup[rng].helptext);
checkAndDispCalError("",current * iOffsetForce - measDMMPOffset, " A", 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				"Cal +Offset Error", setup[rng].helptext);
checkAndDispCalError("",-current-measDMMNFS, " A", 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					 (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																					"Cal -FS Error", setup[rng].helptext);
checkAndDispCalError("",-current * iOffsetForce - measDMMNOffset, " A", 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																					"Cal -Offset Error", setup[rng].helptext);
	

checkAndDispCalError("",measPFS, " A", 0, 
					measDMMPFS - (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
					measDMMPFS + (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
																			"Cal +FS ADC Current", setup[rng].helptext);
checkAndDispCalError("",measNFS, " A", 0, 
					measDMMNFS - (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
					measDMMNFS + (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
																			"Cal -FS ADC Voltage", setup[rng].helptext);
checkAndDispCalError("",measPOffset, " A", 0,  
					measDMMPOffset - (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
					measDMMPOffset + (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
																			"Cal Offset ADC Voltage", setup[rng].helptext);
checkAndDispCalError("",measDMMPFS-measPFS, " A", 2*setup[rng].iRange, 
					-(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
																			"Cal +FS ADC Error", setup[rng].helptext);
checkAndDispCalError("",measDMMNFS-measNFS, " A", 2*setup[rng].iRange, 
					-(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
																			"Cal -FS ADC Error", setup[rng].helptext);
checkAndDispCalError("",measDMMPOffset-measPOffset, " A", 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
																			"Cal Offset ADC Error", setup[rng].helptext);
	}	// for rng


	  if (withCalibration == true)		// and pass calibration !!!
	     {
		 inst()->storeCalValues(module(), slot(), ALL_VIS16_CH);
		}
	
 	dispString("");

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

   	inst()->unlinkFS(sig());
	setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(module(), slot(), StLoadNone);     
   	inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
  	inst()->setAGNDToCalBus(module(), slot(), false, false);
	waitms(1);
	
   return result();
}



//  ***************************************************************************
//  ***************************************************************************
//  I-Range Calibration
//
//  run calibration of al I-Ranges  in Force and Measurement with ADC  
//  
//  ***************************************************************************
// testStart
class IRangeCalibrationInt : public VIS16Test
{
   public:
      IRangeCalibrationInt()
        : VIS16Test(40, "IRangeCalibration Internal") {};

      virtual bool test();
};


static IRangeCalibrationInt testIRangeCalibrationInt;


bool IRangeCalibrationInt::test()
{

   const   double 	iOffsetForce   = 0.03;			// value factor of FS value for offset current measurement

   struct  setup_t   { CSCVIS16IRange	    iRng;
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
				char*			   helptext;
				};
				     
				     			// vRange, voltage, delay, load,  adr,  limit,  limitrange  
    const  setup_t   setup[]  =   {  
		{I300n,  300e-9,  298e-9,	0.0,	500e-3,	St10M,	CalRange300nA,    3.0,    0,
														0.05,	1e-9,
														3.0,	0,
														0.05,	1e-9,
														"300nA Calibration"		},
																
		{I3u,  	3e-6,	2.98e-6, 	0.0,			100e-3,	St1M,	CalRange3uA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														"3uA Calibration"		},
																
																
		{I300u,  	300e-6, 298e-6,	0.0,	100e-3,	St10K,	CalRange300uA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														"300uA Calibration"		},
																
		{I3m,  	3e-3, 	2.98e-3, 	0.0,		20e-3,	St1K,	CalRange3mA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														"3mA Calibration"		},
																
		{I30m,  30e-3, 	29.8e-3, 	0.0,		20e-3,	St100R,	CalRange30mA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														"30mA Calibration"		},
																
		{I300m,  300e-3, 298e-3, 	0.0,		20e-3,	St10R,	CalRange300mA,    3.0,    0,
														0.05,	0,
														3.0,	0,
														0.05,	0,
														"300mA Calibration"		},
		};	
																	
	    // force setups
     bool	 	  withCalibration = true;  	// set false for calibration check only   !!!!!

    double 		vRange = 6.0;
    double 		voltage = 6.0;
    CSCVIS16Timing  slewRate = Fast;
    CSCVIS16Timing  settlingTime = Fast;

    // measure setups 
    double		measFilter	= 5000;		
    //long		sampleCount  = 1000;		
    double		sampleFreq  = 100000;		// in kHz
    long		periods	= 3;
    //double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation
    double  waitDMMReady = 0;
    int	rng ;
    double rangeFS,  measRangeFS, current, iRange, load;
    // double rangeLSB; 
    double  measDMMNFS,  measDMMPFS, measDMMNLC, measDMMPLC;
    double  measDMMPOffset,  measDMMNOffset;
    double measPOffset, measNOffset,  measNFS,  measPFS;
    double errorPGain,  errorNGain;
    double errorPGain1, errorNGain1;
    double errorPOffset, errorNOffset;
    // double  errorPOffset1,  errorNOffset1;
    double  errorMeasOffset, errorMeasGain,   errorMeasGain1;
    UINT32  data;

    dispChannel(channel(),"");
    if (withCalibration == true) 
	    dispString("Test:   I-Range Force and Measurement Calibration");
    else
	    dispString("Test:   I-Range Force and Measurement Calibration Check");
    dispString("=====================================================================");

   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(module(), slot(), ALL_VIS16_CH);
   inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
   // cout << "Calibration values after reset and load:" << endl;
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
  	inst()->setAGNDToCalBus(module(), slot(), true, true);
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   	inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
		
	
 	for ( rng = 0; rng < 6 ; rng++ )			// test all 6 current ranges
	{
		 inst()->setCalibrationLoads(module(), slot(),setup[rng].load );      // select load
	   load = getResistorValue(setup[rng].load );		// get exact resistor value
		
	   rangeFS = inst()->getIRangeValue(setup[rng].iRng);		// full scale of range 
	   measRangeFS = rangeFS  * (1.0 * ((2.5*11.5)/(4.0 * 7.1)) );
	   

	  if (withCalibration == true)
	  {	   
					// ----------------- clear offset/ gain calibration register of this range before recalibration
	   inst()->writeCalReg(module(), slot(), channel(), ClampPOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(module(), slot(), channel(), ClampNOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(module(), slot(), channel(), ClampPGain[setup[rng].calRegName], 0);
	   inst()->writeCalReg(module(), slot(), channel(), ClampNGain[setup[rng].calRegName], 0);
	   inst()->writeCalReg(module(), slot(), channel(), IMeasOffset[setup[rng].calRegName], 0);
	   inst()->writeCalReg(module(), slot(), channel(), IMeasGain[setup[rng].calRegName], 0);

					//  ----------------   calibrate force gain of one range  ---------------------- 
	   current = setup[rng].current;				//  +FS current
	   iRange   = setup[rng].iRange;				// current range
	   setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS

	   inst()->setVForce(sig(), vRange, voltage);
	   inst()->setIClamp(sig(), iRange, current, -1*current);
   	   inst()->setVIGates(sig(), On, On);
   	   wait(setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load ;


	   inst()->setVForce(sig(), vRange, -1*voltage);		// -FS current 
   	   wait(2*setup[rng].delayTime);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load ;

	   setDMMVoltMode(0.1 , 0, 1, waitDMMReady);  			// max expected voltage at  nearly 0

												// -low current
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   wait(setup[rng].delayTime);
	   measDMMNLC = vis16measDMM(waitDMMReady);		
	   measDMMNLC = measDMMNLC /  load ;
												// +low current
	   inst()->setVForce(sig(), vRange, voltage);
   	   wait(setup[rng].delayTime);
	   measDMMPLC = vis16measDMM(waitDMMReady);
	   measDMMPLC = measDMMPLC /  load ;

	   errorPGain =  (measDMMPFS-measDMMPLC) / (current - (current * iOffsetForce));     // gain 
	   errorNGain =  (measDMMNFS-measDMMNLC) / ((-1*current) - (-1*current * iOffsetForce));     // gain 

	   errorPGain1 = (1.0-errorPGain) * 65536;
	   data = convert2twoComp_12bit(errorPGain1);					// write gain Data in FPGA   
	   inst()->writeCalReg(module(), slot(), channel(), ClampPGain[setup[rng].calRegName], data);
	   
	   errorNGain1 = (1.0-errorNGain) * 65536;
	   data = convert2twoComp_12bit(errorNGain1);					// write gain Data in FPGA   
	   inst()->writeCalReg(module(), slot(), channel(), ClampNGain[setup[rng].calRegName], data);


					//  ----------------   calibrate force offset of one range  ---------------------- 
	
												// + low current , gain calibrated
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   wait(setup[rng].delayTime);
	   measDMMPOffset = vis16measDMM(waitDMMReady);
	   measDMMPOffset = measDMMPOffset /  load ;

	   inst()->setVForce(sig(), vRange, -1*voltage);	 // - low current, gain calibratied
   	   wait(setup[rng].delayTime);
	   measDMMNOffset = vis16measDMM(waitDMMReady);
	   measDMMNOffset = measDMMNOffset /  load ;
	
	   errorPOffset  =  ((current * iOffsetForce) - measDMMPOffset) /  rangeFS * 65536;
	   errorNOffset  =  -1*(-1*(current * iOffsetForce) - measDMMNOffset) /  rangeFS * 65536;
	   
	   
 	   data = convert2twoComp_15bit(errorPOffset);	   	// write offset Data in FPGA  
	   inst()->writeCalReg(module(), slot(), channel(), ClampPOffset[setup[rng].calRegName], data);
 	   data = convert2twoComp_15bit(errorNOffset);	   	// write offset Data in FPGA  
	   inst()->writeCalReg(module(), slot(), channel(), ClampNOffset[setup[rng].calRegName], data);

								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measDMMPFS, " A", 0, 
					setup[rng].current - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					setup[rng].current + (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				 "Uncal +FS Current ", setup[rng].helptext);
checkAndDispCalError("",measDMMPLC, " A", 0,  
					(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal +lowCurrent ", setup[rng].helptext);
checkAndDispCalError("",measDMMPOffset, " A", 0, 
					(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal +Offset Current ", setup[rng].helptext);
checkAndDispCalError("",measDMMNFS, " A", 0,  
					-setup[rng].current - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					-setup[rng].current + (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal -FS Current ", setup[rng].helptext);
checkAndDispCalError("",measDMMNLC, " A", 0,  
					-(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					-(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal -lowCurrent ", setup[rng].helptext);
checkAndDispCalError("",measDMMNOffset, " A", 0,  
					-(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					-(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal -Offset Current ", setup[rng].helptext);

checkAndDispCalError("",current-measDMMPFS, " A", 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal +FS Error", setup[rng].helptext);
checkAndDispCalError("",current * iOffsetForce - measDMMPLC, " A", 2*setup[rng].iRange, 
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal +LC Error", setup[rng].helptext);
checkAndDispCalError("",current * iOffsetForce - measDMMPOffset, " A", 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																				"Uncal +Offset Error", setup[rng].helptext);
checkAndDispCalError("",-current-measDMMNFS, " A", 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					 (2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal -FS Error", setup[rng].helptext);
checkAndDispCalError("",-current * iOffsetForce - measDMMNLC, " A", 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal -LC Error", setup[rng].helptext);
checkAndDispCalError("",-current * iOffsetForce - measDMMNOffset, " A", 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitBeforePer/100+setup[rng].limitBeforeOffset), 
																					"Uncal -Offset Error", setup[rng].helptext);

					// -------------  set current with calibration data and calibrate I-Measranges

	   setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS

	   inst()->setVForce(sig(), vRange, -1*voltage);		// -FS current 
	   inst()->setIClamp(sig(), iRange, current, -1*current);
//   	   inst()->setVIGates(sig(), On, On);
   	   wait(setup[rng].delayTime);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load ;
	   measNFS = triggerAndMeasure(sig(), 0.0, 0.0);

	   inst()->setVForce(sig(), vRange, voltage);				// +FS current 
   	   wait(2*setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load ;
	   measPFS = triggerAndMeasure(sig(), 0.0, 0.0);

	   errorMeasGain =  (measPFS-measNFS) / (measDMMPFS-measDMMNFS);     // gain should be 1
	   errorMeasGain1 = (1.0-errorMeasGain) * 65536;
	   data = convert2twoComp_12bit(errorMeasGain1);
	   										// write gain Data in FPGA  
	   inst()->writeCalReg(module(), slot(), channel(), IMeasGain[setup[rng].calRegName], data);


									// calibrate offset of ADC
	   setDMMVoltMode((current * iOffsetForce) , 0, 1, waitDMMReady);  	// max expected voltage at  nearly 0
												
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   wait(setup[rng].delayTime);							// +low current   - offset 
	   measDMMPOffset = vis16measDMM(waitDMMReady);
	   measDMMPOffset = measDMMPOffset /  load ;
	   measPOffset = triggerAndMeasure(sig(), 0.0, 0.0);
	   errorMeasOffset  =  -1*(measDMMPOffset - measPOffset) /  measRangeFS * 32768;
	   data = convert2twoComp_15bit(errorMeasOffset);
	   
	   										// write offset Data in FPGA   
	   inst()->writeCalReg(module(), slot(), channel(), IMeasOffset[setup[rng].calRegName], data);

	   								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measPFS, " A", 0, 
					measDMMPFS - (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					measDMMPFS + (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal +FS ADC Current", setup[rng].helptext);
checkAndDispCalError("",measNFS, " A", 0, 
					measDMMNFS - (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					measDMMNFS + (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal -FS ADC Voltage", setup[rng].helptext);
checkAndDispCalError("",measPOffset, " A", 0,  
					measDMMPOffset - (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					measDMMPOffset + (2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal Offset ADC Voltage", setup[rng].helptext);
checkAndDispCalError("",measDMMPFS-measPFS, " A", 2*setup[rng].iRange, 
					-(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal +FS ADC Error", setup[rng].helptext);
checkAndDispCalError("",measDMMNFS-measNFS, " A", 2*setup[rng].iRange, 
					-(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal -FS ADC Error", setup[rng].helptext);
checkAndDispCalError("",measDMMPOffset-measPOffset, " A", 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasBeforePer/100+setup[rng].limitMeasBeforeOffset), 
																			"Uncal Offset ADC Error", setup[rng].helptext);

	}     //  withCalibration

					// -------------  set current  with calibration data, recheck calibration

	   							// check offsets, as basic programmed, DMM is in 100mV range

												// + low current , gain calibrated
	   inst()->setVForce(sig(), vRange, voltage);	 //    low current, gain calibratied = offset checkpoint
	   inst()->setIClamp(sig(), iRange, current * iOffsetForce, -1*current*iOffsetForce);
   	   wait(setup[rng].delayTime);
	   measDMMPOffset = vis16measDMM(waitDMMReady);
	   measDMMPOffset = measDMMPOffset /  load;
	   measPOffset = triggerAndMeasure(sig(), 0.0, 0.0);
	   
	   inst()->setVForce(sig(), vRange, -1*voltage);	 // - low current, gain calibratied
   	   wait(setup[rng].delayTime);
	   measDMMNOffset = vis16measDMM(waitDMMReady);
	   measDMMNOffset = measDMMNOffset /  load;
	   measNOffset = triggerAndMeasure(sig(), 0.0, 0.0);

	   							// check Full Scales, as basic programmed
	   setDMMVoltMode(6.0 , 0, 1, waitDMMReady);  			// max expected voltage at  +-FS

	   inst()->setIClamp(sig(), iRange, current, -1*current);	// check -FS
   	   inst()->setVIGates(sig(), On, On);
   	   wait(setup[rng].delayTime);
	   measDMMNFS = vis16measDMM(waitDMMReady);
	   measDMMNFS = measDMMNFS /  load;
	   measNFS = triggerAndMeasure(sig(), 0.0, 0.0);

	   inst()->setVForce(sig(), vRange, voltage);		//  check +FS current 
   	   wait(2*setup[rng].delayTime);
	   measDMMPFS = vis16measDMM(waitDMMReady);
	   measDMMPFS = measDMMPFS /  load;
	   measPFS = triggerAndMeasure(sig(), 0.0, 0.0);
	

	inst()->setVIGates(sig(), Off, Off);

								// error,   unit,  fsr,   lowLim,  upLim,  text
checkAndDispCalError("",measDMMPFS, " A", 0, 
					setup[rng].current - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					setup[rng].current + (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				 "Cal +FS Current ", setup[rng].helptext);
checkAndDispCalError("",measDMMPOffset, " A", 0, 
					(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				"Cal +Offset Current ", setup[rng].helptext);
checkAndDispCalError("",measDMMNFS, " A", 0,  
					-setup[rng].current - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					-setup[rng].current + (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				"Cal -FS Current ", setup[rng].helptext);
checkAndDispCalError("",measDMMNOffset, " A", 0,  
					-(setup[rng].current  * iOffsetForce) - (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					-(setup[rng].current  * iOffsetForce)+ (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				"Cal -Offset Current ", setup[rng].helptext);
			
			
checkAndDispCalError("",current-measDMMPFS, " A", 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					 (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																					"Cal +FS Error", setup[rng].helptext);
checkAndDispCalError("",current * iOffsetForce - measDMMPOffset, " A", 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																				"Cal +Offset Error", setup[rng].helptext);
checkAndDispCalError("",-current-measDMMNFS, " A", 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					 (2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																					"Cal -FS Error", setup[rng].helptext);
checkAndDispCalError("",-current * iOffsetForce - measDMMNOffset, " A", 2*setup[rng].iRange,  
					 -(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset),   
					(2*setup[rng].iRange*setup[rng].limitAfterPer/100+setup[rng].limitAfterOffset), 
																					"Cal -Offset Error", setup[rng].helptext);
	

checkAndDispCalError("",measPFS, " A", 0, 
					measDMMPFS - (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
					measDMMPFS + (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
																			"Cal +FS ADC Current", setup[rng].helptext);
checkAndDispCalError("",measNFS, " A", 0, 
					measDMMNFS - (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
					measDMMNFS + (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
																			"Cal -FS ADC Voltage", setup[rng].helptext);
checkAndDispCalError("",measPOffset, " A", 0,  
					measDMMPOffset - (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
					measDMMPOffset + (2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
																			"Cal Offset ADC Voltage", setup[rng].helptext);
checkAndDispCalError("",measDMMPFS-measPFS, " A", 2*setup[rng].iRange, 
					-(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
																			"Cal +FS ADC Error", setup[rng].helptext);
checkAndDispCalError("",measDMMNFS-measNFS, " A", 2*setup[rng].iRange, 
					-(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
																			"Cal -FS ADC Error", setup[rng].helptext);
checkAndDispCalError("",measDMMPOffset-measPOffset, " A", 2*setup[rng].iRange,  
					-(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset),   
					(2*setup[rng].iRange*setup[rng].limitMeasAfterPer/100+setup[rng].limitMeasAfterOffset), 
																			"Cal Offset ADC Error", setup[rng].helptext);
	}	// for rng


	  if (withCalibration == true)		// and pass calibration !!!
	     {
		 inst()->storeCalValues(module(), slot(), ALL_VIS16_CH);
		}
	
 	dispString("");

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

   	inst()->unlinkFS(sig());
	setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(module(), slot(), StLoadNone);     
   	inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
  	inst()->setAGNDToCalBus(module(), slot(), false, false);
	waitms(1);
	
   return result();
}






//  ***************************************************************************
//  ***************************************************************************
//  CMRR  Current Measurement  Calibration
//
//  run calibration of cmmr test
//
//  measure current at open load at +60V and -60V
//  adjust CMMR register that delta current is 0 
//  ***************************************************************************
// testStart
class CMMRICalibration : public VIS16Test
{
   public:
      CMMRICalibration()
        : VIS16Test(32, "CMMR Currentmeas Calibration") {};

      virtual bool test();
};

static CMMRICalibration testCMMRICalibration;


bool CMMRICalibration::test()
{
     bool	 	  withCalibration = true;  	// set false for calibration check only   !!!!!

     const  UINT32   cmmr_reg[]  =   {  0x80,  0xC0, 0xA0, 0x90, 0x88, 0x84, 0x82, 0x81 };
  
    double		vRange = 60;
    double		voltage = 60;
    double 		iRange = 0.030;
    double 		pClamp = 0.025;
    double		nClamp = -0.025;
    CSCVIS16Timing  slewRate = Fast;
    CSCVIS16Timing  settlingTime = Fast;
    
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
    double errorMeasCMMR,  measOffset, measNFS,  measPFS, lastErrorMeasCMMR;  
     UINT32  data, lastDataCMMR, oldCurrentCMMR;


   dispChannel(channel(),"");
    if (withCalibration == true) 
	    dispString("Test:   Current Measurement CMMR Calibration");
    else
	    dispString("Test:   Current Measurement CMMR Calibration Check");
    dispString("=====================================================================");

   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(module(), slot(), ALL_VIS16_CH);
   inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
   // cout << "Calibration values after reset and load:" << endl;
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

	inst()->readCalReg(module(), slot(), channel(), CurrentCMRR, oldCurrentCMMR);

	if (withCalibration == true) {
	  	lastDataCMMR = cmmr_reg[0];			// set to start value
	      	inst()->writeCalReg(module(), slot(), channel(), CurrentCMRR, lastDataCMMR);		
 		}

	 // -------   measure offset and first error
	 inst()->setVForce(sig(), vRange, 0);		
	 measOffset = triggerAndMeasure(sig(), 0.0, 0);

	 inst()->setVForce(sig(), vRange, voltage);		// 
	 measPFS = triggerAndMeasure(sig(), 0.0, 0) - measOffset;

	 inst()->setVForce(sig(), vRange, (-1)*voltage);		
	 measNFS = triggerAndMeasure(sig(), 0.0, 0)  - measOffset;
	 lastErrorMeasCMMR =  (measPFS-measNFS) ;     // error should be 0
	 checkAndDispCalError("",lastErrorMeasCMMR, " A", 0,  -100, 100, "1. Zwischenwert", "");
	 checkAndDispCalError("",measOffset, " A", 0,  -100, 100, "Offset", "");

	  if (withCalibration == true)
	  {	
		for ( step = 1; step < 8 ; step++ )			
		{
			data = lastDataCMMR | cmmr_reg[step];		// add one bit
	      		inst()->writeCalReg(module(), slot(), channel(), CurrentCMRR, data);		
			
			inst()->setVForce(sig(), vRange, voltage);		
			measPFS = triggerAndMeasure(sig(), 0.0, 0) - measOffset;

			inst()->setVForce(sig(), vRange, (-1)*voltage);		
			measNFS = triggerAndMeasure(sig(), 0.0, 0)  - measOffset;

			errorMeasCMMR =  (measPFS-measNFS) ;     // error should be 0
//	checkAndDispCalError("",errorMeasCMMR, " A", 0,  -100, 100, "Zwischenwert", "");

			// if delta near to 0 like last value
			if (lastErrorMeasCMMR<0)
				if ((errorMeasCMMR>lastErrorMeasCMMR) && (errorMeasCMMR<=0))  {
					// use new data
					lastErrorMeasCMMR = errorMeasCMMR;
					lastDataCMMR = data;
					}
			if (lastErrorMeasCMMR>0)
				if ((errorMeasCMMR<lastErrorMeasCMMR) && (errorMeasCMMR>=0)) {
					// use new data
					lastErrorMeasCMMR = errorMeasCMMR; 
					lastDataCMMR = data;
					}
			if (step==7) 	// on last lsb check for optimum
				if (abs(errorMeasCMMR)<abs(lastErrorMeasCMMR)) {
					// use new data
					lastErrorMeasCMMR = errorMeasCMMR; 
					lastDataCMMR = data;
					}
					
					
		 }   // for step
		 
		 // set value and recheck calibration
		 inst()->writeCalReg(module(), slot(), channel(), CurrentCMRR, lastDataCMMR);		
		 inst()->storeCalValues(module(), slot(), ALL_VIS16_CH);

	}     //  withCalibration

	checkAndDispCalError("",lastErrorMeasCMMR*1e6, "uA", 0,  -10.0, 10.0, "current CMMR error at +-60V / 30mA Range", "");
	checkAndDispCalError("",lastDataCMMR, "", 0, 128, 255, "current CMMR calibration Data", "");

 	dispString("");

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

   	inst()->unlinkFS(sig());
	waitms(1);
	
   return result();
}





//  ***************************************************************************
//  ***************************************************************************
//  V-Range Calibration
//
//  run calibration of al V-Ranges  in Force and Measurement with ADC  
//  
//  ***************************************************************************
// testStart
class RLoadCalibration : public VIS16Test
{
   public:
      RLoadCalibration()
        : VIS16Test(40, "RLoadCalibration") {};

      virtual bool test();
};


static RLoadCalibration testRLoadCalibration;


bool RLoadCalibration::test()
{
   struct  setup_t   { CSCVIS16StCalLoad	load;               //   StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
   				double			normValue;
				double			delayTime;
				CSCVIS16EepromData	calRegister;		//  register description for calibration  
				double			limit;		// in %,
				char*			   helptext;
				};

#if false
   enum CSCVIS16EepromData {EepromVersion, CalDateHigh, CalDateLow,
                    BoardVersionHigh, BoardVersionLow,
                    CalR1=BoardVersionLow+2, CalR2, CalR3, CalR4, CalR5,
                    CalR6, CalR7, CalR8, CalR9, CalR10, RefValue, EepromDataEnd};
		    
		       enum CSCVIS16StCalLoad {StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M};
 #endif


				     
				     			// vRange, voltage, delay, load,  adr,  limit,  limitrange  
    const  setup_t   setup[]  =   {  
		{St10R,		10,    100e-3,     CalR1,    0.3,  	"10R Load Calibration"	},
		{St100R,	100,    100e-3,     CalR2,    0.25,   "100R Load Calibration"	},
		{St1K,		1000,    100e-3,     CalR3,    0.25,   "1K Load Calibration"	},
		{St10K,		10000,    200e-3,     CalR4,    0.25,  "10K Load Calibration"	},
		{St1M,		1e6,    200e-3,     CalR6,    0.25,  "1M Load Calibration"	},
		{St10M,		10e6,    200e-3,     CalR7,    0.25,  "10M Load Calibration"	},
		};
						
    // force setups
     bool	 	  withCalibration = true;  	// set false for calibration check only   !!!!!

    double waitDMMReady = 0;
    long	testNr	= 10;		// number of  measurements per voltage
    int		  runs,	rng;
    //bool	fail = false;

    double measDMM, normResistance, readValue;

    dispString("Test:   R-Load Calibration");
    dispString("=====================================================================");

   // reset calvalues in hardware to eeprom values and read eeprom values in software
   inst()->resetCalValues(module(), slot(), ALL_VIS16_CH);
   inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
   // cout << "Calibration values after reset and load:" << endl;
   //  printCalValues();

   		// to make shure,  all channels are open
   	inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off,  true);

		// setup DMM path to 4-wire mode with busDMM
    	setDMMPath(4, 1, 1);
	vm()->dmdFResConfig();						// auf R configuration
	
		// set channel of souce to CAL_BUS and LO_F to AGND  =======================
  	inst()->setAGNDToCalBus(module(), slot(), true, true);
	
//  for ( runs = 0; runs < testNr ; runs++ )
  {
	
 	for ( rng = 0; rng < 6 ; rng++ )			// test 4 ranges
	{
	   inst()->setCalibrationLoads(module(), slot(),setup[rng].load );      // select load
	   normResistance = setup[rng].normValue;

	  // 	inst()->setResistorCalValue(module(), slot(),setup[rng].calRegister, normResistance);
	   	
	   vm()->setResRng(normResistance);
	   vm()->setNPLC(FRes, 100);

 	   waitDMMReady = 200e-3;
	  breakpoint(string("Calibrate") + setup[rng].helptext, 5);

          for ( runs = 0; runs < testNr ; runs++ )
	{
	  measDMM = vm()->measRes();
	  
							// error,   unit,  fsr,   lowLim,  upLim,  text
								
	   checkAndDispCalError("",measDMM, " Ohm", 0,  
					normResistance - (normResistance*setup[rng].limit/100), 
					normResistance + (normResistance*setup[rng].limit/100), 
					"", setup[rng].helptext);
	}
   	   if (withCalibration == true)   {						// write value to calibration array   
  			 inst()->setResistorCalValue(module(), slot(),setup[rng].calRegister, measDMM);
			 waitms(1);
	  	      }     //  withCalibration
	}	// for rng


	if (withCalibration == true)		// and pass calibration !!!
	     {
		 inst()->storeCalValues(module(), slot(), ALL_VIS16_CH);	// store only load cal values
	         inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
     		}
		
	// check calibration values	
 	for ( rng = 0; rng < 6 ; rng++ )			// test 6 ranges
	{
	  	normResistance = setup[rng].normValue;
	 	inst()->getResistorCalValue(module(), slot(),setup[rng].calRegister, readValue);
	   	checkAndDispCalError("",readValue, " Ohm", 0,  
					normResistance - (normResistance*setup[rng].limit/100), 
					normResistance + (normResistance*setup[rng].limit/100), 
					"EEPROM Value after ", setup[rng].helptext);
        }	
}  			// for testNr

 	dispString("");

	setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(module(), slot(), StLoadNone);     
  	inst()->setAGNDToCalBus(module(), slot(), false, false);
	waitms(1);
	vm()->dmdVoltConfig();						// auf Vmeas configuration

	
   return result();
}






//  ***************************************************************************
//  ***************************************************************************
//  Check linearity VForce and VMeas
//
//
//
//  I-Range fix  30mA
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class TestVModeLinearityScan : public VIS16Test
{
   public:
      TestVModeLinearityScan()
        : VIS16Test(3000, "TestVModeLinearityScan") {};

      virtual bool test();
};


static TestVModeLinearityScan testTestVModeLinearityScan;


bool TestVModeLinearityScan::test()
{
struct  setup_t  {
   CSCVIS16VRange	    vRng;
   double      vRange;
   double      startValue;
   double      stopValue;
   unsigned int   steps;
   long        displayEachStep;
   double      waitTime;
   int         sampleCount;
   double      sampleFreq;
   char*       unit;
   double      forceError;		// force error regarding measValue in %
   double      forceOffsetError;	// force offset error in V
   double      measError;		// force error regarding measValue
   double      measOffsetError;	// force offset error
   char*       resultName;
   };


const setup_t   setupPar[]  =   {
      // vR, start, stop, steps, disp, wait, sNr, sFrq, unit, fErr, FOError,
//   {2.0, -2.0, 2.0, 65535 , 0, 10e-3, 100, 100e3,  "uV", 0.05, 340e-6,	0.08, 340e-6, "VR=2V "},
//   {2.0, -2.0, 2.0, 1310 , 0, 10e-3, 1000, 100e3,  "uV", 0.015, 10*64e-6,	0.015, 640e-6, "VR=2V "},
   {V2, 2.0, -2.0, 2.0, 11 , 0, 10e-3, 1000, 100e3,  "uV", 0.02, 12.5*64e-6,	0.015, 640e-6, "VR=2V "},
   };

   double   iRange= 0.03;
   double 	pClamp = 0.03;
   double	nClamp = -0.03;
   double	measFilter	= 21000;
   int	testNr = 1;	// nr of measurements per setup  - normal 1   !!!!!!!!!!  temp

   double 	measVoltage, measDMMValue, diffForceValue, diffMeasValue, diffForceLimitValue, diffMeasLimitValue;
   double  maxLimit, minLimit, measRangeLSB;
   double 	waitDMMReady = 0;

   double  vRange = 0;
   double  voltage = 0;
   double  stepWidth = 0;

   int	hdrFlag = 0;
   int	testNameflag = 0;
   char    resultName[100];
   std::string 	testName = "V-Lin Scann";

   vector<double> LLData, ULData, ForceErrorData, MeasErrorData;
   vector<double> ForceLimitData ;      // min error distance in LSB to max or min limit - find critical limit positions
   vector<double> MeasLimitData ;      // min error distance in LSB to max or min limit - find critical limit positions
   char	fileName[100];

   DspWaveform *LLWave;
   DspWaveform *ULWave;
   DspWaveform *ForceError;
   DspWaveform *MeasError;
   DspWaveform *ForceLimitError;
   DspWaveform *MeasLimitError;


   dispTestHeader(channel(), 3000, "Voltage Force&Measure Linearity Scann");

   inst()->linkFS(sig());			// short internal force & sense
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);
   inst()->setIClamp(sig(), iRange, pClamp, nClamp);
   inst()->setVForce(sig(), 2, 0);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   waitms(5);
   inst()->setVIGates(sig(), On, On);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0);
   inst()->setExtMeasTrigger(sig(), T_Soft);

   // setup DMM path to 2-wire mode with busDMM
   setDMMPath(2, 1, 1);

   // setup DMM to  range like stopvoltage is
   measDMMValue = vm()->dmdInit();

   // set channel of souce to CAL_BUS and LO_F to AGND  =======================
   inst()->setAGNDToCalBus(module(), slot(), true, true);

   // connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
   waitms(1);

	setDMMVoltMode(2.0, 0, 1, waitDMMReady);

// set DMM
 //  vm()->writePort("INP:IMP:AUTO ON\n");
 // vm()->writePort("CONF:VOLT:DC 2, MAX\n");
 //  vm()->writePort("CONF:VOLT:DC 2, 0.00001\n");   // 2V Range, 10uV Resolution
//   vm()->writePort("CONF:VOLT:DC:RANG AUTO ON\n");
	vm()->setNPLC(Volt, 1);

// ******************** Prepare Single Test  **************

   for ( int input = 0; input < 1; input++ )  {	  // test for all slewrates & settlingtimes
      vRange = setupPar[input].vRange;
      voltage = setupPar[input].startValue;
      stepWidth = (setupPar[input].stopValue-setupPar[input].startValue) / (setupPar[input].steps-1);

      inst()->setVForce(sig(), vRange, vRange);
      inst()->setSampleFrequency(sig(), setupPar[input].sampleFreq);
      inst()->setMultiple(sig(), setupPar[input].sampleCount);
      waitms(20);

      for ( int i = 0; i < testNr ; i++ ) {
         for ( unsigned int loop = 1; loop <= setupPar[input].steps ; loop++ )  {
            if (voltage > vRange)	// to avoid  roundError
               voltage = vRange;
            inst()->setVForce(sig(), vRange, voltage);
            wait(setupPar[input].waitTime);

            // temp later with internal error
            maxLimit = 1.0* (fabs(voltage*setupPar[input].forceError/100) + setupPar[input].forceOffsetError);
            minLimit = -1.0*  (fabs(voltage*setupPar[input].forceError/100) + setupPar[input].forceOffsetError);
            sprintf(resultName,"Force Error @%fx", voltage);

            // measurement with DMM
            measDMMValue = vis16measDMM(waitDMMReady);
            //  measVoltage = triggerAndMeasure(breakMsg,  breakLevel, sig(), 0 , 0);
            measVoltage = triggerAndMeasure(sig(), 0.0, 0.0);

            diffForceValue =  (measDMMValue-voltage);
            diffMeasValue = (measVoltage-measDMMValue);

            diffForceLimitValue = (maxLimit-diffForceValue);
            if (fabs(diffForceValue-minLimit) < diffForceLimitValue)
               diffForceLimitValue = (diffForceValue-minLimit);
            diffForceLimitValue = diffForceLimitValue/(inst()->getVRangeLSB(setupPar[input].vRng));

	         measRangeLSB = (inst()->getVRangeLSB(setupPar[input].vRng))  * (1.0 * ((2.5*11.5)/(4.0 * 7.1)) );
            diffMeasLimitValue = (maxLimit-diffMeasValue);
             if (fabs(diffMeasValue-minLimit) < diffMeasLimitValue)
               diffMeasLimitValue = (diffMeasValue-minLimit);
            diffMeasLimitValue = diffMeasLimitValue/measRangeLSB;


            if (setupPar[input].displayEachStep==1) {    // display data
               measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
               displayDcDataAbslimit( channel(), testName, testNameflag, resultName, setupPar[input].unit, 3,
                     measVoltage,
                     normToUnit (setupPar[input].unit,minLimit),normToUnit (setupPar[input].unit,maxLimit), hdrFlag, 0);
               }
            else  {           // write data to dspWaves
               LLData.push_back(minLimit);
               ULData.push_back(maxLimit);
               ForceErrorData.push_back(diffForceValue);
               MeasErrorData.push_back(diffMeasValue);
               ForceLimitData.push_back(diffForceLimitValue);
               MeasLimitData.push_back(diffMeasLimitValue);
               }

            voltage = voltage + stepWidth;
            } // for loop

            if (setupPar[input].displayEachStep==0) {    // create wave and write file
               LLWave = new DspWaveform(DspWaveform::wftRRect, "LLWave",LLData,0);
               ULWave = new DspWaveform(DspWaveform::wftRRect, "ULWave",ULData,0);
               ForceError = new DspWaveform(DspWaveform::wftRRect, "ForceError",ForceErrorData,0);
               MeasError = new DspWaveform(DspWaveform::wftRRect, "MeasError",MeasErrorData,0);
               ForceLimitError = new DspWaveform(DspWaveform::wftRRect, "ForceLimitError",ForceLimitData,0);
               MeasLimitError = new DspWaveform(DspWaveform::wftRRect, "MeasLimitError",MeasLimitData,0);

               sprintf(fileName,"./CH%1d_%1.0fV_LLWave.awav", (unsigned int) channel(), setupPar[input].vRange );
                  LLWave->writeAwavFile(fileName);
               sprintf(fileName,"./CH%1d_%1.0fV_ULWave.awav", (unsigned int) channel(), setupPar[input].vRange);
                  ULWave->writeAwavFile(fileName);
               sprintf(fileName,"./CH%1d_%1.0fV_ForceError.awav", (unsigned int) channel(), setupPar[input].vRange);
                  ForceError->writeAwavFile(fileName);
               sprintf(fileName,"./CH%1d_%1.0fV_MeasError.awav", (unsigned int) channel(), setupPar[input].vRange);
                  MeasError->writeAwavFile(fileName);
               sprintf(fileName,"./CH%1d_%1.0fV_ForceLimitError.awav", (unsigned int) channel(), setupPar[input].vRange);
                  ForceLimitError->writeAwavFile(fileName);
               sprintf(fileName,"./CH%1d_%1.0fV_MeasLimitError.awav", (unsigned int) channel(), setupPar[input].vRange);
                  MeasLimitError->writeAwavFile(fileName);
               }
         } // for i=0.. nr of tests
      }  // for input vRange

   inst()->setVIGates(sig(), Off, Off);
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   inst()->unlinkFS(sig());			// short internal force & sense
   waitms(5);
   setDMMPath(0, 1, 1);
   inst()->setCalibrationLoads(module(), slot(), StLoadNone);
   inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
   inst()->setAGNDToCalBus(module(), slot(), false, false);
   waitms(1);

   delete LLWave;
   delete ULWave;
   delete ForceError;
   delete MeasError;

//   setdown(inst(), module(), slot());
   return result();
}
// TestMeasureSlewRateParallel










//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Voltage DMM
//
//  V-Range   2V, 6V, 20V,  60V
//  I-Range fix  30mA
//  program steps of measurements
//  ***************************************************************************
//  ***************************************************************************
// testStart
class ForceVoltMeasDMM_LinCheck : public VIS16Test
{
   public:
      ForceVoltMeasDMM_LinCheck()
        : VIS16Test(4000, "ForceVoltMeasDMM_LinCheck") {};

      virtual bool test();
};


static ForceVoltMeasDMM_LinCheck testForceVoltMeasDMM_LinCheck;


bool ForceVoltMeasDMM_LinCheck::test()
{
	// force setups
	long 	  	shortForceSense = 1;
   	double 		iRange = 0.030;
   	double 		pClamp = 0.0250;
   	double		nClamp = -0.020;
  	double vRange = 2.0;
   	double voltage = 0.5;

    	double		startVolt;		// first voltage for test  - edit
    	double		stopVolt;		// last voltage for test  - edit
//	long		steps = 3;		// number of steps  - edit
//	long		steps = 1000;		// number of steps  - edit
//	long		steps = 65000;		// number of steps  - edit
	long		steps = 100;		// number of steps  - edit
	double		stepWidth =0.0;		// filled in calculations

	// measure setups 
   	double	measFilter	= 5000;		// -1.0,   0.0,  12500,  25000
   	long		sampleCount  = 10;
   	double		sampleFreq  =100000;		// in kHz
//   	double	maxErrorFS = 0.005;	//  = x *0.5 / 100       max FSR error for limit calculation
   	//double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation
	
//    	double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;   // s
//  	 waitMeasureReady =0;
	 double waitDMMReady = 0;

   	//long		testNr	= 5;		// number of  measurements per voltage
	
   	double measVoltage = 0.0;
	double measDMMValue = 0.0;
	double diffForceValue = 0.0;
	double diffMeasValue = 0.0;


   dispChannel(channel(),"");
   dispString("Test:   ForceVoltMeasDMM_LinCheck - Force Voltage & Measure Voltage");
   dispString("=====================================================================");

//   setup(inst(), module(), slot());
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   if (shortForceSense==1)
    	inst()->linkFS(sig());

   inst()->setVForce(sig(), vRange, startVolt);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   // only for internal measurements
   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
// inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);
    inst()->setExtMeasTrigger(sig(), T_Soft);


		// setup DMM path to 2-wire mode with busDMM
	setDMMPath(2, 1, 1);
	
		// setup DMM to  range like stopvoltage is	
	measDMMValue = vm()->dmdInit();
	
		// set channel of souce to CAL_BUS and LO_F to AGND  =======================
  	inst()->setAGNDToCalBus(module(), slot(), true, true);
	
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   	inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
		
	// *********   switch channel to 10MOhm load   ********************
   	// inst()->setCalibrationLoads(module(), slot(), St10M);      // select load
	waitms(1);
	

	//  ***************** 2 V force/measure Range   *************************************
	//  ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    	vRange = 2.0;
	startVolt = -2;		// first voltage for test  - edit
    	stopVolt = 2;		// last voltage for test  - edit

    dispString("V-Range = 2.0V");
	dispString("PrgVolt       DMM-Volt       Diff-Prg/DMM   Meas-Volt    Diff-DMM-Meas");
	
	 //  ******************* loop for force voltage and measue  *************

//	setDMMVoltMode(stopVolt, 0, 1, waitDMMReady);   // standard precision
	setDMMVoltMode(abs(startVolt), 0, 1, waitDMMReady);   // standard precision
 	
 	stepWidth = (stopVolt-startVolt) / (steps-1);
  
   	voltage = startVolt;
   	inst()->setVForce(sig(), vRange, voltage);
   	waitms(20);

 	for ( int i = 1; i <= steps ; i++ )
	 {
	 if (voltage > vRange)			// to avoid  roundError
		voltage = vRange;
   	inst()->setVForce(sig(), vRange, voltage);
	waitms(1);
	breakpoint("2V-Range  ", 5);
 
	
	// measurement with DMM
	 measDMMValue = vis16measDMM(waitDMMReady);
	 
   	measVoltage = triggerAndMeasure(sig(), 0.0, 0.0);
	//   checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  // 	   															"V= 2.00V;  VR=2V; IR=30mA");
		
	diffForceValue =  (measDMMValue-voltage);
	diffMeasValue = (measVoltage-measDMMValue);
	LOGFILE <<  voltage <<  " V " <<  measDMMValue <<  " V " << diffForceValue <<  " V " << measVoltage <<  " V " << diffMeasValue <<  " V "   << endl;
					
		voltage = voltage + stepWidth;
	} 	// for i
 
 	dispString("");
#if false
	//  ***************** 6 V force/measure Range   *************************************
	//  ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    	vRange = 6.0;
	startVolt = -6;		// first voltage for test  - edit
    	stopVolt = 6;		// last voltage for test  - edit

    dispString("V-Range = 6.0V");
	dispString("PrgVolt       DMM-Volt       Diff-Prg/DMM   Meas-Volt    Diff-DMM-Meas");
	
	 //  ******************* loop for force voltage and measue  *************

	setDMMVoltMode(stopVolt, 0, 1, waitDMMReady);   // standard precision
 	
 	stepWidth = (stopVolt-startVolt) / (steps-1);
  
   	voltage = startVolt;
   	inst()->setVForce(sig(), vRange, voltage);
   	waitms(20);

 	for ( int i = 1; i <= steps ; i++ )
	 {
	 if (voltage > vRange)			// to avoid  roundError
		voltage = vRange;
   	inst()->setVForce(sig(), vRange, voltage);
	waitms(1);
	breakpoint("2V-Range  ", 5);
	
	// measurement with DMM
	 measDMMValue = vis16measDMM(waitDMMReady);
	 
   	measVoltage = triggerAndMeasure(sig(), 0.0, 0.0);
	//   checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  // 	   															"V= 2.00V;  VR=2V; IR=30mA");
		
	diffForceValue =  (measDMMValue-voltage);
	diffMeasValue = (measVoltage-measDMMValue);
	LOGFILE <<  voltage <<  " V " <<  measDMMValue <<  " V " << diffForceValue <<  " V " << measVoltage <<  " V " << diffMeasValue <<  " V "   << endl;
					
		voltage = voltage + stepWidth;
	} 	// for i
 
 	dispString("");


	//  ***************** 20 V force/measure Range   *************************************
	//  ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    	vRange = 20.0;
	startVolt = -20;		// first voltage for test  - edit
    	stopVolt = 20;		// last voltage for test  - edit

    dispString("V-Range = 20.0V");
	dispString("PrgVolt       DMM-Volt       Diff-Prg/DMM   Meas-Volt    Diff-DMM-Meas");
	
	 //  ******************* loop for force voltage and measue  *************

	setDMMVoltMode(stopVolt, 0, 1, waitDMMReady);   // standard precision
 	
 	stepWidth = (stopVolt-startVolt) / (steps-1);
  
   	voltage = startVolt;
   	inst()->setVForce(sig(), vRange, voltage);
   	waitms(20);

 	for ( int i = 1; i <= steps ; i++ )
	 {
	 if (voltage > vRange)			// to avoid  roundError
		voltage = vRange;
   	inst()->setVForce(sig(), vRange, voltage);
	waitms(1);
	breakpoint("2V-Range  ", 5);
	
	// measurement with DMM
	 measDMMValue = vis16measDMM(waitDMMReady);
	 
   	measVoltage = triggerAndMeasure(sig(), 0.0, 0.0);
	//   checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  // 	   															"V= 2.00V;  VR=2V; IR=30mA");
		
	diffForceValue =  (measDMMValue-voltage);
	diffMeasValue = (measVoltage-measDMMValue);
	LOGFILE <<  voltage <<  " V " <<  measDMMValue <<  " V " << diffForceValue <<  " V " << measVoltage <<  " V " << diffMeasValue <<  " V "   << endl;
					
		voltage = voltage + stepWidth;
	} 	// for i
 
 	dispString("");

	//  ***************** 60 V force/measure Range   *************************************
	//  ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    	vRange = 60.0;
	startVolt = -60;		// first voltage for test  - edit
    	stopVolt = 60;		// last voltage for test  - edit

    	dispString("V-Range = 60.0V");
	dispString("PrgVolt       DMM-Volt       Diff-Prg/DMM   Meas-Volt    Diff-DMM-Meas");
	
	 //  ******************* loop for force voltage and measue  *************

	setDMMVoltMode(stopVolt, 0, 1, waitDMMReady);   // standard precision
 	
 	stepWidth = (stopVolt-startVolt) / (steps-1);
  
   	voltage = startVolt;
   	inst()->setVForce(sig(), vRange, voltage);
   	waitms(20);

 	for ( int i = 1; i <= steps ; i++ )
	 {
	 if (voltage > vRange)			// to avoid  roundError
		voltage = vRange;
   	inst()->setVForce(sig(), vRange, voltage);
	waitms(1);
	breakpoint("2V-Range  ", 5);
	
	// measurement with DMM
	 measDMMValue = vis16measDMM(waitDMMReady);
	 
   	measVoltage = triggerAndMeasure(sig(), 0.0, 0.0);
	//   checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  // 	   															"V= 2.00V;  VR=2V; IR=30mA");
		
	diffForceValue =  (measDMMValue-voltage);
	diffMeasValue = (measVoltage-measDMMValue);
	LOGFILE <<  voltage <<  " V " <<  measDMMValue <<  " V " << diffForceValue <<  " V " << measVoltage <<  " V " << diffMeasValue <<  " V "   << endl;
					
		voltage = voltage + stepWidth;
	} 	// for i
#endif
 	dispString("");

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

	setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(module(), slot(), StLoadNone);     
   	inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
  	inst()->setAGNDToCalBus(module(), slot(), false, false);
	waitms(1);
	
   return result();
}







//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Voltage with internal ADC
//
//  V-Range   2V, 6V, 20V,  60V
//  I-Range fix  30mA
//  program steps of measurements
//  ***************************************************************************
//  ***************************************************************************
// testStart
class FastForceVoltMeasDMM_LinCheck : public VIS16Test
{
   public:
      FastForceVoltMeasDMM_LinCheck()
        : VIS16Test(4001, "FastForceVoltMeasDMM_LinCheck") {};

      virtual bool test();
};


static FastForceVoltMeasDMM_LinCheck testFastForceVoltMeasDMM_LinCheck;


bool FastForceVoltMeasDMM_LinCheck::test()
{
	// force setups
	long 	  	shortForceSense = 1;
   	double 		iRange = 0.030;
   	double 		pClamp = 0.0250;
   	double		nClamp = -0.020;
  	double vRange = 2.0;
   	double voltage = 0.5;

    	double		startVolt;		// first voltage for test  - edit
    	double		stopVolt;		// last voltage for test  - edit
//	long		steps = 3;		// number of steps  - edit
//	long		steps = 1000;		// number of steps  - edit
	long		steps = 65000;		// number of steps  - edit
	double		stepWidth =0.0;		// filled in calculations

	// measure setups 
   	double	measFilter	= 12500;		// -1.0,   0.0,  12500,  25000
   	long		sampleCount  = 10;
   	double		sampleFreq  = 100000;		// in kHz
//   	double	maxErrorFS = 0.005;	//  = x *0.5 / 100       max FSR error for limit calculation
   	//double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation
	
//    	double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;   // s
//  	 waitMeasureReady =0;
	 double waitDMMReady = 0;

   //	long		testNr	= 5;		// number of  measurements per voltage
	
   	double measVoltage = 0.0;
	double measDMMValue = 0.0;
	double diffForceValue = 0.0;
	double diffMeasValue = 0.0;


   dispChannel(channel(),"");
   dispString("Test:   FastForceVoltMeasDMM_LinCheck - Force Voltage & Measure Voltage");
   dispString("=====================================================================");

//   setup(inst(), module(), slot());
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setIClamp(sig(), iRange, pClamp, nClamp);

   if (shortForceSense==1)
    	inst()->linkFS(sig());

   inst()->setVForce(sig(), vRange, startVolt);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   // only for internal measurements
   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
// inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);
    inst()->setExtMeasTrigger(sig(), T_Soft);


		// setup DMM path to 2-wire mode with busDMM
//	setDMMPath(2, 1, 1);
	
		// setup DMM to  range like stopvoltage is	
//	measDMMValue = vm()->dmdInit();
	
		// set channel of souce to CAL_BUS and LO_F to AGND  =======================
  	inst()->setAGNDToCalBus(module(), slot(), true, true);
	
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   	inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
		
	// *********   switch channel to 10MOhm load   ********************
   	// inst()->setCalibrationLoads(module(), slot(), St10M);      // select load
	waitms(1);
	

	//  ***************** 2 V force/measure Range   *************************************
	//  ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    	vRange = 2.0;
	startVolt = -2;		// first voltage for test  - edit
    	stopVolt = 2;		// last voltage for test  - edit

    	dispString("V-Range = 2.0V");
	dispString("PrgVolt       DMM-Volt       Diff-Prg/DMM   Meas-Volt    Diff-DMM-Meas");
	
	 //  ******************* loop for force voltage and measue  *************

//	setDMMVoltMode(stopVolt, 0, 1, waitDMMReady);   // standard precision
 	
 	stepWidth = (stopVolt-startVolt) / (steps-1);
  
   	voltage = startVolt;
   	inst()->setVForce(sig(), vRange, voltage);
   	waitms(20);

 	for ( int i = 1; i <= steps ; i++ )
	 {
	 if (voltage > vRange)			// to avoid  roundError
		voltage = vRange;
   	inst()->setVForce(sig(), vRange, voltage);
	waitms(1);
	breakpoint("2V-Range  ", 5);
 
	
	// measurement with DMM
//	 measDMMValue = vis16measDMM(waitDMMReady);
	measDMMValue = voltage;
	 
   	measVoltage = triggerAndMeasure(sig(), 0.0, 0.0);
	//   checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  // 	   															"V= 2.00V;  VR=2V; IR=30mA");
		
	diffForceValue =  (measDMMValue-voltage);
	diffMeasValue = (measVoltage-measDMMValue);
	LOGFILE <<  voltage <<  " V " <<  measDMMValue <<  " V " << diffForceValue <<  " V " << measVoltage <<  " V " << diffMeasValue <<  " V "   << endl;
					
		voltage = voltage + stepWidth;
	} 	// for i
 
 	dispString("");

	//  ***************** 6 V force/measure Range   *************************************
	//  ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    	vRange = 6.0;
	startVolt = -6;		// first voltage for test  - edit
    	stopVolt = 6;		// last voltage for test  - edit

    	dispString("V-Range = 6.0V");
	dispString("PrgVolt       DMM-Volt       Diff-Prg/DMM   Meas-Volt    Diff-DMM-Meas");
	
	 //  ******************* loop for force voltage and measue  *************

	setDMMVoltMode(stopVolt, 0, 1, waitDMMReady);   // standard precision
 	
 	stepWidth = (stopVolt-startVolt) / (steps-1);
  
   	voltage = startVolt;
   	inst()->setVForce(sig(), vRange, voltage);
   	waitms(20);

 	for ( int i = 1; i <= steps ; i++ )
	 {
	 if (voltage > vRange)			// to avoid  roundError
		voltage = vRange;
   	inst()->setVForce(sig(), vRange, voltage);
	waitms(1);
	breakpoint("2V-Range  ", 5);
	
	// measurement with DMM
//	 measDMMValue = vis16measDMM(waitDMMReady);
	measDMMValue = voltage;
	 
   	measVoltage = triggerAndMeasure(sig(), 0.0, 0.0);
	//   checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  // 	   															"V= 2.00V;  VR=2V; IR=30mA");
		
	diffForceValue =  (measDMMValue-voltage);
	diffMeasValue = (measVoltage-measDMMValue);
	LOGFILE <<  voltage <<  " V " <<  measDMMValue <<  " V " << diffForceValue <<  " V " << measVoltage <<  " V " << diffMeasValue <<  " V "   << endl;
					
		voltage = voltage + stepWidth;
	} 	// for i
 
 	dispString("");


	//  ***************** 20 V force/measure Range   *************************************
	//  ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    	vRange = 20.0;
	startVolt = -20;		// first voltage for test  - edit
    	stopVolt = 20;		// last voltage for test  - edit

    	dispString("V-Range = 20.0V");
	dispString("PrgVolt       DMM-Volt       Diff-Prg/DMM   Meas-Volt    Diff-DMM-Meas");
	
	 //  ******************* loop for force voltage and measue  *************

	setDMMVoltMode(stopVolt, 0, 1, waitDMMReady);   // standard precision
 	
 	stepWidth = (stopVolt-startVolt) / (steps-1);
  
   	voltage = startVolt;
   	inst()->setVForce(sig(), vRange, voltage);
   	waitms(20);

 	for ( int i = 1; i <= steps ; i++ )
	 {
	 if (voltage > vRange)			// to avoid  roundError
		voltage = vRange;
   	inst()->setVForce(sig(), vRange, voltage);
	waitms(1);
	breakpoint("2V-Range  ", 5);
	
	// measurement with DMM
//	 measDMMValue = vis16measDMM(waitDMMReady);
	measDMMValue = voltage;
	 
   	measVoltage = triggerAndMeasure(sig(), 0.0, 0.0);
	//   checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  // 	   															"V= 2.00V;  VR=2V; IR=30mA");
		
	diffForceValue =  (measDMMValue-voltage);
	diffMeasValue = (measVoltage-measDMMValue);
	LOGFILE <<  voltage <<  " V " <<  measDMMValue <<  " V " << diffForceValue <<  " V " << measVoltage <<  " V " << diffMeasValue <<  " V "   << endl;
					
		voltage = voltage + stepWidth;
	} 	// for i
 
 	dispString("");

	//  ***************** 60 V force/measure Range   *************************************
	//  ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    	vRange = 60.0;
	startVolt = -60;		// first voltage for test  - edit
    	stopVolt = 60;		// last voltage for test  - edit

    	dispString("V-Range = 60.0V");
	dispString("PrgVolt       DMM-Volt       Diff-Prg/DMM   Meas-Volt    Diff-DMM-Meas");
	
	 //  ******************* loop for force voltage and measue  *************

	setDMMVoltMode(stopVolt, 0, 1, waitDMMReady);   // standard precision
 	
 	stepWidth = (stopVolt-startVolt) / (steps-1);
  
   	voltage = startVolt;
   	inst()->setVForce(sig(), vRange, voltage);
   	waitms(20);

 	for ( int i = 1; i <= steps ; i++ )
	 {
	 if (voltage > vRange)			// to avoid  roundError
		voltage = vRange;
   	inst()->setVForce(sig(), vRange, voltage);
	waitms(1);
	breakpoint("2V-Range  ", 5);
	
	// measurement with DMM
//	 measDMMValue = vis16measDMM(waitDMMReady);
	measDMMValue = voltage;
	 
   	measVoltage = triggerAndMeasure(sig(), 0.0, 0.0);
	//   checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	  // 	   															"V= 2.00V;  VR=2V; IR=30mA");
		
	diffForceValue =  (measDMMValue-voltage);
	diffMeasValue = (measVoltage-measDMMValue);
	LOGFILE <<  voltage <<  " V " <<  measDMMValue <<  " V " << diffForceValue <<  " V " << measVoltage <<  " V " << diffMeasValue <<  " V "   << endl;
					
		voltage = voltage + stepWidth;
	} 	// for i
 
 	dispString("");

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

	setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(module(), slot(), StLoadNone);     
   	inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
  	inst()->setAGNDToCalBus(module(), slot(), false, false);
	waitms(1);
	
   return result();
}



//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Current at differnt Loads; also measure Voltage points
//
//  V-Range   6V fix
//  I-Range 300uA
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class ForceVoltMeasCurrentDMM_LinCheck : public VIS16Test
{
   public:
      ForceVoltMeasCurrentDMM_LinCheck()
        : VIS16Test(4002, "ForceVoltMeasCurrentDMM_LinCheck") {};

      virtual bool test();
};


static ForceVoltMeasCurrentDMM_LinCheck testForceVoltMeasCurrentDMM_LinCheck;


bool ForceVoltMeasCurrentDMM_LinCheck::test()
{
	// force setups
//	long 	  	shortForceSense = 1;
   	double 		iRange;
   	double 		pClamp;
   	double		nClamp;
  	double vRange = 6.0;
   	double voltage = 6.0;

    	double		startValue;		// first voltage for test  - edit
    	double		stopValue ;		// last voltage for test  - edit
//	long		steps = 3;		// number of steps  - edit
	long		steps = 100;		// number of steps  - edit
	double		stepWidth =0.0;		// filled in calculations
	double      	current, load;

	// measure setups 
   	double	measFilter	= 12500;		// -1.0,   0.0,  12500,  25000
   	long		sampleCount  = 100;
   	double		sampleFreq  = 20000;		// in kHz
//   	double	maxErrorFS = 0.005;	//  = x *0.5 / 100       max FSR error for limit calculation
   	//double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation

   	double measDMMValue = 0.0;
	double diffForceValue = 0.0;
	double diffMeasValue = 0.0;
	double measCurrent = 0.0;
	double waitDMMReady = 0.0;


   dispChannel(channel(),"");
   dispString("Test:   ForceVoltMeasCurrentDMM_LinCheck - Force Voltage & Measure Voltage");
   dispString("=====================================================================");

//   setup(inst(), module(), slot());
//   inst()->setSupplyRanges(sig(),  posSupply, negSupply );

   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
//   inst()->setVIGates(sig(), On, On);

   // only for internal measurements
   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
// inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->setMultiple(sig(), sampleCount);
//   inst()->setPeriods(sig(), 1);
    inst()->setExtMeasTrigger(sig(), T_Soft);


		// setup DMM path to 2-wire mode with busDMM
	setDMMPath(2, 1, 1);
	
		// setup DMM to  range like stopvoltage is	
//	measDMMValue = vm()->dmdInit();
	
		// set channel of souce to CAL_BUS and LO_F to AGND  =======================
  	inst()->setAGNDToCalBus(module(), slot(), true, true);
	
   		// connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
   	inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);
		


	//  ***************** 6 V force/measure Range   *************************************
	//  ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    	iRange = 300e-6;
	startValue = -300e-6;		
    	stopValue = 300e-6;		
	steps = 10;		// steps for calibration of force voltage

    	dispString("I-Range = 300uA");
	dispString("PrgVolt       DMM-Volt       Diff-Prg/DMM   Meas-Volt    Diff-DMM-Meas");
	
	 //  ******************* loop for force current and measure  *************

	// *********   switch channel to 10kOhm load   ********************
   	inst()->setCalibrationLoads(module(), slot(), St10K);      // select load
	load = getResistorValue(St10K );		// get exact resistor value

	waitms(1);
	
	setDMMVoltMode(6.0, 0, 1, waitDMMReady);   // standard precision
 	
 	stepWidth = (stopValue-startValue) / (steps-1);
  
   	current = startValue;
	pClamp = -(fabs(current));
	nClamp = fabs(current);
	inst()->setVForce(sig(), vRange, -voltage);
   	inst()->setIClamp(sig(), iRange, pClamp, nClamp);
 	inst()->setVIGates(sig(), On, On);
	waitms(100);

 	for ( int i = 1; i <= steps ; i++ )
	 {
	 if  (current > iRange)			// to avoid  roundError
		current = iRange;
		
	if (current < 0)   {
  		inst()->setVForce(sig(), vRange, -voltage);
		inst()->setIClamp(sig(), iRange, 0.03*iRange, current);
		}
	else  {
  		inst()->setVForce(sig(), vRange, voltage);
   		inst()->setIClamp(sig(), iRange, current,-iRange*0.03);
		}		
	waitms(10);
	
	// measurement with DMM
	 measDMMValue = vis16measDMM(waitDMMReady);
	 measDMMValue = measDMMValue/load;
	 
   	measCurrent = triggerAndMeasure(sig(), 0.0, 0.0);
		
	diffForceValue =  (measDMMValue-current);
	diffMeasValue = (measCurrent-measDMMValue);
	LOGFILE <<  current <<  " V " <<  measDMMValue <<  " V " << diffForceValue <<  " V " << measCurrent <<  " V " << diffMeasValue <<  " V "   << endl;
					
		current = current + stepWidth;
	} 	// for i
	inst()->setVIGates(sig(), Off, Off);
 	dispString("");


   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

	setDMMPath(0, 1, 1);
	inst()->setCalibrationLoads(module(), slot(), StLoadNone);     
   	inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off, Off, Off, true);
  	inst()->setAGNDToCalBus(module(), slot(), false, false);
	waitms(1);
	
   return result();
}




//  ***************************************************************************
//  ***************************************************************************
//  Force Voltage and Measure Current at open Loads for Common Mode check//
//  V-Range   2V, 6V, 20V,  60V
//  I-Range fix  30mA
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class CommonMode_Check : public VIS16Test
{
   public:
      CommonMode_Check()
        : VIS16Test(4002, "CommonMode_Check") {};

      virtual bool test();
};


static CommonMode_Check testCommonMode_Check;


bool CommonMode_Check::test()
{
	double voltage =0.0;
	double iRange = 0.0;
	double vRange = 0.0;
	long cmrData = 0;

	// measure setups 
   	double	measFilter	= 12500;		// -1.0,   0.0,  12500,  25000
   	//long		sampleCount  = 100;
   	double		sampleFreq  = 20000;		// in kHz
//   	double	maxErrorFS = 0.005;	//  = x *0.5 / 100       max FSR error for limit calculation
   	//double	maxErrorFS = (1.5  *2/100);	//  = x   *2/100    x=  max FSR error in % for limit calculation
	
//    	double	waitMeasureReady = (sampleCount * (1/sampleFreq)) ;   // s
//  	 waitMeasureReady =0;

    	double measCurrentMinFS = 0.0;
	double measCurrentZero = 0.0;
	double measCurrentMaxFS = 0.0;
	double diffMeasValue = 0.0;

   dispChannel(channel(),"");
   dispString("Test:   CommonMode_Check - Force Voltage & Measure Voltage");
   dispString("=====================================================================");

   inst()->linkFS(sig());

   inst()->setVForce(sig(), 20, 20);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   inst()->setVIGates(sig(), On, On);

   // only for internal measurements
   inst()->setMeasMode(sig(), Current);
   inst()->setMeasFilter(sig(), measFilter);
// inst()->setDelay(sig(), 0.0);
   inst()->setSampleFrequency(sig(), sampleFreq);
//   inst()->setMultiple(sig(), sampleCount);
    inst()->setPeriods(sig(), 1);
    inst()->setExtMeasTrigger(sig(), T_Soft);



	//  ***************** 20 V force/measure Range   *************************************
	//  ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    	vRange = 20.0;
	voltage = 15.0;
	iRange = 300e-3;

    	dispString("Common Mode 300uA Range");
	dispString("-FS Current,    0V Current,   =FS Current");

	inst()->setIClamp(sig(), iRange, abs(iRange), (-1)*abs(iRange));
   inst()->setVIGates(sig(), On, On);

         cmrData = 0;


	for ( int i = 1; i <= 10 ; i++ )
	 {

   	inst()->setVForce(sig(), vRange, (-1)*voltage);			//    -FS
   	waitms(10);
	measCurrentMinFS  = triggerAndMeasure(sig(), 0.0, 0.0);
	
   	inst()->setVForce(sig(), vRange, 0);			//   Zero
   	waitms(10);
	measCurrentZero  = triggerAndMeasure(sig(), 0.0, 0.0);
	
   	inst()->setVForce(sig(), vRange, voltage);			//  -FS
   	waitms(10);
	measCurrentMaxFS  = triggerAndMeasure(sig(), 0.0, 0.0);

	diffMeasValue = measCurrentMaxFS + measCurrentMinFS - measCurrentZero;
	
	//   checkAndDispResult(measVoltage, voltage - (vRange*maxErrorFS), voltage + (vRange*maxErrorFS),
	// 	   															"V= 2.00V;  VR=2V; IR=30mA");
		
	LOGFILE <<  voltage <<  " V " <<  measCurrentMinFS <<  " V " << measCurrentZero <<  " V " << measCurrentMaxFS <<  " V " << diffMeasValue <<  " V "   << endl;
	
	
	inst()-> writeReg(module(), slot(), 0x188734,   cmrData,  0);
	}			
	
 	dispString("");

	inst()->setVIGates(sig(), Off, Off);
   	inst()->setOGateHigh(sig(), Off);
    	inst()->setOGateLow(sig(), Off);

	
   return result();
}







//  ***************************************************************************
//  ***************************************************************************
//  complete test of liearity over more channels
//
// force voltage , measure voltage 
//
//  ***************************************************************************
//  ***************************************************************************
// testStart
class ForceVoltMeasCurrentDMM_LinCheckChannels : public VIS16Test
{
   public:
      ForceVoltMeasCurrentDMM_LinCheckChannels()
        : VIS16Test(4500, "ForceVoltMeasCurrentDMM_LinCheckChannels") {};

      virtual bool test();
};


static ForceVoltMeasCurrentDMM_LinCheckChannels testForceVoltMeasCurrentDMM_LinCheckChannels;


bool ForceVoltMeasCurrentDMM_LinCheckChannels::test()
{
	testForceVoltMeasDMM_LinCheck.run(2);
	testForceVoltMeasDMM_LinCheck.run(3);
	testForceVoltMeasDMM_LinCheck.run(4);
	testForceVoltMeasDMM_LinCheck.run(5);
	testForceVoltMeasDMM_LinCheck.run(6);
	testForceVoltMeasDMM_LinCheck.run(7);
	testForceVoltMeasDMM_LinCheck.run(9);

	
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
//   run calibration  for all 16 channels
//
// ***********************************************************************************

class FullCalibrateAllChannels : public VIS16Test
{
   public:
      FullCalibrateAllChannels ()
        : VIS16Test(1, "FullCalibrateAllChannels") {};

      virtual bool test();
};

static FullCalibrateAllChannels testFullCalibrateAllChannels;

bool FullCalibrateAllChannels::test()
{
      //int loops=10000;
      int startCh = 0;
      int stopCh = 15;
      int ch = 0;


	testInitDMMOnce.run(0);

//      printCalValues();		// cal values before calibration
	
//	cout << "Run Init EEPROM " << endl;
//	clearCalValues.run(0);

	cout << "Run Test Read Versions " << endl;
 	TestVersionRegister.run(0);

	cout << "Run Test Temperatursensortest " << endl;
 	TestTempSensor.run(0);
	
	cout << "Run RLoad Calibration " << endl;
	testRLoadCalibration.run(0);

   //	for ( int i = 0; i < loops ; i++ )
      {
      	for ( ch = startCh; ch <= stopCh; ch++ )
	{
		cout << "Run Voltage Calibration         Channel: " << ch << endl;
		testVRangeCalibration.run(ch);

		cout << "Run CMMR I Calibration         Channel: " << ch << endl;
		testCMMRICalibration.run(ch);

		cout << "Run Current Calibration         Channel: " << ch << endl;
		testIRangeCalibration.run(ch);

	}    // for ch
	
		// test all diffamp channels
      	for ( ch = 0; ch <= 7; ch++ )
	    {
		cout << "Run Diffamp Calibration          Channel: " << ch << endl;
    		testVDiffRangeCalibration.run(ch+24);		// channel 0/1 .. 14/15
             }
	     
	cout << "Run Test Temperatursensortest " << endl;
 	TestTempSensor.run(0);
	
    }
    return result();
}

// ***********************************************************************************
//   run complete calibration  for all 1 channel
//
// ***********************************************************************************

class FullCalibratenOneChannels : public VIS16Test
{
   public:
      FullCalibratenOneChannels ()
        : VIS16Test(3, "FullCalibratenOneChannels") {};

      virtual bool test();
};

static FullCalibratenOneChannels testFullCalibratenOneChannels;

bool FullCalibratenOneChannels::test()
{
      //int loops=10000;
      int ch = 0;


	testInitDMMOnce.run(0);

	cout << "Run Test Read Versions " << endl;
 	TestVersionRegister.run(0);

	cout << "Run Test Temperatursensortest " << endl;
 	TestTempSensor.run(0);
	
	cout << "Run RLoad Calibration " << endl;
	testRLoadCalibration.run(0);

   //	for ( int i = 0; i < loops ; i++ )
      {
		cout << "Run Voltage Calibration         Channel: " << channel() << endl;
		testVRangeCalibration.run(channel());

		cout << "Run CMMR I Calibration         Channel: " << channel() << endl;
		testCMMRICalibration.run(channel());

		cout << "Run Current Calibration         Channel: " << channel() << endl;
		
		testIRangeCalibration.run(channel());
		// test all diffamp channels
//      	for ( ch = 0; ch <= 7; ch++ )
	    {
                ch = channel();
                if (!(ch % 2))
                { 
                 ch /= 2;
		 cout << "Run Diffamp Calibration          Channel: " << ch << endl;
    		 testVDiffRangeCalibration.run(ch+24);		// channel 0/1 .. 14/15
                }
             }
	     
	cout << "Run Test Temperatursensortest " << endl;
 	TestTempSensor.run(0);
	
    }
    return result();
}




// ***********************************************************************************
//   run calibration  for all 16 channels
//
// ***********************************************************************************

class FullCalibrateAllChannelsWithoutLoad : public VIS16Test
{
   public:
      FullCalibrateAllChannelsWithoutLoad ()
        : VIS16Test(4, "Run complete Calibration without Loads") {};

      virtual bool test();
};

static FullCalibrateAllChannelsWithoutLoad testFullCalibrateAllChannelsWithoutLoad;

bool FullCalibrateAllChannelsWithoutLoad::test()
{
      int startCh = 0;
      int stopCh = 15;
      int ch = 0;


	testInitDMMOnce.run(0);

//      printCalValues();		// cal values before calibration
	
//	cout << "Run Init EEPROM " << endl;
//	clearCalValues.run(0);

	cout << "Run Test Read Versions " << endl;
 	TestVersionRegister.run(0);

	cout << "Run Test Temperatursensortest " << endl;
 	TestTempSensor.run(0);

   //	for ( int i = 0; i < loops ; i++ )
      {
      	for ( ch = startCh; ch <= stopCh; ch++ )
	{
		cout << "Run Voltage Calibration         Channel: " << ch << endl;
		testVRangeCalibration.run(ch);

		cout << "Run CMMR I Calibration         Channel: " << ch << endl;
		testCMMRICalibration.run(ch);

		cout << "Run Current Calibration         Channel: " << ch << endl;
		testIRangeCalibration.run(ch);

	}    // for ch
	
		// test all diffamp channels 
      	for ( ch = 0; ch <= 7; ch++ )
	    {
		cout << "Run Diffamp Calibration          Channel: " << ch << endl;
    		testVDiffRangeCalibration.run(ch+24);		// channel 0/1 .. 14/15
             }
	     
	cout << "Run Test Temperatursensortest " << endl;
 	TestTempSensor.run(0);
	
    }
    return result();
}




// ***********************************************************************************
//   run calibration  for all 16 channels
//
//   clear complete eeprom
//
//
// ***********************************************************************************

class Testsequence5000 : public VIS16Test
{
   public:
      Testsequence5000 ()
        : VIS16Test(5000, "Testsequence") {};

      virtual bool test();
};

static Testsequence5000 testTestsequence5000;

bool Testsequence5000::test()
{
      //int loops=10000;
      int startCh = 0;
      int stopCh = 5;
      int ch = 0;


	testInitDMMOnce.run(0);

//        printCalValues();		// cal values before calibration
	
//	cout << "Run Init EEPROM " << endl;
//	clearCalValues.run(0);


   //	for ( int i = 0; i < loops ; i++ )
      {
      	for ( ch = startCh; ch <= stopCh; ch++ )
	{
		cout << "Run LinCheck         Channel: " << ch << endl;
		testForceVoltMeasDMM_LinCheck.run(ch);

	
	}    // for ch
    }
    return result();
}


#if 1
class Testsequence6000 : public VIS16Test
{
   public:
      Testsequence6000 ()
        : VIS16Test(6000, "AppliCal") {};

      virtual bool test();
};

static Testsequence6000 testTestsequence6000;

bool Testsequence6000::test()
{

// example for use of the internal calbus - 1.June 2006 F.Schlee

// basic setup
      //  switch LoForce and LoGuard on Calbus to AGND  =======================
      inst()->setAGNDToCalBus(module(), slot(), true, true);
      // switch DMM Bus to internal intermediate bus
      //                            HiF, HiS, HiGuard, LoF, LoS, LoGuard
      inst()->setDMMToCalSBus(module(),slot(), On, On, On, On, On, On);

// startloop over more channels
// channel setup
      // connect one VIS16 output channel to the internal Calbus
      // connect channel Hi_F, Hi_S, Hi_Guard, Lo_S to Calbus; all other channels opened before
      inst()->setChannelToCalBus(module(), slot(), channel(), On, On,  On, On, true);

// close channel to calbus over save photomos relays
      // 2-wire measurement on calbus sense path for basic voltage measurement
      // connect internal Calbus Sense lines to DMM Calbus Force lines
      //
      inst()->setDMMCalSToCalBus(module(),slot(), Off, On, Off, Off, On, Off);
      wait(3e-3);

// run calibration of on channel
      // .... here turn on source and measure voltages

      // then save turn off of source, first VGate off for output discharge, then IGate
      inst()->setVIGates(sig(), Off, DNC);
      wait(500e-6);
      inst()->setVIGates(sig(), Off, Off);

      // after discharging of the output open the photomos path
      inst()->setDMMCalSToCalBus(module(),slot(), Off, Off, Off, Off, Off, Off);
      wait(3e-3);

// end loop over channels

// after testing of all channels open
      inst()->setChannelToCalBus(module(), slot(), channel(), Off, Off,  Off, Off, true);
      inst()->setDMMToCalSBus(module(),slot(), Off, Off, Off, Off, Off, Off);
      inst()->setAGNDToCalBus(module(), slot(), false, false);


    return result();
}

#endif

