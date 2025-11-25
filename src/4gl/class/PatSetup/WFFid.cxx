/*
  Confidential and Proprietary.  Copyright 2007 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file contains definition for the WFFid class
  Created:      01/09/07 Niraj Rangwala
  Source:       /vobs/src/4gl/class/PatSetup/WFFid.cxx

*/

#ifndef WFFID_HXX
#endif

#ifndef TESTPROG_HXX
#include <TestProg.hxx>
#endif

// ---------------------------------------------------------------------------

bool ev_WFF_Deallocate (int format_id)
{
    bool return_value = false;
    UNO_WaveformFormat *WFFPtr = EV_CURTP -> GetWaveformFormatObject (format_id);
    if ((WFFPtr != NULL) && (WFFPtr -> IsUserDefined () == true)) {
	return_value = true;
	delete WFFPtr;
	// Note: deletion of UNO_WaveformFormat would unregister itself from UNO_FormatSet
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool ev_WFF_Deallocate (UNO_WaveformFormat *WFFPtr)
{
    bool return_value = false;
    if ((WFFPtr != NULL) && (WFFPtr -> IsUserDefined () == true)) {
	return_value = true;
	delete WFFPtr;
	// Note: deletion of UNO_WaveformFormat would unregister itself from UNO_FormatSet
    }
    return (return_value);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

EV_WFFid::
EV_WFFid () :
    waveformformat_index (EV_INVALID_WFFID)
{
}

// ---------------------------------------------------------------------------

EV_WFFid::
EV_WFFid (int format_id) :
    waveformformat_index (format_id)
{
}

// ---------------------------------------------------------------------------

EV_WFFid::
EV_WFFid (const char *format_set_name, const char *format_name) :
    waveformformat_index (EV_INVALID_WFFID)
{
    const UNO_WaveformFormat *WFFPtr = EV_CURTP -> GetWaveformFormatObject (format_set_name, format_name);
    if (WFFPtr != NULL) {
	waveformformat_index = WFFPtr -> GetFormatId ();
    }
}

// ---------------------------------------------------------------------------

UNO_WaveformFormat *EV_WFFid::
GetData () const
{
    UNO_WaveformFormat *return_value = NULL;
    if (waveformformat_index >= 0) {
	return_value = EV_CURTP -> GetWaveformFormatObject (waveformformat_index);
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

const char *EV_WFFid::
GetFormatName () const
{
    const char *return_value = NULL;
    const UNO_WaveformFormat *WFFPtr = GetData ();
    if (WFFPtr != NULL) {
	return_value = WFFPtr -> GetFormatName ();
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool EV_WFFid::
IsUserDefined () const
{
    bool return_value = false;
    const UNO_WaveformFormat *WFFPtr = GetData ();
    if (WFFPtr != NULL) {
	return_value = WFFPtr -> IsUserDefined ();
    }
    return (return_value);
}
// ---------------------------------------------------------------------------
