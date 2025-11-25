//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_LastTest.hxx
// Created: Nov 21, 1994
// Description:
//
//     1-10-95  vas  Minor parameter revisions

#ifndef EVE_LASTTEST_HXX
#define EVE_LASTTEST_HXX

#include <etic/BaseEtic.hxx>

// Used to execute the last test etic, usually from within an EVe_Fifo.
class EVe_LastTest             
   : public EVe_BaseEtic
{
   public:
      EVe_LastTest(const char *file, unsigned32 line,
                   const ev_MinorId& minor_id = ev_MinorId::NIL);
      virtual void FormatBreakBefore(char *,int) const;
    
   private:

      boolean SuccessfulExec;

      ETIC_DECLARATIONS(EVe_LastTest);
};


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif
