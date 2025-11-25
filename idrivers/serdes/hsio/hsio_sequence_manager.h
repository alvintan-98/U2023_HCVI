#ifndef HSIO_SEQUENCE_MANAGER_H
#define HSIO_SEQUENCE_MANAGER_H

#include <UnisonDriver.h>
#include "evx_typedefs.hxx"

// ---------------------------------------------------------------------------

// Forward declaration
class HSIO_WAVEFORM;
class HSIO_SEQUENCE;
class HSIO_SEND_PIN_ENTRY;
class HSIO_SEND_PIN_SEQUENCE;
class HSIO_SEND_SEQUENCE;
class HSIO_CAPTURE_PIN_ENTRY;
class HSIO_CAPTURE_PIN_SEQUENCE;
class HSIO_CAPTURE_SEQUENCE;
class HSIO_SEQUENCE_MANAGER;

typedef std::vector<UTL_SERDES_WAVEFORM *> UtlSerdesWaveformList;

// ---------------------------------------------------------------------------

// Struct which identifies the flags used by wait.
struct SequencerWaitStruct {
    bool track;                 // whether we are tracking
    bool sync;                  // whether we are looking for a sync
    bool match;                 // whether we are doing a match word
    bool acquire;               // whether we are acquiring data
    int lastSymbol;           // the maximum amount of data to acquire
    int segAddr;              // the segment address to look for when we are in match word
    double timeout;             // the timeout value to wait

}; // struct SequencerWaitStruct

// HSIO Data source selections
enum HSIO_DATA_SOURCE_TYPE {
    HSIO_DATA_SOURCE_TYPE_BRAM,
    HSIO_DATA_SOURCE_TYPE_PRBS,
    HSIO_DATA_SOURCE_TYPE_TOGGLE,
    HSIO_DATA_SOURCE_TYPE_ALL_ONE,
    HSIO_DATA_SOURCE_TYPE_ALL_ZERO,
    HSIO_DATA_SOURCE_TYPE_K28_5,
    HSIO_DATA_SOURCE_TYPE_SDRAM,
    HSIO_DATA_SOURCE_UNDEFINED
};
#define HSIO_TX_DATA_SOURCE_MAX 16

// Set bit 0x10 for inverted PRBS patterns
#define HSIO_PRBS_INVERT 0x10
enum HSIO_PRBS_TYPE {
    HSIO_PRBS_TYPE_PRBS7 = 0x00,
    HSIO_PRBS_TYPE_PRBS15 = 0x01,
    HSIO_PRBS_TYPE_PRBS23 = 0x02,
    HSIO_PRBS_TYPE_PRBS31 = 0x03,
    HSIO_PRBS_TYPE_PRBS7_INV = HSIO_PRBS_INVERT | HSIO_PRBS_TYPE_PRBS7,
    HSIO_PRBS_TYPE_PRBS15_INV = HSIO_PRBS_INVERT | HSIO_PRBS_TYPE_PRBS15,
    HSIO_PRBS_TYPE_PRBS23_INV = HSIO_PRBS_INVERT | HSIO_PRBS_TYPE_PRBS23,
    HSIO_PRBS_TYPE_PRBS31_INV = HSIO_PRBS_INVERT | HSIO_PRBS_TYPE_PRBS31,
    HSIO_PRBS_TYPE_NONE = 0x100
};

enum HSIO_COMPACQ_MODE_TYPE {
    HSIO_COMPACQ_MODE_TYPE_COMPARE,
    HSIO_COMPACQ_MODE_TYPE_ACQUIRE_BRAM,
    HSIO_COMPACQ_MODE_TYPE_ACQUIRE_SDRAM,
    HSIO_COMPACQ_MODE_TYPE_NONE
};

enum HSIO_EXTERNAL_RAM_TYPE {
    HSIO_EXTERNAL_RAM_TYPE_BRAM,
    HSIO_EXTERNAL_RAM_TYPE_SDRAM,
    HSIO_EXTERNAL_RAM_TYPE_NONE
};

enum HSIO_ATTR_TYPE {
    HSIO_ATTR_EYE_MEASURE = 0
};

struct SyncWordRegValueStruct {
    int SyncKeyRegValue;
    int SyncMaskRegValue;
    SyncWordRegValueStruct():SyncKeyRegValue(0), SyncMaskRegValue(0) {}
    SyncWordRegValueStruct(int key, int mask):SyncKeyRegValue(key), SyncMaskRegValue(mask) {}
};

// ---------------------------------------------------------------------------

//
// This class holds the data from serdes sequence definition
//

class HSIO_SEQUENCE {

public:
    enum HSIO_SequenceType {
	HSIO_SEQUENCE_TYPE_SEND,
	HSIO_SEQUENCE_TYPE_CAPTURE
    };

    HSIO_SEQUENCE (HSIO_SequenceType seqType, const StringS &sequenceName);
    virtual ~HSIO_SEQUENCE ();

    HSIO_SEQUENCE::HSIO_SequenceType getSequenceType () const;
    const char *getName () const;
    const UTL::PinML getPins () const;
    SERDES_DISPARITY getDisparity () const;
    void setSubRate (int subRate);
    int getSubRate () const;

    UTL_SERDES_SEQUENCE *getSerdesSequence (bool ReportError = true) const;

    // sequencer memory API
    void setSeqMemPatId (int patId);
    void setSeqMemAddr (int addr);
    int getSeqMemAddr () const;
    virtual int getSeqMemSize () const = 0;

    // pattern memory API
    void setPatMemPatId (int patId);
    int HasDramUsage () const;
    void setPatMemAddr (int addr);
    int getPatMemAddr () const;
    void setPatMemSize (int size);
    int getPatMemSize () const;

/*     virtual bool loadWaveform(const char *wavName,  */
/* 			      const char *match_word, */
/* 			      bool track,  */
/* 			      bool acquire,  */
/* 			      bool out_of_band,	 */
/* 			      bool sync, */
/* 			      bool jitter, */
/* 			      int repeat_count,  */
/* 			      int sub_rate) = 0; */
    virtual bool endSequenceDefinition () = 0;
    virtual bool start (const BoolS &Triggered) = 0;
    virtual int getCaptureWaveformPatMemAddr (const StringS &waveformName, int &waveformRptCount) = 0;
    virtual bool waitForSequence (const StringS &sequenceName, TMResultM &result) = 0;
    virtual bool waitForWaveform (const StringS &waveformName, TMResultM &result) = 0;
/*     virtual void debugDump (FILE* fpi = stderr, int indent = 0) const = 0; */

    void setSeqDefCompleted (bool comp);
    bool getSeqDefCompleted () const;

private:
    // no default constructor
    HSIO_SEQUENCE ();

    // no default copy constructor and default assignment operator
    HSIO_SEQUENCE (const HSIO_SEQUENCE &other);
    HSIO_SEQUENCE & operator=(const HSIO_SEQUENCE &other);

    // for sequence definition
    HSIO_SequenceType _seqType;   // type of the sequencer
    std::string _sequenceName;    // name of the sequence (unique for search)
    int _subRate;                 // 0 is illegal; 1 or larger is legal
    int _seqMemPatId;             // identifier for the allocated sequencer
    int _seqMemAddr;              // starting address of the sequencer
    int _patMemPatId;             // identifier for the SDRAM memory used by the sequencer
    int _patMemAddr;              // starting address of the SDRAM memory
    int _patMemSize;              // size of the SDRAM memory used
    bool _seqDefCompleted;        // status flag of the sequencer
}; // class HSIO_SEQUENCE

// ---------------------------------------------------------------------------
//
// This class holds sequence entry settings for a pin
//
class HSIO_SEND_PIN_ENTRY {
public:
//    UtlSerdesWaveformList _sendWaveform;
    bool _outOfBand;
    bool _jitter;
    bool _useSubRate;
    unsigned int _symbolCount;
    int _repeatCount;
    int _patMemOffset;
    int _srcMemOffset;
    UTL_WAVEFORM* _waveformPtr;         // Waveform
    int _segmentDataSourceIndex;        // Sequence entry Index to the Data source RAM
    HSIO_DATA_SOURCE_TYPE _dataSource;  // Data source

    HSIO_SEND_PIN_ENTRY (bool outOfBand, bool jitter, bool useSubRate, unsigned int symbolCount, int repeatCount);
    bool compare (const HSIO_SEND_PIN_ENTRY &other, const char *sequenceName);

private:
    // no default constructor
    HSIO_SEND_PIN_ENTRY ();
    // no default copy constructor and default assignment operator
    HSIO_SEND_PIN_ENTRY (const HSIO_SEND_PIN_ENTRY &other);
    HSIO_SEND_PIN_ENTRY &operator= (const HSIO_SEND_PIN_ENTRY &other);
}; // HSIO_SEND_PIN_ENTRY

typedef std::vector<HSIO_SEND_PIN_ENTRY *> HSIO_SEND_PIN_ENTRY_LIST;

// ---------------------------------------------------------------------------
//
// This class holds sequence entries for a pin
//
class HSIO_SEND_PIN_SEQUENCE {
public:
    HSIO_SEND_PIN_SEQUENCE (int pinSequenceId, HSIO_SEND_SEQUENCE *parent);
    ~HSIO_SEND_PIN_SEQUENCE ();
    bool addPinEntry (const SerdesWaveletControlSettingsStruct &serdesWaveletSetting,
                      UTL_WAVEFORM *genericWaveformPtr,
                      int numSymbols,
                      int wavelet_index,
                      const utl_PinSRec *pinRecPtr);
    int processSymbolInstr(const SerdesWaveletControlSettingsStruct &serdesWaveletSetting,
                                            UTL_WAVEFORM *genericWaveformPtr,
                                            int numSymbols,
                                            const utl_PinSRec *pinRecPtr );
    bool setPinEntry(const SerdesWaveletControlSettingsStruct &serdesWaveletSetting,
                      UTL_WAVEFORM *genericWaveformPtr,
                      HSIO_SEND_PIN_ENTRY *sendPinEntry,
                      const utl_PinSRec *pinRecPtr);

    const HSIO_SEND_PIN_ENTRY_LIST *getPinEntryList () const;
    bool compare (const HSIO_SEND_PIN_SEQUENCE &other);
    int getNumPinSequenceEntries ();
    int getPatMemOffset (int sequenceEntryIndex);
    HSIO_PRBS_TYPE getPrbsType () const { return _prbsType; };
    void setPrbsType (HSIO_PRBS_TYPE prbsType);
    int getPrbsSeed () const { return _prbsSeed; };
    void setPrbsSeed (int prbsSeed);
    
    
    int getToggleFirstBit () const { return _toggleFirstBit; };
    void setToggleFirstBit (int firstBit);

private:
    // no default constructor
    HSIO_SEND_PIN_SEQUENCE ();
    // no default copy constructor and default assignment operator
    HSIO_SEND_PIN_SEQUENCE (const HSIO_SEND_PIN_SEQUENCE &other);
    HSIO_SEND_PIN_SEQUENCE &operator= (const HSIO_SEND_PIN_SEQUENCE &other);

    int _pinSequenceId;
    HSIO_SEND_SEQUENCE *_parent;
    HSIO_SEND_PIN_ENTRY_LIST _sendPinEntries;
    HSIO_PRBS_TYPE _prbsType;      // Prbs type for the whole functional run
    int _prbsSeed;
    int _patMemSize;              // size of the SDRAM memory used
    int _toggleFirstBit;          // State of the first bit of the toggle sequence.
}; // HSIO_SEND_PIN_SEQUENCE

//typedef std::vector<HSIO_SEND_PIN_SEQUENCE *> HSIO_SEND_PIN_SEQUENCE_LIST;

// ---------------------------------------------------------------------------
//
// This class holds the data for send serdes sequence definition
//

#define MAX_NUM_SEQUENCE_TX_DATA_SOURCE 16
class HSIO_SEND_SEQUENCE : public HSIO_SEQUENCE {
public:
    HSIO_SEND_SEQUENCE (const StringS &sequenceName);
    virtual ~HSIO_SEND_SEQUENCE ();
    virtual bool endSequenceDefinition ();
    virtual bool start (const BoolS &Triggered);
    virtual int getCaptureWaveformPatMemAddr (const StringS &waveformName, int &waveformRptCount);
    virtual int getSeqMemSize () const;
    virtual bool waitForSequence (const StringS &sequenceName, TMResultM &result);
    virtual bool waitForWaveform (const StringS &waveformName, TMResultM &result);
/*     virtual void debugDump (FILE* fp = stderr, int indent = 0) const; */
/*     virtual bool loadWaveform(const char *wavName,  */

private:
    // no default constructor
    HSIO_SEND_SEQUENCE ();

    // no default copy constructor and default assignment operator
    HSIO_SEND_SEQUENCE (const HSIO_SEND_SEQUENCE &other);
    HSIO_SEND_SEQUENCE &operator= (const HSIO_SEND_SEQUENCE &other);

    bool createPgidToPinSeqIndex (const utl_IPinML &Pins);
    int getPinSequenceIndex (const int &Pgid);
    bool checkSequenceEntries ();
    HSIO_SEND_PIN_SEQUENCE *getPinSequence (int &Pgid);
    bool setSequenceDataSourceSelects ();
    bool getEntryDataSource (int currentEntryIdx, int *dataSourceEntry);
    int isEntryDataSourceUnique (int *dataSourceEntry);
    bool setEntryDataSourceSelect (int currentEntryIdx, int dataSourceSelect);
    void deleteDataSourceTable ();
    bool orderSdramResources (); 

    // Each pin has a record of information in the Sequence
    std::vector <HSIO_SEND_PIN_SEQUENCE *> _pinSequences;

    // Each pin has a zero based index into the record from it's Pgid value
    std::map <int, int> _pgidToPinSeqIndex; // <Pgid, index>

    // A list of the Pins and their individual Data source selection
    int *_seqDataSourceTable[MAX_NUM_SEQUENCE_TX_DATA_SOURCE];
    int _numDataSourceSelects;

    // for sequence definition
//    HSIO_SEND_SEQUENCE_ENTRY_LIST _sendSeqEntries;
}; // class HSIO_SEND_SEQUENCE

// ---------------------------------------------------------------------------

//
// This class holds sequence entry settings for a pin
//
class HSIO_CAPTURE_PIN_ENTRY {
public:
//    UtlSerdesWaveformList _captureWaveform;
    bool _track;
    bool _eyeMask;
    bool _sync;
    bool _acquire;
    bool _compare;
    bool _useSubRate;
    int _pinMatchWordIndex; // For a single pin - 0..3
    int _seqMatchWordIndex; // For the whole sequence - 0..3
    unsigned int _symbolCount;
    int _repeatCount;
    int _patMemOffset;
    int _srcMemOffset;
    UTL_WAVEFORM* _waveformPtr;         // Waveform
    HSIO_DATA_SOURCE_TYPE _dataSource;  // Data source

    HSIO_CAPTURE_PIN_ENTRY (bool track, bool sync, bool acquire, bool useSubRate, int matchWordIndex, unsigned int symbolCount, int repeatCount);
    bool compare (const HSIO_CAPTURE_PIN_ENTRY &other, const char *sequenceName);

private:
    // no default constructor
    HSIO_CAPTURE_PIN_ENTRY ();
    // no default copy constructor and default assignment operator
    HSIO_CAPTURE_PIN_ENTRY (const HSIO_CAPTURE_PIN_ENTRY &other);
    HSIO_CAPTURE_PIN_ENTRY &operator= (const HSIO_CAPTURE_PIN_ENTRY &other);
}; // HSIO_CAPTURE_PIN_ENTRY

typedef std::vector<HSIO_CAPTURE_PIN_ENTRY *> HSIO_CAPTURE_PIN_ENTRY_LIST;

// ---------------------------------------------------------------------------

//
// This class holds sequence entries for a pin
//
class HSIO_CAPTURE_PIN_SEQUENCE {
public:
    HSIO_CAPTURE_PIN_SEQUENCE (int pinSequenceId, HSIO_CAPTURE_SEQUENCE *parent);
    ~HSIO_CAPTURE_PIN_SEQUENCE ();
    bool addPinEntry (const SerdesWaveletControlSettingsStruct &serdesWaveletSetting,
                      UTL_WAVEFORM *genericWaveformPtr,
                      int numSymbols,
                      int wavelet_index,
                      const utl_PinSRec *pinRecPtr);
    int processSymbolInstr(const SerdesWaveletControlSettingsStruct &serdesWaveletSetting,
                                            UTL_WAVEFORM *genericWaveformPtr,
                                            int numSymbols,
                                            int matchIndex,
                                            const utl_PinSRec *pinRecPtr );
    bool setPinEntry(const SerdesWaveletControlSettingsStruct &serdesWaveletSetting,
                        UTL_WAVEFORM *genericWaveformPtr,
                        HSIO_CAPTURE_PIN_ENTRY *sendPinEntry,
                        const utl_PinSRec *pinRecPtr );

    const HSIO_CAPTURE_PIN_ENTRY_LIST *getPinEntryList () const;
    bool compare (const HSIO_CAPTURE_PIN_SEQUENCE &other);
    int getNumPinSequenceEntries ();

    void setSyncWordRegValue(const SyncWordRegValueStruct &val) { _syncWordRegValue = val;}

    const SyncWordRegValueStruct &getSyncWordRegValue() {return _syncWordRegValue; }

    bool getMatchKeyData (int &numKeys,
                          unsigned32 *KeyDataLower,
                          unsigned32 *KeyDataUpper,
                          unsigned32 *KeyMaskLower,
                          unsigned32 *KeyMaskUpper);
    HSIO_PRBS_TYPE getPrbsType () const { return _prbsType; };
    void setPrbsType (HSIO_PRBS_TYPE prbsType);
    int getPrbsSeed () const { return _prbsSeed; };
    void setPrbsSeed (int prbsSeed);
    HSIO_COMPACQ_MODE_TYPE getCompAcqMode () const { return _compAcqMode; };
    void setCompAcqMode (HSIO_COMPACQ_MODE_TYPE compAcqMode);
    int getPatMemOffset (int sequenceEntryIndex);
    

    int getToggleFirstBit () const { return _toggleFirstBit; };
    void setToggleFirstBit (int firstBit);
    bool isAttributePresent (HSIO_ATTR_TYPE setting);
private:
    // no default constructor
    HSIO_CAPTURE_PIN_SEQUENCE ();
    // no default copy constructor and default assignment operator
    HSIO_CAPTURE_PIN_SEQUENCE (const HSIO_CAPTURE_PIN_SEQUENCE &other);
    HSIO_CAPTURE_PIN_SEQUENCE &operator= (const HSIO_CAPTURE_PIN_SEQUENCE &other);

    int addMatchWord (const StringS &MatchWord);

    int _pinSequenceId;
    HSIO_CAPTURE_SEQUENCE *_parent;

    // for sequence definition

    // register value of Sync Key and Sync Mask, converted from a string like "101110010X"
    SyncWordRegValueStruct _syncWordRegValue;

    int _numMatchWords;
    // converted from user string with character 0, 1, x/X, string is up to 40 charactor long
    unsigned int _matchWordsLower[4];
    unsigned int _matchWordsUpper[4];
    unsigned int _matchWordMasksLower[4];
    unsigned int _matchWordMasksUpper[4];
    HSIO_CAPTURE_PIN_ENTRY_LIST _capturePinEntries;
    HSIO_PRBS_TYPE _prbsType;      // Prbs type for the whole functional run
    int _prbsSeed;
    HSIO_COMPACQ_MODE_TYPE _compAcqMode;      // Compare/Acquire mode for the whole functional run
    int _patMemSize;              // size of the RAM memory used
    int _toggleFirstBit;          // State of the first bit of the toggle sequence.
}; // HSIO_CAPTURE_PIN_SEQUENCE

//typedef std::vector<HSIO_CAPTURE_PIN_SEQUENCE *> HSIO_CAPTURE_PIN_SEQUENCE_LIST;

// ---------------------------------------------------------------------------
//
// This class holds the data from serdes sequence definition
//
#define MAX_NUM_SEQUENCE_MATCH_WORDS 4
class HSIO_CAPTURE_SEQUENCE : public HSIO_SEQUENCE {
public:
    HSIO_CAPTURE_SEQUENCE (const StringS &sequenceName);
    virtual ~HSIO_CAPTURE_SEQUENCE ();
    virtual bool endSequenceDefinition ();
    virtual bool start (const BoolS &Triggered);
    virtual int getCaptureWaveformPatMemAddr (const StringS &waveformName, int &waveformRptCount);
    virtual int getSeqMemSize () const;
    bool isAcquireWaveformPresent (int whichEntry, UTL_WAVEFORM *genericWaveformPtr);
    virtual bool waitForSequence (const StringS &sequenceName, TMResultM &result);
    virtual bool waitForWaveform (const StringS &waveformName, TMResultM &result);
    void setExternalRamType (HSIO_EXTERNAL_RAM_TYPE &extRamType);
    HSIO_EXTERNAL_RAM_TYPE getExternalRamType () const { return _extRamType; };

/*     virtual void debugDump (FILE* fp = stderr, int indent = 0) const; */
/*     virtual bool loadWaveform(const char *wavName,  */
private:
    // no default constructor
    HSIO_CAPTURE_SEQUENCE ();
    // no default copy constructor and default assignment operator
    HSIO_CAPTURE_SEQUENCE (const HSIO_CAPTURE_SEQUENCE &other);
    HSIO_CAPTURE_SEQUENCE &operator= (const HSIO_CAPTURE_SEQUENCE &other);

    // Create a Map of Pgid to Pin Sequence Index
    bool createPgidToPinSeqIndex (const utl_IPinML &Pins);

    // Get the Pin Sequence Index from the Pgid
    int getPinSequenceIndex (const int &Pgid);

    // convert sync word from StringS to SyncWordRegValueStruct
    static SyncWordRegValueStruct convertSyncWordToRegValue(const StringS &syncWord);

    // Get SyncWord from UTL_SERDES_SEQUENCE, convert to register values and save them in pin sequence
    bool fillSyncWordInPinSequences(const utl_IPinML &Pins);

    // Get a Pin Sequence object created from a Pgid
    HSIO_CAPTURE_PIN_SEQUENCE *getPinSequence (int &Pgid);

    // Check to make sure all the Sequence Entries are complete and valid
    bool checkSequenceEntries ();

    // Create the Sequence Match Key Index array
    bool createSequenceMatchKeyIndexArray ();

    // Check to see if the Sequence Match Key index array is unique.
    bool isSeqMatchKeyEntryUnique (int *matchKeyEntry);

    // Get the array of pin match key indexes for a Sequence Entry
    bool getPMKEntryIndex (int currentEntryIdx, int *matchKeyEntry);

    // Set the Sequence Match Word Index value in all the Pin Sequence pin entries
    bool setPinEntrySeqMatchWordIndex();

    // Get the Sequence Match Key Index that matches the passed in array
    int getSequenceMatchKeyIndex (int *matchKeyEntry);

    // Return the Compare/acquire mode
    HSIO_COMPACQ_MODE_TYPE getSdramUsage ();

    bool orderSdramResources ();
    
    
    int getBlockMemAddr ();
    int getBlockMemSize ();

    // for sequence definition
    int _numSeqMatchKeys;
    // A list of the Pins and their individual Match Key Index
    int *_seqMatchKeyIndexArray[MAX_NUM_SEQUENCE_MATCH_WORDS];
    std::map <int, int> _pgidToPinSeqIndex; // <Pgid, index>
    std::vector <HSIO_CAPTURE_PIN_SEQUENCE *> _pinSequences;
    HSIO_EXTERNAL_RAM_TYPE _extRamType; // Type of external RAM in use (used by CaptureSequence).
    bool _eyeMeasureExists;  // Flag to indicate that a sequence entry with EyeMeasure attr is set.

}; // HSIO_CAPTURE_SEQUENCE
//typedef int SeqMatchKeyIndex[4];

// ---------------------------------------------------------------------------

//
// This class implements a manager for HSIO_SEQUENCE's.
//

class HSIO_SEQUENCE_MANAGER {
public:
    ~HSIO_SEQUENCE_MANAGER ();

    // returns singleton instance
    static HSIO_SEQUENCE_MANAGER *getInstance ();

    // add a new Sequence to the Sequence map. If one with the same name already exists, replace it
    HSIO_SEQUENCE *addSendSequence (const StringS &sequenceName);
    HSIO_SEQUENCE *addCaptureSequence (const StringS &sequenceName);
    // end the Sequence definition. Do the validation of various wavelets added to it and prepare for hardware load / execution.
    bool endSequenceDefinition (const StringS &sequenceName);

    // find the HSIO_SEQUENCE with this name, if any
    HSIO_SEQUENCE * findSequence (const StringS &sequenceName) const;

    // remove the sequence with this name.
    bool removeSequence (const StringS &sequenceName);
    // remove all sequences in the map.
    bool removeAllSequences ();
    // stop the sequence with this name or stop all the sequence.
    bool stopSequence (const StringS &sequenceName, bool all);
    // start the sequence with this name (either triggered or immediate)
    bool startSequence (const StringS &sequenceName, const BoolS &Triggered);
    // wait for the sequence to end with this name
    bool waitSequence (const StringS &sequenceName, TMResultM &Result);
    // wait for the waveform to end with this name at this sequence
    bool waitSequence (const StringS &sequenceName, const StringS &waveformName, TMResultM &Result);

    // void debugDump (FILE* fp = stderr, int indent = 0) const;

    void setSeqBeingDefined (const HSIO_SEQUENCE *seq);
    const HSIO_SEQUENCE *getSeqBeingDefined () const;

    int getNumSequences () const;

    const HSIO_SEQUENCE *getSequence (const int index) const;

    // const HSIO_SEQUENCE *findSeqWithPgidAndSeqAddr (const EV_Pgid &pgid, int seq_addr);

private:
    // singleton
    HSIO_SEQUENCE_MANAGER ();

    // no copies allowed
    HSIO_SEQUENCE_MANAGER (const HSIO_SEQUENCE_MANAGER &other);
    HSIO_SEQUENCE_MANAGER &operator= (const HSIO_SEQUENCE_MANAGER &other);

    typedef std::map<std::string, HSIO_SEQUENCE*> HSIO_SequenceMap;
    HSIO_SequenceMap _sequences;

    // we have seen the "define" statement for this sequence, but not "end" statement for it
    const HSIO_SEQUENCE *_seqBeingDefined;

    static HSIO_SEQUENCE_MANAGER *_instance;
}; // class HSIO_SEQUENCE_MANAGER

// ---------------------------------------------------------------------------

#endif // #ifndef HSIO_SEQUENCE_MANAGER_H
