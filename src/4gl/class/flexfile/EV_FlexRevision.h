/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include <map>



// The sectionChangeData class describes sections that have been modified or created
// It contains sectionId and the section revision number after the change. This class is
// used by the revisionChangeData struct to describe the contents of the file for a 
// specific minor revision number.
class sectionChangeData {
 public:
    sectionChangeData(int secId, int secRev) {
        parts.sectionId = secId;
        parts.sectionRev = secRev; 
    }
    sectionChangeData(const sectionChangeData &ot) {
        parts.sectionId = ot.parts.sectionId;
        parts.sectionRev = ot.parts.sectionRev; 
    }
    sectionChangeData &operator=(const sectionChangeData & ot) 
        { parts.sectionRev = ot.parts.sectionRev; parts.sectionId = ot.parts.sectionId; return *this; }

    bool operator<(const sectionChangeData & ot) const
        { return (id < ot.id); }


    bool operator==(const sectionChangeData & ot) const {
        return (parts.sectionId == ot.parts.sectionId && parts.sectionRev == ot.parts.sectionRev);
    }

    ~sectionChangeData() {}
    int GetSectionId() const { return parts.sectionId; }
    int GetSectionRev() const  { return parts.sectionRev; }
    void SetSectionRev(int secRev) { parts.sectionRev = secRev; }

    struct parts_ {
        int sectionId;
        int sectionRev;
    };
    
 private:
    union {
        int64_t id;
        parts_ parts;
    };
};

// Contains the minor rev number, and the section changes that caused the minor 
// revision number to be updated.
class minorRevisionChangeData {
 public:
    minorRevisionChangeData(int minorRev): minorRevNumber(minorRev) {}
    minorRevisionChangeData( const minorRevisionChangeData& ot):
        minorRevNumber(ot.minorRevNumber), sectionData(ot.sectionData) {}
    minorRevisionChangeData& operator=(const minorRevisionChangeData& ot) 
        { minorRevNumber = ot.minorRevNumber; sectionData = ot.sectionData; return *this; }
    ~minorRevisionChangeData() {}
    void AddSectionChange(const sectionChangeData& secChangeData) { sectionData.push_back(secChangeData); }
    int GetMinorRevision() const { return minorRevNumber; }
    std::vector<sectionChangeData>& GetSectionChanges() { return sectionData; }

    bool operator<(const minorRevisionChangeData & ot) const
        { return (minorRevNumber < ot.minorRevNumber && sectionData < ot.sectionData); }


    bool operator==(const minorRevisionChangeData & ot) const
        { return (minorRevNumber == ot.minorRevNumber && sectionData == ot.sectionData); }

 private:
    int minorRevNumber;
    std::vector<sectionChangeData> sectionData; 
};


class EVf_RevisionChageData: public EVf_Section
{
public:
    EVf_RevisionChageData(const std::map <int, std::vector<sectionChangeData>>* changeData);
    EVf_RevisionChageData(std::map <int, std::vector<sectionChangeData>>* changeData);
    ~EVf_RevisionChageData();
   
    int       FlexWrite();
    int       FlexRead();
    void      DebugDump(FILE* = stderr,unsigned int indent = 0) const;
  
  
private:

  // The EVf_FlexTest class is used for testing the flexfile object. 
  // it will have access to all the data members of this object so
  // it can verify propper operation of the object.
  friend class EVf_FlexTest;
  friend class EVf_FlexFile;
  
  std::map <int, std::vector<sectionChangeData>>* secChangeData;


};
