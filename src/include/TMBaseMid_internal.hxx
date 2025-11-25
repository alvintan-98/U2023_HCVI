#ifndef TMBASEMID_INTERNAL_HXX
#define TMBASEMID_INTERNAL_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: TMBaseMid_internal.hxx - Header file for the Base Test Method Mid
			stuff that does not need to be seen by test methods.
			break from TMBaseMid_internal.hxx

	Created: Shelley Jeng, July 12, 1993

 ***************************************************************************/

#include <Mid.hxx>
#include <TMBaseMid.hxx>
#include <Mid_internal.hxx>

#define CADENCE_PROC_ICON "Cadence.pm"
#define CADENCE_METHOD_ICON "Cadence_tm.pm"
#define CADENCE_PROC_OBSOLETE_ICON "Cadence_obsolete.pm"
#define CADENCE_METHOD_OBSOLETE_ICON "Cadence_tm_obsolete.pm"

/*****************************************************************************************************
				EVO_TMBaseMid
 *****************************************************************************************************/

class evm_TMBaseMidData;

class EVO_TMBaseMid : public EVO_BaseMid
{
    
  public:
    EVO_TMBaseMid(evm_TMBaseMidData &tm_basemid, ev_type);
    EVO_TMBaseMid(const char* name, ev_type);
    
    EVM_FocusCal GetFocusCal() { return FocusCal; } /* Note that FocusCal can NEVER be EVM_DEFAULT_CAL */
    int IncAOACount(int index) { return ++AOACount[index]; }
    
    virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;
    
    evm_TMBaseMidData* GetMidPtr() const	{ return (evm_TMBaseMidData*) EVO_BaseMid::GetMidPtr(); };
    
  private:
    EVM_FocusCal FocusCal;
    IntArray AOACount;

};
 

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

