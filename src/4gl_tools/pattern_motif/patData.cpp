////////////////////////////////////////////////////////////////////////////////////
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
//
// The PatternData object interfaces the combination of the envision pattern
// objects TIPattern and PatternLV and the pattern tool's PatternBuffer (which
// handles locally stored modified pattern data before it is written back to
// the workspace), and provides additional routines for reading, writing, and
// manipulating pattern data.
//
//
// in the UDIG project, direct access to the pattern system is removed, it
// must all be done thru GenericAccess servants.
//

#include <tester_config.h>
#include <string.h>
#include <stdlib.h>
#include <PatternGroup.hxx>
#include "pt.hxx"
#include "patData.hxx"
#include "util.hxx"
#include <PatternExtRef.hxx>
#include <EVO_ExternalRef.hxx>
#include <TestProg_Stage3.hxx>
#ifndef TRIGGERREFID_HXX
    #include <TriggerRefId.hxx>
#endif

void UpdateStatus ( const char* string ); //86643 5/12/2004 VG
void AlertStatus (const char* string ); //86643 5/12/2004 VG

static Boolean convertSelectionCB(Widget w,
				  Atom *selType,
				  Atom *target,
                                  Atom *type,
				  XtPointer *value,
				  unsigned long *length,
				  int *format);
static void loseSelectionCB(Widget w,
			    Atom *selType);
static char *emptyAllocatedString();
static inline const char *nullToBlank(const char *string);
static char *strDup(const char *stringToCopy);


static const char *fieldStr ( int pdf ) //enum PatDataField
{
  if ( pdf == PDFV_INDEX) return "INDEX";          // 0 Index data field
  if ( pdf == PDFV_LABEL) return "LABEL";          // 1 Label data field
  if ( pdf == PDFV_HEADER) return "HEADER";         // 2 ascii representation of signal header id number
  if ( pdf == PDFV_WFREF) return "WFREF";          // 3 WFRef data field
  if ( pdf == PDFV_MICRO) return "MICRO";          // 4 Microinstructions data field
  if ( pdf == PDFV_DSP) return "DSPREF";            // 5 DSPRef data field
  if ( pdf == PDFV_SYNC) return "SYNCREF";           // 6 SyncRef data field
  if ( pdf == PDFV_COMMENT) return "COMMENT";        // 7 Vector Comment data field
  if ( pdf == PDFV_COMMENT_BEFORE) return "COMMENT_BEFORE"; // 8 comment before vector data field
  if ( pdf == PDFV_COMMENT_AFTER) return "COMMENT_AFTER";  // 9 comment after vector data field
  if ( pdf == PDFV_VECTOR) return "VECTOR";         // 10 Vector Data field
  if ( pdf == PDFV_ALL_FIELDS) return "ALL_FIELDS";     // 11 All data fields
  if ( pdf == PDFV_NO_FIELD) return "NO_FIELD";        // 12 no data field
  return "BAD_FIELD";
}

static const char *commentStr ( int vct )
{
  switch (vct)  /// a surrogate for EV_VectorCommentType
    {
    case COMMENT_FOR_DUMMY_VECTOR: return "FOR_DUMMY_VECTOR"; break; // dummy enum to hide newlines as 0
    case COMMENT_BEFORE_VECTOR: return "BEFORE_VECTOR"; break; //has to start at 1, since the comment type
    case COMMENT_AT_VECTOR:  return "AT_VECTOR"; break;    //will be encoded as first character of the
    case COMMENT_AFTER_VECTOR:  return "AFTER_VECTOR"; break; //comment string, and 0 is a newline
      // The following types are to support MultiState/MuxMode pattern only
      // They should only be used by the EVP_VectorGroup class
    case COMMENT_NEW_VEC_DUMMY: return "NEW_VEC_DUMMY"; break; // unused, added for completeness
    case COMMENT_NEW_VEC_BEFORE:  return "NEW_VEC_BEFORE"; break; // unused, added for completeness
    case COMMENT_NEW_VEC_AT :  return "NEW_VEC_AT"; break;   // unused, added for completeness
    case COMMENT_NEW_VEC_AFTER: return "NEW_VEC_AFTER"; break;  // unused, added for completeness
    default: return ""; break;
    }
  return "BAD_COMMENT";
}


/** PatternData ctor
*/
PatternData::PatternData( const char* tag, int domain )
  :
  //  EVO_TIPattern *m_tiPattern; PatternLV *m_patternLV; former data sources
  m_domainNumber(domain), ///< domain number (was m_segmentNumber )
  m_tilvMap(),               ///< array of ranges for "virtual" tipatternlv
  m_tilvBuf(0, 32000),       ///< Text buffer which holds the virtual tipatternlv
  m_rangeMap(),              ///< array of user edits to the pattern data
  m_modBuf(0, 32000),        ///< Text buffer which holds the user's modifications until saved
  m_loadAddress(0),	     ///< Address where the pattern is loaded
  m_hdrData(NULL),               ///< Hidden signal information  HeaderDataList
  m_sel(),  	             ///< Primary selection information
  m_nModifyProcs(),          ///< number of modify-redisplay procs attached
  m_modifyProcs(NULL),       ///< procedures to call when pattern is modified to redisplay contents
  m_cbArgs(NULL),            ///< caller arguments for modifyProcs above
  m_selOwnerWidget(NULL),    ///< Widget designated as owner for X primary selection, for selections in this object
  m_lastFailVectorCheck(-1), ///< Cached failure information for IsFailVector
  //152653 removed   m_lastFailVectorFromLog(),
  m_lastFailVectorMap(NULL),
  m_lastFailVectorWFRef(0),
  m_lastFailVectorMicro(0),
  m_lastFailVectorLabel(0),
  m_lastFailEventMap(NULL),  ///< MSC
  m_lastFailDspMap(NULL),
  m_fieldDirtyFlags(0),
  m_tilv_draw(0), // flag to determine if its safe to draw tilv data
  m_tag(tag),          // internal tag name
  num_vectors_per_group(1),
  m_cv(-1), m_cf(-1),   ///< vector,field,pos cached
  m_tovalidate(), ///< array of fields to validate
  m_valBuf(), ///< buffer of vectors that failed validate
  m_valMap(),  ///< map of failing vector data
  m_validateProc(NULL), ///< procedures to call when pat is modified and needs validation
  m_vcbArg(NULL), ///< caller arguments for validateProc
  m_seview(), ///< array of small editor row views
  m_field_modified(-1),  // returns field number that has edits, or -1 for none. 152249
  m_label_db()  // 152895 edit label database. 
{
  m_tilvMap.MapWkspVectors(0);  // pattern layer
  m_rangeMap.MapWkspVectors(0); // edit layer

  TR_DEBUG5(PATTERN_TOOL, BIT_10, 0, "PatternData %s %x ctor, m_rangeMap = %x, m_tilvMap = %x, domain = %d\n",
	    m_tag.c_str(), this, &m_rangeMap, &m_tilvMap, m_domainNumber );
}

PatternData::~PatternData ()  // dtor 152653
{
  for(int nn=0; nn<m_nModifyProcs; nn++)
    {
      m_modifyProcs[nn] = NULL;
      m_cbArgs [nn] = NULL;
    }
  m_nModifyProcs = 0;
  delete [] m_modifyProcs;
  delete [] m_cbArgs;
  m_modifyProcs = NULL;
  m_cbArgs = NULL;

  m_hdrData = NULL;
  m_selOwnerWidget = NULL;
  m_lastFailVectorMap = NULL;
  m_lastFailVectorMap = NULL;
  m_lastFailEventMap = NULL;
  m_lastFailDspMap = NULL;
  m_validateProc = NULL;
  m_vcbArg = NULL;

}


const char *PatternData::get_tag()  ///< return which editor this is
{
  return m_tag.c_str();
}

HeaderDataArray *PatternData::GetHeaderDataArray(int domain) // 149542
{
  if (m_hdrData) return m_hdrData->GetHeaderDataArray(domain);
  return NULL;
}

const HeaderDataArray *PatternData::GetHeaderDataArray(int domain) const // 149542
{
  if (m_hdrData) return m_hdrData->GetHeaderDataArray(domain);
  return NULL;
}


void PatternData::RegisterHeaderData ( HeaderDomainArray *hdd, HeaderDataArray *hda ) // get the header data array singelton
{
  m_hdrData = hdd;

  if ( hda == NULL)
    {
      hda = new HeaderDataArray; // 149542 auto-generate HeaderDataArray for this domain
    }

  if (m_hdrData)
    m_hdrData->AddHeaderData( m_domainNumber, hda );  // stuff in a HeaderData
}


/** Open an existing pattern by name. If there is an existing pattern (even
 a modified one) already open, dump it without asking.  Returns True if
 the new pattern was successfully attached.

 @warning [PORT] References the EVO_TIPattern and the PatternLV, not to mention
 EVP_PatternGroup, m_loadAddress, other things.
*/
int PatternData::AttachExistingPattern(const char *patName )
{
  TR_DEBUG2(PATTERN_TOOL, BIT_10, 0, "PatternData::AttachExistingPattern `%s` (%s,%d)",
	    m_tag.c_str(), patName?patName:"NULL"  );

  ClearToValidate(); // clears list of to validate items.
  ClearValidated(); // clears list of validated items.

  int nOldVectors =  0; //NVectors();
  if(m_modBuf.NVectors() != 0 ) // && patternLV != m_patternLV)
    m_modBuf.Erase();

    // Update the display
    if(nOldVectors > 0) {
        cancelSelection();
        callModifyCBs(0, 0, 0, INT_MAX, m_modBuf.GetAllField(), 0, 0, 0, 0,"");
    }

    // Set up the range map for the new pattern
    int nNewVectors = 0;
    m_rangeMap.MapWkspVectors(nNewVectors);
    m_fieldDirtyFlags = 0;


   // Update the display
    cancelSelection();
    callModifyCBs(0, NVectors(), nOldVectors, 0, m_modBuf.GetAllField(), 0, 0, 0, 0, "");


    // Update the display
    cancelSelection();
    callModifyCBs(0, NVectors(), nOldVectors, 0, m_modBuf.GetAllField(), 0, 0, 0, 0,"");

    SetPatternLoaded(); // the pattern IS loaded

    return(TRUE);
}

/** Close out the current pattern, dumping any changes.
    @warning [PORT] References the EVO_TIPattern and the PatternLV
*/
void PatternData::Clear()
{
  TR_DEBUG2(PATTERN_TOOL, BIT_10, 0, "PatternData::Clear() domain[%d] `%s`", m_domainNumber, m_tag.c_str() );
   // SetPatternUnloaded(); // m_loadAddress = 0;

    m_tilvBuf.Erase();
    m_tilvMap.MapWkspVectors(0);

    //// m_domainNumber = DEFAULT_DOMAIN;  // should this be reset? NO NONONONONONO
    m_lastFailVectorCheck = -1;

    // Clear the buffer and range map

        // dont need to do this,   int nOldVectors = NVectors();
    m_modBuf.Erase();
    m_rangeMap.MapWkspVectors(0);
    m_fieldDirtyFlags = 0;

    // Update the display
    cancelSelection();

    PosCache( -1, -1 ); // 151324 reset the cache pos
    ClearToValidate(); // clears list of to validate items.
    ClearValidated(); // clears list of validated items.
    label_clear();  // 152895 clear label db
    m_tilv_draw = 0;

#if 0  // removed in UDIG, cause an extra undo event!
    callModifyCBs(0, 1, nOldVectors, 0, m_modBuf.GetAllField(), 0, 0, 0, 0, "");
#endif

}

/** Discard all changes represented in the modified buffer, and re-map to
 the workspace-version of the pattern.  If expectIdentical is true, assume
 that the modified data buffer held the same content as the workspace (as
 it would if this were called as a result of undoing all changes), and
 don't report deletions and insertions to the callbacks.
*/
void PatternData::DiscardModified(int expectIdentical)
{
  TR_DEBUG2(PATTERN_TOOL, BIT_10, 0, "PatternData::DiscardModified(%d) `%s`",
	  expectIdentical, m_tag.c_str()  );
    m_lastFailVectorCheck = -1;

    // Clear the buffer and range map
    int nOldVectors = NVectors();
    m_modBuf.Erase();

    // Set up the range map for the new pattern, and if empty, give it an
    // initial empty vector where the user can type
    //  was m_patternLV->GetPatternSize();
    int nNewVectors = m_tilvMap.NVectors();

    TR_DEBUG4(PATTERN_TOOL, BIT_10, 0, "PatternData::DiscardModified(%d) old=%d, current=%d    `%s`",
	      expectIdentical,  nOldVectors, nNewVectors, m_tag.c_str() );

    m_rangeMap.MapWkspVectors(nNewVectors);
    m_fieldDirtyFlags = 0;
    if(nNewVectors == 0)
      insertInitialEmptyVector();

    // Update the display (note that the deletedText entry is quite incorrect,
    // under the assumption that this action is special and can not be undone)
    if(expectIdentical) {
        callModifyCBs(0, 0, 0, NVectors(), m_modBuf.GetAllField(), 0, 0, 0, 0, "");
    }
    else {
        cancelSelection();
        callModifyCBs(0, NVectors(), nOldVectors, 0, m_modBuf.GetAllField(), 0, 0, 0, 0, "");
    }
}

void  PatternData::ChangeDomain( int domain_number ) // 152653 re-domain as necessary
{
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::ChangeDomain (%d) was %d   `%s`",
	    domain_number, m_domainNumber, m_tag.c_str()  );
  m_domainNumber = domain_number;  // change the number
  // do any updates necessary
}

HeaderData *PatternData::GetHeaderData(HeaderHandle id)
{
  const HeaderDataArray *hda = GetHeaderDataArray( m_domainNumber );
  //  printf ( "PatternData::GetHeaderData(%d) domain[%d] hda = %p hd=%p  %s\n", id, m_domainNumber, hda, hda?(hda->GetHeader(id)):NULL, m_tag.c_str() );
  if (hda)
    return hda->GetHeader(id);
  return NULL;
}



// bit encode changed field numbers
#define BIT_NO_FIELD       0x0000
#define BIT_INDEX          0x0001 // 0 Index data field
#define BIT_LABEL          0x0002 // 1 Label data field
#define BIT_HEADER         0x0004 // 2 ascii representation of signal header id number
#define BIT_WFREF          0x0008 // 3 WFRef data field
#define BIT_MICRO          0x0010 // 4 Microinstructions data field
#define BIT_DSP            0x0020 // 5 DSPRef data field
#define BIT_SYNC           0x0040 // 6 SyncRef data field
#define BIT_COMMENT        0x0080 // 7 Vector Comment data field
#define BIT_COMMENT_BEFORE 0x0100 // 8 comment before vector data field
#define BIT_COMMENT_AFTER  0x0200 // 9 comment after vector data field
#define BIT_VECTOR         0x0400 // 10 Vector Data field
#define BIT_ALL_FIELDS     0x0FFF // 11 All data fields

int PatternData::compare_vectors ( int vec ) ///< compare modbuf vs tilv vector strings, returns changed fields
{
  int val = BIT_NO_FIELD;
  int fromMBuf=0, fromTBuf=0;
  int transVec = m_rangeMap.TranslateVector(vec, &fromMBuf); // could be anywhere...
  int tilvVec = m_tilvMap.TranslateVector(vec, &fromTBuf);   // expect 1:1 mapping or not present

  TR_DEBUG6(PATTERN_TOOL, BIT_10, 0,  "compare_vectors(%d) mod(%d,%d) tilv(%d,%d) mapped=%d",
	    vec,fromMBuf,transVec, fromTBuf, tilvVec, fromMBuf + fromTBuf );

  if (!fromMBuf || !fromTBuf) // see if vectors are currently mapped
    {
      return BIT_ALL_FIELDS;  // if not, return 0, assume all have changed.
    }

//    printf ( "   m_modBuf[%d]=", transVec );
//      m_modBuf.DebugDumpVectors (1,transVec, transVec+1);
//      printf ( "  m_tilvBuf[%d]=", tilvVec );
//    m_tilvBuf.DebugDumpVectors (1, tilvVec, tilvVec +1);
//      printf ( "\n\n" );

  const char *mvecstr = m_modBuf.GetVectors (transVec, transVec+1);
  const char *tvecstr = m_tilvBuf.GetVectors (tilvVec, tilvVec+1);

  // have both strings, check each field
  int nn = 0;
  if ( strcmp (mvecstr, tvecstr) == 0 ) // they are equal, wtf.
    {
      delete [] mvecstr;
      delete [] tvecstr;
      return BIT_NO_FIELD;
    }
  else // are different, find out how...
    {
      int mlen = strlen(mvecstr);
      int tlen = strlen(tvecstr);
      std::vector <std::string> mfields;
      std::vector <std::string> tfields;
      int nn=0, fn=0;

      mfields.resize(12);
      tfields.resize(12);

      for ( nn=0; nn<mlen; nn++ ) // walk the \2 fields and unpack fields.
	{
	  if ( mvecstr[nn] == '\2' ) fn++;
	  else if ( mvecstr[nn] == '\1' ) ; // were done
	  else
	    mfields[fn].push_back ( mvecstr[nn] );
	}

      fn=0;
      for ( nn=0; nn<tlen; nn++ ) // walk the \2 fields and unpack fields.
	{
	  if ( tvecstr[nn] == '\2' ) fn++;
	  else if ( tvecstr[nn] == '\1' ) ; // were done
	  else tfields[fn].push_back ( tvecstr[nn] );
	}

      for ( nn=0; nn<mfields.size(); nn++ )
	{
	  //  printf ( "compare_vectors(%d) field[%10s]  %04X = `%s` vs `%s`\n",   vec,  fieldStr(nn), (1 << nn),  mfields[nn].c_str(), tfields[nn].c_str() );
	  if ( mfields[nn].compare(tfields[nn]) != 0  )
	    {
	      val |= 1 << nn;  // fail
	    }
	}

      //   printf ( "compare_vectors() fails = %X\n\n", val );

      delete [] mvecstr;
      delete [] tvecstr;
      return val;
    }

  return val;
}

int PatternData::changed_vectors ( int vec ) ///< returns changed fields for vector 154717
{
  int fromMBuf=0;
  int transVec = m_rangeMap.TranslateVector(vec, &fromMBuf); // could be anywhere...
  
  if (!fromMBuf) // see if vectors are currently mapped
    {
      return BIT_ALL_FIELDS;  // if not, assume all have changed.
    }

  const char *mvecstr = m_modBuf.GetVectors (transVec, transVec+1); 
  int mlen = strlen(mvecstr);
  std::vector <std::string> mfields;
  int nn=0, fn=0, val = BIT_NO_FIELD; 
  mfields.resize(12);
  for ( nn=0; nn<mlen; nn++ ) // walk the \2 fields and unpack fields.
    {                         
      if ( mvecstr[nn] == '\2' ) fn++; 
      else if ( mvecstr[nn] == '\1' ) ; // were done
      else 
	mfields[fn].push_back ( mvecstr[nn] ); 
    }
  for ( nn=0; nn<mfields.size(); nn++ ) // see what fields have content 
    {
      if ( !mfields[nn].empty() )
	val |= 1 << nn;
    }
  delete [] mvecstr;
  return val;  
}


/**
   Write back all pattern-changes to the workspace.  Returns PD_SUCCESS if
   successful, otherwise returns one of PD_MISSING_HEADER, PD_INVALID_HEADER,
   PD_BAD_FORMAT, or PD_DUPLICATE_LABEL, as the function value, and sets
   failVector to the vector where the error occured.
*/
int PatternData::UpdateWorkspace(int *failVector, std::vector<mapTransport> &positions, std::vector<vecTransport> &vctrs )
{
     // Check for format errors and missing/illegal headers in modified vectors
    int transStart = 0, transEnd = 0, fromModBuf = 0, index = -1;
    int action_count = 0, total_action_count; // To give use status updates during workspace update.
    char stmsg[128];
    boolean labels_modified = FALSE;
    int last_rmi = 0;  // 151634 last rangemap index encoded

    TR_DEBUG3(PATTERN_TOOL, BIT_11, 0, "PatternData::UpdateWorkspace() `%s`, numvalidatedbad=%d, failVector=%d",
	      m_tag.c_str(), NumValidatedBad(),  *failVector );

#ifdef REFACTOR_ME

    // check pattern size errors
    if(m_patternLV->GetPatternType().GetDataRatio() == EVP_ExecuteNormal) {
        if(m_patternLV->GetPatternType().GetPatternContent() == EV_DPM_PAT) {
	  if(m_rangeMap.NVectors() < EV_MIN_DPM_VECTORS) {   //EV_MIN_DPM_VECTORS==16, is this still a valid check?
	        return(PD_INVALID_DPM_VECTOR_NUMBER);
	    }
	}
	if(m_patternLV->GetPatternType().GetPatternContent() == EV_CPM_PAT || m_patternLV->GenericCpmPattern()) {
	  if(m_rangeMap.NVectors() > EV_MAX_CPM_SIZE) {  //EV_MAX_CPM_SIZE==4096, is this still a valid check?
	        return(PD_INVALID_CPM_VECTOR_SIZE);
	    }
	}
	  if(m_patternLV->GetPatternType().GetPatternContent() == UTL_KAP_PAT) {
	    if(m_rangeMap.NVectors() > PatternLV::GetMaxKAPVectors ()) {  // changes depending on tester type, 0,64,256 et al...
		  return(PD_INVALID_KAP_VECTOR_NUMBER);
	      }
	  }
    }
    int vectors_per_group = NVectorsPerGroup();
    if (m_rangeMap.NVectors() % vectors_per_group != 0) {
      //        *failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
	return (PD_INVALID_EVX_NUM_VECTORS);
    }
#endif



    while(m_rangeMap.TranslateRange(0, m_rangeMap.NVectors(), &index,
                                    &transStart, &transEnd, &fromModBuf))
      {
	last_rmi = index;  // 151634 get last rangemap index encoded

        // Count up total update actions
        action_count++;
        if((action_count % 10) == 0) {
	  sprintf(stmsg, "Total Update Actions To Process: %d", action_count );
	  UpdateStatus(stmsg);
        }


    TR_DEBUG7(PATTERN_TOOL, BIT_6, 0, "PatternData::UpdateWorkspace() Action[%d] vecs=%d,indx=%d,srt=%d,end=%d(%d),mod=%d",
	      action_count, m_rangeMap.NVectors(),index,transStart,transEnd,transEnd-transStart, fromModBuf );

        /// \todo FIXME this really has to be fixed to know what the heck is being
	  /// updated
          if(!fromModBuf)  // not modified, next
            continue;

	  // walk thru m_modbuf by indexes
	  for(int modV=transStart; modV<transEnd; modV++)
	    {
	      int hdrID = m_modBuf.GetHeaderID(modV);

	      // CHECK local vector has a valid header
	      if(hdrID == NULL_HEADER_HANDLE) {
		*failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
		return(PD_MISSING_HEADER);
	      }
	      // in UDIG this is now checkeing to see if its not NULL_HEADER_HANDLE
	      // if(!ValidateHeader(hdrID)) {
	      //    *failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
	      //    return(PD_INVALID_HEADER);
	      // }

	      HeaderData *hdr = GetHeaderData(hdrID);
	      char *vectorString = m_modBuf.GetField(modV, m_modBuf.GetVectorField());
	      // printf ("modvec[%d]%d vector=`%s`\n", modV,  m_rangeMap.ModifiedBufIndexToVector(modV), vectorString );
	      if ( vectorString == NULL || strlen (vectorString) == 0 ) // 153038 dont let empty vector go to the servant
		{
		  *failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
		  delete [] vectorString;
		  return(PD_BAD_FORMAT);
		} 

	      char *wfRefString =  m_modBuf.GetField(modV, PDFV_WFREF);
	      // printf ("modvec[%d] wftRef =`%s`\n", modV, wfRefString );
	      if(wfRefString[0] == '\0') {

#ifdef REFACTOR_ME
		//CHECK if no entered wftref, AND no default wftref, then the local vector is bad.
                const char *defaultWftRef = m_patternLV->GetDefaultWaveformRef();
                if(defaultWftRef == NULL) {
		  *failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
		  delete [] vectorString;
		  delete [] wfRefString;
		  return(PD_MISSING_WFTREF);
                }
		m_modBuf.ReplaceField(modV, PDFV_WFREF, defaultWftRef);
                delete [] wfRefString;
                wfRefString = strDup(nullToBlank(defaultWftRef));// 81770 01-20-2004 MEM
#else
                delete [] wfRefString;
#endif
	      }

#ifdef REFACTOR_ME
	      EVO_WFTable *wfTable = WFRefToWFTable(wfRefString);
	      delete [] wfRefString;
#endif

	      //CHECK syncref field, if not empty, it must only have T's and I's
	      if(!m_modBuf.FieldIsEmpty(modV, m_modBuf.GetEventField())) // Event/TriggerRef MSC
		{
		  char *eventString = m_modBuf.GetField(modV, m_modBuf.GetEventField());
		  if(eventString)
		    {
		      int nn=0, badch = 0, len = strlen (eventString);
		      // check to see if we have bad things in the string
		      for( nn=0; nn<len; nn++)
			if(! (eventString[nn] == 'T' || eventString[nn] == 't'
			      ||  eventString[nn] == 'R' || eventString[nn] == 'r' // 152591 Rr support
			      ||  eventString[nn] == ' ' )) badch = 1;
		      delete [] eventString;
		      if( badch > 0 ) // incorrect char detected, tell it like it is...
			{
			  *failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
			  delete [] vectorString;
			  return(PD_BAD_FORMAT);
			}
		    }
		}

	      //CHECK dspref field, if not empty, it must only have 'BEHNS' chars
	      if( !m_modBuf.FieldIsEmpty(modV, m_modBuf.GetDSPField()))
		{
		  char *dspString = m_modBuf.GetField(modV, m_modBuf.GetDSPField());
		  if(dspString)
		    {
		      int nn=0, badch = 0, len = strlen (dspString);
		      // check to see if we have bad things in the string
		      for( nn=0; nn<len; nn++)
			if(! (dspString[nn] == 'S' || dspString[nn] == 's'
			      ||  dspString[nn] == 'H' || dspString[nn] == 'h'
			      ||  dspString[nn] == 'N' || dspString[nn] == 'n'
			      ||  dspString[nn] == 'B' || dspString[nn] == 'b'
                              ||  dspString[nn] == 'E' || dspString[nn] == 'e'
                              ||  dspString[nn] == 'A' || dspString[nn] == 'a'
			      ||  dspString[nn] == ' ' )) badch = 1;
		      delete [] dspString;
		      if( badch > 0 ) // incorrect char detected, tell it like it is...
			{
			  *failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
			  delete [] vectorString;
			  return(PD_BAD_FORMAT);
			}
		    }
		}

	      //CHECK microcode field, if not empty, must not be on a synthetic vector (xn)
	      if(!m_modBuf.FieldIsEmpty(modV, m_modBuf.GetMicroField())) {
		if(IsSynthVector(m_rangeMap.ModifiedBufIndexToVector(modV))) {
		  *failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
		  delete [] vectorString;
		  return(PD_MICRO_ON_SYNTH);
		   
		}

		char *microString = m_modBuf.GetField(modV, m_modBuf.GetMicroField());

#ifdef REFACTOR_ME
		//CHECK microcode field,on a scan vector???
		if(!IsScanVector(m_rangeMap.ModifiedBufIndexToVector(modV))) {
		  if(!m_patternLV->ValidateMicroInst(microString)) {
		    *failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
		    delete [] vectorString;
		    delete [] microString;
		    return(PD_INVALID_MICRO);
		  }
		}
		else {
		  //CHECK microcode field, should not have one on a background vector
		  if(!m_patternLV->IsValidBackgroundId(microString)) {
		    *failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
		    delete [] vectorString;
		    delete [] microString;
		    return(PD_INVALID_BACKGROUND);
		  }
		}
#endif
		delete [] microString;
	      }

	      //CHECK label field, if not empty, must not be on a synthetic vector (xn)
	      if(!m_modBuf.FieldIsEmpty(modV, m_modBuf.GetLabelField()) &&
		 IsSynthVector(m_rangeMap.ModifiedBufIndexToVector(modV))) {
                *failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
		delete [] vectorString;
                return(PD_LABEL_ON_SYNTH);
	      }
	      const char *failMap = NULL;

	      //CHECK scan vector pin data for something???
	      if(hdr && hdr->IsScanHeader()) {
                int scanChainLengths[MAX_SCAN_PINS], scanNSignals = 0;
                fetchScanDataFromHeader( hdrID, &scanNSignals, scanChainLengths);
#ifdef REFACTOR_ME
                failMap = hdr->CheckVectorFormat(vectorString,
                                                 wfTable, m_patternLV,
                                                 scanChainLengths, scanNSignals);
#endif
	      }
#ifdef REFACTOR_ME
	      else
		//CHECK vector pin data for valid chars
                failMap = hdr->CheckVectorFormat(vectorString, wfTable, m_patternLV);
#endif
	      delete [] vectorString;
	      if(failMap != NULL) {
                *failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
                return(PD_BAD_FORMAT);
	      }

	      // if the local vectors make it thru these rigorous checks,
	      // package them up for a update message to the pattern object
// printf ("   Modified vector[%d(%d)] hdr=%d vec= ", modV, m_rangeMap.ModifiedBufIndexToVector(modV), hdrID );
// m_modBuf.DebugDumpVectors (1, modV, modV+1 );

	      vecTransport *foo = new vecTransport;
	      foo->vec = m_rangeMap.ModifiedBufIndexToVector(modV);
	      foo->mbi = modV; // m_modBuf.GetVectors( modV, modV+1 );
	      foo->chg = compare_vectors ( foo->vec );

	      TR_DEBUG3(PATTERN_TOOL, BIT_6, 0, "PatternData::UpdateWorkspace() vecTransport vec=%d, mbi=%d, chg=0x%X",
			foo->vec, foo->mbi, foo->chg );

	      if (foo->chg > -1 ) // the vectors are the same, ignore it.
		vctrs.push_back ( *foo );
	      else
		delete foo;

	    }
       }


#ifdef REFACTOR_ME

    // CHECK for duplicate labels
    for(int v=0; v<m_modBuf.NVectors(); v++) {
        int nLabels = m_modBuf.GetNumLabels(v);
        for(int i=0; i<nLabels; i++) {
            char *label = m_modBuf.GetLabel(v, i);
            int duplicatesInModBuf = m_modBuf.CountMatchingLabels(label) > 1;

            int phase = 0;
            int wkspVector = m_patternLV->GetLabelLoc(label, phase);
            int duplicatesInWksp = wkspVector != -1 &&
                                   m_rangeMap.WkspIndexToVector(wkspVector) != -1;
            delete [] label;
            if(duplicatesInModBuf || duplicatesInWksp) {
                *failVector = m_rangeMap.ModifiedBufIndexToVector(v);
                return(PD_DUPLICATE_LABEL);
            }
        }
    }

#endif


    // Go through range map, inserting, modifying, and deleting as indicated.
    // Attempts to re-use vectors which are deleted in the workspace, rather
    // than deleting all the unmapped vectors and inserting new modified
    // vectors.  Too much deleting and inserting fragments the epf file,
    // and currently, there's no way to defragment it.

// m_tilvMap.DebugDump();
// m_rangeMap.DebugDump();

    int tot_del = 0, tot_ins = 0, tot_vec = 0;  // 151634 track the size of the pattern object

    int wkspDelta = 0;
    index = -1;
    int updatePt = 0;
    int creatingFromScratch = false; //UDIG  m_patternLV->GetPatternSize() == 0;
    int creatingNewPat = creatingFromScratch;
    total_action_count = action_count;  // Record total actions

 // printf ("Home on the rangemap() action_count = %d\n", action_count );

    while(m_rangeMap.TranslateRange(0, m_rangeMap.NVectors(), &index,
                                    &transStart, &transEnd, &fromModBuf))
      {
        int nVecs = transEnd - transStart;

 	TR_DEBUG8(PATTERN_TOOL, BIT_11, 0,
		  "PatternData::UpdateWorkspace() Home on the rangemap(%d,%d,%d,%d,%d) rmvecs = %d, last_rmi = %d, tilvec=%d",
		  m_rangeMap.NVectors(), index, transStart, transEnd, fromModBuf, nVecs, last_rmi, m_tilvMap.NVectors() );

        action_count--;
        if(((total_action_count - action_count) % 10) == 0) {
	  sprintf(stmsg, "Workspace Update: Processing: %d of %d actions\n",
		  (total_action_count - action_count), total_action_count);
	  UpdateStatus(stmsg);
        }
        if(fromModBuf)
	  {
	    int nToInsert = Max(0, nVecs - m_rangeMap.NAvailableWkspVectors(updatePt));
	    if(creatingFromScratch && nToInsert != 0)
	      {
		HeaderHandle hdrID = m_modBuf.GetHeaderID(transStart);
#ifdef REFACTOR_ME
		char *wfRef = NULL; // m_modBuf.GetField(transStart, PDFV_WFREF);
		if(m_patternLV->CreateVector(nToInsert, hdrID, wfRef)) {
		  char buffer[1024];
		  sprintf(buffer, "Create of vector(s) failed: %s",
			  patternErrMessage(m_patternLV));
		  AlertStatus(buffer);
		  return(PD_BAD_FORMAT);
		}
		delete [] wfRef;
#endif
		creatingFromScratch = FALSE;
		wkspDelta += (nToInsert - 1);
		nToInsert = 0;
	      }
	    if(nToInsert != 0)
	      {
//  printf ("Home on the rangemap() INSERT VECTORS AT [%d] nToInsert = %d\n", updatePt, nToInsert );
                  mapTransport *mti = new mapTransport;
		  mti->isIns = true;    // true if an insert, otherwise its a delete
		  mti->vec = updatePt;  // vector number of action
		  mti->num = nToInsert; // num
		  positions.push_back ( *mti );
		  tot_ins += nToInsert;  // 151634 track number of inserts to pattern object
#ifdef REFACTOR_ME
		if(m_patternLV->InsertVector(updatePt, nToInsert))
		  {
		    char buffer[1024];
		    sprintf (buffer,"Insert failed: %s",
			     patternErrMessage(m_patternLV));
		    AlertStatus(buffer);
		    *failVector = 0;
		    return(PD_BAD_FORMAT);
		  }
#endif
	      }
	    wkspDelta += nToInsert;
	    boolean new_vectors = creatingNewPat | (nToInsert > 0);
#ifdef REFACTOR_ME
	    m_patternLV->SetLastVecToUpdate(updatePt+transEnd -transStart-1);
#endif
	    int vindex = 0;
	    for(int vv=updatePt, modV=transStart; modV<transEnd; vv++, modV++) {
	      int stat = replaceModVectorInWksp(vv, modV, labels_modified, new_vectors);
	      vindex++;
	      if (stat != PD_SUCCESS) {
		*failVector = m_rangeMap.ModifiedBufIndexToVector(modV);
		return(stat);
	      }
	    }
	  }
        else {
	  if(transStart + wkspDelta < updatePt) {
	    AlertStatus("Range map bad");
	    return(FALSE);
	  }
	  int nToDelete = transStart + wkspDelta - updatePt;
	  if(nToDelete != 0)
	    {
	      // printf ("Home on the rangemap() DELETE VECTORS AT [%d] nToDelete = %d\n", updatePt, nToDelete );
                  mapTransport *mtd = new mapTransport;
		  mtd->isIns = false;   // true if an insert, otherwise its a delete
		  mtd->vec = updatePt;  // vector number of action
		  mtd->num = nToDelete; // num
		  positions.push_back ( *mtd );
		  tot_del += nToDelete; // 151634 track number of deletes to pattern object
#ifdef REFACTOR_ME
	  m_patternLV->DeleteVector(updatePt, nToDelete);
#endif
	    }
	  wkspDelta -= nToDelete;
        }
        updatePt += nVecs;
      }  // end while block

    tot_vec = (m_tilvMap.NVectors()+tot_ins)-tot_del; // 151634 calculate how many vectors are left in the pattern object

    TR_DEBUG10(PATTERN_TOOL, BIT_11, 0,
	       "Home on the rangemap() EOL i=%d, lrmi=%d, rmvecs=%d,   last transEnd=%d, n=%d, wkspDelta=%d, updatePt=%d,   tot_ins=%d,tot_del=%d, tot_vec=%d",
	       index, last_rmi, m_rangeMap.NVectors(),
	       transEnd, m_tilvMap.NVectors()-transEnd, wkspDelta, updatePt,
	       tot_ins, tot_del, tot_vec  );

    if ( index == last_rmi && !fromModBuf && ( tot_vec > m_rangeMap.NVectors()) ) // 151634 act on last vector(s) deletion
      {
	// printf ("Home on the rangemap() DELETE END VECTORS AT [%d] nToDelete = %d\n", m_rangeMap.NVectors(), tot_vec - m_rangeMap.NVectors()  );
	mapTransport *mtd = new mapTransport;
	mtd->isIns = false;   // true if an insert, otherwise its a delete
	mtd->vec = m_rangeMap.NVectors();  // vector number of action
	mtd->num = tot_vec - m_rangeMap.NVectors(); // num
	positions.push_back ( *mtd );
	TR_DEBUG4(PATTERN_TOOL, BIT_11, 0,
		  "Home on the rangemap() cleanup DEL i=%d lrmi=%d, atvec=%d, n=%d", index, last_rmi, m_rangeMap.NVectors(), tot_vec - m_rangeMap.NVectors() );
      }

    
    // look thru positions array for inserts, and if any vctrs fall in those ranges, re-examine change flags
    // because you can copy/paste onto the same vector, and fool the change flags 154717
    int ni=0, nv=0;
    for ( ni=0; ni<positions.size(); ni++)
      {
	TR_DEBUG4(PATTERN_TOOL, BIT_17, 0, "PatternData::UpdateWorkspace() mtd[%d]  %s  %d-%d", ni, positions[ni].isIns?"INS":"DEL", positions[ni].vec, positions[ni].vec+positions [ni].num );
	if ( positions[ni].isIns ) // only on inserts
	  {
	    for (nv=0; nv<vctrs.size(); nv++) // check to see if the vector fall within the insert range
	      {
		if ( vctrs[nv].vec >= positions[ni].vec && vctrs[nv].vec < positions[ni].vec+positions[ni].num )
		  {
		    TR_DEBUG4(PATTERN_TOOL, BIT_17, 0, "PatternData::UpdateWorkspace()     vec[%d] %d (%d) change %d falls in INS region", nv,  vctrs[nv].vec, vctrs[nv].mbi, vctrs[nv].chg );
		    vctrs[nv].chg = changed_vectors ( vctrs[nv].vec ); // assert the filled in fields as changed fields 154717
		  }
	      }
	  }
      }
    
#ifdef REFACTOR_ME

    int vectorsLeft = m_patternLV->GetPatternSize() - updatePt;
    if(vectorsLeft > 0)
      m_patternLV->DeleteVector(updatePt, vectorsLeft);
    else if(vectorsLeft < 0)
      AlertStatus("Pattern size doesn't agree with mods");

    if(m_patternLV->GetPatternType().GetPatternContent() == UTL_KAP_PAT) {
      int status = m_patternLV->CheckInvalidKapAlias();
      if(status == -1) {
	return(PD_INVALID_KAP_WFT_REF);
      }
      if(status == -2) {
	return(PD_INVALID_KAP_ALIAS);
      }
    }

    if(m_patternLV->GetPatternType().GetPatternContent() == EV_CPM_PAT || m_patternLV->GenericCpmPattern()) {
      int startAddr = 0;
      int status = m_patternLV->CheckInvalidINITMicroInst (startAddr);
      if(status == TRUE)
	return(PD_INVALID_INIT_POSITION);
    }

    // Clear the modified buffer, reset the range map.
    m_modBuf.Erase();
    m_rangeMap.MapWkspVectors(updatePt);
    m_fieldDirtyFlags = 0;

    // Force a redraw to highlight any weird changes that may have happened,
    // and to show wfrefs which may have been filled in from the default.
    callModifyCBs(0, 0, 0, INT_MAX, m_modBuf.GetAllField(), 0, 0, 0, 0, "");

    // Notify other pattern tools of modification (done here, rather than in
    // the TIPattern object, because one single update is preferable to one
    // for every change)
    IgnoreNotify = TRUE;
    m_tiPattern->Notify(EV_TI_PATTERN, EV_TIPAT_NT_MODIFY, 0, 0);

    if (labels_modified)
      m_patternLV->LabelUpdateComplete();

    IgnoreNotify = FALSE;
 
#endif

    int nvb = NumValidatedBad();
    if ( nvb > 0 )  // dont update with bad information, ever.
      {
	int vv=0;
	std::vector<int> badvecs;
	for ( vv=0; vv<NumValidated(); vv++)
	  {
	    TR_DEBUG8 (PATTERN_TOOL, BIT_11, 0, 
		      "PatternData::UpdateWorkspace() [%d] vec=%d, bad=%d L%d W%d M%d V`%s` L%d ",
		       vv,
		       GetValidatedIndex(vv).vector,
		       GetValidatedIndex(vv).isbad,
		       GetValidatedIndex(vv).badLabel,
		       GetValidatedIndex(vv).badWFRef,
		       GetValidatedIndex(vv).badMicro,
		       GetValidatedIndex(vv).vectormap.c_str(),
		       GetValidatedIndex(vv).labelInPattern );
	    
	    if ( GetValidatedIndex(vv).isbad > 0 )
	      {
		badvecs.push_back (  GetValidatedIndex(vv).vector );
		if ( badvecs.size() > 8 ) break;  // only collect the 1st 8...
	      }
	  }

	*failVector = -1;  // 153059 start with a really low number.

	char tempnum[64];
	std::string vstr;
	for ( vv=0; vv<badvecs.size(); vv++)
	  {

	    if ( *failVector == -1 ) *failVector = badvecs[vv]; // 153059 initialize value
	    if ( *failVector > badvecs[vv] ) // 153059 error state does not highlight problematic row
	      *failVector = badvecs[vv];     // 153059 get the lowest failing vector number

	    sprintf (tempnum,"%d", badvecs[vv] );
	    vstr.append ( tempnum );
	    if (vv<badvecs.size()-1)  vstr.append ( ", " );
	  }

 	sprintf(stmsg, "There are %d unresolved pattern issues on vectors %s", nvb, vstr.c_str() );
	TR_DEBUG3(PATTERN_TOOL, BIT_6, 0, "PatternData::UpdateWorkspace() `%s` domain[%d] failed : `%s`", m_tag.c_str(), m_domainNumber, stmsg );
 	UpdateStatus(stmsg);
	
	if ( TR_DEBUG ( LWF_TOOL, BIT_7, 0 ) )
	  { 
	    DebugDumpValidation();  // DEBUG dump state of validation structures
	  }
	
  	return(PD_BAD_FORMAT);
      }

    return(PD_SUCCESS);
}

/** Return true if a pattern is currently loaded
    this is a really antiquated and almost useless
    test to see if a pattern is loaded...
    VG changed it to look at the virtual pattern existance
 */
int PatternData::PatternLoaded() const
{
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::PatternLoaded() `%s` = %s now  m_loadAddress=%d ",
	    m_tag.c_str(), m_tilvMap.NVectors() > 0 ?"true":"false", m_loadAddress );
  if ( m_loadAddress > 0 ) return true;
  return false;
}

void PatternData::SetPatternLoaded()  ///< api to set the flag to say if the pattern was loaded
{
  m_loadAddress = 42;
}

void PatternData::SetPatternUnloaded()  ///< api to unset the flag to say if the pattern was loaded
{
  m_loadAddress = 0;
}


/** Return modification status of the currently loaded pattern
 */
int PatternData::IsModified() const
{
     TR_DEBUG8(PATTERN_TOOL, BIT_10, 0, "PatternData::IsModified() %p %s domain[%d]  %p  1[rm_im=%s], 2[rm_v=%d, mb_v=%d, mb_ve=%s]\n",
	       this, m_tag.c_str(), m_domainNumber,
	       &m_rangeMap,
	       m_rangeMap.IsModified() ? "T":"f",
	       m_rangeMap.NVectors(),m_modBuf.NVectors(), m_modBuf.VectorIsEmpty(0)?"T":"f" );

    // Mapped directly to workspace?
    if(!m_rangeMap.IsModified())
        return(False);

    // Single empty vector left so user can type
    if(m_rangeMap.NVectors() == 1 && m_modBuf.NVectors() == 1 &&
       m_modBuf.VectorIsEmpty(0))
        return(False);

    return(True);
}


/**
   Designate a widget to be X selection owner for selections made in this
   PatternData object.  The only requirement of the widget is that it have
   a free XmNuserData field.  Otherwise, the choice should be based on
   convienience (having a lifetime aproximately equivalent to the PatternData
   object).  X only uses this for having a responsible window in the server,
   and it doesn't even need to be mapped.
*/
void PatternData::SetSelOwnerWidget(Widget w)
{
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::SetSelOwnerWidget(%X) was %X `%s`",
	    w, m_selOwnerWidget, m_tag.c_str() );
    m_selOwnerWidget = w;
    XtVaSetValues(w, XmNuserData, this, NULL);		// 32_to_64_porting
}

/** Add a callback routine to be called when the pattern is modified
 */
void PatternData::AddModifyCB(patModifyCallbackProc patModifiedCB,
			      const void *cbArg)
{
  TR_DEBUG2(PATTERN_TOOL, BIT_10, 0, "PatternData::AddModifyCB (%X) `%s`", cbArg, m_tag.c_str()  );
    patModifyCallbackProc *newModifyProcs =
    new patModifyCallbackProc[m_nModifyProcs+1];
    const void **newCBArgs = new const void *[m_nModifyProcs+1];
    for(int i=0; i<m_nModifyProcs; i++) {
        newModifyProcs[i] = m_modifyProcs[i];
        newCBArgs[i] = m_cbArgs[i];
    }
    if(m_nModifyProcs != 0) {
        delete [] m_modifyProcs;
        delete [] m_cbArgs;
    }
    newModifyProcs[m_nModifyProcs] = patModifiedCB;
    newCBArgs[m_nModifyProcs] = cbArg;
    m_nModifyProcs++;
    m_modifyProcs = newModifyProcs;
    m_cbArgs = newCBArgs;
}

/** Remove a callback routine by routine pointer and argument
 */
void PatternData::RemoveModifyCB(patModifyCallbackProc patModifiedCB,
                                 void *cbArg)
{
  TR_DEBUG2(PATTERN_TOOL, BIT_10, 0, "PatternData::RemoveModifyCB(%X) `%s`", cbArg, m_tag.c_str() );
    // find the matching callback to remove
   if ( m_nModifyProcs == 0 ) return;  // 152653 if there are none, just return, there is no need for a warning.

    int toRemove = -1;
    int i=0;
     for( i=0; i<m_nModifyProcs; i++) {
       if( m_modifyProcs && m_cbArgs && m_cbArgs[i] == cbArg) {  // 152653 cant compare the patModifiedCB, they are class members!
            toRemove = i;
            break;
        }
    }
    if(toRemove == -1) {
        UpdateStatus("Can't find modify CB to remove");
        return;
    }

    // Allocate new lists for remaining callback procs and args (if
    // any are left)
    m_nModifyProcs--;
    if(m_nModifyProcs == 0) {
        m_nModifyProcs = 0;
        delete m_modifyProcs;
        m_modifyProcs = NULL;
        delete m_cbArgs;
        m_cbArgs = NULL;
        return;
    }
    patModifyCallbackProc *newModifyProcs =
    new patModifyCallbackProc[m_nModifyProcs];
    const void **newCBArgs = new const void *[m_nModifyProcs];

    // copy out the remaining members and free the old lists
    for(i=0; i<toRemove; i++) {
        newModifyProcs[i] = m_modifyProcs[i];
        newCBArgs[i] = m_cbArgs[i];
    }
    for(; i<m_nModifyProcs; i++) {
        newModifyProcs[i] = m_modifyProcs[i+1];
        newCBArgs[i] = m_cbArgs[i+1];
    }
    delete m_modifyProcs;
    delete m_cbArgs;
    m_modifyProcs = newModifyProcs;
    m_cbArgs = newCBArgs;
}

/** Call the stored modify callback procedure(s) for this buffer to update the
    changed area(s) on the screen, store undo information, and update any other
    parts of the program interested in changes in the data.  Also invalidates
    Cached failure information for IsFailVector.
    @param vector  the natural vector number we are changing
    @param nVectorsInserted   how many vectors we will be adding
    @param nVectorsDeleted    how many vectors to delete
    @param nVectorsRestyled   how many vectors that will be restyled (colored, etc)
    @param inField            which field will change (or all fields)
    @param fieldPos           position in the field
    @param nCharsInserted     how many chars are insterted
    @param nCharsDeleted      how many chars are deleted
    @param nCharsRestyled     how many chars will be restyled
    @param deletedText        what the afflicted text will be
*/
void PatternData::callModifyCBs(int vector,
				int nVectorsInserted,
                                int nVectorsDeleted,
				int nVectorsRestyled,
				int inField,
				int fieldPos,
                                int nCharsInserted,
				int nCharsDeleted,
				int nCharsRestyled,
                                const char *deletedText)
{
     TR_DEBUG11(PATTERN_TOOL, BIT_10, 0,
	     "PatternData::callModifyCBs ( V%d,%d,%d,%d, F%d,%d, C%d,%d,%d, `%s`) `%s`",
	     vector,  nVectorsInserted, nVectorsDeleted,
	     nVectorsRestyled, inField, fieldPos,
	     nCharsInserted, nCharsDeleted, nCharsRestyled,
	     deletedText?deletedText:"NULL",  m_tag.c_str() );

 
  if( nVectorsInserted != 0
      || nVectorsDeleted != 0
      || nCharsInserted != 0
      || nCharsDeleted != 0)
    {
      // check to see if the last edit was in a different vec/field
      if ( vector != GetCPosV() && GetCPosV() >= 0 ) // alert! we are editing a different vector.
	{
	  AddToValidate (GetCPosV(), GetCPosF());  // we must validate the old vec+field
	  if ( NumToValidate() > 0 )
	    {
	      callValidateCB();
 	    }
	}
      else if ( inField != GetCPosF() ) // warnig, we are editting a different field
	{
	  AddToValidate (GetCPosV(), GetCPosF());  // we must validate this field
	}

      PosCache( vector, inField); // save now position UDIG
      m_lastFailVectorCheck = -1; // Cached failure information for IsFailVector

      if ( nCharsInserted != 0 || nCharsDeleted != 0)
	SetEditedField( inField ); //set field that has edits 152249
    }

  FixValidated( vector, nVectorsInserted, nVectorsDeleted );  // 153038 fix in process validations.
  fix_label_locations ( vector, nVectorsInserted, nVectorsDeleted );  // fix label local locations
  

  for(int ii=0; ii<m_nModifyProcs; ii++)
    (*m_modifyProcs[ii])(vector, nVectorsInserted, nVectorsDeleted,
			 nVectorsRestyled, inField, fieldPos, nCharsInserted,
			 nCharsDeleted, nCharsRestyled, (char*)deletedText, m_cbArgs[ii]);

 }



// 152895 number of labels in the database
int PatternData::label_num() 
{
  return m_label_db.size();
}

int PatternData::label_duplicate ( int num, std::string &label, std::vector<int> &locations )  // validation/error
{
  locations.clear();
  label.clear();
  if ( num < 0 || num > m_label_db.size() ) return false;
  label = m_label_db[num].labelname;
  int ii = 0;  // check to see if its in there.
  for ( ii=0; ii<m_label_db[num].localindexes.size(); ii++ )
    {
      if ( m_label_db[num].localindexes[ii] > -1 )  
	locations.push_back( m_label_db[num].localindexes[ii] );
    }
  if (locations.size() > 1 ) return true;
  return false;
}


int PatternData::label_any ( const std::string &realname )
{
  if (realname.empty()) return false; // dont mess with unnamed labels
  
  int nn = 0, num = 0;
  for ( nn=0; nn<m_label_db.size(); nn++)
    {
      if ( realname.compare(m_label_db[nn].labelname ) == 0 )  // we have a record for that name
	{
	  return true; // this name exists
	}
    }
  return false;
}

// 152895 crud label db.
int PatternData::label_create ( const std::string &realname, int pvector, int hidden, int lvector )
{
  if (realname.empty()) return 1; // dont create unnamed labels

  const char *current = label_at_vector (lvector);  // what does the db think is at that vector?
  if (current) 
    {
      if ( realname.compare (current)  != 0 )  // we are changing the label string!
	{                                      // remove the old one.
	  label_delete (lvector);
	}
    }
  
  int found = false;
  int nn = 0;
  for ( nn=0; nn<m_label_db.size(); nn++)
    {
      if (realname.compare( m_label_db[nn].labelname ) == 0 ) // found 1
	{
	  m_label_db[nn].patternindex = pvector;
	  m_label_db[nn].patternhidden = hidden;
	  if ( std::find( m_label_db[nn].localindexes.begin(), m_label_db[nn].localindexes.end(), lvector ) == m_label_db[nn].localindexes.end() ) // no dups
	    m_label_db[nn].localindexes.push_back(lvector);  
	  found = true;
	}
    }      
  
  if (!found ) // create a new record
    {      
      validateLabel *vl = new validateLabel;
      vl->labelname = realname; 
      vl->patternindex = pvector;
      vl->patternhidden = hidden;
      if (!hidden) 
	vl->localindexes.push_back(pvector);
      if (lvector > -1 ) 
	if ( std::find( vl->localindexes.begin(), vl->localindexes.end(), lvector ) == vl->localindexes.end() ) // no dups
	  vl->localindexes.push_back(lvector);
      m_label_db.push_back ( *vl );
    }
  return m_label_db.size();
}


// what label is at a vector according to the database
const char *PatternData::label_at_vector ( int atlocalvector )
{
  int nn = 0;
  for ( nn=0; nn<m_label_db.size(); nn++)
    {
      int ii = 0;  // check to see if its in there.
      for ( ii=0; ii<m_label_db[nn].localindexes.size(); ii++ )
	{
	  if ( m_label_db[nn].localindexes[ii] == atlocalvector ) 
	    return ( m_label_db[nn].labelname.c_str() );
	}
    }      
  return NULL;
}

//someone got disappeared, perhaps.
int PatternData::label_delete ( int atlocalvector ) 
{
  int nn=0;
  for ( nn=0; nn<m_label_db.size(); nn++)
    {
      int ii = 0;  
      for ( ii=0; ii<m_label_db[nn].localindexes.size(); ii++ )
	{
	  if ( m_label_db[nn].localindexes[ii] == atlocalvector )  // it was a local vect
	    {
	      m_label_db[nn].localindexes[ii] = -1;  
	      if ( m_label_db[nn].patternindex == atlocalvector ) // may have been a pattern vect too
		m_label_db[nn].patternhidden = true;
	    }
	}
    }
  return 0;
}

int PatternData::label_delete_local ( const std::string &realname, int lvector )  // local vector ONLY
{
  if ( label_any(realname) ) // already in db, update record
    {
      int nn = 0;
      for ( nn=0; nn<m_label_db.size(); nn++)
	{
	  if (realname.compare( m_label_db[nn].labelname ) == 0 )  
	    {
	      // find the value in localindexes and erase it  
	      int ii = 0;  
	      for ( ii=0; ii<m_label_db[nn].localindexes.size(); ii++ )
		{
		  if ( m_label_db[nn].localindexes[ii] == lvector ) 
		    m_label_db[nn].localindexes[ii] = -1; //erase et al
		}
	    }
	}      
      return 1;
    }
   return 0;
}

int PatternData::label_get_patloc ( const std::string &realname )
{
  int nn = 0;
  for ( nn=0; nn<m_label_db.size(); nn++)
    {
      if (realname.compare( m_label_db[nn].labelname ) == 0 ) // found 1
	{
	  return m_label_db[nn].patternindex;
	}
    }      
  return -1;
}

int PatternData::label_get_hidden ( const std::string &realname )
{
  int nn = 0;
  for ( nn=0; nn<m_label_db.size(); nn++)
    {
      if (realname.compare( m_label_db[nn].labelname ) == 0 ) // found 1
	{
	  return m_label_db[nn].patternhidden;
	}
    }      
  return true;
}

int PatternData::label_update_pat ( const std::string &realname, int pvector, int hidden ) 
{
   if ( label_any(realname) ) // already in db, update record
    {
      int nn = 0;
      for ( nn=0; nn<m_label_db.size(); nn++)
	{
	  if (realname.compare( m_label_db[nn].labelname ) == 0 ) // found 1
	    {
	      m_label_db[nn].patternindex = pvector;
	      m_label_db[nn].patternhidden = hidden;
	    }
	}      
    }
  else  // create a new record
    {      
      validateLabel *vl = new validateLabel;
      vl->labelname = realname; 
      vl->patternindex = pvector;
      vl->patternhidden = hidden;
      vl->localindexes.push_back(-1);
      m_label_db.push_back ( *vl );
    }
  return m_label_db.size(); 
}



// do I have to track the hidden pattern label location too?
int PatternData::fix_label_locations ( int vec, int nins, int ndel  )  // fix label local locations
{
  // actions are occuring that can effect local vector numbers.
  int endpt = 0;
  int nn = 0;
  
  // insertions for llabels at or after the insert, the number added must be added to the llabel's vector numbers 
  if ( nins  > 0 ) 
    {
      endpt = vec + nins;
      for ( nn=0; nn<m_label_db.size(); nn++)
	{
	  if ( m_label_db[nn].patternindex > -1  )
	    m_label_db[nn].patternindex += nins; // fix the apparent pat index too
	  int ii = 0;  // check to see if its in there.
	  for ( ii=0; ii<m_label_db[nn].localindexes.size(); ii++ )
	    {
	      if ( m_label_db[nn].localindexes[ii] >= vec ) //its already logged
		m_label_db[nn].localindexes[ii] += nins;
	    }
	}      
    }
  // deletions for llabels at or after the delete, the number of deletes must be subtracted from llabel's vector numbers
  // if in the deleted range -- remove llabel vector number entirely.  
  else if ( ndel > 0 ) 
    {
      endpt = vec + ndel;      
      for ( nn=0; nn<m_label_db.size(); nn++)
	{
 	  if ( m_label_db[nn].patternindex >= vec && m_label_db[nn].patternindex < endpt )
	    {
	      m_label_db[nn].patternindex = -1;
	      m_label_db[nn].patternhidden  = true;
	    }
	  else
	    {
	      if ( m_label_db[nn].patternindex > -1 ) 
		m_label_db[nn].patternindex -= ndel;
	    }
	  int ii = 0;  // check to see if its in there.
	  for ( ii=0; ii<m_label_db[nn].localindexes.size(); ii++ )
	    {
	      if (  m_label_db[nn].localindexes[ii] >= vec && m_label_db[nn].localindexes[ii] < endpt )  // in the delete range, remove these
		{
		  m_label_db[nn].localindexes[ii] = -1; // remove this llabel, or at least set it to -1
		}
	      else if ( m_label_db[nn].localindexes[ii] >= vec )
		{
		  m_label_db[nn].localindexes[ii] -= ndel;
		}
	    }      
	}
    }
  return 0;
}

void  PatternData::label_clear()  // clears the db when needed.
{
  m_label_db.clear();
}

void PatternData::label_DebugDump() 
{
  int nn = 0;
  printf ( "PatternData::label_DebugDump() %zd entries\n", m_label_db.size()); 
  for ( nn=0; nn<m_label_db.size(); nn++)
    {
      printf ( "\tname[%d] `%s`  pat[%d] %s,  ",
	       nn, m_label_db[nn].labelname.c_str(), m_label_db[nn].patternindex, m_label_db[nn].patternhidden ? "Hide" : "show" );
      printf ( "local labels = { " );
      int ii = 0;  // check to see if its in there.
      for ( ii=0; ii<m_label_db[nn].localindexes.size(); ii++ )
	{
	  printf ( "%d ", m_label_db[nn].localindexes[ii] );
	}
      printf ( "\t } \n" );
    }
}


/** Return the number of vectors in the currently loaded pattern, including
 modifications made within the pattern tool and not yet saved to the
 workspace or to pattern file(s)
*/
int PatternData::NVectors() const
{
  int rmv = m_rangeMap.NVectors();
  int vv = m_tilvBuf.getVirtualVectors();
  int rr = m_modBuf.NVectors();

  TR_DEBUG6(PATTERN_TOOL, BIT_29, 0, "PatternData::NVectors() %p domain[%d] rm=%d, tilv=%d modBuf=%d  `%s`",
	    this, m_domainNumber, rmv, vv, rr, m_tag.c_str() );

  return rmv; // we want the user view of the patterns length, since they
  // may have added or deleted vectors.

  if (rmv>vv)
    return rmv;
  return vv;

  //  return(m_rangeMap.NVectors());
}

/**
 Insert vectors at atVector.  nVectorsInData is an optional hint to the
 routine to if the number of vectors in the data is already known, to save
 it from re-scanning to count the vectors again.  Note that this can trigger
 reading of vector alias data, and that VectorOperationsComplete should
 eventually be called to clean up.
*/
void PatternData::InsertVectors(int atVector,
				const char *vectorData,
                                int nVectorsInData)
{
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::InsertVectors (%d, ..., %d) `%s`", atVector, nVectorsInData, m_tag.c_str() );
    ReplaceVectors(atVector, atVector, vectorData, nVectorsInData);
}

/** Delete vectors between fromVector and toVector (not including toVector).
 */
void PatternData::DeleteVectors(int fromVector,
				int toVector)
{
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData:: DeleteVectors (%d,%d) `%s`", fromVector, toVector, m_tag.c_str() );
    ReplaceVectors(fromVector, toVector, "", 0);
}

/** Insert an empty vector in the pattern, with only header specified
 */
void PatternData::InsertEmptyVector(int atVector,
				    int headerID)
{
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::InsertEmptyVector (%d,%d) `%s`", atVector, headerID, m_tag.c_str() );
    char emptyVector[60];
    memset(emptyVector, 0, sizeof(emptyVector));
    sprintf(emptyVector, "\2\2%d\2\2\2\2\2\2\2\2\1", headerID);
    InsertVectors(atVector, emptyVector, 1);

    AddToValidate (atVector, PDFV_VECTOR);  // 153038 for empty vector validation
}

/** Insert an empty vector in an pattern to give the user somewhere to type,
    without calling modified callbacks or update routines
*/
void PatternData::insertInitialEmptyVector()
{
  TR_DEBUG1(PATTERN_TOOL, BIT_10, 0, "PatternData::insertInitialEmptyVector() `%s`", m_tag.c_str() );

    int initialHeader = NULL_HEADER_HANDLE;
    if ( GetHeaderDataArray(m_domainNumber) )
      initialHeader = GetHeaderDataArray(m_domainNumber)->GetDefaultId();

    char emptyVector[60];
    memset(emptyVector, 0,sizeof(emptyVector));
    sprintf(emptyVector, "\2\2%d\2\2\2\2\2\2\2\2\1", initialHeader);

    m_modBuf.InsertVectors(0, emptyVector, 1);
    m_rangeMap.ReplaceVectors(0, 1, 0, 0, 0);
    markFieldDirty(m_modBuf.GetAllField());
}

/**
   Replace vectors between fromVector and toVector (not including toVector).
   nVectorsInData is an optional hint to the routine to if the number of
   vectors in the data is already known, to save it from re-scanning to count
   the vectors again.  Note that this can trigger reading of vector alias data,
   and that VectorOperationsComplete should eventually be called to clean up.
*/
void PatternData::ReplaceVectors(int fromVector,   // starting vector
				 int toVector,     // ending vector
                                 const char *vectorData, // block of text for this range
				 int nVectorsInData) // now many vectors are in vectorData
{
  TR_DEBUG5(PATTERN_TOOL, BIT_28, 0, "PatternData::ReplaceVectors (%d,%d, ..., %d) rmnv%d `%s`",
	    fromVector, toVector, nVectorsInData,
	    m_rangeMap.NVectors(), m_tag.c_str()); //BIT_10
    // Make a copy of the deleted stuff for use by the callbacks
    //... there has to be a limit on this
    char *deletedText = GetVectorRange(fromVector, toVector);

 //m_rangeMap.DebugDump();

    // Replace any vectors in the modified buffer which fall within the
    // deleted range
    int startModRange = m_rangeMap.VectorToModifiedBufIndex(fromVector);
    int endModRange = m_rangeMap.VectorToModifiedBufIndex(toVector);
    if(nVectorsInData == -1)
        nVectorsInData = CountVectorsInString(vectorData);

    TR_DEBUG4(PATTERN_TOOL, BIT_28, 0, "PatternData::ReplaceVectors() modrng[%d,%d] vid=%d   `%s`",
 	      startModRange, endModRange, nVectorsInData, m_tag.c_str()); //BIT_10

    m_modBuf.ReplaceVectors(startModRange, endModRange, vectorData,
                            nVectorsInData);

    // Update the range map
    m_rangeMap.ReplaceVectors(fromVector, nVectorsInData, toVector - fromVector,
                              startModRange, endModRange - startModRange);
    markFieldDirty(m_modBuf.GetAllField());

    TR_DEBUG8(PATTERN_TOOL, BIT_28, 0, "PatternData::ReplaceVectors() repvec %d,%d,%d,%d,%d  nv=%d  `%s` domain",
	      fromVector, nVectorsInData, toVector - fromVector,
	      startModRange, endModRange - startModRange,
	      m_rangeMap.NVectors(),
		      m_tag.c_str(), m_domainNumber ); //BIT_10

    // If the operation left a completely empty pattern, restore blank
    // vector 0 so the user can still type && use the tool
    int nVectorsInserted = 0;
    if(m_rangeMap.NVectors() == 0) {
        insertInitialEmptyVector();
        nVectorsInserted = 1;
    }
    else
        nVectorsInserted = nVectorsInData;



    // Update everything watching for updates
    m_sel.UpdateSelection(fromVector, nVectorsInserted, toVector - fromVector,
                          m_modBuf.GetAllField(), 0, 0, 0);

//     printf ( "callModifyCBs ( from %d, num %d, range %d ) to=%d, vid=%d, smr=%d, emr=%d\n",
// 	     fromVector, nVectorsInserted, toVector - fromVector, toVector, nVectorsInData, startModRange, endModRange   );

    callModifyCBs(fromVector, nVectorsInserted, toVector - fromVector, 0,
                  m_modBuf.GetAllField(), 0, 0, 0, 0, deletedText);

// m_modBuf.DebugDumpVectors (0,0,0 );
// m_rangeMap.DebugDump();

    delete [] deletedText;
}

/**
 Replace the current selection (vector, character, or rectangle) with text.
 This expects text to be clean of bad characters (like vector and field
 separators).  Optionally returns the vector and position of the end of the
 change (for cursor positioning).
*/
int PatternData::ReplaceSelected(const char *text, // the replacing text
				 int textType,     // vector or non-vector?
				 int overstrike,   //
                                 int *endVector,   //  returns the vector at end of change
				 int *endPos)      //  returns the position of the end of the change
{
  TR_DEBUG1(PATTERN_TOOL, BIT_10, 0, "PatternData::ReplaceSelected (...) `%s`", m_tag.c_str() );
    return(ReplaceRegion(&m_sel, text, textType, overstrike, endVector, endPos));
}

/**
 Replace a region of text defined by Selection sel (be it vector, character,
 or rectangle) with text.  This expects text to be clean of bad characters
 (like vector and field separators).  Optionally returns the vector and
 position of the end of the change (for cursor positioning).
*/
int PatternData::ReplaceRegion(Selection *sel,
			       const char *text,
			       int textType,
                               int overstrike,
			       int *endVector,
			       int *endPos)
{
  TR_DEBUG1(PATTERN_TOOL, BIT_10, 0, "PatternData::ReplaceRegion(...) `%s`", m_tag.c_str() );
    // Nothing selected
    if(!sel->TextSelected() || sel->Type() == HEADER_SELECTION)
        return(FALSE);

    // Vectors selected
    if(sel->Type() == VECTOR_SELECTION) {
        if(textType != VECTOR_TEXT)
            return(FALSE);
        int nVectors = CountVectorsInString(text);
        ReplaceVectors(sel->StartVector(), sel->EndVector(), text, nVectors);
        if(endVector != NULL)
            *endVector = sel->StartVector() + (nVectors==0 ? 0 : nVectors - 1);
        if(endPos != NULL)
            *endPos = 0;
        return(TRUE);
    }

    // No text to insert
    if(text[0] == '\0') {
        DeleteRegion(sel, overstrike, endVector, endPos);
        return(TRUE);
    }

    // Selection is rectangular
    if(sel->Type() == RECTANGULAR_SELECTION) {
        if(textType == VECTOR_TEXT)
            return(FALSE);
        int startVec = sel->StartVector();
        int endVec = sel->EndVector();
        char *deletedData = GetVectorRange(sel->StartVector(),sel->EndVector());
        int maxLength = sel->EndPos() - sel->StartPos();
        char *lineText = new char[maxLength+1];
        const char *lineStart = text;
        for(int v=startVec; v < endVec; v++) {
            int pos = 0;
            for( pos = 0; pos<maxLength && lineStart[pos]!='\0' &&
               lineStart[pos]!='\n'; pos++)
                lineText[pos] = lineStart[pos];
            const char *nextNewline = strchr(&lineStart[pos], '\n');
            lineStart = nextNewline == NULL ? strchr(&lineStart[pos], '\0') :
                        nextNewline + 1;
            if(overstrike && sel->EndPos() < FieldLength(v, sel->Field()))
                for(; pos < maxLength; pos++)
                    lineText[pos] = ' ';
            lineText[pos] = '\0';
            intReplaceInField(v, sel->Field(), sel->StartPos(),
                              sel->EndPos(), lineText);
        }
        delete [] lineText;
        callModifyCBs(startVec, endVec-startVec, endVec-startVec, 0,
                      m_modBuf.GetAllField(), 0, 0, 0, 0, deletedData);
        delete [] deletedData;
        if(endVector != NULL)
            *endVector = endVec - 1;
        if(endPos != NULL)
            *endPos = sel->EndPos();
        return(TRUE);
    }

    // (sel->Type() == CHARACTER_SELECTION): Replace text within a field
    if(textType == VECTOR_TEXT)
        return(FALSE);
    char *newlinePtr =(char *) strchr(text, '\n');
    int containsNewline = newlinePtr != NULL;
    int isComment = sel->Field() == m_modBuf.GetCommentBeforeField() ||
                    sel->Field() == m_modBuf.GetCommentAfterField();
    int end = 0;
    int maxLength = 0;
    if(overstrike && !(isComment && containsNewline) &&
       sel->EndPos() < FieldLength(sel->StartVector(), sel->Field())) {
        if(isComment) {
            char *fieldString = GetFieldRange(sel->StartVector(),
                                              sel->Field(), sel->EndPos(), sel->EndPos() + 1);
            if(fieldString[0] == '\n')
                maxLength = strlen(nullToBlank(text));// 81770 01-20-2004 MEM
            else
                maxLength = sel->EndPos() - sel->StartPos();
            delete [] fieldString;
        }
        else
            maxLength = sel->EndPos() - sel->StartPos();
        char *padText = new char[maxLength+1];
        int i=0;
        for( i=0; text[i]!='\0' && text[i]!='\n' && i<maxLength; i++)
            padText[i] = text[i];
        end = sel->StartPos() + i;
        for(; i < maxLength; i++)
            padText[i] = ' ';
        padText[maxLength] = '\0';
        ReplaceInField(sel->StartVector(), sel->Field(),
                       sel->StartPos(), sel->EndPos(), padText);
        delete [] padText;
    }
    else if(containsNewline && !isComment) {
        char *trunctext = new char[newlinePtr-text+1];
        int i=0;
        for( i=0; i<newlinePtr-text; i++)
            trunctext[i] = text[i];
        trunctext[i] = '\0';
        ReplaceInField(sel->StartVector(), sel->Field(),
                       sel->StartPos(), sel->EndPos(), trunctext);
        delete [] trunctext;
        end = sel->StartPos() + i;
    }
    else {
        ReplaceInField(sel->StartVector(), sel->Field(),
                       sel->StartPos(), sel->EndPos(), text);
        end = sel->StartPos() + strlen(nullToBlank(text));// 81770 01-20-2004 MEM
    }
    if(endVector != NULL)
        *endVector = sel->StartVector();
    if(endPos != NULL)
        *endPos = end;
    return(TRUE);
}

/** Columnar Overlay of (potentially multi-line) text beginning at vector,
 and continuing to vector + <lines in text>.  Optionally returns the
 vector and position of the end of the change (for cursor positioning).
*/
void PatternData::OverlayText(int vector,
			      int field,
			      int pos,
                              const char *text,
			      int *endVector,
			      int *endPos)
{
  TR_DEBUG5(PATTERN_TOOL, BIT_10, 0, "PatternData::OverlayText(V%d,F%d,P%d,`%s` ...) `%s`",
	    vector, field, pos, text?text:"NULL", m_tag.c_str() );


    // In comment fields (where overstrike mode will be less common), overlaying
    // is entirely within the field and does not cross to later vectors.  This
    // does not yet do proper overlaying of multi-line text, it just does
    // a plain paste, but I'm not sure if users will care.
    if(field == m_modBuf.GetCommentBeforeField() || field == m_modBuf.GetCommentAfterField()) {
        int length = strlen(nullToBlank(text));// 81770 01-20-2004 MEM
        if(strchr(text, '\n') == NULL) {
            char *fieldString = GetFieldString(vector, field);
            char *lineEnd = &fieldString[pos];
            while(*lineEnd != '\0' && *lineEnd != '\n')
                lineEnd++;
            ReplaceInField(vector, field, pos,
                           Min(pos + length, lineEnd - fieldString), text);
            delete [] fieldString;
        }
        else
            ReplaceInField(vector, field, pos, pos, text);
        if(endVector != NULL)
            *endVector = vector;
        if(endPos != NULL)
            *endPos = pos + length;

	TR_DEBUG5(PATTERN_TOOL, BIT_10, 0,
		  "PatternData::OverlayText(V%d,F%d,P%d,`%s` ...) comment `%s`",
		  vector, field, pos, text?text:"NULL", m_tag.c_str() );
        return;
    }



    // Overlay in non-comment fields spans vectors.  Split up the input text
    // into lines, and overlay each one individually per-vector.
    int nLines = 1;
    for(const char *c=text; *c !='\0'; c++)
        if(*c == '\n')
            nLines++;
    if(vector + nLines > m_rangeMap.NVectors()-1)
        nLines = m_rangeMap.NVectors()-1 - vector;
    char *deletedData = NULL;
    if(nLines > 1)
        deletedData = GetVectorRange(vector, vector + nLines);
    const char *lineStart = text;
    const char *lineEnd = text;
    int v = vector;


    for(int line = 0; line <= nLines && *lineEnd != '\0'; line++) {
        while(*lineEnd!='\0' && *lineEnd!='\n')
            lineEnd++;
        int lineLen = lineEnd - lineStart;
        char *lineText = new char[lineLen + 1];
        int i=0;
        for( i=0; i<lineLen; i++)
            lineText[i] = lineStart[i];
        lineText[i] = '\0';

        int replaceTo = Min(FieldLength(v, field), pos+lineLen);
	//spr:161388 - Klocwork (RNPD.DEREF)
	TR_DEBUG8(PATTERN_TOOL, BIT_10, 0,
		   "PatternData::OverlayText() v%d f%d p%d r%d [%d %d] `%s`     `%s`",
		   v, field, pos, replaceTo,
		   FieldLength(v, field), pos+lineLen,   strlen(lineText)?lineText:"NULL",
		   m_tag.c_str() );

        if(nLines > 1)
            intReplaceInField(v, field, pos, replaceTo, lineText);
        else
            ReplaceInField(v, field, pos, replaceTo, lineText);
        delete [] lineText;

        lineStart = lineEnd + (*lineEnd == '\n' ? 1 : 0);
        lineEnd = lineStart;
        if(endVector != NULL)
            *endVector = v;
        if(endPos != NULL)
            *endPos = pos + i;
        v++;
    }



    TR_DEBUG7(PATTERN_TOOL, BIT_10, 0,
	      "PatternData::OverlayText(V%d,F%d,P%d,`%s` ...) nlines=%d,deltxt=`%s` `%s`",
		  vector, field, pos, text?text:"NULL",
	      nLines, deletedData?deletedData:"NULL", m_tag.c_str() );


    if(nLines > 1) {
        callModifyCBs(vector, nLines, nLines, 0, m_modBuf.GetAllField(), 0, 0, 0, 0,
                      deletedData);
        delete [] deletedData;
    }

}

/**
   Check whether a header is compatible with the current pattern, and add
   it to the pattern group if it's not already there.  Compatible means
   that the header pins are a the same as the pattern's pattern group's
   pins, or a subset of them if the pattern has a default vector.

   Optionally specifying exactMatch=True will force a match against the
   complete set of pattern group pins, regardless of whether the pattern
   has a default vector.
   @warning [PORT] References EVP_PatternGroup,
   EVO_SignalHeader, EV_Pgid, EVO_TIPattern

   at the moment it will pass anything... UDIG
*/
int PatternData::ValidateHeader(HeaderHandle id,
				int exactMatch)
{
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::ValidateHeader (%d,%d) `%s`",
	   id,  exactMatch, m_tag.c_str() );

    if((int)id == NULL_HEADER_HANDLE ) return(FALSE);

    if (exactMatch && GetHeaderData(id) == NULL) return FALSE;

    return(TRUE);
}



/** Change the timeset fields for all vectors between fromVector
    and toVector (not including toVector) to newTimeset. MSDI only
    should be WFTRefs...
*/
void PatternData::ChangeTimeSets(const char *newTimeSet,
				 int fromVector,
				 int toVector)
{
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::ChangeTimeSets (%s,%d,%d)",
	    newTimeSet?newTimeSet:"NULL", fromVector, toVector );
    char *deletedData = GetVectorRange(fromVector, toVector);
    for(int v=fromVector; v<toVector; v++)
        intReplaceInField(v, PDFV_WFREF, 0, INT_MAX, newTimeSet);
    callModifyCBs(fromVector, toVector-fromVector, toVector-fromVector, 0,
                  m_modBuf.GetAllField(), 0, 0, 0, 0, deletedData);
    delete [] deletedData;
}

/**
   Insert (potentially multi-line) text on beginning at vector,
   and continuing to vector + <lines in text>.  Optionally returns the
   vector and position of the end of the change (for cursor positioning).
*/
void PatternData::InsertText(int vector,
			     int field,
			     int pos,
			     const char *text,
                             int *endVector,
			     int *endPos)
{
  TR_DEBUG5(PATTERN_TOOL, BIT_10, 0, "PatternData::InsertText (%d,%d,%d,%s,...) `%s`",
	    vector, field, pos, text?text:"NULL", m_tag.c_str()  );

    // In comment fields, insert is entirely within the field and does not
    // cross to later vectors.
    if(field == m_modBuf.GetCommentBeforeField() || field == m_modBuf.GetCommentAfterField()) {
        ReplaceInField(vector, field, pos, pos, text);
        if(endVector != NULL)
            *endVector = vector;
        if(endPos != NULL)
            *endPos = pos + strlen(nullToBlank(text));// 81770 01-20-2004 MEM
        return;
    }

    // Insert in non-comment fields spans vectors.  Split up the input text
    // into lines, and overlay each one individually per-vector.
    int nLines = 1;
    for(const char *c=text; *c !='\0'; c++)
        if(*c == '\n')
            nLines++;
    if(vector + nLines > m_rangeMap.NVectors()-1)
        nLines = m_rangeMap.NVectors()-1 - vector;
    char *deletedData=NULL;
    if(nLines > 1)
        deletedData = GetVectorRange(vector, vector + nLines);
    const char *lineStart = text;
    const char *lineEnd = text;
    int v = vector;
    for(int line = 0; line <= nLines && *lineEnd != '\0'; line++) {
        while(*lineEnd!='\0' && *lineEnd!='\n')
            lineEnd++;
        int lineLen = lineEnd - lineStart;
        char *lineText = new char[lineLen + 1];
        int i=0;
        for( i=0; i<lineLen; i++)
            lineText[i] = lineStart[i];
        lineText[i] = '\0';
        if(nLines > 1)
            intReplaceInField(v, field, pos, pos, lineText);
        else
            ReplaceInField(v, field, pos, pos, lineText);
        delete [] lineText;
        lineStart = lineEnd + (*lineEnd == '\n' ? 1 : 0);
        lineEnd = lineStart;
        if(endVector != NULL)
            *endVector = v;
        if(endPos != NULL)
            *endPos = pos + i;
        v++;
    }
    if(nLines > 1) {
        m_sel.UpdateSelection(vector, nLines, nLines, m_modBuf.GetAllField(), 0, 0, 0);
        callModifyCBs(vector, nLines, nLines, 0, m_modBuf.GetAllField(), 0, 0, 0, 0,
                      deletedData);
        delete [] deletedData;
    }
}

/** Delete the current selection.  Optionally returns the vector and
    position of the end of the change (for cursor positioning).
*/
int PatternData::DeleteSelected(int overstrike,
				int *endVector,
				int *endPos)
{
  TR_DEBUG2(PATTERN_TOOL, BIT_10, 0, "PatternData::DeleteSelected (%d,...) %s",
	     overstrike, m_tag.c_str() );
    return(DeleteRegion(&m_sel, overstrike, endVector, endPos));
}

/** Delete a region of text represented by Selection sel
 */
int PatternData::DeleteRegion(Selection *sel,
			      int overstrike,
			      int *endVector,
                              int *endPos)
{
  TR_DEBUG2(PATTERN_TOOL, BIT_10, 0, "PatternData::DeleteRegion (%d,...) %s",
	     overstrike, m_tag.c_str() );
    if(!sel->TextSelected() || sel->Type() == HEADER_SELECTION)
        return(FALSE);

    if(sel->Type() == VECTOR_SELECTION) {
        DeleteVectors(sel->StartVector(), sel->EndVector());
        if(endVector != NULL)
            *endVector = Min(sel->StartVector(), m_rangeMap.NVectors()-1);
        if(endPos != NULL)
            *endPos = 0;
  TR_DEBUG4(PATTERN_TOOL, BIT_10, 0, "PatternData::DeleteRegion (%d ) Sv%d..%d VECTOR_SELECTION    %s",
	    overstrike, sel->StartVector(), sel->EndVector(), m_tag.c_str() );
        return(TRUE);
    }

    // Delete text within a field
    if(sel->Type() == CHARACTER_SELECTION) {
        if(overstrike && sel->Field() != m_modBuf.GetCommentBeforeField() &&
           sel->Field() != m_modBuf.GetCommentAfterField() && sel->EndPos() <
           FieldLength(sel->StartVector(), sel->Field())) {
            int length = sel->EndPos() - sel->StartPos();
            char *replaceString = new char[length+1];
            int i=0;
            for( i=0; i<length; i++)
                replaceString[i] = ' ';
            replaceString[i] = '\0';
            ReplaceInField(sel->StartVector(), sel->Field(),
                           sel->StartPos(), sel->EndPos(), replaceString);
            delete [] replaceString;
        }
        else
            ReplaceInField(sel->StartVector(), sel->Field(),
                           sel->StartPos(), sel->EndPos(), "");
        if(endVector != NULL)
            *endVector = sel->StartVector();
        if(endPos != NULL)
            *endPos = sel->StartPos();
        return(TRUE);
    }

    // sel->Type() == RECTANGULAR_SELECTION: delete the contents of
    // a rectangular selection
    int startVec = sel->StartVector();
    int endVec = sel->EndVector();
    char *deletedData = GetVectorRange(sel->StartVector(), sel->EndVector());
    if(overstrike) {
        int length = sel->EndPos() - sel->StartPos();
        char *replaceString = new char[length+1];
        int i=0;
        for( i=0; i<length; i++)
            replaceString[i] = ' ';
        replaceString[i] = '\0';
        for(int v=startVec; v < endVec; v++)
            intReplaceInField(v, sel->Field(), sel->StartPos(),
                              sel->EndPos(), sel->EndPos() >=
                              FieldLength(sel->StartVector(), sel->Field()) ? "" :
                              replaceString);
        delete [] replaceString;
    }
    else
        for(int v=startVec; v < endVec; v++)
            intReplaceInField(v, sel->Field(), sel->StartPos(),
                              sel->EndPos(), "");
    cancelSelection();
    callModifyCBs(startVec, endVec-startVec, endVec-startVec, 0,
                  m_modBuf.GetAllField(), 0, 0, 0, 0, deletedData);
    delete [] deletedData;
    if(endVector != NULL)
        *endVector = Min(sel->EndVector(), m_rangeMap.NVectors()-1);
    if(endPos != NULL)
        *endPos = sel->StartPos();
    return(TRUE);
}

/** Get the internal ascii representation of all vectors between fromVector
    and toVector (not including toVector)
*/
char *PatternData::GetVectorRange(int fromVector,
				  int toVector) const
{
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::GetVectorRange (%d,%d) %s",
	    fromVector, toVector, m_tag.c_str());

    if(fromVector >= m_rangeMap.NVectors())
        return(emptyAllocatedString());

    //... This buffer should be pre-allocated to a more reasonable size
    PatternBuffer extractedData;
    // extractedData.SetBufferVersion(m_modBuf.GetCompileMode());

    int insVec = 0;
    int transStart = 0, transEnd =0, fromModBuf = 0, index = -1;
    while(m_rangeMap.TranslateRange(fromVector, toVector, &index, &transStart,
                                    &transEnd, &fromModBuf)) {
        if(fromModBuf) {
            char *rangeText = m_modBuf.GetVectors(transStart, transEnd);
            extractedData.InsertVectors(insVec, rangeText, transEnd-transStart);
            delete [] rangeText;
            insVec += transEnd-transStart;
        }
        else {
            int non_trans_v = fromVector;
            for(int v=transStart; v < transEnd; v++) {
                char *vecText = getWkspWholeVectorString(v, non_trans_v++);
                extractedData.InsertVectors(insVec++, vecText, 1);
                delete [] vecText;
            }
        }
    }
    return(extractedData.GetAll());
}

/** Get the currently selected text.  If whole vectors are selected,
    returns text in the internal ascii representation.  Returns NULL if
    there's no selection
*/
char *PatternData::GetSelected(int *textType) const
{
  TR_DEBUG1(PATTERN_TOOL, BIT_10, 0, "PatternData::GetSelected() %s ", m_tag.c_str() );
    if(!m_sel.Selected() || m_sel.Type() == HEADER_SELECTION)
        return(NULL);
    *textType = m_sel.Type() == VECTOR_SELECTION ? VECTOR_TEXT : PLAIN_TEXT;
    if(m_sel.Type() == VECTOR_SELECTION)
        return(GetVectorRange(m_sel.StartVector(), m_sel.EndVector()));
    if(m_sel.Type() == CHARACTER_SELECTION)
        return(GetFieldRange(m_sel.StartVector(), m_sel.Field(),
                             m_sel.StartPos(), m_sel.EndPos()));

    // m_sel.Type() == RECTANGULAR_SELECTION
    char *outStr = new char[((m_sel.EndPos() - m_sel.StartPos() + 1) *
                             (m_sel.EndVector() - m_sel.StartVector()))
                            + 1]; // 120262 05-21-2008 AE
    char *outPtr = outStr;
    for(int v=m_sel.StartVector(); v<m_sel.EndVector(); v++) {
        char *line = GetFieldRange(v, m_sel.Field(), m_sel.StartPos(),
                                   m_sel.EndPos());
        strcpy(outPtr, line);
        outPtr += strlen(nullToBlank(line));// 81770 01-20-2004 MEM
        *outPtr++ = '\n';
        if (line) {
           delete [] line; // 120262 05-21-2008 AE
        }
    }
    *outPtr = '\0';
    return(outStr);
}

/** Replace text between fromPos and toPos (not inclusive of toPos) within a
    field.  This does no checking of text to be inserted, so if it's from
    an external source, be sure to check it for bad characters before calling
    this.  Note that this can trigger reading of vector alias data, and that
    VectorOperationsComplete should eventually be called to clean up.
*/
void PatternData::ReplaceInField(int vectorNum,
				 int field,
				 int fromPos,
                                 int toPos,
				 const char *text)
{
  // Figure out where vector resides, if not already modified, move it to
  // the modified data buffer
  int fromModifiedBuf=0;
  int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);

  TR_DEBUG10(PATTERN_TOOL, BIT_10, 0,
	     "PatternData::ReplaceInField(V%d,F%d,%d,%d,`%s`) tv=%d,fmb=%d  rm=%d mb=%d %s",
	     vectorNum, field, fromPos, toPos, text?text:"NULL",
	     transVec,fromModifiedBuf,
	     m_rangeMap.NVectors(), m_modBuf.NVectors(),  m_tag.c_str() ); //BIT_10

  if(!fromModifiedBuf)
    transVec = moveVectorToModBuf(vectorNum);

  TR_DEBUG8(PATTERN_TOOL, BIT_10, 0,
	    "PatternData::ReplaceInField(V%d,F%d) tv=%d,fmb=%d  rm=%d mb=%d,   %s domain[%d]",
	    vectorNum, field,
	    transVec, fromModifiedBuf,
	    m_rangeMap.NVectors(), m_modBuf.NVectors(),
 	    m_tag.c_str(), m_domainNumber  ); //BIT_10

  // Save error state before change, may need to request additional redraws
  // if error changes propagate beyond modified text (as when the user
  // invalidates a bus data value or changes a microinstruction badly)
  char *failMap = NULL, *eventMap = NULL, *dspmap = NULL;
  int badWFRef = 0, badMicro = 0, badLabel = 0, badVector=0;
  if(      // field == PDFV_WFREF ||
     field == m_modBuf.GetVectorField()
     || field == m_modBuf.GetMicroField()
     || field == m_modBuf.GetEventField()
     || field == m_modBuf.GetDSPField())
    {
      IsFailVector(vectorNum, &failMap, &badWFRef, &badMicro,
		   &badLabel, &eventMap, &dspmap, &badVector );
      if(field == m_modBuf.GetVectorField() && failMap != NULL)
	failMap = strDup(nullToBlank(failMap));// 81770 01-20-2004 MEM
      if( eventMap != NULL ) // we just have to make sure its not NULL
	eventMap = strDup(nullToBlank(eventMap));
      if (dspmap != NULL)
	{
	  dspmap = strDup(nullToBlank(dspmap));
	}
    }

  // Save the text to be deleted for passing to undo
  char *deletedText = m_modBuf.GetFieldRange(transVec, field, fromPos, toPos);

  TR_DEBUG7(PATTERN_TOOL, BIT_10, 0,
	    "PatternData::ReplaceInField(V%d,F%d,%d,%d,`%s`) deltxt=`%s` %s",
	    vectorNum, field, fromPos, toPos, text?text:"NULL",
	    deletedText?deletedText:"NULL",  m_tag.c_str() ); //BIT_10

  // Replace the text in the modified-data buffer
  m_modBuf.ReplaceInField(transVec, field, fromPos, toPos, text);

  // Update everything affected by the change
  int length = strlen(nullToBlank(text));// 81770 01-20-2004 MEM
  m_sel.UpdateSelection(vectorNum, 0, 0, field, fromPos, length, toPos - fromPos);

  // Indicate that the field has been modified, so it won't be ignored
  // by UpdateWorkspace
  markFieldDirty(field);

  callModifyCBs(vectorNum, 0, 0, 0, field, fromPos, length, toPos - fromPos, 0, deletedText);
  delete [] deletedText;

  // Add additional update for propagated error changes
  if( field == PDFV_WFREF
      || field == m_modBuf.GetVectorField()
      || field == m_modBuf.GetMicroField())
    {
      char *newFailMap = NULL, *newEventMap = NULL, *newDspmap = NULL;
      int newWFRef = 0, newMicro = 0, newLabel = 0, newVec = 0;
      IsFailVector(vectorNum, &newFailMap, &newWFRef, &newMicro,&newLabel, &newEventMap, &newDspmap, &newVec );
      int mapChanged = (field == m_modBuf.GetVectorField() && !(failMap == NULL && newFailMap == NULL) &&
			((failMap == NULL || newFailMap == NULL) || strcmp(failMap, newFailMap)))
	|| (field == m_modBuf.GetEventField() && !(eventMap == NULL && newEventMap == NULL) &&
	    ((eventMap == NULL || newEventMap == NULL) || strcmp(eventMap, newEventMap)))
	|| (field == m_modBuf.GetDSPField()
	    && !(dspmap == NULL && newDspmap == NULL) &&
	    ((dspmap == NULL || newDspmap == NULL) || strcmp(dspmap, newDspmap)));

      if(field == m_modBuf.GetVectorField() && failMap != NULL)
	delete [] failMap;
      if( eventMap != NULL)
	delete [] eventMap;
      if( dspmap != NULL)
	delete [] dspmap;

      if( mapChanged || badWFRef != newWFRef || badMicro != newMicro || badLabel != newLabel)
	callModifyCBs(vectorNum, 0, 0, 0, field, 0, 0, 0, INT_MAX, "");
    }
}



/** Internal version of ReplaceInField which doesn't call modify callbacks or
 update the selection
*/
void PatternData::intReplaceInField(int vectorNum,
				    int field,
				    int fromPos,
                                    int toPos,
				    const char *text)
{
  int fromModifiedBuf=0;
  int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);

  TR_DEBUG8(PATTERN_TOOL, BIT_10, 0, "PatternData::intReplaceInField (%d,%d,%d,%d,`%s`) tv=%d,mod=%d %s",
	    vectorNum, field, fromPos, toPos, text?text:"NULL",
	    transVec, fromModifiedBuf, m_tag.c_str() );

    if(!fromModifiedBuf)
        transVec = moveVectorToModBuf(vectorNum);
    m_modBuf.ReplaceInField(transVec, field, fromPos, toPos, text);
    markFieldDirty(field);
}

/** Declare a vector to be modified, and map it so the official copy now
    resides in the modified-data buffer.  Returns the vector index into the
    modBuf where the vector was inserted
*/
int PatternData::moveVectorToModBuf(int vectorNum)
{

  int fromModifiedBuf=0;
  int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);

  TR_DEBUG4(PATTERN_TOOL, BIT_19, 0, "PatternData::moveVectorToModBuf (%d) tv=%d, mod=%d, %s",
	    vectorNum, transVec, fromModifiedBuf, m_tag.c_str() );

  if(fromModifiedBuf)
        return(transVec);

  int newModVecIndex = m_rangeMap.VectorToModifiedBufIndex(vectorNum);

  int from = 0;
  int tilvVec = m_tilvMap.TranslateVector(vectorNum, &fromModifiedBuf);  //VG

//   printf ( "\n moveVectorToModBuf(%d) = tilv %d(%d), rangeMap %d \n", vectorNum,
// 	   tilvVec, m_tilvMap.VectorToModifiedBufIndex(vectorNum), transVec  );


//  char *newModVecText = getWkspWholeVectorString( tilvVec, vectorNum);  //// should this be vectornum instead of transvec?
  char *newModVecText = getWkspWholeVectorString( tilvVec, transVec );  // 153024
                                                                        // no, always use the translated vector number for fishing
                                                                        //data out of a dataBuf, otherwise you'll index wrong.
  TR_DEBUG5(PATTERN_TOOL, BIT_19, 0,
	    "PatternData::moveVectorToModBuf (%d) tv=%d, mod=%d, nmvi=%d, nmvt  %s",
	    vectorNum, transVec, fromModifiedBuf,
	    newModVecIndex,
	    m_tag.c_str() );

  //  DebugDump();


    m_modBuf.InsertVectors(newModVecIndex, newModVecText, 1);
    delete [] newModVecText;

    m_rangeMap.ReplaceVectors(vectorNum, 1, 1, newModVecIndex, 0);


    // DebugDump();

    return(newModVecIndex);
}

/**
    Generate an ascii vector string from the workspace vector vectorNum
    now, does it from the tilv map/buf.
    the vectorNum is the translated vector number (i.e.  buf index )
    and the non_trans_vector is the actual vector number

*/
char *PatternData::getWkspWholeVectorString(int vectorNum,
					    int non_trans_vector) const
{
  TR_DEBUG3(PATTERN_TOOL, BIT_19, 0, "PatternData::getWkspWholeVectorString (%d,%d) %s",
	    vectorNum,non_trans_vector, m_tag.c_str() );
    //... eliminate PDF_INDEX once everything is more stable ( VG UDIG why?)

    /// Get the data from the workspace (and try not to do too much copying,
  /// Since this will be called frequently)
    char *labelStr = getWkspVectorLabelString(non_trans_vector );  //vectorNum
    char *vectorStr = getWkspVectorString(non_trans_vector ); //vectorNum
    const char *microStr;
    // retrieve the background id instead of the microinstruction for
    // scan vectors
    PatternData * const non_const_ptr = (PatternData* const) this;

    microStr = getWkspMicroString(non_trans_vector ); //vectorNum
    const char *commentStr = getWkspVectorCommentString(non_trans_vector ); //vectorNum
    char *commentBeforeStr = getWkspPreCommentString(non_trans_vector ); //vectorNum
    char *commentAfterStr = getWkspPostCommentString(non_trans_vector ); //vectorNum

    const char *wfRefStr = getWkspWftRefString(non_trans_vector );  //vectorNum
    char *eventStr = getWkspTriggerRefString (non_trans_vector ); //vectorNum trigger in VLSI is syncref in MDSi
    char *dspControlStr = getWkspPinReferenceString(non_trans_vector );//vectorNum returns 2 char of blanks for VLSI
    char *outString = NULL;

//     int len1=-1, len2=-1;
//     if( commentBeforeStr ) len1= strlen (commentBeforeStr);
//     if( commentAfterStr ) len2= strlen (commentAfterStr );
//     printf ( "\n\ncommentBeforeStr = `%s` len %d\n", commentBeforeStr?commentBeforeStr:"NULL", len1 );
//     printf ( "commentAfterStr = `%s` len %d\n\n",  commentAfterStr?commentAfterStr :"NULL", len2 );


    // Generate the string
    outString = new char[strlen(nullToBlank(labelStr))+
			 strlen(nullToBlank(vectorStr)) + // 81770 01-20-2004 MEM
			 strlen(nullToBlank(wfRefStr)) +  // timeset
			 strlen(nullToBlank(microStr)) +  // micro
			 strlen(nullToBlank(commentStr)) + // 81770 01-20-2004 MEM
			 strlen(nullToBlank(eventStr)) +  // syncref
			 strlen(nullToBlank(dspControlStr)) + // dsp control
			 strlen(nullToBlank(commentBeforeStr)) +
			 strlen(nullToBlank(commentAfterStr)) + 50];// 81770 01-20-2004 MEM

    sprintf(outString, "\2%s\2%d\2%s\2%s\2%s\2%s\2%s\2%s\2%s\2%s\1",
	    nullToBlank(labelStr),
	    GetSignalHeaderID(non_trans_vector), // m_modBuf.GetHeaderID(vectorNum), // (int)m_patternLV->GetHeaderId(vectorNum),
	    nullToBlank(wfRefStr),   // timeset
	    nullToBlank(microStr),   // micro
	    nullToBlank(dspControlStr), // dspcontrol
	    nullToBlank(eventStr), // syncref
	    nullToBlank(commentStr),
	    nullToBlank(commentBeforeStr),
	    nullToBlank(commentAfterStr),
	    nullToBlank(vectorStr));



    // Free allocated strings
    if(labelStr) delete [] labelStr;
    if(vectorStr) delete [] vectorStr;
    if(commentBeforeStr) delete [] commentBeforeStr;
    if(commentAfterStr) delete [] commentAfterStr;
    if(eventStr) delete [] eventStr; // MSC
    if(dspControlStr) delete [] dspControlStr;
    if(commentStr) delete [] commentStr;
    return(outString);
}

/** Count the number of "lines" of text associated with a vector, including
    headers and comments, or the multi-line parts separately
*/
int PatternData::NLinesInVector(int vectorNum,
				int inlineHeaders,
                                int scanWrapMargin)
{
  int nliv=(NPreCommentLinesInVector(vectorNum) +
	    NHeaderLinesInVector(vectorNum, inlineHeaders) +
	    NPostCommentLinesInVector(vectorNum) +
	    NVectorLinesInVector(vectorNum, scanWrapMargin));

  TR_DEBUG10(PATTERN_TOOL, BIT_27, 0, "PatternData::NLinesInVector (%5d,%d,%3d) domain[%d]   bc[%d] + hd[%2d] + ac[%d] + vn[%d]=%d  %s",   //BIT_10
	    vectorNum, inlineHeaders, scanWrapMargin, GetDomainNumber(),
	    NPreCommentLinesInVector(vectorNum),
	    NHeaderLinesInVector(vectorNum, inlineHeaders),
	    NPostCommentLinesInVector(vectorNum),
	    NVectorLinesInVector(vectorNum, scanWrapMargin),
	    nliv, m_tag.c_str() );

  return(nliv);
}

/**
   Parses buffer-resident scan chains and returns the number and length
   of scan chains.  For data still in the workspace, gets the information
   from the header instead of fetching and parsing (which is expensive).
   Writes chain lengths into an array (allocated by the caller) with a
   maximum size of MAX_SCAN_PINS
   @warning [PORT] References PatternLV
   no longer const because we are no longer talking to sh,lv objects
*/
void PatternData::ParseScanData(int vectorNum,
				int *nSignals,
				int *chainLengths) // VG removed const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_10, 0, "PatternData::ParseScanData (%d, ...) %s",
	    vectorNum, m_tag.c_str() );
    // If the vector is full of scan data, and it's stored in the
    // modified data buffer, it must be parsed to determine the number
    // of lines, because the user can enter random garbage
    int fromModifiedBuf=0;
    int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);
    if(fromModifiedBuf) {
        m_modBuf.ParseScanData(transVec, nSignals, chainLengths);

	int nn=0;
	for (nn=0; nn<*nSignals; nn++)
	  {
	    TR_DEBUG4(PATTERN_TOOL, BIT_10, 0,
		      "PatternData::ParseScanData(%d)1 chainLengths[%d]=%d  %s",
		       vectorNum, nn, chainLengths[nn], m_tag.c_str() );
	  }
	return;
    }

#if 0  // UDIG we dont need this
    else {
      // direct replacement?
      int transVec = m_tilvMap.TranslateVector(vectorNum, &fromModifiedBuf);
      if(fromModifiedBuf) {
        m_tilvBuf.ParseScanData(transVec, nSignals, chainLengths);
      }
      int myhdr = m_tilvBuf.GetHeaderID(transVec);
#endif

 //patData.cpp:2176: error: passing 'const PatternData' as 'this' argument of
 //  void PatternData::fetchScanDataFromHeader(HeaderHandle, int*, int*) discards qualifiers
 // fixedish VG

      int myhdr = GetSignalHeaderID (vectorNum );
      fetchScanDataFromHeader( myhdr,  // m_patternLV->GetHeaderId(transVec),
 			       nSignals, chainLengths);

      int nn=0;
      for (nn=0; nn<*nSignals; nn++)
	{
	  TR_DEBUG4(PATTERN_TOOL, BIT_10, 0,
		    "PatternData::ParseScanData(%d)2 chainLengths[%d]=%d  %s",
		    vectorNum, nn, chainLengths[nn], m_tag.c_str() );
	}

}

/** If the scan data is still in the workspace, get the information
    from the header, because retrieving the vector string from the
    workspace for long scan data is too expensive
    VG UDIG Ive been here with the exported header scan info (untested).
    and why is this a function? turned it into a method UDIG
*/
void PatternData::fetchScanDataFromHeader( HeaderHandle headerID,
					   int *nSignals,
					   int *chainLengths)
{
  // If the scan data is still in the workspace, get the information
  // from the header, because retrieving the vector string from the
  // workspace for long scan data is too expensive

  HeaderData *hdr = GetHeaderData(headerID);
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::fetchScanDataFromHeader(%d, ... ) hdr=%X %s",
	    headerID, hdr, m_tag.c_str() );
  if(hdr == NULL) return;

  int nPins = hdr->NSignalsInHeader(); //GetNumSignals();
  int max_chain_size = hdr->ScanChainsMaxLength() + 1; // sbadalya 155046 03-03-2015
  int nScanPins = 0;


  TR_DEBUG5(PATTERN_TOOL, BIT_10, 0, "PatternData::fetchScanDataFromHeader(%d) hdr=%X, sih=%d, mcs=%d, %s",
	    headerID, hdr, nPins, max_chain_size, m_tag.c_str() );

  for(int pin=0; pin<nPins; pin++)
    {
      if(hdr->isScanSignal(pin))     // if(header->IsScanPinI(pin)) {
	{
	  if( nScanPins < MAX_SCAN_PINS)
	    // by definition the chains lengths for each chain in a vector
	    // must be equal to the length of the largest chain in the vector.
	    // This is because all chains in the vector are shifted the same
	    // amount.
	    chainLengths[nScanPins] = max_chain_size;
	  nScanPins++;
	}
    }
  *nSignals = nScanPins;

  int nn=0;
  for (nn=0; nn<nScanPins; nn++)
    {
      TR_DEBUG5(PATTERN_TOOL, BIT_10, 0,
		"PatternData::fetchScanDataFromHeader(%d,%d) chainLengths[%d]=%d  %s",
		headerID, *nSignals, nn,chainLengths[nn], m_tag.c_str() );
    }

  TR_DEBUG4(PATTERN_TOOL, BIT_10, 0, "PatternData::fetchScanDataFromHeader(%d, %d) hdr=%X %s",
	    headerID, *nSignals, hdr, m_tag.c_str() );

  return;
}

/**
   Count the number lines of vector text associated with a vector.  This is
   always 1, except for serial-scan data which is allowed to wrap around.
   For scan pins, optionally returns the scan chain parsing results, the
   number of separate pins represented and the chain length of each pin
   (including possible separating semicolon).
   @param nSignals is defaulted to NULL
   @param chainLengths (sigStartLines) is defaulted to NULL
   @pdarm shid is defaulted to -1.

*/
 int PatternData::NVectorLinesInVector(int vectorNum,     // vector number
				       int wrapMargin,    // inlineHeaders or not?
				       int *nSignals,     // some scan thing
				       int *chainLengths, // sigStartLines ??
				       int shid )         // signal header number
{
  TR_DEBUG4(PATTERN_TOOL, BIT_10, 0, "PatternData::NVectorLinesInVector(%d,%d,..., %d) %s",
	vectorNum, wrapMargin, shid, m_tag.c_str() );
     // For ordinary vectors, the number of lines is always 1

  HeaderHandle headerid (shid);
  if(headerid == NULL_HEADER_HANDLE ) //was if(headerid.Valid() == FALSE)
    headerid = GetSignalHeaderID(vectorNum);

  HeaderData *header = GetHeaderData(headerid);

  // this shouldn't happen, but during the multi-segment pattern re-write,
  // there were error conditions that caused this to happen and the tool
  // crashed -- 07-11-03 MEM 76479
  if( header == NULL ) {
    if(nSignals != NULL)
      *nSignals = 0;
    return (1);   //UDIG VG changed to make it count non-resident vectors as a nominal value, was return(0);
  }
  // end  -- 07-11-03 MEM 76479

  if( header->ScanChainsMaxLength() == 0 ) {   // if(!header->ContainsScanPins() ) {
    if(nSignals != NULL)
      *nSignals = 0;
    return(1);
  }

  // Find out the number of signals and the lengths of each scan chain.
  // If caller doesn't need a copy of parse results, use an internal one

  // Changed this array to static in case 'chainLenths' does point to it.
  static int intChainLengths[MAX_SCAN_PINS];
  int intNSignals = 0;
  if(chainLengths == NULL)
    chainLengths = intChainLengths;
  if(nSignals == NULL)
    nSignals = &intNSignals;
  ParseScanData(vectorNum, nSignals, chainLengths);

  // Count the number of lines
  int nLines = 0;
  for(int s=0; s < *nSignals && s < MAX_SCAN_PINS; s++)
    nLines += Max(1, (chainLengths[s]-1) / wrapMargin + 1);

  TR_DEBUG6(PATTERN_TOOL, BIT_10, 0, "PatternData::NVectorLinesInVector(%d,%d,%d,%d)=%d %s",
	    vectorNum, wrapMargin, *nSignals, shid, nLines, m_tag.c_str() );

  return(nLines);
}

/**
   Return true if vectorNum is a serial-scan "vector" (has a serial-scan header)
   @warning [PORT] References EVO_SignalHeader
*/
int PatternData::IsScanVector(int vectorNum,
			      int shid)
{
//   TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::IsScanVector (%d,%d) %s",
// 	    vectorNum, shid, m_tag.c_str() );

  //int vshid = GetSignalHeaderID(vectorNum);
  HeaderData *hdr = GetHeaderData( shid );
  TR_DEBUG5(PATTERN_TOOL, BIT_10, 0, "PatternData::IsScanVector (%d,%d) %X %s  %s",
	    vectorNum, shid,hdr, hdr?(hdr->IsScanHeader()?"true":"false"):"nohdr",  m_tag.c_str() );
  if (hdr)
    return ( hdr->IsScanHeader() ); // and go forward

    return FALSE;
}

/**
   Translate a character position within a serial-scan vector to it's
   signal and offset from the start of the signal.  Uses HeaderData
   routine of the same name when the vector still resides in the
   workspace.  If the vector is in the modified data buffer, though,
   the vector must be parsed, because scan chains may be wrong length.
*/
void PatternData::ScanPosToSignalOffset(int vectorNum,
					int pos,
					int *signal,
                                        int *posInSignal)// VG removed const
{
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::ScanPosToSignalOffset (%d,%d , ... ) %s",
	    vectorNum, pos, m_tag.c_str() );
    int chainLengths[MAX_SCAN_PINS];
    int nSignals = 0;
    ParseScanData(vectorNum, &nSignals, chainLengths);
    int nChars = 0;
    int s=0;
    for( s=0; s < nSignals && s < MAX_SCAN_PINS; s++) {
        if(pos < nChars + chainLengths[s]) {
            *signal = s;
            *posInSignal = pos - nChars;
            return;
        }
        nChars += chainLengths[s];
    }
    *signal = s;
    *posInSignal = pos - nChars;
  TR_DEBUG5(PATTERN_TOOL, BIT_10, 0, "PatternData::ScanPosToSignalOffset(%d,%d,%d,=%d) %s",
	    vectorNum, pos, *signal,  *posInSignal, m_tag.c_str() );
}

/** Translate a character position within a serial-scan vector to a
    column based on wrapping and signal separators.
*/
int PatternData::ScanPosToColumn(int vectorNum,
				 int pos,
				 int wrapMargin)// VG removed const
{
  TR_DEBUG4(PATTERN_TOOL, BIT_10, 0, "PatternData::ScanPosToColumn (%d,%d,%d) %s",
	    vectorNum, pos,wrapMargin, m_tag.c_str() );
  int chainLengths[MAX_SCAN_PINS];
  int nSignals = 0;
  ParseScanData(vectorNum, &nSignals, chainLengths);
  int nChars = 0;
  for(int s=0; s<nSignals && s<MAX_SCAN_PINS; s++)
    {
      if( pos < nChars + chainLengths[s])
	{
	  TR_DEBUG6(PATTERN_TOOL, BIT_10, 0,
		    "PatternData::ScanPosToColumn (%d,%d,%d) %s, r1 chars=%d =%d",
		    vectorNum, pos,wrapMargin, m_tag.c_str(),
		    nChars, ((pos - nChars) % wrapMargin)  );
	  return(pos - nChars) % wrapMargin;
	}
      nChars += chainLengths[s];
    }
  TR_DEBUG6(PATTERN_TOOL, BIT_10, 0,
	    "PatternData::ScanPosToColumn (%d,%d,%d) %s, r2 chars=%d =%d",
	    vectorNum, pos,wrapMargin, m_tag.c_str(),
	    nChars, ((pos - nChars) % wrapMargin)  );

  return(pos - nChars) % wrapMargin;
}

/** Count the number of pre-vector comment lines attached to vector
 */
int PatternData::NPreCommentLinesInVector(int vectorNum) const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_10, 0, "PatternData::NPreCommentLinesInVector (%d) %s",
	vectorNum , m_tag.c_str());
    int fromModifiedBuf = 0;
    int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);
    if(fromModifiedBuf)
        return(m_modBuf.NLinesInField(transVec, m_modBuf.GetCommentBeforeField()));

    TR_DEBUG4(PATTERN_TOOL, BIT_10, 0, "PatternData::NPreCommentLinesInVector (%d) %s fallto vec%d, mod%d",
	      vectorNum, m_tag.c_str(),transVec,fromModifiedBuf );

    return(countCommentLines(transVec, COMMENT_BEFORE_VECTOR));
}

/** Return true if vector has pre-vector comments attached
*/
int PatternData::VectorHasPreComment(int vectorNum) const
{
  int fromModifiedBuf=0;
  int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);

  TR_DEBUG4(PATTERN_TOOL, BIT_10, 0, "PatternData::VectorHasPreComment(%d) %s, tv[%d] mod%d ",
	    vectorNum, m_tag.c_str(), transVec, fromModifiedBuf );

  if(fromModifiedBuf)
    return(!m_modBuf.FieldIsEmpty(transVec, m_modBuf.GetCommentBeforeField()));


  int hc = 0;
  hc = hasComment(transVec, COMMENT_BEFORE_VECTOR);
  TR_DEBUG5(PATTERN_TOOL, BIT_10, 0, "PatternData::VectorHasPreComment(%d) %s fallto vec%d,mod%d,has=%d",
	    vectorNum, m_tag.c_str(), transVec, fromModifiedBuf, hc );
  return(hc);
}

/** Count the number of post-vector comment lines attached to vector
 */
int PatternData::NPostCommentLinesInVector(int vectorNum) const
{
   // Look up the data source in the range map to see whether the data is
  // in the modified-data buffer or the workspace, and translate the vector
    // number to a modBuf vector index or a workspace vector index
  int fromModifiedBuf=0;
  int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);
  TR_DEBUG4(PATTERN_TOOL, BIT_10, 0, "PatternData::NPostCommentLinesInVector (%d) %s, tv[%d] mod=%d",
	    vectorNum, m_tag.c_str(), transVec,fromModifiedBuf);

  // If it's in the modified buffer, it's already all in one field
  if(fromModifiedBuf)
    return( m_modBuf.NLinesInField(transVec, m_modBuf.GetCommentAfterField()));

   TR_DEBUG4(PATTERN_TOOL, BIT_10, 0, "PatternData::NPostCommentLinesInVector (%d) %s fallto vec%d,mod%d",
	     vectorNum, m_tag.c_str(),transVec,fromModifiedBuf );

  // If it's still in the workspace, collect the appropriate comments together
  return(countCommentLines(transVec, COMMENT_AFTER_VECTOR));
}

/** Return true if vector has post-vector comments attached
 */
int PatternData::VectorHasPostComment(int vectorNum) const
{
     // Look up the data source in the range map to see whether the data is
    // in the modified-data buffer or the workspace, and translate the vector
    // number to a modBuf vector index or a workspace vector index
    int fromModifiedBuf=0;
    int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);
    TR_DEBUG4(PATTERN_TOOL, BIT_10, 0, "PatternData::VectorHasPostComment (%d) %s, tv[%d], mod=%d",
	vectorNum, m_tag.c_str(), transVec, fromModifiedBuf );

    // If it's in the modified buffer, it's already all in one field
    if(fromModifiedBuf)
        return(!m_modBuf.FieldIsEmpty(transVec, m_modBuf.GetCommentAfterField()));

    TR_DEBUG4(PATTERN_TOOL, BIT_10, 0, "PatternData::VectorHasPostComment (%d) %s fallto vec%d,mod%d",
	      vectorNum, m_tag.c_str(), transVec, fromModifiedBuf );

    // If it's still in the workspace, collect the appropriate comments together
    return(hasComment(transVec, COMMENT_AFTER_VECTOR));
}

/** If headers are drawn in-line with data, count the number of "lines" of
 header height that must be drawn, lines being space for characters of
 the longest header signal name.
*/
int PatternData::NHeaderLinesInVector(int vectorNum,
				      int inlineHeaders,
                                      int prev_shid,
				      int shid)
{
  TR_DEBUG5(PATTERN_TOOL, BIT_10, 0, "PatternData::NHeaderLinesInVector(%d,%d,%d,%d) %s",
	vectorNum, inlineHeaders, prev_shid, shid, m_tag.c_str() );
    if(vectorNum == 0 || !inlineHeaders)
        return(0);
   HeaderHandle headerID(shid);
   HeaderHandle lastHeaderID(prev_shid);

    if(lastHeaderID == NULL_HEADER_HANDLE ) //  if(lastHeaderID.Valid() == FALSE)
    {
        headerID = GetSignalHeaderID(vectorNum);
        lastHeaderID = GetSignalHeaderID(vectorNum-1);
    }
    if(headerID == lastHeaderID)
        return(0);
    return(HeaderHeight(headerID)); // 116590 AE 12-13-07
}

/** Return true if vector has a different header than it's predecesor
    prev_shid and shid are passed in if this was called form the drawVector
    method so the GetSignalHeaderID method does not have to be called in
    that case.
*/
int PatternData::VectorChangesHeader(int vectorNum,
				     int prev_shid,
				     int shid) const
{
  TR_DEBUG4(PATTERN_TOOL, BIT_10, 0, "PatternData::VectorChangesHeader(%d,%d,%d ) %s",
	vectorNum, prev_shid, shid, m_tag.c_str() );
    if(vectorNum == 0)
        return(FALSE);
    HeaderHandle prev_headerid = HeaderHandle(prev_shid);
    int header_changed = FALSE;
     if(prev_headerid != NULL_HEADER_HANDLE ) // if(prev_headerid.Valid())
        header_changed = prev_shid != shid;
    else
        header_changed = GetSignalHeaderID(vectorNum) != GetSignalHeaderID(vectorNum-1);
     return(header_changed);
}


////////////////////////////
// 116590 AE 12-13-07 begin
//
/** Find the maximum over all column headers' maximum heights.
 */
int PatternData::MaxHeaderHeight()
{
  TR_DEBUG2(PATTERN_TOOL, BIT_10, 0, "PatternData::MaxHeaderHeight(): domain[%d] entered %s", GetDomainNumber(), m_tag.c_str());

  int maxHeight = 0;

  maxHeight = Max(maxHeight, MaxSignalHeaderHeight());
  maxHeight = Max(maxHeight, MaxTriggerHeaderHeight());
  maxHeight = Max(maxHeight, MaxDSPHeaderHeight());

  TR_DEBUG2(PATTERN_TOOL, BIT_10, 0, "PatternData::MaxHeaderHeight(): returning %d %s", maxHeight, m_tag.c_str());
  return maxHeight;
}

/** Find the maximum height of any signal header in the pattern
    @warning [PORT] References EVO_TIPattern
*/
int PatternData::MaxSignalHeaderHeight()
{
  int maxHeight = 0;
  int shht = 0, shid = 0;

  const HeaderDataArray *hda = GetHeaderDataArray( m_domainNumber );
  if ( hda )
    {
      int nn = 0;
      for ( nn=0; nn< hda->NumHeaders(); nn++ )
	{
	  HeaderData *got = hda->GetHeaderByIndex(nn);
	  if ( got )
	    {
	      shid = got->GetID();
	      shht = SignalHeaderHeight( shid );
	      TR_DEBUG4(PATTERN_TOOL, BIT_11, 0,
			"PatternData::MaxSignalHeaderHeight(): hdr[%d]id[%d]=%d max=%d",
			nn, shid, shht, maxHeight );
	      maxHeight = Max(maxHeight, shht );
	    }
	}
    }
  return maxHeight;
}

/** Find the maximum height of any trigger header in the pattern
    NOTE: Trigger in VLSI is syncref in MDSI.
    @warning [PORT] References EVO_TIPatten
*/
int PatternData::MaxTriggerHeaderHeight()
{
  int maxHeight = 0;
  int shht = 0, shid = 0;

  const HeaderDataArray *hda = GetHeaderDataArray( m_domainNumber );
  if ( hda )
    {
      int nn = 0;
      for ( nn=0; nn<hda->NumHeaders(); nn++ )
	{
	  HeaderData *got = hda->GetHeaderByIndex(nn);
	  if ( got )
	    {
	      shid = got->GetID();
	      shht = TriggerHeaderHeight( shid );
	      TR_DEBUG4(PATTERN_TOOL, BIT_11, 0,
			"PatternData::MaxTriggerHeaderHeight(): hdr[%d]id[%d]=%d max=%d",
			nn, shid, shht, maxHeight );
	      maxHeight = Max(maxHeight, shht );
	    }
	}
    }
   return maxHeight;
}

/** Find the maximum height of any DSP header in the pattern
    @warning [PORT] References  EVO_TIPattern
*/
int PatternData::MaxDSPHeaderHeight()
{
  int maxHeight = 0;
  int shht = 0, shid = 0;

  const HeaderDataArray *hda = GetHeaderDataArray( m_domainNumber );
  if ( hda )
    {
      int nn = 0;
      for ( nn=0; nn<hda->NumHeaders(); nn++ )
	{
	  HeaderData *got = hda->GetHeaderByIndex(nn);
	  if ( got )
	    {
	      shid = got->GetID();
	      shht = DSPHeaderHeight ( shid );
	      TR_DEBUG4(PATTERN_TOOL, BIT_11, 0,
			"PatternData::MaxDSPHeaderHeight(): hdr[%d]id[%d]=%d max=%d",
			nn, shid, shht, maxHeight );
	      maxHeight = Max(maxHeight, shht );
	    }
	}
    }
   return maxHeight;
}

/** Find the height (in rows of characters) of a given header
    The idea is to compute the maximum over all column headers.
*/
int PatternData::HeaderHeight(HeaderHandle headerID)
{
   TR_DEBUG2(PATTERN_TOOL, BIT_20, 0, "  PatternData::HeaderHeight(%d): entered %s", int(headerID), m_tag.c_str());

   int height = 0;
   height = Max(height, SignalHeaderHeight(headerID));
   height = Max(height, TriggerHeaderHeight(headerID));
   height = Max(height, DSPHeaderHeight(headerID));

   TR_DEBUG2(PATTERN_TOOL, BIT_20, 0, "PatternData::HeaderHeight(%d): returning %d", int(headerID), height);
   return height;
}

/** Find the height (in rows of characters) of a signal header
    @warning [PORT] References EVO_SignalHeader
*/
int PatternData::SignalHeaderHeight(HeaderHandle headerID)
{
  int height = 1;

  HeaderData *hdr = GetHeaderData(headerID);
  if (hdr)
    {
      height = Max(height, hdr->MaxHeightInChars() );
    }

  return height;
}

/** Find the height (in rows of characters) of a trigger header
    NOTE: Trigger in VLSI is syncref in MDSI.
    @warning [PORT] References EVO_SignalHeader, PatternLV
*/
int PatternData::TriggerHeaderHeight(HeaderHandle headerID)
{
   int height = 0;
   HeaderData *hdrx = GetHeaderData(headerID);
   if (hdrx)
     {
       height = Max(height, hdrx->SyncRefHeight() );
     }
   TR_DEBUG3(PATTERN_TOOL, BIT_23, 0, "    PatternData::TriggerHeaderHeight(%d) = %d %s", int(headerID), height, m_tag.c_str());
   return height;
}

/** Find the height (in rows of characters) of a DSP header
    @warning [PORT] References PatternLV
*/
int PatternData::DSPHeaderHeight(HeaderHandle headerID)
{
  int height = 0;
   HeaderData *hdrx = GetHeaderData(headerID);
   if (hdrx)
     {
       height = Max(height, hdrx->DspRefHeight() );
     }
   TR_DEBUG3(PATTERN_TOOL, BIT_25, 0, "    PatternData::DSPHeaderHeight(%d) = %d %s", int(headerID),height, m_tag.c_str() );
  return height;
}
//
// 116590 AE 12-14-07 end
//////////////////////////

/** Get the header id of the default signal header for this pattern.
    Returns NULL_HEADER_HANDLE if pattern has no default header.
*/
HeaderHandle PatternData::GetDefaultSignalHeaderID() const
{
  const HeaderDataArray *hda = GetHeaderDataArray( m_domainNumber );

  TR_DEBUG2(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::GetDefaultSignalHeaderID()=%d %s",
	    hda ?hda->GetDefaultId(): NULL_HEADER_HANDLE,
	    m_tag.c_str() );

   if ( hda )
    return hda->GetDefaultId();

  return NULL_HEADER_HANDLE;                  // otherwise no headers
}


// returns signal header id from a vector, searching the modbuf
// 1st, and if it is not found there in the tilvbuf.
HeaderHandle PatternData::GetSignalHeaderID(int vectorNum) const
{
    int shid = GetDefaultSignalHeaderID();
    if (shid < 0)
	shid = NULL_HEADER_HANDLE;

  int fromModifiedBuf=0;
  int transVec = m_rangeMap.TranslateVector (vectorNum, &fromModifiedBuf); // QueryVector
   if( fromModifiedBuf && transVec > -1 )
    {
      shid = m_modBuf.GetHeaderID(transVec);
      TR_DEBUG5(PATTERN_TOOL, BIT_21, 0,  // BIT_21
		"PatternData::GetSignalHeaderID(%d) TranslateVector[%d %s] shid=%d   %s",
		vectorNum, transVec, fromModifiedBuf?"MBUF":"x", shid, m_tag.c_str() );

      if (shid == -2 ) // this is WRONG a modbuf vector should not do this, see if the
	{ // sh and vector fields have content...
	  char *shstr = GetFieldString( transVec, PDFV_HEADER );
	  char *vecstr = GetFieldString( transVec, PDFV_VECTOR );
	  TR_DEBUG8(PATTERN_TOOL, BIT_28, 0,  // BIT_21
		    "PatternData::GetSignalHeaderID(%d,%d) MBUF shid=%d  str=`%s`,`%s` m_rangeMap[%d,%d]   %s",
		    vectorNum,transVec, shid, shstr, vecstr, m_rangeMap.NVectors(), m_modBuf.NVectors(),
		    m_tag.c_str() );

	  delete [] shstr;
	  delete [] vecstr;
	}
      return( shid );
    }

   //UDIG get it from the virtual pattern layer (tilv) if the vector is mapped
   int fromModifiedBuf2=0;
   //   int transVec2 = m_tilvMap.QueryVector (vectorNum, &fromModifiedBuf2); // TranslateVector  // to fix copy/paste issues
   int transVec2 = m_tilvMap.QueryVector (transVec, &fromModifiedBuf2); // TranslateVector
   if ( fromModifiedBuf2 && transVec2 > -1 )
     {
       shid = m_tilvBuf.GetHeaderID(transVec2);
       TR_DEBUG7(PATTERN_TOOL, BIT_21, 0, //BIT_21
		 "PatternData::GetSignalHeaderID(%d) MBUF[%d %s] failed, QueryVector[%d %s] shid=%d    %s",
		 vectorNum, transVec, fromModifiedBuf?"TILV":"x",
		 transVec2, fromModifiedBuf2?"TILV":"x", shid, m_tag.c_str());
       if ( shid == -2 )
	 return GetDefaultSignalHeaderID();

      return shid;
     }

   return shid;
}

/** Create a string containing concatenating all labels associated vector
    workspace vector "vectorNum".  Returned string must be freed by caller.
    @warning [PORT] References PatternLV
*/
char *PatternData::getWkspVectorLabelString(int vectorNum) const
{
  int len = 2;
  char *nullStr = NULL;
  const char* strx = NULL;
  int fromMyBuf=0;
  int transVec = m_tilvMap.TranslateVector(vectorNum, &fromMyBuf);
  if(fromMyBuf)
    strx = m_tilvBuf.GetField( transVec, m_tilvBuf.GetLabelField() );

  TR_DEBUG5(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::getWkspVectorLabelString(%d) mod%d m_tilvBuf[%d]= `%s` %s",
	    vectorNum, fromMyBuf, transVec, strx?strx:"NULL", m_tag.c_str() );

  if (strx)
    {
      len = strlen (strx);
      nullStr = new char[len+1];
      memset( nullStr, 0, sizeof(char)*(len+1) ); // clear
      strcpy ( nullStr, strx );

      delete [] strx;  // and get rid of the original string -- valgrind
      strx = NULL;
     }
  else
    {
      nullStr = new char[ len ]; // alloc
      memset( nullStr, 0, sizeof(char)*len ); // clear
    }
  return(nullStr);
}

/**
   Determine the length of the label for a vector, concatenating all labels
   associated vector workspace vector "vectorNum" together
   @warning [PORT] References PatternLV
*/
int PatternData::getWkspVectorLabelLength(int vectorNum) const
{
  /// @warn get from m_tilvBuf, m_tilvMap, the virtual tipatternlv...
  int wvll = 0;
  int fromMyBuf=0;
  int transVec = m_tilvMap.QueryVector(vectorNum, &fromMyBuf);
  if(fromMyBuf && transVec > -1 )
    {
      const char *tmp = m_tilvBuf.GetField(transVec, m_tilvBuf.GetLabelField() ); // was vectorNum
      if (tmp)
	{
	  wvll = strlen(tmp);
	  delete [] tmp;  // free the memory -- valgrind
	  tmp = NULL;
	}
      TR_DEBUG3(PATTERN_TOOL, BIT_21, 0,
		"PatternData::getWkspVectorLabelLength (%d) = %d %s",
		vectorNum, wvll, m_tag.c_str() );
    }
  return wvll;
}

/** Return an allocated string containing the vector data from the
    workspace, converted into the current local data buffer format.
    Returned string must be freed by caller
    @warning [PORT] References PatternLV,
*/
char *PatternData::getWkspVectorString(int vectorNum) const
{
  // Get the decompiled vector string.  Note that the header and waveRef
  // parameters are not return values as Gary had originally determined.
  // At least, if the header is not pre-set to the proper header, the
  // first vector after a header change will alternate between the correct
  // header and the header for the previous vector!

  int len = 2;
  char *nullStr = NULL;
  const char* strx = NULL;

  int fromMyBuf=0;
  int transVec = m_tilvMap.QueryVector(vectorNum, &fromMyBuf); // TranslateVector
  if(fromMyBuf && transVec> -1 )
    strx = m_tilvBuf.GetField( transVec, m_tilvBuf.GetVectorField());

  // else ... there should be something here to indicate
  // weve gone off the map/buf

  TR_DEBUG5(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::getWkspVectorString(v%d) mod%d m_tilvBuf[%d]=`%s` %s",
	    vectorNum, fromMyBuf, transVec, strx?strx:"NULL", m_tag.c_str() );
  if (strx)
    {
      len = strlen (strx);
      nullStr = new char[len+1];
      memset( nullStr, 0, sizeof(char)*(len+1)); // clear
      strcpy ( nullStr, strx );

      delete [] strx;  // and get rid of the original string -- valgrind
      strx = NULL;
    }
  else
    {
      nullStr = new char[ len ]; // alloc
      memset( nullStr, 0, sizeof(char)*len ); // clear
    }
    return(nullStr);
}


/**
 * Return an allocated string containing the WFTREf data from
 * the workspace, converted into the current local data buffer
 * format. Returned string must be freed by caller
 *
 * @param vectorNum
 *
 * @return converted string
*/
char *PatternData::getWkspWftRefString(int vectorNum) const  // VG UDIG
{
  int len = 2;
  char *nullStr = NULL;
  const char* strx = NULL;
  int fromMyBuf=0;
  int transVec = m_tilvMap.QueryVector(vectorNum, &fromMyBuf);  //TranslateVector convert vector number to buf index
  if(fromMyBuf && transVec> -1 )
    strx = m_tilvBuf.GetField( transVec, m_tilvBuf.GetWftField() );

  TR_DEBUG5(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::getWkspWftRefString (v%d) mod%d m_tilvBuf[%d]= `%s` %s",
	    vectorNum,fromMyBuf,transVec,strx?strx:"NULL", m_tag.c_str() );
  if (strx)
    {
      len = strlen (strx);
      nullStr = new char[len+1];
      memset( nullStr, 0, sizeof(char)*(len+1)); // clear
      strcpy ( nullStr, strx );

      delete [] strx;  // and get rid of the original string -- valgrind
      strx = NULL;
    }
  else
    {
      nullStr = new char[ len ]; // alloc
      memset( nullStr, 0, sizeof(char)*len ); // clear
    }
    return(nullStr);
}

/**
 * Return an allocated string containing the microcode data
 * from the workspace, converted into the current local data
 * buffer format. Returned string must be freed by caller
 * @warning Has scan implications?
 * @param vectorNum
 * @return converted string
*/
char *PatternData::getWkspMicroString(int vectorNum) const  // VG UDIG
{
  int len = 2;
  char *nullStr = NULL;
  const char* strx = NULL;
  int fromMyBuf=0;
  int transVec = m_tilvMap.QueryVector(vectorNum, &fromMyBuf);  //TranslateVector convert vector number to buf index
  if(fromMyBuf && transVec> -1 )
    strx = m_tilvBuf.GetField( transVec, m_tilvBuf.GetMicroField() );

  TR_DEBUG5(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::getWkspMicroString(v%d) mod%d m_tilvBuf[%d]= `%s` %s",
	    vectorNum, fromMyBuf, transVec, strx?strx:"NULL", m_tag.c_str() );
  if (strx)
    {
      len = strlen (strx);
      nullStr = new char[len+1];
      memset( nullStr, 0, sizeof(char)*(len+1) ); // clear
      strcpy ( nullStr, strx );

      delete [] strx;  // and get rid of the original string -- valgrind
      strx = NULL;
    }
  else
    {
      nullStr = new char[ len ]; // alloc
      memset( nullStr, 0, sizeof(char)*len ); // clear
    }
    return(nullStr);
}


/**
 * Return an allocated string containing the DSP Control data from
 * the workspace, converted into the current local data buffer
 * format. Returned string must be freed by caller MSDI
 *
 * @param vectorNum
 *
 * @return converted string
 @warning [PORT] References PatternLV
*/
char *PatternData::getWkspPinReferenceString(int vectorNum) const
{

  int len = 2;
  char *nullStr = NULL;
  const char* strx = NULL;
  int fromMyBuf=0;
  int transVec = m_tilvMap.QueryVector(vectorNum, &fromMyBuf);  // TranslateVector convert vector number to buf index
  if(fromMyBuf && transVec > -1)
    strx = m_tilvBuf.GetField( transVec, m_tilvBuf.GetDSPField() );

  TR_DEBUG5(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::getWkspPinReferenceString (v%d) mod%d, m_tilvBuf[%d]= `%s` %s",
	    vectorNum, fromMyBuf, transVec, strx?strx:"NULL", m_tag.c_str() );
  if (strx)
    {
      len = strlen (strx);
      nullStr = new char[len+1];
      memset( nullStr, 0, sizeof(char)*(len+1) ); // clear
      strcpy ( nullStr, strx );

      delete [] strx;  // and get rid of the original string -- valgrind
      strx = NULL;
    }
  else
    {
      nullStr = new char[ len ]; // alloc
      memset( nullStr, 0, sizeof(char)*(len) ); // clear
    }
    return(nullStr);
}


/** Return an allocated string containing the trigger data from the
    workspace, converted into the current local data buffer format.
    Returned string must be freed by caller MSC
    @warning [PORT] References PatternLV
*/
char *PatternData::getWkspTriggerRefString(int vectorNum) const
{
    /// \todo FIXME DMSD needs to do something
    ///  if(!m_modBuf.IsVLSI()){ return NULL;}
  int len = 2;
  char *nullStr = NULL;
  const char* strx = NULL;
  int fromMyBuf=0;
  int transVec = m_tilvMap.QueryVector(vectorNum, &fromMyBuf);  // TranslateVector convert vector number to buf index
  if(fromMyBuf && transVec > -1 )
    strx = m_tilvBuf.GetField( transVec, m_tilvBuf.GetEventField() );

  TR_DEBUG5(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::getWkspTriggerRefString (v%d) mod%d m_tilvBuf[%d]= `%s` %s",
	    vectorNum, fromMyBuf, transVec, strx?strx:"NULL", m_tag.c_str() );

  if (strx)
    {
      len = strlen (strx);
      nullStr = new char[len+1];
      memset( nullStr, 0, sizeof(char)*(len+1) ); // clear
      strcpy ( nullStr, strx );

      delete [] strx;  // and get rid of the original string -- valgrind
      strx = NULL;
    }
  else
    {
      nullStr = new char[ len ]; // alloc
      memset( nullStr, 0, sizeof(char)*len ); // clear
    }
    return(nullStr);
}

/** Return comment field text from workspace.  Returned string is statically
    allocated
*/
const char *PatternData::getWkspVectorCommentString(int vectorNum) const
{
  int len = 2;
  char *nullStr = NULL;
  const char* strx = NULL;
  int fromMyBuf=0;
  int transVec = m_tilvMap.QueryVector (vectorNum, &fromMyBuf);  // TranslateVector convert vector number to buf index
  if(fromMyBuf && transVec > -1 )
    strx = m_tilvBuf.GetField( transVec, m_tilvBuf.GetCommentField() );
  TR_DEBUG5(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::getWkspVectorCommentString(%d) mod%d m_tilvBuf[%d]= %s %s",
	    vectorNum, fromMyBuf, transVec, strx?strx:"NULL", m_tag.c_str() );
  if (strx)
    {
      len = strlen (strx);
      nullStr = new char[len+1];
      memset( nullStr, 0, sizeof(char)*(len+1) ); // clear
      strcpy ( nullStr, strx );

      delete [] strx;  // and get rid of the original string -- valgrind
      strx = NULL;
    }
  else
    {
      nullStr = new char[ len ]; // alloc
      memset( nullStr, 0, sizeof(char)*len ); // clear
    }
    return(nullStr);
}

/** Collect full-width comments between and after vectors into one single
    string and return.  String must be freed by caller
*/
char *PatternData::GetPostCommentString(int vectorNum) const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::GetPostCommentString (%d) %s",
	    vectorNum, m_tag.c_str() );

    int fromModifiedBuf=0;
    int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);
    if(fromModifiedBuf)
        return(m_modBuf.GetField(transVec, m_modBuf.GetCommentAfterField()));

    return(getWkspPostCommentString(transVec));
}

/** Collect full-width comments after vectors into one single
    string and return.  String must be freed by caller
*/
char *PatternData::getWkspPostCommentString(int vectorNum) const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::getWkspPostCommentString(%d) %s",
	    vectorNum, m_tag.c_str() );

  //needs tilv trans
  int fromMyBuf=0;
  int transVec = m_tilvMap.QueryVector (vectorNum, &fromMyBuf); // TranslateVector convert vector number to buf index
  return(copyCommentStrings(transVec, COMMENT_AFTER_VECTOR));
}

/** Get text of pre-vector comment
 */
char *PatternData::GetPreCommentString(int vectorNum) const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::GetPreCommentString (%d) %s",
	    vectorNum, m_tag.c_str() );
    int fromModifiedBuf=0;
    int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);
    if(fromModifiedBuf)
        return(m_modBuf.GetField(transVec, m_modBuf.GetCommentBeforeField()));

    return(getWkspPreCommentString(transVec));
}

/** Get text of pre-vector comment from a workspace vector
 */
char *PatternData::getWkspPreCommentString(int vectorNum) const
{
  TR_DEBUG2(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::getWkspPreCommentString (%d) %s",
	    vectorNum, m_tag.c_str() );

  //needs tilv trans
  int fromMyBuf=0;
  int transVec = m_tilvMap.QueryVector (vectorNum, &fromMyBuf); // TranslateVector convert vector number to buf index
  return( copyCommentStrings( transVec, COMMENT_BEFORE_VECTOR)); //vectorNum
}

//
/// Return an allocated string with the contents of a data field given by
/// "field".  String must be freed by caller.
//
char *PatternData::GetFieldString(int vectorNum,   /// real vector number
				  int field) const /// field number
{
  char *retstr = NULL;
  int fromModifiedBuf=0;
  int transVec = m_rangeMap.QueryVector(vectorNum, &fromModifiedBuf); // is there a difference between QueryVector and TranslateVector here?

//   TR_DEBUG5(PATTERN_TOOL, BIT_21, 0, //BIT_21
// 	    "PatternData::GetFieldString(%d,%s) QueryVector fromModifiedBuf=%d, tv=%d           %s",
// 	    vectorNum, fieldStr(field), fromModifiedBuf, transVec, m_tag.c_str() );

  if( fromModifiedBuf && transVec > -1 )
    {
      retstr = m_modBuf.GetField(transVec, field);
      TR_DEBUG6(PATTERN_TOOL, BIT_21, 0, //BIT_21
		"PatternData::GetFieldString(%d,%s) QueryVector fromMB=%d MB[%d]=`%s`          %s\n",
		vectorNum, fieldStr(field), fromModifiedBuf, transVec, retstr?retstr:"NULL", m_tag.c_str());
      return( retstr );
    }

  // retstr = getWkspFieldString(transVec, field, vectorNum );  // is transvect right here? no
  // retstr = getWkspFieldString( vectorNum, field, vectorNum );  // is transvect right here?
  retstr = getWkspFieldString( transVec, field, transVec );  // is transvect right here? --YES or else cut doesn't work.
  TR_DEBUG4(PATTERN_TOOL, BIT_21, 0, //BIT_21
	    "PatternData::GetFieldString(%d,%s) getWkspFieldString tilvB=`%s`           %s",
	    vectorNum, fieldStr(field), retstr?retstr:"NULL", m_tag.c_str() );

  return ( retstr );
}

/** Return an allocated string with the contents of a data field given by
    "field", between "startPos" and "endPos".  String must be freed by caller.
*/
char *PatternData::GetFieldRange(int vectorNum,
				 int field,
				 int startPos,
                                 int endPos) const
{
    int fromModifiedBuf=0;
    int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);
    if(fromModifiedBuf)
        return(m_modBuf.GetFieldRange(transVec, field, startPos, endPos));
    char *string = getWkspFieldString(transVec, field, vectorNum);
    char *outPtr = string;
    for(int i=0; i < endPos && string[i] != '\0'; i++)
        if(i >= startPos)
            *outPtr++ = string[i];
    *outPtr = '\0';
    return(string);
}


/** Return the contents of a field text from a workspace vector.  Returned
    string must be freed by caller
*/
char *PatternData::getWkspFieldString(int vectorNum,
				      int field,
				      int non_trans_vector) const
{
  TR_DEBUG4(PATTERN_TOOL, BIT_10, 0,
	    "PatternData::getWkspFieldString(%d,%s,%d) %s",
	    vectorNum, fieldStr(field), non_trans_vector, m_tag.c_str() );

  switch(field)
    {
    case PDFV_LABEL:
      return(getWkspVectorLabelString(vectorNum));
    case PDFV_VECTOR:
      return(getWkspVectorString(vectorNum));
    case PDFV_DSP:
      return(getWkspPinReferenceString(vectorNum));
    case PDFV_COMMENT:
      {
	const char *origcomment = getWkspVectorCommentString(vectorNum);
	char *mycomment = strDup(nullToBlank(origcomment));
	if (origcomment) delete [] origcomment;
	return( mycomment );// 81770 01-20-2004 MEM
      }
    case PDFV_COMMENT_BEFORE:
      return(getWkspPreCommentString(vectorNum));
    case PDFV_COMMENT_AFTER:
      return(getWkspPostCommentString(vectorNum));
    case PDFV_SYNC: // MSC
      return(getWkspTriggerRefString(vectorNum));
    case PDFV_WFREF:
      return(getWkspWftRefString(vectorNum));
    case PDFV_MICRO:
      return(getWkspMicroString(vectorNum));
    default:
      char *string = new char[2];
      string[0] = '\0';
      return(string);
    }
}

/** Return the number of horizontal bytes of text in the vector field after
    signal hiding has been applied to normal vectors and wrapping has been
    applied to scan data.
*/
int PatternData::VectorVisFieldLength(int vectorNum,
				      int scanWrapMargin) const
{
    // Find the source for the vector
    int fromModifiedBuf=0;
    int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);

    TR_DEBUG5(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::VectorVisFieldLength (%d,%d) tv=%d, mod=%d, %s",
	      vectorNum, scanWrapMargin, transVec, fromModifiedBuf, m_tag.c_str() );

    // For scan data, return the wrap margin, unless all the scan chains are
    // shorter, +1 for possible semicolon separating pins.  Note that
    // modified data is not being parsed (too expensive for long scan
    // chains), so this estimate can be wrong.

    HeaderHandle hdrID = fromModifiedBuf ? m_modBuf.GetHeaderID(transVec) :
      GetSignalHeaderID(vectorNum);

    int hdrVisLength = 0;
    int origLength = 0;
    const HeaderData *hdr = GetHeaderDataArray( m_domainNumber )->GetHeader(hdrID);
    if( hdr )
      {
	if( hdr->IsScanHeader())
	  return(Min(scanWrapMargin, hdr->ScanChainsMaxLength() + 1));

	// Use signal header information to apply hidden signals.
	// Allow modified data to extend beyond header.
	hdrVisLength = hdr->NVisibleColumns();
	origLength = hdr->NDataColumns();
      }

    TR_DEBUG7(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::VectorVisFieldLength (%d,%d) hdr=%d,%X, hvl=%d, ol=%d, %s",
	      vectorNum, scanWrapMargin,
	      hdrID, hdr,
	      hdrVisLength, origLength,
	      m_tag.c_str() );
    if(fromModifiedBuf)
      {
        int length = m_modBuf.NCharsInField(transVec, m_modBuf.GetVectorField());
        return(Max(hdrVisLength, length - origLength + hdrVisLength));
      }
    else
      return(hdrVisLength);
}


/** FieldLength() The data is in the workspace, apply fastest
    possible method  for getting length
    @param vectorNum the natural vector number
    @param transVec translated vector number
    @param field which field of the vector
    @return returns the length of the field in chars.
*/

int PatternData::FieldLength(int vectorNum,
			     int transVec,
			     int field) const
{
    // The data is in the workspace, apply fastest possible method
    // for getting length
    switch(field) {
        case PDFV_LABEL:
            return(getWkspVectorLabelLength(transVec));
         case PDFV_WFREF:
	   {
	     int len = 0;
	     char *str = getWkspWftRefString(transVec);
	     if (str )
	       {
		 len = strlen (str );
		 delete [] str;
	       }
            return len;
	   }
         case PDFV_MICRO:
	   {
	     int len = 0;
	     char *str = getWkspMicroString(transVec);
	     if ( str )
	       {
		 len = strlen ( str );
		 delete [] str;
	       }
            return len;
	   }
        case PDFV_COMMENT:
	  {
	    int len = 0;
	    const char *str = getWkspVectorCommentString(transVec);
	     if (str)
	       {
		 len = strlen (str);
		 delete [] str;
	       }
            return(len); // 81770 01-20-2004 MEM
	  }
        case PDFV_COMMENT_BEFORE:
	  {
 	    return ( countCommentChars(transVec, COMMENT_BEFORE_VECTOR));
	  }
        case PDFV_COMMENT_AFTER:
	  {
	    return ( countCommentChars(transVec, COMMENT_AFTER_VECTOR) );
	  }
         case PDFV_SYNC:
	   {
	     int len = 0;
	     char *str = getWkspTriggerRefString (transVec);
	     if (str )
	       {
		 len = strlen (str );
		 delete [] str;
	       }
            return len;
	   }
        case PDFV_DSP:
	   {
	     int len = 0;
	     char *str = getWkspPinReferenceString (transVec);
	     if (str )
	       {
		 len = strlen (str );
		 delete [] str;
	       }
            return len;
	   }
         default:
	   return(0);
    }
}

/** Return the number of bytes of text in a field.
*/
int PatternData::FieldLength(int vectorNum,
			     int field) const
{
    // Find the source for the vector
    int fromModifiedBuf=0;

    int transVec = m_rangeMap.TranslateVector(vectorNum, &fromModifiedBuf);

    // If the data is in the modified-data buffer, just count the characters
    if(fromModifiedBuf)
        return(m_modBuf.NCharsInField(transVec, field));

    // If the field is unmodified vector alias data, use signal header
    // information which is faster than fetching the vector
    // modded for UDIG VG
     if( field == m_modBuf.GetVectorField())
       {

	 HeaderHandle hdrID = GetSignalHeaderID(vectorNum );
	 if (hdrID > NULL_HEADER_HANDLE )
	   {
	     const HeaderDataArray *hda = GetHeaderDataArray( m_domainNumber );
	     if (hda && hda->GetHeader(hdrID) )
	       return( hda->GetHeader(hdrID)->NDataColumns() );
	   }
       }

     return( FieldLength(vectorNum, transVec, field));

#if 0
    // It would be nice if this was faster.  The modBuf routines can
    // return a length without allocating and copying a string, and
    // vector length could maybe be taken from header data, without
    // incuring the nasty overhead of fetching a vector.
    char *string = GetFieldString(vectorNum, field);
    int length = strlen(nullToBlank(string));// 81770 01-20-2004 MEM
    delete [] string;
    return(length);
#endif
    return 0;
}


/** This must be called after all operations are done that involve
    Getting or Setting vector data, before returning control to the user
    @warning [PORT] References PatternLV
*/
void PatternData::VectorOperationsComplete() const
{
}

/** Count the number of lines in a single type of comment on workspace vector
    vecNum.  Note that this takes advantage of the fact that the pattern
    system separates comments per-line.  If it ever changes and embeds a
    newline within a single comment string, this will be wrong.

    @warning [PORT] References PatternLV
*/
int PatternData::countCommentLines(int vectorNum,
                                   VectorCommentType commentType) const
{

    int nOn = 0, nBefore = 0, nAfter = 0;

    int fromModifiedBuf = 0;
    int transVec = m_tilvMap.TranslateVector(vectorNum, &fromModifiedBuf);
    if(fromModifiedBuf)
      {
	if (commentType == COMMENT_BEFORE_VECTOR )
	  nBefore = m_tilvBuf.NLinesInField(transVec, m_tilvBuf.GetCommentBeforeField());
	else if ( commentType == COMMENT_AFTER_VECTOR )
	  nAfter = m_tilvBuf.NLinesInField(transVec, m_tilvBuf.GetCommentAfterField());
      }

    TR_DEBUG7(PATTERN_TOOL, BIT_21, 0,
	      "PatternData::countCommentLines(%d,%s) %s,  tv[%d], mod%d, bef=%d, aft=%d",
	      vectorNum,commentStr(commentType), m_tag.c_str(), transVec, fromModifiedBuf, nBefore, nAfter );

    if( commentType == COMMENT_BEFORE_VECTOR)
      return(nBefore);
    return(nAfter);


#if 0
    EV_VectorCommentType vecCommentType;
    int lines = 0;
    int nComments = m_patternLV->GetNumComments(vectorNum);
    for(int i=0; i<nComments; i++)
        if(m_patternLV->GetCommentType(vectorNum, i) == commentType)
            lines ++;
    return(lines);
#endif
}

/** Determine if workspace vector vectorNum has at least one comment of type
    commentType attached
    @warning [PORT] References  PatternLV
*/
int PatternData::hasComment(int vectorNum,
                            VectorCommentType commentType) const
{
    int nOn=0, nBefore=true, nAfter=true;

    int fromModifiedBuf=0;
    int transVec = m_tilvMap.TranslateVector(vectorNum, &fromModifiedBuf);
    if(fromModifiedBuf)
      {
	if (commentType == COMMENT_BEFORE_VECTOR )
	 nBefore = m_tilvBuf.FieldIsEmpty(transVec, m_tilvBuf.GetCommentBeforeField());
	else //if (commentType == COMMENT_BEFORE_VECTOR )
	 nAfter = m_tilvBuf.FieldIsEmpty(transVec, m_tilvBuf.GetCommentAfterField());
      }

    TR_DEBUG7(PATTERN_TOOL, BIT_21, 0,
	      "PatternData::hasComment(%d,%s) %s, tvec[%d] mod%d, bef=%s, aft=%s",
	      vectorNum, commentStr(commentType), m_tag.c_str(),
	      transVec, fromModifiedBuf, !nBefore?"YES":"no", !nAfter?"YES":"no" );

    if(commentType == COMMENT_BEFORE_VECTOR)
      return( !nBefore );
    return( !nAfter );


#if 0
    int nComments = m_patternLV->GetNumComments(vectorNum);
    for(int i=0; i<nComments; i++)
        if(m_patternLV->GetCommentType(vectorNum, i) == commentType)
            return(TRUE);
    return(FALSE);
#endif
}

/** Count the number of characters in a single type of comment on workspace vector
    vecNum, including space for newline termination at the end
    @warning [PORT] References PatternLV
*/
int PatternData::countCommentChars(int vectorNum,
                                   VectorCommentType commentType) const
{
  TR_DEBUG3(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::countCommentChars (%d,%s) %s",
	    vectorNum, commentStr(commentType), m_tag.c_str()  );

  int length = 0;
  int nOn=0, nBefore=true, nAfter=true;

  int fromModifiedBuf=0;
  int transVec = m_tilvMap.TranslateVector(vectorNum, &fromModifiedBuf);
  if(fromModifiedBuf)
    {
      if (commentType == COMMENT_BEFORE_VECTOR )
	length = nBefore = m_tilvBuf.NCharsInField(transVec, m_tilvBuf.GetCommentBeforeField());
      else if (commentType == COMMENT_AFTER_VECTOR )
	length = nAfter = m_tilvBuf.NCharsInField(transVec, m_tilvBuf.GetCommentAfterField());
      else
	length = nOn = m_tilvBuf.NCharsInField(transVec, m_tilvBuf.GetCommentField());
    }
  return(length);
}


/** Return an allocated string (to be freed by caller) concatenating all
    the comment strings of type commentType on workspace vector vecNum,
    separated by newlines.
*/
char *PatternData::copyCommentStrings( int vectorNum,
                                       VectorCommentType commentType) const
{
  int len = 2;
  char *nullStr = NULL;
  const char* strx = NULL;

  if (commentType == COMMENT_BEFORE_VECTOR )
    strx = m_tilvBuf.GetField( vectorNum, m_tilvBuf.GetCommentBeforeField() );
  else if (commentType == COMMENT_AFTER_VECTOR )
    strx = m_tilvBuf.GetField( vectorNum, m_tilvBuf.GetCommentAfterField() );

//   int nn=0, ln = 0;
//   if (strx )
//     {
//       ln = strlen(strx);
//       printf ( "\nPatternData::copyCommentStrings() vec %d, comment %d, srtx = `%s` %d\n", vectorNum, commentType, strx, ln );
//     }

  TR_DEBUG4(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::copyCommentStrings(%d,%s) `%s` `%s`",
	    vectorNum, commentStr(commentType), m_tag.c_str(), strx?strx:"(NULL)" );
  if (strx)
    {
      len = strlen (strx);
      nullStr = new char[len+1];
      memset( nullStr, 0, sizeof(char)*(len+1) ); // clear
      strcpy ( nullStr, strx );
    }
  else
    {
      nullStr = new char[ len ]; // alloc
      memset( nullStr, 0, sizeof(char)*len ); // clear
    }
  return(nullStr);



#if 0

    // Currently, GetComment and GetNumComments are both extremely slow for
    // multi-line comments, so the goal here is to call them as little as
    // possible

    // Get all the matching comment strings in a list

    ConstCharPtrArray comments;
    VIntArray comment_types;
    int maxComments = 0;

   if(maxComments <= 0)
        return(emptyAllocatedString());

    char **commentList = new char *[maxComments];
    const char *commentString = NULL;
    EV_VectorCommentType vecCommentType = EV_COMMENT_FOR_DUMMY_VECTOR;
    int nComments = 0;
    int i=0;
    for( i=0; i<maxComments; i++) {
        commentString = comments[i];
        if (comment_types[i] == commentType)
            commentList[nComments++] = strDup(nullToBlank(commentString));// 81770 01-20-2004 MEM
    }
    if(nComments == 0) {
        delete [] commentList;
        return(emptyAllocatedString());
    }

    // Allocate a string to return the concatenated result
    int length = 0;
    for(i=0; i<nComments; i++)
        length += strlen(nullToBlank(commentList[i]));// 81770 01-20-2004 MEM
    char *outString = new char[length+nComments+1];

    // Copy and delete each comment string
    char *outPtr = outString;
    for(i=0; i<nComments; i++) {
        for(char *c=commentList[i]; *c != '\0'; c++)
            *outPtr++ = *c;
        *outPtr++ = '\n';
        delete commentList[i];
    }
    *outPtr = '\0';
    delete commentList;
    return(outString);
#endif
}

/** Wrappers for selection and header functions which take care of redisplay **/
int PatternData::InSelection(int vector,
			     int field,
			     int pos) const
{
    return(m_sel.InSelection(vector, field, pos));
}
void PatternData::CharSelect(int vector,
			     int field,
			     int startPos,
			     int endPos)
{
    Selection oldSel = m_sel;
    m_sel.CharSelect(vector, field, startPos, endPos);
    processSelectionChange(&oldSel, &m_sel);
}
void PatternData::VectorSelect(int startVector,
			       int endVector)
{
    Selection oldSel = m_sel;
    m_sel.VectorSelect(startVector, endVector);
    processSelectionChange(&oldSel, &m_sel);
}
void PatternData::RectSelect(int startVector,
			     int endVector,
			     int field,
                             int startPos,
			     int endPos)
{
    Selection oldSel = m_sel;
    m_sel.RectSelect(startVector, endVector, field, startPos, endPos);
    processSelectionChange(&oldSel, &m_sel);
}
void PatternData::HeaderSelect(HeaderHandle id,
			       int startSignal,
			       int endSignal)
{
    Selection oldSel = m_sel;
    m_sel.HeaderSelect(id, startSignal, endSignal);
    processSelectionChange(&oldSel, &m_sel);
}
void PatternData::Unselect()
{
    Selection oldSel = m_sel;
    m_sel.Unselect();
    processSelectionChange(&oldSel, &m_sel);
}
void PatternData::HideSignalRange(HeaderHandle id,
				  int fromSignal,
				  int toSignal)
{
    GetHeaderData(id)->HideRange(fromSignal, toSignal);
    // vector fields
    callModifyCBs(0, 0, 0, INT_MAX, m_modBuf.GetVectorField(), 0, 0, 0, 0, "");
    // top header and rescale horiz scroll bars
    callModifyCBs(0, 0, 0, INT_MAX, m_modBuf.GetHeaderField(), 0, 0, 0, INT_MAX, "");
}
void PatternData::ShowSignalRange(HeaderHandle id,
				  int fromSignal,
				  int toSignal)
{
    GetHeaderData(id)->ShowRange(fromSignal, toSignal);
    // vector fields
    callModifyCBs(0, 0, 0, INT_MAX, m_modBuf.GetVectorField(), 0, 0, 0, 0, "");
    // top header and rescale horiz scroll bars
    callModifyCBs(0, 0, 0, INT_MAX, m_modBuf.GetHeaderField(), 0, 0, 0, INT_MAX, "");
}
void PatternData::ShowAllSignals(HeaderHandle id)
{
    ShowSignalRange(id, 0, GetHeaderData(id)->NSignalsInHeader());
}

/** Quietly unselect, without calling modified callbacks
 */
void PatternData::cancelSelection()
{
    if(m_selOwnerWidget != NULL && m_sel.Selected())
        XtDisownSelection(m_selOwnerWidget, XA_PRIMARY,
                          XtLastTimestampProcessed(XtDisplay(m_selOwnerWidget)));
    m_sel.Unselect();
}

/**
   This (very specialized) function returns true if a field position, which
   has already been classified as a separator column by ColumnIsSeparator,
   actually contains a character.  The same result could be accomplished
   by fetching the field string and checking the position.  This is an
   efficiency hack which takes advantage of the knowledge that a non-modified
   vector will not have characters in the separator field, and the modified
   data buffer can retrieve a character efficiently by position.
*/
int PatternData::SepColContainsChar(int vector,
				    int field,
				    int pos) const
{
    int fromModifiedBuf=0;
    int transVec = m_rangeMap.TranslateVector(vector, &fromModifiedBuf);
    if(!fromModifiedBuf)
        return(FALSE);
    char *string = m_modBuf.GetFieldRange(transVec, field, pos, pos+1);
    int result = string[0] != ' ';
    delete [] string;
    return(result);
}

/**
   Return True if a vector contains errors that the user wants flagged.  When
   the vector contains errors, returns a pointer to a statically allocated
   map of failed vector alias characters, valid until the next call to
   IsFailVector, indicators for problems in the waveform or microinstruction
   fields, and whether it's a from the datalog, or a format violation.
   The format of the vector failure map is a null-terminated string paralleling
   the vector alias string, containing spaces for correct positions, and non-
   space characters (probably 'x') for failed pins.

   Note the cache has moved out of this function. see ProcessToValidate() UDIG
*/
int PatternData::IsFailVector(int vector,
			      //152653 removed int *fromDatalog,
			      char **map,
                              int *badWFRef,
			      int *badMicro,
			      int *badLabel,
			      char **eventmap,
			      char **dspmap,
			      int *badVector ) // 153038 empty vector check
{
#if 0
  // spammy. and not used yet.
  TR_DEBUG2(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::IsFailVector(%d...) `%s`",
	    vector, m_tag.c_str()  );

#endif

  // Note this cache is no longer required. see ProcessToValidate() UDIG
  // Check for cached result.  Not matched, clear cache for new vector result

  m_lastFailVectorCheck = vector;

  //clear everything
  m_lastFailVectorFromVec = FALSE; //153038 empty vector
  m_lastFailVectorWFRef = FALSE;
  m_lastFailVectorMicro = FALSE;
  m_lastFailVectorLabel = FALSE;
  if(m_lastFailVectorMap != NULL) delete [] m_lastFailVectorMap;
  m_lastFailVectorMap = NULL;
  if(m_lastFailEventMap != NULL) delete [] m_lastFailEventMap;
  m_lastFailEventMap = NULL;
  if(m_lastFailDspMap != NULL) delete [] m_lastFailDspMap;
  m_lastFailDspMap = NULL;


  // Check micro-instruction field syntax
  //  int fromModifiedBuf=0;
  //  int transVec = m_rangeMap.TranslateVector(vector, &fromModifiedBuf);

  //  remove this block of legacy error checking, it is changing into
  //  a function which the pattern object will validate the vector and
  //  return the error results.

  // Check waveform reference field for empty and no default
  // Check for agreement with header and legal aliases

  // moved to ProcessToValidate() UDIG
  // Check label field for labels on synthetic vectors
  // Check label field for local duplicates
  // check m_modBuf.GetDSPField() for legal chars 'S','S','B','b','E','e','H','h','N','n' and digit
  // check m_modBuf.GetEventField() for legal chars 'T', 't', 'R', 'r'  // 152591 Rr support

  // lookup errors returned from pattern servant messages
  const validateGrant *vdat = GetValidated(vector);
  if ( vdat )
    {
//        printf ( "IsFailVector (%d) W=%d,M=%d,L=%d,V`%s`D`%s`E`%s` bv=%d\n",
//   	       vector, vdat->badWFRef, vdat->badMicro, vdat->badLabel,
//   	       vdat->vectormap.c_str(), vdat->eventmap.c_str(), vdat->dspmap.c_str(), vdat->badVector );
       
      m_lastFailVectorWFRef = (bool)vdat->badWFRef;
      m_lastFailVectorMicro = (bool)vdat->badMicro;
      m_lastFailVectorLabel = (bool)vdat->badLabel;
      m_lastFailVectorFromVec = (bool)vdat->badVector; // 153038 empty vector fails
      if (!vdat->vectormap.empty())
	{
	  m_lastFailVectorMap = new char[vdat->vectormap.length()+1];
	  strcpy ( m_lastFailVectorMap, vdat->vectormap.c_str() );
	}
      if (!vdat->eventmap.empty())
	{
	  m_lastFailEventMap = new char[vdat->eventmap.length()+1];
	  strcpy ( m_lastFailEventMap, vdat->eventmap.c_str() );
	}
      if (!vdat->dspmap.empty())
	{
	  m_lastFailDspMap = new char[vdat->dspmap.length()+1];
	  strcpy ( m_lastFailDspMap, vdat->dspmap.c_str() );
	}
    }

  // and assign return values from new cache for vector

  *map = m_lastFailVectorMap;
  *badWFRef = (bool)m_lastFailVectorWFRef;
  *badMicro = (bool)m_lastFailVectorMicro;
  *badLabel = (bool)m_lastFailVectorLabel;
  *eventmap = m_lastFailEventMap;
  *dspmap = m_lastFailDspMap;
  *badVector = m_lastFailVectorFromVec; //153038 empty vector

    return( m_lastFailVectorMap != NULL
	  || m_lastFailVectorWFRef
	  || m_lastFailVectorMicro
	  || m_lastFailVectorLabel
	  || m_lastFailEventMap != NULL
	  || m_lastFailDspMap != NULL);
}


/** Set the pattern's default header after checking that the header is an exact
    match with the pattern's pins.  Note that this also requires re-formatting
    the pattern's default vector, which is stored in plain ascii form in the
    format of the default header.
    @warning [PORT] References PatternLV, EVO_SignalHeader, EVO_WFTable
*/
int PatternData::SetDefaultHeader(HeaderHandle headerID)
{
  TR_DEBUG3(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::SetDefaultHeader(%d) %X `%s`",
	    headerID, m_hdrData, m_tag.c_str() );
  // needs to setup other stuff too... like changing the default vector

  HeaderDataArray *hda = GetHeaderDataArray( m_domainNumber );
  if ( hda )
    hda->SetDefaultId (headerID);

  return(TRUE);
}

/**
   Fetches data from the modified data buffer for vector modVecIndex, and
   writes it over workspace vector wkspVecIndex.  The use of dirty flags
   to prevent updating fields which have not changed was added later to
   fix a pattern label update bug and to stop DPRO from triggering on
   changes not affecting vector or waveform data.  It has a high liklihood
   of causing update problems in the future when someone fails to mark a
   field as changed.
*/
int PatternData::replaceModVectorInWksp(int wkspVecIndex,
					int modVecIndex,
					boolean& labels_modified,
					int creatingNewPat)
{
  TR_DEBUG5(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::replaceModVectorInWksp (%d,%d, %d, %d) `%s`",
	    wkspVecIndex,modVecIndex,labels_modified, creatingNewPat, m_tag.c_str() );

    // Replace label(s).  Labels are stripped off of the vector being overwritten,
    // AND the labels being added are also stripped off of whetever workspace
    // vector they are currently attached to (to avoid temporary clashes since
    // insertion may happen before deletion).  This is safe, because duplicate
    // label checking is done before vectors are allowed to be added here.

    labels_modified = FALSE;

    if(fieldDirty(m_modBuf.GetLabelField())) {
        int nNewLabels = m_modBuf.GetNumLabels(modVecIndex);
    }


    // Replace vector, Timset (aka waveform reference), and header
    if(fieldDirty(m_modBuf.GetHeaderField()) || fieldDirty(PDFV_WFREF) ||
       fieldDirty(m_modBuf.GetVectorField())) {
        HeaderData *hdr = GetHeaderDataArray(m_domainNumber)->GetHeader(m_modBuf.GetHeaderID(modVecIndex));
    }

    // Replace microInstr or background id
    if(fieldDirty(m_modBuf.GetMicroField())) {
    }

    // Replace Event/TriggerRefs. aka SyncRefs
    if(fieldDirty(m_modBuf.GetEventField()))
    {
        char *eventStr = m_modBuf.GetField(modVecIndex, m_modBuf.GetEventField()); // what the user typed.
        delete [] eventStr;
    }

    // Replace DSP Controls
    if(fieldDirty(m_modBuf.GetDSPField()))
    {
        // eventStr is the modified buffer
        char *eventStr = m_modBuf.GetField(modVecIndex, m_modBuf.GetDSPField()); // what the user typed.

	delete [] eventStr;
    }


    return(PD_SUCCESS);
}


/** Call the modification callbacks to request re-styling of all of the
    text covered by selection "sel"
*/
void PatternData::redisplaySelection(Selection *sel)
{
    if(sel->Type() == CHARACTER_SELECTION)
        callModifyCBs(sel->StartVector(), 0, 0, 0, sel->Field(),
                      sel->StartPos(), 0, 0, sel->EndPos() - sel->StartPos(), "");
    else if(sel->Type() == HEADER_SELECTION)
        callModifyCBs(0, 0, 0, INT_MAX, m_modBuf.GetHeaderField(), 0, 0, 0, 0, "");
    else
        callModifyCBs(sel->StartVector(), 0, 0, sel->EndVector() -
                      sel->StartVector(), m_modBuf.GetAllField(), 0, 0, 0, 0, "");
}

/** Take or give up the X PRIMARY selection and call the modification callbacks
 to update the screen for a change in a selection.
*/
void PatternData::processSelectionChange(Selection *oldSel,
                                         Selection *newSel)
{
  TR_DEBUG3(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::processSelectionChange( %x, %x ) `%s`",
	    oldSel, newSel, m_tag.c_str() );

    if(!oldSel->Selected() && !newSel->Selected())
        return;

    // If selection was gained or lost, take or give up ownership of the X
    // PRIMARY selection.  Redisplay in these cases is simple, just redraw
    // the single area that is (was) selected and return.
    if(!oldSel->Selected()) {
        redisplaySelection(newSel);
        if(m_selOwnerWidget != NULL)
            if(!XtOwnSelection(m_selOwnerWidget, XA_PRIMARY,
                               XtLastTimestampProcessed(XtDisplay(m_selOwnerWidget)),
                               convertSelectionCB, loseSelectionCB, NULL))
                m_sel.Unselect();
        return;
    }
    if(!newSel->Selected()) {
        redisplaySelection(oldSel);
        if(m_selOwnerWidget != NULL)
            XtDisownSelection(m_selOwnerWidget, XA_PRIMARY,
                              XtLastTimestampProcessed(XtDisplay(m_selOwnerWidget)));
        return;
    }

    // If the selections are of different types, just redisplay all of both
    // selections and suffer the double redraw
    if(oldSel->Type() != newSel->Type() || oldSel->Field() != newSel->Field()){
        redisplaySelection(oldSel);
        redisplaySelection(newSel);
        return;
    }

    // If the selections are header selections, redisplay all headers
    if(newSel->Type() == HEADER_SELECTION) {
        callModifyCBs(0, 0, 0, INT_MAX, m_modBuf.GetHeaderField(), 0, 0, 0, 0, "");
        return;
    }

    //
    // Character selections
    //
    int oldStartV = oldSel->StartVector();
    int newStartV = newSel->StartVector();
    int oldStartC = oldSel->StartPos();
    int oldEndC = oldSel->EndPos();
    int newStartC = newSel->StartPos();
    int newEndC = newSel->EndPos();
    if(oldSel->Type() == CHARACTER_SELECTION) {

        // If selections are on different vectors or non-contiguous, do
        // two separate updates and return
        if(oldStartV != newStartV || oldEndC < newStartC ||
           newEndC < oldStartC) {
            redisplaySelection(oldSel);
            redisplaySelection(newSel);
            return;
        }

        // Otherwise, separate into 3 separate regions: ch1, and ch2 (the two
        // changed areas), and the unchanged area of their intersection,
        // and update only the changed area(s)
        int ch1Start = Min(oldStartC, newStartC);
        int ch2End = Max(oldEndC, newEndC);
        int ch1End = Max(oldStartC, newStartC);
        int ch2Start = Min(oldEndC, newEndC);
        if(ch1Start != ch1End)
            callModifyCBs(oldStartV, 0, 0, 0, oldSel->Field(), ch1Start, 0, 0,
                          ch1End-ch1Start, "");
        if(ch2Start != ch2End)
            callModifyCBs(oldStartV, 0, 0, 0, oldSel->Field(), ch2Start, 0, 0,
                          ch2End-ch2Start, "");
        return;
    }

    //
    // Vector selections
    //

    // If selections are non-contiguous, do two separate updates and return
    int oldEndV = oldSel->EndVector();
    int newEndV = newSel->EndVector();
    if(oldEndV < newStartV || newEndV < oldStartV) {
        redisplaySelection(oldSel);
        redisplaySelection(newSel);
        return;
    }

    // If selections are rectangular and the horizontal component has changed,
    // redisplay the whole range of the selection
    if(oldSel->Type() == RECTANGULAR_SELECTION &&
       (oldStartC != newStartC || oldEndC != newEndC)) {
        int startV = Min(oldStartV, newStartV);
        int endV = Max(oldEndV, newEndV);
// 	fprintf(stderr, "rect redisp. startV = %d, endV = %d\n", startV, endV);
        int startC = Min(oldStartC, newStartC);
        int endC = Max(oldEndC, newEndC);
        callModifyCBs(startV, 0, 0, endV-startV, oldSel->Field(), startC, 0,
                      0, endC - startC, "");
        return;
    }

    // Otherwise, separate into 3 separate regions: ch1, and ch2 (the two
    // changed areas), and the unchanged area of their intersection,
    // and update only the changed area(s)
    int ch1StartV = Min(oldStartV, newStartV);
    int ch2EndV = Max(oldEndV, newEndV);
    int ch1EndV = Max(oldStartV, newStartV);
    int ch2StartV = Min(oldEndV, newEndV);
    if(ch1StartV != ch1EndV)
        callModifyCBs(ch1StartV, 0, 0, ch1EndV-ch1StartV, m_modBuf.GetAllField(), 0, 0,
                      0, 0, "");
    if(ch2StartV != ch2EndV)
        callModifyCBs(ch2StartV, 0, 0, ch2EndV-ch2StartV, m_modBuf.GetAllField(), 0, 0,
                      0, 0, "");
}

/**
   Originally, the pattern tool blindly replaced all fields of a modified
   vector in UpdateWorkspace.  Unfortunately, modifications to some fields
   trigger actions, like DPRO, which users would prefer not to happen.  These
   dirty flags attempt to compensate by recording whether changes have been
   made to a given field of ANY vector, and not updating that field in such
   case.
*/
void PatternData::markFieldDirty(int field)
{
  TR_DEBUG2(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::markFieldDirty(%d) `%s`",
	     field, m_tag.c_str() );
    if(field == m_modBuf.GetAllField())
        m_fieldDirtyFlags = -1;
    else if(field != m_modBuf.GetNoField())
        m_fieldDirtyFlags |= 1 << field;
}

int PatternData::fieldDirty(int field)
{
    return(m_fieldDirtyFlags & (1 << field));
}

#define MVECSIZ 4096

void PatternData::VirtualClear() ///< removes content from virtual pattern layer
{
  TR_DEBUG3(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::VirtualClear() `%s`,  m_tilvBuf=%X, m_tilvMap=%X",
	    m_tag.c_str(), &m_tilvBuf, &m_tilvMap );
  m_tilvBuf.Erase();
  m_tilvMap.MapWkspVectors(0);
}

void PatternData::SetVirtualDraw ( int nox ) ///< access to virtual pattern layer drawing
{
  m_tilv_draw = nox;
  TR_DEBUG2(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::SetVirtualDraw(%d) `%s`", nox, m_tag.c_str() );

#if 0
  // dump contents of patbuf ...
  fprintf ( stderr, "dump m_tilvBuf \n"  );
  int nn=0, mm=0;
  for ( nn=0; nn<m_tilvBuf.NVectors(); nn++)
    {
      fprintf ( stderr, "[%d] ", nn );
      for ( mm=0; mm< m_tilvBuf.GetNumFields(); mm++)
	{
	  fprintf ( stderr, "%s, ", m_tilvBuf.GetField(nn,mm) );
	}
      fprintf ( stderr, "\n");
    }
  fprintf ( stderr, "\n" );

  m_tilvMap.Print("from SetVirtualDraw");
#endif

}

int PatternData::GetVirtualDraw() const ///< access to virtual pattern layer drawing
{
#if 0
  return m_tilv_draw;
#else
  // check to see if _m_rangeMap is valid
  // check to see if the domain header cache has > 0 headers, and a def header
  // int numvec = m_rangeMap.NVectors();
  int numh = m_hdrData->NumHeaders(m_domainNumber );

  if (  numh > 0 ) return 1;
  return 0;

#endif

}


void PatternData::setVirtualVectors ( int nvectors )
{
  TR_DEBUG6(PATTERN_TOOL, BIT_21, 0,  //BIT_21
	    "PatternData::setVirtualVectors(%d) `%s`, m_modBuf=%X, m_rangeMap=%X, m_tilvBuf=%X, m_tilvMap=%X ",
	    nvectors, m_tag.c_str(),
	    &m_modBuf, &m_rangeMap, &m_tilvBuf, &m_tilvMap );

  VirtualClear();

  m_tilvMap.MapWkspVectors(nvectors);     // seed the
  m_tilvBuf.setVirtualVectors( nvectors );

  m_rangeMap.MapWkspVectors(nvectors);
  m_modBuf.setVirtualVectors( nvectors );

   cancelSelection();
   // top header and rescale horiz scroll bars
   callModifyCBs(0, 0, 0, INT_MAX, m_modBuf.GetHeaderField(), 0, 0, 0, INT_MAX, "");
   // callModifyCBs(0, nvectors, 0, INT_MAX, m_modBuf.GetHeaderField(), 0, 0, 0, INT_MAX, "");
}


// insert a buffer of vec21 vectors
void PatternData::setVirtualBuffer ( int starting_vec,    // starting at vector number
				     const char *vec21buffer ) // buffer of vec21 vectors
{
  int nVectorsInData = CountVectorsInString(vec21buffer);

  // calculate patbuf index values from vector numbers
  int startModRange = m_tilvMap.VectorToModifiedBufIndex(starting_vec );
  int endModRange = m_tilvMap.VectorToModifiedBufIndex( starting_vec+nVectorsInData );

  TR_DEBUG4(PATTERN_TOOL, BIT_22, 0,
	    "PatternData::setVirtualBuffer(%d, ... ) smr=%d, emr=%d, vid=%d",
	    starting_vec, startModRange, endModRange, nVectorsInData );

  //the 1st two args are a 0 relative pile of vectors in the patBuf, and
  // MUST be gotten from the map! no exceptions
  m_tilvBuf.ReplaceVectors(startModRange, endModRange, vec21buffer, nVectorsInData);

  // Update the range map
  int addingvec = nVectorsInData; // set both a&d to make the counts work right
  int delvec =  nVectorsInData;
  int delmodvec = starting_vec;
  m_tilvMap.ReplaceVectors( starting_vec, addingvec, delvec, startModRange, delmodvec );
}




// find 1st range of empty vectors in the declared range.
// Returns true if there an empty range(s), and false if
// the entire range is filled. When true, the srt, stp
// arguments will contain the  actual values for the empty range
// delagate to m_tilvBuf
bool PatternData::FillRange ( int start, int stop, int *srt, int *stp )
{
  TR_DEBUG3(PATTERN_TOOL, BIT_21, 0,
	    "PatternData::FillRange (%d, %d) `%s`",
	    start, stop, m_tag.c_str() );

  return m_tilvMap.FindEmptyRange ( start, stop, srt, stp );
}



////////////////////////////////////////////////////////////////////////////////
///
///  Validate support
///
////////////////////////////////////////////////////////////////////////////////

void PatternData::PosNow ( int vv, int ff  )   ///< set the cursor position now
{

  // check to see if the last edit was in a different vec/field
  if ( ff != GetCPosF() && GetCPosF() > -1 ) // trigger field
    {
      AddToValidate ( GetCPosV(), GetCPosF() ); // we must validate this
      PosCache( GetCPosV(), -1 );   // and reset the cache field
    }
  if ( vv != GetCPosV() && GetCPosV() >= 0 )  // trigger vector
    {
      AddToValidate ( GetCPosV(), GetCPosF() );  // we must validate the old edit
      if ( NumToValidate() > 0 )                 // and push out the current items
	{
	  callValidateCB();
	  PosCache( -1, -1 );   // and reset the cache pos
	}
    }
}

void PatternData::PosCache ( int vv, int ff  )   ///< set the cached cursor position
{
  if ( m_cf != ff || ff == -1 ) SetEditedField( -1 ); //clear has edits flag 152249
  m_cv = vv;
  m_cf = ff;
}

int PatternData::GetCPosV() const   ///< return cached cursor vector
{
  return m_cv;
}

int PatternData::GetCPosF() const  ///< return cached cursor field
{
  return m_cf;
}

void PatternData::SetEditedField( int field)  //set field that has edits or -1 for none 152249
{
  m_field_modified = field;
}

int  PatternData::GetEditedField() const // return a field that has edits or -1 for none 152249
{
  return m_field_modified;
}


void PatternData::AddToValidate ( int vector, int field ) ///< directive to validate
{
  if ( vector >= 0 && field >= 0 )  // PDFV_ALL_FIELDS
    {
      TR_DEBUG2(PATTERN_TOOL, BIT_22, 0,"PatternData::AddToValidate (%d,%s) called", vector, fieldStr(field) );
      int mine = m_tovalidate.size();
      m_tovalidate.resize(mine+1);
      m_tovalidate[mine].vector = vector;
      m_tovalidate[mine].field = field;      
   }
}

int PatternData::NumToValidate() const  ///< number of items to validate
{
  return m_tovalidate.size();
}

int PatternData::GetToValidate ( int num, int *id, int *vec, int *field )  ///< get info out of validate
{
  *id = 0;
  if ( num >= 0 && num< m_tovalidate.size())
    {
      *vec = m_tovalidate[num].vector;
      *field = m_tovalidate[num].field;
      return 0;
    }
  return 1;
}

void PatternData::ClearToValidate()  // clears list of validate items.
{
  m_tovalidate.clear();
}

// do local validation returns number of shared,pattern items to still validate.
int PatternData::ProcessToValidate()
{
  TR_DEBUG1(PATTERN_TOOL, BIT_22, 0, "PatternData::ProcessToValidate() %d records", m_tovalidate.size());

  // walk the list of tovalidate records, some may be handled locally.
  int nn = 0;
  for ( nn= 0; nn <m_tovalidate.size(); nn++ )
    {
      // clear out this fail is it is already registered, they may have fixed it.
      ClearRegisteredFailure ( m_tovalidate[nn].vector, m_tovalidate[nn].field );

      char *fstr = GetFieldString( m_tovalidate[nn].vector, m_tovalidate[nn].field );
      TR_DEBUG4(PATTERN_TOOL, BIT_22, 0,  "PatternData::ProcessToValidate() examine for local m_tovalidate[%d] in vec=%d, fld=%s, str=`%s`",
		nn, m_tovalidate[nn].vector, fieldStr(m_tovalidate[nn].field), fstr );
#if 0
      printf ("%s:%d PatternData::ProcessToValidate() record[%d] vec=%d, field=%s, str=`%s`len=%d \n",
	      __FILE__, __LINE__, nn, m_tovalidate[nn].vector, fieldStr(m_tovalidate[nn].field), EV_NS(fstr), fstr? strlen(fstr):-1 );
#endif

      if ( m_tovalidate[nn].field == PDFV_DSP )       ///< 5 DSPRef data field
	{
	  // pick out the local only ones, do the math, and remove the record
	  if(fstr)
            {
	      int ii=0, badch = 0, len = strlen(fstr);
	      // check to see if we have bad things in the string
	      for( ii=0; ii<len; ii++)
		if(! (fstr[ii] == 'S'    || fstr[ii] == 's' || fstr[ii] == 'H'
		      || fstr[ii] == 'h' || fstr[ii] == 'N' || fstr[ii] == 'n'
		      || fstr[ii] == 'B' || fstr[ii] == 'b' || fstr[ii] == 'E'
		      || fstr[ii] == 'e' || fstr[ii] == 'A' || fstr[ii] == 'a'
                      || fstr[ii] == ' ' )) badch = 1;

	      if( badch > 0 ) // incorrect char detected, spring into action
                {
		  char *FailDspMap = new char[len+1];
		  for( ii=0; ii<len; ii++)
		    if( (fstr[ii] == 'S'    || fstr[ii] == 's' || fstr[ii] == 'H'
			 || fstr[ii] == 'h' || fstr[ii] == 'N' || fstr[ii] == 'n'
			 || fstr[ii] == 'B' || fstr[ii] == 'b' || fstr[ii] == 'E'
			 || fstr[ii] == 'e' || fstr[ii] == 'A' || fstr[ii] == 'a'
                         || fstr[ii] == ' ' ))
		      FailDspMap[ii] = ' '; // space out good chars
		    else FailDspMap[ii] = fstr[ii]; // leave bad chars
		  FailDspMap[ii] = '\0';

		  validateGrant *failur = new validateGrant;
		  failur->id = 0;         // id number
		  failur->vector = m_tovalidate[nn].vector;     // vector number to validate
		  failur->isbad = 1;      // is this a bad vector
		  failur->badLabel = 0;   // flag for Label
		  failur->badWFRef = 0;   // flag for WFRef
		  failur->badMicro = 0;   // flag for Microcode
	          failur->badVector = 0;  // 156458 init value 
		  failur->vectormap = ""; // string for bad chars in vector
		  failur->eventmap = "";  // string for bad chars in event
		  failur->dspmap = FailDspMap;    // string for bad chars in dsp
		  failur->labelInPattern = -2;  //init 152895 
		  AddValidated ( *failur ); // send out the fail record
		  delete failur;
		  delete [] FailDspMap;
		  m_tovalidate[nn].vector = -1; // flag for removal
                }
            }
        }
      else if ( m_tovalidate[nn].field == PDFV_SYNC ) ///< 6 SyncRef data field
	{
	  // pick out the local only ones, do the math, and remove the records
	  // check m_modBuf.GetEventField() for legal chars 'T', 't', 'R', 'r'
	  if(fstr)
	    {
 	      int ii=0, badch = 0, len = strlen (fstr);
	      // check to see if we have bad things in the string
	      for( ii=0; ii<len; ii++)
                if(! (fstr[ii] == 'T'    || fstr[ii] == 't' || fstr[ii] == 'R'  // 152591 Rr support
		      || fstr[ii] == 'r' || fstr[ii] == ' ' )) badch = 1;

	      // we need to check also if the slot is a valid TriggerRef for that
	      // pattern/vector/SignalHeader.

	      if( badch > 0 ) // incorrect char detected, spring into action
		{
		  char *FailEventMap = new char[len+1];
		  for( ii=0; ii<len; ii++)
                    if( (fstr[ii] == 'T'    || fstr[ii] == 't' || fstr[ii] == 'R'  // 152591 Rr support
			 || fstr[ii] == 'r' || fstr[ii] == ' ' ))
		      FailEventMap[ii] = ' '; // space out good chars
                    else FailEventMap[ii] = fstr[ii]; // leave bad chars
		  FailEventMap[ii] = '\0';

		  validateGrant *failur = new validateGrant;
		  failur->id = 0;         // id number
		  failur->vector = m_tovalidate[nn].vector; // vector number to validate
		  failur->isbad = 1;      // is this a bad vector
		  failur->badLabel = 0;   // flag for Label
		  failur->badWFRef = 0;   // flag for WFRef
		  failur->badMicro = 0;   // flag for Microcode
	          failur->badVector = 0;  // 156458 init value 
		  failur->vectormap = ""; // string for bad chars in vector
		  failur->eventmap = FailEventMap;  // string for bad chars in event
		  failur->dspmap = "";    // string for bad chars in dsp
		  failur->labelInPattern = -2;  //init 152895 
		  AddValidated ( *failur ); // send out the fail record
		  delete failur;
		  delete [] FailEventMap;
		  m_tovalidate[nn].vector = -1; // flag for removal
		}
	    }
	}
      else if ( m_tovalidate[nn].field == PDFV_LABEL ) ///< 1 Label data field
	{
#if 0     // we'll do no local validations for labels on the tool side, it will all  
          // happen in AddValidated() by way of decode_JSON_validation()
#endif
        } 
      else if ( m_tovalidate[nn].field == PDFV_ALL_FIELDS)
        {
	  if (fstr) // evaluate the shared one(s), do the math, and let it continue
	    {
		// the PDFV_ALL_FIELDS was being sent to the CAP when return was enter to
		// create a new vector, or when the user moved off the line, in this case
		// the field string was either "" or "\001", this check will prevent those
		// changes from being sent to the CAP
		if (isalpha(fstr[0]) == FALSE)
		  {
		    m_tovalidate[nn].vector = -1; // flag for removal
		  }
	    }

        }
      else if ( m_tovalidate[nn].field == PDFV_COMMENT )  // 151634 comments do not need validation
        {                                                 // if they did, the most they should check for is illegal chars...
	  m_tovalidate[nn].vector = -1; // flag for removal
        }
      else if ( m_tovalidate[nn].field == PDFV_VECTOR )  // 153038 fail validate on empty vector
        {                                           
	  // NOW it can have an empty string of the right size, counter that!
	  int emptyv = true;
	  if ( fstr )  // if the string is null, it will be considered empty.
	    {
	      int mm = 0;
	      for( mm=0; mm<strlen(fstr); mm++)
		if ( fstr[mm] != ' ' )  // check for a non-space alias char to be considered non-empty.
		  {
		    emptyv = false;
		    break;
		  }
	    }
 	  if  ( fstr == NULL || strlen(fstr) == 0 || emptyv )
	    {
	      validateGrant *failur = new validateGrant;
	      failur->id = 2;          // id number
	      failur->vector = m_tovalidate[nn].vector; // vector number to validate
	      failur->isbad = 1;      // is this a bad vector
	      failur->badLabel = 0;   // flag for Label
	      failur->badWFRef = 0;   // flag for WFRef
	      failur->badMicro = 0;   // flag for Microcode
	      failur->badVector = 1;  // 153038 flag for empty or blank vector 
	      failur->vectormap = ""; // string for bad chars in vector 
	      failur->eventmap = "";  // string for bad chars in event 
	      failur->dspmap = "";    // string for bad chars in dsp 		  
	      AddValidated ( *failur ); // send out the fail record
	      delete failur;
	    }
	}
      else if ( m_tovalidate[nn].field == PDFV_WFREF )   // 153038 fail validate on empty wfref
        { 
#if 0 
	    //  155094 moved this validation into the PatternEditorServant::ValidateVec()
#endif
        }

      delete [] fstr;
    }

  for( size_t ii = 0; ii < m_tovalidate.size(); ) // wacky way to remove item from vector
    if( m_tovalidate[ii].vector == -1 )           // without invalidating iterators
      {
	m_tovalidate[ii] = m_tovalidate.back();
	m_tovalidate.pop_back();
      }
    else
      ++ii;

  TR_DEBUG1(PATTERN_TOOL, BIT_22, 0, "PatternData::ProcessToValidate() Culled tovalidates to %d", m_tovalidate.size() );

  return m_tovalidate.size(); // return the number left.
}


// post validation action

int PatternData::NumValidated() const  // length of the failed to validate list
{
  return m_valMap.size();
}

// number of bad entries in validated list
int PatternData::NumValidatedBad() const
{
  int nn = 0, count = 0;
   for( nn = 0; nn <m_valBuf.size(); nn++ )
     {
       TR_DEBUG10(PATTERN_TOOL, BIT_22, 0,  "PatternData::NumValidatedBad ()[%d] vec=%d BAD=%d W=%d,M=%d,L=%d,V=%d,  V`%s`D`%s`E`%s`",
		 nn, m_valBuf[nn].vector,  m_valBuf[nn].isbad,  m_valBuf[nn].badWFRef,  m_valBuf[nn].badMicro, m_valBuf[nn].badLabel,m_valBuf[nn].badVector,
		 m_valBuf[nn].vectormap.c_str(), m_valBuf[nn].eventmap.c_str(), m_valBuf[nn].dspmap.c_str() );
       if ( m_valBuf[nn].isbad ) count++;
     }
   return count;
}

const validateGrant &PatternData::GetValidatedIndex( int indx ) // return the structure at the index
{
  return m_valBuf[indx];
}

const validateGrant *PatternData::GetValidated( int vector ) // maybe return structure at the vector number, may be NULL
{
  std::map<int,int>::iterator it = m_valMap.find(vector);
  if (it != m_valMap.end())
    {
      return &m_valBuf[it->second];
    }
  return NULL;
}

// contain the failing vector information. Needs to merge bad fields.
void PatternData::AddValidated ( validateGrant &valme )  
{
  int vec = valme.vector;      // what vector number
  int nextb = m_valBuf.size(); // next location in storage vector

  TR_DEBUG12(PATTERN_TOOL, BIT_22, 0, 
	     "PatternData::AddValidated(%d)%d  isbad=%d W=%d,M=%d,L=%d,V=%d, V`%s`D`%s`E`%s` num=%d, nbad=%d\n",
	     valme.vector, valme.id, valme.isbad, valme.badWFRef, valme.badMicro, valme.badLabel, valme.badVector,
	     valme.vectormap.c_str(), valme.eventmap.c_str(), valme.dspmap.c_str(),
	     m_valBuf.size(), NumValidatedBad() );

  // convert valme.labelInPattern vector to editor relative vector
  int gvec = m_rangeMap.WkspIndexToVector ( valme.labelInPattern ); // may be -1 if not mapped in edit buffer
   

  // 153038 vector failures can now take a couple of forms
  // if the validation comes from the tool, it can detect an empty vector string and call that an error condition
  // if the validation comes from the servant, it should always send back a non-empty string, but its contents
  //   will either have the error characters or as a big problem, a string filled with spaces.
  // there should not be a case where both forms of vector errors are set

  // 152895 label stuff
 
  int labelreturn = true;

  // ----------------------------------------------------------------------------------------------------
  //  152895 do a check for labels and update label db.
  // ----------------------------------------------------------------------------------------------------

  if ( valme.badLabel > 0 ) //  152895 do a check for labels 
    {
     int maybehidden = false;

      const char *vstr = label_at_vector ( valme.vector );  // what does the label db think is at that vector?
      char *wstr = getWkspVectorLabelString( valme.vector ); // this is the pattern location	  
      char *fstr = GetFieldString( valme.vector, PDFV_LABEL );	 // this is the edit buffer location
      
      TR_DEBUG7(PATTERN_TOOL, BIT_22, 0, 
		"PatternData::AddValidated()block1 vec[%d] badLabel = %d, labelInPattern = %d, labelstr = `%s`, vstr=`%s`, wstr=`%s` fstr=`%s` \n",
		valme.vector, valme.badLabel, gvec, valme.labelString.c_str(), EV_NS(vstr), EV_NS(wstr),EV_NS(fstr) );      
      
      if ( valme.labelString.empty() ) // --something is going to get cleared. --  (maybe)
	{                                                            
	  if (fstr && strlen(fstr) > 0) // but really we are adding a label
	    {
	      maybehidden = label_get_hidden(fstr);
	      label_create (fstr, gvec, maybehidden, valme.vector );
	      valme.labelString = fstr; // re-assign to label that is changing 
 	    } 
	  else if ( vstr && strlen(vstr) > 0 )  // we are clearing a local label
	    {
 	      int inpat = label_get_patloc (vstr);
	      int ihide = label_get_hidden(vstr);
	      if ( valme.vector == inpat ) // were taking out the pat
		{
		  label_delete_local ( vstr, valme.vector ); 
		  label_update_pat ( vstr, inpat, true  );  // hide the pat
		}
	      else
		{
 		  label_delete_local (  vstr, valme.vector );  
		}
	        valme.labelString = vstr; // re-assign to label that is changing   
	    }
	  else if ( wstr && strlen(wstr) > 0 )  // or we are clearing a pat label
	    {
 	      int inpat = label_get_patloc (wstr);
	      int ihide = label_get_hidden(wstr);
	      label_delete_local ( wstr, valme.vector ); 
	      label_update_pat ( wstr, inpat, true );  // hide the pat
	      valme.labelString = wstr;  // re-assign to label that is changing
	    }	  
	  // the label might already be cleared, then vstr will aslo be empty, and this is a nop.
    	}
      else if ( gvec > -1 && !valme.labelString.empty() )  // look at the vector location
	{
	  if ( wstr && strlen(wstr) > 0  ) // get effective pattern label
	    {   // the incoming label is not the same as the pattern label, this means it should be gone?
	      if ( strcmp ( wstr, valme.labelString.c_str()) != 0 ) // no the same string
		{
 		  // wstr is the label that is being hidden, actuall removed
		  label_delete (  valme.vector );
		  // valme.labelString is the new label at that position
		  maybehidden = false;  
		  label_create ( valme.labelString, gvec, maybehidden, valme.vector );  // create hidden label, crouching validation
		}
	      else // they are equal, the label has returned!
		{
		  maybehidden = false;  // the incoming label is not the same as the pattern label, this means it should be gone?
		  label_create ( wstr, valme.vector, maybehidden, valme.vector );  // create hidden label, crouching validation
		}
 	    }
	  else  // there isnt anything there, log the pattern label as shown
	    {
	      label_create ( valme.labelString, gvec, maybehidden, valme.vector );
 	    }
   	}
      else // new local label is created.
	{ 
	  label_create ( valme.labelString.c_str(), gvec, maybehidden, valme.vector );
  	}
      delete [] fstr;
      delete [] wstr;
      fstr = NULL;
      wstr = NULL;

      // ----------------------------------------------------------------------------------------------------
      // check failure, validation conditions 
      //  for labels that have duplicates, the earlist number, eithin pat or in local list, is considered the "good" one,
      //  all others are bad and should be flagged. The Validate List needs to allow a record thru is it is bad.
      //  valme.vector is the only item that is used to 
      // ----------------------------------------------------------------------------------------------------      
      int nn = 0, num = 0;
      std::vector <int> mylocations;
      std::string mylabel;
      num = label_num();
      for (nn=0; nn<num; nn++ )
	{
	  if ( label_duplicate ( nn, mylabel, mylocations ) )
	    {
	      std::sort( mylocations.begin(), mylocations.end()); // sort it, just in case

	      int zz = 0;  
	      int getout = 0;
	      for ( zz=0; zz< mylocations.size(); zz++ ) // look for unwanted (removed) labels
		{
		  if ( valme.vector == mylocations[zz] ) 
		    getout = 1;
		}
	      
	      if ( getout == 0 && matchLabelValidated( valme.vector, mylabel)  ) 
		{
		  ClearRegisteredFailure ( valme.vector, PDFV_LABEL );
                  continue; 
		}

 	      // look thru the validated list, and see if there are records for the "bad" vectors/fields
	      // ensure there is NO error on the 1st label instance
	      // ensure there are records for existing dups
	      // and make the one coming in fall thru to become error

	      int bb = 0;
	      int got = -1;
	      for ( bb=0; bb<NumValidated(); bb++)
		{
		  if ( matchLabelValidated( mylocations[0], mylabel )  > -1 )
		     got = bb;
 		}
	      if ( got > -1 ) // the 1st has an error logged against it, remove that record.
		{
		  ClearRegisteredFailure ( mylocations[0], PDFV_LABEL );
		}
	  
	      // make sure the others have errors except for the incoming Label,
	      // except for the incoming vector, which will be falling thru to
	      // create a vallidation record.

	      labelreturn = false;  // let it fall thru to create a validation error
  	    }
	  else // no dup, if there is a single location, there is one label, 
	    {    
	      // make sure there are no errors on this described label
	      int locx = -1; // find location of label, default = none.
	      int bb = 0;
	      int got = -1;
	      if (!mylocations.empty()) locx = mylocations[0]; 
	      for ( bb=0; bb<NumValidated(); bb++)
		{
		  if ( matchLabelValidated( locx, mylabel) > -1 )
		     got = bb;
 		}
	      if ( got> -1) // the 1st has an error logged against it, remove that record.
		{
		  ClearRegisteredFailure ( locx, PDFV_LABEL );
		  return;
		}
 	      labelreturn = true;  // let it fall thru to create a validation error
	    }
	}
 	       
      if (labelreturn == true )   // if there isn't a label validation problem.
	return;
    }

  std::map<int,int>::iterator it = m_valMap.find(valme.vector); // is it encoded already?
  if (it != m_valMap.end()) // yes, found it, update incrementally
    {
      m_valBuf[it->second].isbad = 0;  // start clearing flag
      if (valme.badLabel > 0) { m_valBuf[it->second].badLabel = valme.badLabel; m_valBuf[it->second].isbad = 1; } // merge (add) differences for Labels, set flag
      if (valme.badWFRef > 0) { m_valBuf[it->second].badWFRef = 1; m_valBuf[it->second].isbad = 1; } // flag for WFRef
      if (valme.badMicro > 0) { m_valBuf[it->second].badMicro = 1; m_valBuf[it->second].isbad = 1; } // flag for Microcode
      if (valme.badVector >0) { m_valBuf[it->second].badVector = 1; m_valBuf[it->second].isbad = 1; } // 153038 barnicle, bill for "empty" vectors
      if (!valme.vectormap.empty()) 
	{	  	  
	  int emptyv = true, mm = 0;
	  for( mm=0; mm<valme.vectormap.size(); mm++) // check for a non-space alias char to be considered non-empty.
	    if ( valme.vectormap[mm] != ' ' ) 
	      {
		emptyv = false;
		break;
	      }
	  if (emptyv) m_valBuf[it->second].badVector = 1;  // flag this as an empty vector
	  else  m_valBuf[it->second].badVector = 0;
	  m_valBuf[it->second].vectormap.assign(valme.vectormap); // otherwise there are alias failures
	  m_valBuf[it->second].isbad = 1; 
	} // str for bad chars in vector
      if (!valme.eventmap.empty()) { m_valBuf[it->second].eventmap.assign(valme.eventmap); m_valBuf[it->second].isbad = 1; } // string for bad chars in event
      if (!valme.dspmap.empty()) { m_valBuf[it->second].dspmap.assign(valme.dspmap); m_valBuf[it->second].isbad = 1; } // string for bad chars in dsp
      TR_DEBUG3(PATTERN_TOOL, BIT_22, 0, "PatternData::AddValidated() found map <%d,%d> isbad=%d", it->first, it->second, m_valBuf[it->second].isbad );
      if (!valme.dspmap.empty()) { m_valBuf[it->second].dspmap.assign(valme.dspmap); m_valBuf[it->second].isbad = 1; } // string for bad chars in dsp

      if (!valme.labelString.empty()) { m_valBuf[it->second].labelString.assign(valme.labelString ); } // store new label data
      if (gvec > -1 ) { m_valBuf[it->second].labelInPattern = gvec;  } // store new label data 

      TR_DEBUG3(PATTERN_TOOL, BIT_22, 0,
	     	"PatternData::AddValidated() found map <%d,%d> isbad=%d\n", it->first, it->second, m_valBuf[it->second].isbad );   
    }
  else // no, add it to the map, vector
    {
      TR_DEBUG3(PATTERN_TOOL, BIT_22, 0, 
		"PatternData::AddValidated() add map entry <%d,%d> isbad=%d\n", vec, nextb ,valme.isbad );
      m_valMap.insert ( std::make_pair(vec, nextb) );  // add new directions to the map
      m_valBuf.push_back ( valme );  // add the data record to the cache
    }
}


// 152895 label work
// returns index of valid db where labels is located, or -1 for fail
int PatternData::matchLabelValidated ( int vec, std::string &label ) 
{
  int bb = 0;
  for ( bb=0; bb<m_valMap.size(); bb++)
    {
      if ( m_valBuf[bb].vector == vec && m_valBuf[bb].badLabel == 1 && m_valBuf[bb].labelString.compare(label) == 0 )
	{
	  return bb;  
	}
  }
  return -1;
}

//positions will need to be recalculated depending on ...
// insertions (paste?) for vals at or after the insert, the number added must be added to the val's vector numbers
// deletions for vals at or after the delete, the number of deletes must be subtracted from val's vector numbers
// if in the deleted range -- remove val entirely.  
// delete/insert/paste after vals is a non-event, no action needs to be taken.
// we are assuming that there will not be an instance of both an insert and delete in the same operation.
void PatternData::FixValidated( int v1, int ins, int del ) // 153038 fix in process validations.
{
  TR_DEBUG3(PATTERN_TOOL, BIT_22, 0, "PatternData::FixValidated ( %d,%d,%d )", v1, ins, del );   
  
  int endpt = 0;

  int nn=0;
  
  // insertions for vals at or after the insert, the number added must be added to the val's vector numbers 
  if ( ins > 0 ) 
    {
      endpt = v1 + ins;
      //fix both the m_valBuf (data) and m_valMap (collection)
      for ( nn=0; nn< m_valBuf.size(); nn++)
	{
	  if ( m_valBuf[nn].vector >= v1 )
	    {
	      m_valBuf[nn].vector += ins;
	      if ( m_valBuf[nn].labelInPattern > -1) // handle where pat label vector is mapped in edit buffer 
		{ 
		  int gvec = m_rangeMap.WkspIndexToVector ( m_valBuf[nn].labelInPattern ); // may be -1 if not mapped in edit buffer
		  m_valBuf[nn].labelInPattern = gvec; 
		}
	    }
	}

      std::map<int,int> tmpmap;   // stupid map rewriter.
      std::map<int,int>::iterator it;
      for( it= m_valMap.begin(); it != m_valMap.end(); ++it ) 
	{
	  // iterator->first = key
	  // iterator->second = value
	  // Repeat if you also want to iterate through the second map.
	  // printf ( "PatternData::FixValidated ( %d,%d,%d ) m_valMap<%d, %d>\n", v1, ins, del, it->first, it->second );
	  int key = it->first; // get the key value, which is gonna change
	  if ( key >= v1 )
	    {
	      tmpmap.insert ( std::make_pair( key + ins, it->second ) );  // add new directions to the map
	    }
	  else // no change in paring
	    tmpmap.insert ( std::make_pair( it->first, it->second  ) );  // add new directions to the map
	}
      m_valMap = tmpmap;
    }

  // deletions for vals at or after the delete, the number of deletes must be subtracted from val's vector numbers
  // if in the deleted range -- remove val entirely.  
  else if ( del > 0 ) 
    {
      endpt = v1 + del; 
      //fix both the m_valBuf (data) and m_valMap (collection)
      for ( nn=0; nn< m_valBuf.size(); nn++)
	{
	  if ( m_valBuf[nn].vector >= v1 )
	    {
	      m_valBuf[nn].vector -= del;
	    }
	  if ( m_valBuf[nn].labelInPattern > -1) // handle where pat label vector is mapped in edit buffer 
	    { 
	      int gvec = m_rangeMap.WkspIndexToVector ( m_valBuf[nn] .labelInPattern ); // may be -1 if not mapped in edit buffer
	      m_valBuf[nn].labelInPattern = gvec; 
	    }
	}

      std::map<int,int> tmpmap;   // stupid map rewriter.
      std::map<int,int>::iterator it;
      for( it= m_valMap.begin(); it != m_valMap.end(); ++it ) 
	{
	  // iterator->first = key, iterator->second = value
	  int key = it->first; // get the key value, which is gonna change
	  if ( key >= v1 &&  key < endpt )  // in the delete range, remove these
	    {
	      // remove the m_valBuf entry? no, it would screw up indexing,
	      // make the entry non-erroring, it may error again...
	      m_valBuf[it->second].isbad = 0;
	      m_valBuf[it->second].badLabel = 0;
	      m_valBuf[it->second].badWFRef = 0;
	      m_valBuf[it->second].badMicro = 0;
	      m_valBuf[it->second].badVector = 0;
	      m_valBuf[it->second].vectormap.clear();
	      m_valBuf[it->second].eventmap.clear();
	      m_valBuf[it->second].dspmap.clear();
	      m_valBuf[it->second].labelString.clear();
	      m_valBuf[it->second].labelInPattern = -1;
	      // and just dont add the encoding.
	    }
	  else if ( key >= endpt ) // after the del range, subtract off range
	    {
	      tmpmap.insert ( std::make_pair( key - del, it->second ) );  // add new directions to the map
	    }
	  else // no change in paring
	    tmpmap.insert ( std::make_pair( it->first, it->second ) );  // add new directions to the map
	}
      m_valMap = tmpmap;
    }
}


void PatternData::ClearValidated()  ///< clears list of validated items.
{
  m_valMap.clear();
  m_valBuf.clear();
}

// clears a validated field failure
void PatternData::ClearRegisteredFailure ( int vector, int field )
{
  std::map<int,int>::iterator it = m_valMap.find(vector); // is it encoded already?
  if (it != m_valMap.end()) // yes, we have an encoding
    {
      TR_DEBUG5(PATTERN_TOOL, BIT_22, 0,
		"PatternData::ClearRegisteredFailure (%d,%s) found map <%d,%d> isbad=%d", 
		vector, fieldStr(field), it->first, it->second, m_valBuf[it->second].isbad );   

      if (field == PDFV_LABEL )
	{
	  m_valBuf[it->second].badLabel = 0;  
	  m_valBuf[it->second].labelString.clear();
	  m_valBuf[it->second].labelInPattern = -1;
	}
      if (field == PDFV_VECTOR )
	{
	  m_valBuf[it->second].badVector = 0; 
	  m_valBuf[it->second].vectormap.clear(); 
	}
      if (field == PDFV_MICRO ) // 155475
	{
	  m_valBuf[it->second].badMicro = 0; 
	  m_valBuf[it->second].vectormap.clear(); 
	}
      if (field == PDFV_WFREF ) // 155475
	{
	  m_valBuf[it->second].badWFRef = 0; 
	  m_valBuf[it->second].vectormap.clear(); 
	}
      if (field == PDFV_DSP ) // 156458
	{
	  m_valBuf[it->second].dspmap.clear();
	}
      if (field == PDFV_SYNC )// 156458
	{
	  m_valBuf[it->second].eventmap.clear();
	}
      //  clear the fail flag also if all items are cleared
      if ( m_valBuf[it->second].badLabel
	   || m_valBuf[it->second].badWFRef
	   || m_valBuf[it->second].badMicro
	   || m_valBuf[it->second].badVector
	   || !m_valBuf[it->second].vectormap.empty()
	   || !m_valBuf[it->second].eventmap.empty()
	   || !m_valBuf[it->second].dspmap.empty() )
	m_valBuf[it->second].isbad = 1;
      else
	m_valBuf[it->second].isbad = 0;
    }
}

void PatternData::DebugDumpValidation ()  // dump state of validation structures
{ 
  int nn=0;
  printf ( " PatternData::DebugDumpValidation () m_valBuf[%zd], m_valMap[%zd] \n", m_valBuf.size(), m_valMap.size() );
  for ( nn=0; nn< m_valBuf.size(); nn++)
    {
      printf ( "m_valBuf[%d] Vec=%d bad=%d L%d W%d M%d V%d, strs=`%s`,`%s`,`%s`, label`%s`, vec %d\n", 
	       nn, 
	       m_valBuf[nn].vector,     ///< vector number to validate
	       m_valBuf[nn].isbad,      ///< is this a bad vector
	       m_valBuf[nn].badLabel,   ///< flag for Label
	       m_valBuf[nn].badWFRef,   ///< flag for WFRef
	       m_valBuf[nn].badMicro,   ///< flag for Microcode
	       m_valBuf[nn].badVector,  ///< 153038 flag for bad vector 
	       m_valBuf[nn].vectormap.c_str(), ///< string for bad chars in vector
	       m_valBuf[nn].eventmap.c_str(),  ///< string for bad chars in event 
	       m_valBuf[nn].dspmap.c_str(),    ///< string for bad chars in dsp 
	       m_valBuf[nn].labelString.c_str(),
	       m_valBuf[nn].labelInPattern );

	}
  
  std::map<int,int>::iterator it;
  for( it= m_valMap.begin(); it != m_valMap.end(); ++it ) 
    {
      printf ( "m_valMap<%d, %d>\n",  it->first, it->second );
    }
}
 
 
/** Add a callback routine to be called when the pattern needs validation
 */
void PatternData::AddValidateCB( void (*validate_function)( const void *),
				const void *vcbArg)
{
  // 32_to_64_porting
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::AddValidateCB (%tx,%tX) `%s`",
	    (uintptr_t)validate_function, (uintptr_t)vcbArg, m_tag.c_str() );
  m_validateProc = validate_function;
  m_vcbArg = vcbArg;

}

/** Remove a callback routine by routine pointer and argument
 */
void PatternData::RemoveValidateCB( void (*validate_function)( const void *),
				   void *cbArg)
{
    m_validateProc = NULL;
    m_vcbArg = NULL;
}

/** Call the stored validate callback procedure for this buffer to validate the
    changed area(s) on the screen,
*/
void PatternData::callValidateCB()
{
  // 32_to_64_porting
  TR_DEBUG3(PATTERN_TOOL, BIT_10, 0, "PatternData::callValidateCBs () %tX %tX  `%s`\n",
	    (uintptr_t)m_validateProc, (uintptr_t)m_vcbArg, m_tag.c_str() );

  if (m_validateProc)
    {
      (*m_validateProc)( m_vcbArg); // push out the validation requests
    }
}



/// by default is set to be a vlsi selection
Selection::Selection()
{
    m_type = NO_SELECTION;
    SetFields(PDFV_HEADER, PDFV_ALL_FIELDS);
}

inline int Selection::InSelection(int vector,
				  int field,
				  int pos) const
{
    switch(m_type) {
        case NO_SELECTION:
        case HEADER_SELECTION:
            return(FALSE);
        case CHARACTER_SELECTION:
            return(vector == m_startVector && field == m_field &&
                   pos >= m_startPos && pos < m_endPos);
        case RECTANGULAR_SELECTION:
            return(vector >= m_startVector && vector < m_endVector &&
                   field == m_field && pos >= m_startPos && pos < m_endPos &&
                   field != PDFV_COMMENT_BEFORE && field != PDFV_COMMENT_AFTER);
        case VECTOR_SELECTION:
            return(vector >= m_startVector && vector < m_endVector);
        default:
            break;
    }
    return(FALSE);
#if 0
    return(m_type != NO_SELECTION &&
           vector >= m_startVector && vector < m_endVector &&
           (m_field == m_all_fields || field == m_field) &&
           pos >= m_startPos && pos < m_endPos);
#endif
}

int Selection::SignalSelected(HeaderHandle headerID,
			      int signal) const
{
    return(m_type == HEADER_SELECTION && m_headerID == headerID &&
           signal >= m_startPos && signal < m_endPos);
}

void Selection::CharSelect(int vector,
			   int field,
			   int startPos,
			   int endPos)
{
    m_type = startPos == endPos ? NO_SELECTION : CHARACTER_SELECTION;
    m_startVector = vector;
    m_endVector = vector + 1;
    m_field = field;
    m_startPos = Min(startPos, endPos);
    m_endPos = Max(startPos, endPos);
}

void Selection::VectorSelect(int startVector,
			     int endVector)
{
    m_type = startVector == endVector ? NO_SELECTION : VECTOR_SELECTION;
    m_startVector = Min(startVector, endVector);
    m_endVector = Max(startVector, endVector);
    m_field = m_all_fields;
    m_startPos = 0;
    m_endPos = INT_MAX;
}

void Selection::RectSelect(int startVector,
			   int endVector,
			   int field,
                           int startPos,
			   int endPos)
{
    m_type = startPos == endPos || startVector == endVector ? NO_SELECTION :
             RECTANGULAR_SELECTION;
    m_startVector = Min(startVector, endVector);
    m_endVector = Max(startVector, endVector);
    m_field = field;
    m_startPos = Min(startPos, endPos);
    m_endPos = Max(startPos, endPos);
}

void Selection::HeaderSelect(HeaderHandle id,
			     int startSignal,
			     int endSignal)
{
    m_type = startSignal == endSignal ? NO_SELECTION : HEADER_SELECTION;
    m_headerID = id;
    m_field = m_header_field;
    m_startPos = Min(startSignal, endSignal);
    m_endPos = Max(startSignal, endSignal);
}

void Selection::Unselect()
{
    m_type = NO_SELECTION;
}

void Selection::UpdateSelection(int vector,
				int nVectorsInserted,
                                int nVectorsDeleted,
				int inField,
				int fieldPos,
                                int nCharsInserted,
				int nCharsDeleted)
{
    if(m_type == NO_SELECTION || m_type == HEADER_SELECTION ||
       vector > m_endVector)
        return;

    // Vector-level modifications
    if(vector + nVectorsDeleted <= m_startVector) {
        m_startVector += nVectorsInserted - nVectorsDeleted;
        m_endVector += nVectorsInserted - nVectorsDeleted;
    }
    else if(vector <= m_startVector && vector+nVectorsDeleted >= m_endVector) {
        m_type = NO_SELECTION;
    }
    else if(vector <= m_startVector && vector+nVectorsDeleted < m_endVector){
        m_startVector = vector;
        m_endVector = nVectorsInserted + m_endVector - nVectorsDeleted;
    }
    else if(vector < m_endVector) {
        m_endVector += nVectorsInserted - nVectorsDeleted;
        if(m_endVector <= m_startVector)
            m_type = NO_SELECTION;
    }
    if(m_type != CHARACTER_SELECTION || inField != m_field)
        return;

    // Character-level modifications
    if(fieldPos+nCharsDeleted <= m_startPos) {
        m_startPos += nCharsInserted - nCharsDeleted;
        m_endPos += nCharsInserted - nCharsDeleted;
    }
    else if(fieldPos <= m_startPos && fieldPos+nCharsDeleted >= m_endPos) {
        m_type = NO_SELECTION;
    }
    else if(fieldPos <= m_startPos && fieldPos+nCharsDeleted < m_endPos) {
        m_startPos = fieldPos;
        m_endPos = nCharsInserted + m_endPos - nCharsDeleted;
    }
    else if(fieldPos < m_endPos) {
        m_endPos += nCharsInserted - nCharsDeleted;
        if(m_endPos <= m_startPos)
            m_type = NO_SELECTION;
    }
}


/**
 Selection converter procedure used to answer selection requests when
 the a PatternData object owns the primary selection (via its selectionOwner
 widget which has a pointer to the PatternData object stuffed in its
 XmUserData resource.  Provides data to the selection requestor in the
 requested format.

 Note: Memory left in the *value field is freed by Xt as long as there is no
 done_proc procedure registered in the XtOwnSelection call where this
 procdeure is registered
*/
static Boolean convertSelectionCB(Widget w,
				  Atom *,
				  Atom *target,
                                  Atom *type,
				  XtPointer *value,
				  unsigned long *length,
				  int *format)
{
  TR_DEBUG1(PATTERN_TOOL, BIT_21, 0,
	    "convertSelectionCB(%X)",
	     w );

    Display *display = XtDisplay(w);
    const int N_SELECT_TARGETS = 7;
    static Atom targetsAtom, vectorTextAtom, textAtom, deleteAtom = 0;
    static Atom targets[N_SELECT_TARGETS];
    if(deleteAtom == 0) {
        deleteAtom = XInternAtom(display, "DELETE", FALSE);
        vectorTextAtom = XInternAtom(display, "VECTOR_TEXT", FALSE);
        textAtom = XInternAtom(display, "TEXT", FALSE);
        targetsAtom = XInternAtom(display, "TARGETS", FALSE);
        targets[0] = XA_STRING;
        targets[1] = textAtom;
        targets[2] = vectorTextAtom;
        targets[3] = targetsAtom;
        targets[4] = XInternAtom(display, "MULTIPLE", FALSE);
        targets[5] = XInternAtom(display, "TIMESTAMP", FALSE);
        targets[6] = deleteAtom;
    }

    // Target is "TARGETS", return a list of targets we can handle
    if(*target == targetsAtom) {
        Atom *retTargets = (Atom *)XtMalloc(sizeof(Atom) * N_SELECT_TARGETS);
        memcpy(retTargets, targets, sizeof(targets));
        *type = XA_ATOM;
        *value = retTargets;
        *length = N_SELECT_TARGETS;
        *format = 32;
        return(TRUE);
    }

    // Target is text or string
    PatternData *patData=NULL;;
    XtVaGetValues(w, XmNuserData, &patData, NULL);	// 32_to_64_porting
    if(*target == XA_STRING || *target == textAtom) {
        int selType = patData->GetSelection()->Type();
        if(selType == NO_SELECTION || selType == VECTOR_SELECTION ||
           selType == HEADER_SELECTION)
            return(FALSE);
        *type = XA_STRING;
        int textType=0;
        *value = patData->GetSelected(&textType);
        *length = strlen(nullToBlank((char *)*value));// 81770 01-20-2004 MEM
        *format = 8;
        return(TRUE);
    }

    // Target is VECTOR_TEXT
    if(*target == vectorTextAtom) {
        int selType = patData->GetSelection()->Type();
        if(selType == NO_SELECTION || selType != VECTOR_SELECTION)
            return(FALSE);
        *type = vectorTextAtom;
        int textType = 0;
        *value = patData->GetSelected(&textType);
        *length = strlen(nullToBlank((char *)*value));// 81770 01-20-2004 MEM
        *format = 8;
        return(TRUE);
    }

    // Target is "DELETE": delete primary selection.  Note the decision to
    // choose overstrike-mode delete is based only on the defaults for the
    // widget, since multiple widgets can view this data, there's no choice.
    if(*target == deleteAtom) {
        patData->DeleteSelected(patData->GetSelection()->Field() == patData->GetVectorField());
        *length = 0;
        *format = 8;
        *type = deleteAtom;
        *value = NULL;
        return(TRUE);
    }

    // targets TIMESTAMP and MULTIPLE are handled by the toolkit, any
    // others are unrecognized, return FALSE
    return(FALSE);
}

static void loseSelectionCB(Widget w, Atom *)
{
    PatternData *patData=NULL;
    XtVaGetValues(w, XmNuserData, &patData, NULL);	// 32_to_64_porting
    patData->Unselect();
}


static char *emptyAllocatedString()
{
    char *string =  new char[1];
    string[0] = '\0';
    return(string);
}

static inline const char *nullToBlank(const char *string)
{
    return(string == NULL ? "" : string);
}

/** Allocate and copy a string (equivalent of strdup, but uses new because
 C++ warns not to mix malloc and new).
*/
static char *strDup(const char *stringToCopy)
{
    char *outString = new char[strlen(nullToBlank(stringToCopy)) + 1];// 81770 01-20-2004 MEM
    strcpy(outString, stringToCopy);
    return(outString);
}


void PatternData::SetNVectorsPerGroup( int num ) //VG UDIG
{
  if ( num < 1 || num > 16 )
    num = 1;

  num_vectors_per_group = num;
}

/** Get Num vectors in a multistate pattern VectorGroup
 */
int PatternData::
NVectorsPerGroup() const
{
    return(num_vectors_per_group);
}


void PatternData::AddHeader ( HeaderData *hdx )  ///< stuff in actual (syntho-signal) header
{
  TR_DEBUG1(PATTERN_TOOL, BIT_21, 0,
	    " PatternData::AddHeader (%X)",  hdx );
  HeaderDataArray *hda = GetHeaderDataArray( m_domainNumber );
  //  printf ( "PatternData::AddHeader (%p) domain[%d] hda = %p %s\n",hdx, m_domainNumber, hda, m_tag.c_str() );
  if ( hda )
    hda->AddHeader(hdx);  ///< was HeaderDataList
}



int PatternData::GetSERowView() const // small editor row view enabled?
{
  return m_seview.size();
}

void PatternData::SetSERowView ( int vector, int viewstyle ) // set a small editor row view
{
   m_seview.insert( m_seview.begin() + vector, viewstyle );
}

int PatternData::GetSERowView ( int vector ) const ///< get a small editor row view value
{
  return m_seview[vector];
}

// tasatrya, SPR155654, 02 June 2015
bool PatternData::NeedLoadVectors(int nowVector)
{
    int fromMyBuf=0;
    m_tilvMap.TranslateVector(nowVector, &fromMyBuf);
    return fromMyBuf == 0;
}

