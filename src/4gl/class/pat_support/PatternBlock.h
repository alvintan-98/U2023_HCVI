//================================================================
// PatternBlock - this is the UDIG pattern interface 
//================================================================
#pragma once

#include <BlockServant.h>
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include "cajun_json.h"

// ---------------------------------------------------------------------------

// Forward declaration of classes used
class EVO_TIPattern;
class PatternLV;
class EVP_PinSupportData;
class EVP_ScanSupportData;

/// enum describing the tool's field number
/// and organization
enum PTField  
  {
    PTF_INDEX,          ///< 0 Index data field
    PTF_LABEL,          ///< 1 Label data field 
    PTF_HEADER,         ///< 2 ascii representation of signal header id number
    PTF_WFREF,          ///< 3 WFRef data field  
    PTF_MICRO,          ///< 4 Microinstructions data field
    PTF_DSP,            ///< 5 DSPRef data field
    PTF_SYNC,           ///< 6 SyncRef data field 
    PTF_COMMENT,        ///< 7 Vector Comment data field
    PTF_COMMENT_BEFORE, ///< 8 comment before vector data field
    PTF_COMMENT_AFTER,  ///< 9 comment after vector data field
    PTF_VECTOR,         ///< 10 Vector Data field
    PTF_ALL_FIELDS,     ///< 11 All data fields
    PTF_NO_FIELD        ///< 12 no data field
};

enum PO_VAR ///< get int data out of pattern object
{
    POV_ROWS,  ///< number of rows/vectors
    POV_NHDR,  ///< number of headers
    POV_DHDR,  ///< default header
    POV_SCAN,  ///< is scan pattern
    POV_MDOM,  ///< max pattern domain number 
    POV_LAST   ///< last enum 
};

// ---------------------------------------------------------------------------

// Typedefs of commonly used types
typedef std::vector<int> IntVec;
typedef std::vector<bool> BoolVec;
typedef std::vector<BoolVec> Bool2dVec;
typedef std::vector<std::string> StdStringVec;

// ---------------------------------------------------------------------------

// json helper functions,  returns true if successful, fail is false 
bool isJSON ( const std::string &str );
int JSONInt ( const json::Object &myobj, const std::string &name, int * );
int JSONString ( const json::Object &myobj, const std::string &name, std::string & );
int JSONObject ( const json::Object &myobj, const std::string &name, json::Object & );
int JSONArray ( const json::Object &myobj, const std::string &name, json::Array & );


/// UnisonBlock for pattern(tool) related resources
/// This will contain the created pattern servants
class PatternBlock : public UnisonBlockBase 
{
 protected :
  EVO_TIPattern *m_pattern; // loaded pattern
   
 public:
  /** Constructor. **/
  PatternBlock( const std::string &name ); 
  
  /** Destructor **/
  virtual ~PatternBlock();  
 
  EVO_TIPattern *GetPattern();
   
  // basic object services
  int NewObject(const std::string & ); 
  int LoadObject( const std::string & );
  int CloneObject( const std::string & ); // sbadalya 151312 03-20-2015
  int UnloadObject();
  int DeleteObject();
  int RenameObject( const std::string & );
  int GetObjectName( std::string & );
  int CommentObject( const std::string & );
  int GetObjectComment( std::string & );
  int GetObjectType( std::string & );
  int RevertObject(); // sbadalya 151322 03-20-2015

  // forward token to servant that will handle it.
  int SetServantS ( std::string name, const std::string & ); 
  int GetServantS ( std::string name, std::string & ); 
  
  //report contents
  virtual void DebugDump( const std::string & ) const;  // report
};



/// factory to create servants based on resource name
class PatternServantFactory
{
 private:
  UnisonBlockBase *m_object;
 public :
  PatternServantFactory( UnisonBlockBase * );
  ~PatternServantFactory();
  BlockServant* CreateServant ( const std::string &name );
};


// base class for pattern item servants
class PatternItemServant : public BlockItemServant 
{
 private:
    int m_domain_index;

 protected:
  virtual void JSONAttr ( UIAttr *, json::Object & );
  virtual void JSONCombo (UIChoice*, json::Object & );
  virtual void JSONCell ( json::Object & );
  void generate_response ( const std::string & ); 
  virtual void CommandInit( const json::Object & ) { } // initialize command with args
  virtual void CommandRead( const json::Object & ) { } // read command with args
  virtual void CommandUpdate( const json::Object & ){ } // update command with args
  virtual void CommandFindReplace( const json::Object & ) { } // read command with args
  virtual void CommandDelete( const json::Object & ){ } // delete command with args 149542
  virtual void SetDomainIndex(int domain_index) { m_domain_index = domain_index; } // set the domain index for the DefaliasServant
  virtual int  GetDomainIndex() const { return m_domain_index; } // return the domain index for the DefaliasServant

 public:
  PatternItemServant( UnisonBlockBase *, const std::string &datatoken );
  virtual ~PatternItemServant ();
  virtual int SetAdapterString ( const std::string & ); 
  virtual int GetAdapterString( std::string &str ) const;
  virtual void DebugDump( const std::string & ) const;  // dump out class values

};



/// Item servant for resource "pattern.defaliasmap.item"
/// in patternTool aliasmap editor
class DefaliasServant : public PatternItemServant 
{
private:
    DefaliasServant(const DefaliasServant& ot);  // Not implemented
    DefaliasServant& operator=(const DefaliasServant& ot);  // Not implemented
    int m_readonly_attr_handle;
protected:
public:
    DefaliasServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~DefaliasServant();
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    // report contents
    virtual void DebugDump(const std::string& str) const;
};



/// Item servant for resource "pattern.defbkg.item"
/// in patternTool scan setup editor
class DefbkgServant : public PatternItemServant  
{
private:
    DefbkgServant(const DefbkgServant& ot);  // Not implemented
    DefbkgServant& operator=(const DefbkgServant& ot);  // Not implemented
protected:
public:
    DefbkgServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~DefbkgServant();
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    // report contents
    virtual void DebugDump(const std::string& str) const;
};



/// Item servant for resource "pattern.defwft.item"
/// in patternTool defaults editor
class DefwftServant : public PatternItemServant 
{
private:
    DefwftServant(const DefwftServant& ot);  // Not implemented
    DefwftServant& operator=(const DefwftServant& ot);  // Not implemented
protected:
public:
    DefwftServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~DefwftServant();
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    // report contents
    virtual void DebugDump(const std::string& str) const;
};



/// Item servant for resource "pattern.pinlist.item"
/// in patternTool pins editor
class PinlistServant : public PatternItemServant 
{
private:
    PinlistServant(const PinlistServant& ot);  // Not implemented
    PinlistServant& operator=(const PinlistServant& ot);  // Not implemented
protected:
public:
    PinlistServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~PinlistServant();
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    // report contents
    virtual void DebugDump(const std::string& str) const;
};




/// Base table servant for pattern tables with JSON support
class PatternTableServant : public BlockTableServant
{
 private:
    int m_domain_index;

 protected:
  int current_x, current_y, current_z; // current location
  int cache_width, cache_height; // caching dimensions
  virtual void JSONAttr ( UIAttr *,  json::Object & );
  virtual void JSONCombo (UIChoice*,  json::Object & );
  virtual void JSONCell ( int, int, json::Object & );
  virtual void generate_response ( const std::string & );  
  virtual void CommandInit( const json::Object & ) { } // initialize command with args
  virtual void CommandRead( const json::Object & ) { } // read command with args
  virtual void CommandUpdate( const json::Object & ){ } // update command with args
  virtual void CommandDelete( const json::Object & ){ } // delete command with args 149542
  virtual void SetDomainIndex(int domain_index) { m_domain_index = domain_index; } // set the domain index for the DefaliasServant
  virtual int  GetDomainIndex() const { return m_domain_index; } // return the domain index for the DefaliasServant

 public:
  PatternTableServant ( UnisonBlockBase *, const std::string & );
  virtual ~PatternTableServant();
  virtual int SetAdapterString ( const std::string & ); 
  virtual int GetAdapterString( std::string &str ) const;
  virtual void DebugDump( const std::string & ) const;  // dump out class values
};



 
/// Pattern Table servant for resource "pattern.aliasmap.table"
/// in patternTool aliasmap editor
class AliasTableServant : public PatternTableServant  
{
private:
    int m_header_attr_handle;
    int m_obj_attr_handle;
    int m_readonly_attr_handle;

    AliasTableServant(const AliasTableServant& ot);  // Not implemented
    AliasTableServant& operator=(const AliasTableServant& ot);  // Not implemented

protected:
public:
    AliasTableServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~AliasTableServant();
    // return number of rows (include the header row, if present)
    virtual int GetNumberRows() const;
    // return number of columns (include the header column, if present)
    virtual int GetNumberCols() const;
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    virtual void CommandDelete( const json::Object & ); // 148983 delete rows command
    // report contents
    virtual void DebugDump(const std::string& str) const;
};




/// Pattern Table servant for resource "pattern.dspref.table"
/// in patternTool dspref editor
class DSPTableServant : public PatternTableServant 
{
private:
    int m_header_attr_handle;
    int m_choice_attr_handle;
    int m_dsp_type_choice_handle;

    DSPTableServant(const DSPTableServant& ot);  // Not implemented
    DSPTableServant& operator=(const DSPTableServant& ot);  // Not implemented

protected:
public:
    DSPTableServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~DSPTableServant();
    // return number of rows (include the header row, if present)
    virtual int GetNumberRows() const;
    // return number of columns (include the header column, if present)
    virtual int GetNumberCols() const;
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    virtual void CommandDelete( const json::Object & );  // 148983 delete rows command
    // report contents
    virtual void DebugDump(const std::string& str) const;
};



 
/// Pattern Table servant for resource "pattern.pinbus.table" 
/// in patternTool pins editor
class BusTableServant : public PatternTableServant
{
private:
    int m_header_attr_handle;
    int m_choice_attr_handle;
    int m_radix_choice_handle;
    int m_readonly_attr_handle;

    BusTableServant(const BusTableServant& ot);  // Not implemented
    BusTableServant& operator=(const BusTableServant& ot);  // Not implemented

protected:
public:
    BusTableServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~BusTableServant();
    // return number of rows (include the header row, if present)
    virtual int GetNumberRows() const;
    // return number of columns (include the header column, if present)
    virtual int GetNumberCols() const;
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    virtual void CommandDelete( const json::Object & );  // 148983 delete rows command
    // report contents
    virtual void DebugDump(const std::string& str) const;
};




/// Pattern Table servant for resource "pattern.pinratio.table" 
/// in patternTool pins editor
class RatioTableServant : public PatternTableServant
{
private:
    int m_header_attr_handle;

    RatioTableServant(const RatioTableServant& ot);  // Not implemented
    RatioTableServant& operator=(const RatioTableServant& ot);  // Not implemented

protected:
public:
    RatioTableServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~RatioTableServant();
    // return number of rows (include the header row, if present)
    virtual int GetNumberRows() const;
    // return number of columns (include the header column, if present)
    virtual int GetNumberCols() const;
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    virtual void CommandDelete( const json::Object & );  // 148983 delete rows command
    // report contents
    virtual void DebugDump(const std::string& str) const;
};


/// Pattern Table servant for resource "pattern.pinreport.table"  
/// in patternTool pins editor
class ReportTableServant : public PatternTableServant
{
private:
    int m_header_attr_handle;
    int m_readonly_attr_handle;

    int m_num_lv_pins;  // number of pins
    int m_largest_lv_pin; // largest of pin
    IntVec m_lv_pins_array;  // index is 0 .. m_num_lv_pins, contains pgid, e.g., m_lv_pins_array[index] = pgid

    IntVec m_ratio_array;  // indexed by [pgid] = int ratio

    int m_start_digital_type_column;
    int m_stop_digital_type_column;
    StdStringVec m_unique_digital_type_array;  // indexed by [index] = "string"
    Bool2dVec m_digital_type_2d_usage_array;  // indexed by [dt_index][pgid] = bool value

    int m_start_subsetpins_column;
    int m_stop_subsetpins_column;
    Bool2dVec m_subsetpins_2d_usage_array;  // indexed by [ss_index][pgid] = bool value

    int m_start_bus_column;
    int m_stop_bus_column;
    Bool2dVec m_bus_2d_usage_array;  // indexed by [bus_index][pgid] = bool value

    ReportTableServant(const ReportTableServant& ot);  // Not implemented
    ReportTableServant& operator=(const ReportTableServant& ot);  // Not implemented

protected:
    int GetNumPins() const;
    int GetLargestPin() const;
    int GetStartDigitalTypeCol() const;
    int GetStopDigitalTypeCol() const;
    int GetStartSubsetPinsCol() const;
    int GetStopSubsetPinsCol() const;
    int GetStartBusCol() const;
    int GetStopBusCol() const;
    int GetLVPin(int pin_index) const;
    int GetRatio(int pin_index) const;
    bool GetDigitalTypeUsage(int index, int pin_index);
    bool GetSubsetPinUsage(int index, int pin_index);
    bool GetBusUsage(int index, int pin_index);

    void UpdateAllCache();
    void UpdatePinsCache(const EVP_PinSupportData* pinSupDataPtr);
    void UpdateRatioCache(const EVP_PinSupportData* pinSupDataPtr);
    void UpdateDigitalTypesCache(const EVP_PinSupportData* pinSupDataPtr);
    void UpdateSubsetPinsCache(const EVP_PinSupportData* pinSupDataPtr);
    void UpdateBusCache(const EVP_PinSupportData* pinSupDataPtr);

public:
    ReportTableServant (UnisonBlockBase* obj, const std::string& name);
    virtual ~ReportTableServant();
    // return number of rows (include the header row, if present)
    virtual int GetNumberRows() const;
    // return number of columns (include the header column, if present)
    virtual int GetNumberCols() const;
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    // report contents
    virtual void DebugDump(const std::string& str) const;
};




/// Pattern Table servant for resource "pattern.pinsubset.table" 
/// in patternTool pins editor
class SubsetTableServant : public PatternTableServant
{
private:
    int m_header_attr_handle;

    SubsetTableServant(const SubsetTableServant& ot);  // Not implemented
    SubsetTableServant& operator=(const SubsetTableServant& ot);  // Not implemented

protected:
public:
    SubsetTableServant (UnisonBlockBase* obj, const std::string& name);
    virtual ~SubsetTableServant();
    // return number of rows (include the header row, if present)
    virtual int GetNumberRows() const;
    // return number of columns (include the header column, if present)
    virtual int GetNumberCols() const;
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    virtual void CommandDelete( const json::Object & );  // 148983 delete rows command
    // report contents
    virtual void DebugDump(const std::string& str) const;
};




/// Pattern Table servant for resource "pattern.pinusage.table" 
/// in patternTool pins editor
class UsageTableServant : public PatternTableServant
{
private:
    int m_header_attr_handle;
    int m_choice_attr_handle;
    int m_digital_type_choice_handle;

    UsageTableServant(const UsageTableServant& ot);  // Not implemented
    UsageTableServant& operator=(const UsageTableServant& ot);  // Not implemented

protected:
public:
    UsageTableServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~UsageTableServant();
    // return number of rows (include the header row, if present)
    virtual int GetNumberRows() const;
    // return number of columns (include the header column, if present)
    virtual int GetNumberCols() const;
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    virtual void CommandDelete( const json::Object & ); // 148983 delete rows command
    // report contents
    virtual void DebugDump(const std::string& str) const;
};





/// Pattern Table servant for resource "pattern.scanpins.table" 
/// in patternTool scan setup editor
class ScanPTableServant : public PatternTableServant
{
private:
    int m_header_attr_handle;
    int m_readonly_attr_handle;  // 151701 servant magic cell support
    IntVec m_row_to_record_index;  // index is row number, contains record_index
    IntVec m_row_to_sub_record_index;  // index is row number, contains sub_record_index

    ScanPTableServant(const ScanPTableServant& ot);  // Not implemented
    ScanPTableServant& operator=(const ScanPTableServant& ot);  // Not implemented

protected:
    // Note: Return value includes the last magic row (along with per record sub-magic rows)
    int GetNumRecordRows() const;
    bool GetRecordRowData(int row, int& record_index, int& sub_record_index) const;

    void UpdateAllCache();
    void UpdateRecordRowLookup(const EVP_ScanSupportData* scanPinSupDataPtr);

public:
    ScanPTableServant(UnisonBlockBase* obj, const std::string &name);
    virtual ~ScanPTableServant();
    // return number of rows (include the header row, if present)
    virtual int GetNumberRows() const;
    // return number of columns (include the header column, if present)
    virtual int GetNumberCols() const;
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    virtual void CommandDelete( const json::Object & ); // 148983 delete rows command
    // report contents
    virtual void DebugDump(const std::string& str) const;
};




/// Pattern Table servant for resource "pattern.syncref.table" 
/// in patternTool syncref editor
class SyncTableServant : public PatternTableServant
{
private:
    int m_header_attr_handle;
    SyncTableServant(const SyncTableServant& ot);  // Not implemented
    SyncTableServant& operator=(const SyncTableServant& ot);  // Not implemented

protected:
public:
    SyncTableServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~SyncTableServant();
    // return number of rows (include the header row, if present)
    virtual int GetNumberRows() const;
    // return number of columns (include the header column, if present)
    virtual int GetNumberCols() const;
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    virtual void CommandDelete( const json::Object & ); // 148983 delete rows command
    // report contents
    virtual void DebugDump(const std::string& str) const;
};



class EVO_SignalHeader;


/// Pattern editor servant base class for pattern editors 
class PatternEditorServant : public BlockServant 
{
protected:
    json::Object readobj; // json object to for reads
    int m_headers;        // how many signal headers are in the pattern
    int m_vec;            // how many vectors there are in the pattern
    int m_vrange;         // number of vectors in a range operation 
    json::Array m_rdvec;  // json object to read vectors
    json::Array m_wrvec;  // json object to write vectors
    json::Array m_wrval;  // json object to write validation results
    std::map<int, bool> m_ScanHdrIdMap;  // Map by HeaderId, contains bool flag indicating ScanHeader(=true) or NonScanHeader(=false)
    int m_domain_index;
    json::Array m_txvec; // 153271 json object to write vector translation results

    virtual void JSONHeader(json::Object& container, EVO_SignalHeader* sh, PatternLV* patlv);
    virtual bool IsScanHeaderId(int headerId) const;

    virtual void JSONVec(json::Object& container,        // json object
			 int indx,                       // index
			 int shid,                       // signal header id
			 const std::string &lab,         // label string
			 const std::string &vec,         // vector string
			 const std::string &wft,         // wtfref string
			 const std::string &micro,       // microinstruction string
			 const std::string &dsp,         // dspref string
			 const std::string &syc,         // syncref string
			 const std::string &cmt,         // comment string
			 const std::string &aftc,        // comment after string
			 const std::string &befc);       // comment before string
    
    virtual void generate_response(const std::string& str);
    virtual void clear_validation_results();  // clears the json::array of failures
    virtual void submit_validation_results(); // sends the json::array back to caller
    virtual int GetDomainNames ( std::vector <std::string> &names, std::vector <int> &groupnum,
			 std::vector <int> &ratios ) ; //152038 for domain name encoding, 152653 groupnums, ratios

    // Find vector(s) by specified parameters and make replacement(s) if needed
    virtual void FindReplaceVector(
       std::string& searchString,
       std::string& replaceString,
       int startField,
       int endField,
       int startVec,
       int endVec,
       int startIndex,
       int endIndex,
       bool caseSensitive,
       bool regExpression,
       int replaceMode,
       bool vertical);
public:
   PatternEditorServant (UnisonBlockBase* obj, const std::string& name);
    virtual ~PatternEditorServant();
    virtual int SetAdapterString(const std::string& str);
    virtual int GetAdapterString(std::string& str) const;
    virtual int GetNumberRows() const;
    virtual int GetNumberHeaders() const;
    virtual void DebugDump(const std::string& str) const;

    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    // read command with args
    virtual void CommandFindReplace(const json::Object& jsonobj);
    // set the domain index for the DefaliasServant
    virtual void SetDomainIndex(int domain_index) { m_domain_index = domain_index; }
    // return the domain index for the DefaliasServant
    virtual int GetDomainIndex() const { return m_domain_index; }

    // read vector updates 
    virtual int QueryVecNum() const;  // how many vectors are in querylist
    virtual int QueryVec( int ) const; // returns vector number from querylist at index 
    virtual int QueryVecHeaderId ( int ) const;  // returns headerid for querylist index
    virtual int QueryVecFieldNum( int ) const; // number of changed fields
    virtual int QueryVecFieldIndex( int, int ) const; // get a changed field number for index at querylist index 
    virtual const char *QueryVecField ( int, int ); // returns field string for query field number, querylist index
    virtual void QueryVec( int num,            // which number in block
			   int *indx,          // returned index
			   int *shid,          // returned signal header id
			   std::string &lab,   // ptr to label string
			   std::string &vec,   // ptr to vector string
			   std::string &wft,   // ptr to wtfref string
			   std::string &micro, // ptr to microinstruction string
			   std::string &dsp,   // ptr to dspref string
			   std::string &syc,   // ptr to syncref string
			   std::string &cmt,   // ptr to comment string
			   std::string &aftc,  // ptr to comment after string
			   std::string &befc,  // ptr to comment before string
			   int *changed );     // return what fields changed 		   
    // note: if the const char* fields are not NULL, they will need to be freed after use.   

    // write vectors
    virtual void SetVec( int indx,                 // index
			 int shid,                 // signal header id
			 const std::string &lab,   // label string
			 const std::string &vec,   // vector string
			 const std::string &wft,   // wtfref string
			 const std::string &micro, // microinstruction string
			 const std::string &dsp,   // dspref string
			 const std::string &syc,   // syncref string
			 const std::string &cmt,   // comment string
			 const std::string &aftc,  // comment after string
			 const std::string &befc); // comment before string
 
    // base API ...
    virtual void InsertVec( int at, int how_many = 1 );
    virtual void DeleteVec( int at, int how_many = 1 ); 
    
    // API to validate a vector string
    virtual void ValidateVec ( int myhandle, int headerid, PTField field, const char *string );
    virtual void ValidateResults ( int passfail, int myhandle, PTField field, const char *string, int labelat );  // 152895 label validate support

    virtual int GetPatVar ( PO_VAR ) const; //API get pattern object variable values

    // 153271 translate vector from one signal header format to another
    virtual void TxVec( int handle,                 // handle for vector ( tool vector number )
			int oldshid,                // old signal header id
			const std::string &wftref,  // wtfid for vector
 			const std::string &oldvec,  //  old vector string
			int newshid );              // new signal header id
    virtual void TxVecResult( int handle,  // 153271 handle for vector ( tool vector number )
			      int shid,    // new signal header id
			      const std::string &vec ); // new vector string
    virtual void clear_translation_results();  // 153271 clears the json::array of translations
    virtual void submit_translation_results(); // 153271 sends the json::array back to caller
private:
    // Find/Replace returned values, should be sent to PatternTool
    bool m_status;                // true -> search string was found or replace was done.
    int m_matchVec;               // vector offset where the string was found
    int m_matchField;             // field where the string was found
    int m_matchIndex;             // index with-in the field that points to the start of the string.
    int m_matchLength;            // number of characters in the match string
    int m_numOccurrences;         // number of occurrences replaced when replaceMode is ReplaceAll
};




/// Pattern Table servant for resource "pattern.defaults.table"
/// in patternTool defaults editor
class DefsTableServant : public PatternEditorServant  
{
private:

    DefsTableServant(const DefsTableServant& ot);  // Not implemented
    DefsTableServant& operator=(const DefsTableServant& ot);  // Not implemented

protected:
public:
    DefsTableServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~DefsTableServant();
    // return number of rows (include the header row, if present)
    virtual int GetNumberRows() const;

    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    // report contents
    virtual void DebugDump(const std::string& str) const;
    
    virtual void ValidateVec ( int myhandle, int headerid, PTField field, const char *string ); // custom validate for default vector

};


/// Pattern Table servant for resource "pattern.scanbkg.table" 
/// in patternTool scan setup editor
class ScanBTableServant : public PatternEditorServant 
{
private:

    ScanBTableServant(const ScanBTableServant& ot);  // Not implemented
    ScanBTableServant& operator=(const ScanBTableServant& ot);  // Not implemented

protected:
public:
    ScanBTableServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~ScanBTableServant();
    // return number of rows (include the header row, if present)
    virtual int GetNumberRows() const;
    // return number of columns (include the header column, if present)
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    // report contents
    virtual void DebugDump(const std::string& str) const;
    
    virtual void ValidateVec ( int myhandle, int headerid, PTField field, const char *string ); // custom validate for background vectors
};

/// Pattern Table servant for resource "pattern.patedit.table" 
/// in patternTool main editor
class EditorTableServant : public PatternEditorServant
{
protected:
    int m_upd_id, m_upd_n, m_upd_max;  // update id, n and max vars
    virtual void generate_response(const std::string& str);

public:
    EditorTableServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~EditorTableServant();
/*     virtual int SetAdapterString(const std::string& str); */
/*     virtual int GetAdapterString(std::string& str) const; */
    virtual int GetNumberRows() const;
    virtual int GetNumberHeaders() const;
    virtual void DebugDump(const std::string& str) const;

    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // update command with args
    virtual void CommandUpdate(const json::Object& jsonobj);
    // Get the vector information
    bool GetVectorInformation(PatternLV* patternPtr, int vectorNum, int& signalHeaderId, std::string& vectorLabelStr, std::string& vectorAliasStr, std::string& vectorWFTRefStr, std::string& vectorMicroInstrStr, std::string& vectorDSPRefStr, std::string& vectorSyncRefStr, std::string& vectorBeforeCommentStr, std::string& vectorCommentStr, std::string& vectorAfterCommentStr);

 
};

/// Pattern Table servant for resource "pattern.mtd.table"
/// in patternTool MTDSetup editor
class MTDSetupServant : public PatternTableServant 
{
private:
    int m_header_attr_handle;
    int m_readonly_attr_handle;

    MTDSetupServant(const MTDSetupServant& ot);  // Not implemented
    MTDSetupServant& operator=(const MTDSetupServant& ot);  // Not implemented

protected:
public:
    MTDSetupServant(UnisonBlockBase* obj, const std::string& name);
    virtual ~MTDSetupServant();
    // return number of rows (include the header row, if present)
    virtual int GetNumberRows() const;
    // return number of columns (include the header column, if present)
    virtual int GetNumberCols() const;
    // initialize command with args
    virtual void CommandInit(const json::Object& jsonobj);
    // read command with args
    virtual void CommandRead(const json::Object& jsonobj);
    // report contents
    virtual void DebugDump(const std::string& str) const;
};
