
/*************************************************************************\
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*                                                                         *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPTDiagUtil.cpp
//
// Purpose: Utility functions for use by MP1 diags.
//
// History:
//   12/13/2012 B. White     Created
//
//////////////////////////////////////////////////////////////////////////



// Linux system header files
#include <math.h>
#include <ostream>
#include <map>
#include <set>
#include <string.h>   // memcmp

// Unison & LTXC header files
#include "UnisonDiag.h"  // For utl_IPinML, FloatS, etc.
#include "common/MPTDiagUtil.h"

#include "utl_PinML.h"               // for utl_IPinML
#include "dev/PinGroupFilter.h"
#include "phx_mp1/MP1BoardCalData.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"

#define DISPLAY_SAMPLES		0

using std::vector;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using LTXC::Cosmos::MicroSecDelay;
// TODO:  Register namespace must change when we switch to the MP1 final board.
using namespace LTXC::PHX_MP1::SEG1::PAT;



TornadoDcvUtil *TornadoDcvUtil::getInstance()
{
	static TornadoDcvUtil *instance = 0;

	if (instance == 0) {
		instance = new TornadoDcvUtil();
	}

	return instance;
}

TornadoDcvUtil::~TornadoDcvUtil()
{
	// Do not delete the singleton instance in the destructor (nor from anywhere
	// else).  As a singleton, it is not a significant memory leak.  More
	// importantly, I suspect that deleting it is not thread-safe.

}

bool TornadoDcvUtil::init(utl_IPinML pins)
{
   bool status = true;
   status &= connectCalBusToBackplane(pins, CAL_BUS_DISCONNECT );
   status &= connectResistorToCalBus(pins, CAL_RESISTOR_DISCONNECT, RESISTOR_LOW_DEFAULT);
   status &= connectPpmutoCalBus(pins, PPMU_DISCONNECT);
   status &= connectPpmuBustoPeCalBus(pins, PPMU_DISCONNECT_EF_AND_ES);
   status &= connectPpmuInternaltoPpmuBus(pins, PPMU_DISCONNECT_INT_EF_AND_ES);
   status &= resetAdcInput(pins);
   return(status);
}

// For function description, see the header file (class declaration).
bool TornadoDcvUtil::connectResistorToCalBus(utl_IPinML ipins,
		TornadoResistorHighConnections r,
		TornadoResistorLowConnections connectLow)
{
	// Iterate through each board represented in the pin list.
	// Translate utl_IPinML to Core::Resource
	const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected boards.
	// This iterator selects one pin per board from the pin
	// (resource) list.  That's appropriate, because the cal resistors, and the
	// cal bus relays, are per-board resources.
	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
		reg.setResource(hwc.getResource());

		// Connect the resistor low side (LF and LS) as directed by the caller.
		unsigned int data = 0;
		switch (connectLow) {
		case BD_CAL_LF_GND_AND_BD_CAL_LS:
			data  = CAL_LOAD_CTL_RCAL_LOAD_SWF_WE | 0;
			data |= CAL_LOAD_CTL_RCAL_LOAD_SWS_WE | 0;
			break;
		case BD_CAL_LF_GND_AND_SENSE_FLOAT:
			data  = CAL_LOAD_CTL_RCAL_LOAD_SWF_WE | 0;
			data |= CAL_LOAD_CTL_RCAL_LOAD_SWS_WE | (CAL_LOAD_CTL_RCAL_LOAD_SWS);
			break;
		case VREF2_AND_BD_CAL_LS:
			data  = CAL_LOAD_CTL_RCAL_LOAD_SWF_WE | (CAL_LOAD_CTL_RCAL_LOAD_SWF);
			data |= CAL_LOAD_CTL_RCAL_LOAD_SWS_WE | 0;
			break;
		case VREF2_AND_SENSE_FLOAT:
			data  = CAL_LOAD_CTL_RCAL_LOAD_SWF_WE | (CAL_LOAD_CTL_RCAL_LOAD_SWF);
			data |= CAL_LOAD_CTL_RCAL_LOAD_SWS_WE | (CAL_LOAD_CTL_RCAL_LOAD_SWS); //
			//remember these twoe lines
				//data = CAL_LOAD_CTL_RCAL_LOAD_SWS_WE | (CAL_LOAD_CTL_RCAL_LOAD_SWS);

			break;
		default:
			std::ostringstream buff;
			buff << "Illegal connect state (" << connectLow <<
				") requested -- must be a member of enum TornadoResistorLowConnections";
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
				buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false;
			break;
		}
		reg.write(CAL_LOAD_CTL, data);

		// Note that the bit field names in the CAL_LOAD_CTL register reflect the
		// intended current range.  For example, the 40MA load is the same as the
		// 10 ohm resistor.
		switch (r) {
		case CAL_RESISTOR_10_OHM:
			data = CAL_LOAD_CTL_RCAL_40MA_WE |
				(CAL_LOAD_CTL_RCAL_HF_40MA ) | (CAL_LOAD_CTL_RCAL_HS_40MA );
			break;
		case CAL_RESISTOR_100_OHM:
			data = CAL_LOAD_CTL_RCAL_4MA_WE |
				(CAL_LOAD_CTL_RCAL_HF_4MA) | (CAL_LOAD_CTL_RCAL_HS_4MA);
			break;
		case CAL_RESISTOR_1000_OHM:
			data = CAL_LOAD_CTL_RCAL_400UA_WE |
				(CAL_LOAD_CTL_RCAL_HF_400UA) | (CAL_LOAD_CTL_RCAL_HS_400UA);
			break;
		case CAL_RESISTOR_10000_OHM:   // 10K
			data = CAL_LOAD_CTL_RCAL_40UA_WE |
				(CAL_LOAD_CTL_RCAL_HF_40UA) | (CAL_LOAD_CTL_RCAL_HS_40UA);
			break;
		case CAL_RESISTOR_100000_OHM:   // 100K
			data = CAL_LOAD_CTL_RCAL_4UA_WE |
				(CAL_LOAD_CTL_RCAL_HF_4UA) | (CAL_LOAD_CTL_RCAL_HS_4UA);
			break;
		case CAL_RESISTOR_DISCONNECT:
			// Disconnect all resistors at once.
			data = (CAL_LOAD_CTL_RCAL_40MA_WE |
				CAL_LOAD_CTL_RCAL_4MA_WE   |
				CAL_LOAD_CTL_RCAL_400UA_WE |
				CAL_LOAD_CTL_RCAL_40UA_WE  |
				CAL_LOAD_CTL_RCAL_4UA_WE)  |
				(0);
			break;
		default:
			std::ostringstream buff;
			buff << "Illegal resistor name requested (" << r <<
				") -- must be 10, 100, 1K, 10K, 100K or 'DISCONNECT'." ;
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
				buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false;
			break;
		}

		reg.write(CAL_LOAD_CTL, data);

	} // for sItr

	// Insert one relay settling delay after all relays have been switched (1
	// msec).
	MicroSecDelay::wait(1000);

	return true;
}

bool TornadoDcvUtil::connectCalBusToBackplane(utl_IPinML ipins,
	TornadoCalBusConnections state)
{

	// Iterate through each board represented in the pin list.
	// Translate utl_IPinML to Core::Resource
	const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());
	const unsigned seg0 = 0;

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected boards.
	// This iterator selects one pin per board from the pin (resource) list.
	// That's appropriate, because the cal bus relays, are per-board resources.
	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
		reg.setResource(hwc.getResource());

		int slot = (*sItr).getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		if (! instr) {
			std::stringstream detail;
			detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
			COSMOS_THROW(Cosmos::RuntimeError,
					 "Core::Instrument object not found", detail.str());
		}  // if instr
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
		reg.setRegisterBus( regBus  );

		switch (state) {
		case CAL_BUS_CONNECT:
		case CAL_BUS_DISCONNECT:
			// The enum values are defined in the header file as a set of constants,
			// whose values correspond to the CALBUS register values for all relays
			// closed, or all relays open.  No further masking of bits is required
			// here.
			reg.write(LTXC::PHX_MP1::SEG0::CPIN::CALBUS, state);
			break;
		default:
			std::ostringstream buff;
			buff << "Illegal Cal Bus connect state requested (" << state << ") ." ;
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			  buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return false;
			break;
		};
	};  // for sItr

	return true;
}

namespace {
	// This maps resistor names (enum constants) to floating-point resistor
	// values.  The map implementation should be efficient, even if the enum
	// constants happen to be large integers.
	std::map<int,double> resistorValues;
};

bool TornadoDcvUtil::connectPpmutoCalBus(utl_IPinML pins,
	TornadoPpmuConnections state)
{
	TornadoPpmuInternalConnections EF_ES_state(PPMU_DISCONNECT_EF_AND_ES);

	// Error checking / parameter validation.
	// The caller specifies relay state using the user-friendly enum names.  The
	// new state for the HF / HS relays, as well as the EF / ES switches will be
	// set accordingly in this method.  In both cases, the enum values are
	// defined in the header file as a set of constants, whose values correspond
	// to the hardware register values for both relays closed, or both relays
	// open.  No further masking of bits is required here.
	switch (state) {
	case PPMU_DISCONNECT :
		EF_ES_state = PPMU_DISCONNECT_EF_AND_ES;
		break;
	case PPMU_CONNECT :
		EF_ES_state = PPMU_CONNECT_EF_AND_ES;
		break;
	default:
		std::ostringstream buff;
		buff << "Illegal Cal Bus connect state requested (" << state << ") ." ;
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
		break;
	};

	// Iterate through each board represented in the pin list.
	// Translate utl_IPinML to Core::Resource

	// each Pin Electronics block contains 12 pins, and there is one pair of
	// PPMU bus relays per PE block.
	PinGroupFilter filtGrpBy12(pins, MPT_NUM_CHANNELS_PER_PE);
	utl_IPinML pinGrpBy12(filtGrpBy12.PinMLGroup());
	const Core::Resource rsrcBy12(pinGrpBy12.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrcBy12); !rItr.atEnd(); ++rItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());
		// To reduce the possibility of hot-switching relays, control relays first
		// when closing (turning on).  Control relays last when opening.
		if (state == PPMU_CONNECT) {
			// Set the BD_CHF and BD_CHS relays.
			reg.write(CAL_SWITCH_CTL, state);
			// Set the E_F and E_S switches to connect the PEIC PMU bus to the PMU bus
			// segment between PPMU and ADC.
			reg.write(PE_CEN_MON_CTL, EF_ES_state);
		}
		else {  // DISCONNECT
			reg.write(CAL_SWITCH_CTL, state);
			reg.write(PE_CEN_MON_CTL, EF_ES_state);
		}
	};  // for rItr

	return true;
}

bool TornadoDcvUtil::connectPpmuBustoPeCalBus(utl_IPinML pins,
					      TornadoPpmuInternalConnections state)
{
//    TornadoPpmuInternalConnections EF_ES_state(PPMU_DISCONNECT_EF_AND_ES);

   // Error checking / parameter validation.
   // The caller specifies relay state using the user-friendly enum names.  The
   // new state for the HF / HS relays, as well as the EF / ES switches will be
   // set accordingly in this method.  In both cases, the enum values are
   // defined in the header file as a set of constants, whose values correspond
   // to the hardware register values for both relays closed, or both relays
   // open.  No further masking of bits is required here.
   switch (state) {
   case PPMU_DISCONNECT_EF_AND_ES:
   case PPMU_DISCONNECT_EF:
   case PPMU_DISCONNECT_ES:
   case PPMU_CONNECT_EF_AND_ES:
   case PPMU_CONNECT_EF:
   case PPMU_CONNECT_ES:
      break;
   default:
      std::ostringstream buff;
      buff << "Illegal Cal Bus connect state requested (" << state << ") ." ;
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
		      buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return false;
      break;
   };

   // Iterate through each board represented in the pin list.
   // Translate utl_IPinML to Core::Resource

   // each Pin Electronics block contains 12 pins, and there is one pair of
   // PPMU/PE bus relays per PE block.
   PinGroupFilter filtGrpBy12(pins, MPT_NUM_CHANNELS_PER_PE);
   utl_IPinML pinGrpBy12(filtGrpBy12.PinMLGroup());
   const Core::Resource rsrcBy12(pinGrpBy12.GetFilteredTesterBusResource());

   // Define HWContext and register once, before writing to registers.
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());

   // Loop through all selected PPMU's.
   for (Core::RsrcItemIter rItr(rsrcBy12); !rItr.atEnd(); ++rItr) {
      // Push resource into the hardware context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      reg.setResource(hwc.getResource());
      // To reduce the possibility of hot-switching relays, control relays first
      // when closing (turning on).  Control relays last when opening.

      // Set the E_F and E_S switches to connect the PEIC PMU bus to the PMU bus
      // segment between PPMU and ADC.
	 reg.write(PE_CEN_MON_CTL, state);
   };  // for rItr
   return true;
}

bool TornadoDcvUtil::connectPpmuInternaltoPpmuBus(utl_IPinML pins, TornadoPpmuInternalConnections state)
{
//  	TornadoPpmuInternalConnections EF_ES_state(PPMU_DISCONNECT_INT_EF_AND_ES);

	// Error checking / parameter validation.
	// The caller specifies relay state using "user-friendly" enum names.  The
	// new state for the PMU internal EF / ES switches will be set accordingly
	// to the requested state in this method.  The enum values are defined in
	// the header file as a set of constants, whose values correspond to the
	// hardware register values for both relays closed, or both relays open.  No
	// further masking of bits is required here.

	switch (state) {
	case PPMU_DISCONNECT_INT_EF_AND_ES:
	case PPMU_DISCONNECT_INT_EF:
	case PPMU_DISCONNECT_INT_ES:
	case PPMU_CONNECT_INT_EF_AND_ES:
	case PPMU_CONNECT_INT_EF:
	case PPMU_CONNECT_INT_ES:
	   break;
	default:
	   std::ostringstream buff;
	   buff << "Illegal Internal Cal Bus connect state requested (" << state << ") ." ;
	   UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			   buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
	   return false;
	   break;
	};

	// Iterate through each board represented in the pin list.
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// The INT_EF / ES switches are one per pin.  No pin list filtering is
	// necessary.

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.

	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());
		// Set the CON_PMU_INT_EF and CON_PMU_INT_ES switches (one per pin).
		reg.write(PE_CH_DIAG, state);
	};  // for rItr

	return true;
}

// Define the "key" type for the set used in checkDuplicatePins(), and the
// comparison operator to compare two keys for less than (<).  The key is the
// type of element that the set contains.  "Slice" means a PE chip here, but
// generally, could be any subsection / partition of the board.
typedef struct {int slot; int slice;} keyStruct;

struct keyComp {
  bool operator() (const keyStruct& k1, const keyStruct& k2) const
  {return (memcmp(&k1, &k2, sizeof(keyStruct)) < 0);}
};

typedef std::set<keyStruct, keyComp> PEsetType;

// Check the input pin list to see if any PE chips are duplicated; that is, if
// more than one pin is specified for a single group of 12 (i.e. for a single
// PE chip).  The problem is not that duplicate pins are an error (they are),
// but two or more pins for the same PE are an error.
bool TornadoDcvUtil::checkDuplicatePins(utl_IPinML pins)
{
	PEsetType PEset;
	PEset.clear();

	for (utl_IPinMLIter pIter = pins.Begin(); !pIter.End(); pIter++) {
      int slot    =  (*pIter).GetBoardSlot();
      int PEchip  = ((*pIter).GetBoardChannel()) / MPT_NUM_CHANNELS_PER_PE;  // integer div truncates
			keyStruct k1 = {slot, PEchip};
			std::pair<PEsetType::iterator, bool> retval;
			retval = PEset.insert(k1);
			if (retval.second == false) {
				// A duplicate pin was found, no need to look any further.
				return true;
			}
	}

	return false;  // success, no duplicate pins
}

void TornadoDcvUtil::readADCVoltageMeasure(utl_IPinML pins,
     unsigned numSamples,
     FloatS1D& results,
     FloatS1D  simValue,
     double    measDelay,
     bool      relayControlActive   )
{
   readADCMeasure(pins, numSamples, results, simValue, measDelay, relayControlActive, ADC_MEASURE_VOLTAGE);
}

void TornadoDcvUtil::readADCCurrentMeasure(utl_IPinML pins,
     unsigned numSamples,
     FloatS1D& results,
     FloatS1D  simValue,
     double    measDelay,
     bool      relayControlActive   )
{
   readADCMeasure(pins, numSamples, results, simValue, measDelay, relayControlActive, ADC_MEASURE_CURRENT);
}

bool TornadoDcvUtil::readADCMeasure(utl_IPinML pins,
     unsigned numSamples,
     FloatS1D& results,
     FloatS1D  simValue,
     double    measDelay,
     bool      relayControlActive,
     AdcMeasureMode measMode	    )
{
	//	bool verify = false;
 	// Iterate through each board represented in the pin list.
	// Translate utl_IPinML to Core::Resource
	//GenericDlog::useRegistry(MPT_vrf_Registry);

//
	// Each Pin Electronics block contains 12 pins, and there is one pair of
	// PPMU bus relays per PE block.
	// Treat duplicated pins (2 or more pins per PE) as an error.  This is
	// particularly important in readADCVoltageMeasure(), because the elements
	// in the "results" vector need to align with the elements in the input pin
	// list.
	if (checkDuplicatePins(pins)) {
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			"Duplicate pins when calling TornadoDcvUtil::readADCVoltageMeasure."
			"Only one pin per PE chip allowed.",
			NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}

	const Core::Resource rsrcBy12(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected pins (ADC's).
	bool settling_delay_needed(false);
	for (Core::RsrcItemIter rItr(rsrcBy12); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		// Set number of samples.
		if (numSamples > MPT_MAX_ADC_SAMPLES) {
				std::ostringstream buff;
				buff << "Unacceptable number of samples requested from ADC (" << numSamples << ") ." ;
				UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
				buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
				return false;
		}
		unsigned int data(0);
		data = (PMU_ADC_CSR_SMPL_WE | (((numSamples - 1) << PMU_ADC_CSR_SMPL_OFFSET) & PMU_ADC_CSR_SMPL));
		reg.write(PMU_ADC_CSR, data);

		// reset the measure register
		reg.write(PMU_ADC, PMU_ADC_TRIGGERED | PMU_ADC_ADC_READ_WE);

		// Set the ADC input mux.  Select 1 of 12 channels, relative to current PE
		// & ADC.
#if 0
		// As of Functional spec v0.135, channel selection is now handled
		// using the resource mask.
		unsigned int portRelativeId = (*rItr).getInstrRelativeId() % MPT_NUM_CHANNELS_PER_PE;
		data = (PMU_ADC_CSR_CH_WE | ((portRelativeId << PMU_ADC_CSR_CH_OFFSET) & PMU_ADC_CSR_CH));
		reg.write(PMU_ADC_CSR, data);
#endif

		// Read the current state of the ADC input relays.  If the inputs are
		// already connected to the cal bus (and not PMU Aux/Mon), then we have
		// been here before, and we can skip the register write (and the
		// associated settling delay).
		if(relayControlActive){
		   bool skipWrite = false;
		   data = reg.read(CAL_SWITCH_CTL);

		   switch(measMode){
		   case ADC_MEASURE_VOLTAGE:
		      if (((data & CAL_SWITCH_CTL_CCAL) != 0) &&
			  ((data & CAL_SWITCH_CTL_PE_VREF_DIV_2) == 0) &&
			  ((data & CAL_SWITCH_CTL_PE_G8) == 0) &&
			  ((data & CAL_SWITCH_CTL_PE_G4) == 0) ){
			 skipWrite = true;
		      }
		      break;
		   case ADC_MEASURE_CURRENT:
		      if (((data & CAL_SWITCH_CTL_CCAL) != 0) &&
			  ((data & CAL_SWITCH_CTL_PE_VREF_DIV_2) != 0) &&
			  ((data & CAL_SWITCH_CTL_PE_G8) == 0) &&
			  ((data & CAL_SWITCH_CTL_PE_G4) != 0) ){
			 skipWrite = true;
		      }
		      break;
		   default:
		      std::ostringstream buff;
		      buff << "Illegal ADC Measure Mode requested (" << measMode << ") ." ;
		      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
				      buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
		      return false;
		      break;
		   }

		   // Set PE connection, gain control, and measure mode relays.
		   if(!skipWrite){
		      data  = (CAL_SWITCH_CTL_CCAL_WE | CAL_SWITCH_CTL_CCAL);
		      data |= measMode;
		      reg.write(CAL_SWITCH_CTL, data);
		      settling_delay_needed = true;
		   }
		}
	}  // for rItr

	// check for all writes complete
	CheckLevelsBusy(rsrcBy12);

	// Insert one relay settling delay after all switches have been set.  Analog
	// switches have a settling delay < 25 uSec (per Anup Kumar).  The delay
	// associated with current range change can be up to 5 msec, but there are
	// no current measurements involved here.
	if (settling_delay_needed) {
	   MicroSecDelay::wait(25);
// 		MicroSecDelay::wait(10.0e3);
	}

	TIME.Wait(measDelay); //user supplied delay

	// Start ADC conversion simultaneously, on all selected ADC's.  There is no
	// broadcast write in the PCIe bus architecture.  You can write to all
	// instances (resources) on a single board, but multiple boards must be
	// handled sequentially.  With that said, iterating through all selected
	// boards should be fairly quick.  For slot iteration purposes, rsrcBy12
	// should be just as good as an "all pins" resource.
	for (Core::SlotRsrcIter sItr(rsrcBy12); !sItr.atEnd(); ++sItr) {
		// sItr represents a resource group for the current slot.  Therefore, the
		// ResourcePusher will address all resources on the current slot/board.
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());

		// disable the MV calfactor use in the FPGA
		reg.write(ADC_CAL_MODE, (ADC_CAL_MODE_ADC_CAL_INH_WE | ADC_CAL_MODE_ADC_CAL_INH));

		// TBD: add a work-around fix for the glitch issue. Need to remove when FPGA is fixed.
		reg.write(PE_CEN_MON_CTL, 0x0c30000);

        reg.write(ADC_MEAS_P, ADC_MEAS_P_ADR_RESET); //point to start of memory -- CWLEE

		// check for busy status
		Core::RegisterBus &regBus((*sItr).getRegisterBus());
		Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
		Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
		if (!hwc.isSimMode())
			adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
		reg.waitForTag(adcTag);

		reg.write(PMU_ADC_CSR, PMU_ADC_CSR_GO);
	}

	// If running in sim, copy the caller-supplied simulated value to the
	// results.  Do not attempt to read the ADC convert complete status.
	if (Core::TesterBusIf::isSimMode()) {
		results = simValue;
		return true;
	}

	// Check for ADC conversion complete on all selected ADC's (Tag read).
	// The register to poll is LVL_STATUS, bit field ADC_BUSY.  Then, read the
	// ADC results data.
	UTL::RWFloatS1DIter resultsItr = results.Begin();

	CheckLevelsBusy(rsrcBy12);

	for (Core::SlotRsrcIter sItr(rsrcBy12); !sItr.atEnd(); ++sItr) {

	   // Read samples from each ADC sequentially.  This will push data onto
	   // the vector in the same order that resources appear in the resource
	   // list, which should be the same order that pins appear in the filtered
	   // utl_IPinML pin list.  This is why the API description says
	   // 	 "Specifying more than one pin on the same PE is considered an error."
	   // Read from register PMU_ADC, LSB weight is read from file PHX_MP1.h.

	   int thisSlot = sItr.getSlotId();

	   double gainArray[LTXC::MAX_PORT_PER_BOARD_MP1];
	   double offsetArray[LTXC::MAX_PORT_PER_BOARD_MP1];
	   int CalDataDarray_index = 0;
	   Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));
	   LTXC::MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	   int port_number;
	   for(port_number = 0; port_number < LTXC::MAX_PORT_PER_BOARD_MP1; port_number++) {
	      // first element in the D array is offset and second element is gain
	      if (measMode == ADC_MEASURE_VOLTAGE){
		 offsetArray[port_number] = 	caldata.adcTransfer.adc.getElement()[MP1::ADC_GAIN_V][port_number].getD(CalDataDarray_index);
		 gainArray[port_number]   =	caldata.adcTransfer.adc.getElement()[MP1::ADC_GAIN_V][port_number].getD(CalDataDarray_index+1);
	      }else{
		 offsetArray[port_number] =	caldata.adcTransfer.adc.getElement()[MP1::ADC_GAIN_I][port_number].getD(CalDataDarray_index);
		 gainArray[port_number]   =	caldata.adcTransfer.adc.getElement()[MP1::ADC_GAIN_I][port_number].getD(CalDataDarray_index+1);
	      }
	   }
	   int Array_Index = 0;
	   for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
	      //FS = 6.0
	      //Vmid = 1.5
	      //Vmin = Vmid - (FS/2)
	      //lvl = code*FS/65535 + Vmin

	      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	      reg.setResource(hwc.getResource());
	      unsigned int data (reg.read(PMU_ADC));
	      double float_data = (data & 0xFFFF);
	      double gain(1.0),offset(0);


	      double FS = (measMode == ADC_MEASURE_VOLTAGE) ? 6.0 : 1.118923;
	      double Vmid = (measMode == ADC_MEASURE_VOLTAGE) ? 1.5 : 0.0;
	      double Vmin = Vmid - (FS/2);
	      float_data = float_data*FS/65535 + Vmin;

	      //apply gain and offset cal values to float_data.
	      gain =  gainArray[Array_Index];
	      offset =  offsetArray[Array_Index];

#         if (DISPLAY_SAMPLES)
          std::cout<<"-------------------------------------"<<std::endl;
          std::cout<<std::dec<<"slot = "<<(*rItr).getSlotId()<<" channel = "<<(*rItr).getInstrRelativeId()<<std::endl;
          std::cout<<"-------------------------------------"<<std::endl;

      	  std::cout<<"ADC Meas Mem"<<std::endl;
          reg.write(ADC_MEAS_P, ADC_MEAS_P_ADR_RESET); //point to start of memory

          for(int ii = 0; ii < numSamples; ii++){
	          unsigned int rdData = reg.read(ADC_MEAS) & ADC_MEAS_DAT;
	          double       vMeas  = (rdData * FS / 65535) + Vmin;
	          std::cout<<"sample "<<ii+1<<" = 0x"<<std::hex<<rdData<<std::dec<<" = "<<vMeas<<std::endl;
          }
      	  std::cout<<"offset="<<offset<<" gain="<<gain<<std::endl;
      	  std::cout<<"data=(meas-offset)/gain"<<std::endl;
#         endif

	      Array_Index++;
	      float_data = (float_data - offset) / gain;

	      *resultsItr = float_data;
	      ++resultsItr;
	   }  // for rItr
	}  // for sItr

	// Do not open/restore the ADC input relays.  That's the responsibility of
	// the diag "cleanup" function.  We want to leave the hardware settings in a
	// suitable state for debugging at a datalog breakpoint.

	for (Core::SlotRsrcIter sItr(rsrcBy12); !sItr.atEnd(); ++sItr) {
		// sItr represents a resource group for the current slot.  Therefore, the
		// ResourcePusher will address all resources on the current slot/board.
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());

		// enable the MV calfactor use in the FPGA
		reg.write(ADC_CAL_MODE, ADC_CAL_MODE_ADC_CAL_INH_WE);
	}

	return true;
}

void TornadoDcvUtil::readADCVoltageMeasureAndMaxMin(utl_IPinML pins,
     unsigned numSamples,
     FloatS1D& results,
     FloatS1D  simValue,
	 FloatS1D& maxSample,
	 FloatS1D& minSample,
     double    measDelay,
     bool      relayControlActive   )
{
   readADCMeasureAndMaxMin(pins, numSamples, results, simValue, maxSample, minSample, measDelay, relayControlActive, ADC_MEASURE_VOLTAGE);
}

bool TornadoDcvUtil::readADCMeasureAndMaxMin(utl_IPinML pins,
     unsigned numSamples,
     FloatS1D& results,
     FloatS1D  simValue,
	 FloatS1D& maxSample,
	 FloatS1D& minSample,
     double    measDelay,
     bool      relayControlActive,
     AdcMeasureMode measMode	    )
{
	//	bool verify = false;
 	// Iterate through each board represented in the pin list.
	// Translate utl_IPinML to Core::Resource
	//GenericDlog::useRegistry(MPT_vrf_Registry);

	//
	// Each Pin Electronics block contains 12 pins, and there is one pair of
	// PPMU bus relays per PE block.
	// Treat duplicated pins (2 or more pins per PE) as an error.  This is
	// particularly important in readADCVoltageMeasure(), because the elements
	// in the "results" vector need to align with the elements in the input pin
	// list.
	if (checkDuplicatePins(pins)) {
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			"Duplicate pins when calling TornadoDcvUtil::readADCVoltageMeasure."
			"Only one pin per PE chip allowed.",
			NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}

	const Core::Resource rsrcBy12(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected pins (ADC's).
	bool settling_delay_needed(false);
	for (Core::RsrcItemIter rItr(rsrcBy12); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		// Set number of samples.
		if (numSamples > MPT_MAX_ADC_SAMPLES) {
				std::ostringstream buff;
				buff << "Unacceptable number of samples requested from ADC (" << numSamples << ") ." ;
				UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
				buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
				return false;
		}
		unsigned int data(0);
		data = (PMU_ADC_CSR_SMPL_WE | (((numSamples - 1) << PMU_ADC_CSR_SMPL_OFFSET) & PMU_ADC_CSR_SMPL));
		reg.write(PMU_ADC_CSR, data);

		// reset the measure register
		reg.write(PMU_ADC, PMU_ADC_TRIGGERED | PMU_ADC_ADC_READ_WE);

		// Set the ADC input mux.  Select 1 of 12 channels, relative to current PE
		// & ADC.
#if 0
		// As of Functional spec v0.135, channel selection is now handled
		// using the resource mask.
		unsigned int portRelativeId = (*rItr).getInstrRelativeId() % MPT_NUM_CHANNELS_PER_PE;
		data = (PMU_ADC_CSR_CH_WE | ((portRelativeId << PMU_ADC_CSR_CH_OFFSET) & PMU_ADC_CSR_CH));
		reg.write(PMU_ADC_CSR, data);
#endif

		// Read the current state of the ADC input relays.  If the inputs are
		// already connected to the cal bus (and not PMU Aux/Mon), then we have
		// been here before, and we can skip the register write (and the
		// associated settling delay).
		if(relayControlActive){
		   bool skipWrite = false;
		   data = reg.read(CAL_SWITCH_CTL);

		   switch(measMode){
		   case ADC_MEASURE_VOLTAGE:
		      if (((data & CAL_SWITCH_CTL_CCAL) != 0) &&
			  ((data & CAL_SWITCH_CTL_PE_VREF_DIV_2) == 0) &&
			  ((data & CAL_SWITCH_CTL_PE_G8) == 0) &&
			  ((data & CAL_SWITCH_CTL_PE_G4) == 0) ){
			 skipWrite = true;
		      }
		      break;
		   case ADC_MEASURE_CURRENT:
		      if (((data & CAL_SWITCH_CTL_CCAL) != 0) &&
			  ((data & CAL_SWITCH_CTL_PE_VREF_DIV_2) != 0) &&
			  ((data & CAL_SWITCH_CTL_PE_G8) == 0) &&
			  ((data & CAL_SWITCH_CTL_PE_G4) != 0) ){
			 skipWrite = true;
		      }
		      break;
		   default:
		      std::ostringstream buff;
		      buff << "Illegal ADC Measure Mode requested (" << measMode << ") ." ;
		      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
				      buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
		      return false;
		      break;
		   }

		   // Set PE connection, gain control, and measure mode relays.
		   if(!skipWrite){
		      data  = (CAL_SWITCH_CTL_CCAL_WE | CAL_SWITCH_CTL_CCAL);
		      data |= measMode;
		      reg.write(CAL_SWITCH_CTL, data);
		      settling_delay_needed = true;
		   }
		}
	}  // for rItr

	// check for all writes complete
	CheckLevelsBusy(rsrcBy12);

	// Insert one relay settling delay after all switches have been set.  Analog
	// switches have a settling delay < 25 uSec (per Anup Kumar).  The delay
	// associated with current range change can be up to 5 msec, but there are
	// no current measurements involved here.
	if (settling_delay_needed) {
	   MicroSecDelay::wait(25);
// 		MicroSecDelay::wait(10.0e3);
	}

	TIME.Wait(measDelay); //user supplied delay

	// Start ADC conversion simultaneously, on all selected ADC's.  There is no
	// broadcast write in the PCIe bus architecture.  You can write to all
	// instances (resources) on a single board, but multiple boards must be
	// handled sequentially.  With that said, iterating through all selected
	// boards should be fairly quick.  For slot iteration purposes, rsrcBy12
	// should be just as good as an "all pins" resource.
	for (Core::SlotRsrcIter sItr(rsrcBy12); !sItr.atEnd(); ++sItr) {
		// sItr represents a resource group for the current slot.  Therefore, the
		// ResourcePusher will address all resources on the current slot/board.
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());

		// disable the MV calfactor use in the FPGA
		reg.write(ADC_CAL_MODE, (ADC_CAL_MODE_ADC_CAL_INH_WE | ADC_CAL_MODE_ADC_CAL_INH));

		// TBD: add a work-around fix for the glitch issue. Need to remove when FPGA is fixed.
		reg.write(PE_CEN_MON_CTL, 0x0c30000);

        reg.write(ADC_MEAS_P, ADC_MEAS_P_ADR_RESET); //point to start of memory -- CWLEE

		// check for busy status
		Core::RegisterBus &regBus((*sItr).getRegisterBus());
		Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
		Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
		if (!hwc.isSimMode())
			adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
		reg.waitForTag(adcTag);

		reg.write(PMU_ADC_CSR, PMU_ADC_CSR_GO);
	}

	// If running in sim, copy the caller-supplied simulated value to the
	// results.  Do not attempt to read the ADC convert complete status.
	if (Core::TesterBusIf::isSimMode()) {
	    FloatS1D maxValue(pins.GetNumPins(), 0.006);
	    FloatS1D minValue(pins.GetNumPins(), 0.002);

		results   = simValue;
		maxSample = maxValue;
		minSample = minValue;
		return true;
	}

	// Check for ADC conversion complete on all selected ADC's (Tag read).
	// The register to poll is LVL_STATUS, bit field ADC_BUSY.  Then, read the
	// ADC results data.
	UTL::RWFloatS1DIter resultsItr = results.Begin();
	UTL::RWFloatS1DIter maxItr     = maxSample.Begin();
	UTL::RWFloatS1DIter minItr     = minSample.Begin();

	CheckLevelsBusy(rsrcBy12);

	for (Core::SlotRsrcIter sItr(rsrcBy12); !sItr.atEnd(); ++sItr) {

	   // Read samples from each ADC sequentially.  This will push data onto
	   // the vector in the same order that resources appear in the resource
	   // list, which should be the same order that pins appear in the filtered
	   // utl_IPinML pin list.  This is why the API description says
	   // 	 "Specifying more than one pin on the same PE is considered an error."
	   // Read from register PMU_ADC, LSB weight is read from file PHX_MP1.h.

	   int thisSlot = sItr.getSlotId();

	   double gainArray[LTXC::MAX_PORT_PER_BOARD_MP1];
	   double offsetArray[LTXC::MAX_PORT_PER_BOARD_MP1];
	   int CalDataDarray_index = 0;
	   Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));
	   LTXC::MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	   int port_number;
	   for(port_number = 0; port_number < LTXC::MAX_PORT_PER_BOARD_MP1; port_number++) {
	      // first element in the D array is offset and second element is gain
	      if (measMode == ADC_MEASURE_VOLTAGE){
		 offsetArray[port_number] = 	caldata.adcTransfer.adc.getElement()[MP1::ADC_GAIN_V][port_number].getD(CalDataDarray_index);
		 gainArray[port_number]   =	caldata.adcTransfer.adc.getElement()[MP1::ADC_GAIN_V][port_number].getD(CalDataDarray_index+1);
	      }else{
		 offsetArray[port_number] =	caldata.adcTransfer.adc.getElement()[MP1::ADC_GAIN_I][port_number].getD(CalDataDarray_index);
		 gainArray[port_number]   =	caldata.adcTransfer.adc.getElement()[MP1::ADC_GAIN_I][port_number].getD(CalDataDarray_index+1);
	      }
	   }
	   int Array_Index = 0;
	   for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
	      //FS = 6.0
	      //Vmid = 1.5
	      //Vmin = Vmid - (FS/2)
	      //lvl = code*FS/65535 + Vmin

	      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	      reg.setResource(hwc.getResource());
	      unsigned int data (reg.read(PMU_ADC));
	      double float_data = (data & 0xFFFF);
	      double gain(1.0),offset(0);


	      double FS = (measMode == ADC_MEASURE_VOLTAGE) ? 6.0 : 1.118923;
	      double Vmid = (measMode == ADC_MEASURE_VOLTAGE) ? 1.5 : 0.0;
	      double Vmin = Vmid - (FS/2);
	      float_data = float_data*FS/65535 + Vmin;

	      //apply gain and offset cal values to float_data.
	      gain =  gainArray[Array_Index];
	      offset =  offsetArray[Array_Index];

#         if (DISPLAY_SAMPLES)
          std::cout<<"-------------------------------------"<<std::endl;
          std::cout<<std::dec<<"slot = "<<(*rItr).getSlotId()<<" channel = "<<(*rItr).getInstrRelativeId()<<std::endl;
          std::cout<<"-------------------------------------"<<std::endl;

      	  std::cout<<"ADC Meas Mem"<<std::endl;
#         endif
          reg.write(ADC_MEAS_P, ADC_MEAS_P_ADR_RESET); //point to start of memory

          double max = -999999.0;
		  double min =  999999.0;
          for(int ii = 0; ii < numSamples; ii++){
	          unsigned int rdData = reg.read(ADC_MEAS) & ADC_MEAS_DAT;
	          double       vMeas  = (rdData * FS / 65535) + Vmin;

	          vMeas = (vMeas - offset) / gain;

			  if (vMeas > max) max = vMeas;
			  if (vMeas < min) min = vMeas;
#             if (DISPLAY_SAMPLES)
	          std::cout<<"sample "<<ii+1<<" = 0x"<<std::hex<<rdData<<std::dec<<" = "<<vMeas<<std::endl;
#             endif
          }

#         if (DISPLAY_SAMPLES)
      	  std::cout<<"offset="<<offset<<" gain="<<gain<<std::endl;
      	  std::cout<<"data=(meas-offset)/gain"<<std::endl;
#         endif

	      Array_Index++;
	      float_data = (float_data - offset) / gain;

	      *resultsItr = float_data;
	      *maxItr = max;
	      *minItr = min;

	      ++resultsItr;
	      ++maxItr;
	      ++minItr;
	   }  // for rItr
	}  // for sItr

	// Do not open/restore the ADC input relays.  That's the responsibility of
	// the diag "cleanup" function.  We want to leave the hardware settings in a
	// suitable state for debugging at a datalog breakpoint.

	for (Core::SlotRsrcIter sItr(rsrcBy12); !sItr.atEnd(); ++sItr) {
		// sItr represents a resource group for the current slot.  Therefore, the
		// ResourcePusher will address all resources on the current slot/board.
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());

		// enable the MV calfactor use in the FPGA
		reg.write(ADC_CAL_MODE, ADC_CAL_MODE_ADC_CAL_INH_WE);
	}

	return true;
}

//Reset ADC relays to system default values. To be used to cleanup after readADCVoltageMeasure()
bool  TornadoDcvUtil::resetAdcInput(utl_IPinML pins){
	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Translate utl_IPinML to Core::Resource
	PinGroupFilter filtGrpBy12(pins, MPT_NUM_CHANNELS_PER_PE);
	utl_IPinML pinGrpBy12(filtGrpBy12.PinMLGroup());
	const Core::Resource rsrcBy12(pinGrpBy12.GetFilteredTesterBusResource());
	const Core::Resource rsrcByPin(pins.GetFilteredTesterBusResource());

	for (Core::SlotRsrcIter sItr(rsrcBy12); !sItr.atEnd(); ++sItr) {
	   //There is one set of ADC input relays per PE/ADC block.
	   unsigned int data(CAL_SWITCH_CTL_CCAL_WE | 0x0); //connect ADC to PMU Aux-mon

	   // Define HWContext and register once, before writing to registers.
	   Core::HWContext::ResourcePusher pushit(hwc, *sItr);
	   reg.setResource(hwc.getResource());

	   reg.write(CAL_SWITCH_CTL, data);
	}
	for (Core::SlotRsrcIter sItr(rsrcByPin); !sItr.atEnd(); ++sItr) {
	   Core::HWContext::ResourcePusher pushit(hwc, *sItr);
	   reg.setResource(hwc.getResource());

	   // enable the MV calfactor use in the FPGA - this is disabled in readADCVoltageMeasure
  	   reg.write(ADC_CAL_MODE, ADC_CAL_MODE_ADC_CAL_INH_WE);
	}
	return(true);
}

// Returns true if hardware is busy, false if not busy.
bool TornadoDcvUtil::CheckLevelsBusy(const LTXC::Core::Resource &rsrc)
{
	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

	// If running in sim, return false (not busy)
  if (UTL_SYSTEMDIAG::IsSimulationMode()) {
		return false;
	}

	// Check for ADC/DAC/PE/RLY busy status. The register to poll
  // is LVL_STATUS, bit field ADC_BUSY, DAC_BUSY, PE_BUSY, RLY_BUSY.

	// Loop through all slots.
	for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		Core::Resource res(*sItr);
		Core::RegisterBus& regBus(*res.currRegisterBus());
		// Tie the register obj to the Register bus for the current slot/board.
		// 'reg' serves here as an access point into the RegisterBus object.
		// The register address (function code) is irrelevant.
		reg.setRegisterBus(regBus);

		// Create a status item (i.e. object) that looks at the status bit in
		// the CSR.  LVLBSY is defined in MP1Module.cpp (config driver).
		Core::HwStatus::ItemPtr statusItem = regBus.getStatusItem("LVLBSY");

		// Define a tag associated with the CSR bits of interest.  This will be
		// an event tag, where the event is "all bits clear".  The tag mechanism
		// will wait up to 'timeout' usec for the bits to clear.  This will work
		// in regular execution, or in a sequence.
		unsigned int timeout = 10000; // in microseconds
		Core::HwStatus::TagPtr tag = reg.getTag(0 /*delay*/);
		tag->append(Core::HwStatus::Event(statusItem, Core::HwStatus::IsClear),
                timeout);

		// This will wait for each tag (i.e. each slot) sequentially.  I'm not
		// sure how to wait for all slots in parallel.
		reg.waitForTag(tag);

    // Check timeout
    if (statusItem->isSet()) {
      return true;  // timeout
    }

	}  // for sItr

	return false;
}

// Connect ADC to Cal Bus
void TornadoDcvUtil::connectADCToCalBus(utl_IPinML pins,TornadoPpmuConnections state)
{

	// Iterate through each board represented in the pin list.
	// Translate utl_IPinML to Core::Resource

	// each Pin Electronics block contains 12 pins, and there is one pair of
	// PPMU bus relays per PE block.
	PinGroupFilter filtGrpBy12(pins, MPT_NUM_CHANNELS_PER_PE);
	utl_IPinML pinGrpBy12(filtGrpBy12.PinMLGroup());
	const Core::Resource rsrcBy12(pinGrpBy12.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrcBy12); !rItr.atEnd(); ++rItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());
		// To reduce the possibility of hot-switching relays, control relays first
		// when closing (turning on).  Control relays last when opening.
		if (state == PPMU_CONNECT) {
			// Set the BD_CHF and BD_CHS relays.
			reg.write(CAL_SWITCH_CTL, state);
		}
		else {  // DISCONNECT
			reg.write(CAL_SWITCH_CTL, state);
		}
	}  // for rItr
}

