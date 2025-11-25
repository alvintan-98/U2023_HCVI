//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighb_write.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-07-09 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighb
#include "dighb_properties.h"
#include "dighb_driver.h"

// boost
#include <boost/lexical_cast.hpp>

// core
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h" // For instrument table access.
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "cosmlib/autolog/AutoLog.h"

#include <iomanip>

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using namespace DIGHB;
using namespace HBDIG::SEG1::HBDIG;
using namespace HBDIG::CPLD;

namespace {

    void TraceLog(std::string const &name)
    {
        if (Core::TesterBus::TesterItf::isLoggingOn()) {
            Cosmos::AutoLog log; // AutoLog must be temp object.
            log << "#<traceMark: " << name << "/> ********" << std::endl;
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WRITE METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CONNECT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_CONNECT::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_CONNECT::Write()");

	// get reference to structure
	const UTL_DSP_CONNECT_STRUCT& st = (const UTL_DSP_CONNECT_STRUCT&)value;

	// connect task
	if (st.Task == UTL_DSP_CONNECT_TASK)
		WriteConnect(pins, st);

	// disconnect task
	else if (st.Task == UTL_DSP_DISCONNECT_TASK)
		WriteDisconnect(pins, st);

	// connect task
	else if (st.Task == UTL_DSP_CONNECT_ALT_TASK)
		WriteConnectAlt(pins, st);

	// disconnect task
	else if (st.Task == UTL_DSP_DISCONNECT_ALT_TASK)
		WriteDisconnectAlt(pins, st);
}

void UTL_DIGHB_PR_CONNECT::WriteConnect(const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_CONNECT::WriteConnect()");

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	utl_IPinMLIter i_pins;
	utl_IREnumM1DIter i_path(st.Path, i_pins);
	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
        const utl_PinSRec& pin = *i_pins;
        DIGHBDRV->SetResource(reg, pin.GetTesterBusResourceItem(), pin.GetBoardChannel());
		int instance = pin.GetInstance();
		if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  CHAN=%d COAX=%d", pin.GetBoardChannel(), *i_path-DSP_TO_COAX1+1);

		// COAX1
		if (*i_path == DSP_TO_COAX1 && !DIGHBConnectStateCOAX1->IsRedundant(instance, CONNECT_ON))
		{
			// open COAX1 relay and close COAX2 relay
			DIGHBDRV->Write(reg, REL_CHN, REL_CHN_COAX_IFAB_WE | REL_CHN_COAX_IFAB_COM | REL_CHN_COAX_IFB | REL_CHN_COAX_IFCD_WE);

			// cache state
			DIGHBConnectStateCOAX1->SetCache(instance, CONNECT_ON);
			DIGHBConnectStateCOAX2->SetCache(instance, CONNECT_OFF);

			// open COAX3/4 relays if applicable
			if (pin.GetBoardChannel() == 1)
			{
				DIGHBDRV->Write(reg, REL_GBL, REL_GBL_COAX_CALAB_WE);
				DIGHBConnectStateCOAX3->SetCache(instance, CONNECT_OFF);
				DIGHBConnectStateCOAX4->SetCache(instance, CONNECT_OFF);
			}
		}

		// COAX2
		else if (*i_path == DSP_TO_COAX2 && !DIGHBConnectStateCOAX2->IsRedundant(instance, CONNECT_ON))
		{
			// open COAX2 relay and close COAX1 relay
			DIGHBDRV->Write(reg, REL_CHN, REL_CHN_COAX_IFAB_WE | REL_CHN_COAX_IFAB_COM | REL_CHN_COAX_IFA | REL_CHN_COAX_IFCD_WE);

			// cache state
			DIGHBConnectStateCOAX1->SetCache(instance, CONNECT_OFF);
			DIGHBConnectStateCOAX2->SetCache(instance, CONNECT_ON);

			// open COAX3/4 relays if applicable
			if (pin.GetBoardChannel() == 1 || pin.GetBoardChannel() == 2)
			{
				DIGHBDRV->Write(reg, REL_GBL, REL_GBL_COAX_CALAB_WE);
				DIGHBConnectStateCOAX3->SetCache(instance, CONNECT_OFF);
				DIGHBConnectStateCOAX4->SetCache(instance, CONNECT_OFF);
			}
		}

		// COAX3
		else if (*i_path == DSP_TO_COAX3 && !DIGHBConnectStateCOAX3->IsRedundant(instance, CONNECT_ON))
		{
			// close COAX3 relay
			DIGHBDRV->Write(reg, REL_GBL, REL_GBL_COAX_CALAB_WE | REL_GBL_COAX_CAL_COM | REL_GBL_COAX_CALA);

			// close IFAB_COM relay and open other COAX connections
			DIGHBDRV->Write(reg, REL_CHN, REL_CHN_COAX_IFAB_WE | REL_CHN_COAX_IFAB_COM | REL_CHN_COAX_IFCD_WE);

			// cache state
			DIGHBConnectStateCOAX1->SetCache(instance, CONNECT_OFF);
			DIGHBConnectStateCOAX2->SetCache(instance, CONNECT_OFF);
			DIGHBConnectStateCOAX3->SetCache(instance, CONNECT_ON);
			DIGHBConnectStateCOAX4->SetCache(instance, CONNECT_OFF);
		}

		// COAX4
		else if (*i_path == DSP_TO_COAX4 && !DIGHBConnectStateCOAX4->IsRedundant(instance, CONNECT_ON))
		{
			// close COAX4 relay
			DIGHBDRV->Write(reg, REL_GBL, REL_GBL_COAX_CALAB_WE | REL_GBL_COAX_CAL_COM | REL_GBL_COAX_CALB);

			// close IFAB_COM relay and open other COAX connections
			DIGHBDRV->Write(reg, REL_CHN, REL_CHN_COAX_IFAB_WE | REL_CHN_COAX_IFAB_COM | REL_CHN_COAX_IFCD_WE);

			// cache state
			DIGHBConnectStateCOAX1->SetCache(instance, CONNECT_OFF);
			DIGHBConnectStateCOAX2->SetCache(instance, CONNECT_OFF);
			DIGHBConnectStateCOAX3->SetCache(instance, CONNECT_OFF);
			DIGHBConnectStateCOAX4->SetCache(instance, CONNECT_ON);
		}
	}

	// queue delay
	UTLDM->QueueSystemDelay(DELAY_RELAYS);
}

void UTL_DIGHB_PR_CONNECT::WriteDisconnect(const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_CONNECT::WriteDisconnect()");

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	utl_IPinMLIter i_pins;
	utl_IREnumM1DIter i_path(st.Path, i_pins);
	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		const utl_PinSRec& pin = *i_pins;
		DIGHBDRV->SetResource(reg, pin.GetTesterBusResourceItem(), pin.GetBoardChannel());
		unsigned short instance = pin.GetInstance();

		// COAX1 / COAX2
		if (*i_path == DSP_TO_COAX1 || *i_path == DSP_TO_COAX2)
		{
			if (!DIGHBConnectStateCOAX1->IsRedundant(instance, CONNECT_OFF) || !DIGHBConnectStateCOAX2->IsRedundant(instance, CONNECT_OFF))
			{
				// open COAX1/COAX2 relays
				DIGHBDRV->Write(reg, REL_CHN, REL_CHN_COAX_IFAB_WE);

				// cache state
				*i_path == DSP_TO_COAX1 ? DIGHBConnectStateCOAX1->SetCache(instance, CONNECT_OFF) : DIGHBConnectStateCOAX2->SetCache(instance, CONNECT_OFF);
			}
		}

		// COAX3 / COAX4
		else if (*i_path == DSP_TO_COAX3 || *i_path == DSP_TO_COAX4)
		{
			if (!DIGHBConnectStateCOAX3->IsRedundant(instance, CONNECT_OFF) || !DIGHBConnectStateCOAX4->IsRedundant(instance, CONNECT_OFF))
			{
				// open COAX3/4 relay
				DIGHBDRV->Write(reg, REL_GBL, REL_GBL_COAX_CALAB_WE);

				// open IFAB_COM relay
				DIGHBDRV->Write(reg, REL_CHN, REL_CHN_COAX_IFAB_WE);

				// cache state
				*i_path == DSP_TO_COAX3 ? DIGHBConnectStateCOAX3->SetCache(instance, CONNECT_OFF) : DIGHBConnectStateCOAX4->SetCache(instance, CONNECT_OFF);
			}
		}
	}

	// queue delay
	UTLDM->QueueSystemDelay(DELAY_RELAYS);
}

void UTL_DIGHB_PR_CONNECT::WriteConnectAlt(const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_CONNECT::WriteConnectAlt()");

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	utl_IPinMLIter i_pins;
	utl_IREnumM1DIter i_path(st.Path, i_pins);
	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		const utl_PinSRec& pin = *i_pins;
        DIGHBDRV->SetResource(reg, pin.GetTesterBusResourceItem(), pin.GetBoardChannel());
		int instance = pin.GetInstance();
		if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  CHAN=%d COAX=%d", pin.GetBoardChannel(), *i_path-DSP_TO_COAX1+1);

		// COAX1
		if (*i_path == DSP_TO_COAX1 || *i_path == DSP_TO_COAX2)
		{
			// open COAX1 relay and close COAX2 relay
			DIGHBDRV->Write(reg, REL_CHN, REL_CHN_COAX_IFCD_WE | REL_CHN_COAX_CD_COM | (*i_path == DSP_TO_COAX1 ? REL_CHN_COAX_IFD : REL_CHN_COAX_IFC) | REL_CHN_COAX_IFAB_WE | REL_CHN_COAX_IFAB_COM);

			// cache state (not for HMM)
			DIGHBConnectStateCOAX1->SetCache(instance, CONNECT_OFF);
			DIGHBConnectStateCOAX2->SetCache(instance, CONNECT_OFF);

			// open COAX3/4 relays if applicable
			if (pin.GetBoardChannel() == 1)
			{
				DIGHBDRV->Write(reg, REL_GBL, REL_GBL_COAX_CALAB_WE);
				DIGHBConnectStateCOAX3->SetCache(instance, CONNECT_OFF);
				DIGHBConnectStateCOAX4->SetCache(instance, CONNECT_OFF);
			}
		}
	}

	// queue delay
	UTLDM->QueueSystemDelay(DELAY_RELAYS);
}

void UTL_DIGHB_PR_CONNECT::WriteDisconnectAlt(const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_CONNECT::WriteDisconnectAlt()");

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	utl_IPinMLIter i_pins;
	utl_IREnumM1DIter i_path(st.Path, i_pins);
	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		const utl_PinSRec& pin = *i_pins;
        DIGHBDRV->SetResource(reg, pin.GetTesterBusResourceItem(), pin.GetBoardChannel());

		// COAX1 / COAX2
		if (*i_path == DSP_TO_COAX1 || *i_path == DSP_TO_COAX2)
			DIGHBDRV->Write(reg, REL_CHN, REL_CHN_COAX_IFCD_WE | REL_CHN_COAX_IFAB_WE);
	}

	// queue delay
	UTLDM->QueueSystemDelay(DELAY_RELAYS);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_DOWNCONVERSION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_DOWNCONVERSION::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_DOWNCONVERSION::Write()");

	// get reference to structure
	const UTL_DSP_DOWNCONVERSION_STRUCT& st = (const UTL_DSP_DOWNCONVERSION_STRUCT&)value;

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	utl_IPinMLIter pinItr;
	utl_IRFloatM1DIter i_carrier(st.Carrier, pinItr);
	utl_IRFloatM1DIter i_if(st.IF, pinItr);
	for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
	{
		// get pin info
		const utl_PinSRec& pin = *pinItr;
		DIGHBDRV->SetResource(reg, pin.GetTesterBusResourceItem(), pin.GetBoardChannel());
		int instance = pin.GetInstance();

		// stop (if running)
		DIGHBDRV->Write(reg, CPU, CPU_TRG_WE | (0x02 & CPU_TRG));

		// enable task
		if (st.Task == UTL_DSP_DOWNCONVERSION_ENABLE_TASK)
		{
			//if (!DIGHBCarrier->IsRedundant(instance, *i_carrier) || !DIGHBIF->IsRedundant(instance, *i_if) || !DIGHBDownconversionStatus->IsRedundant(instance, true))
			{
				// set hardware
				DIGHBDRV->Write(reg, GLBLMODE, GLBLMODE_CPLX_WE | GLBLMODE_CPLX);
				unsigned long long tw =  static_cast<unsigned long long>(static_cast<long long>(floor((*i_carrier - *i_if) * (double)(1LL << 48) / DIGHBConverterRate->GetCache(instance) + 0.5))) % (1LL << 48);
				DIGHBDRV->Write(reg, TUNE_H, (tw >> 32) & TUNE_H_DATH);
				DIGHBDRV->Write(reg, TUNE_L, tw & TUNE_L_DATL);
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  DOWN CONVERSION: ENABLED [CARRIER=%f IF=%f RATE=%f TW=%016llX]", *i_carrier, *i_if, DIGHBConverterRate->GetCache(instance), tw);

				// cache it
				DIGHBCarrier->SetCache(instance, *i_carrier);
				DIGHBIF->SetCache(instance, *i_if);
				DIGHBDownconversionStatus->SetCache(instance, true);
			}
		}

		// disable task
		else if (st.Task == UTL_DSP_DOWNCONVERSION_DISABLE_TASK)
		{
			//if (!DIGHBDownconversionStatus->IsRedundant(instance, false))
			{
				// set hardware
				DIGHBDRV->Write(reg, GLBLMODE, GLBLMODE_CPLX_WE);
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  DOWN CONVERSION: DISABLED");

				// cache it
				DIGHBCarrier->SetCache(instance, 0.0);
				DIGHBIF->SetCache(instance, 0.0);
				DIGHBDownconversionStatus->SetCache(instance, false);
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_FIR_FILTER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_FIR_FILTER::Write(const utl_IPinML& pins, const BoolM1D& enable_fir)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_FIR_FILTER::Write()");

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	utl_IPinMLIter i_pins;
	utl_IRBoolM1DIter i_enable_fir(enable_fir, i_pins);
	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// set resource
		const utl_PinSRec& pin = *i_pins;
		DIGHBDRV->SetResource(reg, pin.GetTesterBusResourceItem(), pin.GetBoardChannel());

		// enable FIR filter
		DIGHBDRV->Write(reg, FILT_CSR, FILT_CSR_ENA_WE | (*i_enable_fir ? FILT_CSR_ENA : 0));
		if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  FIR FILTER: %s", *i_enable_fir ? "ENABLED" : "DISABLED");
	}

	// post 10us delay for the FIR to be loaded
	UTLDM->QueueSystemDelay(10e-6);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_FIR_FILTER_LOAD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_FIR_FILTER_LOAD::Write(const utl_IPinML& pins, const FloatM2D& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_FIR_FILTER_LOAD::Write()");

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// set resource
		const utl_PinSRec& pin = *i_pins;
		DIGHBDRV->SetResource(reg, pin.GetTesterBusResourceItem(), pin.GetBoardChannel());
		SITE site = (*i_pins).GetSite();
		int pin_index = (*i_pins).GetPinIndex();

		// load coeficients
		FloatS1D filter = value[site][pin_index];
		DIGHBDRV->Write(reg, FILT_P, FILT_P_TAP_WE | (0x0001 & FILT_P_TAP_WE));
		for (short i = 0 ; i < LTXC::DIGHB::FIR_FILTER_SAMPLES ; i++)
			DIGHBDRV->Write(reg, FILT, ((int)(filter[i]*(1<<30)) >> 15) & FILT_COEF);

		// load into filter
		DIGHBDRV->Write(reg, FILT_CSR, FILT_CSR_LOAD);
		if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  FIR FILTER: LOADED");
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_GENERATE_TRIGGERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_GENERATE_TRIGGERS::Write(const utl_IPinML& pins, const int& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_GENERATE_TRIGGERS::Write()");

	// get register object
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	// loop pins
	for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		const utl_PinSRec& pin = *i_pins;
		DIGHBDRV->SetResource(reg, pin.GetTesterBusResourceItem(), pin.GetBoardChannel());

		// start capture
		DIGHBDRV->Write(reg, CPU, CPU_TRG_WE | (0x01 & CPU_TRG));
		hwc.usDelay() |= reg.getTag(0).get();
		if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  TRIGGER GENERATED");
	}
	hwc.usDelay().wait(); // Wait for trigger to occur prior to return to caller.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
  // trace
  if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_INITIALIZE::Write()");

  // get hardware context, register and resource objects
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  // resource
  // DSP pins used from RF are siteless so cannot use pins.GetFilteredTesterBusResource().
  // It returns all of the DIGHB resources mapped to the RF pin regardless of which sites are enabled/disabled.
  // Need to build up the collection of resources for the active sites, here in the driver, from an iPinMLIter.
  Core::Resource resource;
  for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++) {
    resource |= i_pins->GetTesterBusResourceItem();
  }

  // iterate slots (up to 2)
  WriteInit(hwc, reg, resource);
}

void UTL_DIGHB_PR_INITIALIZE::WriteInit(Core::HWContext &hwc, Core::Register &reg, const Core::Resource& resource)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_INITIALIZE::WriteInit()");

	// tester
	bool dmdx = ((LTXC::Core::TesterBusIf().getSystemConfiguratorName()) == "PHX");

	// for all slots (up to 2)
	for (Core::SlotRsrcIter i_slot(resource); !i_slot.atEnd(); ++i_slot)
	{
		// get all resources for slot and filter segment 0 out
		Core::Resource slot_resources(i_slot.getRsrcId());
		slot_resources &= Core::Resource(dmdx ? "PHX_DIGHB" : "DIGHB");

		// disable clock in both segments
		for (Core::SegmentRsrcIter i_segment(slot_resources); !i_segment.atEnd(); ++i_segment)
		{
			// set resource
			Core::HWContext::ResourcePusher push(hwc, *i_segment);
			unsigned segmentFirstChannel = i_segment.getFirstResourceItem().getRsrcNum() - DIGHBDRV->GetFirstResourcePerSlotMap()[i_slot.getSlotId()] + 1;
			DIGHBDRV->SetResource(reg, *i_segment, segmentFirstChannel);

			// disable clock
			DIGHBDRV->Write(reg, DDS_DEL, DDS_DEL_DEL_WE | (DELAY_DDS & DDS_DEL_DEL));
			DIGHBDRV->Write(reg, RST, RST_DSP_CLK_ENA_WE);
		}

		// setup DDS for 1st segment only
		Core::SegmentRsrcIter i_1st_segment(slot_resources);
		Core::HWContext::ResourcePusher push(hwc, *i_1st_segment);
		DIGHBDRV->SetResource(reg, *i_1st_segment, 1);
		unsigned int inst[] = {DIGHB::DAT1_10, DIGHB::DAT1_11, DIGHB::DAT1_12, DIGHB::DAT1_13, DIGHB::DAT1_14, DIGHB::DAT1_15, DIGHB::DAT1_16, DIGHB::DAT1_17, DIGHB::DAT1_18};
		for (unsigned short i = 0x10 ; i <= 0x18 ; i++)
		{
			DIGHBDRV->Write(reg, DDSDAT1, i == 0x14 ? DAT0_14 : 0x00000000);
			DIGHBDRV->Write(reg, DDSDAT0, inst[i-0x10]);
			DIGHBDRV->Write(reg, DDSINST, DDSINST_INST_WE | i);
		}
		DIGHBDRV->Write(reg, DDSSW, DDSSW_SW_WE | (0x00A & DDSSW_SW));

		// for both segments
		for (Core::SegmentRsrcIter i_segment(slot_resources); !i_segment.atEnd(); ++i_segment)
		{
			// set resource
			Core::HWContext::ResourcePusher push(hwc, *i_segment);
			unsigned segmentFirstChannel = i_segment.getFirstResourceItem().getRsrcNum() - DIGHBDRV->GetFirstResourcePerSlotMap()[i_segment.getSlotId()] + 1;
			DIGHBDRV->SetResource(reg, *i_segment, segmentFirstChannel);

			// enable clock
			DIGHBDRV->Write(reg, RST, RST_DSP_CLK_ENA_WE | RST_DSP_CLK_ENA);

			// slave
			DIGHBDRV->Write(reg, SLV, SLV_FPGASLV_WE | SLV_CH1TRG_WE);

			// global registers (under segment 1)
			if (i_segment.getRegisterBus().getName(false) == "Seg1")
			{
				// relays
				DIGHBDRV->Write(reg, REL_GBL, REL_GBL_COAX_CALAB_WE);
				DIGHBDRV->Write(reg, REL_DLY, 5 & REL_DLY_REL_DEL);
			}

			// sync
			if (dmdx)
				DIGHBDRV->Write(reg, EVENT, EVENT_START_SEL_WE | EVENT_START_EN_WE | EVENT_ARM_SEL_WE | EVENT_STOP_SEL_WE | EVENT_STOP_EN_WE);
			else
			  DIGHBDRV->Write(reg, SYNC, SYNC_STOP_WE | SYNC_START_WE | SYNC_ARM_WE);

			// relays
			DIGHBDRV->Write(reg, REL_CHN, REL_CHN_FLTR_BP_300_BYP_WE | REL_CHN_ADC_SEL_WE | REL_CHN_FLTR_BP_120_BYP_WE | REL_CHN_COAX_IFCD_WE | REL_CHN_COAX_IFAB_WE);

			// sampling
			DIGHBDRV->Write(reg, SMP_LEN, 0x00000000);
			DIGHBDRV->Write(reg, TUNE_L, 0x00000000);
			DIGHBDRV->Write(reg, TUNE_H, 0x00000000);
			DIGHBDRV->Write(reg, GLBLMODE, GLBLMODE_ADC400_WE | GLBLMODE_DEC_WE | GLBLMODE_CPLX_WE);
			DIGHBDRV->Write(reg, NUM_AVG, 0x00000000);
			DIGHBDRV->Write(reg, LOOP_CNT, 0x00000001);
			DIGHBDRV->Write(reg, UTP_TRIG, UTP_TRIG_ENA_WE | UTP_TRIG_CNT_WE);

			// adc
			DIGHBDRV->Write(reg, GLBLMODE, GLBLMODE_ADCLS_PWD_WE);
			unsigned char address[] = {0x06, 0x07, 0x08, 0x0B, 0x0C, 0x0D, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x20};
			unsigned char data[]    = {0x80, 0x00, 0x00, 0x00, 0x00, 0x6C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00};
			DIGHBDRV->Write(reg, ADCSPI_CSR, ADCSPI_CSR_GLBL_WE|ADCSPI_CSR_GLBL_OE|ADCSPI_CSR_PORT_WE|ADCSPI_CSR_PORT);
			UTLDM->QueueSystemDelay( 100e-6 );
			for (unsigned short i = 0 ; i < 17 ; i++)
			{
				DIGHBDRV->Write(reg, ADCSPI_WR, ADCSPI_WR_RD_RST|ADCSPI_WR_CS);
				UTLDM->QueueSystemDelay( 100e-6 );
				DIGHBDRV->Write(reg, ADCSPI_WR, ADCSPI_WR_RD_RST|ADCSPI_WR_CS|(0x2<<24)|(data[i]<<8)|address[i]);
				UTLDM->QueueSystemDelay( 100e-6 );
				DIGHBDRV->Write(reg, ADCSPI_WR, 0x0000);
				UTLDM->QueueSystemDelay( 100e-6 );
			}
			DIGHBDRV->Write(reg, ADCSPI_CSR, ADCSPI_CSR_GLBL_WE|ADCSPI_CSR_PORT_WE);
			UTLDM->QueueSystemDelay( 100e-6 );

			// dsp
			DIGHBDRV->Write(reg, DSPDAT_CSR, DSPDAT_CSR_DECIM_WE | DSPDAT_CSR_DDC_ENA_WE | DSPDAT_CSR_FILT_ENA_WE | DSPDAT_CSR_MEM_CMPL_WE | DSPDAT_CSR_LPRB_WE | DSPDAT_CSR_DIVBY_WE);
			DIGHBDRV->Write(reg, DSPDAT_RESEQ, DSPDAT_RESEQ_ENA_WE | DSPDAT_RESEQ_LEN_WE);
			DIGHBDRV->Write(reg, DSPDAT_ENA, DSPDAT_ENA_ENA_WE);

			// FIR
			DIGHBDRV->Write(reg, FILT_CSR, FILT_CSR_ENA_WE);

			// paxac+
			DIGHBDRV->Write(reg, HBDIG_P2, HBDIG_P2_HBP_WE | HBDIG_P2_HBP);

			// for both resources
			unsigned short channel = 1;
			for (Core::RsrcItemIter i_resource(*i_segment); !i_resource.atEnd(); ++i_resource, channel++)
			{
                unsigned resourceFirstChannel = i_resource.getFirstResourceItem().getRsrcNum() - DIGHBDRV->GetFirstResourcePerSlotMap()[i_resource.getSlotId()] + 1;
				// set resource
				DIGHBDRV->SetResource(reg, *i_resource, resourceFirstChannel);

				// sampling address
				DIGHBDRV->Write(reg, SMP_ADR, (channel-1)*MAX_SAMPLES & SMP_ADR_ADR);
			}
		}
	}

	// initialize cache
	DIGHBDRV->InitializeEntirePropertyCache();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_PREPARE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_PREPARE::Write(const utl_IPinML& pins, const int& value)
{
	TraceLog("PREPARE::Write() - ENTER");
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_PREPARE::Write()");

	// tester
	bool dmdx = ((LTXC::Core::TesterBusIf().getSystemConfiguratorName()) == "PHX");

	// converter rate map
	std::map<unsigned short, double> converter_rates;

	// get register object
	Core::HWContext& hwc = Core::HWContext::getCurrentThreadHWContext();
	Core::Register& reg(hwc.getRegister());
	
	auto & firstResourcePerSlot = DIGHBDRV->GetFirstResourcePerSlotMap();

	// for each waveform
	bool redundant = false;
	bool is_ls = true;
	UTL_CONST_WAVEFORM_ITERATOR i_waveform;
	UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(UTLWM->GetFirstSelectedWaveform(i_waveform));
	while (waveform)
	{
		// get pin info
		utl_IPinML wave_pins = UTL_GetInternalPinML(waveform->GetSelectedPins());
		unsigned short num_pins = wave_pins.GetNumPins();

		// check for DIGHB waveforms
		utl_HWAttr attr = wave_pins.GetHWTypes();
		if (attr.Contains(DIGHBDRV->GetHardwareType()))
		{
			// for each pin in the waveform
			for (utl_IPinMLIter i_pins = wave_pins.Begin(); !i_pins.End(); i_pins++)
			{
				// get pin info
				const utl_PinSRec& pin = *i_pins;
				DIGHBDRV->SetResource(reg, pin.GetTesterBusResourceItem(), pin.GetBoardChannel());

				SITE site = pin.GetSite();
				unsigned short instance = pin.GetInstance();
				unsigned short slot = pin.GetBoardSlot();

				// stop (if running)
				DIGHBDRV->Write(reg, CPU, CPU_TRG_WE | (0x02 & CPU_TRG));

				// utp averages
				unsigned long averages = waveform->GetUTPAverages()[site];
				DIGHBDRV->Write(reg, NUM_AVG, (averages - 1) & NUM_AVG_DAT);
				DIGHBUTPAverages->SetCache(instance, averages);
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  AVERAGES=%d", averages);

				// all redundant but averages
				if (waveform->GetRedundantButAverages())
				{
					// update utp averages divider and precision
					DIGHBDRV->Write(reg, DSPDAT_CSR, DSPDAT_CSR_LPRB_WE  | (DIGHBLowPrecisionMode->GetCache(instance) ? DSPDAT_CSR_LPRB : 0) |
					                                 DSPDAT_CSR_DIVBY_WE | ((averages-1) & DSPDAT_CSR_DIVBY));

					// clear mask
					waveform->SetRedundantButAverages(false);
					redundant = true;
				}

				// no redundancy
				else
				{
				// samples
				bool ddc = DIGHBDownconversionStatus->GetCache(instance);
				unsigned int samples = waveform->GetPoints()[site];
				DIGHBDRV->Write(reg, SMP_LEN, ((samples >= 16 ? samples : 16) * (ddc ? 2 : 1)) & SMP_LEN_LEN);
				DIGHBPoints->SetCache(instance, samples);
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  SAMPLES=%d", samples);

				// loop count
				unsigned int loops = waveform->GetLoopCount()[site];
				loops = (loops ? loops : 1);
				DIGHBDRV->Write(reg, LOOP_CNT, loops & LOOP_CNT_CNT);
				DIGHBLoopCount->SetCache(instance, loops);
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  LOOPS=%d", loops);

				// sample rate
				double sample_rate = waveform->GetSampleRate()[site];
				DIGHBSampleRate->SetCache(instance, sample_rate);
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  SAMPLE RATE=%13.3f", sample_rate);

				// PAXAC+ compatibility
				DIGHBDRV->Write(reg, HBDIG_P2, HBDIG_P2_HBP_WE | HBDIG_P2_HBP);

				// decimation ratio
				unsigned short decimation_ratio = 1;
				unsigned short decimation_stages = 0;
 				if (waveform->GetDecimationRatio() != UTL_VOID)
				{
					decimation_ratio = waveform->GetDecimationRatio()[site];
					decimation_stages = floor(log10(decimation_ratio) / log10(2.0));
				}
				else if (sample_rate <= MIN_CONVERTER_RATE)
				{
					decimation_stages = floor(log10(MIN_CONVERTER_RATE * 2.0 / sample_rate) / log10(2.0));
					decimation_ratio = pow(2, decimation_stages);
				}
				DIGHBDRV->Write(reg, GLBLMODE, GLBLMODE_DEC_WE | ((decimation_stages << GLBLMODE_DEC_OFFSET) & GLBLMODE_DEC));
				DIGHBDecimationRatio->SetCache(instance, decimation_ratio);
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  DECIMATION: RATIO=%d STAGES=%d", decimation_ratio, decimation_stages);

				// envelope power accumulation
				if (!DIGHBEnvelopePowerSet->GetCache(instance))
				{
					DIGHBEnvelopePowerWindow->SetCache(instance, samples);
					DIGHBEnvelopePowerHold->SetCache(instance, 0);
					DIGHBEnvelopePowerRatio->SetCache(instance, 1);
				}
				DIGHBEnvelopePowerSet->SetCache(instance, false);
				unsigned int envelope_power_window = DIGHBEnvelopePowerWindow->GetCache(instance);
				unsigned int envelope_power_hold = DIGHBEnvelopePowerHold->GetCache(instance);
				unsigned int envelope_power_ratio = DIGHBEnvelopePowerRatio->GetCache(instance);
				unsigned int envelope_power_stages = decimation_stages + floor(log10(envelope_power_ratio) / log10(2.0));
				DIGHBDRV->Write(reg, PWRWIN, envelope_power_window);
				DIGHBDRV->Write(reg, PWRHLD, envelope_power_hold);
				DIGHBDRV->Write(reg, GLBLMODE, GLBLMODE_DEC_PWR_WE | ((envelope_power_stages << GLBLMODE_DEC_PWR_OFFSET) & GLBLMODE_DEC_PWR));
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  ENVELOPE POWER: WINDOW:%d HOLD:%d STAGES:%d", envelope_power_window, envelope_power_hold, envelope_power_stages);

				// filter
				double filter_frequency = waveform->GetFilterFrequency()[site];
				DSP_FILTER_TYPE filter = waveform->GetFilter();
				if (filter == DSP_FILTER_BANDPASS && filter_frequency == FILTER_2_FREQUENCY)
					DIGHBDRV->Write(reg, REL_CHN, REL_CHN_FLTR_BP_300_BYP_WE | REL_CHN_FLTR_BP_300_IN | REL_CHN_FLTR_BP_300_OUT | REL_CHN_FLTR_BP_120_BYP_WE);
				else if (filter == DSP_FILTER_BANDPASS && filter_frequency == FILTER_1_FREQUENCY)
					DIGHBDRV->Write(reg, REL_CHN, REL_CHN_FLTR_BP_300_BYP_WE | REL_CHN_FLTR_BP_120_BYP_WE | REL_CHN_FLTR_BP_120_IN | REL_CHN_FLTR_BP_120_OUT);
				else
					DIGHBDRV->Write(reg, REL_CHN, REL_CHN_FLTR_BP_300_BYP_WE | REL_CHN_FLTR_BYP_OUT | REL_CHN_FLTR_BP_120_BYP_WE | REL_CHN_FLTR_BYP_IN);
				DIGHBFilter->SetCache(instance, filter);
				DIGHBFilterFrequency->SetCache(instance, filter_frequency);
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  FILTER=%f (%d)", filter_frequency, filter);

				// undersamling
				unsigned int modulo = 1;
				unsigned int undersampling_factor = ((int)(((int)((sample_rate - 1e-6) / DIGHB::MAX_CONVERTER_RATE) + 1) / 2) * 2 + 1);

				// converter rate
				double converter_rate = sample_rate * decimation_ratio / undersampling_factor;
				if (converter_rates.find(slot) == converter_rates.end())
					converter_rates[slot] = converter_rate;
				else if (converter_rate != converter_rates[slot])
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ADC is required to run at same rate on all channels in a board", site, "Property", GetName(), "Sample Clock (1)",
													FloatS(converter_rates[slot]), "Sample Clock (2)", FloatS(converter_rate), __FILE__, __LINE__);
					return;
				}
				DSP_CONVERTER_SELECTION adc_selection = DIGHBConverterSelection->GetCache(instance);
				if (adc_selection != DSP_CONVERTER_AUTO)
					is_ls = (adc_selection == DSP_CONVERTER_LOW_SPEED);
				else
					is_ls = (converter_rate <= SWITCH_CONVERTER_RATE);
				DIGHBDRV->Write(reg, REL_CHN, REL_CHN_ADC_SEL_WE | (is_ls ? REL_CHN_ADC_250 : REL_CHN_ADC_400));
				DIGHBDRV->Write(reg, GLBLMODE, GLBLMODE_ADC400_WE | (is_ls ? 0x0000 : GLBLMODE_ADC400));
				DIGHBConverterRate->SetCache(instance, converter_rate);
				DIGHBConverterSelection->SetCache(instance, DSP_CONVERTER_AUTO);
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  ADC: RATE=%13.3f UNDERSAMPLING=%d TYPE=%s", converter_rate, undersampling_factor, is_ls ? "LO" : "HI");

				// utp sync
				if (DIGHBEnableUTPSync->GetCache(instance))
					DIGHBDRV->Write(reg, UTP_TRIG, UTP_TRIG_ENA_WE | UTP_TRIG_ENA | UTP_TRIG_CNT_WE | ((samples * decimation_ratio * (ddc ? 2 : 1)) & UTP_TRIG_CNT));
				else
					DIGHBDRV->Write(reg, UTP_TRIG, UTP_TRIG_ENA_WE);
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  UTP SYNC %s cnt %d", DIGHBEnableUTPSync->GetCache(instance) ? "ENABLED" : "DISABLED", ((samples * decimation_ratio * (ddc ? 2 : 1)) & UTP_TRIG_CNT));

				// ddc tunning word
				if (ddc)
				{
					unsigned long long tw = static_cast<unsigned long long>(static_cast<long long>(floor((DIGHBCarrier->GetCache(instance) - DIGHBIF->GetCache(instance)) * (double)(1LL << 48) /
																														DIGHBConverterRate->GetCache(instance) + 0.5))) % (1LL << 48);
					DIGHBDRV->Write(reg, TUNE_H, (tw >> 32) & TUNE_H_DATH);
					DIGHBDRV->Write(reg, TUNE_L, tw & TUNE_L_DATL);
					if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  DOWN CONVERSION: CARRIER=%f IF=%f TW=%016llX", DIGHBCarrier->GetCache(instance), DIGHBIF->GetCache(instance), tw);
				}

				// envelope trigger
				bool envelope_trigger = (DIGHBTriggerStatusEnvelope->GetCache(instance) == CONNECT_ON);
				if (envelope_trigger)
				{
					unsigned int envelope_window = DIGHBEnvelopeTriggerFilter->GetCache(instance) * (sample_rate / envelope_power_ratio);
					unsigned int envelope_threshold = ((pow(10, DIGHBEnvelopeTriggerThreshold->GetCache(instance) / 10.0) / 20.0) * 2.0) * 0x100000 * envelope_window;
					DIGHBDRV->Write(reg, THRESHOLD1, envelope_threshold);
					DIGHBDRV->Write(reg, THRESHOLD2, envelope_threshold);
					DIGHBDRV->Write(reg, RSSI, RSSI_POSEDG_WE | (((DIGHBEnvelopeTriggerEdge->GetCache(instance) == DSP_TRIGGER_RISING ? 0x0001 : 0x0000) << RSSI_POSEDG_OFFSET) & RSSI_POSEDG) |
																		 RSSI_WIN2_WE   | (((envelope_window-1) << RSSI_WIN2_OFFSET) & RSSI_WIN2) |
																		 RSSI_WIN1_WE   | (((envelope_window-1) << RSSI_WIN1_OFFSET) & RSSI_WIN1) );
					if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  ENVELOPE TRIGGER: THRESHOLD=%08X WINDOW=%d", envelope_threshold, envelope_window);
				}
				DIGHBDRV->Write(reg, CPU, CPU_START_TRG_WE | (((envelope_trigger ? 0x0001 : 0x0000) << CPU_START_TRG_OFFSET) & CPU_START_TRG));

				// low precision mode (and clear readback features)
				DIGHBDRV->Write(reg, DSPDAT_CSR, DSPDAT_CSR_DECIM_WE     | DSPDAT_CSR_DDC_ENA_WE | DSPDAT_CSR_FILT_ENA_WE |
				                                 DSPDAT_CSR_MEM_CMPL_WE  | (ddc ? DSPDAT_CSR_MEM_CMPL : 0) |
				                                 DSPDAT_CSR_LPRB_WE      | (DIGHBLowPrecisionMode->GetCache(instance) ? DSPDAT_CSR_LPRB : 0) |
				                                 DSPDAT_CSR_DIVBY_WE     | ((averages-1) & DSPDAT_CSR_DIVBY));
				}

				// mark wave as prepared
				waveform->SetStatus((*i_pins).GetPgid(), site, UTL_WAVEFORM_STATUS_PREPARED);

				// cache waveform name
				DIGHBSelectedPatternName->SetCache(instance, waveform->GetName());
			}
		}
		// next waveform
		waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(UTLWM->GetNextSelectedWaveform(i_waveform));
	}

	// program dds
	if (!redundant)
	{
	TraceLog("ProgramDDS - ENTER");
	for (std::map<unsigned short, double>::iterator i_map = converter_rates.begin(); i_map != converter_rates.end(); ++i_map)
	{
		// get slot and converter rate from map
		unsigned short slot = (*i_map).first;
		double converter_rate = (*i_map).second;

		// reset DSP domain
		Core::Resource slot_resources(std::string("Slot") + boost::lexical_cast<std::string>(slot));
		for (Core::SegmentRsrcIter i_segment(slot_resources); !i_segment.atEnd(); ++i_segment)
		{
            unsigned segmentFirstChannel = i_segment.getFirstResourceItem().getRsrcNum() - firstResourcePerSlot[slot] + 1;
				
			DIGHBDRV->SetResource(reg, *i_segment, segmentFirstChannel);
			DIGHBDRV->Write(reg, RST, RST_DSP_CLK_ENA_WE);
		}
		Core::Resource segment_resources(dmdx ? "PHX_DIGHB_SEG1" : "DIGHB_SEG1");
		segment_resources &= slot_resources;
		DIGHBDRV->SetResource(reg, segment_resources, 1 /*first channel of seg1*/);
		DIGHBDRV->Read(reg, STAT);

		// disable DDS multipliers/filters
		DIGHBDRV->Write(reg, DDSSW, DDSSW_SW_WE | 0x100);

		// power down / wake-up ADCs
		for (Core::SegmentRsrcIter i_segment(slot_resources); !i_segment.atEnd(); ++i_segment)
		{
            unsigned segmentFirstChannel = i_segment.getFirstResourceItem().getRsrcNum() - firstResourcePerSlot[slot] + 1;
			
			DIGHBDRV->SetResource(reg, *i_segment, segmentFirstChannel);
			if (is_ls)
			{
				Core::Register& reg2(hwc.getRegister());
				for (Core::RsrcItemIter i_resource(*i_segment); !i_resource.atEnd(); ++i_resource)
				{
                    unsigned resourceChannel = i_resource.getFirstResourceItem().getRsrcNum() - firstResourcePerSlot[slot] + 1;
					
					DIGHBDRV->SetResource(reg2, *i_resource, resourceChannel);
					DIGHBDRV->Write(reg2, ADCHSCSR, ADCHSCSR_RST_WE | ADCHSCSR_RST);
				}
			}
			else
				DIGHBDRV->Write(reg, GLBLMODE, GLBLMODE_ADCLS_PWD_WE | GLBLMODE_ADCLS_PWD);
		}
		for (Core::SegmentRsrcIter i_segment(slot_resources); !i_segment.atEnd(); ++i_segment)
		{
            unsigned segmentFirstChannel = i_segment.getFirstResourceItem().getRsrcNum() - firstResourcePerSlot[slot] + 1;
			
			DIGHBDRV->SetResource(reg, *i_segment, segmentFirstChannel);
			if (is_ls)
				DIGHBDRV->Write(reg, GLBLMODE, GLBLMODE_ADCLS_PWD_WE);
			else
			{
				Core::Register& reg2(hwc.getRegister());
				for (Core::RsrcItemIter i_resource(*i_segment); !i_resource.atEnd(); ++i_resource)
				{
				    unsigned resourceChannel = i_resource.getFirstResourceItem().getRsrcNum() - firstResourcePerSlot[slot] + 1;
					DIGHBDRV->SetResource(reg2, *i_resource, resourceChannel);
					DIGHBDRV->Write(reg2, ADCHSCSR, ADCHSCSR_RST_WE);
				}
			}
		}

		// program DDS tunning word
		double dds_frequency = converter_rate / (converter_rate <= 230e6 ? 1 : 2);
		unsigned long long tw = static_cast<unsigned long long>(static_cast<long long>((dds_frequency * (double)(1LL << 18))));
		DIGHBDRV->SetResource(reg, segment_resources, 1 /*first channel of seg1*/);
		DIGHBDRV->Write(reg, DDSDAT0, tw & (unsigned long long)0xFFFFFFFF);
		DIGHBDRV->Write(reg, DDSDAT1, (tw >> 32) & (unsigned long long)0xFFFFFFFF);
		DIGHBDRV->Write(reg, DDSINST, DDSINST_INST_WE | 0x14);
		if (DIGHBDBG)
			DIGHBDRV->Debug(DEBUG_TRACE, "  DDS=%13.3f (%016llX)", dds_frequency, tw);

		// program DDS multipliers (x2) and filters (300MHz)
		unsigned int multipliers[] = { 0x00A, 0x029, 0x019 };
		short index = (converter_rate <= 230e6 ? 0 : (converter_rate <= 300e6 ? 1 : 2));
		DIGHBDRV->Write(reg, DDSSW, DDSSW_SW_WE | (multipliers[index] & DDSSW_SW));
		if (DIGHBDBG)
			DIGHBDRV->Debug(DEBUG_TRACE, "  MUL=%d", index);

		// check DDS busy
		if (!DIGHBDRV->GetPropertyManager()->GetSimulation())
		{
			timespec t0, t1;
			clock_gettime(CLOCK_REALTIME, &t0);
			bool busy = true;
			double diff = 0.0;
			do
			{
				busy = DIGHBDRV->Read(reg, STAT) & STAT_DDS_BUSY;
				if (busy)
				{
					clock_gettime(CLOCK_REALTIME, &t1);
					diff = (t1.tv_sec * 1e9 + t1.tv_nsec) - (t0.tv_sec * 1e9 + t0.tv_nsec);
				}
			}
			while (busy && diff < 5e9);
			if (busy)
			{
				UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "DDS busy", DIGHBDRV->GetHardwareType(), "Property", GetName(), __FILE__, __LINE__);
				return;
			}
		}

		// check ADC PLL locked (max 100us)
		if (!DIGHBDRV->GetPropertyManager()->GetSimulation())
		{
			timespec t0, t1;
			clock_gettime(CLOCK_REALTIME, &t0);
			t1 = t0;
			while ((DIGHBDRV->Read(reg, STAT) & (is_ls ? STAT_LOCK_LS_ERR : STAT_LOCK_HS_ERR)) && (((t1.tv_sec * 1e9 + t1.tv_nsec) - (t0.tv_sec * 1e9 + t0.tv_nsec)) < 5e9))
				clock_gettime(CLOCK_REALTIME, &t1);
			if ((((t1.tv_sec * 1e9 + t1.tv_nsec) - (t0.tv_sec * 1e9 + t0.tv_nsec)) >= 5e9))
			{
				UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "ADC LS lock error", DIGHBDRV->GetHardwareType(), "Property", GetName(), __FILE__, __LINE__);
				return;
			}

			// enable DSP clocks
			for (Core::SegmentRsrcIter i_segment(slot_resources); !i_segment.atEnd(); ++i_segment)
			{
                unsigned segmentFirstChannel = i_segment.getFirstResourceItem().getRsrcNum() - firstResourcePerSlot[slot] + 1;
				DIGHBDRV->SetResource(reg, *i_segment, segmentFirstChannel);
				DIGHBDRV->Write(reg, RST, RST_DSP_CLK_ENA_WE | RST_DSP_CLK_ENA);
			}
			DIGHBDRV->SetResource(reg, segment_resources, 1 /*first channel of seg1*/);
			DIGHBDRV->Read(reg, STAT);
		}
	}
	TraceLog("ProgramDDS - EXIT");
	}
	TraceLog("PREPARE::Write() - EXIT");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_REGISTER (DIAG)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_REGISTER::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_REGISTER::Write()");

	// get reference to struct
	UTL_DSP_REGISTER_STRUCT& st = (UTL_DSP_REGISTER_STRUCT&)value;

	// tester
	bool dmdx = ((LTXC::Core::TesterBusIf().getSystemConfiguratorName()) == "PHX");

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// resource
	// DSP pins used from RF are siteless so cannot use pins.GetFilteredTesterBusResource().
	// It returns all of the DIGHB resources mapped to the RF pin regardless of which sites are enabled/disabled.
	// Need to build up the collection of resources for the active sites, here in the driver, from an iPinMLIter.
	Core::Resource resource;
	utl_IPinMLIter i_pins; 
	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++) {
		resource |= i_pins->GetTesterBusResourceItem();
	}

	// write task
	if (st.Task == UTL_DSP_REGISTER_WRITE_TASK)
	{
		if (st.Address >= 0x00E0)
			for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
			{
				DIGHBDRV->SetResource(reg, (*i_pins).GetTesterBusResourceItem(), (*i_pins).GetBoardChannel());
				DIGHBDRV->Write(reg, st.Address, st.Value);
			}
		else
		{
			for (Core::SlotRsrcIter i_slot(resource); !i_slot.atEnd(); ++i_slot)
			{
				DIGHBDRV->Write(reg, st.Address, st.Value);
			}
		}
	}

	// read task
	else if (st.Task == UTL_DSP_REGISTER_READ_TASK)
	{
		if (st.Address >= 0x00E0)
			for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
			{
				DIGHBDRV->SetResource(reg, (*i_pins).GetTesterBusResourceItem(), (*i_pins).GetBoardChannel());
				st.Value = DIGHBDRV->Read(reg, st.Address);
			}
		else
  		{
  			reg.setRegisterBus(resource.getFirstResourceItem().getInstrument().getRegisterBusByName("CPLD"));
  			st.Value = DIGHBDRV->Read(reg, st.Address);
  		}
	}

	// dump
	else if (st.Task == UTL_DSP_REGISTER_DUMP_TASK)
	{
		struct REG
		{
			unsigned short address;
			unsigned int mask;
		};

		REG reg_cpld[] =
		{
			// module SpiIP
			{ HBDCPLD::STATUS,			HBDCPLD::STATUS_CAGEID | HBDCPLD::STATUS_SLOTID																										},
			{ HBDCPLD::FPGA_REV,		HBDCPLD::FPGA_REV_MAJOR | HBDCPLD::FPGA_REV_MINOR | HBDCPLD::FPGA_REV_REV													},
			{ HBDCPLD::SBUS_LFSR,		HBDCPLD::SBUS_LFSR_SEED																																						},
			{ HBDCPLD::FPGA_DIAG,		HBDCPLD::FPGA_DIAG_B1 | HBDCPLD::FPGA_DIAG_N1 | HBDCPLD::FPGA_DIAG_N0															},
			{ HBDCPLD::RSRC_MSK_P,	HBDCPLD::RSRC_MSK_P_MAXR | HBDCPLD::RSRC_MSK_P_SBUS_LFSR_ERR																			},
			// module REG
			{ HBDCPLD::SYN_INT_RCV,	HBDCPLD::SYN_INT_RCV_SEL																																					},
			{ HBDCPLD::SYN_EXT_RCV,	HBDCPLD::SYN_EXT_RCV_SEL																																					},
			{ HBDCPLD::START_SEL,		HBDCPLD::START_SEL_CH3 | HBDCPLD::START_SEL_CH2 | HBDCPLD::START_SEL_CH1 | HBDCPLD::START_SEL_CH0	},
			{ HBDCPLD::ARM_SEL,			HBDCPLD::ARM_SEL_CH3 | HBDCPLD::ARM_SEL_CH2 | HBDCPLD::ARM_SEL_CH1 | HBDCPLD::ARM_SEL_CH0					},
			{ HBDCPLD::STOP_SEL,		HBDCPLD::STOP_SEL_CH3 | HBDCPLD::STOP_SEL_CH2 | HBDCPLD::STOP_SEL_CH1 | HBDCPLD::STOP_SEL_CH0			},
		};
		unsigned short num_regs_cpld = sizeof(reg_cpld) / sizeof (REG);

		// register masks
		using namespace LTXC::HBDIG::SEG1::HBDIG;
		const unsigned long OVERRANGE_MASK		= STAT_OVR1 | STAT_OVR0;
		const unsigned long ERR_MASK					= STAT_LOCK_LS_ERR | STAT_LOCK_HS_ERR | STAT_MEM_OU | STAT_BIST_ER | STAT_CPU_ERR | STAT_LOCK_ERR;
		const unsigned long CAPTURE_MASK			= STAT_CPUEMPTY_N | STAT_UTPEMPTY_N | STAT_STRT1 | STAT_STRT0 | STAT_DSP1_CUR | STAT_DSP0_CUR;
		const unsigned long BUSY_MASK					= STAT_DDS_BUSY | STAT_BIST_BUSY | STAT_REL_BUSY | STAT_DDS_BUSY;
		const unsigned long CPU_MASK					= MEM_CSR_CCEMP_N | MEM_CSR_CCUND | MEM_CSR_CCOVF | MEM_CSR_CREMP_N | MEM_CSR_CRUND | MEM_CSR_CROVF;
		const unsigned long UTP_C_MASK				= MEM_CSR_CFEMP_N | MEM_CSR_CFUND | MEM_CSR_CFOVF;
		const unsigned long UTP_W_MASK				= MEM_CSR_WFEMP_N | MEM_CSR_WFUND | MEM_CSR_WFOVF;
		const unsigned long UTP_R_MASK				= MEM_CSR_RFEMP_N | MEM_CSR_RFUND | MEM_CSR_RFOVF;
		const unsigned long UTP_A_MASK				= MEM_CSR_AFEMP_N | MEM_CSR_AFUND | MEM_CSR_AFOVF;
		const unsigned long COAX_IFAB_MASK		= REL_CHN_COAX_IFAB_COM | REL_CHN_COAX_IFB | REL_CHN_COAX_IFA;
		const unsigned long COAX_IFCD_MASK		= REL_CHN_COAX_CD_COM | REL_CHN_COAX_IFD | REL_CHN_COAX_IFC;
		const unsigned long FLTR_BP_120_MASK	= REL_CHN_FLTR_BP_120_OUT | REL_CHN_FLTR_BP_120_IN | REL_CHN_FLTR_BYP_IN;
		const unsigned long ADC_SEL_MASK			= REL_CHN_ADC_400 | REL_CHN_ADC_250;
		const unsigned long FLTR_BP_300_MASK	= REL_CHN_FLTR_BP_300_OUT | REL_CHN_FLTR_BP_300_IN | REL_CHN_FLTR_BYP_OUT;
		const unsigned long REL_CHN_MASK			= FLTR_BP_300_MASK | ADC_SEL_MASK | FLTR_BP_120_MASK | COAX_IFCD_MASK | COAX_IFAB_MASK;

		REG reg_board[] =
		{
			// page 1
			{ STAT,						OVERRANGE_MASK | ERR_MASK | CAPTURE_MASK | BUSY_MASK	},
			{ RST,						RST_DSP_CLK_ENA																				},
			{ SLV,						SLV_FPGASLV | SLV_CH1TRG															},
			// page 2
			{ DDSCSR, 				DDSCSR_BSYM																						},
			{ DDSINST,				DDSINST_RW | DDSINST_INST															},
			{ DDSDAT0,				DDSDAT0_DAT																						},
			{ DDSDAT1,				DDSDAT1_DAT																						},
			{ DDSSW,					DDSSW_SW																							},
			{ DDS_DEL,				DDS_DEL_DEL																						},
		};
		unsigned short num_regs_board = sizeof(reg_board) / sizeof (REG);

		REG reg_resource[] =
		{
			//address					mask
			// page 3
			{ REL_CSR,				REL_CSR_BSY_CHN | REL_CSR_BSY_GBL																																																											},
			{ REL_CHN,				REL_CHN_MASK																																																																					},
			{ REL_GBL,				REL_GBL_COAX_CAL_COM | REL_GBL_COAX_CALB | REL_GBL_COAX_CALA																																													},
			{ REL_DLY,				REL_DLY_REL_DEL																																																																				},
			// page 4
			{ MEM_CSR,				CPU_MASK | UTP_C_MASK | UTP_W_MASK | UTP_R_MASK | UTP_A_MASK																																													},
			{ MEMDAT_P,				MEMDAT_P_ADR																																																																					},
			{ MEMDAT,  				MEMDAT_DAT																																																																						},
			{ MEM_DBG,  			MEM_DBG_ARB_SM | MEM_DBG_UTP_SM																																																												},
			{ DDR_BIST_CSR,		DDR_BIST_CSR_EDAT_PTR | DDR_BIST_CSR_ERR | DDR_BIST_CSR_DAT_SEL | DDR_BIST_CSR_START																																	},
			{ DDR_BIST_DPTH,	DDR_BIST_DPTH_DEPTH																																																																		},
			{ DDR_BIST_EADR,	DDR_BIST_EADR_ADDR																																																																		},
			{ DDR_BIST_EDAT,	DDR_BIST_EDAT_BITS																																																																		},
			{ DSPDAT_CSR,			DSPDAT_CSR_DECIM | DSPDAT_CSR_DDC_ENA | DSPDAT_CSR_FILT_ENA | DSPDAT_CSR_MEM_CMPL | DSPDAT_CSR_LPRB | DSPDAT_CSR_DIVBY                                },
			{ DSPDAT_LEN,			DSPDAT_LEN_LEN																																																																				},
			{ DSPDAT_RESEQ,		DSPDAT_RESEQ_ENA | DSPDAT_RESEQ_LEN																																																										},
			{ DSPDAT_ENA,			DSPDAT_ENA_ENA																																																																				},
			{ DSPDAT_P,				DSPDAT_P_ADR																																																																					},
			// page 5
			{ DSP_CSR,				DSP_CSR_CUR | DSP_CSR_STRT | DSP_CSR_OVR																																																							},
			{ DSP_DBG,				DSP_DBG_ADC_SM																																																																				},
			{ SYNC,						SYNC_STOP | SYNC_START | SYNC_ARM																																																											},
			{ CPU,		 				CPU_START_TRG																																																																					},
			{ SMP_LEN, 				SMP_LEN_LEN																																																																						},
			{ SMP_ADR,				SMP_ADR_ADR																																																																						},
			{ LOOP_CNT,				LOOP_CNT_CNT																																																																					},
			{ NUM_AVG,				NUM_AVG_DAT																																																																						},
			{ TUNE_L,					TUNE_L_DATL																																																																						},
			{ TUNE_H,					TUNE_H_DATH																																																																						},
			{ UTP_TRIG,				UTP_TRIG_ENA | UTP_TRIG_CNT																																																														},
			{ GLBLMODE,				GLBLMODE_PRND_UTP_OFF | GLBLMODE_PRND_DEYE_OFF | GLBLMODE_DEC_PWR | GLBLMODE_ADCLS_PWD | GLBLMODE_ADC400 | GLBLMODE_DEC | GLBLMODE_CPLX								},
			{ ADCSPI_CSR,			ADCSPI_CSR_SM | ADCSPI_CSR_RD_PTR | ADCSPI_CSR_RD_ERR | ADCSPI_CSR_WR_ERR | ADCSPI_CSR_MODE | ADCSPI_CSR_GLBL_OE | ADCSPI_CSR_PORT | ADCSPI_CSR_SPEED	},
			{ ADCHSCSR,				ADCHSCSR_RST																																																																					},
			{ ADCTAP,					ADCTAP_LSTAP | ADCTAP_HSTAP																																																														},
			{ THRESHOLD1,			THRESHOLD1_VAL																																																																				},
			{ THRESHOLD2,			THRESHOLD2_VAL																																																																				},
			{ RSSI,						RSSI_POSEDG | RSSI_WIN2 | RSSI_WIN1																																																										},
			{ PWRHLD,					PWRHLD_VAL																																																																						},
			{ PWRWIN,					PWRWIN_VAL																																																																						},
			{ PWRDAT_P,				PWRDAT_P_ADR																																																																					},
			{ PWRDAT,					PWRDAT_DAT																																																																						},
			{ FILT_CSR,				FILT_CSR_BSY | FILT_CSR_DIRTY | FILT_CSR_ENA																																																					},
			{ FILT_P,					FILT_P_TAP																																																																						},
			{ FILT,						FILT_COEF																																																																							},
			{ TRG_ANEG,				TRG_ANEG_ACT																																																																					},
			{ TRG_APOS,				TRG_APOS_ACT																																																																					},
			{ TRG_NEG,				TRG_NEG_NEG																																																																						},
			{ TRG_POS,				TRG_POS_POS																																																																						},
			{ HBDIG_P2,				HBDIG_P2_HBP																																																																					},
		};
		unsigned short num_regs_resource = sizeof(reg_resource) / sizeof (REG);

		char binary[40];
		printf("-------------------------------------------------------\n");
		printf("                3322 2222 2222 1111 1111 1100 0000 0000\n");
		printf("                1098 7654 3210 9876 5432 1098 7654 3210\n");
		printf("-------------------------------------------------------\n");

		// get hardware context, register and resource objects
		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
		Core::Register &reg(hwc.getRegister());
		for (Core::SlotRsrcIter i_slot(resource); !i_slot.atEnd(); ++i_slot)
		{
			Core::Resource slot_resources(i_slot.getRsrcId());
			slot_resources &= Core::Resource(dmdx ? "PHX_DIGHB" : "DIGHB");
			if (!dmdx)
			{
        reg.setRegisterBus(slot_resources.getFirstResourceItem().getInstrument().getRegisterBusByName("CPLD"));
        for (short index = 0 ; index < num_regs_cpld ; index++)
        {
          unsigned int result = reg.read(reg_cpld[index].address);
          Binary(result, reg_cpld[index].mask, binary);
          printf("%04X - %08X %s\n", reg_cpld[index].address, result, binary); // 32_to_64_porting
        }
      }
      Core::SegmentRsrcIter i_segment(slot_resources);
			Core::HWContext::ResourcePusher push(hwc, *i_segment);
			
			unsigned segmentFirstChannel = i_segment.getFirstResourceItem().getRsrcNum() - DIGHBDRV->GetFirstResourcePerSlotMap()[i_segment.getSlotId()] + 1;
			
			DIGHBDRV->SetResource(reg, *i_segment, segmentFirstChannel);
			for (short index = 0 ; index < num_regs_board ; index++)
			{
				unsigned int result = reg.read(reg_board[index].address);
				Binary(result, reg_board[index].mask, binary);
				printf("%04X - %08X %s\n", reg_board[index].address, result, binary);	// 32_to_64_porting
			}
			for (short index = 0 ; index < num_regs_resource ; index++)
			{
				printf("%04X ", reg_resource[index].address);
				unsigned char chan = 1;
				for (Core::SegmentRsrcIter i_segment(slot_resources); !i_segment.atEnd(); ++i_segment)
				{
					Core::HWContext::ResourcePusher push(hwc, *i_segment);
					unsigned segmentFirstChannel = i_segment.getFirstResourceItem().getRsrcNum() - DIGHBDRV->GetFirstResourcePerSlotMap()[i_segment.getSlotId()] + 1;
					
					DIGHBDRV->SetResource(reg, *i_segment, segmentFirstChannel);
					for (Core::RsrcItemIter i_resource(*i_segment); !i_resource.atEnd(); ++i_resource, chan++)
					{
                        unsigned resourceChannel = i_resource.getFirstResourceItem().getRsrcNum() - DIGHBDRV->GetFirstResourcePerSlotMap()[i_resource.getSlotId()] + 1;
				
						DIGHBDRV->SetResource(reg, *i_resource, resourceChannel);
						unsigned int result = reg.read(reg_resource[index].address);
						Binary(result, reg_resource[index].mask, binary);
						if (chan > 1)
							printf("     ");
						printf("%d %08X %s\n", chan, result, binary);	// 32_to_64_porting
					}
				}
			}
		}
		printf("-------------------------------------------------------\n");
	}

	// dump dds
	else if (st.Task == UTL_DSP_REGISTER_DUMP_DDS_TASK)
	{
		printf("-------------------------------------------------------\n");
		// get hardware context, register and resource objects
		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
		Core::Register &reg(hwc.getRegister());
		for (Core::SlotRsrcIter i_slot(resource); !i_slot.atEnd(); ++i_slot)
		{
			Core::Resource slot_resources(i_slot.getRsrcId());
			slot_resources &= Core::Resource(dmdx ? "PHX_DIGHB" : "DIGHB");
			Core::SegmentRsrcIter i_segment(slot_resources);
			Core::HWContext::ResourcePusher push(hwc, *i_segment);
            unsigned segmentFirstChannel = i_segment.getFirstResourceItem().getRsrcNum() - DIGHBDRV->GetFirstResourcePerSlotMap()[i_segment.getSlotId()] + 1;
					
			DIGHBDRV->SetResource(reg, *i_segment, segmentFirstChannel);
			for (unsigned short data = 0x10 ; data <= 0x18 ; data++)
			{
				reg.write(DDSINST, DDSINST_INST_WE|DDSINST_RW|data);
				unsigned int d0 = reg.read(DDSDAT0);
				unsigned int d1 = reg.read(DDSDAT1);
				printf("%02X - %04X-%04X-%04X-%04X\n", data, (d1>>16)&0xFFFF, d1&0xFFFF, (d0>>16)&0xFFFF, d0&0xFFFF);	// 32_to_64_porting
			}
		}
		printf("-------------------------------------------------------\n");
	}

	// dump cache
	else if (st.Task == UTL_DSP_REGISTER_DUMP_CACHE_TASK)
	{
		i_pins = pins.Begin();
		DIGHBDRV->SetResource(reg, (*i_pins).GetTesterBusResourceItem(), (*i_pins).GetBoardChannel());
		int instance = (*i_pins).GetInstance();
		for (short i = 0 ; i < DIGHBDRV->GetPropertiesNum() ; i++)
		{
			UTL_PROPERTY* property = (UTL_PROPERTY*)(DIGHBDRV->GetProperty(i));
			if (property)
				if (property->HasCache())
				{
					UTL_PROPERTY_VALUE_TYPE vt = property->GetValueType();
					printf("%03d %08X %-40s ", i, vt, (const char*)(property->GetName()));
					if (vt & UTL_PROPERTY_VALUE_PM1D)
					{
						if (vt & UTL_PROPERTY_VALUE_FLOAT)
							printf ("%15.6f  ", ((UTL_PROPERTY_FLOAT_PM1D*)property)->GetCache(instance));
						else if (vt & UTL_PROPERTY_VALUE_INT)
							printf ("%15d  ", ((UTL_PROPERTY_INT_PM1D*)property)->GetCache(instance));
						else if (vt & UTL_PROPERTY_VALUE_UNSIGNED)
							printf ("%15d  ", ((UTL_PROPERTY_UNSIGNED_PM1D*)property)->GetCache(instance));
						else if (vt & UTL_PROPERTY_VALUE_BOOL)
							printf ("%-15s  ", ((UTL_PROPERTY_BOOL_PM1D*)property)->GetCache(instance) ? "TRUE" : "FALSE");
						else if (vt & UTL_PROPERTY_VALUE_STRING)
							printf ("%-15s  ", (const char*)((UTL_PROPERTY_STRING_PM1D*)property)->GetCache(instance));
						//else if (vt & UTL_PROPERTY_VALUE_ENUM)
						//	printf ("%15d  ", ((UTL_PROPERTY_ENUM_PM1D*)(property))->GetCache(instance));
						else if (instance == 1)
							std::cout << "OTHER VALUE";
					}
					else if (vt & UTL_PROPERTY_VALUE_S)
						printf ("%15.6f\n", ((UTL_PROPERTY_FLOAT_S*)property)->GetCache());
                                        std::cout << std::endl;
				}
		}
	}
}

//------------------------------------------------------------------------------
// UTL_DIGHB_PR_CAPTURE_STATUS
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// UTL_DIGHB_PR_CAPTURE_STATUS::Write
//------------------------------------------------------------------------------
void UTL_DIGHB_PR_CAPTURE_STATUS::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  // trace
  if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_CAPTURE_STATUS::Write()");

  // get reference to struct
  UTL_DSP_CAPTURE_STATUS_STRUCT& st = (UTL_DSP_CAPTURE_STATUS_STRUCT&)value;

  if (st.Task != UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK) {
    st.Status = false;
    std::ostringstream msg;
    msg << "UTL_DIGHB_PR_CAPTURE_STATUS::Write invalid task " << st.Task;
    UTL_ReportError(UTL_ERR_INTERNAL, msg.str().c_str());
    return;
  }

  bool isSimMode(DIGHBDRV->GetPropertyManager()->GetSimulation());
  Cosmos::MicroSecDelay::wait(isSimMode ? 1 : st.TimeOutSec*1e6); // Wait for the capture to complete
  bool timedOut(false);

  if (st.NumTriggersSent == 1) {
    // Do this for 1st trigger
    timedOut = GetStartedStatus(pins, 2*st.TimeOutSec); // 2x expected capture time for time out
  }

  if (st.NumTriggersSent < st.NumTriggersExp) {
    // Do this for all triggers except the last one
    timedOut = GetTriggeredStatus(pins, 2*st.TimeOutSec, st.NumTriggersSent); // 2x expected capture time for time out
  }
  else {
    // Do this for last trigger
    timedOut = GetIdleStatus(pins, 2*st.TimeOutSec); // 2x expected capture time for time out
  }

  // Update our pins
  utl_IPinMLIter pinIter;
  utl_IRWBoolM1DIter i_status(st.Status, pinIter);
  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
    *i_status = !timedOut;
  }
}

//------------------------------------------------------------------------------
// Check that all pins have started
//------------------------------------------------------------------------------
bool UTL_DIGHB_PR_CAPTURE_STATUS::GetStartedStatus(const utl_IPinML& pins, const double timeoutSec)
{
  // Get the active sites resource numbers
  // DSP pins used from RF are siteless so cannot use pins.GetFilteredTesterBusResource().
  // It returns all of the DIGHB resources mapped to the RF pin regardless of which sites are enabled/disabled.
  // Need to build up the collection of resources for the active sites, here in the driver, from an iPinMLIter.
  std::set<int> rsrcNums;
  Core::Resource pinsRsrc;
  for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++) {
    Core::ResourceItem const &rsrcItem((*i_pins).GetTesterBusResourceItem());
    pinsRsrc |= rsrcItem;
    rsrcNums.insert(rsrcItem.getRsrcNum());
  }

  // get register object
  Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  unsigned regVal(0);
  bool timedOut(false);
  int minTries(5); // Protect against CPU time slicing
  bool isSimMode(DIGHBDRV->GetPropertyManager()->GetSimulation());
  Cosmos::CpuTickTime StartTime;
  while (!timedOut) {
    bool allPinsHaveStarted(true);
    for (Core::SegmentRsrcIter i_segment(pinsRsrc); !i_segment.atEnd(); ++i_segment) {
    
      unsigned segmentFirstChannel = i_segment.getFirstResourceItem().getRsrcNum() - DIGHBDRV->GetFirstResourcePerSlotMap()[i_segment.getSlotId()] + 1;	
      DIGHBDRV->SetResource(reg, i_segment.getFirstResourceItem(), segmentFirstChannel);
      unsigned mask(0);
      for (Core::RsrcItemIter i_resource(*i_segment); !i_resource.atEnd(); ++i_resource) {
        if(rsrcNums.find(i_resource.getFirstResourceItem().getRsrcNum()) == rsrcNums.end())
          continue; // skip disabled sites
        int rid = i_resource.getInstrRelativeId();
        mask |= ((rid % 2) ? STAT_STRT1 : STAT_STRT0);
      }
      regVal = DIGHBDRV->Read(reg, STAT) & mask;
      allPinsHaveStarted = (regVal == mask);
    }
    if (allPinsHaveStarted)
      break;

    if ((Cosmos::CpuTickTime().time(StartTime) > timeoutSec) && (!isSimMode)) {
      if(--minTries <= 0) // try some more times in case the CPU time sliced
        timedOut = true;
    }
    else if(isSimMode)
      break; // Don't time out in sim mode
  }
  return timedOut;
}

//------------------------------------------------------------------------------
// Check that all pins are idle
//------------------------------------------------------------------------------
bool UTL_DIGHB_PR_CAPTURE_STATUS::GetIdleStatus(const utl_IPinML& pins, const double timeoutSec)
{
  // Get the active sites resource numbers
  // DSP pins used from RF are siteless so cannot use pins.GetFilteredTesterBusResource().
  // It returns all of the DIGHB resources mapped to the RF pin regardless of which sites are enabled/disabled.
  // Need to build up the collection of resources for the active sites, here in the driver, from an iPinMLIter.
  std::set<int> rsrcNums;
  Core::Resource pinsRsrc;
  for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++) {
    Core::ResourceItem const &rsrcItem((*i_pins).GetTesterBusResourceItem());
    pinsRsrc |= rsrcItem;
    rsrcNums.insert(rsrcItem.getRsrcNum());
  }

  // get register object
  Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  unsigned regVal(0);
  bool timedOut(false);
  int minTries(5); // Protect against CPU time slicing
  bool isSimMode(DIGHBDRV->GetPropertyManager()->GetSimulation());
  Cosmos::CpuTickTime StartTime;
  while (!timedOut) {
    bool allPinsAreIdle(true);
    for (Core::SegmentRsrcIter i_segment(pinsRsrc); !i_segment.atEnd(); ++i_segment) {
        unsigned segmentFirstChannel = i_segment.getFirstResourceItem().getRsrcNum() - DIGHBDRV->GetFirstResourcePerSlotMap()[i_segment.getSlotId()] + 1; 
      
      DIGHBDRV->SetResource(reg, i_segment.getFirstResourceItem(), segmentFirstChannel);
      unsigned mask(0);
      for (Core::RsrcItemIter i_resource(*i_segment); !i_resource.atEnd(); ++i_resource) {
        if(rsrcNums.find(i_resource.getFirstResourceItem().getRsrcNum()) == rsrcNums.end())
          continue; // skip disabled sites
        int rid = i_resource.getInstrRelativeId();
        mask |= ((rid % 2) ? STAT_DSP1_CUR : STAT_DSP0_CUR);
      }
      regVal = DIGHBDRV->Read(reg, STAT) & mask;
      allPinsAreIdle = (regVal == 0);
    }
    if (allPinsAreIdle)
      break;

    if ((Cosmos::CpuTickTime().time(StartTime) > timeoutSec) && (!isSimMode)) {
      if(--minTries <= 0) // try some more times in case the CPU time sliced
        timedOut = true;
    }
    else if(isSimMode)
      break; // Don't time out in sim mode
  }
  return timedOut;
}

//------------------------------------------------------------------------------
// Get the smallest number of actual triggers
// and verify that it is equal to the number sent
//------------------------------------------------------------------------------
bool UTL_DIGHB_PR_CAPTURE_STATUS::GetTriggeredStatus(const utl_IPinML& pins, const double timeoutSec, const unsigned numTriggersSent)
{
  // get register object
  Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  unsigned regVal(0);
  bool timedOut(false);
  int minTries(5); // Protect against CPU time slicing
  bool isSimMode(DIGHBDRV->GetPropertyManager()->GetSimulation());
  Cosmos::CpuTickTime StartTime;
  while (!timedOut) {
    unsigned numTriggersAct(UINT_MAX);
    for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++) {
      DIGHBDRV->SetResource(reg, (*i_pins).GetTesterBusResourceItem(), (*i_pins).GetBoardChannel());
      regVal = DIGHBDRV->Read(reg, DSP_DBG);
      numTriggersAct = std::min(numTriggersAct, static_cast<unsigned>(regVal & DSP_DBG_CUR_TRG));
    }
    if (numTriggersAct > numTriggersSent) // this register returns one more than the actual count
      break;

    if ((Cosmos::CpuTickTime().time(StartTime) > timeoutSec) && (!isSimMode)) {
      if(--minTries <= 0) // try some more times in case the CPU time sliced
        timedOut = true;
    }
    else if(isSimMode)
      break; // Don't time out in sim mode
  }
  return timedOut;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_RELAY::GetCurrentSwitchCount (DIAG)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_RELAY::GetCurrentSwitchCount(const utl_IPinML& pins, UnsignedS2D& switchCountOutputData)
{
    std::set<unsigned> slotsLoaded;
    // first see how many unique slots exist in the pins passed in
    int numSlotsInPins = 0;
    for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
    {
        const utl_PinSRec& pin = *i_pins;
        unsigned slot = pin.GetBoardSlot();
        if (slotsLoaded.find(slot) == slotsLoaded.end())
        {
            numSlotsInPins++;
            slotsLoaded.insert(slot);
        }
    }
    
    // Resize output UnsignedS2D for [numSlots][numRelays] to return switch count of all slots passed in
    switchCountOutputData.Resize(numSlotsInPins, DIGHB_NUM_RELAYS);
    
    slotsLoaded.clear();
    int currentSlotIndex = 0;
    for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
    {
        const utl_PinSRec& pin = *i_pins;
        unsigned slot = pin.GetBoardSlot();
        // load each EEPROM of each DigHB slot only once
        if (slotsLoaded.find(slot) == slotsLoaded.end())
        {
            auto & switchMap = DIGHBDRV->GetSwitchCountMap();
            for (unsigned relayIdx = 0; relayIdx < DIGHB_NUM_RELAYS; relayIdx++)
            {
                switchCountOutputData[currentSlotIndex][relayIdx] = switchMap[slot][relayIdx];
            }
            
            currentSlotIndex++;
            slotsLoaded.insert(slot);
        }
    
    }  
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_RELAY::WriteSwitchCount (DIAG)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_RELAY::WriteSwitchCount(const utl_IPinML& pins, UnsignedS2D& switchCountInputData)
{
    std::set<unsigned> slotsLoaded;
    // first see how many unique slots exist in the pins passed in
    int numSlotsInPins = 0;
    for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
    {
        const utl_PinSRec& pin = *i_pins;
        unsigned slot = pin.GetBoardSlot();
        if (slotsLoaded.find(slot) == slotsLoaded.end())
        {
            numSlotsInPins++;
            slotsLoaded.insert(slot);
        }
    }
    // GetSize(2) = size of major dimension of UnsignedS2D [major][minor], 
    // should be number of DigHB slots being used in passed in PinM
    if (switchCountInputData.GetSize(2) != numSlotsInPins)
    {
        std::ostringstream stm;
        stm << "DSPDIAG.WriteRelayCount - Passed in Unsigned2D first dimension is " << switchCountInputData.GetSize(2) <<
        ", while number of slots in passed in PinM is " << numSlotsInPins <<
        ". Input UnsignedS2D should be of size" <<
        " [number of DigHB slots being used in passed in PinM][number of relay switches counted per slot in DigHB (" << DIGHB_NUM_RELAYS << ")].";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str());
        return;
    }
    
    // GetSize(1) = size of minor dimension of UnsignedS2D [major][minor], should be DIGHB_NUM_RELAYS
    if (switchCountInputData.GetSize(1) != DIGHB_NUM_RELAYS)
    {
        std::ostringstream stm;
        stm << "DSPDIAG.WriteRelayCount - Passed in Unsigned2D second dimension is " <<
        switchCountInputData.GetSize(1) <<
        ", while number of switches counted per slot in DigHB is " << DIGHB_NUM_RELAYS << 
        ". Input UnsignedS2D should be of size" <<
        " [number of DigHB slots being used in passed in PinM][number of relay switches counted per slot in DigHB].";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str());
        return;
    }

    slotsLoaded.clear();
    int currentSlotIndex = 0;
    for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
    {
        const utl_PinSRec& pin = *i_pins;
        unsigned slot = pin.GetBoardSlot();
        // write each DigHB slot only once
        if (slotsLoaded.find(slot) == slotsLoaded.end())
        {  
            auto & switchMap = DIGHBDRV->GetSwitchCountMap();
            for (unsigned relayIdx = 0; relayIdx < DIGHB_NUM_RELAYS; relayIdx++)
            {
                switchMap[slot][relayIdx] = switchCountInputData[currentSlotIndex][relayIdx];
            }
            
            currentSlotIndex++;
            slotsLoaded.insert(slot);
        }
    
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_RELAY::Write (DIAG)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_RELAY::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_RELAY::Write()");

	// get reference to struct
	const UTL_DSP_RELAY_STRUCT& st = (const UTL_DSP_RELAY_STRUCT&)value;

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

    switch(st.Task)
    { 
        case UTL_DSP_RELAY_GET_SWITCH_COUNT_TASK:
            GetCurrentSwitchCount(pins, st.currentSwitchCount);
            break;
            
        case UTL_DSP_RELAY_WRITE_SWITCH_COUNT_TASK:
            WriteSwitchCount(pins, st.currentSwitchCount);
            break;  

        case UTL_DSP_RELAY_OPEN_TASK:
        case UTL_DSP_RELAY_CLOSE_TASK:
        {
            // write enable bits
            unsigned int we[] =
            {
                REL_CHN_COAX_IFAB_WE, REL_CHN_COAX_IFAB_WE, REL_CHN_COAX_IFAB_WE, 0,
                REL_CHN_COAX_IFCD_WE, REL_CHN_COAX_IFCD_WE, REL_CHN_COAX_IFCD_WE, 0,
                REL_CHN_FLTR_BP_120_BYP_WE, REL_CHN_FLTR_BP_120_BYP_WE, REL_CHN_FLTR_BP_120_BYP_WE, 0,
                REL_CHN_ADC_SEL_WE, REL_CHN_ADC_SEL_WE, REL_CHN_ADC_SEL_WE, REL_CHN_ADC_SEL_WE, REL_CHN_ADC_SEL_WE, REL_CHN_ADC_SEL_WE, 0,
                REL_CHN_FLTR_BP_300_BYP_WE, REL_CHN_FLTR_BP_300_BYP_WE, REL_CHN_FLTR_BP_300_BYP_WE, REL_CHN_FLTR_BP_300_BYP_WE, REL_CHN_FLTR_BP_300_BYP_WE, REL_CHN_FLTR_BP_300_BYP_WE, 0
            };
        
            // loop pins
            for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
            {
                // get pin info
                const utl_PinSRec& pin = *i_pins;
                const Core::ResourceItem* fpgaSegRsrc = &pin.GetTesterBusResourceItem();
                DIGHBDRV->SetResource(reg, *fpgaSegRsrc, pin.GetBoardChannel());
                int slot = fpgaSegRsrc->getSlotId();
                std::string fpgaSegName = fpgaSegRsrc->getRegisterBus().getName(false);
                std::cout << "INSIDE UTL_DIGHB_PR_RELAY::Write: FPGA SEG = " << fpgaSegName << std::endl;
        
                // loop relays
                unsigned int current = DIGHBDRV->Read(reg, REL_CHN);
                for (unsigned short bit = 0 ; bit < 32 ; bit++)
                    if (st.Relays & (1 << bit))
                    {
                        current |= we[bit];
                        if (st.Task == UTL_DSP_RELAY_CLOSE_TASK)
                            current |= (1 << bit);
                        if (st.Task == UTL_DSP_RELAY_OPEN_TASK)
                            current &= ~(1 << bit);
                    }
                DIGHBDRV->Write(reg, REL_CHN, current);
            }
            break;
        }
        default:
            break;
	
	} // end switch
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_READ_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_READ_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_READ_SETUP::Write()");

	// get reference to structure
	const UTL_DSP_READ_SETUP_STRUCT& st  = (const UTL_DSP_READ_SETUP_STRUCT&)value;

	// get register object
	Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// set resource
		DIGHBDRV->SetResource(reg, (*i_pins).GetTesterBusResourceItem(), (*i_pins).GetBoardChannel());
		int instance = (*i_pins).GetInstance();

		// setup decimation and/or down conversion
		bool read_ddc = (st.Carrier != 0.0 || st.IFFrequency != 0.0);
		unsigned int dec_ratio = st.DecimationRatio * (read_ddc ? 2 : 1);
		unsigned int dec_stages = floor(log10(dec_ratio) / log10(2.0));
		DIGHBDRV->Write(reg, DSPDAT_CSR, DSPDAT_CSR_DECIM_WE    | ((dec_stages << DSPDAT_CSR_DECIM_OFFSET) & DSPDAT_CSR_DECIM) |
																		 DSPDAT_CSR_DDC_ENA_WE  | (read_ddc ? DSPDAT_CSR_DDC_ENA : 0));
		if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  DECIMATION (READBACK): %s (%d STAGES)", dec_ratio > 1 ? "ENABLED" : "DISABLED", dec_stages);

		// setup down conversion tunning word
		if (read_ddc)
		{
			double sample_rate = DIGHBSampleRate->GetCache(instance) * st.UndersamplingFactor;
			unsigned long long tw = static_cast<unsigned long long>(static_cast<long long>(floor((st.Carrier - st.IFFrequency) * (double)(1LL << 48) / sample_rate + 0.5))) % (1LL << 48);
			DIGHBDRV->Write(reg, TUNE_H, (tw >> 32) & TUNE_H_DATH);
			DIGHBDRV->Write(reg, TUNE_L, tw & TUNE_L_DATL);
			if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  DOWN CONVERSION (READBACK): ENABLED CARRIER=%f IF=%f TW=%016llX RATE=%f", (double)st.Carrier, (double)st.IFFrequency, tw, sample_rate);
		}

		// setup re-sequence
		unsigned int modulo = st.ResequenceModulo;
		DIGHBDRV->Write(reg, DSPDAT_RESEQ, DSPDAT_RESEQ_ENA_WE | (modulo > 1 ? DSPDAT_RESEQ_ENA : 0) | DSPDAT_RESEQ_LEN_WE | (((modulo-1) << DSPDAT_RESEQ_LEN_OFFSET) & DSPDAT_RESEQ_LEN));
		if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  RESEQUENCE: %s MODULO=%d", modulo > 1 ? "ENABLED" : "DISABLED", modulo);

		// cache
		DIGHBDecimationRatioRead->SetCache(instance, st.DecimationRatio);
		DIGHBCarrierRead->SetCache(instance, st.Carrier);
		DIGHBIFRead->SetCache(instance, st.IFFrequency);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_START
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_START::Write(const utl_IPinML& pins, const int& value)
{
	TraceLog("START::Write() - ENTER");
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_START::Write()");

	// tester
	bool dmdx = ((LTXC::Core::TesterBusIf().getSystemConfiguratorName()) == "PHX");

	// get hwcontext and register object
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	// wait fo settling time
	UTLDM->WaitForSystem();

	// keep track of dighb channels to be started
	bool start[304];
	for (short i = 0; i < 304; i++)
		start[i] = false;
	for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// set resource
		DIGHBDRV->SetResource(reg, (*i_pins).GetTesterBusResourceItem(), (*i_pins).GetBoardChannel());

		start[(*i_pins).GetInstance()] = true; // mark channel

		// stop (if running) and check for idle state
		DIGHBDRV->Write(reg, CPU, CPU_TRG_WE | (0x02 & CPU_TRG));
		while (!DIGHBDRV->GetPropertyManager()->GetSimulation() && (DIGHBDRV->Read(reg, DSP_CSR) & DSP_CSR_CUR));

		// clear overrange and start bits
		DIGHBDRV->Write(reg, DSP_CSR, 0x0003);

		// clear trigger start
		if (dmdx)
			DIGHBDRV->Write(reg, EVENT, EVENT_START_EN_WE);
		else
			DIGHBDRV->Write(reg, SYNC, SYNC_START_WE);

        DIGHBDRV->Write(reg, SLV, SLV_CH1TRG_WE); // clear slave condition
	}

	// loop pins
	bool slave[304];
	for (short i = 0; i < 304; i++)
		slave[i] = false;
	for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		DIGHBDRV->SetResource(reg, (*i_pins).GetTesterBusResourceItem(), (*i_pins).GetBoardChannel());
		int instance = (*i_pins).GetInstance();

		// slave 2nd channel if applicable
		bool first = ((instance % 2) == 0);
		if (first && DIGHBTriggerStatusEnvelope->GetCache(instance) == CONNECT_OFF)
		{
			DIGHBDRV->Write(reg, SLV, SLV_CH1TRG_WE | (start[instance] ? SLV_CH1TRG : 0x0));
			slave[instance+1] = start[instance+1];
		}

		// PAXAC+ compatibility
		DIGHBDRV->Write(reg, HBDIG_P2, HBDIG_P2_HBP_WE | HBDIG_P2_HBP);

		// arm channel
		DIGHBDRV->Write(reg, CPU, CPU_TRG_WE | (0x00 & CPU_TRG));
	}

	// loop pins
	for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		DIGHBDRV->SetResource(reg, (*i_pins).GetTesterBusResourceItem(), (*i_pins).GetBoardChannel());
		int instance = (*i_pins).GetInstance();

		// start channel if not triggered from sync bus
		bool first = ((instance % 2) == 0);
		if ((first || (!first && !slave[instance]))) {
			if (DIGHBTriggerStatusStart->GetCache(instance) == CONNECT_ON && DIGHBTriggerSynclineStart->GetCache(instance) != -1) {
				if (dmdx)
					DIGHBDRV->Write(reg, EVENT, EVENT_START_EN_WE | EVENT_START_EN);
				else
					DIGHBDRV->Write(reg, SYNC, SYNC_START_WE | SYNC_START);
			}
			else if (DIGHBTriggerStatusStart->GetCache(instance) == CONNECT_OFF) {
				DIGHBDRV->Write(reg, CPU, CPU_TRG_WE | (0x01 & CPU_TRG));
				hwc.usDelay() |= reg.getTag(0).get();
			}
		}
	}
	hwc.usDelay().wait(); // Wait for trigger to occur prior to return to caller.
	TraceLog("START::Write() - EXIT");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_STOP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_STOP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_STOP::Write()");

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		const utl_PinSRec& pin = *i_pins;
		DIGHBDRV->SetResource(reg, pin.GetTesterBusResourceItem(), pin.GetBoardChannel());

		// set hardware
		DIGHBDRV->Write(reg, CPU, CPU_TRG_WE | (0x02 & CPU_TRG));
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_TEST_PATTERN (DIAG)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_TEST_PATTERN::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_TEST_PATTERN::Write()");

	// get reference to struct
	const UTL_DSP_TEST_PATTERN_STRUCT& st = (const UTL_DSP_TEST_PATTERN_STRUCT&)value;

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_TRIGGER_CONNECT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_TRIGGER_CONNECT::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	TraceLog("UTL_DIGHB_PR_TRIGGER_CONNECT::Write() - ENTER");
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_TRIGGER_CONNECT::Write()");

	// get reference to structure
	const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&)value;

  // tester
	bool dmdx = ((LTXC::Core::TesterBusIf().getSystemConfiguratorName()) == "PHX");

	// get register object
	Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	utl_IPinMLIter i_pins;
	utl_IRIntM1DIter i_sync_line(st.SyncLine, i_pins);
	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		const utl_PinSRec& pin = *i_pins;
		Core::Resource resource(pin.GetTesterBusResourceItem());
    if (dmdx)
      reg.setResource(pin.GetTesterBusResourceItem());
    else
      reg.setRegisterBus(resource.getFirstResourceItem().getInstrument().getRegisterBusByName("CPLD"));
		int instance = pin.GetInstance();
		unsigned short chan = pin.GetBoardChannel();
		SITE site = pin.GetSite();

		// connect syncbus task (line is 0 based)
		if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
		{
			// check redundancy
			if (!DIGHBTriggerStatusStart->IsRedundant(instance, CONNECT_ON) || !DIGHBTriggerSyncrefStart->IsRedundant(instance, st.SyncRef))
			{
				// set hardware
				if (dmdx)
          DIGHBDRV->Write(reg, EVENT, EVENT_START_SEL_WE | (*i_sync_line));
        else
        {
				DIGHBDRV->Write(reg, HBDCPLD::SYN_EXT_RCV, DIGHBDRV->Read(reg, HBDCPLD::SYN_EXT_RCV) | ((1 << (*i_sync_line)) & HBDCPLD::SYN_EXT_RCV_SEL));
				DIGHBDRV->Write(reg, HBDCPLD::SYN_INT_RCV, DIGHBDRV->Read(reg, HBDCPLD::SYN_INT_RCV) | ((1 << (*i_sync_line)) & HBDCPLD::SYN_INT_RCV_SEL));
				DIGHBDRV->Write(reg, HBDCPLD::START_SEL, (HBDCPLD::START_SEL_CH0_WE | ((*i_sync_line) & HBDCPLD::START_SEL_CH0)) << ((chan - 1) << 2));
        }
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "TRIGGER CONNECT: TYPE=SYNCBUS REF=%s LINE=%d", (const char*)st.SyncRef, *i_sync_line);

				// cache it
				DIGHBTriggerStatusStart->SetCache(instance, CONNECT_ON);
				DIGHBTriggerSyncrefStart->SetCache(instance, st.SyncRef);
				DIGHBTriggerSynclineStart->SetCache(instance, *i_sync_line);
			}
		}

		// connect internal task
		else if (st.Task == UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK)
		{
			// start trigger
			if (st.Type == DSP_TRIGGER_START)
			{
			// check redundancy
			if (!DIGHBTriggerStatusStart->IsRedundant(instance, CONNECT_ON) || !DIGHBTriggerSyncrefStart->IsRedundant(instance, st.SyncRef))
			{
				// cache it
				DIGHBTriggerStatusStart->SetCache(instance, CONNECT_ON);
				DIGHBTriggerSyncrefStart->SetCache(instance, st.SyncRef);
				DIGHBTriggerSynclineStart->SetCache(instance, -1);
						if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "TRIGGER CONNECT: TYPE=INTERNAL REF=%s", (const char*)st.SyncRef);
			}
			}

			// envelope trigger
			else
			{
				// check redundancy
				if (!DIGHBTriggerStatusEnvelope->IsRedundant(instance, CONNECT_ON))
				{
					// set hardware
					DIGHBDRV->Write(reg, CPU, CPU_START_TRG_WE | CPU_START_TRG);
					if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "TRIGGER CONNECT: TYPE=ENVELOPE");

					// cache it
					DIGHBTriggerStatusEnvelope->SetCache(instance, CONNECT_ON);
				}
			}
		}

		// envelope threshold task
		else if (st.Task == UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK)
		{
			// cache parameters
			DIGHBEnvelopeTriggerThreshold->SetCache(instance, st.Threshold[site] - st.RfCalFactor[site]);
			DIGHBEnvelopeTriggerEdge->SetCache(instance, st.Event);
			DIGHBEnvelopeTriggerFilter->SetCache(instance, st.FilterTypeFreq ? 1.0 / st.FilterParam[site] : st.FilterParam[site]);
			if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "  TRIGGER SETUP: TYPE=ENVELOPE THRESHOLD=%.3f [%.3f+%.3f] WINDOW=%.6fns\n", DIGHBEnvelopeTriggerThreshold->GetCache(instance), (double)st.Threshold[site],
																		(double)st.RfCalFactor[site], DIGHBEnvelopeTriggerFilter->GetCache(instance) * 1e9);
		}

		// disconnect task
		else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
		{
			// start trigger
			if (st.Type == DSP_TRIGGER_START)
			{
			// check redundancy
			if (!DIGHBTriggerStatusStart->IsRedundant(instance, CONNECT_OFF))
			{
				// set hardware
				if (DIGHBTriggerSyncrefStart->GetCache(instance) != "")
				{
          if (dmdx)
            DIGHBDRV->Write(reg, EVENT, EVENT_START_SEL_WE);
          else
          {
            DIGHBDRV->Write(reg, HBDCPLD::SYN_INT_RCV, DIGHBDRV->Read(reg, HBDCPLD::SYN_INT_RCV) & (~((1 << DIGHBTriggerSynclineStart->GetCache(instance)) & HBDCPLD::SYN_INT_RCV_SEL)));
            DIGHBDRV->Write(reg, HBDCPLD::SYN_EXT_RCV, DIGHBDRV->Read(reg, HBDCPLD::SYN_EXT_RCV) & (~((1 << DIGHBTriggerSynclineStart->GetCache(instance)) & HBDCPLD::SYN_EXT_RCV_SEL)));
            DIGHBDRV->Write(reg, HBDCPLD::START_SEL, HBDCPLD::START_SEL_CH0_WE << ((chan - 1) << 2));
          }
					if (DIGHBDBG)
            DIGHBDRV->Debug(DEBUG_TRACE, "TRIGGER DISCONNECT: TYPE=START");
				}

				// cache it
				DIGHBTriggerStatusStart->SetCache(instance, CONNECT_OFF);
				DIGHBTriggerSyncrefStart->SetCache(instance, "");
				DIGHBTriggerSynclineStart->SetCache(instance, -1);
			}
		}

			// envelope trigger
			else
			{
				// check redundancy
				if (!DIGHBTriggerStatusEnvelope->IsRedundant(instance, CONNECT_OFF))
				{
					// set hardware
					DIGHBDRV->Write(reg, CPU, CPU_START_TRG_WE);
					if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "TRIGGER DISCONNECT: TYPE=ENVELOPE");

					// cache it
					DIGHBTriggerStatusEnvelope->SetCache(instance, CONNECT_OFF);
				}
			}
		}
	}
TraceLog("UTL_DIGHB_PR_TRIGGER_CONNECT::Write() - EXIT");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAVEFORM
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_WAVEFORM::Write(const UTL_GENERIC_STRUCT& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_WAVEFORM::Write()");

	// get reference to structure
	const UTL_DSP_WAVEFORM_STRUCT& st = (const UTL_DSP_WAVEFORM_STRUCT&)value;

	// define task
	if (st.Task == UTL_DSP_WAVEFORM_DEFINE_TASK)
	{
	}

	// delete task
	else if (st.Task == UTL_DSP_WAVEFORM_DELETE_TASK)
	{
	}

	// delete all task
	else if (st.Task == UTL_DSP_WAVEFORM_DELETE_ALL_TASK)
	{
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAVEFORM_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_WAVEFORM_READ::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_WAVEFORM_READ::Write()");

	// get reference to structure
	const UTL_DSP_WAVEFORM_READ_STRUCT& st  = (const UTL_DSP_WAVEFORM_READ_STRUCT&)value;
	DIGHBWaveformData->_settings = &((const UTL_DSP_WAVEFORM_READ_STRUCT&)st);

	// save user requested data
	_offset = st.OffsetM1D;
	_count = st.CountM1D;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_TUNING_WORD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_TUNING_WORD::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_TUNING_WORD::Write()");

	// get reference to structure
	const UTL_DSP_TUNING_WORD_STRUCT& st = (const UTL_DSP_TUNING_WORD_STRUCT&)value;

	switch(st.Task)
	{
	case UTL_DSP_TUNING_WORD_WRITE_TASK:
	{
		unsigned64 tw = st.TuningWord;

		if (tw > MAX_DDC_TUNING_WORD)
		{
			std::ostringstream stm;
			stm << "UTL_DSP_TUNING_WORD_WRITE_TASK: DIGHB Tuning Word out of range, Value = 0x" << std::hex << tw << ", Writing Max = 0x" << MAX_DDC_TUNING_WORD;
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str());
			tw = MAX_DDC_TUNING_WORD;
		}

		// get register object
		Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
		// loop pins
		for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
		{
			// get pin info
			utl_PinSRec const &pinSRec(*pinItr);
			reg.setResource(pinSRec.GetTesterBusResourceItem());

			// set hardware
			DIGHBDRV->Write(reg, TUNE_H, (tw >> 32) & TUNE_H_DATH);
			DIGHBDRV->Write(reg, TUNE_L, tw & TUNE_L_DATL);
			if (DIGHBDBG)
				DIGHBDRV->Debug(DEBUG_TRACE, "TUNING WORD: %016llX", tw);
		}
	}
	break;

	case UTL_DSP_TUNING_WORD_GET_FTW_TASK:
	{
		st.TuningWord = CalculateTuningWord(st.Frequency);

		if (DIGHBDBG)
		{
			DIGHBDRV->Debug(DEBUG_TRACE, "GET_FTW_TASK: Frequency = %g  Tuning Word = %lld", double(st.Frequency), unsigned64(st.TuningWord));
		}
	}
	break;

	case UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK:
	{
		// Check if UtpAvgs fit in capture memory or calculate MaxUtpAvgs that does fit.
		// dighb puts the UTP averaged value into memory so checking if it fits (like wdsp) isn't needed.
		// Talking with Jeff M this will return the UTP Averages passed in as Max UTP Averages.
		// Enabling Swepts means using the ddc (complex capture is used).

		st.MaxUtpAvgs = st.UtpAvgs;
	}
	break;

	// These are all NOPs
	case UTL_DSP_TUNING_WORD_READ_TASK:
	case UTL_DSP_TUNING_WORD_DUMP_TASK:
	case UTL_DSP_TUNING_WORD_CACHE_TASK:
	case UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK: // dighb has no disable
		break;
	}
}

// This is a combination of the 2 functions shown on p.11 of the SweptS concept
unsigned64 UTL_DIGHB_PR_TUNING_WORD::CalculateTuningWord(double frequency)
{
    const double ifFreq = 204.9e6;
    const double converterRate = 204.8e6;

    // the passed in frequency is the DDS freq
    double signalFreq = ifFreq - frequency;
    double Nyquist = converterRate/2.0;
    int NyquistBand = ((int)(fabs(signalFreq)/Nyquist));

    double loFreq;
    if((NyquistBand % 2) == 0)
        loFreq = fabs(signalFreq)-(((double)NyquistBand)*Nyquist);
    else
        loFreq = (((double)NyquistBand +1)*Nyquist)-fabs(signalFreq);

    loFreq += 5e6;

    double R = fmod(fabs(loFreq),converterRate);
    unsigned64 tuningWord = (unsigned64)((R/converterRate) * pow(2.0,48.0));
    if(loFreq < 0.0)
        tuningWord = (unsigned64)pow(2.0,48.0) - tuningWord;

    return(tuningWord);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_TRIGGER_DELAY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_TRIGGER_DELAY::Write(const utl_IPinML& pins, const FloatM1D& delay)
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_TRIGGER_DELAY::Write()");

	// get register object
	Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

	// loop pins
	utl_IPinMLIter i_pins;
	utl_IRFloatM1DIter i_delay(delay, i_pins);
	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		const utl_PinSRec& pin = *i_pins;
		reg.setResource(pin.GetTesterBusResourceItem());
		int instance = pin.GetInstance();

		unsigned int delayClocks;
		if (DIGHBConverterRate->GetCache(instance)>0)
		{
			if ((*i_delay) >= 0.0)
			{
				delayClocks = static_cast<unsigned int>(static_cast<int>(((*i_delay) * DIGHBConverterRate->GetCache(instance))));
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "Instance %d: Pos Trig Delay %0.3f uS, %d clocks at %0.3f samples/sec\n", instance, *i_delay * 1e6, delayClocks, DIGHBConverterRate->GetCache(instance));
				// set hardware
				DIGHBDRV->Write(reg, TRG_POS, TRG_POS_POS & delayClocks);
				DIGHBDRV->Write(reg, TRG_NEG, 0);
			}
			else
			{
				delayClocks = static_cast<unsigned int>(static_cast<int>(((*i_delay) * -1.0 * DIGHBConverterRate->GetCache(instance))));
				if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "Instance %d: Neg Trig Delay %0.3f uS, %d clocks at %0.3f samples/sec\n", instance, *i_delay * 1e6, delayClocks, DIGHBConverterRate->GetCache(instance));
				// set hardware
				DIGHBDRV->Write(reg, TRG_POS, 0);
				DIGHBDRV->Write(reg, TRG_NEG, TRG_NEG_NEG & delayClocks);
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CLOCK_PARAMS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_CLOCK_PARAMS::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_CLOCK_PARAMS::Write");
  UTL_DSP_CLOCK_PARAMS_STRUCT& st = (UTL_DSP_CLOCK_PARAMS_STRUCT&)value;

  // calculate actual sample rate
  double min_rate, max_rate;
  DIGHBConverterRate->GetConstraints(min_rate, max_rate);
  if (st.DecimationRatio == UTL_VOID)
  {
    st.ComputedSampleRate = st.SampleRate;
    UnsignedM decimation_stages = st.ComputedSampleRate >= min_rate ? 0 : MATH.Log(min_rate * 2.0 / st.ComputedSampleRate) / MATH.Log(2.0);
    st.ComputedDecimationRatio = MATH.Pow(2, decimation_stages);
    st.ComputedConverterRate = st.ComputedSampleRate * st.ComputedDecimationRatio / UndersamplingFactor(st.SampleRate, max_rate);
    st.ComputedModulo = ResequencingModulo(st.SampleRate, max_rate, st.Samples, st.IsDdc);
  }
  else
  {
    st.ComputedDecimationRatio = (int)st.DecimationRatio;
    st.ComputedConverterRate   = st.SampleRate;
    st.ComputedSampleRate = st.ComputedConverterRate  / st.ComputedDecimationRatio ;
    st.ComputedModulo = ResequencingModulo(st.SampleRate / st.DecimationRatio, max_rate, st.Samples, st.IsDdc);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CLOCK_PARAMS::UndersamplingFactor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short UTL_DIGHB_PR_CLOCK_PARAMS::UndersamplingFactor(const double rate, const double max_rate)
{
  return ((int)(((int)((rate - 1e-6) / max_rate) + 1) / 2) * 2 + 1);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CLOCK_PARAMS::ResequencingModulo()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned long UTL_DIGHB_PR_CLOCK_PARAMS::ResequencingModulo(const double rate, const double max_rate, const unsigned long samples, const bool isDdc)
{
  // check for undersampling
  if (rate > max_rate && !isDdc)
  {
    unsigned short undersampling_factor = UndersamplingFactor(rate, max_rate);
    for (unsigned long step = 1 ; step <= ((undersampling_factor - 1) * samples + 1) ; step += samples)
      if (step % undersampling_factor == 0)
        return (step / undersampling_factor);
  }
  // default
  return 1;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CALC_CAPTURE_TIME::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DIGHB_PR_CALC_CAPTURE_TIME::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  // trace
  if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_CALC_CAPTURE_TIME::Write");

  // get reference to structure
  UTL_DSP_CALC_CAPTURE_TIME_STRUCT& st = (UTL_DSP_CALC_CAPTURE_TIME_STRUCT&)value;

  // Capture size must be mod 16 with a minimum of 16
  unsigned long modVal(16), minVal(16);
  unsigned long samples(modVal*(1+(st.Samples-1)/modVal));
  samples = std::max(samples, minVal);

  // If UTP is enabled need to account for 1 more utp sync in the capture time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const unsigned utpOverhead(st.IsUtpSync ? 1 : 0);

  // Compute the capture time
  double captureTime((samples / st.EffectiveSampleRate) * (st.Averages + utpOverhead));

  // Update our pins
  utl_IPinMLIter pinIter;
  utl_IRWFloatM1DIter i_time(st.DigitizerCaptureTimeSec, pinIter);
  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
    *i_time = captureTime;
  }
}
