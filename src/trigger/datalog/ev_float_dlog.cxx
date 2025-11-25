////////////////////////////////////////////////////////////////////////////////
//      Copyright (C) LTX 1992-2001. All rights reserved.
//
//      Module: ev_pins_dlog.cxx
//
//      Created: Ivy Chow April 29, 1992
//
//      Purpose: Contains member functions for EV_FloatDlog class
//
//      History:
//         1-31-97  JFA  Added support for TEST name.
//         3-15-97  RVH  Added Multiline Pin Group/Name fomatting, LTXtr08016
//         8-19-99  rst  change get_execfp(xx) to get_execfp(xx) because of possible NULL pointer.
//         7- 3-01  jfa  Add datalog message support.
////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include <stdlib.h> // Used by multiline pin name/group formats
#include <errno.h>  // Used by multiline pin name/group formats
#include <dlog/EV_FloatDlog.hxx>

/*************************************************
       Test_Float Datalog Event
 ************************************************/
EV_FloatDlog::
EV_FloatDlog(FloatDlogMode mode)
  : EV_DlogParamBase(EV_DLTestFloat),
    Mode(mode),
    unit(NULL),
    log_msg(NULL)
{
}

EV_FloatDlog::
~EV_FloatDlog()
{
    if ( unit ) 	free ( unit );
    if ( log_msg ) 	free ( log_msg );
	unit    = NULL;
	log_msg = NULL;
}

void EV_FloatDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestFloat(*this, file, immediate);
}

void EV_FloatDlog::
DebugDump()
{
    fprintf(stderr,"\n\nTEST_FLOAT:\n");
    EV_DlogParamBase::DebugDump();
    fprintf(stderr,"unit=%s\n", EV_NS(unit));
}

