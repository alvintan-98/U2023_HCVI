/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <stdlib.h>
#include <EV_FlexFile.h>
#include <unistd.h>
#include <assert.h>
#include <string.h>
#include <memory.h>
#include <fcntl.h>
#include <signal.h>
#include <math.h>


#define UPFReleaseMajorRev 27
#define UPFReleaseMinorRev  0

// CHANGING GENERIC PATTERN UPF FILE REVISION

// There are two types kinds of effects that can happen by changing the revsion
// number. The first change will force an older upf to have to be recompiled on
// a newer build, this type of change is required when the file format has to change.
// This type of change requires approval from Marketing and will probably never 
// be done. To force the recompile increment the UPFReleaseMajorRev

// Any other type of change, adding a new section, or modifying an existing section
// is done by incrementing the UPF_MinorRev revision number. If this type of change
// is required the releaseRevisionChanges variable need to be updated in the 
// InitializeRevisionChangeData method. 

// Summary:
//   Force ReCompile of upf files:                   Increment EVf_Revision (Needs Marketing Appoval)
//   Modify existing section or add new section:     Update releaseRevisionChanges data in InitializeRevisionChangeData method



void EVf_FlexFile::
InitializeRevisionChangeData()
{
    if (minorRevChangeData.size() > 0) return;

    // Add minor revision change data following this, for example if minor revision is now 1 because EVf_Vec_GWID changed to 
    // section revision 1, the following code would be added

    /*
    minorRevisionChangeData changeData(1);                                            // new minor revision number is 1
    changeData.GetSectionChanges().push_back(sectionChangeData(EVf_Vec_GWID, 1));     // caused by change in EVf_Vec_GWID to section revision 1
    minorRevChangeData.push_back(changeData);
    */

    
}



void EVf_FlexFile::
PresetSectionRevsions (const std::vector<int>& secRevs)
{
    releaseSectionRevs = secRevs;
    fileSectionRevs = secRevs;
}


void EVf_FlexFile::
InitialzeSectionRevsion ()
{
    // check to if initialized aleady, this will happen in the FlexRevisionSUT.
    if (releaseSectionRevs.size() > 0) return; 

    releaseSectionRevs.resize(EVf_LastSection_ID, 0);
    fileSectionRevs = releaseSectionRevs;
}



void EVf_FlexFile::
PresetRevisionChangeData(std::vector<minorRevisionChangeData> revChanges)
{
    minorRevChangeData = revChanges;
}

void EVf_FlexFile::
InitializeRevisionData()

{
    bool preInit  = true;
    if (releaseMajorRev == 0) {
        releaseMajorRev = UPFReleaseMajorRev;
        releaseMinorRev = 0;
        preInit = false;
    }
    InitialzeSectionRevsion();
    InitializeRevisionChangeData();
    int minorRevFromDef = UpdateReleaseSectionRevisions();
    if (preInit == false)
        releaseMinorRev = minorRevFromDef;
    
}


// update the UPFReleaseMinorRev based on the contents of the minorRevChangeData, and update the 
// releaseSectionRevs based on the contents of the minorRevChangeData. This is done so all the 
// needs to be done to update the revision is to add a record for the new revision in the 
// minorRevChangeData.

int EVf_FlexFile::
UpdateReleaseSectionRevisions()
{
    int releaseMinorRev = 0;
    std::vector<minorRevisionChangeData>::iterator revChangeIter;
    for (revChangeIter = minorRevChangeData.begin(); revChangeIter != minorRevChangeData.end(); revChangeIter++) {
        minorRevisionChangeData changeData = *revChangeIter;
        int minorRev = changeData.GetMinorRevision();
        if (minorRev > releaseMinorRev)
            releaseMinorRev = minorRev;
        std::vector<sectionChangeData> secChanges = changeData.GetSectionChanges();
        std::vector<sectionChangeData>::iterator secChangeIter;
        for (secChangeIter = secChanges.begin(); secChangeIter != secChanges.end(); secChangeIter++) {
            sectionChangeData secData = *secChangeIter;
            int sectid = secData.GetSectionId();
            if (sectid >= releaseSectionRevs.size())
                    releaseSectionRevs.resize(sectid+1, 0);
                // update the sectionRev based on the contents of the revChangeData;
                releaseSectionRevs[sectid] = secData.GetSectionRev();

        }
    }
    return releaseMinorRev;
}


void EVf_FlexFile::
CreateSectionIdToRevMap(std::map<std::vector<sectionChangeData>, int>& sectionChangeDataToRevMap)
{
    std::vector<minorRevisionChangeData>::iterator revChangeIter;
    for (revChangeIter = minorRevChangeData.begin(); revChangeIter != minorRevChangeData.end(); revChangeIter++) {
        minorRevisionChangeData minorChangeData = *revChangeIter;
        int minorRev = minorChangeData.GetMinorRevision();
        std::vector<sectionChangeData> secChanges = minorChangeData.GetSectionChanges();
        sectionChangeDataToRevMap[secChanges] = minorRev;
    }
}

int EVf_FlexFile::
GetMinorRevNumber()
{
    std::map <int, std::vector<sectionChangeData>> UPFRevNumLookup;
    std::map<std::vector<sectionChangeData>, int> sectionChangeDataToRevMap; 
    CreateSectionIdToRevMap(sectionChangeDataToRevMap);
    
    int rev = 0;
    std::map<std::vector<sectionChangeData>,int> ::iterator revIter;
    for (revIter = sectionChangeDataToRevMap.begin(); revIter != sectionChangeDataToRevMap.end(); revIter++) {
        std::vector<sectionChangeData> secChanges = revIter->first;
        // check to make sure all the sections that make this rev are used
        std::vector<sectionChangeData>::iterator secChangeIter;
        bool sectionsUsed = true;
        for (secChangeIter = secChanges.begin(); secChangeIter != secChanges.end() && sectionsUsed == true; secChangeIter++) {
            if (sectionIdUsed.find(secChangeIter->GetSectionId()) == sectionIdUsed.end()) {
                sectionsUsed = false;
            }
        }

        if (sectionsUsed) {
            // all the sections for this revision are used, now add a entry to the UPFRevNumLookup if it is the last definition
            // in minorRevChangeData object that contains these sections. (for exmaple if minor rev 1 is (sec1, rev1 and sec2 rev2)
            // and rev 4 is (sec1, rev2 and sec2 rev3), we only want to add the (sec1, rev2, sec2 rev3) entry to the list. To verify
            // this is the last entry, create objects using the releaseSectionRevs array to get the rev, if will contains the last
            // section rev found in the minorRevChangeData.
            std::vector<sectionChangeData> lastReleasesecChanges;
            
            for (secChangeIter = secChanges.begin(); secChangeIter != secChanges.end(); secChangeIter++) {
                
                sectionChangeData revSecData(secChangeIter->GetSectionId(), releaseSectionRevs[secChangeIter->GetSectionId()]);
                lastReleasesecChanges.push_back(revSecData);
            }
            
            if (lastReleasesecChanges == secChanges) {
                // add the sections to the UPFRevNumLookup
                UPFRevNumLookup[revIter->second] = lastReleasesecChanges;
                
                if (rev < revIter->second)			 
                    rev = revIter->second;			
            }
        }
    }
    
    if  (UPFRevNumLookup.size() > 0) {
        
        // write the rev number change data to the file
	EVf_RevisionChageData* revChangeData = new EVf_RevisionChageData((const std::map <int, std::vector<sectionChangeData>>*) &UPFRevNumLookup);
	MainToc->SubmitSection(revChangeData);
	delete revChangeData;
    }
    
    return rev;
}



EVf_RevisionChageData::
EVf_RevisionChageData(const std::map <int, std::vector<sectionChangeData>>* changeData):
    EVf_Section(EVf_RevisionChageData_ID),
    secChangeData((std::map <int, std::vector<sectionChangeData>>*)changeData)
    
{
}


EVf_RevisionChageData::
EVf_RevisionChageData(std::map <int, std::vector<sectionChangeData>>* changeData):
    EVf_Section(EVf_RevisionChageData_ID),
    secChangeData(changeData)

    
{
}


EVf_RevisionChageData::
~EVf_RevisionChageData()
    
{
}

int EVf_RevisionChageData::
FlexWrite()
    
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();                         // write the section header

    std::map <int, std::vector<sectionChangeData>>::iterator revIter;
    int numRecs = secChangeData->size();
    bytes_written += FLWriteInt32(numRecs);           // write the of minor revision records

    for (revIter = secChangeData->begin(); revIter != secChangeData->end(); revIter++) {
        int minorRev = revIter->first;
        bytes_written += FLWriteInt32(minorRev);      // write the minor rev number

        std::vector<sectionChangeData> revSecData = revIter->second;
        std::vector<sectionChangeData>::iterator secIter;
        int numSections = revSecData.size();
        bytes_written += FLWriteInt32(numSections);   // write the of records
        for (secIter = revSecData.begin(); secIter != revSecData.end(); secIter++) {
            bytes_written += FLWriteInt32(secIter->GetSectionId());      // write the sectionId
            bytes_written += FLWriteInt32(secIter->GetSectionRev());      // write the sectionRev
        }
    }

    return bytes_written;
}

int EVf_RevisionChageData::
FlexRead()
    
{
    int bytes_read = 0;
    bool containsDirs = false;
    EVf_Section::FlexRead();

    int numMinorRevs = 0;
    bytes_read += FLReadInt32(numMinorRevs); // read the number of minor revsions
    for (int minorRevIndex = 0; minorRevIndex < numMinorRevs; minorRevIndex++) {
        int minorRevNumber = 0;
        bytes_read += FLReadInt32(minorRevNumber); // read the number of minor revsions
        int numSectionRecs = 0;
        bytes_read += FLReadInt32(numSectionRecs); // read the number of minor revsions
        std::vector<sectionChangeData> secDataArray;
        for (int secRecIndex = 0; secRecIndex < numSectionRecs; secRecIndex++) {
            int sectionId = 0;
            int sectionRev = 0;
            bytes_read += FLReadInt32(sectionId); // read the sectionId
            bytes_read += FLReadInt32(sectionRev); // read the sectionRev
            sectionChangeData secData(sectionId, sectionRev);
            secDataArray.push_back(secData);
        }
        (*secChangeData)[minorRevNumber] = secDataArray;
    }

    return bytes_read;
    
}

void      EVf_RevisionChageData::
DebugDump(FILE*, unsigned int indent) const
    
{
}
  
  






