//-----------------------------------------------------------------------------
// system_diag_registers.cpp
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------

#include <map>

// unison
//#ifndef UNISON_H
//#include <Unison.h>		// global definitions 
//#endif

#ifndef UNISON_H
//	Note : same sentinel as Unison.h, so only one or the other gets used
#include "UnisonDiagnosticDrivers.h"
#endif

#ifndef SYSTEM_DIAG_H
#endif

#ifndef UNISON_DRIVER_DIAG_H
#include "UnisonDriverDiag.h"
#endif



#define DEBUG_PRINT 1
#undef  DEBUG_PRINT

using namespace UTL;
//-----------------------------------------------------------------------------
// VARIABLES
//-----------------------------------------------------------------------------

// property manager pointer
extern UTL_PROPERTY_MANAGER* SystemPropertyManager;



// This overload allows specification of register address as an unsigned int.
UnsignedS UTL_SYSTEMDIAG::ReadRegister(UnsignedS regAddr,
      IntS slot, IntS segment, UnsignedS sim)
{
   IDRIVER_TRACE();

   if ( TesterSimulated() )
   {
      return sim;
   }

   UnsignedS value;
   SYSTEM_DCV_REGISTER_ACCESS_STRUCT  regAccessStruct(
         SYSTEM_DCV_REG_ACCESS_READ, regAddr, slot, segment, value);

   // This could just as easily be a call to WriteProperty.  The important
   // thing is that the 'action' member in the struct ==
   // SYSTEM_DCV_REG_ACCESS_READ.
   SystemPropertyManager->ReadProperty(SYSTEM_PR_DCV_REGISTER_ACCESS,
      regAccessStruct);

   value = regAccessStruct.getData();

   return value;
}


// This overload allows specification of register address as an unsigned int.
void UTL_SYSTEMDIAG::WriteRegister(UnsignedS regAddr,
      IntS slot, IntS segment, UnsignedS value)
{
   IDRIVER_TRACE();

   SYSTEM_DCV_REGISTER_ACCESS_STRUCT  regAccessStruct(
         SYSTEM_DCV_REG_ACCESS_WRITE, regAddr, slot, segment, value);

   SystemPropertyManager->WriteProperty(SYSTEM_PR_DCV_REGISTER_ACCESS,
      regAccessStruct);

}

