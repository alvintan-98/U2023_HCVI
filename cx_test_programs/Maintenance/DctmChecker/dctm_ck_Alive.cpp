
//-----------------------------------------------------------------------------
//
//  Module : dctm_ck_Alive.cxx
//  Purpose: Alive Tests for dctm_ck class
//
//-----------------------------------------------------------------------------

// IMPORT LIBRARIES ************************************************************

#include "XDB/Phoenix/derived/registers/DCTM.h"
#include "dctm_ck.h" 
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
#include "PhxXAdapterUtils.h"
#include "testerbus/manager/ThreadInfo.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "diags/x_series/dctm/test_methods/DCTM_ds1621.h"

using namespace DCV;

using namespace LTXC;
extern bool g_sysPhx;

//------------------------------------------------------------------------------
// Method: 			Alive_BoardID
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------

bool dctm_ck::Alive_BoardID()
{
  DiagCriteriaFlt dlogF;
//  bool dlgBool=true;
  EV_String descriptionString = "";  
  bool rtnBool;
  unsigned short board_id;

  if (HasUserRequestedReset() == true)
    return 0;

  rtnBool = true;
  pDlog -> DefineTest((char *) "Alive_BoardID", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");

  if (IsUserSelectedTest() == true)
  {
    pDlog -> DataLogTestTitle();
	//if(!g_sysPhx) {
    	pDlog -> DefineParameter("A_DCBID", 0, 1123, "", between, 1123, 1123, "DCTM Board ID", "");
	//} else {
    //	pDlog -> DefineParameter("A_DCBID", 0, 1571, "", between, 1571, 1571, "DCTM Board ID", "");
	//}
    pDctmDriver -> GetDCBoardID(Test_SlotNum, &board_id);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(board_id, DecimalFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
    pDlog -> BreakWhenSelected("DCTM Board ID = %i", board_id );

    if (actm_present == 1)
    {
      pDlog -> DefineTest((char *) "Alive_BoardID", (char *) "912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
      pDlog -> DefineParameter("A_ACBID", 0, 1166, "", between, 1166, 1166, "ACTM Board ID", "");
      pDctmDriver -> GetACBoardID(Test_SlotNum, &board_id);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(board_id, DecimalFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
      pDlog -> BreakWhenSelected("ACTM Board ID = %i", board_id );
    }

    pDlog->DataLogTestEnd(rtnBool);
  } // end if(IsUserSelectedTest())

  return(rtnBool);
} // dctm_ck::Alive_BoardID() */

//------------------------------------------------------------------------------
// Method: 			Alive_EEProm
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------

bool dctm_ck::Alive_EEProm()
{
  bool rtnBool;
  StiFlashHeader eeprom;
  //const char *eepromString;
  EV_String eepromString="";
  EV_String eepromStringSuffix="";
  char loggerString[32];
  int result;

  if (HasUserRequestedReset() == true)
    return 0;

  rtnBool = true;
  pDlog -> DefineTest((char *) "Alive_EEProm", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");

  if (IsUserSelectedTest() == true)
  {
    DctmBaseLineNumber = pDctmBoard->GetBaseline();

    // Report the BoardBaseLineNum to the testtool
    BoardBaseLineNum = (int)DctmBaseLineNumber;
const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(Test_SlotNum));
const Core::InstrumentId &instrId(instr->getId());



	pDlog -> DataLogTestTitle();
if (!g_sysPhx) {        
	pDlog -> DefineParameter("A_DCEES", 0, 0, "", between, 0, 0, "DCTM EEPROM Read Status, 0 = Pass, 1 = Fail!", "");
	result = pDctmDriver -> ReadEEPromHeader(Test_SlotNum, eeprom);
	rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(result, DecimalFormat);
	pDlog -> BreakWhenSelected("DCTM EEPROM Read Status, 0 = Pass, 1 = Fail!");
}


if (!g_sysPhx) {        
	eepromString = eeprom.GetPartNumber();
	snprintf( loggerString, sizeof(loggerString), "DCTM Part #: %s", eepromString.getSafeString());
	pDlog -> DefineParameter("A_DCEEPN", 0, 1, "", between, 1, 1, &loggerString[0], "");
	result = eepromString.found("974-1123");  // find string 974-1123 in eepromString start at default index 0
} else {
	eepromString = instrId.partNum().c_str();
	snprintf( loggerString, sizeof(loggerString), "DCTM Part #: %s", eepromString.getSafeString());
	pDlog -> DefineParameter("A_DCEEPN", 0, 1, "", between, 1, 1, &loggerString[0], "");
	result = eepromString.found("979-1571");  // find string 974-1123 in eepromString start at default index 0
	if (!result) {
//TODO 
		result = eepromString.found("974-1571");  // find string 974-1123 in eepromString start at default index 0
	}
}
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(result, DecimalFormat);
    pDlog -> BreakWhenSelected(loggerString);
    DctmPartNumberString = eepromString.getSafeString();

    if (!g_sysPhx) { 
	    eepromString = eeprom.GetBoardVersion();
	    DctmBoardVersionNumber = atoi(eepromString.getSafeString());
	    snprintf( loggerString, sizeof(loggerString), "DCTM Board Version: %s", eepromString.getSafeString());
    }else {
	    eepromString = instrId.variationId().c_str();
	    DctmBoardVersionNumber = atoi(eepromString.getSafeString());
	    snprintf( loggerString, sizeof(loggerString), "DCTM Board Version: %s", eepromString.getSafeString());
    }
    pDlog -> DefineParameter("A_DCEEBV", 0, 0, "", between, 0, 99, &loggerString[0], "");
  //  rtnBool &= pDlog -> DataLogParameterAndBreakOnFail((int) DctmBoardVersionNumber, DecimalFormat);
    pDlog -> BreakWhenSelected(loggerString);
    DctmBoardVersionString = eepromString.getSafeString();


    if (!g_sysPhx) { 
	    eepromString = eeprom.GetBoardRevision();
	    snprintf( loggerString, sizeof(loggerString), "DCTM Board Revision: %s", eepromString.getSafeString());
	    pDlog -> DefineParameter("A_DCEEBR", 0, 0, "", between, 0, 0, &loggerString[0], "");
    } else {
	    eepromString = instrId.revisionId().c_str();
	    snprintf( loggerString, sizeof(loggerString), "DCTM Board Revision: %s", eepromString.getSafeString());
	    pDlog -> DefineParameter("A_DCEEBR", 0, 0, "", between, 0, 0, &loggerString[0], "");
    }
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(0, DecimalFormat);
    pDlog -> BreakWhenSelected(loggerString);
    DctmBoardRevisionString = eepromString.getSafeString();
    DctmBoardVersionRevisionString = DctmBoardVersionString + DctmBoardRevisionString;
 
   if (!g_sysPhx) { 
    eepromString = eeprom.GetSerialNumber();
    snprintf( loggerString, sizeof(loggerString), "DCTM Serial Number: %s", eepromString.getSafeString());
    pDlog -> DefineParameter("A_DCEESN", 0, 0, "", between, 0, 0, &loggerString[0], "");
}else {
    eepromString = instrId.serialNum().c_str();
    snprintf( loggerString, sizeof(loggerString), "DCTM Serial Number: %s", eepromString.getSafeString());
    pDlog -> DefineParameter("A_DCEESN", 0, 0, "", between, 0, 0, &loggerString[0], "");
}
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(0, DecimalFormat);
    pDlog -> BreakWhenSelected(loggerString);
    DctmBoardSerialNumber = atoi( eepromString.getSafeString() );
    DctmBoardSerialNumberString = eepromString.getSafeString();

    if (actm_present == 1)
    {
      if(g_sysPhx)
          pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) 0x109,(unsigned short) 0x5);
      pDlog -> DefineTest((char *) "Alive_EEProm", (char *) "912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
      pDlog -> DefineParameter("A_ACEES", 0, 0, "", between, 0, 0, "ACTM EEPROM Read Status, 0 = Pass, 1 = Fail!", "");
      result = pDctmDriver -> ReadEEPromHeader(Test_SlotNum, eeprom, 0x101);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(result, DecimalFormat);
      pDlog -> BreakWhenSelected("ACTM EEPROM Read Status, 0 = Pass, 1 = Fail!");

      eepromString = eeprom.GetPartNumber();
      snprintf( loggerString, sizeof(loggerString), "ACTM Part #: %s", eepromString.getSafeString());
      pDlog -> DefineParameter("A_ACEEPN", 0, 1, "", between, 1, 1, &loggerString[0], "");
      result = eepromString.found("1166",4);  // find string 1166 in eepromString start at index 4
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(result, DecimalFormat);
      pDlog -> BreakWhenSelected(loggerString);
      ActmPartNumberString = eepromString.getSafeString();

      eepromString = eeprom.GetBoardVersion();
      result = atoi(eepromString.getSafeString());
      snprintf( loggerString, sizeof(loggerString), "ACTM Board Version: %s", eepromString.getSafeString());
      pDlog -> DefineParameter("A_ACEEBV", 0, 1, "", between, 1, 99, &loggerString[0], "");
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(result, DecimalFormat);
      pDlog -> BreakWhenSelected(loggerString);
      ActmBoardVersionNumber = result;
      ActmBoardVersionString = eepromString.getSafeString();

      eepromString = eeprom.GetBoardRevision();
      snprintf( loggerString, sizeof(loggerString), "ACTM Board Revision: %s", eepromString.getSafeString());
      pDlog -> DefineParameter("A_ACEEBR", 0, 0, "", between, 0, 0, &loggerString[0], "");
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(0, DecimalFormat);
      pDlog -> BreakWhenSelected(loggerString);
      ActmBoardRevisionString = eepromString.getSafeString();
      ActmBoardVersionRevisionString = ActmBoardVersionString + ActmBoardRevisionString;

      eepromString = eeprom.GetSerialNumber();
      snprintf( loggerString, sizeof(loggerString), "ACTM Serial Number: %s", eepromString.getSafeString());
      pDlog -> DefineParameter("A_ACEESN", 0, 0, "", between, 0, 0, &loggerString[0], "");
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(0, DecimalFormat);
      pDlog -> BreakWhenSelected(loggerString);
      ActmBoardSerialNumber = atoi( eepromString.getSafeString() );
      ActmBoardSerialNumberString = eepromString.getSafeString();
    }

    pDlog -> DataLogTestEnd(rtnBool);
  } // end if(IsUserSelectedTest())

  return(rtnBool);
} // dctm_ck::Alive_EEProm() */

//------------------------------------------------------------------------------
// Method: 			Alive_FPGA
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------

bool dctm_ck::Alive_FPGA()
{
  bool rtnBool;
  unsigned short fpga_revision;

  if (HasUserRequestedReset() == true)
    return 0;

  rtnBool = true;
  pDlog -> DefineTest((char *) "Alive_FPGA", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");

  if (IsUserSelectedTest() == true)
  {
    pDlog -> DataLogTestTitle();


    if (DctmBoardVersionNumber < 2){
	    if (!g_sysPhx)
		    pDlog -> DefineParameter("A_DCFPGA", 0, 40, "", between, 34, 99, "DCTM FPGA Revision", "");
	    else
		    pDlog -> DefineParameter("A_DCFPGA", 0, 143, "", between, 143, 255, "DCTM FPGA Revision", "");


    }else{
	    pDlog -> DefineParameter("A_DCFPGA", 0, 143, "", between, 143, 255, "DCTM FPGA Revision", "");
    }
    pDctmDriver -> GetDCFPGARevision(Test_SlotNum, &fpga_revision);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(fpga_revision, DecimalFormat);
    pDlog -> BreakWhenSelected("DCTM FPGA Revision" );

    if (actm_present == 1)
    {
      pDlog -> DefineTest((char *) "Alive_FPGA", (char *) "912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
      pDlog -> DefineParameter("A_ACFPGA", 0, 22, "", between, 22, 99, "ACTM FPGA Revision", "");
      pDctmDriver -> GetACFPGARevision(Test_SlotNum, &fpga_revision);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(fpga_revision, DecimalFormat);
      pDlog -> BreakWhenSelected("ACTM FPGA Revision" );
    }
	if(g_sysPhx)
	{
		std::ostringstream resName;
		resName << "Slot" << Test_SlotNum << "_Matrix";
		Core::Resource rsrc(resName.str());

		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
		Core::HWContext::ResourcePusher rPusher(hwc,rsrc);
		Core::Register &reg(hwc.getRegister());

		reg.setResource(rsrc);
		fpga_revision = reg.read(PHX_DCTM::SPIBUS::SMTX::FPGA_REV);
		pDlog -> DefineTest((char *) "Alive_FPGA", (char *) "912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
		pDlog -> DefineParameter("MTXFPGA", 0, 1, "", between, 1, 99, "MATRIX FPGA Revision", "");
		rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(fpga_revision, DecimalFormat);


	}
    pDlog->DataLogTestEnd(rtnBool);
  } // end if(IsUserSelectedTest())

  return(rtnBool);
} // dctm_ck::Alive_FPGA() */

//------------------------------------------------------------------------------
// Method: 			Alive_Temperature
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------

bool dctm_ck::Alive_Temperature()
{
  double temperature = 999.0;
  double temperature1 = 999.0;  
  bool rtnBool;

  if (HasUserRequestedReset() == true)
    return 0;

  rtnBool = true;
  pDlog -> DefineTest((char *) "Alive_Temperature",  (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");

  if (IsUserSelectedTest() == true)
  {
    pDlog -> DataLogTestTitle();
    pDlog -> DefineParameter("A_DCTBD", 0, 30.0, "C", between, 10.0, 80.0, "DCTM DS1621 Temperature", "");
    temperature = pDctmDriver -> ReadTemperature(Test_SlotNum);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(temperature, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);

    pDlog -> DefineParameter("A_DCTTM", 0, 30.0, "C", between, 5.0, 120.0, "DCTM THMD Temperature", "");
    pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_THMD_TEMP, &temperature);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(temperature, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);
 
    pDlog -> DefineParameter("A_DCAT", 0, 30.0, "C", between, 10.0, 80.0, "Accurate Temperature from DCTM DS1621", "");
    temperature = DCTMReadAccurateTemperature(Test_SlotNum, 1, 1);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(temperature, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);

		

	if (g_sysPhx)
	{
		LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
		std::ostringstream slotName;
		// Compose slot # as a string, to identify the resource (board) we want to
		// talk to via the TesterBus library.
		slotName << "Slot" << Test_SlotNum;
		const LTXC::Core::Resource       rsrc(slotName.str());
		LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);
		LTXC::Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
		if (!iBase) {
			std::cerr << "Can't get InstrumentBase, file " <<
				__FILE__ << ", line " << __LINE__ << std::endl;
		}

		LTXC::Core::Instrument &instr(iBase->getInstrument());

		bool sensor = false;   // true = sensor 1 (hot), false = sensor 0 (cold)
		LTXC::Core::InstrumentBusSM &bus = instr.getBus();
		temperature = bus.getTemp(hwc, sensor);
		sensor = true; // sensor 1
		temperature1 = bus.getTemp(hwc, sensor);

		pDlog -> DefineParameter("CPIX_OUTPUT", 0, 30.0, "C", between, 10.0, 80.0, "DCTM board output temperature sensor", "");
		rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(temperature, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);

		pDlog -> DefineParameter("CPIX_INTPUT", 0, 30.0, "C", between, 10.0, 80.0, "DCTM board input temperature sensor", "");
		rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(temperature1, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);
	}

    pDlog -> BreakWhenSelected("Alive Temperature");
    pDlog -> DataLogTestEnd(rtnBool);
  } // end if( IsUserSelectedTest() )

  return(rtnBool);
} // dctm_ck::Alive_Temperature() */

//------------------------------------------------------------------------------
// Method: 			Alive_Registers
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
unsigned short testSmartMatrixRegByPath(int slotNum, int chanNum, const char* path)
{
	std::ostringstream resName;
	unsigned short readData;
	resName << "Slot" << slotNum << ".MtxHw_C" << chanNum << "_" << path;

	Core::Resource rsrc(resName.str());
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc,rsrc);
	Core::Register &reg(hwc.getRegister());

	reg.setResource(rsrc);
	reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, 0x404);
	//	pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
	readData = reg.read(PHX_DCTM::SPIBUS::SMTX::RLY);

	return readData;
}
bool dctm_ck::Alive_Registers()
{
  unsigned short write_data, read_data;
  bool rtnBool;
  bool status;

 
  if (HasUserRequestedReset() == true)
    return 0;

  rtnBool = true;
  pDlog -> DefineTest((char *) "Alive_Registers", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");

  if (IsUserSelectedTest() == true)
  {
    pDlog -> DataLogTestTitle();
    write_data = 1;

    // use the DCTM test register to test the SBB data bus

    do
    {
      pDlog -> DefineParameter("A_DCTREG", 0, write_data, "", between, write_data, write_data, "DCTM Test Register Address = 0x5f", "");
      pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) DCTM_TEST_REG, write_data);
      pDctmDriver -> ReadRegister(Test_SlotNum, (unsigned short) DCTM_TEST_REG, &read_data);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
      pDlog -> BreakWhenSelected("DCTM Test Register Address = 0x5f");
      write_data <<= 1;
    } while (write_data != 0);

    // DCTM SYNC bus self test
 
    write_data = 0xffff;
    pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) DCTM_SYNC_DRV, write_data);
    pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) DCTM_SYNC_RCV, write_data);


	if(!g_sysPhx){

		write_data = 1;
		do
		{
			pDlog -> DefineParameter("A_DCSYNCRB", 0, write_data, "", between, write_data, write_data, "DCTM SYNC Bus Read Back", "");
			pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) DCTM_SYNC_TEST, write_data);
			pDctmDriver -> ReadRegister(Test_SlotNum, (unsigned short) DCTM_SYNC_READ, &read_data);
			rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
			pDlog -> BreakWhenSelected("DCTM SYNC Bus Read Back");
			write_data <<= 1;
		} while (write_data != 0);
	} else
	{
		PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
		pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) 0x12,(unsigned short) 0xff);
		pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) 0x10,(unsigned short)0xff);
		PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);

		for(int i = 0; i < 8; ++i)
		{
			int writeData = (0x100 << i) + 0x10000;
			pDlog -> DefineParameter("A_DCSYNCRB", 0, writeData - 0x10000, "", between, writeData - 0x10000,writeData - 0x10000, "DCTM SYNC Bus Read Back", "");
			PhxXAdapterUtils::PhxWriteReg(0xd8, Test_SlotNum, 1, writeData);
			pDctmDriver -> ReadRegister(Test_SlotNum, (unsigned short) DCTM_SYNC_READ, &read_data);
			rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
		}
        // Reconnect THCTL to SyncBus
        PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x02000000);
        PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0x88888888);
	}
	pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) DCTM_SYNC_DRV, 0);
    pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) DCTM_SYNC_RCV, 0);

    // test the DCTM FPGA reset

    write_data = 0x5555;
    pDlog -> DefineParameter("A_DCTR5555", 0, write_data, "", between, write_data, write_data, "DCTM Test Register Write", "");
    pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) DCTM_TEST_REG, write_data);
    pDctmDriver -> ReadRegister(Test_SlotNum, (unsigned short) DCTM_TEST_REG, &read_data);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
    pDlog -> BreakWhenSelected("DCTM Test Register Write");

    pDctmDriver -> BoardInit( Test_SlotNum );
	pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
    pDlog -> DefineParameter("A_DCTRRESET", 0, 0, "", between, 0, 0, "DCTM Test Register After Reset", "");
    pDctmDriver -> ReadRegister(Test_SlotNum, (unsigned short) DCTM_TEST_REG, &read_data);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
    pDlog -> BreakWhenSelected("DCTM Test Register After Reset");

    // test DCTM DUT power

    pDlog -> DefineParameter("A_DCDUTPON", 0, 0, "", between, 0, 0, "DCTM DUT Power ON", "");
    pDctmDriver -> GetStatus(Test_SlotNum, DCTM_BRD_FLAG_DC_DUT_POWER_OFF, &status);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(status, HexFormat);
    pDlog -> BreakWhenSelected("DCTM DUT Power ON");

    // test DCTM thermal module SR chain

    pDlog -> DefineParameter("A_DCTMSR", 0, 0, "", between, 0, 0, "DCTM Thermal Module SR Self Test", "");
    pDctmDriver -> GetStatus(Test_SlotNum, DCTM_BRD_FLAG_DC_THMD_CHAIN_FAILED, &status);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(status, HexFormat);
    pDlog -> BreakWhenSelected("DCTM Thermal Module SR Self Test");

    // test DCTM back plane SR chain

    pDlog -> DefineParameter("A_DCBPSR", 0, 0, "", between, 0, 0, "DCTM Back Plane SR Self Test", "");
    pDctmDriver -> GetStatus(Test_SlotNum, DCTM_BRD_FLAG_DC_BACKPLANE_CHAIN_FAILED, &status);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(status, HexFormat);
    pDlog -> BreakWhenSelected("DCTM Back Plane SR Self Test");

    // test DCTM specialty IO SR chain

    pDlog -> DefineParameter("A_DCSIOSR", 0, 0, "", between, 0, 0, "DCTM Specialty IO SR Self Test", "");
    pDctmDriver -> GetStatus(Test_SlotNum, DCTM_BRD_FLAG_DC_CABLE_CHAIN_FAILED, &status);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(status, HexFormat);
    pDlog -> BreakWhenSelected("DCTM Specialty IO SR Self Test");


    if (DctmBoardVersionNumber > 1)
    {
      // test DCTM AC IO SR chain

      pDlog -> DefineParameter("A_DCACIOSR", 0, 0, "", between, 0, 0, "DCTM AC IO SR Self Test", "");
      pDctmDriver -> GetStatus(Test_SlotNum, DCTM_BRD_FLAG_DC_IO_AC_CHAIN_FAILED, &status);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(status, HexFormat);
      pDlog -> BreakWhenSelected("DCTM AC IO SR Self Test");
    }

    // select and test DCTM channel 1 SR chain

    Test_ChanNum = 1;
    pDlog -> DefineTest((char *) "Alive_Registers", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
    pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) DCTM_CHAN_SEL, 4);
    pDlog -> DefineParameter("A_DCCH1SR", 0, 0, "", between, 0, 0, "DCTM Channel 1 SR Self Test", "");
    pDctmDriver -> ReadRegister(Test_SlotNum, (unsigned short) DCTM_CH_CSR, &read_data);
    read_data &= 0x8000;
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
    pDlog -> BreakWhenSelected("DCTM Channel 1 SR Self Test");

    // select and test DCTM channel 2 SR chain

    Test_ChanNum = 2;
    pDlog -> DefineTest((char *) "Alive_Registers", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
    pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) DCTM_CHAN_SEL, 5);
    pDlog -> DefineParameter("A_DCCH2SR", 0, 0, "", between, 0, 0, "DCTM Channel 2 SR Self Test", "");
    pDctmDriver -> ReadRegister(Test_SlotNum, (unsigned short) DCTM_CH_CSR, &read_data);
    read_data &= 0x8000;
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
    pDlog -> BreakWhenSelected("DCTM Channel 2 SR Self Test");

    // select and test DCTM channel 3 SR chain

    Test_ChanNum = 3;
    pDlog -> DefineTest((char *) "Alive_Registers", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
    pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) DCTM_CHAN_SEL, 6);
    pDlog -> DefineParameter("A_DCCH3SR", 0, 0, "", between, 0, 0, "DCTM Channel 3 SR Self Test", "");
    pDctmDriver -> ReadRegister(Test_SlotNum, (unsigned short) DCTM_CH_CSR, &read_data);
    read_data &= 0x8000;
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
    pDlog -> BreakWhenSelected("DCTM Channel 3 SR Self Test");

    // select and test DCTM channel 4 SR chain

    Test_ChanNum = 4;
    pDlog -> DefineTest((char *)"Alive_Registers", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
    pDctmDriver -> WriteRegister(Test_SlotNum, (unsigned short) DCTM_CHAN_SEL, 7);
    pDlog -> DefineParameter("A_DCCH4SR", 0, 0, "", between, 0, 0, "DCTM Channel 4 SR Self Test", "");
    pDctmDriver -> ReadRegister(Test_SlotNum, (unsigned short) DCTM_CH_CSR, &read_data);
    read_data &= 0x8000;
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
    pDlog -> BreakWhenSelected("DCTM Channel 4 SR Self Test");

    if (actm_present == 1)
    {
      Test_ChanNum = 0;
      pDlog -> DefineTest((char *) "Alive_Registers", (char *) "912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
      write_data = 1;

      // use the ACTM test register to test the DCTM to ACTM data bus

      do
      {
        pDlog -> DefineParameter("A_ACTREG", 0, write_data, "", between, write_data, write_data, "ACTM Test Register Address = 0x15f", "");
        pDctmDriver -> WriteRegister(Test_SlotNum, 0x15f, write_data);
        pDctmDriver -> ReadRegister(Test_SlotNum, 0x15f, &read_data);
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
        pDlog -> BreakWhenSelected("ACTM Test Register Address = 0x15f");
        write_data <<= 1;
      } while (write_data != 0);

      // test the ACTM FPGA reset

      write_data = 0x5555;
      pDlog -> DefineParameter("A_ACTR5555", 0, write_data, "", between, write_data, write_data, "ACTM Test Register Write", "");
      pDctmDriver -> WriteRegister(Test_SlotNum, 0x15f, write_data);
      pDctmDriver -> ReadRegister(Test_SlotNum, 0x15f, &read_data);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
      pDlog -> BreakWhenSelected("ACTM Test Register Write");

      pDctmDriver -> BoardInit(Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
      pDlog -> DefineParameter("A_ACTRRESET", 0, 0, "", between, 0, 0, "ACTM Test Register After Reset", "");
      pDctmDriver -> ReadRegister(Test_SlotNum, 0x15f, &read_data);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
      pDlog -> BreakWhenSelected("ACTM Test Register After Reset");

      // test ACTM DUT power

      pDlog -> DefineParameter("A_ACDUTPON", 0, 0, "", between, 0, 0, "ACTM DUT Power ON", "");
      pDctmDriver -> GetStatus(Test_SlotNum, DCTM_BRD_FLAG_AC_DUT_POWER_WAS_OFF, &status);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(status, HexFormat);
      pDlog -> BreakWhenSelected("ACTM DUT Power ON");

      // test ACTM ABUS SR chain

      pDlog -> DefineParameter("A_ACABSR", 0, 0, "", between, 0, 0, "ACTM ABUS SR Self Test", "");
      pDctmDriver -> GetStatus(Test_SlotNum, DCTM_BRD_FLAG_AC_ABUS_CHAIN_FAILED, &status);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(status, HexFormat);
      pDlog -> BreakWhenSelected("ACTM ABUS SR Self Test");

      // test ACTM power monitor SR chain

      pDlog -> DefineParameter("A_ACPMSR", 0, 0, "", between, 0, 0, "ACTM Power Monitor SR Self Test", "");
      pDctmDriver -> GetStatus(Test_SlotNum, DCTM_BRD_FLAG_AC_POWER_MON_CHAIN_FAILED, &status);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(status, HexFormat);
      pDlog -> BreakWhenSelected("ACTM Power Monitor SR Self Test");

      // select and test ACTM channel 1 SR chain

      Test_ChanNum = 1;
      pDlog -> DefineTest((char *) "Alive_Registers", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
      pDctmDriver -> WriteRegister(Test_SlotNum, 0x140, 4);
      pDlog -> DefineParameter("A_ACCH1SR", 0, 0, "", between, 0, 0, "ACTM Channel 1 SR Self Test", "");
      pDctmDriver -> ReadRegister(Test_SlotNum, 0x180, &read_data);
      read_data &= 0x8000;
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
      pDlog -> BreakWhenSelected("ACTM Channel 1 SR Self Test");

      // select and test ACTM channel 2 SR chain

      Test_ChanNum = 2;
      pDlog -> DefineTest((char *) "Alive_Registers", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
      pDctmDriver -> WriteRegister(Test_SlotNum, 0x140, 5);
      pDlog -> DefineParameter("A_ACCH2SR", 0, 0, "", between, 0, 0, "ACTM Channel 2 SR Self Test", "");
      pDctmDriver -> ReadRegister(Test_SlotNum, 0x180, &read_data);
      read_data &= 0x8000;
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
      pDlog -> BreakWhenSelected("ACTM Channel 2 SR Self Test");

      // select and test ACTM channel 3 SR chain

      Test_ChanNum = 3;
      pDlog -> DefineTest((char *) "Alive_Registers", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
      pDctmDriver -> WriteRegister(Test_SlotNum, 0x140, 6);
      pDlog -> DefineParameter("A_ACCH3SR", 0, 0, "", between, 0, 0, "ACTM Channel 3 SR Self Test", "");
      pDctmDriver -> ReadRegister(Test_SlotNum, 0x180, &read_data);
      read_data &= 0x8000;
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
      pDlog -> BreakWhenSelected("ACTM Channel 3 SR Self Test");

      // select and test ACTM channel 4 SR chain

      Test_ChanNum = 4;
      pDlog -> DefineTest((char *)"Alive_Registers", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
      pDctmDriver -> WriteRegister(Test_SlotNum, 0x140, 7);
      pDlog -> DefineParameter("A_ACCH4SR", 0, 0, "", between, 0, 0, "ACTM Channel 4 SR Self Test", "");
      pDctmDriver -> ReadRegister(Test_SlotNum, 0x180, &read_data);
      read_data &= 0x8000;
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(read_data, HexFormat);
      pDlog -> BreakWhenSelected("ACTM Channel 4 SR Self Test");
	}
	
	if(g_sysPhx)
	{
		const int pathsNum = 11; 
		std::string paths[pathsNum] = {"DCMH", "DCML", "DCHF", "DCHS", "DCLF", "DCLS", "ACMH", "ACML", "ACHF", "ACLF", "DZ"};
		for(int ch = 1; ch <=4; ++ch)
		{
			for(int p = 0; p < pathsNum; ++p)
			{
				std::ostringstream dlogMsg;
				dlogMsg << "MATRIX Channel " << ch << " " << paths[p] <<  " Self Test";
				pDlog -> DefineTest((char *)"Alive_Registers", (char *) "912-1123-00F00", Test_SlotNum, ch, (char *) "_CHX", (char *) "_CH");
				pDlog -> DefineParameter( paths[p].c_str(), 0, 0x04, "", between, 0x04, 0x04,dlogMsg.str().c_str(), "");

				//testSmartMatrixRegByPath(Test_SlotNum, ch, paths[p].c_str());
				rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(testSmartMatrixRegByPath(Test_SlotNum, ch, paths[p].c_str()), HexFormat);

			}

		}

	}


    Test_ChanNum = 0;
    pDlog->DataLogTestEnd(rtnBool);
  } // end if( IsUserSelectedTest() )

  return(rtnBool);
} // dctm_ck::Alive_Registers() */

//------------------------------------------------------------------------------
// Method: 			Alive_Memory
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------

bool dctm_ck::Alive_Memory()
{
  bool rtnBool;
  unsigned int address;
  unsigned short wr_data, rd_data;
  char buf[64];
  static unsigned short wr_dat[4];
//  static unsigned short rd_dat[4]; 
  int i;

  if (HasUserRequestedReset() == true)
    return 0;

  rtnBool = true;
  pDlog -> DefineTest((char *) "Alive_Memory",  (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");

  if (IsUserSelectedTest() == true)
  {
    pDlog -> DataLogTestTitle();

    // walk a 1 along the DCTM external data bus

    address = 0;
    wr_data = 1;

    do
    {
      pDlog -> DefineParameter("A_DCEMDW1", 0, wr_data, "", between, wr_data, wr_data, "DCTM Walk a 1, external data bus", "");

      i = 0;

      do
      {
        wr_dat[i] = wr_data;
        i++;
      } while (i != 4);

      pDctmDriver -> WriteDCMemory(Test_SlotNum, address, 4, &wr_dat[0]);
      pDctmDriver -> ReadDCMemory(Test_SlotNum, address, 1, &rd_data);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(rd_data, HexFormat);
      pDlog -> BreakWhenSelected("DCTM Walk a 1, external data bus,  write=0x%x, read=0x%x", wr_data, rd_data );
      wr_data <<= 1;
    } while (wr_data != 0);

    // walk a 1 along the DCTM external address bus, write loop

    address = 0;
    wr_data = 0;
    i = 0;

    do
    {
      wr_dat[i] = wr_data++;
      i++;
    } while (i != 4);

    pDctmDriver -> WriteDCMemory(Test_SlotNum, address, 4, &wr_dat[0]);

    address = 4;
    wr_data = 4;

    do
    {
      i = 0;

      do
      {
        wr_dat[i] = wr_data;
        i++;
      } while (i != 4);

      pDctmDriver -> WriteDCMemory(Test_SlotNum, address, 4, &wr_dat[0]);
      wr_data++;
      address <<= 1;
    } while (address != ADDRESS_64MEG);

    // walk a 1 along the DCTM external address bus, read loop

    address = 0;
    wr_data = 0;
    i = 0;

    do
    {
      wr_dat[i] = wr_data++;
      i++;
    } while (i != 4);

    sprintf(&buf[0], "DCTM Walk a 1, External Address = %x", address); 
    pDlog -> DefineParameter("A_DCEMAW1", 0, wr_dat[0], "", between, wr_dat[0], wr_dat[0], &buf[0], "");
    pDctmDriver -> ReadDCMemory(Test_SlotNum, address, 1, &rd_data);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(rd_data, DecimalFormat);
    pDlog -> BreakWhenSelected("DCTM Walk a 1, External Address = 0x%x,  write=0x%x, read=0x%x", address, wr_dat[0], rd_data );

    sprintf(&buf[0], "DCTM Walk a 1, External Address = %x", ++address); 
    pDlog -> DefineParameter("A_DCEMAW1", 0, wr_dat[1], "", between, wr_dat[1], wr_dat[1], &buf[0], "");
    pDctmDriver -> ReadDCMemory(Test_SlotNum, address, 1, &rd_data);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(rd_data, DecimalFormat);
    pDlog -> BreakWhenSelected("DCTM Walk a 1, External Address = 0x%x,  write=0x%x, read=0x%x", address, wr_dat[1], rd_data );

    sprintf(&buf[0], "DCTM Walk a 1, External Address = %x", ++address); 
    pDlog -> DefineParameter("A_DCEMAW1", 0, wr_dat[2], "", between, wr_dat[2], wr_dat[2], &buf[0], "");
    pDctmDriver -> ReadDCMemory(Test_SlotNum, address, 1, &rd_data);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(rd_data, DecimalFormat);
    pDlog -> BreakWhenSelected("DCTM Walk a 1, External Address = 0x%x,  write=0x%x, read=0x%x", address, wr_dat[2], rd_data );

    sprintf(&buf[0], "DCTM Walk a 1, External Address = %x", ++address); 
    pDlog -> DefineParameter("A_DCEMAW1", 0, wr_dat[3], "", between, wr_dat[3], wr_dat[3], &buf[0], "");
    pDctmDriver -> ReadDCMemory(Test_SlotNum, address, 1, &rd_data);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(rd_data, DecimalFormat);
    pDlog -> BreakWhenSelected("DCTM Walk a 1, External Address = 0x%x,  write=0x%x, read=0x%x", address, wr_dat[3], rd_data );

    address = 4;
    wr_data = 4;

    do
    {
      sprintf(&buf[0], "DCTM Walk a 1, External Address = %x", address); 
      pDlog -> DefineParameter("A_DCEMAW1", 0, wr_data, "", between, wr_data, wr_data, &buf[0], "");
      pDctmDriver -> ReadDCMemory(Test_SlotNum, address, 1, &rd_data);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(rd_data, DecimalFormat);
      pDlog -> BreakWhenSelected("DCTM Walk a 1, External Address = 0x%x,  write=0x%x, read=0x%x", address, wr_data, rd_data );
      wr_data++;
      address <<= 1;
    } while ( address != ADDRESS_64MEG);

    if (actm_present == 1)
    {
      // walk a 1 along the ACTM external data bus

      pDlog -> DefineTest((char *) "Alive_Memory", (char *) "912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
      address = 0;
      wr_data = 1;

      do
      {
        pDlog -> DefineParameter("A_ACEMDW1", 0, wr_data, "", between, wr_data, wr_data, "ACTM Walk a 1, external data bus", "");

        i = 0;

        do
        {
          wr_dat[i] = wr_data;
          i++;
        } while (i != 4);

        pDctmDriver -> WriteACMemory(Test_SlotNum, address, 4, &wr_dat[0]);
        pDctmDriver -> ReadACMemory(Test_SlotNum, address, 1, &rd_data);
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(rd_data, HexFormat);
        wr_data <<= 1;
      } while (wr_data != 0);

      // walk a 1 along the ACTM external address bus, write loop

      address = 0;
      wr_data = 0;
      i = 0;

      do
      {
        wr_dat[i] = wr_data++;
        i++;
      } while (i != 4);

      pDctmDriver -> WriteACMemory(Test_SlotNum, address, 4, &wr_dat[0]);

      address = 4;
      wr_data = 4;

      do
      {
        i = 0;

        do
        {
          wr_dat[i] = wr_data;
          i++;
        } while (i != 4);

        pDctmDriver -> WriteACMemory(Test_SlotNum, address, 4, &wr_dat[0]);
        wr_data++;
        address <<= 1;
      } while (address != ADDRESS_64MEG);

      // walk a 1 along the ACTM external address bus, read loop

      address = 0;
      wr_data = 0;
      i = 0;

      do
      {
        wr_dat[i] = wr_data++;
        i++;
      } while (i != 4);

      sprintf(&buf[0], "ACTM Walk a 1, External Address = %x", address); 
      pDlog -> DefineParameter("A_ACEMAW1", 0, wr_dat[0], "", between, wr_dat[0], wr_dat[0], &buf[0], "");
      pDctmDriver -> ReadACMemory(Test_SlotNum, address, 1, &rd_data);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(rd_data, DecimalFormat);
      sprintf(&buf[0], "ACTM Walk a 1, External Address = %x", ++address); 
      pDlog -> DefineParameter("A_ACEMAW1", 0, wr_dat[1], "", between, wr_dat[1], wr_dat[1], &buf[0], "");
      pDctmDriver -> ReadACMemory(Test_SlotNum, address, 1, &rd_data);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(rd_data, DecimalFormat);
      sprintf(&buf[0], "ACTM Walk a 1, External Address = %x", ++address); 
      pDlog -> DefineParameter("A_ACEMAW1", 0, wr_dat[2], "", between, wr_dat[2], wr_dat[2], &buf[0], "");
      pDctmDriver -> ReadACMemory(Test_SlotNum, address, 1, &rd_data);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(rd_data, DecimalFormat);
      sprintf(&buf[0], "ACTM Walk a 1, External Address = %x", ++address); 
      pDlog -> DefineParameter("A_ACEMAW1", 0, wr_dat[3], "", between, wr_dat[3], wr_dat[3], &buf[0], "");
      pDctmDriver -> ReadACMemory(Test_SlotNum, address, 1, &rd_data);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(rd_data, DecimalFormat);

      address = 4;
      wr_data = 4;

      do
      {
        sprintf(&buf[0], "ACTM Walk a 1, External Address = %x", address); 
        pDlog -> DefineParameter("A_ACEMAW1", 0, wr_data, "", between, wr_data, wr_data, &buf[0], "");
        pDctmDriver -> ReadACMemory(Test_SlotNum, address, 1, &rd_data);
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(rd_data, DecimalFormat);
        wr_data++;
        address <<= 1;
      } while ( address != ADDRESS_64MEG);
    }

    pDlog -> DataLogTestEnd(rtnBool);
  } // end if( IsUserSelectedTest() )

  return(rtnBool);
} // dctm_ck::Alive_Memory() */

//------------------------------------------------------------------------------
// Method: 			Alive_InternalVoltages
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
 
bool dctm_ck::Alive_InternalVoltages()
{
  bool rtnBool;
  double voltage;

  if (HasUserRequestedReset() == true)
    return 0;

  rtnBool = true;
  pDlog -> DefineTest((char *) "Alive_InternalVoltages", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");

  if (IsUserSelectedTest() == true)
  {
    // test DCTM non-channel voltages

    pDlog -> DataLogTestTitle();
    pDlog -> DefineParameter("A_DCI10V", 0, 10.0, "V", between, 9.0, 11.0, "DCTM Internal Voltage, 10V", "");
    pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_REG_P10V, &voltage);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
    pDlog -> BreakWhenSelected("DCTM Internal Voltage, 10V");

    pDlog -> DefineParameter("A_DCI2P5V", 0, 2.5, "V", between, 2.0, 3.0, "DCTM Internal Voltage, 2.5V", "");
    pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_REG_P2V5, &voltage);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
    pDlog -> BreakWhenSelected("DCTM Internal Voltage, 2.5V");

    pDlog -> DefineParameter("A_DCI1P8V", 0, 1.8, "V", between, 1.5, 2.1, "DCTM Internal Voltage, 1.8V", "");
    pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_REG_P1V8, &voltage);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
    pDlog -> BreakWhenSelected("DCTM Internal Voltage, 1.8V");

    pDlog -> DefineParameter("A_DCI1P2V", 0, 1.2, "V", between, 1.0, 1.4, "DCTM Internal Voltage, 1.2V", "");
    pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_REG_P1V2, &voltage);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
    pDlog -> BreakWhenSelected("DCTM Internal Voltage, 1.2V");

    pDlog -> DefineParameter("A_DCIN10V", 0, -10.0, "V", between, -11.0, -9.0, "DCTM Internal Voltage, -10V", "");
    pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_REG_N10V, &voltage);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
    pDlog -> BreakWhenSelected("DCTM Internal Voltage, -10V");

    // test DCTM channel voltages

    Test_ChanNum = 1;

    do
    {
      pDlog -> DefineTest((char *) "Alive_InternalVoltages", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
      pDlog -> DefineParameter("A_DCDMSRGND", 0, 0.0, "V", between, -0.1, 0.1, "DCTM Channel Monitor, DMSR_GND", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DMSR_GND, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("DCTM Channel Monitor, DMSR_GND");

      pDlog -> DefineParameter("A_DCDMSRR2048V", 0, 2.048, "V", between, 1.84, 2.25, "DCTM Channel Monitor, DMSR_REF_P2V048", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DMSR_REF_P2V048, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("DCTM Channel Monitor, DMSR_REF_P2V048");

      pDlog -> DefineParameter("A_DCDMSRHP12V", 0, 12.0, "V", between, 10.8, 13.2, "DCTM Channel Monitor, DMSR_HI_P12V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DMSR_HI_P12V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("DCTM Channel Monitor, DMSR_HI_P12V");

      pDlog -> DefineParameter("A_DCDMSRLP12V", 0, 12.0, "V", between, 10.8, 13.2, "DCTM Channel Monitor, DMSR_LO_P12V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DMSR_LO_P12V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("DCTM Channel Monitor, DMSR_LO_P12V");

      pDlog -> DefineParameter("A_DCDMSRHN12V", 0, -12.0, "V", between, -13.2, -10.8, "DCTM Channel Monitor, DMSR_HI_N12V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DMSR_HI_N12V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("DCTM Channel Monitor, DMSR_HI_N12V");

      pDlog -> DefineParameter("A_DCDMSRLN12V", 0, -12.0, "V", between, -13.2, -10.8, "DCTM Channel Monitor, DMSR_LO_N12V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DMSR_LO_N12V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("DCTM Channel Monitor, DMSR_LO_N12V");

      pDlog -> DefineParameter("A_DCDMSRR205V", 0, 2.05, "V", between, 1.85, 2.26, "DCTM Channel Monitor, DMSR_REG_P2V05", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DMSR_REG_P2V05, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("DCTM Channel Monitor, DMSR_REG_P2V05");

      pDlog -> DefineParameter("A_DCDMSRR525V", 0, 5.25, "V", between, 4.73, 5.78, "DCTM Channel Monitor, DMSR_REG_P5V25", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DMSR_REG_P5V25, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("DCTM Channel Monitor, DMSR_REG_P5V25");

      pDlog -> DefineParameter("A_DCDSRCGND", 0, 0.0, "V", between, -0.1, 0.1, "DCTM Channel Monitor, DSRC_GND", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DSRC_GND, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("DCTM Channel Monitor, DSRC_GND");

      pDlog -> DefineParameter("A_DCDSRCCP12V", 0, 12.0, "V", between, 10.8, 13.2, "DCTM Channel Monitor, DSRC_CLAMP_P12V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DSRC_CLAMP_P12V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("DCTM Channel Monitor, DSRC_CLAMP_P12V");

      pDlog -> DefineParameter("A_DCDSRCCN12V", 0, -12.0, "V", between, -13.2, -10.8, "DCTM Channel Monitor, DSRC_CLAMP_N12V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_DSRC_CLAMP_N12V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("DCTM Channel Monitor, DSRC_CLAMP_N12V");
      Test_ChanNum++;
    } while (Test_ChanNum != 5);

    if (actm_present == 1)
    {
      // test ACTM non-channel voltages

      Test_ChanNum = 0;
      pDlog -> DefineTest((char *) "Alive_InternalVoltages", (char *) "912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
      pDlog -> DefineParameter("A_ACIGND", 0, 0.0, "V", between, -0.1, 0.1, "ACTM Internal Voltage, AC_GND", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_GND, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_GND");

      pDlog -> DefineParameter("A_ACIP15V", 0, 15.0, "V", between, 13.5, 16.5, "ACTM Internal Voltage, AC_P15V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_P15V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_P15V");

      pDlog -> DefineParameter("A_ACIP18V", 0, 18.0, "V", between, 16.2, 19.8, "ACTM Internal Voltage, AC_P18V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_P18V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_P18V");

      pDlog -> DefineParameter("A_ACIP20V", 0, 20.0, "V", between, 18.0, 22.0, "ACTM Internal Voltage, AC_P20V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_P20V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_P20V");

      pDlog -> DefineParameter("A_ACIN15V", 0, -15.0, "V", between, -16.5, -13.5, "ACTM Internal Voltage, AC_N15V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_N15V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_N15V");

      pDlog -> DefineParameter("A_ACIN18V", 0, -18.0, "V", between, -19.8, -16.2, "ACTM Internal Voltage, AC_N18V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_N18V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_N18V");

      pDlog -> DefineParameter("A_ACIN20V", 0, -20.0, "V", between, -22.0, -18.0, "ACTM Internal Voltage, AC_N20V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_N20V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_N20V");

      pDlog -> DefineParameter("A_ACFPGA1P2V", 0, 1.2, "V", between, 1.0, 1.4, "ACTM Internal Voltage, AC_FPGA_1P2V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_FPGA_P1_2V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_FPGA_1P2V");

      pDlog -> DefineParameter("A_ACFPGA1P8V", 0, 1.8, "V", between, 1.5, 2.1, "ACTM Internal Voltage, AC_FPGA_1P8V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_FPGA_P1_8V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_FPGA_1P8V");

      pDlog -> DefineParameter("A_ACFPGA2P5V", 0, 2.5, "V", between, 2.0, 3.0, "ACTM Internal Voltage, AC_FPGA_2P5V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_FPGA_P2_5V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_FPGA_2P5V");

      pDlog -> DefineParameter("A_ACMC3P3V", 0, 3.3, "V", between, 3.0, 3.6, "ACTM Internal Voltage, AC_MC3P3V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AMTR_CLK_P3_3V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_MC3P3V");

      pDlog -> DefineParameter("A_ACPLL3P3V", 0, 3.3, "V", between, 3.0, 3.6, "ACTM Internal Voltage, AC_PLL_3P3V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_PLL_P3_3V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_PLL_3P3V");

      pDlog -> DefineParameter("A_ACPLLP12V", 0, 12.0, "V", between, 10.8, 13.2, "ACTM Internal Voltage, AC_PLL_P12V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_PLL_P12V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_PLL_P12");

      pDlog -> DefineParameter("A_ACPLLP5V", 0, 5.0, "V", between, 4.5, 5.5, "ACTM Internal Voltage, AC_PLL_P5V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_PLL_P5V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_PLL_P5V");

      pDlog -> DefineParameter("A_ACDDSDIV1P8V", 0, 1.8, "V", between, 1.5, 2.1, "ACTM Internal Voltage, AC_DDS_DIV_1P8V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AC_PLL_DDS_P1_8V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_DDS_DIV_1P8V");

      pDlog -> DefineParameter("A_ACSRCDDS3P3V", 0, 3.3, "V", between, 3.0, 3.6, "ACTM Internal Voltage, AC_SRC_DDS_3P3V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_ASRC_DDS_P3_3V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_SRC_DDS_3P3V");

      pDlog -> DefineParameter("A_ACSRCDDS1P8V", 0, 1.8, "V", between, 1.5, 2.1, "ACTM Internal Voltage, AC_SRC_DDS_1P8V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_ASRC_DDS_P1_8V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_SRC_DDS_1P8V");

      pDlog -> DefineParameter("A_ACMTRDDS3P3V", 0, 3.3, "V", between, 3.0, 3.6, "ACTM Internal Voltage, AC_MTR_DDS_3P3V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AMTR_DDS_P3_3V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_MTR_DDS_3P3V");

      pDlog -> DefineParameter("A_ACMTRDDS1P8V", 0, 1.8, "V", between, 1.5, 2.1, "ACTM Internal Voltage, AC_MTR_DDS_1P8V", "");
      pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_AMTR_DDS_P1_8V, &voltage);
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACTM Internal Voltage, AC_MTR_DDS_1P8V");

      // test ACTM channel voltages

      Test_ChanNum = 1;

      do
      {
        pDlog -> DefineTest((char *) "Alive_InternalVoltages", (char *) "912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");
        pDlog -> DefineParameter("A_ACMTRADCP5V", 0, 5.0, "V", between, 4.5, 5.5, "ACTM Channel Monitor, AMTR_ADC_P5V", "");
        pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_AMTR_ADC_P5V, &voltage);
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
        pDlog -> BreakWhenSelected("ACTM Channel Monitor, AMTR_ADC_P5V");

        pDlog -> DefineParameter("A_ACSRCFP5V", 0, 5.0, "V", between, 4.5, 5.5, "ACTM Channel Monitor, ASRC_F_P5V", "");
        pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_ASRC_F_P5V, &voltage);
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
        pDlog -> BreakWhenSelected("ACTM Channel Monitor, ASRC_F_P5V");

        pDlog -> DefineParameter("A_ACSRCCP5V", 0, 5.0, "V", between, 4.5, 5.5, "ACTM Channel Monitor, ASRC_C_P5V", "");
        pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_ASRC_C_P5V, &voltage);
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
        pDlog -> BreakWhenSelected("ACTM Channel Monitor, ASRC_C_P5V");

        pDlog -> DefineParameter("A_ACSRCPULLP15V", 0, 16.2, "V", between, 15.39, 17.01, "ACTM Channel Monitor, ASRC_PULL_P15V", "");
        pDctmDriver -> GetMonitor(Test_SlotNum, Test_ChanNum, DCTM_MONITOR_ASRC_PULL_P15V, &voltage);
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
        pDlog -> BreakWhenSelected("ACTM Channel Monitor, ASRC_PULL_P15V");
        Test_ChanNum++;
      } while (Test_ChanNum != 5);
    }

    Test_ChanNum = 0;
    pDlog->DataLogTestEnd(rtnBool);
  } // end if(IsUserSelectedTest() == true)

  return(rtnBool);
} // dctm_ck::Alive_InternalVoltages() */

//------------------------------------------------------------------------------
// Method: 			Alive_CratePowerVoltages
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------

bool dctm_ck::Alive_CratePowerVoltages()
{
  bool rtnBool;
  double voltage;

  if (HasUserRequestedReset() == true)
    return 0;

  rtnBool = true;
  pDlog -> DefineTest((char *) "Alive_CratePowerVoltages", (char *) "912-1123-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");

  if (IsUserSelectedTest() == true)
  {
    pDlog -> DataLogTestTitle();
    pDlog -> DefineParameter("A_DCBP3P3V", 0, 3.3, "V", between, 3.0, 3.6, "DCTM BackPlane Voltage, 3.3V", "");
    pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_BKP_P3V3, &voltage);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
    pDlog -> BreakWhenSelected("DCTM BackPlane Voltage, 3.3V");
    
    pDlog -> DefineParameter("A_DCBP5P0V", 0, 5.0, "V", between, 4.5, 5.5, "DCTM BackPlane Voltage, 5V", "");
    pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_BKP_P5V, &voltage);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
    pDlog -> BreakWhenSelected("DCTM BackPlane Voltage, 5.0V");

    pDlog -> DefineParameter("A_DCBPP15V", 0, 15.0, "V", between, 13.5, 16.5, "DCTM BackPlane Voltage, +15V", "");
    pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_BKP_P15V, &voltage);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
    pDlog -> BreakWhenSelected("DCTM BackPlane Voltage, +15V");

    pDlog -> DefineParameter("A_DCBPN15V", 0, -15.0, "V", between, -16.5, -13.5, "DCTM BackPlane Voltage, -15V", "");
    pDctmDriver -> GetMonitor(Test_SlotNum, DCTM_BRD_MONITOR_BKP_N15V, &voltage);
    rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(voltage, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
    pDlog -> BreakWhenSelected("DCTM BackPlane Voltage, -15V");
    pDlog -> DataLogTestEnd(rtnBool);
  } // end if(IsUserSelectedTest())

  return(rtnBool);
} // dctm_ck::Alive_CratePowerVoltages() */

