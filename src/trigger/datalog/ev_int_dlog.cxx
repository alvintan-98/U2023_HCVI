/***************************************************************************
        Copyright (C) LTX 1992-2001. All rights reserved.

        Module: ev_int_dlog.cxx

        Created: Ivy Chow April 29, 1992

        Purpose: Contains member functions for EV_PinsDlog class

        History:
           1-31-97  JFA  Added support for TEST name.
           2-09-99  vas  Added missing function definition for GetTestColTitle() (LTXun02468)
           7-19-99  vas  Deleted engineering unit suffix in format (LTXun04939)
           8-19-99  rst  change exec_fp[xx] to get_execfp(xx) because of possible NULL pointer.
           7- 3-01  jfa  Add datalog message support.
 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_IntDlog.hxx>

EV_IntDlog::EV_IntDlog(IntDlogMode mode)
  : EV_DlogParamBase(EV_DLTestInt),
    unit(NULL),
    log_msg(NULL),
    Mode(mode)
{
}

EV_IntDlog::~EV_IntDlog()
{
    delete [] unit;
    delete [] log_msg;
}

void EV_IntDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestInt(*this, file, immediate);
}

void EV_IntDlog::
DebugDump()
{
    fprintf(stderr,"\n\nTEST_INT:\n");
    EV_DlogHeaderBase::DebugDump();
    fprintf(stderr,"unit=%s\n", EV_NS(unit));
}

