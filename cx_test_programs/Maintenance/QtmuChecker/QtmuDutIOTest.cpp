//******************************************************************************
//
//  Module : QtmuDutIOTest.cpp
//  Purpose: Source file for QTMU_DutIO_Tests
//  Purpose: Source file for Qtmu DutIoTest, used in both qtmu_tm and connect_ck
//  Notes:
//    1) Created as .../lmullen_UILB_113721/0, copied exact from file:
//       /vobs/src/diags/x_series/qtmu/test_methods/QTMU_DutIO_Tests.cxx
//       version: /main/Integration.3183/15
//
//******************************************************************************
//QTMPx SmartMatrix support
#include "XDB/Phoenix/derived/registers/QTMP.h"
#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_qtmp/QTMP_MatrixDefines.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
//breakpoint support
#include "genericDlog.h"

using namespace LTXC;

#include "UilbDutSiteChecker.h" // DutSiteCommon includes
#include "Qtmu/QtmuIDriver.h"
#include "QtmuDutIOTest.h"
#include "DcvPmu.h"
//#include "testerbus/manager/TesterBusIf.h"
#include "PhxXAdapterUtils.h"
#include "XDB/Phoenix/derived/registers/SDU.h"

extern bool g_sysPhx;
/////////////////////////////////////////////////////////////////

#undef  AUTONUM
#define AUTONUM (-1000)

#define QTMU_CHECKER_CHICKLET_DELAY         20 // in msec

const char *qtmu_channel_names[] = { "Invalid chan",
                               "ch 1 - start", 
                               "ch 1 - stop ",
                               "ch 2 - start",
                               "ch 2 - stop ",
                               "ch 3 - start",
                               "ch 3 - stop ",
                               "ch 4 - start",
                               "ch 4 - stop ",
                               "ch 1 - trig ",
                               "ch 2 - trig ",
                               "ch 3 - trig ",
                               "ch 4 - trig " };

// Abbreviated channel names, without "ch X", for use in the comment string.
// The datalogger prints the channel number automatically.
const char *qtmu_input_names[] = { "Invalid chan",
                               "start", 
                               "stop ",
                               "start",
                               "stop ",
                               "start",
                               "stop ",
                               "start",
                               "stop ",
                               "trig ",
                               "trig ",
                               "trig ",
                               "trig " };

const char *sm_port_names[] = { "A",
		                        "B",
		                        "C",
		                        "D",
		                        "AltA",
		                        "AltB" };

const char *qtmu_path_names[]   = { "Direct    ",
                                    "Indirect  ",
                                    "-5V/+25V  ",
                                    "-15V/+100V" };

const UINT signal_nums[QTMU_TOTAL_INPUTS_PER_BOARD] = { 1, 2, 9, 3, 4, 10, 5, 6, 11, 7, 8, 12 };

const char *signal_name[] = { "_A", "_B", "_TRIG" };

const int signalMap[QTMU_TOTAL_INPUTS_PER_BOARD] = { QTMU_SIGNAL1_A,   QTMU_SIGNAL1_B,   QTMU_SIGNAL1_A,
													 QTMU_SIGNAL2_A,   QTMU_SIGNAL2_B,   QTMU_SIGNAL2_A,
													 QTMU_SIGNAL3_A,   QTMU_SIGNAL3_B,   QTMU_SIGNAL3_A,
													 QTMU_SIGNAL4_A,   QTMU_SIGNAL4_B,   QTMU_SIGNAL4_A };

const int triggerMap[4] = { QTMU_TRIGGER1,   QTMU_TRIGGER2,   QTMU_TRIGGER3,   QTMU_TRIGGER4 };

//The following array is used to map the internal QTMU channel number to the 
//customer QTMU channel number, for datalogging.
// Internal channels are 1-12, while customers use 1..4.  Element[0] is not used.
int qtmu_channel_map[] = {0, 1, 1, 2, 2, 3, 3, 4, 4, 1, 2, 3, 4};

//
// This entry point is called from both the checker and connect_ck.
//
trumped_result Qtmu_connect_ck(int slot)
{
  bool test_passed = true;
  if(!g_sysPhx)
  {
	  tester->DLogTestTitle("Qtmu DUT IO Test");

	  bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(slot);
	  if (!lbOK) {
		  #ifdef   WIN32
		  tester->DLogTestMessage(1, "  Skipping Qtmu DUT IO Test - Wrong or Missing Loadboard");
		  return Skipped_result;
		  #else  /* WIN32 */
		  tester->DLogFailMessage(slot,0,0, "Loadboard Compatibility", "Failed");
		  return Fail_result;
		  #endif /* WIN32 */
		  }

	  bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(slot);
	  if (!chickletOK) {
		  #ifdef   WIN32
		  tester->DLogTestMessage(1,
				  "  Skipping Qtmu DUT IO Test - Wrong or Missing chicklet");
		  return Skipped_result;
		  #else  /* WIN32 */
		  tester->DLogFailMessage(slot,0,0, "Chicklet Compatibility", "Failed");
		  return Fail_result;
		  #endif /* WIN32 */
		  }
		  else
		  {
		  #ifndef   WIN32
		  tester->DLogPassMessage(slot,0,0, "Chicklet Compatibility", "Passed"); // SPR_164040
		  #endif /* WIN32 */
	}

	  test_passed &= Qtmuck_Chicklet_Circuit_Test(slot);
	  test_passed &= Qtmuck_DutIO_Interconnect_Test(slot);
  }
  else
  {
	  tester->DLogTestTitle("Qtmu DUT IO Test");
	  if (!isFingerBoardOK(slot, "LTXC_PHX_FINGER_QTMPX"))
	  {
//		  tester->DLogTestMessage(1,  "  Skipping QTMPx DUT IO Test");
		  tester->DLogFailMessage(slot,0,0, "Fingerboard Compatibility", " Failed");
		  return Skipped_result;
	  }
	  test_passed &= DelayValidation(slot);
	  test_passed &= BusyValidation(slot);
	  test_passed &= ErrorValidation(slot);

	  test_passed &= QTMPXck_DutIO_Interconnect_Test(slot);
  }

  return test_passed ? Pass_result : Fail_result;

} // end Qtmu_connect_ck()

bool CheckGPIOState(int InsSlot, const char* comment, int limit)
{
	bool rtnBool = true;
	unsigned int data;
	using namespace PHX_QTMP::SEG1::CPIX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &cpiReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &cpiRegBus(instr->getRegisterBusByIndex(1)); //SEG1
	cpiReg.setRegisterBus(cpiRegBus);

	data = cpiReg.read(GPIO);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "GPIO register state", data, limit, limit, U_HEX16, comment, InsSlot, 0);

	return rtnBool;
}

bool DelayValidation(int InsSlot)
{
	tester->DLogTestSubtitle("QTMPx: Verification of Delay trace from SMUX to CPIx");

	bool rtnBool = true;
	unsigned int data;
	int limit = 0;
	using namespace PHX_QTMP::SPIBUS::SMTX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(4)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	data = mtxReg.read(STATUS);
	data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
	rtnBool &= tester->DLog(AUTONUM, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", InsSlot, 0);

	limit = STATUS_DELAY;
	mtxReg.write(WAIT, 0x1fff);

	data = mtxReg.read(STATUS);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "STATUS register state", data, limit, limit, U_HEX16, " Delay", InsSlot, 0);

	rtnBool &= CheckGPIOState(InsSlot, " Delay", 0x800); //GPIO3

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	return rtnBool;
}

bool BusyValidation(int InsSlot)
{
	tester->DLogTestSubtitle("QTMPx: Verification of Busy trace from SMUX to CPIx");
	bool rtnBool = true;
	unsigned int data;
	int limit = 0;
	using namespace PHX_QTMP::SPIBUS::SMTX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(4)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	data = mtxReg.read(STATUS);
	data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
	rtnBool &= tester->DLog(AUTONUM, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", InsSlot, 0);

	limit = STATUS_BUSY;
	mtxReg.write(WAIT, 0x1fff);
	mtxReg.write(RLY, 0x00aa);

	data = mtxReg.read(STATUS);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "STATUS register state", data, limit, limit, U_HEX16, " Busy", InsSlot, 0);

	rtnBool &= CheckGPIOState(InsSlot, " Busy", 0x80); //GPIO2

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	return rtnBool;
}

bool ErrorValidation(int InsSlot)
{
	tester->DLogTestSubtitle("QTMPx: Verification of Error trace from SMUX to CPIx");
	bool rtnBool = true;
	unsigned int data;
	int limit = 0;
	using namespace PHX_QTMP::SPIBUS::SMTX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(4)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	data = mtxReg.read(STATUS);
	data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
	rtnBool &= tester->DLog(AUTONUM, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", InsSlot, 0);

	limit = STATUS_ERROR;
	mtxReg.write(WAIT, 0x1fff);
	mtxReg.read(RLY);

	data = mtxReg.read(STATUS);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "STATUS register state", data, limit, limit, U_HEX16, " Error", InsSlot, 0);

	rtnBool &= CheckGPIOState(InsSlot, " Error", 0x8); //GPIO1

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	return rtnBool;
}

void FingerCardSetup(int InsSlot)
{
	  using namespace LTXC::SDU::SEG1::SDU;
	  unsigned int segNum(1);
	  if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP") // on VTAP the vtmc/SDU3 I2c is in segment2
	    segNum=2;

	  int masterSDU= (InsSlot < 32 ) ? 0 : 32; // this is temporary until the function to get the master SDU slot num is available.

	  //configure I2C operation, selecting bit speed and port:
	  //400KHz default speed, port1(User) selected, 24ns delay
	  static const unsigned int I2C_CSR_NACKBITS = I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR | I2C_CSR_NSI_ERR | I2C_CSR_RD_ERR | I2C_CSR_WR_ERR;
	  static const unsigned int I2C_CSR_SETUP_USR = I2C_CSR_SDA_DLY_WE | I2C_CSR_PORT_WE | 0x10 | I2C_CSR_SPEED_WE;
	  static const int32 I2C_INIT_USR = I2C_CSR_NACKBITS | I2C_CSR_SETUP_USR;  //Select user I2C bus.

	  PhxXAdapterUtils::PhxWriteReg(I2C_CSR, masterSDU, segNum, I2C_INIT_USR);
	  WaitWithSlotWrite(100, InsSlot);

	  //Write setup
	  static const int32 I2C_CTL_BITS = I2C_WR_RD_RST | I2C_WR_START | I2C_WR_STOP | I2C_WR_MODE | (1 << I2C_WR_SHFT_CNT_OFFSET); //0x3d000000

	  //Select finger board I2C bus on MainStreet
      //Reset I2C MUX on MainStreet
	  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, segNum, I2C_CTL_BITS | 0xE0); //Clear bank 0
	  WaitWithSlotWrite(100, InsSlot);
	  if (LTXC::Core::TesterBusIf().getSystemTypeName() != "VTAP"){ 
	    PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, segNum, I2C_CTL_BITS | 0xE2); //Clear bank 1
	    WaitWithSlotWrite(100, InsSlot);
	    PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, segNum, I2C_CTL_BITS | 0xE4); //Clear bank 2
	    WaitWithSlotWrite(100, InsSlot);
	  }
	  else if (masterSDU==32){ //only if we have a second Ima
	    PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, segNum, I2C_CTL_BITS | 0xE2); //Clear bank 1
	    WaitWithSlotWrite(100, InsSlot);
	  }

      //Create bits for selecting testSlot
      signed int byte0 = 0xE0 | (int((InsSlot & 0x1F) / 8) << 1);        //Which MUX - 0xE0, 0xE2, 0xE4
      signed int byte1 = (1 << (InsSlot & 0x7)) << I2C_WR_BYTE1_OFFSET;  //Shift slot into byte1

      if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP"){ 
        byte0 = 0xE0 | (int(((InsSlot-1) & 0x1F) / 32 ) << 1);        //Which MUX - 0xE0, 0xE2
        byte1 = (1 << ((InsSlot-1) & 0x7)) << I2C_WR_BYTE1_OFFSET;  //Shift slot into byte1

      }

      unsigned int selectBits = I2C_CTL_BITS | byte1 | byte0;

      //Set up I2C MUX on MainStreet to talk to instrument slot
      PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, segNum, selectBits);
      WaitWithSlotWrite(100, InsSlot);
	  //////////////////////////////////////////////////////////////////////////////////

      //Base address of GPIO is 0x30
      // fixed bit A5 A4 A3 A2 A1 A0 R/W
      //     0     0  1  1  0  0  0  0
	  signed int I2C_WR_Base = I2C_CTL_BITS | 0x30;
	  signed int wrData = 0xa6 << I2C_WR_BYTE1_OFFSET;  //Relays are connected with LOW

	  //write data where
	  // 0x3d00a718
	  //   3d       = setup for i2c
	  //     00     = byte 2 unused
	  //       a6   = byte 1 WR data - GPIO0(LED), GPIO3, GPIO4 and GPIO6 should be "0"
	  //         30 = byte 0 WR address - A0-A2 and A5 are grounded
	  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, segNum, wrData | I2C_WR_Base);
	  qtmu->WaitWithSlotWrite(1000 * 5, InsSlot);
}

// Connect SmartMatrix relays
void QTMPX_SM_Connect(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	// In DCV:
	//  Each instrument(slot) runs individually.
	//  Parent (calling) method manages delay for legacy instrument relays.
	//  One SegBus for the SmartMatrix, no need for segment loop.
	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::QTMP_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		// Program relay data directly from the given adapterboard ChannelID reference.
		const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
		int rlyData (Phoenix::QTMP_MatrixDefines::calcRlyData(insRelId));
		reg.setResource(mtxRItem);
		reg.write(PHX_QTMP::SPIBUS::SMTX::RLY, rlyData);
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

// Disconnect SmartMatrix relays
void QTMPX_SM_Disconnect(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::QTMP_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
		int rlyData (Phoenix::QTMP_MatrixDefines::calcRlyData(insRelId));
		reg.setResource(mtxRItem);
		rlyData &= 0xff00; //to open the relay
		reg.write(PHX_QTMP::SPIBUS::SMTX::RLY, rlyData);
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}

// Connect SmartMatrix MiscX relay
void QTMPX_SM_Connect_x(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::QTMP_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
		int rlyData (0x4040);
		reg.setResource(mtxRItem);
		reg.write(PHX_QTMP::SPIBUS::SMTX::RLY, rlyData);
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

// Disconnect SmartMatrix MiscX relay
void QTMPX_SM_Disconnect_x(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::QTMP_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
		int rlyData (0x4040);
		reg.setResource(mtxRItem);
		rlyData &= 0xff00; //to open the relay
		reg.write(PHX_QTMP::SPIBUS::SMTX::RLY, rlyData);
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}

//---------------------------------------------------------------------
// QTMPXck_DutIO_Interconnect_Test
//---------------------------------------------------------------------
bool QTMPXck_DutIO_Interconnect_Test(int slot)
{
	tester->DLogTestSubtitle("Qtmu Dut Interconnect test");

	bool rtnBool = true;
	char breakString[256];

	int rval = 0;
	char comment[256];
	int relay_time = 7;
	UINT InstSlot = slot;
	UINT state;
	int channel, sig;
	unsigned short	limit = 0;

	Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

	std::ostringstream sName;
	sName << "Slot" << InstSlot << "." ;
	string slotName = sName.str();

	QtmuArmParameters ArmImmediateParam, ArmTriggerParam;
	QtmuRiseParameters RiseParam;

	// Set arm parameters
	ArmImmediateParam.ArmingMode = ArmImmediate;
	ArmImmediateParam.TimeDelay  = 0.0;
	ArmImmediateParam.EventDelay = 0;

	ArmTriggerParam.ArmingMode = ArmTriggerPath;
	ArmTriggerParam.TimeDelay  = 0.0;
	ArmTriggerParam.EventDelay = 0;

	//Setup finger card GPIO
	FingerCardSetup(slot);

	// connect TEST_CON to Fingerboard
	qtmu->SetRegister(InstSlot, QTMU_MISC_RLYS,(unsigned short int) 0x030);
	qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

	//switch drive high and low
	qtmu->SetRegister(InstSlot, QTMU_SELF_SEL, (unsigned short int) 0x3); // Set TEST_CON circuit to drive high
	qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
	qtmu->SetRegister(InstSlot, QTMU_SELF_SEL, (unsigned short int) 0x0); // Set TEST_CON circuit to drive low
	qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

	for (int test_num = 0; test_num < 12; ++test_num)
	{
		channel = (test_num / 3) + 1;
		sig = test_num % 3;

		// Setup the connections and measurement parameters needed to take a measurement
		RiseParam.Samples = 1;
		qtmu->SetRiseMode (InstSlot, signalMap[test_num], &RiseParam);

		if (sig == 2) //trigger input
		{
			ArmTriggerParam.ArmingParameters.ArmTriggerParameters.ArmingEdge = RisingEdge;
			ArmTriggerParam.ArmingParameters.ArmTriggerParameters.TriggerChannel = triggerMap[channel - 1];
			qtmu->SetArmMode (InstSlot, signalMap[test_num], &ArmTriggerParam);
			qtmu->SetVtrig (InstSlot, signal_nums[test_num], 1.0);
			qtmu->ConnectDirectPath(InstSlot, signalMap[test_num], FilterNotSpecified, QTMU_MIN_DIRECT_PATH_VOLTAGE, QTMU_MAX_DIRECT_PATH_VOLTAGE);
		}
		else
		{
			qtmu->SetArmMode (InstSlot, signalMap[test_num], &ArmImmediateParam);
			qtmu->SetVoh (InstSlot, signal_nums[test_num], 1.0);
			qtmu->SetVol (InstSlot, signal_nums[test_num], 1.0);
		}

		// Connect 2.8V direct path
		qtmu->ConnectDirectPath(InstSlot, signal_nums[test_num], FilterNotSpecified, QTMU_MIN_DIRECT_PATH_VOLTAGE, QTMU_MAX_DIRECT_PATH_VOLTAGE);
		qtmu->ConnectDutPath(InstSlot, signal_nums[test_num]);

		// Set TEST_CON circuit to drive high
		qtmu->SetRegister(InstSlot, QTMU_SELF_SEL, (unsigned short int) 0x3);
		qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

		//Closed Test
		Core::Resource sm_rsrcs; //will be used later in Open test
		for (int sm_num = 0; sm_num < 6; ++sm_num)
		{
			std::ostringstream sm_relay;
			sm_relay << slotName << "TMU_" << channel << "_" << sm_port_names[sm_num] << signal_name[sig] ;
		    const Core::Resource sm_relay_rsrc(sm_relay.str());
		    sm_rsrcs += sm_relay_rsrc;

	    	//close SmartMatrix relay
	    	QTMPX_SM_Connect(sm_relay_rsrc);
			qtmu->WaitWithSlotWrite(1000 * relay_time, slot);

	        rval = (qtmu->Start(InstSlot, signalMap[test_num]) != STISTATUS_OK);
	        StiIDriver::WaitWithSlotWrite(1000, slot);  // allow level DACs to settle.

			QtmuReadComparatorState(InstSlot, signalMap[test_num], &state);

			if (sig == 2)		//Trigger
				limit = 0x1;
			else				//Start, Stop
				limit = 0x6;

	        if (rval)
	        {
	        	sprintf(comment,"TMU_%d_%s%s: failed on start measurement", channel, sm_port_names[sm_num], signal_name[sig]);
	        	tester->DLogFailMessage(slot, channel, AUTONUM, " SmartMatrix Closed Test - ", comment);
	        }

	    	sprintf(comment, " channel%d relay %s%s - checking comparator state", channel, sm_port_names[sm_num], signal_name[sig]);
	    	rtnBool &= tester->DLog(AUTONUM, "SmartMatrix Closed Test", state, limit, limit, U_HEX16, comment, slot, channel);

        	sprintf(breakString, "closed SMUX relay is TMU_%d_%s%s", channel, sm_port_names[sm_num], signal_name[sig]);
        	DCV::GenericDlog::Breakpoint(breakString);

	    	//open SmartMatrix relay
	    	QTMPX_SM_Disconnect(sm_relay_rsrc);
			qtmu->WaitWithSlotWrite(1000 * relay_time, slot);

		}

		//Open Test
		//first
		limit = 0;
		qtmu->DisconnectPath(InstSlot, signal_nums[test_num]);
		qtmu->ConnectDirectPath(InstSlot, signal_nums[test_num], FilterNotSpecified, QTMU_MIN_DIRECT_PATH_VOLTAGE, QTMU_MAX_DIRECT_PATH_VOLTAGE);

    	//close SmartMatrix relays
    	QTMPX_SM_Connect(sm_rsrcs);
		qtmu->WaitWithSlotWrite(1000 * relay_time, slot);

        rval = (qtmu->Start(InstSlot, signalMap[test_num]) != STISTATUS_OK);
        StiIDriver::WaitWithSlotWrite(1000, slot);  // allow level DACs to settle.

		QtmuReadComparatorState(InstSlot, signalMap[test_num], &state);

        if (rval)
        {
        	sprintf(comment,"channel%d%s: failed on start measurement", channel, signal_name[sig]);
        	tester->DLogFailMessage(slot, channel, AUTONUM, "SmartMatrix Open Test1 - ", comment);
        }

    	sprintf(comment, " channel%d%s - checking comparator state", channel, signal_name[sig]);
    	rtnBool &= tester->DLog(AUTONUM, "SmartMatrix Open Test1", state, limit, limit, U_HEX16, comment, slot, channel);

    	sprintf(breakString, "DUT relay of channel%d%s is open", channel, signal_name[sig]);
    	DCV::GenericDlog::Breakpoint(breakString);

        //second
        qtmu->ConnectDutPath(InstSlot, signal_nums[test_num]);

		std::ostringstream sm_AltA;
		sm_AltA << slotName << "TMU_" << channel << "_AltA" << signal_name[sig] ;
	    const Core::Resource sm_AltA_rsrc(sm_AltA.str());

		std::ostringstream sm_AltB;
		sm_AltB << slotName << "TMU_" << channel << "_AltB" << signal_name[sig] ;
	    const Core::Resource sm_AltB_rsrc(sm_AltB.str());

    	//open SmartMatrix relays
    	QTMPX_SM_Disconnect(sm_rsrcs);
		qtmu->WaitWithSlotWrite(1000 * relay_time, slot);

    	//close SmartMatrix MiscX relay
    	QTMPX_SM_Connect_x(sm_AltA_rsrc);
		qtmu->WaitWithSlotWrite(1000 * relay_time, slot);

        rval = (qtmu->Start(InstSlot, signalMap[test_num]) != STISTATUS_OK);
        StiIDriver::WaitWithSlotWrite(1000, slot);  // allow level DACs to settle.

		QtmuReadComparatorState(InstSlot, signalMap[test_num], &state);

        if (rval)
        {
        	sprintf(comment,"channel%d%s: failed on start measurement", channel, signal_name[sig]);
        	tester->DLogFailMessage(slot, channel, AUTONUM, "SmartMatrix Open Test2 - ", comment);
        }

    	sprintf(comment, " channel%d%s - checking comparator state", channel, signal_name[sig]);
    	rtnBool &= tester->DLog(AUTONUM, "SmartMatrix Open Test2", state, limit, limit, U_HEX16, comment, slot, channel);

    	sprintf(breakString, "all SmartMatrix relays of channel%d%s are open except MiscX", channel, signal_name[sig]);
    	DCV::GenericDlog::Breakpoint(breakString);

        //third
    	//close SmartMatrix AltA relay
    	QTMPX_SM_Connect(sm_AltA_rsrc);
		qtmu->WaitWithSlotWrite(1000 * relay_time, slot);

    	//close SmartMatrix AltB relay
    	QTMPX_SM_Connect(sm_AltB_rsrc);
		qtmu->WaitWithSlotWrite(1000 * relay_time, slot);

		//open SmartMatrix MiscX relay
		QTMPX_SM_Disconnect_x(sm_AltA_rsrc);
		qtmu->WaitWithSlotWrite(1000 * relay_time, slot);

        rval = (qtmu->Start(InstSlot, signalMap[test_num]) != STISTATUS_OK);
        StiIDriver::WaitWithSlotWrite(1000, slot);  // allow level DACs to settle.

		QtmuReadComparatorState(InstSlot, signalMap[test_num], &state);

        if (rval)
        {
        	sprintf(comment,"channel%d%s: failed on start measurement", channel, signal_name[sig]);
        	tester->DLogFailMessage(slot, channel, AUTONUM, "SmartMatrix Open Test3 - ", comment);
        }

    	sprintf(comment, " channel%d%s - checking comparator state", channel, signal_name[sig]);
    	rtnBool &= tester->DLog(AUTONUM, "SmartMatrix Open Test3", state, limit, limit, U_HEX16, comment, slot, channel);

    	sprintf(breakString, "all SmartMatrix relays of channel%d%s are open except AltA and AltB", channel, signal_name[sig]);
    	DCV::GenericDlog::Breakpoint(breakString);

        //Disconnect all open relays
    	//open SmartMatrix AltA relay
    	QTMPX_SM_Disconnect(sm_AltA_rsrc);
		qtmu->WaitWithSlotWrite(1000 * relay_time, slot);

    	//open SmartMatrix AltB relay
    	QTMPX_SM_Disconnect(sm_AltB_rsrc);
		qtmu->WaitWithSlotWrite(1000 * relay_time, slot);

    	qtmu->DisconnectPath(InstSlot, signal_nums[test_num]);

    	// Set TEST_CON circuit to drive low
    	qtmu->SetRegister(InstSlot, QTMU_SELF_SEL, (unsigned short int) 0x0);
	}

	// disconnect TEST_CON to Fingerboard
	qtmu->SetRegister(InstSlot, QTMU_MISC_RLYS,(unsigned short int) 0x020);
	qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

	return rtnBool;
}

//---------------------------------------------------------------------
// Qtmuck_DutIO_Interconnect_Test
//---------------------------------------------------------------------
bool Qtmuck_DutIO_Interconnect_Test(int slot)
{
  tester->DLogTestSubtitle("Qtmu Dut Interconnect test");
  bool pass_overall = true;
  UINT InstSlot = slot;
  Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  int chickletSlot = instrumentSlotToLbSlot(slot);
  char chickletSlotStr[32];
  if (slot == chickletSlot) {
    chickletSlotStr[0] = '\0';
  } else {
    snprintf(chickletSlotStr, sizeof(chickletSlotStr), "Chicklet Slot %d", chickletSlot);
  }

  // Turn the Chicklet driver off to avoid current when closing the relays:
  QtmuChicklet_Disconnect(InstSlot);

  g_pmu->close_local_ground_sense(InstSlot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Make sure the OVI is off before connecting
  g_pmu->gate_off(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Connect OVI 2/34/66/98, chan 2, to all chicklets for this cage
  g_pmu->connect_channel(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Close the Chicklet OVI FETs
  QtmuChicklet_ConnectOvi(InstSlot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_CHICKLET_DELAY, slot);

  for (UINT channel = 1; channel <= 12; channel++)
  {
      // Connect the direct path, to get the 50 ohm load.
      qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
        QTMU_MIN_DIRECT_PATH_VOLTAGE,
        QTMU_MAX_DIRECT_PATH_VOLTAGE);
      qtmu->ConnectDutPath(slot, channel);

      // Force zero volts over the selected direct path
      g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
                   0.0,16.0, 
                   QTMU_DUTIO_ICLAMP,0.1,
                   DcvPmu::ForceVoltage);
      g_pmu->set_measure_mode_current(InstSlot,QTMU_DUTIO_OVI_CHANNEL,1.0);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      g_pmu->gate_on(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);
      double izero;
      g_pmu->measure_average(InstSlot, QTMU_DUTIO_OVI_CHANNEL, 10, SAMPLE_PERIOD_MINIMUM, &izero);

      // Force a positive test voltage via the loadboard
      g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
                   QTMU_DUTIO_VOLTAGE,16.0, 
                   QTMU_DUTIO_ICLAMP,0.1,
                   DcvPmu::ForceVoltage);
      g_pmu->set_measure_mode_current(InstSlot,QTMU_DUTIO_OVI_CHANNEL,1.0);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      g_pmu->gate_on(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);
      double ipos;
      g_pmu->measure_average(InstSlot, QTMU_DUTIO_OVI_CHANNEL, 10, SAMPLE_PERIOD_MINIMUM, &ipos);

      // Calculate the impedance
      // Avoid divide-by zero and/or ridiculously large values
      double measI = fabs(ipos - izero);
      double measR = 99.9999999E+6;
      if (measI > (QTMU_DUTIO_VOLTAGE / measR))
      {
        measR = QTMU_DUTIO_VOLTAGE / measI;
      }
      if (tester->IsEmulating())
      {
        measR = QTMU_DUTIO_DIRECT_RESISTANCE_TGT;
      }

      char msg[512];
      sprintf(msg, "%s DutIO relay closed",
        qtmu_channel_names[channel]);

      int testID = 1000000;
      pass_overall &= tester->DLog(testID, msg, measR,
        QTMU_DUTIO_DIRECT_RESISTANCE_MIN,
        QTMU_DUTIO_DIRECT_RESISTANCE_MAX, U_Ohms, 
        chickletSlotStr, slot, static_cast<int>(channel));   // SPR 127074

      // Force zero volts over the selected direct path
      g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
                   0.0,16.0, 
                   QTMU_DUTIO_ICLAMP,0.1,
                   DcvPmu::ForceVoltage);
      g_pmu->set_measure_mode_current(InstSlot,QTMU_DUTIO_OVI_CHANNEL,1.0);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      qtmu->DisconnectPath(slot, channel);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  } // end for (channel)

  for (UINT channel = 1; channel <= 12; channel++)
  {
    // Make sure the IO relays are open
    qtmu->DisconnectPath(slot, channel);
    // Connect the 100V path, so there is a 1M ohm load
    // on the other side of each IO relay.
    qtmu->ConnectBufferedPath(slot, channel, Filter100KHz,
      QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
      QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
  }
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Measure relay leakage, with DUT relay open.
  //
  // Since all of the channels are shorted on the Chicklet,
  // this loop isolates stuck-closed relays by putting
  // 50 ohms to ground on the other side of the relay
  // being measured, and 1Mohm to ground on the others.

  for (UINT channel = 1; channel <= 12; channel++)
  {
      // Connect the Direct (2.5V) path, so there is 50 ohms 
      // to ground on the other side of the IO relay.
      // The 50 ohm resistor will not affect the measurement
      // unless the relay is stuck closed.

     qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
       QTMU_MIN_DIRECT_PATH_VOLTAGE,
        QTMU_MAX_DIRECT_PATH_VOLTAGE);

      // Force a positive test voltage via the loadboard
     g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
                  QTMU_DUTIO_VOLTAGE,16.0, 
                  QTMU_DUTIO_OPEN_LEAKAGE_ICLAMP,QTMU_DUTIO_OPEN_LEAKAGE_IRANGE,
                  DcvPmu::ForceVoltage);
     g_pmu->set_measure_mode_current(InstSlot,QTMU_DUTIO_OVI_CHANNEL,QTMU_DUTIO_OPEN_LEAKAGE_IRANGE);

      g_pmu->gate_on(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHICKLET_LEAKAGE_SETTLE_TIME, slot);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);
      double measI;
      g_pmu->measure_average(InstSlot, QTMU_DUTIO_OVI_CHANNEL,10, SAMPLE_PERIOD_MINIMUM, &measI);

      char msg[512];
      sprintf(msg, "%s DutIO relay open leakage",
        qtmu_channel_names[channel]);

      int testID = 1010000;
      pass_overall &= tester->DLog(testID, msg, measI,
        QTMU_DUTIO_OPEN_LEAKAGE_MIN,
        QTMU_DUTIO_OPEN_LEAKAGE_MAX, U_A, 
        chickletSlotStr, slot, static_cast<int>(channel));   // SPR 127074

      // Force zero volts over the selected direct path
      g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
                   0.0,16.0, 
                   QTMU_DUTIO_OPEN_LEAKAGE_ICLAMP,QTMU_DUTIO_OPEN_LEAKAGE_IRANGE,
                   DcvPmu::ForceVoltage);
      g_pmu->set_measure_mode_current(InstSlot,QTMU_DUTIO_OVI_CHANNEL,QTMU_DUTIO_OPEN_LEAKAGE_IRANGE);

		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Switch back to the 1 Meg ohm resistor
      qtmu->ConnectBufferedPath(slot, channel, Filter100KHz,
        QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
        QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);

  } // end for (channel)

  // Make sure the IO relays are all open
  for (UINT channel = 1; channel <= 12; channel++)
  {
    qtmu->DisconnectPath(slot, channel);
  }

  // Disconnect OVI from Loadboard
  g_pmu->gate_on(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
  g_pmu->open_local_ground_sense(InstSlot);
  g_pmu->open_relay_cal_bus(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
  g_pmu->disconnect_channel(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Disconnect the FETs and buffers and turn off the LED
  QtmuChicklet_Disconnect(InstSlot);

  return pass_overall ? true : false;

} // end Qtmuck_DutIO_Interconnect_Test()


//---------------------------------------------------------------------
//   Qtmuck_Chicklet_Circuit_Test()
//---------------------------------------------------------------------
// This tests the Chicklet buffer, Chicklet FET,
// Qtmu board "QTMU_DUT_TEST_SIG" signal,
// and Qtmu board K1 relay (path of "QTMU_DUT_TEST_SIG" signal).
//
//   1) Buffer output enable/disable
//   2) Buffer drive low/drive high
//   3) OVI FET enable/disable
//
//   "./ ." = relay (open)      ".__." = relay (closed)
//   "( )"  = FET (open)        "(X)"  = FET   (closed)
//   "51"   = 51 ohm resistor (effectively parallel = 51.1/12.0 ohms)

//   | -- Qtmu ---|LB|-------- Chicklet --------|LB|-------- OVI -------- |
//   |
//   |                 Buffers         FETS
//   |                  (12x)          (2x)
//   |                   |\   +-51-+--(X)-------|--|-./ .-+--------- Force 
//   | DUT    DT         | \  +-51-+   |                  |
//   | Test -./ .-|--|---+  +-+-51-+   +-- FET            +-./ .-+ Kelvin
//   | signal            | /  +-51-+   |  enable                 | Relay
//   |                   |/|  +...-+   |                         |
//   |                     |  +-51-+--(X)-------|--|-./ .--------+-- Sense
//   |                     |       
//   |                     +-- Output Enable
//   |

//---------------------------------------------------------------------
//  Qtmuck_Chicklet_Circuit_Test()
//---------------------------------------------------------------------
bool Qtmuck_Chicklet_Circuit_Test(UINT InstSlot)
{
  tester->DLogTestSubtitle("Qtmu Chicklet Circuit test");
  int  slot = InstSlot;
  bool pass_overall = true;
  Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  int chickletSlot = instrumentSlotToLbSlot(slot);
  char chickletSlotStr[32];
  if (slot == chickletSlot) {
    chickletSlotStr[0] = '\0';
  } else {
    snprintf(chickletSlotStr, sizeof(chickletSlotStr), "Chicklet Slot %d", chickletSlot);
  }

  for (UINT channel = 1; channel <= 12; channel++)
  {
    // Connect the 100V path, to make sure the 50 ohm loads are off.
    qtmu->ConnectBufferedPath(slot, channel, Filter100KHz,
      QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
      QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
    qtmu->DisconnectPath(slot, channel);
  }

  // Turn the Chicklet driver off to avoid current when closing the relays:
  QtmuChicklet_Disconnect(InstSlot);

  g_pmu->close_local_ground_sense(InstSlot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Make sure the OVI is off before connecting
  g_pmu->gate_off(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Connect OVI 2/34/66/98, chan 2, to all chicklets for this cage
  g_pmu->connect_channel(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Turn both the Chicklet Buffer and the Chicklet OVI FETs on
  QtmuChicklet_SetPort(InstSlot, Buffer_On, Buffer_On, Ovi_On);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_CHICKLET_DELAY, slot);

  // Set the Qtmu DT (DUT_Test) relay closed, signal low:
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestLoadboard, 0);

  //-------------------------------------------------------------------
  // "Chicklet FET test"
  //-------------------------------------------------------------------
  //
  // | -- Qtmu ---|LB|------ Chicklet --------------|LB|------- OVI ----------|
  // |
  // |                              FETS    FETS                                      
  // |               Buffers        (2x)     K1
  // |                (12x)  +-51-+  K3  +--(X)-----:--:-.__.-+--------- Force 
  // |                 |\    +-51-+-(X)--+   |                |
  // | DUT    DT       | \   +-51-+      +   |                |
  // | Test -.__.-:--:-+  +--+           |   +-- FET (on)     +-./ .-+ Kelvin
  // | signal          | /   +-51-+  K4  +   |  enable               | Relay
  // |         Output  |/|   +-51-+-(X)--+   |                       |
  // |         Enable ---+   +-51-+      +--(X)-----:--:-.__.--------+-- Sense
  // |                                   |   K2                                       
  // |  --./ .----:--:-------------------+
  // |   DutIO relay (12x) ... ----------+                                           
  // |  --./ .----:--:-------------------+
  //-------------------------------------------------------------------

  //-------------------------------------------------------------------
  // Buffer VOL
  //-------------------------------------------------------------------
  // DUT Test signal low, all paths closed except DUT IO.
  // OVI should see 4 ohm resistor to buffer driving low (0.0V)
  // Dut IO relays are open, not part of this test
  //-------------------------------------------------------------------

  g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
               QTMU_CHICKLET_BUFFER_VCLAMP_HI,16.0, 
               QTMU_CHICKLET_BUFFER_CURRENT,0.1,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(InstSlot,QTMU_DUTIO_OVI_CHANNEL,16.0);

  g_pmu->gate_on(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  {
    char msg[512];
    sprintf(msg,     "Chicklet Buffer VOL");

    g_pmu->gate_on(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
    double measV;
    g_pmu->measure_average(InstSlot, QTMU_DUTIO_OVI_CHANNEL, 10, SAMPLE_PERIOD_MINIMUM, &measV);

    if (tester->IsEmulating()) {
      measV = QTMU_CHICKLET_BUFFER_VOL_TGT;
    }

    pass_overall &= tester->DLog(400000, msg, measV,
      QTMU_CHICKLET_BUFFER_VOL_MIN,
      QTMU_CHICKLET_BUFFER_VOL_MAX, U_V,
      chickletSlotStr, slot, 0);
  }

  g_pmu->gate_off(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  //-------------------------------------------------------------------
  // DT relay open (stuck closed?)
  //-------------------------------------------------------------------
  // DUT Test signal high, but Qtmu DT relay open.
  // (terminator pulls it low)
  // OVI should see 4 ohm resistor to buffer driving low (0.0V)
  // Dut IO relays are open, not part of this test
  //-------------------------------------------------------------------

  // SPR 126460: Eliminate triangle-shaped signal as follows:
  // With the signal low, open the Qtmu DT (Dut_Test) relay;
  // The signal at the chicklet stays low (internal U1 pulldown).
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestDisconnect, 0);

  // With the Qtmu DT (DUT_Test) relay open, drive the DT signal high:
  // (chicklet should not go high unless the relay is stuck closed)
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestDisconnect, 3);

  g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
               QTMU_CHICKLET_BUFFER_VCLAMP_HI,16.0, 
               QTMU_CHICKLET_BUFFER_CURRENT,0.1,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(InstSlot,QTMU_DUTIO_OVI_CHANNEL,16.0);

  {
    char msg[512];
    sprintf(msg, "Qtmu K1 Relay test");

    g_pmu->gate_on(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
    double measV;
    g_pmu->measure_average(InstSlot, QTMU_DUTIO_OVI_CHANNEL, 10, SAMPLE_PERIOD_MINIMUM, &measV);
    if (tester->IsEmulating()) {
      measV = QTMU_CHICKLET_BUFFER_VOL_TGT;
    }

    pass_overall &= tester->DLog(410000, msg, measV,
      QTMU_CHICKLET_BUFFER_VOL_MIN,
      QTMU_CHICKLET_BUFFER_VOL_MAX, U_V,
      chickletSlotStr, slot, 0);
  }

  g_pmu->gate_off(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  //-------------------------------------------------------------------
  //-------------------------------------------------------------------
  // Buffer VOH
  //-------------------------------------------------------------------
  // DUT Test signal high, all paths closed except DUT IO.
  // OVI should see 4 ohm resistor to buffer driving high (3.3V)
  // Dut IO relays are open, not part of this test
  //-------------------------------------------------------------------

  // Set the Qtmu DT (DUT_Test) relay closed, signal high:
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestLoadboard, 3);

  g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
               -QTMU_CHICKLET_BUFFER_VCLAMP_HI,16.0, 
               -QTMU_CHICKLET_BUFFER_CURRENT,0.1,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(InstSlot,QTMU_DUTIO_OVI_CHANNEL,16.0);

  {
    char msg[512];
    sprintf(msg,     "Chicklet slot %d Buffer VOH", chickletSlot);

    g_pmu->gate_on(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
    double measV;
    g_pmu->measure_average(InstSlot, QTMU_DUTIO_OVI_CHANNEL, 10, SAMPLE_PERIOD_MINIMUM, &measV);
    if (tester->IsEmulating()) {
      measV = QTMU_CHICKLET_BUFFER_VOH_TGT;
    }

    pass_overall &= tester->DLog(420000, msg, measV,
      QTMU_CHICKLET_BUFFER_VOH_MIN,
      QTMU_CHICKLET_BUFFER_VOH_MAX, U_V,
      chickletSlotStr, slot, 0);
  }

  g_pmu->gate_off(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
  // SPR 126460
  g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
               QTMU_CHICKLET_BUFFER_VCLAMP_HI,16.0, 
               0.0,0.1,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(InstSlot,QTMU_DUTIO_OVI_CHANNEL,16.0);

	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  //-------------------------------------------------------------------
  // Chicklet Buffer fet leakage (K3/K4)
  //-------------------------------------------------------------------
  // DUT Test signal high, all paths closed except DUT IO, Buffer ON
  // OVI should see K3/K4 leakage
  // Dut IO relays are still open, not part of this test
  //-------------------------------------------------------------------
  // This test fails for old (pre-02) chicklets,
  // which did not have K3/K4
  //-------------------------------------------------------------------

  bool chickletHasK3K4 = true;

  // If the chicklet has K3/K4, test them:
  if (chickletHasK3K4)
  {
    // Turn the Chicklet Buffer fets (K3/K4) off
    // Turn the Chicklet Buffer (OE) on
    // leave the Chicklet OVI FETs on
    QtmuChicklet_SetPort(InstSlot,
      /* Buffer OE    */ Buffer_On,
      /* Buffer K3/K4 */ Buffer_Off,
      /* K1,K2        */ Ovi_On);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_CHICKLET_DELAY, slot);

    double leakageVoltage[] = { QTMU_CHICKLET_HIGHV_LEAKAGE_VOLTAGES };
    UINT num_leakageVoltages = sizeof(leakageVoltage) / sizeof(leakageVoltage[0]);

    // Measure Chip leakage with output FETs open

    for (UINT v = 0; v < num_leakageVoltages; v++)
    {
      double forceV = leakageVoltage[v];

      g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
                   forceV,16.0, 
                   QTMU_CHICKLET_LEAKAGE_ICLAMP,QTMU_CHICKLET_LEAKAGE_IRANGE,
                   DcvPmu::ForceVoltage);
      g_pmu->set_measure_mode_current(InstSlot,QTMU_DUTIO_OVI_CHANNEL,QTMU_CHICKLET_LEAKAGE_IRANGE);

		qtmu->WaitWithSlotWrite(1000 * QTMU_CHICKLET_LEAKAGE_SETTLE_TIME, slot);

      {
        char msg[512];
        sprintf(msg, "Chicklet Leakage @%4.1fV OE:On K3K4:Open", forceV);

        g_pmu->gate_on(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);
        double measI;
        g_pmu->measure_average(InstSlot, QTMU_DUTIO_OVI_CHANNEL, 10, SAMPLE_PERIOD_MINIMUM, &measI);
        if (tester->IsEmulating()) {
          measI = QTMU_CHICKLET_LEAKAGE_TGT;
        }

        int testID = (v) ? AUTONUM : 430000;
        pass_overall &= tester->DLog(testID, msg, measI,
          QTMU_CHICKLET_LEAKAGE_MIN,
          QTMU_CHICKLET_LEAKAGE_MAX, U_A,
          chickletSlotStr, slot, 0);
      }
    } // end for (int v)

    // Back to 0V between tests
    g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
                 0.0,16.0, 
                 QTMU_CHICKLET_LEAKAGE_ICLAMP,QTMU_CHICKLET_LEAKAGE_IRANGE,
                 DcvPmu::ForceVoltage);
    g_pmu->set_measure_mode_current(InstSlot,QTMU_DUTIO_OVI_CHANNEL,QTMU_CHICKLET_LEAKAGE_IRANGE);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

  } // end if (chickletHasK3K4)

  //-------------------------------------------------------------------
  // Chicklet Buffer OE leakage with OE disabled
  //-------------------------------------------------------------------
  // DUT Test signal high, all paths closed except DUT IO,
  // Buffer OE disabled, buffer K3/K4 closed.
  // OVI should see chip OE leakage
  // Dut IO relays are still open, not part of this test
  //
  // This test works as-is for old (pre-02) chicklets,
  // which did not have K3/K4
  //
  //-------------------------------------------------------------------

  // Turn the Chicklet Buffer (OE) on
  // Turn the Chicklet Buffer fets off
  // leave the Chicklet OVI FETs on
  QtmuChicklet_SetPort(InstSlot,
    /* Buffer OE    */ Buffer_Off,
    /* Buffer K3/K4 */ Buffer_On,
    /* OVI          */ Ovi_On);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_CHICKLET_DELAY, slot);

  double leakageVoltage[] = { QTMU_CHICKLET_LOWV_LEAKAGE_VOLTAGES };
  UINT num_leakageVoltages = sizeof(leakageVoltage) / sizeof(leakageVoltage[0]);

  // Measure Chip leakage with buffer off

  for (UINT v = 0; v < num_leakageVoltages; v++)
  {
    double forceV = leakageVoltage[v];

    g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
                 forceV,16.0, 
                 QTMU_CHICKLET_LEAKAGE_ICLAMP,QTMU_CHICKLET_LEAKAGE_IRANGE,
                 DcvPmu::ForceVoltage);
    g_pmu->set_measure_mode_current(InstSlot,QTMU_DUTIO_OVI_CHANNEL,QTMU_CHICKLET_LEAKAGE_IRANGE);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

    {
      char msg[512];
      sprintf(msg, "Chicklet slot %d Leakage @%4.1fV OE:Off K3K4:%s",
        chickletSlot, forceV, chickletHasK3K4 ? "Closed" : "None");

      g_pmu->gate_on(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);
      double measI;
      g_pmu->measure_average(InstSlot, QTMU_DUTIO_OVI_CHANNEL, 10, SAMPLE_PERIOD_MINIMUM, &measI);
      if (tester->IsEmulating()) {
        measI = QTMU_CHICKLET_LEAKAGE_TGT;
      }

      int testID = (v) ? AUTONUM : 440000;
      pass_overall &= tester->DLog(testID, msg, measI,
        QTMU_CHICKLET_LEAKAGE_MIN,
        QTMU_CHICKLET_LEAKAGE_MAX, U_A,
        chickletSlotStr, slot, 0);

    }
  } // end for (int v)

  // Back to 0V between tests
  g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
               0.0,16.0, 
               QTMU_CHICKLET_LEAKAGE_ICLAMP,QTMU_CHICKLET_LEAKAGE_IRANGE,
               DcvPmu::ForceVoltage);
  g_pmu->set_measure_mode_current(InstSlot,QTMU_DUTIO_OVI_CHANNEL,QTMU_CHICKLET_LEAKAGE_IRANGE);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

  // Measure voltage drop at the leakage measurement values:

  for (UINT v = 0; v < num_leakageVoltages; v++)
  {
    double forceV = leakageVoltage[v];

    g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
                 forceV,16.0, 
                 QTMU_CHICKLET_LEAKAGE_ICLAMP,QTMU_CHICKLET_LEAKAGE_IRANGE,
                 DcvPmu::ForceVoltage);
    g_pmu->set_measure_mode_voltage(InstSlot,QTMU_DUTIO_OVI_CHANNEL,16.0);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

    {
      char msg[512];
      sprintf(msg,   "Chicklet slot %d Voltage @%4.1fV OE:Off"          ,
        chickletSlot, forceV);

      g_pmu->gate_on(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
      double measV;
      g_pmu->measure_average(InstSlot, QTMU_DUTIO_OVI_CHANNEL, 10, SAMPLE_PERIOD_MINIMUM, &measV);
      if (tester->IsEmulating()) {
        measV = forceV;
      }

      int testID = (v) ? AUTONUM : 450000;
      pass_overall &= tester->DLog(testID, msg, measV, 
        forceV - 0.01 * fabs(forceV) - 0.005, // Allow 1% error plus 5mv
        forceV + 0.01 * fabs(forceV) + 0.005, U_V,
        chickletSlotStr, slot, 0);
    }

  } // end for (int v)

  // Discharge any stray capacitance
  
  g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
               0.0,16.0, 
               QTMU_CHICKLET_LEAKAGE_ICLAMP,QTMU_CHICKLET_LEAKAGE_IRANGE,
               DcvPmu::ForceVoltage);
  g_pmu->set_measure_mode_current(InstSlot,QTMU_DUTIO_OVI_CHANNEL,QTMU_CHICKLET_LEAKAGE_IRANGE);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

  // Turn OVI off
  g_pmu->gate_off(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  //-------------------------------------------------------------------
  // OVI FETs OFF (K1K2)
  //-------------------------------------------------------------------
  // DUT Test signal high, all paths closed except DUT IO,
  // Buffer OE is On, Buffer FETS are on (K3K4)
  // OVI should see FET leakage (K1K2)
  //-------------------------------------------------------------------

  QtmuChicklet_SetPort(InstSlot,
    /* Buffer OE    */ Buffer_On,
    /* Buffer K3/K4 */ Buffer_On,
    /* OVI          */ Ovi_Off);
	qtmu->WaitWithSlotWrite(1000 * QTMU_DUTIO_CHICKLET_DELAY, slot);

  for (UINT v = 0; v < num_leakageVoltages; v++)
  {
    double forceV = leakageVoltage[v];

    g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
                 forceV,16.0, 
                 QTMU_CHICKLET_LEAKAGE_ICLAMP,QTMU_CHICKLET_LEAKAGE_IRANGE,
                 DcvPmu::ForceVoltage);
    g_pmu->set_measure_mode_current(InstSlot,QTMU_DUTIO_OVI_CHANNEL,QTMU_CHICKLET_LEAKAGE_IRANGE);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

    char msg[512];
    sprintf(msg,     "Chicklet slot %d Leakage @%4.1fV OE:On K1K2:Open K3K4:%s",
      chickletSlot, forceV, chickletHasK3K4 ? "Closed" : "None");

    g_pmu->gate_on(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);
    double measI;
    g_pmu->measure_average(InstSlot, QTMU_DUTIO_OVI_CHANNEL, 10, SAMPLE_PERIOD_MINIMUM, &measI);
    if (tester->IsEmulating()) {
      measI = QTMU_CHICKLET_LEAKAGE_TGT;
    }

    int testID = (v) ? AUTONUM : 460000;
    pass_overall &= tester->DLog(testID, msg, measI,
      QTMU_CHICKLET_LEAKAGE_MIN,
      QTMU_CHICKLET_LEAKAGE_MAX, U_A,
      chickletSlotStr, slot, 0);
  }

  // Discharge any stray capacitance
  g_pmu->force(InstSlot, QTMU_DUTIO_OVI_CHANNEL,
               0.0,16.0, 
               QTMU_CHICKLET_LEAKAGE_ICLAMP,QTMU_CHICKLET_LEAKAGE_IRANGE,
               DcvPmu::ForceVoltage);
  g_pmu->set_measure_mode_current(InstSlot,QTMU_DUTIO_OVI_CHANNEL,QTMU_CHICKLET_LEAKAGE_IRANGE);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

  // Turn OVI off
  g_pmu->gate_off(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  //-------------------------------------------------------------------
  // Disconnect everything, and turn off the LED
  //-------------------------------------------------------------------

  // Disconnect OVI from Loadboard
  g_pmu->gate_off(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
  g_pmu->open_local_ground_sense(InstSlot);
  g_pmu->open_relay_cal_bus(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
  g_pmu->disconnect_channel(InstSlot, QTMU_DUTIO_OVI_CHANNEL);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Set the Qtmu DT (DUT_Test) relay closed, signal low (reduce noise)
  // SPR 126460:  Relay must be closed to prevent floating CLK input on
  // chicklet buffer U1.
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestLoadboard, 0);

  // Disconnect the FETs and buffers and turn off the LED
  QtmuChicklet_Disconnect(InstSlot);

  return pass_overall ? true : false;

} // end Qtmuck_Chicklet_Circuit_Test()


///////////////////////////////////////////////////////////////////////
// It is intended that the Chicklet LED will be turned ON
// whenever the chicklet is not in the "reset" (all open) state.
//
// If left in a non-open state, the chicklet is likely to interfere
// with other tests which are trying to use the OVI.
// There should not be more than one Qtmu chicklet with the LED on.
///////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////
// QtmuChicklet_SetPort(InstSlot, oe, fets, ovi)
//
//   Sets the Qtmu chicklet port.
//
// Notes:
// 1) Behavior is undefined for non-Qtmu chicklets.

void QtmuChicklet_SetPort(
  UINT               InstSlot,
  QTMU_Buffer_OnOff  bufferOE,
  QTMU_Buffer_OnOff  bufferFETs,
  QTMU_Ovi_OnOff     oviFets
)
{
  // Sets the unused bits (IO_BIT_1-IO_BIT_4)
  // to the default state, i.e. 0.
  UCHAR portVal = 0;

  // Turns the LED on, if anything else is on.
  if (bufferFETs == Buffer_On)  portVal |= ((1 << IO_BIT_5) | (1 << IO_BIT_0));
  if (bufferOE == Buffer_On)    portVal |= ((1 << IO_BIT_6) | (1 << IO_BIT_0));
  if (oviFets == Ovi_On)        portVal |= ((1 << IO_BIT_7) | (1 << IO_BIT_0));

  // The port is inverted
  portVal = ~portVal;

  int chickletSlot = instrumentSlotToLbSlot(InstSlot);
  Chicklet Ilbtm(chickletSlot);
  Ilbtm.WritePort(portVal);

} // end QtmuChicklet_SetPort(InstSlot, oe, fets, ovi)


///////////////////////////////////////////////////////////////////////
// Puts the Chicklet into the calibration configuration,
// i.e. connect the OVI, and disable and disconnect the buffer.
// The LED will be turned on, as explained above.
// For Cal:
void QtmuChicklet_ConnectOvi(UINT InstSlot)
{
  QtmuChicklet_SetPort(InstSlot, Buffer_Off, Buffer_Off, Ovi_On);

} // end QtmuChicklet_ConnectOvi()

///////////////////////////////////////////////////////////////////////
// Puts the Chicklet into an isolated (non-interfering) state,
// i.e. disconnect the OVI, disable and disconnect the buffer.
// This is the desired state for Qtmu chicklets
// which are not currently being used for cal.
// The LED will be off.
// Notes:
// 1) The actual value written to hardware is version-dependent.
void QtmuChicklet_Disconnect(UINT InstSlot)
{
  QtmuChicklet_SetPort(InstSlot, Buffer_Off, Buffer_Off, Ovi_Off);

} // end QtmuChicklet_Disconnect()


//---------------------------------------------------------------------
//  QtmuDcv_SelfTestControl()
//
// Change the setting of the SelfTest output controls,
// including the selftest circuit buffers, fets, and relay,
// plus the DutTestCon output, which connects directly to
// the buffer on the chicklet,
//   relaySelect:  selects which relays to close or open.
//   outSelect:    Value for QTMU_SELF_SEL.field.Self_test_sel
//
void QtmuDcv_SelfTestControl(
  UINT                            slot,
  eQtmuDcv_SelfTestWaveformDCMode relaySelect,
  UINT                            outSelect
)
{
  Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  /////////////////////////////////////////////////////////////////////
  // Open or close the Qtmu DT relay, which connects
  // the qtmu DUT_TEST_CON output signal directly to the chicklet.

  // Set the selftest signals (C1_DUT_TEST_CON and C1_SELF_TEST_CON) low
  // before changing ST2, ST, or DT,
  // to minimize current flow through the relays.
  // (Chicklet schematic has no pullup or pulldown, chip has 50k pulldown)

  {
    reg_qtmu_self_sel qtmu_self_sel;
    qtmu_self_sel.contents = 0;
    // SPR 126460
    // Signal was triangle-shaped, fast rise, open relay (=slow fall), the U1
    // buffer chip did not like the slow-falling signal.  The code now makes
    // the signal fast-fall, then opens the relay, and the chip's internal 50k
    // pulldown holds it low.
    // qtmu_self_sel.field.Self_test_sel = 3; // drive high
    qtmu_self_sel.field.Self_test_sel = 0; // drive low
    qtmu->WriteRegister(slot, QTMU_SELF_SEL, qtmu_self_sel.contents);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
  }

  /////////////////////////////////////////////////////////////////////
  // Switch the high current selftest relay (ST2), buffer FETs (ST),
  // and DutTest (DT).
  //

  {
    reg_qtmu_misc_rlys misc_relays;
    misc_relays.contents  = 0;
    misc_relays.field.W1  = 1;
    misc_relays.field.DT  = QTMU_DT_DUT_TEST_RELAY_OPEN;
    misc_relays.field.W2  = 1;
    misc_relays.field.ST2 = 0;
    misc_relays.field.W3  = 1;
    misc_relays.field.ST  = QTMU_ST_OPEN;

    switch (relaySelect) {
      case QtmuDcv_SelfTestHighCurrent:
         misc_relays.field.ST2 = 1;
         break;
      case QtmuDcv_SelfTestHighVoltage:
         misc_relays.field.ST  = QTMU_ST_TEST_HV;
         break;
      case QtmuDcv_SelfTestLowVoltage:
         misc_relays.field.ST  = QTMU_ST_TEST_CON;
         break;
      case QtmuDcv_SelfTestLoadboard:
         misc_relays.field.DT  = QTMU_DT_DUT_TEST_RELAY_CLOSED;
         break;
      case QtmuDcv_SelfTestDisconnect:
      default:
         break;
    }

    qtmu->WriteRegister(slot, QTMU_MISC_RLYS, misc_relays.contents);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
  }

  // Select the desired Dut Test Con output signal
  {
    reg_qtmu_self_sel qtmu_self_sel;
    qtmu_self_sel.contents = 0;
    qtmu_self_sel.field.Self_test_sel = outSelect;
    qtmu->WriteRegister(slot, QTMU_SELF_SEL, qtmu_self_sel.contents);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
  }

} // end QtmuDcv_SelfTestControl()


