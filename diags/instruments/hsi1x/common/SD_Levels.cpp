//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD_Levels.cpp
// Description:
//   Implementation of levels tests instrument swing, vod, and common mode.
//
//////////////////////////////////////////////////////////////////////////////////////
#include <sstream>
#include "SD_Levels.h"
#include "dev/TaskFactory.h"
#include "UDSTask.h"
#include "../check/SD1_Check_TestID_Registry.h"
#include "../cal/SD1_Cal_TestID_Registry.h"
#include "../verify/SD1_Verify_TestID_Registry.h"
#include "support_lib/hsix/cal_data/HSI1xCalData.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "genericDlog.h"                             // for GenericDlog
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
///#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
//#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dev/PinGroupFilter.h"

#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"
#include "testerbus/hwaccess/HWContext.h"


#include "config/phx_hsi1x/SV3D_RegDefinition.h"

#include "cosmlib/numeric/EngValue.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

#include "dev/UTLDriver.h"
#include "dev/UTLDriverManager.h"

#include "dev/DcvApiDiagSupport.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

#include "cosmlib/time/CpuTickTime.h"
#include "SD1_DiagUtil.h"
#include "DcvPmu.h"
#include "libdiags/DcvUtils/DcvZoneSearch.h"


using namespace LTXC;
using namespace LTXC::Core;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;
using Helios::SV3DResourceConverter;
///using namespace LTXC::PHX_HSI2x::SEG1::HS2;

namespace{

	enum PinPairs{

		TXP_TXN = 0,
		TXP_RXP,
		TXN_RXN,
		RXP_RXN,

	};

	enum SV3DCalModes{
		INIT_CAL         = 0x01,
		LOAD_CAL_EEPROM  = 0x02,
		LOAD_CAL_FILE    = 0x04,
		DIAG_CAL         = 0x08,
		DEFAULT_CAL      = 0x10,
	};

	void filterPairlessPins(const utl_IPinML& iPinsSlot, PinML & pairedPins, PinPairs pairs)
	{
		int start = 0;
		int end = 64;
		switch(pairs){
			case TXP_TXN://txp-txn
				start = 0;
				end = 32;
				break;
			case RXP_RXN://rxp-rxn
				start = 32;
				end = 64;
				break;
		default:
		  break;
		}

		for (int idx = start; idx < end; ++idx) {

			PinGroupFilter filtGrp(iPinsSlot, 64, idx);
			utl_IPinML iPinsPairs = filtGrp.PinMLGroup();
			PinML pins(UTL_GetPinMLFromPgid(iPinsPairs.GetPgid()));

			if(pins.GetNumPins() == 1){ //if 2 then there are a pair
				std::cout << "WARNING::This test requires pin pairs. Lone pin detected will be deselected from test: " << pins << std::endl;
				continue;
			}

			pairedPins += pins;
			///std::cout << "print pins: " << pins << std::endl;
		}
	}

	void setSV3DCalModeState(const SV3DResourceConverter& lanes, int caltype, int value){

		int global = 0;
		int stateReg = 0;

		const double SV3D_SWING_STATE = 0x956;
		const double SV3D_VOD_STATE = 0x958;

		Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
		Core::Register &reg(hwc.getRegister());

		switch(caltype){
			case SV3D_SWING:
				global = 1;
				stateReg = SV3D_SWING_STATE;//This must be change to acutal register name when it becomes available
				break;
			case SV3D_VOD:
				global = 1;
				stateReg = SV3D_VOD_STATE;//This must be change to acutal register name when it becomes available
				break;
			default:
				return;

		}

		if (global == 0){
			for (Core::SegmentRsrcIter segItr(lanes); !segItr.atEnd(); ++segItr){
				for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
					//int chan = ((*rItr).getInstrRelativeId()%128+1);
					//int const slot(segItr.getSlotId());
					// Push resource into the hardware context for access.Node
					//Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
					reg.setResource(*rItr);
					reg.write(stateReg, value);
				} // for rItr
			} //for (SegmentRsrcIter
		} else{
			for (Core::SegmentRsrcIter segItr(lanes); !segItr.atEnd(); ++segItr){
				//int chan = ((*rItr).getInstrRelativeId()%128+1);
				//int const slot(segItr.getSlotId());
				// Push resource into the hardware context for access.Node
				//Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
				reg.setResource(*segItr);
				reg.write(stateReg, value);
			} //for (SegmentRsrcIter
		}
		return;
	}

	void writeSwingCaltoHwTempRegs(const utl_IPinML& iPins, bool defaultCal, bool loadPreCal, bool isRead = false)
	{
		Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
		Core::Register &reg(hwc.getRegister());
		const SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
		double const HELIOS_SWING_OFFSET_LSB(1.0e-6);
		double const HELIOS_SWING_SLOPE_LSB(1/pow(2.0, 28));
		unsigned int const HELIOS_SWING_REG_DATA(0xFFFFFFFF); // 32 bit register value
		int cmOffOffsetDefault = 2.0e-6 / HELIOS_SWING_OFFSET_LSB;
		int cmOffGainDefault = 1.0 / HELIOS_SWING_SLOPE_LSB;
		int cmOnOffsetDefault = 2.0e-6 / HELIOS_SWING_OFFSET_LSB;
		int cmOnGainDefault = LTXC::Helios::SWING_CM_DEFAULT_GAIN / HELIOS_SWING_SLOPE_LSB;

		for (Core::SegmentRsrcIter segItr(lanes); !segItr.atEnd(); ++segItr) {
			int slot = segItr->getSlotId();

			Helios::HSI2xCalData *calData = 0;

			if (!defaultCal)
			{
				Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
				calData = &Helios::HSI2xCalData::reference(instr->getInstrInfo());
			}

			for (Core::RsrcItemIter itr(*segItr); !itr.atEnd(); ++itr) {
				int chan = (*itr).getInstrRelativeId()%128;
				reg.setResource(*itr);

				int swingOffset = cmOffOffsetDefault;;
				int swingSlope = cmOffGainDefault;
				int swingCmOnOffset = cmOnOffsetDefault;
				int swingCmOnSlope = cmOnGainDefault;

				double convert = 0.0;
				if (!defaultCal && !isRead)
				{
					//disallow negative offset values for swing cal to workaround bug in Instrospect Module that wraps around and sets swing value to maximum if programmed value is low (near 20mV)
					convert = calData->factoryCal.swing.getElement()[0][chan].getD(0);
					convert = (convert < 2.0e-6) ? 2.0e-6 : convert;
					swingOffset = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_SWING_OFFSET_LSB, HELIOS_SWING_REG_DATA);
					convert = calData->factoryCal.swing.getElement()[0][chan].getD(1);
					swingSlope = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_SWING_SLOPE_LSB, HELIOS_SWING_REG_DATA);

					convert = (!loadPreCal) ? calData->factoryCal.swing.getElement()[1][chan].getD(0) : calData->factoryCal.preCal.getElement()[chan].getD(0);
					convert = (convert < 2.0e-6) ? 2.0e-6 : convert;
					swingCmOnOffset = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_SWING_OFFSET_LSB, HELIOS_SWING_REG_DATA);
					convert = (!loadPreCal) ? calData->factoryCal.swing.getElement()[1][chan].getD(1) : calData->factoryCal.preCal.getElement()[chan].getD(1);
					swingCmOnSlope = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_SWING_SLOPE_LSB, HELIOS_SWING_REG_DATA);
				}

				if (!isRead) {
					reg.write(0x514,swingOffset);
					reg.write(0x516,swingSlope);
					reg.write(0x518,swingCmOnOffset);
					reg.write(0x51A,swingCmOnSlope);
				} else {

					int value1 = reg.read(0x514);
					int value2 = reg.read(0x516);
					int value3 = reg.read(0x518);
					int value4 = reg.read(0x51A);
					int value5 = reg.read(0x956);

					std::cout << "Slot: " << slot << " chan: " << chan+1 << " Bus: " << itr.getRegisterBus().getName() << std::endl;
					std::cout << " reg 0x514 : " << value1 << std::endl;
					std::cout << " reg 0x516 : " << value2 << std::endl;
					std::cout << " reg 0x518 : " << value3 << std::endl;
					std::cout << " reg 0x51A : " << value4 << std::endl;
					std::cout << " reg 0x956 : " << value5 << std::endl;
				}
			}
		}
	}

	bool writeSwingCaltoHw(const utl_IPinML& iPins, int cal_mode)
	{
		double const HELIOS_SWING_OFFSET_LSB(1.0e-6);
		double const HELIOS_SWING_SLOPE_LSB(1/pow(2.0, 28));
		unsigned int const HELIOS_SWING_REG_DATA(0xFFFFFFFF); // 32 bit register value
		int cmOffGain = 1.0 / HELIOS_SWING_SLOPE_LSB;
		int cmOnGain = LTXC::Helios::SWING_CM_DEFAULT_GAIN / HELIOS_SWING_SLOPE_LSB;
		const int MAX_CHANNEL = 32;

		Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
		Core::Register &reg(hwc.getRegister());
		const SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
		bool writeDefault2Flash = false;
		int slot = 0;

		///setSV3DCalModeState(lanes, SV3D_SWING, 0);

		hwc.usDelay().wait();  // wait for pending delay to complete

		for (Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr)
		{
			if ((segLaneItr.getRegisterBus().getName().find("BusA") == std::string::npos))
				continue;

			//reg.setResource(*segLaneItr);
			Helios::HSI2xCalData *calData = 0;

			slot = segLaneItr->getSlotId();

			int swingOffset[MAX_CHANNEL];
			int swingSlope[MAX_CHANNEL];
			int swingCmOnOffset[MAX_CHANNEL];
			int swingCmOnSlope[MAX_CHANNEL];

			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
			if(cal_mode & (LOAD_CAL_FILE | LOAD_CAL_EEPROM))
			{
				calData = &Helios::HSI2xCalData::reference(instr->getInstrInfo());

				if (!calData->factoryCal.swing.isValid()) {
					GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 1,"Swing Cal not valid.","");
					return false;
				}
			}
			else if(cal_mode == DIAG_CAL) //Save data to Cal file
			{
				calData = &Helios::HSI2xCalData::reference(instr->getInstrInfo());
			}
			else if (cal_mode == INIT_CAL)
			{
				writeDefault2Flash = true;
			}
			else{
				GenericDlog::DLogTestMessage(2, "\n Cal Mode not recognized. Exiting... \n");
				return false;
			}

			//Set arrays to default values
			for (int i = 0; i < MAX_CHANNEL; i++)
			{
				swingOffset[i] = 0;
				swingSlope[i] = cmOffGain;
				swingCmOnOffset[i] = 0;
				swingCmOnSlope[i] = cmOnGain;
			}

			if (!writeDefault2Flash){

				double convert = 0.0;
				for (int i = 0; i < MAX_CHANNEL; i++)
				{
					//disallow negative offset values for swing cal to workaround bug in Instrospect Module that wraps around and sets swing value to maximum if programmed value is low (near 20mV)
					convert = calData->factoryCal.swing.getElement()[0][i].getD(0);
					convert = (convert < 2.0e-6) ? 2.0e-6 : convert;
					swingOffset[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_SWING_OFFSET_LSB, HELIOS_SWING_REG_DATA);
					convert = calData->factoryCal.swing.getElement()[0][i].getD(1);
					swingSlope[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_SWING_SLOPE_LSB, HELIOS_SWING_REG_DATA);

					convert = calData->factoryCal.swing.getElement()[1][i].getD(0);
					convert = (convert < 2.0e-6) ? 2.0e-6 : convert;
					swingCmOnOffset[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_SWING_OFFSET_LSB, HELIOS_SWING_REG_DATA);
					convert = calData->factoryCal.swing.getElement()[1][i].getD(1);
					swingCmOnSlope[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_SWING_SLOPE_LSB, HELIOS_SWING_REG_DATA);
				}
			}

			Cosmos::ArrayOfInt swingOffsetHw(swingOffset, MAX_CHANNEL, false);
			Cosmos::ArrayOfInt swingSlopeHw(swingSlope, MAX_CHANNEL, false);
			Cosmos::ArrayOfInt swingCmOnOffsetHw(swingCmOnOffset, MAX_CHANNEL, false);
			Cosmos::ArrayOfInt swingCmOnSlopeHw(swingCmOnSlope, MAX_CHANNEL, false);
#if 0
			for(int i = 0; i < MAX_CHANNEL; i++){
				std::cout <<"swingOffsetHw [" << i << "]= " << swingOffsetHw[i] << std::endl;
				std::cout <<"swingSlopeHw [" << i << "]= "<< std::hex << swingSlopeHw[i] << std::dec << std::endl;
				std::cout <<"swingCmOnOffsetHw [" << i << "]= " << swingCmOnOffsetHw[i] << std::endl;
				std::cout <<"swingCmOnSlopeHw [" << i << "]= "<< std::hex << swingCmOnSlopeHw[i] << std::dec << std::endl;
			}
#endif

			reg.setResource(*segLaneItr);
			hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();         
			hwc.usDelay().wait();
			reg.dmaWrite(0x515, swingOffsetHw);
			hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
			hwc.usDelay().wait();
			reg.dmaWrite(0x517, swingSlopeHw);
			hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
			hwc.usDelay().wait();
			reg.dmaWrite(0x519, swingCmOnOffsetHw);
			hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
			hwc.usDelay().wait();
			reg.dmaWrite(0x51B, swingCmOnSlopeHw);
			hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
			hwc.usDelay().wait();
		}

		hwc.usDelay().wait();  // wait for all segment delays to complete

		// Reflash here
		bool ret = SD1DcvUtil::reflashBoard(iPins);
		if (ret != false)
		{
			char buff[128];
			sprintf(buff, "\nCal data has been reflashed.");
			GenericDlog::DLogTestMessage(2, buff);
		}
		else
		{
			GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"Failed to reflash Cal data, calibration failed.","");
		}
		return ret;
	}

	void writeVodCaltoHwTempRegs(const utl_IPinML& iPins, bool defaultCal, bool isRead = false)
	{
		Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
		Core::Register &reg(hwc.getRegister());
		const SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
		double const HELIOS_VOD_SLOPE_LSB(1/pow(2.0, 28));
		double const HELIOS_VOD_4th5th_LSB(1/pow(2.0, 44));
		double const HELIOS_VOD_OFFSET_LSB(1.0e-6);
		double const HELIOS_VOD_SQUARE_LSB((HELIOS_VOD_SLOPE_LSB/1.0e-3));
		double const HELIOS_VOD_CUBIC_LSB((HELIOS_VOD_SLOPE_LSB/HELIOS_VOD_OFFSET_LSB));
		double const HELIOS_VOD_QUAD_LSB((HELIOS_VOD_4th5th_LSB/(HELIOS_VOD_OFFSET_LSB*1.0e-3)));
		double const HELIOS_VOD_QUINT_LSB((HELIOS_VOD_4th5th_LSB/(HELIOS_VOD_OFFSET_LSB*HELIOS_VOD_OFFSET_LSB)));
		unsigned int const HELIOS_VOD_REG_DATA(0xFFFFFFFF); // 32 bit register value

		int vodOffset = (0.0 / HELIOS_VOD_OFFSET_LSB);
		int vodGain = (1.0 / HELIOS_VOD_SLOPE_LSB);
		int vodSquare = (0.0 / HELIOS_VOD_SQUARE_LSB);
		int vodCubic = (0.0 / HELIOS_VOD_CUBIC_LSB);
		int vodQuad = (0.0 / HELIOS_VOD_QUAD_LSB);
		int vodQuint = (0.0 / HELIOS_VOD_QUINT_LSB);

		if (!isRead) {
			setSV3DCalModeState(lanes, SV3D_VOD, 1);
		}

		for (Core::SegmentRsrcIter segItr(lanes); !segItr.atEnd(); ++segItr) {
			int slot = segItr->getSlotId();

			Helios::HSI2xCalData *calData = 0;

			if (!defaultCal)
			{
				Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
				calData = &Helios::HSI2xCalData::reference(instr->getInstrInfo());
			}
			//reg.setResource(*segItr);
			///std::cout << " Bus: " << reg.getRegisterBusName() << " getRsrcCode() " << std::hex << reg.getRsrcCode() << std::dec << std::endl;

			for (Core::RsrcItemIter itr(*segItr); !itr.atEnd(); ++itr) {
				int chan = (*itr).getInstrRelativeId()%128;
				int laneChan = chan%32;
				reg.setResource(*itr);

				double convert = 0.0;
				if (!defaultCal && !isRead)
				{
					convert = calData->factoryCal.vod.getElement()[laneChan].getD(0);
					vodOffset = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_VOD_OFFSET_LSB, HELIOS_VOD_REG_DATA);
					convert = calData->factoryCal.vod.getElement()[laneChan].getD(1);
					vodGain = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_VOD_SLOPE_LSB, HELIOS_VOD_REG_DATA);
					convert = calData->factoryCal.vod.getElement()[laneChan].getD(2);
					vodSquare = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_VOD_SQUARE_LSB, HELIOS_VOD_REG_DATA);
					convert = calData->factoryCal.vod.getElement()[laneChan].getD(3);
					vodCubic = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_VOD_CUBIC_LSB, HELIOS_VOD_REG_DATA);
					convert = calData->factoryCal.vod.getElement()[laneChan].getD(4);
					vodQuad = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_VOD_QUAD_LSB, HELIOS_VOD_REG_DATA);
					convert = calData->factoryCal.vod.getElement()[laneChan].getD(5);
					vodQuint = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_VOD_QUINT_LSB, HELIOS_VOD_REG_DATA);
				}

				if (!isRead) {
					reg.write(0x414, vodOffset);
					reg.write(0x416, vodGain);
					reg.write(0x418, vodSquare);
					reg.write(0x41A, vodCubic);
					reg.write(0x41C, vodQuad);
					reg.write(0x41E, vodQuint);
				} else {

					int value1 = reg.read(0x414);
					int value2 = reg.read(0x416);
					int value3 = reg.read(0x418);
					int value4 = reg.read(0x41A);
					int value5 = reg.read(0x41C);
					int value6 = reg.read(0x41E);
					int value7 = reg.read(0x958);

					std::cout << "Slot: " << slot << " chan: " << chan+1 << " Bus: " << itr.getRegisterBus().getName() << std::endl;
					std::cout << " reg 0x414 : " << value1 << std::endl;
					std::cout << " reg 0x416 : " << value2 << std::endl;
					std::cout << " reg 0x418 : " << value3 << std::endl;
					std::cout << " reg 0x41A : " << value4 << std::endl;
					std::cout << " reg 0x41C : " << value5 << std::endl;
					std::cout << " reg 0x41E : " << value6 << std::endl;
					std::cout << " reg 0x958 : " << value7 << std::endl;

				}
			}
		}
	}

	bool writeVodCaltoHw(const utl_IPinML& iPins, int cal_mode)
	{
		double const HELIOS_VOD_OFFSET_LSB(1.0e-6);
		double const HELIOS_VOD_SLOPE_LSB(1/pow(2.0, 28));
		double const HELIOS_VOD_4th5th_LSB(1/pow(2.0, 44));
		double const HELIOS_VOD_SQUARE_LSB(HELIOS_VOD_SLOPE_LSB/1.0e-3);
		double const HELIOS_VOD_CUBIC_LSB(HELIOS_VOD_SLOPE_LSB/(HELIOS_VOD_OFFSET_LSB));
		double const HELIOS_VOD_QUAD_LSB((HELIOS_VOD_4th5th_LSB/(HELIOS_VOD_OFFSET_LSB*1.0e-3)));
		double const HELIOS_VOD_QUINT_LSB((HELIOS_VOD_4th5th_LSB/(HELIOS_VOD_OFFSET_LSB*HELIOS_VOD_OFFSET_LSB)));
		unsigned int const HELIOS_VOD_REG_DATA(0xFFFFFFFF); // 32 bit register value
		const int MAX_CHANNEL = 32;
		int vodOffset = (0.0 / HELIOS_VOD_OFFSET_LSB);
		int vodGain = (1.0 / HELIOS_VOD_SLOPE_LSB);
		int vodSquare = (0.0 / HELIOS_VOD_SQUARE_LSB);
		int vodCubic = (0.0 / HELIOS_VOD_CUBIC_LSB);
		int vodQuad = (0.0 / HELIOS_VOD_QUAD_LSB);
		int vodQuint = (0.0 / HELIOS_VOD_QUINT_LSB);

		Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
		Core::Register &reg(hwc.getRegister());
		const SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
		bool writeDefault2Flash = false;
		int slot = 0;

		setSV3DCalModeState(lanes, SV3D_VOD, 0);

		hwc.usDelay().wait();  // wait for pending delay to complete

		for (Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr)
		{
			if ((segLaneItr.getRegisterBus().getName().find("BusA") == std::string::npos))
				continue;

			//reg.setResource(*segLaneItr);
			Helios::HSI2xCalData *calData = 0;

			slot = segLaneItr->getSlotId();

			int rxThresholdOffset[MAX_CHANNEL];
			int rxThresholdSlope[MAX_CHANNEL];
			int rxThresholdSquare[MAX_CHANNEL];
			int rxThresholdCubic[MAX_CHANNEL];
			int rxThresholdQuad[MAX_CHANNEL];
			int rxThresholdQuint[MAX_CHANNEL];

			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
			if(cal_mode & (LOAD_CAL_FILE | LOAD_CAL_EEPROM))
			{
				calData = &Helios::HSI2xCalData::reference(instr->getInstrInfo());

				if (!calData->factoryCal.vod.isValid()) {
					GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 1,"Vod Cal not valid.","");
					return false;
				}
			}
			else if(cal_mode == DIAG_CAL) //Save data to Cal file
			{
				calData = &Helios::HSI2xCalData::reference(instr->getInstrInfo()/*,Core::InstrCal::FACTORY_CAL*/);
			}
			else if (cal_mode == INIT_CAL)
			{
				writeDefault2Flash = true;
			}
			else{
				GenericDlog::DLogTestMessage(2, "\n Cal Mode not recognized. Exiting... \n");
				return false;
			}

			//Set arrays to default values
			for (int i = 0; i < MAX_CHANNEL; i++)
			{
				rxThresholdOffset[i] = vodOffset;
				rxThresholdSlope[i] = vodGain; // 1.0*RxThreshold_LSB (2^28)
				rxThresholdSquare[i] = vodSquare;
				rxThresholdCubic[i] = vodCubic;
				rxThresholdQuad[i] = vodQuad;
				rxThresholdQuint[i] = vodQuint;
			}

			if (!writeDefault2Flash){

				double convert = 0.0;
				for (int i = 0; i < MAX_CHANNEL; i++)
				{
					convert = calData->factoryCal.vod.accessElement()[i].getD(0);
					rxThresholdOffset[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_VOD_OFFSET_LSB, HELIOS_VOD_REG_DATA);
					convert = calData->factoryCal.vod.accessElement()[i].getD(1);
					rxThresholdSlope[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_VOD_SLOPE_LSB, HELIOS_VOD_REG_DATA);
					convert = calData->factoryCal.vod.accessElement()[i].getD(2);
					rxThresholdSquare[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_VOD_SQUARE_LSB, HELIOS_VOD_REG_DATA);
					convert = calData->factoryCal.vod.accessElement()[i].getD(3);
					rxThresholdCubic[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_VOD_CUBIC_LSB, HELIOS_VOD_REG_DATA);
					convert = calData->factoryCal.vod.accessElement()[i].getD(4);
					rxThresholdQuad[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_VOD_QUAD_LSB, HELIOS_VOD_REG_DATA);
					convert = calData->factoryCal.vod.accessElement()[i].getD(5);
					rxThresholdQuint[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
						convert, HELIOS_VOD_QUINT_LSB, HELIOS_VOD_REG_DATA);
				}
			}

			Cosmos::ArrayOfInt rxThresholdOffsetHw(rxThresholdOffset, MAX_CHANNEL, false);
			Cosmos::ArrayOfInt rxThresholdSlopeHw(rxThresholdSlope, MAX_CHANNEL, false);
			Cosmos::ArrayOfInt rxThresholdSquareHw(rxThresholdSquare, MAX_CHANNEL, false);
			Cosmos::ArrayOfInt rxThresholdCubicHw(rxThresholdCubic, MAX_CHANNEL, false);
			Cosmos::ArrayOfInt rxThresholdQuadHw(rxThresholdQuad, MAX_CHANNEL, false);
			Cosmos::ArrayOfInt rxThresholdQuintHw(rxThresholdQuint, MAX_CHANNEL, false);
#if 0
			for(int i = 0; i < MAX_CHANNEL; i++){
				std::cout <<"rxThresholdOffsetHw [" << i << "]= "<< rxThresholdOffsetHw[i] << std::endl;
				std::cout <<"rxThresholdSlopeHw [" << i << "]= "<< rxThresholdSlopeHw[i] << std::endl;
				std::cout <<"rxThresholdSquareHw [" << i << "]= "<< rxThresholdSquareHw[i] << std::endl;
				std::cout <<"rxThresholdCubicHw [" << i << "]= "<< rxThresholdCubicHw[i] << std::endl;
				std::cout <<"rxThresholdQuadHw [" << i << "]= "<< rxThresholdQuadHw[i] << std::endl;
				std::cout <<"rxThresholdQuintHw [" << i << "]= "<< rxThresholdQuintHw[i] << std::endl;
			}
#endif
			reg.setResource(*segLaneItr);
			hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
			hwc.usDelay().wait();
			reg.dmaWrite(0x415, rxThresholdOffsetHw);
			hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
			hwc.usDelay().wait();
			reg.dmaWrite(0x417, rxThresholdSlopeHw);
			hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
			hwc.usDelay().wait();
			reg.dmaWrite(0x419, rxThresholdSquareHw);
			hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
			hwc.usDelay().wait();
			reg.dmaWrite(0x41B, rxThresholdCubicHw);
			hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
			hwc.usDelay().wait();
			reg.dmaWrite(0x41D, rxThresholdQuadHw);
			hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
			hwc.usDelay().wait();
			reg.dmaWrite(0x41F, rxThresholdQuintHw);
			hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
			hwc.usDelay().wait();
		}

		hwc.usDelay().wait();  // wait for all segment delays to complete

		// Reflash here
		bool ret = SD1DcvUtil::reflashBoard(iPins);
		if (ret != false)
		{
			char buff[128];
			sprintf(buff, "\nCal data has been reflashed.");
			GenericDlog::DLogTestMessage(2, buff);
		}
		else
		{
			GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"Failed to reflash Cal data, calibration failed.","");
		}
		return ret;
	}

	//******************************************************
	//* Support binary and linear searches
	//******************************************************

#define FILT_OUT_SEARCH_DATA            1
#define VRF_LINEAR_SEARCH_STEP          1
#define DRIVER_VALIDATION_DISABLE       1
#define HOT_ZONE_TESTING                1   // 0: all in one zone; 1: one zone per slot

#define DISPLAY_HOT_ZONE                0 
#define DISPLAY_VODTHRESHOLD_VALUE      0 

	int const SEARCH_SAMPLE_COUNT(1);
	double const SEARCH_FILT_RATE(0.5);

	// add some padding steps to the linear search to search 16 wider steps further than the hotzone.
	// Note: Since the generic linear search algorithm does not include the first and last points of
	//       the linear search points during the analysis, only 14 points of padding is used here.
	int const LINEAR_STEP_ZONE_PADDING(0);

	class VodStep : public DCV::DcvSearchStep
	{
		protected:
			int verbose;
			double vodThreshold;
			double scanVStart;
			double scanVEnd;
			int bertBitCount;
			UnsignedM2D & vodBertCount;
			int stepValue;
			int phsNum;

		public:
			//******************************************************
			//* Constructor
			//******************************************************
			VodStep(
					utl_IPinML const &  iPinsRxP,
					unsigned int        pinsPerHotzone,
					unsigned int        samplesPerExec,
					double              LSB,
					UnsignedM2D      &  scanResult
			       ) : DcvSearchStep(iPinsRxP, pinsPerHotzone, samplesPerExec, LSB, LINEAR_STEP_ZONE_PADDING), vodBertCount(scanResult)
			{
				verbose = 0;
				vodThreshold = 0.0;
				bertBitCount = 0;
			}

			//******************************************************
			//* Destructor
			//******************************************************
			~VodStep(){

			}

			//******************************************************
			//*
			//******************************************************
			void setVerbose(int value)
			{
				verbose = value;
			}

			void setThereshold(int value)
			{
				bertBitCount = value;
			}

			void scanVRange(double startV, double endV)
			{
				scanVStart = startV;
				scanVEnd = endV;
			}

			void setPhsSampleNum(int value)
			{
				phsNum = value;
			}
			//******************************************************
			//*
			//******************************************************
			virtual bool SetupStep(utl_IPinML const & zonePins, int hwVal);

			//******************************************************
			//* Use default
			//******************************************************
			bool ExecuteStep();

			//******************************************************
			//*
			//******************************************************
			virtual void GetSampleCounts(utl_IPinML const & zonePins, UTL::UnsignedS1D &count);

	}; // class VodStep

	//******************************************************
	//* Support binary and linear searches
	//******************************************************

	//******************************************************
	//*
	//******************************************************
	bool VodStep::SetupStep(utl_IPinML const & zonePins, int hwVal)
	{

		vodThreshold = LSB * hwVal;
		stepValue = hwVal - round(scanVStart / LSB);

# if (DISPLAY_VODTHRESHOLD_VALUE)
		char ss[128];
		sprintf(ss, "SetupStep: VTH=%X val=%e", hwVal, vodThreshold);
		GenericDlog::DLog(50000, ss, 0, 0, 0, U_INT, "", 0, 0); // Debug statement
# endif
		return true;
	}

	//******************************************************
	//* Use default: the class definition says that it runs pattern if needed; otherwise, use default, which is just a delay
	//******************************************************
	bool VodStep::ExecuteStep()
	{

		return true;
	};

	//******************************************************
	//*
	//******************************************************
	void VodStep::GetSampleCounts(utl_IPinML const & zonePins, UTL::UnsignedS1D &count)
	{
		PinML pinMLZonePinsRxP(UTL_GetPinMLFromPgid((zonePins).GetPgid()));
		Core::Resource rsrcZonePinsRxP(zonePins.GetFilteredTesterBusResource());

		int const pinCount = zonePins.GetNumPins();

		count.Resize(pinCount, 0);

		int pinIdx = 0;


		for (utl_IPinMLIter pinIter(zonePins.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

			Core::Resource pinRsrc = pinIter->GetTesterBusResourceItem();
			double eyeMeasAvg = 0;
			for( int phsIdx = 0; phsIdx < phsNum; ++phsIdx){
				eyeMeasAvg += vodBertCount[SITE_1][pinIdx][phsNum*stepValue+phsIdx];
			}
			eyeMeasAvg = eyeMeasAvg / phsNum;
			if(eyeMeasAvg > bertBitCount){
				++count[pinIdx];
			}

		}


# if (FILT_OUT_SEARCH_DATA)
		// In order to speed up searching speed, this aproach may reduce the linear search range
		pinIdx = 0;
                // llim and ulim should never be a negative number
		unsigned int const llim(SEARCH_SAMPLE_COUNT * SEARCH_FILT_RATE);
		unsigned int const ulim(SEARCH_SAMPLE_COUNT * (1 - SEARCH_FILT_RATE));

		for (utl_IPinMLIter pIter=zonePins.Begin(); !pIter.End(); ++pIter, ++pinIdx) {
			if (count[pinIdx] <= llim) {
				count[pinIdx] = 0;
			} else if (count[pinIdx] >= ulim) {
				count[pinIdx] = SEARCH_SAMPLE_COUNT;
			}
		}
# endif // FILT_OUT_SEARCH_DATA

		return;
	}

#if 0
	void connectVcom( utl_IPinML const & iPins, bool state) {
		using namespace LTXC::PHX_HSI2x::SEG1::HS2;

		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

		const Core::Resource groupRsrc(hwc.getResource());
		Core::Register &reg(hwc.getRegister());

		// do a polling before connect in case the runtime is in the middle of the sequence
		hwc.usDelay().wait();

		int vcomState(0);
		int drvState(0);
		double delayTime(0.0);

		//Check which relay should change
		if (state == true){
			vcomState = (0x1 << DUT_CONNECT_VCOM_MODE_OFFSET) | DUT_CONNECT_VCOM_MODE_WE;
			drvState = (0x2 << DUT_CONNECT_DRV_CON_OFFSET) | DUT_CONNECT_DRV_CON_WE;
			delayTime = MEM_SWITCH_CLOSE_DELAY;
		} else if (state == false) {
			vcomState = (0x0 << DUT_CONNECT_VCOM_MODE_OFFSET) | DUT_CONNECT_VCOM_MODE_WE;
			drvState = (0x0 << DUT_CONNECT_DRV_CON_OFFSET) | DUT_CONNECT_DRV_CON_WE;
			delayTime = MEM_SWITCH_OPEN_DELAY;
		}

		for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){

			// Push resource into the hardware context for access.Node
			Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
			reg.setResource(hwc.getResource());
			reg.write(DUT_CONNECT, vcomState | drvState);

		} //for (SegmentRsrcIter

		int  delayTimeInUSec(delayTime * 1000000);
		hwc.usDelay().wait(reg.getTag(delayTimeInUSec).get()); 
	}
#endif

	void writeVcomPreCaltoHw(const utl_IPinML& iPins, bool writeStandardCMCal = false) {

		const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
		for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
			Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
			int slotNum(slotItr.getSlotId());
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
			Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));

			hwc.forceResource(calData.factoryCal.cm.getManagedRsrcs());
			if (!writeStandardCMCal)
				calData.writePreCalDatatoHw(hwc, calData.factoryCal.preCalcmcphy.getElement(), LTXC::Helios::SERDES_CM);
			else
				calData.factoryCal.cm.writeDataToHw(hwc);
		}
	}

	void setBertSyncErrThreshold(const utl_IPinML& iPins, unsigned int value)
	{
		Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

		Core::Resource allHsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
		allHsi2xRsrc &= rsrc;
		if (allHsi2xRsrc.any()) {
			HELIOS_DRIVER *hsi2xDvr(HeliosDriverMrg::getInstance()->getHeliosDriver(allHsi2xRsrc));
			hsi2xDvr->SetBertSyncErrThreshold(value);
		}
	}

}//end of namespace

bool SD_SwingTest::runtest(const utl_IPinML& iPins, int dcvMode)
{
	bool status(true);
	FloatM voidValue(UTL_VOID);
	bool isCphyTask(false);
	bool isPreCal(false);
	int verbose(0);
	int numTestPoints(2);
	int avgCount(16);
	bool doAltWay(false);
	double vcomValue(0.0);
	double emphasisPre(0.0);
	double emphasisPost1(0.0);
	double emphasisPost2(0.0);
	double tpSwingHigh(LTXC::Helios::UTL_HELIOS_VSWING_MAX);
	double tpSwingLow(LTXC::Helios::UTL_HELIOS_VSWING_MIN);
	double percentLimRange(0.50);
	double offsetLimRange(0.025);
	bool isSim = LTXC::Core::TesterBusIf().isSimMode();

	//loadboard tx-to-rx channel mapping
	int map00_count = 24;
	int map01_count = 4;
	int map02_count = 4;
	int tx_map[]  = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32};
	int tx0_map0[]  = {1,  2,  3,  6, 7, 8, 9, 10, 11, 12, 14, 15, 17, 18, 20, 21, 23, 24, 25, 26, 27, 28, 29, 31};
	int rx0_map0[]  = {1,  2,  3,  6, 7, 8, 9, 10, 11, 12, 14, 15, 17, 18, 20, 21, 23, 24, 25, 26, 27, 28, 29, 31};
	int tx0_map1[]  = {4, 13, 19, 30};
	int tx0_map2[]  = {5, 16, 22, 32};
	int rx0_map1[]  = {6, 11, 23, 27};

	PinGroupFilter filtGrpTxP(iPins, 128, 0.25, 0);//n=0:for all Tx_P(32totalTx); 1:for all Rx_P (24totalRx); 2:for all Tx_N; 3:for all Rx_N
	utl_IPinML iPinsTxP = filtGrpTxP.PinMLGroup();
	std::map <int, std::vector<PinInfoStatusData>> pinInfoStatusData1D;// holds all pin data
	pinInfoStatusData1D[0].assign(iPins.GetNumPins(), PinInfoStatusData());//CM off data
	pinInfoStatusData1D[1].assign(iPins.GetNumPins(), PinInfoStatusData());//CM On data

	std::stringstream txpSwingDlogMsg;
	std::stringstream txnSwingDlogMsg;
	std::stringstream txTpSwingDlogMsg;

	// generic parameters
	DiagSupportLib::GetTaskParameter("IsCphyTask", isCphyTask, false);
	DiagSupportLib::GetTaskParameter("IsPreCal", isPreCal, false);
	DiagSupportLib::GetCharParameter("Verbose", verbose);
	DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
	DiagSupportLib::GetCharParameter("TPSwingLow",  tpSwingLow);
	DiagSupportLib::GetCharParameter("TPSwingHigh",  tpSwingHigh);
	DiagSupportLib::GetCharParameter("TPSwingPercentLimit",  percentLimRange);
	DiagSupportLib::GetCharParameter("TPSwingOffsetLimit",  offsetLimRange);
	DiagSupportLib::GetCharParameter("AvgCount", avgCount);
	DiagSupportLib::GetCharParameter("DoAltWay", doAltWay);
	DiagSupportLib::GetCharParameter("VcomValue", vcomValue);
	DiagSupportLib::GetCharParameter("EmphasisPre", emphasisPre);
	DiagSupportLib::GetCharParameter("EmphasisPost1", emphasisPost1);
	DiagSupportLib::GetCharParameter("EmphasisPost2", emphasisPost2);

	txpSwingDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Measured P side half-swing voltage";
	txnSwingDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Measured N side half-swing voltage";

	double const nominalVcm = .675;//hardware mid
	double const lowSwingVoltage = 0.0;//hardware min
	double const midSwingVoltage = nominalVcm;//hardware mid
	double const highSwingVoltage = 1.3;//hardware max
	int relayStateStart = (doAltWay) ? 0 : 3;
	int relayStateEnd = (doAltWay) ? 2 : 3;
	std::string fbName("");
	if (!isSim)
		fbName = (doAltWay) ? fbStandard : fbTermination;

	std::vector<double> testPoints;

	double stepTp = (tpSwingHigh - tpSwingLow)/ (numTestPoints - 1);

	for (int idx = 0; idx < numTestPoints; ++idx) {
		double tp(tpSwingLow + idx * stepTp);
		testPoints.push_back(tp);
	}

	if (verbose & SIM_TRACE)
		Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

	SD1DcvUtil::safeDisconnect(iPins);

	int baseIdx(0);
	PinGroupFilter filtGrpBy1(iPins, 1 );
	CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
	for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
		const utl_IPinML ThisCagePinML = ((*cageItr).second); // this contains all the selected pins for this cage
		// get per slot PinML 
		PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

		SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

		// Iterate over slots
		for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
			utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 
			const SV3DResourceConverter lanes(iPinsPerSlot.GetFilteredTesterBusResource());


			if (!SD1DcvUtil::FingerBoardCheck(iPinsPerSlot, fbName) && !isSim)
			{
				continue;
			}


			for (int relay_state = relayStateStart; relay_state <= relayStateEnd; relay_state++)
			{
				PinML pinMLTxP;
				PinML pinMLTxN;
				PinML pinMLRxP;
				PinML pinMLRxN;

				int mapPmuCount;

				switch (relay_state)
				{
					case 0:
						mapPmuCount = map00_count;
						SD1DcvUtil::buildChannelGroups(iPinsPerSlot, -1, pinMLTxP, pinMLTxN, pinMLRxP, pinMLRxN, tx0_map0, rx0_map0, mapPmuCount);
						if (!isSim) SD1DcvUtil::SetupSwitchKF(iPinsPerSlot, 1);
						break;
					case 1:
						mapPmuCount = map01_count;
						SD1DcvUtil::buildChannelGroups(iPinsPerSlot, -1, pinMLTxP, pinMLTxN, pinMLRxP, pinMLRxN, tx0_map1, rx0_map1, mapPmuCount);
						if (!isSim) SD1DcvUtil::SetupSwitchKF(iPinsPerSlot, 2);
						break;
					case 2:
						mapPmuCount = map02_count;
						SD1DcvUtil::buildChannelGroups(iPinsPerSlot, -1, pinMLTxP, pinMLTxN, pinMLRxP, pinMLRxN, tx0_map2, rx0_map1, mapPmuCount);
						if (!isSim) SD1DcvUtil::SetupSwitchKF(iPinsPerSlot, 3);
						break;
					case 3:
					default:
						mapPmuCount = 32;
						SD1DcvUtil::buildChannelGroups(iPinsPerSlot, -1, pinMLTxP, pinMLTxN, pinMLRxP, pinMLRxN, tx_map, tx_map, mapPmuCount);
						break;
				}

				if (mapPmuCount == 0) 
				{
					continue;
				}

				PinML pinMLTx(pinMLTxP + pinMLTxN);
				PinML pinMLRx(pinMLRxP + pinMLRxN);
				PinML pinMLAll(pinMLTx+pinMLRx);

				if ((pinMLTx.GetNumPins() == 0) && (pinMLRx.GetNumPins() == 0))
				{
					continue;
				}


				utl_IPinML pinAllTx = UTL_GetInternalPinML(pinMLTx);
				utl_IPinML iPinsPerSlotTxP = UTL_GetInternalPinML(pinMLTxP);
				utl_IPinML iPinsPerSlotTxN = UTL_GetInternalPinML(pinMLTxN);

				Core::Resource rsrcTxP(iPinsPerSlotTxP.GetFilteredTesterBusResource());

				//non-cphy cm cal for precal; cm cphy precal for cal; cm cphy cal for vrf
				if (isPreCal)
					SERDES.SetInstrumentMode(pinMLTx, "HSI2:EXT_PIN:DIFF"); //use common mode cphy cal values
				if (dcvMode == CALIBRATE && !isPreCal)
					writeVcomPreCaltoHw(iPinsPerSlot);
				if (dcvMode == VERIFY)
					SERDES.SetInstrumentMode(pinMLTx, "HSI2:EXT_PIN:C_PHY"); //use common mode cphy cal values

				//Connect PMU in VM mode
				VI.Initialize(pinMLTx);
				VI.Connect(pinMLTx, VI_TO_DUT, VI_MODE_VM);
				VI.SetMeasureSamples (pinMLTx, avgCount);

				if (dcvMode == CHECKER || dcvMode == CALIBRATE)
					writeSwingCaltoHwTempRegs(pinAllTx, true, false);

				SERDES.SetEmphasis(pinMLTx, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   emphasisPre);
				SERDES.SetEmphasis(pinMLTx, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), emphasisPost1);
				SERDES.SetEmphasis(pinMLTx, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), emphasisPost2);

				hwc.usDelay().wait(reg.getTag(60000).get()); // wait 60ms, emphasis settings takes time to settle

				for (int cmModeIdx = 0; cmModeIdx < 2; ++cmModeIdx) {//cmModeIdx == 0 is CM off and cmModeIdx == 1 is CM on

					//Connect DC and PMU, CM paths
					if (cmModeIdx == 0){
						SERDES.Connect(pinMLAll, SERDES_DCL_TO_DUT);
						setSV3DCalModeState(lanes, SV3D_SWING, ((dcvMode == VERIFY) ? 0 : 1));
						SERDES.SetVcom(pinMLAll, nominalVcm);
					} else{
						SERDES.SetCommonMode(pinMLAll, SERDES_COM_MODE_ON);
						SERDES.Connect(pinMLAll, SERDES_DCL_TO_DUT);
						setSV3DCalModeState(lanes, SV3D_SWING, ((dcvMode == VERIFY) ? 2 : 3));
						SERDES.SetVcom(pinMLAll, vcomValue);
					}

					for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {

						std::map<int, FloatM1D> txSwingM1DMap;
						std::stringstream txTpFullSwingDlogMsg;
						txTpFullSwingDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Measured differential swing voltage ";
						double tp = testPoints[tpIdx];

						for (int dirIdx = 0; dirIdx < 2; ++dirIdx) {//dirIdx == 0 is positive dirIdx == 1 is negative

							double const txpHiLimit(highSwingVoltage);
							double const txpLoLimit(lowSwingVoltage);
							double const txnHiLimit(highSwingVoltage);
							double const txnLoLimit(lowSwingVoltage);

							const int tpDlogId = 1000000*cmModeIdx+tpIdx*1000+dirIdx;
							double txpExpect(midSwingVoltage);
							double txnExpect(midSwingVoltage);
							double txExpect((dirIdx == 0) ? tp/2 : -tp/2);
							txpExpect += txExpect;
							txnExpect += -txExpect;

							std::stringstream txSwingDlogMsg;
							txSwingDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Measured " << ((dirIdx == 0) ? "positive " : "negative ") << "half-swing voltage " << ((cmModeIdx == 0) ? "CM off" : "CM on ");
							double testPointsHiLimit = ((dirIdx == 0) ? txExpect*(1+percentLimRange)*1.0 : txExpect*(1-percentLimRange)*1.0);
							double testPointsLoLimit = ((dirIdx == 0) ? txExpect*(1-percentLimRange)*1.0 : txExpect*(1+percentLimRange)*1.0);

							if (cmModeIdx == 1){
								testPointsHiLimit = testPointsHiLimit/LTXC::Helios::SWING_CM_DEFAULT_GAIN;
								testPointsLoLimit = testPointsLoLimit/LTXC::Helios::SWING_CM_DEFAULT_GAIN;
								txExpect = txExpect/LTXC::Helios::SWING_CM_DEFAULT_GAIN;
							}

							testPointsHiLimit += offsetLimRange*5;
							testPointsLoLimit -= offsetLimRange*5; 

							SERDES.SetDriveMode(pinMLTx, (dirIdx == 0) ? SERDES_DRV_MODE_HIGH : SERDES_DRV_MODE_LOW);

							//Set swing test point value
							SERDES.SetVswing(pinMLTx, (cmModeIdx == 1) ? tp/LTXC::Helios::SWING_CM_DEFAULT_GAIN : tp);
							SERDES.SetVswing(pinMLTx, (cmModeIdx == 1) ? tp/LTXC::Helios::SWING_CM_DEFAULT_GAIN : tp);
							hwc.usDelay().wait(reg.getTag(5000).get());

							VI.SetMeasureVRange (pinMLTx, 1.5);

							VI.ClearMeasurements(pinMLTxP);//Clear measurement buffer/fifo 
							VI.StartMeasure(pinMLTxP, VI_MEASURE_V, VI_MEASURE_AVERAGE);
							FloatM1D txpSwingM1D( pinMLTxP.GetNumPins(), tp);
							VI.ReadMeasureAverage (pinMLTxP, txpSwingM1D, voidValue);

							if (verbose & SUPPORT_INFO){
								status &= SD1DcvUtil::datalogMeasurements(iPinsPerSlotTxP, (tpDlogId+100), txpSwingM1D, txpExpect, txpLoLimit, txpHiLimit, DCV::DLOG_UNIT_VOLT, txpSwingDlogMsg, isSim);
							}

							VI.ClearMeasurements(pinMLTxN);//Clear measurement buffer/fifo 
							VI.StartMeasure(pinMLTxN, VI_MEASURE_V, VI_MEASURE_AVERAGE);
							FloatM1D txnSwingM1D( pinMLTxN.GetNumPins(), -tp);
							VI.ReadMeasureAverage (pinMLTxN, txnSwingM1D, voidValue);

							if (verbose & SUPPORT_INFO){
								status &= SD1DcvUtil::datalogMeasurements(iPinsPerSlotTxN, (tpDlogId+200), txnSwingM1D, txnExpect, txnLoLimit, txnHiLimit, DCV::DLOG_UNIT_VOLT, txnSwingDlogMsg, isSim);
							}

							//Calculate total swing
							FloatM1D txSwingM1D = (txpSwingM1D - txnSwingM1D)/1;

							if (verbose & SUPPORT_INFO){
								status &= SD1DcvUtil::datalogMeasurements(iPinsPerSlotTxP, tpDlogId, txSwingM1D, txExpect, testPointsLoLimit, testPointsHiLimit, DCV::DLOG_UNIT_VOLT, txSwingDlogMsg, isSim);
							}

							txSwingM1DMap[dirIdx] = txSwingM1D;
						}

						FloatM1D txTpFullSwingM1D = (txSwingM1DMap[0] - txSwingM1DMap[1]);
						double txTpFullSwingHiLimit = tp*(1+percentLimRange);
						double txTpFullSwingLoLimit = tp*(1-percentLimRange);
						double txTpFullSwingExpect= tp;
						const int txTpFullSwingDlogId = 2000000+1000000*cmModeIdx+tpIdx*1000;
						char tpStr[80];

						if (cmModeIdx == 1){
							txTpFullSwingHiLimit = txTpFullSwingHiLimit/LTXC::Helios::SWING_CM_DEFAULT_GAIN;
							txTpFullSwingLoLimit = txTpFullSwingLoLimit/LTXC::Helios::SWING_CM_DEFAULT_GAIN;
							txTpFullSwingExpect = txTpFullSwingExpect/LTXC::Helios::SWING_CM_DEFAULT_GAIN;

							sprintf(tpStr, "@ %.6f V ", txTpFullSwingExpect);
							txTpFullSwingDlogMsg << tpStr << " CM on ";
						} else{
							sprintf(tpStr, "@ %.6f V ", txTpFullSwingExpect);
							txTpFullSwingDlogMsg << tpStr << " CM off ";
						}

						txTpFullSwingHiLimit += offsetLimRange;
						txTpFullSwingLoLimit -= offsetLimRange;

						int pinIdx(0);
						for (Core::SegmentRsrcIter segItr(rsrcTxP); !segItr.atEnd(); ++segItr){
							for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr, ++pinIdx) {

								bool logStatus = true;
								int chan = (*rItr).getInstrRelativeId();
								int slot = rItr.getSlotId();
								double meas = txTpFullSwingM1D[SITE_1][pinIdx];  
								if(isSim)
									meas = ((cmModeIdx == 0) ? tp : tp/LTXC::Helios::SWING_CM_DEFAULT_GAIN);//if verify the value should be expected value

								logStatus = GenericDlog::DLog(
										/* testID   */ txTpFullSwingDlogId,
										/* slot     */ slot,
										/* chan     */ chan+1,
										/* value    */ meas,
										/* expected */ txTpFullSwingExpect,
										/* loLim    */ txTpFullSwingLoLimit,
										/* hiLim    */ txTpFullSwingHiLimit,
										/* scaling  */ DCV::DLOG_SCALE_AUTO,
										/* units    */ DCV::DLOG_UNIT_VOLT,
										/* comment  */ txTpFullSwingDlogMsg.str().c_str());

								status &= logStatus;

								if (dcvMode == CALIBRATE) {
									int const dataIdx(baseIdx + pinIdx);
									pinInfoStatusData1D[cmModeIdx][dataIdx].slot = slot;
									pinInfoStatusData1D[cmModeIdx][dataIdx].chNum = chan;
									pinInfoStatusData1D[cmModeIdx][dataIdx].expect1D.push_back(txTpFullSwingExpect);
									pinInfoStatusData1D[cmModeIdx][dataIdx].meas1D.push_back(meas);
									pinInfoStatusData1D[cmModeIdx][dataIdx].isPass &= logStatus;
								}

							} // for rItr
						} //for segItr
					}

					baseIdx += pinMLTxP.GetNumPins();

					//Set to known default state
					SERDES.SetVswing(pinMLTx, LTXC::Helios::UTL_HELIOS_VSWING_MIN);
					SERDES.SetVcom(pinMLAll, nominalVcm);

					if (cmModeIdx == 1){
						SERDES.SetCommonMode(pinMLAll, SERDES_COM_MODE_OFF);
					}

					SERDES.Disconnect(pinMLAll, SERDES_DCL_TO_DUT);
					setSV3DCalModeState(lanes, SV3D_SWING, ((dcvMode == VERIFY) ? 0 : 1)); //use non flash cal gain/offset registers ofr check/cal

				}

				SERDES.SetEmphasis(pinMLTx, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   0.0);
				SERDES.SetEmphasis(pinMLTx, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0.0);
				SERDES.SetEmphasis(pinMLTx, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0.0);

				VI.Disconnect(pinMLTx);
			} //for relay_state
		} //for slotItr 
	} //for cageItr

	//12. Calculate gain and offset 
	if (dcvMode == CALIBRATE) {
		std::set<int> calDataSlots;
		for (int cmModeIdx = 0; cmModeIdx < 2; ++cmModeIdx) {//cmModeIdx == 0 is CM off and cmModeIdx == 1 is CM on
			//iterate through each pin stored in vector 
			for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D[cmModeIdx].begin(); it != pinInfoStatusData1D[cmModeIdx].end(); ++it) {
				if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 
					int const slot((*it).slot);
					int const chan((*it).chNum);
					double swingRelOffsetCal(0.0);
					double swingRelGainCal(1.0);
					std::vector<double> coeffs1D;
					coeffs1D.push_back(0.0);//offset
					coeffs1D.push_back(1.0);//gain
					coeffs1D.push_back(0.0);//c2 unused
					coeffs1D.push_back(0.0);//c3 unused
					Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
					Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));

					// compute gain and offset using the linear regression
					if( !ComputeLinearRegression((*it).meas1D, (*it).expect1D, swingRelGainCal, swingRelOffsetCal) )
						return false;

					if (cmModeIdx == 1){
						coeffs1D[0] = LTXC::Helios::SWING_CM_DEFAULT_GAIN * swingRelOffsetCal;
						coeffs1D[1] = LTXC::Helios::SWING_CM_DEFAULT_GAIN * swingRelGainCal;
					} else{
						coeffs1D[0] = swingRelOffsetCal;
						coeffs1D[1] = swingRelGainCal;
					}

					if (verbose & SUPPORT_INFO){
						std::cout << " slot=" << slot
							<< " chan=" << chan
							<< " ,mode=" << cmModeIdx
							<< " ,relative offset=" << swingRelOffsetCal
							<< " ,relative gain=" << swingRelGainCal
							<< std::endl;
					}

					Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
					if (isPreCal && cmModeIdx == 1)
						calData.factoryCal.preCal.accessElement()[chan].setDArray(coeffs);
					else
						calData.factoryCal.swing.accessElement()[cmModeIdx][chan].setDArray(coeffs);
				}
			}
		}

		//Dont write to hardware for swing precal
		if (!isPreCal)
		writeSwingCaltoHw(iPins, DIAG_CAL);

	}

	if (verbose & SIM_TRACE)
		Core::TesterBusIf().disableLog();

	return status;
}

LTXC::DCVAPI::DiagStatus SD_SwingTest::Execute(const utl_IPinML& iPins)
{
	bool runCalMode(false);
	int calMode(0);
	DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
	DiagSupportLib::GetCharParameter("RunCalMode", runCalMode);
	DiagSupportLib::GetCharParameter("CalMode", calMode);
	DcvMode dcvMode((DcvMode)dcvModeInt);

	switch (dcvMode) {
		case CHECKER:
			DCV::GenericDlog::useRegistry(SD1_ck_Registry);
			break;
		case CALIBRATE:
			DCV::GenericDlog::useRegistry(SD1_cal_Registry);///Must chage to cal version of registry
			break;
		case VERIFY:
			DCV::GenericDlog::useRegistry(SD1_vrf_Registry);
			break;
	}

	if(dcvMode == CALIBRATE && runCalMode){
		GenericDlog::DLogTestMessage(2, "\nRunning Cal Mode operation... \n");

		writeSwingCaltoHw(iPins, calMode);

		return DCVAPI::DIAGSTATUS_PASS;
	}

	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	runtest(iPins, dcvMode);   // pass the full pin list

	// Return status does not really matter:  the DCV datalogger controls the
	// status displayed in the diag summary, and stored in the PDB.
	return DCVAPI::DIAGSTATUS_PASS;
}

void SD_SwingTest::TaskCleanup(const utl_IPinML& iPins)
{
	DcvMode dcvMode((DcvMode)dcvModeInt);

	SD1DcvUtil::safeDisconnect(iPins);
	SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
	setSV3DCalModeState(lanes, SV3D_SWING, 0);

	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (dcvMode == CALIBRATE)
        writeVcomPreCaltoHw(iPins, true); //set cm cal registers to non-cphy cal values

    if (dcvMode == VERIFY)
        SERDES.SetInstrumentMode(pins, "HSI2:EXT_PIN:DIFF"); //use non cphy common mode cal values
}

bool SD_CommonModeTest::runtest(const utl_IPinML& iPins, int dcvMode)
{
	bool status(true);
	FloatM voidValue(UTL_VOID);
	bool isCphyTask(false);
	bool isPreCal(false);
	int verbose(0);
	int numTestPoints(2);
	double tpCMHigh(1.2);
	double tpCMLow(0.0);
	double tpCMLimitRange(0.5);
	double tpVcmLimitRange(0.5);
	double tpVcmLimitOuterRange(0.02);
	int avgCount(1);
	bool doAltWay(false);
	double swingValue(0.02);
	double emphasisPre(0.0);
	double emphasisPost1(0.0);
	double emphasisPost2(0.0);

	int thcSlotNum(0);
	bool isSim = LTXC::Core::TesterBusIf().isSimMode();
	std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
	PinGroupFilter filtGrpTxP(iPins, 128, 0.25, 0);//n=0:for all Tx_P(32totalTx); 1:for all Rx_P (24totalRx); 2:for all Tx_N; 3:for all Rx_N
	utl_IPinML iPinsTxP = filtGrpTxP.PinMLGroup();
	pinInfoStatusData1D.assign(iPinsTxP.GetNumPins(), PinInfoStatusData());

	// generic parameters
	DiagSupportLib::GetTaskParameter("IsCphyTask", isCphyTask, false);
	DiagSupportLib::GetTaskParameter("IsPreCal", isPreCal, false);
	DiagSupportLib::GetCharParameter("Verbose", verbose);
	DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
	DiagSupportLib::GetCharParameter("TpCMLimitRange",  tpCMLimitRange);
	DiagSupportLib::GetCharParameter("TpVcmLimitRange",  tpVcmLimitRange);
	DiagSupportLib::GetCharParameter("AvgCount", avgCount);
	DiagSupportLib::GetCharParameter("DoAltWay", doAltWay);

	if (dcvMode == CHECKER || doAltWay) {
		DiagSupportLib::GetCharParameter("TpCMLow",  tpCMLow);
		DiagSupportLib::GetCharParameter("TpCMHigh",  tpCMHigh);
	} else {

		PreEmphasisFileData paramData;
		if (SD1DcvUtil::getFilePreEmphasisParameters(paramData) < 0)
			return DCVAPI::DIAGSTATUS_FAIL;

		swingValue = paramData.swingValue;
		emphasisPre = paramData.emphasisPre;
		emphasisPost1 = paramData.emphasisPost1;
		emphasisPost2 = paramData.emphasisPost2;

		tpCMHigh = (dcvMode == VERIFY) ? paramData.vcomVrfMax : paramData.vcomCalMax;
		tpCMLow = (dcvMode == VERIFY) ? paramData.vcomVrfMin : paramData.vcomCalMin;
	}

	if (dcvMode == VERIFY) {
		DiagSupportLib::GetCharParameter("TpVcmLimitOuterRange",  tpVcmLimitOuterRange);
	}

	int tpVcomTestIdRevOffset(0);

	double const nominalVcm = .675;//hardware mid
	std::string fbName = (doAltWay || isSim) ? "" : fbTermination;

	std::vector<double> testPoints;
	std::vector<double> testPointsVdac;

	if(numTestPoints < 2)
		numTestPoints = 2;

	double stepTp = (tpCMHigh - tpCMLow)/ (numTestPoints - 1);///std::cout << "stepTp " << stepTp << std::endl;

	for (int idx = 0; idx < numTestPoints; ++idx) {
		double tp(tpCMLow + idx * stepTp);
		testPoints.push_back(tp);
	}

	if (dcvMode == CHECKER) {
		for (int idx = 0; idx < numTestPoints; ++idx) {
			double tp(LTXC::Helios::CM_DEFAULT_GAIN*testPoints[idx]+LTXC::Helios::CM_DEFAULT_OFFSET);
			testPointsVdac.push_back(tp);
		}
		testPoints.push_back(nominalVcm);
		testPointsVdac.push_back(nominalVcm);
		numTestPoints += 1;
	}

	if (verbose & SIM_TRACE)
		Core::TesterBusIf().enableLog();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

	int baseIdx(0);
	PinGroupFilter filtGrpBy1(iPins, 1 );
	CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
	for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
		int const cageNum((*cageItr).first);
		const utl_IPinML ThisCagePinML = ((*cageItr).second); // this contains all the selected pins for this cage
		// get per slot PinML 
		PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

		SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

		if (dcvMode == CHECKER) {
			thcSlotNum = FIRST_THCTL_SLOT;
			if (cageNum==1)
				thcSlotNum = SECOND_THCTL_SLOT;
			g_pmu->init(thcSlotNum);
		}

		// Iterate over slots
		for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
			utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 
			///PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
			int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());
			///int const firstChan((*iPinsPerSlot.Begin()).GetBoardChannel());

			if (!SD1DcvUtil::FingerBoardCheck(iPinsPerSlot, fbName) && !isSim)
				continue;

			if (dcvMode == CHECKER) {
				g_pmu->gate_off(slot, 1);
				g_pmu->close_relay_cal_bus(slot, 1);
				g_pmu->gate_on(slot, 1);
				g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
			}

			//Lone pairs deselected by user could cause false failures and must be removed
			//because tx pairs are require to do common mode calculations
			PinML pinMLTx;
			filterPairlessPins(iPinsPerSlot, pinMLTx, TXP_TXN);
			utl_IPinML pinAllTx = UTL_GetInternalPinML(pinMLTx);

			//Get Tx pins
			PinGroupFilter filtGrpTxP(pinAllTx, 128, 0.25, 0);//n=0:for all Tx_P(32totalTx); 1:for all Rx_P (24totalRx); 2:for all Tx_N; 3:for all Rx_N
			utl_IPinML iPinsPerSlotTxP = filtGrpTxP.PinMLGroup();
			PinML pinMLTxP(UTL_GetPinMLFromPgid((iPinsPerSlotTxP).GetPgid()));
			Core::Resource rsrcTxP(iPinsPerSlotTxP.GetFilteredTesterBusResource());

			PinGroupFilter filtGrpTxN(pinAllTx, 128, 0.25, 2);//n=0:for all Tx_P(32totalTx); 1:for all Rx_P (24totalRx); 2:for all Tx_N; 3:for all Rx_N
			utl_IPinML iPinsPerSlotTxN = filtGrpTxN.PinMLGroup();
			PinML pinMLTxN(UTL_GetPinMLFromPgid((iPinsPerSlotTxN).GetPgid()));
			Core::Resource rsrcTxN(iPinsPerSlotTxN.GetFilteredTesterBusResource());

			//1.    Serdes Drive set to all ones high, Swing set to 20mV, Vcom to .7V, PMU disconnected
			SD1DcvUtil::safeDisconnect(iPins);

			if (dcvMode == CHECKER) {
				// Close Mux and Monitor2HF and calbus relay
				SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlotTxP, MONITOR_TO_HF | CAL_DAC_MUX, OTHER_TYPE, CONNECT);
				SD1DcvUtil::connectCalBusToBackplane(iPinsPerSlotTxP, HF | LF, CONNECT);
			}

			if (dcvMode == VERIFY && !doAltWay)
				SERDES.SetInstrumentMode(pinMLTx, "HSI2:EXT_PIN:C_PHY"); //use common mode cphy cal values

			if (dcvMode == VERIFY && doAltWay)
				SERDES.SetInstrumentMode(pinMLTx, "HSI2:EXT_PIN:DIFF"); //use common mode non-cphy cal values

			if (dcvMode == CALIBRATE && !isPreCal && !doAltWay) // load cphy precal for cphy cm cal 
				writeVcomPreCaltoHw(iPinsPerSlot);

			//3.    Tx PMUs to MV
			VI.Initialize(pinMLTx);
			VI.Connect(pinMLTx, VI_TO_DUT, VI_MODE_VM);

			//4.    Connect CM_DRV and CM_DUT MEM relays
			SERDES.SetCommonMode(pinMLTx, SERDES_COM_MODE_ON); // allow vcom switch connection and swing value updates
			SERDES.Connect(pinMLTx, SERDES_DCL_TO_DUT);

            SERDES.SetEmphasis(pinMLTx, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   emphasisPre);
            SERDES.SetEmphasis(pinMLTx, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), emphasisPost1);
            SERDES.SetEmphasis(pinMLTx, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), emphasisPost2);

            if (dcvMode == CHECKER || (dcvMode == CALIBRATE && doAltWay)) { //use default swing cal for non-cphy common mode chk/cal and cphy common mode chk
                writeSwingCaltoHwTempRegs(pinAllTx, true, false);
                SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
                setSV3DCalModeState(lanes, SV3D_SWING, 3);
            }

            if (isPreCal && !doAltWay) { //use pre-cal swing for cphy common mode pre-cal
                writeSwingCaltoHwTempRegs(pinAllTx, false, isPreCal);
                SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
                setSV3DCalModeState(lanes, SV3D_SWING, 3);
            }

            hwc.usDelay().wait(reg.getTag(60000).get()); // wait 60ms, emphasis settings takes time to settle

			for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {

				double tp = testPoints[tpIdx];
				FloatM1D txTpVcomAvgM1D( pinMLTxP.GetNumPins(), 0.0);
				FloatM1D txpTpVcomAvgM1D( pinMLTxP.GetNumPins(), 0.0);
				FloatM1D txnTpVcomAvgM1D( pinMLTxP.GetNumPins(), 0.0);

				for (int dirIdx = 0; dirIdx < 2; ++dirIdx) {

					double polarity = (dirIdx == 0) ? -1.0 : 1.0;
					const int txTpVDlogId(tpIdx*1000+dirIdx+tpVcomTestIdRevOffset);
					double txTpVExpect(tp+swingValue/2*polarity);//minus 10mV for serdes driving logic 0 for TxP
					double txTpVHiLimit(txTpVExpect+tpCMLimitRange);
					double txTpVLoLimit(txTpVExpect-tpCMLimitRange);
					std::stringstream txpTpVDlogMsg;
					txpTpVDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Measured common mode voltage " << "driver at logic " << ((dirIdx == 0) ? "0 " : "1 ") << "P side " << std::endl;

					//5. & 8. Set Serdes polarity to logic 0/1
					SERDES.SetDriveMode(pinMLTx, (dirIdx == 0) ? SERDES_DRV_MODE_LOW : SERDES_DRV_MODE_HIGH);
					SERDES.SetVswing(pinMLTx, swingValue);

					//6. Set CM to voltage level
					SERDES.SetVcom(pinMLTx, tp);
					hwc.usDelay().wait(reg.getTag(5000).get());

					//7. Measure TxP and TxN with PMUs
					VI.SetMeasureVRange (pinMLTx, 1.5);
					VI.SetMeasureSamples (pinMLTx, avgCount);

					VI.ClearMeasurements(pinMLTxP);//Clear measurement buffer/fifo 
					VI.StartMeasure(pinMLTxP, VI_MEASURE_V, VI_MEASURE_AVERAGE);
					FloatM1D txpTpVM1D( pinMLTxP.GetNumPins(), tp);
					VI.ReadMeasureAverage (pinMLTxP, txpTpVM1D, voidValue);
					txTpVcomAvgM1D += txpTpVM1D;
					txpTpVcomAvgM1D += txpTpVM1D;

					if (verbose & SUPPORT_INFO){
						status &= SD1DcvUtil::datalogMeasurements(iPinsPerSlotTxP, (txTpVDlogId+100), txpTpVM1D, txTpVExpect, txTpVLoLimit, txTpVHiLimit, DCV::DLOG_UNIT_VOLT, txpTpVDlogMsg, isSim);
					}

					txTpVExpect = tp-swingValue/2*polarity;//plus 10mV for serdes driving logic 0 for TxN
					txTpVHiLimit = txTpVExpect+tpCMLimitRange;
					txTpVLoLimit = txTpVExpect-tpCMLimitRange;
					std::stringstream txnTpVDlogMsg;
					txnTpVDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Measured common mode voltage " << "driver at logic " << ((dirIdx == 0) ? "0 " : "1 ") << "N side " << std::endl;

					VI.ClearMeasurements(pinMLTxN);//Clear measurement buffer/fifo 
					VI.StartMeasure(pinMLTxN, VI_MEASURE_V, VI_MEASURE_AVERAGE);
					FloatM1D txnTpVM1D( pinMLTxN.GetNumPins(), tp);
					VI.ReadMeasureAverage (pinMLTxN, txnTpVM1D, voidValue);
					txTpVcomAvgM1D += txnTpVM1D;
					txnTpVcomAvgM1D += txnTpVM1D;

					if (verbose & SUPPORT_INFO){
						status &= SD1DcvUtil::datalogMeasurements(iPinsPerSlotTxN, (txTpVDlogId+200), txnTpVM1D, txTpVExpect, txTpVLoLimit, txTpVHiLimit, DCV::DLOG_UNIT_VOLT, txnTpVDlogMsg, isSim);
					}
				}

				//10. Average TxP and TxN logic 0 and 1 together
				txTpVcomAvgM1D = txTpVcomAvgM1D/4;
				txpTpVcomAvgM1D = txpTpVcomAvgM1D/2;
				txnTpVcomAvgM1D = txnTpVcomAvgM1D/2;

				const int txTpVDlogId(tpIdx*1000+tpVcomTestIdRevOffset);
				double txTpVHiLimit(tp+tpCMLimitRange);
				double txTpVLoLimit(tp-tpCMLimitRange);
				std::stringstream txpTpVcmDlogMsg;
				txpTpVcmDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Measured common mode voltage P Side";

				std::stringstream txnTpVcmDlogMsg;
				txnTpVcmDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Measured common mode voltage N Side";

				if (verbose & SUPPORT_INFO)
					status &= SD1DcvUtil::datalogMeasurements(iPinsPerSlotTxP, (txTpVDlogId+400), txpTpVcomAvgM1D, tp, txTpVLoLimit, txTpVHiLimit, DCV::DLOG_UNIT_VOLT, txpTpVcmDlogMsg, isSim);

				if (verbose & SUPPORT_INFO)
					status &= SD1DcvUtil::datalogMeasurements(iPinsPerSlotTxN, (txTpVDlogId+500), txnTpVcomAvgM1D, tp, txTpVLoLimit, txTpVHiLimit, DCV::DLOG_UNIT_VOLT, txnTpVcmDlogMsg, isSim);


				double tpVcmLimit = 0.0;
				if (dcvMode == VERIFY)
					tpVcmLimit = ((tp >= 1.001 || tp <= 0.199) ? tpVcmLimitOuterRange : tpVcmLimitRange); //apply different limits for 0.2V < tp < 1.0V
				else
					tpVcmLimit = tpVcmLimitRange;

				double txTpVcmExpect(tp);
				double txTpVcmHiLimit(txTpVcmExpect+tpVcmLimit);
				double txTpVcmLoLimit(txTpVcmExpect-tpVcmLimit);
				int txTpVcmDlogId(tpIdx*1000+tpVcomTestIdRevOffset);

				char tpStr[80];
				sprintf(tpStr, "@ %.6f V ", tp);
				std::stringstream txTpVcmDlogMsg;
				txTpVcmDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Measured common mode voltage " << tpStr;

				int pinIdx(0);
				for (Core::SegmentRsrcIter segItr(rsrcTxP); !segItr.atEnd(); ++segItr){
					for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr, ++pinIdx) {

						bool logStatus = true;
						int chan = (*rItr).getInstrRelativeId();
						int slot = rItr.getSlotId();
						double meas = txTpVcomAvgM1D[SITE_1][pinIdx];  
						if(isSim)
							meas = tp;

						logStatus = GenericDlog::DLog(
								/* testID   */ txTpVcmDlogId,
								/* slot     */ slot,
								/* chan     */ chan+1,
								/* value    */ meas,
								/* expected */ txTpVcmExpect,
								/* loLim    */ txTpVcmLoLimit,
								/* hiLim    */ txTpVcmHiLimit,
								/* scaling  */ DCV::DLOG_SCALE_AUTO,
								/* units    */ DCV::DLOG_UNIT_VOLT,
								/* comment  */ txTpVcmDlogMsg.str().c_str());

						status &= logStatus;

						if (dcvMode == CALIBRATE) {
							int const dataIdx(baseIdx + pinIdx);
							pinInfoStatusData1D[dataIdx].slot = slot;
							pinInfoStatusData1D[dataIdx].chNum = chan;
							pinInfoStatusData1D[dataIdx].expect1D.push_back(tp);
							pinInfoStatusData1D[dataIdx].meas1D.push_back(meas);
							pinInfoStatusData1D[dataIdx].isPass &= logStatus;
						}

					} // for rItr
				} //for segItr

				if (dcvMode == CHECKER) {
					txTpVcmExpect = testPointsVdac[tpIdx];
					txTpVcmHiLimit = txTpVcmExpect+tpVcmLimit;
					txTpVcmLoLimit = txTpVcmExpect-tpVcmLimit;
					txTpVcmDlogId = txTpVcmDlogId + 300;
					txTpVcmDlogMsg << "on Dac ";

					status &= measVdac(rsrcTxP, txTpVcmDlogId, txTpVcmExpect, txTpVcmLoLimit, txTpVcmHiLimit, txTpVcmDlogMsg, isSim);
				}
			}

			baseIdx += pinMLTxP.GetNumPins();

			if (dcvMode == CHECKER) {
				// Open Mux and Monitor2HF and calbus relay
				SD1DcvUtil::connectCalBusToBackplane(iPinsPerSlotTxP, HF | LF, DISCONNECT);
				SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlotTxP, MONITOR_TO_HF | CAL_DAC_MUX, OTHER_TYPE, DISCONNECT);
			}

			//13. Set CM to nominal voltage level
			SERDES.SetVcom(pinMLTx, nominalVcm);

			SERDES.SetVswing(pinMLTx, LTXC::Helios::UTL_HELIOS_VSWING_MIN);

			SERDES.SetEmphasis(pinMLTx, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   0.0);
			SERDES.SetEmphasis(pinMLTx, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0.0);
			SERDES.SetEmphasis(pinMLTx, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0.0);

			//14.    Disconnect CM_DRV and CM_DUT MEM relays
			SERDES.SetCommonMode(pinMLTx, SERDES_COM_MODE_OFF);
			SERDES.Disconnect(pinMLTx, SERDES_DCL_TO_DUT);
			VI.Disconnect(pinMLTx);

			if (dcvMode == CHECKER) {
				g_pmu->gate_off(slot, 1);
				g_pmu->open_relay_cal_bus(slot, 1);
			}

		} //for slotItr 

		if (dcvMode == CHECKER) {
			g_pmu->init(thcSlotNum);
		}

	} //for cageItr

	//12. Calculate gain and offet 
	if (dcvMode == CALIBRATE) {
		std::set<int> calDataSlots;

		//iterate through each pin stored in vector 
		for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
			if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 
				int const slot((*it).slot);
				int const chan((*it).chNum);
				double cmRelOffsetCal(0.0);
				double cmRelGainCal(1.0);
				double cmLoadCalOffset(0.0);
				double cmLoadCalGain(1.0);
				std::vector<double> coeffs1D;            
				coeffs1D.push_back(0.0);//offset
				coeffs1D.push_back(1.0);//gain
				coeffs1D.push_back(0.0);//c2 unused
				coeffs1D.push_back(0.0);//c3 unused
				Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
				Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));

				// compute gain and offset using the linear regression
				if( !ComputeLinearRegression((*it).meas1D, (*it).expect1D, cmRelGainCal, cmRelOffsetCal) )
					return false;

				if (verbose & SUPPORT_INFO){
					std::cout << " slot=" << slot << " chan=" << chan << " , relative offset=" << cmRelOffsetCal << " , relative gain=" << cmRelGainCal << std::endl;
				}

				if (!isPreCal && !doAltWay) { // cphy cm cal
					cmLoadCalOffset = calData.factoryCal.preCalcmcphy.accessElement()[chan].getD(0);
					cmLoadCalGain = calData.factoryCal.preCalcmcphy.accessElement()[chan].getD(1);
				} else { // non-cphy cm cal and cphy cm precal
					cmLoadCalOffset = LTXC::Helios::CM_DEFAULT_OFFSET;
					cmLoadCalGain = LTXC::Helios::CM_DEFAULT_GAIN;
				}

				coeffs1D[0] = cmLoadCalGain * cmRelOffsetCal + cmLoadCalOffset;
				coeffs1D[1] = cmLoadCalGain * cmRelGainCal;

				Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
				if (!isPreCal) {
				if (doAltWay)
						calData.factoryCal.cm.accessElement()[chan].setDArray(coeffs);
				else
						calData.factoryCal.cmcphy.accessElement()[chan].setDArray(coeffs);
				} else {
					calData.factoryCal.preCalcmcphy.accessElement()[chan].setDArray(coeffs);
				}

				calDataSlots.insert((*it).slot);
			}
		}

		// write new real cal to hardware. Done for all common mode to leave cal registers in a defined state (cm loaded as in the start of the cal run).
		Core::HWContext hwc;
		for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
			Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
			Core::Resource const & rsrc(calData.factoryCal.cm.getManagedRsrcs());
			Core::HWContext::ResourcePusher pusher(hwc, rsrc);
			calData.factoryCal.cm.writeDataToHw(hwc);
		}
	}

	if (verbose & SIM_TRACE)
		Core::TesterBusIf().disableLog();

	return status;
}

bool SD_CommonModeTest::measVdac(const Core::Resource groupRsrc,
		int testID,
		double expected,
		double loLimit,
		double hiLimit,
		const std::stringstream &dlogMsg,
		bool simulation)
{
	using namespace LTXC::PHX_HSI2x::SEG1::HS2;

	double waitTime = 10e-6;
	bool status = true;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, groupRsrc);
	Core::Register &reg(hwc.getRegister());

	//set DACs mux monitor to high-z
	for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){
		for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
			unsigned int selVdac = (0xB << 20) | (0); //(mux monitor sel) | (set high-z)
			// Push resource into the hardware context for access.Node
			Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
			reg.setResource(hwc.getResource());
			reg.write(DBG_CM_DAC_WR, selVdac);
			int  delayTimeInUSec(waitTime * 1000000);
			hwc.usDelay().wait(reg.getTag(delayTimeInUSec).get()); 

		}  // for rItr
	} //for segItr

	//iterate through all dac outputs
	for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){
		for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {

			int chan = (*rItr).getInstrRelativeId();
			int slot = rItr.getSlotId();
			unsigned int selVdac = (0xB << 20) | (0x10+chan%16); //(mux monitor sel) | (enable channel)
			double meas = 0.0;
			// Push resource into the hardware context for access.Node
			Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
			reg.setResource(hwc.getResource());
			reg.write(DBG_CM_DAC_WR, selVdac);
                        // Delay 10 mS before doing the THCTL measure
			hwc.usDelay().wait(reg.getTag(10000).get());

			g_pmu->measure(slot, 1, &meas);
			if(simulation)
				meas = expected;

			status &= GenericDlog::DLog(
					/* testID   */ testID,
					/* slot     */ slot,
					/* chan     */ chan+1,
					/* value    */ meas,
					/* expected */ expected,
					/* loLim    */ loLimit,
					/* hiLim    */ hiLimit,
					/* scaling  */ DCV::DLOG_SCALE_AUTO,
					/* units    */ DCV::DLOG_UNIT_VOLT,
					/* comment  */ dlogMsg.str().c_str());

		}  // for rItr
	} //for segItr

	return status;
}


LTXC::DCVAPI::DiagStatus SD_CommonModeTest::Execute(const utl_IPinML& iPins)
{
	dcvModeInt = 0;
	DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
	DcvMode dcvMode((DcvMode)dcvModeInt);
	switch (dcvMode) {
		case CHECKER:
			DCV::GenericDlog::useRegistry(SD1_ck_Registry);
			break;
		case CALIBRATE:
			DCV::GenericDlog::useRegistry(SD1_cal_Registry);///Must chage to cal version of registry
			break;
		case VERIFY:
			DCV::GenericDlog::useRegistry(SD1_vrf_Registry);
			break;
	}

	Core::HWContext hwc;
	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
		int slotNum(slotItr.getSlotId());
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
		Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));

		switch (dcvMode) {
			case CALIBRATE: {
				Core::Resource const & rsrc(calData.factoryCal.cm.getManagedRsrcs());
				Core::HWContext::ResourcePusher pusher(hwc, rsrc);
				calData.factoryCal.cm.writeDefaultsToHw(hwc, true);
				break;
			}
			default:
				break;
		}
	}  // for SlotItr

	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	runtest(iPins, dcvMode);   // pass the full pin list

	// Return status does not really matter:  the DCV datalogger controls the
	// status displayed in the diag summary, and stored in the PDB.
	return DCVAPI::DIAGSTATUS_PASS;
}

void SD_CommonModeTest::TaskCleanup(const utl_IPinML& iPins){

	DcvMode dcvMode((DcvMode)dcvModeInt);

	SD1DcvUtil::safeDisconnect(iPins);
	SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
	setSV3DCalModeState(lanes, SV3D_SWING, 0); //since swing cal table used is being changed, set to final known state.

	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    if (dcvMode == VERIFY)
        SERDES.SetInstrumentMode(pins, "HSI2:EXT_PIN:DIFF"); //use non cphy common mode cal values
}


bool SD_VodTest::runtest(const utl_IPinML& iPins, int dcvMode)
{
	bool status(true);
	FloatM voidValue(UTL_VOID);
	int verbose(0);
	int numTestPoints(3);
	double tpVodHigh(0.6);
	double tpVodLow(-0.6);
	double percentLimRange(0.50);
	double offsetLimRange(0.025);
	bool isSim = LTXC::Core::TesterBusIf().isSimMode();
	bool showVodSearch = false;
	///double VOD_THRESHOLD_LSB = pow(2.0, -31);
	double vodSearchResolution = .005;
	double vodSearchRange = .200;
	int vodchannel = -1;
	int average = 1;
	const int unusedRxLanes [] = {3,4,12,15,18,21,29,31}; //0-31 channel enumeration

	std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
	pinInfoStatusData1D.assign(iPins.GetNumPins(), PinInfoStatusData());

	std::stringstream vodThresholdDlogMsg;

	// generic parameters
	DiagSupportLib::GetCharParameter("Verbose", verbose);
	DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
	DiagSupportLib::GetCharParameter("VodSearchRange", vodSearchRange);
	DiagSupportLib::GetCharParameter("VodSearchResolution", vodSearchResolution);
	DiagSupportLib::GetCharParameter("ShowVodSearch", showVodSearch);
	DiagSupportLib::GetCharParameter("VodChan", vodchannel);
	DiagSupportLib::GetCharParameter("TpVodLow",  tpVodLow);
	DiagSupportLib::GetCharParameter("TpVodHigh",  tpVodHigh);
	DiagSupportLib::GetCharParameter("TpVodPercentLimit",  percentLimRange);
	DiagSupportLib::GetCharParameter("TpVodOffsetLimit",  offsetLimRange);

	vodThresholdDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Rx Threshold Voltage ";

	double const midpointVod = .650;

	int tpVodTestIdRevOffset(0);

	if (dcvMode != CHECKER)
		tpVodTestIdRevOffset = 100;

	std::vector<double> testPoints;

	double stepTp = (tpVodHigh - tpVodLow)/ (numTestPoints - 1);

	for (int idx = 0; idx < numTestPoints; ++idx) {
		double tp(tpVodLow + idx * stepTp);
		testPoints.push_back(tp);
	}

	if (verbose & SIM_TRACE)
		Core::TesterBusIf().enableLog();

	int baseIdx(0);
	PinGroupFilter filtGrpBy1(iPins, 1 );
	CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
	for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
		const utl_IPinML ThisCagePinML = ((*cageItr).second); // this contains all the selected pins for this cage
		// get per slot PinML 
		PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

		SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

		// Iterate over slots
		for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
			utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 
			//Lone pairs deselected by user could cause false failures and must be removed
			//because VOD requires Rx pairs to do differential measure
			PinML pinMLRx;
			filterPairlessPins(iPinsPerSlot, pinMLRx, RXP_RXN);
			utl_IPinML pinAllRx = UTL_GetInternalPinML(pinMLRx);

			const SV3DResourceConverter lanesRx(pinAllRx.GetFilteredTesterBusResource());

			//Get Tx pins
			PinGroupFilter filtGrpRxP(pinAllRx, 128, 0.25, 1);//n=0:for all Tx_P(32totalTx); 1:for all Rx_P (24totalRx); 2:for all Tx_N; 3:for all Rx_N
			utl_IPinML iPinsPerSlotRxP = filtGrpRxP.PinMLGroup();
			PinML pinMLRxP(UTL_GetPinMLFromPgid((iPinsPerSlotRxP).GetPgid()));
			Core::Resource rsrcRxP(iPinsPerSlotRxP.GetFilteredTesterBusResource());

			PinGroupFilter filtGrpRxN(pinAllRx, 128, 0.25, 3);//n=0:for all Tx_P(32totalTx); 1:for all Rx_P (24totalRx); 2:for all Tx_N; 3:for all Rx_N
			utl_IPinML iPinsPerSlotRxN = filtGrpRxN.PinMLGroup();
			PinML pinMLRxN(UTL_GetPinMLFromPgid((iPinsPerSlotRxN).GetPgid()));
			Core::Resource rsrcRxN(iPinsPerSlotRxN.GetFilteredTesterBusResource());


			//Connect DC path for Rx pins
			SERDES.Initialize(pinMLRx);//set to a known initial state
			SD1DcvUtil::setBaseFreq(pinAllRx, 1000.0); //set data rate above 500.0 to avoid unstable measurements
			SERDES.DeleteAllWaveforms();
			SERDES.DeleteAllSequences();
			SERDES.SetVod(pinMLRx, 0.0);         
			SERDES.SetCompareMode(pinMLRx, SERDES_CMP_MODE_PATTERN);
			SERDES.Connect(pinMLRx, SERDES_DCL_TO_DUT);
			setBertSyncErrThreshold(pinAllRx, 8000);

			VI.Initialize(pinMLRx);
			VI.SetMeasureIRange (pinMLRx, 4000.0e-6);

			//Rx PMUs to Rx pins
			VI.Connect (pinMLRx, VI_TO_DUT, VI_MODE_LOCAL);

			if (dcvMode == CHECKER || dcvMode == CALIBRATE){
				writeVodCaltoHwTempRegs(pinAllRx, true, false);
			} else {
				setSV3DCalModeState(lanesRx, SV3D_VOD, 0);
				//writeVodCaltoHwTempRegs(pinAllRx, false, false);
			}

			if (dcvMode == CALIBRATE){
				average = 1;
			}

			for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) { //dirIdx == 0 is positive dirIdx == 1 is negative
				double tp = testPoints[tpIdx];
				double halfTp = tp/2;
				double tpRxP = midpointVod + halfTp;
				double tpRxN = midpointVod - halfTp;

				if((tpRxP > 1.2) || (tpRxN > 1.2) || (tpRxP < 0.0) || (tpRxN < 0.0)) {
					std::cout << "Test point value exceeds allowed range. Skipping..." << std::endl;
					continue;
				}

				double testPointsExpect = tp;
				double testPointsHiLimit = ((tp >= 0.0) ? tp*(1+percentLimRange): tp*(1-percentLimRange));
				double testPointsLoLimit = ((tp >= 0.0) ? tp*(1-percentLimRange) : tp*(1+percentLimRange));

				testPointsHiLimit += offsetLimRange;
				testPointsLoLimit -= offsetLimRange; 
				int tpDlogId = tpIdx*1000 + tpVodTestIdRevOffset;

				//Program the PMU force V to RXP and RXN to tp relative value
				VI.ForceV (pinMLRxP, tpRxP);
				VI.ForceV (pinMLRxN, tpRxN);

				//prepare reference data for comparison
				int patternType = (tp > 0 ) ? 1 : 0;
				DatasetStruct RxStruct("Compare", "", ((patternType == 1) ? "ALL_ONE" : "ALL_ZERO"), "COUNT 1000 TRACK OFF");//all ones 128 bits long not Clock data recovery

				SERDES.DeleteAllWaveforms();
				SERDES.DeleteAllSequences();
				SERDES.DefineDataset("RX_VodDataSet", pinMLRx, RxStruct);
				SERDES.DefineSequence("RX_VodSequence", pinMLRx, SERDES_DISPARITY_NONE, 32);
				SERDES.AddDataset("RX_VodSequence", "RX_VodDataSet");
				SERDES.EndSequence("RX_VodSequence");


				double scanStartLevelV = tp - vodSearchRange;
				double scanEndLevelV = tp + vodSearchRange;

				if (scanStartLevelV < -.630)
					scanStartLevelV = -.625;
				if (scanEndLevelV > .630)
					scanEndLevelV = .625;

				double scanStartLevelUI = .25;
				double scanEndLevelUI = .75;
				int levelPoint = round((scanEndLevelV - scanStartLevelV) / vodSearchResolution) + 1;
				int phsPoint = 2;

				FloatM1D timeStart(pinMLRxP.GetNumPins(), scanStartLevelUI);
				FloatM1D timeStop(pinMLRxP.GetNumPins(),  scanEndLevelUI);
				UnsignedM1D timePoint(pinMLRxP.GetNumPins(), phsPoint);
				FloatM1D voltStart(pinMLRxP.GetNumPins(), scanStartLevelV);
				FloatM1D voltStop(pinMLRxP.GetNumPins(),  scanEndLevelV);
				UnsignedM1D voltPoint(pinMLRxP.GetNumPins(), levelPoint);

				SERDES.SetupEyeMeasure(pinMLRxP, UTL_VOID, UTL_VOID); // clear the eye measurement before setup
				SERDES.SetupEyeMeasure(pinMLRxP, timeStart, timeStop, timePoint, voltStart, voltStop, voltPoint);


				SERDES.Select("RX_VodSequence");
				SERDES.Prepare();
				SERDES.Stop("RX_VodSequence");

				FloatS1D pinResult(pinMLRxP.GetNumPins(), 0.0);
				bool searchStatus = true;

				for(int idx = 0; idx < average ; idx++){


					SERDES.Start("RX_VodSequence", false); // Start reciever checking (immediate).

					UnsignedM2D errorCount;
					TMResultM rxStat = SERDES.WaitForSequenceResult("RX_VodSequence", TM_PASS); // Start reciever checking (immediate).
					TMResultM result = SERDES.ReadEyeMeasureResult(pinMLRxP, errorCount);

					SerdesStatusM1D values (pinMLRxP.GetNumPins(), UTL_VOID);
					values = SERDES.ReadStatus (pinMLRxP, UTL_VOID);
					SERDES.Stop("RX_VodSequence");


					if (showVodSearch)
					{

						int pin = 0;
						for(Core::RsrcItemIter rItr(rsrcRxP); !rItr.atEnd(); ++rItr, pin++ )   // channel loops
						{

							int     chan_id     = rItr->getInstrRelativeId()%32 + 1;

							if(vodchannel != -1 && chan_id != vodchannel){
								continue;
							}

							//#if 0
							switch (values[SITE_1][pin] )
							{
								case SERDES_STATUS_NO_ERROR:               std::cout <<  "SERDES_STATUS_NO_ERROR" << std::endl; break;
								case SERDES_STATUS_SIGNAL_DETECT:          std::cout <<  "SERDES_STATUS_SIGNAL_DETECT" << std::endl; break;
								case SERDES_STATUS_CLOCK_DATA_RECOVERY:    std::cout <<  "SERDES_STATUS_CLOCK_DATA_RECOVERY" << std::endl; break;
								case SERDES_STATUS_SYNC_KEY_TIMEOUT:       std::cout <<  "SERDES_STATUS_SYNC_KEY_TIMEOUT" << std::endl; break;
								case SERDES_STATUS_MATCH_KEY_TIMEOUT:      std::cout <<  "SERDES_STATUS_MATCH_KEY_TIMEOUT" << std::endl; break;
								case SERDES_STATUS_ACQUISITION_UNDERFLOW:  std::cout <<  "SERDES_STATUS_ACQUISITION_UNDERFLOW" << std::endl; break;
								case SERDES_STATUS_ACQUIRE_COUNT:          std::cout <<  "SERDES_STATUS_ACQUIRE_COUNT" << std::endl; break;
								case SERDES_STATUS_ALARM:                  std::cout <<  "SERDES_STATUS_ALARM" << std::endl; break;
								case SERDES_STATUS_MEMORY_INTERFACE:       std::cout <<  "SERDES_STATUS_MEMORY_INTERFACE" << std::endl; break;
								case SERDES_STATUS_TRACKING:               std::cout <<  "SERDES_STATUS_TRACKING" << std::endl; break;
								case SERDES_STATUS_PERIOD_LOCK:            std::cout <<  "SERDES_STATUS_PERIOD_LOCK" << std::endl; break;
								case SERDES_STATUS_COMPARE_FAILURES:       std::cout <<  "SERDES_STATUS_COMPARE_FAILURES" << std::endl; break;
								case SERDES_STATUS_COMPARE_OVERFLOW:       std::cout <<  "SERDES_STATUS_COMPARE_OVERFLOW" << std::endl; break;
								case SERDES_STATUS_IDLE:                   std::cout <<  "SERDES_STATUS_IDLE" << std::endl; break;
								case SERDES_STATUS_RUNNING:                std::cout <<  "SERDES_STATUS_RUNNING" << std::endl; break;
								case SERDES_STATUS_INFINITE_REPEAT:        std::cout <<  "SERDES_STATUS_INFINITE_REPEAT" << std::endl; break;
								case SERDES_STATUS_USER_KEEP_ALIVE:        std::cout <<  "SERDES_STATUS_USER_KEEP_ALIVE" << std::endl; break;
								case SERDES_STATUS_HOME_KEEP_ALIVE:        std::cout <<  "SERDES_STATUS_HOME_KEEP_ALIVE" << std::endl; break;
								default:                                   std::cout <<  "SERDES_STATUS_UNKOWN" << std::endl; break;
							}
							//#endif

							printf("(RX%d)", chan_id);

							int index = 0;
							printf("\n");
							for (int v = 0; v < levelPoint; v++)
							{
								int voltagelevel = (vodSearchResolution * 1000 * (v) + scanStartLevelV * 1000);
								printf("%5dmV |", voltagelevel); 

								for (int t = 0; t < phsPoint; t++)
								{
									unsigned int const eyeVal(errorCount[SITE_1][pin][index]);

#                       if EYE_MEAS_DBG
									std::cout << "1. begin"
										<< ": PinDataSize=" << errorCount.GetSize(2)
										<< ", pin=" << pin
										<< ", MeasDataSize=" << errorCount.GetSize(1)
										<< ", phsPoint=" << phsPoint
										<< ", levelPoint=" << levelPoint
										<< ", v=" << v
										<< ", t=" << t
										<< ", index=" << index
										<< ", eyeVal=0x" << std::hex << eyeVal << std::dec
										<< std::endl;
#                       endif
									std::cout << eyeVal;
									if      (eyeVal ==  0) printf("*");
									else if (eyeVal <= 20) printf(".");    
									else if (eyeVal <= 80) printf("#");    
									else                   printf(" ");
									index++;
#                       if EYE_MEAS_DBG
									std::cout << "1. end" << std::endl;
#                       endif
								}
								printf("\n");
								if (v == (levelPoint - 1))
								{
									printf("        +");
									for (int t = 0; t < phsPoint; t++)
									{
										if ((t == 0) || (t %10))
											printf("-");
										else
											printf("+");
									}
									printf("\n");
								}
							}
							printf("\n\n\n\n");

						}
					}


					//Set Linear search conditions of the Rx Vod

					int const searchStart(round(scanStartLevelV / (vodSearchResolution)));
					int const searchStop (round(scanEndLevelV / (vodSearchResolution)));
					bool searchStatusinLoop = true;

					VodStep searchStep(
							iPinsPerSlotRxP,
							HOT_ZONE_TESTING,
							SEARCH_SAMPLE_COUNT,
							vodSearchResolution,
							errorCount);

					searchStep.setThereshold(16000);
					searchStep.scanVRange(scanStartLevelV, scanEndLevelV);
					searchStep.setPhsSampleNum(phsPoint);

					IntS1D bottomResult(1, ((patternType == 1) ? searchStart : searchStop));
					IntS1D topResult(1, ((patternType == 1) ? searchStop : searchStart));
					FloatS1D pinResultinLoop(pinMLRxP.GetNumPins(), 0.0);


					//Search vod thershold using linear search
					searchStatusinLoop = DcvLinearSearch(
							searchStep,
							bottomResult,
							topResult,
							VRF_LINEAR_SEARCH_STEP,
							SEARCH_SAMPLE_COUNT,
							pinResultinLoop);

					//The linear search results are always off by one search resolution LSB for negative values
					if (tp <= 0){
						pinResultinLoop += -vodSearchResolution;
					}

					pinResult += pinResultinLoop;
					searchStatus &= searchStatusinLoop;

				}

				pinResult = pinResult / average;

				if (searchStatus == false) {
					const Core::Resource slotrsrc(rsrcRxP);
					for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr) {
						int slot = slotItr.getSlotId();
						char errMessage[128];
						sprintf(errMessage, "Vod threshold searching failed. ");
						GenericDlog::DLogFailMessage(slot, 0, -1, errMessage, "");
					}
				} else {
					int pinIdx(0);
					for (Core::SegmentRsrcIter segItr(rsrcRxP); !segItr.atEnd(); ++segItr){
						for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr, ++pinIdx) {

							bool logStatus = true;
							int chan = (*rItr).getInstrRelativeId()%32;
							int slot = rItr.getSlotId();
							double meas = pinResult[pinIdx];  
							if(isSim)
								meas = tp;

							logStatus = GenericDlog::DLog(
									/* testID   */ tpDlogId,
									/* slot     */ slot,
									/* chan     */ chan+1,
									/* value    */ meas,
									/* expected */ testPointsExpect,
									/* loLim    */ testPointsLoLimit,
									/* hiLim    */ testPointsHiLimit,
									/* scaling  */ DCV::DLOG_SCALE_AUTO,
									/* units    */ DCV::DLOG_UNIT_VOLT,
									/* comment  */ vodThresholdDlogMsg.str().c_str());

							status &= logStatus;

							if (dcvMode == CALIBRATE) {
								int const dataIdx(baseIdx + pinIdx);
								pinInfoStatusData1D[dataIdx].slot = slot;
								pinInfoStatusData1D[dataIdx].chNum = chan;
								pinInfoStatusData1D[dataIdx].expect1D.push_back(tp);
								pinInfoStatusData1D[dataIdx].meas1D.push_back(meas);
								pinInfoStatusData1D[dataIdx].isPass &= logStatus;
							}
						} // for rItr
					} //for segItr
				}
			}


			baseIdx += iPinsPerSlotRxP.GetNumPins();

			//Set to known default state
			SERDES.Disconnect(pinMLRx, SERDES_DCL_TO_DUT);
			setBertSyncErrThreshold(pinAllRx, 3); //back to default

			VI.Disconnect(pinMLRx);

		} //for slotItr 
	} //for cageItr

	//12. Calculate gain and offet 
	if (dcvMode == CALIBRATE) {
		std::set<int> calDataSlots;
		//iterate through each pin stored in vector
		int prevSlot = 0;
		for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
			if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 
				int const slot((*it).slot);
				//int const chan((*it).chNum);
				int const laneChan((*it).chNum);
				std::vector<double> coeffs1D;

				Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
				Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));

				//Write default to software cal structure to remove UPD=Init so the .isValid
				//wont fail because of unused Rx lanes when cal is reloaded from eeprom
				if(prevSlot != slot){
					std::vector<double> coeffsDefault1D;
					coeffsDefault1D.push_back(0.0);//offset
					coeffsDefault1D.push_back(1.0);//gain
					coeffsDefault1D.push_back(0.0);//c2
					coeffsDefault1D.push_back(0.0);//c3
					coeffsDefault1D.push_back(0.0);//c4
					coeffsDefault1D.push_back(0.0);//c5
					for( int idx = 0; idx < 8 ; idx++){
						Cosmos::ConstArrayOfDouble coeffsDefault(&coeffsDefault1D[0], coeffsDefault1D.size(), false);
						calData.factoryCal.vod.accessElement()[unusedRxLanes[idx]].setDArray(coeffsDefault);
					}

					prevSlot = slot;
				}

				// compute cal coefficient using polynomial fit
				if( !CalculateNthPolyCoef((*it).meas1D, (*it).expect1D, coeffs1D, 5) )
					return false;

				if (verbose & SUPPORT_INFO){
					std::cout << " slot=" << slot
						//<< " chan=" << chan
						<< " laneChan= " << laneChan+1
						<< " ,relative offset=" << coeffs1D[0]
						<< " ,relative gain=" << coeffs1D[1]
						<< " ,relative c2=" << coeffs1D[2]
						<< " ,relative c3=" << coeffs1D[3]
						<< " ,relative c4=" << coeffs1D[4]
						<< " ,relative c5=" << coeffs1D[5]
						<< std::endl;
				}

				Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
				calData.factoryCal.vod.accessElement()[laneChan].setDArray(coeffs);
			}
		}

		// write new real cal to hardware
		writeVodCaltoHw(iPins, DIAG_CAL);

	}

	if (verbose & SIM_TRACE)
		Core::TesterBusIf().disableLog();

	return status;
}

LTXC::DCVAPI::DiagStatus SD_VodTest::Execute(const utl_IPinML& iPins)
{
	int dcvModeInt(0);
	bool runCalMode(false);
	int calMode(0);
	DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
	DiagSupportLib::GetCharParameter("RunCalMode", runCalMode);
	DiagSupportLib::GetCharParameter("CalMode", calMode);
	DcvMode dcvMode((DcvMode)dcvModeInt);

	switch (dcvMode) {
		case CHECKER:
			DCV::GenericDlog::useRegistry(SD1_ck_Registry);
			break;
		case CALIBRATE:
			DCV::GenericDlog::useRegistry(SD1_cal_Registry);
			break;
		case VERIFY:
			DCV::GenericDlog::useRegistry(SD1_vrf_Registry);
			break;
	}

	if (dcvMode == CALIBRATE && runCalMode) {
		GenericDlog::DLogTestMessage(2, "\nRunning Cal Mode operation... \n");

		// write new real cal to hardware
		writeVodCaltoHw(iPins, calMode);

		return DCVAPI::DIAGSTATUS_PASS;
	}

	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	runtest(iPins, dcvMode);   // pass the full pin list

	// Return status does not really matter:  the DCV datalogger controls the
	// status displayed in the diag summary, and stored in the PDB.
	return DCVAPI::DIAGSTATUS_PASS;
}

void SD_VodTest::TaskCleanup(const utl_IPinML& iPins)
{
	SD1DcvUtil::safeDisconnect(iPins);
	SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
	setSV3DCalModeState(lanes, SV3D_VOD, 0);
	setBertSyncErrThreshold(iPins, 3); //back to default
}

