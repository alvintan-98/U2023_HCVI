//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// serdes.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The generic SERDES instrument driver defines the APIs for all the SERDES physical instrument drivers.
// The stratigy is to have the generic driver provide the superset of all SERDES functions, and have the phyical
// drivers ignore APIs that they cannot support.
// This module implements a set of VI properties that represent atomic parameters to a VI instrument,
// amd a set of APIs that breakdown a users function into property values.  The physical driver then builds
// a hardware manipulation APIs from the properties.
// The scheme allows for a totally general mapping from user generic APIs to physical APIs (whatever they might be).
//
// IMPLEMENTATION:
// Data classes:
// UTL_SERDES_PR is the set of SERDES properties which represent the values that define the state of any VI pin.
// SERDES parameter enums which work with the generic APIs.
// UTL_SERDES class contains the API for unison users.
// Initializes property names and IDs for generic and all physical drivers.
// All generic APIs.
//
// 2011-03-10 -jhanson
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <dev/UTLFocusCalSupport.h>
#include <dev/UTL_ModelSupport.h>
#include <corelib/caldata/CalData.h>
#include <corelib/caldata/CalFile.h>
#include <UnisonDriver.h>
#include <BaseObjSupport.h>
#include <UTLWaitTimeCollector.h>
#include <iomanip>

#include "target_name.h"

#define DEBUG_FLAG false

#ifndef EV_NS
#define EV_NS(str) ((str != NULL) ? str : "(null)")
#endif

const   char *SERDES_VERSION    =   BUILD_ID;

namespace UTL {
  //-------------------------------------------------------------------------------------------------
  // SERDES Class Singleton - It is through this singleton instance that user accesses all driver methods.
  //-------------------------------------------------------------------------------------------------
  UTL_SERDES SERDES; // useless since all methods are static be still define for completeness
}

//-------------------------------------------------------------------------------------------------
// Static pointers to manager instances
//-------------------------------------------------------------------------------------------------
extern UTL_PROPERTY_MANAGER *serdesPM;     // Defined / initialized in serdes_driver.cpp
extern UTL_WAVEFORM_MANAGER *serdesWMPtr;  // Defined / initialized in serdes_driver.cpp
static UTL_SERDES_SEQUENCE *lastSequencePtr = NULL;

//-------------------------------------------------------------------------------------------------
// Start of SERDES Application Programming Interface
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------------------------------------
UTL_SERDES::UTL_SERDES (void)
{
    // Intentionally kept blank
} // UTL_SERDES::UTL_SERDES ()

//-------------------------------------------------------------------------------------------------
// Destructor
//-------------------------------------------------------------------------------------------------
UTL_SERDES::~UTL_SERDES (void)
{
    // Intentionally kept blank
} // UTL_SERDES::~UTL_SERDES ()

//-------------------------------------------------------------------------------------------------
// *********************** Start of Generic API **************************************************
//-------------------------------------------------------------------------------------------------
// *****************************************************************************
// 1. SERDES CONNECTION
// *****************************************************************************
//-------------------------------------------------------------------------------------------------
// Makes a connection for specified Pins using passed Path
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::Connect (const PinML& Pins, const SerdesConnectPathS& Path)
{
    IDRIVER_TRACE();
    const ConnectStateM1D ConnectState(Pins.GetNumPins(), CONNECT_ON);
    if (Path == SERDES_DCL_TO_DUT) {
        UTL_SERDES_CONNECT_SETUP_STRUCT connectStruct (UTL_SERDES_CONNECT_DUT_TASK, ConnectState);
        serdesPM->WriteProperty(UTL_SERDES_PR_CONNECT_SETUP, Pins, connectStruct);
    }
    else if (Path == SERDES_DCL_AC_TO_DUT) {
        UTL_SERDES_CONNECT_SETUP_STRUCT connectStruct (UTL_SERDES_CONNECT_AC_TASK, ConnectState);
        serdesPM->WriteProperty(UTL_SERDES_PR_CONNECT_SETUP, Pins, connectStruct);
    }
    else if (Path == SERDES_DCL_DC_TO_DUT) {
        UTL_SERDES_CONNECT_SETUP_STRUCT connectStruct (UTL_SERDES_CONNECT_DC_TASK, ConnectState);
        serdesPM->WriteProperty(UTL_SERDES_PR_CONNECT_SETUP, Pins, connectStruct);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Connect path invalid", NO_SITES, UTL_VOID, __FILE__, __LINE__);

} // UTL_SERDES::Connect ()

//-------------------------------------------------------------------------------------------------
// Disconnects an existing connection for specified Pins
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::Disconnect (const PinML& Pins, const SerdesConnectPathS& Path)
{
    IDRIVER_TRACE();
    const ConnectStateM1D ConnectState(Pins.GetNumPins(), CONNECT_OFF);
    if (Path == SERDES_DCL_TO_DUT) {
        UTL_SERDES_CONNECT_SETUP_STRUCT connectStruct (UTL_SERDES_CONNECT_DUT_TASK, ConnectState);
        serdesPM->WriteProperty(UTL_SERDES_PR_CONNECT_SETUP, Pins, connectStruct);
    }
    else if (Path == SERDES_DCL_AC_TO_DUT) {
        UTL_SERDES_CONNECT_SETUP_STRUCT connectStruct (UTL_SERDES_CONNECT_AC_TASK, ConnectState);
        serdesPM->WriteProperty(UTL_SERDES_PR_CONNECT_SETUP, Pins, connectStruct);
    }
    else if (Path == SERDES_DCL_DC_TO_DUT) {
        UTL_SERDES_CONNECT_SETUP_STRUCT connectStruct (UTL_SERDES_CONNECT_DC_TASK, ConnectState);
        serdesPM->WriteProperty(UTL_SERDES_PR_CONNECT_SETUP, Pins, connectStruct);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Connect path invalid", NO_SITES, UTL_VOID, __FILE__, __LINE__);

} // UTL_SERDES::Disconnect ()

//-------------------------------------------------------------------------------------------------
// Gets the connection state for passed Pin and Path
//-------------------------------------------------------------------------------------------------
ConnectStateM1D UTL_SERDES::GetConnectState (const PinML& Pins, const SerdesConnectPathS& Path)
{
    IDRIVER_TRACE();
    ConnectStateM1D ConnectState(Pins.GetNumPins());
    if (Path == SERDES_DCL_TO_DUT) {
        UTL_SERDES_CONNECT_RESULT_STRUCT connectStruct (UTL_SERDES_CONNECT_DUT_TASK, ConnectState);
        serdesPM->GetProperty(UTL_SERDES_PR_CONNECT_SETUP, Pins, connectStruct);
    }
    else if (Path == SERDES_DCL_AC_TO_DUT) {
        UTL_SERDES_CONNECT_RESULT_STRUCT connectStruct (UTL_SERDES_CONNECT_AC_TASK, ConnectState);
        serdesPM->GetProperty(UTL_SERDES_PR_CONNECT_SETUP, Pins, connectStruct);
    }
    else if (Path == SERDES_DCL_DC_TO_DUT) {
        UTL_SERDES_CONNECT_RESULT_STRUCT connectStruct (UTL_SERDES_CONNECT_DC_TASK, ConnectState);
        serdesPM->GetProperty(UTL_SERDES_PR_CONNECT_SETUP, Pins, connectStruct);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Connect path invalid", NO_SITES, UTL_VOID, __FILE__, __LINE__);

    return ConnectState;
} // UTL_SERDES::GetConnectState ()


// *****************************************************************************
// 2. SERDES PIN MODE
// *****************************************************************************
//-------------------------------------------------------------------------------------------------
// Sets the drive mode for passed Pin (single mode value for one or more pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetDriveMode (const PinML& Pins, const SerdesDrvModeM& Mode)
{
    SerdesDrvModeM1D a_Mode (Pins.GetNumPins(), Mode);
    SetDriveMode (Pins, a_Mode);
} // UTL_SERDES::SetDriveMode ()

//-------------------------------------------------------------------------------------------------
// Sets the drive mode for passed Pins (different mode value for one or more pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetDriveMode (const PinML& Pins, const SerdesDrvModeM1D& Modes)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_DRVMODE, Pins, Modes);
} // UTL_SERDES::SetDriveMode ()

//-------------------------------------------------------------------------------------------------
// Gets the drive mode for passed Pin (for single pin)
//-------------------------------------------------------------------------------------------------
SerdesDrvModeM UTL_SERDES::GetDriveMode (const PinM& Pin)
{
    return GetDriveMode ((const PinML) Pin)[0];
} // UTL_SERDES::GetDriveMode ()

//-------------------------------------------------------------------------------------------------
// Gets the drive mode array for passed Pins (for one or more pin)
//-------------------------------------------------------------------------------------------------
SerdesDrvModeM1D UTL_SERDES::GetDriveMode (const PinML& Pins)
{
    IDRIVER_TRACE();
    SerdesDrvModeM1D DriveMode(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_DRVMODE, Pins, DriveMode);
    return DriveMode;
} // UTL_SERDES::GetDriveMode ()

//-------------------------------------------------------------------------------------------------
// Sets the compare mode for passed Pin (single mode value for one or more pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetCompareMode (const PinML& Pins, const SerdesCmpModeM& Mode)
{
    SerdesCmpModeM1D a_Mode (Pins.GetNumPins(), Mode);
    SetCompareMode (Pins, a_Mode);
} // UTL_SERDES::SetCompareMode ()

//-------------------------------------------------------------------------------------------------
// Sets the compare mode for passed Pins (different mode value for one or more pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetCompareMode (const PinML& Pins, const SerdesCmpModeM1D& Modes)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_CMPMODE, Pins, Modes);
} // UTL_SERDES::SetCompareMode ()

//-------------------------------------------------------------------------------------------------
// Gets the compare mode for passed Pin (for single pin)
//-------------------------------------------------------------------------------------------------
SerdesCmpModeM UTL_SERDES::GetCompareMode (const PinM& Pin)
{
    return GetCompareMode ((const PinML) Pin)[0];
} // UTL_SERDES::GetCompareMode ()

//-------------------------------------------------------------------------------------------------
// Gets the compare mode array for passed Pins (for one or more pin)
//-------------------------------------------------------------------------------------------------
SerdesCmpModeM1D UTL_SERDES::GetCompareMode (const PinML& Pins)
{
    IDRIVER_TRACE();
    SerdesCmpModeM1D CompareMode(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_CMPMODE, Pins, CompareMode);
    return CompareMode;
} // UTL_SERDES::GetCompareMode ()

//-------------------------------------------------------------------------------------------------
// Sets the load mode for passed Pin (single mode value for one or more pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetLoadMode (const PinML& Pins, const SerdesLoadModeM& Mode)
{
    SerdesLoadModeM1D a_Mode (Pins.GetNumPins(), Mode);
    SetLoadMode (Pins, a_Mode);
} // UTL_SERDES::SetLoadMode ()

//-------------------------------------------------------------------------------------------------
// Sets the load mode for passed Pins (different mode value for one or more pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetLoadMode (const PinML& Pins, const SerdesLoadModeM1D& Modes)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_LOADMODE, Pins, Modes);
} // UTL_SERDES::SetLoadMode ()

//-------------------------------------------------------------------------------------------------
// Gets the load mode for passed Pin (for single pin)
//-------------------------------------------------------------------------------------------------
SerdesLoadModeM UTL_SERDES::GetLoadMode (const PinM& Pin)
{
    return GetLoadMode ((const PinML) Pin)[0];
} // UTL_SERDES::GetLoadMode ()

//-------------------------------------------------------------------------------------------------
// Gets the load mode array for passed Pins (for one or more pin)
//-------------------------------------------------------------------------------------------------
SerdesLoadModeM1D UTL_SERDES::GetLoadMode (const PinML& Pins)
{
    IDRIVER_TRACE();
    SerdesLoadModeM1D LoadMode(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_LOADMODE, Pins, LoadMode);
    return LoadMode;
} // UTL_SERDES::GetLoadMode ()

//-------------------------------------------------------------------------------------------------
// Sets the common mode for passed Pin (single mode value for one or more pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetCommonMode (const PinML& Pins, const SerdesCommonModeM& Mode)
{
    SerdesCommonModeM1D a_Mode (Pins.GetNumPins(), Mode);
    SetCommonMode (Pins, a_Mode);
} // UTL_SERDES::SetCommonMode ()

//-------------------------------------------------------------------------------------------------
// Sets the common mode for passed Pins (different mode value for one or more pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetCommonMode (const PinML& Pins, const SerdesCommonModeM1D& Modes)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_COMMONMODE, Pins, Modes);
} // UTL_SERDES::SetCommonMode ()

//-------------------------------------------------------------------------------------------------
// Gets the common mode for passed Pin (for single pin)
//-------------------------------------------------------------------------------------------------
SerdesCommonModeM UTL_SERDES::GetCommonMode (const PinM& Pin)
{
    return GetCommonMode ((const PinML) Pin)[0];
} // UTL_SERDES::GetCommonMode ()

//-------------------------------------------------------------------------------------------------
// Gets the common mode array for passed Pins (for one or more pin)
//-------------------------------------------------------------------------------------------------
SerdesCommonModeM1D UTL_SERDES::GetCommonMode (const PinML& Pins)
{
    IDRIVER_TRACE();
    SerdesCommonModeM1D CommonMode(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_COMMONMODE, Pins, CommonMode);
    return CommonMode;
} // UTL_SERDES::GetCommonMode ()

//-------------------------------------------------------------------------------------------------
// Sets the jitter mode for passed Pin (single mode value for one or more pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetJitterMode (const PinML& Pins, const SerdesJitterModeM& Mode)
{
    SerdesJitterModeM1D a_Mode (Pins.GetNumPins(), Mode);
    SetJitterMode (Pins, a_Mode);
} // UTL_SERDES::SetJitterMode ()

//-------------------------------------------------------------------------------------------------
// Sets the jitter mode for passed Pins (different mode value for one or more pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetJitterMode (const PinML& Pins, const SerdesJitterModeM1D& Modes)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_JITTERMODE, Pins, Modes);
} // UTL_SERDES::SetJitterMode ()

//-------------------------------------------------------------------------------------------------
// Gets the jitter mode for passed Pin (for single pin)
//-------------------------------------------------------------------------------------------------
SerdesJitterModeM UTL_SERDES::GetJitterMode (const PinM& Pin)
{
    return GetJitterMode ((const PinML) Pin)[0];
} // UTL_SERDES::GetJitterMode ()

//-------------------------------------------------------------------------------------------------
// Gets the jitter mode array for passed Pins (for one or more pin)
//-------------------------------------------------------------------------------------------------
SerdesJitterModeM1D UTL_SERDES::GetJitterMode (const PinML& Pins)
{
    IDRIVER_TRACE();
    SerdesJitterModeM1D JitterMode(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_JITTERMODE, Pins, JitterMode);
    return JitterMode;
} // UTL_SERDES::GetJitterMode ()

//-------------------------------------------------------------------------------------------------
// Sets the jitter mode for passed Pin (single mode value for one or more pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetJitterMode (const PinML& Pins, const SerdesJitterModeM& Mode, const StringM& Control)
{
    SerdesJitterModeM1D a_Mode (Pins.GetNumPins(), Mode);
    StringM1D a_Control (Pins.GetNumPins(), Control);
    SetJitterMode (Pins, a_Mode, a_Control);
} // UTL_SERDES::SetJitterMode ()

//-------------------------------------------------------------------------------------------------
// Sets the jitter mode for passed Pins (different mode value for one or more pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetJitterMode (const PinML& Pins, const SerdesJitterModeM1D& Modes, const StringM1D& Controls)
{
    IDRIVER_TRACE();
    UTL_SERDES_JITTER_CONTROL_STRUCT jitterStruct(Modes, Controls);
    serdesPM->WriteProperty(UTL_SERDES_PR_JITTER_WITH_CONTROL, Pins, jitterStruct);
} // UTL_SERDES::SetJitterMode ()

//-------------------------------------------------------------------------------------------------
// Gets the jitter mode for passed Pin (for single pin)
//-------------------------------------------------------------------------------------------------
SerdesJitterModeM UTL_SERDES::GetJitterMode (const PinM& Pin, StringM& Control)
{	
    IDRIVER_TRACE();
    SerdesJitterModeM1D a_Modes;
    StringM1D a_Controls;
    UTL_SERDES_JITTER_CONTROL_STRUCT jitterStruct(a_Modes, a_Controls);
    serdesPM->GetProperty(UTL_SERDES_PR_JITTER_WITH_CONTROL, ((const PinML) Pin), jitterStruct);
    Control = a_Controls[0];
    return a_Modes[0];
} // UTL_SERDES::GetJitterMode ()

//-------------------------------------------------------------------------------------------------
// Gets the jitter mode array for passed Pins (for one or more pin)
//-------------------------------------------------------------------------------------------------
SerdesJitterModeM1D UTL_SERDES::GetJitterMode (const PinML& Pins, StringM1D& Controls)
{
    IDRIVER_TRACE();
    int npins = Pins.GetNumPins();
    SerdesJitterModeM1D Modes(npins);
    int csize = Controls.GetSize();
    if (csize != npins)
	Controls.Resize(npins);
    
    UTL_SERDES_JITTER_CONTROL_STRUCT jitterStruct(Modes, Controls);
    serdesPM->GetProperty(UTL_SERDES_PR_JITTER_WITH_CONTROL, Pins, jitterStruct);
    return Modes;
} // UTL_SERDES::GetJitterMode ()


// *****************************************************************************
// 3. SERDES SEQUENCER
// *****************************************************************************
//-------------------------------------------------------------------------------------------------
// Creates serdes sequence for passed Pins, Disparity and SymbolLength
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DefineSequence (const StringS& Sequence, const PinML& Pins, const SERDES_DISPARITY& Disparity, const UnsignedS& SymbolLength)
{
    IDRIVER_TRACE();
    if ((Sequence == "") || (Sequence == NULL)) {
        TR_DEBUG0 (EV_SERDES_DEBUG, BIT_1, 0, "Inside UTL_SERDES::DefineSequence (...) - ERROR: serdes sequence name is unspecified.");
        std::stringstream msg;
        msg << "Error : serdes sequence name is unspecified.";
        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }
    if (lastSequencePtr != NULL) {
        std::stringstream msg;
        msg << "Error : Nested definition of serdes sequence detected. Complete the definition of last serdes sequence \'" 
	    <<   (const char *)(lastSequencePtr -> GetName ()) << "\' using SERDES.EndSequence (), before defining new serdes sequence \'" 
	    << (const char *)Sequence << "\'.";
        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // if (lastSequencePtr != NULL)
    // Check for redefinition of sequence, if so delete the existing sequence before creating a new sequence with this name
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence, false);
    if (sequence != NULL) {
        // Give physical driver the opportunity to clean up all its sequences.
        UTL_SERDES_SEQUENCER_CNTRL_STRUCT SequenceCntl (UTL_SERDES_SEQUENCE_DELETE_TASK, Sequence);
        serdesPM -> WriteProperty (UTL_SERDES_PR_SEQUENCER_CONTROL, SequenceCntl);
        // Delete the sequence
        serdesWMPtr -> Delete (sequence);
        sequence = NULL;
    } // if (sequence != NULL)
    // Create new serdes sequence and add it to the serdes waveform manager
    sequence = new UTL_SERDES_SEQUENCE (Sequence, Pins, Disparity, SymbolLength);
    serdesWMPtr -> Add (sequence);

    UTL_SERDES_SEQUENCE_DEFINE_STRUCT SequenceDef (Sequence, Disparity, SymbolLength);

    //physical drivers validate this sequence
    bool valid_SEQUENCE_DEFINE = false;
    valid_SEQUENCE_DEFINE = serdesPM -> ValidateProperty(UTL_SERDES_PR_SEQUENCE_DEFINE, Pins, SequenceDef);
    // if validate property fails, we'll remove the newly added sequence. 
    if (!valid_SEQUENCE_DEFINE) {
        serdesWMPtr -> Delete (sequence);
        return;
    }

    // Update the lastSequencePtr to indicate current sequence as getting defined (reset by EndSequence ())
    lastSequencePtr = sequence;
    // Also send down event to physical driver for them to manage their cache
    serdesPM -> WriteProperty (UTL_SERDES_PR_SEQUENCE_DEFINE, Pins, SequenceDef);
} // UTL_SERDES::DefineSequence ()

//-------------------------------------------------------------------------------------------------
// Close / End last opened serdes sequence
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::EndSequence (const StringS& Sequence)
{
    IDRIVER_TRACE();
    // Ensure sequence with given name exists, if not found give error
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence);
    if (sequence == NULL) {
        // error msg already generated by FindSerdesSequence
        return;
    }
    // If sequence found is not the last defined sequence, give error
    if (sequence != lastSequencePtr) {
        std::stringstream msg;
        msg << "Error : Unable to end the sequence \'" << (const char *)Sequence << "\'. EndSequence() is allowed only on currently open sequence. The current open sequence is \'" 
	    << (const char *)((lastSequencePtr != NULL) ? lastSequencePtr -> GetName () : "None") 
	    << "\', where as EndSequence() is called for sequence \'" << (const char *)Sequence << "\'.";
        UTL_ReportError (UTL_ERR_INVALID_NAME, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID /* StringS(Sequence) */, __FILE__, __LINE__);
        return;
    } // if ((lastSequencePtr != NULL) && ...)
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT SequenceCntl (UTL_SERDES_SEQUENCE_END_TASK, Sequence);
    serdesPM -> WriteProperty (UTL_SERDES_PR_SEQUENCER_CONTROL, SequenceCntl);
    lastSequencePtr = NULL;
} // UTL_SERDES::EndSequence ()

//-------------------------------------------------------------------------------------------------
// Delete serdes sequence
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DeleteSequence (const StringS& Sequence)
{
    IDRIVER_TRACE();
    // Check if sequence with given name exists, if found delete it, otherwise do not give error
    // Note: This behavior has been kept since user deletes a sequence before creating a new one with the same name
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence, false);
    // Reset lastSequencePtr, if we are deleting it
    if ((lastSequencePtr != NULL) && (sequence == lastSequencePtr)) {
        lastSequencePtr = NULL;
    } // if ((lastSequencePtr != NULL) && ...)
    // Give physical driver the opportunity to clean up all its sequences.
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT SequenceCntl (UTL_SERDES_SEQUENCE_DELETE_TASK, Sequence);
    serdesPM -> WriteProperty (UTL_SERDES_PR_SEQUENCER_CONTROL, SequenceCntl);
    if (sequence != NULL) {
        // Delete the sequence
        serdesWMPtr -> Delete (sequence);
        sequence = NULL;
    } // if (sequence != NULL)
} // UTL_SERDES::DeleteSequence ()

//-------------------------------------------------------------------------------------------------
// Get the list of sequence names for a given pin
//-------------------------------------------------------------------------------------------------
StringS1D UTL_SERDES::GetSequenceNames (const PinM& Pin)
{
    IDRIVER_TRACE();
    StringS1D SequenceNames;
    UTL_CONST_SEQUENCE_MAP_ITERATOR iter;
    // Ensure Serdes Sequences exists.
    UTL_SERDES_SEQUENCE* sequence = (UTL_SERDES_SEQUENCE*) serdesWMPtr -> GetFirstSequence (iter);
    int NamesIndex = 0;
    while (sequence != NULL) {
        // check if Pin is included in the PinML of sequence
        const PinML& pins(sequence -> GetPins());
        if (pins.Find (Pin) != -1) {
            SequenceNames.Resize(NamesIndex + 1);
            SequenceNames[NamesIndex++] = sequence -> GetName();
        } // if (pins.Find (Pin) != -1)
        sequence = (UTL_SERDES_SEQUENCE*) serdesWMPtr -> GetNextSequence (iter);
    } // while (sequence != NULL)
    return SequenceNames;
} // UTL_SERDES::GetSequenceNames()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
void UTL_SERDES::AddWavelet(const StringS& Sequence, const StringS& Waveform, const StringS& Instructions)
{
    IDRIVER_TRACE();
    // Ensure sequence with given name exists, if not found give error
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence);
    if (sequence == NULL) {
        // error msg already generated by FindSerdesSequence
        return;
    }

    // If sequence found is not the last defined sequence, give error
    if (sequence != lastSequencePtr) {
	std::stringstream msg;
	msg << "Error : Unable to add wavelet \'" << EV_NS((const char *)Waveform) <<  "\' to sequence \'" << (const char *)Sequence
	    << "\'. The sequence \'" << (const char *)Sequence 
            << "\' is already defined using EndSequence(). AddWavelet() is allowed only on currently open sequence. The current open sequence is \'" 
	    << (const char *)((lastSequencePtr != NULL) ? lastSequencePtr -> GetName () : "None") 
	    << "\', where as AddWavelet() is called for sequence \'" << (const char *)Sequence << "\'.";
	UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	return;
    }

    // Ensure waveform with given name exists, if not found give error
    UTL_SERDES_WAVEFORM *waveform = FindSerdesWaveform (serdesWMPtr, Waveform);
    if (waveform == NULL) {
        std::stringstream msg;
        msg << "Error : Waveform \'" << (const char *)Waveform << "\' not found.";
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    // Ensure waveform uses sub-set of sequencer pins for all user defined waveforms
    const utl_IPinML sequence_iPinML = UTL_GetInternalPinML (sequence -> GetPins ());
    const utl_IPinML waveform_iPinML = UTL_GetInternalPinML (waveform -> GetPins ());
    if (waveform_iPinML <= sequence_iPinML) {
        if (sequence_iPinML.HasIntersection (waveform_iPinML) == false) {
            TR_DEBUG0 (EV_SERDES_DEBUG, BIT_1, 0, "Inside UTL_SERDES::AddWavelet (...) - ERROR: None of the Waveform pins exist in Sequence");
            std::stringstream msg;
            msg << "Error : Waveform \'" << waveform -> GetName () << "\' does not contain any pins of Sequence \'" << sequence -> GetName () << "\'.";
            UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit UTL_SERDES::AddWavelet (...)");
            return;
        } // if (sequence_iPinML.HasIntersection (waveform_iPinML) == false)
    } // if (waveform_iPinML <= sequence_iPinML)
    else {
        TR_DEBUG0 (EV_SERDES_DEBUG, BIT_1, 0, "Inside UTL_SERDES::AddWavelet (...) - ERROR: Waveform contains more pins than in Sequence");
        std::stringstream msg;
        msg << "Error : Waveform \'" << waveform -> GetName () << "\' contains more pins than Sequence \'" << sequence -> GetName () << "\'.";
        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit UTL_SERDES::AddWavelet (...)");
        return;
    } // else part of if (waveform_iPinML <= sequence_iPinML)

    // Physical drivers validate wavelet instructions
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT SequenceCntl (UTL_SERDES_SEQUENCE_ADD_WAVELET_TASK, Sequence, Waveform, Instructions);  
    bool valid_SEQUENCER_CONTROL = false;
    valid_SEQUENCER_CONTROL =  serdesPM -> ValidateProperty (UTL_SERDES_PR_SEQUENCER_CONTROL, SequenceCntl);
    if (!valid_SEQUENCER_CONTROL) {
        return;
    }

    // Create a new wavelet and add it to sequence
    TR_DEBUG2 (EV_SERDES_DEBUG, BIT_1, 0, "Inside UTL_SERDES::AddWavelet (...) - Adding Wavelet: %s to the Sequence: %s", waveform -> GetName (), sequence -> GetName ());
    // Create a wavelet
    UTL_SERDES_WAVELET *wavelet = new UTL_SERDES_WAVELET (sequence, waveform, Instructions);
    // Validate the Instruction for the wavelet and report errors if any.
    if (wavelet -> ValidateInstruction() == false) {
        // The wavelet had parsing errors...don't add it to the sequence.
        delete wavelet;
        TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit UTL_SERDES::AddWavelet (...)");
        return;
    } // if (wavelet -> ValidateInstruction() == false)
    // Add the wavelet to the sequence.
    sequence -> Add (wavelet);
    // No notification to physical driver for the AddWavelets.
    // They will be validated together as part of EndSequence () definition.
    TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit UTL_SERDES::AddWavelet (...)");
} // UTL_SERDES::AddWavelet

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
void UTL_SERDES::AddDataset (const StringS& Sequence, const StringS& Dataset)
{
    IDRIVER_TRACE();
    TR_DEBUG2 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::AddDataset (Sequence=%s, Dataset=%s)", EV_NS((const char *)Sequence), EV_NS((const char *)Dataset));
    // Ensure sequence with given name exists, if not found give error
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence);
    if (sequence == NULL) {
        // error msg already generated by FindSerdesSequence
        return;
    }

    // If sequence found is not the last defined sequence, give error
    if (sequence != lastSequencePtr) {
	std::stringstream msg;
	msg << "Error : Unable to add dataset \'" << EV_NS((const char *)Dataset) <<  "\' to sequence \'" << (const char *)Sequence
	    << "\'. The sequence \'" << (const char *)Sequence 
            << "\' is already defined using EndSequence(). AddDataset() is allowed only on currently open sequence. The current open sequence is \'" 
	    << (const char *)((lastSequencePtr != NULL) ? lastSequencePtr -> GetName () : "None") 
	    << "\', where as AddDataset() is called for sequence \'" << (const char *)Sequence << "\'.";
	UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	return;
    }

    // Ensure waveform with given name exists, if not found give error
    UTL_SERDES_DATASET *waveform = FindSerdesDataset (serdesWMPtr, Dataset);
    if (waveform == NULL) {
        // error msg already generated by FindSerdesDataset
        return;
    }
    // Ensure waveform uses sub-set of sequencer pins for all user defined waveforms
    const utl_IPinML sequence_iPinML = UTL_GetInternalPinML (sequence -> GetPins ());
    const utl_IPinML waveform_iPinML = UTL_GetInternalPinML (waveform -> GetPins ());
    if (waveform_iPinML <= sequence_iPinML) {
        if (sequence_iPinML.HasIntersection (waveform_iPinML) == false) {
            std::stringstream msg;
            msg << "Error : Waveform \'" << waveform -> GetName () << "\' does not contain any pins of Sequence \'" << sequence -> GetName () << "\'.";
            UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        } // if (sequence_iPinML.HasIntersection (waveform_iPinML) == false)
    } // if (waveform_iPinML <= sequence_iPinML)
    else {
        std::stringstream msg;
        msg << "Error : Waveform \'" << waveform -> GetName () << "\' contains more pins than Sequence \'" << sequence -> GetName () << "\'.";
        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // else part of if (waveform_iPinML <= sequence_iPinML)
    // Create a new wavelet and add it to sequence
    UTL_SERDES_DATASET_WAVELET *wavelet = new UTL_SERDES_DATASET_WAVELET (sequence, waveform);
    sequence -> Add (wavelet);
    //
    // No need to call the physical driver.  Validation is part of the EndSequence.
    //
    TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit UTL_SERDES::AddDataset (...)");
} // UTL_SERDES::AddDataset

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
void UTL_SERDES::AddMatchWord(const StringS& Sequence, const PinML& Pins, const StringS& MatchWord, const IntS& MatchIndex)
{
    IDRIVER_TRACE();
    // Ensure sequence with given name exists, if not found give error
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence);
    if (sequence == NULL) {
        // error msg already generated by FindSerdesSequence
        return;
    }
    // If sequence found is not the last defined sequence, give error
    if (sequence != lastSequencePtr) {
	std::stringstream msg;
	msg << "Error : Unable to add matchword \'" << EV_NS((const char *)MatchWord) <<  "\' to sequence \'" << (const char *)Sequence
	    << "\'. The sequence \'" << (const char *)Sequence 
            << "\' is already defined using EndSequence(). AddMatchWord() is allowed only on currently open sequence. The current open sequence is \'" 
	    << (const char *)((lastSequencePtr != NULL) ? lastSequencePtr -> GetName () : "None") 
	    << "\', where as AddMatchWord() is called for sequence \'" << (const char *)Sequence << "\'.";
	UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	return;
    }

    // Ensure match pins is sub-set of sequence pins
    const utl_IPinML sequence_iPinML = UTL_GetInternalPinML (sequence -> GetPins ());
    const utl_IPinML matchWord_iPinML = UTL_GetInternalPinML (Pins);
    if (matchWord_iPinML <= sequence_iPinML) {
        if (sequence_iPinML.HasIntersection (matchWord_iPinML) == false) {
            std::stringstream msg;
	    msg << "Error : AddMatchWord(Sequence=" << sequence -> GetName () << ", Pins=" << Pins << ", MatchWord=" << EV_NS((const char *)MatchWord) 
		<< ", MatchIndex=" << (int)MatchIndex << "), does not contain any matching pins of Sequence \'" << sequence -> GetName () << "\'.";
            UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        } // if (sequence_iPinML.HasIntersection (matchWord_iPinML) == false)
    } // if (matchWord_iPinML <= sequence_iPinML)
    else {
        std::stringstream msg;
       	msg << "Error : AddMatchWord(Sequence=" << sequence -> GetName () << ", Pins=" << Pins << ", MatchWord=" << EV_NS((const char *)MatchWord) 
	    << ", MatchIndex=" << (int)MatchIndex << "), contains more pins than Sequence  \'" << sequence -> GetName () << "\'.";;
        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // else part of if (matchWord_iPinML <= sequence_iPinML)
    // Create a new MatchWordDefinition and add it to sequence
    sequence -> AddMatchWord (new UTL_SERDES_SEQUENCE::MatchWordDefs(Pins, MatchWord, MatchIndex));
    // No notification to physical driver for the AddMatchWord.
    // They will be validated together as part of EndSequence () definition.
} // UTL_SERDES::AddMatchWord
// ---------------------------------------------------------------------------
void UTL_SERDES::AddSyncWord(const StringS& Sequence, const PinML& Pins, const StringS& SyncWord)
{
    IDRIVER_TRACE();
    // Ensure sequence with given name exists, if not found give error
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence);
    if (sequence == NULL) {
        // error msg already generated by FindSerdesSequence
        return;
    }
    // If sequence found is not the last defined sequence, give error
    if (sequence != lastSequencePtr) {
	std::stringstream msg;
	msg << "Error : Unable to add syncword \'" << EV_NS((const char *)SyncWord) <<  "\' to sequence \'" << (const char *)Sequence
	    << "\'. The sequence \'" << (const char *)Sequence 
            << "\' is already defined using EndSequence(). AddSyncWord() is allowed only on currently open sequence. The current open sequence is \'" 
	    << (const char *)((lastSequencePtr != NULL) ? lastSequencePtr -> GetName () : "None") 
	    << "\', where as AddSyncWord() is called for sequence \'" << (const char *)Sequence << "\'.";
	UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	return;
    }
    // Ensure sync pins is sub-set of sequence pins
    const utl_IPinML sequence_iPinML = UTL_GetInternalPinML (sequence -> GetPins ());
    const utl_IPinML syncWord_iPinML = UTL_GetInternalPinML (Pins);
    if (syncWord_iPinML <= sequence_iPinML) {
        if (sequence_iPinML.HasIntersection (syncWord_iPinML) == false) {
            std::stringstream msg;
	    msg << "Error : AddSyncWord(Sequence=" << sequence -> GetName () << ", Pins=" << Pins << ", SyncWord=" << EV_NS((const char *)SyncWord) 
		<< "), does not contain any syncing pins of Sequence \'" << sequence -> GetName () << "\'.";
            UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        } // if (sequence_iPinML.HasIntersection (syncWord_iPinML) == false)
    } // if (syncWord_iPinML <= sequence_iPinML)
    else {
        std::stringstream msg;
       	msg << "Error : AddSyncWord(Sequence=" << sequence -> GetName () << ", Pins=" << Pins << ", SyncWord=" << EV_NS((const char *)SyncWord) 
	    << "), contains more pins than Sequence \'" << sequence -> GetName () << "\'.";
        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // else part of if (syncWord_iPinML <= sequence_iPinML)


    // check if the syncword is valid
    const char *sword = (const char*)SyncWord;
    int len = strlen(sword);
    if (len != 0) {
	if(strcmp(sword, EXPR_K285_ID_STRING) == 0) {
	    // Create a new SyncWordDefinition and add it to sequence
	    sequence -> AddSyncWord (new UTL_SERDES_SEQUENCE::SyncWordDefs(Pins, EXPR_K285_STRING));
	}
	else {
	    // Check that only "1, 0, X" characters are in the syncword
	    static const char* valid_char = "10X";
	    for (int ii = 0; ii < len; ii++) {
		const char* sptr = strchr(valid_char, toupper(sword[ii]));
		if (sptr == NULL) {
		    std::stringstream msg;
		    msg << "Valid sync word characters are '1', '0', or 'X'.\n    Sync word \'" << sword << "\' in AddSyncWord(Sequence=" 
			<< sequence -> GetName () << ", Pins=" << Pins << ", SyncWord=" << EV_NS((const char *)SyncWord) << ") is not valid.";
		    UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		    return;
		} // if (sptr == NULL)
	    } // for (int ii = 0; ...)
	    if (len > 10) { // 10 valid SyncWord characters
		std::stringstream msg;
		msg << "Maximum allowed length of sync word is 10. Detected sync word length of " << len << ", in AddSyncWord(Sequence=" 
		    << sequence -> GetName () << ", Pins=" << Pins << ", SyncWord=" << EV_NS((const char *)SyncWord) << ").";
		UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    }
	    // Create a new SyncWordDefinition and add it to sequence
	    sequence -> AddSyncWord (new UTL_SERDES_SEQUENCE::SyncWordDefs(Pins, SyncWord));
	}
    }
    else {
	std::stringstream msg;
	msg << "Error : AddSyncWord(Sequence=" << sequence -> GetName () << ", Pins=" << Pins << ", SyncWord=" << EV_NS((const char *)SyncWord) 
	    << "), has an empty sync word!";
	UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	return;
    }

    // No notification to physical driver for the AddSyncWord.
    // They will be validated together as part of EndSequence () definition.
} // UTL_SERDES::AddSyncWord

//-------------------------------------------------------------------------------------------------
// Delete all the sequences (i.e., remove / delete all old sequences)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DeleteAllSequences ()
{
    IDRIVER_TRACE();
    // Give physical driver the opportunity to clean up all its sequences.
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT SequenceCntl (UTL_SERDES_SEQUENCE_DELETE_ALL_TASK);
    serdesPM -> WriteProperty (UTL_SERDES_PR_SEQUENCER_CONTROL, SequenceCntl);
    // Delete all the seqeunces from serdes waveform manager.
    serdesWMPtr -> DeleteAllSequences ();
    lastSequencePtr = NULL;
} // UTL_SERDES::DeleteAllSequences ()

//-------------------------------------------------------------------------------------------------
// Return the number of wavelets a sequence contains
//-------------------------------------------------------------------------------------------------
UnsignedS UTL_SERDES::GetSeqEntryCount (const StringS& Sequence)
{
    IDRIVER_TRACE();
    TR_DEBUG1 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::GetSeqEntryCount (Sequence=%s)", EV_NS((const char *)Sequence));
    UnsignedS Count(0);
    // Ensure sequence with given name exists, if not found give error
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence);
    if (sequence != NULL) {
    Count = sequence -> GetWaveletCount();
    }
    TR_DEBUG1 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::GetSeqEntryCount (...) - Count=%u", (unsigned)Count);
    return Count;
} // UTL_SERDES::GetSeqEntryCount ()

//-------------------------------------------------------------------------------------------------
// Return the settings of given wavelet at index of the sequence
//-------------------------------------------------------------------------------------------------
StringS UTL_SERDES::GetSeqEntrySettings (const StringS& Sequence, const UnsignedS& Index, const BoolS& AllSettings)
{
    IDRIVER_TRACE();
    TR_DEBUG2 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::GetSeqEntrySettings (Sequence=%s, Index=%d)", EV_NS((const char *)Sequence), (unsigned)Index);
    StringS settings = "";
    // Ensure sequence with given name exists, if not found give error
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence);
    if (sequence != NULL) {
        // Get the wavelet and return the settings.
        UTL_WAVELET *serdes_wavelet = sequence -> GetWavelet(Index);
        if(serdes_wavelet != NULL)
            settings = serdes_wavelet -> GetWaveletSettings(AllSettings);
        else {
            std::stringstream msg;
            msg << "Error : Invalid wavelet index " << Index.GetScalarValue() << " for sequence " << (const char *)Sequence << ".";
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER,  msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }
    TR_DEBUG2 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::GetSeqEntrySettings (Sequence=%s, Index=%d)", EV_NS((const char *)Sequence), (unsigned)Index);

    return settings;
} // UTL_SERDES::GetSeqEntrySettings ()

//-------------------------------------------------------------------------------------------------
// Select the sequence to be loaded into memory.
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::Select (const StringS& Sequence)
{
    IDRIVER_TRACE();
    // Ensure sequence with given name exists, if not found give error
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence);
    if (sequence == NULL) {
        // error msg already generated by FindSerdesSequence
        return;
    }

    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid())
        setup.SubmitSerdesSequence(Sequence);

    UTL_SERDES_SEQUENCER_CNTRL_STRUCT SequenceCntl (UTL_SERDES_SEQUENCE_SELECT_TASK, Sequence);
    serdesPM -> WriteProperty (UTL_SERDES_PR_SEQUENCER_CONTROL, SequenceCntl);
} // UTL_SERDES::Select ()

//-------------------------------------------------------------------------------------------------
// Prepare (load) all selected sequences so they can be executed (started).
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::Prepare ()
{
    IDRIVER_TRACE();
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT SequenceCntl (UTL_SERDES_SEQUENCE_PREPARE_TASK);
    serdesPM -> WriteProperty (UTL_SERDES_PR_SEQUENCER_CONTROL, SequenceCntl);
} // UTL_SERDES::Prepare ()

//-------------------------------------------------------------------------------------------------
// Start the serdes sequencer (Either Triggered or Immediate)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::Start (const StringS& Sequence, const BoolS& Triggered)
{
    IDRIVER_TRACE();
    // Ensure sequence with given name exists, if not found give error
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence);
    if (sequence == NULL) {
        // error msg already generated by FindSerdesSequence
        return;
    }
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT SequenceCntl (UTL_SERDES_SEQUENCER_START_TASK, Sequence, Triggered);
    serdesPM -> WriteProperty (UTL_SERDES_PR_SEQUENCER_CONTROL, SequenceCntl);
} // UTL_SERDES::Start ()

//-------------------------------------------------------------------------------------------------
// Stop the named serdes sequencer (if running)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::Stop (const StringS& Sequence)
{
    IDRIVER_TRACE();
    // Ensure sequence with given name exists, if not found give error
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence);
    if (sequence == NULL) {
        // error msg already generated by FindSerdesSequence
        return;
    }
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT SequenceCntl (UTL_SERDES_SEQUENCER_STOP_TASK, Sequence);
    serdesPM -> WriteProperty (UTL_SERDES_PR_SEQUENCER_CONTROL, SequenceCntl);
} // UTL_SERDES::Stop ()

//-------------------------------------------------------------------------------------------------
// Stop all the serdes sequencers (if running)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::StopAll ()
{
    IDRIVER_TRACE();
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT SequenceCntl (UTL_SERDES_SEQUENCER_STOPALL_TASK, UTL_VOID);
    serdesPM -> WriteProperty (UTL_SERDES_PR_SEQUENCER_CONTROL, SequenceCntl);
} // UTL_SERDES::StopAll ()

//-------------------------------------------------------------------------------------------------
// Wait for the entire serdes sequencer to complete (if running)
//-------------------------------------------------------------------------------------------------
TMResultM UTL_SERDES::WaitForSequenceResult (const StringS& Sequence, const TMResultM& SimulatedValue)
{
    IDRIVER_TRACE();
    UTL_MEASURE_WAIT_TIME();
    TMResultM Result(TM_PASS);
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT SequenceCntl (UTL_SERDES_SEQUENCER_WAIT_TASK, Sequence, UTL_VOID, Result, SimulatedValue);
    serdesPM->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, SequenceCntl);
    return Result;
} // UTL_SERDES::WaitForSequenceResult ()

//-------------------------------------------------------------------------------------------------
// Wait for the serdes sequencer to complete till the waveform (if running)
//-------------------------------------------------------------------------------------------------
TMResultM UTL_SERDES::WaitForSequenceResult (const StringS& Sequence, const StringS& Waveform, const TMResultM& SimulatedValue)
{
    IDRIVER_TRACE();
    UTL_MEASURE_WAIT_TIME();
    TMResultM Result(TM_PASS);
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT SequenceCntl (UTL_SERDES_SEQUENCER_WFWAIT_TASK, Sequence, Waveform, Result, SimulatedValue);
    serdesPM->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, SequenceCntl);
    return Result;
} // UTL_SERDES::WaitForSequenceResult ()

//-------------------------------------------------------------------------------------------------
// Set the timeout value for serdes driver
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetTimeout (const FloatS& Time)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_TIMEOUT, Time);
} // UTL_SERDES::SetTimeout ()

//-------------------------------------------------------------------------------------------------
// Get the timeout value of serdes driver
//-------------------------------------------------------------------------------------------------
FloatS UTL_SERDES::GetTimeout (void)
{
    IDRIVER_TRACE();
    FloatS Time;
    serdesPM->GetProperty(UTL_SERDES_PR_TIMEOUT, Time);
    return Time;
} // UTL_SERDES::GetTimeout ()

//-------------------------------------------------------------------------------------------------
// Get the status for the given serdes pin
//-------------------------------------------------------------------------------------------------
SerdesStatusM UTL_SERDES::ReadStatus (const PinM& Pin, const SerdesStatusM& SimulatedData)
{
    SerdesStatusM1D a_SimData (1, SimulatedData);
    return ReadStatus ((const PinML) Pin, (const SerdesStatusM1D) a_SimData)[0];
} // UTL_SERDES::ReadStatus ()

//-------------------------------------------------------------------------------------------------
// Get the status for the given serdes pins
//-------------------------------------------------------------------------------------------------
SerdesStatusM1D UTL_SERDES::ReadStatus (const PinML& Pins, const SerdesStatusM1D& SimulatedData)
{
    IDRIVER_TRACE();
    SerdesStatusM1D Status(Pins.GetNumPins(), SERDES_STATUS_NO_ERROR);
    serdesPM->ReadProperty(UTL_SERDES_PR_RD_STATUS_CODE, Pins, Status, SimulatedData);
    return Status;
} // UTL_SERDES::ReadStatus ()

//-------------------------------------------------------------------------------------------------
// Get the current set of alarms for the given serdes pin
//-------------------------------------------------------------------------------------------------
SerdesAlarmsM UTL_SERDES::ReadAlarms (const PinM& Pin)
{
    return ReadAlarms ((const PinML) Pin)[0];
} // UTL_SERDES::ReadAlarms ()

//-------------------------------------------------------------------------------------------------
// Get the current set of alarms for the given serdes pins
//-------------------------------------------------------------------------------------------------
SerdesAlarmsM1D UTL_SERDES::ReadAlarms (const PinML& Pins)
{
    IDRIVER_TRACE();
    SerdesAlarmsM1D Alarms(Pins.GetNumPins(), SERDES_ALARM_NONE);
    serdesPM->GetProperty(UTL_SERDES_PR_RD_ALARMS, Pins, Alarms);
    return Alarms;
} // UTL_SERDES::ReadAlarms ()

//-------------------------------------------------------------------------------------------------
// Get the counter for the given serdes pins
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::ReadCounter (const PinML& Pins, const SerdesCounterS& CounterType, UnsignedM1D &Value, const UnsignedM& SimulatedValue)
{
    IDRIVER_TRACE();
    TR_DEBUG2 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::ReadCounter (Pins = %s (NumPins=%d",EV_NS((const char *)(Pins.GetName ())), Pins.GetNumPins ());
    if(!(tr_sp -> hwp_to_hw) && !(SimulatedValue == UTL_VOID)) { //  in simulate mode
        UnsignedM1D simValueM1D (Pins.GetNumPins(), SimulatedValue);
        Value = simValueM1D;
    }
    else {
         serdesPM->GetProperty(UTL_SERDES_PR_RD_FAIL_COUNTER, Pins, Value);
    }
    TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::ReadCounter (...)");
    return ;
} // UTL_SERDES::ReadCounter ()


void UTL_SERDES::ReadCounter (const PinM& Pin, const SerdesCounterS& CounterType, UnsignedM &Value, const UnsignedM& SimulatedValue)
{
    UnsignedM1D ValueM1D(1, Value);
    ReadCounter ((const PinML) Pin, CounterType, ValueM1D, SimulatedValue);
    Value = ValueM1D[0];
}


// *****************************************************************************
// 4. SERDES WAVEFORM
// *****************************************************************************
//-------------------------------------------------------------------------------------------------
// Creates serdes capture waveform for passed Pins and NumSymbols
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DefineCaptureWaveform (const StringS& Waveform, const PinML& Pins, const UnsignedS& NumSymbols)
{
    IDRIVER_TRACE();
    TR_DEBUG4 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::DefineCaptureWaveform (Waveform=%s, Pins=%s (NumPins=%d), NumSymbols=%d)",
                    EV_NS((const char *)Waveform), EV_NS((const char *)(Pins.GetName ())), Pins.GetNumPins (), NumSymbols.GetScalarValue());
    // Check for redefinition of waveform, if so delete the existing waveform before creating a new waveform with this name
    UTL_SERDES_WAVEFORM *waveform = FindSerdesWaveform (serdesWMPtr, Waveform, false);
    if (waveform != NULL) {
        // Give physical driver the opportunity to clean up all its waveforms.
        UTL_SERDES_WAVEFORM_CONTROL_STRUCT WaveformCntl (UTL_SERDES_WAVEFORM_DELETE_TASK, Waveform);
        serdesPM -> WriteProperty (UTL_SERDES_PR_WAVEFORM_CONTROL, WaveformCntl);
        serdesWMPtr -> Remove (waveform);
        delete waveform;
        waveform = NULL;
    } // if (waveform != NULL)
    // Create new serdes capture waveform and add it to the serdes waveform manager
    waveform = new UTL_SERDES_WAVEFORM (Waveform, Pins, UTL_WAVEFORM_TYPE_SERDES_CAPTURE, NumSymbols);
    serdesWMPtr -> Add (waveform);

    UTL_SERDES_DEFINE_CAPTURE_WF_STRUCT CaptureWF (Waveform, NumSymbols);

    //physical drivers validate this waveform
    bool valid_DEFINE_CAPTURE_WF = false;
    valid_DEFINE_CAPTURE_WF = serdesPM->ValidateProperty(UTL_SERDES_PR_DEFINE_CAPTURE_WF, Pins, CaptureWF);
    // if validate property fails, we'll remove the newly added waveform. 
    if (!valid_DEFINE_CAPTURE_WF) {
        serdesWMPtr -> Remove (waveform);
        delete waveform;
        return;
    }

    // Also send down event to physical driver for them to manage waveform addition
    serdesPM -> WriteProperty (UTL_SERDES_PR_DEFINE_CAPTURE_WF, Pins, CaptureWF);
} // UTL_SERDES::DefineCaptureWaveform ()

//-------------------------------------------------------------------------------------------------
// Creates serdes send waveform for passed Pins and DataArray (NumSymbols = size of DataArray * 2, since there are two 10-bit symbols per location)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DefineSendWaveform (const StringS& Waveform, const PinML& Pins, const UnsignedM1D& DataArray)
{
    int numPins = Pins.GetNumPins();
    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    UnsignedM2D DataArrayM2D(numPins, DataArray.GetSize());

    int nsites = 0;
    const UTL::SITE *Sites = utl_Sites::GetActiveSites (nsites);
    for (int sIdx = 0; sIdx < nsites; sIdx++) {
        UTL::SITE iterator_site = Sites[sIdx];
        for (int ii=0; ii < numPins; ii++) {
            DataArrayM2D[iterator_site][ii] = DataArray[iterator_site];
        }
    }

    DefineSendWaveform (Waveform, Pins, DataArrayM2D);
}

void UTL_SERDES::DefineSendWaveform (const StringS& Waveform, const PinML& Pins, const UnsignedM2D& DataArray)
{
    IDRIVER_TRACE();
    TR_DEBUG3 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::DefineSendWaveform (Waveform=%s, Pins=%s (NumPins=%d), DataArray)",
                    EV_NS((const char *)Waveform), EV_NS((const char *)(Pins.GetName ())), Pins.GetNumPins ());
    // Check for redefinition of waveform, if so delete the existing waveform before creating a new waveform with this name
    UTL_SERDES_WAVEFORM *waveform = FindSerdesWaveform (serdesWMPtr, Waveform, false);
    if (waveform != NULL) {
        // Give physical driver the opportunity to clean up all its waveforms.
        UTL_SERDES_WAVEFORM_CONTROL_STRUCT WaveformCntl (UTL_SERDES_WAVEFORM_DELETE_TASK, Waveform);
        serdesPM -> WriteProperty (UTL_SERDES_PR_WAVEFORM_CONTROL, WaveformCntl);
        serdesWMPtr -> Remove (waveform);
        delete waveform;
        waveform = NULL;
    } // if (waveform != NULL)
    // Create new serdes send waveform and add it to the serdes waveform manager
    // the 1 in the DataArray.GetSize (1) spec that the size of the 1st array dimension is returned.
    waveform = new UTL_SERDES_WAVEFORM (Waveform, Pins, UTL_WAVEFORM_TYPE_SERDES_SEND, DataArray.GetSize (1) * 2);  // There are 2 10-bit symbols per DataArray
    serdesWMPtr -> Add (waveform);
    // Also send down event to physical driver for them to manage waveform addition
    UTL_SERDES_DEFINE_SEND_WF_STRUCT SendWF (Waveform, DataArray);
    serdesPM -> WriteProperty (UTL_SERDES_PR_DEFINE_SEND_WF, Pins, SendWF);
} // UTL_SERDES::DefineSendWaveform ()

//-------------------------------------------------------------------------------------------------
// Creates serdes dataset for passed Pins and DatasetStruct
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config)
{
    IDRIVER_TRACE();
    TR_DEBUG3 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::DefineDataset (Dataset=%s, Pins=%s (NumPins=%d), DatasetStruct)", EV_NS((const char *)Dataset), EV_NS((const char *)(Pins.GetName ())), Pins.GetNumPins ());

    UTL_SERDES_DATASET *dataset = FindSerdesDataset (serdesWMPtr, Dataset, false);
    if (dataset != NULL) {
        // Give physical driver the opportunity to clean up all its dataset.
        UTL_SERDES_DATASET_CONTROL_STRUCT DatasetCntl (UTL_SERDES_DATASET_DELETE_TASK, Dataset);
        serdesPM -> WriteProperty (UTL_SERDES_PR_DATASET_CONTROL, DatasetCntl);
        serdesWMPtr -> Remove (dataset);
        delete dataset;
        dataset = NULL;
    } // if (dataset != NULL)
    // Create new dataset and add it to the serdes waveform manager
    StringS1D symbolInstruction;
    dataset = new UTL_SERDES_DATASET (Dataset, Pins, Config, UTL_SERDES_NO_DATA, symbolInstruction);
    if (dataset -> ValidateDatasetStructSettings () == false) {
        // The Instruction had errors in it.  Bail out and not add this wavelet to the sequence.
        delete dataset;
        TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::DefineDataset (...) - Error in DatasetStruct settings");
        return;
    } // if (dataset -> ValidateInstruction() == false)
    serdesWMPtr -> Add (dataset);

    UTL_SERDES_DEFINE_DATASET_STRUCT DatasetSt (Dataset, Config, UTL_VOID);

    //physical drivers validate this dataset
    bool valid_DEFINE_DATASET = false;
    valid_DEFINE_DATASET = serdesPM -> ValidateProperty(UTL_SERDES_PR_DEFINE_DATASET, Pins, DatasetSt);
    // if validate property fails, we'll remove the newly added dataset. 
    if (!valid_DEFINE_DATASET) {
        serdesWMPtr -> Remove (dataset);
        delete dataset;
        return;
    }

    serdesPM -> WriteProperty (UTL_SERDES_PR_DEFINE_DATASET, Pins, DatasetSt);
    TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::DefineDataset (...)");
} // UTL_SERDES::DefineDataset ()

//-------------------------------------------------------------------------------------------------
// Creates serdes dataset for passed Pins, DatasetStruct, SymbolData, and SymbolInstruction
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config, const UnsignedS1D& SymbolData, const StringS1D& SymbolInstruction)
{
    IDRIVER_TRACE();
    TR_DEBUG3 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::DefineDataset (Dataset=%s, Pins=%s (NumPins=%d), DatasetStruct, SymbolDataS1D, SymbolInstructionS1D)", EV_NS((const char *)Dataset), EV_NS((const char *)(Pins.GetName ())), Pins.GetNumPins ());
    UTL_SERDES_DATASET *dataset = FindSerdesDataset (serdesWMPtr, Dataset, false);
    if (dataset != NULL) {
        // Give physical driver the opportunity to clean up all its dataset.
        UTL_SERDES_DATASET_CONTROL_STRUCT DatasetCntl (UTL_SERDES_DATASET_DELETE_TASK, Dataset);
        serdesPM -> WriteProperty (UTL_SERDES_PR_DATASET_CONTROL, DatasetCntl);
        serdesWMPtr -> Remove (dataset);
        delete dataset;
        dataset = NULL;
    } // if (dataset != NULL)
    // Create new dataset and add it to the serdes waveform manager
    dataset = new UTL_SERDES_DATASET_S1D (Dataset, Pins, Config, SymbolData, SymbolInstruction);
    if (dataset -> ValidateDatasetStructSettings () == false) {
        // The Instruction had errors in it.  Bail out and not add this wavelet to the sequence.
        delete dataset;
        TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::DefineDataset (...) - Error in DatasetStruct settings");
        return;
    } // if (dataset -> ValidateInstruction() == false)
    serdesWMPtr -> Add (dataset);

    UTL_SERDES_DEFINE_DATASET_STRUCT DatasetSt (Dataset, Config, SymbolData, SymbolInstruction);

    //physical drivers validate this dataset
    bool valid_DEFINE_DATASET = false;
    valid_DEFINE_DATASET = serdesPM -> ValidateProperty(UTL_SERDES_PR_DEFINE_DATASET, Pins, DatasetSt);
    // if validate property fails, we'll remove the newly added dataset. 
    if (!valid_DEFINE_DATASET) {
        serdesWMPtr -> Remove (dataset);
        delete dataset;
        return;
    }

    serdesPM -> WriteProperty (UTL_SERDES_PR_DEFINE_DATASET, Pins, DatasetSt);
    TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::DefineDataset (...)");
} // UTL_SERDES::DefineDataset ()

//-------------------------------------------------------------------------------------------------
// Creates serdes dataset for passed Pins, DatasetStruct, SymbolData, and SymbolInstruction
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config, const UnsignedM1D& SymbolData, const StringS1D& SymbolInstruction)
{
    IDRIVER_TRACE();
    TR_DEBUG3 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::DefineDataset (Dataset=%s, Pins=%s (NumPins=%d), DatasetStruct, SymbolDataM1D, SymbolInstructionS1D)", EV_NS((const char *)Dataset), EV_NS((const char *)(Pins.GetName ())), Pins.GetNumPins ());
    UTL_SERDES_DATASET *dataset = FindSerdesDataset (serdesWMPtr, Dataset, false);
    if (dataset != NULL) {
        // Give physical driver the opportunity to clean up all its dataset.
        UTL_SERDES_DATASET_CONTROL_STRUCT DatasetCntl (UTL_SERDES_DATASET_DELETE_TASK, Dataset);
        serdesPM -> WriteProperty (UTL_SERDES_PR_DATASET_CONTROL, DatasetCntl);
        serdesWMPtr -> Remove (dataset);
        delete dataset;
        dataset = NULL;
    } // if (dataset != NULL)
    // Create new dataset and add it to the serdes waveform manager
    dataset = new UTL_SERDES_DATASET_M1D (Dataset, Pins, Config, SymbolData, SymbolInstruction);
    if (dataset -> ValidateDatasetStructSettings () == false) {
        // The Instruction had errors in it.  Bail out and not add this wavelet to the sequence.
        delete dataset;
        TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::DefineDataset (...) - Error in DatasetStruct settings");
        return;
    } // if (dataset -> ValidateInstruction() == false)
    serdesWMPtr -> Add (dataset);

    UTL_SERDES_DEFINE_DATASET_STRUCT DatasetSt (Dataset, Config, SymbolData, SymbolInstruction);

    //physical drivers validate this dataset
    bool valid_DEFINE_DATASET = false;
    valid_DEFINE_DATASET = serdesPM -> ValidateProperty(UTL_SERDES_PR_DEFINE_DATASET, Pins, DatasetSt);
    // if validate property fails, we'll remove the newly added dataset. 
    if (!valid_DEFINE_DATASET) {
        serdesWMPtr -> Remove (dataset);
        delete dataset;
        return;
    }

    serdesPM -> WriteProperty (UTL_SERDES_PR_DEFINE_DATASET, Pins, DatasetSt);
    TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::DefineDataset (...)");
} // UTL_SERDES::DefineDataset ()

//-------------------------------------------------------------------------------------------------
// Creates serdes dataset for passed Pins, DatasetStruct, SymbolData, and SymbolInstruction
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config, const UnsignedS2D& SymbolData, const StringS1D& SymbolInstruction)
{
    IDRIVER_TRACE();
    TR_DEBUG3 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::DefineDataset (Dataset=%s, Pins=%s (NumPins=%d), DatasetStruct, SymbolDataS2D, SymbolInstructionS1D)", EV_NS((const char *)Dataset), EV_NS((const char *)(Pins.GetName ())), Pins.GetNumPins ());
    // Check for redefinition of dataset, if so delete the existing dataset before creating a new dataset with this name
    UTL_SERDES_DATASET *dataset = FindSerdesDataset (serdesWMPtr, Dataset, false);
    if (dataset != NULL) {
        // Give physical driver the opportunity to clean up all its dataset.
        UTL_SERDES_DATASET_CONTROL_STRUCT DatasetCntl (UTL_SERDES_DATASET_DELETE_TASK, Dataset);
        serdesPM -> WriteProperty (UTL_SERDES_PR_DATASET_CONTROL, DatasetCntl);
        serdesWMPtr -> Remove (dataset);
        delete dataset;
        dataset = NULL;
    } // if (dataset != NULL)
    // Create new dataset and add it to the serdes waveform manager
    dataset = new UTL_SERDES_DATASET_S2D (Dataset, Pins, Config, SymbolData, SymbolInstruction);
    if (dataset -> ValidateDatasetStructSettings () == false) {
        // The Instruction had errors in it.  Bail out and not add this wavelet to the sequence.
        delete dataset;
        TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::DefineDataset (...) - Error in DatasetStruct settings");
        return;
    } // if (dataset -> ValidateInstruction() == false)
    serdesWMPtr -> Add (dataset);

    UTL_SERDES_DEFINE_DATASET_STRUCT DatasetSt (Dataset, Config, SymbolData, SymbolInstruction);

    //physical drivers validate this dataset
    bool valid_DEFINE_DATASET = false;
    valid_DEFINE_DATASET = serdesPM -> ValidateProperty(UTL_SERDES_PR_DEFINE_DATASET, Pins, DatasetSt);
    // if validate property fails, we'll remove the newly added dataset. 
    if (!valid_DEFINE_DATASET) {
        serdesWMPtr -> Remove (dataset);
        delete dataset;
        return;
    }

    serdesPM -> WriteProperty (UTL_SERDES_PR_DEFINE_DATASET, Pins, DatasetSt);
    TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::DefineDataset (...)");
} // UTL_SERDES::DefineDataset ()

//-------------------------------------------------------------------------------------------------
// Creates serdes dataset for passed Pins, DatasetStruct, SymbolData, and SymbolInstruction
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config, const UnsignedM2D& SymbolData, const StringS1D& SymbolInstruction)
{
    IDRIVER_TRACE();
    TR_DEBUG3 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::DefineDataset (Dataset=%s, Pins=%s (NumPins=%d), DatasetStruct, SymbolDataM2D, SymbolInstructionS1D)", EV_NS((const char *)Dataset), EV_NS((const char *)(Pins.GetName ())), Pins.GetNumPins ());
    // Check for redefinition of dataset, if so delete the existing dataset before creating a new dataset with this name
    UTL_SERDES_DATASET *dataset = FindSerdesDataset (serdesWMPtr, Dataset, false);
    if (dataset != NULL) {
        // Give physical driver the opportunity to clean up all its dataset.
        UTL_SERDES_DATASET_CONTROL_STRUCT DatasetCntl (UTL_SERDES_DATASET_DELETE_TASK, Dataset);
        serdesPM -> WriteProperty (UTL_SERDES_PR_DATASET_CONTROL, DatasetCntl);
        serdesWMPtr -> Remove (dataset);
        delete dataset;
        dataset = NULL;
    } // if (dataset != NULL)
    // Create new dataset and add it to the serdes waveform manager
    dataset = new UTL_SERDES_DATASET_M2D(Dataset, Pins, Config, SymbolData, SymbolInstruction);
    if (dataset -> ValidateDatasetStructSettings () == false) {
        // The Instruction had errors in it.  Bail out and not add this wavelet to the sequence.
        delete dataset;
        TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::DefineDataset (...) - Error in DatasetStruct settings");
        return;
    } // if (dataset -> ValidateInstruction() == false)
    serdesWMPtr -> Add (dataset);

    UTL_SERDES_DEFINE_DATASET_STRUCT DatasetSt (Dataset, Config, SymbolData, SymbolInstruction);

    //physical drivers validate this dataset
    bool valid_DEFINE_DATASET = false;
    valid_DEFINE_DATASET = serdesPM -> ValidateProperty(UTL_SERDES_PR_DEFINE_DATASET, Pins, DatasetSt);
    // if validate property fails, we'll remove the newly added dataset. 
    if (!valid_DEFINE_DATASET) {
        serdesWMPtr -> Remove (dataset);
        delete dataset;
        return;
    }

    serdesPM -> WriteProperty (UTL_SERDES_PR_DEFINE_DATASET, Pins, DatasetSt);
    TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::DefineDataset (...)");
} // UTL_SERDES::DefineDataset ()


//-------------------------------------------------------------------------------------------------
// Read captured waveform identified by Sequence and Waveform. Return capture waveform in dataArray with one symbol per location.
// - The SimData is assumed to be properly sized by the user and if not, an exception will be raised.
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::ReadWaveform (const StringS& Sequence, const StringS& Waveform, UnsignedM1D& DataArray, const UnsignedM1D& SimulatedData)
{
    UTL_WAVEFORM *ptrWaveform = serdesWMPtr->FindWaveform(Waveform);
    // Ensure waveform with given name exists, if not give error
    if (ptrWaveform == NULL) {
        std::stringstream msg;
        msg << "Error: Sequence=" << EV_NS((const char *)Sequence) << " Waveform=" << EV_NS((const char *)Waveform) << " not found.";
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER,  msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    UTL::PinML pins = ptrWaveform->GetPins();
    UnsignedM2D SimulatedDataM2D (pins.GetNumPins(), SimulatedData.GetSize());

    int nsites = 0;
    const UTL::SITE *Sites = utl_Sites::GetActiveSites (nsites);
    if(SimulatedData != UTL_VOID) {
	for (int sIdx = 0; sIdx < nsites; sIdx++) {
	    UTL::SITE iterator_site = Sites[sIdx];
	    SimulatedDataM2D[iterator_site][0] = SimulatedData[iterator_site];
	}
    }

    UnsignedM2D DataArrayM2D(pins.GetNumPins(), DataArray.GetSize() );
    ReadWaveform ( Sequence, Waveform, DataArrayM2D, SimulatedDataM2D);

    unsigned int dataArraySize = DataArrayM2D.GetSize(1);

    if(dataArraySize == 0) return;

    DataArray.Resize(dataArraySize, unsigned(0));

    // only want data for the first pin --
    for (int sIdx = 0; sIdx < nsites; sIdx++) {
        UTL::SITE iterator_site = Sites[sIdx];
        DataArray[iterator_site] = DataArrayM2D[iterator_site][0];
    }

} // UTL_SERDES::ReadWaveform ()

void UTL_SERDES::ReadWaveform (const StringS& Sequence, const StringS& Waveform, UnsignedM2D& DataArray, const UnsignedM2D& SimulatedData)
{    IDRIVER_TRACE();
    // Ensure sequence with given name exists, if not found give error
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, Sequence);
    if (sequence == NULL) {
        // error msg already generated by FindSerdesSequence
        return;
    }
    // Ensure waveform with given name exists, if not give error
    UTL_WAVEFORM *waveform = serdesWMPtr->FindWaveform (Waveform);
    if (waveform == NULL) {
        std::stringstream msg;
        msg << "Error : Waveform \'" << (const char *)Waveform << "\' not found.";
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER,  msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }
    // Check for waveform being capture type
    // No need for the above check, since the following check of checking its part of sequence should indirectly validate it.
    // Check for waveform is part of the sequence.
    UTL_WAVELET *waveletPtr = sequence -> Find (waveform);
    if (waveletPtr == NULL) {
        std::stringstream msg;
        msg << "Error : Failed to find usage of serdes waveform \'" << (const char *)Waveform << "\' in serdes sequence \'" << (const char *)Sequence << "\'.";
        UTL_ReportError (UTL_ERR_INVALID_NAME,  msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID /* StringS(Waveform) */, __FILE__, __LINE__);
        return;
    } // if (waveletPtr == NULL)
    // Get the wavelet and return the settings.
    int RptCount =  (int)(waveletPtr -> GetRepeatCountSetting ());
    int waveformRptCount = (RptCount == 0) ? 1 : (int)RptCount;
    // Get the buffer size - The buffer holds 2 symbols in each 32 bits.  So the buffer needs to only be half the size
    //   of the symbolCount.
    unsigned maxBufferSize = DataArray.GetSize(1);
    unsigned symbolCount = waveform -> GetNumSymbols();
    if ( maxBufferSize != ((symbolCount / 2) * waveformRptCount) ) {
        // Buffer is not sized properly; size it accordingly using symbolCount
        DataArray.Resize (waveform -> GetPins().GetNumPins(), (symbolCount / 2) * waveformRptCount, UTL::SV_CONTENT_LOSE);
    } // if ( maxBufferSize != ((symbolCount / 2) * waveformRptCount) )
    // Send notification to physical driver for which waveform we plan to read
    // Use waveform's pins to notify only the physical driver whose waveform needs to be read
    UTL_SERDES_READ_CAPTURE_WF_STRUCT wfStruct (Sequence, Waveform);
    serdesPM -> WriteProperty (UTL_SERDES_PR_READ_CAPTURE_WF, waveform -> GetPins (), wfStruct);
    // Read the waveform
    serdesPM -> ReadProperty (UTL_SERDES_PR_READ_CAPTURE_WF_DATA, DataArray, SimulatedData);
} // UTL_SERDES::ReadWaveform ()

//-------------------------------------------------------------------------------------------------
// Delete all the waveforms (i.e., remove / delete all waveforms)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DeleteAllWaveforms ()
{
    IDRIVER_TRACE();
    // Give physical driver the opportunity to clean up all its waveforms.
    UTL_SERDES_WAVEFORM_CONTROL_STRUCT WaveformCntl (UTL_SERDES_WAVEFORM_DELETE_ALL_TASK, UTL_VOID);
    serdesPM -> WriteProperty (UTL_SERDES_PR_WAVEFORM_CONTROL, WaveformCntl);
    // Note: Deletion of all waveforms also deletes all the sequences.
    // Delete all the waveforms from serdes waveform manager.
    serdesWMPtr -> DeleteAllWaveforms ();
} // UTL_SERDES::DeleteAllWaveforms ()

//-------------------------------------------------------------------------------------------------
// Delete serdes waveform
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DeleteWaveform (const StringS& Waveform)
{
    IDRIVER_TRACE();
    // Check if sequence with given name exists, if found delete it, otherwise do not give error
    // Note: This behavior has been kept since user deletes a waveform before creating a new one with the same name
    UTL_WAVEFORM* waveform = serdesWMPtr -> FindWaveform (Waveform);
//    UTL_SERDES_WAVEFORM *waveform = FindSerdesWaveform (serdesWMPtr, Waveform, false);
    // Ensure the waveform is not acting as a "wavelet" in a sequence.
    if ((waveform != NULL) && (serdesWMPtr -> IsWavelet(waveform))) {
        // Iterate through the sequences to find the first one that the wavelet is being used.
        UTL_CONST_SEQUENCE_MAP_ITERATOR iter;
        UTL_SERDES_SEQUENCE* sequence = (UTL_SERDES_SEQUENCE*) serdesWMPtr -> GetFirstSequence(iter);
        while (sequence != NULL) {
            if (sequence -> Find(waveform) != NULL) {
                std::stringstream msg;
                msg << "Error : Waveform \'" << (const char *) Waveform << "\' is currently being used in a Sequence \'" << (const char *) sequence -> GetName() << "\'.";
                UTL_ReportError(UTL_ERR_INVALID_OBJECT,  msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID /* StringS(Waveform) */, __FILE__, __LINE__);
                return;
            } // if (sequence -> Find (waveform) != NULL)
            sequence = (UTL_SERDES_SEQUENCE*) serdesWMPtr -> GetNextSequence(iter);
        } // while (sequence != NULL)
    } // if ((waveform != NULL) && ...)
    // Give physical driver the opportunity to clean up all its waveforms.
    UTL_SERDES_WAVEFORM_CONTROL_STRUCT WaveformCntl(UTL_SERDES_WAVEFORM_DELETE_TASK, Waveform);
    serdesPM -> WriteProperty(UTL_SERDES_PR_WAVEFORM_CONTROL, WaveformCntl);
    // Delete the waveform
    if (waveform != NULL) {
        serdesWMPtr -> Remove(waveform);
        delete waveform;
        waveform = NULL;
    } // if (waveform != NULL)
} // UTL_SERDES::DeleteWaveform ()

//-------------------------------------------------------------------------------------------------
// Get the list of Waveform names for a given pin
//-------------------------------------------------------------------------------------------------
StringS1D UTL_SERDES::GetWaveformNames (const PinM& Pin)
{
    IDRIVER_TRACE();
    StringS1D WaveformNames;
    UTL_CONST_WAVEFORM_MAP_ITERATOR iter;
    // Ensure waveforms exists
    UTL_WAVEFORM* waveform = serdesWMPtr -> GetFirstWaveform (iter);
    int NamesIndex = 0;
    while (waveform != NULL) {
        const PinML& pins(waveform -> GetPins());
        // check if Pin is included in the PinML of this waveform
        if (pins.Find (Pin) != -1) {
            WaveformNames.Resize(NamesIndex + 1);
            WaveformNames[NamesIndex++] = waveform -> GetName();
        } // if (pins.Find (Pin) != NULL)
        waveform = serdesWMPtr -> GetNextWaveform(iter);
    } // while (waveform)
    return WaveformNames;
} //UTL_SERDES::GetWaveformNames ()

// *****************************************************************************
// 5. SERDES TRIGGER CONNECTION
// *****************************************************************************

//-------------------------------------------------------------------------------------------------
// Makes trigger connection from a loadboard DUT connection
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::ConnectDUTTrigger (const PinML& Pins, const SerdesTriggerEventS& Event)
{
    IDRIVER_TRACE();
    SerdesTriggerEventM1D Events(Pins.GetNumPins(), Event.GetScalarValue());
    serdesPM->WriteProperty(UTL_SERDES_PR_TRIGGER_DUT_CONNECT, Pins, Events);
} // UTL_SERDES::ConnectDUTTrigger ()

//-------------------------------------------------------------------------------------------------
// Makes trigger connection for specified Pins using passed SyncRef
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::ConnectTrigger (const PinML& Pins, const StringS& SyncRef)
{
    IDRIVER_TRACE();
    IntM1D SyncLine (Pins.GetNumPins ());
    if (UTL_GetSyncRefDestinationLine (SyncRef, Pins, SyncLine)) {
        UTL_SERDES_TRIGGER_CONNECT_STRUCT TrigConn (UTL_SERDES_TRIGGER_CONNECT_TASK, SyncRef, SyncLine);
        serdesPM -> WriteProperty(UTL_SERDES_PR_TRIGGER_CONNECT, Pins, TrigConn);
    } // if (UTL_GetSyncRefDestinationLine (SyncRef, Pins, SyncLine))
    else {
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("SyncRef", SyncRef));
        errors.push_back(UTL_ErrorValueInfo("Pins", Pins));
        std::stringstream msg;
        msg << "Failed to find valid sync reference line for the supplied SyncRef and Pins to the SERDES.ConnectTrigger() API." << std::endl
            << "Possible common cause include, missing or invalid SyncReferenceTable context, invalid SyncRef name definition, missing one or more Pins in the SyncRef definition, invalid PinType association for the pins, running out of sync line allocation.";
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, errors, __FILE__, __LINE__);
    } // else
} // UTL_SERDES::ConnectTrigger ()

//-------------------------------------------------------------------------------------------------
// Disconnects trigger connection for specified Pins
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::DisconnectTrigger (const PinML& Pins)
{
    IDRIVER_TRACE();
    UTL_SERDES_TRIGGER_CONNECT_STRUCT TrigConn (UTL_SERDES_TRIGGER_DISCONNECT_TASK, UTL_VOID, UTL_VOID);
    serdesPM -> WriteProperty(UTL_SERDES_PR_TRIGGER_CONNECT, Pins, TrigConn);
} // UTL_SERDES::DisconnectTrigger()

//-------------------------------------------------------------------------------------------------
// Returns the trigger / sync connection state for the specified Pin
//-------------------------------------------------------------------------------------------------
ConnectStateM UTL_SERDES::GetTriggerConnectState (const PinM& Pin)
{
    return GetTriggerConnectState ((const PinML) Pin)[0];
} // UTL_SERDES::GetTriggerConnectState ()

//-------------------------------------------------------------------------------------------------
// Returns the trigger / sync connection state for the specified Pins
//-------------------------------------------------------------------------------------------------
ConnectStateM1D UTL_SERDES::GetTriggerConnectState (const PinML& Pins)
{
    IDRIVER_TRACE();
    ConnectStateM1D Connect (Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_TRIGGER_STATUS, Pins, Connect);
    return Connect;
} // UTL_SERDES::GetTriggerConnectState ()

//-------------------------------------------------------------------------------------------------
// Returns the trigger / sync name to which the specified Pin is connected
//-------------------------------------------------------------------------------------------------
StringS UTL_SERDES::GetTriggerSyncRef (const PinM& Pin)
{
    return GetTriggerSyncRef ((const PinML) Pin)[0];
} // UTL_SERDES::GetTriggerSyncRef ()

//-------------------------------------------------------------------------------------------------
// Returns the trigger / sync name to which the specified Pins are connected
//-------------------------------------------------------------------------------------------------
StringS1D UTL_SERDES::GetTriggerSyncRef (const PinML& Pins)
{
    IDRIVER_TRACE();
    StringM1D syncRefM1D (Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_TRIGGER_SYNCREF, Pins, syncRefM1D);
    StringS1D syncRefS1D;
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        const SITE site(*siteItr);
        syncRefS1D = syncRefM1D[site];
        break;
    } // for (SiteIter siteItr ...
    return syncRefS1D;
} // UTL_SERDES::GetTriggerSyncRef ()

// *****************************************************************************
// SERDES INSTRUMENT MODE
// *****************************************************************************
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetInstrumentMode (const PinML& Pins, const StringM& Mode)
{
    StringM1D Modes (Pins.GetNumPins(), Mode);
    SetInstrumentMode (Pins, Modes);
}

void UTL_SERDES::SetInstrumentMode (const PinML& Pins, const StringM1D& Modes)
{
    IDRIVER_TRACE();
    UTL_SERDES_INSTR_MODE_STRUCT serdesInstrModeStruct(Modes);    
    serdesPM->WriteProperty(UTL_SERDES_PR_INSTR_MODE, Pins, serdesInstrModeStruct);
}

StringM UTL_SERDES::GetInstrumentMode (const PinM& Pin, const StringS& Mode)
{
    return GetInstrumentMode ((const PinML) Pin, Mode)[0];
}

StringM1D UTL_SERDES::GetInstrumentMode (const PinML& Pins, const StringS& Mode)
{
    IDRIVER_TRACE();
    StringM1D RValue(Pins.GetNumPins());
    UTL_SERDES_INSTR_MODE_STRUCT serdesInstrModeStruct(Mode, RValue);
    serdesPM->GetProperty(UTL_SERDES_PR_INSTR_MODE, Pins, serdesInstrModeStruct);
    return RValue;
}

// *****************************************************************************
// 6. SERDES LEVELS
// *****************************************************************************
//-------------------------------------------------------------------------------------------------
// Sets the Vswing level of the Serdes pins (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVswing (const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetVswing (Pins, a_Value);
} // UTL_SERDES::SetVswing ()

//-------------------------------------------------------------------------------------------------
// Sets the Vswing level of the Serdes pins (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVswing (const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_VSWING, Pins, Values);
} // UTL_SERDES::SetVswing ()

//-------------------------------------------------------------------------------------------------
// Return the Vswing level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetVswing (const PinM& Pin)
{
    return GetVswing ((const PinML) Pin)[0];
} // UTL_SERDES::GetVswing ()

//-------------------------------------------------------------------------------------------------
// Return the Vswing level of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetVswing (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_VSWING, Pins, Value);
    return Value;
} // UTL_SERDES::GetVswing ()

//-------------------------------------------------------------------------------------------------
// Sets the Vih level of the Serdes pins (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVih (const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetVih (Pins, a_Value);
} // UTL_SERDES::SetVih ()

//-------------------------------------------------------------------------------------------------
// Sets the Vih level of the Serdes pins (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVih (const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    UTL_SERDES_LEVELS_STRUCT LevelsSetup (UTL_SERDES_VIH_TASK, Values, UTL_VOID);
    serdesPM->WriteProperty(UTL_SERDES_PR_LEVELS_SETUP, Pins, LevelsSetup);
} // UTL_SERDES::SetVih ()

//-------------------------------------------------------------------------------------------------
// Return the Vih level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetVih (const PinM& Pin)
{
    return GetVih ((const PinML) Pin)[0];
} // UTL_SERDES::GetVih ()

//-------------------------------------------------------------------------------------------------
// Return the Vih level of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetVih (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_VIH, Pins, Value);
    return Value;
} // UTL_SERDES::GetVih ()

//-------------------------------------------------------------------------------------------------
// Sets the Vil level of the Serdes pins (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVil (const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetVil (Pins, a_Value);
} // UTL_SERDES::SetVil ()

//-------------------------------------------------------------------------------------------------
// Sets the Vil level of the Serdes pins (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVil (const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    UTL_SERDES_LEVELS_STRUCT LevelsSetup (UTL_SERDES_VIL_TASK, UTL_VOID, Values);
    serdesPM->WriteProperty(UTL_SERDES_PR_LEVELS_SETUP, Pins, LevelsSetup);
} // UTL_SERDES::SetVil ()

//-------------------------------------------------------------------------------------------------
// Return the Vil level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetVil (const PinM& Pin)
{
    return GetVil ((const PinML) Pin)[0];
} // UTL_SERDES::GetVil ()

//-------------------------------------------------------------------------------------------------
// Return the Vih level of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetVil (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_VIL, Pins, Value);
    return Value;
} // UTL_SERDES::GetVil ()

//-------------------------------------------------------------------------------------------------
// Sets the Vih and Vil levels of the Serdes pin (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVihVil (const PinML& Pins, const FloatM& VihValue, const FloatM& VilValue)
{
    FloatM1D a_VihValue (Pins.GetNumPins(), VihValue);
    FloatM1D a_VilValue (Pins.GetNumPins(), VilValue);
    SetVihVil (Pins, a_VihValue, a_VilValue);
} // UTL_SERDES::SetVihVil ()

//-------------------------------------------------------------------------------------------------
// Sets the Vih and Vil levels of the Serdes pin (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVihVil (const PinML& Pins, const FloatM1D& VihValues, const FloatM1D& VilValues )
{
    IDRIVER_TRACE();
    UTL_SERDES_LEVELS_STRUCT LevelsSetup(UTL_SERDES_VIH_VIL_TASK, VihValues, VilValues);
    serdesPM->WriteProperty(UTL_SERDES_PR_LEVELS_SETUP, Pins, LevelsSetup);
} // UTL_SERDES::SetVihVil ()

//-------------------------------------------------------------------------------------------------
// Sets the Vob (out of band) level of the Serdes pin (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVob (const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetVob (Pins, a_Value);
} // UTL_SERDES::SetVob ()

//-------------------------------------------------------------------------------------------------
// Sets the Vob (out of band) level of the Serdes pin (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVob (const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_VOB, Pins, Values);
} // UTL_SERDES::SetVob ()

//-------------------------------------------------------------------------------------------------
// Return the Vob (out-of-band) level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetVob (const PinM& Pin)
{
    return GetVob ((const PinML) Pin)[0];
} // UTL_SERDES::GetVob ()

//-------------------------------------------------------------------------------------------------
// Return the Vob (out-of-band) level of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetVob (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_VOB, Pins, Value);
    return Value;
} // UTL_SERDES::GetVob ()

//-------------------------------------------------------------------------------------------------
// Sets the Vcom level of the Serdes pin (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVcom (const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetVcom (Pins, a_Value);
} // UTL_SERDES::SetVcom ()

//-------------------------------------------------------------------------------------------------
// Sets the Vcom level of the Serdes pin (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVcom (const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_VCOM, Pins, Values);
} // UTL_SERDES::SetVcom ()

//-------------------------------------------------------------------------------------------------
// Return the Vcom level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetVcom (const PinM& Pin)
{
    return GetVcom ((const PinML) Pin)[0];
} // UTL_SERDES::GetVcom ()

//-------------------------------------------------------------------------------------------------
// Return the Vcom level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetVcom (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_VCOM, Pins, Value);
    return Value;
} // UTL_SERDES::GetVcom ()

//-------------------------------------------------------------------------------------------------
// Sets the Emphasis level of the Serdes pin (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetEmphasis (const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetEmphasis (Pins, a_Value);
} // UTL_SERDES::SetEmphasis ()

//-------------------------------------------------------------------------------------------------
// Sets the Emphasis level of the Serdes pin (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetEmphasis (const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_EMPHASIS, Pins, Values);
} // UTL_SERDES::SetEmphasis ()

//-------------------------------------------------------------------------------------------------
// Sets the Emphasis level of the Serdes pin (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetEmphasis (const PinML& Pins, const SerdesEmphasisControlM& Control, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetEmphasis (Pins, Control, a_Value);
} // UTL_SERDES::SetEmphasis ()

//-------------------------------------------------------------------------------------------------
// Sets the Emphasis level of the Serdes pin (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetEmphasis (const PinML& Pins, const SerdesEmphasisControlM& Control, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    UTL_SERDES_EMPHASIS_STRUCT emphasisStruct(Control, Values);
    serdesPM->WriteProperty(UTL_SERDES_PR_EMPHASIS_WITH_CONTROL, Pins, emphasisStruct);
} // UTL_SERDES::SetEmphasis ()

//-------------------------------------------------------------------------------------------------
// Return the Emphasis level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetEmphasis (const PinM& Pin)
{
    return GetEmphasis ((const PinML) Pin)[0];
} // UTL_SERDES::GetEmphasis ()

//-------------------------------------------------------------------------------------------------
// Return the Emphasis level of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetEmphasis (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_EMPHASIS, Pins, Value);
    return Value;
} // UTL_SERDES::GetEmphasis ()

//-------------------------------------------------------------------------------------------------
// Return the Emphasis level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetEmphasis (const PinM& Pin, const SerdesEmphasisControlM& Control)
{
    return GetEmphasis ((const PinML) Pin, Control)[0];
} // UTL_SERDES::GetEmphasis ()

//-------------------------------------------------------------------------------------------------
// Return the Emphasis level of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetEmphasis (const PinML& Pins, const SerdesEmphasisControlM& Control)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    UTL_SERDES_EMPHASIS_STRUCT emphasisStruct(Control, Value);
    serdesPM->GetProperty(UTL_SERDES_PR_EMPHASIS_WITH_CONTROL, Pins, emphasisStruct);
    return Value;
} // UTL_SERDES::GetEmphasis ()

//-------------------------------------------------------------------------------------------------
// Sets the Vod level of the Serdes pin (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVod (const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetVod (Pins, a_Value);
} // UTL_SERDES::SetVod ()

//-------------------------------------------------------------------------------------------------
// Sets the Vod level of the Serdes pin (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVod (const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_VOD, Pins, Values);
} // UTL_SERDES::SetVod ()

//-------------------------------------------------------------------------------------------------
// Return the Vod level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetVod (const PinM& Pin)
{
    return GetVod ((const PinML) Pin)[0];
} // UTL_SERDES::GetVod ()

//-------------------------------------------------------------------------------------------------
// Return the Vod level of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetVod (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_VOD, Pins, Value);
    return Value;
} // UTL_SERDES::GetVod ()

//-------------------------------------------------------------------------------------------------
// Return the Vref level of the Serdes pin (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVref (const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetVref (Pins, a_Value);
} // UTL_SERDES::SetVref ()

//-------------------------------------------------------------------------------------------------
// Return the Vref level of the Serdes pin (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetVref (const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_VREF, Pins, Values);
} // UTL_SERDES::SetVref ()

//-------------------------------------------------------------------------------------------------
// Return the Vref level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetVref (const PinM& Pin)
{
    return GetVref ((const PinML) Pin)[0];
} // UTL_SERDES::GetVref ()

//-------------------------------------------------------------------------------------------------
// Return the Vref level of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetVref (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_VREF, Pins, Value);
    return Value;
} // UTL_SERDES::GetVref ()

//-------------------------------------------------------------------------------------------------
// Sets the Equalization level of the Serdes pin (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetEqualization (const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetEqualization (Pins, a_Value);
} // UTL_SERDES::SetEqualization ()

//-------------------------------------------------------------------------------------------------
// Sets the Equalization level of the Serdes pin (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetEqualization (const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_EQUALIZATION, Pins, Values);
} // UTL_SERDES::SetEqualization ()

//-------------------------------------------------------------------------------------------------
// Sets the Equalization level and DC Gain of the Serdes pin (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetEqualization (const PinML& Pins, const FloatM& EqualizationValue, const FloatM& DCGainValue)
{
    FloatM1D a_EqualizationValue (Pins.GetNumPins(), EqualizationValue);
    FloatM1D a_DCGainValue (Pins.GetNumPins(), DCGainValue);
    SetEqualization (Pins, a_EqualizationValue, a_DCGainValue);
} // UTL_SERDES::SetEqualization ()

//-------------------------------------------------------------------------------------------------
// Sets the Equalization level and DC Gain of the Serdes pin (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetEqualization (const PinML& Pins, const FloatM1D& EqualizationValues, const FloatM1D& DCGainValues)
{
    IDRIVER_TRACE();
    UTL_SERDES_EQUALIZATION_STRUCT equalizationStruct(UTL_SERDES_EQUALIZATION_SET_TASK, EqualizationValues, DCGainValues);
    serdesPM->WriteProperty(UTL_SERDES_PR_EQUALIZATION_SETUP, Pins, equalizationStruct);
} // UTL_SERDES::SetEqualization ()

//-------------------------------------------------------------------------------------------------
// Return the Equalization level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetEqualization (const PinM& Pin)
{
    return GetEqualization ((const PinML) Pin)[0];
} // UTL_SERDES::GetEqualization ()

//-------------------------------------------------------------------------------------------------
// Return the Equalization level of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetEqualization (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_EQUALIZATION, Pins, Value);
    return Value;
} // UTL_SERDES::GetEqualization ()

//-------------------------------------------------------------------------------------------------
// Return the Equalization level and DCGain of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetEqualization (const PinM& Pin, FloatM& DCGainValue)
{
    IDRIVER_TRACE();
    FloatM1D a_EqualizationValue;
    FloatM1D a_DCGainValue;
    UTL_SERDES_EQUALIZATION_STRUCT equalizationStruct(UTL_SERDES_EQUALIZATION_GET_TASK, a_EqualizationValue, a_DCGainValue);
    serdesPM->GetProperty(UTL_SERDES_PR_EQUALIZATION_SETUP, (const PinML) Pin, equalizationStruct);
    DCGainValue = a_DCGainValue[0];
    return a_EqualizationValue[0];
} // UTL_SERDES::GetEqualization ()

//-------------------------------------------------------------------------------------------------
// Return the Equalization level and DCGain of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetEqualization (const PinML& Pins, FloatM1D& DCGainValues)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    UTL_SERDES_EQUALIZATION_STRUCT equalizationStruct(UTL_SERDES_EQUALIZATION_GET_TASK, Value, DCGainValues);
    serdesPM->GetProperty(UTL_SERDES_PR_EQUALIZATION_SETUP, Pins, equalizationStruct);
    return Value;
} // UTL_SERDES::GetEqualization ()

// *****************************************************************************
// 7. SERDES JITTER WAVEFORM
// *****************************************************************************
//-------------------------------------------------------------------------------------------------
// Sets the Jitter Amplitude level of the Serdes pin (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetJitterAmplitude (const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetJitterAmplitude (Pins, a_Value);
} // UTL_SERDES::SetJitterAmplitude ()

//-------------------------------------------------------------------------------------------------
// Sets the Jitter Amplitude level of the Serdes pin (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetJitterAmplitude (const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_JITTER_AMPLITUDE, Pins, Values);
} // UTL_SERDES::SetJitterAmplitude ()

//-------------------------------------------------------------------------------------------------
// Return the Jitter Amplitude level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetJitterAmplitude (const PinM& Pin)
{
    return GetJitterAmplitude ((const PinML) Pin)[0];
} // UTL_SERDES::GetJitterAmplitude ()

//-------------------------------------------------------------------------------------------------
// Return the Jitter Amplitude level of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetJitterAmplitude (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Values(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_JITTER_AMPLITUDE, Pins, Values);
    return Values;
} // UTL_SERDES::GetJitterAmplitude ()

//-------------------------------------------------------------------------------------------------
// Selects the Jitter waveform of the Serdes pin (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetJitterWaveform (const PinML& Pins, const SerdesJitterWFTypeM& WFType)
{
    SerdesJitterWFTypeM1D a_WFType (Pins.GetNumPins(), WFType);
    SetJitterWaveform (Pins, a_WFType);
} // UTL_SERDES::SetJitterWaveform ()

//-------------------------------------------------------------------------------------------------
// Selects the Jitter waveform of the Serdes pin (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetJitterWaveform (const PinML& Pins, const SerdesJitterWFTypeM1D& WFTypes)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_JITTER_WAVEFORM, Pins, WFTypes);
} // UTL_SERDES::SetJitterWaveform ()

//-------------------------------------------------------------------------------------------------
// Return the Jitter waveform of the Serdes pin
//-------------------------------------------------------------------------------------------------
SerdesJitterWFTypeM UTL_SERDES::GetJitterWaveform (const PinM& Pin)
{
    return GetJitterWaveform ((const PinML) Pin)[0];
} // UTL_SERDES::GetJitterWaveform ()

//-------------------------------------------------------------------------------------------------
// Return the Jitter waveform of the Serdes pins
//-------------------------------------------------------------------------------------------------
SerdesJitterWFTypeM1D UTL_SERDES::GetJitterWaveform (const PinML& Pins)
{
    IDRIVER_TRACE();
    SerdesJitterWFTypeM1D WFTypes(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_JITTER_WAVEFORM, Pins, WFTypes);
    return WFTypes;
} // UTL_SERDES::GetJitterWaveform ()

//-------------------------------------------------------------------------------------------------
// Sets the Jitter Frequency level of the Serdes pin. The maximum jitter frequency is 50MHz (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetJitterFrequency (const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetJitterFrequency (Pins, a_Value);
} // UTL_SERDES::SetJitterFrequency ()

//-------------------------------------------------------------------------------------------------
// Sets the Jitter Frequency level of the Serdes pin. The maximum jitter frequency is 50MHz (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetJitterFrequency (const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_JITTER_FREQUENCY, Pins, Values);
} // UTL_SERDES::SetJitterFrequency ()

//-------------------------------------------------------------------------------------------------
// Return the Jitter Frequency level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetJitterFrequency (const PinM& Pin)
{
    return GetJitterFrequency ((const PinML) Pin)[0];
} // UTL_SERDES::GetJitterFrequency ()

//-------------------------------------------------------------------------------------------------
// Return the Jitter Frequency level of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetJitterFrequency (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Values(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_JITTER_FREQUENCY, Pins, Values);
    return Values;
} // UTL_SERDES::GetJitterFrequency ()

//-------------------------------------------------------------------------------------------------
// Sets the Random Jitter level of the Serdes pin. HELP: The maximum jitter frequency is TBD (same value across all pins)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetRandomJitterAmplitude (const PinML& Pins, const FloatM& TimeValue)
{
    FloatM1D a_Value (Pins.GetNumPins(), TimeValue);
    SetRandomJitterAmplitude (Pins, a_Value);
} // UTL_SERDES::SetRandomJitter ()

//-------------------------------------------------------------------------------------------------
// Sets the Random Jitter level of the Serdes pin. HELP: The maximum jitter frequency is TBD (per-pin values)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetRandomJitterAmplitude (const PinML& Pins, const FloatM1D& TimeValues)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_RANDOM_JITTER_AMPLITUDE, Pins, TimeValues);
} // UTL_SERDES::SetRandomJitter ()

//-------------------------------------------------------------------------------------------------
// Return the Random Jitter level of the Serdes pin
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetRandomJitterAmplitude (const PinM& Pin)
{
    return GetRandomJitterAmplitude ((const PinML) Pin)[0];
} // UTL_SERDES::GetRandomJitter ()

//-------------------------------------------------------------------------------------------------
// Return the Random Jitter level of the Serdes pins
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetRandomJitterAmplitude (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Values(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_RANDOM_JITTER_AMPLITUDE, Pins, Values);
    return Values;
} // UTL_SERDES::GetRandomJitter ()

// *****************************************************************************
// 8. SERDES EYE MEASURE
// *****************************************************************************

//-------------------------------------------------------------------------------------------------
// Setup for the Eye Measure Mask of a Serdes pin.
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetupEyeMeasure (const PinML& Pins, const FloatM1D& TestPointTimeArray, const FloatM1D& TestPointLevelArray)
{
    IDRIVER_TRACE();
    UTL_SERDES_EYE_MEASURE_STRUCT eyeMeasureSetup (TestPointTimeArray, TestPointLevelArray);
    serdesPM->WriteProperty(UTL_SERDES_PR_EYE_MEASURE_SETUP, Pins, eyeMeasureSetup);
} // UTL_SERDES::SetupEyeMeasure ()


//-------------------------------------------------------------------------------------------------
// Setup for the Eye Measure Scan of a Serdes pin.
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetupEyeMeasure (const PinML& Pins, const FloatM1D& TimeStartValue, const FloatM1D& TimeStopValue, const UnsignedM1D& NumberOfTimePoints,
                                                     const FloatM1D& LevelStartValue, const FloatM1D& LevelStopValue, const UnsignedM1D& NumberOfLevelPoints)
 {
    IDRIVER_TRACE();
    UTL_SERDES_EYE_MEASURE_STRUCT eyeMeasureSetup (TimeStartValue, TimeStopValue, NumberOfTimePoints,
                                                   LevelStartValue, LevelStopValue, NumberOfLevelPoints);
    serdesPM->WriteProperty(UTL_SERDES_PR_EYE_MEASURE_SETUP, Pins, eyeMeasureSetup);
} // UTL_SERDES::SetupEyeMeasure ()


//-------------------------------------------------------------------------------------------------
// Return the result of the Eye Measurement of the Serdes pins
//-------------------------------------------------------------------------------------------------
TMResultM UTL_SERDES::ReadEyeMeasureResult (const PinML& Pins)
{
    IDRIVER_TRACE();
    TR_DEBUG2 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::ReadEyeMeasureResult (Pins=%s (NumPins=%d))", EV_NS((const char *)(Pins.GetName ())), Pins.GetNumPins ());
    TMResultM flag = TM_PASS;
    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureResult(UTL_SERDES_EYE_MEASURE_GET_RESULT_TASK, flag);
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, Pins, eyeMeasureResult);
    TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::ReadEyeMeasureResult (...)");
    return eyeMeasureResult.flag;
} // UTL_SERDES::ReadEyeMeasureResult ()


//-------------------------------------------------------------------------------------------------
// Return the result of the Eye Measurement of the Serdes pins
//-------------------------------------------------------------------------------------------------
TMResultM UTL_SERDES::ReadEyeMeasureResult (const PinML& Pins, UnsignedM2D& EyeMeasureFailData)
{
    IDRIVER_TRACE();
    TR_DEBUG2 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::ReadEyeMeasureResult (Pins=%s (NumPins=%d), EyeMeasureFailData)", EV_NS((const char *)(Pins.GetName ())), Pins.GetNumPins ());
    TMResultM flag = TM_PASS;
    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureResult(UTL_SERDES_EYE_MEASURE_GET_RESULT_AND_FAIL_TASK, flag, EyeMeasureFailData);
    serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, Pins, eyeMeasureResult);
    TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::ReadEyeMeasureResult (...)");
    return eyeMeasureResult.flag;
} // UTL_SERDES::ReadEyeMeasureResult ()


// *****************************************************************************
// 9. CAPTURE
// *****************************************************************************

//-------------------------------------------------------------------------------------------------
// Setup for the Bitstream Capture of the Serdes pins.
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetupBitStreamCapture (const PinML& Pins, const UnsignedS& NumUI)
{
    IDRIVER_TRACE();
    UTL_SERDES_BITSTREAM_CAPTURE_STRUCT bitstreamCapture (UTL_SERDES_BITSTREAM_CAPTURE_SETUP_TASK, NumUI);
    serdesPM->WriteProperty(UTL_SERDES_PR_BITSTREAM_CAPTURE, Pins, bitstreamCapture);
} // UTL_SERDES::SetupBitStreamCapture ()


//-------------------------------------------------------------------------------------------------
// Returns the Bitstream Capture data of a Serdes pin
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::ReadBitStreamCapture (const PinM& Pin, UnsignedM1D& DataArray, const UnsignedM1D& SimulatedData)
{
    UnsignedM2D SimulatedDataM2D (1, SimulatedData.GetSize());

    int nsites = 0;
    const UTL::SITE *Sites = utl_Sites::GetActiveSites (nsites);
    if(SimulatedData != UTL_VOID) {
	for (int sIdx = 0; sIdx < nsites; sIdx++) {
	    UTL::SITE iterator_site = Sites[sIdx];
	    SimulatedDataM2D[iterator_site][0] = SimulatedData[iterator_site];
	}
    }

    UnsignedM2D DataArrayM2D(1, DataArray.GetSize() );
    ReadBitStreamCapture ( (const PinML) Pin, DataArrayM2D, SimulatedDataM2D);

    unsigned int dataArraySize = DataArrayM2D.GetSize(1);
    if(dataArraySize == 0) return;

    DataArray.Resize(dataArraySize, unsigned(0));

    // only want data for the first pin --
    for (int sIdx = 0; sIdx < nsites; sIdx++) {
        UTL::SITE iterator_site = Sites[sIdx];
        DataArray[iterator_site] = DataArrayM2D[iterator_site][0];
    }
} // UTL_SERDES::ReadBitStreamCapture ()


//-------------------------------------------------------------------------------------------------
// Returns the Bitstream Capture data of the Serdes pins
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::ReadBitStreamCapture (const PinML& Pins, UnsignedM2D& DataArray, const UnsignedM2D& SimulatedData)
{
    IDRIVER_TRACE();
    TR_DEBUG2 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::ReadBitStreamCapture (Pins=%s (NumPins=%d), DataArray)", EV_NS((const char *)(Pins.GetName ())), Pins.GetNumPins ());
    UTL_SERDES_BITSTREAM_CAPTURE_STRUCT bitstreamCapture (UTL_SERDES_BITSTREAM_CAPTURE_RESULT_TASK, DataArray);
    serdesPM->ReadProperty(UTL_SERDES_PR_BITSTREAM_CAPTURE, Pins, bitstreamCapture);
    TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::ReadBitStreamCapture (...)");
} // UTL_SERDES::ReadBitStreamCapture ()


//-------------------------------------------------------------------------------------------------
// Clears the Bitstream Capture setup of the Serdes pins.
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::ClearBitStreamCapture (const PinML& Pins)
{
    IDRIVER_TRACE();
    UTL_SERDES_BITSTREAM_CAPTURE_STRUCT bitstreamCapture (UTL_SERDES_BITSTREAM_CAPTURE_CLEAR_TASK);
    serdesPM->WriteProperty(UTL_SERDES_PR_BITSTREAM_CAPTURE, Pins, bitstreamCapture);
} // UTL_SERDES::ClearBitStreamCapture ()


//-------------------------------------------------------------------------------------------------
// Setup for the Analog Capture of the Serdes pins.
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetupAnalogCapture (const PinML& Pins, const UnsignedS& NumUI, const FloatS& MinVoltage, const FloatS& MaxVoltage, const UnsignedS& UIOffset)
{
    IDRIVER_TRACE();
    UTL_SERDES_ANALOG_CAPTURE_STRUCT analogCapture (UTL_SERDES_ANALOG_CAPTURE_SETUP_TASK, NumUI, MinVoltage, MaxVoltage, UIOffset);
    serdesPM->WriteProperty(UTL_SERDES_PR_ANALOG_CAPTURE, Pins, analogCapture);
} // UTL_SERDES::SetupAnalogCapture ()


//-------------------------------------------------------------------------------------------------
// Returns the Analog Capture data of a Serdes pin
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::ReadAnalogCapture (const PinM& Pin, FloatM1D& DataArray, FloatM& SampleInterval, const FloatM1D& SimulatedData, const FloatM& SimulatedInterval)
{
    FloatM2D SimulatedDataM2D (1, SimulatedData.GetSize());

    int nsites = 0;
    const UTL::SITE *Sites = utl_Sites::GetActiveSites (nsites);
    if(SimulatedData != UTL_VOID) {
	for (int sIdx = 0; sIdx < nsites; sIdx++) {
	    UTL::SITE iterator_site = Sites[sIdx];
	    SimulatedDataM2D[iterator_site][0] = SimulatedData[iterator_site];
	}
    }

    FloatM2D DataArrayM2D(1, DataArray.GetSize() );
    FloatM1D SampleIntervalM1D(1, 0.0); 
    FloatM1D SimulatedIntervalM1D(1, SimulatedInterval); 

    ReadAnalogCapture ( (const PinML) Pin, DataArrayM2D, SampleIntervalM1D, SimulatedDataM2D, SimulatedIntervalM1D);

    unsigned int dataArraySize = DataArrayM2D.GetSize(1);
    if(dataArraySize == 0) return;

    DataArray.Resize(dataArraySize, unsigned(0));

    // only want data for the first pin --
    for (int sIdx = 0; sIdx < nsites; sIdx++) {
        UTL::SITE iterator_site = Sites[sIdx];
        DataArray[iterator_site] = DataArrayM2D[iterator_site][0];
    }

    SampleInterval = SampleIntervalM1D[0];
} // UTL_SERDES::ReadAnalogCapture ()


//-------------------------------------------------------------------------------------------------
// Returns the Analog Capture data of the Serdes pins.
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::ReadAnalogCapture (const PinML& Pins, FloatM2D& DataArray, FloatM1D& SampleInterval, const FloatM2D& SimulatedData, const FloatM1D& SimulatedInterval)
{
    IDRIVER_TRACE();
    TR_DEBUG2 (EV_SERDES_DEBUG, BIT_0, 0, "Enter UTL_SERDES::ReadAnalogCapture (Pins=%s (NumPins=%d), DataArray)", EV_NS((const char *)(Pins.GetName ())), Pins.GetNumPins ());
    UTL_SERDES_ANALOG_CAPTURE_STRUCT analogCapture (UTL_SERDES_ANALOG_CAPTURE_RESULT_TASK, DataArray, SampleInterval);
    serdesPM->ReadProperty(UTL_SERDES_PR_ANALOG_CAPTURE, Pins, analogCapture);
    TR_DEBUG0 (EV_SERDES_DEBUG, BIT_0, 0, "Exit  UTL_SERDES::ReadAnalogCapture (...)");
} // UTL_SERDES::ReadAnalogCapture ()


//-------------------------------------------------------------------------------------------------
// Clears the Analog Capture setup of the Serdes pins.
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::ClearAnalogCapture (const PinML& Pins)
{
    IDRIVER_TRACE();
    UTL_SERDES_ANALOG_CAPTURE_STRUCT analogCapture (UTL_SERDES_ANALOG_CAPTURE_CLEAR_TASK);
    serdesPM->WriteProperty(UTL_SERDES_PR_ANALOG_CAPTURE, Pins, analogCapture);
} // UTL_SERDES::ClearAnalogCapture ()


// *****************************************************************************
// 10. SERDES Timing Offsets
// *****************************************************************************

//-------------------------------------------------------------------------------------------------
// SetDriveOffset - Set the drive offset for lane-to-lane skew control
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetDriveOffset(const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetDriveOffset (Pins, a_Value);
}

//-------------------------------------------------------------------------------------------------
// SetDriveOffset - Set the drive offset for lane-to-lane skew control
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetDriveOffset(const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_DRIVE_OFFSET, Pins, Values);
}

//-------------------------------------------------------------------------------------------------
// GetDriveOffset - Get the drive offset for lane-to-lane skew control
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetDriveOffset (const PinM& Pin)
{
    return GetDriveOffset ((const PinML) Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// GetDriveOffset - Get the drive offset for lane-to-lane skew control
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetDriveOffset (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_DRIVE_OFFSET, Pins, Value);
    return Value;
}

//-------------------------------------------------------------------------------------------------
// SetCompareOffset - Set the compare offset
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetCompareOffset(const PinML& Pins, const FloatM& Value)
{
    FloatM1D a_Value (Pins.GetNumPins(), Value);
    SetCompareOffset (Pins, a_Value);
}

//-------------------------------------------------------------------------------------------------
// SetCompareOffset - Set the compare offset
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::SetCompareOffset(const PinML& Pins, const FloatM1D& Values)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_COMPARE_OFFSET, Pins, Values);
}

//-------------------------------------------------------------------------------------------------
// GetCompareOffset - Get the compare offset
//-------------------------------------------------------------------------------------------------
FloatM UTL_SERDES::GetCompareOffset (const PinM& Pin)
{
    return GetCompareOffset ((const PinML) Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// GetCompareOffset - Get the compare offset
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_SERDES::GetCompareOffset (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Value(Pins.GetNumPins());
    serdesPM->GetProperty(UTL_SERDES_PR_COMPARE_OFFSET, Pins, Value);
    return Value;
}


// *****************************************************************************
// 11. SERDES Miscellaneous
// *****************************************************************************
//-------------------------------------------------------------------------------------------------
// The Serdes instrument automatically goes into an initialize state when the program is loaded, and
// at the end of test for each program run. In this initialize state,
// - The SerDes ASIC is programmed to OOB mode.
// - The DUT relay is opened to AC coupled
// - The PPMU is set to force Vref on the 8mA range, connected to the DUT through a 1KOhm FET (X-HSIO)
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::Initialize (const PinML& Pins)
{
    IDRIVER_TRACE();
    serdesPM->WriteProperty(UTL_SERDES_PR_TIMEOUT, FloatS(1));
    serdesPM->WriteProperty(UTL_SERDES_PR_INITIALIZE, Pins, 1);
} // UTL_SERDES::Initialize ()

//-------------------------------------------------------------------------------------------------
// used to convert the user level constraints to the proper driver level names
//-------------------------------------------------------------------------------------------------
static UTL_SERDES_PR ConvertConstrProp(SERDES_CONSTR property)
{
    switch(property)
    {
    case SERDES_CONSTR_VSWING:
        return UTL_SERDES_PR_VSWING;
    case SERDES_CONSTR_VIL:
        return UTL_SERDES_PR_VIL;
    case SERDES_CONSTR_VIH:
        return UTL_SERDES_PR_VIH;
    case SERDES_CONSTR_VOB:
        return UTL_SERDES_PR_VOB;
    case SERDES_CONSTR_VCOM:
        return UTL_SERDES_PR_VCOM;
    case SERDES_CONSTR_EMPHASIS:
        return UTL_SERDES_PR_EMPHASIS;
    case SERDES_CONSTR_EMPHASIS_POST_TAP1:
        return UTL_SERDES_PR_EMPHASIS_POST_TAP1;
    case SERDES_CONSTR_EMPHASIS_POST_TAP2:
        return UTL_SERDES_PR_EMPHASIS_POST_TAP2;
    case SERDES_CONSTR_VOD:
        return UTL_SERDES_PR_VOD;
    case SERDES_CONSTR_VREF:
        return UTL_SERDES_PR_VREF;
    case SERDES_CONSTR_EQUALIZATION:
        return UTL_SERDES_PR_EQUALIZATION;
    case SERDES_CONSTR_EQUALIZATION_DCGAIN:
        return UTL_SERDES_PR_EQUALIZATION_DCGAIN;
    default:
        return UTL_SERDES_PR_INVALID;
    }//switch

    //if we get here then there is an error.
    return UTL_SERDES_PR_INVALID;
} //

//-------------------------------------------------------------------------------------------------
// Gets the contraints
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// GetConstraints for IntS
// Return the Constraints for the Serdes pin
//-------------------------------------------------------------------------------------------------
void UTL_SERDES::GetConstraints  (const PinM& Pin, SERDES_CONSTR Property, IntS& MaxConstraint, IntS& MinConstraint)
{
    IntS1D MaxConstraintS1D, MinConstraintS1D;
    GetConstraints ((const PinML) Pin, Property, MaxConstraintS1D, MinConstraintS1D);
    MaxConstraint = MaxConstraintS1D[0];
    MinConstraint = MinConstraintS1D[0];
} // UTL_SERDES::GetConstraints ()

void UTL_SERDES::GetConstraints  (const PinML& Pins, SERDES_CONSTR Property, IntS& MaxConstraint, IntS& MinConstraint)
{
    IntS1D MaxConstraintS1D, MinConstraintS1D;
    GetConstraints (Pins, Property, MaxConstraintS1D, MinConstraintS1D);
    MaxConstraint = MaxConstraintS1D[0];
    MinConstraint = MinConstraintS1D[0];
} // UTL_SERDES::GetConstraints ()

void UTL_SERDES::GetConstraints  (const PinML& Pins, SERDES_CONSTR Property, IntS1D& MaxConstraint, IntS1D& MinConstraint)
{
    IDRIVER_TRACE();
    UTL_SERDES_PR serdes_property = ConvertConstrProp(Property);
    if(serdes_property != UTL_SERDES_PR_INVALID )
        serdesPM->GetPropertyConstraints (serdes_property, Pins, MinConstraint, MaxConstraint);
} // UTL_SERDES::GetConstraints ()

//-------------------------------------------------------------------------------------------------
// GetConstraints for UnsignedS
void UTL_SERDES::GetConstraints  (const PinM& Pin, SERDES_CONSTR Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint)
{
    UnsignedS1D MaxConstraintS1D, MinConstraintS1D;
    GetConstraints ((const PinML) Pin, Property, MaxConstraintS1D, MinConstraintS1D);
    MaxConstraint = MaxConstraintS1D[0];
    MinConstraint = MinConstraintS1D[0];
} // UTL_SERDES::GetConstraints ()

void UTL_SERDES::GetConstraints  (const PinML& Pins, SERDES_CONSTR Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint)
{
    UnsignedS1D MaxConstraintS1D, MinConstraintS1D;
    GetConstraints (Pins, Property, MaxConstraintS1D, MinConstraintS1D);
    MaxConstraint = MaxConstraintS1D[0];
    MinConstraint = MinConstraintS1D[0];
} // UTL_SERDES::GetConstraints ()

void UTL_SERDES::GetConstraints  (const PinML& Pins, SERDES_CONSTR Property, UnsignedS1D& MaxConstraint, UnsignedS1D& MinConstraint)
{
    IDRIVER_TRACE();
    UTL_SERDES_PR serdes_property = ConvertConstrProp(Property);
    if(serdes_property != UTL_SERDES_PR_INVALID )
        serdesPM->GetPropertyConstraints (serdes_property, Pins, MinConstraint, MaxConstraint);
} // UTL_SERDES::GetConstraints ()

//-------------------------------------------------------------------------------------------------
// GetConstraints for FloatS
void UTL_SERDES::GetConstraints  (const PinM& Pin, SERDES_CONSTR Property, FloatS& MaxConstraint, FloatS& MinConstraint)
{
    FloatS1D MaxConstraintS1D, MinConstraintS1D;
    GetConstraints ((const PinML) Pin, Property, MaxConstraintS1D, MinConstraintS1D);
    MaxConstraint = MaxConstraintS1D[0];
    MinConstraint = MinConstraintS1D[0];
} // UTL_SERDES::GetConstraints ()

void UTL_SERDES::GetConstraints  (const PinML& Pins, SERDES_CONSTR Property, FloatS& MaxConstraint, FloatS& MinConstraint)
{
    FloatS1D MaxConstraintS1D, MinConstraintS1D;
    GetConstraints (Pins, Property, MaxConstraintS1D, MinConstraintS1D);
    MaxConstraint = MaxConstraintS1D[0];
    MinConstraint = MinConstraintS1D[0];
} // UTL_SERDES::GetConstraints ()

void UTL_SERDES::GetConstraints  (const PinML& Pins, SERDES_CONSTR Property, FloatS1D& MaxConstraint, FloatS1D& MinConstraint)
{
    IDRIVER_TRACE();
    UTL_SERDES_PR serdes_property = ConvertConstrProp(Property);
    if(serdes_property != UTL_SERDES_PR_INVALID )
        serdesPM->GetPropertyConstraints (serdes_property, Pins, MinConstraint, MaxConstraint);
} // UTL_SERDES::GetConstraints ()


//-------------------------------------------------------------------------------------------------
// Fixture Calibration
//-------------------------------------------------------------------------------------------------
using namespace LTXC;
using namespace std;
using Core::CalData;
namespace {
    // Create a new element, and use recursive XML tree traversal to place it at
    // the bottom of the sub-tree specified by the token-list of names.
    class CreateElement {
    public:
        CreateElement(Core::CalData::Element &node, char const *const nodeName, CalData::Element::ElemType nodeType) :
            nodeType(nodeType), nodeName(nodeName), element(0) {
            Cosmos::Token token(nodeName);
            growNode(node, token);
        }
        virtual ~CreateElement() {}

    private:
        Core::CalData::Element::ElemType nodeType;
        char const *const nodeName;
        Core::CalData::ElementPtr element;

        Core::CalData::Element &growNode(Core::CalData::Element &node, Cosmos::Token &token) {
            bool isSelf(node.keyToken() == token);
            std::string currentToken(token.str(true));
            if (!token.more()) { // leaf node: create with a specified element type.
                if (!isSelf)
                    element = &node.create(currentToken.c_str(), nodeType);
                else if (node.elemType() == nodeType)
                    element = &node; // Compatible re-use.
                else {
                    std::ostringstream detail;
                    detail << "Node="<<nodeName
                           << ", type="<<node.typeName(node.elemType())
                           << ", requested="<<node.typeName(nodeType);
                    COSMOS_THROW(Cosmos::RuntimeError, "CreateElement incompatible element type for re-use.", detail.str());
                }
                return *element.get();
            }
            else {
                // Create a branch in the XML tree, and descend to the next level of the tree.
                token.next();
                return growNode(isSelf?node:node.create(currentToken.c_str()), token);
            }
        }
    };

    bool utlCheckCalDebug() {
        static int debug_flag = -1;
        if (debug_flag < 0) 
            debug_flag = (getenv("CAL_DEBUG") != NULL) ? true : false;
        return bool(debug_flag);
    }

    bool utl_BackupCalFile(const StringS &file_path) {
        struct stat stbuf;
        StringS temp = file_path;
        temp += ".bak.1";
        int len = temp.Length();
        for (int rev = 5; rev > 0; rev--) {
            temp[len - 1] =  char('0' + rev);
            if (stat(temp, &stbuf) != -1) {
                if (rev == 5)
                    remove((const char *)temp);
                else {
                    StringS temp2 = temp;
                    temp2[len - 1] = char('0' + (rev + 1));
                    rename((const char *)temp, (const char *)temp2);
                }
            }
        }
        if (stat(file_path, &stbuf) != -1) {
            StringS temp2 = file_path;
            temp2 += ".bak.1";
            rename((const char *)file_path, (const char *)temp2);
            return true;
        }
        return false;
    }

    int UTL_FIXTURE_CAL_DEBUG = 0;
}

TMResultM UTL_SERDES::CalibrateFixture (const PinML& Pins, const StringS& FileName, const BoolS& LoadFromFile)
{
    IDRIVER_TRACE();
    TMResultM Stat(TM_PASS);
    if ((LoadFromFile == true) && ((FileName.Valid() == false) || (FileName.Length() < 1))) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SERDES.CalibrateFixture - Empty FileName parameter specified when LoadFromFile was set to true.");
        Stat = TM_FAIL;
        return Stat;
    }

    double min = 100.0, max = -100.0;
    StringS FilePath = UTLCalibration::GetCalFilePath();
    FilePath += FileName;
    FilePath += ".xml";
    bool FixtureFileOK = true;

    //If 'LoadFromFile' is selected check that the file exists
    if (LoadFromFile == true) {
        //Check fixture cal file
        PinML temp = Pins;
        UTL_CalFileStatusStruct FileStatus(FilePath, true, false);
        serdesPM->ReadProperty(UTL_SERDES_PR_CALFILE_STATUS, temp, FileStatus);
        if (!FileStatus.Result)
            FixtureFileOK = false;
    }

    //If user did not input a valid pin group, loop through the active
    //Adapterboard object and stuff 'temp' with the pins.
    PinML temp = Pins;
    if (Pins.ValidGroup() == false) {
        Adapterboard AD = TestProg.GetActiveAdapterboard();
        if (AD.Valid()) {
            vector<PinType> SerDesPinTypes;
            PinML ADpins = AD.GetPinList();
            unsigned int npins = ADpins.GetNumPins();
            unsigned int ii = 0;

            //Loop through all adapter board pins and get pin type for each
            for (ii = 0; ii < npins; ii++) {
                PinType pt = ADpins[ii].GetPinType();
                if (pt.Valid() && (pt.GetBasicType() == PINTYPE_SERDES_PIN)) {
                    bool found = false;
                    for (unsigned int zz = 0; zz < SerDesPinTypes.size(); zz++) {
                        if (SerDesPinTypes[zz] == pt) {
                            //Found this pin already - don't need to add it again
                            found = true;
                            break;
                        }
                    }
                    if (found == false)
                        SerDesPinTypes.push_back(pt);
                }
            }

            //Add all pins found to 'temp'
            for (ii = 0; ii < SerDesPinTypes.size(); ii++) {
                temp += SerDesPinTypes[ii].GetPins();
            }
        }
    }

    if (temp.ValidGroup() && (temp.GetNumPins() > 0)) {
        if ((Stat == TM_PASS) && (serdesPM -> GetProgramRunning()) && ((UTL_DRIVER_MANAGER::isSimulator() == false) || utlCheckCalDebug())) {
            UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
            FloatM1D Offs(temp.GetNumPins(), -100.0);
            Adapterboard AD = TestProg.GetActiveAdapterboard();
            if (AD.Valid()) {  // go get any defined offsets from the active Adapterboard
                FloatML ADoffs = AD.GetCalibrationRTD(temp);
                if (ADoffs.Valid() && (ADoffs.GetSize() == temp.GetNumPins()))
                    Offs = CONV.ListToArray(ADoffs);
            }

            if ((LoadFromFile == true) && (FixtureFileOK == true)) {
                // go get the values out of the file and distribute them into the array

                cout << "Start of SERDES.CalibrateFixture ... Loading from file" << endl;
                CalData SavedLengths;
                SavedLengths.setContainer(new Core::CalFile((const char *)FilePath));
                SavedLengths.load();                            // load in factors
                const CalData::Element &root(SavedLengths.root());
                const CalData::Element &lengths(root["DIBLengths"]);
                const utl_IPinML PI = UTL_GetInternalPinML(temp);
                utl_IPinMLIter p1;
                utl_IRWFloatM1DIter FD(Offs, p1);
                for (p1 = PI.Begin(); !p1.End(); ++p1) {
                    if (*FD < -1.0) {                           // not defined yet
                        const char *res_name = RM -> GetResourceName((*p1).GetResource());
                        if (res_name != NULL) {
                            if (lengths.find(res_name) != NULL) {
                                *FD = lengths[res_name].getD();
                                if (*FD < min) min = *FD;
                                if (*FD > max) max = *FD;

                                if (UTL_FIXTURE_CAL_DEBUG)
                                    printf("Found user-defined LB length of %e for pin %d of site %d\n", *FD, ((*p1).GetPinIndex()), ((*p1).GetSite()));
                            }
                            else {
                                cout << "SERDES.CalibrateFixture: No factor length found for " << setw(16) << left << res_name << " in " << FilePath << endl;
                                Stat[(*p1).GetSite()] = TM_FAIL;
                            }
                        }
                    }
                    else {
                        if (*FD < min) min = *FD;
                        if (*FD > max) max = *FD;

                        if (UTL_FIXTURE_CAL_DEBUG)
                            printf("Found stored LB length of %e for pin %d of site %d\n", *FD, ((*p1).GetPinIndex()), ((*p1).GetSite()));
                    }
                }
            }
            else {                                      // call the driver to do the TDR measurement
                bool notify = false;

                cout << "Start of SERDES.CalibrateFixture ... ";
                if ((LoadFromFile == true) && (FixtureFileOK == false))
                    cout << "Re-executing calibration due to missing/invalid cal file";
                else
                    cout << "Executing calibration";
                cout << endl;

                UTL_CalibrateFixtureStruct MeasFixture(temp, -100.0);
                UTL_CalibrateFixtureStruct MeasFixtureSimVal(temp, 3.0e-9);
                if (UTL_DRIVER_MANAGER::isSimulator() == true)
                    MeasFixture=MeasFixtureSimVal;

                MeasFixture.PinStats = false;

                utl_IPinML PI = UTL_GetInternalPinML(temp);
                PI.DisableInvalidPins();  //SPR 140641 - disable NULL_PINs

                utl_IPinMLIter p1;
                utl_IRWFloatM1DIter FD(Offs, p1);

                //Loop through all pins/sites and see if any pins need to be measured
                for (p1 = PI.Begin(); !p1.End(); ++p1) {  // transfer new measurements
                    if (*FD < -1.0) {
                        MeasFixture.PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] = true;
                        notify = true; // at least one pin requires measurement
                        if (UTL_FIXTURE_CAL_DEBUG)
                            printf("Found invalid user-defined LB length of %e for pin %d of site %d\n",
                                   *FD, ((*p1).GetPinIndex()), ((*p1).GetSite()));
                    }
                    else {
                        //We found a user defined LB length
                        MeasFixture.Values[(*p1).GetSite()][(*p1).GetPinIndex()] = *FD;
                        if (UTL_FIXTURE_CAL_DEBUG)
                            printf("Found user-defined LB length of %e for pin %d of site %d\n", *FD, ((*p1).GetPinIndex()), ((*p1).GetSite()));
                    }
                }

                //If any pin requires measurement, notify user to remove DUT from socket
                if ((notify) && (!getenv("ev_TcalNoPrompt"))) {
                    bool DutRemoved = UTLCalibration::NotifyToRemoveDUT(); // returns true if user selects Yes or Yes-to-all.
                    if (DutRemoved==false){
                        cout << " Skipping SERDES.CalibrateFixture at user request " << endl;
                        return TM_FAIL;
                    }
                }

                if (notify)  // Execute fixture cal if at least one pin requires measurements
                    serdesPM->ReadProperty(UTL_SERDES_PR_CAL_FIXTURE, temp, MeasFixture);

                //Save fixture lengths to file
                if (FileName.Valid() && (FileName.Length() > 0)) {
                    CalData SavedLengths;
                    utl_BackupCalFile(FilePath);
                    SavedLengths.setContainer(new Core::CalFile((const char *)FilePath));
                    CalData::Element &root(SavedLengths.writeAccess("FixtureCalibration"));
                    CalData::Element &lengths = root.create("DIBLengths", CalData::Element::Branch);
                    utl_IRFloatM1DIter CD(MeasFixture.Values, p1);
                    for (p1 = PI.Begin(); !p1.End(); ++p1) {  // transfer new measurements
                        //if FD value is default, update it
                        if (*FD < -1.0)
                            (*FD) = (*CD);

                        //if CD value is valid, write it to the file
                        if (utlCheckCalDebug() ||  (*CD >= -1.0)) {
                            const char *res_name = RM -> GetResourceName((*p1).GetResource());
                            if (res_name != NULL) {
                                CreateElement(lengths, res_name, CalData::Element::DValue);
                                lengths[res_name].setDefault(*CD);

                                if (UTL_FIXTURE_CAL_DEBUG) {
                                    printf("Writing LB length of %e for %s to file \n", *CD, res_name);
                                }
                            }
                        }
                    }
                    SavedLengths.save();
                }
                else {
                    const utl_IPinML PI = UTL_GetInternalPinML(temp);
                    utl_IPinMLIter p1;
                    utl_IRWFloatM1DIter FD(Offs, p1);
                    utl_IRFloatM1DIter CD(MeasFixture.Values, p1);
                    for (p1 = PI.Begin(); !p1.End(); ++p1) {
                        if (*FD < -1.0)
                            (*FD) = (*CD);
                    }
                }
            }  //Measure lengths

            UTL_CalibrateFixtureStruct LdFixture;
            LdFixture.Values = Offs;
            LdFixture.PinStats.Resize(Offs.GetSize(), true);

            // Send the offsets to the physical drivers
            serdesPM -> WriteProperty(UTL_SERDES_PR_CAL_FIXTURE, temp, LdFixture);

            // process errors
            utl_IPinML PI = UTL_GetInternalPinML(temp);
            PI.DisableInvalidPins();

            utl_IPinMLIter p1;
            utl_IRWFloatM1DIter FD(Offs, p1);
            for (p1 = PI.Begin(); !p1.End(); ++p1) {
                if (LdFixture.PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] == false) {
                    Stat[(*p1).GetSite()] = TM_FAIL;
                    StringS res_name = RM -> GetResourceName((*p1).GetResource());
                    FloatS ErrVal(*FD);
                    ErrVal.SetUnits("S");
                    ErrVal.SetUnitRange(1e-9);
                    cout << "   *** Error loading pin " << temp[(*p1).GetPinIndex()] << ", site " << (*p1).GetSite() << ", channel " << res_name << " with offset of " << ErrVal << "." << endl;
                }
                else {
                    if (*FD < min) min = *FD;
                    if (*FD > max) max = *FD;
                    if (UTL_FIXTURE_CAL_DEBUG) printf("LdFixture found LB length of %e for pin %d of site %d\n", *FD, ((*p1).GetPinIndex()), ((*p1).GetSite()));
                }
            }
            FloatS minS(min);
            minS.SetUnits("S");
            minS.SetUnitRange(200e-12);
            FloatS maxS(max);
            maxS.SetUnits("S");
            maxS.SetUnitRange(200e-12);
            cout << "Completed SERDES.CalibrateFixture - Min loaded length = " << minS << " - Max loaded length = " << maxS << "." << endl;
        }
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SERDES.CalibrateFixture - No valid serdes pins found in Adapterboard.");
        Stat = TM_FAIL;
    }
    return Stat;
}

//-------------------------------------------------------------------------------------------------
