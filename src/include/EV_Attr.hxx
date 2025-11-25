#ifndef EV_ATTR_HXX
#define EV_ATTR_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: EV_Attr.hxx

        Created: Scott Slocum - Apr 19, 1993

        Bugs:

        Limitations & Side effects:

        Coding and Maintenance Information:

            05-27-1997 - HFZ - Added "GetPatternTypeName" member function.


 ***************************************************************************/

#if !defined(TPA)
#include <stdio.h>
#include <tr_typedefs.h>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

#define EV_PS_NOTUSED 0
#define EV_MAX_PSINDEX 255
#define EV_ATTR_FULL -1
#define EV_NUM_PSINDEX 3
#define EV_MAX_KAP_WFTREF 1
/*
  Following #defines have been changed to constant variables. They are defined
  in $ms/4gl/class/TIPattern/$TESTER/$TESTER_PatternLV_TS.cxx
*/
extern int const EV_MIN_KAP_VECTORS;
extern int const EV_MAX_KAP_VECTORS;
#define EV_MIN_DPM_VECTORS 16
#define EVA_VALID_MASK   0x0003      /* ---- --VV */
#define EVA_VALID_UNMASK 0xfc        /* VVVV VV-- */
#define EVA_VALID_SHIFT  0x0000
#define EVA_ATTR_GIVER   0x80        /* G--- ---- *, this bit means the EV_ATTR is a lookahead Giver */
#define EVA_ATTR_GIVER_MASK 0x7f     /* mask to set or clear the lookahead giver bit */
#define EVA_ATTR_X2_ODD 0x40        /* -O-- ---- *, this bit specifies the attr is an odd address X2 */
#define EVA_ATTR_X2_ODD_MASK 0xbf   /* V-VV VVVV */
#define EVA_ATTR_EFM_CPM 0x20        /* --C- ---- *, this bit specifies the attr is from an efm cpm pattern  */
#define EVA_ATTR_EFM_CPM_MASK 0xdf   /* VV-V VVVV */


#endif


#ifndef UTL_COMMON_PAT_TYPES_h
#include <dev/UTLCommonPatTypes.h>
#endif


#ifndef EV_MAKE_MASK
#define EV_MAKE_MASK(size) (~((~0U >> size) << size))
#else
#error EV_MAKE_MASK is already defined
#endif

enum EVP_INTERFACE_MODE {
  EVP_NO_INTERFACE_MODE = 0,				// nothing defined
  EVP_INTERNAL_MODE = 1,				// internal or legacy mode only
  EVP_3RD_PARTY_MODE = 2,				// 3rd party interface only
  EVP_ALL_INTERFACE_MODE = (EVP_INTERNAL_MODE | EVP_3RD_PARTY_MODE)
};

// EVP_SourceSelectType use for source source selection.  This is so WFCompiler
// can provide a service to return what the soruce select bits are for a given pin.
enum EVP_SOURCESEL_TYPE 
{
  EVP_SOURCE_SEL_CPM     = 0x01,
  EVP_SOURCE_SEL_DPM     = 0x02,
  EVP_SOURCE_SEL_SERIAL  = 0x04,
  EVP_SOURCE_SEL_APG     = 0x08,
  EVP_SOURCE_SEL_DSPSEND = 0x10
};


// These values are used when parsing/loading PinReferences and SyncRefs
// They were placed here because this is a file that is used by all places
// that need these values
#define EVP_EXTEND_BIT 0x20000000
#define EVP_INIT_BIT   0x40000000
#define EVP_NUM_ELEMENTS_MASK 0x1FFFFFFF


// The maximum number of states allowed in a multistate pattern.
const int EVP_MaxNumStates = 4;


// The EVP_ExecutionMode enum specifies how the pattern object will be executed

enum EVP_ExecutionModes {
    EVP_ExecuteSource = 0,
    EVP_ExecuteNormal = 1,
    EVP_ExecuteDVM  = 2,
    EVP_ExecuteDVM2 = 4,
    EVP_ExecuteDVM3 = 6,
    EVP_ExecuteDVM4  = 8,
    EVP_Execute_evX2 = 2,
    EVP_Execute_evX4 = 4,
    EVP_Execute_evX6 = 6,
    EVP_Execute_evX8 = 8,
    EVP_END_EXECUTE_MODE =9
};


typedef int EVP_ExecutionMode;

// by the pattern sequecne object.

// May17,04 When increasing elements in enum please update corresponding bit-fields as well.

// enum EVP_ExecutionMode - moved to /vobs/objects/include/dev/dev/UTLCommonPatTypes.h

enum EVP_TRIGREF_TYPE 
{
  EVP_TRREF_TYPE_NONE		= 0x00,
  EVP_TRREF_TYPE_TRIGREF	= 0x01,
  EVP_TRREF_TYPE_SYNCREF	= 0x02,
  EVP_TRREF_TYPE_MIX		= 0x03
};

enum EV_THREAD_TYPE 
{
  EV_THREAD_TYPE_UNKNOWN,
  EV_THREAD_TYPE_DMSD,
  EV_THREAD_TYPE_VLSI
};
//<<

// worst case number of compile time translations, mux, mux dvm, mux dvm2..mux dvm4
const int EVP_MaxCompileTranslation = EVP_ExecuteDVM4 - EVP_ExecuteDVM +1;

// --------------------------------------------------------------------------
// EVP_ExecModeIterator - iterate through the valid exec modes based on the
// tester type. (VX4 has 14 exec_modes, DNT, VX500 have 2 exec modes). This
// class also contains some static methods for processing using MutliState
// ExecModes
// --------------------------------------------------------------------------
class EVP_ExecModeIterator {
public:
  // --------------------------------------------------------------------------
  // Constructor (intialize the iterator)
  // --------------------------------------------------------------------------
  EVP_ExecModeIterator (EVP_ExecutionMode InitMode = EVP_END_EXECUTE_MODE);

  // --------------------------------------------------------------------------
  // Destructor
  // --------------------------------------------------------------------------
  ~EVP_ExecModeIterator();
  // --------------------------------------------------------------------------
  // Move the iterator to the next ExecMode; Returns FALSE if there are no
  // more values in the ExecMode. Returns TRUE if this value is valid.
  // --------------------------------------------------------------------------
  int Next();
  // --------------------------------------------------------------------------
  // Get The ExecutionMode for the current location in the iterator.
  // --------------------------------------------------------------------------
  EVP_ExecutionMode GetExecMode() const ;

  // --------------------------------------------------------------------------
  // Returns the number of exec modes based on the tester type.
  // --------------------------------------------------------------------------
  static int GetNumExecModes() { return NumExecModes; }

private:
  int mode;			// mode value of current iteration
  int init_mode;		// Stores the mode value when iterator was created
  static int NumExecModes;
};

enum EVP_HFMSupport {
    EVP_Norm            = 0x0,                        /* normal waveforms (SVM, DVM) */
    EVP_SingleEvent     = 0x1,                        /* TMM and QMM (or DMM) waveforms using single events*/
    EVP_DualEvent       = 0x2                         /* DMM waveforms using dual events */
};

#include <EVP_DigitalId.hxx>
#include <EVP_TesterType.hxx>

// enum UTLPatternContent - moved to /vobs/objects/include/dev/dev/UTLCommonPatTypes.h

extern const char *EVP_ExecutionModeName (EVP_ExecutionMode);

// --------------------------------------------------------------------------
// Returns the number of Valid ExecModes based on the tester type of the build
// --------------------------------------------------------------------------
extern int GetNumExecModes();

// --------------------------------------------------------------------------
// Returns TRUE, for any High Frequency Mode (they are all DVM) and for
// EVP_ExecuteDVM.
// --------------------------------------------------------------------------
extern boolean IsDVMExecMode (int data_ratio);

// --------------------------------------------------------------------------
// Returns the number of user cycles executed for the specified mode.
// --------------------------------------------------------------------------
extern int GetNumUserCycles (int data_ratio);

//*******************************************************************************
// EV_PatternType - This object contains information about the pattern object.
//                  The information includes the Pattern Content (cpm, dpm, apg
//                  base, kap), the tester type the pattern is used for, and the
//                  execution mode for this pattern (normal, x2 or full mux).
// *******************************************************************************/

class EV_PatternType 
{
  public:
    EV_PatternType();
    EV_PatternType(int type);
    EV_PatternType (const EV_PatternType& ptype);
    
    EV_PatternType(UTLPatternContent content, EVP_DigitalId  digital_type, int data_ratio);

    operator int () const;
    EV_PatternType& operator = (const EV_PatternType& other);
    bool operator == (const EV_PatternType& other) const;
    bool operator == (int other) const;

    void Initialize (UTLPatternContent content, EVP_DigitalId  digital_type, int data_ratio);


    UTLPatternContent GetPatternContent() const;
    EVP_DigitalId      GetDigitalType() const;
    int                GetDataRatio() const;
    const char*        GetDigitalTypeName() const;
    const char*        GetName() const;
    const char*        GetPatternTypeName() const;

    void SetPatternContent (UTLPatternContent content);
    void SetDigitalType    (EVP_DigitalId digital_type);
    void SetDataRatio      (int data_ratio);

    struct _bitfields_{
      UTLPatternContent content: 8;
      unsigned int       digital_type: 12;
      unsigned int       data_ratio: 12;  
    };
    
  private:


    union {
        int pat_type;

        // The Sun C++ compiler allocates bit fields from the
	// highest bits first.        
	_bitfields_ fields;
    };
    
};


inline EV_PatternType::EV_PatternType(int type)
{ pat_type = type;}
inline EV_PatternType::EV_PatternType(const EV_PatternType& ptype)
{ pat_type = ptype.pat_type;}
inline EV_PatternType::operator int() const                                      { return pat_type; }
inline EV_PatternType& EV_PatternType::operator = (const EV_PatternType& other)
{ pat_type = other.pat_type; return *this; }
inline bool EV_PatternType::operator == (const EV_PatternType& other) const { return pat_type == other.pat_type; }
inline bool EV_PatternType::operator == (int other) const                   { return pat_type == other; }
inline UTLPatternContent EV_PatternType::GetPatternContent() const        { return (UTLPatternContent)fields.content; }
inline EVP_DigitalId EV_PatternType::GetDigitalType() const              { return EVP_DigitalId(fields.digital_type); }
inline int  EV_PatternType::GetDataRatio() const          { return (EVP_ExecutionMode)fields.data_ratio; }
inline void EV_PatternType::SetPatternContent (UTLPatternContent content) { fields.content = static_cast<UTLPatternContent>(content & EV_MAKE_MASK(8)); }
inline void EV_PatternType::SetDigitalType (EVP_DigitalId dig_type)        { fields.digital_type = dig_type & EV_MAKE_MASK(12); }
inline void EV_PatternType::SetDataRatio (int dataRatio)      { fields.data_ratio = dataRatio & EV_MAKE_MASK(12); }

inline void EV_PatternType::Initialize(UTLPatternContent content, EVP_DigitalId dig_type, int dataRatio)
{
    fields.content = content;
    fields.digital_type = dig_type & EV_MAKE_MASK(12);
    fields.data_ratio = dataRatio & EV_MAKE_MASK(12);
}


// enum EVP_PatternCompileMode - moved to /vobs/objects/include/dev/dev/UTLCommonPatTypes.h



#endif

