// *****************************************************************************
// hsio_sequencer.cpp
// This is the physical driver sequencer syntax of the HSIO.
// *****************************************************************************

#include "hsio.h"
#include "include/primitives.h"
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "hsio_waveform_manager.h"
#include "hsio_misc.h"
#include "HsioIterator.h"

// static UTL_PROPERTY_MANAGER* propMgr;

// ---------------------------------------------------------------------------
// Static pointers to manager instances
// ---------------------------------------------------------------------------
extern HSIO_SEQUENCE_MANAGER *hsioSMPtr;     // Defined / initialized in hsio_driver.cpp
extern HSIO_WAVEFORM_MANAGER *hsioWMPtr;     // Defined / initialized in hsio_driver.cpp
extern UTL_WAVEFORM_MANAGER *serdesWMPtr;    // Defined / initialized in hsio_driver.cpp
extern HSIO_PR_TIMEOUT *TimeoutPropertyPtr;  // Defined in hsio_driver.cpp / initialized in hsio_misc.cpp

// *****************************************************************************
// Properties classes

// ---------------------------------------------------------------------------
// I.  Structure Properties
//

// ---------------------------------------------------------------------------
// HSIO_PR_SEQUENCER_CONTROL()
class HSIO_PR_SEQUENCER_CONTROL : public UTL_PROPERTY_STRUCT
{
public:
    HSIO_PR_SEQUENCER_CONTROL (int /* maxResourcesPerModule */) :
        UTL_PROPERTY_STRUCT (UTL_SERDES_PR_SEQUENCER_CONTROL,
                             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                         UTL_PROPERTY_WITHOUT_CACHE |
                                                         UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                         UTL_PROPERTY_WITHOUT_LOCAL_SS))
    {
        // Intentionally left blank
    }

    bool Validate (const UTL_GENERIC_STRUCT& value) const;
    void Write (const UTL_GENERIC_STRUCT& value);
}; // class HSIO_PR_SEQUENCER_CONTROL

// ---------------------------------------------------------------------------

bool HSIO_PR_SEQUENCER_CONTROL::Validate (const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_SEQUENCER_CNTRL_STRUCT& st = (const UTL_SERDES_SEQUENCER_CNTRL_STRUCT&)value;

    // Check if any Pins valid for this property
    UTL_SEQUENCE *useq(serdesWMPtr->FindSequence(st.SequenceName));
    if (useq != NULL) {
	utl_IPinML uipins(UTL_GetInternalPinML (useq->GetPins()));
	uipins.SetFilter(utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
	LTXC::Core::Resource res(uipins.GetFilteredTesterBusResource());
	if (res.any() == false)
	    return true;  // nothing for this driver but not an error so return true
    }

    switch (st.Task) {
    case UTL_SERDES_SEQUENCER_START_TASK: {
        // Validate the sequence is valid
        HSIO_SEQUENCE *hsioSeqPtr = hsioSMPtr -> findSequence (st.SequenceName);
        if (hsioSeqPtr == NULL) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid HSIO sequence '%s' detected.", (const char *)(st.SequenceName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        } // if (hsioSeqPtr == NULL)
        if (hsioSeqPtr -> getSeqDefCompleted () == false) {
            EV_String errorStr;
            errorStr.sprintf ("Definition of HSIO sequence '%s' is not complete. Use SERDES.EndSequence () to complete sequence definition.", (const char *)(st.SequenceName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        } // if (hsioSeqPtr -> getSeqDefCompleted () == false)

        // Validate if test resources have been defined in timing setup
        HsioModeSelect *HsioModeSelectPtr = HsioModeSelect::getInstance ();
        UTL::PinML pins = hsioSeqPtr->getPins();
        utl_IPinML iPins = UTL_GetInternalPinML (pins);
        iPins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));

        if (hsioSeqPtr->getSequenceType() == HSIO_SEQUENCE::HSIO_SEQUENCE_TYPE_SEND) {
            HsioIterator Loop_SeqTX4 (iPins, HsioIterator::hsio_resource_grp_4_tx); // fmt04, four writes per HSIO Lapis
            EV_String errorStr;
            int errCount = 0;
            while (Loop_SeqTX4.Next () != NO_MORE_RESOURCES) {
                if (!HsioModeSelectPtr->getResourceUsage (Loop_SeqTX4.GetInstance ())) {
                    if (errCount == 0) {
                        errorStr.sprintf ("Failed to start sequence '%s'. Trying to use following Tx resources without the timing setup:\n", (const char *)(st.SequenceName));
                    }
                    const utl_PinSRec *pinRec = Loop_SeqTX4.GetPinSRec();
                    if (++errCount > 6) {
                        errorStr += "  ...\n";
                        break;
                    }
                    EV_String pinStr;
                    pinStr.sprintf("  Pin: %s, Site: %d, Resource: %s\n", (const char *)pinRec->GetPinName(), pinRec->GetSite(), (const char *)pinRec->GetResourceName());
                    errorStr += pinStr;
                }
            } // while (Loop_SeqTX4.Next () != NO_MORE_RESOURCES)
            if (errCount != 0) {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (errCount != 0)

            // If using SDRAM, verify that there are no conflicts with TX & RX resources using SDRAM
            if (hsioSeqPtr->HasDramUsage()) {
                EV_String errorStr;
                int errCount = 0;
                int resource = NO_MORE_RESOURCES;
                HsioIterator Loop_SeqTX16 (iPins, HsioIterator::hsio_resource_grp_16_tx); // fmt16, one per SD
                while ((resource = Loop_SeqTX16.Next ()) != NO_MORE_RESOURCES) {
                    int sdIndex = HSIOSupport::ConvertResourceToSdIndex (resource);
                    HsioSdMode sdMode = HsioModeSelectPtr->getHsioSdMode(sdIndex);
                    if (sdMode != HSIO_SD_MODE_TRANS) {
                        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::start () - SD not properly configured.");
                        if (errCount == 0) {
                            errorStr.sprintf ("Failed to start sequence '%s'. Conflicting usage of the DRAM detected based on timing setup. HSIO instrument requires mutually exclusive usage of DRAM between Tx and Rx resources. Current setup uses both Tx and Rx resources, invalidating use of DRAM", hsioSeqPtr->getName ());
                        }
                        HsioIterator Loop_SeqTX4 (iPins, HsioIterator::hsio_resource_grp_4_tx); // fmt04, one per lane
                        int resource2 = NO_MORE_RESOURCES;
                        while ((resource2 = Loop_SeqTX4.Next ()) != NO_MORE_RESOURCES) {
                            if (HSIOSupport::ConvertResourceToSdIndex(resource2) == HSIOSupport::ConvertResourceToSdIndex(resource)) {
                                const utl_PinSRec *pinRec = Loop_SeqTX4.GetPinSRec();
                                if (++errCount > 6) {
                                    errorStr += "  ...\n";
                                    break;
                                }
                                EV_String pinStr;
                                pinStr.sprintf("  Pin: %s, Site: %d, Resource: %s\n", (const char *)pinRec->GetPinName(), pinRec->GetSite(), (const char *)pinRec->GetResourceName());
                                errorStr += pinStr;
                            } // if (ConvertResourceToSdIndex(resource2) == ConvertResourceToSdIndex(resource))
                        }
                        if (errCount > 6)
                            break;
                    } // if (sdMode != HSIO_SD_MODE_TRANS)
                } // while ((resource = Loop_SeqTX16.Next ()) != NO_MORE_RESOURCES)
                if (errCount != 0) {
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // if (errCount != 0)
            } // if (hsioSeqPtr->HasDramUsage())
        } // if (hsioSeqPtr->getSequenceType() == HSIO_SEQUENCE::HSIO_SEQUENCE_TYPE_SEND)
        else {
            HsioIterator Loop_SeqRX4 (iPins, HsioIterator::hsio_resource_grp_4_rx); // fmt04, four writes per HSIO Lapis
            EV_String errorStr;
            int errCount = 0;
            while (Loop_SeqRX4.Next () != NO_MORE_RESOURCES) {
                if (!HsioModeSelectPtr->getResourceUsage (Loop_SeqRX4.GetInstance ())) {
                    if (errCount == 0) {
                        errorStr.sprintf ("Failed to start sequence '%s'. Trying to use following Rx resources without the timing setup:\n", (const char *)(st.SequenceName));
                    }
                    const utl_PinSRec *pinRec = Loop_SeqRX4.GetPinSRec();
                    EV_String pinStr;
                    if (++errCount > 6) {
                        errorStr += "  ...\n";
                        break;
                    }
                    pinStr.sprintf("  Pin: %s, Site: %d, Resource: %s\n", (const char *)pinRec->GetPinName(), pinRec->GetSite(), (const char *)pinRec->GetResourceName());
                    errorStr += pinStr;
                }
            }
            if (errCount != 0) {
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            }

            if (hsioSeqPtr->HasDramUsage()) {
                int resource = NO_MORE_RESOURCES;
                HsioIterator Loop_SeqTX16 (iPins, HsioIterator::hsio_resource_grp_16_rx); // fmt16, one per SD
                while ((resource = Loop_SeqTX16.Next ()) != NO_MORE_RESOURCES) {
                    int sdIndex = HSIOSupport::ConvertResourceToSdIndex (resource);
                    HsioSdMode sdMode = HsioModeSelectPtr->getHsioSdMode(sdIndex);
                    if (sdMode != HSIO_SD_MODE_RCV) {
                        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_CAPTURE_SEQUENCE::start () - SD not properly configured.");
                        if (errCount == 0) {
                            errorStr.sprintf ("Failed to start sequence '%s'. Conflicting usage of the DRAM detected based on timing setup. HSIO instrument requires mutually exclusive usage of DRAM between Tx and Rx resources. Current setup uses both Tx and Rx resources, invalidating use of DRAM", hsioSeqPtr->getName ());
                        }
                        HsioIterator Loop_SeqRX4 (iPins, HsioIterator::hsio_resource_grp_4_rx); // fmt04, one per lane
                        int resource2 = NO_MORE_RESOURCES;
                        while ((resource2 = Loop_SeqRX4.Next ()) != NO_MORE_RESOURCES) {
                            if (HSIOSupport::ConvertResourceToSdIndex(resource2) == HSIOSupport::ConvertResourceToSdIndex(resource)) {
                                const utl_PinSRec *pinRec = Loop_SeqRX4.GetPinSRec();
                                if (++errCount > 6) {
                                    errorStr += "  ...\n";
                                    break;
                                }
                                EV_String pinStr;
                                pinStr.sprintf("  Pin: %s, Site: %d, Resource: %s\n", (const char *)pinRec->GetPinName(), pinRec->GetSite(), (const char *)pinRec->GetResourceName());
                                errorStr += pinStr;
                            } // if (ConvertResourceToSdIndex(resource2) == ConvertResourceToSdIndex(resource))
                        } // while ((resource2 = Loop_SeqRX4.Next ()) != NO_MORE_RESOURCES)
                        if (errCount > 6)
                            break;
                    } // if (sdMode != HSIO_SD_MODE_RCV)
                } // while ((resource = Loop_SeqTX16.Next ()) != NO_MORE_RESOURCES)
                if (errCount != 0) {
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // if (errCount != 0)
            }
        } // else part of if (hsioSeqPtr->getSequenceType() == HSIO_SEQUENCE::HSIO_SEQUENCE_TYPE_SEND)
    } // case UTL_SERDES_SEQUENCER_START_TASK:
    break;
    case UTL_SERDES_SEQUENCER_STOP_TASK: {
        // Validate the sequence is valid
        HSIO_SEQUENCE *hsioSeqPtr = hsioSMPtr -> findSequence (st.SequenceName);
        if (hsioSeqPtr == NULL) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid HSIO sequence '%s' detected.", (const char *)(st.SequenceName));
            UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        } // if (hsioSeqPtr == NULL)
    } // case UTL_SERDES_SEQUENCER_STOP_TASK:
    break;
    case UTL_SERDES_SEQUENCER_WAIT_TASK: {
        // Validate the sequence is valid
        HSIO_SEQUENCE *hsioSeqPtr = hsioSMPtr -> findSequence (st.SequenceName);
        if (hsioSeqPtr == NULL) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid HSIO sequence '%s' detected.", (const char *)(st.SequenceName));
            UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        } // if (hsioSeqPtr == NULL)
    } // case UTL_SERDES_SEQUENCER_WAIT_TASK:
    break;
    case UTL_SERDES_SEQUENCER_WFWAIT_TASK: {
        // Validate the sequence is valid
        HSIO_SEQUENCE *hsioSeqPtr = hsioSMPtr -> findSequence (st.SequenceName);
        if (hsioSeqPtr == NULL) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid HSIO sequence '%s' detected.", (const char *)(st.SequenceName));
            UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        } // if (hsioSeqPtr == NULL)
        // Validate the waveform is valid
        HSIO_WAVEFORM *hsioWavePtr = hsioWMPtr -> findWaveform (st.WaveformName);
        if (hsioWavePtr == NULL) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid HSIO waveform '%s' detected.", (const char *)(st.WaveformName));
            UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        } // if (hsioWavePtr == NULL)
    } // case UTL_SERDES_SEQUENCER_WFWAIT_TASK:
    break;

    case UTL_SERDES_SEQUENCER_STOPALL_TASK:
    case UTL_SERDES_SEQUENCE_DELETE_ALL_TASK:
    case UTL_SERDES_SEQUENCE_DELETE_TASK:
    case UTL_SERDES_SEQUENCE_END_TASK:
    case UTL_SERDES_SEQUENCE_ADD_WAVELET_TASK:
    default:
        break; // No validation needed, default to pass.
    } // switch (st.Task)
    return (true);
} // HSIO_PR_SEQUENCER_CONTROL::Validate ()

// ---------------------------------------------------------------------------

void HSIO_PR_SEQUENCER_CONTROL::Write (const UTL_GENERIC_STRUCT& value)
{
    const UTL_SERDES_SEQUENCER_CNTRL_STRUCT& st = (const UTL_SERDES_SEQUENCER_CNTRL_STRUCT&)value;
    switch (st.Task) {
    case UTL_SERDES_SEQUENCER_START_TASK:
        hsioSMPtr -> startSequence (st.SequenceName, st.Triggered);
        break;
    case UTL_SERDES_SEQUENCER_STOP_TASK:
        hsioSMPtr -> stopSequence (st.SequenceName, false);
        break;
    case UTL_SERDES_SEQUENCER_STOPALL_TASK:
        hsioSMPtr -> stopSequence (st.SequenceName, true);
        break;
    case UTL_SERDES_SEQUENCER_WAIT_TASK:
        if (RunTime.ConnectedToTester())
            hsioSMPtr -> waitSequence (st.SequenceName, st.Result);
        else
            st.Result = st.SimulatedResult;
        break;
    case UTL_SERDES_SEQUENCER_WFWAIT_TASK:
        if (RunTime.ConnectedToTester())
            hsioSMPtr -> waitSequence (st.SequenceName, st.WaveformName, st.Result);
        else
            st.Result = st.SimulatedResult;
       break;
    case UTL_SERDES_SEQUENCE_DELETE_ALL_TASK:
        // Delete all the hsio sequences
        hsioSMPtr -> removeAllSequences ();
        break;
    case UTL_SERDES_SEQUENCE_DELETE_TASK:
        hsioSMPtr -> removeSequence (st.SequenceName);
        break;
    case UTL_SERDES_SEQUENCE_END_TASK:
        // Validate the sequence, Create sequence entries and load to hardware
        hsioSMPtr -> endSequenceDefinition (st.SequenceName);
        break;
    default:
        break;
    } // switch (st.Task)
} // HSIO_PR_SEQUENCER_CONTROL::Write ()


// ---------------------------------------------------------------------------
// HSIO_PR_SEQUENCE_DEFINE()
class HSIO_PR_SEQUENCE_DEFINE : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PR_SEQUENCE_DEFINE (int /* maxResourcesPerModule */) :
        UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_SEQUENCE_DEFINE,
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
}; // class HSIO_PR_SEQUENCE_DEFINE

// ---------------------------------------------------------------------------

bool HSIO_PR_SEQUENCE_DEFINE::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_SEQUENCE_DEFINE_STRUCT& st = (const UTL_SERDES_SEQUENCE_DEFINE_STRUCT&) value;
    // Validate Disparity to be valid for HSIO setting
    if ((st.Disparity != SERDES_DISPARITY_NONE) && (st.Disparity != SERDES_DISPARITY_8B10B)) {
        EV_String errorStr;
        errorStr.sprintf ("Invalid DISPARITY setting detected. Supported DISPARITY values are SERDES_DISPARITY_NONE, SERDES_DISPARITY_8B10B.");
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if ((st.Disparity != SERDES_DISPARITY_NONE) && ...)
    // Validate SymbolLength to be valid for HSIO setting
    if (st.SymbolLength != 10) {
        EV_String errorStr;
        errorStr.sprintf ("Invalid SymbolLength setting detected. Valid SymbolLength settings is 10.");
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if (st.SymbolLength != 10)
    // Validate that there is no mix of TX and RX pins for sequence definition
    HsioIterator txIter (pins, HsioIterator::hsio_resource_grp_2_tx);
    HsioIterator rxIter (pins, HsioIterator::hsio_resource_grp_2_rx);
    if ((txIter.NumResources () > 0) && (rxIter.NumResources () > 0)) {
        EV_String errorStr;
        errorStr.sprintf ("Invalid pins usage for DefineSequence detected. All the pins have to be either TX or RX for given sequence. Combination of TX and RX pins is not allowed.");
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if ((txIter.NumResources () > 0) && ...)
    return (true);
} // HSIO_PR_SEQUENCE_DEFINE::Validate ()

// ---------------------------------------------------------------------------

bool HSIO_PR_SEQUENCE_DEFINE::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_SEQUENCE_DEFINE_STRUCT& st = (const UTL_SERDES_SEQUENCE_DEFINE_STRUCT&) value;
    // Validate Disparity to be valid for HSIO setting
    if ((st.Disparity != SERDES_DISPARITY_NONE) && (st.Disparity != SERDES_DISPARITY_8B10B)) {
        EV_String errorStr;
        errorStr.sprintf ("Invalid DISPARITY setting detected. Supported DISPARITY values are SERDES_DISPARITY_NONE, SERDES_DISPARITY_8B10B.");
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if ((st.Disparity != SERDES_DISPARITY_NONE) && ...)
    // Validate SymbolLength to be valid for HSIO setting
    if (st.SymbolLength != 10) {
        EV_String errorStr;
        errorStr.sprintf ("Invalid SymbolLength setting detected. Valid SymbolLength settings is 10.");
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    } // if (st.SymbolLength != 10)
    // Validate that there is no mix of TX and RX pins for sequence definition
    // Ensure the sequence exists.  If not give an error.
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, st.SequenceName);
    // Get the pins for the defined sequence
    const utl_IPinML pins = UTL_GetInternalPinML(sequence -> GetPins());
    HsioIterator txIter(pins, HsioIterator::hsio_resource_grp_2_tx, pinIndex);
    HsioIterator rxIter(pins, HsioIterator::hsio_resource_grp_2_rx, pinIndex);
    if ((txIter.NumResources() > 0) && (rxIter.NumResources() > 0)) {
        EV_String errorStr;
        errorStr.sprintf("Invalid pins usage for DefineSequence detected. All the pins have to be either TX or RX for given sequence. Combination of TX and RX pins is not allowed.");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.getString());
        return (false);
    } // if ((txIter.NumResources () > 0) && ...)
    return (true);
} // HSIO_PR_SEQUENCE_DEFINE::Validate ()

// ---------------------------------------------------------------------------

void HSIO_PR_SEQUENCE_DEFINE::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_SERDES_SEQUENCE_DEFINE_STRUCT& st = (const UTL_SERDES_SEQUENCE_DEFINE_STRUCT&) value;
    // Passed the validation stage, add the sequence to the HSIO sequence manager
    HsioIterator rxIter (pins, HsioIterator::hsio_resource_grp_2_rx);
    HSIO_SEQUENCE *hsio_sequence = NULL;
    if (rxIter.NumResources () > 0) {
        hsio_sequence = hsioSMPtr -> addCaptureSequence (st.SequenceName);
    } // if (rxIter.NumResources () > 0)
    else {
        hsio_sequence = hsioSMPtr -> addSendSequence (st.SequenceName);
    } // else part of if (rxIter.NumResources () > 0)
    if (hsio_sequence == NULL) {
        UTL_ReportError (UTL_ERR_INTERNAL, "Failed to create sequence cache in hsio physical driver.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    } // if (hsio_sequence == NULL)
} // HSIO_PR_SEQUENCE_DEFINE::Write ()


// ---------------------------------------------------------------------------

void HSIO_DRIVER::InitializeSequencer ()
{
    // propMgr = GetPropertyManager();

    // I.  Structure Proporties
    RegisterProperty (new HSIO_PR_SEQUENCER_CONTROL (maxResourcesPerModule));
    RegisterProperty (new HSIO_PR_SEQUENCE_DEFINE (maxResourcesPerModule));

    // II.  Individual Properties.
} // HSIO_DRIVER::InitializeSequencer ()

// ---------------------------------------------------------------------------
