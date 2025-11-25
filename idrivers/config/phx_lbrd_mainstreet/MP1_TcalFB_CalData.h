#pragma once
/*************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The classes declared here provide access to the calibration data for one
// timing cal fingerboard (hereafter referred to as "FB") through the Unison
// XML infrastructure

#include "core/instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {
namespace PHX_MP1 {
	
// Constants
unsigned int const NUM_CAL_NODES = 7;

class MP1_TcalFB_CalData : public Core::InstrCal
{
	public:

		// singleton.
		static MP1_TcalFB_CalData &reference(const Core::InstrumentModule &module,
				int calMode = Core::InstrCal::PREVIOUS_CALMODE);

		// The value this returns needs to change with the revision of the
		// structure.  The XML nature of the data (eeprom and file) should avoid
		// cal file parsing issues.  However, if revision mapping is needed at
		// "load" time, the developer can create a Core::CalData::RevHandler for
		// the associated cal element to provide translation.
		double getCalDataRevision() const;

		struct FactoryCal : public Core::InstrCal::Branch
		{
			FactoryCal(Core::InstrCal::Characterizer::List&);

			// Levels cal values for the FB comparators.  Just a single value is
			// needed; this is the value to be driven by the reference DAC when
			// connected to each comparator.
			Core::InstrCal::DArray levels;

			// Deskew cal data for the common nodes (AKA tied points) on the
			// fingerboard.  The values represent the offset between the composite
			// edge at the common node with respect to the trigger point (LE_7
			// clock output on the fingerboard).
			Core::InstrCal::DArray groupOffset;

			// This branch is factory cal only.  This implies that the cal data are
			// stored in EEPROM.
			bool isFactoryCal() const { return true; }
		};

		// sub-class members are declared as public, so the cal program(s) can
		// refer to them by name.
		FactoryCal factoryCal;

	private:
	MP1_TcalFB_CalData(const Core::InstrumentInfo&);
	virtual ~MP1_TcalFB_CalData();

	// Disallow copies of any kind.
	MP1_TcalFB_CalData(const MP1_TcalFB_CalData&);
	MP1_TcalFB_CalData &operator=(const MP1_TcalFB_CalData&);

};  // class MP1_TcalFB_CalData

}   // namespace PHX_MP1
}   // namespace LTXC
