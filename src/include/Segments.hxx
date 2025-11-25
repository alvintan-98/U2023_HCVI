#if !defined (EV_SEGMENT_HXX)
#define EV_SEGMENT_HXX

/* *****************************************************************************
   File:	        Segments.hxx
   Created:	        04-15-2003  Henk Zantman
   Purpose:	        Source file for Segment related objects
   Implementation file: /vobs/src/4gl/class/pat_support/Segments.cxx and
                        /vobs/src/4gl/class/pat_support/Segments_Stage3.cxx

   ***************************************************************************** */

#include <Multisite.hxx>
#include <vector>

/* ***************************************************************************** */

const int ev_MaxSegment        = 16;                 // max number of hardware segments
const int ev_MaxVSegment       = 1024;               // max number of virtual segments
const int ev_NoSegment         = ev_MaxSegment + 1;  // invalid indicator
const int ev_NoVSegment        = ev_MaxVSegment + 1; // invalid indicator
const int MIN_PINS_PER_SEGMENT = 16;                 // minimum pins per PEVCX (for Vx4 = 16 *)
const int ev_MaxSegmentBits    = EV_MAX_POSSIBLE_TESTER_PINS_PER_TPA / MIN_PINS_PER_SEGMENT;        // for Vx4A: 1024/16 = 64
const int ev_NumBitsPerWord    = static_cast<int>(sizeof(unsigned32) * 8);
const int ev_NumSegmentWords   = (ev_MaxSegmentBits+ev_NumBitsPerWord-1)/ev_NumBitsPerWord; // for Vx4A: (64+31)/32 = 2

enum ev_FunctionDataType {
    EV_BOARD_CONFIG_PER_SITE_SEGMENT,
    EV_BOARD_CONFIG,
    EV_SEGMENT_CONTEXT,
    EV_SSMODE_CONTEXT,
    EV_TRIGGER_CONFIG,
    EV_TRIGGER_CONFIG_PARTIAL,
    EV_DOMAIN_CONTEXT,
    EV_TEST_DOMAIN_SET
};

/* ***************************************************************************** */

const int EVr_PT_INVALID_VSEGID          = -1;	// invalid VSegmentId indicator 
const int EVr_PT_RESTORE_SECTION_SEGMENT = -2;	// indicator to restore Section Segment Context
const int EVr_PT_RESTORE_TEST_SEGMENT    = -3;	// indicator to restore Test Segment Context
const int EVr_PT_ENABLE_SITESET          = -4;	// indicator to enable segments for sites belonging to EnableSiteSet
const int EVr_PT_SINGLE_SEGMENT_VSEGID   = 0;	// non-fractional bus segment VSegmentId indicator

/* ***************************************************************************** */

#if !defined (PHASE_TPA)

#include <symtab.hxx>

#define EV_INVALID_SEGMENTSET_ID -1

#endif  // #if !defined (PHASE_TPA)


/* ***************************************************************************** */

/* 
 *  ev_SegmentConfig class is used to hold the pin card assignment for a virtual igen. It contains
 *  the virtual igen number along with a bit field containing one bit per PECVX card 
 */

class ev_SegmentConfig {
    public:
        ev_SegmentConfig ();
        ev_SegmentConfig (unsigned32 other_data[ev_NumSegmentWords], int id = -1);      /* creates a config based on an array of words */
        ev_SegmentConfig (int *channels, int num, int id = -1);      /* creates a config based on provided tester channels */
        ev_SegmentConfig (const ev_SegmentConfig &other);              /* copy constructor */
        ~ev_SegmentConfig ();

        ev_SegmentConfig &operator =  (const ev_SegmentConfig &other);
        ev_SegmentConfig  operator |  (const ev_SegmentConfig &other);
        ev_SegmentConfig  operator ^  (const ev_SegmentConfig &other);
        ev_SegmentConfig  operator &  (const ev_SegmentConfig &other);
        ev_SegmentConfig &operator |= (const ev_SegmentConfig &other);
        ev_SegmentConfig &operator &= (const ev_SegmentConfig &other);
        ev_SegmentConfig &operator ^= (const ev_SegmentConfig &other);
        boolean           operator == (const ev_SegmentConfig &other) const;
        boolean           operator != (const ev_SegmentConfig &other) const;
        boolean           operator && (const ev_SegmentConfig &other) const;
        boolean           operator || (const ev_SegmentConfig &other) const;

        void       Clear ();                              /* clears the data members (all bits and flags) */
        void       Set (int bit);                         /* sets an individual bit / pecvx card */
        boolean    Get (int bit) const;                   /* returns TRUE/FALSE if bit is set/reset */

        boolean    ContainsChannel (int tester_ch) const; /* returns TRUE/FALSE if given tester channel is part of this config */
        void       SetVirtualSegmentID (int vseg_id);
        int        GetVirtualSegmentID () const;
        void       SetSite (int site);
        int        GetSite () const;
        void       GetCards (int *cards, int &num_cards) const;
        void       GetNumSegmentBits (int *bits_array, int &num_bits) const;
        void       SetData (int *channels, int num, int vsegid, int site = ev_AllSites);
        void       AddChannel (int tester_ch);
    
        void       DebugDump (FILE *fout = stderr, unsigned int indent = 0) const;

    private:
        int VSegmentId;    // Virtual Segment Id of the current SegmentConfig object
        short Site;          // Valid values are 1 to ev_MaxSite, 0 indicates ev_AllSites or ev_NoSite
        short ContainsMsd;   // TRUE if the object contains msd 
        unsigned32 data[ev_NumSegmentWords];        /* VX4 - 64 bits, one bit per PECVX card */
}; // class ev_SegmentConfig

/* ***************************************************************************** */

struct ev_VSegmentInfo_struct {
private:
    int32 VSegmentIds[ev_MaxSegment];   /* arbitrary index, contains vsegment id */
    int   NumSegments;
    bool  HardwareMultisiteFlag;        /* true, if current domain needs HWMS support */

public:
    ev_VSegmentInfo_struct ();
    void Clear ();
    int32 NumVSegmentIds () const;	/* returns total number of VSegmentIds (VSegmentIds assumed to be compressed, i.e., no holes in between) */
    int32 operator[] (int index) const;	/* returns index'th VSegmentId */
    bool HasHardwareMultisite () const;
    bool operator== (const ev_VSegmentInfo_struct &other) const;
    void SetSegment (int vseg);         /* adds vseg to existing data */
    void DebugDump (FILE *fout=stdout, unsigned int indent=0) const;
};

/* ***************************************************************************** */

class ev_TestSectionInfo {
private:
    int32 NumSections;
    int32 SectionIds [ev_MaxSegment];	/* arbitrary index, contains section id */

    void Zap ();

public:
    ev_TestSectionInfo ();
    ev_TestSectionInfo (const ev_TestSectionInfo &other);		// Copy constructor (Not implemented)
    ev_TestSectionInfo &operator= (const ev_TestSectionInfo &other);	// Assignment operator (Not implemented)

    int32 NumSectionIds () const;	/* returns total number of SectionIds (SectionIds assumed to be compressed, i.e., no holes in between) */
    void AddSectionId (int section_id);
    boolean AddMasterSectionId (int section_id);
    int32 operator[] (int index) const;	/* returns index'th SectionId */
    boolean operator== (const ev_TestSectionInfo &other) const;
    void DebugDump (FILE *fout = stdout, unsigned int indent = 0) const;
};

/* ***************************************************************************** */

#if !defined(TPA)

// #include <IntArray.hxx>
// #include <Int2dArray.hxx>

/*
 *  ev_VSegmentInfo contains an array of vitual segment ids. Use ev_VSegmentIterator as iterator 
 */
class ev_VSegmentInfo : public IntArray {
    friend class ev_VSegmentIterator;
    public:
    	ev_VSegmentInfo (const ev_ShmDebugInfo &debugInfo);
    	ev_VSegmentInfo (const ev_ShmDebugInfo &debugInfo, int vseg);
    	ev_VSegmentInfo (const ev_ShmDebugInfo &debugInfo, int *array, int num_segments);
    	ev_VSegmentInfo (const ev_VSegmentInfo &other, const ev_ShmDebugInfo &debugInfo);
    	ev_VSegmentInfo (const ev_VSegmentInfo_struct &other_struct, const ev_ShmDebugInfo &debugInfo);
    	~ev_VSegmentInfo();
        int operator==(const IntArray &) const; // to work around a compiler warning: "hides the function PrimitiveArray..."
        int operator==(const ev_VSegmentInfo &) const;
    
        void         SetSegment (int vseg);           /* adds vseg to existing data */
        void         Clear ();                        /* clear exiting data to all 0 (i.e. no segments) */
        int          GetNumSegments () const;         /* returns the number of segments */
        void         DebugDump (FILE *fout = stderr, int indent = 0) const;
    private: 
        int          NumSegments;
};

inline void    ev_VSegmentInfo::Clear ()                     { Zap(); NumSegments = 0; }
inline int     ev_VSegmentInfo::GetNumSegments () const      { return NumSegments; }

/* ***************************************************************************** */

/* 
 *  ev_VSegmentContext is a stack (with Push, Pop, Peep functionality) of ev_VSegmentInfo. 
 */
class ev_VSegmentContext : public ev_VSegmentInfoArray {
    friend class EV_TestProg;
    public:
        ev_VSegmentContext (const ev_ShmDebugInfo &debugInfo);
    private:
        ev_VSegmentContext (const ev_VSegmentContext  &);                                         // not implemented
        ev_VSegmentContext (const ev_VSegmentContext  &stack, const ev_ShmDebugInfo &debugInfo);

        int Top;   /* always points to the next empty location in the stack */

        ev_VSegmentInfo &operator[](int ii);
	const ev_VSegmentInfo &operator[](int ii) const;

        int              Push (int vsegid);                      /* push the stack and set one vsegment id */
        ev_VSegmentInfo &Pop ();                                 /* pop the stack and return a reference to the current position */
        ev_VSegmentInfo &Peep ();                                /* return the current content of the stack */
};

/* ***************************************************************************** */

/* 
 *  ev_VSegmentIterator iterates a ev_VSegmentInfo or ev_VSegmentInfo_struct, providing virtual segment ids 
 */
class ev_VSegmentIterator
{
    public:
        ev_VSegmentIterator (const ev_VSegmentInfo &vseg);
        ev_VSegmentIterator (const ev_VSegmentInfo_struct &vseg_struct);
        ~ev_VSegmentIterator ();
    
        int      Start ();              /* initializes the iterator, and returns the first set segment */
        int      Next ();               /* returns the next set segment */
        boolean  Done () const;         /* returns flag indicating the the iterator is done */
        int      VSegment () const;     /* returns the current set segment */

    private:
        bool                          VSegInfo_or_Struct;       /* defines whether the iterator is oprating on ev_VSegmentInfo or ev_VSegmentInfo_struct */
        const ev_VSegmentInfo        *RefVSegmentInfoPtr;       /* pointer to the ev_VSegmentInfo on which to iterate */
        const ev_VSegmentInfo_struct *RefVSegmentInfoStructPtr; /* pointer to the ev_VSegmentInfo_struct on which to iterate */
        int                           word_index;               /* points to the active word in the IntArray - range from 0 to 31 (ev_MaxVSegment/ev_NumBitsPerWord) */
        int                           bit_index;                /* the current bit index - range from 0 to 31 */
        int                           num_words;                /* the size of (*RefVSegmentInfoPtr) */
        int                           vsegment;                 /* hold the current segment number, updated with each loop through the iterator */
};

inline int     ev_VSegmentIterator::Start ()         { bit_index=0; word_index=0; vsegment=0; return Next(); }
inline boolean ev_VSegmentIterator::Done() const     { return ((boolean)(vsegment == ev_NoVSegment)); }
inline int     ev_VSegmentIterator::VSegment() const { return vsegment; }

#endif /* !defined(TPA) */

/* ***************************************************************************** */

//==============================================================================================
// EV_SegmentTrigObj - This object contains the trigger setups assigned for this segment
//		       based on segid.
//==============================================================================================

enum evST_trigger_t {
    EVST_VxTrigBrd      = 0x00,
    EVST_Act01TrigBrd   = 0x01,
    EVST_Act02TrigBrd   = 0x02,
    EVST_Act03TrigBrd   = 0x03,
    EVST_TRTrigBrd      = 0x04,
    EVST_MAX_TRIGGER    = 0x05,         // Used for storage allocation and array boundy checking

    EVST_Usr01TrigBrd   = 0x11,         // Mapped the storage on EVST_Act01TrigBrd
    EVST_Usr02TrigBrd   = 0x12,         // Mapped the storage on EVST_Act02TrigBrd
    EVST_Usr03TrigBrd   = 0x13,         // Mapped the storage on EVST_Act03TrigBrd
    EVST_Usr04TrigBrd   = 0x10,         // Mapped the storage on EVST_VxTrigBrd
    EVST_UsrTrigBrdType = 0x10,
    EVST_UsrTrigCnvtMsk = 0x03
};

enum evST_trigger_type_t {
    EVST_NoTrigger      = 0x0,          // Indicates Not used
    EVST_TRTrigger      = 0x1,          // Indicates its TR trigger
    EVST_VXTrigger      = 0x2,          // Indicates its VxTrigger
    EVST_ActionTrigger  = 0x3,          // Indicates its Action Bus trigger
    EVST_UserTrigger    = 0x4           // Indicates its User Defined TriggerRef
};

const int EVST_INVALID_TRIG_BOARD = -1;
const int EVST_MAX_PERIODS = 64;
const int EVST_TRIG_ADDR_INVALID = -1;

//==============================================================================================
//==============================================================================================
//==============================================================================================
#if !defined (TPA)

#include <dev/VirtArray.h>
#include <EV_BitFieldArray.hxx>

class ev_TriggerReferenceSet : public BaseSharedObject {
public:
    ev_TriggerReferenceSet ();
    ~ev_TriggerReferenceSet ();
    ev_TriggerReferenceSet (const ev_TriggerReferenceSet &other);		// Copy constructor

    bool SetTriggerReference (int trigger_id);			// Returns false, if trigger_id was already set
    bool HasTriggerReference (int trigger_id) const;		// Returns true, if trigger_id is already set
    bool HasActionTriggerReference () const;			// Returns true, if any of Action TriggerRefIds is set (1..8)
    bool HasUserTriggerReference () const;			// Returns true, if User defined TriggerRefIds is set (> GlobalTriggerRefStartValue)

    int GetTriggerReferenceIds (int max_entries, VIntArray &trig_ids, unsigned int start_trig_id = 0) const;
    unsigned32 NumReferenceBitsSet (unsigned int start_trig_id = 0) const;
    
    void SetDirtyFlag (bool flag);		// Note : Not used at present

    ev_TriggerReferenceSet &operator = (const ev_TriggerReferenceSet &other);		// Assignment operator
    ev_TriggerReferenceSet operator & (const ev_TriggerReferenceSet &other) const;	// AND
    ev_TriggerReferenceSet &operator &= (const ev_TriggerReferenceSet &other);		// AND EQUAL
    ev_TriggerReferenceSet operator | (const ev_TriggerReferenceSet &other) const;	// OR
    ev_TriggerReferenceSet &operator |= (const ev_TriggerReferenceSet &other);		// OR EQUAL

    bool operator == (const ev_TriggerReferenceSet &other) const;	// COMPARE EQUAL
    bool operator != (const ev_TriggerReferenceSet &other) const;	// COMPARE NOT EQUAL
    bool operator < (const ev_TriggerReferenceSet &other) const;	// SUBSET PROPER: this SUBSET OF other
    bool operator <= (const ev_TriggerReferenceSet &other) const;	// SUBSET IMPROPER: this SUBSET OF other
    bool operator > (const ev_TriggerReferenceSet &other) const;	// SUPERSET PROPER: other SUBSET OF this
    bool operator >= (const ev_TriggerReferenceSet &other) const;	// SUPERSET IMPROPER: other SUBSET OF this

    void GetVector(std::vector<int>& vec) const;// Get trigger refs as an int vector

    void DebugDump (FILE *fout = stderr, int indent = 0) const;

private:
    EV_BitFieldArray ReferenceSet;
    unsigned32 ReferenceCount;
    bool DirtyFlag;				// Note : Not used at present
};

#endif  // !if !defined (TPA)
//==============================================================================================
//==============================================================================================
//==============================================================================================
class ev_TrigAddrCacheObj {

public:
    ev_TrigAddrCacheObj ();
    ~ev_TrigAddrCacheObj ();

private:
    int32 Pid;
    int32 Offset; 
    int32 Channel;
};


//==============================================================================================

#if defined (PHASE_TPA)
#include <dev/VirtArray.h>
#endif

#include <MSTriggers.hxx>	/* Needed for enum EVM_TRIGGER_LINE */

class ev_SegmentTrigObj  {

public:
    ev_SegmentTrigObj ();
    ev_SegmentTrigObj (int vsegment_id);
    ~ev_SegmentTrigObj ();
    ev_SegmentTrigObj (const ev_SegmentTrigObj &other);

    ev_SegmentTrigObj & operator = (const ev_SegmentTrigObj &other);
        
    void                AddSegmentTriggerBrds (const ev_SegmentConfig &config);
    int32               GetVirtualSegmentID () const;
    void                SetTrigChan (evST_trigger_t trig_type, int32 trig_resource);
    int32               GetTrigChan (evST_trigger_t trig_type) const; 
    void                Zap ();
    void                DebugDump (FILE *fout = stderr, unsigned int indent = 0) const;

    // Class methods (static)
    static evST_trigger_t      ConvertUserTrigToNonUserTrig (evST_trigger_t user_trig);
    static evST_trigger_type_t ConvertTrigToTrigType (evST_trigger_t trig, int32 trig_resource);
    static const char *        GetTriggerName (evST_trigger_t trig_type);
    static const char *        GetTriggerTypeName (evST_trigger_type_t trigger_type);
private:
    // Class members (static)
    static int32               CacheTriggerBrds[EVST_MAX_TRIGGER];
    static evST_trigger_type_t CacheTriggerBrdsType[EVST_MAX_TRIGGER];
    static ev_TrigAddrCacheObj TrigAddrCache[EVST_MAX_TRIGGER];
#if defined (PHASE_TPA)
    static VInt2dArray         PeriodPerTimesetCache;           // indexed as [virtual_id][timeset]. Contains floating point (tr_float_t) value of period for the given timeset.
#endif

    // Object members
    int32               VSegmentId;
    int32               TriggerBrds[EVST_MAX_TRIGGER];          // board channel number used for that trigger
    evST_trigger_type_t TriggerBrdsType[EVST_MAX_TRIGGER];      // trigger type

    // Private method
    int32               SelectUnusedBrd (int *cards, int num_cards, int priority); 
};

inline int32 ev_SegmentTrigObj::GetVirtualSegmentID () const { return VSegmentId; }

/* ***************************************************************************** */

#endif
