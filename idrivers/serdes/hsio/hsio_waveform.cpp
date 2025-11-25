// *****************************************************************************
// hsio_waveform.cpp
// This is the physical driver waveform syntax of the HSIO.
// *****************************************************************************

#include "hsio.h"
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"
#include "hsio_waveform_manager.h"
#include "HsioIterator.h"

// ---------------------------------------------------------------------------
// Static pointers to manager instances
// ---------------------------------------------------------------------------
extern HSIO_WAVEFORM_MANAGER *hsioWMPtr;  // Defined / initialized in hsio_driver.cpp
extern HSIO_SEQUENCE_MANAGER *hsioSMPtr;  // Defined / initialized in hsio_driver.cpp
extern UTL_WAVEFORM_MANAGER *serdesWMPtr; // Defined / initialized in hsio_driver.cpp

// Structure retained between read and subsequent data collection
static const UTL_SERDES_READ_CAPTURE_WF_STRUCT *MostRecentWaveformReadSettingsPtr = NULL;

// *****************************************************************************
// Properties classes

//-------------------------------------------------------------------------------
// I.  Structure Properties
//

//-------------------------------------------------------------------------------
// HSIO_PR_DEFINE_CAPTURE_WF()
class HSIO_PR_DEFINE_CAPTURE_WF : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PR_DEFINE_CAPTURE_WF (int /* maxResourcesPerModule */) :
        UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_DEFINE_CAPTURE_WF,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                               UTL_PROPERTY_WITHOUT_CACHE |
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS))
    {
        // Intentionally left blank
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
}; // class HSIO_PR_DEFINE_CAPTURE_WF

// ---------------------------------------------------------------------------

bool HSIO_PR_DEFINE_CAPTURE_WF::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_DEFINE_CAPTURE_WF_STRUCT& st = (const UTL_SERDES_DEFINE_CAPTURE_WF_STRUCT&) value;
    // Validate the NumSymbols to be valid HSIO setting
    int num_symbols = st.NumSymbols;
    if ((num_symbols < 16) || ((num_symbols % 4) != 0)) {
        EV_String errorStr;
        errorStr.sprintf ("Error detected in definition of serdes capture waveform '%s'. Number of symbols %d is not valid. Number of symbols must be greater or equal to 16 and multiples of 4.", (const char *)(st.WaveformName), num_symbols);
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if ((num_symbols < 16) || ...)
    // Validate that only RX pins are supplied
    HsioIterator txIter (pins, HsioIterator::hsio_resource_grp_2_tx);
    HsioIterator rxIter (pins, HsioIterator::hsio_resource_grp_2_rx);
    if (txIter.NumResources () != 0) {
        EV_String errorStr;
        errorStr.sprintf ("Error detected in definition of serdes capture waveform '%s'. Only RX pin resources are allowed for capture waveform. Capture waveform pins contains one or more TX pin resource.", (const char *)(st.WaveformName));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if (rxIter.NumResources () != 0)
    if (rxIter.NumResources () == 0) {
        EV_String errorStr;
        errorStr.sprintf ("Error detected in definition of serdes capture waveform '%s'. Capture waveform does not contain any RX resource. Capture waveform needs pin with RX resource.", (const char *)(st.WaveformName));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if (rxIter.NumResources () == 0)
    return (true);
} // HSIO_PR_DEFINE_CAPTURE_WF::Validate ()

// ---------------------------------------------------------------------------

bool HSIO_PR_DEFINE_CAPTURE_WF::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_DEFINE_CAPTURE_WF_STRUCT& st = (const UTL_SERDES_DEFINE_CAPTURE_WF_STRUCT&) value;
    // Validate the NumSymbols to be valid HSIO setting
    int num_symbols = st.NumSymbols;
    if ((num_symbols < 16) || ((num_symbols % 4) != 0)) {
        EV_String errorStr;
        errorStr.sprintf("Error detected in definition of serdes capture waveform '%s'. Number of symbols %d is not valid. Number of symbols must be greater or equal to 16 and multiples of 4.", (const char *) (st.WaveformName), num_symbols);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.getString());
        return (false);
    } // if ((num_symbols < 16) || ...)
    // Ensure the waveform exists.  If not give an error.
    UTL_SERDES_WAVEFORM *waveform = FindSerdesWaveform (serdesWMPtr, st.WaveformName);
    // Get the pins for the defined waveform
    const utl_IPinML pins = UTL_GetInternalPinML(waveform -> GetPins());
    // Validate that only RX pins are supplied
    HsioIterator txIter(pins, HsioIterator::hsio_resource_grp_2_tx, pinIndex);
    HsioIterator rxIter(pins, HsioIterator::hsio_resource_grp_2_rx, pinIndex);
    if (txIter.NumResources() != 0) {
        EV_String errorStr;
        errorStr.sprintf("Error detected in definition of serdes capture waveform '%s'. Only RX pin resources are allowed for capture waveform. Capture waveform pins contains one or more TX pin resource.", (const char *) (st.WaveformName));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.getString());
        return (false);
    } // if (rxIter.NumResources () != 0)
    if (rxIter.NumResources() == 0) {
        EV_String errorStr;
        errorStr.sprintf("Error detected in definition of serdes capture waveform '%s'. Capture waveform does not contain any RX resource. Capture waveform needs pin with RX resource.", (const char *) (st.WaveformName));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.getString());
        return (false);
    } // if (rxIter.NumResources () == 0)
    return (true);
} // HSIO_PR_DEFINE_CAPTURE_WF::Validate ()

// ---------------------------------------------------------------------------

void HSIO_PR_DEFINE_CAPTURE_WF::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_SERDES_DEFINE_CAPTURE_WF_STRUCT& st = (const UTL_SERDES_DEFINE_CAPTURE_WF_STRUCT&) value;
    // Passed the validation stage, add the waveform to the HSIO waveform manager
    hsioWMPtr -> addCaptureWaveform (st.WaveformName, HSIO_RX_SDRAM_PIN_MEMORY_MANAGER);
} // HSIO_PR_DEFINE_CAPTURE_WF::Write ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// HSIO_PR_DEFINE_SEND_WF()
class HSIO_PR_DEFINE_SEND_WF : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PR_DEFINE_SEND_WF (int /* maxResourcesPerModule */) :
        UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_DEFINE_SEND_WF,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                               UTL_PROPERTY_WITHOUT_CACHE |
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS))
    {
        // Intentionally left blank
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
}; // class HSIO_PR_DEFINE_SEND_WF

// ---------------------------------------------------------------------------

bool HSIO_PR_DEFINE_SEND_WF::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_DEFINE_SEND_WF_STRUCT& st = (const UTL_SERDES_DEFINE_SEND_WF_STRUCT&) value;
    // Validate the NumSymbols to be valid HSIO setting
    int num_symbols = st.DataArray.GetSize (1) * 2;  // There are 2 10-bit symbols per DataArray
    if ((num_symbols < 16) || ((num_symbols % 4) != 0)) {
        EV_String errorStr;
        errorStr.sprintf ("Error detected in definition of serdes send waveform '%s'. Number of symbols %d (length of send data symbol array) is not valid. Number of symbols must be greater or equal to 16 and multiples of 4.", (const char *)(st.WaveformName), num_symbols);
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if ((num_symbols < 16) || ...)
    // Validate that only TX pins are supplied
    HsioIterator txIter (pins, HsioIterator::hsio_resource_grp_2_tx);
    HsioIterator rxIter (pins, HsioIterator::hsio_resource_grp_2_rx);
    if (rxIter.NumResources () != 0) {
        EV_String errorStr;
        errorStr.sprintf ("Error detected in definition of serdes send waveform '%s'. Only TX pin resources are allowed for send waveform. Send waveform pins contains one or more RX pin resource.", (const char *)(st.WaveformName));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if (rxIter.NumResources () != 0)
    // Validate that atleast single TX pins is supplied
    if (txIter.NumResources () == 0) {
        EV_String errorStr;
        errorStr.sprintf ("Error detected in definition of serdes send waveform '%s'. Send waveform does not contain any TX resource. Send waveform needs pin with TX resource.", (const char *)(st.WaveformName));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if (txIter.NumResources () == 0)
    return (true);
} // HSIO_PR_DEFINE_SEND_WF::Validate ()

// ---------------------------------------------------------------------------

bool HSIO_PR_DEFINE_SEND_WF::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_DEFINE_SEND_WF_STRUCT& st = (const UTL_SERDES_DEFINE_SEND_WF_STRUCT&) value;
    // Validate the NumSymbols to be valid HSIO setting
    int num_symbols = st.DataArray.GetSize (1) * 2;  // There are 2 10-bit symbols per DataArray
    if ((num_symbols < 16) || ((num_symbols % 4) != 0)) {
        EV_String errorStr;
        errorStr.sprintf ("Error detected in definition of serdes send waveform '%s'. Number of symbols %d (length of send data symbol array) is not valid. Number of symbols must be greater or equal to 16 and multiples of 4.", (const char *)(st.WaveformName), num_symbols);
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if ((num_symbols < 16) || ...)
    // Ensure the waveform exists.  If not give an error.
    UTL_SERDES_WAVEFORM *waveform = FindSerdesWaveform (serdesWMPtr, st.WaveformName);
    // Get the pins for the defined waveform
    const utl_IPinML pins = UTL_GetInternalPinML(waveform -> GetPins());
    // Validate that only TX pins are supplied
    HsioIterator txIter(pins, HsioIterator::hsio_resource_grp_2_tx, pinIndex);
    HsioIterator rxIter(pins, HsioIterator::hsio_resource_grp_2_rx, pinIndex);
    if (rxIter.NumResources() != 0) {
        EV_String errorStr;
        errorStr.sprintf("Error detected in definition of serdes send waveform '%s'. Only TX pin resources are allowed for send waveform. Send waveform pins contains one or more RX pin resource.", (const char *) (st.WaveformName));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.getString());
        return (false);
    } // if (rxIter.NumResources () != 0)
    // Validate that atleast single TX pins is supplied
    if (txIter.NumResources() == 0) {
        EV_String errorStr;
        errorStr.sprintf("Error detected in definition of serdes send waveform '%s'. Send waveform does not contain any TX resource. Send waveform needs pin with TX resource.", (const char *) (st.WaveformName));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.getString());
        return (false);
    } // if (txIter.NumResources () == 0)
    return (true);
} // HSIO_PR_DEFINE_SEND_WF::Validate ()

// ---------------------------------------------------------------------------

void HSIO_PR_DEFINE_SEND_WF::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_SERDES_DEFINE_SEND_WF_STRUCT& st = (const UTL_SERDES_DEFINE_SEND_WF_STRUCT&) value;
    // Passed the validation stage, add the waveform to the HSIO waveform manager
    hsioWMPtr -> addSendWaveform (st.WaveformName, st.DataArray, HSIO_TX_SDRAM_PIN_MEMORY_MANAGER);
} // HSIO_PR_DEFINE_SEND_WF::Write ()

// ---------------------------------------------------------------------------
//----------------------------------------------------------------------------
// HSIO_PR_READ_CAPTURE_WF()
class HSIO_PR_READ_CAPTURE_WF : public  UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PR_READ_CAPTURE_WF (int /* maxResourcesPerModule */) :
        UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_READ_CAPTURE_WF,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                               UTL_PROPERTY_WITHOUT_CACHE |
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS))
    {
        // Intentionally left blank
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT & value);
}; // class HSIO_PR_READ_CAPTURE_WF

// ---------------------------------------------------------------------------

bool HSIO_PR_READ_CAPTURE_WF::Validate (const utl_IPinML& /* pins */, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_READ_CAPTURE_WF_STRUCT& st = (const UTL_SERDES_READ_CAPTURE_WF_STRUCT&) value;
    // Validate the sequence name is valid
    HSIO_SEQUENCE *sequencePtr = hsioSMPtr -> findSequence ((const char *)(st.SequenceName));
    if (sequencePtr == NULL) {
        EV_String errorStr;
        errorStr.sprintf ("Failed to find sequence '%s' in HSIO Sequence Manager.", (const char *)(st.SequenceName));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if (sequencePtr == NULL)
    // Validate the waveform name is valid
    HSIO_WAVEFORM *waveformPtr = hsioWMPtr -> findWaveform ((const char *)(st.WaveformName));
    if (waveformPtr == NULL) {
        EV_String errorStr;
        errorStr.sprintf ("Failed to find waveform '%s' in HSIO Waveform Manager.", (const char *)(st.WaveformName));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if (waveformPtr == NULL)
    // Validate the waveform exist in the given sequence
    // Intentionally not done, since its already been done in generic driver.
    return (true);
} // HSIO_PR_READ_CAPTURE_WF::Validate ()

// ---------------------------------------------------------------------------

bool HSIO_PR_READ_CAPTURE_WF::Validate (int /* hwType */, int /* pinIndex */, const UTL_GENERIC_STRUCT& value) const
{
    // Note: Since its not a pin-based property, call regular validate
    const utl_IPinML ipins;
    return (this -> Validate (ipins, value));
} // HSIO_PR_READ_CAPTURE_WF::Validate ()

// ---------------------------------------------------------------------------

void HSIO_PR_READ_CAPTURE_WF::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // Passed the validation stage, save the settings for read that will be used by HSIO_PR_WAVEFORM_DATA property
    MostRecentWaveformReadSettingsPtr = &((const UTL_SERDES_READ_CAPTURE_WF_STRUCT &)value);
} // HSIO_PR_READ_CAPTURE_WF::Write ()

// ---------------------------------------------------------------------------
//----------------------------------------------------------------------------
// HSIO_PR_WAVEFORM_CONTROL()
class HSIO_PR_WAVEFORM_CONTROL : public UTL_PROPERTY_STRUCT
{
public:
    HSIO_PR_WAVEFORM_CONTROL (int /* maxResourcesPerModule */) :
        UTL_PROPERTY_STRUCT (UTL_SERDES_PR_WAVEFORM_CONTROL,
                             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY  |
                                                         UTL_PROPERTY_WITHOUT_CACHE |
                                                         UTL_PROPERTY_WITHOUT_VALIDATE |
                                                         UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                         UTL_PROPERTY_WITHOUT_LOCAL_SS))

    {
        // Intentionally left blank
    }

    void Write (const UTL_GENERIC_STRUCT& value);
}; // class HSIO_PR_WAVEFORM_CONTROL

void HSIO_PR_WAVEFORM_CONTROL::Write (const UTL_GENERIC_STRUCT& value)
{
    // get reference to struct
    //
    const UTL_SERDES_WAVEFORM_CONTROL_STRUCT& st = (const UTL_SERDES_WAVEFORM_CONTROL_STRUCT&) value;

    // Check if any Pins valid for this property
    UTL_WAVEFORM *uwav(serdesWMPtr->FindWaveform(st.WaveformName));
    if (uwav != NULL) {
	utl_IPinML uipins(UTL_GetInternalPinML(uwav->GetPins()));
	uipins.SetFilter(utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
	LTXC::Core::Resource res(uipins.GetFilteredTesterBusResource());
	if (res.any() == false)
	    return ;  // nothing for this driver.
    }

    // Passed the validation stage, add the waveform to the HSIO waveform manager
    switch (st.Task) {
    case UTL_SERDES_WAVEFORM_DELETE_TASK:
        // Delete st.WaveformName
        hsioWMPtr -> removeWaveform (st.WaveformName);
        break;
    case UTL_SERDES_WAVEFORM_DELETE_ALL_TASK:
        // Delete all sequences
        hsioSMPtr -> removeAllSequences ();
        // Delete all waveforms
        hsioWMPtr -> removeAllWaveforms ();
        break;
    default:
        // Unknown task. Ignore it.
        break;
    } // switch (st.Task)
} // HSIO_PR_WAVEFORM_CONTROL::Write ()


//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
// II. Individual Properties
//

//-------------------------------------------------------------------------------
// HSIO_PR_WAVEFORM_DATA()
class HSIO_PR_WAVEFORM_DATA : public  UTL_PROPERTY_UNSIGNED_M2D
{
public:
    HSIO_PR_WAVEFORM_DATA (int /* maxResourcesPerModule */) :
        UTL_PROPERTY_UNSIGNED_M2D (UTL_SERDES_PR_READ_CAPTURE_WF_DATA,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY  |
                                                               UTL_PROPERTY_WITHOUT_CACHE |
                                                               UTL_PROPERTY_WITHOUT_VALIDATE |
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS))
    {
        // Intentionally left blank
    }

    void Read (UnsignedM2D& value);
}; // class HSIO_PR_WAVEFORM_DATA

// ---------------------------------------------------------------------------

void HSIO_PR_WAVEFORM_DATA::Read (UnsignedM2D& value)
{
    // Check if any Pins valid for this property
    if (MostRecentWaveformReadSettingsPtr != NULL) {
	UTL_SEQUENCE *useq(serdesWMPtr->FindSequence(MostRecentWaveformReadSettingsPtr -> SequenceName));
	if (useq != NULL) {
	    utl_IPinML uipins(UTL_GetInternalPinML(useq->GetPins()));
	    uipins.SetFilter(utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
	    LTXC::Core::Resource res(uipins.GetFilteredTesterBusResource());
	    if (res.any() == false)
		return;  // nothing for this driver but not an error so return
	}
    }

    if (MostRecentWaveformReadSettingsPtr == NULL) {
        UTL_ReportError (UTL_ERR_INTERNAL, "HSIO_PR_WAVEFORM_DATA::Read () was invoked without prior invocation of HSIO_PR_READ_CAPTURE_WF.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    } // if (MostRecentWaveformReadSettingsPtr == NULL)
    // Read the waveform for the given sequence
    hsioWMPtr -> collectWaveformData (MostRecentWaveformReadSettingsPtr -> SequenceName,
                                      MostRecentWaveformReadSettingsPtr -> WaveformName,
                                      value);
} // HSIO_PR_WAVEFORM_DATA::Read ()

// ---------------------------------------------------------------------------
//----------------------------------------------------------------------------

void HSIO_DRIVER::InitializeWaveform ()
{
    // I.  Structure Proporties
    RegisterProperty (new HSIO_PR_DEFINE_CAPTURE_WF (maxResourcesPerModule));
    RegisterProperty (new HSIO_PR_DEFINE_SEND_WF (maxResourcesPerModule));
    RegisterProperty (new HSIO_PR_READ_CAPTURE_WF (maxResourcesPerModule));

    // II.  Individual Properties
    RegisterProperty (new HSIO_PR_WAVEFORM_CONTROL (maxResourcesPerModule));
    RegisterProperty (new HSIO_PR_WAVEFORM_DATA (maxResourcesPerModule));
} // HSIO_DRIVER::InitializeWaveform ()

//-------------------------------------------------------------------------------

