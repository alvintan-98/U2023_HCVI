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
// Pattern tool interface to EnVision signal header object, and storage for
// local signal-header-related and per-pin data (see headerData.cxx file for
// descriptions of functions and data presented here)
//

#ifndef _headerData_hxx_
#define _headerData_hxx_

#include <cajun_json.h>


class HeaderDataArray;

typedef int HeaderHandle; ///< make the header handles be an int.
#define NULL_HEADER_HANDLE -1  ///< EVP_NULL_HEADER_ID surrogate

#define DOMAIN_ZERO 0  // 149542 HELP - hardcode for domain[0] until we see multiple domains and fixes will need to be made


/// Maximum allowed length of the displayed representation of a vector.  Used
/// only for temporary stack allocation, so it can be conservatively large.
const int MAX_VECTOR_STRING_LENGTH = 2048;

/// Headers for serial scan data will show all scan pins until this threshold
/// is reached, after which, they will only show the number of pins, and
/// the name of the pin containing the cursor
const int MAX_SCAN_HEADER_HEIGHT = 8;

struct busData /// busData is a struct that defines the attributes of a SH bus.
{
  int signal;         ///< signal number?
  int wkspStartCol;   ///< workspace start column?
  int dataStartCol;   ///< data start column ?
  int nPins;          ///< number of pins in the bus
  int *pins;          ///< array of pins in the bus DEPRICATED, use vPins
  int fromRadix;      ///< no idea ...
  int toRadix;        ///< radix its going to be?
  int displayinfo;    ///< display information (ascii=1,binary=2,hex=16) for header spacing, 149475
  int pinratio;       ///< 150906 ratio per pin for width calculations
  std::vector<int>vPins; ///< vector of pgids in the bus
  std::vector<std::string>nNames; ///< vector of pinnames in the bus 149475
};


// we (VG) are going to extend the signal metaphor to cover
// dsprefs and syncrefs too.
struct signalData /// signalData is a struct that defines the attributes of a SH signal
{
  char hidden;   ///< is the signal hidden
  char hasSep;   ///< is there a separator (space) after the signal
  short nChars;  ///< number of chars to display (note: a sep adds 1 to this value)
  char *name;    ///< given name for the signal
  busData *bus;  ///< if the signal is a bus, stick the definition here  DEPRICATED, use busi
  int pin;       ///< the pgid of the pin? no it is from sh->GetWSIndex()
  int sclen;     ///< scan chain length
  int busi;      ///< change this to a bus handle
  int dinfo;     ///< display info radix 149475
};


///columnTypes is an enum for definitions of Busses, separators,
// and columns beyond the header. May be found in m_posToPin array.
enum columnTypes
{
  IS_BUS = -1,         ///< bus column
  IS_SEP = -2,         ///< separator column
  NOT_IN_HEADER = -3   ///< not in header
};

class HeaderData /// The patternTools signal header surrogate
{
private:
  HeaderHandle m_id;   ///< See initialize method for member documentation
  HeaderDataArray *m_parent;  ///< parent HeaderDataArray pointer
  std::string m_name;  ///< name of the signal header **new service
  int m_nColumns;      ///< number of columns in vector area
  int m_nSignals;      ///< number of signals
  int m_nBusses;       ///< number of busses
  int m_nVisCols;      ///< number of visible columns in vector area
  int m_heightInChars; ///< height in chars (in vector area?)
  int m_isScanHeader;  ///< is it a scan header?

  // m_hiddenChars and m_posToPin accelerate per-character access to header
  // information for vector transformation and column conversion by
  // pre-storing conversion information by character, rather than by signal
  // (also m_visToData, these arrays are dimensioned with m_nColumns )
  char  *m_hiddenChars; ///< array with tokens for hidden columns [m_nColumns max]
  short *m_visToData;   ///< visible to data lookup [m_nColumns max]
  short *m_posToPin;    ///< position to pin lookup [m_nColumns max]

  // m_fmtErrMap is used by CheckVectorFormat for returning its result.  Pre-
  // allocating saves it from allocating a new return string for every call
  char *m_fmtErrMap;     ///< a vector area wide error reporter [m_nColumns max]
  signalData *m_signals; ///< array of signal definitions [m_nSignals max]
  busData *m_busses;     ///< array of bus definitions [dynamic max]

  signalData *m_rawsignals; ///< array of raw signal definitions from load
  int m_nraw;               ///< number of raw signals
  int m_isvalid;            ///< state var to say if a header is fully loaded and ready for use

  void updatePerCharData(); ///< has shared mem
  int dataColumnToSignal(int column, int *columnIsSeparator) const;
  void SetValidState( int );

public:

  HeaderData();
  HeaderData(HeaderHandle id, HeaderDataArray *parent);
  ~HeaderData();
  void SetParent ( HeaderDataArray *parent);  // to access global syncrefs and dsprefs 149542
  HeaderDataArray* GetParent(); // 149542
  const HeaderDataArray* GetParent() const; // 149542

  // gui un/packing of headerdata
  HeaderData( HeaderHandle, const char *, int sigs, int bus, int isscan ); ///< new ctor
  void HeaderSignal ( int indx, int pid, const char *name, int nch, int hid, int sep, int bus=0, int scan=0, int dinfo=0 );
  void Headerbus ( int indx, int sig, int wsc, int dsc, int frad, int trad, int dinfo, const std::vector<int> &pins,  const std::vector<std::string> &names );  // 149475
  void Clear( int dspsync = false ); // clear out an existing header

  // no arg methods
  inline HeaderHandle GetID() const {return m_id;} ///< returns the SH id handle
  inline int IsScanHeader() const { return m_isScanHeader; } ///< Returns true if the header supports scan
  int NVisibleColumns() const;  ///< returns m_nVisCols
  int NDataColumns() const;  ///< returns m_nColumns
  int NSignalsInHeader() const;  ///< returns m_nSignals
  int NDspRefNames() const;  ///< number of dspref names
  int NSyncRefNames() const;  ///< number of syncref names
  int MaxHeightInChars() const;  ///< max height of vector, dsp, sync areas
  int DspRefHeight() const;  ///< height of dsp area
  int SyncRefHeight() const;  ///< height of sync area
  int ScanChainsMaxLength() const;  ///< Return the length of the longest scan chain in the header

  // methods indexed by signal index
  int SignalToDataColumn(int signal) const;  ///< Translate signal number to starting column position.
   int SignalRadix(int signal) const;  ///< get current radix (toRadix) of a signal, 0 if not a bus
  int SignalDisplaysSeparator(int signal) const;  ///< True if visible signal should be separated from prev.
  int SignalStoredWithSeparator(int signal) const;  ///< True if signal is separated from the prev. signal
  void HideRange(int fromSignal, int toSignal);  ///< Mark a signal range in the header as hidden
  void ShowRange(int fromSignal, int toSignal);  ///< Mark a signal range in the header as shown
  const char *SignalName(int signal ) const;  ///< get name of signal
  int NVisColumnsInSignal(int signal ) const;  ///< Returns num of visible columns, after signal hiding
  int SignalIsBus(int signal ) const;  ///< true if signal number is a bus.
  const char *BusSignalName(int signal, int index) const;  ///< Return (pin)name of a signal within a bus
  int NDataColumnsInSignal(int signal) const;  ///< @todo this will need help, computed by #pins+radix
  int SignalToPin(int signal) const;           ///< @todo defeatured, may want GetWSIndex()
  int isScanSignal( int signal ); ///< VG UDIG is the signal a scan pin?
  // methods indexed by ...
  int VisColToDataCol(int visColumn) const;  ///< get col position after hidden is applied
  int DataColToVisCol(int dataColumn) const;  ///< get col position from the stored data to what's displayed.
  int ColumnIsVisible(int column) const; // True if (data) col is visible (m_hiddenChars)
  int DataColumnToPin(int column) const;  ///< Return the pgid of a column quickly (m_posToPin)
  int ColumnIsSeparator(int column) const; // Return true if column is a separator (m_posToPin)

  void DataColumnsToSignals(int startCol, int endCol, int *startSignal, int *endSignal) const;
  void HideVectorChars(char *vectorString) const; //Tx vector data as stored in the modified data buffer...

  // support for udig features
  void ProcessHeader(); ///< process header from data transfer
  void ProcessSignals( int nsig, int nbus ); ///< refill rawsignals, busses


  void SetName ( const std::string &name ); ///< set the name of the SH surrogate
  const char *GetName();  ///< returns the name of the SH surrogate
  void AddDspRefName  ( const char *name ); ///< adds the name of the dspref
  const char *GetDspRefName( int );  ///< return a name of a dspref
  void AddSyncRefName  ( const char *name ); ///< adds the name of the syncref
  const char *GetSyncRefName( int ); ///< return a name of a syncref

  int GetValid() const;

  busData *GetBusi ( int ); // return bus by index number or NULL;
  const busData *GetBusi ( int ) const; // return bus by index number or NULL;
  int GetDisplayVal ( int scani, int busi, int busp, int busr, int sepi, int hidi, int ratio );  // calc signal chars, without header object, 150906 ratio support
  int SignalRatio ( int signal ) const; // 150906 the ratio for the signals, bus
  int BusSignalPins ( int signal ) const; // 150906 the number of pins in a bus


};

/// new class to contain HeaderData, just a
/// simple vector... replaces HeaderDataList
class HeaderDataArray
{
private:
  std::vector <HeaderData *>m_data;
  HeaderHandle m_default;
  int m_dsprefs;   ///< number of dsprefs signals **new service
  int m_dspHeight; ///< height of dsp area in chars **new service
  std::vector <signalData> m_dspsignals; ///< definitions of the dsp refs **new service
  int m_syncrefs;   ///< number of syncrefs
  int m_syncHeight; ///< height of dsp area in chars
  std::vector <signalData> m_syncsignals; ///< definitions of the sync refs **new service

public:
  HeaderDataArray();
  ~HeaderDataArray();
  void Clear();  // removes exerything
  void AddHeader(HeaderData *);  // stuff in a HeaderData
  HeaderData *GetHeader(HeaderHandle id) const; // retrive by handle
  HeaderData *GetHeaderByName(const char*) const;  //retrieve by name
  HeaderData *GetHeaderByIndex(int) const;  //retrieve by index
  int NumHeaders() const;  // how many in the array

  void SetDefaultId ( HeaderHandle ); // set the default header id
  HeaderHandle GetDefaultId () const; // get the default header id
  void DebugDump ( int level = 0 );  // dump state of object, level 0 = summary, higher numbers show more details

  int NDspRefNames() const;  ///< number of dspref names
  int NSyncRefNames() const;  ///< number of syncref names
  int DspRefHeight() const;  ///< height of dsp area
  int SyncRefHeight() const;  ///< height of sync area
  void AddDspRefName  ( const char *name ); ///< adds the name of the dspref
  const char *GetDspRefName( int );  ///< return a name of a dspref
  void AddSyncRefName  ( const char *name ); ///< adds the name of the syncref
  const char *GetSyncRefName( int ); ///< return a name of a syncref
  void ClearSync();  // 152977  clear these out for incremental edits
  void ClearDsp();   // 152977  clear these out for incremental edits
};

// Class to encapsulate the multiple domain aspect of abstract
// signal headers for patterns 149542
class HeaderDomainArray
{
private:
  std::vector <HeaderDataArray *>m_data;
public:
 HeaderDomainArray();
  ~HeaderDomainArray();
  int NumHeaders(int domain) const;  // how many in the array

  void DebugDump ( int level = 0 );  // dump state of object, level 0 = summary, higher numbers show more details

  void AddHeaderData(int domain, HeaderDataArray *);  // stuff in a HeaderData
  HeaderDataArray *GetHeaderDataArray(int domain );
  const HeaderDataArray *GetHeaderDataArray(int domain ) const;

};



// Waveform table convenience functions
char AliasColor(int pin, char aliasChar, void *wfTable);
int ValueOfAlias(int pin, char aliasChar, void *wfTable);




#endif
