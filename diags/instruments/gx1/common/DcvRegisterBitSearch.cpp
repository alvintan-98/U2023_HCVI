/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include <iomanip>
#include "libdiags/DcvUtils/DcvRegisterBitSearch.h"             // Class definition must be the first #include
#include "UnisonDiag.h"                                         // for DIGITAL.SetVoh()
#include "libdiags/DcvUtils/DcvUtils.h"                         // for DmaRead()


using namespace DCV;
using namespace LTXC;

namespace DCV {

//----------------------------------------------------------
// RegisterBitSearchStep::GetSampleCounts()
//   - reads the per-pin statusRegister "samplesPerExec" times,
//     for all of the pins in zonePins.
// Returns true if all of the samples on all of the pins have the expected value.
// Implements the mandatory pure-virtual method of the base class.
void RegisterBitSearchStep::GetSampleCounts(const utl_IPinML &zonePins, UnsignedS1D &zoneCounts)
{
	unsigned int numPins(zonePins.GetNumPins());
	zoneCounts.Resize(numPins);
	for (unsigned int zonePin = 0; zonePin < numPins; ++zonePin)
	{
		zoneCounts[zonePin] = 0;
	}
	UnsignedS1D regValues(numPins);
	for (unsigned int samples = 0; samples < samplesPerExec; ++samples)
	{
		DcvUtils::DmaRead(zonePins, statusReg, regValues);
#if DEBUG
		static int debug=0;
		if (debug & 1)
		{
                        utl_IPinMLIter pinItr = zonePins.Begin();
			for (unsigned int zonePin = 0; zonePin < numPins; ++zonePin, pinItr++) {
				unsigned int val = regValues[zonePin];
				std::cout
                                        << "Slot = " << (*pinItr).GetBoardSlot()
					<< ", regValue[" << zonePin << "] = 0x"
					<< std::hex << std::setfill('0') << std::setw(8) << val
					<< std::dec << std::setfill(' ') << std::endl;
			}
		}
		if (debug & 2)
		{
                        utl_IPinMLIter pinItr = zonePins.Begin();
			std::cout << "Slot = " << (*pinItr).GetBoardSlot() << ", regValues[] = ";
			for (unsigned int zonePin = 0; zonePin < numPins; ++zonePin) {
				unsigned int val = regValues[zonePin];
				std::cout << ((val & statusBits) ? '1' : '0');
			}
			std::cout << std::endl;
		}
#endif /* DEBUG */
		for (unsigned int zonePin = 0; zonePin < numPins; ++zonePin)
		{
			if ((regValues[zonePin] & statusBits) == statusBitsExpected) {
				++zoneCounts[zonePin];
			}
		}
	}
}

//----------------------------------------------------------

bool RegisterBitZoneSearch(
	DCV::RegisterBitSearchStep &searchStep,
	int                         searchBegin,      // must result in the "lo" (minimum count) state
	int                         searchEnd,        // must result in the "hi" (maximum count) state
	FloatS1D                   &searchResults)
{
	IntS1D zoneBottoms;
	IntS1D zoneTops;

	bool status = DcvSearchFindZoneBoundaries(
		/* DcvSearchStep    &search_step      */ searchStep,
		/* int               startValue       */ searchBegin,
		/* int               stopValue        */ searchEnd,
		/* unsigned int      resolution       */ 0x0001,
		/* unsigned int      num_samples      */ searchStep.samplesPerExec,
		/* IntS1D           &bottom_result    */ zoneBottoms,
		/* IntS1D           &top_result       */ zoneTops);

	status &= DcvLinearSearch (
		/* DcvSearchStep    &search_step      */ searchStep,
		/* IntS1D            startValue       */ zoneBottoms,
		/* IntS1D            stopValue        */ zoneTops,
		/* unsigned int      step_size        */ 1,
		/* unsigned int      num_samples      */ searchStep.samplesPerExec,
		/* FloatS1D         &result           */ searchResults);

	return status;

}; // end RegisterBitZoneSearch()

//----------------------------------------------------------

}; // end namespace DCV
