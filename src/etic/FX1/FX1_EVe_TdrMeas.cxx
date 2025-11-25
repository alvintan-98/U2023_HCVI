/****************************************************************************
  
   Created:   Dinesh Kumar
   
   Module:    FX1_EVe_TdrMeas.cxx

   Description:

   History:
    
******************************************************************************/
#include <etic/EVe_TdrMeas.hxx>
#include <evIterator.hxx>
#include <math.h>
#include <FX1_tester_specific.hxx>

#if defined(TPA)
#include <rtts_macros.h>
#include <tpa_context.h>
#include <rtts_stubs.h>
#endif

#if defined(TPA)

void EVe_TdrMeas::
Execute()
{
    // Not supported on FX1 tester.
}

#endif  // defined(TPA)
