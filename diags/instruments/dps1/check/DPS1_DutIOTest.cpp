
/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_DutIOTest.cpp
//
// Purpose: Do DUT I/O connectivity check
//
// History:
//  01/26/2016 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"										// Class definition (must be first #include)
#include "UnisonDiagnosticDrivers.h"
#include "UDSDiagSupport.h"										// DiagSupportLib::GetTaskLimits
#include "config/phx_dps1/DPS1Globals.h"
#include "dev/PinGroupFilter.h"									// PinGroupFilter
#include "core/testerbus/manager/TesterBusIf.h"					// TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "genericDlog.h"										// for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"
#include "../common/DPS1_DiagUtil.h"

#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"  			// for MainStreet access.

#include "XDB/Phoenix/derived/registers/SDU.h"  //for SDU XDB info
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoardHandler.h"

#define	DISPLAY_SAMPLES		0

using namespace LTXC;
using namespace DCV;
using namespace Core;
// using namespace LTXC::SDU::SEG1::SDU;
using namespace LTXC::PHX_DPS1;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;
using namespace LTXC::PHX_DPS1::SEG0::CPIN;
using namespace LTXC::PHX_DPS1::SEG1::CPIN;
using namespace LTXC::DCVAPI;
using namespace UTL;

static const int	SAMPLE_COUNT			= 200;
static const int	DELAY_TO_MEASURE		= 20000;	// in uSec
static const double	FORCE_VOLTAGE_RANGE		= 6.0;
static const double	ZERO_FORCE_VOLTAGE		= 0.0;
static const double	FIRST_FORCE_VOLTAGE		= 0.1;
// static const double	FIRST_EXPECT_CURRENT	= 0.001764;
// static const double	FIRST_HI_LIMIT			= 0.001990;
// static const double	FIRST_LO_LIMIT			= 0.001530;
static const double	FIRST_MEASURE_RANGE		= 0.002;
static const double	SECOND_FORCE_VOLTAGE	= 1.0;
// static const double	SECOND_EXPECT_CURRENT	= 0.00141;
// static const double	SECOND_HI_LIMIT			= 0.001460;
// static const double	SECOND_LO_LIMIT			= 0.001360;
static const double	SECOND_MEASURE_RANGE	= 0.002;
static const double	THIRD_FORCE_VOLTAGE		= 0.0;
static const double	THIRD_FORCE_VOLTAGE_ALT	= 0.012;
// static const double	THIRD_EXPECT_CURRENT	= -0.000088;
// static const double	THIRD_HI_LIMIT			= -0.000036;
// static const double	THIRD_LO_LIMIT			= -0.000140;
static const double	THIRD_MEASURE_RANGE		= 0.002;


static const double RNG2MA_SENSE_RESISTOR	= 100.0;
static const double KELVIN_ALARM_THRESHOLD	= 0.075;
static const double KELVIN_ALARM_RESET		= 2.032;

static int			verbose					= 0;

static const unsigned long I2C_CSR_NACKBITS = 	LTXC::SDU::SEG1::SDU::I2C_CSR_COL_ERR | LTXC::SDU::SEG1::SDU::I2C_CSR_NAK_ERR | 
												LTXC::SDU::SEG1::SDU::I2C_CSR_NSI_ERR | LTXC::SDU::SEG1::SDU::I2C_CSR_RD_ERR  | 
												LTXC::SDU::SEG1::SDU::I2C_CSR_WR_ERR;
static const unsigned long I2C_CSR_SETUP_USR =	LTXC::SDU::SEG1::SDU::I2C_CSR_SDA_DLY_WE | LTXC::SDU::SEG1::SDU::I2C_CSR_PORT_WE | 0x10 | 
												LTXC::SDU::SEG1::SDU::I2C_CSR_SPEED_WE;
static const unsigned long I2C_CSR_SETUP_SYS = 	LTXC::SDU::SEG1::SDU::I2C_CSR_SDA_DLY_WE | LTXC::SDU::SEG1::SDU::I2C_CSR_PORT_WE | 0x20 | 
												LTXC::SDU::SEG1::SDU::I2C_CSR_SPEED_WE;

//Initialize value for I2C bus.  To be written to I2C_CSR register.
//NOTE - the above currently result in:
//      0x300000 = clear COL_ERR and NAK_ERR bits
//      0x D0000 = clear NSI_ERR, RD_ERR, and WR_ERR bits
//      0x   400 = 24nS SDA_DLY
//      0x    50 = select PORT = 1, i.e. user I2C
//      0x     4 = select SPEED = 400KHz
//      0x3D0454;

static const unsigned  I2C_INIT_USR 		= I2C_CSR_NACKBITS | I2C_CSR_SETUP_USR;  //Select user I2C bus.
static const unsigned  I2C_INIT_SYS 		= I2C_CSR_NACKBITS | I2C_CSR_SETUP_SYS;  //Select system I2C bus.
static const unsigned  I2C_CTL_BITS 		= LTXC::SDU::SEG1::SDU::I2C_WR_RD_RST | LTXC::SDU::SEG1::SDU::I2C_WR_START | 
											  LTXC::SDU::SEG1::SDU::I2C_WR_STOP | LTXC::SDU::SEG1::SDU::I2C_WR_MODE |
											  (1 << LTXC::SDU::SEG1::SDU::I2C_WR_SHFT_CNT_OFFSET);


namespace {
    Core::Instrument *lbMod0 = NULL;
    Core::Instrument *lbMod1 = NULL;
	std::string lbName 		 = "";

}; // namespace

//**********************************************************************
// Setup Kelvin Alarm threshold
//**********************************************************************
static void setKelvinAlarmTh(const utl_IPinML &ipins, double threshold)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	unsigned data = static_cast<unsigned int>(static_cast<int>((threshold + 0.008) / 0.016));

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		reg.write(KDAC_TH, data);
	};  // for sItr
}


//**********************************************************************
// Setup bits of CAL_CONNECT and OUTPUT_CONNECT(DPS_CTRL) 
// out = true ==> close switches K1, K2 and K3
// cal = true ==> close switches K4, K5
//**********************************************************************
static void SelectCalAndDutConnect(const utl_IPinML &ipins, bool cal, bool out)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		if (cal)
		{
			reg.write(CAL_CONNECT, CAL_CONNECT_EN_WE | (1 << CAL_CONNECT_EN_OFFSET));
		}
		else
		{
			reg.write(CAL_CONNECT, CAL_CONNECT_EN_WE);
		}

		if (out)
		{
			reg.write(DPS_CTRL, (1 << DPS_CTRL_OUTPUT_CONNECT_OFFSET) | DPS_CTRL_OUTPUT_CONNECT_WE);
		}
		else
		{
			reg.write(DPS_CTRL, DPS_CTRL_OUTPUT_CONNECT_WE);
		}

	};  // for sItr
}

static const StringS I2C_DlyName = "I2C_Dly";
static double I2C_DlyVal = 100e-3;

//Select finger board I2C bus on MainStreet
static void SelectFingerBoard(int sdu_slot, int testSlot, int segment)
{
	UTL_SYSTEMDIAG::WriteRegister(LTXC::SDU::SEG1::SDU::I2C_CSR, sdu_slot, segment, I2C_INIT_USR);
	TIME.QueueDelay(I2C_DlyName, I2C_DlyVal); //  Wait(100e-6);
	TIME.Wait(I2C_DlyName);

	//Reset I2C MUX on MainStreet
	UTL_SYSTEMDIAG::WriteRegister(LTXC::SDU::SEG1::SDU::I2C_WR, sdu_slot, segment, I2C_CTL_BITS | 0xE0);  //Clear bank 0
	TIME.QueueDelay(I2C_DlyName, I2C_DlyVal); //  Wait(100e-6);
	TIME.Wait(I2C_DlyName);

	if ( lbName != "LTXC_PHX_MAINSTREET_VTAP5") // Mainstreet VTAP5 does not have the MUX E2 and E4
	{
		UTL_SYSTEMDIAG::WriteRegister(LTXC::SDU::SEG1::SDU::I2C_WR, sdu_slot, segment, I2C_CTL_BITS | 0xE2);  //Clear bank 1
		TIME.QueueDelay(I2C_DlyName, I2C_DlyVal); //  Wait(100e-6);
		TIME.Wait(I2C_DlyName);

		if ( lbName != "LTXC_PHX_MAINSTREET_VTAP10") // Mainstreet VTAP10 does not have the MUX E4
		{
			UTL_SYSTEMDIAG::WriteRegister(LTXC::SDU::SEG1::SDU::I2C_WR, sdu_slot, segment, I2C_CTL_BITS | 0xE4);  //Clear bank 2
			TIME.QueueDelay(I2C_DlyName, I2C_DlyVal); //  Wait(100e-6);
			TIME.Wait(I2C_DlyName);
		}
	}

	int dps_slot = testSlot % 32;
	//Create bits for selecting testSlot
	long byte0 = 0xE0 | (int((dps_slot & 0x1F) / 8) << 1);        //Which MUX - 0xE0, 0xE2, 0xE4
	long byte1 = (1 << (dps_slot & 0x7)) << LTXC::SDU::SEG1::SDU::I2C_WR_BYTE1_OFFSET;  //Shift slot into byte1
	if (( lbName == "LTXC_PHX_MAINSTREET_VTAP5") || ( lbName == "LTXC_PHX_MAINSTREET_VTAP10")) // Mainstreet VTAP10 
	{
		byte0 = 0xE0 | (int(((testSlot-1) & 0x1F) / 32 ) << 1);        //Which MUX - 0xE0, 0xE2
		byte1 = (1 << ((testSlot-1) & 0x7)) << LTXC::SDU::SEG1::SDU::I2C_WR_BYTE1_OFFSET;  //Shift slot into byte1
	}

	unsigned long selectBits = I2C_CTL_BITS | byte1 | byte0;

	//Set up I2C MUX on MainStreet to talk to testSlot
	UTL_SYSTEMDIAG::WriteRegister(LTXC::SDU::SEG1::SDU::I2C_WR, sdu_slot, segment, selectBits);
	TIME.QueueDelay(I2C_DlyName, I2C_DlyVal); //  Wait(100e-6);
	TIME.Wait(I2C_DlyName);
}

//****************************************************************
// Setup KF switches on the finger board
//****************************************************************
static void SetupSwitchKF(const utl_IPinML& iPins, int segment, bool kf1, bool kf2)
{
	PinGroupFilter filterAllPinPerSlot(iPins, 1);	// Select all channels on the slot
	utl_IPinML allPinPerSlot(filterAllPinPerSlot.PinMLGroup());
	SlotIPinMLMap allPinPerSlotMap(filterAllPinPerSlot.SlotPinMLGroupMap());

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = allPinPerSlotMap.begin(); slotItr!= allPinPerSlotMap.end(); slotItr++ )
	{
		int 		slot		= (*slotItr).first;
		utl_IPinML	slot_IPinML = ((*slotItr).second);   
		PinML 		pin 		= UTL_GetPinMLFromPgid(slot_IPinML.GetPgid());
		int			sdu_slot	= 0;

		CommonSys::LoadBoard *mainStreet = 0;
		if (slot < 32)
		{
			mainStreet = dynamic_cast<CommonSys::LoadBoard*>(lbMod0);
		}
		else
		{
			mainStreet = dynamic_cast<CommonSys::LoadBoard*>(lbMod1);
		}
		if (!mainStreet) return;
		//	sdu_slot  = DPS1_TcalFB::instance(slot)->getSduMainStreet();
		CommonSys::LoadBoard::HwInterface &lbrdIf (mainStreet->getHwInterface());
		sdu_slot =lbrdIf.getProvider().getSlotId(); // SlotRsrcIter.getSlotId();

		UTL_SYSTEMDIAG::WriteRegister(LTXC::SDU::SEG1::SDU::I2C_CSR, sdu_slot, segment, I2C_INIT_USR);

		// Set MUX on maintstreet to the tested DPS1x
		SelectFingerBoard(sdu_slot, slot, segment);

		//NOTE: The 0x30 (48) is the user I2C bus write address
		//      for the GPIO on the finger board that controls
		//      the power monitor MUX
		long I2C_WR_Base = I2C_CTL_BITS | 0x30;

		long value = 0x00;
		if (kf1)
		{
			value |= 0x008;
		}
		if (kf2)
		{
			value |= 0x010;
		}

		long wrVal = I2C_WR_Base | ( value << LTXC::SDU::SEG1::SDU::I2C_WR_BYTE1_OFFSET);
		if (verbose)
		{
			printf("CWLEE value=%lX (kf1:bit3 kf2:bit4)\n", value);
			printf("CWLEE wrVal=%lX\n", wrVal);
		}
		UTL_SYSTEMDIAG::WriteRegister(LTXC::SDU::SEG1::SDU::I2C_WR, sdu_slot, segment, wrVal);  //Connect MUX to selected PS
	}
}


LTXC::DCVAPI::DiagStatus DPS1_DutIOTest::Execute(const utl_IPinML& iPins)
{

	double	FIRST_EXPECT_CURRENT	=  0.001764;
	double	FIRST_HI_LIMIT			=  0.001990;
	double	FIRST_LO_LIMIT			=  0.001530;
	double	SECOND_EXPECT_CURRENT	=  0.00141;
	double	SECOND_HI_LIMIT			=  0.001460;
	double	SECOND_LO_LIMIT			=  0.001360;
	double	THIRD_EXPECT_CURRENT	= -0.000088;
	double	THIRD_HI_LIMIT			= -0.000036;
	double	THIRD_LO_LIMIT			= -0.000140;

	std::string errMsg;

   	PinML		allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("DUT IO Chk");

    bool status	=true;
    int  slot	=0;
	bool is_sim	= LTXC::Core::TesterBusIf().isSimMode();

	DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);

	DiagSupportLib::GetTaskLimits("FIRST",	FIRST_EXPECT_CURRENT,  FIRST_LO_LIMIT,  FIRST_HI_LIMIT,  0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("SECOND",	SECOND_EXPECT_CURRENT, SECOND_LO_LIMIT, SECOND_HI_LIMIT, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("THIRD",	THIRD_EXPECT_CURRENT,  THIRD_LO_LIMIT,  THIRD_HI_LIMIT,  0.0, 0.0, 0.0);

	int	segment = 1;
	if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP")
	{
		segment = 2;
	}

	//************************************************************************
	//* Verify the proper finger cards are mounted.
	//************************************************************************
	if (!is_sim)
	{
		bool	lb_check_status = true;

		const Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());
		for(Core::SlotRsrcIter slotItr(slotRsrc); !slotItr.atEnd(); ++slotItr)
		{
			int slot = slotItr.getSlotId();
			int modNum = (slot < 32) ? 0 : 1;

    		Core::Instrument *curLB  = NULL;

			switch (modNum)
			{
				case 0:
					if (lbMod0 == NULL)
					{
						lbMod0 = Phx_digitalUtils::getMainStreet(0);
					}
					curLB = lbMod0;
					break;
				case 1:
					if (lbMod1 == NULL)
					{
						lbMod1 = Phx_digitalUtils::getMainStreet(1);
					}
					curLB = lbMod1;
					break;
			}

			if (curLB != NULL)
			{
				if (! DCVAPI::DiagSupportAPI::rightFingerBoard(curLB, slot, "LTXC_FB_DPS1x"))
				{
					GenericDlog::DLogFailMessage(slot, 0, -1,"Cannot find proper finger card for the slot.","");
					lb_check_status = false;
				}
			}
			else
			{
    			GenericDlog::DLogFailMessage(slot, 0, -1,"Cannot find LB for the slot.","");
				lb_check_status = false;
			}
		}
		if (lb_check_status == false)
		{
			return DCVAPI::DIAGSTATUS_FAIL;
		}
	}	// end if (!is_sim ...

	//**************************************************************************
	// DUT I/O test starts from here
	//**************************************************************************
	setKelvinAlarmTh(iPins, KELVIN_ALARM_THRESHOLD);

	// All channels are set to force 0.0 V
	VI.ForceV(allPins, ZERO_FORCE_VOLTAGE, FORCE_VOLTAGE_RANGE);
	// VI.Gate(allPins, VI_GATE_ON);

	// Disconnect output for every channels
	DPS1DcvUtil::outputGateControl(iPins, false);
	// Disconnect IDDQ from every channels (Init GPIO IO3 to low)
	DPS1DcvUtil::enableIddqToOutput(iPins, false);

	if (verbose)
		GenericDlog::DLogPassMessage(2, 0, 0, "CWLEE break before setup KF switches",  "");

	Core::HWContext hwc;
	Core::Resource lbrdRsrc("LoadBoard");

	//Iterate through all loadboard slots and inventory the finger boards.
	for(Core::SlotRsrcIter sltItr(lbrdRsrc); !sltItr.atEnd(); ++sltItr)
	{
		Core::Resource currSlot = sltItr.getFirstResourceItem();
		Core::HWContext::ResourcePusher hwPush(hwc, currSlot);  //Push lbrdRsrc into hwc

		Phoenix::LoadBoard &lbrdObj(*dynamic_cast<Phoenix::LoadBoard*>(&currSlot.getInstrument()));

		lbrdObj.fullReset(hwc);  //Reset loadboard to force inventory of fingers
 
		lbName = lbrdObj.getId().getFullName();
	}


	// KF1 disconnect; KF2 connect
	SetupSwitchKF(iPins, segment, false, true);

	if (verbose)
		GenericDlog::DLogPassMessage(2, 0, 0, "CWLEE break after setup KF switches",  "");

	//***********************************************************************
	// HS signal
	//***********************************************************************
	for (int n = 0; n < MAX_RESOURCES_PER_BOARD_DPS1; n++)
	{
    	PinGroupFilter filtGrp(iPins, MAX_RESOURCES_PER_BOARD_DPS1, n); // Select one channel per DPS1 board
    	utl_IPinML	testPinML(filtGrp.PinMLGroup());
   		PinML		testPin		= UTL_GetPinMLFromPgid(testPinML.GetPgid());

		int numPins = testPin.GetNumPins();

		if (numPins == 0) continue;

    	// Get pin resource
    	HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
   		Register &reg(hwc.getRegister());
    	Resource rsrc(testPinML.GetFilteredTesterBusResource());

		DPS1DcvUtil::outputGateControl(testPinML, true);

		VI.SetMeasureIRange(testPin, FIRST_MEASURE_RANGE);
		VI.SetClampsI(testPin, FIRST_MEASURE_RANGE);
		VI.SetMeasureSamples(testPin, SAMPLE_COUNT);
		VI.SetMeasureDelay(testPin, 10.0e-6);

		// Connect K1, K2 and K3; disconnect K4 and K5
		SelectCalAndDutConnect(testPinML, /* cal */false, /* out */true);

		VI.ForceV(testPin, FIRST_FORCE_VOLTAGE, FORCE_VOLTAGE_RANGE);
		VI.Gate(testPin, VI_GATE_ON);
		hwc.usDelay().wait(reg.getTag(DELAY_TO_MEASURE).get());

#if (DISPLAY_SAMPLES)
{
		FloatM2D	my_ref(numPins, 100, 0.0);
		VI.MeasureISamples(testPin, my_ref, 0.0);

		for (int pin = 0; pin < numPins; pin++)
		{
			printf("pin=%2d %e %e %e %e %e\n       %e %e %e %e %e\n       %e %e %e %e %e\n       %e %e %e %e %e\n", pin,
			my_ref[SITE_1][pin][0], my_ref[SITE_1][pin][1], my_ref[SITE_1][pin][2], my_ref[SITE_1][pin][3], my_ref[SITE_1][pin][4],
			my_ref[SITE_1][pin][5], my_ref[SITE_1][pin][6], my_ref[SITE_1][pin][7], my_ref[SITE_1][pin][8], my_ref[SITE_1][pin][9],
			my_ref[SITE_1][pin][10], my_ref[SITE_1][pin][11], my_ref[SITE_1][pin][12], my_ref[SITE_1][pin][13], my_ref[SITE_1][pin][14],
			my_ref[SITE_1][pin][15], my_ref[SITE_1][pin][16], my_ref[SITE_1][pin][17], my_ref[SITE_1][pin][18], my_ref[SITE_1][pin][19]);
		}
}
#endif // CWLEE
		FloatM1D	result1(numPins, 0.0);
		VI.MeasureIAverage(testPin, result1, FIRST_EXPECT_CURRENT);

		// Datalog
		int		index	= 0;
		char	message1[128];
		char	message3[128];

		sprintf(message1, "HS DUT I/O measurement (force %f V)", FIRST_FORCE_VOLTAGE);
		for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
		{
			int 	chan	= rItr.getInstrRelativeId();
			int 	slot	= rItr.getSlotId();

			GenericDlog::DLog(100, slot, chan+1, 
									result1[SITE_1][index], 
									FIRST_EXPECT_CURRENT,
									FIRST_LO_LIMIT,
									FIRST_HI_LIMIT,
   		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, message1);
			index++;
		}

		VI.ForceV(testPin, ZERO_FORCE_VOLTAGE, FORCE_VOLTAGE_RANGE);	// Cool down the resistor now.
		VI.SetClampsI(testPin, 10.0e-3);
		VI.Gate(testPin, VI_GATE_OFF_LOZ);
		SelectCalAndDutConnect(testPinML, /* cal */false, /* out */false);
		DPS1DcvUtil::outputGateControl(testPinML, false);

	}

	if (verbose)
		GenericDlog::DLogPassMessage(2, 0, 0, "CWLEE break before reset KF switches",  "");

	SetupSwitchKF(iPins, segment, false, false);

	if (verbose)
		GenericDlog::DLogPassMessage(2, 0, 0, "CWLEE break after reset KF switches",  "");

	if (verbose)
		GenericDlog::DLogPassMessage(2, 0, 0, "CWLEE break before setup KF switches",  "");

	// KF1 connect; KF2 connect
	SetupSwitchKF(iPins, segment, true, true);

	if (verbose)
		GenericDlog::DLogPassMessage(2, 0, 0, "CWLEE break after setup KF switches",  "");

	//***********************************************************************
	// HF and LS signals
	//***********************************************************************
	for (int n = 0; n < MAX_RESOURCES_PER_BOARD_DPS1; n++)
	{
    	PinGroupFilter filtGrp(iPins, MAX_RESOURCES_PER_BOARD_DPS1, n); // Select one channel per DPS1 board
    	utl_IPinML	testPinML(filtGrp.PinMLGroup());
   		PinML		testPin		= UTL_GetPinMLFromPgid(testPinML.GetPgid());

		int numPins = testPin.GetNumPins();

		if (numPins == 0) continue;

    	// Get pin resource
    	HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
   		Register &reg(hwc.getRegister());
    	Resource rsrc(testPinML.GetFilteredTesterBusResource());

		DPS1DcvUtil::outputGateControl(testPinML, true);

		VI.SetMeasureIRange(testPin, SECOND_MEASURE_RANGE);
		VI.SetClampsI(testPin, SECOND_MEASURE_RANGE);
		VI.SetMeasureSamples(testPin, SAMPLE_COUNT);
		VI.SetMeasureDelay(testPin, 10.0e-6);

		// Connect K1, K2 and K3; disconnect K4 and K5
		SelectCalAndDutConnect(testPinML, /* cal */false, /* out */true);

		VI.ForceV(testPin, SECOND_FORCE_VOLTAGE, FORCE_VOLTAGE_RANGE);
		VI.Gate(testPin, VI_GATE_ON);
		hwc.usDelay().wait(reg.getTag(DELAY_TO_MEASURE).get());
#if (DISPLAY_SAMPLES)
{
		FloatM2D	my_ref(numPins, 100, 0.0);
		VI.MeasureISamples(testPin, my_ref, 0.0);

		for (int pin = 0; pin < numPins; pin++)
		{
			printf("pin=%2d %e %e %e %e %e\n       %e %e %e %e %e\n       %e %e %e %e %e\n       %e %e %e %e %e\n", pin,
			my_ref[SITE_1][pin][0], my_ref[SITE_1][pin][1], my_ref[SITE_1][pin][2], my_ref[SITE_1][pin][3], my_ref[SITE_1][pin][4],
			my_ref[SITE_1][pin][5], my_ref[SITE_1][pin][6], my_ref[SITE_1][pin][7], my_ref[SITE_1][pin][8], my_ref[SITE_1][pin][9],
			my_ref[SITE_1][pin][10], my_ref[SITE_1][pin][11], my_ref[SITE_1][pin][12], my_ref[SITE_1][pin][13], my_ref[SITE_1][pin][14],
			my_ref[SITE_1][pin][15], my_ref[SITE_1][pin][16], my_ref[SITE_1][pin][17], my_ref[SITE_1][pin][18], my_ref[SITE_1][pin][19]);
		}
}
#endif // CWLEE

		FloatM1D	result1(numPins, 0.0);
		VI.MeasureIAverage(testPin, result1, SECOND_EXPECT_CURRENT);

		// Datalog
		int		index	= 0;
		char	message1[128];
		char	message3[128];

		sprintf(message1, "HF & LS DUT I/O measurement (force %f V)", SECOND_FORCE_VOLTAGE);
		for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
		{
			int 	chan	= rItr.getInstrRelativeId();
			int 	slot	= rItr.getSlotId();

			GenericDlog::DLog(200, slot, chan+1, 
									result1[SITE_1][index], 
									SECOND_EXPECT_CURRENT,
									SECOND_LO_LIMIT,
									SECOND_HI_LIMIT,
   		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, message1);
			index++;
		}

		VI.ForceV(testPin, ZERO_FORCE_VOLTAGE, FORCE_VOLTAGE_RANGE);	// Cool down the resistor now.
		VI.SetClampsI(testPin, 10.0e-3);
		VI.Gate(testPin, VI_GATE_OFF_LOZ);
		SelectCalAndDutConnect(testPinML, /* cal */false, /* out */false);
		DPS1DcvUtil::outputGateControl(testPinML, false);

	}

	//***********************************************************************
	// CBIT signals
	//***********************************************************************
	if (verbose)
		GenericDlog::DLogPassMessage(2, 0, 0, "CWLEE break before setup KF switches",  "");

	// KF1 connect; KF2 connect
	// The DPS1x finger board PPS specifies both KF1 and KF2 disconnected, it is wrong.
	SetupSwitchKF(iPins, segment, true, true);

	if (verbose)
		GenericDlog::DLogPassMessage(2, 0, 0, "CWLEE break after setup KF switches",  "");

	DPS1DcvUtil::ConnectCalResistorToBoardCalBus(iPins, DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL);
	DPS1DcvUtil::outputGateControl(iPins, false);
	DPS1DcvUtil::enableIddqToOutput(iPins, false);

	for (int n = 0; n < MAX_RESOURCES_PER_BOARD_DPS1; n++)
	{
		int m = 0;

    	PinGroupFilter filtGrp(iPins, MAX_RESOURCES_PER_BOARD_DPS1, n); // Select one channel per DPS1 board
		if ((n % 2) == 0)
		{
			m = n + 1;
		}
		else
		{
			m = n - 1;
		}
    	PinGroupFilter altfiltGrp(iPins, MAX_RESOURCES_PER_BOARD_DPS1, m); // Select paired channel of the selected channel per DPS1 board

    	utl_IPinML	testPinML(filtGrp.PinMLGroup());
    	utl_IPinML	alttestPinML(altfiltGrp.PinMLGroup());

   		PinML		testPin		= UTL_GetPinMLFromPgid(testPinML.GetPgid());
   		PinML		alttestPin	= UTL_GetPinMLFromPgid(alttestPinML.GetPgid());

		int numPins = 0;
		numPins = testPin.GetNumPins();
		if (numPins == 0) continue;
		numPins = alttestPin.GetNumPins();
		if (numPins == 0) continue;

    	// Get pin resource
    	HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
   		Register &reg(hwc.getRegister());
    	Resource rsrc(testPinML.GetFilteredTesterBusResource());

		DPS1DcvUtil::outputGateControl(alttestPinML,  true);

		// Connect IDDQ FET switch for 12.0V 
		DPS1DcvUtil::enableIddqToOutput(testPinML, true);

		VI.SetMeasureIRange(alttestPin, THIRD_MEASURE_RANGE);
		VI.SetClampsI(alttestPin, THIRD_MEASURE_RANGE);
		VI.SetMeasureSamples(alttestPin, SAMPLE_COUNT);
		VI.SetMeasureDelay(alttestPin, 10.0e-6);

		// Connect K1, K2 and K3; disconnect K4 and K5
		SelectCalAndDutConnect(alttestPinML, /* cal */false, /* out */true);

		VI.ForceV(alttestPin,	THIRD_FORCE_VOLTAGE_ALT,	FORCE_VOLTAGE_RANGE);
		VI.Gate(alttestPin,	VI_GATE_ON);
		hwc.usDelay().wait(reg.getTag(DELAY_TO_MEASURE).get());
#if (DISPLAY_SAMPLES)
{
		FloatM2D	my_ref(numPins, 100, 0.0);
		VI.MeasureISamples(alttestPin, my_ref, 0.0);

		for (int pin = 0; pin < numPins; pin++)
		{
			printf("pin=%2d %e %e %e %e %e\n       %e %e %e %e %e\n       %e %e %e %e %e\n       %e %e %e %e %e\n", pin,
			my_ref[SITE_1][pin][0], my_ref[SITE_1][pin][1], my_ref[SITE_1][pin][2], my_ref[SITE_1][pin][3], my_ref[SITE_1][pin][4],
			my_ref[SITE_1][pin][5], my_ref[SITE_1][pin][6], my_ref[SITE_1][pin][7], my_ref[SITE_1][pin][8], my_ref[SITE_1][pin][9],
			my_ref[SITE_1][pin][10], my_ref[SITE_1][pin][11], my_ref[SITE_1][pin][12], my_ref[SITE_1][pin][13], my_ref[SITE_1][pin][14],
			my_ref[SITE_1][pin][15], my_ref[SITE_1][pin][16], my_ref[SITE_1][pin][17], my_ref[SITE_1][pin][18], my_ref[SITE_1][pin][19]);
		}
}
#endif // CWLEE

		FloatM1D	result1(numPins, 0.0);
		VI.MeasureIAverage(alttestPin, result1, THIRD_EXPECT_CURRENT);

		// Datalog
		int		index	= 0;
		char	message1[128];
		char	message3[128];

		sprintf(message1, "CBIT DUT I/O measurement (force %f V)", THIRD_FORCE_VOLTAGE_ALT);
		for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
		{
			int 	chan	= rItr.getInstrRelativeId();
			int 	slot	= rItr.getSlotId();

			GenericDlog::DLog(300, slot, chan+1, 
									result1[SITE_1][index], 
									THIRD_EXPECT_CURRENT,
									THIRD_LO_LIMIT,
									THIRD_HI_LIMIT,
   		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, message1);
			index++;
		}

		VI.ForceV(alttestPin,	ZERO_FORCE_VOLTAGE, FORCE_VOLTAGE_RANGE);	// Cool down the resistor now.
		VI.SetClampsI(testPin, 10.0e-3);
		VI.Gate(alttestPin,	VI_GATE_OFF_LOZ);
		SelectCalAndDutConnect(alttestPinML, /* cal */false, /* out */false);

		VI.SetMeasureIRange(alttestPin, SECOND_MEASURE_RANGE);	// Do NOT delete this line
		DPS1DcvUtil::enableIddqToOutput(testPinML,   false);
		DPS1DcvUtil::outputGateControl(alttestPinML, false);
	}
	VI.SetMeasureIRange(allPins, 2.0);
	VI.SetMeasureSamples(allPins, 1);
	VI.SetMeasureDelay(allPins, 4.0e-6);
	DPS1DcvUtil::enableIddqToOutput(iPins, false);
	SetupSwitchKF(iPins, segment, true, true);

	setKelvinAlarmTh(iPins, KELVIN_ALARM_RESET);

	return  DCVAPI::DIAGSTATUS_PASS;

}; // end DPS1_DutIOTest::Execute()

void DPS1_DutIOTest::TaskCleanup(const utl_IPinML& iPins)
{
   	PinML		allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	VI.ForceV(allPins, ZERO_FORCE_VOLTAGE, FORCE_VOLTAGE_RANGE);	// Cool down the resistor now.
	VI.SetMeasureIRange(allPins, 2.0);
	VI.SetMeasureSamples(allPins, 1);
	VI.SetMeasureDelay(allPins, 4.0e-6);
	VI.SetClampsI(allPins, 10.0e-3);
	VI.Gate(allPins, VI_GATE_OFF_LOZ);
	VI.SetMeasureIRange(allPins, SECOND_MEASURE_RANGE);	// Do NOT delete this line
	setKelvinAlarmTh(iPins, KELVIN_ALARM_RESET);
	DPS1DcvUtil::enableIddqToOutput(iPins, false);
	DPS1DcvUtil::outputGateControl(iPins, false);

	int	segment = 1;
	if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP")
	{
		segment = 2;
	}
	SetupSwitchKF(iPins, segment, true, true);
}
