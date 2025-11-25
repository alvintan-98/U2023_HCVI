//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
// Author: Brian D.Paulson
// Module: PatternDebug.cxx
// Created: Apr 22, 2003
// Description:
//

#include <cinttypes> //32_to_64_porting
#include <PatternDebug.hxx>
#include <alloca.h>

/* ***************************************************************************** */

static const char *evIND[] = {
    "",
    "    ",
    "        ",
    "            ",
    "                ",
    "                    ",
    "                        ",
    "                            ",
    "                                ",
    "                                    "
};

static const char *evInd(int num)
{
    if ((num >= 0) && (num < EV_DIM(evIND)))
        return evIND[num];
    return evIND[EV_DIM(evIND)-1];
}

int EVD_ExecStatus::CollectEnum = EVD_EX_MSDCollectFromStart;
unsigned32 EVD_ExecStatus::CollectCount = 0;
EV_Plid EVD_ExecStatus::CollectPlid = -1;

/* ***************************************************************************** */

//
// Class EVD_HeaderStream
//

static int32 NIL_Header_struct[EVD_WORDS_PER_HEADER_STRUCT] = { 0 };

EVD_HeaderStream::
EVD_HeaderStream () : Data(BASE_SHMINFO,0, EVD_WORDS_PER_HEADER_STRUCT), Names()
{
}

EVD_HeaderStream::
EVD_HeaderStream (const EVD_HeaderStream &other) : Data(other.Data), Names(other.Names)
{
}

EVD_HeaderStream::
~EVD_HeaderStream ()
{
}

EVD_HeaderStream &EVD_HeaderStream::
operator = (const EVD_HeaderStream &other)
{
    if (this==&other) return *this;
    Zap();
    Data = other.Data;
    Names = other.Names;
    return *this;
}

void EVD_HeaderStream::
Zap ()
{
    Data.Zap();
    Names.Zap();
}

void EVD_HeaderStream::
PreSize (int loc)
{
    Data.PreSize(loc * EVD_WORDS_PER_HEADER_STRUCT);
}

EVD_HeaderStruct *EVD_HeaderStream::
GetArray ()
{
    return (EVD_HeaderStruct *) Data.GetArray();
}

EVD_HeaderStruct &EVD_HeaderStream::
operator[] (int num)
{
    if (num >= 0) {
    	Data.PreSize(num * EVD_WORDS_PER_HEADER_STRUCT);
    	EVD_HeaderStruct *arr = (EVD_HeaderStruct *) Data.GetArray();
    	return arr[num];
    }
    return *((EVD_HeaderStruct *)&NIL_Header_struct);
}


const EVD_HeaderStruct &EVD_HeaderStream::
operator[] (int num) const
{
    if ((num >= 0) && ((num * EVD_WORDS_PER_HEADER_STRUCT) < Data.GetSize())) {
    	const EVD_HeaderStruct *arr = (const EVD_HeaderStruct *) Data.GetArray();
    	return arr[num];
    }
    return *((const EVD_HeaderStruct *)&NIL_Header_struct);
}

int16 EVD_HeaderStream::
AllocPatName (const char *name)
{
    if ((name != NULL) && (strlen(name) > 0)) {
    	int16 loc = Names.FindName(name);
	if (loc < 0)
	    loc = Names.AddName(name);
	return loc;
    }
    return -1;
}

int16 EVD_HeaderStream::
FindPatName (const char *name) const
{
    if ((name != NULL) && (strlen(name) > 0))
    	return Names.FindName(name);
    return -1;
}

const char *EVD_HeaderStream::
GetPatName (int16 id) const
{
    if (id >= 0)
	return Names.GetName(id);
    return "";
}

//
// Class EVD_GeneralStream
//
static int Invalid_GeneralStream = { -1 };

EVD_GeneralStream::
EVD_GeneralStream () :
DataLoaded(0),
Data(BASE_SHMINFO,-1, 1),
Names()
{
}

EVD_GeneralStream::
EVD_GeneralStream (const EVD_GeneralStream &other) :
DataLoaded(other.DataLoaded),
Data(other.Data),
Names(other.Names)
{
}

EVD_GeneralStream::
~EVD_GeneralStream ()
{
}

EVD_GeneralStream &EVD_GeneralStream::
operator = (const EVD_GeneralStream &other)
{
    if (this==&other) return *this;
    Zap();
    DataLoaded = other.DataLoaded;
    Data = other.Data;
    Names = other.Names;
    return *this;
}

void EVD_GeneralStream::
Zap ()
{
    DataLoaded = 0;
    Data.Zap();
    Names.Zap();
}

void EVD_GeneralStream::
PreSize (int loc)
{
    Data.PreSize(loc);
}

int *EVD_GeneralStream::
GetArray ()
{
    return Data.GetArray();
}

int &EVD_GeneralStream::
operator[] (int num)
{
    if (num >= 0) {
    	Data.PreSize(num);
    	int *arr = Data.GetArray();
    	return arr[num];
    }
    return Invalid_GeneralStream;
}


const int &EVD_GeneralStream::
operator[] (int num) const
{
    if ((num >= 0) && (num < Data.GetSize())) {
    	const int *arr = (const int *) Data.GetArray();
    	return arr[num];
    }
    return Invalid_GeneralStream;
}

int16 EVD_GeneralStream::
AllocString (const char *name)
{
    if ((name != NULL) && (strlen(name) > 0)) {
    	int16 loc = Names.FindName(name);
	if (loc < 0)
	    loc = Names.AddName(name);
	return loc;
    }
    return -1;
}

int16 EVD_GeneralStream::
FindString (const char *name) const
{
    if ((name != NULL) && (strlen(name) > 0))
    	return Names.FindName(name);
    return -1;
}

const char *EVD_GeneralStream::
GetString (int16 id) const
{
    if (id >= 0)
	return Names.GetName(id);
    return "";
}

//
// Class EVD_PinDataStream
//
static int32 NIL_PinData_struct[EVD_WORDS_PER_PINDATA_STRUCT] = { 0 };

EVD_PinDataStream::
EVD_PinDataStream () :
Data(BASE_SHMINFO,0, EVD_WORDS_PER_PINDATA_STRUCT),
Names()
{
}

EVD_PinDataStream::
EVD_PinDataStream (const EVD_PinDataStream &other) :
Data(other.Data),
Names(other.Names)
{
}

EVD_PinDataStream::
~EVD_PinDataStream ()
{
}

EVD_PinDataStream &EVD_PinDataStream::
operator = (const EVD_PinDataStream &other)
{
    if (this==&other) return *this;
    Zap();
    Data = other.Data;
    Names = other.Names;
    return *this;
}

void EVD_PinDataStream::
Zap ()
{
    Data.Zap();
    Names.Zap();
}


// GEO
int EVD_PinDataStream::GetDataSize() 
{
    int size = Data.GetSize();
    return (size); 
}
/////////////////////


void EVD_PinDataStream::
PreSize (int loc)
{
    Data.PreSize(loc * EVD_WORDS_PER_PINDATA_STRUCT);
}

EVD_PinDataStruct &EVD_PinDataStream::
operator[] (int num)
{
    if (num >= 0) {
    	Data.PreSize(num * EVD_WORDS_PER_PINDATA_STRUCT);
    	EVD_PinDataStruct *arr = (EVD_PinDataStruct *) Data.GetArray();
    	return arr[num];
    }
    return *((EVD_PinDataStruct *)&NIL_PinData_struct);
}


const EVD_PinDataStruct &EVD_PinDataStream::
operator[] (int num) const
{
    if ((num >= 0) && ((num * EVD_WORDS_PER_PINDATA_STRUCT) < Data.GetSize())) {
    	const EVD_PinDataStruct *arr = (const EVD_PinDataStruct *) Data.GetArray();
    	return arr[num];
    }
    return *((const EVD_PinDataStruct *)&NIL_PinData_struct);
}

int16 EVD_PinDataStream::
AllocPinName (const char *name)
{
    if ((name != NULL) && (strlen(name) > 0)) {
    	int16 loc = Names.FindName(name);
	if (loc < 0)
	    loc = Names.AddName(name);
	return loc;
    }
    return -1;
}

//
// Class EVD_DriveStream
//

const char *
EVD_StreamTypeString (EVD_StreamType type)
{
    switch (type) {
	case EVD_DriveStreamType:
	    return "Drive";
	case EVD_CompareStreamType:
	    return "Compare";
	case EVD_ResponseStreamType:
	    return "Response";
	case EVD_ScopeStreamType:
	    return "Scope";
	default:
	    break;
    }
    return "INVALID";
}

const int64 EVD_DEFAULT_EVENT_TIME = -1;
const int EVD_DEFAULT_STREAM_STEPSIZE = 2048;
const EVD_StreamHandle EVD_NullStreamHandle = -1;
const int32 EVD_DefaultStreamGroup = 0;

EVD_BaseStream::
EVD_BaseStream (EVD_StreamType type, EVD_StreamHandle handle, int32 pin_index, int32 group) :
	Data (0, EVD_DEFAULT_STREAM_STEPSIZE, 0), Type (type), Handle (handle), PinIndex (pin_index),
	Group (group), NumEvents (0), Done (FALSE)
{
}

EVD_BaseStream::
EVD_BaseStream (const EVD_BaseStream &other) :
	Data (other.Data), Type (other.Type), Handle (other.Handle), PinIndex (other.PinIndex),
	Group (other.Group), NumEvents (other.NumEvents), Done (other.Done)
{
}

EVD_BaseStream::
~EVD_BaseStream ()
{
}


EVD_BaseStream &EVD_BaseStream::
operator= (const EVD_BaseStream &other)
{
    Data = other.Data;
    Type = other.Type;
    Handle = other.Handle;
    PinIndex = other.PinIndex;
    Group = other.Group;
    NumEvents = other.NumEvents;
    Done = other.Done;
    return *this;
}

void EVD_BaseStream::
PreSize (int num_events)
{
    int event_size = GetEventSize ();
    int presize_val = num_events * event_size;
    if (presize_val > 0) {
	Data.PreSize (presize_val);
    }
}

EVD_StreamType EVD_BaseStream::
GetType () const
{
    return Type;
}

int32 EVD_BaseStream::
GetPinIndex () const
{
    return PinIndex;
}

int32 EVD_BaseStream::
GetGroup () const
{
    return Group;
}

void EVD_BaseStream::
SetDone (boolean done)
{
    Done = done;
}

boolean EVD_BaseStream::
GetDone () const
{
    return Done;
}

const EVD_DriveStream *EVD_BaseStream::
GetDriveStreamPtr () const
{
    return NULL;
}

EVD_DriveStream *EVD_BaseStream::
GetDriveStreamPtr ()
{
    return NULL;
}

const EVD_DriveStruct *EVD_BaseStream::
GetDriveArray () const
{
    return NULL;
}

EVD_DriveStruct *EVD_BaseStream::
GetDriveArray ()
{
    return NULL;
}


const EVD_CompareStream *EVD_BaseStream::
GetCompareStreamPtr () const
{
    return NULL;
}

EVD_CompareStream *EVD_BaseStream::
GetCompareStreamPtr ()
{
    return NULL;
}

const EVD_CompareStruct *EVD_BaseStream::
GetCompareArray () const
{
    return NULL;
}

EVD_CompareStruct *EVD_BaseStream::
GetCompareArray ()
{
    return NULL;
}

const EVD_ResponseStream *EVD_BaseStream::
GetResponseStreamPtr () const
{
    return NULL;
}

EVD_ResponseStream *EVD_BaseStream::
GetResponseStreamPtr ()
{
    return NULL;
}

const EVD_ResponseStruct *EVD_BaseStream::
GetResponseArray () const
{
    return NULL;
}

EVD_ResponseStruct *EVD_BaseStream::
GetResponseArray ()
{
    return NULL;
}

const EVD_ScopeStream *EVD_BaseStream::
GetScopeStreamPtr () const
{
    return NULL;
}

EVD_ScopeStream *EVD_BaseStream::
GetScopeStreamPtr ()
{
    return NULL;
}

const EVD_ScopeStruct *EVD_BaseStream::
GetScopeArray () const
{
    return NULL;
}

EVD_ScopeStruct *EVD_BaseStream::
GetScopeArray ()
{
    return NULL;
}

void EVD_BaseStream::
SetStreamFailed (boolean)
{
}

boolean EVD_BaseStream::
GetStreamFailed () const
{
    return FALSE;
}

void EVD_BaseStream::
SetStreamResolution (double)
{
}

double EVD_BaseStream::
GetStreamResolution () const
{
    return 0.0;
}

void EVD_BaseStream::
SetStreamLow (double)
{
}

double EVD_BaseStream::
GetStreamLow () const
{
    return 0.0;
}

void EVD_BaseStream::
SetStreamHigh (double)
{
}

double EVD_BaseStream::
GetStreamHigh () const
{
    return 0.0;
}

int EVD_BaseStream::
GetEventSize () const
{
    return 1;
}

int EVD_BaseStream::
GetNumEvents () const
{
    return NumEvents;
}

int EVD_BaseStream::
GetNumEventsCalc () const
{
    return Data.LargestDefined () + 1;
}

void EVD_BaseStream::
SetNumEvents ()
{
    NumEvents = GetNumEventsCalc ();
}

// ValidEvent requires that NumEvents is properly set.
// This means that SetNumEvents had to be called since adding events.

boolean EVD_BaseStream::
ValidEvent (int event) const
{
    if ((event >= 0) && (event < NumEvents)) {
	return TRUE;
    }
    return FALSE;
}

boolean EVD_BaseStream::
DeleteEvent (int event)
{
    if (ValidEvent (event)) {
	int event_size = GetEventSize ();
	int index = event * event_size;
	for (int ii = 0; ii < event_size; ii++) {
	    Data.Squeeze (index);
	}
	NumEvents--;
	return TRUE;
    }
    return FALSE;
}

boolean EVD_BaseStream::
AddEvent (int, int64, int32)
{
    return FALSE;
}

int64 EVD_BaseStream::
GetEventTime (int) const
{
    return EVD_DEFAULT_EVENT_TIME;
}

int EVD_BaseStream::
FindEvent (int64 time, EVW_WFSearchDir direction) const
{
    int num_events = GetNumEvents ();
    if (num_events > 0) {
	int lower = 0;
	int upper = num_events - 1;
	int middle = 0;
	int idx = 0;

	while (lower <= upper) {
	    middle = (upper + lower) / 2;
	    if (time > GetEventTime (middle)) 
		lower = middle + 1;
	    else if (time < GetEventTime (middle)) 
		upper = middle - 1;
	    else {
		idx = middle;
		switch (direction) {
		    case EVW_WF_FORWARD:
			while ((idx > 0) && (GetEventTime (idx-1) == time))
			    idx--;
			break;
		    case EVW_WF_BACKWARD:
			while ((idx < num_events - 1) && (GetEventTime (idx+1) == time))
			    idx++;
			break;
		    default:
			return -1;
		}
		return idx;
	    }
	}
	switch (direction) {
	    case EVW_WF_FORWARD:
		if (upper < 0)
		    return -1;
		return upper;
	    case EVW_WF_BACKWARD:
		if (lower >= num_events)
		    return -1;
		return lower;
	}
    }
    return -1;
}

#define CHARS_PER_INT (sizeof (int)/sizeof (char))

void
EVD_WriteIntToFile (FILE *file, int value)
{
    char *c_value = (char *)&value;
    for (int ii = 0; ii < CHARS_PER_INT; ii++) {
	fprintf (file, "%c", c_value[ii]);
    }
}

void
EVD_ReadIntFromFile (FILE *file, int &value)
{
    char *c_value = (char *)&value;
    for (int ii = 0; ii < CHARS_PER_INT; ii++) {
	fscanf (file, "%c", &c_value[ii]);
    }
}

int
EVD_ReadIntFromFile (FILE *file)
{
    int value = 0;
    char *c_value = (char *)&value;
    for (int ii = 0; ii < CHARS_PER_INT; ii++) {
	fscanf (file, "%c", &c_value[ii]);
    }
    return value;
}

void EVD_BaseStream::
Save (FILE *fileptr) const
{
    if (fileptr != NULL) {
	EVD_WriteIntToFile (fileptr, (int)Type);
	EVD_WriteIntToFile (fileptr, (int)Handle);
	EVD_WriteIntToFile (fileptr, (int)PinIndex);
	EVD_WriteIntToFile (fileptr, (int)Group);
	EVD_WriteIntToFile (fileptr, (int)NumEvents);
	EVD_WriteIntToFile (fileptr, (int)Done);
	int num_data = GetNumEvents () * GetEventSize ();
	EVD_WriteIntToFile (fileptr, num_data);
	int *data_array = Data.GetArray ();
	for (int ii = 0; ii < num_data; ii++) {
	    EVD_WriteIntToFile (fileptr, data_array[ii]);
	}
    }
}

boolean EVD_BaseStream::
CollectDataFromFile (FILE *fileptr, boolean resetfile, EVD_StreamType &type, EVD_StreamHandle &handle, int &pinindex, int &group)
{
    boolean ret = FALSE;
    if (fileptr != NULL) {
	int current_location = ftell (fileptr);
	int TempVal = 0;
	type = (EVD_StreamType)EVD_ReadIntFromFile (fileptr);
	handle = (EVD_StreamHandle)EVD_ReadIntFromFile (fileptr);
	pinindex = EVD_ReadIntFromFile (fileptr);
	group = EVD_ReadIntFromFile (fileptr);
	ret = TRUE;
	if (resetfile) {
	    fseek (fileptr, current_location, SEEK_SET);
	}
    }
    return ret;
}

void EVD_BaseStream::
Load (FILE *fileptr)
{
    if (fileptr != NULL) {
	int TempVal = 0;
	EVD_ReadIntFromFile (fileptr, TempVal);
	EVD_StreamType TempType = (EVD_StreamType)TempVal;
	if (TempType == Type) {
	    EVD_ReadIntFromFile (fileptr, TempVal); // Handle - already set
	    EVD_ReadIntFromFile (fileptr, TempVal); // PinIndex - already set
	    EVD_ReadIntFromFile (fileptr, TempVal); // Group - already set
	    EVD_ReadIntFromFile (fileptr, TempVal); // NumEvents - will set later
	    EVD_ReadIntFromFile (fileptr, TempVal); // Done - will set later
	    int num_data = 0;
	    EVD_ReadIntFromFile (fileptr, num_data);
	    Data.Zap ();
	    if (num_data > 0) {
		Data.PreSize (num_data);
		int *data_array = Data.GetArray ();
		if (data_array != NULL) {
		    for (int ii = 0; ii < num_data; ii++) {
			EVD_ReadIntFromFile (fileptr, data_array[ii]);
		    }
		}
	    }
	    SetNumEvents ();
	    SetDone (TRUE);
	}
    }
}

void EVD_BaseStream::
DebugDump (FILE *file, int indent) const
{
    fprintf (file, "%sEVD_BaseStream: %0*tX, Type: %s, Handle: %d, Group = %d\n",
	    EV_NS(evInd (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this, EV_NS(EVD_StreamTypeString (Type)), Handle, Group); // 32_to_64_porting
}

void EVD_BaseStream::
DebugDump_dbg () const
{
    DebugDump (stdout, 0);
}

//
// Class EVD_DriveStream
//

const char *
EVD_DriveEventString (EVD_DriveEvent event)
{
    switch (event) {
	case EVD_D_NO_ACTION:
	    return "EVD_D_NO_ACTION";
	case EVD_D_LOW:
	    return "EVD_D_LOW";
	case EVD_D_HIGH:
	    return "EVD_D_HIGH";
	case EVD_D_OFF:
	    return "EVD_D_OFF";
	case EVD_D_PREV:
	    return "EVD_D_PREV";
	case EVD_D_PERIOD_MARK:
	    return "EVD_D_PERIOD_MARK";
	default:
	    break;
    }
    return "INVALID";
}

#define EVD_WORDS_PER_DRIVE_STRUCT	(sizeof(EVD_DriveStruct)/sizeof(int32))

static int32 NIL_Drive_struct[EVD_WORDS_PER_DRIVE_STRUCT] = { 0 };

EVD_DriveStream::
EVD_DriveStream (EVD_StreamHandle handle, int32 pin_index, int32 group) :
	EVD_BaseStream (EVD_DriveStreamType, handle, pin_index, group)
{
}

EVD_DriveStream::
EVD_DriveStream (const EVD_DriveStream &other) :
	EVD_BaseStream (other)
{
}

EVD_DriveStream::
~EVD_DriveStream ()
{
}

EVD_DriveStream &EVD_DriveStream::
operator = (const EVD_DriveStream &other)
{
    if (this != &other) {
	this->EVD_BaseStream::operator=(other);
    }
    return *this;
}

const EVD_DriveStruct &EVD_DriveStream::
operator [] (int event) const
{
    if (ValidEvent (event)) {
	const EVD_DriveStruct *arr = (const EVD_DriveStruct *) Data.GetArray ();
	if (arr != NULL) {
	    return arr[event];
	}
    }
    return *((const EVD_DriveStruct *)&NIL_Drive_struct);
}

EVD_DriveStruct &EVD_DriveStream::
operator [] (int event)
{
    if (event >= 0) {
	PreSize(event);
	EVD_DriveStruct *arr = (EVD_DriveStruct *) Data.GetArray ();
	if (arr != NULL) {
	    return arr[event];
	}
    }
    return *((EVD_DriveStruct *)&NIL_Drive_struct);
}

const EVD_DriveStream *EVD_DriveStream::
GetDriveStreamPtr () const
{
    return this;
}

EVD_DriveStream *EVD_DriveStream::
GetDriveStreamPtr ()
{
    return this;
}

const EVD_DriveStruct *EVD_DriveStream::
GetDriveArray () const
{
    return (const EVD_DriveStruct *)Data.GetArray ();
}

EVD_DriveStruct *EVD_DriveStream::
GetDriveArray ()
{
    return (EVD_DriveStruct *)Data.GetArray ();
}

int EVD_DriveStream::
GetEventSize () const
{
    return EVD_WORDS_PER_DRIVE_STRUCT;
}

int EVD_DriveStream::
GetNumEventsCalc () const
{
    int largest = Data.LargestDefined ();
    if (largest < 0) {
	return 0;
    }
    return ((largest / EVD_WORDS_PER_DRIVE_STRUCT) + 1);
}

int64 EVD_DriveStream::
GetEventTime (int event) const
{
    if (ValidEvent (event)) {
	const EVD_DriveStruct *event_array = GetDriveArray ();
	if (event_array != NULL) {
	    return event_array[event].Time;
	}
    }
    return EVD_DEFAULT_EVENT_TIME;
}

boolean EVD_DriveStream::
AddEvent (int index, int64 time, int32 ievent)
{
    /* index = -1 means add the event to the end */
    if (index == -1) {
	index = NumEvents;
    }
    PreSize (NumEvents + 1);
    if (ValidEvent (index)) {
	/* inserting a new event in the middle of the array, must use Skootch */
	int event_size = GetEventSize ();
	int data_index = index * event_size;
	for (int ii = 0; ii < event_size; ii++) {
	    Data.Skootch (data_index);
	}
    }
    if (ValidEvent (index) || (index == NumEvents)) {
	NumEvents++;
	EVD_DriveStruct *drive_struct = GetDriveArray ();
	if (drive_struct != NULL) {
	    EVD_DriveEvent event = (EVD_DriveEvent)ievent;
	    drive_struct[index].Time = time;
	    drive_struct[index].Event = event;
	    drive_struct[index].Spare = 0;
	    return TRUE;
	}
    }
    return FALSE;
}

void EVD_DriveStream::
DebugDump (FILE *file, int indent) const
{
    this->EVD_BaseStream::DebugDump (file, indent);
    int num = GetNumEvents ();
    const EVD_DriveStruct *array = GetDriveArray ();
    fprintf (file, "%sEVD_DriveStream: %0*tX, Size: %d\n", EV_NS(evInd (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this, num); // 32_to_64_porting
    int64 cycle_time = 0;
    int cycle_index = 0;
    for (int ii = 0; ii < num; ii++) {
	if (array[ii].Event == EVD_D_PERIOD_MARK) {
	    cycle_time = array[ii].Time;
	    cycle_index++;
	}
	fprintf (file, "%s%03d %6sS %6sS %15s\n",
		EV_NS(evInd (indent+1)), cycle_index, EV_NS(feng (TicksToTime(array[ii].Time))),
		EV_NS(feng (TicksToTime(array[ii].Time - cycle_time))),
		EV_NS(EVD_DriveEventString (array[ii].Event)));
    }
}

void EVD_DriveStream::
DebugDump_dbg () const
{
    DebugDump (stdout, 0);
}

boolean EVD_DriveStream::
IsDriveEvent (UTL_StateType state)
{
    return (boolean)(GetEvent (state) != EVD_D_NO_ACTION);
}

EVD_DriveEvent EVD_DriveStream::
GetEvent (UTL_StateType state)
{
    EVD_DriveEvent ret = EVD_D_NO_ACTION;
    switch (state) {
	case UTL_DR_H:
	    ret = EVD_D_HIGH;
	    break;
	case UTL_DR_L:
	    ret = EVD_D_LOW;
	    break;
	case UTL_DR_P:
	    ret = EVD_D_PREV;
	    break;
	case UTL_DR_OFF:
	    ret = EVD_D_OFF;
	    break;
	default:
	    ret = EVD_D_NO_ACTION;
	    break;
    }
    return ret;
}

EVD_DriveEvent EVD_DriveStream::
AdjustEventForLowSpeed (EVD_LowSpeedSettings low_speed_settings, EVD_DriveEvent event)
{
    EVD_DriveEvent ret = event;
    EVD_LowSpeedSettings local_low_speed = (EVD_LowSpeedSettings)(low_speed_settings & EVD_LS_DRV_MASK);
    switch (local_low_speed) {

      case EVD_LS_D_LOW:
	  {
	      switch (event) {
	        case EVD_D_NO_ACTION:
	        case EVD_D_LOW:
	        case EVD_D_HIGH:
	        case EVD_D_OFF:
	        case EVD_D_PREV:
	        case EVD_D_UNKNOWN:
		  ret = EVD_D_LOW;
		  break;
	        default: // all other events are passed through
		  break;
	      }
	  }
	  break;
      case EVD_LS_D_HIGH:
	  {
	      switch (event) {
	        case EVD_D_NO_ACTION:
	        case EVD_D_LOW:
	        case EVD_D_HIGH:
	        case EVD_D_OFF:
	        case EVD_D_PREV:
	        case EVD_D_UNKNOWN:
		  ret = EVD_D_HIGH;
		  break;
	        default: // all other events are passed through
		  break;
	      }
	  }
	  break;
      case EVD_LS_D_OFF:
	  {
	      switch (event) {
	        case EVD_D_NO_ACTION:
	        case EVD_D_LOW:
	        case EVD_D_HIGH:
	        case EVD_D_OFF:
	        case EVD_D_PREV:
	        case EVD_D_UNKNOWN:
		  ret = EVD_D_OFF;
		  break;
	        default: // all other events are passed through
		  break;
	      }
	  }
	  break;
      case EVD_LS_D_ON:
	  {
	      switch (event) {
	        case EVD_D_NO_ACTION:
	        case EVD_D_OFF:
		  ret = EVD_D_PREV;
		  break;
	        default: // all other events are passed through
		  break;
	      }
	  }
	  break;
    }
    return ret;
}

void EVD_DriveStream::
FilterEvents (EVD_DriveStruct *event_array, int num_events, EVD_LowSpeedSettings low_speed_settings)
{
    if ((event_array != NULL) && (num_events > 0)) {
	EVD_LowSpeedSettings local_low_speed = (EVD_LowSpeedSettings)(low_speed_settings & EVD_LS_DIR_MASK);
	EVD_LowSpeedSettings local_drv_low_speed = (EVD_LowSpeedSettings)(low_speed_settings & EVD_LS_DRV_MASK);
	EVD_DriveEvent bg_event = EVD_D_PREV;
	EVD_DriveEvent curr_event = EVD_D_NO_ACTION;
	for (int ii = 0; ii < num_events; ii++) {
	    EVD_DriveEvent event = event_array[ii].Event;
	    if (ii == 0 && event == EVD_D_UNKNOWN && local_low_speed != EVD_LS_DIR_OUT) {
		switch (local_drv_low_speed) {
		  case EVD_LS_D_LOW:
		    {
			event = EVD_D_LOW;
		    }
		    break;
		  case EVD_LS_D_HIGH:
		    {
			event = EVD_D_HIGH;
		    }
		    break;
		  case EVD_LS_D_OFF:
		    {
			event = EVD_D_OFF;
		    }
		    break;
		  case EVD_LS_D_ON:
		    {
			event = EVD_D_PREV;
		    }
		    break;
		  default:
		    break;
		}
		event_array[ii].Event = event;
	    }
	    switch (event) {
		case EVD_D_LOW:
		    {
			curr_event = EVD_D_LOW;
			bg_event = EVD_D_LOW;
		    }
		    break;
		case EVD_D_HIGH:
		    {
			curr_event = EVD_D_HIGH;
			bg_event = EVD_D_HIGH;
		    }
		    break;
		case EVD_D_OFF:
		    {
			curr_event = EVD_D_OFF;
		    }
		    break;
		case EVD_D_PREV:
		    {
			event_array[ii].Event = bg_event;
			curr_event = bg_event;
		    }
		    break;
	        case EVD_D_UNKNOWN:
		    {
			if (local_low_speed == EVD_LS_DIR_OUT)
			    curr_event = EVD_D_NO_ACTION;
			else if (local_low_speed == EVD_LS_DIR_IN)
			    curr_event = EVD_D_PREV;
			else if (ii > 0)
			    curr_event = EVD_D_PREV;
			else
			    curr_event = EVD_D_UNKNOWN;
			event_array[ii].Event = curr_event;
			// two prev events in a row result in extra lines in double bars, put them on top
			// of each other
			if (ii > 0 && curr_event == EVD_D_PREV && event_array[ii-1].Event == EVD_D_PREV)
			    event_array[ii].Time = event_array[ii-1].Time;
		    }
		    break;
		case EVD_D_NO_ACTION:
		case EVD_D_PERIOD_MARK:
		case EVD_D_ERROR:
		case EVD_D_MAX_DRIVE:
		default:
		    break;
	    }
	}
    }
}

//
// Class EVD_CompareStream
//

const char *
EVD_CompareEventString (EVD_CompareEvent event)
{
    switch (event) {
	case EVD_C_NO_STATE:
	    return "EVD_C_NO_STATE";
	case EVD_C_HIGH:
	    return "EVD_C_HIGH";
	case EVD_C_LOW:
	    return "EVD_C_LOW";
	case EVD_C_FLOAT:
	    return "EVD_C_FLOAT";
	case EVD_C_VALID:
	    return "EVD_C_VALID";
	case EVD_C_WIN_HIGH:
	    return "EVD_C_WIN_HIGH";
	case EVD_C_WIN_LOW:
	    return "EVD_C_WIN_LOW";
	case EVD_C_WIN_FLOAT:
	    return "EVD_C_WIN_FLOAT";
	case EVD_C_WIN_VALID:
	    return "EVD_C_WIN_VALID";
	case EVD_C_WIN_CONT_HIGH:
	    return "EVD_C_WIN_CONT_HIGH";
	case EVD_C_WIN_CONT_LOW:
	    return "EVD_C_WIN_CONT_LOW";
	case EVD_C_WIN_CONT_FLOAT:
	    return "EVD_C_WIN_CONT_FLOAT";
	case EVD_C_WIN_CONT_VALID:
	    return "EVD_C_WIN_CONT_VALID";
	case EVD_C_WIN_CLOSE:
	    return "EVD_C_WIN_CLOSE";
	case EVD_C_PERIOD_MARK:
	    return "EVD_C_PERIOD_MARK";
	default:
	    break;
    }
    return "INVALID";
}

#define EVD_WORDS_PER_COMPARE_STRUCT	(sizeof(EVD_CompareStruct)/sizeof(int32))

static int32 NIL_Compare_struct[EVD_WORDS_PER_COMPARE_STRUCT] = { 0 };

EVD_CompareStream::
EVD_CompareStream (EVD_StreamHandle handle, int32 pin_index, int32 group) :
	EVD_BaseStream (EVD_CompareStreamType, handle, pin_index, group), StreamFailed (FALSE)
{
}

EVD_CompareStream::
EVD_CompareStream (const EVD_CompareStream &other) :
	EVD_BaseStream (other), StreamFailed (other.StreamFailed)
{
}

EVD_CompareStream::
~EVD_CompareStream ()
{
}

EVD_CompareStream &EVD_CompareStream::
operator = (const EVD_CompareStream &other)
{
    if (this != &other) {
	this->EVD_BaseStream::operator=(other);
	StreamFailed = other.StreamFailed;
    }
    return *this;
}

const EVD_CompareStruct &EVD_CompareStream::
operator [] (int event) const
{
    if (ValidEvent (event)) {
	const EVD_CompareStruct *arr = (const EVD_CompareStruct *) Data.GetArray ();
	if (arr != NULL) {
	    return arr[event];
	}
    }
    return *((const EVD_CompareStruct *)&NIL_Compare_struct);
}

EVD_CompareStruct &EVD_CompareStream::
operator [] (int event)
{
    if (event >= 0) {
	PreSize(event);
	EVD_CompareStruct *arr = (EVD_CompareStruct *) Data.GetArray ();
	if (arr != NULL) {
	    return arr[event];
	}
    }
    return *((EVD_CompareStruct *)&NIL_Compare_struct);
}

const EVD_CompareStream *EVD_CompareStream::
GetCompareStreamPtr () const
{
    return this;
}

EVD_CompareStream *EVD_CompareStream::
GetCompareStreamPtr ()
{
    return this;
}

const EVD_CompareStruct *EVD_CompareStream::
GetCompareArray () const
{
    return (const EVD_CompareStruct *)Data.GetArray ();
}

EVD_CompareStruct *EVD_CompareStream::
GetCompareArray ()
{
    return (EVD_CompareStruct *)Data.GetArray ();
}

void EVD_CompareStream::
SetStreamFailed (boolean failed)
{
    StreamFailed = failed;
}

boolean EVD_CompareStream::
GetStreamFailed () const
{
    return StreamFailed;
}

int EVD_CompareStream::
GetEventSize () const
{
    return EVD_WORDS_PER_COMPARE_STRUCT;
}

int EVD_CompareStream::
GetNumEventsCalc () const
{
    int largest = Data.LargestDefined ();
    if (largest < 0) {
	return 0;
    }
    return ((largest / EVD_WORDS_PER_COMPARE_STRUCT) + 1);
}

int64 EVD_CompareStream::
GetEventTime (int event) const
{
    if (ValidEvent (event)) {
	const EVD_CompareStruct *event_array = GetCompareArray ();
	if (event_array != NULL) {
	    return event_array[event].Time;
	}
    }
    return EVD_DEFAULT_EVENT_TIME;
}

void EVD_CompareStream::
DebugDump (FILE *file, int indent) const
{
    this->EVD_BaseStream::DebugDump (file, indent);
    int num = GetNumEvents ();
    const EVD_CompareStruct *array = GetCompareArray ();
    fprintf (file, "%sEVD_CompareStream: %0*tX, Size: %d\n", EV_NS(evInd (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this, num); // 32_to_64_porting
    int64 cycle_time = 0;
    int cycle_index = 0;
    for (int ii = 0; ii < num; ii++) {
	if (array[ii].Event == EVD_C_PERIOD_MARK) {
	    cycle_time = array[ii].Time;
	    cycle_index++;
	}
	fprintf (file, "%s%03d %6sS %6sS %15s\n",
		EV_NS(evInd (indent+1)), cycle_index, EV_NS(feng (TicksToTime(array[ii].Time))),
		EV_NS(feng (TicksToTime(array[ii].Time - cycle_time))),
		EV_NS(EVD_CompareEventString (array[ii].Event)));
    }
}

void EVD_CompareStream::
DebugDump_dbg () const
{
    DebugDump (stdout, 0);
}

boolean EVD_CompareStream::
IsCompareEvent (UTL_StateType state)
{
    return (boolean)(GetEvent (state) != EVD_C_NO_STATE);
}

EVD_CompareEvent EVD_CompareStream::
GetEvent (UTL_StateType state)
{
    EVD_CompareEvent ret = EVD_C_NO_STATE;
    switch (state) {
	case UTL_NO_STATE:
	    ret = EVD_C_NO_STATE;
	    break;
	case UTL_CP_H:
	    ret = EVD_C_HIGH;
	    break;
	case UTL_CP_L:
	    ret = EVD_C_LOW;
	    break;
	case UTL_CP_F:
	    ret = EVD_C_FLOAT;
	    break;
	case UTL_CP_FNOT:
	    ret = EVD_C_VALID;
	    break;
	case UTL_CP_OPEN_H:
	    ret = EVD_C_WIN_HIGH;
	    break;
	case UTL_CP_CONT_H:
	    ret = EVD_C_WIN_CONT_HIGH;
	    break;
	case UTL_CP_OPEN_L:
	    ret = EVD_C_WIN_LOW;
	    break;
	case UTL_CP_CONT_L:
	    ret = EVD_C_WIN_CONT_LOW;
	    break;
	case UTL_CP_OPEN_F:
	    ret = EVD_C_WIN_FLOAT;
	    break;
	case UTL_CP_CONT_F:
	    ret = EVD_C_WIN_CONT_FLOAT;
	    break;
	case UTL_CP_OPEN_FNOT:
	    ret = EVD_C_WIN_VALID;
	    break;
	case UTL_CP_CONT_FNOT:
	    ret = EVD_C_WIN_CONT_VALID;
	    break;
	case UTL_CP_CLOSE_H:
	case UTL_CP_CLOSE_L:
	case UTL_CP_CLOSE_F:
	case UTL_CP_CLOSE_FNOT:
	    ret = EVD_C_WIN_CLOSE;
	    break;
	default:
	    ret = EVD_C_NO_STATE;
	    break;
    }
    return ret;
}

EVD_CompareEvent EVD_CompareStream::
AdjustEventForLowSpeed (EVD_LowSpeedSettings low_speed_settings, EVD_CompareEvent event)
{
    static boolean prev_win_event_removed = FALSE;
    EVD_CompareEvent ret = event;
    EVD_LowSpeedSettings local_low_speed = (EVD_LowSpeedSettings)(low_speed_settings & EVD_LS_CMP_MASK);
    switch (local_low_speed) {

      case EVD_LS_C_ACTIVE:
	  {
	      switch (event) {
	        case EVD_C_WIN_FLOAT:
	        case EVD_C_WIN_CONT_FLOAT:
		    prev_win_event_removed = TRUE;
	        case EVD_C_FLOAT:
		  ret = EVD_C_NO_STATE;
		  break;
	        case EVD_C_WIN_CLOSE: // remove close window if opening event was removed
		  if (prev_win_event_removed) {
		      prev_win_event_removed = FALSE;
		      ret = EVD_C_NO_STATE;
		  }
		  break;
	        default: // all other events are passed through
		  break;
	      }
	  }
	  break;
      case EVD_LS_C_FLOAT:
	  {
	      switch (event) {
	        case EVD_C_WIN_HIGH:
	        case EVD_C_WIN_LOW:
	        case EVD_C_WIN_VALID:
	        case EVD_C_WIN_CONT_HIGH:
	        case EVD_C_WIN_CONT_LOW:
	        case EVD_C_WIN_CONT_VALID:
		    prev_win_event_removed = TRUE;
	        case EVD_C_HIGH:
	        case EVD_C_LOW:
	        case EVD_C_VALID:
		  ret = EVD_C_NO_STATE;
		  break;
	        case EVD_C_WIN_CLOSE: // remove close window if opening event was removed
		  if (prev_win_event_removed) {
		      prev_win_event_removed = FALSE;
		      ret = EVD_C_NO_STATE;
		  }
		  break;
	        default: // all other events are passed through
		  break;
	      }
	  }
	  break;
      case EVD_LS_C_MASK:
	  {
	      switch (event) {
	        case EVD_C_HIGH:
	        case EVD_C_LOW:
	        case EVD_C_FLOAT:
	        case EVD_C_VALID:
	        case EVD_C_WIN_HIGH:
	        case EVD_C_WIN_LOW:
	        case EVD_C_WIN_FLOAT:
	        case EVD_C_WIN_VALID:
	        case EVD_C_WIN_CONT_HIGH:
	        case EVD_C_WIN_CONT_LOW:
	        case EVD_C_WIN_CONT_FLOAT:
	        case EVD_C_WIN_CONT_VALID:
	        case EVD_C_WIN_CLOSE:
		  ret = EVD_C_NO_STATE;
		  break;
	        default: // all other events are passed through
		  break;
	      }
	  }
	  break;
    }
    return ret;
}

//
// Class EVD_ResponseStream
//

const char *
EVD_ResponseEventString (EVD_ResponseEvent event)
{
    switch (event) {
	case EVD_R_HIGH:
	    return "EVD_R_HIGH";
	case EVD_R_LOW:
	    return "EVD_R_LOW";
	case EVD_R_FLOAT:
	    return "EVD_R_FLOAT";
	case EVD_R_ERROR:
	    return "EVD_R_ERROR";
	case EVD_R_MAX_RESPONSE:
	default:
	    break;
    }
    return "INVALID";
}

#define EVD_WORDS_PER_RESPONSE_STRUCT	(sizeof(EVD_ResponseStruct)/sizeof(int32))

static int32 NIL_Response_struct[EVD_WORDS_PER_RESPONSE_STRUCT] = { 0 };

EVD_ResponseStream::
EVD_ResponseStream (EVD_StreamHandle handle, int32 pin_index, int32 group) :
	EVD_BaseStream (EVD_ResponseStreamType, handle, pin_index, group)
{
}

EVD_ResponseStream::
EVD_ResponseStream (const EVD_ResponseStream &other) : EVD_BaseStream (other)
{
}

EVD_ResponseStream::
~EVD_ResponseStream ()
{
}

EVD_ResponseStream &EVD_ResponseStream::
operator = (const EVD_ResponseStream &other)
{
    if (this != &other) {
	this->EVD_BaseStream::operator=(other);
    }
    return *this;
}

const EVD_ResponseStruct &EVD_ResponseStream::
operator [] (int event) const
{
    if (ValidEvent (event)) {
	const EVD_ResponseStruct *arr = (const EVD_ResponseStruct *) Data.GetArray ();
	if (arr != NULL) {
	    return arr[event];
	}
    }
    return *((const EVD_ResponseStruct *)&NIL_Response_struct);
}

EVD_ResponseStruct &EVD_ResponseStream::
operator [] (int event)
{
    if (event >= 0) {
	PreSize(event);
	EVD_ResponseStruct *arr = (EVD_ResponseStruct *) Data.GetArray ();
	if (arr != NULL) {
	    return arr[event];
	}
    }
    return *((EVD_ResponseStruct *)&NIL_Response_struct);
}

const EVD_ResponseStream *EVD_ResponseStream::
GetResponseStreamPtr () const
{
    return this;
}

EVD_ResponseStream *EVD_ResponseStream::
GetResponseStreamPtr ()
{
    return this;
}

const EVD_ResponseStruct *EVD_ResponseStream::
GetResponseArray () const
{
    return (const EVD_ResponseStruct *)Data.GetArray ();
}

EVD_ResponseStruct *EVD_ResponseStream::
GetResponseArray ()
{
    return (EVD_ResponseStruct *)Data.GetArray ();
}

int EVD_ResponseStream::
GetEventSize () const
{
    return EVD_WORDS_PER_RESPONSE_STRUCT;
}

int EVD_ResponseStream::
GetNumEventsCalc () const
{
    int largest = Data.LargestDefined ();
    if (largest < 0) {
	return 0;
    }
    return ((largest / EVD_WORDS_PER_RESPONSE_STRUCT) + 1);
}

int64 EVD_ResponseStream::
GetEventTime (int event) const
{
    if (ValidEvent (event)) {
	const EVD_ResponseStruct *event_array = GetResponseArray ();
	if (event_array != NULL) {
	    return event_array[event].Time;
	}
    }
    return EVD_DEFAULT_EVENT_TIME;
}

void EVD_ResponseStream::
DebugDump (FILE *file, int indent) const
{
    this->EVD_BaseStream::DebugDump (file, indent);
    int num = GetNumEvents ();
    const EVD_ResponseStruct *array = GetResponseArray ();
    fprintf (file, "%sEVD_ResponseStream: %0*tX, Size: %d, Array: 0x%0*tX\n", EV_NS(evInd (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this, num, int(sizeof(uintptr_t)<<1), (uintptr_t)array); // 32_to_64_porting
    if (array != NULL) {
	int64 cycle_time = 0;
	int cycle_index = 0;
	for (int ii = 0; ii < num; ii++) {
	    fprintf (file, "%s%6sS %15s\n", EV_NS(evInd (indent+1)), EV_NS(feng (TicksToTime(array[ii].Time))),
		    EV_NS(EVD_ResponseEventString (array[ii].Event)));
	}
    }
}

void EVD_ResponseStream::
DebugDump_dbg () const
{
    DebugDump (stdout, 0);
}

EVD_ResponseEvent EVD_ResponseStream::
GetEvent (UTL_StateType state)
{
    EVD_ResponseEvent ret = EVD_R_ERROR;
    switch (state) {
	case UTL_DR_H:
	    ret = EVD_R_HIGH;
	    break;
	case UTL_DR_L:
	    ret = EVD_R_LOW;
	    break;
	case UTL_DR_OFF:
	    ret = EVD_R_FLOAT;
	    break;
	default:
	    ret = EVD_R_ERROR;
	    break;
    }
    return ret;
}

//
// Class EVD_ScopeStream
//

#define EVD_WORDS_PER_SCOPE_STRUCT	(sizeof(EVD_ScopeStruct)/sizeof(int32))

static int32 NIL_Scope_struct[EVD_WORDS_PER_SCOPE_STRUCT] = { 0 };

EVD_ScopeStream::
EVD_ScopeStream (EVD_StreamHandle handle, int32 pin_index, int32 group) :
	EVD_BaseStream (EVD_ScopeStreamType, handle, pin_index, group), Resolution (0.0), Low (0.0), High (0.0)
{
}

EVD_ScopeStream::
EVD_ScopeStream (const EVD_ScopeStream &other) : EVD_BaseStream (other), Resolution (other.Resolution),
						Low (other.Low), High (other.High)
{
}

EVD_ScopeStream::
~EVD_ScopeStream ()
{
}

EVD_ScopeStream &EVD_ScopeStream::
operator = (const EVD_ScopeStream &other)
{
    if (this != &other) {
	this->EVD_BaseStream::operator=(other);
	Resolution = other.Resolution;
	Low = other.Low;
	High = other.High;
    }
    return *this;
}

const EVD_ScopeStruct &EVD_ScopeStream::
operator [] (int event) const
{
    if (ValidEvent (event)) {
	const EVD_ScopeStruct *arr = (const EVD_ScopeStruct *) Data.GetArray ();
	if (arr != NULL) {
	    return arr[event];
	}
    }
    return *((const EVD_ScopeStruct *)&NIL_Scope_struct);
}

EVD_ScopeStruct &EVD_ScopeStream::
operator [] (int event)
{
    if (event >= 0) {
	PreSize(event);
	EVD_ScopeStruct *arr = (EVD_ScopeStruct *) Data.GetArray ();
	if (arr != NULL) {
	    return arr[event];
	}
    }
    return *((EVD_ScopeStruct *)&NIL_Scope_struct);
}

const EVD_ScopeStream *EVD_ScopeStream::
GetScopeStreamPtr () const
{
    return this;
}

EVD_ScopeStream *EVD_ScopeStream::
GetScopeStreamPtr ()
{
    return this;
}

const EVD_ScopeStruct *EVD_ScopeStream::
GetScopeArray () const
{
    return (const EVD_ScopeStruct *)Data.GetArray ();
}

EVD_ScopeStruct *EVD_ScopeStream::
GetScopeArray ()
{
    return (EVD_ScopeStruct *)Data.GetArray ();
}

void EVD_ScopeStream::
SetStreamResolution (double resolution)
{
    Resolution = resolution;
}

double EVD_ScopeStream::
GetStreamResolution () const
{
    return Resolution;
}

void EVD_ScopeStream::
SetStreamLow (double low)
{
    Low = low;
}

double EVD_ScopeStream::
GetStreamLow () const
{
    return Low;
}

void EVD_ScopeStream::
SetStreamHigh (double high)
{
    High = high;
}

double EVD_ScopeStream::
GetStreamHigh () const
{
    return High;
}

int EVD_ScopeStream::
GetEventSize () const
{
    return EVD_WORDS_PER_SCOPE_STRUCT;
}

int EVD_ScopeStream::
GetNumEventsCalc () const
{
    int largest = Data.LargestDefined ();
    if (largest < 0) {
	return 0;
    }
    return ((largest / EVD_WORDS_PER_SCOPE_STRUCT) + 1);
}

int64 EVD_ScopeStream::
GetEventTime (int event) const
{
    if (ValidEvent (event)) {
	const EVD_ScopeStruct *event_array = GetScopeArray ();
	if (event_array != NULL) {
	    return event_array[event].Time;
	}
    }
    return EVD_DEFAULT_EVENT_TIME;
}

void EVD_ScopeStream::
DebugDump (FILE *file, int indent) const
{
    this->EVD_BaseStream::DebugDump (file, indent);
    int num = GetNumEvents ();
    const EVD_ScopeStruct *array = GetScopeArray ();
    fprintf (file, "%sEVD_ScopeStream: %0*tX, Size: %d, Array: 0x%0*tX\n", EV_NS(evInd (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this, num, int(sizeof(uintptr_t)<<1), (uintptr_t)array); // 32_to_64_porting
    if (array != NULL) {
	int64 cycle_time = 0;
	int cycle_index = 0;
	for (int ii = 0; ii < num; ii++) {
	    fprintf (file, "%s%6sS %15s\n", EV_NS(evInd (indent+1)), EV_NS(feng (TicksToTime(array[ii].Time))),
		    EV_NS(feng (array[ii].Event)));
	}
    }
}

void EVD_ScopeStream::
DebugDump_dbg () const
{
    DebugDump (stdout, 0);
}

//
// Class EVD_EventCache
//
// 
// int64 RefTime;
// int64 Period;
// VIntArray DriveEvents;
// VIntArray CompareEvents;
// 

EVD_EventCache::
EVD_EventCache (int pgid) : RefTime (0), Period (0), DriveEvents (0, EVD_WORDS_PER_DRIVE_STRUCT * 16, 0),
                    CompareEvents (0, EVD_WORDS_PER_COMPARE_STRUCT * 16, 0), NumDrive (0), NumCompare (0),
                    LastDrive (EVD_D_UNKNOWN), DriveState (EVD_DS_UNKNOWN), Pgid (pgid), PgidMux ((int)EV_Pgid::NIL)
{
}

EVD_EventCache::
EVD_EventCache (int pgid, int pgidmux) : RefTime (0), Period (0), DriveEvents (0, EVD_WORDS_PER_DRIVE_STRUCT * 16, 0),
                    CompareEvents (0, EVD_WORDS_PER_COMPARE_STRUCT * 16, 0), NumDrive (0), NumCompare (0),
                    LastDrive (EVD_D_UNKNOWN), DriveState (EVD_DS_UNKNOWN), Pgid (pgid), PgidMux (pgidmux)
{
}

EVD_EventCache::
EVD_EventCache (EVD_EventCache &other) : RefTime (other.RefTime), Period (other.Period), DriveEvents (other.DriveEvents),
                           CompareEvents (other.CompareEvents), NumDrive (other.NumDrive), NumCompare (other.NumCompare),
                           LastDrive (other.LastDrive), DriveState (other.DriveState), Pgid (other.Pgid),
			   PgidMux (other.PgidMux)
{
}

EVD_EventCache::
~EVD_EventCache ()
{
}

void EVD_EventCache::
PostEvents (EVD_DriveStruct *drive, int &num_drive, boolean add_carry, EVD_CompareStruct *compare, int &num_compare)
{
    if (drive != NULL) {
	int64 next_cycle = RefTime + Period;
	int num_added = 0;
	EVD_DriveStruct *drive_cache = GetDriveArray ();
	if (drive_cache != NULL) {
	    SortDrive ();
	    for (int ii = 0; ii < NumDrive; ii++) {
		if ((ii == 0) && (add_carry)) {
		    /* Check if the first event in the cache occurs (exactly) at the beginning
		     * of the cycle.  If it does skip the carry event and use the event from
		     * the cache (in the next block).  If not and the carry event is requested
		     * add the carry now.
		     */
		    drive[num_drive].Time = RefTime;
		    drive[num_drive++].Event = GetCarryEvent ();
		}
		if (drive_cache[ii].Time < next_cycle) {
		    CheckEvent (drive_cache[ii].Event);
		    // filter out extra events but leave the first two to handle unknown then driver on
		    // condition
		    if (num_drive <= 1 || (num_drive > 0 && (drive_cache[ii].Event != drive[num_drive-1].Event))) {
			drive[num_drive++] = drive_cache[ii]; /* copy the time/event */
		    }
		    num_added++;
		}
		else {
		    break;
		}
	    }
	    RemoveFromDrive (num_added); /* update the cache by removing used events */
	}
	if ((num_added == 0) && (add_carry)) {
	    /* Add carry event if no events were added and carry was requested */
	    EVD_DriveEvent carry_event = GetCarryEvent ();
	    if (num_drive == 0 || (num_drive > 0 && carry_event != drive[num_drive-1].Event)) {
		drive[num_drive].Time = RefTime;
		drive[num_drive++].Event = carry_event;
	    }
	}
	drive[num_drive].Time = next_cycle;
	drive[num_drive++].Event = EVD_D_PERIOD_MARK;
    }
    if (compare != NULL) {
	int64 next_cycle = RefTime + Period;
	int num_added = 0;
	EVD_CompareStruct *compare_cache = GetCompareArray ();
	if (compare_cache != NULL) {
	    SortCompare ();
	    for (int ii = 0; ii < NumCompare; ii++) {
		if (compare_cache[ii].Time < next_cycle) {
		    compare[num_compare++] = compare_cache[ii]; /* copy the time/event */
		    num_added++;
		}
		else {
		    break;
		}
	    }
	    RemoveFromCompare (num_added); /* update the cache by removing used events */
	}
	compare[num_compare].Time = next_cycle;
	compare[num_compare++].Event = EVD_C_PERIOD_MARK;
    }
}

void EVD_EventCache::
PostEventsSplit (boolean odd, EVD_DriveStruct *drive, int &num_drive, boolean add_carry,
	EVD_CompareStruct *compare_a, int &num_compare_a, EVD_CompareStruct *compare_b, int &num_compare_b)
{
    if (drive != NULL) {
	/* Drive split is not supported at this time, so call the normal PostEvents */
	int dummy = 0;
	PostEvents (drive, num_drive, add_carry, NULL, dummy);
    }
    if ((compare_a != NULL) && (compare_b != NULL)) {
	/* Do the split if two streams were passed in */
	int64 next_cycle = RefTime + Period;
	int num_added = 0;
	EVD_CompareStruct *compare_cache = GetCompareArray ();
	/* If this is the odd cycle then compare_a gets the events for this cycle
	 * and compare_b only gets the period marker.
	 */
	EVD_CompareStruct *compare =        odd ? compare_a     : compare_b;
	int &num_compare =                  odd ? num_compare_a : num_compare_b;
	EVD_CompareStruct *compare_other =  odd ? compare_b     : compare_a;
	int &num_compare_other =            odd ? num_compare_b : num_compare_a;
	if (compare_cache != NULL) {
	    SortCompare ();
	    for (int ii = 0; ii < NumCompare; ii++) {
		if (compare_cache[ii].Time < next_cycle) {
		    compare[num_compare++] = compare_cache[ii]; /* copy the time/event */
		    num_added++;
		}
		else {
		    break;
		}
	    }
	    RemoveFromCompare (num_added); /* update the cache by removing used events */
	}
	compare[num_compare].Time = next_cycle;
	compare[num_compare++].Event = EVD_C_PERIOD_MARK;
	compare_other[num_compare_other].Time = next_cycle;
	compare_other[num_compare_other++].Event = EVD_C_PERIOD_MARK;
    }
    else if (compare_a != NULL) {
	/* If only one compare stream is passed in call the normal PostEvents */
	int dummy = 0;
	PostEvents (NULL, dummy, add_carry, compare_a, num_compare_a);
    }
}

void EVD_EventCache::
PreSizeDrive (int num)
{
    if (num > 0) {
	DriveEvents.PreSize (EVD_WORDS_PER_DRIVE_STRUCT * num);
    }
}

void EVD_EventCache::
PreSizeCompare (int num)
{
    if (num > 0) {
	CompareEvents.PreSize (EVD_WORDS_PER_COMPARE_STRUCT * num);
    }
}

EVD_DriveStruct *EVD_EventCache::
GetDriveArray ()
{
    return (EVD_DriveStruct *)DriveEvents.GetArray ();
}

EVD_CompareStruct *EVD_EventCache::
GetCompareArray ()
{
    return (EVD_CompareStruct *)CompareEvents.GetArray ();
}

extern "C" {
    static int EVD_DriveEventCacheSort (const void *ref, const void *to)
    {
	EVD_DriveStruct *ds_ref = (EVD_DriveStruct*)ref;
	EVD_DriveStruct *ds_to = (EVD_DriveStruct*)to;

	int64 result = ds_ref->Time - ds_to->Time;
	if (result > 0) {
	    return 1;
	}
	else if (result < 0) {
	    return -1;
	}
	return 0;
    }

    static int EVD_CompareEventCacheSort (const void *ref, const void *to)
    {
	EVD_CompareStruct *ds_ref = (EVD_CompareStruct*)ref;
	EVD_CompareStruct *ds_to = (EVD_CompareStruct*)to;

	int64 result = ds_ref->Time - ds_to->Time;
	if (result > 0) {
	    return 1;
	}
	else if (result < 0) {
	    return -1;
	}
	return 0;
    }
}

void EVD_EventCache::
SortDrive ()
{
    if (NumDrive > 1) {
	EVD_DriveStruct *drive_array = GetDriveArray ();
	if (drive_array != NULL) {
	    qsort ((char *)drive_array, NumDrive, sizeof(EVD_DriveStruct), EVD_DriveEventCacheSort);
	}
    }
}

void EVD_EventCache::
SortCompare ()
{
    if (NumCompare > 1) {
	EVD_CompareStruct *compare_array = GetCompareArray ();
	if (compare_array != NULL) {
	    qsort ((char *)compare_array, NumCompare, sizeof(EVD_CompareStruct), EVD_CompareEventCacheSort);
	}
    }
}

void EVD_EventCache::
RemoveFromDrive (int num)
{
    if (num > 0) {
	EVD_DriveStruct *drive_array = GetDriveArray ();
	if (drive_array != NULL) {
	    int jj = 0;
	    for (int ii = num; ii < NumDrive; ii++) {
		drive_array[jj++] = drive_array[ii];
	    }
	    NumDrive = jj;
	}
    }
}

void EVD_EventCache::
RemoveFromCompare (int num)
{
    if (num > 0) {
	EVD_CompareStruct *compare_array = GetCompareArray ();
	if (compare_array != NULL) {
	    int jj = 0;
	    for (int ii = num; ii < NumCompare; ii++) {
		compare_array[jj++] = compare_array[ii];
	    }
	    NumCompare = jj;
	}
    }
}

void EVD_EventCache::
CheckEvent (EVD_DriveEvent &event)
{
    /* Get rid of the drive previous event.  Fill it in with the LastDrive event.  */
    if (event == EVD_D_PREV) {
	event = GetLastDrive ();
    }
    SetLastDrive (event);
}

EVD_DriveEvent EVD_EventCache::
GetCarryEvent () const
{
    switch (DriveState) {
	case EVD_DS_OFF    : return EVD_D_OFF;
	case EVD_DS_ON     : return LastDrive;
	case EVD_DS_UNKNOWN:
	default            : return EVD_D_UNKNOWN;
    }
}

EVD_DriveEvent EVD_EventCache::
GetLastDrive () const
{
    return LastDrive;
}

void EVD_EventCache::
SetLastDrive (EVD_DriveEvent event)
{
    switch (event) {
	case EVD_D_LOW:
	case EVD_D_HIGH:
	    LastDrive = event;
	    DriveState = EVD_DS_ON;
	    break;
	case EVD_D_OFF:
	    DriveState = EVD_DS_OFF;
	    break;
	case EVD_D_PERIOD_MARK:
	case EVD_D_ERROR:
	case EVD_D_NO_ACTION:
	case EVD_D_PREV:
	default:
	    break;
    }
}

//
// Class EVD_StreamArrayMap
//

EVD_StreamArrayMap::
EVD_StreamArrayMap () : Map (EVD_NullStreamHandle, 256, 0, 8, 0)
{
}

EVD_StreamArrayMap::
EVD_StreamArrayMap (const EVD_StreamArrayMap &other) : Map (other.Map)
{
}

EVD_StreamArrayMap::
~EVD_StreamArrayMap ()
{
}

EVD_StreamArrayMap &EVD_StreamArrayMap::
operator= (const EVD_StreamArrayMap &other)
{
    Map = other.Map;
    return *this;
}

void EVD_StreamArrayMap::
Zap ()
{
    Map.Zap ();
}

void EVD_StreamArrayMap::
AddHandle (int32 pin_index, EVD_StreamHandle handle)
{
    if ((pin_index >= 0) && (handle != EVD_NullStreamHandle)) {
	Map[pin_index].PreSize (handle);
	int handle_index = NumEntries (pin_index);
	Map[pin_index][handle_index] = handle;
    }
}

int EVD_StreamArrayMap::
NumPins () const
{
    return Map.LargestDefined () + 1;
}

int EVD_StreamArrayMap::
NumEntries (int pin_index) const
{
    if (pin_index >= 0) {
	return Map[pin_index].LargestDefined () + 1;
    }
    return 0;
}

const EVD_StreamHandle *EVD_StreamArrayMap::
GetEntries (int pin_index) const
{
    if (pin_index >= 0) {
	return (const EVD_StreamHandle *)Map[pin_index].GetArray ();
    }
    return (const EVD_StreamHandle *)NULL;
}

EVD_StreamHandle *EVD_StreamArrayMap::
GetEntries (int pin_index)
{
    if (pin_index >= 0) {
	return (EVD_StreamHandle *)Map[pin_index].GetArray ();
    }
    return (EVD_StreamHandle *)NULL;
}

void EVD_StreamArrayMap::
PreSizePin (int pin_index, int num_entries)
{
    Map.SetSize (pin_index, num_entries);
}

void EVD_StreamArrayMap::
Save (FILE *fileptr) const
{
    if (fileptr != NULL) {
	int num_pins = NumPins ();
	EVD_WriteIntToFile (fileptr, num_pins);
	for (int ii = 0; ii < num_pins; ii++) {
	    int num_entries = NumEntries (ii);
	    const EVD_StreamHandle *entries = GetEntries (ii);
	    if ((num_entries > 0) && (entries != NULL)) {
		EVD_WriteIntToFile (fileptr, num_entries);
		for (int aa = 0; aa < num_entries; aa++) {
		    EVD_WriteIntToFile (fileptr, entries[aa]);
		}
	    }
	    else {
		EVD_WriteIntToFile (fileptr, 0);
	    }
	}
    }
}

void EVD_StreamArrayMap::
Load (FILE *fileptr)
{
    if (fileptr != NULL) {
	int num_pins = EVD_ReadIntFromFile (fileptr);
	for (int ii = 0; ii < num_pins; ii++) {
	    int num_entries = EVD_ReadIntFromFile (fileptr);
	    if (num_entries > 0) {
		PreSizePin (ii, num_entries);
		EVD_StreamHandle *entries = GetEntries (ii);
		for (int aa = 0; aa < num_entries; aa++) {
		    int entry = EVD_ReadIntFromFile (fileptr);
		    if (entries != NULL) {  // protect against NULL entries, but advance the file location
			entries[aa] = entry;
		    }
		}
	    }
	}
    }
}

boolean
EVD_ValidString (const char *string)
{
    if (string != NULL) {
	if (string[0] != '\0') {
	    return TRUE;
	}
    }
    return FALSE;
}

// EVD_VWFDataLog stores an array of stream (EVD_BaseStream) pointers.

EVD_VWFDataLog::
EVD_VWFDataLog (EVD_SegInfo *parent) :
	StreamArray (0, EVD_MaxStreamType, 0), Parent (parent)
{
}

EVD_VWFDataLog::
EVD_VWFDataLog (const EVD_VWFDataLog &other) :
	StreamArray (0, EVD_MaxStreamType, 0), Parent (other.Parent)
{
    int num_streams = other.NumStreams ();
    StreamArray.PreSize (num_streams);
    EVD_BaseStream **stream_array = GetStreamPtrArray ();
    if (stream_array != NULL) {
	for (int ii = 0; ii < num_streams; ii++) {
	    const EVD_BaseStream *stream = other.GetStreamPtr (ii);
	    if (stream != NULL) {
		EVD_StreamType type = stream->GetType ();
		switch (type) {
		    case EVD_DriveStreamType:
			{
			    const EVD_DriveStream *old_stream = stream->GetDriveStreamPtr ();
			    if (old_stream != NULL) {
				EVD_DriveStream *new_stream = new EVD_DriveStream (*old_stream);
				if (new_stream != NULL) {
				    stream_array[ii] = new_stream;
				}
			    }
			}
			break;
		    case EVD_CompareStreamType:
			{
			    const EVD_CompareStream *old_stream = stream->GetCompareStreamPtr ();
			    if (old_stream != NULL) {
				EVD_CompareStream *new_stream = new EVD_CompareStream (*old_stream);
				if (new_stream != NULL) {
				    stream_array[ii] = new_stream;
				}
			    }
			}
			break;
		    case EVD_ResponseStreamType:
			{
			    const EVD_ResponseStream *old_stream = stream->GetResponseStreamPtr ();
			    if (old_stream != NULL) {
				EVD_ResponseStream *new_stream = new EVD_ResponseStream (*old_stream);
				if (new_stream != NULL) {
				    stream_array[ii] = new_stream;
				}
			    }
			}
			break;
		    default:
			break;
		}
	    }
	}
    }
}

EVD_VWFDataLog::
~EVD_VWFDataLog ()
{
    Zap ();
}

EVD_VWFDataLog &EVD_VWFDataLog::
operator= (const EVD_VWFDataLog &other)
{
    int num_streams = other.NumStreams ();
    Zap ();
    StreamArray.PreSize (num_streams);
    EVD_BaseStream **stream_array = GetStreamPtrArray ();
    if (stream_array != NULL) {
	for (int ii = 0; ii < num_streams; ii++) {
	    const EVD_BaseStream *stream = other.GetStreamPtr (ii);
	    if (stream != NULL) {
		EVD_StreamType type = stream->GetType ();
		switch (type) {
		    case EVD_DriveStreamType:
			{
			    const EVD_DriveStream *old_stream = stream->GetDriveStreamPtr ();
			    if (old_stream != NULL) {
				EVD_DriveStream *new_stream = new EVD_DriveStream (*old_stream);
				if (new_stream != NULL) {
				    stream_array[ii] = new_stream;
				}
			    }
			    break;
			}
		    case EVD_CompareStreamType:
			{
			    const EVD_CompareStream *old_stream = stream->GetCompareStreamPtr ();
			    if (old_stream != NULL) {
				EVD_CompareStream *new_stream = new EVD_CompareStream (*old_stream);
				if (new_stream != NULL) {
				    stream_array[ii] = new_stream;
				}
			    }
			    break;
			}
		    case EVD_ResponseStreamType:
			{
			    const EVD_ResponseStream *old_stream = stream->GetResponseStreamPtr ();
			    if (old_stream != NULL) {
				EVD_ResponseStream *new_stream = new EVD_ResponseStream (*old_stream);
				if (new_stream != NULL) {
				    stream_array[ii] = new_stream;
				}
			    }
			    break;
			}
		    default:
			break;
		}
	    }
	}
    }
    return *this;
}

void EVD_VWFDataLog::
Zap ()
{
    int num_streams = NumStreams ();
    EVD_BaseStream **stream_array = GetStreamPtrArray ();
    for (int ii = 0; ii < num_streams; ii++) {
	if (stream_array[ii] != NULL) {
	    delete stream_array[ii];
	    stream_array[ii] = NULL;
	}
    }
    Map.Zap ();
}

void EVD_VWFDataLog::
PreSize (int num_handles)
{
    StreamArray.PreSize (num_handles);
}

const EVD_BaseStream *EVD_VWFDataLog::
operator[] (int handle) const
{
    return GetStreamPtr (handle);
}

EVD_BaseStream *EVD_VWFDataLog::
operator[] (int handle)
{
    return GetStreamPtr (handle);
}

const EVD_BaseStream *EVD_VWFDataLog::
GetStreamPtr (EVD_StreamHandle handle) const
{
    if (ValidHandle (handle)) {
	const EVD_BaseStream **arr = (const EVD_BaseStream **) StreamArray.GetArray ();
	if (arr != NULL) {
	    return arr[handle];
	}
    }
    return NULL;
}

EVD_BaseStream *EVD_VWFDataLog::
GetStreamPtr (EVD_StreamHandle handle)
{
    if (ValidHandle (handle)) {
	EVD_BaseStream **arr = (EVD_BaseStream **) StreamArray.GetArray ();
	if (arr != NULL) {
	    return arr[handle];
	}
    }
    return NULL;
}

const EVD_BaseStream **EVD_VWFDataLog::
GetStreamPtrArray () const
{
    const EVD_BaseStream **arr = (const EVD_BaseStream **) StreamArray.GetArray ();
    return arr;
}

EVD_BaseStream **EVD_VWFDataLog::
GetStreamPtrArray ()
{
    EVD_BaseStream **arr = (EVD_BaseStream **) StreamArray.GetArray ();
    return arr;
}

void EVD_VWFDataLog::
GetStreamPtrArray (EV_Pgid pgid, EVD_StreamPtrArray &ptrs) const
{
    ptrs.Zap ();
    if (Parent != NULL) {
	int index = Parent->FindPgid (pgid);
	if (index >= 0) {
	    const EVD_StreamHandle *handles = Map.GetEntries (index);
	    if (handles != NULL) {
		int num_handles = Map.NumEntries (index);
		ptrs.PreSize (num_handles);
		for (int ii = 0; ii < num_handles; ii++) {
		    ptrs.AddStream (GetStreamPtr (handles[ii]));
		}
	    }
	}
    }
}

int EVD_VWFDataLog::
NumStreams () const
{
    return StreamArray.LargestDefined () + 1;
}
boolean EVD_VWFDataLog::
ValidHandle (EVD_StreamHandle handle) const
{
    int num_streams = NumStreams ();
    if ((handle >= 0) && (handle < num_streams)) {
	return TRUE;
    }
    return FALSE;
}

EVD_StreamHandle EVD_VWFDataLog::
FindStream (EVD_StreamType type, int32 pin_index, int32 group) const
{
    int num_streams = NumStreams ();
    for (int ii = 0; ii < num_streams; ii++) {
	const EVD_BaseStream *stream = GetStreamPtr (ii);
	if (stream != NULL) {
	    if ((type == stream->GetType ()) && (pin_index == stream->GetPinIndex ()) && (group == stream->GetGroup ())) {
		return ii;
	    }
	}
    }
    return EVD_NullStreamHandle;
}

/* AddStream only allows a type/group combo that doesn't already exist */

EVD_StreamHandle EVD_VWFDataLog::
AddStream (EVD_StreamType type, int32 pin_index, int32 group)
{
    if (FindStream (type, pin_index, group) == EVD_NullStreamHandle) { // make sure stream type/group doesn't already exist
	EVD_StreamHandle handle = FindAvailableHandle ();
	PreSize (handle);
	EVD_BaseStream **stream_array = GetStreamPtrArray ();
	if (stream_array != NULL) {
	    EVD_BaseStream *stream = CreateStream (handle, type, pin_index, group);
	    if (stream != NULL) {
		stream_array[handle] = stream;
		Map.AddHandle (pin_index, handle);
		return handle;
	    }
	}
    }
    return EVD_NullStreamHandle;
}

void EVD_VWFDataLog::
SetParent (EVD_SegInfo *parent)
{
    Parent = parent;
}

EVD_BaseStream *EVD_VWFDataLog::
CreateStream (EVD_StreamHandle handle, EVD_StreamType type, int32 pin_index, int32 group)
{
    switch (type) {
	case EVD_DriveStreamType:
	    return new EVD_DriveStream (handle, pin_index, group);
	case EVD_CompareStreamType:
	    return new EVD_CompareStream (handle, pin_index, group);
	case EVD_ResponseStreamType:
	    return new EVD_ResponseStream (handle, pin_index, group);
	case EVD_ScopeStreamType:
	    return new EVD_ScopeStream (handle, pin_index, group);
	default:
	    break;
    }
    return NULL;
}

EVD_StreamHandle EVD_VWFDataLog::
FindAvailableHandle (boolean search) const
{
    int num_streams = NumStreams ();
    if (search) {
	const EVD_BaseStream **stream_array = GetStreamPtrArray ();
	for (int ii = 0; ii < num_streams; ii++) {
	    if (stream_array[ii] == NULL) {
		return ii;
	    }
	}
    }
    return num_streams;

}

char EVD_PDWFPATH[256] = { '\0' };
char EVD_PDWFNAME[256] = { '\0' };

const char *EVD_VWFDataLog::
GetFileName ()
{
    if (strlen (EVD_PDWFPATH) == 0) {
	const char *home = getenv ("HOME");
	if ((home == NULL) || (home[0] == '\0')) {
	    return NULL;
	}
	strncpy (EVD_PDWFPATH, home, 256);
    }
    if (strlen (EVD_PDWFNAME) == 0) {
	sprintf (EVD_PDWFNAME, "%s", "WAVEFORMCACHE");
    }
    char buff[512];
    snprintf (buff, 512, "%s/%s.wf", EVD_PDWFPATH, EVD_PDWFNAME);
    return EV_Buffer::Submit(buff);
}

/* The cache file will look like this:

int num_streams
int fseek location of stream pointer table
int fseek location of stream map
** stream pointer table - PER STREAM ***
int fseek location of stream
** stream map ***
saved by EVD_StreamArrayMap
** streams - PER STREAM ***

*/

void EVD_VWFDataLog::
Save (const char *filename) const
{
    if (!EVD_ValidString (filename)) {
	filename = GetFileName ();
	if (!EVD_ValidString (filename)) {
	    return;
	}
    }
    int num_streams = NumStreams ();
    const EVD_BaseStream **stream_array = GetStreamPtrArray ();
    if ((stream_array != NULL) && (num_streams > 0)) {
	VIntArray FileTable (-1, num_streams, num_streams);
	int *file_index_table = FileTable.GetArray ();
	FILE *fileptr = fopen (filename, "w");
	if (fileptr != NULL) {
	    int num_streams_location = 0;
	    int table_location = 0;
	    int map_location = 0;
	    int num_streams_ptr_location = ftell (fileptr);
	    EVD_WriteIntToFile (fileptr, 0);  // place holder - num_streams known, but write it later as a safety check
	    int table_ptr_location = ftell (fileptr);
	    EVD_WriteIntToFile (fileptr, table_location); // place holder
	    int map_ptr_location = ftell (fileptr);
	    EVD_WriteIntToFile (fileptr, map_location);   // place holder
	    table_location = ftell (fileptr);
	    /* Initialize stream locations to -1 */
	    for (int ii = 0; ii < num_streams; ii++) {
		EVD_WriteIntToFile (fileptr, -1);
	    }
	    map_location = ftell (fileptr);
	    Map.Save (fileptr);
	    int first_stream_location = ftell (fileptr);
	    int current_stream_location = first_stream_location;
	    int next_stream_location = -1;
	    for (int aa = 0; aa < num_streams; aa++) {
		if (stream_array[aa] != NULL) {
		    stream_array[aa]->Save (fileptr);
		    next_stream_location = ftell (fileptr);
		    if (next_stream_location > current_stream_location) {
			file_index_table[aa] = current_stream_location;
			current_stream_location = next_stream_location;
		    }
		}
	    }
	    if (fseek (fileptr, table_location, SEEK_SET) == 0) {
		for (int bb = 0; bb < num_streams; bb++) {
		    EVD_WriteIntToFile (fileptr, file_index_table[bb]);
		}
		if (fseek (fileptr, map_ptr_location, SEEK_SET) == 0) {
		    EVD_WriteIntToFile (fileptr, map_location);   // fill in place holder
		    if (fseek (fileptr, table_ptr_location, SEEK_SET) == 0) {
			EVD_WriteIntToFile (fileptr, table_location); // fill in place holder
			if (fseek (fileptr, num_streams_ptr_location, SEEK_SET) == 0) {
			    /* if we get to this point all is well and num_streams will be valid
			     * otherwise num_streams in the file will be 0 telling Load to do nothing
			     */
			    EVD_WriteIntToFile (fileptr, num_streams); // fill in place holder
			}
		    }
		}
	    }
	    fclose (fileptr);
	}
    }
}

void EVD_VWFDataLog::
Load (const char *filename)
{
    if (!EVD_ValidString (filename)) {
	filename = GetFileName ();
	if (!EVD_ValidString (filename)) {
	    return;
	}
    }
    FILE *fileptr = fopen (filename, "r");
    if (fileptr != NULL) {
	int num_streams = EVD_ReadIntFromFile (fileptr);
	if (num_streams > 0) {
	    Zap ();
	    PreSize (num_streams);
	    int table_ptr_location = EVD_ReadIntFromFile (fileptr);
	    int map_ptr_location = EVD_ReadIntFromFile (fileptr);
	    VIntArray FileTable (-1, num_streams, num_streams);
	    int *file_index_table = FileTable.GetArray ();
	    for (int ii = 0; ii < num_streams; ii++) {
		file_index_table[ii] = EVD_ReadIntFromFile (fileptr);
	    }
	    fseek (fileptr, map_ptr_location, SEEK_SET);
	    Map.Load (fileptr);
	    EVD_StreamType type = EVD_MaxStreamType;
	    EVD_StreamHandle handle = EVD_NullStreamHandle;
	    int pinindex = 0, group = 0;
	    EVD_BaseStream **stream_array = GetStreamPtrArray ();
	    if (stream_array != NULL) {
		for (int aa = 0; aa < num_streams; aa++) {
		    if (file_index_table[aa] >= 0) {
			fseek (fileptr, file_index_table[aa], SEEK_SET);
			if (EVD_BaseStream::CollectDataFromFile (fileptr, TRUE, type, handle, pinindex, group)) {
			    if (handle != EVD_NullStreamHandle) {
				EVD_BaseStream *stream = CreateStream (handle, type, pinindex, group);
				if (stream != NULL) {
				    stream->Load (fileptr);
				    stream_array[handle] = stream;
				}
			    }
			}
		    }
		}
	    }
	}
	fclose (fileptr);
    }
}

//
// Class EVD_PinInfo
//

EVD_PinInfo::
EVD_PinInfo () :
Parent(NULL),
Pgid(-1),
Pinid(-1),
DirtyFlag(0),
NumCycles(0),
AliasChar(BASE_SHMINFO,(char)0, 1),
ColorData(BASE_SHMINFO,0, 1),
BkColorData(BASE_SHMINFO, EVD_PatSourceDefault, 1),
EditFlags(BASE_SHMINFO,(char)0, 1),
LevelData(BASE_SHMINFO,(char)0, 1),
// GEO
PinDataRatio(-1),
PinGUICycles(1)
{
}

EVD_PinInfo::
EVD_PinInfo (const EVD_PinInfo &other) :
Parent(other.Parent),
Pgid(other.Pgid),
Pinid(other.Pinid),
DirtyFlag(other.DirtyFlag),
NumCycles(other.NumCycles),
AliasChar(other.AliasChar),
ColorData(other.ColorData),
BkColorData(other.BkColorData),
EditFlags(other.EditFlags),
LevelData(other.LevelData),
//GEO
PinDataRatio(other.PinDataRatio),
PinGUICycles(other.PinGUICycles)
{
}

EVD_PinInfo::
~EVD_PinInfo ()
{
}

EVD_PinInfo::
EVD_PinInfo ( EVD_SegInfo* seginfo, EV_Pgid pgid, int pinid, int numcycles) :
Parent(seginfo),
Pgid(pgid),
Pinid(pinid),
DirtyFlag(0),
NumCycles(numcycles),
AliasChar(BASE_SHMINFO,(char)0, 1),
ColorData(BASE_SHMINFO,0, 1),
BkColorData(BASE_SHMINFO, EVD_PatSourceDefault, 1),
EditFlags(BASE_SHMINFO,(char)0, 1),
LevelData(BASE_SHMINFO,(char)0, 1)
{
    // GEO
    PinDataRatio = -1;
    PinGUICycles = 1;
}

EVD_PinInfo &EVD_PinInfo::
operator = (const EVD_PinInfo &other)
{
    Zap();
    Parent = other.Parent;
    Pgid = other.Pgid;
    Pinid = other.Pinid;
    DirtyFlag = other.DirtyFlag;
    NumCycles = other.NumCycles;
    AliasChar = other.AliasChar;
    ColorData = other.ColorData;
    BkColorData = other.BkColorData;
    EditFlags = other.EditFlags;
    LevelData = other.LevelData;
    // GEO
    PinDataRatio = other.PinDataRatio;
    PinGUICycles = other.PinGUICycles;
    return *this;
}

void EVD_PinInfo::
Zap ()
{
    Parent = NULL;
    Pgid = -1;
    Pinid = -1;
    DirtyFlag = 0;
    NumCycles = 0;
    AliasChar.Zap();
    ColorData.Zap();
    BkColorData.Zap();
    EditFlags.Zap();
    LevelData.Zap();
    // GEO
    PinDataRatio = -1;
    PinGUICycles = 1;
}

/////////////////////////////////
// GEO

void EVD_PinInfo::
SetPinDataRatio (int ratio)
{
    if (Parent == NULL || Pinid < 0)
	    return;

    PinDataRatio =  ratio;
}

//
// retrieve an array of pin alias characters for each cycle in the requested range.
// a non-defined pin in a pattern is loaded with a '*' character.
//
const char* EVD_PinInfo::
GetPinData ()
{
    // check if data is loaded in storage
    if ((AliasChar.LargestDefined() < 0) || 
	(DirtyFlag & EVD_Pin_AliasDirty)) {
	// both arrays are filled in one call
	AliasChar.Zap();
	ColorData.Zap();
	BkColorData.Zap();
	EditFlags.Zap();
	LevelData.Zap();
	AliasChar.PreSize(NumCycles);
	ColorData.PreSize(NumCycles);
	BkColorData.PreSize(NumCycles);
	EditFlags.PreSize(NumCycles);
	LevelData.PreSize(NumCycles);
	// load from vectormap into storage
	char* alias_data = (char*) AliasChar.GetArray();
	int* color_data = ColorData.GetArray();
	int* bkcolor_data = BkColorData.GetArray();
	int8* edit_flags = EditFlags.GetArray();
	int8* level_data = LevelData.GetArray();
	if (Parent->GetSegVMap()->LoadPinData(Pgid, alias_data, color_data, bkcolor_data,
					      edit_flags, level_data) != 0) {
	    AliasChar.Zap();
	    ColorData.Zap();
	    BkColorData.Zap();
	    EditFlags.Zap();
	    LevelData.Zap();
	    return (const char*)NULL;
	}
	ResetDirtyFlag(EVD_Pin_AliasDirty);
    }

   if (Parent->GetWStart() < 0)
	return (const char*)NULL;

    const char* alias_array = (const char*) AliasChar.GetArray();
    return &alias_array[Parent->GetWStart()];
}


//
// retrieve an array of pin color data for each cycle in the requested range
//
int* EVD_PinInfo::
GetPinBkColorData ()
{
    // check if data is loaded in storage
    if ((AliasChar.LargestDefined() < 0) ||
	(DirtyFlag & EVD_Pin_AliasDirty)) {
	if (GetPinData() == NULL)
	    return (int*) NULL;
    }

    if (Parent->GetWStart() < 0)
	return (int*)NULL;

    int* bkcolor_array = BkColorData.GetArray();
    return &bkcolor_array[Parent->GetWStart()];
}

//
// retrieve an array of level data (0/1) for each cycle on this pin.
//
int8* EVD_PinInfo::
GetLevelData ()
{
    // check if data is loaded in storage
    if ((AliasChar.LargestDefined() < 0) ||
	(DirtyFlag & EVD_Pin_AliasDirty)) {
	if (GetPinData() == NULL)
	    return (int8*) NULL;
    }

    if (Parent->GetWStart() < 0)
	return (int8*)NULL;
	
    int8* level_data = LevelData.GetArray();
    return &level_data[Parent->GetWStart()];
}


//
// Class EVD_TrigInfo
//

EVD_TrigInfo::
EVD_TrigInfo () :
Parent(NULL),
TrigName(NULL),
DirtyFlag(EVD_Trig_TrigDirty),
NumCycles(0),
TrigData(BASE_SHMINFO,(char)0, 1)
{
}

EVD_TrigInfo::
EVD_TrigInfo (const EVD_TrigInfo &other) :
Parent(other.Parent),
DirtyFlag(other.DirtyFlag),
NumCycles(other.NumCycles),
TrigData(other.TrigData)
{
    int name_len = strlen(other.TrigName);
    TrigName = new char[name_len+1];
    strcpy(TrigName, other.TrigName);
}

EVD_TrigInfo::
~EVD_TrigInfo ()
{
  if (TrigName)
      delete[] TrigName;
}

EVD_TrigInfo::
EVD_TrigInfo ( EVD_SegInfo* seginfo, const char* trigger_name, int numcycles) :
Parent(seginfo),
DirtyFlag(EVD_Trig_TrigDirty),
NumCycles(numcycles),
TrigData(BASE_SHMINFO,(char)0, 1)
{
    int name_len = strlen(trigger_name);
    TrigName = new char[name_len+1];
    strcpy(TrigName, trigger_name);
}

EVD_TrigInfo &EVD_TrigInfo::
operator = (const EVD_TrigInfo &other)
{
    if (this==&other) return *this;
    Zap();
    Parent = other.Parent;

    int name_len = strlen(other.TrigName);
    TrigName = new char[name_len+1];
    strcpy(TrigName, other.TrigName);

    DirtyFlag = other.DirtyFlag;
    NumCycles = other.NumCycles;
    TrigData  = other.TrigData;
    return *this;
}

void EVD_TrigInfo::
Zap ()
{
    Parent = NULL;
    if (TrigName)
        delete[] TrigName;
    TrigName = NULL;
    DirtyFlag = EVD_Trig_TrigDirty;
    NumCycles = 0;
    TrigData.Zap();
}

//
// retrieve an array of pin alias characters for each cycle in the requested range.
// a non-defined pin in a pattern is loaded with a '*' character.
//
int8* EVD_TrigInfo::
GetTrigData ()
{
    // check if data is loaded in storage
    if ((TrigData.LargestDefined() < 0) || (DirtyFlag & EVD_Trig_TrigDirty)) {
	// both arrays are filled in one call
	TrigData.Zap();
	TrigData.PreSize(NumCycles);
	// load from vectormap into storage
	int8* trig_data = (int8*) TrigData.GetArray();
	if (Parent->GetSegVMap()->LoadTrigInstrData(Parent, TrigName, trig_data) != 0) {
	    TrigData.Zap();
	    return (int8*)NULL;
	}
	ResetDirtyFlag(EVD_Trig_TrigDirty);
    }

   if (Parent->GetWStart() < 0)
	return (int8*)NULL;

    int8* trig_array = (int8*) TrigData.GetArray();
    return &trig_array[Parent->GetWStart()];
}


//
// Class EVD_PinReferenceInfo
//

EVD_PinReferenceInfo::
EVD_PinReferenceInfo () :
Parent(NULL),
PinRefName(""),
DirtyFlag(EVD_PinReference_InstrDirty),
NumCycles(0),
PinInstrData(BASE_SHMINFO,(char)0, 1)
{
}

EVD_PinReferenceInfo::
EVD_PinReferenceInfo (const EVD_PinReferenceInfo &other) :
Parent(other.Parent),
DirtyFlag(other.DirtyFlag),
NumCycles(other.NumCycles),
PinInstrData(other.PinInstrData)
{
    PinRefName = other.PinRefName;
}

EVD_PinReferenceInfo::
~EVD_PinReferenceInfo ()
{
}

EVD_PinReferenceInfo::
EVD_PinReferenceInfo ( EVD_SegInfo* seginfo, const char* pinref_name, int numcycles) :
Parent(seginfo),
DirtyFlag(EVD_PinReference_InstrDirty),
NumCycles(numcycles),
PinInstrData(BASE_SHMINFO,(char)0, 1)
{
    PinRefName = pinref_name;
}

EVD_PinReferenceInfo &EVD_PinReferenceInfo::
operator = (const EVD_PinReferenceInfo &other)
{
    if (this==&other) return *this;
    Zap();
    Parent = other.Parent;

    if (!other.PinRefName.empty())
	   PinRefName = other.PinRefName;

    DirtyFlag = other.DirtyFlag;
    NumCycles = other.NumCycles;
    PinInstrData  = other.PinInstrData;
    return *this;
}

void EVD_PinReferenceInfo::
Zap ()
{
    Parent = NULL;
    DirtyFlag = EVD_PinReference_InstrDirty;
    NumCycles = 0;
    PinInstrData.Zap();
}

//
// retrieve an array of integer codes respresenting the PinReference instruction for each cycle
// in the requested range. pinref_index is the index of particular PinRreference based on
// GetNumPinRefs(). The codes are 0=No Instr, 1=Step, 2=Next, 3=Hold, 4=Incr, 5=Begin, 6=End, 7=Align
//
int8* EVD_PinReferenceInfo::
GetPinRefInstrData ()
{
    // check if data is loaded in storage
    if ((PinInstrData.LargestDefined() < 0) || (DirtyFlag & EVD_PinReference_InstrDirty)) {
	// both arrays are filled in one call
	PinInstrData.Zap();
	PinInstrData.PreSize(NumCycles);
	// load from vectormap into storage
	int8* pinrefinstr_data = (int8*) PinInstrData.GetArray();
	if (Parent->GetSegVMap()->LoadPinReferenceInstrData(Parent, PinRefName.c_str(), pinrefinstr_data) != 0) {
	    PinInstrData.Zap();
	    return (int8*)NULL;
	}
	ResetDirtyFlag(EVD_PinReference_InstrDirty);
    }

   if (Parent->GetWStart() < 0)
	return (int8*)NULL;

    int8* pinrefinstr_array = (int8*) PinInstrData.GetArray();
    return &pinrefinstr_array[Parent->GetWStart()];
}


//
// Class EVD_SegInfo
//

EVD_SegInfo::
EVD_SegInfo () :
Parent(NULL),
//SegName(BASE_SHMINFO,(char)0, 1),
SegVMap(NULL),
DirtyFlag(0),
NumCycles(0),
NumTriggers(-1),
NumPinRefs(-1),
Headers(),
Labels(),
MicroInst(),
WFRefs(),
Comments(),
PinData(),
PgidArray(BASE_SHMINFO,-1, 1),
PinInfoArray(BASE_SHMINFO,0, 1),
TrigInfoArray(BASE_SHMINFO,0, 1),
PinReferenceInfoArray(BASE_SHMINFO,0, 1),
Waveforms (this),
W_StartIndex(-1),
W_EndIndex(-1),
W_PatNameArray(BASE_SHMINFO,0, 1),
W_VectorOffsetArray(BASE_SHMINFO,-1, 1),
W_CycleCountArray(BASE_SHMINFO,0, 1),
W_CycleTimeArray(BASE_SHMINFO,-1, 1),
W_PeriodArray(BASE_SHMINFO,-1, 1),
W_ScanIndexArray(BASE_SHMINFO,-1, 1),
W_EvoLineArray(BASE_SHMINFO,0, 1),
W_EditFlagArray(BASE_SHMINFO,(char)0, 1),
W_LabelStrArray(BASE_SHMINFO,0, 1),
W_MicroStrArray(BASE_SHMINFO,0, 1),
W_CommentStrArray(BASE_SHMINFO,0, 1),
W_WFRefStrArray(BASE_SHMINFO,0, 1),
W_BusCharArray(BASE_SHMINFO,0, 1),
W_LoadedFlag(0)
{
}

EVD_SegInfo::
EVD_SegInfo (EVD_PatDebugDataSet *parent) :
Parent(parent),
//SegName(BASE_SHMINFO,(char)0, 1),
SegVMap(NULL),
DirtyFlag(0),
NumCycles(0),
NumTriggers(-1),
NumPinRefs(-1),
Headers(),
Labels(),
MicroInst(),
WFRefs(),
Comments(),
PinData(),
PgidArray(BASE_SHMINFO,-1, 1),
PinInfoArray(BASE_SHMINFO,0, 1),
TrigInfoArray(BASE_SHMINFO,0, 1),
PinReferenceInfoArray(BASE_SHMINFO,0, 1),
Waveforms (this),
W_StartIndex(-1),
W_EndIndex(-1),
W_PatNameArray(BASE_SHMINFO,0, 1),
W_VectorOffsetArray(BASE_SHMINFO,-1, 1),
W_CycleCountArray(BASE_SHMINFO,0, 1),
W_CycleTimeArray(BASE_SHMINFO,-1, 1),
W_PeriodArray(BASE_SHMINFO,-1, 1),
W_ScanIndexArray(BASE_SHMINFO,-1, 1),
W_EvoLineArray(BASE_SHMINFO,0, 1),
W_EditFlagArray(BASE_SHMINFO,(char)0, 1),
W_LabelStrArray(BASE_SHMINFO,0, 1),
W_MicroStrArray(BASE_SHMINFO,0, 1),
W_CommentStrArray(BASE_SHMINFO,0, 1),
W_WFRefStrArray(BASE_SHMINFO,0, 1),
W_BusCharArray(BASE_SHMINFO,0, 1),
W_LoadedFlag(0)
{
}

EVD_SegInfo::
EVD_SegInfo (const EVD_SegInfo &other) :
Parent(other.Parent),
//SegName(other.SegName),
SegVMap(other.SegVMap),
DirtyFlag(other.DirtyFlag),
NumCycles(other.NumCycles),
NumTriggers(other.NumTriggers),
NumPinRefs(other.NumPinRefs),
Headers(other.Headers),
Labels(other.Labels),
MicroInst(other.MicroInst),
WFRefs(other.WFRefs),
Comments(other.Comments),
PinData(other.PinData),
PgidArray(other.PgidArray),
PinInfoArray(other.PinInfoArray),
TrigInfoArray(other.TrigInfoArray),
PinReferenceInfoArray(other.PinReferenceInfoArray),
Waveforms (other.Waveforms),
W_StartIndex(other.W_StartIndex),
W_EndIndex(other.W_EndIndex),
W_PatNameArray(other.W_PatNameArray),
W_VectorOffsetArray(other.W_VectorOffsetArray),
W_CycleCountArray(other.W_CycleCountArray),
W_CycleTimeArray(other.W_CycleTimeArray),
W_PeriodArray(other.W_PeriodArray),
W_ScanIndexArray(other.W_ScanIndexArray),
W_EvoLineArray(other.W_EvoLineArray),
W_EditFlagArray(other.W_EditFlagArray),
W_LabelStrArray(other.W_LabelStrArray),
W_MicroStrArray(other.W_MicroStrArray),
W_CommentStrArray(other.W_CommentStrArray),
W_WFRefStrArray(other.W_WFRefStrArray),
W_BusCharArray(other.W_BusCharArray),
W_LoadedFlag(other.W_LoadedFlag)
{
    Waveforms.SetParent (this);
}

EVD_SegInfo::
~EVD_SegInfo ()
{
    int num_pins = PinInfoArray.LargestDefined() + 1;
    EVD_PinInfo** pin_info = (EVD_PinInfo**)PinInfoArray.GetArray();
    int ii;
    for(ii = 0; ii < num_pins; ii++) {
	if (pin_info[ii])
	    delete pin_info[ii];
    }
    int num_triggers = TrigInfoArray.LargestDefined() + 1;
    EVD_TrigInfo** trig_info = (EVD_TrigInfo**)TrigInfoArray.GetArray();
    for(ii = 0; ii < num_triggers; ii++) {
	if (trig_info[ii])
	    delete trig_info[ii];
    }
    int num_pinrefs = PinReferenceInfoArray.LargestDefined() + 1;
    EVD_PinReferenceInfo** pinref_info = (EVD_PinReferenceInfo**)PinReferenceInfoArray.GetArray();
    for(ii = 0; ii < num_pinrefs; ii++) {
	if (pinref_info[ii])
	    delete pinref_info[ii];
    }
}

EVD_SegInfo &EVD_SegInfo::
operator = (const EVD_SegInfo &other)
{
    if (this==&other) return *this;
    Zap();
    Parent = other.Parent;
//    SegName = other.SegName;
    SegVMap = other.SegVMap;
    DirtyFlag = other.DirtyFlag;
    NumCycles = other.NumCycles;
    NumTriggers = other.NumTriggers;
    NumPinRefs = other.NumPinRefs;
    Headers = other.Headers;
    Labels = other.Labels;
    MicroInst = other.MicroInst;
    WFRefs = other.WFRefs;
    Comments = other.Comments;
    PinData = other.PinData;
    PgidArray = other.PgidArray;
    PinInfoArray = other.PinInfoArray;
    TrigInfoArray = other.TrigInfoArray;
    PinReferenceInfoArray = other.PinReferenceInfoArray;
    Waveforms = other.Waveforms;
    Waveforms.SetParent (this);
    W_StartIndex = other.W_StartIndex;
    W_EndIndex = other.W_EndIndex;
    W_PatNameArray = other.W_PatNameArray;
    W_VectorOffsetArray = other.W_VectorOffsetArray;
    W_CycleCountArray = other.W_CycleCountArray;
    W_CycleTimeArray = other.W_CycleTimeArray;
    W_PeriodArray = other.W_PeriodArray;
    W_ScanIndexArray = other.W_ScanIndexArray;
    W_EvoLineArray = other.W_EvoLineArray;
    W_EditFlagArray = other.W_EditFlagArray;
    W_LabelStrArray = other.W_LabelStrArray;
    W_MicroStrArray = other.W_MicroStrArray;
    W_CommentStrArray = other.W_CommentStrArray;
    W_WFRefStrArray = other.W_WFRefStrArray;
    W_BusCharArray = other.W_BusCharArray;
    W_LoadedFlag = other.W_LoadedFlag;
    return *this;
}

void EVD_SegInfo::
Zap ()
{
    // Do not zap Parent, SegName, and SegVMap
    NumCycles = 0;
    NumTriggers = -1;
    NumPinRefs = -1;
    DirtyFlag = 0;
    Headers.Zap();
    Labels.Zap();
    MicroInst.Zap();
    WFRefs.Zap();
    Comments.Zap();
    PinData.Zap();
    int ii;
    int num_pins = PinInfoArray.LargestDefined() + 1;
    EVD_PinInfo** pin_info = (EVD_PinInfo**)PinInfoArray.GetArray();
    for(ii = 0; ii < num_pins; ii++) {
	if (pin_info[ii])
	    delete pin_info[ii];
    }
    int num_triggers = TrigInfoArray.LargestDefined() + 1;
    EVD_TrigInfo** trig_info = (EVD_TrigInfo**)TrigInfoArray.GetArray();
    for(ii = 0; ii < num_triggers; ii++) {
	if (trig_info[ii])
	    delete trig_info[ii];
    }
    int num_pinrefs = PinReferenceInfoArray.LargestDefined() + 1;
    EVD_PinReferenceInfo** pinref_info = (EVD_PinReferenceInfo**)PinReferenceInfoArray.GetArray();
    for(ii = 0; ii < num_pinrefs; ii++) {
	if (pinref_info[ii])
	    delete pinref_info[ii];
    }
    PgidArray.Zap();
    PinInfoArray.Zap();
    TrigInfoArray.Zap();
    PinReferenceInfoArray.Zap();
    Waveforms.Zap();
    ClearView();
}

void EVD_SegInfo::
ClearView ()
{
    W_StartIndex = -1;
    W_EndIndex = -1;
    W_PatNameArray.Zap();
    W_VectorOffsetArray.Zap();
    W_CycleCountArray.Zap();
    W_CycleTimeArray.Zap();
    W_PeriodArray.Zap();
    W_ScanIndexArray.Zap();
    W_EvoLineArray.Zap();
    W_EditFlagArray.Zap();
    W_LabelStrArray.Zap();
    W_MicroStrArray.Zap();
    W_CommentStrArray.Zap();
    W_WFRefStrArray.Zap();
    W_BusCharArray.Zap();
    W_LoadedFlag = EVD_WSeg_NoneLoaded;
}

//
// set the view window indexes for the cycles to be displayed.
// non-zero return for error condition.
//
int EVD_SegInfo::
SetViewWindow (int start, int end)
{
    ClearView();
    // check that index is valid
    if (start > end || start < 0 || end > NumCycles)
	return EVPD_ErrStartOutOfTimeRange;
    W_StartIndex = start;
    W_EndIndex = end;
    W_LoadedFlag = EVD_WSeg_NoneLoaded;
    return 0;
}

//
// set the segment name as well as load the SegVMap pointer for data loading.
// non-zero return for error condition.
//
int EVD_SegInfo::
SetSegName (const char *segname, EVD_SegVMap* segvmap)
{
    if (segname != NULL && segname[0] != 0) {
        int len = strlen(segname);
        SegName.PreSize(len);
        char* segname_array = (char*)SegName.GetArray();
        strcpy(segname_array, segname);
    }
    SegVMap = segvmap;
    return 0;
}

//
// set the number of cycles loaded and presize the Headers array.
//
void EVD_SegInfo::
SetNumCycles (int num_cycles)
{
    NumCycles = num_cycles;
    // presize the headers since it will always be filled in
    Headers.PreSize(num_cycles);
}

//
// retrieve the cycle number for a given cycle time.
//
int EVD_SegInfo::
GetCycleNumber(int64 cycle_time)
{
    if (NumCycles <= 0)
	return 0;
    EVD_HeaderStruct* cycle_map = Headers.GetArray(); 
    int cycle_num;
    // retrieve the cycle number using the locally cached data if in range.
    if (cycle_time >= cycle_map[0].Time && cycle_time < (cycle_map[NumCycles-1].Time + cycle_map[NumCycles-1].Period)) {
	int cycle_index = FindCycleTime(cycle_time);
	cycle_num = cycle_map[cycle_index].Cycle;
    }
    else {
	// cycle time not in cached range
	cycle_num = SegVMap->GetCycleNumber(cycle_time);
    }
    return cycle_num;
}

int EVD_SegInfo::
FindCycleTime(int64 cycle_time)
{
    EVD_HeaderStruct* cycle_map = Headers.GetArray(); 
    // search for value
    int min_index = 0;
    int max_index = NumCycles;
    if (cycle_time >= (cycle_map[max_index-1].Time + cycle_map[max_index-1].Period))
	return (max_index - 1);
    while (1) {
	if (cycle_time < (cycle_map[min_index].Time + cycle_map[min_index].Period))
	    break;
	int check = (max_index + min_index)/2;
	if (cycle_time >= cycle_map[check].Time)
	    min_index = check;
	else
	    max_index = check;
    };
    return min_index;
}

//
// retrieve the cycle time for a given cycle number.
//
int64 EVD_SegInfo::
GetCycleTime(int cycle_num)
{
    EVD_HeaderStruct* cycle_map = Headers.GetArray(); 
    int64 cycle_time;

    if (cycle_num <= 0 || NumCycles <= 0)
	return -1;
    // retrieve the cycle time using the locally cached data if in range.
    if (cycle_num >= cycle_map[0].Cycle && cycle_num <= cycle_map[NumCycles-1].Cycle) {
	int cycle_index = cycle_num - cycle_map[0].Cycle;
	cycle_time = cycle_map[cycle_index].Time;
    }
    else {
	// cycle number not in cached range
	cycle_time = SegVMap->GetCycleTime(cycle_num);
    }
    return cycle_time;
}


int* EVD_SegInfo::
GetVectorOffsetArray ()
{
    if (W_LoadedFlag & EVD_WSeg_VectorOffsetLoaded)
	return W_VectorOffsetArray.GetArray();
    
    if (W_StartIndex < 0)
	return (int*)NULL;

    EVD_HeaderStruct* cycle_map = Headers.GetArray(); 

    // load requested data into display arrays
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_VectorOffsetArray.Zap();
    W_VectorOffsetArray.PreSize(num_win);
    int* offset_array = W_VectorOffsetArray.GetArray();

    for (int iw = 0; iw < num_win; iw++) {
	int idx = W_StartIndex + iw;
	offset_array[iw] = cycle_map[idx].PatOffsets;
    }
    W_LoadedFlag &= EVD_WSeg_VectorOffsetLoaded;

    return offset_array;
}

int64* EVD_SegInfo::
GetVectorPeriodArray ()
{
    if (W_LoadedFlag & EVD_WSeg_PeriodLoaded)
	return (int64*)W_PeriodArray.GetArray();

    if (W_StartIndex < 0)
	return (int64*)NULL;
	
    EVD_HeaderStruct* cycle_map = Headers.GetArray(); 

    // load requested data into display arrays
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_PeriodArray.Zap();
    W_PeriodArray.PreSize(num_win);
    int64* period_array = (int64*) W_PeriodArray.GetArray();

    for (int iw = 0; iw < num_win; iw++) {
	period_array[iw] = cycle_map[W_StartIndex + iw].Period;
    }
    W_LoadedFlag &= EVD_WSeg_PeriodLoaded;

    return period_array;
}

int* EVD_SegInfo::
GetCycleCountArray ()
{
    if (W_LoadedFlag & EVD_WSeg_CycleCountLoaded)
	return W_CycleCountArray.GetArray();

    if (W_StartIndex < 0)
	return (int*)NULL;
	
    EVD_HeaderStruct* cycle_map = Headers.GetArray(); 

    // load requested data into display arrays
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_CycleCountArray.Zap();
    W_CycleCountArray.PreSize(num_win);
    int* count_array = W_CycleCountArray.GetArray();

    for (int iw = 0; iw < num_win; iw++) {
	count_array[iw] = cycle_map[W_StartIndex + iw].Cycle;
    }
    W_LoadedFlag &= EVD_WSeg_CycleCountLoaded;

    return count_array;
}

const unsigned int* EVD_SegInfo::
GetPerCycleFlagsArray ()
{
    if (SegVMap)
        return (SegVMap->GetVectorMap().GetPerCycleFlagsArray()); 
    return NULL;
}


int64* EVD_SegInfo::
GetCycleTimeArray ()
{
    if (W_LoadedFlag & EVD_WSeg_CycleTimeLoaded)
	return (int64*)W_CycleTimeArray.GetArray();

    if (W_StartIndex < 0)
	return (int64*)NULL;
	
    EVD_HeaderStruct* cycle_map = Headers.GetArray(); 

    // load requested data into display arrays
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_CycleTimeArray.Zap();
    W_CycleTimeArray.PreSize(num_win);
    int64* time_array = (int64*) W_CycleTimeArray.GetArray();

    for (int iw = 0; iw < num_win; iw++) {
	time_array[iw] = cycle_map[W_StartIndex + iw].Time;
    }
    W_LoadedFlag &= EVD_WSeg_CycleTimeLoaded;

    return time_array;
}

int* EVD_SegInfo::
GetScanIndexArray ()
{
    if (W_LoadedFlag & EVD_WSeg_ScanIndexLoaded)
	return W_ScanIndexArray.GetArray();

    if (W_StartIndex < 0)
	return (int*)NULL;
	
    EVD_HeaderStruct* cycle_map = Headers.GetArray(); 

    // load requested data into display arrays
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_ScanIndexArray.Zap();
    W_ScanIndexArray.PreSize(num_win);
    int* index_array = W_ScanIndexArray.GetArray();

    for (int iw = 0; iw < num_win; iw++) {
	index_array[iw] = cycle_map[W_StartIndex + iw].ScanBit;
    }
    W_LoadedFlag &= EVD_WSeg_ScanIndexLoaded;

    return index_array;
}

int* EVD_SegInfo::
GetEvoLineArray ()
{
    if (W_LoadedFlag & EVD_WSeg_EvoLineLoaded)
	return W_EvoLineArray.GetArray();

    if (W_StartIndex < 0)
	return (int*)NULL;
	
    EVD_HeaderStruct* cycle_map = Headers.GetArray(); 

    // load requested data into display arrays
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_EvoLineArray.Zap();
    W_EvoLineArray.PreSize(num_win);
    int* evo_array = W_EvoLineArray.GetArray();

    for (int iw = 0; iw < num_win; iw++) {
	int idx = W_StartIndex + iw;
	evo_array[iw] = cycle_map[idx].EvoLine;
    }
    W_LoadedFlag &= EVD_WSeg_EvoLineLoaded;

    return evo_array;
}

int8* EVD_SegInfo::
GetEditFlagArray ()
{
    if (W_LoadedFlag & EVD_WSeg_EditFlagLoaded)
	return W_EditFlagArray.GetArray();

    if (W_StartIndex < 0)
	return (int8*)NULL;
	
    EVD_HeaderStruct* cycle_map = Headers.GetArray(); 

    // load requested data into display arrays
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_EditFlagArray.Zap();
    W_EditFlagArray.PreSize(num_win);
    int8* flag_array = W_EditFlagArray.GetArray();

    for (int iw = 0; iw < num_win; iw++) {
	flag_array[iw] = cycle_map[W_StartIndex + iw].EditFlag;
    }
    W_LoadedFlag &= EVD_WSeg_EditFlagLoaded;

    return flag_array;
}

const char** EVD_SegInfo::
GetPatternNameArray ()
{
    if (W_LoadedFlag & EVD_WSeg_PatNameLoaded)
	return (const char**)W_PatNameArray.GetArray();

    if (W_StartIndex < 0)
	return (const char**)NULL;
	
    EVD_HeaderStruct* cycle_map = Headers.GetArray(); 

    // load requested data into display arrays
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_PatNameArray.Zap();
    W_PatNameArray.PreSize(num_win);
    const char** name_array = (const char**) W_PatNameArray.GetArray();

    for (int iw = 0; iw < num_win; iw++) {
	if (name_array[iw])
	    continue;
	int idx = W_StartIndex + iw;
	int cur_id = cycle_map[idx].PatNameIds;
	const char* pat_name = Headers.GetPatName(cur_id);
	for (int ii = iw; ii <= num_win; ii++) {
	    int idx1 = W_StartIndex + ii;
	    if (cycle_map[idx1].PatNameIds == cur_id) 
		name_array[ii] = pat_name;
	}
    }
    W_LoadedFlag &= EVD_WSeg_PatNameLoaded;

    return name_array;
}

const char** EVD_SegInfo::
GetWFRefData ()
{
    // check if data is loaded in storage
    if (!WFRefs.IsLoaded() || (DirtyFlag & EVD_Seg_WFRefDirty)) {
	WFRefs.Zap();
	WFRefs.PreSize(NumCycles);
	W_LoadedFlag &= ~EVD_WSeg_WFRefStrLoaded;
	// load from vectormap into storage
	int status = SegVMap->LoadWFRefData(this, WFRefs.GetArray());
	if (status) {
	    WFRefs.Zap();
	    return (const char**)NULL;
	}
	WFRefs.SetLoaded();
	W_WFRefStrArray.Zap();
	ResetDirtyFlag(EVD_Seg_WFRefDirty);
    }

    if (W_LoadedFlag & EVD_WSeg_WFRefStrLoaded)
	return (const char**)W_WFRefStrArray.GetArray();

    if (W_StartIndex < 0)
	return (const char**)NULL;
    
    int* wfref_idx = WFRefs.GetArray();

    // load requested data into display arrays
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_WFRefStrArray.PreSize(num_win);
    const char** wfref_array = (const char**) W_WFRefStrArray.GetArray();
    const char* wfdata;
    for (int iw = 0; iw < num_win; iw++) {
	if (wfref_array[iw])
	    continue;  // already filled in
	int cur_idx = wfref_idx[W_StartIndex + iw];
	if (cur_idx < 0)
	    continue;  // no string - leave null in place
	wfdata = WFRefs.GetString(cur_idx);
	for (int ii = iw; ii < num_win; ii++) {
	    if (wfref_idx[W_StartIndex + ii] == cur_idx)
		wfref_array[ii] = wfdata;
	}
    }
    W_LoadedFlag &= EVD_WSeg_WFRefStrLoaded;

    return wfref_array;
}

const char** EVD_SegInfo::
GetCommentData ()
{
    // check if data is loaded in storage
    if (!Comments.IsLoaded() || (DirtyFlag & EVD_Seg_CommentDirty)) {
	Comments.Zap();
	Comments.PreSize(NumCycles);
	W_LoadedFlag &= ~EVD_WSeg_CommentStrLoaded;
	// load from vectormap into storage
	int status = SegVMap->LoadCommentData(this, Comments.GetArray());
	if (status) {
	    Comments.Zap();
	    return (const char**)NULL;
	}
	Comments.SetLoaded();
	ResetDirtyFlag(EVD_Seg_CommentDirty);
    }

    if (W_LoadedFlag & EVD_WSeg_CommentStrLoaded)
	return (const char**)W_CommentStrArray.GetArray();

    if (W_StartIndex < 0)
	return (const char**)NULL;
	
    int* comment_idx = Comments.GetArray();

    // load requested data into display arrays
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_CommentStrArray.PreSize(num_win);
    const char** comment_array = (const char**) W_CommentStrArray.GetArray();
    for (int iw = 0; iw <= num_win; iw++) {
	int cur_idx = comment_idx[W_StartIndex + iw];
	if (cur_idx < 0)
	    continue;  // no string - leave null in place
	comment_array[iw] = Comments.GetString(cur_idx);
    }
    W_LoadedFlag &= EVD_WSeg_CommentStrLoaded;
    return comment_array;
}

const char** EVD_SegInfo::
GetLabelData ()
{
    // check if data is loaded in storage
    if (!Labels.IsLoaded() || (DirtyFlag & EVD_Seg_LabelDirty)) {
	Labels.Zap();
	Labels.PreSize(NumCycles);
	W_LoadedFlag &= ~EVD_WSeg_LabelStrLoaded;
	// load from vectormap into storage
	int status = SegVMap->LoadLabelData(this, Labels.GetArray());
	if (status) {
	    Labels.Zap();
	    return (const char**)NULL;
	}
	Labels.SetLoaded();
	ResetDirtyFlag(EVD_Seg_LabelDirty);
    }

    if (W_LoadedFlag & EVD_WSeg_LabelStrLoaded)
	return (const char**)W_LabelStrArray.GetArray();

    if (W_StartIndex < 0)
	return (const char**)NULL;
	
    int* label_idx = Labels.GetArray();

    // load requested data into display arrays
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_LabelStrArray.PreSize(num_win);
    const char** label_array = (const char**) W_LabelStrArray.GetArray();
    for (int iw = 0; iw <= num_win; iw++) {
	int cur_idx = label_idx[W_StartIndex + iw];
	if (cur_idx < 0)
	    continue;  // no string - leave null in place
	label_array[iw] = Labels.GetString(cur_idx);
    }
    W_LoadedFlag &= EVD_WSeg_LabelStrLoaded;
    return label_array;
}

const char** EVD_SegInfo::
GetMicroInstrData ()
{
    // check if data is loaded in storage
    if (!MicroInst.IsLoaded() || (DirtyFlag & EVD_Seg_MicroDirty)) {
	MicroInst.Zap();
	MicroInst.PreSize(NumCycles);
	W_LoadedFlag &= ~EVD_WSeg_MicroStrLoaded;
	// load from vectormap into storage
	int status = SegVMap->LoadMicroInstrData(this, MicroInst.GetArray());
	if (status) {
	    MicroInst.Zap();
	    return (const char**)NULL;
	}
	MicroInst.SetLoaded();
	ResetDirtyFlag(EVD_Seg_MicroDirty);
    }

    if (W_LoadedFlag & EVD_WSeg_MicroStrLoaded)
	return (const char**)W_MicroStrArray.GetArray();

    if (W_StartIndex < 0)
	return (const char**)NULL;

    int* micro_idx = MicroInst.GetArray();

    // load requested data into display arrays
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_MicroStrArray.PreSize(num_win);
    const char** micro_array = (const char**) W_MicroStrArray.GetArray();
    for (int iw = 0; iw <= num_win; iw++) {
	int cur_idx = micro_idx[W_StartIndex + iw];
	if (cur_idx < 0)
	    continue;  // no string - leave null in place
	micro_array[iw] = MicroInst.GetString(cur_idx);
    }
    W_LoadedFlag &= EVD_WSeg_MicroStrLoaded;
    return micro_array;
}


char* EVD_SegInfo::
GetBusCharData(const EVD_SetupPinrec_t* pinrec, int size, int &block_size)
{
    static char hex_lookup[17] = {"0123456789ABCDEF"}; 

    // get the msb to calculate block size
    block_size = (pinrec[0].BusBit >> 2) + 1;
    int bus_num = pinrec[0].BusNum;
    int bus_word = pinrec[0].BusWord;

    if (W_StartIndex < 0)
	return (char*)NULL;
	
    int num_win = W_EndIndex - W_StartIndex + 1;
    W_BusCharArray.PreSize(num_win*block_size);
    char* buschar_array = (char*)W_BusCharArray.GetArray();

    VByteArray Working(BASE_SHMINFO,0);
    Working.PreSize(num_win);
    int8* working = Working.GetArray();

    int iw;
    for (int ii = 0; ii < size && bus_num == pinrec[ii].BusNum; ii++) {
	int shift = pinrec[ii].BusBit & 3;
	EV_Pgid pgid = (EV_Pgid) pinrec[ii].Pgid;
	EVD_PinInfo* pinInfo = GetPinInfoPtr(pgid);
	int8* levels = pinInfo->GetLevelData();
	for (iw = 0; iw < num_win; iw++) {
	    if (levels[iw] == 0) continue;
	    working[iw] |= levels[iw] << shift;
	}

	// if bus word changes, store data to display array
	if ((ii+1) == size || bus_word != pinrec[ii+1].BusWord || bus_num != pinrec[ii+1].BusNum) {
	    int elem = block_size - bus_word - 1;
	    for (iw = 0; iw < num_win; iw++) {
		if (working[iw] > 15) continue;
		buschar_array[elem] = hex_lookup[working[iw]];
	        elem += block_size;
	    }
	    bus_word = pinrec[ii+1].BusWord;
	    // clear data for next word
	    Working.Zap();
	}
    }
    return buschar_array;
}


int8* EVD_SegInfo::
GetTrigData(int trig_index)
{
    int8* trigger_array = (int8*)NULL;

    GetNumTriggers();  // make sure NumTriggers is loaded

    if (NumTriggers <= 0 || trig_index < 0 || trig_index >= NumTriggers)
        return trigger_array;

    // start with retrieving trigger_name because GetTriggerName will allocate the structures
    GetTriggerName(trig_index);

    if (DirtyFlag & EVD_Seg_TrigDirty) {
        // fill in all of the trigger data
        for (int index = 0; index < NumTriggers; index++) {
	    EVD_TrigInfo* trig_info = (EVD_TrigInfo*)TrigInfoArray[index];
	    trig_info->SetDirtyFlag(EVD_Trig_TrigDirty); // set dirty flag so that it will reload
	    int8* trig_array = trig_info->GetTrigData();
	    if (trig_array == NULL)
	        return trigger_array;
	}
	ResetDirtyFlag(EVD_Seg_TrigDirty);
    }
    trigger_array = ((EVD_TrigInfo*)TrigInfoArray[trig_index])->GetTrigData();
    return trigger_array;
}

int EVD_SegInfo::
GetNumTriggers()
{
    if (NumTriggers < 0) {
        NumTriggers = SegVMap->GetNumTriggers();
    }
    return NumTriggers;
}

const char* EVD_SegInfo::
GetTriggerName(int trig_index)
{
    if (trig_index >= GetNumTriggers() || trig_index < 0)
        return NULL;
    int num_triggers = TrigInfoArray.LargestDefined() +1;
    if (trig_index >= num_triggers) {
        TrigInfoArray.Zap();
	for (int ii = 0; ii < NumTriggers; ii++) {
	    const char* trigger_name = SegVMap->GetTriggerName(ii);
	    TrigInfoArray[ii] = (intptr_t)new EVD_TrigInfo(this, trigger_name, NumCycles); // 32_to_64_porting
	    SetDirtyFlag(EVD_Seg_TrigDirty);
	}
    }
    return ((EVD_TrigInfo*)TrigInfoArray[trig_index])->GetTrigName();
}


//
// retrieve an array of integer codes respresenting the PinReference instruction for each cycle
// in the requested range. pinref_index is the index of particular PinReference based on
// GetNumPinRefs(). The codes are 0=No Instr, 1=Step, 2=Next, 3=Hold, 4=Incr, 5=Begin, 6=End, 7=Align 
//
int8* EVD_SegInfo::
GetPinRefInstrData(int pinref_index)
{
    int8* pinrefinstr_array = (int8*)NULL;

    GetNumPinRefs();  // make sure NumPinRefs is loaded

    if (NumPinRefs <= 0 || pinref_index < 0 || pinref_index >= NumPinRefs)
        return pinrefinstr_array;

    // start with retrieving trigger_name because GetTriggerName will allocate the structures
    GetPinRefName(pinref_index);

    if (DirtyFlag & EVD_Seg_PinRefDirty) {
        // fill in all of the PinReference instr data
        for (int index = 0; index < NumPinRefs; index++) {
	    EVD_PinReferenceInfo* pinref_info = (EVD_PinReferenceInfo*)PinReferenceInfoArray[index];
	    pinref_info->SetDirtyFlag(EVD_PinReference_InstrDirty); // set dirty flag so that it will reload
	    pinrefinstr_array = pinref_info->GetPinRefInstrData();
	    if (pinrefinstr_array == NULL)
	        return pinrefinstr_array;
	}
	ResetDirtyFlag(EVD_Seg_PinRefDirty);
    }
    pinrefinstr_array = ((EVD_PinReferenceInfo*)PinReferenceInfoArray[pinref_index])->GetPinRefInstrData();
    return pinrefinstr_array;
}

//
// The total number of PinReferences in all patterns part of this execution.
// Returns 0 if there are no PinReferences
//
int EVD_SegInfo::
GetNumPinRefs()
{
    if (NumPinRefs < 0) {
        NumPinRefs = SegVMap->GetNumPinRefs();
    }
    return NumPinRefs;
}

//
// Returns the name of the PinReference at the sepecified index based on GetNumPinRefs()
// references. Returns NULL for and invalid index.
//
const char* EVD_SegInfo::
GetPinRefName(int pinref_index)
{
    if (pinref_index >= GetNumPinRefs() || pinref_index < 0)
        return NULL;
    int num_pinrefs = PinReferenceInfoArray.LargestDefined() +1;
    if (pinref_index >= num_pinrefs) {
        PinReferenceInfoArray.Zap();
	for (int ii = 0; ii < NumPinRefs; ii++) {
	    const char* pinref_name = SegVMap->GetPinRefName(ii);
	    PinReferenceInfoArray[ii] = (intptr_t)new EVD_PinReferenceInfo(this, pinref_name, NumCycles); // 32_to_64_porting
	    SetDirtyFlag(EVD_Seg_PinRefDirty);
	}
    }
    return ((EVD_PinReferenceInfo*)PinReferenceInfoArray[pinref_index])->GetPinRefName();
}


EVD_PinInfo* EVD_SegInfo::
GetPinInfoPtr (EV_Pgid pgid)
{
    
    int pin_id = FindPgid(pgid);
    if (pin_id < 0) 
    {
    	if (pgid.IsGroup() != 0) {
    	    return (EVD_PinInfo*)NULL;
    	}
    	
    	// GEO
    	int pinDataSize = -2;
    	
    	// find the next available index
    	pin_id = PinInfoArray.LargestDefined() + 1;
    	// add pgid to PinData array
    	if (pin_id == 0) {
    	    int pinNums          = SegVMap->GetNumPins();
    	    PinData.PreSize(pinNums-1);
    	    int newlag = PinData.GetDataSize();
    	}
    	
    	EVD_PinDataStruct &pin_data = PinData[pin_id];
    	const char* pgIdName = pgid.GetName();
    	int16 pname_id = PinData.AllocPinName(pgIdName);
    	pin_data.PinName = pname_id;
    	pin_data.TesterChannel = EV_CURTP->GetPinLog(pgid); // use this for tester channel for HS
    	// allocate EVD_PinInfo Array
    	PgidArray[pin_id] = pgid;
    	//PinInfoArray[pin_id] = (int)new EVD_PinInfo(this, pgid, pin_id, NumCycles);
    	EVD_PinInfo*  pinInfo = new EVD_PinInfo(this, pgid, pin_id, NumCycles);
    	PinInfoArray[pin_id] = (intptr_t)pinInfo; // 32_to_64_porting
    }
    
    return (EVD_PinInfo*) PinInfoArray[pin_id];
}



int EVD_SegInfo::
FindPgid (EV_Pgid pgid)
{
    EV_Pgid* pgid_array = (EV_Pgid*) PgidArray.GetArray();
    int num_pgid = PgidArray.LargestDefined() + 1;
    for (int ii = 0; ii < num_pgid; ii++) {
	if (pgid_array[ii] == pgid)
	    return ii;
    }
    return -1;
}

int16 EVD_SegInfo::
FindPatName(const char* patname)
{
    int16 string_id = Headers.FindPatName(patname);
    if (string_id < 0)
	string_id = Headers.AllocPatName(patname);
    return string_id;
}

int16 EVD_SegInfo::
FindComment(const char* comment)
{
    int16 string_id = Comments.FindString(comment);
    if (string_id < 0)
	string_id = Comments.AllocString(comment);
    return string_id;
}

int16 EVD_SegInfo::
FindWFRef(const char* wfref)
{
    int16 string_id = WFRefs.FindString(wfref);
    if (string_id < 0)
	string_id = WFRefs.AllocString(wfref);
    return string_id;
}

int16 EVD_SegInfo::
FindLabel(const char* label)
{
    int16 string_id = Labels.FindString(label);
    if (string_id < 0)
	string_id = Labels.AllocString(label);
    return string_id;
}

int16 EVD_SegInfo::
FindMicroInst(const char* micro)
{
    int16 string_id = MicroInst.FindString(micro);
    if (string_id < 0)
	string_id = MicroInst.AllocString(micro);
    return string_id;
}

int EVD_SegInfo::
UpdatePinData (int cycle_num, EV_Pgid pgid, int alias)
{
    int pin_id = FindPgid(pgid);
    if (pin_id < 0)
	return EVPD_ErrInvalidPgid;

    EVD_HeaderStruct* cycle_map = Headers.GetArray();
    if (NumCycles <= 0 || cycle_num < cycle_map[0].Cycle || cycle_num > cycle_map[NumCycles-1].Cycle)
	return EVPD_ErrInvalidCycleNum; 
    int cycle_index = cycle_num - cycle_map[0].Cycle;
    int pat_id = cycle_map[cycle_index].PatNameIds;
    int offset = cycle_map[cycle_index].PatOffsets;
    int scan_offset = cycle_map[cycle_index].ScanBit - 1;

    int status = SegVMap->UpdatePinData(pat_id, offset, scan_offset, pgid, alias, cycle_num);
    if (status == 0)
	GetPinInfoPtr(pin_id)->SetDirtyFlag(EVD_Pin_AliasDirty);
    return status;
}

int EVD_SegInfo::
UpdateMicroInstrData (int cycle_num, const char* micro)
{
    EVD_HeaderStruct* cycle_map = Headers.GetArray();
    if (NumCycles <= 0 || cycle_num < cycle_map[0].Cycle || cycle_num > cycle_map[NumCycles-1].Cycle)
	return EVPD_ErrInvalidCycleNum; 
    int cycle_index = cycle_num - cycle_map[0].Cycle;
    int pat_id = cycle_map[cycle_index].PatNameIds;
    int offset = cycle_map[cycle_index].PatOffsets;

    if (pat_id < 0)
	return EVPD_ErrInvalidPatternName;

    int status = SegVMap->UpdateMicroInstrData(pat_id, offset, micro);
    // HELP - need to force a complete regeneration of vector map
    if (status == 0) {
	SetDirtyFlag(EVD_Seg_MicroDirty);
	Parent->SetForceReload();
    }
    return status;
}

int EVD_SegInfo::
UpdateTrigInstrData (int cycle_num, int trig_index, const char* trig_data)
{
    EVD_HeaderStruct* cycle_map = Headers.GetArray();
    if (NumCycles <= 0 || cycle_num < cycle_map[0].Cycle || cycle_num > cycle_map[NumCycles-1].Cycle)
	return EVPD_ErrInvalidCycleNum; 
    int cycle_index = cycle_num - cycle_map[0].Cycle;
    int pat_id = cycle_map[cycle_index].PatNameIds;
    int offset = cycle_map[cycle_index].PatOffsets;

    if (pat_id < 0)
	return EVPD_ErrInvalidPatternName;

    int status = SegVMap->UpdateTrigInstrData(pat_id, offset, GetTriggerName(trig_index), trig_data);
    // HELP - need to force a complete regeneration of vector map
    if (status == 0) {
	SetDirtyFlag(EVD_Seg_TrigDirty);
	Parent->SetForceReload();
    }
    return status;
}

int EVD_SegInfo::
UpdatePinReferenceInstrData (int cycle_num, int pinref_index, const char* pinrefinstr_data)
{
    EVD_HeaderStruct* cycle_map = Headers.GetArray();
    if (NumCycles <= 0 || cycle_num < cycle_map[0].Cycle || cycle_num > cycle_map[NumCycles-1].Cycle)
	return EVPD_ErrInvalidCycleNum; 
    int cycle_index = cycle_num - cycle_map[0].Cycle;
    int pat_id = cycle_map[cycle_index].PatNameIds;
    int offset = cycle_map[cycle_index].PatOffsets;

    if (pat_id < 0)
	return EVPD_ErrInvalidPatternName;

    int status = SegVMap->UpdatePinReferenceInstrData(pat_id, offset, GetPinRefName(pinref_index), pinrefinstr_data);
    // HELP - need to force a complete regeneration of vector map
    if (status == 0) {
	SetDirtyFlag(EVD_Seg_PinRefDirty);
	Parent->SetForceReload();
    }
    return status;
}

int EVD_SegInfo::
UpdateCommentData (int cycle_num, const char* comment)
{
    EVD_HeaderStruct* cycle_map = Headers.GetArray();
    if (NumCycles <= 0 || cycle_num < cycle_map[0].Cycle || cycle_num > cycle_map[NumCycles-1].Cycle)
	return EVPD_ErrInvalidCycleNum; 
    int cycle_index = cycle_num - cycle_map[0].Cycle;
    int pat_id = cycle_map[cycle_index].PatNameIds;
    int offset = cycle_map[cycle_index].PatOffsets;

    if (pat_id < 0)
	return EVPD_ErrInvalidPatternName;

    int status = SegVMap->UpdateCommentData(pat_id, offset, comment);
    if (status == 0)
	SetDirtyFlag(EVD_Seg_CommentDirty);
    return status;
}

int EVD_SegInfo::
UpdateLabelData (int cycle_num, const char* label)
{
    EVD_HeaderStruct* cycle_map = Headers.GetArray();
    if (NumCycles <= 0 || cycle_num < cycle_map[0].Cycle || cycle_num > cycle_map[NumCycles-1].Cycle)
	return EVPD_ErrInvalidCycleNum; 
    int cycle_index = cycle_num - cycle_map[0].Cycle;
    int pat_id = cycle_map[cycle_index].PatNameIds;
    int offset = cycle_map[cycle_index].PatOffsets;
    const char* old_label = (const char*) W_LabelStrArray[cycle_index];
    if (pat_id < 0)
	return EVPD_ErrInvalidPatternName;

    int status = SegVMap->UpdateLabelData(pat_id, offset, label, old_label);
    if (status == 0)
	SetDirtyFlag(EVD_Seg_LabelDirty);
    return status;
}

int EVD_SegInfo::
UpdateWFRefData (int cycle_num, const char* wfref)
{
    EVD_HeaderStruct* cycle_map = Headers.GetArray();
    if (NumCycles <= 0 || cycle_num < cycle_map[0].Cycle || cycle_num > cycle_map[NumCycles-1].Cycle)
	return EVPD_ErrInvalidCycleNum; 
    int cycle_index = cycle_num - cycle_map[0].Cycle;
    int pat_id = cycle_map[cycle_index].PatNameIds;
    int offset = cycle_map[cycle_index].PatOffsets;

    if (pat_id < 0)
	return EVPD_ErrInvalidPatternName;

    int status = SegVMap->UpdateWFRefData(pat_id, offset, wfref);
    // HELP - need to force a complete regeneration of vector map
    if (status == 0) {
	SetDirtyFlag(EVD_Seg_WFRefDirty);
	Parent->SetForceReload();
    }
    return status;
}

boolean EVD_SegInfo::
LoadWaveforms (EV_Pgid pgid)
{
    boolean ret = FALSE;
    if (LoadPinData (pgid)) {
	if ((GetSegVMap()->LoadWaveforms (pgid, this)) == EVPD_NoError) {
	    ret = TRUE;
	}
    }
    return ret;
}

boolean EVD_SegInfo::
LoadPinData (EV_Pgid pgid)
{
    boolean ret = FALSE;
    EVD_PinInfo *pin_info = GetPinInfoPtr (pgid);
    if (pin_info != NULL) {
	if (pin_info->GetPinData() != NULL) {
	    ret = TRUE;
	}
    }
    return ret;
}

void EVD_SegInfo::
GetStreamPtrArray (EV_Pgid pgid, EVD_StreamPtrArray &ptrs)
{
    ptrs.Zap ();
    if (LoadWaveforms (pgid)) {
	Waveforms.GetStreamPtrArray (pgid, ptrs);
    }
}


EVD_VWFDataLog &EVD_SegInfo::
GetWaveforms()
{
    return Waveforms;
}

const char* EVD_SegInfo::
GetSupplementalErrorString(evpd_error error_flag)
{
    return GetSegVMap()->GetSupplementalErrorString(error_flag);
}

/* ***************************************************************************** */

EVD_WFSegmentData::
EVD_WFSegmentData () : BaseSharedObject (), m_digitalSlice(UTLDigitalSlice(-1,0)), 
		       Pins (BASE_SHMINFO, (int)EV_Pgid::NIL, 32, 0),
		       Pgids (BASE_SHMINFO, (int)EV_Pgid::NIL, 32, 0),
		       Flags (BASE_SHMINFO, 0, 32, 0), 
		       LevelsIndex (BASE_SHMINFO, -1, 32, 0)
{
}

EVD_WFSegmentData::
EVD_WFSegmentData (const EVD_WFSegmentData &other) : BaseSharedObject (other), m_digitalSlice(other.m_digitalSlice),
						     Pins (other.Pins, BASE_SHMINFO),
						     Pgids (other.Pgids, BASE_SHMINFO),
						     Flags (other.Flags, BASE_SHMINFO), 
						     LevelsIndex (other.LevelsIndex, BASE_SHMINFO)
{
}

EVD_WFSegmentData::
~EVD_WFSegmentData ()
{
    Zap ();
}

EVD_WFSegmentData &EVD_WFSegmentData::
operator= (const EVD_WFSegmentData &other)
{
    m_digitalSlice = other.m_digitalSlice;
    Pins = other.Pins;
    Pgids = other.Pgids;
    Flags = other.Flags;
    LevelsIndex = other.LevelsIndex;
    return *this;
}


void EVD_WFSegmentData::
Zap ()
{
    m_digitalSlice = UTLDigitalSlice(-1, 0);
    Pins.Zap ();
    Pgids.Zap ();
    Flags.Zap ();
    LevelsIndex.Zap ();
}

void EVD_WFSegmentData::
Reset ()
{
    Zap (); // This should be the 'Reset' beahior, I think.
}

void  EVD_WFSegmentData::
SetDigitalSlice(const UTLDigitalSlice& digitalSlice)
{
    m_digitalSlice = digitalSlice;
}

void EVD_WFSegmentData::
PreSize (int num_pins)
{
    if (num_pins > 0) {
	Pins.PreSize (num_pins);
	Pgids.PreSize(num_pins);
	Flags.PreSize (num_pins);
	LevelsIndex.PreSize (num_pins);
    }
}

int  EVD_WFSegmentData::
GetNumPins () const
{
    return Pins.LargestDefined () + 1;
}

int32 *EVD_WFSegmentData::
GetPins ()
{
    return (int32 *)Pins.GetArray ();
}

const int32 *EVD_WFSegmentData::
GetPins () const
{
    return (const int32 *)Pins.GetArray ();
}

IntArray &EVD_WFSegmentData::
GetPinsIntArray ()
{
    return Pins;
}

int32 *EVD_WFSegmentData::
GetPgids ()
{
    return (int32 *)Pgids.GetArray ();
}


IntArray &EVD_WFSegmentData::
GetPgidIntArray ()
{
    return Pgids;
}



const int32 *EVD_WFSegmentData::
GetFlags () const
{
    return (const int32 *)Flags.GetArray ();
}

IntArray &EVD_WFSegmentData::
GetFlagsIntArray ()
{
    return Flags;
}

int32 *EVD_WFSegmentData::
GetLevelsIndex ()
{
    return (int32 *)LevelsIndex.GetArray ();
}


IntArray &EVD_WFSegmentData::
GetLevelsIndexIntArray ()
{
    return LevelsIndex;
}

void EVD_WFSegmentData::
DebugDump (FILE *file, int indent) const
{
    fprintf (file, "%sEVD_WFSegmentData: m_digitalSlice(%d,%d)\n", evInd (indent), m_digitalSlice.GetDomainId(), m_digitalSlice.GetDataRatio());  //SPR 161389
    indent++;
    const int32 *pins = GetPins ();
    const int32 *flags = GetFlags ();
    int num_pins = GetNumPins ();
    for (int ii = 0; ii < num_pins; ii++) {
	if (pins != NULL)
	    fprintf (file, "%sPins[%d]: %d, ", evInd (indent), ii, Pins[ii]);
	else
	    fprintf (file, "%sPins[%d]: NULL, ", evInd (indent), ii);
	if (flags != NULL)
	    fprintf (file, "\tFlags[%d]: %d\n", ii, Flags[ii]);
	else
	    fprintf (file, "\tFlags[%d]: NULL\n", ii);
    }
}

void EVD_WFSegmentData::
DebugDump_dbg () const
{
    DebugDump (stdout, 0);
}
/* ***************************************************************************** */

EVD_HWWaveformData::
EVD_HWWaveformData () : BaseSharedObject (), VoltageStep (), Resolution (), Levels (),
			Start (-1), Stop (-1), SegData (BASE_SHMINFO, 4), DLog (), Flag (EVD_HWDFlagNone)
{
}

EVD_HWWaveformData::
EVD_HWWaveformData (const EVD_HWWaveformData &other) : BaseSharedObject (other), VoltageStep (), Resolution (),
			Levels (), SegData (BASE_SHMINFO, 4), DLog (), Flag (other.Flag)
{
    /* Do not copy the EVW_WFDataLog object. */
    Expr *expr = other.VoltageStep.dref ();
    if (expr != NULL) {
	Expr *new_expr = new(BASE_SHMINFO) Expr (*expr);
	if (new_expr != NULL) {
	    VoltageStep = *new_expr;
	}
    }
    expr = other.Resolution.dref ();
    if (expr != NULL) {
	Expr *new_expr = new(BASE_SHMINFO) Expr (*expr);
	if (new_expr != NULL) {
	    Resolution = *new_expr;
	}
    }
    EVD_SMScopeLevelTable *levels = other.Levels.dref ();
    if (levels != NULL) {
	EVD_SMScopeLevelTable *new_levels = new(BASE_SHMINFO) EVD_SMScopeLevelTable (*levels);
	if (new_levels != NULL) {
	    Levels = *new_levels;
	}
    }
    int other_num_segments = other.GetNumSegments ();
    SegData.PreSize (other_num_segments);
    for (int ii = 0; ii < other_num_segments; ii++) {
	EVD_WFSegmentData *other_seg_data = other.SegData[ii].dref ();
	if (other_seg_data != NULL) {
	    EVD_WFSegmentData *new_seg_data = new(BASE_SHMINFO) EVD_WFSegmentData (*other_seg_data);
	    if (new_seg_data != NULL) {
		SegData[ii] = *new_seg_data;
	    }
	}
    }
    Start = other.Start;
    Stop = other.Stop;
}

EVD_HWWaveformData::
~EVD_HWWaveformData ()
{
    Zap ();
}

EVD_HWWaveformData &EVD_HWWaveformData::
operator= (const EVD_HWWaveformData &other)
{
    /* Do not copy the EVW_WFDataLog object. */
    Zap ();
    Expr *expr = other.VoltageStep.dref ();
    if (expr != NULL) {
	Expr *new_expr = new(BASE_SHMINFO) Expr (*expr);
	if (new_expr != NULL) {
	    VoltageStep = *new_expr;
	}
    }
    expr = other.Resolution.dref ();
    if (expr != NULL) {
	Expr *new_expr = new(BASE_SHMINFO) Expr (*expr);
	if (new_expr != NULL) {
	    Resolution = *new_expr;
	}
    }
    EVD_SMScopeLevelTable *levels = other.Levels.dref ();
    if (levels != NULL) {
	EVD_SMScopeLevelTable *new_levels = new(BASE_SHMINFO) EVD_SMScopeLevelTable (*levels);
	if (new_levels != NULL) {
	    Levels = *new_levels;
	}
    }
    int other_num_segments = other.GetNumSegments ();
    SegData.PreSize (other_num_segments);
    for (int ii = 0; ii < other_num_segments; ii++) {
	EVD_WFSegmentData *other_seg_data = other.SegData[ii].dref ();
	if (other_seg_data != NULL) {
	    EVD_WFSegmentData *new_seg_data = new(BASE_SHMINFO) EVD_WFSegmentData (*other_seg_data);
	    if (new_seg_data != NULL) {
		SegData[ii] = *new_seg_data;
	    }
	}
    }
    Start = other.Start;
    Stop = other.Stop;
    Flag = other.Flag;
    return *this;
}


void EVD_HWWaveformData::
Zap ()
{
  if (CheckAnyFlag (EVD_HWDFlagInProcess)) return;

    Expr *expr = VoltageStep.dref ();
    if (expr != NULL) {
	delete expr;
	VoltageStep.SetNull ();
    }
    expr = Resolution.dref ();
    if (expr != NULL) {
	delete expr;
	Resolution.SetNull ();
    }
    EVD_SMScopeLevelTable *levels = Levels.dref ();
    if (levels != NULL) {
	delete levels;
	Levels.SetNull ();
    }
    Start = -1;
    Stop = -1;
    int num_segs = GetNumSegments ();
    for (int ii = 0; ii < num_segs; ii++) {
	EVD_WFSegmentData *seg_data = GetSegData (ii);
	if (seg_data != NULL) {
	    delete seg_data;
	    SegData[ii].SetNull ();
	}
    }
    SegData.Zap ();
    EVW_WFDataLog *dlog = GetDLog ();
    if (dlog != NULL) {
	dlog->Destruct ();
	DLog.SetNull ();
    }
    Flag = EVD_HWDFlagNone;
}

void EVD_HWWaveformData::
Reset ()
{
    Expr *expr = VoltageStep.dref ();
    if (expr != NULL) {
	expr->Change (NULL);
    }
    expr = Resolution.dref ();
    if (expr != NULL) {
	expr->Change (NULL);
    }
    EVD_SMScopeLevelTable *levels = Levels.dref ();
    if (levels != NULL) {
	levels->Zap ();
    }
    Start = -1;
    Stop = -1;
    int num_segs = GetNumSegments ();
    for (int ii = 0; ii < num_segs; ii++) {
	EVD_WFSegmentData *seg_data = GetSegData (ii);
	if (seg_data != NULL) {
	    seg_data->Reset ();
	}
    }
    EVW_WFDataLog *dlog = GetDLog ();
    if (dlog != NULL) {
	dlog->Reset ();
    }
    Flag = EVD_HWDFlagNone;
}

void EVD_HWWaveformData::
SetVoltageStep (const char *value)
{
    Expr *expr = VoltageStep.dref ();
    if (expr == NULL) {
	Expr *new_expr = new(BASE_SHMINFO) Expr ();
	if (new_expr != NULL) {
	    new_expr->Change (value);
	    VoltageStep = *new_expr;
	}
    }
    else {
	expr->Change (value);
    }
}

double EVD_HWWaveformData::
GetVoltageStepValue () const
{
    Expr *expr = VoltageStep.dref ();
    if (expr != NULL) {
	return expr->GetValue ();
    }
    return 0.0;
}


void EVD_HWWaveformData::
SetResolution (const char *value)
{
    Expr *expr = Resolution.dref ();
    if (expr == NULL) {
	Expr *new_expr = new(BASE_SHMINFO) Expr ();
	if (new_expr != NULL) {
	    new_expr->Change (value);
	    Resolution = *new_expr;
	}
    }
    else {
	expr->Change (value);
    }
}

double EVD_HWWaveformData::
GetResolutionValue () const
{
    Expr *expr = Resolution.dref ();
    if (expr != NULL) {
	return expr->GetValue ();
    }
    return 0.0;
}

EVD_SMScopeLevelTable *EVD_HWWaveformData::
GetLevelsTableNew ()
{
    EVD_SMScopeLevelTable *levels = Levels.dref ();
    if (levels == NULL) {
	levels = new(BASE_SHMINFO) EVD_SMScopeLevelTable ();
	if (levels != NULL) {
	    Levels = *levels;
	}
    }
    return levels;
}

void EVD_HWWaveformData::
InitLevelsTable (const EVD_ScopeLevelTable &table)
{
    EVD_SMScopeLevelTable *levels = GetLevelsTableNew ();
    if (levels != NULL) {
	levels->Zap ();
	levels->Init (table);
    }
}

void EVD_HWWaveformData::
SetStart (int64 start)
{
    Start = start;
}

int64 EVD_HWWaveformData::
GetStart () const
{
    return Start;
}


void EVD_HWWaveformData::
SetStop (int64 stop)
{
    Stop = stop;
}

int64 EVD_HWWaveformData::
GetStop () const
{
    return Stop;
}


void EVD_HWWaveformData::
InitSegments (int max_segments)
{
    SegData.PreSize (max_segments);
    int num_segments = GetNumSegments (); // how many are currently allocated
    for (int ii = 0; ii < max_segments; ii++) {
	EVD_WFSegmentData *seg_data = SegData[ii].dref ();
	if (seg_data == NULL) {
	    seg_data = new(BASE_SHMINFO) EVD_WFSegmentData ();
	    if (seg_data != NULL) {
		SegData[ii] = *seg_data;
	    }
	}
	else {
	    seg_data->Zap ();
	}
    }
    if (num_segments > max_segments) {
	for (int aa = max_segments; aa < num_segments; aa++) {
	    EVD_WFSegmentData *seg_data = SegData[aa].dref ();
	    if (seg_data != NULL) {
		delete seg_data;
		SegData[aa].SetNull ();
	    }
	}
    }
}

int EVD_HWWaveformData::
GetNumSegments () const
{
    return SegData.LargestDefined () + 1;
}

EVD_WFSegmentData *EVD_HWWaveformData::
GetSegData (int seg_index)
{
    if (seg_index >= 0) {
	return SegData[seg_index].dref ();
    }
    return (EVD_WFSegmentData *)NULL;
}

EVW_WFDataLog *EVD_HWWaveformData::
GetDLog ()
{
    return DLog.dref ();
}

EVW_WFDataLog *EVD_HWWaveformData::
GetDLogNew ()
{
    EVW_WFDataLog *dlog = DLog.dref ();
    if (dlog == NULL) {
	dlog = new (BASE_SHMINFO) EVW_WFDataLog();
	if (dlog != NULL) {
	    DLog = *dlog;
	}
    }
    return dlog;
}

boolean EVD_HWWaveformData::
CheckFlag (EVD_HWWaveformDataFlag flag) const
{
    return (boolean)((Flag & flag) == flag);
}

boolean EVD_HWWaveformData::
CheckAnyFlag (EVD_HWWaveformDataFlag flag) const
{
    return (boolean)(Flag & flag);
}

void EVD_HWWaveformData::
SetFlag (EVD_HWWaveformDataFlag flag)
{
    Flag = (EVD_HWWaveformDataFlag)(Flag | flag);
}

void EVD_HWWaveformData::
ClearFlag (EVD_HWWaveformDataFlag flag)
{
    Flag = (EVD_HWWaveformDataFlag)(Flag & ~flag);
}

void EVD_HWWaveformData::
DebugDump (FILE *file, int indent) const
{
    fprintf (file, "%sEVD_HWWaveformData Dump: \n", evInd (indent));
    indent++;
    fprintf (file, "%sResolution: ", evInd (indent));
    Expr *expr = Resolution.dref ();
    if (expr != NULL)
	fprintf (file, "%s (%s)\n", expr->GetString (), EV_NS(feng (expr->GetValue (), 0)));
    else
	fprintf (file, "NULL\n");

    fprintf (file, "%sStart: %" __PRI64_PREFIX "d, Stop %" __PRI64_PREFIX "d\n", evInd (indent), Start, Stop);//32_to_64_porting
    fprintf (file, "%sFlag: 0x%08X\n", evInd (indent), Flag);
    int num_seg = GetNumSegments ();
    for (int ii = 0; ii < num_seg; ii++) {
	const EVD_WFSegmentData *seg_data = SegData[ii].dref ();
	if (seg_data != NULL) {
	    seg_data->DebugDump (file, indent+1);
	}
    }
}

void EVD_HWWaveformData::
DebugDump_dbg () const
{
    DebugDump (stdout, 0);
}



/* ***************************************************************************** */
#define EVD_TIMESETDATA_SIZE (sizeof (EVw_TimesetData)/sizeof (int32))


EVD_Timeset2dArray::
EVD_Timeset2dArray () : Data (BASE_SHMINFO,-1, 16, 0, EVD_TIMESETDATA_SIZE, 0)
{
}

EVD_Timeset2dArray::
~EVD_Timeset2dArray ()
{
}

EVD_Timeset2dArray &EVD_Timeset2dArray::
operator = (const EVD_Timeset2dArray &other)
{
    Data = other.Data;
    return *this;
}

void EVD_Timeset2dArray::
Config (int num_pins, int num_timesets)
{
    if (num_timesets > 0) {
	Data.PreSize (num_pins, num_timesets * EVD_TIMESETDATA_SIZE);
    }
}

void EVD_Timeset2dArray::
Config (int num_pins)
{
    if (num_pins > 0) {
	(void) Data[num_pins];
    }
}

EVw_TimesetData *EVD_Timeset2dArray::
GetData (int pin) const
{
    if (ValidPin (pin)) {
	return (EVw_TimesetData *) Data[pin].GetArray ();
    }
    return NULL;
}


boolean EVD_Timeset2dArray::
ValidPin (int pin) const
{
    if (pin <= Data.LargestDefined ()) {
	return TRUE;
    }
    return FALSE;
}


void EVD_Timeset2dArray::
Zap ()
{
  int largest_pin = Data.LargestDefined () +1;
  for (int pindex = 0; pindex < largest_pin; pindex++) {
    if (Data.IsNull(pindex) == FALSE) {
      IntArray& timing_data = Data[pindex];
      Data.Zap ();
    }
  }
}


/* ***************************************************************************** */


EVD_SimTimingInfo::
EVD_SimTimingInfo():
  BaseSharedObject(),
  Pins(BASE_SHARED_SHMINFO, -1, 1, 0),
  UniqueGCells(BASE_SHARED_SHMINFO, -1, 1, 0, 1, 0),
  GCellLookup(BASE_SHARED_SHMINFO, -1, 1, 0, 1, 0),
  TimingPerGCell(),
  Flag(EVD_SIMFlagNone),
  Start(-1),
  Stop(-1),
  LargestPin(-1)
{
}


EVD_SimTimingInfo::
~EVD_SimTimingInfo()
  
{
}

  //--------------------------------------------------------------------
  // Clears the Pins, UniqueGCells list and TimingPerGCell data. This is
  // called when the display is scrolled to an area beyond the bufferd
  // region.
  //--------------------------------------------------------------------
void EVD_SimTimingInfo::
Zap ()
  
{

  // Not sure if this is required or not
  if (CheckAnyFlag (EVD_SIMFlagBlockExec)) return;

  Pins.Zap();
  
  // just clear the contents back to the defaults, leave the memory allocated
  int num_pins = UniqueGCells.LargestDefined() +1;
  int pin_index = 0;
  for (pin_index = 0; pin_index < num_pins; pin_index++) {
    if (UniqueGCells.IsNull(pin_index) == FALSE) {
      IntArray& unique_cellids = UniqueGCells[pin_index];
      unique_cellids.Zap();
    }
  }
  for (pin_index = 0; pin_index < num_pins; pin_index++) {
    if (GCellLookup.IsNull(pin_index) == FALSE) {
      IntArray& gcell_lookup = GCellLookup[pin_index];
      gcell_lookup.Zap();
    }
  }

  TimingPerGCell.Zap();
  Flag = EVD_SIMFlagNone;
}



void EVD_SimTimingInfo::
PreSizePins(int largest_pin)
  
{
  UniqueGCells.PreSize(largest_pin);
  GCellLookup.PreSize(largest_pin);
  TimingPerGCell.Config(largest_pin);
}

  //--------------------------------------------------------------------
  // add pins for a segment to the list and resize the UniqueGCells
  // and TimingPerGcell objets
  //--------------------------------------------------------------------
void EVD_SimTimingInfo::
AddPins(int num_pins, const EV_Pgid* pins)
  
{
  int numobj_pins = Pins.LargestDefined()+1;
  Pins.PreSize(numobj_pins + num_pins);
  int* pin_list = Pins.GetArray();
  for (int pindex = 0; pindex < num_pins; pindex++) {
    pin_list[numobj_pins++] = pins[pindex];
  }
}


  //--------------------------------------------------------------------
  // Returns list of pins (pgids) contained in the oject.  Also
  // returned is the number of pins in the list.
  //--------------------------------------------------------------------
int* EVD_SimTimingInfo::
GetPinList(int& num_pins)
  
{
  num_pins = Pins.LargestDefined() +1;
  return Pins.GetArray();
}

boolean EVD_SimTimingInfo::
CheckFlag (EVD_SimTimingInfoFlag flag) const
{
    return (boolean)((Flag & flag) == flag);
}

boolean EVD_SimTimingInfo::
CheckAnyFlag (EVD_SimTimingInfoFlag flag) const
{
    return (boolean)(Flag & flag);
}

void EVD_SimTimingInfo::
SetFlag (EVD_SimTimingInfoFlag flag)
{
    Flag = (EVD_SimTimingInfoFlag)(Flag | flag);
}

void EVD_SimTimingInfo::
ClearFlag (EVD_SimTimingInfoFlag flag)
{
  Flag = (EVD_SimTimingInfoFlag) (Flag & ~flag);
}



void EVD_SimTimingInfo::
TimingInfoConfig(int pin, int num_timesets)
  
{
  TimingPerGCell.Config(pin, num_timesets);
}

EVw_TimesetData* EVD_SimTimingInfo::
GetTimesetData(int pin)
  
{
  return TimingPerGCell.GetData(pin);
}






/* ***************************************************************************** */

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:

/* ***************************************************************************** */
/* Fail support */

struct EVD_FailInfo {
    int64 Count;		/* number of BaseTicks at beginning of cycle */
    int32 PinLoc;		/* positive is index into pin arrays, negative is ones comp of index into pin */
    EVD_PinFailInfo Pin;	/* for single pin, since alignment will use this space anyway */   
};

#define EVD_FailInfoWords	(sizeof(EVD_FailInfo)/sizeof(int))

struct EVD_SegmentInfo {
    unsigned32 Seg			: 16;
    EVP_ExecutionMode EMode		: 16;
    int32 Pgid;
};

#define EVD_SegmentInfoWords	(sizeof(EVD_SegmentInfo)/sizeof(int))

EVD_FailData::
EVD_FailData() : BaseSharedObject(), NumExecs(0), NumSegs(1),  
			NumFails(0), FailCycles(BASE_SHMINFO, 0, EVD_FailInfoWords * 64), 
	                FailingPins(BASE_SHMINFO,0,16,0,16), SegConfig (BASE_SHMINFO, 0, EVD_SegmentInfoWords)
{
    Locator.Word = 0;
    LastFailLoc.Word = 0xFFFFFFFF;
}

EVD_FailData::
EVD_FailData(const EVD_FailData &other) : BaseSharedObject(), 
			NumExecs(other.NumExecs), NumFails(other.NumFails), NumSegs(other.NumSegs),
			FailCycles(other.FailCycles, BASE_SHMINFO),
			FailingPins(other.FailingPins, BASE_SHMINFO),
                        SegConfig(other.SegConfig, BASE_SHMINFO)
{
    Locator.Word = other.Locator.Word;
    LastFailLoc.Word = other.LastFailLoc.Word;
}

EVD_FailData::
~EVD_FailData()
{
}

EVD_FailData &EVD_FailData::
operator = (const EVD_FailData &other)
{
    Zap();
    NumExecs = other.NumExecs;
    NumFails = other.NumFails;
    LastFailLoc.Word = other.LastFailLoc.Word;
    NumSegs = other.NumSegs;
    Locator.Word = other.Locator.Word;
    FailCycles = other.FailCycles;
    FailingPins = other.FailingPins;
    SegConfig = other.SegConfig;
    return *this;
}

void EVD_FailData::
Zap()
{
    NumExecs = 0;
    NumFails = 0;
    Locator.Word = 0;
    LastFailLoc.Word = 0xFFFFFFFF;
    FailCycles.Zap();
    FailingPins.Zap();
}

void EVD_FailData::
Reset()
{
    NumExecs = 0;
    NumFails = 0;
    Locator.Word = 0;
    LastFailLoc.Word = 0xFFFFFFFF;
    FailingPins.Zap();
}

void  EVD_FailData::
ResetLastFailLoc()
{
    LastFailLoc.Word = 0xFFFFFFFF;
}


void EVD_FailData::
AddFail(int64 cycle, int32 pin)
{
    EVD_FailInfo *info = (EVD_FailInfo *)FailCycles.GetArray();
    int32 loc = -1;
    int ii = 0;
    boolean existing_pin = AddPin(pin);
    ii = FindCountPosition(cycle);
    if ((ii < 0) || (ii == NumFails) || (info[ii].Count != cycle)) {		/* new fail cycle */
	if (ii < 0)
	    ii = 0;
	FailCycles.PreSize(NumFails*EVD_FailInfoWords);
	info = (EVD_FailInfo *)FailCycles.GetArray();
	for (int zz = NumFails-1; zz >= ii; zz--) {
	    info[zz+1].Count = info[zz].Count;
	    info[zz+1].PinLoc = info[zz].PinLoc;
	    info[zz+1].Pin.Word = info[zz].Pin.Word;
	}
	info[ii].Count = cycle;
	info[ii].Pin.Bits.Pin = pin;
	info[ii].Pin.Bits.Fail = 1;
	info[ii].PinLoc = 0;		/* single pins identified by 0 */
	NumFails++;
     	return;
    }
    loc = ii;			/* existing fail, add the pins or increment the counts */
    
    if (loc >= 0) {
	if (info[loc].PinLoc < 1) {		/* identifies a single pin record */
	    if (info[loc].Pin.Bits.Pin == pin) {
		info[loc].Pin.Bits.Fail++;
	    	return;
	    }
	    info[loc].PinLoc = FailingPins.LargestDefined() + 1;
	    FailingPins[info[loc].PinLoc].PreSize (2);
	    int32 *iarr = FailingPins[info[loc].PinLoc].GetArray();
	    iarr[0] = 2;
	    iarr[1] = info[loc].Pin.Word;
	    EVD_PinFailInfo temp;
	    temp.Bits.Pin = pin;
	    temp.Bits.Fail = 1;
	    iarr[2] = temp.Word;
	}
	else {
	    EVD_PinFailInfo *arr = (EVD_PinFailInfo *)FailingPins[info[loc].PinLoc].GetArray();
	    if (arr != NULL) {
		int npins = FailingPins[info[loc].PinLoc][0];
		if (existing_pin) {
		    for (ii = 1; ii <= npins; ii++) {
		    	if (arr[ii].Bits.Pin == pin) {
			    arr[ii].Bits.Fail++;
			    return;
			}
		    }
	  	}
		EVD_PinFailInfo temp;
		temp.Bits.Pin = pin;
		temp.Bits.Fail = 1;
		FailingPins[info[loc].PinLoc][npins+1] = temp.Word;
		FailingPins[info[loc].PinLoc][0]++;
	    }
	}
    }
}

void EVD_FailData::
IncrementExecs(int num)
{
    NumExecs += num;
}

int32 EVD_FailData::
NumExecutions() const
{
    return NumExecs;
}

int32 EVD_FailData::
NumFailCycles() const
{
    return NumFails;
}

int EVD_FailData::
FindCountPosition(int64 count) const
{
    if (NumFails > 0) {
	EVD_FailInfo *info = (EVD_FailInfo *)FailCycles.GetArray();
	if (info[0].Count >= count)
	    return 0;
	if (info[NumFails - 1].Count < count)
	    return NumFails;
	unsigned32 val = 0;
	unsigned32 step = NumFails << 7;
	while (step >= 128) {
	    int loc = val >> 8;
	    if (info[loc].Count == count)
		return loc;
	    if (info[loc].Count < count)
		val += step;
	    else
		val -= step;
	    step >>= 1;
	}
	int loc = val >> 8;
	if (info[loc].Count != count) {
//	    int start = (loc > 0) ? loc - 1 : 0;
	    int start = 0;
	    int stop = ((loc + 2) <= NumFails) ? loc + 2 : NumFails;
	    for (int ii = start; ii < stop; ii++) {
		if ((ii >= 0) && (info[ii].Count < count) && (info[ii+1].Count > count))
		    return ii + 1;
	    }
	}
	return loc;
    }
    return -1;
}

int EVD_FailData::
FindExactCount(int64 count) const
{
    EVD_FailInfo *info = (EVD_FailInfo *)FailCycles.GetArray();
    int possible = FindCountPosition(count);
    if ((possible >= 0) && (possible < NumFails) && (info[possible].Count == count))
	return possible;
    return -1;
}

unsigned32 EVD_FailData::
FailsAtLocation(int64 count, int pgid) const
{
    if ((NumFails > 0) && EV_Pgid(pgid).IsPin()) {	/* if it's passing, don't bother */
	EVD_FailData *Ptr = (EVD_FailData *)this;
					
	if (FailingPins[0][pgid >> 5] & (1 << (pgid & 0x1F))) {	/* check for pin fail */
	    EVD_FailInfo *info = (EVD_FailInfo *)FailCycles.GetArray();
				/* First see if the cached locator is valid */
	    int last_count = ((LastFailLoc.Word != 0xFFFFFFFF) && (LastFailLoc.Bits.Fail < NumFails)) ? 
				LastFailLoc.Bits.Fail : 0xFFFFFFFF;
	    if ((last_count < 0) || (info[last_count].Count != count)) {
		last_count = FindExactCount(count);
		if (last_count >= 0) {
		    Ptr -> LastFailLoc.Bits.Fail = last_count;
		    Ptr -> LastFailLoc.Bits.Pin = 0;
		}
	    }
    	    if (last_count >= 0) {
	      // mux pins are sorted high to low, the odd pin mux data is added after the
	      // even pin has been processed and LastFailLoc.Bits.Pin is set to point to
	      // the even pin, subtracting one will allow the odd pin to be found when
	      // the mux data is added.
	      int start_pin = (LastFailLoc.Bits.Pin > 0) ? LastFailLoc.Bits.Pin -1 : 0;
		int pinloc = info[LastFailLoc.Bits.Fail].PinLoc;
		int npins = (pinloc > 0) ? FailingPins[pinloc][0] : 1;
		EVD_PinFailInfo *pin_info = (pinloc > 0) ? 
			(EVD_PinFailInfo *)&FailingPins[pinloc][1] : &info[LastFailLoc.Bits.Fail].Pin;
		for (int pi = start_pin; pi < npins; pi++) {
		    if (pin_info[pi].Bits.Pin == pgid) {
			Ptr -> LastFailLoc.Bits.Pin = pi;
			return pin_info[pi].Bits.Fail;
		    }
		}
    	    }
	}
    }
    return 0;
}

boolean EVD_FailData::
DidCycleFail(EVD_CycleAndFail *cycles, int num_cycles, int *pins, int num_pins) const
{
    /* If this needs to be sped up, a new set of fail search functions, FindExactCount and
     * FindCountPosition, could be written that take a starting fail location.  As long as
     * the CycleStart values are in order in the cycles array and the fails are in order in
     * the FailCycles array, there could be a significant time savings if there are many fails
     * to search through.  As each fail is found the location of that fail would be used to
     * start the next fail search.
     */
    if (NumFails > 0) {	/* if it's passing, don't bother */
	if ((pins != NULL) && (num_pins > 0) && (cycles != NULL) && (num_cycles > 0)) {
	    /* builds list of valid pins */
	    VIntArray ValidPins(0, 1, num_pins);
	    int *valid_pins = ValidPins.GetArray();
	    int num_valid_pins = 0;
	    for (int aa = 0; aa < num_pins; aa++) {
		if (EV_Pgid(pins[aa]).IsPin()) {
		    int pgid = pins[aa];
		    /* Check each pin to see if any fails ocurred on those pins.  Ignore those that had no fails */
		    if (FailingPins[0][pgid >> 5] & (1 << (pgid & 0x1F))) {
			valid_pins[num_valid_pins++] = pgid;
		    }
		}
	    }
	    if (num_valid_pins > 0) {     /* Do any of the requested pins have fails */
		EVD_FailInfo *info = (EVD_FailInfo *)FailCycles.GetArray();
		EVD_FailData *Ptr = (EVD_FailData *)this;
		//spr:161388 - Klocwork (RNPD.DEREF)
		if ((info != NULL) /*&& (Ptr != NULL)*/) {
		    for (int cc = 0; cc < num_cycles; cc++) {
			int64 count = cycles[cc].CycleStart;
			cycles[cc].Fail = FALSE;  /* Default to no fail */
			/* First see if the cached locator is valid */
			int last_count = ((LastFailLoc.Word != 0xFFFFFFFF) && (LastFailLoc.Bits.Fail < NumFails)) ? 
			    LastFailLoc.Bits.Fail : 0xFFFFFFFF;
			if ((last_count < 0) || (info[last_count].Count != count)) {
			    /* Could make this more efficient by giving a starting fail location */
			    last_count = FindExactCount(count);
			    if (last_count >= 0) {
				Ptr -> LastFailLoc.Bits.Fail = last_count;
				Ptr -> LastFailLoc.Bits.Pin = 0;
			    }
			}
			if (last_count >= 0) {
			    int start_pin = 0; /* need to search all pins for a match */
			    int pinloc = info[LastFailLoc.Bits.Fail].PinLoc;
			    int npins = (pinloc > 0) ? FailingPins[pinloc][0] : 1;
			    EVD_PinFailInfo *pin_info = (pinloc > 0) ? 
				(EVD_PinFailInfo *)&FailingPins[pinloc][1] : &info[LastFailLoc.Bits.Fail].Pin;
			    if (pin_info != NULL) {
				for (int pi = start_pin; (pi < npins) && (cycles[cc].Fail == FALSE); pi++) {
				    for (int ii = 0; (ii < num_valid_pins) && (cycles[cc].Fail == FALSE); ii++) {
					if (pin_info[pi].Bits.Pin == valid_pins[ii]) {
					    /* found fail on a requested pin on this cycle */
					    cycles[cc].Fail = TRUE;
					    break;
					}
				    }
				}
			    }
			}
		    }
		    return TRUE;
		}
		else {
		    /* Error in accessing FailData members.  Clear Fail and return FALSE. */
		    for (int ii = 0; ii < num_cycles; ii++) {
			cycles[ii].Fail = FALSE;
		    }
		    return FALSE;
		}
	    }
	    else {
		/* None of the requested pins had fails */
		for (int ii = 0; ii < num_cycles; ii++) {
		    cycles[ii].Fail = FALSE;
		}
		return TRUE;
	    }
	}
	else {
	    return FALSE; /* bad inputs */
	}
    }
    else if ((cycles != NULL) && (num_cycles > 0)) {
	/* No fails, so mark all cycles as passing */
	for (int ii = 0; ii < num_cycles; ii++) {
	    cycles[ii].Fail = FALSE;
	}
	return TRUE;
    }
    return FALSE;
}

unsigned32 EVD_FailData::
UIFailsAtLocation(int64 count, int pgid) const
{
    if ((NumFails > 0) && EV_Pgid(pgid).IsPin()) {	/* if it's passing, don't bother */
	EVD_FailData *Ptr = (EVD_FailData *)this;
					
	if (FailingPins[0][pgid >> 5] & (1 << (pgid & 0x1F))) {	/* check for pin fail */
	    EVD_FailInfo *info = (EVD_FailInfo *)FailCycles.GetArray();
				/* First see if the cached locator is valid */
	    int last_count = ((LastFailLoc.Word != 0xFFFFFFFF) && (LastFailLoc.Bits.Fail < NumFails)) ? 
				LastFailLoc.Bits.Fail : 0xFFFFFFFF;
	    if ((last_count < 0) || (info[last_count].Count != count)) {
		last_count = FindExactCount(count);
		if (last_count >= 0) {
		    Ptr -> LastFailLoc.Bits.Fail = last_count;
		    Ptr -> LastFailLoc.Bits.Pin = 0;
		}
	    }
    	    if (last_count >= 0) {
		int start_pin = 0; /* start at 0 instead of LastFailLoc.Bits.Pin 89294 VG */
		int pinloc = info[LastFailLoc.Bits.Fail].PinLoc;
		int npins = (pinloc > 0) ? FailingPins[pinloc][0] : 1;
		EVD_PinFailInfo *pin_info = (pinloc > 0) ? 
			(EVD_PinFailInfo *)&FailingPins[pinloc][1] : &info[LastFailLoc.Bits.Fail].Pin;
		for (int pi = start_pin; pi < npins; pi++) {
		    if (pin_info[pi].Bits.Pin == pgid) {
			Ptr -> LastFailLoc.Bits.Pin = pi;
			return pin_info[pi].Bits.Fail;
		    }
		}
    	    }
	}
    }
    return 0;
}

int64 EVD_FailData::
GetCycle(int failn) const
{
    if ((failn >= 0) && (failn < NumFails)) {
	EVD_FailInfo *info = (EVD_FailInfo *)FailCycles.GetArray();
	return info[failn].Count;
    }
    return 0;
}

int EVD_FailData::
NumFailingPins(int failn) const
{
    if ((failn >= 0) && (failn < NumFails)) {
	EVD_FailInfo *info = (EVD_FailInfo *)FailCycles.GetArray();
	int pinloc = info[failn].PinLoc;
	if (pinloc < 1)
	    return 1;	
	EVD_PinFailInfo *arr = (EVD_PinFailInfo *)FailingPins[pinloc].GetArray();
	if (arr != NULL)
	    return arr[0].Word;
    }
    return 0;
}

int32 EVD_FailData::
GetPin(int failn, int pinn) const
{
    if ((failn >= 0) && (failn < NumFails)) {
	EVD_FailInfo *info = (EVD_FailInfo *)FailCycles.GetArray();
	int pinloc = info[failn].PinLoc;
	if (pinloc < 1) {
	    if (pinn == 0)
		return info[failn].Pin.Bits.Pin;
	}
	else {
	    EVD_PinFailInfo *arr = (EVD_PinFailInfo *)FailingPins[pinloc].GetArray();
	    if ((arr != NULL) && (pinn >= 0) && (pinn < arr[0].Word))
	    	return arr[pinn+1].Bits.Pin;
	}
    }
    return (int)EV_Pgid();
}

int32 EVD_FailData::
GetPinFailCount(int failn, int pinn) const
{
    if ((failn >= 0) && (failn < NumFails)) {
	EVD_FailInfo *info = (EVD_FailInfo *)FailCycles.GetArray();
	int pinloc = info[failn].PinLoc;
	if (pinloc < 1) {
	    if (pinn == 0)
		return info[failn].Pin.Bits.Fail;
	}
	else {
	    EVD_PinFailInfo *arr = (EVD_PinFailInfo *)FailingPins[pinloc].GetArray();
	    if ((arr != NULL) && (pinn >= 0) && (pinn < arr[0].Word))
	    	return arr[pinn+1].Bits.Fail;
	}
    }
    return 0;
}

boolean EVD_FailData::
FirstFail()
{
    Locator.Bits.Pin = 0;
    Locator.Bits.Fail = 0;
    return (NumFails > 0) ? TRUE : FALSE;
}

boolean EVD_FailData::
NextFailPin()
{
    int npins = NumFailingPins (Locator.Bits.Fail);
    if (Locator.Bits.Pin < (npins - 1)) {
	Locator.Bits.Pin++;
	return TRUE;
    }
    if (Locator.Bits.Fail < (NumFails - 1)) {
	Locator.Bits.Pin = 0;
	Locator.Bits.Fail++;
	return TRUE;
    }
    return FALSE;
}

boolean EVD_FailData::
PreviousFailPin()
{
    if (Locator.Bits.Pin > 0) {
	Locator.Bits.Pin--;
	return TRUE;
    }
    if (Locator.Bits.Fail > 0) {
	Locator.Bits.Fail--;
	Locator.Bits.Pin = NumFailingPins (Locator.Bits.Fail) - 1;
	return TRUE;
    }
    return FALSE;
}

boolean EVD_FailData::
NextFailCount()
{
    if (Locator.Bits.Fail < (NumFails - 1)) {
	Locator.Bits.Pin = 0;
	Locator.Bits.Fail++;
	return TRUE;
    }
    return FALSE;
}

boolean EVD_FailData::
PreviousFailCount()
{
    if (Locator.Bits.Fail > 0) {
	Locator.Bits.Pin = 0;
	Locator.Bits.Fail--;
	return TRUE;
    }
    return FALSE;
}

int64 EVD_FailData::
GetCycle() const
{
    return GetCycle(Locator.Bits.Fail);
}

int32 EVD_FailData::
GetPin() const
{
    return GetPin(Locator.Bits.Fail, Locator.Bits.Pin);
}


void EVD_FailData::
SetContext(EVO_PatSetup *pat_setup)
{
    if (pat_setup != NULL)
	PatSetup = *pat_setup;
    else
	PatSetup.Zap();
    
}

void EVD_FailData::
DumpFails(FILE *fp, int indent) const
{
    if (fp == NULL)
	fp = stdout;
    int ii = 0, npins = 0, pin = 0;
    EVD_FailInfo *info = (EVD_FailInfo *)FailCycles.GetArray();
 
    // UDIG HELP need to modify for MTD

    /*
    if ((thread != NULL) && (seq != NULL) && (NumSegs > 0)) {
        const char *th_name = thread->GetName();
        const char *seq_name = seq->GetName();
        fprintf(fp, "%sFails for Thread %s, Sequence %s : %d failing cycles from %d executions\n",
                EV_NS(evInd(indent)), EV_NS(th_name), EV_NS(seq_name), NumFails, NumExecs);
        if (NumSegs > 1) {
            EVD_SegmentInfo *arr = (EVD_SegmentInfo *) SegConfig.GetArray();
            int seg = 0;
	    const char *SegNames[ev_MaxSegment];
	    fprintf(fp, "%s%d Segments: [", evInd(indent), NumSegs);
            for (seg = 0; seg < NumSegs; seg++) {
                SegNames[seg] = EV_CURTP->Stage2()->GetSegmentName(arr[seg].Seg);
		if (seg == 0)
                    fprintf(fp, "%s", EV_NS(SegNames[seg]));
		else
                    fprintf(fp, ", %s", EV_NS(SegNames[seg]));
            }
	    fprintf(fp, "]\n");
	    int32 counts[ev_MaxSegment];
	    int32 offs[ev_MaxSegment];
    	    for (ii = 0; ii < NumFails; ii++) {
		int64 ticks = GetCycle(ii);
		double ftime = GetTime(ii);
		int Pid = 0;
		int segmask = 0;
		for (seg = 0; seg < NumSegs; seg++) {
		    EV_VSegData SData;
		    if (thread->GetSegmentInfo(arr[seg].Seg, ftime, SData)) {
			counts[seg] = SData.Count;
			offs[seg] = SData.Offset * ev_HFMMulti(arr[seg].EMode);
			if (SData.StartTic == ticks)
			    segmask |= (1 << seg);
			if (Pid == 0)
			    Pid = SData.Pid;
		    }
		    else {
			counts[seg] = 0;
			offs[seg] = 0;
		    }
		}
		PatternLV *PatLV = (Pid > 0) ? (PatternLV *)EV_CURTP->GetPatternPid(Pid) : NULL;
		const char *pat_name = (PatLV != NULL) ? PatLV->GetName() : "";
		fprintf(fp, "%s%6d:  %9sS  %30s + [", evInd(indent), ii, feng(ftime), pat_name);
		for (seg = 0; seg < NumSegs; seg++) {
		    if (1 << (1 << seg)) {
		    	if (seg == 0)
			    fprintf (fp, "%d", offs[seg]);
		    	else
			    fprintf (fp, ", %d", offs[seg]);
		    }
	 	}
		fprintf(fp, "] Counts: [");
		for (seg = 0; seg < NumSegs; seg++) {
		    if (1 << (1 << seg)) {
		    	if (seg == 0)
			    fprintf (fp, "%d", counts[seg]);
		    	else
			    fprintf (fp, ", %d", counts[seg]);
		    }
	 	}
		fprintf(fp, "]\n");
	    	npins = NumFailingPins(ii);
		for (pin = 0; pin < npins; pin++) {
		    EV_Pgid pgid = GetPin(ii, pin);
		    if (pgid.IsPin()) {
		    	int sg = 0;
		    	for (seg = 0; seg < NumSegs; seg++) {
			    if (ev_PG_Element_Of(arr[seg].Pgid, (int)pgid)) {
			    	sg = seg;
			    	break;
			    }
		    	}
		    	fprintf(fp, "%s%20s  %40s : %8d\n", evInd(indent+1), EV_NS(SegNames[sg]), 
					EV_NS(pgid.GetName()), GetPinFailCount(ii, pin));
		    }
		}
	    }
	}
	else {
            EVD_SegmentInfo *arr = (EVD_SegmentInfo *) SegConfig.GetArray();
	    int VSeg = arr[0].Seg;
	    if (VSeg > 0) {
	    	const char *SegName = EV_CURTP->Stage2()->GetSegmentName(VSeg);
		fprintf (stdout, "%sSegment name : %s\n", evInd(indent), EV_NS(SegName));
	    }
    	    for (ii = 0; ii < NumFails; ii++) {
		double ftime = GetTime(ii);
		int Pid = 0;
		EV_VSegData SData;
		if (thread->GetSegmentInfo(VSeg, ftime, SData)) {
		    PatternLV *PatLV = (SData.Pid > 0) ? (PatternLV *)EV_CURTP->GetPatternPid(SData.Pid) : NULL;
		    const char *pat_name = (PatLV != NULL) ? PatLV->GetName() : "";
		    fprintf(fp, "%s%6d:  %9sS  %30s + %d : Count %d\n", evInd(indent), ii, feng(ftime), 
				pat_name, SData.Offset * ev_HFMMulti(arr[0].EMode), SData.Count);
	    	    npins = NumFailingPins(ii);
		    for (pin = 0; pin < npins; pin++) {
		    	EV_Pgid pgid = GetPin(ii, pin);
			if (pgid.IsPin())
		            fprintf(fp, "%s%40s : %8d\n", evInd(indent+1), EV_NS(pgid.GetName()), 
			    	GetPinFailCount(ii, pin));
		    }
		}
	    }
	}
    }
    */

    
    fprintf(fp, "%sFail Information: Number failing cycles = %d, Number executions = %d\n", 
	    EV_NS(evInd(indent)), NumFails, NumExecs);
    if (info != NULL) {
	for (ii = 0; ii < NumFails; ii++) {
	    npins = NumFailingPins(ii);
	    fprintf(fp, "%s    Fail %5d : Number failing pins = %4d, Cycle = %sS : %" __PRI64_PREFIX "d\n", 
		    EV_NS(evInd(indent)), ii, npins, EV_NS(feng(GetTime(ii),0)), GetCycle(ii));//32_to_64_porting
	    for (pin = 0; pin < npins; pin++) {
		EV_Pgid pgid = GetPin(ii, pin);
		if (pgid.IsPin())
		    fprintf(fp, "%s       %-40s : Number fails = %d\n", EV_NS(evInd(indent)),
			    EV_NS(pgid.GetName()), GetPinFailCount(ii, pin));
	    }
	}
    }
    fprintf(fp, "\n");
}

/* ***************************************************************************** */
/* EVO_PatternDebug */

//
// Set both the pattern debug halt flag (which is monitored by the etics) and
// the global capture halt flag (which is used by the capture drivers)
void EVO_PatternDebug::
Halt(bool flag)
{
    HaltFlag = flag ? TRUE : FALSE;
    EV_CURTP->SetCaptureHalt(flag);
}

EVD_FailData *EVO_PatternDebug::
GetFailData()
{
    EVD_FailData *FD = FailRec.dref();
    if (FD == NULL) {
	FD = new(BASE_SHMINFO) EVD_FailData();
	FailRec = *FD;
    }
    return FD;
}

const EVD_FailData *EVO_PatternDebug::
GetFailData() const
{
    const EVD_FailData *FD = FailRec.dref();
    return FD;
}

#define EVd_MSG_MAX	(EVd_MAX_STATUS_BUFF / 2)

int EVO_PatternDebug::
PutMessageStr(const char *str)
{
    if (str != NULL) {
	int len = strlen(str) + 1;
	if (len < EVd_MSG_MAX) {
	    if ((StatusOffs + len) > EVd_MAX_STATUS_BUFF)
		StatusOffs = 0;
	    strcpy (&StatusBuff[StatusOffs], str);
	    int ret = StatusOffs;
	    StatusOffs += len;
	    return ret;
	}
    }
    return -1;
}

const char *EVO_PatternDebug::
GetMessageStr(int offset) const
{
    if ((offset >= 0) && (offset < EVd_MAX_STATUS_BUFF))
	return &(StatusBuff[offset]);
    return NULL;
}

boolean EVO_PatternDebug::
SendStatusMessage(const char *str)
{
    boolean ret = FALSE;
    int mnum = PutMessageStr(str);
    if (mnum >= 0) {
	Notify(-1, EVD_StatusMessage, 0, mnum);
	ret = TRUE;
    }
    return ret;
}


// -----------------------------------------------------------------------
// Message from UTLRT to pattern debug tool that says when the waveform data is
// finished being retrieved (causes redraw of those cells). The status of
// the retrieve is passed back in message3).
// -----------------------------------------------------------------------
void EVO_PatternDebug::
SendWaveFormCompletionStatus(int status)
{
  Notify(-1, EVD_WaveformReadComplete, status, 0);
}

EVD_SMSetupDef *EVO_PatternDebug::
AllocSetup(const char *name)
{
    EVD_SMSetupDef *def = FindSetup(name);
    if (def == NULL) {
	def = new(BASE_SHMINFO) EVD_SMSetupDef();
	if (name != NULL)
	    def->SetName(name);
	int loc = SetupObjs.FindEmpty();
	SetupObjs[loc] = *def;
    }
    return def;
}

void EVO_PatternDebug::
DeleteSetup(const EVD_SMSetupDef &def)
{
    EVD_SMSetupDefPtr shm = def;
    int loc = SetupObjs.FindPtr(shm);
    if (loc >= 0) {
	EVD_SMSetupDef *defp = SetupObjs[loc].dref();
	if (defp != NULL) {
	    delete defp;
	    SetupObjs.Squeeze(loc);
	}
    }
}

EVD_SMSetupDef *EVO_PatternDebug::
FindSetup(const char *name)
{
    if ((name != NULL) && (strlen(name))) {
    	int nsetup = SetupObjs.LargestDefined() + 1;
    	for (int ii = 0; ii < nsetup; ii++) {
	    EVD_SMSetupDef *def = SetupObjs[ii].dref();
	    if (def != NULL) {
	    	const char *sn = def->GetName();
		if ((sn != NULL) && (strcmp(name, sn) == 0))
		    return def;
	    }
	}
    }
    return NULL;
}

const EVD_SMSetupDef *EVO_PatternDebug::
FindSetup(const char *name) const
{
    if ((name != NULL) && (strlen(name))) {
    	int nsetup = SetupObjs.LargestDefined() + 1;
    	for (int ii = 0; ii < nsetup; ii++) {
	    const EVD_SMSetupDef *def = SetupObjs[ii].dref();
	    if (def != NULL) {
	    	const char *sn = def->GetName();
		if ((sn != NULL) && (strcmp(name, sn) == 0))
		    return def;
	    }
	}
    }
    return NULL;
}

int EVO_PatternDebug::
NumSetups() const
{
    return SetupObjs.LargestDefined() + 1;
}

EVD_SMSetupDef *EVO_PatternDebug::
GetSetup(int index)
{
    if ((index >= 0) && (index < SetupObjs.GetSize()))
    	return SetupObjs[index].dref();
    return NULL;
}

const EVD_SMSetupDef *EVO_PatternDebug::
GetSetup(int index) const
{
    if ((index >= 0) && (index < SetupObjs.GetSize()))
    	return SetupObjs[index].dref();
    return NULL;
}

EVD_ExecStatus *EVO_PatternDebug::
GetExecStatus()
{
    EVD_ExecStatus *ret = Exec.dref();
    if (ret == NULL) {
	ret = new(BASE_SHMINFO) EVD_ExecStatus();
	Exec = *ret;
	ret->SetParent(*this);
    }
    return ret;
}

const EVD_ExecStatus *EVO_PatternDebug::
GetExecStatus() const
{
    return const_cast<EVO_PatternDebug*>(this)->GetExecStatus();
}

volatile boolean *EVO_PatternDebug::
GetHaltFlag()
{
     return &HaltFlag;
}

boolean EVO_PatternDebug::
ObjectUpdateNeeded() const
{
    bool timingHasErrors = false;
    EVO_PatSetup* pat_setup = EV_CURTP->GetActivePatSetup();
    if (pat_setup) timingHasErrors = pat_setup->TimingResolverHasErrors();

    if (EV_CURTP->TestChangeFlags(EVG_PWT_CHANGE) || timingHasErrors)
	return TRUE;

    return FALSE;

}

EVD_HWWaveformData &EVO_PatternDebug::  
GetWFData ()
{
    return WFData;
}

const EVD_HWWaveformData &EVO_PatternDebug::  
GetWFData () const
{
    return WFData;
}

/* ***************************************************************************** */

const char *EVD_SetupColTypesToName(EVD_SetupColTypes type)
{
    switch(type) {
    	case EVD_ShowCount:	return "Count";
    	case EVD_ShowVector:	return "Vector";
    	case EVD_ShowEVOLine:	return "LineNo";
    	case EVD_ShowLabel:	return "Label";
    	case EVD_ShowPins:	return "Pins";
    	case EVD_ShowWFTRef:    return "WFTRef";
    	case EVD_ShowUInst:	return "MicroInstruction";//AA. //"uInst";
    	case EVD_ShowEvent:	return "Sync Refs";//AA. //"TriggerRef";
    	case EVD_ShowComment:	return "Comment";
    	case EVD_ShowPeriod:	return "Period";
    	case EVD_ShowPatName:	return "Pattern";
        case EVD_ShowCTime:     return "Time";
        case EVD_ShowPinRefs:   return "PinReferences";//AA. //"Pin Ref";
    	case EVD_MaxSetupType:
    	case EVD_NoColumnType:
	default:
	    break;
    }
    return "Unknown";
}

const char *EVD_SetupColTypesToAsciiName(EVD_SetupColTypes type)
{
    switch(type) {
    	case EVD_ShowCount:	return "__Count";
    	case EVD_ShowVector:	return "__Vector";
    	case EVD_ShowEVOLine:	return "__LineNo";
    	case EVD_ShowLabel:	return "__Label";
    	case EVD_ShowPins:	return "__Pins";
    	case EVD_ShowWFTRef:    return "__WFTRef";
    	case EVD_ShowUInst:	return "__MicroInstruction"; //AA.//"__uInst";
    	case EVD_ShowEvent:	return "__SyncRefs"; //AA. //"__TriggerRef";
    	case EVD_ShowComment:	return "__Comment";
    	case EVD_ShowPeriod:	return "__Period";
    	case EVD_ShowPatName:	return "__Pattern";
        case EVD_ShowCTime:     return "__Time";
        case EVD_ShowPinRefs:   return "__PinReferencs"; //AA. //"__PinRef";
    	case EVD_MaxSetupType:
    	case EVD_NoColumnType:
	default:
	    break;
    }
    return "Unknown";
}

char EVD_GetSetupAttributeName(EVD_SetupAttribute attr, boolean ASCII)
{
    switch(attr) {
    	case EVD_AttrFiltered:		return (ASCII ? ' ' : '!');
    	case EVD_AttrHidden:		return 'H';
    	case EVD_AttrTempHide:		return (ASCII ? ' ' : '^');
    	case EVD_AttrOnFail:		return 'F';
    	case EVD_AttrHasFail:		return (ASCII ? ' ' : '#');
    	case EVD_AttrBus:		return 'B';
    	case EVD_AttrNone:
    	case EVD_AttrGUI6:
    	case EVD_AttrGUI7:
    	case EVD_AttrGUI8:
    	case EVD_AttrGUI9:
    	case EVD_AttrGUI10:
    	case EVD_AttrGUI11:
	default:
	    break;
    }
    return ' ';
}

const char *EVD_SetupAttributeToName(EVD_SetupAttribute attr, boolean ASCII)
{
    char buff[64];
    memset(buff, char(0), sizeof(buff));
    int loc = 1;
    for (int ii = 1; ii <= EVD_AttrGUI11; ii <<= 1) {
	if (attr & ii) {
	    char CH = EVD_GetSetupAttributeName(EVD_SetupAttribute(ii), ASCII);
	    if (CH != ' ')
		buff[loc++] = CH;
	}
    }
    if (ASCII) {
	if (loc == 1)
	    return "";		/* Don't want anything if no bits are set in ASCII syntax */ 
    	buff[0] = '@';
        return EV_Buffer::Submit(buff);
    }
    buff[0] = '[';
    buff[loc] = ']';
    return EV_Buffer::Submit(buff);
}

const char *EVD_ExecStatCellName(EVD_ExecStatCell which)
{
    switch(which) {
    	case EVD_EX_NumFails:		return "NumberFails";
    	case EVD_EX_NumLoops:		return "NumberLoops";
    	case EVD_EX_RefSeg:		return "RefSegment";
    	case EVD_EX_IgnoreFail:		return "IgnoreCount";
    	case EVD_EX_StopCount:		return "StopCount";
    	case EVD_EX_PatternRow:		return "ThreadRow";
        case EVD_EX_EnableStartLabel:   return "StartEnableLabel";
        case EVD_EX_StartLabel:         return "StartLabel";
        case EVD_EX_ExecLimit:          return "ExecLimit";
        case EVD_EX_RunToEnd:           return "RunToEnd";
    	case EVD_EX_MaxExecStatCell:
	default:
	    break;
    }
    return "Unknown";
}

const char *EVD_ExecStatStrsName(EVD_ExecStatStrs which)
{
    switch(which) {
    	case EVD_ES_Segment:		return "Segment";
    	case EVD_ES_Count:		return "Count";
    	case EVD_ES_Location:		return "Location";
    	case EVD_ES_NFails:		return "Fails";
	case EVD_ES_MaxStatStrs:
	default:
	    break;
    }
    return "Unknown";
}

const char *
EVD_WaveformMergeTypeName (EVD_WaveformMergeType type)
{
    switch (type) {
	case EVD_MergeDefault:		return "Default";
	case EVD_MergeDriveCompare:	return "DriveCompare";
	case EVD_MergeDriveResponse:	return "DriveResponse";
	case EVD_MergeCompareResponse:	return "CompareResponse";
	case EVD_MergeAll:		return "All";
	case EVD_MergeNone:		return "None";
	case EVD_MergeLast:
	default:
	    break;
    }
    return "Unknown";
}

const char *
EVD_WaveformMergeTypeName (int index)
{
    if ((index >= 0) && (index < EVD_WaveformMergeTypeNum)) {
	return EVD_WaveformMergeTypeName ((EVD_WaveformMergeType) index);
    }
    return "Unknown";
}

const char *
EVD_WaveformScopeModeName (EVD_WaveformScopeMode mode)
{
    switch (mode) {
	case EVD_ScopeModeDefault:	return "Default";
	case EVD_ScopeModeResponse:	return "Response";
	case EVD_ScopeModeScope:	return "Scope";
	case EVD_ScopeModeLast:
	default:
	    break;
    }
    return "Unknown";
}

const char *
EVD_WaveformDisplayModeName (EVD_WaveformDisplayMode mode)
{
    switch (mode) {
	case EVD_DisplayWaveform:	return "Waveform";
	case EVD_DisplayAlias:		return "Alias";
	case EVD_DisplayWaveformAlias:	return "Waveform/Alias";
	case EVD_DisplayLast:
	default:
	    break;
    }
    return "Unknown";
}

const char *
EVD_WaveformDisplayModeName (int index)
{
    if ((index >= 0) && (index < EVD_WaveformDisplayModeNum)) {
	return EVD_WaveformDisplayModeName ((EVD_WaveformDisplayMode) index);
    }
    return "Unknown";
}

void EVD_SetupPinrec_t::
operator=(const EVD_SetupPinrec_t &other)
{
    memcpy(this, &other, sizeof(EVD_SetupPinrec_t));
}

void EVD_SetupPinrec_t::
Init()
{
    memset(this, char(0), sizeof(EVD_SetupPinrec_t));
    
	// Not assigning explicitly because GCC 4.3 and higher will
	// bark on larger integer implicitly converted to unsigned.
	unsigned32 uAllBits = 0xFFFFFFFF;
	BusBit = uAllBits;
    Pgid = (int32) EV_Pgid();
    ScopeLevel = 0xFFFF;
}

void EVD_SetupColumn_t::
operator=(const EVD_SetupColumn_t &other)
{
    Zap();
    if ((other.Type == EVD_ShowPins) && (other.PinDef != NULL))
	PinDef = new EVD_SetupPinDef(*other.PinDef);
    Type = other.Type;
    Seg = other.Seg;
    // Attribute = EVD_AttrNone; 	set by Zap ();
    ScrollPosition = other.ScrollPosition;
    Width = other.Width;
}

void EVD_SetupColumn_t::
FastCopy(const EVD_SetupColumn_t &other)
{
    memcpy(this, &other, sizeof(EVD_SetupColumn_t));
}

void EVD_SetupColumn_t::
Init()
{
    memset(this, char(0), sizeof(EVD_SetupColumn_t));
   	// Not assigning directly because GCC 4.3 and later will bark
   	// on larger integer implicitly converted to unsigned.	
	unsigned32 uAllBits = 0xFFFFFFFF; 
	Seg = uAllBits;
}

void EVD_SetupColumn_t::
Zap()
{
    if (PinDef != NULL) {
	if ((Attribute & EVD_AttrFiltered) == 0)
	    delete PinDef;
	PinDef = NULL;
    }
    memset(this, char(0), sizeof(EVD_SetupColumn_t));
    
   	// Not assigning directly because GCC 4.3 and later will bark
   	// on larger integer implicitly converted to unsigned.	
	unsigned32 uAllBits = 0xFFFFFFFF; 
	Seg = uAllBits;

}

void EVD_SetupColumn_t::
Init(const EVD_SMSetupColumn_t &obj)
{
    Type = obj.Type;
    Seg = obj.Seg;
    Attribute = obj.Attribute;
    ScrollPosition = obj.ScrollPosition;
    Width = obj.Width;
    PinDef = NULL;
}

void EVD_SMSetupColumn_t::
Init(const EVD_SetupColumn_t &obj)
{
    Type = obj.Type;
    Seg = obj.Seg;
    Width = obj.Width;
    Attribute = obj.Attribute;
    ScrollPosition = obj.ScrollPosition;
    Width = obj.Width;
    PinId = 0;
}

/* ***************************************************************************** */
/* EVD_ScopeLevels class */

EVD_ScopeLevels::
EVD_ScopeLevels () : Tag (NULL), Low (NULL), High (NULL)
{
}

EVD_ScopeLevels::
EVD_ScopeLevels (const EVD_ScopeLevels &other) : Tag (NULL), Low (NULL), High (NULL)
{
    *this = other;
}

EVD_ScopeLevels::
~EVD_ScopeLevels ()
{
    Zap ();
}

EVD_ScopeLevels &EVD_ScopeLevels::
operator= (const EVD_ScopeLevels &other)
{
    if (this==&other) return *this;
    SetTag (other.Tag);
    SetLow (other.Low);
    SetHigh (other.High);
    return *this;
}

void EVD_ScopeLevels::
Init (const EVD_SMScopeLevels &scope)
{
    const char *otherString = scope.Tag.dref ();
    SetTag (otherString);
    otherString = scope.Low.dref ();
    SetLow (otherString);
    otherString = scope.High.dref ();
    SetHigh (otherString);
}

void EVD_ScopeLevels::
Zap ()
{
    ZapTag ();
    ZapLow ();
    ZapHigh ();
}

const char *EVD_ScopeLevels::
GetTag () const
{
    return Tag;
}

void EVD_ScopeLevels::
SetTag (const char *string)
{
    ZapTag ();
    if (EVD_ValidString (string)) {
	int length = strlen (EV_NS(string)) + 1;
	if (length > 1) {
	    Tag = new char[length];
	    strncpy (Tag, EV_NS(string), length);
	}
    }
}

void EVD_ScopeLevels::
ZapTag ()
{
    if (Tag != NULL) {
	delete [] Tag;
	Tag = NULL;
    }
}

const char *EVD_ScopeLevels::
GetLow () const
{
    return Low;
}

void EVD_ScopeLevels::
SetLow (const char *string)
{
    ZapLow ();
    if (EVD_ValidString (string)) {
	int length = strlen (EV_NS(string)) + 1;
	if (length > 1) {
	    Low = new char[length];
	    strncpy (Low, EV_NS(string), length);
	}
    }
}

void EVD_ScopeLevels::
ZapLow ()
{
    if (Low != NULL) {
	delete [] Low;
	Low = NULL;
    }
}

const char *EVD_ScopeLevels::
GetHigh () const
{
    return High;
}

void EVD_ScopeLevels::
SetHigh (const char *string)
{
    ZapHigh ();
    if (EVD_ValidString (string)) {
	int length = strlen (EV_NS(string)) + 1;
	if (length > 1) {
	    High = new char[length];
	    strncpy (High, EV_NS(string), length);
	}
    }
}

void EVD_ScopeLevels::
ZapHigh ()
{
    if (High != NULL) {
	delete [] High;
	High = NULL;
    }
}

void EVD_ScopeLevels::
DebugDump(FILE *fp, int indent) const
{
    if (fp == NULL) {
	fp = stdout;
    }
    fprintf (fp, "%sTag = %s, Low = %s, High = %s\n", evInd(indent),
	    EV_NS(Tag), EV_NS(Low), EV_NS(High));
}

/* ***************************************************************************** */
/* EVD_ScopeLevelTable class */

const int EVD_ScopeLevelDataNumD = (sizeof (EVD_ScopeLevelData) / sizeof (double));

EVD_ScopeLevelTable::
EVD_ScopeLevelTable () : Levels (0, 8, 0)
{
}

EVD_ScopeLevelTable::
EVD_ScopeLevelTable (const EVD_ScopeLevelTable &other) : Levels (0, 8, 0)
{
    *this = other;
}

EVD_ScopeLevelTable::
~EVD_ScopeLevelTable ()
{
    Zap ();
}

EVD_ScopeLevelTable &EVD_ScopeLevelTable::
operator =(const EVD_ScopeLevelTable &other)
{
    Zap ();
    int size = other.NumLevels ();
    const EVD_ScopeLevels **otherlevels = other.GetLevelArray ();
    if ((otherlevels != NULL) && (size > 0)) {
	Levels.PreSize (size);
	EVD_ScopeLevels **levels = GetLevelArray ();
	for (int ii = 0; ii < size; ii++) {
	    if (otherlevels[ii] != NULL) {
		levels[ii] = new EVD_ScopeLevels (*otherlevels[ii]);
	    }
	}
    }
    return *this;
}

void EVD_ScopeLevelTable::
Init (const EVD_SMScopeLevelTable &table)
{
    Zap ();
    int size = table.Levels.LargestDefined () + 1;
    if (size > 0) {
	Levels.PreSize (size);
	EVD_ScopeLevels **levels = GetLevelArray ();
	for (int ii = 0; ii < size; ii++) {
	    const EVD_SMScopeLevels *otherlevels = table.Levels[ii].dref ();
	    if (otherlevels != NULL) {
		levels[ii] = new EVD_ScopeLevels ();
		if (levels[ii] != NULL) {
		    levels[ii]->Init (*otherlevels);
		}
	    }
	}
    }
}

void EVD_ScopeLevelTable::
Zap ()
{
    int size = NumLevels ();
    EVD_ScopeLevels **levels = GetLevelArray ();
    for (int ii = 0; ii < size; ii++) {
	if (levels[ii] != NULL) {
	    delete levels[ii];
	    levels[ii] = NULL;
	}
    }
}

int EVD_ScopeLevelTable::
NumLevels () const
{
    return Levels.LargestDefined () + 1;
}

EVD_ScopeLevels **EVD_ScopeLevelTable::
GetLevelArray ()
{
    return (EVD_ScopeLevels **)Levels.GetArray ();
}

const EVD_ScopeLevels **EVD_ScopeLevelTable::
GetLevelArray () const
{
    return (const EVD_ScopeLevels **)Levels.GetArray ();
}

EVD_ScopeLevels *EVD_ScopeLevelTable::
GetLevel (int index)
{
    EVD_ScopeLevels **levels = GetLevelArray ();
    if ((levels != NULL) && (index >= 0) && (index < NumLevels ())) {
	return levels[index];
    }
    return (EVD_ScopeLevels *)NULL;
}


int EVD_ScopeLevelTable::
AddLevel (const char *string)
{
    if (!EVD_ValidString (string) || (GetIndex (string) >= 0)) {
	return -1; /* name is invalid or already exists */
    }
    int index = NumLevels (); /* insert new level at end of array */
    if (index >= 0) {
	Levels.PreSize (index + 1);
	EVD_ScopeLevels **levels = GetLevelArray ();
	if (levels != NULL) {
	    levels[index] = new EVD_ScopeLevels ();
	    if (levels[index] != NULL) {
		levels[index]->SetTag (string);
		return index;
	    }
	}
    }
    return -1;
}

boolean EVD_ScopeLevelTable::
DeleteLevel (int index)
{
    if ((index >= 0) && (index < NumLevels ())) {
	EVD_ScopeLevels **levels = GetLevelArray ();
	if ((levels != NULL) && (levels[index] != NULL)) {
	    delete levels[index];
	    levels[index] = NULL;
	    Levels.Squeeze (index);
	    return TRUE;
	}
    }
    return FALSE;
}

int EVD_ScopeLevelTable::
GetIndex (const char *string) const
{
    if (!EVD_ValidString (string)) { 
	return -1; /* name is invalid */
    }
    int size = NumLevels ();
    if (size >= 0) {
	for (int ii = 0; ii < size; ii++) {
	    const EVD_ScopeLevels **levels = GetLevelArray ();
	    if (levels != NULL) {
		if (levels[ii] != NULL) {
		    const char *tag = levels[ii]->GetTag ();
		    if (EVD_ValidString (tag)) {
			if (strcmp (string, tag) == 0) {
			    return ii;
			}
		    }
		}
	    }
	}
    }
    return -1;
}

void EVD_ScopeLevelTable::
DebugDump(FILE *fp, int indent) const
{
    if (fp == NULL) {
	fp = stdout;
    }
    int num_levels = NumLevels ();
    fprintf (fp, "%sEVD_ScopeLevelTable: NumLevels = %d\n", evInd(indent), num_levels);
    const EVD_ScopeLevels **levels_array = GetLevelArray ();
    if (levels_array != NULL) {
	for (int ii = 0; ii < num_levels; ii++) {
	    fprintf (fp, "%sLevels Index = %d: ", evInd(indent+1), ii);
	    if (levels_array[ii] != NULL) {
		levels_array[ii]->DebugDump (fp, 0);
	    }
	    else {
		fprintf (fp, "NULL\n");
	    }
	}
    }
}

/* ***************************************************************************** */
/* EVD_SetupGlobal class */

EVD_SetupGlobal::
EVD_SetupGlobal () : Resolution (NULL), VoltageStep (NULL), Merge (EVD_MergeAll), Levels (), DMode (EVD_DisplayWaveform)
{
}

EVD_SetupGlobal::
EVD_SetupGlobal (const EVD_SetupGlobal &other) : Resolution (NULL), VoltageStep (NULL), Levels ()
{
    *this = other;
}

EVD_SetupGlobal::
~EVD_SetupGlobal ()
{
    Zap ();
}

EVD_SetupGlobal &EVD_SetupGlobal::
operator = (const EVD_SetupGlobal &other)
{
    if (this==&other) return *this;
    Zap ();
    SetResolution (other.Resolution);
    SetVoltageStep (other.VoltageStep);
    Merge = other.Merge;
    Levels = other.Levels;
    DMode = other.DMode;
    return *this;
}

void EVD_SetupGlobal::
Init (const EVD_SMSetupGlobal &global)
{
    Zap ();
    SetResolution (global.Resolution.dref ());
    SetVoltageStep (global.VoltageStep.dref ());
    Merge = global.Merge;
    Levels.Init (global.Levels);
    DMode = global.DMode;
}

void EVD_SetupGlobal::
Zap ()
{
    ZapResolution ();
    ZapVoltageStep ();
    Merge = EVD_MergeAll;
    Levels.Zap ();
    DMode = EVD_DisplayWaveform;
}

const char *EVD_SetupGlobal::
GetResolution () const
{
    return Resolution;
}

void EVD_SetupGlobal::
SetResolution (const char *string)
{
    ZapResolution ();
    if (EVD_ValidString (string)) {
	int length = strlen (string) + 1;
	if (length > 1) {
	    Resolution = new char[length];
	    strncpy (Resolution, string, length);
	}
    }
}

void EVD_SetupGlobal::
ZapResolution ()
{
    if (Resolution != NULL) {
	delete [] Resolution;
	Resolution = NULL;
    }
}

const char *EVD_SetupGlobal::
GetVoltageStep () const
{
    return VoltageStep;
}

void EVD_SetupGlobal::
SetVoltageStep (const char *string)
{
    ZapVoltageStep ();
    if (EVD_ValidString (string)) {
	int length = strlen (string) + 1;
	if (length > 1) {
	    VoltageStep = new char[length];
	    strncpy (VoltageStep, string, length);
	}
    }
}

void EVD_SetupGlobal::
ZapVoltageStep ()
{
    if (VoltageStep != NULL) {
	delete [] VoltageStep;
	VoltageStep = NULL;
    }
}

void EVD_SetupGlobal::
SetMerge (EVD_WaveformMergeType merge)
{
    if ((merge > EVD_MergeDefault) && (merge < EVD_MergeLast)) {
	/* Do not allow EVD_MergeDefault in the global Merge field */
	Merge = merge;
    }
}

EVD_WaveformMergeType EVD_SetupGlobal::
GetMerge () const
{
    return Merge;
}

void EVD_SetupGlobal::
SetDMode (EVD_WaveformDisplayMode mode)
{
    DMode = mode;
}

EVD_WaveformDisplayMode EVD_SetupGlobal::
GetDMode () const
{
    return DMode;
}

EVD_ScopeLevelTable &EVD_SetupGlobal::
GetLevels ()
{
    return Levels;
}

const EVD_ScopeLevelTable &EVD_SetupGlobal::
GetLevels () const
{
    return Levels;
}

void EVD_SetupGlobal::
DebugDump(FILE *fp, int indent) const
{
    if (fp == NULL) {
	fp = stdout;
    }
    fprintf (fp, "%sEVD_SetupGlobal: 0x%tX\n", evInd(indent), (uintptr_t)this); // 32_to_64_porting
    indent++;
    fprintf (fp, "%sResolution = %s, VoltageStep = %s, Merge = %s, DMode = %s\n", evInd(indent),
	    EV_NS(Resolution), EV_NS(VoltageStep), EV_NS(EVD_WaveformMergeTypeName (Merge)),
	    EV_NS(EVD_WaveformDisplayModeName (DMode)));
    Levels.DebugDump (fp, indent);
}

/* ***************************************************************************** */
/* EVD_StreamPtrArray class */

EVD_StreamPtrArray::
EVD_StreamPtrArray () : Ptrs (0, 8, 0)
{
}

EVD_StreamPtrArray::
EVD_StreamPtrArray (const EVD_StreamPtrArray &other) : Ptrs (other.Ptrs)
{
}

/* Do not delete the streams being pointed to */
EVD_StreamPtrArray::
~EVD_StreamPtrArray ()
{
}

EVD_StreamPtrArray &EVD_StreamPtrArray::
operator= (const EVD_StreamPtrArray &other)
{
    Zap ();
    int other_size = other.NumStreams ();
    PreSize (other_size);
    EVD_BaseStream **this_stream_array = GetStreams ();
    const EVD_BaseStream **other_stream_array = other.GetStreams ();
    if ((this_stream_array != NULL) && (other_stream_array != NULL)) {
	memcpy (this_stream_array, other_stream_array, sizeof (EVD_BaseStream *) * other_size);
    }
    return *this;
}

EVD_BaseStream *EVD_StreamPtrArray::
operator[] (int index)
{
    if ((index >= 0) && (index < NumStreams ())) {
	EVD_BaseStream **this_stream_array = GetStreams ();
	if (this_stream_array != NULL) {
	    return this_stream_array[index];
	}
    }
    return (EVD_BaseStream *)NULL;
}

const EVD_BaseStream *EVD_StreamPtrArray::
operator[] (int index) const
{
    if ((index >= 0) && (index < NumStreams ())) {
	const EVD_BaseStream **this_stream_array = GetStreams ();
	if (this_stream_array != NULL) {
	    return this_stream_array[index];
	}
    }
    return (const EVD_BaseStream *)NULL;
}

void EVD_StreamPtrArray::
Zap ()
{
    Ptrs.Zap (); /* Set all pointers to NULL */
}

void EVD_StreamPtrArray::
PreSize (int num_streams)
{
    Ptrs.PreSize (num_streams);
}

void EVD_StreamPtrArray::
AddStream (const EVD_BaseStream *stream)
{
    if (stream != NULL) {
	int index = NumStreams ();
	PreSize (index+1);
	EVD_BaseStream **stream_array = GetStreams ();
	if (stream_array != NULL) {
	    stream_array[index] = (EVD_BaseStream *)stream;
	}
    }
}

int EVD_StreamPtrArray::
NumStreams () const
{
    return Ptrs.LargestDefined () + 1;
}

EVD_BaseStream **EVD_StreamPtrArray::
GetStreams ()
{
    return (EVD_BaseStream **)Ptrs.GetArray ();
}

const EVD_BaseStream **EVD_StreamPtrArray::
GetStreams () const
{
    return (const EVD_BaseStream **)Ptrs.GetArray ();
}

const EVD_BaseStream **EVD_StreamPtrArray::
GetStreamsConst () const
{
    return (const EVD_BaseStream **)Ptrs.GetArray ();
}

/* ***************************************************************************** */
/* EVD_StreamMapEntry class */

EVD_StreamMapEntry::
EVD_StreamMapEntry () : Type (EVD_MaxStreamType), Pin (-1), Pgid(), MuxPin (-1), Group (-1),
			Handle (EVD_NullStreamHandle), Flag (EVD_SMFlagNone), ScopeLevelIndex (-1)
{
}

EVD_StreamMapEntry::
EVD_StreamMapEntry (const EVD_StreamMapEntry &other) : Type (other.Type), Pin (other.Pin), Pgid(other.Pgid), MuxPin (other.MuxPin),
			Group (other.Group), Handle (other.Handle), Flag (other.Flag), ScopeLevelIndex (other.ScopeLevelIndex)
{
}

EVD_StreamMapEntry::
~EVD_StreamMapEntry ()
{
    Zap ();
}

EVD_StreamMapEntry &EVD_StreamMapEntry::
operator= (const EVD_StreamMapEntry &other)
{
    Type = other.Type;
    Pin = other.Pin;
    Pgid = other.Pgid;
    MuxPin = other.MuxPin;
    Group = other.Group;
    Handle = other.Handle;
    Flag = other.Flag;
    ScopeLevelIndex = other.ScopeLevelIndex;
    return *this;
}

void EVD_StreamMapEntry::
Zap ()
{
    Type = EVD_MaxStreamType;
    Pin = -1;
    Pgid = -1;
    MuxPin = -1;
    Group = EVD_DefaultStreamGroup;
    Handle = EVD_NullStreamHandle;
    Flag = EVD_SMFlagNone;
    ScopeLevelIndex = -1;
}

EVD_StreamType EVD_StreamMapEntry::
GetType () const
{
    return Type;
}

void EVD_StreamMapEntry::
SetType (EVD_StreamType type)
{
    Type = type;
}


EV_Pgid EVD_StreamMapEntry::
GetPgid () const
{
  return (EV_Pgid)Pgid;
}


boolean EVD_StreamMapEntry::
SetPgid (EV_Pgid pgid)
{
	Pgid = (int)pgid;
	return TRUE;
}

int32 EVD_StreamMapEntry::
GetChannel () const
{
    if ((Type == EVD_ResponseStreamType) || (Type == EVD_ScopeStreamType)) {
	return Pin;
    }
    return -1;
}

boolean EVD_StreamMapEntry::
SetChannel (int32 channel)
{
    if ((Type == EVD_ResponseStreamType) || (Type == EVD_ScopeStreamType)) {
	Pin = channel;
	return TRUE;
    }
    return FALSE;
}

EV_Pgid EVD_StreamMapEntry::
GetMuxPin () const
{
    if (CheckAnyFlag (EVD_SMFlagAnyMux)) {
	return (EV_Pgid)MuxPin;
    }
    return EV_Pgid::NIL;
}

boolean EVD_StreamMapEntry::
SetMuxPin (EV_Pgid pgid)
{
    if (CheckAnyFlag (EVD_SMFlagAnyMux)) {
	MuxPin = (int)pgid;
	return TRUE;
    }
    return FALSE;
}

int32 EVD_StreamMapEntry::
GetGroup () const
{
    return Group;
}

void EVD_StreamMapEntry::
SetGroup (int32 group)
{
    Group = group;
}

EVD_StreamHandle EVD_StreamMapEntry::
GetHandle () const
{
    return Handle;
}

void EVD_StreamMapEntry::
SetHandle (EVD_StreamHandle handle)
{
    Handle = handle;
}

boolean EVD_StreamMapEntry::
CheckFlag (EVD_StreamMapFlag flag) const
{
    return (boolean)((Flag & flag) == flag); // make sure all bits in flag are set
}

boolean EVD_StreamMapEntry::
CheckAnyFlag (EVD_StreamMapFlag flag) const
{
    return (boolean)(Flag & flag); // check if any bits in flag are set
}

void EVD_StreamMapEntry::
SetFlag (EVD_StreamMapFlag flag)
{
    Flag = (EVD_StreamMapFlag)(Flag | flag);
}

void EVD_StreamMapEntry::
ClearFlag (EVD_StreamMapFlag flag)
{
    Flag = (EVD_StreamMapFlag)(Flag & ~flag);
}

int32 EVD_StreamMapEntry::
GetScopeLevelIndex () const
{
    return ScopeLevelIndex;
}

void EVD_StreamMapEntry::
SetScopeLevelIndex (int32 index)
{
    ScopeLevelIndex = index;
}

/* ***************************************************************************** */
/* EVD_StreamMap class */

EVD_StreamMap::
EVD_StreamMap () : Map (-1, 256, 0, 8, 0)
{
}

EVD_StreamMap::
EVD_StreamMap (const EVD_StreamMap &other) : Map (other.Map)
{
}

EVD_StreamMap::
~EVD_StreamMap ()
{
}

EVD_StreamMap &EVD_StreamMap::
operator= (const EVD_StreamMap &other)
{
    Zap ();
    int other_pins = other.NumPins ();
    PreSize (other_pins);
    for (int pin = 0; pin < other_pins; pin++) {
	const EVD_StreamMapEntry *other_entries_array = other.GetEntries (pin);
	if (other_entries_array != NULL) {
	    int other_num_entries = other.NumEntries (pin);
	    PreSizePin (pin, other_num_entries);
	    EVD_StreamMapEntry *entries_array = GetEntries (pin);
	    if (entries_array) {
		for (int entry = 0; entry < other_num_entries; entry++) {
		    entries_array[entry] = other_entries_array[entry];
		}
	    }
	}
    }
    return *this;
}

void EVD_StreamMap::
Zap ()
{
    int num_pins = NumPins ();
    for (int ii = 0; ii < num_pins; ii++) {
	VIntArray &array = Map[ii];
	array.Zap ();
    }
}

void EVD_StreamMap::
ClearStatusFlags ()
{
    /* only clear the Done and Error flags because these are temporary (per execution) */
    int num_pins = NumPins ();
    for (int pin = 0; pin < num_pins; pin++) {
	EVD_StreamMapEntry *entries_array = GetEntries (pin);
	if (entries_array != NULL) {
	    int num_entries = NumEntries (pin);
	    for (int ii = 0; ii < num_entries; ii++) {
		entries_array[ii].ClearFlag (EVD_SMFlagDoneOrError);
		entries_array[ii].SetHandle (EVD_NullStreamHandle);
	    }
	}
    }
}

void EVD_StreamMap::
PreSize (int num_pins)
{
    Map.PreSize (num_pins, 0);
}

void EVD_StreamMap::
PreSizePin (int pin, int num_entries)
{
    if ((pin >= 0) && (pin < NumPins ())) {
	VIntArray &array = Map[pin];
	array.PreSize (num_entries * EVD_StreamMapEntrySize);
    }
}

int EVD_StreamMap::
NumPins () const
{
    return Map.LargestDefined () + 1;
}

int EVD_StreamMap::
NumEntries (int pin) const
{
    if ((pin >= 0) && (pin < NumPins ())) {
	int size = Map.LargestDefined (pin);
	if (size != -1) {
	    size /= EVD_StreamMapEntrySize;
	    return size + 1;
	}
    }
    return -1;
}

EVD_StreamMapEntry *EVD_StreamMap::
GetEntries (int pin)
{
    if ((pin >= 0) && (pin < NumPins ())) {
	VIntArray &array = Map[pin];
	return (EVD_StreamMapEntry *)array.GetArray ();
    }
    return (EVD_StreamMapEntry *)NULL;
}

const EVD_StreamMapEntry *EVD_StreamMap::
GetEntries (int pin) const
{
    if ((pin >= 0) && (pin < NumPins ())) {
	const VIntArray &array = Map[pin];
	return (const EVD_StreamMapEntry *)array.GetArray ();
    }
    return (const EVD_StreamMapEntry *)NULL;
}

/* ***************************************************************************** */
/* EVD_SetupCache class */

EVD_SetupCache::
EVD_SetupCache () : Resolution (NULL), VoltageStep (NULL), LevelsTable ()
{
}

EVD_SetupCache::
EVD_SetupCache (const EVD_SetupCache &other) : Resolution (NULL), VoltageStep (NULL), LevelsTable (other.LevelsTable)
{
    SetResolution (other.Resolution);
    SetVoltageStep (other.VoltageStep);
}

EVD_SetupCache &EVD_SetupCache::
operator= (const EVD_SetupCache &other)
{
    if (this==&other) return *this;
    Zap ();
    SetResolution (other.Resolution);
    SetVoltageStep (other.VoltageStep);
    LevelsTable = other.LevelsTable;
    return *this;
}

EVD_SetupCache::
~EVD_SetupCache ()
{
    Zap ();
}

void EVD_SetupCache::
Zap ()
{
    ZapResolution ();
    ZapVoltageStep ();
    LevelsTable.Zap ();
}

void EVD_SetupCache::
ZapResolution ()
{
    if (Resolution != NULL) {
	delete [] Resolution;
	Resolution = NULL;
    }
}

char *EVD_SetupCache::
GetResolution ()
{
    return Resolution;
}

void EVD_SetupCache::
SetResolution (const char *string)
{
    ZapResolution ();
    if (EVD_ValidString (string)) {
	int length = strlen (string) + 1;
	if (length > 1) {
	    Resolution = new char[length];
	    strncpy (Resolution, string, length);
	}
    }
}

void EVD_SetupCache::
ZapVoltageStep ()
{
    if (VoltageStep != NULL) {
	delete [] VoltageStep;
	VoltageStep = NULL;
    }
}

char *EVD_SetupCache::
GetVoltageStep ()
{
    return VoltageStep;
}

void EVD_SetupCache::
SetVoltageStep (const char *string)
{
    ZapVoltageStep ();
    if (EVD_ValidString (string)) {
	int length = strlen (string) + 1;
	if (length > 1) {
	    VoltageStep = new char[length];
	    strncpy (VoltageStep, string, length);
	}
    }
}

void EVD_SetupCache::
InitLevelsTable (const EVD_ScopeLevelTable &table)
{
    LevelsTable = table;
}

const EVD_ScopeLevelTable &EVD_SetupCache::
GetLevelsTable () const
{
    return LevelsTable;
}

/* ***************************************************************************** */
/* EVD_SetupPinDef class */

EVD_SetupPinDef::
EVD_SetupPinDef() : NPins(0), NVPins(0), Pins(BASE_SHMINFO,0, EVD_SetupPinrecSize*64), 
			VPins(BASE_SHMINFO,0, EVD_SetupPinrecSize), BusNames(),
			Scope (FALSE), Merge (EVD_MergeDefault), ScopeLevel (0)
{
    BusNames.AddName("evNOBus");	/* allocate position zero */
}

EVD_SetupPinDef::
EVD_SetupPinDef(const EVD_SetupPinDef &other) : NPins(other.NPins), NVPins(0),
			Pins(other.Pins), VPins(0, EVD_SetupPinrecSize), BusNames(other.BusNames),
			Scope (other.Scope), Merge (other.Merge), ScopeLevel (other.ScopeLevel)
{
}

EVD_SetupPinDef::
~EVD_SetupPinDef()
{
}

EVD_SetupPinDef &EVD_SetupPinDef::
operator=(const EVD_SetupPinDef &other)
{
    NPins = other.NPins;
    Pins = other.Pins;
    BusNames = other.BusNames;
    Scope = other.Scope;
    Merge = other.Merge;
    ScopeLevel = other.ScopeLevel;
    return *this;
}

int EVD_SetupPinDef::
NumPins(boolean filtered) const
{
    if (filtered)
    	return NVPins;
    return NPins;
}

int EVD_SetupPinDef::
NumColumns() const
{
    EVD_SetupPinrec_t *VRec = (EVD_SetupPinrec_t *)VPins.GetArray();
    int ncols = 0;
    for (int ii = 0; ii < NVPins; ii++) {
	if ((VRec[ii].BusNum > 0) && (VRec[ii].Attribute & EVD_AttrBus)) {
	    int zz = 0, nwords = 1;
	    int last_word = VRec[ii].BusWord;
	    for (zz = ii+1; zz < NVPins; zz++) {
		if (VRec[ii].BusNum != VRec[zz].BusNum)
		    break;
		if (VRec[ii].BusWord != last_word) {
		    nwords++;
		    last_word = VRec[ii].BusWord;
		}
// niraj
// 		if (VRec[zz].BusWord != last_word) {
// 		    nwords++;
// 		    last_word = VRec[zz].BusWord;
// 		}
	    }
	    ncols += nwords;
	    ii = zz - 1;
	}
	else
	    ncols++;
	if (VRec[ii].PreceedingSpace)
	    ncols++;
    }
    return ncols;
}

EVD_SetupPinrec_t *EVD_SetupPinDef::
GetPins(boolean filtered)
{
    if (filtered)
    	return (EVD_SetupPinrec_t *)VPins.GetArray();
    return (EVD_SetupPinrec_t *)Pins.GetArray();
}

const EVD_SetupPinrec_t *EVD_SetupPinDef::
GetPins(boolean filtered) const
{
    if (filtered)
    	return (const EVD_SetupPinrec_t *)VPins.GetArray();
    return (const EVD_SetupPinrec_t *)Pins.GetArray();
}

int EVD_SetupPinDef::
InsertPin(const EV_Pgid &pin, int pos)
{
	if (pin.GetPinType() == NULL_PIN)
		return -1;
    Pins.PreSize(NPins * EVD_SetupPinrecSize);
    EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
    int real_pos = NPins;
    if ((pos >= 0) && (pos < NPins)) {
	real_pos = pos;
	for (int ii = NPins; ii > pos; ii--)
	   Rec[ii] = Rec[ii - 1]; 
    }
    Rec[real_pos].Init();
    Rec[real_pos].Pgid = (int32) pin;
    NPins++;
    return real_pos;
}

int EVD_SetupPinDef::
MovePin(int from, int to)
{
    if ((from >= 0) && (from < NPins) && (to >= 0)) {
	int real_to = (to < NPins) ? to : NPins;
    	EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
    	if (from < real_to) {
	    real_to--;
	    EVD_SetupPinrec_t temp = Rec[from];
	    for (int ii = from; ii < real_to; ii++)
		Rec[ii] = Rec[ii + 1];
	    Rec[real_to] = temp;
	    if (temp.BusNum != 0) {
		ReorderBusBits (temp.BusNum);
	    }
	    return real_to;
	}
	if (real_to < from) {
	    EVD_SetupPinrec_t temp = Rec[from];
	    for (int ii = from; ii > real_to; ii--)
		Rec[ii] = Rec[ii - 1];
	    Rec[real_to] = temp;
	    if (temp.BusNum != 0) {
		ReorderBusBits (temp.BusNum);
	    }
	    return real_to;
	}
    }
    return -1;
}

int EVD_SetupPinDef::
DeletePin(int pos)
{
    if ((pos >= 0) && (pos < NPins)) {
	EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
	int ii = 0;
	if (Rec[pos].BusNum > 0) {			/* part of a bus, clear it out of the bus */
	   int nbits = 0;
	   for (ii = 0; ii < NPins; ii++) {
		if ((ii != pos) && (Rec[ii].BusNum == Rec[pos].BusNum)) {
		    nbits++;
		    if (Rec[ii].BusBit > Rec[pos].BusBit) {
			Rec[ii].BusBit--;
			Rec[ii].BusWord = (Rec[ii].BusBit >> 2);
		    }
		}
	   }
	   if (nbits < 1)
		DeleteBus(Rec[ii].BusNum);
	}
	for (ii = pos+1; ii < NPins; ii++)
	    Rec[ii-1] = Rec[ii];
	NPins--;
	Rec[NPins].Init();
	return pos;
    }
    return -1;
}

int EVD_SetupPinDef::
NumBusses() const
{
    return BusNames.NumNames() - 1;	/* First name was system allocated */
}

int EVD_SetupPinDef::
NumBusPins(int bus_num) const
{
    int nbits = 0;
    const EVD_SetupPinrec_t *Rec = (const EVD_SetupPinrec_t *)Pins.GetArray();
    for (int ii = 0; ii < NPins; ii++)
	if (Rec[ii].BusNum == bus_num)
	    nbits++;
    return nbits;
}

const char *EVD_SetupPinDef::
BusName(int bus_num) const
{
    return BusNames.GetName(bus_num);
}

int EVD_SetupPinDef::
FindBus(const char *name) const
{
    if ((name != NULL) && (strlen(name) > 0))
    	return BusNames.FindName(name);
    return -1;
}

int EVD_SetupPinDef::
AllocateBus(const char *name)
{
    if ((name != NULL) && (strlen(name) > 0)) {
	int loc = BusNames.FindName(name);
	if (loc < 0)
	    loc = BusNames.AddName(name);
	return loc;
    }
    return -1;
}

int EVD_SetupPinDef::
DeleteBus(int bus_num)
{
    if (bus_num > 0) {
	EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
    	
	unsigned32 uAllBits = 0xFFFFFFFF;
	for (int ii = 0; ii < NPins; ii++) {
	    if (Rec[ii].BusNum == bus_num) {
	    	Rec[ii].BusNum = 0;
	    	Rec[ii].BusBit = uAllBits;
	    	Rec[ii].BusWord = 0;
	    	Rec[ii].ResetBit(EVD_AttrBus);
	    }
    	}
    	const char *name = BusNames.GetName(bus_num);
    	if ((name != NULL) && (strlen(name) > 0)) {
    	    BusNames.DeleteName(bus_num);
	    return bus_num;
	}
    }
    return -1;
}

int EVD_SetupPinDef::
ReorderBusBits(int bus_num)
{
    if (bus_num > 0) {
	EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
	int bit = 0;
    	for (int ii = NPins - 1; ii >= 0; ii--) {
	    if (Rec[ii].BusNum == bus_num) {
	    	Rec[ii].BusBit = bit;
	    	Rec[ii].BusWord = (bit >> 2);
		bit++;
	    }
    	}
	return bit;
    }
    return -1;
}

int EVD_SetupPinDef::
RenameBus(int bus_num, const char *name)
{
    if ((bus_num > 0) && (name != NULL) && (strlen(name) > 0)) {
	BusNames.Rename(bus_num, name);
	return bus_num;
    }
    return -1;
}

int EVD_SetupPinDef::
InsertBusPin(int &pin_index, int bus_num, int bit_num)
{
    EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
    if ((pin_index >= 0) && (pin_index < NPins) && (bus_num > 0) && (bus_num != Rec[pin_index].BusNum)) {
	if (Rec[pin_index].BusNum > 0) {
	    int new_pin_index = RemoveBusPin(pin_index);		/* Can't be in two busses at once */
	    if (new_pin_index != -1)
		pin_index = new_pin_index;
	}
	int st_loc = -1, end_loc = -1;
	int ii = 0;
	int nbits = 0;
	for (ii = 0; ii < NPins; ii++) {
	    if (Rec[ii].BusNum == bus_num) {
		if (st_loc < 0)
		    st_loc = ii;
		end_loc = ii;
		nbits++;
	    }
	}
	if (st_loc >= 0) {			/* existing pins on this bus */
	    if (end_loc < 0)
	    	end_loc = NPins-1;
	    int act_bit = (bit_num < nbits) ? bit_num : nbits;
						/* find position of bit for move */
	    int new_index = end_loc + 1;
	    for (ii = st_loc; ii <= end_loc; ii++) {
		if (Rec[ii].BusNum == bus_num) {
		    if (Rec[ii].BusBit < act_bit) {
			new_index = ii;
			break;
		    }
		}
	    }
						/* open up bit numbers for new bit if needed */
	    for (ii = st_loc; ii <= end_loc; ii++) {
		if ((Rec[ii].BusNum == bus_num) && (Rec[ii].BusBit >= act_bit)) {
		    Rec[ii].BusBit++;
		    Rec[ii].BusWord = (Rec[ii].BusBit >> 2);
		}
	    }
						/* assign this bit it's attributes to match bus */
	    Rec[pin_index].Attribute = Rec[st_loc].Attribute;
	    int modified_new_index = MovePin(pin_index, new_index);	/* Put the pin where it belongs */
	    if ((modified_new_index != -1) && (new_index != modified_new_index)) {
		new_index = modified_new_index;
	    }
						/* assign this bit it's bus settings */
	    Rec[new_index].BusNum = bus_num;
	    Rec[new_index].BusBit = act_bit;
	    Rec[new_index].BusWord = (act_bit >> 2);
	    return act_bit;	
	}
						/* first pin on bus */
	Rec[pin_index].BusNum = bus_num;
	Rec[pin_index].BusBit = 0;
 	Rec[pin_index].BusWord = 0;
	return 0;
    }
    return -1;
}

int EVD_SetupPinDef::
RemoveBusPin(int pin_index)
{
    EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
    if (Rec[pin_index].BusNum > 0) {

	unsigned32 uAllBits = 0xFFFFFFFF;
	int bit = Rec[pin_index].BusBit;
	int bus = Rec[pin_index].BusNum;
	Rec[pin_index].BusBit = uAllBits;
// niraj
//  	Rec[pin_index].BusWord = 0;
	Rec[pin_index].BusNum = 0;
	Rec[pin_index].ResetBit(EVD_AttrBus);
	int new_pos = pin_index;
	for (int ii = 0; ii < NPins; ii++) {
	    if (Rec[ii].BusNum == bus) {
		new_pos = ii + 1;
		if (Rec[ii].BusBit > bit) {
		    Rec[ii].BusBit--;
// niraj
// 		    Rec[ii].BusWord = (Rec[ii].BusBit >> 2);
		}
	    }
	}
	if (new_pos != pin_index) {		/* should put pin just beyond bus */
	    int modified_new_pos = MovePin(pin_index, new_pos);
	    if ((modified_new_pos != -1) && (new_pos != modified_new_pos)) {
		new_pos = modified_new_pos;
	    }
	}
	return new_pos;
    }
    return -1;
}

void EVD_SetupPinDef::
SetBusBits(int pin_index, int bits)
{
    if ((pin_index >= 0) && (pin_index < NPins)) {
    	EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
	if (Rec[pin_index].BusNum > 0) {
	    for (int ii = 0; ii < NPins; ii++) {
		if (Rec[ii].BusNum == Rec[pin_index].BusNum)
		    Rec[ii].SetBit(bits);
	    }
	}
	else
	    Rec[pin_index].SetBit(bits);
    }
}

void EVD_SetupPinDef::
ResetBusBits(int pin_index, int bits)
{
    if ((pin_index >= 0) && (pin_index < NPins)) {
    	EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
	if (Rec[pin_index].BusNum > 0) {
	    for (int ii = 0; ii < NPins; ii++) {
		if (Rec[ii].BusNum == Rec[pin_index].BusNum)
		    Rec[ii].ResetBit(bits);
	    }
	}
	else
	    Rec[pin_index].ResetBit(bits);
    }
}

int EVD_SetupPinDef::
MarkError(const EVD_FailData &FailRec)
{
    int ret = 0;
    const int *flags = FailRec.GetPinUsedFlags();
    EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
    int last_bus = -1;
    for (int ii = 0; ii < NPins; ii++) {
	if ((Rec[ii].BusNum > 0) && (Rec[ii].BusNum != last_bus) && (Rec[ii].Attribute & EVD_AttrBus)) {
	    last_bus = Rec[ii].BusNum;
	    int end = ii;
	    boolean has_fail = FALSE;
	    int zz = 0;
	    for (zz = ii; zz < NPins; zz++) {
		if (Rec[zz].BusNum != last_bus)
		    break;
		Rec[zz].ResetBit(EVD_AttrHasFail);
	    	if (flags[Rec[ii].Pgid >> 5] & (1 << (Rec[ii].Pgid & 0x1F)))
		    has_fail = TRUE;
		end = zz;
	    }
	    if (has_fail) {
		for (zz = ii; zz <= end; zz++) {
		    Rec[zz].SetBit(EVD_AttrHasFail);
		    ret++;
		}
	    }
	    ii = end;
	}
	else {
	    Rec[ii].ResetBit(EVD_AttrHasFail);
	    if (flags[Rec[ii].Pgid >> 5] & (1 << (Rec[ii].Pgid & 0x1F))) {
	    	Rec[ii].SetBit(EVD_AttrHasFail);
	    	ret++;
	    }
	}
    }
    return ret;
}

		/* run through and copy all visable cells into the VPins array. The
		   order of precedence is:
	Hidden:			Will not display no matter what.
	TempHidden		Will not display no matter what.
	OnFail:			Will not display unless HasFail bit is set. */

int EVD_SetupPinDef::
ProcessFilter()
{
    NVPins = 0;
    char *flags = (char *)alloca(NPins+1);
    memset(flags, char(0), NPins+1);
    EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
    int ii = 0;
    for (ii = 0; ii < NPins; ii++) {
	if ((Rec[ii].Attribute & (EVD_AttrHidden | EVD_AttrTempHide)) == 0) {
	    if (((Rec[ii].Attribute & EVD_AttrOnFail) == 0) || (Rec[ii].Attribute & EVD_AttrHasFail)) {
		NVPins++;
		flags[ii] = 1;
	    }
	}
    }
    if (NVPins > 0) {
	VPins.PreSize(NVPins*EVD_SetupPinrecSize);
	int cnt = 0;
	EVD_SetupPinrec_t *VRec = (EVD_SetupPinrec_t *)VPins.GetArray();
	for (ii = 0; ii < NPins; ii++) {
	    if (flags[ii]) {
	    	VRec[cnt] = Rec[ii];
	    	VRec[cnt++].SetBit(EVD_AttrFiltered);
	    }
	}
    }
    return NVPins;
}

boolean EVD_SetupPinDef::
GetScope () const
{
    return Scope;
}

EVD_WaveformScopeMode EVD_SetupPinDef::
GetPinScopeMode (int pin_index, boolean allow_default, boolean filtered) const
{
    EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)NULL;
    if (filtered) {
	if ((pin_index >= 0) && (pin_index < NVPins)) {
	    Rec = (EVD_SetupPinrec_t *)VPins.GetArray();
	}
    }
    else {
	if ((pin_index >= 0) && (pin_index < NPins)) {
	    Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
	}
    }
    if (Rec != NULL) {
	if ((Rec[pin_index].Scope >= EVD_ScopeModeDefault) && (Rec[pin_index].Scope < EVD_ScopeModeLast)) {
	    if (allow_default || (Rec[pin_index].Scope != EVD_ScopeModeDefault)) {
		return Rec[pin_index].Scope;
	    }
	    else if (Scope) {
		return EVD_ScopeModeScope;
	    }
	    else {
		return EVD_ScopeModeResponse;
	    }
	}
    }
    if (allow_default) {
	return EVD_ScopeModeDefault; /* Caller said Default as a return value is ok */
    }
    return EVD_ScopeModeResponse; /* Default is Response */
}

void EVD_SetupPinDef::
SetPinScopeMode (int pin_index, EVD_WaveformScopeMode mode)
{
    if ((pin_index >= 0) && (pin_index < NPins)) {
    	EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
	if (Rec != NULL) {
	    Rec[pin_index].Scope = mode;
	}
    }
}

EVD_WaveformMergeType EVD_SetupPinDef::
GetMerge () const
{
    return Merge;
}

int32 EVD_SetupPinDef::
GetScopeLevel () const
{
    return ScopeLevel;
}

/* When a Level is deleted from the LevelsTable all the locations that
 * indexthe table by integer must be updated or they will point to the
 * wrong level.  DeletePinLevel updates the per segment default, ScopeLevel
 * and the per pin ScopeLevel based on the deleted index passed in.
 */
void EVD_SetupPinDef::
DeletePinLevel (int index)
{
    if (ScopeLevel > index) {
	ScopeLevel--;
    }
    else if (ScopeLevel == index) {
	ScopeLevel = 0;
    }
    EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
    if (Rec != NULL) {
	for (int ii = 0; ii < NPins; ii++) {
	    if ((short)Rec[ii].ScopeLevel > (short)index) {
		Rec[ii].ScopeLevel--;
	    }
	    else if ((short)Rec[ii].ScopeLevel == (short)index) {
		Rec[ii].ScopeLevel = -1;
	    }
	}
    }
    Rec = (EVD_SetupPinrec_t *)VPins.GetArray();
    if (Rec != NULL) {
	for (int ii = 0; ii < NVPins; ii++) {
	    if ((short)Rec[ii].ScopeLevel > (short)index) {
		Rec[ii].ScopeLevel--;
	    }
	    else if ((short)Rec[ii].ScopeLevel == (short)index) {
		Rec[ii].ScopeLevel = -1;
	    }
	}
    }
}

void EVD_SetupPinDef::
SetPinScopeLevel (int pin_index, int32 level)
{
    if ((pin_index >= 0) && (pin_index < NPins)) {
    	EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
	if (Rec != NULL) {
	    Rec[pin_index].ScopeLevel = level;
	}
    }
}

void EVD_SetupPinDef::
Zap()
{
    NPins = 0;
    NVPins = 0;
    Pins.Zap();
    VPins.Zap();
    BusNames.Zap();
    BusNames.AddName("evNOBus");	/* allocate position zero */
    Scope = FALSE;
    Merge = EVD_MergeDefault;
    ScopeLevel = 0;
}

void EVD_SetupPinDef::
Init(const EVD_SMSetupPinDef &def)
{
    Zap();
    NPins = def.NumPins();
    if (NPins > 0) {
	Pins.PreSize(NPins*EVD_SetupPinrecSize);
	const EVD_SetupPinrec_t *DRec = (const EVD_SetupPinrec_t *)def.PinInfo.GetArray();
	if (DRec != NULL) {
	    EVD_SetupPinrec_t *Rec = (EVD_SetupPinrec_t *)Pins.GetArray();
	    memcpy(reinterpret_cast<void*>(Rec), DRec, NPins*sizeof(EVD_SetupPinrec_t));
	    Scope = def.Scope;
	    Merge = def.Merge;
	    ScopeLevel = def.ScopeLevel;
	    int nbus = def.BusNames.NumIndexAllocated();
	    if (nbus > 1) {
		for (int ii = 1; ii < nbus; ii++) {
		    const char *busname = def.BusNames.GetName(ii);
		    if ((busname != NULL) && (strlen(busname) > 0))
			BusNames.InsertName(ii, busname);
		}
	    }
	}
    }
}

void EVD_SetupPinDef::
DebugDump(boolean filtered, FILE *fp, int indent) const
{
    if (fp == NULL)
	fp = stdout;
    fprintf (fp, "%sPins Setup: Merge = %s, Scope = %s, ScopeLevel = %d\n", evInd(indent),
	    EV_NS(EVD_WaveformMergeTypeName(Merge)), Scope ? "TRUE" : "FALSE", ScopeLevel);
    int num_pins = NumPins(filtered);
    const EVD_SetupPinrec_t *pins = GetPins(filtered);
    for (int ii = 0; ii < num_pins; ii++) {
	fprintf (fp, "%s%4d: %30s %-8s %15s %9s ScopeLevel %d", evInd(indent), ii, 
		EV_NS(EV_Pgid(pins[ii].Pgid).GetName()), EV_NS(EVD_SetupAttributeToName(pins[ii].Attribute)),
		EV_NS(EVD_WaveformMergeTypeName(pins[ii].Merge)), EV_NS(EVD_WaveformScopeModeName(pins[ii].Scope)),
		pins[ii].ScopeLevel);
	if (pins[ii].BusNum > 0) {
	    const char *bus_name = BusName(pins[ii].BusNum);
	    fprintf(fp, " Bit %3d of Bus %s (%d)", pins[ii].BusBit, EV_NS(bus_name), pins[ii].BusNum);
	}
	fprintf(fp, "\n");
    }
}

/* ***************************************************************************** */
/* EVD_SetupDef class */

EVD_SetupDef::
EVD_SetupDef() : NCols(0), NVCols(0), Columns(BASE_SHMINFO,0, EVD_SetupColumnSize*8),  Name(NULL), HdrHeight(0),
			SliceConfig(BASE_SHMINFO,-1), VColumns(BASE_SHMINFO,0, EVD_SetupColumnSize*8), Global ()
{
}

EVD_SetupDef::
EVD_SetupDef(const EVD_SetupDef &other) : NCols(other.NCols), NVCols(0), Columns(other.Columns), Name(NULL),
			SliceConfig(other.SliceConfig), HdrHeight(other.HdrHeight), VColumns(BASE_SHMINFO,0, EVD_SetupColumnSize*8),
			Global (other.Global)
{
    EVD_SetupColumn_t *Rec = (EVD_SetupColumn_t *)Columns.GetArray();
    for (int ii = 0; ii < NCols; ii++) {
	if ((Rec[ii].Type == EVD_ShowPins) && (Rec[ii].PinDef != NULL))
	    Rec[ii].PinDef = new EVD_SetupPinDef(*(Rec[ii].PinDef));
    }
    ProcessFilter();
}

EVD_SetupDef::
~EVD_SetupDef()
{
    Zap();
    if (Name != NULL) {
	delete[] Name;
	Name = NULL;
    }
}

EVD_SetupDef &EVD_SetupDef::
operator=(const EVD_SetupDef &other)
{
    if (this==&other) return *this;
    Zap();
    NCols = other.NCols;
    Columns = other.Columns;
    SliceConfig = other.SliceConfig;
    HdrHeight = other.HdrHeight;
    Global = other.Global;
    EVD_SetupColumn_t *Rec = (EVD_SetupColumn_t *)Columns.GetArray();
    for (int ii = 0; ii < NCols; ii++) {
	if ((Rec[ii].Type == EVD_ShowPins) && (Rec[ii].PinDef != NULL))
	    Rec[ii].PinDef = new EVD_SetupPinDef(*(Rec[ii].PinDef));
    }
    ProcessFilter();
    return *this;
}

void EVD_SetupDef::
SetName(const char *name)
{
    if (name != NULL) {
    	if (Name != NULL) {
	    delete[] Name;
	    Name = NULL;
	}
	int len = strlen(name) + 1;
	Name = new char[len];
	strcpy (Name, name);
    }
}

const char *EVD_SetupDef::
GetName() const
{
    return Name;
}

void EVD_SetupDef::
SetHeaderHeight(int num)
{
    HdrHeight = num;
}

int EVD_SetupDef::
GetHeaderHeight() const
{
    return HdrHeight;
}

void EVD_SetupDef::
Config(uint32_t *Slices, int NumSlice)
{
    if ((NumSlice > 0) && (Slices != NULL)) {
    	int nSlices = SliceConfig.LargestDefined() + 1;
    	if (nSlices > 0) {			/* incremental change, translate everything */
	    VIntArray Trans(BASE_SHMINFO, -1, 1, nSlices);
	    for (int sliceIndex = 0; sliceIndex < nSlices; sliceIndex++) {
		int match = SliceConfig[sliceIndex];
		for (int sliceIndex2 = 0; sliceIndex2 < NumSlice; sliceIndex2++) {
		    if (Slices[sliceIndex2] == match) {
			Trans[sliceIndex] = sliceIndex2;
			break;
		    }
		}
	    }
	    EVD_SetupColumn_t *Cols = GetColumns(FALSE);
	    for (int col = 0; col < NCols; col++) {
		int seg_loc = Cols[col].Seg;
		if (Trans[seg_loc] > 0)
		    Cols[col].Seg = Trans[seg_loc];
		else
		    Cols[col].Seg = 0;
	    }
	    SliceConfig.Zap();
    	}
	SliceConfig.PreSize(NumSlice - 1);
	for (int seg = 0; seg < NumSlice; seg++)
	    SliceConfig[seg] = Slices[seg];
    }
}

void EVD_SetupDef::
Config(EVD_PatDebugDataSet &pdset)
{
    int NumSlice = pdset.GetNumSlice();
    if (NumSlice > 0) {
    	uint32_t Slices[1024];
	for (int sliceIndex = 0; sliceIndex < NumSlice; sliceIndex++)
	    Slices[sliceIndex] = pdset.GetDigitalSliceAsInt(sliceIndex);
	Config(Slices, NumSlice);
    }
}

const int *EVD_SetupDef::
GetConfig(int &nsegs) const
{
    nsegs = SliceConfig.LargestDefined() + 1;
    return SliceConfig.GetArray();
}

int EVD_SetupDef::
NumColumns (boolean filtered) const
{
    if (filtered)
    	return NVCols;
    return NCols;
}

const EVD_SetupColumn_t *EVD_SetupDef::
GetColumns(boolean filtered) const
{
    if (filtered)
    	return (const EVD_SetupColumn_t *)VColumns.GetArray();
    return (const EVD_SetupColumn_t *)Columns.GetArray();
}

EVD_SetupColumn_t *EVD_SetupDef::
GetColumns(boolean filtered)
{
    if (filtered)
    	return (EVD_SetupColumn_t *)VColumns.GetArray();
    return (EVD_SetupColumn_t *)Columns.GetArray();
}

int EVD_SetupDef::
InsertColumn(EVD_SetupColTypes type, int seg, int pos)
{
    if ((type > EVD_NoColumnType) && (type < EVD_MaxSetupType)) {
	int act_pos = ((pos >= 0) && (pos < NCols)) ? pos : NCols;
	Columns.PreSize(NCols*EVD_SetupColumnSize);
	EVD_SetupColumn_t *Rec = (EVD_SetupColumn_t *)Columns.GetArray();
	if (act_pos < NCols) {
	    for (int ii = NCols; ii > act_pos; ii--)
		Rec[ii].FastCopy(Rec[ii-1]);
	}
	Rec[act_pos].Init();
	Rec[act_pos].Type = type;
	Rec[act_pos].Seg = seg;
	if (type == EVD_ShowPins)
	    Rec[act_pos].PinDef = new EVD_SetupPinDef();
	NCols++;
	return act_pos;
    }
    return -1;
}

int EVD_SetupDef::
MoveColumn(int from, int to)
{
    if ((from >= 0) && (from < NCols) && (to >= 0)) {
	int real_to = (to < NCols) ? to : NCols;
    	EVD_SetupColumn_t *Rec = (EVD_SetupColumn_t *)Columns.GetArray();
    	if (from < real_to) {
	    real_to--;
	    EVD_SetupColumn_t temp;
	    temp.FastCopy(Rec[from]);
	    for (int ii = from; ii < real_to; ii++)
		Rec[ii].FastCopy(Rec[ii + 1]);
	    Rec[real_to].FastCopy(temp);
	    return real_to;
	}
	if (real_to < from) {
	    EVD_SetupColumn_t temp;
	    temp.FastCopy(Rec[from]);
	    for (int ii = from; ii > real_to; ii--)
		Rec[ii].FastCopy(Rec[ii - 1]);
	    Rec[real_to].FastCopy(temp);
	    return real_to;
	}
    }
    return -1;
}

int EVD_SetupDef::
DeleteColumn(int which)
{
    if ((which >= 0) && (which < NCols)) {
    	EVD_SetupColumn_t *Rec = (EVD_SetupColumn_t *)Columns.GetArray();
	Rec[which].Zap();
	for (int ii = which+1; ii < NCols; ii++)
	    Rec[ii-1].FastCopy(Rec[ii]);
	NCols--;
	Rec[NCols].Init();
	return which;
    }
    return -1;
}


int EVD_SetupDef::
MarkError(const EVD_FailData &FailRec)
{
    FailRec.Sort(*this);
    unsigned32 SegMask[4] = { 0, 0, 0, 0 };
    EVD_SetupColumn_t *Rec = (EVD_SetupColumn_t *)Columns.GetArray();
    int ii = 0;
    for (ii = 0; ii < NCols; ii++) {
	Rec[ii].ResetBit(EVD_AttrHasFail);
	if ((Rec[ii].Type == EVD_ShowPins) && (Rec[ii].PinDef != NULL)) {
	    if (Rec[ii].PinDef->MarkError(FailRec) > 0)
	        SegMask[Rec[ii].Seg >> 5] |= (1 << (Rec[ii].Seg & 0x1F));
	}
    }
    int ret = 0;
    for (ii = 0; ii < NCols; ii++) {
	if (SegMask[Rec[ii].Seg >> 5] & (1 << (Rec[ii].Seg & 0x1F))) {
	   Rec[ii].SetBit(EVD_AttrHasFail);
	   ret++;
	}
    }
    return ret;
}

int EVD_SetupDef::
ProcessFilter()
{
    VColumns.Zap();
    NVCols = 0;
    EVD_SetupColumn_t *Rec = (EVD_SetupColumn_t *)Columns.GetArray();
    char *flag = (char *)alloca(NCols+1);
    memset(flag, char(0), NCols+1);
    int ii = 0;
    for (ii = 0; ii < NCols; ii++) {
	if ((Rec[ii].Attribute & (EVD_AttrHidden | EVD_AttrTempHide)) == 0) {
	    if (((Rec[ii].Attribute & EVD_AttrOnFail) == 0) || (Rec[ii].Attribute & EVD_AttrHasFail)) {
	    	if (Rec[ii].Type == EVD_ShowPins) {
		    if ((Rec[ii].PinDef != NULL) && (Rec[ii].PinDef->ProcessFilter() > 0)) {
			flag[ii] = 1;
			NVCols++;
		    }
		}
		else {
		    flag[ii] = 1;
		    NVCols++;
		}
	    }
	}
    }
    if (NVCols > 0) {
	VColumns.PreSize(NVCols*EVD_SetupColumnSize);
    	EVD_SetupColumn_t *VRec = (EVD_SetupColumn_t *)VColumns.GetArray();
	int cnt = 0;
	for (ii = 0; ii < NCols; ii++) {
	    if (flag[ii]) {
		VRec[cnt].FastCopy(Rec[ii]);
		VRec[cnt++].SetBit(EVD_AttrFiltered);
	    }
	}
    }
    return NVCols;
}

int EVD_SetupDef::
AllocSeg(int seg)
{
    int nsegs = SliceConfig.LargestDefined() + 1;
    for (int ii = 0; ii < nsegs; ii++)
	if (SliceConfig[ii] == seg)
	    return ii;
    SliceConfig[nsegs] = seg;
    return nsegs;
}


const EVD_SetupGlobal &EVD_SetupDef::
GetGlobal () const
{
    return Global;
}

const char *EVD_SetupDef::
GetResolution () const
{
    return Global.GetResolution ();
}

void EVD_SetupDef::
SetResolution (const char *string)
{
    Global.SetResolution (string);
}

const char *EVD_SetupDef::
GetVoltageStep () const
{
    return Global.GetVoltageStep ();
}

void EVD_SetupDef::
SetVoltageStep (const char *string)
{
    Global.SetVoltageStep (string);
}

EVD_WaveformMergeType EVD_SetupDef::
GetGlobalMerge () const
{
    return Global.GetMerge ();
}

void EVD_SetupDef::
SetGlobalMerge (EVD_WaveformMergeType merge)
{
    Global.SetMerge (merge);
}

EVD_WaveformDisplayMode EVD_SetupDef::
GetGlobalDMode () const
{
    return Global.GetDMode ();
}

void EVD_SetupDef::
SetGlobalDMode (EVD_WaveformDisplayMode mode)
{
    Global.SetDMode (mode);
}

const EVD_ScopeLevelTable &EVD_SetupDef::
GetGlobalLevelsTable () const
{
    return Global.GetLevels ();
}

int EVD_SetupDef::
NumGlobalLevels () const
{
    return Global.GetLevels ().NumLevels ();
}

EVD_ScopeLevels *EVD_SetupDef::
GetGlobalLevel (int index)
{
    return Global.GetLevels ().GetLevel (index);
}


int EVD_SetupDef::
AddGlobalLevel (const char *string)
{
    return Global.GetLevels ().AddLevel (string);
}

void EVD_SetupDef::
DeleteGlobalLevel (int index)
{
    if (Global.GetLevels ().DeleteLevel (index)) {
	DeletePinLevel (index);
    }
}

void EVD_SetupDef::
DeletePinLevel (int index)
{
    const EVD_SetupColumn_t *Rec = (const EVD_SetupColumn_t *)Columns.GetArray();
    for (int ii = 0; ii < NCols; ii++) {
	if (Rec[ii].Type == EVD_ShowPins) {
	    if (Rec[ii].PinDef != NULL) {
		Rec[ii].PinDef->DeletePinLevel (index);
	    }
	}
    }
}

int EVD_SetupDef::
GetGlobalLevelIndex (const char *string) const
{
    return Global.GetLevels ().GetIndex (string);
}

EVD_WaveformScopeMode EVD_SetupDef::
GetPinScopeMode (int seg, int pin_index, boolean filtered) const
{
    const EVD_SetupColumn_t *Rec = (const EVD_SetupColumn_t *)Columns.GetArray();
    for (int ii = 0; ii < NCols; ii++) {
	if ((Rec[ii].Type == EVD_ShowPins) && (Rec[ii].Seg == seg)) {
	    if (Rec[ii].PinDef != NULL) {
		return Rec[ii].PinDef->GetPinScopeMode (pin_index, FALSE, filtered);
	    }
	}
    }
    return EVD_ScopeModeResponse; /* Default is Response */
}

void EVD_SetupDef::
Init (const EVD_SMSetupDef &def)
{
    Zap();
    HdrHeight = def.HdrHeight;
    const EVD_SMSetupGlobal *sm_global = def.Global.dref ();
    if (sm_global != NULL) {
	Global.Init (*sm_global);
    }
    NCols = def.NumColumns();
    if (NCols > 0) {
	EVD_SMSetupColumn_t *DRec = (EVD_SMSetupColumn_t *)def.Columns.GetArray();
	if (DRec != NULL) {
	    Columns.PreSize(NCols*EVD_SetupColumnSize);
	    EVD_SetupColumn_t *Rec = (EVD_SetupColumn_t *)Columns.GetArray();
	    if (Rec != NULL) {
		for (int ii = 0; ii < NCols; ii++) {
		    Rec[ii].Init(DRec[ii]);
		    Rec[ii].Seg = AllocSeg(Rec[ii].Seg);
		    if ((DRec[ii].Type == EVD_ShowPins) && (DRec[ii].PinId >= 0)) {
			Rec[ii].PinDef = new EVD_SetupPinDef();
			EVD_SMSetupPinDef *pinfo = def.Pins[DRec[ii].PinId].dref();
			if (pinfo != NULL)
			    Rec[ii].PinDef->Init(*pinfo);
		    }
		}
	    }
	}
	ProcessFilter();
    }
}



void EVD_SetupDef::
Zap()
{
    EVD_SetupColumn_t *Rec = (EVD_SetupColumn_t *)Columns.GetArray();
    for (int ii = 0; ii < NCols; ii++) {
	if ((Rec[ii].Type == EVD_ShowPins) && (Rec[ii].PinDef != NULL)) {
	    delete Rec[ii].PinDef;
	    Rec[ii].PinDef = NULL;
	}
    }
    Columns.Zap();
    VColumns.Zap();
    SliceConfig.Zap();
    Global.Zap ();
    NCols = NVCols = HdrHeight = 0;
}

void EVD_SetupDef::
AdjustSetupForPatternMode()
{
    int num_columns = NumColumns(FALSE);
    EVD_SetupColumn_t *col_data = GetColumns(FALSE);
    for (int icol = 0; icol < num_columns; icol++) {
        switch(col_data[icol].Type)
	  {
	  case EVD_ShowPinRefs:
		  col_data[icol].ResetBit(EVD_AttrTempHide); // unhide the column in PatSetup mode
	      break;
	  case EVD_ShowEVOLine:
	  case EVD_ShowEvent:
	  case EVD_ShowComment:
		  col_data[icol].ResetBit(EVD_AttrTempHide); 
	      break;
	  case EVD_ShowCount:
	  case EVD_ShowVector:
	  case EVD_ShowLabel:
	  case EVD_ShowPins:
	  case EVD_ShowWFTRef:
	  case EVD_ShowUInst:
	  case EVD_ShowPeriod:
	  case EVD_ShowPatName:
	  case EVD_ShowCTime:
	  default:
	      break;  // nothing needs to be done
	  }
    }
}

static EVD_SetupAttribute evMakeAttr(const char *str, boolean *Space = NULL)
{
    EVD_SetupAttribute ret = EVD_AttrNone;
    if (Space != NULL)
        *Space = FALSE;
    if (str != NULL) {
        int len = strlen(str);
        for (int ii = 0; ii < len; ii++) {
            if (str[ii] == 'S') {
                if (Space != NULL)
                    *Space = TRUE;
            }
            else {
                for (int zz = 1; zz <= EVD_AttrGUI11; zz <<= 1) {
                    char CH = EVD_GetSetupAttributeName(EVD_SetupAttribute(zz), TRUE);
                    if (str[ii] == CH) {
                        ret = EVD_SetupAttribute(ret | zz);
                        break;
                    }
                }
            }
        }
    }
    return ret;
}

static char evAttrStrBuff[128];
static int evPrintAttr(EVD_SetupAttribute attr, boolean Space = FALSE)
{
    int offs = 0;
    if (Space)
        evAttrStrBuff[offs++] = 'S';
    const char *pattr = EVD_SetupAttributeToName(attr, TRUE);
    int len = (pattr != NULL) ? strlen(pattr) : 0;
    if (len > 1) {
        for (int ii = 1; ii < len; ii++)
            evAttrStrBuff[offs++] = pattr[ii];
    }
    evAttrStrBuff[offs++] = '\0';
    return offs - 1;
}

static int evNumLen(int num)
{
    int abs_num = (num < 0) ? -num : num;
    int comp = 1000000000;
    for (int ii = 10; ii > 1; ii--) {
        if (comp < abs_num)
            return (num < 0) ? ii + 1 : ii;
        comp /= 10;
    }
    return 1;
}

#define EVA_SETUP_NAME		"__Setup"
#define EVA_HDR_HEIGHT_NAME	"__HeaderHeight"     
#define EVA_PINS_USED_NAME	"__Pins"
#define EVA_BLOCK_NAME		"__Block"
#define EVA_SEGMENT_NAME_NAME	"__SegmentName"
#define EVA_DISPLAY_NAME	"__Display"
#define OPENCURLY		'{'
#define CLOSECURLY		'}'

void EVD_SetupDef::
Save(FILE *fp)
{
    if (fp != NULL) {
	int indent = 0;

	if ((Name != NULL) && (strlen(Name) > 1))
            fprintf(fp, "%s%s %s %c\n", EV_NS(evInd(indent)), EVA_SETUP_NAME, Name, OPENCURLY);
	else
	    fprintf(fp, "%s%s %c\n", EV_NS(evInd(indent)), EVA_SETUP_NAME, OPENCURLY);
        if (HdrHeight > 0)
            fprintf(fp, "%s%s = %d;\n", EV_NS(evInd(indent+1)), EVA_HDR_HEIGHT_NAME, HdrHeight);
        int ncols = NCols;
        EVD_SetupColumn_t *Cols = (EVD_SetupColumn_t *)Columns.GetArray();
        int ref_seg = -1;
        int st_len = 0;
	int nsegs = 0;
	const int *segs = GetConfig(nsegs);
	int num_pinfo = 0;
        EVD_SetupPinDef *pinfo_array[MAX_PINFO_PER_BLOCK];
        for (int col = 0; col <= ncols; col++) {
            if ((col == ncols) || (ref_seg != Cols[col].Seg)) {
                if (st_len > 0)
                    fprintf(fp, ";\n");
		int pinfo_index = 0;
                while (pinfo_index < num_pinfo) {
		    EVD_SetupPinDef *pinfo = pinfo_array[pinfo_index++];
		    if (pinfo != NULL) {
			int npins = pinfo->NumPins(FALSE);
			if (npins > 0) {
			    boolean NoComma = TRUE;
			    EVD_SetupPinrec_t *PP = pinfo->GetPins(FALSE);
			    int pn_len = 0;
			    fprintf(fp, "%s%s ", EV_NS(evInd(indent+2)), EVA_PINS_USED_NAME);
			    int ref_bus = 0;
			    for (int pin = 0; pin <= npins; pin++) {
				int new_bus = (pin < npins) ? PP[pin].BusNum : 0;
				if (new_bus != ref_bus) {
				    if (ref_bus > 0)
					fprintf(fp, " %c", CLOSECURLY);
				    ref_bus = new_bus;
				    const char *bus_name = (ref_bus > 0) ? pinfo->BusName(ref_bus) : NULL;
				    int blen = (bus_name != NULL) ? strlen(bus_name) : 0;
				    if (blen > 0) {
					int fplen = evPrintAttr(PP[pin].Attribute, PP[pin].PreceedingSpace);
					if (fplen > 0) {
					    if (pn_len < 1)
						fprintf(fp, "%s:%s %c ", bus_name, evAttrStrBuff, OPENCURLY);
					    else
						fprintf(fp, ", %s:%s %c ", bus_name, evAttrStrBuff, OPENCURLY);
					    pn_len += (blen + fplen + 5);
					}
					else {
					    if (pn_len < 1)
						fprintf(fp, "%s %c ", bus_name, OPENCURLY);
					    else
						fprintf(fp, ", %s %c ", bus_name, OPENCURLY);
					    pn_len += (blen + 4);
					}
					NoComma = TRUE;
				    }
				    else
					ref_bus = 0;
				}
				EV_Pgid pgid = (pin < npins) ? EV_Pgid(PP[pin].Pgid) : EV_Pgid();
				if (pgid.IsPin()) {
				    const char *pname = pgid.GetName();
				    int len = (pname != NULL) ? strlen(pname) : 0;
				    if (len > 0) {
					if (NoComma)
					    fprintf(fp, "%s", pname);
					else {
					    if (pn_len > 90) {
						fprintf(fp, ",\n%s%s", EV_NS(evInd(indent+4)), pname);
						pn_len = 4;
					    }
					    else
						fprintf(fp, ", %s", pname);
					}
					pn_len += (len + 2);
					NoComma = FALSE;
					if (ref_bus < 1) {
					    int alen = evPrintAttr(PP[pin].Attribute, PP[pin].PreceedingSpace );
					    if (alen > 0) {
						fprintf(fp, ":%s", evAttrStrBuff);
						pn_len += (alen + 1);
					    }
					}
				    }
				}
			    }
			    fprintf(fp, ";\n");
			}
		    }
                }
		num_pinfo = 0;
                if (ref_seg >= 0)
                    fprintf(fp, "%s%c\n", EV_NS(evInd(indent+1)), CLOSECURLY);
                if (col < ncols) {
                    fprintf(fp, "%s%s %c\n", EV_NS(evInd(indent+1)), EVA_BLOCK_NAME, OPENCURLY);
                    ref_seg = Cols[col].Seg;
                    st_len = 0;
		    int vseg = ref_seg;
		    if ((vseg >= 0) && (vseg < nsegs))
			vseg = segs[vseg];
                    if (vseg > 0) {
                        EVP_DomainId domainId(vseg);		
                        const char *seg_name = domainId.GetDomainName();
                        if ((seg_name != NULL) && (strlen(seg_name)))
                            fprintf(fp, "%s%s = %s;\n", EV_NS(evInd(indent+2)), EVA_SEGMENT_NAME_NAME, seg_name);
                    }
                    fprintf(fp, "%s%s ", EV_NS(evInd(indent+2)), EVA_DISPLAY_NAME);
                }
            }
            const char *ctype = (col < ncols) ? EVD_SetupColTypesToAsciiName(Cols[col].Type) : NULL;
            if (ctype != NULL) {
                if (Cols[col].Type == EVD_ShowPins)
                    pinfo_array[num_pinfo++] = Cols[col].PinDef;
                if (st_len < 1)
                    fprintf(fp, "%s", ctype);
                else {
                    if (st_len > 90) {
                        fprintf(fp, ",\n%s", EV_NS(evInd(indent+3)));
                        st_len = 1;
                        fprintf(fp, "%s", ctype);
                    }
                    else
                        fprintf(fp, ", %s", ctype);
                }
                st_len += (strlen(ctype) + 2);
                int alen = evPrintAttr(Cols[col].Attribute);
                if (alen > 0) {
                    fprintf(fp, ":%s", evAttrStrBuff);
                    st_len += (alen + 1);
                }
                if (Cols[col].Width > 0) {
                    fprintf(fp, ":%d", Cols[col].Width);
                    st_len += (evNumLen(Cols[col].Width) + 1);
                    if (Cols[col].ScrollPosition > 0) {
                        fprintf(fp, ":%d", Cols[col].ScrollPosition);
                        st_len += (evNumLen(Cols[col].ScrollPosition) + 1);
                    }
                }
            }
        }
        fprintf(fp, "%s%c\n", EV_NS(evInd(indent)), CLOSECURLY);
    }
}

#define Tokens  "; ,'`\n\r\0"
#define Tokens2  " ,'`\n\r\0"

class evTokenHolder {
    public:
	evTokenHolder();
	~evTokenHolder();

	void AddToken (const char *token);
	int NumTokens() const;
	char *GetToken(int num) const;
	void Zap();
    private:
	int NumTok;
	CharPtrArray Arr;
	evTokenHolder(const evTokenHolder &);
	evTokenHolder &operator=(const evTokenHolder &);
};

evTokenHolder::
evTokenHolder() : NumTok(0), Arr(BASE_SHMINFO)
{
}

evTokenHolder::
~evTokenHolder()
{
    Zap();
}

void evTokenHolder::
Zap()
{
    char **strs = Arr.GetArray();
    for (int ii = 0; ii < NumTok; ii++) {
	if (strs[ii] != NULL) {
	    delete strs[ii];
	    strs[ii] = NULL;
	}
    }
    NumTok = 0;
}

void evTokenHolder::
AddToken (const char *token)
{
    if (token != NULL) {
	int len = strlen(token);
	if (len > 0) {
	    char *str = new char[len + 1];
	    strcpy (str, token);
	    Arr[NumTok++] = str;
	}
    }
}

int evTokenHolder::
NumTokens() const
{
    return NumTok;
}

char *evTokenHolder::
GetToken(int num) const
{
    if ((num >= 0) && (num < NumTok))
	return (NC_CHAR)Arr[num]; // This operator does exist for char*
    return NULL;
}

char* l_1;
char* l_2;
char* l_3;

boolean evSubArrParse(char *tok, evTokenHolder &TH)
{
    while(tok != NULL) {
	char *semi = strstr(tok, ";");
	if (semi != NULL)
	    *semi = '\0';
	TH.AddToken(tok);
	if (semi != NULL)
	    return TRUE;
	tok = strtok_r(NULL, Tokens2, &l_1);
    }
    return FALSE;
}

void evArrParse(FILE *fp, evTokenHolder &TH)
{
    if (fp != NULL) {
	char *tok = strtok_r(NULL, Tokens2, &l_1);
	if (tok != NULL)
	    if (evSubArrParse(tok, TH))
		return;
	char buff[8192];
	while (fgets (buff, 8192, fp) != NULL) {
	    tok = strtok_r(buff, Tokens2, &l_1);
	    if (evSubArrParse(tok, TH))
		return;
	}
    }
}

static int ev_BusNumber = -1;
static EVD_SetupAttribute ev_BusAttribute = EVD_AttrNone, ev_LastAttribute = EVD_AttrNone;
static boolean ev_BusSpace = FALSE, ev_LastSpace = FALSE;

void evAddPin(EVD_SetupPinDef &Def, evTokenHolder &PinToks, int pin_index)
{
    char *str = PinToks.GetToken(pin_index);
    if (str == NULL)
	return;

    int len = strlen (str);
    if (len == 1) {
	if (str[0] == OPENCURLY) {
	    if (pin_index > 0) {
		char *bus_name = PinToks.GetToken(pin_index - 1);
		if (bus_name != NULL) {
		    ev_BusNumber = Def.FindBus (bus_name);
		    if (ev_BusNumber == -1) {
			ev_BusNumber = Def.AllocateBus (bus_name);
		    }
		    ev_BusAttribute = ev_LastAttribute;
		    ev_BusSpace = ev_LastSpace;
		}
	    }
	    return;
	}
	else if (str[0] == CLOSECURLY) {
	    ev_BusNumber = -1;
	    ev_BusAttribute = EVD_AttrNone;
	    ev_BusSpace = FALSE;
	    return;
	}
    }

    const char *pname = str;
    char *attr = strstr (str, ":");
    if (attr != NULL) {
	*attr = '\0';
	attr++;
    }
    EVO_Pin *Pin = (EVO_Pin *)TR_FindSymbol(pname, EV_PIN);
    if (Pin != NULL) {
	EV_Pgid pgid = Pin->GetPinNumber();
	if (pgid.IsPin() && pgid.GetPinType() != NULL_PIN) {
    	int pos = Def.InsertPin(pgid);
	    EVD_SetupPinrec_t *Pins = Def.GetPins(FALSE);
	    if (attr != NULL) {
    	   	boolean Space = FALSE;
	    	Pins[pos].Attribute = evMakeAttr(attr, &Space);
		if (Space)
		    Pins[pos].PreceedingSpace = TRUE;
	    }
	    if (ev_BusNumber != -1) {
		// Transfer the space of Bus to 1st pin of that bus
		if (ev_BusSpace) {
		    ev_BusSpace = FALSE;
		    Pins[pos].PreceedingSpace = TRUE;
		}
		Def.InsertBusPin (pos, ev_BusNumber, 0);	// always add pins at beginning
		if (ev_BusAttribute != EVD_AttrNone) {
		    Def.SetBusBits (pos, ev_BusAttribute);
		}
	    }
	}
   }
    else {
	if (attr != NULL) {
	    ev_LastSpace = FALSE;
	    ev_LastAttribute = evMakeAttr(attr, &ev_LastSpace);
	}
    }
}


void evAddCol(EVD_SetupDef &Def, char *str, evTokenHolder *PinToks, int &ActivePinTokenIndex, int seg = 0)
{
    if (str == NULL)
	return;

    char *ctype = str;
    char *attr = NULL;
    int width = 0;
    int curpos = 0;
    char *two = strstr(str, ":");
    if (two != NULL) {
	*two = '\0';
	two++;
	if (isdigit(two[0]) == 0) {
	    attr = two;
	    two = strstr(two, ":");
	    if (two != NULL) {
		*two = '\0';
		two++;
	    }
	}
	if (two != NULL) {
	    char *three = strstr (two, ":");
	    if (three != NULL) {
		*three = '\0';
		three++;
		curpos = atoi(three);
	    }
	    width = atoi(two);
	}
    }
    for (int ii = 0; ii < EVD_MaxSetupType; ii++) {
	if (strcmp(ctype, EVD_SetupColTypesToAsciiName(EVD_SetupColTypes(ii))) == 0) {
	    int pos = Def.InsertColumn(EVD_SetupColTypes(ii), seg);
	    if (pos >= 0) {
		EVD_SetupColumn_t *Cols = Def.GetColumns(FALSE);
		if (attr != NULL)
		    Cols[pos].Attribute = evMakeAttr(attr);
		Cols[pos].Width = width;
		Cols[pos].ScrollPosition = curpos;
		if (Cols[pos].PinDef != NULL) {
		    ev_LastAttribute = EVD_AttrNone;
		    int num_pins = PinToks[ActivePinTokenIndex].NumTokens();
		    for (int pin_index = 0; pin_index < num_pins; pin_index++)
			evAddPin(*Cols[pos].PinDef, PinToks[ActivePinTokenIndex], pin_index);
		    PinToks[ActivePinTokenIndex++].Zap();
		}
	    }
	    break;
	}
    }
}

void evBlockParse(FILE *fp, EVD_SetupDef &Def)
{
    if (fp != NULL) {
	char buff[8192];
	int SegId = 0;
	evTokenHolder ColToks;
	evTokenHolder PinToks[MAX_PINFO_PER_BLOCK];
	int ActivePinTokenIndex = 0;
	while (fgets (buff, 8192, fp) != NULL) {
	    char *tok = strtok_r(buff, Tokens, &l_1);
	    if (tok != NULL) {
		if (tok[0] == CLOSECURLY) {
		    ActivePinTokenIndex = 0;	// Reset it back before loading
		    int ncols = ColToks.NumTokens();
		    for (int col = 0; col < ncols; col++)
			evAddCol(Def, ColToks.GetToken(col), PinToks, ActivePinTokenIndex, SegId);
		    return;
		}
		if (strcmp (tok, EVA_SEGMENT_NAME_NAME) == 0) {
		    tok = strtok_r(NULL, Tokens, &l_1);		/* equal sign */
		    tok = strtok_r(NULL, Tokens, &l_1);
		    if (tok != NULL) {
			int segid = EV_CURTP->Stage2()->GetDomainId (tok, 0);
			if (segid > 0)
			    SegId = Def.AllocSeg(segid);
		    }
		}
		else if (strcmp (tok, EVA_DISPLAY_NAME) == 0)
		    evArrParse(fp, ColToks);
		else if (strcmp (tok, EVA_PINS_USED_NAME) == 0)
		    evArrParse(fp, PinToks[ActivePinTokenIndex++]);
	    }
	}
    }
}

void evSetupParse(FILE *fp, EVD_SetupDef &Def)
{
    if (fp != NULL) {
	char buff[8192];
	while (fgets (buff, 8192, fp) != NULL) {
	    char *tok = strtok_r(buff, Tokens, &l_2);
	    if (tok != NULL) {
		if (tok[0] == CLOSECURLY)
		    return;
		if (strcmp (tok, EVA_HDR_HEIGHT_NAME) == 0) {
		    tok = strtok_r(NULL, Tokens, &l_2);		/* equal sign */
		    tok = strtok_r(NULL, Tokens, &l_2);
		    if (tok != NULL) {
			int num =atoi(tok);
			Def.SetHeaderHeight(num);
		    }
		}
		else if (strcmp (tok, EVA_BLOCK_NAME) == 0)
		    evBlockParse(fp, Def);
	    }
	}
    }
}

boolean EVD_SetupDef::
Load(FILE *fp)
{
    if (fp != NULL) {
	Zap();
	char buff[8192];
	while (fgets (buff, 8192, fp) != NULL) {
	    char *start = strstr(buff, EVA_SETUP_NAME);
	    if (start != NULL) {
		char *tok = strtok_r(start + strlen(EVA_SETUP_NAME), Tokens, &l_3);
		if ((tok != NULL) && (tok[0] != OPENCURLY)) {
		    if ((Name == NULL) || (strlen(Name) < 1))
		    	SetName(tok);
		    tok = strtok_r(NULL, Tokens, &l_3);
		}
		if ((tok != NULL) && (tok[0] == OPENCURLY))
		    evSetupParse(fp, *this);
	    }
	}
    	return TRUE;
    }
    return FALSE;
}

void EVD_SetupDef::
DebugDump(boolean filtered, FILE *fp, int indent) const
{
    int num_cols = NumColumns (filtered);
    const EVD_SetupColumn_t *cols = GetColumns(filtered);
    fprintf(fp, "%sSetup Pin Definition %s: NumColumns = %d, Name = %s\n", evInd(indent),
	filtered ? "Visual Version" : "", num_cols, (Name != NULL) ? Name : "");
    int ii = 0;
    for (ii = 0; ii < num_cols; ii++) {
	fprintf(fp, "%s%3d: Seg %2d %15s Width %d Attribute %s\n", evInd(indent+1),ii, cols[ii].Seg, 
		EVD_SetupColTypesToName(cols[ii].Type), cols[ii].Width,
		EVD_SetupAttributeToName(cols[ii].Attribute));
	if ((cols[ii].Type == EVD_ShowPins) && (cols[ii].PinDef != NULL))
	    cols[ii].PinDef->DebugDump(filtered, fp, indent+2);
    }
    Global.DebugDump (fp, indent);
}

/* ***************************************************************************** */
/* EVD_SMSetupPinDef class */

EVD_SMSetupPinDef::
EVD_SMSetupPinDef() : BaseSharedObject(), PinInfo(BASE_SHMINFO, 0, EVD_SetupPinrecSize),
			BusNames(), Scope (FALSE), Merge (EVD_MergeDefault), ScopeLevel (0)
{
}

EVD_SMSetupPinDef::
EVD_SMSetupPinDef(const EVD_SMSetupPinDef &other) : BaseSharedObject(),
			PinInfo(other.PinInfo, BASE_SHMINFO), BusNames(),
			Scope (other.Scope), Merge (other.Merge), ScopeLevel (other.ScopeLevel)
{
    int nnames = other.BusNames.NumNames();
    for (int ii = 0; ii < nnames; ii++) {
	const char *name = other.BusNames.GetName(ii);
	if (name != NULL)
	    BusNames.InsertName(ii, name, BASE_SHMINFO);
    }
}

EVD_SMSetupPinDef::
~EVD_SMSetupPinDef()
{
}

EVD_SMSetupPinDef &EVD_SMSetupPinDef::
operator = (const EVD_SMSetupPinDef &other)
{
    Zap();
    PinInfo = other.PinInfo;
    Scope = other.Scope;
    Merge = other.Merge;
    ScopeLevel = other.ScopeLevel;
    int nnames = other.BusNames.NumNames();
    for (int ii = 0; ii < nnames; ii++) {
	const char *name = other.BusNames.GetName(ii);
	if (name != NULL)
	    BusNames.InsertName(ii, name, BASE_SHMINFO);
    }
    return *this;
}

int EVD_SMSetupPinDef::
NumPins() const
{
    int largest = PinInfo.LargestDefined();
    if (largest < 0) {
	return 0;
    }
    return ((largest / EVD_SetupPinrecSize) + 1);
}

void EVD_SMSetupPinDef::
Init(const EVD_SetupPinDef &def)
{
    Zap();
    int npins = def.NumPins(FALSE);
    Scope = def.GetScope ();
    Merge = def.GetMerge ();
    ScopeLevel = def.GetScopeLevel ();
    if (npins > 0) {
    	const EVD_SetupPinrec_t *pins = def.GetPins(FALSE);
	PinInfo.PreSize(npins*EVD_SetupPinrecSize);
	EVD_SetupPinrec_t *pinfo = (EVD_SetupPinrec_t *)PinInfo.GetArray();
	memcpy(reinterpret_cast<void*>(pinfo), pins, npins*sizeof(EVD_SetupPinrec_t));
	int nbus = def.NumBusses() + 1;
	for (int ii = 1; ii < nbus; ii++) {
	    const char *busname = def.BusName(ii);
	    if (busname != NULL)
		BusNames.InsertName(ii, busname, BASE_SHMINFO);
	}
    }
}


void EVD_SMSetupPinDef::
addBusName(int busIndex, const char* busName)
{
    BusNames.InsertName(busIndex, busName, BASE_SHMINFO);
}

void EVD_SMSetupPinDef::
defineNumPins(int numPins)
{
    PinInfo.PreSize(numPins*EVD_SetupPinrecSize);
}

void EVD_SMSetupPinDef::
setPinData(int pinIndex, EVD_SetupPinrec_t pinData)
{
    if (pinIndex > (PinInfo.LargestDefined()+1)/EVD_SetupPinrecSize)
        return;

    EVD_SetupPinrec_t *pinfo = (EVD_SetupPinrec_t *)PinInfo.GetArray();
    pinfo[pinIndex] = pinData;
}


void EVD_SMSetupPinDef::
Zap()
{
    PinInfo.Zap();
    BusNames.Zap();
    Scope = FALSE;
    Merge = EVD_MergeDefault;
    ScopeLevel = 0;
}

/* ***************************************************************************** */
/* EVD_SMScopeLevels class */

EVD_SMScopeLevels::
EVD_SMScopeLevels () : Tag (), Low (), High ()
{
}

EVD_SMScopeLevels::
EVD_SMScopeLevels (const EVD_SMScopeLevels &other) : Tag (other.Tag, BASE_SHMINFO), Low (other.Low, BASE_SHMINFO),
						High (other.High, BASE_SHMINFO)
{
}

EVD_SMScopeLevels::
~EVD_SMScopeLevels ()
{
    Zap ();
}

EVD_SMScopeLevels &EVD_SMScopeLevels::
operator = (const EVD_SMScopeLevels &other)
{
    Zap ();
    Tag = other.Tag;
    Low = other.Low;
    High = other.High;
    return *this;
}

void EVD_SMScopeLevels::
Init (const EVD_ScopeLevels &scope)
{
    Zap ();
    if (EVD_ValidString (scope.GetTag ())) {
	Tag.strcpy (scope.GetTag (), BASE_SHMINFO);
    }
    if (EVD_ValidString (scope.GetLow ())) {
	Low.strcpy (scope.GetLow (), BASE_SHMINFO);
    }
    if (EVD_ValidString (scope.GetHigh ())) {
	High.strcpy (scope.GetHigh (), BASE_SHMINFO);
    }
}

void EVD_SMScopeLevels::
Zap ()
{
    if (!Tag.IsNull ()) {
 	Tag.free ();
    }
    if (!Low.IsNull ()) {
 	Low.free ();
    }
    if (!High.IsNull ()) {
 	High.free ();
    }
}

/* ***************************************************************************** */
/* EVD_SMScopeLevelTable class */

EVD_SMScopeLevelTable::
EVD_SMScopeLevelTable () : Levels (BASE_SHMINFO, 8)
{
}

EVD_SMScopeLevelTable::
EVD_SMScopeLevelTable (const EVD_SMScopeLevelTable &other) : Levels (BASE_SHMINFO, 8)
{
    *this = other;
}

EVD_SMScopeLevelTable::
~EVD_SMScopeLevelTable ()
{
    Zap ();
}

EVD_SMScopeLevelTable &EVD_SMScopeLevelTable::
operator = (const EVD_SMScopeLevelTable &other)
{
    int num_levels = other.Levels.LargestDefined () + 1;
    for (int ii = 0; ii < num_levels; ii++) {
	EVD_SMScopeLevels *level = other.Levels[ii].dref ();
	if (level != NULL) {
	    EVD_SMScopeLevels *nlevel = new (BASE_SHMINFO) EVD_SMScopeLevels (*level);
	    if (nlevel != NULL) {
		Levels[ii] = *nlevel;
	    }
	}
    }
    return *this;
}

void EVD_SMScopeLevelTable::
Init (const EVD_ScopeLevelTable &table)
{
    int num_levels = table.NumLevels ();
    const EVD_ScopeLevels **levels = table.GetLevelArray ();
    if (levels != NULL) {
	for (int ii = 0; ii < num_levels; ii++) {
	    if (levels[ii] != NULL) {
		EVD_SMScopeLevels *nlevel = new (BASE_SHMINFO) EVD_SMScopeLevels ();
		if (nlevel != NULL) {
		    nlevel->Init (*levels[ii]);
		    Levels[ii] = *nlevel;
		}
	    }
	}
    }
}

void EVD_SMScopeLevelTable::
Zap ()
{
    int num_levels = Levels.LargestDefined () + 1;
    for (int ii = 0; ii < num_levels; ii++) {
	EVD_SMScopeLevels *level = Levels[ii].dref ();
	if (level != NULL) {
	    delete level;
	    Levels[ii].SetNull ();
	}
    }
}

/* ***************************************************************************** */
/* EVD_SMSetupGlobal class */

EVD_SMSetupGlobal::
EVD_SMSetupGlobal () : Resolution (), VoltageStep (), Merge (EVD_MergeAll), Levels (), DMode (EVD_DisplayWaveform)
{
}

EVD_SMSetupGlobal::
EVD_SMSetupGlobal (const EVD_SMSetupGlobal &other)
{
    *this = other;
}

EVD_SMSetupGlobal::
~EVD_SMSetupGlobal ()
{
    Zap ();
}

EVD_SMSetupGlobal &EVD_SMSetupGlobal::
operator = (const EVD_SMSetupGlobal &other)
{
    Zap ();
    Resolution = other.Resolution;
    VoltageStep = other.VoltageStep;
    Merge = other.Merge;
    Levels = other.Levels;
    DMode = other.DMode;
    return *this;
}

void EVD_SMSetupGlobal::
Init (const EVD_SetupGlobal &global)
{
    Zap ();
    if (EVD_ValidString (global.GetResolution ())) {
	Resolution.strcpy (global.GetResolution (), BASE_SHMINFO);
    }
    if (EVD_ValidString (global.GetVoltageStep ())) {
	VoltageStep.strcpy (global.GetVoltageStep (), BASE_SHMINFO);
    }
    Merge = global.GetMerge ();
    DMode = global.GetDMode ();
    Levels.Init (global.GetLevels ());
}

void EVD_SMSetupGlobal::
Zap ()
{
    if (!Resolution.IsNull ()) {
 	Resolution.free ();
    }
    if (!VoltageStep.IsNull ()) {
 	VoltageStep.free ();
    }
    Merge = EVD_MergeAll;
    Levels.Zap ();
    DMode = EVD_DisplayWaveform;
}

/* ***************************************************************************** */
/* EVD_SMSetupDef class */

EVD_SMSetupDef::
EVD_SMSetupDef() : BaseSharedObject(), Name(), HdrHeight(0), Columns(BASE_SHMINFO), Pins(BASE_SHMINFO), Global ()
{
}

EVD_SMSetupDef::
EVD_SMSetupDef(const EVD_SMSetupDef &other) : BaseSharedObject(), Name(), HdrHeight(other.HdrHeight),
				Columns(BASE_SHMINFO), Pins(BASE_SHMINFO), Global ()
{
    *this = other;
}

EVD_SMSetupDef::
~EVD_SMSetupDef()
{
    Zap();
    if (Name.dref())
	Name.free();
}

EVD_SMSetupDef &EVD_SMSetupDef::
operator = (const EVD_SMSetupDef &other)
{
    Zap();
    HdrHeight = other.HdrHeight;
    Columns = other.Columns;
    EVD_SMSetupGlobal *global = other.Global.dref();
    if (global != NULL) {
	EVD_SMSetupGlobal *nglobal = new (BASE_SHMINFO) EVD_SMSetupGlobal(*global);
	Global = *nglobal;
    }
    int npins = other.Pins.LargestDefined() + 1;
    if (npins > 0)
	Pins.PreSize(npins - 1);
    for (int ii = 0; ii < npins; ii++) {
	EVD_SMSetupPinDef *pinfo = other.Pins[ii].dref();
	if (pinfo != NULL) {
	    EVD_SMSetupPinDef *npininfo = new(BASE_SHMINFO) EVD_SMSetupPinDef(*pinfo);
	    Pins[ii] = *npininfo;
	}
    }
    return *this;
}

void EVD_SMSetupDef::
SetName(const char *name)
{
    if (name != NULL)
	Name.strcpy(name, BASE_SHMINFO);
}

const char *EVD_SMSetupDef::
GetName() const
{
    return Name.dref();
}

int EVD_SMSetupDef::
NumColumns() const
{
    int largest = Columns.LargestDefined ();
    if (largest < 0) {
	return 0;
    }
    return ((largest / EVD_SMSetupColumnSize) + 1);
}

void EVD_SMSetupDef::
Init(const EVD_SetupDef &obj)
{
    Zap();
    HdrHeight = obj.GetHeaderHeight();
    EVD_SMSetupGlobal *nglobal = new (BASE_SHMINFO) EVD_SMSetupGlobal();
    if (nglobal != NULL) {
	nglobal->Init (obj.GetGlobal ());
	Global = *nglobal;
    }
    int ncols = obj.NumColumns(FALSE);
    int nsegs = 0;
    const int *segs = obj.GetConfig(nsegs);
    if (ncols > 0) {
	const EVD_SetupColumn_t *col = obj.GetColumns(FALSE);
	if (col != NULL) {
	    Columns.PreSize(ncols*EVD_SMSetupColumnSize);
	    EVD_SMSetupColumn_t *columns = (EVD_SMSetupColumn_t *)Columns.GetArray();
	    int npins = 0;
	    EVD_SetupPinDef **parr = (EVD_SetupPinDef **)alloca(ncols*sizeof(EVD_SetupPinDef *));
	    int ii = 0;
	    for (ii = 0; ii < ncols; ii++) {
		columns[ii].Init(col[ii]);
		if ((columns[ii].Seg >= 0) && (columns[ii].Seg < nsegs))
		    columns[ii].Seg = segs[columns[ii].Seg];
		if ((col[ii].Type == EVD_ShowPins) && (col[ii].PinDef != NULL)) {
		    columns[ii].PinId = npins;
		    parr[npins++] = col[ii].PinDef;
		}
	    }
	    if (npins > 0) {
		Pins.PreSize(npins-1);
		for (ii = 0; ii < npins; ii++) {
		    if (parr[ii] != NULL) {
			EVD_SMSetupPinDef *pinfo = new(BASE_SHMINFO) EVD_SMSetupPinDef();
			pinfo->Init(*(parr[ii]));
			Pins[ii] = *pinfo;
		    }
		}
	    }
	}
    }
}


// The following methods are used to create the shared memory object

void EVD_SMSetupDef::
createColmuns(int numColmums) 
{
    Columns.PreSize(numColmums*EVD_SMSetupColumnSize);
}


void EVD_SMSetupDef::
setNumSegments(int numSegments)
{
    Pins.PreSize(numSegments-1);
}

void EVD_SMSetupDef::
setColumnData(int columnIndex, int segmentID, EVD_SMSetupColumn_t columnData)
{
    EVD_SMSetupColumn_t *columns = (EVD_SMSetupColumn_t *)Columns.GetArray();
    EVD_SMSetupColumn_t& column = columns[columnIndex];
    column = columnData;
    column.Seg = segmentID;
}

void EVD_SMSetupDef::
addBusName(int pinSegmentIndex, int busIndex, const char* busName)
{


    Pins[pinSegmentIndex]->addBusName(busIndex, busName);
}


void EVD_SMSetupDef::
defineNumPins (int pinSegmentIndex, int numPins)
{

    EVD_SMSetupPinDef *pinfo = new(BASE_SHMINFO) EVD_SMSetupPinDef();
    pinfo->defineNumPins(numPins);
    Pins[pinSegmentIndex] = *pinfo;
    
}

void EVD_SMSetupDef::
setPinData (int pinSegmentIndex, int pinDataIndex,  EVD_SetupPinrec_t pinSetupData)
{

    Pins[pinSegmentIndex]->setPinData(pinDataIndex, pinSetupData);
}




void EVD_SMSetupDef::
Zap()
{
    int npins = Pins.LargestDefined() + 1;
    for (int ii = 0; ii < npins; ii++) {
	EVD_SMSetupPinDef *pdef = Pins[ii].dref();
	if (pdef != NULL) {
	    delete pdef;
	    Pins[ii].Zap();
	}
    }
    Pins.Zap();
    Columns.Zap();
    EVD_SMSetupGlobal *global = Global.dref ();
    if (global != NULL) {
	delete global;
	Global.Zap ();
    }
}

/* ***************************************************************************** */
/* EVD_ExecStatus */

EVD_ExecStatus::
EVD_ExecStatus() : BaseSharedObject(), Parent(), NumExecs(0), NumSegs(0), NumLoops(0), LoopsToExecute(0),
		   TransactionCount(0), StatStrs(BASE_SHMINFO, EVD_ES_MaxStatStrs),
		   LabelList(BASE_SHMINFO, 10), LabelArray(BASE_SHMINFO, 10)
{
    // Initialize non-context sensitive fields:
    // (Value does not change from break-point to break-point as PatternDebugTool is executed.)
    Expr *ee = GetExpr(EVD_EX_ExecLimit, TRUE);
    if (ee != NULL)
        ee->Change("1");

    ee = GetExpr(EVD_EX_NumFails, TRUE);
    if (ee != NULL)
        ee->Change("1000");
}

EVD_ExecStatus::
EVD_ExecStatus(const EVD_ExecStatus &other) : BaseSharedObject(), Parent(), NumExecs(0), NumLoops(0), 
			LoopsToExecute(0), NumSegs(0), TransactionCount(0), 
			StatStrs(BASE_SHMINFO, EVD_ES_MaxStatStrs),
			LabelList(BASE_SHMINFO, 10), LabelArray(BASE_SHMINFO, 10)
{
    *this = other;
}

EVD_ExecStatus::
~EVD_ExecStatus()
{
    Zap();
}

EVD_ExecStatus &EVD_ExecStatus::
operator=(const EVD_ExecStatus &other)
{
    Zap();
    const Expr *ee = other.GetExpr(EVD_EX_NumFails);
    if (ee != NULL) {
	Expr *new_ee = AllocExpr(EVD_EX_NumFails);
	*new_ee = *ee;
	Params[EVD_EX_NumFails] = *new_ee;
    }
    ee = other.GetExpr(EVD_EX_ExecLimit);
    if (ee != NULL) {
	Expr *new_ee = AllocExpr(EVD_EX_ExecLimit);
	*new_ee = *ee;
	Params[EVD_EX_ExecLimit] = *new_ee;
    }
    return *this;
}

void EVD_ExecStatus::
Zap()
{
    int ii = 0;
    for (ii = 0; ii < EVD_EX_MaxExecStatCell; ii++) {
	Expr *ee = Params[ii].dref();
	if (ee != NULL) {
	    delete ee;
	    Params[ii].Zap();
	}
    }
    int num_strs = StatStrs.LargestDefined() + 1;
    for (ii = 0; ii < num_strs; ii++)
	StatStrs[ii].free();

    int num_labels = LabelList.LargestDefined() + 1;
    for (ii = 0; ii < num_labels; ii++)
	LabelList[ii].free();
    LabelArray.Zap();
    NumExecs = 0;
    NumLoops = 0;
    NumSegs = 0;
    LoopsToExecute = 0;
}

Expr *EVD_ExecStatus::
AllocExpr(EVD_ExecStatCell which)
{
    if ((which >= 0) && (which < EVD_EX_MaxExecStatCell)) {
	Expr *ee = Params[which].dref();
	if (ee == NULL) {
	    EVO_PatternDebug *parent = Parent.dref();
	    if (parent != NULL) {
		const char *name = EVD_ExecStatCellName(which);
		const SharedString *SStr = EV_CURTP -> GetSharedStringTable ().Submit (EV_PATTERN_DEBUG, name);
		ee = new(BASE_SHMINFO) Expr(*parent, SStr);
	    }
	    else
	    	ee = new(BASE_SHMINFO) Expr();
	    switch (which) {
	        case EVD_EX_RefSeg:
	        case EVD_EX_PatternRow:
		    ee->FixType(EXPR_INTEGER);
		    break;
	        case EVD_EX_NumFails:
	        case EVD_EX_NumLoops:
	        case EVD_EX_IgnoreFail:
	        case EVD_EX_StopCount:
	        case EVD_EX_ExecLimit:
		    ee->FixType(EXPR_UNSIGNED);
		    break;
	        case EVD_EX_EnableStartLabel:
	        case EVD_EX_RunToEnd:
		    ee->FixType(EXPR_BOOLEAN);
		    break;
	        case EVD_EX_StartLabel:
		    ee->FixType(EXPR_STRING);
		    break;
	        case EVD_EX_MaxExecStatCell:
	        default:
		    break;
	    }

	    Params[which] = *ee;
	}
 	return ee;
    }
    return NULL;
}

void EVD_ExecStatus::
SetParent(const EVO_PatternDebug &parent)
{
    Parent = parent;
}

EVO_PatternDebug *EVD_ExecStatus::
GetParent() const
{
    return Parent.dref();
}

unsigned32 EVD_ExecStatus::
GetNumExecs() const
{
    return NumExecs;
}

unsigned32 EVD_ExecStatus::
GetNumSegments() const
{
    return NumSegs;
}

unsigned32 EVD_ExecStatus::
GetTransaction() const
{
    return TransactionCount;
}

Expr *EVD_ExecStatus::
GetExpr(EVD_ExecStatCell which, boolean do_alloc)
{
    if ((which >= 0) && (which < EVD_EX_MaxExecStatCell)) {
	Expr *ee = (do_alloc) ? AllocExpr(which) : Params[which].dref();
	return ee;
    }
    return NULL;
}

const Expr *EVD_ExecStatus::
GetExpr(EVD_ExecStatCell which) const
{
    if ((which >= 0) && (which < EVD_EX_MaxExecStatCell)) {
	const Expr *ee = Params[which].dref();
	return ee;
    }
    return NULL;
}

const char *EVD_ExecStatus::
GetStatusStr(int segn, EVD_ExecStatStrs which) const
{
    if ((segn >= 0) && (segn < NumSegs) && (which >= 0) && (which < EVD_ES_MaxStatStrs)) { 
	int loc = (segn * EVD_ES_MaxStatStrs) + which;
	if (loc < StatStrs.GetSize())
	    return StatStrs[loc].GetStringSafe();
    }
    return "";
}
EVD_ExecMSDCollectMode EVD_ExecStatus::
GetCollectMode()
{
    EVD_PatDebugCollectInfo *collect_info = EV_CURTP -> GetPatDebugCollectInfo();
    return (EVD_ExecMSDCollectMode)collect_info->GetCollectMode();
}

void EVD_ExecStatus::
SetCollectMode(EVD_ExecMSDCollectMode mode)
{
    EVD_PatDebugCollectInfo *collect_info = EV_CURTP -> GetPatDebugCollectInfo();
    collect_info->SetCollectMode((int)mode);
}

boolean EVD_ExecStatus::
IsStartLabelEnabled()
{
    Expr *ee = Params[EVD_EX_EnableStartLabel].dref();
    if (ee != NULL && ee->GetIntValue() != 0)
        return TRUE;
    else
        return FALSE;
}

void EVD_ExecStatus::
SetStartLabelEnabled(boolean status)
{
    Expr *ee = Params[EVD_EX_EnableStartLabel].dref();
    if (ee == NULL)
        ee = GetExpr(EVD_EX_EnableStartLabel, TRUE);

    if (ee != NULL) {
        ee->Jam((int)status);
    }
}

const char* EVD_ExecStatus::
GetStartLabel()
{
    Expr *ee = Params[EVD_EX_StartLabel].dref();
    if (ee != NULL) {
      return ee->GetStringValue();
    }
    return NULL;
}

void EVD_ExecStatus::
SetStartLabel(const char *label)
{
    Expr *ee = Params[EVD_EX_StartLabel].dref();
    if (ee == NULL)
        ee = GetExpr(EVD_EX_StartLabel, TRUE);
        
    if (ee != NULL) {
        if (label != NULL && label[0] != '\0') {
	    char buff[100];
	    sprintf(buff, "\'%s\'", label);
	    ee->Change(buff);
	}
	else
	    ee->Change(label);
    }
}

const char* EVD_ExecStatus::
GetCollectLabel()
{
    EVD_PatDebugCollectInfo *collect_info = EV_CURTP -> GetPatDebugCollectInfo();
    return collect_info->GetCollectLabel();
}

void EVD_ExecStatus::
SetCollectLabel(const char *label)
{
    EVD_PatDebugCollectInfo *collect_info = EV_CURTP -> GetPatDebugCollectInfo();
    collect_info->SetCollectLabel(label);
}

int EVD_ExecStatus::
GetCollectCount()
{
    EVD_PatDebugCollectInfo *collect_info = EV_CURTP -> GetPatDebugCollectInfo();
    int count = collect_info->GetCollectCount();
    if (count > 0)
	return count;
    return 1;
}

void EVD_ExecStatus::
SetCollectCount(const char* count)
{
    EVD_PatDebugCollectInfo *collect_info = EV_CURTP -> GetPatDebugCollectInfo();
    int local_count = atoi(count);
    if (local_count > 0)
	collect_info->SetCollectCount(local_count);
    else
	collect_info->SetCollectCount(1);
}

boolean EVD_ExecStatus::
IsRunToEnd()
{
    Expr *ee = Params[EVD_EX_RunToEnd].dref();
    if (ee != NULL && ee->GetIntValue() != 0)
        return TRUE;
    else
        return FALSE;
}

void EVD_ExecStatus::
SetRunToEnd(boolean status)
{
    Expr *ee = Params[EVD_EX_RunToEnd].dref();
    if (ee == NULL)
        ee = GetExpr(EVD_EX_RunToEnd, TRUE);

    if (ee != NULL) {
        ee->Jam((int)status);
    }
}

unsigned32 EVD_ExecStatus::
GetIgnoreCount()
{
    unsigned32 ignore_count = 0;
    Expr *ee = Params[EVD_EX_IgnoreFail].dref();
    if (ee != NULL) {
 	unsigned32 intVal = ee -> GetIntValue();
	if (intVal != TR_NO_INT)
	    ignore_count = intVal;
    }
    return ignore_count;
}

void EVD_ExecStatus::
SetIgnoreCount(const char* ignore_count)
{
    Expr *ee = Params[EVD_EX_IgnoreFail].dref();
    if (ee == NULL)
        ee = GetExpr(EVD_EX_IgnoreFail, TRUE);

    if (ee != NULL) {
        ee->Change(ignore_count);
    }
}

unsigned32 EVD_ExecStatus::
GetStopCount()
{
    unsigned32 stop_count = 0;
    Expr *ee = Params[EVD_EX_StopCount].dref();
    if (ee != NULL) {
 	unsigned32 intVal = ee -> GetIntValue();
	if (intVal != TR_NO_INT)
	    stop_count = intVal;
    }
    return stop_count;
}

void EVD_ExecStatus::
SetStopCount(const char* stop_count)
{
    Expr *ee = Params[EVD_EX_StopCount].dref();
    if (ee == NULL)
        ee = GetExpr(EVD_EX_StopCount, TRUE);

    if (ee != NULL) {
        ee->Change(stop_count);
    }
}

int EVD_ExecStatus::
GetPatternRow()
{
    int pattern_row = -1;
    Expr *ee = Params[EVD_EX_PatternRow].dref();
    if (ee != NULL) {
 	int intVal = ee -> GetIntValue();
	if (intVal != TR_NO_INT)
	    pattern_row = intVal;
    }
    return pattern_row;
}

void EVD_ExecStatus::
SetPatternRow(const char* pattern_row)
{
    Expr *ee = Params[EVD_EX_PatternRow].dref();
    if (ee == NULL)
        ee = GetExpr(EVD_EX_PatternRow, TRUE);

    if (ee != NULL) {
        ee->Change(pattern_row);
    }
}

int EVD_ExecStatus::
GetNumLabels()
{
    return LabelList.LargestDefined() + 1;
}

const char** EVD_ExecStatus::
GetLabelArray()
{
    LabelArray.Zap();
    int num_labels = GetNumLabels();
    for (int ii = 0; ii < num_labels; ii++) {
      LabelArray[ii] = (intptr_t)LabelList[ii].dref(); // 32_to_64_porting
    }
    return (const char**) LabelArray.GetArray();
}

unsigned32 EVD_ExecStatus::
ReadyExecution(unsigned32 &nfails)
{
    NumExecs = 0;
    NumLoops = 0;
    LoopsToExecute = 1;
    nfails = 1000;
    const Expr *ee = Params[EVD_EX_NumFails].dref();
    if (ee != NULL) {
	unsigned32 nf = ee -> GetIntValue();
	if (nf != TR_NO_INT)
	    nfails = nf;
    }
    ee = Params[EVD_EX_ExecLimit].dref();
    if (ee != NULL) {
        unsigned32 nexecs = ee -> GetIntValue();
        if (nexecs != TR_NO_INT)
            LoopsToExecute = nexecs;
    }
    return LoopsToExecute;
}

void EVD_ExecStatus::
IncrementExecs(boolean )
{
    NumExecs++;
    EVO_PatternDebug *parent = GetParent();
    if (parent != NULL) {
        char buff[128];
        sprintf (buff, "Processing Execution");
        int mnum = parent-> PutMessageStr(buff);
        parent->Notify(-1, EVD_StatusMessage, 0, mnum);
    }
}

void EVD_ExecStatus::
DebugDump(FILE *fp, int indent) const
{
    if (fp == NULL)
	fp = stdout;
    const EVO_PatternDebug *parent = GetParent();
    fprintf(fp, "%sExecStatus sub-class for EVO_PatternDebug %s\n", evInd(indent), 
			(parent != NULL) ? parent->GetFullName() : "(null)");
    fprintf(fp, "%sNumExecs = %d, NumSegs = %d, TransactionCount = %d\n\n", evInd(indent+1),
			GetNumExecs(), GetNumSegments(), GetTransaction()); 
    int ii = 0;
    for (ii = 0; ii < EVD_EX_MaxExecStatCell; ii++) {
	const Expr *ee = GetExpr(EVD_ExecStatCell(ii));
	if (ee != NULL)
	     fprintf(fp, "%s%20s = %s\n", evInd(indent+1), 
		EV_NS(EVD_ExecStatCellName(EVD_ExecStatCell(ii))), EV_NS(ee->Id()));
    }
    fprintf(fp, "\n%s%20s  %10s  %40s  %10s\n", evInd(indent+1), 
		EV_NS(EVD_ExecStatStrsName(EVD_ES_Segment)),
		EV_NS(EVD_ExecStatStrsName(EVD_ES_Count)),
		EV_NS(EVD_ExecStatStrsName(EVD_ES_Location)),
		EV_NS(EVD_ExecStatStrsName(EVD_ES_NFails)));
    fprintf(fp, "%s--------------------  ----------  ----------------------------------------  ----------\n",
		evInd(indent+1));
    for (ii = 0; ii < NumSegs; ii++)
	fprintf(fp, "%s%20s  %10s  %40s  %10s\n", evInd(indent+1),
		GetStatusStr(ii, EVD_ES_Segment),
		GetStatusStr(ii, EVD_ES_Count),
		GetStatusStr(ii, EVD_ES_Location),
		GetStatusStr(ii, EVD_ES_NFails));
    fprintf(fp, "\n");
}
