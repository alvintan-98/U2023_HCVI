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
// Module: DPS1_CalFactorTest.cpp
//
// Purpose: Check cal factors drop at the proper registers
//
// History:
//  02/17/2016 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"                                       // Class definition (must be first #include)
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"             // DPS1 registers
#include "PinSupport.h"
#include "map"
#include "vector"
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"
#include "../common/DPS1_CalSupport.h"
#include "config/phx_dps1/DPS1CalData.h"

using namespace LTXC;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace UTL;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;

static const double	FV_RNG0_BASE_GAIN	= 1.0;
static const double FV_RNG0_BASE_OFFSET	= 0.001;
static const double FV_RNG0_GAIN_STEP	= 0.01;
static const double FV_RNG0_OFFSET_STEP	= 0.0001;
static const double	FV_RNG0_GAIN_LSB	= 1.0 / 32768;
static const double	FV_RNG0_OFFSET_LSB	= 1.564679 / 65536;

static const double	FV_RNG1_BASE_GAIN	= 0.9;
static const double FV_RNG1_BASE_OFFSET	= 0.002;
static const double FV_RNG1_GAIN_STEP	= 0.05;
static const double FV_RNG1_OFFSET_STEP	= 0.0002;
static const double	FV_RNG1_GAIN_LSB	= 1.0 / 32768;
static const double	FV_RNG1_OFFSET_LSB	= 6.159908 / 65536;

static const double IC_BASE_GAIN		= 0.8;
static const double IC_BASE_OFFSET		= 0.003;
static const double IC_GAIN_STEP		= 0.01;
static const double IC_OFFSET_STEP		= 0.0003;
static const double	IC_GAIN_LSB			= 1.0 / 32768;
static const double	IC_OFFSET_LSB		= 8.27957 / 65536;

LTXC::DCVAPI::DiagStatus DPS1_CalFactorTest::Execute(const utl_IPinML& iPins)
{
	int		test_id = 0;
	bool	is_sim	= LTXC::Core::TesterBusIf().isSimMode();

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("Cal Factor Chk");

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();

    	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
    	DPS1::DPS1CalData *calData = 0;
  
		calData = &DPS1::DPS1CalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL);

		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		// DPS1::DPS1CalData &calData(DPS1::DPS1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
		for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr)
		{
			int ch = rItr.getInstrRelativeId();
			double fv_coeffs1D_0[2] =	{	FV_RNG0_BASE_OFFSET + FV_RNG0_OFFSET_STEP * ch,
											FV_RNG0_BASE_GAIN   + FV_RNG0_GAIN_STEP   * ch
										};
			double fv_coeffs1D_1[2] =	{	FV_RNG1_BASE_OFFSET + FV_RNG1_OFFSET_STEP * ch,
											FV_RNG1_BASE_GAIN   + FV_RNG1_GAIN_STEP   * ch
										};
			double ic_coeffs1D[2]	=	{	IC_BASE_OFFSET + IC_OFFSET_STEP * ch,
											IC_BASE_GAIN   + IC_GAIN_STEP   * ch
										};

			Cosmos::ArrayOfDouble fv_coeffs_0(&fv_coeffs1D_0[0], 2 /*size*/, false /*rflg*/);
			Cosmos::ArrayOfDouble fv_coeffs_1(&fv_coeffs1D_1[0], 2 /*size*/, false /*rflg*/);
			Cosmos::ArrayOfDouble ic_coeffs  (&ic_coeffs1D[0],   2 /*size*/, false /*rflg*/);

			// The double array is the coefficients C0, C1, etc. (offset, gain).
			// Subscripts are [range][channel]
			calData->fv.accessElement()[0][ch].setDArray(fv_coeffs_0);
			calData->fv.accessElement()[1][ch].setDArray(fv_coeffs_1);
			calData->ilimit.accessElement()[ch].setDArray(ic_coeffs);
		}  // for rItr

    	calData->writeDataToHw(hwc);

		// GenericDlog::DLogFailMessage(slot, 0, -1,"After Load cal data to H/W",""); // CWLEE

		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);

		// FV Range 0
		reg.write(DAC_CAL_P, (DAC_CAL_P_ADR_WE | 0));
		unsigned int data_array[16] = {0};
		for (int n = 0; n < 16; n++)
		{
			data_array[n] = reg.read(DAC_V_LO_CAL);
		}
		for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr)
		{
			int chan = rItr.getInstrRelativeId();

			double			expect_gain		= FV_RNG0_BASE_GAIN + FV_RNG0_GAIN_STEP * chan;
			double			expect_offset	= FV_RNG0_BASE_OFFSET + FV_RNG0_OFFSET_STEP * chan;
			unsigned int	expect_value 	= ((static_cast<unsigned int>(static_cast<int>(expect_gain / FV_RNG0_GAIN_LSB + 0.5)) & 0x0000FFFF)<< DAC_V_LO_CAL_GAIN_OFFSET) |
											  (static_cast<unsigned int>(static_cast<int>(expect_offset / FV_RNG0_OFFSET_LSB + 0.5)) & 0x0000FFFF);
			GenericDlog::DLog(100, slot, chan + 1, data_array[chan], expect_value, expect_value, expect_value, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, "FV Range 0");
		}

		// FV Range 1
		reg.write(DAC_CAL_P, (DAC_CAL_P_ADR_WE | 0));
		for (int n = 0; n < 16; n++)
		{
			data_array[n] = reg.read(DAC_V_HI_CAL);
		}
		for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr)
		{
			int chan = rItr.getInstrRelativeId();

			double			expect_gain		= FV_RNG1_BASE_GAIN + FV_RNG1_GAIN_STEP * chan;
			double			expect_offset	= FV_RNG1_BASE_OFFSET + FV_RNG1_OFFSET_STEP * chan;
			unsigned int	expect_value 	= ((static_cast<unsigned int>(static_cast<int>(expect_gain / FV_RNG1_GAIN_LSB + 0.5)) & 0x0000FFFF)<< DAC_V_HI_CAL_GAIN_OFFSET) |
											  (static_cast<unsigned int>(static_cast<int>(expect_offset / FV_RNG1_OFFSET_LSB + 0.5)) & 0x0000FFFF);
			GenericDlog::DLog(200, slot, chan + 1, data_array[chan], expect_value, expect_value, expect_value, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, "FV Range 1");
		}

		// Current Clamp
		reg.write(DAC_CAL_P, (DAC_CAL_P_ADR_WE | 0));
		for (int n = 0; n < 16; n++)
		{
			data_array[n] = reg.read(DAC_I_CAL);
		}
		for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr)
		{
			int chan = rItr.getInstrRelativeId();

			double			expect_gain		= IC_BASE_GAIN + IC_GAIN_STEP * chan;
			double			expect_offset	= IC_BASE_OFFSET + IC_OFFSET_STEP * chan;
			unsigned int	expect_value 	= ((static_cast<unsigned int>(static_cast<int>(expect_gain / IC_GAIN_LSB + 0.5)) & 0x0000FFFF)<< DAC_I_CAL_GAIN_OFFSET) |
											  (static_cast<unsigned int>(static_cast<int>(expect_offset / IC_OFFSET_LSB + 0.5)) & 0x0000FFFF);
			GenericDlog::DLog(300, slot, chan + 1, data_array[chan], expect_value, expect_value, expect_value, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, "Current Clamp");
		}
	}  // for slot


	return  DCVAPI::DIAGSTATUS_PASS;

}; // end DPS1_CalDactorTest::Execute()
