#ifndef PATTERN_LABELS_HXX
#define PATTERN_LABELS_HXX
    
//      
// Copyright: (C) Trillium a division of LTX 1991.
//                All rights reserved
//      
// Filename:  PatternLabels.hxx
// Purpose:
//    This module supports the expression processor and its ability to work with
//    pattern labels. Various mathematical operations are supported withing
//    pattern label expressions. They are:
//        1. Label + Scalar
//           This represents an offset from a known label. The Scalar is the
//           count (perhaps addr offset?) from the identified label. The result
//           type is Label.
//        2. Label - Scalar
//           This is equivalent to Label + (- Scalar), see above
//        3. Label - Label
//           Taking the difference between two labels yields the count between
//           the two (vector number difference ?). The result is of type scalar.
//

enum EVL_PatLabelUsage	// This is here to support the EFM option, and is not
			// used in most cases. The idea is that with the EFM
			// option, a given vector can actually have more than
			// one vector. In such a case, if the vector is being
			// used as a start label, then the first sub-vector of
			// it is used, and if the vector is being used as a stop
			// label, the last sub-vector is used.
{
    EVL_UseAsStart,
    EVL_UseAsStop,
    EVL_NumUsageModes	// Used only to size arrays, and not as anything
			// meaningful
};


enum EVL_PatternLabelStatus
			// Various bits of information about what a given
			// pattern label object represents.
{
    EVL_Invalid		    = 0x0,
    EVL_FirstInPattern	    = 0x1,
			// first label in parent pattern
    EVL_LastInPattern	    = 0x2,
			// last label in parent pattern
    EVL_CyclesValid	    = 0x4,
    EVL_IsDPMLabel	    = 0x8,
    EVL_IsCPMLabel	    = 0x10,
    EVL_StartAddrChange     = 0x20,
    EVL_EndAddrChange       = 0x40,
    EVL_GlobalLabel         = 0x80,
    
    EVL_DataPatternTypeBits = (EVL_IsDPMLabel |
			       EVL_IsCPMLabel),
    EVL_PatternBits	    = (EVL_DataPatternTypeBits |
			       EVL_LastInPattern |
			       EVL_FirstInPattern)
};


#if !defined (STAND_ALONE)

#define PAT_LABEL_COMPATIBILITY

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif


#include <PrimitiveArrays.hxx>

#ifndef EV_ATTR_HXX
#include <EV_Attr.hxx>
#endif
#include <array_typedefs.hxx>

class PatternLV;	// Forward reference
class EVO_TIPattern;	// Forward reference
class EV_PatternLabelData;
			// Forward reference



//==========================================================================
// EV_Plid()
//
// This class identifies a particular Pattern Label (EV_PatternLabelData). The
// actual data is accessed via the PatternLabelList member in EV_TestProg. This
// is to support PatternLabel Expressions. 
//==========================================================================

class EV_Plid
{
public:
  //-------------------------------------------------------------------
  // Default constructor, sets this plid equal to the
  // NULL_PLID, i.e. each field (even though there only is
  // one) should be copied from the NULL_PLID
  //-------------------------------------------------------------------
  EV_Plid ();		

  
  //-------------------------------------------------------------------
  // Conversion constructor, lets integers be converted to plids
  //-------------------------------------------------------------------
  EV_Plid (int id);	

  //-------------------------------------------------------------------
  // Copy constructor
  //-------------------------------------------------------------------
  EV_Plid (const EV_Plid  &p_id);


  //-------------------------------------------------------------------
  // Destructor,  Null out the current object, i.e. make it invalid
  //-------------------------------------------------------------------
  ~EV_Plid ();

  static EV_Plid Alloc();

  //-------------------------------------------------------------------
  // Allocates a new PatternLabelData object, and sets up
  // a plid that indexes to it, returning the plid.
  //-------------------------------------------------------------------
  static EV_Plid Alloc(BaseSymbol* pattern, int label_index);

  //-------------------------------------------------------------------
  // Frees up the PatternLabelData referenced by this plid
  // (if it is a valid plid), and then 'Zaps' this plid
  // (see below). This operation is safe on invalid plids.
  //-------------------------------------------------------------------
  static void Dealloc(EV_Plid&);

  //-------------------------------------------------------------------
  // NULL out this plid making it an illegal value. Note
  // that this does *not* free up the PatternLabelData
  // associated with this plid (perhaps the
  // PatternLabelData is shared, and we don't want to
  // delete it). Just make sure this is what you want, and
  // not EV_Plid::Dealloc(plid);
  //-------------------------------------------------------------------
  void Zap()  { *this = NULL_PLID; }
    
  //-------------------------------------------------------------------
  // Returns TRUE if this plid contains valid label data.
  //-------------------------------------------------------------------
  boolean Valid() const
  {
    return boolean((pat_index >= 0) &&
		   (pat_index < TR_NO_INT) &&
		   (pat_index != NULL_PLID.pat_index));
  }
  
  //-------------------------------------------------------------------
  // Casting operations supporting the expression
  // processor.
  //-------------------------------------------------------------------
  operator double() const { return double(pat_index); }
  
  //-------------------------------------------------------------------
  // Casting operations supporting the expression
  // processor.
  //-------------------------------------------------------------------
  operator float() const { return float(pat_index); }

  //-------------------------------------------------------------------
  // Casting operations supporting the expression
  // processor.
  //-------------------------------------------------------------------
  operator int() const { return pat_index; }

  
  //-------------------------------------------------------------------
  // Returns the pointer to the actual data that this plid
  // represents. 
  //-------------------------------------------------------------------
  EV_PatternLabelData *GetPLData() const;

  //-------------------------------------------------------------------
  // Shallow copy (i.e. copies only the pat_index, not the
  // data it references).
  //-------------------------------------------------------------------
  EV_Plid &operator = (const EV_Plid &id);
    
  //-------------------------------------------------------------------
  // Returns TRUE is the specified label is the same as this label (the 
  // labels are in the same pattern at the same location and domain).
  //-------------------------------------------------------------------
  boolean operator == (const EV_Plid &id) const;


  //-------------------------------------------------------------------
  // Returns TRUE if the labels are not the same (pattern is different,
  // or location is differnt, or domain is differnt).
  //-------------------------------------------------------------------
  boolean operator != (const EV_Plid &id) const;

  //-------------------------------------------------------------------
  // Returns TRUE is the location of specified label is the same or 
  // greater than the location of this label (must be in the same
  // pattern, and domain).
  //-------------------------------------------------------------------
  boolean operator >= (const EV_Plid &id) const;

  //-------------------------------------------------------------------
  // Returns TRUE is the location of specified label greater than the 
  // location of this label (must be in the same pattern, and domain).
  //-------------------------------------------------------------------
  boolean operator >  (const EV_Plid &id) const;

  //-------------------------------------------------------------------
  // Returns TRUE is the location of specified label is the same or 
  // less than the location of this label (must be in the same
  // pattern, and domain).
  //-------------------------------------------------------------------
  boolean operator <= (const EV_Plid &id) const;

  //-------------------------------------------------------------------
  // Returns TRUE is the location of specified label less than the 
  // location of this label (must be in the same pattern, and domain).
  //-------------------------------------------------------------------
  boolean operator <  (const EV_Plid &id) const;

  //-------------------------------------------------------------------
  // Returns the LabelName for this plid object
  //-------------------------------------------------------------------
  const char* LabelName () const;
  
  //-------------------------------------------------------------------
  // Returns the Name of the  TIPattern object which contains the label data
  //-------------------------------------------------------------------
  const char* PatObjName () const;
  
  //-------------------------------------------------------------------
  // Returns the Number of cycles between start of the pattern this
  // label is in, and this label.  
  //-------------------------------------------------------------------
  int Cycles (EVL_PatLabelUsage mode = EVL_UseAsStop) const ;

  //-------------------------------------------------------------------
  // Returns the number of vectors between start of the pattern this
  // label is in, and this label. 
  //-------------------------------------------------------------------
  int Vector (EVL_PatLabelUsage mode = EVL_UseAsStart) const;

  //-------------------------------------------------------------------
  // Returns the number of vectors between start of the pattern this
  // label is in, and this label. The number returned is in terms of
  // the source pattern.
  //-------------------------------------------------------------------
  int SrcVector (EVL_PatLabelUsage mode = EVL_UseAsStart) const;

  //-------------------------------------------------------------------
  // Returns the repeat count associated with vector at this labels 
  // location (1 if no RPT).
  //-------------------------------------------------------------------
  int RepCount () const;
  
  //-------------------------------------------------------------------
  // Returns the PatternId for the pattern which contains this label
  //-------------------------------------------------------------------
  int Pid () const;


  //-------------------------------------------------------------------
  // Returns the TIPatternID for the pattern which contains this label
  //-------------------------------------------------------------------
  int TIPid () const;

  //-------------------------------------------------------------------
  // Returns True if the lable is a GlobalLabel in the sepecified
  // DomainGroup
  //-------------------------------------------------------------------
  bool IsGlobalLabel(int domain_group_index);

  //-------------------------------------------------------------------
  // Returns the status flags for this label
  //-------------------------------------------------------------------
  EVL_PatternLabelStatus GetStatus () const;

    
  // This represents an empty plid. Its value has an 
  // illegal pat_index, and should be used to compare
  // against instead of the
  static const EV_Plid NULL_PLID;
    
  //-------------------------------------------------------------------
  // Dumps the contents of the plid object
  //-------------------------------------------------------------------
  void DebugDump(FILE *fout = stderr, int indent = 0) const;

  //-------------------------------------------------------------------
  // Adds the specified offset to the plid that is specified. This call
  // changes the label location of for the specified plid.
  //-------------------------------------------------------------------
  void AddScalar(EV_Plid &l1, int scalar) const;

  //-------------------------------------------------------------------
  // Subtracts the specified offset to the plid that is specified. This call
  // changes the label location of for the specified plid.
  //-------------------------------------------------------------------
  void SubtractScalar(EV_Plid &l1, int scalar) const;
  // Sets this label to be l1 - scalar vectors.

  //-------------------------------------------------------------------
  // subtract label from *this - return number of vectors. Does not
  // modify the contents of this label.
  //-------------------------------------------------------------------
  int SubtractLabel(EV_Plid &label) const;

  //-------------------------------------------------------------------
  //-------------------------------------------------------------------
    static const EV_Plid &NoPlid ();

  //-------------------------------------------------------------------
  // set the DomainId for local labels (do not use, only used by Label 
  // Expr exlookup method);
  //-------------------------------------------------------------------
  void SetDomainId(int domainId);

  private:
    int pat_index;	// Used as an index into an array in the current
			// EV_TestProg object. The elements of the array are
			// EV_PatternLabelData pointers. If pat_index is a valid
			// value, then there must be a valid element in the
			// array for it.

};			// class EV_Plid


#endif // !defined (STAND_ALONE)


#if !defined (STAND_ALONE)

//==========================================================================
// EV_PatternLabelData
//
// Defines information about a particular pattern label. PatternLabel
// expressions yield a index (the Plid) which is an index into
// EV_TestProg::PatternLabelList which is a shmptr to this class. 
//==========================================================================

class EV_PatternLabelData : public BaseSharedObject
{
  public:
  //-------------------------------------------------------------------
  // Constructor, create an empty PatternLabelData object
  //-------------------------------------------------------------------
  EV_PatternLabelData ();
  
  //-------------------------------------------------------------------
  // Constructor, create PatternLabelData object
  //-------------------------------------------------------------------
  EV_PatternLabelData (BaseSymbol* pattern, int labelid);

  //-------------------------------------------------------------------
  // Copy Constructor
  //-------------------------------------------------------------------
  EV_PatternLabelData (const EV_PatternLabelData&);
  
  //-------------------------------------------------------------------
  // Destructor
  //-------------------------------------------------------------------
  ~EV_PatternLabelData ();
  
  //-------------------------------------------------------------------
  // Copy contents of other object into this object.
  //-------------------------------------------------------------------
  EV_PatternLabelData &operator = (const EV_PatternLabelData &);
    
  //-------------------------------------------------------------------
  // Returns TRUE is the specified label is the same as this label (the 
  // labels are in the same pattern at the same location and domain).
  //-------------------------------------------------------------------
  boolean operator == (const EV_PatternLabelData &other) const;
  
  //-------------------------------------------------------------------
  // Returns TRUE if the labels are not the same (pattern is different,
  // or location is differnt, or domain is differnt).
  //-------------------------------------------------------------------
  boolean operator != (const EV_PatternLabelData &other) const;
  
  //-------------------------------------------------------------------
  // Returns TRUE if the labels are not the same (pattern is different,
  // or location is differnt, or domain is differnt).
  //-------------------------------------------------------------------
  boolean operator >= (const EV_PatternLabelData &other) const;
  
  //-------------------------------------------------------------------
  // Returns TRUE is the location of specified label greater than the 
  // location of this label (must be in the same pattern, and domain).
  //-------------------------------------------------------------------
  boolean operator >  (const EV_PatternLabelData &other) const;
  
  //-------------------------------------------------------------------
  // Returns TRUE is the location of specified label is the same or 
  // less than the location of this label (must be in the same
  // pattern, and domain).
  //-------------------------------------------------------------------
  boolean operator <= (const EV_PatternLabelData &other) const;
  
  //-------------------------------------------------------------------
  // Returns TRUE is the location of specified label less than the 
  // location of this label (must be in the same pattern, and domain).
  //-------------------------------------------------------------------
  boolean operator <  (const EV_PatternLabelData &other) const;
  
  //-------------------------------------------------------------------
  // Return the plid object associated with this data object.
  //-------------------------------------------------------------------
  const EV_Plid& PatLabelId () const { return This_Plid; }
  
  //-------------------------------------------------------------------
  // Adds the specified offset to the plid that is specified. This call
  // changes the label location of for the specified plid.
  //-------------------------------------------------------------------
  void AddOffset (int offset) { Offset += offset; }
  
  //-------------------------------------------------------------------
  // subtract label from *this - return number of vectors. Does not
  // modify the contents of this label.
  //-------------------------------------------------------------------
  int SubtractLabel(const EV_PatternLabelData&) const;
  
  //-------------------------------------------------------------------
  // Return the name of the TIPattern object that contains this label
  //-------------------------------------------------------------------
  const char* GetPatternName () const;
  
  //-------------------------------------------------------------------
  // Returns the Name of the Label that this data points to
  //-------------------------------------------------------------------
  const char* GetLabelName () const;

  //-------------------------------------------------------------------
  // Returns the number of vectors between start of the pattern this
  // label is in. The number returned is in terms of the source pattern.
  //-------------------------------------------------------------------
  int GetSrcOffset (EVL_PatLabelUsage mode = EVL_UseAsStart);

  
  //-------------------------------------------------------------------
  // Returns the number of vectors between start of the pattern this
  // label is in, and this label. If use_to_check_label is TRUE
  // the phase of non SVM patterns will be modified to be in terms to 
  // the number of user cycles per tester vector (ie., for an evX6 pattern
  // the phase will be 0..5, and -1).
  //-------------------------------------------------------------------
  int GetOffset (int& phase, EVL_PatLabelUsage mode = EVL_UseAsStart, 
		 int use_to_check_label = FALSE) const;
  
  //-------------------------------------------------------------------
  // Returns the Number of cycles between start of the pattern this
  // label is in, and this label.  
  //-------------------------------------------------------------------
  int GetCycles (EVL_PatLabelUsage mode = EVL_UseAsStop) const;
  
  //-------------------------------------------------------------------
  // Returns the repeat count associated with vector at this labels 
  // location (1 if no RPT).
  //-------------------------------------------------------------------
  int GetRptCount () const;
  
  //-------------------------------------------------------------------
  // Returns the PatternId for the pattern which contains this label
  //-------------------------------------------------------------------
  int GetPid () const;


  //-------------------------------------------------------------------
  // Returns the TIPatternID for the pattern which contains this label
  //-------------------------------------------------------------------
  int GetTIPatternID () const;

  //-------------------------------------------------------------------
  // Returns the status flags for this label
  //-------------------------------------------------------------------
  EVL_PatternLabelStatus GetStatus () const;

  //-------------------------------------------------------------------
  // Returns True if the lable is a GlobalLabel in the sepecified
  // DomainGroup
  //-------------------------------------------------------------------
  bool IsGlobalLabel(int domain_group_index);
  //-------------------------------------------------------------------
  // Dumps the contents of this object.
  //-------------------------------------------------------------------
  void DebugDump (FILE *fout = stderr, int indent = 0) const;
  //-------------------------------------------------------------------
  // Sets the DomainId for this label. This is only used if the label
  // is a local fractional bus label.
  //-------------------------------------------------------------------
  void SetDomainId(int domainId) {DomainId = domainId; }
  
  //-------------------------------------------------------------------
  // Returns a pointer to the TIPattern object that contains this label
  //-------------------------------------------------------------------
  EVO_TIPattern *GetPattern () const { return (EVO_TIPattern*)TIPatternPtr.dref(); }

  private:

  //-------------------------------------------------------------------
  // Returns location of the label plus the speicified offset. This does
  // not changed the contents of the plid. If use_to_check_label is TRUE
  // the phase of non SVM patterns will be modified to be in terms to 
  // the number of user cycles per tester vector (ie., for an evX6 pattern
  // the phase will be 0..5, and -1).
  //-------------------------------------------------------------------
  int AddVectorOffset(int offset, 
		      int& phase, 
		      EVL_PatLabelUsage mode = EVL_UseAsStart,
		      int use_to_check_label = FALSE) const;



  //-------------------------------------------------------------------
  // Returns a pointer to the PatternLV object that contains this label.
  //-------------------------------------------------------------------
  PatternLV* GetParentPatternLV() const;

    EV_Plid This_Plid;	        // Holds the index to this object
    BaseSymbolPtr TIPatternPtr;
    int LabelId;                // this is the id that represents the label name
    int Offset;                 // offset to add to this label when returning VectorNum.
    int DomainId;               // The DomainId will be set to -1 for global labels and
                                // the actual domain id for local labels.
};

//
// ev_PlidArray()
//
class EV_PlidArray
  : public IntArray
{
  public:

    EV_PlidArray(const ev_ShmDebugInfo &debugInfo, int step_size = 1 , int start_size = 0);

    EV_Plid &operator[](int i)
    {
	return *(EV_Plid*)&IntArray::operator[](i);
    }

    const EV_Plid &operator[](int i)const
    {
        return *(EV_Plid*)&IntArray::operator[](i);
    }


    EV_Plid *GetArray() const
    {
	return (EV_Plid*)IntArray::GetArray();
    }
};


#ifdef PAT_LABEL_COMPATIBILITY
//
// For compatibility
//

inline EV_Plid
ev_PL_Allocate()
{
    return EV_Plid::Alloc();
}

inline void
ev_PL_Deallocate(EV_Plid& plid)
{
    EV_Plid::Dealloc(plid);
}

inline const EV_Plid&
EV_Plid::NoPlid()
{
    return EV_Plid::NULL_PLID;
}

#endif

#endif // !defined (STAND_ALONE)

#endif
