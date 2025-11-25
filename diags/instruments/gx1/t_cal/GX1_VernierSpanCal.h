#pragma once

/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
 
#include "dev/DcvTaskBase.h"
#include "libdiags/DcvUtils/DcvZoneSearch.h"

class GX1_VernierSpanCal : public LTXC::DCVAPI::DcvTaskBase
{
public:

	void	InitParams(const utl_IPinML& iPins);
	void	GetParams();

	bool	debug_datalog;
	bool	debug_search;
	int		verbose;
	int		vrf_max_point;
	int		vrf_min_point;
	int		vrf_point_count;
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML& Pins);
};


namespace DCV {

class SpanCalSearchStep : public DcvSearchStep
{
private:
	unsigned int      pattern_number;
	unsigned int      vern_span_reg;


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
	SpanCalSearchStep(
		const utl_IPinML         &iPins,
		unsigned int              pins_per_hotzone,
		double                    lsb,
		unsigned int              span_reg
	)
	: DcvSearchStep(iPins, pins_per_hotzone, 1, lsb),
	  vern_span_reg(span_reg)
	{};

	//----------------------------------
	virtual ~SpanCalSearchStep() {};

	//----------------------------------
	virtual bool SetupStep();

	//----------------------------------
	virtual bool ExecuteStep();

	//----------------------------------
	// GetSampleCounts() reads the per-pin statusRegister "samplesPerExec" times,
	// for all of the pins in zonePins.
	// Implements the mandatory pure-virtual method of the base class.
	virtual void GetSampleCounts(const utl_IPinML &zonePins, UTL::UnsignedS1D &zoneCounts);
}; // end class SearchStep


bool SpanCalZoneSearch(
	DCV::SpanCalSearchStep &search_step,
	int                     searchBegin,      // must result in the "lo" (minimum count) state
	int                     searchEnd,        // must result in the "hi" (maximum count) state
	UTL::FloatS1D           &searchResult);

}; // end namespace DCV
