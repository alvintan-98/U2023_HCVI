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
// This file contains code for interfacing with the EnVision signal header
// object, and storage for local signal-header-related and per-pin data
//
#include <string.h>
#include <stdlib.h>
#include "pt.hxx"
#include "util.hxx"
#include "headerData.hxx"
#include <vector>
#include <string>

/// hdrVecTransTypes defines the types of chars used
enum hdrVecTransTypes
{
  COPY_CHAR,  ///< a char which can be copied?
  HIDE_CHAR,  ///< this character (position) is hidden
  INSERT_SEP  ///< there is a separator in this position
};
/**... Mask for oxbi data values (drive enable, compare mask, value).  This
   should be an envision const, but I haven't found the right one yet. */
const int VALUE_MASK = 1;
/** When radix conversion to AsName fails because there's not a corresponding
    1 or 0 alias to the alias-prefix of a bus string, this character is
    inserted as a placeholder, so the conversion can take place, but the
    error gets marked.  (... It might be better to prohibit these conversions) */
const int RADIX_CONVERT_ERROR_CHAR = '^';


// local function definitions
static int digitsRequired(int nPins,
                          int radix, int ratio); // 150906 ratio work
static inline int aliasCharsRequired(int nPins,
                                     int radix, int ratio); // 150906 ratio work
static inline short readDigitChars(const char *string,
                                   int nChars,
                                   int radix,
                                   char alias1);
static inline void writeDigitChars(char *string,
                                   int nChars,
                                   short value,
                                   int radix,
                                   char alias0,
                                   char alias1);

// #     #  #######     #     ######   #######  ######   ######      #     #######     #        #     ######   ######      #     #     #
// #     #  #          # #    #     #  #        #     #  #     #    # #       #       # #      # #    #     #  #     #    # #     #   #
// #     #  #         #   #   #     #  #        #     #  #     #   #   #      #      #   #    #   #   #     #  #     #   #   #     # #
// #######  #####    #     #  #     #  #####    ######   #     #  #     #     #     #     #  #     #  ######   ######   #     #     #
// #     #  #        #######  #     #  #        #   #    #     #  #######     #     #######  #######  #   #    #   #    #######     #
// #     #  #        #     #  #     #  #        #    #   #     #  #     #     #     #     #  #     #  #    #   #    #   #     #     #
// #     #  #######  #     #  ######   #######  #     #  ######   #     #     #     #     #  #     #  #     #  #     #  #     #     #


/// new class to contain HeaderData, just a
/// simple vector...
HeaderDataArray::HeaderDataArray()
  : m_data(),
    m_default(-1),
    m_dsprefs(0),    // number of dsprefs signals, made global to all headers in 149542
    m_dspHeight(0),  // height of dsp area in chars
    m_dspsignals(),  // definitions of the dsp refs
    m_syncrefs(0),   // number of syncrefs
    m_syncHeight(0), // height of dsp area in chars
    m_syncsignals()  // definitions of the sync refs
{
}

HeaderDataArray::~HeaderDataArray()
{
  int nn=0, sz = m_data.size();
  for ( nn=0; nn<sz; nn++)
    {
      HeaderData *hd = m_data[nn];
      delete hd;
      m_data[nn] = NULL;
   }

  m_data.clear();
  for (nn=0; nn<m_dspsignals.size(); nn++)
    if ( m_dspsignals[nn].name) free( m_dspsignals[nn].name);
  for (nn=0; nn< m_syncsignals.size(); nn++)
    if ( m_syncsignals[nn].name) free( m_syncsignals[nn].name);
  m_dspsignals.clear();
  m_syncsignals.clear();

}

void HeaderDataArray::DebugDump ( int level ) // dump state of object, level 0 = summary, higher numbers show more details
{
  if ( level == 0 )
    {
      printf ( "HeaderDataArray %p, headers[%d], defid[%d], dsp[%zd], sync[%zd]\n",
	       this,
	       NumHeaders(),
	       GetDefaultId(),
	       m_dspsignals.size(),  m_syncsignals.size()
	       );
    }
  if ( level > 0 )
    {
      int nn = 0;
      printf ( "HeaderDataArray %p, headers[%d], defid[%d], dsp[%zd], sync[%zd]\n",
	       this,
	       NumHeaders(),
	       GetDefaultId(),
	       m_dspsignals.size(),  m_syncsignals.size()
	       );
      for ( nn=0; nn<NumHeaders(); nn++)
	{
	  printf ( "hdr[%d] = handle %d\n", nn, m_data[nn]->GetID() );
	}
      for (nn=0; nn<m_dspsignals.size(); nn++)
	printf ("dsp[%d] = %s\n", nn, m_dspsignals[nn].name);
      for (nn=0; nn< m_syncsignals.size(); nn++)
	printf ("sync[%d] = %s\n", nn, m_syncsignals[nn].name);
    }
}

void HeaderDataArray::SetDefaultId ( HeaderHandle dfh ) // set the default header id
{
  m_default = dfh;
}

HeaderHandle HeaderDataArray::GetDefaultId () const  // get the default header id
{
  return m_default;
}

void HeaderDataArray::Clear()   // removes exerything
{
  //  printf ("HeaderDataArray::Clear() %p  called\n", this );
  int nn=0, sz = m_data.size();
  for ( nn=0; nn<sz; nn++)
    {
      HeaderData *hd = m_data[nn];
      delete hd;
      m_data[nn] = NULL;
   }

  m_data.clear();
  // and the global signals, 149542
  for (nn=0; nn<m_dspsignals.size(); nn++)
    if ( m_dspsignals[nn].name ) free( m_dspsignals[nn].name);
  for (nn=0; nn< m_syncsignals.size(); nn++)
    if ( m_syncsignals[nn].name) free( m_syncsignals[nn].name);
  m_dspsignals.clear();
  m_syncsignals.clear();
  m_default = -1;
  m_dsprefs=0;    // number of dsprefs signals, made global to all headers in 149542
  m_dspHeight=0;  // height of dsp area in chars
  m_syncrefs=0;   // number of syncrefs
  m_syncHeight=0; // height of dsp area in chars
}

void HeaderDataArray::AddHeader(HeaderData *hdx)  // stuff in a HeaderData
{
  if (hdx) hdx->SetParent(this); // 149542 add parent so api on headers doesnt have to change.
  m_data.push_back(hdx);
}

HeaderData *HeaderDataArray::GetHeader(HeaderHandle id) const // retrive by handle
{
  if ( id == NULL_HEADER_HANDLE ) return NULL;
  int nn=0;
  for ( nn=0; nn<m_data.size(); nn++)
    {
      if ( m_data[nn]->GetID() == id )
	return m_data[nn];

    }
  return NULL;
}

HeaderData *HeaderDataArray::GetHeaderByName(const char*name ) const  //retrieve by name
{
  if ( name == NULL) return NULL;
  int nn=0;
  for ( nn=0; nn<m_data.size(); nn++)
    {
      const char *namex = m_data[nn]->GetName();
      if ( namex )
	{
	  if ( strcmp ( name, namex ) == 0)
	    return m_data[nn];
	}
    }
  return NULL;
}

HeaderData *HeaderDataArray::GetHeaderByIndex(int idx) const  //retrieve by index
{
  if ( idx>=0 && idx < m_data.size() )
    return m_data[idx];
  return NULL;
}

int HeaderDataArray::NumHeaders() const   // how many in the array
{
  return m_data.size();
}


/** adds a dsprefname to the header, and computes the max height  */
void HeaderDataArray::AddDspRefName ( const char *name )
{
  TR_DEBUG1( PATTERN_TOOL, BIT_14, 0, "HeaderDataArray::AddDspRefName ( %s )", name?name:"NULL" );

  if ( name == NULL) return; // do nothing with nothing

  int nn = 0, len = 0;
  for (nn=0; nn< m_dspsignals.size(); nn++ )
    {
      if (strcmp( m_dspsignals[nn].name, name ) == 0 ) return; // if its already programmed, dont add it again, genius
    }                                          // if there are multiple headers, it will attempt to add for each header.

  signalData *sd = new signalData;
  if (sd)
    {
      sd->name = strdup (name);
      sd->hidden = false;
      sd->hasSep = false;
      sd->nChars = 1;
      sd->bus = NULL;
      sd->pin = 0;
      m_dspsignals.push_back(*sd);
    }
  m_dspHeight = 0;  // recalc height ( i.e. string length)
  for (nn=0; nn< m_dspsignals.size(); nn++ )
    {
      if (m_dspsignals [nn].name )
	{
	  len = strlen (m_dspsignals[nn].name);
	  TR_DEBUG4( PATTERN_TOOL, BIT_14, 0, "HeaderData::AddDspRefName (%s)  dsp[%d] `%s` len = %d",
		     name?name:"NULL", nn, m_dspsignals[nn].name, len );
	  if ( len > m_dspHeight )
	    m_dspHeight = len;
	}
    }
}

const char *HeaderDataArray::GetDspRefName( int indx )
{
  if ( indx >= 0 && indx < m_dspsignals.size() )
    {
      return m_dspsignals[indx].name;
    }
  return NULL;
}

/** adds a syncref to the header, and computes the max height */
void HeaderDataArray::AddSyncRefName ( const char *name )
{
  TR_DEBUG1( PATTERN_TOOL, BIT_14, 0, "HeaderData::AddSyncRefName ( %s ) ", name?name:"NULL"  );
  if ( name == NULL) return; // do nothing with nothing

  int nn = 0, len = 0;
  for (nn=0; nn< m_syncsignals.size(); nn++ )
    {
      if (strcmp( m_syncsignals[nn].name, name ) == 0 ) return; // if its already programmed, dont add it again, genius
    }

  signalData *sd = new signalData;
  if (sd)
    {
      sd->name = strdup (name);
      sd->hidden = false;
      sd->hasSep = false;
      sd->nChars = 1;
      sd->bus = NULL;
      sd->pin = 0;
      m_syncsignals.push_back(*sd);
    }

  m_syncHeight = 0;  // recalc height ( i.e. string length)
  for (nn=0; nn<m_syncsignals.size(); nn++ )
    {
      if (m_syncsignals[nn].name )
	{
	  len = strlen (m_syncsignals[nn].name);
	  TR_DEBUG5( PATTERN_TOOL, BIT_14, 0, "HeaderData::AddSyncRefName(%s) %d sync[%d] `%s` len = %d",
		     name?name:"NULL", NSyncRefNames(),  nn, GetSyncRefName(nn), len );
	  if ( len > m_syncHeight )
	    m_syncHeight = len;
	}
    }
}

/** returns syncref name at index */
const char *HeaderDataArray::GetSyncRefName( int indx )
{
  if ( indx >= 0 && indx < m_syncsignals.size() )
    {
      return m_syncsignals [indx].name;
    }
  return NULL;
}

/** return number of dspref names */
int HeaderDataArray::NDspRefNames() const
{
  return m_dspsignals.size();
}

/** return height (strlen) of dspref names */
int HeaderDataArray::DspRefHeight() const
{
  return m_dspHeight;
}

/** return number of syncref names */
int HeaderDataArray::NSyncRefNames() const
{
  return m_syncsignals.size();
}

/**  return height (strlen) of syncref names */
int HeaderDataArray::SyncRefHeight() const
{
  return m_syncHeight;
}

void HeaderDataArray::ClearSync()  // 152977  clear these out for incremental edits
{
  m_syncrefs = 0;   // number of syncrefs 
  m_syncHeight = 0; // height of dsp area in chars  
  int nn=0;
  for ( nn=0; nn<m_syncsignals.size(); nn++)// free the names
    free( m_syncsignals[nn].name );
  m_syncsignals.clear(); //  clear the vector
}

void HeaderDataArray::ClearDsp()   // 152977  clear these out for incremental edits
{
  m_dsprefs = 0;   // number of dsprefs signals 
  m_dspHeight = 0; // height of dsp area in chars  
  int nn=0;
  for ( nn=0; nn< m_dspsignals.size(); nn++) // free the names
    free( m_dspsignals[nn].name );
  m_dspsignals.clear(); // clear the vector
}



// #     #  #######     #     ######   #######  ######   ######   #######  #     #     #     ###  #     #     #     ######   ######      #     #     #
// #     #  #          # #    #     #  #        #     #  #     #  #     #  ##   ##    # #     #   ##    #    # #    #     #  #     #    # #     #   #
// #     #  #         #   #   #     #  #        #     #  #     #  #     #  # # # #   #   #    #   # #   #   #   #   #     #  #     #   #   #     # #
// #######  #####    #     #  #     #  #####    ######   #     #  #     #  #  #  #  #     #   #   #  #  #  #     #  ######   ######   #     #     #
// #     #  #        #######  #     #  #        #   #    #     #  #     #  #     #  #######   #   #   # #  #######  #   #    #   #    #######     #
// #     #  #        #     #  #     #  #        #    #   #     #  #     #  #     #  #     #   #   #    ##  #     #  #    #   #    #   #     #     #
// #     #  #######  #     #  ######   #######  #     #  ######   #######  #     #  #     #  ###  #     #  #     #  #     #  #     #  #     #     #

// Class to encapsulate the multiple domain aspect of abstract
// signal headers for patterns 149542
HeaderDomainArray::HeaderDomainArray()
  : m_data()
{
}

HeaderDomainArray::~HeaderDomainArray()
{
  m_data.clear();
}

void HeaderDomainArray::DebugDump ( int level ) // dump state of object, level 0 = summary, higher numbers show more details
{
  if ( level == 0 )
    {
      printf ( "HeaderDomainArray() %p has %zd domains\n", this, m_data.size() );
    }
  if ( level > 0 )
    {
      printf ( "HeaderDomainArray() %p has %zd domains\n", this, m_data.size() );
      int nn = 0;
      for ( nn=0; nn<m_data.size(); nn++)
	{
	  HeaderDataArray *hdx =GetHeaderDataArray(nn);
	  if ( hdx )
	    {
	      printf ( "domain[%d] = ", nn );
	      hdx->DebugDump(0);
	    }
	  else printf ( "domain[%d] = NULL\n", nn );
	}
    }
}


int HeaderDomainArray::NumHeaders(int domain) const   // how many in the array
{
  const HeaderDataArray *hda = GetHeaderDataArray( domain );
  if (hda)
    return hda->NumHeaders();
  return 0;
}


void HeaderDomainArray::AddHeaderData(int domain, HeaderDataArray *hdx)  // stuff in a HeaderData
{
  if ( GetHeaderDataArray(domain) ) return;  // if there is already a HeaderDataArray created, leave it.

  std::vector <HeaderDataArray *>::iterator it;  // otherwise insert it at the proper index
  it = m_data.begin();  // set the iterator
  m_data.insert (it+domain, hdx);
}

HeaderDataArray *HeaderDomainArray::GetHeaderDataArray(int domain )
{
  if ( domain >= 0 && domain < m_data.size() )
    return m_data[domain];
  return NULL;
}

const HeaderDataArray *HeaderDomainArray::GetHeaderDataArray(int domain ) const
{
  if ( domain >= 0 && domain < m_data.size() )
    return  m_data[domain];
  return NULL;
}


// #     #  #######     #     ######   #######  ######   ######      #     #######     #
// #     #  #          # #    #     #  #        #     #  #     #    # #       #       # #
// #     #  #         #   #   #     #  #        #     #  #     #   #   #      #      #   #
// #######  #####    #     #  #     #  #####    ######   #     #  #     #     #     #     #
// #     #  #        #######  #     #  #        #   #    #     #  #######     #     #######
// #     #  #        #     #  #     #  #        #    #   #     #  #     #     #     #     #
// #     #  #######  #     #  ######   #######  #     #  ######   #     #     #     #     #


/** I'm not sure why (this?) C++ requires a default constructor which will
    never be used?  */
HeaderData::HeaderData()
  : m_id(0),         // handle of the sh
    m_parent(NULL),  // header data array parent
    m_name(),        // signal header name
    m_nColumns(0),   // number of columns (in vector area or fields)
    m_nSignals(0),   // number of signals
    m_nBusses(0),    // number of busses
    m_nVisCols(0),   // number of visible columns (in vector area?)
    m_heightInChars(0),  // height in chars (in vector area?)
    m_isScanHeader(0),   // is it a scan header?
    m_hiddenChars(NULL), // array with tokens for hidden columns
    m_visToData(NULL),   // visible to data lookup
    m_posToPin(NULL),  // position to pin lookup
    m_fmtErrMap(NULL), // a vector area wide error reporter
    m_signals(NULL),   //array of signal definitions
    m_busses(NULL),  // array of bus definitions
    m_rawsignals(NULL), ///< array of raw signal definitions from load
    m_nraw(0),          ///< number of raw signals
    m_isvalid(0)        ///< state var to say if a header is fully loaded and ready for use
{
  tr_assert ("Building empty HeaderData object"); // INTERNAL_ERR
}


/** HeaderData constructor, lets init ALL data. */
HeaderData::HeaderData(HeaderHandle id,  HeaderDataArray *parent )
  : m_id(id),        // handle of the sh
    m_parent(parent),  // header data array parent
    m_name(),        // signal header name
    m_nColumns(0),   // number of columns (in vector area or fields)
    m_nSignals(0),   // number of signals
    m_nBusses(0),    // number of busses
    m_nVisCols(0),   // number of visible columns (in vector area?)
    m_heightInChars(0),  // height in chars (in vector area?)
    m_isScanHeader(0),   // is it a scan header?
    m_hiddenChars(NULL), // array with tokens for hidden columns
    m_visToData(NULL),   // visible to data lookup
    m_posToPin(NULL),  // position to pin lookup
    m_fmtErrMap(NULL), // a vector area wide error reporter
    m_signals(NULL),   //array of signal definitions
    m_busses(NULL),  // array of bus definitions
    m_rawsignals(NULL), ///< array of raw signal definitions from load
    m_nraw(0),          ///< number of raw signals
    m_isvalid(0)        ///< state var to say if a header is fully loaded and ready for use
{
  ProcessHeader();

  TR_DEBUG3 ( PATTERN_TOOL, BIT_14, 0, "HeaderData::HeaderData(%d,%X) %X CTOR",
	      (int) id, 0, this );
}

HeaderData::~HeaderData()
{
  if (m_hiddenChars != NULL) delete [] m_hiddenChars;
  if (m_visToData != NULL) delete [] m_visToData;
  if (m_posToPin != NULL) delete [] m_posToPin;
  if (m_fmtErrMap != NULL) delete [] m_fmtErrMap;
  if (m_signals != NULL)
    {
      for (int s=0; s<m_nSignals; s++)
	free(m_signals[s].name);
      delete [] m_signals;
    }
  if (m_busses != NULL)
    {
      for (int b=0; b<m_nBusses; b++)
	delete m_busses[b].pins;
      delete [] m_busses;
    }
  if (m_rawsignals != NULL)
    {
      for (int s=0; s<m_nraw; s++)
	free(m_rawsignals[s].name);
      delete [] m_rawsignals;
    }

}

void HeaderData::SetParent ( HeaderDataArray *parent) // 149542
{
  m_parent = parent;
}

HeaderDataArray *HeaderData::GetParent()  // 149542
{
  return (m_parent);
}

const HeaderDataArray * HeaderData::GetParent() const  // 149542
{
  return (m_parent);
}

void HeaderData::Clear( int dspsync ) // clear out an existing header
{
  SetValidState (false);

  TR_DEBUG4( PATTERN_TOOL, BIT_14, 0, "HeaderData::Clear(%d) id[%d] %X,  %d busses",
	     dspsync, (int)m_id, this, m_nBusses );
  // preserve  m_id     // handle of the sh
  //           m_next   // next header data?
  //           m_name   // signal header name
  if (m_hiddenChars != NULL){ delete [] m_hiddenChars; m_hiddenChars = NULL; }
  if (m_visToData != NULL){ delete [] m_visToData; m_visToData = NULL; }
  if (m_posToPin != NULL) { delete [] m_posToPin; m_posToPin = NULL; }
  if (m_fmtErrMap != NULL) { delete [] m_fmtErrMap; m_fmtErrMap = NULL; }
  int nn=0;
  if (m_signals != NULL)
    {
      for ( nn=0; nn<m_nSignals; nn++)
	free(m_signals[nn].name);  // dump strings separately
      delete [] m_signals;
      m_signals = NULL;
    }
  
  if (dspsync)  // follow the argument directive
    {
      HeaderDataArray *hda = GetParent(); // the parent owns this data
      if (hda) 
	{
	  hda->ClearSync();  // 152977  clear these out for incremental edits
	  hda->ClearDsp();   // 152977  clear these out for incremental edits
	}
    }
}



void HeaderData::ProcessSignals( int nsig, int nbus)  ///< refill rawsignals, busses
{
  TR_DEBUG3( PATTERN_TOOL, BIT_14, 0, "HeaderData::ProcessSignals (sigs %d, bus %d) id[%d]",
	     nsig, nbus, (int)m_id  );
  int nn=0;

  if ( m_rawsignals != NULL)
    {
      for (int s=0; s<m_nraw; s++)
	free(m_rawsignals[s].name);
      delete [] m_rawsignals;
      m_rawsignals = NULL;
    }
  if (m_busses != NULL)
    {
      for (nn=0; nn<m_nBusses; nn++)
	delete [] m_busses[nn].pins;
      delete [] m_busses;
      m_busses = NULL;
      //  ( "ProcessSignals( sig=%d, bus=%d) removes busses\n", nsig, nbus );
    }


  if ( nsig > 0 ) // init signalData structs
    {
      m_rawsignals = new signalData[nsig];
      for ( nn=0; nn<nsig; nn++)
	{
	  m_rawsignals[nn].pin = -1;
	  m_rawsignals[nn].name = NULL;
	  m_rawsignals[nn].nChars = 0;
	  m_rawsignals[nn].hidden = False;
	  m_rawsignals[nn].hasSep = False;
	  m_rawsignals[nn].busi = -1;
	  m_rawsignals[nn].sclen = -1;
	  m_rawsignals[nn].bus = NULL;
	  m_rawsignals[nn].dinfo = 0;
	}
      m_nraw = nsig;
    }

  if ( nbus > 0 ) // init busData structs
    {
      m_busses = new busData[nbus];
      for ( nn=0; nn<nbus; nn++)
	{
	  m_busses[nn].signal = -1;
	  m_busses[nn].wkspStartCol = -1;
	  m_busses[nn].dataStartCol = -1;
	  m_busses[nn].fromRadix = 0;
	  m_busses[nn].toRadix = 0;
	  m_busses[nn].pins = NULL;
	  //  m_busses[nn].vPins = pins;
	  m_busses[nn].nPins = 0;
	  m_busses[nn].displayinfo  = 1;  // 149475 default to aliases
	  m_busses[nn].pinratio = 1; // 150906 default to 1
	}
      m_nBusses = nbus;  // 151301 use =, not - for assignment, genius
    }
}

/// fill from cappatted
void HeaderData::ProcessHeader()
{
  TR_DEBUG2( PATTERN_TOOL, BIT_14, 0, "HeaderData::ProcessHeader() id[%d] %X",
	     (int)m_id, this );

  Clear();  // remove internal containers, refill from m_rawsignals[]

  int nn = 0;
  int rawsignals = m_nraw; // copy this, it will be changed

  //  m_isScanHeader already decided
  int include_separators = TRUE;
  int vectorSize = 0;

  // do not display the separators for scan headers.
  if (m_isScanHeader)
    include_separators = FALSE;

  TR_DEBUG6( PATTERN_TOOL, BIT_14, 0,
    "HeaderData::ProcessHeader(1) id=%d, raw=%d, sigs=%d isep=%d, vs=%d, iscn=%d",
	  m_id, rawsignals, m_nSignals, include_separators, vectorSize, m_isScanHeader );

 for ( nn=0; nn<rawsignals; nn++)
    {
       TR_DEBUG10( PATTERN_TOOL, BIT_15, 0,
        "HeaderData::ProcessHeader(2) id=%d, rawsignal[%d] %s p%d, n%d, h%d, s%d, b%d, l%d di%d",
	      m_id,  nn, m_rawsignals[nn].name?m_rawsignals[nn].name:"(NULL)",
	      m_rawsignals[nn].pin,    m_rawsignals[nn].nChars, m_rawsignals[nn].hidden,
	      m_rawsignals[nn].hasSep, m_rawsignals[nn].busi,   m_rawsignals[nn].sclen, m_rawsignals[nn].dinfo );
    }

 if ( m_rawsignals == NULL || m_nraw == 0 ) return; // 151301 incomplete header definition, wait for content, dont crash.

 // replace this :
 //   m_nSignals = SHObject->InitHeaderSearch(vectorSize, include_separators);
 m_nSignals = 0; // we will recalc this
 for ( nn=0; nn<rawsignals; nn++ ) // scan raw signals
   {
     if ( !m_rawsignals[nn].hidden )  //  signal is not hidden
       {
	 int buspins = -1;
	 busData *busx = GetBusi( m_rawsignals[nn].busi );
	 if (busx)
	   {
	     buspins = busx->nPins;                             // Because the pattern boys keep cramming stuff into the signal header
	     busx->pinratio = m_rawsignals[nn].nChars;          // we have to scramble the data as it is input into the rawsignal, so
	     m_rawsignals[nn].nChars =  busx->nPins *  busx->pinratio;  // it can be consistent for later header data structures. 150906
	   }

	 vectorSize += GetDisplayVal ( m_rawsignals[nn].sclen, m_rawsignals[nn].busi, buspins, m_rawsignals[nn].dinfo,
				       m_rawsignals[nn].hasSep, m_rawsignals[nn].hidden, m_rawsignals[nn].nChars ); // 150906 ratio pins header display
       }
     m_nSignals ++;
   }

  // now we have the correct number in m_nSignals, and vectorSize (maybe)

  // m_nColumns holds the number of columns after conversion with
  // ConvertWkspVector (initially same as workspace, minus possible
  // initial separator, but diverges as radix changes are made).
  int hasInitialSep = m_rawsignals[0].hasSep; // SHObject->ContainsSeparator(0);

  m_nColumns = vectorSize - ((hasInitialSep && m_isScanHeader == FALSE) ? 1 : 0);
  m_nVisCols = m_nColumns;

  TR_DEBUG7( PATTERN_TOOL, BIT_14, 0,
   "HeaderData::ProcessHeader(3) id=%d, raw=%d, signals=%d, vs=%d, ncols=%d, 1sep=%d m_signals=%X ",
	     m_id, m_nraw, m_nSignals, vectorSize, m_nColumns, hasInitialSep, m_signals );

  // m_signals stores how signals are hidden/shown and caches other
  // information which is expensive to retrieve from enVision
  m_signals = new signalData[m_nSignals];
  for ( nn=0; nn<m_nSignals; nn++)
    {
      m_signals[nn].pin = -1;
      m_signals[nn].name = NULL;
      m_signals[nn].nChars = 0;
      m_signals[nn].hidden = False;
      m_signals[nn].hasSep = False;
      m_signals[nn].busi = -1;
      m_signals[nn].sclen = -1;
      m_signals[nn].bus = NULL;
    }

  int ii = 0;
  int idata_index = 0, icol = 0, iColumns=0, buspins = -1; // incremental counters
  for ( ii = 0; ii < rawsignals; ii++) // convert rawsignals to flattened signals
    {
      if (m_rawsignals[ii].hidden )
	continue; // current signal is hidden so skip to the next one.

      const busData *busy = GetBusi( m_rawsignals[ii].busi );
      if (busy)  buspins = busy->nPins;
      else buspins = -1;

      m_signals[ii].hidden = m_rawsignals[ii].hidden;  // this wont ever happen ...
      m_signals[ii].hasSep = m_rawsignals[ii].hasSep;  // copy separator
      iColumns = GetDisplayVal ( m_rawsignals[ii].sclen, m_rawsignals[ii].busi, buspins, m_rawsignals[ii].dinfo,
				 0, m_rawsignals[ii].hidden, m_rawsignals[ii].nChars ); // get size, no seps, 150906 ratio pins
      m_signals[ii].nChars = iColumns;                 // copy cols
      m_signals[ii].pin = m_rawsignals[ii].pin;        // copy pin
      m_signals[ii].name = strdup( m_rawsignals[ii].name?m_rawsignals[ii].name:"" );
      icol += m_signals[idata_index].hasSep ? 1 : 0;    // update col

      m_signals[ii].busi = m_rawsignals[ii].busi;      // copy bus index
      m_signals[ii].dinfo = m_rawsignals[ii].dinfo;    // copy radix for bus
      m_signals[ii].sclen = m_rawsignals[ii].sclen;    // copy scan chain length

      if ( m_signals[ii].busi > -1 ) // generate dataStartCol correctly... 149475
	{
	  busData *bus = GetBusi( m_signals[ii].busi );
	  if (bus)
	    {
	      bus->signal = idata_index;                                          // use data_index as signal
	      bus->wkspStartCol = icol;                                            // use col value
	      bus->dataStartCol = icol - (hasInitialSep ? 1 : 0);                  // use col value plus sep maybe
	    }
	}
      icol += iColumns;                                                           // update cols
      idata_index++;                                                              // update data_index, could have used sig_index if nothing hidden
    }

   for ( nn=0; nn< m_nSignals; nn++)
    {
       TR_DEBUG10( PATTERN_TOOL, BIT_15, 0,
       "HeaderData::ProcessHeader(4) id=%d, signal[%d] %s p%d, n%d, h%s s%s b%d sl%d di%d",
	      m_id,  nn, m_signals[nn].name ? m_signals[nn].name:"NULL",
	      m_signals[nn].pin,     m_signals[nn].nChars,  m_signals[nn].hidden?"T":"f",
	      m_signals[nn].hasSep?"T":"f",  m_signals[nn].busi, m_signals[nn].sclen, m_signals[nn].dinfo );
    }

  // m_heightInChars caches the result of measuring the length of each
  // header name to find the longest
  if (m_isScanHeader)
    m_heightInChars = m_nSignals > MAX_SCAN_HEADER_HEIGHT ? 1 : m_nSignals;
  else
    {
      int maxRows = 1;
      for (int ii = 0; ii < m_nSignals; ii++)
      {
        maxRows = Max(strlen(EV_NS(m_signals[ii].name)), maxRows );// 81770 01-20-2004 MEM
        if ( m_signals[ii].busi > -1 ) // 156377 check bus names lenght too
        {
            const busData *bush = GetBusi( m_signals[ii].busi );
            if (bush)
            {
                for (int pbx=0; pbx < bush->nPins; pbx++)
                    maxRows = Max(strlen(EV_NS(bush->nNames[pbx].c_str())), maxRows );
            }
        }
      }
      m_heightInChars = maxRows;
    }
  TR_DEBUG1( PATTERN_TOOL, BIT_14, 0,
  "HeaderData::ProcessHeader(5) hgt=%d", m_heightInChars );

  TR_DEBUG3( PATTERN_TOOL, BIT_14, 0,
   "HeaderData::ProcessHeader(6) id=%d m_nColumns=%d, m_fmtErrMap=%X",
	     m_id, m_nColumns, m_fmtErrMap );

  // m_fmtErrMap is used by CheckVectorFormat for returning its result.  Pre-
  // allocating saves it from allocating a new return string for every call

  //disaster handling!!!
  if ( m_nColumns < 0 )
    {
      printf ( "HeaderData::ProcessHeader() m_nColumns = %d, this must be positive\n", m_nColumns );
      m_nColumns = 1;
    }

  m_fmtErrMap = new char[m_nColumns];

  // m_hiddenChars and m_posToPin accelerate per-character access to header
  // information for vector transformation and column conversion by
  // pre-storing conversion information by character, rather than by signal
  if (m_isScanHeader)
    {
      m_hiddenChars = NULL;
      m_visToData = NULL;
      m_posToPin = NULL;
    }
  else
    {
      TR_DEBUG4( PATTERN_TOOL, BIT_14, 0,
       "HeaderData::ProcessHeader(7) id=%d alloc hiddenChars[%d], m_visToData[%d], m_posToPin[%d]",
	      m_id, m_nColumns,m_nColumns, m_nColumns);

      // DebugDump(0);

      int cc = 0;   // m_nColumns must have been computed correctly...
      m_hiddenChars = new char[m_nColumns];
      for ( cc=0; cc<m_nColumns; cc++) m_hiddenChars[cc]=-6;   // init them to trash
      m_visToData = new short[m_nColumns];
      for ( cc=0; cc<m_nColumns; cc++) m_visToData[cc]=-6;
      m_posToPin = new short[m_nColumns];
      for ( cc=0; cc<m_nColumns; cc++) m_posToPin [cc]=-6;
      updatePerCharData();
    }

  SetValidState (true);

  TR_DEBUG1( PATTERN_TOOL, BIT_14, 0,
	     "HeaderData::ProcessHeader(8) id=%d end", m_id );

  // DebugDump(5);
}


int HeaderData::isScanSignal( int signal )  ///< VG UDIG is the signal a scan pin?
{
  if ( signal >= 0 && signal < m_nSignals ) // were ok on the range
    {
      if ( m_signals[signal].sclen > 0 ) return true;
    }
  return false;
}


/** HideRange(), Mark a signal range in the header as hidden */
void HeaderData::HideRange(int fromSignal, int toSignal)
{
  if (fromSignal < 0)
    return;
  for (int i=fromSignal; i<toSignal && i<m_nSignals; i++)
    m_signals[i].hidden = True;
  updatePerCharData();
}

/**  ShowRange(), Mark a signal range in the header as shown */
void HeaderData::ShowRange (int fromSignal, int toSignal)
{
  if (fromSignal < 0)
    return;
  for (int i=fromSignal; i<toSignal && i<m_nSignals; i++)
    m_signals[i].hidden = False;
  updatePerCharData();
}


// support for udig features
/** Sets the name from the SignalHeader with a std string */
void HeaderData::SetName ( const std::string &name )
{
  m_name = name;
}

/** returns the name of the header */
const char *HeaderData::GetName()
{
  return m_name.c_str();
}

/** adds a dsprefname to the header, and computes the max height  */
void HeaderData::AddDspRefName ( const char *name )
{
  HeaderDataArray *hda = GetParent(); // 149542
  if ( hda )
    hda->AddDspRefName(name);
}

/** returns dspref name at index  */
const char *HeaderData::GetDspRefName( int indx )
{
  HeaderDataArray *hda = GetParent();
  if ( hda )
    return hda->GetDspRefName(indx);
  return NULL;
}

/** adds a syncref to the header, and computes the max height */
void HeaderData::AddSyncRefName ( const char *name )
{
  HeaderDataArray *hda = GetParent();
  if ( hda )
    hda->AddSyncRefName ( name );
}

/** returns syncref name at index */
const char *HeaderData::GetSyncRefName( int indx )
{
  HeaderDataArray *hda = GetParent();
  if ( hda )
    return hda->GetSyncRefName( indx );
  return NULL;
}

/** return number of dspref names */
int HeaderData::NDspRefNames() const
{
  const HeaderDataArray *hda = GetParent();
  if ( hda )
    return hda->NDspRefNames();
  return 0;
}

/** return height (strlen) of dspref names */
int HeaderData::DspRefHeight() const
{
  const HeaderDataArray *hda = GetParent();
  if ( hda )
    return hda->DspRefHeight();
  return 0;
}

/** return number of syncref names */
int HeaderData::NSyncRefNames() const
{
  const HeaderDataArray *hda = GetParent();
  if ( hda )
    return hda->NSyncRefNames();
  return 0;
}

/**  return height (strlen) of syncref names */
int HeaderData::SyncRefHeight() const
{
  const HeaderDataArray *hda = GetParent();
  if ( hda )
    return hda->SyncRefHeight();
  return 0;
}

/** returns the total height of vector, dspref and syncref names */
int HeaderData::MaxHeightInChars() const
{
  int h1 = SyncRefHeight();
  if ( DspRefHeight() > h1) h1 = DspRefHeight();
  if ( m_heightInChars > h1 ) h1 = m_heightInChars;
  return h1;
}


/** Return the current radix (toRadix) of a signal in the header, or 0 if
 the signal is not a bus */
int HeaderData::SignalRadix(int signal) const
{
  if (signal >= m_nSignals || signal < 0)
    return 0;

  const busData *bus = GetBusi( m_signals[signal].busi );

  TR_DEBUG3( PATTERN_TOOL, BIT_14, 0, "HeaderData:: SignalRadix(%d) bus=%d, dpyinfo=%d", signal, m_signals[signal].busi, m_signals[signal].dinfo );   //bus? bus->displayinfo:-1 );
  if (bus)
    return m_signals[signal].dinfo;   // bus->displayinfo;  // now returns 1,2 or 16
  else return 0;
  //  return m_signals[signal].bus == NULL ? 0 : m_signals[signal].bus->toRadix;
}

int HeaderData::SignalRatio ( int signal ) const // 150906 the ratio for the bus
{
  if (signal >= m_nSignals || signal < 0)  return 1; // not in signal range
  if  ( m_signals[signal].busi < 0 ) return m_signals[signal].nChars;  // signal is not bus, return signal ratio
  const busData *bus = GetBusi(m_signals[signal].busi ); // get on the bus
  if (bus == NULL) return 1; // get off the bus
  return bus->pinratio;  // get the goods.
}

int HeaderData::BusSignalPins ( int signal ) const // 150906 number of pins in a bus
{
  if (signal >= m_nSignals || signal < 0)  return 0; // not in signal range
  if  ( m_signals[signal].busi < 0 ) return 0;  // signal is not bus
  const busData *bus = GetBusi(m_signals[signal].busi ); // get on the bus
  if (bus == NULL) return 0; // get off the bus
  return bus->nPins;  // get the goods.
}

/** Return the name of a signal within a bus in the header, or 0 if
    "signal" is not a bus, or "index" or "signal" is out of range.
*/
const char *HeaderData::BusSignalName(int signal, int index) const
{
  if (signal >= m_nSignals || signal < 0)
    return NULL;

  if  ( m_signals[signal].busi < 0 ) return NULL;

  //  busData *bus = m_signals[signal].bus;   //depricated, use busi
  const busData *bus = GetBusi(m_signals[signal].busi );

  if (bus == NULL)
    return NULL;
  if (index >= bus->nPins)  // fix incremental crash for ratio work
    return NULL;
  return bus->nNames[index].c_str();
}


/** Return the number of hex, octal, or binary digits needed to represent
    a binary value with nPins bits.  A radix of 1 means "AsName" which is
    binary. UDIG radix : 1,65=ascii, 2,66=binary, 16,80=hex
    Fixed right in 150199, 150906 added ratio suppor*/
static int digitsRequired(int nPins, int radix, int ratio )
{
  // note: 64 is the separator value that gets ANDed with the radix value...
  if (  radix == 1 || radix == 65 )  //ascii
    return nPins * ratio;
  else if ( radix == 2 || radix == 66 )  // binary
    return (nPins * ratio) + 1;
  //we dont support octal anymore in udig.  if (radix == 8)  return (nPins - 1) / 3 + 1;
  else
    return  ((((nPins * ratio) - 1) / 4) + 1 ) +1 ;  // hex
}

/* Return the number of alias characters needed to represent a given number
   of signals as a bus.  A radix of 1 means "AsName" which is binary, without
   the leading alias character. 150906 added ratio support */
static inline int aliasCharsRequired(int nPins, int radix, int ratio )
{
  return digitsRequired(nPins, radix, ratio);
}

/** Read nChars hex/binary/octal digits.  Input must be ERROR FREE and
    fit in a short.  "alias1" is required only for reading alias characters
    in radix == 1 (asName mode). */
static inline short readDigitChars(const char *string, int nChars, int radix,
                                   char alias1)
{
  int value = 0;
  if (radix == 1)
    {
      for (int i=0; i<nChars; i++)
	if (string[i] == alias1)
	  value += 1 << (nChars - i - 1);
    }
  else if (radix == 2)
    {
      for (int i=0; i<nChars; i++)
	if (string[i] == '1')
	  value += 1 << (nChars - i - 1);
    }
  else if (radix == 8)
    {
      for (int i=0; i<nChars; i++)
	value += (string[i] - '0') << ((nChars - i - 1) * 3);
    }
  else   // radix == 16
    {
      for (int i=0; i<nChars; i++)
        {
	  char c = string[i];
	  int offset = (nChars - i - 1) * 4;
	  if (c >= 'a' && c <= 'f')
	    value += (c - 'a' + 10) << offset;
	  else if (c >= 'A' && c <= 'F')
	    value += (c - 'A' + 10) << offset;
	  else
	    value += (c - '0') << offset;
        }
    }
  return value;
}

/** Write nChars hex/binary/octal digits.  "alias0" and "alias1" are only used
    in radix == 1 (asName) mode for writing alias characters instead of 0s and 1s */
static inline void writeDigitChars(char *string, int nChars, short value,
                                   int radix, char alias0, char alias1)
{
  static const char *hexChars = "0123456789abcdef";
  if (radix == 1)
    for (int i=0; i<nChars; i++)
      string[i] = ((value >> (nChars-i-1)) & 1) ? alias1 : alias0;
  else if (radix == 2)
    for (int i=0; i<nChars; i++)
      string[i] = ((value >> (nChars-i-1)) & 1) ? '1' : '0';
  else if (radix == 8)
    for (int i=0; i<nChars; i++)
      string[i] = ((value >> ((nChars - i - 1) * 3)) & 07) + '0';
  else // radix == 16
    for (int i=0; i<nChars; i++)
      string[i] = hexChars[((value >> ((nChars - i - 1) * 4)) & 0xf)];
}

/** Return the number of signals in the header, with the side effect of
    initializing a header search */
int HeaderData::NSignalsInHeader() const
{
  return m_nSignals;
}

/** Return the number of columns of alias data visible after pattern tool
    signal hiding has been applied to header */
int HeaderData::NVisibleColumns() const
{
  return m_nVisCols;
}

/** Return the number of columns of alias data before pattern tool
    signal hiding has been applied to header
*/
int HeaderData::NDataColumns() const
{
  return m_nColumns;
}

/** Return the length of the longest scan chain in the header (exclusive of
    separating semicolon)
    @warning [PORT] References EVO_SignalHeader */
int HeaderData::ScanChainsMaxLength() const
{
  if (!m_isScanHeader)
    return 0;
  int maxChars = 0;
  /// @todo if static data, try to refactor and move into signalData struct

  // should be the same information, maybe
  for (int ss=0; ss<m_nSignals; ss++)
    {
      if ( m_signals[ss].sclen > 0 )   //IsScanPinI(s))
	{
	  maxChars = Max(maxChars, m_signals[ss].sclen  );
	}
    }

  return maxChars;
}

/** Returns (statically allocated) name of signal in a signal header */
const char *HeaderData::SignalName(int signal) const
{
  if (signal >= m_nSignals || signal < 0 || m_signals == NULL)
    return "";
  return m_signals[signal].name;
}

/** Returns the number of visible (after signal hiding) columns in a
    header signal */
int HeaderData::NVisColumnsInSignal(int signal) const
{
  if (signal >= m_nSignals || signal < 0 || m_signals == NULL)
    return 0;
  if (m_signals[signal].hidden)
    return 0;
  return NDataColumnsInSignal(signal);
}

/** Return the number of columns of vector data occupied by a signal
    in the header */
int HeaderData::NDataColumnsInSignal(int signal) const
{
  if (signal >= m_nSignals || signal < 0 || m_signals == NULL )
    return 0;

  const busData *bus = GetBusi( m_signals[signal].busi );

  if (bus == NULL)
   return  m_signals[signal].nChars;
  else
    return aliasCharsRequired(bus->nPins, bus->displayinfo, bus->pinratio );
}

/** returns true if the signal number is a bus. */
int HeaderData::SignalIsBus(int signal) const
{
  if (signal >= m_nSignals || signal < 0 || m_signals == NULL )
    return FALSE;

  return m_signals[signal].busi != -1;
  // return m_signals[signal].bus != NULL;
}

/** Return True if the signal should be separated from the previous signal
 by a space.  Applies to display (visible) data only. */
int HeaderData::SignalDisplaysSeparator(int signal) const
{
  // Return same as ContainsSeparator, but removes separator from first
  // signal, ignores separators on hidden signals, and manufactures a
  // separator if a hidden signal precede the signal or if it's the last
  // signal and is hidden
  if (signal >= m_nSignals || signal < 0 || m_signals == NULL )
    return FALSE;
  if (signal == 0)
    return FALSE;
  if (m_signals[signal].hidden)
    return signal == m_nSignals - 1;
  else
    return m_signals[signal].hasSep || m_signals[signal-1].hidden;
}

/** Return True if the signal is separated from the previous signal in
    vectors retrieved via GetFieldString (as stored in the modified
    data buffer or transformed via ConvertWkspVector). */
int HeaderData::SignalStoredWithSeparator(int signal) const
{
  // Same as ContainsSeparator, but removes separator from first signal
  if (signal >= m_nSignals || signal < 0 || m_signals == NULL)
    return FALSE;
  return signal != 0 && m_signals[signal].hasSep;
}

/** Translate a column position in the header to a signal number.
    columnIsSeparator returns whether the column falls on a separator
    character */
int HeaderData::dataColumnToSignal(int column, int *columnIsSeparator) const
{
  int col = 0;
  for (int s=0; s<m_nSignals; s++)
    {
      if (SignalStoredWithSeparator(s))
	{
	  if (col == column)
	    {
	      *columnIsSeparator = True;
	      return s;
	    }
	  col++;
	}
      int nColumns = NDataColumnsInSignal(s);
      if (nColumns != 0)
	{
	  if (column >= col && column < col + nColumns)
	    {
	      *columnIsSeparator = False;
	      return s;
	    }
	  col += nColumns;
	}
    }
  *columnIsSeparator = False;
  return m_nSignals;
}

/** Translate a signal number in the header to its starting
    column position. */
int HeaderData::SignalToDataColumn(int signal) const
{
  int col = 0;
  for (int ss=0; ss<m_nSignals; ss++)
    {
      if (SignalStoredWithSeparator(ss))
	col++;
      if (ss == signal)
	return col;
      col += NDataColumnsInSignal(ss);
    }
  return col;
}

/** Translate a signal number in the header to a pin
    @warning [PORT] References EVO_SignalHeader */
int HeaderData::SignalToPin(int signal) const
{
  /// @todo if static data, try to refactor and move into signalData struct
  // should be the same thing ... maybe
  return m_signals[signal].pin;
}

/** Translate a range of column positions in the header to a signal numbers.
    Ranges are exclusive of last column or signal. */
void HeaderData::DataColumnsToSignals(int startCol, int endCol,
				      int *startSignal, int *endSignal) const
{
  // Ranges in the patterntool are exclusive of the last value, but since
  // signals may encompass several columns, the inclusive endCol value is
  // used here to obtain an inclusive endSignal value which is incremented
  // when the calculations are complete.
  int startColIsSep = 0, endColIsSep = 0;
  *startSignal = dataColumnToSignal(startCol, &startColIsSep);
  *endSignal = dataColumnToSignal(endCol-1, &endColIsSep);
  if (!endColIsSep)
    (*endSignal)++;
}

/** Return True if a (data) column is visible with the current set of hidden
    signals */
int HeaderData::ColumnIsVisible(int column) const
{
  if (column < 0 || column >= m_nColumns || m_isScanHeader)  // 115263 08/16/2007 MEM
    return True;
  return m_hiddenChars[column] == COPY_CHAR;
}


/** Return the pgid of a header column quickly from cached information
    Busses, separators, and columns beyond the header are returned as:
    IS_BUS, IS_SEP, and NOT_IN_HEADER as defined in the columnTypes enum */
int HeaderData::DataColumnToPin(int column) const
{
  if (column < 0 || column >= m_nColumns|| m_posToPin == NULL) // 81338 01-13-04 MEM // 115263 08/16/2007 MEM
    return NOT_IN_HEADER;
  return m_posToPin[column];
}

/** Return True if a (data) column is a separator */
int HeaderData::ColumnIsSeparator(int column) const
{
  if (m_isScanHeader || m_posToPin == NULL) // 81338 01-13-04 MEM
    return FALSE;
  if (column < 0 || column >= m_nColumns)  // 115263 08/16/2007 MEM
    return FALSE;
  return m_posToPin[column] == IS_SEP;
}

/** updatePerCharData() Fill the internal hiddenChars and posToPin
    arrays from header information and the current set of hidden signals
    in the hiddenSignals array. Both arrays are used for accelerating
    per-character data access when translating vector data, or looking
    up color/alias information. */
void HeaderData::updatePerCharData()
{
  if (
      /// @todo we wont have a EVP_NULL_HEADER_ID, but some check may be appropiate
       m_isScanHeader)
    return;
  int column = 0, nn=0;
  TR_DEBUG2( PATTERN_TOOL, BIT_14, 0, "HeaderData::updatePerCharData(1) id=%d, ppt=%X", m_id, m_posToPin);
  for (int nn=0; nn<m_nSignals; nn++)
    {
      int hasSep = SignalStoredWithSeparator(nn);
      int sigColumns = NDataColumnsInSignal(nn) + (hasSep ? 1 : 0);
      int hidden = m_signals[nn].hidden;
      // pin pgid is under the name: ws_index
      int pin = m_signals[nn].busi != -1 ? IS_BUS : m_signals[nn].pin;

      TR_DEBUG6( PATTERN_TOOL, BIT_14, 0, "updatePerCharData() signal[%d] %4s pin=%2d, sep=%d, cols=%d, hid=%d", nn, m_signals[nn].name, pin, hasSep, sigColumns, hidden );

      int ii=0;
      for ( ii=0; ii<sigColumns && m_posToPin; ii++) // 81338 01-13-04 MEM
	m_posToPin[column+ii] = ii==0 && hasSep ? IS_SEP : pin;
      if (!hasSep && !hidden && nn != 0 && m_signals[nn-1].hidden)
	m_hiddenChars[column-1] = INSERT_SEP;
      for (ii=0; ii<sigColumns; ii++)
	m_hiddenChars[column++] = hidden ? HIDE_CHAR : COPY_CHAR;

      //( "updatePerCharData() signal[%d] %4s pin=%2d, sep=%d, cols=%d, hid=%d \n", nn, m_signals[nn].name, pin, hasSep, sigColumns, hidden );

    }

  if (m_signals[m_nSignals-1].hidden)
    m_hiddenChars[column-1] = INSERT_SEP;

  column = 0;
  for (nn=0; nn <m_nColumns; nn++)
    {
      if (m_hiddenChars[nn] == COPY_CHAR || m_hiddenChars[nn] == INSERT_SEP)
	  m_visToData[column++] = nn;
    }

  m_nVisCols = column;

  TR_DEBUG4( PATTERN_TOOL, BIT_14, 0,
    "HeaderData::updatePerCharData(%d) m_nSignals=%d, m_nColumns=%d, m_nVisCols=%d",
	    (int)m_id, m_nSignals, m_nColumns, m_nVisCols );
}

/** Translate vector data as stored in the modified data buffer or as
    returned by GetVectorData and translated by ConvertWkspVector, applying
    hidden signals. */
void HeaderData::HideVectorChars(char *vectorString) const
{
  // Apply hidden signals, remove leading separator which some
  // patterns have
  char *outPtr = vectorString;
  char *inPtr = vectorString;
  for (int i=0; i < m_nColumns && *inPtr != '\0'; i++)
    {
      if (m_hiddenChars[i] == COPY_CHAR)
	*outPtr++ = *inPtr;
      else if (m_hiddenChars[i] == INSERT_SEP)
	*outPtr++ = ' ';
      inPtr++;
    }

  // Copy remainder of string
  while (*inPtr != '\0')
    *outPtr++ = *inPtr++;
  *outPtr = '\0';
}

/** Translate a column position from what gets displayed after hidden columns
    are applied to the signal column that's stored in the data. */
int HeaderData::VisColToDataCol(int visColumn) const
{
  if (m_isScanHeader)
    return visColumn;

  return visColumn < m_nVisCols ?
    m_visToData[visColumn] :
    m_nColumns + visColumn - m_nVisCols;

#if 0
  int ii=0, col = 0;
  for (ii=0; ii < m_nColumns; ii++)
    {
      if (col == visColumn)
	return ii;
      if (m_hiddenChars[i] == COPY_CHAR || m_hiddenChars[i] == INSERT_SEP)
	col++;
    }
  return ii + visColumn - col;
#endif
}

/** Translate a column position from the stored data to what's displayed. */
int HeaderData::DataColToVisCol(int dataColumn) const
{
  if (m_isScanHeader)
    return dataColumn;
  int col = 0;
  int i=0;
  for ( i=0; i < dataColumn && i < m_nColumns; i++)
    if (m_hiddenChars[i] == COPY_CHAR || m_hiddenChars[i] == INSERT_SEP)
      col++;
  return i < m_nColumns ? col : dataColumn - (m_nColumns - col);
}

/** Return the colorID for a given alias character on a given pin.  The color is
    defined in the default waveform table applicable to the particular vector.
    The default waveform table is not necessarily the pattern group's default
    waveform table, because alternative default waveform tables with the name:
    wfref__patgroup may also be used.  Use patData->WFRefToWFTable to look up
    the appropriate table for the vector.
    @warning [PORT] References (uses) EVO_WFTable */
char AliasColor(int pin, char aliasChar, void *wfTable)
{
  return 0;
}



///  ui un/packing of headerdata
HeaderData::HeaderData( HeaderHandle handle, const char *name, int sigs, int bus, int iscan )
  : m_id(handle), // handle of the sh
    m_parent(NULL), // header data parent
    m_name(name?name:"unnamed"), // signal header name
    m_nColumns(sigs), // number of columns (in vector area or fields)
    m_nSignals(sigs), // number of signals
    m_nBusses(bus), // number of busses
    m_nVisCols(sigs), // number of visible columns (in vector area?)
    m_heightInChars(6), // height in chars (in vector area?)
    m_isScanHeader(iscan), // is it a scan header?
    m_hiddenChars(NULL), // array with tokens for hidden columns
    m_visToData(NULL), // visible to data lookup
    m_posToPin(NULL), // position to pin lookup
    m_fmtErrMap(NULL), // a vector area wide error reporter
    m_signals(NULL), //array of signal definitions
    m_busses(NULL), // array of bus definitions
    m_rawsignals(NULL), //array of raw signals
    m_nraw(sigs),       // number of raw signals
    m_isvalid(0)        // state var to say if a header is fully loaded and ready for use
{
  // build sigs, bus arrays
  TR_DEBUG5 ( PATTERN_TOOL, BIT_14, 0, "HeaderData::HeaderData(%d,%s,%d,%d,%d) %X  CTOR",
	      (int)m_id, m_name.c_str(), sigs, bus, iscan  );
   // m_signals stores how signals are hidden/shown and caches other
  // information which is expensive to retrieve from enVision
  int nn=0;

  if (m_nSignals > 0) // init signalData structs
    {
      m_rawsignals = new signalData[m_nraw];
      for ( nn=0; nn<m_nSignals; nn++)
	{
	  m_rawsignals[nn].pin = -1;
	  m_rawsignals[nn].name = NULL;
	  m_rawsignals[nn].nChars = 0;
	  m_rawsignals[nn].hidden = False;
	  m_rawsignals[nn].hasSep = False;
	  m_rawsignals[nn].busi = -1;
	  m_rawsignals[nn].sclen = -1;
	  m_rawsignals[nn].bus = NULL;
	  m_rawsignals[nn].dinfo = 0;
	}
    }

  if (m_nBusses > 0) // init busData structs
    {
      m_busses = new busData[m_nBusses];
      for ( nn=0; nn<m_nBusses; nn++)
	{
	  m_busses[nn].signal = -1;
	  m_busses[nn].wkspStartCol = -1;
	  m_busses[nn].dataStartCol = -1;
	  m_busses[nn].fromRadix = 0;
	  m_busses[nn].toRadix = 0;
	  m_busses[nn].pins = NULL;
	  m_busses[nn].nPins = 0;
	  m_busses[nn].vPins.clear();
	  m_busses[nn].nNames.clear();
	  m_busses[nn].displayinfo = 1; //149475 display information ascii=1
	  m_busses[nn].pinratio = 1; // 150906 default ratio=1
	}
    }

}


busData *HeaderData::GetBusi ( int indx ) // return bus by index number or NULL;
{
  //  ( "busData *HeaderData::GetBusi (%d) %d busses %X\n", indx, m_nBusses, m_busses );
  if ( indx >= 0 && indx < m_nBusses && m_busses )
    return &m_busses[indx];
  return NULL;
}

const busData *HeaderData::GetBusi ( int indx ) const // return bus by index number or NULL;
{
  //  ( "const busData *HeaderData::GetBusi (%d) %d busses %X\n", indx, m_nBusses, m_busses );
  if ( indx >= 0 && indx < m_nBusses && m_busses )
    return &m_busses[indx];
  return NULL;
}


void HeaderData::SetValidState( int isval )
{
  m_isvalid = isval; // state var to say if a header is fully loaded and ready for use
}

int HeaderData::GetValid() const
{
  return m_isvalid;
}

void HeaderData::HeaderSignal ( int indx, int pid, const char *name, int nch, int hid, int sep, int bus, int scan, int dinfo )
{
  if ( m_rawsignals && indx >= 0 && indx < m_nraw )
    {
      TR_DEBUG9 ( PATTERN_TOOL, BIT_14, 0,
		  "HeaderData::HeaderSignal( [%d], pin%d, `%s`, chars%d, hid%d, sep%d, bus%d, scan%d di%d )",
		  indx, pid,name, nch, hid, sep, bus, scan, dinfo );

      m_rawsignals[indx].pin = pid;
      m_rawsignals[indx].name = strdup(name);
      m_rawsignals[indx].nChars = nch;
      m_rawsignals[indx].hidden = hid;
      m_rawsignals[indx].hasSep = sep;
      m_rawsignals[indx].busi = bus;
      m_rawsignals[indx].sclen = scan;
      m_rawsignals[indx].bus = NULL;
      m_rawsignals[indx].dinfo = dinfo;
    }
}

void HeaderData::Headerbus ( int indx, int sig, int wsc, int dsc, int frad, int trad, int dinfo, const std::vector<int> &pins, const std::vector<std::string> &names )
{
  if ( m_busses && indx >= 0 && indx < m_nBusses )
    {
      TR_DEBUG7 ( PATTERN_TOOL, BIT_14, 0,
		  "HeaderData::Headerbus ( %d,%d, %d, %d,%d, %d, %d ...  )",
		  indx,  sig,  wsc, dsc, frad, trad, dinfo );
      m_busses[indx].signal = sig;
      m_busses[indx].wkspStartCol = wsc;
      m_busses[indx].dataStartCol = dsc;
      m_busses[indx].fromRadix = dinfo; //  frad;
      m_busses[indx].toRadix = dinfo;   //   trad;
      m_busses[indx].pins = NULL;
      m_busses[indx].vPins = pins;
      m_busses[indx].nNames = names;  // 149475
      m_busses[indx].nPins = pins.size();
      m_busses[indx].displayinfo = dinfo; // 149475
    }
}

// calc signal chars, formerly a method in the header object,
// for use in ProcessHeader 149475
// 150906 ratio pins header display, they can defined multiple aliases characters per pin.
int HeaderData::GetDisplayVal ( int scani, int busi, int busp, int busr, int sepi, int hidi, int ratio )
{
  int sepval = 0;
  if ( sepi > 0 ) sepval = 1;

  if (busi < 0 && scani < 0 ) // its not a bus or scan signal, it had better be a pin.
    {
      if (hidi) return 0;
      return (1 * ratio) + sepval;  // 150906 ratio pins will be > 1, all others will be 1.
    }
  else if ( busi > -1 ) // a bus signal
    {
      if (hidi) return 0;

      int size = 1;
      int pins_per_char = 4, num_pins = busp;

      switch ( busr ) // radix options will either be 1,2,16 or 1,66,80, handle either
	{
	case 1:  // sig ascii, raw names
	  size = size * (num_pins * ratio);  // 1:1 chars, 150906 except with ratio
	  break;
	case 2:  // sig binary
	case 66: // raw binary
	  size = size * num_pins;  // 1:1 chars
	  size ++;                 // add stupid prepend char
	  break;
	case 16: // sig hex
	case 80: // raw hex
	  int hex_size = (num_pins-1) / pins_per_char + 1;
	  size += hex_size;
	  break;
	}
      return size + sepval;
    }
  else if ( scani > -1 ) // a scan signal, make a wide header
    {
      return scani + 1;
    }
  return 0;
}

