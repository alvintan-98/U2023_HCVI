////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2018
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:     Hossein Moghadam
// Module:     HSI2xCalDataLIB.cpp
//
// Description:
//      Unit test for testing HSI2x CalData loading.
//
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <Unison.h> // This has to be below PatSetup.hxx and evision's header file
#include <testerbus/manager/TesterBusIf.h>
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"   // for SlotRsrcIter
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <unit_test/LtxUtso.h>
#include "dev/UnisonDriver.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h" // registers
#include "support_lib/hsix/cal_data/HSI1xCalData.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

	bool isDebug() {
		static bool debug = !!::getenv("CAL_DATA_HW_DEBUG");
		return debug;
	}

	//----------------------------------------------------------------------------
	class TestMsg 
	{
		public:
			TestMsg(std::string msg) : _msg(msg) {
				std::cout << "-----------------------------" << std::endl;
				std::cout << "Entering TEST(" << _msg << ")" << std::endl;
			}

			~TestMsg() {
				std::cout << "Exiting  TEST(" << _msg << ")" << std::endl;
			}
		private:
			const std::string  _msg;
	};

	//----------------------------------------------------------------------------
	bool IsEUT()
	{
		static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
		return eut;
	}

	UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

}; // namespace

TEST(InitializeAdapterBoard)
{
	bool DBDone(false);
	StringS DB("my_lb");

	const Core::Resource allHsi2xRsrc(Helios::UTL_HWTYPE_HSI2x_TX);
	int numOfHsi2xSlots(0);
	for (Core::SlotRsrcIter slotItr(allHsi2xRsrc); !slotItr.atEnd(); ++slotItr) {
		++numOfHsi2xSlots;
	}

	Adapterboard AB(DB);
	if (AB.Valid()) {
		BaseSymbol *symb = TR_FindSymbol((const char *)DB);
		if (symb != NULL) {
			EV_CURTP -> SetActiveLoadboard(symb);
			std::cout << "Setting Adapterboard to " << DB << std::endl;
			DBDone = true;
		}
	}

	CHECK(DBDone == true);
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
	TestMsg tm("ExtendedValidation");
	PinML pins("AllPins");
	StringS pinName = pins[0].GetName();
	char const IUname[] = "";
	char const drivername[] = "digital";
	UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

	int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IUname);
	UTL_AddValidationTypes((const char *)pinName, &hwType, 1);  
	dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);

}

//----------------------------------------------------------------------------
TEST(CompareCalDataWithHw)
{
	TestMsg tm("CompareCalDataWithHw");
	PinML pins("AllPins");

	Helios::HSIxCalDataUtil *calDataUtil(Helios::HSIxCalDataUtil::getInstance());
	utl_IPinML iPins(UTL_GetInternalPinML(pins));
	iPins.DisableInvalidPins();
	Core::HWContext hwc;
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		Core::ResourceItem const & firstRsrcItem(sItr->getFirstResourceItem());
		int const slotId(sItr->getSlotId());
		int const segIdx(firstRsrcItem.getInstrRelativeId() / Helios::MAX_DUTCHANNELS_PER_BOARD);

		if(IsEUT() && slotId == 49) continue;

		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(*sItr);
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
		Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true, false));


		double PMU_CAL_COEFF_Cs_LSB [] = {0.0, 1.0/pow(2.0, 15), 1.0/pow(2.0, 30), 1.0/pow(2.0, 45)};
		double ADC_CAL_COEFF_Cs_LSB [] = {0.0, 1.0/pow(2.0, 17), 1.0/pow(2.0, 34), 1.0/pow(2.0, 51)};

		for (Core::RsrcItemIter itr(*sItr); !itr.atEnd(); ++itr) {
			int const chanId(itr.getInstrRelativeId());
			Core::HWContext::ResourcePusher pushit(hwc, *itr);
			reg.setResource(hwc.getResource());

			// FI SRC and FI SINK
			for(int fiIdx(0); fiIdx < 2; ++fiIdx){

				string fiCalName = (fiIdx == 0) ? "FI SRC" : "FI SINK";
				int fiCalDataOffset = (fiIdx == 0) ? 4 : 24;
				for (int rangeIdx(Helios::RANGEI_4_mA); rangeIdx < Helios::RANGEI_MAX; ++rangeIdx) {

					unsigned int regValue(rangeIdx * 4 + fiCalDataOffset); // 0-3 for C0,C1,C2,C3
					reg.write(PMU_CAL_P, regValue); // auto-increment
					Cosmos::ConstArrayOfDouble const &fiCoeff(
							(fiIdx == 0) ?
							calData.factoryCal.fisrc.getElement()[rangeIdx][chanId].getDArray()
							:
							calData.factoryCal.fisnk.getElement()[rangeIdx][chanId].getDArray());
					PMU_CAL_COEFF_Cs_LSB [0] = PMU_CAL_CALDAT_LSB_arr[rangeIdx+1];

					for (int idx(0); idx < Core::InstrCal::COEFF_MAX; ++idx) {

						unsigned int const hwValue(reg.read(PMU_CAL) & PMU_CAL_CALDAT);
						double const coeff(fiCoeff[idx]);
						unsigned int value(0);
						if (idx == 1) { // for C1 or gain, it is an unsigned number
							value = (static_cast<unsigned int>(static_cast<int>(coeff / PMU_CAL_COEFF_Cs_LSB[idx] + 0.5)));
							if (value > PMU_CAL_CALDAT)
								value = PMU_CAL_CALDAT;
							value &= PMU_CAL_CALDAT;
						} else { // for C0, C2, C3, it is a 2s-complement
							double adjCoeff(coeff);
							if (idx >= 2) adjCoeff = adjCoeff * PMU_CAL_COEFF_Cs_LSB[0];  
							if (idx >= 3) adjCoeff = adjCoeff * PMU_CAL_COEFF_Cs_LSB[0]; //net effect for C3 value*C0_LSB^2
							value = calDataUtil->convertTwosComplement(adjCoeff, PMU_CAL_COEFF_Cs_LSB[idx], PMU_CAL_CALDAT);
						}
						if (isDebug()) {
							std::cout << fiCalName
								<< ": slot=" << slotId
								<< ", segIdx=" << segIdx
								<< ", rangeIdx=" << rangeIdx
								<< ", chanId=" << chanId
								<< ", coeff=" << coeff
								<< std::hex
								<< ", swValue=0x" << value
								<< ", hwValue=0x" << hwValue
								<< std::dec << std::endl;
						}
						CHECK_EQUAL(value, hwValue);
					}
				}
			}

			// FV 
			{

				string fvCalName = "FV";
				int fvCalDataOffset = 0;

				Cosmos::ConstArrayOfDouble const &fvCoeff(calData.factoryCal.fv.getElement()[chanId].getDArray());
				unsigned int fvregValue(fvCalDataOffset); // 0 for C0,C1,C2,C3
				reg.write(PMU_CAL_P, fvregValue); // auto-increment
				PMU_CAL_COEFF_Cs_LSB [0] = PMU_CAL_CALDAT_LSB;
				int numCoeff = Core::InstrCal::COEFF_MAX;
				for (int idx(0); idx < numCoeff; ++idx) {
					unsigned int const hwValue(reg.read(PMU_CAL) & PMU_CAL_CALDAT);
					double const coeff(fvCoeff[idx]);
					unsigned int value(0);
					if (idx == 1) { // for C1 or gain, it is an unsigned number
						value = (static_cast<unsigned int>(static_cast<int>(coeff / PMU_CAL_COEFF_Cs_LSB[idx] + 0.5)));
						if (value > PMU_CAL_CALDAT)
							value = PMU_CAL_CALDAT;
						value &= PMU_CAL_CALDAT;
					} else { // for C0, C2, C3, it is a 2s-complement
						double adjCoeff(coeff);
						if (idx >= 2) adjCoeff = adjCoeff * PMU_CAL_COEFF_Cs_LSB[0];  
						if (idx >= 3) adjCoeff = adjCoeff * PMU_CAL_COEFF_Cs_LSB[0]; //net effect for C3 value*C0_LSB^2
						value = calDataUtil->convertTwosComplement(adjCoeff, PMU_CAL_COEFF_Cs_LSB[idx], PMU_CAL_CALDAT);
					}
					if (isDebug()) {
						std::cout << fvCalName
							<< ": slot=" << slotId
							<< ", segIdx=" << segIdx
							<< ", chanId=" << chanId
							<< ", coeff=" << coeff
							<< std::hex
							<< ", swValue=0x" << value
							<< ", hwValue=0x" << hwValue
							<< std::dec << std::endl;
					}
					CHECK_EQUAL(value, hwValue);
				}

			}

			// CV 
			{

				int cvCalDataOffset = 44;
				unsigned int cvregValue(cvCalDataOffset); // 0 for C0,C1,C2,C3
				reg.write(PMU_CAL_P, cvregValue); // auto-increment
				PMU_CAL_COEFF_Cs_LSB [0] = PMU_CAL_CALDAT_LSB_arr[6];
				int numCoeff = Core::InstrCal::COEFF_MAX;

				string cvCalName = "CV";

				Cosmos::ConstArrayOfDouble const &cvCoeff(calData.factoryCal.cv.getElement()[chanId].getDArray());
				for (int idx(0); idx < numCoeff; ++idx) {
					unsigned int const hwValue(reg.read(PMU_CAL) & PMU_CAL_CALDAT);
					double const coeff(cvCoeff[idx]);
					unsigned int value(0);
					if (idx == 1) { // for C1 or gain, it is an unsigned number
						value = (static_cast<unsigned int>(static_cast<int>(coeff / PMU_CAL_COEFF_Cs_LSB[1] + 0.5)));
						if (value > PMU_CAL_CALDAT)
							value = PMU_CAL_CALDAT;
						value &= PMU_CAL_CALDAT;
					} else { // for C0, C2, C3, it is a 2s-complement
						double adjCoeff(coeff);
						if (idx >= 2) adjCoeff = adjCoeff * PMU_CAL_COEFF_Cs_LSB[0];  
						if (idx >= 3) adjCoeff = adjCoeff * PMU_CAL_COEFF_Cs_LSB[0]; //net effect for C3 value*C0_LSB^2
						value = calDataUtil->convertTwosComplement(adjCoeff, PMU_CAL_COEFF_Cs_LSB[idx], PMU_CAL_CALDAT);
					}
					if (isDebug()) {
						std::cout << cvCalName
							<< ": slot=" << slotId
							<< ", segIdx=" << segIdx
							<< ", chanId=" << chanId
							<< ", coeff=" << coeff
							<< std::hex
							<< ", swValue=0x" << value
							<< ", hwValue=0x" << hwValue
							<< std::dec << std::endl;
					}
					CHECK_EQUAL(value, hwValue);
				}

			}

			// MI MV
			for(int mIdx(0); mIdx < 2; ++mIdx){

				string mCalName = (mIdx == 0) ? "MI" : "MV";
				int mCalDataOffset = (mIdx == 0) ? 4 : 0;
				int numRanges = (mIdx == 0) ? Helios::RANGEI_MAX : 1;
				int numCoeff = Core::InstrCal::COEFF_MAX;
				int lsbOffset = (mIdx == 0) ? 1 : 0;
				for (int rangeIdx(0); rangeIdx < numRanges; ++rangeIdx) {

					unsigned int regValue(rangeIdx * 4 + mCalDataOffset); // 0-3 for C0,C1,C2,C3
					reg.write(ADC_CAL_P, regValue); // auto-increment
					Cosmos::ConstArrayOfDouble const &mCoeff(
							(mIdx == 0) ?
							calData.factoryCal.mi.getElement()[rangeIdx][chanId].getDArray()
							:
							calData.factoryCal.mv.getElement()[chanId].getDArray());
					ADC_CAL_COEFF_Cs_LSB [0] = ADC_CAL_CALDAT_LSB_arr[rangeIdx + lsbOffset];

					for (int idx(0); idx < numCoeff; ++idx) {

						unsigned int const hwValue(reg.read(ADC_CAL) & ADC_CAL_CALDAT);
						double const coeff(mCoeff[idx]);
						unsigned int value(0);
						if (idx == 1) { // for C1 or gain, it is an unsigned number
							value = (static_cast<unsigned int>(static_cast<int>(coeff / ADC_CAL_COEFF_Cs_LSB[idx] + 0.5)));
							if (value > ADC_CAL_CALDAT)
								value = ADC_CAL_CALDAT;
							value &= ADC_CAL_CALDAT;
						} else { // for C0, C2, C3, it is a 2s-complement
							double adjCoeff(coeff);
							if (idx >= 2) adjCoeff = adjCoeff * ADC_CAL_COEFF_Cs_LSB[0];  
							if (idx >= 3) adjCoeff = adjCoeff * ADC_CAL_COEFF_Cs_LSB[0]; //net effect for C3 value*C0_LSB^2
							value = calDataUtil->convertTwosComplement(adjCoeff, ADC_CAL_COEFF_Cs_LSB[idx], ADC_CAL_CALDAT);
						}
						if (isDebug()) {
							std::cout << mCalName
								<< ": slot=" << slotId
								<< ", segIdx=" << segIdx
								<< ", rangeIdx=" << rangeIdx
								<< ", chanId=" << chanId
								<< ", coeff=" << coeff
								<< std::hex
								<< ", swValue=0x" << value
								<< ", hwValue=0x" << hwValue
								<< std::dec << std::endl;
						}
						CHECK_EQUAL(value, hwValue);
					}
				}
			}


			{
				const int numDac = 3;
				unsigned int dacOverlapAddr[numDac] = {DAC_F0_OVERLAP, DAC_F1_OVERLAP, DAC_F2_OVERLAP};
				for (int dacIdx(0); dacIdx < numDac; ++dacIdx) {

					Cosmos::ConstArrayOfInt const &dacOverlapBits(calData.factoryCal.dacOverlap.getElement()[chanId].getIArray());

					unsigned int const hwValue(reg.read(dacOverlapAddr[dacIdx]));
					unsigned int value(dacOverlapBits[dacIdx]);

					if (isDebug()) {
						std::cout << "DAC " << dacIdx << " Overlap"
							<< ": slot=" << slotId
							<< ", segIdx=" << segIdx
							<< ", chanId=" << chanId
							<< std::hex
							<< ", swValue=0x" << value
							<< ", hwValue=0x" << hwValue
							<< std::dec << std::endl;
					}
					CHECK_EQUAL(value, hwValue);

				}
			}

		}


		Core::Resource hsixRsrc("HSI2x_TXP");
		hsixRsrc &= hwc.getResource();
		const Core::Resource &rsrcTxP(hsixRsrc);
		for (Core::RsrcItemIter itr(rsrcTxP); !itr.atEnd(); ++itr) {
			int const chanId(itr.getInstrRelativeId());
			Core::HWContext::ResourcePusher pushit(hwc, *itr);
			reg.setResource(hwc.getResource());

			Cosmos::ConstArrayOfDouble const &cmCoeff(calData.factoryCal.cm.getElement()[chanId].getDArray());
			double const cmOffset(cmCoeff[0]);
			double const cmGain(cmCoeff[1]);
			unsigned int value(0);

			unsigned int const cmOffsetHwValue(reg.read(CM_VCAL_OFFSET) & CM_VCAL_OFFSET_VAL);
			value = calDataUtil->convertTwosComplement(cmOffset, CM_VCAL_OFFSET_VAL_LSB, CM_VCAL_OFFSET_VAL);

			if (value > CM_VCAL_OFFSET_VAL)
				value = CM_VCAL_OFFSET_VAL;
			value &= CM_VCAL_OFFSET_VAL;

			if (isDebug()) {
				std::cout << " CM Offset"
					<< ": slot=" << slotId
					<< ", chanId=" << chanId
					<< ", offset=" << cmOffset
					<< std::hex
					<< ", swValue=0x" << value
					<< ", hwValue=0x" << cmOffsetHwValue
					<< std::dec << std::endl;
			}
			CHECK_EQUAL(value, cmOffsetHwValue);

			unsigned int const cmGainHwValue(reg.read(CM_VCAL_GAIN) & CM_VCAL_GAIN_VAL);
			value = (static_cast<unsigned int>(static_cast<int>(cmGain / CM_VCAL_GAIN_VAL_LSB + 0.5)));

			if (isDebug()) {
				std::cout << " CM Gain"
					<< ": slot=" << slotId
					<< ", chanId=" << chanId
					<< ", gain=" << cmGain
					<< std::hex
					<< ", swValue=0x" << value
					<< ", hwValue=0x" << cmGainHwValue
					<< std::dec << std::endl;
			}
			CHECK_EQUAL(value, cmGainHwValue);

		}

	}
}

