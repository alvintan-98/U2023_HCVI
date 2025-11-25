/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_ComparatorSearch.cpp
//
// Purpose: Level Search function for use by MP1 diags.
//
// History:
//   20131022 LMullen   Created
//
//////////////////////////////////////////////////////////////////////////


#include "XDB/Phoenix/derived/registers/PHX_MP1.h"              // Register address definitions
#include "libdiags/DcvUtils/DcvRegisterBitSearch.h"             // for RegisterBitSearchStep
#include "dev/UTLPropertyManager.h"

using namespace DCV;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

using namespace std;

using namespace LTXC::PHX_MP1::SEG1::PAT;
// using namespace LTXC::PHX_MP1::SEG0::CPIN;

#ifndef   DEBUG
static bool debug_build(false);
#else  /* DEBUG */
static bool debug_build(true);
#endif /* DEBUG */

//*************************************************************************

class MP1_THREF_SearchStep : public DCV::RegisterBitSearchStep
{
public:
	// SetupStep() is called once per board to program the comparator threshold.
	// Implements the mandatory pure-virtual method of the base class.
	// Return true=success, false otherwise.
	virtual bool SetupStep(const utl_IPinML &zonePins, int zoneVal)
	{
		PinML pins = UTL_GetPinMLFromPgid(zonePins.GetPgid());
		DIGITAL.SetVoh(pins, zoneVal * LSB);
		return true;
	}

	// Execute() is called once, after SetupStep().
	// it waits for all posted delays, then waits for an (analog) settling delay.
	// This is an optional virtual method of the base class.
	virtual bool ExecuteStep(void)
	{
		 const double settlingDelay(50E-6); // in seconds
	//	const double settlingDelay(500E-6); // in seconds
		bool status = DCV::RegisterBitSearchStep::ExecuteStep(); // waits for posted delays
		TIME.Wait(settlingDelay);  
		return status;
	}

	// Constructor
	MP1_THREF_SearchStep(
		const utl_IPinML   &iPins
	)
	: RegisterBitSearchStep(
		/* iPins               */ iPins,
		/* pins_per_hotzone    */ 1, // One hotzone per board
		/* lsb                 */ CMP_TH_REF_VAL_LSB,
		/* status_reg_addr     */ PE_CH_FLG_STAT,
		/* status_reg_bits     */ PE_CH_FLG_STAT_RAW_CA,
		/* status_reg_expected */ 0,
		/* numSamples          */ 5, //was 30
    /*LINEAR_STEP_ZONE_PADDING */ 9  // number of steps to add to the hotzone on both sides when doing linear search.
	) {};

	// Destructor
	virtual ~MP1_THREF_SearchStep() {};
};


//*************************************************************************
// MPT_ComparatorSearch()
//   - Sets the default parameters for RegisterBitZoneSearch(),
//     which finds the hotzone using binary search,
//     then gets the per-pin values using linear search.
//   - Replaces RunCompSearch()
//
// Parameters
//   - iPins    : in  : pins to be searched
//   - startVal : in  : start voltage for searching
//   - stopVal  : in  : stop voltage for searching
//   - result   : out : per-pin values

bool MPT_ComparatorSearch(const utl_IPinML &iPins, double startVal, double stopVal, FloatS1D &srch_result)
{
	MP1_THREF_SearchStep thref_step(iPins);

	//disable constraint checking for comparator so that we can search the edges of the user range
	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(false);

	if (startVal < -0.6) {
		if (debug_build)
			std::cout << "MPT_ComparatorSearch: Overriding searchStart ("
				<< startVal << "V) with " << -0.6 << "V" << std::endl;
		startVal = -0.6;
	}
	if (stopVal < -0.6) {
		if (debug_build)
			std::cout << "MPT_ComparatorSearch: Overriding searchStop ("
				<< stopVal << "V) with " << -0.6 << "V" << std::endl;
		stopVal = -0.6;
	}
	if (startVal > 3.4) {
		if (debug_build)
			std::cout << "MPT_ComparatorSearch: Overriding searchStart ("
				<< startVal << ") with " << 3.4 << "V" << std::endl;
		startVal = 3.4;
	}
	if (stopVal > 3.4) {
		if (debug_build)
			std::cout << "MPT_ComparatorSearch: Overriding searchStop ("
				<< stopVal << "V) with " << 3.4 << "V" << std::endl;
		stopVal = 3.4;
	}

	bool ok = RegisterBitZoneSearch(
		/* search_step             */ thref_step,
		/* searchBegin             */ static_cast<int>(startVal / CMP_TH_REF_VAL_LSB),
		/* searchEnd               */ static_cast<int>(stopVal / CMP_TH_REF_VAL_LSB),
		/* searchResult            */ srch_result);

	//enable constraint checking
	drvMgr->GetDriver("digital")->GetPropertyManager()->SetPropertyValidation(true);

	return ok;

}; // end MPT_ComparatorSearch()


