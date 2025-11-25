#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Waveform manager 
    @ingroup Drivers */

#include <list>
#include <cfloat>
#include <dev/PinSupport.h>
#include <mutex>

#include <unordered_map>


namespace UTL
{

/// Waveform type
enum UTL_WAVEFORM_TYPE
{
        UTL_WAVEFORM_TYPE_ARBITRARY,
        UTL_WAVEFORM_TYPE_SINE,
        UTL_WAVEFORM_TYPE_NULL_SINE,
        UTL_WAVEFORM_TYPE_RAMP,
        UTL_WAVEFORM_TYPE_TRIANGLE,
        UTL_WAVEFORM_TYPE_SERDES_SEND,
        UTL_WAVEFORM_TYPE_SERDES_CAPTURE,
        UTL_WAVEFORM_TYPE_SERDES_DATASET,
	UTL_WAVEFORM_TYPE_DIGITAL_SEND,
        UTL_WAVEFORM_TYPE_DIGITAL_CAPTURE,
};

/// Arbitrary waveform data type
enum UTL_COMPLEX_OR_REAL
{
    /// Complex data type
	UTL_COMPLEX,
    /// Real data type
	UTL_REAL
};

/// Waveform status
enum UTL_WAVEFORM_STATUS
{
  /// Unknown waveform statyus
  UTL_WAVEFORM_STATUS_INVALID,
  /// The waveform has just been defined.
  UTL_WAVEFORM_STATUS_DEFINED,
  /// The waveform has been defined and loaded into the source instrument (e.g. AWG)
  UTL_WAVEFORM_STATUS_LOADED,
  /// The waveform has been prepared for execution.
  UTL_WAVEFORM_STATUS_PREPARED
};

/// Waveform status structured variable type
typedef EnumM1D<UTL_WAVEFORM_STATUS> UTLWaveformStatusM1D;

enum UTL_SERDES_INSTRUCTION_TYPE
{
    UTL_SERDES_SEQUENCE_INSTRUCTION,    // Sequence Based instruction, i.e. in AddWavelet() API
    UTL_SERDES_SEGMENT_INSTRUCTION,     // Dataset Segment Based instruction
    UTL_SERDES_DATASET_INSTRUCTION      // Dataset Symbol instruction
};

enum UTL_SERDES_BUILTIN_PATTERN_TYPE
{
    UTL_SERDES_BUILTIN_PATTERN_NONE,
    UTL_SERDES_BUILTIN_PATTERN_PRBS5,
    UTL_SERDES_BUILTIN_PATTERN_PRBS7,
    UTL_SERDES_BUILTIN_PATTERN_PRBS9,
    UTL_SERDES_BUILTIN_PATTERN_PRBS11,
    UTL_SERDES_BUILTIN_PATTERN_PRBS13,
    UTL_SERDES_BUILTIN_PATTERN_PRBS15,
    UTL_SERDES_BUILTIN_PATTERN_PRBS21,
    UTL_SERDES_BUILTIN_PATTERN_PRBS23,
    UTL_SERDES_BUILTIN_PATTERN_PRBS31,
    UTL_SERDES_BUILTIN_PATTERN_PRBS5_INV,
    UTL_SERDES_BUILTIN_PATTERN_PRBS7_INV,
    UTL_SERDES_BUILTIN_PATTERN_PRBS9_INV,
    UTL_SERDES_BUILTIN_PATTERN_PRBS11_INV,
    UTL_SERDES_BUILTIN_PATTERN_PRBS13_INV,
    UTL_SERDES_BUILTIN_PATTERN_PRBS15_INV,
    UTL_SERDES_BUILTIN_PATTERN_PRBS21_INV,
    UTL_SERDES_BUILTIN_PATTERN_PRBS23_INV,
    UTL_SERDES_BUILTIN_PATTERN_PRBS31_INV,
    UTL_SERDES_BUILTIN_PATTERN_TOGGLE,
    UTL_SERDES_BUILTIN_PATTERN_ALL_ONE,
    UTL_SERDES_BUILTIN_PATTERN_ALL_ZERO,
    UTL_SERDES_BUILTIN_PATTERN_K28_5
};


enum UTL_SERDES_DATATYPE_ENUM {
    UTL_SERDES_NO_DATA, 
    UTL_SERDES_S1D_DATA, 
    UTL_SERDES_M1D_DATA,
    UTL_SERDES_S2D_DATA,
    UTL_SERDES_M2D_DATA
};


// struct to store the wavelet control settings
struct SerdesWaveletControlSettingsStruct {
    StringS WaveformName;
    StringS MatchWord;
    int Repeat;
    int Subrate;
    int ActiveMatchIndex;
    bool MatchIndex[4];
    bool MatchDetected;
    bool Track;
    bool TrackDetected;
    bool OutOfBand;
    bool OutOfBandDetected;
    bool Sync;
    bool SyncDetected;
    bool Jitter;
    bool JitterDetected;
    bool Acquire;
    bool Compare;
    bool Mask;
    bool EyeMask;
    bool EyeMaskDetected;

    UTL_SERDES_BUILTIN_PATTERN_TYPE BuiltIn;
    int SymbolCount;
    unsigned int SeedValue;
    bool KeepAlive;
    bool KeepAliveDetected;

    int SymbolAddress;            // symbol addres in the form of xxx: i.e. 128:
    int LoopNumber;               // number to loop in the LOOP # cmd
    int EndLoop;                  // set to one if ENDLOOP cmd encountered
};


/// Base class to derive waveforms and sequences.  
/** It implements common behaviors of waveforms that are not instrument-specific. 
    The waveform is defined for a list of pins.
    It can have multisite parameters, but not per pin values. The latter is
    calling for multiple waveforms by concept. */
class UTL_WAVEFORM
{
	friend class UTL_WAVEFORM_MANAGER;

private:

        char*                   Name;
        UTL_WAVEFORM_TYPE       Type;
        const PinML             Pins;
        PinML                   SelectedPins;
        const utl_IPinML        InternalPins;
        int                     SparseArrayOffset;  // Minimum PGID of passed Pins
        UTLWaveformStatusM1D    Status;             // Sparse array indexed by PGID of pin - SparseArrayOffset

protected:
		mutable std::recursive_mutex Mutex;

public:

        // Base class constructor
        UTL_WAVEFORM(const char* name, const PinML& pins, UTL_WAVEFORM_TYPE type);

        // Base class destructor
        virtual ~UTL_WAVEFORM();

        virtual UnsignedS GetNumSymbols () const { return 0; }

        // Gets name of waveform
        const char* GetName() const
        {
            return Name;
        }

        // Gets waveform type
        UTL_WAVEFORM_TYPE GetType() const
        {
            return Type;
        }

        // Gets pin list that waveform was created with
        const PinML& GetPins() const
        {
            return Pins;
        }

        // Gets pin list that waveform was selected with
        const PinML& GetSelectedPins() const
        {
		    std::lock_guard<std::recursive_mutex> lock(Mutex);
            return SelectedPins;
        }

        // Marks pin & site combination as prepared (done by physical drivers)
        void SetStatus(int pgid, SITE site, UTL_WAVEFORM_STATUS status);

        // Returns true if passed pin & site combination have been prepared via Prepare statement
        UTL_WAVEFORM_STATUS GetStatus(int pgid, SITE site) const;


        // Returns true if passed pgid represents one of the pins initially passed into constructor
        bool IsPinValid(int pgid) const;

        // Sets pin list that waveform was selected with
        void SetSelectedPins(const PinML& pins)
        {
		    std::lock_guard<std::recursive_mutex> lock(Mutex);
            SelectedPins = pins;
        }

        // Sets pin list that waveform was selected with
        void ClearSelectedPins()
        {
		    std::lock_guard<std::recursive_mutex> lock(Mutex);
            SelectedPins = UTL_VOID;
        }


        // Clears list of pins to be prepared
        void ClearPinsToPrepare();

       // Defines if Prepare() is required
       void SetPrepareRequired();

private:

        void AllocatePreparedFlags();
};

class UTL_WAVELET
{
	friend class UTL_SEQUENCE;

private:

	UTL_WAVEFORM*			Waveform;

public:

	/// Constructor - saves the waveform pointer.
	UTL_WAVELET(UTL_WAVEFORM* waveform) : Waveform(waveform) {}
    
    /// Destructor
	virtual ~UTL_WAVELET() {}

	/// Returns a pointer to the wavelet's waveform.
	UTL_WAVEFORM* GetWaveform() const { return Waveform; }
	virtual UnsignedS GetRepeatCountSetting () { return 0; }
	virtual StringS GetWaveletSettings (const bool AllSettings) { return UTL_VOID; }
};

/// This is a base class representing a sequence of wavelets.
class UTL_SEQUENCE
{
	friend class UTL_WAVEFORM_MANAGER;

private:

    /// Sequence name
	char*                   Name;
    /// A vector of wavelets
	std::vector<UTL_WAVELET*>    Wavelets;
    /// Pins the sequence is defined for. Must match the pins of the wavelet waveforms.
	const PinML             Pins;
    /// Selected pins
    PinML                   SelectedPins;
    
// @cond INTERNAL
        const utl_IPinML        InternalPins;
        int                     SparseArrayOffset;	// Minimum PGID of passed Pins
        UTLWaveformStatusM1D    Status;		// Sparse array indexed by PGID of pin - SparseArrayOffset
// @endcond

protected:
        mutable std::recursive_mutex Mutex;

public:

	/// Constructor - saves the name and the pins
	UTL_SEQUENCE(const char* name, const PinML& pins);

    /// Destructor
	virtual ~UTL_SEQUENCE();

	/// Returns the sequence name
	const char* GetName() const { return Name; }

	// Adds a wavelet to this sequence
	void Add(UTL_WAVELET* wavelet);

	/// Returns true if the sequence contains the given wavelet.
	bool Contains(UTL_WAVELET* wavelet) const;

	/// Returns a pointer to a wavelet in the sequence with the given waveform, NULL if not found.
	UTL_WAVELET* Find(UTL_WAVEFORM* waveform) const;

	/// Returns a pointer to a wavelet in the sequence with the given waveform name, NULL if not found.
	UTL_WAVELET* Find(const char* waveform) const;

	/// Returns the wavelet at the specified index. It reports an error if the index is out of range.
	UTL_WAVELET* GetWavelet(int index) const;

	/// Returns the number of wavelets in the sequence
	int GetWaveletCount() const { return Wavelets.size(); }

	/// Returns the pin list the sequence was created with.
	const PinML& GetPins() const { return Pins; }

    /// Returns the list of selected pins.
    const PinML& GetSelectedPins() const
    {
        std::lock_guard<std::recursive_mutex> lock(Mutex);
        return SelectedPins;
    }

    /// Sets the pin list that sequence was selected with.
    /** It must be a subset of the pin list passed to the constructor. 
        sequence pins need to be selected for preparation purposes. Conceptually,
        a sequence is defined for a list of pins of which a selection can be
        prepared at a time, and a subset of that selection can be started at a time.*/
    void SetSelectedPins(const PinML& pins)
    {
        std::lock_guard<std::recursive_mutex> lock(Mutex);
        SelectedPins = pins;
    }

    /// Clears the list of selected pins.
    void ClearSelectedPins()
    {
        std::lock_guard<std::recursive_mutex> lock(Mutex);
        SelectedPins = UTL_VOID;
    }

    /// Clears the notion of prepared pins.
    void ClearPinsToPrepare();


    /// Returns true if passed pin & site combination have been prepared via Prepare statement
    UTL_WAVEFORM_STATUS GetStatus(int pgid, SITE site) const;

	/// Sets the status for a pin & site.
    /** This is called by physical drivers typically to indicate that the sequence
        is prepared. The pgid is the ID for the pin that can be obtained through
        the pin iterator (use the utl_IPinMLIter *() operator to get utl_PinSRec) 
        in drivers. */
	void SetStatus(int pgid, SITE site, UTL_WAVEFORM_STATUS status);

	/// Defines if Prepare() is required
	void SetPrepareRequired();

private:
	void AllocatePreparedFlags();
};

//-------------------------------------------------------------------------------------------------
// DIGITAL waveform class. 
//-------------------------------------------------------------------------------------------------
class UTL_DIGITAL_WAVEFORM : public UTL_WAVEFORM
{
 private:
    int DomainIdx; // digital waveforms with the same domain idx can be started together
    int SliceIdx;  // digital waveform  cannot span across different slices
    int DataRatio; // within one Domain, there can be different data ratios. Ratio to slice has an one to one mapping
    StringS DigitalPatRef;
    UnsignedS WordCount;
    UnsignedS WordSize;
    WordOrientationS Orientation; // WORD_MSB_FIRST, WORD_LSB_FIRST

 public:

    // Constructor - saves the parameters 
    UTL_DIGITAL_WAVEFORM(
			 int domainIdx,
			 int sliceIdx,
			 int dataRatio,
			 const char* name,
			 const PinML& pins,
			 UTL_WAVEFORM_TYPE type,
			 const StringS &digitalPatRef,
			 const UnsignedS &wordCount,
			 const UnsignedS &wordSize,
			 const WordOrientationS &orientation
			 );

    // Destructor
    virtual ~UTL_DIGITAL_WAVEFORM() {}

    int GetDomainIdx() const {return DomainIdx; }
    int GetSliceIdx() const {return SliceIdx; }
    int GetDataRatio() const {return DataRatio; }
    const StringS &GetDigitalPatRef() const { return DigitalPatRef; }
    unsigned int GetWordCount() const { return WordCount; }
    unsigned int GetWordSize() const { return WordSize; }
    UTL::WordOrientationS GetOrientation() const { return Orientation; }
    bool IsPatRefInList(const std::vector<StringS> &refNameList);
};

 class UTL_DIGITAL_SEND_GROUP;
 class UTL_DIGITAL_SEND_WAVEFORM : public UTL_DIGITAL_WAVEFORM
 {
 private:

    DigitalSendTypeS DigitalSendType; // DIGITAL_SEND_PARALLEL, DIGITAL_SEND_SERIAL
    bool RegSendType; // is it of UTL_PAT_REF_RegSend type?
    StringS DigitalSendGroupName;
    UTL_DIGITAL_SEND_GROUP *DigitalSendGroup;

    bool IsLoaded; // is the digital send data loaded in the memory

 public:

    // Constructor - saves the parameters 
    UTL_DIGITAL_SEND_WAVEFORM(
			      int domainIdx,
			      int sliceIdx,
		              int dataRatio,
                              const char* name,
                              const PinML& pins,
                              UTL_WAVEFORM_TYPE type,
                              const DigitalSendTypeS &digitalSendType,
			      bool regSendType,
                              const StringS &digitalSendRef,
                              const StringS &digitalSendGroupName,
                              const UnsignedS &wordCount,
                              const UnsignedS &wordSize,
                              const WordOrientationS &orientation
                              );

    // Destructor
    virtual ~UTL_DIGITAL_SEND_WAVEFORM() {}

    const UTL::DigitalSendTypeS &GetDigitalSendType() const { return DigitalSendType; }
    bool GetRegSendType() const { return RegSendType; }
    const StringS &GetDigitalSendGroupName() const { return DigitalSendGroupName; }
    void SetDigitalSendGroup(UTL_DIGITAL_SEND_GROUP *group) { DigitalSendGroup = group; }
    UTL_DIGITAL_SEND_GROUP *GetDigitalSendGroup() const { return DigitalSendGroup; }
    bool GetIsLoaded() const { return IsLoaded; }
    void SetIsLoaded(bool val) { IsLoaded = val; };
    void Print (std::ostream &strm = std::cout);
};

typedef std::vector<UTL_DIGITAL_SEND_WAVEFORM *> UTL_DIGITAL_SEND_LIST;

class UTL_DIGITAL_SEND_GROUP {

 public:
    UTL_DIGITAL_SEND_GROUP(const StringS &name);
    ~UTL_DIGITAL_SEND_GROUP();

    // return name of the group
    const StringS &GetName() const { return Name; }

    // get all the pins from sends in the group
    const PinML GetPins();

    // add a digital send to the group
    void AddDigitalSend(UTL_DIGITAL_SEND_WAVEFORM *send);

    // remove digital send from the group
    void RemoveDigitalSend(const UTL_DIGITAL_SEND_WAVEFORM *send);

    // how many send are in this group
    int GetDigitalSendListSize() { return DigitalSends.size(); };
    // how many send are in this group
    const UTL_DIGITAL_SEND_LIST&  GetDigitalSendList() const { return DigitalSends; }


    // There is a send with this "name" and "pins", do these "pins" overlap with pins already used in the group
    bool OverlapWithExistingPins(const StringS &name, const PinML& pins);

    // have sends in the group been loaded
    bool GetIsLoaded();

    // set sends in the group to not loaded status
    void ClearIsLoaded();

    // sends in the group are of type register send
    bool GetRegSendType();

    // sends in the group are in a pattern domain with this index
    int GetDomainIdx();

    // get a send in the group that has already been loaded
    const UTL_DIGITAL_SEND_WAVEFORM *GetFirstLoadedSend();

    // for all the sends in this group, can its sendref be found in this'refNameList'
    bool IsPatRefInList(const std::vector<StringS> &refNameList);

    const UTL_DIGITAL_SEND_WAVEFORM * GetFirstSend(UTL_DIGITAL_SEND_LIST::iterator &sItr);
    const UTL_DIGITAL_SEND_WAVEFORM * GetNextSend(UTL_DIGITAL_SEND_LIST::iterator &sItr);
    const UTL_DIGITAL_SEND_WAVEFORM * GetDigitalSend(unsigned int index);

    void Print (std::ostream &strm = std::cout);

 private:
    // no default constructor
    UTL_DIGITAL_SEND_GROUP();

    // no copies allowed
    UTL_DIGITAL_SEND_GROUP(const UTL_DIGITAL_SEND_GROUP &);
    UTL_DIGITAL_SEND_GROUP & operator=(const UTL_DIGITAL_SEND_GROUP &);

    StringS Name;
    UTL_DIGITAL_SEND_LIST DigitalSends; // a list of digital sends that belong to this group
    
    // end - these members are related to digital send data loading
};

class UTL_DIGITAL_CAPTURE_WAVEFORM : public UTL_DIGITAL_WAVEFORM
 {
 private:

    DigitalCaptureTypeS DigitalCaptureType; // DIGITAL_CAPTURE_PARALLEL, DIGITAL_CAPTURE_SERIAL

 public:

    // Constructor - saves the parameters
    UTL_DIGITAL_CAPTURE_WAVEFORM(
			      int domainIdx,
			      int sliceIdx,
			      int dataRatio,
                              const char* name,
                              const PinML& pins,
                              UTL_WAVEFORM_TYPE type,
                              const DigitalCaptureTypeS &digital_capture_type,
                              const StringS &digitalCaptureRef,
                              const UnsignedS &wordCount,
                              const UnsignedS &wordSize,
                              const WordOrientationS &orientation
                              );

    // Destructor
    virtual ~UTL_DIGITAL_CAPTURE_WAVEFORM() {}

    const UTL::DigitalCaptureTypeS &GetDigitalCaptureType() const { return DigitalCaptureType; }
};

// @cond INTERNAL
// Structure with single comparison function to act as a hash function for waveform and sequence hash maps.
struct HashComparer
{
	bool operator()(const char* s1, const char* s2) const { return (strcmp(s1, s2) == 0);	}
};
typedef std::unordered_map<std::string, UTL_WAVEFORM*> WaveformMap;
typedef WaveformMap::const_iterator UTL_CONST_WAVEFORM_MAP_ITERATOR;

typedef std::unordered_map<std::string, UTL_SEQUENCE*> SequenceMap;
typedef SequenceMap::const_iterator UTL_CONST_SEQUENCE_MAP_ITERATOR;
typedef std::unordered_map<std::string, UTL_DIGITAL_SEND_GROUP*> unordered_map_digital_send_group;
typedef unordered_map_digital_send_group::iterator UTL_DIGITAL_SEND_GROUP_ITERATOR;
typedef unordered_map_digital_send_group::const_iterator UTL_CONST_DIGITAL_SEND_GROUP_ITERATOR;

typedef std::vector<UTL_WAVEFORM*> WaveformList;
typedef std::vector<UTL_SEQUENCE*> SequenceList;
typedef WaveformList::const_iterator UTL_CONST_WAVEFORM_ITERATOR;
typedef SequenceList::const_iterator UTL_CONST_SEQUENCE_ITERATOR;

// @endcond
/// Waveform manager class
/** There are multiple instances (DSP, VI, Serdes). */
class UTL_WAVEFORM_MANAGER
{

private:

	// Static instance of the waveform manager for the DSP instrument
	static UTL_WAVEFORM_MANAGER* 	DSPInstance;

	// Static instance of the waveform manager for the VI instrument
	static UTL_WAVEFORM_MANAGER* 	VIInstance;

	// Static instance of the waveform manager for the SERDES instrument
	static UTL_WAVEFORM_MANAGER* 	SERDESInstance;

	WaveformMap	AllWaveforms;
	WaveformList	SelectedWaveforms;
	SequenceMap	AllSequences;
	SequenceList	SelectedSequences;
	// prepared pins
	PinML PinsToPrepare;

	// flag to determine if waveforms prepared (set at prepare and clear at first select after prepare)
	bool isPrepared;

public:

	/// Constructor
	UTL_WAVEFORM_MANAGER();

	/// Destructor - deletes all waveforms and sequences.
	virtual ~UTL_WAVEFORM_MANAGER();

	/// Adds a sequence object to the sequence list (map in reality).
	void Add(UTL_SEQUENCE* waveform);

	/// Adds a waveform object to the waveform list (map in reality).
	void Add(UTL_WAVEFORM* waveform);

	// Adds pin to list of pins to be prepared
	void AddPinsToPrepare(const PinML& pins) { PinsToPrepare += pins; }

	// Clears list of pins to be prepared
	void ClearPinsToPrepare() { PinsToPrepare.Erase(); }

	/// Returns true if the waveform list contains the passed waveform.
	bool Contains(UTL_WAVEFORM* waveform) const;

	/// Returns true if the sequence list contains the passed sequence.
	bool Contains(UTL_SEQUENCE* sequence) const;

	/// Deletes a sequence object from the sequence list and the list of selected sequences and frees the object.
	void Delete(UTL_SEQUENCE* sequence);

	/// Deletes a waveform object from the waveform list and the list of selected waveforms and frees the object.
	virtual void Delete(UTL_WAVEFORM* waveform);

	/// Clears all entries in the sequence lists and deletes the sequence objects.
	void DeleteAllSequences();

	/// Clears all entries in the waveform and sequence lists and deletes all waveform and sequence objects.
	void DeleteAllWaveforms();

	// Erases pin from list of pins to be prepared
	void ErasePinsToPrepare(int pin_index) { PinsToPrepare.Erase(pin_index); }

	/// Finds the given sequence in the list of sequences. Returns NULL if not successful.
	UTL_SEQUENCE* FindSequence(const char* sequenceName) const;

	/// Finds the given waveform in the list of waveforms. Returns NULL if not successful.
	virtual UTL_WAVEFORM* FindWaveform(const char* waveformName) const;

	/// Returns the DSP instance of the waveform manager.
	static UTL_WAVEFORM_MANAGER* GetDSPInstance();

	/// Returns the VI instance of the waveform manager.
	static UTL_WAVEFORM_MANAGER* GetVIInstance();

	/// Returns the Serdes instance of the waveform manager.
	static UTL_WAVEFORM_MANAGER* GetSERDESInstance();

	/// Returns the first sequence in the list of selected sequences or NULL if there are no selected sequences.
	UTL_SEQUENCE* GetFirstSelectedSequence(UTL_CONST_SEQUENCE_ITERATOR& iterator) const;

	/// Returns the first waveform in the list of selected waveforms or NULL if there are no selected waveforms.
	UTL_WAVEFORM* GetFirstSelectedWaveform(UTL_CONST_WAVEFORM_ITERATOR& iterator) const;

	/// Returns the first sequence in the list of sequences or NULL if there are no sequences defined.
	UTL_SEQUENCE* GetFirstSequence(UTL_CONST_SEQUENCE_MAP_ITERATOR& iterator) const;

	/// Returns the first waveform in the list of waveforms or NULL if there are no waveforms defined.
	UTL_WAVEFORM* GetFirstWaveform(UTL_CONST_WAVEFORM_MAP_ITERATOR& iterator) const;

	/// Returns the sequence at the given iterator in the list of selected sequences or NULL if there are no more selected sequences.
	UTL_SEQUENCE* GetNextSelectedSequence(UTL_CONST_SEQUENCE_ITERATOR& iterator) const;

	/// Returns the sequence at the given iterator in the list of selected waveforms or NULL if there are no more selected waveforms.
	UTL_WAVEFORM* GetNextSelectedWaveform(UTL_CONST_WAVEFORM_ITERATOR& iterator) const;

	/// Returns the sequence at the given iterator in the list of sequences or NULL if there are no more sequences.
	UTL_SEQUENCE* GetNextSequence(UTL_CONST_SEQUENCE_MAP_ITERATOR& iterator) const;

	/// Returns the waveform at the given iterator in the list of waveforms or NULL if there are no more waveforms.
	UTL_WAVEFORM* GetNextWaveform(UTL_CONST_WAVEFORM_MAP_ITERATOR& iterator) const;

	/// Returns the selected pins to prepare.
	const PinML& GetPinsToPrepare() const { return PinsToPrepare; }

	/// Returns the number of selected sequences.
	int GetSelectedSequenceCount() const { return SelectedSequences.size(); }

	/// Returns the number of selected waveforms.
	int GetSelectedWaveformCount() const { return SelectedWaveforms.size(); }

	/// Returns the total number of sequences.
	int GetSequenceCount() const { return AllSequences.size(); }

	/// Returns the total number of waveforms.
	int GetWaveformCount() const { return AllWaveforms.size(); }

	/// Returns true if the given waveform is on the list of selected waveforms.
	bool IsSelected(const UTL_WAVEFORM* waveform) const;

	/// Returns true if the given sequence is on the list of selected sequences.
	bool IsSelected(const UTL_SEQUENCE* sequence) const;

	/// Returns true if the passed waveform is acting as a "wavelet" in a sequence.
	bool IsWavelet(UTL_WAVEFORM* waveform) const;

	/// Removes a sequence object from the sequence list and the selected sequences list but it does NOT free the object.
	void Remove(UTL_SEQUENCE* sequence);

	/// Removes a waveform object from the waveform list and the selected waveforms but it does NOT free the object.
	void Remove(UTL_WAVEFORM* waveform);

	/// Deletes all waveform and sequence objects from the waveform manager, restoring its state to the intitial startup condition.
	void Reset();

	// Places the passed sequence in the "SelectedSeqeunces" hash map
	void Select(UTL_SEQUENCE* sequence, const PinML& Pins);

	// Places the passed waveform in the "SelectedWaveforms" hash map
	void Select(UTL_WAVEFORM* waveform, const PinML& pins);

	/// Sets the global "prepared" flag (used by the Prepare() APIs). Also marks Prepare() as not required.
	virtual void SetPrepared(bool status = true);
    
	/// Returns the global prepared flag.
	bool GetPrepared() const { return isPrepared; }

	/// Defines if Prepare() is required.
	void SetPrepareRequired(const bool required = true) { isPrepared = !required; }

	/// Removes all entries from the lists of selected waveforms and sequences without deleting the waveform and sequence objects.
	virtual void UnselectAll();

	/// return names of all waveforms
	void GetWaveformNames(StringS1D& Names);
};

/// DSP waveform base class. 
/** This object only stores the waveform information. It gets applied to the 
    hardware by the DSP.Prepare statement. */
class UTL_DSP_WAVEFORM : public UTL_WAVEFORM
{

private:

    UnsignedM           Points; // dependent members: SelectionStartOffset, SelectionCount
    FloatM              SampleRate;
    FloatM              Range;
    DSPFilterTypeS      BandRejectFilter;
    DSPFilterTypeS      Filter;
    FloatM              FilterFrequency;
    UnsignedM           UTPAverages;
    UnsignedM           LoopCount;
    UnsignedM           SelectionStartOffset;
    UnsignedM           SelectionCount;
    UnsignedM           DecimationRatio;
    UnsignedM           InterpolationRatio;
    VIForceTypeS        ForceType;
    UnsignedS           SamplesPerPoint;
    DSPMeasureModeS     MeasureMode;
    BoolS               IsRangeSetByUser;
    BoolS               IsSameDataForAllSites;
    BoolS               IsSelectionUsed;
    BoolS               IsRFModulation;
    bool                RedundantButAverages;

	void ResetSelection(const UnsignedM& points) { SelectionStartOffset = 0; SelectionCount = points; }

public:

	/// Constructor - saves the parameters - name, pins, type (sine, arb, etc.), and force type (V or I).
    /** It also resets the rest of the waveform parameters - sample rate (0), range (0),
        number of points (0), filters (bypass) and frequency (DBL_MAX), UTP averages (1),
        loop count (1). */
	UTL_DSP_WAVEFORM(
		const char* name,
		const PinML& pins,
		UTL_WAVEFORM_TYPE type,
		const VIForceTypeS& forceType = VI_FORCE_V)
		: UTL_WAVEFORM(name, pins, type)
	{
        Points = 0;
        SampleRate = 0.0;
        Range = 0.0;
        BandRejectFilter = DSP_FILTER_BYPASS;
        Filter = DSP_FILTER_BYPASS;
        FilterFrequency = DBL_MAX;
        UTPAverages = 1;
        LoopCount = 0;  // infinite loop by default
        ResetSelection(Points);
        DecimationRatio = UTL_VOID;  // UTL_VOID represents that ratio is not explicitly set by a user
        InterpolationRatio = UTL_VOID;  // UTL_VOID represents that ratio is not explicitly set by a user
        ForceType = forceType;
        SamplesPerPoint = 1;
        MeasureMode = DSP_MEASURE_AVERAGE;
        IsRangeSetByUser = false;
        IsSameDataForAllSites = false;
        IsSelectionUsed = false;
        IsRFModulation = false;
        RedundantButAverages = false;
	}
    
    /// Destructor
	virtual ~UTL_DSP_WAVEFORM() {}

	/// Sets the number of points in the waveform.
	virtual void SetPoints(const UnsignedM& points) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
		Points = points; ResetSelection(points); SetPrepareRequired(); }

	/// Returns the number of waveform points.
	const UnsignedM GetPoints() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    return Points; }

	/// Sets the sample rate of the waveform.
	void SetSampleRate(const FloatM& sampleRate) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    SampleRate = sampleRate; SetPrepareRequired(); }
    
    /// Returns the sample rate.
	const FloatM GetSampleRate() const {
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    return SampleRate; }
	
	/// Sets the range of the waveform.

	void SetRange(const FloatM& range);
    
    /// Returns the waveform range.
	const FloatM GetRange() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    return Range; }

    /// Sets an indication of whether the range has been set by the user or automatically.
	void SetIsRangeSetByUser(BoolS flag) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    IsRangeSetByUser = flag; }
    
    /// Indicates if the range has been set by the user or automatically.
	const BoolS GetIsRangeSetByUser() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    return IsRangeSetByUser; }

    /// Sets an indication of whether the data is the same for all sites.
	void SetIsSameDataForAllSites(BoolS flag) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    IsSameDataForAllSites = flag; }

    /// Indication if the data is the same for all sites.
	const BoolS GetIsSameDataForAllSites() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    return IsSameDataForAllSites; }

	/// Sets the filter type (low-pass, bypass). Clears the last prepared pins.
	void SetFilter(const DSPFilterTypeS& filter) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    Filter = filter; SetPrepareRequired(); }
    
    /// Returns the filter type.    
	const DSPFilterTypeS GetFilter() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    return Filter; }

	/// Sets the filter frequency. Clears the last prepared pins.
	void SetFilterFrequency(const FloatM& filterFrequency) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    FilterFrequency = filterFrequency; SetPrepareRequired(); }
    
    /// Return the filter frequency.
	const FloatM GetFilterFrequency() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    return FilterFrequency; }

	/// Sets the band-reject filter (on, bypass). Clears the last prepared pins.
	void SetBandRejectFilter(const DSPFilterTypeS& filterType) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    BandRejectFilter = filterType; SetPrepareRequired(); }
	
    /// Returns the band-reject filter type.
    const DSPFilterTypeS GetBandRejectFilter() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    return BandRejectFilter;}
	
	/// Sets the UTP average count. Clears the last prepared pins.

	void SetUTPAverages(const UnsignedM& utpAverages) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    UTPAverages = utpAverages; SetPrepareRequired(); }
    
    /// Returns the UTP average count.    
	const UnsignedM GetUTPAverages() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return UTPAverages; }

    /// Sets the loop count. Clears the last prepared pins.
    void SetLoopCount(const UnsignedM& loopCount) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
        LoopCount = loopCount; SetPrepareRequired(); }
    
    /// Returns the loop count.
	const UnsignedM GetLoopCount() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return LoopCount; }

	/// Sets the digitizer decimation ratio. Clears the last prepared pins.
    void SetDecimationRatio(const UnsignedM& decimationRatio) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
        DecimationRatio = decimationRatio; SetPrepareRequired(); }

    /// Returns the decimation ratio.
    const UnsignedM GetDecimationRatio() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
        return DecimationRatio; }

        /// Sets the AWG interpolation ratio. Clears the last prepared pins.
    void SetInterpolationRatio(const UnsignedM& interpolationRatio) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
        InterpolationRatio = interpolationRatio; SetPrepareRequired(); }

    /// Returns the interpolation ratio.
    const UnsignedM GetInterpolationRatio() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
        return InterpolationRatio; }

        /// Selects a range of points to execute on an AWG. All points are selected by defaul
	void SetSelection(const UnsignedM& startOffset, const UnsignedM& points)
	{
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
		SelectionStartOffset = startOffset;
		SelectionCount = points;
		IsSelectionUsed = true;
	}
    
    /// Returns the start offset selection.
	const UnsignedM GetSelectionStartOffset() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return SelectionStartOffset; }

    /// Returns the selected number of points.
	const UnsignedM GetSelectionCount() const  { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    return SelectionCount; }

    /// Indicates if a range of points has been selected.
	const BoolS GetIsSelectionUsed() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return IsSelectionUsed; }

	/// Sets the force type of the waveform (V or I). Clears the last prepared pins. 
	void SetForceType(const VIForceTypeS& forceType) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	ForceType = forceType; SetPrepareRequired(); }

    /// Returns the force type of the waveform (V or I).
	const VIForceTypeS GetForceType() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return ForceType; }

    /// Generates and returns data for a generic waveform (sine, ramp, or triangle). Must be implemented in derived classes.
    virtual FloatM1D GenerateData() const {return UTL_VOID; }

	/// Sets the number of samples to average per point. Clears the last prepared pins. 
	void SetSamplesPerPoint(const UnsignedS& samplesPerPoint) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	SamplesPerPoint = samplesPerPoint; SetPrepareRequired(); }

    /// Returns the number of samples to average per point.
    const UnsignedS GetSamplesPerPoint() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return SamplesPerPoint; }
		
	/// Sets the waveform measure mode (samples or averages). Clears the last prepared pins. 

	void SetMeasureMode(const DSPMeasureModeS& mode) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	MeasureMode = mode; SetPrepareRequired(); }

    /// Returns the waveform measure mode.
	const DSPMeasureModeS GetMeasureMode() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return MeasureMode; }

    /// Returns true if waveform is being used for RF modulation
    const BoolS GetIsRFModulation() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	  	return IsRFModulation;}

    /// Sets the IsRFModulation flag indicating the waveform was created by the RF Generic driver. Not DSP driver
	void SetIsRFModulation(BoolS flag) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	IsRFModulation = flag; }

  void SetRedundantButAverages(bool redundant) { RedundantButAverages = redundant; }
  bool GetRedundantButAverages() { return RedundantButAverages; }
};


/// DSP AWG sequence class. 
/** This object only stores the sequence information. It gets applied to the 
    hardware by the DSP.Prepare statement. */
class UTL_DSP_SEQUENCE : public UTL_SEQUENCE
{

private:
        FloatM                          SampleRate;
        FloatM                          Range;
        DSPFilterTypeS                  Filter;
        FloatM                          FilterFrequency;
        BoolS                           IsRangeSetByUser;

public:

	/// Constructor - saves the name and the pins.
	UTL_DSP_SEQUENCE(const char* name,
                         const PinML& pins)
            : UTL_SEQUENCE(name, pins)
	{
            SampleRate      = 0.0;
            Range           = 0.0;
            Filter          = DSP_FILTER_BYPASS;
            FilterFrequency = 0.0;
	}
    
    /// Destructor
	virtual ~UTL_DSP_SEQUENCE() {}

	/// Sets the sample rate for the sequence. The sample rates of the individual waveforms are ignored. Clears the last prepared pins. 
	void SetSampleRate(const FloatM& sampleRate) { SampleRate = sampleRate; SetPrepareRequired(); }
    
    /// Returns the sequence sample rate.
	const FloatM GetSampleRate() const { return SampleRate; }

	/// Sets the voltage or current range for the sequence. The ranges of the individual waveforms are ignored. Clears the last prepared pins. 
    void SetRange(const FloatM& range) { Range = range; SetPrepareRequired(); }

    /// Returns the sequence voltage or current range.
    const FloatM GetRange() const { return Range; }

    /// Sets an indication of whether the range has been set by the user or automatically.
    void SetIsRangeSetByUser(BoolS flag) { IsRangeSetByUser = flag; }

    /// Indicates if the voltage or current range has been set by the user.
    const BoolS GetIsRangeSetByUser() const { return IsRangeSetByUser; }

	/// Sets the filter type (low-pass, bypass) for the sequence. The filter types of the individual waveforms are ignored. Clears the last prepared pins. 
    void SetFilter(const DSPFilterTypeS& filter) { Filter = filter; SetPrepareRequired(); }

    /// Returns the sequence filter type (low-pass, bypass).
    const DSPFilterTypeS GetFilter() const { return Filter; }

	/// Sets the filter frequency for the sequence. The filter frequencies of the individual waveforms are ignored. Clears the last prepared pins. 
    void SetFilterFrequency(const FloatM& filterFrequency) { FilterFrequency = filterFrequency; SetPrepareRequired(); }

    /// Returns the sequence filter frequency.
    const FloatM GetFilterFrequency() const { return FilterFrequency; }
};


/// DSP AWG sequence wavelet class.
/** This object only stores the wavelet information. It gets applied to the 
    hardware by the DSP.Prepare statement. */
class UTL_DSP_WAVELET : public UTL_WAVELET
{

private:

	DSPSequenceSetupStruct	Settings;

public:

    /// Constructor - saves the waveform and wavelet parameters.
    UTL_DSP_WAVELET(UTL_DSP_WAVEFORM* waveform, const DSPSequenceSetupStruct& settings)
      : UTL_WAVELET(waveform)
    {
        Settings = settings;
    }
    
    /// Destructor
    virtual ~UTL_DSP_WAVELET() {}

    /// Returns the wavelet settings.
    DSPSequenceSetupStruct GetSettings()      { return Settings; }
    /// Returns the wavelet name.
    StringM                GetName()          { return Settings.WaveletName;   }
    /// Returns the waveform name.
    StringM                GetWaveformName()  { return Settings.WaveformName;  }
    /// Returns the name of a wavelet to loop to.
    StringM                GetLoopToWavelet() { return Settings.LoopToWavelet; }
    /// Returns the number of times to execute the wavelet. The loop count of the waveform is ignored.
    UnsignedM              GetRepeatCount()   { return Settings.RepeatCount;   }
    /// Returns the number of times to jump to the LoopTo wavelet after this one.
    UnsignedM              GetLoopCount()     { return Settings.LoopCount;     }
    /// Returns the number of samples to add each time the wavelet is repeated.
    UnsignedM              GetExtraSamples()  { return Settings.ExtraSamples;  }
    /// Indicates if the markers are enabled for the wavelet.
    BoolM                  GetEnableMarkers() { return Settings.EnableMarkers; }
    /// Indicates if the wavelet will execute in-phase or not.
    BoolM                  GetNotInPhase()    { return Settings.NotInPhase;    }
    /// Returns the jump mode (seamless, immediate).
    DSPJumpModeM           GetJumpMode()      { return Settings.JumpMode;      }
};



/// Arbitrary DSP waveform class
class UTL_DSP_ARBITRARY_WAVEFORM : public UTL_DSP_WAVEFORM
{

private:

	UTL_COMPLEX_OR_REAL		ComplexOrReal;

public:

	/// Constructor - saves the name, pins, data type, and force type.
	UTL_DSP_ARBITRARY_WAVEFORM(
		const char* name,
		const PinML& pins,
		UTL_COMPLEX_OR_REAL complexType,
		const VIForceTypeS& forceType = VI_FORCE_V)
		: UTL_DSP_WAVEFORM(name, pins, UTL_WAVEFORM_TYPE_ARBITRARY, forceType)
	{
		ComplexOrReal = complexType;
		SetRange(UTL_VOID);          // range will be assigned at 'LoadWaveform' if not explicity set using 'SetRange'
	}
    
    /// Destructor
	virtual ~UTL_DSP_ARBITRARY_WAVEFORM() {}

    /// Indicates if the waveform data is complex.
	bool IsComplex() const { 
        std::lock_guard<std::recursive_mutex> lock(Mutex);
		return ComplexOrReal == UTL_COMPLEX; }
    /// Indicates if the waveform data is real.
	bool IsReal() const { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return ComplexOrReal == UTL_REAL; }
    /// Indicates if the waveform data is complex or real.
	UTL_COMPLEX_OR_REAL	GetDataType() const { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return ComplexOrReal; }
    /// Sets the data type (complex, real). Clears the list of selected pins.
	void SetDataType(UTL_COMPLEX_OR_REAL dataType) { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	ComplexOrReal = dataType; SetPrepareRequired(); }
};

/// Sine waveform class
class UTL_DSP_SINE_WAVEFORM : public UTL_DSP_WAVEFORM
{

private:

	FloatM					Amplitude;
	FloatM					Offset;
	FloatM					Frequency;
	FloatM					Phase;

public:

	/// Constructor - saves the name, pins, amplitude, offset, frequency, phase, and force type.
	UTL_DSP_SINE_WAVEFORM(
		const char* name,
		const PinML& pins,
		const FloatM& amplitude,
		const FloatM& offset,
		const FloatM& frequency,
		const FloatM& phase,
		const UnsignedM& points,
		const VIForceTypeS& forceType = VI_FORCE_V);

    /// Destructor
	virtual ~UTL_DSP_SINE_WAVEFORM() {}

	/// Sets the sine amplitude. Clears the list of selected pins.
	void SetAmplitude(const FloatM& amplitude) { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	Amplitude = amplitude; SetPrepareRequired(); }
    
    /// Returns the sine amplitude.
	const FloatM GetAmplitude() const { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return Amplitude; }

	/// Sets the sine DC offset. Clears the list of selected pins.
	void SetOffset(const FloatM& offset) { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	Offset = offset; SetPrepareRequired(); }

    /// Returns the sine DC offset.
	const FloatM GetOffset() const { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return Offset; }

	/// Sets the sine frequency. Clears the list of selected pins.
	void SetFrequency(const FloatM& frequency) { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	Frequency = frequency; SetPrepareRequired(); }

    /// Returns the sine frequency.
	const FloatM GetFrequency() const { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return Frequency; }

	/// Sets the sine phase. Clears the list of selected pins.
	void SetPhase(const FloatM& phase) { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	Phase = phase; SetPrepareRequired(); }

    /// Returns the sine phase.
	const FloatM GetPhase() const { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return Phase; }

	/// Generates and returns sine data in case the hardware can't do it.
    FloatM1D GenerateData() const;

private:
	void CalculateData(
		double const & amplitude,
		double const & offset,
		double const & phase,
		unsigned int points,
		FloatS1D & dataS1D) const;
};

/// Null sine waveform class
class UTL_DSP_NULL_WAVEFORM : public UTL_DSP_SINE_WAVEFORM
{

private:

	UnsignedM				UTPAverage;
	FloatM					Wait;

public:

	/// Constructor - saves parameters.
	UTL_DSP_NULL_WAVEFORM(
		const char* name,
		const PinML& pins,
		const FloatM& frequency,
		const FloatM& amplitude,
		const FloatM& phase,
		const FloatM& offset
		//const UnsignedM& average,
		//const FloatM& wait,
		//const UnsignedM& points,
		//const VIForceTypeS& forceType = VI_FORCE_V
		) 
		: UTL_DSP_SINE_WAVEFORM(name, pins, amplitude, offset, frequency, phase, 0)
	{
		//SetPoints(points);
		//Frequency = frequency;
		//UTPAverage = average;
		//Wait = wait;
	}

    /// Destructor
	virtual ~UTL_DSP_NULL_WAVEFORM() {}

	/// Sets the sine frequency. Clears the list of selected pins.
	//void SetFrequency(const FloatM& frequency) { Frequency = frequency; SetPrepareRequired(); }

    /// Returns the sine frequency.
	//const FloatM GetFrequency() const { return Frequency; }

	/// Sets the UTP average. Clears the list of selected pins.
	//void SetUTPAverage(const FloatM& average) { UTPAverage = average; SetPrepareRequired(); }

    /// Returns the UTP average.
	//const FloatM GetUTPAverage() const { return UTPAverage; }

	/// Sets the wait for the measure marker. Clears the list of selected pins.
	//void SetWait(const FloatM& wait) { Wait = wait; SetPrepareRequired(); }

    /// Returns the measure marker wait.
	//const FloatM GetWait() const { return Wait; }
};

/// Ramp waveform class
class UTL_DSP_RAMP_WAVEFORM : public UTL_DSP_WAVEFORM
{

private:

	FloatM					StartLevel;
	FloatM					StopLevel;

public:

	/// Constructor - saves the name, pins, start&stop levels, number of points, and force type.
	UTL_DSP_RAMP_WAVEFORM(
		const char* name,
		const PinML& pins,
		const FloatM& startLevel,
		const FloatM& stopLevel,
		const UnsignedM& points,
		const VIForceTypeS& forceType = VI_FORCE_V);

	/// Destructor
	~UTL_DSP_RAMP_WAVEFORM() {}

	/// Sets the start level. Clears the list of selected pins.
	void SetStartLevel(const FloatM& startLevel) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
	    StartLevel = startLevel; SetPrepareRequired(); }

    /// Returns the start level.
	const FloatM GetStartLevel() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return StartLevel; }

	/// Sets the stop level. Clears the list of selected pins.
	void SetStopLevel(const FloatM& stopLevel) { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	StopLevel = stopLevel; SetPrepareRequired(); }

    /// Returns the stop level.
	const FloatM GetStopLevel() const { 
    	std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return StopLevel; }

	/// Generates and returns ramp data in case the hardware can't do it.
    FloatM1D GenerateData() const;

private:
	void CalculateData(
		double const & startLevel,
		double const & stopLevel,
		unsigned int points,
		FloatS1D & dataS1D) const;
};

/// Triangle waveform class
class UTL_DSP_TRIANGLE_WAVEFORM : public UTL_DSP_WAVEFORM
{

private:

	FloatM					StartLevel;
	FloatM					PeakLevel;

public:

	/// Constructor - saves the name, pins, start&peak levels, number of points, and force type.
	UTL_DSP_TRIANGLE_WAVEFORM(
		const char* name,
		const PinML& pins,
		const FloatM& startLevel,
		const FloatM& peakLevel,
		const UnsignedM& points,
		const VIForceTypeS& forceType = VI_FORCE_V);

    /// Destructor
	virtual ~UTL_DSP_TRIANGLE_WAVEFORM() {}

	/// Sets number of points. It must be an even number (the last point is missing so that the wave can be repeated).
	virtual void SetPoints(const UnsignedM& points);

	/// Sets the start level. Clears the list of selected pins.
	void SetStartLevel(const FloatM& startLevel) { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	StartLevel = startLevel; SetPrepareRequired(); }

    /// Returns the start level.
	const FloatM GetStartLevel() const { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return StartLevel; }

	/// Sets the peak level. Clears the list of selected pins.
	void SetPeakLevel(const FloatM& peakLevel) { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	PeakLevel = peakLevel; SetPrepareRequired(); }

    /// Returns the peak level.
	const FloatM GetPeakLevel() const { 
	    std::lock_guard<std::recursive_mutex> lock(Mutex);
    	return PeakLevel; }

	/// Generates and returns triangle data in case the hardware can't do it.
    FloatM1D GenerateData() const;

private:
	void CalculateData(
		double const & startLevel,
		double const & peakLevel,
		unsigned int points,
		FloatS1D & dataS1D) const;

};

/// Serdes waveform class
class UTL_SERDES_WAVEFORM : public UTL_WAVEFORM
{
private:
    // Private enum / data members of the class

    // Length of the serdes waveform (in terms of symbols)
    UnsignedS NumSymbols;

    // Private methods of the class
    // None at present

public:
    ///  Constructror
    UTL_SERDES_WAVEFORM (const StringS& waveformName, const PinML& pins, UTL_WAVEFORM_TYPE wfType, const UnsignedS& numSymbols);

    /// Destructor
    virtual ~UTL_SERDES_WAVEFORM ();

    /// Returns the length of the serdes waveform.
    virtual UnsignedS GetNumSymbols () const;

// @cond INTERNAL
    // Returns the dump of object
    const UTL::StringS GetText () const;

    // Dumps the contents of the serdes waveform to standard output
    void Print (std::ostream &strm = std::cout) const;
// @endcond
}; 

/// Serdes sequence class
class UTL_SERDES_SEQUENCE : public UTL_SEQUENCE
{
public:
    /// Structure to store the sync word definition for the sequence.
    struct SyncWordDefs {
        /// Pins
        PinML   Pins;
        /// Sync word
        StringS SyncWord;
    /// Constructor - saves the sync word parameters
	SyncWordDefs (const PinML pins, const StringS syncWord) :
	    Pins (pins), SyncWord (syncWord)
	{ /* Intentionally left blank */ }
    }; // struct SyncWordDefs

    /// Structure to store the match word definition for the sequence.
    struct MatchWordDefs {
        /// Pins
        const PinML   Pins;
        /// Match word
        const StringS MatchWord;
        /// Match word index
        const IntS    MatchWordIndex;
    /// Constructor - saves the match word parameters
	MatchWordDefs (const PinML pins, const StringS matchWord, const IntS matchWordIndex) :
	    Pins (pins), MatchWord (matchWord), MatchWordIndex (matchWordIndex)
	{ /* Intentionally left blank */ }
    }; // struct MatchWordDefs

    /// Constructor
    UTL_SERDES_SEQUENCE (const char *seqName, const PinML &seqPins, const SERDES_DISPARITY disparityType, const UnsignedS &symbolLength);
    /// Destructor
    virtual ~UTL_SERDES_SEQUENCE ();

    /// Returns the disparity setting of the serdes sequencer.
    SERDES_DISPARITY GetDisparity () const;

    /// Returns the symbol length of the serdes sequencer.
    UnsignedS GetSymbolLength () const;

// @cond INTERNAL
    // Returns the dump of object
    const UTL::StringS GetText () const;
// @endcond
    /// Adds a new SyncWordDef to the sequence (after some basic validation).
    void AddSyncWord (UTL_SERDES_SEQUENCE::SyncWordDefs *syncWordDef);

    /// Returns the SyncWordDef for the given Pin
    UTL_SERDES_SEQUENCE::SyncWordDefs *FindSyncWordDef (const PinM &Pin, bool usePinTypeIfNotFound = true) const;

    // make sure that in SyncWordDefsVector, a SyncWord is defined for all the pins in the sequence
    void FillSyncWordDef();

    /// Adds a new MatchWordDef to the sequence (after some basic validation).
    void AddMatchWord (UTL_SERDES_SEQUENCE::MatchWordDefs *matchWordDef);

    /// Returns the MatchWordDef for the given Pin and MatchWordIndex.
    UTL_SERDES_SEQUENCE::MatchWordDefs *FindMatchWordDef (const PinM &Pin, const int MatchWordIndex) const;


    // Return wavelet control setting structure given the wavelet index
    SerdesWaveletControlSettingsStruct &GetWaveletStructSettings (int WaveletIndex);

    /// Dumps the contents of the serdes sequencer to standard output.
    void Print (std::ostream &strm = std::cout) const;

    static SyncWordDefs SyncWordDefStatic;

private:
    // Private enum / data members of the class
    SERDES_DISPARITY DisparityType;
    UnsignedS SymbolLength;
    std::vector<UTL_SERDES_SEQUENCE::SyncWordDefs *> SyncWordDefsVector;
    std::vector<UTL_SERDES_SEQUENCE::MatchWordDefs *> MatchWordDefsVector;

    // Private methods of the class
    // None at present
}; // class UTL_SERDES_SEQUENCE

/// Serdes sequence wavelet
class UTL_SERDES_WAVELET : public UTL_WAVELET
{
public:

private:
    SerdesWaveletControlSettingsStruct Settings;
    UTL_SERDES_SEQUENCE *Parent;
    StringS Instructions;
    bool SettingsUpdated;

    // Private methods of the class
    // Parse Instructions and fill-up the Settings struct.
    void UpdateSerdesSettingStruct ();

public:
    /// Constructor - saves the parameters.
    UTL_SERDES_WAVELET (UTL_SERDES_SEQUENCE *sequence, UTL_SERDES_WAVEFORM *waveform, const StringS& instructions);

    /// Destructor
    virtual ~UTL_SERDES_WAVELET ();

    /// Returns the wavelet settings.
    SerdesWaveletControlSettingsStruct &GetSettings ();

    // Validate the Instruction string.
    bool ValidateInstruction ();

    // Get the Repeat count
    virtual UnsignedS GetRepeatCountSetting ();

    // Get the Wavelet settings
    virtual StringS GetWaveletSettings (const bool AllSettings);

    // Get Instructions
    StringS GetInstructions() { return Instructions; }

}; // class UTL_SERDES_WAVELET




/// Sequence lookup
/** A helper function that looks up a sequence name with the UTL_WAVEFORM_MANAGER to get a pointer to 
    a sequence and then dynamically casts that sequence to a UTL_DSP_SEQUENCE pointer.  It also handles
    any errors in a common fashion so this code isn't repeated everywhere.  If the waveform name isn't 
    found then a "Sequence not found" error is reported.  If the dynamic cast returns NULL, then
    this would indicate an internal error where someone is using a non-DSP sequence with the DSP's
    waveform manager. */
///////////////////////////////////////////////////////////////////////////////
// SERDES Specific class to represent a serdes dataset waveform
///////////////////////////////////////////////////////////////////////////////
//
class UTL_SERDES_DATASET : public UTL_WAVEFORM
{
public:

protected:

    // Length of the serdes waveform (in terms of symbols)
    UnsignedS NumSymbols;

private:

    DatasetStruct DatasetConfiguration;
    UTL_SERDES_DATATYPE_ENUM DataType;
    StringS1D SymbolInstruction;
    bool SymbolDataChanged;
    bool SymbolInstructionsChanged;

public:
    // Public methods of the class

    // Construction and destruction of a Serdes specific dataset waveform
    UTL_SERDES_DATASET (const StringS& datasetName,
                        const PinML& pins,
                        const DatasetStruct& config,
                        const UTL_SERDES_DATATYPE_ENUM dataType,
                        const StringS1D& symbolInstruction);

    // old constructor required to remove build error
    UTL_SERDES_DATASET (const StringS& datasetName,
                        const PinML& pins,
                        const DatasetStruct& config,
                        const UnsignedM2D& symbolData,
                        const StringS1D& symbolInstruction);

    virtual ~UTL_SERDES_DATASET ();

    // Returns the length of the serdes dataset waveform
    virtual UnsignedS GetNumSymbols () const { return NumSymbols; }

    // Returns the Dataset Mode - "Drive", "Compare", "Acquire", or "Mask"
    StringS GetMode () const { return DatasetConfiguration.Mode; }

    // Returns the Location of user defined waveform source. - "SRAM" or "DRAM"
    StringS GetLocation () const { return DatasetConfiguration.Location; }
    void SetLocation(const StringS location) { DatasetConfiguration.Location = location; }

    // Returns the Built-in pattern - "PRBS5", etc.
    StringS GetBuiltInPattern () const { return DatasetConfiguration.BuiltIn; }

    // Return the Segment based instruction - "RPT #", etc.
    StringS GetSegmentInstruction () const { return DatasetConfiguration.Instr; }

    // Return the Symbol Instruction
    StringS1D &GetSymbolInstruction () { return SymbolInstruction; };

    // Validate every thing about the DatasetStruct.
    bool ValidateDatasetStructSettings ();

    // Returns the dump of object
    const UTL::StringS GetText () const;
    
    // Returns the type of data contained in the object
    UTL_SERDES_DATATYPE_ENUM GetDataType() const { return DataType; }

    // Dumps the contents of the serdes dataset waveform to standard output
    void Print (std::ostream &strm = std::cout) const;

    ///////////////////////////////
    //
    // For incremental operation ... TBD
    //
    ///////////////////////////////
    // Set the SymbolData.  Once processed, the SymbolDataChanged flag is set to true.
    // bool SetSymbolData (const UnsignedM2D& SymbolData);

    // Set the Symbol Instruction  Once processed, the SymbolInstructionsChanged flag is set to true.
    // bool SetSymbolInstructions (const StringS1D& SymbolInstruction);

    // Has any data changed
    // bool HasSymbolDataChanged () const { return SymbolDataChanged; }
    // bool HasSetSymbolInstructionsChanged () const { return SymbolInstructionsChanged; }

private:

}; // class UTL_SERDES_DATASET


class UTL_SERDES_DATASET_S1D : public UTL_SERDES_DATASET
{

private:

    UnsignedS1D SymbolData;

public:
    // Public methods of the class

    // Construction and destruction of a Serdes specific dataset waveform
    UTL_SERDES_DATASET_S1D (const StringS& datasetName,
                        const PinML& pins,
                        const DatasetStruct& config,
                        const UnsignedS1D& symbolData,
                        const StringS1D& symbolInstruction);
    virtual ~UTL_SERDES_DATASET_S1D ();

    // Return the SymbolData
    UnsignedS1D GetSymbolData () const { return SymbolData; }

}; // class UTL_SERDES_DATASET_S1D

class UTL_SERDES_DATASET_M1D : public UTL_SERDES_DATASET
{

private:

    UnsignedM1D SymbolData;

public:
    // Public methods of the class

    // Construction and destruction of a Serdes specific dataset waveform
    UTL_SERDES_DATASET_M1D (const StringS& datasetName,
                        const PinML& pins,
                        const DatasetStruct& config,
                        const UnsignedM1D& symbolData,
                        const StringS1D& symbolInstruction);
    virtual ~UTL_SERDES_DATASET_M1D ();

    // Return the SymbolData
    UnsignedM1D GetSymbolData () const { return SymbolData; }

}; // class UTL_SERDES_DATASET_M1D

class UTL_SERDES_DATASET_S2D : public UTL_SERDES_DATASET
{

private:

    UnsignedS2D SymbolData;

public:
    // Public methods of the class

    // Construction and destruction of a Serdes specific dataset waveform
    UTL_SERDES_DATASET_S2D (const StringS& datasetName,
                        const PinML& pins,
                        const DatasetStruct& config,
                        const UnsignedS2D& symbolData,
                        const StringS1D& symbolInstruction);
    virtual ~UTL_SERDES_DATASET_S2D ();

    // Return the SymbolData
    UnsignedS2D GetSymbolData () const { return SymbolData; }

}; // class UTL_SERDES_DATASET_S2D


// Leave the UTL_SERDES_DATASET to define UnsignedM2D data, it is used by other
// parts of the system with this name.
class UTL_SERDES_DATASET_M2D : public UTL_SERDES_DATASET
{

private:

    UnsignedM2D SymbolData;

public:
    // Public methods of the class

    // Construction and destruction of a Serdes specific dataset waveform
    UTL_SERDES_DATASET_M2D (const StringS& datasetName,
                        const PinML& pins,
                        const DatasetStruct& config,
                        const UnsignedM2D& symbolData,
                        const StringS1D& symbolInstruction);
    virtual ~UTL_SERDES_DATASET_M2D ();

    // Return the SymbolData
    UnsignedM2D GetSymbolData () const { return SymbolData; }

}; // class UTL_SERDES_DATASET_M2D


///////////////////////////////////////////////////////////////////////////////
// SERDES Specific class to represent a dataset wavelet
///////////////////////////////////////////////////////////////////////////////
//
class UTL_SERDES_DATASET_WAVELET : public UTL_WAVELET
{
public:
private:
    SerdesWaveletControlSettingsStruct Settings;
    UTL_SERDES_SEQUENCE *Parent;
    UTL_SERDES_DATASET *Dataset;
    bool SettingsUpdated;
    bool waveletFragmented;

    // Private methods of the class
    // Parse Instructions and fill-up the Settings struct.
    void UpdateSerdesSettingStruct ();

    // Fragment the wavelet
    bool fragmentWavelet ();

    // Need vector of UTL_SERDES_WAVELET's that is the result of Fragmenting the Parent wavelet.
    std::vector<UTL_SERDES_WAVELET *> waveletFragmentList;


public:
    // Construction and destruction of a DSP specific arbitrary waveform
    UTL_SERDES_DATASET_WAVELET (UTL_SERDES_SEQUENCE *sequence, UTL_SERDES_DATASET *dataset);
    virtual ~UTL_SERDES_DATASET_WAVELET ();

    // Get settings for wavelet
    SerdesWaveletControlSettingsStruct &GetSettings ();

    // Process the wavelet and fragment it if there any symbol instructions, etc.
    bool ValidateAndProcessWavelet ();

    // Get the Repeat count
    virtual UnsignedS GetRepeatCountSetting ();

    // Get the Wavelet settings
    virtual StringS GetWaveletSettings (const bool AllSettings);

    // Returns pointer to embedded datasset of wavelet
    UTL_SERDES_DATASET* GetDataset() const { return Dataset; }

}; // class UTL_SERDES_DATASET_WAVELET

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------

// Helper function that looks up a sequence name with the UTL_WAVEFORM_MANAGER to get a pointer to
// any errors in a common fashion so this code isn't repeated everywhere.  If the waveform name isn't
UTL_DSP_SEQUENCE* FindDSPSequence(const UTL_WAVEFORM_MANAGER* WaveformManager,
                                  const StringS& Sequence);


/// Waveform lookup
/** A helper function that looks up a waveform name with the UTL_WAVEFORM_MANAGER to get a pointer to 
    a waveform and then dynamically casts that waveform to a UTL_DSP_WAVEFORM pointer.  It also handles
    any errors in a common fashion so this code isn't repeated everywhere.  If the waveform name isn't 
    found then a "Waveform not found" error is reported.  If the dynamic cast returns NULL, then
    this would indicate an internal error where someone is using a non-DSP waveform with the DSP's
    waveform manager. */

UTL_DSP_WAVEFORM* FindDSPWaveform(
    const UTL_WAVEFORM_MANAGER* WaveformManager,
    const StringS& Waveform);

/// Sine waveform lookup
/** A helper function that looks up a waveform name with the UTL_WAVEFORM_MANAGER to get a pointer to 
    a waveform and then dynamically casts that waveform to a UTL_DSP_SINE_WAVEFORM pointer.  It also 
    handles any errors in a common fashion so this code isn't repeated everywhere.  If the waveform 
    name isn't found then a "Waveform not found" error is reported.  If the dynamic cast returns NULL, 
    then this would indicate that a waveform with this name was found, but it wasn't a ramp waveform. */
UTL_DSP_SINE_WAVEFORM* FindSineWaveform(
    const UTL_WAVEFORM_MANAGER* WaveformManager,
    const StringS& Waveform);

/// Ramp waveform lookup
/** A helper function that looks up a waveform name with the UTL_WAVEFORM_MANAGER to get a pointer to 
    a waveform and then dynamically casts that waveform to a UTL_DSP_RAMP_WAVEFORM pointer.  It also 
    handles any errors in a common fashion so this code isn't repeated everywhere.  If the waveform 
    name isn't found then a "Waveform not found" error is reported.  If the dynamic cast returns NULL, 
    then this would indicate that a waveform with this name was found, but it wasn't a ramp waveform. */
UTL_DSP_RAMP_WAVEFORM* FindRampWaveform(
    const UTL_WAVEFORM_MANAGER* WaveformManager,
    const StringS& Waveform);

/// Ramp waveform lookup
/** A helper function that looks up a waveform name with the UTL_WAVEFORM_MANAGER to get a pointer to 
    a waveform and then dynamically casts that waveform to a UTL_DSP_TRIANGLE_WAVEFORM pointer.  It also 
    handles any errors in a common fashion so this code isn't repeated everywhere.  If the waveform 
    name isn't found then a "Waveform not found" error is reported.  If the dynamic cast returns NULL, 
    then this would indicate that a waveform with this name was found, but it wasn't a ramp waveform. */
UTL_DSP_TRIANGLE_WAVEFORM* FindTriangleWaveform(
    const UTL_WAVEFORM_MANAGER* WaveformManager,
    const StringS& Waveform);

/// Serdes waveform lookup
/** A helper function that looks up a waveform name with the UTL_WAVEFORM_MANAGER to get a pointer to
    a waveform and then dynamically casts that waveform to a UTL_SERDES_WAVEFORM pointer.  It also handles
    any errors in a common fashion so this code isn't repeated everywhere.  If the waveform name isn't
    found then a "Waveform not found" error is reported.  If the dynamic cast returns NULL, then
    this would indicate an internal error where someone is using a Non-Serdes waveform with the SERDES's
    waveform manager. */
UTL_SERDES_WAVEFORM* FindSerdesWaveform (const UTL_WAVEFORM_MANAGER* WaveformManager, const StringS& Waveform, bool ReportError = true);

/// Serdes sequence lookup
/** Helper function that looks up a sequence name with the UTL_WAVEFORM_MANAGER to get a pointer to 
    a sequence and then dynamically casts that sequence to a UTL_SERDES_SEQUENCE pointer.
    It also handles any errors in a common fashion so this code isn't repeated everywhere.
    If the sequence name isn't found then a "Sequence not found" error is reported.
    If the dynamic cast returns NULL, then this would indicate an internal error where someone is
    using a Non-Serdes sequence with the SERDES's waveform manager. */
UTL_SERDES_SEQUENCE* FindSerdesSequence (const UTL_WAVEFORM_MANAGER* WaveformManager, const StringS& Sequence, bool ReportError = true);

//-------------------------------------------------------------------------------------------------
// Helper function that looks up a dataset name with the UTL_WAVEFORM_MANAGER to get a pointer to
// a dataset and then dynamically casts that dataset to a UTL_SERDES_DATASET pointer.  It also handles
// any errors in a common fashion so this code isn't repeated everywhere.  If the dataset name isn't
// found then a "Dataset not found" error is reported.  If the dynamic cast returns NULL, then
// this would indicate an internal error where someone is using a Non-Serdes dataset with the SERDES's
// waveform manager.
//-------------------------------------------------------------------------------------------------
UTL_SERDES_DATASET* FindSerdesDataset (const UTL_WAVEFORM_MANAGER* WaveformManager, const StringS& Dataset, bool ReportError = true);

//-------------------------------------------------------------------------------------------------
// Helper function that parses a Serdes segment control instruction.  Any errors found during the parse
// is handled.  This will also fill in the SerdesWaveletControlSettingsStruct that is referenced in
// except for the Waveform name and the Match Word value.
// return: 1 - no errors, 0 - failed, -1 - empty line no tokens
//-------------------------------------------------------------------------------------------------
int ParseSerdesSegmentControlInstruction (StringS& Instructions,
                                           SerdesWaveletControlSettingsStruct& Settings,
                                           const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
                                           const bool ReportError = false);

//-------------------------------------------------------------------------------------------------
// Helper function to fill in the SerdesWaveletControlSettingsStruct that is referenced 
// with default values.
//-------------------------------------------------------------------------------------------------
void SetWaveletSettingsDefaults( SerdesWaveletControlSettingsStruct& Settings );

//-------------------------------------------------------------------------------------------------
// UTL_DIGITAL_SEND_WAVEFORM_MANAGER
//-------------------------------------------------------------------------------------------------
typedef std::vector<UTL_DIGITAL_SEND_WAVEFORM *> UTL_DIGITAL_SEND_LIST;

class UTL_DIGITAL_SEND_WAVEFORM_MANAGER : public UTL_WAVEFORM_MANAGER
{
 private:
    // singleton
    UTL_DIGITAL_SEND_WAVEFORM_MANAGER();

    // destructor
    ~UTL_DIGITAL_SEND_WAVEFORM_MANAGER();

    // no copies allowed
    UTL_DIGITAL_SEND_WAVEFORM_MANAGER(const UTL_DIGITAL_SEND_WAVEFORM_MANAGER &);
    UTL_DIGITAL_SEND_WAVEFORM_MANAGER & operator=(const UTL_DIGITAL_SEND_WAVEFORM_MANAGER &);

	unordered_map_digital_send_group DigitalSendGroups;

    // If one send in a group is the _StartedDSPSend, then all the sends in the group have
    // been started. a call to StartDigitalSend() will erase the previous StartedDSPSend
    std::map<int, UTL_DIGITAL_SEND_LIST> StartedDSPSends;

    // copy StartedDSPSend to ActiveDSPSend at the end of ValidateDigitalSends() call,
    // clear StartedDSPSend at the same time
    std::map<int, UTL_DIGITAL_SEND_LIST> ActiveDSPSends;

    std::map<int, UTL_DIGITAL_SEND_WAVEFORM*> StartedRegSend;
    std::map<int, UTL_DIGITAL_SEND_WAVEFORM*> ActiveRegSend;

    static std::map<int, UTL_DIGITAL_SEND_WAVEFORM_MANAGER *> &Instances(); // one manager per namespaceID

 public:
    /// Returns the instance of the digital send waveform manager.
     static UTL_DIGITAL_SEND_WAVEFORM_MANAGER* GetInstance();

     UTL_DIGITAL_SEND_WAVEFORM* FindDigitalSendWaveform (const StringS& name, bool ReportError = true);

     void AddDigitalSendGroup (UTL_DIGITAL_SEND_GROUP* group);

     // find the UTL_DIGITAL_SEND_GROUP with this name, if any
     UTL_DIGITAL_SEND_GROUP * FindDigitalSendGroup(const StringS&name, bool ReportError = true);

     void AddDigitalSend(UTL_DIGITAL_SEND_WAVEFORM *send);

     void RemoveDigitalSend(UTL_DIGITAL_SEND_WAVEFORM *send);

     void RemoveAllDigitalSends();

     // set started sends
     void SetStartedDSPSends(const StringS1D &names);

     void SetStartedRegSend(const StringS &name);

     void PutBackStartedDigitalSends() 
     { 
	 StartedDSPSends = ActiveDSPSends;
	 StartedRegSend = ActiveRegSend;
     }

	bool HasStartedDSPSend()
	{
		for (std::map<int, UTL_DIGITAL_SEND_LIST>::const_iterator it = StartedDSPSends.begin(); it != StartedDSPSends.end(); ++it) {
			if (it->second.size() > 0)
				return true;
		}
		return false;
	}

	bool HasStartedRegSend()
	{
		for (std::map<int, UTL_DIGITAL_SEND_WAVEFORM*>::const_iterator it = StartedRegSend.begin(); it != StartedRegSend.end(); ++it) {
			if (it->second != NULL)
				return true;
		}
		return false;
	}


	 std::map<int, UTL_DIGITAL_SEND_LIST>&  GetStartedDSPSends()  { return StartedDSPSends; }
     std::map<int, UTL_DIGITAL_SEND_WAVEFORM*>& GetStartedRegSend()  { return StartedRegSend; }

     void ClearStartedDSPSends() {
	 for (std::map<int, UTL_DIGITAL_SEND_LIST>::iterator it = StartedDSPSends.begin(); it != StartedDSPSends.end(); ++it) {
	     it->second.clear();
	 }
	      
	 StartedDSPSends.clear(); 
     }

     void ClearStartedRegSend() { StartedRegSend.clear(); }

     void ClearActiveDSPSends() { 
	 for (std::map<int, UTL_DIGITAL_SEND_LIST>::iterator it = ActiveDSPSends.begin(); it != ActiveDSPSends.end(); ++it) {
	     it->second.clear();
	 }
         ActiveDSPSends.clear(); 
     }

     void ClearActiveRegSend() { ActiveRegSend.clear(); }

     // cross check between the sendrefs in the PatternBurst and started register send
     bool ValidateAndActivateStartedRegSend (const std::vector<StringS> &refNameList);

     // cross check between the sendrefs in the PatternBurst and started DSP sends
     bool ValidateAndActivateStartedDSPSends(const std::vector<StringS> &refNameList);

     // set _startedSend and _activeSend to NULL, currently called at Start of Test
     void InitializeCache();

     // call InitializeCache() on the manager for all namespaces
     static void InitializeCacheForAllInstances();

     // delete send waveform manager for all namespaces
     static void DeleteAllInstances();

     void Print (std::ostream &strm = std::cout);

};

//-------------------------------------------------------------------------------------------------
// UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER
//-------------------------------------------------------------------------------------------------

typedef std::vector<UTL_DIGITAL_CAPTURE_WAVEFORM *> UTL_DIGITAL_CAPTURE_LIST;

class UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER : public UTL_WAVEFORM_MANAGER
{
 private:
    // singleton
    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER();

    // destructor
    ~UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER();

    // no copies allowed
    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER(const UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER &);
    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER & operator=(const UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER &);

    // a call to SetStartDigitalCaptures() will erase the previous StartedDigitalCaptures
    std::map<int, UTL_DIGITAL_CAPTURE_LIST> StartedDigitalCaptures;

    // copy StartedDigitalCapture to ActiveDigitalCapture at the end of ValidateDigitalCaptures() call,
    // clear StartedDigitalCapture at the same time
    std::map<int, UTL_DIGITAL_CAPTURE_LIST> ActiveDigitalCaptures;

    static std::map<int, UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *> &Instances(); // one manager per namespaceID

 public:
    /// Returns the instance of the digital capture waveform manager.
     static UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER* GetInstance();

     UTL_DIGITAL_CAPTURE_WAVEFORM* FindDigitalCaptureWaveform (const StringS& name, bool ReportError = true);

     void RemoveDigitalCapture(UTL_DIGITAL_CAPTURE_WAVEFORM *capture);

     void RemoveAllDigitalCaptures();

     // set started captures
     void SetStartedDigitalCaptures(const StringS1D &names);

     bool HasStartedDigitalCapture()
     {
     	for (std::map<int, UTL_DIGITAL_CAPTURE_LIST>::const_iterator it = StartedDigitalCaptures.begin(); it != StartedDigitalCaptures.end(); ++it) {
     		if (it->second.size() > 0)
     			return true;
     	}
     	return false;
     }

     // has this capture been active
     bool DigitalCaptureActive(const UTL_DIGITAL_CAPTURE_WAVEFORM *capture);

     std::map<int, UTL_DIGITAL_CAPTURE_LIST>&  GetStartedDigitalCaptures() { return StartedDigitalCaptures; }

     void ClearStartedDigitalCaptures() { StartedDigitalCaptures.clear(); }

     void ClearActiveDigitalCaptures() { ActiveDigitalCaptures.clear(); }

     // cross check between the capturerefs in the PatternBurst and started captures
     bool ValidateAndActivateStartedCaptures(const std::vector<StringS> &refNameList);

     // set _startedCapture and _activeCapture to NULL, currently called at Start of Test
     void InitializeCache();

     // call InitializeCache() on the manager for all namespaces
     static void InitializeCacheForAllInstances();

     // delete capture waveform manager for all namespaces
     static void DeleteAllInstances();
};

// ---------------------------------------------------------------------------

/// VI SLMS sequence class. 
/** This object only stores the sequence information. It gets applied to the hardware by the VI.EndSequence statement. */
class UTL_VI_SLMS_SEQUENCE : public UTL_SEQUENCE
{
private:
    bool ValidDefine;

public:

    /// Constructor - saves the name and the pins.
    UTL_VI_SLMS_SEQUENCE(const char* name, const PinML& pins) : UTL_SEQUENCE(name, pins), ValidDefine(false) {
        // Intentionally left blank
    }
    
    /// Destructor
    virtual ~UTL_VI_SLMS_SEQUENCE() {
        // Intentionally left blank
    }

    void SetValidDefine(bool valid) {
        ValidDefine = valid;
    }

    bool GetValidDefine() const {
        return ValidDefine;
    }
};


/// VI SLMS sequence wavelet class.
/** This object only stores the wavelet information. It gets applied to the hardware by the VI.EndSequence statement. */
class UTL_VI_SLMS_WAVELET : public UTL_WAVELET
{
private:
    VILeakageWavelet Settings;

public:

    /// Constructor - saves the waveform and wavelet parameters.
    UTL_VI_SLMS_WAVELET(const VILeakageWavelet& settings) : UTL_WAVELET(NULL), Settings(settings) {
        // Intentionally left blank
    }
    
    /// Destructor
    virtual ~UTL_VI_SLMS_WAVELET() {
        // Intentionally left blank
    }

    /// Returns the wavelet settings.
    VILeakageWavelet &GetSettings() { return Settings; }
};

/// VI sequence lookup
/** Helper function that looks up a sequence name with the UTL_WAVEFORM_MANAGER to get a pointer to 
    a sequence and then dynamically casts that sequence to a UTL_VI_SLMS_SEQUENCE pointer.
    It also handles any errors in a common fashion so this code isn't repeated everywhere.
    If the sequence name isn't found then a "VI Sequence not found" error is reported.
    If the dynamic cast returns NULL, then this would indicate an internal error where someone is
    using a Non-VI sequence with the VI's waveform manager. */
UTL_VI_SLMS_SEQUENCE* FindVISLMSSequence (const UTL_WAVEFORM_MANAGER* WaveformManager, const StringS& Sequence, const UTL::StringS& MethodName, bool ReportError = true);


//-------------------------------------------------------------------------------------------------
// RF waveform/sequence classes
//-------------------------------------------------------------------------------------------------
/** These objects only store the waveform information.
    They are applied to the per pin cache by the RF.Prepare statement. */
class UTL_RF_WAVEFORM : public UTL_WAVEFORM
{
    friend class UTL_RF_WAVEFORM_MANAGER;

private:
    FloatM Papr; // Peak to Average Power Ratio

    RFModulationModeS SelectedModulationMode;
    RFToneS SelectedTone;

public:
    // Constructor - saves the parameters 
    UTL_RF_WAVEFORM(char const *name,
                    PinML const &pins,
                    FloatM const &papr = 0.0);

    // Destructor
    virtual ~UTL_RF_WAVEFORM() {}

    // selects ModulationMode and Tone
    void SetSelection(RFModulationModeS const &ModulationMode, RFToneS const &Tone);
    void ClearSelection();

    // Sets the Peak to Average Power Ratio of the waveform.
    void SetPapr(FloatM const &papr) { 
        //std::lock_guard<std::recursive_mutex> lock(Mutex);
        Papr = papr;
        SetPrepareRequired();
    }
    // Returns the Peak to Average Power Ratio.
    FloatM const &GetPapr() const {
        //std::lock_guard<std::recursive_mutex> lock(Mutex);
        return Papr;
    }
    // Returns the Selected Modulation Mode.
    RFModulationModeS const &GetSelectedModulationMode() const { return SelectedModulationMode; }
    // Returns the Selected Tone.
    RFToneS const &GetSelectedTone() const { return SelectedTone; }
};

// Warning: works only as long as polymorphism is not used (aka GetInstance() must be stored as UTL_RF_WAVEFORM_MANAGER*, not as UTL_WAVEFORM_MANAGER*).
// TODO for polymorphism to work the following methods in base class UTL_WAVEFORM_MANAGER must be virtual:
//  ~UTL_WAVEFORM_MANAGER, Delete, SetPrepared, UnselectAll
//  Notice that this change will trigger ABI incompatibilities thus must be done in a major release.
class UTL_RF_WAVEFORM_MANAGER : public UTL_WAVEFORM_MANAGER
{
public:
    // Returns the RF instance of the waveform manager.
    static UTL_RF_WAVEFORM_MANAGER *GetInstance();

    // Destructor
    ~UTL_RF_WAVEFORM_MANAGER();

    enum Capability { // bitmask of capabilities (extend by adding a new bit and OR it into CAPABILITY_ALL)
        CAPABILITY_NONE = 0x0,
        CAPABILITY_ALL  = 0x1
    };

    // Warning: capabilities active for all rf brick types in a mixed bricks configuration (possibly slower for all bricks)
    void AddCapability(Capability capability) { capabilities |= capability; }
    bool IsActive(Capability capability = CAPABILITY_ALL) const { return capabilities & capability; } // class's capabilities are active
    void Prepare();
    void SetPrepared(bool status = true);
    void UnselectAll(); // Removes all entries from the lists of selected waveforms without deleting the waveform objects
    void Delete(UTL_WAVEFORM *waveform); // sequence handled as waveform
	UTL_WAVEFORM *FindWaveform(char const *waveformName) const; // sequence handled as waveform
    UTL_RF_WAVEFORM *FindRFWaveform(int Pgid, RFToneS const &Tone); // Only use UTL_RF_WAVEFORM, no UTL_SEQUENCE

private:
    // Static instance of the waveform manager for the RF instrument
    static UTL_RF_WAVEFORM_MANAGER *RFInstance;

    unsigned capabilities;

    // store by pgid because variables in UTL_RF_WAVEFORM are unique per PinM
    // TODO replace map by fixed size array if too slow (max 32 rf ports)
    typedef std::map<int, UTL_RF_WAVEFORM *> WaveformByPgidMap; // map<pgid, UTL_RF_WAVEFORM *> , unique pgid represents the PinM
    WaveformByPgidMap waveformByPgidsTone1; // clear and fill at prepare
    WaveformByPgidMap waveformByPgidsTone2; // clear and fill at prepare

    // Singleton Constructor
    UTL_RF_WAVEFORM_MANAGER();

    void ClearWaveformSelections();

    // no copies allowed
    UTL_RF_WAVEFORM_MANAGER(UTL_RF_WAVEFORM_MANAGER const &) = delete;
    UTL_RF_WAVEFORM_MANAGER &operator=(UTL_RF_WAVEFORM_MANAGER const &) = delete;
};
}  // End namespace


