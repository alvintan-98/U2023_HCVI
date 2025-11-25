
#if !defined(STAND_ALONE)

#include "HSI_BurstLoader.h"

#if MAKE_HSI_DIGITAL
    #include "HSI_PatternExec.h"
    #include "XDB/Phoenix/derived/registers/PHX_HSI2X1.h"
#endif // MAKE_HSI_DIGITAL

    #include "testerbus/resource/SiteHelper.h"

    #include "testerbus/manager/InstrumentTable.h"
    #include "instrument_generic/generic/Instrument.h"
    #include <ltxzip_obj.hxx>

//    #define DMA_ENABLE                          1

#include "manageUserData.h"
#include "manageHwRuntime.h"

#endif

#include "TS_PatternSupport.h"
#include "HSI_Pattern.h"

#include <vector>

#include "config/phx_hsi1x/HeliosGlobals.h"
#include <iomanip>
#include <cmath>
#include <bitset>
#include <algorithm>
#include "UTL_ModelInterface.h"



// #define DEBUG_MISMATCH_ACROSS_SLOT_AND_SEGMENT 1

#define ERR_MESSAGE_LEN                         1024
const char* ev_Indent (int indent);


HSI2XRevNumber::
HSI2XRevNumber():
    TSRevNumber()
    
{
    InitializeRevisionChangeData();
    InitializeSectionRevisions(HSI_LAST_DATA_SECTION, HSI_WS_LAST_BLOCK_SECTION);
    UpdateReleaseSectionRevisions();

}

HSI2XRevNumber::
~HSI2XRevNumber()
    
{
}


void HSI2XRevNumber::
InitializeRevisionChangeData()

{

    // Add revision change data following this, for example if revision is now 1 because HSI_WS_GLOBAL_DATA changed to 
    // section revision 1, the following revChangeDefs code would be added, Each new revision will add an entry to the
    // revChangeDefs data

    /*
    TSRevChangeData changeData(1);                                                                         // new revision number is 1
    changeData.GetSectionChanges().push_back(TSsectChangeData(HSI_WS_GLOBAL_DATA, TSGlobalSection, 1));     // caused by change in HSI_WS_GLOBAL_DATA to changing to section revision 1
    revChangeDefs.push_back(changeData);
    */

}

void HSI2XRevNumber::
ClearFileRevisions()
{
    filePatRevision = 0;
    fileBlockSectionRevs.clear();
    fileSectionRevs.clear();
    fileBlockSectionRevs.resize(HSI_WS_LAST_BLOCK_SECTION, 0);
    fileSectionRevs.resize(HSI_LAST_DATA_SECTION, 0);
}


// Setup revision number info for unit test for writing the upf file (unit test API)
void HSI_PatternLV::
SetupRevisionDataForWrite(int revNumber)
{
    std::vector<TSRevChangeData> revChangeDefs;
    std::set<int> blkSectUsed;
    std::set<int> sectUsed;
    int HSI_NEW_GLOBAL_SECT = HSI_LAST_DATA_SECTION;
    int HSI_NEW_GLOBAL_SECT2 = HSI_LAST_DATA_SECTION+1;
    int HSI_NEW_GLOBAL_SECT3 = HSI_LAST_DATA_SECTION+2;
    int HSI_NEW_BLOCK_SECT = HSI_WS_LAST_BLOCK_SECTION;
    
    switch (revNumber) {
      case 0: {
          // simulate an write data for a rev 1 file.  The file will be rev 1 if it contains the new section.
          
          // modify rev defintions for rev 1
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);

          // set the new section used, this will make the rev for this translation be 1.
          sectUsed.insert(HSI_NEW_GLOBAL_SECT);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);

          
      }
      break;

      case 1: {
          // simulate an write data for a rev 1 file.  The file will be rev 1 if it contains the new section.
          
          // modify rev defintions for rev 1
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);

          // do no set the new section used, this will make the rev for this translation be 0.
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
          
      }
      break;

      case 2: {
          // simulate an write data for a rev 2 file.  The file will be rev 2 if it contains  if it contains HSI_WS_RPT_INDIRECT_DATA
          // or rev 1 if it contains the HSI_NEW_GLOBAL_SECT section, or rev 0 otherwise.
          
          // modify rev defintions for rev 2
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);

          // set the new section used, this will make the rev for this translation be 1 or 2 (2 if contains rpti).
          sectUsed.insert(HSI_NEW_GLOBAL_SECT);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

      case 3: {
          // simulate an write data for a rev 3 file.  The file will be 
          //   rev 3 if it contains  the HSI_NEW_GLOBAL_SECT2
          //   rev 1 if it contains  the HSI_NEW_GLOBAL_SECT1
          
          // modify rev defintions for rev 3
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section HSI_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);

          // set the new section2 used, this will make the rev for this translation be 3.
          sectUsed.insert(HSI_NEW_GLOBAL_SECT2);
          sectUsed.insert(HSI_NEW_GLOBAL_SECT3);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

      case 4: {
          // simulate an write data for a rev 3 file.  The file will be 
          //   rev 3 if it contains  the HSI_NEW_GLOBAL_SECT2
          //   rev 1 if it contains  the HSI_NEW_GLOBAL_SECT1
          
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section HSI_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);

          // don set the new section2 used, this will make the rev for this translation be 2 if rpti or rev 0.
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }

      break;
      case 5: {
          // simulate an write data for a rev 6 file.  The file will be 
          //   rev 3 if it contains  the HSI_NEW_GLOBAL_SECT2
          //   rev 1 if it contains  the HSI_NEW_GLOBAL_SECT1


          // define change def data for rev 6
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section HSI_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section HSI_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);

          // HSI2XPat rev 3, HSI2XRptIPat Rev 6, HSI2XSubPat rev 5
          sectUsed.insert(HSI_NEW_GLOBAL_SECT2);
          sectUsed.insert(HSI_NEW_GLOBAL_SECT3);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
      case 6: {
          // simulate an write data for a rev 6 file.  The file will be 
          //   rev 3 if it contains  the HSI_NEW_GLOBAL_SECT2
          //   rev 1 if it contains  the HSI_NEW_GLOBAL_SECT1


          // define change def data for rev 6
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section HSI_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section HSI_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);
          // HSI2XPat rev 4, HSI2XRptIPat Rev 6, HSI2XSubPat rev 5
          sectUsed.insert(HSI_NEW_GLOBAL_SECT);
          blkSectUsed.insert(HSI_NEW_BLOCK_SECT);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

    }
}


// Setup revision number info for unit test for reading the upf file (unit test API)
void HSI_PatternLV::
SetupRevisionDataForRead(int revNumber)
{
    std::vector<TSRevChangeData> revChangeDefs;
    std::vector<int> releaseBlockSectionRevs;
    std::vector<int> releaseSectionRevs;
    std::set<int> blkSectUsed;
    std::set<int> sectUsed;

    int HSI_NEW_GLOBAL_SECT = HSI_LAST_DATA_SECTION;
    int HSI_NEW_GLOBAL_SECT2 = HSI_LAST_DATA_SECTION+1;
    int HSI_NEW_GLOBAL_SECT3 = HSI_LAST_DATA_SECTION+2;
    int HSI_NEW_BLOCK_SECT = HSI_WS_LAST_BLOCK_SECTION;

    switch (revNumber) {
      case 0: {

          // define change def data for rev 4
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section HSI_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section HSI_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);

          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
      case 1: {
          // set the release to a release newer than the upf, Release revision is 6, reading files from 0, 1, 2, and 3

          // define change def data for rev 6
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section HSI_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section HSI_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(HSI_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section HSI_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);

          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
    }
}

#if !defined(STAND_ALONE)
#include <fstream>
#include <iostream>
using namespace TSPatternSupportUtils;
using namespace LTXC;
using namespace Helios;


#endif // STAND_ALONE


//#define DEBUG_HSI_PATTERNLV    1

void (*HSI_PatternLV::testPort)(unsigned int *, unsigned int) = 0;

using namespace LTXC;
using namespace Cosmos;


#if !defined(STAND_ALONE)

utl_HWAttr &GetHSI2XDigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        DigitalFilter.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::Helios::UTL_HWTYPE_HSI2x_TX));
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}
#endif

HSI_GlobalData::HSI_GlobalData()
{
    m_flags.Clear();
}

HSI_GlobalData::~HSI_GlobalData()
{
    m_flags.Clear();
}

unsigned int HSI_GlobalData::GetBufSize()
{
    int totalSize = 4;
    return totalSize;
}

// Write or read data to/from specified buffer based on bWrite boolean value
void HSI_GlobalData::Serialize(unsigned int *buf, bool bWrite)
{
    if (bWrite == false)
        m_flags.all = buf[0];
    else
        *buf = (unsigned int)m_flags.all;
}


void HSI_GlobalData::DebugDump(FILE* file, int indent)
{
    int i;
    fprintf(file, "\n");
    fprintf(file, "%s******DebugDump of Global Instrument Data******\n", EV_NS(ev_Indent(indent)));
    fprintf(file, "\n");

}




bool HSI_PatternLV::m_debugPrint = false;
bool HSI_PatternLV::m_printAddrOnly = false;
bool HSI_PatternLV::m_debugRptLoopCount = false;
bool HSI_PatternLV::m_debugDumpVld = false;
bool HSI_PatternLV::m_singleThreadPatLoad = false;
bool HSI_PatternLV::m_verifyPat = false;

//***************************************************************************************
//     HSI_PatternLV class
//***************************************************************************************
HSI_PatternLV::HSI_PatternLV(int patlvid):
                                m_patLVId(patlvid),
                                m_globalData(),
                                m_patLV(patlvid),
                                m_loaderStatus(HSI_NeedsReload),
                                m_dataRatio(1),
				m_patternSize(0),
                                m_PId(-1),
                                m_revNumber(),
                                m_validData(true),
                                m_genericToHSI2XXref(NULL),
                                m_PatternLoadTransactionCount(-1)

{
    UTLPatternSupport utlPat = m_patLV.GetParent();
    int revValue = utlPat.GetUnitTestRevCheckValue();

#if !defined(STAND_ALONE)
    m_debugPrint = (getenv("HSI_PAT_LOAD_DEBUG") != NULL);
    m_printAddrOnly = (getenv("HSI_LOAD_ADDR_ONLY") != NULL);
    m_debugDumpVld = (getenv("HSI_PAT_DUMP_VLD") != NULL);
    m_singleThreadPatLoad = (getenv("HSI_SINGLE_THREAD_PAT_LOAD") != NULL);
    m_verifyPat = (getenv("HSI_PAT_VERIFY") != NULL);
    m_dmaUsed = true;


    m_validData = ReadFileData();
#else
    // Check to see if unit test for checking pattern revsion
    if (revValue >= 0)
        SetupRevisionDataForWrite(revValue);

#endif

#if !defined(STAND_ALONE)
    if (LtxSoftwareUnitTest) {
        UTL::StringS patName = (const char*)m_patLV.GetName();
        if (patName.Length() != 0) {
            // modify the patternSize for the pattern Allocator unit test.  This is done so we can test
            // the pattern allocation for all of memory without huge pattern files.
            const char* patSizeStr = getenv((const char*)patName);
            if (patSizeStr != NULL) {
                int patSize =  atoi(patSizeStr);
                SetPatternSize(patSize);
                modLoadSize = true;
                
            }
        }
    }
#endif

}



bool HSI_PatternLV::ReadFileData()
{

#if !defined(STAND_ALONE)
    UTLPatternSupport utlPat = m_patLV.GetParent();
    int revValue = utlPat.GetUnitTestRevCheckValue();
    int bytesRead = -1;
    // Check to see if unit test for checking pattern revsion
    if (revValue >= 0)
        SetupRevisionDataForRead(revValue);


    int revisionDataSize = 0;
    m_revNumber.UpdateFileRevisions();
    int numBytes =  m_patLV.GetTSData((int)HSI_REVISION_DATA_SIZE, (void *)&revisionDataSize, sizeof(int), false);
    if (numBytes <= 0) {
        m_revNumber.ClearFileRevisions();
    }
    else {
        std::vector<unsigned int> data;
        data.resize(revisionDataSize);
        void* dataBuffer = &data[0];

        bytesRead = m_patLV.GetTSData(HSI_REVISION_DATA, dataBuffer, revisionDataSize*sizeof(int), false);
        if (bytesRead != -1) {
            m_revNumber.Deserialize(data);
            bool validRevision = m_revNumber.CheckRevision();
            if (validRevision == false) {

                UTLSrcPatVarSupport srcPatVar = m_patLV.GetSourcePatLV();
                std::string fileName;
                int line=0;
                bool bstatus = srcPatVar.GetFileAndLine(0, fileName, line);

                m_validData = false;
                std::string msg("Unable to create the HSI2X pattern object for ");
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
            m_validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the HSI2X pattern revision number data");
            return false;
        }
    }


    bytesRead = GetGlobalData();

    numBytes = 0;
    // bytes read will be 0 in the case of translation if the RecreateLV happens before the HSI_PatternLV
    // object has been created. This can happen if the pattern is modified before the initial run of the
    // program (in that case the initial Translate will create the Translated PatternLV object by reading
    // it from disk, then will translate the pattern. The translation will create the HSI_PatternLV object
    // after RecreateLV is called.

    //    if (bytesRead != 0) {
//         if ( bytesRead == -1 ) {
//             char errMsg[1024];
//             sprintf(errMsg, "HSI2X:Unable to load pattern '%s'. Unable to resolve global data. Please recompile the pattern.\n", (const char*)m_patLV.GetName());
//             m_validData = false;
//             UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
//             return false;
//         }
        if ( m_debugPrint ) {
            m_globalData.DebugDump(stdout, 0);
        }

        numBytes = m_patLV.GetTSData(HSI_WS_PATTERN_SIZE, (void*)&m_patternSize, sizeof(int), false);
        if ( numBytes != sizeof(unsigned int) ) {
            m_validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the PatternSize");
            return false;
        }

        int numBlocks = 0;
        numBytes = m_patLV.GetTSData(HSI_WS_BLOCK_DATA_SIZE, (void*)&numBlocks, sizeof(int), false);
        if ( numBytes != sizeof(unsigned int) ) {
            m_validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the number Pattern Blocks");
            return false;
        }

        blockData.resize(numBlocks);
        numBytes = m_patLV.GetTSData(HSI_WS_BLOCK_DATA, (void*)blockData.data(), numBlocks*sizeof(HSI2XBlockData), false);
        if ( numBytes != numBlocks*sizeof(HSI2XBlockData) ) {
            m_validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the PatternBlock data");
            return false;
        }


        int numSubPats = 0;
        numBytes = m_patLV.GetTSData(HSI_SUB_PAT_DATA_SIZE, (void*)&numSubPats, sizeof(int), false);
        if ( numBytes != sizeof(unsigned int) ) {
            m_validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the number Sub Patterns");
            return false;
        }

        subPatData.resize(numSubPats);
        numBytes = m_patLV.GetTSData(HSI_SUB_PAT_DATA, (void*)subPatData.data(), numSubPats*sizeof(HSISubPatType), false);
        if ( numBytes != numSubPats*sizeof(HSISubPatType) ) {
            m_validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the SubPats data");
            return false;
        }




        m_genericToHSI2XXref = new TSPatternAddrXref(false);

        // fill HSI2X Xref
        int retSize = 0;
        numBytes =  m_patLV.GetTSData((int)HSI_XREF_SIZE, (void *)&retSize, sizeof(int), false);
        if ( retSize > 0 ) {
            std::vector<unsigned int> data;
            data.resize(retSize);
            void* dataBuffer = &data[0];
            
            bytesRead = m_patLV.GetTSData(HSI_XREF_DATA, dataBuffer, retSize, false);
            if ( bytesRead == -1 ) {
                m_validData = false;
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the XREF data");
                return false;
            }
            m_genericToHSI2XXref->Deserialize((const IntVector&)data);
        }

        //    }


#endif
    return true;    

}

void HSI_PatternLV::Clear()
{
    delete m_genericToHSI2XXref;
    m_genericToHSI2XXref = NULL;
}


//-------------------------------------------------------------------------------------------------------
// Add entry to the Generic to HSI2X3x Xref object
//-------------------------------------------------------------------------------------------------------
void HSI_PatternLV::
AddHSI2XXrefEntry(int srcVecEnd, int compressedAddr, int expEndAddr)
{
    if (m_genericToHSI2XXref != NULL)
        m_genericToHSI2XXref->AddEntry(srcVecEnd, compressedAddr, expEndAddr);
}
    
//-------------------------------------------------------------------------------------------------------
// Convert the Xref Data into a stream of ints.
//-------------------------------------------------------------------------------------------------------
void HSI_PatternLV::
SerializeXrefData(std::vector<int>& data) const
{
    if (m_genericToHSI2XXref != NULL)
        m_genericToHSI2XXref->Serialize(data);
}

//-----------------------------------------------------------------------------
//  Calculate the size (in ints) of the buffer needed to store the serialized this object.
//-----------------------------------------------------------------------------
unsigned int HSI_PatternLV::
GetXrefSerializedSize(void) const
{
    if (m_genericToHSI2XXref == NULL)
        return 0;

    return m_genericToHSI2XXref->GetSerializedSize();
}


//-----------------------------------------------------------------------------
// Return srcOffset(s) corresponding to tester offset
//-----------------------------------------------------------------------------
int HSI_PatternLV::
GetSrcOffset(int hsi2x3xOffset, int& srcBeginOffset, int& srcEndOffset)
{
    srcBeginOffset = hsi2x3xOffset;
    srcEndOffset = hsi2x3xOffset;
    if (m_genericToHSI2XXref == NULL)
        return 0;
    return m_genericToHSI2XXref->GetOrigAddr(hsi2x3xOffset, srcBeginOffset, srcEndOffset);
}


//-----------------------------------------------------------------------------
// Return corresponding tester offset(es) for given source offset
//-----------------------------------------------------------------------------
int HSI_PatternLV::
GetGenericDestOffset(int srcOffset, int& destBeginOffset, int& destEndOffset)
{
    destBeginOffset = srcOffset;
    destEndOffset = srcOffset;
    if (m_genericToHSI2XXref == NULL)
        return 0;
    bool singleLoc =  m_genericToHSI2XXref->GetDestAddr(srcOffset, destBeginOffset, destEndOffset);
    return destBeginOffset;
}


void HSI_PatternLV::RemapPattern()
{
    Clear();
    m_validData = ReadFileData();
#if !defined(STAND_ALONE)
    MarkPatternForReload();
#endif // !defined(STAND_ALONE)
}

HSI_PatternLV::~HSI_PatternLV()
{
    Clear();

#if !defined(STAND_ALONE)
    int PId = GetPId();
#if MAKE_HSI_DIGITAL
    if ( PId >= 0 ) {
	HSI_MTDPatternAllocator::Instance()->DeallocPattern(PId);
    }
#endif // MAKE_HSI_DIGITAL
#endif // !defined(STAND_ALONE)

}

const std::string HSI_PatternLV::GetName() const
{
    return m_patLV.GetSourcePatLV().GetName();
}

UTLPatternType HSI_PatternLV::GetPatternType() const
{
    return m_patLV.GetPatternType();
}



int HSI_PatternLV::GetGlobalData()
{
    unsigned int bufSize = 0;
    int size = sizeof(unsigned int);
    int bytesRead = m_patLV.GetTSData (HSI_GLOBAL_DATA_SIZE, (void*)&bufSize, size, false);  // index 0 contains buffer size for data blob
    if ( bufSize == 0 )
        return bufSize;
    std::vector<unsigned int> global_buf;
    if ( (bufSize > 0) && (bytesRead != 0) ) {
        global_buf.resize(bufSize);
        void* buf = &global_buf[0];
        bytesRead = m_patLV.GetTSData (HSI_GLOBAL_DATA, buf, bufSize, false);  // index 1 for data blob
        if ( bytesRead != -1 )  {
            m_globalData.Serialize((unsigned int *)buf, false);
        }
    }
    return bytesRead;
}


#if !defined(STAND_ALONE)

void HSI_PatternLV::SetLoaderStatus(int bits)
{
    m_loaderStatus = bits;
}

void HSI_PatternLV::ResetLoaderStatus(int bits)
{
    ((HSI_PatternLV*)(this))->m_loaderStatus = m_loaderStatus & ~bits;
}

void HSI_PatternLV::MarkPatternForReload()
{
    SetLoaderStatus(m_loaderStatus | HSI_NeedsReload);
}


void HSI_PatternLV::ForcePatternReload()
{
    SetLoaderStatus(HSI_InitialLoad | HSI_VectorDataStale);
    UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();
    utlSrcPat.ForcePatternReload();
}

int HSI_PatternLV::GetPID() const
{
   return m_PId;
}

void HSI_PatternLV::SetPID(int pid)
{
    if ( pid < 0 )
        return;
    HSI_PatternLVManager *hsi2xPatLVMgr = HSI_PatternLVManager::Instance(); 
    hsi2xPatLVMgr->SetPid(pid, this);

    m_PId = pid;
}


unsigned int HSI_PatternLV::
getNumActiveSites() 
{
    SiteIter siteItr;
    unsigned int numActiveSites = 0;
    for (siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
	if (*siteItr > numActiveSites) 
	    numActiveSites = *siteItr;
    return numActiveSites;

}


HSISubPatType HSI_PatternLV::
 GetSubPatData(int subPatIndex)
{;
    HSISubPatType subPat(0,0,0);
    if (subPatIndex >=0 && subPatIndex < subPatData.size())
        subPat = subPatData[subPatIndex];
    return subPat;

}
    
//-------------------------------------------------------------------------------------------------------
// Setup all the pin structures we need to do the rest of the load.  Both pattern pins and scan pins
// need to be filtered by slice, digital type, compiled type, and NULL_PIN state.
// Build the filtered scan pins as we do the final filter on the pattern pins.  When we first
// get the scan pins they have not been filtered at all.
// ScanId for each scan resource is used to cooperate with VLD_DSP_CSR::DSPC to index into VLD_SCAN_ID memory only.
// They are assigned with sequential numerical values, starting at 0 for each segment which will be used to
// calculate channel offset for each scan resource as index into VLD_SCAN_ID memory. The channel offset into VLD_SCAN_ID
// memory is relative to each segment. pgidToScanIdLookup will be used to get scan resource channel offset into VLD_SCAN_ID memory.
//-------------------------------------------------------------------------------------------------------
void HSI_PatternLV::SetupPins(UTLSrcPatVarSupport &utlSrcPat, std::vector<int> &validPins, int &largestPgid, UTL::PinML& nPins)
{
    bool bHasScan = false;
    UTL::PinML patPinML = m_patLV.GetPins();
    UTL::PinML patternPins;        // Will contain the filtered pins when done.
    utl_IPinMLIter pinItr;
    int sigId = -1;
    static Core::Resource TxNRsrc("HSI2x_TXN");

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    if ( patPinML.Valid() ) {
        utl_IPinML ipins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        ipins.SetFilter(GetHSI2XDigitalFilter());

        // Look at the first instance of each pin for current HSI2X HW type. Only one instance for each pin represented with utl_IPinML.
        for ( pinItr = ipins.Begin(NO_SITES); !pinItr.End(); pinItr++ ) {
            const utl_PinSRec& pinRec = (*pinItr);
            const Core::ResourceItem &rItem(pinItr->GetTesterBusResourceItem());
            if (TxNRsrc.contains(rItem)) {
                // the pin is a N channel pin, we only load P channel pins, add the pin to the nPins PinML
                UTL::StringS pinName = pinRec.GetPinName();
                nPins += pinName;
                continue;
            }

            int pgid = (*pinItr).GetPgid();
            largestPgid = (pgid > largestPgid) ? pgid : largestPgid;
            validPins.push_back(pgid);

        } // all pins


        if ( m_debugPrint ) {
            int size = validPins.size();
            std::cout << "Valid pins from SetupPins(): " << std::endl;
            for ( int j = 0; j < size; j++ ) {
                std::cout << "  pgid[" << j << "] = " << validPins[j] << std::endl;
            }
            if ( size == 0 ) {
                std::cout << "  No valid pins from SetupPins() " << std::endl;
            }
        }
    }
}  // end of SetupPins


bool HSI_PatternLV::LoadSlice(UTLDigitalSlice slice, bool completeLoad)
{
    return true;
}



bool HSI_PatternLV::ValidatePins()
{

    bool pinsValid = true;
    // Verify the VI pins are only PD3x pins, other vi types are not digital pins.

    UTL::PinML patPinML = m_patLV.GetPins();
    utl_IPinML patIpins(UTL_GetInternalPinML(patPinML));
    patIpins.DisableInvalidPins(); // Filter out NULL PinType
    UTL_RESOURCE_MANAGER* resourceManager(UTL_RESOURCE_MANAGER::instance());
    
    std::set<int> invalidTypes;
    int hsi1xTXHwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("HSI1x_TX");
    invalidTypes.insert(hsi1xTXHwType);
    int hsi1xRXHwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("HSI1x_RX");
    invalidTypes.insert(hsi1xRXHwType);
    int hsioTXHwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("HSIO_TX");
    invalidTypes.insert(hsioTXHwType);
    int hsioRXHwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("HSIO_TX");
    invalidTypes.insert(hsioRXHwType);

    const utl_HWAttr  patHwAttrs = patIpins.GetHWTypes();
    if (patHwAttrs.Contains(hsi1xTXHwType) || patHwAttrs.Contains(hsi1xRXHwType) || patHwAttrs.Contains(hsioTXHwType) || patHwAttrs.Contains(hsioRXHwType)) {
        
        // invalid serdes type pin found, the serdes pins can only be from a HSI2X instrument.
        pinsValid = false;
        
	char buff[1024];
        sprintf(buff, "Unable to Load pattern \"%s\". The HSI digital type only supports pins which are digital capable. The following pins in the PinList are not digital capable: \n", 
                (const char*)m_patLV.GetName());
	std::string eBuff(buff);
        
        int pinIndex = 0;
        for ( utl_IPinMLIter pinItr = patIpins.Begin(NO_SITES); !pinItr.End(); pinItr++ ) {
            const utl_PinSRec& pinRec = (*pinItr);
            if (invalidTypes.find(pinRec.GetHardwareType()) != invalidTypes.end()) {
		if (pinIndex != 0) {
		    eBuff.append( ", ");
		}
		eBuff.append( pinItr->GetPinName());
                pinIndex++;
	    }
	}
        
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, eBuff.c_str());
        
    }

    return pinsValid;
}


//-------------------------------------------------------------------------------------------------------
// Called from HSI_Pattern::Load for each slice of the pattern.
//-------------------------------------------------------------------------------------------------------
bool HSI_PatternLV::AddPatternToSequence(StringS seqName, bool firstSeqEntry, bool lastSeqEntry)
{
    if (m_validData == false)
        return false;

    m_timeLoadVecData = 0.0;
    m_timeLoadOpCodes = 0.0;
    utl_HWAttr hwType = GetHSI2XDigitalFilter();

    char errMsg[ERR_MESSAGE_LEN];
    bool status = true;
    bool completeLoad = true;
    if ( m_loaderStatus & HSI_InitialLoad )
        completeLoad = true;
    else
        completeLoad = false;

    HSI_Pattern* hsi2xpat = GetParent();
    if (hsi2xpat == NULL) return false;
    if (hsi2xpat->TranslationFailed()) return false;

    if (ValidatePins() == false)
        return false;

    UTLPatternSupport utlPat = m_patLV.GetParent();
    UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();



    bool forceReload = (utlPat.GetPatternStatus() && UTL_PAT_FORCE_RELOAD);
    bool patternStale = (m_loaderStatus & HSI_StaleVectors);
        
    // possbile global mapping change, check to see if a reload is required
    if (forceReload == false && patternStale == false && ((m_loaderStatus & HSI_NeedsDataLoad) == 0)) {
        return true;
    }
 
    SitesContext sitesContext(LOADED_SITES_TYPE);
   
    UTLInstrVarCacheObj enableInstrVarCache(&m_patLV);
    UTLSrcPatVarCacheObj enableSrcVarCache(&utlSrcPat);
    
    Cosmos::CpuTickTime startVectorTime;
    
    if ( m_debugPrint || m_printAddrOnly ) {
        std::cout << "Loading pattern " << utlSrcPat.GetName() << std::endl;
    }
    
    std::vector<int> validPins;      // sig index yields pgid for patternPins - built during filtering
    int largestPgid = 0;
    int numBlocks =  blockData.size();
    
    UTL::PinML nPins;
    SetupPins(utlSrcPat, validPins, largestPgid, nPins);
    if ( validPins.size() == 0 ) {
        // no pins to load for this digital type
        ResetLoaderStatus(HSI_InitialLoad);
        return 1;
    }


    int blockVectorCount = utlPat.GetVectorBlockSize();
    int compressedDataSize = 0;
    bool loadCompressedData = false;
    
    int currentBlock = 0;
    int sigIdx;
    
    
    unsigned int signalCount = validPins.size();
    
    // this is the list of pins that was written to the pattern file. The pins are written in the pin index order
    // to access the data use the index into this array. Note: this list can be different than ValidPins because
    // it contains all pattern pins, validPins does not have NULL Pins and does not have N pins.
    std::vector<int> patPinList = m_patLV.GetPinList();


    int numWords = ((m_patternSize+31)/32);
    UTL::UnsignedS2D digPinData(validPins.size(), numWords, 0);
    UTL::PinML patPinML = m_patLV.GetPins();
    patPinML -= nPins;


    utl_IPinML iPins= UTL_GetInternalPinML(patPinML);

    unsigned int* stptr = NULL;
    unsigned int* spptr = NULL;
    bool loadingData = false;

    if (m_loaderStatus & HSI_NeedsDataLoad) {
        loadingData = true;
        // Get the pointers to the S2D result 
        digPinData.GetPointers(stptr, spptr);

        
        for ( int currentBlock = 0; currentBlock < numBlocks; currentBlock++ ) {
            bool force_seek = true;
            if ( m_debugPrint || m_printAddrOnly )
                std::cout << "Loading parallel pattern = " << m_patLVId << " block(" << currentBlock << std::endl;
            
            bool loadBlock = true;
            int numVecs = blockData[currentBlock].size;
            int blockOffset = blockData[currentBlock].offset;

            if ( loadBlock && (signalCount > 0) ) {
                //                const char *pinName = NULL;
                int sigIdx = 0;
                for ( int pinIndex = 0; pinIndex < patPinList.size(); pinIndex++ ) {
                    // read all the data and filter it later on if we want to skip any
                    int bufferSize = blockVectorCount;
                    int pgid = validPins[sigIdx];
                    if (patPinList[pinIndex] != validPins[sigIdx]) {
                        // skip this pin it is not part of the pins to load
                        force_seek = true;
                        continue;
                    }
                    
                    
                    //                    pinName = utlSrcPat.GetPinName(pgid);
                    
                    
                    //=========== Read pin data - the vertical stripes of vector data ============//
                    // if compressed data is returned, numDataBytes represents compressed data size
                    int numDataBytes = m_patLV.GetTSBlockData(currentBlock, (int)HSI_WS_PIN_DATA + pinIndex, (void*)(&stptr[numWords*sigIdx + blockOffset]), bufferSize*sizeof(int), loadCompressedData, completeLoad, force_seek);
                    //                    force_seek = false;
                    
                    if ( numDataBytes == -1 ) {
                        sprintf(errMsg, "Problems encountered in \"LoadSlice\" where there may be an invalid block number, invalid pin, or the buffer may be too small.");
                        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                        return false;
                    }
                    
                    
                    sigIdx++;
                } // end of looping each pin

            }
            
            if ((Core::TesterBus::TesterItf::isSimMode() == true) && (currentBlock >= 2) && (!(m_debugPrint))) {
                // Under simulator excersize the block loading code / logic for couple of blocks only
                break; // out of for ( int currentBlock = 0; ...) loop
            }
            
        } // end of loop each data block


        
        
	ResetLoaderStatus(HSI_NeedsDataLoad);
    }


    UTL_PROPERTY_MANAGER *SerdesPMan = HSI_BurstLoader::GetSerderPropertyManager();
     

    bool kap = (utlSrcPat.GetPatternType().GetPatternContent() == UTL_KAP_PAT) ? true : false;
        
    int numSubPats = subPatData.size();
    StringS patName = StringS(GetName().c_str());
    if (numSubPats == 1) {
        UTL::UnsignedM2D digPinDataM(validPins.size(), numWords);
        for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
            digPinDataM[*si] = digPinData;
        }

        for (int index =0; index < numSubPats; index++) {
            UTL_SERDES_SEQUENCER_CNTRL_STRUCT st(UTL_SERDES_SEQUENCE_DIG_ADD_PATTERN_TASK, seqName, patName, iPins, digPinDataM, 1, index, firstSeqEntry, lastSeqEntry && (index == numSubPats-1) , kap);
            SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, st);
        }
    }
    else {
        for (int subPatIndex =0; subPatIndex < numSubPats; subPatIndex++) {
            HSISubPatType subPat = subPatData[subPatIndex];
            
            UTL::UnsignedS2D subPatPinData(validPins.size(), subPat.numWords, 0);
            if (loadingData == true) {
                unsigned int* subPatDataPtr = NULL;
                unsigned int* subPatDataEndPtr = NULL;
                // Get the pointers to the S2D subPat data 
                subPatPinData.GetPointers(subPatDataPtr, subPatDataEndPtr);

                // copy the data from the digPinData for the subPat into the subPatPinData for each pin
                for ( int pinIndex = 0; pinIndex < validPins.size(); pinIndex++ ) {
                    // copy data from the digPinData into subPatPinData for the subPat
                    for (int wordOffset = 0; wordOffset < subPat.numWords; wordOffset++) {
                        subPatDataPtr[subPat.numWords*pinIndex + wordOffset] = stptr[numWords*pinIndex + subPat.startWord+wordOffset];
                    }
                }
            }
                
            UTL::UnsignedM2D subPatDataM(validPins.size(), subPat.numWords);
            for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
                subPatDataM[*si] = subPatPinData;
            }
            
            UTL_SERDES_SEQUENCER_CNTRL_STRUCT st(UTL_SERDES_SEQUENCE_DIG_ADD_PATTERN_TASK, seqName, patName, iPins, subPatDataM, subPat.rptValue, subPatIndex, (firstSeqEntry && subPatIndex == 0), lastSeqEntry && (subPatIndex == numSubPats-1), kap);
            SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, st);
        }
    }


    return status;
}


void HSI_PatternLV::DebugDump(FILE* file, int indent)
{
    fprintf (file, "%s**** DebugDump of HSI_PatternLV, PatternLVID = %d **** \n", EV_NS(ev_Indent(indent)), m_patLVId);

    fprintf(file, "%sPId = %d \n",  EV_NS(ev_Indent(indent)), m_PId);
    fprintf(file, "%sLoader Status = 0x%x \n",  EV_NS(ev_Indent(indent)), m_loaderStatus);
    fprintf(file, "%sDMA used = %d\n",  EV_NS(ev_Indent(indent)), m_dmaUsed ? 1 : 0);
    fprintf(file, "%sData Ratio = %d \n",  EV_NS(ev_Indent(indent)), m_dataRatio);
    fprintf(file, "%sPattern Size = %d \n",  EV_NS(ev_Indent(indent)), m_patternSize);

    m_globalData.DebugDump(file, indent);

    
    fprintf (file, "\n");
    fprintf (file, "**** End HSI_PatternLV Dump ****\n");
    fprintf (file, "\n");
}



bool HSI_PatternLV::IsKapPattern() const
{
    UTLPatternType patType = m_patLV.GetPatternType();
    return (patType.GetPatternContent() == UTL_KAP_PAT) ? true : false;
}

//-------------------------------------------------------------------------------------------------------
// Returns the Parent object of this PatternLV.
//-------------------------------------------------------------------------------------------------------
HSI_Pattern* HSI_PatternLV::
GetParent()
{
    HSI_Pattern* HSI2XPat = NULL;
    UTLPatternSupport utlPat = m_patLV.GetParent();
    HSI2XPat = HSI_PatternManager::Instance()->GetPattern(utlPat.GetID());
    return HSI2XPat;
}



//-----------------------------------------------------------------------------
// update the loop count in hardware
//-----------------------------------------------------------------------------
void HSI_PatternLV::
UpdateLoopCount(UTLDigitalSlice slice,
		unsigned int vecAddr, 
		const std::vector<unsigned int>& siteValues)


{

#if MAKE_HSI_DIGITAL
    std::map<unsigned int, HSI_ModLoopData>::iterator loopData = m_globalData.m_loopStartMap.find(vecAddr);
    
    if ( loopData == m_globalData.m_loopStartMap.end() )
        return;
    
    Core::Resource patRsrcs = Core::ResourceManager::Reference().getNullResource();
    
    UTL::PinML patPinML = m_patLV.GetPins();
    // Filtering NULL pins and HW types out now.
    
    utl_IPinML iPins= UTL_GetInternalPinML(patPinML);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetHSI2XDigitalFilter());
    patRsrcs = iPins.GetFilteredTesterBusResource();
    
    unsigned int loopStart = loopData->first;
    unsigned int loopEnd = loopData->second.endLoopOffset;
    unsigned int condition = loopData->second.condition;
    
    if (siteValues.size() == 1) {
	// single value is written to all segments

	UTLPatternSupport utlPat = m_patLV.GetParent();
	bool perSiteExecution = (utlPat.GetPatternStatus() & UTL_PAT_PER_SITE_EXECUTE);

	int value = siteValues[0];
	HSI_ucVld modiVld(MODI_STRM_KW, startAddr, patRsrcs);
	if (value > 1) {
	    value -= 2;
	    unsigned int lowerCntBits = value & 0x000fffff;
	    unsigned int upperCntBits = value >> 20;
	    
	}
	else {
	    unsigned int newStartLoopInstr = (Inc << HSI_STGPAT::OPCODE_SHIFT_BIT);
	    unsigned int newEndLoopInstr = (Inc << HSI_STGPAT::OPCODE_SHIFT_BIT);

	    modiVld.addData(startAddr+loopStart, 0x0, 0, HSI_STGPAT::OPCODE_MASK | HSI_STGPAT::OPERAND_MASK, newStartLoopInstr);  // update operand field
	    modiVld.addData(startAddr+loopEnd, 0x0, 0, HSI_STGPAT::OPCODE_MASK | HSI_STGPAT::OPERAND_MASK, newEndLoopInstr);    // update operand field
	}
	
	// Write the MODI to the hardware
	modiVld.endData();

        LTXC::Core::SiteHelper siteHelper;
	if (perSiteExecution == false)
	    siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
	modiVld.load();
    }
    else {

	std::map <unsigned int, int> segidToValue;
	// writing differnt value per site, verify all sites on a segment have the same value, also create a lookup
	// between segment and value, and segment and RPTIndex
	bool status = CreateSegIdToValueLookup(slice, siteValues, segidToValue, "ModifyLoopCounter");
	if (status == false) return;
    
	if (segidToValue.empty())
	    // noting to load
	    return;
    
	// load the per segment values
	for (Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr) {
	    
	    // set channels to operate upon for this segment
	    Core::Resource rsrc(segItr.getFirstResourceItem());
	    
	    unsigned int segId = (*segItr).getRegisterBus().getUid();
	    HSI_ucVld modiVld(MODI_STRM_KW, startAddr, rsrc);
	    int value = segidToValue[segId];
	    if (value > 1) {
		value -= 2;
		unsigned int lowerCntBits = value & 0x000fffff;
		unsigned int upperCntBits = value >> 20;
		
		unsigned int newStartLoopInstr = ((FrameLoopStart << HSI_STGPAT::OPCODE_SHIFT_BIT) | lowerCntBits);
		unsigned int newEndLoopInstr = ((condition << HSI_STGPAT::COND_SHIFT_BIT) | (CondLoopEnd << HSI_STGPAT::OPCODE_SHIFT_BIT) | upperCntBits);
		
		modiVld.addData(startAddr+loopStart, 0x0, 0, HSI_STGPAT::OPCODE_MASK | HSI_STGPAT::OPERAND_MASK, newStartLoopInstr);  // update operand field
		modiVld.addData(startAddr+loopEnd, 0x0, 0, HSI_STGPAT::OPCODE_MASK | HSI_STGPAT::OPERAND_MASK | HSI_STGPAT::COND_MASK, newEndLoopInstr);    // update operand field

	    }
	    else {
		unsigned int newStartLoopInstr = (Inc << HSI_STGPAT::OPCODE_SHIFT_BIT);
		unsigned int newEndLoopInstr = (Inc << HSI_STGPAT::OPCODE_SHIFT_BIT);
		
		modiVld.addData(startAddr+loopStart, 0x0, 0, HSI_STGPAT::OPCODE_MASK | HSI_STGPAT::OPERAND_MASK, newStartLoopInstr);  // update operand field
		modiVld.addData(startAddr+loopEnd, 0x0, 0, HSI_STGPAT::OPCODE_MASK | HSI_STGPAT::OPERAND_MASK, newEndLoopInstr);    // update operand field
	    }

	    // Write the MODI to the hardware
	    modiVld.endData();
	    modiVld.load();
	}
    }
#endif // MAKE_HSI_DIGITAL
}




using namespace LTXC;




HSI_PatternLV* HSI_PatternLV::
 GetPatternLV(std::string patName, UTLDigitalSlice digSlice)
{
    HSI_PatternLV* hsi2xPatLV = NULL;
    UTL::Pattern pat(patName.c_str());    
    int patid = pat.GetIdentifier(); 
    UTLPatternSupport utlpat(patid);
    if (utlpat.Valid()) {
	unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("HSI"); 
	UTLPatternType patType(HSI_PAT, digital_typeid, digSlice.GetDataRatio()); 
	UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, patType); 
	if (utlpatlv.Valid()) {
	    HSI_PatternLVManager *hsi2xPatLVMgr = HSI_PatternLVManager::Instance(); 
	    hsi2xPatLV = hsi2xPatLVMgr->GetPatternLV(utlpatlv); 
	}
    }
    return hsi2xPatLV;
}





void HSI_PatternLV::
ClearPatternMemory()
{
    UTL_PROPERTY_MANAGER *SerdesPMan = HSI_BurstLoader::GetSerderPropertyManager();
    HSIPatternAllocator *PA = HSIPatternAllocator::Instance();
    HSIPatObjectData& patInfo = PA->GetPatternInfo(m_PId);

    int numSubPats = GetNumSubPats();
    for (int subPatNum = 0; subPatNum < numSubPats; subPatNum++) {
        std::stringstream patNameStr;
        std::string patName;
        patNameStr << GetName() << "." << subPatNum;
        patNameStr >> patName;
    
        if (subPatNum < patInfo.subPatUsage.size()) {
            SlotUsage& subPatSlotUsage = patInfo.subPatUsage[subPatNum];
            
            StringS patternName(patName.c_str());
            UTL_SERDES_SEQUENCER_CNTRL_STRUCT st(UTL_SERDES_SEQUENCE_DIG_DELETE_PAT_TASK, patternName, &subPatSlotUsage, false);
            SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, st);
        }
    }
    PA->ClearSlotsUsed(m_PId);
     
}


//-------------------------------------------------------------------------------------------------------
// returns a pointer to the ResolvedSyncRefs array. This array maps GlobalSyncRefIds
// to physical ids. It is filled in by a call from the GlobalSyncRefResolver. This method
// is currently only used for VLSI Patterns, if it is called with an MSDI pattern NULL
// will be returned. FIXME update comments


#endif // !defined(STAND_ALONE)


void HSI_PatternLV::InitTranslation()
{
    if (m_genericToHSI2XXref != NULL)
        delete m_genericToHSI2XXref;
    m_genericToHSI2XXref = new TSPatternAddrXref(false);
}




// ***************************************************************************************
//     HSI_PatternLVManager class
// ***************************************************************************************

HSI_PatternLVManager* HSI_PatternLVManager::m_pInstance = 0;    // static singleton pointer


// TODO: Fix this
#define MAX_SLOTS 100

HSI_PatternLVManager::HSI_PatternLVManager() 
{
}

HSI_PatternLVManager::~HSI_PatternLVManager()
{
    m_pInstance = NULL;

#if defined(STAND_ALONE)
    std::vector<HSI_PatternLV*>::iterator piter;
    for (piter = m_patlvidArray.begin(); piter != m_patlvidArray.end(); piter++) {
	HSI_PatternLV* patlv = *piter;
	delete patlv;
    }
#endif // defined(STAND_ALONE)
	     
}

HSI_PatternLVManager * HSI_PatternLVManager::Instance()
{
    if ( m_pInstance == NULL ) {
        m_pInstance = new HSI_PatternLVManager();
    }
    return m_pInstance;
}

// ge pointer to HSI_PatternLV instance indexed by PatternLVID, or create one if missing
HSI_PatternLV * HSI_PatternLVManager::GetPatternLV(const UTLInstrPatVarSupport& instVar)
{
    int plvid = instVar.GetID();
    if ( plvid < 0 )
        return NULL;

    // if plvid is beyond the array bounds, resize the array
    if ( plvid >= m_patlvidArray.size() )
        m_patlvidArray.resize(plvid + 1);

    // if needed, create an instance of HSI_PatternLV
    if (m_patlvidArray[plvid] == NULL) 
	{
	    UTLInstrPatVarSupport PatLV(plvid);
	    HSI_PatternLV* patlv = new HSI_PatternLV(plvid);
#if !defined(STAND_ALONE)
            if (patlv->GetPatternSize() == 0) {
                // pattern did not finish constructor 
                delete patlv;
                return NULL;
            }
	    UTLSrcPatVarSupport srcPatlv = PatLV.GetSourcePatLV();
	    utl_IPinML iPins  = UTL_GetInternalPinML(srcPatlv.GetPins());
	    utl_HWAttr hwType = GetHSI2XDigitalFilter();
	    iPins.SetFilter(hwType);
	    utl_IPinMLIter pinItr = iPins.Begin();
	    if (!pinItr.End()) 
		m_patlvidArray[plvid] = patlv;
	    else {
		delete patlv;
		patlv = NULL;
	    }
#else
	    m_patlvidArray[plvid] = patlv;
#endif 
	    if (patlv != NULL) {
		UTLPatternType patType = instVar.GetPatternType();
		int dataRatio = patType.GetDataRatio();
		patlv->SetDataRatio(dataRatio);
	    }
	}

    return m_patlvidArray[plvid];
}


// Returns the HSI_PatternLV object for the patlvid, if one
// does not exist it is created even if there are no HSI2X filtered
// pins (the tester contains HSI2X baoards to the HSI2X Translation).
HSI_PatternLV * HSI_PatternLVManager::
GetPatternLVForTranslation(const UTLInstrPatVarSupport& instVar)
{
    int plvid = instVar.GetID();
    if ( plvid < 0 )
        return NULL;

    // if plvid is beyond the array bounds, resize the array
    if ( plvid >= m_patlvidArray.size() )
        m_patlvidArray.resize(plvid + 1);

    // if needed, create an instance of HSI_PatternLV
    if (m_patlvidArray[plvid] == NULL) 
	{
	    UTLInstrPatVarSupport PatLV(plvid);
	    HSI_PatternLV* patlv = new HSI_PatternLV(plvid);
	    m_patlvidArray[plvid] = patlv;

	    UTLPatternType patType = instVar.GetPatternType();
	    int dataRatio = patType.GetDataRatio();
	    patlv->SetDataRatio(dataRatio);
	}

    return m_patlvidArray[plvid];
}


// get PatternLV object for the specified pid
HSI_PatternLV* HSI_PatternLVManager::
GetPatternLV(int pid)
{
    HSI_PatternLV* pat=NULL;
    if (pid < m_PidArray.size())
        pat = m_PidArray[pid];
    return pat;
}

// update the m_PidArray lookup to add this patternlv
void HSI_PatternLVManager::
SetPid(int pid, HSI_PatternLV* patlv)
{
    if (pid >= m_PidArray.size())
        m_PidArray.resize(pid+1);
    m_PidArray[pid]= patlv;
}



// sbadalya 157757 05-26-2015
// remove the patternlv object from the manager and destruct
// the HSI_PatternLV object.
void HSI_PatternLVManager::
DeletePatternLV(unsigned int patlvid)
{
    if (patlvid >= 0 && patlvid < m_patlvidArray.size()) {
        HSI_PatternLV* patlv = m_patlvidArray[patlvid];
        if (patlv != NULL) {
            int pid = patlv->GetPId();
            if (pid < m_PidArray.size())
                m_PidArray[pid] = NULL;
            
            delete patlv;
            m_patlvidArray[patlvid] = NULL;
        }
    }
}



