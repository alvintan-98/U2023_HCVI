//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2015-2017 by LTX-Credence, Milpitas, California.                    //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Anthony Thongkham
// Module: CLIPON_DutIoTest.cpp
// Created: May 05, 2015
// Description:
//             Implementation of class for CLIPON DUT I/O functionality test.
//
// History:
//            2015/05/05  Anthony T. Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <cmath>
#include "CLIPON_DutIoTest.h"
#include "libdiags/DcvPmu/DcvPmu.h"
#include "genericDlog.h"							// for GenericDlog::
#include "CLIPON_Check_TestID_Registry.h"			// for CLIPON_ck_Registry
#include "system/diag/SYSTEMDiag.h"					// for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/PHX_CLIPON.h"// for CLIPON registers
#include "UDSDiagSupport.h"
#include "utl_PinML.h"								// for utl_IPinML
#include "testerbus/manager/TesterBusIf.h"			// for Core::TesterBusIf
#include "testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/InstrumentTable.h"	// for InstrumentTable
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "dev/PinGroupFilter.h"
#include "dev/Clipon_DcvUtil.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"

// Define where the registers live to shorten the names being used
using namespace std;
using namespace LTXC;
using namespace DCV;    // for DLOG
using namespace Core;

namespace {

   using namespace LTXC::PHX_CLIPON::SEG1::CPIN;
   using namespace LTXC::PHX_CLIPON;
   // return true is on simulator
   bool isSim() {
      static bool isSim = TesterBusIf::isSimMode();
      return isSim;
   }

   static const unsigned int I2C_CSR_NACKBITS = I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR | I2C_CSR_NSI_ERR | I2C_CSR_RD_ERR | I2C_CSR_WR_ERR;
   static const unsigned int I2C_CSR_SETUP_USR = I2C_CSR_SDA_DLY_WE | I2C_CSR_PORT_WE | 0x10 | I2C_CSR_SPEED_WE;
   static const unsigned int I2C_CSR_SETUP_SYS = I2C_CSR_SDA_DLY_WE | I2C_CSR_PORT_WE | 0x20 | I2C_CSR_SPEED_WE;
   //Initialize value for I2C bus.  To be written to I2C_CSR register.
   //NOTE - the above currently result in:
   //      0x300000 = clear COL_ERR and NAK_ERR bits
   //      0x D0000 = clear NSI_ERR, RD_ERR, and WR_ERR bits
   //      0x   400 = 24nS SDA_DLY
   //      0x    50 = select PORT = 1, i.e. user I2C
   //      0x     4 = select SPEED = 400KHz
   //      0x3D0454;

   static const int32 I2C_INIT_USR = I2C_CSR_NACKBITS | I2C_CSR_SETUP_USR;  //Select user I2C bus.
   static const int32 I2C_INIT_SYS = I2C_CSR_NACKBITS | I2C_CSR_SETUP_SYS;  //Select system I2C bus.

   static const int32 I2C_CTL_BITS = I2C_WR_RD_RST | I2C_WR_START | I2C_WR_STOP | I2C_WR_MODE | (1 << I2C_WR_SHFT_CNT_OFFSET);

   static const unsigned int MS_GPIO_ADDR_ABUS = 0x4A;

   // return THCTL system slot number
   static signed int getThctlSlot(signed int slotNum)
   {
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      translator.systemSlot2physicalCageSlot(slotNum, module);
      return translator.physicalCageSlot2systemSlot(module, 30);
   }

   static bool CLIPON_DUTIO_DEBUG_PRINT = 0;

   // Base test IDs for use by all sub-tests of the Clipon Dut IO chk.  The
   // actual testID in the datalogger will be computed as follows:
   //    testID = base test ID from CLIPON_Check_TestID_Registry.h +
   //             base test ID from this list +
   //             any offset or increment added by the sub-test.
   unsigned int const testIdGpio     = 2000;
   unsigned int const testIdJtag     = 3000;
   unsigned int const testIdSpi      = 4000;
   unsigned int const testIdCalBus   = 5000;
   unsigned int const testIdMisc     = 6000;
   unsigned int const testIdSegBus   = 8000;
   unsigned int const testIdEventBus = 9000;

}; // namespace

//=====================================================

bool CLIPON_DutIoTest::FindFingerBoards(const utl_IPinML& iPins)
{
  bool status=true;
  // Clipon DUT IO Chk uses the SDU fingerboard.  Check for all known FB names.
  vector<std::string> fbNameList = {
    "LTXC_FB_SDU",
    "LTXC_PHX_FINGER_SDU",
    };

  if (isSim()) {
    // Do not check fingerboard ID in sim, because the simulator does not
    // currently support fingerboard configurations on the Mainstreet board.
    return status;
  }

  // Get Slot of the board being tested
  std::vector<int> vSlot;
  DiagSupportLib::GetTargetLocation(vSlot);
  if (vSlot.size() < 1) {
    GenericDlog::DLogFailMessage(-1,0,0,"No slot found","");
    return false;
  }

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  // Loop on all slots of the board being tested
  for (int i=0; i<vSlot.size(); ++i) {
    int iSlot = vSlot[i];
    int module;
    translator.systemSlot2physicalCageSlot(iSlot, module);

    if (DCVAPI::DiagSupportAPI::rightFingerBoard(Phx_digitalUtils::
        getMainStreet(module), iSlot, fbNameList) == false) 
    {
      std::ostringstream buff;
      GenericDlog::DLogFailMessage(iSlot, 0, 0,
        "Finger board does not match what the test expects", "");
      return false;
    }
  }
  return status;
}




//Is this Clipon driving MainStreet?
bool CLIPON_DutIoTest::IsMasterClipon(int testSlot)
{
   vector<int>::iterator Cliponiter;

   //Loop through list of master Clipons
   for (Cliponiter = masterClipons.begin(); Cliponiter != masterClipons.end(); Cliponiter++)
      if (*Cliponiter == testSlot)
         return(true);

   return(false);
}


//
//CLIPON_DutIoTest::TestGPIOBus
//
//This test will check the connectivity of the user DUT board
//register bus from the Clipon up through the Clipon finger board.
//
// There are 16 GPIO ports on the Clipon. In order to test their connectivity,
// we expect to finger board to loop back the sinal from one port to next port, 
// such as port0 loops back on port1, port2 loops back on port3 and etc.
// Due to the finger board limitations, only the first 12 ports can be looped
// back, and the last four ports are all connected to the ground.
// (1) The test for the first 12 ports - 
//     (a) set a selected port are output port, all the rest ports are input ports. 
//     (b) drive one on that selected channel, and read from the read back register
//         to check whether the only selected loop back port receives one.
// (2) The test for port 12 through 15 - 
//     (a) Read the selected port read back register, the slected port must be zero.
//
void CLIPON_DutIoTest::TestGPIOBus(const utl_IPinML &iPins)
{
	unsigned int const test_id = testIdGpio;

	unsigned int	data	= 0;
	bool			is_sim  = LTXC::Core::TesterBusIf().isSimMode();

	using namespace LTXC::PHX_CLIPON::SEG1::COBT;

	GenericDlog::DLogSubtitle("GPIO Chk");

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		int		chan	= rItr.getInstrRelativeId();
		int		slot	= rItr.getSlotId();
		char	message[128];

		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		unsigned reading;

		reg.write(GPIO_IO_SEL, 0xFFFF5555);
		reg.write(GPIO_WR, 0xFFFF5555);
		reading = reg.read(GPIO_RD);

		sprintf(message, "GPIO odd ports are used as output ports and drive high.");
		if (is_sim)
		{
			GenericDlog::DLog(test_id + 10, message, 0x5FFF, 0x5FFF, 0x5FFF,
										U_HEX32, "", slot, chan);
		}
		else
		{
			GenericDlog::DLog(test_id + 10, message, reading, 0x5FFF, 0x5FFF,
										U_HEX32, "", slot, chan);
		}
		reg.write(GPIO_WR, 0xFFFF0000);
		reading = reg.read(GPIO_RD);

		sprintf(message, "GPIO odd ports are used as output ports and drive low.");
		if (is_sim)
		{
			GenericDlog::DLog(test_id + 20, message, 0x0000, 0x0000, 0x0000,
										U_HEX32, "", slot, chan);
		}
		else
		{
			GenericDlog::DLog(test_id + 20, message, reading, 0x0000, 0x0000,
										U_HEX32, "", slot, chan);
		}

		reg.write(GPIO_IO_SEL, 0xFFFFAAAA);
		reg.write(GPIO_WR, 0xFFFFAAAA);
		reading = reg.read(GPIO_RD);

		sprintf(message, "GPIO even ports are used as output ports and drive high.");
		if (is_sim)
		{
			GenericDlog::DLog(test_id + 30, message, 0xAFFF, 0xAFFF, 0xAFFF,
										U_HEX32, "", slot, chan);
		}
		else
		{
			GenericDlog::DLog(test_id + 30, message, reading, 0xAFFF, 0xAFFF,
										U_HEX32, "", slot, chan);
		}

		reg.write(GPIO_WR, 0xFFFF0000);
		reading = reg.read(GPIO_RD);

		sprintf(message, "GPIO even ports are used as output ports and drive low.");
		if (is_sim)
		{
			GenericDlog::DLog(test_id + 40, message, 0x0000, 0x0000, 0x0000,
										U_HEX32, "", slot, chan);
		}
		else
		{
			GenericDlog::DLog(test_id + 40, message, reading, 0x0000, 0x0000,
										U_HEX32, "", slot, chan);
		}

	}
}

//=====================================================

//CLIPON_DutIoTest::TestJTagBus
//
// This test will test JTAG connectivity. There are four wires for each JTAG connections,
// Only TMS and TDI are testable. The wires TCLK and TDO will be ignored in this test.
// The test will provide four pattern combinations from CPIN for those two wires, and check the 
// read back register to verify the loop back signal on CLIP-ON.

static void setJtagData(Core::HWContext &hwc, int slot, bool csr, unsigned data)
{

	Core::Register &reg(hwc.getRegister());

  	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/2));
	reg.setRegisterBus(regBus);

	if (csr)
	{
		reg.write(LTXC::PHX_CLIPON::SEG2::CPIN::JTAG_CSR, data);
	}
	else
	{
		reg.write(LTXC::PHX_CLIPON::SEG2::CPIN::JTAG_WR, data);
	}
}

static void setJtagRB(Core::HWContext &hwc, int slot, unsigned value)
{
	using namespace LTXC::PHX_CLIPON::SEG1::COBT;
	Core::Register &reg(hwc.getRegister());

  	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
	reg.setRegisterBus(regBus);

	reg.write(JTAG_DIAG_RB, value);

}

static unsigned getJtagRB(Core::HWContext &hwc, int slot)
{
	using namespace LTXC::PHX_CLIPON::SEG1::COBT;
	Core::Register &reg(hwc.getRegister());

  	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
	reg.setRegisterBus(regBus);

	unsigned readings = reg.read(JTAG_DIAG_RB);
	return readings;
}


void CLIPON_DutIoTest::TestJTagBus(const utl_IPinML &iPins)
{

	int		test_id = testIdJtag;
	bool	is_sim  = LTXC::Core::TesterBusIf().isSimMode();

	GenericDlog::DLogSubtitle("JTAG Chk");

	using namespace LTXC::PHX_CLIPON::SEG1::COBT;

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	//*******************************************************************************
	// TDO and TCK are not testable, this test will test TDI and TMS only
	//*******************************************************************************

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	unsigned int		data	  = 0;
	unsigned int		mask_rb	  = 0x005;

	const unsigned 	setup[4]  = { 0x0000, 0x00FF, 0xFF00, 0xFFFF};
	const unsigned  expect[4] = { 0x0000, 0x0001, 0x0004, 0x0005};

	// Loop through all selected boards.
	// This iterator selects one pin per board from the pin
	// (resource) list.  That's appropriate, because the cal resistors, and the
	// cal bus relays, are per-board resources.
	for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
	{
		unsigned  testSlot = slotItr.getSlotId();

  		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(testSlot));
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/2));
		reg.setRegisterBus(regBus);
		unsigned	readings;

		// Clear readback register
		setJtagRB(hwc, testSlot, JTAG_DIAG_RB_TRAN_CLR_WE | JTAG_DIAG_RB_TRAN_CLR);

		// Setup JTAG
		setJtagData(hwc, testSlot, true, JTAG_CSR_GLBL_WE  | JTAG_CSR_GLBL_OE0 | JTAG_CSR_PORT_WE |
										 JTAG_CSR_PORT0_EN | JTAG_CSR_SPEED_WE);

		const char * JTAG_DlyName = "JTAG_Dly";
		double JTAG_DlyVal = 100e-6;

		setJtagData(hwc, testSlot, false, 0xFFFF);

		DCVAPI::DiagSupportAPI::secDly(testSlot, JTAG_DlyVal);

		readings = getJtagRB(hwc, testSlot);

		if (readings & (JTAG_DIAG_RB_TCK_HL || JTAG_DIAG_RB_TCK_LH))
		{
			GenericDlog::DLog(test_id + 5, "JTAG_TCK", 1, 1, 1, U_INT, "", testSlot, 0); 
		}
		else
		{
			GenericDlog::DLog(test_id + 5, "JTAG_TCK", 0, 1, 1, U_INT, "", testSlot, 0); 
		}

		for (int m = 0; m < 4; m++)
		{
			char message[80];

			switch(m)
			{
				case 0: sprintf(message, "TMS=0, TDI=0"); break;
				case 1: sprintf(message, "TMS=0, TDI=1"); break;
				case 2: sprintf(message, "TMS=1, TDI=0"); break;
				case 3: sprintf(message, "TMS=1, TDI=1"); break;
			}
			setJtagData(hwc, testSlot, false, setup[m]);

			JTAG_DlyVal = 1e-6;
			DCVAPI::DiagSupportAPI::secDly(testSlot, JTAG_DlyVal);

			readings = getJtagRB(hwc, testSlot) & 0x05;

			GenericDlog::DLog(test_id + 5 * m, message, readings, expect[m], expect[m], U_INT, "", testSlot, 0); 
		}

		// Setup JTAG to stop sending data
		reg.write(SEG2::CPIN::JTAG_CSR, JTAG_CSR_GLBL_WE | JTAG_CSR_PORT_WE | JTAG_CSR_SPEED_WE);
	}
}


//=====================================================

//
//CLIPON_DutIoTest::TestSPIBus
//
// The FPG privides the diagnostic mode for SPI bus checking. Once the Force diag mode is enabled,
// the register SPI_DIAG_CTL allows software to set levels on the four wires, MISO, MOSI, CSN and SCLK.
// The register SPI_DIAG_RB can read back the level settings in register SPI_DIAG_CTL, if the finger board
// is connect those four wires properly.
//
void CLIPON_DutIoTest::TestSPIBus(const utl_IPinML &iPins)
{
	int		test_id = testIdSpi;
	bool	is_sim  = LTXC::Core::TesterBusIf().isSimMode();

	GenericDlog::DLogSubtitle("SPI Bus Chk");

	using namespace LTXC::PHX_CLIPON::SEG1::COBT;

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		int			chan	= rItr.getInstrRelativeId();
		int			slot	= rItr.getSlotId();
		unsigned	reading;

		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		// Enable SPI bus force diag featrues
		reg.write(SPI_DIAG_CTL, SPI_DIAG_CTL_FRC_DIAG_EN_WE | SPI_DIAG_CTL_FRC_DIAG_EN);

		unsigned int write_enable = SPI_DIAG_CTL_FRC_P0_MISO_WE | SPI_DIAG_CTL_FRC_P0_MOSI_WE |
        						 	SPI_DIAG_CTL_FRC_P0_CSN_WE  | SPI_DIAG_CTL_FRC_P0_SCLK_WE;

		const char * SPI_DlyName = "SPI_Dly";
		double SPI_DlyVal = 50e-6;

		for (int n = 0; n < 16; n++)
		{
			unsigned int	reading;
			unsigned int	write_data;
			unsigned int	expect_data = n << 4;
			unsigned int	mask_rb 	= 0x0F0;
			char			message[64];

			switch (n)
			{
				case  0: write_data = 0;
						 sprintf(message, "MISO=0;MOSI=0;CSN=0;SCLK=0;");
						 break;
				case  1: write_data = SPI_DIAG_CTL_FRC_P0_SCLK;
						 sprintf(message, "MISO=0;MOSI=0;CSN=0;SCLK=1;");
						 break;
				case  2: write_data = SPI_DIAG_CTL_FRC_P0_CSN;
						 sprintf(message, "MISO=0;MOSI=0;CSN=1;SCLK=0;");
						 break;
				case  3: write_data = SPI_DIAG_CTL_FRC_P0_CSN  | SPI_DIAG_CTL_FRC_P0_SCLK;
						 sprintf(message, "MISO=0;MOSI=0;CSN=1;SCLK=1;");
						 break;
				case  4: write_data = SPI_DIAG_CTL_FRC_P0_MOSI;
						 sprintf(message, "MISO=0;MOSI=1;CSN=0;SCLK=0;");
						 break;
				case  5: write_data = SPI_DIAG_CTL_FRC_P0_MOSI | SPI_DIAG_CTL_FRC_P0_SCLK;
						 sprintf(message, "MISO=0;MOSI=1;CSN=0;SCLK=1;");
						 break;
				case  6: write_data = SPI_DIAG_CTL_FRC_P0_MOSI | SPI_DIAG_CTL_FRC_P0_CSN;
						 sprintf(message, "MISO=0;MOSI=1;CSN=1;SCLK=0;");
						 break;
				case  7: write_data = SPI_DIAG_CTL_FRC_P0_MOSI | SPI_DIAG_CTL_FRC_P0_CSN |
									  SPI_DIAG_CTL_FRC_P0_SCLK;
						 sprintf(message, "MISO=0;MOSI=1;CSN=1;SCLK=1;");
						 break;
				case  8: write_data = SPI_DIAG_CTL_FRC_P0_MISO;
						 sprintf(message, "MISO=1;MOSI=0;CSN=0;SCLK=0;");
						 break;
				case  9: write_data = SPI_DIAG_CTL_FRC_P0_MISO | SPI_DIAG_CTL_FRC_P0_SCLK;
						 sprintf(message, "MISO=1;MOSI=0;CSN=0;SCLK=1;");
						 break;
				case 10: write_data = SPI_DIAG_CTL_FRC_P0_MISO | SPI_DIAG_CTL_FRC_P0_CSN;
						 sprintf(message, "MISO=1;MOSI=0;CSN=1;SCLK=0;");
						 break;
				case 11: write_data = SPI_DIAG_CTL_FRC_P0_MISO | SPI_DIAG_CTL_FRC_P0_CSN |
									  SPI_DIAG_CTL_FRC_P0_SCLK;
						 sprintf(message, "MISO=1;MOSI=0;CSN=1;SCLK=1;");
						 break;
				case 12: write_data = SPI_DIAG_CTL_FRC_P0_MISO | SPI_DIAG_CTL_FRC_P0_MOSI;
						 sprintf(message, "MISO=1;MOSI=1;CSN=0;SCLK=0;");
						 break;
				case 13: write_data = SPI_DIAG_CTL_FRC_P0_MISO | SPI_DIAG_CTL_FRC_P0_MOSI |
									  SPI_DIAG_CTL_FRC_P0_SCLK;
						 sprintf(message, "MISO=1;MOSI=1;CSN=0;SCLK=1;");
						 break;
				case 14: write_data = SPI_DIAG_CTL_FRC_P0_MISO | SPI_DIAG_CTL_FRC_P0_MOSI |
									  SPI_DIAG_CTL_FRC_P0_CSN;
						 sprintf(message, "MISO=1;MOSI=1;CSN=1;SCLK=0;");
						 break;
				case 15: write_data = SPI_DIAG_CTL_FRC_P0_MISO | SPI_DIAG_CTL_FRC_P0_MOSI |
									  SPI_DIAG_CTL_FRC_P0_CSN  | SPI_DIAG_CTL_FRC_P0_SCLK;
						 sprintf(message, "MISO=1;MOSI=1;CSN=1;SCLK=1;");
						 break;
			}

			reg.write(SPI_DIAG_CTL, write_enable | write_data);

			DCVAPI::DiagSupportAPI::secDly(slot, SPI_DlyVal);

			reading = reg.read(SPI_DIAG_RB);
			reading = reading & mask_rb;

			if (is_sim)
			{
				GenericDlog::DLog(test_id + n * 2, message, expect_data, expect_data, expect_data, U_HEX32,
												"", slot, chan);
			}
			else
			{
				GenericDlog::DLog(test_id + n * 2, message, reading, expect_data, expect_data, U_HEX32,
												"", slot, chan);
			}
		}


		// Disable SPI bus force diag featrues
		reg.write(SPI_DIAG_CTL, SPI_DIAG_CTL_FRC_DIAG_EN_WE);
	}
}


static const double Reg_DlyVal = 500e-6;
static const double Relay_DlyVal = 100e-3;
static const double PMU_DlyVal = 50e-6;

static double thctlFIMV(signed int testSlot, double iVal, double iRng, bool guardTest)
{
   double measVal;
   signed int thctlSlot = getThctlSlot(testSlot);

   g_pmu->gate_off(thctlSlot, 1);
   g_pmu->set_measure_mode_voltage(thctlSlot, 1, 1.0);

   //Program THCTL to force current
   g_pmu->force(thctlSlot, 1, 0.0, 1.0, iVal, iRng, DcvPmu::ForceCurrent);
   if (guardTest)
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_IHG_BHG_N", true);  //Close IHF_BHG relay AFTER force
   else
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", true);  //Close IHF_BHF relay AFTER force

   g_pmu->gate_on(testSlot, 1);
   DCVAPI::DiagSupportAPI::secDly(testSlot, PMU_DlyVal);

   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MLF_GND_N", true);  //Ground meter low
   if (guardTest)
   {
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHF_N", false);   //Disconnect meter high to HighForce
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHG_N", true);   //Connect meter high to HighGuard
   }
   else
   {
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHF_N", true);   //Connect meter high to HighForce
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHG_N", false);  //Disconnect meter high from Guard
   }

   DCVAPI::DiagSupportAPI::secDly(thctlSlot, Relay_DlyVal);

   g_pmu->measure(thctlSlot, 1, &measVal);  //measure resulting voltage with CLOSED path

   return(measVal);
}

static void thctlTearDown(signed int thctlSlot)
{
      //Force minimal current through path, shunt it to ground on the THCTL, then open all relay
      g_pmu->force(thctlSlot, 1, 0.0, 1.0, 1.0e-6, 10.0e-3, DcvPmu::ForceCurrent);
      g_pmu->gate_off(thctlSlot, 1);

      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", false);
      DCVAPI::DiagSupportAPI::secDly(thctlSlot, Reg_DlyVal);

      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", true);
      DCVAPI::DiagSupportAPI::secDly(thctlSlot, Reg_DlyVal);

}

//=====================================================

typedef struct
{
      const char *cbusName;            //Name of line being tested
      vector<const char *> sduRlys;    //Clipon bus relays to close
      vector<const char *> thctlRlys;  //THCTL bus relays to close
      bool guardTest;                   //Are we testing the guard path?
} sdu_calbus;

//CLIPON_DutIoTest::TestCalBus
//
//Test cal bus connectivity to DUT
//
//All 5 Cal Bus lines are individually connected through a
//4.99K resistor to ground on the Clipon finger board.
//
//Test sequence:
//  Connect cal bus line to THCTL through the Clipon
//  Connect THCTL ISource
//  Force 500uA using generic PMU
//  Measure Voltage using generic PMU and datalog
//  Disconnect cal bus line
//
void CLIPON_DutIoTest::TestCalBus(const utl_IPinML &iPins)
{
   unsigned int testID = testIdCalBus;
   GenericDlog::DLogSubtitle("Cal Bus Chk");

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	using namespace LTXC::PHX_CLIPON::SEG0::CPIN;

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected boards.
	// This iterator selects one pin per board from the pin
	// (resource) list.  That's appropriate, because the cal resistors, and the
	// cal bus relays, are per-board resources.
	for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
	{
	  unsigned  testSlot = slotItr.getSlotId();

      vector<sdu_calbus> CLIPON_CALBUS_Info;
      sdu_calbus tmpCal;
	  // Open the FET switches on the ClipOn
	  if (1)
	  {
		using namespace LTXC::PHX_CLIPON::SEG1::COBT;
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(testSlot));
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);
		reg.write(CAL_DIAG, CAL_DIAG_SH_GND_WE | CAL_DIAG_SH_SL_WE | CAL_DIAG_FH_FL_WE);
	  }


      tmpCal.sduRlys.clear();
      tmpCal.thctlRlys.clear();

      tmpCal.cbusName = "CAL_HF";
      tmpCal.guardTest = false;
      //Path to meter / ISRC
      //  R_SHF_LHF->R_BHF_SHF->R_MHF_BHF
      tmpCal.sduRlys.push_back("R_BHF_SHF");
      tmpCal.sduRlys.push_back("R_SHF_LHF");

      CLIPON_CALBUS_Info.push_back(tmpCal);

      tmpCal.sduRlys.clear();
      tmpCal.thctlRlys.clear();

      tmpCal.cbusName = "CAL_HS";
      tmpCal.guardTest = false;
      //Path to meter / ISRC
      //  R_SHS_LHS->R_BHS_SHS->R_BHS_BHF->R_MHF_BHF
      tmpCal.sduRlys.push_back("R_BHS_SHS");
      tmpCal.sduRlys.push_back("R_SHS_LHS");
      tmpCal.thctlRlys.push_back("R_BHS_BHF");  //Connect HS to HF

      CLIPON_CALBUS_Info.push_back(tmpCal);

      tmpCal.sduRlys.clear();
      tmpCal.thctlRlys.clear();

      tmpCal.cbusName = "CAL_LF";
      tmpCal.guardTest = false;
      //Path to meter / ISRC
      //  R_SLF_LLF->R_BLF_SLF->O_BHF_BLF->R_MHF_BHF
      tmpCal.sduRlys.push_back("R_BLF_SLF");
      tmpCal.sduRlys.push_back("R_SLF_LLF");
      tmpCal.thctlRlys.push_back("O_BHF_BLF_N");  //Connect LF to HF

      CLIPON_CALBUS_Info.push_back(tmpCal);

      tmpCal.sduRlys.clear();
      tmpCal.thctlRlys.clear();

      tmpCal.cbusName = "CAL_LS";
      tmpCal.guardTest = false;
      //Path to meter / ISRC
      //  R_SLS_LLS->R_BLS_SLF->R_BLS_BLF->O_BLF_BHF->R_MHF_BHF
      tmpCal.sduRlys.push_back("R_BLS_SLS");
      tmpCal.sduRlys.push_back("R_SLS_LLS");
      tmpCal.thctlRlys.push_back("R_BLS_BLF");    //Connect LS to LF
      tmpCal.thctlRlys.push_back("O_BHF_BLF_N");  //Connect LF to HF

      CLIPON_CALBUS_Info.push_back(tmpCal);

      tmpCal.sduRlys.clear();
      tmpCal.thctlRlys.clear();

      tmpCal.cbusName = "CAL_HGD";
      tmpCal.guardTest = true;
      //Path to meter / ISRC
      //  R_SHG_LHG->R_BHG_SHG->O_IHG_BHG->O_MHF_BHG
      tmpCal.sduRlys.push_back("R_BHG_SHG");
      tmpCal.sduRlys.push_back("R_SHG_LHG");
      tmpCal.thctlRlys.push_back("R_BHF_20K");
      tmpCal.thctlRlys.push_back("R_BLF_GND");

      CLIPON_CALBUS_Info.push_back(tmpCal);

      double measVal;
      double expVal;
      double measLim;
      char dlogMsg[256];
    
      const int DLOG_INCREMENT = 10;

      unsigned int thctlSlot = getThctlSlot(testSlot);

      g_pmu->init(thctlSlot);  //

      //Open cal bus relays for VSource and ISource
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "VHF_BHF", false);
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", false);

      //Force 10uA - part of g_pmu init
      g_pmu->force(thctlSlot, 1, 0.0, 1.0, 10e-6, 1.0e-3, DcvPmu::ForceCurrent);

      vector<sdu_calbus>::iterator calItr;
      vector<const char *>::iterator rlyItr; 

	  int idx = 0;
      for (calItr = CLIPON_CALBUS_Info.begin(); calItr != CLIPON_CALBUS_Info.end(); calItr++)
      {
         //Close all Clipon relays in list
         // for (rlyItr = (*calItr).sduRlys.begin(); rlyItr != (*calItr).sduRlys.end(); rlyItr++)
         //    UTL_SYSTEMDIAG::SetRelay(testSlot, *rlyItr, true);

		int	state;
		switch (idx)
		{
			case 0: state = 0x003; break;	// FH
			case 1: state = 0x030; break;	// FL
			case 2: state = 0x00C; break;	// MH
			case 3: state = 0x0C0; break;	// ML
			case 4: state = 0x300; break;	// G
		}

		if (1)
		{
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(testSlot));
			Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/0));
			reg.setRegisterBus(regBus);

			int calBusState = reg.read(CALBUS); // Get current CALBUS state
			reg.write(CALBUS, state); // Set new state.
	    	hwc.usDelay() |= (calBusState & CALBUS_CVAL) >> CALBUS_CVAL_OFFSET; // If a relay changed state, set settling delay based on register setting
		}

         //Close all THCTL relays in list (if any)
         for (rlyItr = (*calItr).thctlRlys.begin(); rlyItr != (*calItr).thctlRlys.end(); rlyItr++)
            UTL_SYSTEMDIAG::SetRelay(thctlSlot, *rlyItr, true);

         DCVAPI::DiagSupportAPI::secDly(thctlSlot, Relay_DlyVal);

         //IFVM
         if ((*calItr).guardTest)
            measVal = thctlFIMV(testSlot, 137.5e-6, 1e-3,( *calItr).guardTest);
         else
            measVal = thctlFIMV(testSlot, 500e-6, 1e-3,(*calItr).guardTest);

         sprintf(dlogMsg, "Testing %s connection through 5K to ground", (*calItr).cbusName);
       	 measLim = 0.1;
		 if (idx == 3)
		 {
			expVal = 2.58;
		 }
		 else
         {
            expVal =  2.495;
         }
		 idx++;

         if (isSim())
            measVal = expVal;

         DCV::GenericDlog::DLog(
            testID,
            testSlot,
            0,
            measVal,
            expVal,
            expVal - measLim,
            expVal + measLim,
            DCV::DLOG_SCALE_AUTO,
            DCV::DLOG_UNIT_VOLT, 
            dlogMsg, 3);

         testID += DLOG_INCREMENT;

         if ((IsMasterClipon(testSlot)) && (!strcmp((*calItr).cbusName, "CAL_LS")))
         {
            testID -= 100;
         }

		 if (1)
		 {
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(testSlot));
			Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/0));
			reg.setRegisterBus(regBus);

			reg.write(CALBUS, 0x2AA);
		 }

         //OPEN all Clipon relays in list
         // for (rlyItr = (*calItr).sduRlys.begin(); rlyItr != (*calItr).sduRlys.end(); rlyItr++)
         //    UTL_SYSTEMDIAG::SetRelay(testSlot, *rlyItr, false);

         //Close all THCTL relays in list (if any)
         for (rlyItr = (*calItr).thctlRlys.begin(); rlyItr != (*calItr).thctlRlys.end(); rlyItr++)
            UTL_SYSTEMDIAG::SetRelay(thctlSlot, *rlyItr, false);

         DCVAPI::DiagSupportAPI::secDly(thctlSlot, Relay_DlyVal);

         thctlTearDown(thctlSlot);
      }  // for calItr
   }  // for slotItr
}


//=====================================================

// Test Seg Bus connectivity to DUT
//
// All 22 Seg Bus output lines are individually connected through loopback
// wires on the fingerboard to the corresponding 22 seg bus input wires.
void CLIPON_DutIoTest::TestSegBus(const utl_IPinML &iPins)
{
	using namespace LTXC::PHX_CLIPON::SEG1::COBT;
	unsigned int const testID = testIdSegBus;
	GenericDlog::DLogSubtitle("Segbus Chk");

	// Get resources
	Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
	Register  &reg(hwc.getRegister());
	unsigned const expectLow  = 0;
	// Note that the expect data are not in the same bit positions in the
	// readback register as the write data are in the force register.
	// The Clock line does not support loopback.

	// These bits are testable bits
	unsigned const expectHigh = 0x001FFE;

   // One segment is equivalent to one slot for Clipon
	for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());
		// Establish the Segbus loopback connection in the FPGA.
		unsigned data = SEG_DIAG_FRC_EN | SEG_DIAG_FRC_EN_WE;
		reg.write(SEG_DIAG_FRC, data);

		// Force zero on all segbus lines.
		data = (0 << SEG_DIAG_FRC_DATA_OFFSET )  | SEG_DIAG_FRC_DATA_WE  |
		       (0 << SEG_DIAG_FRC_EVNT_OFFSET )  | SEG_DIAG_FRC_EVNT_WE  |
		       (0 << SEG_DIAG_FRC_FRM_OFFSET )   | SEG_DIAG_FRC_FRM_WE;
		reg.write(SEG_DIAG_FRC, data);
		hwc.usDelay() |= reg.getTag(10).get();
	}
	hwc.usDelay().wait();  // wait for all segments to complete

	for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());
		// Read the loopback data value from each board / segment.
		unsigned data = reg.read(SEG_DIAG_RB);
		data = data & expectHigh;
		if (isSim())
			data = expectLow;

		// Dlog
		GenericDlog::DLog(
			 testID,
			 sItr.getSlotId(),
			 0,
			 data,
			 expectLow,
			 expectLow,
			 expectLow,
			 DCV::DLOG_SCALE_NONE,
			 DCV::DLOG_UNIT_HEX32, 
			 "Segbus Low Test");
	}

	for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());
		// Force one (high) on all segbus lines.
		unsigned data = SEG_DIAG_FRC_EN | SEG_DIAG_FRC_EN_WE;
		reg.write(SEG_DIAG_FRC, data);

		data = (SEG_DIAG_FRC_DATA)   | SEG_DIAG_FRC_DATA_WE  |
		       (SEG_DIAG_FRC_EVNT )  | SEG_DIAG_FRC_EVNT_WE  |
		       (SEG_DIAG_FRC_FRM )   | SEG_DIAG_FRC_FRM_WE;

		reg.write(SEG_DIAG_FRC, data);
		hwc.usDelay() |= reg.getTag(10).get();
	}
	hwc.usDelay().wait();  // wait for all segments to complete

	for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());
		// Read the loopback data value from each board / segment.
		unsigned data = reg.read(SEG_DIAG_RB);
		data = data & expectHigh;
		if (isSim())
			data = expectHigh;

		// Dlog
		GenericDlog::DLog(
			 -10,  // auto-increment
			 sItr.getSlotId(),
			 0,
			 data,
			 expectHigh,
			 expectHigh,
			 expectHigh,
			 DCV::DLOG_SCALE_NONE,
			 DCV::DLOG_UNIT_HEX32, 
			 "Segbus High Test");

		// Disable diagnostic mode.
		data = 0 | SEG_DIAG_FRC_EN_WE;
		reg.write(SEG_DIAG_FRC, data);
	}
}


// Test Event A/B connectivity to DUT
// There are two event (trigger) lines at the Clipon / Tophat interface, named
// A and B or 0 and 1, depending on the document you're looking at.  This test
// does a DC high / low check of both lines to ensure connectivity.  This test
// does NOT cover real-time event generation / reception capability.
//
void CLIPON_DutIoTest::TestEventBus(const utl_IPinML &iPins)
{
	using namespace LTXC::PHX_CLIPON::SEG1::COBT;
	unsigned int const testID = testIdEventBus;
	GenericDlog::DLogSubtitle("Event Bus A/B Chk");

	// Get resources
	Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
	Register  &reg(hwc.getRegister());
	unsigned const expectLow  = 0;
	// Note that the expect data are not in the same bit positions in the
	// readback register as the write data are in the force register.
	unsigned const expectHigh = (EVNTI_CSR_RB1) | (EVNTI_CSR_RB0);

	// Visit each slot.  One segment is equivalent to one slot for Clipon.
	for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		// Establish the Segbus loopback connection in the FPGA.
		unsigned data = EVNTO_CSR_DIAG_EN | EVNTO_CSR_DIAG_EN_WE ;
		reg.write(EVNTO_CSR, data);

		// Force zero on all event lines.
		data = (0 << EVNTO_CSR_DIAG0_OFFSET )  | EVNTO_CSR_DIAG0_WE |
		       (0 << EVNTO_CSR_DIAG1_OFFSET )  | EVNTO_CSR_DIAG1_WE ;
		reg.write(EVNTO_CSR, data);
		hwc.usDelay() |= reg.getTag(10).get();
	}
	hwc.usDelay().wait();  // wait for all segments to complete

	for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		// Read the loopback data value from each board / segment.
		unsigned data = reg.read(EVNTI_CSR);
		if (isSim())
			data = expectLow;

		// Dlog
		GenericDlog::DLog(
			 testID,
			 sItr.getSlotId(),
			 0,
			 data,
			 expectLow,
			 expectLow,
			 expectLow,
			 DCV::DLOG_SCALE_NONE,
			 DCV::DLOG_UNIT_HEX32, 
			 "Event A/B Low Test");
	}

	for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		// Force one (high) on all segbus lines.
		unsigned data = (1 << EVNTO_CSR_DIAG0_OFFSET )  | EVNTO_CSR_DIAG0_WE |
		                (1 << EVNTO_CSR_DIAG1_OFFSET )  | EVNTO_CSR_DIAG1_WE ;
		reg.write(EVNTO_CSR, data);
		hwc.usDelay() |= reg.getTag(10).get();
	}
	hwc.usDelay().wait();  // wait for all segments to complete

	for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		// Read the loopback data value from each board / segment.
		unsigned data = reg.read(EVNTI_CSR);
		if (isSim())
			data = expectHigh;

		// Dlog
		GenericDlog::DLog(
			 -10,  // auto-increment
			 sItr.getSlotId(),
			 0,
			 data,
			 expectHigh,
			 expectHigh,
			 expectHigh,
			 DCV::DLOG_SCALE_NONE,
			 DCV::DLOG_UNIT_HEX32, 
			 "Event A/B High Test");

		// Disable diagnostic mode.
		data = 0 | EVNTO_CSR_DIAG_EN_WE ;
		reg.write(EVNTO_CSR, data);
	}
}

//=====================================================
//=====================================================
//=====================================================

LTXC::DCVAPI::DiagStatus CLIPON_DutIoTest::Execute(const utl_IPinML& iPins)
{
   bool testPassed(true);
   std::string errMsg;

   masterClipons.clear();

   DCV::GenericDlog::useRegistry(CLIPON_ck_Registry);
   DCV::GenericDlog::DLogTestTitle("DUT IO Chk");

   // Check Finger board
   bool status = FindFingerBoards(iPins);
   if (!status) {
      return DCVAPI::DIAGSTATUS_FAIL;
   }

   HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
   utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
   Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
   DCVAPI::PinGroupFilter filtGrpPerSlot(clipon_iPins, 1); // 1 pin per slot
   utl_IPinML pinGrpPerSlot(filtGrpPerSlot.PinMLGroup());
   Core::Resource rsrc(pinGrpPerSlot.GetFilteredTesterBusResource());

   // loop on all resources (one resource per slot)
   bool valid_ldbrd = true;
   for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) 
   {
      int const slot(rItr.getSlotId());
      HWContext::ResourcePusher pushit(hwc,*rItr );
      Core::Resource slotRsrc(hwc.getResource());

      if (! FindFingerBoards(iPins))
      {
	 valid_ldbrd = false;
      }
   }
   if (!valid_ldbrd)
   {
      return DCVAPI::DIAGSTATUS_FAIL;
   }

   Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
   // ----------
   if (CLIPON_DUTIO_DEBUG_PRINT)
      DCV::GenericDlog::printf("  SubTest: Clipon DUT Board GPIO Bus I/O Test\n");
   TestGPIOBus(clipon_iPins);

   // ----------
   if (CLIPON_DUTIO_DEBUG_PRINT)
      DCV::GenericDlog::printf("  SubTest: Clipon DUT Board JTAG Bus I/O Test\n");
   TestJTagBus(clipon_iPins);

   // ----------
   if (CLIPON_DUTIO_DEBUG_PRINT)
      DCV::GenericDlog::printf("  SubTest: Clipon DUT Board SPI Bus I/O Test\n");
   TestSPIBus(clipon_iPins);

   // ----------
   if (CLIPON_DUTIO_DEBUG_PRINT)
      DCV::GenericDlog::printf("  SubTest: Clipon DUT Board CAL BUS I/O Test\n");
   TestCalBus(clipon_iPins);

   // ----------
   if (CLIPON_DUTIO_DEBUG_PRINT)
      DCV::GenericDlog::printf("  SubTest: Clipon SegBus Test\n");
   TestSegBus(clipon_iPins);

   // ----------
   if (CLIPON_DUTIO_DEBUG_PRINT)
      DCV::GenericDlog::printf("  SubTest: Clipon Event A/B Test\n");
   TestEventBus(clipon_iPins);

   return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


