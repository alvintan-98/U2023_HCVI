//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_ExecutePatterns.hxx
// Created: Dec 17, 1994
// Description:
//
//     1-10-95  vas  Minor parameter revisions
//     5-17-95  JFA  Added Callback function declaration.
//    04-08-97  RST  Added AutoProfiler.
//    11-14-03  GLM  Added validate functions.

#ifndef EVE_EXECUTEPATTERNS_HXX
#define EVE_EXECUTEPATTERNS_HXX

#include <etic/BaseEtic.hxx>
#include <pattern_exec.hxx>

    
class EVe_ExecutePatterns
  : public EVe_BaseEtic
{
  public:
    EVe_ExecutePatterns(int patt_index,
		    EVP_TS_ExecMode exec_mode,
		    EVe_TestPatternsStruct *exec_info,
		    const ev_MinorId& minor_id,
		    const char *file,
                    unsigned32 line,
                    EV_Pgid precondition_pgid,
		    EVe_ExecPhase exec_phase = EVe_EXEC_ALL_PHASES);
    virtual void FormatBreakBefore(char *,int) const;
    // Routines to support phased execution - required for CCTest.
    virtual void UpdateCache(int section_id);
    virtual void UpdateFromCache(int section_id);
#if TPA
    void ExecuteTS ();

#endif
  private:
    int				PatIndex;
    boolean			OverrideFails;
    ev_PackedSiteInfo           EnabledSites;
    EVe_TestPatternsResult	Returns;
    EVe_TestPatternsStruct	ExecObj;
    EV_Pgid			PreConditionPgid;
    EVe_ExecPhase               Phase;  // represents execution phase - used when executed as a part of ConcurrentTest
    ETIC_DECLARATIONS(EVe_ExecutePatterns);
};


#if !TPA

extern void Execute_Patterns (int patt_index, boolean override_fails,
                 const ev_MinorId& minor_id,
                 const char *source_file,
                 unsigned32 line_num);

extern void Setup_Execute_Patterns (int patt_index,
		 EVP_TS_ExecMode exec_mode,
                 const ev_MinorId& minor_id,
                 const char *source_file,
                 unsigned32 line_num);

void execute_patterns(int patt_index, boolean override_fails,
		 const ev_MinorId& minor_id = ev_MinorId::NIL,
		 const char *source_file = __FILE__,
		 unsigned32 line_num = __LINE__);

void setup_execute_patterns (int patt_index,
		 const ev_MinorId& minor_id = ev_MinorId::NIL,
		 const char *source_file = __FILE__,
		 unsigned32 line_num = __LINE__);

// Phased versions of execute and setup_execute_patterns.

extern void Execute_Patterns (EVe_ExecPhase exec_phase,
			      int patt_index,
			      boolean override_fails,
			      const ev_MinorId& minor_id,
			      const char *source_file,
			      unsigned32 line_num);

extern void Setup_Execute_Patterns (EVe_ExecPhase exec_phase,
				    int patt_index,
				    EVP_TS_ExecMode exec_mode,
				    const ev_MinorId& minor_id,
				    const char *source_file,
				    unsigned32 line_num);

boolean validate_execute_patterns( const char *method_name,
                                   boolean runtime,
                                   const char *patt_index_name,      int patt_index, 
                                   const char *override_fails_name,  boolean override_fails,
		                   const ev_MinorId& minor_id = ev_MinorId::NIL,
		                   const char *source_file = __FILE__,
		                   unsigned32 line_num = __LINE__);

#endif

#endif
