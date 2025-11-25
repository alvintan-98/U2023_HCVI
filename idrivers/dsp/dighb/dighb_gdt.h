//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighb_gdt.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-04 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once

#include "UTLDspSupport.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GDT CLASS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class DIGHB_GDT : public UTL::DSP_GDT_Instrument
{
	public:

		DIGHB_GDT(int hw_type) : DSP_GDT_Instrument(hw_type)
		{
		}

		~DIGHB_GDT()
		{
		}

		virtual void InitializeSpecific()
		{
			// register GDT panel for swghsb
			RegisterPanel("dighb", 0, new UTL_GDT_PANEL("GDT_DIGHB_Link", "dighb.xml", "dighsb", GetHardwareType()));

			// Load the valid DIGHB enumerations for start trigger.
			LoadEnum(UTL::DSP_GDT_PR_TRIGGER_START_STATE, 0, "CONNECT_ON", UTL::CONNECT_ON);
			LoadEnum(UTL::DSP_GDT_PR_TRIGGER_START_STATE, 1, "CONNECT_OFF", UTL::CONNECT_OFF);

			// Load the valid DIGHB enumerations for step trigger.
			LoadEnum(UTL::DSP_GDT_PR_TRIGGER_STEP_STATE, 0, "CONNECT_ON", UTL::CONNECT_ON);
			LoadEnum(UTL::DSP_GDT_PR_TRIGGER_STEP_STATE, 1, "CONNECT_OFF", UTL::CONNECT_OFF);

			// Load the valid DIGHB enumerations for next trigger.
			LoadEnum(UTL::DSP_GDT_PR_TRIGGER_NEXT_STATE, 0, "CONNECT_ON", UTL::CONNECT_ON);
			LoadEnum(UTL::DSP_GDT_PR_TRIGGER_NEXT_STATE, 1, "CONNECT_OFF", UTL::CONNECT_OFF);

			// Load the valid DIGHB enumerations for stop trigger.
			LoadEnum(UTL::DSP_GDT_PR_TRIGGER_STOP_STATE, 0, "CONNECT_ON", UTL::CONNECT_ON);
			LoadEnum(UTL::DSP_GDT_PR_TRIGGER_STOP_STATE, 1, "CONNECT_OFF", UTL::CONNECT_OFF);

			// Load the valid DIGHB enumerations for connect mode.
			LoadEnum(UTL::DSP_GDT_PR_CONNECT_MODE_DUT, 0, "DSP_MODE_SE", UTL::DSP_MODE_SE);
			LoadEnum(UTL::DSP_GDT_PR_CONNECT_MODE_DUT, 1, "DSP_MODE_DIFF", UTL::DSP_MODE_DIFF);

			// Load the valid DIGHB enumerations for offset mode.
			LoadEnum(UTL::DSP_GDT_PR_OFFSET_MODE, 0, "DSP_OFFSET_GROUND", UTL::DSP_OFFSET_GROUND);
			LoadEnum(UTL::DSP_GDT_PR_OFFSET_MODE, 1, "DSP_OFFSET_DUT", UTL::DSP_OFFSET_DUT);
			LoadEnum(UTL::DSP_GDT_PR_OFFSET_MODE, 2, "DSP_OFFSET_INTERNAL", UTL::DSP_OFFSET_INTERNAL);

			// Load the valid DIGHB enumerations for clock source.
			LoadEnum(UTL::DSP_GDT_PR_CLOCK_SOURCE, 0, "DSP_CLOCK_INTERNAL", UTL::DSP_CLOCK_INTERNAL);
			LoadEnum(UTL::DSP_GDT_PR_CLOCK_SOURCE, 1, "DSP_CLOCK_DUT", UTL::DSP_CLOCK_DUT);

			// Load the valid DIGHB enumerations for filter.
			LoadEnum(UTL::DSP_GDT_PR_WAVEFORM_FILTER_TYPE, 0, "BYPASS", UTL::DSP_FILTER_BYPASS);
			LoadEnum(UTL::DSP_GDT_PR_WAVEFORM_FILTER_TYPE, 1, "LOW_PASS", UTL::DSP_FILTER_LOW_PASS);
		}
};

