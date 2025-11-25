
#include <iostream>
#include <ostream>
#include <iomanip>
#include "MP_PVB.h"
#if !defined(STAND_ALONE)
    #include "support_lib/mp_digital/burst_support/MP_PatHwAccess.h"
    #include "support_lib/mp_digital/burst_support/MP_PatternExec.h"
    #include "support_lib/mp_digital/waveform_compiler_support/MP_WFCompiler.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#endif
#include "MP_PatternLV.h"
#include "UTLDigitalSupport.h"
#include <vector>

#include "config/phx_mp1/MP1Globals.h"
using namespace LTXC;
using namespace MP_VLD_STREAM;
using namespace std;

#include "MP_CRCCalc.h"
//#include "/vobs/dmd/system/include/common/CRCCalc.h"

const char* ev_Indent (int indent);

#if !defined(STAND_ALONE)
using namespace LTXC::PHX_MP1::SEG1::PAT;
bool MP_PatternLV::m_debugDumpVld = false;
bool MP_PatternLV::m_verifyPat = false;
bool MP_PatternLV::m_setOpcodeOperand = false;
#include <fstream>

extern bool LtxSoftwareUnitTest;
#endif
//#define DEBUG_MP_PATTERNLV    1

#define WORD_SIZE 32

// default to 800Mbit mode
int MP_PatternLV::m_NumWordsPer32 = 84;		// default to 800Mbit mode
int MP_PatternLV::chansPerChunk = 84;
int MP_PatternLV::ios_offset = 72;



MPRevNumber::
MPRevNumber():
    TSRevNumber()
    
{
    InitializeRevisionChangeData();
    InitializeSectionRevisions(MP_LAST_DATA_SECTION, MP_LAST_BLOCK_SECTION);
    UpdateReleaseSectionRevisions();

}

MPRevNumber::
~MPRevNumber()
    
{
}


void MPRevNumber::
InitializeRevisionChangeData()

{

    // Add revision change data following this, for example if revision is now 1 because MP_GLOBAL_DATA changed to 
    // section revision 1, the following revChangeDefs code would be added: Note  Each new revision will add an entry
    // to the revChangeDefs data (see the SetupRevisionDataForWrite method for more examples).

    /*
    TSRevChangeData changeData(1);                                                                      // new revision number is 1
    changeData.GetSectionChanges().push_back(TSsectChangeData(MP_GLOBAL_DATA, TSGlobalSection, 1));     // caused by change in MP_GLOBAL_DATA to changing to section revision 1
    revChangeDefs.push_back(changeData);
    */
}

void MPRevNumber::
ClearFileRevisions()
{
    filePatRevision = 0;
    fileBlockSectionRevs.clear();
    fileSectionRevs.clear();
    fileBlockSectionRevs.resize(MP_LAST_BLOCK_SECTION, 0);
    fileSectionRevs.resize(MP_LAST_DATA_SECTION, 0);
}


// Setup revision number info for unit test for writing the upf file (unit test API)
void MP_PatternLV::
SetupRevisionDataForWrite(int revNumberV)
{
    std::vector<TSRevChangeData> revChangeDefs;
    std::set<int> blkSectUsed;
    std::set<int> sectUsed;
    int MP_NEW_GLOBAL_SECT = MP_LAST_DATA_SECTION;
    int MP_NEW_GLOBAL_SECT2 = MP_LAST_DATA_SECTION+1;
    int MP_NEW_BLOCK_SECT = MP_LAST_BLOCK_SECTION;
    
    switch (revNumberV) {
      case 0: {
          // simulate an write data for a rev 1 file.  The file will be rev 1 if it contains the new section.
          
          // modify rev defintions for rev 1
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);

          // set the new section used, this will make the rev for this translation be 1.
          sectUsed.insert(MP_NEW_GLOBAL_SECT);
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);

          
      }
      break;

      case 1: {
          // simulate an write data for a rev 1 file.  The file will be rev 1 if it contains the new section.
          
          // modify rev defintions for rev 1
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);

          // do no set the new section used, this will make the rev for this translation be 0.
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
          
      }
      break;

      case 2: {
          // simulate an write data for a rev 2 file.  The file will be rev 2 if it contains  if it contains MP_WS_RPT_INDIRECT_DATA
          // or rev 1 if it contains the MP_NEW_GLOBAL_SECT section, or rev 0 otherwise.
          
          // modify rev defintions for rev 2
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(MP_INDIRECT_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for MP_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);

          // set the new section used, this will make the rev for this translation be 1 or 2 (2 if contains rpti).
          sectUsed.insert(MP_NEW_GLOBAL_SECT);
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

      case 3: {
          // simulate an write data for a rev 3 file.  The file will be 
          //   rev 3 if it contains  the MP_NEW_GLOBAL_SECT2
          //   rev 2 if it contains  the MP_INDIRECT_DATA
          //   rev 1 if it contains  the MP_NEW_GLOBAL_SECT1
          
          // modify rev defintions for rev 3
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(MP_INDIRECT_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for MP_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT2
          revChangeDefs.push_back(changeData3);

          // set the new section2 used, this will make the rev for this translation be 3.
          sectUsed.insert(MP_NEW_GLOBAL_SECT2);
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

      case 4: {
          // simulate an write data for a rev 3 file.  The file will be 
          //   rev 3 if it contains  the MP_NEW_GLOBAL_SECT2
          //   rev 2 if it contains  the MP_INDIRECT_DATA
          //   rev 1 if it contains  the MP_NEW_GLOBAL_SECT1
          
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(MP_INDIRECT_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for MP_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT2
          revChangeDefs.push_back(changeData3);

          // don set the new section2 used, this will make the rev for this translation be 2 if rpti or rev 0.
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }

      break;
      case 5: {
          // simulate an write data for a rev 6 file.  The file will be 
          //   rev 3 if it contains  the MP_NEW_GLOBAL_SECT2
          //   rev 6 if it contains  the MP_INDIRECT_DATA
          //   rev 1 if it contains  the MP_NEW_GLOBAL_SECT1
          //   rev 5 if it contains  the MP_SYNC_REF_USAGE_DATA


          // define change def data for rev 6
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(MP_INDIRECT_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for MP_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT2
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section MP_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                           // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(MP_ALIGN_REF_USAGE_DATA, TSGlobalSection, 1)); // caused by modifying section MP_ALIGN_REF_USAGE_DATA2 to rev 1
          revChangeDefs.push_back(changeData5);
          TSRevChangeData changeData6(6);                                                                           // new revision number is 6
          changeData6.GetSectionChanges().push_back(TSsectChangeData(MP_INDIRECT_DATA, TSGlobalSection, 2)); // caused by modifying the rev for MP_INDIRECT_DATA
          revChangeDefs.push_back(changeData6);

          // MPPat rev 3, MPRptIPat Rev 6, MPSubPat rev 5
          sectUsed.insert(MP_NEW_GLOBAL_SECT2);
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
      case 6: {
          // simulate an write data for a rev 6 file.  The file will be 
          //   rev 3 if it contains  the MP_NEW_GLOBAL_SECT2
          //   rev 6 if it contains  the MP_INDIRECT_DATA
          //   rev 1 if it contains  the MP_NEW_GLOBAL_SECT1
          //   rev 5 if it contains  the MP_SYNC_REF_USAGE_DATA


          // define change def data for rev 6
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(MP_INDIRECT_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for MP_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT2
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section MP_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                           // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(MP_ALIGN_REF_USAGE_DATA, TSGlobalSection, 1)); // caused by modifying section MP_ALIGN_REF_USAGE_DATA2 to rev 1
          revChangeDefs.push_back(changeData5);
          TSRevChangeData changeData6(6);                                                                           // new revision number is 6
          changeData6.GetSectionChanges().push_back(TSsectChangeData(MP_INDIRECT_DATA, TSGlobalSection, 2)); // caused by modifying the rev for MP_INDIRECT_DATA
          revChangeDefs.push_back(changeData6);

          // MPPat rev 4, MPRptIPat Rev 6, MPSubPat rev 5
          sectUsed.insert(MP_NEW_GLOBAL_SECT);
          blkSectUsed.insert(MP_NEW_BLOCK_SECT);
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

    }
}


// Setup revision number info for unit test for reading the upf file (unit test API)
void MP_PatternLV::
SetupRevisionDataForRead(int revNumberV)
{
    std::vector<TSRevChangeData> revChangeDefs;
    std::vector<int> releaseBlockSectionRevs;
    std::vector<int> releaseSectionRevs;
    std::set<int> blkSectUsed;
    std::set<int> sectUsed;

    int MP_NEW_GLOBAL_SECT = MP_LAST_DATA_SECTION;
    int MP_NEW_GLOBAL_SECT2 = MP_LAST_DATA_SECTION+1;
    int MP_NEW_BLOCK_SECT = MP_LAST_BLOCK_SECTION;

    switch (revNumberV) {
      case 0: {

          // define change def data for rev 4
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(MP_INDIRECT_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for MP_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT2
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section MP_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);

          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
      case 1: {
          // set the release to a release newer than the upf, Release revision is 6, reading files from 0, 1, 2, and 3

          // define change def data for rev 6
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(MP_INDIRECT_DATA, TSGlobalSection, 1)); // caused by modifying the rev for MP_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section MP_NEW_GLOBAL_SECT2
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(MP_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section MP_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                             // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(MP_ALIGN_REF_USAGE_DATA, TSGlobalSection, 1));   // caused by modifying section MP_ALIGN_REF_USAGE_DATA
          revChangeDefs.push_back(changeData5);
          TSRevChangeData changeData6(6);                                                                           // new revision number is 6
          changeData6.GetSectionChanges().push_back(TSsectChangeData(MP_INDIRECT_DATA, TSGlobalSection, 2)); // caused by modifying the rev for MP_INDIRECT_DATA
          revChangeDefs.push_back(changeData6);

          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
    }
}



void (*MP_PatternLV::testPort)(unsigned int *, unsigned int) = 0;

#if !defined(STAND_ALONE)
static utl_HWAttr &GetDigitalFilter(int hwType)
{
    static utl_HWAttr DigitalFilter;
    if ( DigitalFilter.GetNumHWTypes() == 0 ) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        static int const MP1HwType = PM->GetHardwareType(UTL_PHX_HWTYPE_MP1);
        DigitalFilter.Add(MP1HwType);

        if (hwType != MP1HwType)
            DigitalFilter.Add(MP1HwType);

        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

using namespace MP;

utl_HWAttr &GetMPDigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if ( DigitalFilter.GetNumHWTypes() == 0 ) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        int const mp1HwType = PM->GetHardwareType(UTL_PHX_HWTYPE_MP1);
        DigitalFilter.Add(mp1HwType);
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

#endif


// ***************************************************************************************
//     MP_PatternLVManager class
// ***************************************************************************************

MP_PatternLVManager* MP_PatternLVManager::pInstance = 0;    // static singleton pointer

    // TODO: Fix this
    #define MAX_SLOTS 100

MP_PatternLVManager::MP_PatternLVManager() : loadedSlots(MAX_SLOTS)
{
}

MP_PatternLVManager::~MP_PatternLVManager()
{
    for (std::vector<MP_PatternLV*>::iterator iter(patlvidArray.begin()); iter != patlvidArray.end(); ++iter) {
        if(*iter) {
            delete *iter;
        }
    }
    patlvidArray.clear();
    parallelPidArray.clear();
    scanPidArray.clear();
    pInstance = NULL;
}

MP_PatternLVManager * MP_PatternLVManager::Instance()
{
    if ( pInstance == NULL ) {
        pInstance = new MP_PatternLVManager();
        MP_PatternLV::Configure();		// configure based on OperationMode
    }
    return pInstance;
}

// get pointer to MP_PatternLV instance indexed by PatternLVID, or create one if missing
MP_PatternLV * MP_PatternLVManager::GetPatternLV(int plvid)
{
    if ( plvid < 0 )
        return NULL;

    // if plvid is beyond the array bounds, resize the array
    if ( plvid >= patlvidArray.size() )
        patlvidArray.resize(plvid + 1);


    // if needed, create an instance of DMD_PatternLV
    if (patlvidArray[plvid] == NULL) 
	{
	    UTLInstrPatVarSupport PatLV(plvid);
	    MP_PatternLV* patlv = new MP_PatternLV(plvid);
#if !defined(STAND_ALONE)
	    UTLSrcPatVarSupport srcPatlv = PatLV.GetSourcePatLV();
	    utl_IPinML iPins  = UTL_GetInternalPinML(srcPatlv.GetPins());
	    utl_HWAttr hwType = GetMPDigitalFilter();
	    iPins.SetFilter(hwType);
	    utl_IPinMLIter pinItr = iPins.Begin();
	    if (!pinItr.End()) 
		patlvidArray[plvid] = patlv;
	    else
		delete patlv;
#else
	    patlvidArray[plvid] = patlv;
#endif 
	}

    return patlvidArray[plvid];
}

// Returns the MP_PatternLV object for the patlvid, if one
// does not exist it is created even if there are no MP filtered
// pins (the tester contains MP baoards to the MP Translation).
MP_PatternLV * MP_PatternLVManager::
GetPatternLVForTranslation(int plvid)
{
    if ( plvid < 0 )
        return NULL;

    // if plvid is beyond the array bounds, resize the array
    if ( plvid >= patlvidArray.size() )
        patlvidArray.resize(plvid + 1);


    // if needed, create an instance of DMD_PatternLV
    if (patlvidArray[plvid] == NULL) 
	{
	    UTLInstrPatVarSupport PatLV(plvid);
	    MP_PatternLV* patlv = new MP_PatternLV(plvid);
	    patlvidArray[plvid] = patlv;
	}

    return patlvidArray[plvid];
}



// Store MP_PatternLV* indexed by pid
// replaces EV_TestProg::SetPatternPid (int pid, BaseStatusObj *pat)
void MP_PatternLVManager::SetParallelPatternPid(int pid, MP_PatternLV* MP_plv)
{
    if ( (pid >= 0) && (MP_plv != NULL) ) {

        // if pid is beyond the array bounds, resize the array
        if ( pid >= parallelPidArray.size() )
            parallelPidArray.resize(pid + 1);

        parallelPidArray[pid] = MP_plv;
        MP_plv->SetParallelPID(pid);
    }
}

// Clear MP_PatternLV* indexed by pid
// replaces EV_TestProg::SetPatternPid (int pid, BaseStatusObj *pat)
void MP_PatternLVManager::ResetParallelPatternPid(int pid)
{
    if ( (pid >= 0) && (pid < parallelPidArray.size())) {
        parallelPidArray[pid]->SetParallelPID(-1);
        parallelPidArray[pid] = NULL;
    }
}

MP_PatternLV *MP_PatternLVManager::GetParallelPatternPid(int pid)
{
   if ((pid >= 0) && (pid < parallelPidArray.size()))
       return parallelPidArray[pid];
   return NULL;
}

// Store MP_PatternLV* indexed by pid
// replaces EV_TestProg::SetPatternPid (int pid, BaseStatusObj *pat)
void MP_PatternLVManager::SetScanPatternPid(int pid, MP_PatternLV* MP_plv)
{
    if ( (pid >= 0) && (MP_plv != NULL) ) {

        // if pid is beyond the array bounds, resize the array
        if ( pid >= scanPidArray.size() )
            scanPidArray.resize(pid + 1);

        scanPidArray[pid] = MP_plv;
        MP_plv->SetScanPID(pid);
    }
}

// Clear MP_PatternLV* indexed by pid
// replaces EV_TestProg::SetPatternPid (int pid, BaseStatusObj *pat)
void MP_PatternLVManager::ResetScanPatternPid(int pid)
{
    if ( (pid >= 0) && (pid < scanPidArray.size())) {
        scanPidArray[pid]->SetScanPID(-1);
        scanPidArray[pid] = NULL;
    }
}

MP_PatternLV *MP_PatternLVManager::GetScanPatternPid(int pid)
{
   if ((pid >= 0) && (pid < scanPidArray.size()))
       return scanPidArray[pid];
   return NULL;
}

void MP_PatternLVManager::EnableSegmentLoading()
{
   for (int ii = 0; ii < loadedSlots.size(); ++ii) {
      loadedSlots[ii] = false;
   }
}

bool MP_PatternLVManager::IsSegmentToBeLoaded( int slot )
{
   if ( slot > 0 && slot < loadedSlots.size() ) {
      return ! loadedSlots[slot];
   }
   return false;
}

void MP_PatternLVManager::DisableSegmentLoading( int slot )
{
   if ( slot > 0 && slot < loadedSlots.size() ) {
      loadedSlots[slot] = true;
   }
}

// sbadalya 157757 05-26-2015
// remove the patternlv object from the manager and destruct
// the MP_PatternLV object.
void MP_PatternLVManager::
DeletePatternLV(unsigned int patlvid)
{
    if (patlvid >= 0 && patlvid < patlvidArray.size())
    {
        delete patlvidArray[patlvid];
        patlvidArray[patlvid] = NULL;
    }
}

//-----------------------------------------------------------------------------
// Return corresponding tester offset(s) for given source offset
// No extra vector microinstructions in Tornado so no differences in begin and end.
//-----------------------------------------------------------------------------
int MP_PatternLV::GetGenericDestOffset(int src_offset, int& destBeginOffset, int& destEndOffset)
{
    destBeginOffset = src_offset;
    destEndOffset = src_offset;
    return src_offset;
}

//-----------------------------------------------------------------------------
// Return corresponding source pattern offset for given tester pattern offset
//-----------------------------------------------------------------------------
int MP_PatternLV::GetGenericSourceOffset(int dest_offset, const UTLDigitalSlice& slice)
{
   int dataRatio = slice.GetDataRatio();
   return dest_offset/dataRatio;
}

//*************************************************************************************
//  MP_AlignRefUsage class
//*************************************************************************************

MP_AlignRefUsage::MP_AlignRefUsage()
{
}

MP_AlignRefUsage::~MP_AlignRefUsage()
{
    alignRefLocations.clear();
}

AlignMap &MP_AlignRefUsage::GetAlignRefLocations() 
{
    return alignRefLocations;
}

void MP_AlignRefUsage::AddAlignRefLoc(const char *alignRefName, int vectorOffset)
{
    std::string str(alignRefName);
    AlignMap::iterator alignRefIterator = alignRefLocations.find(str);
    if ( alignRefIterator != alignRefLocations.end() ) {
        std::vector<int>& locations = alignRefIterator->second;
        locations.push_back(vectorOffset);
    } else {
        std::vector<int> locations;
        locations.push_back(vectorOffset);
        alignRefLocations.insert(std::make_pair(str, locations));
    }
}

void MP_AlignRefUsage::Serialize(std::vector<int>& outData)
{
    int numAlignRefs = alignRefLocations.size();
    outData.push_back(numAlignRefs);
    AlignMap::iterator alignRefIterator;
    for ( alignRefIterator = alignRefLocations.begin(); alignRefIterator != alignRefLocations.end(); alignRefIterator++ ) {
        std::string str(alignRefIterator->first);
        const char *alignRefName = str.data();
	int alignRefNameLen = str.size();
        int numElements = (alignRefNameLen > 0) ? ((alignRefNameLen-1) / 4) +1 : 0;
        outData.push_back(numElements);

        if ( numElements > 0 ) {
            char arefname[numElements*4];
            memset(arefname, 0, sizeof(arefname));
            strcpy(arefname, alignRefName);
            int* alignRefNamePtr = (int*)arefname;
            for ( int index = 0; index < numElements; index++ )
                outData.push_back(alignRefNamePtr[index]);
        }

        std::vector<int>& locations = alignRefIterator->second;
        std::vector<int>::iterator locationsIter;
        int numLocations = locations.size();
        outData.push_back(numLocations);
        for ( locationsIter = locations.begin(); locationsIter != locations.end(); locationsIter++ ) {
            outData.push_back(*locationsIter);
        }
    }
}

void MP_AlignRefUsage::Deserialize(std::vector<int>& serializedData)
{
    int index = 0;
    int numAlignRefs = serializedData[index++];
    for ( int alignRefIndex = 0; alignRefIndex < numAlignRefs; alignRefIndex++ ) {
        int alignRefNameElements = serializedData[index++];
        if ( alignRefNameElements > 0 ) {
            char* arefname = (char*)&serializedData[index];
            std::string str(arefname);
            index += alignRefNameElements;
            int numOffsets = serializedData[index++];
            std::vector<int> offsets;
            for ( int offsetIndex = 0; offsetIndex < numOffsets; offsetIndex++ )
                offsets.push_back(serializedData[index++]);

            alignRefLocations.insert(std::make_pair(str, offsets));
        }
    }
}

void MP_AlignRefUsage::
DebugDump(FILE* fout, int indent)
{
    fprintf (fout, "%s******DebugDump of AlignRefUsage****** \n",  EV_NS(ev_Indent(indent)));
    int num_alignrefs = alignRefLocations.size();
    fprintf (fout, "%sNumber of AlignRefs = %d \n",  EV_NS(ev_Indent(indent)), num_alignrefs);
    AlignMap::iterator align_ref_iterator;
    int alignref_index = 0;
    for (alignref_index = 0,  align_ref_iterator = alignRefLocations.begin(); align_ref_iterator != alignRefLocations.end(); align_ref_iterator++, alignref_index++) {
        std::string alignref_name(align_ref_iterator->first);
        std::vector<int>& locations = align_ref_iterator->second;
        int num_locations = locations.size();

        fprintf(fout, "%sAlignRef[%d] = %s, num_locations = %d \n",  EV_NS(ev_Indent(indent+1)), alignref_index, alignref_name.c_str(), num_locations);
        std::vector<int>::iterator locations_it;
        int location_index= 0;
        for (location_index = 0, locations_it = locations.begin(); locations_it != locations.end(); locations_it++, location_index++) {
            fprintf(fout, "%sLocation[%d] = %d \n",  EV_NS(ev_Indent(indent+2)), location_index, *locations_it);
        }
    }
    fprintf (fout, "\n");
}

/***********************************************************************************************/
MP_RptIUsage::MP_RptIUsage()
{

}


MP_RptIUsage::MP_RptIUsage(std::map<unsigned int, std::vector<int> > rptiTable)
{ 
    for (std::map<unsigned int, std::vector<int> >::iterator iter = rptiTable.begin(); 
             iter != rptiTable.end(); iter++) 
    {
        std::vector<int> locs = iter->second;
        rptILocations.insert(std::make_pair(iter->first, locs));
    }
}

MP_RptIUsage::~MP_RptIUsage()
{
    rptILocations.clear();
    repeats.clear();
}


const std::map<unsigned int, std::vector<int> > &MP_RptIUsage::GetRptIUsage() const
{
    return rptILocations;
}

void MP_RptIUsage::ClearRptIUsage()
{
    rptILocations.clear();
    repeats.clear();
}

unsigned int MP_RptIUsage::GetNumOfRptIUsage()
{
    return rptILocations.size();
}

//  Used both for only new entries.
//  The map key is the rptValue and the mapped value is a vector containing all the locations
//  where the rptValue has been found.  The entryIndex is the size of the map which 
//  is limited to 1k by hardware.
bool MP_RptIUsage::AddRptIEntry(unsigned int rptValue, int vectorOffset, unsigned int *entryIndex)
{
    bool status = true;
    *entryIndex = 1024;  // sentinal value -it should never be bigger then 1023
    std::map<unsigned int, std::vector<int> >::iterator rptIIterator;

    // now try and find the repeat value in the map
    rptIIterator = rptILocations.find(rptValue);
    if (rptIIterator != rptILocations.end() ) {  
        // We found the rptValue so now add the location if necessary
        std::vector<int> & locations = rptIIterator->second;

        bool skipVecLocSet = false;
        for (int i = 0; i < locations.size(); i++) {
            if (locations[i] == vectorOffset) {
                skipVecLocSet = true;
                break;
            }
        }
        if (!skipVecLocSet) {
            locations.push_back(vectorOffset);    // add the next vector location 
        } 

        // Now look for the local index to use as the operand
        for (int ii = 0; ii < repeats.size(); ii++) {
            if (repeats[ii] == rptValue)  {
                *entryIndex = ii;
                break;
            }
        }
        if (*entryIndex == 1024) {
            status = false;
        } 
    }    
    else {
        if (rptILocations.size() == (MP_RPTI_LOOKUP_LEN) ) {
            char buf[1024];
            sprintf(buf, "Exceeded maximum number of repeat counts greater then 2^20.  This occurred at vector location <%d> for value <%d>. Reduce number of large repeat values and continue.", vectorOffset, rptValue);
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, buf);
            status = false;
        } 
        else {
            std::vector<int> locations;
            locations.push_back(vectorOffset);
            rptILocations[rptValue] = locations;
            int loc = -1;
            for (int ii = 0; ii < repeats.size(); ii++) { 
                if (repeats[ii] < 1) {  // reuse a location that has been cleared
                    loc = ii;
                    repeats[loc] = rptValue;
                }
            }
            if (loc == -1) {  // no empty locations found so just add it to the vector.
                repeats.push_back(rptValue);
                loc = repeats.size() - 1;
            }
            *entryIndex = loc;
        }      
    }
    return status;
}

//  Remove the vector address from the mapped vector information and if the data structure
//  size goes to 0 then remove the rptValue entry in the map as well.
//  is limited to 1k by hardware.
bool MP_RptIUsage::RemoveRptIEntry(unsigned int rptvalue, unsigned int vectorAddr)
{
    bool status = true;
    std::map<unsigned int, std::vector<int> >::iterator rptIIterator;

    bool eraseRpt = false;
    bool eraseVecLoc = false;
    for (rptIIterator = rptILocations.begin(); rptIIterator != rptILocations.end(); rptIIterator++)
    {
        std::vector<int> vecLocs = rptIIterator->second;
        std::vector<int>::iterator pos;
        for (pos = vecLocs.begin(); pos != vecLocs.end(); pos++) {
            if (*pos == vectorAddr) {
                eraseVecLoc = true;
                break;
            }
        }
        if (eraseVecLoc) { 
            vecLocs.erase(pos);
        }
        else {
            status = false;  // didn't find it to erase
        }
        if (vecLocs.empty()) { 
            eraseRpt = true;
            break;
        }
    }
    if (eraseRpt) {
        rptILocations.erase(rptIIterator);  // removed it form the map
        for (int ii = 0; ii < repeats.size(); ii++) {  // remove it from the repeats list
            if (repeats[ii] == rptvalue) 
                repeats[ii] = 0;  // clear out entry for reuse
        }
    }
    return status;
} 
#define debugRptI 0
void MP_RptIUsage::SerializeRptI(std::vector<unsigned int>& outData)
{
    if (debugRptI) fprintf(stderr, "Serialize data:\n");
    unsigned int numIRepeats = rptILocations.size();  
    if (debugRptI) fprintf(stderr, "    numIRepeats: %d \n", numIRepeats);
    outData.push_back(numIRepeats);  // number of unique repeat values that qualify for RPTI opcode
    std::map<unsigned int, std::vector<int> >::iterator rptIIterator;

    for ( rptIIterator = rptILocations.begin(); rptIIterator != rptILocations.end(); rptIIterator++) {
        unsigned int rptValue = rptIIterator->first;
        outData.push_back(rptValue);   // one of the unqiue repeat values
        if (debugRptI) fprintf(stderr, "       rptValue: %u \n", rptValue);

        std::vector<int> &vecLocations = rptIIterator->second;
        int numElements = vecLocations.size();
        outData.push_back(numElements);  // number of vectors that saw this unique repeat value
        if (debugRptI) fprintf(stderr, "       numLocs: %d \n", numElements);
    
        if (numElements > 0) {
            for (int j = 0; j < numElements; j++) {
                outData.push_back(vecLocations[j]);  // list of each vector address where this unique value was seen.
                if (debugRptI) fprintf(stderr, "       locations: %d = %d\n", j, vecLocations[j]);
            }
        }
        if (debugRptI) fprintf(stderr, "\n");
    }
    int repeatSize = repeats.size();
    outData.push_back(repeatSize);
    if (debugRptI) fprintf(stderr, "RepeatToIndex size: %d \n", repeatSize);
    for (int i = 0; i < repeatSize; i++) {
        outData.push_back(repeats[i]);
        if (debugRptI) fprintf(stderr, "RepeatValue[%d] =  %u \n", i, repeats[i]);
    }
}

void MP_RptIUsage::DeserializeRptI(std::vector<unsigned int>& serializedData)
{
    repeats.clear();
    rptILocations.clear();
    int index = 0;
    if (debugRptI) fprintf(stderr, "Deserialize data:\n");
    int numIRepeats = serializedData[index++];
    if (debugRptI) fprintf(stderr, "    numIRepeats: %d \n", numIRepeats);
    for (int rptIndex = 0; rptIndex < numIRepeats; rptIndex++) { 
        int rptIValue = serializedData[index++];
        if (debugRptI) fprintf(stderr, "       rptValue: %u \n", rptIValue);
        int numElements = serializedData[index++];
        if (debugRptI) fprintf(stderr, "       numLocs: %d \n", numElements);
        if (numElements > 0) {
            std::vector<int> offsets;
            for (int vecLocIndex = 0; vecLocIndex < numElements; vecLocIndex++) {
                if (debugRptI) fprintf(stderr, "       locations: %d \n", serializedData[index]);
                offsets.push_back(serializedData[index++]);
            }
            rptILocations.insert(std::make_pair(rptIValue, offsets));
        }
    }
    int repeatListSize = serializedData[index++];
    if (debugRptI) fprintf(stderr, "RepeatToIndex size: %d \n", repeatListSize);
    for (int i = 0; i < repeatListSize; i++) {
        if (debugRptI) fprintf(stderr, "RepeatValue[%d] =  %u \n", i, serializedData[index]);
        repeats.push_back(serializedData[index++]);
    }
}

void MP_RptIUsage::DebugDump(FILE* file, int indent)
{
    fprintf(file, "%s******DebugDump of RptIUsage***** \n", EV_NS(ev_Indent(indent)));
    int numIRepeats = rptILocations.size();
    fprintf(file, "%sNumber of Repeat Indirect values = %d \n", EV_NS(ev_Indent(indent)), numIRepeats);
    std::map<unsigned int, std::vector<int> >::iterator rptIIterator;
    int rptIndex;
    for ( rptIndex = 0, rptIIterator = rptILocations.begin(); rptIIterator != rptILocations.end(); rptIIterator++, rptIndex++) {
        unsigned int rptValue = rptIIterator->first;
        std::vector<int>& locations = rptIIterator->second;
        int numLocations = locations.size();
        
        fprintf(file, "%sRPTi[%d] = %u, num_locations = %d \n", EV_NS(ev_Indent(indent+1)), rptIndex, rptValue, 
            numLocations);

        std::vector<int>::iterator locationsIt;
        int locationIndex = 0;
        for (locationIndex = 0, locationsIt = locations.begin(); locationsIt != locations.end(); locationsIt++, locationIndex++) {
            fprintf(file, "%sLocation[%d] = %d \n", EV_NS(ev_Indent(indent+2)), locationIndex, *locationsIt);
        }
    }
    int repeatSize = repeats.size();
    for (int k = 0; k < repeatSize; k++) {
        fprintf(file, "%sIndex Lookup Values for repeats[%d] =  %u \n", EV_NS(ev_Indent(indent+1)), k, repeats[k]);
    }
    fprintf(file, "\n");
}


//**********************************************************************************
//     MP_InstrDataRec
//**********************************************************************************

MP_InstrDataRec::MP_InstrDataRec()
{
    microInstr = 0;
    srcVecId = 0;
    instrFlags = MPInstNoFlags;
}

MP_InstrDataRec::MP_InstrDataRec(unsigned int microInst, unsigned int condMicroInst, unsigned int operand, unsigned int vectorIdx)
{
    microInstr = 0;
    instrFlags = MPInstNoFlags;
    SetOpcode(microInst);
    SetCondition(condMicroInst);
    SetOperand(operand);
    srcVecId = vectorIdx;
}

MP_InstrDataRec::MP_InstrDataRec(uint32_t microInst, unsigned int srcVecIndex)
{
    microInstr = microInst;
    srcVecId = srcVecIndex;
    instrFlags = MPInstNoFlags;
}

MP_InstrDataRec::~MP_InstrDataRec()
{
}

void MP_InstrDataRec::Clear()
{
    microInstr = 0;
    srcVecId = 0;
    instrFlags = MPInstNoFlags;
}

/******************************************************************************
 * Function : Save
 * Description : Save current micro instruction to user specified buffer. 
 * Parameter :
 *   buf (inout) : pointer to user specified buffer
 * Return : N/A
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
void MP_InstrDataRec::Save(unsigned int*& buf) const
{
    *buf = microInstr;
    buf++;
    *buf = (int)instrFlags;
    buf++;
}

/******************************************************************************
 * Function : Load
 * Description : Load micro instruction from user specified buffer. 
 * Parameter :
 *   buf (inout) : pointer to user specified buffer
 * Return : N/A
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
void MP_InstrDataRec::Load(unsigned int*& buf)
{
    microInstr = *buf;       
    buf++;
    instrFlags = (MP_InstFlags_t)*buf;
    buf++;
}

void MP_InstrDataRec::SetVectorId(unsigned int vecId)
{
    srcVecId = vecId;
}

/******************************************************************************
 * Function : GetOpcFieldValue
 * Description : Get micro instruction for the bit fields whose range is
 *              specified with 0 based start and stop index.
 * Parameter :
 *   start(in) : start bit field index for the value to set
 *   stop(in) : stop bit field index for the value to set
 *   pValue(out) : pointer to the returned opcode field value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
*****************************************************************************/
bool MP_InstrDataRec::GetOpcFieldValue(unsigned int start, unsigned int stop, unsigned int * pValue)
{
    *pValue = 0;
    if ( (start >= MSB_BIT_MASK) || (stop >= MSB_BIT_MASK) || (start > stop) ) {
        return false;
    } else {
        uint32_t value = microInstr;
        value = (value >> start);
        uint32_t  mask = 0;
        for ( unsigned int i = 0; i < (stop - start + 1); i++ ) {
            mask = SetBit(mask, i);
        }
        value = value & mask;
        if ( value > MP_MAX_32_BIT_VALUE )
                return false;
        else
                *pValue = (unsigned int)(value);
        return true;
    }
}

/******************************************************************************
 * Function : SetOpcFieldValue
 * Description : Set micro instruction with the specified <value>. The bit fields
 *              for the <value> are defined with 0 based <start> and <stop> index.
 * Parameter :
 *   start      : start bit field index for the value to set
 *   stop       : stop bit field index for the value to set
 *   value      : value to set for the specified field
 * EUT : N/A
 * HUT : N/A
*****************************************************************************/
bool MP_InstrDataRec::SetOpcFieldValue(unsigned int start, unsigned int stop, unsigned int value)
{
   uint32_t one = 1;
    if ( (start >= MSB_BIT_MASK) || (stop >= MSB_BIT_MASK) || (start > stop) ) {
        return false;
    } else {
        // validate the value range
        if ( value > (one << (stop-start+1)) )
            return false;

        uint32_t mask = MP_MAX_32_BIT_VALUE;
        // create a clear bit field mask
        for ( int i = start; i <= stop; i++ ) {
            mask = mask & ClearBit((uint32_t)MP_MAX_32_BIT_VALUE, i);
        }

        microInstr = ((uint32_t)((uint32_t)value << start)) | (microInstr & mask);
        return true;
    }
}


/******************************************************************************
 * Function : GetFailCaptureCtrl
 * Description : Get the fail capture of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned fail capture value
 * Return : True if set. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool MP_InstrDataRec::GetFailCaptureCtrl(unsigned int *pValue)
{
    return GetOpcFieldValue(FAIL_CAP_CTRL_START_BIT_MASK, DATA_CAP_CTRL_START_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : SetFailCaptureCtrl
 * Description : Set the fail capture on the current micro instruction.
 * Parameter :
 *   value(in) : Fail capture value to set
 * Return : True if set. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool MP_InstrDataRec::SetFailCaptureCtrl(unsigned int value)
{
    return SetOpcFieldValue(FAIL_CAP_CTRL_START_BIT_MASK, DATA_CAP_CTRL_START_BIT_MASK - 1, value);
}


/******************************************************************************
 * Function : GetOperand
 * Description : Get the operand of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned operand value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool MP_InstrDataRec::GetOperand(unsigned int *pValue)
{
    return GetOpcFieldValue(OPERAND_START_BIT_MASK, FAIL_CAP_CTRL_START_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : SetOperand
 * Description : Set the operand on the current micro instruction.
 * This method clears bits 0 through 23 before setting operand in bits 0-19. 
 * Most of the time the bits for FC (20-21) and DC (bits 22-23) should be zero.
 * But if you are building up a micro instruction that needs to have FC or DC 
 * set to something other than zero you will want to call SetOperand() first and 
 * then set the FC or DC bits using their methods.  Otherwise the call to 
 * SetOperand() will zero out bits 20-23.
 * Parameter :
 *   value(in) : operand value to set
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool MP_InstrDataRec::SetOperand(unsigned int value)
{
    return SetOpcFieldValue(OPERAND_START_BIT_MASK,  FAIL_CAP_CTRL_START_BIT_MASK - 1, value);
}

/******************************************************************************
 * Function : GetOpcode
 * Description : Get the opcode of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned opcode value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool MP_InstrDataRec::GetOpcode(unsigned int *pValue)
{
    return GetOpcFieldValue(OPCODE_START_BIT_MASK, CONDITION_START_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : SetOpcode
 * Description : Set the opcode on the current micro instruction.
 * Parameter :
 *   value(in) : opcode value to set
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool MP_InstrDataRec::SetOpcode(unsigned int value)
{
    return SetOpcFieldValue(OPCODE_START_BIT_MASK, CONDITION_START_BIT_MASK - 1, value);
}

/******************************************************************************
 * Function : GetCondition
 * Description : Get the opcode condition of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned opcode condition value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool MP_InstrDataRec::GetCondition(unsigned int *pValue)
{
    return GetOpcFieldValue(CONDITION_START_BIT_MASK, MSB_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : SetCondition
 * Description : Set the opcode condition on the current micro instruction.
 * Parameter :
 *   value(in) : opcode condition value to set
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool MP_InstrDataRec::SetCondition(unsigned int value)
{
    return SetOpcFieldValue(CONDITION_START_BIT_MASK, MSB_BIT_MASK - 1, value);
}

/******************************************************************************
 * Function : GetDataCaptureCtrl
 * Description : Get the data capture control setting of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned data capture control setting value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool MP_InstrDataRec::GetDataCaptureCtrl(unsigned int *pValue)
{
    return GetOpcFieldValue(DATA_CAP_CTRL_START_BIT_MASK, OPCODE_START_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : SetDataCaptureCtrl
 * Description : Set the data capture control on the current micro instruction.
 * Parameter :
 *   value(in) : data capture control value to set
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool MP_InstrDataRec::SetDataCaptureCtrl(unsigned int value)
{
    return SetOpcFieldValue(DATA_CAP_CTRL_START_BIT_MASK, OPCODE_START_BIT_MASK - 1, value);
}

bool MP_InstrDataRec::ContainsMatchPipeline()
{
    return ((instrFlags & MPInstMatchPipeline) == MPInstMatchPipeline);
}

void MP_InstrDataRec::
SetContainsMatchPipelineFlag(bool value)
{
    instrFlags = (MP_InstFlags_t)(instrFlags | MPInstMatchPipeline);
}




//****************************************************************
//    MP_InstrData class
//****************************************************************

MP_InstrData::MP_InstrData(unsigned int size)
{
    records.reserve(size);
}

MP_InstrData::~MP_InstrData()
{
    records.clear();
}



// Change the last record.  The last record has to have a simple
// INC instruction otherwise we are going to destroy the last
// micro instruction.  Don't do the change if that is the case.
// Jump, conditional Jump, loop end all require moving the
// micro instruction to the previous vector so we need this method.
// This method is only built to change up to two of the last instructions.
// If num_instructions is 2 then this means that the micro instruction we are
// translating requires both the second to the last vector and the last
// vector change micro instructions.  The first time this is called for the
// second to the last vector, that vector info will be replaced correctly and
// the next to the last vector will be replace temporarily with an INC instruction.
// A second call is required to do the change for the last vector.
bool MP_InstrData::ChangeLastElement(unsigned int microInst, unsigned int condMicroInst, unsigned int operand, unsigned int vectorIdx, int numInstructions)
{
   bool status = false;
    unsigned int changeVectorIdx = records.size() - numInstructions;
    if (changeVectorIdx < 0) return status;

    MP_InstrDataRec& instrRec = records[changeVectorIdx];
    unsigned int origOpcode;
    if (instrRec.GetOpcode(&origOpcode) && origOpcode != Inc)
	// can only modify an Inc opcode to a new type
	return status;

    instrRec.SetOpcode(microInst);
    instrRec.SetOperand(operand);
    instrRec.SetCondition(condMicroInst);
    status = true;
    return status;
}



void MP_InstrData::Serialize(unsigned int *buf, bool bWrite)
{
    unsigned int i;
    std::vector<MP_InstrDataRec>::const_iterator it;
    if ( bWrite == true ) { //WRITE
        *buf = records.size();
        buf ++;
        for ( it = records.begin(); it != records.end(); it++ ) {
            it->Save(buf);
        }
        records.clear();
    } else { // READ
        unsigned int elemCount = *buf;
        buf++;
        records.clear();
        records.reserve(elemCount);
        for ( i = 0; i < elemCount; ++i ) {
            MP_InstrDataRec tmp;
            tmp.Load(buf);
            records.push_back(tmp);
        }
    }
}

MP_InstrDataRec& MP_InstrData::operator[] (int vectorId)
{
    return records[vectorId];
}

unsigned int MP_InstrData::GetBufSize()
{
    return (2*sizeof(uint32_t)*records.size() + sizeof(unsigned int) );
}

void MP_InstrData::Print()
{
    int i;
    printf( "Translated Micro Instructions :\n ");

    for ( i = 0; i < records.size(); i++ ) {
        unsigned int opcode, operand, cond;
        records[i].GetOpcode(&opcode);
        records[i].GetCondition(&cond);
        records[i].GetOperand(&operand);
        printf("Instr: %10u, CondInstr: %10u, Operand: %10u\n ", opcode, cond, operand);

        //unsigned int tset;
        //records[i].GetTimeSet(&tset);
        //printf("TimeSet: %10u\n ", tset);

        unsigned int failCpt;
        records[i].GetFailCaptureCtrl(&failCpt);
        printf("Fail Capture (FC): %10u\n", failCpt ) ;

        unsigned int dcCtrl;
        records[i].GetDataCaptureCtrl(&dcCtrl);
        printf("Data Capture (DC): %10u\n ", dcCtrl);

        bool contiansMatchPipeline = records[i].ContainsMatchPipeline();
        printf ("Contains MatchPipeline\n");
    }
}

MP_GlobalData::MP_GlobalData()
{
    matchVectorLoc.reserve(10);
    matchVectorRpt.reserve(10);
    matchVectorCount = 0;
    stopVectorLoc.reserve(10);
    stopVectorCount = 0;
    stopFailVectorLoc.reserve(20);
    stopFailVectorCount = 0;
    captureVectorLoc.reserve(10);
    captureVectorCount = 0;
    missingCaptureData = 0;
    missingFlagData = 0;
    bytesRead = 0;
    flags.Clear();
}

MP_GlobalData::~MP_GlobalData()
{
    clear();
}


void MP_GlobalData::clear()
{
    matchVectorLoc.clear();
    matchVectorRpt.clear();
    matchVectorCount = 0;
    stopVectorLoc.clear();
    stopVectorCount = 0;
    stopFailVectorLoc.clear();
    stopFailVectorCount = 0;
    captureVectorLoc.clear();
    captureVectorCount = 0;
    missingCaptureData = 0;
    missingFlagData = 0;
    bytesRead = 0;
    flags.Clear();
}

void MP_GlobalData::AddMatchVector(unsigned int location, unsigned int repeatValue)
{
    matchVectorLoc.push_back(location);
    matchVectorRpt.push_back(repeatValue);
    matchVectorCount++;
}

void MP_GlobalData::AddStopVector(unsigned int location)
{
    stopVectorLoc.push_back(location);
    stopVectorCount++;
}
void MP_GlobalData::AddStopFailVector(unsigned int location)
{
    stopFailVectorLoc.push_back(location);
    stopFailVectorCount++;
}

void MP_GlobalData::AddStopKAVector(unsigned int location)
{
    stopKAVectorLoc.push_back(location);
    stopKAVectorCount++;
}

void MP_GlobalData::AddCaptureVector(unsigned int location)
{
    captureVectorLoc.push_back(location);
    captureVectorCount++;
}


unsigned int MP_GlobalData::GetBufSize()
{
    // matchVector loc data + matchVector rpt data + stopVector data + captureVec data + matchVector count + stopVector count + captureVector count + flag + loopStartMap.size() grand total
    int totalSize = (2 * (sizeof(int)*matchVectorCount)) + ((sizeof(unsigned int)*stopVectorCount) + (sizeof(unsigned int)*captureVectorCount) + (4 + 1) * sizeof(unsigned int));
    totalSize +=  loopStartMap.size() * 8 + 4;
    return totalSize;
}

// Write or read data to/from specified buffer based on bWrite boolean value
void MP_GlobalData::Serialize(unsigned int *buf, bool bWrite)
{
    int i;
    std::vector<int>::const_iterator it;
    std::map<unsigned int, unsigned int>::const_iterator lm;

    if ( bWrite == true ) { //WRITE
        // 4 = accounting for the individual counts which also need to be written.
        // 1 = flag value
        int totalCount = matchVectorCount + stopVectorCount + captureVectorCount + ( loopStartMap.size() * 2 ) + 4 + 1;
        memcpy(buf, &totalCount, sizeof(unsigned int));
        buf ++;

        // Process match vector info
        *buf = matchVectorCount;
        buf++;
        for ( it = matchVectorLoc.begin(); it != matchVectorLoc.end(); ++it )
        {
            *buf = *it;
            buf++;
        }
        for (it = matchVectorRpt.begin(); it != matchVectorRpt.end(); ++it )
        {
            *buf = *it;
            buf++;
        }

        // Process stop vector info
        *buf = stopVectorCount;
        buf ++;
        for ( it = stopVectorLoc.begin(); it != stopVectorLoc.end(); it++ ) {
            *buf = *it;
            buf++;
        }

        // Process capture vector info
        *buf = captureVectorCount;
        buf ++;
        for ( it = captureVectorLoc.begin(); it != captureVectorLoc.end(); it++ ) {
            *buf = *it;
            buf++;
        }
        *buf = flags.all;
        buf++;

        // loopMap data
        *buf = loopStartMap.size() * 2;
        buf++; 
        for ( lm = loopStartMap.begin(); lm != loopStartMap.end(); lm++ ) {
            *buf = lm->first;
            buf++;
            *buf = lm->second;
            buf++;
        }
    } else { // READ
        matchVectorCount = 0;
        stopVectorCount = 0;
        captureVectorCount = 0;
        int totalCount = 0;
        memcpy(&totalCount, buf, sizeof(unsigned int));
        buf++;
        int bytesRead = sizeof(unsigned int);

        // Read Match data
        matchVectorLoc.clear();
        matchVectorRpt.clear();

        matchVectorCount = *buf;
        buf++;
        matchVectorLoc.reserve(matchVectorCount);
        matchVectorRpt.reserve(matchVectorCount);
        for ( i = 0; i < matchVectorCount; i++ ) {
                matchVectorLoc.push_back(*buf);
             buf++;
        }
        for ( i = 0; i < matchVectorCount; i++ ) {
                matchVectorRpt.push_back(*buf);
             buf++;
        }
        bytesRead = bytesRead + ((matchVectorCount * 2 * sizeof(unsigned int)) + sizeof(unsigned int));

        // Read Stop data
        stopVectorLoc.clear();
        stopVectorCount = *buf;
        buf++;
        stopVectorLoc.reserve(stopVectorCount);
        for ( i = 0; i < stopVectorCount; i++ ) {
            stopVectorLoc.push_back(*buf);
            buf++;
        }
        bytesRead = bytesRead + ((stopVectorCount * sizeof(unsigned int)) + sizeof(unsigned int));

        // Read capture data
        // Checking for backward binary compatiblity for Layne - spr 129995.
        // This code can be removed when we go to alpha release.
        captureVectorLoc.clear();
        captureVectorCount = *buf;
        buf++;
        captureVectorLoc.reserve(captureVectorCount);
        for ( i = 0; i < captureVectorCount; i++ ) {
                captureVectorLoc.push_back(*buf);
                buf++;
        }
        bytesRead = bytesRead + ((captureVectorCount * sizeof(unsigned int)) + sizeof(unsigned int));

        // Read flag settings if it is in the database
        flags.all = *buf;
        bytesRead = bytesRead + sizeof(unsigned int);
        buf++;

        // read loopStartMap
        unsigned int loopStartMapSize = *buf;
        loopStartMap.clear();
        buf++;
        bytesRead = bytesRead + sizeof(unsigned int);
        for ( int ii = 0; ii < ( loopStartMapSize / 2 ); ii++) {
           unsigned int first = *buf++;
           loopStartMap.insert( std::pair<unsigned int, unsigned int>( first, *buf++ ) );
           bytesRead = bytesRead + sizeof(unsigned int) + sizeof(unsigned int);
        }

#ifdef DEBUG_MP_PATTERNLV
        std::cout << "# of bytes read = " << bytesRead << std::endl;
        // TODO: display buffer
#endif
        }
}


void MP_GlobalData::DebugDump(FILE* file, int indent)
{
    int i;
    fprintf(file, "\n");
    fprintf(file, "%s******DebugDump of Global Instrument Data******\n", EV_NS(ev_Indent(indent)));

    fprintf(file, "%sNumMatchVectors = %d \n", EV_NS(ev_Indent(indent+2)), matchVectorCount);
    for ( i = 0; i < matchVectorCount; i++ )
        fprintf(file, "%sMatchVector[%d]: Location %10u, RepeatValue = %10u\n ", EV_NS(ev_Indent(indent+4)), i, matchVectorLoc[i], matchVectorRpt[i]);

    fprintf (file, "%sNumStopVectors = %d \n", EV_NS(ev_Indent(indent+2)), stopVectorCount);
    for ( i = 0; i < stopVectorCount; i++ )
        fprintf(file,"%sStopVector[%d]: Location = %10u\n ", EV_NS(ev_Indent(indent+3)), i, stopVectorLoc[i]);

    fprintf (file, "%sNumCaptureVectors = %d \n", EV_NS(ev_Indent(indent+2)), captureVectorCount);
    for ( i = 0; i < captureVectorCount; i++ )
        fprintf(file, "%sCaptureVector[%d]: Location = %10u\n ", EV_NS(ev_Indent(indent+4)),i, captureVectorLoc[i]);


    fprintf (file, "%sMPFlag = %d \n", EV_NS(ev_Indent(indent+2)), flags.all);
    if ( flags.all != 0 ) {
        unsigned int i;
        i = 1 << (sizeof(flags.all) * 8 - 1);
        fprintf(file, "     ");
        while ( i > 0 ) {
            if (flags.all & i)
                fprintf(file, "1");
            else
                fprintf(file, "0");
            i >>= 1;
        }
        fprintf(file,"\n");
    }
    std::map<unsigned int, unsigned int>::const_iterator lm;
    if (!loopStartMap.empty()) {
        fprintf (file, "%sNumLoops = %zd \n", EV_NS(ev_Indent(indent+2)), loopStartMap.size());
        int i = 0;
        for ( lm = loopStartMap.begin(); lm != loopStartMap.end(); lm++, i++ ) {
            fprintf(file,"%sLoopStart[%d]: Location = %10u\n", EV_NS(ev_Indent(indent+3)), i, lm->first);
            fprintf(file,"%sLoopEnd[%d]: Location = %10u\n ", EV_NS(ev_Indent(indent+3)), i, lm->second);
        }
    }
    fprintf(file, "%s******End of DebugDump of Global Instrument Data******\n", EV_NS(ev_Indent(indent)));
}

#if !defined(STAND_ALONE)
//******************************************************************************************
//  class MP_ucVld -- uncompressed VectorLoadData
//******************************************************************************************
class MP_ucVld
{
public:
    MP_ucVld( MP_VLD_STREAM::VLD_STREAM_KEYWORD type, unsigned int phyAddr, LTXC::Core::Resource rsrc);
    ~MP_ucVld();
    void init( MP_VLD_STREAM::VLD_STREAM_KEYWORD type, unsigned int phyAddr, LTXC::Core::Resource rsrc);
    void addData( unsigned int data );
    void addData( unsigned char data );
    void addData( unsigned int, unsigned int, unsigned int );
    void endData();
    int load(LTXC::Core::Resource rsrc);
    int load();
    void dumpUnCompVld( int16_t* dtaPtr, int count, int pgid, int sigIdx, int sigId, const char* name );
    void dumpUnCompVld( int16_t* dtaPtr, int count, int pgid, int sigIdx, int sigId, const char* name, UTLSrcPatVarSupport &utlSrcPat, int namespaceId, UTLDigitalSlice slice );
    void dumpCmprsdVld( unsigned char* dtaPtr, int count )
   {
       if ( vldStream == NULL ) {
           vldStream = new std::ofstream;
           vldStream->open("vldStream.txt");
       }
       unsigned int temp = (dtaPtr[0] << 12) | (dtaPtr[1] << 4) | (dtaPtr[2] >> 4); 
       *vldStream << "block type " << std::showbase << std::hex << temp << " Start addr " << startAddr << " resource= " << patRsrc << std::endl;
       if ( count )
       {
         int where = 0;
         temp = 0;
         while (where < count) 
         {
            for (int ii = 0; ii < sizeof( unsigned int); ++ii)
            {
               temp <<= 8;
               temp |= dtaPtr[where];
               ++where;
            }
            dumpHexWord( temp );
            temp = 0;
         }
       }
   }
private:
   void dumpHeader()
   {
      if ( vldStream == NULL ) {
          vldStream = new std::ofstream;
          vldStream->open("vldStream.txt");
      }
      *vldStream << "block type " << std::showbase << std::hex << ( ( data[0] >> 28 ) & 0x0f) << " Start addr " << startAddr << " resource= " << patRsrc << std::endl;
   }
   void dumpHexWord( const unsigned int word )
   {
      *vldStream << std::hex << std::setw(10) << word << std::endl;
   }
   void dumpVldBlock()
   {
      int count = dptr - &data[0];
      if ( count )
      {
        dumpHeader();
        for (int ii = 0; ii <= count; ii++)
        {
           dumpHexWord( data[ii] );
        }
      }
      
   } 
private:
   unsigned int header;
   unsigned int data[8196]; // 8k byte block + header + footer
   unsigned int footer;
   unsigned int crc32;
   unsigned int *dptr;
   unsigned int totalCount;
   bool dmaUsed;
   unsigned int startAddr;
   LTXC::Core::Resource patRsrc;
   static std::ofstream* vldStream;
};

// For DEBUG purposes only
void MP_ucVld::dumpUnCompVld(int16_t* dtaPtr, int count, int pgid, int sigIdx, int sigId, const char* name, UTLSrcPatVarSupport &utlSrcPat, int namespaceId, UTLDigitalSlice slice )
{
  if ( vldStream == NULL ) {
      vldStream = new std::ofstream;
      vldStream->open("vldStream.txt");
  }
  *vldStream << "block type = uncompressed " << " Start addr " << startAddr << "   Num of vectors = " << std::dec << count << std::endl;
  *vldStream << "SigName = " << name << " pgid = " << std::dec << pgid << " sigIdx = " << std::dec << sigIdx << " sigId = " << std::dec << sigId << std::endl;
  if ( count )
  {
       LTXC::MP::MP_DataLookUp::const_iterator luItr;
       
       MP::NSResourceAllocator *pResAlloc = MP::RsrcAllocManager::Instance()->GetResourceAllocator(namespaceId);
       const MP::NSResourceAllocatorSlice *pResAllocSlice = pResAlloc->GetSlice(slice);
       const LTXC::MP::MP_DataLookUp& dataLookup = pResAllocSlice->GetPatternData( pgid);

       int data_lookup_size = dataLookup.size();
       std::vector <unsigned int> ltog = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
       int ltog_size = ltog.size();
       int16_t temp = 0;
       std:: vector<int> dataWord(((count+31)/32), 0);
       unsigned int gcellid;
       int table_entries = PARALLEL_GWID_TABLE_ENTRIES/WORD_SIZE;
       int data_val = 0;
       for (int ii = 2; ii < count+2 ; ii++) 
       {
          int wrd = ( (ii - 2) / 32 );
          int bit = ( (ii - 2) % 32 );
          temp = dtaPtr[ii];
          //*vldStream << "vec[" << std::dec << ii-2 << "],  lcellid = " << std::hex << std::setw(6) << temp << std::endl;
          if (temp < ltog_size) {
             gcellid = ltog[temp];
             luItr = dataLookup.find(gcellid);
             if (luItr != dataLookup.end()) {
                data_val = luItr->second & 0x1;  // we're only interested in bit 0
             }
          }
          dataWord[wrd] |= data_val << (31-bit);
       }
       for (int ii = 0; ii < ((count+31)/32); ++ii ) {
          *vldStream << " " << std::hex << std::showbase << std::setw(10) << dataWord[ii];
       }
       *vldStream << std::endl;
  }
}

void MP_ucVld::dumpUnCompVld(int16_t* dtaPtr, int count, int pgid, int sigIdx, int sigId, const char* name )
{
  if ( vldStream == NULL ) {
      vldStream = new std::ofstream;
      vldStream->open("vldStream.txt");
  }
  *vldStream << "block type = uncompressed " << " Start addr " << startAddr << "   Num of vectors = " << std::dec << count << std::endl;
  *vldStream << "SigName = " << name << " pgid = " << std::dec << pgid << " sigIdx = " << std::dec << sigIdx <<  " sigId = " << sigId << std::endl;
  if ( count )
  {
    int16_t temp = 0;
    for (int ii = 2; ii < count+2 ; ii++) 
    {
       temp = dtaPtr[ii];
       *vldStream << "vec[" << std::dec << ii-2 << "],  lcellid = " << std::hex << std::setw(6) << temp << std::endl;
    }
  }
}
MP_ucVld::MP_ucVld(MP_VLD_STREAM::VLD_STREAM_KEYWORD type, unsigned int phyAddr, LTXC::Core::Resource rsrc)
{
    init(type, phyAddr, rsrc);
}

MP_ucVld::~MP_ucVld() 
{
}

void MP_ucVld::init(MP_VLD_STREAM::VLD_STREAM_KEYWORD type, unsigned int phyAddr, LTXC::Core::Resource rsrc)
{
    header = ( type << 28 );
    footer = ( MP_VLD_STREAM::END_STRM_KW << 28 );
    startAddr = phyAddr;
    totalCount = 0;
    patRsrc = rsrc;
    MP_CRCCalc::initCRC(crc32);
    data[0] = header;
    dptr = data;
    dmaUsed = true;
}

void MP_ucVld::addData( unsigned int inData )
{
   *(++dptr) = inData;
   ++header;
   totalCount++;
}

void MP_ucVld::addData( unsigned char inData )
{
    unsigned int buffer = *dptr;

    int shft = header % 4;
    if ( shft )
    {
       buffer |= ( inData << (shft * 8) );
       *dptr = buffer;
       ++header;
       totalCount++;
    }
    else 
    {
       buffer = inData;
       addData( buffer );
    }
}

void MP_ucVld::addData( unsigned int modAddr, unsigned int writeMask, unsigned int modValue )
{
   if ( ( dptr >= &data[8192-3]) ) 
   {
       endData();
      load();
      header &= 0xf0000000;
      data[0] = header;
      dptr = data;
      startAddr += 8192;
      MP_CRCCalc::initCRC(crc32);
   }

   ++header;

   *(++dptr) = modAddr;
   *(++dptr) = writeMask;
   *(++dptr) = modValue;
   totalCount++;
}


void MP_ucVld::endData()
{
   data[0] = header - 1;
   *(++dptr) = footer;
   unsigned int count = (dptr - data) + 1;
   MP_CRCCalc::calcCRC32_posix(crc32, (unsigned char *)data, (count * sizeof(unsigned int)));
//   CRCCalc::finilizeCRC32(crc32);
   *(++dptr) = crc32;
}

int MP_ucVld::load(LTXC::Core::Resource rsrc)
{
   MP_PatMemHwAccess pMemAcc;

   if(MP_PatternLV::m_debugDumpVld) {
      dumpVldBlock();
   }
   int count = dptr - &data[0];
   if ( count )
   {
      MP_PatternLVManager* lvManager = MP_PatternLVManager::Instance();
      int type = ( header >> 28 ) & 0x0f;
      MP_PatternLV::callbackVldTest( data, count+1 );

      LTXC::Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      LTXC::Core::Register &reg(hwc.getRegister());
      for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
         // set channels to operate upon for this segment
         LTXC::Core::Resource rsrc2( *segItr );
         int slot = rsrc2.getSlotId();
         
         if ( ((type != 6) && (type != 7) ) || 
                ((slot != -1) &&
                lvManager->IsSegmentToBeLoaded( slot ) ) )
         {

            // loop to recover from dma interrupt
            long long TryLimit = 3;
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    
            if (header != MODI_STRM_KW) {
                Core::HWContext::ResourcePusher pushit(hwc, rsrc2);
                pMemAcc.setVecAddr(hwc, startAddr);
            }
            reg.setResource(*segItr);
            pMemAcc.loadStreamToPatMemory(reg, data[0], count+1, startAddr, dmaUsed);
                    tryCount = 0; // Good dma, terminate try loop.
                }
                catch (LTXC::Cosmos::DmaInterrupt& err) {
                    if (--tryCount <= 0) {
                        err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                        throw err;
                    }
                }
                Cosmos::BaseException::clearException();
            }
         }
	     if(MP_PatternLV::m_debugDumpVld) {
		 *vldStream << "Skipping slot " << slot << " type " << type << "data" << std::endl;
	     }
         }
      }
   return true;
}

int MP_ucVld::load()
{
    return load(patRsrc);
}

std::ofstream * MP_ucVld::vldStream = NULL;
#endif

bool MP_PatternLV::m_debugPrint = false;
bool MP_PatternLV::m_scanDebugPrint = false;
bool MP_PatternLV::m_printAddrOnly = false;
bool MP_PatternLV::m_debugDump = false;
bool MP_PatternLV::m_enable_mtd_match = true;
bool MP_PatternLV::m_singleThreadPatLoad = false;

//***************************************************************************************
//     MP_PatternLV class
//***************************************************************************************
MP_PatternLV::MP_PatternLV(int patlvid):
                patLVId(patlvid),
                patLV(patlvid),
                alignRefUsage(NULL),
                parallelPid(-1),
                scanPid(-1),
                globalData(),
                rptIUsage(NULL),
                // patXRef(NULL),
                scanConfigId(-1),
                parallelPhysicalAddr(-1),
                scanPhysicalAddr(-1),
		patternSize(0),
                loaderStatus(MP_PatternStale|MP_InitialLoad),
#if defined(STAND_ALONE)
                modLoadSize(false)
#else
                modLoadSize(false),
                m_PatternLoadTransactionCount(0)
#endif

{
    UTLPatternSupport utlPat = patLV.GetParent();
    int revValue = utlPat.GetUnitTestRevCheckValue();
    
#if !defined(STAND_ALONE)

    m_debugPrint = (getenv("MP_PAT_LOAD_DEBUG") != NULL);
    m_scanDebugPrint = (getenv("MP_SCAN_LOAD_DEBUG") != NULL);
    m_printAddrOnly = (getenv("MP_LOAD_ADDR_ONLY") != NULL);
    m_debugDump = (getenv("MP_PatternLVDebug") != NULL);
    m_debugDumpVld = (getenv("MP_PAT_DUMP_VLD") != NULL);
    m_singleThreadPatLoad = (getenv("MP_SINGLE_THREAD_PAT_LOAD") != NULL);
    m_verifyPat = (getenv("MP_PAT_VERIFY") != NULL);
    bool disable_dma = (getenv("MP_DISABLE_DMA") != NULL);
    if (disable_dma)
	printf("MP_PatternLV DMA disableed \n");

    m_dmaUsed = !disable_dma;
    validData = ReadFileData();

    if (LtxSoftwareUnitTest) {
        UTL::StringS patName = patLV.GetName();
        if (patName.Length() != 0) {
            // modify the patternSize for the pattern Allocator unit test.  This is done so we can test
            // the pattern allocation for all of memory without huge pattern files.
            const char* patSizeStr = getenv((const char *)patName);
            if (patSizeStr != NULL) {
                int patSize =  atoi(patSizeStr);
                SetPatternSize(patSize);
                modLoadSize = true;
            }
        }
    }
#else
    // Check to see if unit test for checking pattern revsion
    if (revValue >= 0)
        SetupRevisionDataForWrite(revValue);

#endif

}

MP_PatternLV::~MP_PatternLV()
{
    Clear();
}




//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
bool MP_PatternLV::
ReadFileData()
{
#if !defined(STAND_ALONE)
    UTLPatternSupport utlPat = patLV.GetParent();
    int revValue = utlPat.GetUnitTestRevCheckValue();
    int bytesRead = -1;
    // Check to see if unit test for checking pattern revsion
    if (revValue >= 0)
        SetupRevisionDataForRead(revValue);

    int revisionDataSize = 0;
    revNumber.UpdateFileRevisions();
    int numBytes =  patLV.GetTSData((int)MP_REVISION_DATA_SIZE, (void *)&revisionDataSize, sizeof(int), false);
    if (numBytes <= 0) {
        revNumber.ClearFileRevisions();
    }
    else {
        std::vector<unsigned int> data;
        data.resize(revisionDataSize);
        void* dataBuffer = &data[0];

        bytesRead = patLV.GetTSData(MP_REVISION_DATA, dataBuffer, revisionDataSize*sizeof(int), false);
        if (bytesRead != -1) {
            revNumber.Deserialize(data);
            bool validRevision = revNumber.CheckRevision();
            if (validRevision == false) {

                UTLSrcPatVarSupport srcPatVar = patLV.GetSourcePatLV();
                std::string fileName;
                int line=0;
                bool bstatus = srcPatVar.GetFileAndLine(0, fileName, line);

                validData = false;
                std::string msg("Unable to create the MP pattern object for ");
                msg += GetName();
                msg += std::string(" because the binary file ");
                if (bstatus == true) {
                    msg += fileName;
                    msg += std::string(".upf ");
                }
                msg += std::string("is incompatible with this Unison release.");

                UTL_ReportError(UTL_ERR_GENERIC_WARNING, msg.c_str());
                return false;
            }
        }
        else {
            validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the MP pattern revision number data");
            return false;
        }
    }


    bytesRead = GetGlobalData();

    // bytes read will be 0 in the case of translation if the RecreateLV happens before the MP_PatternLV
    // object has been created. This can happen if the pattern is modified before the initial run of the
    // program (in that case the initial Translate will create the Translated PatternLV object by reading
    // it from disk, then will translate the pattern. The translation will create the MP_PatternLV object
    // after RecreateLV is called.
    if (bytesRead != 0) {
	
        if ( bytesRead == -1 ) {
            char errMsg[1024];
            sprintf(errMsg, "Unable to load pattern '%s'. Unable to resolve global data. Please recompile the pattern.\n", (const char*)patLV.GetName());
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
        }
        if ( m_debugPrint ) {
            globalData.DebugDump(stdout, 0);
        }
        
        int numBytes = patLV.GetTSData(MP_PATTERN_SIZE, (void*)&patternSize, sizeof(int), false);
        if ( numBytes != sizeof(unsigned int) ) {
            validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the PatternSize");
            return false;
        }
        
        alignRefUsage = new MP_AlignRefUsage();
        if ( alignRefUsage == NULL ) return false;
        
        int alignRefSize = 0;
        numBytes =  patLV.GetTSData((int)MP_ALIGN_REF_USAGE_DATA_SIZE, (void *)&alignRefSize, sizeof(int), false);
        std::vector<int> alignRefData;
        if ( alignRefSize > 0 ) {
            alignRefData.resize(alignRefSize);
            void* dataBuffer = &alignRefData[0];
            bytesRead = patLV.GetTSData(MP_ALIGN_REF_USAGE_DATA, dataBuffer, alignRefSize, false);
            if ( bytesRead != -1 )
              alignRefUsage->Deserialize(alignRefData);
            else {
                validData = false;
              UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the AlignRef data");
                return false;
            }
        }
    }
   
    rptIUsage = new MP_RptIUsage();
    if (rptIUsage != NULL ) {
        bytesRead = GetRptIUsageData();
        if ( bytesRead == -1 ) {
            char errMsg[1024];
            validData = false;
            sprintf(errMsg, "Unable to load pattern '%s'. Unable to resolve indirect repeat data. Please recompile the pattern.\n", (const char*)patLV.GetName());
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return false;
        }
        if ( m_debugPrint ) {
            rptIUsage->DebugDump(stdout, 0);
        }
    }
#endif
    return true;
}




//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
void MP_PatternLV::
Clear()
{
    globalData.clear();
    labelJumpTargetCacheLookup.clear();
    alignRefMapping.clear();
    blockBackgroundIds.clear();

    if (rptIUsage != NULL) {
        rptIUsage->ClearRptIUsage();
    }
    delete rptIUsage;
    rptIUsage = NULL;

    ClearJumpTargetCacheLookup();
    if (alignRefUsage != NULL)
        delete alignRefUsage;
    alignRefUsage = NULL;
}


//-------------------------------------------------------------------------------------------------------
// Reloads the contents of the object from the upf file.
//-------------------------------------------------------------------------------------------------------
void MP_PatternLV::
RemapPattern()
{
    Clear();
    validData = ReadFileData();
    MarkPatternForReload();
}

const char* MP_PatternLV::GetName() const
{
    static std::string name;
    UTLSrcPatVarSupport srcpat(patLV.GetSourcePatLV());
    name = srcpat.GetName().c_str();
    if(name.empty())
        return NULL;
    return name.c_str();
}


void MP_PatternLV::Configure()
{
#if !defined(STAND_ALONE)
  if (MP::RsrcAllocManager::GetOperationMode() == MP::Mode1066Mbit) {

      m_NumWordsPer32 = 52;
      chansPerChunk = 48;
      ios_offset = 40;
	  
  }
  else {
      m_NumWordsPer32 = 84;
      chansPerChunk = 84;
      ios_offset = 72;
  }
#endif
}

void MP_PatternLV::InitTranslation()
{
    globalData.clear();
    labelJumpTargetCacheLookup.clear();
    alignRefMapping.clear();
    blockBackgroundIds.clear();

    loaderStatus = (MP_PatternStale|MP_InitialLoad);

    if ( alignRefUsage != NULL )
        delete alignRefUsage;
    alignRefUsage = new MP_AlignRefUsage();

    if ( rptIUsage != NULL )
        delete rptIUsage;
    rptIUsage = new MP_RptIUsage();

    
}


void MP_PatternLV::AddAlignRefLoc(const char*name, int vector_offset)
{
    if (alignRefUsage == NULL) return;
    alignRefUsage->AddAlignRefLoc(name, vector_offset);
}


//-------------------------------------------------------------------------------------------------------
// Notification callback for SyncRef mapping from TrigRefId to PhysicalId
// The groupid parameter is used to specify which entries are valid. The only
// entries valid will be the ones whose global trigger refid uses the specified
// cpgid. This method is only for MSDI patterns.
//-------------------------------------------------------------------------------------------------------
void MP_PatternLV::NotifySyncRefMapping(int syncRefId, const std::vector<
UTL_PatternTrigger>& patternTriggers)
{
    bool modified(false);
    std::map<int, std::vector<UTL_PatternTrigger> >::iterator syncRefItr = syncRefMapping.find(syncRefId);
    if ( syncRefItr == syncRefMapping.end() ) {
        syncRefMapping[syncRefId] = patternTriggers;
        modified = true;
    }
    else {
        // Found in the map.  See if they changed it.
        std::vector<UTL_PatternTrigger>& oldPatternTriggers(syncRefItr->second);
        int oldSize(oldPatternTriggers.size());
        if (oldSize != patternTriggers.size()) {
            syncRefMapping[syncRefId] = patternTriggers;
            modified = true;
        }
        else {
            // Size is equal.  Check individual elements
            for (int i = 0; i < oldSize; ++i) {
                if ((oldPatternTriggers[i].slotId    != patternTriggers[i].slotId)    ||
                    (oldPatternTriggers[i].segmentId != patternTriggers[i].segmentId) ||
                    (oldPatternTriggers[i].instance  != patternTriggers[i].instance)) {
                    syncRefMapping[syncRefId] = patternTriggers;
                    modified = true;
                    break;
                }
            }
        }
    }
    if(modified) {
        SetLoaderStatus(MP_PatternStale);
    }
}

int MP_PatternLV::GetGlobalData()
{
    unsigned int bufSize = 0;
    int size = sizeof(unsigned int);
    int bytesRead = patLV.GetTSData (MP_GLOBAL_DATA_SIZE, (void*)&bufSize, size, false);  // index 0 contains buffer size for data blob
    std::vector<unsigned int> global_buf;
    if ( (bufSize > 0) && (bytesRead != 0) ) {
        global_buf.resize(bufSize);
        void* buf = &global_buf[0];
        bytesRead = patLV.GetTSData (MP_GLOBAL_DATA, buf, bufSize, false);  // index 1 for data blob
        if ( bytesRead != -1 )  {
            globalData.SetBytesRead(bytesRead);
            globalData.Serialize((unsigned int *)buf, false);
        }
    }
    return bytesRead;
}


// Read data off disk 
int MP_PatternLV::GetRptIUsageData()
{
    int rptITableSize = 0;
    int bytesRead = patLV.GetTSData (MP_INDIRECT_DATA_SIZE, (void*)&rptITableSize, sizeof(int), false);  // index 0 contains buffer size for data blob
    if ( (rptITableSize > 0) && (bytesRead != 0) ) {
        std::vector<unsigned int> rptBuf;
        rptBuf.resize(rptITableSize);
        void* buf = &rptBuf[0];
        bytesRead = patLV.GetTSData (MP_INDIRECT_DATA, buf, rptITableSize, false);  // index 1 for data blob
        if ( bytesRead != -1 )  {
            rptIUsage->DeserializeRptI(rptBuf);
        }
        else 
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the Repeat Indirect table data");
    }
    return bytesRead;
}


void MP_PatternLV::SetLoaderStatus(int bits)
{
    loaderStatus = bits;
}

void MP_PatternLV::ResetLoaderStatus(int bits)
{
    ((MP_PatternLV*)(this))->loaderStatus = loaderStatus & ~bits;
}


void MP_PatternLV::MarkPatternForReload()
{
    SetLoaderStatus(MP_PatternStale | MP_InitialLoad);
}

void /* MP_PatternLVStatus*/ MP_PatternLV::ResetForcePatternReloadFlags(/*MP_StaleVectors*/)
{
    //TODO:  Move reporting down into driver. Wait for dirty system works.
    // PatLV.ResetForcePatternReloadFlags(MP_StaleVectors);

}


// ------------------------------------------------------------------------------------------------------
// Dump contents of the object.
// ------------------------------------------------------------------------------------------------------
void MP_PatternLV::
DebugDump(FILE* file, int indent)
{

#if !defined(STAND_ALONE)

    fprintf (file, "%sDebugDump of MP_PatternLV object \n", EV_NS(ev_Indent(indent)));
    fprintf (file, "%sPatLVId = %d \n",  EV_NS(ev_Indent(indent+1)), patLVId);
    fprintf (file, "%sParallelPID = %d \n",  EV_NS(ev_Indent(indent+1)), parallelPid);
    fprintf (file, "%sScanPID = %d \n",  EV_NS(ev_Indent(indent+1)), scanPid);
    fprintf (file, "%sScanConfigId = %d \n",  EV_NS(ev_Indent(indent+1)), scanConfigId);
    fprintf (file, "%sPatternSize = %d \n",  EV_NS(ev_Indent(indent+1)), patternSize);
//    fprintf (file, "%sLoaderStatus = %X \n",  EV_NS(ev_Indent(indent+1)), loaderStatus);
    fprintf (file, "%sParallel Physical Addr = %d \n",  EV_NS(ev_Indent(indent+1)), parallelPhysicalAddr);
    fprintf (file, "%sVector Load Addr = %d \n",  EV_NS(ev_Indent(indent+1)), (parallelPhysicalAddr/m_NumWordsPer32)*32);
    fprintf (file, "%sScan Physical Addr = %d \n",  EV_NS(ev_Indent(indent+1)), scanPhysicalAddr);

/*  Not implemented yet.
    if (patXref != NULL)
        patXref->DebugDump(file, indent+1);
*/
    
    globalData.DebugDump(file, indent+1);

    if (rptIUsage != NULL)
        rptIUsage->DebugDump(file, indent+1);

    if (alignRefUsage != NULL)
        alignRefUsage->DebugDump(file, indent+1);
    
    fprintf (file, "**** End MP_PatternLV Dump ****\n");
    fprintf (file, "\n");
    
#endif // !defined(STAND_ALONE)

}


//-----------------------------------------------------------------------------
//  Create GlobalData data for stream of ints.
//-----------------------------------------------------------------------------
void MP_PatternLV::
DeserializeGlobalData(const std::vector<unsigned int>& data)
{
    globalData.Serialize((unsigned int*)data.data(), false);
}


void MP_PatternLV::SerializeAlignRefUsageData(std::vector<int>& data)
{
    if (alignRefUsage == NULL) return;
    alignRefUsage->Serialize(data);
}



void MP_PatternLV::SerializeRptIUsageData(std::vector<unsigned int>& data)
{
    if (rptIUsage)
        rptIUsage->SerializeRptI(data);
}



bool MP_PatternLV::AddRptIEntry(unsigned int rptvalue, int vectorOffset, unsigned int *entryIndex)
{
    bool status = false;
    if (rptIUsage) {
        status = rptIUsage->AddRptIEntry(rptvalue, vectorOffset, entryIndex);
    }
    return status;
}

bool MP_PatternLV::RemoveRptIEntry(unsigned int rptvalue, unsigned int vectorAddr)
{
    bool status = false;
    if (rptIUsage) {
        status = rptIUsage->RemoveRptIEntry(rptvalue, vectorAddr);
    }
    return status;
}

const std::map<unsigned int, std::vector<int> > &MP_PatternLV::GetRptILookupTable() const
{
    static std::map<unsigned int, std::vector<int> > NIL_RPTLU;
    return rptIUsage ? rptIUsage->GetRptIUsage() : NIL_RPTLU;
}

// Go through the global map looking for an index that matches the operand.
// Return the repeat value associated with that table index.
// Used during incremental.
unsigned int MP_PatternLV::GetRptIEntry(unsigned int operand, const std::map<unsigned int, int> &globalRptIAddr) 
{
    unsigned int origRptValue = 0;
    std::map<unsigned int, int>::const_iterator rptIterator;
    for (rptIterator = globalRptIAddr.begin(); rptIterator != globalRptIAddr.end(); rptIterator++) {
        if (operand == rptIterator->second) {
            origRptValue = rptIterator->first;
        }
    }
    return origRptValue;
}

// Get the repeat value that we have stored in the repeats vector
// at the entryIndex.
// Used during load.
unsigned int MP_PatternLV::GetRptIByIndex(unsigned int entryIndex) 
{
    return (rptIUsage->GetRptIEntry(entryIndex));
}

//  Code needs to be reviewed and hooked up to Translator.
//  When the Translator finds a JUMP micro instruction we need to 
//  fill in the operand for the micro instruction.  The operand 
//  is a cache number between 4 and 15 for non Keep Alive 
//  patterns.  We build a map that keeps track of Jump labels and 
//  their assigned caches for the pattern.  Pattern Exec will use 
//  the cache number  even though it is relative to the pattern.
//  
bool MP_PatternLV::AddJumpTargetCacheLookupEntry(unsigned int labelLoc, int &pCacheNum)
{
    using namespace PVPG_VECTOR_CACHE;
    pCacheNum = 0;

    unsigned int cacheNum = labelJumpTargetCacheLookup.size();

    if ( cacheNum == 0 ) {   // first entry in the map 
        cacheNum += NUM_JUMP_TGT_CACHE_OFFSET;  // cache numbering does not start at 0.
        pCacheNum = cacheNum;
        labelJumpTargetCacheLookup.insert(std::pair<unsigned int, int>(labelLoc, cacheNum));


#ifdef DEBUG_MP_PATTERNLV
        std::cout << "AddJmpTargetCache LabelLoc = " << std::dec << labelLoc << ", Cache num = " <<  pCacheNum <<  std::endl;
#endif
        return true;
    } 
    else {
        // check if already exists in the map
        std::map<unsigned int, int>::iterator pos = labelJumpTargetCacheLookup.find(labelLoc);

        if (pos != labelJumpTargetCacheLookup.end()) { 
            pCacheNum = pos->second;
#ifdef DEBUG_MP_PATTERNLV
            std::cout << "Found entry in map for = " << std::dec << labelLoc << ", Cache num = " <<  pCacheNum << std::endl;
#endif
            return true;
        }
        else {  // add a new entry
            if ( cacheNum > NUM_JUMP_TGT_CACHE_MAX-1) {
                char buf[1024];
                sprintf(buf, "Max number of JUMP target cache blocks (%d) reached. Reduce number of JUMP micro instructions and continue.", NUM_JUMP_TGT_CACHE_MAX);
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, buf);
                return false;
            } 
            cacheNum += NUM_JUMP_TGT_CACHE_OFFSET;  // cache numbering does not start at 0.
            pCacheNum = cacheNum;
            labelJumpTargetCacheLookup.insert(std::pair<unsigned int, int> (labelLoc, cacheNum));
#ifdef DEBUG_MP_PATTERNLV
            std::cout << "AddJmpTargetCache LabelLoc = " << std::dec << labelLoc << ", Cache num = " <<  pCacheNum << std::endl;
#endif
        }
    }
    return true;
}  // AddJumpTaragetCacheLookupEntry

void MP_PatternLV::ClearJumpTargetCacheLookup()
{
    labelJumpTargetCacheLookup.clear();
}

unsigned int MP_PatternLV::GetNumJumpDestinations()
{ 
#if !defined(STAND_ALONE)
    UTLSrcPatVarSupport utlSrcPat =  patLV.GetSourcePatLV();
    int numRefs = utlSrcPat.GetNumMicroInstrRefs();
    std::set<std::pair <int, int> > destJumpSet; 
    for (int refIdx = 0; refIdx < numRefs; refIdx++) {
        int fromSrcOffset(-1), toSrcOffset(-1);
        const char* refName(NULL);
        UTL_MicroRefType refType;
        UTLSrcPatVarSupport toSrcPatVar = utlSrcPat.GetMicroInstrRef(refIdx, refName, fromSrcOffset, toSrcOffset, refType);
        if (toSrcPatVar.Valid() && ((refType == UTL_MICRO_REF_JMP) || (refType == UTL_MICRO_REF_ENDLOOP_CPU)))
            destJumpSet.insert(std::make_pair(toSrcPatVar.GetID(), toSrcOffset)) ;
    }
    return destJumpSet.size();
#endif // !defined(STAND_ALONE)
    return 0;
}

int MP_PatternLV::GetParallelPID() const
{
   return parallelPid;
}

int MP_PatternLV::GetScanPID() const
{
   return scanPid;
}

void MP_PatternLV::SetParallelPID(int pid)
{
    if ( pid < 0 )
        return;
    parallelPid = pid;
}

void MP_PatternLV::SetScanPID(int pid)
{
    if ( pid < 0 )
        return;
    scanPid = pid;
}

unsigned int MP_PatternLV::GetParallelPhysicalAddress() const
{
    return parallelPhysicalAddr;
}

void MP_PatternLV::SetParallelPhysicalAddress(unsigned int physicalAddress)
{
    // physical memory address in tester hardware
    parallelPhysicalAddr = physicalAddress;
}


void MP_PatternLV::SetScanPhysicalAddress(unsigned int physicalAddress)
{
    // physical memory address in tester hardware
   scanPhysicalAddr = physicalAddress;
}

int MP_PatternLV::
GetNumAlignRefUsageLocs() const
{
    const AlignMap& alignRefMapping = alignRefUsage->GetAlignRefLocations();
    return alignRefMapping.size();
}


#if !defined(STAND_ALONE)


int MP_PatternLV::GetScanConfigId() const
{
    return scanConfigId;
}

void MP_PatternLV::SetScanConfigId(int id)
{
   scanConfigId = id;
}


//-------------------------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------------------------
bool MP_PatternLV::BuildScanGWIDTable(int scanPinCount, UTLSrcPatVarSupport &utlSrcPat, 
    DataLookUpTable &dataLookup, std::vector<int> &validScanPins, 
    std::vector<int> &pgidToScanPinIndex, std::vector<int> &scanToPatternPins)
{
    int status = true;

    // get register object from current hardware context for this CPU thread.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    MP_PatMemHwAccess pMemAcc;

    // using the DUTpin adaptor board channel to index into this table to get the equivalent
    // memory channel address.
    int myInts[] = {  0,  1,  2,  3,  4,  5,  6,  7,  8,  8,  9,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 18, 19, 19,
                     20, 21, 22, 23, 24, 25, 26, 27, 28, 28, 29, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 38, 39, 39,
                     40, 41, 42, 43, 44, 45, 46, 47, 48, 48, 49, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 60,
                     61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 71 };

    std::vector <int> DUTtoMEMLookup (myInts, myInts + sizeof(myInts) / sizeof(int) );


    LTXC::MP::MP_DataLookUp::const_iterator luItr;

    unsigned int gcellid;
    for (int scanPin = 0; scanPin < scanPinCount; scanPin++) {
        int pgid = validScanPins[scanPin];
        std::vector <short int> scanIdToLcell = utlSrcPat.GetScanIdToLCellId(pgid);
        int pinLoc = scanToPatternPins[scanPin];
        std::vector <unsigned int> ltog = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
        pgidToScanPinIndex[pgid] = scanPin;

        int scanIdToLcell_size = scanIdToLcell.size();
        if (scanIdToLcell_size > 4) {
            char errMsg[1024];
            sprintf(errMsg, "Unable to load Scan GWID table for pin pgid = %d. LCellid larger then 2 bits.\n", pgid);
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return false;
        }
        //Dump contents to see what is in it.
        if (m_debugPrint) {
            if (scanPin == 0) { 
                std::cout << "SCAN GWIDTable:" << std::endl;
            }
            for (int k = 0; k < scanIdToLcell_size; k++) {
                std::cout << "scanIdToLcell[" << k << "] = " << scanIdToLcell[k] << std::endl;
            }
        }

        int scanIdToDataBit[4];  // can handle 00, 01, 10, 11 at most.
        // Not all entries in the table will be used so initialize to -1 so we can tell that.
        for (int m = 0; m < 4; m++) {
            scanIdToDataBit[m] = -1;
        }
        int data_val = 0;
        // Save off the lcellid to data bit for faster lookup later.
        for (int scanid = 0; scanid < scanIdToLcell_size ; scanid++) {
            short int lcellid = scanIdToLcell[scanid];
            if (lcellid == -1) continue;
            unsigned int gcellid = ltog[lcellid]; 
            data_val = 0;
            luItr = dataLookup[pgid].find(gcellid);
            if (luItr != dataLookup[pgid].end()) {
                // Currently bit 0 = data value, bit 1 = drive enable, bit 2 = mask.
                // Frank will reorder so we just look at bit 1,0 but until then
                // we'll get bit 0 and bit 2 and build the 2 bit answer.  
                int bit0 = luItr->second & 0x1;
                int bit3 = (luItr->second & 0x4) >> 1;  
                data_val = bit3 | bit0;
                //data_val = luItr->second & 0x3;   // get bits 0,1 for table.
                scanIdToDataBit[scanid] = data_val;
                if (m_debugPrint) {
                   std::cout << "  scanid = " << scanid << "   dataLookup[pgid = " << pgid << "][gcellid = " << gcellid << "] = " << data_val << std::endl;
                }
            }
        }

        int gwidTable[256];
        for (int index = 0; index < 256; index++)  {
            int lookup_entry = index;
            int target_scanid;
            int saveBitWord = 0;
            for (int j = 0; j < 4; j++) {  // better not be more than 4 of these.
                target_scanid = lookup_entry & 0x3;
                data_val = scanIdToDataBit[target_scanid];
                if (data_val >= 0)  {
                    saveBitWord = saveBitWord | (data_val << ((j)*2));
                }
                lookup_entry = lookup_entry >> 2;
            }
            gwidTable[index] = saveBitWord;
            if (m_debugPrint) {
                std::cout << "gwidTable[ index = " << std::dec << index << "] = 0x" << std::hex << gwidTable[index] << std::dec << std::endl;
            }
        }
        // Load the GWID table on the proper instrument for the proper memory channel.
        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
            const utl_PinSRec& pinRec = UTL_GetPinRecFromPgid(pgid, *si);
            const Core::ResourceItem &rsrc(pinRec.GetTesterBusResourceItem());
            int channel = pinRec.GetBoardChannel();
            int memoryChannel = DUTtoMEMLookup[channel];
            reg.setResource(rsrc);
            status = pMemAcc.setGWIDTablePtr(reg, memoryChannel);
            if (!status) {
                char errMsg[1024];
                sprintf(errMsg, "Unable to load Scan GWID table pointer in hardware for memory channel %d.\n", memoryChannel);
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                return false;
            }
            // Load GWID Table for this scan hardware channel
            // This will overwrite the Parallel GWID table for this hardware channel when we load it.
            int index = 0;
            int word_index = 0;
            while (index < 256) {
               int dataBitWord = 0;
               for (int k = 0; k < 4; k++) {
                  dataBitWord |= (gwidTable[index] << (k*8));   // build up 32 bit word using 4 x 8bit
                  index++;
              }
              // Write the word out to hardware
              if (m_debugPrint) {
                 std::cout << "hardware word " << std::dec << word_index << " =  dataBitWord = 0x" << std::hex << dataBitWord << std::dec << std::endl;
              }
              word_index++;
              // Load the GWID Table entry we just built for this signal/channel
              pMemAcc.loadGWIDTable(reg, dataBitWord);
            }
        }
        if (m_debugPrint) {
           std::cout << "\n" << std::endl;
        }
    } // for all segments

    return true;
}

//-------------------------------------------------------------------------------------------------------
// Site based for multiple sites
//-------------------------------------------------------------------------------------------------------
bool MP_PatternLV::BuildParallelGWIDTable(int signalCount, UTLSrcPatVarSupport &utlSrcPat, 
    const DataLookUpTable &dataLookup, std::vector<int> &validPins)
{

    int status = true;

    // using the DUTpin adaptor board channel to index into this table to get the equivalent
    // memory channel address.
    int myInts[] = {  0,  1,  2,  3,  4,  5,  6,  7,  8,  8,  9,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 18, 19, 19,
                     20, 21, 22, 23, 24, 25, 26, 27, 28, 28, 29, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 38, 39, 39,
                     40, 41, 42, 43, 44, 45, 46, 47, 48, 48, 49, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 60,
                     61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 71 };

    std::vector <int> DUTtoMEMLookup (myInts, myInts + sizeof(myInts) / sizeof(int) );

    // get register object from current hardware context for this CPU thread.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    MP_PatMemHwAccess pMemAcc;

    std::vector <std::vector<int> > DataCellIdToBitLU(signalCount);

    unsigned int dataBitWord;
    LTXC::MP::MP_DataLookUp::const_iterator luItr;
    
    unsigned int gcellid;
    int data_lookup_size = dataLookup.size();
    for (int sigIdx = 0; sigIdx < signalCount; sigIdx++) {
        int pgid = validPins[sigIdx];
        std::vector <unsigned int> ltog = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
        int ltog_size = ltog.size();
        //Dump contents to see what is in it.
        //for (int k = 0; k < ltog_size; k++) {
        //    std::cout << "ltog[" << k << "] = " << ltog[k] << std::endl;
        //}
        int j = 0;
        int table_index = 0;
        int table_entries = PARALLEL_GWID_TABLE_ENTRIES/WORD_SIZE;
        std::vector <unsigned int> gwidTable(table_entries, 0);
        while (j < ltog_size) {
            int k = 0;
            dataBitWord = 0;
            while ((j < ltog_size) && (k < WORD_SIZE)) { 
                gcellid = ltog[j];
                int data_val = 0;
                luItr = dataLookup[pgid].find(gcellid);
                if (luItr != dataLookup[pgid].end()) {
                    data_val = luItr->second & 0x1;  // we're only interested in bit 0
                    dataBitWord |= (data_val << k);  // OR in 1 bit at a time of the 32 bit word
                    DataCellIdToBitLU.at(sigIdx).push_back(data_val);  // for debug
                    if (m_debugPrint) {
                       if (j == 0) {
                           std::cout << "Parallel GWIDTable:" << std::endl;
                       }
                       std::cout << "  dataLookup[pgid = " << std::dec << pgid << "][gcellid = " << gcellid << "] = " << data_val << std::endl;
                    }
                }
                j++;
                k++;
            }
            gwidTable[table_index++] = dataBitWord;
        }
        // Load the GWID table on the proper instrument for the proper memory channel.
        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
            const utl_PinSRec& pinRec = UTL_GetPinRecFromPgid(pgid, *si);
            const Core::ResourceItem &rsrc(pinRec.GetTesterBusResourceItem());
            int channel = pinRec.GetBoardChannel();
            int memoryChannel = DUTtoMEMLookup[channel];  // see FPGA Memory Channel to DUT pin mapping
            reg.setResource(rsrc);
            status = pMemAcc.setGWIDTablePtr(reg, memoryChannel);
            if (m_debugPrint) 
                std::cout << "Tester Channel = " << std::dec << channel <<  ", GWID Memory Channel Id = " << std::dec << memoryChannel << std::endl;
            if (!status) {
                char errMsg[1024];
                sprintf(errMsg, "Unable to load GWID table pointer in hardware for memory channel %d.\n", memoryChannel);
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                return false;
            }
            // Load GWID Table for this scan hardware channel
            // This will overwrite the Parallel GWID table for this memory channel when we load it.
            for (int i = 0; i < table_entries; i++) {
                if ((m_debugPrint) && (i == 0) ) {
                    // Dump the first 32 bit word
                    std::cout << "word " << std::dec << i << " =  dataBitWord = 0x" << std::hex << gwidTable[i] << std::dec << "\n" << std::endl;
                }
                // Load the GWID Table we just built for this signal on this instrument.
                pMemAcc.loadGWIDTable(reg, gwidTable[i]);
            }
        }
    }
    // std::cout << "\n" << std::endl;

    if (m_debugPrint) {
        for (int i = 0 ; i < signalCount; i++) {
            std::vector<int> dataVal;
            std::vector<int>::iterator dataItr;
            dataVal = DataCellIdToBitLU.at(i);
            int j = 0;
            std::cout << "Sig pgid = " <<  validPins[i] << std::endl;
            for (dataItr = dataVal.begin(); dataItr != dataVal.end(); dataItr++) {
                std::cout << "  DataCellIdToBitLU[ sigIdx = " << i << "][" << j << "] " << "=" << *dataItr << ",  ";
                j++;
            }
            std::cout << "\n" << std::endl;
        }
    }  // m_debugPrint
    return true;
}  // end of BuildParallelGWIDTable()


//-------------------------------------------------------------------------------------------------------
// Setup all the pin structures we need to do the rest of the load.  Both pattern pins and scan pins
// need to be filtered by slice, digital type, compiled type, and NULL_PIN state.
// Build the filtered scan pins as we do the final filter on the pattern pins.  When we first
// get the scan pins they have not been filtered at all.
//-------------------------------------------------------------------------------------------------------
bool MP_PatternLV::SetupPins(int hwType, int digType, UTLSrcPatVarSupport &utlSrcPat,
			     std::vector<int> &validPins, 
			     std::vector<int> &validScanPins, 
			     std::vector<int> &sigIdLookup, 
			     std::vector<int> &scanToPatternPins, 
			     int &largestPgid, 
			     LTXC::Core::Resource &patRsrcs, 
			     LTXC::Core::Resource &scanRsrcs,
			     const std::vector<int> & pgidToSigIdLookup, 
			     int mode,
			     std::map<int, bool>& loadResource)
{

    // using the DUTpin adaptor board channel to index into this table to get the equivalent
    // memory channel address.

    int nonDataChans[] = {9, 11, 21, 23, 33, 35, 45, 47, 57, 59, 71, 83};
    std::set<int> nonDataSet(nonDataChans, nonDataChans+12);
    std::set<int>::iterator nonUsedchanIter;
    std::set<int> FixedDiffPins;


    bool bHasScan = false;
    UTL::PinML patPinML = patLV.GetPins();
    // Filtering NULL pins and HW types out now.
    UTL::PinML patternPins;        // Will contain the filtered pins when done.
    utl_IPinMLIter pinItr;
    utl_IPinML iPins;
    int sigId = -1;
    MP_PatMemHwAccess pMemAcc;
    bool inDiffMode = true;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    if ( patPinML.Valid() ) {
        iPins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        iPins.SetFilter(GetDigitalFilter(hwType));

	// first create a list of the pgids that have fixed differential pins
        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si)  {
            // Only look at the first site for redundant information.
            int pgid;
            for ( pinItr = iPins.Begin(*si); !pinItr.End(); pinItr++ ) 
            {
                const utl_PinSRec& pinRec = (*pinItr);
                pgid = pinRec.GetPgid();
		int channel = pinRec.GetBoardChannel();
		if (nonDataSet.find(channel) != nonDataSet.end()) {
		    FixedDiffPins.insert(pgid);
		}
            } // all pins on this site
        }

        bool firstSite(true);
        std::map<int, std::map<int, bool> >  PgidToSlotSUsage;

        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si)  {
            // Only look at the first site for redundant information.
            int pgid;
            for ( pinItr = iPins.Begin(*si); !pinItr.End(); pinItr++ ) 
            {
                const utl_PinSRec& pinRec = (*pinItr);
                pgid = pinRec.GetPgid();
                int slot = pinRec.GetBoardSlot();
		int channel = pinRec.GetBoardChannel();
                int resourceNum = pinRec.GetResource();
		if (FixedDiffPins.find(pgid) != FixedDiffPins.end()) {
		    // this pgid contains fixed differential pins, skip loading it.
		    continue;
		}

                if (firstSite) {   // only use first site pins for bookkeeping
                    largestPgid = (pgid > largestPgid) ? pgid : largestPgid;
                    validPins.push_back(pgid);
                    PinML pin = UTL_GetPinMLFromPgid(pgid);
                    patternPins += pin;
                    sigId = (pgidToSigIdLookup.size() > 0) ? pgidToSigIdLookup[pgid] : -1;
                    if ((sigId > MAX_SIGNAL_ID_SIZE) || (sigId == -1)) {
                        char errMsg[1024];
                        if (sigId == -1) 
                            sprintf(errMsg, "No valid signal id provided by Resource Allocator for pgid %d.\n", pgid);
                        if (sigId > MAX_SIGNAL_ID_SIZE) 
                            sprintf(errMsg, "Signal ID (%d) is greater than maximum value allowed (%d).\n", sigId, MAX_SIGNAL_ID_SIZE);
                        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                            return false;
                    }
                    if (m_debugPrint) {   
                        std::cout << "PinName = " << (const char *)pinRec.GetPinName() << "  Pgid = " << pinRec.GetPgid() << " sigId = " << sigId << std::endl;
                    }
                    sigIdLookup.push_back(sigId);
                }

                std::map<int, std::map<int, bool> >::iterator pgidToSusageIter = PgidToSlotSUsage.find(pgid);
                if (pgidToSusageIter == PgidToSlotSUsage.end()) {
                    std::map<int, bool> slotSiteUsage;
                    slotSiteUsage[slot] = *si;
                    PgidToSlotSUsage[pgid] = slotSiteUsage;
                    loadResource[resourceNum] = true;
                }
                else {
                    std::map<int, bool>& slotSiteUsage = PgidToSlotSUsage[pgid];
                    std::map<int, bool>::iterator ssuiter = slotSiteUsage.find(slot);
                    if (ssuiter == slotSiteUsage.end()) {
                        slotSiteUsage[slot] = *si;
                        // first resource for this pgid and slot, load the compressed data for this resource.
                        loadResource[resourceNum] = true;
                    }
                    else
                        // aleady loaded by another site for this pgid on this slot
                        loadResource[resourceNum] = false;
                }

                if (m_debugPrint) { 
                    std::cout << "Tester Bus Resource item output: " << std::endl;
                    std::cout << Core::Resource(pinRec.GetTesterBusResourceItem()) << std::endl;
                }

                // set channels to operate upon for this resource
                reg.setResource(pinRec.GetTesterBusResourceItem());
                sigId = pgidToSigIdLookup[pinRec.GetPgid()];
                pMemAcc.setSigIDRegister(reg, mode, sigId);

                // setup mode register for parallel decompression
                pMemAcc.setModeRegister(reg, 0);   
            } // all pins on this site
            firstSite = false;
        } // all sites

        // Now use completely filtered pins to obtain resources for use later.
        iPins = UTL_GetInternalPinML(patternPins);
        patRsrcs = iPins.GetFilteredTesterBusResource();

        int size = validPins.size();
        if (m_debugPrint) {
            std::cout << "Valid pins from SetupPins(): " << std::endl;
            for ( int j = 0; j < size; j++ ) {
                const char *pinName = utlSrcPat.GetPinName(validPins[j]);
                std::cout << " SigIdx = " << j <<  ", PinName = " << pinName << ", Pgid  = " << validPins[j] << ", sigId = " << sigIdLookup[j] << std::endl;
            }
            std::cout << "\n" << std::endl;
            if ( size == 0 ) {
                std::cout << "  No valid pins from SetupPins() " << std::endl;
            }
        }
    }

    // Did we filter them all out?
    int patternPinCount = patternPins.GetNumPins();
    if ( patternPinCount == 0 ) {
        return bHasScan;
    }

    // setup the ResourcesToLoad map.only load the first site on that slot, other sites will be loaded by
    // the SigId pin replication



    // If we are in a scan pattern then set up the scan pin information
    // based on the filtered patternPin information.
    // Do Scan pins next.
    // TODO:  Expect at some point that these pins will be be filtered so
    // that we only get pins compiled for Stinger.  At the moment we are not
    // guaranteed anything.
    int scanPinCount = 0;
    UTL::PinML scanPins;  // will contain completely filtered scan pins
    UTLPatternType patType = utlSrcPat.GetPatternType();
    bHasScan = (patType.GetPatternContent() == UTL_SCAN_PAT);

    // If no scan then skip over pin processing.
    if ( bHasScan == false )
        return bHasScan;

    int nonNullScanCount = 0;

    PinML unfilteredScanPins = utlSrcPat.GetScanPins();
    UTL::PinML interimScanPins;  // will contain filtered scan pins per hardware and NULL pins.
    int interimScanCount = unfilteredScanPins.GetNumPins();

    if ( interimScanCount > 0 ) {
        utl_IPinML iPins;
        utl_IPinMLIter scanPinItr;
        if ( unfilteredScanPins.Valid() ) {
            iPins = UTL_GetInternalPinML(unfilteredScanPins);
            // Disable NULL_PINS and pins not of this hwType
            iPins.SetFilter(GetDigitalFilter(hwType));
            for ( scanPinItr = iPins.Begin(); !scanPinItr.End() ; scanPinItr++ ) {
                int pgid = (*scanPinItr).GetPgid();
                if ( pgid > largestPgid ) largestPgid = pgid;  // save off for later
                const PinML pin = UTL_GetPinMLFromPgid(pgid);
                interimScanPins += pin;
                scanPinCount++;
            }
            // Now filter scan pins based on whether we can find them in the patternPins.
            // This filters them on their compile type.
            if ( scanPinCount > 0 ) {
                scanPinCount = 0;   // starting yet another filter
                PinMLIter s1;
                for ( s1 = interimScanPins.Begin(); !s1.End(); ++s1 ) {
                    int pinLoc = patternPins.Find(*s1);
                    if ( pinLoc != -1 ) {   // found it in the patternPins
                       scanToPatternPins.push_back(pinLoc);
                       int pgid = UTL_GetPgidFromPinML(*s1);
                       validScanPins.push_back(pgid);
                       scanPins += (*s1);
                       scanPinCount++;
                    }
                }
            }
        }
        if (scanPinCount > 0) {
        // Now use completely filtered pins to obtain resources for use later.
           iPins = UTL_GetInternalPinML(scanPins);
           scanRsrcs = iPins.GetFilteredTesterBusResource();
        }
    }
    bHasScan = (scanPinCount > 0) ? true : false;  // did we filter all the pins out or not?
    return bHasScan;
}  // end of SetupPins

#define DDR 0 
#define SDR 1 

namespace {
    int testMode = 0; // 0 = do normal, 1 = force serial, 2 = force threaded.
    class MPLoader : public LTXC::Cosmos::FutureData {
    public:

	MPLoader(const Core::Resource &rsrc, 
		 unsigned int startAddr,
		 const std::vector<std::vector<int16_t> > & vBuf, 
		 const std::vector<std::vector<unsigned int> >& blockCompressedSize, 
		 const std::vector<int> & validPins,
		 int signalCount, 
		 int currentBlock, 
		 bool dmaUsed,
		 MP_ucVld &iosVld,
		 bool isScan,
		 const std::vector<int> & validScanPins,
		 const std::vector<int> & pgidToSigIdLookup,
		 const std::vector<unsigned int > & chanOffsetMap);
	virtual void UserCode();
	void CheckForErrors();
    private:
	const Cosmos::BitMask sites;
	const Core::Resource Rsrc;
	unsigned int StartAddr;
	const std::vector<std::vector<int16_t> > & VBuf;
	const std::vector<std::vector<unsigned int> >& BlockCompressedSize;
	const std::vector<int> & ValidPins;
	int SignalCount;
	int CurrentBlock;
	bool DmaUsed;
	MP_ucVld &IosVld;
	bool IsScan;
	const std::vector<int> & ValidScanPins;
	const std::vector<int> & PgidToSigIdLookup;
	std::vector<unsigned int > ChanOffsetMap;
	~MPLoader(); 				// Only deletable by base class destroy method
	MPLoader(const MPLoader&);		// Disable
	MPLoader &operator=(const MPLoader&);	// Disable
    };

    MPLoader::
    MPLoader(const Core::Resource &rsrc, 
	     unsigned int startAddr,
	     const std::vector<std::vector<int16_t> > & vBuf, 
	     const std::vector<std::vector<unsigned int> >& blockCompressedSize, 
	     const std::vector<int> & validPins,
	     int signalCount,
	     int currentBlock, 
	     bool dmaUsed,
	     MP_ucVld &iosVld,
	     bool isScan,
	     const std::vector<int> & validScanPins,
	     const std::vector<int> & pgidToSigIdLookup,
	     const std::vector<unsigned int > & chanOffsetMap) :
	FutureData(), sites(rsrc.getSites()),
	Rsrc(rsrc),
	StartAddr(startAddr),
	VBuf(vBuf),  
	BlockCompressedSize(blockCompressedSize), 
	ValidPins(validPins),
	SignalCount(signalCount),
	CurrentBlock(currentBlock), 
	DmaUsed(dmaUsed),
	IosVld(iosVld),
	IsScan(isScan),
	ValidScanPins(validScanPins),
	PgidToSigIdLookup(pgidToSigIdLookup),
	ChanOffsetMap(chanOffsetMap)
    {
    }

    MPLoader::
    ~MPLoader()
    {
    }

    void MPLoader::
    UserCode()
    {
	Core::SiteHelper siteHelper(sites);
	MP_PatMemHwAccess pMemAcc;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	Core::HWContext::ResourcePusher pushit(hwc, Rsrc);
	pMemAcc.setVecAddr(hwc, StartAddr);


	for (int sigIdx = 0; sigIdx < SignalCount; sigIdx++ ) {
	    int pgid = 0;
	    if( IsScan ) {
		pgid = ValidScanPins[sigIdx];
	    }
	    else {
		pgid = ValidPins[sigIdx];
	    }

	    // does this pgid have an resource on this segment?
	    PinML pin = UTL_GetPinMLFromPgid(pgid);
	    utl_IPinML iPin = UTL_GetInternalPinML(pin);
	    LTXC::Core::Resource sigRsrc(iPin.GetFilteredTesterBusResource());
	    sigRsrc &= Rsrc;
	    if(sigRsrc.empty()) continue;

	    // load data to memory
	    unsigned int numBytes = BlockCompressedSize[sigIdx][CurrentBlock];
	    // total (number of bytes returned)/4 gives us 32 bit words + 1 32 bit word of header.
	    // if numBytes is not divisable by 4 then we need an additional 32 bit word to account
	    // for.	    
	    unsigned int packetSize = ((numBytes % 4) == 0) ? ((numBytes / 4) + 1) : ((numBytes / 4) + 2);
	    const unsigned int *buf = (const unsigned int *)&VBuf[sigIdx][0];
	    reg.setResource(sigRsrc);
	    pMemAcc.loadCompressedStreamToPatMemory(reg, *buf, packetSize, DmaUsed);
	} 
	pMemAcc.completeLoadCompressedStreamToPatMemory(hwc, DmaUsed);
	
	IosVld.load(Rsrc);
	pMemAcc.completeLoadStreamToPatMemory(hwc);
    }

    void MPLoader::
    CheckForErrors()
    {
	if (hasException()) {
	    if (getBaseException() != NULL)
		UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
	    else if (!getStdExceptionString().empty())
		UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
	    else 
		UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in MPT pattern data load");
	}
    }

    class MPThreadedLoader { 
    public:
	MPThreadedLoader();
        void initLoader(const Core::Resource &rsrc);
	void waitForDone();
	void triggerStart(const Core::Resource &rsrc, 
			  unsigned int startAddr,
			  const std::vector<std::vector<int16_t> > & vBuf, 
			  const std::vector<std::vector<unsigned int> >& blockCompressedSize, 
			  const std::vector<int> & validPins,
			  int signalCount, 
			  int currentBlock, 
			  bool dmaUsed,
			  MP_ucVld &iosVld,
			  bool isScan,
			  const std::vector<int> & validScanPins,
			  const std::vector<int> & pgidToSigIdLookup,
			  const std::map<unsigned int, std::vector<unsigned int > > & segChanOffsetMap);

    private: 
	MPThreadedLoader(const MPThreadedLoader&); // Disallow copies of any kind.
	MPThreadedLoader &operator=(const MPThreadedLoader&);

	typedef Cosmos::ManagedObjectVector<MPLoader> ThreadTable;
	ThreadTable m_thread_objs;
    };

    MPThreadedLoader::MPThreadedLoader()
    {
	if(MP_PatternLV::m_singleThreadPatLoad) {
	    testMode = 1;
	}
	if (testMode)
	    std::cout << "MPThreadedLoader forced to:"
		      << ((testMode == 1) ? "Serial" : "Threaded")
		      << ", mode :" << pthread_self() << std::endl;
    }

    void MPThreadedLoader::waitForDone() {
	Cosmos::MicroSecDelay timOut(500000);
	for(ThreadTable::const_iterator itr(m_thread_objs.begin()), etr(m_thread_objs.end()); itr != etr; ++itr)
	    (*itr)->waitForDone(timOut);
	for(ThreadTable::const_iterator itr(m_thread_objs.begin()), etr(m_thread_objs.end()); itr != etr; ++itr)
	    (*itr)->CheckForErrors();
	m_thread_objs.clear();
    }

    void MPThreadedLoader::triggerStart(const Core::Resource &rsrc, 
					unsigned int startAddr,
					const std::vector<std::vector<int16_t> > & vBuf, 
					const std::vector<std::vector<unsigned int> >& blockCompressedSize, 
					const std::vector<int> & validPins,
					int signalCount, 
					int currentBlock, 
					bool dmaUsed,
					MP_ucVld &iosVld,
					bool isScan,
					const std::vector<int> & validScanPins,
					const std::vector<int> & pgidToSigIdLookup,
					const std::map<unsigned int, std::vector<unsigned int > > & segChanOffsetMap)
    {
	bool forceSerial(testMode == 1);
	if (testMode == 2) forceSerial = false;

	LTXC::Core::SegmentRsrcIter segItr(rsrc);
	Cosmos::FutureData::ThreadPool::Reserve(segItr.numItems());
	MPLoader *ptr;
	int segIdx = 0;
	for (; !segItr.atEnd(); ++segItr, ++segIdx ) { // for each segment resource
	    std::vector<unsigned int > chanOffsetMap;
	    std::vector<unsigned int > &chanOffsetMapRef = chanOffsetMap;
	    if ( isScan ) {
		unsigned int segId = (*segItr).getRegisterBus().getUid();
		std::map<unsigned int, std::vector<unsigned int > >::const_iterator iter = segChanOffsetMap.find(segId);
		if(iter != segChanOffsetMap.end()) {
		    chanOffsetMapRef = iter->second;
		}
	    }
	    ptr = new MPLoader(*segItr, startAddr, vBuf, blockCompressedSize, validPins, signalCount, currentBlock, dmaUsed, iosVld, isScan, validScanPins, pgidToSigIdLookup, chanOffsetMapRef);
	    if(forceSerial) {
		ptr->UserCode();
	    }
	    else {
		m_thread_objs.push_back(ptr);
		ptr->triggerExecution();
	    }
	}
    }
}


bool MP_PatternLV::GlobalMappingModified(const LTXC::MP::NSResourceAllocatorSlice* pResAllocSlice)
{
    bool mappingModified = false;
    if (m_dirIdMapping.size()==0)
        mappingModified = true;

    if (mappingModified == false) {
        // check to see if the dirId mapping has changed.
        for (std::map<unsigned int, int>::iterator dirIdIter = m_dirIdMapping.begin(); dirIdIter != m_dirIdMapping.end() && mappingModified == false; dirIdIter++) {
            unsigned int dirId = dirIdIter->first;
            int origDirIdIndex = dirIdIter->second;
            if (origDirIdIndex != pResAllocSlice->GetIOSMapEntryIndex(dirId))
                mappingModified = true;
        }
    }
    return mappingModified;
}

void MP_PatternLV::
UpdateGlobalMapping(UTLDigitalSlice slice, const LTXC::MP::NSResourceAllocatorSlice* pResAllocSlice, UTLSrcPatVarSupport utlSrcPat)
{

    // update the mapping for the dirIds used by this pattern object.
    std::set<unsigned int> dirIds;
    utlSrcPat.GetDirIdsBySlice(slice, dirIds);
    for (std::set<unsigned int>::iterator dirIdIter = dirIds.begin(); dirIdIter != dirIds.end(); dirIdIter++) {
        unsigned int dirId = *dirIdIter;
        int dirIdIndex = pResAllocSlice->GetIOSMapEntryIndex(dirId);
        m_dirIdMapping[dirId] = dirIdIndex;
        
    }

}

//-------------------------------------------------------------------------------------------------------
// Called from MP_Pattern::Load for each slice of the pattern.
//-------------------------------------------------------------------------------------------------------
bool MP_PatternLV::LoadSlice(UTLDigitalSlice slice, bool completeLoad, int hwType)
{

    if (validData == false)
        return false;

    bool verifyStatus = true;
    m_timeLoadVecData = 0.0;
    m_timeLoadOpCodes = 0.0;
    m_timeLoadScanData = 0.0;

    char errMsg[1024];
    bool status = true;
    if (loaderStatus & MP_InitialLoad)
        completeLoad = true;
    else
        completeLoad = false;

    // we don't have incremental load yet, so just reload everything if of the pattern
    // dirty bits are set.
    UTLPatternSupport utlPat = patLV.GetParent();
    UTLSrcPatVarSupport utlSrcPat =  patLV.GetSourcePatLV();

    int namespaceId = utlPat.GetPatternNameSpace().GetID();
    
    MP::NSResourceAllocator *pResAlloc = MP::RsrcAllocManager::Instance()->GetResourceAllocator(namespaceId);
    if (pResAlloc == NULL)
        {
            sprintf(errMsg, "Problems encounted in \"LoadSlice\" obtaining resource allocator for namespaceId<%d>d>.", namespaceId);
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return (false);
        }
    const MP::NSResourceAllocatorSlice *pResAllocSlice = pResAlloc->GetSlice(slice);
    if (pResAllocSlice == NULL)
        {
            sprintf(errMsg, "Problems encounted in \"LoadSlice\" obtaining resource allocator for DomainId<%d> and DataRatio<%d>.", slice.GetDomainId(), slice.GetDataRatio());
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return (false);
        }

    bool forceReload = (utlPat.GetPatternStatus() && UTL_PAT_FORCE_RELOAD);
    bool patternStale = (loaderStatus & MP_StaleVectors);
    bool transCountModified = (pResAllocSlice->GetPatternDataTransactionCount() != m_PatternLoadTransactionCount);
    if ( forceReload || patternStale || transCountModified) {

        // validate the instruments
        if (!UTL_RESOURCE_MANAGER::instance()->IsValidHardwareType(hwType))
            return (true);  // nothing to load

        // update the pattern transaction count
        m_PatternLoadTransactionCount = pResAllocSlice->GetPatternDataTransactionCount();

        // possbile global mapping change, check to see if a reload is required
        if (forceReload == false && patternStale == false && GlobalMappingModified(pResAllocSlice) == false) {
            return true;
        }

        if (transCountModified) {
            completeLoad = true;
            loaderStatus = MP_InitialLoad;
        }

        UpdateGlobalMapping(slice, pResAllocSlice, utlSrcPat);

    SitesContext sitesContext(LOADED_SITES_TYPE);
	Cosmos::CpuTickTime startVectorTime;

        int digType = UTLPatternSupport::GetDigitalTypeId("MP");

        int dataRatio = slice.GetDataRatio();

        std::vector<int> validPins;
        std::vector<int> sigIdLookup;    // index yields sigId
        std::vector<int> validScanPins;  // the pgid equivalent of scanPins - built during filtering
        std::vector<int> scanToPatternPins;  // a scan index yields an equivalent pin index where the pin is located in patternPins
        std::set<int> slotList;          // which slots are the active sites
        std::map<int, bool> loadResource;

        int largestPgid = 0;

        Core::Resource patRsrcs;
        Core::Resource scanRsrcs;

        // Hook up when Frank has the API in place.
        // std::map<unsigned int, unsigned int> & pgidToSigIdMap = pResAlloc->GetPgidToSigIdMap();
        const std::vector<int>& pgidToSigIdLookup = MP::RsrcAllocManager::Instance()->GetPgidToSignalIdVector();

        if (pgidToSigIdLookup.size() == 0)
        {
            sprintf(errMsg, "Problems encounted in \"LoadSlice\" obtaining resource allocator mapping of pgid to sigid.");
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return (false);
        }

        bool bHasScan = SetupPins(hwType, digType, utlSrcPat, validPins, validScanPins, sigIdLookup, scanToPatternPins, largestPgid, patRsrcs, scanRsrcs, pgidToSigIdLookup, DDR, loadResource);

        // get register object from current hardware context for this CPU thread.
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, patRsrcs);
        Core::Register& reg(hwc.getRegister());
        
        unsigned int startAddr = (parallelPhysicalAddr / m_NumWordsPer32) * 32;   // convert word address to vector address
        if (m_debugPrint || m_printAddrOnly)
        {
            std::cout << "Loading pattern " << utlSrcPat.GetName() << " at location " << startAddr << ", physical_addr = " << parallelPhysicalAddr <<  std::endl;
        }

        int signalCount = validPins.size();
        if ((validPins.size() == 0) && (validScanPins.size() == 0))
        {
            //Exit quietly if nothing to do.
            //std::cout <<  "All pins filtered out.  No MPT pattern pins. Unable to load pattern " << utlSrcPat.GetName().c_str() << std::endl;
            ResetLoaderStatus(MP_StaleVectors);
            SetLoaderStatus(MP_PatternLoaded);
            ResetForcePatternReloadFlags(/* MP_StaleVectors*/);
            return (0);
        }

        // setup segments 
        {
            Core::Resource rsrcsPatAndScan(patRsrcs);
            rsrcsPatAndScan += scanRsrcs;
            for (LTXC::Core::SegmentRsrcIter segItr(rsrcsPatAndScan); !segItr.atEnd(); ++segItr)
            {
                int slot = (*segItr).getSlotId();
                slotList.insert(slot);
            }
        }
        DataLookUpTable dataLookup(largestPgid + 1);
        for (int sigIdx = 0; sigIdx < signalCount; ++sigIdx)
        {
            const LTXC::MP::MP_DataLookUp& pinMap = pResAllocSlice->GetPatternData(validPins[sigIdx]);
            dataLookup[validPins[sigIdx]] = pinMap;
        }

        if (!dataLookup.empty())
        {
            status = BuildParallelGWIDTable(signalCount, utlSrcPat, dataLookup, validPins);
        }
        int numBlocks = utlSrcPat.GetNumDigitalSliceBlocks(slice, UTL_NormalBlk);
        if (blockBackgroundIds.empty()) //if this is a first time loading
        {
            blockBackgroundIds.resize(numBlocks);
        }

        // TODO: add major implementation of pattern load
        int scanPinCount = validScanPins.size();
        std::map<int, int> pgidToScanIdLookup;

        int blockVectorCount = utlPat.GetVectorBlockSize();

        int currentBlock = 0;
        int currentVector = 0; //vector index inside the translated block
        int sigIdx;

        unsigned int *dataPtr = NULL;
        int dataSize = 0;
        const int bitsPerPin = 3;

        vector<vector<int16_t> > unCompBlockVectorData;
        unCompBlockVectorData.resize(largestPgid + 1);

        int64_t *blockScanOffsets;
        int blockStartOffset;


        std::vector<int> label_locations;

        blockBackgroundIds[0] = 0; //by default


        int scanElem = 0;
        unsigned int crc8, crc32;

        int current_inst_block_num = -1;

        // Set DCMP_CSR mode register for parallel pattern load
        for (LTXC::Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr) {
            MP_PatMemHwAccess pMemAcc;
            Core::Resource rsrc(segItr.getFirstResourceItem());
            reg.setResource(rsrc);
	    const unsigned int PAR_MODE = 0x0;
	    int mode = PAR_MODE;
            pMemAcc.setModeRegister(reg, mode);

            if ( m_dmaUsed ) {
               pMemAcc.setDmaDCMPRegister(reg);
            }
        }

	bool loadCompressedData = true;

        // In a compressed file, each is variable-length record. So we need to store pin compressed data size for each data block.
        std::vector<std::vector<unsigned int> > blockCompressedSize(signalCount, std::vector<unsigned int>(numBlocks)); // indexed by [SigIndex][BlockNum]

       	MPThreadedLoader threaded_loader;

        const int headerLength = 2;  // 2 int16 = 32 bits
	bool useVBuf1 = false;
	int bufferSize = blockVectorCount + headerLength;
	std::vector<std::vector<int16_t>> vBuf1(signalCount, std::vector<int16_t>(bufferSize));
	std::vector<std::vector<int16_t>> vBuf2(signalCount, std::vector<int16_t>(bufferSize));

	MP_ucVld iosVld1(IOS_STRM_KW, startAddr, patRsrcs);
	MP_ucVld iosVld2(IOS_STRM_KW, startAddr, patRsrcs);

        for (currentBlock = 0; currentBlock < numBlocks; currentBlock++)
        {
            if ((Core::TesterBus::TesterItf::isSimMode() == true) && (currentBlock >= 2) && (!(m_debugPrint))) {
                // Under simulator exercises the block loading code / logic
                // for couple of blocks only
                break; // out of for ( int currentBlock = 0; ...) loop
            }


            int numVecs = utlSrcPat.GetDigitalSliceBlockSize(slice, currentBlock, UTL_NormalBlk);
	    bool block_dirty = utlSrcPat.IsDigitalSliceBlockDirty(slice, currentBlock,  UTL_NormalBlk);
	    if (block_dirty == false && completeLoad == false) {
		startAddr += numVecs;
		continue;
	    }

            //---------------------------------------------------------------------------
            // Read vector data for all the pins, put them into the vBuf1 or vBuf2 buffer
	    //---------------------------------------------------------------------------
            for (sigIdx = 0; sigIdx < signalCount; sigIdx++)
            {
                // Read the compressed data.

                int16_t *dataBuffer;
		if(useVBuf1) {
		    dataBuffer = &vBuf1[sigIdx][0];
		} 
		else {
		    dataBuffer = &vBuf2[sigIdx][0];
		}

                dataBuffer[0] = 0; dataBuffer[1] = 0;
                int pgid = validPins[sigIdx];

                // Get Compressed data.  numDataBytes is number of bytes of compressed data
                int numDataBytes = utlSrcPat.GetVectorData(currentBlock, UTL_NormalBlk, pgid, &dataBuffer[headerLength], bufferSize - headerLength, loadCompressedData, completeLoad);
		if ( loadCompressedData ) {
		    blockCompressedSize[sigIdx][currentBlock] = numDataBytes;
		}
		if (numDataBytes == -1)
                {
                    sprintf(errMsg, "Problems encountered in \"LoadSlice\" where there may be an invalid block number, invalid pin, or the buffer may be too small.");
                    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                    status = false;
                    break;
                }

		unsigned int *buf = (unsigned int *)dataBuffer;
                if (sigIdLookup.size() > 0)
                {
		    int sigId = sigIdLookup[sigIdx];

		    const unsigned int COMPRESSED_VLD_FRAME_HEADER = 0xDC0DE;

		    // Frame Header(bits[31-12]) + SigID/ScanId (bits[11-0]) - build as Big Endian to conform.
		    unsigned int temp = (COMPRESSED_VLD_FRAME_HEADER << 12) + sigId;
		    unsigned int temp2 = (((temp & 0xff) << 24) | ((temp & 0xff00) << 8) | ((temp & 0xff0000) >> 8) | ((temp >> 24) & 0xff));
		    buf[0] = temp2;
		    unsigned char *bp = (unsigned char *)(void *)&buf[1];
		    bp += numDataBytes;
		    while ((numDataBytes % 4) != 0)
		    {
			*bp = 0;
			++bp;
			++numDataBytes;
		    }

		    //Only need to prepend frame + ID to front end of databuffer - per Gary

		    // ||<---------------- 32 bits --------------->||
		    // ||---Frame Header (0xDC0DE) + ID (12bits)---||
		    // ||---Packet Length (24 bits) + CRC8---------||  CRC8 and CRC32 are already in the compressed data
		    // ||-----------Token-Data Word #1-------------||
		    // ||-----------Token-Data Word #2-------------||
		    // ||-----------Token-Data Word #3-------------||
		    // ||------------------------------------------||
		    // ||-----------Token-Data Word #n-------------||  padded with  0 to make it aligned at 32-bit boundary
		    // ||----------------CRC 32--------------------||  already in the compressed data

		    if (m_debugDumpVld)
		    {
			// uncompressed data for debug
			vector<int16_t> &uncompDataBuffer = unCompBlockVectorData[pgid];
			uncompDataBuffer.resize(bufferSize);
			uncompDataBuffer[0] = 0; uncompDataBuffer[1] = 0;
			// Get uncompressed data for debugging.
			int numVectorData = utlSrcPat.GetVectorData(currentBlock, UTL_NormalBlk, pgid, &uncompDataBuffer[headerLength], bufferSize - headerLength, false, completeLoad);

			int pgid = validPins[sigIdx];
			const char *pinName = utlSrcPat.GetPinName(pgid);

			MP_ucVld cmprsVld(END_STRM_KW, startAddr, patRsrcs);
			
			cmprsVld.dumpCmprsdVld((unsigned char *)buf, numDataBytes + 4);
			// uncompressed data for debug.
			if (numVectorData <= 0)
			{
			    numVectorData = 0x2000;
			}
			int16_t *unCompBuf = &(unCompBlockVectorData[pgid].front());
			cmprsVld.dumpUnCompVld((int16_t *)unCompBuf, numVectorData, pgid, sigIdx, sigId, pinName,
					       utlSrcPat, namespaceId, slice);
		    }
		}
                else
                {
                    sprintf(errMsg, "Problems encountered in \"LoadSlice\" SignalID lookup table is empty.");
                    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                    status = false;
                    break;
                }
	    }

            // Get the local direction ids on each vector of this block.
            // There is a direction id on every vector (not just mod 8 vectors).
            //---------------------------------------------------------------
            // Build the entries in the instruction vector (OPC) binary format
            // for this vector block.
            //---------------------------------------------------------------
            //  ||<--------------- 32 bits --------------->||
            //  ||    7    6    5    4    3    2    1    0 ||
            //  ||IOS                     <-  Vector Len ->||
            //  || IOS N+3 | IOS N+2 | IOS N+1 | IOS N     ||
            //  || IOS N+7 | IOS N+6 | IOS N+5 | IOS N+4   ||
            //  ||END                                      ||
            //  ||<------------  CRC32 ------------------->||

            std::vector<unsigned int> directionIds;
            utlSrcPat.GetVectorDirIdsBySlice(slice, currentBlock, directionIds);
            // Get the local to global mapping for the direction ids for this pattern.
            // These are slice based local direction ids that are seen on the vector.
            std::vector<unsigned int> ltog_direction_array = utlSrcPat.GetLDirIdToDirIdLookup();
            // Get info from Resource Allocator where we mapped each global direction id
            // to an entry in the IOS Map.  Get the index where the IOS channel settings for
            // this direction id are stored in the map.

	    MP_ucVld *iosVld;
	    if(useVBuf1) {
		iosVld = &iosVld1;
	    }
	    else {
		iosVld = &iosVld2;
	    }

            iosVld->init(IOS_STRM_KW, startAddr, patRsrcs);

            int numDirectionIds = directionIds.size();
            for (int ii = 0; ii < numDirectionIds; ii++)
            {
                unsigned int localDirId = directionIds[ii];
                unsigned int globalDirId = ltog_direction_array[localDirId];
                const int address = pResAllocSlice->GetIOSMapEntryIndex(globalDirId);
                unsigned int loc = address;
                if (loc > 512)
                {
                    char errMsg[1024];
                    sprintf(errMsg, "Invalid IOSMapEntryIndex encountered when obtaining direction information.");
                    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                    status = false;
                    break;
                }
                iosVld->addData((unsigned char)loc);
            }
            iosVld->endData();

	    //---------------------------------------------------------------------------
            // Wait for the load of last vector block data to be done
	    //---------------------------------------------------------------------------
	    threaded_loader.waitForDone();

	    //---------------------------------------------------------------------------
            // Start load the next vector block data
	    //---------------------------------------------------------------------------
	    std::map<unsigned int, std::vector<unsigned int > > segChanOffsetMap;
	    if(useVBuf1) {
		threaded_loader.triggerStart(patRsrcs, startAddr, vBuf1, blockCompressedSize, validPins, signalCount, currentBlock, m_dmaUsed, *iosVld, false, validScanPins, pgidToSigIdLookup, segChanOffsetMap);
		useVBuf1 = false;
	    }
	    else {
		threaded_loader.triggerStart(patRsrcs, startAddr, vBuf2, blockCompressedSize, validPins, signalCount, currentBlock, m_dmaUsed, *iosVld, false, validScanPins, pgidToSigIdLookup, segChanOffsetMap);
		useVBuf1 = true;
	    }
	    
            if (m_debugPrint || m_printAddrOnly)
                std::cout << "    Loading pattern pid = " << patLVId << " block(" << currentBlock << ") at memory location " << startAddr << std::endl;

            startAddr += numVecs;

	} // end of loop each data block
        threaded_loader.waitForDone();
        if (status == false) return status;

	Cosmos::CpuTickTime stopVectorTime;
        m_timeLoadVecData = stopVectorTime.time(startVectorTime);

	


	//-----------------------------------------------------

	Cosmos::CpuTickTime startOpCodeTime;

	int vec_offset = 0;
	bool microBlockStatus = true;

        // Load the opcodes, micro-instructions are stored in the data ratio 1 slice.
        startAddr = (parallelPhysicalAddr / m_NumWordsPer32) * 32;   // convert words into vector address
        UTLDigitalSlice DataRatio1Slice(slice.GetDomainId(), 1);
        int numMicroBlocks = patLV.GetNumBlocks();

        for (int microBlockNum = 0; microBlockNum < numMicroBlocks; microBlockNum++)
        {

            if ((Core::TesterBus::TesterItf::isSimMode() == true) && (microBlockNum >= 2) && (!(m_debugPrint))) {
                // Under simulator exercises the block loading code / logic
                // for couple of blocks only
                break; // out of for ( int currentBlock = 0; ...) loop
            }

            // Get micro instruction data : Get Indirect Data which was written using AllocateTSBlockData() by translator.
            unsigned int indirectSize = 0;
            std::vector<unsigned int> indirectBuf;
            // index MP_BLockDataSize contains buffer size needed for getting data blob
            int size = sizeof(unsigned int);
            int bytesRead = patLV.GetTSBlockData(microBlockNum, MP_BLOCK_DATA_SIZE, (void *)&indirectSize, size, false, true);
            if (indirectSize > 0)
            {
                indirectBuf.resize(indirectSize);
                dataPtr = &(indirectBuf[0]);
                // index MP_BlockData contains data blob
                bytesRead = patLV.GetTSBlockData(microBlockNum, MP_BLOCK_DATA, (void *&)dataPtr, indirectSize, false, true);
            }
            if ((bytesRead == -1) || (indirectSize <= 0))
            {
                sprintf(errMsg, "Unable to load pattern '%s'. Problems obtaining Indirect Data.\n", utlSrcPat.GetName().c_str());
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                return (false);
            }

            int numMicros = 0;
            std::vector<unsigned int> expectUnist;
            if (dataPtr)
            {
                MP_PatMemHwAccess pMemAcc;
                MP_InstrData instrData;
                const std::map<unsigned int, int>& globalRptIAddr = pResAllocSlice->GetRPTIAddr();
                instrData.Serialize(dataPtr);
                if (m_debugPrint)
                    instrData.Print();
                numMicros = instrData.GetElemCount();


                //---------------------------------------------------------------
                // Build the entries in the instruction vector (OPC) binary format
                // for this vector block.  These entries were built up by block
                // and there is one entry for every 8 vectors.
                //---------------------------------------------------------------
                //  ||<--------------- 32 bits ------------>||
                //  || 7    6    5    4    3    2    1    0 ||
                //  ||OPC   X    X    X    <-- Vector Len ->||
                //  ||<----------- OPC N------------------->||
                //  ||<----------- OPC N+2 ---------------->||
                //  ||<----------- OPC N+3 ---------------->||
                //  ||<----------- OPC N+4 ---------------->||
                //  ||<----------- OPC N+5 ---------------->||
                //  ||<----------- ......... -------------->||
                //  ||<----------- OPC M ------------------>||
                //  ||END   X    X    X    X    X    X    X ||
                //  ||<--------------- CRC32 -------------->||
                //
                MP_ucVld opcVld(OPC_STRM_KW, startAddr, patRsrcs);
                unsigned int simVecAddr = startAddr;
                // int numOpcodes = indirectSize / 8;
                int numOpcodes = *dataPtr;

                // only get the RPTI local table once.
                std::map<unsigned int, std::vector<int> > rptiTable = GetRptILookupTable();
                unsigned int rptValue = 0;
                for (int ii = 0; ii < numOpcodes; ii++)
                {
                    unsigned int tmp[2];
                    unsigned int *tmpPtr = tmp;
                    unsigned int opcode;
                    instrData[ii].GetOpcode(&opcode);
                    if (instrData[ii].ContainsMatchPipeline()) {
                        unsigned int operand = utlPat.GetPatternMatchPipeline() -2;
                        instrData[ii].SetOperand(operand);
                    }

                    if (opcode == IndirRpt)
                    {
                        // convert to global indirect data address
                        unsigned int operand;
                        int rptIindex = 0;
                        instrData[ii].GetOperand(&operand);
                        unsigned int rptValue = GetRptIByIndex(operand);
                        const std::map<unsigned int, int> ::const_iterator globalRptIterator = globalRptIAddr.find(rptValue);
                        if (globalRptIterator != globalRptIAddr.end()) // found the value in the table
                        {
                            rptIindex = globalRptIterator->second;
                        }
                        else
                        {
                            sprintf(errMsg, "Unable to process the micro instruction <RPT %d> ", rptValue);
                            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                            return (false);
                        }
                        instrData[ii].SetOperand(rptIindex);
                    }
                    // simulation support
		    if ((Core::TesterBus::TesterItf::isSimMode() == true) && ((microBlockNum < 2) || (m_debugPrint))) 
                    {
                        unsigned int simOpcode =  opcode;
                        unsigned int simOperand;
                        instrData[ii].GetOperand(&simOperand);
                        LTXC::Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
                        LTXC::Core::Register& reg(hwc.getRegister());
                        for (LTXC::Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr)
                        {
                            // set channels to operate upon for this segment
                            reg.setResource(*segItr);
                            simOpcode =  opcode;
                            instrData[ii].GetOperand(&simOperand);
                            pMemAcc.setOpcodeOperand(reg, simVecAddr, simOpcode, simOperand);
                        }
                        simVecAddr += 8;
                    } // end simulation


                    instrData[ii].Save(tmpPtr);
                    opcVld.addData(tmp[0]);

		    if (m_verifyPat) 
			expectUnist.push_back(tmp[0]);
                }
                opcVld.endData();
                opcVld.load();

                // ****************************************************************************************************
                //   TBD: TEMPORARY until FPGA is fixed to handle complete block loads and then flush and check errors
                // ****************************************************************************************************
                pMemAcc.completeLoadStreamToPatMemory(hwc);
            }

            startAddr += numMicros*dataRatio;
	    vec_offset += numMicros;
        }


	//-----------------------------------------------------
	// verify pattern data in memory
	//-----------------------------------------------------
	if(m_verifyPat && !Core::TesterBus::TesterItf::isSimMode()) {
	    verifyStatus = VerifyPattern(slice, hwType);
	}

	Cosmos::CpuTickTime stopOpCodeTime;
	m_timeLoadOpCodes = stopOpCodeTime.time(startOpCodeTime);

	//--------------------------------------------------------

        std::vector<int> pgidToScanPinIndex(largestPgid + 1, -1);

        /*
        if (bHasScan) {  // turn scan off for now - TEMPORARY
           std::cout << "    Currently not loading scan patterns " << std::endl;
           bHasScan = false;  
        }
        */

        if (bHasScan && (!dataLookup.empty()))
        {
	    Cosmos::CpuTickTime startScanDataTime;

            for (int pPin = 0 ; pPin < signalCount; pPin++) { 
                int pgid = validPins[pPin];
        
                // only set the DCMP_CSR mode when streaming scan data
                int mode = 1;   // 0 = default is parallel, 1 = scan
                PinML pin = UTL_GetPinMLFromPgid(pgid);
                utl_IPinML iPin = UTL_GetInternalPinML(pin);
                const Core::Resource scanRsrc(iPin.GetFilteredTesterBusResource());
                for (LTXC::Core::SegmentRsrcIter segItr(scanRsrc); !segItr.atEnd(); ++segItr) {
                    // set channels to operate upon for this segment
                    reg.setResource(*segItr);
                    MP_PatMemHwAccess pMemAcc;
		    pMemAcc.setSigIDRegister(reg, 0, -1);  // data ratio always 0 for scan ??
                }
            }
            status = BuildScanGWIDTable(scanPinCount, utlSrcPat, dataLookup, validScanPins,
                                        pgidToScanPinIndex, scanToPatternPins);
            // Now load scan after all the parallel has been loaded.  The Scan GWID tables overwrite the parallel
            // GWID tables so we have to wait and do scan here.
            LoadScanData(slice, utlSrcPat, validScanPins, pgidToScanIdLookup, scanRsrcs, completeLoad, loadResource);
            if (m_debugPrint || m_printAddrOnly)
                std::cout << "    Loading scan = " << patLVId << " block(" << currentBlock << ") at memory location " << startAddr << std::endl;

	    Cosmos::CpuTickTime stopScanDataTime;
	    m_timeLoadScanData = stopScanDataTime.time(startScanDataTime);
	}

        if (m_printAddrOnly)
        {
            std::cout << "Processing slotList, size =" << slotList.size() << std::endl;
        }
        MP_PatternLVManager *lvManager = MP_PatternLVManager::Instance();
        for (std::set<int>::iterator slotItr = slotList.begin(); slotItr != slotList.end(); ++slotItr)
        {
            lvManager->DisableSegmentLoading(*slotItr);
            if (m_printAddrOnly)
            {
                std::cout << " Excluding slot " << (*slotItr) << std::endl;
            }
        }
        ResetLoaderStatus(MP_PatternStale);
        SetLoaderStatus(MP_PatternLoaded);
    }  // if (loadStatus & MP_StaleVectors)
    if (m_debugDump)
        DebugDump(stdout, 0);

    if (status == true)
	status = verifyStatus;
    return (status);
}



/********************************************************/
//  Scan isn't finished in UDIG - need these changes.  
//  We don't really know the methods we'll be using yet 
//  So I just used some dummy names to reflect what we 
//  need to get to process scan.
/********************************************************/
bool MP_PatternLV::LoadScanData(UTLDigitalSlice slice, 
				UTLSrcPatVarSupport &utlSrcPat, 
				std::vector<int> &validScanPins, 
				std::map<int,int> &pgidToScanIdLookup,  
				LTXC::Core::Resource &scanRsrcs, 
				bool completeLoad, 
				std::map<int, bool>& loadResource)
{
    bool status = true;
    MP_PatMemHwAccess pMemAcc;
    UTLPatternSupport utlPat = patLV.GetParent();
    int scanPinCount = validScanPins.size();

    std::map<int, MP_WFCellType> pgidToPinType; // FIXME remove if not required
    MP_ScanSetup *scanSetup = MP_ScanSetup::getScanSetup(scanConfigId);	
    int maxScanPins = 0;
    if (scanSetup) {
        if (completeLoad == false) {
            // pattern was editted force ScanPgidToPinType to be recreated.
            //               scanSupport->SetScanPgidToPinTypeDirtyFlag(true);
        }

        scanSetup->Execute();
        pgidToScanIdLookup = scanSetup->getPgidToScanIdLookup();
        pgidToPinType      = scanSetup->getScanPinTypeLookup(); // FIXME remove if not required
        maxScanPins = scanSetup->getMaxNumScanPins();
    }

    if (pgidToScanIdLookup.empty()) 
        return false;


    LTXC::Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, scanRsrcs);
    LTXC::Core::Register &reg(hwc.getRegister());
    MP_PatSeqHwAccess().setScanSegTableLoadAddr(reg, 0, 0, maxScanPins);

    for (int scanPin = 0 ; scanPin < scanPinCount; scanPin++) { 
        int pgid = validScanPins[scanPin];
        int scanId = pgidToScanIdLookup.find(pgid)->second;
        
        // only set the DCMP_CSR mode when streaming scan data
        int mode = 1;   // 0 = default is parallel, 1 = scan
        PinML pin = UTL_GetPinMLFromPgid(pgid);
        utl_IPinML iPin = UTL_GetInternalPinML(pin);
        const Core::Resource scanRsrc(iPin.GetFilteredTesterBusResource());
        for (LTXC::Core::SegmentRsrcIter segItr(scanRsrc); !segItr.atEnd(); ++segItr) {
        // set channels to operate upon for this segment
            reg.setResource(*segItr);
            pMemAcc.setModeRegister(reg, mode); 
            pMemAcc.setSigIDRegister(reg, 0, scanId);  // data ratio always 0 for scan ??
        }
    }

    /***********************************************************************/
    //  The SCAN_CFG register has been programmed by ScanSetup.
    /***********************************************************************/
    unsigned int startAddr = (scanPhysicalAddr/m_NumWordsPer32) * 32;
    if ( m_debugPrint || m_printAddrOnly ) {
        std::cout << "Loading pattern " << utlSrcPat.GetName() << " scan data at location " << startAddr << ", physical_addr = " << scanPhysicalAddr <<  std::endl;
    }


    // Set the start address only once before load
    pMemAcc.setVecAddr(hwc, startAddr);  // data ratio always 1 for scan ??

    int totalScanBlocks =  utlSrcPat.GetNumDigitalSliceBlocks(slice, UTL_ScanBlk); 

    for ( int scanBlock = 0; scanBlock < totalScanBlocks; scanBlock++ ) {

        if ((Core::TesterBus::TesterItf::isSimMode() == true) && (scanBlock >= 2) && (!(m_debugPrint))) {
            // Under simulator exercises the block loading code / logic
            // for couple of blocks only
            break; // out of for ( int currentBlock = 0; ...) loop
        }

        // TBD need to deal with these
        //bool dmaUsed = false; // should this be moved to class level?
        bool loadCompressedData = true;  // I assume this is right
        int numScanElements = utlSrcPat.GetBlockSize(scanBlock, UTL_ScanBlk);
        int bufferSize;
        for (int scanPin = 0; scanPin < scanPinCount; scanPin++ ) {
            int pgid = validScanPins[scanPin];
          
            // Read the number of scan blocks required for the compressed chain data.
            const int headerLength = 2;

            // Number of 32bit words do we expect to load.
            int bufferSize = numScanElements + headerLength; 
            vector<int16_t> dataBuffer;
            dataBuffer.resize(bufferSize);
//            int16_t* dataBuffer = new int16_t[bufferSize];
            
            int numDataBytes = utlSrcPat.GetVectorData(scanBlock, UTL_ScanBlk, pgid, &dataBuffer[headerLength], bufferSize-headerLength, loadCompressedData, completeLoad) ;
	    if ( numDataBytes == -1 ) {
                char errMsg[1024];
                sprintf(errMsg, "Problems encountered in \"LoadSlice\" where there may be an invalid block number, invalid pin, or the buffer may be too small.");
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                return false;
            }

   
            //Only need to prepend frame + ID to front end of databuffer - per Gary
      
            // ||<---------------- 32 bits --------------->||
            // ||---Frame Header (0xDC0DE) + ID (12bits)---||
            // ||---Packet Length (24 bits) + CRC8---------||  CRC8 and CRC32 are already in the compressed data
            // ||-----------Token-Data Word #1-------------||
            // ||-----------Token-Data Word #2-------------||
            // ||-----------Token-Data Word #3-------------||
            // ||-----------..................-------------||
            // ||-----------Token-Data Word #n-------------||  padded with  0 to make it aligned at 32-bit boundary
            // ||----------------CRC 32--------------------||  already in the compressed data
        
            //  For debug of uncompressed data only 
            int numVectorData = 0;
            MP_ucVld cmprsVld( END_STRM_KW, startAddr, scanRsrcs);
            vector<int16_t> uncompDataBuffer;
//            int16_t* uncompDataBuffer = new int16_t[bufferSize];
            if (m_debugDumpVld) {
                uncompDataBuffer.resize(bufferSize);
                // uncompressed data for debug
                // Get uncompressed data for debugging.
                numVectorData = utlSrcPat.GetVectorData(scanBlock, UTL_ScanBlk, pgid, &uncompDataBuffer[headerLength], bufferSize-headerLength, false, completeLoad) ;
            }

            // Load the compressed data for this pin for all scan blocks
            // ScanSetup has already loaded the SCAN_CFG register for us.
            std::map<int, int>::iterator it;
            int scanId = pgidToScanIdLookup.find(pgid)->second;
            const char *pinName = utlSrcPat.GetPinName(pgid);
            unsigned int* buf = (unsigned int*) (&dataBuffer.front());
            const unsigned int COMPRESSED_VLD_FRAME_HEADER = 0xDC0DE;
            //bool dmaUsed = false;

            // Frame Header(bits[31-12]) + SigID/ScanId (bits[11-0])
            unsigned int temp = ( COMPRESSED_VLD_FRAME_HEADER << 12 ) + scanId;
            unsigned int temp2 = (((temp & 0xff) << 24) | ((temp & 0xff00) << 8)  | ((temp & 0xff0000) >> 8) | ((temp >> 24 ) & 0xff));
            buf[0] = temp2;


            if(m_debugDumpVld) {
                cmprsVld.dumpCmprsdVld((unsigned char*)buf, numDataBytes+ 4);
                cmprsVld.dumpUnCompVld(&uncompDataBuffer.front(), numVectorData, pgid, scanPin, scanId, pinName);
            }
            for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
                const utl_PinSRec& pinRec = UTL_GetPinRecFromPgid(pgid, *si);
                int resourceNum = pinRec.GetResource();
                const Core::ResourceItem &scanRsrc(pinRec.GetTesterBusResourceItem());
                reg.setResource(scanRsrc);
                // total (number of bytes returned)/4 gives us 32 bit words + 1 32 bit word of header.
                // if numBytes is not divisable by 4 then we need an additional 32 bit word to account
                // for.
                unsigned int packetSize = ((numDataBytes % 4) == 0) ? ((numDataBytes/4) + 1) : ((numDataBytes/4) + 2);
                if (loadResource[resourceNum]) {
                    pMemAcc.loadCompressedStreamToPatMemory(reg, *buf, packetSize, m_dmaUsed);
                }
            }
        }
        pMemAcc.completeLoadCompressedStreamToPatMemory(hwc, false);
    }
   return status;
}  // LoadScanData

void MP_PatternLV::UpdateLoopCount(unsigned int vecAddr, unsigned int lowerCntBits, unsigned int upperCntBits, int hwType)
{


   std::map<unsigned int, unsigned int>::iterator loopData = globalData.loopStartMap.find(vecAddr);

   if ( loopData == globalData.loopStartMap.end() ) {
      return;
   }
   unsigned int startAddr = (GetParallelPhysicalAddress()/m_NumWordsPer32) * 32;

/*
            //---------------------------------------------------------------
            // Build the entries in the instruction vector (OPC) binary format
            // for this vector block.
            //---------------------------------------------------------------
            //  ||<--------------- 32 bits ------------>||
            //  || 7    6    5    4    3    2    1    0 ||
            //  ||OPC   X    X    X    <-- Vector Cnt ->||
            //  ||<----------Vector Address 1---------->||
            //  ||<------------Write Mask 1------------>||
            //  ||<-------------OPC  Data 1------------>||
            //  ||<----------Vector Address 2---------->||
            //  ||<------------Write Mask 2------------>||
            //  ||<-------------OPC  Data 2------------>||
            //  ||<----------- ......... -------------->||
            //  ||<----------- -OPC  Data N------------>||
            //  ||END   X    X    X    X    X    X    X ||
            //  ||<--------------- CRC32 -------------->||
            // 
            //
            //---------------------------------------------------------------
 */

    Core::Resource patRsrcs;

    // TBD this is probably wrong hwType vs DigitalType
    UTL::PinML patPinML = patLV.GetPins();
    // Filtering NULL pins and HW types out now.
    UTL::PinML patternPins;        // Will contain the filtered pins when done.
    utl_IPinMLIter pinItr;
    utl_IPinML iPins;
    int pgid(0);
    if ( patPinML.Valid() ) {
        iPins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        iPins.SetFilter(GetDigitalFilter(hwType));
        for ( pinItr = iPins.Begin(NO_SITES); !pinItr.End(); pinItr++ ) {
            pgid = (*pinItr).GetPgid();
            PinML pin = UTL_GetPinMLFromPgid(pgid);
            patternPins += pin;
        } // all pins

        // Now use completely filtered pins to obtain resources for use later.
        iPins = UTL_GetInternalPinML(patternPins);
        patRsrcs = iPins.GetFilteredTesterBusResource();

        unsigned int loopStart = startAddr + (loopData->first);
        unsigned int loopEnd = startAddr + (loopData->second);
        // Build MODI packet

        MP_PatMemHwAccess pMemAcc;
        LTXC::Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, patRsrcs);
        LTXC::Core::Register &reg(hwc.getRegister());
//      pMemAcc.setVecAddr(hwc, startAddr);
        MP_ucVld modiVld( MODI_STRM_KW, startAddr, patRsrcs);
        modiVld.addData( loopStart, 0x0fffff, lowerCntBits );  // update operand field
        modiVld.addData( loopEnd, 0x0fffff, upperCntBits );    // update operand field
            
        modiVld.endData();
        modiVld.load();
        pMemAcc.completeLoadStreamToPatMemory(hwc);
    }
}


void MP_PatternLV::UpdateRepeatCount(UTLDigitalSlice slice,  unsigned int vecAddr, bool requiresRPTI, unsigned int count, int hwType, int namespaceId )
{
    Core::Resource patRsrcs;

    // TBD this is probably wrong hwType vs DigitalType
    UTL::PinML patPinML = patLV.GetPins();

    utl_IPinML iPins= UTL_GetInternalPinML(patPinML);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetDigitalFilter(hwType));
    patRsrcs = iPins.GetFilteredTesterBusResource();


   // Build MODI packet
    unsigned int startAddr = (GetParallelPhysicalAddress()/m_NumWordsPer32) * 32;

    MP_ucVld modiVld( MODI_STRM_KW, startAddr, patRsrcs );
    unsigned int opCode;
    unsigned int operand;

    MP_PatMemHwAccess pMemAcc;

    // Check existing vector data
    LTXC::Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, patRsrcs);
    LTXC::Core::Register &reg(hwc.getRegister());
    LTXC::Core::SegmentRsrcIter segItr(patRsrcs);
    reg.setResource(*segItr);
    pMemAcc.getOpcodeOperand(reg, startAddr + vecAddr, opCode, operand );

    char errMsg[1024];
    MP::NSResourceAllocator *pResAlloc = MP::RsrcAllocManager::Instance()->GetResourceAllocator(namespaceId);
    if (pResAlloc == NULL) {
        sprintf(errMsg, "Problems encounted in \"UpdateRepeatCount\" obtaining resource allocator for namespaceId<%d>.", namespaceId);
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
        return;
    } 
    MP::NSResourceAllocatorSlice *pResAllocSlice = pResAlloc->GetSlice(slice);
    if (pResAllocSlice == NULL) {
        sprintf(errMsg, "Problems encounted in \"UpdateRepeatCount\" obtaining resource allocator slice for DomainId<%d> and DataRatio<%d>.", slice.GetDomainId(), slice.GetDataRatio());
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
        return;
    } 
    //Is it an RPT currently and do we need only RPT?

    int patId = GetParallelPID();
    unsigned int simOpcode = Rpt;
    unsigned int simValue;
    unsigned int simMask;
    unsigned int oldRptValue;
    unsigned int localId = 0;
    if ( !requiresRPTI && ( opCode == Rpt ) ) {  // it was a repeat and it stays a repeat
          // simply replace RPT operand count
          modiVld.addData( startAddr + vecAddr, 0x000fffff, count-2 );  // update operand field
          simValue = count - 2;
          simMask = 0x000fffff;
	  simOpcode = Rpt;
    } else if ( requiresRPTI && ( opCode != IndirRpt ) ) { // it was a RPT and we need RPTI
         // need to allocate an indirect location, 
         // store the value and 
         // update the instruction to RPTI w/new operand
         if (  AddRptIEntry( count-2, vecAddr, &localId) ) {
            int newLocation = pResAllocSlice->ModifyRPTI(patId, count-2, 0);  // original repeat of 0 
            unsigned int newInstr = IndirRpt << 24 | ( newLocation & 0x3ff );
            modiVld.addData( startAddr + vecAddr, 0x0f0fffff, newInstr );  // update opCode and operand
            simValue = newInstr;
	    simOpcode = IndirRpt;
            simMask = 0x0f0fffff;
         }
         else
         {
            sprintf(errMsg, "Problems adding Indirect value in \"UpdateRepeatCount\" for DomainId<%d> and DataRatio<%d>.", slice.GetDomainId(), slice.GetDataRatio());
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return;
         }
    } else if ( ( opCode == IndirRpt ) && requiresRPTI ) { // is an RPTI and we need an RPTI
          // update the operand to reflect the new indirect location
          const std::map<unsigned int, int> &globalRptIAddr = pResAllocSlice->GetRPTIAddr();
          oldRptValue = GetRptIEntry(operand, globalRptIAddr);
          if (oldRptValue != 0) {
              bool status = RemoveRptIEntry(oldRptValue, vecAddr); 
              AddRptIEntry(count-2, vecAddr, &localId);
              int newLocation = pResAllocSlice->ModifyRPTI(patId, count-2, oldRptValue);  
              modiVld.addData( startAddr + vecAddr, 0x000fffff, ( newLocation & 0x3ff ) );  // update operand field
              simValue = newLocation & 0x3ff;
              simMask = 0x000fffff;
	      simOpcode = IndirRpt;
          }
          else
          {
            sprintf(errMsg, "Indirect value was 0 in \"UpdateRepeatCount\" for DomainId<%d> and DataRatio<%d>.", slice.GetDomainId(), slice.GetDataRatio());
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return;
          }
    } else if ( ( opCode == IndirRpt ) && !requiresRPTI ) { // was an RPTI and now we only need an RPT
          // it is an RPTI and we need only RPT
          const std::map<unsigned int, int> &globalRptIAddr = pResAllocSlice->GetRPTIAddr();
          oldRptValue = GetRptIEntry(operand, globalRptIAddr);
          if (oldRptValue != 0) {
              bool status = RemoveRptIEntry(oldRptValue, vecAddr);
              int newLocation = pResAllocSlice->ModifyRPTI( patId, 0, oldRptValue);  // deallocate  
              unsigned int newInstr = Rpt << 24 | ( count - 2 );
              modiVld.addData( startAddr + vecAddr, 0x0f0fffff, newInstr );  // update opCode and operand
              simValue = newInstr;
              simMask = 0x0f0fffff;
	      simOpcode = Rpt;
          }
          else
          {
            sprintf(errMsg, "Indirect value was 0 in \"UpdateRepeatCount\" for DomainId<%d> and DataRatio<%d>.", slice.GetDomainId(), slice.GetDataRatio());
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return;
          }
    } else {
       sprintf(errMsg, "Invalid Opcode in \"UpdateRepeatCount\" for DomainId<%d> and DataRatio<%d>.", slice.GetDomainId(), slice.GetDataRatio());
       UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
       return;
    }
    if ((Core::TesterBus::TesterItf::isSimMode() == true)) {
       unsigned int simcode = ( simOpcode & ( ~simMask >> 24 ) ) | ( simValue  >> 24 );
       unsigned int simOperand = ( operand & ~simMask ) | ( simValue & 0xfffff );
       for (Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr) {
         reg.setResource(*segItr);
         pMemAcc.setOpcodeOperand(reg, startAddr + vecAddr, simcode, simOperand);
       }
    }
       

/*
            //---------------------------------------------------------------
            // The entries in the MODI block
            //---------------------------------------------------------------
            //  ||<--------------- 32 bits ------------>||
            //  || 7    6    5    4    3    2    1    0 ||
            //  ||OPC   X    X    X    <-- Vector Cnt ->||
            //  ||<----------Vector Address 1---------->||
            //  ||<------------Write Mask 1------------>||
            //  ||<-------------OPC  Data 1------------>||
            //  ||<----------Vector Address 2---------->||
            //  ||<------------Write Mask 2------------>||
            //  ||<-------------OPC  Data 2------------>||
            //  ||<----------- ......... -------------->||
            //  ||<----------- -OPC  Data N------------>||
            //  ||END   X    X    X    X    X    X    X ||
            //  ||<--------------- CRC32 -------------->||
            // 
            //
            //---------------------------------------------------------------
 */

    // write the MODI to the hardware       
    modiVld.endData();
    modiVld.load();
    pMemAcc.completeLoadStreamToPatMemory(hwc);
}

bool MP_PatternLV::LoadSyncRefs(UTLDigitalSlice slice, int hwType )
{
    bool status = true;

    int dataRatio = slice.GetDataRatio();

    if ( syncRefMapping.size() == 0 )
        return status;

    UTL::PinML patPinML = patLV.GetPins();
    if (! patPinML.Valid() )
        return status;

    // Disable NULL_PINS and pins not of this hwType
    utl_IPinML iPins = UTL_GetInternalPinML(patPinML);
    iPins.SetFilter(GetDigitalFilter(hwType));

    UTL::PinML patternPins; // Will contain the filtered pins when done.
    int pgid(0);
    for (utl_IPinMLIter pinItr = iPins.Begin(NO_SITES); !pinItr.End(); pinItr++ ) {
        pgid = (*pinItr).GetPgid();
        PinML pin = UTL_GetPinMLFromPgid(pgid);
        patternPins += pin;
    }

    if ( patternPins.GetNumPins() == 0 ) return status;  // filtered all the pins out

    UTLSrcPatVarSupport utlSrcPat =  patLV.GetSourcePatLV();
    std::map<int, std::vector<std::pair<int,int> > > syncRefLocs;
    utlSrcPat.GetSyncRefUsages(syncRefLocs);

    // Now use completely filtered pins to obtain resources for use later.
    utl_IPinML iPatPins = UTL_GetInternalPinML(patternPins);
    Core::Resource patRsrcs = iPatPins.GetFilteredTesterBusResource();

    unsigned int startLoc = (GetParallelPhysicalAddress()/m_NumWordsPer32) * 32;

    MP_PatMemHwAccess pMemAcc;
    LTXC::Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, patRsrcs);
    LTXC::Core::Register &reg(hwc.getRegister());

    // now iterate over the slots, find a syncRefId, find the associated slot
    // if slots match, then set syncRefLocations on this board to "TRIG" instructions
    //
    const unsigned int TrigOpcode = 0x09;
    for ( LTXC::Core::SlotRsrcIter sItr(patRsrcs); ! sItr.atEnd(); ++sItr ) {
        MP_ucVld modiVld( MODI_STRM_KW, startLoc, *sItr );
        int slot = sItr->getSlotId();
        std::map<int, unsigned int> AddrOperand; // operand is OR of the PatternTrigger.instance values

        std::map<int, std::vector<UTL_PatternTrigger> >::iterator itrSyncRefMap(syncRefMapping.begin()), etrSyncRefMap(syncRefMapping.end());
        for( ; itrSyncRefMap != etrSyncRefMap; ++itrSyncRefMap) {

            int syncrefid(itrSyncRefMap->first);
            std::vector<UTL_PatternTrigger>& patternTriggers(itrSyncRefMap->second);

            std::map<int, std::vector<std::pair<int,int> > >::iterator itrSyncRefLocs(syncRefLocs.find(syncrefid));
            if(itrSyncRefLocs != syncRefLocs.end()) {

                std::vector<std::pair<int,int> > locations(itrSyncRefLocs->second);
                std::vector<std::pair<int,int> >::iterator itrLocs(locations.begin()), etrLocs(locations.end());
                for( ; itrLocs != etrLocs; ++itrLocs) {

                    int vector_offset(itrLocs->first); // MP only supports TRIG and not RESYNC so does not need itrLocs->second = micro-instruction id
                    int vector_addr(startLoc + vector_offset*dataRatio);

                    unsigned int trigOperand(0);

                    std::vector<UTL_PatternTrigger>::iterator itrPatTrigs(patternTriggers.begin()), etrPatTrigs(patternTriggers.end());
                    for( ; itrPatTrigs != etrPatTrigs; ++itrPatTrigs) {
                        UTL_PatternTrigger &patternTrigger(*itrPatTrigs);
                        if(slot != patternTrigger.slotId)
                            continue;
                        trigOperand = (1 << patternTrigger.instance);
                        break; // MP only supports 1 segment so no neeed to keep looking for more instances
                    }
                    if(!trigOperand)
                        continue;

                    std::map<int, unsigned int>::iterator AddrOperandItr(AddrOperand.find(vector_addr));
                    if(AddrOperandItr != AddrOperand.end())
                        trigOperand |= AddrOperandItr->second;
                    AddrOperand[vector_addr] = trigOperand;
                }
            }
        }

        std::map<int, unsigned int>::iterator AddrOperandItr(AddrOperand.begin()), AddrOperandEtr(AddrOperand.end());
        for( ; AddrOperandItr != AddrOperandEtr; ++AddrOperandItr) {
            int loc = AddrOperandItr->first;
            if(m_debugPrint)
                std::cout << "MP_PatternLV::LoadSyncRefs slot = " << std::setfill('0') << std::setw(2) << slot
                          << ", addr = " << std::setw(4) << loc
                          << ", instruction = 0x" << std::hex << std::setw(8)
                          << ((TrigOpcode << 24) | AddrOperandItr->second) 
                          << std::dec << std::setfill(' ') << std::endl;

            modiVld.addData(loc, 0x0f0000ff, (TrigOpcode << 24) | AddrOperandItr->second ); // set opcode plus operand to Trig
        }
        
        if(AddrOperand.size()) {
            // write the MODI to the hardware
            modiVld.endData();
            modiVld.load();
            pMemAcc.completeLoadStreamToPatMemory(hwc);
        }
    }

    // FIXME clear dirtyflag
    return status;
}


bool MP_PatternLV::LoadAlignRefs(UTLDigitalSlice slice,  bool completeLoad, int hwType, UTLPatternSupport utlPat )
{
    bool status = true;

    MP_PatMemHwAccess pMemAcc;

    // alignRefUsage->DebugDump(stdout,1);
    AlignMap alignRefMapping = alignRefUsage->GetAlignRefLocations();
    if (alignRefMapping.empty())
        return status;

    unsigned int startLoc = (GetParallelPhysicalAddress()/m_NumWordsPer32) * 32;


    AlignMap::iterator alignRefMapItr =  alignRefMapping.begin(), alignRefMapEtr = alignRefMapping.end();
    for( ; alignRefMapItr != alignRefMapEtr; alignRefMapItr++) {
        UTL::PinML alignPins;
        int operand = 0;
        std::string namestr = alignRefMapItr->first;
        std::vector<int>& alignLocations(alignRefMapItr->second);

        UTL::PinML refPins;
        utlPat.GetPinReferenceInfo(namestr.c_str(), refPins);
   
        // Disable NULL_PINS and pins not of this hwType
        utl_IPinML iPins = UTL_GetInternalPinML(refPins);
        iPins.SetFilter(GetDigitalFilter(hwType));

        Core::Resource alignRsrcs = iPins.GetFilteredTesterBusResource();
        MP_ucVld modiVld(MODI_STRM_KW, startLoc, alignRsrcs);

        // get register object from current hardware context for this CPU thread.
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, alignRsrcs);

        if ( ! completeLoad ) { // First clear it the original align ref for incremental
            bool addedVldData(false);
            // Clear out all previous syncRefs to handle incremental edits
            for (int ii = 0 ; ii < alignLocations.size(); ii++) {
                unsigned int loc = startLoc + alignLocations[ii];
                modiVld.addData(loc, 0x1f0000ff, 0); // set opcode to INC
                addedVldData = true;
            }
            if(addedVldData) {
                // write the MODI to the hardware       
                modiVld.endData();
                modiVld.load();
                pMemAcc.completeLoadStreamToPatMemory(hwc);
            }
        }

        int dutPin = 0;
        for (SiteIter site_iter = LoadedSites.Begin(); !site_iter.End(); ++site_iter) {
            for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++ )  {
                int pgid = (*pinItr).GetPgid();

                // look at all sites
                const utl_PinSRec &pinRec = UTL_GetPinRecFromPgid(pgid, *site_iter);
    
                dutPin = pinRec.GetBoardChannel();  // FPGA doc refers to this as dutPin in Memory Channel to DUT pin map
                int port = -1;
                if (dutPin <= 11) port = 0;
                else if (dutPin <= 23) port = 1;
                else if (dutPin <= 35) port = 2;
                else if (dutPin <= 47) port = 3;
                else if (dutPin <= 59) port = 4;
                else if (dutPin <= 71) port = 5;
                else if (dutPin <= 83) port = 6;
                else {
                    /*  Error */
                    char buf[1024];
                    sprintf(buf, "Problems determining the proper port for Align Reference pin '%s' for <%d>.", namestr.c_str(), dutPin);
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, buf);
                    return status = false;
                }
                operand |= (1 << port);
            }
        }
        for (int ii = 0 ; ii < alignLocations.size(); ii++) {
            unsigned int loc = startLoc + alignLocations[ii];
            modiVld.addData(loc, 0x1f0000ff, (Align << 24) | operand ); // set opcode plus operand to Align
        }
        if(alignLocations.size()) {
            modiVld.endData();
            modiVld.load();
            pMemAcc.completeLoadStreamToPatMemory(hwc);
        }
    }
    return status;
}

MP_PatternLV* MP_PatternLV::
GetPatternLV(std::string patName, UTLDigitalSlice digSlice)
{
    MP_PatternLV* mpPatLV = NULL;
    UTL::Pattern pat(patName.c_str());    
    int patid = pat.GetIdentifier(); 
    UTLPatternSupport utlpat(patid);
    if (utlpat.Valid()) {
	unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP"); 
	UTLPatternType patType(MP_PAT, digital_typeid, 8); 
	UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, patType); 
	if (utlpatlv.Valid()) {
	    MP_PatternLVManager* mpPatLVMgr = MP_PatternLVManager::Instance(); 
	    mpPatLV = mpPatLVMgr->GetPatternLV(utlpatlv.GetID()); 
	}
    }
    return mpPatLV;
}


    
void MP_PatternLV::
DumpPatternMemory(FILE* fp, 
		  unsigned int slotNum, 
		  unsigned int segNum, 
		  unsigned int loadAddr,
		  unsigned int startVec, 
		  unsigned int numVec, 
		  std::vector<unsigned int > chansToDump)
{


    unsigned int chnkWrdSize = m_NumWordsPer32;
    unsigned int rawChnkWrdSize = 64;
    unsigned int vecsPerChunk = 32;
    unsigned int instrPerChunk = 4;
    int nonDataChans[] = {9, 11, 21, 23, 33, 35, 45, 47, 57, 59, 71, 83};
    std::set<int> nonDataSet(nonDataChans, nonDataChans+12);
    std::set<int>::iterator nonUsedchanIter;
    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
     
    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);

	int numMPInstrs = 24;
	const char* instName[] = {"INC","RPTI","RPT","SCANI","SCAN","HALT","HALT_FAIL","SET_FLAG","CLR_FLAG","TRIGGER","GOTO","GOTO_KA","L1HEAD","LOOPTO1","L2HEAD","LOOPTO2","SCMATCH", "unassigned", "unassigned", "unassigned", "unassigned", "unassigned", "", "ALIGN"};

	unsigned int startSeqInstr = int(startVec / 8);
	unsigned int stopSeqInstr = int((startVec + numVec) / 8);
	unsigned int numSeqInstr = (stopSeqInstr - startSeqInstr) + 1;
	unsigned int numChunks = int((numSeqInstr + (instrPerChunk - 1)) / instrPerChunk);
	unsigned int startChunk = int(startSeqInstr / 4);

	loadAddr += startChunk * chnkWrdSize;
	reg.write(TXR_DIR_ADR, loadAddr & VEC_ADDR_ADR);

        std::vector<unsigned int > buffer;
	unsigned int vecNum = 0;
        for ( unsigned int chunk = 0; chunk < numChunks; chunk++ ) {
            // Step 1: read chunkWordSize word chunk of pattern memory
            buffer.clear();
            for ( unsigned int i = 0; i < chnkWrdSize; i++  ) {
                unsigned int data = reg.read(TXR_DIR_DAT);
                buffer.push_back(data);
            }


	    fprintf (fp, "%s", "\0");
	    fprintf (fp,"      |--port 0--| |--port 1--| |--port 2--| |--port 3--| |--port 4--| |--port 5--| |--port 6--|");
	    fprintf (fp,"                11 111111112222 222222333333 333344444444 445555555555 666666666677 777777778888");
	    fprintf (fp,"      012345678901 234567890123 456789012345 678901234567 890123456789 012345678901 234567890123   IOS   Opcode    Cond    Operand");
	    fprintf (fp,"      ----------------------------------------------------------------------------------------------------------------------------");
	    
	    int startIdx = 0;
	    int stopIdx = 31;
	    if (chunk == 0) {
		startIdx = (startSeqInstr % 4) * 8;
		vecNum = startIdx;
	    }
	    else if (chunk == (numChunks - 1))
		stopIdx = ((stopSeqInstr % 4) * 8) + 7;
	    
	    std::string vecStr;
	    int vecIdx = startIdx;
	    while (vecIdx <= stopIdx) {
		
		// extract vector data
		vecStr = "";
		unsigned int bufIdx = 0;
		for (int chan =0; chan < chansPerChunk; chan++) {
		    if ((chan % 12) == 0) 
			vecStr = vecStr + " ";

		    nonUsedchanIter = nonDataSet.find(chan);
		    if (nonUsedchanIter != nonDataSet.end()) {
			vecStr = vecStr + ".";
			continue;
		    }

		    int vecData = buffer[bufIdx];
		    bufIdx += 1;
		    int vecBit = vecData & (1 << vecIdx);
		    if (vecBit != 0)
			vecStr = vecStr + "1";
		    else 
			vecStr = vecStr + "0";
		    
		    // extract IOS data
		    int iosIdx = int(vecIdx / 4) + ios_offset;
		    int shft = (vecIdx % 4) * 8;
		    int ios = (buffer[iosIdx] >> shft) & 0xff;
		    
		    // extract instruction/opcod
		    int instIdx = int(vecIdx / 8) + (m_NumWordsPer32 - 4);
		    unsigned int operand = buffer[instIdx] & 0xffffff;
		    unsigned int opcode = (buffer[instIdx] >> 24) & 0x1f;
		    unsigned int condition = (buffer[instIdx]) >> 29 & 0x7;
		    std::string instStr("Unknown");
		    if (opcode < numMPInstrs) 
			instStr = instName[opcode];
            
		    // print line of output
		    if ((vecIdx % 8) == 0)
			fprintf(fp, "%5d: %s   %3d   %-8s   %2d      %2d \n", vecNum, vecStr.c_str(), ios, instStr.c_str(), condition, operand);
		    else 
			fprintf (fp, "%5d: %s   %3d \n", vecNum, vecStr.c_str(), ios);
                
		    vecIdx = vecIdx + 1;
		    vecNum = vecNum + 1;
		}
	    }
	}
    }
}


void MP_PatternLV::
CreateVerifyDataByPgid(std::vector< std::vector<short> >& uncompressedData, 
		       int num_vectors, 
		       UTLSrcPatVarSupport &utlSrcPat,  
		       int namespaceId, 
		       UTLDigitalSlice slice,
		       std::vector< std::vector<int> >& pgidVecMemData)
{

    MP::NSResourceAllocator *pResAlloc = MP::RsrcAllocManager::Instance()->GetResourceAllocator(namespaceId);
    MP::NSResourceAllocatorSlice *pResAllocSlice = pResAlloc->GetSlice(slice);

    int num_pins = uncompressedData.size();
    pgidVecMemData.resize(num_pins);

    // create a 2d array pins by vec timeset values, then write the timesets per
    // vector to the file.
    for (int pgid = 0; pgid < uncompressedData.size(); pgid++) {
	if (uncompressedData[pgid].size() > 0) {
	    const LTXC::MP::MP_DataLookUp& dataLookup = pResAllocSlice->GetPatternData( pgid);
	    LTXC::MP::MP_DataLookUp::const_iterator luItr;

	    std::vector<int>& tsPinData = pgidVecMemData[pgid];
	    tsPinData.resize(num_vectors);
	    std::vector <unsigned int> ltog = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
	    
	    std::vector<short>& lcellids = uncompressedData[pgid];
	    for (int vec_offset = 0; vec_offset < num_vectors; vec_offset++) {
		short lcellid = lcellids[vec_offset+2];
		unsigned int gcellid = ltog[lcellid];
		UTLGCellSupport gcellIdIndex = UTLGCellSupport(gcellid);
		luItr = dataLookup.find(gcellid);
		int data_val = 0;
		if (luItr != dataLookup.end()) {
		    data_val = luItr->second & 0x1;  // we're only interested in bit 0
		}

		tsPinData[vec_offset] =  data_val;
	    }
	}
    }
}



void MP_PatternLV::
CreateVerifyExpectData(std::vector< std::vector<int> >& pgidVecMemData, 
			int slot,
			int segment,
			int hwType,
			std::vector< std::vector<int> >& channelvecMemData)
			
			
{

    // map the pgid to the channel numbers for this segment and slot
    std::map <int, std::vector<int> > pgidToChannls;
    std::map <int, std::vector<int> >::iterator pgidToChannlsIter;
    channelvecMemData.resize(84);			    

    int nonDataChans[] = {9, 11, 21, 23, 33, 35, 45, 47, 57, 59, 71, 83};
    std::set<int> nonDataSet(nonDataChans, nonDataChans+12);
    std::set<int>::iterator nonUsedchanIter;

    UTL::PinML patPinML = patLV.GetPins();
    UTL::PinML patternPins;        // Will contain the filtered pins when done.
    utl_IPinMLIter pinItr;
    MP_PatMemHwAccess pMemAcc;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    if ( patPinML.Valid() ) {
        utl_IPinML ipins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        ipins.SetFilter(GetDigitalFilter(hwType));

        for ( pinItr = ipins.Begin(); !pinItr.End(); pinItr++ ) {
            const utl_PinSRec& pinRec = (*pinItr);
	    int channel = pinRec.GetBoardChannel();
	    nonUsedchanIter = nonDataSet.find(channel);
	    if (nonUsedchanIter != nonDataSet.end())
		continue;

            int pgid = (*pinItr).GetPgid();
	    int pinSlot = (*pinItr).GetBoardSlot();
	    if (pinSlot == slot ) {
		pgidToChannlsIter = pgidToChannls.find(pgid);
		if (pgidToChannlsIter == pgidToChannls.end()) {
		    // add a new entry for this pgid
		    std::vector<int> channels;
		    pgidToChannls[pgid] = channels;
		}
		    
		std::vector<int>& channel_list = pgidToChannls[pgid];
		channel_list.push_back(channel);
		    
            }
	}
    }

    
    // create the array of of TSData per channel
    std::vector< std::vector<int> >::iterator pgidIter;
    int pgid = 0;
    for (pgidIter = pgidVecMemData.begin(); pgidIter != pgidVecMemData.end(); pgidIter++) {
	std::vector<int>& pinVecMemData = *pgidIter;
	if (pinVecMemData.size() > 0) {
	    std::vector<int> channel_list = pgidToChannls[pgid];
	    std::vector<int>::iterator citer;
	    for (citer = channel_list.begin(); citer != channel_list.end(); citer++) {
		channelvecMemData[*citer] = pinVecMemData;
	    }
	}
	pgid++;
    }
}



void MP_PatternLV::
ReadPatternMemory(int slotNum, 
		  unsigned int segNum, 
		  unsigned int loadAddr,
		  unsigned int startVec, 
		  unsigned int numVec, 
		  std::vector<unsigned int > chansToDump,
		  std::vector< std::vector<int> >& vecMemData,
		  std::vector<int> & vecIosData)
{


    unsigned int chnkWrdSize = m_NumWordsPer32;
    unsigned int rawChnkWrdSize = 64;
    unsigned int vecsPerChunk = 32;
    unsigned int instrPerChunk = 4;
    int nonDataChans[] = {9, 11, 21, 23, 33, 35, 45, 47, 57, 59, 71, 83};
    std::set<int> nonDataSet(nonDataChans, nonDataChans+12);
    std::set<int>::iterator nonUsedchanIter;
    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
     
    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);

	unsigned int startSeqInstr = int(startVec / 8);
	unsigned int stopSeqInstr = int((startVec + numVec-1) / 8);
	unsigned int numSeqInstr = (stopSeqInstr - startSeqInstr) + 1;
	unsigned int numChunks = int((numSeqInstr + (instrPerChunk - 1)) / instrPerChunk);
	unsigned int startChunk = int(startSeqInstr / 4);
	vecMemData.resize(84);
	vecIosData.resize(numVec);

	loadAddr += startChunk * chnkWrdSize;
	reg.write(TXR_DIR_ADR, loadAddr & VEC_ADDR_ADR);

        std::vector<unsigned int > buffer;
	int vecOffset = 0;
        for ( unsigned int chunk = 0; chunk < numChunks; chunk++ ) {
            // Step 1: read chunkWordSize word chunk of pattern memory
            buffer.clear();
            for ( unsigned int i = 0; i < chnkWrdSize; i++  ) {
                unsigned int data = reg.read(TXR_DIR_DAT);
                buffer.push_back(data);
            }
	    int startIdx = 0;
	    int stopIdx = 31;
	    if (chunk == 0) {
		startIdx = (startSeqInstr % 4) * 8;
	    }
	    else if (chunk == (numChunks - 1))
		stopIdx = ((stopSeqInstr % 4) * 8) + 7;
	    
	    std::string vecStr;
	    int vecIdx = startIdx;
	    while (vecIdx <= stopIdx) {
		
		// extract vector data
		int bufIdx = 0;
		for (int chan =0; chan < chansPerChunk; chan++) {
		    nonUsedchanIter = nonDataSet.find(chan);
		    if (nonUsedchanIter != nonDataSet.end()) {
			continue;
		    }
		    std::vector<int>& vecChanData = vecMemData[chan];
		    if (vecChanData.size() < numVec)
			vecChanData.resize(numVec);

		    int vecData = buffer[bufIdx];  
		    int vecBit = vecData & (1 << vecIdx);
		    vecChanData[vecOffset] = (vecBit != 0) ? 1 : 0;
		    bufIdx += 1;
		}
                                    
		// extract IOS data
		
		int iosIdx = int(vecIdx / 4) + ios_offset;
		int shft = (vecIdx % 4) * 8;
		int ios = (buffer[iosIdx] >> shft) & 0xff;
		vecIosData[vecOffset] = ios;
		vecIdx = vecIdx + 1;
		vecOffset++;
	    }
	}
    }
}


void MP_PatternLV::
ReadPatternUinst(int slotNum, 
		 unsigned int segNum, 
		 unsigned int loadAddr, 
		 unsigned int startVec, 
		 unsigned int numOpCodes, 
		 std::vector<unsigned int>& vecUinstData)

{


    unsigned int chnkWrdSize = m_NumWordsPer32;
    unsigned int instrPerChunk = 4;
    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
     
    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);

	unsigned int startSeqInstr = startVec;
	unsigned int stopSeqInstr = int((startVec + numOpCodes-1));
	unsigned int numChunks = int((numOpCodes + (instrPerChunk - 1)) / instrPerChunk);
	unsigned int startChunk = int(startVec / 4);
	vecUinstData.resize(numOpCodes);

	loadAddr += startChunk * chnkWrdSize;
	reg.write(TXR_DIR_ADR, loadAddr & VEC_ADDR_ADR);

        std::vector<unsigned int > buffer;
	int vecOffset = 0;
        for ( unsigned int chunk = 0; chunk < numChunks; chunk++ ) {
            // Step 1: read chunkWordSize word chunk of pattern memory
            buffer.clear();
            for ( unsigned int i = 0; i < chnkWrdSize; i++  ) {
                unsigned int data = reg.read(TXR_DIR_DAT);
                buffer.push_back(data);
            }
	    int startIdx = 0;
	    int stopIdx = 3;
	    if (chunk == 0) {
		startIdx = (startSeqInstr % 4);
	    }
	    else if (chunk == (numChunks - 1))
		stopIdx = (stopSeqInstr % 4);
	    
	    int vecIdx = startIdx;
	    while (vecIdx <= stopIdx) {
		
		// extract instruction/opcod
		int instIdx = vecIdx + (m_NumWordsPer32 - 4);
		unsigned int inst = buffer[instIdx];
		vecUinstData[vecOffset] = inst;
		vecIdx = vecIdx + 1;
		vecOffset++;
	    }
	}
    }
}

bool MP_PatternLV::VerifyPatternBlock(std::vector< std::vector<short> >& uncompressedData, 
				      std::vector<int>& expectedIosData,
				      int startVec,
				      int numVectors, 
				      UTLSrcPatVarSupport &utlSrcPat,  
				      int namespaceId, 
				      int hwtype,
				      UTLDigitalSlice slice)
   
{

    bool blockGood = true;
 
    UTL::PinML patPinML = patLV.GetPins();
    utl_IPinML iPins = UTL_GetInternalPinML(patPinML);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetDigitalFilter(hwtype));
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    // setup segments to be processed
    std::set<int> slotList;
    for ( LTXC::Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr ) {
	LTXC::Core::Resource rsrc(*segItr);
	int slot = rsrc.getSlotId();
	slotList.insert(slot);
    }

    std::vector< std::vector<int> > pgidVecMemData;
    CreateVerifyDataByPgid(uncompressedData, numVectors, utlSrcPat, namespaceId, slice, pgidVecMemData);
    unsigned int loadAddr = GetParallelPhysicalAddress();

    std::set<int>::iterator slotIter;
    

    for (slotIter = slotList.begin(); slotIter != slotList.end(); slotIter++) {
	int slotNum = *slotIter;

	std::vector<unsigned int> HWvecUinstData;
	std::vector< std::vector<int> > HWvecMemData;
	std::vector<int> HWvecIosData;
	std::vector<unsigned int > chansToDump;
	    
	// read the pattern memory from the hardware
	MP_PatternLV::ReadPatternMemory(slotNum, 1, loadAddr,  startVec, numVectors, chansToDump, HWvecMemData, HWvecIosData);
	
	std::vector< std::vector<int> > ExpectMemData;
	// get the expectData from the pattern object
	CreateVerifyExpectData(pgidVecMemData, slotNum, 1, hwtype,  ExpectMemData);
	
	// check to see if the HW data is the same as the expect data.
	for (int channel = 0; channel < chansPerChunk; channel++) {
	    bool channelGood = true;
	    std::vector<int>& ExpectchannelData = ExpectMemData[channel];
	    if (ExpectchannelData.size() == 0) continue;
	    if (HWvecIosData.size() == 0) continue;
	    if (ExpectchannelData.size() == numVectors) {
		std::vector<int>& HWchannelData = HWvecMemData[channel];
		if (HWchannelData.size() != numVectors) 
		    channelGood =false;
		else if (std::equal(ExpectchannelData.begin(), ExpectchannelData.end(), HWchannelData.begin()) == false)
		    channelGood = false;
	    }
	    else
		channelGood = false;
	    if (channelGood == false) {
		printf ("Verify Error, Pattern %s,  vector data for slot = %d, startAddr = %d, numVecs = %d, channel = %d, is not loaded correctly\n", GetName(),  slotNum, startVec, numVectors, channel);
		blockGood = false;
	    }
	}

	// chect the IOSData
	if (std::equal(expectedIosData.begin(), expectedIosData.end(), HWvecIosData.begin()) == false) {
	    blockGood = false;
	    printf ("Verify Error, Pattern %s, IOS data for slot = %d, startAddr = %d, numVecs = %d is not loaded correctly \n", GetName(), slotNum, startVec, numVectors);
	}


    }
    return blockGood;
}


bool MP_PatternLV::
VerifyUinstBlock(std::vector<unsigned int>& expecedUinstData,
		 std::map<int, int>& resolvedAddrsMap,
		 UTLSrcPatVarSupport &utlSrcPat,  
		 int hwtype,
		 int startVec,
		 int numVectors)
{
    bool blookGood = true;


    UTL::PinML patPinML = patLV.GetPins();
    utl_IPinML iPins = UTL_GetInternalPinML(patPinML);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetDigitalFilter(hwtype));
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    // setup segments to be processed
    std::set<int> slotList;
    for ( LTXC::Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr ) {
	LTXC::Core::Resource rsrc(*segItr);
	int slot = rsrc.getSlotId();
	slotList.insert(slot);
    }

    unsigned int loadAddr = GetParallelPhysicalAddress();
    std::set<int>::iterator slotIter;
    for (slotIter = slotList.begin(); slotIter != slotList.end(); slotIter++) {
	int slotNum = *slotIter;

	std::vector<unsigned int> HWUinstData;
	ReadPatternUinst(slotNum, 1, loadAddr,  startVec, numVectors,  HWUinstData);
	if (expecedUinstData.size() != HWUinstData.size())
	    blookGood = false;
	else {
	    if (resolvedAddrsMap.size() > 0) {
		// adjust the jmp locations to 0 in the HWData so the expect data compares. We hage
		// no way to get the jump target cache 
		std::map<int, int>::iterator resolvedAddrsIter;
		for (resolvedAddrsIter = resolvedAddrsMap.begin(); resolvedAddrsIter != resolvedAddrsMap.end(); resolvedAddrsIter++) {
		    int offset = resolvedAddrsIter->first;
		    int loc = resolvedAddrsIter->second;
		    int block_offset = offset - startVec;
		    if (block_offset < HWUinstData.size() && block_offset >=0)
			HWUinstData[block_offset] = (HWUinstData[offset]& 0xFFF00000);
		}
	    }
	    if (std::equal(expecedUinstData.begin(), expecedUinstData.end(), HWUinstData.begin()) == false) {
		printf ("Verify Error, Pattern %s,  micro-instruction data for slot = %d, startAddr = %d, numVecs = %d is not loaded correctly\n", GetName(),  slotNum, startVec, numVectors);
		blookGood = false;
	    }
	}
    }
    
    return blookGood;
}


bool  MP_PatternLV::
GetReolvedRefs(std::map<int, int>& resolvedAddrsMap)
{


    // get the global refrences and translate there resolved addrs to TS addresses then
    // add them to the list of Addrs/ResolvedAddrs/pids
    UTLInstrPatVarSupport PatLV(GetPatternLVId());
    int NumRefs = 0;
    int resolvedAddr = -1;
    int dataRatio = 8;
   

    UTLSrcPatVarSupport src_patlv = patLV.GetSourcePatLV();
    int num_golbal_refs = src_patlv.GetNumMicroInstrRefs();
    for (int gref_index = 0; gref_index < num_golbal_refs; gref_index++) {
	const char* refname = NULL;
	int offset =0;
	int resolved_addr = 0;
	UTL_MicroRefType ref_type;
	UTLSrcPatVarSupport resolved_patlv = src_patlv.GetMicroInstrRef(gref_index, refname, offset, resolved_addr, ref_type);
	if (resolved_patlv.Valid()) {
	    MP_PatternLV* resolved_mppatlv = this;
	    if (resolved_patlv != src_patlv) {

		// This label is resolved in a different pattern, need to get the MP_PatternLV object
		// where this is resolved to get the resolved address

		UTLPatternSupport parent =  resolved_patlv.GetParent();
		int domain_id = patLV.GetDomainId();
		UTLPatternType pattype = patLV.GetPatternType();
		
		UTLDigitalSlice digSlice(domain_id, dataRatio);
		UTLInstrPatVarSupport dest_patlv =  parent.GetTranslatedPatternVar(digSlice, pattype);
		resolved_mppatlv = MP_PatternLVManager::Instance()->GetPatternLV(dest_patlv.GetID());
	    }

	    if (resolved_mppatlv == NULL) return false;
	    unsigned int loadAddr = (resolved_mppatlv->GetParallelPhysicalAddress()/m_NumWordsPer32) * 32;
	    // resolved addr is in terms of user vectors (micro code locations).
	    resolvedAddr = loadAddr + resolved_addr;
	    if (offset >0)
		// jumps are always moved up 1 vector fromt the src location,  set offset to 0 because
		// we have no way to get the jmp target cache info for a pattern.
		resolvedAddrsMap[offset-1] = 0;
	}
    }

    return true;
}



bool MP_PatternLV::
VerifyPattern(UTLDigitalSlice slice, int hwType)
{
    bool verifyStatus = true;
    printf ("Start PatternVerify Pattern %s, DomainId = %d, DataRatio = %d \n", GetName(), slice.GetDomainId(), slice.GetDataRatio());

    // get pin information needed to do the verify
    const std::vector<int>& pgidToSigIdLookup = MP::RsrcAllocManager::Instance()->GetPgidToSignalIdVector();
    std::vector<int> validPins;      // sig index yields pgid for patternPins - built during filtering
    std::vector<int> sigIdLookup;    // index by pgid yields sigId
    int largestPgid = 0;

    UTL::PinML patPinML = patLV.GetPins();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if ( patPinML.Valid() ) {
        utl_IPinML iPins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        iPins.SetFilter(GetDigitalFilter(hwType));

	for (utl_IPinMLIter pinItr = iPins.Begin(NO_SITES); !pinItr.End(); pinItr++ ) {
            const utl_PinSRec& pinRec = (*pinItr);
	    int pgid = pinRec.GetPgid();
	    largestPgid = (pgid > largestPgid) ? pgid : largestPgid;
	    validPins.push_back(pgid);
	    int sigId = (pgidToSigIdLookup.size() > 0) ? pgidToSigIdLookup[pgid] : -1;
	    sigIdLookup.push_back(sigId);
	}
    }




    int vec_offset = 0;
    UTLPatternSupport utlPat = patLV.GetParent();
    UTLSrcPatVarSupport utlSrcPat =  patLV.GetSourcePatLV();
    int numBlocks = utlSrcPat.GetNumDigitalSliceBlocks(slice, UTL_NormalBlk);
    int signalCount = validPins.size();
    vector<vector<int16_t> > unCompBlockVectorData;
    unCompBlockVectorData.resize(largestPgid + 1);
    int blockVectorCount = utlPat.GetVectorBlockSize();
    const int headerLength = 2;  // 2 int16 = 32 bits
    int bufferSize = blockVectorCount + headerLength;
    char errMsg[1024];
    int namespaceId = utlPat.GetPatternNameSpace().GetID();
    MP::NSResourceAllocator *pResAlloc = MP::RsrcAllocManager::Instance()->GetResourceAllocator(namespaceId);
    if (pResAlloc == NULL)
    {
	sprintf(errMsg, "Problems encounted in \"VerifyPattern\" obtaining resource allocator for namespaceId<%d>d>.", namespaceId);
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	return false;
    }
    const MP::NSResourceAllocatorSlice *pResAllocSlice = pResAlloc->GetSlice(slice);
    if (pResAllocSlice == NULL)
    {
	sprintf(errMsg, "Problems encounted in \"VefiryPattern\" obtaining resource allocator for DomainId<%d> and DataRatio<%d>.", slice.GetDomainId(), slice.GetDataRatio());
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	return false;
    }

    int vectorStatus = true;
    for (int currentBlock = 0; currentBlock < numBlocks; currentBlock++)
    {
	bool blockGood = true;
	int numVecs = utlSrcPat.GetDigitalSliceBlockSize(slice, currentBlock, UTL_NormalBlk);
	for (int sigIdx = 0; sigIdx < signalCount; sigIdx++)
	{
	    int pgid = validPins[sigIdx];
	    if (sigIdLookup.size() > 0)
	    {
		// uncompressed data for debug
		vector<int16_t> &uncompDataBuffer = unCompBlockVectorData[pgid];
		uncompDataBuffer.resize(bufferSize);
		uncompDataBuffer[0] = 0; uncompDataBuffer[1] = 0;
		// Get uncompressed data for debugging.
		int numVectorData = utlSrcPat.GetVectorData(currentBlock, UTL_NormalBlk, pgid, &uncompDataBuffer[headerLength], bufferSize - headerLength, false, true);
	    }
	    else
	    {
		sprintf(errMsg, "Problems encountered in \"VerifyPattern\" SignalID lookup table is empty.");
		UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
		return false;
	    }
	}

	std::vector<unsigned int> directionIds;
	utlSrcPat.GetVectorDirIdsBySlice(slice, currentBlock, directionIds);
	// Get the local to global mapping for the direction ids for this pattern.
	// These are slice based local direction ids that are seen on the vector.
	std::vector<unsigned int> ltog_direction_array = utlSrcPat.GetLDirIdToDirIdLookup();
	// Get info from Resource Allocator where we mapped each global direction id
	// to an entry in the IOS Map.  Get the index where the IOS channel settings for
	// this direction id are stored in the map.

	std::vector<int> iosExpectData;

	int numDirectionIds = directionIds.size();
	for (int ii = 0; ii < numDirectionIds; ii++)
	{
	    unsigned int localDirId = directionIds[ii];
	    unsigned int globalDirId = ltog_direction_array[localDirId];
	    const int address = pResAllocSlice->GetIOSMapEntryIndex(globalDirId);
	    unsigned int loc = address;
	    if (loc > 512)
	    {
		char errMsg[1024];
		sprintf(errMsg, "Invalid IOSMapEntryIndex encountered when obtaining direction information.");
		UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
		return false;
	    }
		   
	    iosExpectData.push_back(loc&0xFF);
	}

	blockGood = VerifyPatternBlock(unCompBlockVectorData, iosExpectData, vec_offset, numVecs, utlSrcPat,  namespaceId, hwType, slice);
	if (blockGood == false) {
	    vectorStatus = false;
	    verifyStatus = false;
	}
		
	vec_offset += numVecs;
    }


    // Now verify the micro-instructions

    unsigned int *dataPtr = NULL;
    vec_offset = 0;
    bool microBlockStatus = true;

    // Load the opcodes, micro-instructions are stored in the data ratio 1 slice.
    unsigned int startAddr = (parallelPhysicalAddr / m_NumWordsPer32) * 32;   // convert words into vector address
    UTLDigitalSlice DataRatio1Slice(slice.GetDomainId(), 1);
    int numMicroBlocks = utlSrcPat.GetNumDigitalSliceBlocks(DataRatio1Slice, UTL_NormalBlk);
    bool microCodeStatus = true;
    std::map<int, int> resolvedAddrsMap;
    bool resolveStatus = GetReolvedRefs(resolvedAddrsMap);
    if (resolveStatus == false || verifyStatus == false) {
	printf ("PatternVerify failed, cannot get resolve the pattern references.\n");
	sprintf(errMsg, "PatternVerify failed, cannot get resolve the pattern references.");
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	return false;
    }

    int block_offset = 0;
    for (int microBlockNum = 0; microBlockNum < numMicroBlocks; microBlockNum++) {

	int numMicros = utlSrcPat.GetBlockSize(microBlockNum, UTL_NormalBlk);

	// Get micro instruction data : Get Indirect Data which was written using AllocateTSBlockData() by translator.
	unsigned int indirectSize = 0;
	std::vector<unsigned int> indirectBuf;
	// index MP_BLockDataSize contains buffer size needed for getting data blob
	int size = sizeof(unsigned int);
	int bytesRead = patLV.GetTSBlockData(microBlockNum, MP_BLOCK_DATA_SIZE, (void *)&indirectSize, size, false, true);
	if (indirectSize > 0)   {
	    indirectBuf.resize(indirectSize);
	    dataPtr = &(indirectBuf[0]);
	    // index MP_BlockData contains data blob
	    bytesRead = patLV.GetTSBlockData(microBlockNum, MP_BLOCK_DATA, (void *&)dataPtr, indirectSize, false, true);
	}

	std::vector<unsigned int> expectUnist;
	if (dataPtr)  {
	    MP_PatMemHwAccess pMemAcc;
	    MP_InstrData instrData;
	    const std::map<unsigned int, int>& globalRptIAddr = pResAllocSlice->GetRPTIAddr();
	    instrData.Serialize(dataPtr);





	    unsigned int simVecAddr = startAddr;
	    // int numOpcodes = indirectSize / 8;
	    int numOpcodes = *dataPtr;

	    // only get the RPTI local table once.
	    std::map<unsigned int, std::vector<int> > rptiTable = GetRptILookupTable();
	    unsigned int rptValue = 0;
	    for (int opcodeOffset = 0; opcodeOffset < numOpcodes; opcodeOffset++) {
		unsigned int tmp[2];
		unsigned int *tmpPtr = tmp;
		unsigned int opcode;
		instrData[opcodeOffset].GetOpcode(&opcode);
		if (instrData[opcodeOffset].ContainsMatchPipeline()) {
		    unsigned int operand = utlPat.GetPatternMatchPipeline() -2;
		    instrData[opcodeOffset].SetOperand(operand);
		}

		if (opcode == IndirRpt)
                    {
                        // convert to global indirect data address
                        unsigned int operand;
                        int rptIindex = 0;
                        instrData[opcodeOffset].GetOperand(&operand);
                        unsigned int rptValue = GetRptIByIndex(operand);
                        const std::map<unsigned int, int> ::const_iterator globalRptIterator = globalRptIAddr.find(rptValue);
                        if (globalRptIterator != globalRptIAddr.end()) // found the value in the table
                            rptIindex = globalRptIterator->second;
                        instrData[opcodeOffset].SetOperand(rptIindex);
                    }
		// check to see if this micro-instruction contains a label reference
		std::map<int, int>::const_iterator addrIter = resolvedAddrsMap.find(opcodeOffset+vec_offset);
		if (addrIter != resolvedAddrsMap.end()) {
		    int addr = addrIter->second;
		    // update the reference location
		    instrData[opcodeOffset].SetOperand(addr);
		}


		instrData[opcodeOffset].Save(tmpPtr);
		expectUnist.push_back(tmp[0]);
	    }

	    microBlockStatus = VerifyUinstBlock(expectUnist, resolvedAddrsMap, utlSrcPat, hwType, vec_offset, numOpcodes);
	    if (microBlockStatus == false) {
		verifyStatus = false;
		microCodeStatus = false;
	    }

	}
	
	startAddr += numMicros*8;
	vec_offset += numMicros;
    }

    if (verifyStatus == false) {
	sprintf(errMsg, "PatternVerify failed, vector/IO status = %s, micro status = %s", ((vectorStatus) ? "Good" : "Fail"), ((microCodeStatus) ? "Good" : "Fail"));
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
    }

    printf ("PatternVerify Complete, verify = %s \n", ((verifyStatus) ? "Good" : "Fail"));
    return verifyStatus;
}


bool IsInvalidInstLastVector(const UTLPatternMicroInstrData& microInst)
{
  bool invalid_last_inst = false;
  unsigned int type1 = (microInst.GetInstr() & UTL_GENERIC_TYPE1_MASK);
  if (
      (type1 == UTL_GENERIC_JUMP) ||
      (type1 == UTL_GENERIC_COND_JUMP) ||
      (type1 >= UTL_GENERIC_END_LOOPA && type1 <= UTL_GENERIC_END_LOOPD) ||
      (type1 >= UTL_GENERIC_END_CLOOPA && type1 <= UTL_GENERIC_END_CLOOPD) ||
      (type1 == UTL_GENERIC_END_LOOP_CPU) ||
      (((type1 >= UTL_GENERIC_START_LOOPA) && (type1 <= UTL_GENERIC_START_LOOPD)) || (type1 == UTL_GENERIC_START_LOOP_CPU)) ||
      ((type1 >= UTL_GENERIC_START_CLOOPA && type1 <= UTL_GENERIC_START_CLOOPD))      
      )
      invalid_last_inst = true;

  return invalid_last_inst; 
}



// Returns true if the vectors from the stopVec, and up to numVecsToCheck-1 before,
// contain micro-instructions that are invalid on the last vector(s) of the pattern (pass
// in numVecsToCheck = 2 to check the last and next to last vectors of the pattern.)
bool MP_PatternLV::
InvalidLastVector(int stopVec, int numVecsToCheck, UTLPatternMicroInstrData& InvalidInst, unsigned& invaldVecOffset)
{
    // modLoadSize is true for MPPatAllocatorSUT, we have told the PatternLV is bigger than it is.
    // When this is true we will return false for the InvalidLastVector to prevent accssing an invalid vector.
    if (modLoadSize) return false;

    int patVecOffset = (stopVec - numVecsToCheck + 1);
    if (patVecOffset < 0) return true;

    // Find the block that contains the target vectors
    UTLSrcPatVarSupport utlSrcPat = patLV.GetSourcePatLV();
    int blockSize = 0;
    int blockStart = 0;
    int numBlocks = utlSrcPat.GetNumBlocks();
    int blockNum = 0;
    for (blockNum = 0; blockNum < numBlocks; ++blockNum) {
        blockSize = utlSrcPat.GetBlockSize(blockNum);
        blockStart = utlSrcPat.GetBlockStartOffset(blockNum);
        if (patVecOffset >= blockStart && patVecOffset < blockStart + blockSize) 
            break;
    }

    int blockOffset = patVecOffset - blockStart;
    if (blockOffset < 0) return true;

    // Get the micro-instructions for the block containing the target vector
    std::vector<int> microids;
    std::vector<int> microInstBlock = utlSrcPat.GetMicroInstrIds(blockNum, true);
    for (int vecIndex = 0; vecIndex < numVecsToCheck; vecIndex++) {
        microids.push_back(microInstBlock[blockOffset++]);
        if (blockOffset == blockSize && vecIndex < numVecsToCheck-1) {
            // End of the block -> get the instructions for the next block
            blockNum++;
            microInstBlock = utlSrcPat.GetMicroInstrIds(blockNum, true);
            blockSize = utlSrcPat.GetBlockSize(blockNum);
            blockStart = utlSrcPat.GetBlockStartOffset(blockNum);
            blockOffset = 0;
        }
    }
 
    bool invalidinstr = false;
    for (auto itr(microids.begin()), etr(microids.end()); itr != etr && invalidinstr == false; ++itr) {
        int microInstId(*itr);
        UTLPatternMicroInstrData microData = utlSrcPat.GetMicroInstrData(microInstId);
	invalidinstr = IsInvalidInstLastVector(microData);
        if (invalidinstr) {
            InvalidInst = microData;
            invaldVecOffset = patVecOffset + itr - microids.begin();
        }
    }
    return invalidinstr;
}

#endif

void MP_PatternLV::testPortRegisterVldCallback( void (*callback)(unsigned int *, unsigned int) )
{
   testPort = callback;
}

void MP_PatternLV::callbackVldTest( unsigned int *vldStream, unsigned len )
{
   if ( testPort != NULL ) {
      (*testPort)( vldStream, len );
   }
}

