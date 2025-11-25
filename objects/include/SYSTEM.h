
#if !defined(_SYSTEM_H_)
#define _SYSTEM_H_

#include "Unison.h"         // /vobs/source/include
#include "dev/PinSupport.h"     //  for int utl_IPinML;

#include "UDSTask.h"       // It's probably a bad idea to include UDSTask.h
                           // from SYSTEM.h, but it appears to be necessary
                           // to get the declaration for UDS::DiagStatus.

// Unison generic driver for non-instrument specific stuff.
class SYSTEM {
public:

   //
   virtual ~SYSTEM()  {};				 // Virtual destructor
   static void InitDMDTask(const StringS &Taskname, utl_IPinML pinList);  // calls the 'init' function in the legacy DMD task, in the physical driver
   static void CleanupDMDTask(const StringS &Taskname, utl_IPinML pinList);  // calls the cleanup function in the legacy DMD task, in the physical driver
   static UDS::DiagStatus CallDMDTask(const StringS &Taskname, utl_IPinML pinList);  // calls the 'execute' function in the legacy DMD task, in the physical driver


private:
};


#endif
