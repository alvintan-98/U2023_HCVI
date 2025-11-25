/***************************************************************************
    Copyright (C) LTX Corporation 2002. All rights reserved.

    Module: EV_TextDlog.cxx

    Created: Mark Zimarowski  February 15, 2002

    Purpose:
         This file contains enVision datalog member functions.

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_TextDlog.hxx>

EV_TextDlog::
EV_TextDlog(const char *text, boolean ext_flag)
  : EV_DlogHeaderBase (EV_DLText)
{
    extended_only = ext_flag;
    dlog_text = dlog_strcpy(text);
}


EV_TextDlog::~EV_TextDlog ()
{
    if (dlog_text)
        free (dlog_text);
}

/* ***************************************************************************** */

boolean EV_TextDlog::
DoUserDlog(unsigned32 filter_bits, boolean)
{
    // Generate dlog Text only when datalog filter is ON
    // SPR124816 - option to use the behavior prior to SPR117543
    if (datalog_control().output_text_fails_only())
    {
        return (filter_bits & (EV_DLOG_ON_ALL | EV_DLOG_NO_ENGR)) ? TRUE : FALSE;
    }
    else
    {
        return (filter_bits & EV_DLOG_ON_ALL) ? TRUE : FALSE;
    }
}


void EV_TextDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->Text(*this, file, immediate);
}


void EV_TextDlog::
DebugDump ()
{
    fprintf (stderr, "\n\nText:\n");
    EV_DlogHeaderBase::DebugDump ();
}

///////////////////////////////////////////////////////////////////////////////
// Automatic file management stuff...
//

boolean EV_TextDlog::
CheckFileOpenEvent()
{
    // Always open a new dlog file for this event.
    return TRUE;
}

boolean EV_TextDlog::
CheckFileCloseEvent()
{
    // Never close a dlog file for this event.
    return FALSE;
}

//
///////////////////////////////////////////////////////////////////////////////
