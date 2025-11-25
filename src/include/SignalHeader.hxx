#ifndef SIGNAL_HEADER_HXX
#define SIGNAL_HEADER_HXX
/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      SignalHeader.hxx

  Created:
      7/12/93

   Purpose:
      Definition of the SignalHeader object. This object is used to specify
	  the vector data header information.

   History:
      7/12/93     GLT   Created

 ***************************************************************************/
#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#include <SAPatCompile/SAC_BaseSymbol.hxx>
#endif

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif

#if !defined(SAC_TESTPROG_HXX)
#include <SAPatCompile/SAC_TestProg.hxx>
#endif

#else
// The object is to be build for use in shared memory


#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#ifndef PIN_GROUP_ID_HXX
#include <Pgid.hxx>
#endif

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

#ifndef WFTHEADER_HXX
#include <WFTHeader.hxx>
#endif

#ifndef SM_CHRPTR_HXX
#include <sm_chrptr.hxx>
#endif

#ifndef STATUSDATA_HXX
#include <StatusData.hxx>
#endif

#endif //StandAlone

#ifndef PATTERN_ERROR_HANDLER_HXX
#include <PatternErrorHandler.hxx>
#endif


#ifndef EV_FLEXFILE_HXX
#include <EV_FlexFile.h>
#endif

#include <array_typedefs.hxx>

const int SH_MAX_CELL_NAME_SIZE	= EV_MAX_POSSIBLE_TESTER_PINS + 4; // bus with all pins and with 3 cell name.

enum SignalDisplayInfo {
  DISPLAY_SIGNAL_HIDDEN	 = 0x80,
  DISPLAY_SIGNAL_SEPARATOR	 = 0x40,
  DISPLAY_FORCE_RADIX_1          = 0x20,
  DISPLAY_RADIX_BITS		 = 0x1F,
  DISPLAY_BITS_MINUS_SEPARATOR = 0xBF,
  DISPLAY_BITS_MINUS_HIDDEN	 = 0x7F, 
  DISPLAY_BITS_MINUS_RADIX	 = 0xE0
};


enum SignalHeaderScanFillMode {
  SCAN_PREFILL = 0,
  SCAN_POSTFILL = 1
};

enum ev_signal_header_type {
  EV_SIGNAL_HEADER_NOTHING = 0,
  EV_SIGNAL_HEADER_PIN_REC,
  EV_SIGNAL_HEADER_BUS_REC,
  EV_SIGNAL_HEADER_SCAN_REC
}; 

class EVO_SignalHeader;

class BaseSignalHeaderRec : public BaseSharedObject {
private:
  sm_chrptr 	signal_name;	// name of the signal to be displayed in the header
  unsigned8	usage_count;	// number of times this signal has been copied
  unsigned8	cache_hex_size;	// cached value of the hex index
  int   	cache_display_size;// cached value of the display size
  int           DataRatio;

  ev_signal_header_type signal_type; // identifies SignalHeaderRec subclass type
  
  friend class EVO_SignalHeader;

protected:
  unsigned8    display_info;    // (radix: hex, binary), (hidden or normal), (separator)
  int16        ws_index;
  virtual ~BaseSignalHeaderRec();
#if !defined(STAND_ALONE)
  virtual void DebugDump__vtl(FILE *file = stderr, int indent = 0) const;
#endif // !defined(STAND_ALONE)

  virtual void Clear__vtl();
  virtual int GetDisplaySize__vtl(int &hex_data_size);
  virtual void SetDisplayRadix__vtl(int radix);

  void SetVPtr() const;
  
  void HideSignal()
  { display_info |= DISPLAY_SIGNAL_HIDDEN; InitCacheSizes(); }

  void UnHideSignal()
  { display_info = (display_info & DISPLAY_BITS_MINUS_HIDDEN); InitCacheSizes(); }

public:
    BaseSignalHeaderRec(ev_signal_header_type type, const char* name, int data_ratio); 
  BaseSignalHeaderRec( const BaseSignalHeaderRec &obj);
  BaseSignalHeaderRec &operator=(const BaseSignalHeaderRec &obj);
  void InitCacheSizes()                { cache_display_size = -1; cache_hex_size = 0; }

  const char* GetSignalName() const;
  void SetDisplayRadix (int radix);

  void ForceBusRadixTo1() { display_info |= DISPLAY_FORCE_RADIX_1;}
  void RestoreBusRadix() { display_info &= ~DISPLAY_FORCE_RADIX_1; }

  // returns number of characters required for this signal (including separator)
  int GetDisplaySize(int &hex_data_size, int including_separator = TRUE);
  int GetDisplayInfo() const         { return display_info;}
    int GetDisplayRadix() const        { return (display_info & DISPLAY_FORCE_RADIX_1) ? 1 : (display_info & DISPLAY_RADIX_BITS); }
  int SignalHidden() const           { return display_info & DISPLAY_SIGNAL_HIDDEN; }
  int ContainsSeparator() const      { return display_info & DISPLAY_SIGNAL_SEPARATOR; }
  int GetWSIndex() const             { return ws_index; }
  int GetDataRatio() const           { return DataRatio; }
  void SetDataRatio(int data_ratio)  { DataRatio = data_ratio; }
  ev_signal_header_type GetType() const { return signal_type; }
  const char *GetTypeStr() const;
  static const char *GetTypeStr(ev_signal_header_type);

  void SetSignalName(const char* name);
  void InsertSeparator()             
  { display_info = (display_info & DISPLAY_BITS_MINUS_SEPARATOR) | DISPLAY_SIGNAL_SEPARATOR; }

  void RemoveSeparator()
  { display_info = (display_info & DISPLAY_BITS_MINUS_SEPARATOR); }


  int IncrementUsageCount();        // increment usage count and return value after increment
  int DecrementUsageCount();        // decrement usage count and return value after decrement
  int GetUsageCount() const { return usage_count; }

#if defined(STAND_ALONE)
virtual
#endif // defined(STAND_ALONE)
  void DebugDump(FILE *file = stderr, int indenet = 0) const;

  void Destruct();
  void Clear();
};

class SignalHeaderPinRec : public BaseSignalHeaderRec {
protected:
  virtual ~SignalHeaderPinRec();
  virtual void DebugDump__vtl(FILE *file = stderr, int indenet = 0) const;
public:
    SignalHeaderPinRec(const char* name, EV_Pgid pin_id, int separator, int data_ratio);
  SignalHeaderPinRec( const SignalHeaderPinRec &obj);
  SignalHeaderPinRec &operator=(const SignalHeaderPinRec &obj);
};

class SignalHeaderBusRec : public BaseSignalHeaderRec {
private:
  EV_Pgid      pgid;
  unsigned8    bits_per_char;           // Number of bits per char with given radix
  unsigned8    bits_per_pin;            // Number of bits per pin (derived from the alias char used for bus)
protected:
  virtual ~SignalHeaderBusRec();
  virtual void DebugDump__vtl(FILE *file = stderr, int indenet = 0) const;
  virtual int GetDisplaySize__vtl(int &hex_data_size);
  virtual void SetDisplayRadix__vtl(int radix);
  virtual void Clear__vtl();
public:
    SignalHeaderBusRec(const char* name, int disp_radix, EV_Pgid group_id, int separator, int data_ratio);
  SignalHeaderBusRec( const SignalHeaderBusRec &obj);
  SignalHeaderBusRec &operator=(const SignalHeaderBusRec &obj);

  const EV_Pgid &GetPgid() const    { return pgid; }
  int GetBitsPerChar() const { return bits_per_char; }
  void SetBitsPerPin(int num_bits_per_pin) {bits_per_pin = num_bits_per_pin; }
  int GetBitsPerPin() const { return bits_per_pin; }
};


class SignalHeaderScanRec : public BaseSignalHeaderRec {
private:
  int                      chain_length;
  SignalHeaderScanFillMode fill_mode;
  sm_chrptr                fill_alias;
    
protected:
  virtual ~SignalHeaderScanRec();
  virtual void DebugDump__vtl(FILE *file = stderr, int indenet = 0) const;
public:
  SignalHeaderScanRec(const char* name, EV_Pgid pin_id, int chainlength, const char* fillalias, SignalHeaderScanFillMode fillmode, int separator);
  SignalHeaderScanRec( const SignalHeaderScanRec &obj);
  SignalHeaderScanRec &operator=(const SignalHeaderScanRec &obj);
  const char* GetFillAlias() const;
  void SetFillAlias(const char* alias) { fill_alias.strcpy(alias, BASE_SHARED_SHMINFO); }
  SignalHeaderScanFillMode GetFillMode() const { return fill_mode; }
  void SetFillMode(SignalHeaderScanFillMode mode) { fill_mode = mode; }
  int GetChainLength() const { return chain_length; }
  void SetChainLength(int length) { chain_length = length; }
  virtual int GetDisplaySize__vtl(int &hex_data_size);
};



enum SignalHeaderParseError {
  SH_NO_PARSE_ERROR,
  SH_SEPARATOR_EXPECTED,
  SH_EXPECTED_CELL_NAME,
  SH_CELL_NAME_SIZE_ERROR,
  SH_UNEXPECTED_DATA_FOUND,        // scaning vector_data found data
  SH_SCAN_CHAIN_TO_BIG,
  SH_SCAN_CHAIN_TO_SMALL,
  SH_SCAN_CHAIN_SIZE_WARNING,
  SH_BUS_INVALID_DATA_RATIO_RADIX,
  SH_END_OF_VECTOR = -1
}; 

//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
    
class PatternLV;
class EVO_SignalHeader : public BaseSymbol {
private:
  PatternLVPtr         ParentPtr;        // Pointer to the PatternLV object of this SignalHeader
  int16                num_signals;      // number of signal pins in this header.            
  int16                signal_index;     // number of the current signal being added or parsed.
  int16                num_sigs_copied;  // number of signals that have been copied in the header.
  int                  max_chain_length; // maximum scan chain length for any of the signals; if this
  int                  max_data_ratio;   // largest data ratio used on any of the pins in signal header.
  // header does not contain any scan pins the max chain length will be 0.

  unsigned8            created;        // if 0, creating header, 1 header is created (all signals added)

  EV_Pgid                signal_pins;     // list of all pins possible in header; header subset of this
  BaseSignalHeaderRecArray     display_pins;    // list of BaseSignalHeaderRecs (this is the display header)
  EV_HeaderId            header_id;       // id for this signal header.

  char                   *vector_data;   // vector data to parse with this header.
  int                    vector_index;   // current index in vector_data, used to while parsing vector data.
  int                    cell_string_index; // index of cell_name_buf passed back by GetCellName
  PatternErrorObjectPtr     ErrorPtr;        // pointer to the pattern error object
  BaseSignalHeaderRec**  cache_recs;      // list of virtual pointer to BaseSignalHeaderRecs
  PatternErrorObject*    cache_error_ptr; // virtual pointer to PatternError Object (not valid if NULL)

  int                    pins_to_parse;

  int                    multi_data_element_num;    // number of the multi alias data elements being parsed (this is 
                                              // used to check for errors of too many scan elements in vector).

  int                    elements_in_scan_chain; // Temporary, contains number elements that are defined by the
                                                 // current scan chain.
  
  int                    cache_for_decompile;        // TRUE if the caching is being done to speed up decompile.
  int                    cached_vec_size_sep_false;  // vector size cached from InitHeaderSearch (separator==FALSE)
  int                    cached_vec_size_sep_true;   // vector size cached from InitHeaderSearch (separator==TRUE)
  int                    cached_pins_to_parse;       // pins to parse cached from InitHeaderSearch

  // the following is a cache of the information returned from the GetNextPin
  // method of the SignalHeader. This data is being cached to speed up the
  // pattern decompile process. This data is also used by the GetCellName method
  // to speed up pattern compile.  These arrays are indexed by the displayable record
  // index, for example if the header contains 5 records but two records are hidden
  // the index with be 0, 1, 2 (only three displayable records).

  int*                   cached_rec_index;
  int*                   cached_ws_index;
  int*                   cached_num_spaces;
  int*                   cached_separator;
  int*                   cached_data_ratio;
  ev_signal_header_type* cached_signal_type;					   

  sm_chrptr              user_name;

  boolean                save_to_eva;
  boolean                contains_bus;

  //    Currently I think that operator= is not a valid operation on a signal header. 
  //  A signal_header can be cloned but not set equal to a existing header. This 
  //    function is not defined, do not use it!
  EVO_SignalHeader & operator=(const EVO_SignalHeader &obj);

  // used in parsing the vector data, scans string for next valid character
  int    GetDupWSIndexI(int rec_index) const;        
  int ExpandBusI (int display_index);
  void SetVectorParseError (PatternObjErrors error_type, int vector_index);

  friend class PatternLV;

private:


  //--------------------------------------------------------------------------------
  // get the number of elements that are defined in the scan chain. 
  // This method scans the input string to look for the ";" (end of chain)
  // character. If there are too many elements defined, the return value
  // will be -1, otherwise the return value is the chain length.
  //--------------------------------------------------------------------------------
  int GetScanChainLength(int& vindex, int maximum_chain_length);


  //--------------------------------------------------------------------------------
  //--------------------------------------------------------------------------------
  void CleanCacheDataArrays();

  //--------------------------------------------------------------------------------
  // To remove warning about DebugDump__vtl hiding method.
  //--------------------------------------------------------------------------------
  void DebugDump__vtl(FILE *, unsigned int) const {};


protected:
  ~EVO_SignalHeader();

  // SignalHeader is named using the <PatName>__sh or <PatName>_<SubSetPins>__sh, so as unique signal header could be created.
  // The GetDisplayName__vtl virtual method returns the true SignalHeader names.
  // "Default" for main PinList signal header.
  // "SubSetPins" or "ScanName" for sub-set pins signal header.
  const char *GetDisplayName__vtl() const;
  
public:

  virtual void DebugDump__vtl(FILE *file, unsigned int indenet, const char* selector) const;
  

  //-------------------------------------------------------------------------------------------------------
  // SignalHeader constructor, specify the name of the signal header and it's parent PatterLV object.
  // Optionaly the number of signal contained in the header (this allows arrays to be pre sized).
  //-------------------------------------------------------------------------------------------------------
  EVO_SignalHeader(const char* name, const PatternLV* parent = NULL, int number_signals = 0, int old_signal_header = -1);
  EVO_SignalHeader(const char* name, const EVO_SignalHeader &obj);

  // the following methods are used to create the signal header (these methods are used by
  // the Bridge Software and the PatternTool when a pattern is created from scratch. After the
  // header has been created you can not use any of these calls to add any more signals to it.
  // The only valid operations on it are the editing and access commands. If these (Add...)
  // methods are called after the create operation has been completed (i.e., the 
  // SignalHeaderComplete() method has been executed) they will return an error.

  //
  // Set the Pattern PatternLV object of the SignalHeader
  //
  void SetParent(const PatternLV* parent);

  //-------------------------------------------------------------------------------------------------------
  // Add a pin signal to the header object
  //-------------------------------------------------------------------------------------------------------
    int AddSignal (EV_Pgid pin_id, int separator, int data_ratio = 1);

  //-------------------------------------------------------------------------------------------------------
  // Add a bus signal to the header object
  //-------------------------------------------------------------------------------------------------------
    int AddBus (const char* name, EV_Pgid group_id, int display_radix, int separator, int data_ratio = 1);

  //-------------------------------------------------------------------------------------------------------
  // Add scan data to the header. chain length is the number of aliases that are in
  // the scan chain. fill_alias the alias to use if the pattern contains less elements than
  // the chain_length. fillmode, is the way to fill the scan chain. pin_id is the EV_Pgid of 
  // the scan pin.
  //-------------------------------------------------------------------------------------------------------
  int AddScanData (EV_Pgid pin_id, int chainlength, const char* fillalias, SignalHeaderScanFillMode fillmode, int separator);


#if !defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // Set the radix for the Signal just added. This call should only be used by the Bridge
  // software.
  //-------------------------------------------------------------------------------------------------------
  void SetDisplayRadix(int radix);
#endif // !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // The definition of the signals is complete
  //-------------------------------------------------------------------------------------------------------
  int SignalDefinitionComplete();

  //-------------------------------------------------------------------------------------------------------
  // Allow Add/Remove of signals on a completed signal header.  When finished, call
  // SignalDefinitionComplete() again.  Use with caution, this is intended only for
  // use only with unreferenced signal headers.
  //-------------------------------------------------------------------------------------------------------
  void ReopenSignalDefinition() { created = FALSE; signal_index = num_signals; }

        
  // the following methods are used to edit the signal header

  //-------------------------------------------------------------------------------------------------------
  // Returns the record index for the signal at the specified display index.
  //-------------------------------------------------------------------------------------------------------
  int GetRecIndex(int display_index) const;

#if !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // Remove a signal record while creating the SignalHeader
  //-------------------------------------------------------------------------------------------------------
  int RemoveSignalRec(int rec_index);

  //-------------------------------------------------------------------------------------------------------
  // Returns the display index for the signal with the specified record index. If the signal
  // is not currently being displayed -1 will be returned.
  //-------------------------------------------------------------------------------------------------------
  int GetDisplayIndex(int rec_index) const;

  // Note: the index in the I verisions of these methods (i.e., RemoveSeparatorI) is the internal
  //         index that is returned by the GetNextSignal method. The index in the other version
  //       of the method is the display column.  For Example, if a header contains 30 pins which
  //       only 20 pins are being displayed currently, the display_index is the number 0 - 19
  //       which corresponds to the display column. The internal index is 0-29. 
        
  //-------------------------------------------------------------------------------------------------------
  // Remove the separator that is before the signal. 
  //-------------------------------------------------------------------------------------------------------
  int RemoveSeparatorI(int rec_index);

  //-------------------------------------------------------------------------------------------------------
  // Insert Separator in front of the signal.
  //-------------------------------------------------------------------------------------------------------
  int InsertSeparator(int display_index);

  //-------------------------------------------------------------------------------------------------------
  // Hide the specified signal
  //-------------------------------------------------------------------------------------------------------
  int HideSignal (int display_index);

  //-------------------------------------------------------------------------------------------------------
  // UnHide the specified signal
  //-------------------------------------------------------------------------------------------------------
  int UnHideSignalI (int rec_index);

  //-------------------------------------------------------------------------------------------------------
  // Create a copy of the from signal in the Header. Places the copy either before or after
  // the signal indexed by the to index. Signals are moved to make room for the copy.
  //-------------------------------------------------------------------------------------------------------
  int CopySignalI (int from_index, int to_index, boolean before);
  int CopySignal (int from_display_index, int to_display_index, boolean before);

  //-------------------------------------------------------------------------------------------------------
  // Removes one of the copies of a copied signal. Returns -1 the specified signal only occurs 
  // once in the header.  (Signals cannot be removed from the header).
  //-------------------------------------------------------------------------------------------------------
  int RemoveCopiedSignal(int display_index);

  //-------------------------------------------------------------------------------------------------------
  // Moves the signal located at the from index to the location before or after the to
  // index. If before is TRUE the signal is move to the location before the to signal.
  //-------------------------------------------------------------------------------------------------------
  int MoveSignalI (int from_index, int to_index, boolean before);
  int MoveSignal (int from_display_index, int to_display_index, boolean before);


  //-------------------------------------------------------------------------------------------------------
  // insert a empty signal at the specified index.
  //-------------------------------------------------------------------------------------------------------
  int InsertSignal(int rec_index);

  //-------------------------------------------------------------------------------------------------------
  // change the signal name for the specified index. The name must be a pin
  // name. The return status will be 0 on success, and non zero if the pin
  // name or index are not valid.
  //-------------------------------------------------------------------------------------------------------
  int SetSignal (int rec_index, const char* signal_name);


  //-------------------------------------------------------------------------------------------------------
  // Expands a bus to a list of the pins that make up the bus.
  //-------------------------------------------------------------------------------------------------------
  int ExpandBus (int rec_index);

  //-------------------------------------------------------------------------------------------------------
  // Temporarily for the bus radix to 1. Used by patternDebug tool when modifying vector data
  //-------------------------------------------------------------------------------------------------------
  void ForceBusRadixTo1();

  //-------------------------------------------------------------------------------------------------------
  // Restore the bus radix to the original value. Used by patternDebug tool when modifying vector data
  //-------------------------------------------------------------------------------------------------------
  void RestoreBusRadix();

  //-------------------------------------------------------------------------------------------------------
  // Set the radix for the Bus record at the specified index. If the sigpnal record at the
  // specified index is not a Bus record -1 will be returned.
  //-------------------------------------------------------------------------------------------------------
  int SetDisplayRadixI(int rec_index, int radix);
  int SetDisplayRadix(int display_index, int radix);

#endif // !defined(STAND_ALONE)

  int InsertSeparatorI(int rec_index);

  // the following routines are used by the PatternLV to parse or decompile a vector

  // Note: When a vector is being parsed the semaphore must be acquired from the 
  // time the initialize_parsing is called until the ParsingComplete method
  // is called. This should only be done by the PatternLV object and any of
  // the load variation types inherited from it.

  //-------------------------------------------------------------------------------------------------------
  // enable caching virtual pointers to the header_recs, this can only be called when there
  // is no chance that another process can use this signal header while caching is enabled. One
  // possible use is to enable caching before intializing the parse and disable caching upon
  // parsing complete. This Should only be used by PatternLV.
  //-------------------------------------------------------------------------------------------------------
  void EnableCache( PatternErrorObject* error_ptr = NULL, int decompile_cache = FALSE);

  //-------------------------------------------------------------------------------------------------------
  // disable the use of the viruatl pointers in accessing header recs.
  //-------------------------------------------------------------------------------------------------------
  void DisableCache();


  //-------------------------------------------------------------------------------------------------------
  // Setup the Default Pin Spacing for DMSD patterns. Returns 0 if there were no errors
  // and non zero if there are errors (either too many or not enough signals defined).
  //-------------------------------------------------------------------------------------------------------
  int SetPinSpacing (const char* vector_data);


  //-------------------------------------------------------------------------------------------------------
  // initialize the header to parse the vector data string. This call will return the
  // number of signals to be parsed. (hidden signals are not included in this number).
  //-------------------------------------------------------------------------------------------------------
  SignalHeaderParseError InitializeParsing(const char* vector_data, int& pins_to_parse);
        
  //-------------------------------------------------------------------------------------------------------
  // parses the next cell name from the vector and returns the cell name string, and
  // the WSindex of the signal. This procedure news memory for the cell name, it is the 
  // callers responsibility to delete the space used by it when they are done with it.
  // Returns parsing error status. The more_scan_elements parameter will only be true
  // if the record being parsed is scan pin and it contains the vector still contains
  // more scan elements (the scan chain is terminated with a ; ).
  //-------------------------------------------------------------------------------------------------------
  SignalHeaderParseError GetCellName(char* cell_name_buf, int cell_name_buf_size, 
				     int &bus_start_index, int &header_rec_index, int &ws_index,
				     ev_signal_header_type& signal_type, int& more_elements, int chain_size_warning = FALSE);

  //-------------------------------------------------------------------------------------------------------
  // Get The next occurance of a decompilable pin (i.e., a pin that is displayable)
  // This routine will return the ws_index to the signal and the number of spaces 
  // between it and the previous signal. The return value of the function is the index 
  // to the SignalHeader element, if the next pin is not found (i.e.m, the end of the 
  // header is reached, the method will return -1 and the cell_name will be NULL and 
  // ws_index will be invalid.
  //-------------------------------------------------------------------------------------------------------
  int GetNextPin(int &ws_index, int &num_spaces, int &separator, int& data_ratio);
  int GetNextPinI(int &ws_index, int &num_spaces, int &separator, ev_signal_header_type& sigtype, int& data_ratio);

  //-------------------------------------------------------------------------------------------------------
  // This method cleans up the object after the string has been parsed. This method must
  // be called after the last call to GetCellName to free up the space used by the vector
  // data string. A return value of -1 occurs if the vector data contains data that has
  // not been parsed (there is data on after the last signal data needed). The input 
  // parameter is the status of the previous parsing calls, the data will only be checked
  // for extra signals if st == 0.
  //-------------------------------------------------------------------------------------------------------
  int ParsingComplete(int st =0);


  //-------------------------------------------------------------------------------------------------------
  // This method is used by the PatternLV when it needs to get all the information about
  // the specified header rec. This will allow PatternLV access to a specified header rec.
  // without having to go through the EVO_SignalHeader indirection every time. 
  //-------------------------------------------------------------------------------------------------------
  BaseSignalHeaderRec* GetSignalHeaderRec(int rec_index) const ;

  PatternErrorObject* GetErrorPtr() const
  { if (cache_error_ptr == NULL) return ErrorPtr.dref(); else return cache_error_ptr; }


  // the following methods are to access the signal header data

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  int  GetMaxVectorSize();

  //-------------------------------------------------------------------------------------------------------
  // Returns the HeaderId for this signal header
  //------------------------------------------------------------------------------------------------------
  const EV_HeaderId &GetHeaderId() const { return header_id; }

  //-------------------------------------------------------------------------------------------------------
  // Returns the save to eva flag.
  //-------------------------------------------------------------------------------------------------------
  boolean SaveToEVA() const { return save_to_eva; }

  //-------------------------------------------------------------------------------------------------------
  // Set the save to eva flag.
  //-------------------------------------------------------------------------------------------------------
  void SetSaveToEVAFlag(boolean flag) 
  { save_to_eva = flag; 
#if !defined(STAND_ALONE)    
    PutFlavorFilter("MSDI"); 
#endif // !defined(STAND_ALONE)    
  }

  //-------------------------------------------------------------------------------------------------------
  // Returns the number of signals that are in the header
  //-------------------------------------------------------------------------------------------------------
  int    GetNumSignals() const { return display_pins.LargestDefined()+1; }


  //-------------------------------------------------------------------------------------------------------
  // Returns the length of the biggest scan chain contained in this header.
  //-------------------------------------------------------------------------------------------------------
  int    GetMaxScanChainLength() const { return max_chain_length; }

  //-------------------------------------------------------------------------------------------------------
  // Returns the largest DataRatio used by any of the pins.
  //-------------------------------------------------------------------------------------------------------
  int    GetMaxDataRatio() const { return max_data_ratio; }

  //-------------------------------------------------------------------------------------------------------
  // Returns the TRUE if this header has any scan pins.
  //-------------------------------------------------------------------------------------------------------
  int    ContainsScanPins() const { return max_chain_length > 0; }

#if !defined(STAND_ALONE)
  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the pin represented by the specified ws_index is a scan pin. 
  // Returns FALSE if the pin is not scan pin in this header.
  //-------------------------------------------------------------------------------------------------------
  int    IsScanPin(int ws_index) const;
#endif // !defined(STAND_ALONE)    

  int    IsScanPinI(int rec_index) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the signal header creation is complete. (now in edit mode, cannot add pins)
  //-------------------------------------------------------------------------------------------------------
  int    SignalHeaderCreated() const {return created; }

  //-------------------------------------------------------------------------------------------------------
  // Returns the Pgid of the pin group that contains the list of pins that are in this header.
  //-------------------------------------------------------------------------------------------------------
  EV_Pgid GetSignalPins() const {return signal_pins; }

      EV_Pgid GetConstPins() const;

  //-------------------------------------------------------------------------------------------------------
  // initializes signal index to zero to start searching for signals, 
  // the return value of the functions contains the number of displayable/hidden signals, 
  // the size (number of characters required) of a vector is also returned. If
  // include_separators is TRUE, the return vector size will include the spaces for 
  // separators.
  //-------------------------------------------------------------------------------------------------------
  int    InitHeaderSearch(int &vector_size, int include_seprators = TRUE);
  int    InitHeaderSearchI(int &vector_size, int include_seprators);

  //-------------------------------------------------------------------------------------------------------
  // reset the signal index 
  //-------------------------------------------------------------------------------------------------------
  void ReInitHeaderSearch() const
  { 
    EVO_SignalHeader * const non_const = (EVO_SignalHeader * const) this;
    non_const->signal_index	       = 0;     
  }

  //-------------------------------------------------------------------------------------------------------
  // returns the internal index of the next signal. The input parameter specifies 
  // whether // to search for a hidden signal or a display able signal. The default 
  // is to search for a dispayable signal. If the next signal is not found, 
  // (i.e., there are no signals remaining) the method will return -1.
  //-------------------------------------------------------------------------------------------------------
  int    GetNextSignal(int displayable = TRUE) const;            



  // Use InitHeaderSearch and GetNextSignal to get the index for the following calls

#if !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // Returns the header record number that contains the pin pointed to by the string_index.
  // The string index is the index into the vector string. If the index is not a valid location
  // a -1 will be returned. This is used by the PatternLV class to determine the pin number of
  // a element in a vector string.
  //-------------------------------------------------------------------------------------------------------
  int GetHeaderRecNum(int string_index, int &ps_index_num) const;
            

  //-------------------------------------------------------------------------------------------------------
  // check a vector index to see if it is a valid location for vector data or not. 
  //-------------------------------------------------------------------------------------------------------
  int    ValidLocation (int vector_index) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the signal name for a specified index
  //-------------------------------------------------------------------------------------------------------
  const char* GetSignalNameI(int rec_index)const ;
  const char* GetSignalName(int display_index)const ;

  //-------------------------------------------------------------------------------------------------------
  // Sets the Signal Name at the specified index (this can be used to allow a pin to change
  // names in the PatternEdit header by defining one header with one name and another header
  // with a differnt name.
  //-------------------------------------------------------------------------------------------------------
  int    SetSignalName(int display_index, const char* new_name);

  //-------------------------------------------------------------------------------------------------------
  // Return the number of characters used for this signal
  //-------------------------------------------------------------------------------------------------------
  int GetDisplaySizeI(int rec_index, int includes_separator = TRUE);

  //-------------------------------------------------------------------------------------------------------
  // Returns the Signal type for the signal at the specified index
  // Returns -1 if the index is not valid
  //-------------------------------------------------------------------------------------------------------
  ev_signal_header_type    GetSignalTypeI(int rec_index) const;
  ev_signal_header_type    GetSignalType(int display_index) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the display radix for the signal at the specified index (this 
  // call is only valid for signals that are buses.
  // Returns -1 if the index is not valid
  //-------------------------------------------------------------------------------------------------------
  int    GetDisplayRadixI(int rec_index) const;    
  int    GetDisplayRadix(int display_index) const;    

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the signal at the specified index is hidden currently
  //-------------------------------------------------------------------------------------------------------
  int    SignalHiddenI(int rec_index) const;
  int    SignalHidden(int display_index) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the signal at the specified index contains a separator
  //-------------------------------------------------------------------------------------------------------
  int    ContainsSeparatorI(int rec_index) const;
  int    ContainsSeparator(int display_index) const;


#endif // !defined(STAND_ALONE)

  int GetDisplaySize(int display_index, int includes_separator = TRUE);

  virtual void Save__vtl (FILE * out_file, int indent);
    
  void SetErrorPtr (const PatternErrorObject* error_ptr);

  int GetCellStringIndex() const { return cell_string_index; }

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
    const char* GetUserName() const { return user_name.dref(); }

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
    void SetUserName(const char* username) { user_name.free(); user_name.strcpy(username, BASE_SHARED_SHMINFO); }


  //-------------------------------------------------------------------------------------------------------
  // Removes all the signal records from this SignalHeader used by ResyncPinListData when the pin list
  // is modified. The contents are removed and it is ready to add new signals.
  //-------------------------------------------------------------------------------------------------------
  void Clear(bool isDestruct = false);

};


inline int EVO_SignalHeader::
GetNextPin(int &ws_index, int &num_spaces, int &separator, int& data_ratio)
{
  ev_signal_header_type sigtype;
  if (cache_for_decompile) { ws_index = cached_ws_index[signal_index]; num_spaces = cached_num_spaces[signal_index]; separator = cached_separator[signal_index]; data_ratio  = cached_data_ratio[signal_index];  return cached_rec_index[signal_index++];  }
  else
      return GetNextPinI(ws_index, num_spaces, separator, sigtype, data_ratio);
}
    

#endif /* SIGNAL_HEADER_HXX */

