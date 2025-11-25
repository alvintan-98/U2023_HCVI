/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// @file 
/// @brief Defines WaveformTable related model support objects and associated @ref ModelSupport APIs.
/// @ingroup ModelSupport

#include <string>
#include <vector>
#include <map>
#include <cstring>
#include <memory>

// ***************************************************************************** 
// Waveform / Waveshape support

/// Enumeration for the type of translation table
enum UTL_TableWFType {
    UTL_DriveWFType,          ///< Drive Translation Table
    UTL_CompareWFType,        ///< Compare Translation Table
    UTL_AllWFTypes            ///< Last enumeration identifying the number of entries
};

/// Entry state categories for drive waveforms. The drive entry state is the implied state of the driver at the beginning of a drive waveform definition.
enum UTL_DriveTIEntries {
    /// @cond INTERNAL
    UTL_DriveTS,
    /// @endcond
    UTL_EnterUnknown,         ///< The state of the driver is unknown.
    UTL_EnterPrevious,        ///< The state of the driver is determined by the previous cycle. The driver is either 1) "On" and "Low", 2) "On" and "High", or 3) "Off".
    UTL_EnterLow,             ///< It implies that the state of the driver is "On" and "Low" at the point of entry for this waveform definition
    UTL_EnterHigh,            ///< It implies that the state of the driver is "On" and "High" at the point of entry for this waveform definition
    UTL_EnterOff,             ///< It implies that the state of the driver is "Off" at the point of entry for this waveform definition
    UTL_NumDriveEnters        ///< Last enumeration identifying the number of entries
};

/// Entry state categories for compare waveforms. The compare entry state is the implied state of the comparator at the beginning of the compare waveform definition.
enum UTL_CompareTIEntries {
    /// @cond INTERNAL
    UTL_CompareTS,
    /// @endcond
    UTL_EnterNone,            ///< It implies that there is no active compare at the entry of the waveform definition
    UTL_EnterOpenLow,         ///< It implies that the state of the comparator is an active "Low" (window) at the point of entry for this waveform definition.
    UTL_EnterOpenHigh,        ///< It implies that the state of the comparator is an active "High" (window) at the point of entry for this waveform definition.
    UTL_EnterOpenData,        ///< It implies that the state of the comparator is an active "Low" or "High" (windonw), depending on data, at the point of entry for this waveform definition.
    UTL_EnterOpenFloat,       ///< It implies that the state of the comparator is a "Float" (window) at the point of entry for this waveform definition.
    UTL_NumCompareEnters      ///< Last enumeration identifying the number of entries
};

// May17,04 When increasing elements in enum please update corresponding bit-fields as well.
/// Enumeration for the type of waveform event/edge.
enum UTL_EdgeType {
    UTL_NoEdgeType      = 0x0,                               ///< An initial state of "no definition"
    UTL_DriveEdge       = 0x1,                               ///< A driver data edge, either "Low" or "High"
    UTL_OnEdge          = 0x2,                               ///< A driver IO "On" edge
    UTL_CompareEdge     = 0x4,                               ///< A compare edge
    UTL_OffEdge         = 0x8,                               ///< A driver IO "Off" edge

    UTL_IOEdge          = (UTL_OnEdge      | UTL_OffEdge),   ///< A driver IO edge, either "On" or "Off"
    UTL_OnDriveEdge     = (UTL_DriveEdge   | UTL_OnEdge),    ///< A combined driver IO and driver data edge, either "On and drive Low" or "On and drive High"
    UTL_OffCompareEdge  = (UTL_CompareEdge | UTL_OffEdge),   ///< A combined driver IO and compare data edge, either "Off and compare Low", "Off and compare Float", or "Off and compare High"
    UTL_AllDriveEdge    = (UTL_IOEdge      | UTL_DriveEdge)  ///< A mask containing all edge types
};

// ***************************************************************************** 
// UTL_StateType
//   Master event enumeration. Multiple library routines contail a 'C' struct that
//   is indexed by this enumeration so please change it with caution.

/// Enumeration for each of the state types (events) that can be used in a waveform definition
enum UTL_StateType {
    UTL_FIRST_STATE = 0,           ///< initial state / no definition

    /* Drive transitions */
    UTL_DR_H = 1,                  ///< drive high
    UTL_DR_H_IF1 = 2,              ///< drive high if the pattern data is a one
    UTL_DR_H_IFON = 3,             ///< drive high if the driver is on
    UTL_DR_H_IFON_IF1 = 4,         ///< drive high if the driver is on and the pattern data is a one
    UTL_DR_L = 5,                  ///< drive low
    UTL_DR_L_IF0 = 6,              ///< drive low if the pattern data is a zero
    UTL_DR_L_IFON = 7,             ///< drive low if the driver is on
    UTL_DR_L_IFON_IF0 = 8,         ///< drive low if the driver is on and the pattern data is a zero
    UTL_DR_D = 9,                  ///< drive pattern data 0
    UTL_DR_D_IFON = 10,            ///< drive pattern data if the driver is on
    UTL_DR_DNOT = 11,              ///< drive inverted pattern data 0
    UTL_DR_DNOT_IFON = 12,         ///< drive inverted pattern data if the driver is on
    UTL_DR_OFF = 13,               ///< driver off - tristate
    UTL_DR_P = 14,                 ///< drive data from previous cycle
    UTL_DR_SET_H = 15,             ///< set driver to high even though the driver is off - a latent state
    UTL_DR_SET_H_IF1 = 16,         ///< set driver to high if the pattern data is a one even though the driver is off - a latent state
    UTL_DR_SET_L = 17,             ///< set driver to low even though the driver is off - a latent state
    UTL_DR_SET_L_IF0 = 18,         ///< set driver to low if the pattern data is a zero even though the driver is off - a latent state
    UTL_DR_SET_D = 19,             ///< set driver to pattern data even though the driver is off - a latent state
    UTL_DR_SET_DNOT = 20,          ///< set driver to inverted pattern data even though the driver is off - a latent state

    /* Compare transitions */
    UTL_CP_D = 21,                 ///< edge compare for pattern data
    UTL_CP_H_IF1 = 22,             ///< edge compare for a high if the pattern data is a one
    UTL_CP_L_IF0 = 23,             ///< edge compare for a low if the pattern data is a zero
    UTL_CP_F = 24,                 ///< edge compare for float

    /* Window compares (for duration between open and close) */
    UTL_CP_OPEN_D = 25,            ///< open window data (compare low, float, or high depending on pattern data)
    UTL_CP_CLOSE_D = 26,           ///< close window data (also used as a generic close regardless of the open window event)
    UTL_CP_OPEN_F = 27,            ///< open window float (compare for float, regardless of pattern data)
    UTL_CP_CLOSE_F = 28,           ///< close window float
    UTL_CP_OPEN_FNOT = 29,         ///< open window valid (compare for not float, either low or high regardless of pattern data)
    UTL_CP_CLOSE_FNOT = 30,        ///< close window valid

    UTL_XCARE = 31,                ///< Don't care if driving or not, or at what level

    UTL_NO_STATE = 32,             ///< No transition present

    UTL_CP_H = 33,		   ///< compare high
    UTL_CP_L = 34,		   ///< compare low
    UTL_CP_OPEN_H = 35,	           ///< open compare window high
    UTL_CP_CLOSE_H = 36,	   ///< close compare window high
    UTL_CP_OPEN_L = 37,	           ///< open compare window low
    UTL_CP_CLOSE_L = 38,	   ///< close compare window low
    UTL_ECP_OPEN_L = 39,	   ///< Open extended window low
    UTL_ECP_OPEN_D = 40,	   ///< Open extended window data
    UTL_ECP_OPEN_H = 41,	   ///< Open extended window high
    UTL_ECP_CLOSE = 42,	           ///< Close extended window
    UTL_CP_CONT_H = 43,	           ///< continue open window high
    UTL_CP_CONT_L = 44,	           ///< continue open window low
    UTL_CP_CONT_F = 45,	           ///< continue open window float
    UTL_CP_CONT_FNOT = 46,	   ///< continue open window valid level

    UTL_CP_D2 = 47,                ///< compare for pattern data 2
    UTL_CP_D3 = 48,                ///< compare for pattern data 3
    UTL_CP_OPEN_D2 = 49,           ///< open a window and compare for pattern data 2

    UTL_CP_D_HOLD = 50,            ///< compare for hold data vs. setup data
    UTL_CP_L_HOLD = 51,            ///< compare for hold low vs. setup low
    UTL_CP_H_HOLD = 52,            ///< compare for hold high vs. setup high
    UTL_DR_V = 53,                 ///< drive a specific voltage level - currently unimplimented
    UTL_CP_DNOT = 54,              ///< compare for inverted pattern data
    UTL_CP_FNOT = 55,              ///< compare for not float - high or low regardless of pattern data

    UTL_DR_D3_NOT = 56,            ///< drive for pattern data 3 (invert)
    UTL_CP_D2_NOT = 57,            ///< compare for pattern data 2 (invert)
    UTL_CP_D3_NOT = 58,            ///< compare for pattern data 3 (invert)
    UTL_SPARE_STATE_59 = 59,       ///< a temp unknown state place holder, so 59 is defined

    UTL_RESP_XCARE = 60,	   ///< unknown state / unable to resolve

    UTL_DR_D2 = 61,                ///< drive pattern data 2
    UTL_DR_D2_NOT = 62,            ///< drive pattern data 2 (invert)
    UTL_DR_D3 = 63,                ///< drive pattern data 3

    /// @cond INTERNAL
				          /* The following are ored on bits that are used to facilitate the UI */
    UTL_EDGE_MARK 		= 0x40,	  /* 64: edge marker */
    UTL_PERIOD_MARK		= 0x80,   /* 128: period marker */
    UTL_CONTINUE		= 0xC0,
    UTL_LAST_STATE		= 0xFF
    /// @endcond
};

// ***************************************************************************** 
// Set of global funtions for determining different aspects of the supplied
// UTL_StateType

/// Support function for determining attributes of the UTL_StateType. The function returns the data-insensitive UTL_StateType given a data-sensitive UTL_StateType and a data level (0,1 for low or high)
UTL_StateType UTL_DataState       (UTL_StateType state, int DataLevel);

/// Support function for determining attributes of the UTL_StateType. The function will return true if the event can change as a function of data.
bool          UTL_IsDataSensitive (UTL_StateType state);

/// Support function for determining attributes of the UTL_StateType. The function will return true if the event is a compare window event
bool          UTL_IsWindowEvent   (UTL_StateType state);

/// Support function for determining attributes of the UTL_StateType. The function will return true if the event is a drive event
bool          UTL_HasDrive        (UTL_StateType state);

/// Support function for determining attributes of the UTL_StateType. The function will return true if the event is a compare event
bool          UTL_HasCompare      (UTL_StateType state);

/// Support function for determining attributes of the UTL_StateType. The function will return true if the event is drive off or on event
bool          UTL_HasIO           (UTL_StateType state);

/// Support function for determining attributes of the UTL_StateType. The function will return true if the event causes a driver on (combination events included)
bool          UTL_IsDriverON      (UTL_StateType state);

/// Support function for determining attributes of the UTL_StateType. The function will return true if the event causes a driver off
bool          UTL_IsDriverOFF     (UTL_StateType state);

/// Support function for determining attributes of the UTL_StateType. The function will return true if the event is a complement data event
bool          UTL_IsComplement    (UTL_StateType state);

/// Support function for determining attributes of the UTL_StateType. The function will return the event data number or zero if it is not a data event
int           UTL_DataNum         (UTL_StateType state);

/// @cond INTERNAL
bool          UTL_HasDMSDCompare  (UTL_StateType state);
UTL_StateType UTL_DMSDDataState   (UTL_StateType state, int DataLevel);
/// @endcond

/// The function will return the name of the state type.
const char   *UTL_StateName      (UTL_StateType);

/// The function will return the name of the state type.
const char   *UTL_StateNameShort (UTL_StateType, UTL_EdgeType);

/// The function will return a state type given a state type name. It will return UTL_LAST_STATE in case the provided name is invalid.
UTL_StateType UTL_NameToState    (char *);

// ***************************************************************************** 
/// The following are container classes provided to store Waveform lookup tables.
/// Any given hardware waveset (combination of marker events) is proceeded by
/// an Entry state of which there are five possible entry states for both drive
/// and compare indicated in the UTL_DriveTIEntries and UTL_CompareTIEntries enums
/// above. Once the five possible waveforms are filtered and improper ones removed
/// the result is that there typically will be multiple waveset that have the same
/// effective set of events. So the container classes support two layers, one is
/// a grouping based off common waveform and another is the independent nodes
/// that can contain user information. The classes expect that the instrument
/// specific data will be derived from the UTL_BaseWaveformData class.<br>
// ***************************************************************************** 
/// 
// ***************************************************************************** 
/// The UTL_BaseWaveformData class will store an array of UTL_StateType events
/// in the form of a string. The services for setting are reading events show
/// actual hardware events. The stored stream has an extra event in index zero
/// as space for an Entry state.

class UTL_BaseWaveformData {
    public:
	UTL_BaseWaveformData();
	UTL_BaseWaveformData(const UTL_BaseWaveformData &);
	virtual ~UTL_BaseWaveformData();

	UTL_BaseWaveformData &operator = (const UTL_BaseWaveformData &);

	int NumEvents() const;
	void AddEvents(const UTL_StateType *Arr, int num_events);	///< Will replace any existing events
	UTL_StateType GetEvent(int num) const;				///< Index zero is the first real event

	const char *GetEventString() const;				///< Contains entry state in first character of string
    private:
	std::string Events;						// This is in hardware terms, not lookup terms
	virtual void CopyData(const UTL_BaseWaveformData &);		// Used by copy constructor and operator =
};

// ***************************************************************************** 

class UTL_UniqueWaveform {
    public:
	UTL_UniqueWaveform(int id = -1, const char *events = NULL);
    UTL_UniqueWaveform(const UTL_UniqueWaveform &);

	~UTL_UniqueWaveform();

	UTL_UniqueWaveform &operator = (const UTL_UniqueWaveform &);
	const UTL_BaseWaveformData &operator[] (int) const;

	void AddWaveform(const UTL_BaseWaveformData &);			///< This method will add the new entry to the end of the list
	int GetNumWaveforms() const;

	void SetID(int id);
	int GetID() const;

	void SetEventString(const char *);
	const char *GetEventString() const;				///< Includes entry state, translated waveform
    private:
	int WFID;
	std::string Events;
	std::vector<const UTL_BaseWaveformData *> BaseWFs;
};

// ***************************************************************************** 

/// The UTL_WaveformLib stores all the waveforms
class UTL_WaveformLib {
    public:
	UTL_WaveformLib(UTL_TableWFType type = UTL_DriveWFType);
	UTL_WaveformLib(const UTL_WaveformLib &);
	~UTL_WaveformLib();

	UTL_WaveformLib &operator = (const UTL_WaveformLib &);
	const UTL_UniqueWaveform &operator[] (int) const;

	/// Returns number of unique waveforms
	int GetNumWaveforms() const;

	/// Adds a waveform to the library and returns the number of valid waveforms. It will delete the waveform upon destruction (takes ownership)
	int AddWaveform(UTL_BaseWaveformData &);

	/// Will submit all unique waveforms to Unison Validate services. The user_name is used to display waveform availability in the PatternSetupTool.
	void SubmitToUnison(int hwtype, const char *user_name) const;
    private:
        struct ltstr { bool operator()(const char* s1, const char* s2) const { return strcmp(s1, s2) < 0; } }; 

	UTL_TableWFType Type;						// type of waveform storage
	std::vector<std::unique_ptr<UTL_UniqueWaveform>> UniqueWFs;			// array of arrays, sorted by waveform event
	std::vector<UTL_BaseWaveformData *> BaseWFs;			// unique waveforms so they can be deleted by this class
	std::map<const char *, int, ltstr> Lookup;			// waveform to index lookup

	int ObtainUniqueWF(const char *events, UTL_BaseWaveformData &wf);
	void Zap();
};

/// @cond INTERNAL
// ***************************************************************************** 
// UDIG Event states supported by ascii/tool
namespace UTLEventState
{
    // valid event state type
    bool ValidEntry  (UTL_StateType state);
    bool ValidDrive  (UTL_StateType state);
    bool ValidCompare(UTL_StateType state);
    bool Valid       (UTL_StateType state);

    // return the data number 0 ~ n if the state is valid, -1 if invalid
    //  e.g. 2 if UTL_DR_D2
    int DataNum(UTL_StateType state);

    // if fullname is false, return names without the Drive/Compare prefix
    //  e.g. Data if DriveData or CompareData

    // valid state name list
    //  return all states if numData is less than 0
    //  return states which data number is less than and equal to numData otherwise
    typedef std::vector<const char *> NameList;
    void GetEntryStates  (NameList &names, bool fullname = true, int numData = -1);
    void GetDriveStates  (NameList &names, bool fullname = true, int numData = -1);
    void GetCompareStates(NameList &names, bool fullname = true, int numData = -1);
    void GetStates       (NameList &names, bool fullname = true, int numData = -1);

    const char   *StateName(UTL_StateType state, bool fullname = true);
    UTL_StateType NameToState(const char *name, UTL_TableWFType wftype = UTL_AllWFTypes);
}
/// @endcond
