//Linux Style EOL
/***************************************************************************************
 **	 _    _ _______      _______    _____      _ _ _               _   _
 **	| |  | |  __ \ \    / /_   _|  / ____|    | (_) |             | | (_)
 **	| |__| | |  | \ \  / /  | |   | |     __ _| |_| |__  _ __ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |   | |    / _` | | | '_ \| '__/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_  | |___| (_| | | | |_) | | | (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|  \_____\__,_|_|_|_.__/|_|  \__,_|\__|_|\___/|_| |_|
 **
 **
 **	FILE:		CSHDVICalInfo.h
 **	DESCRIPTION:	Declaration of HDVI Calibration
 **	COPYRIGHTS:	(c)2008 www.salland.com
 **
 ***************************************************************************************/

/* Revision History
 *
 * Aug 25th 2008, NAC: Created
 *
 * Revision: $Rev: 844 $
 * End revision history */

#define WRITE_BOARD(x,y) inst()->writeReg(slot(),x,y)
#define READ(x,y) inst()->readReg(slot(),x,y)
#define WRITE(x,y) inst()->writeReg(slot(),x,y)

#include "CSCHDVICalInfo.h"

#include "manager/TesterBusIf.h"
#include "manager/InstrumentTable.h"

#include "PhxUtils.h"

 //version stuff
#define __CSCHDVIVERSION "$Rev: 666 $"

extern DiagRegistry localRegistry[];

std::string CSHDVICalInfo::getBuildDate()
{
  return __DATE__;
}

std::string CSHDVICalInfo::getBuildTime()
{
  return __TIME__;
}

csc::UINT32 CSHDVICalInfo::getVersion()
{
  std::string strrev = __CSCHDVIVERSION;
  strrev = strrev.substr(5);
  return atol(strrev.c_str());
}

bool CSHDVICalInfo::saveCalDataToFile(const std::string & calFile, const std::string & serialNum)
{
  FILE *fp;
  csc::UINT32 ulBaseAddr(0);
  csc::UINT32 ulReadValue(0);
  csc::UINT32 ulHexCalPos(0);

  // log calibration status
  signed int status = 0;
  time_t rawtime;
  FlashReadCalStatusValue(status, rawtime);

  newMsg();
  msg() << "Calibration status   : ";
  if(status == 0) {
    msg() << "CALIBRATED";
    m_dlog->DLogTestMessage(1, msg().str().c_str() );
  } else {
    msg() << "NOT CALIBRATED";
    m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), msg().str().c_str() );
    setFail();
    return false;
  }

  struct tm tmBuf;
  char buffer[80];
  strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", localtime_r(&rawtime, &tmBuf));
  newMsg();
  msg() << "Calibration timestamp: " << buffer;
  m_dlog->DLogTestMessage(1, msg().str().c_str() );

  fp = fopen(calFile.c_str(),"w+t");

  if(!fp) { // check if opened
    setAbort();
    newMsg();
    msg() << "Failed to open file: " << calFile << " , Aborting!";
    m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), msg().str().c_str() );
    return false;
  }

  // add serial to the file
  newMsg();
  msg() << "Saving Serial Number...";
  m_dlog->DLogTestMessage(1, msg().str().c_str() );
  if(!serialNum.empty()) {
    fprintf(fp, "SN %s\r\n", serialNum.c_str());
  } else {
    fprintf(fp, "SN INVALID\r\n");
  }

  // save PAS data
  newMsg();
  msg() << "Saving PAS Data...";
  m_dlog->DLogTestMessage(1, msg().str().c_str() );

  fprintf(fp, "PS ");
  csc::UINT32 offset_c, gain_c, offset_f, gain_f;
  READ(CSCHDVI_PAS_A_OffsetCourse_3V , offset_c);
  READ(CSCHDVI_PAS_A_OffsetFine_3V , offset_f);
  READ(CSCHDVI_PAS_A_GainCourse_3V , gain_c);
  READ(CSCHDVI_PAS_A_GainFine_3V , gain_f);
  fprintf(fp, "%.4X %.4X %.4X %.4X ", offset_c, offset_f, gain_c, gain_f);
  READ(CSCHDVI_PAS_A_OffsetCourse_6V , offset_c);
  READ(CSCHDVI_PAS_A_OffsetFine_6V , offset_f);
  READ(CSCHDVI_PAS_A_GainCourse_6V , gain_c);
  READ(CSCHDVI_PAS_A_GainFine_6V , gain_f);
  fprintf(fp, "%.4X %.4X %.4X %.4X ", offset_c, offset_f, gain_c, gain_f);
  READ(CSCHDVI_PAS_B_OffsetCourse_3V , offset_c);
  READ(CSCHDVI_PAS_B_OffsetFine_3V , offset_f);
  READ(CSCHDVI_PAS_B_GainCourse_3V , gain_c);
  READ(CSCHDVI_PAS_B_GainFine_3V , gain_f);
  fprintf(fp, "%.4X %.4X %.4X %.4X ", offset_c, offset_f, gain_c, gain_f);
  READ(CSCHDVI_PAS_B_OffsetCourse_6V , offset_c);
  READ(CSCHDVI_PAS_B_OffsetFine_6V , offset_f);
  READ(CSCHDVI_PAS_B_GainCourse_6V , gain_c);
  READ(CSCHDVI_PAS_B_GainFine_6V , gain_f);
  fprintf(fp, "%.4X %.4X %.4X %.4X\r\n", offset_c, offset_f, gain_c, gain_f);

  // save channel data
  waitForHdviReady();
  // select right block in flash
  WRITE_BOARD(REG_MEM_BANK_SELECT, 0x0);
  waitForHdviReady();

  for(int index(0); index < HDVI_NUM_CHANNELS; ++index) {
    newMsg();
    msg() << "Saving data for channel: " << index;
    m_dlog->DLogTestMessage(1, msg().str().c_str() );
    // calculate right memory position
    fprintf(fp, "%.2d ", index);
    for(ulHexCalPos = 0x0; ulHexCalPos < HDVI_CHANNELCALSIZE ; ulHexCalPos+=4) {
      ulBaseAddr = 0xA00000 |(index<<10) | ulHexCalPos; // create address of flash memory position
      waitForHdviReady();
      READ(ulBaseAddr ,ulReadValue);
      fprintf(fp, "%.4X ", ulReadValue);
      waitForHdviReady();
    }
    fprintf(fp, "\r\n");
  }

  // save status data
  // select right block in flash
  waitForHdviReady();
  WRITE_BOARD(REG_MEM_BANK_SELECT, 0x1);
  waitForHdviReady();

  // calculate right memory position
  newMsg();
  msg() << "Saving Status Data...";
  m_dlog->DLogTestMessage(1, msg().str().c_str() );
  fprintf(fp, "ST ");
  for(ulHexCalPos = 0x0; ulHexCalPos < HDVI_CHANNELCALSIZE ; ulHexCalPos+=4) {
    ulBaseAddr = 0xA00000 | ulHexCalPos; // create address of flash memory position
    waitForHdviReady();
    READ(ulBaseAddr ,ulReadValue);
    fprintf(fp, "%.4X ", ulReadValue);
    waitForHdviReady();
  }
  fprintf(fp, "\r\n");
  fclose(fp);

  // reset the message
  newMsg();

  return true;
}

bool CSHDVICalInfo::loadCalDataFromFile(const std::string & calFile, const std::string & serialNum)
{
  csc::UINT32 ulBaseAddr(0);
  csc::UINT32 ulReadValue(0);
  csc::UINT32 ulHexCalPos(0);
  FILE *fp;
  char serialnr[MaxLen];

  newMsg();
  msg() << "Searching calibration file: " << calFile;
  m_dlog->DLogTestMessage(1, msg().str().c_str() );

  fp = fopen(calFile.c_str(), "r+t");
  if (!fp) { // check if opened
    setAbort();
    newMsg();
    msg() << "Failed to open file: " << calFile << " , Aborting!";
    m_dlog->DLogFailMessage(slot(), 1, 0, getCurrentTaskName(), msg().str().c_str() );
    return false;
  }

  newMsg();
  msg() << "File found";
  m_dlog->DLogTestMessage(1, msg().str().c_str() );

  // add serial to the file
  fscanf(fp, "SN %255s\r\n", &serialnr[0]);

  if(0 != serialNum.compare(serialnr))
  {
    newMsg();
    msg() << "Serial Numbers do not match between file and hardware!!";
    m_dlog->DLogTestMessage(1, msg().str().c_str() );
  }

  // load PAS info
  newMsg();
  msg() << "Loading PAS Data...";
  m_dlog->DLogTestMessage(1, msg().str().c_str() );

  csc::UINT32 offset_c, offset_f, gain_c, gain_f;
  fscanf(fp, "PS ");
  fscanf(fp, "%X %X %X %X ", &offset_c, &offset_f, &gain_c, &gain_f);
  EEPROMWritePASHexCalFactor(0, PAS_VR0, offset_c, offset_f, gain_c, gain_f);
  fscanf(fp, "%X %X %X %X ", &offset_c, &offset_f, &gain_c, &gain_f);
  EEPROMWritePASHexCalFactor(0, PAS_VR1, offset_c, offset_f, gain_c, gain_f);
  fscanf(fp, "%X %X %X %X ", &offset_c, &offset_f, &gain_c, &gain_f);
  EEPROMWritePASHexCalFactor(1, PAS_VR0, offset_c, offset_f, gain_c, gain_f);
  fscanf(fp, "%X %X %X %X ", &offset_c, &offset_f, &gain_c, &gain_f);
  EEPROMWritePASHexCalFactor(1, PAS_VR1, offset_c, offset_f, gain_c, gain_f);
  fscanf(fp, "\r\n");

  // erase blocks in flash
  newMsg();
  msg() << "Erasing FLASH...";
  m_dlog->DLogTestMessage(1, msg().str().c_str() );
  EraseFlash(0);
  waitForHdviReady();
  EraseFlash(1);
  waitForHdviReady();

  // write channel data
  WRITE_BOARD(REG_MEM_BANK_SELECT, 0x0);
  PhxUtils::DmdBus_waitMilliSecDly(slot(), 1000);
  {
    csc::UINT32 status;
    signed int iTimeout = 5000;
    READ(0x800014, status);
    while(((status & 0x1) != 0x0)&&(iTimeout>0))
    {
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
      iTimeout--;
      READ(0x800014, status);
    }
  }
  waitForHdviReady();

  for(int index(0); index < HDVI_NUM_CHANNELS; ++index)
  {
    newMsg();
    msg() << "Loading data for channel: " << dec << index;
    m_dlog->DLogTestMessage(1, msg().str().c_str() );
    // calculate right memory position
    int ch;
    fscanf(fp, "%d ", &ch);
    for(ulHexCalPos = 0x0; ulHexCalPos < HDVI_CHANNELCALSIZE ; ulHexCalPos+=4)
    {
      ulBaseAddr = 0xA00000 |(index<<10) | ulHexCalPos; // create address of flash memory position
      waitForHdviReady();
      fscanf(fp, "%X ", &ulReadValue);
      WRITE_BOARD(ulBaseAddr ,ulReadValue);

      {
        csc::UINT32 status;
        signed int iTimeout = 5000;
        READ(0x800014, status);
        while(((status & 0x1) != 0x0)&&(iTimeout>0))
        {
          PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
          iTimeout--;
          READ(0x800014, status);
        }
      }

      waitForHdviReady();
      csc::UINT32 verifyval;
      READ(ulBaseAddr ,verifyval);
      if(ulReadValue != verifyval)
      {
        ReportMsrmntResult(keTR_FAILED);
      }
      else
      {
        ReportMsrmntResult(keTR_PASSED);
      }
      waitForHdviReady();
    }
    fscanf(fp, "\r\n");
  }

  newMsg();
  msg() << "Loading status...";
  m_dlog->DLogTestMessage(1, msg().str().c_str() );
  fscanf(fp, "ST ");
  waitForHdviReady();
  WRITE_BOARD(REG_MEM_BANK_SELECT, 0x1);
  PhxUtils::DmdBus_waitMilliSecDly(slot(), 1000);
  {
    csc::UINT32 status;
    signed int iTimeout = 5000;
    READ(0x800014, status);
    while(((status & 0x1) != 0x0)&&(iTimeout>0))
    {
      PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
      iTimeout--;
      READ(0x800014, status);
    }
  }
  waitForHdviReady();

  for(ulHexCalPos = 0x0; ulHexCalPos < HDVI_CHANNELCALSIZE ; ulHexCalPos+=4)
  {
    ulBaseAddr = 0xA00000 | ulHexCalPos; // create address of flash memory position
    waitForHdviReady();
    fscanf(fp, "%X ", &ulReadValue);
    WRITE_BOARD(ulBaseAddr ,ulReadValue);
    {
      csc::UINT32 status;
      signed int iTimeout = 5000;
      READ(0x800014, status);
      while(((status & 0x1) != 0x0)&&(iTimeout>0))
      {
        PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
        iTimeout--;
        READ(0x800014, status);
      }
    }

    waitForHdviReady();
    csc::UINT32 verifyval;
    READ(ulBaseAddr ,verifyval);
    if(ulReadValue != verifyval)
    {
      ReportMsrmntResult(keTR_FAILED);
    }
    else
    {
      ReportMsrmntResult(keTR_PASSED);
    }
    waitForHdviReady();
  }
  fscanf(fp, "\r\n");
  fclose(fp);

  // reset the message
  newMsg();

  return true;
}

void CSHDVIDumpCalibrationSet::UpdateCharParams()
{
}

bool CSHDVIDumpCalibrationSet::test()
{
  bool status(true);
  char DumpFileName[MaxLen];

  const char *testName = "Dump Calibration to file";
  m_dlog->useRegistry(localRegistry);
  setCurrentTaskName(testName);
  m_dlog->DLogTestTitle(testName);

  LTXC::Core::TesterBusIf testerBusIf; 
  std::string serialNum(""); 
  LTXC::Core::InstrumentId const &instID = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot())->getId();
  serialNum = instID.serialNum(); 

  if(serialNum.empty())
  {
    newMsg();
    msg() << "Serial Number Invalid!!";
    m_dlog->DLogTestMessage(1, msg().str().c_str() );

    snprintf(DumpFileName, MaxLen, "%s/%s_SLOT%d%s","/tmp",CALDATAFILENAME,slot(),CALDATADUMPEXT);
  } else {
    // try to load calibration factors from file
    snprintf(DumpFileName, MaxLen, "%s/%s_SN%s%s","/tmp",CALDATAFILENAME,serialNum.c_str(),CALDATADUMPEXT);
  }

  newMsg();
  msg() << "Using calibration file: " << DumpFileName;
  m_dlog->DLogTestMessage(1, msg().str().c_str() );

  status = saveCalDataToFile(DumpFileName, serialNum);

  if (status)
    m_dlog->DLogPassMessage(slot(), 0, 0, "Calibration set dumped to file", "");
  else
    m_dlog->DLogFailMessage(slot(), 0, 0, "Calibration set dumped to file", "");

  return status;
}

void CSHDVILoadCalibrationSet::UpdateCharParams()
{
}

bool CSHDVILoadCalibrationSet::test()
{
  bool status(true);
  char LoadFileName[MaxLen];
  
  const char *testName = "Load Calibration from file";
  m_dlog->useRegistry(localRegistry);
  setCurrentTaskName(testName);
  m_dlog->DLogTestTitle(testName);

  LTXC::Core::TesterBusIf testerBusIf; 
  std::string serialNum(""); 
  LTXC::Core::InstrumentId const &instID = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot())->getId();
  serialNum = instID.serialNum(); 
  
  // try to load calibration factors from file
  if(0 < serialNum.size())
  {
    snprintf(LoadFileName, MaxLen, "%s/%s_SN%s%s","/tmp",CALDATAFILENAME,serialNum.c_str(),CALDATADUMPEXT);
  }
  else
  {
    snprintf(LoadFileName, MaxLen, "%s/%s_SLOT%d%s","/tmp",CALDATAFILENAME,slot(),CALDATADUMPEXT);

    newMsg();
    msg() << "Serial Number Invalid!!";
    m_dlog->DLogTestMessage(1, msg().str().c_str() );
    status = false;
  }

  if (status)
    status &= loadCalDataFromFile(LoadFileName, serialNum);

  if (status) {
    m_dlog->DLogPassMessage(slot(), 0, 0, "Calibration set load from file", "");
  } else {
    m_dlog->DLogFailMessage(slot(), 0, 0, "Calibration set load from file", "");
  }

  return status;
}

void CSHDVICalibrationStatus::UpdateCharParams()
{
}

bool CSHDVICalibrationStatus::test()
{
  // log calibration status
  signed int status = 0;
  time_t rawtime;
  FlashReadCalStatusValue(status, rawtime);
  
  LTXC::Core::TesterBusIf testerBusIf; 
  std::string serialNum(""); 
  LTXC::Core::InstrumentId const &instID = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot())->getId();
  serialNum = instID.serialNum(); 

  const char *testName = "Calibration Status";
  m_dlog->useRegistry(localRegistry);
  setCurrentTaskName(testName);
  m_dlog->DLogTestTitle(testName);

  newMsg();
  msg() << "Board serial number  : " << serialNum.c_str();
  m_dlog->DLogTestMessage(1, msg().str().c_str() );

  newMsg();
  msg() << "Calibration status   : ";
  if(status == 0)
  {
    msg() << "CALIBRATED";
    m_dlog->DLogPassMessage(slot(), 0, 0, getCurrentTaskName(), msg().str().c_str() );
  }
  else
  {
    msg() << "NOT CALIBRATED";
    m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), msg().str().c_str() );
    return 0;
  }

  char buffer[80];
  struct tm tmBuf;
  strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", localtime_r(&rawtime, &tmBuf));
  newMsg();
  msg() << "Calibration timestamp: " << buffer;
  m_dlog->DLogTestMessage(1, msg().str().c_str() );

  return true;
}

// the following methods are for storing and restoring data from to the EEPROM

bool CSHDVIStoreCalibrationData::test()
{
  bool status(true);
  const char* taskName = "Store HDVI EEPROM CAL Data";
  m_dlog->useRegistry(localRegistry);
  setCurrentTaskName(taskName);
  m_dlog->DLogTestTitle(taskName);
  int result = keTR_PASSED ;
  char calFile[512];
  std::string serialNumber;
  int global_slot = slot();
  DiagSupportLib::SetSlotNumber(global_slot);

  using namespace LTXC;
  using namespace LTXC::Core;
  using namespace Core;
  LTXC::Core::TesterBusIf  tbus;
  LTXC::Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(global_slot));
  if (instr)
    serialNumber = instr->getId().serialNum();

  if(serialNumber.empty())
  {
    newMsg();
    msg() << "Serial Number Invalid!!";
    m_dlog->DLogTestMessage(1, msg().str().c_str() );
  }

  int testerMode = CSCTesterMode::getInstance()->getTesterMode();
  if (testerMode == csc::keOffline || testerMode == csc::keSimulation) {
    char *tester_name;
    tester_name = getenv("LTX_TESTER");
    snprintf(calFile, 512, "/opt/ltx/testers/%s/calfiles/HDVI_Cal_Slot_%d_SN_%s.txt", tester_name, global_slot, serialNumber.c_str());
  }
  else
  {
    snprintf(calFile, 512, "/opt/ltx_nic/calfiles/HDVI_Cal_Slot_%d_SN_%s.txt", global_slot, serialNumber.c_str());
  }

  m_dlog->DLogTestMessage(1, "Store EEPROM Cal data to file %s for slot %d", calFile, global_slot);

  status = saveCalDataToFile(calFile, serialNumber);

  if (status)
    m_dlog->DLogPassMessage(global_slot, 0, 0, getCurrentTaskName(), "Store data from EEPROM");
  else
    m_dlog->DLogFailMessage(global_slot, 0, 0, getCurrentTaskName(), "Store data from EEPROM");

  return status;
}

bool CSHDVIRestoreCalibrationData::test()
{
  bool status(true);
  const char* taskName = "Restore HDVI EEPROM CAL Data";
  m_dlog->useRegistry(localRegistry);
  setCurrentTaskName(taskName);
  m_dlog->DLogTestTitle(taskName);
  int result = keTR_PASSED ;
  char calFile[512];
  std::string serialNumber("");
  int global_slot = slot();
  DiagSupportLib::SetSlotNumber(global_slot);
  char *tester_name;

  using namespace LTXC;
  using namespace LTXC::Core;
  using namespace Core;
  LTXC::Core::TesterBusIf  tbus;
  tester_name = getenv("LTX_TESTER");

  LTXC::Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(global_slot));
  if (instr)
    serialNumber = instr->getId().serialNum();
  int testerMode = CSCTesterMode::getInstance()->getTesterMode();
  if (testerMode == csc::keOffline || testerMode == csc::keSimulation){
    snprintf(calFile, 512, "/opt/ltx/testers/%s/calfiles/HDVI_Cal_Slot_%d_SN_%s.txt", tester_name, global_slot, serialNumber.c_str());
  }
  else
  {
    snprintf(calFile, 512, "/opt/ltx_nic/calfiles/HDVI_Cal_Slot_%d_SN_%s.txt", global_slot, serialNumber.c_str());
  }

  m_dlog->DLogTestMessage(1, "Restore EEPROM Cal data from file %s for slot %d", calFile, global_slot);

  status &= loadCalDataFromFile(calFile, serialNumber);

  if (status)
    m_dlog->DLogPassMessage(global_slot, 0, 0, getCurrentTaskName(), "Restore data to EEPROM");
  else
    m_dlog->DLogFailMessage(global_slot, 0, 0, getCurrentTaskName(), "Restore data to EEPROM");

  return status;
}
