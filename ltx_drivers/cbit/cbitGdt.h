//---------------------------------------------------------------------------------------------------------------------
// CbitGdt.h
//---------------------------------------------------------------------------------------------------------------------
#ifndef CBIT_GDT_H
#define CBIT_GDT_H


//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#ifndef GDT_INSTRUMENT_HXX
#include <GDT_Instrument.hxx>
#endif
/*
#include <time.h>
#include "InitTester.h"
#include "tester_resource.h"
#include "StepBusIo.h"
*/

//---------------------------------------------------------------------------------------------------------------------
// CLASS CbitGdt
//---------------------------------------------------------------------------------------------------------------------
class CbitGdt : public EVD_GDTInstrument
{
  public :

    CbitGdt()
      {}
    ~CbitGdt()
      {}

    int IsPinIdValid        (int resource)                     
      { return 1; }

    int Initialize          (void);

    int ApplyProperties     (const EVD_GDTPinIdArray &pins);

    int GetProperties       (const EVD_GDTPinIdArray &pins);

    int PropertyCheck       (const EVD_GDTPinIdArray &pins);

    int DoOperation         (int, const EVD_GDTPinIdArray &pins);

};

// This is used by extm_new_init() in /vobs/ltx_sys/tc_drivers/extm_wrapper_engine.c
// The name of the function must be <driver_name>_gdt_instance
// Where <driver_name> must be the same as in /vobs/ltx_libs/include/extm.h
// extern "C" is required to be able to see the symbol using dlsym
extern "C" EVD_GDTInstrument* cbit_gdt_instance(void);

#endif
