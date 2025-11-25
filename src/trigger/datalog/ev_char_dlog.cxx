/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

    Module: ev_char_dlog.cxx

    Created: Brijendra Sharma April 28, 1993

    Purpose:
        This file contains enVision datalog member functions.

    History:
    9- 8-1995  -JFA-  Added Site number to main header.  Separated units between Dependent/Independent axis.
    9-21-1996  -JFA-  Changed output to CHAR stream.
    8-19-1999  -rst-  changed exec_fp[xx] to get_execfp(xx) because of possible NULL pointer.
   11- 6-2000  -JFA-  Allowed no Independent_axis.
    8-30-2002  -LDO-  Fixed text formatting output and correct missing first EVA syntax, adapter board pin name in characterization.

 ***************************************************************************/

#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <ev_datalog.hxx>

using namespace std;

#define TIME_STR_LEN 128   // needed for formatting date/time in DefaultCharacterizeFormat()

EV_CharacterizeDlog::
EV_CharacterizeDlog(bool allParams)
  : EV_DlogHeaderBase(EV_DLCharacterize),
    NumRows (0),
    NumColumns (0),
    ITitle (NULL),
    DTitle (NULL),
    RowPins (NULL),
    ColumnValues (NULL),
    Unit (NULL),
    IndepAxisUnit (NULL),
    Data (NULL),
    uFlowRow (0),
    uFlowObject (NULL),
    uFlowMethod (NULL),
    LineCharFromuFlow (FALSE),
    uFlowUnit (NULL),
    uFlowParameter (NULL),
    uFlowComment (NULL),
    displayAllParams(allParams)
{
    IParam[0] = DParam[0] = '\0';
}

boolean EV_CharacterizeDlog::
DoUserDlog(unsigned32 filter_bits, boolean)
{
    if ((filter_bits & EV_DLOG_ON_ALL)
        || (filter_bits & EV_DLOG_NO_ENGR))
    {
        return TRUE;
    }
    return FALSE;
}

void EV_CharacterizeDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->Characterize(*this, file, immediate);
}

void EV_CharacterizeDlog::
DebugDump ()
{
    dlog_fprintf (stderr, "\n\nCharacterize:\n");
    EV_DlogHeaderBase::DebugDump ();
}

EV_CharacterizeDlog::~EV_CharacterizeDlog()
{
    delete[] RowPins;
    delete[] ColumnValues;

    if (Data != NULL)
    {
        for (int ii = 0; ii < NumRows; ii++)
            delete[] Data[ii];
        delete[] Data;
    }

    delete[] uFlowUnit;
    delete[] uFlowParameter;
    delete[] uFlowComment;
}

/****************************************************************************** */
