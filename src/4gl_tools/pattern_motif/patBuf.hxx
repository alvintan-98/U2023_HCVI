///////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1998 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#pragma once

//
// Out-of-workspace storage for pattern data (see patBuf.cxx for descriptions
// of functions and data presented here)

#include <limits.h>

/** @enum PatDataField, Pattern Data Fields enumeration */
enum PatDataField
  {
    PDFV_INDEX,          ///< 0 Index data field
    PDFV_LABEL,          ///< 1 Label data field
    PDFV_HEADER,         ///< 2 ascii representation of signal header id number
    PDFV_WFREF,          ///< 3 WFRef data field
    PDFV_MICRO,          ///< 4 Microinstructions data field
    PDFV_DSP,            ///< 5 DSPRef data field
    PDFV_SYNC,           ///< 6 SyncRef data field
    PDFV_COMMENT,        ///< 7 Vector Comment data field
    PDFV_COMMENT_BEFORE, ///< 8 comment before vector data field
    PDFV_COMMENT_AFTER,  ///< 9 comment after vector data field
    PDFV_VECTOR,         ///< 10 Vector Data field
    PDFV_ALL_FIELDS,     ///< 11 All data fields
    PDFV_NO_FIELD        ///< 12 no data field
};

/** @def N_PAT_PD_FIELDS, Number of Pattern Data Fields */
const int N_PAT_PD_FIELDS = 11;

/** @def VECTOR_SEP_CHAR, Vector separator character */
const int VECTOR_SEP_CHAR = '\1';

/** @def FIELD_SEP_CHAR, Field separator character  */
const int FIELD_SEP_CHAR = '\2';

/** @def MAX_SCAN_PINS The maximum number of serial scan chains which
    can be specified in parallel.  If you think you need to bump this higher
    than 100, imagine a top header 100 lines high, and realize that you've
    got more work ahead of you than just changing this number. */
const int MAX_SCAN_PINS = 512;

// so we know which way to access the buffer
/** This file contains code for out-of-workspace storage for pattern data
 which is in the process of being edited.  The PatternBuffer object is a
 container for pattern-structured data which can be stored and retrieved
 via routines similar to those for fetching and storing patterns in the
 workspace. */
class PatternBuffer
{
  int m_vector_loc;     ///< compile mode specific location of the vector field
  int m_num_fields;     ///< number of fields based upon compile mode

  int m_length;         /**< Length of the text in the buffer (the length
			       of the buffer itself must be calculated:
			       gapEnd - gapStart + length) */
  char *m_buf;          ///< Allocated memory where the data is stored
  int m_nVectors;       ///< Number of vectors held by in the buffer
  int m_gapStart;       ///< Points to the first character of the gap
  int m_gapEnd;         ///< Points to the first char after the gap
  int m_lastVectorAccess; ///< Cached reference to last vector accessed
  int m_lastCharOffset;   /**< Cached offset of last vector accessed (so
			      sequential and nearby-neighbor accesses can
			      happen quickly, without re-counting vectors */
  int m_lastScanVectorParsed; ///< "vector" for which serial scan parse data is being cached.
  int m_cachedScanParseResults[MAX_SCAN_PINS]; ///< Cached results from parsing serial scan data
  int m_cachedScanNSignals;  ///< serial scan data
  signed int m_virtualVectors; ///< for a tilv layer, how many vectors does the patternlv have
  int m_preferred_gap_size;  ///< replaces define for PREFERRED_GAP_SIZE, some instances can be much smaller

  char *getCharRange(int start, int end) const; ///< Return a copy of the text in range
  inline char getCharacter(int pos) const; ///< Return the character at buffer position
  void replaceChars(int start, int end, const char *text,
	    int nVectorsInserted = -1, int nVectorsDeleted = -1); ///< delete then insert chars in range
  int vectorToCharOffset(int vector) const; ///< vector index to a character location in the buffer
  int fieldToCharOffset(int vector, int field) const; ///< character offset of a the beginning of a field.
  void insertChars(int pos, const char *text, int nVectors = -1); ///< Internal character-based text insertion
  void deleteChars(int start, int end, int nVectors = -1); ///< Internal character-based text deletion.
  void moveGap(int pos); ///< Shuffle around the contents of the buffer so that the gap starts at pos
  void reallocateBuf(int newGapStart, int newGapLen); ///< reallocate the storage, regap
  int countForwardNVectors(int startPos, int nVectors) const; ///< Find first char of vector from startPos
  int countBackwardNVectors(int startPos, int nVectors) const; ///< Find pos of first character of the prev vector
  int countForwardNFields(int startPos, int nFields) const; ///< Find first char of next field
  int countVectorsBetween(int startPos, int endPos) const; ///< Count the number of vector separators
  void updateCachedRef(int pos, int nInsertedChars, int nDeletedChars,
		       int nInsertedVecs, int nDeletedVecs); ///< Update cached vector reference pointer for changes in buffer contents

public:

  PatternBuffer( int requestedSize=0, int requestedgap=0 ); ///< if requestedgap == 0, it defaults to original gap size
  ~PatternBuffer();

  void setVirtualVectors( signed int );  // VG for virtual ti/lv pattern layer
  signed int getVirtualVectors() const;

  int GetPreferredGapSize () const { return m_preferred_gap_size; } // dynamic gap

  void Erase(); ///< zap pattern buffer and reallocate the buffer to its minimum size
  int NVectors() const {return m_nVectors;}  ///< returns the number of vectors

  int GetNumFields() const { return m_num_fields; } ///< returns the number of data fields

  char *GetField(int vector, int field) const; ///< Get the contents of a field within a vector
  int GetHeaderID(int vector) const; ///< Fetch the contents of the header field as an integer
  char *GetFieldRange(int vector, int field, int fromPos, int toPos) const; ///< Get chars between fromPos,toPos offsets from field
  char *GetVectors(int fromVec, int toVec) const; ///< Get ascii of vectors between fromVec and toVec
  char *GetAll() const; ///< Get ascii for the entire contents of the buffer
  void InsertVectors(int atVector, const char *vectorData, int nVectorsInData); ///< insert ascii vectors
  void ReplaceVectors(int fromVec, int toVec, const char *vectorData, ///<replace ascii vectors
		      int nVectorsInData = -1);
  void ReplaceInField(int vector, int field, int fromPos,
		      int toPos, const char *text); ///< Replace characters within a vector and field
  int NLinesInField(int vector, int field) const; ///< Count the number of newlines in a field.
  int NCharsInField(int vector, int field) const; ///< Count the number of characters in a field.
  int FieldIsEmpty(int vector, int field) const; ///< Fast method for checking whether a field contains any text
  int VectorIsEmpty(int vector) const; ///< Test for empty vector (all fields empty except header).
  int GetNumLabels(int vector) const; // Count the number of labels on a vector
  void ParseScanData(int vector, int *nSignals, int *chainLengths) const; ///< Parse scan vector and return the number and lengths of each scan chain

  virtual int GetWftField() const; ///< returns wft ref field enum
  virtual int GetVectorField() const; ///< returns vector field enum
  virtual int GetHeaderField() const; ///< returns header field enum
  virtual int GetMicroField() const; ///< returns microinstruction field enum
  virtual int GetLabelField() const; ///< returns label field enum
  virtual int GetEventField() const; ///< returns sync ref field enum
  virtual int GetAllField() const; ///< returns all fields enum
  virtual int GetNoField() const; ///< returns no fields enum
  virtual int GetDSPField()const; ///< returns dsp ref field enum
  virtual int GetCommentBeforeField() const; ///< returns comments before field enum
  virtual int GetCommentAfterField() const; ///< returns comments after field enum
  virtual int GetCommentField() const; ///< returns vector comment field enum

  void DebugDump ( int level = 0 );  // dump state of object, level 0 = summary, higher numbers show more details
  void DebugDumpVectors ( int arg1 = 0, int arg2 = 0,int arg3 = 0 );  // dump state of vectors
};

const int END_RANGE = INT_MAX;  ///< End of range value

/** rangeStart, range start struct */
struct rangeStart
{
  int vec;       ///< vector number
  int sourceVec; ///< source vector number
};


/** The RangeMap object maintains a mapping of vector data, such
    that storage may be split between :
    - the workspace, storing un-modified pattern-data
    - the pattern buffer, storing modified pattern data

    Internal access functions for source vector in a range start,
    which codes both vector index AND source type (the
    modified-data buffer vs the workspace).

    int isModRange(rangeStart *range) { return range->sourceVec < 0; }
    int isEndRange(rangeStart *range) { return range->sourceVec == END_RANGE; }
    int sourceVecOf(rangeStart *range) {
       return range->sourceVec >= 0 ? range->sourceVec : - range->sourceVec - 1;
    }
    void setSourceVec(rangeStart *range, int vector, int sourceIsModBuf){
       range->sourceVec = sourceIsModBuf ? -1 - vector : vector;
    }
*/

class RangeMap ///< Maps vector ranges to character ranges in a patternBuffer or the workspace.
{
  int m_nRanges;            ///< number of ranges
  rangeStart *m_ranges;     ///< array of ranges
  int m_nWkspVecs;          ///< number of workspace vectors (typically from pattern object)

  /** Add an entry to the range map (if necessary), such that splitVector
      is in a separate range entry from the vector before it. */
  void splitRange(int splitVector); ///< add range map entry to split from previous vector

  /** Coalesce contiguous ranges to simplify the range map where possible */
  void coalesceRanges(); ///< compress to simplify the range map where possible

  /** locate the range containing "vector" in the range map and return the range map index */
  int findRangeContainingVector(int vector) const; ///< locate vector and return range map index

  /** locate the range containing "vector" in the range map and return the range map index or -1 */
  int queryRangeContainingVector(int vector) const; ///< locate vector and return range map index or -1

public:

  RangeMap(); ///< RangeMap constructor
  ~RangeMap(); ///< RangeMap destructor

  /** TranslateVector() uses the range map to translate a vector to its source
      in either the unmodified pattern in the workspace or to a vector in the
      modified-data buffer.  Returns the source index of the range plus the
      vector's offset into the range */
  int TranslateVector(int vector, ///< requested vector number
		      int *fromModifiedBuf) const; ///< range map to wkspc or modbuf

  int QueryVector(int vector, ///< requested vector number
		      int *fromModifiedBuf) const; ///< range map to wkspc or modbuf

  /** TranslateRange() translates a range of vectors into component ranges
      of contiguous references to ranges of original workspace vectors or
      the modified data buffer.  On the first call, index should be passed
      as -1. On each call, TranslateRange will return information on the
      next contigouus range beyond sourceStart, until all vectors up to
      toVector have been translated. At this point, TranslateRange will
      return False  */
  int TranslateRange(int fromVector,
		     int toVector,
		     int *index,
		     int *sourceStart,
		     int *sourceEnd,
		     int *fromModBuf) const; ///< range map to wkspc or modbuf

  /** VectorToModifiedBufIndex() returns the index into the modified-data
      buffer for a vector, regardless of whether it actually resides in the
      modified buffer. Meaning, If the vector is not in the modified buffer,
      where would it go if it was put there now.*/
  int VectorToModifiedBufIndex(int vector) const; ///< return index in modbuf for vector

  /** ModifiedBufIndexToVector() returns the vector which to which a
      particular vector in the modified buffer is mapped. */
  int ModifiedBufIndexToVector(int modVector) const; ///< return vector num for modbuf index

  /** WkspIndexToVector() Return the vector to which a workspace vector
      index is mapped. If the vector has been deleted or replaced by a
      modified buffer entry, return -1 */
  int WkspIndexToVector(int wkspVector) const; ///< return vector num for wkspc vector index

  /** ReplaceVectors() Marks affected vectors as belonging to the modified
      buffer and renumber subsequent references.
      Make vector boundaries in range map line up with deleted vectors
      so ranges containing the deleted vectors can simply be removed from
      the map (it's really hairy to try to figure out the changes without
      first splitting it up this way, and not worth the time savings, since
      this is only called on full vector replacement)  */
  void ReplaceVectors(int vector,
		      int vecsInserted,
		      int vecsDeleted,
		      int modVector,
		      int nModVecsDeleted); ///< Mark affected vectors in modbuf, and renumber others

  /** MapWkspVectors() Throw out existing range map and re-map all
      vectors to the workspace (from zero to nVectors) */
  void MapWkspVectors(int nVectors); ///< zap range map and remap all vectors to wkspc

  /** IsModified() Return True if range map implies any changes to
      the workspace  (Unchanged means mapped directly with no modifications
      or deletions, or an empty map).*/
  int IsModified() const; ///< Return True if range map implies any changes to the workspace

  /** NAvailableWkspVectors() Returns the number of unmapped workspace vectors
      which follow "vector" in the map (and are therefore available for
      writing over when writing back modified vectors to the workspace). Note
      that the parameter "vector" is not a workspace vector. */
  int NAvailableWkspVectors(int vector) const; ///< return the number of unmapped workspace vectors

  /** NVectors() returns the number of vectors represented by the range map */
  int NVectors() const; ///< number of vectors represented by the range map

  void Print ( const char *title ) const;


  /** find an empty range of vectors,
      returns the values for the starting and ending vector (srt,stp) for the 1st
      (there may be more) range of 1 or more empty vectors. Can be used in a loop
      until to identify ranges, or can be used to walk down the ranges.
      returns true if there is an empty range, false if there isnt.
  **/
  bool FindEmptyRange ( int start, int stop, int *srt, int *stp );


  void DebugDump ( int level = 0 );  // dump state of object, level 0 = summary, higher numbers show more details

};

int CountVectorsInString(const char *string); ///< utility to count vectors in a string
// int IsVectorText(char *text, int *nVectorsInText=NULL);
