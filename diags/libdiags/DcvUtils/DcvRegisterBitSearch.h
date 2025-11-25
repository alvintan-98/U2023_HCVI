#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "DcvZoneSearch.h"
#include "core/testerbus/xdb/RegTypes.h"                        // for XDB::REG_ADDR_TYPE


namespace DCV {

//----------------------------------------------------------
// RegisterBitSearchStep
//   Use this when searching for a specific register bit(s) to be high (or low).
//   Typically used for comparator search
// Notes:
//   This is an intermediate base class derived from DCV::DcvSearchStep
//   Derived class must implement the DcvSearchStep pure-virtual method:
//     SetupStep(utl_IPinML &iPins, int zoneVal)
//   
class RegisterBitSearchStep : public DcvSearchStep
{
private:
	// StatusRegister and statusBitMask select which register, and which bits,
	// are used in GetSampleCounts() to read the comparator "above/below" signal.
	//
	//
    LTXC::XDB::REG_ADDR_TYPE  statusReg;               // Which register to observe
	unsigned int        statusBits;                    // Which bit in that register
	unsigned int        statusBitsExpected;            // Desired value

public:
	//----------------------------------
	// Constructor parameters:
	//   iPins              - Pins to be searched
	//   pins_per_hotzone   - pin grouping:
	//                          0 = all pins in one hotzone
	//                          non-zero = one zone per slot
	//   lsb                - the LSB of the start/stop (searched) values
	//   status_reg_addr    - which register to observe (read)
	//   status_reg_bits    - which bits in that register
	//   expected_value     - set this to the register value which will occur
	//                        at "stop" end of the search
	//   
	RegisterBitSearchStep(
		const utl_IPinML         &iPins,
		unsigned int              pins_per_hotzone,
		double                    lsb,
		LTXC::XDB::REG_ADDR_TYPE  status_reg_addr,     // PE::CMP_DIAG
		LTXC::XDB::REG_MASK_TYPE  status_reg_bits,     // PE::CMP_DIAG_CH
		LTXC::XDB::REG_MASK_TYPE  status_reg_expected, // PE::CMP_DIAG_CH (i.e. looking for a "1")
		unsigned int              numSamples,          // How many times to read the status_reg
		int nOfstepsToAddForLinearSearch=0             // by default add 0 steps to both ends of the search for the linear search.
	)
    : DcvSearchStep(iPins, pins_per_hotzone, numSamples, lsb, nOfstepsToAddForLinearSearch)
	, statusReg(status_reg_addr)
	, statusBits(status_reg_bits)
	, statusBitsExpected(status_reg_expected)
	{};

	//----------------------------------
	virtual ~RegisterBitSearchStep() {};

	//----------------------------------
	// SetupStep() must be implemented in the derived class.

	//----------------------------------
	// ExecuteStep() is inherited from the base class.

	//----------------------------------
	// GetSampleCounts() reads the per-pin statusRegister "samplesPerExec" times,
	// for all of the pins in zonePins.
	// Implements the mandatory pure-virtual method of the base class.
	virtual void GetSampleCounts(const utl_IPinML &zonePins, UTL::UnsignedS1D &zoneCounts);
}; // end class RegisterBitSearchStep


//----------------------------------------------------------
// RegisterBitZoneSearch()
//   Use this when searching for a specific register bit(s) to be high (or low).
//   Typically used for comparator search
// Notes:
//   Gets many parameters from RegisterBitSearchStep, above.
//   

bool RegisterBitZoneSearch(
	DCV::RegisterBitSearchStep &search_step,
	int                         searchBegin,      // must result in the "lo" (minimum count) state
	int                         searchEnd,        // must result in the "hi" (maximum count) state
	UTL::FloatS1D              &searchResult);

}; // end namespace DCV
