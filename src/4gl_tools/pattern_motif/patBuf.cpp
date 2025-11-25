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
//
// Written by Mark Edel
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).  Please see
//    main.c for the details.  -- Mark
//
// This file contains code for out-of-workspace storage for pattern data
// which is in the process of being edited.  The PatternBuffer object is a
// container for pattern-structured data which can be stored and retrieved
// via routines similar to those for fetching and storing patterns in the
// workspace.  The RangeMap object maintains a mapping of vector data, such
// that storage may be split between the workspace, storing un-modified
// pattern-data, and the pattern buffer, storing modified pattern data.
//
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include "pt.hxx"
#include "util.hxx"
#include "patBuf.hxx"

void UpdateStatus (const char* string ); //86643 5/12/2004 VG
void AlertStatus (const char* string ); //86643 5/12/2004 VG

/** Initial size for the buffer gap (empty space in the buffer where
 text might be inserted if the user is typing sequential chars)
 Note that this is set rather large compared with gapped buffers in
 NEdit.  Here, the gap size should probably be adjustable per-buffer,
 because, but so far pattern buffers are used in only two places, and
 both do better with lots of headroom.  The most demanding caller is
 PatternData::GetVectorRange, which needs to accumulate possibly very
 large quantities of data in small incremental chunks, without knowing
 the final size. */
const int PREFERRED_GAP_SIZE = 1000000;

static inline int isModRange(rangeStart *range);
static inline int isEndRange(rangeStart *range);
static inline int sourceVecOf(rangeStart *range);
static inline void setSourceVec(rangeStart *range, int vector, int sourceIsModBuf);

/** Create an empty pattern buffer.  The optional requestedSize parameter can
 be used to pre-allocate the buffer to a pre-determined size (use this to
 avoid unnecessary re-allocation if you know exactly how many characters
 the buffer will need to hold.
*/

//#define DEBUG_PATBUF 1

/// PatternBuffer constructor
PatternBuffer::PatternBuffer( int requestedSize, int requestedgap )
  :
  m_vector_loc( GetVectorField()),    ///< compile mode specific location of the vector field
  m_num_fields((int)N_PAT_PD_FIELDS), ///< number of fields based upon compile mode
  m_length(0),         ///< Length of the text in the buffer
  m_buf(NULL),         ///< Allocated memory where the data is stored
  m_nVectors(0),       ///< Number of vectors held by in the buffer
  m_gapStart(0),       ///< Points to the first character of the gap
  m_gapEnd(0),         ///< Points to the first char after the gap
  m_lastVectorAccess(-1), ///< Cached reference to last vector accessed
  m_lastCharOffset(-1), ///< Cached offset of last vector accessed
  m_lastScanVectorParsed(-1), ///< "vector" for which serial scan parse data is being cached.
  // int m_cachedScanParseResults[MAX_SCAN_PINS]; ///< Cached results from parsing serial scan data
  m_cachedScanNSignals(0), ///< serial scan data
  m_virtualVectors(0L),    ///< for a tilv layer, how many vectors does the patternlv have
  m_preferred_gap_size(1)  ///< replaces define for PREFERRED_GAP_SIZE, some instances can be much smaller
{
    if (requestedgap <= 0 )
      m_preferred_gap_size = PREFERRED_GAP_SIZE; // original gap 1M
    else m_preferred_gap_size = requestedgap;

    m_gapEnd = requestedSize + m_preferred_gap_size; //calc new buf size
    m_buf = new char[ m_gapEnd ];

    TR_DEBUG3(PATTERN_TOOL, BIT_23, 0,
	      "PatternBuffer::PatternBuffer(%d,%d) gap=%d ",
	      requestedSize, requestedgap, m_preferred_gap_size );
}

/// PatternBuffer destructor
PatternBuffer::~PatternBuffer()
{
  TR_DEBUG0(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::~PatternBuffer()" );
  delete [] m_buf;
  m_buf = NULL;
}

void PatternBuffer::DebugDump ( int level )  // dump state of object, level 0 = summary, higher numbers show more details
{
  printf ( "PatternBuffer %tX, nvectors[%d], virtual[%d] gap[%d,%d] len[%d]\n",
	   (uintptr_t)this,
	   NVectors(),
	   getVirtualVectors(),
	   m_gapStart, m_gapEnd,m_length
	   );		// 32_to_64_porting

  DebugDumpVectors ( level, 0, 0 );
}


void PatternBuffer::DebugDumpVectors ( int arg1, int arg2, int arg3 )  // dump state of vectors
{
  int nn = 0, len = 0, start = 0, end = 0;
  if ( arg1 == 0 )  // only draw all vectors
    {
      start = 0;
      end = NVectors();
    }
  else if ( arg1 == 1 )  // only draw up to 8 vectors
    {
      start = 0;
      end = NVectors();
      if ( end > 8 ) end = 8;
    }
  else  // draw a range
    {
      if ( arg2 >= 0 && arg2 < NVectors() ) start = arg2;
      if ( arg3 > arg2 && arg3 < NVectors() ) end = arg3;
    }

  char *mybuff = GetVectors( start, end );
  if ( mybuff == NULL ) printf ( "vectors (%d,%d) are NULL\n",start, end );
  len = strlen(mybuff);
  if ( len <8 )  printf ( "vectors(%d,%d,%d) (%d,%d) are len %d\n",  arg1, arg2, arg3 ,start, end, len );
  for ( nn=0; nn<len; nn++ )
    {
      if (mybuff[nn] == '\n' ) mybuff[nn] = '&';  //153058 encode comment newlines
      if (mybuff[nn] == 0x02 )  mybuff[nn] = '^';
      if (mybuff[nn] == 0x01 ) mybuff[nn] = '\n';
    }
  printf ( "%s", mybuff );

 delete [] mybuff;
 mybuff = NULL;
}


/// set the virtual size of the pattern, where
/// the patternbuffer will only have needed ranges
/// mapped into it as needed, for display and actions.
void PatternBuffer::setVirtualVectors( signed int vec )
{
  TR_DEBUG2(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::setVirtualVectors(%d) was %d",
	    vec, m_virtualVectors );

  m_virtualVectors = vec;
}

/// returns the number of vectors the pattern object is known to have
signed int PatternBuffer::getVirtualVectors() const
{
  TR_DEBUG1(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::getVirtualVectors()=%d ",
	    m_virtualVectors );
  return m_virtualVectors;
}


/** Clear the pattern buffer of its contents and reallocate the buffer to
    its minimum size
*/
void PatternBuffer::Erase()
{
  TR_DEBUG0(PATTERN_TOOL, BIT_23, 0,
   "PatternBuffer::Erase()" );
    delete [] m_buf;
    m_length = 0;
    m_buf = new char[ m_preferred_gap_size ];
    m_gapStart = 0;
    m_gapEnd = m_preferred_gap_size;
    m_nVectors = 0;
    m_lastVectorAccess = -1;
    m_lastScanVectorParsed = -1;
}

/** Insert new vector(s) at atVector in the buffer in the ascii vector
 representation.  nVectorsInData is an optional parameter for passing the
 number of vectors in the ascii data (if already counted) to save counting
 them again.
*/
void PatternBuffer::InsertVectors(int atVector,
				  const char *vectorData,
				  int nVectorsInData)
{
     // Look up the character offsets of the vectors and do the replacement
    int atOffset = vectorToCharOffset(atVector);
    TR_DEBUG4(PATTERN_TOOL, BIT_19, 0,
	      "PatternBuffer::InsertVectors (V%d,`%s`,%d) at %d",
	      atVector, vectorData?vectorData:"NULL", nVectorsInData, atOffset );

    replaceChars(atOffset, atOffset, vectorData, nVectorsInData, 0);
}


/** Replace the complete contents of vectors between fromVec and toVec (not
 inclusive of toVec) with ascii vector representation in vectorData.
 nVectorsInData is an optional parameter for passing the number of
 vectors in the ascii data (if already counted) to save counting them again.
*/
void PatternBuffer::ReplaceVectors(int fromVec,
				   int toVec,
				   const char *vectorData,
				   int nVectorsInData)
{
  // Look up the character offsets of the vectors
    int fromOffset = vectorToCharOffset(fromVec);
    int toOffset = countForwardNVectors(fromOffset, toVec - fromVec);

    TR_DEBUG6(PATTERN_TOOL, BIT_23, 0,
	      "PatternBuffer::ReplaceVectors %X (%d,%d, ,%d) from %d, to %d",
	    this, fromVec, toVec,  nVectorsInData, fromOffset, toOffset );

#ifdef DEBUG_PATBUF
    // print out vector composition including the SEP characters, this is hitech...
  fprintf ( stderr, "PatternBuffer::ReplaceVectors %X (%d,%d, ,%d) from %d, to %d = \n", 
	    this, fromVec, toVec,  nVectorsInData, fromOffset, toOffset );
  int nn = 0, len = strlen(vectorData?vectorData:"");
  if (vectorData)
    {
      for ( nn=0; nn<len; nn++)
	{
 	  if ( vectorData[nn] < ' ' ) fprintf ( stderr, "[x%X]", vectorData[nn] ); 
	  else  fprintf ( stderr, "%c", vectorData[nn] );
	  if ( vectorData[nn] == 1 ) fprintf ( stderr, "\n" ); 
	}
 
    }
   fprintf ( stderr, "\n" );
#endif

    // Do the replacement
    replaceChars(fromOffset, toOffset, vectorData, nVectorsInData,
	    toVec - fromVec);
}

/** Replace characters within a vector and field
 */
void PatternBuffer::ReplaceInField(int vector, int field, int fromPos,
	int toPos, const char *text)
{
  // Groom the parameters, since escaping the field boundaries would
  // have dire consequences
    int fieldStart = fieldToCharOffset(vector, field);
    int fieldEnd = countForwardNFields(fieldStart, 1) - 1;
    int fieldLen = fieldEnd - fieldStart;
    toPos = Max(0, Min(toPos, fieldLen));
    fromPos = Max(0, Min(fromPos, fieldLen));

    TR_DEBUG11(PATTERN_TOOL, BIT_19, 0,
      "PatternBuffer::ReplaceInField (%d,%d,%d,%d,`%s`) field[%d to %d, len=%d `%s`], to=%d, from=%d",
	       vector, field,fromPos,toPos, text?text:"NULL",
	       fieldStart, fieldEnd, fieldLen, GetField( vector, field),
	       toPos, fromPos );

     // Do the replacement
    replaceChars(fieldStart+fromPos, fieldStart+toPos, text, 0, 0);


    TR_DEBUG3(PATTERN_TOOL, BIT_19, 0,
	     "PatternBuffer::ReplaceInField (%d,%d) result field = `%s`",
	      vector, field, GetField(vector, field) );
}


/** Get the entire contents of the buffer in the internal-ascii representation
 */
char *PatternBuffer::GetAll() const
{
  TR_DEBUG1(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::GetAll() 0 to %d", m_length );

  return getCharRange(0, m_length);
}

/** Get internal-ascii representation of vectors between fromVec and toVec
 (not inclusive of toVec)
*/
char *PatternBuffer::GetVectors(int fromVec, int toVec) const
{
  int fromOffset = vectorToCharOffset(fromVec);
  int toOffset = countForwardNVectors(fromOffset, toVec - fromVec);
  TR_DEBUG4(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::GetVectors (%d,%d) from %d to %d",
	    fromVec, toVec, fromOffset, toOffset );

  return getCharRange(fromOffset, toOffset);
}

/** Get the contents of a field within a vector
 */
char *PatternBuffer::GetField(int vector, int field) const
{
  int fieldStart = fieldToCharOffset(vector, field);
  int fieldEnd = countForwardNFields(fieldStart, 1) - 1;
  char *got = getCharRange(fieldStart, fieldEnd);
  TR_DEBUG5(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::GetField(%d,%d) from [%d..%d] = `%s`",
	    vector, field, fieldStart, fieldEnd, got?got:"NULL");
  return got;
}

/** Fetch the contents of the header field as an integer
    HELP HACKY what the heck kind of transformation is this???
 */
int PatternBuffer::GetHeaderID(int vector) const
{
  // This might be speeded up by eliminating allocation
  char *headerString = GetField(vector, GetHeaderField());  // this always returns memory
  if ( headerString[0] == 1 ) // UDIG non-mapped header exception, if NO string is returned the vector isnt mapped yet VG
    {
      delete [] headerString;
      headerString = NULL;
      return -2;  // transform me into the default sh
    }
  int id = atoi(headerString);
  //spr:161388 - Klocwork (RNPD.DEREF)
  TR_DEBUG3(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::GetHeaderID(%d) = %d from `%s`",
	    vector, id, strlen(headerString)?headerString:"NULL" );
  delete [] headerString;
  headerString = NULL;
  return id;
}

/** Get characters between fromPos and toPos offsets from the start of a
 field (not including toPos).
*/
char *PatternBuffer::GetFieldRange(int vector, int field, int fromPos,
	int toPos) const
{
    int fieldStart = fieldToCharOffset(vector, field);
    int fieldEnd = countForwardNFields(fieldStart, 1) - 1;
    int fieldLen = fieldEnd - fieldStart;
    toPos = Max(0, Min(toPos, fieldLen));
    fromPos = Max(0, Min(fromPos, fieldLen));
    TR_DEBUG7(PATTERN_TOOL, BIT_23, 0,
	      "PatternBuffer::GetFieldRange (%d,%d,%d) field[%d,%d,%d] to=%d,from=%d",
	      vector, field, fromPos,fieldStart, fieldEnd, toPos,fromPos );
    return getCharRange(fieldStart + fromPos, fieldStart + toPos);
}

/// returns wftref field enum
int PatternBuffer::GetWftField() const
{
  return PDFV_WFREF;
}

/// returns vector field enum
int PatternBuffer::GetVectorField() const
{
  return PDFV_VECTOR;
}

/// returns header field enum
int PatternBuffer::GetHeaderField()const
{
  return PDFV_HEADER;
}

/// returns microinstruction field enum
int PatternBuffer::GetMicroField() const
{
  return PDFV_MICRO;
}

/// returns label field enum
int PatternBuffer::GetLabelField()const
{
  return PDFV_LABEL;
}

/// returns dsp ref field enum
int PatternBuffer::GetDSPField()const
{
  return PDFV_DSP;
}

/// returns sync ref field enum
int PatternBuffer::GetEventField()const
{
  return PDFV_SYNC;
}

/// returns all fields enum
int PatternBuffer::GetAllField()const
{
  return PDFV_ALL_FIELDS;
}

/// returns no fields enum
int PatternBuffer::GetNoField()const
{
  return PDFV_NO_FIELD;
}

/// returns comments before field enum
int PatternBuffer::GetCommentBeforeField() const
{
  return PDFV_COMMENT_BEFORE;
}

/// returns comments after field enum
int PatternBuffer::GetCommentAfterField() const
{
  return PDFV_COMMENT_AFTER;
}

/// returns vector comment field enum
int PatternBuffer::GetCommentField() const
{
  return PDFV_COMMENT;
}

/// Count the number of characters in a field.
int PatternBuffer::NCharsInField(int vector, int field) const
{
    int fieldStart = fieldToCharOffset(vector, field);
    int fieldEnd = countForwardNFields(fieldStart, 1) - 1;
    TR_DEBUG4(PATTERN_TOOL, BIT_23, 0,
	      "PatternBuffer::NCharsInField (%d,%d) field[%d,%d]",
	      vector, field, fieldStart, fieldEnd );

    return fieldEnd - fieldStart;
}

/** Count the number of newlines in a field.  Note that no terminating newline
  means 0 lines.  (... this should be removed once
  wrapping is set up, but do a timing comparison before getting rid of this).
*/
int PatternBuffer::NLinesInField(int vector, int field) const
{
    int gapLen = m_gapEnd - m_gapStart;
    int lineCount = 0;
    int pos = fieldToCharOffset(vector, field);
    int vgpos = pos;

    while (pos < m_gapStart)
      {
	char c = m_buf[pos];
 	if (pos == m_length || c == VECTOR_SEP_CHAR || c == FIELD_SEP_CHAR)
	  {
	    TR_DEBUG6(PATTERN_TOOL, BIT_23, 0,
		      "PatternBuffer::NLinesInField(%d,%d) pos=%d, gs=%d, ch=%X, 1 linecount=%d",
		      vector, field, pos, m_gapStart, c, lineCount );

#if 0
	    if ( pos > vgpos
		 && ( field == PDFV_COMMENT_BEFORE || field == PDFV_COMMENT_AFTER )
		 && lineCount == 0 )
	      return 1;
#endif

	    return lineCount;
	  }
        if (c == '\n')
	  lineCount++;
	pos++;
      }
    while (pos < m_length)
      {
	char c = m_buf[pos + gapLen];
	if (pos == m_length || c == VECTOR_SEP_CHAR || c == FIELD_SEP_CHAR)
	  {
	    TR_DEBUG6(PATTERN_TOOL, BIT_23, 0,
		      "PatternBuffer::NLinesInField(%d,%d)  pos=%d, len=%d, ch=%X, 2 linecount=%d",
		      vector, field,pos , m_length,c, lineCount );
	    return lineCount;
	  }
    	if (c == '\n')
	  lineCount++;
	pos++;
      }

    TR_DEBUG5(PATTERN_TOOL, BIT_23, 0,
	      "PatternBuffer::NLinesInField(%d,%d) gap=%d, pos=%d, 3 linecount=%d",
	      vector, field, gapLen, pos, lineCount );

    return lineCount;
}

/** Fast method for checking whether a field contains any text
 */
int PatternBuffer::FieldIsEmpty(int vector, int field) const
{
  char cc = getCharacter(fieldToCharOffset(vector, field));
  TR_DEBUG4(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::FieldIsEmpty (%d,%d) ch=%X, %s",
	    vector, field, cc, (cc == FIELD_SEP_CHAR || cc == VECTOR_SEP_CHAR)?"YES":"no" );
  return cc == FIELD_SEP_CHAR || cc == VECTOR_SEP_CHAR;
}

/** Test for empty vector (all fields empty except header).
    HELP HACKY is this used ???
 */
int PatternBuffer::VectorIsEmpty(int) const
{
  TR_DEBUG0(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::VectorIsEmpty()  -- SHOULD NOT BE CALLED, EVER" );
  for (int f=0; f<GetNumFields()-1; f++)
    if (!FieldIsEmpty(0, f))
      return False;
  return True;
}


/** Count the number of labels on a vector
 */
int PatternBuffer::GetNumLabels(int vector) const
{
    int nLabels = 0;
    int inLabel = False;
    for (int pos=fieldToCharOffset(vector, GetLabelField()); pos<m_length; pos++) {
	char c = getCharacter(pos);
	if (c == FIELD_SEP_CHAR) {
	    if (inLabel)
		nLabels++;
	    break;
	} else if (c == ' ') {
	    if (inLabel)
		nLabels++;
	    inLabel = False;
	} else
	    inLabel = True;
    }
    TR_DEBUG2(PATTERN_TOOL, BIT_23, 0,
	      "PatternBuffer::GetNumLabels(%d) = %d",
	      vector, nLabels );

    return nLabels;
}


/** Parse a vector full of scan data and return the number and lengths of each
 scan chain (up to a maximum of MAX_SCAN_PINS) including the separating
 semicolon.  Caches results to improve performance on repetitive queries
 (luckily a cache of one vector is sufficient).
*/
void PatternBuffer::ParseScanData(int vector, int *nSignals, int *chainLengths)
	const
{
  TR_DEBUG1(PATTERN_TOOL, BIT_23, 0,
  "PatternBuffer::ParseScanData (%d ... )",
	    vector );

    if (m_lastScanVectorParsed == vector) {
	if (chainLengths != NULL)
	    for (int s=0; s<m_cachedScanNSignals; s++)
	    	chainLengths[s] = m_cachedScanParseResults[s];
	if (nSignals != NULL)
	    *nSignals = m_cachedScanNSignals;
	return;
    }
    int chainStartPos = fieldToCharOffset(vector, m_vector_loc);
    int gapSize = m_gapEnd - m_gapStart;
    int bufEnd = m_length + gapSize;
    int nSigs = 0;
    int nTrailingChars = 0;
    int pos = chainStartPos;
    for ( pos = chainStartPos; pos < m_gapStart; pos++) {
	char c = m_buf[pos];
        if (c == VECTOR_SEP_CHAR) {
	    nTrailingChars = pos - chainStartPos;
	    goto endOfField;
	}
	if (c == ';') {
	    if (nSigs < MAX_SCAN_PINS)
		chainLengths[nSigs] = pos - chainStartPos + 1;
	    nSigs++;
	    chainStartPos = pos + 1;
        }
    }
    pos += gapSize;
    for (; pos < bufEnd; pos++) {
	char c = m_buf[pos];
        if (c == VECTOR_SEP_CHAR) {
	    nTrailingChars = pos - gapSize - chainStartPos;
	    goto endOfField;
	}
	if (c == ';') {
	    if (nSigs < MAX_SCAN_PINS)
		chainLengths[nSigs] = pos - gapSize -
			chainStartPos + 1;
	    nSigs++;
	    chainStartPos = pos - gapSize + 1;
        }
    }

endOfField:

    // The chain length for any trailing characters after the last semicolon
    // is recorded, but if the chain is in the correct format, it will be 0,
    // since the trailing semicolon is required.  If length of the last chain
    // is non-zero, count it as a signal
    if (nTrailingChars != 0) {
    	if (nSigs < MAX_SCAN_PINS)
	    chainLengths[nSigs] = nTrailingChars;
	nSigs++;
    }

    // A completely empty vector is considered to have one 0-length scan chain
    if (nSigs == 0)
	chainLengths[nSigs++] = 0;

    // Return and cache results (the weird casts are to allow the function to
    // be const despite modifying values, newer C++'s have volatile for this).
    *((int *)&m_lastScanVectorParsed) = vector;
    *((int *)&m_cachedScanNSignals) = nSigs;
    *nSignals = nSigs;
    for (int s=0; s<nSigs && s < MAX_SCAN_PINS; s++)
	*((int *)&m_cachedScanParseResults[s]) = chainLengths[s];
}

/** Return a copy of the text between "start" and "end" character positions
  in the buffer.  Positions start at 0, and the range does not include
  the character pointed to by "end"
*/
char *PatternBuffer::getCharRange(int start, int end) const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::getCharRange(%d, %d)",
	    start, end );

    // Make sure start and end are ok, and allocate memory for returned string.
    // If start is bad, return "", if end is bad, adjust it.
    if (start < 0 || start > m_length) {
    	char *empty = new char[1];
	empty[0] = '\0';
        return empty;
    }
    if (end < start) {
    	int temp = start;
    	start = end;
    	end = temp;
    }
    if (end > m_length)
        end = m_length;
    int length = end - start;
    char *text = new char[length+1];

    /* Copy the text from the buffer to the returned string */
    if (end <= m_gapStart) {
        memcpy(text, &m_buf[start], length);
    } else if (start >= m_gapStart) {
        memcpy(text, &m_buf[start+(m_gapEnd-m_gapStart)], length);
    } else {
        int part1Length = m_gapStart - start;
        memcpy(text, &m_buf[start], part1Length);
        memcpy(&text[part1Length], &m_buf[m_gapEnd], length-part1Length);
    }
    text[length] = '\0';
    return text;
}

/** Return the character at buffer position "pos".  Positions start at 0.
 */
inline char PatternBuffer::getCharacter(int pos) const
{
  TR_DEBUG1(PATTERN_TOOL, BIT_23, 0,
  "PatternBuffer::getCharacter(%d)",
	   pos );

    if (pos < 0 || pos > m_length)
        return '\0';
    if (pos < m_gapStart)
        return m_buf[pos];
    else
    	return m_buf[pos + m_gapEnd-m_gapStart];
}

/**
 Translate a vector index to a character location in the buffer.  Pattern
 buffers are not indexed by vector, so the only way to find a particular
 vector is to scan the data for vector separator characters.  When this
 routine looks up a vector, it remembers the last vector and referenced, and
 its associated character offset, so that as long as references are
 reasonably local, vector offsets can be found without lengthy re-scanning
 of the data.
*/
int PatternBuffer::vectorToCharOffset(int vector) const
{
  TR_DEBUG1(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::vectorToCharOffset(%d)",
	    vector );

    // Find the closest reference point to count from, one of the beginning
    // of the buffer, the end of the buffer, or the cached last-access
    // reference
    int minDist = abs(m_nVectors - vector);
    int referencePos = m_length;
    int referenceVector = m_nVectors;
    if (m_lastVectorAccess != -1 && abs(m_lastVectorAccess-vector) < minDist) {
	referencePos = m_lastCharOffset;
	referenceVector = m_lastVectorAccess;
	minDist = abs(m_lastVectorAccess - vector);
    }
    if (vector < minDist) {
	referencePos = 0;
	referenceVector = 0;
    }
//     if (abs(vector - referenceVector) > 20)
// 	fprintf(stderr, "counting %s %d vectors from %d to %d, cache was %d\n",
// 		(vector - referenceVector > 0) ? "forward" : "backward",
// 		abs(vector - referenceVector), referenceVector, vector,
// 		m_lastVectorAccess);

    // Count vectors from nearest reference to requested vector
    int pos = (vector - referenceVector > 0) ?
	    countForwardNVectors(referencePos, vector - referenceVector) :
    	    countBackwardNVectors(referencePos, referenceVector - vector);

    // Move the cached reference pointer to this vector (the silly casts
    // used here are to allow the function to be const despite the caching
    // that goes on here.  These should be declared "mutable", but the Sun
    // C++ compiler doesn't seem to have that ANSI feature yet.
    *((int *)&m_lastVectorAccess) = vector;
    *((int *)&m_lastCharOffset) = pos;

    return pos;
}

/** Find the character offset of a the beginning of a field.
 */
int PatternBuffer::fieldToCharOffset(int vector, int field) const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::fieldToCharOffset(%d,%d)",
	    vector, field );
    return countForwardNFields(vectorToCharOffset(vector), field);
}

/** Delete the characters between "start" and "end", and insert the
 null-terminated string "text" in their place
*/
void PatternBuffer::replaceChars(int start, int end, const char *text,
	int nVectorsInserted, int nVectorsDeleted)
{
  TR_DEBUG5(PATTERN_TOOL, BIT_19, 0,
	    "PatternBuffer::replaceChars (%d,%d,`%s`,%d,%d)\n",
	    start, end, text?text:"NULL", nVectorsInserted, nVectorsDeleted );
  deleteChars(start, end, nVectorsDeleted);
  insertChars(start, text, nVectorsInserted);
}


/** Internal character-based text insertion.  pos must be contiguous with the
 existing text in the buffer (i.e. not past the end).
*/
void PatternBuffer::insertChars(int pos, const char *text, int nVectors)
{
  TR_DEBUG4(PATTERN_TOOL, BIT_19, 0,
	    "PatternBuffer::insertChars (%d,`%s`,%d) m_nVectors[%d]",
	    pos, text?text:"NULL", nVectors, m_nVectors );
    if (text == NULL)
	return;

    // Count the vectors being inserted (if not supplied)
    if (nVectors == -1)
	nVectors = CountVectorsInString(text);


    // Prepare the buffer to receive the new text.  If the new text fits in
    // the current buffer, just move the gap (if necessary) to where
    // the text should be inserted.  If the new text is too large, reallocate
    // the buffer with a gap large enough to accomodate the new text and a
    // gap of PREFERRED_GAP_SIZE
    int length = strlen(EV_NS(text));// 81770 01-20-2004 MEM
    if (length > m_gapEnd - m_gapStart)
    	reallocateBuf(pos, length + m_preferred_gap_size );
    else if (pos != m_gapStart)
	moveGap(pos);

    // Insert the new text (pos now corresponds to the start of the gap)
    memcpy(&m_buf[pos], text, length);
    m_gapStart += length;
    m_length += length;
    m_nVectors += nVectors;
    updateCachedRef(pos, length, 0, nVectors, 0);
}

/**
 Internal character-based text deletion.  Removes the contents
 of the buffer between start and end (and moves the gap to the site of
 the delete).  nVectors is an optional hint which can be passed to the
 routine if the number of vectors being inserted is already known, so
 that it doesn't have to count them again.
*/
void PatternBuffer::deleteChars(int start, int end, int nVectors)
{
    // Count the number of vectors being deleted
    if (nVectors == -1)
    	nVectors = countVectorsBetween(start, end);

  TR_DEBUG8(PATTERN_TOOL, BIT_19, 0,
	    "PatternBuffer::deleteChars (%d,%d,%d) m_nVectors[%d] gap %d..%d %d, %d ",
	    start, end, nVectors, m_nVectors,
	    m_gapEnd, m_gapStart, m_length, m_nVectors);

    // if the gap is not contiguous to the area to remove, move it there
    if (start > m_gapStart)
    	moveGap(start);
    else if (end < m_gapStart)
    	moveGap(end);

    // expand the gap to encompass the deleted characters
    m_gapEnd += end - m_gapStart;
    m_gapStart -= m_gapStart - start;

    // update the length and vector count
    m_length -= end - start;
    m_nVectors -= nVectors;


  TR_DEBUG8(PATTERN_TOOL, BIT_19, 0,
	    "PatternBuffer::deleteChars (%d,%d,%d) m_nVectors[%d] got gap %d..%d %d, %d ",
	    start, end, nVectors, m_nVectors,
	    m_gapEnd, m_gapStart,m_length, m_nVectors );

    // fix up any selections which might be affected by the change
    updateCachedRef(start, 0, end-start, 0, nVectors);
}

/** Shuffle around the contents of the buffer so that the gap starts at pos
 */
void PatternBuffer::moveGap(int pos)
{
  TR_DEBUG1(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::moveGap(%d)",
	     pos );

    int gapLen = m_gapEnd - m_gapStart;
    if (pos > m_gapStart)
    	memmove(&m_buf[m_gapStart], &m_buf[m_gapEnd], pos - m_gapStart);
    else
    	memmove(&m_buf[pos + gapLen], &m_buf[pos], m_gapStart - pos);
    m_gapEnd += pos - m_gapStart;
    m_gapStart += pos - m_gapStart;
}

/** reallocate the storage in the pattern buffer to have a gap starting at
 "newGapStart" and a gap size of "newGapLen", preserving the buffer's
 current contents.
*/
void PatternBuffer::reallocateBuf(int newGapStart, int newGapLen)
{
  TR_DEBUG2(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::reallocateBuf (%d,%d)",
	    newGapStart, newGapLen );

    char *newBuf = new char[m_length + newGapLen];
    int newGapEnd = newGapStart + newGapLen;
    if (newGapStart <= m_gapStart) {
	memcpy(newBuf, m_buf, newGapStart);
	memcpy(&newBuf[newGapEnd], &m_buf[newGapStart],
		m_gapStart - newGapStart);
	memcpy(&newBuf[newGapEnd + m_gapStart - newGapStart],
		&m_buf[m_gapEnd], m_length - m_gapStart);
    } else { /* newGapStart > m_gapStart */
	memcpy(newBuf, m_buf, m_gapStart);
	memcpy(&newBuf[m_gapStart], &m_buf[m_gapEnd],
		newGapStart - m_gapStart);
	memcpy(&newBuf[newGapEnd],
		&m_buf[m_gapEnd + newGapStart - m_gapStart],
		m_length - newGapStart);
    }
    delete [] m_buf;
    m_buf = newBuf;
    m_gapStart = newGapStart;
    m_gapEnd = newGapEnd;
}

/** Update the cached vector reference pointer for changes in the buffer contents
 */
void PatternBuffer::updateCachedRef(int pos, int nInsertedChars,
	int nDeletedChars, int nInsertedVecs, int nDeletedVecs)
{
  TR_DEBUG5(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::updateCachedRef (%d,%d,%d,%d,%d)",
	    pos, nInsertedChars, nDeletedChars, nInsertedVecs, nDeletedVecs );

    m_lastScanVectorParsed = -1;
    if (m_lastVectorAccess == -1)
    	return;
    if (pos+nDeletedChars <= m_lastCharOffset) {
    	m_lastCharOffset += nInsertedChars - nDeletedChars;
	m_lastVectorAccess += nInsertedVecs - nDeletedVecs;
    } else if (pos <= m_lastCharOffset) // Cached position was in the middle
    	m_lastVectorAccess = -1;    	// of the deleted region, now bad
}

/** Find the first character of the vector "nVectors" forward from "startPos"
 */
int PatternBuffer::countForwardNVectors(int startPos, int nVectors) const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::countForwardNVectors (%d,%d )\n",
	    startPos, nVectors );
    int pos = 0, gapLen = m_gapEnd - m_gapStart;
    int vecCount = 0;

    if (nVectors == 0)
    	return startPos;

    pos = startPos;
    while (pos < m_gapStart) {
        if (m_buf[pos++] == VECTOR_SEP_CHAR) {
            vecCount++;
            if (vecCount == nVectors)
            	return pos;
        }
    }
    while (pos < m_length) {
    	if (m_buf[pos++ + gapLen] == VECTOR_SEP_CHAR) {
            vecCount++;
            if (vecCount >= nVectors)
            	return pos;
        }
    }
    return pos;
}

/** Find the position of the first character of the vector "nVectors" backwards
 from "startPos" (not counting the character pointed to by "startpos" if
 that is a vector separator).  nVectors == 0 means find the beginning of
 the vector
*/
int PatternBuffer::countBackwardNVectors(int startPos, int nVectors) const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::countBackwardNVectors(%d,%d )",
	    startPos, nVectors );

    int pos = 0, gapLen = m_gapEnd - m_gapStart;
    int vecCount = -1;

    pos = startPos - 1;
    if (pos <= 0)
    	return 0;

    while (pos >= m_gapStart) {
    	if (m_buf[pos + gapLen] == VECTOR_SEP_CHAR) {
            if (++vecCount >= nVectors)
            	return pos + 1;
        }
        pos--;
    }
    while (pos >= 0) {
        if (m_buf[pos] == VECTOR_SEP_CHAR) {
            if (++vecCount >= nVectors)
            	return pos + 1;
        }
        pos--;
    }
    return 0;
}

/** Find the first character of the field "nFields" forward from "startPos".
 If nFields leads beyond the end of the vector, returns a pointer to the
 start of the next vector.
*/
int PatternBuffer::countForwardNFields(int startPos, int nFields) const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_23, 0,
  "PatternBuffer::countForwardNFields(%d,%d)",
	  startPos, nFields );

    int pos = 0, gapLen = m_gapEnd - m_gapStart;
    int fieldCount = 0;

    if (nFields == 0)
    	return startPos;

    pos = startPos;
    while (pos < m_gapStart) {
        if (m_buf[pos] == VECTOR_SEP_CHAR)
	    return pos + 1;
	if (m_buf[pos++] == FIELD_SEP_CHAR) {
            fieldCount++;
            if (fieldCount == nFields)
            	return pos;
        }
    }
    while (pos < m_length) {
        if (m_buf[pos + gapLen] == VECTOR_SEP_CHAR)
	    return pos + 1;
    	if (m_buf[pos++ + gapLen] == FIELD_SEP_CHAR) {
            fieldCount++;
            if (fieldCount >= nFields)
            	return pos;
        }
    }
    return pos;
}

/** a function to Count the number of vectors in the ascii
    vector representation used in the modified buffer in a
    null-terminated text string;
*/
int CountVectorsInString(const char *string)
{
    if (string == NULL)
	return 0;
    int vecCount = 0;
    for (const char *c=string; *c!='\0'; c++)
    	if (*c == VECTOR_SEP_CHAR) vecCount++;

    TR_DEBUG2(PATTERN_TOOL, BIT_23, 0,
	      "CountVectorsInString(%s) = %d",
	      string?string:"NULL", vecCount );

    return vecCount;
}

/** Count the number of vector separators between startPos and endPos
 The character at position "endPos" is not counted.
*/
int PatternBuffer::countVectorsBetween(int startPos, int endPos) const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_23, 0,
	    "PatternBuffer::countVectorsBetween(%d,%d)",
	    startPos, endPos );

    int gapLen = m_gapEnd - m_gapStart;
    int vecCount = 0;
    int pos = startPos;
    while (pos < m_gapStart) {
        if (pos == endPos)
            return vecCount;
        if (m_buf[pos++] == VECTOR_SEP_CHAR)
            vecCount++;
    }
    while (pos < m_length) {
        if (pos == endPos)
            return vecCount;
    	if (m_buf[pos++ + gapLen] == VECTOR_SEP_CHAR)
            vecCount++;
    }
    return vecCount;
}







/** ==================================================================

 The RangeMap object maintains a mapping of vector data, such
 that storage may be split between the workspace ( storing un-modified
 pattern-data) and the pattern buffer (storing modified pattern data).

 =====================================================================
*/

// #define DEBUG_RNGMAP 1


RangeMap::RangeMap()  /// RangeMap constructor
: m_nRanges(0),       ///< number of ranges
  m_ranges(NULL),     ///< array of ranges
  m_nWkspVecs(0)      ///< number of workspace vectors
{
  m_nRanges = 1;
  m_ranges = new rangeStart[1];
  m_ranges[0].vec = 0;
  m_ranges[0].sourceVec = END_RANGE;
  m_nWkspVecs = 0;
  TR_DEBUG0(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::RangeMap() ctor");

  // Print( "CTOR" );
}

RangeMap::~RangeMap() /// RangeMap destructor
{
  TR_DEBUG0(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::~RangeMap() dtor");
    delete [] m_ranges;
    m_ranges = NULL;
    m_nRanges = 0;
    m_nWkspVecs = 0;
}

/** Return the number of vectors represented by the range map
 */
int RangeMap::NVectors() const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::NVectors() m_nRanges=%d = %d",
	    m_nRanges, m_ranges ? m_ranges[m_nRanges-1].vec : 0 );

  if ( m_ranges == NULL || (m_nRanges-1) < 0 ) return 0;  // 152653 fix crash, added new check
  return m_ranges[m_nRanges-1].vec;
}

void RangeMap::DebugDump ( int level ) // dump state of object, level 0 = summary, higher numbers show more details
{
  if ( level == 0 )
    {
      Print( "DebugDump" );
  /*
      printf ( "RangeMap %X, ranges[%d], nvectors[%d], wkspv[%d], ismod[%d]\n",
	       this,
	       m_nRanges,
	       NVectors(),
	       NWkspVectors(),
	       IsModified() );
  */
    }
}


/** Throw out existing range map and re-map all vectors to the workspace (from
 zero to nVectors)
*/
void RangeMap::MapWkspVectors(int nVectors)
{
  TR_DEBUG2(PATTERN_TOOL, BIT_28, 0,
	    "RangeMap::MapWkspVectors(%d) %X",
	    nVectors, this );

    m_nRanges = 0;  // minimize time this value is not reflecting valid data
    delete [] m_ranges;
    m_ranges = NULL;
    if (nVectors == 0) {
 	m_ranges = new rangeStart[1];
	m_ranges[0].vec = 0;
    	m_ranges[0].sourceVec = END_RANGE;
	m_nRanges = 1;  // minimize time this value is not accurate
    } else {
 	m_ranges = new rangeStart[2];
	m_ranges[0].vec = 0;
	m_ranges[0].sourceVec = 0;
	m_ranges[1].vec = nVectors;
	m_ranges[1].sourceVec = END_RANGE;
	m_nRanges = 2;
    }
    m_nWkspVecs = nVectors;

    // Print ( "MapWkspVectors" );
}

/** Use the range map to translate a vector to its source in either the
 unmodified pattern in the workspace or to a vector in the modified-data
 buffer.
*/
int RangeMap::QueryVector(int vector, int *fromModifiedBuf) const
{
  TR_DEBUG3(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::QueryVector (%d,%d) %X",
	    vector, *fromModifiedBuf, this );

  if ( vector < 0 ) return -1;

  // Find the range, r, which contains the vector
  int rr = queryRangeContainingVector(vector);

  if ( rr == -1) return -1;

  // Return the source index of the range plus the vector's offset into
  // the range
  //     fprintf(stderr, "translating vector %d to %d, mod?=%d, r=%d, src=%d\n", vector,
  // 	    sourceVecOf(&m_ranges[rr]) + (vector - m_ranges[rr].vec),
  // 	    *fromModifiedBuf, rr, m_ranges[rr].sourceVec);
  *fromModifiedBuf = isModRange(&m_ranges[rr]);

  return sourceVecOf(&m_ranges[rr]) + (vector - m_ranges[rr].vec);
}

/** locate the range containing "vector" in the range map and return its index
 */
int RangeMap::queryRangeContainingVector(int vector) const
{
  // Find the range, r, which contains the vector via binary search
  int min = 0;
  int max = m_nRanges-2;
  int rr = max / 2;

   if (max == -1) return -1; // VG UDIG conversion, runs away without vectors

   while (True)
   {
     if (vector >= m_ranges[rr].vec && vector < m_ranges[rr+1].vec )
       break;
     if (min == max) {

#if 0

#if 1
      char buff[1024];
      sprintf ( buff,"queryRangeContainingVector(%d) %X m_nRanges=%d, rr=%d, min=%d, max=%d Corrupt or bad",
		vector, this, m_nRanges, rr, min, max );
      AlertStatus( buff);
      return -1;
#else
      AlertStatus("Corrupted range map or bad request");
#endif

#else
      return -1;  // stop spamming! so its wrong ...
#endif

      rr = min;
      break;
    }
    if (vector < m_ranges[rr].vec)
      max = rr-1;
    else
      min = rr+1;
    rr = (max + min) / 2;
  }

  TR_DEBUG2(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::queryRangeContainingVector(%d) = %d",
	    vector, rr );

  return rr;
}


/** Use the range map to translate a vector to its source in either the
 unmodified pattern in the workspace or to a vector in the modified-data
 buffer.
*/
int RangeMap::TranslateVector(int vector, int *fromModifiedBuf) const
{
  TR_DEBUG3(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::TranslateVector (%d,%d) %X",
	    vector, *fromModifiedBuf,this );

  // Find the range, r, which contains the vector
  int rr = findRangeContainingVector(vector);

  // Return the source index of the range plus the vector's offset into
  // the range
  //     fprintf(stderr, "translating vector %d to %d, mod?=%d, r=%d, src=%d\n", vector,
  // 	    sourceVecOf(&m_ranges[rr]) + (vector - m_ranges[rr].vec),
  // 	    *fromModifiedBuf, rr, m_ranges[rr].sourceVec);
  *fromModifiedBuf = isModRange(&m_ranges[rr]);

  //return sourceVecOf(&m_ranges[rr]) + (vector - m_ranges[rr].vec);
  int val1 = sourceVecOf(&m_ranges[rr]);
  int val2 = vector - m_ranges[rr].vec;
  return (val1 == END_RANGE || val2 == END_RANGE ? END_RANGE : val1 + val2);
}

/** locate the range containing "vector" in the range map and return its index
 */
int RangeMap::findRangeContainingVector(int vector) const
{
  // Find the range, r, which contains the vector via binary search
  int min = 0;
  int max = m_nRanges-2;
  int rr = max / 2;

   if (max == -1) return 0; // VG UDIG conversion, runs away without vectors

   while (True) {
     if (vector >= m_ranges[rr].vec && vector < m_ranges[rr+1].vec )
       break;
     if (min == max) {

#if 1
       if ( TR_DEBUG (  PATTERN_TOOL, BIT_24, 0 ) )  // 152653
	 {                                           // the user has no ability to do anything about this message
	   char buff[1024];                          // so well stop showing it.
	   sprintf ( buff,"findRangeContainingVector(%d) %tX m_nRanges=%d, rr=%d, min=%d, max=%d Corrupt or bad",
		     vector, (uintptr_t)this, m_nRanges, rr, min, max );	// 32_to_64_porting
	   //	 AlertStatus( buff);
	   TR_DEBUG1(PATTERN_TOOL, BIT_24, 0,  "RangeMap::TranslateVector() %s", buff );
	 }
#else
      AlertStatus("Corrupted range map or bad request");
#endif
      rr = min;
      break;
    }
    if (vector < m_ranges[rr].vec)
      max = rr-1;
    else
      min = rr+1;
    rr = (max + min) / 2;
  }

  TR_DEBUG2(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::findRangeContainingVector(%d) = %d",
	    vector, rr );

  return rr;
}

/**
 Translate a range of vectors into component ranges of contiguous
 references to ranges of original workspace vectors or the modified data
 buffer.  On the first call, index should be passed as -1.
 On each call, TranslateRange will return information on the next contigouus
 range beyond sourceStart, until all vectors up to toVector have been
 translated.  At this point, TranslateRange will return False
*/
int RangeMap::TranslateRange(int fromVector, int toVector, int *index,
	int *sourceStart, int *sourceEnd, int *fromModBuf) const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::TranslateRange(%d, %d, ... )",
	    fromVector, toVector );

  // Check for bad index
    if (*index < -1 || *index >= m_nRanges-1) {
	AlertStatus("Bad index to TranslateRange");
	return False;
    }

    // If this is the first iteration, find the starting range, otherwise
    // advance to the next range
    int range = *index == -1 ? findRangeContainingVector(fromVector) : *index+1;

    // If all requested vectors have been covered, return False to finish
    if (m_ranges[range].vec >= toVector)
	return False;

    // Return the source information
    *sourceStart = sourceVecOf(&m_ranges[range]) +
	    (*index == -1 ? fromVector - m_ranges[range].vec : 0);
    *sourceEnd = sourceVecOf(&m_ranges[range]) +
	    (Min(toVector, m_ranges[range+1].vec) - m_ranges[range].vec);
    *fromModBuf = isModRange(&m_ranges[range]);
    *index = range;
    return True;
}

/**
 Return the index into the modified-data buffer for a vector, regardless
 of whether it actually resides in the modified buffer.  Meaning, If the
 vector is not in the modified buffer, where would it go if it was put
 there now.
*/
int RangeMap::VectorToModifiedBufIndex(int vector) const
{
  TR_DEBUG1(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::VectorToModifiedBufIndex (%d)",
	    vector );

    // Find the range, r, which contains vector
    int modVecIndex = 0;
    int r=0;
    for ( r=0; r<m_nRanges-1; r++) {
	if (vector >= m_ranges[r].vec && vector < m_ranges[r+1].vec)
	    break;
	if (isModRange(&m_ranges[r]))
	    modVecIndex = sourceVecOf(&m_ranges[r]) +
		    (m_ranges[r+1].vec - m_ranges[r].vec);
    }
    if (r == m_nRanges) {
	AlertStatus("Requesting mod range beyond last vector");
	return modVecIndex;
    }

    // return the vector index into the modified buffer
    return isModRange(&m_ranges[r]) ?
    	    sourceVecOf(&m_ranges[r]) + (vector - m_ranges[r].vec) :
	    modVecIndex;
}

/** Return the vector which to which a particular vector in the modified
 buffer is mapped.
*/
int RangeMap::ModifiedBufIndexToVector(int modVector) const
{
  TR_DEBUG1(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::ModifiedBufIndexToVector(%d)",
	    modVector );

    // Find the range, r, which contains vector and calculate offset
    for (int r=0; r<m_nRanges-1; r++) {
	if (isModRange(&m_ranges[r])) {
	    int sourceStart = sourceVecOf(&m_ranges[r]);
	    int rangeSize = m_ranges[r+1].vec - m_ranges[r].vec;
	    if (modVector >= sourceStart && modVector < sourceStart + rangeSize)
		return m_ranges[r].vec + modVector - sourceStart;
	}
    }
    AlertStatus("Can't translate modified to real vector");
    return m_ranges[m_nRanges-1].vec;
}

/** Return the vector to which a workspace vector index is mapped.  If the
 vector has been deleted or replaced by a modified buffer entry, return -1
*/
int RangeMap::WkspIndexToVector(int wkspVector) const
{
  TR_DEBUG1(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::WkspIndexToVector(%d)",
	    wkspVector );

    // Find the range, r, which contains vector and return
    for (int r=0; r<m_nRanges-1; r++) {
	if (!isModRange(&m_ranges[r])) {
	    int sourceStart = sourceVecOf(&m_ranges[r]);
	    int rangeSize = m_ranges[r+1].vec - m_ranges[r].vec;
	    if (sourceStart > wkspVector)
		return -1;
	    if (wkspVector >= sourceStart && wkspVector < sourceStart+rangeSize)
		return m_ranges[r].vec + wkspVector - sourceStart;
	}
    }
    return -1;
}

/** Return True if range map implies any changes to the workspace  (Unchanged
 means mapped directly with no modifications or deletions, or an empty map).
*/
int RangeMap::IsModified() const
{
     // Since the map is always maintained in fully compressed form, an
    // unmodified map will always have just one entry.

//   printf ( "RangeMap::IsModified() %p     m_nRanges=%d, m_ranges[0]=%d,%d, m_ranges[1]=%d,%d\n",
// 	   this,  m_nRanges, m_ranges[0].vec, m_ranges[0].sourceVec, m_ranges[1].vec, m_ranges[1].sourceVec );

    return !(m_nRanges == 1 || m_nRanges == 2 && !isModRange(&m_ranges[0]) &&
	    sourceVecOf(&m_ranges[0]) == 0 && m_ranges[1].vec == m_nWkspVecs);
}

/** Return the number of unmapped workspace vectors which follow "vector"
 in the map (and are therefore available for writing over when writing back
 modified vectors to the workspace).  Note that the parameter "vector"
 is not a workspace vector.
*/
int RangeMap::NAvailableWkspVectors(int vector) const
{
  TR_DEBUG1(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::NAvailableWkspVectors(%d)",
	    vector );

    // Find the range, r, which contains vector, and the end of the last
    // workspace vector range which precedes it.
    int wkspRangeEnd = 0;
    int r=0;
    for ( r=0; r<m_nRanges-1; r++) {
	if (vector >= m_ranges[r].vec && vector < m_ranges[r+1].vec)
	    break;
	if (!isModRange(&m_ranges[r]))
	    wkspRangeEnd = sourceVecOf(&m_ranges[r]) +
		    (m_ranges[r+1].vec - m_ranges[r].vec);
    }

    // Return the number of workspace vectors between the end of the previous
    // workspace range and the beginning of the next one
    for (; r<m_nRanges-1; r++)
	if (!isModRange(&m_ranges[r]))
	    return sourceVecOf(&m_ranges[r]) - wkspRangeEnd;
    return m_nWkspVecs - wkspRangeEnd;
}

/** Add an entry to the range map (if necessary), such that splitVector is
 in a separate range entry from the vector before it.
*/
void RangeMap::splitRange(int splitVector)
{
  TR_DEBUG1(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::splitRange(%d)",
	    splitVector );

    // no split necessary, vector is the end-range vector
    if (m_ranges[m_nRanges-1].vec == splitVector)
	return;

    // Find the affected range
    int range=0;
    for ( range=0; range<m_nRanges-1; range++) {
	if (splitVector == m_ranges[range].vec)
	    return; // no split necessary, vector falls on a boundary
	if (splitVector > m_ranges[range].vec &&
		splitVector < m_ranges[range+1].vec)
	    break;
    }
    if (range == m_nRanges) {
	AlertStatus("Requesting split after maximum vector");
	return;
    }

    // Split it in two at splitVector
    rangeStart *newRanges = new rangeStart[m_nRanges+1];
    memcpy(newRanges, m_ranges, (range+1) * sizeof(rangeStart));
    memcpy(&newRanges[range+2], &m_ranges[range+1],
	    (m_nRanges - range - 1) * sizeof(rangeStart));
    newRanges[range+1].vec = splitVector;
    int offset = splitVector - m_ranges[range].vec;
    setSourceVec(&newRanges[range+1],
	    sourceVecOf(&m_ranges[range]) + offset,
	    isModRange(&m_ranges[range]));
    delete [] m_ranges;
    m_ranges = newRanges;
    m_nRanges++;


    //   Print ("splitRange");

}

/** Coalesce contiguous ranges to simplify the range map where possible
 */
void RangeMap::coalesceRanges()
{
  TR_DEBUG0(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::coalesceRanges()" );

    rangeStart *inRange = m_ranges;
    rangeStart *outRange = m_ranges;
    while (!isEndRange(inRange)) {
	rangeStart *lastRange = inRange;
	*outRange++ = *inRange++;
	while (isModRange(lastRange) && isModRange(inRange)) {
	    if (sourceVecOf(lastRange) + (inRange->vec - lastRange->vec) !=
		    sourceVecOf(inRange)) {
		AlertStatus("Inconsistencies in range map");
		break;  // VG UDIG
	    } else
		inRange++;
	}
	while (!isModRange(lastRange) && !isModRange(inRange) &&
	    	!isEndRange(inRange) && sourceVecOf(lastRange) +
	    	(inRange->vec - lastRange->vec) == sourceVecOf(inRange))
	    inRange++;
    }
    *outRange++ = *inRange;
    m_nRanges = outRange - m_ranges;

    //Print ("coalesceRanges");

}

/** Mark affected vectors as belonging to the modified buffer and renumber
 subsequent references

 Make vector boundaries in range map line up with deleted vectors
 so ranges containing the deleted vectors can simply be removed from
 the map (it's really hairy to try to figure out the changes without
 first splitting it up this way, and not worth the time savings, since
 this is only called on full vector replacement)

*/
void RangeMap::ReplaceVectors(int vector,
			      int vecsInserted,
			      int vecsDeleted,
			      int modVector,
			      int nModVecsDeleted)
{
  TR_DEBUG5(PATTERN_TOOL, BIT_24, 0,
	    "RangeMap::ReplaceVectors (%d,%d,%d,%d,%d)",
	    vector, vecsInserted, vecsDeleted, modVector, nModVecsDeleted );


//    Print("range map before splits");
    splitRange(vector);
    splitRange(vector+vecsDeleted);
//    Print("range map after splits");

    // Allocate a range array to make room for the new modified range
    rangeStart *newRanges = new rangeStart[m_nRanges+1];

    // copy the existing ranges up to the change
    rangeStart *inRange = m_ranges;
    rangeStart *outRange = newRanges;
    while (inRange->vec < vector && !isEndRange(inRange))
	*outRange++ = *inRange++;

    // skip over the deleted ranges
    while (inRange->vec < vector + vecsDeleted && !isEndRange(inRange))
	inRange++;

    // insert the new range
    if (vecsInserted > 0) {
	outRange->vec = vector;
	setSourceVec(outRange, modVector, True);
	outRange++;
    }

    // copy the existing ranges after the change and offset them appropriately
    // for the inserted and deleted vectors
    int modDelta = vecsInserted - nModVecsDeleted;
    int vecDelta = vecsInserted - vecsDeleted;
    while (!isEndRange(inRange)) {
    	outRange->vec = inRange->vec + vecDelta;
	if (isModRange(inRange))
	    setSourceVec(outRange, sourceVecOf(inRange) + modDelta, True);
	else
	    setSourceVec(outRange, sourceVecOf(inRange), False);
	inRange++;
	outRange++;
    }
    outRange->sourceVec = END_RANGE;
    outRange->vec = inRange->vec + vecDelta;
    outRange++;
    m_nRanges = outRange - newRanges;
    delete [] m_ranges;
    m_ranges = newRanges;

    // Clean up consecutive ranges of the same content to keep the map small
//    Print("modified range map before coalesce");
    coalesceRanges();
    //  Print("range map after coalesce");
}


void RangeMap::Print( const char *title ) const
{
  printf ( "RangeMap::Print(%s) %tX, %d ranges, %d m_nWkspVecs, %d vectors, Mod =%d\n",
	   title?title:"", (uintptr_t)this, m_nRanges, m_nWkspVecs, NVectors(), IsModified() );		// 32_to_64_porting
  int nn = 0, vec=0, v1 = 0, ism = 0, v2=0, is2=0;
  for ( nn=0; nn<m_nRanges; nn++)
    {
      ism = -1;
      is2 = -1;
      vec = ModifiedBufIndexToVector(nn);
      v1 = TranslateVector(vec, &ism);
      v2 = TranslateVector(nn, &is2);
      printf ( "rangeStart[%2d] vec = %2d, sv = %2d,  mbi2v(%d)=%d, v2mbi(%d)=%d, v2mbi(%d)=%d, trv(%d)=%d,%d, tr2(%d)=%d,%d, w2v(%d)=%d\n",
	       nn, m_ranges[nn].vec, m_ranges[nn].sourceVec,
	       nn, vec, // = buf[nn]=realvec
	       vec, VectorToModifiedBufIndex(vec),   //  should = nn
	       nn, VectorToModifiedBufIndex(nn),   //  should = nn
	       vec, v1, ism,
	       nn, v2, is2,
	       nn, WkspIndexToVector(nn) );
    }
  printf ( "\n" );
}


/** find an empty range of vectors,
    Returns the values for the starting and ending vector (srt,stp) for the 1st
    (there may be more) range of 1 or more empty vectors. Can be used in a loop
    until to identify ranges, or can be used to walk down the ranges.

    @param start  the starting vector number defining the range
    @param stop  the ending vector number of the range
    @param srt  the starting vector number of the 1st empty vector found
    @param stp  the last contigous empty vector found after srt
    @return  returns true if there is an empty range, false if there isnt,
                 and the srt, stop values will not be valid.
**/
bool RangeMap::FindEmptyRange ( int start, int stop, int *srt, int *stp )
{
  TR_DEBUG5(PATTERN_TOOL, BIT_28, 0, "RangeMap::FindEmptyRange (%d, %d) (m_nWkspVecs=%d, NVectors=%d) %X",
	    start, stop, m_nWkspVecs, NVectors(), this );

  if ( stop > m_nWkspVecs ) // cap end value
    stop = m_nWkspVecs;

  *srt = -1;
  *stp = -1;

  int nn = 0, fromBuf=0, gotvec=0;

  for ( nn=0; nn<(stop-start); nn++ )
    {

      gotvec = QueryVector ( start+nn, &fromBuf );

      TR_DEBUG8(PATTERN_TOOL, BIT_24, 0,
		"RangeMap::FindEmptyRange(%d,%d) (%2d,%2d) QueryVector [%d] vector=%d, gotvec=%d, fromBuf=%d",
		start, stop,  *srt, *stp,   nn, start+nn, gotvec, fromBuf );

       if (fromBuf == 0 && *srt == -1 ) // whoa, we have an empty...
      //      if (gotvec == -1 && *srt == -1 ) // whoa, we have an empty...
	{
	  *srt = start + nn;
	}
      if ( fromBuf > 0  && *srt > 0 && *stp == -1 )  // end of line
	//  if ( gotvec > -1 && *srt > 0 && *stp == -1 )  // end of line
	{
	  *stp = start + nn;
	  return true;  // and bail
	}

#if 0  // bad experiments
      gotvec = VectorToModifiedBufIndex  (nn);  // return (patbuf?) vector num for wkspc vector index
      TR_DEBUG4(PATTERN_TOOL, BIT_28, 0, "RangeMap::FindEmptyRange(%d,%d) VectorToModifiedBufIndex [%d] vec=%d, got=%d ",
		start, stop, nn, gotvec );
      gotvec = ModifiedBufIndexToVector (nn);  // return (patbuf?) vector num for wkspc vector index
      TR_DEBUG4(PATTERN_TOOL, BIT_28, 0, "RangeMap::FindEmptyRange(%d,%d) ModifiedBufIndexToVector [%d] vec=%d, got=%d ",
		start, stop, nn, gotvec );
      gotvec = WkspIndexToVector(nn);  // return (patbuf?) vector num for wkspc vector index
      TR_DEBUG4(PATTERN_TOOL, BIT_28, 0, "RangeMap::FindEmptyRange(%d,%d) WkspIndexToVector [%d] vec=%d, got=%d ",
		start, stop, nn, gotvec );
      gotvec = TranslateVector( nn, &fromBuf );  // why didnt this work? dunno, dont care
      TR_DEBUG6(PATTERN_TOOL, BIT_28, 0, "RangeMap::FindEmptyRange(%d,%d) TranslateVector [%d] vec=%d, got=%d, fromBuf=%d",
		start, stop, nn, nn,  gotvec, fromBuf );
#endif

    }

  if ( fromBuf == 0 && *srt > 0 )  // end of line and empty
    // if ( gotvec == -1 && *srt > 0 )  // end of line and empty
    {
      *stp = start + nn;
      TR_DEBUG8(PATTERN_TOOL, BIT_28, 0,
		"RangeMap::FindEmptyRange(%d,%d) (%d,%d)eof, QueryVector[%d] vector=%d, gotvec=%d, fromBuf=%d",
		start, stop, *srt, *stp, nn, start+nn, gotvec, fromBuf );
      return true;  // and bail
    }

  return false;
}


/** Access routines for source vector in a range start, which codes both
 vector index AND source type (the modified-data buffer vs the workspace).
*/
static inline int isModRange(rangeStart *range)
{
    return range->sourceVec < 0;
}

static inline int isEndRange(rangeStart *range)
{
    return range->sourceVec == END_RANGE;
}

static inline int sourceVecOf(rangeStart *range)
{
    return range->sourceVec >= 0 ? range->sourceVec : - range->sourceVec - 1;
}

static inline void setSourceVec(rangeStart *range, int vector,
	int sourceIsModBuf)
{
    range->sourceVec = sourceIsModBuf ? -1 - vector : vector;
}
