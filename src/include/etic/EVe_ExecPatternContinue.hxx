//
// Copyright (C) 1999 LTX Corporation
//       ALL RIGHTS RESERVED
//
// Author: Vincent Schommer 
//
// Module: EVe_ExecPatternContinue.hxx
//
// Created: September 21, 1999
//
// Description:
//
// History:
//
//     9-22-99  vas  Initial version
//    11-17-03  GLM  Added validate function.

#ifndef EVE_EXEC_PATTERN_CONTINUE_HXX
#define EVE_EXEC_PATTERN_CONTINUE_HXX

#include <etic/BaseEtic.hxx>
#include "string.h"
#include "UTL_CommonPatExec.h"


class EVe_ExecPatternContinue : public EVe_BaseEtic
{
  public:
    EVe_ExecPatternContinue(int patt_index,
			    EV_Pgid pgid,
			    const ev_MinorId& minor_id,
			    const char *file,
			    unsigned32 line);
    virtual void FormatBreakBefore(char *,int) const;

  private:
    int	                   PatIndex;
    EV_Pgid                PinDef;
    EVe_TestPatternsResult Returns;

    ETIC_DECLARATIONS(EVe_ExecPatternContinue);
};


#if !TPA

extern void Execute_Pattern_Continue (const ev_MinorId& minor_id,
				      const char *source_file,
				      unsigned32 line_num);
extern void
execute_pattern_continue(const ev_MinorId& minor_id = ev_MinorId::NIL,
			 const char *source_file = __FILE__,
			 unsigned32 line_num = __LINE__);

boolean
validate_execute_pattern_continue( const char *method_name,
                                   boolean runtime,
                                   const ev_MinorId& minor_id = ev_MinorId::NIL,
			           const char *source_file = __FILE__,
			           unsigned32 line_num = __LINE__);

#endif

#endif
