/***************************************************************************
        Copyright (C) LTX 1992-2001. All rights reserved.

        Module: ev_pins_dlog.cxx

        Created: Ivy Chow April 29, 1992

        Purpose: Contains member functions for EV_PinsDlog class

        History:
         8-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible NULL pointer.
         7- 3-01  jfa   Add datalog message support.
 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include "ev_datalog.hxx"

EV_PinsDlog::
EV_PinsDlog()
  : EV_DlogFuncBase(EV_DLTestPins),
    log_msg(NULL)
{
}

EV_PinsDlog::~EV_PinsDlog()
{
    delete [] log_msg;
}

void EV_PinsDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestPins(*this, file, immediate);
}

void EV_PinsDlog::
DebugDump()
{
    fprintf(stderr,"\nTEST_PINS:\n");
    EV_DlogFuncBase::DebugDump();
}

