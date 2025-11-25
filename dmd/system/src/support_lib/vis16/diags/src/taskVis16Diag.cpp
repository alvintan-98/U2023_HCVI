#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <iostream>
#include <string>
#include <stdlib.h>
#include <cmath>

#include "DibuTriggerRouter.h"
#include "PhoenixTriggerRouter.h"
#include "PhxUtils.h"

#include <taskVis16Diag.h>

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_VI1.h"
#include "XDB/Phoenix/derived/registers/PHX_DADAPTER.h"
#include "dev/PinSupport.h"

// Note that this code is shared for VIS16 and VI1

const csc::UINT32 ALL_VIS16_CH = 0x000fffff;

const char* sigTypeName[] = {"HF", "HS"};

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

  const unsigned short matrixBusIndex = 7;

void CheckBusy(int instSlot)
{
  using namespace PHX_VI1x::SEG1::CPID;
  const unsigned int mask = GPIO_GPIO3_RDAT | GPIO_GPIO2_RDAT; // 0x880
  unsigned int data;
  unsigned int count = 0;


  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &cpiReg(hwc.getRegister());
  Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(instSlot);
  Core::RegisterBus &cpiRegBus(instr->getRegisterBusByIndex(1)); //SEG1
  cpiReg.setRegisterBus(cpiRegBus);

  data = cpiReg.read(GPIO);

  while(((data & mask) != 0) && (count < 200))
  {
 	  PhxUtils::DmdBus_waitMicroSecDly(instSlot, 50);  
    data = cpiReg.read(GPIO);
    count++;
  }
  if(count == 200)
    cout << "GPIO register is busy" << endl;
}

void cleanUpSmuxRelay(int slot)
{
  unsigned data = 0x1F00; //open all relays
  unsigned waitTime = 0xC8; //wait 200 us
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(matrixBusIndex)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);
  for (int channel = 1; channel < 17; channel++) {
    std::ostringstream buff_hf;
    buff_hf << "Slot" << slot << ".MtxHw_C" << channel << "_HF";
    Core::Resource rsrc_hf(buff_hf.str());
    CheckBusy(slot); // Check GPIO Delay&Busy register state
    mtxReg.setResource(rsrc_hf);
    mtxReg.write(LTXC::PHX_VI1x::SPIBUS::SMTX::RLY, data);
    mtxReg.write(LTXC::PHX_VI1x::SPIBUS::SMTX::WAIT, waitTime);
    PhxUtils::DmdBus_waitMicroSecDly(slot,200);

    std::ostringstream buff_hs;
    buff_hs << "Slot" << slot << ".MtxHw_C" << channel << "_HS";
    Core::Resource rsrc_hs(buff_hs.str());
    CheckBusy(slot); // Check GPIO Delay&Busy register state
    mtxReg.setResource(rsrc_hs);
    mtxReg.write(LTXC::PHX_VI1x::SPIBUS::SMTX::RLY, data);
    mtxReg.write(LTXC::PHX_VI1x::SPIBUS::SMTX::WAIT, waitTime);
    PhxUtils::DmdBus_waitMicroSecDly(slot,200);
  }
  CheckBusy(slot); // Check GPIO Delay&Busy register state
}

};

/******************************************************************************
 *    Public wrapper functions
 *****************************************************************************/
void Vis16TestVersionRegister::initTestName()
{
  setTestName(DiagSupportLib::GetExternalName());
}

void Vis16TestVersionRegister::registerTask()
{
    // First register the task in Diag.Controller's task repository
    
    // Parameters used:
    // 1) "XXX" is the human readable task name (replace it with a proper name)
    // 2) the task type, either keTSKTYPE_CALIBRATION, 
    // keTSKTYPE_DIAGNOSTICS or keTSKTYPE_VERIFICATION. Do not use other values for 1st version.
    // 3) "11111" stands for task serial number
    // 4) "012" stands for task revision number
    // 5) The last parameter is a short description of the task
    ////Register("Test Version Register", keTSKTYPE_DIAGNOSTICS, "10", "002", 
    ////                        "Test Version Registers of a VIS16 board.");

    // Then declare target instrument type (in this example - "DPIN96").
    // For this version use single call. Multiple targets are not supported yet.
    ////DeclareTargetType(csc::keInstrumentType_VIS16);

    // Attention! Not implemented in current version
//    // Declare dependencies from other tasks
//    DeclareDependency("Task 1");
//    DeclareDependency("Task 2");
//    DeclareDependency("Task 3"); 
}

bool Vis16TestVersionRegister::test()
{
  const signed int selftestVersion = 10;    // version of selftest;  > 1000 if internal
  const int selftestTestId = 1000;

  struct  versions_t   {
      int testId; const csc::UINT32 registerAdr;
      csc::UINT32  loLimit;
      csc::UINT32  hiLimit;
      const char*  resultName;
    };
   
  const  versions_t   versions[]  =   {
        {   2000,  0x000030,    0,         16, "Board Version"},
        {   3000,  0x000030,    0,         16, "Board Revision"},
        {   4000,  0x000034,    0,       0xFF, "FPGA Revision PCI_IF" },
        {   5000,  0x000034,    0,       0xFF, "FPGA Version PCI_IF" },
        {   6000,  0x0000EC,    0,     0xFFFF, "FPGA Build PCI_IF" },
        {   7000,  0x178034,    0,       0xFF, "FPGA Revision Levelshift" },
        {   8000,  0x178034,    0,       0xFF, "FPGA Version Levelshift" },
        {   9000,  0x1780EC,    0,     0xFFFF, "FPGA Build Levelshift" },
        {   10000, 0x180034,    0,       0xFF, "FPGA Revision Channel " },
        {   11000, 0x180034,    0,       0xFF, "FPGA Version Channel" },
        {   12000, 0x1800EC,    0,     0xFFFF, "FPGA Build Channel" },
   
        {   13000, 0x000034,    0,     0x7FFF, "FPGA PCI_IF svn Version" },
        {   14000, 0x000034,    0, 0x1FFFFFFF, "FPGA PCI_IF svn commit date" },
        {   15000, 0x000034,    0,     0x2FFF, "FPGA PCI_IF svn commit time" },
        {   16000, 0x000034,    0, 0x1FFFFFFF, "FPGA PCI_IF svn build  date" },
        {   17000, 0x000034,    0,     0x2FFF, "FPGA PCI_IF svn build  time" },
   
        {   18000, 0x178034,    0,     0x7FFF, "FPGA Levels. svn Version" },
        {   19000, 0x178034,    0, 0x1FFFFFFF, "FPGA Levels. svn commit date" },
        {   20000, 0x178034,    0,     0x2FFF, "FPGA Levels. svn commit time" },
        {   21000, 0x178034,    0, 0x1FFFFFFF, "FPGA Levels. svn build  date" },
        {   22000, 0x178034,    0,     0x2FFF, "FPGA Levels. svn build  time" },
   
        {   23000, 0x180034,    0,     0x7FFF, "FPGA Channel svn Version" },
        {   24000, 0x180034,    0, 0x1FFFFFFF, "FPGA Channel svn commit date" },
        {   25000, 0x180034,    0,     0x2FFF, "FPGA Channel svn commit time" },
        {   26000, 0x180034,    0, 0x1FFFFFFF, "FPGA Channel svn build  date" },
        {   27000, 0x180034,    0,     0x2FFF, "FPGA Channel svn build  time" },
    };
   
  csc::UINT32  yearSvnCommit;
  csc::UINT32 dateSvnCommit;
  csc::UINT32  timeSvnCommit;
  csc::UINT32  yearLastBuild;
  csc::UINT32 dateLastBuild;
  csc::UINT32  timeLastBuild;
   
  // coding of fpga versions (BI, LS, IC FPGAs)
  //  0: rev/version
  //  1: build (=register 0xec)
  //  2: bit 15='1'->local modified version, bits 14:0->svn repo version number
  //  3: year of last svn commit (0x2005 means year 2005)
  //  4: date of last svn commit (format mmdd: 0x0419 means 04/19)
  //  5: time of last svn commit (format hhmm: 0x0947 means 9:47)
  //  6: year of last build (0x2005 means year 2005)
  //  7: date of last build (format mmdd: 0x0419 means 04/19)
  //  8: time of last build (format hhmm: 0x0947 means 9:47)

  // Smart Matrix FPGA [FPGA_REV]
  // Bits         Description
  // [15:12]      Major version number
  // [11:8]       Minor version number
  // [7:0]        Revision number
   
  int    adr = 0;
  UINT32 readData = 0;
  std::string testName = "Versions";

  // LOGFILE <<  ctime(time()) << "  "  << cdate(date())  << endl;
  // display software version of selftest
  // must edit in this textfile
  std::string  rname = "Selftest Version";
  displayRegData( 32,  rname,  U_INT,  selftestVersion, 0, 0xFFFF, selftestTestId);
   
  adr = 0;                    // read Board Version
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );    // version  bit 8..15
  displayRegData( 32,  versions[adr].resultName,  U_INT,
            readData, versions[adr].loLimit, versions[adr].hiLimit, versions[adr].testId);
   
  adr = 1;                    // read Board Revision
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );    // revision  bit 0..7
  displayRegData( 32,  versions[adr].resultName,  U_INT,
            readData, versions[adr].loLimit, versions[adr].hiLimit, versions[adr].testId);
   
  adr = 2;                    // read FPGA Revision  PCI IF
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );    // version  bit 8..15
  displayRegData( 32,  versions[adr].resultName,  U_INT,
            readData, versions[adr].loLimit, versions[adr].hiLimit, versions[adr].testId);
   
  adr = 3;                    // read FPGA Version
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );    // revision  bit 0..7
  displayRegData( 32,  versions[adr].resultName,  U_INT,
            readData, versions[adr].loLimit, versions[adr].hiLimit, versions[adr].testId);
   
  adr = 4;                    // read FPGA Build
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFFFF );    // revision  bit 0..7
  displayRegData( 32,  versions[adr].resultName,  U_INT,
            readData, versions[adr].loLimit, versions[adr].hiLimit, versions[adr].testId);
   
  adr = 5;                    // read FPGA Revision   Levelshift
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );    // version  bit 8..15
  displayRegData( 32,  versions[adr].resultName,  U_INT,
            readData, versions[adr].loLimit, versions[adr].hiLimit, versions[adr].testId);
   
  adr = 6;                    // read FPGA Version
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );    // revision  bit 0..7
  displayRegData( 32,  versions[adr].resultName,  U_INT,
            readData, versions[adr].loLimit, versions[adr].hiLimit, versions[adr].testId);
   
  adr = 7;                    // read FPGA Build
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFFFF );    // revision  bit 0..7
  displayRegData( 32,  versions[adr].resultName,  U_INT,
            readData, versions[adr].loLimit, versions[adr].hiLimit, versions[adr].testId );
   
  adr = 8;                    // read FPGA Revision   Channel
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 8) & 0xFF );    // version  bit 8..15
  displayRegData( 32,  versions[adr].resultName,  U_INT,
            readData, versions[adr].loLimit, versions[adr].hiLimit, versions[adr].testId);
   
  adr = 9;                    // read FPGA Version
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFF );    // revision  bit 0..7
  displayRegData( 32,  versions[adr].resultName,  U_INT,
            readData, versions[adr].loLimit, versions[adr].hiLimit, versions[adr].testId);
   
  adr = 10;                    // read FPGA Build
  inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
  readData = ((readData >> 0) & 0xFFFF );    // revision  bit 0..7
  displayRegData( 32,  versions[adr].resultName,  U_INT,
            readData, versions[adr].loLimit, versions[adr].hiLimit, versions[adr].testId);
   
  for ( adr = 11; adr < 26 ; adr += 5 ) {        // read Fpga Version and buld dates
            inst()-> writeReg(slot(),  versions[adr].registerAdr, 2,  0);
      inst()-> readReg(slot(),  versions[adr].registerAdr, readData,  0);
   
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
   
      dateSvnCommit = (dateSvnCommit<<16) +  yearSvnCommit;
      dateLastBuild = (dateLastBuild<<16) +  yearLastBuild;
   
      displayRegData( 32,  versions[adr].resultName,  U_INT,
            readData, versions[adr].loLimit, versions[adr].hiLimit, versions[adr].testId);
      displayRegData( 32,  versions[adr+1].resultName,  U_HEX32,
            dateSvnCommit, versions[adr+1].loLimit, versions[adr+1].hiLimit, versions[adr+1].testId);
      displayRegData( 32,  versions[adr+2].resultName,  U_HEX16,
            timeSvnCommit, versions[adr+2].loLimit, versions[adr+2].hiLimit, versions[adr+2].testId);
      displayRegData( 32,  versions[adr+3].resultName,  U_HEX32,
            dateLastBuild, versions[adr+3].loLimit, versions[adr+3].hiLimit, versions[adr+3].testId);
      displayRegData( 32,  versions[adr+4].resultName,  U_HEX16,
            timeLastBuild, versions[adr+4].loLimit, versions[adr+4].hiLimit, versions[adr+4].testId);
  }

  return result();
}  // TestVersionRegister::test()

void Vi1SmartMatrixTestVersionRegister::initTestName()
{
  setTestName(DiagSupportLib::GetExternalName());
}

void Vi1SmartMatrixTestVersionRegister::registerTask()
{
}


bool Vi1SmartMatrixTestVersionRegister::test()
{
  using namespace LTXC::PHX_VI1x::SPIBUS::SMTX;

  struct  versions_t   {
      int testId; const csc::UINT32 registerAdr;
      csc::UINT32  loLimit;
      csc::UINT32  hiLimit;
      const char*  resultName;
  };
   
  const  versions_t   versions[]  =   {
        {   1000, FPGA_REV,  0,  0xFFFF,    "FPGA Smart Matrix Version" },
      };
   
  // Smart Matrix FPGA [FPGA_REV]
  // Bits         Description
  // [15:12]      Major version number
  // [11:8]       Minor version number
  // [7:0]        Revision number
   
  int    adr = 0;
  UINT32 readData = 0;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot());
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(matrixBusIndex)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

  readData = mtxReg.read(versions[adr].registerAdr);
  char rev_str[128];
  sprintf(rev_str, "Smart Matrix FPGA Revision: %u.%u.%u", 
                            (readData & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET, 
                            (readData & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET, 
                            (readData & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET);
  GenericDlog::DLogPassMessage(slot(), U_INT, versions[adr].testId, rev_str, "");

  return result();
}  // Vi1SmartMatrixTestVersionRegister::test()


void Vis16TestTestRegister::initTestName()
{
  setTestName("Test R_W Registers");
}

void Vis16TestTestRegister::registerTask()
{
  //Register("Test R/W Registers", keTSKTYPE_DIAGNOSTICS, "12", "002", 
  //                         "Test R/W registers for VIS16 board.");

  // DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestTestRegister::test()
{
  const csc::UINT32 TestRegisterMap[] = {
      0x000038, 0x178038, 
      0x180038, 0x188038,  0x190038, 0x198038,  0x1A0038, 0x1A8038,  0x1B0038, 0x1B8038, 
      0x1C0038, 0x1C8038,  0x1D0038, 0x1D8038,  0x1E0038, 0x1E8038,  0x1F0038, 0x1F8038 };

  const csc::UINT32 TestRegister16bitWrite[] = {
      0x0000,
      0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0020, 0x0040, 0x0080,
      0x0100, 0x0200, 0x0400, 0x0800, 0x1000, 0x2000, 0x4000, 0x8000,
      0xFFFF };

  const csc::UINT32 TestRegister32bitWrite[] = {
      0x00000000,
      0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
      0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
      0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
      0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
      0xFFFFFFFF };

  int curTestId = 0;
  int adr = 0;
  int channel = 0;
  int to  = 25;
  UINT32 data = 0;
  UINT32 dataComp = 0;
  UINT32 readData = 0;
  //char    resultName[1024]   ="result";
  std::string testName = "Testregister";
  bool isVi1 = isVi1x();

  adr = 0;      // test pci testregister
  curTestId = 1000000;
  for ( int i = 0; i < 34 ; i++ ) { // test different 32bit data
      data = TestRegister32bitWrite[i];
      dataComp = ~data;
      inst()->writeReg(slot(), TestRegisterMap[adr], data, 0);
      inst()->readReg(slot(),  TestRegisterMap[adr], readData, 0);

      newMsg();
      msg() << "PCI Adr: " << "0x" << hex << TestRegisterMap[adr] << dec;
      //msg() << " Wr: 0x" << hex << data << dec;
      // log(msg());

      //displayRegData( -1,  msg().str(),  U_HEX32,  readData, dataComp, dataComp, curTestId + adr*to);
      displayRegData(32, msg().str(), U_HEX32, readData, dataComp, dataComp, curTestId + adr*to);
      curTestId += 1000;
  }

  adr = 1;      // test levelshift testregister
  curTestId = 2000000;
  for ( int i = 0; i < 18 ; i++ ) {
      data = TestRegister16bitWrite[i];
      dataComp = ~data & 0x0000FFFF;
      inst()->writeReg(slot(), TestRegisterMap[adr], data, 0);
      inst()->readReg(slot(),  TestRegisterMap[adr], readData, 0);

      newMsg();
      msg() << "Level Adr: " << "0x" << hex << TestRegisterMap[adr] << dec;
      //msg() << " Wr: 0x" << hex << data << dec;
      //log(msg());

      //displayRegData( -1,  msg().str(),  U_HEX16,  readData, dataComp, dataComp, curTestId + adr*to);
      displayRegData(32, msg().str(), U_HEX16, readData, dataComp, dataComp, curTestId + adr*to);
  }

  for ( adr = 2; adr < 18 ; adr++ ) {   // test all channels testregister
      curTestId = 3000000; // Reset for each channel
      for ( int i = 0; i < 18 ; i++ ) {
          data = TestRegister16bitWrite[i];
          dataComp = ~data & 0x0000FFFF;
          inst()->writeReg(slot(), TestRegisterMap[adr], data, 0);
          inst()->readReg(slot(),  TestRegisterMap[adr], readData, 0);

          newMsg();
          msg() << "Channel Adr: " << "0x" << hex << TestRegisterMap[adr] << dec;
          //   msg() << " Wr: 0x" << hex << data << dec;
          //   log(msg());

          if (isVi1) {
            channel = adr-1;
          } else {
            channel = adr-2;
          }
          displayRegData(channel, msg().str(), U_HEX16, readData, dataComp, dataComp, curTestId + adr*to);
          curTestId += 1000;
      }
  }   // test all channels

  return result();
}  // TestTestRegister::test()

void Vis16TestTempSensor::initTestName()
{
  setTestName("Test Temp Sensor");
}

void Vis16TestTempSensor::registerTask()
{
    //Register("Test Temp Sensor", keTSKTYPE_DIAGNOSTICS, "11", "001", 
    //                        "Test Temperature Sensors of a VIS16 board.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestTempSensor::test()
{
    struct  sensor_t {
      int testId; const csc::UINT32 TempSensorRegister;
      double      LL;
      double      UL;
      STI_UNITS   unit;
      const char* resultName;
    };

    const  sensor_t   sensor[]  =   {
       { 1000, 0x000100,    15,  75,  U_deg_C,   "Sensor1 MB - B4 Channel 15"},
       { 2000, 0x000110,    15,  75,  U_deg_C,   "Sensor2 MB - B1 Channel 0"},
       { 3000, 0x000120,    15,  85,  U_deg_C,   "Sensor3 MB - B3 Supply" },
       { 4000, 0x000130,    15,  65,  U_deg_C,   "Sensor4 MB - B2 PCI_IF" },
       { 5000, 0x178100,    15,  65,  U_deg_C,   "Sensor1 Add-On" },
       { 6000, 0x178110,    15,  65,  U_deg_C,   "Sensor2 Add-On" },
       { 7000, 0x178120,    15,  65,  U_deg_C,   "Sensor3 Add-On" },
       { 8000, 0x178130,    15,  65,  U_deg_C,   "Sensor4 Add-On" },
    };

    int     adr = 0;
    UINT32  readData = 0;
    double  temperatur =0;
    std::string testName = "Tempsensors";

    for ( adr = 0; adr < 8 ; adr++ ) {
      inst()-> readReg(slot(),  sensor[adr].TempSensorRegister, readData,  0);

      // bit 7..15  /  0.5Grad LSB
      temperatur = readData / 128 * 0.5;

      displayDcDataAbslimit(32, sensor[adr].resultName, sensor[adr].unit, 
                               temperatur, sensor[adr].LL, sensor[adr].UL, sensor[adr].testId);
    }
    return result();
}  // TestTempSensor


void Vis16StMuxTest::initTestName()
{
  setTestName("Test Selftest Multiplexer");
}

void Vis16StMuxTest::registerTask()
{
    //Register("Test Selftest Multiplexer", keTSKTYPE_DIAGNOSTICS, "50", "002", 
    //                        "Test Selftest Multiplexer of a VIS16 board.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16StMuxTest::test()
{
  double     measFilter  = 21000;    // -1.0,   0.0,  5000,  21000
  signed int sampleCount = 10;
  double     sampleFreq  = 100000;
  double     measVoltage = 0.0;
  double     waitMeasureReady = 0;
  std::string testName = (char *) "ST Mux";
  int         ch = 0;
  int         prev_ch = 16;
  
//   enum CSCVIS16StMux {StMuxNone, StP3V3, StP2V5, StP1V8, StP1V2, StPCI_GND,
//                       StP72V, StP36V, StP24V, StN72V, StN36V, StN24V,
//                       StP15V0, StN15V0, StP6V0, StREF2V5, StSPCAL, StDAC_CH0,
//                       StN6V0_CH0_3, StN6V0_CH4_7, StN6V0_CH8_11,
//                       StN6V0_CH12_15, StREF3V0};
  
  struct  setup_t   {
    int testId; const char* resultgrpName;
    const char*   resultName;
    CSCVIS16StMux stMuxInput;
    double        waitTime;  // waittime before measurment in s
    STI_UNITS     unit;
    double        LoLimit;
    double        HiLimit;
    const char*   breaktxt;
  };

  const  setup_t   setupPar[]  =   {
      {  1000,  "",  "ADC direct GND", StMuxNone,       2e-3,  U_mV,    -5.0,      5.0,  ""  },
      {  2000,  "",  "StMux open",     StMuxNone,       5e-3,  U_mV,   -10.0,     10.0,  ""  },
      {  3000,  "",  "StP6V0",         StP6V0,          2e-3,  U_V,    5.705,    6.295,  ""  },
      {  4000,  "",  "StREF2V5",       StREF2V5,        2e-3,  U_V,     2.45,     2.55,  ""  },
      {  5000,  "",  "StSPCAL",        StSPCAL,         2e-3,  U_mV,    -5.0,      5.0,  ""  },
      {  6000,  "",  "StN6V0_CH0_3",   StN6V0_CH0_3,    2e-3,  U_V,   -6.475,    -5.76,  ""  },
      {  7000,  "",  "StN6V0_CH4_7",   StN6V0_CH4_7,    2e-3,  U_V,   -6.475,    -5.76,  ""  },
      {  8000,  "",  "StN6V0_CH8_11",  StN6V0_CH8_11,   2e-3,  U_V,   -6.475,    -5.76,  ""  },
      {  9000,  "",  "StN6V0_CH12_15", StN6V0_CH12_15,  2e-3,  U_V,   -6.475,    -5.76,  ""  },
      { 10000,  "",  "StP3V3",         StP3V3,          2e-3,  U_V,    3.249,    3.591,  ""  },
      { 11000,  "",  "StP2V5",         StP2V5,          2e-3,  U_V,    2.413,    2.667,  ""  },
      { 12000,  "",  "StP1V8",         StP1V8,          2e-3,  U_V,    1.786,    1.974,  ""  },
      { 13000,  "",  "StP1V2",         StP1V2,          2e-3,  U_V,   1.1092,   1.2508,  ""  },
      { 14000,  "",  "StPCI_GND",      StPCI_GND,       2e-3,  U_V,   -500.0,    500.0,  ""  },
      { 15000,  "",  "StP72V",         StP72V,          2e-3,  U_V,   69.825,   77.175,  ""  },
      { 16000,  "",  "StN72V",         StN72V,          2e-3,  U_V,  -77.175,  -69.825,  ""  },
      { 17000,  "",  "StP36V",         StP36V,          2e-3,  U_V,   32.585,   36.015,  ""  },
      { 18000,  "",  "StN36V",         StN36V,          2e-3,  U_V,  -36.015,  -32.585,  ""  },
      { 19000,  "",  "StP24V",         StP24V,          2e-3,  U_V,   23.275,   25.725,  ""  },
      { 20000,  "",  "StN24V",         StN24V,          2e-3,  U_V,  -25.725,  -23.275,  ""  },
      { 21000,  "",  "StP15V0",        StP15V0,         2e-3,  U_V,    14.25,    15.75,  ""  },
      { 22000,  "",  "StN15V0",        StN15V0,         2e-3,  U_V,   -15.75,   -14.25,  ""  },
      { 23000,  "",  "StREF3V0",       StREF3V0,        2e-3,  U_V,     2.94,     3.06,  ""  },
      { 24000,  "",  "StMux open",     StMuxNone,      10e-3,  U_mV,   -50.0,     50.0,  ""  }
  };    

  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  inst()->setMeasMode(sig(), ST_MUX);
  inst()->setMeasFilter(sig(), measFilter);
  inst()->setDelay(sig(), 0.0);
  inst()->setSampleFrequency(sig(), sampleFreq);

  inst()->setMultiple(sig(), sampleCount);
//inst()->setPeriods(sig(), 1);

  inst()->setExtMeasTrigger(sig(), T_Soft);
  PhxUtils::DmdBus_waitMilliSecDly(slot(),1);


  // --------------------------   measure direct Ground at ADC input              
  inst()->setMeasFilter(sig(), -1);      // set measfilter input to GND
  PhxUtils::DmdBus_waitMilliSecDly(slot(),0.1);

  bool localRes;
  ML_BEGIN
    localRes = true;
   
    measVoltage = measVoltage * inst()->getStMuxFactor(slot());
    triggerAndMeasure(sig(), setupPar[0].waitTime , waitMeasureReady);
   
SERIAL_CHANNEL_LOOP_BEGIN
    if(prev_ch != ch) 
    {
      setChannel(ch);
      double timeoutS(0.01);
      bool measureCompleted(true);
      inst()->getMeasuredValue(sig(ch),0,timeoutS,measVoltage,measureCompleted);
      if(measureCompleted == false) {
          cout << "Vis16StMuxTest::test: getMeasuredValue timed out" << endl;
          setResult(false);
      }
      measVoltage = measVoltage * inst()->getStMuxFactor(slot());
      localRes &= displayDcDataAbslimit(ch, setupPar[0].resultName, setupPar[0].unit,
                      measVoltage, setupPar[0].LoLimit, setupPar[0].HiLimit,
                      setupPar[0].testId);
      prev_ch = ch;
    }
SERIAL_CHANNEL_LOOP_END
    prev_ch = 16;
   
//    if (channel() != allChannels()) {    // single channel
//       std::vector<int>::const_iterator ch;
//       for(ch = chList.begin(); ch != chList.end();++ch)
//       {
//          measVoltage = measVoltage * inst()->getStMuxFactor(slot());
//          measVoltage = triggerAndMeasure(sig(*ch), setupPar[0].waitTime , waitMeasureReady);
//          localRes &= displayDcData(*ch, testName, testNameflag, setupPar[0].resultName, setupPar[0].unit, 3,
//                        setupPar[0].expectValue, measVoltage,
//                        0,0,1, setupPar[0].fsrError, setupPar[0].fsRange, hdrFlag, 0);
//       }
//    }
//    else {
//       measVoltage = triggerAndMeasure(sig(), setupPar[0].waitTime , waitMeasureReady);
//       std::vector<int>::const_iterator ch;
//       for(ch = chList.begin(); ch != chList.end();++ch)
//       {
//          inst()->getMeasuredValue( sig(*ch),0,measVoltage);
//          measVoltage = measVoltage * inst()->getStMuxFactor(slot());
// //          measVoltage = normToUnit ( setupPar[0].unit, measVoltage);
//          localRes &= displayDcData(*ch, testName, testNameflag, setupPar[0].resultName, setupPar[0].unit, 3,
//                        setupPar[0].expectValue, measVoltage,
//                        0,0,1, setupPar[0].fsrError, setupPar[0].fsRange, hdrFlag, 0);
//       }  // read each channel
//    }
  ML_END(localRes);
  inst()->setMeasFilter(sig(), measFilter);
   
  for ( int input = 1; input < 24 ; input++ )   {
    ML_BEGIN
      localRes = true;
      inst()->setStMux(slot(), setupPar[input].stMuxInput);

      triggerAndMeasure(sig(), setupPar[input].waitTime , waitMeasureReady);

SERIAL_CHANNEL_LOOP_BEGIN
      if(prev_ch != ch) // Iterate through each selected iPin
      {
        setChannel(ch);
        double timeoutS(0.01);
        bool measureCompleted(true);
        inst()->getMeasuredValue(sig(ch),0,timeoutS,measVoltage,measureCompleted);
        if(measureCompleted == false) {
            cout << "Vis16StMuxTest::test: getMeasuredValue timed out" << endl;
            setResult(false);
        }
        measVoltage = measVoltage * inst()->getStMuxFactor(slot());
        localRes &= displayDcDataAbslimit(ch, setupPar[input].resultName, setupPar[input].unit,
                        measVoltage, setupPar[input].LoLimit, setupPar[input].HiLimit,
                        setupPar[input].testId);
        prev_ch = ch;
      }
SERIAL_CHANNEL_LOOP_END
    prev_ch = 16;
      
//       if (channel() != allChannels()) {
//          std::vector<int>::const_iterator ch;
//          for(ch = chList.begin(); ch != chList.end();++ch)   {
//             measVoltage = triggerAndMeasure(sig(*ch), setupPar[input].waitTime , waitMeasureReady);
//             measVoltage = measVoltage * inst()->getStMuxFactor(slot());
// 
//             localRes &= displayDcData(*ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                        setupPar[input].expectValue, measVoltage,
//                        0,0,1, setupPar[input].fsrError, setupPar[input].fsRange, hdrFlag, 0);
//          }
//       }
//       else {
//          measVoltage = triggerAndMeasure(sig(), setupPar[input].waitTime , waitMeasureReady);
//          std::vector<int>::const_iterator ch;
//          for(ch = chList.begin(); ch != chList.end();++ch)   {
//             inst()->getMeasuredValue( sig(*ch),0,measVoltage);
//             measVoltage = measVoltage * inst()->getStMuxFactor(slot());
// //              measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
//             localRes &= displayDcData( *ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                            setupPar[input].expectValue, measVoltage,
//                            0,0,1, setupPar[input].fsrError, setupPar[input].fsRange, hdrFlag, 0);
//          }  // read each channel
//       }
    ML_END(localRes);
  }  // for all inputs
      
  inst()->setStMux(slot(), StMuxNone);
  return result();
}

void Vis16TestMeasureTestSingle::initTestName()
{
  setTestName("Test Single Measurement");
}

void Vis16TestMeasureTestSingle::registerTask()
{
    //Register("Test Single Measurement", keTSKTYPE_DIAGNOSTICS, "60", "002", 
    //                        "Test Single Measurement Capabilities of a VIS16 board.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestMeasureTestSingle::test()
{
  signed int shortForceSense = 1;  
  double     iRange = 0.030;
  double     pClamp = 0.0250;
  double     nClamp = -0.020;
  double     measFilter = 21000;    // -1.0,   0.0,  5000,  21000
  signed int sampleCount = 1;    // single measurement
  double     sampleFreq  = 100000;    // in Hz
  double     maxFsrError;
  double     waitMeasureReady = 0;
  signed int testNr = 1;      // number of  measurements per voltage
  double     measVoltage = 0.0;
  int         ch = 0;
  int         prev_ch = 16;

  std::string testName = "Single Meas";
   
  struct setup_t {
    int testId; const char* resultgrpName;
    const char* resultName;
    double      voltage;
    double      vRange;
    double      waitTime;  // waittime before measurement in s
    double      expectValue;
    STI_UNITS   unit;
    double      fsRange;  //fsr Range for limit calculation
    double      fsrError;  //fsr error regarding fsrRange
    double      fsrErrorInt;  //fsr error regarding fsrRange
    const char* breaktxt;
  };

  //               resultname,                  volt,   VR,   wait,  expect,  unit,    FSR, error, errorInt,  message

  const  setup_t   setupPar[]  =   {
    {  1000, "",  "V= +2.0V  VR= 2V IR=30mA",    2.0,  2.0,  10e-3,     2.0,   U_V,    4.0,   0.2,   0.1,   ""  },
    {  2000, "",  "V= +1.0V  VR= 2V IR=30mA",    1.0,  2.0,  10e-3,     1.0,   U_V,    4.0,   0.2,   0.1,   ""  },
    {  3000, "",  "V= +0.0V  VR= 2V IR=30mA",    0.0,  2.0,  10e-3,     0.0,  U_mV,    4.0,   0.2,   0.1,   ""  },
    {  4000, "",  "V= -1.0V  VR= 2V IR=30mA",   -1.0,  2.0,  10e-3,    -1.0,   U_V,    4.0,   0.2,   0.1,   ""  },
    {  5000, "",  "V= -2.0V  VR= 2V IR=30mA",   -2.0,  2.0,  10e-3,    -2.0,   U_V,    4.0,   0.2,   0.1,   ""  },

    {  6000, "",  "V= +6.0V  VR= 6V IR=30mA",    6.0,  6.0,  10e-3,     6.0,   U_V,   12.0,   0.2,   0.1,   ""  },
    {  7000, "",  "V= +5.0V  VR= 6V IR=30mA",    5.0,  6.0,  10e-3,     5.0,   U_V,   12.0,   0.2,   0.1,   ""  },
    {  8000, "",  "V= +0.0V  VR= 6V IR=30mA",    0.0,  6.0,  10e-3,     0.0,  U_mV,   12.0,   0.2,   0.1,   ""  },
    {  9000, "",  "V= -5.0V  VR= 6V IR=30mA",   -5.0,  6.0,  10e-3,    -5.0,   U_V,   12.0,   0.2,   0.1,   ""  },
    { 10000, "",  "V= -6.0V  VR= 6V IR=30mA",   -6.0,  6.0,  10e-3,    -6.0,   U_V,   12.0,   0.2,   0.1,   ""  },

    { 11000, "",  "V=+20.0V  VR=20V IR=30mA",   20.0,  20.0,  10e-3,   20.0,   U_V,   40.0,   0.2,   0.1,   ""  },
    { 12000, "",  "V=+19.0V  VR=20V IR=30mA",   19.0,  20.0,  10e-3,   19.0,   U_V,   40.0,   0.2,   0.1,   ""  },
    { 13000, "",  "V= +0.0V  VR=20V IR=30mA",    0.0,  20.0,  10e-3,    0.0,  U_mV,   40.0,   0.2,   0.1,   ""  },
    { 14000, "",  "V=-19.0V  VR=20V IR=30mA",  -19.0,  20.0,  10e-3,  -19.0,   U_V,   40.0,   0.2,   0.1,   ""  },
    { 15000, "",  "V=-20.0V  VR=20V IR=30mA",  -20.0,  20.0,  10e-3,  -20.0,   U_V,   40.0,   0.2,   0.1,   ""  },

    { 16000, "",  "V=+60.0V  VR=60V IR=30mA",   60.0,  60.0,  10e-3,   60.0,   U_V,  120.0,   0.2,   0.1,   ""  },
    { 17000, "",  "V=+55.0V  VR=60V IR=30mA",   55.0,  60.0,  10e-3,   55.0,   U_V,  120.0,   0.2,   0.1,   ""  },
    { 18000, "",  "V= +0.0V  VR=60V IR=30mA",    0.0,  60.0,  10e-3,    0.0,  U_mV,  120.0,   0.2,   0.1,   ""  },
    { 19000, "",  "V=-55.0V  VR=60V IR=30mA",  -55.0,  60.0,  10e-3,  -55.0,   U_V,  120.0,   0.2,   0.1,   ""  },
    { 20000, "",  "V=-60.0V  VR=60V IR=30mA",  -60.0,  60.0,  10e-3,  -60.0,   U_V,  120.0,   0.2,   0.1,   ""  }
  };
   
  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  inst()->setIClamp(sig(), iRange, pClamp, nClamp);

  if (shortForceSense==1)
       inst()->linkFS(sig());
  else inst()->unlinkFS(sig());

  inst()->setSlewRate(sig(), Fast);
  inst()->setSettlingTime(sig(), Fast);

  inst()->setVForce(sig(), 2, 0);
  inst()->setOGateLow(sig(), On);
  inst()->setOGateHigh(sig(), On);
  PhxUtils::DmdBus_waitMilliSecDly(slot(),5);
  inst()->setVIGates(sig(), On, On);

  inst()->setMeasMode(sig(), Voltage);
  inst()->setMeasFilter(sig(), measFilter);
  inst()->setDelay(sig(), 0.0);
  inst()->setSampleFrequency(sig(), sampleFreq);
  inst()->setMultiple(sig(), sampleCount);
//inst()->setPeriods(sig(), 1);
  inst()->setExtMeasTrigger(sig(), T_Soft);

  bool localRes;
  for ( int input = 0; input < 20 ; input++ ) {    // loop over all voltages and ranges
    inst()->setVForce(sig(), setupPar[input].vRange, setupPar[input].voltage);

    for ( int i = 0; i < testNr ; i++ ) {
      ML_BEGIN
        localRes = true;
        maxFsrError = setupPar[input].fsrError;      // temp later with internal error
        triggerAndMeasure(sig(), setupPar[input].waitTime , waitMeasureReady);
SERIAL_CHANNEL_LOOP_BEGIN
        if(prev_ch != ch) // Iterate through each selected iPin
        {
          setChannel(ch);
          double timeoutS(0.01);
          bool measureCompleted(true);
          inst()->getMeasuredValue(sig(ch),0,timeoutS,measVoltage,measureCompleted);
          if(measureCompleted == false) {
              cout << "Vis16TestMeasureTestSingle::test: getMeasuredValue timed out" << endl;
              setResult(false);
          }
          measVoltage = measVoltage * inst()->getStMuxFactor(slot());
//        measVoltage = normToUnit (setupPar[input].unit, measVoltage);
          localRes &= displayDcData(ch, setupPar[input].resultName, setupPar[input].unit,
                                    setupPar[input].expectValue, measVoltage,
                                    0,0,1, maxFsrError, setupPar[input].fsRange, setupPar[input].testId);
          prev_ch = ch;
        }
SERIAL_CHANNEL_LOOP_END
      prev_ch = 16;
      ML_END(localRes);
//          if (channel() != allChannels()) {
//             std::vector<int>::const_iterator ch;
//             for(ch = chList.begin(); ch != chList.end();++ch)   {
//                measVoltage = triggerAndMeasure(sig(*ch), setupPar[input].waitTime , waitMeasureReady);
//                displayDcData(*ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                           setupPar[input].expectValue, measVoltage,
//                           0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
//             }
//          }
//          else {
//             triggerAndMeasure(sig(), setupPar[input].waitTime , waitMeasureReady);
//             std::vector<int>::const_iterator ch;
//             for(ch = chList.begin(); ch != chList.end();++ch)   {
//                inst()->getMeasuredValue( sig(*ch),0,measVoltage);
//                measVoltage = measVoltage * inst()->getStMuxFactor(slot());
// //           measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
//                displayDcData( *ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                               setupPar[input].expectValue, measVoltage,
//                               0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
//             }  // read each channel
//          } // for i=0.. nr of tests
    }  // for
  }  // for all input parameter

  gateOffVMode(sig());
  inst()->setOGateHigh(sig(), Off);
  inst()->setOGateLow(sig(), Off);
  inst()->unlinkFS(sig());
  return result();
}

void Vis16TestMeasureTestMultiple::initTestName()
{
  setTestName("Test Multiple Measurement");
}

void Vis16TestMeasureTestMultiple::registerTask()
{
    //Register("Test Multiple Measurement", keTSKTYPE_DIAGNOSTICS, "61", "002", 
    //                        "Test Multiple Measurement Capabilities of a VIS16 board.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestMeasureTestMultiple::test()
{
  signed int shortForceSense = 1;
  double     iRange = 0.030;
  double     pClamp = 0.0250;
  double     nClamp = -0.020;
  double     measFilter = 21000;    // -1.0,   0.0,  5000,  21000
  signed int sampleCount = 10;    // single measurement
  double     sampleFreq  = 100000;    // in Hz
  double     waitMeasureReady = 0;
  double     measVoltage = 0.0;
  int         ch = 0;
  int         prev_ch = 16;

  std::string testName = "Multiple Meas";

  struct  setup_t {
    int testId; const char* resultgrpName;
    const char* resultName;
    double      voltage;
    double      vRange;
    double      waitTime;  // waittime before measurement in s
    double      expectValue;
    STI_UNITS   unit;
    double      fsRange;      //fsr Range for limit calculation
    double      fsrError;     //fsr error regarding fsrRange
    double      fsrErrorInt;  //fsr error regarding fsrRange
    const char* breaktxt;
  };

  //                  resultname                  volt,    VR,   wait, expect, unit,   FSR, error, errorInt, message

  const  setup_t setupPar[] = {
      {  1000, "",  "V= +2.0V  VR= 2V IR=30mA",    2.0,   2.0,  10e-3,   2.0,   U_V,    4.0,  0.2,  0.1,   ""  },
      {  2000, "",  "V= +1.0V  VR= 2V IR=30mA",    1.0,   2.0,  10e-3,   1.0,   U_V,    4.0,  0.2,  0.1,   ""  },
      {  3000, "",  "V= +0.0V  VR= 2V IR=30mA",    0.0,   2.0,  10e-3,   0.0,  U_mV,    4.0,  0.2,  0.1,   ""  },
      {  4000, "",  "V= -1.0V  VR= 2V IR=30mA",   -1.0,   2.0,  10e-3,  -1.0,   U_V,    4.0,  0.2,  0.1,   ""  },
      {  5000, "",  "V= -2.0V  VR= 2V IR=30mA",   -2.0,   2.0,  10e-3,  -2.0,   U_V,    4.0,  0.2,  0.1,   ""  },

      {  6000, "",  "V= +6.0V  VR= 6V IR=30mA",    6.0,   6.0,  10e-3,   6.0,   U_V,   12.0,  0.2,  0.1,   ""  },
      {  7000, "",  "V= +5.0V  VR= 6V IR=30mA",    5.0,   6.0,  10e-3,   5.0,   U_V,   12.0,  0.2,  0.1,   ""  },
      {  8000, "",  "V= +0.0V  VR= 6V IR=30mA",    0.0,   6.0,  10e-3,   0.0,  U_mV,   12.0,  0.2,  0.1,   ""  },
      {  9000, "",  "V= -5.0V  VR= 6V IR=30mA",   -5.0,   6.0,  10e-3,  -5.0,   U_V,   12.0,  0.2,  0.1,   ""  },
      { 10000, "",  "V= -6.0V  VR= 6V IR=30mA",   -6.0,   6.0,  10e-3,  -6.0,   U_V,   12.0,  0.2,  0.1,   ""  },

      { 11000, "",  "V=+20.0V  VR=20V IR=30mA",   20.0,  20.0,  10e-3,  20.0,   U_V,   40.0,  0.2,  0.1,   ""  },
      { 12000, "",  "V=+19.0V  VR=20V IR=30mA",   19.0,  20.0,  10e-3,  19.0,   U_V,   40.0,  0.2,  0.1,   ""  },
      { 13000, "",  "V= +0.0V  VR=20V IR=30mA",    0.0,  20.0,  10e-3,   0.0,  U_mV,   40.0,  0.2,  0.1,   ""  },
      { 14000, "",  "V=-19.0V  VR=20V IR=30mA",  -19.0,  20.0,  10e-3, -19.0,   U_V,   40.0,  0.2,  0.1,   ""  },
      { 15000, "",  "V=-20.0V  VR=20V IR=30mA",  -20.0,  20.0,  10e-3, -20.0,   U_V,   40.0,  0.2,  0.1,   ""  },

      { 16000, "",  "V=+60.0V  VR=60V IR=30mA",   60.0,  60.0,  10e-3,  60.0,   U_V,  120.0,  0.2,  0.1,   ""  },
      { 17000, "",  "V=+55.0V  VR=60V IR=30mA",   55.0,  60.0,  10e-3,  55.0,   U_V,  120.0,  0.2,  0.1,   ""  },
      { 18000, "",  "V= +0.0V  VR=60V IR=30mA",    0.0,  60.0,  10e-3,   0.0,  U_mV,  120.0,  0.2,  0.1,   ""  },
      { 19000, "",  "V=-55.0V  VR=60V IR=30mA",  -55.0,  60.0,  10e-3, -55.0,   U_V,  120.0,  0.2,  0.1,   ""  },
      { 20000, "",  "V=-60.0V  VR=60V IR=30mA",  -60.0,  60.0,  10e-3, -60.0,   U_V,  120.0,  0.2,  0.1,   ""  }
  };

//inst()->setMemoryConfiguration(sig(),4,1,1,2);  // set wavememory   !!!!!! temp
//inst()->setSupplyRanges(sig(),  posSupply, negSupply );

  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  inst()->setIClamp(sig(), iRange, pClamp, nClamp);

  if ( shortForceSense == 1 )
       inst()->linkFS(sig());
  else inst()->unlinkFS(sig());

  inst()->setSlewRate(sig(), Fast);
  inst()->setSettlingTime(sig(), Fast);

  inst()->setVForce(sig(), 2, 0);
  inst()->setOGateLow(sig(), On);
  inst()->setOGateHigh(sig(), On);
  PhxUtils::DmdBus_waitMilliSecDly(slot(),5);
  inst()->setVIGates(sig(), On, On);

  inst()->setMeasMode(sig(), Voltage);
  inst()->setMeasFilter(sig(), measFilter);
  inst()->setDelay(sig(), 0.0);
  inst()->setSampleFrequency(sig(), sampleFreq);
  inst()->setMultiple(sig(), sampleCount);
//inst()->setPeriods(sig(), 1);
  inst()->setExtMeasTrigger(sig(), T_Soft);

  bool localRes;
  for ( int input = 0; input < 20 ; input++ ) {    // loop over all voltages and ranges
    inst()->setVForce(sig(), setupPar[input].vRange, setupPar[input].voltage);
    ML_BEGIN
      localRes = true;
      triggerAndMeasure(sig(), setupPar[input].waitTime , waitMeasureReady);
      
SERIAL_CHANNEL_LOOP_BEGIN
      if(prev_ch != ch) // Iterate through each selected iPin
      {
        setChannel(ch);
        double timeoutS(0.01);
        bool measureCompleted(true);
        inst()->getMeasuredValue(sig(ch),0,timeoutS,measVoltage,measureCompleted);
        if(measureCompleted == false) {
            cout << "Vis16TestMeasureTestMultiple::test: getMeasuredValue timed out" << endl;
            setResult(false);
        }
//      measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
        localRes &= displayDcData(ch, setupPar[input].resultName, setupPar[input].unit,
                      setupPar[input].expectValue, measVoltage,
                      0,0,1, setupPar[input].fsrError, setupPar[input].fsRange, setupPar[input].testId);
        prev_ch = ch;
      }
SERIAL_CHANNEL_LOOP_END
      prev_ch = 16;
    ML_END(localRes);
//       for ( int i = 0; i < testNr ; i++ ) {
// 
//          maxFsrError = setupPar[input].fsrError;      // temp later with internal error
// 
//          if (channel() != allChannels()) {
//             std::vector<int>::const_iterator ch;
//             for(ch = chList.begin(); ch != chList.end();++ch)   {
//                measVoltage = triggerAndMeasure(sig(*ch), setupPar[input].waitTime , waitMeasureReady);
//                displayDcData(*ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                           setupPar[input].expectValue, measVoltage,
//                           0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
//             }
//          }
//          else {
//             measVoltage = triggerAndMeasure(sig(), setupPar[input].waitTime , waitMeasureReady);
//             std::vector<int>::const_iterator ch;
//             for(ch = chList.begin(); ch != chList.end();++ch)   {
//                inst()->getMeasuredValue( sig(*ch),0,measVoltage);
// //           measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
//                displayDcData( *ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                               setupPar[input].expectValue, measVoltage,
//                               0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
//             }  // read each channel
//          } // for i=0.. nr of tests
//      }  // for
  }  // for all input parameter

  gateOffVMode(sig());
  inst()->setOGateHigh(sig(), Off);
  inst()->setOGateLow(sig(), Off);
  inst()->unlinkFS(sig());
  return true;
}

void Vis16TestMeasureTestPeriod::initTestName()
{
  setTestName("Test Periodic Measurement");
}

void Vis16TestMeasureTestPeriod::registerTask()
{
    //Register("Test Periodic Measurement", keTSKTYPE_DIAGNOSTICS, "62", "002", 
    //                        "Test Periodic Measurement Capabilities of a VIS16 board.");

    //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestMeasureTestPeriod::test()
{
  signed int shortForceSense = 1;
  double     iRange = 0.030;
  double     pClamp = 0.0250;
  double     nClamp = -0.020;
  double     measFilter = 21000;    // -1.0,   0.0,  5000,  21000
//signed int sampleCount = 10;    // single measurement
  signed int periodCount = 1;
  double     sampleFreq  = 100000;    // in Hz
  double     maxFsrError;
  double     waitMeasureReady = 0;
  signed int testNr = 1;      // number of  measurements per voltage
  double     measVoltage = 0.0;
  int         ch = 0;
  int         prev_ch = 16;

  std::string testName = "Periodic Meas";
   
  struct setup_t {
    int testId; const char* resultgrpName;
    const char* resultName;
    double      voltage;
    double      vRange;
    double      waitTime;  // waittime before measurement in s
    double      expectValue;
    STI_UNITS   unit;
    double      fsRange;      //fsr Range for limit calculation
    double      fsrError;     //fsr error regarding fsrRange
    double      fsrErrorInt;  //fsr error regarding fsrRange
    const char* breaktxt;
  };

  //                    resultname                volt,    VR,   wait, expect, unit,   FSR, error, errorInt, message

  const  setup_t   setupPar[]  =   {
      {  1000, "",  "V= +2.0V  VR= 2V IR=30mA",    2.0,   2.0,  10e-3,   2.0,   U_V,   4.0,  0.2,  0.1,   ""  },
      {  2000, "",  "V= +1.0V  VR= 2V IR=30mA",    1.0,   2.0,  10e-3,   1.0,   U_V,   4.0,  0.2,  0.1,   ""  },
      {  3000, "",  "V= +0.0V  VR= 2V IR=30mA",    0.0,   2.0,  10e-3,   0.0,  U_mV,   4.0,  0.2,  0.1,   ""  },
      {  4000, "",  "V= -1.0V  VR= 2V IR=30mA",   -1.0,   2.0,  10e-3,  -1.0,   U_V,   4.0,  0.2,  0.1,   ""  },
      {  5000, "",  "V= -2.0V  VR= 2V IR=30mA",   -2.0,   2.0,  10e-3,  -2.0,   U_V,   4.0,  0.2,  0.1,   ""  },

      {  6000, "",  "V= +6.0V  VR= 6V IR=30mA",    6.0,   6.0,  10e-3,   6.0,   U_V,  12.0,  0.2,  0.1,   ""  },
      {  7000, "",  "V= +5.0V  VR= 6V IR=30mA",    5.0,   6.0,  10e-3,   5.0,   U_V,  12.0,  0.2,  0.1,   ""  },
      {  8000, "",  "V= +0.0V  VR= 6V IR=30mA",    0.0,   6.0,  10e-3,   0.0,  U_mV,  12.0,  0.2,  0.1,   ""  },
      {  9000, "",  "V= -5.0V  VR= 6V IR=30mA",   -5.0,   6.0,  10e-3,  -5.0,   U_V,  12.0,  0.2,  0.1,   ""  },
      { 10000, "",  "V= -6.0V  VR= 6V IR=30mA",   -6.0,   6.0,  10e-3,  -6.0,   U_V,  12.0,  0.2,  0.1,   ""  },

      { 11000, "",  "V=+20.0V  VR=20V IR=30mA",   20.0,  20.0,  10e-3,  20.0,   U_V,  40.0,  0.2,  0.1,   ""  },
      { 12000, "",  "V=+19.0V  VR=20V IR=30mA",   19.0,  20.0,  10e-3,  19.0,   U_V,  40.0,  0.2,  0.1,   ""  },
      { 13000, "",  "V= +0.0V  VR=20V IR=30mA",    0.0,  20.0,  10e-3,   0.0,  U_mV,  40.0,  0.2,  0.1,   ""  },
      { 14000, "",  "V=-19.0V  VR=20V IR=30mA",  -19.0,  20.0,  10e-3, -19.0,   U_V,  40.0,  0.2,  0.1,   ""  },
      { 15000, "",  "V=-20.0V  VR=20V IR=30mA",  -20.0,  20.0,  10e-3, -20.0,   U_V,  40.0,  0.2,  0.1,   ""  },

      { 16000, "",  "V=+60.0V  VR=60V IR=30mA",   60.0,  60.0,  10e-3,  60.0,   U_V, 120.0,  0.2,  0.1,   ""  },
      { 17000, "",  "V=+55.0V  VR=60V IR=30mA",   55.0,  60.0,  10e-3,  55.0,   U_V, 120.0,  0.2,  0.1,   ""  },
      { 18000, "",  "V= +0.0V  VR=60V IR=30mA",    0.0,  60.0,  10e-3,   0.0,  U_mV, 120.0,  0.2,  0.1,   ""  },
      { 19000, "",  "V=-55.0V  VR=60V IR=30mA",  -55.0,  60.0,  10e-3, -55.0,   U_V, 120.0,  0.2,  0.1,   ""  },
      { 20000, "",  "V=-60.0V  VR=60V IR=30mA",  -60.0,  60.0,  10e-3, -60.0,   U_V, 120.0,  0.2,  0.1,   ""  }
  };

  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

//inst()->setSupplyRanges(sig(),  posSupply, negSupply );

  inst()->setIClamp(sig(), iRange, pClamp, nClamp);

  if ( shortForceSense == 1 )
       inst()->linkFS(sig());
  else inst()->unlinkFS(sig());

  inst()->setSlewRate(sig(), Fast);
  inst()->setSettlingTime(sig(), Fast);

  inst()->setVForce(sig(), 2, 0);
  inst()->setOGateLow(sig(), On);
  inst()->setOGateHigh(sig(), On);
  PhxUtils::DmdBus_waitMilliSecDly(slot(),5);
  inst()->setVIGates(sig(), On, On);

  inst()->setMeasMode(sig(), Voltage);
  inst()->setMeasFilter(sig(), measFilter);
  inst()->setDelay(sig(), 0.0);
  inst()->setSampleFrequency(sig(), sampleFreq);
//inst()->setMultiple(sig(), sampleCount);
  inst()->setPeriods(sig(), periodCount);
  inst()->setExtMeasTrigger(sig(), T_Soft);

  bool localRes;
  for ( int input = 0; input < 20 ; input++ ) {    // loop over all voltages and ranges
    inst()->setVForce(sig(), setupPar[input].vRange, setupPar[input].voltage);

    for ( int i = 0; i < testNr ; i++ ) {
      maxFsrError = setupPar[input].fsrError;      // temp later with internal error

      ML_BEGIN
        localRes = true;
        triggerAndMeasure(sig(), setupPar[input].waitTime , waitMeasureReady);
SERIAL_CHANNEL_LOOP_BEGIN
        if(prev_ch != ch) // Iterate through each selected iPin
        {
          setChannel(ch);
          double timeoutS(0.01);
          bool measureCompleted(true);
          inst()->getMeasuredValue(sig(ch),0,timeoutS,measVoltage,measureCompleted);
          if(measureCompleted == false) {
              cout << "Vis16TestMeasureTestPeriod::test: getMeasuredValue timed out" << endl;
              setResult(false);
          }
          measVoltage = measVoltage * inst()->getStMuxFactor(slot());
//        measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
          localRes &= displayDcData(ch, setupPar[input].resultName, setupPar[input].unit,
                         setupPar[input].expectValue, measVoltage,
                         0,0,1, maxFsrError, setupPar[input].fsRange, setupPar[input].testId);
          prev_ch = ch;
        }
SERIAL_CHANNEL_LOOP_END
      prev_ch = 16;
      ML_END(localRes);
//          if (channel() != allChannels()) {
//             std::vector<int>::const_iterator ch;
//             for(ch = chList.begin(); ch != chList.end();++ch)   {
//                measVoltage = triggerAndMeasure(sig(*ch), setupPar[input].waitTime , waitMeasureReady);
//                displayDcData(*ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                           setupPar[input].expectValue, measVoltage,
//                           0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
//             }
//          }
//          else {
//             measVoltage = triggerAndMeasure(sig(), setupPar[input].waitTime , waitMeasureReady);
//             std::vector<int>::const_iterator ch;
//             for(ch = chList.begin(); ch != chList.end();++ch)   {
//                measVoltage = measVoltage * inst()->getStMuxFactor(slot());
// //           measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
//                displayDcData( *ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                               setupPar[input].expectValue, measVoltage,
//                               0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
//             }  // read each channel
//          } // for i=0.. nr of tests
    }  // for
  }  // for all input parameter

  gateOffVMode(sig());
  inst()->setOGateHigh(sig(), Off);
  inst()->setOGateLow(sig(), Off);
  inst()->unlinkFS(sig());

  return true;
}

void Vis16TestPulsedMeasurement::initTestName()
{
  setTestName("Test Pulsed Measurement");
}

void Vis16TestPulsedMeasurement::registerTask()
{
   //Register("Test Pulsed Measurement", keTSKTYPE_DIAGNOSTICS, "90", "002", 
   //         "Test Pulsed Measurement - Force Voltage & Measure Voltage");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestPulsedMeasurement::test()
{
  double     iRange = 0.030;
  double     pClamp = 0.0250;
  double     nClamp = -0.020;
  double     measFilter = 21000;    // -1.0,   0.0,  5000,  21000
  signed int sampleCount = 1;
  double     sampleFreq  = 20000;    // in kHz
//double  maxErrorFS = (1.5  *2/100);  //  = x   *2/100    x=  max FSR error in % for limit calculation

  double waitMeasureReady = (sampleCount * (1/sampleFreq)) ;   // s
  double expectResult = 0.0;
  double vgtDelay  = 0;
  double vgtPulse  = 0;
  double igtDelay  = 0;
  double igtPulse  = 0;
  double measDelay = 0;
  int         ch = 0;
  int         prev_ch = 16;

  struct setup_t {
    int testId; const char* resultName;
    double    measDelay;  // delaytime for measurement
    double    LL;
    double    UL;
    STI_UNITS unit;
  };

  const  setup_t   setupPar[]  =   {
      { 1000, "5V Pulse  before Pulse",   0.7e-3,  -30e-3,  30e-3,  U_mV },
      { 2000, "5V Pulse  mid    Pulse",   1.5e-3,   4.930,  5.030,  U_V  },
      { 3000, "5V Pulse  after  Pulse",   3.4e-3,  -25e-3,  25e-3,  U_mV },
  };

  signed int testNr = 3;    // number of  measurements per voltage
  double     measVoltage = 0.0;
  std::string testName = "Pulsed Meas";

  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  inst()->setIClamp(sig(), iRange, pClamp, nClamp);

  double vRange = 6.0;
  double voltage = 0;
  inst()->setVForce(sig(), vRange, voltage);
  inst()->setOGateLow(sig(), On);
  inst()->setOGateHigh(sig(), On);
  PhxUtils::DmdBus_waitSecDly(slot(),5e-3);

  inst()->setMeasMode(sig(), Voltage);
  inst()->setMeasFilter(sig(), measFilter);
  inst()->setSampleFrequency(sig(), sampleFreq);
  inst()->setMultiple(sig(), sampleCount);

  inst()->linkFS(sig());      // short internal force & sense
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


  voltage = 5; vRange = 6; pClamp = 25E-3; nClamp = -25E-3; iRange = 30E-3;
  expectResult=(5);        measDelay = 2e-3;
  vgtDelay = 1e-3;    vgtPulse = 2e-3;
  igtDelay = 0.5e-3;  igtPulse = 3e-3;
  waitMeasureReady = 10e-3+measDelay + (sampleCount * (1/sampleFreq)) ;   // s

  inst()->setIClamp(sig(), iRange, pClamp, nClamp);
  inst()->setVForce(sig(), vRange, voltage);
  inst()->setDelay(sig(), measDelay);
  inst()->setVGateTimer(sig(), vgtDelay, vgtPulse, T_Soft);
  inst()->setIGateTimer(sig(), igtDelay, igtPulse, T_Soft);

  bool localRes;
  // open source and measure voltage
  for ( int i = 0; i < testNr ; i++ )   {
    for ( int input = 0; input < 3 ; input++ ) {    // loop over all tests
      expectResult=(0);        measDelay = 0.7e-3;  // before pulse
      inst()->setDelay(sig(), setupPar[input].measDelay);
      ML_BEGIN
        localRes = true;
        triggerAndMeasure(sig(), 0.0, waitMeasureReady);
SERIAL_CHANNEL_LOOP_BEGIN
        if(prev_ch != ch) // Iterate through each selected iPin
        {
          setChannel(ch);
          double timeoutS(0.01);
          bool measureCompleted(true);
          inst()->getMeasuredValue(sig(ch),0,timeoutS,measVoltage,measureCompleted);
          if(measureCompleted == false) {
              cout << "Vis16TestPulsedMeasurement::test: getMeasuredValue timed out" << endl;
              setResult(false);
          }
          localRes &= displayDcDataAbslimit(ch, setupPar[input].resultName, setupPar[input].unit, 
                                 measVoltage, setupPar[input].LL, setupPar[input].UL, setupPar[input].testId);   
          prev_ch = ch;
        }
SERIAL_CHANNEL_LOOP_END
      prev_ch = 16;
      ML_END(localRes);
//          if (channel() != allChannels()) {
//             std::vector<int>::const_iterator ch;
//             for(ch = chList.begin(); ch != chList.end();++ch)   {
//                measVoltage = triggerAndMeasure(sig(*ch), 0.0, waitMeasureReady);
//                displayDcDataAbslimit( *ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                                    measVoltage, setupPar[input].LL, setupPar[input].UL, hdrFlag, 0);
//             }
//          }
//          else {
//             measVoltage = triggerAndMeasure(sig(), 0.0, waitMeasureReady);
//             std::vector<int>::const_iterator ch;
//             for(ch = chList.begin(); ch != chList.end();++ch)   {
//                inst()->getMeasuredValue( sig(*ch),0,measVoltage);
//                displayDcDataAbslimit( *ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                                       measVoltage, setupPar[input].LL, setupPar[input].UL, hdrFlag, 0);
//             }  // read each channel
//          }
      PhxUtils::DmdBus_waitMilliSecDly(slot(),25);
    }  // for input

    if ( isReadSampleRam() )  {      // sample whole pulse and read sample RAM
      inst()->setMultiple(sig(), 80);    // 4ms at 20kHz
      inst()->setDelay(sig(), 0.0);
      measVoltage = triggerAndMeasure(sig(), 0.0, 4e-3);
      inst()->setMultiple(sig(), sampleCount);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),2);
    }
  }   // for testNr

  inst()->setDelay(sig(), 0.0);
  inst()->setExtMeasTrigger(sig(), T_Soft);
  gateOffVMode(sig());
  inst()->setOGateHigh(sig(), Off);
  inst()->setOGateLow(sig(), Off);
  inst()->unlinkFS(sig());      // short internal force & sense

  return result();
}

void Vis16TestKelvinUnit::initTestName()
{
  setTestName("Test Kelvin Unit");
}

void Vis16TestKelvinUnit::registerTask()
{
   //Register("Test Kelvin Unit", keTSKTYPE_DIAGNOSTICS, "20", "002", 
   //         "Description");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestKelvinUnit::test()
{
  double     iRange = 0.030;
  double     pClamp = 0.0250;
  double     nClamp = -0.020;
  signed int testNr  = 1;      // number of  measurements per voltage

  int    breakLevel = 5;
  char   breakMsg[255];
  char*  breakMsg1 = (char *) "Kelvintest - ";
  std::string testName = "Kelvintest dig";
  CSC::DMD::CSCKelvinResult  res;
//enum CSCOpenShortResult { OS_PASSED, OS_FAILED_LOW, OS_FAILED_HIGH, OS_FAILED };
  csc::UINT32  readData = 0;
  int         ch = 0;
  int         prev_ch = 16;

  struct setup_t {
    int testId; const char* resultgrpName;
    const char* resultName;
    double      waitTime;  // waittime before measurement in s
    csc::UINT32 loLimit;
    csc::UINT32 hiLimit;
    const char* unit;
    const char* breaktxt;
  };

  //                  resultname                         wait,  loLim, hiLim,  unit,  breaktxt
  const setup_t setupPar[] = {
        { 1000, "",  "FS=on check open Kelvin Unit  ",   0.9e-3,  3,  3,  "",  ""  }, // Kx005, Kx008 open,
        { 2000, "",  "FS=on check Kelvin Unit on    ",   0.9e-3,  0,  0,  "",  ""  },
        { 3000, "",  "FS=off check open FS Link     ",   0.9e-3,  3,  3,  "",  ""  },
     // {       "",  "CLP=on check closed Clamp     ",   2.5e-3,  0,  0,  "",  ""  },
        { 4000, "",  "CLP=off check open  Clamp     ",   0.9e-3,  3,  3,  "",  ""  },
        { 5000, "",  "FS=on  check doKelvinTest     ",   0.9e-3,  0,  0,  "",  ""  },
        { 6000, "",  "FS=On check after doKelvinTest",   0.9e-3,  3,  3,  "",  ""  },
  };

  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  inst()->setIClamp(sig(), iRange, pClamp, nClamp);
  inst()->setSlewRate(sig(), Fast);
  inst()->setSettlingTime(sig(), Fast);
  inst()->setVForce(sig(), 6, 2);
  inst()->setOGateLow(sig(), On);
  inst()->setOGateHigh(sig(), On);
  PhxUtils::DmdBus_waitMilliSecDly(slot(),5);
  inst()->setVIGates(sig(), On, On);

  // init all off for test loop
  inst()->setKelvinLink(sig(),false);
  inst()->unlinkFS(sig());
  inst()->setClampFS(sig(),false);

  for ( int input = 0; input < 6 ; input++ ) {    // loop over all tests
    strcpy(breakMsg,breakMsg1);
    strcat(breakMsg,setupPar[input].resultName);

    switch (input) {
    case 0:  // kelvin test off; 100R on -> test open kelvin path
      inst()->linkFS(sig());
      PhxUtils::DmdBus_waitSecDly(slot(),setupPar[input].waitTime);
      breakpoint(breakMsg, breakLevel);
      inst()->latchKelvinStatus(sig());
      break;
    case 1:  // kelvin test on, 100R still on -> test activ kelvin path with 100R
      inst()->setKelvinLink(sig(),true);
      PhxUtils::DmdBus_waitSecDly(slot(),setupPar[input].waitTime);
      breakpoint(breakMsg, breakLevel);
      inst()->latchKelvinStatus(sig());
      break;
    case 2:  // kelvin test still on; 100R off -> test to open 100R path
      inst()->unlinkFS(sig());
      PhxUtils::DmdBus_waitSecDly(slot(),setupPar[input].waitTime);
      breakpoint(breakMsg, breakLevel);
      inst()->latchKelvinStatus(sig());
      break;
//  case 3:  // kelvin test still on; 100R off; clamp on -> test to close kelvin clamp
//    CSCUtilImpl::DMD_wait(20e-3); //  for reload
//    inst()->setClampFS(sig(),true);
//    CSCUtilImpl::DMD_wait(setupPar[input].waitTime);
//    breakpoint(breakMsg, breakLevel);
//    inst()->latchKelvinStatus(sig());
//    break;
    case 3:  // kelvin test still on; 100R off; clamp off -> test to open kelvin clamp
      inst()->setClampFS(sig(),false);
      PhxUtils::DmdBus_waitSecDly(slot(),setupPar[input].waitTime);
      breakpoint(breakMsg, breakLevel);
      inst()->latchKelvinStatus(sig());
      break;
    case 4:  // test with topLevel function doKelvinTest, 100R on
      inst()->setClampFS(sig(),false);
      inst()->setKelvinLink(sig(),false);
      inst()->linkFS(sig());
      PhxUtils::DmdBus_waitSecDly(slot(),setupPar[input].waitTime);
      breakpoint(breakMsg, breakLevel);
      inst()->doKelvinTest(sig());
// is identical to single calls of
//inst()->setKelvinLink(sig(),true);
//CSCUtilImpl::DMD_wait(1e-3);
//inst()->latchKelvinStatus(sig());
//inst()->setKelvinLink(sig(),false);
      break;
    case 5:  // test kelvintest off after doKelvinTest for check open
      PhxUtils::DmdBus_waitSecDly(slot(),setupPar[input].waitTime);
      breakpoint(breakMsg, breakLevel);
      inst()->latchKelvinStatus(sig());
      break;
    default: ;
    }

    bool localRes;
    for ( int i = 0; i < testNr ; i++ ) {
      ML_BEGIN
        localRes = true;
SERIAL_CHANNEL_LOOP_BEGIN
        if(prev_ch != ch) // Iterate through each selected iPin
        {
          setChannel(ch);
          inst()->getKelvin(sig(ch),0,res);
          readData = res;
          localRes &= displayRegData(ch,  setupPar[input].resultName,  U_INT,  readData, setupPar[input].loLimit, setupPar[input].hiLimit, setupPar[input].testId);
          prev_ch = ch;
        }
SERIAL_CHANNEL_LOOP_END
      prev_ch = 16;
      ML_END(localRes);
//          if (channel() != allChannels()) {
//             inst()->getKelvin(sig(),0,res);
//             readData = res;
//             displayRegData( channel(),  testName ,  testNameflag, setupPar[input].resultName,  "", 0,  readData, setupPar[input].loLimit,           setupPar[input].hiLimit, hdrFlag, 0);
//          }
//          else {
//             for ( int ch = 0; ch < 16 ; ch++ )   {
//                inst()->getKelvin(sig(ch),0,res);
//                readData = res;
//                displayRegData( ch,  testName ,  testNameflag, setupPar[input].resultName,  "", 0,  readData, setupPar[input].loLimit,           setupPar[input].hiLimit, hdrFlag, 0);
//             }  // read each channel
//          } // for i=0.. nr of tests
    }  // for
    PhxUtils::DmdBus_waitMilliSecDly(slot(),10);
  }  // for all input parameter

  inst()->setKelvinLink(sig(),false);
  inst()->unlinkFS(sig());
  inst()->setClampFS(sig(),false);
  PhxUtils::DmdBus_waitSecDly(slot(),0.5e-3);

  inst()->setVIGates(sig(), Off, Off);
  inst()->setOGateHigh(sig(), Off);
  inst()->setOGateLow(sig(), Off);

  return result();
}

void Vis16TestTriggerOutConnection::initTestName()
{
  setTestName("Test Trigger Connection");
}

void Vis16TestTriggerOutConnection::registerTask()
{
   //Register("Test Trigger Connection", keTSKTYPE_DIAGNOSTICS, "130", "002", 
   //         "Static BPM Trigger Out to In Connection");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestTriggerOutConnection::test()
{
  const csc::UINT32 WalkingOne8bit[] = { 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x00, 0xFF};
  int     curTestId = 0;
  UINT32  data = 0;
  UINT32  dataComp = 0;
  UINT32  readData = 0;
  UINT32  readFloatData = 0;
  UINT32  readShiftData = 0;

  char    resultName[100];   // ="result";
  std::string testName = "TrigOutIn BP";

  UINT32  trigTristateReg = 0xA00;
  UINT32  trigWriteDataReg = 0xA04;    //
  UINT32  trigReadDataReg = 0xA08;    // static read of trigger in data
  UINT32  trigReadFFDataReg = 0xA0C;  // read latched trigger in data, reset with a read
  UINT32  trigReadFloatDataReg = 0x1780B4;  // static read of the 16 VIS16 internal trigger lines

  if ( !PhxUtils::isPhoenixSystem() ) {
    DibuTriggerRouter::routeOneInstTrigger(slot(), slot());

    // SPR 146965 : Let the trigger bus be under tri-state.
    enableTrigTriState(); 
  }

  // test static connection of TRIGGER_OUT lines through BPM to TRIGGER_IN

  PhoenixTriggerRouter router;
  router.LoopInstTrigger(slot());

  inst()-> writeReg(slot(), trigTristateReg, 0xFF00FF, 0);  // disable Levelshift Trigout
                  // enable Trigin to Levelshift
                  // switch on LVDS output driver

  bool localRes;
  ML_BEGIN
    localRes = true;
    curTestId = 1000000;
    for ( int i = 0; i < 10 ; i++ ) {
      data = WalkingOne8bit[i] << 8;

      inst()-> writeReg(slot(),  trigWriteDataReg, data,  0);  // static output
      inst()-> readReg(slot(),  trigWriteDataReg, readData,  0);  // dummy read
      inst()-> readReg(slot(),  trigReadDataReg, readData,  0);  // read static data
                // read bit[7..0]  read write Data at Trigin Input Buffer
                // read bit[15..8]  read write Data after output driver at TrigOut
                // read bit[23..16]  read write Data at Trigin Serialbuffinput
                // read bit[31..24]  internal write Data before output driver
      inst()-> readReg(slot(),  trigReadFloatDataReg, readFloatData,  0);// read static data of internal 16 lines

            // check for intern output and after output driver
      dataComp = (WalkingOne8bit[i] <<24) + (WalkingOne8bit[i] <<8);
      readShiftData = (readData ) & 0xFF00FF00;  // read bit[31..24 and 15..8]
      sprintf(resultName,"Out 0x%02X stat,Read Output ", WalkingOne8bit[i] );
      localRes &= displayRegData( 32,  resultName,  U_HEX32,  readShiftData, dataComp, dataComp, curTestId);
      curTestId += 1000;

            // check for retouted TriggerOut over BPM to TRIGIN1..8
            // and routing ti internal triggerlines Trig1..8
      dataComp = (WalkingOne8bit[i] <<0) + (WalkingOne8bit[i] <<16);
      readShiftData = (readData ) & 0x00FF00FF;  // read bit[23..16 and 7..0]
      sprintf(resultName,"Out 0x%02X stat,Read Input ", WalkingOne8bit[i] );
      localRes &= displayRegData( 32,  resultName,  U_HEX32,  readShiftData, dataComp, dataComp, curTestId);
      curTestId += 1000;

               // read internal Triggerlines after Trigerlines
      dataComp = (WalkingOne8bit[i]);
      readShiftData = (readFloatData) & 0xFFFF;    // read bit[15..0]
      sprintf(resultName,"Out 0x%02X stat,Read 16 int Trig", WalkingOne8bit[i] );
      localRes &= displayRegData( 32,  resultName,  U_HEX16,  readShiftData, dataComp, dataComp, curTestId);
      curTestId += 1000;
    }
  ML_END(localRes);
  inst()-> writeReg(slot(),  trigWriteDataReg, 0,  0);  // no data at output
  inst()-> readReg(slot(),  trigWriteDataReg, readData,  0);  // dummy read

  ML_BEGIN
    localRes = true;
    // test 10ns pulse connection of TRIGGER_OUT lines through BPM to TRIGGER_IN
    curTestId = 2000000;
    for ( int i = 0; i < 10 ; i++ ) {
      inst()-> writeReg(slot(),  trigReadFFDataReg, 0,  0);  // clear latched dataregister

      data = WalkingOne8bit[i] << 24;
      dataComp = WalkingOne8bit[i];

      inst()-> writeReg(slot(),  trigWriteDataReg, data,  0);  // 10ns output
      inst()-> readReg(slot(),  trigWriteDataReg, readData,  0);  // dummy read
      inst()-> readReg(slot(),  trigReadFFDataReg, readData,  0);  // read latched data

               // read internal write Data before output driver
      readShiftData = (readData >>8) & 0xFF;  // read bit[15..8]
      sprintf(resultName,"Out 0x%02X 10ns,Read Output", WalkingOne8bit[i] );
      localRes &= displayRegData( 32,  resultName,  U_HEX16,  readShiftData, dataComp, dataComp, curTestId);
      curTestId += 1000;

               // read write Data after output driver at TrigOut
      readShiftData = (readData >>0) & 0xFF;    // read bit[7..0]
      sprintf(resultName,"Out 0x%02X 10ns,Read Input.  ", WalkingOne8bit[i] );
      localRes &= displayRegData( 32,  resultName,  U_HEX16,  readShiftData, dataComp, dataComp, curTestId);
      curTestId += 1000;
    }
  ML_END(localRes);
  inst()-> writeReg(slot(),  trigWriteDataReg, 0,  0);  // no data at output
  inst()-> readReg(slot(),  trigWriteDataReg, readData,  0);  // dummy read
//prepare internal Trigger path from  Levelshift Input over internal Triggerlines 9..16 and return on Triggerout path
//read back before Trigout buffer
  testName = "Trig internal";  // show new testname

  inst()-> writeReg(slot(),  trigTristateReg, 0x00ffff00);  // 0..7 disable trigin
                  // 8..15 enable Trigout from levelshift
                  // 16..23 enable LVDS output driver - for debug
                  // 24..31 mux to Trigin

  // connect Triggerline 9..16 to TRIGIN 1..8   temp later with api
  inst()-> writeReg(slot(),  0x178a60, 0, 0);
  inst()-> writeReg(slot(),  0x178a64, 1, 0);
  inst()-> writeReg(slot(),  0x178a68, 2, 0);
  inst()-> writeReg(slot(),  0x178a6C, 3, 0);
  inst()-> writeReg(slot(),  0x178a70, 4, 0);
  inst()-> writeReg(slot(),  0x178a74, 5, 0);
  inst()-> writeReg(slot(),  0x178a78, 6, 0);
  inst()-> writeReg(slot(),  0x178a7C, 7, 0);
   
  ML_BEGIN
    localRes = true;
    // test static connection of internal trigger lines
    curTestId = 3000000;
    for ( int i = 0; i < 10 ; i++ ) {
      data = WalkingOne8bit[i] << 0;
      dataComp = (WalkingOne8bit[i]<<16) + (WalkingOne8bit[i]<<24);

//if (i==0) {
//inst()-> readReg(slot(),  0x1780b8, counterData1,  0);  // read static data
//inst()-> readReg(slot(),  0xa10, counterData2,  0);  // read static data
//LOGFILE << "data1: " << (counterData1 >> 0) << endl;
//LOGFILE << "data2: " << (counterData2 >> 16) << endl;
//}

      inst()-> writeReg(slot(),  trigWriteDataReg, data,  0);  // static output
      inst()-> readReg(slot(),  trigWriteDataReg, readData,  0);  // dummy read to fix CR 241005
      inst()-> readReg(slot(),  trigReadDataReg, readData,  0);  // read static data
      inst()-> readReg(slot(),  trigReadFloatDataReg, readFloatData,  0);// read static data of internal 16 lines

               // read internal data before output buffer
              // read bit [23..16] static input before levelshift
      readShiftData = (readData) & 0xFFFF0000;  // read bit[31..24] static output before outputbuffer      
      sprintf(resultName,"In 0x%02X stat,Read static   ", WalkingOne8bit[i] );
      localRes &= displayRegData( 32,  resultName,  U_HEX32,  readShiftData, dataComp, dataComp, curTestId);
      curTestId += 1000;

      dataComp = (WalkingOne8bit[i]<<8) + (WalkingOne8bit[i]<<0);
      readShiftData = (readFloatData) & 0xFFFF;    // read bit[15..0]
      sprintf(resultName,"Out 0x%02X stat,Read 16 int Trig", WalkingOne8bit[i] );
      localRes &= displayRegData( 32,  resultName,  U_HEX16,  readShiftData, dataComp, dataComp, curTestId);
      curTestId += 1000;

//if (i==0) {
//inst()-> readReg(slot(),  0x1780b8, counterData1,  0);  // read static data
//inst()-> readReg(slot(),  0xa10, counterData2,  0);  // read static data
//LOGFILE << "data1: " << (counterData1 >> 0) << endl;
//LOGFILE << "data2: " << (counterData2 >> 16) << endl;
//}
    }
  ML_END(localRes);
  inst()-> writeReg(slot(),  trigWriteDataReg, 0,  0);  // no data at output
  inst()-> readReg(slot(),  trigWriteDataReg, readData,  0);  // dummy read to fix CR 241005

  ML_BEGIN
    localRes = true;   
    // test 10ns pulse connection of internal trigger lines
    curTestId = 4000000;
    for ( int i = 0; i < 10 ; i++ ) {
      data = WalkingOne8bit[i] << 16;
      dataComp = (WalkingOne8bit[i]<<0) + (WalkingOne8bit[i]<<8);

      inst()-> writeReg(slot(),  trigReadFFDataReg, 0,  0);  // clear latched dataregister
      inst()-> writeReg(slot(),  trigWriteDataReg, data,  0);  // static output
      inst()-> readReg(slot(),  trigWriteDataReg, readData,  0);  // dummy read to fix CR 241005
      inst()-> readReg(slot(),  trigReadFFDataReg, readData,  0);  // read latched data
      inst()-> readReg(slot(),  trigReadFloatDataReg, readFloatData,  0);// read static data of internal 16 lines

              // read internal latched data before output buffer
              // read bit [7..0] input before levelshift
      readShiftData = (readData) & 0xFFFF;    // read bit[15..8] output before output buffer
      sprintf(resultName,"In 0x%02X 10ns,Read latch   ", WalkingOne8bit[i] );
      localRes &= displayRegData( 32,  resultName,  U_HEX16,  readShiftData, dataComp, dataComp, curTestId);
      curTestId += 1000;
               // read write Data after output driver at TrigOut
    }
  ML_END(localRes);
  inst()-> writeReg(slot(),  trigWriteDataReg, 0,  0);  // no data at output

  // Set default Triggerline 9..16 to 0   temp later with api
  inst()-> writeReg(slot(),  0x178a60, 0x20, 0);
  inst()-> writeReg(slot(),  0x178a64, 0x20, 0);
  inst()-> writeReg(slot(),  0x178a68, 0x20, 0);
  inst()-> writeReg(slot(),  0x178a6C, 0x20, 0);
  inst()-> writeReg(slot(),  0x178a70, 0x20, 0);
  inst()-> writeReg(slot(),  0x178a74, 0x20, 0);
  inst()-> writeReg(slot(),  0x178a78, 0x20, 0);
  inst()-> writeReg(slot(),  0x178a7C, 0x20, 0);

  inst()-> writeReg(slot(),  trigTristateReg, 0xFFFF, 0);  // switch off LVDS output driver

  router.ReleaseLoop();

  // SPR 146965 : Restore trigger bus controlled by first DPIN96 on the system.
  if ( !PhxUtils::isPhoenixSystem() ) {
    disableTrigTriState();
  }

  return result();
}

void Vis16TestBaseTMS::initTestName()
{
  setTestName("Test TMS Base Functions");
}

void Vis16TestBaseTMS::registerTask()
{
   //Register("Test TMS Base Functions", keTSKTYPE_DIAGNOSTICS, "170", "002", 
   //         "Test IC with using clocks.");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestBaseTMS::test()
{
  int  testNr = 1;
  // This is needed for the double comparison, to be precise and consistent with CSCVIS16Type::tmsIcRegDataToValue()
  int    int_999 = 999;
  double dbl_9pt99us = (double)int_999 *10e-9; 
  int ch = 0;
  int prev_ch = 16;

  struct setup_t {
    int         testId; 
    int         nr;
    const char* testName;
    const char* resultName;
    const char* mode;                          //  F=FC;   I=IC
    double      period;                        // gatetime
    vis16::CSCVIS16TriggerLine busInput;       // switch trigger to local trigger bus
    vis16::CSCVIS16TriggerLine startInput;
    CSC::DMD::CSCPolarity      startSlope;     // only for IC
    vis16::CSCVIS16TriggerLine stopInput;      // only for IC
    CSC::DMD::CSCPolarity      stopSlope;      // only for IC
    vis16::CSCVIS16TriggerLine armInput;
    CSC::DMD::CSCPolarity      armSlope;       // only for IC
    STI_UNITS    unit;
    double   LL;                  // lower limit
    double   UL;                  // upper limit
  };

  // vRange, voltage, delay, load,  adr,  limit,  limitrange
  const setup_t setupPar[] = {
    // Id ,  nr,  testName,        resultName,                    mode, period, busInput,   startInput, startSlop,stopInput,  stopSlope,armInput,armSlope, unit,  LL,          HL
    {  1000,  1, "FC Countbase", "100Hz  CHint->FC, tm=100ms",     "F", 100e-3, TrgNone,    Sync100Hz,  POSITIVE, Sync100Hz,  POSITIVE, TrgNone, POSITIVE, U_Hz , 99.9999,     100.0001  },
    {  2000,  2, "",             "100kHz CHint->FC, tm=1ms",       "F", 1e-3,   TrgNone,    Sync100kHz, POSITIVE, Sync100kHz, POSITIVE, TrgNone, POSITIVE, U_Hz , 99999.9,     100000.1  },
    {  3000,  3, "",             "100Hz Trg0 local->FC, tm=100ms", "F", 100e-3, Sync100Hz,  Trg0,       POSITIVE, Trg0,       POSITIVE, TrgNone, POSITIVE, U_Hz , 99.9999,     100.0001  },

    {  4000,  4, "",             "100kHz Trg0 local->FC, tm=1ms",  "F", 1e-3,   Sync100kHz, Trg0,       POSITIVE, Trg0,       POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    {  5000,  5, "",             "100kHz Trg1 local->FC, tm=1ms",  "F", 1e-3,   Sync100kHz, Trg1,       POSITIVE, Trg1,       POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    {  6000,  6, "",             "100kHz Trg2 local->FC, tm=1ms",  "F", 1e-3,   Sync100kHz, Trg2,       POSITIVE, Trg2,       POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    {  7000,  7, "",             "100kHz Trg3 local->FC, tm=1ms",  "F", 1e-3,   Sync100kHz, Trg3,       POSITIVE, Trg3,       POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    {  8000,  8, "",             "100kHz Trg4 local->FC, tm=1ms",  "F", 1e-3,   Sync100kHz, Trg4,       POSITIVE, Trg4,       POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    {  9000,  9, "",             "100kHz Trg5 local->FC, tm=1ms",  "F", 1e-3,   Sync100kHz, Trg5,       POSITIVE, Trg5,       POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    { 10000, 10, "",             "100kHz Trg6 local->FC, tm=1ms",  "F", 1e-3,   Sync100kHz, Trg6,       POSITIVE, Trg6,       POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    { 11000, 11, "",             "100kHz Trg7 local->FC, tm=1ms",  "F", 1e-3,   Sync100kHz, Trg7,       POSITIVE, Trg7,       POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    { 12000, 12, "",             "100kHz Trg8 local->FC, tm=1ms",  "F", 1e-3,   Sync100kHz, Trg8,       POSITIVE, Trg8,       POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    { 13000, 13, "",             "100kHz Trg9 local->FC, tm=1ms",  "F", 1e-3,   Sync100kHz, Trg9,       POSITIVE, Trg9,       POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    { 14000, 14, "",             "100kHz Trg10 local->FC, tm=1ms", "F", 1e-3,   Sync100kHz, Trg10,      POSITIVE, Trg10,      POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    { 15000, 15, "",             "100kHz Trg11 local->FC, tm=1ms", "F", 1e-3,   Sync100kHz, Trg11,      POSITIVE, Trg11,      POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    { 16000, 16, "",             "100kHz Trg12 local->FC, tm=1ms", "F", 1e-3,   Sync100kHz, Trg12,      POSITIVE, Trg12,      POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    { 17000, 17, "",             "100kHz Trg13 local->FC, tm=1ms", "F", 1e-3,   Sync100kHz, Trg13,      POSITIVE, Trg13,      POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    { 18000, 18, "",             "100kHz Trg14 local->FC, tm=1ms", "F", 1e-3,   Sync100kHz, Trg14,      POSITIVE, Trg14,      POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },
    { 19000, 19, "",             "100kHz Trg15 local->FC, tm=1ms", "F", 1e-3,   Sync100kHz, Trg15,      POSITIVE, Trg15,      POSITIVE, TrgNone, POSITIVE, U_Hz , 100000.0,    100000.0   },

    { 20000, 20, "IC Countbase", "100kHz CHint->IC rise/rise",     "I", 50e-6 , TrgNone,    Sync100kHz, POSITIVE, Sync100kHz, POSITIVE, TrgNone, NEGATIVE, U_us , 10e-6,       10e-6  },
    { 21000, 21, "",             "100kHz CHint->IC rise/fall",     "I", 50e-6 , TrgNone,    Sync100kHz, POSITIVE, Sync100kHz, NEGATIVE, TrgNone, NEGATIVE, U_us , 0.01e-6,     0.01e-6  },
    { 22000, 22, "",             "100kHz CHint->IC fall/rise",     "I", 50e-6,  TrgNone,    Sync100kHz, NEGATIVE, Sync100kHz, POSITIVE, TrgNone, NEGATIVE, U_us , dbl_9pt99us, dbl_9pt99us },
  };
  int   maxSteps = 22;
//std::string testName = "V-Comparator";
  double   measValue;

  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  bool localRes;
  for ( int i = 0; i < testNr ; i++ ) {
    for ( int step = 0; step < maxSteps ; step++ ) {
      if  (strcmp(setupPar[step].mode, "F") == 0)      // FC counter
      {
        if ( setupPar[step].busInput != TrgNone )       // switch signal from channel 0 to local trigger bus
          inst()->setTriggerSource(slot(), setupPar[step].startInput, setupPar[step].busInput, 0);
        inst()->tmsSetStartLine(sig(),setupPar[step].startInput);
        inst()->tmsFcSetMeasPeriod(sig(),setupPar[step].period);
         
        ML_BEGIN
          localRes = true;
          inst()->tmsFcTrigger(sig());
          PhxUtils::DmdBus_waitSecDly( slot(), setupPar[step].period *1.1);

SERIAL_CHANNEL_LOOP_BEGIN
          if(prev_ch != ch) // Iterate through each selected iPin
          {
            setChannel(ch);
            measValue = inst()->tmsFcGetMeasData(sig(ch));
//          measValue = normToUnit (setupPar[step].unit, measValue);
            if ( setupPar[step].LL != setupPar[step].UL ) {
              localRes &= displayDcDataAbslimit(ch,  setupPar[step].resultName, setupPar[step].unit,
                                measValue, setupPar[step].LL, setupPar[step].UL, setupPar[step].testId);
            } else {
              localRes &= displayDcDataAbslimit(ch,  setupPar[step].resultName, U_INT,
                                measValue, setupPar[step].LL, setupPar[step].UL, setupPar[step].testId);
            }
            prev_ch = ch;
          }
SERIAL_CHANNEL_LOOP_END
        prev_ch = 16;
        ML_END(localRes);
         
//          if (channel() != allChannels()) {
//             measValue = inst()->tmsFcGetMeasData(sig());
// //            measValue = normToUnit ( setupPar[step].unit, measValue);
//             displayDcDataAbslimit( channel(), setupPar[step].testName, testNameflag, setupPar[step].resultName,                     setupPar[step].unit, 3,
//                                    measValue, setupPar[step].LL, setupPar[step].UL, hdrFlag, 0);
//          }
//          else {
//             for ( int ch = 0; ch < 16 ; ch++ )   {
//                measValue = inst()->tmsFcGetMeasData(sig(ch));
//  //              measValue = normToUnit ( setupPar[step].unit, measValue);
//                displayDcDataAbslimit( ch,  setupPar[step].testName, testNameflag, setupPar[step].resultName,                           setupPar[step].unit, 3,
//                                       measValue, setupPar[step].LL, setupPar[step].UL, hdrFlag, 0);
//             }  // read each channel
//          }
      }

      if  (strcmp(setupPar[step].mode, "I") == 0)     // IC counter
      {
        if ( setupPar[step].busInput != TrgNone )       // switch signal from channel 0 to local trigger bus
          inst()->setTriggerSource(slot(), setupPar[step].startInput, setupPar[step].busInput, 0);
        inst()->tmsSetStartLine(sig(),setupPar[step].startInput);
        inst()->tmsIcSetStartSlope(sig(),setupPar[step].startSlope);
        inst()->tmsSetStopLine(sig(),setupPar[step].stopInput);
        inst()->tmsIcSetStopSlope(sig(),setupPar[step].stopSlope);
 //     tmsSetStopSlope(sig(),setupPar[step].armSlope);

        ML_BEGIN
          localRes = true;
          {         // softarm mit max 5s timeout
            inst()->tmsIcTrigger(sig());
            PhxUtils::DmdBus_waitSecDly(slot(),setupPar[step].period *1.1);
          }

          {            // hardware armTimer
         // inst()->tmsIcSetArmTrigger(sig(),setupPar[step].armInput,false);
         // inst()->tmsIcSetArmTimer(sig(),0.0,setupPar[step].period,T_Line);
         // wait for trigger
          }
SERIAL_CHANNEL_LOOP_BEGIN
          if(prev_ch != ch) // Iterate through each selected iPin
          {
            setChannel(ch);
            measValue = inst()->tmsIcGetMeasData(sig(ch));
            // UOP use integer data type to datalog to avoid 0 Cpk value.
            localRes &= displayDcDataAbslimit(ch,  setupPar[step].resultName, U_INT,
                                measValue*1.0e9, setupPar[step].LL*1.0e9, setupPar[step].UL*1.0e9, setupPar[step].testId);

            // Diamond software datalog in floating point data type
            //localRes &= displayDcDataAbslimit(*ch,  setupPar[step].resultName, setupPar[step].unit,
            //                     measValue, setupPar[step].LL, setupPar[step].UL, setupPar[step].testId);
            prev_ch = ch;
          }
SERIAL_CHANNEL_LOOP_END
        prev_ch = 16;
        ML_END(localRes);
//          if (channel() != allChannels()) {
//             measValue = inst()->tmsIcGetMeasData(sig());
//  //           measValue = normToUnit ( setupPar[step].unit, measValue);
//             displayDcDataAbslimit( channel(), setupPar[step].testName, testNameflag, setupPar[step].resultName, setupPar[step].unit, 3,
//                                    measValue, setupPar[step].LL, setupPar[step].UL, hdrFlag, 0);
//          }
//          else {
//             for ( int ch = 0; ch < 16 ; ch++ )   {
//                measValue = inst()->tmsIcGetMeasData(sig(ch));
//  //              measValue = normToUnit ( setupPar[step].unit, measValue);
//                displayDcDataAbslimit( ch,  setupPar[step].testName, testNameflag, setupPar[step].resultName, setupPar[step].unit, 3,
//                                       measValue, setupPar[step].LL, setupPar[step].UL, hdrFlag, 0);
//             }  // read each channel
//          }
      }
    }    // for steps - run all ranges
  }  // for testNr

  // event future reset local Triggerbus

  return result();
}

void Vis16TestSlewRateTMS::initTestName()
{
  setTestName("Test Slew Rate with TMS");
}

void Vis16TestSlewRateTMS::registerTask()
{
   //Register("Test Slew Rate with TMS", keTSKTYPE_DIAGNOSTICS, "101", "002", 
   //         "Slewratetest at rising Edge with TMS");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestSlewRateTMS::test()
{
  struct setup_t {
    int            testId; 
    double         vRange;
    double         sampleFreq;
    CSCVIS16Timing slewRate;
    CSCVIS16Timing settlingTime;
    double         pulseTime;
    STI_UNITS      unit;
    double         LoLimit;
    double         HiLimit;
    const char*    resultName;
  };

  const setup_t setupPar[] = {
   //  TestID VR,   frq,   slewr, settlingt  pulseT,  unit, LoLimit, HiLimit, resultname
    {  1000,  2.0,  250e3, Fast,  VeryFast,  0.5e-3,  U_V,  12.29,   16.63,   "VR=2V,   SR=Fast  ST=VeryFast" },
    {  2000,  2.0,  250e3, Fast,  Fast,      0.5e-3,  U_V,  9.93,    13.43,   "VR=2V,   SR=Fast  ST=Fast"     },
    {  3000,  2.0,  250e3, Fast,  Slow,        1e-3,  U_V,  8.01,    10.83,   "VR=2V,   SR=Fast  ST=Slow"     },
    {  4000,  2.0,  250e3, Fast,  VerySlow,  1.5e-3,  U_V,  3.1,     4.2,     "VR=2V,   SR=Fast  ST=VerySlow" },
    {  5000,  2.0,  250e3, Slow,  VeryFast,  0.5e-3,  U_V,  7.46,    10.1,    "VR=2V,   SR=Slow  ST=VeryFast" },
    {  6000,  2.0,  250e3, Slow,  Fast,      0.5e-3,  U_V,  6.08,    8.23,    "VR=2V,   SR=Slow  ST=Fast"     },
    {  7000,  2.0,  250e3, Slow,  Slow,        1e-3,  U_V,  4.93,    6.66,    "VR=2V,   SR=Slow  ST=Slow"     },
    {  8000,  2.0,  250e3, Slow,  VerySlow,    2e-3,  U_V,  1.95,    2.64,    "VR=2V,   SR=Slow  ST=VerySlow" },

    {  9000,  6.0,  250e3, Fast,  VeryFast,  0.5e-3,  U_V,  44.49,   60.2,    "VR=6V,   SR=Fast  ST=VeryFast" },
    { 10000,  6.0,  250e3, Fast,  Fast,      0.5e-3,  U_V,  23.78,   32.18,   "VR=6V,   SR=Fast  ST=Fast"     },
    { 11000,  6.0,  250e3, Fast,  Slow,        1e-3,  U_V,  14.99,   20.27,   "VR=6V,   SR=Fast  ST=Slow"     },
    { 12000,  6.0,  250e3, Fast,  VerySlow,    3e-3,  U_V,  3.8,     5.14,    "VR=6V,   SR=Fast  ST=VerySlow" },
    { 13000,  6.0,  250e3, Slow,  VeryFast,  0.5e-3,  U_V,  27.37,   37.03,   "VR=6V,   SR=Slow  ST=VeryFast" },
    { 14000,  6.0,  250e3, Slow,  Fast,      1.5e-3,  U_V,  14.83,   20.06,   "VR=6V,   SR=Slow  ST=Fast"     },
    { 15000,  6.0,  250e3, Slow,  Slow,        2e-3,  U_V,  9.41,    12.73,   "VR=6V,   SR=Slow  ST=Slow"     },
    { 16000,  6.0,  250e3, Slow,  VerySlow,    5e-3,  U_V,  2.41,    3.25,    "VR=6V,   SR=Slow  ST=VerySlow" },

    { 17000, 20.0, 250e3, Fast,  VeryFast,   0.5e-3,  U_V,  213.85,  289.33,  "VR=20V,  SR=Fast  ST=VeryFast" },
    { 18000, 20.0, 250e3, Fast,  Fast,         1e-3,  U_V,  41.68,   56.39,   "VR=20V,  SR=Fast  ST=Fast"     },
    { 19000, 20.0, 250e3, Fast,  Slow,         2e-3,  U_V,  20.74,   28.06,   "VR=20V,  SR=Fast  ST=Slow"     },
    { 20000, 20.0, 250e3, Fast,  VerySlow,    10e-3,  U_V,  4.15,    5.62,    "VR=20V,  SR=Fast  ST=VerySlow" },
    { 21000, 20.0, 250e3, Slow,  VeryFast,   0.5e-3,  U_V,  130.36,  176.36,  "VR=20V,  SR=Slow  ST=VeryFast" },
    { 22000, 20.0, 250e3, Slow,  Fast,         1e-3,  U_V,  26.05,   35.24,   "VR=20V,  SR=Slow  ST=Fast"     },
    { 23000, 20.0, 250e3, Slow,  Slow,         3e-3,  U_V,  13.0,    17.59,   "VR=20V,  SR=Slow  ST=Slow"     },
    { 24000, 20.0, 250e3, Slow,  VerySlow,    15e-3,  U_V,  2.61,    3.53,    "VR=20V,  SR=Slow  ST=VerySlow" },

    { 25000, 60.0, 250e3, Fast,  VeryFast,   0.5e-3,  U_V,  206.17,  278.94,  "VR=60V,  SR=Fast  ST=VeryFast" },
    { 26000, 60.0, 250e3, Fast,  Fast,         3e-3,  U_V,  41.18,   55.72,   "VR=60V,  SR=Fast  ST=Fast"     },
    { 27000, 60.0, 250e3, Fast,  Slow,         5e-3,  U_V,  20.55,   27.8,    "VR=60V,  SR=Fast  ST=Slow"     },
    { 28000, 60.0, 250e3, Fast,  VerySlow,    30e-3,  U_V,  4.12,    5.57,    "VR=60V,  SR=Fast  ST=VerySlow" },
    { 29000, 60.0, 250e3, Slow,  VeryFast,   1.5e-3,  U_V,  129.04,  174.58,  "VR=60V,  SR=Slow  ST=VeryFast" },
    { 30000, 60.0, 250e3, Slow,  Fast,         4e-3,  U_V,  25.94,   35.1,    "VR=60V,  SR=Slow  ST=Fast"     },
    { 31000, 60.0, 250e3, Slow,  Slow,        10e-3,  U_V,  12.95,   17.52,   "VR=60V,  SR=Slow  ST=Slow"     },
    { 32000, 60.0, 250e3, Slow,  VerySlow,    40e-3,  U_V,  2.6,     3.51,    "VR=60V,  SR=Slow  ST=VerySlow" },
  };

  double vgtDelay = 0;
  double vgtPulse = 0;
  double igtDelay = 0;
  double igtPulse = 0;

  double iRange = 0.030;
  double vRange = 0;
  double pClamp = 0.025;
  double nClamp = -0.025;
  double measFilter = 0.0;  //   open filter
  signed int sampleCount = 2;
  double sampleFreq = 0;  // only for display waves
  int    testNr = 1;  // nr of measurements per setup

  double  waitMeasureReady = 0;   // s
  double  measVoltage = 0.0;
  double  measSlewrate = 0.0;
  double  startLevel = 0.1;    // 10% VRange
  double  stopLevel = 0.9;     // 90% VRange
  int ch = 0;
  int prev_ch = 16;

  std::string testName = "Slewrate";

  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  inst()->linkFS(sig());      // short internal force & sense
  inst()->setSlewRate(sig(), Fast);
  inst()->setSettlingTime(sig(), Fast);
  inst()->setIClamp(sig(), iRange, pClamp, nClamp);
  inst()->setVForce(sig(), 2, 0);
  inst()->setOGateLow(sig(), On);
  inst()->setOGateHigh(sig(), On);
  PhxUtils::DmdBus_waitMilliSecDly(slot(),5);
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

  bool localRes;
  for ( int input = 0; input < 32; input++ ) {        // test for all slew rates & settling times
    vRange = setupPar[input].vRange;
    vgtPulse = setupPar[input].pulseTime;
    igtPulse = igtDelay + vgtDelay + vgtPulse +  vgtPulse;
    waitMeasureReady = igtPulse;   // s
    sampleFreq = setupPar[input].sampleFreq;
    if ( isReadSampleRam() ) {    // to sample and display the whole wave - only for debug
      sampleCount = static_cast<signed int>(igtPulse / (1/sampleFreq));
      if ( sampleCount > 1023 ) {
        sampleCount = 1023;
        sampleFreq = (sampleCount/igtPulse);
      }
      if ( sampleCount < 1)
        sampleCount=1;
      inst()->setDelay(sig(), 0);
    }
    inst()->setSampleFrequency(sig(), sampleFreq);
    inst()->setMultiple(sig(), sampleCount);

    inst()->setVForce(sig(), vRange, vRange);

    inst()->setVGateTimer(sig(), vgtDelay, vgtPulse,T_Soft);
    inst()->setIGateTimer(sig(), igtDelay, igtPulse,T_Soft);

    inst()->setSlewRate(sig(), setupPar[input].slewRate);
    inst()->setSettlingTime(sig(), setupPar[input].settlingTime);

    // setup comparators
    inst()->setVLimitLo(sig(), startLevel*vRange, vRange);  // VOL = V2_COMP
    inst()->setVLimitHi(sig(), stopLevel*vRange, vRange);   // VOH = V1_COMP

    // setup tmu to delay counter to software and software trigger
    inst()->tmsSetStartLine(sig(),CompV2Trg);
    inst()->tmsIcSetStartSlope(sig(),POSITIVE);
    inst()->tmsSetStopLine(sig(),CompV1Trg);
    inst()->tmsIcSetStopSlope(sig(),POSITIVE);
//  inst()->tmsIcSetArmTimer(sig(),igtDelay, igtPulse,T_Soft);
    inst()->tmsIcSetArmTimer(sig(),vgtDelay, vgtPulse,T_Soft);
    inst()->tmsIcSetArm(sig(), Timer);

    // wait for soft trigger

    for ( int i = 0; i < testNr ; i++ ) {
      ML_BEGIN
        localRes = true;
        measVoltage = triggerAndMeasure(sig(), 0 , waitMeasureReady);
       
SERIAL_CHANNEL_LOOP_BEGIN
        if(prev_ch != ch) // Iterate through each selected iPin
        {
          setChannel(ch);
          measSlewrate = inst()->tmsIcGetMeasData(sig(ch));
          measSlewrate = (stopLevel-startLevel)*vRange / (measSlewrate*1e3);  // V/ms

          localRes &= displayDcDataAbslimit(ch, setupPar[input].resultName, setupPar[input].unit,
                              measSlewrate, setupPar[input].LoLimit, setupPar[input].HiLimit,
                              setupPar[input].testId);
          prev_ch = ch;
        }
SERIAL_CHANNEL_LOOP_END
      prev_ch = 16;
      ML_END(localRes);      
//          if (channel() != allChannels()) {
//             measSlewrate = inst()->tmsIcGetMeasData(sig());    // s
//             measSlewrate = (stopLevel-startLevel)*vRange / (measSlewrate*1e3);  // V/ms
// 
//             displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                           setupPar[input].expectValue, measSlewrate,
//                           100,100,setupPar[input].ofsError, maxrngError,0, 0, 0, hdrFlag, 0);
//          }
//          else {
//             for ( int ch = 0; ch < 16 ; ch++ )   {
//                measSlewrate = inst()->tmsIcGetMeasData(sig(ch));
//                measSlewrate = (stopLevel-startLevel)*vRange / (measSlewrate*1e3);  // V/ms
// 
//                displayDcData( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                               setupPar[input].expectValue, measSlewrate,
//                               100,100,setupPar[input].ofsError, maxrngError,0, 0, 0, hdrFlag, 0);
//             }  // read each channel
//          }
    } // for i=0.. nr of tests
  }  // for input speed

  inst()->setDelay(sig(), 0.0);
  inst()->setExtMeasTrigger(sig(), T_Soft);
  inst()->setVIGates(sig(), Off, Off);
  inst()->setOGateHigh(sig(), Off);
  inst()->setOGateLow(sig(), Off);
  inst()->unlinkFS(sig());      // short internal force & sense
  inst()->setSlewRate(sig(), Fast);
  inst()->setSettlingTime(sig(), Fast);

  return result();
}

void Vis16TestMeasureSlewRate::initTestName()
{
  setTestName("Test Slew Rate");
}

void Vis16TestMeasureSlewRate::registerTask()
{
   //Register("Test Slew Rate", keTSKTYPE_DIAGNOSTICS, "100", "002", 
   //         "Slewratetest at rising Edge");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestMeasureSlewRate::test()
{
  struct setup_t {
    int            testId; 
    double         vRange;
    double         sampleFreq;
    CSCVIS16Timing slewRate;
    CSCVIS16Timing settlingTime;
    double         pulseTime;
    STI_UNITS      unit;
    double         LoLimit;
    double         HiLimit;
    const char*    resultName;
  };

  const setup_t setupPar[] = {
   //  TestID VR,   frq,   slewr, settlingt  pulseT, unit, LoLimit, HiLimit,  resultname
    {  1000,  2.0, 250e3,  Fast,  VeryFast,  0.5e-3,  U_V,   1.86,     2.1,   "VR=2V,   SR=Fast  ST=VeryFast" },
    {  2000,  2.0, 250e3,  Fast,  Fast,      0.5e-3,  U_V,   1.84,    2.08,   "VR=2V,   SR=Fast  ST=Fast"     },
    {  3000,  2.0, 250e3,  Fast,  Slow,        1e-3,  U_V,   1.79,    2.03,   "VR=2V,   SR=Fast  ST=Slow"     },
    {  4000,  2.0, 250e3,  Fast,  VerySlow,  1.5e-3,  U_V,   1.28,    1.52,   "VR=2V,   SR=Fast  ST=VerySlow" },
    {  5000,  2.0, 250e3,  Slow,  VeryFast,  0.5e-3,  U_V,   1.79,    2.03,   "VR=2V,   SR=Slow  ST=VeryFast" },
    {  6000,  2.0, 250e3,  Slow,  Fast,      0.5e-3,  U_V,   1.68,    1.92,   "VR=2V,   SR=Slow  ST=Fast"     },
    {  7000,  2.0, 250e3,  Slow,  Slow,        1e-3,  U_V,   1.37,    1.76,   "VR=2V,   SR=Slow  ST=Slow"     },
    {  8000,  2.0, 250e3,  Slow,  VerySlow,    2e-3,  U_V,   0.53,    0.77,   "VR=2V,   SR=Slow  ST=VerySlow" },

    {  9000,  6.0, 250e3,  Fast,  VeryFast,  0.5e-3,  U_V,   5.62,    6.34,   "VR=6V,   SR=Fast  ST=VeryFast" },
    { 10000,  6.0, 250e3,  Fast,  Fast,      0.5e-3,  U_V,   5.38,     6.1,   "VR=6V,   SR=Fast  ST=Fast"     },
    { 11000,  6.0, 250e3,  Fast,  Slow,        1e-3,  U_V,   4.81,    5.53,   "VR=6V,   SR=Fast  ST=Slow"     },
    { 12000,  6.0, 250e3,  Fast,  VerySlow,    3e-3,  U_V,   2.02,    2.74,   "VR=6V,   SR=Fast  ST=VerySlow" },
    { 13000,  6.0, 250e3,  Slow,  VeryFast,  0.5e-3,  U_V,   5.55,    6.27,   "VR=6V,   SR=Slow  ST=VeryFast" },
    { 14000,  6.0, 250e3,  Slow,  Fast,      1.5e-3,  U_V,   4.21,    5.36,   "VR=6V,   SR=Slow  ST=Fast"     },
    { 15000,  6.0, 250e3,  Slow,  Slow,        2e-3,  U_V,   2.76,    3.54,   "VR=6V,   SR=Slow  ST=Slow"     },
    { 16000,  6.0, 250e3,  Slow,  VerySlow,    5e-3,  U_V,   0.49,    1.21,   "VR=6V,   SR=Slow  ST=VerySlow" },

    { 17000, 20.0, 250e3,  Fast,  VeryFast,  0.5e-3,  U_V,  18.77,   21.17,   "VR=20V,  SR=Fast  ST=VeryFast" },
    { 18000, 20.0, 250e3,  Fast,  Fast,        1e-3,  U_V,  14.98,   17.38,   "VR=20V,  SR=Fast  ST=Fast"     },
    { 19000, 20.0, 250e3,  Fast,  Slow,        2e-3,  U_V,   9.98,   12.38,   "VR=20V,  SR=Fast  ST=Slow"     },
    { 20000, 20.0, 250e3,  Fast,  VerySlow,   10e-3,  U_V,   1.84,    4.24,   "VR=20V,  SR=Fast  ST=VerySlow" },
    { 21000, 20.0, 250e3,  Slow,  VeryFast,  0.5e-3,  U_V,  18.75,   21.15,   "VR=20V,  SR=Slow  ST=VeryFast" },
    { 22000, 20.0, 250e3,  Slow,  Fast,        1e-3,  U_V,   7.53,    9.93,   "VR=20V,  SR=Slow  ST=Fast"     },
    { 23000, 20.0, 250e3,  Slow,  Slow,        3e-3,  U_V,   3.19,    5.59,   "VR=20V,  SR=Slow  ST=Slow"     },
    { 24000, 20.0, 250e3,  Slow,  VerySlow,   15e-3,  U_V,   -0.3,     2.1,   "VR=20V,  SR=Slow  ST=VerySlow" },

    { 25000, 60.0, 250e3,  Fast,  VeryFast,  0.5e-3,  U_V,   52.5,    59.7,   "VR=60V,  SR=Fast  ST=VeryFast" },
    { 26000, 60.0, 250e3,  Fast,  Fast,        3e-3,  U_V,   21.7,    28.9,   "VR=60V,  SR=Fast  ST=Fast"     },
    { 27000, 60.0, 250e3,  Fast,  Slow,        5e-3,  U_V,   10.6,    17.8,   "VR=60V,  SR=Fast  ST=Slow"     },
    { 28000, 60.0, 250e3,  Fast,  VerySlow,   30e-3,  U_V,   -0.5,     6.7,   "VR=60V,  SR=Fast  ST=VerySlow" },
    { 29000, 60.0, 250e3,  Slow,  VeryFast,  1.5e-3,  U_V,  37.09,   47.68,   "VR=60V,  SR=Slow  ST=VeryFast" },
    { 30000, 60.0, 250e3,  Slow,  Fast,        4e-3,  U_V,   5.16,   12.36,   "VR=60V,  SR=Slow  ST=Fast"     },
    { 31000, 60.0, 250e3,  Slow,  Slow,       10e-3,  U_V,    0.7,     7.9,   "VR=60V,  SR=Slow  ST=Slow"     },
    { 32000, 60.0, 250e3,  Slow,  VerySlow,   40e-3,  U_V,   -2.8,     4.4,   "VR=60V,  SR=Slow  ST=VerySlow" },
  };

  double vgtDelay = 0;
  double vgtPulse = 0;
  double igtDelay = 0;
  double igtPulse = 0;

  double  iRange = 0.030;
  double  vRange = 0;
  double  pClamp = 0.0250;
  double  nClamp = -0.020;
  double  measFilter = 0.0;    //   open filter
  signed int  sampleCount = 2;
  double  sampleFreq = 0;    // only for display waves
  int  testNr = 1;  // nr of measurements per setup

  double waitMeasureReady = 0;   // s
  double measVoltage = 0.0;
  int ch = 0;
  int prev_ch = 16;

  std::string testName = "Slewrate";

  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  inst()->linkFS(sig());      // short internal force & sense
  inst()->setSlewRate(sig(), Fast);
  inst()->setSettlingTime(sig(), Fast);
  inst()->setIClamp(sig(), iRange, pClamp, nClamp);
  inst()->setVForce(sig(), 2, 0);
  inst()->setOGateLow(sig(), On);
  inst()->setOGateHigh(sig(), On);
  PhxUtils::DmdBus_waitMilliSecDly(slot(),5);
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

  bool localRes;
  for ( int input = 0; input < 32; input++ ) {        // test for all slew rates & settling times
    vRange = setupPar[input].vRange;
    vgtPulse = setupPar[input].pulseTime;
    igtPulse = igtDelay + vgtDelay + vgtPulse +  vgtPulse;
    waitMeasureReady = igtPulse;   // s

    sampleFreq = setupPar[input].sampleFreq;
    if ( isReadSampleRam() ) {    // to sample and display the whole wave - only for debug
      sampleCount = static_cast<signed int>( igtPulse / (1/sampleFreq));
      if ( sampleCount > 1023 ) {
        sampleCount = 1023;
        sampleFreq = (sampleCount/igtPulse);
      }
      if ( sampleCount < 1)
        sampleCount=1;
      inst()->setDelay(sig(), 0);
    }
    inst()->setSampleFrequency(sig(), sampleFreq);
    inst()->setMultiple(sig(), sampleCount);

    inst()->setVForce(sig(), vRange, vRange);

    inst()->setVGateTimer(sig(), vgtDelay, vgtPulse,T_Soft);
    inst()->setIGateTimer(sig(), igtDelay, igtPulse,T_Soft);

    inst()->setSlewRate(sig(), setupPar[input].slewRate);
    inst()->setSettlingTime(sig(), setupPar[input].settlingTime);

    for ( int i = 0; i < testNr ; i++ ) {
      ML_BEGIN
        localRes = true;
        measVoltage = triggerAndMeasure(sig(), 0 , waitMeasureReady);

SERIAL_CHANNEL_LOOP_BEGIN
        if(prev_ch != ch) // Iterate through each selected iPin
        {
          setChannel(ch);
          double timeoutS(0.01);
          bool measureCompleted(true);
          inst()->getMeasuredValue(sig(ch),0,timeoutS,measVoltage,measureCompleted);
          if(measureCompleted == false) {
              cout << "Vis16TestMeasureSlewRate::test: getMeasuredValue timed out" << endl;
              setResult(false);
          }
          localRes &= displayDcDataAbslimit(ch, setupPar[input].resultName, setupPar[input].unit,
                              measVoltage, setupPar[input].LoLimit, setupPar[input].HiLimit,
                              setupPar[input].testId);
          prev_ch = ch;
        }
SERIAL_CHANNEL_LOOP_END
      prev_ch = 16;
      ML_END(localRes);
//          if (channel() != allChannels()) {
//  //        measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
// 
//             displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                           setupPar[input].expectValue, measVoltage,
//                           100,100,0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
//          }
//          else {
//             for ( int ch = 0; ch < 16 ; ch++ )   {
//                inst()->getMeasuredValue( sig(ch),0,measVoltage);
//  //           measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
//                displayDcData( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 3,
//                               setupPar[input].expectValue, measVoltage,
//                               100,100,0,0,1, maxFsrError, setupPar[input].fsRange, hdrFlag, 0);
//             }  // read each channel
//          }
    } // for i=0.. nr of tests
  }  // for input speed

  inst()->setDelay(sig(), 0.0);
  inst()->setExtMeasTrigger(sig(), T_Soft);
  inst()->setVIGates(sig(), Off, Off);
  inst()->setOGateHigh(sig(), Off);
  inst()->setOGateLow(sig(), Off);
  inst()->unlinkFS(sig());      // short internal force & sense
  inst()->setSlewRate(sig(), Fast);
  inst()->setSettlingTime(sig(), Fast);

  return result();
}

void Vis16TestCalMuxForceCurrent::initTestName()
{
  setTestName("Test CalMux Force Current");
}

void Vis16TestCalMuxForceCurrent::registerTask()
{
   //Register("Test CalMux Force Current", keTSKTYPE_DIAGNOSTICS, "80", "002", 
   //         "Force Current at different CAL Loads, measure Voltage");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestCalMuxForceCurrent::test()
{
   signed int    testNr  = 1;    // number of  measurements per setup
   double  measFilter= 21000;    // -1.0,   0.0,  5000,  21000
   double   measValue = 0.0;
   CSCVIS16StCalLoad  lastLoad = StLoadNone;

   double  absError = 0;
   double  waitTime = 0;
   int breakLevel = 1;
   std::string  testName = "ForceV MeasI";
   int ch = 0;
   int prev_ch = 16;

   struct  setup_t   {   int testId; const char*    resultName;
      double    voltage;
      double    vRange;
      double    current;
      double    iRange;
      CSCVIS16StCalLoad  load;  //   StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
      double    waitTime;  // waittime before measurement in s
      double    expectValue;
      STI_UNITS    unit;
      double    sampleFreq;
      int    sampleCount;
      double    absError;  //fsr error regarding fsrRange
      double    absErrorInt;  //fsr error regarding fsrRange
   };

  //  resultname    volt,   VR,   curr, CR,   wait, expect, unit, frq, samplenr,  error,  errorInt,

   const  setup_t   setupPar[]  =   {
//      "                              "
      {1000, " 290nA @10MOhm IR=300nA VR= 6V", 5.0,  6.0,  290e-9,  300e-9,  St10M,  50e-3,  2.9,  U_V,100e3, 100,2.0,  1.0},
      {2000, "-290nA @10MOhm IR=300nA VR= 6V",-5.0,  6.0,  290e-9,  300e-9,  St10M,  50e-3,  -2.9,  U_V,100e3, 100,2.0,  1.0},

      {3000, " 290nA @1MOhm  IR=300nA VR= 2V", 2.0,2.0,  290e-9,  300e-9,  St1M,  50e-3,  290e-3,  U_mV,100e3, 100,2.0,  1.0},
      {4000, "-290nA @1MOhm  IR=300nA VR= 2V",-2.0,2.0,  290e-9,  300e-9,  St1M,  50e-3,-290e-3,  U_mV,100e3, 100,2.0,  1.0},

      {5000, " 2.9uA @1MOhm  IR=3uA   VR= 6V", 5.0,  6.0,  2.9e-6,  3e-6,  St1M,  20e-3,  2.9,  U_V,100e3, 100,  2.0,  1.0},
      {6000, "-2.9uA @1MOhm  IR=3uA   VR= 6V",-5.0,  6.0,  2.9e-6,  3e-6,  St1M,  20e-3,  -2.9,  U_V,100e3, 100,  2.0,  1.0},

      {7000, " 290uA @10kOhm IR=300uA VR= 6V", 5.0,  6.0,  290E-6,  300E-6,  St10K,  10e-3,  2.9,  U_V,100e3, 100,  1.0,  1.0},
      {8000, "-290uA @10kOhm IR=300uA VR= 6V",-5.0,  6.0,  290E-6,  300E-6,  St10K,  10e-3,  -2.9,  U_V,100e3, 100,  1.0,  1.0},

      {9000, " 2.9mA @1kOhm  IR=3mA   VR= 6V",5.0,  6.0,  2.9E-3,  3E-3,  St1K,  5e-3,  2.9,  U_V,100e3, 100,  1.0,  1.0},
      {10000, "-2.9mA @1kOhm  IR=3mA   VR= 6V",-5.0,  6.0,  2.9E-3,  3E-3,  St1K,  5e-3,  -2.9,  U_V,100e3, 100,  1.0,  1.0},

      {11000, " 29mA  @100Ohm IR=30mA  VR= 6V",5.0,  6.0,  29E-3,  30E-3,  St100R,  10e-3,  2.9,  U_V,100e3, 100,  1.0,  1.0},
      {12000, "-29mA  @100Ohm IR=30mA  VR= 6V",-5.0,  6.0,  29E-3,  30E-3,  St100R,  10e-3,  -2.9,  U_V,100e3, 100,  1.0,  1.0},

      {13000, " 290mA @10Ohm  IR=300mA VR= 6V",5.0,  6.0,  290E-3,  300E-3,  St10R,  5e-3,  2.9,  U_V,100e3, 50,  1.0,  1.0},
      {14000, "-290mA @10Ohm  IR=300mA VR= 6V",-5.0,  6.0,  290E-3,  300E-3,  St10R,  5e-3,  -2.9,  U_V,100e3, 50,  1.0,  1.0},
   };

   setBreakLevel(); // sets break level to char param "BREAK_LEVEL"
   // CWLEE: Set cal data
   inst()->resetCalValues(slot(), ALL_VIS16_CH);
   inst()->loadCalValues(slot(), ALL_VIS16_CH);

SERIAL_CHANNEL_LOOP_BEGIN
 if(prev_ch != ch) // Iterate through each selected iPin
 {
   setChannel(ch);

   inst()->setIClamp(sig(), 30e-3, 30e-3, -30e-3);
   inst()->setVForce(sig(), 6.0, 0);
   inst()->setSlewRate(sig(), Fast);
   inst()->setSettlingTime(sig(), Fast);
   inst()->setOGateLow(sig(), On);
   inst()->setOGateHigh(sig(), On);
   PhxUtils::DmdBus_waitMilliSecDly(slot(),5);

   inst()->setMeasMode(sig(), Voltage);
   inst()->setMeasFilter(sig(), measFilter);
   inst()->setDelay(sig(), 0.0);
//     inst()->setPeriods(sig(), 1);
   inst()->setExtMeasTrigger(sig(), T_Soft);

   inst()->setAGNDToCalBus(slot(), true, true);  // connect calbus to AGND
   PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
   
   for ( int input = 0; input < 14 ; input++ ) {    // loop over all tests

      if (lastLoad != setupPar[input].load) {
         inst()->setCalibrationLoads(slot(), setupPar[input].load);      // select load
          // connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
         inst()->setChannelToCalBus(slot(), channel(), On, On,  On, On, true);
         PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
      }
          // set voltage and current ranges
      inst()->setIClamp(sig(), setupPar[input].iRange, setupPar[input].current, -setupPar[input].current);
      inst()->setVForce(sig(), setupPar[input].vRange, setupPar[input].voltage);

//    for wave test
//  inst()->setSampleFrequency(sig(), 10e3);
//  inst()->setMultiple(sig(), 1000);
//  waitTime=0;

      inst()->setSampleFrequency(sig(), setupPar[input].sampleFreq);
      inst()->setMultiple(sig(), setupPar[input].sampleCount);
      waitTime = setupPar[input].waitTime;

      for ( int i = 0; i < testNr ; i++ ) {
         ML_BEGIN
         ostringstream measTypeSS;
         measTypeSS << "V  " << setupPar[input].resultName;
         measValue = VIonMeasureAndOff(measTypeSS.str().c_str(),breakLevel, sig(), waitTime, 0);
//    measValue = normToUnit ( setupPar[input].unit, measValue);

         absError = setupPar[input].absError;  // later also pr Limits
         ML_END(displayDcData(channel(), setupPar[input].resultName, setupPar[input].unit,
                       setupPar[input].expectValue, measValue,
                       0 , absError, 0,0,0, setupPar[input].testId));
         
      }  // for i
   }  // for input

// *******   open channel to calbus and cal Load   ******************
   inst()->setCalibrationLoads(slot(), StLoadNone);
   inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off, true);
   inst()->setAGNDToCalBus(slot(), false, false);    // open AGND from Calbus
   PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

   gateOffVMode(sig());
   inst()->setOGateHigh(sig(), Off);
   inst()->setOGateLow(sig(), Off);
   prev_ch = ch;
 }
SERIAL_CHANNEL_LOOP_END
   prev_ch = 16;
   
   return result();
}

void Vis16TestCalMuxForceVoltage::initTestName()
{
  setTestName("Test CalMux Force Voltage");
}

void Vis16TestCalMuxForceVoltage::registerTask()
{
   //Register("Test CalMux Force Voltage", keTSKTYPE_DIAGNOSTICS, "70", "002", 
   //         "Force Voltage at different CAL Loads, measure Current");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestCalMuxForceVoltage::test()
{
  signed int testNr = 1;    // number of  measurements per setup
  double measFilter = 21000;    // -1.0,   0.0,  5000,  21000
  double measValue  = 0.0;
  CSCVIS16StCalLoad lastLoad = StLoadNone;

  double  absError = 0;
  double  waitTime = 0;
  int     breakLevel = 1;
  std::string testName = "ForceV MeasI";
  int ch = 0;
  int prev_ch = 16;

  struct setup_t {
    int testId; const char* resultName;
    double            voltage;
    double            vRange;
    double            current;
    double            iRange;
    CSCVIS16StCalLoad load;  //   StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
    double            waitTime;  // waittime before measurement in s
    double            expectValue;
    STI_UNITS         unit;
    double            sampleFreq;
    int               sampleCount;
    double            absError;     //fsr error regarding fsrRange
    double            absErrorInt;  //fsr error regarding fsrRange
  };


  const setup_t setupPar[] = {
    //         resultname                       volt,   VR,    curr,      CR,   Load,   wait,  expect,  unit,   frq, samplenr,  error,  errorInt
    {  1000, " 2.90V @10MOhm IR=300nA VR= 6V",   2.9,  6.0,  300e-9,  300e-9,  St10M,  50e-3,  290e-9,  U_nA, 100e3, 100,  2.0,  1.0 },
    {  2000, "-2.90V @10MOhm IR=300nA VR= 6V",  -2.9,  6.0,  300e-9,  300e-9,  St10M,  50e-3, -290e-9,  U_nA, 100e3, 100,  2.0,  1.0 },

    {  3000, " 290mV @1MOhm  IR=300nA VR= 2V",  0.29,  2.0,  300e-9,  300e-9,   St1M,  50e-3,  290e-9,  U_nA, 100e3, 100,  2.0,  1.0 },
    {  4000, "-290mV @1MOhm  IR=300nA VR= 2V", -0.29,  2.0,  300e-9,  300e-9,   St1M,  50e-3, -290e-9,  U_nA, 100e3, 100,  2.0,  1.0 },

    {  5000, " 2.90V @1MOhm  IR=3uA   VR= 6V",   2.9,  6.0,    3e-6,    3e-6,   St1M,  20e-3,  2.9e-6,  U_uA, 100e3, 100,  2.0,  1.0 },
    {  6000, "-2.90V @1MOhm  IR=3uA   VR= 6V",  -2.9,  6.0,    3e-6,    3e-6,   St1M,  20e-3, -2.9e-6,  U_uA, 100e3, 100,  2.0,  1.0 },

    {  7000, " 2.90V @10kOhm IR=300uA VR= 6V",   2.9,  6.0,  300E-6,  300E-6,  St10K,  10e-3,  290e-6,  U_uA, 100e3, 100,  1.0,  1.0 },
    {  8000, "-2.90V @10kOhm IR=300uA VR= 6V",  -2.9,  6.0,  300E-6,  300E-6,  St10K,  10e-3, -290e-6,  U_uA, 100e3, 100,  1.0,  1.0 },

    {  9000, " 10.0V @10kOhm IR=3mA   VR=20V",  10.0, 20.0,    3E-3,    3E-3,  St10K,  10e-3,    1e-3,  U_mA, 100e3, 100,  1.0,  1.0 },
    { 10000, "-10.0V @10kOhm IR=3mA   VR=20V", -10.0, 20.0,    3E-3,    3E-3,  St10K,  10e-3,   -1e-3,  U_mA, 100e3, 100,  1.0,  1.0 },

    { 11000, " 10.0V @10kOhm IR=30mA  VR=20V",  20.0, 20.0,   30E-3,   30E-3,  St10K,  10e-3,    2e-3,  U_mA, 100e3, 100,  1.5,  1.0 },
    { 12000, "-10.0V @10kOhm IR=30mA  VR=20V", -20.0, 20.0,   30E-3,   30E-3,  St10K,  10e-3,   -2e-3,  U_mA, 100e3, 100,  1.5,  1.0 },

    { 13000, " 20.0V @10kOhm IR=30mA  VR=60V",  20.0, 60.0,   20E-3,   30E-3,  St10K,  10e-3,    2e-3,  U_mA, 100e3, 100,  1.5,  1.0 },
    { 14000, "-20.0V @10kOhm IR=30mA  VR=60V", -20.0, 60.0,   20E-3,   30E-3,  St10K,  10e-3,   -2e-3,  U_mA, 100e3, 100,  1.5,  1.0 },

    { 15000, " 2.90V @1kOhm  IR=3mA   VR= 6V",   2.8,  6.0,    3E-3,    3E-3,   St1K,   5e-3,  2.8e-3,  U_mA, 100e3, 100,  1.0,  1.0 },
    { 16000, "-2.90V @1kOhm  IR=3mA   VR= 6V",  -2.8,  6.0,    3E-3,    3E-3,   St1K,   5e-3, -2.8e-3,  U_mA, 100e3, 100,  1.0,  1.0 },

    { 17000, " 2.90V @100Ohm IR=30mA  VR= 6V",   2.8,  6.0,   30E-3,   30E-3, St100R,  10e-3,   28e-3,  U_mA, 100e3, 100,  1.0,  1.0 },
    { 18000, "-2.90V @100Ohm IR=30mA  VR= 6V",  -2.8,  6.0,   30E-3,   30E-3, St100R,  10e-3,  -28e-3,  U_mA, 100e3, 100,  1.0,  1.0 },

    { 19000, " 1.50V @10Ohm  IR=300mA VR= 6V",   1.5,  6.0,  300E-3,  300E-3,  St10R,   5e-3,  150e-3,  U_mA, 100e3,  50,  1.0,  1.0 },
    { 20000, "-1.50V @10Ohm  IR=300mA VR= 6V",  -1.5,  6.0,  300E-3,  300E-3,  St10R,   5e-3, -150e-3,  U_mA, 100e3,  50,  1.0,  1.0 },
  };

  setBreakLevel(); // sets break level to char param "BREAK_LEVEL"
  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

SERIAL_CHANNEL_LOOP_BEGIN
  if(prev_ch != ch) // Iterate through each selected iPin
  {
    setChannel(ch);

    inst()->setIClamp(sig(), 30e-3, 30e-3, -30e-3);
    inst()->setVForce(sig(), 6.0, 0);
    inst()->setSlewRate(sig(), Fast);
    inst()->setSettlingTime(sig(), Fast);
    inst()->setOGateLow(sig(), On);
    inst()->setOGateHigh(sig(), On);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),5);

    inst()->setMeasMode(sig(), Current);
    inst()->setMeasFilter(sig(), measFilter);
    inst()->setDelay(sig(), 0.0);
//  inst()->setPeriods(sig(), 1);
    inst()->setExtMeasTrigger(sig(), T_Soft);

    inst()->setAGNDToCalBus(slot(), true, true);  // connect calbus to AGND
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

    for ( int input = 0; input < 20 ; input++ ) {    // loop over all tests
      if ( lastLoad != setupPar[input].load ) {
        inst()->setCalibrationLoads(slot(), setupPar[input].load);      // select load
        // connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
        inst()->setChannelToCalBus(slot(), channel(), On, On,  On, On, true);
        PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
      }
      // set voltage and current ranges
      inst()->setIClamp(sig(), setupPar[input].iRange, setupPar[input].current, -setupPar[input].current);
      inst()->setVForce(sig(), setupPar[input].vRange, setupPar[input].voltage);

//    for wave test
//    inst()->setSampleFrequency(sig(), 10e3);
//    inst()->setMultiple(sig(), 1000);
//    waitTime=0;

      inst()->setSampleFrequency(sig(), setupPar[input].sampleFreq);
      inst()->setMultiple(sig(), setupPar[input].sampleCount);
      waitTime = setupPar[input].waitTime;

      for ( int i = 0; i < testNr ; i++ ) {
        ML_BEGIN
          ostringstream measTypeSS;
          measTypeSS << "A  " << setupPar[input].resultName;
          measValue = VIonMeasureAndOff(measTypeSS.str().c_str(),breakLevel, sig(), waitTime, 0);
//        measValue = normToUnit ( setupPar[input].unit, measValue);

          absError = setupPar[input].absError;  // later also pr Limits
        ML_END(displayDcData(channel(), setupPar[input].resultName, setupPar[input].unit,
                       setupPar[input].expectValue, measValue,
                       0 , absError, 0,0,0, setupPar[input].testId));
      }  // for i
    }  // for input

// *******   open channel to calbus and cal Load   ******************
    inst()->setCalibrationLoads(slot(), StLoadNone);
    inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off, true);
    inst()->setAGNDToCalBus(slot(), false, false);    // open AGND from Calbus
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

    gateOffVMode(sig());
    inst()->setOGateHigh(sig(), Off);
    inst()->setOGateLow(sig(), Off);
    prev_ch = ch;
  }
SERIAL_CHANNEL_LOOP_END
  prev_ch = 16;

  return result();
}

void Vis16TestVCompGoNogo::initTestName()
{
  setTestName("Test VComp Go_NoGo");
}

void Vis16TestVCompGoNogo::registerTask()
{
   //Register("Test VComp Go/NoGo", keTSKTYPE_DIAGNOSTICS, "160", "002", 
   //         "Test Voltage Comparators");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestVCompGoNogo::test()
{
  double  iRange = 0.030;
  double  pClamp = 0.0250;
  double  nClamp = -0.020;
  double  compVoltageAtEnd;
  signed int readCompSwiched;
  int  testNr = 1;
  int  nrOfReadings = 10;
  int  hystereseOn = 0;
  int  nrOfIntegrations = 1;
  int ch = 0;
  int prev_ch = 16;

  struct setup_t {
    int testId; signed int CompNr;    //  1=Voh,   2 Vol
    double      forceRange;
    double      forceValue;
    STI_UNITS   unit;
    double      fsrError;  // limit in % FSR
    const char* resultName;
  };

  const setup_t setupPar[] = {
  //         CompNr, vRange, voltage, unit, fsrError,  resultname
    {  1000,      1,   2.0,     -2.0,  U_V,      1.0,  "V1 - Voh  @-2.0V  VR=2V"   },
    {  2000,      1,   2.0,      0.0,  U_V,      1.0,  "V1 - Voh  @ 0.0V  VR=2V"   },
    {  3000,      1,   2.0,      2.0,  U_V,      1.0,  "V1 - Voh  @ 2.0V  VR=2V"   },
    {  4000,      2,   2.0,     -2.0,  U_V,      1.0,  "V2 - Vol  @-2.0V  VR=2V"   },
    {  5000,      2,   2.0,      0.0,  U_V,      1.0,  "V2 - Vol  @ 0.0V  VR=2V"   },
    {  6000,      2,   2.0,      2.0,  U_V,      1.0,  "V2 - Vol  @ 2.0V  VR=2V"   },

    {  7000,      1,   6.0,     -6.0,  U_V,      1.0,  "V1 - Voh  @-6.0V  VR=6V"   },
    {  8000,      1,   6.0,      0.0,  U_V,      1.0,  "V1 - Voh  @ 0.0V  VR=6V"   },
    {  9000,      1,   6.0,      6.0,  U_V,      1.0,  "V1 - Voh  @ 6.0V  VR=6V"   },
    { 10000,      2,   6.0,     -6.0,  U_V,      1.0,  "V2 - Vol  @-6.0V  VR=6V"   },
    { 11000,      2,   6.0,      0.0,  U_V,      1.0,  "V2 - Vol  @ 0.0V  VR=6V"   },
    { 12000,      2,   6.0,      6.0,  U_V,      1.0,  "V2 - Vol  @ 6.0V  VR=6V"   },

    { 13000,      1,  20.0,    -20.0,  U_V,      1.0,  "V1 - Voh  @-20.0V  VR=20V" },
    { 14000,      1,  20.0,      0.0,  U_V,      1.0,  "V1 - Voh  @ 0.0V   VR=20V" },
    { 15000,      1,  20.0,     20.0,  U_V,      1.0,  "V1 - Voh  @ 20.0V  VR=20V" },
    { 16000,      2,  20.0,    -20.0,  U_V,      1.0,  "V2 - Vol  @-20.0V  VR=20V" },
    { 17000,      2,  20.0,      0.0,  U_V,      1.0,  "V2 - Vol  @ 0.0V   VR=20V" },
    { 18000,      2,  20.0,     20.0,  U_V,      1.0,  "V2 - Vol  @ 20.0V  VR=20V" },

    { 19000,      1,  60.0,    -60.0,  U_V,      1.0,  "V1 - Voh  @-60.0V  VR=60V" },
    { 20000,      1,  60.0,      0.0,  U_V,      1.0,  "V1 - Voh  @  0.0V  VR=60V" },
    { 21000,      1,  60.0,     60.0,  U_V,      1.0,  "V1 - Voh  @ 60.0V  VR=60V" },
    { 22000,      2,  60.0,    -60.0,  U_V,      1.0,  "V2 - Vol  @-60.0V  VR=60V" },
    { 23000,      2,  60.0,      0.0,  U_V,      1.0,  "V2 - Vol  @  0.0V  VR=60V" },
    { 24000,      2,  60.0,     60.0,  U_V,      1.0,  "V2 - Vol  @ 60.0V  VR=60V" },
  };
    
  int maxSteps = 24;
  std::string testName = "V-Comparator";

  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

SERIAL_CHANNEL_LOOP_BEGIN
  if(prev_ch != ch) // Iterate through each selected iPin
  {
    setChannel(ch);
   
    inst()->setIClamp(sig(), iRange, pClamp, nClamp);
    inst()->linkFS(sig());
    inst()->setSlewRate(sig(), Fast);    
    inst()->setSettlingTime(sig(), Fast);
    inst()->setVForce(sig(), 2.0, 0.0);
    inst()->setOGateLow(sig(), On);
    inst()->setOGateHigh(sig(), On);
    inst()->setVIGates(sig(), On, On);

    for ( int i = 0; i < testNr ; i++ ) {
      for ( int step = 0; step < maxSteps ; step++ ) {
        ML_BEGIN
         checkVCompBinarySearch(sig(),
                                setupPar[step].CompNr,       // number of Comp 1=V1,   2=V2
                                setupPar[step].forceRange,   // force and meas range  2V,6V, 20V, 60V
                                setupPar[step].forceValue,   // forced voltage = expected comparator switch voltage
                                nrOfReadings,                // number of digital reading per voltage
                                nrOfIntegrations,            // number of complete measurements
                                hystereseOn,                 // measure without hysterese
                                readCompSwiched,
                                compVoltageAtEnd ,
                                setupPar[step].resultName  // message for breakpoint
                               );

        ML_END(displayDcData(channel(), setupPar[step].resultName, setupPar[step].unit,
                       setupPar[step].forceValue, compVoltageAtEnd,
                       0,0,1, setupPar[step].fsrError, 2*setupPar[step].forceRange, setupPar[step].testId));

      }    // for steps - run all ranges
    }  // for testNr

    inst()->setVLimitHi(sig(), 2.1, 2.0);   //   set voh comparator to fs
    inst()->setVLimitLo(sig(), 2.1, 2.0);   //   set vol comparator to fs

    inst()->setVIGates(sig(), Off, Off);
    inst()->setOGateHigh(sig(), Off);
    inst()->setOGateLow(sig(), Off);
    prev_ch = ch;
  }
SERIAL_CHANNEL_LOOP_END
  prev_ch = 16;

  return result();
}

void Vis16TestICompGoNogo::initTestName()
{
  setTestName("Test IComp Go_NoGo");
}

void Vis16TestICompGoNogo::registerTask()
{
   //Register("Test IComp Go/NoGo", keTSKTYPE_DIAGNOSTICS, "161", "002", 
   //         "Test Current Comparators");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestICompGoNogo::test()
{
  double iRange = 0.030;
  double pClamp = 0.0250;
  double nClamp = -0.020;
  double vRange = 6;       // select  voltage range
  double voltage = 5;      // select  voltage
  double compVoltageAtEnd;
  signed int readCompSwiched;
   
  int  testNr = 1;
  int  nrOfReadings = 10;
  int  hystereseOn = 0;
  int  nrOfIntegrations = 1;
  int ch = 0;
  int prev_ch = 16;

  struct setup_t {
    int testId; signed int CompNr;    //  1=Voh,   2 Vol
    double            forceRange;
    double            forceValue;
    STI_UNITS         unit;
    double            fsrError;       // limit in % FSR
    CSCVIS16StCalLoad load;           // StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M
    const char*       resultName;
  };
             
  const setup_t setupPar[] = {
    //       CompNr,  vRange,      voltage,  unit,  fsrlimit,   load,  helptext
    {  1000,      3,  300e-9,      -300e-9,  U_nA,       0.5,  St10M,  "I1 - IOH  @ -300nA  IR=300nA" },
    {  2000,      3,  300e-9,  300e-9*0.01,  U_nA,       0.5,  St10M,  "I1 - IOH  @    0nA  IR=300nA" },
    {  3000,      3,  300e-9,       300e-9,  U_nA,       0.5,  St10M,  "I1 - IOH  @  300nA  IR=300nA" },
    {  4000,      4,  300e-9,      -300e-9,  U_nA,       0.5,  St10M,  "I2 - IOL  @ -300nA  IR=300nA" },
    {  5000,      4,  300e-9,  300e-9*0.01,  U_nA,       0.5,  St10M,  "I2 - IOL  @    0nA  IR=300nA" },
    {  6000,      4,  300e-9,       300e-9,  U_nA,       0.5,  St10M,  "I2 - IOL  @  300nA  IR=300nA" },

    {  7000,      3,    3e-6,        -3e-6,  U_uA,       0.5,   St1M,  "I1 - IOH  @   -3uA  IR=3uA"   },
    {  8000,      3,    3e-6,    3e-6*0.01,  U_uA,       0.5,   St1M,  "I1 - IOH  @    0uA  IR=3uA"   },
    {  9000,      3,    3e-6,         3e-6,  U_uA,       0.5,   St1M,  "I1 - IOH  @    3uA  IR=3uA"   },
    { 10000,      4,    3e-6,        -3e-6,  U_uA,       0.5,   St1M,  "I2 - IOL  @   -3uA  IR=3uA"   },
    { 11000,      4,    3e-6,    3e-6*0.01,  U_uA,       0.5,   St1M,  "I2 - IOL  @    0uA  IR=3uA"   },
    { 12000,      4,    3e-6,         3e-6,  U_uA,       0.5,   St1M,  "I2 - IOL  @    3uA  IR=3uA"   },

    { 13000,      3,  300e-6,      -300e-6,  U_uA,       0.5,  St10K,  "I1 - IOH  @ -300uA  IR=300uA" },
    { 14000,      3,  300e-6,  300e-6*0.01,  U_uA,       0.5,  St10K,  "I1 - IOH  @    0uA  IR=300uA" },
    { 15000,      3,  300e-6,       300e-6,  U_uA,       0.5,  St10K,  "I1 - IOH  @  300uA  IR=300uA" },
    { 16000,      4,  300e-6,      -300e-6,  U_uA,       0.5,  St10K,  "I2 - IOL  @ -300uA  IR=300uA" },
    { 17000,      4,  300e-6,  300e-6*0.01,  U_uA,       0.5,  St10K,  "I2 - IOL  @    0uA  IR=300uA" },
    { 18000,      4,  300e-6,       300e-6,  U_uA,       0.5,  St10K,  "I2 - IOL  @  300uA  IR=300uA" },

    { 19000,      3,    3e-3,        -3e-3,  U_mA,       0.5,   St1K,  "I1 - IOH  @   -3mA  IR=3mA"   },
    { 20000,      3,    3e-3,    3e-3*0.01,  U_mA,       0.5,   St1K,  "I1 - IOH  @    0mA  IR=3mA"   },
    { 21000,      3,    3e-3,         3e-3,  U_mA,       0.5,   St1K,  "I1 - IOH  @    3mA  IR=3mA"   },
    { 22000,      4,    3e-3,        -3e-3,  U_mA,       0.5,   St1K,  "I2 - IOL  @   -3mA  IR=3mA"   },
    { 23000,      4,    3e-3,    3e-3*0.01,  U_mA,       0.5,   St1K,  "I2 - IOL  @    0mA  IR=3mA"   },
    { 24000,      4,    3e-3,         3e-3,  U_mA,       0.5,   St1K,  "I2 - IOL  @    3mA  IR=3mA"   },

    { 25000,      3,   30e-3,       -30e-3,  U_mA,       0.5, St100R,  "I1 - IOH  @  -30mA  IR=30mA"  },
    { 26000,      3,   30e-3,   30e-3*0.01,  U_mA,       0.5, St100R,  "I1 - IOH  @    0mA  IR=30mA"  },
    { 27000,      3,   30e-3,        30e-3,  U_mA,       0.5, St100R,  "I1 - IOH  @   30mA  IR=30mA"  },
    { 28000,      4,   30e-3,       -30e-3,  U_mA,       0.5, St100R,  "I2 - IOL  @  -30mA  IR=30mA"  },
    { 29000,      4,   30e-3,   30e-3*0.01,  U_mA,       0.5, St100R,  "I2 - IOL  @    0mA  IR=30mA"  },
    { 30000,      4,   30e-3,        30e-3,  U_mA,       0.5, St100R,  "I2 - IOL  @   30mA  IR=30mA"  },

    { 31000,      3,  300e-3,      -300e-3,  U_mA,       0.5,  St10R,  "I1 - IOH  @ -300mA  IR=300mA" },
    { 32000,      3,  300e-3,  300e-3*0.01,  U_mA,       0.5,  St10R,  "I1 - IOH  @    0mA  IR=300mA" },
    { 33000,      3,  300e-3,       300e-3,  U_mA,       0.5,  St10R,  "I1 - IOH  @  300mA  IR=300mA" },
    { 34000,      4,  300e-3,      -300e-3,  U_mA,       0.5,  St10R,  "I2 - IOL  @ -300mA  IR=300mA" },
    { 35000,      4,  300e-3,  300e-3*0.01,  U_mA,       0.5,  St10R,  "I2 - IOL  @    0mA  IR=300mA" },
    { 36000,      4,  300e-3,       300e-3,  U_mA,       0.5,  St10R,  "I2 - IOL  @  300mA  IR=300mA" },
  };

  int maxSteps = 36;
  std::string testName = "I-Comparator";

  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  for(int ch=0;ch < 16;++ch) { // initialize Clamp to Dflt
    for(int _i_ = 0; _i_ < 6; ++_i_) {
      inst()->writeCalReg(slot(), ch,  ClampPOffset[_i_], 0);
      inst()->writeCalReg(slot(), ch,  ClampPGain[_i_], 1);
      inst()->writeCalReg(slot(), ch,  ClampNOffset[_i_], 0);
      inst()->writeCalReg(slot(), ch,  ClampNGain[_i_], 1);
    }
  }

SERIAL_CHANNEL_LOOP_BEGIN
  if(prev_ch != ch) // Iterate through each selected iPin
  {
    setChannel(ch);
    inst()->setIClamp(sig(), iRange, pClamp, nClamp);
    inst()->linkFS(sig());
    inst()->setSlewRate(sig(), Fast);    
    inst()->setSettlingTime(sig(), Fast);
    inst()->setVForce(sig(), vRange, voltage);
    inst()->setOGateLow(sig(), On);
    inst()->setOGateHigh(sig(), On);
//  inst()->setVIGates(sig(), On, On);

    // connect output to loads and low to AGND     
    inst()->setAGNDToCalBus(slot(), true, true);    // connect calbus to AGND
    // connect channel Hi_F, Hi_S, Hi_Guard,Lo_S to Calbus; all other channels open
    inst()->setChannelToCalBus(slot(), channel(), On, On,  On, On, true);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

    for ( int i = 0; i < testNr ; i++ ) {
      for ( int step = 0; step < maxSteps ; step++ ) {
        inst()->setVIGates(sig(), Off, Off);
        inst()->setCalibrationLoads(slot(), setupPar[step].load);      // select load
        PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

        ML_BEGIN
          checkVCompBinarySearch(sig(), 
                                setupPar[step].CompNr,     // number of Comp 1=V1,   2=V2
                                setupPar[step].forceRange,   // force and meas range  2V,6V, 20V, 60V
                                setupPar[step].forceValue,   // forced voltage = expected comparator switch voltage
                                nrOfReadings,      // number of digital reading per voltage
                                nrOfIntegrations,    // number of complete measurements
                                hystereseOn,       // measure without hysterese
                                readCompSwiched,
                                compVoltageAtEnd,
                                setupPar[step].resultName  // message for breakpoint
                               );

        ML_END(displayDcData(channel(), setupPar[step].resultName, setupPar[step].unit,
                       setupPar[step].forceValue,
                       compVoltageAtEnd,
                       0,0,1, setupPar[step].fsrError,
                       2*setupPar[step].forceRange, setupPar[step].testId ));

//      checkAndDisp(readCompSwiched, 1,1,    "CompV1 switched ok at level @1V");

      }    // for steps - run all ranges
    }  // for testNr

    // *******   open channel to calbus and cal Load   ******************
    inst()->setVIGates(sig(), Off, Off);

    inst()->setCalibrationLoads(slot(), StLoadNone);
    inst()->setChannelToCalBus(slot(), channel(), Off, Off, Off, Off, true);
    inst()->setAGNDToCalBus(slot(), false, false);    // open AGND from Calbus
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
      
    inst()->setVLimitHi(sig(), -2.1, 2.0);     //   set voh comparator to fs
    inst()->setVLimitLo(sig(), -2.1, 2.0);     //   set vol comparator to fs
    inst()->setILimitHi(sig(), -3.3e-6, 3e-6); //   set ioh comparator to fs
    inst()->setILimitLo(sig(), -3.3e-6, 3e-6); //   set iol comparator to fs

    inst()->setOGateHigh(sig(), Off);
    inst()->setOGateLow(sig(), Off);
    prev_ch = ch;
  }
SERIAL_CHANNEL_LOOP_END
  prev_ch = 16;

  //restore Cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  return result();
}

void Vis16TestDiffAmp::initTestName()
{
  setTestName("Test DiffVM");
}

void Vis16TestDiffAmp::registerTask()
{
   //Register("Test DiffVM", keTSKTYPE_DIAGNOSTICS, "110", "002", 
   //         "diffAmpTest between 2 Channels");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestDiffAmp::test()
{
  double  iRange = 0.030;
  double  pClamp = 0.0050;
  double  nClamp = -0.0050;
  double  measFilter = 21000;    // -1.0,   0.0,  5000,  21000
  signed int channelDiff = 0;
  double  lowLim, highLim;

  signed int testNr = 1;    // number of  measurements per voltage  temp
  double measVoltage = 0.0;

//double  maxErrorFS = (0.5  *2/100);  //  = x   *2/100    x=  max FSR error in % for limit calculation
//double  maxErrorOff = 0.015;  //  max Offset error for limit calculation
  double  absError, forceError;
  double  waitTime = 0;
  int     breakLevel = 1;
  std::string testName = "DiffVm Test";
  int ch = 0;
  int prev_ch = 16;

  struct setup_t {
    int testId; const char* resultName;
    double    voltage1;
    double    vRange1;
    double    voltage2;
    double    vRange2;
    double    diffRange;
    double    waitTime;  // waittime before measurement in s
    double    expectValue;
    STI_UNITS unit;
    double    sampleFreq;
    int       sampleCount;
    double    absError;  //+-offset error regarding expected value
    double    absErrorInt;  //f-offset error regarding expected value production limit
  };


// real FS / real LSB / Error 0.1%FSR are
//    20mV  FS+24mV  LSB=0.73uV  Error = +-40uV
//    200mV FS=240mV LSB=7.3uV   Error = +-400uV
//    2V    FS=2.4V  LSB=73uV    Error = +-4mV
//    5V    FS=12V   LSB=366uV   Error = +-10mV

// error calculation for offset:
//    10lsb, or 400uV what ever is larger
// error calculation for diffamp
//    error of forceing + 0.1% of DiffampRange
//    error of forceing = 0.02% + 0.02%FSR of forced Voltage

  const setup_t setupPar[] = {                  // offset 10lsb, 5lsb + 800uV for V10 modification and drift
  //        resultname                   volt1, VR1,  volt2, VR2,  diffR,   wait,  expect,  unit,    frq, samplenr,       error,        errorInt,
    { 1000, "Offset   VdiffR= 20mV    ",   0.0, 2.0,    0.0, 2.0,  20e-3, 100e-3,     0.0,  U_uV,  100e3,     1000,  300e-6 + 800e-6,    80e-6 },
    { 2000, "Offset   VdiffR=200mV    ",   0.0, 2.0,    0.0, 2.0, 200e-3, 100e-3,     0.0,  U_uV,  100e3,     1000,  300e-6 + 800e-6,    80e-6 },
    { 3000, "Offset   VdiffR=  2V     ",   0.0, 2.0,    0.0, 2.0,    2.0,  50e-3,     0.0,  U_mV,  100e3,      100,  732e-6 + 800e-6,   366e-6 },
    { 4000, "Offset   VdiffR=  5V     ",   0.0, 2.0,    0.0, 2.0,    5.0,  50e-3,     0.0,  U_mV,  100e3,      100, 3.66e-3 + 800e-6,  1.83e-3 },
                          // tbd temp spec
    { 5000, "Vdiff=+20mV  VdiffR= 20mV  ", 0.0, 2.0,  20e-3, 2.0,  20e-3,  50e-3,  -20e-3,  U_mV,  100e3,     1000,   40e-6 + 800e-6,    80e-6 },
    { 6000, "Vdiff=+200mV VdiffR=200mV  ", 0.0, 2.0, 200e-3, 2.0, 200e-3,  50e-3, -200e-3,  U_mV,  100e3,     1000,  400e-6 + 800e-6,    80e-6 },
    { 7000, "Vdiff=+2V    VdiffR=  2V   ", 0.0, 2.0,    2.0, 2.0,    2.0,  50e-3,    -2.0,  U_mV,  100e3,      100,    4e-3 + 800e-6,    80e-6 },
    { 8000, "Vdiff=+5V    VdiffR=  5V   ", 0.0, 2.0,    5.0, 6.0,    5.0,  50e-3,    -5.0,  U_mV,  100e3,      100,   10e-3 + 800e-6,    80e-6 },
  };

  setBreakLevel(); // sets break level to char param "BREAK_LEVEL"
//for(int ch=0;ch < 8;ch++) {
//  setChannel(ch+24);

  //msg() << "CH=" << *ch << "  ch % 1=" << (*ch)%1 << endl;
  //lot(msg());
SERIAL_CHANNEL_LOOP_BEGIN
  if(prev_ch != ch) // Iterate through each selected iPin
  {
    setChannel(ch);
    if ( ((ch) % 2) != 0 ) continue;
    setChannel(((ch)/2)+24);

    // select single channel for measurement
    channelDiff = ((channel()-24)*2);

    // CWLEE: Set cal data
    inst()->resetCalValues(slot(), ALL_VIS16_CH);
    inst()->loadCalValues(slot(), ALL_VIS16_CH);

    inst()->setSlewRate(sig(), Fast);
    inst()->setSettlingTime(sig(), Fast);

//  inst()->setIClamp(sig(), iRange, pClamp, nClamp);
    inst()->setIClamp(sig(channelDiff), iRange, pClamp, nClamp);
    inst()->setIClamp(sig(channelDiff+1), 3e-6, 0.1e-6, -0.1e-6);
    inst()->setVForce(sig(), 2.0, 0.0);
    inst()->linkFS(sig());

    inst()->setMeasMode(sig(), DiffVM);
    inst()->setMeasMode(sig(channelDiff+1), Voltage);
    inst()->setMeasFilter(sig(), measFilter);
    inst()->setDelay(sig(), 0.0);
    inst()->setExtMeasTrigger(sig(), T_Soft);

    // ***********************     begin of offset tests, open OGTH of channel+1
    // short internal force & sense
    // short channels sense  lines over CAL_BUS

    inst()->setChannelToCalBus(slot(), channelDiff, Off, On, Off, Off, true);    // close high&low sense to calbus
    inst()->setChannelToCalBus(slot(), channelDiff+1, Off, On, Off, Off, false); // close high&low sense to calbus
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

    inst()->setOGateLow(sig(), On);
    inst()->setOGateHigh(sig(), On);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),5);

    // ***********************      test all offset of the ranges

    for ( int input = 0; input < 4 ; input++ ) {    // loop over all tests

      inst()->setVForce(sig(channelDiff),   setupPar[input].vRange1, setupPar[input].voltage1);
      inst()->setVForce(sig(channelDiff+1), setupPar[input].vRange2, setupPar[input].voltage2);
   // setPowerAmpVolt(channelDiff+1);   // set supply to 72V because of force wrong sensing
      inst()->setDiffVMRange(sig(), setupPar[input].diffRange);

      inst()->setSampleFrequency(sig(), setupPar[input].sampleFreq);
      inst()->setMultiple(sig(), setupPar[input].sampleCount);
      waitTime = setupPar[input].waitTime;

      //  lowLim = voltage - (diffRange*maxErrorFS+maxErrorOff);
      //  highLim = voltage + (diffRange*maxErrorFS+maxErrorOff);
      absError = setupPar[input].absError;    // later with production limits
      lowLim =  setupPar[input].expectValue - absError;
      highLim = setupPar[input].expectValue + absError;

      for ( int i = 0; i < testNr ; i++ ) {
        ML_BEGIN
          ostringstream measTypeSS;
          measTypeSS << "V  " << setupPar[input].resultName;
          measVoltage = VIonMeasureAndOff(measTypeSS.str().c_str(),breakLevel, sig(), waitTime, 0);
 //       measVoltage = normToUnit ( setupPar[input].unit, measVoltage);

        ML_END(displayDcDataAbslimit( channelDiff, setupPar[input].resultName, setupPar[input].unit,
                measVoltage, lowLim, highLim, setupPar[input].testId));
      }  // for i
    } // for input  - offset ranges

    //  ***********************     end of offset tests, open OGTH of channel+1
    //  open  channel+ sense short lines
    inst()->setChannelToCalBus(slot(), channelDiff, Off, Off, Off, Off, true);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
    inst()->setIClamp(sig(), iRange, pClamp, nClamp);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),10);

    //  ***********************      test function of the ranges

    for ( int input = 4; input < 8 ; input++ ) {    // loop over all tests

      inst()->setVForce(sig(channelDiff),    setupPar[input].vRange1, setupPar[input].voltage1);
      inst()->setVForce(sig(channelDiff+1),  setupPar[input].vRange2, setupPar[input].voltage2);
      inst()->setDiffVMRange(sig(), setupPar[input].diffRange);

      inst()->setSampleFrequency(sig(), setupPar[input].sampleFreq);
      inst()->setMultiple(sig(), setupPar[input].sampleCount);
      waitTime = setupPar[input].waitTime;
      //  lowLim = voltage - (diffRange*maxErrorFS+maxErrorOff);
      //  highLim = voltage + (diffRange*maxErrorFS+maxErrorOff);

            // force Error = 0.03% + 0.1%FSR of each source
      forceError = (0.0003*setupPar[input].voltage1)+(2*0.001*setupPar[input].vRange1) +
               (0.0003*setupPar[input].voltage2)+(2*0.001*setupPar[input].vRange2);
      absError = setupPar[input].absError + forceError;          // later with production limits
      lowLim = setupPar[input].expectValue - absError;
      highLim = setupPar[input].expectValue + absError;

      for ( int i = 0; i < testNr ; i++ ) {
        ML_BEGIN
          ostringstream measTypeSS;
          measTypeSS << "V  " << setupPar[input].resultName;
          measVoltage = VIonMeasureAndOff(measTypeSS.str().c_str(),breakLevel, sig(), waitTime, 0);
 //       measVoltage = normToUnit ( setupPar[input].unit, measVoltage);

        ML_END(displayDcDataAbslimit( channelDiff, setupPar[input].resultName, setupPar[input].unit,
                measVoltage, lowLim, highLim, setupPar[input].testId));
      }  // for i
    } // for input  - offset ranges

    inst()->unlinkFS(sig());      // short internal force & sense
    inst()->setVIGates(sig(), Off, Off);
    inst()->setOGateHigh(sig(), Off);
    inst()->setOGateLow(sig(), Off);
    prev_ch = ch;
  }
SERIAL_CHANNEL_LOOP_END
  prev_ch = 16;

  return result();
}

void Vis16TestDiffAmpCMRR::initTestName()
{
  setTestName("Test DiffVM CMRR");
}

void Vis16TestDiffAmpCMRR::registerTask()
{
   //Register("Test DiffVM CMRR", keTSKTYPE_DIAGNOSTICS, "111", "002", 
   //         "DiffAmp CMRR Test between 2 Channels");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestDiffAmpCMRR::test()
{
  double iRange = 300e-9;     // meassource
  double pClamp = 100e-9;
  double nClamp = -100e-9;
  double measFilter = 21000;    // -1.0,   0.0,  5000,  21000
  signed int channelDiff = 0;
  signed int channelCMRR = 0;
  double lowLim, highLim;
  int ch = 0;
  int prev_ch = 16;

  signed int testNr = 1;    // number of  measurements per voltage  temp
  double measVoltage = 0.0;

//double  maxErrorFS = (0.5  *2/100);  //  = x   *2/100    x=  max FSR error in % for limit calculation
//double  maxErrorOff = 0.015;  //  max Offset error for limit calculation
  double absError = 0;
  double waitTime = 0;
  std::string testName = "DiffVM CMRR";

  struct setup_t {
    int testId; const char* resultName;
    double    voltageCMRR;
    double    vRangeCMRR;
    double    diffRange;
    double    waitTime;  // waittime before measurement in s
    double    expectValue;
    STI_UNITS unit;
    double    absError;     //+-offset error regarding expected value
    double    absErrorInt;  //f-offset error regarding expected value production limit
  };

  const setup_t setupPar[] = {                  // offset 10lsb, 5lsb
  //         resultname                  voltCMRR, vRangeCMRR,   diffR,   wait, expect,  unit,    error,  errorInt,
    {  1000, "CMRR @-60V  VdiffR=   2V",    -60.0,       60.0, 2000e-3,  10e-3,    0.0,  U_mV,  23.0e-3,  80e-3 },
    {  2000, "CMRR @-20V  VdiffR=   2V",    -20.0,       60.0, 2000e-3,  10e-3,    0.0,  U_mV,   7.7e-3,  80e-3 },
    {  3000, "CMRR @ -6V  VdiffR=   2V",     -6.0,       60.0, 2000e-3,  10e-3,    0.0,  U_mV,   2.3e-3,  80e-3 },
    {  4000, "CMRR @  0V  VdiffR=   2V",      0.0,       60.0, 2000e-3,  10e-3,    0.0,  U_mV, 0.732e-3,  80e-3 },
    {  5000, "CMRR @  6V  VdiffR=   2V",      6.0,       60.0, 2000e-3,  10e-3,    0.0,  U_mV,   2.3e-3,  80e-3 },
    {  6000, "CMRR @ 20V  VdiffR=   2V",     20.0,       60.0, 2000e-3,  10e-3,    0.0,  U_mV,   7.7e-3,  80e-3 },
    {  7000, "CMRR @ 60V  VdiffR=   2V",     60.0,       60.0, 2000e-3,  10e-3,    0.0,  U_mV,  23.0e-3,  80e-3 },

    {  8000, "CMRR @-60V  VdiffR=200mV",    -60.0,       60.0,  200e-3,  10e-3,    0.0,  U_mV,  23.0e-3,  80e-3 },
    {  9000, "CMRR @-20V  VdiffR=200mV",    -20.0,       60.0,  200e-3,  10e-3,    0.0,  U_mV,   7.7e-3,  80e-3 },
    { 10000, "CMRR @ -6V  VdiffR=200mV",     -6.0,       60.0,  200e-3,  10e-3,    0.0,  U_mV,   2.3e-3,  80e-3 },
    { 11000, "CMRR @  0V  VdiffR=200mV",      0.0,       60.0,  200e-3,  10e-3,    0.0,  U_mV, 0.366e-3,  80e-3 },
    { 12000, "CMRR @  6V  VdiffR=200mV",      6.0,       60.0,  200e-3,  10e-3,    0.0,  U_mV,   2.3e-3,  80e-3 },
    { 13000, "CMRR @ 20V  VdiffR=200mV",     20.0,       60.0,  200e-3,  10e-3,    0.0,  U_mV,   7.7e-3,  80e-3 },
    { 14000, "CMRR @ 60V  VdiffR=200mV",     60.0,       60.0,  200e-3,  10e-3,    0.0,  U_mV,  23.0e-3,  80e-3 },

    { 15000, "CMRR @-60V  VdiffR= 20mV",    -60.0,       60.0,   20e-3,  10e-3,    0.0,  U_mV,  23.0e-3,  80e-3 },
    { 16000, "CMRR @-20V  VdiffR= 20mV",    -20.0,       60.0,   20e-3,  10e-3,    0.0,  U_mV,   7.7e-3,  80e-3 },
    { 17000, "CMRR @ -6V  VdiffR= 20mV",     -6.0,       60.0,   20e-3,  10e-3,    0.0,  U_mV,   2.3e-3,  80e-3 },
    { 18000, "CMRR @  0V  VdiffR= 20mV",      0.0,       60.0,   20e-3,  10e-3,    0.0,  U_mV, 0.366e-3,  80e-3 },
    { 19000, "CMRR @  6V  VdiffR= 20mV",      6.0,       60.0,   20e-3,  10e-3,    0.0,  U_mV,   2.3e-3,  80e-3 },
    { 20000, "CMRR @ 20V  VdiffR= 20mV",     20.0,       60.0,   20e-3,  10e-3,    0.0,  U_mV,   7.7e-3,  80e-3 },
    { 21000, "CMRR @ 60V  VdiffR= 20mV",     60.0,       60.0,   20e-3,  10e-3,    0.0,  U_mV,  23.0e-3,  80e-3 },
  };
   
  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  // for(int ch=0;ch < 8;ch++) {
  // setChannel(ch+24);
    //msg() << "CH=" << *ch << "  ch % 1=" << (*ch)%1 << endl;
    //lot(msg());
SERIAL_CHANNEL_LOOP_BEGIN
  if(prev_ch != ch) // Iterate through each selected iPin
  {
    setChannel(ch);
    if ( ((ch) % 2) != 0 ) continue;
    setChannel(((ch)/2)+24);
   
    // select single channel for measurement
    channelDiff = ((channel()-24)*2);
    channelCMRR = (channelDiff +2) & 0xF;

    // setup DiffAmp sources to 0V / 100nA Clamp
    inst()->setSlewRate(sig(), Fast);
    inst()->setSettlingTime(sig(), Fast);
    inst()->linkFS(sig());      // short internal force & sense

    inst()->setIClamp(sig(), iRange, pClamp, nClamp);
    inst()->setVForce(sig(), 60.0, 0.0);
    inst()->setOGateLow(sig(), On);
    inst()->setOGateHigh(sig(), On);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),5);
    inst()->setVIGates(sig(), On, On);

    // setup Measurement
    inst()->setSampleFrequency(sig(), 100e3);
    inst()->setMultiple(sig(), 100);
    inst()->setMeasFilter(sig(), measFilter);
    inst()->setDelay(sig(), 0.0);
    inst()->setExtMeasTrigger(sig(), T_Soft);
    inst()->setMeasMode(sig(channelDiff), DiffVM);
    inst()->setMeasMode(sig(channelDiff+1), Voltage);

    // setup CMRR sources to 0V / 3mA Clamp
    inst()->setSlewRate(sig(channelCMRR), Fast);
    inst()->setSettlingTime(sig(channelCMRR), Fast);
    inst()->linkFS(sig(channelCMRR));      // short internal force & sense

    inst()->setIClamp(sig(channelCMRR), 3e-3, 3e-3, -3e-3);
    inst()->setVForce(sig(channelCMRR), 60.0, 0.0);
    inst()->setOGateLow(sig(channelCMRR), On);
    inst()->setOGateHigh(sig(channelCMRR), On);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),5);
    inst()->setVIGates(sig(channelCMRR), On, On);

            // close HiSense, HiGuard outputs to Cal_bus interconnection
    inst()->setChannelToCalBus(slot(), channelDiff,   Off, On, On, Off, true);
    inst()->setChannelToCalBus(slot(), channelDiff+1, Off, On, On, Off, false);
    inst()->setChannelToCalBus(slot(), channelCMRR, Off, On, On, Off, false);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

    for ( int input = 0; input < 21 ; input++ ) {    // loop over all tests

      inst()->setVForce(sig(channelCMRR), setupPar[input].vRangeCMRR, setupPar[input].voltageCMRR);
      inst()->setDiffVMRange(sig(), setupPar[input].diffRange);

      waitTime = setupPar[input].waitTime;
      absError = setupPar[input].absError;    // later with production limits
      lowLim = setupPar[input].expectValue - absError;
      highLim = setupPar[input].expectValue + absError;

      for ( int i = 0; i < testNr ; i++ ) {
        ML_BEGIN
          measVoltage = triggerAndMeasure(sig(), waitTime , 0);
        ML_END(displayDcDataAbslimit( channelDiff, setupPar[input].resultName,  setupPar[input].unit, 
                                       measVoltage, lowLim, highLim, setupPar[input].testId));

// only for test, read second channel
#if 0
        inst()->getMeasuredValue( sig(channelDiff+1),0,measVoltage);
        lowLim = -61;
        highLim = 60;
        char* showUnit = "V";
        displayDcDataAbslimit( channelDiff, setupPar[input].resultName,
                             showUnit, measVoltage, lowLim, highLim);
#endif
      }  // for i
    } // for input  - offset ranges

    gateOffVMode(sig(channelCMRR));

    inst()->setVForce(sig(channelCMRR), 2.0, 0);
    inst()->unlinkFS(sig(channelCMRR));      // short internal force & sense
    inst()->setVIGates(sig(channelCMRR), Off, Off);
    inst()->setOGateHigh(sig(channelCMRR), Off);
    inst()->setOGateLow(sig(channelCMRR), Off);

    inst()->setVIGates(sig(), Off, Off);
    inst()->setVForce(sig(), 2.0, 0);
    inst()->unlinkFS(sig());      // short internal force & sense
    inst()->setOGateHigh(sig(), Off);
    inst()->setOGateLow(sig(), Off);

    // open all cal relays
    inst()->setChannelToCalBus(slot(), channelDiff,   Off, Off, Off, Off, true);
    inst()->setChannelToCalBus(slot(), channelDiff+1,   Off, Off, Off, Off, true);
    inst()->setChannelToCalBus(slot(), channelCMRR,   Off, Off, Off, Off, true);
    PhxUtils::DmdBus_waitMilliSecDly(slot(),5);
    prev_ch = ch;
  }
SERIAL_CHANNEL_LOOP_END
  prev_ch = 16;

  return result();
}

void Vis16TestADCInputFilter::initTestName()
{
  setTestName("Test ADC Input Filter");
}

void Vis16TestADCInputFilter::registerTask()
{
   //Register("Test ADC Input Filter", keTSKTYPE_DIAGNOSTICS, "120", "002", 
   //         "Force sinewave and measure RMS");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestADCInputFilter::test()
{
  VISWaveform* w1 = inst()->createSineWave("W1", MODULATION_VOLTAGE);

  signed int shortForceSense = 1;
  double     iRange = 0.030;
  double     pClamp = 0.025;
  double     nClamp = -0.025;
  signed int sampleCount = 0;
  double     maxError;
  double     waitMeasureReady = 0;
  double     generatorTime = 0;

  signed int testNr = 1;    // number of  measurements per voltage
  double     measVoltage = 0.0;
  double     vRange = 2.0;
  double     dcVoltage = 0;
  double     acVoltage = 0;
  double     acFrequency = 0;
  double     acPhase = 0;
  char       breakMsg[255];
  char* breakMsg1 = (char *) "Test ADC InputFilter";
  std::string testName = "ADC Inp.Filter";
  int        ch = 0;
  int        prev_ch = 16;

  // definiton for samplewaves
  vector<double> samples;

  struct setup_t {
    int testId; const char* resultgrpName;
    double         vRange;
    double         dcVoltage;
    double         acVoltage;  // pk/pk voltage from sinus
    double         acFrequency;
    double         acPhase;
    CSCVIS16Timing slewRate;
    CSCVIS16Timing settlingTime;
    double         measPeriods;
    double         measFrq;
      // first reference Measurement with open ADC filter
    const char*    resultName1;
    double         measFilter1;
    double         expectValue1;
    STI_UNITS      unit1;
    double         error1;     // error regarding expected Value
    double         errorInt1;  // production limit error regarding expected Value

      // 2. Measurement with ADC filter 21kHz RMS
    const char*    resultName2;
    double         measFilter2;
    double         expectValue2;
    STI_UNITS      unit2;
    double         error2;     // error regarding expected Value      int    acOn;
    double         errorInt2;  // production limit error regarding expected Value
    double         expectValue2rel; // relative values compare to first measurement
    const char*    unit2rel;
    double         error2rel;     // error regarding expected Value
    double         errorInt2rel;  // production limit error regarding expected Value

      // 3. Measurement with ADC filter 21kHz RMS
    const char*    resultName3;
    double         measFilter3;
    double         expectValue3;
    STI_UNITS      unit3;
    double         error3;     // error regarding expected Value
    double         errorInt3;  // production limit error regarding expected Value
    double         expectValue3rel; // relative values compare to first measurement
    const char*    unit3rel;
    double         error3rel;     // error regarding expected Value
    double         errorInt3rel;  // production limit error regarding expected Value
  };

  //  grpname    VR,    dcV ,   acV,     ACfrq, phase, sl, st,     mPeriod,   mFrq,
  //    resultname,       mFilter, expect, unit, error,errorInt, expcectrel, unit, error,errorint

  const setup_t setupPar[] = {
    { 1000, "", 2.0,  0.0,   2.0,   5000.0, 0, Fast, Fast,       24.0,  100e3,
      "VR=2V  5kHz 2Vp     no Fltr  ",  0.0, 653e-3,      U_mV,  8.0,  1.0,
      "VR=2V  5kHz 2Vp  21kHz Fltr  ", 21e3, 653e-3*0.97, U_mV,  8.0,  1.0,    0.97, " ",  5.0,  2.0,
      "VR=2V  5kHz 2Vp   5kHz Fltr  ",  5e3, 653e-3*0.7,  U_mV,  8.0,  1.0,     0.7, " ",  5.0,  2.0, },

    { 2000, "", 2.0,  0.0,   2.0,  10000.0, 0, Fast, VeryFast,   24.0,  100e3,
      "VR=2V 10kHz 2Vp     no Fltr  ",  0.0,   425e-3, U_mV,  8.0,  1.0,
      "VR=2V 10kHz 2Vp  21kHz Fltr  ", 21e3,   380e-3, U_mV,  8.0,  1.0,    0.97, " ",  5.0,  2.0,
      "VR=2V 10kHz 2Vp   5kHz Fltr  ",  5e3,   195e-3, U_mV,  8.0,  1.0,     0.7, " ",  5.0,  2.0, },
  };

  bool localRes;

  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  inst()->setIClamp(sig(), iRange, pClamp, nClamp);

  if ( shortForceSense == 1 )
    inst()->linkFS(sig());

  inst()->setVForce(sig(), 2.0 , 0.0);
  inst()->setOGateLow(sig(), On);
  inst()->setOGateHigh(sig(), On);
  inst()->setVIGates(sig(), On, On);

  inst()->setExtMeasTrigger(sig(), T_Soft);
  inst()->setMeasMode(sig(), Voltage);
  inst()->setExtMeasTrigger(sig(), T_Soft);

  for ( int input = 0; input < 2 ; input++ ) {   // loop over all freqency
    vRange  = setupPar[input].vRange;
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
    sampleCount = static_cast<int>((setupPar[input].measPeriods/setupPar[input].acFrequency) / (1/setupPar[input].measFrq));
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
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

    for ( int i = 0; i < testNr ; i++ ) {
      ML_BEGIN
        localRes = true;
        measVoltage = triggerAndMeasure(sig(), 0.0, waitMeasureReady);

        maxError = setupPar[input].error1;      // temp later with internal error
SERIAL_CHANNEL_LOOP_BEGIN
        if(prev_ch != ch) // Iterate through each selected iPin
        {
          setChannel(ch);
          double timeoutS(0.01);
          bool measureCompleted(false);
          inst()->getSampledValues(sig(ch), 0, 0, sampleCount, timeoutS, samples, measureCompleted);
          DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
          double mean, std, var, rms;
          sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
          delete sampleWave;
          measVoltage = rms;
          localRes &= displayDcData( ch, setupPar[input].resultName1, setupPar[input].unit1,
                        setupPar[input].expectValue1, measVoltage,
                        0,maxError, 0, 0, 0, setupPar[input].testId);
          prev_ch = ch;
        }
SERIAL_CHANNEL_LOOP_END
      prev_ch = 16;
      ML_END(localRes);
//          if (channel() != allChannels()) {
//     // measure RMS value over sampleram and dsp function
//       // read sampled Wave in memory and get needed Measurement value
//             inst()->getSampledValues(sig(), 0, 0, sampleCount, samples);
//             DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
//             double mean, std, var, rms;
//             sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
// //    double minVal,maxVal;
// //    int  minLoc,maxLoc;
// //    sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
//             delete sampleWave;
// 
//             measVoltage = rms;
//             displayDcData(channel(), testName, testNameflag, setupPar[input].resultName1, setupPar[input].unit1, 2,
//                           setupPar[input].expectValue1, measVoltage,
//                           0,maxError, 0, 0, 0, hdrFlag, 0);
//          }
//          else {
//             for ( int ch = 0; ch < 16 ; ch++ )   {
//     // measure RMS value over sampleram and dsp function
//       // read sampled Wave in memory and get needed Measurement value
//                inst()->getSampledValues(sig(ch), 0, 0, sampleCount, samples);
//                DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
//                double mean, std, var, rms;
//                sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
//   //    double minVal,maxVal;
//   //    int  minLoc,maxLoc;
//   //    sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
//                delete sampleWave;
//                measVoltage = rms;
//                displayDcData( ch, testName, testNameflag, setupPar[input].resultName1, setupPar[input].unit1, 2,
//                               setupPar[input].expectValue1, measVoltage,
//                               0,maxError, 0, 0, 0, hdrFlag, 0);
//             }  // read each channel
//          }

  // -------------------------------------------     2.nd  measurement

      strcpy(breakMsg,breakMsg1);
      strcat(breakMsg,setupPar[input].resultName2);

      inst()->setMeasFilter(sig(), setupPar[input].measFilter2);
      inst()->setExtMeasTrigger(sig(), T_Soft);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);
      ML_BEGIN
        localRes = true;
        measVoltage = triggerAndMeasure(sig(), 0.0, waitMeasureReady);

        maxError = setupPar[input].error2;      // temp later with internal error
SERIAL_CHANNEL_LOOP_BEGIN
        if(prev_ch != ch) // Iterate through each selected iPin
        {
          setChannel(ch);
          double timeoutS(0.01);
          bool measureCompleted(false);
          inst()->getSampledValues(sig(ch), 0, 0, sampleCount, timeoutS, samples, measureCompleted);
          DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
          double mean, std, var, rms;
          sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
  //    double minVal,maxVal;
  //    int  minLoc,maxLoc;
  //    sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
          delete sampleWave;
          measVoltage = rms;
          localRes &= displayDcData(ch, setupPar[input].resultName2, setupPar[input].unit2,
                           setupPar[input].expectValue2, measVoltage,
                           0,maxError, 0, 0, 0, setupPar[input].testId + 300);
          prev_ch = ch;
        }
SERIAL_CHANNEL_LOOP_END
      prev_ch = 16;
      ML_END(localRes);
//          if (channel() != allChannels()) {
//     // measure RMS value over sampleram and dsp function
//       // read sampled Wave in memory and get needed Measurement value
//             inst()->getSampledValues(sig(), 0, 0, sampleCount, samples);
//             DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
//             double mean, std, var, rms;
//             sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
// //    double minVal,maxVal;
// //    int  minLoc,maxLoc;
// //    sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
//             delete sampleWave;
// 
//             measVoltage = rms;
// 
//             displayDcData(channel(), testName, testNameflag, setupPar[input].resultName2, setupPar[input].unit2, 2,
//                           setupPar[input].expectValue2, measVoltage,
//                           0,maxError, 0, 0, 0, hdrFlag, 0);
//          }
//          else {
//             for ( int ch = 0; ch < 16 ; ch++ )   {
//     // measure RMS value over sampleram and dsp function
//       // read sampled Wave in memory and get needed Measurement value
//                inst()->getSampledValues(sig(ch), 0, 0, sampleCount, samples);
//                DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
//                double mean, std, var, rms;
//                sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
//   //    double minVal,maxVal;
//   //    int  minLoc,maxLoc;
//   //    sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
//                delete sampleWave;
//                measVoltage = rms;
// 
//                displayDcData( ch, testName, testNameflag, setupPar[input].resultName2, setupPar[input].unit2, 2,
//                               setupPar[input].expectValue2, measVoltage,
//                               0,maxError, 0, 0, 0, hdrFlag, 0);
//             }  // read each channel
//          }

  // -------------------------------------------     3 . measurement

      inst()->setMeasFilter(sig(), setupPar[input].measFilter3);
      inst()->setExtMeasTrigger(sig(), T_Soft);
      PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

      ML_BEGIN
        localRes = true;
        measVoltage = triggerAndMeasure(sig(), 0.0, waitMeasureReady);

        maxError = setupPar[input].error3;      // temp later with internal error
SERIAL_CHANNEL_LOOP_BEGIN
        if(prev_ch != ch) // Iterate through each selected iPin
        {
          setChannel(ch);
          double timeoutS(0.01);
          bool measureCompleted(false);
          inst()->getSampledValues(sig(ch), 0, 0, sampleCount, timeoutS, samples, measureCompleted);
          DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
          double mean, std, var, rms;
          sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
          delete sampleWave;
          measVoltage = rms;
          localRes &= displayDcData(ch, setupPar[input].resultName3, setupPar[input].unit3,
                           setupPar[input].expectValue3, measVoltage,
                           0,maxError, 0, 0, 0, setupPar[input].testId + 600);
          prev_ch = ch;
        }
SERIAL_CHANNEL_LOOP_END
      prev_ch = 16;
      ML_END(localRes);
//          if (channel() != allChannels()) {
//     // measure RMS value over sampleram and dsp function
//       // read sampled Wave in memory and get needed Measurement value
//             inst()->getSampledValues(sig(), 0, 0, sampleCount, samples);
//             DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
//             double mean, std, var, rms;
//             sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
// //    double minVal,maxVal;
// //    int  minLoc,maxLoc;
// //    sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
//             delete sampleWave;
// 
//             measVoltage = rms;
//             displayDcData(channel(), testName, testNameflag, setupPar[input].resultName3, setupPar[input].unit3, 2,
//                           setupPar[input].expectValue3, measVoltage,
//                           0,maxError, 0, 0, 0, hdrFlag, 0);
//          }
//          else {
//             for ( int ch = 0; ch < 16 ; ch++ )   {
//     // measure RMS value over sampleram and dsp function
//       // read sampled Wave in memory and get needed Measurement value
//                inst()->getSampledValues(sig(ch), 0, 0, sampleCount, samples);
//                DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
//                double mean, std, var, rms;
//                sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
//   //    double minVal,maxVal;
//   //    int  minLoc,maxLoc;
//   //    sampleWave->minMaxMeas(DspWaveform::wfcValue, &minVal, &maxVal, &minLoc, &maxLoc);
//                delete sampleWave;
//                measVoltage = rms;
// 
//                displayDcData( ch, testName, testNameflag, setupPar[input].resultName3, setupPar[input].unit3, 2,
//                               setupPar[input].expectValue3, measVoltage,
//                               0,maxError, 0, 0, 0, hdrFlag, 0);
//             }  // read each channel
//          }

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

  inst()->removeWaveform("W1");
  return result();
}

void Vis16TestSineWaveGenerator::initTestName()
{
  setTestName("Test Sine Generator");
}

void Vis16TestSineWaveGenerator::registerTask()
{
   //Register("Test Sine Generator", keTSKTYPE_DIAGNOSTICS, "121", "002", 
   //         "Force Sinewave Voltage and measure");

   //DeclareTargetType(csc::keInstrumentType_VIS16);
}

bool Vis16TestSineWaveGenerator::test()
{
  VISWaveform* w1 = inst()->createSineWave("W1", MODULATION_VOLTAGE);

  signed int shortForceSense = 1;
  double     iRange = 0.030;
  double     pClamp = 0.025;
  double     nClamp = -0.025;
  signed int sampleCount;
  double     maxError;
  double     waitMeasureReady = 0;
  double     generatorTime = 0;

  signed int testNr = 1;    // number of  measurements per voltage
  double     measVoltage = 0.0;
  double     vRange = 2.0;
  double     dcVoltage = 0;
  double     acVoltage = 0;
  double     acFrequency = 0;
  double     acPhase = 0;
  vector<double> samples ;
  char       breakMsg[255];
  char*      breakMsg1 = (char *) "Test Sinus ";
  std::string testName = "Sinewave";
  int        ch = 0;
  int        prev_ch = 16;

  struct  setup_t {
    int testId; const char* resultgrpName;
    const char*    resultName;
    double         vRange;
    int            dcOn;
    double         dcVoltage;
    int            acOn;
    double         acVoltage;  // pk/pk voltage from sinus
    double         acFrequency;
    double         acPhase;
    CSCVIS16Timing slewRate;
    CSCVIS16Timing settlingTime;
    double         measPeriods;
    double         measFrq;
    double         measFilter;

    int            measMode;  // 0=mean, 1=rms
    double         expectValue;
    STI_UNITS      unit;
    double         error;     // error regarding fsrRange
    double         errorInt;  //fsr error regarding  production limits
    const char*    breaktxt;
  };

  //  resultname    VR,  dcon,dcV acon, acV, ACfrq, phase, sl, st,     mPeriod, mFrq, mFilter, mm, expect, unit, error,errorInt,message

  const setup_t setupPar[] = {
    {  1000, "","VR=2V 100Hz 1.0Vp 0 Grad      ", 2.0,  1, 0.0, 1, 1.0,   100.0,   0, Fast, Fast,      0.5,  50e3, 0.0,  0,  636e-3, U_mV,  5.0,  1.0, ""  },
//{"","VR=2V 100Hz 1.0Vp 90 Grad    ", 2.0,  1, 0.0, 1, 1.0, 100.0, 90, Fast, Fast, 0.5,  50e3, 0.0,  0, 0.0,   U_mV,  5.0,  1.0,""  },
    {  2000, "","VR=2V 100Hz 1.0Vp 180 Grad    ", 2.0,  1, 0.0, 1, 1.0,   100.0, 180, Fast, Fast,      0.5,  50e3, 0.0,  0, -636e-3, U_mV,  5.0,  1.0, ""  },

    {  3000, "","VR=2V 100Hz 0.2Vp             ", 2.0,  1, 0.0, 1, 0.2,   100.0,   0, Fast, Fast,      3.0,  10e3, 0.0,  1,  141e-3, U_mV,  5.0,  1.0, ""  },
    {  4000, "","VR=2V 100Hz 0.5Vp             ", 2.0,  1, 0.0, 1, 0.5,   100.0,   0, Fast, Fast,      3.0,  10e3, 0.0,  1,  353e-3, U_mV,  5.0,  1.0, ""  },
    {  5000, "","VR=2V 100Hz 1.0Vp             ", 2.0,  1, 0.0, 1, 1.0,   100.0,   0, Fast, Fast,      3.0,  10e3, 0.0,  1,  706e-3, U_mV,  5.0,  1.0, ""  },
    {  6000, "","VR=2V 100Hz 2.0Vp             ", 2.0,  1, 0.0, 1, 2.0,   100.0,   0, Fast, Fast,      3.0,  10e3, 0.0,  1, 1400e-3, U_mV,  5.0,  1.0, ""  },

    {  7000, "","VR=2V 100Hz 0.5Vp             ", 2.0,  1, 0.0, 1, 0.5,   100.0,   0, Fast, Fast,      3.0,  50e3, 0.0,  1,  353e-3, U_mV,  5.0,  1.0, ""  },
    {  8000, "","VR=2V 500Hz 0.5Vp             ", 2.0,  1, 0.0, 1, 0.5,   500.0,   0, Fast, Fast,      3.0,  50e3, 0.0,  1,  347e-3, U_mV,  5.0,  1.0, ""  },
    {  9000, "","VR=2V  1kHz 0.5Vp             ", 2.0,  1, 0.0, 1, 0.5,  1000.0,   0, Fast, Fast,      3.0, 100e3, 0.0,  1,  331e-3, U_mV, 10.0,  1.0, ""  },
    { 10000, "","VR=2V  2kHz 0.5Vp             ", 2.0,  1, 0.0, 1, 0.5,  2000.0,   0, Fast, VeryFast,  5.0, 250e3, 0.0,  1,  302e-3, U_mV, 10.0,  1.0, ""  },
    { 11000, "","VR=2V  5kHz 0.5Vp             ", 2.0,  1, 0.0, 1, 0.5,  5000.0,   0, Fast, VeryFast,  5.0, 250e3, 0.0,  1,  191e-3, U_mV, 15.0,  1.0, ""  },
    { 12000, "","VR=2V 10kHz 0.5Vp             ", 2.0,  1, 0.0, 1, 0.5, 10000.0,   0, Fast, VeryFast, 10.0, 250e3, 0.0,  1,  116e-3, U_mV, 21.0,  1.0, ""  },

    { 13000, "","VR=2V 100Hz 0.2Vp             ", 2.0,  1, 0.0, 1, 0.2,   100.0,   0, Fast, Fast,      3.0,  10e3, 0.0,  1,  141e-3, U_mV,  5.0,  1.0, ""  },
    { 14000, "","VR=2V  1kHz 0.2Vp             ", 2.0,  1, 0.0, 1, 0.2,  5000.0,   0, Fast, VeryFast,  3.0, 100e3, 0.0,  1,   78e-3, U_mV, 15.0,  1.0, ""  },
    { 15000, "","VR=2V 10kHz 0.2Vp             ", 2.0,  1, 0.0, 1, 0.2, 10000.0,   0, Fast, VeryFast, 10.0, 250e3, 0.0,  1,   45e-3, U_mV, 17.0,  1.0, ""  },
    { 16000, "","VR=2V 20kHz 0.2Vp             ", 2.0,  1, 0.0, 1, 0.2, 20000.0,   0, Fast, VeryFast, 20.0, 250e3, 0.0,  1, 23.6e-3, U_mV, 19.0,  1.0, ""  },
    { 17000, "","VR=2V 30kHz 0.2Vp             ", 2.0,  1, 0.0, 1, 0.2, 30000.0,   0, Fast, VeryFast, 30.0, 250e3, 0.0,  1, 15.3e-3, U_mV, 28.0,  1.0, ""  },

    { 18000, "","VR=6V 100Hz 0.6Vp             ", 6.0,  1, 0.0, 1, 0.6,   100.0,   0, Fast, Fast,      3.0,  10e3, 0.0,  1,  425e-3, U_mV,  5.0,  1.0, ""  },
    { 19000, "","VR=6V  1kHz 0.6Vp             ", 6.0,  1, 0.0, 1, 0.6,  1000.0,   0, Fast, Fast,      3.0, 100e3, 0.0,  1,  385e-3, U_mV, 10.0,  1.0, ""  },
    { 20000, "","VR=6V  5kHz 0.6Vp             ", 6.0,  1, 0.0, 1, 0.6,  5000.0,   0, Fast, Fast,      5.0, 250e3, 0.0,  1,  170e-3, U_mV, 10.0,  1.0, ""  },
    { 21000, "","VR=6V 10kHz 0.6Vp             ", 6.0,  1, 0.0, 1, 0.6, 10000.0,   0, Fast, Fast,     10.0, 250e3, 0.0,  1,   90e-3, U_mV, 15.0,  1.0, ""  },

    { 22000, "","VR=20V 100Hz 2Vp             ", 20.0,  1, 0.0, 1, 2.0,   100.0,   0, Fast, Fast,      3.0,  10e3, 0.0,  1, 1400e-3, U_mV,  5.0,  1.0, ""  },
    { 23000, "","VR=20V  1kHz 2Vp             ", 20.0,  1, 0.0, 1, 2.0,  1000.0,   0, Fast, Fast,      3.0, 100e3, 0.0,  1, 1050e-3, U_mV, 10.0,  1.0, ""  },
    { 24000, "","VR=20V  5kHz 2Vp             ", 20.0,  1, 0.0, 1, 2.0,  5000.0,   0, Fast, Fast,      5.0, 250e3, 0.0,  1,  320e-3, U_mV, 10.0,  1.0, ""  },
    { 25000, "","VR=20V 10kHz 2Vp             ", 20.0,  1, 0.0, 1, 2.0, 10000.0,   0, Fast, Fast,     10.0, 250e3, 0.0,  1,  160e-3, U_mV, 15.0,  1.0, ""  },

    { 26000, "","VR=60V 100Hz 6Vp             ", 60.0,  1, 0.0, 1, 6.0,   100.0,   0, Fast, Fast,      3.0,  10e3, 0.0,  1, 4090e-3, U_mV,  5.0,  1.0, ""  },
    { 27000, "","VR=60V  1kHz 6Vp             ", 60.0,  1, 0.0, 1, 6.0,  1000.0,   0, Fast, Fast,      3.0, 100e3, 0.0,  1, 1520e-3, U_mV, 10.0,  1.0, ""  },
    { 28000, "","VR=60V  5kHz 6Vp             ", 60.0,  1, 0.0, 1, 6.0,  5000.0,   0, Fast, Fast,      5.0, 250e3, 0.0,  1,  360e-3, U_mV, 10.0,  1.0, ""  },
  };

//          hiF,HiS,Hg,LoF,LoS,LoG
//  inst()->setDMMToCalSBus(slot(), Off, Off, Off, Off, Off, Off);
//  inst()->setDMMToCalSBus(slot(), On,   On,  On,  On,  On,  On);
//  inst()->setDMMToCalSBus(slot(), On, Off, Off, Off, Off, Off);
//  inst()->setDMMToCalSBus(slot(), Off, On, Off, Off, Off, Off);
//  inst()->setDMMToCalSBus(slot(), Off, Off, On, Off, Off, Off);
//  inst()->setDMMToCalSBus(slot(), Off, Off, Off, On, Off, Off);
//  inst()->setDMMToCalSBus(slot(), Off, Off, Off, Off, On, Off);
//  inst()->setDMMToCalSBus(slot(), Off, Off, Off, Off, Off, On);
//  inst()->setDMMToCalSBus(slot(), Off, Off, Off, Off, Off, Off);

  setBreakLevel(); // sets break level to char param "BREAK_LEVEL"
  bool localRes;

  // CWLEE: Set cal data
  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  inst()->setIClamp(sig(), iRange, pClamp, nClamp);

  if ( shortForceSense == 1 )
    inst()->linkFS(sig());

  inst()->setVForce(sig(), 2.0 , 0.0);
  inst()->setOGateLow(sig(), On);
  inst()->setOGateHigh(sig(), On);
  inst()->setVIGates(sig(), On, On);

  inst()->setMeasMode(sig(), Voltage);
  inst()->setExtMeasTrigger(sig(), T_Soft);

  for ( int input = 0; input < 28 ; input++ ) {   // loop over all freqency
    strcpy(breakMsg,breakMsg1);
    strcat(breakMsg,setupPar[input].resultName);

    vRange  = setupPar[input].vRange;
    dcVoltage = setupPar[input].dcVoltage;
    acVoltage = setupPar[input].acVoltage;
    acFrequency = setupPar[input].acFrequency;
    acPhase = setupPar[input].acPhase;

    inst()->setSlewRate(sig(), setupPar[input].slewRate);
    inst()->setSettlingTime(sig(), setupPar[input].settlingTime);

    if ( setupPar[input].dcOn == 1 )
         inst()->setVForce(sig(), vRange, dcVoltage);
    else inst()->setVForce(sig(), vRange, 0);

    inst()->setMeasFilter(sig(), setupPar[input].measFilter);
    inst()->setSampleFrequency(sig(), setupPar[input].measFrq);
    inst()->setDelay(sig(), 0.0);
    // calculate nr of needed samples   2x temp
    sampleCount = static_cast<int>(floor((setupPar[input].measPeriods/setupPar[input].acFrequency) /                   (1/setupPar[input].measFrq))+0.5);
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
    PhxUtils::DmdBus_waitMilliSecDly(slot(),1);

    for ( int i = 0; i < testNr ; i++ ) {
      ML_BEGIN
        localRes = true;
        measVoltage = triggerAndMeasure(sig(), 0.0, waitMeasureReady);

        maxError = setupPar[input].error;      // temp later with internal error
SERIAL_CHANNEL_LOOP_BEGIN
        if(prev_ch != ch) // Iterate through each selected iPin
        {
          setChannel(ch);
          if ( setupPar[input].measMode == 0 ) {   // read mean Value
            double timeoutS(0.01);
            bool measureCompleted(true);
            inst()->getMeasuredValue(sig(ch),0,timeoutS,measVoltage,measureCompleted);
            if(measureCompleted == false) {
                cout << "Vis16TestSineWaveGenerator::test: getMeasuredValue timed out" << endl;
                setResult(false);
            }
            ostringstream measTypeSS;
            measTypeSS << measVoltage << "mV  " << setupPar[input].resultName;
            breakpoint(measTypeSS.str(), 1); // breakpoint enabled if BREAK_LEVEL char param >=1
//          measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
          } else {    // read RMS value
            // measure RMS value over sampleram and dsp function
            // read sampled Wave in memory and get needed Measurement value
            double timeoutS(0.01);
            bool measureCompleted(false);
            inst()->getSampledValues(sig(ch), 0, 0, sampleCount, timeoutS, samples, measureCompleted);
            DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
            double mean, std, var, rms;
            sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
            ostringstream measTypeSS;
            measTypeSS << rms << "mV  " << setupPar[input].resultName;
            breakpoint(measTypeSS.str(), 1);  // breakpoint enabled if BREAK_LEVEL char param >=1
            delete sampleWave;
            measVoltage = rms;
          }
          localRes &= displayDcData( ch, setupPar[input].resultName, setupPar[input].unit,
                              setupPar[input].expectValue, measVoltage,
                              0,maxError, 0, 0, 0, setupPar[input].testId);
          prev_ch = ch;
        }
SERIAL_CHANNEL_LOOP_END
      prev_ch = 16;
      ML_END(localRes);
         
//          if (channel() != allChannels()) {
//             if (setupPar[input].measMode==0) {   // read mean Value
// //       measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
//             }
//             else {    // read RMS value
//     // measure RMS value over sampleram and dsp function
//       // read sampled Wave in memory and get needed Measurement value
//                inst()->getSampledValues(sig(), 0, 0, sampleCount, samples);
//                DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
//                if (breakLevel()==4) {
//                   display(sampleWave);
//                   breakpoint("", 4);  // break on each step
//                }
//                double mean, std, var, rms;
//                sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
//                delete sampleWave;
//                measVoltage = rms;
//             }
// 
//             displayDcData(channel(), testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 2,
//                           setupPar[input].expectValue, measVoltage,
//                           0,maxError, 0, 0, 0, hdrFlag, 0);
//          }
//          else {
//             for ( int ch = 0; ch < 16 ; ch++ )   {
//                if (setupPar[input].measMode==0) {   // read mean Value
//                   inst()->getMeasuredValue( sig(ch),0,measVoltage);
// //         measVoltage = normToUnit ( setupPar[input].unit, measVoltage);
//                }
//                else {    // read RMS value
//     // measure RMS value over sampleram and dsp function
//       // read sampled Wave in memory and get needed Measurement value
//                   inst()->getSampledValues(sig(ch), 0, 0, sampleCount, samples);
//                   DspWaveform *sampleWave = new DspWaveform(DspWaveform::wftRRect, "Wave1",samples,0);
//                   if (breakLevel()==4) {
//                      display(sampleWave);
//                      breakpoint("", 4);  // break on each step
//                   }
//                   double mean, std, var, rms;
//                   sampleWave->meanStdMeas(DspWaveform::wfcValue, &mean, &std, &var, &rms);
//                   delete sampleWave;
//                   measVoltage = rms;
//                }
//                displayDcData( ch, testName, testNameflag, setupPar[input].resultName, setupPar[input].unit, 2,
//                               setupPar[input].expectValue, measVoltage,
//                               0,maxError, 0, 0, 0, hdrFlag, 0);
//             }  // read each channel
//          }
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
         
  return result();
}

void Vis16DumpCalData::registerTask()
{
} 

void Vis16DumpCalData::initTestName()
{
  setTestName("CAL Data Dump");
}

void Vis16DumpCalData::printMyCalValue(char *name, csc::UINT32 *values)
{
  cout << setw(20) << name << "   ";
  cout << hex;
  for ( int i = 0; i < 16; i++ ) {
    cout << setw(8) << values[i];
  }
  cout << endl;
}

void Vis16DumpCalData::getMyCalRegs(csc::UINT32 slot, const csc::UINT32 reg, csc::UINT32 *values)
{
  for ( int i = 0; i < 16; i++ ) {
    inst()->readCalReg(slot, i, reg, values[i]);
  }
}

bool Vis16DumpCalData::test()
{
  csc::UINT32 calValues[16];
  // double  readValue;

  inst()->loadCalValues(slot(), 0x000FFFFF);

  cout << "Name                         1       2       3       4";
  cout << "       5       6       7       8       9      10";
  cout << "      11      12      13      14      15      16" << endl;
  cout << "----------------------------------------------------";
  cout << "------------------------------------------------";
  cout << "------------------------------------------------" << endl;
   
  //  -------    force V offset      ------------------------
  getMyCalRegs(slot(), ForceOffset[CalRange2V], calValues);
  printMyCalValue((char *) "ForceOffset 2V", calValues);
  getMyCalRegs(slot(), ForceOffset[CalRange6V], calValues);
  printMyCalValue((char *) "ForceOffset 6V", calValues);
  getMyCalRegs(slot(), ForceOffset[CalRange20V], calValues);
  printMyCalValue((char *) "ForceOffset 20V", calValues);
  getMyCalRegs(slot(), ForceOffset[CalRange60V], calValues);
  printMyCalValue((char *) "ForceOffset 60V", calValues);

  //  -------    force V gain      ------------------------
  getMyCalRegs(slot(), ForceGain[CalRange2V], calValues);
  printMyCalValue((char *) "ForceGain 2V", calValues);
  getMyCalRegs(slot(), ForceGain[CalRange6V], calValues);
  printMyCalValue((char *) "ForceGain 6V", calValues);
  getMyCalRegs(slot(), ForceGain[CalRange20V], calValues);
  printMyCalValue((char *) "ForceGain 20V", calValues);
  getMyCalRegs(slot(), ForceGain[CalRange60V], calValues);
  printMyCalValue((char *) "ForceGain 60V", calValues);
                      
  //  -------    force ClampP  offset     ------------------------
  getMyCalRegs(slot(), ClampPOffset[CalRange300nA], calValues);      
  printMyCalValue((char *) "ClampPOffset 300nA", calValues);
  getMyCalRegs(slot(), ClampPOffset[CalRange3uA], calValues);        
  printMyCalValue((char *) "ClampPOffset 3uA", calValues);
  getMyCalRegs(slot(), ClampPOffset[CalRange300uA], calValues);
  printMyCalValue((char *) "ClampPOffset 300uA", calValues);
  getMyCalRegs(slot(), ClampPOffset[CalRange3mA], calValues);
  printMyCalValue((char *) "ClampPOffset 3mA", calValues);
  getMyCalRegs(slot(), ClampPOffset[CalRange30mA], calValues);
  printMyCalValue((char *) "ClampPOffset 30mA", calValues);
  getMyCalRegs(slot(), ClampPOffset[CalRange300mA], calValues);
  printMyCalValue((char *) "ClampPOffset 300mA", calValues);

  //  -------    force ClampN  offset     ------------------------
  getMyCalRegs(slot(), ClampNOffset[CalRange300nA], calValues);    
  printMyCalValue((char *) "ClampNOffset 300nA", calValues);
  getMyCalRegs(slot(), ClampNOffset[CalRange3uA], calValues);    
  printMyCalValue((char *) "ClampNOffset 3uA", calValues);
  getMyCalRegs(slot(), ClampNOffset[CalRange300uA], calValues);
  printMyCalValue((char *) "ClampNOffset 300uA", calValues);
  getMyCalRegs(slot(), ClampNOffset[CalRange3mA], calValues);
  printMyCalValue((char *) "ClampNOffset 3mA", calValues);
  getMyCalRegs(slot(), ClampNOffset[CalRange30mA], calValues);
  printMyCalValue((char *) "ClampNOffset 30mA", calValues);
  getMyCalRegs(slot(), ClampNOffset[CalRange300mA], calValues);
  printMyCalValue((char *) "ClampNOffset 300mA", calValues);

  //  -------    force ClampP  gain     ------------------------
  getMyCalRegs(slot(), ClampPGain[CalRange300nA], calValues);      
  printMyCalValue((char *) "ClampPGain 300nA", calValues);
  getMyCalRegs(slot(), ClampPGain[CalRange3uA], calValues);        
  printMyCalValue((char *) "ClampPGain 3uA", calValues);
  getMyCalRegs(slot(), ClampPGain[CalRange300uA], calValues);
  printMyCalValue((char *) "ClampPGain 300uA", calValues);
  getMyCalRegs(slot(), ClampPGain[CalRange3mA], calValues);
  printMyCalValue((char *) "ClampPGain 3mA", calValues);
  getMyCalRegs(slot(), ClampPGain[CalRange30mA], calValues);
  printMyCalValue((char *) "ClampPGain 30mA", calValues);
  getMyCalRegs(slot(), ClampPGain[CalRange300mA], calValues);
  printMyCalValue((char *) "ClampPGain 300mA", calValues);

  //  -------    force ClampP  offset     ------------------------
  getMyCalRegs(slot(), ClampNGain[CalRange300nA], calValues);    
  printMyCalValue((char *) "ClampNGain 300nA", calValues);
  getMyCalRegs(slot(), ClampNGain[CalRange3uA], calValues);      
  printMyCalValue((char *) "ClampNGain 3uA", calValues);
  getMyCalRegs(slot(), ClampNGain[CalRange300uA], calValues);
  printMyCalValue((char *) "ClampNGain 300uA", calValues);
  getMyCalRegs(slot(), ClampNGain[CalRange3mA], calValues);
  printMyCalValue((char *) "ClampNGain 3mA", calValues);
  getMyCalRegs(slot(), ClampNGain[CalRange30mA], calValues);
  printMyCalValue((char *) "ClampNGain 30mA", calValues);
  getMyCalRegs(slot(), ClampNGain[CalRange300mA], calValues);
  printMyCalValue((char *) "ClampNGain 300mA", calValues);
 
  //  -------    meas V   offset     ------------------------
  getMyCalRegs(slot(), UMeasOffset[CalRange2V], calValues);
  printMyCalValue((char *) "UMeasOffset 2V", calValues);
  getMyCalRegs(slot(), UMeasOffset[CalRange6V], calValues);
  printMyCalValue((char *) "UMeasOffset 6V", calValues);
  getMyCalRegs(slot(), UMeasOffset[CalRange20V], calValues);
  printMyCalValue((char *) "UMeasOffset 20V", calValues);
  getMyCalRegs(slot(), UMeasOffset[CalRange60V], calValues);
  printMyCalValue((char *) "UMeasOffset 60V", calValues);

  //  -------    meas V   gain     ------------------------
  getMyCalRegs(slot(), UMeasGain[CalRange2V], calValues);
  printMyCalValue((char *) "UMeasGain 2V", calValues);
  getMyCalRegs(slot(), UMeasGain[CalRange6V], calValues);
  printMyCalValue((char *) "UMeasGain 6V", calValues);
  getMyCalRegs(slot(), UMeasGain[CalRange20V], calValues);
  printMyCalValue((char *) "UMeasGain 20V", calValues);
  getMyCalRegs(slot(), UMeasGain[CalRange60V], calValues);
  printMyCalValue((char *) "UMeasGain 60V", calValues);

  //  -------    meas I  offset     ------------------------
  getMyCalRegs(slot(), IMeasOffset[CalRange300uA], calValues);
  printMyCalValue((char *) "IMeasOffset 300uA", calValues);
  getMyCalRegs(slot(), IMeasOffset[CalRange3uA], calValues);
  printMyCalValue((char *) "IMeasOffset 3nA", calValues);
  getMyCalRegs(slot(), IMeasOffset[CalRange300nA], calValues);
  printMyCalValue((char *) "IMeasOffset 300nA", calValues);
  getMyCalRegs(slot(), IMeasOffset[CalRange30mA], calValues);
  printMyCalValue((char *) "IMeasOffset 30mA", calValues);
  getMyCalRegs(slot(), IMeasOffset[CalRange300mA], calValues);
  printMyCalValue((char *) "IMeasOffset 300mA", calValues);

  //  -------    meas I  gain     ------------------------
  getMyCalRegs(slot(), IMeasGain[CalRange300uA], calValues);
  printMyCalValue((char *) "IMeasGain 300uA", calValues);
  getMyCalRegs(slot(), IMeasGain[CalRange3uA], calValues);
  printMyCalValue((char *) "IMeasGain 3nA", calValues);
  getMyCalRegs(slot(), IMeasGain[CalRange300nA], calValues);
  printMyCalValue((char *) "IMeasGain 300nA", calValues);
  getMyCalRegs(slot(), IMeasGain[CalRange30mA], calValues);
  printMyCalValue((char *) "IMeasGain 30mA", calValues);
  getMyCalRegs(slot(), IMeasGain[CalRange300mA], calValues);
  printMyCalValue((char *) "IMeasGain 300mA", calValues);

  //  -------    Comparator  V1    offset     ------------------------
  getMyCalRegs(slot(), CompV1Offset[CalRange2V], calValues);
  printMyCalValue((char *) "CompV1Offset 2V", calValues);
  getMyCalRegs(slot(), CompV1Offset[CalRange6V], calValues);
  printMyCalValue((char *) "CompV1Offset 6V", calValues);
  getMyCalRegs(slot(), CompV1Offset[CalRange20V], calValues);
  printMyCalValue((char *) "CompV1Offset 20V", calValues);
  getMyCalRegs(slot(), CompV1Offset[CalRange60V], calValues);
  printMyCalValue((char *) "CompV1Offset 60V", calValues);
   
   //  -------    Comparator  V1    gain     ------------------------
  getMyCalRegs(slot(), CompV1Gain[CalRange2V], calValues);
  printMyCalValue((char *) "CompV1Gain 2V", calValues);
  getMyCalRegs(slot(), CompV1Gain[CalRange6V], calValues);
  printMyCalValue((char *) "CompV1Gain 6V", calValues);
  getMyCalRegs(slot(), CompV1Gain[CalRange20V], calValues);
  printMyCalValue((char *) "CompV1Gain 20V", calValues);
  getMyCalRegs(slot(), CompV1Gain[CalRange60V], calValues);
  printMyCalValue((char *) "CompV1Gain 60V", calValues);

  //  -------    Comparator  V2    offset     ------------------------
  getMyCalRegs(slot(), CompV2Offset[CalRange2V], calValues);
  printMyCalValue((char *) "CompV2Offset 2V", calValues);
  getMyCalRegs(slot(), CompV2Offset[CalRange6V], calValues);
  printMyCalValue((char *) "CompV2Offset 6V", calValues);
  getMyCalRegs(slot(), CompV2Offset[CalRange20V], calValues);
  printMyCalValue((char *) "CompV2Offset 20V", calValues);
  getMyCalRegs(slot(), CompV2Offset[CalRange60V], calValues);
  printMyCalValue((char *) "CompV2Offset 60V", calValues);

  //  -------    Comparator  V2    gain     ------------------------
  getMyCalRegs(slot(), CompV2Gain[CalRange2V], calValues);
  printMyCalValue((char *) "CompV2Gain 2V", calValues);
  getMyCalRegs(slot(), CompV2Gain[CalRange6V], calValues);
  printMyCalValue((char *) "CompV2Gain 6V", calValues);
  getMyCalRegs(slot(), CompV2Gain[CalRange20V], calValues);
  printMyCalValue((char *) "CompV2Gain 20V", calValues);
  getMyCalRegs(slot(), CompV2Gain[CalRange60V], calValues);
  printMyCalValue((char *) "CompV2Gain 60V", calValues);

  //  -------    Comparator  I1    offset     ------------------------
  getMyCalRegs(slot(), CompI1Offset[CalRange300uA], calValues);
  printMyCalValue((char *) "CompI1Offset 300uA", calValues);
  getMyCalRegs(slot(), CompI1Offset[CalRange3uA], calValues);
  printMyCalValue((char *) "CompI1Offset 3nA", calValues);
  getMyCalRegs(slot(), CompI1Offset[CalRange300nA], calValues);
  printMyCalValue((char *) "CompI1Offset 300nA", calValues);
  getMyCalRegs(slot(), CompI1Offset[CalRange30mA], calValues);
  printMyCalValue((char *) "CompI1Offset 30mA", calValues);
  getMyCalRegs(slot(), CompI1Offset[CalRange300mA], calValues);
  printMyCalValue((char *) "CompI1Offset 300mA", calValues);

  //  -------    Comparator  I1    gain     ------------------------
  getMyCalRegs(slot(), CompI1Gain[CalRange300uA], calValues);
  printMyCalValue((char *) "CompI1Gain 300uA", calValues);
  getMyCalRegs(slot(), CompI1Gain[CalRange3uA], calValues);
  printMyCalValue((char *) "CompI1Gain 3nA", calValues);
  getMyCalRegs(slot(), CompI1Gain[CalRange300nA], calValues);
  printMyCalValue((char *) "CompI1Gain 300nA", calValues);
  getMyCalRegs(slot(), CompI1Gain[CalRange30mA], calValues);
  printMyCalValue((char *) "CompI1Gain 30mA", calValues);
  getMyCalRegs(slot(), CompI1Gain[CalRange300mA], calValues);
  printMyCalValue((char *) "CompI1Gain 300mA", calValues);

  //  -------    Comparator  I2    offset     ------------------------
  getMyCalRegs(slot(), CompI2Offset[CalRange300uA], calValues);
  printMyCalValue((char *) "CompI2Offset 300uA", calValues);
  getMyCalRegs(slot(), CompI2Offset[CalRange3uA], calValues);
  printMyCalValue((char *) "CompI2Offset 3nA", calValues);
  getMyCalRegs(slot(), CompI2Offset[CalRange300nA], calValues);
  printMyCalValue((char *) "CompI2Offset 300nA", calValues);
  getMyCalRegs(slot(), CompI2Offset[CalRange30mA], calValues);
  printMyCalValue((char *) "CompI2Offset 30mA", calValues);
  getMyCalRegs(slot(), CompI2Offset[CalRange300mA], calValues);
  printMyCalValue((char *) "CompI2Offset 300mA", calValues);

  //  -------    Comparator  I2    gain     ------------------------
  getMyCalRegs(slot(), CompI2Gain[CalRange300uA], calValues);
  printMyCalValue((char *) "CompI2Gain 300uA", calValues);
  getMyCalRegs(slot(), CompI2Gain[CalRange3uA], calValues);
  printMyCalValue((char *) "CompI2Gain 3nA", calValues);
  getMyCalRegs(slot(), CompI2Gain[CalRange300nA], calValues);
  printMyCalValue((char *) "CompI2Gain 300nA", calValues);
  getMyCalRegs(slot(), CompI2Gain[CalRange30mA], calValues);
  printMyCalValue((char *) "CompI2Gain 30mA", calValues);
  getMyCalRegs(slot(), CompI2Gain[CalRange300mA], calValues);
  printMyCalValue((char *) "CompI2Gain 300mA", calValues);

  //  -------    Vdiff    offset     ------------------------
  getMyCalRegs(slot(), VDiffOffset[CalRangeDiff10V], calValues);
  printMyCalValue((char *) "VDiffOffset 10V", calValues);
  getMyCalRegs(slot(), VDiffOffset[CalRangeDiff2V], calValues);
  printMyCalValue((char *) "VDiffOffset 2V", calValues);
  getMyCalRegs(slot(), VDiffOffset[CalRangeDiff200mV], calValues);
  printMyCalValue((char *) "VDiffOffset 200mV", calValues);
  getMyCalRegs(slot(), VDiffOffset[CalRangeDiff20mV], calValues);
  printMyCalValue((char *) "VDiffOffset 20mV", calValues);

  //  -------    Vdiff    gain     ------------------------
  getMyCalRegs(slot(), VDiffGain[CalRangeDiff10V], calValues);
  printMyCalValue((char *) "VDiffGain 10V", calValues);
  getMyCalRegs(slot(), VDiffGain[CalRangeDiff2V], calValues);
  printMyCalValue((char *) "VDiffGain 2V", calValues);
  getMyCalRegs(slot(), VDiffGain[CalRangeDiff200mV], calValues);
  printMyCalValue((char *) "VDiffGain 200mV", calValues);
  getMyCalRegs(slot(), VDiffGain[CalRangeDiff20mV], calValues);
  printMyCalValue((char *) "VDiffGain 20mV", calValues);

  // common mode register voltage und current  
  getMyCalRegs(slot(), VoltageCMRR, calValues);
  printMyCalValue((char *) "CMRR Voltage", calValues);
  getMyCalRegs(slot(), CurrentCMRR, calValues);
  printMyCalValue((char *) "CMRR Current", calValues);
 
  // print load resistors
   
#  if (0)
  inst()->getResistorCalValue(slot(),CalR1, readValue);
  LOGFILE << "Loadresitor   10R: " <<  readValue << endl;
  inst()->getResistorCalValue(slot(),CalR2, readValue);
  LOGFILE << "Loadresitor   100R: " <<  readValue << endl;
  inst()->getResistorCalValue(slot(),CalR3, readValue);
  LOGFILE << "Loadresitor   1K: " <<  readValue << endl;
  inst()->getResistorCalValue(slot(),CalR4, readValue);
  LOGFILE << "Loadresitor   10K: " <<  readValue << endl;
  inst()->getResistorCalValue(slot(),CalR6, readValue);
  LOGFILE << "Loadresitor   1M: " <<  readValue << endl;
  inst()->getResistorCalValue(slot(),CalR7, readValue);
  LOGFILE << "Loadresitor   10M: " <<  readValue << endl;
#  endif
   
  checkAndDispInt(0,0,0,"CAL Data Dump", 0 ); // datalog a pass for this test

  return true;
}

void Vis16EepromStress::registerTask()
{
} 

void Vis16EepromStress::initTestName()
{
  setTestName("CAL EEPROM Stress Test");
}

bool Vis16EepromStress::test()
{
  CSCVIS16CardImp *card_p;
  csc::UINT16     expect_data[2100];  // 2064 elements are used
  csc::UINT16     read_data[2100];  // 2064 elements are used
  csc::UINT16     preserve[2100];  // 2064 elements are used

  card_p = inst()->getCardImp(slot());

  // Preserve the original cal data
  card_p->readCalData(preserve);

  // Initialize data
  for (int i = 0; i <= 2064; i++) {
    expect_data[i] = i;
    read_data[i]   = i;
  }

  for (int n = 0; n < 1000; n++) {
    int    status = 0;

    if ((n % 10) == 0) printf(".");
    card_p->writeCalData(read_data);
    memset(read_data, 0, 2064 * 2);
    card_p->readCalData(read_data);
    if (memcmp(read_data, expect_data, 2064 * 2) != 0) {
      printf("\nn = %d\n", n);
      for (int i = 0; i < 2064; i++) { 
        if (read_data[i] != i) {
          printf("Expected=%X read_data=%X\n", i, read_data[i]);
          status = 1;
        }
      }
      if (status) {
        printf("Retry to read the EEPROM again:\n");

        memset(read_data, 0, 2064 * 2);
        card_p->readCalData(read_data);
        for (int i = 0; i < 2064; i++) { 
          if (read_data[i] != i) {
            printf("Expected=%X read_data=%X\n", i, read_data[i]);
          }
        }
      }
      checkAndDispInt(1,0,0,"CAL EEPROM Stress Test ", 0 ); // datalog a pass for this test
      break;
    }
  }

  // Restore cal data
  card_p->writeCalData(preserve);

  // print load resistors
   
  checkAndDispInt(0,0,0,"CAL EEPROM Stress Test ", 0 ); // datalog a pass for this test

  return true;
}

void Vis16ConnectChk::registerTask()
{
} 

void Vis16ConnectChk::initTestName()
{
  setTestName("DUT IO Check");
}

void Vis16ConnectChk::CheckGPIOState(int instSlot, const char* comment, int limit, int testId)
{
  unsigned int data;
  using namespace PHX_VI1x::SEG1::CPID;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &cpiReg(hwc.getRegister());
  Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(instSlot);
  Core::RegisterBus &cpiRegBus(instr->getRegisterBusByIndex(1)); //SEG1
  cpiReg.setRegisterBus(cpiRegBus);

  data = cpiReg.read(GPIO);
  data &= limit;
  if (isSim())
    m_dLog->DLog(testId, "GPIO register state", limit, limit, limit, U_HEX16, comment, instSlot, 0);
  else
    m_dLog->DLog(testId, "GPIO register state", data, limit, limit, U_HEX16, comment, instSlot, 0);
}

void Vis16ConnectChk::CheckGPIOBusy(int instSlot)
{
  using namespace PHX_VI1x::SEG1::CPID;
  const unsigned int mask = GPIO_GPIO3_RDAT | GPIO_GPIO2_RDAT; // 0x880
  unsigned int data;
  unsigned int count = 0;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &cpiReg(hwc.getRegister());
  Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(instSlot);
  Core::RegisterBus &cpiRegBus(instr->getRegisterBusByIndex(1)); //SEG1
  cpiReg.setRegisterBus(cpiRegBus);

  data = cpiReg.read(GPIO);

  while(((data & mask) != 0) && (count < 200))
  {
 	  PhxUtils::DmdBus_waitMicroSecDly(slot(), 50);  
    data = cpiReg.read(GPIO);
    count++;
  }
  if(count == 200)
    cout << "GPIO register is busy" << endl;
}

void Vis16ConnectChk::DelayValidation(int instSlot, int testId)
{
  m_dLog->DLogSubtitle("Verification of Delay trace from SMUX to CPId");

  unsigned int data;
  int limit = 0;
  using namespace PHX_VI1x::SPIBUS::SMTX;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &mtxReg(hwc.getRegister());
  Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(instSlot);
  Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(matrixBusIndex)); //MatrixBus
  mtxReg.setRegisterBus(mtxRegBus);

  mtxReg.write(DVAL_P, 0xc000); //reset Fifo
  mtxReg.write(STATUS, 0xc00);   //Clear error

  data = mtxReg.read(STATUS);
  data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
  if (isSim())
    m_dLog->DLog(testId, "STATUS State", limit, limit, limit, U_HEX16, "Status clear, status should be clean (0)", instSlot, 0);
  else
    m_dLog->DLog(testId, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", instSlot, 0);
  testId += 1;

  limit = STATUS_DELAY;
  mtxReg.write(WAIT, 0x1fff);

  data = mtxReg.read(STATUS);
  data &= limit;
  if (isSim())
    m_dLog->DLog(testId, "STATUS register state", limit, limit, limit, U_HEX16, " Delay", instSlot, 0);
  else
    m_dLog->DLog(testId, "STATUS register state", data, limit, limit, U_HEX16, " Delay", instSlot, 0);
  testId += 1;

  CheckGPIOState(instSlot, " Delay", 0x800, testId); //GPIO3
  mtxReg.setRegisterBus(mtxRegBus);

  mtxReg.write(DVAL_P, 0xc000); //reset Fifo
  mtxReg.write(STATUS, 0xc00);   //Clear error
}

void Vis16ConnectChk::BusyValidation(int instSlot, int testId)
{
  m_dLog->DLogSubtitle("Verification of Busy trace from SMUX to CPId");

  unsigned int data;
  int limit = 0;
  using namespace PHX_VI1x::SPIBUS::SMTX;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &mtxReg(hwc.getRegister());
  Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(instSlot);
  Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(matrixBusIndex)); //MatrixBus
  mtxReg.setRegisterBus(mtxRegBus);

  mtxReg.write(DVAL_P, 0xc000); //reset Fifo
  mtxReg.write(STATUS, 0xc00);   //Clear error

  data = mtxReg.read(STATUS);
  data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
  if (isSim())
    m_dLog->DLog(testId, "STATUS State", limit, limit, limit, U_HEX16, "Status clear, status should be clean (0)", instSlot, 0);
  else
    m_dLog->DLog(testId, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", instSlot, 0);
  testId += 1;

  limit = STATUS_BUSY;
  mtxReg.write(WAIT, 0x1fff);
  mtxReg.write(RLY, 0xaaaa);

  data = mtxReg.read(STATUS);
  data &= limit;
  if (isSim())
    m_dLog->DLog(testId, "STATUS register state", limit, limit, limit, U_HEX16, " Busy", instSlot, 0);
  else
    m_dLog->DLog(testId, "STATUS register state", data, limit, limit, U_HEX16, " Busy", instSlot, 0);
  testId += 1;

  CheckGPIOState(instSlot, " Busy", 0x80, testId); //GPIO2
  mtxReg.setRegisterBus(mtxRegBus);

  mtxReg.write(DVAL_P, 0xc000); //reset Fifo
  mtxReg.write(STATUS, 0xc00);   //Clear error
}

void Vis16ConnectChk::ErrorValidation(int instSlot, int testId)
{
  m_dLog->DLogSubtitle("Verification of Error trace from SMUX to CPId");

  unsigned int data;
  int limit = 0;
  using namespace PHX_VI1x::SPIBUS::SMTX;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &mtxReg(hwc.getRegister());
  Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(instSlot);
  Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(matrixBusIndex)); //MatrixBus
  mtxReg.setRegisterBus(mtxRegBus);

  mtxReg.write(DVAL_P, 0xc000); //reset Fifo
  mtxReg.write(STATUS, 0xc00);   //Clear error

  data = mtxReg.read(STATUS);
  data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
  if (isSim())
    m_dLog->DLog(testId, "STATUS State", limit, limit, limit, U_HEX16, "Status clear, status should be clean (0)", instSlot, 0);
  else
    m_dLog->DLog(testId, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", instSlot, 0);
  testId += 1;

  limit = STATUS_ERROR;
  mtxReg.write(WAIT, 0x1fff);
  mtxReg.read(RLY);

  data = mtxReg.read(STATUS);
  data &= limit;
  if (isSim())
    m_dLog->DLog(testId, "STATUS register state", limit, limit, limit, U_HEX16, " Error", instSlot, 0);
  else
    m_dLog->DLog(testId, "STATUS register state", data, limit, limit, U_HEX16, " Error", instSlot, 0);
  testId += 1;

  CheckGPIOState(instSlot, " Error", 0x8, testId); //GPIO1
  mtxReg.setRegisterBus(mtxRegBus);

  mtxReg.write(DVAL_P, 0xc000); //reset Fifo
  mtxReg.write(STATUS, 0xc00);   //Clear error
}

void Vis16ConnectChk::CoverLowTest(int testId)
{
  m_dLog->DLogSubtitle("Cover Low Pogo Pin Test");

  using namespace UTL;
  using namespace LTXC::PHX_DADAPTER::SEG1::CPID;

  unsigned short channel = 0;
  csc::UINT32 addr;
  const UINT32 relayOpen = 0x000;
  const UINT32 relayCoverLow = 0x001; // close relays K5 & K6
  const double vForceCoverLow = 60.0;
  const double currentCoverLow = 300.0e-6;
  int delayCoverLow = 0;
  double meas_val = 0.0;
  const double loLimit = 50.0;
  const double hiLimit = 70.0;
  const double expect = 60.0;
  char comment[] = "High Voltage Test";
  CSCVIS16Timing  slewRate = Fast;
  CSCVIS16Timing  settlingTime = Fast;
  double waitDMMReady = 0;
  DiagSupportLib::GetCharParameter("COVER_LOW_DELAY", delayCoverLow);

  PhxUtils::PhxWriteReg(INST_CSR, slot(), 1, 0x03); // interlock override bit, enable 60V
 	PhxUtils::DmdBus_waitMicroSecDly(slot(), 1000);  

  addr = OgtSelftestReg + 0x180000 + (channel * 0x8000); // Sets the address for the instrument relays

  inst()->setIClamp(sig(channel), currentCoverLow, currentCoverLow, (-1.0) * currentCoverLow);
  inst()->setSlewRate(sig(channel), slewRate);
  inst()->setSettlingTime(sig(channel), settlingTime);

  inst()->linkFS(sig(channel));

  inst()->setVForce(sig(channel), vForceCoverLow, 0);
 	PhxUtils::DmdBus_waitMicroSecDly(slot(), delayCoverLow);  
  inst()->setOGateLow(sig(channel), On);
  inst()->setOGateHigh(sig(channel), On);
  inst()->setVIGates(sig(channel), On, On);

  inst()->gateOn(sig(channel));
  inst()->setMeasMode(sig(channel), Voltage);
  inst()->setMeasFilter(sig(channel), 5000.0);
  inst()->setDelay(sig(channel), 1.0e-3); 
  inst()->setSampleFrequency(sig(channel), 100000);
  inst()->setPeriods(sig(channel), 1);
  inst()->setExtMeasTrigger(sig(channel), vis16::T_Soft);
  
//  setDMMVoltMode(vForceCoverLow, 0, 1, waitDMMReady);
  inst()->writeReg(slot(), addr, relayCoverLow, 10.0e-6); // opens K1, K2, K3, K4 and closes K5, K6
  inst()->setVForce(sig(channel), vForceCoverLow, vForceCoverLow);
 	PhxUtils::DmdBus_waitMicroSecDly(slot(), delayCoverLow);  

  meas_val = triggerAndMeasure(sig(channel), 0.0, 1.0e-3);
  if(isSim())
    displayDcDataAbslimit(channel, comment, U_V, expect, loLimit, hiLimit, testId);
  else
    displayDcDataAbslimit(channel, comment, U_V, meas_val, loLimit, hiLimit, testId);

  inst()->setVForce(sig(channel), vForceCoverLow, 0);
 	PhxUtils::DmdBus_waitMicroSecDly(slot(), delayCoverLow);  
  inst()->setIClampNoWait(sig(channel), 300e-6, 0.0, 0.0); // 300e-6 is the default IClamp value
  inst()->gateOff(sig(channel));
  inst()->writeReg(slot(), addr, relayOpen, 10.0e-6); // opens all relays K1-K6
  inst()->unlinkFS(sig(channel));

  PhxUtils::PhxWriteReg(INST_CSR, slot(), 1, 0x02); // interlock override bit, disable 60V
}

// Connects/closes Smart Matrix Relays
// sigtype is 0=HF or 1=HS; channel is channels 0-15; type is 0-4 (0 = A, 1 = B, 2 = C, 3 = D, 4 = Alt)
void Vis16ConnectChk::ConnectSmuxRelay(sigtype_t sigtype, unsigned short channel, unsigned short type)
{
  unsigned waitTime = 0x1F4; //wait 500 us
#if DEBUG
  if(((sigtype != HF) && (sigtype != HS)) || (15 < channel) || (4 < type))
  { // out of range
    cout << "ConnectSmuxRelay parameters invalid" << endl;
    return;
  }
#endif

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot());
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(matrixBusIndex)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);
  std::ostringstream buff;
  buff << "Slot" << slot() << ".MtxHw_C" << channel+1 << "_" << sigTypeName[sigtype]; //signal is HF or HS
  Core::Resource rsrc(buff.str());
  mtxReg.setResource(rsrc);
  unsigned data = 0x0101 << type;
  CheckGPIOBusy(slot()); // Check GPIO Delay&Busy register state
  mtxReg.setResource(rsrc);
  mtxReg.write(LTXC::PHX_VI1x::SPIBUS::SMTX::RLY, data);
  mtxReg.write(LTXC::PHX_VI1x::SPIBUS::SMTX::WAIT, waitTime);
  PhxUtils::DmdBus_waitMicroSecDly(slot(),500);
  CheckGPIOBusy(slot()); // Check GPIO Delay&Busy register state
}

// Disconnects/opens Smart Matrix Relays
// sigtype is 0=HF or 1=HS; channel is channels 0-15; type is 0-4 (0 = A, 1 = B, 2 = C, 3 = D, 4 = Alt)
void Vis16ConnectChk::DisconnectSmuxRelay(sigtype_t sigtype, unsigned short channel, unsigned short type)
{
  unsigned waitTime = 0xC8; //wait 200 us
#if DEBUG
  if(((sigtype != HF) && (sigtype != HS)) || (15 < channel) || (4 < type))
  { // out of range
    cout << "DisconnectSmuxRelay parameters invalid" << endl;
    return;
  }
#endif

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot());
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(matrixBusIndex)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);
  std::ostringstream buff;
  buff << "Slot" << slot() << ".MtxHw_C" << channel+1 << "_" << sigTypeName[sigtype]; //signal is HF or HS
  Core::Resource rsrc(buff.str());
  unsigned data = 0x0100 << type;
  CheckGPIOBusy(slot()); // Check GPIO Delay&Busy register state
  mtxReg.setResource(rsrc);
  mtxReg.write(LTXC::PHX_VI1x::SPIBUS::SMTX::RLY, data);
  mtxReg.write(LTXC::PHX_VI1x::SPIBUS::SMTX::WAIT, waitTime);
  PhxUtils::DmdBus_waitMicroSecDly(slot(),200);
  CheckGPIOBusy(slot()); // Check GPIO Delay&Busy register state
}

void Vis16ConnectChk::OpenAllSmuxRelay()
{
  unsigned data = 0x1F00; //open all relays
  unsigned waitTime = 0xC8; //wait 200 us
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot());
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(matrixBusIndex)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);
  for (int channel = 1; channel < 17; channel++) {
    std::ostringstream buff_hf;
    buff_hf << "Slot" << slot() << ".MtxHw_C" << channel << "_HF";
    Core::Resource rsrc_hf(buff_hf.str());
    CheckGPIOBusy(slot()); // Check GPIO Delay&Busy register state
    mtxReg.setResource(rsrc_hf);
    mtxReg.write(LTXC::PHX_VI1x::SPIBUS::SMTX::RLY, data);
    mtxReg.write(LTXC::PHX_VI1x::SPIBUS::SMTX::WAIT, waitTime);
    PhxUtils::DmdBus_waitMicroSecDly(slot(),200);

    std::ostringstream buff_hs;
    buff_hs << "Slot" << slot() << ".MtxHw_C" << channel << "_HS";
    Core::Resource rsrc_hs(buff_hs.str());
    CheckGPIOBusy(slot()); // Check GPIO Delay&Busy register state
    mtxReg.setResource(rsrc_hs);
    mtxReg.write(LTXC::PHX_VI1x::SPIBUS::SMTX::RLY, data);
    mtxReg.write(LTXC::PHX_VI1x::SPIBUS::SMTX::WAIT, waitTime);
    PhxUtils::DmdBus_waitMicroSecDly(slot(),200);
  }
  CheckGPIOBusy(slot()); // Check GPIO Delay&Busy register state
}

void Vis16ConnectChk::Vi1xCurrentTest(UTL::PinM test_pin, int &testId, char relay[], double currentMeasRange, 
                                      double vForce, double expect, double loLimit, double hiLimit, 
                                      char comment[], bool adjChTest)
{
  using namespace UTL;

  csc::UINT32 addr;
  csc::UINT32 next_addr;
  unsigned short channel = 0;
  unsigned short next_channel = 0;
  double meas_val = 0.0;
  double meas_open = 0.0;
  unsigned long relayULong = strtoul(relay, 0, 0);
  UINT32 relayUInt = static_cast<unsigned int>(relayULong);
  const UINT32 relayOpen = 0x000;
  bool disconnectTest = false;

  channel = test_pin.GetSlotChannel()[SITE_1] - 1; // Gets channel number
  addr = OgtSelftestReg + 0x180000 + (channel * 0x8000); // Sets the address for the instrument relays

  inst()->setVForce(sig(channel), vForce, 0);
  inst()->connect(sig(channel));
  inst()->gateOn(sig(channel));

  inst()->setMultiple(sig(channel), 10);
  inst()->setMeasMode(sig(channel), Current);
  inst()->setMeasFilter(sig(channel), 5000.0);
  inst()->setDelay(sig(channel), 1.0e-3); 
  inst()->setSampleFrequency(sig(channel), 100000);
  inst()->resetDigitizer(sig(channel));
  
  inst()->setExtMeasTrigger(sig(channel), vis16::T_Soft); 
  inst()->setVIGates(sig(channel), On, On);

  if(adjChTest) { // Guard test 
    if(channel%2 == 0) // loopback to the adjacent channel. 1 to 2, 2 to 1, 3 to 4, 4 to 3, etc.
      next_channel = channel + 1;
    else
      next_channel = channel - 1;

    inst()->connect(sig(next_channel));
    inst()->gateOn(sig(next_channel));
    inst()->setVIGates(sig(next_channel), On, On);
    next_addr = OgtSelftestReg + 0x180000 + (next_channel * 0x8000); // Sets the address for the instrument relays
    inst()->writeReg(slot(), next_addr, 0x3, 10.0e-6); // Closes instrument relay K3,K5,K6 on next channel for Guard test
 	  PhxUtils::DmdBus_waitMilliSecDly(slot(), 5); // 5ms delay to close instrument relays
    inst()->linkFS(sig(next_channel));
    inst()->setVForce(sig(next_channel), vForce, 0);
    inst()->setIClamp(sig(next_channel), currentMeasRange, currentMeasRange, (-1.0) * currentMeasRange);
  }
  inst()->setIClamp(sig(channel), currentMeasRange, currentMeasRange, (-1.0) * currentMeasRange);

  inst()->linkFS(sig(channel));

  inst()->writeReg(slot(), addr, relayUInt, 10.0e-6); // Closes instrument relay 
 	PhxUtils::DmdBus_waitMilliSecDly(slot(), 5); // 5ms delay to close instrument relays 
  inst()->setVForce(sig(channel), vForce, vForce);
 	PhxUtils::DmdBus_waitMicroSecDly(slot(), 1000); // 1ms delay to let VForce settle before measure 

  if(adjChTest) { // Guard test
    meas_val = triggerAndMeasure(sig(next_channel), 0.0 , 1.0e-3);
  } else {
    meas_val = triggerAndMeasure(sig(channel), 0.0 , 1.0e-3);
  }
  disconnectTest = (expect == 0);
  if(isSim()) {
    if(disconnectTest) {
      // Smart Matrix Disconnnect Test
      displayDcDataAbslimit(channel, "Open Relay " + std::string(comment), U_uA, expect, loLimit, hiLimit, testId);
    } else {
      // Closed relay test
      displayDcDataAbslimit(channel, "Closed Relay " + std::string(comment), U_uA, expect, loLimit, hiLimit, testId);
      testId += 1;
    }
  } else {
    if(disconnectTest) {
      // Smart Matrix Disconnnect Test
      displayDcDataAbslimit(channel, "Open Relay " + std::string(comment), U_uA, meas_val, loLimit, hiLimit, testId);
    } else {
      // Closed relay test
      displayDcDataAbslimit(channel, "Closed Relay " + std::string(comment), U_uA, meas_val, loLimit, hiLimit, testId);
      testId += 1;
    }
  }
  inst()->setVForce(sig(channel), vForce, 0); // set VForce to 0 to open relays
 	PhxUtils::DmdBus_waitMicroSecDly(slot(), 1000); // 1ms delay to let VForce settle before measure 
  OpenAllSmuxRelay();
  inst()->setVForce(sig(channel), vForce, vForce); // set VForce for open relay test
 	PhxUtils::DmdBus_waitMicroSecDly(slot(), 1000); // 1ms delay to let VForce settle before measure 
  if(adjChTest) { // Guard test
    meas_open = triggerAndMeasure(sig(next_channel), 0.0 , 1.0e-3);
  } else {
    meas_open = triggerAndMeasure(sig(channel), 0.0 , 1.0e-3);
  }

  if(!disconnectTest) {
    if(isSim()) {
      // Open relay test
      displayDcDataAbslimit(channel, "Open Relay " + std::string(comment), U_uA, 0, -10e-6, 10e-6, testId); 
    } else {
      // Open relay test
      displayDcDataAbslimit(channel, "Open Relay " + std::string(comment), U_uA, meas_open, -10e-6, 10e-6, testId); 
    }
  }

  if(adjChTest) { // Guard test
    inst()->writeReg(slot(), next_addr, relayOpen, 10.0e-6);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 3); // 3ms delay to open instrument relays 
    inst()->setIClampNoWait(sig(next_channel), 300e-6, 0.0, 0.0); // 300e-6 is the default IClamp value
    inst()->unlinkFS(sig(next_channel));
    inst()->disconnect(sig(next_channel));
  }
  inst()->setVForce(sig(channel), vForce, 0); // need delay?
  inst()->gateOff(sig(channel));
  inst()->writeReg(slot(), addr, relayOpen, 10.0e-6);
 	PhxUtils::DmdBus_waitMilliSecDly(slot(), 3); // 3ms delay to open instrument relays 
  if(!adjChTest)
    inst()->setIClampNoWait(sig(channel), 300e-6, 0.0, 0.0); // 300e-6 is the default IClamp value
  inst()->unlinkFS(sig(channel));
  inst()->disconnect(sig(channel));
}

void Vis16ConnectChk::Vi1xSmartMatrixTest(utl_IPinML iPins, UTL::PinML vi1PinsBySlot, int testId)
{
  //  Example Legend of Tests and their expected TestIDs:
  //    TestID                  Test
  //   xxxxxxx40  Open Relay Smart MUX Disconnect Test
  //   xxxxxxx41  Closed Relay A_HighForce, Ground Test
  //   xxxxxxx42  Open Relay A_HighForce, Ground Test
  //   xxxxxxx43  Closed Relay A_HighSense, LowSense Test
  //   xxxxxxx44  Open Relay A_HighSense, LowSense Test
  //   xxxxxxx45  Closed Relay B_HighForce, Ground Test
  //   xxxxxxx46  Open Relay B_HighForce, Ground Test
  //   xxxxxxx47  Closed Relay B_HighSense, LowSense Test
  //   xxxxxxx48  Open Relay B_HighSense, LowSense Test
  //   xxxxxxx49  Closed Relay C_HighForce, Ground Test
  //   xxxxxxx50  Open Relay C_HighForce, Ground Test
  //   xxxxxxx51  Closed Relay C_HighSense, LowSense Test
  //   xxxxxxx52  Open Relay C_HighSense, LowSense Test
  //   xxxxxxx53  Closed Relay D_HighForce, Ground Test
  //   xxxxxxx54  Open Relay D_HighForce, Ground Test
  //   xxxxxxx55  Closed Relay D_HighSense, LowSense Test
  //   xxxxxxx56  Open Relay D_HighSense, LowSense Test
  //   xxxxxxx57  Closed Relay High Guard Test
  //   xxxxxxx58  Open Relay High Guard Test
  //   xxxxxxx59  Closed Relay Alt Test
  //   xxxxxxx60  Open Relay Alt Test

  m_dLog->DLogSubtitle("Smart Matrix Test");

  using namespace UTL;

  PinM test_pin;
  csc::UINT32 addr;
  unsigned short channel = 0;
  unsigned short next_channel = 0;
  unsigned short guardRelay = 0;
  bool adjChTest = false;
  utl_IPinMLIter pIter;
  unsigned short prevChannel = 16;
  int index = 0;

  // Define an array for each parameter we want to read from the XML file.
  // The array length is the number of Smart Mux sub-channels.
  unsigned const NUM_MUX_CHANNELS = 4;
  std::string muxChannelNames[NUM_MUX_CHANNELS] = {"A", "B", "C", "D"};
  // Disconnect Test
  char SMUXDisconnectRelay[8];
  const char* SMUXDisconnectRelayTemp;
  double SMUXDisconnectCurrentMeasRange;
  double SMUXDisconnectVForce;
  char SMUXDisconnectComment[128];
  const char* SMUXDisconnectCommentTemp;
  double SMUXDisconnectExpect;
  double SMUXDisconnectLoLimit;
  double SMUXDisconnectHiLimit;
  // High Force, Ground Test
  char HFGndRelay[NUM_MUX_CHANNELS][8];
  const char* HFGndRelayTemp[NUM_MUX_CHANNELS];
  double HFGndCurrentMeasRange[NUM_MUX_CHANNELS];
  double HFGndVForce[NUM_MUX_CHANNELS];
  char HFGndComment[NUM_MUX_CHANNELS][128];
  const char* HFGndCommentTemp;
  double HFGndExpect[NUM_MUX_CHANNELS];
  double HFGndLoLimit[NUM_MUX_CHANNELS];
  double HFGndHiLimit[NUM_MUX_CHANNELS];
  // High Sense, Low Sense Test
  char HSLSRelay[NUM_MUX_CHANNELS][8];
  const char* HSLSRelayTemp[NUM_MUX_CHANNELS];
  double HSLSCurrentMeasRange[NUM_MUX_CHANNELS];
  double HSLSVForce[NUM_MUX_CHANNELS];
  char HSLSComment[NUM_MUX_CHANNELS][128];
  const char* HSLSCommentTemp;
  double HSLSExpect[NUM_MUX_CHANNELS];
  double HSLSLoLimit[NUM_MUX_CHANNELS];
  double HSLSHiLimit[NUM_MUX_CHANNELS];
  // High Guard Alt (High Guard) Test
  char HGAltHGRelay[8];
  const char* HGAltHGRelayTemp;
  double HGAltHGCurrentMeasRange;
  double HGAltHGVForce;
  char HGAltHGComment[128];
  const char* HGAltHGCommentTemp;
  double HGAltHGExpect;
  double HGAltHGLoLimit;
  double HGAltHGHiLimit;
  // High Guard Alt (Alt) Test
  char HGAltAltRelay[8];
  const char* HGAltAltRelayTemp;
  double HGAltAltCurrentMeasRange;
  double HGAltAltVForce;
  char HGAltAltComment[128];
  const char* HGAltAltCommentTemp;
  double HGAltAltExpect;
  double HGAltAltLoLimit;
  double HGAltAltHiLimit;

  // Loop over each sub-channel, and read all the parameters for that
  // channel from the XML.
  for ( unsigned i = 0; i < NUM_MUX_CHANNELS; ++i ) {
    ostringstream paramName;
    // High Force, Ground Test
    DiagSupportLib::GetTaskParameter((muxChannelNames[i] + "_HFGnd_Relay").c_str(), HFGndRelayTemp[i], "0x3");
    strncpy(HFGndRelay[i], HFGndRelayTemp[i], 8);
    DiagSupportLib::GetTaskParameter((muxChannelNames[i] + "_HFGnd_CurrentMeasRange").c_str(), HFGndCurrentMeasRange[i], 3.0e-3);
    DiagSupportLib::GetTaskParameter((muxChannelNames[i] + "_HFGnd_VForce").c_str(), HFGndVForce[i], 7.0);
    DiagSupportLib::GetTaskParameter((muxChannelNames[i] + "_HFGnd_Comment").c_str(), HFGndCommentTemp, "High Force, Ground Test");
    strncpy(HFGndComment[i], HFGndCommentTemp, 128);
    DiagSupportLib::GetTaskLimits((muxChannelNames[i] + "_HFGnd_Limits").c_str(), HFGndExpect[i], HFGndLoLimit[i], HFGndHiLimit[i], 1.4e-3, 1.05e-3, 1.75e-3);
    // High Sense, Low Sense
    DiagSupportLib::GetTaskParameter((muxChannelNames[i] + "_HSLS_Relay").c_str(), HSLSRelayTemp[i], "0x15");
    strncpy(HSLSRelay[i], HSLSRelayTemp[i], 8);
    DiagSupportLib::GetTaskParameter((muxChannelNames[i] + "_HSLS_CurrentMeasRange").c_str(), HSLSCurrentMeasRange[i], 3.0e-3);
    DiagSupportLib::GetTaskParameter((muxChannelNames[i] + "_HSLS_VForce").c_str(), HSLSVForce[i], 7.0);
    DiagSupportLib::GetTaskParameter((muxChannelNames[i] + "_HSLS_Comment").c_str(), HSLSCommentTemp, "High Sense, Low Sense Test");
    strncpy(HSLSComment[i], HSLSCommentTemp, 128);
    DiagSupportLib::GetTaskLimits((muxChannelNames[i] + "_HSLS_Limits").c_str(), HSLSExpect[i], HSLSLoLimit[i], HSLSHiLimit[i], 0.731e-3, 0.548e-3, 0.914e-3);
  }
  // SMUX Disconnect Test
  DiagSupportLib::GetTaskParameter("SMUXDisconnect_Relay", SMUXDisconnectRelayTemp, "0x3");
  strncpy(SMUXDisconnectRelay, SMUXDisconnectRelayTemp, 8);
  DiagSupportLib::GetTaskParameter("SMUXDisconnect_CurrentMeasRange", SMUXDisconnectCurrentMeasRange, 300.0e-6);
  DiagSupportLib::GetTaskParameter("SMUXDisconnect_VForce", SMUXDisconnectVForce, 7.0);
  DiagSupportLib::GetTaskParameter("SMUXDisconnect_Comment", SMUXDisconnectCommentTemp, "Smart Matrix Disconnect Test");
  strncpy(SMUXDisconnectComment, SMUXDisconnectCommentTemp, 128);
  DiagSupportLib::GetTaskLimits("SMUXDisconnect_Limits", SMUXDisconnectExpect, SMUXDisconnectLoLimit, SMUXDisconnectHiLimit, 0.0, -10.0e-6, 10.0e-6);
  // High Guard Alt (High Guard) Test
  DiagSupportLib::GetTaskParameter("HGAltHG_Relay", HGAltHGRelayTemp, "0x9");
  strncpy(HGAltHGRelay, HGAltHGRelayTemp, 8);
  DiagSupportLib::GetTaskParameter("HGAltHG_CurrentMeasRange", HGAltHGCurrentMeasRange, 300.0e-6);
  DiagSupportLib::GetTaskParameter("HGAltHG_VForce", HGAltHGVForce, 10.0);
  DiagSupportLib::GetTaskParameter("HGAltHG_Comment", HGAltHGCommentTemp, "High Guard Alt (High Guard) Test");
  strncpy(HGAltHGComment, HGAltHGCommentTemp, 128);
  DiagSupportLib::GetTaskLimits("HGAltHG_Limits", HGAltHGExpect, HGAltHGLoLimit, HGAltHGHiLimit, -44.05e-6, -55.06e-6, -33.04e-6);
  // High Guard Alt (Alt) Test
  DiagSupportLib::GetTaskParameter("HGAltAlt_Relay", HGAltAltRelayTemp, "0x3");
  strncpy(HGAltAltRelay, HGAltAltRelayTemp, 8);
  DiagSupportLib::GetTaskParameter("HGAltAlt_CurrentMeasRange", HGAltAltCurrentMeasRange, 300.0e-6);
  DiagSupportLib::GetTaskParameter("HGAltAlt_VForce", HGAltAltVForce, 10.0);
  DiagSupportLib::GetTaskParameter("HGAltAlt_Comment", HGAltAltCommentTemp, "High Guard Alt (Alt) Test");
  strncpy(HGAltAltComment, HGAltAltCommentTemp, 128);
  DiagSupportLib::GetTaskLimits("HGAltAlt_Limits", HGAltAltExpect, HGAltAltLoLimit, HGAltAltHiLimit, -100.0e-6, -125.0e-6, -75.0e-6);

  using namespace PHX_VI1x::SPIBUS::SMTX;

  //Smart Matrix Disconnect Test
  OpenAllSmuxRelay();
  for (pIter = iPins.Begin(); !pIter.End(); pIter++, index++) { // Iterate through each selected iPin
    channel =  (*pIter).GetBoardChannel(); 
    if (prevChannel != channel) { // Check if SMUX Disconnect test has run for given channel already
      test_pin = vi1PinsBySlot[index];
      Vi1xCurrentTest(test_pin, testId, SMUXDisconnectRelay, SMUXDisconnectCurrentMeasRange, 
                      SMUXDisconnectVForce, SMUXDisconnectExpect, SMUXDisconnectLoLimit, 
                      SMUXDisconnectHiLimit, SMUXDisconnectComment, adjChTest);
      prevChannel = channel;
    }
  } // End Smart Matrix Disconnect Test

  //Smart Matrix High Force & High Sense Relays Closed Tests
  index = 0;
  for (pIter = iPins.Begin(); !pIter.End(); pIter++, index++) { // Iterate through each selected iPin
    int chanId((*pIter).GetTesterBusResourceItem().getInstrRelativeId()); // returns ResourceID
    channel =  (*pIter).GetBoardChannel(); 
    unsigned int type = (chanId/16); // 0 = A; 1 = B; 2 = C; 3 = D; 4 = HG/Alt;
    if ( type != 4 ) {
      test_pin = vi1PinsBySlot[index];
      
      int newTestId = testId + (type*4) + 1; // Each path has 4 tests (Opened relay HF, Closed HF, Opened HS, Closed HS) 
      // testId is calculated to account for each of these tests to ensure same tests on different channels 
      // have same testId, as well as non-clashing testIds
      ConnectSmuxRelay(HF,channel,type);
      Vi1xCurrentTest(test_pin, newTestId, HFGndRelay[type], HFGndCurrentMeasRange[type], 
                      HFGndVForce[type], HFGndExpect[type], HFGndLoLimit[type], 
                      HFGndHiLimit[type], HFGndComment[type], adjChTest);
      DisconnectSmuxRelay(HF,channel,type);

      newTestId += 1;
      ConnectSmuxRelay(HS,channel,type);
      Vi1xCurrentTest(test_pin, newTestId, HSLSRelay[type], HSLSCurrentMeasRange[type], 
                      HSLSVForce[type], HSLSExpect[type], HSLSLoLimit[type], 
                      HSLSHiLimit[type], HSLSComment[type], adjChTest);
      DisconnectSmuxRelay(HS,channel,type);
    }
  } // End Smart Matrix High Force & High Sense Relays Closed Tests

  adjChTest = true; // Must test adjacent channel for guard test
  //High Guard Test
  index = 0;
  prevChannel = 16;
  OpenAllSmuxRelay(); // Open all Smux Relays for HG_Alt (HG) test
  for (pIter = iPins.Begin(); !pIter.End(); pIter++, index++) { // Iterate through each selected iPin
    int chanId((*pIter).GetTesterBusResourceItem().getInstrRelativeId()); // returns ResourceID
    channel =  (*pIter).GetBoardChannel(); 
    unsigned int type = (chanId/16); // 0 = A; 1 = B; 2 = C; 3 = D; 4 = HG/Alt;
    if ((type == 4) && (prevChannel != channel)) { // Check if SMUX Disconnect test has run for given channel already
      if(channel%2 == 0) // loopback to the adjacent channel. 1 to 2, 2 to 1, 3 to 4, 4 to 3, etc.
        next_channel = channel + 1;
      else
        next_channel = channel - 1;
      test_pin = vi1PinsBySlot[index];
      int newTestId = testId + 17; // Accounts for the previous HF/HS tests
      ConnectSmuxRelay(HF,next_channel,guardRelay); // Need to close SMUX relay 3A on next channel to test Guard test
      Vi1xCurrentTest(test_pin, newTestId, HGAltHGRelay, HGAltHGCurrentMeasRange, 
                      HGAltHGVForce, HGAltHGExpect, HGAltHGLoLimit, 
                      HGAltHGHiLimit, HGAltHGComment, adjChTest);
      DisconnectSmuxRelay(HF,next_channel,guardRelay); // Need to open SMUX relay 3A on next channel to cleanup Guard test
      prevChannel = channel;
    }
  } // End High Guard Test

  //High Guard Alt Test
  index = 0;
  prevChannel = 16;
  for (pIter = iPins.Begin(); !pIter.End(); pIter++, index++) { // Iterate through each selected iPin
    int chanId((*pIter).GetTesterBusResourceItem().getInstrRelativeId()); // returns ResourceID
    channel =  (*pIter).GetBoardChannel(); 
    unsigned int type = (chanId/16); // 0 = A; 1 = B; 2 = C; 3 = D; 4 = HG/Alt;
    if ((type == 4) && (prevChannel != channel)) { // Check if SMUX Disconnect test has run for given channel already
      if(channel%2 == 0) // loopback to the adjacent channel. 1 to 2, 2 to 1, 3 to 4, 4 to 3, etc.
        next_channel = channel + 1;
      else
        next_channel = channel - 1;
      test_pin = vi1PinsBySlot[index];
      int newTestId = testId + 19; // Accounts for HF/HS tests and HG test
      ConnectSmuxRelay(HF,channel,4); //HG_Alt(Alt) on the HF signal
      ConnectSmuxRelay(HF,next_channel,guardRelay); // Need to close SMUX relay on 3A next channel to test Guard test
      Vi1xCurrentTest(test_pin, newTestId, HGAltAltRelay, HGAltAltCurrentMeasRange, 
                      HGAltAltVForce, HGAltAltExpect, HGAltAltLoLimit, 
                      HGAltAltHiLimit, HGAltAltComment, adjChTest);
      DisconnectSmuxRelay(HF,next_channel,guardRelay); // Need to open SMUX relay on 3A next channel to cleanup Guard test
      DisconnectSmuxRelay(HF,channel,4);
      prevChannel = channel;
    }
  } // End High Guard Alt Test

  OpenAllSmuxRelay(); // Cleanup - Open All Smart Matrix Relays
}

bool Vis16ConnectChk::test()
{
  using namespace UTL;

  int         index;
  int         ch = 0;
  int         prev_ch = 16;
  int         next_ch = 0;
  int         testId;
  double      meas_val;
  csc::UINT32 addr;
  csc::UINT32 next_addr = 0;

  struct setup_t { 
    unsigned int relaySettings;  // FS_link, HF, HS, Guard, LS
    double       vForce;
    double       cMeasRange;
    double       expectMeas;
    double       loLimit;
    double       hiLimit; 
    STI_UNITS    unit;
    std::string  comments;
  } const *setup;

  const setup_t envSetUp[] = { // VIS16
    //  Relay  VForce   MeasRange   Expect     Low        High       Unit      Comment
    //  =====  ======   =========   ========   =========  ========   =====     ==============
    {   0x11,  2.0,       3.0e-3,    1.4e-3,   1.295e-3,  1.505e-3,  U_mA,     "Test HF, Gnd" },
    {   0x1A,  2.6,     300.0e-6,  200.1e-6,   150.0e-6,  250.0e-6,  U_uA,     "Test HS, LS"  },
    {   0x14,  4.54,     30.0e-6,  -20.0e-6,   -25.0e-6,  -15.0e-6,  U_uA,     "Test HG"      },
  };

  const setup_t envSetUpVi1x[] = { // VI1x
    //  Relay  VForce   MeasRange   Expect     Low        High       Unit      Comment
    //  =====  ======   =========   ========   =========  ========   =====     ==============
    {   0x03,  7.0,     300.0e-6,       0.0,   -10.0e-6,  10.0e-6,   U_uA,     "Smart MUX Disconnect" },
    {   0x03,  7.0,       3.0e-3,    1.4e-3,    1.05e-3,  1.75e-3,   U_mA,     "Test HF, Gnd"         },
    {   0x15,  10.0,      3.0e-3,    1.0e-3,    0.75e-3,  1.25e-3,   U_mA,     "Test HS, LS"          },
    {   0x09,  10.0,    301.0e-6, -44.05e-6,  -55.06e-6,-33.04e-6,   U_uA,     "Test HG_Alt (HG)"     },
    {   0x03,  10.0,    301.0e-6, -100.0e-6,   -75.0e-6,  -125e-6,   U_uA,     "Test HG_ALT (Alt)"    },
  };

  utl_IPinML selectedPins = DiagSupportLib::GetTaskConfiguredPins();
  PinML filteredPins = UTL_GetPinMLFromPgid(selectedPins.GetPgid());

  bool isVi1 = false;
  if ( PhxUtils::isPhoenixSystem() ) {
    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int module;
    translator.systemSlot2physicalCageSlot(slot(), module);
    isVi1 = isVi1x();
    if ( !isSim()) {
      if ( isVi1 ) {
        if ( DCVAPI::DiagSupportAPI::rightFingerBoard(PhxUtils::getMainStreet(module), slot(), "LTXC_FB_VI1x") == false ) {
          m_dLog->DLogFailMessage(slot(), 0, 0, "Finger board does not match what the test expects",
                  " LTXC_FB_VI1x (PN 974-1711)");
          return true;
        }
      } else {
        vector<std::string> fbNameList = {"LTXC_PHX_FINGER_VISDPS", "LTXC_FB_VIS16_DPS16"};
        if ( DCVAPI::DiagSupportAPI::rightFingerBoard(PhxUtils::getMainStreet(module), slot(), fbNameList) == false ) {
          m_dLog->DLogFailMessage(slot(), 0, 0, "Finger board does not match what the test expects",
                  " LTXC_PHX_FINGER_VISDPS or LTXC_FB_VIS16_DPS16 (PN 974-1392)");
          return true;
        }
      }
    }
  }

  inst()->resetCalValues(slot(), ALL_VIS16_CH);
  inst()->loadCalValues(slot(), ALL_VIS16_CH);

  inst()->setVForce(sig(), 6, 0); 
  inst()->open(sig(), CSC::DMD::VIS_KELVIN_LINK); 
  inst()->connect(sig()); // inst()->setOGateLow(sig(), On);
              // inst()->setOGateHigh(sig(), On);

  // These are the general settings
  inst()->setMeasMode(sig(), Current);
  inst()->setMeasFilter(sig(), 0.0);
  inst()->setDelay(sig(), 0.0);
  inst()->setSampleFrequency(sig(), 100000);
  inst()->setPeriods(sig(), 3); 

  inst()->setExtMeasTrigger(sig(), T_Soft); 
  inst()->setVIGates(sig(), On, On);

  if ( !isVi1 ) {  // VIS16
SERIAL_CHANNEL_LOOP_BEGIN
    if(prev_ch != ch) // Iterate through each selected iPin
    {
      setChannel(ch);
      testId = 0;
  
      for ( index = 0; index < 3; ++index ) {
        inst()->setSlewRate(sig(ch), Fast);
  
        inst()->setIClamp(sig(ch), envSetUp[index].cMeasRange, envSetUp[index].cMeasRange,
                            (-1.0) * envSetUp[index].cMeasRange);
  
        // HG connect test requires adjacent channel's support
        if ( index == 2 )  {  // HG testing
          if ( (ch % 2) == 0 )
               next_ch = ch + 1;
          else next_ch = ch - 1;
  
          next_addr = OgtSelftestReg + 0x180000 + next_ch * 0x8000;
  
          // Close relays HF and FS_Link
          inst()->writeReg(slot(), next_addr, 0x03, 10.0e-6);
          inst()->linkFS(sig(next_ch));
  
          // Force 0 V and set measure current range to 30 uA
          inst()->setVForce(sig(next_ch), 6, 0);
          inst()->setIClamp(sig(next_ch), envSetUp[index].cMeasRange, envSetUp[index].cMeasRange,
                            (-1.0) * envSetUp[index].cMeasRange);
        } else {
          inst()->setIClamp(sig(ch), envSetUp[index].cMeasRange, envSetUp[index].cMeasRange,
                            (-1.0) * envSetUp[index].cMeasRange);
        }
  
        if ( envSetUp[index].relaySettings & 0x10 ) {
          inst()->linkFS(sig(ch));
        } else {
          inst()->unlinkFS(sig(ch));
        }
  
        addr = OgtSelftestReg + 0x180000 + (ch) * 0x8000;
        inst()->writeReg(slot(), addr,
                   ((envSetUp[index].relaySettings & 0x0F) << 1) | 0x01, 10.0e-6);
  
        // Debug statements
        // csc::UINT32 data;
        // inst()->readReg(slot(), addr, data, 10.0e-6);
        // cout << "addr=" << hex << addr << " data=" << hex << data << endl;
  
        inst()->setVForce(sig(ch), 6, envSetUp[index].vForce);
        PhxUtils::DmdBus_waitMilliSecDly(slot(),1.5);
  
        if ( index != 2 ) {
          meas_val = triggerAndMeasure(sig(ch), 0.0 , 1.0e-3);
        } else {
          // For testing HG case, the measurement is measured from support channel
          meas_val = triggerAndMeasure(sig(next_ch), 0.0 , 1.0e-3);
        }
        if ( isSim())
          meas_val = envSetUp[index].expectMeas;
  
        displayDcDataAbslimit(ch, envSetUp[index].comments, envSetUp[index].unit,
                                meas_val, envSetUp[index].loLimit, envSetUp[index].hiLimit, testId);
        testId += 10;
  
        // Restore states of the channels that have been touched.
        if ( index == 2 ) {
          inst()->writeReg(slot(), next_addr, 0x01, 10.0e-6);
          inst()->setVForce(sig(next_ch), 6, 0);
          inst()->unlinkFS(sig(next_ch));
        }
        inst()->writeReg(slot(), addr, 0x01, 10.0e-6);
        inst()->setVForce(sig(ch), 6, 0);
        inst()->unlinkFS(sig(ch));
      }
      prev_ch = ch;
    }
SERIAL_CHANNEL_LOOP_END
  } else { // isVi1x == true 
    testId = 0;
    //Smart matrix delay validation test
    DelayValidation(slot(), testId);
    //Smart matrix busy validation test
    BusyValidation(slot(), testId + 10);
    //Smart matrix error validation test
    ErrorValidation(slot(), testId + 20);
    CoverLowTest(testId + 30);
    //Smart matrix test
    Vi1xSmartMatrixTest(selectedPins, filteredPins, testId + 40);
  }

  inst()->setVForce(sig(), 6, 0);
  inst()->setVIGates(sig(), Off, Off);
  inst()->close(sig(), CSC::DMD::VIS_KELVIN_LINK);
  inst()->disconnect(sig());

  return true;
}

//***********************************************************************************
// The base class will call the init function to clean up the bad states, there is 
// nothing needed to be done. 
//***********************************************************************************
void Vis16CleanUp::registerTask()
{
} 

void Vis16CleanUp::initTestName()
{
  setTestName("Clean Up Test");
}

bool Vis16CleanUp::test()
{
    int ch = 0;
    SERIAL_CHANNEL_LOOP_BEGIN
    setChannel(ch);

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
    SERIAL_CHANNEL_LOOP_END

    if (isVi1x())
    {
        cleanUpSmuxRelay(slot());
    }

    m_dlog->DLogPassMessage(slot(), 0, 0, "Clean up is done.", "");

  return true;
}
