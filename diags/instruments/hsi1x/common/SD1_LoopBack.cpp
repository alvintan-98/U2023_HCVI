//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 - 2017 by Xcerra, Milpitas, California.                        //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_LoopBack.cpp
// Created: April 13, 2017
// Description:
//             Implementation of SD1 common loopback functions.
//
//////////////////////////////////////////////////////////////////////////////////////

//******************************************************************************
// This routine is not used any more for DUT I/O test. 
//******************************************************************************
#if (0) // Comment out entire routines

#include <iomanip>
#include <sstream>
#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "UDSTask.h"
#include "UDSDiagSupport.h"
// #include "/vobs/idrivers/include/dev/UnisonDriver.h"
#include "dev/UnisonDriver.h"

#include <unit_test/LtxUtso.h>
#include <Unison.h>  //For PinML, etc.
#include "genericDlog.h"                             // for GenericDlog

#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dev/PinGroupFilter.h"

#include "cosmlib/numeric/EngValue.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "serdes/hsi1x/helios.h"                    // For setDataRate()

#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "cosmlib/time/CpuTickTime.h"

#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI1X.h"

#include "dev/UTLDriver.h"
#include "dev/UTLDriverManager.h"


#define USING_PRBS                      0
#define DISPLAY_PIN_NAME_ENABLE         0
#define DISPLAY_VSWING_SETTINGS_ENABLE  0
#define FINGER_CARD_CONTROL_ENABLE      0

#if (FINGER_CARD_CONTROL_ENABLE)
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"  			// for MainStreet access.

#include "system/diag/SYSTEMDiag.h"  //for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/SDU.h"  //for SDU XDB info
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoardHandler.h"
#endif // FINGER_CARD_CONTROL_ENABLE


using namespace	LTXC;
using namespace	LTXC::Core;
using namespace DCVAPI;             // for PinGroupFilter
using namespace LTXC::HELIOS::SV3D;
using namespace	DCV;

Core::HwStatus::TagPtr getSV3BusyTag(Core::Register &reg, unsigned int usTagDelay)
{
    Core::HwStatus::TagPtr tag(reg.getTag(0)); // 20ms time-out for this level of delay.
    tag->append(Core::HwStatus::Event(reg.getStatusItem("SV3D_BUSY"), Core::HwStatus::IsClear), 20000);
    return tag;
}

#if (FINGER_CARD_CONTROL_ENABLE)
namespace {
    Core::Instrument *lbMod0 = NULL;
    Core::Instrument *lbMod1 = NULL;
    Core::Instrument *curLB  = NULL;
	std::string lbName 		 = "";

    static const unsigned long I2C_CSR_NACKBITS  = 	LTXC::SDU::SEG1::SDU::I2C_CSR_COL_ERR | LTXC::SDU::SEG1::SDU::I2C_CSR_NAK_ERR | 
                                                    LTXC::SDU::SEG1::SDU::I2C_CSR_NSI_ERR | LTXC::SDU::SEG1::SDU::I2C_CSR_RD_ERR  | 
                                                    LTXC::SDU::SEG1::SDU::I2C_CSR_WR_ERR;
    static const unsigned long I2C_CSR_SETUP_USR =	LTXC::SDU::SEG1::SDU::I2C_CSR_SDA_DLY_WE | LTXC::SDU::SEG1::SDU::I2C_CSR_PORT_WE | 0x10 | 
                                                    LTXC::SDU::SEG1::SDU::I2C_CSR_SPEED_WE;
    static const unsigned long I2C_CSR_SETUP_SYS = 	LTXC::SDU::SEG1::SDU::I2C_CSR_SDA_DLY_WE | LTXC::SDU::SEG1::SDU::I2C_CSR_PORT_WE | 0x20 | 
                                                    LTXC::SDU::SEG1::SDU::I2C_CSR_SPEED_WE;

    //*******************************************************************************
    //Initialize value for I2C bus.  To be written to I2C_CSR register.
    //NOTE - the above currently result in:
    //      0x300000 = clear COL_ERR and NAK_ERR bits
    //      0x D0000 = clear NSI_ERR, RD_ERR, and WR_ERR bits
    //      0x   400 = 24nS SDA_DLY
    //      0x    50 = select PORT = 1, i.e. user I2C
    //      0x     4 = select SPEED = 400KHz
    //      0x3D0454;
    //*******************************************************************************

    static const unsigned  I2C_INIT_USR 		= I2C_CSR_NACKBITS | I2C_CSR_SETUP_USR;  //Select user I2C bus.
    static const unsigned  I2C_INIT_SYS 		= I2C_CSR_NACKBITS | I2C_CSR_SETUP_SYS;  //Select system I2C bus.
    static const unsigned  I2C_CTL_BITS 		= LTXC::SDU::SEG1::SDU::I2C_WR_RD_RST | LTXC::SDU::SEG1::SDU::I2C_WR_START | 
                                                  LTXC::SDU::SEG1::SDU::I2C_WR_STOP | LTXC::SDU::SEG1::SDU::I2C_WR_MODE |
                                                  (1 << LTXC::SDU::SEG1::SDU::I2C_WR_SHFT_CNT_OFFSET);

    static const StringS I2C_DlyName            = "I2C_Dly";
    static double I2C_DlyVal                    = 100e-3;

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
    static void SetupSwitchKF(const utl_IPinML& iPins, int segment, bool kf1, bool kf2, bool kf3, bool kf4)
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

    		CommonSys::LoadBoard *mainStreet(dynamic_cast<CommonSys::LoadBoard*>(curLB));
    		if (!mainStreet) return;
    		//	sdu_slot  = DPS1_TcalFB::instance(slot)->getSduMainStreet();
    		CommonSys::LoadBoard::HwInterface &lbrdIf (mainStreet->getHwInterface());
    		sdu_slot =lbrdIf.getProvider().getSlotId(); // SlotRsrcIter.getSlotId();
            printf("target slot=%d SDU slot=%d\n", slot, sdu_slot);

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
                value |= 0x001;
            }
            if (kf2)
            {
                value |= 0x002;
            }
            if (kf3)
            {
               value |= 0x004;
            }
            if (kf4)
            {
                value |= 0x008;
            }

            long wrVal = I2C_WR_Base | ( value << LTXC::SDU::SEG1::SDU::I2C_WR_BYTE1_OFFSET);

            UTL_SYSTEMDIAG::WriteRegister(LTXC::SDU::SEG1::SDU::I2C_WR, sdu_slot, segment, wrVal);  //Connect MUX to selected PS
        }
    }

    //**************************************************************************
    // Get the SDU with the proper finger board
    //**************************************************************************
    static bool CheckSDUFingerBoard(int testSlot, std::string &errMsg)
    {
        std::stringstream strstr;
        errMsg = "NoErr";

        LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
        int module=0;
        translator.systemSlot2physicalCageSlot(testSlot, module);
        Core::Instrument *mainStreetInstr = Phx_digitalUtils::getMainStreet(module);

        if ((LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP") && ((testSlot == 0)||(testSlot == 32)) )
        {
            // in VTAP we have a different finger card name for the master SDU which is on slot 0 or 32

            std::string fbName = "LTXC_FB_VLBI";
            bool status = DCVAPI::DiagSupportAPI::rightFingerBoard(mainStreetInstr,
                            testSlot, fbName);
            if (status)
                return(true);
            else {
                // rightFingerBoard will display expected and actual if there is a
                // mismatch.
                strstr << "Slot " << testSlot << " has the incorrect finger board type for Master SDU.";
                errMsg = strstr.str();
                return(false);
            }
        }  // if VTAP && slot 0

        else {
            // Not VTAP, SDU uses the same fingercard in any slot.
            std::vector<std::string> fbNames = { "LTXC_PHX_FINGER_SDU", "LTXC_FB_SDU" };
            bool status = DCVAPI::DiagSupportAPI::rightFingerBoard(mainStreetInstr,
                            testSlot, fbNames);
            if (!status) {
                // rightFingerBoard will display expected and actual if there is a
                // mismatch.
                strstr << "Slot " << testSlot << " has the incorrect finger board type for SDU.";
                strstr << std::endl;
                errMsg = strstr.str();
                return(false);
            }
        }
        return(true);
    }
};   // end of namespace
#endif // FINGER_CARD_CONTROL_ENABLE


void runSd1LoopBack(const utl_IPinML& iPins, int freq_index, double freqVal, std::string freqName, bool isLoadBoardOn, bool dlogFlags)
{

	bool is_sim	= LTXC::Core::TesterBusIf().isSimMode();

    Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
    Core::Register &reg(hwc.getRegister());  //Used for register access
    const SV3DResourceConverter allLanes(iPins.GetFilteredTesterBusResource());

    PinML txppins;
    PinML txnpins;
    PinML rxppins;
    PinML rxnpins;

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource allHsi1xRsrc(Helios::UTL_INSTR_NAME_HSI1x);
    allHsi1xRsrc &= rsrc;
    if (allHsi1xRsrc.any())
    dvrMgr->GetDriver("HSI1x")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
    Core::Resource allHsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
    allHsi2xRsrc &= rsrc;
    if (allHsi2xRsrc.any())
        dvrMgr->GetDriver("HSI2x")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);

#if (FINGER_CARD_CONTROL_ENABLE)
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

            //********************************************************
            // Find out the cage location of the instrument slot
            //********************************************************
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

#           if (1)
            //********************************************************
            // Check the finger card name matching
            //********************************************************
			if (curLB != NULL)
			{
				if (! DCVAPI::DiagSupportAPI::rightFingerBoard(curLB, slot, "LTXC_FB_DPS1x"))
				{
					GenericDlog::DLogFailMessage(slot, TR_NO_INT, -1,"Cannot find proper finger card for the slot.","");
					lb_check_status = false;
				}
			}
			else
			{
    			GenericDlog::DLogFailMessage(slot, TR_NO_INT, -1,"Cannot find LB for the slot.","");
				lb_check_status = false;
			}
#           endif
		}
#       if (0)
        //*************************************************
        // Since we have fail messages for the incorrect
        // finger card, the test should continue
        //*************************************************
		if (lb_check_status == false)
		{
			return DCVAPI::DIAGSTATUS_FAIL;
		}
#       endif
	}	// end if (!is_sim ...
	//************************************************************************
	//* End of finger card checking
	//************************************************************************

	Core::HWContext hwc_f;
	Core::Resource lbrdRsrc("LoadBoard");

	//Iterate through all loadboard slots and inventory the finger boards.
	for(Core::SlotRsrcIter sltItr(lbrdRsrc); !sltItr.atEnd(); ++sltItr)
	{
        std::string errMsg;
		int slot = sltItr.getSlotId();
		Core::Resource currSlot = sltItr.getFirstResourceItem();
		Core::HWContext::ResourcePusher hwPush(hwc_f, currSlot);  //Push lbrdRsrc into hwc

		Phoenix::LoadBoard &lbrdObj(*dynamic_cast<Phoenix::LoadBoard*>(&currSlot.getInstrument()));

		lbrdObj.fullReset(hwc_f);  //Reset loadboard to force inventory of fingers
 
		lbName = lbrdObj.getId().getFullName();

        bool ret = CheckSDUFingerBoard(slot, errMsg);
        if (ret == false)
        {
           GenericDlog::DLogFailMessage(slot, TR_NO_INT, -1, errMsg.c_str(),""); 
        }
	}

    int segment = 1;
	if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
        segment = 2;
    }

#if (0)
    SetupSwitchKF(iPins, segment, true, false, false, false);
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Debug: Break KF1=true, KF2=false, KF3=false, KF4=false", "");
    SetupSwitchKF(iPins, segment, false, true, false, false);
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Debug: Break KF1=false, KF2=true, KF3=false, KF4=false", "");
    SetupSwitchKF(iPins, segment, false, false, true, false);
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Debug: Break KF1=false, KF2=flase, KF3=true, KF4=false", "");
    SetupSwitchKF(iPins, segment, false, false, false, true);
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Debug: Break KF1=false, KF2=false, KF3=false, KF4=true", "");
    SetupSwitchKF(iPins, segment, false, false, false, false);
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Debug: Break KF1=false, KF2=false, KF3=false, KF4=false", "");
#endif

#endif // FINGER_CARD_CONTROL_ENABLE

#if (1)
    int tx_map0[] = {1, 2, 3, 6, 7, 8, 9, 10, 11, 12, 14, 15, 17, 18, 20, 21, 23, 24, 25, 26, 27, 28, 29, 31};
    int rx_map0[] = {1, 2, 3, 6, 7, 8, 9, 10, 11, 12, 14, 15, 17, 18, 20, 21, 23, 24, 25, 26, 27, 28, 29, 31};
    int tx_map1[] = {};
    int rx_map1[] = {};
    int tx_map2[] = {};
    int rx_map2[] = {};
    
    for (int relay_state = 0; relay_state < 3; relay_state++)
    {
    int map_count;
    switch (relay_state)
    {
        case 0:
            map_count = sizeof(tx_map0) / sizeof(int);
            break;
        case 1:
            map_count = sizeof(tx_map1) / sizeof(int);
            break;
        case 2:
            map_count = sizeof(tx_map2) / sizeof(int);
            break;
    }

    if (map_count == 0) 
    {
        continue;
    }

    switch (relay_state)
    {
        case 0:
            SD1DcvUtil::buildChannelGroups(iPins, txppins, txnpins, rxppins, rxnpins, tx_map0, rx_map0, map_count);
#           if (FINGER_CARD_CONTROL_ENABLE)
            SetupSwitchKF(iPins, segment, true, false, false, false);
#           endif
            break;
        case 1:
            SD1DcvUtil::buildChannelGroups(iPins, txppins, txnpins, rxppins, rxnpins, tx_map1, rx_map1, map_count);
#           if (FINGER_CARD_CONTROL_ENABLE)
            SetupSwitchKF(iPins, segment, false, true, false, false);
#           endif
            break;
        case 2:
            SD1DcvUtil::buildChannelGroups(iPins, txppins, txnpins, rxppins, rxnpins, tx_map2, rx_map2, map_count);
#           if (FINGER_CARD_CONTROL_ENABLE)
            SetupSwitchKF(iPins, segment, false, false, true, false);
#           endif
            break;
    }
#else
    // Seperate TX channels and RX channels into different groups
    for (int chan = 0; chan < 32; chan++)
    {
        PinGroupFilter	filtGrpBySlot(iPins, 128, chan);
    	utl_IPinML		pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());
		PinML 			pins = UTL_GetPinMLFromPgid(pinInfoGrpBySlot.GetPgid());
#       if (DISPLAY_PIN_NAME_ENABLE)
        std::cout << "TXP:" << chan << " " << pins << std::endl;
#       endif

        int rem = chan % 32;
        if ((rem ==  3) || (rem ==  4) || (rem == 12) || (rem == 15) ||
            (rem == 18) || (rem == 21) || (rem == 29) || (rem == 31))
        {
            continue;
        }

        if (chan == 0)
        {
            txppins = pins;
        }
        else
        {
            txppins += pins;
        }
    }
    for (int chan = 32; chan < 64; chan++)
    {
        PinGroupFilter	filtGrpBySlot(iPins, 128, chan);
    	utl_IPinML		pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());
		PinML 			pins = UTL_GetPinMLFromPgid(pinInfoGrpBySlot.GetPgid());
#       if (DISPLAY_PIN_NAME_ENABLE)
        std::cout << "RXP:" << chan << " " << pins << std::endl;
#       endif

        int rem = chan % 32;
        if ((rem ==  3) || (rem ==  4) || (rem == 12) || (rem == 15) ||
            (rem == 18) || (rem == 21) || (rem == 29) || (rem == 31))
        {
            continue;
        }

        if (chan == 32)
        {
            rxppins = pins;
        }
        else
        {
            rxppins += pins;
        }
          
    }
    for (int chan = 64; chan < 96; chan++)
    {
        PinGroupFilter	filtGrpBySlot(iPins, 128, chan);
    	utl_IPinML		pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());
		PinML 			pins = UTL_GetPinMLFromPgid(pinInfoGrpBySlot.GetPgid());
#       if (DISPLAY_PIN_NAME_ENABLE)
        std::cout << "TXN:" << chan << " " << pins << std::endl;
#       endif

        int rem = chan % 32;
        if ((rem ==  3) || (rem ==  4) || (rem == 12) || (rem == 15) ||
            (rem == 18) || (rem == 21) || (rem == 29) || (rem == 31))
        {
            continue;
        }

        if (chan == 64)
        {
            txnpins = pins;
        }
        else
        {
            txnpins += pins;
        }
         
    }
    for (int chan = 96; chan < 128; chan++)
    {
        PinGroupFilter	filtGrpBySlot(iPins, 128, chan);
    	utl_IPinML		pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());
		PinML 			pins = UTL_GetPinMLFromPgid(pinInfoGrpBySlot.GetPgid());
#       if (DISPLAY_PIN_NAME_ENABLE)
        std::cout << "RXN:" << chan << " " << pins << std::endl;
#       endif

        int rem = chan % 32;
        if ((rem ==  3) || (rem ==  4) || (rem == 12) || (rem == 15) ||
            (rem == 18) || (rem == 21) || (rem == 29) || (rem == 31))
        {
            continue;
        }

        if (chan == 96)
        {
            rxnpins = pins;
        }
        else
        {
            rxnpins += pins;
        }
        
    }
#endif

    PinML txpins(txppins + txnpins);
    PinML rxpins(rxppins + rxnpins);
    PinML allpins(txpins+rxpins);

  	utl_IPinML iTxpins   = UTL_GetInternalPinML(txpins);
  	utl_IPinML iRxpins   = UTL_GetInternalPinML(rxpins);
  	utl_IPinML iRxppins  = UTL_GetInternalPinML(rxppins);
  	utl_IPinML itestpins = UTL_GetInternalPinML(allpins);

#   if (0)  // Debug channel ID
    //*************************************************************
    // This section is used to debug channel ID assignment
    //*************************************************************
  	utl_IPinML iTxppins = UTL_GetInternalPinML(txppins);

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    int mm = 0;
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
			int chan_id = rItr->getInstrRelativeId();
            printf("RSRC mm=%d chan=%d\n", mm, chan_id);
            mm++;
    }

   	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
	{
		int			slot_id = pinIter->GetBoardSlot();
		int			chan_id = pinIter->GetBoardChannel();

        printf("ALL slot=%d chan=%d\n", slot_id, chan_id);
    }

   	for (utl_IPinMLIter pinIter(iTxppins.Begin()); !pinIter.End(); ++pinIter)
	{
		int			slot_id = pinIter->GetBoardSlot();
		int			chan_id = pinIter->GetBoardChannel();

        printf("TXPP slot=%d chan=%d\n", slot_id, chan_id);
    }
   	for (utl_IPinMLIter pinIter(iRxppins.Begin()); !pinIter.End(); ++pinIter)
	{
		int			slot_id = pinIter->GetBoardSlot();
		int			chan_id = pinIter->GetBoardChannel();

        printf("RXPP slot=%d chan=%d\n", slot_id, chan_id);
    }
   	for (utl_IPinMLIter pinIter(iTxpins.Begin()); !pinIter.End(); ++pinIter)
	{
		int			slot_id = pinIter->GetBoardSlot();
		int			chan_id = pinIter->GetBoardChannel();

        printf("TXP slot=%d chan=%d\n", slot_id, chan_id);
    }
   	for (utl_IPinMLIter pinIter(iRxpins.Begin()); !pinIter.End(); ++pinIter)
	{
		int			slot_id = pinIter->GetBoardSlot();
		int			chan_id = pinIter->GetBoardChannel();

        printf("RXP slot=%d chan=%d\n", slot_id, chan_id);
    }
#   endif // Debug channel ID

    SERDES.Initialize(allpins);

    enum { BitSize32 = 32 };
    SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
    SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(allpins);

    Cosmos::CpuTickTime tagSetup0;
    // Establish a new PatternSetup ("PrbsBasicSetup") with a slot data rate 1.2GHz
    // UnitTestSetupObjects baseSetup ("PrbsBasicSetup1");
    // UTL::PatternSetup toggleSetup ("PrbsBasicSetup1");

    SD1DcvUtil::setBaseFreq(itestpins, freqVal);
    FloatM1D value(iPins.GetNumPins(), freqVal * 1.0e6);

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource allHsi1xRsrc(Helios::UTL_PHX_BOARD_NAME_HSI1x);
    allHsi1xRsrc &= rsrc;
    if (allHsi1xRsrc.any()) {
        HELIOS_DRIVER *hsi1xDvr(HeliosDriverMrg::getInstance()->getHeliosDriver(allHsi1xRsrc));
        hsi1xDvr->SetDataRate(iPins, value); // This call will update the info in the cache memory
    }

    Core::Resource allHsi2xRsrc(Helios::UTL_PHX_BOARD_NAME_HSI2x);
    allHsi2xRsrc &= rsrc;
    if (allHsi2xRsrc.any()) {
        HELIOS_DRIVER *hsi2xDvr(HeliosDriverMrg::getInstance()->getHeliosDriver(allHsi2xRsrc));
        hsi2xDvr->SetDataRate(iPins, value); // This call will update the info in the cache memory
    }

    SERDES.SetVswing(txpins, 0.8);   // VSwing  = 800mV

#   if (DISPLAY_VSWING_SETTINGS_ENABLE)
    FloatM1D swing_data(txpins.GetNumPins(), 0.0);
    swing_data = SERDES.GetVswing(txpins);
    for (int n= 0; n < txpins.GetNumPins(); n++)
    {
        printf("TX chan=%d val=%f\n", n, swing_data[SITE_1][n]);
    }
#   endif

    SERDES.SetVod   (rxpins, 0.00);    // VThresh = 0.0V
    SERDES.Connect(allpins, SERDES_DCL_TO_DUT);

    // SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP), 0);
    // SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0);
    // SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0);
    SERDES.SetEqualization(rxpins, 0, 1);
    Cosmos::CpuTickTime tagSetup1;

    SERDES.DeleteAllWaveforms();
    SERDES.DeleteAllSequences();

    // Cosmos::CpuTickTime tagSeq0;
    int expSymCount = 4124; // Must match compare count value.
#   if (USING_PRBS)
    DatasetStruct TxDStruct("Drive",   "", "PRBS7", "COUNT 64, RPT INF");
    DatasetStruct RxDStruct("Compare", "", "PRBS7", "COUNT 4124");
#   else
    DatasetStruct TxDStruct("Drive",   "", "TOGGLE", "COUNT 64, RPT INF");
    DatasetStruct RxDStruct("Compare", "", "TOGGLE", "COUNT 4124");
#   endif

    utl_IPinML txipins(UTL_GetInternalPinML(txpins));
    UTL::PinML hsi1xTxPins;
    UTL::PinML hsi2xTxPins;
    SD1DcvUtil::getPinMLFromIPinMLForHsix(txipins, hsi1xTxPins, hsi2xTxPins);

    utl_IPinML rxipins(UTL_GetInternalPinML(rxpins));
    UTL::PinML hsi1xRxPins;
    UTL::PinML hsi2xRxPins;
    SD1DcvUtil::getPinMLFromIPinMLForHsix(rxipins, hsi1xRxPins, hsi2xRxPins);

    if (hsi1xTxPins.GetNumPins() > 0) {
        SERDES.DefineDataset("TX_DataSetHsi1x", hsi1xTxPins, TxDStruct);
        SERDES.DefineSequence("TX_Sequence", hsi1xTxPins, SERDES_DISPARITY_NONE, BitSize32); 
        SERDES.AddDataset("TX_Sequence", "TX_DataSetHsi1x"); 
        SERDES.EndSequence("TX_Sequence");
    }
    if (hsi2xTxPins.GetNumPins() > 0) {
        SERDES.DefineDataset("TX_DataSetHsi2x", hsi2xTxPins, TxDStruct);
        SERDES.DefineSequence("TX_Sequence", hsi2xTxPins, SERDES_DISPARITY_NONE, BitSize32); 
        SERDES.AddDataset("TX_Sequence", "TX_DataSetHsi2x"); 
        SERDES.EndSequence("TX_Sequence");
    }

    if (hsi1xRxPins.GetNumPins() > 0) {
        SERDES.DefineDataset("RX_DataSetHsi1x", hsi1xRxPins, RxDStruct);
        SERDES.DefineSequence("RX_Sequence", hsi1xRxPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset("RX_Sequence", "RX_DataSetHsi1x"); 
        SERDES.EndSequence("RX_Sequence");
    }
    if (hsi2xRxPins.GetNumPins() > 0) {
        SERDES.DefineDataset("RX_DataSetHsi2x", hsi2xRxPins, RxDStruct);
        SERDES.DefineSequence("RX_Sequence", hsi2xRxPins, SERDES_DISPARITY_NONE, BitSize32);
        SERDES.AddDataset("RX_Sequence", "RX_DataSetHsi2x"); 
        SERDES.EndSequence("RX_Sequence");
    }
    // Cosmos::CpuTickTime tagSeq1;

    // Cosmos::CpuTickTime tagLoad0;
    SERDES.Stop("TX_Sequence");
    SERDES.Stop("RX_Sequence");
    // Cosmos::CpuTickTime tagLoad1;

    // Cosmos::CpuTickTime tagTx0;
    // SERDES.SetEmphasis(txpins, SERDES_EMPHASIS_PRE_TAP, 1);

    if (freqVal == 12500.0)
    {
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 1);
    }
    SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
    TMResultM ttxstat = SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
    // Cosmos::CpuTickTime tagTx1;

    // ========= LoadBoard Setup =========
    Cosmos::ArrayOfInt invSet(4);

#   if (USING_PRBS)
    invSet[0] = 0x01000000;
    invSet[1] = 0x00000000;
    invSet[2] = 0x00000000;
    invSet[3] = 0x00000000;
#   else
    invSet[0] = 0x00010101;
    invSet[1] = 0x01010101;
    invSet[2] = 0x01010101;
    invSet[3] = 0x01010101;
#   endif

    // setup loopback after starting TX.  Tx setup could clear out prior settings.
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr);
        if (isLoadBoardOn) {
            reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0);
            reg.dmaWrite(HELIOS::SV3D::TX_POL_INV, invSet); // Manually set Tx invert to match screwed up loadboard after SERDES.Start(TX)
        }
        else {
            reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0xffff); // Put all channels into internal Tx->Rx Diagnostic loopback mode 
        }
    }
    SD1DcvUtil::microSecDly(iPins, 40000); // 40 ms

    // ========= LoadBoard Setup =========

    // Cosmos::CpuTickTime tagRx0;
    SERDES.Start("RX_Sequence", false); // Start reciever checking (immediate).
    TMResultM trxstat = SERDES.WaitForSequenceResult("RX_Sequence", TM_PASS); // Start reciever checking (immediate).
    // Cosmos::CpuTickTime tagRx1;

    SerdesAlarmsM1D tstAlarms = SERDES.ReadAlarms(allpins);
    // Check point of the test
    // CHECK_EQUAL(expAlarms, tstAlarms);chengwle_U1709_HSI1X_168767_0723
    // CHECK_EQUAL(TMResultM(TM_PASS), ttxstat);
    // CHECK_EQUAL(TMResultM(TM_PASS), trxstat);

    // PinML rppins("All_RXp");
    unsigned int expTCount(BitSize32 * expSymCount);
    UnsignedM1D expTCntM1D(rxppins.GetNumPins(), expTCount);
    UnsignedM1D expECntM1D(rxppins.GetNumPins(), 0);
    UnsignedM1D errCount(rxppins.GetNumPins(), 0);

	// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Debug: Going to read error counters", "");
    SERDES.ReadCounter(rxppins, SERDES_FAIL_COUNTER, errCount, 0);

    // If we iterate on utl_IPinML directly, the chan_id will be from 1 throgh 32 for each 
    // channel group. 
	int		index = 0;
	const Core::Resource rsrc_rxp(iRxppins.GetFilteredTesterBusResource());
	for (Core::RsrcItemIter rItr(rsrc_rxp); !rItr.atEnd(); ++rItr)
    {
        
	    int slot_id = rItr->getSlotId();
		int chan_id = rItr->getInstrRelativeId();
		bool		check;
        char comments[128];

        sprintf(comments, "Error Count, %s", freqName.c_str());

		check = GenericDlog::DLog(freq_index * 100 + 20, slot_id, chan_id - 32 + 1, 
                                    errCount[SITE_1][index],
                                    expECntM1D[SITE_1][index],
                                    expECntM1D[SITE_1][index],
                                    expECntM1D[SITE_1][index],
                                    DCV::DLOG_SCALE_NONE,
                                    DCV::DLOG_UNIT_INT, comments );
        index++;
	}

    SERDES.Stop("TX_Sequence");
    SERDES.Stop("RX_Sequence");

    if (!isLoadBoardOn) {
        for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0);
        }
    }

    SERDES.Disconnect(allpins, SERDES_DCL_TO_DUT);
    }

}

#endif  // Comment out entire routines
