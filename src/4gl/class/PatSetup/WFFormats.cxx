/*
  Confidential and Proprietary.  Copyright 2007 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file is the definition file for the Format section used by PatSetup class.
  Created:      01/09/07 Niraj Rangwala
  Source:       /vobs/src/4gl/class/PatSetup/WFFormats.cxx

*/

#ifndef WF_FORMATS_HXX
#endif

#ifndef WFFID_HXX
#include <WFFid.hxx>
#endif

#ifndef TESTPROG_HXX
#endif

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

const char *GetWaveformFormatTypeName (evWaveformFormatType format_type)
{
    const char *return_value = "InvalidFormatType";
    switch (format_type) {
	case evwft_DriveFormat:   return_value = "DriveFormat";   break;
	case evwft_CompareFormat: return_value = "CompareFormat"; break;
    }
    return (return_value);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Struct : evEventUsage definitions
// ---------------------------------------------------------------------------

void evEventUsage::
DebugDump (FILE *fout, int /* indent */) const
{
    fprintf (fout, "NumDriveMarkers = %d, NumCompareMarkers = %d\n", NumDriveMarkers, NumCompareMarkers);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Struct : evDrvCmpMarkerUsage definitions
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

void evDrvCmpMarkerUsage::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "%sDrvMarkers: ", EV_NS(BaseSharedObject::Indent (indent)));
    DrvMarkers.DebugDump (fout, indent + 1);
    fprintf (fout, "%sCmpMarkers: ", EV_NS(BaseSharedObject::Indent (indent)));
    CmpMarkers.DebugDump (fout, indent + 1);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class : EVO_WaveformFormat definitions
// ---------------------------------------------------------------------------

EVO_WaveformFormat::
EVO_WaveformFormat (void) :
    BaseSymbol (EV_WAVEFORM_FORMAT),
    formatId (EV_INVALID_WFFID),
    formatType (evwft_InvalidFormat),
    formatName (),
    numEvents (0),
    eventIds (BASE_SHARED_SHMINFO, (int8)UTL_FIRST_STATE, 4),
    eventNames (BASE_SHARED_SHMINFO, 4),
    formatFlag (EVW_FMT_USER_DEFINED)
{
    // Register the current format object to the global lookup service.
    // Update the formatId by value returned from its registeration
    // UDIG formatId = EV_CURTP -> RegisterWaveformFormatObject (this);
}

// ---------------------------------------------------------------------------

EVO_WaveformFormat::
EVO_WaveformFormat (const char *fmtName) :
    BaseSymbol (fmtName, EV_WAVEFORM_FORMAT),
    formatId (EV_INVALID_WFFID),
    formatType (evwft_InvalidFormat),
    formatName (fmtName, BASE_SHARED_SHMINFO),
    numEvents (0),
    eventIds (BASE_SHARED_SHMINFO, (int8)UTL_FIRST_STATE, 4),
    eventNames (BASE_SHARED_SHMINFO, 4),
    formatFlag (EVW_FMT_USER_DEFINED)
{
    // Register the current format object to the global lookup service.
    // Update the formatId by value returned from its registeration
    // UDIG formatId = EV_CURTP -> RegisterWaveformFormatObject (this);
}

// ---------------------------------------------------------------------------

EVO_WaveformFormat::
EVO_WaveformFormat (const char *fmtName, evWaveformFormatType fmtType) :
    BaseSymbol (fmtName, EV_WAVEFORM_FORMAT),
    formatId (EV_INVALID_WFFID),
    formatType (fmtType),
    formatName (fmtName, BASE_SHARED_SHMINFO),
    numEvents (0),
    eventIds (BASE_SHARED_SHMINFO, (int8)UTL_FIRST_STATE, 4),
    eventNames (BASE_SHARED_SHMINFO, 4),
    formatFlag (EVW_FMT_USER_DEFINED)
{
    // Register the current format object to the global lookup service.
    // Update the formatId by value returned from its registeration
    // UDIG formatId = EV_CURTP -> RegisterWaveformFormatObject (this);
}

// ---------------------------------------------------------------------------

EVO_WaveformFormat::
~EVO_WaveformFormat ()
{
    // Unregister the current format object from the global lookup service
    // UDIG EV_CURTP -> UnregisterWaveformFormatObject (this);
    // Reset the formatId only after unregister has happen
    formatId = EV_INVALID_WFFID;
    formatType = evwft_InvalidFormat;
    formatName.free ();
    numEvents = 0;
    eventIds.Zap ();
    int num_event_names = eventNames.LargestDefined () + 1;
    for (int ii = 0; ii < num_event_names; ii++) {
	sm_chrptr &eventName = eventNames[ii];
	if (eventName.dref () != NULL) {
	    eventName.free ();
	    eventName.SetNull ();
	}
    }
    formatFlag = EVW_FMT_VIRGIN;
}

// ---------------------------------------------------------------------------

EVO_WaveformFormat::
operator int () const
{
    return formatId;
}

// ---------------------------------------------------------------------------

evWaveformFormatType EVO_WaveformFormat::
GetWaveformFormatType () const
{
    return formatType;
}

// ---------------------------------------------------------------------------

bool EVO_WaveformFormat::
SetWaveformFormatType (evWaveformFormatType format_type)
{
    bool return_value = false;
    if ((format_type != formatType) && (IsUserDefined () == true)) {
	return_value = true;
	formatType = format_type;
	// Remove all the events for the current format object, leave the names
	eventIds.Zap ();
	ResetFormatFlag (EVW_FMT_EVENT_TYPE_NEEDS_RESOLVE);
	numEvents = eventNames.LargestDefined () + 1;
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

const char *EVO_WaveformFormat::
GetFormatName () const
{
    return (formatName.dref ());
}

// ---------------------------------------------------------------------------

int EVO_WaveformFormat::
GetNumEvents () const
{
    return (numEvents);
}

// ---------------------------------------------------------------------------

UTL_StateType EVO_WaveformFormat::
GetEvent (int index) const
{
    UTL_StateType return_value = (UTL_StateType)(eventIds.GetDefault ());
    if ((index >= 0) && (index < numEvents)) {
	return_value = (UTL_StateType)(eventIds[index]);
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool EVO_WaveformFormat::
SetEvent (int index, UTL_StateType event)
{
    bool valid_event = false;
    if ((index >= 0) && (IsUserDefined () == true)) {
	switch (formatType) {
	    case evwft_DriveFormat:
		// HELP: Which all are valid drive events!! UTL_HasDrive (...) does not return true for all drive events.
		valid_event = true; // ((UTL_HasDrive (event) == TRUE) || (event == UTL_DR_P) || (event == UTL_XCARE)) ? true : false;
		break;
	    case evwft_CompareFormat:
		// HELP: Which all are valid comare events!! UTL_HasCompare (...) does not return true for all compare events.
		valid_event = true; // ((UTL_HasCompare (event) == TRUE) || (event == UTL_DR_OFF) || (event == UTL_NO_STATE)) ? true : false;
		break;
	    case evwft_InvalidFormat: {
		valid_event = true;
		// HELP: Which all are valid drive events!! UTL_HasDrive (...) does not return true for all drive events.
		if ((UTL_HasDrive (event) == TRUE) || (event == UTL_DR_P)) {
		    valid_event = SetWaveformFormatType (evwft_DriveFormat);
		}
		// HELP: Which all are valid comare events!! UTL_HasCompare (...) does not return true for all compare events.
		else if ((UTL_HasCompare (event) == TRUE) || (event == UTL_DR_OFF)) {
		    valid_event = SetWaveformFormatType (evwft_CompareFormat);
		}
		break;
	    }
	} // switch (formatType)
	if ((valid_event) && (eventIds[index] != (int)event)) {
	    eventIds[index] = (int)event;
	    SetFormatFlag (EVW_FMT_EVENT_TYPE_NEEDS_RESOLVE);
	    if (index >= numEvents) {
		numEvents = index + 1;
	    }
	} // if (valid_event)
    } // if ((index >= 0) && ...)
    return valid_event;
}

// ---------------------------------------------------------------------------

const char *EVO_WaveformFormat::
GetEventName (int index) const
{
    const char *return_value = NULL;
    if ((index >= 0) && (index < numEvents)) {
	return_value = eventNames[index].dref ();
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool EVO_WaveformFormat::
SetEventName (int index, const char *event_name)
{
    bool return_value = false;
    if ((index >= 0) && (IsUserDefined () == true)) {
	return_value = true;
	eventNames[index].strcpy (event_name, eventNames.GetDebugInfo ());
	if (index >= numEvents) {
	    numEvents = index + 1;
	}
    }
    return (return_value);
}


// ---------------------------------------------------------------------------

bool EVO_WaveformFormat::
IsUserDefined () const
{
    return (HasFormatFlag (EVW_FMT_USER_DEFINED));
}

// ---------------------------------------------------------------------------

bool EVO_WaveformFormat::
HasFormatFlag (EVW_FMT_USAGE   bits) const
{
    return (((formatFlag & bits) != EVW_FMT_VIRGIN) ? true : false);
}

// ---------------------------------------------------------------------------

bool EVO_WaveformFormat::
IsFormatUsed () const
{
    return (HasFormatFlag (EVW_FMT_FORMAT_USED));
}


// ---------------------------------------------------------------------------

void EVO_WaveformFormat::
DebugDump__vtl (FILE *fout, unsigned int indent, const char *) const
{
    fprintf (fout, "%sDebugDump of %s - %s:\n", EV_NS(Indent (indent)), EV_NS(ev_GetTypeStr (GetType ())), EV_NS(GetName ()));
    BaseSymbol::DebugDump__vtl (fout, indent + 1 );
    fprintf (fout, "\n");
    fprintf (fout, "%sformatId: %d\n", EV_NS(Indent (indent)), formatId);
    fprintf (fout, "%sformatType: %d - %s\n", EV_NS(Indent (indent)), (int) formatType, EV_NS(GetWaveformFormatTypeName (formatType)));
    fprintf (fout, "%sformatName: %s\n", EV_NS(Indent (indent)), EV_NS(formatName.dref ()));
    fprintf (fout, "%snumEvents: %d\n", EV_NS(Indent (indent)), numEvents);
    for (int ii = 0; ii < numEvents; ii++) {
	UTL_StateType event_id = GetEvent (ii);
	const char *event_name = GetEventName (ii);
	fprintf (fout, "%seventIds[%d]: %d - %s, EventName: %s\n", EV_NS(Indent (indent + 1)), ii, (int) event_id, EV_NS(UTL_StateName (event_id)), EV_NS(event_name));
    }
    fprintf (fout, "%suserDefiend: %s, IsFormatUsed: %s, formatFlag: 0x%x\n", 
                   EV_NS(Indent (indent)), EV_NS(IsUserDefined () ? "true" : "false"), 
                   EV_NS(IsFormatUsed () ? "true" : "false"), formatFlag);
    fprintf (fout, "\n");
    fprintf (fout, "%sEnd of DebugDump of %s - %s\n", EV_NS(Indent (indent)), EV_NS(ev_GetTypeStr (GetType ())), EV_NS(GetName ()));
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
