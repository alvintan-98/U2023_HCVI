// *****************************************************************************
// helios_sequence.cpp
// This is the physical driver sequence syntax of the HELIOS.
// *****************************************************************************
#include "manageHwRuntime.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

using namespace LTXC;
using Helios::SV3DResourceConverter;
using Helios::SV3DSiteLaneConverter;

namespace {
    // -------------------------------------------------------------
    class HELIOS_PR_SEQUENCER_CONTROL : public UTL_PROPERTY_STRUCT {
    public:
        HELIOS_PR_SEQUENCER_CONTROL (HELIOS_DRIVER * heliosDrv) :
            UTL_PROPERTY_STRUCT (UTL_SERDES_PR_SEQUENCER_CONTROL,
                                 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                             UTL_PROPERTY_WITHOUT_CACHE |
                                                             UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                             UTL_PROPERTY_WITHOUT_LOCAL_SS)),
            heliosDriver(heliosDrv)
        {
        }
        bool Validate (const UTL_GENERIC_STRUCT&) const;
        void Write (const UTL_GENERIC_STRUCT&);
    private:
        HELIOS_DRIVER *heliosDriver;
    };

    // -------------------------------------------------------------
    class HELIOS_PR_RD_FAIL_COUNTER : public UTL_PROPERTY_UNSIGNED_PM1D {
    public:
        HELIOS_PR_RD_FAIL_COUNTER() :
            UTL_PROPERTY_UNSIGNED_PM1D (UTL_SERDES_PR_RD_FAIL_COUNTER,
                                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                                    UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                    UTL_PROPERTY_WITHOUT_CACHE |
                                                                    UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                    UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                        1, 0) { }
        void Read (const utl_IPinML&, UnsignedM1D&);
    };

    // -------------------------------------------------------------
    // Simple string cache object for each Rx/Tx lane.
    class HELIOS_PR_SEQUENCE_EXECUTED: public UTL_PROPERTY_STRING_PM1D {
    public:
        HELIOS_PR_SEQUENCE_EXECUTED(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_STRING_PM1D (UTL_SERDES_PR_SEQUENCE_EXECUTED,
                                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY |
                                                                    UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                    UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                    UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                      1, "", idxr) { }
    };

}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
static void Tokenize(const string& str, vector<string>& tokens, const string& delimiters = " ")
{
    // Skip delimiters at beginning.
    string::size_type lastPos = str.find_first_not_of(delimiters, 0);
    // Find first "non-delimiter".
    string::size_type pos     = str.find_first_of(delimiters, lastPos);
    // Clear the tokens before filling it
    tokens.clear();

    while ((string::npos != pos) || (string::npos != lastPos)) {
        // Found a token, add it to the vector.
        tokens.push_back(str.substr(lastPos, pos - lastPos));
        // Skip delimiters.  Note the "not_of"
        lastPos = str.find_first_not_of(delimiters, pos);
        // Find next "non-delimiter"
        pos = str.find_first_of(delimiters, lastPos);
    } // while ((string::npos != pos) || ...)
} // Tokenize ()

static bool checkWaveletInstruct(const char *iList, bool isTx, std::ostream &detail) 
{
    bool errs(false);

    SerdesWaveletControlSettingsStruct tempSettings;
    SetWaveletSettingsDefaults(tempSettings);

    std::string instructionString ((const char *)iList);
    vector<std::string> tokens;
    Tokenize (instructionString, tokens, " ,"); // Take space and comma as token separator

    int numTokens = tokens.size();
    if (numTokens == 0)
        return errs; // empty instruction set

    for (int ii = 0; ii < numTokens; ii++) {
        const char *tokens_ii_cstr = tokens[ii].c_str();
        const char *tokens_ii_plus_1_cstr = (ii < (numTokens - 1)) ? tokens[ii + 1].c_str() : NULL;
        ii++;

        if (index( tokens_ii_cstr, ':') != NULL) {
            ii--; // no operand to process
        }
        else if ( (strcasecmp (tokens_ii_cstr, "RPT") == 0) ) {
            errs = false;
        } 
        else if ( (strcasecmp (tokens_ii_cstr, "JITTER") == 0) || 
                  (strcasecmp (tokens_ii_cstr, "TRACK") == 0)  || 
                  (strcasecmp (tokens_ii_cstr, "EYEMASK") == 0) ) {
            if ( isTx && ( (strcasecmp (tokens_ii_cstr, "EYEMASK") == 0) || (strcasecmp (tokens_ii_cstr, "TRACK") == 0) )) {
                detail<<"Unsupported token '"<<tokens_ii_cstr<<"' detected on TX. <TRACK, EYEMASK> are only supported on RX. Error detected while parsing instruction '"<<iList<<"'.";
                errs = true;
            }
            else if ( !isTx && (strcasecmp (tokens_ii_cstr, "JITTER") == 0) ) {
                detail<<"Unsupported token '"<<tokens_ii_cstr<<"' detected on RX. <JITTER> is only supported on TX. Error detected while parsing instruction '"<<iList<<"'.";
                errs = true;
            }
            else if ( (strcasecmp (tokens_ii_plus_1_cstr, "ON") == 0) || (strcasecmp (tokens_ii_cstr, "TRACK") == 0) ) {
                errs = false; // Track supports On/Off, Jitter & EyeMask only support ON.
            }
            else {
                detail<<"Unsupported operand '"<<tokens_ii_plus_1_cstr<<"' detected. <JITTER, EYEMASK> only support <ON> operand. Error detected while parsing instruction '"<<iList<<"'.";
                errs = true;
            }
        } 
        else {
            ii--; // no operand to process
            detail<<"Unsupported token '"<<tokens_ii_cstr<<"' detected. Supported instructions are <RPT, JITTER, TRACK, EYEMASK>. Error detected while parsing instruction '"<<iList<<"'.";
            errs = true;
            break;
        }
    } // for (int ii = 0; ...)

    return errs;
}

bool HELIOS_PR_SEQUENCER_CONTROL::Validate (const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_SEQUENCER_CNTRL_STRUCT& st = (const UTL_SERDES_SEQUENCER_CNTRL_STRUCT&)value;

    // Check if any Pins valid for this property
    bool isTx(false);
    UTL_WAVEFORM_MANAGER *serdesWMPtr(UTL_WAVEFORM_MANAGER::GetSERDESInstance());
    UTL_SEQUENCE *useq(serdesWMPtr->FindSequence(st.SequenceName));
    if (useq != NULL) {
        utl_IPinML uipins(UTL_GetInternalPinML(useq->GetPins()));
        uipins.SetFilter(heliosDriver->getHWAttrAll());
        LTXC::Core::Resource res(uipins.GetFilteredTesterBusResource());
        if (res.any() == false)
            return true;  // nothing for this driver but not an error so return true

        isTx = res.hasIntersect(heliosDriver->getHWAttrTX().getTesterBusResource());
    }

    switch (st.Task) {
    case UTL_SERDES_SEQUENCER_WFWAIT_TASK: {
        EV_String errorStr;
        errorStr.sprintf ("The ability to wait for an individual waveform '%s' within a sequence '%s' is not supported by '%s' instrument.",
                          static_cast<const char*>(st.WaveformName),
                          static_cast<const char*>(st.SequenceName),
                          heliosDriver->GetDriverName());
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }
    case UTL_SERDES_SEQUENCE_SELECT_TASK:
    case UTL_SERDES_SEQUENCE_DIG_SELECT_TASK:
    case UTL_SERDES_SEQUENCER_DIG_START_TASK:
    case UTL_SERDES_SEQUENCER_START_TASK:
    case UTL_SERDES_SEQUENCER_WAIT_TASK: 
    case UTL_SERDES_SEQUENCER_STOP_TASK:
    case UTL_SERDES_SEQUENCER_DIG_STOP_TASK: {
        // Validate the sequence is valid
        Helios::UserSequence *userSeq(Helios::DataManager::Reference().findSequence(st.SequenceName));
        Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
        if (!userSeq) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid %s sequence '%s' requested.",
                              heliosDriver->GetDriverName(),
                              static_cast<const char*>(st.SequenceName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
        if (!userSeq->isComplete()) { // Sequence must be complete.
            EV_String errorStr;
            errorStr.sprintf ("Definition of %s sequence '%s' is not complete. Use SERDES.EndSequence () to complete sequence definition.",
                              heliosDriver->GetDriverName(),
                              static_cast<const char*>(st.SequenceName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
        if ((st.Task != UTL_SERDES_SEQUENCE_SELECT_TASK && st.Task != UTL_SERDES_SEQUENCE_DIG_SELECT_TASK ) && (!rMngr.isSequenceLoaded(userSeq))) { // Sequence must be loaded to start or waitOn.
            EV_String errorStr;
            errorStr.sprintf ("Sequence '%s' is not loaded. Use SERDES.Prepare() to load the sequence.",
                              static_cast<const char*>(st.SequenceName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
        if (st.Task != UTL_SERDES_SEQUENCER_START_TASK && st.Task != UTL_SERDES_SEQUENCER_DIG_START_TASK) 
            break; // Passing condition

        //--------------------------------------------------------
        // UTL_SERDES_SEQUENCER_START_TASK main validation.

        utl_IPinML pins = userSeq->getPins();
        pins.SetFilter(heliosDriver->getHWAttrAll());

        // Validate if test resources are connected.
        Core::Resource checkRsrc(pins.GetFilteredTesterBusResource());
        Core::Resource connectedRsrc;
        rMngr.getConnected(connectedRsrc);
        checkRsrc -= connectedRsrc;

        if (!checkRsrc.empty()) {
            std::stringstream errDetail;
            errDetail<<" The following resources are not connected:\n";
            pins.FilterToTesterBusRsrc(checkRsrc);
            utl_IPinMLIter pitr(pins.Begin());
            for(int errCount(0); !pitr.atEnd() && ++errCount < 6; ++pitr)
                errDetail<<"  Pin: "<<static_cast<const char*>(pitr->GetPinName())
                         <<", Site: "<<pitr->GetSite()
                         <<", Resource: "<<static_cast<const char*>(pitr->GetResourceName())
                         <<"\n";
            if (!pitr.atEnd()) errDetail<<"  ...\n";
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errDetail.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        // Validate if test resources have defined timing and/or Trigger setup.
        const SV3DResourceConverter actLanes(pins.GetFilteredTesterBusResource());
        Core::Resource checkLanes(actLanes);
        checkLanes -= rMngr.getPatternSetupLanes();
        std::stringstream errDetail;
        if (!checkLanes.empty())
            errDetail << "Unable to prepare Sequence \"" << userSeq->getName() << "\". One or more pins used by the sequence are not specified in the instrument row field of the PatternSetup \"" << RunTime.GetActivePatternSetup().GetName() << "\".\n";
        else if (st.Triggered && (userSeq->isDigitalData() == false)) {
            Core::Resource trigLanes;
            rMngr.getTriggerConnectedLanes(trigLanes);
            checkLanes = actLanes;
            checkLanes -= trigLanes;
            if (!checkLanes.empty())
                errDetail << "Unable to start Sequence \"" << userSeq->getName() << "\". One or more pins used by the sequence do not have an active Trigger setup.\n";
        }
        if (!checkLanes.empty()) {
            SV3DSiteLaneConverter checkRsrcs(checkLanes);
            pins.FilterToTesterBusRsrc(checkRsrcs);
            utl_IPinMLIter pitr(pins.Begin());
            for(int errCount(0); !pitr.atEnd() && ++errCount < 6; ++pitr)
                errDetail<<"  Pin: "<<static_cast<const char*>(pitr->GetPinName())
                         <<", Site: "<<pitr->GetSite()
                         <<", Resource: "<<static_cast<const char*>(pitr->GetResourceName())
                         <<"\n";
            if (!pitr.atEnd()) errDetail<<"  ...\n";
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errDetail.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
        break; // Passing condition
    }
    case UTL_SERDES_SEQUENCE_ADD_WAVELET_TASK: {
        // First validate the waveform is valid
        if (!Helios::DataManager::Reference().findWaveform (st.WaveformName)) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid %s waveform '%s' requested.",
                              heliosDriver->GetDriverName(),
                              static_cast<const char*>(st.WaveformName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
        std::stringstream errDetail;
        errDetail << "Error detected while adding wavelet with waveform '"<<  (const char *) (st.WaveformName) << "'.";
        bool errs = checkWaveletInstruct(st.Instructions, isTx, errDetail);
        if (errs) {
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errDetail.str().c_str());
            return false;
        }
        break; // Passing condition
    }
    case UTL_SERDES_SEQUENCE_END_TASK:
        // Verify all elements in the sequence have the same tracking setup.
        break;
        // No validation needed for following.  If nothing exists it does nothing
    case UTL_SERDES_SEQUENCER_STOPALL_TASK:
    case UTL_SERDES_SEQUENCE_DELETE_ALL_TASK:
    case UTL_SERDES_SEQUENCE_DELETE_TASK:
    default:
        break; // Passing condition
    }
    return true; // Passed validation.
}

//---------------------------------------------------------------------------
void HELIOS_PR_SEQUENCER_CONTROL::Write (const UTL_GENERIC_STRUCT& value)
{
    const UTL_SERDES_SEQUENCER_CNTRL_STRUCT& st = (const UTL_SERDES_SEQUENCER_CNTRL_STRUCT&)value;

    // Check if any Pins valid for this property
    UTL_WAVEFORM_MANAGER *serdesWMPtr(UTL_WAVEFORM_MANAGER::GetSERDESInstance());
    UTL_SEQUENCE *useq(serdesWMPtr->FindSequence(st.SequenceName));
    if (useq != NULL) {
        utl_IPinML uipins(UTL_GetInternalPinML(useq->GetPins()));
        uipins.SetFilter(heliosDriver->getHWAttrAll());
        LTXC::Core::Resource res(uipins.GetFilteredTesterBusResource());
        if (res.any() == false)
            return;  // nothing for this driver but not an error so return
    }

    Helios::DataManager    &dMngr(Helios::DataManager::Reference());
    Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());

    switch (st.Task) {
    case UTL_SERDES_SEQUENCE_DIG_ADD_SEQ_TASK: {
        
        dMngr.addSequence(st.SequenceName, st.Pins, true);
        break;
    }

    case UTL_SERDES_SEQUENCE_ADD_WAVELET_TASK: {
        // intentionally kept blank
        break; 
    }
    case UTL_SERDES_SEQUENCE_DELETE_ALL_TASK: {
        dMngr.deleteAllSequences();
        break; 
    }
    case UTL_SERDES_SEQUENCE_DELETE_TASK: {
        dMngr.deleteSequence(st.SequenceName);
        break; 
    }
    case UTL_SERDES_SEQUENCER_STOPALL_TASK: {
        rMngr.stopSequence(0); // Null sequence is id to stop all (return all pins to HomeKeepAlive).
        break; 
    }

    case UTL_SERDES_SET_DIGITAL_USE_MODEL_TASK: {
        const Core::Resource res(st.Pins.GetFilteredTesterBusResource());
        rMngr.setUsageModel(SV3DResourceConverter(res), LTXC::Helios::PatternUsage); // Set the usage to Pattern usage
        break; 
    }

    case UTL_SERDES_SEQUENCE_SELECT_TASK: 
    case UTL_SERDES_SEQUENCE_DIG_SELECT_TASK: 
        {
        Helios::UserSequence *userSeq(dMngr.findSequence(st.SequenceName));
        if (userSeq != NULL) {
            utl_IPinML pins = userSeq->getPins();
            pins.SetFilter(heliosDriver->getHWAttrAll());
            LTXC::Core::Resource res(pins.GetFilteredTesterBusResource());
            if (res.any() == false)
                return;  // nothing for this driver but not an error so return
            rMngr.selectSequence(userSeq);
        }
        break; 
    }
    case UTL_SERDES_SEQUENCE_PREPARE_TASK: {
        rMngr.prepareSequence(true);  // true -> clear selectedSeqs on destruction,  false -> loadSequenceOnly = false
        break; 
    }
    case UTL_SERDES_SEQUENCER_START_TASK: 
    case UTL_SERDES_SEQUENCER_DIG_START_TASK: 
        {
        Helios::UserSequence *userSeq(dMngr.findSequence(st.SequenceName));
        if (userSeq != NULL) {
            utl_IPinML pins = userSeq->getPins();
            pins.SetFilter(heliosDriver->getHWAttrAll());
            LTXC::Core::Resource res(pins.GetFilteredTesterBusResource());
            if (res.any() == false)
                return;  // nothing for this driver but not an error so return
            rMngr.startSequence(userSeq, st.Triggered);
        }
        break; 
    }
    case UTL_SERDES_SEQUENCER_STOP_TASK: 
    case UTL_SERDES_SEQUENCER_DIG_STOP_TASK: 
        {
        Helios::UserSequence *userSeq(dMngr.findSequence(st.SequenceName));
        if (userSeq != NULL) {
            utl_IPinML pins = userSeq->getPins();
            pins.SetFilter(heliosDriver->getHWAttrAll());
            LTXC::Core::Resource res(pins.GetFilteredTesterBusResource());
            if (res.any() == false)
                return;  // nothing for this driver but not an error so return
            rMngr.stopSequence(userSeq);
        }
        break;
    }
    case UTL_SERDES_SEQUENCER_WAIT_TASK: {
        Helios::UserSequence *userSeq(dMngr.findSequence(st.SequenceName));
        if (userSeq != NULL) {
            if (!RunTime.ConnectedToTester()) { st.Result = st.SimulatedResult; }
            else { rMngr.waitForDone(st.Result, userSeq);}
        }
        break;
    }
    case UTL_SERDES_SEQUENCER_WFWAIT_TASK: {
        // intentionally kept blank, not supported by HSI
        break;
    }
    case UTL_SERDES_SEQUENCE_END_TASK: {
        Helios::UserSequence *userSeq(dMngr.findSequence(st.SequenceName));
        if (userSeq != NULL) {
            userSeq->endDefinition();
        }
        break;
    }

    case UTL_SERDES_SEQUENCE_DIG_LOAD_PATTERNS_TASK: {
        bool status = rMngr.prepareSequence(false); // false ->do not clearSelectedSeqs on destruction, getPatternSlotsUsed will do this
        st.Result = TM_PASS;
        if (status == false)
            st.Result = TM_FAIL;
        break; 
    }

    case  UTL_SERDES_SEQUENCE_DIG_LOAD_TASK: {
        rMngr.prepareSequence(true); // true -> clearSelectedSeqs on destruction
        break; 
    }


    case UTL_SERDES_SEQUENCE_DIG_GET_PAT_SLOTS_TASK: {
        rMngr.getPatternSlotsUsed(st.WaveformName, st.patSlotsUsed, st.lastEntry);
        break;
    }

    case UTL_SERDES_GET_USAGE_DATA_TASK: {
        if (st.slotsUsed != NULL && st.numBits && st.numWaveforms != NULL && st.symbolSize != NULL) {
            int totalSlots = 0;
            int segId = 0;
            *st.numBits = rMngr.getMemoryUsage(*st.slotsUsed, *st.symbolSize, *st.numWaveforms);
        }
        break;
    }
        
    case UTL_SERDES_SEQUENCE_DIG_ADD_PATTERN_TASK: {
        Helios::UserSequence *userSeq(dMngr.findSequence(st.SequenceName));
        if (userSeq != NULL) {
            utl_IPinML pins = st.Pins;
            pins.SetFilter(heliosDriver->getHWAttrAll());
            LTXC::Core::Resource res(pins.GetFilteredTesterBusResource());
            if (res.any() == false)
                return;  // nothing for this driver but not an error so return

            userSeq->addPatternData(st.WaveformName, pins, st.digPinData, st.loopCount, st.subPatIndex, st.firstSeqEntry, st.lastEntry, st.kapPattern);
        }
        break;
    }

    case UTL_SERDES_SEQUENCE_DIG_DELETE_PAT_TASK: {
        dMngr.deleteWaveform(st.WaveformName, true);
        rMngr.clearPatSlots(st.patSlotsUsed, st.overwriteData);
        break;
    }

    case UTL_SERDES_CHANGE_DIG_KAP_PAT_TASK: {
        Helios::UserSequence *userSeq(dMngr.findSequence(st.SequenceName));
        if (userSeq != NULL) {
            utl_IPinML pins = userSeq->getPins();
            pins.SetFilter(heliosDriver->getHWAttrAll());
            LTXC::Core::Resource res(pins.GetFilteredTesterBusResource());
            if (res.any() == false)
                return;  // nothing for this driver but not an error so return
            userSeq->addPatternData(st.WaveformName, pins, st.digPinData, st.loopCount, st.subPatIndex, st.firstSeqEntry, st.lastEntry, st.kapPattern);
        }
        break;
    }

    case UTL_SERDES_DIG_VERIFY_PAT_DATA_TASK: {
        utl_IPinML pins = st.Pins;
        pins.SetFilter(heliosDriver->getHWAttrAll());
        LTXC::Core::Resource res(pins.GetFilteredTesterBusResource());
        if (res.any() == false) {
            st.Result = TM_PASS;
            return;  // nothing for this driver but not an error so return
        }

        bool verifyStatus = rMngr.verifyPatternData(st.WaveformName, st.Pins, st.patSlotsUsed, st.digPinData, st.pgidLookup, st.kapPattern);
        st.Result = TM_PASS;
        if (verifyStatus == false)
            st.Result = TM_FAIL;
        break;
    }


    case UTL_SERDES_GET_NUM_WAVEFORMS_TASK: {
        Helios::UserSequence *userSeq(dMngr.findSequence(st.SequenceName));
        if (userSeq != NULL && st.numWaveforms != NULL) {
            *st.numWaveforms = userSeq->getWaveTable().size();
        }
        break;
    }

    case UTL_SERDES_GET_WAVEFORM_INFO_TASK: {
        Helios::UserSequence *userSeq(dMngr.findSequence(st.SequenceName));
        if (userSeq != NULL) {
            const LTXC::Helios::WaveTable waveforms = userSeq->getWaveTable();
            Helios::UserWaveform* waveform = waveforms[st.subPatIndex];

            const std::string wName = waveform->getName();
            *st.rName = StringS(wName.c_str());

            // get the maxPatSlots
            int maxPatSlots = 0;
            int slotsUsed = 0;
            int worstBoardSegId = 0;
            long long memoryUsed = rMngr.getMemoryUsage(slotsUsed, maxPatSlots, worstBoardSegId);
            unsigned int maxPatSlotsU = maxPatSlots;
            
            std::map<int, std::vector<int>> slotUsage;
            waveform->getDataImage()->getSlotUsage(slotUsage);
            unsigned int symbolSize = waveform->getDataImage()->getSymbolSize();
            unsigned int numSymbols = waveform->getDataImage()->getNumSymbols();
            unsigned int repeats = waveform->getDataImage()->getRequestRepeats();
            uint64_t  numBits(numSymbols*symbolSize*repeats);
            *st.symbolSize = symbolSize;
            *st.numBits = numBits;
            *st.numWaveforms = maxPatSlots;
            
            
            int maxNumPats = 0;
            for (std::map<int, std::vector<int>>::iterator slotUsageIter = slotUsage.begin(); slotUsageIter != slotUsage.end(); ++slotUsageIter) {
                int segId = slotUsageIter->first;
                if (segId == worstBoardSegId) {
                    std::set<int> uniqueSlots;
                    std::vector<int> slotsUsed = slotUsageIter->second;
                    for (std::vector<int>::iterator sIter = slotsUsed.begin(); sIter != slotsUsed.end(); sIter++) {
                        uniqueSlots.insert(*sIter);
                    }
                    
                    if (uniqueSlots.size() > maxNumPats)
                        maxNumPats = uniqueSlots.size();
                }
            }
            *st.slotsUsed = maxNumPats;
        }
        break;
    }

    case UTL_SERDES_GET_PAT_SLOT_SIZES_TASK: {
        *st.patSlotSizes = rMngr.getPatSlotSizes(st.subPatIndex);
        break;
    }
        
    default:
        break;
    }
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void HELIOS_PR_RD_FAIL_COUNTER::Read (const utl_IPinML &pins, UnsignedM1D &arr)
{
    Helios::RuntimeManager::Reference().readCounter(pins, Helios::RuntimeManager::ErrCount, arr);
}

//---------------------------------------------------------------------------
void HELIOS_DRIVER::InitializeRuntimeControl()
{
    RegisterProperty (new HELIOS_PR_SEQUENCER_CONTROL(this));
    RegisterProperty (new HELIOS_PR_RD_FAIL_COUNTER());
    RegisterProperty (new HELIOS_PR_SEQUENCE_EXECUTED(GetTxRxIndexer()));
}

//---------------------------------------------------------------------------
