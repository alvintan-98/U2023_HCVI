#include "hsio.h"
#include "include/primitives.h"
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "hsio_misc.h"
#include "hsio_utilities.h"
#include "hsio_eye.h"
#include <HsioIterator.h>
#include <bitset>
#include "hsio_waveform_manager.h"
#include "include/RegHandler.hxx"

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// Static pointers to manager/property instances
//-------------------------------------------------------------------------------------------------
extern UTL_WAVEFORM_MANAGER *serdesWMPtr;  // Defined / initialized in hsio_driver.cpp
extern HSIO_WAVEFORM_MANAGER *hsioWMPtr;   // Defined / initialized in hsio_driver.cpp
extern HSIO_SEQUENCE_MANAGER *hsioSMPtr;   // Defined / initialized in hsio_driver.cpp
extern HSIO_PR_TIMEOUT *TimeoutPropertyPtr;  // Defined in hsio_driver.cpp / initialized in hsio_misc.cpp
extern HSIO_PR_SEQUENCE_EXECUTED *SequenceExecutedPropertyPtr; // Defined in hsio_driver.cpp / initialized in hsio_misc.cpp
extern HSIO_PR_EYE_MEASURE_TIME  *hsioEyeMeasureTimePtr;   // Defined / initialized in hsio_driver.cpp
enum DATASET_INSTR_MODE
{
        INSTR_MODE_UNDEFINED,
        INSTR_MODE_ADDR,                // using address labels i.e. 64:
        INSTR_MODE_SINGLE               // no label used, in instr entry correspond to an instr symbol
};
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSIO_SEQUENCE::HSIO_SEQUENCE (HSIO_SequenceType seqType, const StringS &sequenceName) :
    _seqType (seqType),
    _sequenceName ((const char *)sequenceName),
    _subRate (1),             // defaults to prime rate
    _seqMemPatId (-1), _seqMemAddr (-1),
    _patMemPatId (-1), _patMemAddr (-1),
    _patMemSize (0),          // defaults to size of 0
    _seqDefCompleted (false)  // default to incomplete sequence
{
    // Register myself as being defined
    hsioSMPtr -> setSeqBeingDefined (this);
} // HSIO_SEQUENCE::HSIO_SEQUENCE

// ---------------------------------------------------------------------------

HSIO_SEQUENCE::~HSIO_SEQUENCE ()
{
    // Reset the hsio sequence manager's current sequence being defined (if it belongs to self)
    if (hsioSMPtr -> getSeqBeingDefined () == this) {
        hsioSMPtr -> setSeqBeingDefined (NULL);
    } // if (hsioSMPtr -> getSeqBeingDefined () == this)
    // Delete the pattern as well as sequence
    if (_seqMemPatId > 0) {
        HsioMemoryType hsioSequenceMemType = (_seqType == HSIO_SEQUENCE_TYPE_SEND) ? HSIO_TX_SEQUENCE_MEMORY_MANAGER : HSIO_RX_SEQUENCE_MEMORY_MANAGER;
        HSIOSupport::DeletePattern (hsioSequenceMemType, _seqMemPatId);
        _seqMemPatId = -1;
        _seqMemAddr = -1;
    } // if (_seqMemPatId > 0)
    if (_patMemPatId > 0) {
        HsioMemoryType hsioPatternMemType = (_seqType == HSIO_SEQUENCE_TYPE_SEND) ? HSIO_TX_SDRAM_PIN_MEMORY_MANAGER : HSIO_RX_SDRAM_PIN_MEMORY_MANAGER;
        HSIOSupport::DeletePattern (hsioPatternMemType, _patMemPatId);
        _patMemPatId = -1;
        _patMemAddr = -1;
    } // if (_patMemPatId > 0)
    _patMemSize = 0;
    _seqDefCompleted = false;
} // HSIO_SEQUENCE::~HSIO_SEQUENCE ()

// ---------------------------------------------------------------------------

HSIO_SEQUENCE::HSIO_SequenceType HSIO_SEQUENCE::getSequenceType () const
{
    return (_seqType);
} // HSIO_SEQUENCE::getSequenceType ()

// ---------------------------------------------------------------------------

const char *HSIO_SEQUENCE::getName () const
{
    return (_sequenceName.c_str ());
} // HSIO_SEQUENCE::getName ()

// ---------------------------------------------------------------------------

const UTL::PinML HSIO_SEQUENCE::getPins () const
{
    // Ensure generic serdes sequence exists, if not give error
    UTL_SERDES_SEQUENCE *serdesSequencePtr = getSerdesSequence ();
    return (serdesSequencePtr -> GetPins ());
} // HSIO_SEQUENCE::getPins ()

// ---------------------------------------------------------------------------

SERDES_DISPARITY HSIO_SEQUENCE::getDisparity () const
{
    // Ensure generic serdes sequence exists, if not give error
    UTL_SERDES_SEQUENCE *serdesSequencePtr = getSerdesSequence ();
    return (serdesSequencePtr -> GetDisparity ());
} // HSIO_SEQUENCE::getDisparity ()

// ---------------------------------------------------------------------------

void HSIO_SEQUENCE::setSubRate (int subRate)
{
    _subRate = subRate;
} // HSIO_SEQUENCE::setSubRate ()

// ---------------------------------------------------------------------------

int HSIO_SEQUENCE::getSubRate () const
{
    return (_subRate);
} // HSIO_SEQUENCE::getSubRate ()

// ---------------------------------------------------------------------------

UTL_SERDES_SEQUENCE *HSIO_SEQUENCE::getSerdesSequence (bool ReportError) const
{
    // Ensure sequence with given name exists, if not give error based on ReportError flag
    UTL_SERDES_SEQUENCE *serdesSequencePtr = FindSerdesSequence (serdesWMPtr, getName (), ReportError);
    return (serdesSequencePtr);
} // HSIO_SEQUENCE::getSerdesSequence ()

// ---------------------------------------------------------------------------

void HSIO_SEQUENCE::setSeqMemPatId (int patId)
{
    _seqMemPatId = patId;
} // HSIO_SEQUENCE::setSeqMemPatId ()

// ---------------------------------------------------------------------------

void HSIO_SEQUENCE::setSeqMemAddr (int addr)
{
    _seqMemAddr = addr;
} // HSIO_SEQUENCE::setSeqMemAddr ()

// ---------------------------------------------------------------------------

int HSIO_SEQUENCE::getSeqMemAddr () const
{
    return (_seqMemAddr);
} // HSIO_SEQUENCE::getSeqMemAddr ()

// ---------------------------------------------------------------------------

void HSIO_SEQUENCE::setPatMemPatId (int patId)
{
    _patMemPatId = patId;
} // HSIO_SEQUENCE::setPatMemPatId ()

// ---------------------------------------------------------------------------

int HSIO_SEQUENCE::HasDramUsage () const
{
    return (getPatMemSize() > 0) ? true : false;
} // HSIO_SEQUENCE::HasDramUsage ()

// ---------------------------------------------------------------------------

void HSIO_SEQUENCE::setPatMemAddr (int addr)
{
    _patMemAddr = addr;
} // HSIO_SEQUENCE::setPatMemAddr ()

// ---------------------------------------------------------------------------

int HSIO_SEQUENCE::getPatMemAddr () const
{
    return (_patMemAddr);
} // HSIO_SEQUENCE::getPatMemAddr ()

// ---------------------------------------------------------------------------

void HSIO_SEQUENCE::setPatMemSize (int size)
{
    _patMemSize = size;
} // HSIO_SEQUENCE::setPatMemSize ()

// ---------------------------------------------------------------------------

int HSIO_SEQUENCE::getPatMemSize () const
{
    return (_patMemSize);
} // HSIO_SEQUENCE::getPatMemSize ()

// ---------------------------------------------------------------------------

void HSIO_SEQUENCE::setSeqDefCompleted (bool comp)
{
    _seqDefCompleted = comp;
} // HSIO_SEQUENCE::setSeqDefCompleted ()

// ---------------------------------------------------------------------------

bool HSIO_SEQUENCE::getSeqDefCompleted () const
{
    return (_seqDefCompleted);
} // HSIO_SEQUENCE::getSeqDefCompleted ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSIO_SEND_PIN_ENTRY::HSIO_SEND_PIN_ENTRY (bool outOfBand, bool jitter, bool useSubRate, unsigned int symbolCount, int repeatCount) :
    _outOfBand (outOfBand),
    _jitter (jitter),
    _useSubRate (useSubRate),
    _symbolCount (symbolCount),
    _repeatCount (repeatCount),
    _patMemOffset (0),
    _waveformPtr (NULL),
    _segmentDataSourceIndex (0),
    _dataSource (HSIO_DATA_SOURCE_UNDEFINED)
{
    // Intentionally kept blank
} // HSIO_SEND_PIN_ENTRY::HSIO_SEND_PIN_ENTRY ()

// ---------------------------------------------------------------------------

bool HSIO_SEND_PIN_ENTRY::compare (const HSIO_SEND_PIN_ENTRY &other, const char *sequenceName)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_PIN_ENTRY::compare(other, sequenceName = %s)", sequenceName);
    bool status = true;
    // Check 2:  The entry settings needs to match excluding _pinMatchWordIndex, _seqMatchWordIndex
    if (_outOfBand != other._outOfBand) {
        status = false;
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_SEND_PIN_ENTRY::compare() - Out of Band -> %d vs. %d", _outOfBand, other._outOfBand);
        EV_String errorStr;
        // Additional information to display: waveletIndex, pin.name, other.pin.name
        errorStr.sprintf ("Error detected in sequence '%s'. Different out-of-band (OOB) selection detected between sequence pins. The OOB selection must be same across all pins of the sequence.", sequenceName);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    if (_jitter != other._jitter) {
        status = false;
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_SEND_PIN_ENTRY::compare() - Jitter -> %d vs. %d", _jitter, other._jitter);
        EV_String errorStr;
        // Additional information to display: waveletIndex, pin.name, other.pin.name
        errorStr.sprintf ("Error detected in sequence '%s'. Different jitter selection detected between sequence pins. The jitter selection must be same across all pins of the sequence.", sequenceName);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    if (_useSubRate != other._useSubRate) {
        status = false;
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_SEND_PIN_ENTRY::compare() - Use Sub Rate -> %d vs. %d", _useSubRate, other._useSubRate);
        EV_String errorStr;
        // Additional information to display: waveletIndex, pin.name, other.pin.name
        errorStr.sprintf ("Error detected in sequence '%s'. Different sub-rate selection detected between sequence pins. The sub-rate selection must be same across all pins of the sequence.", sequenceName);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    if (_symbolCount != other._symbolCount) {
        status = false;
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_SEND_PIN_ENTRY::compare() - Symbol Count -> %d vs. %d", _symbolCount, other._symbolCount);
        EV_String errorStr;
        // Additional information to display: waveletIndex, pin.name, other.pin.name
        errorStr.sprintf ("Error detected in sequence '%s'. Different symbol counts detected between sequence pins. The symbol counts must be same across all pins of the sequence.", sequenceName);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    if (_repeatCount != other._repeatCount) {
        status = false;
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_SEND_PIN_ENTRY::compare() - Repeat Count -> %d vs. %d", _repeatCount, other._repeatCount);
        EV_String errorStr;
        // Additional information to display: waveletIndex, pin.name, other.pin.name
        errorStr.sprintf ("Error detected in sequence '%s'. Different repeat counts detected between sequence pins. The repeat counts must be same across all pins of the sequence.", sequenceName);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_PIN_ENTRY::compare (...) = %d", status);
    return (status);
} // HSIO_SEND_PIN_ENTRY::compare()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSIO_SEND_PIN_SEQUENCE::HSIO_SEND_PIN_SEQUENCE (int pinSequenceId, HSIO_SEND_SEQUENCE *parent) :
    _pinSequenceId (pinSequenceId),
    _parent (parent),
    _sendPinEntries (),
    _prbsType (HSIO_PRBS_TYPE_NONE),
    _patMemSize (0),
    _prbsSeed (-1),
    _toggleFirstBit (-1)

{
    // Intentionally left blank
} // HSIO_SEND_PIN_SEQUENCE::HSIO_SEND_PIN_SEQUENCE ()

// ---------------------------------------------------------------------------

HSIO_SEND_PIN_SEQUENCE::~HSIO_SEND_PIN_SEQUENCE ()
{
    for (std::vector<HSIO_SEND_PIN_ENTRY *>::iterator iter(_sendPinEntries.begin()); iter != _sendPinEntries.end(); ++iter) {
        HSIO_SEND_PIN_ENTRY *pinEntry = *iter;
        if (pinEntry != NULL) {
            delete pinEntry;
            pinEntry = NULL;
        } // if (pinEntry != NULL)
    } // for (std::vector<HSIO_SEND_PIN_Entry *>::iterator ...
    _sendPinEntries.clear ();
    _patMemSize = 0;
} // HSIO_SEND_PIN_SEQUENCE::~HSIO_SEND_PIN_SEQUENCE ()

// ---------------------------------------------------------------------------

void HSIO_SEND_PIN_SEQUENCE::setPrbsType (HSIO_PRBS_TYPE prbsType)
{
    _prbsType = prbsType;
} // HSIO_SEND_PIN_SEQUENCE::setPrbsType ()

// ---------------------------------------------------------------------------

void HSIO_SEND_PIN_SEQUENCE::setPrbsSeed (int prbsSeed)
{
    _prbsSeed = prbsSeed;
} // HSIO_SEND_PIN_SEQUENCE::setPrbsSeed ()

// ---------------------------------------------------------------------------

void HSIO_SEND_PIN_SEQUENCE::setToggleFirstBit (int firstBit)
{
    _toggleFirstBit = firstBit;
} // HSIO_SEND_PIN_SEQUENCE::setToggleFirstBit ()

// ---------------------------------------------------------------------------

bool HSIO_SEND_PIN_SEQUENCE::addPinEntry (const SerdesWaveletControlSettingsStruct &serdesWaveletSetting,
                                          UTL_WAVEFORM *genericWaveformPtr,
                                          int numSymbols,
                                          int wavelet_index,
                                          const utl_PinSRec *pinRecPtr)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_PIN_SEQUENCE::addPinEntry (..., wavelet_index = %d, numSymbols = %d ...)", wavelet_index, numSymbols);
    bool status = true;
    // Create pin entry for the given wavelet
    HSIO_SEND_PIN_ENTRY *sendPinEntry = NULL;

    if (genericWaveformPtr -> GetType() == UTL_WAVEFORM_TYPE_SERDES_DATASET) {
        int repeatCount = serdesWaveletSetting.Repeat;
        if (repeatCount <= 0)
            repeatCount = 1;
        for (int i=0; i < repeatCount; i++) {
            // returns 0 if failed,
            int result = processSymbolInstr (serdesWaveletSetting, genericWaveformPtr, numSymbols, pinRecPtr);
            if (result == 0)    // errors
                return true;
            else if (result == 1) // no dataset instr, only generated one wavelet
                return true;
        }
    }
    else { // waveform
        sendPinEntry = new HSIO_SEND_PIN_ENTRY (serdesWaveletSetting.OutOfBand, serdesWaveletSetting.Jitter,
                                                    (serdesWaveletSetting.Subrate != 1), numSymbols, serdesWaveletSetting.Repeat);
        if (sendPinEntry == NULL) {
            EV_String errorStr;
            // Additional information to display: waveletIndex, pin.name
            errorStr.sprintf ("Internal error: Failed to create send pin sequence entry for sequence '%s'. Possible cause is running out of virtual memory.", _parent -> getName ());
            UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        } // if (sendPinEntry == NULL)

        _sendPinEntries.push_back (sendPinEntry);
        sendPinEntry->_srcMemOffset = 0;
        sendPinEntry->_symbolCount = numSymbols;
        setPinEntry( serdesWaveletSetting, genericWaveformPtr, sendPinEntry, pinRecPtr);
    }

    return status;
}// HSIO_SEND_PIN_SEQUENCE::addPinEntry()

int HSIO_SEND_PIN_SEQUENCE::processSymbolInstr(const SerdesWaveletControlSettingsStruct &serdesWaveletSetting,
                                        UTL_WAVEFORM *genericWaveformPtr,
                                        int numSymbols,
                                        const utl_PinSRec *pinRecPtr )
{
    // Create pin entry for the given wavelet
    HSIO_SEND_PIN_ENTRY *sendPinEntry = NULL;

    SerdesWaveletControlSettingsStruct currSettings = serdesWaveletSetting;
    SerdesWaveletControlSettingsStruct nextSettings;
    UTL_SERDES_DATASET *serdesDatasetPtr = dynamic_cast <UTL_SERDES_DATASET *> (genericWaveformPtr);
    StringS1D symbolInstruct = serdesDatasetPtr->GetSymbolInstruction();
    int waveletSrcMemOffset = 0;

    int instrCount = symbolInstruct.GetSize();
    currSettings.LoopNumber = 0;        // LOOP token not encountered, LOOP ##
    currSettings.SymbolAddress = -1;     // Symbol address token not encountered 'xxx:'
    currSettings.EndLoop = 0;            // ENDLOOP token not encoutered
    currSettings.Repeat = 1;
    int currentSymbolBufferIndex = 0;
    int numWaveletSymbols = 0;
    int waveletCount = 0;
    int loopCount = 0;
    StringS instrString("");
    DATASET_INSTR_MODE instrMode = INSTR_MODE_UNDEFINED;

    // Keep Alive segment instructions should only be set on the last dataset wavelet
    BoolS keepAlive = false;
    if (serdesWaveletSetting.KeepAlive) {
        keepAlive = true;
        currSettings.KeepAlive = false;
    }
    nextSettings = currSettings;
    //loop to process sub-segments.
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_PIN_SEQUENCE::addPinEntry - processing %d Dataset instructions", instrCount);
    for (int ii = 0; ii <= instrCount; ii++) {
        int numTokensDetected = 0;

        if (ii < instrCount) {
            nextSettings.Repeat = 1;
            instrString = symbolInstruct[ii];
//            printf ("DS String %d: %s\n", ii, (const char *)instrString );
            if ( (numTokensDetected = ParseSerdesSegmentControlInstruction (symbolInstruct[ii], nextSettings, UTL_SERDES_DATASET_INSTRUCTION, true)) == -1) {
                numWaveletSymbols++; // blank instruction string ... interpret as no action for instruction
                continue;
            }
            else if (numTokensDetected == 0) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> syntax error.", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }

            if (nextSettings.TrackDetected || nextSettings.SyncDetected || nextSettings.MatchDetected || nextSettings.EyeMaskDetected) {
                // These parameters are only for RX waveforms.
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> TX dataset does not support TRACK, MATCH, SYNC, or EYEMASK.", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }
        }
        // Encountered LOOP instr
        if (nextSettings.LoopNumber != 0) {
            if (loopCount > 0 ) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> multiple LOOPs with no ENDLOOP.", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }
        }
        // Encountered ENDLOOP instr
        if (nextSettings.EndLoop) {
            // Test to see if any other instr on the same line... if so, error condition ... a label is OK
            if( (nextSettings.SymbolAddress != -1 && numTokensDetected > 2) || (nextSettings.SymbolAddress == -1 && numTokensDetected > 1)) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> ENDLOOP can not have other instructions", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }

            if (loopCount == 0) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> ENDLOOP with no LOOP.", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }
            else {
                currSettings.Repeat = loopCount;
                nextSettings.LoopNumber = 0;
                loopCount = 0;;
            }
        }
        // Encountered a lable, i.e.  64:
        if (nextSettings.SymbolAddress >= 0 ) {
            if (instrMode == INSTR_MODE_UNDEFINED)
                instrMode = INSTR_MODE_ADDR;
            else if (instrMode == INSTR_MODE_SINGLE) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> can not have mix of labeled instructions and non-labeled instructions", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }

            if (nextSettings.SymbolAddress < currentSymbolBufferIndex) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> symbol address %d out of order.", _parent -> getName (), (const char *)instrString, nextSettings.SymbolAddress);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }
            numWaveletSymbols = nextSettings.SymbolAddress - currentSymbolBufferIndex;
            if (nextSettings.EndLoop)
                numWaveletSymbols++;     // ENDLOOP instr includes the symbol data where ENDLOOP is
            nextSettings.SymbolAddress = -1;
        }
        else if (ii == instrCount) {
            // reached end of instruction buffer
            numWaveletSymbols = numSymbols - currentSymbolBufferIndex;
            currSettings.KeepAlive = keepAlive;
            if (nextSettings.LoopNumber != 0) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> Dataset symbol instructions - LOOP with no ENDLOOP.", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }
            if (nextSettings.Repeat == 0) {
                // Can not have RPT INF for the last wavelet ... use KA instead
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> Can not use RPT INF on last segment, use KA instead.", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }
        }
        else {
            if (instrMode == INSTR_MODE_UNDEFINED)
                instrMode = INSTR_MODE_SINGLE;
            else if (instrMode == INSTR_MODE_ADDR) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> can not have mix of labeled instructions and non-labeled instructions", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }
            numWaveletSymbols = ii - currentSymbolBufferIndex;
            if (nextSettings.EndLoop)
                numWaveletSymbols++;     // ENDLOOP instr includes the symbol data where ENDLOOP is
        }

        if (currentSymbolBufferIndex > numSymbols) {
            EV_String errorStr;
            errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> indexing past end of symbol data table.", _parent -> getName (), (const char *)instrString);
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (0);
        }

        if (loopCount > 0) {
            EV_String errorStr;
            errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> LOOP with no ENDLOOP.", _parent -> getName (), (const char *)instrString);
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (0);
        }

        nextSettings.EndLoop = 0;
        if (nextSettings.LoopNumber > 0) {
            loopCount = nextSettings.LoopNumber;
            nextSettings.LoopNumber = 0;
        }

        if (ii == 0) {
            currSettings = nextSettings;
        }

        if (numWaveletSymbols > 1) {
            if (numWaveletSymbols < 16 || (numWaveletSymbols % 4) != 0) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> number of symbols (%d) less than 16 or not modulo 4.", _parent -> getName (), (const char *)instrString, numWaveletSymbols);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }

            if (numWaveletSymbols == numSymbols) {
                // This means Dataset Instr bugger was empty or only one single wavelet was generated.
                // In that case, we want to exit.  By returning a "1", we are telling addPinEntry that
                // the Dataset waveform does not contain Dataset Instr or that the Dataset Instr only generated
                // ONE wavelet..which means that if the Repeat is more than one, we need to set it.
                currSettings.Repeat = serdesWaveletSetting.Repeat;
            }
            currentSymbolBufferIndex += numWaveletSymbols;
            currSettings.SymbolCount = numWaveletSymbols;
            sendPinEntry = new HSIO_SEND_PIN_ENTRY (currSettings.OutOfBand, currSettings.Jitter,
                                                        (currSettings.Subrate != 1), numWaveletSymbols, currSettings.Repeat);
            if (sendPinEntry == NULL) {
                EV_String errorStr;
                // Additional information to display: waveletIndex, pin.name
                errorStr.sprintf ("Internal error: Failed to create dataset send pin sequence entry for sequence '%s'. Possible cause is running out of virtual memory.", _parent -> getName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            } // if (sendPinEntry == NULL)

            TR_DEBUG7 (EV_HSIO_DEBUG, BIT_0, 0, "  Send Dataset Instr: %s - SymIndex: %d NumSymbols: %d Rep: %d Sub: %d OOB: %d Jitter: %d\n",
                                    (const char *)instrString,
                                    currentSymbolBufferIndex,
                                    currSettings.SymbolCount,
                                    currSettings.Repeat,
                                    currSettings.Subrate,
                                    currSettings.OutOfBand,
                                    currSettings.Jitter );

//            printf ("  Send Dataset Instr: %s - SymIndex: %d NumSymbols: %d Rep: %d Sub: %d OOB: %d Jitter: %d\n",
//                                    (const char *)instrString,
//                                    currentSymbolBufferIndex,
//                                    currSettings.SymbolCount,
//                                    currSettings.Repeat,
//                                    currSettings.Subrate,
//                                    currSettings.OutOfBand,
//                                    currSettings.Jitter );

            _sendPinEntries.push_back (sendPinEntry);
            sendPinEntry->_srcMemOffset = waveletSrcMemOffset;
            waveletSrcMemOffset += numWaveletSymbols >> 1;
            setPinEntry( currSettings, genericWaveformPtr, sendPinEntry, pinRecPtr);
            currSettings = nextSettings;
            waveletCount++;
            if (numWaveletSymbols == numSymbols)
                return (waveletCount);
            numWaveletSymbols = 0;
        }
    }

    return waveletCount;
} // HSIO_SEND_PIN_SEQUENCE::processSymbolInstr()
//
bool HSIO_SEND_PIN_SEQUENCE::setPinEntry(const SerdesWaveletControlSettingsStruct &serdesWaveletSetting,
                                        UTL_WAVEFORM *genericWaveformPtr,
                                        HSIO_SEND_PIN_ENTRY *sendPinEntry,
                                        const utl_PinSRec *pinRecPtr )
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_SEND_PIN_SEQUENCE::setPinEntry () pin entry object = 0x%08x", sendPinEntry);
    // Add the waveform to the pin entry
    bool status = true;

    sendPinEntry -> _waveformPtr = genericWaveformPtr;

    // Get the data source entry.
    if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_NONE) {
        // There is no built in source specified.  The source now has to come from SRAM or BRAM.
        if (genericWaveformPtr -> GetType() == UTL_WAVEFORM_TYPE_SERDES_DATASET) {
            UTL_SERDES_DATASET *serdesDatasetPtr = dynamic_cast <UTL_SERDES_DATASET *> (genericWaveformPtr);
            const char *location = (const char *)serdesDatasetPtr -> GetLocation();
            // If the location is not specified, we will defer the data source until we check for memory usage.
            if (strcasecmp (location, "SRAM") == 0) {
                // Data source is Block Memory.
                sendPinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_BRAM;
            } // if (strcasecmp (location, "SRAM") == 0)
            else if (strcasecmp (location, "DRAM") == 0) {
                // Data source is Deep Memory
                sendPinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_SDRAM;
            } // else if (strcasecmp (location, "DRAM") == 0)
        } // if (genericWaveformPtr -> GetType() == UTL_WAVEFORM_TYPE_SERDES_DATASET)
        else {
            // The only data source for the UTL_SERDES_WAVELET is SRAM.
            sendPinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_SDRAM;
        } // else
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_SEND_PIN_SEQUENCE::setPinEntry () - No built-in.  Data source is %d.", sendPinEntry -> _dataSource);
        if (sendPinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) {
            // Update the memory offset.
            // Set the memory offset for the current wavelet
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_SEND_PIN_SEQUENCE::setPinEntry () - _patMemOffset -> %d", _patMemSize);
            sendPinEntry -> _patMemOffset = _patMemSize;
            int mem_repeat_size_count = sendPinEntry -> _repeatCount;
            if (mem_repeat_size_count == 0) { // For infinite rpt, count the memory repeat size as 1
                mem_repeat_size_count = 1;
            } // if (mem_repeat_size_count == 0)
            // Compute the total pattern memory requirement by adding current wavelet symbol counts.
            _patMemSize = sendPinEntry -> _patMemOffset + ((sendPinEntry->_symbolCount >> 1) * mem_repeat_size_count);
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_SEND_PIN_SEQUENCE::setPinEntry () - Update pin _patMemSize to %d", _patMemSize);
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_SEND_PIN_SEQUENCE::setPinEntry () - sendPinEntry->_symbolCount -> %d, repeatCount -> %d", sendPinEntry->_symbolCount, mem_repeat_size_count);
        } // if (sendPinEntry -> _dataSource == HSIO_TX_DATA_SOURCE_SDRAM)
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) = %d", status);
        return (status);
    } // if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_NONE)

    // Get the non-PRBS built in pattern
    if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_TOGGLE) {
        sendPinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_TOGGLE;
        //
        // HELP, Jeff : If we need to set the state of the first bit, we can do it here only need to come up with
        //   some other Setting, such as ...
        // But for now set the First bit to be 0
        //
        setToggleFirstBit (0);
#if 0
        // Need to do the some type of error checking on the First Bit of the toggle sequence value.
        if (serdesWaveletSetting.SeedValue != -1) {
            // A value has been specified
            int newFirstBit = serdesWaveletSetting.SeedValue;
            if ( (newFirstBit != 0) && (newFirstBit != 1) ) {
                EV_String errorStr;
                errorStr.sprintf ("Error detected in dataset '%s' of sequence '%s' pin '%s'. Invalid Toggle first bit value '%d'. Valid values are '0' or '1'.",
                                  genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)(pinRecPtr -> GetPinName ()), newFirstBit);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
            } // if ( (newFirstBit != 0) || (newFirstBit != 1) )
            else {
                int curFirstBit = getToggleFirstBit ();
                if (curFirstBit == -1) {
                    // The First Bit has not been set yet
                    setToggleFirstBit (newFirstBit);
                    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Toggle first bit value -> %d", newFirstBit);
                } // if (curFirstBit == 1)
                else if (newFirstBit != curFirstBit) {
                    EV_String errorStr;
                    errorStr.sprintf ("Error detected in dataset '%s' of sequence '%s' pin '%s'. Toggle first bit value '%d' is not feasible. Only one Toggle first bit value per pin is allowed for a sequence. Toggle first bit value for the pin in this sequence has already been defined as '%d', by earlier datasets.",
                                      genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)(pinRecPtr -> GetPinName ()), newFirstBit, curFirstBit);
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    status = false;
                } // if (newFirstBit != curFirstBit)
            } // else of if ( (newFirstBit != 0) || (newFirstBit != 1) )
        } // if (serdesWaveletSetting.SeedValue != 1)
        else {
            // Need a seed value for the First Bit pattern.
            EV_String errorStr;
            errorStr.sprintf ("Error detected in dataset '%s' of sequence '%s' pin '%s'. Toggle first bit value has not been specified. Toggle first bit value is specified with the 'INIT' instruction followed by '0' or '1'.",
                              genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)(pinRecPtr -> GetPinName ()));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
        } //  else of if (serdesWaveletSetting.SeedValue != -1)
#endif
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Built-in data source -> %d, Seed value -> %d", sendPinEntry -> _dataSource, getToggleFirstBit());
        return (status);
    }
    if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_ALL_ONE) {
        sendPinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_ALL_ONE;
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Built-in data source -> %d", sendPinEntry -> _dataSource);
        return (status);
    }
    if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_ALL_ZERO) {
        sendPinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_ALL_ZERO;
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Built-in data source -> %d", sendPinEntry -> _dataSource);
        return (status);
    }
    if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_K28_5) {
        sendPinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_K28_5;
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Built-in data source -> %d", sendPinEntry -> _dataSource);
        return (status);
    }

    // The rest of the built in patterns
    if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7_INV) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15_INV) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23_INV) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31_INV) ) {
        // Get the Prbs pattern and seed.
        HSIO_PRBS_TYPE curPrbsType = getPrbsType();
        if (curPrbsType == HSIO_PRBS_TYPE_NONE) {
            sendPinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_PRBS;
            if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS7);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS7'");
            } //if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS15);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS15'");
            } // else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS23);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS23'");
            } // else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS31);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS31'");
           } // else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7_INV) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS7_INV);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS7_INV'");
            } //if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7_INV)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15_INV) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS15_INV);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS15_INV'");
            } // else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15_INV)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23_INV) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS23_INV);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS23_INV'");
            } // else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23_INV)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31_INV) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS31_INV);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS31_INV'");
            } // else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31_INV)

            // Need to do the some type of error checking on the PRBS Seed value.
            if (serdesWaveletSetting.SeedValue != -1) {
                int curPrbsSeed = getPrbsSeed ();
                int newPrbsSeed = serdesWaveletSetting.SeedValue;
                if (curPrbsSeed == -1) {
                    setPrbsSeed (newPrbsSeed);
                    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) - PRBS seed value -> %d", newPrbsSeed);
                } // if (curPrbsSeed == 1)
                else if (newPrbsSeed != curPrbsSeed) {
                    EV_String errorStr;
                    errorStr.sprintf ("Error detected in dataset '%s' of sequence '%s' pin '%s'. PRBS Seed value '%d' is not feasible. Only one PRBS Seed value per pin is allowed for a sequence. PRBS Seed value for the pin in this sequence has already been defined as '%d', by earlier datasets.",
                                      genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)(pinRecPtr -> GetPinName ()), newPrbsSeed, curPrbsSeed);
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    status = false;
                } // if (newPrbsSeed != curPrbsSeed)
            } // if (serdesWaveletSetting.SeedValue != 1)
            else {
                // Need a seed value for the PRBS pattern.
                EV_String errorStr;
                errorStr.sprintf ("Error detected in dataset '%s' of sequence '%s' pin '%s'. PRBS Seed value has not been specified. PRBS Seed value is specified with the 'INIT' instruction followed by an integer value",
                                  genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)(pinRecPtr -> GetPinName ()));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
            } //  else of if (serdesWaveletSetting.SeedValue != -1)
        } // if (curPrbsType == HSIO_PRBS_TYPE_NONE)
        else {
            // Check for error conditions.  The PRBS pattern is set once for the whole functional run.  This Prbs type
            //   needs to be the same as the first (current) Prbs type selected.
            bool prbsError = false;
            char prbsStr[32];
            if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7) &&
                 (curPrbsType != HSIO_PRBS_TYPE_PRBS7)) {
                sprintf (prbsStr, "PRBS7");
                prbsError = true;
            } // if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15) &&
                      (curPrbsType != HSIO_PRBS_TYPE_PRBS15)) {
                sprintf (prbsStr, "PRBS15");
                prbsError = true;
            } // else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23) &&
                      (curPrbsType != HSIO_PRBS_TYPE_PRBS23)) {
                sprintf (prbsStr, "PRBS23");
                prbsError = true;
            } // else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31) &&
                      (curPrbsType != HSIO_PRBS_TYPE_PRBS31)) {
                sprintf (prbsStr, "PRBS31");
                prbsError = true;
            } // else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7_INV) &&
                 (curPrbsType != HSIO_PRBS_TYPE_PRBS7_INV)) {
                sprintf (prbsStr, "PRBS7_INV");
                prbsError = true;
            } // if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7_INV) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15_INV) &&
                      (curPrbsType != HSIO_PRBS_TYPE_PRBS15_INV)) {
                sprintf (prbsStr, "PRBS15_INV");
                prbsError = true;
            } // else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15_INV) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23_INV) &&
                      (curPrbsType != HSIO_PRBS_TYPE_PRBS23_INV)) {
                sprintf (prbsStr, "PRBS23_INV");
                prbsError = true;
            } // else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23_INV) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31_INV) &&
                      (curPrbsType != HSIO_PRBS_TYPE_PRBS31_INV)) {
                sprintf (prbsStr, "PRBS31_INV");
                prbsError = true;
            } // else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31_INV) && ...

            if (prbsError == true) {
                char curPrbsStr[32];
                switch (curPrbsType) {
                    case HSIO_PRBS_TYPE_PRBS7:
                        sprintf (curPrbsStr, "PRBS7");
                        break;
                    case HSIO_PRBS_TYPE_PRBS15:
                        sprintf (curPrbsStr, "PRBS15");
                        break;
                    case HSIO_PRBS_TYPE_PRBS23:
                        sprintf (curPrbsStr, "PRBS23");
                        break;
                    case HSIO_PRBS_TYPE_PRBS31:
                        sprintf (curPrbsStr, "PRBS31");
                        break;
                    case HSIO_PRBS_TYPE_PRBS7_INV:
                        sprintf (curPrbsStr, "PRBS7_INV");
                        break;
                    case HSIO_PRBS_TYPE_PRBS15_INV:
                        sprintf (curPrbsStr, "PRBS15_INV");
                        break;
                    case HSIO_PRBS_TYPE_PRBS23_INV:
                        sprintf (curPrbsStr, "PRBS23_INV");
                        break;
                    case HSIO_PRBS_TYPE_PRBS31_INV:
                        sprintf (curPrbsStr, "PRBS31_INV");
                        break;
                } //  switch (curPrbsType)
                EV_String errorStr;
                errorStr.sprintf ("Error detected in dataset '%s' of sequence '%s' pin '%s'. PRBS pattern '%s' is not feasible. Only one PRBS pattern per pin is allowed for a sequence. PRBS pattern for the pin in this sequence has already been defined as '%s', by earlier datasets.",
                                  genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)(pinRecPtr -> GetPinName ()), (const char *)prbsStr, (const char *)curPrbsStr);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
                return (status);
            } // if (prbsError == true)
            // We made it past the error checking...set the dataSource type.
            sendPinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_PRBS;
        } // else of (curPrbsType == HSIO_PRBS_TYPE_NONE)
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_PIN_SEQUENCE::setPinEntry (...) = %d", status);
    return (status);
} // HSIO_SEND_PIN_SEQUENCE::setPinEntry()

// ---------------------------------------------------------------------------

const HSIO_SEND_PIN_ENTRY_LIST *HSIO_SEND_PIN_SEQUENCE::getPinEntryList () const
{
    return (&_sendPinEntries);
} // HSIO_SEND_PIN_SEQUENCE::getPinEntryList()

// ---------------------------------------------------------------------------

int HSIO_SEND_PIN_SEQUENCE::getNumPinSequenceEntries ()
{
    return _sendPinEntries.size();
} // HSIO_SEND_PIN_SEQUENCE::getNumPinSequenceEntries()

// ---------------------------------------------------------------------------

bool HSIO_SEND_PIN_SEQUENCE::compare (const HSIO_SEND_PIN_SEQUENCE &other)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_PIN_SEQUENCE::compare() ");
    bool status = true;
    // Check 1:  Number of entries need to match
    int numFirstPinEntries = _sendPinEntries.size();
    int numNextPinEntries = other._sendPinEntries.size();
    if (numFirstPinEntries != numNextPinEntries) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_SEND_PIN_SEQUENCE::compare() - Number of entries don't match");
        EV_String errorStr;
        // Additional information to display: pin.name, pin.numPinEntries, other.nextPin.name, other.nextPin.numPinEntries
        errorStr.sprintf ("Error detected in sequence '%s'. Number of the wavelets are not same for all pins of the sequence. All pins within a sequence must have the same number of wavelet definitions.", _parent -> getName ());
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    }
    // Check on the settings for the entries
    for (int i = 0; i < numFirstPinEntries; i++) {
        HSIO_SEND_PIN_ENTRY *firstPinEntry = _sendPinEntries[i];
        HSIO_SEND_PIN_ENTRY *otherPinEntry = other._sendPinEntries[i];
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "       HSIO_SEND_PIN_SEQUENCE::compare() - Pin Entry -> 0x%08x vs. Pin Entry -> 0x%08x", firstPinEntry, otherPinEntry);
        status &= firstPinEntry -> compare (*otherPinEntry, _parent -> getName());
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_PIN_SEQUENCE::compare (...) = %d", status);
    return (status);
} // HSIO_SEND_PIN_SEQUENCE::compare()

// ---------------------------------------------------------------------------

int HSIO_SEND_PIN_SEQUENCE::getPatMemOffset (int sequenceEntryIndex)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_PIN_SEQUENCE::getPatMemOffset() ... sequenceEntryIndex = %d", sequenceEntryIndex);
    int numPinEntries = getNumPinSequenceEntries ();
    if ( (sequenceEntryIndex < 0) || (sequenceEntryIndex > (numPinEntries - 1)) ) {
        // We have a problem.  Invalid sequence entry index was sent in.
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_SEND_PIN_SEQUENCE::getPatMemOffset() - Invalid sequence entry index '%d'.  Expected between 0 and '%d'.", sequenceEntryIndex, (numPinEntries - 1));
        EV_String errorStr;
        // Additional information to display: pin.name, pin.numPinEntries, other.nextPin.name, other.nextPin.numPinEntries
        errorStr.sprintf ("Error detected in sequence '%s'. Invalid sequence entry index '%d'.  Expected between 0 and '%d'.", _parent -> getName (), sequenceEntryIndex, (numPinEntries - 1));
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_PIN_SEQUENCE::getPatMemOffset (...) = -1");
        return (-1);
    }
    int patMemOffset = _sendPinEntries[sequenceEntryIndex] -> _patMemOffset;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_PIN_SEQUENCE::getPatMemOffset (...) = %d", patMemOffset);
    return (patMemOffset);
}


// ---------------------------------------------------------------------------

HSIO_SEND_SEQUENCE::HSIO_SEND_SEQUENCE (const StringS &sequenceName) :
    HSIO_SEQUENCE (HSIO_SEQUENCE::HSIO_SEQUENCE_TYPE_SEND, sequenceName),
    _pinSequences ()
{
    for (int i = 0; i < MAX_NUM_SEQUENCE_TX_DATA_SOURCE; i++) {
        _seqDataSourceTable[i] = NULL;
    }
} // HSIO_SEND_SEQUENCE::HSIO_SEND_SEQUENCE ()

// ---------------------------------------------------------------------------

HSIO_SEND_SEQUENCE::~HSIO_SEND_SEQUENCE ()
{
    deleteDataSourceTable ();
    for (std::vector<HSIO_SEND_PIN_SEQUENCE *>::iterator iter(_pinSequences.begin()); iter != _pinSequences.end(); ++iter) {
        HSIO_SEND_PIN_SEQUENCE *pinSequence = *iter;
        if (pinSequence != NULL) {
            delete pinSequence;
            pinSequence = NULL;
        } // if (pinSequence != NULL)
    } // for (std::vector<HSIO_SEND_PIN_SEQUENCE *>::iterator ...
    _pinSequences.clear ();
} // HSIO_SEND_SEQUENCE::~HSIO_SEND_SEQUENCE ()

// ---------------------------------------------------------------------------

void HSIO_SEND_SEQUENCE::deleteDataSourceTable ()
{
    for (int i = 0; i < MAX_NUM_SEQUENCE_TX_DATA_SOURCE; i++) {
        if (_seqDataSourceTable[i] != NULL) {
            delete []_seqDataSourceTable[i];
            _seqDataSourceTable[i] = NULL;
        }
    }
} // HSIO_SEND_SEQUENCE::deleteDataSourceTable ()

// ---------------------------------------------------------------------------

bool HSIO_SEND_SEQUENCE::endSequenceDefinition ()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::endSequenceDefinition ()");
    // Iterate though all the wavelets defined for the sequence and create the sequence table for load / execution
    if (hsioSMPtr -> getSeqBeingDefined () == this) {
        // reset the sequence being defines, since we have reached end sequence definition
        hsioSMPtr -> setSeqBeingDefined (NULL);
        // Ensure generic serdes sequence exists, if not give error
        UTL_SERDES_SEQUENCE *serdesSequencePtr = getSerdesSequence ();
        int num_sequence_wavelets = serdesSequencePtr -> GetWaveletCount ();
        if (num_sequence_wavelets < 1) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected: There are no wavelets added to this sequence '%s'.", getName ());
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        }
        const UTL::PinML &sequencePins = serdesSequencePtr -> GetPins ();
        utl_IPinML iPins = UTL_GetInternalPinML (sequencePins);
        iPins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
        // Create the Pgid to Pin Sequence Index map and the Pin Sequence objects
        if (createPgidToPinSeqIndex (iPins) == false) {
            return (false);
        }
        for (int wavelet_index = 0; wavelet_index < num_sequence_wavelets; wavelet_index++) {
            UTL_WAVELET *genericWaveletPtr = serdesSequencePtr -> GetWavelet (wavelet_index);
            UTL_WAVEFORM *genericWaveformPtr = genericWaveletPtr -> GetWaveform ();
            SerdesWaveletControlSettingsStruct serdesWaveletSetting;
            int numSymbols;
            UTL_WAVEFORM_TYPE wfType = genericWaveformPtr -> GetType ();
            if (wfType == UTL_WAVEFORM_TYPE_SERDES_DATASET) {
                UTL_SERDES_DATASET_WAVELET *datasetWaveletPtr = dynamic_cast <UTL_SERDES_DATASET_WAVELET *> (genericWaveletPtr);
                if (datasetWaveletPtr == NULL)
                    continue; // with next dataset
                UTL_SERDES_DATASET *serdesDatasetPtr = dynamic_cast <UTL_SERDES_DATASET *> (genericWaveformPtr);
                if (serdesDatasetPtr == NULL)
                    continue; // with next dataset
                // Grab the wavelet settings for processing
                serdesWaveletSetting = datasetWaveletPtr -> GetSettings ();
                numSymbols = serdesDatasetPtr -> GetNumSymbols ();
            }
            else {
                UTL_SERDES_WAVELET *serdesWaveletPtr = dynamic_cast <UTL_SERDES_WAVELET *> (genericWaveletPtr);
                if (serdesWaveletPtr == NULL)
                    continue; // with next wavelet
                UTL_SERDES_WAVEFORM *serdesWaveformPtr = dynamic_cast <UTL_SERDES_WAVEFORM *> (genericWaveformPtr);
                if (serdesWaveformPtr == NULL)
                    continue; // with next wavelet
                // Grab the wavelet settings for processing
                serdesWaveletSetting = serdesWaveletPtr -> GetSettings ();
                numSymbols = serdesWaveformPtr -> GetNumSymbols ();
            }
            // Check 1 : waveform must be of the same type as sequence (indirectly validated by subset pins checking in UTL_SERDES::AddWavelet ())
            // Check 2 : waveform pins must be subset of sequence pins (already checked by UTL_SERDES::AddWavelet ())
            if (serdesWaveletSetting.Repeat < 0) {
                EV_String errorStr;
                // Additional information to display: waveletPin.name
                errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Only waveforms with less or equal to 4096 symbols can be repeated infinitely. Waveform '%s' has %d symbols.", (wavelet_index + 1),
                                  genericWaveformPtr -> GetName (), getName (), genericWaveformPtr -> GetName (), (unsigned) numSymbols);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if ((serdesWaveletSetting.Repeat == 0) && ...)
            // Check 3 : repeat count of 0 (zero) requires symbol count <= 4096 if not a Built In
            if ((serdesWaveletSetting.Repeat == 0) && (numSymbols > 4096)) {
        if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_NONE) {
            EV_String errorStr;
            // Additional information to display: waveletPin.name
            errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Only non-BuiltIn waveforms with less or equal to 4096 symbols can be repeated infinitely. Waveform '%s' has %d symbols.", (wavelet_index + 1),
                      genericWaveformPtr -> GetName (), getName (), genericWaveformPtr -> GetName (), (unsigned) numSymbols);
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        } // if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_NONE)
            } // if ((serdesWaveletSetting.Repeat == 0) && ...)
            if (serdesWaveletSetting.MatchWord.Length () > 0) {
                EV_String errorStr;
                // Additional information to display: waveletPin.name
                errorStr.sprintf ("Error in detected in wavelet %d (waveform '%s') of sequence '%s'. MatchWord '%s' instruction is not applicable for the send sequence. No match word instruction expected for the send sequence.", (wavelet_index + 1),
                                  genericWaveformPtr -> GetName (), getName (), (const char *) (serdesWaveletSetting.MatchWord));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (serdesWaveletSetting.MatchWord.Length () > 0)
            if (serdesWaveletSetting.Track) {
                EV_String errorStr;
                // Additional information to display: waveletPin.name
                errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Track instruction does not apply for the send sequence. No track instruction expected for the send sequence.", (wavelet_index + 1),
                                  genericWaveformPtr -> GetName (), getName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (serdesWaveletSetting.Track)
            if (serdesWaveletSetting.Sync) {
                EV_String errorStr;
                // Additional information to display: waveletPin.name
                errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Sync instruction does not apply for the send sequence. No sync instruction expected for the send sequence.", (wavelet_index + 1),
                                  genericWaveformPtr -> GetName (), getName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (serdesWaveletSetting.Sync)
            if (serdesWaveletSetting.Acquire) {
                EV_String errorStr;
                // Additional information to display: waveletPin.name
                errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Acquire instruction does not apply for the send sequence. No acquire instruction expected for the send sequence.", (wavelet_index + 1),
                                  genericWaveformPtr -> GetName (), getName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (serdesWaveletSetting.Acquire)
            if (serdesWaveletSetting.Compare) {
                EV_String errorStr;
                // Additional information to display: waveletPin.name
                errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Compare instruction does not apply for the send sequence. No compare instruction expected for the send sequence.", (wavelet_index + 1),
                                  genericWaveformPtr -> GetName (), getName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (serdesWaveletSetting.Compare)
            if (serdesWaveletSetting.Mask) {
                EV_String errorStr;
                // Additional information to display: waveletPin.name
                errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Mask instruction does not apply for the send sequence. No mask instruction expected for the send sequence.", (wavelet_index + 1),
                                  genericWaveformPtr -> GetName (), getName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (serdesWaveletSetting.Mask)
            if (serdesWaveletSetting.EyeMask) {
                EV_String errorStr;
                // Additional information to display: waveletPin.name
                errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. EyeMask instruction does not apply for the send sequence. No eyemask instruction expected for the send sequence.", (wavelet_index + 1),
                                  genericWaveformPtr -> GetName (), getName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (serdesWaveletSetting.EyeMask)
            if (serdesWaveletSetting.Subrate != 1) {
                int curSubRate = getSubRate ();
                int newSubRate = serdesWaveletSetting.Subrate;
                if (curSubRate == 1) {
                    if ((newSubRate < 2) || (newSubRate > 62) || ((newSubRate % 2) != 0)) {
                        EV_String errorStr;
                        // Additional information to display: waveletPin.name
                        errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Subrate instruction parameter value of %d is not supported. Valid subrate parameter value is 1 or any even number between 2 to 62.", (wavelet_index
                                + 1), genericWaveformPtr -> GetName (), getName (), newSubRate);
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return (false);
                    } // if ((newSubRate < 2) || ...)
                    setSubRate (newSubRate);
                } // if (curSubRate == 1)
                else if (newSubRate != curSubRate) {
                    EV_String errorStr;
                    // Additional information to display: waveletPin.name
                    errorStr.sprintf (
                                      "Error detected in wavelet %d (waveform '%s') of sequence '%s'. Subrate instruction parameter of %d is not feasible. Only one value of subrate change is allowed per sequence. Subrate instruction parameter for the sequence has already been defined as %d, by earlier wavelets.",
                                      (wavelet_index + 1), genericWaveformPtr -> GetName (), getName (), newSubRate, curSubRate);
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // else if (newSubRate != curSubRate)
            } // if (serdesWaveletSetting.Subrate != 1)

            // Check the User Keep Alive setting.
            if (serdesWaveletSetting.KeepAlive) {
                if ((wavelet_index + 1) < num_sequence_wavelets) {
                    // The Keep alive segment can only be the last segment of the sequence
                    EV_String errorStr;
                    // Additional information to display: waveletPin.name
                    errorStr.sprintf ("Error detected in entry %d (dataset '%s') of sequence '%s'.  A Keep Alive segment can only be the last Dataset of the sequence.",
                                      (wavelet_index + 1), genericWaveformPtr -> GetName (), getName ());
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // if ((wavelet_index + 1) < num_sequence_wavelets)
                if (numSymbols > 4096) {
                    EV_String errorStr;
                    // Additional information to display: waveletPin.name
                    errorStr.sprintf ("Error detected in entry %d (dataset '%s') of sequence '%s'. Only waveforms with less or equal to 4096 symbols can be used as Keep Alive. Waveform '%s' has %d symbols.",
                                      (wavelet_index + 1), genericWaveformPtr -> GetName (), getName (), genericWaveformPtr -> GetName (), (unsigned) (numSymbols));
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // if (numSymbols > 4096)
            } // if (serdesWaveletSetting.KeepAlive)

            // Iterate through the unique pins in this wavelet and store the settings.
            const UTL::PinML &wavePins = genericWaveformPtr -> GetPins ();
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_SEND_SEQUENCE::endSequenceDefinition () - iterate through pins in this wavelet.  Num of pins = %d", wavePins.GetNumPins ());
            utl_IPinML iWavePins = UTL_GetInternalPinML (wavePins);
            iWavePins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
            int resource = NO_MORE_RESOURCES;
            HsioIterator Loop_WTX4 (iWavePins, HsioIterator::hsio_resource_grp_4_tx, UTL::NO_SITES);  // fmt04, four writes per HSIO Lapis
            while ((resource = Loop_WTX4.Next ()) != NO_MORE_RESOURCES) {
                const utl_PinSRec *pinRec = Loop_WTX4.GetPinSRec ();
                int pgid = pinRec -> GetPgid ();
                int pinSeqIndex = getPinSequenceIndex (pgid);
                if (pinSeqIndex == -1) {
                    return (false);
                } // if (pinSeqIndex == -1)
                // Grab the pin sequence object
                HSIO_SEND_PIN_SEQUENCE *pinSequence = NULL;
                pinSequence = _pinSequences[pinSeqIndex];
                if (pinSequence == NULL) {
                    EV_String errorStr;
                    errorStr.sprintf ("Internal error: In wavelet %d (waveform '%s') of sequence '%s'. Unable to get the pin sequence object.", (wavelet_index + 1), genericWaveformPtr -> GetName (), getName ());
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // if (pinSequence == NULL)

                // Add this pins settings to the pin sequence.
                TR_DEBUG4 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_SEND_SEQUENCE::endSequenceDefinition () - in wavelet %d, add pin entry:  Pin Sequence = 0x%08x, pgid = %d, pinSeqIndex = %d", (wavelet_index + 1), pinSequence, pgid, pinSeqIndex);
                if ((pinSequence -> addPinEntry (serdesWaveletSetting, genericWaveformPtr, numSymbols, wavelet_index, pinRec)) == false) {
                    return (false);
                }
            } // while ((resource = Loop_WRX4.Next ()) != -1)
        } // for (int wavelet_index = 0; ...)

        // Validate all the Pin Sequence Entries
        if (checkSequenceEntries() == false) {
            return (false);
        }

        // Collect and consolidate all the entry data source selections
        if (setSequenceDataSourceSelects () == false ) {
            return (false);
        }

        // Order SDRAM resources properly and set the Pattern memory usage.
        if (orderSdramResources() == false) {
            return (false);
        }

        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::endSequenceDefinition (): Get sequencer pattern memory size -> %d", getPatMemSize());
        if (HasDramUsage ()) {
            // Allocate pattern memory for the sequencer
            int temp_patMemPatId = HSIOSupport::AllocatePattern (HSIO_TX_SDRAM_PIN_MEMORY_MANAGER, getPins (), getPatMemSize (), HSIO_PT_NO_PMID, false, 4);
            if (temp_patMemPatId > 0) {
                setPatMemPatId (temp_patMemPatId);
                int temp_PatMemAddr = HSIOSupport::GetPidAddr (HSIO_TX_SDRAM_PIN_MEMORY_MANAGER, temp_patMemPatId);
                setPatMemAddr (temp_PatMemAddr);
                TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::endSequenceDefinition (): setPatMemPatId (patId = %d), setPatMemAddr (addr = %d)", temp_patMemPatId, temp_PatMemAddr);
            } // if (temp_patMemPatId > 0)
            else {
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_SEND_SEQUENCE::endSequenceDefinition (): AllocatePattern (HSIO_TX_SDRAM_PIN_MEMORY_MANAGER, ...) = %d", temp_patMemPatId);
                EV_String errorStr;
                errorStr.sprintf ("Failed to allocate pattern memory of size %d for sequence '%s'. Possible cause is memory full. Try to remove unused waveform / patterns to free up pattern memory.", getPatMemSize (), getName ());
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // else part of if (temp_patMemPatId > 0)
        }

        // Allocate sequence memory for the sequencer
        int numEntries = getSeqMemSize();
        int temp_seqMemPatId = HSIOSupport::AllocatePattern (HSIO_TX_SEQUENCE_MEMORY_MANAGER, getPins (), numEntries, HSIO_PT_NO_PMID, false, 1);
        if (temp_seqMemPatId > 0) {
            setSeqMemPatId (temp_seqMemPatId);
            int temp_seqMemAddr = HSIOSupport::GetPidAddr (HSIO_TX_SEQUENCE_MEMORY_MANAGER, temp_seqMemPatId);
            setSeqMemAddr (temp_seqMemAddr);
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::endSequenceDefinition (): setSeqMemPatId (patId = %d), setSeqMemAddr (addr = %d)", temp_seqMemPatId, temp_seqMemAddr);
        } // if (temp_seqMemPatId > 0)
        else {
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_SEND_SEQUENCE::endSequenceDefinition (): AllocatePattern(...) = %d", temp_seqMemPatId);
            EV_String errorStr;
            errorStr.sprintf ("Failed to allocate sequencer memory of size %d for sequence '%s'. Possible cause is memory full. Try to remove unused sequences to free up sequence memory.", numEntries, getName ());
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        } // else part of if (temp_seqMemPatId > 0)

        // Now generate the UNIQUE PIN sequencer entries to download to hardware.  The entry list
        //   is coming from the each Pin Sequence.
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::endSequenceDefinition (): generate sequencer entries for numEntries = %d", numEntries);
        int resource = NO_MORE_RESOURCES;
        HsioIterator Loop_STX2 (iPins, HsioIterator::hsio_resource_grp_2_tx, UTL::ACTIVE_SITES);
        while ((resource = Loop_STX2.Next ()) != NO_MORE_RESOURCES) {
            const utl_PinSRec *pinRec = Loop_STX2.GetPinSRec ();
            int pgid = pinRec -> GetPgid ();
            int pinSeqIndex = getPinSequenceIndex (pgid);
            if (pinSeqIndex == -1) {
                return (false);
            } // if (pinSeqIndex == -1)
            // Grab the pin sequence object
            HSIO_SEND_PIN_SEQUENCE *pinSequence = NULL;
            pinSequence = _pinSequences[pinSeqIndex];
            if (pinSequence == NULL) {
                EV_String errorStr;
                errorStr.sprintf ("Internal error: Invalid serdes sequence entry detected during creation of sequence table for sequence '%s'.", getName ());
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (pinSequence == NULL)
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::endSequenceDefinition (): pinSeqIndex = %d", pinSeqIndex);
            HSIO_SEND_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
            int *segPtrArray = new int[numEntries];
            int entryIndex = 0;
            for (HSIO_SEND_PIN_ENTRY_LIST::iterator iter ((pinEntryList).begin ()); iter != (pinEntryList).end (); ++iter, entryIndex++) {
                // Go through each pin entry and collect it's attributes to send to the hardware.
                HSIO_SEND_PIN_ENTRY *sendPinEntry = *iter;
                if (sendPinEntry == NULL) {
                    EV_String errorStr;
                    errorStr.sprintf ("Internal error: Invalid serdes sequence pin entry detected during creation of sequence table for sequence '%s'.", getName ());
                    UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // if (sendPinEntry == NULL)
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::endSequenceDefinition (): pinEntryWaveformName = '%s'", (const char *)(sendPinEntry -> _waveformPtr -> GetName ()));

                HSIO_WAVEFORM *hsioWFPtr = hsioWMPtr -> findWaveform (sendPinEntry -> _waveformPtr -> GetName ());
                if (hsioWFPtr == NULL) {
                    EV_String errorStr;
                    errorStr.sprintf ("Internal error: Invalid HSIO waveform detected during creation of sequence table for sequence '%s'.", getName ());
                    UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // if (hsioWFPtr == NULL)
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::endSequenceDefinition (): pinEntry dataSource = %d", (sendPinEntry -> _dataSource));
                if (sendPinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) {
                    // Copy the master waveform to final sequence pattern memory
                    int destPatMemOffset = pinSequence -> getPatMemOffset (entryIndex);
                    if (destPatMemOffset <= -1) {
                        return (false);
                    }
                    int mem_repeat_size_count = sendPinEntry -> _repeatCount;
                    if (mem_repeat_size_count == 0) { // For infinite rpt, count the memory repeat size as 1
                        mem_repeat_size_count = 1;
                    } // if (mem_repeat_size_count == 0)
                    TR_DEBUG8 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::endSequenceDefinition (): HsioUtilities::copyHsioMemory (resource=%d, SrcType=TX_SDRAM, SrcAddr=0x%08x SrcOffset: %d, NumSym=%d, DestType=TX_SDRAM, DestAddr=%d (0x%08x), Site=%d, RptCnt=%d)",
                           resource, hsioWFPtr -> getWaveformDataAddress (), sendPinEntry->_srcMemOffset, (const int)(sendPinEntry -> _symbolCount), (getPatMemAddr () + destPatMemOffset), (getPatMemAddr () + destPatMemOffset), UTL::ACTIVE_SITES, mem_repeat_size_count);
                    HsioUtilities::copyHsioMemory (resource,                               // const int &resource
                                                   HSIO_TX_SDRAM_PIN_MEMORY_MANAGER,       // const HsioMemoryType srcMemType
                                                   hsioWFPtr -> getWaveformDataAddress () + sendPinEntry->_srcMemOffset, // const int srcMemAddr
                                                   ((sendPinEntry -> _symbolCount) >> 1),  // const int numMemLocations
                                                   HSIO_TX_SDRAM_PIN_MEMORY_MANAGER,       // const HsioMemoryType destMemType
                                                   getPatMemAddr () + destPatMemOffset,   // const int destMemAddr
                                                   mem_repeat_size_count);                 // const int rptCount
                } // if (sendPinEntry -> _dataSource == HSIO_TX_DATA_SOURCE_SDRAM)
                // Fill in the segment Pointer.  Used only for BRAM otherwise these values are ignored
                segPtrArray[entryIndex] = hsioWFPtr -> getWaveformDataAddress () + sendPinEntry->_srcMemOffset;
            } // for (HSIO_SEND_SEQUENCE_ENTRY_LIST::iterator iter (_sendSeqEntries.begin ()); ...)
            // Now load sequence Segment pointer entries to hardware
            HsioUtilities::loadTxSequenceSegPtr (resource, getSeqMemAddr (), segPtrArray, numEntries);
            // Done with segPtrArray usage, release it
            delete[] segPtrArray;
        } // while ((resource = Loop_STX4.Next ()) != NO_MORE_RESOURCES)

        // Now generate the COMMON sequencer entries to download to hardware.  The entry list
        //   is coming from the first Pin Sequence.
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::endSequenceDefinition (): numEntries = %d", numEntries);
        HSIO_SEND_PIN_SEQUENCE *firstPinSequence = _pinSequences [0];
        HSIO_SEND_PIN_ENTRY_LIST pinEntryList = *(firstPinSequence -> getPinEntryList());
        SequencerAttributeStruct *seqAttrArray = new SequencerAttributeStruct[numEntries];
        int entryIndex = 0;
        for (HSIO_SEND_PIN_ENTRY_LIST::iterator iter ((pinEntryList).begin ()); iter != (pinEntryList).end (); ++iter, entryIndex++) {
            // Go through each pin entry and collect it's attributes to send to the hardware.
            HSIO_SEND_PIN_ENTRY *sendPinEntry = *iter;
            if (sendPinEntry == NULL) {
                EV_String errorStr;
                errorStr.sprintf ("Internal error: Invalid serdes sequence pin entry detected during creation of sequence table for sequence '%s'.", getName ());
                UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (sendPinEntry == NULL)
            int mem_repeat_size_count = sendPinEntry -> _repeatCount;
            if (mem_repeat_size_count == 0) { // For infinite rpt, count the memory repeat size as 1
                mem_repeat_size_count = 1;
            } // if (mem_repeat_size_count == 0)
            int waveformLength;
            int repCount;
            if (sendPinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) {
                waveformLength = (sendPinEntry -> _symbolCount) * mem_repeat_size_count;
                // We can't do a repeat on the SDRAM.  We flatten the memory out.
                repCount = (sendPinEntry -> _repeatCount == 0) ? 0 : 1;
            }
            else {
                waveformLength = (sendPinEntry -> _symbolCount);
                repCount = sendPinEntry -> _repeatCount;
            }
            // The attributes are the same across all pins.
            seqAttrArray[entryIndex].waveform_start_address = -1; // No longer used in loadHsioSequence
            seqAttrArray[entryIndex].waveform_length = waveformLength;
            seqAttrArray[entryIndex].rpt_cnt = repCount;
            seqAttrArray[entryIndex].track = false;
            seqAttrArray[entryIndex].sync = false;
            seqAttrArray[entryIndex].acquire = false;
            seqAttrArray[entryIndex].subrate_used = sendPinEntry -> _useSubRate;
            seqAttrArray[entryIndex].oob = sendPinEntry -> _outOfBand;
            seqAttrArray[entryIndex].jitter = sendPinEntry -> _jitter;
            seqAttrArray[entryIndex].match_key_index = -1;
            seqAttrArray[entryIndex].data_source_select = sendPinEntry -> _segmentDataSourceIndex;
            TR_DEBUG8 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::endSequenceDefinition (): seqAttrArray[%d] - (wf_start_addr = %d, wf_length = %d, rpt_cnt = %d, track = false, sync = false, acquire = false, sub_rate_used = %d, oob = %d, jitter = %d, match_key_index = %d)", entryIndex, seqAttrArray[entryIndex].waveform_start_address, seqAttrArray[entryIndex].waveform_length, seqAttrArray[entryIndex].rpt_cnt, (int)(seqAttrArray[entryIndex].subrate_used), (int)(seqAttrArray[entryIndex].oob), (int)(seqAttrArray[entryIndex].jitter), seqAttrArray[entryIndex].match_key_index);
        } // for (HSIO_SEND_SEQUENCE_ENTRY_LIST::iterator iter (_sendSeqEntries.begin ()); ...)

        // Now load sequence entries to hardware
        utl_IPinML iSequencePins = UTL_GetInternalPinML (sequencePins);
        iSequencePins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
        TR_DEBUG4 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::endSequenceDefinition (): HsioUtilities::loadHsioSequence (true, seq_pgid = %d, seq_start_address = %d, seqAttrArray = 0x%08x, seq_entries_array_size = %d)", iSequencePins.GetPgid (), getSeqMemAddr (), seqAttrArray, numEntries);
        HsioUtilities::loadHsioSequence (true, iSequencePins, getSeqMemAddr (), seqAttrArray, numEntries);
        // Done with seqAttrArray usage, release it
        delete []seqAttrArray;
        // Mark the sequence definition complete / valid for running
        setSeqDefCompleted (true);
    } // if (hsioSMPtr -> getSeqBeingDefined () == this)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::endSequenceDefinition () = %d", true);
    return (true);
} // HSIO_SEND_SEQUENCE::endSequenceDefinition ()

// ---------------------------------------------------------------------------

bool HSIO_SEND_SEQUENCE::start (const BoolS &Triggered)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::start (Triggered = %d)", (int)Triggered);
    bool status = true;
    UTL::PinML pins = getPins ();
    utl_IPinML iPins = UTL_GetInternalPinML (pins);
    iPins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));

    // Clear out the executed sequence cache
    SequenceExecutedPropertyPtr -> SetExecutedSequenceCache (iPins, "");

    // Make sure the HW is ready to launch.
    bool ready = HsioUtilities::getTxLaunchStatus (iPins);
    if ((ready == false) && (UTL_PROPERTY_MANAGER::GetSimulation () == false)) {
        // report error only if it is running on the HW
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::start () - TX is not ready for launch.");
        EV_String errorStr;
        errorStr.sprintf ("Failed to start sequence '%s'. One or more lanes are not ready for launch.", getName ());
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
        return (status);
    } // if ((ready == false) && ...)

    // Load up the Data source RAM
    int resource = NO_MORE_RESOURCES;
    bool disparity = ((getDisparity () != SERDES_DISPARITY_NONE) ? true : false);
    HsioIterator Loop_SeqTX4 (iPins, HsioIterator::hsio_resource_grp_4_tx); // fmt04, four writes per HSIO Lapis
    while ((resource = Loop_SeqTX4.Next ()) != NO_MORE_RESOURCES) {
        const utl_PinSRec *pinRec = Loop_SeqTX4.GetPinSRec ();
        int pgid = pinRec -> GetPgid ();
        int pinSeqIndex = getPinSequenceIndex (pgid);
        if (pinSeqIndex == -1) {
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEND_SEQUENCE::start () - Unable to get pin Sequence Index.");
            EV_String errorStr;
            errorStr.sprintf ("Failed to start sequence '%s'. Unable to get pin Sequence Index.", getName ());
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
            return (status);
        } // if (pinSeqIndex == -1)
        for (int addr = 0; addr < _numDataSourceSelects; addr++) {
            // Get the Array of data sources for this select
            int *dataSrcArray = _seqDataSourceTable[addr];
            // Get the value of the Data source for this select
            int dataSrc = *(dataSrcArray + pinSeqIndex);
            // Program the Data source RAM.
            HsioUtilities::loadTxDataSrcRam (resource, addr, dataSrc);
        } // for (int addr = 0; addr < _numDataSourceSelects; addr++)

        // Grab the pin sequence object
        HSIO_SEND_PIN_SEQUENCE *pinSequence = NULL;
        pinSequence = _pinSequences[pinSeqIndex];
        HSIO_PRBS_TYPE prbsSelection = pinSequence -> getPrbsType();
        int prbsSeed = pinSequence ->getPrbsSeed();
        int toggleFirstBit = pinSequence ->getToggleFirstBit ();

        // Load up the Disparity and Prbs selection
        HsioUtilities::setTxPrbsAndDisparity (resource, disparity, (int)prbsSelection, prbsSeed, toggleFirstBit);
    } // while ((resource = Loop_SeqTX4.Next ()) != NO_MORE_RESOURCES)

    bool primeSdram = false;
    if (HasDramUsage ()) {
        // Configure the SDRAM for TX usage. This also primes the
        // SD with the SDRAM starting point, and is required
        // because the seg index pointer only works for BRAM.
        HsioUtilities::configTxSdram (iPins, getPatMemAddr ());
        primeSdram = true;
    }

    // Set start address & replication rate
    HsioUtilities::setTxSeqVars (iPins, getSeqMemAddr (), getSubRate ());

    if(!(HsioUtilities::setupTxJitterTableIfNotAlready(iPins))) {
        status = false; // error
        return (status);
    }

    // Sequence prime (and start if not triggered)
    if (HsioUtilities::startTxSequence (iPins, Triggered, getName(), primeSdram) == false) {
        status = false;
        return (status);
    } // if (HsioUtilities::startTxSequence (iPins, Triggered) == false)

    // Set the executed sequence cache
    SequenceExecutedPropertyPtr -> SetExecutedSequenceCache (iPins, getName());

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::start (...) = %d", (int)status);
    return (status);
} // HSIO_SEND_SEQUENCE::start ()

// ---------------------------------------------------------------------------

int HSIO_SEND_SEQUENCE::getCaptureWaveformPatMemAddr (const StringS &waveformName, int &waveformRptCount)
{
    waveformRptCount = 1; // defaults to repeat count of 1
    EV_String errorStr;
    errorStr.sprintf ("Internal error: Trying to get acquire address for waveform '%s' in send sequence '%s'!", (const char *)(waveformName), getName ());
    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return -1;
}

// ---------------------------------------------------------------------------

// void HSIO_SEND_SEQUENCE::debugDump (FILE* fp = stderr, int indent = 0) const;

// ---------------------------------------------------------------------------

int HSIO_SEND_SEQUENCE::getSeqMemSize () const
{
    return (_pinSequences[0] -> getNumPinSequenceEntries());
} // HSIO_SEND_SEQUENCE::getSeqMemSize ()

// ---------------------------------------------------------------------------

bool HSIO_SEND_SEQUENCE::createPgidToPinSeqIndex (const utl_IPinML &iPins)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::createPgidToPinSeqIndex ()");
    bool status = true;
    int resource = NO_MORE_RESOURCES;
    int idx = 0;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_SEND_SEQUENCE::createPgidToPinSeqIndex () - Number of pins = %d", iPins.GetNumPins());
    HsioIterator iter_TX4 (iPins, HsioIterator::hsio_resource_grp_4_tx, UTL::NO_SITES);
    while ((resource = iter_TX4.Next ()) != NO_MORE_RESOURCES) {
        const utl_PinSRec *pinRec = iter_TX4.GetPinSRec();
        int pgid = pinRec -> GetPgid();
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_SEND_SEQUENCE::createPgidToPinSeqIndex () - Pgid = %d, PinName = %s, SeqIndexVal = %d", pgid, (const char *)(pinRec->GetPinName()), idx);
        // Create the a pin sequence for this unique pin
        HSIO_SEND_PIN_SEQUENCE *pinSequence = NULL;
        pinSequence = new HSIO_SEND_PIN_SEQUENCE (idx, this);
        if (pinSequence == NULL) {
            status = false;
            EV_String errorStr;
            errorStr.sprintf ("Internal error: Failed to create the pin sequence object for sequence '%s'. Possible cause is running out of virtual memory.", getName ());
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (status);
        } // if (pinSequence == NULL)
        _pinSequences.push_back (pinSequence);
        // Add this pgid to the map
        _pgidToPinSeqIndex [pgid] = idx;
        idx++;
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_SEND_SEQUENCE::createPgidToPinSeqIndex () pin sequence object = 0x%08x", pinSequence);
    } // while ((resource = iter_RX4.Next ()) != -1)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::createPgidToPinSeqIndex () - status = %d", status);
    return (status);
} // HSIO_SEND_SEQUENCE::createPgidToPinSeqIndex()

// ---------------------------------------------------------------------------

int HSIO_SEND_SEQUENCE::getPinSequenceIndex (const int &Pgid)
{
    int seqIndex = -1;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::getPinSequenceIndex () - Pgid = %d", Pgid);
    std::map <int, int>::iterator psiter = _pgidToPinSeqIndex.find (Pgid);
    if (psiter == _pgidToPinSeqIndex.end()) {
        EV_String errorStr;
        errorStr.sprintf ("Internal error in sequence '%s'. Unable to get the pin sequence index.", getName ());
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    } // if (psiter != _pgidToPinSeqIndex.end())
    else {
        seqIndex = (*psiter).second;
    } // else
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::getPinSequenceIndex () - seqIndex = %d", seqIndex);
    return (seqIndex);
} // HSIO_SEND_SEQUENCE::getPinSequenceIndex()

// ---------------------------------------------------------------------------

bool HSIO_SEND_SEQUENCE::checkSequenceEntries ()
{
    bool status = true;
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::checkSequenceEntries ()");
    // 1. Number of entries needs to match across all pins
    // 2. Type of entries needs to match across all pins (Size, Rpt, .. Attributes, exclusing _pinMatchWordIndex, _seqMatchWordIndex)
    // 3.
    UTL_SERDES_SEQUENCE *serdesSequencePtr = getSerdesSequence (false);
    const UTL::PinML &sequencePins = serdesSequencePtr -> GetPins ();
    utl_IPinML iPins = UTL_GetInternalPinML (sequencePins);
    iPins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
    HSIO_SEND_PIN_SEQUENCE *firstPinSeq = NULL;
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop_TX4(iPins, HsioIterator::hsio_resource_grp_4_tx, UTL::NO_SITES); // fmt04, four writes per HSIO Lapis
    while (((resource = Loop_TX4.Next()) != NO_MORE_RESOURCES) && (status == true)) {
        const utl_PinSRec *pinRec = Loop_TX4.GetPinSRec();
        int pgid = pinRec -> GetPgid();
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_SEND_SEQUENCE::checkSequenceEntries () - Pgid = %d", pgid);
        HSIO_SEND_PIN_SEQUENCE *pinSequence = getPinSequence(pgid);
        if (firstPinSeq == NULL) {
            firstPinSeq = pinSequence;
        } else {
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_SEND_PIN_SEQUENCE::checkSequenceEntries() - Pin Sequence -> 0x%08x vs. Pin Sequence -> 0x%08x", firstPinSeq, pinSequence);
            status &= firstPinSeq -> compare(*pinSequence);
            if (status == true) {
                // set up to compare this last pin sequence with the next pin sequence
                firstPinSeq = pinSequence;
            }
        } // if (firstPinSeq == NULL)
    } // while (((resource = Loop_TX4.Next()) != -1) ...
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::checkSequenceEntries () - status = %d", status);
    return (status);
} // HSIO_SEND_SEQUENCE::checkSequenceEntries()

// ---------------------------------------------------------------------------

HSIO_SEND_PIN_SEQUENCE *HSIO_SEND_SEQUENCE::getPinSequence (int &Pgid)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::getPinSequence () - Pgid = %d", Pgid);
    int seqIndex = getPinSequenceIndex (Pgid);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::getPinSequence () - Pin Sequence -> 0x%08x, Pin Sequence Index = %d", _pinSequences[seqIndex], seqIndex);
    return (_pinSequences[seqIndex]);
}

// ---------------------------------------------------------------------------

bool HSIO_SEND_SEQUENCE::waitForSequence (const StringS &sequenceName, TMResultM &result)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::waitForSequence ()");
    bool status = true;
    UTL::PinML pins = getPins ();
    utl_IPinML iPins = UTL_GetInternalPinML (pins);
    iPins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));

    SequencerWaitStruct waitSettings;
    waitSettings.timeout = TimeoutPropertyPtr -> GetCache();
    // Wait for the sequence to end or a timeout.
    status = HsioUtilities::sequenceWaitUntilTxDone (iPins, waitSettings, result);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::waitForSequence () - status = %d", status);
    return (status);
}
// ---------------------------------------------------------------------------

bool HSIO_SEND_SEQUENCE::waitForWaveform (const StringS &waveformName, TMResultM &result)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::waitForWaveform () - waveformName - %s", (const char *)(waveformName));
    bool status = true;
    UTL::PinML pins = getPins ();
    utl_IPinML iPins = UTL_GetInternalPinML (pins);
    iPins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));

    HSIO_WAVEFORM *locateWFPtr = hsioWMPtr -> findWaveform (waveformName);
    if (locateWFPtr == NULL) {
        EV_String errorStr;
        errorStr.sprintf ("Internal error detected in sequence '%s'. waveform '%s' not found.", getName (), (const char *)(waveformName));
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    } // if (locateWFPtr == NULL)

    // Go through each pin sequence and each pin sequence pin entry to find the first occurrence
    //   of the waveform.
    int numPinSequences = _pinSequences.size();
    int waveformEntryLocation = 0;
    int pinSequenceIdx = 0;
    while ((pinSequenceIdx < numPinSequences) && (waveformEntryLocation == 0)) {
        HSIO_SEND_PIN_SEQUENCE *pinSequence = _pinSequences [pinSequenceIdx];
        int entryCount = 1; // Start with the first entry
        // Go through the pin entry list and find the FIRST OCCURRENCE of the waveform name
        HSIO_SEND_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
        for (HSIO_SEND_PIN_ENTRY_LIST::iterator pinEntryIter ((pinEntryList).begin()); pinEntryIter != (pinEntryList).end(); ++pinEntryIter, entryCount++) {
            HSIO_SEND_PIN_ENTRY *sendPinEntry = *pinEntryIter;
            if (sendPinEntry != NULL) {
                HSIO_WAVEFORM *currentWFPtr = hsioWMPtr -> findWaveform (sendPinEntry->_waveformPtr->GetName());
                if ((currentWFPtr != NULL) && (currentWFPtr == locateWFPtr)) {
                    // We found the waveform we are interested in.  Keep the entry location where
                    //  we found it.
                    waveformEntryLocation = entryCount;
                    break; // out of the Pin entry list loop
                } // if ((currentWFPtr != NULL) && (currentWFPtr == locateWFPtr))
            } // if (sendPinEntry != NULL)
        } // for (HSIO_SEND_PIN_ENTRY_LIST::iterator pinEntryIter ...
        pinSequenceIdx++;
    } // for (int i = 0; i < numPinSequences; i++)

    if (waveformEntryLocation == 0) {
        // We didn't find the waveform.
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error in HSIO_SEND_SEQUENCE::waitForWaveform () - Unable to locate waveform");
        EV_String errorStr;
        errorStr.sprintf ("Internal error: Unable to locate waveform '%s' in sequence '%s'.", (const char *)(locateWFPtr -> getName()), getName ());
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString ());
        return (false);
    }
    // Fill in the settings for only the entry that the waveform is on.  Only the first Pin
    //   Sequence has the settings.
    HSIO_SEND_PIN_SEQUENCE *pinSequence = _pinSequences [0];
    HSIO_SEND_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
    SequencerWaitStruct waitSettings;
    waitSettings.track   = false;
    waitSettings.sync    = false;
    waitSettings.acquire = false;
    waitSettings.match = false;
    waitSettings.segAddr = getSeqMemAddr() + waveformEntryLocation - 1;
    waitSettings.timeout = TimeoutPropertyPtr -> GetCache();

    // Wait for the sequence to end or a timeout.
    status = HsioUtilities::waveformWaitUntilTxDone (iPins, waitSettings, result);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::waitForWaveform () - status = %d", status);
    return (status);
}

// ---------------------------------------------------------------------------

bool HSIO_SEND_SEQUENCE::orderSdramResources ()
{
    bool status = true;
    int numPinSequences = _pinSequences.size();
    int numPinEntries = _pinSequences [0] -> getNumPinSequenceEntries();

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::orderSdramResources () - numPinSequences = %d, numPinEntries = %d", numPinSequences, numPinEntries);

    int patMemSize = 0;
    for (int pinIdx = 0; pinIdx < numPinEntries; pinIdx++) {
        int symbolSpaceSize = 0;
        for (int seqIdx = 0; seqIdx < numPinSequences; seqIdx++) {
            HSIO_SEND_PIN_SEQUENCE *pinSequence = _pinSequences[seqIdx];
            HSIO_SEND_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
            HSIO_SEND_PIN_ENTRY *pinEntry = pinEntryList[pinIdx];

            if (pinEntry->_dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) {
                pinEntry->_patMemOffset = patMemSize;
                int mem_repeat_size_count = pinEntry->_repeatCount;
                if (mem_repeat_size_count == 0) { // For infinite rpt, count the memory repeat size as 1
                    mem_repeat_size_count = 1;
                } // if (mem_repeat_size_count == 0)
                symbolSpaceSize = (pinEntry->_symbolCount >> 1) * mem_repeat_size_count;
            }
        }
        patMemSize += symbolSpaceSize;
    } // for (int i = 0; i < numPinSequences; i++)

    setPatMemSize(patMemSize); // set memory usage

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::orderSdramResources () - status = %d", status);
    return (status);
} // HSIO_SEND_SEQUENCE::assignOrderSdramResources()

#define TX_ENTRY_DATA_SOURCE_UNIQUE -1
bool HSIO_SEND_SEQUENCE::setSequenceDataSourceSelects ()
{
    bool status = true;
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::setSequenceDataSourceSelects ()");
    // We need to go through the list of entries in the Sequence and collect the data sources for each entry.
    //   If a sequence entry of data sources is unique from another's we will store each collection as a single
    //   data source selection.  There can only be up to 16 unique data source collections in a sequence.
    int numPinSequences = _pinSequences.size();
    int numSequenceEntries = _pinSequences [0] -> getNumPinSequenceEntries();
    _numDataSourceSelects = 0;
    int *dataSourceCollection;
    bool dataSourceCollectionFound = true;
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_SEQUENCE::setSequenceDataSourceSelects () - numPinSequences = %d, numSequenceEntries = %d",
               numPinSequences, numSequenceEntries);
    // Go through each sequence entry
    for (int currentSequenceEntryIdx = 0; currentSequenceEntryIdx < numSequenceEntries; currentSequenceEntryIdx++) {
        if (dataSourceCollectionFound == true) {
            dataSourceCollection = new int[numPinSequences];
            dataSourceCollectionFound = false;
        }
        memset((void *) dataSourceCollection, -1, sizeof(numPinSequences));
        // Collect the Data Sources for this entry
        getEntryDataSource (currentSequenceEntryIdx, dataSourceCollection);
        int dataSourceIndex = isEntryDataSourceUnique (dataSourceCollection);
        if (dataSourceIndex == TX_ENTRY_DATA_SOURCE_UNIQUE) {
            // Store away this collection of Data Sources in the data source table for later use.
            if (_numDataSourceSelects < MAX_NUM_SEQUENCE_TX_DATA_SOURCE) {
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_SEQUENCE::setSequenceDataSourceSelects () - we found a unique collection of data sources.  Now add it to the Array");
                // Copy the dataSourceCollection to the _seqDataSourceTable
                _seqDataSourceTable[_numDataSourceSelects] = dataSourceCollection;
                dataSourceIndex = _numDataSourceSelects;
               _numDataSourceSelects++;
                dataSourceCollectionFound = true;
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_SEQUENCE::setSequenceDataSourceSelects () - data source collection found at entry %d", (currentSequenceEntryIdx + 1));
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_SEND_SEQUENCE::setSequenceDataSourceSelects () - total number of data source collections %d", _numDataSourceSelects);
            } // if if (_numDataSourceSelects < MAX_NUM_SEQUENCE_TX_DATA_SOURCE)
            else {
                // The number of data source collections has exceded the maximum number already collected
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      Error in HSIO_SEND_SEQUENCE::setSequenceDataSourceSelects () - to many Data sources found");
                EV_String errorStr;
                errorStr.sprintf ("Error detected in sequence '%s'. The defined sequence requires more Data Source changes ('%d') than allowed. Maximum unique Data Source changes per sequence allowed is %d.", getName (), _numDataSourceSelects, MAX_NUM_SEQUENCE_TX_DATA_SOURCE);
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                delete []dataSourceCollection;
                return (false);
            } // else
        }
        // Set the pin entry data source selection
        setEntryDataSourceSelect (currentSequenceEntryIdx, dataSourceIndex);
    } // for (int currentSequenceEntryIdx = 0; ...
    if (dataSourceCollectionFound == false) {
        delete []dataSourceCollection;
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::setSequenceDataSourceSelects () - status = %d", status);
    return (status);
} // HSIO_SEND_SEQUENCE::setSequenceDataSourceSelects()

// ---------------------------------------------------------------------------

bool HSIO_SEND_SEQUENCE::getEntryDataSource (int currentEntryIdx, int *dataSourceEntry)
{
    bool status = true;
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::getEntryDataSource () - currentEntryIdx = %d, *dataSourceEntry = 0x08%x", currentEntryIdx, dataSourceEntry);
    int numPinSequences = _pinSequences.size();
    for (int i = 0; i < numPinSequences; i++) {
        HSIO_SEND_PIN_SEQUENCE *pinSequence = _pinSequences[i];
        // Get the Data Source entry that we are interested in
        HSIO_SEND_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
        HSIO_SEND_PIN_ENTRY *pinEntry = pinEntryList[currentEntryIdx];
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_SEND_SEQUENCE::getEntryDataSource () - pinEntry -> dataSource = %d ", pinEntry -> _dataSource);
        *(dataSourceEntry + i) = (int)pinEntry -> _dataSource;
    } // for (int i = 0; i < numPinSequences; i++)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::getEntryDataSource () - status = %d", status);
    return (status);
} // HSIO_SEND_SEQUENCE::getEntryDataSource()

// ---------------------------------------------------------------------------

int HSIO_SEND_SEQUENCE::isEntryDataSourceUnique (int *dataSourceEntry)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::isEntryDataSourceUnique () - dataSourceEntry = 0x08%x", dataSourceEntry);
    int numPinSequences = _pinSequences.size();
    // Go through the table of unique data sources
    for (int dataSourceTableIndex = 0; dataSourceTableIndex < _numDataSourceSelects; dataSourceTableIndex++) {
        int *_seqDataSourceTableEntry = _seqDataSourceTable[dataSourceTableIndex];
        bool dataSourceEntryFound = true;
        int pinIdx = 0;
        // Go through each data source in the entry to match the data source entry passed in.
        while ((dataSourceEntryFound == true) && (pinIdx < numPinSequences)) {
            if (*(_seqDataSourceTableEntry + pinIdx) != *(dataSourceEntry + pinIdx)) {
                // So far it's unique
                dataSourceEntryFound = false;
            } // if (*(_seqDataSourceTableEntry + pinIdx) ...
            pinIdx++;
        } // while ((dataSourceEntryFound == true) && (pinIdx < numPinSequences))
        if (dataSourceEntryFound == true) {
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::isEntryDataSourceUnique () - return '%d'", dataSourceTableIndex);
            return (dataSourceTableIndex);
        } // if (dataSourceEntryFound == true)
    } // for (int dataSourceTableIndex = 0;  ...
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::isEntryDataSourceUnique () - return 'TX_ENTRY_DATA_SOURCE_UNIQUE'");
    return (TX_ENTRY_DATA_SOURCE_UNIQUE);
} // HSIO_SEND_SEQUENCE::isEntryDataSourceUnique()

// ---------------------------------------------------------------------------

bool HSIO_SEND_SEQUENCE::setEntryDataSourceSelect (int currentEntryIdx, int dataSourceSelect)
{
    bool status = true;
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEND_SEQUENCE::setEntryDataSourceSelect () - currentEntryIdx = %d, dataSourceSelect = %d", currentEntryIdx, dataSourceSelect);
    int numPinSequences = _pinSequences.size();
    for (int i = 0; i < numPinSequences; i++) {
        HSIO_SEND_PIN_SEQUENCE *pinSequence = _pinSequences[i];
        // Get the Data Source entry that we are interested in
        HSIO_SEND_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
        HSIO_SEND_PIN_ENTRY *pinEntry = pinEntryList[currentEntryIdx];
        pinEntry -> _segmentDataSourceIndex = dataSourceSelect;
    } // for (int i = 0; i < numPinSequences; i++)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEND_SEQUENCE::setEntryDataSourceSelect () - status = %d", status);
    return (status);
} // HSIO_SEND_SEQUENCE::getEntryDataSource()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSIO_CAPTURE_PIN_ENTRY::HSIO_CAPTURE_PIN_ENTRY (bool track, bool sync, bool acquire, bool useSubRate, int matchWordIndex, unsigned int symbolCount, int repeatCount) :
    _waveformPtr (NULL),
    _track(track),
    _eyeMask(false),
    _sync(sync),
    _acquire(acquire),
    _useSubRate(useSubRate),
    _pinMatchWordIndex(matchWordIndex),
    _seqMatchWordIndex(-1),
    _symbolCount(symbolCount),
    _repeatCount(repeatCount),
    _patMemOffset(0),
    _dataSource (HSIO_DATA_SOURCE_UNDEFINED)
{
    // Intentionally left blank
} // HSIO_CAPTURE_PIN_ENTRY::HSIO_CAPTURE_PIN_ENTRY ()

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_PIN_ENTRY::compare (const HSIO_CAPTURE_PIN_ENTRY &other, const char *sequenceName)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_PIN_ENTRY::compare() - sequenceName -> %s", sequenceName);
    bool status = true;
    // Check 2:  The entry settings needs to match excluding _seqMatchWordIndex
    if (_track != other._track) {
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_CAPTURE_PIN_ENTRY::compare() - Track -> %d vs. %d", _track, other._track);
        EV_String errorStr;
        // Additional information to display: waveletIndex, pin.name, other.pin.name
        errorStr.sprintf ("Error detected in sequence '%s'. Different tracking selection detected between sequence pins. The tracking selection must be same across all pins of the sequence.", sequenceName);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    }
    if (_sync != other._sync) {
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_CAPTURE_PIN_ENTRY::compare() - Sync -> %d vs. %d", _sync, other._sync);
        EV_String errorStr;
        // Additional information to display: waveletIndex, pin.name, other.pin.name
        errorStr.sprintf ("Error detected in sequence '%s'. Different sync setting selection detected between sequence pins. The sync setting selection must be same across all pins of the sequence.", sequenceName);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    }
    if (_acquire != other._acquire) {
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_CAPTURE_PIN_ENTRY::compare() - Acquire -> %d vs. %d", _acquire, other._acquire);
        EV_String errorStr;
        // Additional information to display: waveletIndex, pin.name, other.pin.name
        errorStr.sprintf ("Error detected in sequence '%s'. Different acquire setting selection detected between sequence pins. The acquire setting selection must be same across all pins of the sequence.", sequenceName);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    }
    if (_useSubRate != other._useSubRate) {
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_CAPTURE_PIN_ENTRY::compare() - Use Sub Rate -> %d vs. %d", _useSubRate, other._useSubRate);
        EV_String errorStr;
        // Additional information to display: waveletIndex, pin.name, other.pin.name
        errorStr.sprintf ("Error detected in sequence '%s'. Different sub-rate selection detected between sequence pins. The sub-rate selection must be same across all pins of the sequence.", sequenceName);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    }
    if (_symbolCount != other._symbolCount) {
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_CAPTURE_PIN_ENTRY::compare() - Symbol Count -> %d vs. %d", _symbolCount, other._symbolCount);
        EV_String errorStr;
        // Additional information to display: waveletIndex, pin.name, other.pin.name
        errorStr.sprintf ("Error detected in sequence '%s'. Different symbol count detected between sequence pins. The symbol count must be same across all pins of the sequence.", sequenceName);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    }
    if (_repeatCount != other._repeatCount) {
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_CAPTURE_PIN_ENTRY::compare() - Repeat Count -> %d vs. %d", _repeatCount, other._repeatCount);
        EV_String errorStr;
        // Additional information to display: waveletIndex, pin.name, other.pin.name
        errorStr.sprintf ("Error detected in sequence '%s'. Different repeat counts detected between sequence pins. The repeat counts must be same across all pins of the sequence.", sequenceName);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    }
    // Pin Match Word Index don't have to be the same, but when one pin has a match key they all need one.
    if ( ((_pinMatchWordIndex < 0) && (other._pinMatchWordIndex >= 0)) ||
         ((_pinMatchWordIndex >= 0) && (other._pinMatchWordIndex < 0)) ) {
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_CAPTURE_PIN_ENTRY::compare() - Match Word -> %d vs. %d", _pinMatchWordIndex, other._pinMatchWordIndex);
        EV_String errorStr;
        // Additional information to display: waveletIndex, pin.name, other.pin.name
        errorStr.sprintf ("Error detected in sequence '%s'. Different match selection detected between sequence pins. The match selection must be same across all pins of the sequence.", sequenceName);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_ENTRY::compare (...) = %d", status);
    return (status);
} // HSIO_CAPTURE_PIN_ENTRY::compare()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSIO_CAPTURE_PIN_SEQUENCE::HSIO_CAPTURE_PIN_SEQUENCE (int pinSequenceId, HSIO_CAPTURE_SEQUENCE *parent) :
    _pinSequenceId (pinSequenceId),
    _parent (parent),
    _capturePinEntries (),
    _numMatchWords (0),
    _prbsType (HSIO_PRBS_TYPE_NONE),
    _compAcqMode (HSIO_COMPACQ_MODE_TYPE_NONE),
    _patMemSize (0),
    _prbsSeed (-1),
    _toggleFirstBit (-1),
    _syncWordRegValue(0,0)
{
    for (int ii = 0; ii < 4; ii++) {
        _matchWordsLower[ii] = 0;
        _matchWordsUpper[ii] = 0;
        _matchWordMasksLower[ii] = 0;
        _matchWordMasksUpper[ii] = 0;
    } // for (int ii = 0; ...)
} // HSIO_CAPTURE_PIN_SEQUENCE::HSIO_CAPTURE_PIN_SEQUENCE ()

// ---------------------------------------------------------------------------

HSIO_CAPTURE_PIN_SEQUENCE::~HSIO_CAPTURE_PIN_SEQUENCE ()
{
    for (std::vector<HSIO_CAPTURE_PIN_ENTRY *>::iterator iter(_capturePinEntries.begin()); iter != _capturePinEntries.end(); ++iter) {
        HSIO_CAPTURE_PIN_ENTRY *pinEntry = *iter;
        if (pinEntry != NULL) {
            delete pinEntry;
            pinEntry = NULL;
        } // if (pinEntry != NULL)
    } // for (std::vector<HSIO_CAPTURE_PIN_Entry *>::iterator ...
    _capturePinEntries.clear ();
    _patMemSize = 0;
} // HSIO_CAPTURE_PIN_SEQUENCE::~HSIO_CAPTURE_PIN_SEQUENCE ()

// ---------------------------------------------------------------------------

int HSIO_CAPTURE_PIN_SEQUENCE::addMatchWord (const StringS &MatchWord)
{
    const char *matchWordStr = (const char *)MatchWord;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_PIN_SEQUENCE::addMatchWord (matchWordStr = %s)", EV_NS(matchWordStr));
    int length = strlen (matchWordStr);

    unsigned int matchWordLower = 0, matchWordUpper = 0, matchWordMaskLower = 0x000FFFFF, matchWordMaskUpper = 0x000FFFFF;
    std::bitset<20> key_lower_bitset, key_upper_bitset, key_mask_lower_bitset, key_mask_upper_bitset;
    key_mask_lower_bitset.set ();
    key_mask_upper_bitset.set ();

    int char_index = 0;
    for (int ii = 0; ii < length; ii++, char_index++) {
        char KeyChar = matchWordStr[length - ii - 1];
        bool set_bit = false, set_mask_bit = true, skip_bit = false;
        switch (KeyChar) {
            case '0': set_bit = false; set_mask_bit = false; skip_bit = false; break;
            case '1': set_bit = true;  set_mask_bit = false; skip_bit = false; break;
            case ' ': set_bit = false; set_mask_bit = false; skip_bit = true;  break;
            default:  set_bit = false; set_mask_bit = true;  skip_bit = false; break;
        } // switch (KeyChar)
        if (skip_bit == false) {
            if ((char_index >= 0) && (char_index < 20)) {
                key_lower_bitset.set (char_index, set_bit);
                key_mask_lower_bitset.set (char_index, set_mask_bit);
            } // if ((char_index >= 0) && ...)
            else if ((char_index >= 20) && (char_index < 40)) {
                key_upper_bitset.set ((char_index - 20), set_bit);
                key_mask_upper_bitset.set ((char_index - 20), set_mask_bit);
            } // else if ((char_index >= 21) && ...)
            else {
                // Key is larger than 40 character, we care about lower 40 characters only
                break; // out of for (int ii = 0; ...)
            } // else part of else if ((char_index >= 20) && ...)
        } // if (skip_bit == false)
        else {
            char_index--; // skip the white space character
        } // else part of if (skip_bit == false)
    } // for (int ii = 0; ...)
    // Update the return value from the corresponding bitset's
    matchWordLower = key_lower_bitset.to_ulong ();
    matchWordUpper = key_upper_bitset.to_ulong ();
    matchWordMaskLower = key_mask_lower_bitset.to_ulong () & 0x000FFFFF;
    matchWordMaskUpper = key_mask_upper_bitset.to_ulong () & 0x000FFFFF;
    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_CAPTURE_PIN_SEQUENCE::addMatchWord (...): matchWordUpper = 0x%08x, matchWordLower = 0x%08x, matchWordMaskUpper = 0x%08x, matchWordMaskLower = 0x%08x", matchWordUpper, matchWordLower, matchWordMaskUpper, matchWordMaskLower);

    for (int i = 0; i< _numMatchWords; i++) {
        if ((matchWordLower == _matchWordsLower[i]) && (matchWordUpper == _matchWordsUpper[i]) && (matchWordMaskLower == _matchWordMasksLower[i]) && (matchWordMaskUpper == _matchWordMasksUpper[i])) {
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_CAPTURE_PIN_SEQUENCE::addMatchWord (...): matched at index %d", i);
            return (i);
        } // if ((matchWordLower == _matchWordsLower[i]) && ...)
    } // for (int i = 0; ...)

    // no match found, check againt maximum limit
    if (_numMatchWords == 4) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_CAPTURE_PIN_SEQUENCE::addMatchWord (...): if (_numMatchWords == 4)");
        return (-1);
    } // if (_numMatchWords == 4)

    // add the new match word
    _matchWordsLower[_numMatchWords] = matchWordLower;
    _matchWordsUpper[_numMatchWords] = matchWordUpper;
    _matchWordMasksLower[_numMatchWords] = matchWordMaskLower;
    _matchWordMasksUpper[_numMatchWords] = matchWordMaskUpper;
    _numMatchWords++;

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::addMatchWord (...) = %d", (_numMatchWords - 1));
    return (_numMatchWords - 1);
} // HSIO_CAPTURE_PIN_SEQUENCE::addMatchWord ()

// ---------------------------------------------------------------------------

void HSIO_CAPTURE_PIN_SEQUENCE::setPrbsType (HSIO_PRBS_TYPE prbsType)
{
    _prbsType = prbsType;
} // HSIO_CAPTURE_PIN_SEQUENCE::setPrbsType ()

// ---------------------------------------------------------------------------

void HSIO_CAPTURE_PIN_SEQUENCE::setPrbsSeed (int prbsSeed)
{
    _prbsSeed = prbsSeed;
} // HSIO_CAPTURE_PIN_SEQUENCE::setPrbsSeed ()

// ---------------------------------------------------------------------------

void HSIO_CAPTURE_PIN_SEQUENCE::setToggleFirstBit (int toggleFirstBit)
{
    _toggleFirstBit = toggleFirstBit;
} // HSIO_CAPTURE_PIN_SEQUENCE::setToggleFirstBit ()


// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

void HSIO_CAPTURE_PIN_SEQUENCE::setCompAcqMode (HSIO_COMPACQ_MODE_TYPE compAcqMode)
{
    _compAcqMode = compAcqMode;
} // HSIO_CAPTURE_PIN_SEQUENCE::setCompAcqMode ()


// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_PIN_SEQUENCE::addPinEntry (const SerdesWaveletControlSettingsStruct &serdesWaveletSetting,
                                             UTL_WAVEFORM *genericWaveformPtr,
                                             int numSymbols,
                                             int wavelet_index,
                                             const utl_PinSRec *pinRecPtr)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_PIN_SEQUENCE::addPinEntry(): numSymbols = %d, wavelet_index = %d", numSymbols, wavelet_index);
    bool status = true;

    // Check 8 : Check MatchWord
    int matchWordIndex = -1;
    if (serdesWaveletSetting.MatchWord.Length () > 0) {
        matchWordIndex = addMatchWord (serdesWaveletSetting.MatchWord);
        if (matchWordIndex < 0) {
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_CAPTURE_PIN_SEQUENCE::addPinEntry: (matchWordIndex < 0)");
            EV_String errorStr;
            errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s', pin %s. Failed to add match word. There can be at most 4 unique match words per sequence per pin.", (wavelet_index + 1), genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)pinRecPtr -> GetPinName());
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        } // if (matchWordIndex < 0)
        if (serdesWaveletSetting.Sync) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s', pin %s. Instructions Match and Sync are not allowed at the same time.", (wavelet_index + 1), genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)pinRecPtr -> GetPinName());
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        } // if (serdesWaveletSetting.Sync)
    } // if (serdesWaveletSetting.MatchWord.Length () > 0)

    if (genericWaveformPtr -> GetType() == UTL_WAVEFORM_TYPE_SERDES_DATASET) {
        int repeatCount = serdesWaveletSetting.Repeat;
        if (repeatCount <= 0)
            repeatCount = 1;
        for (int i=0; i < repeatCount; i++) {
            // returns 0 if failed,
            int result = processSymbolInstr (serdesWaveletSetting, genericWaveformPtr, numSymbols, matchWordIndex, pinRecPtr );
            if ((result == 0) || (result == 1)) {
                // errors or no dataset instr, only generated one wavelet
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::addPinEntry");
                return true;
            } // if ((result == 0) || (result == 1))
        } // for (int i=0; i < repeatCount; i++)
    } // if (genericWaveformPtr -> GetType() == UTL_WAVEFORM_TYPE_SERDES_DATASET)
    else { // waveform
        // Create pin entry for the given wavelet
        HSIO_CAPTURE_PIN_ENTRY *capturePinEntry = NULL;
        capturePinEntry = new HSIO_CAPTURE_PIN_ENTRY (serdesWaveletSetting.Track, serdesWaveletSetting.Sync, serdesWaveletSetting.Acquire, (serdesWaveletSetting.Subrate != 1), matchWordIndex, numSymbols, serdesWaveletSetting.Repeat);
        if (capturePinEntry == NULL) {
            EV_String errorStr;
            errorStr.sprintf ("Internal error: Failed to create capture pin sequence entry for sequence '%s'. Possible cause is running out of virtual memory.", _parent -> getName ());
            UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        } // if (capturePinEntry == NULL)
        // Add the pin entry to the pin Sequence
        _capturePinEntries.push_back (capturePinEntry);
        capturePinEntry->_srcMemOffset = 0;
        capturePinEntry->_eyeMask = serdesWaveletSetting.EyeMask;
        capturePinEntry->_symbolCount = numSymbols;
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_PIN_SEQUENCE::addPinEntry () pin entry object = 0x%08x", capturePinEntry);
        setPinEntry( serdesWaveletSetting, genericWaveformPtr, capturePinEntry, pinRecPtr);
    }  // else  (genericWaveformPtr -> GetType() == UTL_WAVEFORM_TYPE_SERDES_DATASET)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::addPinEntry");
    return status;
}  // HSIO_CAPTURE_PIN_SEQUENCE::addPinEntry()

int HSIO_CAPTURE_PIN_SEQUENCE::processSymbolInstr(const SerdesWaveletControlSettingsStruct &serdesWaveletSetting,
                                        UTL_WAVEFORM *genericWaveformPtr,
                                        int numSymbols,
                                        int matchIndex,
                                        const utl_PinSRec *pinRecPtr )
{

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_PIN_SEQUENCE::processSymbolInstr(): numSymbols = %d, matchIndex = %d", numSymbols, matchIndex);
    // Create pin entry for the given wavelet
    HSIO_CAPTURE_PIN_ENTRY *capturePinEntry = NULL;

    SerdesWaveletControlSettingsStruct currSettings = serdesWaveletSetting;
    SerdesWaveletControlSettingsStruct nextSettings;
    UTL_SERDES_DATASET *serdesDatasetPtr = dynamic_cast <UTL_SERDES_DATASET *> (genericWaveformPtr);

    StringS1D symbolInstruct = serdesDatasetPtr->GetSymbolInstruction();
    int waveletSrcMemOffset = 0;
    int instrCount = symbolInstruct.GetSize();
    currSettings.LoopNumber = 0;        // LOOP token not encountered, LOOP ##
    currSettings.SymbolAddress = -1;     // Symbol address token not encountered 'xxx:'
    currSettings.EndLoop = 0;            // ENDLOOP token not encoutered
    currSettings.Repeat = 1;
    currSettings.ActiveMatchIndex = matchIndex;
    int currentSymbolBufferIndex = 0;
    int numWaveletSymbols = -1;
    int waveletCount = 0;
    int loopCount = 0;
    bool syncON = false;
    bool matchON = false;
    int matchID = -1;
    StringS instrString("");
    DATASET_INSTR_MODE instrMode = INSTR_MODE_UNDEFINED;

    nextSettings = currSettings;
    //loop to process sub-segments.
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::processSymbolInstr() - processing %d Dataset instructions", instrCount);
    for (int ii = 0; ii <= instrCount; ii++) {
        int numTokensDetected = 0;

        if (ii < instrCount) {
            nextSettings.Repeat = 1;
            instrString = symbolInstruct[ii];
//            printf ("DS String %d: %s\n", ii, (const char *)instrString );
            if ( (numTokensDetected = ParseSerdesSegmentControlInstruction (symbolInstruct[ii], nextSettings, UTL_SERDES_DATASET_INSTRUCTION, true)) == -1) {
                numWaveletSymbols++; // blank instruction string ... interpret as no action for instruction
                continue;
            }
            else if (numTokensDetected == 0) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> syntax error.", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }

            if (nextSettings.OutOfBandDetected || nextSettings.JitterDetected ) {
                // These parameters are only for RX waveforms.
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> RX dataset does not support OOB or JITTER.", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return 0;
            }

            if (nextSettings.ActiveMatchIndex >= 0 && nextSettings.Sync) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> MATCH ON and SYNC ON are not allowed at the same time for one segment.", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return 0;
            }
        }

        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::processSymbolInstr() - processing Dataset instruction at %d: '%s'", ii, (const char *)(instrString));
        if (nextSettings.ActiveMatchIndex != -1) {
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::processSymbolInstr() - ActiveMatchIndex = %d", (int)nextSettings.ActiveMatchIndex);
            UTL_SERDES_SEQUENCE *serdesSequencePtr = _parent->getSerdesSequence();
            UTL_SERDES_SEQUENCE::MatchWordDefs *matchWordDefPtr = NULL;
            int iMatchCount = 0;
            for ( int i=0; i<4; i++ ) {
                if (nextSettings.MatchIndex[i]) {
                    if (iMatchCount > 0)  {// at least one Match word already defined
                        EV_String errorStr;
                        errorStr.sprintf ("More than one Match Word defined while validating MATCH# in user waveform instruction '%s' for waveform '%s' of sequence '%s'.",
                                        (const char *)instrString, genericWaveformPtr -> GetName (), _parent -> getName ());
                        UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return (false);
                    }
                   matchWordDefPtr = serdesSequencePtr->FindMatchWordDef (serdesDatasetPtr->GetPins()[0], i+1);
                    if (matchWordDefPtr == NULL) {
                        EV_String errorStr;
                        errorStr.sprintf ("Missing match word definition 'MATCH%d' for waveform pins. Note: Use SERDES.AddMatchWord () to define match words. Error detected while validating MATCH# in user waveform instruction '%s' for waveform '%s' of sequence '%s'.",
                              i+1, (const char *)instrString, genericWaveformPtr -> GetName (), _parent -> getName ());
                        UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return (false);
                    }
                    iMatchCount++;
                }
            }

            matchWordDefPtr = serdesSequencePtr->FindMatchWordDef ( serdesDatasetPtr->GetPins() [0], (nextSettings.ActiveMatchIndex) + 1);
            if (matchWordDefPtr != NULL) {
                nextSettings.MatchWord = matchWordDefPtr->MatchWord;
                addMatchWord (nextSettings.MatchWord);
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::processSymbolInstr() - MatchWord = %s", (const char *)(nextSettings.MatchWord));
                if (serdesWaveletSetting.Sync) {
                    EV_String errorStr;
                    errorStr.sprintf ("Error detected in waveform '%s' of sequence '%s', pin %s. Instructions Match and Sync are not allowed at the same time.",
                                    genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)pinRecPtr -> GetPinName());
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // if (serdesWaveletSetting.Sync)
            } // if (serdesWaveletSetting.MatchWord.Length () > 0)        }
        }

        // Check for SYNC ON/OFF pairs
        if (nextSettings.SyncDetected) {
            nextSettings.SyncDetected = false;
            if (nextSettings.Sync) {
                if (syncON) {
                    EV_String errorStr;
                    errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> multiple SYNC ON", _parent -> getName (), (const char *)instrString);
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return 0;
                }
            }
            else {
                if (syncON)
                    syncON = false;
                else {
                    EV_String errorStr;
                    errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> SYNC OFF with no SYNC ON", _parent -> getName (), (const char *)instrString);
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return 0;
                }
            }
        }

        // Check for MATCH# ON/OFF pairs

        if (nextSettings.MatchDetected)  {
            nextSettings.MatchDetected = false;
            // MATCH# OFF detected
            if (nextSettings.ActiveMatchIndex == -1 && matchON) // MATCH# ON ... MATCH# OFF
                matchON = false;
            else if (nextSettings.ActiveMatchIndex >= 0 && matchON) { // MATCH# ON ... MATCH# ON ... error
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> multiple MATCH# ON ", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return 0;
            }
            else if (nextSettings.ActiveMatchIndex == -1 && matchON == false){
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> multiple MATCH# OFF with no MATCH# ON ", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return 0;
            }
        }

        // Encountered LOOP instr
        if (nextSettings.LoopNumber != 0) {
            if (loopCount > 0 ) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> multiple LOOPs with no ENDLOOP.", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return 0;
            }
        }
        // Encountered ENDLOOP instr
        if (nextSettings.EndLoop) {
            // Test to see if any other instr on the same line... if so, error condition ... a label is OK
            if( (nextSettings.SymbolAddress != -1 && numTokensDetected > 2) || (nextSettings.SymbolAddress == -1 && numTokensDetected > 1)) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> ENDLOOP can not have other instructions", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }

            if (loopCount == 0) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> ENDLOOP with no LOOP.", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }
            else {
                currSettings.Repeat = loopCount;
                nextSettings.LoopNumber = 0;
                loopCount = 0;
            }
        }
        // Encountered a lable, i.e.  64:
        if (nextSettings.SymbolAddress >= 0 ) {
            if (instrMode == INSTR_MODE_UNDEFINED)
                instrMode = INSTR_MODE_ADDR;
            else if (instrMode == INSTR_MODE_SINGLE) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> can not have mix of labeled instructions and non-labeled instructions", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }

            if (nextSettings.SymbolAddress < currentSymbolBufferIndex) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: symbol address %d out of order.", _parent -> getName (), nextSettings.SymbolAddress);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return 0;
            }
            numWaveletSymbols = nextSettings.SymbolAddress - currentSymbolBufferIndex;
            if (nextSettings.EndLoop)
                numWaveletSymbols++;     // ENDLOOP instr includes the symbol data where ENDLOOP is
            nextSettings.SymbolAddress = -1;
        }
        else if (ii == instrCount) {
            // reached end of instruction buffer
            numWaveletSymbols = numSymbols - currentSymbolBufferIndex;
            if (nextSettings.LoopNumber != 0) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> Dataset symbol instructions - LOOP with no ENDLOOP.", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return 0;
            }
        }
        else {
            if (instrMode == INSTR_MODE_UNDEFINED)
                instrMode = INSTR_MODE_SINGLE;
            else if (instrMode == INSTR_MODE_ADDR) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> can not have mix of labeled instructions and non-labeled instructions", _parent -> getName (), (const char *)instrString);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (0);
            }
            numWaveletSymbols = ii - currentSymbolBufferIndex;
            if (nextSettings.EndLoop)
                numWaveletSymbols++;     // ENDLOOP instr includes the symbol data where ENDLOOP is
        }

        if (currentSymbolBufferIndex > numSymbols) {
            EV_String errorStr;
            errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: indexing past end of symbol data table.", _parent -> getName ());
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return 0;
        }

        if (syncON && ii < instrCount) {
            EV_String errorStr;
            errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> instructions between SYNC ON/OFF not allowed.", _parent -> getName (), (const char *)instrString);
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return 0;
        }

        // flag that SYNC ON was dectected
        nextSettings.SyncDetected = false;
        if (nextSettings.Sync)
            syncON = true;

        if (matchON && ii < instrCount) {
            EV_String errorStr;
            errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> instructions between MATCH# ON/OFF not allowed.", _parent -> getName (), (const char *)instrString);
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return 0;
        }

        // flag that MATCH ON was dectected
        if (nextSettings.ActiveMatchIndex >= 0)
            matchON = true;
        else
            matchON = false;

        if (loopCount > 0) {
            EV_String errorStr;
            errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> LOOP with no ENDLOOP.", _parent -> getName (), (const char *)instrString);
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return 0;
        }

        // flag that LOOP count detected
        nextSettings.EndLoop = 0;
        if (nextSettings.LoopNumber > 0) {
            loopCount = nextSettings.LoopNumber;
            nextSettings.LoopNumber = 0;
        }

        if (ii == 0) {
            currSettings = nextSettings;
        }
        if (numWaveletSymbols > 1) {
            if (numWaveletSymbols < 16 || (numWaveletSymbols % 4) != 0) {
                EV_String errorStr;
                errorStr.sprintf ("For sequence %s, Dataset Symbol Instr: %s >> number of symbols (%d) less than 16 or not modulo 4.", _parent -> getName (), (const char *)instrString, numWaveletSymbols);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return 0;
            }

            if (numWaveletSymbols == numSymbols) {
                // This means Dataset Instr buffer was empty or only one single wavelet was generated.
                // In that case, we want to exit.  By returning a "1", we are telling addPinEntry that
                // the Dataset waveform does not contain Dataset Instr or that the Dataset Instr only generated
                // ONE wavelet..which means that if the Repeat is more than one, we need to set it.
                currSettings.Repeat = serdesWaveletSetting.Repeat;
            }

            currentSymbolBufferIndex += numWaveletSymbols;
            currSettings.SymbolCount = numWaveletSymbols;
            capturePinEntry = new HSIO_CAPTURE_PIN_ENTRY (currSettings.Track, currSettings.Sync, currSettings.Acquire, (currSettings.Subrate != 1),
                            currSettings.ActiveMatchIndex, numWaveletSymbols, currSettings.Repeat);
            if (capturePinEntry == NULL) {
                EV_String errorStr;
                // Additional information to display: waveletIndex, pin.name
                errorStr.sprintf ("Internal error: Failed to create dataset send pin sequence entry for sequence '%s'. Possible cause is running out of virtual memory.", _parent -> getName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return 0;
            } // if (capturePinEntry == NULL)

            TR_DEBUG9 (EV_HSIO_DEBUG, BIT_1, 0, "\n Capture Dataset Instr: %s SymIndex: %d NumSymbols: %d Rep: %d Sub: %d Track: %d Sync: %d Match#: %d EyeMask: %d",
                                    (const char *)instrString,
                                    currentSymbolBufferIndex,
                                    currSettings.SymbolCount,
                                    currSettings.Repeat,
                                    currSettings.Subrate,
                                    currSettings.Track,
                                    currSettings.Sync,
                                    currSettings.ActiveMatchIndex,
                                    currSettings.EyeMask);


//            printf( "  Capture Dataset Instr: %s SymIndex: %d NumSymbols: %d Rep: %d Sub: %d Track: %d Sync: %d Match#: %d Eyemask: %d\n",
//                                    (const char *)instrString,
//                                    currentSymbolBufferIndex,
//                                    currSettings.SymbolCount,
//                                    currSettings.Repeat,
//                                    currSettings.Subrate,
//                                    currSettings.Track,
//                                    currSettings.Sync,
//                                    currSettings.ActiveMatchIndex,
//                                    currSettings.EyeMask);

            _capturePinEntries.push_back (capturePinEntry);
            capturePinEntry->_srcMemOffset = waveletSrcMemOffset;
            capturePinEntry->_eyeMask = currSettings.EyeMask;
            waveletSrcMemOffset += numWaveletSymbols >> 1;
            setPinEntry( currSettings, genericWaveformPtr, capturePinEntry, pinRecPtr);
            currSettings = nextSettings;
            if (numWaveletSymbols == numSymbols) {
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::processSymbolInstr");
                return (waveletCount);
            }
            numWaveletSymbols = 0;
        }
    }
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::processSymbolInstr");
    return waveletCount;
} // HSIO_CAPTURE_PIN_SEQUENCE::processSymbolInstr()

bool HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry(const SerdesWaveletControlSettingsStruct &serdesWaveletSetting,
                                            UTL_WAVEFORM *genericWaveformPtr,
                                            HSIO_CAPTURE_PIN_ENTRY *capturePinEntry,
                                            const utl_PinSRec *pinRecPtr )
    {
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry");
    bool status = false;

    // Check 9 : Acquire waveform names need to be unique per sequence
    if (serdesWaveletSetting.Acquire == true) {
        // Ask the _parent to see if the waveform is being used in a different Sequence entry.
//        int currentEntry = _capturePinEntries.size ();
//        if (_parent -> isAcquireWaveformPresent (currentEntry, genericWaveformPtr) == true) {
//            EV_String errorStr;
//            errorStr.sprintf ("Error detected in waveform '%s' of sequence '%s', pin %s. Multiple use of same waveform with Acquire setting is not allowed in sequence. Expected unique waveform name with Acquire setting.", genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)pinRecPtr -> GetPinName());
//            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
//            return (false);
//        } // if (_parent -> isAcquireWaveformPresent (currentEntry, serdesWaveformPtr) == true)
    } // if (serdesWaveletSetting.Acquire)

    // Add the waveform to the pin entry
    capturePinEntry -> _waveformPtr = genericWaveformPtr;
    capturePinEntry -> _compare = serdesWaveletSetting.Compare;
    if (serdesWaveletSetting.Mask == true) {
        // There is nothing more to do with this entry. Default the source to all zero.
        //   Previously we were setting the source to 7 which is a reserved value.
        capturePinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_ALL_ZERO;
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) = %d.  This is a Mask segment.  Default data source to ALL ZERO", status);
    } // if (serdesWaveletSetting.Mask == true)

    // Get the data source entry.
    if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_NONE) {
        // There is no built in source specified.  The source now has to come from SRAM or BRAM.
        HSIO_EXTERNAL_RAM_TYPE currentRamType = HSIO_EXTERNAL_RAM_TYPE_NONE;
        if (genericWaveformPtr -> GetType() == UTL_WAVEFORM_TYPE_SERDES_DATASET) {
            UTL_SERDES_DATASET *serdesDatasetPtr = dynamic_cast <UTL_SERDES_DATASET *> (genericWaveformPtr);
            const char *location = (const char *)serdesDatasetPtr -> GetLocation();
            if (strcasecmp (location, "SRAM") == 0) {
                // Data source is Block Memory.
                capturePinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_BRAM;
                currentRamType = HSIO_EXTERNAL_RAM_TYPE_BRAM;
            } // if (strcasecmp (location, "SRAM") == 0)
            else if (strcasecmp (location, "DRAM") == 0) {
                // Data source is Deep Memory even is the location is empty
                capturePinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_SDRAM;
                currentRamType = HSIO_EXTERNAL_RAM_TYPE_SDRAM;
            } // else if (strcasecmp (location, "DRAM") == 0)
        } // if (genericWaveformPtr -> GetType() == UTL_WAVEFORM_TYPE_SERDES_DATASET)
        else {
            if (serdesWaveletSetting.Acquire == true) {
                // The only data source for the other waveform is SRAM and Compare is not an option
                capturePinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_SDRAM;
                currentRamType = HSIO_EXTERNAL_RAM_TYPE_SDRAM;
            } // if (serdesWaveletSetting.Acquire == true)
        } // else
        if ((currentRamType == HSIO_EXTERNAL_RAM_TYPE_SDRAM) && ( serdesWaveletSetting.EyeMask == true)) {
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry () - Can not set EYEMASK using DRAM as Location in sequence '%s'. The Location must be SRAM or use a BuiltIn pattern.", _parent -> getName());
            EV_String errorStr;
            errorStr.sprintf ("Error detected in sequence '%s'. Can not set EYEMASK using DRAM as Location.  The Location must be SRAM or use a BuiltIn pattern.", _parent -> getName ());
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
            return (status);
        }
        // Check to make sure we are not mixing SRAM and DRAM in the sequence for Acquire
        if (serdesWaveletSetting.Acquire == true) {
            HSIO_EXTERNAL_RAM_TYPE seqExtRamType = _parent -> getExternalRamType ();
            if (seqExtRamType == HSIO_EXTERNAL_RAM_TYPE_NONE) {
                _parent -> setExternalRamType (currentRamType);
            } // if (seqExtRamType == HSIO_EXTERNAL_RAM_TYPE_NONE)
            else {
                if (seqExtRamType != currentRamType) {
                    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry () - Mix of External RAM usage detected in sequence '%s'.  The usage of RAM must be the same for all pins of the sequence.", _parent -> getName());
                    EV_String errorStr;
                    // Additional information to display: waveletIndex, pin.name, other.pin.name
                    errorStr.sprintf ("Error detected in sequence '%s'. Mix of External RAM usage detected. The usage of External RAM must be the same for all pins using External RAM for the sequence.", _parent -> getName ());
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    status = false;
                    return (status);
                } // if (seqExtRamType != currentRamType)
            } // else
        } // if (serdesWaveletSetting.Acquire == true)
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry () - No built-in.  Data source is %d.", capturePinEntry -> _dataSource);
        if ((serdesWaveletSetting.Acquire == true) || (serdesWaveletSetting.Compare == true)) {
            if (capturePinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) {
                // Update the memory offset.
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry () - _patMemOffset -> %d", _patMemSize);
                // Set the memory offset for the current wavelet
                capturePinEntry -> _patMemOffset = _patMemSize;
                int mem_repeat_size_count = capturePinEntry -> _repeatCount;
                if (mem_repeat_size_count == 0) { // For infinite rpt, count the memory repeat size as 1
                    mem_repeat_size_count = 1;
                } // if (mem_repeat_size_count == 0)
                // Compute the total pattern memory requirement by adding current wavelet symbol counts.
                _patMemSize = (capturePinEntry -> _patMemOffset + ((capturePinEntry->_symbolCount >> 1) * mem_repeat_size_count));
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry () - Update pin _patMemSize to %d", _patMemSize);
                TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry () - numSymbols -> %d, repeatCount -> %d", capturePinEntry->_symbolCount, mem_repeat_size_count);
            } // if (capturePinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) ...
        } // if ( (serdesWaveletSetting.Acquire == true) || (serdesWaveletSetting.Compare == true) )
    } // if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_NONE)

    if ((serdesWaveletSetting.Acquire == true) || (serdesWaveletSetting.Compare == true)) {
        // Set the compare/acquire mode
        // Get the current compare/acquire mode.
        HSIO_COMPACQ_MODE_TYPE curAcqModeType = getCompAcqMode ();
        if (curAcqModeType == HSIO_COMPACQ_MODE_TYPE_NONE) {
            if (capturePinEntry -> _compare == true) {
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_PIN_SEQUENCE::addPinEntry () - Set CompareAcqMode to 'TYPE_COMPARE.'");
                setCompAcqMode (HSIO_COMPACQ_MODE_TYPE_COMPARE);
            } // if (capturePinEntry -> _compare == true)
            else {
                if (capturePinEntry -> _acquire == true) {
                    if (capturePinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) {
                        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_PIN_SEQUENCE::addPinEntry () - Set CompareAcqMode to 'TYPE_ACQUIRE_SDRAM.'");
                        setCompAcqMode (HSIO_COMPACQ_MODE_TYPE_ACQUIRE_SDRAM);
                    } // if (capturePinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM)
                    else if (capturePinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_BRAM) {
                        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_PIN_SEQUENCE::addPinEntry () - Set CompareAcqMode to 'TYPE_ACQUIRE_BRAM.'");
                        setCompAcqMode (HSIO_COMPACQ_MODE_TYPE_ACQUIRE_BRAM);
                    } // else if (capturePinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_BRAM)
                } // if (capturePinEntry -> _acquire == true)
            } // else
        } // if (curAcqModeType == HSIO_COMPACQ_MODE_TYPE_NONE)
        else {
            // Check for error conditions.  The compare/acquire mode is set once for the whole functional run.
            //bool acqModeError = false;
            if ((serdesWaveletSetting.Compare == true) && (curAcqModeType != HSIO_COMPACQ_MODE_TYPE_COMPARE)) {
                EV_String errorStr;
                errorStr.sprintf (
                                  "Error detected in dataset '%s' of sequence '%s' pin '%s'. Use of the SDRAM is mixed and is not feasible. Only one use for SDRAM is allowed for a sequence. The SDRAM for this sequence has already been defined as 'Acquire', by earlier datasets.",
                                  genericWaveformPtr -> GetName (), _parent -> getName (), (const char *) (pinRecPtr -> GetPinName ()));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
                return (status);
            } // if ( (serdesWaveletSetting.Compare == true) ...
            else if ((serdesWaveletSetting.Acquire == true) && (capturePinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) && (curAcqModeType != HSIO_COMPACQ_MODE_TYPE_ACQUIRE_SDRAM)) {
                //acqModeError = true;
                EV_String errorStr;
                errorStr.sprintf (
                                  "Error detected in dataset '%s' of sequence '%s' pin '%s'. Use of the SDRAM is mixed and is not feasible. Only one use for SDRAM is allowed for a sequence. The SDRAM for this sequence has already been defined as 'Compare', by earlier datasets.",
                                  genericWaveformPtr -> GetName (), _parent -> getName (), (const char *) (pinRecPtr -> GetPinName ()));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
                return (status);
            } // else if ( (serdesWaveletSetting.Acquire == true) ...
        } // else
    } // if ( (serdesWaveletSetting.Acquire == true) || (serdesWaveletSetting.Compare == true) )

    // Get the non-PRBS built in pattern
    if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_TOGGLE) {
        capturePinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_TOGGLE;
        //
        // HELP, Jeff : If we need to set the state of the first bit, we can do it here only need to come up with
        //   some other Setting, such as ...
        // But for now set the First bit to be 0
        //
        setToggleFirstBit (0);
#if 0
        if (serdesWaveletSetting.SeedValue != -1) {
            // A value has been specified
            int newFirstBit = serdesWaveletSetting.SeedValue;
            if ( (newFirstBit != 0) && (newFirstBit != 1) ) {
                EV_String errorStr;
                errorStr.sprintf ("Error detected in dataset '%s' of sequence '%s' pin '%s'. Invalid Toggle first bit value '%d'. Valid values are '0' or '1'.",
                                  genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)(pinRecPtr -> GetPinName ()), newFirstBit);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
            } // if ( (newFirstBit != 0) || (newFirstBit != 1) )
            else {
                int curFirstBit = getToggleFirstBit ();
                if (curFirstBit == -1) {
                    // The First Bit has not been set yet
                    setToggleFirstBit (newFirstBit);
                    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Toggle first bit value -> %d", newFirstBit);
                } // if (curFirstBit == 1)
                else if (newFirstBit != curFirstBit) {
                    EV_String errorStr;
                    errorStr.sprintf ("Error detected in dataset '%s' of sequence '%s' pin '%s'. Toggle first bit value '%d' is not feasible. Only one Toggle first bit value per pin is allowed for a sequence. Toggle first bit value for the pin in this sequence has already been defined as '%d', by earlier datasets.",
                                      genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)(pinRecPtr -> GetPinName ()), newFirstBit, curFirstBit);
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    status = false;
                } // if (newFirstBit != curFirstBit)
            } // else of if ( (newFirstBit != 0) || (newFirstBit != 1) )
        } // if (serdesWaveletSetting.SeedValue != 1)
        else {
            // Need a seed value for the First Bit pattern.
            EV_String errorStr;
            errorStr.sprintf ("Error detected in dataset '%s' of sequence '%s' pin '%s'. Toggle first bit value has not been specified. Toggle first bit value is specified with the 'INIT' instruction followed by '0' or '1'.",
                              genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)(pinRecPtr -> GetPinName ()));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
        } //  else of if (serdesWaveletSetting.SeedValue != -1)
#endif
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source -> %d, Seed value -> %d", capturePinEntry -> _dataSource, getToggleFirstBit ());
        return (status);
    }
    if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_ALL_ONE) {
        capturePinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_ALL_ONE;
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source -> %d", capturePinEntry -> _dataSource);
        return (status);
    }
    if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_ALL_ZERO) {
        capturePinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_ALL_ZERO;
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source -> %d", capturePinEntry -> _dataSource);
        return (status);
    }
    if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_K28_5) {
        capturePinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_K28_5;
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source -> %d", capturePinEntry -> _dataSource);
        return (status);
    }

    // The rest of the built in patterns
    if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7_INV) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15_INV) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23_INV) ||
         (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31_INV) ) {
        // Get the Prbs pattern and seed.
        HSIO_PRBS_TYPE curPrbsType = getPrbsType();
        if (curPrbsType == HSIO_PRBS_TYPE_NONE) {
            capturePinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_PRBS;
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source -> %d", capturePinEntry -> _dataSource);
            if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS7);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS7'");
            } //if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS15);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS15'");
            } // else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS23);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS23'");
            } // else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS31);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS31'");
            } // else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7_INV) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS7_INV);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS7_INV'");
            } //if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7_INV)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15_INV) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS15_INV);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS15_INV'");
            } // else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15_INV)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23_INV) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS23_INV);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS23_INV'");
            } // else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23_INV)
            else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31_INV) {
                setPrbsType (HSIO_PRBS_TYPE_PRBS31_INV);
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) - Built-in data source 'PRBS31_INV'");
            } // else if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31_INV)

            // Need to do the some type of error checking on the PRBS Seed value.
            if (serdesWaveletSetting.SeedValue != -1) {
                int curPrbsSeed = getPrbsSeed ();
                int newPrbsSeed = serdesWaveletSetting.SeedValue;
                if (curPrbsSeed == -1) {
                    setPrbsSeed (newPrbsSeed);
                    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_PIN_SEQUENCE::addPinEntry (...) - PRBS seed value -> %d", newPrbsSeed);
                } // if (curPrbsSeed == 1)
                else if (newPrbsSeed != curPrbsSeed) {
                    EV_String errorStr;
                    errorStr.sprintf ("Error detected in dataset '%s' of sequence '%s' pin '%s'. PRBS Seed value '%d' is not feasible. Only one PRBS Seed value per pin is allowed for a sequence. PRBS Seed value for the pin in this sequence has already been defined as '%d', by earlier datasets.",
                                      genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)(pinRecPtr -> GetPinName ()), newPrbsSeed, curPrbsSeed);
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    status = false;
                } // if (newPrbsSeed != curPrbsSeed)
            } // if (serdesWaveletSetting.SeedValue != 1)
            else {
                // Need a seed value for the PRBS pattern.
                EV_String errorStr;
                errorStr.sprintf ("Error detected in dataset '%s' of sequence '%s' pin '%s'. PRBS Seed value has not been specified. PRBS Seed value is specified with the 'INIT' instruction followed by an integer value",
                                  genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)(pinRecPtr -> GetPinName ()));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
            } //  else of if (serdesWaveletSetting.SeedValue != -1)
        } // if (curPrbsType == HSIO_PRBS_TYPE_NONE)
        else {
            // Check for error conditions.  The PRBS pattern is set once for the whole functional run.
            bool prbsError = false;
            char prbsStr[32];
            if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7) &&
                 (curPrbsType != HSIO_PRBS_TYPE_PRBS7)) {
                sprintf (prbsStr, "PRBS7");
                prbsError = true;
            } // if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15) &&
                      (curPrbsType != HSIO_PRBS_TYPE_PRBS15)) {
                sprintf (prbsStr, "PRBS15");
                prbsError = true;
            } // else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23) &&
                      (curPrbsType != HSIO_PRBS_TYPE_PRBS23)) {
                sprintf (prbsStr, "PRBS23");
                prbsError = true;
            } // else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31) &&
                      (curPrbsType != HSIO_PRBS_TYPE_PRBS31)) {
                sprintf (prbsStr, "PRBS31");
                prbsError = true;
            } // else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7_INV) &&
                 (curPrbsType != HSIO_PRBS_TYPE_PRBS7_INV)) {
                sprintf (prbsStr, "PRBS7_INV");
                prbsError = true;
            } // if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7_INV) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15_INV) &&
                      (curPrbsType != HSIO_PRBS_TYPE_PRBS15_INV)) {
                sprintf (prbsStr, "PRBS15_INV");
                prbsError = true;
            } // else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS15_INV) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23_INV) &&
                      (curPrbsType != HSIO_PRBS_TYPE_PRBS23_INV)) {
                sprintf (prbsStr, "PRBS23_INV");
                prbsError = true;
            } // else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS23_INV) && ...
            else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31_INV) &&
                      (curPrbsType != HSIO_PRBS_TYPE_PRBS31_INV)) {
                sprintf (prbsStr, "PRBS31_INV");
                prbsError = true;
            } // else if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS31_INV) && ...

            if (prbsError == true) {
                char curPrbsStr[32];
                switch (curPrbsType) {
                    case HSIO_PRBS_TYPE_PRBS7:
                        sprintf (curPrbsStr, "PRBS7");
                        break;
                    case HSIO_PRBS_TYPE_PRBS15:
                        sprintf (curPrbsStr, "PRBS15");
                        break;
                    case HSIO_PRBS_TYPE_PRBS23:
                        sprintf (curPrbsStr, "PRBS23");
                        break;
                    case HSIO_PRBS_TYPE_PRBS31:
                        sprintf (curPrbsStr, "PRBS31");
                        break;
                    case HSIO_PRBS_TYPE_PRBS7_INV:
                        sprintf (curPrbsStr, "PRBS7_INV");
                        break;
                    case HSIO_PRBS_TYPE_PRBS15_INV:
                        sprintf (curPrbsStr, "PRBS15_INV");
                        break;
                    case HSIO_PRBS_TYPE_PRBS23_INV:
                        sprintf (curPrbsStr, "PRBS23_INV");
                        break;
                    case HSIO_PRBS_TYPE_PRBS31_INV:
                        sprintf (curPrbsStr, "PRBS31_INV");
                        break;
                } //  switch (curPrbsType)
                EV_String errorStr;
                errorStr.sprintf ("Error detected in dataset '%s' of sequence '%s' pin '%s'. PRBS pattern '%s' is not feasible. Only one PRBS pattern per pin is allowed for a sequence. PRBS pattern for the pin in this sequence has already been defined as '%d', by earlier datasets.",
                                  genericWaveformPtr -> GetName (), _parent -> getName (), (const char *)(pinRecPtr -> GetPinName ()), (const char *)prbsStr, (const char *)curPrbsStr);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
                return (status);
            } // if (prbsError == true)
            // We made it past the error checking...set the dataSource type.
            capturePinEntry -> _dataSource = HSIO_DATA_SOURCE_TYPE_PRBS;
        } // else of (curPrbsType == HSIO_PRBS_TYPE_NONE)
    } // if ( (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_PRBS7) ...
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry (...) = %d", status);
    return (status);
} // HSIO_CAPTURE_PIN_SEQUENCE::setPinEntry()

// ---------------------------------------------------------------------------

const HSIO_CAPTURE_PIN_ENTRY_LIST *HSIO_CAPTURE_PIN_SEQUENCE::getPinEntryList () const
{
    return (&_capturePinEntries);
} // HSIO_CAPTURE_PIN_SEQUENCE::getPinEntryList()

// ---------------------------------------------------------------------------

int HSIO_CAPTURE_PIN_SEQUENCE::getNumPinSequenceEntries ()
{
    return _capturePinEntries.size();
} // HSIO_CAPTURE_PIN_SEQUENCE::getNumPinSequenceEntries()

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_PIN_SEQUENCE::compare (const HSIO_CAPTURE_PIN_SEQUENCE &other)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_PIN_SEQUENCE::compare");
    bool status = true;
    // Check 1:  Number of entries need to match
    int numFirstPinEntries = _capturePinEntries.size();
    int numNextPinEntries = other._capturePinEntries.size();
    if (numFirstPinEntries != numNextPinEntries) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_CAPTURE_PIN_SEQUENCE::compare() - Number of entries don't match");
        EV_String errorStr;
        // Additional information to display: pin.name, pin.numPinEntries, other.nextPin.name, other.nextPin.numPinEntries
        errorStr.sprintf ("Error detected in sequence '%s'. Number of the wavelets are not same for all pins of the sequence. All pins within a sequence must have the same number of wavelet definitions.", _parent -> getName ());
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    }
    // Check on the settings for the entries
    for (int i = 0; i < numFirstPinEntries; i++) {
        HSIO_CAPTURE_PIN_ENTRY *firstPinEntry = _capturePinEntries[i];
        HSIO_CAPTURE_PIN_ENTRY *otherPinEntry = other._capturePinEntries[i];
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "       HSIO_CAPTURE_PIN_SEQUENCE::compare() - Pin Entry -> 0x%08x vs. Pin Entry -> 0x%08x", firstPinEntry, otherPinEntry);
        status &= firstPinEntry -> compare (*otherPinEntry, _parent -> getName());
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::compare (...) = %d", status);
    return (status);
} // HSIO_CAPTURE_PIN_SEQUENCE::compare()

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_PIN_SEQUENCE::getMatchKeyData (int &numKeys, unsigned32 *KeyDataLower, unsigned32 *KeyDataUpper, unsigned32 *KeyMaskLower, unsigned32 *KeyMaskUpper)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_PIN_SEQUENCE::getMatchKeyData");
    bool status = true;
    // The pin entry stores the sequence's match key index as well as the individual match
    //   key index.  We need to go through each entry to see if it has a sequence match key (SMK)
    //   index and look up the individual pin match key (PMK) index.  The PMK index is the match
    //   word that we are needing to fill in the array's.
    int numPinEntries = _capturePinEntries.size();
    int seqMatchWordCount = 0;
    for (int i = 0; i < numPinEntries; i++) {
        HSIO_CAPTURE_PIN_ENTRY *pinEntry = _capturePinEntries[i];
        int SMKIdx = pinEntry -> _seqMatchWordIndex;
        int PMKIdx = pinEntry -> _pinMatchWordIndex;
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_CAPTURE_PIN_SEQUENCE::getMatchKeyData() - pinMatchWordIndex = %d, seqMatchWordIndex = %d", PMKIdx, SMKIdx);
        if (SMKIdx != -1) {
            *(KeyDataLower + SMKIdx) = _matchWordsLower[PMKIdx];
            *(KeyDataUpper + SMKIdx) = _matchWordsUpper[PMKIdx];
            *(KeyMaskLower + SMKIdx) = _matchWordMasksLower[PMKIdx];
            *(KeyMaskUpper + SMKIdx) = _matchWordMasksUpper[PMKIdx];
            // Count the number of Match Words for this sequence for debugging.
            if ((SMKIdx + 1) > seqMatchWordCount) {
                seqMatchWordCount = SMKIdx + 1;
            }
        }
    }
    numKeys = seqMatchWordCount;
    if (TR_DEBUG (EV_HSIO_DEBUG, BIT_1, FALSE)) {
        for (int i = 0; i < numKeys; i++) {
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_CAPTURE_PIN_SEQUENCE::getMatchKeyData() - KeyDataLower[%d] = 0x%03x", i, *(KeyDataLower + i));
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_CAPTURE_PIN_SEQUENCE::getMatchKeyData() - KeyDataUpper[%d] = 0x%03x", i, *(KeyDataUpper + i));
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_CAPTURE_PIN_SEQUENCE::getMatchKeyData() - KeyMaskLower[%d] = 0x%03x", i, *(KeyMaskLower + i));
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_CAPTURE_PIN_SEQUENCE::getMatchKeyData() - KeyMaskUpper[%d] = 0x%03x", i, *(KeyMaskUpper + i));
        } // for (int i = 0; i < numKeys; i++)
    } // if (TR_DEBUG (EV_HSIO_DEBUG, BIT_1, FALSE))
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::getMatchKeyData (...) = %d", status);
    return (status);
} // HSIO_CAPTURE_PIN_SEQUENCE::getMatchKeyData()


// ---------------------------------------------------------------------------

int HSIO_CAPTURE_PIN_SEQUENCE::getPatMemOffset (int sequenceEntryIndex)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_PIN_SEQUENCE::getPatMemOffset() ... sequenceEntryIndex = %d", sequenceEntryIndex);
    int numPinEntries = getNumPinSequenceEntries ();
    if ( (sequenceEntryIndex < 0) || (sequenceEntryIndex > (numPinEntries - 1)) ) {
        // We have a problem.  Invalid sequence entry index was sent in.
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......Error in HSIO_CAPTURE_PIN_SEQUENCE::getPatMemOffset() - Invalid sequence entry index '%d'.  Expected between 0 and '%d'.", sequenceEntryIndex, (numPinEntries - 1));
        EV_String errorStr;
        // Additional information to display: pin.name, pin.numPinEntries, other.nextPin.name, other.nextPin.numPinEntries
        errorStr.sprintf ("Error detected in sequence '%s'. Invalid sequence entry index '%d'.  Expected between 0 and '%d'.", _parent -> getName (), sequenceEntryIndex, (numPinEntries - 1));
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::getPatMemOffset (...) = -1");
        return (-1);
    }
    int patMemOffset = _capturePinEntries[sequenceEntryIndex] -> _patMemOffset;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::getPatMemOffset (...) = %d", patMemOffset);
    return (patMemOffset);
}

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_PIN_SEQUENCE::isAttributePresent (HSIO_ATTR_TYPE settingValue)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_PIN_SEQUENCE::isAttributePresent() ... settingValue = %d", settingValue);
    //printf ("Enter HSIO_CAPTURE_PIN_SEQUENCE::isAttributePresent() ... settingValue = %d\n", settingValue); //?????
    HSIO_CAPTURE_PIN_ENTRY_LIST pinEntryList = *(getPinEntryList());
    int entryIndex = 0;
    for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator iter ((pinEntryList).begin ()); iter != (pinEntryList).end (); ++iter, entryIndex++) {
        // Go through each pin entry to get it's collection of settings.
        HSIO_CAPTURE_PIN_ENTRY *capturePinEntry = *iter;
        if (capturePinEntry == NULL) {
            return (false);
        } // if (capturePinEntry == NULL)
        //printf ("    HSIO_CAPTURE_PIN_SEQUENCE::isAttributePresent() - Look for attribute at sequence entry -> %d\n", entryIndex+1); //?????
        if (settingValue == HSIO_ATTR_EYE_MEASURE) {
            if (capturePinEntry -> _eyeMask == true) {
            //printf ("     HSIO_CAPTURE_PIN_SEQUENCE::isAttributePresent () found at entry %d\n", entryIndex+1);
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::isAttributePresent (...) found at entry %d", entryIndex+1);
            return (true);
            }
        }
    }
    //printf ("Exit  HSIO_CAPTURE_PIN_SEQUENCE::isAttributePresent () not found\n"); //?????
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_PIN_SEQUENCE::isAttributePresent (...) not found");
    return (false);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSIO_CAPTURE_SEQUENCE::HSIO_CAPTURE_SEQUENCE (const StringS &sequenceName) :
    HSIO_SEQUENCE (HSIO_SEQUENCE::HSIO_SEQUENCE_TYPE_CAPTURE, sequenceName),
    _pinSequences (),
    _numSeqMatchKeys (0),
    _extRamType (HSIO_EXTERNAL_RAM_TYPE_NONE),
    _eyeMeasureExists (false)
{
    for (int i = 0; i < MAX_NUM_SEQUENCE_MATCH_WORDS; i++) {
        _seqMatchKeyIndexArray[i] = NULL;
    }
} // HSIO_CAPTURE_SEQUENCE::HSIO_CAPTURE_SEQUENCE ()

// ---------------------------------------------------------------------------

HSIO_CAPTURE_SEQUENCE::~HSIO_CAPTURE_SEQUENCE ()
{
    for (int i = 0; i < MAX_NUM_SEQUENCE_MATCH_WORDS; i++) {
        if (_seqMatchKeyIndexArray[i] != NULL) {
            delete []_seqMatchKeyIndexArray[i];
            _seqMatchKeyIndexArray[i] = NULL;
        }
    }
    for (std::vector<HSIO_CAPTURE_PIN_SEQUENCE *>::iterator iter(_pinSequences.begin()); iter != _pinSequences.end(); ++iter) {
        HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = *iter;
        if (pinSequence != NULL) {
            delete pinSequence;
            pinSequence = NULL;
        } // if (pinSequence != NULL)
    } // for (std::vector<HSIO_CAPTURE_PIN_SEQUENCE *>::iterator ...
    _pinSequences.clear ();
} // HSIO_CAPTURE_SEQUENCE::~HSIO_CAPTURE_SEQUENCE ()

// ---------------------------------------------------------------------------

SyncWordRegValueStruct HSIO_CAPTURE_SEQUENCE::convertSyncWordToRegValue(const StringS &syncWord) {
    int sync_word_int = 0;    // default return value
    // Only supported on FX digital
    std::bitset<10> key_bitset, key_mask_bitset;
    key_mask_bitset.set ();
    const char *sync_word_string = (const char *)syncWord;
    if (sync_word_string != NULL) {
	int length = strlen (sync_word_string);
	int char_index = 0;
	int ii = 0, ii_max = length;
	if(sync_word_string[length - 1] == '\'') {
	    ii++;
	}
	if(sync_word_string[0] == '\'') {
	    ii_max--;
	}
	for (; ii < ii_max; ii++, char_index++) {
	    char KeyChar = sync_word_string[length - ii - 1];
	    bool set_bit = false, set_mask_bit = true, skip_bit = false;
	    switch (KeyChar) {
	    case '0': set_bit = false; set_mask_bit = false; skip_bit = false; break;
	    case '1': set_bit = true;  set_mask_bit = false; skip_bit = false; break;
	    case ' ': set_bit = false; set_mask_bit = false; skip_bit = true;  break;
	    case 'x':
	    case 'X':
	    default : set_bit = false; set_mask_bit = true;  skip_bit = false; break;
	    } // switch (KeyChar)
	    if (skip_bit == false) {
		if ((char_index >= 0) && (char_index < 10)) {
		    key_bitset.set (char_index, set_bit);
		    key_mask_bitset.set (char_index, set_mask_bit);
		} // if ((char_index >= 0) && ...)
		else {
		    // Key is larger than 10 character, we care about lower 10 characters only
		    break; // out of for (int ii = 0; ...)
		} // else part of else if ((char_index >= 10) && ...)
	    } // if (skip_bit == false)
	    else {
		char_index--; // skip the white space character
	    } // else part of if (skip_bit == false)
	} // for (int ii = 0; ...)
    } // if (sync_word_string != NULL)
    sync_word_int = (int)((key_bitset.to_ulong () & 0x3FF) | ((key_mask_bitset.to_ulong () & 0x3FF) << 16));
    // Now convert "sync_word_int" to two register values
    int SyncKeyDataP = 0, SyncKeyDataN = 0, SyncKeyMaskP = 0, SyncKeyMaskN = 0;
    bool valid_synckey_p = false, valid_synckey_n = false;
    switch (sync_word_int) {
    case EV_HSIO_K28_5_VALUE_P:
    case EV_HSIO_K28_5_VALUE_N:
	SyncKeyDataP = EV_HSIO_K28_5_VALUE_P;
	SyncKeyDataN = EV_HSIO_K28_5_VALUE_N;
	SyncKeyMaskP = 0;
	SyncKeyMaskN = 0;
	valid_synckey_p = true;
	valid_synckey_n = true;
	break;
    case EV_HSIO_K28_1_VALUE_P:
    case EV_HSIO_K28_1_VALUE_N:
	SyncKeyDataP = EV_HSIO_K28_1_VALUE_P;
	SyncKeyDataN = EV_HSIO_K28_1_VALUE_N;
	SyncKeyMaskP = 0;
	SyncKeyMaskN = 0;
	valid_synckey_p = true;
	valid_synckey_n = true;
	break;
    case EV_HSIO_K28_7_VALUE_P:
    case EV_HSIO_K28_7_VALUE_N:
	SyncKeyDataP = EV_HSIO_K28_7_VALUE_P;
	SyncKeyDataN = EV_HSIO_K28_7_VALUE_N;
	SyncKeyMaskP = 0;
	SyncKeyMaskN = 0;
	valid_synckey_p = true;
	valid_synckey_n = true;
	break;
    default:
	// Use the only key given by the user
	SyncKeyDataP = sync_word_int & 0x3FF;
	SyncKeyDataN = 0;
	SyncKeyMaskP = (sync_word_int >> 16) & 0x3FF;
	SyncKeyMaskN = 0;
	valid_synckey_p = true;
	valid_synckey_n = false;
	break;
    } // switch (sync_word)
    int reg_SSYNCKEY_value = 0x02800000;  // set WE bit for positive and negative sync 
    int reg_SSYNCMSK_value = 0;
    if (valid_synckey_p == true) {
        reg_SSYNCKEY_value |= (0x00C00400 | SyncKeyDataP); // enable positive sync key
        reg_SSYNCMSK_value |= (0x00000400 | SyncKeyMaskP);
    } // if (valid_synckey_p == true)
    if (valid_synckey_n == true) {
        reg_SSYNCKEY_value |= (0x03200000 | (SyncKeyDataN << 11)); // enable negative sync key
        reg_SSYNCMSK_value |= (0x00200000 | (SyncKeyMaskN << 11));
    } // if (valid_synckey_n == true)
    return SyncWordRegValueStruct(reg_SSYNCKEY_value, reg_SSYNCMSK_value);
}

// ---------------------------------------------------------------------------
// Get SyncWord from UTL_SERDES_SEQUENCE, convert to register values and save them in pin sequence
bool HSIO_CAPTURE_SEQUENCE::fillSyncWordInPinSequences(const utl_IPinML &iPins) {
    UTL_SERDES_SEQUENCE *serdesSequencePtr = getSerdesSequence ();
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop_WRX4 (iPins, HsioIterator::hsio_resource_grp_4_rx, UTL::NO_SITES);  // fmt04, four writes per HSIO Lapis
    while ((resource = Loop_WRX4.Next ()) != NO_MORE_RESOURCES) {
	const utl_PinSRec *pinRec = Loop_WRX4.GetPinSRec();
	int pgid = pinRec -> GetPgid();
	int pinSeqIndex = getPinSequenceIndex (pgid);
	if (pinSeqIndex == -1) {
	    return (false);
	} // if (pinSeqIndex == -1)
	// Grab the pin sequence object
	HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = NULL;
	pinSequence = _pinSequences [pinSeqIndex];
	if (pinSequence == NULL) {
	    EV_String errorStr;
	    errorStr.sprintf ("Internal error: Invalid serdes pin sequence detected during sync word resolution for sequence '%s'.", getName ());
	    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    return (false);
	} // if (pinSequence == NULL)

	UTL_SERDES_SEQUENCE::SyncWordDefs *syncWordDefPtr = serdesSequencePtr->FindSyncWordDef(UTL_GetPinMFromPgid(pgid));

	if(syncWordDefPtr == NULL) {
	    EV_String errorStr;
	    errorStr.sprintf ("Internal error: Unable to resolve sync word for a pin in sequence '%s'.", getName ());
	    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    return false;
	}

	pinSequence->setSyncWordRegValue(convertSyncWordToRegValue(syncWordDefPtr->SyncWord));

    } // while ((resource = Loop_WRX4.Next ()) != NO_MORE_RESOURCES)
    return (true);
}
// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_SEQUENCE::endSequenceDefinition ()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::endSequenceDefinition ()");
    // Iterate though all the wavelets defined for the sequence and create the sequence table for load / execution
    if (hsioSMPtr -> getSeqBeingDefined () == this) {
        // reset the sequence being defines, since we have reached end sequence definition
        hsioSMPtr -> setSeqBeingDefined (NULL);
        // Ensure generic serdes sequence exists, if not give error
        UTL_SERDES_SEQUENCE *serdesSequencePtr = getSerdesSequence ();
        int num_sequence_wavelets = serdesSequencePtr -> GetWaveletCount ();
        if (num_sequence_wavelets < 1) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected: There are no wavelets added to this sequence '%s'.", getName ());
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        }
        const UTL::PinML &sequencePins = serdesSequencePtr -> GetPins ();
        utl_IPinML iPins = UTL_GetInternalPinML (sequencePins);
        iPins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
        // Create the Pgid to Pin Sequence Index map and the Pin Sequence objects
        if (createPgidToPinSeqIndex (iPins) == false) {
            return (false);
        }

	if(!fillSyncWordInPinSequences(iPins)) {
	    // error message has already been issued in fillSyncWordInPinSequences()
	    return false;
	}

        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_SEQUENCE::endSequenceDefinition () - iterate through segments in sequence '%s'.  Number of segments = %d", getName(), num_sequence_wavelets);
        for (int wavelet_index = 0; wavelet_index < num_sequence_wavelets; wavelet_index++) {
            UTL_WAVELET *genericWaveletPtr = serdesSequencePtr -> GetWavelet (wavelet_index);
            UTL_WAVEFORM *genericWaveformPtr = genericWaveletPtr -> GetWaveform ();
            SerdesWaveletControlSettingsStruct serdesWaveletSetting;
            int numSymbols;
            const char *waveletInstructions;
            UTL_WAVEFORM_TYPE wfType = genericWaveformPtr -> GetType ();
            if (wfType == UTL_WAVEFORM_TYPE_SERDES_DATASET) {
                UTL_SERDES_DATASET_WAVELET *datasetWaveletPtr = dynamic_cast <UTL_SERDES_DATASET_WAVELET *> (genericWaveletPtr);
                if (datasetWaveletPtr == NULL)
                    continue; // with next dataset
                UTL_SERDES_DATASET *serdesDatasetPtr = dynamic_cast <UTL_SERDES_DATASET *> (genericWaveformPtr);
                if (serdesDatasetPtr == NULL)
                    continue; // with next dataset
                // Grab the wavelet settings for processing
                serdesWaveletSetting = datasetWaveletPtr -> GetSettings ();
                waveletInstructions = (const char *)serdesDatasetPtr -> GetSegmentInstruction();
                numSymbols = serdesDatasetPtr -> GetNumSymbols ();
            }
            else {
                UTL_SERDES_WAVELET *serdesWaveletPtr = dynamic_cast <UTL_SERDES_WAVELET *> (genericWaveletPtr);
                if (serdesWaveletPtr == NULL)
                    continue; // with next wavelet
                UTL_SERDES_WAVEFORM *serdesWaveformPtr = dynamic_cast <UTL_SERDES_WAVEFORM *> (genericWaveformPtr);
                if (serdesWaveformPtr == NULL)
                    continue; // with next wavelet
                // Grab the wavelet settings for processing
                serdesWaveletSetting = serdesWaveletPtr -> GetSettings ();
                // Special handling of the Mask/Compare/Acquire setting ... Default to Mask if no CMODE instruction
                if ( (serdesWaveletSetting.Mask == false) &&
                     (serdesWaveletSetting.Compare == false) &&
                     (serdesWaveletSetting.Acquire == false) ) {
                    // Special handling of the Mask/Compare/Acquire setting ... Default to Mask if no CMODE instruction
                    serdesWaveletSetting.Mask = true;
                }
                waveletInstructions = (const char *)serdesWaveletPtr -> GetInstructions();
                numSymbols = serdesWaveformPtr -> GetNumSymbols ();
            }
            if (serdesWaveletSetting.EyeMask == true) {
                // Set the flag to indicate that an entry with eyeMeasure attribute is present
                _eyeMeasureExists = true;
            }
            // Check 1 : waveform must be of the same type as sequence (indirectly validated by subset pins checking in UTL_SERDES::AddWavelet ())
            // Check 2 : waveform pins must be subset of sequence pins (already checked by UTL_SERDES::AddWavelet ())
            // Check 3 : repeat count of 0 (zero) requires symbol count <= 4096
            if ((serdesWaveletSetting.Repeat == 0) && (numSymbols > 4096)) {
                if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_NONE) {
                    EV_String errorStr;
                    // Additional information to display: waveletPin.name
                    errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Only non-BuiltIn waveforms with less or equal to 4096 symbols can be repeated infinitely. Waveform '%s' has %d symbols.", (wavelet_index + 1),
                                      genericWaveformPtr -> GetName (), getName (), genericWaveformPtr -> GetName (), (unsigned) (numSymbols));
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // if (serdesWaveletSetting.BuiltIn == UTL_SERDES_BUILTIN_PATTERN_NONE)
            } // if ((serdesWaveletSetting.Repeat == 0) && ...)
            // Check 4 : Acquire not allowed with repeat infinite
            if ((serdesWaveletSetting.Repeat == 0) && (serdesWaveletSetting.Acquire)) {
                EV_String errorStr;
                // Additional information to display: waveletPin.name
                errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Acquire instruction is not allowed with repeat infinite.", (wavelet_index + 1), genericWaveformPtr -> GetName (), getName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if ((serdesWaveletSetting.Repeat == 0) && ...)
            // Check 5 : OutOfBand not allowed with capture sequence
            if (serdesWaveletSetting.OutOfBand) {
                EV_String errorStr;
                // Additional information to display: waveletPin.name
                errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Out-of-band (OOB) instruction does not apply for capture sequence. No OOB instruction expected for the capture sequence.", (wavelet_index + 1), genericWaveformPtr -> GetName (), getName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (serdesWaveletSetting.OutOfBand)
            // Check 6 : Jitter not allowed with capture sequence
            if (serdesWaveletSetting.Jitter) {
                EV_String errorStr;
                // Additional information to display: waveletPin.name
                errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Jitter instruction does not apply for capture sequence. No jitter instruction expected for the capture sequence.", (wavelet_index + 1), genericWaveformPtr -> GetName (), getName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (serdesWaveletSetting.Jitter)
            // Check 7 : Check Subrate selection
            if (serdesWaveletSetting.Subrate != 1) {
                int curSubRate = getSubRate ();
                int newSubRate = serdesWaveletSetting.Subrate;
                if (curSubRate == 1) {
                    if ((newSubRate < 2) || (newSubRate > 62) || ((newSubRate % 2) != 0)) {
                        EV_String errorStr;
                        // Additional information to display: waveletPin.name
                        errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Subrate instruction parameter value of %d is not supported. Valid subrate parameter value is 1 or any even number between 2 to 62.", (wavelet_index + 1), genericWaveformPtr -> GetName (), getName (), newSubRate);
                        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return (false);
                    } // if ((newSubRate < 2) || ...)
                    setSubRate (newSubRate);
                } // if (curSubRate == 1)
                else if (newSubRate != curSubRate) {
                    EV_String errorStr;
                    // Additional information to display: waveletPin.name
                    errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Subrate instruction parameter of %d is not feasible. Only one value of subrate change is allowed per sequence. Subrate instruction parameter for the sequence has already been defined as %d, by earlier wavelets.", (wavelet_index + 1), genericWaveformPtr -> GetName (), getName (), newSubRate, curSubRate);
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // else if (newSubRate != curSubRate)
            } // if (serdesWaveletSetting.Subrate != 1)

            // Validate that the MATCH# has been added to the sequence.
            // Check 8; check match word
            int iMatchCount = 0;
            for (int i=0; i<4; i++) {
                if (serdesWaveletSetting.MatchIndex[i]) {
                    if (iMatchCount > 0)  {// at least one Match word already defined
                        EV_String errorStr;
                        errorStr.sprintf ("More than one Match Word defined while validating MATCH# in user waveform instruction '%s' for waveform '%s' of sequence '%s'.",
                              waveletInstructions, genericWaveletPtr -> GetWaveform()->GetName(), serdesSequencePtr -> GetName());
                        UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return (false);
                    }
                    UTL_SERDES_SEQUENCE::MatchWordDefs *matchWordDefPtr = serdesSequencePtr->FindMatchWordDef (genericWaveletPtr -> GetWaveform() -> GetPins()[0], i+1);
                    if (matchWordDefPtr == NULL) {
                        EV_String errorStr;
                        errorStr.sprintf ("Missing match word definition 'MATCH%d' for waveform pins. Note: Use SERDES.AddMatchWord () to define match words. Error detected while validating MATCH# in user waveform instruction '%s' for waveform '%s' of sequence '%s'.",
                              i+1, waveletInstructions, genericWaveletPtr -> GetWaveform() -> GetName(), serdesSequencePtr -> GetName ());
                        UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return (false);
                    }
                    iMatchCount++;
                }
            }

            //
            // Validate:  Repeat != 1, Compare, any Built In and Match not allowed.
            //
            if ( (serdesWaveletSetting.Repeat != 1) &&
                 (serdesWaveletSetting.Compare == true) &&
                 (serdesWaveletSetting.BuiltIn != UTL_SERDES_BUILTIN_PATTERN_NONE) &&
                 (iMatchCount > 0) ) {
                EV_String errorStr;
                // Additional information to display: waveletPin.name
                errorStr.sprintf ("Error detected in wavelet %d (waveform '%s') of sequence '%s'. Unable to Repeat multiple times a Compare Built In with a Match Word defined.", (wavelet_index + 1), genericWaveformPtr -> GetName (), getName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            }

            // Iterate through the unique pins in this wavelet and store the settings.
            const UTL::PinML &wavePins = genericWaveformPtr -> GetPins ();
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_SEQUENCE::endSequenceDefinition () - iterate through pins in this wavelet.  Num of pins = %d", wavePins.GetNumPins ());
            utl_IPinML iWavePins = UTL_GetInternalPinML (wavePins);
            iWavePins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
            int resource = NO_MORE_RESOURCES;
            HsioIterator Loop_WRX4 (iWavePins, HsioIterator::hsio_resource_grp_4_rx, UTL::NO_SITES);  // fmt04, four writes per HSIO Lapis
            while ((resource = Loop_WRX4.Next ()) != NO_MORE_RESOURCES) {
                const utl_PinSRec *pinRec = Loop_WRX4.GetPinSRec();
                int pgid = pinRec -> GetPgid();
                int pinSeqIndex = getPinSequenceIndex (pgid);
                if (pinSeqIndex == -1) {
                    return (false);
                } // if (pinSeqIndex == -1)
                // Grab the pin sequence object
                HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = NULL;
                pinSequence = _pinSequences [pinSeqIndex];
                if (pinSequence == NULL) {
                    EV_String errorStr;
                    errorStr.sprintf ("Internal error: In wavelet %d (waveform '%s') of sequence '%s'. Unable to get the pin sequence object.", (wavelet_index + 1), genericWaveformPtr -> GetName (), getName ());
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // if (pinSequence == NULL)

                // Add this pins settings to the pin sequence.
                TR_DEBUG4 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_SEQUENCE::endSequenceDefinition () - in wavelet %d, add pin entry:  Pin Sequence = 0x%08x, pgid = %d, pinSeqIndex = %d", (wavelet_index + 1), pinSequence, pgid, pinSeqIndex);
                if ((pinSequence -> addPinEntry (serdesWaveletSetting, genericWaveformPtr, numSymbols, wavelet_index, pinRec)) == false) {
                    return (false);
                }
            } // while ((resource = Loop_WRX4.Next ()) != -1)
        } // for (int wavelet_index = 0; ...)

        // Validate all the Pin Sequence Entries
        if (checkSequenceEntries() == false) {
            return (false);
        }

        if (createSequenceMatchKeyIndexArray() == false) {
            return (false);
        }

        // Set the Sequence Match Key Word Index values in to the Pin Entries
        setPinEntrySeqMatchWordIndex();

        orderSdramResources();

        int numEntries = getSeqMemSize();
        if (HasDramUsage ()) {
            // Allocate SDRAM pattern memory for the sequencer
            int temp_patMemPatId = HSIOSupport::AllocatePattern (HSIO_RX_SDRAM_PIN_MEMORY_MANAGER, getPins (), getPatMemSize (), HSIO_PT_NO_PMID, false, 16);
            if (temp_patMemPatId > 0) {
                setPatMemPatId (temp_patMemPatId);
                int temp_PatMemAddr = HSIOSupport::GetPidAddr (HSIO_RX_SDRAM_PIN_MEMORY_MANAGER, temp_patMemPatId);
                setPatMemAddr (temp_PatMemAddr);
                TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_CAPTURE_SEQUENCE::endSequenceDefinition (): setPatMemPatId (patId = %d), setPatMemAddr (addr = %d)", temp_patMemPatId, temp_PatMemAddr);
            } // if (temp_patMemPatId > 0)
            else {
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_CAPTURE_SEQUENCE::endSequenceDefinition (): AllocatePattern (HSIO_RX_SDRAM_PIN_MEMORY_MANAGER, ...) = %d", temp_patMemPatId);
                EV_String errorStr;
                errorStr.sprintf ("Failed to allocate pattern memory of size %d for sequence '%s'. Possible cause is memory full. Try to remove unused waveform / patterns to free up pattern memory.", getPatMemSize (), getName ());
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // else part of if (temp_patMemPatId > 0)
        }
        // Allocate sequence memory for the sequencer
        int temp_seqMemPatId = HSIOSupport::AllocatePattern (HSIO_RX_SEQUENCE_MEMORY_MANAGER, getPins (), numEntries, HSIO_PT_NO_PMID, false, 1);
        if (temp_seqMemPatId > 0) {
            setSeqMemPatId (temp_seqMemPatId);
            int temp_seqMemAddr = HSIOSupport::GetPidAddr (HSIO_RX_SEQUENCE_MEMORY_MANAGER, temp_seqMemPatId);
            setSeqMemAddr (temp_seqMemAddr);
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_CAPTURE_SEQUENCE::endSequenceDefinition (): setSeqMemPatId (patId = %d), setSeqMemAddr (addr = %d)", temp_seqMemPatId, temp_seqMemAddr);
        } // if (temp_seqMemPatId > 0)
        else {
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_CAPTURE_SEQUENCE::endSequenceDefinition (): AllocatePattern(...) = %d", temp_seqMemPatId);
            EV_String errorStr;
            errorStr.sprintf ("Failed to allocate sequencer memory of size %d for sequence '%s'. Possible cause is memory full. Try to remove unused sequences to free up sequence memory.", numEntries, getName ());
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (false);
        } // else part of if (temp_seqMemPatId > 0)

        // Now generate the UNIQUE PIN sequencer entries to download to hardware.  The entry list
        //   is coming from the each Pin Sequence.
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_CAPTURE_SEQUENCE::endSequenceDefinition (): generate sequencer entries for numEntries = %d", numEntries);
        int resource = NO_MORE_RESOURCES;
        HsioIterator Loop_SRX2 (iPins, HsioIterator::hsio_resource_grp_2_rx, UTL::ACTIVE_SITES);
        while ((resource = Loop_SRX2.Next ()) != NO_MORE_RESOURCES) {
            const utl_PinSRec *pinRec = Loop_SRX2.GetPinSRec ();
            int pgid = pinRec -> GetPgid ();
            int pinSeqIndex = getPinSequenceIndex (pgid);
            if (pinSeqIndex == -1) {
                return (false);
            } // if (pinSeqIndex == -1)
            // Grab the pin sequence object
            HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = NULL;
            pinSequence = _pinSequences[pinSeqIndex];
            if (pinSequence == NULL) {
                EV_String errorStr;
                errorStr.sprintf ("Internal error: Invalid serdes sequence entry detected during creation of sequence table for sequence '%s'.", getName ());
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return (false);
            } // if (pinSequence == NULL)
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_CAPTURE_SEQUENCE::endSequenceDefinition (): pinSeqIndex = %d", pinSeqIndex);
            HSIO_CAPTURE_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
            SequencerAttributeStruct *seqAttrArray = new SequencerAttributeStruct[numEntries];
            int entryIndex = 0;
            for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator iter ((pinEntryList).begin ()); iter != (pinEntryList).end (); ++iter, entryIndex++) {
                // Go through each pin entry and collect it's attributes to send to the hardware.
                HSIO_CAPTURE_PIN_ENTRY *capturePinEntry = *iter;
                if (capturePinEntry == NULL) {
                    EV_String errorStr;
                    errorStr.sprintf ("Internal error: Invalid serdes sequence pin entry detected during creation of sequence table for sequence '%s'.", getName ());
                    UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // if (capturePinEntry == NULL)
                HSIO_WAVEFORM *hsioWFPtr = hsioWMPtr -> findWaveform (capturePinEntry -> _waveformPtr -> GetName ());
                if (hsioWFPtr == NULL) {
                    EV_String errorStr;
                    errorStr.sprintf ("Internal error: Invalid HSIO waveform detected during creation of sequence table for sequence '%s'.", getName ());
                    UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return (false);
                } // if (hsioWFPtr == NULL)
                TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_CAPTURE_SEQUENCE::endSequenceDefinition (): pinEntry dataSource = %d", (capturePinEntry -> _dataSource));
                if (capturePinEntry -> _compare == true) {
                    if (capturePinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) {
                        // Copy the master waveform to final sequence pattern memory
                        int destPatMemOffset = pinSequence -> getPatMemOffset (entryIndex);
                        if (destPatMemOffset <= -1) {
                            return (false);
                        }
                        int mem_repeat_size_count = capturePinEntry -> _repeatCount;
                        if (mem_repeat_size_count == 0) { // For infinite rpt, count the memory repeat size as 1
                            mem_repeat_size_count = 1;
                        } // if (mem_repeat_size_count == 0)
                        TR_DEBUG8 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_CAPTURE_SEQUENCE::endSequenceDefinition (): HsioUtilities::copyHsioMemory (resource=%d, SrcType=TX_SDRAM, SrcAddr=0x%08x SrcOffset: %d, NumSym=%d, DestType=TX_SDRAM, DestAddr=%d (0x%08x), Site=%d, RptCnt=%d)",
                                        resource, hsioWFPtr -> getWaveformDataAddress (), capturePinEntry->_srcMemOffset, (const int)(capturePinEntry -> _symbolCount), (getPatMemAddr () + destPatMemOffset), (getPatMemAddr () + destPatMemOffset), UTL::ACTIVE_SITES, mem_repeat_size_count);
                        HsioUtilities::copyHsioMemory (resource,                                 // const int &resource
                                                       HSIO_RX_SDRAM_PIN_MEMORY_MANAGER,         // const HsioMemoryType srcMemType
                                                       hsioWFPtr -> getWaveformDataAddress () + capturePinEntry->_srcMemOffset,   // const int srcMemAddr
                                                       ((capturePinEntry -> _symbolCount) >> 1), // const int numMemLocations
                                                       HSIO_RX_SDRAM_PIN_MEMORY_MANAGER,         // const HsioMemoryType destMemType
                                                       getPatMemAddr () + destPatMemOffset,     // const int destMemAddr
                                                       mem_repeat_size_count);                   // const int rptCount
                    } // if (capturePinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM)
                } // if (capturePinEntry -> _compare == true))

                if (TR_DEBUG (EV_HSIO_DEBUG, BIT_28, FALSE)) {
                    // Initialize the Acq Memory that will be used (special debug mode)
                    if (capturePinEntry -> _acquire == true) {
                        if (capturePinEntry -> _dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) {
                            printf ("Inside HSIO_CAPTURE_SEQUENCE::endSequenceDefinition () - Initialize the SDRAM Acq Memory ... \n");
                            // Initialize the Acq memory
                            int status = true;
                            int numMemLocations = (capturePinEntry -> _symbolCount) >> 1;
                            int destPatMemOffset = pinSequence -> getPatMemOffset (entryIndex);
                            unsigned int *dataCache = new unsigned int[numMemLocations];
                            if (dataCache != NULL) {
                                // Stuff initialized data in to the buffer
                                for (int i = 0; i < numMemLocations; i++) {
                                    dataCache[i] = 0x01AD01AD;
                                }
                                int loopDestMemAddr = getPatMemAddr () + destPatMemOffset;
                                int rptCount = (capturePinEntry -> _repeatCount);
                                for (int rpt_index = 0; ((rpt_index < rptCount) && (status == true)); rpt_index++) {
                                    status &= HsioUtilities::loadSdramMemory (resource, loopDestMemAddr, dataCache, numMemLocations);
                                    // Update the loopDestMemAddr for next repeat copy/load
                                    loopDestMemAddr += numMemLocations;
                                } // for (int rpt_index = 0; ...)
                                delete[] dataCache;
                            }
                        }
                        else {
                            printf ("Inside HSIO_CAPTURE_SEQUENCE::endSequenceDefinition () - Initialize the BRAM Acq Memory ... \n");
                            // Initialize the Acq memory
                            int status = true;
                            int numMemLocations = (capturePinEntry -> _symbolCount) >> 1;
                            int destMemAddr = hsioWFPtr -> getWaveformDataAddress ();
                            unsigned int *dataCache = new unsigned int[numMemLocations];
                            if (dataCache != NULL) {
                                // Stuff initialized data in to the buffer
                                for (int i = 0; i < numMemLocations; i++) {
                                    dataCache[i] = 0x01AD01AD;
                                }
                                status &= HsioUtilities::loadRxBramMemory (resource, destMemAddr, dataCache, numMemLocations);
                                delete[] dataCache;
                            }
                        }
                    }
                }

                bool cmpAcqEnable = false;
                if ( (capturePinEntry -> _acquire == true) || (capturePinEntry -> _compare == true) ) {
                    cmpAcqEnable = true;
                }
                // Fill the SequencerAttributeStruct for current sequence entry
                //   The .waveform_start_address is used to set the Segment Attribute's SegPtr.  This is only used
                //     for Block RAM.
                seqAttrArray[entryIndex].waveform_start_address = hsioWFPtr -> getWaveformDataAddress ();
                seqAttrArray[entryIndex].waveform_length        = capturePinEntry -> _symbolCount;
                seqAttrArray[entryIndex].rpt_cnt                = capturePinEntry -> _repeatCount;
                seqAttrArray[entryIndex].track                  = capturePinEntry -> _track;
                seqAttrArray[entryIndex].sync                   = capturePinEntry -> _sync;
                seqAttrArray[entryIndex].acquire                = cmpAcqEnable;
                seqAttrArray[entryIndex].subrate_used           = capturePinEntry -> _useSubRate;
                seqAttrArray[entryIndex].oob                    = false;
                seqAttrArray[entryIndex].jitter                 = false;
                seqAttrArray[entryIndex].eyeMask                = capturePinEntry -> _eyeMask;
                seqAttrArray[entryIndex].match_key_index        = capturePinEntry -> _seqMatchWordIndex;   //  _seqMatchWordIndex;
                seqAttrArray[entryIndex].data_source            = capturePinEntry -> _dataSource;
                TR_DEBUG9 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_CAPTURE_SEQUENCE::endSequenceDefinition (): seqAttrArray[%d] - (wf_start_addr = %d, wf_length = %d, rpt_cnt = %d, track = %d, sync = %d, acquire = %d, sub_rate_used = %d, oob = false, jitter = false, match_key_index = %d)", entryIndex, seqAttrArray[entryIndex].waveform_start_address, seqAttrArray[entryIndex].waveform_length, seqAttrArray[entryIndex].rpt_cnt, (int)(seqAttrArray[entryIndex].track), (int)(seqAttrArray[entryIndex].sync), (int)(seqAttrArray[entryIndex].acquire), (int)(seqAttrArray[entryIndex].subrate_used), seqAttrArray[entryIndex].match_key_index);
            } // for (HSIO_CAPTURE_SEQUENCE_ENTRY_LIST::iterator iter (_captureSeqEntries.begin ()); ...)
            // Now load sequence entries to hardware
            HsioUtilities::loadHsioSequence (false, resource, getSeqMemAddr (), seqAttrArray, numEntries);
            // Done with seqAttrArray usage, release it
            delete []seqAttrArray;
        } // while ((resource = Loop_STX2.Next ()) != NO_MORE_RESOURCES)
        // Mark the sequence definition complete / valid for running
        setSeqDefCompleted (true);
    } // if (hsioSMPtr -> getSeqBeingDefined () == this)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit HSIO_CAPTURE_SEQUENCE::endSequenceDefinition () = %d", true);
    return (true);
} // HSIO_CAPTURE_SEQUENCE::endSequenceDefinition ()

// ---------------------------------------------------------------------------
#define HSIO_EYE_MEASURE_ENABLED  1
bool HSIO_CAPTURE_SEQUENCE::start (const BoolS &Triggered)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::start (Triggered = %d)", (int)Triggered);
    bool status = true;
    UTL::PinML pins = getPins ();
    utl_IPinML iPins = UTL_GetInternalPinML (pins);
    iPins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));

    // Clear out the executed sequence cache
    SequenceExecutedPropertyPtr -> SetExecutedSequenceCache (iPins, "");

    // Make sure the HW is ready to launch.
    bool ready = HsioUtilities::getRxLaunchStatus (iPins);
    if ((ready == false) && (UTL_PROPERTY_MANAGER::GetSimulation () == false)) {
        // report error only if it is running on the HW
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_CAPTURE_SEQUENCE::start () - RX is not ready for launch.");
        EV_String errorStr;
        errorStr.sprintf ("Failed to start sequence '%s'. One or more lanes are not ready for launch.", getName ());
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
        return (status);
    } // if ((ready == false) && ...)

    if (_eyeMeasureExists == true) {
        // Validate all Rx channels have the same number of eyeMeasure setup points(2pt/4pt/6pt).
        int resource = NO_MORE_RESOURCES;
        int testPointSize = -1;
        bool eyeMeasureDisabled = false;
        HsioIterator Loop_RX4 (iPins, HsioIterator::hsio_resource_grp_4_rx);  // fmt004, check once per rx resource
        const utl_PinSRec *pinRec1st;
        const utl_PinSRec *pinRecDisabled1St;
        while ((resource = Loop_RX4.Next ()) != NO_MORE_RESOURCES) {
            const utl_PinSRec *pinRec = Loop_RX4.GetPinSRec();
            int pgid = pinRec -> GetPgid ();
            int pinSeqIndex = getPinSequenceIndex (pgid);
            if (pinSeqIndex == -1) {
                return (false);
            } // if (pinSeqIndex == -1)
            unsigned int val = evReg.Read(SEMCTL, resource);
            if ((val & HSIO_EYE_MEASURE_ENABLED) == 0) {
                eyeMeasureDisabled = true;
                pinRecDisabled1St = pinRec;
                //
                // All eyeMeasure pins could be disabled together but not partially
                //
                if (testPointSize != -1) {
                    EV_String errorStr;
                    errorStr.sprintf("Failed to start sequence '%s'. All Rx Pins Eye Measure setups must be enabled or disabled. Combinations are not allowed. pinName:"
                                    + pinRec->GetPinName() + " is disabled. pinName:" + pinRec1st->GetPinName() + " is enabled", getName());
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    status = false;
                    break;
                }
                continue; // eyeMeasure was disabled, no need to continue the eyeMeasure test point check.
            }
            // Grab the pin sequence object
            HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = _pinSequences[pinSeqIndex];
//          if ((pinSequence -> isAttributePresent(HSIO_ATTR_EYE_MEASURE)) == true) { // check pin with/without attribute due to SD limitation
            int instance = Loop_RX4.GetInstance();
            int size = hsioEyeMeasureTimePtr->GetCache(instance).GetSize();
            if (testPointSize == -1) {
                testPointSize = size; // save the size of the 1st eyeMeasure active Rx channel
                pinRec1st = pinRec;
                if ( eyeMeasureDisabled ) {
                    EV_String errorStr;
                    errorStr.sprintf("Failed to start sequence '%s'. All Rx Pins Eye Measure setups must be enabled or disabled. Combinations are not allowed. pinName:"
                                    + pinRecDisabled1St->GetPinName() + " is disabled. pinName:" + pinRec1st->GetPinName() + " is enabled", getName());
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    status = false;
                    break;
                }
            }
            else {
                if (testPointSize != size) {
                    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_CAPTURE_SEQUENCE::start () - Failed to start sequence.  RX has mixed Eye Measure set ups for multiple lanes on the same half of the HSIO instument.");
                    EV_String errorStr;
                    errorStr.sprintf("Failed to start sequence '%s'. Mixed Eye Measure set ups with different test point size for multiple lanes are not allowed. pinName:"
                                    + pinRec1st->GetPinName() + " numberOfTestPoint:%d, pinName:" + pinRec->GetPinName() + " numberOfTestPoint:%d",
                                      getName(), testPointSize, size);
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    status = false;
                    break;
                } // end of if size not equal
            } // end of else
            if ((pinSequence -> isAttributePresent(HSIO_ATTR_EYE_MEASURE)) == false) {
                EV_String errorStr;
                errorStr.sprintf("Failed to start sequence '%s'. pinName:" + pinRec->GetPinName() + " has no EYEMASK segment attribute but it is eyeMeasure active", getName());
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
                break;
            }
        } // end of all Rx while loop
        if (status == false) {
            return (status);
        }
    } // end of eyeMask attribute

    bool primeSdram = false;
    HSIO_COMPACQ_MODE_TYPE sdramUsage = getSdramUsage ();
    if (sdramUsage == HSIO_COMPACQ_MODE_TYPE_COMPARE) {
        // Configure the SDRAM for RX compare. This also
        // primes the SD with the SDRAM starting point,
        // and is required because the seg index pointer
        // only works for BRAM.
        HsioUtilities::configRxCmpSdram (iPins, getPatMemAddr ());
        primeSdram = true;
    } else if (sdramUsage == HSIO_COMPACQ_MODE_TYPE_ACQUIRE_SDRAM) {
        // Configure the SDRAM for RX acquire. This also
        // primes the SD with the SDRAM starting point,
        // and is required because the seg index pointer
        // only works for BRAM.
        // Note: Pass (getPatMemSize () * 2) as acquisition size, since its in terms of 10-bit symbols
        HsioUtilities::configRxAcqSdram (iPins, getPatMemAddr (), (getPatMemSize () * 2));
        primeSdram = true;
    } else if (sdramUsage == HSIO_COMPACQ_MODE_TYPE_ACQUIRE_BRAM) {
        // Note: Pass (getBlockMemSize () * 2) as acquisition size, since its in terms of 10-bit symbols
        HsioUtilities::configRxAcqBram (iPins, getBlockMemAddr (), (getBlockMemSize () * 2));
    }

    // Set start address & replication rate
    HsioUtilities::setRxSeqVars (iPins, getSeqMemAddr (), getSubRate ());

    bool disparity = ((getDisparity () != SERDES_DISPARITY_NONE) ? true : false);

    // Set sync key and mask, match key data and mask, disparity and prbsType and compare/acq mode
    iPins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop_RX4 (iPins, HsioIterator::hsio_resource_grp_4_rx);  // fmt004, one write per rx resource
    while ((resource = Loop_RX4.Next ()) != NO_MORE_RESOURCES) {
        const utl_PinSRec *pinRec = Loop_RX4.GetPinSRec();
        int pgid = pinRec -> GetPgid();
        HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = getPinSequence(pgid);

	// set sync key
	const SyncWordRegValueStruct &syncWordRegValue = pinSequence -> getSyncWordRegValue();
        HsioUtilities::setSyncKeyAndMask (resource, syncWordRegValue.SyncKeyRegValue, syncWordRegValue.SyncMaskRegValue);

	// set match key
        int numKeys;
        unsigned32 KeyDataLower[4];
        unsigned32 KeyDataUpper[4];
        unsigned32 KeyMaskLower[4];
        unsigned32 KeyMaskUpper[4];

        pinSequence -> getMatchKeyData (numKeys, KeyDataLower, KeyDataUpper, KeyMaskLower, KeyMaskUpper);
        HsioUtilities::setMatchKeyData (resource, numKeys, KeyDataLower, KeyDataUpper, KeyMaskLower, KeyMaskUpper);

        // Set Prbs Type, disparity, compare/acq mode
        HSIO_PRBS_TYPE prbsSelection = pinSequence -> getPrbsType();
        int prbsSeed = pinSequence -> getPrbsSeed();
        HSIO_COMPACQ_MODE_TYPE compAcqMode = pinSequence -> getCompAcqMode();
        int toggleFirstBit = pinSequence ->getToggleFirstBit ();

        HsioUtilities::setRxPrbsDisparityAndAcqMode (resource, disparity, (int)prbsSelection, prbsSeed, (int)compAcqMode, toggleFirstBit);

    } // while ((resource = Loop_RX4.Next ()) != NO_MORE_RESOURCES)

    // Sequence prime (and start if not triggered).
    if (HsioUtilities::startRxAcqSequence (iPins, Triggered, getName(), primeSdram) == false) {
        status = false;
        return (status);
    } // if (HsioUtilities::startRxAcqSequence (iPins, Triggered) == false)

    // Set the executed sequence cache
    SequenceExecutedPropertyPtr -> SetExecutedSequenceCache (iPins, getName());

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::start (...) = %d", (int)status);
    return (status);
} // HSIO_CAPTURE_SEQUENCE::start ()

// ---------------------------------------------------------------------------

int HSIO_CAPTURE_SEQUENCE::getSeqMemSize () const
{
    return (_pinSequences[0] -> getNumPinSequenceEntries());
} // HSIO_CAPTURE_SEQUENCE::getSeqMemSize ()

// ---------------------------------------------------------------------------

int HSIO_CAPTURE_SEQUENCE::getCaptureWaveformPatMemAddr (const StringS &wavName, int &waveformRptCount)
{
    waveformRptCount = 1; // defaults to repeat count of 1
    // find the waveform with this wavName
    HSIO_WAVEFORM *waveform = hsioWMPtr -> findWaveform (wavName);
    if (waveform == NULL) {
        EV_String errorStr;
        errorStr.sprintf ("Internal error: HSIO waveform '%s' does not exist.", (const char *)(wavName));
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return -1;
    } // if (waveform == NULL)

    // We need to go through the list of Pin Sequences' Pin Entries to find the
    //   waveform.
    int numPinSequences = _pinSequences.size();
    for (int i = 0; i < numPinSequences; i++) {
        HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = _pinSequences [i];
        // Go through the sequence entries and set the flags accordingly
        HSIO_CAPTURE_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
        int currentEntry = 1;
        for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator pinEntryIter ((pinEntryList).begin ()); pinEntryIter != (pinEntryList).end (); ++pinEntryIter) {
            HSIO_CAPTURE_PIN_ENTRY *capturePinEntry = *pinEntryIter;
            if (capturePinEntry != NULL) {
                UTL_WAVEFORM *genericWaveformPtr = capturePinEntry -> _waveformPtr;
                if (genericWaveformPtr != NULL) {
                    HSIO_WAVEFORM *_wfm = hsioWMPtr -> findWaveform (genericWaveformPtr -> GetName ());
                    if ((_wfm != NULL) && (_wfm == waveform)) {
                        // found the waveform in the sequence
                        if (capturePinEntry -> _acquire) {
//                            int entryPatMemOffset = getPinEntryPatMemOffset (currentEntry);
                            int entryPatMemOffset = capturePinEntry->_patMemOffset + capturePinEntry->_srcMemOffset;
                            waveformRptCount = (capturePinEntry -> _repeatCount == 0) ? 1 : capturePinEntry -> _repeatCount;
                            return (getPatMemAddr() + entryPatMemOffset);
                        } // if (captureSeqEntry -> _acquire)
                        else {
                            EV_String errorStr;
                            errorStr.sprintf ("Failed to get waveform memory address for waveform '%s'. Waveform was defined without acquire instruction.", (const char *)(wavName));
                            UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                            return -1;
                        } // else
                    } // if ((_wfm != NULL) && (_wfm == waveform))
                } // if (genericWaveformPtr != NULL)
            } //if (capturePinEntry != NULL)
            currentEntry++;
        } // for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator ...
    } // for (int i = 0; i < numPinSequences; i++)
    EV_String errorStr;
    errorStr.sprintf ("Failed to find waveform '%s' in sequence '%s'.", (const char *)(wavName), (const char *)getName());
    UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return -1;
} // HSIO_CAPTURE_SEQUENCE::getCaptureWaveformPatMemAddr ()

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_SEQUENCE::createPgidToPinSeqIndex (const utl_IPinML &iPins)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::createPgidToPinSeqIndex ()");
    bool status = true;
    int resource = NO_MORE_RESOURCES;
    int idx = 0;
    HsioIterator iter_RX4 (iPins, HsioIterator::hsio_resource_grp_4_rx, UTL::NO_SITES);  // fmt04, four writes per HSIO Lapis
    while ((resource = iter_RX4.Next ()) != NO_MORE_RESOURCES) {
        const utl_PinSRec *pinRec = iter_RX4.GetPinSRec();
        int pgid = pinRec -> GetPgid();
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_SEQUENCE::createPgidToPinSeqIndex () - Pgid = %d, SeqIndexVal = %d", pgid, idx);
        // Create the a pin sequence for this unique pin
        HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = NULL;
        pinSequence = new HSIO_CAPTURE_PIN_SEQUENCE (idx, this);
        if (pinSequence == NULL) {
            status = false;
            EV_String errorStr;
            errorStr.sprintf ("Internal error: Failed to create the pin sequence object for sequence '%s'. Possible cause is running out of virtual memory.", getName ());
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return (status);
        } // if (pinSequence == NULL)
        _pinSequences.push_back (pinSequence);
        // Add this pgid to the map
        _pgidToPinSeqIndex [pgid] = idx;
        idx++;
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_SEQUENCE::createPgidToPinSeqIndex () pin sequence object = 0x%08x", pinSequence);
    } // while ((resource = iter_RX4.Next ()) != -1)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::createPgidToPinSeqIndex () - status = %d", status);
    return (status);
} // HSIO_CAPTURE_SEQUENCE::createPgidToPinSeqIndex()

// ---------------------------------------------------------------------------

int HSIO_CAPTURE_SEQUENCE::getPinSequenceIndex (const int &Pgid)
{
    int seqIndex = -1;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::getPinSequenceIndex () - Pgid = %d", Pgid);
    std::map <int, int>::iterator psiter = _pgidToPinSeqIndex.find (Pgid);
    if (psiter == _pgidToPinSeqIndex.end()) {
        EV_String errorStr;
        errorStr.sprintf ("Internal error in sequence '%s'. Unable to get the pin sequence index.", getName ());
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    } // if (psiter != _pgidToPinSeqIndex.end())
    else {
        seqIndex = (*psiter).second;
    } // else
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::getPinSequenceIndex () - seqIndex = %d", seqIndex);
    return (seqIndex);
} // HSIO_CAPTURE_SEQUENCE::getPinSequenceIndex()

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_SEQUENCE::checkSequenceEntries ()
{
    bool status = true;
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::checkSequenceEntries ()");
    // 1. Number of entries needs to match across all pins
    // 2. Type of entries needs to match across all pins (Size, Rpt, .. Attributes, exclusing _pinMatchWordIndex, _seqMatchWordIndex)
    // 3.
    UTL_SERDES_SEQUENCE *serdesSequencePtr = getSerdesSequence (false);
    const UTL::PinML &sequencePins = serdesSequencePtr -> GetPins ();
    utl_IPinML iPins = UTL_GetInternalPinML (sequencePins);
    iPins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
    HSIO_CAPTURE_PIN_SEQUENCE *firstPinSeq = NULL;
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop_RX4(iPins, HsioIterator::hsio_resource_grp_4_rx, UTL::NO_SITES); // fmt04, four writes per HSIO Lapis
    while (((resource = Loop_RX4.Next()) != NO_MORE_RESOURCES) && (status == true)) {
        const utl_PinSRec *pinRec = Loop_RX4.GetPinSRec();
        int pgid = pinRec -> GetPgid();
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_SEQUENCE::checkSequenceEntries () - Pgid = %d", pgid);
        HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = getPinSequence(pgid);
        if (firstPinSeq == NULL) {
            firstPinSeq = pinSequence;
        } else {
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "......HSIO_CAPTURE_PIN_SEQUENCE::checkSequenceEntries() - Pin Sequence -> 0x%08x vs. Pin Sequence -> 0x%08x", firstPinSeq, pinSequence);
            status &= firstPinSeq -> compare(*pinSequence);
            if (status == true) {
                // set up to compare this last pin sequence with the next pin sequence
                firstPinSeq = pinSequence;
            }
        } // if (firstPinSeq == NULL)
    } // while (((resource = Loop_RX4.Next()) != -1) ...
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::checkSequenceEntries () - status = %d", status);
    return (status);
} // HSIO_CAPTURE_SEQUENCE::checkSequenceEntries()

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_SEQUENCE::createSequenceMatchKeyIndexArray ()
{
    bool status = true;
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::createSequenceMatchKeyIndexArray ()");
    // We need to go through the list of Pin Sequences' Pin Entries to find the
    //   matchKeyIndex.  We also need to check to see if there are only up to 4
    //   unique Match Keys in the sequence.
    int numPinSequences = _pinSequences.size();
    int numSequenceEntries = _pinSequences [0] -> getNumPinSequenceEntries();
    _numSeqMatchKeys = 0;
    int *matchKeyEntry;
    bool matchKeyFound = true;
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_SEQUENCE::createSequenceMatchKeyIndexArray () - numPinSequences = %d, numSequenceEntries = %d", numPinSequences, numSequenceEntries);
    for (int currentSequenceEntryIdx = 0; currentSequenceEntryIdx < numSequenceEntries; currentSequenceEntryIdx++) {
        if (matchKeyFound == true) {
            matchKeyEntry = new int[numPinSequences];
            matchKeyFound = false;
        }
        memset((void *) matchKeyEntry, -1, sizeof(numPinSequences));
        if (getPMKEntryIndex (currentSequenceEntryIdx, matchKeyEntry) == false) {
            continue; // because there was no match key on this entry
        } // if (getPMKEntryIndex (currentSequenceEntryIdx, matchKeyEntry) == false)
        if (isSeqMatchKeyEntryUnique (matchKeyEntry) == false) {
            continue; // because this match key already exists in the array
        } // if (isSeqMatchKeyEntryUnique (matchKeyEntry) == false)
        if (_numSeqMatchKeys < MAX_NUM_SEQUENCE_MATCH_WORDS) {
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_SEQUENCE::createSequenceMatchKeyIndexArray () - we found a unique Match Word.  Now add it to the Array");
            // Copy the matchKeyEntry to the _seqMatchKeyIndexArray
            _seqMatchKeyIndexArray[_numSeqMatchKeys] = matchKeyEntry;
            _numSeqMatchKeys++;
            matchKeyFound = true;
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_SEQUENCE::createSequenceMatchKeyIndexArray () - match key found at entry %d", (currentSequenceEntryIdx + 1));
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_SEQUENCE::createSequenceMatchKeyIndexArray () - total number of match keys %d", _numSeqMatchKeys);
        } // if (_numSeqMatchKeys < MAX_NUM_SEQUENCE_MATCH_WORDS)
        else {
            // The maximum number of Match words has already been defined
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      Error in HSIO_CAPTURE_SEQUENCE::createSequenceMatchKeyIndexArray () - to many match keys found");
            EV_String errorStr;
            errorStr.sprintf ("Error detected in sequence '%s'. Sequence needs %d match keys across all pins of the sequence. Maximum match keys per sequence allowed is %d.", getName (), _numSeqMatchKeys, MAX_NUM_SEQUENCE_MATCH_WORDS);
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            delete []matchKeyEntry;
            return (false);
        } // else
    } // for (int currentSequenceEntryIdx = 0; ...
    if (matchKeyFound == false) {
        delete []matchKeyEntry;
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::createSequenceMatchKeyIndexArray () - status = %d", status);
    return (status);
} // HSIO_CAPTURE_SEQUENCE::createSequenceMatchKeyIndex()

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_SEQUENCE::getPMKEntryIndex (int currentEntryIdx, int *matchKeyEntry)
{
    bool status = true;
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::getPMKEntryIndex () - currentEntryIdx = %d, *matchKeyEntry = 0x08%x", currentEntryIdx, matchKeyEntry);
    int numPinSequences = _pinSequences.size();
    for (int i = 0; i < numPinSequences; i++) {
        HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = _pinSequences[i];
        // Get the entry that we are interested in
        HSIO_CAPTURE_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
        HSIO_CAPTURE_PIN_ENTRY *capturePinEntry = pinEntryList[currentEntryIdx];
        if ((capturePinEntry -> _pinMatchWordIndex) == -1) {
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::getPMKEntryIndex () - status = false");
            return (false);
        } // if ((capturePinEntry -> _pinMatchWordIndex) == -1)
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_1, 0, "        HSIO_CAPTURE_SEQUENCE::getPMKEntryIndex () - pinMatchWordIndex = %d at (matchKeyEntry + %d) -> 0x08%x", capturePinEntry -> _pinMatchWordIndex, i, (matchKeyEntry + i));
        *(matchKeyEntry + i) = capturePinEntry -> _pinMatchWordIndex;
    } // for (int i = 0; i < numPinSequences; i++)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::getPMKEntryIndex () - status = %d", status);
    return (status);
} // HSIO_CAPTURE_SEQUENCE::getPMKEntryIndex()

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_SEQUENCE::isSeqMatchKeyEntryUnique (int *matchKeyEntry)
{
    bool status = true;
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::isSeqMatchKeyEntryUnique () - matchKeyEntry = 0x08%x, numSeqMatchKeys = %d", matchKeyEntry, _numSeqMatchKeys);
    int numPinSequences = _pinSequences.size();
    for (int i = 0; i < _numSeqMatchKeys; i++) {
        int *seqMatchKeyArrayEntry = _seqMatchKeyIndexArray[i];
        bool matchKeyEntryFound = true;
        int pinIdx = 0;
        while ((matchKeyEntryFound == true) && (pinIdx < numPinSequences)) {
            if (*(seqMatchKeyArrayEntry + pinIdx) != *(matchKeyEntry + pinIdx)) {
                // So far it's unique
                matchKeyEntryFound = false;
            } // if ((seqMatchKeyArrayEntry + pinIdx) != (matchKeyEntry + pinIdx))
            pinIdx++;
        } // while ((matchKeyEntryFound == true) && (pinIdx < numPinSequences))
        if (matchKeyEntryFound == true) {
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::isSeqMatchKeyEntryUnique () - entry is not unique");
            return (false);
        } // if (matchKeyEntryFound == true)
    } // for (int i = 0; i < _numSeqMatchKeys; i++)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::isSeqMatchKeyEntryUnique () - status = %d", status);
    return (status);
} // HSIO_CAPTURE_SEQUENCE::isSeqMatchKeyEntryUnique()

// ---------------------------------------------------------------------------

HSIO_CAPTURE_PIN_SEQUENCE *HSIO_CAPTURE_SEQUENCE::getPinSequence (int &Pgid)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::getPinSequence () Pgid = %d", Pgid);
    int seqIndex = getPinSequenceIndex (Pgid);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::getPinSequence () - Pin Sequence -> 0x%08x, Pin Sequence Index = %d", _pinSequences[seqIndex], seqIndex);
    return (_pinSequences[seqIndex]);
}

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_SEQUENCE::isAcquireWaveformPresent (int seqEntry, UTL_WAVEFORM *genericWaveformPtr)
{
    // We need to go through the list of Pin Sequences' Pin Entries to find the
    //   waveform.
    // Note:  It's valid if the waveform is in the same entry as another pin.
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::isAcquireWaveformPresent () - seqEntry = %d", seqEntry);
    int numPinSequences = _pinSequences.size();
    for (int i = 0; i < numPinSequences; i++) {
        HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = _pinSequences [i];
        // Go through the sequence entries and set the flags accordingly
        HSIO_CAPTURE_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
        int currentEntry = 1;
        for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator pinEntryIter ((pinEntryList).begin ()); pinEntryIter != (pinEntryList).end (); ++pinEntryIter) {
            HSIO_CAPTURE_PIN_ENTRY *capturePinEntry = *pinEntryIter;
            if ((capturePinEntry != NULL) && (currentEntry != seqEntry) && (capturePinEntry -> _acquire)) {
                UTL_WAVEFORM *cseWFPtr = capturePinEntry -> _waveformPtr;
                if ((cseWFPtr != NULL) && (cseWFPtr == genericWaveformPtr)) {
                    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::isAcquireWaveformPresent () - true");
                    return (true);
                } // if ((cseWFPtr != NULL) && ...)
            } // if ((capturePinEntry != NULL) && ...
            currentEntry++;
        } // for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator iter ...
    } // for (int i = 0; i < numPinSequences; i++)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::isAcquireWaveformPresent () - false");
    return (false);
} // HSIO_CAPTURE_SEQUENCE::isAcquireWaveformPresent()

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_SEQUENCE::setPinEntrySeqMatchWordIndex()
{
    bool status = true;
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::setPinEntrySeqMatchWordIndex ()");
    int numPinSequences = _pinSequences.size();
    int numSequenceEntries = _pinSequences [0] -> getNumPinSequenceEntries();
    int *matchKeyEntry = new int[numPinSequences];
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CAPTURE_SEQUENCE::setPinEntrySeqMatchWordIndex () - numPinSequences = %d, numSequenceEntries = %d", numPinSequences, numSequenceEntries);
    for (int currentEntryIdx = 0; currentEntryIdx < numSequenceEntries; currentEntryIdx++) {
        if (getPMKEntryIndex (currentEntryIdx, matchKeyEntry) == false) {
            continue; // because there was no match key on this entry
        } // if (getPMKEntryIndex (currentEntryIdx, matchKeyEntry) == false)
        // Now that we have the Entry for the match Keys, find the Sequence match key index
        //   that the pin match key is for.
        int sequenceMatchKeyIndex = getSequenceMatchKeyIndex (matchKeyEntry);
        if (sequenceMatchKeyIndex == -1) {
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::setPinEntrySeqMatchWordIndex () - status = false");
            return (false);
        }
        // Now go through the Pin Sequences and set all the seqMatchWordIndex to the sequenceMatchKeyIndex
        //   for the sequence entry
        for (int i = 0; i < numPinSequences; i++) {
            HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = _pinSequences[i];
            // Get the entry that we are interested in
            HSIO_CAPTURE_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
            HSIO_CAPTURE_PIN_ENTRY *capturePinEntry = pinEntryList[currentEntryIdx];
            capturePinEntry -> _seqMatchWordIndex = sequenceMatchKeyIndex;
        } // for (int i = 0; i < numPinSequences; i++)
    }
    delete []matchKeyEntry;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::setPinEntrySeqMatchWordIndex () - status = %d", status);
    return (status);
}

// ---------------------------------------------------------------------------

int HSIO_CAPTURE_SEQUENCE::getSequenceMatchKeyIndex (int *matchKeyEntry)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::getSequenceMatchKeyIndex ()");
    int numPinSequences = _pinSequences.size();
    for (int seqMatchKeyIndex = 0; seqMatchKeyIndex < _numSeqMatchKeys; seqMatchKeyIndex++) {
        int *seqMatchKeyArrayEntry = _seqMatchKeyIndexArray[seqMatchKeyIndex];
        bool entryKeyMatches = true;
        int pinIdx = 0;
        while ((entryKeyMatches == true) && (pinIdx < numPinSequences)) {
            if (*(seqMatchKeyArrayEntry + pinIdx) != *(matchKeyEntry + pinIdx)) {
                // So far, no match.  Look at the next one
                entryKeyMatches = false;
            } // if ((seqMatchKeyArrayEntry + pinIdx) != (matchKeyEntry + pinIdx))
            pinIdx++;
        } // while ((entryKeyMatches == true) && (pinIdx < numPinSequences))
        if (entryKeyMatches == true) {
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::getSequenceMatchKeyIndex () - seqMatchKeyIndex = %d", seqMatchKeyIndex);
            return (seqMatchKeyIndex);
        } // if (entryKeyMatches == true)
    } // for (int i = 0; i < _numSeqMatchKeys; i++)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::getSequenceMatchKeyIndex () - Failed to find the sequence match key");
    return (-1);
}

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_SEQUENCE::waitForSequence (const StringS &sequenceName, TMResultM &result)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::waitForSequence ()");
    bool status = true;
    UTL::PinML pins = getPins ();
    utl_IPinML iPins = UTL_GetInternalPinML (pins);
    iPins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));

    SequencerWaitStruct waitSettings;
    waitSettings.track   = false;
    waitSettings.sync    = false;
    waitSettings.acquire = false;
    waitSettings.match   = false;
    // Grab the first Pin Sequence object to get the settings from.
    //   Note:  All Pin Sequences are the same with the exeception of the
    //          pinMatchWordIndex value.
    HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = _pinSequences [0];
    // Go through the sequence entries and set the flags accordingly
    HSIO_CAPTURE_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
    for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator iter ((pinEntryList).begin ()); iter != (pinEntryList).end (); ++iter) {
        HSIO_CAPTURE_PIN_ENTRY *capturePinEntry = *iter;
        if (capturePinEntry != NULL) {
            // Sequence list is not empty.
            waitSettings.track   |= capturePinEntry -> _track;
            waitSettings.sync    |= capturePinEntry -> _sync;
            waitSettings.acquire |= capturePinEntry -> _acquire;
            if ((capturePinEntry -> _seqMatchWordIndex) >= 0) { // Index is 0..3
                waitSettings.match |= true;
            } // if ((capturePinEntry -> _seqMatchWordIndex) != -1)
        } // if (capturePinEntry != NULL)
    } // for (HSIO_CAPTURE_SEQUENCE_ENTRY_LIST::iterator ...
    waitSettings.lastSymbol = getPatMemSize() << 1;
    waitSettings.segAddr = getSeqMemAddr();
    waitSettings.timeout = TimeoutPropertyPtr -> GetCache();
    // Wait for the sequence to end or a timeout.
    status = HsioUtilities::sequenceWaitUntilRxDone (iPins, waitSettings, result);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::waitForSequence () - status = %d", status);
    return (status);
}
// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_SEQUENCE::waitForWaveform (const StringS &waveformName, TMResultM &result)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::waitForWaveform ()");
    bool status = true;
    UTL::PinML pins = getPins ();
    utl_IPinML iPins = UTL_GetInternalPinML (pins);
    iPins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));

    HSIO_WAVEFORM *locateWFPtr = hsioWMPtr -> findWaveform (waveformName);
    if (locateWFPtr == NULL) {
        EV_String errorStr;
        errorStr.sprintf ("Internal error detected in sequence '%s'. waveform '%s' not found.", getName (), (const char *)(waveformName));
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    } // if (locateWFPtr == NULL)

    // Go through each pin sequence and each pin sequence pin entry to find the first occurrence
    //   of the waveform.
    int numPinSequences = _pinSequences.size();
    int waveformEntryLocation = 0;
    int pinSequenceIdx = 0;
    while ((pinSequenceIdx < numPinSequences) && (waveformEntryLocation == 0)) {
        HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = _pinSequences [pinSequenceIdx];
        int entryCount = 1; // Start with the first entry
        // Go through the pin entry list and find the FIRST OCCURRENCE of the waveform name
        HSIO_CAPTURE_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
        for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator pinEntryIter ((pinEntryList).begin()); pinEntryIter != (pinEntryList).end(); ++pinEntryIter, entryCount++) {
            HSIO_CAPTURE_PIN_ENTRY *capturePinEntry = *pinEntryIter;
            if (capturePinEntry != NULL) {
                UTL_WAVEFORM *genericWaveformPtr = capturePinEntry -> _waveformPtr;
                if (genericWaveformPtr != NULL) {
                    HSIO_WAVEFORM *currentWFPtr = hsioWMPtr -> findWaveform (genericWaveformPtr -> GetName());
                    if ((currentWFPtr != NULL) && (currentWFPtr == locateWFPtr)) {
                        // We found the waveform we are interested in.  Keep the entry location where
                        //  we found it.
                        waveformEntryLocation = entryCount;
                        break; // out of the Pin entry list loop
                    } // if ((currentWFPtr != NULL) && (currentWFPtr == locateWFPtr))
                } // if (serdesWaveformPtr != NULL)
            } // if (capturePinEntry != NULL)
        } // for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator pinEntryIter ...
        pinSequenceIdx++;
    } // for (int i = 0; i < numPinSequences; i++)

    if (waveformEntryLocation == 0) {
        // We didn't find the waveform.
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error in HSIO_CAPTURE_SEQUENCE::waitForWaveform () - Unable to locate waveform");
        EV_String errorStr;
        errorStr.sprintf ("Internal error detected in sequence '%s'. Waveform '%s' not found in the sequence.", getName (), (const char *)(locateWFPtr -> getName ()));
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (false);
    }
    // Fill in the settings for only the entry that the waveform is on.  Only the first Pin
    //   Sequence has the settings.
    HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = _pinSequences [0];
    HSIO_CAPTURE_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
    SequencerWaitStruct waitSettings;
    waitSettings.track   = pinEntryList[waveformEntryLocation - 1] -> _track;
    waitSettings.sync    = pinEntryList[waveformEntryLocation - 1] -> _sync;
    waitSettings.acquire = pinEntryList[waveformEntryLocation - 1] -> _acquire;
    if ((pinEntryList[waveformEntryLocation - 1] -> _seqMatchWordIndex) >= 0) { // Index is 0..3
        waitSettings.match = true;
    } // if ((pinEntryList[waveformEntryLocation - 1] -> _seqMatchWordIndex) != -1)
    else {
        waitSettings.match = false;
    } // else
    waitSettings.lastSymbol = (getPatMemAddr() +
                               pinEntryList[waveformEntryLocation - 1] -> _patMemOffset  +
                               pinEntryList[waveformEntryLocation - 1] -> _symbolCount) << 1;
    waitSettings.segAddr = getSeqMemAddr() + waveformEntryLocation - 1;
    waitSettings.timeout = TimeoutPropertyPtr -> GetCache();

    // Wait for the sequence to end or a timeout.
    status = HsioUtilities::waveformWaitUntilRxDone (iPins, waitSettings, result);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::waitForWaveform () - status = %d", status);
    return (status);
}

// ---------------------------------------------------------------------------

HSIO_COMPACQ_MODE_TYPE HSIO_CAPTURE_SEQUENCE::getSdramUsage ()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::getSdramUsage ()");
    // Go through each pin and determine if the SDRAM is being used.
    int numPinSequences = _pinSequences.size();
    for (int i = 0; i < numPinSequences; i++) {
        HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = _pinSequences [i];
        HSIO_COMPACQ_MODE_TYPE pinUsage = pinSequence -> getCompAcqMode ();
        if (pinUsage != HSIO_COMPACQ_MODE_TYPE_NONE) {
            // The sdram is being used
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::getSdramUsage () - usage = %d", pinUsage);
            return (pinUsage);
        }
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::getSdramUsage () - usage = %d", HSIO_COMPACQ_MODE_TYPE_NONE);
    return (HSIO_COMPACQ_MODE_TYPE_NONE);
}

// ---------------------------------------------------------------------------

bool HSIO_CAPTURE_SEQUENCE::orderSdramResources ()
{
    bool status = true;
    int numPinSequences = _pinSequences.size();
    int numPinEntries = _pinSequences [0] -> getNumPinSequenceEntries();

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::orderSdramResources () - numPinSequences = %d, numPinEntries = %d", numPinSequences, numPinEntries);

    int patMemSize = 0;
    for (int pinIdx = 0; pinIdx < numPinEntries; pinIdx++) {
        int symbolSpaceSize = 0;
        for (int seqIdx = 0; seqIdx < numPinSequences; seqIdx++) {
            HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = _pinSequences[seqIdx];
            HSIO_CAPTURE_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
            HSIO_CAPTURE_PIN_ENTRY *pinEntry = pinEntryList[pinIdx];

            if (pinEntry->_dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) {
                pinEntry->_patMemOffset = patMemSize;
                int mem_repeat_size_count = pinEntry->_repeatCount;
                if (mem_repeat_size_count == 0) { // For infinite rpt, count the memory repeat size as 1
                    mem_repeat_size_count = 1;
                } // if (mem_repeat_size_count == 0)
                symbolSpaceSize = (pinEntry->_symbolCount >> 1) * mem_repeat_size_count;
            }
        }
        patMemSize += symbolSpaceSize;
    } // for (int i = 0; i < numPinSequences; i++)

    setPatMemSize(patMemSize); // set memory usage

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::orderSdramResources () - status = %d", status);
    return (status);
} // HSIO_CAPTURE_SEQUENCE::assignOrderSdramResources()


// ---------------------------------------------------------------------------

int HSIO_CAPTURE_SEQUENCE::getBlockMemAddr ()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::getBlockMemAddr ()");
    // Go through each pin and determine if the BRAM is being used.  Any pin using block memory will have the start address
    int numPinSequences = _pinSequences.size();
    for (int i = 0; i < numPinSequences; i++) {
        HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = _pinSequences [i];
        HSIO_COMPACQ_MODE_TYPE pinUsage = pinSequence -> getCompAcqMode ();
        if (pinUsage == HSIO_COMPACQ_MODE_TYPE_ACQUIRE_BRAM) {
            // The bram is being used. Find the first entry that uses it and get the address.
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "      HSIO_CAPTURE_SEQUENCE::getBlockMemAddr () - Pin is being used to Acquire in Bram");
            HSIO_CAPTURE_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
            int entryIndex = 0;
            for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator iter ((pinEntryList).begin ()); iter != (pinEntryList).end (); ++iter, entryIndex++) {
                // Go through each pin entry.
                HSIO_CAPTURE_PIN_ENTRY *capturePinEntry = *iter;
                if (capturePinEntry != NULL) {
                    HSIO_WAVEFORM *hsioWFPtr = hsioWMPtr -> findWaveform (capturePinEntry -> _waveformPtr -> GetName ());
                    if (hsioWFPtr != NULL) {
                        if (capturePinEntry -> _acquire == true) {
                            // This is the entry that is being used to acquire.  Get the address of the waveform
                            int blkAddr = hsioWFPtr -> getWaveformDataAddress();
                            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::getBlockMemAddr () = 0x%08x", blkAddr);
                            return (blkAddr);
                        } // if (capturePinEntry -> _acquire == true)
                    } // if (hsioWFPtr != NULL)
                } // if (capturePinEntry != NULL)
            } // for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator ...
        } // if (pinUsage == HSIO_COMPACQ_MODE_TYPE_ACQUIRE_BRAM)
    } // for (int i = 0; i < numPinSequences; i++)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::getBlockMemAddr () = -1");
    return (-1);
} // HSIO_CAPTURE_SEQUENCE::getBlockMemAddr ()

// ---------------------------------------------------------------------------
//   Return the Block memory size that is being used for this sequence.

int HSIO_CAPTURE_SEQUENCE::getBlockMemSize ()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CAPTURE_SEQUENCE::getBlockMemSize ()");
    // Go through each pin and determine if the BRAM is being used.  Any pin using block memory will have the size
    int numPinSequences = _pinSequences.size();
    int blkSize = 0;
    for (int i = 0; i < numPinSequences; i++) {
        HSIO_CAPTURE_PIN_SEQUENCE *pinSequence = _pinSequences [i];
        HSIO_COMPACQ_MODE_TYPE pinUsage = pinSequence -> getCompAcqMode ();
        if (pinUsage == HSIO_COMPACQ_MODE_TYPE_ACQUIRE_BRAM) {
            // The bram is being used. Find the first entry that uses it and get the address.
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "      HSIO_CAPTURE_SEQUENCE::getBlockMemSize () - Pin is being used to Acquire in Bram");
            HSIO_CAPTURE_PIN_ENTRY_LIST pinEntryList = *(pinSequence -> getPinEntryList());
            int entryIndex = 0;
            for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator iter ((pinEntryList).begin ()); iter != (pinEntryList).end (); ++iter, entryIndex++) {
                // Go through each pin entry.
                HSIO_CAPTURE_PIN_ENTRY *capturePinEntry = *iter;
                if (capturePinEntry != NULL) {
                    HSIO_WAVEFORM *hsioWFPtr = hsioWMPtr -> findWaveform (capturePinEntry -> _waveformPtr -> GetName ());
                    if (hsioWFPtr != NULL) {
                        if (capturePinEntry -> _acquire == true) {
                            // This is the entry that is being used to acquire.  Get the size of the Block Ram that is being used
                            int entrySize = (hsioWFPtr -> getNumSymbols ()) / 2;
                            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "      HSIO_CAPTURE_SEQUENCE::getBlockMemSize () = Entry %d size is %d", entryIndex, entrySize);
                            blkSize += entrySize;
                        } // if (capturePinEntry -> _acquire == true)
                    } // if (hsioWFPtr != NULL)
                } // if (capturePinEntry != NULL)
            } // for (HSIO_CAPTURE_PIN_ENTRY_LIST::iterator ...
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::getBlockMemSize () = %d", blkSize);
            return (blkSize);
        } // if (pinUsage == HSIO_COMPACQ_MODE_TYPE_ACQUIRE_BRAM)
    } // for (int i = 0; i < numPinSequences; i++)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CAPTURE_SEQUENCE::getBlockMemSize () = 0");
    return (blkSize);
} // HSIO_CAPTURE_SEQUENCE::getBlockMemSize ()

// ---------------------------------------------------------------------------

void HSIO_CAPTURE_SEQUENCE::setExternalRamType (HSIO_EXTERNAL_RAM_TYPE &extRamType)
{
    _extRamType = extRamType;
} // HSIO_CAPTURE_SEQUENCE::setExternalRamType ()


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

HSIO_SEQUENCE_MANAGER *HSIO_SEQUENCE_MANAGER::_instance = NULL;    // static singleton pointer

// ---------------------------------------------------------------------------

HSIO_SEQUENCE_MANAGER::HSIO_SEQUENCE_MANAGER () :
    _sequences (),
    _seqBeingDefined (NULL)
{
    // Intentionally kept blank
} // HSIO_SEQUENCE_MANAGER::HSIO_SEQUENCE_MANAGER ()

// ---------------------------------------------------------------------------

HSIO_SEQUENCE_MANAGER::~HSIO_SEQUENCE_MANAGER ()
{
    removeAllSequences ();
} // HSIO_SEQUENCE_MANAGER::~HSIO_SEQUENCE_MANAGER ()

// ---------------------------------------------------------------------------

// returns singleton instance
HSIO_SEQUENCE_MANAGER *HSIO_SEQUENCE_MANAGER::getInstance ()
{
    if (HSIO_SEQUENCE_MANAGER::_instance == NULL) {
        HSIO_SEQUENCE_MANAGER::_instance = new HSIO_SEQUENCE_MANAGER ();
    } // if (HSIO_SEQUENCE_MANAGER::_instance == NULL)
    return (HSIO_SEQUENCE_MANAGER::_instance);
} // HSIO_SEQUENCE_MANAGER::getInstance ()

// ---------------------------------------------------------------------------

HSIO_SEQUENCE *HSIO_SEQUENCE_MANAGER::addSendSequence (const StringS &sequenceName)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEQUENCE_MANAGER::addSendSequence (sequenceName = %s)", (const char *)(sequenceName));
    const char *name = (const char *)sequenceName;
    if ((name == NULL) || (strlen (name) == 0)) return (NULL);

    // Ensure no nesting of sequence definitions
    const HSIO_SEQUENCE *defined_seq = getSeqBeingDefined ();
    if (defined_seq != NULL) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_SEQUENCE_MANAGER::addSendSequence (...): (getSeqBeingDefined () != NULL)");
        EV_String errorStr;
        errorStr.sprintf ("Error: Can not start defining a new sequence '%s' before completion of the last sequence '%s'.", name, defined_seq -> getName ());
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString ());
        return (NULL);
    } // if (defined_seq != NULL)

    // if a sequence with this sequenceName already exists, delete it
    HSIO_SequenceMap::iterator itr = _sequences.find (name);
    if (itr != _sequences.end ()) {
        delete (itr -> second);
        _sequences.erase (itr);
    } // if (itr != _sequences.end ())

    // add new one
    HSIO_SEQUENCE *sequence = new HSIO_SEND_SEQUENCE (sequenceName);
    if (sequence == NULL) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_SEQUENCE_MANAGER::addSendSequence (...): (sequence == NULL)");
        EV_String errorStr;
        errorStr.sprintf ("Internal error detected for sequence '%s'. Failed to create sequence. Possible cause is running out of virtual memory.", name);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (NULL);
    } // if (sequence == NULL)

    _sequences[name] = sequence;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEQUENCE_MANAGER::addSendSequence (...) = 0x%08x", sequence);
    return (sequence);
} // HSIO_SEQUENCE_MANAGER::addSendSequence

// ---------------------------------------------------------------------------

HSIO_SEQUENCE *HSIO_SEQUENCE_MANAGER::addCaptureSequence (const StringS &sequenceName)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEQUENCE_MANAGER::addCaptureSequence (sequenceName = %s)", (const char *)(sequenceName));
    const char *name = (const char *)sequenceName;
    if ((name == NULL) || (strlen (name) == 0)) return (NULL);

    // Ensure no nesting of sequence definitions
    const HSIO_SEQUENCE *defined_seq = getSeqBeingDefined ();
    if (defined_seq != NULL) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_SEQUENCE_MANAGER::addCaptureSequence (...): (getSeqBeingDefined () != NULL)");
        EV_String errorStr;
        errorStr.sprintf ("Error: Can not start defining a new sequence '%s' before completion of the last sequence '%s'.", name, defined_seq -> getName ());
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString ());
        return (NULL);
    } // if (defined_seq != NULL)

    // if a sequence with this sequenceName already exists, delete it
    HSIO_SequenceMap::iterator itr = _sequences.find (name);
    if (itr != _sequences.end ()) {
        delete (itr -> second);
        _sequences.erase (itr);
    } // if (itr != _sequences.end ())

    // add new one
    HSIO_SEQUENCE *sequence = new HSIO_CAPTURE_SEQUENCE (sequenceName);
    if (sequence == NULL) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "Error HSIO_SEQUENCE_MANAGER::addCaptureSequence (...): (sequence == NULL)");
        EV_String errorStr;
        errorStr.sprintf ("Internal error detected for sequence '%s'. Failed to create sequence. Possible cause is running out of virtual memory.", name);
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return (NULL);
    } // if (sequence == NULL)

    _sequences[name] = sequence;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEQUENCE_MANAGER::addCaptureSequence (...) = 0x%08x", sequence);
    return (sequence);
} // HSIO_SEQUENCE_MANAGER::addCaptureSequence ()

// ---------------------------------------------------------------------------

bool HSIO_SEQUENCE_MANAGER::endSequenceDefinition (const StringS &sequenceName)
{
    bool status = true;
    HSIO_SEQUENCE *sequencePtr = findSequence (sequenceName);
    if (sequencePtr != NULL) {
        status &= sequencePtr -> endSequenceDefinition ();
    } // if (sequencePtr != NULL)
    return (status);
} // HSIO_SEQUENCE_MANAGER::endSequenceDefinition ()

// ---------------------------------------------------------------------------

// find the HSIO_SEQUENCE with this name, if any
HSIO_SEQUENCE *HSIO_SEQUENCE_MANAGER::findSequence (const StringS &sequenceName) const
{
    HSIO_SequenceMap::const_iterator itr = _sequences.find ((const char *)sequenceName);
    if (itr != _sequences.end ()) {
        return (itr -> second);
    } // if (itr != _sequences.end ())
    return (NULL);
} // HSIO_SEQUENCE_MANAGER::findSequence ()

// ---------------------------------------------------------------------------
// remove the sequence with this name.
bool HSIO_SEQUENCE_MANAGER::removeSequence (const StringS &sequenceName)
{
    bool status = false;
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEQUENCE_MANAGER::removeSequence (sequenceName = %s)", (const char *)(sequenceName));
    HSIO_SequenceMap::iterator itr = _sequences.find ((const char *)sequenceName);
    if (itr != _sequences.end ()) {
        status = true;
        HSIO_SEQUENCE *seq = itr -> second;
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEQUENCE_MANAGER::removeSequence (...), seq = 0x%08x (%s)", seq, seq -> getName ());
        // remove the sequence itself
        delete (seq);
        seq = NULL;
        _sequences.erase (itr);
    } // if (itr != _sequences.end ())
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEQUENCE_MANAGER::removeSequence (...) = %d", status);
    return (status);
} // HSIO_SEQUENCE_MANAGER::removeSequence ()

// ---------------------------------------------------------------------------

// remove all sequences in the map.
bool HSIO_SEQUENCE_MANAGER::removeAllSequences ()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEQUENCE_MANAGER::removeAllSequences ()");
    bool status = true;
    int deleted_sequence_counter = 0;
    for (HSIO_SequenceMap::iterator itr = _sequences.begin (); itr != _sequences.end (); ++itr) {
        HSIO_SEQUENCE *seq = itr -> second;
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEQUENCE_MANAGER::removeAllSequences (...), seq = 0x%08x (%s)", seq, seq -> getName ());
        deleted_sequence_counter++;
        delete (seq);
        seq = NULL;
    } // for (HSIO_SequenceMap::iterator itr = _sequences.begin (); ...)
    _sequences.clear ();

    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEQUENCE_MANAGER::removeAllSequences (deleted_sequence_counter = %d) = %d", deleted_sequence_counter, status);
    return (status);
} // HSIO_SEQUENCE_MANAGER::removeAllSequences ()

// ---------------------------------------------------------------------------

// stop the sequence with this name or stop all the sequence.
bool HSIO_SEQUENCE_MANAGER::stopSequence (const StringS &sequenceName, bool all)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEQUENCE_MANAGER::stopSequence (name = %s, all = %d)", (const char *)(sequenceName), (int)all);
    UTL::PinML stop_seq_pins;
    if (all == true) {
        static UTL::PinML CompositeSequencePinML;
        // Clear the PinML before filling with all the sequences Pins
        CompositeSequencePinML.Erase ();
        int num_hsio_sequences = getNumSequences ();
        for (int seq_index = 0; seq_index < num_hsio_sequences; seq_index++) {
            const HSIO_SEQUENCE *hsioSeqPtr = getSequence (seq_index);
            if (hsioSeqPtr != NULL) {
                CompositeSequencePinML += hsioSeqPtr -> getPins ();
            } // if (hsioSeqPtr != NULL)
        } // for (int seq_index = 0; ...)
        stop_seq_pins = CompositeSequencePinML;
    } // if (all == true)
    else {
        HSIO_SEQUENCE *hsioSeqPtr = findSequence (sequenceName);
        if (hsioSeqPtr != NULL) {
            stop_seq_pins = hsioSeqPtr -> getPins ();
        } // if (hsioSeqPtr != NULL)
    } // else part of if (all == true)
    // Call the stop sequencer driver for given stop_seq_pins
    utl_IPinML stop_seq_ipins = UTL_GetInternalPinML (stop_seq_pins);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_1, 0, "Inside HSIO_SEQUENCE_MANAGER::stopSequence (...), stop_seq_ipins = %d", stop_seq_ipins.GetPgid ());
    stop_seq_ipins.SetFilter (utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
    bool stop_driver_status = HsioUtilities::stopSequences (stop_seq_ipins, sequenceName);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEQUENCE_MANAGER::stopSequence (...) = %d", (int)(stop_driver_status == 0));
    return (stop_driver_status);
} // HSIO_SEQUENCE_MANAGER::stopSequence ()

// ---------------------------------------------------------------------------

// start the sequence with this name (either triggered or immediate)
bool HSIO_SEQUENCE_MANAGER::startSequence (const StringS &sequenceName, const BoolS &Triggered)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEQUENCE_MANAGER::startSequence (sequenceName = %s, Triggered = %d)", (const char *)sequenceName, (int)Triggered);
    bool status = false;
    HSIO_SEQUENCE *hsioSeqPtr = findSequence (sequenceName);
    if (hsioSeqPtr != NULL) {
        status = hsioSeqPtr -> start (Triggered);
        if( status == false ) {
            // Fail to start SD busy for some reason. Stop all sequences.
            stopSequence (sequenceName, false);
        }

    } // if (hsioSeqPtr != NULL)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEQUENCE_MANAGER::startSequence (...) = %d", (int)status);
    return (status);
} // HSIO_SEQUENCE_MANAGER::startSequence ()

// ---------------------------------------------------------------------------

// wait for the sequence to end with this name
bool HSIO_SEQUENCE_MANAGER::waitSequence (const StringS &sequenceName, TMResultM &result)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEQUENCE_MANAGER::waitSequence (sequenceName = %s)", (const char *)sequenceName);
    bool status = false;
    HSIO_SEQUENCE *hsioSeqPtr = findSequence (sequenceName);
    if (hsioSeqPtr != NULL) {
        status = hsioSeqPtr -> waitForSequence (sequenceName, result);
    } // if (hsioSeqPtr != NULL)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEQUENCE_MANAGER::waitSequence (...) = %d", (int)status);
    return (status);
} // HSIO_SEQUENCE_MANAGER::waitSequence ()

// ---------------------------------------------------------------------------

bool HSIO_SEQUENCE_MANAGER::waitSequence (const StringS &sequenceName, const StringS &waveformName, TMResultM &result)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_SEQUENCE_MANAGER::waitSequence (sequenceName = %s, waveformName = %s)", (const char *)sequenceName, (const char *)waveformName);
    bool status = false;
    HSIO_SEQUENCE *hsioSeqPtr = findSequence (sequenceName);
    if (hsioSeqPtr != NULL) {
        status = hsioSeqPtr -> waitForWaveform (waveformName, result);
    } // if (hsioSeqPtr != NULL)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_SEQUENCE_MANAGER::waitSequence (...) = %d", (int)status);
    return (status);
} // HSIO_SEQUENCE_MANAGER::waitSequence ()

// ---------------------------------------------------------------------------

// void debugDump (FILE* fp = stderr, int indent = 0) const;

// ---------------------------------------------------------------------------

void HSIO_SEQUENCE_MANAGER::setSeqBeingDefined (const HSIO_SEQUENCE *seq)
{
    _seqBeingDefined = seq;
} // HSIO_SEQUENCE_MANAGER::setSeqBeingDefined ()

// ---------------------------------------------------------------------------

const HSIO_SEQUENCE *HSIO_SEQUENCE_MANAGER::getSeqBeingDefined () const
{
    return (_seqBeingDefined);
} // HSIO_SEQUENCE_MANAGER::getSeqBeingDefined ()

// ---------------------------------------------------------------------------

int HSIO_SEQUENCE_MANAGER::getNumSequences () const
{
    return (_sequences.size ());
} // HSIO_SEQUENCE_MANAGER::getNumSequences ()

// ---------------------------------------------------------------------------

const HSIO_SEQUENCE *HSIO_SEQUENCE_MANAGER::getSequence (const int index) const
{
    int idx = 0;
    for (HSIO_SequenceMap::const_iterator itr = _sequences.begin (); itr != _sequences.end (); ++idx, ++itr) {
        if (idx == index) {
            return (itr -> second);
        } // if (idx == index)
    } // for (int idx = 0, HSIO_SequenceMap::const_iterator itr = _sequences.begin (); ...)
    return (NULL);
} // HSIO_SEQUENCE_MANAGER::getSequence ()

// ---------------------------------------------------------------------------

// const HSIO_SEQUENCE *findSeqWithPgidAndSeqAddr (const EV_Pgid &pgid, int seq_addr);

// ---------------------------------------------------------------------------

