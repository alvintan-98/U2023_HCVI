#ifndef PATTERN_FILE_INTERFACES_HXX
#define PATTERN_FILE_INTERFACES_HXX
    
 
/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

   Module:
      PatternFileInterfaces.hxx

   Created:
      6/14/93

   Purpose:

 	This file contains the classes used to interface the TIPattern and
	PatternLV clases to a flex file.

   History:
      6/23/93     GLT   Created.


 ***************************************************************************/

#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#endif

#if !defined(SAC_PGID_HXX)
#endif


#else
#if !defined(TR_TYPEDEFS)
#endif // !defined(TR_TYPEDEFS)

#if !defined(PRIMITIVES_H)
#endif // !defined(PRIMITIVES_H)

#endif // defined(STAND_ALONE)


#if !defined(_STDIO_H)
#include <stdio.h>
#endif // !defined(_STDIO_H)

#if !defined(PATTERNLV_HXX)
#include <PatternLV.hxx>
#endif // !defined(PATTERNLV_HXX)

#if !defined(EV_SECTION_HXX)
#endif // !defined(EV_SECTION_HXX)

#if !defined(EVP_IDLOOKUP_HXX)
#endif // !defined(EVP_IDLOOKUP_HXX)



class EV_PatternType;

/*************************************************************************
        DomanGroupData
	Class to read and write a the DomainGroups data via the flex file.
 *************************************************************************/
class DomainGroupData : public EVf_Section {
  private:

    ShmStringArray*          DomainGroupNames;           // Names of DomainGroups
    IntArray*                DomainGroupPeriodRatios;    // PeriodRatios for DomainGroups
    Int2dArray*              DomainGroupDomainIndexes;   // Array of Domains per domain group stored as the index to the Domain


    DomainGroupData(const DomainGroupData &obj);
    DomainGroupData &operator=(const DomainGroupData &obj);

  public:
    // write domain group data to the file
    DomainGroupData(const ShmStringArray* domain_group_names,
		    const IntArray* period_ratios,
		    const Int2dArray* domain_group_domain_indexes);

    // read domain group data from the file.
    DomainGroupData(ShmStringArray* domain_group_names,
		    IntArray* period_ratios,
		    Int2dArray* domain_group_domain_indexes);

    virtual ~DomainGroupData ();

    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};


/*************************************************************************
        DomanData
	Class to read and write a the Domains data via the flex file.
 *************************************************************************/
class DomainData : public EVf_Section {
  private:

    ShmStringArray*          DomainNames;     // Names of Domains
    IntArray*                DomainRatios;    // DomainRatios for Domains


    DomainData(const DomainData &obj);
    DomainData &operator=(const DomainData &obj);

  public:
    // write domain group to the file
    DomainData(const ShmStringArray* domain_names,
	       const IntArray* domain_ratios);

    // read domain group from the file.
    DomainData(ShmStringArray* domain_names,
	       IntArray* domain_ratios);

    virtual ~DomainData ();

    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};



/*************************************************************************
            LVEntryFileData
	Class to read and write a the load variation entry data via the flex file.
 *************************************************************************/
class LVEntryFileData : public EVf_Section {
  private:
    EV_PatternType 	        pat_type;
    int 			size;
    int 			count;
    int        			translation_count;

    LVEntryFileData(const LVEntryFileData &obj);
    LVEntryFileData &operator=(const LVEntryFileData &obj);
    const char* GetLVName(EV_PatternType pat_type);

  public:
    LVEntryFileData(EV_PatternType pattern_type, 
		    int lv_size, 
		    int lv_count);

    LVEntryFileData ();
    virtual ~LVEntryFileData ();
    EV_PatternType GetPatternType() { return pat_type; }
    int GetLoadVariationSize() { return size; }
    void SetLoadVariationSize(int lv_size) { size = lv_size; }
    int GetPatternCount() { return count; }
    void SetPatternCount(int lv_count) { count = lv_count; }
    int GetTranslationCount() { return translation_count; }
    void SetTranslationCount(int trans_count) { translation_count = trans_count; }
    EVP_DigitalId GetDigitalType() { return pat_type.GetDigitalType(); }

    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};

/**************************************************************************
            StringData
	Class to read and write a string via the flex file
 *************************************************************************/
class StringData : public EVf_Section {
  private:
    char*			text_str;
    int 			string_newed;

    StringData(const StringData &obj);
    StringData &operator=(const StringData &obj);

  public:
    StringData(const char* text);
    StringData ();
    virtual ~StringData ();
    const char* GetName() { return text_str; }
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};



    /**************************************************************************
    DefaultVectorData
    
    Class to read and write the default vector data for a pattern
    *************************************************************************/
class DefaultVectorData : public EVf_Section {
  private:
    char*	vector_string;
    char*	header_name;
    char*	wftref_name;
    int         strings_newed;
    int         use_default;
    
    DefaultVectorData(const DefaultVectorData &obj);
    DefaultVectorData& operator=(const DefaultVectorData &obj);
    
  public:
    DefaultVectorData(int use_default, const char* vec_string, const char* wftref, const char* header);
    DefaultVectorData ();
    virtual ~DefaultVectorData ();
    int FlexRead();
    int FlexWrite();
    char* GetVectorString()   { return vector_string; }
    char* GetHeaderName()     { return header_name; }
    char* GetWFTRefName()     { return wftref_name; } 
    int   GetUseDefaultFlag() { return use_default; }
    
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};



#if !defined(PATTERN_READER)

//==========================================================================
// This class is used to read and write the PinSupportData.
// This is used for Generic patterns.
//==========================================================================
class PatPinSupportData : public EVf_Section {
public:
    //------------------------------------------------------------------------
    // Constructor used for writing data to the binary file.
    //------------------------------------------------------------------------
    PatPinSupportData(const EVP_PinSupportData* pin_support_data);

    //------------------------------------------------------------------------
    // Constructor used for reading the data from the binary file.
    //------------------------------------------------------------------------
    PatPinSupportData(EVP_PinSupportData* pin_support_data);
 
    //------------------------------------------------------------------------
    // Destructor
    //------------------------------------------------------------------------
    virtual ~PatPinSupportData();

    //------------------------------------------------------------------------
    // Reads the data from the binary file into the PinSupportData object
    // (passed in via the constructor).
    // Returns number of bytes read (0 if an error occured).
    //------------------------------------------------------------------------
    int FlexRead();

    //------------------------------------------------------------------------
    // Writes the data from the PinSupportData object (passed in via the
    // constructor) to the binary file.
    // Returns the number of bytes that were written. (0 if an error occured).
    //------------------------------------------------------------------------
    int FlexWrite();

    //------------------------------------------------------------------------
    // Displays the contens of the object.
    //------------------------------------------------------------------------
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;

    //------------------------------------------------------------------------
    // Returns a string which contains the name of the object.
    //------------------------------------------------------------------------
    const char* Id() const;

private:
    EVP_PinSupportData* PinSupportDataPtr;

    //------------------------------------------------------------------------
    // Disable the copy constructor
    //------------------------------------------------------------------------
    PatPinSupportData(const PatPinSupportData& ot);

    //------------------------------------------------------------------------
    // Disable the assignment operator
    //------------------------------------------------------------------------
    PatPinSupportData& operator=(const PatPinSupportData& ot);
};


//==========================================================================
// This class is used to read and write the PinAliasMapData.
// This is used for Generic patterns.
//==========================================================================
class PinAliasMapSupportData : public EVf_Section {
public:
    //------------------------------------------------------------------------
    // Constructor used for writing data to the binary file.
    //------------------------------------------------------------------------
    PinAliasMapSupportData(const EVP_PinAliasMapSupportData* pin_aliasmap_support_data);

    //------------------------------------------------------------------------
    // Constructor used for reading the data from the binary file.
    //------------------------------------------------------------------------
    PinAliasMapSupportData(EVP_PinAliasMapSupportData* pin_aliasmap_support_data, PatternErrorObject* errorobj);
 
    //------------------------------------------------------------------------
    // Destructor
    //------------------------------------------------------------------------
    virtual ~PinAliasMapSupportData();

    //------------------------------------------------------------------------
    // Reads the data from the binary file into the PinSupportData object
    // (passed in via the constructor).
    // Returns number of bytes read (0 if an error occured).
    //------------------------------------------------------------------------
    int FlexRead();

    //------------------------------------------------------------------------
    // Writes the data from the PinSupportData object (passed in via the
    // constructor) to the binary file.
    // Returns the number of bytes that were written. (0 if an error occured).
    //------------------------------------------------------------------------
    int FlexWrite();

    //------------------------------------------------------------------------
    // Displays the contens of the object.
    //------------------------------------------------------------------------
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;

    //------------------------------------------------------------------------
    // Returns a string which contains the name of the object.
    //------------------------------------------------------------------------
    const char* Id() const;

    //------------------------------------------------------------------------
    // Returns status of check for AliasMap file data vs objects. Returns true
    // if AliasMaps are good.
    //------------------------------------------------------------------------
    bool GetAliasMapStatus() { return AliasMapStatus; }

private:
    EVP_PinAliasMapSupportData* PinAliasMapDataPtr;
    PatternErrorObject* ErrorObj;
    bool AliasMapStatus;
    

    //------------------------------------------------------------------------
    // Disable the copy constructor
    //------------------------------------------------------------------------
    PinAliasMapSupportData(const PinAliasMapSupportData& ot);

    //------------------------------------------------------------------------
    // Disable the assignment operator
    //------------------------------------------------------------------------
    PinAliasMapSupportData& operator=(const PinAliasMapSupportData& ot);
};


//==========================================================================
// This class is used to read and write the DMSD PinReference data to the 
// .epf file It is used for the Fusion tester.  
//==========================================================================
class PinReferenceData : public EVf_Section {

 public:
  //------------------------------------------------------------------------
  // Constructor used for writing data to the .epf file.
  //------------------------------------------------------------------------
  PinReferenceData(const IntArray* refids, 
		    const IntArray* reftypes, 
		    const IntArray* refpins, 
		    const ShmStringArray* refpinstring); 

  //------------------------------------------------------------------------
  // Constructor used for reading the data from the .epf file.
  //------------------------------------------------------------------------
  PinReferenceData(IntArray* refids, 
		    IntArray* reftypes, 
		    IntArray* refpins, 
		    ShmStringArray* refpinstring, 
		    CharPtrArray* errors); 
 
  //------------------------------------------------------------------------
  // Destructor
  //------------------------------------------------------------------------
  virtual ~PinReferenceData();

  //------------------------------------------------------------------------
  // Reads the data from the .epf file into the PatternLV object arrays
  // (passed in via the constructor).  Returns number of bytes read (0 if 
  // an error occured).
  //------------------------------------------------------------------------
  int FlexRead(); 

  //------------------------------------------------------------------------
  // Writes the data in the PatternLV PinReference arrays (passed in via the 
  // constructor) to the .epf file. Returns the number of bytes that were 
  // written. (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexWrite(); 


  //------------------------------------------------------------------------
  // Displays the contens of the object.
  //------------------------------------------------------------------------
  void DebugDump(FILE *file=stderr, unsigned int indent=0) const; 

  //------------------------------------------------------------------------
  // Returns a string which contains the name of the object.
  //------------------------------------------------------------------------
  const char* Id() const; 
  
  boolean GetErrorFlag() { return ErrorFound; }

private:
  IntArray* RefIds;
  IntArray* RefTypes;
  IntArray* RefPins;
  ShmStringArray* RefPinStringArray;
  boolean ErrorFound;
  CharPtrArray* ErrorMessages;
  
  //------------------------------------------------------------------------
  // Disable the copy constructor
  //------------------------------------------------------------------------
  PinReferenceData(const PinReferenceData &obj);
  
  //------------------------------------------------------------------------
  // Disable the operator= function
  //------------------------------------------------------------------------
  PinReferenceData &operator=(const PinReferenceData &obj);
  

};



/**************************************************************************
        HeaderIdsUsedData
	Class to read and write a list of signal header ids used by the pattern
 *************************************************************************/
class HeaderIdsUsedData : public EVf_Section {
  private:
    PatternLV*         PatLV;
    EV_HeaderIdArray*  HeaderIds;
    EVP_PinSupportData* PinSupportData;
    char* ErrorMessage;
    EVP_PatternGroup* PatternGroup;

    HeaderIdsUsedData(const HeaderIdsUsedData &obj);
    HeaderIdsUsedData &operator=(const HeaderIdsUsedData &obj);
    
  public:

    // ------------------------------------------------------------
    // write constructor
    // ------------------------------------------------------------
    HeaderIdsUsedData(const PatternLV* patlv, const EV_HeaderIdArray* headerid);


    // ------------------------------------------------------------
    // Read constructor.
    // ------------------------------------------------------------
    HeaderIdsUsedData(const PatternLV* patlv,
		      EV_HeaderIdArray* local_to_global, 
		      EVP_PinSupportData* pin_support_data, 
		      EVP_PatternGroup* pg);
    
    virtual ~HeaderIdsUsedData ();
    int FlexRead();
    int FlexWrite();
    char* GetErrorMessage() const { return ErrorMessage; }
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};


    /**************************************************************************
    ScanSubestDefData
    
    Class to read and write the ScanSubsetDef ascii data for a pattern
    *************************************************************************/
class ScanSubestDefData : public EVf_Section {
  private:
    EVP_ScanSupportData* scan_support_data;
    
    ScanSubestDefData(const ScanSubestDefData &obj);
    ScanSubestDefData& operator=(const ScanSubestDefData &obj);
    
  public:
    ScanSubestDefData(const EVP_ScanSupportData* scan_support);

    //------------------------------------------------------------------------
    // Constructor to read the ScanSubestDefData data from
    // the enVision process.
    //------------------------------------------------------------------------
    ScanSubestDefData(EVP_ScanSupportData* scan_support);

    virtual ~ScanSubestDefData ();
    int FlexRead();
    int FlexWrite();
    
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};
 

    /**************************************************************************
    BackgroundData
    
    Class to read and write the background vector data for a pattern
    *************************************************************************/
class BackgroundData : public EVf_Section {
  private:
    EVP_ScanSupportData* scan_support_data;
    EV_Pgid        PinList;
    Int2dArray*   LocalToGlobalCellIds;
    IntArray*     VectorIdLocalToGlobal;
    
    BackgroundData(const BackgroundData &obj);
    BackgroundData& operator=(const BackgroundData &obj);
    
  public:
    BackgroundData(const EVP_ScanSupportData* scan_support, EV_Pgid pins);

#if !defined(STAND_ALONE)
    //------------------------------------------------------------------------
    // Constructor to read/write the Background vector data from
    // the enVision process.
    //------------------------------------------------------------------------
    BackgroundData(const EVP_ScanSupportData* scan_support,
		   EV_Pgid pins,
		   const Int2dArray* local_to_global_cells,
		   const IntArray* local_to_global_vectorids);
#endif
    virtual ~BackgroundData ();
    int FlexRead();
    int FlexWrite();
    
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};


/**************************************************************************
        FractionalBusLabelsData
	Class to read and write a string via the epf file
 *************************************************************************/
class FractionalBusLabelsData : public EVf_Section {
  private:
    TSLabelData*	label_table;
    IntArray*           local_to_global_labelids;
    int                 data_ratio;
    boolean             labels_sync_error;
    int                 segment_index;

    FractionalBusLabelsData(const TSLabelData &obj);
    FractionalBusLabelsData &operator=(const TSLabelData &obj);

  public:
#if defined(STAND_ALONE)
    FractionalBusLabelsData(const TSLabelData* labels);
#else
    FractionalBusLabelsData(const TSLabelData* labels, const IntArray* ltog_labelids);
#endif
    FractionalBusLabelsData (int dataRatio,
			     TSLabelData* labels, 
			     IntArray* ltog_labelids,
			     int seg_index = 0);

    virtual ~FractionalBusLabelsData ();
    int FlexRead();
    int FlexWrite();
    boolean LabelsOutOfSync() { return labels_sync_error; }
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};



/**************************************************************************
            MicroInstrTableData
	Class to read and write the micro instruction table information via the 
	flex file.
 *************************************************************************/
class MicroInstrTableData : public EVf_Section {
  private:
    MicroInstTable*	microinst_table;
    int                 micro_code_first;

    MicroInstrTableData(const MicroInstrTableData &obj);
    MicroInstrTableData &operator=(const MicroInstrTableData &obj);

  public:
  MicroInstrTableData(const MicroInstTable* micro_inst_table, 
 		      int microcode_first = FALSE);

    MicroInstrTableData ();
    virtual ~MicroInstrTableData ();
    int FlexRead();
    int FlexWrite();
    MicroInstTable* GetMicroInstTable() { return microinst_table; }
    int GetMicroCodeFirstFlag() { return micro_code_first; }
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};

/**************************************************************************
            Pinlistdata
	Class to read and write a string via the flex file
 *************************************************************************/
class PinListData : public EVf_Section {
  private:
    EV_Pgid 		pin_list;
    int                 num_invalid_pins;
    char*               ErrorMessage;
    int                 ErrorType;

    PinListData(const PinListData &obj);
    PinListData &operator=(const PinListData &obj);

  public:
    PinListData(const EV_Pgid &pins);
    PinListData (EV_Pgid& pins);
    virtual ~PinListData ();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    int  NumInvalidPins() { return num_invalid_pins; }
    const char* GetErrorMessage() { return ErrorMessage; }
    int GetErrorType() { return ErrorType; }
    const char* Id() const;
};

#else   // if !definded(PATTERN_READER)
// --------------------------------------------------------------------------------------------------
// The following APIs are used only for the pattern_reader, they are the equivalent
// of the APIs the are above the #else statement but only read a subset of the data.
// --------------------------------------------------------------------------------------------------

struct PinSupportData {
    std::string                     pinList;
    std::vector<std::string>        subSetNames;
    std::vector<std::string>        subSetPins;
    std::vector<std::string>        pinUsageName;
    std::vector<std::string>        pinUsagePins;
    std::vector<std::string>        busName;
    std::vector<std::string>        busPins;
    std::vector<int>                busRadix;
    std::vector<std::string>        DataRatioPins;
    std::vector<int>                DataRatioValues;
};


//==========================================================================
// This class is used to read and write the PinSupportData.
// This is used for Generic patterns.
//==========================================================================
class PatPinSupportData : public EVf_Section {
public:
    //------------------------------------------------------------------------
    // Constructor used for reading the data from the binary file.
    //------------------------------------------------------------------------
    PatPinSupportData(PinSupportData* pin_support_data);
 
    //------------------------------------------------------------------------
    // Destructor
    //------------------------------------------------------------------------
    virtual ~PatPinSupportData() {}

    //------------------------------------------------------------------------
    // Reads the data from the binary file into the PinSupportData object
    // (passed in via the constructor).
    // Returns number of bytes read (0 if an error occured).
    //------------------------------------------------------------------------
    int FlexRead();

    //------------------------------------------------------------------------
    // Displays the contens of the object.
    //------------------------------------------------------------------------
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const {}

private:
    PinSupportData* PinSupportDataPtr;

};


struct XR_PinAliasMapSupportData {
    std::string defaultAliasMap;
    std::vector<std::string> perPinAliasMap;
    std::vector<std::string> perPinAliasPins;
};

//==========================================================================
// This class is used to read and write the PinAliasMapData.
// This is used for Generic patterns.
//==========================================================================
class PinAliasMapSupportData : public EVf_Section {
public:
    //------------------------------------------------------------------------
    // Constructor used for reading the data from the binary file.
    //------------------------------------------------------------------------
    PinAliasMapSupportData(XR_PinAliasMapSupportData* pin_aliasmap_support_data);
 
    //------------------------------------------------------------------------
    // Destructor
    //------------------------------------------------------------------------
    virtual ~PinAliasMapSupportData() {}

    //------------------------------------------------------------------------
    // Reads the data from the binary file into the PinSupportData object
    // (passed in via the constructor).
    // Returns number of bytes read (0 if an error occured).
    //------------------------------------------------------------------------
    int FlexRead();

    //------------------------------------------------------------------------
    // Displays the contens of the object.
    //------------------------------------------------------------------------
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const {}


private:
    XR_PinAliasMapSupportData* PinAliasMapDataPtr;
};


struct XR_PinRefSupport {
    std::vector<std::string> refName;
    std::vector<int> refType;
    std::vector<std::string> refPins;
};


//==========================================================================
// This class is used to read and write the DMSD PinReference data to the 
// .epf file It is used for the Fusion tester.  
//==========================================================================
class PinReferenceData : public EVf_Section {

 public:
  //------------------------------------------------------------------------
  // Constructor used for reading the data from the .epf file.
  //------------------------------------------------------------------------
    PinReferenceData(XR_PinRefSupport* pinRefInfo);
 
  //------------------------------------------------------------------------
  // Destructor
  //------------------------------------------------------------------------
    virtual ~PinReferenceData() {}

  //------------------------------------------------------------------------
  // Reads the data from the .epf file into the PatternLV object arrays
  // (passed in via the constructor).  Returns number of bytes read (0 if 
  // an error occured).
  //------------------------------------------------------------------------
  int FlexRead(); 

  //------------------------------------------------------------------------
  // Displays the contens of the object.
  //------------------------------------------------------------------------
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const {}


private:
    XR_PinRefSupport* PinRefSupport;
};

/**************************************************************************
        HeaderIdsUsedData (only used to get the syncref names)
	Class to read and write a list of signal header ids used by the pattern
 *************************************************************************/
class SyncRefNamesData : public EVf_Section {
  private:
    std::vector<std::string>*       syncRefNames;

  public:
    // ------------------------------------------------------------
    // Read constructor.
    // ------------------------------------------------------------
    SyncRefNamesData(std::vector<std::string>* sync_ref_names);
    
    int FlexRead();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const {}
};


struct XR_ScanRecData {
    std::string               recName;
    std::vector<std::string>  scanPins;
    std::vector<int>          scanLen;
    std::vector<int>          scanFillMode;
    std::string               scanFillAlias;
};

struct XR_ScanSubsetData {
    std::vector<XR_ScanRecData> scanRecs;
};


    /**************************************************************************
    ScanSubestDefData
    
    Class to read and write the ScanSubsetDef ascii data for a pattern
    *************************************************************************/
class ScanSubestDefData : public EVf_Section {
  private:
    XR_ScanSubsetData* scan_support_data;
    
  public:
    //------------------------------------------------------------------------
    // Constructor to read the ScanSubestDefData data from
    // the enVision process.
    //------------------------------------------------------------------------
    ScanSubestDefData(XR_ScanSubsetData* scan_support);

    virtual ~ScanSubestDefData () {}
    int FlexRead();
    
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const {}
} ;


struct XR_BackgroundData {
    std::vector<std::string> backgroundName;
    std::vector<std::string> backgroundVecStr;
};


    /**************************************************************************
    BackgroundData
    
    Class to read and write the background vector data for a pattern
    *************************************************************************/
class BackgroundData : public EVf_Section {
  private:
    XR_BackgroundData* scan_support_data;
    
  public:

    //------------------------------------------------------------------------
    // Constructor to read/write the Background vector data from
    // the enVision process.
    //------------------------------------------------------------------------
    BackgroundData(XR_BackgroundData* scan_support);
    virtual ~BackgroundData () {}
    int FlexRead();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const {}
};

#ifndef _LTXZIP_OBJ_H
#include<ltxzip_obj.hxx>
#endif

void serializeStr(std::vector<ltx_byte>& objData, const char* str, int str_len);
void serializeInt(std::vector<ltx_byte>& objData, int intData);

/**************************************************************************
        FractionalBusLabelsData
	Class to read and write a string via the epf file
 *************************************************************************/
class FractionalBusLabelsData : public EVf_Section {
  private:
    int*                num_labels;
    unsigned int*              objCksum;

  public:
    FractionalBusLabelsData (int* numLabels, unsigned int* cksum);

    virtual ~FractionalBusLabelsData () {}
    int FlexRead();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const {}
};



/**************************************************************************
            MicroInstrTableData
	Class to read and write the micro instruction table information via the 
	flex file.
 *************************************************************************/
class MicroInstrTableData : public EVf_Section {
  private:
    int*	       numMicros;
    unsigned int*      objCksum;

  public:
    MicroInstrTableData (int* numMicroInsts, unsigned int* cksum);
    virtual ~MicroInstrTableData () {}
    int FlexRead();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const {}
 };



/**************************************************************************
            Pinlistdata
	Class to read and write a string via the flex file
 *************************************************************************/
class PinListData : public EVf_Section {
  private:
    std::vector<std::string>*  pinNames;

  public:
    PinListData(std::vector<std::string>* pin_names);
    virtual ~PinListData () {}
    int FlexRead();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const {}
};




#endif //!defined(PATTERN_READER)



#if !defined(PATTERN_READER)



/**************************************************************************
            PatternLVPinTypeData
	Class to read and write a string via the flex file
 *************************************************************************/
class PatternLVPinTypeData : public EVf_Section {
  private:
    WordArray*				PinTypes;
    EV_Pgid				LVPins;
    int                                 ContainsScan;
    EV_HeaderIdArray*                   ScanHeaderIds;
    IntArray*                           NumScanVectors;

    PatternLVPinTypeData(const PatternLVPinTypeData &obj);
    PatternLVPinTypeData &operator=(const PatternLVPinTypeData &obj);

  public:
    PatternLVPinTypeData(const WordArray* rates, 
			 const EV_Pgid lv_pins, 
			 int contains_scan = FALSE,
			 EV_HeaderIdArray* scan_header_ids = NULL, 
			 IntArray* num_scan_vectors = NULL);
			 

    PatternLVPinTypeData (WordArray* rates, 
			  const EV_Pgid lv_pins,
			  EV_HeaderIdArray* scan_header_ids = NULL,
			  IntArray* num_scan_vectors = NULL);

    virtual ~PatternLVPinTypeData ();
    int FlexRead();
    int FlexWrite();
    int IsScanPattern() { return ContainsScan; }
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};





/**************************************************************************
            MicroInstRefTableData
	Class to read and write the micro instruction reference table information 
	via the flex file.
 *************************************************************************/
class MicroInstRefTableData : public EVf_Section {
  private:
    MicroInstRefTable*	RefTable;

    MicroInstRefTableData(const MicroInstRefTableData &obj);
    MicroInstRefTableData &operator=(const MicroInstRefTableData &obj);

  public:
    MicroInstRefTableData(const MicroInstRefTable* ref_table);
    MicroInstRefTableData ();
    virtual ~MicroInstRefTableData ();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    MicroInstRefTable* GetRefTable() { return RefTable; }
    const char* Id() const;
};



class DNT_CellTransitions;
/**************************************************************************
            DNT_CellTransitionFileData
	Class to read and write a Cell transition table via the flex file
 *************************************************************************/
class DNT_CellTransitionFileData : public EVf_Section {

public:

  //--------------------------------------------------------------------------
  // constructor for reading/writing cell transistions from/to the .epf 
  // file for enVision processes.
  //--------------------------------------------------------------------------
  DNT_CellTransitionFileData(DNT_CellTransitions* tbl, EV_Pgid pins,
			     const Int2dArray* local_to_global_cells);


  //--------------------------------------------------------------------------
  // constructor for writing cell transistions to the .epf file for
  // the StandAlone pattern compiler
  //--------------------------------------------------------------------------
  DNT_CellTransitionFileData(const DNT_CellTransitions* tbl, EV_Pgid pins, int stand_alone);

  virtual ~DNT_CellTransitionFileData ();
  int FlexRead();
  int FlexWrite();
  void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
  const char* Id() const;

private:
  DNT_CellTransitions*  cell_tbl;
  EV_Pgid 		PGPins;
  int                   StandAlone;
  Int2dArray*          LocalToGlobalCellIds;
  
  DNT_CellTransitionFileData(const DNT_CellTransitionFileData &obj);
  DNT_CellTransitionFileData &operator=(const DNT_CellTransitionFileData &obj);
};




/**************************************************************************
  PatternAddrXrefData
  
  Class to read and write the pattern address xref that is used for
  Translated patterns to get the source patterns vector.
  *************************************************************************/
class PatternAddrXrefData : public EVf_Section {
  private:
    PatternAddrXref*	addr_xref;
    int                 num_dpm_vectors;
    
    PatternAddrXrefData(const PatternAddrXrefData &obj);
    PatternAddrXrefData& operator=(const PatternAddrXrefData &obj);
    
  public:
     PatternAddrXrefData(const PatternAddrXref* xref, int number_dpm_vectors = -1);
    virtual ~PatternAddrXrefData ();
    int FlexRead();
    int FlexWrite();
    int GetNumDpmVectors() { return num_dpm_vectors; }
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};


/**************************************************************************
  PatternEvoXrefData
  
  Class to read and write the pattern line number xref that is used
  to get the source pattern line number.
  Note : This class doesn't have any members and uses the method of base class
         PatternAddrXrefData for read/write purpose.
  *************************************************************************/
class PatternEvoXrefData : public PatternAddrXrefData {
  private:
    PatternEvoXrefData(const PatternEvoXrefData &obj);
    PatternEvoXrefData& operator=(const PatternEvoXrefData &obj);
    
  public:
    PatternEvoXrefData(const PatternEvoXref* xref);
    virtual ~PatternEvoXrefData ();
    const char* Id() const;
};


   /**************************************************************************
    DefaultBackgroundData
    
    Class to read and write the background vector data for a pattern
    *************************************************************************/
class DefaultBackgroundData : public EVf_Section {
  private:
    EVP_ScanSupportData* scan_support_data;
    EV_Pgid        PinList;
    Int2dArray*   LocalToGlobalCellIds;
    IntArray*     VectorIdLocalToGlobal;
    PatternLV*    PatLV;
    
    DefaultBackgroundData(const DefaultBackgroundData &obj);
    DefaultBackgroundData& operator=(const DefaultBackgroundData &obj);
    
  public:
    DefaultBackgroundData(const EVP_ScanSupportData* scan_support, EV_Pgid pins);

#if !defined(STAND_ALONE)
    //------------------------------------------------------------------------
    // Constructor to read/write the Background vector data from
    // the enVision process.
    //------------------------------------------------------------------------
    DefaultBackgroundData(const EVP_ScanSupportData* scan_support,
			  EV_Pgid pins,
			  const Int2dArray* local_to_global_cells,
			  const IntArray* local_to_global_vectorids,
			  PatternLV* patlv);
#endif
    virtual ~DefaultBackgroundData ();
    int FlexRead();
    int FlexWrite();
    
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};


//==========================================================================
// This class is used to read and write the GWID content which 
// is made up of alias group id per pin per alias character.
// the .epf file
//==========================================================================
class IdGWIDData: public EVf_Section {

public:

  //------------------------------------------------------------------------
  // Constructor used for writing data to the .epf file from stand alone 
  // compiler.
  //------------------------------------------------------------------------
  IdGWIDData(const EVP_PerSliceIdSupport* id_support,
             const EVP_IDLookupTable* idgwids,
	     const PerPinAliasMap* alias_map,
             const EV_Pgid lv_pins);

  //------------------------------------------------------------------------
  // Constructor used for writing data to the .epf file from envision process.
  //------------------------------------------------------------------------
  IdGWIDData(const EVP_PerSliceIdSupport* id_support,
             const IntArray* local_to_global_wftrefs, 
             const EVP_IDLookupTable* idgwids,
	     const PerPinAliasMap* alias_map,
             const EV_Pgid lv_pins);
             
  //------------------------------------------------------------------------
  // Constructor used for reading data from the .epf file in envision process.
  //------------------------------------------------------------------------
  IdGWIDData(EVP_PerSliceIdSupport* id_support,
             const IntArray* local_to_global_wftrefs, 
             const EVP_IDLookupTable* idgwids,
	     const PerPinAliasMap* alias_map,
	     int   cpgid,
             const EV_Pgid lv_pins);

  //------------------------------------------------------------------------
  // Destructor
  //------------------------------------------------------------------------
  virtual ~IdGWIDData ();

  //------------------------------------------------------------------------
  // Reads the data from the .epf file into the AliasMap object (passed in
  // via the constructor).  Returns number of bytes read (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexRead(); 

  //------------------------------------------------------------------------
  // Writes the data in the AliasMap object (passed in via the constructor)
  // to the .epf file. Returns the number of bytes that were written.
  // (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexWrite(); 


  //------------------------------------------------------------------------
  // Displays the contens of the wftlookup object.
  //------------------------------------------------------------------------
  void DebugDump(FILE *file=stderr, unsigned int indent=0) const; 

  //------------------------------------------------------------------------
  // Returns a string which contains the name of the object.
  //------------------------------------------------------------------------
  const char* Id() const; 

  //------------------------------------------------------------------------
  int FileErrorFound() { return FileError; }

  const char* GetErrorMessage() { return ErrorMessage; }
  
private:
    IntArray*              WFTRefLocalToGlobal;
    EVP_IDLookupTable*     IdGwidTable;
    PerPinAliasMap*        AliasMaps;
    EV_Pgid                LVPins;
    int                    FileError;
    int                    Cpgid;
    char*                  ErrorMessage;
    EVP_PerSliceIdSupport* m_IdSupport;

  //------------------------------------------------------------------------
  // Disable the copy constructor
  //------------------------------------------------------------------------
  IdGWIDData(const IdGWIDData &obj);
  
  //------------------------------------------------------------------------
  // Disable the operator= function
  //------------------------------------------------------------------------
  IdGWIDData &operator=(const IdGWIDData &obj);
  
};

//==========================================================================
// This class is used to read and write the direction id content which 
// is made up of per pin Direction character to the .upf file
//==========================================================================
class DirIdData : public EVf_Section {
public:
    // constructor to write direction id data to the file
    DirIdData(const PatternLV* parent, const EVP_PerSliceIdSupport* id_support);
    // constructor to read direction id data from the file
    DirIdData(const PatternLV* parent, EVP_PerSliceIdSupport* id_support);
    virtual ~DirIdData();

    int FlexRead(); 
    int FlexWrite(); 
    void DebugDump(FILE *fp = stdout, unsigned int indent = 0) const;
    const char *Id() const;
    int FileErrorFound() const { return m_FileError; }
    const char* GetErrorMessage() const { return m_ErrorMessage.c_str(); }  

private:
    const PatternLV*       m_Parent;
    EVP_PerSliceIdSupport* m_IdSupport;
    int                    m_FileError;
    std::string            m_ErrorMessage;

    DirIdData(const DirIdData& other); // Not implemented
    DirIdData& operator=(const DirIdData& other); // Not implmented
};

//==========================================================================
// This class is used to read and write the VectorID information from/to the
// .epf file. The object has contructors to write the data from the stand
// alone compiler (this object contains wftrefids and signal header ids),
// constructors to write the object from envision (this object contains
// wftrefnameids, and signal_header ids), and constructors to read the object
// into objects with envision. This class used for Fusion testers and the new 
// pattern file format.
//==========================================================================
class VectorIDData : public EVf_Section {

public:

  //------------------------------------------------------------------------
  // Constructor for Writing the VectorID table object (StandAlone). Writes
  // all the ids in the vectorid object.
  //------------------------------------------------------------------------
    VectorIDData(const PatternLV* patlv, const EVP_IDLookupTable* vectorids, int enableGWIDs);

  //------------------------------------------------------------------------
  // Constructor for Writing the VectorID table object (enVision). Writes
  // the vector ids specified in the local_to_global array.
  //------------------------------------------------------------------------
    VectorIDData(const PatternLV* patlv,
		 const IntArray* wftref_local_to_global,
		 const EV_HeaderIdArray* shid_local_to_global,
		 const IntArray* local_to_global_groupids,
		 const IntArray* vectorid_local_to_global,
		 const IntArray* local_to_global_domain_gwids,
		 int enableGWIDs);

  //------------------------------------------------------------------------
  // Constructor for Reading the VectorID table object
  //------------------------------------------------------------------------
  VectorIDData(IntArray* ltgVectorID,  
	       const IntArray* wftref_local_to_global,
	       const EV_HeaderIdArray* shid_local_to_global,
	       const IntArray* local_to_global_groupids,
	       EVP_PatternGroup* pg,
               const IntArray* local_to_global_domain_gwids,
               int enableGWIDs);

  //------------------------------------------------------------------------
  // Destructor
  //------------------------------------------------------------------------
  virtual ~VectorIDData ();

  //------------------------------------------------------------------------
  // Reads the data from the .epf file into the VectorID table object (passed in
  // via the constructor).  Returns number of bytes read (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexRead(); 

  //------------------------------------------------------------------------
  // Writes the data in the VectorID table object (passed in via the constructor)
  // to the .epf file. Returns the number of bytes that were written.
  // (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexWrite(); 


  //------------------------------------------------------------------------
  // Displays the contens of the VectorID table object.
  //------------------------------------------------------------------------
  void DebugDump(FILE *file=stderr, unsigned int indent=0) const; 

  //------------------------------------------------------------------------
  // Returns a string which contains the name of the object.
  //------------------------------------------------------------------------
  const char* Id() const; 
  
private:
  PatternLV*  PatLV;
  EVP_IDLookupTable* VectorIdTable;
  IntArray* LToGVectorIDs;
  IntArray* WFTRefLocalToGlobal;
  EV_HeaderIdArray* SHLocalToGlobal;
  EVP_PatternGroup* Group;
  IntArray* LocalToGlobalDomainGwidIds;
  int GenerateGWIDS;
  
  //------------------------------------------------------------------------
  // Disable the copy constructor
  //------------------------------------------------------------------------
  VectorIDData(const VectorIDData &obj);
  
  //------------------------------------------------------------------------
  // Disable the operator= function
  //------------------------------------------------------------------------
  VectorIDData &operator=(const VectorIDData &obj);
  
};

//==========================================================================
// This class is used to read/write the PatRefReqTable info from/to the
// .efp file. When the pattern is compiled by the StandAlone pattern compiler
//  a PatRefReqTable is generated for each wftrefid used by the pattern.
// These tables are written to the .epf file by this class. When the pattern
// object is read from enVision, the PatRefReqTable is transformed into 
// the WFTids list in the pattern object. The FlexRead method will create
// the wftids list from the data in the file.
//==========================================================================

class PatRefReqListData :public EVf_Section {

public:

  //------------------------------------------------------------------------
  // Constructor to write the PatRefReqTable list to the .epf file from
  // the StandAlone Compiler.
  //------------------------------------------------------------------------
  PatRefReqListData(EV_Pgid pins, 
		    const VirtVPtr2dArray* pat_ref_req_list,
                    int enableGWIDs);

#if !defined(STAND_ALONE)
  //------------------------------------------------------------------------
  // Constructor to write the PatRefReqTable list to the .epf file from
  // the enVision process.
  //------------------------------------------------------------------------
  PatRefReqListData(EV_Pgid pins, 
		    const Int2dArray* local_to_global_cells,
		    const IntArray* local_to_global_wftrefs,
		    const IntArray* local_to_global_groupids_wftref,
                    const IntArray* local_to_global_gwids,
		    const EV_WFTidArray* wftid_list,
                    int enableGWIDs);

  //------------------------------------------------------------------------
  // Constructor to Read the PatRefReqTable
  //------------------------------------------------------------------------
  PatRefReqListData(EV_Pgid pins, 
		    const Int2dArray* local_to_global_cells,
		    const IntArray* local_to_global_wftrefs,
		    const IntArray* local_to_global_groupids_wftref,
                    const IntArray* local_to_global_gwids,
                    const IntArray* local_to_global_aliasgrpids,
		    int   num_user_pins,
		    const EVP_PatternGroup* group, 
		    const PatternLV* parent_pattern,
		    EV_WFTidArray* wftid_list,
		    boolean read_usage_counts_only,
                    int enableGWIDs,
                    const EVP_IDLookupTable* idgwids);
#endif // !defined(STAND_ALONE)

  //------------------------------------------------------------------------
  // Destructor
  //------------------------------------------------------------------------
  virtual ~PatRefReqListData();

  //------------------------------------------------------------------------
  // Reads the PatRefReqTables from the .epf file and creates the wftid list
  // which corresponds to this data. Returns number of bytes read (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexRead(); 

  //------------------------------------------------------------------------
  // Writes the data in the PatRefReqTable (STAND_ALONE) or the wftid list
  // to the .epf file. Returns the number of bytes that were written.
  // (0 if an error occured).
  //------------------------------------------------------------------------  
  int FlexWrite(); 

  //------------------------------------------------------------------------
  // Displays the contens of the PatRefReq table object.
  //------------------------------------------------------------------------
  void DebugDump(FILE *file=stderr, unsigned int indent=0) const; 

  //------------------------------------------------------------------------
  // Returns a string which contains the name of the object.
  //------------------------------------------------------------------------
  const char* Id() const; 
  
  //------------------------------------------------------------------------
  // Returns TRUE if the epf file contained corrupted cellid info (lcellid
  // was -1).
  //------------------------------------------------------------------------
  int FileErrorFound() { return FileError; }
  
private:

  EV_Pgid           PinList;
  Int2dArray*       LocalToGlobalCellIds;
  IntArray*         WFTRefLocalToGlobal;
  IntArray*         LocalToGlobalGwidIds;
  IntArray*         LocalToGlobalAliasGrpIds;
  VirtVPtr2dArray*  PatRefReqList;
  EV_WFTidArray*    WFTidList;
  EVP_PatternGroup* Group;
  PatternLV*        ParentPattern;
  int               NumUserPins;
  int               FileError;
  boolean           ReadOnlyUsageCounts;
  int               GenerateGWIDS;
  EVP_IDLookupTable* IdGwidTable;
};





class EV_IdTransitTbl;



// ---------------------------------------------------------------------------
// Class   : PSelIdData
// Purpose : To read and write pattern select content form/to upf file for Pattern LV
// ---------------------------------------------------------------------------
class PSelIdData : public EVf_Section {
public:
    // constructor to write pattern select data to the file
    PSelIdData(const PatternLV* parent, const EVP_PerSliceIdSupport* id_support);
    // constructor to read pattern select data from the file
    PSelIdData(const PatternLV* parent, EVP_PerSliceIdSupport* id_support);
    virtual ~PSelIdData();

    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE* file=stderr, unsigned int indent=0) const;
    const char* Id() const;
    int FileErrorFound() const { return m_FileError; }
    const char* GetErrorMessage() const { return m_ErrorMessage.c_str(); }

private:
    const PatternLV*       m_Parent;
    EVP_PerSliceIdSupport* m_IdSupport;
    int                    m_FileError;
    std::string            m_ErrorMessage;

    PSelIdData(const PSelIdData& other); // Not implemented
    PSelIdData& operator=(const PSelIdData& other); // Not implemented
}; // class PSelIdData

// ---------------------------------------------------------------------------

/*************************************************************************
 class DomainPSelIdData
 Note: Class to read and write a the DomainPSelIdData via the flex file.
 *************************************************************************/
class DomainPSelIdData : public EVf_Section {
public:
    // constructor to write domain pattern select data to the file
    DomainPSelIdData(const PatternLV* parent, const EVP_PerSliceIdSupport* id_support, const EVP_PerSliceIdSupport* base_id_support);
    // constructor to read domain pattern select data from the file
    DomainPSelIdData(const PatternLV* parent, EVP_PerSliceIdSupport* id_support, const EVP_PerSliceIdSupport* base_id_support);
    virtual ~DomainPSelIdData();

    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;

private:
    const PatternLV*       m_Parent;
    EVP_PerSliceIdSupport* m_IdSupport;
    const EVP_PerSliceIdSupport* m_BaseIdSupport;

    DomainPSelIdData(const DomainPSelIdData &obj);  // Not implemented
    DomainPSelIdData &operator=(const DomainPSelIdData &obj); // Not implemented
};

/*************************************************************************
 class DomainDirIdData
 Note: Class to read and write a the DomainDirIdData via the flex file.
 *************************************************************************/
class DomainDirIdData : public EVf_Section {
public:
    // constructor to write domain direction data to the file
    DomainDirIdData(const PatternLV* parent, const EVP_PerSliceIdSupport* id_support, const EVP_PerSliceIdSupport* base_id_support);
    // constructor to read domain direction data from the file
    DomainDirIdData(const PatternLV* parent, EVP_PerSliceIdSupport* id_support, const EVP_PerSliceIdSupport* base_id_support);
    virtual ~DomainDirIdData ();

    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;

private:
    const PatternLV*       m_Parent;
    EVP_PerSliceIdSupport* m_IdSupport;
    const EVP_PerSliceIdSupport* m_BaseIdSupport;

    DomainDirIdData(const DomainDirIdData &obj);  // Not implemented
    DomainDirIdData &operator=(const DomainDirIdData &obj); // Not implemented
};

/*************************************************************************
 class DomainGWIdData
 Note: Class to read and write a the DomainGWIdData via the flex file.
 *************************************************************************/
class DomainGWIdData : public EVf_Section {
public:
    // constructor to write domain GWId data to the file
    DomainGWIdData(const PatternLV* parent, const EVP_PerSliceIdSupport* id_support, const EVP_PerSliceIdSupport* base_id_support);
    // constructor to read domain GWId data from the file
    DomainGWIdData(const PatternLV* parent, EVP_PerSliceIdSupport* id_support, const EVP_PerSliceIdSupport* base_id_support);
    virtual ~DomainGWIdData ();

    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;

private:
    const PatternLV*       m_Parent;
    EVP_PerSliceIdSupport* m_IdSupport;
    const EVP_PerSliceIdSupport* m_BaseIdSupport;

    DomainGWIdData(const DomainGWIdData &obj);  // Not implemented
    DomainGWIdData &operator=(const DomainGWIdData &obj); // Not implemented
};

/*************************************************************************
        SyncRefUsagesData
	Class to read and write SyncRefUsages data via the flex file.
 *************************************************************************/
class SyncRefUsagesData : public EVf_Section {
  private:

    Int2dArray* SyncRefUsages;

    SyncRefUsagesData(const SyncRefUsagesData &obj);
    SyncRefUsagesData &operator=(const SyncRefUsagesData &obj);

  public:
    // write data to the file
    SyncRefUsagesData(const Int2dArray* syncref_usages);

    // read data from the file.
    SyncRefUsagesData(Int2dArray* syncref_usages);

    virtual ~SyncRefUsagesData ();

    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};


#endif // !defined(PATTERN_READER)


#endif
