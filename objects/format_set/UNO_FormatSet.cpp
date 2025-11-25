////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////


#ifndef WFFID_HXX
#endif

#ifndef TESTPROG_HXX
#include <TestProg.hxx>
#endif

#include "EVRegExpr.hxx"

// DevelopmentTool (for SendChangedEvent)
#include "EventsAPI.h"

static const int defaultNumData = 1;

static const char* UNWF_VariationNames[] =
{
    "",
    "IOUnidirect",
    "IOBidirect"
};

static const char* UNWF_VariationNamesToDisplay[] =
{
    "",
    "Unidirect",
    "Bidirect"
};


static const char* UNWF_ParameterHelpInfo[] =
{
    // UNWF_PARAM_TYPE_UNDEF
    "",
    
    // UNWF_PARAM_TYPE_NAME
    "User name of the Format.\
\n\
\n\
Note: The format name must be unique within a FormatSet object.",

    // UNWF_PARAM_TYPE_NUMDATA
    "This field is used for number of data bits represented in format. \
This is so it can be matched with the AliasMap entry. \
\n\
\n\
Note: When the number of data bits is set to zero it will be available \
for use with all AliasMap data bit settings.",

    // UNWF_PARAM_TYPE_AVAILABLE
    "The field lists the comma separated digital instrument type for which the format definition is supported.\
\n\
i.e., D96 for DPIN96 digital.\
\n\
      FX  for FX1, FX2, FX-HS and FX-HV digital.\
\n\
      MP  for MPT digital.\
\n\
      GX  for Stinger digital.",

    // UNWF_PARAM_TYPE_VARIATION
    "This field is used for defining IOType variations. IO variation supported are:\
\n\
\nUnidirect: No IO event required. This will be the default selected when a \
Format is programmed for a Waveform on an Input or Output only pin. \
\n\
\n\
\nBidirect: IO event on both drive and compare or symmetrical IO events. \
This identifies that the IO event should precede the normal \
Format events. This will be the default selected when a Format is \
programmed for a Waveform on a Bidirect pin in the case that \
the IO default rule is not specified by the user in the Pin defaults.",

    // UNWF_PARAM_TYPE_ENTRY
    "This field is used for defining the entry state of the format waveform, \
which tells the software how to present the waveform in the GUI display. \
There is no timing specified for the entry event in the WaveformTable.\
\n\
\n\
Note: Limited event types (UnknownPrevious, DriveOn, DriveOff) are allowed as entry state.",

    // UNWF_PARAM_TYPE_EVENTS
    "This field lists arbitrary array of waveform events for the format. \
The edge names are user defined and must be unique within the format, as they are used for naming of the corresponding timing edges in WaveformTable. \
User will identify the events associated with each edge name for various IOType variations. \
Leaving an event undefined will indicate that the corresponding edge is not used for given IOType variation."

};

//------------------------------------------------------------------------------
// Class : UNO_WaveformFormat definitions
//------------------------------------------------------------------------------

UNO_WaveformFormat::
UNO_WaveformFormat (UNO_FormatSet *fmtSet) :
    BaseSharedObject (),
    formatId (EV_INVALID_WFFID),
    formatType (evwft_InvalidFormat),
    formatName (),
    numEvents (0),
    eventNames (BASE_SHARED_SHMINFO, 4),
    formatFlag (EVW_FMT_USER_DEFINED),
    formatSet(fmtSet),
    numData(defaultNumData),
    availabilityIO(BASE_SHARED_SHMINFO, 4),
    availabilityUpdated(false),
    eventIdsIOUnidirect (BASE_SHARED_SHMINFO, (int8)UNWF_EMPTY_EVENT, 4),
    eventIdsIOBidirect (BASE_SHARED_SHMINFO, (int8)UNWF_EMPTY_EVENT, 4)
{
    // Register the current format object to the FormatSet lookup service.
    // Update the formatId by value returned from its registeration
    if(!formatSet.IsNull())
        formatId = formatSet -> RegisterFormat (this);
        
    CreateEntryEvent();
}

// ---------------------------------------------------------------------------

UNO_WaveformFormat::
UNO_WaveformFormat (UNO_FormatSet *fmtSet, const char *fmtName) :
    BaseSharedObject (),
    formatId (EV_INVALID_WFFID),
    formatType (evwft_InvalidFormat),
    formatName (fmtName, BASE_SHARED_SHMINFO),
    numEvents (0),
    eventNames (BASE_SHARED_SHMINFO, 4),
    formatFlag (EVW_FMT_USER_DEFINED),
    formatSet(fmtSet),
    numData(defaultNumData),
    availabilityIO(BASE_SHARED_SHMINFO, 4),
    availabilityUpdated(false),
    eventIdsIOUnidirect (BASE_SHARED_SHMINFO, (int8)UNWF_EMPTY_EVENT, 4),
    eventIdsIOBidirect (BASE_SHARED_SHMINFO, (int8)UNWF_EMPTY_EVENT, 4)
{
    // Register the current format object to the FormatSet lookup service.
    // Update the formatId by value returned from its registeration
    if(!formatSet.IsNull())
        formatId = formatSet -> RegisterFormat(this);
        
    CreateEntryEvent();
}

// ---------------------------------------------------------------------------

UNO_WaveformFormat::
UNO_WaveformFormat (UNO_FormatSet *fmtSet, const char *fmtName, int insert_index) :
    BaseSharedObject (),
    formatId (EV_INVALID_WFFID),
    formatType (evwft_InvalidFormat),
    formatName (fmtName, BASE_SHARED_SHMINFO),
    numEvents (0),
    eventNames (BASE_SHARED_SHMINFO, 4),
    formatFlag (EVW_FMT_USER_DEFINED),
    formatSet(fmtSet),
    numData(defaultNumData),
    availabilityIO(BASE_SHARED_SHMINFO, 4),
    availabilityUpdated(false),
    eventIdsIOUnidirect (BASE_SHARED_SHMINFO, (int8)UNWF_EMPTY_EVENT, 4),
    eventIdsIOBidirect (BASE_SHARED_SHMINFO, (int8)UNWF_EMPTY_EVENT, 4)
{
    // Register the current format object to the FormatSet lookup service.
    // Update the formatId by value returned from its registeration
    if(!formatSet.IsNull())
        formatId = formatSet -> RegisterFormat(this, insert_index);
        
    CreateEntryEvent();
}

// ---------------------------------------------------------------------------

UNO_WaveformFormat::
UNO_WaveformFormat (UNO_FormatSet *fmtSet, const char *fmtName, evWaveformFormatType fmtType) :
    BaseSharedObject (),
    formatId (EV_INVALID_WFFID),
    formatType (fmtType),
    formatName (fmtName, BASE_SHARED_SHMINFO),
    numEvents (0),
    eventNames (BASE_SHARED_SHMINFO, 4),
    formatFlag (EVW_FMT_USER_DEFINED),
    formatSet(fmtSet),
    numData(defaultNumData),
    availabilityIO(BASE_SHARED_SHMINFO, 4),
    availabilityUpdated(false),
    eventIdsIOUnidirect (BASE_SHARED_SHMINFO, (int8)UNWF_EMPTY_EVENT, 4),
    eventIdsIOBidirect (BASE_SHARED_SHMINFO, (int8)UNWF_EMPTY_EVENT, 4)
{
    // Register the current format object to the FormatSet lookup service.
    // Update the formatId by value returned from its registeration
    if(!formatSet.IsNull())
        formatId = formatSet -> RegisterFormat(this);
        
    CreateEntryEvent();
}

// ---------------------------------------------------------------------------

UNO_WaveformFormat::
UNO_WaveformFormat (UNO_FormatSet *fmtSet, const UNO_WaveformFormat &other) :
    BaseSharedObject (),
    formatId (EV_INVALID_WFFID),
    formatType (evwft_InvalidFormat),
    formatName (),
    numEvents (0),
    eventNames (BASE_SHARED_SHMINFO, 4),
    formatFlag (EVW_FMT_USER_DEFINED),
    formatSet(fmtSet),
    numData(defaultNumData),
    availabilityIO(BASE_SHARED_SHMINFO, 4),
    availabilityUpdated(false),
    eventIdsIOUnidirect (BASE_SHARED_SHMINFO, (int8)UNWF_EMPTY_EVENT, 4),
    eventIdsIOBidirect (BASE_SHARED_SHMINFO, (int8)UNWF_EMPTY_EVENT, 4)
{
    // Register the current format object to the FormatSet lookup service.
    // Update the formatId by value returned from its registeration
    if(!formatSet.IsNull())
        formatId = formatSet -> RegisterFormat(this);

    formatType = other.GetWaveformFormatType();
	formatName.strcpy (other.GetFormatName(), BASE_SHARED_SHMINFO);
    formatFlag = other.GetFormatFlag();
    numEvents = other.GetNumEvents();
    for(int i=0; i<numEvents; i++)
    {
        eventNames[i].strcpy (other.GetEventName(i), eventNames.GetDebugInfo ());
        eventIdsIOUnidirect[i]     = other.GetEvent(i, UNWF_IO_UNIDIRECT);
        eventIdsIOBidirect[i] = other.GetEvent(i, UNWF_IO_BIDIRECT);
    }
    numData = other.GetNumData();
    availabilityUpdated = false;

    SetUserDefined(true);
}

// ---------------------------------------------------------------------------
UNO_WaveformFormat::
~UNO_WaveformFormat ()
{
    // Unregister the current format object from the FormatSet lookup service
    formatSet->UnregisterFormat(this);
    // Reset the formatId only after unregister has happen
    formatId = EV_INVALID_WFFID;
    formatType = evwft_InvalidFormat;
    formatName.free ();
    numEvents = 0;
    eventIdsIOUnidirect.Zap();
    eventIdsIOBidirect.Zap();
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

UNO_WaveformFormat::
operator int () const
{
    return formatId;
}

// ---------------------------------------------------------------------------

int UNO_WaveformFormat::
GetFormatId () const
{
    return formatId;
}

// ---------------------------------------------------------------------------

evWaveformFormatType UNO_WaveformFormat::
GetWaveformFormatType () const
{
    return formatType;
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::
SetWaveformFormatType (evWaveformFormatType format_type)
{
    availabilityUpdated = false;

    bool return_value = false;
    if ((format_type != formatType) && (IsUserDefined () == true)) {
	return_value = true;
	formatType = format_type;
	// Remove all the events for the current format object, leave the names
    eventIdsIOUnidirect.Zap();
    eventIdsIOBidirect.Zap();
	ResetFormatFlag (EVW_FMT_EVENT_TYPE_NEEDS_RESOLVE);
	numEvents = eventNames.LargestDefined () + 1;
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

const char *UNO_WaveformFormat::
GetFormatName () const
{
    return (formatName.dref ());
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::
SetFormatName (const char *name)
{
    availabilityUpdated = false;

    if(!formatSet.IsNull() && formatSet->GetFormat(name) != 0)
    {
        char buff[1024];
        snprintf (buff, 1024, "Format Set: FormatSet \"%s\" contains duplicate format definition name \"%s\". \
Unique user defined format definition names are expected within each FormatSet. \
Update the FormatSet to have unique user defined format definition names.",
            formatSet->GetName(), name);

        tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);

        return false;
    }

    EVRegExpr reg_expr ("[_a-zA-Z][_a-zA-Z0-9]*");
    if(!reg_expr.ExactMatch(name)) 
    {
        char buff[1024];
        snprintf (buff, 1024, "Format Set: FormatSet \"%s\" contains invalid format definition name \"%s\". \
Name rule is [_a-zA-Z][_a-zA-Z0-9]*.",
            formatName.dref(), formatSet->GetName());

        tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);

        return false;
    }

    bool return_value = false;
    if (IsUserDefined () == true) {
	return_value = true;
	formatName.strcpy (name, BASE_SHARED_SHMINFO);
    LTXC::UBI::Events::SendChangedEvent(formatSet.dref());
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

int UNO_WaveformFormat::
GetNumEvents () const
{
    return (numEvents);
}

// ---------------------------------------------------------------------------

UTL_StateType UNO_WaveformFormat::
GetEvent (int index, UNWF_IO_VARIATION variation) const
{
    UTL_StateType return_value = (UTL_StateType)(eventIdsIOUnidirect.GetDefault ());
    if ((index >= 0) && (index < numEvents))
    {
        switch( variation )
        {
            case UNWF_IO_UNIDIRECT:
                return_value = (UTL_StateType)(eventIdsIOUnidirect[index]);
                break;
            case UNWF_IO_BIDIRECT:
                return_value = (UTL_StateType)(eventIdsIOBidirect[index]);
                break;
        }
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::
SetEvent (int index, UNWF_IO_VARIATION variation, UTL_StateType event)
{
    availabilityUpdated = false;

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

    if (valid_event)
    {
        bool changed = false;
        switch( variation )
        {
            case UNWF_IO_UNIDIRECT:
                if(eventIdsIOUnidirect[index] != (int)event)
                {
                    eventIdsIOUnidirect[index] = (int)event;
                    changed = true;
                }
                break;
            case UNWF_IO_BIDIRECT:
                if(eventIdsIOBidirect[index] != (int)event)
                {
                    eventIdsIOBidirect[index] = (int)event;
                    changed = true;
                }
                break;
        }

        if(changed)
        {
            SetFormatFlag (EVW_FMT_EVENT_TYPE_NEEDS_RESOLVE);
            if (index >= numEvents) {
                numEvents = index + 1;
            }
            LTXC::UBI::Events::SendChangedEvent(formatSet.dref());
        }
    } // if (valid_event)
    } // if ((index >= 0) && ...)
    return valid_event;
}

// ---------------------------------------------------------------------------

UTL_TableWFType UNO_WaveformFormat::ConvertFormatType(evWaveformFormatType type)
{
    UTL_TableWFType return_value = UTL_AllWFTypes; 

    switch( type )
    {
        case evwft_DriveFormat:
            return_value = UTL_DriveWFType; 
            break;
        case evwft_CompareFormat:
            return_value = UTL_CompareWFType;
            break;
        default:
            return_value = UTL_AllWFTypes; 
    }

    return return_value;
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::SetEvent(int index, UNWF_IO_VARIATION variation, const char* event_str)
{
    availabilityUpdated = false;

    if(event_str==0 || !strcmp(event_str,""))
    {
        return SetEvent(index, variation, UNWF_EMPTY_EVENT);
    }

    bool return_value = false;

    UTL_StateType state = UTLEventState::NameToState((char*)event_str, ConvertFormatType(formatType) );
    if(state != UTL_LAST_STATE)
    {
        if(index!=0 || UTLEventState::ValidEntry(state))
        {
            if(UTLEventState::DataNum(state) <= numData)
            {
                return_value = SetEvent(index, variation, state);
            }
            else
            {
                char buff[1024];
                snprintf (buff, 1024, "Format Set: Format definition \"%s\" in FormatSet \"%s\" contains event description \"%s\" with data states number %d. \
Event descriptions should not have data states more than Num Data value of %d.",
                        formatName.dref(), formatSet->GetName(), event_str, UTLEventState::DataNum(state), numData);

                tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);

                return_value = false;
            }
        }
        else
        {
            char buff[1024];
            snprintf (buff, 1024, "Format Set: Format definition \"%s\" in FormatSet \"%s\" contains Entry event description \"%s\", which is not valid description for Entry event. \
Valid event descriptions for Entry event are \"On\", \"Off\", \"UnknownPrevious\".",
            formatName.dref(), formatSet->GetName(), event_str);
        
            tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);

            return_value = false;
        }
    }
    else
    {
        char buff[1024];
        snprintf (buff, 1024, "Format Set: Format definition \"%s\" in FormatSet \"%s\" contains event description \"%s\", which is not valid description for %s event. \
Valid event descriptions for %s are available in drop-down list in FormatSet editor.",
            formatName.dref(), formatSet->GetName(), event_str, formatType==evwft_DriveFormat?"Drive":"Compare", formatType==evwft_DriveFormat?"Drive":"Compare");

        tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);

        return_value = false;
    }

    return return_value;    
}

// ---------------------------------------------------------------------------

const char *UNO_WaveformFormat::
GetEventName (int index) const
{
    const char *return_value = NULL;
    if ((index >= 0) && (index < numEvents)) {
	return_value = eventNames[index].dref ();
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::
SetEventName (int index, const char *event_name)
{
    availabilityUpdated = false;

    if(index == 0)
        return false; // Entry event name is reserved
        
    if(strcmp(event_name, "")!=0 && FindEventIndex(event_name) != -1)
    {
        char buff[1024];
        snprintf (buff, 1024, "Format Set: Format definition \"%s\" in FormatSet \"%s\" contains duplicate event name \"%s\". \
Unique user defined event names are expected within each format definition as they are used \
for generating timing expression names. Update the format definition to have unique user defined event names.",
            formatName.dref(), formatSet->GetName(), event_name);

        tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);

        return false;
    }

    EVRegExpr reg_expr ("[_a-zA-Z][_a-zA-Z0-9]*");
    if(!reg_expr.ExactMatch(event_name)) 
    {
        char buff[1024];
        snprintf (buff, 1024, "Format Set: Format definition \"%s\" in FormatSet \"%s\" contains invalid event name \"%s\". \
Name rule is [_a-zA-Z][_a-zA-Z0-9]*.",
            formatName.dref(), formatSet->GetName(), event_name);

        tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);

        return false;
    }

    bool return_value = false;
    if ((index >= 0) && (IsUserDefined () == true)) {
	return_value = true;
	eventNames[index].strcpy (event_name, eventNames.GetDebugInfo ());
	if (index >= numEvents) {
	    numEvents = index + 1;
	}
    LTXC::UBI::Events::SendChangedEvent(formatSet.dref());
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::
InsertEventAndName (int index)
{
    availabilityUpdated = false;

    if(index == 0)
        return false; // Entry event always exists
        
    bool return_value = false;
    if ((index >= 0) && (index <= numEvents) && (IsUserDefined () == true)) {
	return_value = true;
    eventIdsIOUnidirect.Skootch(index);
    eventIdsIOBidirect.Skootch(index);
	eventNames.Skootch (index);
	SetFormatFlag (EVW_FMT_EVENT_TYPE_NEEDS_RESOLVE);
	numEvents++;
    LTXC::UBI::Events::SendChangedEvent(formatSet.dref());
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

void UNO_WaveformFormat::
CreateEntryEvent ()
{
    availabilityUpdated = false;

    eventIdsIOUnidirect.Skootch(0);
    eventIdsIOBidirect.Skootch(0);
	eventNames.Skootch (0);
	eventNames[0].strcpy ("Entry", eventNames.GetDebugInfo ());
	SetFormatFlag (EVW_FMT_EVENT_TYPE_NEEDS_RESOLVE);
	numEvents++;
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::
DeleteEventAndName (int index)
{
    availabilityUpdated = false;

    if(index == 0)
        return false; // Entry event always exists
        
    bool return_value = false;
    if ((index >= 0) && (index < numEvents) && (IsUserDefined () == true)) {
	return_value = true;
    eventIdsIOUnidirect.Squeeze(index);
    eventIdsIOBidirect.Squeeze(index);
	SetFormatFlag (EVW_FMT_EVENT_TYPE_NEEDS_RESOLVE);
	sm_chrptr &eventName = eventNames[index];
	if (eventName.dref () != NULL) {
	    eventName.free ();
	    eventNames.Squeeze (index);
	}
	numEvents--;
    LTXC::UBI::Events::SendChangedEvent(formatSet.dref());
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

int UNO_WaveformFormat::
FindEventIndex (const char *event_name) const
{
    int return_value = -1;
    if (event_name != NULL) {
	for (int index = 0; index < numEvents; index++) {
	    const char *handle = eventNames[index].dref ();
	    if (handle != NULL) {
		if (strcmp(handle, event_name) == 0) {
		    return_value = index;
		    break;
		}
	    }
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::
IsUserDefined () const
{
    return (HasFormatFlag (EVW_FMT_USER_DEFINED));
}

// ---------------------------------------------------------------------------

void UNO_WaveformFormat::
SetUserDefined (bool user_defined)
{
    availabilityUpdated = false;

    if ( user_defined == TRUE )
        SetFormatFlag ( EVW_FMT_USER_DEFINED );
    else
        ResetFormatFlag ( EVW_FMT_USER_DEFINED );
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::
HasFormatFlag (EVW_FMT_USAGE   bits) const
{
    return (((formatFlag & bits) != EVW_FMT_VIRGIN) ? true : false);
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::
IsFormatUsed () const
{
    return (HasFormatFlag (EVW_FMT_FORMAT_USED));
}

// ---------------------------------------------------------------------------

void UNO_WaveformFormat::
SetFormatUsed ()
{
    availabilityUpdated = false;

    SetFormatFlag ( EVW_FMT_FORMAT_USED );
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

void UNO_WaveformFormat::
DebugDump(FILE *fout, int indent) const
{
    fprintf (fout, "%sDebugDump of %s:\n", EV_NS(Indent (indent)), EV_NS(Id()));
    BaseSharedObject::DebugDump (fout, indent + 1 );
    fprintf (fout, "\n");
    fprintf (fout, "%sformatId: %d\n", EV_NS(Indent (indent)), formatId);
    fprintf (fout, "%sformatType: %d - %s\n", EV_NS(Indent (indent)), (int) formatType, EV_NS(GetWaveformFormatTypeName (formatType)));
    fprintf (fout, "%sformatName: %s\n", EV_NS(Indent (indent)), EV_NS(formatName.dref ()));
    fprintf (fout, "%sformatNumData: %d\n", EV_NS(Indent (indent)), numData);
    fprintf (fout, "%sformatAvailable IOUnidirect: %s\n", EV_NS(Indent (indent)), EV_NS(availabilityIO[UNWF_IO_UNIDIRECT].dref ()));
    fprintf (fout, "%sformatAvailable IOBidirect: %s\n", EV_NS(Indent (indent)), EV_NS(availabilityIO[UNWF_IO_BIDIRECT].dref ()));
    fprintf (fout, "%snumEvents: %d\n", EV_NS(Indent (indent)), numEvents);
    for (int ii = 0; ii < numEvents; ii++) {
        UTL_StateType event_id = GetEvent (ii, UNWF_IO_UNIDIRECT);
        const char *event_name = GetEventName (ii);
        fprintf (fout, "%seventIds[%d] IOUnidirect: %d - %s, EventName: %s\n", EV_NS(Indent (indent + 1)), ii, (int) event_id, EV_NS(UTL_StateName (event_id)), EV_NS(event_name));
        event_id = GetEvent (ii, UNWF_IO_BIDIRECT);
        event_name = GetEventName (ii);
        fprintf (fout, "%seventIds[%d] IOBidirect: %d - %s, EventName: %s\n", EV_NS(Indent (indent + 1)), ii, (int) event_id, EV_NS(UTL_StateName (event_id)), EV_NS(event_name));
    }
    fprintf (fout, "%suserDefiend: %s, IsFormatUsed: %s, formatFlag: 0x%x\n",
                   EV_NS(Indent (indent)), EV_NS(IsUserDefined () ? "true" : "false"),
                   EV_NS(IsFormatUsed () ? "true" : "false"), formatFlag);
    fprintf (fout, "\n");
    fprintf (fout, "%sEnd of DebugDump of %s\n", EV_NS(Indent (indent)), EV_NS(Id()));
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::IsChanged() const
{
    return numEvents != 1 
        || numData != defaultNumData
        || eventIdsIOUnidirect.LargestDefined() != -1
        || eventIdsIOBidirect.LargestDefined() != -1;
}
// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::Valid() const
{
    bool valid = true;

    const char* name = formatName.dref();
    if(name==NULL || !strcmp(name,""))
    {
        valid = false;

        // issue warning, if anything is changed from default state
        if(IsChanged())
        {
            char buff[1024];
            snprintf (buff, 1024, "Format Set: FormatSet \"%s\" contains not valid format definition with empty name. It will not be saved.",
                    formatSet->GetName());

            tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
        }
    }

    return valid;
}
// ---------------------------------------------------------------------------

int UNO_WaveformFormat::GetNumData() const
{
    return numData;
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::SetNumData(int num_data)
{
    bool return_value = true;

    for(int i=0; i<numEvents; i++)
    {
        for(int var=UNWF_IO_INVALID+1; var<UNWF_LAST; var++)
        {
            UTL_StateType state = GetEvent(i, (UNWF_IO_VARIATION)var);
            if(UTLEventState::DataNum(state) > num_data)
            {
                char buff[1024];
                snprintf (buff, 1024, "Format Set: Format definition \"%s\" in FormatSet \"%s\" contains event description \"%s\" with data states number %d. \
Num Data value of %d should be more than any event data states number.",
                        formatName.dref(), formatSet->GetName(), UTLEventState::StateName(state, false), UTLEventState::DataNum(state), num_data);

                tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);

                return_value = false;
            }
        }
    }

    if(return_value)
    {
        availabilityUpdated = false;

        numData = num_data;
        LTXC::UBI::Events::SendChangedEvent(formatSet.dref());
    }

    return return_value;
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::SetNumData(const char* num_data_str)
{
    bool return_value = false;
    if(num_data_str!=0 && num_data_str[0]>='0' && num_data_str[0]<='8' && num_data_str[1]==0) // if str is single char in '0'-'8' range
    {
        int num_data = atoi(num_data_str);

        return_value = SetNumData(num_data);
    }
    else if(num_data_str==0 || num_data_str[0]==0) // if str is empty
    {
        return_value = SetNumData( defaultNumData );
    }
    else
    {
        char buff[1024];
        snprintf (buff, 1024, "Format Set: Format definition \"%s\" in FormatSet \"%s\" contains Num Data value \"%s\", which is not valid value. \
Valid values are integer values from 0 to 8.",
            formatName.dref(), formatSet->GetName(), num_data_str);

        tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);

        return_value = false;
    }

    return return_value;
}
// ---------------------------------------------------------------------------

const char* UNO_WaveformFormat::GetAvailability(UNWF_IO_VARIATION variation)
{
    if(!availabilityUpdated)
        UpdateAvailability();
    
    return availabilityIO[variation].dref ();
}

// ---------------------------------------------------------------------------

void UNO_WaveformFormat::UpdateAvailability()
{
    UpdateAvailability(UNWF_IO_UNIDIRECT);
    UpdateAvailability(UNWF_IO_BIDIRECT);

    availabilityUpdated = true;
}

// ---------------------------------------------------------------------------

void UNO_WaveformFormat::UpdateAvailability(UNWF_IO_VARIATION variation)
{
    const char* availStr = 0;

    if (numEvents > 0) {
        char buff[4096];
        int ind = 0;
        for (int ii = 0; ii < numEvents; ii++) {
            UTL_StateType event = GetEvent(ii, variation);
            if (event > UTL_FIRST_STATE)
                buff[ind++] = char(event);
        }
        buff[ind] = '\0';

        EV_WaveformValidate &WFV = (formatType == evwft_CompareFormat) ? 
            EV_CURTP -> GetCompareWFValidate() : EV_CURTP -> GetDriveWFValidate();

        int wf_index = WFV.FindWaveform(buff);
        if(wf_index >= 0)
        {
            availStr = WFV.GetUserNameString(wf_index);
        }

    }

    SetAvailability(variation, availStr);
}

// ---------------------------------------------------------------------------

bool UNO_WaveformFormat::SetAvailability(UNWF_IO_VARIATION variation, const char* digital_type_names)
{
    if (digital_type_names != 0)
    {
        availabilityIO[(int)variation].strcpy (digital_type_names, availabilityIO.GetDebugInfo ());
    }
    else
    {
        availabilityIO[(int)variation].strcpy ("", availabilityIO.GetDebugInfo ());
    }

    return true;
}

// ---------------------------------------------------------------------------

const char* UNO_WaveformFormat::GetParameterHelpInfo(UNWF_PARAM_TYPE param)
{
    if(param < UNWF_PARAM_TYPE_UNDEF || param >= UNWF_PARAM_TYPE_LAST)
        return 0;
        
    return UNWF_ParameterHelpInfo[param];
}

// ---------------------------------------------------------------------------

const char* UNO_WaveformFormat::GetVariationString(UNWF_IO_VARIATION var)
{
    return UNWF_VariationNames[var];
}

const char* UNO_WaveformFormat::GetVariationStringToDisplay(UNWF_IO_VARIATION var)
{
  return UNWF_VariationNamesToDisplay[var];
}


//------------------------------------------------------------------------------
// Class : UNO_FormatSet definitions
//------------------------------------------------------------------------------

UNO_FormatSet::UNO_FormatSet() :
    BaseSymbol(EV_FORMAT_SET),
    WFFormatArray (BASE_SHARED_SHMINFO, 64)
{
    EV_CURTP -> RegisterFormatSetObject (this);
}

//------------------------------------------------------------------------------

UNO_FormatSet::UNO_FormatSet(const char *formatSetName) :
    BaseSymbol (formatSetName, EV_FORMAT_SET),
    WFFormatArray (BASE_SHARED_SHMINFO, 64)
{
    EV_CURTP -> RegisterFormatSetObject (this);
}

//------------------------------------------------------------------------------

UNO_FormatSet::UNO_FormatSet( const UNO_FormatSet& source_fmtSet) :
    BaseSymbol ("", EV_FORMAT_SET),
    WFFormatArray (BASE_SHARED_SHMINFO, 64)
{
    EV_CURTP -> RegisterFormatSetObject (this);

    int numFormats = source_fmtSet.GetNumFormats();
    for(int i=0; i<numFormats; i++)
    {
        const UNO_WaveformFormat* source_fmt = source_fmtSet.GetFormat(i);
        const UNO_WaveformFormat* new_fmt = new (BASE_SHMINFO) UNO_WaveformFormat(this, *source_fmt);
        RegisterFormat(new_fmt);
    }
}
//------------------------------------------------------------------------------

UNO_FormatSet::
~UNO_FormatSet ()
{
    // Unregister the current format object from the global lookup service
     EV_CURTP -> UnregisterFormatSetObject (this);
    
    DeleteAllFormats();
}

//------------------------------------------------------------------------------
// PURPOSE: If obj is being removed/overlay, need to modify the member data
void UNO_FormatSet::SetAncChange__vtl(BaseStatusObj*    obj,
                                      const EVO_Status& status,
                                      EVO_StatusData*   data)
{
   if (status.IsChangeBitSet(EVO_Status::DeletedSubObj) ||
       status.IsChangeBitSet(EVO_Status::ChangedSubObj)) {
      // When doing a destruct (not overlay), obj is the
      // object being deleted.  However, for overlay, obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = (const BaseSymbol*)obj;
      //const BaseSymbol* newobj = NULL;
      if (data && data->GetType() == EVO_StatusData::SubObjChange) {
         EVO_SubObjChangeData* sData = (EVO_SubObjChangeData*)data;
         oldobj = sData->GetOldSymbol();
         /*newobj =*/ sData->GetNewSymbol();
      }

      bool found = false;
      ev_type atype = (oldobj ? oldobj->GetType() : EV_NOTHING);
      if (atype == EV_NULL_SYMBOL)
         atype = ((EVO_NullSymbol*)oldobj)->GetOldType();
      // Here, implement your member data changes

   } // if overlay or remove
}

//------------------------------------------------------------------------------
void UNO_FormatSet::DebugDump__vtl(FILE*        file,
                                   unsigned int indent,
                                   const char*) const
{
   fprintf(file, "%sDebugDump of %s, %s:\n",
           EV_NS(Indent(indent)),
           EV_NS(ev_GetTypeStr(GetType())),
           EV_NS(GetName()));

   BaseSymbol::DebugDump__vtl(file, indent + 1);

   // Implement debug dump of every member data here
    fprintf (file, "\n");
    fprintf (file, "%sformatSetName: %s\n", EV_NS(Indent (indent)), EV_NS(GetName()));
    
    int num_wfformats = WFFormatArray.LargestDefined () + 1;
    fprintf (file, "%sformatsNum: %d\n", EV_NS(Indent (indent)), num_wfformats);
    
    for (int ii = 0; ii < num_wfformats; ii++) {
        UNO_WaveformFormat *fmtPtr = WFFormatArray[ii].dref ();
        if (fmtPtr != NULL) {
            fmtPtr->DebugDump(file, indent+1);
        }
    }

   fprintf(file, "%sEnd of DebugDump of %s, %s\n",
           EV_NS(Indent(indent)),
           EV_NS(ev_GetTypeStr(GetType())),
           EV_NS(GetName()));
}

//------------------------------------------------------------------------------
boolean UNO_FormatSet::ParseAndLoad__vtl()
{
   // Is here just in case, wrapper is not used.
   return FALSE;
}

//------------------------------------------------------------------------------
UNO_WaveformFormat* UNO_FormatSet::AddFormat(const char *name, int insert_index)
{
    if(GetFormat(name) != 0)
    {
        char buff[1024];
        snprintf (buff, 1024, "Format Set: FormatSet \"%s\" contains duplicate format definition name \"%s\". \
Unique user defined format definition names are expected within each FormatSet. \
Update the FormatSet to have unique user defined format definition names.",
            GetName(), name);
        
        tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);

        return 0;
    }

    UNO_WaveformFormat* format = new(BASE_SHMINFO) UNO_WaveformFormat (this, name, insert_index);
    LTXC::UBI::Events::SendChangedEvent(this);
    return format;
}

//------------------------------------------------------------------------------
int UNO_FormatSet::GetNumFormats() const
{
    return WFFormatArray.LargestDefined () + 1;
}

//------------------------------------------------------------------------------
UNO_WaveformFormat* UNO_FormatSet::GetFormat(int index)
{
    UNO_WaveformFormat *return_value = 0;
    
    int num_wfformats = WFFormatArray.LargestDefined () + 1;
    if ((index >= 0) && (index < num_wfformats)) 
    {
        return_value = WFFormatArray[index].dref ();
    }

    return return_value;
}

//------------------------------------------------------------------------------
const UNO_WaveformFormat* UNO_FormatSet::GetFormat(int index) const
{
    const UNO_WaveformFormat *return_value = 0;
    
    int num_wfformats = WFFormatArray.LargestDefined () + 1;
    if ((index >= 0) && (index < num_wfformats)) 
    {
        return_value = WFFormatArray[index].dref ();
    }

    return return_value;
}

//------------------------------------------------------------------------------
UNO_WaveformFormat* UNO_FormatSet::GetFormatById(int format_id)
{
    UNO_WaveformFormat *return_value = NULL;
    if ((format_id >= 0) && (format_id <= EV_CURTP->GetWaveformFormatLastID())) {
        int num_wfformats = WFFormatArray.LargestDefined () + 1;
        for (int ii = 0; ii < num_wfformats; ii++) {
            UNO_WaveformFormat *WFFmtPtr = WFFormatArray[ii].dref ();
            if (WFFmtPtr != NULL) {
                int format_id_s = WFFmtPtr -> GetFormatId ();
                if (format_id_s == format_id) {
                    return_value = WFFmtPtr;
                    break; // out of for loop
                }
            }
        }
    }
    return (return_value);
}

//------------------------------------------------------------------------------

UNO_WaveformFormat* UNO_FormatSet::GetFormat(const char *format_name)
{
    UNO_WaveformFormat *return_value = NULL;
    if ((format_name != NULL) && (format_name[0] != '\0')) {
        int num_wfformats = WFFormatArray.LargestDefined () + 1;
        for (int ii = 0; ii < num_wfformats; ii++) {
            UNO_WaveformFormat *WFFmtPtr = WFFormatArray[ii].dref ();
            if (WFFmtPtr != NULL) {
                const char *WFFmtName = WFFmtPtr -> GetFormatName ();
                if ((WFFmtName != NULL) && (strcmp (WFFmtName, format_name) == 0)) {
                    return_value = WFFmtPtr;
                    break; // out of for loop
                }
            }
        }
    }
    return (return_value);
}

//------------------------------------------------------------------------------

const UNO_WaveformFormat* UNO_FormatSet::GetFormat(const char *format_name) const
{
    const UNO_WaveformFormat *return_value = NULL;
    if ((format_name != NULL) && (format_name[0] != '\0')) {
        int num_wfformats = WFFormatArray.LargestDefined () + 1;
        for (int ii = 0; ii < num_wfformats; ii++) {
            const UNO_WaveformFormat *WFFmtPtr = WFFormatArray[ii].dref ();
            if (WFFmtPtr != NULL) {
                const char *WFFmtName = WFFmtPtr -> GetFormatName ();
                if ((WFFmtName != NULL) && (strcmp (WFFmtName, format_name) == 0)) {
                    return_value = WFFmtPtr;
                    break; // out of for loop
                }
            }
        }
    }
    return (return_value);
}

//------------------------------------------------------------------------------

int UNO_FormatSet::RegisterFormat(const UNO_WaveformFormat *fmtPtr, int insert_index)
{
    int return_ID = -1;
    int index = -1;
    if (fmtPtr != NULL) {
        bool found = false;
        int num_wfformats = WFFormatArray.LargestDefined () + 1;
        for (index = 0; index < num_wfformats; index++) {
            if (WFFormatArray[index].dref () == fmtPtr) {
                found = true;
                return_ID = fmtPtr->GetFormatId();
                break;
            }
        }
        if (found == false) 
        {
            if((insert_index >= 0) && (insert_index <= WFFormatArray.LargestDefined() + 1)) 
            {
                WFFormatArray.Skootch(insert_index);
                WFFormatArray[insert_index] = *fmtPtr;// insert format
            }
            else
            {
                WFFormatArray[index] = *fmtPtr;// append format
            }

            EV_CURTP->IncrWaveformFormatLastID();
            return_ID = EV_CURTP->GetWaveformFormatLastID();
        }
    }
    return (return_ID);
}

//------------------------------------------------------------------------------

void UNO_FormatSet::UnregisterFormat(const UNO_WaveformFormat *fmtPtr)
{
    if (fmtPtr != NULL) {
        int num_wfformats = WFFormatArray.LargestDefined () + 1;
        for (int ii = 0; ii < num_wfformats; ii++) {
            const UNO_WaveformFormat *WFFmtPtr = WFFormatArray[ii].dref ();
            if (WFFmtPtr == fmtPtr) {
                // Simply delete the index, Do not delete the object.
                // It is the callers responsibility to delete the object (if needed).
                // Note: Unregister is also called from the UNO_WaveformFormat::~UNO_WaveformFormat ()
                WFFormatArray.Squeeze (ii);
                break; // out of for loop
            }
        }
    } // if (fmtPtr != NULL)
}


//------------------------------------------------------------------------------

void UNO_FormatSet::GetFormatSelections (evWaveformFormatType format_type, EV_FormatFilter filter, ConstCharPtrArray &formatNames) const
{
    // Clear the return value, before updating them
    int numFormatNames = 0;

    formatNames.Zap();

    int num_wfformats = WFFormatArray.LargestDefined () + 1;
    for (int ii = 0; ii < num_wfformats; ii++) {
        UNO_WaveformFormat *FmtPtr = WFFormatArray[ii].dref ();
        // we will allow filter set with both bits
        // make sure it is valid WaveformFormat, not Null, not with id EV_NullWFFid
        // the Waveform format type is specified
        // the Filter selction is specified, allow or bits selection
        if (((FmtPtr != NULL) && (FmtPtr -> GetFormatId() != EV_INVALID_WFFID))
                &&  (FmtPtr -> GetWaveformFormatType () == format_type)
                &&  ((( filter & EV_USED_FORMATS ) && (FmtPtr->IsFormatUsed() == TRUE)) ||
                    ( filter & EV_ALL_FORMATS ))) {
            formatNames[numFormatNames++] = FmtPtr -> GetFormatName ();
        } // if ((FmtPtr != NULL) && ...)
    } // for (int ii = 0; ...)
    return;
}

//------------------------------------------------------------------------------

int UNO_FormatSet::GetNumFormats (evWaveformFormatType format_type, VIntArray &ids)
{
    // Clear the return value, before updating them
    int num = 0;
    ids.Zap ();
    int num_wfformats = WFFormatArray.LargestDefined () + 1;
    for (int ii = 0; ii < num_wfformats; ii++) {
        UNO_WaveformFormat *FmtPtr = WFFormatArray[ii].dref ();
        if ((FmtPtr != NULL) && (FmtPtr -> GetWaveformFormatType () == format_type)) {
            ids[num++] = FmtPtr -> GetFormatId ();
        } // if ((FmtPtr != NULL) && ...)
    } // for (int ii = 0; ...)
    return (num);
}

//------------------------------------------------------------------------------

void UNO_FormatSet::DeleteAllFormats ()
{
    // call delete on all the WaveformFormat objects (built-in as well as user-defined)
    int num_wfformats = WFFormatArray.LargestDefined () + 1;
    for (int ii = 0; ii < num_wfformats; ii++) {
        UNO_WaveformFormat *FmtPtr = WFFormatArray[ii].dref ();
        if (FmtPtr != NULL) {
            // Force the WaveformFormat object to be user-defined,
            // which will ensure it gets destructed by ev_WFF_Deallocate ()
            FmtPtr -> SetUserDefined (true);
            ev_WFF_Deallocate (FmtPtr -> GetFormatId ());
        }
    }
    LTXC::UBI::Events::SendChangedEvent(this);
}

//------------------------------------------------------------------------------

bool UNO_FormatSet::RemoveFormat(int index)
{
    bool return_value = false;
    
    int num_wfformats = WFFormatArray.LargestDefined () + 1;
    if ((index >= 0) && (index < num_wfformats)) 
    {
        UNO_WaveformFormat *FmtPtr = WFFormatArray[index].dref ();
        if (FmtPtr != NULL) {
            // Force the WaveformFormat object to be user-defined,
            // which will ensure it gets destructed by ev_WFF_Deallocate ()
            FmtPtr -> SetUserDefined (true);
            return_value = ev_WFF_Deallocate (FmtPtr);
        }
    }
    LTXC::UBI::Events::SendChangedEvent(this);
    return return_value;    
}
//------------------------------------------------------------------------------

UNO_WaveformFormat* UNO_FormatSet::AddFormat(const char *name, evWaveformFormatType format_type, int insert_type_index)
{
    int global_index = GetGlobalIndex(format_type, insert_type_index);
    
    UNO_WaveformFormat* addedFmt = AddFormat(name, global_index);
    if(addedFmt)
    {
        addedFmt->SetWaveformFormatType(format_type);
    }

    return addedFmt;
}
//------------------------------------------------------------------------------

bool UNO_FormatSet::RemoveFormat(evWaveformFormatType format_type, int type_index)
{
    int global_index = GetGlobalIndex(format_type, type_index);

    return RemoveFormat(global_index);
}
//------------------------------------------------------------------------------

int UNO_FormatSet::GetNumFormats(evWaveformFormatType format_type) const
{
    int num_type_formats = 0;
    
    int num_wfformats = WFFormatArray.LargestDefined () + 1;
    for (int ii = 0; ii < num_wfformats; ii++) {
        UNO_WaveformFormat *FmtPtr = WFFormatArray[ii].dref ();
        if ((FmtPtr != NULL) && (FmtPtr -> GetWaveformFormatType () == format_type)) {
            num_type_formats++;
        } // if ((FmtPtr != NULL) && ...)
    } // for (int ii = 0; ...)

    return num_type_formats;
}
//------------------------------------------------------------------------------

UNO_WaveformFormat* UNO_FormatSet::GetFormat(evWaveformFormatType format_type, int type_index)
{
    int global_index = GetGlobalIndex(format_type, type_index);

    return GetFormat(global_index);
}
//------------------------------------------------------------------------------
int UNO_FormatSet::GetGlobalIndex(evWaveformFormatType format_type, int type_index) const
{
    int global_index = -1;

    int num_wfformats = WFFormatArray.LargestDefined () + 1;
    for (int ii = 0; ii<num_wfformats && type_index>=0; ii++) 
    {
        UNO_WaveformFormat *FmtPtr = WFFormatArray[ii].dref ();
        if ((FmtPtr != NULL) && (FmtPtr -> GetWaveformFormatType () == format_type)) 
        {
            global_index = ii;

            type_index--;
        } // if ((FmtPtr != NULL) && ...)
    } // for (int ii = 0; ...)

    if(type_index >= 0) // type_index is too large
    {
        global_index = -1;
    }

    return global_index;
}
//------------------------------------------------------------------------------

