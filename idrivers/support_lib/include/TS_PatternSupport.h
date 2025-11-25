//============================================================================================================
//
//  Copyright (C) LTX-Credence 2012
//                ALL RIGHTS RESERVED
//
//  Authors:  Gary Tellgren & Jim Mosley
//
//  Module:  TS_PatternSupport.h
//
//  Created: Nov 6, 2012
//
//  Description:
//
//  This file contains the TSPatternAddrXref, which is used as a
//  base class for all XS and DMD classes for cross referencing pattern
//  addresses.
//
//  GLT 9/26/2017 - Modified to add classes to support revision numbers for Tester Specific
//                  pattern objects.
//============================================================================================================

#pragma once

#include <vector>
#include <set>
#include <map>
#include <dev/VirtArray.h>

typedef std::vector<int> IntVector;

//****************************************************************************
//   TSPatternSupportUtils
//
//   Description:
//
//   This namespace defines enums and functions useful for the XRef classes
//
//****************************************************************************
namespace TSPatternSupportUtils
{
    enum XrefTypes
    {
        XREF_TYPE_TS_PATTERN_ADDR_XREF,
        XREF_TYPE_XS_GENERIC_TO_CPM_DPM_XREF,
        XREF_TYPE_XS_GENERIC_PAT_XREF,
        XREF_TYPE_DMD_MAIN_ADDR_XREF,
        XREF_TYPE_DMD_GENERIC_PAT_XREF
    };

    //-----------------------------------------------------------------------------
    //  Indent for dumps
    //-----------------------------------------------------------------------------
    const char* Indent(int indent);

    //-----------------------------------------------------------------------------
    //  Save member data of type VIntArray to persistent memory
    //-----------------------------------------------------------------------------
    void SerializeArray(const VIntArray& array, IntVector& data);

    //-----------------------------------------------------------------------------
    //  Read member data of type VIntArray from persistent memory
    //-----------------------------------------------------------------------------
    unsigned int DeserializeArray(VIntArray& array, const IntVector& data, const unsigned int& startIdx);

    //------------------------------------------------------------------------------------------------
    // Returns true if the origMapping was modified. Checks entries in origMapping for an values that
    // are >=0 and compares those entries to the newMapping array.
    //-----------------------------------------------------------------------------
    template <typename T>
    bool MappingModified(const std::map<int, T>& origMapping, const std::vector<T>& newMapping);

}

//****************************************************************************
//   PatternAddrXref - this class contains information that is used to
//   obtain the original vector(s), given the translated vector location. A pointer
//   to an object of this type is contained in PatternLV.
//****************************************************************************

class TSPatternAddrXref 
{
public:

  //-----------------------------------------------------------------------------
  //  Class constructor.
  //-----------------------------------------------------------------------------
  TSPatternAddrXref(bool compress = false);

  //-----------------------------------------------------------------------------
  //  Class copy constructor.
  //-----------------------------------------------------------------------------
  TSPatternAddrXref(const TSPatternAddrXref& patAddrXref);

  //-----------------------------------------------------------------------------
  //  Class destructor.
  //-----------------------------------------------------------------------------
  virtual ~TSPatternAddrXref();

  void clear();
  //-----------------------------------------------------------------------------
  //  Add Xref entry, if not compressing, orig_end will be ignored
  //-----------------------------------------------------------------------------
  void AddEntry (int addr, int orig_end, int new_end);

  //-----------------------------------------------------------------------------
  // Get the original vector location for the translated addr specified.
  // Returns TRUE if the  translated addr references only one vector.
  //-----------------------------------------------------------------------------
  int GetOrigAddr (int addr, int& orig_start_addr, int& orig_end_addr) const;

  //-----------------------------------------------------------------------------
  // Get the location in the destination PatternLV for the vector specifed by
  // addr in the source PatternLV.  Returns TRUE if the addr references only one
  // vector in the destination PatternLV.
  //-----------------------------------------------------------------------------
  int GetDestAddr (int addr, int& dest_start_addr, int& dest_end_addr) const;

  //-----------------------------------------------------------------------------
  //  Dump the contents of the class for debug purposes.
  //-----------------------------------------------------------------------------
  void DebugDump(FILE *file = stderr, unsigned int indent =0, const char* selector = NULL) const;

  //-----------------------------------------------------------------------------
  // Get the invalid state.
  //-----------------------------------------------------------------------------
  bool GetInvalid() { return invalid; }

  //-----------------------------------------------------------------------------
  // Get the number of xref entries specified.
  //-----------------------------------------------------------------------------
  int GetNumElements() const { return num_elements; }


  //-----------------------------------------------------------------------------
  //  Save the TSPatternAddrXref data to persistent storage for later use.
  //-----------------------------------------------------------------------------
  virtual void Serialize(IntVector& data) const;

  //-----------------------------------------------------------------------------
  //  Read back the TSPatternAddrXref data from persistent storage.
  //-----------------------------------------------------------------------------
  virtual unsigned int Deserialize(const IntVector& data, const unsigned int& startIdx = 0);

  //-----------------------------------------------------------------------------
  //  Calculate the size (in ints) of the buffer needed to store the serialized this object.
  //-----------------------------------------------------------------------------
  virtual unsigned int GetSerializedSize(void) const;

protected:

  //-----------------------------------------------------------------------------
  // returns the index of the record that matches the addr specified, If
  // no match exists, returns the index of the largest address that is still
  // less than the specified addr, if there is no such entry  -1 is returned.
  //-----------------------------------------------------------------------------
  int FindMatch(int* addr_array, int size, int addr) const;

  bool use_compression;
  bool invalid;
  int num_elements;
  VIntArray Addrs;
  VIntArray OrigEnd;
  VIntArray NewEnd;
};


enum TSSectType {
    TSGlobalSection,
    TSBlockSection
};

// The TSsectChangeData class describes sections that have been modified or created
// It contains sectionId and the section revision number after the change. This class is
// used by the TSrevChangeData struct to describe the contents of the file for a 
// specific revision number.
class TSsectChangeData {
 public:
    TSsectChangeData(int secId, TSSectType sectType, int secRev ) {
        parts.sectionId = secId;
        parts.sectionRev = secRev; 
        parts.sectType = sectType;
    }
    TSsectChangeData(unsigned int secData ) {
        sectData = secData;
    }
    TSsectChangeData(const TSsectChangeData &ot) {
        parts.sectionId = ot.parts.sectionId;
        parts.sectionRev = ot.parts.sectionRev; 
        parts.sectType = ot.parts.sectType; 
    }
    TSsectChangeData &operator=(const TSsectChangeData & ot) 
        { parts.sectionRev = ot.parts.sectionRev; parts.sectionId = ot.parts.sectionId; parts.sectType = ot.parts.sectType; return *this; }

    bool operator<(const TSsectChangeData & ot) const
        { return (sectData < ot.sectData); }


    bool operator==(const TSsectChangeData & ot) const {
        return (sectData == ot.sectData);
    }

    ~TSsectChangeData() {}                                      
    unsigned int GetSectData() { return sectData; }
    int GetSectionId() const { return parts.sectionId; }
    int GetSectionRev() const  { return parts.sectionRev; }
    TSSectType GetSectionType() const { return (TSSectType)parts.sectType; }
    void SetSectionRev(int secRev) { parts.sectionRev = secRev; }

    struct parts_ {
        unsigned int sectionId   : 16;
        unsigned int sectionRev  : 14;
        unsigned int sectType    : 2;
    };
    
 private:
    union {
        unsigned int sectData;
        parts_ parts;
    };
};

// Contains the rev number, and the section changes that caused the minor 
// revision number to be updated.
class TSRevChangeData {
 public:
    TSRevChangeData(int minorRev): revNumber(minorRev) {}
    TSRevChangeData( const TSRevChangeData& ot):
        revNumber(ot.revNumber), sectionData(ot.sectionData) {}
    TSRevChangeData& operator=(const TSRevChangeData& ot) 
        { revNumber = ot.revNumber; sectionData = ot.sectionData; return *this; }
    ~TSRevChangeData() {}
    void AddSectionChange(const TSsectChangeData& secChangeData) { sectionData.push_back(secChangeData); }
    int GetRevision() const { return revNumber; }
    std::vector<TSsectChangeData>& GetSectionChanges() { return sectionData; }

 private:
    int revNumber;
    std::vector<TSsectChangeData> sectionData; 
};


class TSRevNumber {
 public:
    TSRevNumber();
    virtual ~TSRevNumber() =0;
        
    virtual void InitializeRevisionChangeData();
    virtual void ClearFileRevisions() = 0;

    void InitializeSectionRevisions(int numGlobalIds, int numBlockIds);
    void UpdateReleaseSectionRevisions();
    void UpdateFileRevisions();

    void Serialize(std::vector<unsigned int>& outData);
    void Deserialize(std::vector<unsigned int>& serializedData);
    void DebugDump(FILE* file, int indent);
    int  GetFilePatRevsion() const;
    int  GetFileBlockSectionRevision(int sectid) const;
    int  GetFileSectionRevision(int sectid) const;
    bool CheckRevision();
    void SetRevNumberFromContents();
    void  AddSectionUsed(int sectid);
    void  AddBlockSectionUsed(int sectid);
    void ModifyRevDefitionData(const std::vector<TSRevChangeData>& revDefs,
                               const std::set<int>& blockSecUsed,
                               const std::set<int>& secUsed);

 protected:
    int releasePatRevision;
    int filePatRevision;
    std::vector<int> releaseBlockSectionRevs;
    std::vector<int> releaseSectionRevs;
    std::vector<int> fileBlockSectionRevs;
    std::vector<int> fileSectionRevs;
    std::vector<TSRevChangeData> revChangeDefs;

 private:
    std::set<int>    sectionUsed;
    std::set<int>    blockSectionUsed;
    std::map <int, std::vector<TSsectChangeData>> fileSectionData;
};
