
#if !defined(STAND_ALONE)
    #include "GX_BurstLoader.h"
    #include "GX_PatternExec.h"
    #include "XDB/Phoenix/derived/registers/PHX_GX1.h"
    #include "GX_CRCCalc.h"
    #include "testerbus/resource/SiteHelper.h"

    #include "testerbus/manager/InstrumentTable.h"
    #include "instrument_generic/generic/Instrument.h"

    #include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

    #include <ltxzip_obj.hxx>

//    #define DMA_ENABLE                          1
//    #define SCAN_LOAD_CHAN_OFFSET_MEM_DEBUG         1

#endif

#include "TS_PatternSupport.h"
#include "GX_Pattern.h"
#include <vector>

#include "config/phx_gx1/GX1Globals.h"
#include <iomanip>
#include <cmath>
#include <bitset>
#include <algorithm>


// #define DEBUG_MISMATCH_ACROSS_SLOT_AND_SEGMENT 1

#define ERR_MESSAGE_LEN                         1024
const char* ev_Indent (int indent);


GXRevNumber::
GXRevNumber():
    TSRevNumber()
    
{
    InitializeRevisionChangeData();
    InitializeSectionRevisions(GX_LAST_DATA_SECTION, GX_LAST_BLOCK_SECTION);
    UpdateReleaseSectionRevisions();

}

GXRevNumber::
~GXRevNumber()
    
{
}


void GXRevNumber::
InitializeRevisionChangeData()

{

    // Add revision change data following this, for example if revision is now 1 because GX_WS_GLOBAL_DATA changed to 
    // section revision 1, the following revChangeDefs code would be added, Each new revision will add an entry to the
    // revChangeDefs data

    /*
    TSRevChangeData changeData(1);                                                                         // new revision number is 1
    changeData.GetSectionChanges().push_back(TSsectChangeData(GX_WS_GLOBAL_DATA, TSGlobalSection, 1));     // caused by change in GX_WS_GLOBAL_DATA to changing to section revision 1
    revChangeDefs.push_back(changeData);
    */

}

void GXRevNumber::
ClearFileRevisions()
{
    filePatRevision = 0;
    fileBlockSectionRevs.clear();
    fileSectionRevs.clear();
    fileBlockSectionRevs.resize(GX_LAST_BLOCK_SECTION, 0);
    fileSectionRevs.resize(GX_LAST_DATA_SECTION, 0);
}


// Setup revision number info for unit test for writing the upf file (unit test API)
void GX_PatternLV::
SetupRevisionDataForWrite(int revNumber)
{
    std::vector<TSRevChangeData> revChangeDefs;
    std::set<int> blkSectUsed;
    std::set<int> sectUsed;
    int GX_NEW_GLOBAL_SECT = GX_LAST_DATA_SECTION;
    int GX_NEW_GLOBAL_SECT2 = GX_LAST_DATA_SECTION+1;
    int GX_NEW_GLOBAL_SECT3 = GX_LAST_DATA_SECTION+2;
    int GX_NEW_BLOCK_SECT = GX_LAST_BLOCK_SECTION;
    
    switch (revNumber) {
      case 0: {
          // simulate an write data for a rev 1 file.  The file will be rev 1 if it contains the new section.
          
          // modify rev defintions for rev 1
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);

          // set the new section used, this will make the rev for this translation be 1.
          sectUsed.insert(GX_NEW_GLOBAL_SECT);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);

          
      }
      break;

      case 1: {
          // simulate an write data for a rev 1 file.  The file will be rev 1 if it contains the new section.
          
          // modify rev defintions for rev 1
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);

          // do no set the new section used, this will make the rev for this translation be 0.
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
          
      }
      break;

      case 2: {
          // simulate an write data for a rev 2 file.  The file will be rev 2 if it contains  if it contains GX_WS_RPT_INDIRECT_DATA
          // or rev 1 if it contains the GX_NEW_GLOBAL_SECT section, or rev 0 otherwise.
          
          // modify rev defintions for rev 2
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RPT_INDIRECT_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for GX_WS_RPT_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);

          // set the new section used, this will make the rev for this translation be 1 or 2 (2 if contains rpti).
          sectUsed.insert(GX_NEW_GLOBAL_SECT);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

      case 3: {
          // simulate an write data for a rev 3 file.  The file will be 
          //   rev 3 if it contains  the GX_NEW_GLOBAL_SECT2
          //   rev 2 if it contains  the GX_WS_RPT_INDIRECT_DATA
          //   rev 1 if it contains  the GX_NEW_GLOBAL_SECT1
          
          // modify rev defintions for rev 3
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RPT_INDIRECT_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for GX_WS_RPT_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section GX_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);

          // set the new section2 used, this will make the rev for this translation be 3.
          sectUsed.insert(GX_NEW_GLOBAL_SECT2);
          sectUsed.insert(GX_NEW_GLOBAL_SECT3);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

      case 4: {
          // simulate an write data for a rev 3 file.  The file will be 
          //   rev 3 if it contains  the GX_NEW_GLOBAL_SECT2
          //   rev 2 if it contains  the GX_WS_RPT_INDIRECT_DATA
          //   rev 1 if it contains  the GX_NEW_GLOBAL_SECT1
          
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RPT_INDIRECT_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for GX_WS_RPT_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section GX_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);

          // don set the new section2 used, this will make the rev for this translation be 2 if rpti or rev 0.
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }

      break;
      case 5: {
          // simulate an write data for a rev 6 file.  The file will be 
          //   rev 3 if it contains  the GX_NEW_GLOBAL_SECT2
          //   rev 6 if it contains  the GX_WS_RPT_INDIRECT_DATA
          //   rev 1 if it contains  the GX_NEW_GLOBAL_SECT1
          //   rev 5 if it contains  the GX_WS_RET_DATA


          // define change def data for rev 6
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RPT_INDIRECT_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for GX_WS_RPT_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section GX_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section GX_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                         // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RET_DATA, TSGlobalSection, 1));        // caused by modifying section GX_WS_RET_DATAGX_NEW_GLOBAL_SECT2 to rev 1
          revChangeDefs.push_back(changeData5);
          TSRevChangeData changeData6(6);                                                                           // new revision number is 6
          changeData6.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RPT_INDIRECT_DATA, TSGlobalSection, 2)); // caused by modifying the rev for GX_WS_RPT_INDIRECT_DATA
          revChangeDefs.push_back(changeData6);

          // GXPat rev 3, GXRptIPat Rev 6, GXSubPat rev 5
          sectUsed.insert(GX_NEW_GLOBAL_SECT2);
          sectUsed.insert(GX_NEW_GLOBAL_SECT3);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
      case 6: {
          // simulate an write data for a rev 6 file.  The file will be 
          //   rev 3 if it contains  the GX_NEW_GLOBAL_SECT2
          //   rev 6 if it contains  the GX_WS_RPT_INDIRECT_DATA
          //   rev 1 if it contains  the GX_NEW_GLOBAL_SECT1
          //   rev 5 if it contains  the GX_WS_RET_DATA


          // define change def data for rev 6
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RPT_INDIRECT_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for GX_WS_RPT_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section GX_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section GX_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                         // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RET_DATA, TSGlobalSection, 1));        // caused by modifying section GX_WS_RET_DATAGX_NEW_GLOBAL_SECT2 to rev 1
          revChangeDefs.push_back(changeData5);
          TSRevChangeData changeData6(6);                                                                           // new revision number is 6
          changeData6.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RPT_INDIRECT_DATA, TSGlobalSection, 2)); // caused by modifying the rev for GX_WS_RPT_INDIRECT_DATA
          revChangeDefs.push_back(changeData6);

          // GXPat rev 4, GXRptIPat Rev 6, GXSubPat rev 5
          sectUsed.insert(GX_NEW_GLOBAL_SECT);
          blkSectUsed.insert(GX_NEW_BLOCK_SECT);
          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

    }
}


// Setup revision number info for unit test for reading the upf file (unit test API)
void GX_PatternLV::
SetupRevisionDataForRead(int revNumber)
{
    std::vector<TSRevChangeData> revChangeDefs;
    std::vector<int> releaseBlockSectionRevs;
    std::vector<int> releaseSectionRevs;
    std::set<int> blkSectUsed;
    std::set<int> sectUsed;

    int GX_NEW_GLOBAL_SECT = GX_LAST_DATA_SECTION;
    int GX_NEW_GLOBAL_SECT2 = GX_LAST_DATA_SECTION+1;
    int GX_NEW_GLOBAL_SECT3 = GX_LAST_DATA_SECTION+2;
    int GX_NEW_BLOCK_SECT = GX_LAST_BLOCK_SECTION;

    switch (revNumber) {
      case 0: {

          // define change def data for rev 4
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RPT_INDIRECT_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for GX_WS_RPT_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section GX_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section GX_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);

          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
      case 1: {
          // set the release to a release newer than the upf, Release revision is 6, reading files from 0, 1, 2, and 3

          // define change def data for rev 6
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RPT_INDIRECT_DATA, TSGlobalSection, 1)); // caused by modifying the rev for GX_WS_RPT_INDIRECT_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section GX_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section GX_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(GX_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section GX_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                         // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RET_DATA, TSGlobalSection, 1));        // caused by modifying section GX_WS_RET_DATAGX_NEW_GLOBAL_SECT2 to rev 1
          revChangeDefs.push_back(changeData5);
          TSRevChangeData changeData6(6);                                                                           // new revision number is 6
          changeData6.GetSectionChanges().push_back(TSsectChangeData(GX_WS_RPT_INDIRECT_DATA, TSGlobalSection, 2)); // caused by modifying the rev for GX_WS_RPT_INDIRECT_DATA
          revChangeDefs.push_back(changeData6);

          m_revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
    }
}

#if !defined(STAND_ALONE)
#include <fstream>
#include <iostream>
using namespace TSPatternSupportUtils;



void GX_ucVld::dumpHeader()
{
   if ( vldStream == NULL ) {
       vldStream = new std::ofstream;
       vldStream->open("vldStream.txt");
   }
   *vldStream << "block type " << std::showbase << std::hex << ( ( data[0] >> 28 ) & 0x0f) << " Start addr " << startAddr << " resource = " << patRsrc << std::endl;
}

void GX_ucVld::dumpHexWord( const unsigned int word )
{
   *vldStream << "0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') << word << std::endl;
}

void GX_ucVld::dumpCmprsdVld( unsigned char* dtaPtr, int count )
   {
       if ( vldStream == NULL ) {
           vldStream = new std::ofstream;
           vldStream->open("vldStream.txt");
       }

       // For board type 0xdcode also known as 20-bit frame header, data is stored as
       unsigned int temp = (dtaPtr[0] << 12) | (dtaPtr[1] << 4) | (dtaPtr[2] >> 4);
       *vldStream << "block type 0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') << temp << " Start addr " << std::dec << startAddr
               << " resource = " << patRsrc << std::endl;

       if ( count ) {
           int where = 0;
           temp = 0;
           while (where < count) {
               for (int ii = 0; ii < sizeof( unsigned int); ++ii) {
                   temp <<= 8;
                   temp |= dtaPtr[where];
                   ++where;
               }
               dumpHexWord( temp );
               temp = 0;
           }
       }
   }

void GX_ucVld::dumpVldBlock()
   {
       int count = dptr - &data[0];
       if ( count ) {
           dumpHeader();
           for ( int ii = 0; ii <= count; ii++ ) {
               dumpHexWord( data[ii] );
           }
       }
   }

// For DEBUG purposes only

// There are 4 scan lcellids for each scan uncompressed int16_t.
//    bbbbbbbb bbbbbbbb
//     33222222 22221111
//     10987654 32109876
//    xxxxxxxx ssssssss
//    xxxxxxxx 33221100
void GX_ucVld::dumpUnCompVld(short* dtaPtr, int pgid, int sigIdx, const char* name, UTLSrcPatVarSupport &utlSrcPat, int namespaceId, UTLDigitalSlice slice, bool isScan)
{
    int count = dtaPtr[0];
    if ( vldStream == NULL ) {
        vldStream = new std::ofstream;
        vldStream->open("vldStream.txt");
    }
    int numVecCount = isScan ? (count * GX_STGPAT::NUM_SCAN_VEC_PER_VEC_DATA) : count;
    *vldStream << "block type = uncompressed " << " Start addr " << std::dec << startAddr << "   Num of vectors = " << std::dec << numVecCount << std::endl;
    *vldStream << "SigName = " << name << " pgid = " << std::dec << pgid << " sigIdx = " << std::dec << sigIdx << std::endl;
    if ( count ) {
        GX::ResAllocatorManager *pResAllocMgr = GX::ResAllocatorManager::instance();
        GX::ResAllocator *pResAlloc = pResAllocMgr->GetResourceAllocator(namespaceId);
        GX::ResAllocatorSlice *pResAllocSlice = pResAlloc->GetSlice(slice);

        std::vector<int> vPatData = pResAllocSlice->GetPatternData(pgid); // indexed by GCellId

        std::vector<unsigned char > dataLookup;    // indexed by GCellId
        dataLookup.reserve(vPatData.size());

        for ( unsigned int i = 0; i < vPatData.size(); i++ ) {
            int dataVal = vPatData[i];
            dataLookup.push_back((unsigned char)dataVal);
        }

        std::vector <unsigned int> ltog = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
        int ltog_size = ltog.size();
        short temp = 0;
        unsigned int numWords = ((count+GX_STGPAT::UNCOMP_NUM_PAR_VEC_PER_WORD-1)/GX_STGPAT::UNCOMP_NUM_PAR_VEC_PER_WORD);
        if ( isScan )
            numWords = GX_STGPAT::UNCOMP_SCAN_TO_PAR_BIT_RATIO * numWords;
        std:: vector<int> dataWord(numWords, 0);
        unsigned int gcellid;
        int table_entries = GX_STGPAT::GWID_DAT_ENUM::PAR_MAX_GWID/GX_STGPAT::WORD_SIZE;
        int data_val = 0;
        for ( int ii = 2; ii < (count+2) ; ii++ ) {
            int numUncompDataPerWord = isScan ? GX_STGPAT::NUM_SCAN_VEC_PER_VEC_DATA : GX_STGPAT::STGPAT_CH_SLICE_SODIMM_ENUM::PAR_NUM_VEC_PER_CH_SLICE;
            int wrd = ( (ii - 2) / numUncompDataPerWord );
            int numBitPerVec = isScan? (GX_STGPAT::GWID_DAT_ENUM::NUM_BIT_SCAN_PER_GWID_PER_VEC * numUncompDataPerWord): GX_STGPAT::GWID_DAT_ENUM::NUM_BIT_PER_GWID_PER_VEC;
            int bit = (((ii - 2) % numUncompDataPerWord)) * numBitPerVec;

            temp = dtaPtr[ii];
            if ( isScan ) {    // each data contains 4 scan vector data
                data_val = temp;
            } else {
                if ( temp < ltog_size ) {
                    gcellid = ltog[temp];
                    UTLGCellSupport gcellIdIndex = UTLGCellSupport(gcellid);
                    data_val = dataLookup[gcellIdIndex.GetCellId()] & GX_STGPAT::STGPAT_DATA_MASK_ENUM::PAR_DATA_MASK;
                }
            }
            dataWord[wrd] |= data_val << bit;
        }

        for ( int ii = 0; ii < numWords; ++ii ) {
            *vldStream << " 0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') << dataWord[ii];
        }
        *vldStream << std::endl;
    }
}

GX_ucVld::GX_ucVld(GX_STGPAT::VLD_STREAM_KEYWORD type, unsigned int phyAddr, LTXC::Core::Resource rsrc) :
        header( type ),
        footer( GX_STGPAT::END_STRM_KW << GX_STGPAT::VLD_STREAM_UNCOMPRESSED_PV_ENUM::PAR_SHIFT ),
        startAddr( phyAddr ),
        totalCount( 0 ),
        patRsrc(rsrc)
{
    GX_CRCCalc::initCRC(crc32);
    dptr = data;
    dmaUsed = true;
}

GX_ucVld::~GX_ucVld()
{
}

void GX_ucVld::addData( unsigned int inData )
{
    if ( ( dptr >= &data[GX_STGPAT::OPC_LOAD_ENUM::NUM_WORD_OPC_DATA_BUF-4]) ) {
        endData();
        load();
        totalCount = 0;
        dptr = data;
        GX_CRCCalc::initCRC(crc32);
    }
    *(++dptr) = inData;
    totalCount++;
}

void GX_ucVld::addData( unsigned int modAddr, unsigned int writeLsbMask, unsigned int modLsbValue, unsigned int writeMsbMask, unsigned int modMsbValue )
{
    if ( (dptr >= &data[GX_STGPAT::OPC_LOAD_ENUM::NUM_WORD_MODI_OPC_DATA_BUF-4]) ) {
        endData();
        load();
        totalCount = 0;
        dptr = data;
        GX_CRCCalc::initCRC(crc32);
    }

    *(++dptr) = modAddr;
    *(++dptr) = writeLsbMask;
    *(++dptr) = writeMsbMask;
    *(++dptr) = modLsbValue;
    *(++dptr) = modMsbValue;
    totalCount++;
}

#define  CRC_IEEE 0
#define  CRC_POSIX 1
#define  CRC_PCIEX 0
#define  CRC_CRC16 0

void GX_ucVld::endData()
{
    if ( header == GX_STGPAT::OPC_STRM_KW )
        totalCount = (totalCount / 2 - 1) & GX_STGPAT::VLD_STREAM_VEC_LEN;
    else
        totalCount = (totalCount - 1) & GX_STGPAT::VLD_STREAM_VEC_LEN;
    data[0] = totalCount | (header << GX_STGPAT::VLD_STREAM_UNCOMPRESSED_PV_ENUM::PAR_SHIFT);
    *(++dptr) = footer;
    unsigned int count = (dptr - data) + 1;
#if CRC_PCIEX
    CRCCalc::calcCRC32_pciex(crc32, (unsigned char *)data, (count * sizeof(unsigned int)));
    CRCCalc::finilizeCRC32(crc32);
#elif CRC_IEEE
    CRCCalc::CalcCRC32IEEE(crc32, (unsigned char *)data, (count * sizeof(unsigned int)));
    CRCCalc::FinilizeCRC32(crc32);
#elif CRC_POSIX
    GX_CRCCalc::calcCRC32_posix(crc32, (unsigned char *)data, (count * sizeof(unsigned int)));
//   CRCCalc::finilizeCRC32(crc32);
#elif CRC_CRC16
    CRCCalc::calcCRC16_pciex(crc32, (unsigned char *)data, (count * sizeof(unsigned int)));
    CRCCalc::finilizeCRC32(crc32);
#endif
    *(++dptr) = crc32;
}

int GX_ucVld::load()
{
    GX_PatMemHwAccess pMemAcc;

    if ( GX_PatternLV::m_debugDumpVld )
        dumpVldBlock();

    int count = dptr - &data[0];
    if ( count ) {
        GX_PatternLVManager* lvManager = GX_PatternLVManager::Instance();
        GX_PatternLV::callbackVldTest(data, count+1);

	LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	LTXC::Core::Register &reg(hwc.getRegister());
        for (LTXC::Core::SegmentRsrcIter segItr(patRsrc); !segItr.atEnd(); ++segItr) {

            LTXC::Core::Resource rsrc(segItr.getFirstResourceItem());

            int slot = rsrc.getSlotId();
            int site = rsrc.getSiteId();


            if ( ((header != GX_STGPAT::OPC_STRM_KW) && (header != GX_STGPAT::IOS_STRM_KW) ) || ((slot != -1) && lvManager->IsSegmentToBeLoaded(slot) ) ) {
                if ( GX_PatternLV::m_debugDumpVld )
                    *vldStream << "Loading slot " << std::dec << slot << " site " << site << " segment " << segItr.getRsrcId().getName() << " type " << header << " data" << std::endl;

                // loop to recover from dma interrupt
                long long TryLimit = 3;
                for (int tryCount(TryLimit); tryCount > 0; ) {
                    try {
                        
                        reg.setResource(rsrc);
                        if ( header != GX_STGPAT::MODI_STRM_KW )  // FIXME how to recover DmaInterupt if not setting start address.
                    pMemAcc.setVecAddr(reg, startAddr);

                pMemAcc.loadStreamToPatMemory(reg, data[0], count+1, dmaUsed);
                        
                        tryCount = 0; // Good dma, terminate try loop.
                    }
                    catch (LTXC::Cosmos::DmaInterrupt &err) {
                        if (--tryCount <= 0) {
                            err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                            throw err;
                        }
                    }
                    LTXC::Cosmos::BaseException::clearException();
                }
            } else {
                *vldStream << "Skipping slot " << slot << " site " << site << " type " << header << "data" << std::endl;
            }
        }

	// put this in a seperate loop to give loadStreamToPatMemory() some extra time before we wait on it */
	for (LTXC::Core::SegmentRsrcIter segItr(patRsrc); !segItr.atEnd(); ++segItr) {
            LTXC::Core::Resource rsrc(segItr.getFirstResourceItem());
	    reg.setResource(rsrc);
	    pMemAcc.completeLoadStreamToPatMemory(reg);
	}
    }
    return true;
}

std::ofstream * GX_ucVld::vldStream = NULL;

#endif // STAND_ALONE


//#define DEBUG_GX_PATTERNLV    1
//#define DEBUG_GX_SYNC_REF     1

void (*GX_PatternLV::testPort)(unsigned int *, unsigned int) = 0;

using namespace LTXC;
using namespace GX_OPCODE;
using namespace PVPG_VECTOR_CACHE;
using namespace GX_STGPAT;
using namespace Cosmos;

using namespace LTXC::PHX_GX1;

#if !defined(STAND_ALONE)
using namespace GX;

utl_HWAttr &GetGXDigitalFilter()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}
#endif

/*****************************************************************************/
GX_RPTiUsage::GX_RPTiUsage()
{
}

GX_RPTiUsage::GX_RPTiUsage(std::map<unsigned int, std::vector<GX_RPTiVecInfo> > rptiTable, std::vector<unsigned int> rptiTableOrderMap)
{
    m_rptILocations.clear();
    m_repeats.clear();

    for ( int rptIIndex = 0; rptIIndex < rptiTableOrderMap.size(); rptIIndex++ ) {
        unsigned int  rptValue = rptiTableOrderMap[rptIIndex];
        std::map<unsigned int, std::vector<GX_RPTiVecInfo> >::iterator rptIIterator = rptiTable.find(rptValue);

        std::vector<GX_RPTiVecInfo> locs = rptIIterator->second;
        m_rptILocations.insert(std::make_pair(rptIIterator->first, locs));
        m_repeats.push_back(rptValue);
    }
}

GX_RPTiUsage::~GX_RPTiUsage()
{
    m_rptILocations.clear();
    m_repeats.clear();
}

const std::map<unsigned int, std::vector<GX_RPTiVecInfo> > &GX_RPTiUsage::GetRPTiUsage() const
{
    return m_rptILocations;
}

const std::vector<unsigned int> &GX_RPTiUsage::GetRPTiUsageRepeats() const
{
    return m_repeats;
}

// return byte size of serialized data
unsigned int GX_RPTiUsage::GetRPTiUsageDataSizeInByte()
{
    std::vector<unsigned int> outData;
    Serialize(outData);
    return outData.size() * sizeof(unsigned int);
}

void GX_RPTiUsage::ClearRPTiUsage()
{
    m_rptILocations.clear();
    m_repeats.clear();
}

//#ifdef DEBUG_GX_PATTERNLV
unsigned int GX_RPTiUsage::GetNumOfRPTiUsage()
{
    return m_rptILocations.size();
}
//#endif

//  Used both for only new entries.
//  The map key is the rptValue and the mapped value is a vector containing all the locations
//  where the rptValue has been found.  The entryIndex is the size of the map which
//  is limited to 1k by hardware.
bool GX_RPTiUsage::AddRptIEntry(unsigned int rptValue, int vectorOffset, unsigned int *entryIndex)
{
    bool status = true;
    *entryIndex = MAX_RPTi_RAM_SIZE;  // sentinal value -it should never be bigger than 1023
    std::map<unsigned int, std::vector<GX_RPTiVecInfo> >::iterator rptIIterator;

    // now try and find the repeat value in the map
    rptIIterator = m_rptILocations.find(rptValue);
    if ( rptIIterator != m_rptILocations.end() ) {
        // We found the rptValue so now add the location if necessary
        std::vector<GX_RPTiVecInfo> & locations = rptIIterator->second;

        bool skipVecLocSet = false;
        for ( int i = 0; i < locations.size(); i++ ) {
            if ( locations[i].getVecLocation() == vectorOffset ) {
#if !defined(STAND_ALONE)
		if (locations[i].getVecUsage() == 0) {
		    int numActiveSites = GX_PatternLV::getNumActiveSites();
		    locations[i].incVecUsage(numActiveSites);
		}
		locations[i].incVecUsage(1);
#endif
                skipVecLocSet = true;
                break;
            }
        }
        if ( !skipVecLocSet ) {
	    GX_RPTiVecInfo vecInfo(vectorOffset, 1);
            locations.push_back(vecInfo);    // add the next vector location
        }

        // Now look for the local index to use as the operand
        for ( int ii = 0; ii < m_repeats.size(); ii++ ) {
            if ( m_repeats[ii] == rptValue )  {
                *entryIndex = ii;
                break;
            }
        }
        if ( *entryIndex == MAX_RPTi_RAM_SIZE ) { //
            char buf[ERR_MESSAGE_LEN];
            sprintf(buf, "Failed to add repeat count <%d> at vector location <%d> to RPTi table\n", rptValue, vectorOffset);
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, buf);
            status = false;
        }
    }
    else {
        if ( m_rptILocations.size() == (MAX_RPTi_RAM_SIZE) ) {
            char buf[ERR_MESSAGE_LEN];
            sprintf(buf, "Exceeded maximum number of repeat counts greater then 2^20.  This occurred at vector location <%d> for value <%d>. Reduce number of large repeat values and continue.", vectorOffset, rptValue);
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, buf);
            status = false;
        } else {
            std::vector<GX_RPTiVecInfo> locations;
	    GX_RPTiVecInfo vecInfo(vectorOffset, 1);
            locations.push_back(vecInfo);
            m_rptILocations[rptValue] = locations;

            int loc = -1;
            for ( int ii = 0; ii < m_repeats.size(); ii++ ) {
                if ( m_repeats[ii] < 1 ) {  // reuse a location that has been cleared
                    loc = ii;
                    m_repeats[loc] = rptValue;
		    break;
                }
            }
            if ( loc == -1 ) {  // no empty locations found so just add it to the vector.
                m_repeats.push_back(rptValue);
                loc = m_repeats.size() - 1;
            }
            *entryIndex = loc;
        }
    }
    return status;
}

//  Remove the vector address from the mapped vector information and if the data structure
//  size goes to 0 then remove the rptValue entry in the map as well.
//  The RPTi table is limited to 1k by hardware.
bool GX_RPTiUsage::RemoveRptIEntry(unsigned int rptvalue, unsigned int vectorAddr)
{
    bool status = true;
    std::map<unsigned int, std::vector<GX_RPTiVecInfo> >::iterator rptIIterator;

    bool eraseRpt = false;
    bool eraseVecLoc = false;
    for ( rptIIterator = m_rptILocations.begin(); rptIIterator != m_rptILocations.end(); rptIIterator++ ) {
        std::vector<GX_RPTiVecInfo>& vecLocs = rptIIterator->second;
        std::vector<GX_RPTiVecInfo>::iterator pos;
        for ( pos = vecLocs.begin(); pos != vecLocs.end(); pos++ ) {
            if ( pos->getVecLocation() == vectorAddr && rptvalue == rptIIterator->first) {
#if !defined(STAND_ALONE)
		if (pos->getVecUsage() == 0) {
		    int numActiveSites = GX_PatternLV::getNumActiveSites();
		    pos->incVecUsage(numActiveSites);
		}
		pos->decVecUsage(1);
		if (pos->getVecUsage() == 0)
#endif //!defined(STAND_ALONE)
		    eraseVecLoc = true;
                break;
            }
        }
        if ( eraseVecLoc ) {
            vecLocs.erase(pos);
        } else {
            status = false;  // didn't find it to erase
        }
        if ( vecLocs.empty() ) {
            eraseRpt = true;
            break;
        }
    }
    if ( eraseRpt ) {
        m_rptILocations.erase(rptIIterator);  // removed it form the map

        for ( int ii = 0; ii < m_repeats.size(); ii++ ) {  // remove it from the repeats list
            if ( m_repeats[ii] == rptvalue )
                m_repeats[ii] = 0;  // clear out entry for reuse
        }
    }
    return status;
}


void GX_RPTiUsage::Serialize(std::vector<unsigned int>& outData)
{
    int numRPTis = m_rptILocations.size();
    outData.push_back(numRPTis);

    unsigned int repeatSize = m_repeats.size();
    std::map<unsigned int, std::vector<GX_RPTiVecInfo> >::iterator rptIIterator;
    for ( int i = 0; i < repeatSize; i++ ) {
        unsigned int  rptValue = m_repeats[i];
        rptIIterator = m_rptILocations.find(rptValue);
        if ( rptIIterator != m_rptILocations.end() ) {
            outData.push_back(rptValue);

            std::vector<GX_RPTiVecInfo>& vecLocations = rptIIterator->second;
            int numElements = vecLocations.size();
            outData.push_back(numElements);

            if ( numElements > 0 ) {
                for ( int index = 0; index < numElements; index++ )
                    outData.push_back(vecLocations[index].getVecLocation());
            }
        }
    }

    //unsigned int repeatSize = m_repeats.size();
    outData.push_back(repeatSize);
    for ( int i = 0; i < repeatSize; i++ ) {
        outData.push_back(m_repeats[i]);
    }
}

void GX_RPTiUsage::Deserialize(std::vector<unsigned int>& serializedData)
{
    m_rptILocations.clear();
    int index = 0;
    int numRPTis = serializedData[index++];
    for ( int rptiIndex = 0; rptiIndex < numRPTis; rptiIndex++ ) {
        int rptiValue = serializedData[index++];
        int numElements = serializedData[index++];

        if ( numElements > 0 ) {
            std::vector<GX_RPTiVecInfo> offsets;
            for ( int vecLocIndex = 0; vecLocIndex < numElements; vecLocIndex++ ) {
		GX_RPTiVecInfo vecInfo(serializedData[index++], 0);
                offsets.push_back(vecInfo);
	    }

            m_rptILocations.insert(std::make_pair(rptiValue, offsets));
        }
    }

    int repeatListSize = serializedData[index++];
    for ( int i = 0; i < repeatListSize; i++ ) {
        m_repeats.push_back(serializedData[index++]);
    }
}

void GX_RPTiUsage::DebugDump(FILE* file, int indent)
{
    fprintf(file, "%s******DebugDump of RPTiUsage****** \n",  EV_NS(ev_Indent(indent)));
    int numRPTis = m_rptILocations.size();
    fprintf(file, "%sNumber of RPTis = %d \n",  EV_NS(ev_Indent(indent)), numRPTis);
    int rptIIndex = 0;
    std::map<unsigned int, std::vector<GX_RPTiVecInfo> >::iterator rptIIterator;
     for ( rptIIndex = 0; rptIIndex < m_repeats.size(); rptIIndex++ ) {
        unsigned int  rptValue = m_repeats[rptIIndex];
        rptIIterator = m_rptILocations.find(rptValue);
        if ( rptIIterator != m_rptILocations.end() ) {
            std::vector<GX_RPTiVecInfo>& locations = rptIIterator->second;
            int numLocations = locations.size();

            if ( rptValue == OPERAND_32_BIT_MAX )
                fprintf(file, "%sRPTi[%d] = 0x%08x, num_locations = %d \n",  EV_NS(ev_Indent(indent+1)), rptIIndex, rptValue, numLocations);
            else
                fprintf(file, "%sRPTi[%d] = %d, num_locations = %d \n",  EV_NS(ev_Indent(indent+1)), rptIIndex, rptValue, numLocations);
            std::vector<GX_RPTiVecInfo>::iterator locationsIt;
            int locationIndex = 0;
            for ( locationIndex = 0, locationsIt = locations.begin(); locationsIt != locations.end(); locationsIt++, locationIndex++ ) {
                fprintf(file, "%sLocation[%d] = %d (usage = %d) \n",  EV_NS(ev_Indent(indent+2)), locationIndex, locationsIt->getVecLocation(), locationsIt->getVecUsage());
            }
            /*int repeatSize = m_repeats.size();
            for ( int k = 0; k < repeatSize; k++ ) {
                fprintf(file, "%sIndex Lookup Values for repeats[%d] =  %u \n", EV_NS(ev_Indent(indent+1)), k, m_repeats[k]);
            }*/
        }
     }
     fprintf(file, "\n");
}

/*****************************************************************************/
//---------------------------------------------------------------------------------------------
// This class contains information for all the subroutines that are contained in this
// GX_PatternLV object. The data includes the labelName, subroutine type (JRS or MSPG),
// and Subroutine length.
//---------------------------------------------------------------------------------------------

GX_ResolvedSubrData::
GX_ResolvedSubrData(): m_subrLookup()
{
}

GX_ResolvedSubrData::
~GX_ResolvedSubrData()
    
{
    m_subrLookup.clear();
}

void GX_ResolvedSubrData::
DebugDump(FILE* file, int indent)
    
{
    int numSubs = m_subrLookup.size();
    fprintf(file, "%s******DebugDump of GX_ResolvedSubrData****** \n",  EV_NS(ev_Indent(indent)));
    fprintf(file, "%sNumber of Subrotines(s)  = %d \n",  EV_NS(ev_Indent(indent)), numSubs);
    
    std::map<std::string, GX_ResolvedSubrData::SubrDataStruct >::iterator subr_iter;
    int index =0;
    for (subr_iter = m_subrLookup.begin(); subr_iter != m_subrLookup.end(); subr_iter++) {
	GX_ResolvedSubrData::SubrDataStruct& sub_data = subr_iter->second;
	std::string labelName = subr_iter->first;
	fprintf(file, "%sSubr[%s]  _labelOffset = %d, _SubrLength = %d, _SubrType = %s \n",  EV_NS(ev_Indent(indent)), labelName.c_str(), 
		sub_data._labelOffset, sub_data._SubrLength, (sub_data._SubrType == GX_JSR) ? "JSR " : "MSPG");
	index++;
    }

    fprintf(file, "\n");
}


// Add a subrotine to the list if it does not already exist for the specified offset.
void GX_ResolvedSubrData::
RegisterSubr(const std::string& labelName, GX_ResolvedSubrData::SubrDataStruct& subData)
    
{					       
    m_subrLookup[labelName] = subData;
}


const GX_ResolvedSubrData::SubrDataStruct* GX_ResolvedSubrData::
GetSubrData(std::string labelName)
{
    GX_ResolvedSubrData::SubrDataStruct* subrData = NULL;;
    std::map<std::string, SubrDataStruct >::const_iterator subr_iter = m_subrLookup.find(labelName);
    if (subr_iter != m_subrLookup.end()) {
	GX_ResolvedSubrData::SubrDataStruct& sub_data = m_subrLookup[labelName];     //subr_iter->second;
	subrData = &sub_data;
    }
    
    return subrData;
}



/*****************************************************************************/
GX_InstrDataRec::GX_InstrDataRec()
{
    m_microInstr = 0;
    m_srcVecId = 0;
}

GX_InstrDataRec::GX_InstrDataRec(uint64_t microInstr, unsigned int srcVecId)
{
    m_microInstr = microInstr;
    m_srcVecId = srcVecId;
}

GX_InstrDataRec::~GX_InstrDataRec()
{
}

void GX_InstrDataRec::Clear()
{
    m_microInstr = 0;
    m_srcVecId = 0;
}

/******************************************************************************
 * Function : Save
 * Description : Save current micro instruction to user specified buffer. The
 *   lower 32-bit micro instruction is stored first.
 * Parameter :
 *   buf (inout) : pointer to user specified buffer
 * Return : N/A
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
void GX_InstrDataRec::Save(unsigned int* buf) const
{
    // lower 32-bit data first
    *buf = m_microInstr & 0xFFFFFFFF;
    buf++;
    *buf = m_microInstr >> 32;
}

/******************************************************************************
 * Function : Load
 * Description : Load micro instruction from user specified buffer. The lower
 *   32-bit of micro instruction is stored first in the user buffer.
 * Parameter :
 *   buf (inout) : pointer to user specified buffer
 * Return : N/A
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
void GX_InstrDataRec::Load(unsigned int* buf)
{
    uint64_t high32Value = *(buf+1);
    m_microInstr = (*buf) + (high32Value << 32);
}

uint64_t GX_InstrDataRec::GetInstr()
{
    return m_microInstr;
}
void GX_InstrDataRec::SetVectorId(unsigned int vecId)
{
    m_srcVecId = vecId;
}

#ifdef DEBUG_GX_PATTERNLV
unsigned int GX_InstrDataRec::GetVectorId() // taken out for GCOV coverage
{
    return m_srcVecId;
}
#endif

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
bool GX_InstrDataRec::GetOpcFieldValue(unsigned int start, unsigned int stop, unsigned int * pValue)
{
    *pValue = 0;
    if ( (start >= END_START_BIT_MASK) || (stop >= END_START_BIT_MASK) || (start > stop) ) {
        return false;
    } else {
        uint64_t value = m_microInstr;
        value = (value >> start);
        uint64_t  mask = 0;
        for ( unsigned int i = 0; i < (stop - start + 1); i++ ) {
            mask = SetBit(mask, i);
        }
        value = value & mask;
        if ( value > GX_MAX_31_BIT_VALUE )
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
 *   start    : start bit field index for the value to set
 *   stop    : stop bit field index for the value to set
 *   value    : value to set for the specified field
 * EUT : N/A
 * HUT : N/A
*****************************************************************************/
bool GX_InstrDataRec::SetOpcFieldValue(unsigned int start, unsigned int stop, unsigned int value)
{
    uint64_t one = 1;
    if ( (start >= END_START_BIT_MASK) || (stop >= END_START_BIT_MASK) || (start > stop) ) {
        return false;
    } else {
        // validate the value range
        if ( value > (one << (stop-start+1)) )
            return false;

        uint64_t mask = MAX_UINT_64_BIT_VALUE;
        // create a clear bit field mask
        for ( int i = start; i <= stop; i++ ) {
            mask = mask & ClearBit((uint64_t)MAX_UINT_64_BIT_VALUE, i);
        }

        m_microInstr = ((uint64_t)((uint64_t)value << start)) | (m_microInstr & mask);
        return true;
    }
}

/******************************************************************************
 * Function : GetTimeSet
 * Description : Get the time set of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned time set value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::GetTimeSet(unsigned int *pValue)
{
    return GetOpcFieldValue(TIME_SET_START_BIT_MASK, PAT_SRC_SEL_START_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : SetTimeSet
 * Description : Set the time set on the current micro instruction.
 * Parameter :
 *   value(in) : time set value to set
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::SetTimeSet(unsigned int value)
{
    return SetOpcFieldValue(TIME_SET_START_BIT_MASK, PAT_SRC_SEL_START_BIT_MASK - 1, value);
}

/******************************************************************************
 * Function : GetPatSrcSel
 * Description : Get the pattern source selection of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned pattern source selection value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::GetPatSrcSel(unsigned int *pValue)
{
    return GetOpcFieldValue(PAT_SRC_SEL_START_BIT_MASK, DSP_CTRL_START_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : SetPatSrcSel
 * Description : Set the pattern source selection on the current micro instruction.
 * Parameter :
 *   value(in) : pattern source selection value to set
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::SetPatSrcSel(unsigned int value)
{
    return SetOpcFieldValue(PAT_SRC_SEL_START_BIT_MASK, DSP_CTRL_START_BIT_MASK - 1, value);
}

/******************************************************************************
 * Function : GetDspControl
 * Description : Get the DSP control setting of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned DSP control setting value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::GetDspControl(unsigned int *pValue)
{
    return GetOpcFieldValue(DSP_CTRL_START_BIT_MASK, RSP_CTRL_START_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : SetDspControl
 * Description : Set the DSP control setting on the current micro instruction.
 * Parameter :
 *   value(in) : DSP control setting value to set
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::SetDspControl(unsigned int value)
{
    return SetOpcFieldValue(DSP_CTRL_START_BIT_MASK, RSP_CTRL_START_BIT_MASK - 1, value);

}

/******************************************************************************
 * Function : GetRspControl
 * Description : Get the RSP control setting of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned RSP control setting value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::GetRspControl(unsigned int *pValue)
{
    return GetOpcFieldValue(RSP_CTRL_START_BIT_MASK, RSVD0_START_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : SetRspControl
 * Description : Set the RSP control setting on the current micro instruction.
 * Parameter :
 *   value(in) : RSP control setting value to set
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::SetRspControl(unsigned int value)
{
    return SetOpcFieldValue(RSP_CTRL_START_BIT_MASK, RSVD0_START_BIT_MASK - 1, value);
}

/******************************************************************************
 * Function : GetFailCounter
 * Description : Get the fail counter of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned fail counter value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::GetFailCounter(unsigned int *pValue)
{
    return GetOpcFieldValue(FAIL_CNT_START_BIT_MASK, SCOPE_TRIGGER_START_BIT_MASK - 1, pValue);
}


/******************************************************************************
 * Function : GetScopeTrigger
 * Description : Get the scope trigger setting of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned scope trigger setting value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::GetScopeTrigger(unsigned int *pValue)
{
    return GetOpcFieldValue(SCOPE_TRIGGER_START_BIT_MASK, TSU_ARM_START_BIT_MASK - 1, pValue);
}


/******************************************************************************
 * Function : GetTsuArm
 * Description : Get the TSU ARM of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned TSU ARM value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::GetTsuArm(unsigned int *pValue)
{
    return GetOpcFieldValue(TSU_ARM_START_BIT_MASK, FREQ_MEAS_TRIGGER_START_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : GetFreqMeasTrigger
 * Description : Get the frequency measure trigger setting of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned frequency measure trigger setting value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::GetFreqMeasTrigger(unsigned int *pValue)
{
    return GetOpcFieldValue(FREQ_MEAS_TRIGGER_START_BIT_MASK, RSVD1_START_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : GetOperand
 * Description : Get the operand of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned operand value
 * Return : True if no error. Otherwise, return false.SetFreqMeasTrigger
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::GetOperand(unsigned int *pValue)
{
    return GetOpcFieldValue(OPERAND_START_BIT_MASK, OPCODE_START_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : SetOperand
 * Description : Set the operand on the current micro instruction.
 * Parameter :
 *   value(in) : operand value to set
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::SetOperand(unsigned int value)
{
    return SetOpcFieldValue(OPERAND_START_BIT_MASK, OPCODE_START_BIT_MASK - 1, value);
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
bool GX_InstrDataRec::GetOpcode(unsigned int *pValue)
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
bool GX_InstrDataRec::SetOpcode(unsigned int value)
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
bool GX_InstrDataRec::GetCondition(unsigned int *pValue)    // taken out for GCOV coverage
{
    return GetOpcFieldValue(CONDITION_START_BIT_MASK, DATA_CAP_CTRL_START_BIT_MASK - 1, pValue);
}


/******************************************************************************
 * Function : SetCondition
 * Description : Set the opcode condition on the current micro instruction.
 * Parameter :
 *   value(in) : opcode condition value to set
 * Return : True if no error. Otherwise, return false.
 * EUT : N/AGetCondition
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::SetCondition(unsigned int value)
{
    return SetOpcFieldValue(CONDITION_START_BIT_MASK, DATA_CAP_CTRL_START_BIT_MASK - 1, value);
}

/******************************************************************************
 * Function : GetDataCaptureControl
 * Description : Get the data capture control setting of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned data capture control setting value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::GetDataCaptureControl(unsigned int *pValue)
{
    return GetOpcFieldValue(DATA_CAP_CTRL_START_BIT_MASK, HIST_CAP_CTRL_START_BIT_MASK - 1, pValue);
}

/******************************************************************************
 * Function : SetDataCaptureControl
 * Description : Set the data capture control on the current micro instruction.
 * Parameter :
 *   value(in) : data capture control value to set
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::SetDataCaptureControl(unsigned int value)
{
    return SetOpcFieldValue(DATA_CAP_CTRL_START_BIT_MASK, HIST_CAP_CTRL_START_BIT_MASK - 1, value);
}

/******************************************************************************
 * Function : GetHistoryCaptureControl
 * Description : Get the history capture control setting of current micro instruction.
 * Parameter :
 *   pValue(out) : pointer to the returned history capture control setting value
 * Return : True if no error. Otherwise, return false.
 * EUT : N/A
 * HUT : N/A
 *****************************************************************************/
bool GX_InstrDataRec::GetHistoryCaptureControl(unsigned int *pValue)
{
    return GetOpcFieldValue(HIST_CAP_CTRL_START_BIT_MASK, END_START_BIT_MASK - 1, pValue);
}

bool GX_InstrDataRec::ContainsSendPipeline() 
{
    unsigned int pValue;
    GetOpcFieldValue(RSVD1_START_BIT_MASK, RSVD1_START_BIT_MASK, &pValue);
    return (pValue == 1);
}

bool GX_InstrDataRec::ContainsMatchPipeline()
{
    unsigned int pValue;
    GetOpcFieldValue(RSVD1_START_BIT_MASK+1, RSVD1_START_BIT_MASK+1, &pValue);
    return (pValue == 1);
}

void GX_InstrDataRec::SetContainsSendPipelineFlag(bool value) 
{
    SetOpcFieldValue(RSVD1_START_BIT_MASK, RSVD1_START_BIT_MASK, value);
}

void GX_InstrDataRec::SetContainsMatchPipelineFlag(bool value)
{
    SetOpcFieldValue(RSVD1_START_BIT_MASK+1, RSVD1_START_BIT_MASK+1, value);
}




GX_InstrData::GX_InstrData(unsigned int size)
{
    m_records.reserve(size);
}

GX_InstrData::~GX_InstrData()
{
    m_records.clear();
}

/*void GX_InstrData::AddElement(uint64_t microInst, unsigned int srcVecId)    // taken out for GCOV coverage
{
    GX_InstrDataRec tmp(microInst, srcVecId);
    m_records.push_back(tmp);
}*/

// Change the last record.  The last record has to have a simple
// INC instruction otherwise we are going to destroy the last
// micro instruction.  Don't do the change if that is the case.
// Jump/JSR, conditional jump/JSR, loop end all require moving the
// micro instruction to the previous vector so we need this method.
// This method is only built to change up to two of the last instructions.
// If num_instructions is 2 then this means that the micro instruction we are
// translating requires both the second to the last vector and the last
// vector change micro instructions.  The first time this is called for the
// second to the last vector, that vector info will be replaced correctly and
// the next to the last vector will be replace temporarily with an INC instruction.
// A second call is required to do the change for the last vector.
bool GX_InstrData::ChangeLastElement(unsigned int microInst, unsigned int condMicroInst, unsigned int operand, unsigned int vectorIdx, int numInstructions)
{
    bool status = false;
    unsigned int changeVectorIdx = m_records.size() - numInstructions;
    if (changeVectorIdx < 0) return status;

    GX_InstrDataRec& instrRec = m_records[changeVectorIdx];
    unsigned int origOpcode;
    if (instrRec.GetOpcode(&origOpcode) && origOpcode != Inc)
	// can only modify an Inc opcode to a new type
	return status;

    instrRec.SetOpcode(microInst);
    instrRec.SetOperand(operand);
    if ( microInst != Eval )
        instrRec.SetCondition(condMicroInst);
    status = true;
    return status;
}


bool GX_InstrData::ModifyJsrInstrToJsrM(int offset)
{
    bool status = true;
    int first_vec_offset = m_records[0].GetVectorId();
    int rec_offset = offset - first_vec_offset-1;  // insruction moved up one on jmp/jsr
    if (rec_offset < 0) return true;  // not in this block

    if (rec_offset >= m_records.size()) return false;
    
    GX_InstrDataRec& instr_rec = m_records[rec_offset];
    unsigned int origOpcode;
    if (instr_rec.GetOpcode(&origOpcode) && origOpcode == CondJSR) {
	// found the correct location, update the micro-instruction to the new value
	instr_rec.SetOpcode(CondJSRM);
    }
    else
	status = false;

    return status;
}



void GX_InstrData::Serialize(unsigned int *buf, bool bWrite)
{
    unsigned int i;
    std::vector<GX_InstrDataRec>::const_iterator it;
    if ( bWrite == true ) { //WRITE
        *buf = m_records.size();
        buf++;
        for ( it = m_records.begin(); it != m_records.end(); it++ ) {
            it->Save(buf);
            buf += 2;
        }
        m_records.clear();
    } else { // READ
        unsigned int elemCount = *buf;
        buf++;
        m_records.clear();
        m_records.reserve(elemCount);
        for ( i = 0; i < elemCount; ++i ) {
            GX_InstrDataRec tmp;
            tmp.Load(buf);
            if ( i < (elemCount-1) )
                buf += 2;
            m_records.push_back(tmp);
        }
    }
}

/*GX_InstrDataRec& GX_InstrData::operator[] (int vectorId)    // taken out for GCOV coverage
{
    return m_records[vectorId];
}*/

unsigned int GX_InstrData::GetBufSize()
{
    return (sizeof(uint64_t)*m_records.size() + sizeof(unsigned int) );
}

void GX_InstrData::Print()
{
    int i;
    printf( "Translated Micro Instructions :\n ");

    for ( i = 0; i < m_records.size(); i++ ) {
        unsigned int opcode, operand;
        m_records[i].GetOpcode(&opcode);
        m_records[i].GetOperand(&operand);
        printf("Index: %10u, Instr: %10u, Operand: %10u\n ", i, opcode, operand);

        unsigned int tset, psel;
        m_records[i].GetTimeSet(&tset);
        m_records[i].GetPatSrcSel(&psel);
        printf("TimeSet: %10u, Pattern Select: %10u\n ", tset, psel);

        unsigned int dspCtrl, rspCtrl;
        m_records[i].GetDspControl(&dspCtrl);
        m_records[i].GetRspControl(&rspCtrl);
        printf("DSP Control: %10u, RSP Control: %10u\n ", dspCtrl, rspCtrl);

        unsigned int failCnt, scopeTrig, tsuArm, freqMeasTrig;
        m_records[i].GetFailCounter(&failCnt);
        m_records[i].GetScopeTrigger(&scopeTrig);
        m_records[i].GetTsuArm(&tsuArm);
        m_records[i].GetFreqMeasTrigger(&freqMeasTrig);
        printf("Fail Counter: %10u, Scope Trigger: %10u, TSU ARM: %10u, Freq Meas Trigger: %10u\n ",
                        failCnt, scopeTrig, tsuArm, freqMeasTrig);

        unsigned int dcCtrl, hcCtrl;
        m_records[i].GetDataCaptureControl(&dcCtrl);
        m_records[i].GetHistoryCaptureControl(&hcCtrl);
        printf("Data Capture Control: %10u, History Capture Control: %10u\n ", dcCtrl, hcCtrl);
    }
}

void GX_InstrData::DebugDump(FILE* file, int indent)
{
    fprintf(file, "%sTranslated Micro Instructions : NumMicroInstruction (%lu)\n ", EV_NS(ev_Indent(indent)), m_records.size());

    for ( unsigned int i = 0; i < m_records.size(); i++ ) {
        uint64_t instr = m_records[i].GetInstr();
        unsigned int lowInstr = (unsigned int)(instr & 0xFFFFFFFF);
        unsigned int highInstr = (unsigned int)(instr >> 32);

        fprintf(file, "%sMicro Instruction Records[%d] = 0x%x %x\n ", EV_NS(ev_Indent(indent)), i, highInstr, lowInstr);

        unsigned int opcode, operand;
        m_records[i].GetOpcode(&opcode);
        m_records[i].GetOperand(&operand);
        fprintf(file, "%sInstr: %d, Operand: %d\n ", EV_NS(ev_Indent(indent+2)), opcode, operand);

        unsigned int tset, psel;
        m_records[i].GetTimeSet(&tset);
        m_records[i].GetPatSrcSel(&psel);
        fprintf(file, "%sTimeSet: %d, Pattern Select: %d\n ", EV_NS(ev_Indent(indent+2)), tset, psel);

        unsigned int dspCtrl, rspCtrl;
        m_records[i].GetDspControl(&dspCtrl);
        m_records[i].GetRspControl(&rspCtrl);
        fprintf(file, "%sDSP Control: %d, RSP Control: %d\n ", EV_NS(ev_Indent(indent+2)), dspCtrl, rspCtrl);

        unsigned int failCnt, scopeTrig, tsuArm, freqMeasTrig;
        m_records[i].GetFailCounter(&failCnt);
        m_records[i].GetScopeTrigger(&scopeTrig);
        m_records[i].GetTsuArm(&tsuArm);
        m_records[i].GetFreqMeasTrigger(&freqMeasTrig);
        fprintf(file, "%sFail Counter: %d, Scope Trigger: %d, TSU ARM: %d, Freq Meas Trigger: %d\n ", EV_NS(ev_Indent(indent+2)),
                        failCnt, scopeTrig, tsuArm, freqMeasTrig);

        unsigned int dcCtrl, hcCtrl;
        m_records[i].GetDataCaptureControl(&dcCtrl);
        m_records[i].GetHistoryCaptureControl(&hcCtrl);
        fprintf(file, "%sData Capture Control: %d, History Capture Control: %d\n ", EV_NS(ev_Indent(indent+2)), dcCtrl, hcCtrl);
    }
}

GX_GlobalData::GX_GlobalData()
{
    m_matchVectorLoc.reserve(10);
    m_matchVectorRpt.reserve(10);
    m_matchVectorCount = 0;
    m_stopVectorLoc.reserve(10);
    m_stopVectorCount = 0;
    m_stopFailVectorLoc.reserve(10);
    m_stopFailVectorCount = 0;
    m_captureVectorLoc.reserve(10);
    m_captureVectorCount = 0;
    m_missingCaptureData = 0;
    m_missingFlagData = 0;
    m_bytesRead = 0;
    m_flags.Clear();
}

GX_GlobalData::~GX_GlobalData()
{
    m_matchVectorLoc.clear();
    m_matchVectorRpt.clear();
    m_matchVectorCount = 0;
    m_stopVectorLoc.clear();
    m_stopVectorCount = 0;
    m_stopFailVectorLoc.clear();
    m_stopFailVectorCount = 0;
    m_captureVectorLoc.clear();
    m_captureVectorCount = 0;
    m_missingCaptureData = 0;
    m_missingFlagData = 0;
    m_bytesRead = 0;
    m_flags.Clear();
}

/*void GX_GlobalData::AddMatchVector(unsigned int location, unsigned int repeatValue) // taken out for GCOV coverage
{
    m_matchVectorLoc.push_back(location);
    m_matchVectorRpt.push_back(repeatValue);
    m_matchVectorCount++;
}*/

void GX_GlobalData::AddStopVector(unsigned int location)
{
    m_stopVectorLoc.push_back(location);
    m_stopVectorCount++;
}
void GX_GlobalData::AddStopFailVector(unsigned int location)
{
    m_stopFailVectorLoc.push_back(location);
    m_stopFailVectorCount++;
}


// Returns match vector info. Returns status will be 0 if data is valid.
/*int GX_GlobalData::GetMatchVectorInfo(int index, int& dest_offset, int& matchRptValue)  // taken out for GCOV coverage
{
    if ( index < 0 && index >= m_matchVectorCount )
        return -1;
    dest_offset = m_matchVectorLoc[index];
    matchRptValue = m_matchVectorRpt[index];
    return 0;
}*/

// Returns stop vector info. Returns status will be 0 if data is valid.
/*int GX_GlobalData::GetStopVectorInfo(int index, int& dest_offset) // taken out for GCOV coverage
{
    if (index < 0 && index >= m_stopVectorCount) return -1;
        dest_offset = m_stopVectorLoc[index];
    return 0;
}*/
// Returns stop fail vector info. Returns status will be 0 if data is valid.
/*int GX_GlobalData::GetStopFailVectorInfo(int index, int& dest_offset)   // taken out for GCOV coverage
{
    if (index < 0 && index >= m_stopFailVectorCount) return -1;
    dest_offset = m_stopFailVectorLoc[index];
    return 0;
}*/

// Returns stop vector info. Returns status will be 0 if data is valid.
/*int GX_GlobalData::GetCaptureVectorInfo(int index, int& dest_offset)    // taken out for GCOV coverage
{
    if (index < 0 && index >= m_captureVectorCount) return -1;
    dest_offset = m_captureVectorLoc[index];
    return 0;
}*/

// Returns flag micro info. If an old epf file is read and this feature
// isn't supported when this information is requested throw a warning.
/*unsigned int GX_GlobalData::AllGXFlags(int& missingFlag) const  // taken out for GCOV coverage
{
    missingFlag = m_missingFlagData;
    return m_flags.all;
}*/

unsigned int GX_GlobalData::GetBufSize()
{
    // matchVector loc data + matchVector rpt data + stopVector data + captureVec data + matchVector count + stopVector count + captureVector count + flag + grand total
    int totalSize = (2 * (sizeof(int)*m_matchVectorCount)) + ((sizeof(unsigned int)*m_stopVectorCount) + (sizeof(unsigned int)*m_captureVectorCount) + (4 + 1) * sizeof(unsigned int));
    totalSize += m_loopStartMap.size() * 12 + 4;
    return totalSize;
}

// Write or read data to/from specified buffer based on bWrite boolean value
void GX_GlobalData::Serialize(unsigned int *buf, bool bWrite)
{
    int i;
    std::vector<int>::const_iterator it;
    std::map<unsigned int, GX_ModLoopData>::const_iterator lm;

    if ( bWrite == true ) { //WRITE
        // 4 = accounting for the individual counts which also need to be written.
        // 1 = m_flag value
        int totalCount = m_matchVectorCount + m_stopVectorCount + m_captureVectorCount + (m_loopStartMap.size() * 3) + 4 + 1;
        memcpy(buf, &totalCount, sizeof(unsigned int));
        buf ++;

        // Process match vector info
        *buf = m_matchVectorCount;
        buf++;
        for ( it = m_matchVectorLoc.begin(); it != m_matchVectorLoc.end(); it++ )
        {
            *buf = *it;
            buf++;
        }
        for (it = m_matchVectorRpt.begin(); it != m_matchVectorRpt.end(); it++ )
        {
            *buf = *it;
            buf++;
        }

        // Process stop vector info
        *buf = m_stopVectorCount;
        buf ++;
        for ( it = m_stopVectorLoc.begin(); it != m_stopVectorLoc.end(); it++ ) {
            *buf = *it;
            buf++;
        }

        // Process capture vector info
        *buf = m_captureVectorCount;
        buf ++;
        for ( it = m_captureVectorLoc.begin(); it != m_captureVectorLoc.end(); it++ ) {
            *buf = *it;
            buf++;
        }
        *buf = m_flags.all;
        buf++;

        // loopMap data
        *buf = m_loopStartMap.size() * 3;
        buf++;
        for ( lm = m_loopStartMap.begin(); lm != m_loopStartMap.end(); lm++ ) {
            *buf = lm->first;
            buf++;
            *buf = lm->second.endLoopOffset;
            buf++;
            *buf = lm->second.condition;
            buf++;
        }
    } else { // READ
        m_matchVectorCount = 0;
        m_stopVectorCount = 0;
        m_captureVectorCount = 0;
        int totalCount = 0;
        memcpy(&totalCount, buf, sizeof(unsigned int));
        buf++;
        int bytesRead = sizeof(unsigned int);

        // Read Match data
        m_matchVectorLoc.clear();
        m_matchVectorRpt.clear();

        m_matchVectorCount = *buf;
        buf++;
        m_matchVectorLoc.reserve(m_matchVectorCount);
        m_matchVectorRpt.reserve(m_matchVectorCount);
        for ( i = 0; i < m_matchVectorCount; i++ ) {
            m_matchVectorLoc.push_back(*buf);
             buf++;
        }
        for ( i = 0; i < m_matchVectorCount; i++ ) {
            m_matchVectorRpt.push_back(*buf);
             buf++;
        }
        bytesRead = bytesRead + ((m_matchVectorCount * 2 * sizeof(unsigned int)) + sizeof(unsigned int));

        // Read Stop data
        m_stopVectorLoc.clear();
        m_stopVectorCount = *buf;
        buf++;
        m_stopVectorLoc.reserve(m_stopVectorCount);
        for ( i = 0; i < m_stopVectorCount; i++ ) {
            m_stopVectorLoc.push_back(*buf);
            buf++;
        }
        bytesRead = bytesRead + ((m_stopVectorCount * sizeof(unsigned int)) + sizeof(unsigned int));

        // Read capture data
        // Checking for backward binary compatiblity for Layne - spr 129995.
        // This code can be removed when we go to alpha release.
        m_captureVectorLoc.clear();
        m_captureVectorCount = *buf;
        buf++;
        m_captureVectorLoc.reserve(m_captureVectorCount);
        for ( i = 0; i < m_captureVectorCount; i++ ) {
            m_captureVectorLoc.push_back(*buf);
            buf++;
        }
        bytesRead = bytesRead + ((m_captureVectorCount * sizeof(unsigned int)) + sizeof(unsigned int));

        // Read flag settings if it is in the database
        m_flags.all = *buf;
        bytesRead = bytesRead + sizeof(unsigned int);
        buf++;

        // read m_loopStartMap
        unsigned int loopStartMapSize = *buf;
        buf++;
        bytesRead = bytesRead + sizeof(unsigned int);
        for ( int ii =0; ii < (loopStartMapSize / 3); ii++ ) {
            unsigned int first = *buf++;
	    GX_ModLoopData loopModData;
	    loopModData.endLoopOffset = *buf++;
	    loopModData.condition = *buf++;
	    m_loopStartMap[first] = loopModData;
            bytesRead = bytesRead + 3*sizeof(unsigned int);
        }
#ifdef DEBUG_GX_PATTERNLV
        std::cout << "# of bytes read = " << bytesRead << std::endl;
        // TODO: display buffer
#endif
        }
}

// The passed in buffer already has some of the error message in it so tack on
// the specifics about the micro instruction issues.
/*void GX_GlobalData::GetFlagError(char*& buff)   // taken out for GCOV coverage
{
    char tmp[256];
    tmp[0] = '\0';
    unsigned int i;
    i = 1 << (sizeof(m_flags.all) * 8 - 1);
    int bit_loc = 0;
    while ( i > 0 ) {
        if ( m_flags.all & i ) {
            switch ( bit_loc ) {
                case COND_BIT_LOC:
                    strcat(tmp, "    COND\n");
                    break;
                case SET_FLAG_BIT_LOC:
                    strcat(tmp, "    SET FLAG\n");
                    break;
                case RESET_FLAG_BIT_LOC:
                    strcat(tmp, "    RESET FLAG\n");
                    break;
                case COND_JUMP_BIT_LOC:
                    strcat(tmp, "    COND JUMP\n");
                    break;
                case JUMP_KA_BIT_LOC:
                    strcat(tmp, "    JUMP KA\n");
                    break;
                case COND_END_LOOP_BIT_LOC:
                    strcat(tmp, "    COND END LOOP\n");
                    break;
                case COND_JSR_BIT_LOC:
                    strcat(tmp, "    COND JSR\n");
                    break;
                case COND_JUMP_SUBR_INDIR_BIT_LOC:
                    strcat(tmp, "    COND JUMP SUBR INDIRECT\n");
                    break;
                case COND_JUMP_SUBR_MSPG_BIT_LOC:
                    strcat(tmp, "    COND JUMP SUBR INDIRECT\n");
                    break;
                case SCOPE_TRIG__BIT_LOC:
                    strcat(tmp, "    SCOPE TRIGGER\n");
                    break;
                case FREQ_MEAS_TRIG_BIT_LOC:
                    strcat(tmp, "    FREQ MEAS TRIGGER\n");
                    break;
                case TSU_ARM_BIT_LOC:
                    strcat(tmp, "    TSU ARM\n");
                    break;
                default:
                    strcat(tmp, "\n");
                    break;
            }
        }

        i >>= 1;
        bit_loc++;
    }
    strcat(tmp, "These instructions are only supported on digital DPIN192.\n");
    strcat(buff, tmp);
}*/

void GX_GlobalData::DebugDump(FILE* file, int indent)
{
    int i;
    fprintf(file, "\n");
    fprintf(file, "%s******DebugDump of Global Instrument Data******\n", EV_NS(ev_Indent(indent)));

    fprintf(file, "%sNumMatchVectors = %d \n", EV_NS(ev_Indent(indent+2)), m_matchVectorCount);
    for ( i = 0; i < m_matchVectorCount; i++ )
        fprintf(file, "%sMatchVector: Location %10u, RepeatValue: %10u\n ", EV_NS(ev_Indent(indent+4)), m_matchVectorLoc[i], m_matchVectorRpt[i]);

    fprintf (file, "%sNumStopVectors = %d \n", EV_NS(ev_Indent(indent+2)), m_stopVectorCount);
    for ( i = 0; i < m_stopVectorCount; i++ )
        fprintf(file,"%sStopVector: Location %10u\n ", EV_NS(ev_Indent(indent+4)), m_stopVectorLoc[i]);

    fprintf (file, "%sNumCaptureVectors = %d \n", EV_NS(ev_Indent(indent+2)), m_captureVectorCount);
    for ( i = 0; i < m_captureVectorCount; i++ )
        fprintf(file, "%sCaptureVector: Location %10u\n ", EV_NS(ev_Indent(indent+4)), m_captureVectorLoc[i]);

    fprintf (file, "%sGXFlag = %d \n", EV_NS(ev_Indent(indent+2)), m_flags.all);
    if ( m_flags.all != 0 ) {
        unsigned int i;
        i = 1 << (sizeof(m_flags.all) * 8 - 1);
        fprintf(file, "%s", EV_NS(ev_Indent(indent+4)));
        while ( i > 0 ) {
            if (m_flags.all & i)
                fprintf(file, "1");
            else
                fprintf(file, "0");
            i >>= 1;
        }
        fprintf(file,"\n");
    }
    fprintf(file, "\n");

}



//***************************************************************************************
// Static member initialization of class GX_PatternLV
//***************************************************************************************
unsigned int GX_PatternLV::DiagSetupFlags = 0;

//***************************************************************************************
// Static methods of class GX_PatternLV
//***************************************************************************************

unsigned int GX_PatternLV::GetDiagSetupFlags()
{
    return (GX_PatternLV::DiagSetupFlags);
}

//***************************************************************************************

void GX_PatternLV::SetDiagSetupFlags(unsigned int flags)
{
    GX_PatternLV::DiagSetupFlags = flags;
}
namespace {
    const unsigned int GX1_MAX_DSPC_MODE     = 4;
    const double SCAN_NUM_BUS_WORD_DSPC_MODE_TABLE[] = { 2.0, 1.0, 0.5, 0.25 };


}

bool GX_PatternLV::m_debugPrint = false;
bool GX_PatternLV::m_scanDebugPrint = false;
bool GX_PatternLV::m_printAddrOnly = false;
bool GX_PatternLV::m_debugRptLoopCount = false;
bool GX_PatternLV::m_debugDumpVld = false;
bool GX_PatternLV::m_enable_mtd_match = true;
bool GX_PatternLV::m_singleThreadPatLoad = false;
bool GX_PatternLV::m_verifyPat = false;

//***************************************************************************************
//     GX_PatternLV class
//***************************************************************************************
GX_PatternLV::GX_PatternLV(int patlvid):
                                m_patLVId(patlvid),
                                m_globalData(),
                                m_patLV(patlvid),
                                m_scanConfigId(-1),
                                m_parallelPhysicalAddr(-1),
				m_scanPhysicalAddr(-1),
                                m_loaderStatus(GX_PatternStale | GX_InitialLoad),
                                m_dataRatio(1),
				m_patternSize(0),
                                m_rptiUsage(NULL),
				m_subrData(NULL),
                                m_parPId(-1),
                                m_scanPId(-1),
                                m_revNumber(),
                                m_validData(true),
                                modLoadSize(false),
                                m_PatternLoadTransactionCount(-1)

{
    UTLPatternSupport utlPat = m_patLV.GetParent();
    int revValue = utlPat.GetUnitTestRevCheckValue();

#if !defined(STAND_ALONE)
    m_debugPrint = (getenv("GX_PAT_LOAD_DEBUG") != NULL);
    m_scanDebugPrint = (getenv("GX_SCAN_LOAD_DEBUG") != NULL);
    m_printAddrOnly = (getenv("GX_LOAD_ADDR_ONLY") != NULL);
    m_debugRptLoopCount = (getenv("GX_MOD_RPT_LOOP_COUNT_DEBUG") != NULL);
    m_debugDumpVld = (getenv("GX_PAT_DUMP_VLD") != NULL);
    m_singleThreadPatLoad = (getenv("GX_SINGLE_THREAD_PAT_LOAD") != NULL);
    m_verifyPat = (getenv("GX_PAT_VERIFY") != NULL);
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



bool GX_PatternLV::ReadFileData()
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
    int numBytes =  m_patLV.GetTSData((int)GX_REVISION_DATA_SIZE, (void *)&revisionDataSize, sizeof(int), false);
    if (numBytes <= 0) {
        m_revNumber.ClearFileRevisions();
    }
    else {
        std::vector<unsigned int> data;
        data.resize(revisionDataSize);
        void* dataBuffer = &data[0];

        bytesRead = m_patLV.GetTSData(GX_REVISION_DATA, dataBuffer, revisionDataSize*sizeof(int), false);
        if (bytesRead != -1) {
            m_revNumber.Deserialize(data);
            bool validRevision = m_revNumber.CheckRevision();
            if (validRevision == false) {

                UTLSrcPatVarSupport srcPatVar = m_patLV.GetSourcePatLV();
                std::string fileName;
                int line=0;
                bool bstatus = srcPatVar.GetFileAndLine(0, fileName, line);

                m_validData = false;
                std::string msg("Unable to create the GX pattern object for ");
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
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the GX pattern revision number data");
            return false;
        }
    }

    m_rptiUsage = new GX_RPTiUsage();
    m_subrData = new GX_ResolvedSubrData();


    bytesRead = GetGlobalData();

    numBytes = 0;
    // bytes read will be 0 in the case of translation if the RecreateLV happens before the DMD_PatternLV
    // object has been created. This can happen if the pattern is modified before the initial run of the
    // program (in that case the initial Translate will create the Translated PatternLV object by reading
    // it from disk, then will translate the pattern. The translation will create the DMD_PatternLV object
    // after RecreateLV is called.
    if (bytesRead != 0) {
        if ( bytesRead == -1 ) {
            char errMsg[1024];
            sprintf(errMsg, "GX:Unable to load pattern '%s'. Unable to resolve global data. Please recompile the pattern.\n", (const char*)m_patLV.GetName());
            m_validData = false;
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return false;
        }
        if ( m_debugPrint ) {
            m_globalData.DebugDump(stdout, 0);
        }

        numBytes = m_patLV.GetTSData(GX_WS_PATTERN_SIZE, (void*)&m_patternSize, sizeof(int), false);
        if ( numBytes != sizeof(unsigned int) ) {
            m_validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the PatternSize");
            return false;
        }
    }

    // fill RPTi table
    int rptiTableSize = 0;
    numBytes =  m_patLV.GetTSData((int)GX_WS_RPT_INDIRECT_DATA_SIZE, (void *)&rptiTableSize, sizeof(int), false);
    if ( rptiTableSize > 0 ) {
        std::vector<unsigned int> data;

        data.resize(rptiTableSize);
        void* dataBuffer = &data[0];

        bytesRead = m_patLV.GetTSData(GX_WS_RPT_INDIRECT_DATA, dataBuffer, rptiTableSize, false);
        if ( bytesRead != -1 )
            m_rptiUsage->Deserialize(data);
        else {
            m_validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the RPTi table data");
            return false;
        }
    }


    // fill RET vector location data
    int retSize = 0;
    numBytes =  m_patLV.GetTSData((int)GX_WS_RET_DATA_SIZE, (void *)&retSize, sizeof(int), false);
    if ( retSize > 0 ) {
        std::vector<unsigned int> data;
        data.resize(retSize);
        void* dataBuffer = &data[0];

        bytesRead = m_patLV.GetTSData(GX_WS_RET_DATA, dataBuffer, retSize, false);
        if ( bytesRead == -1 ) {
            m_validData = false;
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the RET vector location data");
            return false;
        }
        unsigned int numRet = data[0];
        for ( unsigned int i = 0; i < numRet; i++ ) {
            m_retVecLocData.push_back(data[i+1]);
        }
    }

#endif
    return true;    

}

void GX_PatternLV::Clear()
{
    m_rptCpuAddressList.clear();

    ClearRPTiLookup();
    m_retVecLocData.clear();
    m_modify_to_mjsr.clear();

    delete m_rptiUsage;
    m_rptiUsage = NULL;

    delete m_subrData;
    m_subrData = NULL;
    addrToScanData.clear();
}

void GX_PatternLV::RemapPattern()
{
    Clear();
    m_validData = ReadFileData();
    MarkPatternForReload();
}

GX_PatternLV::~GX_PatternLV()
{
    Clear();

#if !defined(STAND_ALONE)
    int parPId = GetParPId();
    if ( parPId >= 0 ) {
	GX_MTDPatternAllocator::Instance()->DeallocPattern(parPId);
    }
    int scanPId = GetScanPId();
    if ( scanPId >= 0 ) {
	GX_MTDPatternAllocator::Instance()->DeallocPattern(scanPId);
    }
#endif // !defined(STAND_ALONE)

}

const std::string GX_PatternLV::GetName() const
{
    return m_patLV.GetSourcePatLV().GetName();
}

UTLPatternType GX_PatternLV::GetPatternType() const
{
    return m_patLV.GetPatternType();
}



//-------------------------------------------------------------------------------------------------------
// Notification callback for SyncRef mapping from TrigRefId to PhysicalId
// The groupid parameter is used to specify which entries are valid. The only
// entries valid will be the ones whose global trigger refid uses the specified
// cpgid. This method is only for MSDI patterns.
//-------------------------------------------------------------------------------------------------------
void GX_PatternLV::NotifySyncRefMapping(int syncRefId, const std::vector<UTL_PatternTrigger>& patternTriggers)
{
    bool modified(false);
    std::map<int, std::vector<UTL_PatternTrigger> >::iterator synrefItr = m_syncRefMapping.find(syncRefId);
    if ( synrefItr == m_syncRefMapping.end() ) {
        m_syncRefMapping[syncRefId] = patternTriggers;
        modified = true;
    }
    else {
        // Found in the map. See if they changed.
        const std::vector<UTL_PatternTrigger>& oldPatternTriggers(synrefItr->second);
        int oldSize(oldPatternTriggers.size()), newSize(patternTriggers.size());
        if( oldSize != newSize ) {
            m_syncRefMapping[syncRefId] = patternTriggers;
            modified = true;
        }
        else {
            // Size is equal. Check individual elements
            for ( int i=0; i < oldSize; ++i ) {
                if ((oldPatternTriggers[i].slotId    != patternTriggers[i].slotId)    ||
                    (oldPatternTriggers[i].segmentId != patternTriggers[i].segmentId)  ||
                    (oldPatternTriggers[i].instance  != patternTriggers[i].instance))  {
                    m_syncRefMapping[syncRefId] = patternTriggers;
                    modified = true;
                    break;
                }
            }
        }
    }
    if ( modified ) {
        SetLoaderStatus(GX_PatternStale);
    }
}

//-------------------------------------------------------------------------------------------------------
// returns a pointer to the ResolvedSyncRefs array. This array maps GlobalSyncRefIds
// to physical ids. It is filled in by a call from the GlobalSyncRefResolver. This method
// is currently only used for VLSI Patterns, if it is called with an MSDI pattern NULL
// will be returned. FIXME update comments
//-------------------------------------------------------------------------------------------------------
/*const std::vector<UTL_PatternTrigger>& GX_PatternLV::GetResolvedSyncRefs(int syncRefId)   // taken out for GCOV coverage
{
    return m_syncRefMapping[syncRefId];
}*/

void GX_PatternLV::InitTranslation()
{
    if ( m_rptiUsage != NULL )
        delete m_rptiUsage;
    m_rptiUsage = new GX_RPTiUsage();

    if ( m_subrData != NULL ) 
	delete m_subrData;
    m_subrData = new GX_ResolvedSubrData();

    m_retVecLocData.clear();
    m_modify_to_mjsr.clear();


}

unsigned int GX_PatternLV::
GetNumJumpCacheDestinations(const UTLDigitalSlice &ds, unsigned int &unresolvedJumpCaches)
{ 
#if !defined(STAND_ALONE)
    char errMsg[1000];
    int toPatLoadAddr, fromPatLoadAddr;
    int toSrcOffset(-1), fromSrcOffset(-1);
    const int userVecsPerSeqInstr = 8;
    GX_JmpJsrTable   jmpJsrTable;
    unresolvedJumpCaches = 0;

    // Vector of sorted label and its related reference information for this slice
    std::vector < MyJmpJsrStruct > LabelVec;
    UTLSrcPatVarSupport fromSrcPatVar = m_patLV.GetSourcePatLV();
    if (fromSrcPatVar.Valid()) {
        UTLDigitalSliceIter dsIter = fromSrcPatVar.GetDigitalSliceIter();
        bool foundMatch = false;
        for (dsIter.Begin(); !dsIter.End() && !foundMatch; ++dsIter) {
            if (*dsIter == ds) {
                foundMatch = true;
                break;
            }
        }
        if (foundMatch) {
            int dataRatio = (*dsIter).GetDataRatio();
            UTLPatternSupport fromSrcPat = fromSrcPatVar.GetParent();
            GX_PatternLV *fromPatLV = GetPatternLV(fromSrcPatVar.GetName(), *dsIter);
            // Retrieve Start and Stop address of current execution pattern burst
            unsigned int startAddr(0), stopAddr(0);
            unsigned int fromPatLoadAddr = GetParallelPhysicalAddress();
            startAddr = fromPatLoadAddr / userVecsPerSeqInstr;
            stopAddr = startAddr + GetPatternSize() - 1;   
            // Check for MicroInstruction JSR, JMP
            int numRefs = fromSrcPatVar.GetNumMicroInstrRefs();
            for (int refIdx = 0; refIdx < numRefs; refIdx++) {
                bool status = true;
                int refStatus(-1);
                const char* refName(NULL);              
                UTL_MicroRefType refType;

                // Query Jump/Jsr to information
                UTLSrcPatVarSupport toSrcPatVar = fromSrcPatVar.GetMicroInstrRef(refIdx, refName, fromSrcOffset, toSrcOffset, refType);
                bool valid = toSrcPatVar.Valid();
                if (valid && (refType == UTL_MICRO_REF_JMP || refType == UTL_MICRO_REF_JSR )) {
                    UTLPatternSupport toSrcPat = toSrcPatVar.GetParent();
                    // calculate jmpFromAddr in user term
                    unsigned int jmpToAddr = -1;
                    unsigned int jmpFromAddr = (fromPatLoadAddr / userVecsPerSeqInstr) + (fromSrcOffset * dataRatio);

                    if ((jmpFromAddr < startAddr) || (jmpFromAddr > stopAddr))
                        continue; // not our burst

                    unsigned int opCode = (refType==UTL_MICRO_REF_JMP) ? CondJump : CondJSR;
                    // get patternLV for "jump to" pattern
                    GX_PatternLV* toPatLV = GetPatternLV(toSrcPatVar.GetName(), *dsIter);       
                    if (!toPatLV) { // should not be here but need to handle just in case something went wrong
                        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
                        std::stringstream msg;
                        msg << "Internal error: Unable to retrieve GX_PatternLV object for pattern \""
                            << toSrcPatVar.GetName().c_str() << "\", "
                            << " of digital type \"" << gxHWType << "\".  "
                            << "Pattern \"" << toSrcPatVar.GetName().c_str() << "\" will not be executed.";
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        status = false;
                    }
                    else if (toSrcOffset != -2) {  // indicates a return value needing to be skipped                              
                        toPatLoadAddr = toPatLV->GetParallelPhysicalAddress();
                        // calculate jmpToAddr in user term
                        jmpToAddr =  (toPatLoadAddr / userVecsPerSeqInstr) +  (toSrcOffset * dataRatio);
                        std::string label(refName); 
                        unsigned int subrLen = 0; 
                        if (status && (refType == UTL_MICRO_REF_JMP))
                        {
                            if (!(toPatLV->IsMspgPattern())) {
                                // Validate that we are not jumping from one pattern to another.
                                if (fromPatLV != toPatLV) {
                                    status = false;
                                    unresolvedJumpCaches++;
                                }
                                // Validate that we are not jumping outside of the pattern 
                                else if ( (jmpToAddr < startAddr) || (jmpToAddr > stopAddr) ) {
                                    status = false;
                                    unresolvedJumpCaches++;
                                }
                            } 
                        }
                        // Call GX_PatternLV to determine if this is the MSPG pattern
                        if (toPatLV->IsMspgPattern()) {
                            // if MSPG pattern, then only convert JSR to JSRM will be added the list
                            // else dont do anything
                            if (opCode == CondJSR)
                                opCode = CondJSRM;
                            else { // JMP to an mspg pattern
                                unresolvedJumpCaches++;
                                opCode = 0;
                            }
                        } 
                        if (status == true) {  
                            if ((opCode == CondJump) || ((opCode == CondJSRM || opCode == CondJSR) && (fromPatLV->SubmitJsrRef(label, fromSrcOffset, toPatLV, toSrcOffset, subrLen) == true)))  {                  
                                // For JSRM, instead of get jmpToAddr, just report the offset relative to MSPG pattern
                                if (opCode == CondJSRM) jmpToAddr = toSrcOffset * dataRatio;
                                if (opCode == CondJump) {
                                    if (jmpFromAddr == jmpToAddr) continue; // with next for (int refIdx = 0; ...)
                                }
                                JmpJsrRecord rec(fromPatLoadAddr, fromSrcOffset * dataRatio, jmpToAddr, subrLen, opCode); 
                                LabelVec.push_back(MyJmpJsrStruct(jmpToAddr, rec));
                            }
                        }
                    }
                }
            }
        }
        // sort labelVec
        std::sort(LabelVec.begin(), LabelVec.end(), less_than_key());
        // Now add to cache
        for (int i = 0; i < LabelVec.size(); i++) {
            JmpJsrRecord &st = LabelVec[i]._jmpJsrRec;
            jmpJsrTable.add(st.fromPatLoadAddr, st.fromSrcOffset, st.toPatAddr, st.subrLen, st.opCode);                                    
        }
        // Clear LabelVec
        LabelVec.clear();
    }
    return jmpJsrTable._jmpToTable.size();
#endif // !defined(STAND_ALONE)
    return 0;
}

int GX_PatternLV::GetGlobalData()
{
    unsigned int bufSize = 0;
    int size = sizeof(unsigned int);
    int bytesRead = m_patLV.GetTSData (GX_WS_GLOBAL_DATA_SIZE, (void*)&bufSize, size, false);  // index 0 contains buffer size for data blob
    if ( bufSize == 0 )
        return bufSize;
    std::vector<unsigned int> global_buf;
    if ( (bufSize > 0) && (bytesRead != 0) ) {
        global_buf.resize(bufSize);
        void* buf = &global_buf[0];
        bytesRead = m_patLV.GetTSData (GX_WS_GLOBAL_DATA, buf, bufSize, false);  // index 1 for data blob
        if ( bytesRead != -1 )  {
            m_globalData.SetBytesRead(bytesRead);
            m_globalData.Serialize((unsigned int *)buf, false);
        }
    }
    return bytesRead;
}

//-----------------------------------------------------------------------------
//  Fill globalInstrData from stream of ints.
//-----------------------------------------------------------------------------
void GX_PatternLV::DeserializeGlobalData(unsigned int*serialized_data, unsigned int data_size)
{
    m_globalData.SetBytesRead(data_size);
    m_globalData.Serialize(serialized_data, false);
}

void GX_PatternLV::SetLoaderStatus(int bits)
{
    m_loaderStatus = bits;
}

void GX_PatternLV::ResetLoaderStatus(int bits)
{
    ((GX_PatternLV*)(this))->m_loaderStatus = m_loaderStatus & ~bits;
}

/*GX_PatternLVStatus GX_PatternLV::GetLoaderStatus() // taken out for GCOV coverage
{
     return (GX_PatternLVStatus)m_loaderStatus;
}*/

void GX_PatternLV::MarkPatternForReload()
{
    SetLoaderStatus(GX_PatternStale | GX_InitialLoad);
}

void GX_PatternLV::ResetForcePatternReloadFlags(/*GX_StaleVectors*/)
{
    //TODO:  Move reporting down into driver.
    // PatLV.ResetForcePatternReloadFlags(GX_StaleVectors);
}

// return number of bytes for the entire RPTi lookup table
unsigned int GX_PatternLV::GetSizeOfRPTiLookup()
{
    if ( m_rptiUsage) {
        return m_rptiUsage->GetRPTiUsageDataSizeInByte();
    } else
        return 0;
}

// Clear RPTi lookup table
void GX_PatternLV::ClearRPTiLookup()
{
    if ( m_rptiUsage )
        m_rptiUsage->ClearRPTiUsage();
}

bool GX_PatternLV::AddRptIEntry(unsigned int rptvalue, int vectorOffset, unsigned int *entryIndex)
{
    bool status = false;
    if ( m_rptiUsage ) {
        status = m_rptiUsage->AddRptIEntry(rptvalue, vectorOffset, entryIndex);
    }
    return status;
}

bool GX_PatternLV::RemoveRptIEntry(unsigned int rptvalue, unsigned int vectorAddr)
{
    bool status = false;
    if ( m_rptiUsage ) {
        status = m_rptiUsage->RemoveRptIEntry(rptvalue, vectorAddr);
    }
    return status;
}

//#ifdef DEBUG_GX_PATTERNLV
// return number of 32-bit repeat counts in RPTi lookup table
unsigned int GX_PatternLV::GetNumOfRPTiUsage()
{
    if ( m_rptiUsage )
        return m_rptiUsage->GetNumOfRPTiUsage();
    else
        return 0;
}
//#endif



// return RPTi table, indexed by RPTi index with 32-bit repeat count value as key and its vector locations as value.
// Fast access for GX::ResAllocator.
const std::map<unsigned int, std::vector<GX_RPTiVecInfo> > &GX_PatternLV::GetRPTiLookupTable() const
{
    static std::map<unsigned int, std::vector<GX_RPTiVecInfo> > nil;
    return m_rptiUsage ? m_rptiUsage->GetRPTiUsage() : nil;        // NULL pointer of m_rptiUsage is handled in GetRPTiUsage
}

const std::vector<unsigned int> &GX_PatternLV::GetRPTiLookupTableRepeats() const
{
    static std::vector<unsigned int> nil;
    return m_rptiUsage ? m_rptiUsage->GetRPTiUsageRepeats() : nil; // NULL pointer of m_rptiUsage is handled in GetRPTiUsageOrderMap
}


// Get the repeat value that we have stored in the repeats vector
// at the entryIndex.
// Used during load.
unsigned int GX_PatternLV::GetRptIByIndex(unsigned int entryIndex) 
{
    return (m_rptiUsage->GetRptIEntry(entryIndex));
}




// For translator unit test. vBlockInstrData indexed by zero based block number
void GX_PatternLV::DumpOpc(UTLDigitalSlice &slice, FILE* file, int indent)
{
    fprintf(file, "%s******DebugDump of Micro Instruction Data******\n", EV_NS(ev_Indent(indent)));

    //vBlockInstrData.clear();
    unsigned int* dataPtr = NULL;
    UTLSrcPatVarSupport utlSrcPat = m_patLV.GetSourcePatLV();
    int numBlocks =  utlSrcPat.GetNumDigitalSliceBlocks(slice, UTL_NormalBlk);

    for ( int currentBlock = 0; currentBlock < numBlocks; currentBlock++ ) {
        // Get Instrument Specific Data which was written using AllocateTSBlockData() by translator.
        unsigned int indirectSize = 0;
        std::vector<unsigned int> indirectBuf;
        // index GX_BLockDataSize contains buffer size needed for getting data blob
        int size = sizeof(unsigned int);
        /*int bytesRead =*/ m_patLV.GetTSBlockData(currentBlock, GX_WS_BLOCK_DATA_SIZE, (void*)&indirectSize, size, false, true);
        if ( indirectSize > 0 ) {
            indirectBuf.resize(indirectSize);
            dataPtr = &(indirectBuf[0]);
            // index GX_BlockData contains data blob
            /*bytesRead =*/ m_patLV.GetTSBlockData (currentBlock, GX_WS_BLOCK_DATA, (void*&)dataPtr, indirectSize, false, true);
        }

        GX_InstrData instrData;
        instrData.Serialize(dataPtr);

        fprintf(file, "%sBlock%d\n", EV_NS(ev_Indent(indent)), currentBlock);
        instrData.DebugDump(file, indent);
        fprintf(file, "\n");
    }
}

int GX_PatternLV::GetParallelPID() const
{
   return m_parPId;
}

void GX_PatternLV::SetParallelPID(int pid)
{
    if ( pid < 0 )
        return;
    m_parPId = pid;
}

void GX_PatternLV::SetScanPID(int pid)
{
    if ( pid < 0 )
        return;
    m_scanPId = pid;
}

unsigned int GX_PatternLV::GetParallelPhysicalAddress() const
{
    return m_parallelPhysicalAddr;
}

unsigned int GX_PatternLV::GetScanPhysicalAddress() const
{
    return m_scanPhysicalAddr;
}

void GX_PatternLV::SetScanPhysicalAddress(unsigned int physicalAddress)
{
    // physical memory address in tester hardware
    m_scanPhysicalAddr = physicalAddress;
}

void GX_PatternLV::SetParallelPhysicalAddress(unsigned int physicalAddress)
{
    // physical memory address in tester hardware
    m_parallelPhysicalAddr = physicalAddress;
}

#if !defined(STAND_ALONE)
int GX_PatternLV::GetScanConfigId() const
{
    return m_scanConfigId;
}

void GX_PatternLV::SetScanConfigId(int id)
{
    m_scanConfigId = id;
}


unsigned int GX_PatternLV::
getNumActiveSites() 
{
    SiteIter siteItr;
    unsigned int numActiveSites = 0;
    for (siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
	if (*siteItr > numActiveSites) 
	    numActiveSites = *siteItr;
    return numActiveSites;

}


//-----------------------------------------------------------------------------
// Return corresponding tester offset(es) for given source offset
//-----------------------------------------------------------------------------
int GX_PatternLV::
GetGenericDestOffset(int src_offset, int& destBeginOffset, int& destEndOffset)
{
    destBeginOffset = src_offset;
    destEndOffset = src_offset;
    return src_offset;
}

//-------------------------------------------------------------------------------------------------------
// Build the pin data lookup table.  This lookup is used in determining the vector data per signal.
//-------------------------------------------------------------------------------------------------------
void GX_PatternLV::BuildPinDataLookup(int signalCount,
                                        UTLSrcPatVarSupport &utlSrcPat,
                                        const GX::ResAllocatorSlice *pResAllocSlice,
                                        std::vector<std::vector<unsigned char > > &DataLU,
                                        std::vector<int> &validPins)
{
    for ( int sigIdx = 0; sigIdx < signalCount; sigIdx++ ) {
        int pgid = validPins[sigIdx];
        std::vector <unsigned int > ltog = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
        int ltog_size = ltog.size();
        if (m_debugPrint) {
            for (int k = 0; k < ltog_size; k++) {
                std::cout << "For SigIdx = " << std::dec << sigIdx << ", pgid = " << pgid << ",  GetLCellIdToGCellIdLookup ltog[" << k << "] = 0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') << ltog[k] << std::endl;
            }
        }

        std::vector<int> vPatData = pResAllocSlice->GetPatternData(pgid); // indexed by GCellId

        DataLU[sigIdx].reserve(vPatData.size());

        for ( unsigned int i = 0; i < vPatData.size(); i++ ) {
            int dataVal = vPatData[i];
            DataLU[sigIdx].push_back((unsigned char)dataVal);
            if (m_debugPrint) {
                std::cout << "   dataLookup[pgid = " << std::dec << pgid << "][gcellid = " << i << "] = " <<  dataVal << std::endl;
            }
        }

        if (m_debugPrint) {
            std::cout << "\n" << std::endl;
        }
    }
    if (m_debugPrint) {
        for (int i = 0 ; i < signalCount; i++) {
            std::vector<unsigned char> dataVal;
            dataVal = DataLU[i];

            std::cout << "Sig pgid = " << std::dec <<  validPins[i] << std::endl;
            for ( unsigned int j = 0; j < dataVal.size(); j++ ) {
                unsigned int value = (unsigned int)dataVal[j];
                std::cout << "  DataLU[" << std::dec << i << "][" << j << "] " << "=" << value << ",  ";
            }
            std::cout << "\n" << std::endl;
        }
    }
}  // end of BuildPinDataLookup()


int GX_PatternLV::
GetValidScanPins(UTLSrcPatVarSupport &utlSrcPat, 
		 std::vector<int>& validScanPins, 
		 UTL::PinML& scanPins,
		 int& largestPgid)
{
    int scanPinCount = 0;
    PinML unfilteredScanPins = utlSrcPat.GetScanPins();
    UTL::PinML interimScanPins;  // will contain filtered scan pins per hardware and NULL pins.
    int interimScanCount = unfilteredScanPins.GetNumPins();;
    
    if ( interimScanCount > 0 ) {
        utl_IPinML iPins;
        utl_IPinMLIter scanPinItr;
        if ( unfilteredScanPins.Valid() ) {
            iPins = UTL_GetInternalPinML(unfilteredScanPins);
            // Disable NULL_PINS and pins not of this hwType
            iPins.SetFilter(GetGXDigitalFilter());
            for ( scanPinItr = iPins.Begin(NO_SITES); !scanPinItr.End() ; scanPinItr++ ) {
                int pgid = (*scanPinItr).GetPgid();
                if ( pgid > largestPgid ) largestPgid = pgid;  // save off for later
                const PinML pin = UTL_GetPinMLFromPgid(pgid);
		validScanPins.push_back(pgid);
		scanPins += pin;
                scanPinCount++;
            }
        }
    }
    return scanPinCount;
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
bool GX_PatternLV::SetupPins(UTLDigitalSlice slice, UTLSrcPatVarSupport &utlSrcPat,
                            std::vector<int> &validPins, std::vector<int> &validScanPins, std::vector<int> &sigIdLookup,
                            std::vector<int> &sigIdxToChannel, int &largestPgid, std::vector<int> &sigIdxToSlot,
                            std::set<int> slotList, LTXC::Core::Resource &patRsrcs, LTXC::Core::Resource &scanRsrcs,
			     const std::vector<int> & pgidToSigIdLookup, std::vector<std::vector<bool>> & segIdxToSigIdxTable)
{
    bool bHasScan = false;
    UTL::PinML patPinML = m_patLV.GetPins();
    UTL::PinML patternPins;        // Will contain the filtered pins when done.
    utl_IPinMLIter pinItr;
    int sigId = -1;
    GX_PatMemHwAccess pMemAcc;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    if ( patPinML.Valid() ) {
        utl_IPinML ipins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        ipins.SetFilter(GetGXDigitalFilter());
        patRsrcs += ipins.GetFilteredTesterBusResource();

        // TODO: disable SIG_IDs for all pins of specified segments
        for (LTXC::Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr) {
            Core::Resource rsrcSeg(segItr.getFirstResourceItem().getRegisterBus().getRsrcId()); // all resources of current segment
            reg.setResource(rsrcSeg);
            pMemAcc.disableSigIDRegister(reg);
        }

        // Look at the first instance of each pin for current GX HW type. Only one instance for each pin represented with utl_IPinML.
        for ( pinItr = ipins.Begin(NO_SITES); !pinItr.End(); pinItr++ ) {
            const utl_PinSRec& pinRec = (*pinItr);

            int pgid = (*pinItr).GetPgid();
            largestPgid = (pgid > largestPgid) ? pgid : largestPgid;
            validPins.push_back(pgid);
            PinML pin = UTL_GetPinMLFromPgid(pgid);
            patternPins += pin;
#if 0
            std::cout << "patternPins pgid = " << std::dec << pgid << std::endl;
#endif
            // Save off slot encountered for this pin.
            int channel = pinRec.GetBoardChannel(); // only the first one - could be more sites
            int slot = pinRec.GetBoardSlot();        // only the first one - could be more sites
            slotList.insert(slot);
            sigId = (pgidToSigIdLookup.size() > 0) ? pgidToSigIdLookup[pgid] : -1;

            char errMsg[1024];
            if ( (sigId > LTXC::PHX_GX1::SEG1::STG::SIG_ID_ID) || (sigId == -1) ) {
                if ( sigId == -1 )
                    sprintf(errMsg, "No valid signal id provided by Resource Allocator for pgid %d.\n", pgid);
                if (sigId > LTXC::PHX_GX1::SEG1::STG::SIG_ID_ID)
                    sprintf(errMsg, "Signal ID (%d) is greater than maximum value allowed (%d).\n", sigId, LTXC::PHX_GX1::SEG1::STG::SIG_ID_ID);
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                return false;
            }

            utl_IPinML iPin = UTL_GetInternalPinML(pin);
            iPin.SetFilter(GetGXDigitalFilter());
            const Core::Resource sigRsrc(iPin.GetFilteredTesterBusResource());
            for (LTXC::Core::SegmentRsrcIter segItr(sigRsrc); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                pMemAcc.setSigIDRegister(reg, m_dataRatio, sigId);
            }

            sigIdLookup.push_back(pgid);
            //std::cout << "SetupPins(): SigId[" << (sigIdLookup.size() - 1) << "] = " << pgid << std::endl;
            sigIdxToChannel.push_back(channel);
            sigIdxToSlot.push_back(slot);
        } // all pins


	// Fill std::vector<std::vector<bool>> & segIdxToSigIdxTable
	std::map <unsigned int, unsigned int> SegIdToSegIdx;
	int segIdx = 0;
	LTXC::Core::SegmentRsrcIter segItr(patRsrcs);
	for (; !segItr.atEnd(); ++segItr, segIdx++) {
	    SegIdToSegIdx[segItr.getFirstResourceItem().getRegisterBus().getUid()] = segIdx;
	}
	segIdxToSigIdxTable.resize(segItr.numItems(), std::vector<bool>(validPins.size()));
	utl_IPinML ipins_2 = UTL_GetInternalPinML(patternPins);
	for ( pinItr = ipins_2.Begin(); !pinItr.End(); pinItr++ ) {
	    const utl_PinSRec& pinRec = (*pinItr);
	    segIdxToSigIdxTable[SegIdToSegIdx[pinRec.GetTesterBusResourceItem().getRegisterBus().getUid()]][pinRec.GetPinIndex()] = true;
	}

        if ( m_debugPrint ) {
            int size = validPins.size();
            std::cout << "Valid pins from SetupPins(): " << std::endl;
            for ( int j = 0; j < size; j++ ) {
                std::cout << "  pgid[" << j << "] = " << validPins[j] << " sigIdLookup[" << j << "] = " << sigIdLookup[j] << std::endl;
            }
            if ( size == 0 ) {
                std::cout << "  No valid pins from SetupPins() " << std::endl;
            }
        }
    }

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

    GX_ScanSetup *scanSetup = NULL;
    if ( bHasScan ) {
        scanSetup = GX_ScanSetup::getScanSetup(m_scanConfigId);

        if ( scanSetup ) {
            scanSetup->Execute();
        }
    }
    
    scanPinCount = GetValidScanPins(utlSrcPat, validScanPins,scanPins, largestPgid);
    if (scanPinCount > 0) {
	// Now use completely filtered pins to obtain resources for use later.
	utl_IPinML iPins = UTL_GetInternalPinML(scanPins);
	scanRsrcs = iPins.GetFilteredTesterBusResource();
    }
    bHasScan = (scanPinCount > 0) ? true : false;  // did we filter all the pins out or not?
    return bHasScan;
}  // end of SetupPins

//-------------------------------------------------------------------------------------------------------
// Build the Local vector Id to Gwid Lookup table.  The workspace now contains lvectorid information.
//-------------------------------------------------------------------------------------------------------
bool GX_PatternLV::BuildLVectorIdToGwidLookup(std::vector<unsigned int> &vectorIdToGwidLookup, UTLSrcPatVarSupport &utlSrcPat)
{
    bool status = false;
    vectorIdToGwidLookup.clear();
    std::vector<int> ltogvectorids = utlSrcPat.GetLVectorIdToVectorIdLookup();
    int *buf = &ltogvectorids[0];
    int num = ltogvectorids.size();
    if ( num > 0 ) {
        status = true;
        vectorIdToGwidLookup.resize(num);
        int ii;
        for ( ii = 0; ii < num; ii++ ) {
            UTLVectorIdSupport vectorID(buf[ii]);
	    if (m_dataRatio == 1) {
		UTLGWidSupport gwidID(vectorID.GetGWid());
		vectorIdToGwidLookup[ii] = gwidID.GetID();
	    }
	    else {
		UTLGWidSupport dgwidID(vectorID.GetDomainGWid());
		vectorIdToGwidLookup[ii] = dgwidID.GetID();
	    }
        }
    }
    if ( m_debugPrint ) {
        int lookup_size = vectorIdToGwidLookup.size();
        std::cout << "Building LVectorIdToGwid Lookup table with  " << num << " entries." << std::endl;
        for ( int q = 0; q < lookup_size; q++ ) {
            std::cout << q << ")" << " vectorIdToGwidLookup[lvector = " << q << " ] = gwid  0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') << vectorIdToGwidLookup[q] << std::endl;
        }
    }
    return status;
}  // end of BuildLVectorIdToGwidLookup

namespace {
    int testMode = 0; // 0 = do normal, 1 = force serial, 2 = force threaded.
    class GXLoader : public LTXC::Cosmos::FutureData {
    public:

	GXLoader(const Core::Resource &rsrc, 
		 unsigned int startAddr,
		 const std::vector<std::vector<unsigned int> > & vBuf, 
		 const std::vector<std::vector<unsigned int> >& blockCompressedSize, 
		 const std::vector<bool> & signalsToLoad,
		 int signalCount, 
		 int currentBlock, 
		 bool dmaUsed,
		 bool isScan,
		 const std::vector<int> & validScanPins,
		 const std::vector<int> & pgidToSigIdLookup,
		 const std::vector<unsigned int > & SSPinsToValidScanPins);
	virtual void UserCode();
	void CheckForErrors();
    private:
	const Cosmos::BitMask sites;
	const Core::Resource Rsrc;
	unsigned int StartAddr;
	const std::vector<std::vector<unsigned int> > & VBuf;
	const std::vector<std::vector<unsigned int> >& BlockCompressedSize;
	const std::vector<bool> & SignalsToLoad;
	int SignalCount;
	int CurrentBlock;
	bool DmaUsed;
	bool IsScan;
	const std::vector<int> & ValidScanPins;
	const std::vector<int> & PgidToSigIdLookup;
	std::vector<unsigned int > ScanSetupPins;
	std::vector<unsigned int > ScanSetupPinToValidScanPin;
	~GXLoader(); 				// Only deletable by base class destroy method
	GXLoader(const GXLoader&);		// Disable
	GXLoader &operator=(const GXLoader&);	// Disable
    };

    GXLoader::
    GXLoader(const Core::Resource &rsrc, 
	     unsigned int startAddr,
	     const std::vector<std::vector<unsigned int> > & vBuf, 
	     const std::vector<std::vector<unsigned int> >& blockCompressedSize, 
	     const std::vector<bool> & signalsToLoad,
	     int signalCount,
	     int currentBlock, 
	     bool dmaUsed,
	     bool isScan,
	     const std::vector<int> & validScanPins,
	     const std::vector<int> & pgidToSigIdLookup,
	     const std::vector<unsigned int > & SSPinsToValidScanPins) :
	FutureData(), sites(rsrc.getSites()),
	Rsrc(rsrc),
	StartAddr(startAddr),
	VBuf(vBuf),  
	BlockCompressedSize(blockCompressedSize), 
	SignalsToLoad(signalsToLoad),
	SignalCount(signalCount),
	CurrentBlock(currentBlock), 
	DmaUsed(dmaUsed),
	IsScan(isScan),
	ValidScanPins(validScanPins),
	PgidToSigIdLookup(pgidToSigIdLookup),
	ScanSetupPinToValidScanPin(SSPinsToValidScanPins)
    {
    }

    GXLoader::
    ~GXLoader()
    {
    }

    void GXLoader::
    UserCode()
    {
	Core::SiteHelper siteHelper(sites);
	GX_PatMemHwAccess pMemAcc;
        pMemAcc.loadCompressedStreamToPatMemory(Rsrc, 
						StartAddr, 
						VBuf, 
						BlockCompressedSize, 
						SignalsToLoad, 
						SignalCount, 
						CurrentBlock, 
						DmaUsed, 
						IsScan, 
						ValidScanPins, 
						PgidToSigIdLookup, 
						ScanSetupPinToValidScanPin);

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setResource(Rsrc);
	pMemAcc.waitLoadCompressedStreamToPatMemory(reg);
    }

    void GXLoader::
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

    class GXThreadedLoader { 
    public:
	GXThreadedLoader();
        void initLoader(const Core::Resource &rsrc);
	void waitForDone();
	void triggerStart(const Core::Resource &rsrc, 
			  unsigned int startAddr,
			  const std::vector<std::vector<unsigned int> > & vBuf, 
			  const std::vector<std::vector<unsigned int> >& blockCompressedSize, 
			  const std::vector<std::vector<bool>> & segIdxToSigIdxTable,
			  int signalCount, 
			  int currentBlock, 
			  bool dmaUsed,
			  bool isScan,
			  const std::vector<int> & validScanPins,
			  const std::vector<int> & pgidToSigIdLookup,
			  const std::map<unsigned int, std::vector<unsigned int > > & segScanSetupPins,
			  const std::map<unsigned int, std::vector<unsigned int > > & segSSPinsToValidScanPinsMap);

    private: 
	GXThreadedLoader(const GXThreadedLoader&); // Disallow copies of any kind.
	GXThreadedLoader &operator=(const GXThreadedLoader&);

	typedef Cosmos::ManagedObjectVector<GXLoader> ThreadTable;
	ThreadTable m_thread_objs;
    };

    GXThreadedLoader::GXThreadedLoader()
    {
	if(GX_PatternLV::m_singleThreadPatLoad) {
	    testMode = 1;
	}
	if (testMode)
	    std::cout << "GXThreadableLoader forced to:"
		      << ((testMode == 1) ? "Serial" : "Threaded")
		      << ", mode :" << pthread_self() << std::endl;
    }

    void GXThreadedLoader::waitForDone() {
	Cosmos::MicroSecDelay timOut(500000);
	for(ThreadTable::const_iterator itr(m_thread_objs.begin()), etr(m_thread_objs.end()); itr != etr; ++itr)
	    (*itr)->waitForDone(timOut);
	for(ThreadTable::const_iterator itr(m_thread_objs.begin()), etr(m_thread_objs.end()); itr != etr; ++itr)
	    (*itr)->CheckForErrors();
	m_thread_objs.clear();
    }

    void GXThreadedLoader::triggerStart(const Core::Resource &rsrc, 
					unsigned int startAddr, 
					const std::vector<std::vector<unsigned int> > & vBuf, 
					const std::vector<std::vector<unsigned int> >& blockCompressedSize, 
					const std::vector<std::vector<bool>> & segIdxToSigIdxTable,
					int signalCount, 
					int currentBlock, 
					bool dmaUsed,
					bool isScan,
					const std::vector<int> & validScanPins,
					const std::vector<int> & pgidToSigIdLookup,
					const std::map<unsigned int, std::vector<unsigned int > > & segScanSetupPinsMap,
					const std::map<unsigned int, std::vector<unsigned int > > & segSSPinsToValidScanPinsMap)
    {
	bool forceSerial(testMode == 1);
	if (testMode == 2) forceSerial = false;

	LTXC::Core::SegmentRsrcIter segItr(rsrc);
	Cosmos::FutureData::ThreadPool::Reserve(segItr.numItems());
	GXLoader *ptr;
	int segIdx = 0;
	for (; !segItr.atEnd(); ++segItr, ++segIdx ) { // for each segment resource
	    std::vector<unsigned int > scanSetupPins;
	    std::vector<unsigned int > &scanSetupPinsRef = scanSetupPins;
	    std::vector<unsigned int > SSPinsToValdScanPins;
	    std::vector<unsigned int > &SSPinsToValdScanPinsRef = SSPinsToValdScanPins;
	    int SegPinCount = signalCount;
	    
	    if ( isScan ) {
		unsigned int segId = (*segItr).getRegisterBus().getUid();
		std::map<unsigned int, std::vector<unsigned int > >::const_iterator siter = segSSPinsToValidScanPinsMap.find(segId);
		if(siter != segSSPinsToValidScanPinsMap.end()) {
		   SSPinsToValdScanPinsRef = siter->second;
		   SegPinCount = SSPinsToValdScanPinsRef.size();
		}
	    }
	    ptr = new GXLoader(segItr.getFirstResourceItem(), startAddr, vBuf, blockCompressedSize, segIdxToSigIdxTable[segIdx], SegPinCount, currentBlock, dmaUsed, isScan, validScanPins, pgidToSigIdLookup, SSPinsToValdScanPinsRef);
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


#if defined(DEBUG_MISMATCH_ACROSS_SLOT_AND_SEGMENT)

#if !defined(STAND_ALONE)
#include "XDB/Phoenix/derived/registers/THCTL.h"
#endif

bool CheckAndFlagPatternLoadErrors(Core::Resource& patRsrcs, UTLSrcPatVarSupport& utlSrcPat, unsigned int startAddr, int currentBlock)
{
    bool status = true;

    const unsigned int ADDR_DCP_DBG_HDR_CTR = 0x758;
    const unsigned int ADDR_DCP_DBG_WD_CRC  = 0x760;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    bool first_seg = true;
    std::string first_seg_res_name;
    unsigned int first_seg_DAT_DCP_DBG_HDR_CTR = 0, first_seg_DAT_DCP_DBG_WD_CRC = 0;
    for (LTXC::Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr) {
        Core::Resource rsrc(segItr.getFirstResourceItem());
        reg.setResource(rsrc);
        unsigned int seg_DAT_DCP_DBG_HDR_CTR = reg.read(ADDR_DCP_DBG_HDR_CTR);
        unsigned int seg_DAT_DCP_DBG_WD_CRC  = reg.read(ADDR_DCP_DBG_WD_CRC );
        if (first_seg == true) {
            first_seg = false;
            first_seg_res_name = rsrc.getName();
            first_seg_DAT_DCP_DBG_HDR_CTR = seg_DAT_DCP_DBG_HDR_CTR;
            first_seg_DAT_DCP_DBG_WD_CRC  = seg_DAT_DCP_DBG_WD_CRC;
        }
        else if ((first_seg_DAT_DCP_DBG_HDR_CTR != seg_DAT_DCP_DBG_HDR_CTR) || (first_seg_DAT_DCP_DBG_WD_CRC  != seg_DAT_DCP_DBG_WD_CRC )) {
            status = false;
            // Generate trigger on THCTL for scope / analyzer
            Core::Resource thctl_rsrc("_Slot30[0]");
            reg.setResource(thctl_rsrc);
            reg.write(LTXC::THCTL::SEG0::CPIN::SEG0_STATU, 1);
            // Breakpoint at the failing condition
            std::stringstream BPText;
            BPText << "Mismatch detected for Pattern: " << utlSrcPat.GetName() << ", currentBlock: " << currentBlock << ", startAddr: " << startAddr
                   << ", (first_seg_DAT_DCP_DBG_HDR_CTR: " << std::hex << first_seg_DAT_DCP_DBG_HDR_CTR << std::dec << "== seg_DAT_DCP_DBG_HDR_CTR: " << std::hex << seg_DAT_DCP_DBG_HDR_CTR << std::dec << ") = " << bool(first_seg_DAT_DCP_DBG_HDR_CTR == seg_DAT_DCP_DBG_HDR_CTR)
                   << ", (first_seg_DAT_DCP_DBG_WD_CRC : " << std::hex << first_seg_DAT_DCP_DBG_WD_CRC  << std::dec << "== seg_DAT_DCP_DBG_WD_CRC : " << std::hex << seg_DAT_DCP_DBG_WD_CRC  << std::dec << ") = " << bool(first_seg_DAT_DCP_DBG_WD_CRC  == seg_DAT_DCP_DBG_WD_CRC )
                   << ", first_seg_rsrc = " << first_seg_res_name << ", seg_rsrc = " << rsrc.getName()
                   << std::endl;
            void EV_BreakPoint(const char *name);
            EV_BreakPoint(BPText.str().c_str());
        }
    }
    return (status);
}

#endif


void GX_PatternLV::
UpdateGlobalMapping(GX::ResAllocatorSlice* pResAllocSlice, UTLSrcPatVarSupport utlSrcPat)
{
    // update the global LTSA mapping 
    int numPins  = pResAllocSlice->GetNumPins();
    for (int pgid = 0; pgid < numPins; pgid++) {
        if (pResAllocSlice->ValidPin(pgid)) {
            std::vector<unsigned int> ltog = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
            std::map<int, int> cellidToTS;
            const std::vector<int>& globalCellIdtoTS = pResAllocSlice->GetPatternData(pgid);

            std::vector<unsigned int>::iterator cellidIter;
            for (cellidIter = ltog.begin(); cellidIter != ltog.end(); cellidIter++) {
                unsigned int gcellidv = *cellidIter;
                UTLGCellSupport gcellid(gcellidv);
                int cellid = gcellid.GetCellId();
                cellidToTS[cellid] = globalCellIdtoTS[cellid];
            }
            m_LTSAMapping[pgid] = cellidToTS;
        }
    }
        

    // update the period timeset mapping 
    std::vector<int> periodTSMapping = pResAllocSlice->GetGlobalTimesets();

    std::vector<unsigned int> gwids = utlSrcPat.GetLGWidToGWidLookup();
    std::vector<unsigned int>::iterator gwidIter;
    for (gwidIter = gwids.begin(); gwidIter != gwids.end(); gwidIter++) {
        UTLGWidSupport gwidID(*gwidIter);
        unsigned int gwidIdx = gwidID.GetCellId();
        if (gwidIdx >= 0 && gwidIdx < periodTSMapping.size()) 
            m_periodTSMapping[gwidIdx] = periodTSMapping[gwidIdx];
    }

    // update the pattern select mapping
    std::vector<int> patternSelMapping = pResAllocSlice->GetPatSelectAddr();
    std::vector<unsigned int> pSel = utlSrcPat.GetLPSelIdToPSelIdLookup(); 

    std::vector<unsigned int>::iterator pSelIter;
    for (pSelIter = pSel.begin(); pSelIter != pSel.end(); pSelIter++) {
         UTLPatSelectSupport utlPatSel(*pSelIter);
         unsigned int pSelIdx = utlPatSel.GetPatSelIdIndex();
        if (pSelIdx >= 0 && pSelIdx < patternSelMapping.size()) 
            m_patSelectMapping[pSelIdx] = patternSelMapping[pSelIdx];
    }
}


bool GX_PatternLV::
GlobalMappingModified(GX::ResAllocatorSlice* pResAllocSlice)
{
    bool mapping_modified = false;
    int numPins = pResAllocSlice->GetNumPins();
    if (m_LTSAMapping.size()==0 && numPins > 0)
        mapping_modified = true;
    // check LTSA mapping
    
    if (mapping_modified == false) {
        std::map<int, std::map<int, int>>::iterator localIter;
        for (localIter = m_LTSAMapping.begin(); localIter != m_LTSAMapping.end() && mapping_modified == false; localIter++) {
            int pgid = localIter->first;
            if (pResAllocSlice->ValidPin(pgid) == false)
                continue;
            const std::vector<int>& globalPinMap = pResAllocSlice->GetPatternData(pgid);
            std::map<int, int>& pinMap = localIter->second;
            for (std::map<int, int>::iterator localPinIter = pinMap.begin(); localPinIter != pinMap.end() && mapping_modified == false; localPinIter++){
                int cellid = localPinIter->first;
                if ((cellid > globalPinMap.size()  || localPinIter->second != globalPinMap[cellid]))
                    mapping_modified = true;
            }
        }
    }

    // check PeriodTS maping
    if (mapping_modified == false) {
        std::vector<int> globalTsMap = pResAllocSlice->GetGlobalTimesets();
        mapping_modified = MappingModified<int>(m_periodTSMapping, globalTsMap);
    }

    // check PatSelect maping
    if (mapping_modified == false) {
        const std::vector<int>& globalPSelMap = pResAllocSlice->GetPatSelectAddr();
        mapping_modified = MappingModified<int>(m_patSelectMapping, globalPSelMap);
    }


    
    return mapping_modified;
}


//-------------------------------------------------------------------------------------------------------
// Called from GX_Pattern::Load for each slice of the pattern.
//-------------------------------------------------------------------------------------------------------
bool GX_PatternLV::LoadSlice(UTLDigitalSlice slice, bool completeLoad)
{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::Pat_LoadSlice);
    if (m_validData == false)
        return false;

    m_timeLoadVecData = 0.0;
    m_timeLoadOpCodes = 0.0;
    m_timeLoadScanData = 0.0;
    utl_HWAttr hwType = GetGXDigitalFilter();

    char errMsg[ERR_MESSAGE_LEN];
    bool status = true;
    if ( m_loaderStatus & GX_InitialLoad )
        completeLoad = true;
    else
        completeLoad = false;

    SitesContext sitesContext(LOADED_SITES_TYPE);
    GX_Pattern* gxpat = GetParent();
    if (gxpat == NULL) return false;
    if (gxpat->TranslationFailed()) return false;


    UTLPatternSupport utlPat = m_patLV.GetParent();
    UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();

        // get data lookup table from WFCompiler
        int namespaceId = utlPat.GetPatternNameSpace().GetID();
        GX::ResAllocatorManager *pResAllocMgr = GX::ResAllocatorManager::instance();
        GX::ResAllocator *pResAlloc = (pResAllocMgr != NULL) ? pResAllocMgr->GetResourceAllocator(namespaceId) : NULL;
        GX::ResAllocatorSlice *pResAllocSlice = (pResAlloc != NULL) ? pResAlloc->GetSlice(slice) : NULL;
        if ( !pResAllocSlice ) {
            sprintf(errMsg, "Unable to load pattern '%s'. Internal error obtaining data SetupPinsLookup table from WFCompiler.", utlSrcPat.GetName().c_str());
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return false;
        }


    bool forceReload = (utlPat.GetPatternStatus() && UTL_PAT_FORCE_RELOAD);
    bool patternStale = (m_loaderStatus & GX_StaleVectors);
    bool transCountModified = (pResAllocSlice->GetPatternDataTransactionCount() != m_PatternLoadTransactionCount);
    if ( forceReload || patternStale || transCountModified) {

        // update the pattern transaction count
        m_PatternLoadTransactionCount = pResAllocSlice->GetPatternDataTransactionCount();

        // possbile global mapping change, check to see if a reload is required
        if (forceReload == false && patternStale == false && GlobalMappingModified(pResAllocSlice) == false) {
            return true;
        }

        if (transCountModified) {
            completeLoad = true;
            m_loaderStatus = GX_InitialLoad;
        }

        UpdateGlobalMapping(pResAllocSlice, utlSrcPat);
        
        UTLInstrVarCacheObj enableInstrVarCache(&m_patLV);
        UTLSrcPatVarCacheObj enableSrcVarCache(&utlSrcPat);

	Cosmos::CpuTickTime startVectorTime;

        if ( m_debugPrint || m_printAddrOnly ) {
            std::cout << "Loading pattern " << utlSrcPat.GetName() << std::endl;
        }

        UTL_PatternStatusFlags pat_status = utlPat.GetPatternStatus();
        if ( pat_status & UTL_PAT_GWID_OUT_OF_SYNC ) {
            sprintf(errMsg, "Unable to load pattern '%s'. Changes to global resources (such as editing OXBI cells in the Pattern Group Waveform Table) have been made to the pattern.  Please save all changes, unload the test program, recompile the pattern, and reload.", utlSrcPat.GetName().c_str());
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return false;
        }

        // get register object from current hardware context for this CPU thread,
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        std::vector<int> validPins;      // sig index yields pgid for patternPins - built during filtering
        std::vector<int> sigIdLookup;    // index by pgid yields sigId
        std::vector<int> validScanPins;  // the pgid equivalent of scanPins - built during filtering
        std::vector<int> sigIdxToChannel;  // a sig index yields an equivalent hardware channel
        std::vector<int> sigIdxToSlot;     // a sig index yields an equivalent board number
        std::set<int> slotList;            // which slots are we looking at
	// for each segment, a table of binaries will tell if a pin(one of the validPins) with sigIdx is on the segment
	std::vector<std::vector<bool>> segIdxToSigIdxTable;
 
        int largestPgid = 0;

        int numBlocks =  utlSrcPat.GetNumDigitalSliceBlocks(slice, UTL_NormalBlk);

        Core::Resource patRsrcs = Core::ResourceManager::Reference().getNullResource();
        Core::Resource scanRsrcs = Core::ResourceManager::Reference().getNullResource();

        const std::vector<int> &pgidToSigIdLookup = GX::ResAllocatorManager::instance()->GetPgidToSignalIdVector();
        bool bHasScan = SetupPins(slice, utlSrcPat, validPins, validScanPins, sigIdLookup, sigIdxToChannel, largestPgid, sigIdxToSlot, slotList, patRsrcs, scanRsrcs, pgidToSigIdLookup, segIdxToSigIdxTable);
        std::vector< int > pgidToScanPinIndex(largestPgid + 1, -1);
        if ( validPins.size() == 0 ) {
            ResetLoaderStatus(GX_PatternStale);
            SetLoaderStatus(GX_PatternLoaded);
            ResetForcePatternReloadFlags();
            return 1;
        }

        // setup segments to be processed Eventually create threads would go here
        for (LTXC::Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr) {
            LTXC::Core::Resource rsrc(*segItr);
            int slot = rsrc.getSlotId();
            slotList.insert(slot);
        }


        int blockVectorCount = utlPat.GetVectorBlockSize();
        if ( blockVectorCount > GX_STGPAT::VLD_STREAM_UNCOMPRESSED_PV_ENUM::MAX_VEC_LEN ) {
            sprintf(errMsg, "Unable to load pattern '%s'. Number of block vector count <%d> exceeds max <%d> allowed.", utlSrcPat.GetName().c_str(), blockVectorCount, GX_STGPAT::VLD_STREAM_UNCOMPRESSED_PV_ENUM::MAX_VEC_LEN); //SPR 161389
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return false;
        }
        int compressedDataSize = 0;
        bool loadCompressedData = true;

        int currentBlock = 0;
        int sigIdx;

        if ( m_blockBackgroundIds.size() == 0 )  { //if this is a first time loading
            m_blockBackgroundIds.resize(numBlocks);
        }

        int scanPinCount = validScanPins.size();

        unsigned int signalCount = validPins.size();
        // In a compressed file, each is variable-length record. So we need to store pin compressed data size for each data block.
        std::vector<std::vector<unsigned int> > blockCompressedSize(signalCount, std::vector<unsigned int>(numBlocks)); // indexed by [SigIndex][BlockNum]

        if ( sigIdLookup.size() > 0 )
        {
            if ( !BuildParallelGwidTable(validPins, pResAllocSlice, utlSrcPat) )
                return false;
        } else {
            sprintf(errMsg, "Problems encountered in \"LoadSlice\" SignalID lookup table is empty.");
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return false;
        }

        // build tset and vector data lookup tables
        int largestPinDefined = 0;
        std::vector<std::vector<unsigned char > > DataLU;
        DataLU.resize(signalCount);
        BuildPinDataLookup(signalCount, utlSrcPat, pResAllocSlice, DataLU, validPins);

        // Build local vector ids to Gwid lookup table. Thus,  we can get tset and psel from WFCompiler through GWID.
        std::vector<unsigned int> vectorIdToGwidLookup;
        status = BuildLVectorIdToGwidLookup(vectorIdToGwidLookup, utlSrcPat);
        if ( status == false ) {
            sprintf(errMsg, "Unable to load pattern '%s'. Problems building local vector to gwid lookup table.\n", utlSrcPat.GetName().c_str());
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return false;
        }

        m_blockBackgroundIds[0]=0; //by default

        // keep track of start vector number. Each PV data packet occupied 64 32-bit space in 64-bit SODIM M contains
        // 8 vectors for 64 pins.
        unsigned int startAddr = (m_parallelPhysicalAddr / 64) * 8;
        unsigned int origStartAddr = startAddr;

	std::vector< std::vector <short> > unCompBlockVectorData(largestPgid + 1);

        // Set DCMP_CSR mode register for parallel pattern load
        for (LTXC::Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr) {
            GX_PatMemHwAccess pMemAcc;
            Core::Resource rsrc(segItr.getFirstResourceItem());
            reg.setResource(rsrc);
            int mode = STGPAT_DCMP_CSR_MODE_ENUM::PAR_MODE;
            pMemAcc.setModeRegister(reg, mode);

            if ( m_dmaUsed ) {
               pMemAcc.setDmaDCMPRegister(reg);
            }
        }

	GXThreadedLoader threaded_loader;

        const int headerLength = 2;  // 2 int16 = 32 bits
	bool useVBuf1 = false;
	std::vector<std::vector<unsigned int>> vBuf1(signalCount, std::vector<unsigned int>(blockVectorCount + headerLength));
	std::vector<std::vector<unsigned int>> vBuf2(signalCount, std::vector<unsigned int>(blockVectorCount + headerLength));

        for ( int currentBlock = 0; currentBlock < numBlocks; currentBlock++ ) {
            if ( m_debugPrint || m_printAddrOnly )
                std::cout << "Loading parallel pattern = " << m_patLVId << " block(" << currentBlock << ") at memory location " << std::dec << startAddr << std::endl;

            bool loadBlock = true;
            if ( completeLoad == false )
                loadBlock = utlSrcPat.IsBlockDirty(currentBlock);

            int numVecs = utlSrcPat.GetDigitalSliceBlockSize(slice, currentBlock, UTL_NormalBlk);

            if ( loadBlock && (signalCount > 0) ) {

                const char *pinName = NULL;
                for ( sigIdx = 0; sigIdx < signalCount; sigIdx++ ) {
                    // read all the data and filter it later on if we want to skip any
                    int bufferSize = blockVectorCount;
                    std::vector<int16_t> dataBuffer;
                    dataBuffer.resize(bufferSize + headerLength);
                    dataBuffer[0] = 0;
                    dataBuffer[1] = 0;
                    int pgid = validPins[sigIdx];
                    pinName = utlSrcPat.GetPinName(pgid);

                    //=========== Read pin data - the vertical stripes of vector data ============//
                    // if compressed data is returned, numDataBytes represents compressed data size
                    int numDataBytes = utlSrcPat.GetVectorData(currentBlock, UTL_NormalBlk, pgid, &dataBuffer[headerLength], bufferSize, loadCompressedData, completeLoad);
                    if ( loadCompressedData ) {
                        compressedDataSize = numDataBytes;
                        blockCompressedSize[sigIdx][currentBlock] = compressedDataSize;
                    }
                    if ( numDataBytes == -1 ) {
                        sprintf(errMsg, "Problems encountered in \"LoadSlice\" where there may be an invalid block number, invalid pin, or the buffer may be too small.");
                        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                        return false;
                    }

                    // uncompressed data for debug
                    std::vector<int16_t>& uncompDataBuffer = unCompBlockVectorData[pgid];
		    if (bufferSize+headerLength > uncompDataBuffer.size())
                    uncompDataBuffer.resize(bufferSize+headerLength);
                    uncompDataBuffer[0] = 0;
                    uncompDataBuffer[1] = 0;
                    if ( GX_PatternLV::m_debugDumpVld) {
                        uncompDataBuffer[0] = 0;
                        uncompDataBuffer[1] = 0;
                        // Get uncompressed data for debugging. The compressed data from pattern compiler is little endian.
                        int numVectorData = utlSrcPat.GetVectorData(currentBlock, UTL_NormalBlk, pgid, &uncompDataBuffer[headerLength], bufferSize, false, completeLoad);
                        uncompDataBuffer[0] = numVectorData;
                    }

                    PinML pin = UTL_GetPinMLFromPgid(pgid);
                    utl_IPinML iPin = UTL_GetInternalPinML(pin);
                    iPin.SetFilter(GetGXDigitalFilter());
                    const LTXC::Core::Resource sigRsrc(iPin.GetFilteredTesterBusResource());

                    GX_ucVld cmprsVld(GX_STGPAT::END_STRM_KW, startAddr, sigRsrc);

                    //======================== Load Pin Data to HW ================ClearBlockDirty========//
                    if ( sigIdLookup.size() > 0 ) {
                        // load compressed pin vector data
                        /* STGPAT Compressed Data Block Format
                        ||<---------------- 32 bits --------------->||
                        ||--Frame Header (0xDC0DE) + ID (12bits)---||
                        ||---Packet Length (24 bits) + CRC8---------|| already in compressed data
                        ||-----------Token-Data Word #1-------------||
                        ||-----------Token-Data Word #2-------------||
                        ||-----------Token-Data Word #3-------------||
                        ||-----------..................-------------||
                        ||-----------Token-Data Word #n-------------|| pad zero to make it aligned at 32-bit boundary
                        ||----------------CRC 32--------------------|| already in compressed data
                         */
                        // allocate and initialize memory for vector load buffer
                        
			unsigned int *buf;
			if(useVBuf1) {
			    buf = &vBuf1[sigIdx][0];
			}
			else {
			    buf = &vBuf2[sigIdx][0];
			}
                        unsigned int numUINT32 = 1 + (blockCompressedSize[sigIdx][currentBlock] / 4 + 1);
                        memset(buf, 0, numUINT32 * sizeof(unsigned int));
                        unsigned int *vLoadBuf = buf;

                        // Frame Header(bits[31-12]) + SigID/ScanId (bits[11-0]) - build as Big Endian to conform. 0x??e?oddc
                        unsigned int temp = (GX_STGPAT::COMPRESSED_VECTR_LOAD_ENUM::COMPRESSED_VLD_FRAME_HEADER << GX_STGPAT::COMPRESSED_VECTR_LOAD_ENUM::SIGNAL_ID_LEN) + pgidToSigIdLookup[pgid];
                        *buf = (0 | ((temp & 0xff) << 24) | ((temp & 0xff00) << 8) | ((temp & 0xff0000) >> 8) | ((temp >> 24 ) & 0xff));

                        // Token-Data Word for compressed vector data
                        buf++;
                        memcpy(buf, &dataBuffer[headerLength], blockCompressedSize[sigIdx][currentBlock]);

                        if ( GX_PatternLV::m_debugDumpVld ) {
                            cmprsVld.dumpCmprsdVld((unsigned char*)vLoadBuf, blockCompressedSize[sigIdx][currentBlock] + 4);

                            // uncompressed data for debug.
                            int numVectorData = unCompBlockVectorData[pgid][0];
                            if ( numVectorData <= 0 ) {
                                numVectorData = 0x2000;
                            }
                            short* unCompBuf = unCompBlockVectorData[pgid].data();
                            cmprsVld.dumpUnCompVld((short*)unCompBuf, pgid, sigIdx, pinName,
                                    utlSrcPat, namespaceId, slice);
                        }

                        // print compressed pin data of all STGPATS for current digital slice.
			if ( m_debugPrint ) {
			    for ( LTXC::Core::SegmentRsrcIter segItr(sigRsrc); !segItr.atEnd(); ++segItr ) { // for each segment resource
				const utl_PinSRec& pinRec = UTL_GetPinRecFromPgid(pgid, (UTL::SITE)(segItr.getSiteId()));
				std::cout << "\tSite = " << segItr.getSiteId() << ", Slot = " << segItr.getSlotId() <<
				    ", Rsrc = " << pinRec.GetPinName() << ".site" << segItr.getSiteId() <<
				    ", Segment = " << segItr.currIndex() <<
				    ", compressed data size = " << std::dec << blockCompressedSize[sigIdx][currentBlock] << " bytes" << std::endl;

				int where = 0;
				unsigned int temp = 0;
				unsigned char* datPtr = (unsigned char*)vLoadBuf;
				while ( where < (blockCompressedSize[sigIdx][currentBlock] + 4) ) {
				    for ( int ii = 0; ii < sizeof( unsigned int); ++ii ) {
					temp <<= 8;
					temp |= datPtr[where];
					++where;
				    }
				    std::cout << " 0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') << temp;
				    temp = 0;
				}
				std::cout << std::endl;
			    }
			}
                    } else {
                        sprintf(errMsg, "Problems encountered in \"LoadSlice\" SignalID lookup table is empty.");
                        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                        return false;
                    } // end of sigIdLookup size checking
                } // end of looping each pin
		threaded_loader.waitForDone();
#if defined(DEBUG_MISMATCH_ACROSS_SLOT_AND_SEGMENT)
                // Check for mismatch in CRC across slot/segment
                CheckAndFlagPatternLoadErrors(patRsrcs, utlSrcPat, startAddr, currentBlock);
#endif
		std::map<unsigned int, std::vector<unsigned int > > segScanSetupPins;
		std::map<unsigned int, std::vector<unsigned int > > segSSPinsToValidScanPins;
		if(useVBuf1) {
		    threaded_loader.triggerStart(patRsrcs, startAddr, vBuf1, blockCompressedSize, segIdxToSigIdxTable, signalCount, currentBlock, m_dmaUsed, false, validScanPins, pgidToSigIdLookup, segScanSetupPins, segSSPinsToValidScanPins);
		    useVBuf1 = false;
		}
		else {
		    threaded_loader.triggerStart(patRsrcs, startAddr, vBuf2, blockCompressedSize, segIdxToSigIdxTable, signalCount, currentBlock, m_dmaUsed, false, validScanPins, pgidToSigIdLookup, segScanSetupPins, segSSPinsToValidScanPins);
		    useVBuf1 = true;
		}

                utlSrcPat.ClearBlockDirty(currentBlock);
                startAddr += numVecs;
            } else { // block is dirty and needs to be loaded
                if ( completeLoad ) // error invalid load, DataPtr is NULL
                    status = false;
                else  // partial load, block was not dirty.
                    startAddr += numVecs;
            }

            if ((Core::TesterBus::TesterItf::isSimMode() == true) && (currentBlock >= 2) && (!(m_debugPrint))) {
                // Under simulator excersize the block loading code / logic for couple of blocks only
                break; // out of for ( int currentBlock = 0; ...) loop
            }

        } // end of loop each data block

	threaded_loader.waitForDone();
#if defined(DEBUG_MISMATCH_ACROSS_SLOT_AND_SEGMENT)
        // Check for mismatch in CRC across slot/segment
        CheckAndFlagPatternLoadErrors(patRsrcs, utlSrcPat, startAddr, 999999);
#endif

	Cosmos::CpuTickTime stopVectorTime;
        m_timeLoadVecData = stopVectorTime.time(startVectorTime);

        if ( numBlocks > 0 ) {
            //============ load opcode to all STGPATs for the specified digital slices  ===========//
            // keep track of start vector number. Each PV data packet occupied 64 32-bit space in 64-bit SODIM M contains
            // 8 vectors for 64 pins.

	    Cosmos::CpuTickTime startOpCodeTime;
            status = LoadOpcBlocks(slice, vectorIdToGwidLookup, origStartAddr, patRsrcs);
	    Cosmos::CpuTickTime stopOpCodeTime;
            m_timeLoadOpCodes = stopOpCodeTime.time(startOpCodeTime);


	    //-----------------------------------------------------
	    // verify pattern data in memory
	    //-----------------------------------------------------
	    if(m_verifyPat && !Core::TesterBus::TesterItf::isSimMode()) {
		status = VerifyPattern(slice);
	    }


            GX_PatMemHwAccess pMemAcc;
            // load scan compressed data
            if ( bHasScan ) {

		Cosmos::CpuTickTime startScanDataTime;

                // Set DCMP_CSR mode register for scan pattern load
                for (LTXC::Core::SegmentRsrcIter segItr(scanRsrcs); !segItr.atEnd(); ++segItr) {
                    GX_PatMemHwAccess pMemAcc;
                    Core::Resource rsrc(segItr.getFirstResourceItem());
                    reg.setResource(rsrc);
                    int mode = STGPAT_DCMP_CSR_MODE_ENUM::SCAN_MODE;
                    // pMemAcc.disableSigIDRegister(reg);
                    pMemAcc.setModeRegister(reg, mode);
                }

                // Now load scan after all the parallel has been loaded.  The Scan GWID tables overwrite the parallel
                // GWID tables so we have to wait and do scan here.
                status = BuildScanGwidTable(scanPinCount,
                                            scanRsrcs,
                                            pResAllocSlice,
                                            utlSrcPat,
                                            validScanPins);

                // 4 scan vectors are compressed to form a single 16-bit word. The decompressing scan block of 8k results in 8k * 4 = 32k user scan vectors loaded.
                status = LoadScanData(slice, scanPinCount, utlSrcPat, validScanPins, pgidToSigIdLookup, segIdxToSigIdxTable, scanRsrcs, completeLoad);
		Cosmos::CpuTickTime stopScanDataTime;
		m_timeLoadScanData = stopScanDataTime.time(startScanDataTime);
            }

            if ( m_printAddrOnly ) {
                std::cout << "Processing slotList, size =" << slotList.size() << std::endl;
            }

            GX_PatternLVManager* lvManager = GX_PatternLVManager::Instance();
            for (std::set<int>::iterator slotItr = slotList.begin(); slotItr != slotList.end(); ++slotItr) {
                lvManager->DisableSegmentLoading( *slotItr );
                if (m_printAddrOnly) {
                    std::cout << " Excluding slot " << (*slotItr) << std::endl;
                }
            }
        }
    }


    if (status == true) {
	ResetLoaderStatus(GX_PatternStale);
	SetLoaderStatus(GX_PatternLoaded);
	ResetForcePatternReloadFlags();
    }

    return status;
}


void GX_PatternLV::DebugDump(FILE* file, int indent)
{
    fprintf (file, "%s**** DebugDump of GX_PatternLV, PatternLVID = %d **** \n", EV_NS(ev_Indent(indent)), m_patLVId);

    fprintf(file, "%sParallel PId = %d \n",  EV_NS(ev_Indent(indent)), m_parPId);
    fprintf(file, "%sScan PId = %d \n",  EV_NS(ev_Indent(indent)), m_scanPId);
    fprintf(file, "%sScanConfig Id = %d \n",  EV_NS(ev_Indent(indent)), m_scanConfigId);
    fprintf(file, "%sStart Parallel Physical Address = %d (dump addr = %d), Start Scan Physical Address = %d \n",  EV_NS(ev_Indent(indent)), m_parallelPhysicalAddr, m_parallelPhysicalAddr/8, m_scanPhysicalAddr);
    fprintf(file, "%sLoader Status = 0x%x \n",  EV_NS(ev_Indent(indent)), m_loaderStatus);
    fprintf(file, "%sDMA used = %d\n",  EV_NS(ev_Indent(indent)), m_dmaUsed ? 1 : 0);
    fprintf(file, "%sData Ratio = %d \n",  EV_NS(ev_Indent(indent)), m_dataRatio);
    fprintf(file, "%sPattern Size = %d \n",  EV_NS(ev_Indent(indent)), m_patternSize);

    fprintf(file, "%s******DebugDump of SyncRef Map****** \n",  EV_NS(ev_Indent(indent)));
    if ( m_syncRefMapping.size() ) {
        std::map<int, std::vector<UTL_PatternTrigger> >::iterator iter;
        for ( iter = m_syncRefMapping.begin(); iter != m_syncRefMapping.end(); ++iter ) {
            unsigned int syncRefId = iter->first;
            fprintf(file, "%sSyncRef Id = %d \n",  EV_NS(ev_Indent(indent)), syncRefId);

            std::vector<UTL_PatternTrigger > vPatternTrig = iter->second;
            unsigned int size = vPatternTrig.size();
            for ( unsigned int i = 0; (size > 0) && (i < size); i++ ) {
                fprintf(file, "%sSlotId = %d, SegmentId = %d, Instance = %d \n",  EV_NS(ev_Indent(indent)),
                        vPatternTrig[i].slotId, vPatternTrig[i].segmentId, vPatternTrig[i].instance);
            }
        }
    }

    m_globalData.DebugDump(file, indent);

    if ( m_rptiUsage )
        m_rptiUsage->DebugDump(file, indent);

    if ( m_subrData)
        m_subrData->DebugDump(file, indent);

    unsigned int count = m_rptCpuAddressList.size();
    if ( count > 0 ) {
        fprintf(file, "%s******DebugDump of RptCpu Vector Locations****** \n",  EV_NS(ev_Indent(indent)));
        for ( unsigned int i = 0; i < count; i++ ) {
            fprintf(file, "%s%d ", EV_NS(ev_Indent(indent)), m_rptCpuAddressList[i]);
        }
        fprintf(file, "\n");
    }
    
    
    fprintf(file, "%sm_modify_to_mjsr size = %zd \n",  EV_NS(ev_Indent(indent)), m_modify_to_mjsr.size());
    int mindex = 0;
    std::vector<unsigned int>::iterator mspg_iter;
    for (mspg_iter = m_modify_to_mjsr.begin(); mspg_iter != m_modify_to_mjsr.end(); mspg_iter++) {
	fprintf(file, "%sm_modify_to_mjsr[%d] = %d \n",  EV_NS(ev_Indent(indent+1)), mindex, *mspg_iter);
	mindex++;
    }
    fprintf (file, "\n");

    fprintf (file, "**** End GX_PatternLV Dump ****\n");
    fprintf (file, "\n");
}

bool GX_PatternLV::LoadOpcBlocks(UTLDigitalSlice slice, std::vector<unsigned int> &vectorIdToGwidLookup, unsigned int startAddr, LTXC::Core::Resource &patRsrcs)
{
    bool status = true;
    bool completeLoad = false;;
    if ( m_loaderStatus & GX_InitialLoad )
        completeLoad = true;

    UTLPatternSupport utlPat = m_patLV.GetParent();
    UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();
    unsigned int* dataPtr = NULL;
    int numMicroBlocks = m_patLV.GetNumBlocks();
    int blockOffset = 0;
    for ( int currentBlock = 0; currentBlock < numMicroBlocks; currentBlock++ ) {
        bool loadBlock = true;
        if ( completeLoad == false )
            loadBlock = utlSrcPat.IsBlockDirty(currentBlock);


        // Get Instrument Specific Data which was written using AllocateTSBlockData() by translator.
        unsigned int opcSize = 0;
        std::vector<unsigned int> opcBuf;
        // index GX_BLockDataSize contains buffer size needed for getting data blob
        int size = sizeof(unsigned int);
        int bytesRead = m_patLV.GetTSBlockData(currentBlock, GX_WS_BLOCK_DATA_SIZE, (void*)&opcSize, size, false, true);
        if ( opcSize > 0 ) {
            opcBuf.resize(opcSize);
            dataPtr = &(opcBuf[0]);
            // index GX_BlockData contains data blob
            bytesRead = m_patLV.GetTSBlockData (currentBlock, GX_WS_BLOCK_DATA, (void*&)dataPtr, opcSize, false, true);
        }
        if ( ((bytesRead == -1) || (opcSize <= 0)) && completeLoad == true )  {
            char errMsg[ERR_MESSAGE_LEN];
            sprintf(errMsg, "Unable to load pattern '%s'. Problems obtaining OPC Data.\n", utlSrcPat.GetName().c_str());
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return false;
        }

        GX_InstrData instrData;
        instrData.Serialize(dataPtr);
	int numVecs = instrData.GetElemCount();
	
	// modify jsr opcodes to jsrm for refrences that are calling MSPG pattern subroutines
	if (m_modify_to_mjsr.size() > 0) {
	    std::vector<unsigned int>::iterator mspg_iter;
	    for (mspg_iter = m_modify_to_mjsr.begin(); mspg_iter != m_modify_to_mjsr.end(); mspg_iter++) {
		instrData.ModifyJsrInstrToJsrM(*mspg_iter);
	    }
	}

        if ( dataPtr && loadBlock ) {
            if ( m_debugPrint )
                instrData.Print();

            //============ load opcode to all STGPATs for the specified digital slices  ===========//
            status = LoadOpc(instrData, slice, vectorIdToGwidLookup, currentBlock, blockOffset, startAddr, patRsrcs, completeLoad);

            utlSrcPat.ClearBlockDirty(currentBlock);
            startAddr += numVecs;
	    blockOffset += numVecs;
        } else { // block is dirty and needs to be loaded
            if ( completeLoad ) // error invalid load, DataPtr is NULL
                status = false;
            else  // partial load, block was not dirty.
                startAddr += numVecs;
        }
        if ((Core::TesterBus::TesterItf::isSimMode() == true) && (currentBlock >= 3) && (!(m_debugPrint || (GX_PatternLV::GetDiagSetupFlags() & GX_DIAG_FLAG_LOAD_OPC)))) {
            // Under simulator excersize the block loading code / logic for couple of blocks only
            break; // out of for ( int currentBlock = 0; ...) loop
        }
    }
    return status;
}

bool GX_PatternLV::LoadOpc(GX_InstrData& instrData, UTLDigitalSlice slice,
                           std::vector<unsigned int> &vectorIdToGwidLookup,
                           int currentBlock,
			   int blockOffset,
                           unsigned int startAddr,
                           LTXC::Core::Resource &patRsrcs,
                           bool completeLoad)
{
    //============ load opcode to all STGPATs for the specified digital slices  ===========//
    // VLD_STREAM uncompressed opcode packet format in number of Word/Nibble
    /*
     *  ||<--------------- 32 bits ------------>||
     *  || 7    6    5    4    3    2    1    0 ||
     *  ||OPC   X    X    X    <-- Vector Len ->||
     *  ||<----------- OPC N LSB -------------->||
     *  ||<----------- OPC N MSB -------------->||
     *  ||<----------- OPC N+1 LSB ------------>||
     *  ||<----------- OPC N+1 MSB ------------>||
     *  ||<----------- OPC N+2 LSB ------------>||
     *  ||<----------- OPC N+2 MSB ------------>||
     *  ||<----------- ......... -------------->||
     *  ||<----------- OPC M MSB -------------->||
     *  ||END   X    X    X    X    X    X    X ||
     *  ||<--------------- CRC32 -------------->||
     */
    unsigned int numOpcodes = instrData.GetElemCount();
    if ( m_debugPrint )
        std::cout << "\nLoad Opcode with " << std::dec << numOpcodes << " entrie(s)" << std::endl;
    unsigned int *buf = new unsigned int[numOpcodes*2];
    memset(buf, 0, numOpcodes * 2 * sizeof(unsigned int));
    unsigned int *opcLoadBuf = buf;

    *buf = (GX_STGPAT::OPC_STRM_KW << GX_STGPAT::VLD_STREAM_UNCOMPRESSED_PV_ENUM::PAR_SHIFT) + numOpcodes; // packet length - number of opcodes
    buf++;

    // assign global timeset and pattern select
    if ( !ApplyGlobalInfoToBlockInstruction(slice, instrData, currentBlock, blockOffset, numOpcodes, vectorIdToGwidLookup, currentBlock * numOpcodes, completeLoad) ) {
        buf = (unsigned int *)opcLoadBuf;
        delete [] buf;
        return false;
    }
    if ( m_debugPrint ) {
        for ( unsigned int i = 0; i < numOpcodes; i++ ) {
	    uint64_t instr64 = instrData[i].GetInstr();
	    unsigned int low32bit = (instr64 & 0xFFFFFFFF);
	    unsigned int high32bit = (instr64 >> 32);
            std::cout << " (" << std::dec << i << ", 0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') << high32bit;
            std::cout << " 0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') << low32bit << ")";
            if ( i > 0 && i % 8 == 7 )
                std::cout << std::endl;
        }
        std::cout << std::endl;
    }

    GX_ucVld opcVld(GX_STGPAT::OPC_STRM_KW, startAddr, patRsrcs);
    unsigned int simVecAddr = 0;
    for (int ii = 0; ii < numOpcodes; ii++) {
	uint64_t instr64 = instrData[ii].GetInstr();
	unsigned int instrLow32 = (instr64 & 0xFFFFFFFF);
	unsigned int instrHigh32 = (instr64 >> 32);

        opcVld.addData(instrLow32);
        opcVld.addData(instrHigh32);

        // simulation support
        if ( Core::TesterBus::TesterItf::isSimMode() && (m_debugPrint || (GX_PatternLV::GetDiagSetupFlags() & GX_DIAG_FLAG_LOAD_OPC)) ) {
            GX_PatMemHwAccess pMemAcc;
            unsigned int simHighMSBSeqInstr = instrHigh32;
            unsigned int simOpcode =  (simHighMSBSeqInstr & OPCODE_MASK) >> OPCODE_SHIFT_BIT;
            unsigned int simOperand = simHighMSBSeqInstr & OPERAND_MASK;
            LTXC::Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            LTXC::Core::Register &reg(hwc.getRegister());
            for ( LTXC::Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr ) {
                // set channels to operate upon for this segment
                Core::Resource rsrc(segItr.getFirstResourceItem());
                reg.setResource(rsrc);
                pMemAcc.setOpcodeOperand(reg, startAddr, simVecAddr, simOpcode, simOperand);
            }
            simVecAddr ++;
        } // end simulation
    }
    opcVld.endData();
    opcVld.load();

    buf = (unsigned int *)opcLoadBuf;
    delete [] buf;
    return true;
}


void GX_PatternLV::
CreateScanSetupToValidScanPinsLookup(LTXC::Core::Resource &scanRsrcs,
				     std::map<unsigned int, std::vector<unsigned int > >& segScanSetupPins,
				     const std::vector<int>& validScanPins,  
				     std::map<unsigned int, std::vector<unsigned int > >& segSSPinsToValidScanPins)
    
{
    
    LTXC::Core::SegmentRsrcIter segItr(scanRsrcs);
    for (; !segItr.atEnd(); ++segItr) { // for each segment resource
	std::vector<unsigned int > scanSetupPins;
	std::vector<unsigned int > &scanSetupPinsRef = scanSetupPins;
	std::vector<unsigned int> ScanSetupOrderToValidPinsOrder;
	
	unsigned int segId = (*segItr).getRegisterBus().getUid();
	std::map<unsigned int, std::vector<unsigned int > >::const_iterator iter = segScanSetupPins.find(segId);
	if(iter != segScanSetupPins.end()) {
	    scanSetupPinsRef = iter->second;
	    
	    std::vector<int>::const_iterator pgidIter;
	    std::vector<unsigned int>::const_iterator ssiter;
	    int num_scanPins = scanSetupPinsRef.size();
	    ScanSetupOrderToValidPinsOrder.resize(num_scanPins);
	    int ssindex = 0;
	    int validPinsIndex = 0;
	    for (ssiter = scanSetupPinsRef.begin(); ssiter < scanSetupPinsRef.end(); ssiter++) {
		int scanSetupPgid = *ssiter;
		pgidIter = std::find(validScanPins.begin(), validScanPins.end(), scanSetupPgid);
		if ( pgidIter != validScanPins.end() ) 
		    validPinsIndex = std::distance(validScanPins.begin(), pgidIter);
		else
		    validPinsIndex = -1; // not a valid pin the pattern, the ScanSetup pin does not exist in this pattern.
		ScanSetupOrderToValidPinsOrder[ssindex] = validPinsIndex;
		ssindex++;
	    }
	    
	    segSSPinsToValidScanPins[segId] = ScanSetupOrderToValidPinsOrder;
	}
    }
}
    




/********************************************************/
//  Scan isn't finished in UDIG - need these changes.
//  We don't really know the methods we'll be using yet
//  So I just used some dummy names to reflect what we
//  need to get to process scan.
/********************************************************/
bool GX_PatternLV::LoadScanData(UTLDigitalSlice slice, int scanPinCount, UTLSrcPatVarSupport &utlSrcPat,
                                std::vector<int> &validScanPins,
                                const std::vector<int> & pgidToSigIdLookup,
				const std::vector<std::vector<bool>> & segIdxToSigIdxTable,
                                LTXC::Core::Resource &scanRsrcs, bool completeLoad)
{
    short* unCompBlockVectorData[scanPinCount];  // uncompressed debugging
    if ( GX_PatternLV::m_debugDumpVld ) {
        for ( int sigIdx = 0; sigIdx < scanPinCount; sigIdx++ ) {
            unCompBlockVectorData[sigIdx] = NULL;  // uncompressed debugging
        }
    }

    int numBlocks =  utlSrcPat.GetNumDigitalSliceBlocks(slice, UTL_ScanBlk);

    bool status = true;
    GX_PatMemHwAccess pMemAcc;
    LTXC::Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    UTLPatternSupport utlPat = m_patLV.GetParent();
    int blockVectorCount = utlPat.GetVectorBlockSize();

    // In a compressed file, each is variable-length record. So we need to store pin compressed data size for each data block.
    std::vector<std::vector<unsigned int> > blockCompressedSize(scanPinCount, std::vector<unsigned int>(numBlocks)); // indexed by [SigIndex][BlockNum]

    /***********************************************************************/
    //  TBD:  The SCAN_CFG register needs to have been programmed for scan to work.
    //   Is this done in ScanSetup ????
    /***********************************************************************/
    unsigned int startAddr = (GetScanPhysicalAddress() / 64) * 8;

    std::vector< std::vector<int16_t > > scanIdToLCellId;
    scanIdToLCellId.resize(scanPinCount);


    GX_ScanSetup *scanSetup = GX_ScanSetup::getScanSetup(m_scanConfigId);
    std::map<unsigned int, std::vector<unsigned int > > segScanSetupPins;
    if ( scanSetup ) {
        segScanSetupPins = scanSetup->getSegChanOffsetMap();
    }

    GXThreadedLoader threaded_loader;

    // Create a lookup between ScanSetupPins order and ValidScanPins order. This is used when the ScanPins in the 
    // pattern are not in the same order as the scan pins in the ScanSetp object.  The scan pins need to be loaded
    // in the order of the scan setup object.

    std::map<unsigned int, std::vector<unsigned int > > segSSPinsToValidScanPins;
    CreateScanSetupToValidScanPinsLookup(scanRsrcs, segScanSetupPins, validScanPins,segSSPinsToValidScanPins);

    const int headerLength = 2;  // 2 int16 = 32 bits - packet length (24-bit) + CRC8
    bool useVBuf1 = false;
    std::vector<std::vector<unsigned int>> vBuf1(scanPinCount, std::vector<unsigned int>(blockVectorCount + headerLength));
    std::vector<std::vector<unsigned int>> vBuf2(scanPinCount, std::vector<unsigned int>(blockVectorCount + headerLength));

    // loop through scan blocks (32k scan vector block )
    for ( int scanBlock = 0; scanBlock < numBlocks; scanBlock++ ) {
        if ( m_debugPrint || m_printAddrOnly )
            std::cout << "Loading scan = " << m_patLVId << " block(" << scanBlock << ") at memory location " << std::dec << startAddr << std::endl;

	if ( completeLoad == false && utlSrcPat.IsBlockDirty(scanBlock, UTL_ScanBlk) == false) {
            startAddr += GX_PatternLV::GetNumPVPGVectorsForScanChainVectors(blockVectorCount*4);
	    continue;
	}

        int numScanElements = utlSrcPat.GetBlockSize(scanBlock, UTL_ScanBlk);

        int bufferSize = ((numScanElements-1) / 4 + 1) + headerLength;    // 4 scan vectors compressed to a single int16.

        for ( int scanPin = 0; scanPin < scanPinCount; scanPin++ ) {
            int pgid = validScanPins[scanPin];
            PinML pin = UTL_GetPinMLFromPgid(pgid);
            utl_IPinML iPin = UTL_GetInternalPinML(pin);
            iPin.SetFilter(GetGXDigitalFilter());
            const LTXC::Core::Resource sigRsrc(iPin.GetFilteredTesterBusResource());

            std::vector<short int > scanIdToLcellId = utlSrcPat.GetScanIdToLCellId(pgid);

            // uncompressed data for debug
            short* uncompDataBuffer = new short[bufferSize+headerLength];
            if ( GX_PatternLV::m_debugDumpVld ) {
                uncompDataBuffer[0] = 0;
                uncompDataBuffer[1] = 0;
                // Get uncompressed data for debugging. The compressed data from pattern compiler is little endian.
                int numVectorData = utlSrcPat.GetVectorData(scanBlock, UTL_ScanBlk, pgid, &uncompDataBuffer[headerLength], bufferSize, false, completeLoad);
                uncompDataBuffer[0] = numVectorData;
                unCompBlockVectorData[scanPin] = uncompDataBuffer;
            }

            GX_ucVld cmprsVld(GX_STGPAT::END_STRM_KW, startAddr, sigRsrc);

            bool completeLoad = true; // does this need to be in the API for this function?
            bool loadCompressedData = true;  // I assume this is right

            short* dataBuffer = new short[bufferSize];

            int numDataBytes = utlSrcPat.GetVectorData(scanBlock, UTL_ScanBlk, pgid, dataBuffer, bufferSize, loadCompressedData, completeLoad);
            if ( numDataBytes == -1 ) {
                char errMsg[1024];
                sprintf(errMsg, "Problems encountered in \"LoadSlice\" where there may be an invalid block number, invalid pin, or the buffer may be too small.");
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                delete [] uncompDataBuffer;
		return false;
            }
            int compressedDataSize = numDataBytes;
            blockCompressedSize[scanPin][scanBlock] = compressedDataSize;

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

            // allocate and initialize memory for vector load buffer
            unsigned int numUINT32 = 1 + (blockCompressedSize[scanPin][scanBlock] / 4 + 1);
	    unsigned int *buf;
	    if(useVBuf1) {
		buf = &vBuf1[scanPin][0];
	    }
	    else {
		buf = &vBuf2[scanPin][0];
	    }
            memset(buf, 0, numUINT32 * sizeof(unsigned int));
            unsigned int *vLoadBuf = buf;

            if ( m_debugPrint ) {
                static ltxzip ltx_zip;
                int uncompressed_size = 0;
                ltx_char* dataExpandBuffer = new ltx_char[bufferSize];
                ltx_zip.expand_packet(compressedDataSize, (ltx_byte *)dataBuffer, uncompressed_size, dataExpandBuffer, bufferSize-headerLength);
                std::cout << "Expand compressed scan data for scan pin " << std::dec << scanPin << " pgid " << pgid << std::endl;
                for ( int ii = 0; ii < uncompressed_size; ii++ ) {
                    if ( ii % 32 == 0 )
                        std::cout << "\t";
                    std::cout << "0x" << std::noshowbase << std::hex << std::setw(2) << std::setfill('0') << dataExpandBuffer[ii] << " ";
                    if ( ii % 32 == 31 )
                        std::cout << std::endl;
                }
                std::cout << std::endl;
		delete [] dataExpandBuffer;
            }

            // Frame Header(bits[31-12]) + SigID/ScanId (bits[11-0]) - build as Big Endian to conform. 0x??e?oddc
            unsigned int temp = (GX_STGPAT::COMPRESSED_VECTR_LOAD_ENUM::COMPRESSED_VLD_FRAME_HEADER << GX_STGPAT::COMPRESSED_VECTR_LOAD_ENUM::SIGNAL_ID_LEN) + pgidToSigIdLookup[pgid];
            *buf = (0 | ((temp & 0xff) << 24) | ((temp & 0xff00) << 8) | ((temp & 0xff0000) >> 8) | ((temp >> 24 ) & 0xff));

            // Token-Data Word for compressed vector data
            buf++;
            memcpy(buf, dataBuffer, blockCompressedSize[scanPin][scanBlock]);

            if ( GX_PatternLV::m_debugDumpVld ) {
                cmprsVld.dumpCmprsdVld((unsigned char*)vLoadBuf, blockCompressedSize[scanPin][scanBlock] + 4);

                // uncompressed data for debug.
                if ( unCompBlockVectorData[scanPin][0] < 0 )
                    unCompBlockVectorData[scanPin][0] = 0x2000;

                short* unCompBuf = unCompBlockVectorData[scanPin];
                const char *pinName = utlSrcPat.GetPinName(pgid);
                UTLPatternSupport utlPat = m_patLV.GetParent();
                int namespaceId = utlPat.GetPatternNameSpace().GetID();
                cmprsVld.dumpUnCompVld((short*)unCompBuf, pgid, scanPin, pinName,
                                        utlSrcPat, namespaceId, slice, true);
            }

	    if ( m_debugPrint ) {
		for ( LTXC::Core::SegmentRsrcIter segItr(sigRsrc); !segItr.atEnd(); ++segItr ) { // for each segment resource
		    std::cout << "\tSite = " << segItr.getSiteId() << ", Slot = " << segItr.getSlotId() <<
			", Rsrc = " << segItr.getRsrcId().getName() <<
			", compressed data size = " << std::dec << blockCompressedSize[scanPin][scanBlock] << " bytes" << std::endl;

		    int where = 0;
		    unsigned int temp = 0;
		    unsigned char* datPtr = (unsigned char*)vLoadBuf;
		    while ( where < (blockCompressedSize[scanPin][scanBlock] + 4) ) {
			for ( int ii = 0; ii < sizeof( unsigned int); ++ii ) {
			    temp <<= 8;
			    temp |= datPtr[where];
			    ++where;
			}
			std::cout << " 0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') << temp;
			temp = 0;
		    }
		    std::cout << std::endl;
		}
	    }
            delete [] dataBuffer;
            delete [] uncompDataBuffer;
        }

        threaded_loader.waitForDone();
#if defined(DEBUG_MISMATCH_ACROSS_SLOT_AND_SEGMENT)
        // Check for mismatch in CRC across slot/segment
        CheckAndFlagPatternLoadErrors(scanRsrcs, utlSrcPat, startAddr, scanBlock);
#endif
	if(useVBuf1) {
	    threaded_loader.triggerStart(scanRsrcs, startAddr, vBuf1, blockCompressedSize, segIdxToSigIdxTable, scanPinCount, scanBlock, m_dmaUsed, true, validScanPins, pgidToSigIdLookup, segScanSetupPins, segSSPinsToValidScanPins);
	    useVBuf1 = false;
	}
	else {
	    threaded_loader.triggerStart(scanRsrcs, startAddr, vBuf2, blockCompressedSize, segIdxToSigIdxTable, scanPinCount, scanBlock, m_dmaUsed, true, validScanPins, pgidToSigIdLookup, segScanSetupPins, segSSPinsToValidScanPins);
	    useVBuf1 = true;
        }

        // calculate next block start load address based upon DSPC mode
        GX_ScanSetup *scanSetup = GX_ScanSetup::getScanSetup(m_scanConfigId);
        if ( scanSetup ) {
            startAddr += GetNumPVPGVectorsForScanChainVectors(blockVectorCount*4);
            utlSrcPat.ClearBlockDirty(scanBlock, UTL_ScanBlk);
        } else {
            status = false;
            break;
        }
    }
    threaded_loader.waitForDone();
#if defined(DEBUG_MISMATCH_ACROSS_SLOT_AND_SEGMENT)
    // Check for mismatch in CRC across slot/segment
    CheckAndFlagPatternLoadErrors(scanRsrcs, utlSrcPat, startAddr, 999999);
#endif

    return status;
}



unsigned int GX_PatternLV::GetNumPVPGVectorsForScanChainVectors(unsigned int chainLength) const
{
    GX_ScanSetup *scanSetup = GX_ScanSetup::getScanSetup(m_scanConfigId);
    if ( scanSetup ) {

	int numDspg = scanSetup->getDspgCount();
	int numDspSubRows = scanSetup->getDspcCount();

        // Compute number of 32-bit words needed at 64-bit boundry for each scan channel
	int numScanWords = (((chainLength * 2) + (64 - 1)) / 64) * 2;
	// Compute how many 32-bit words for single channel in each block
	int wordsPerDspg = 16 / numDspSubRows;
	// Compute number of 512-bits (16 words) blocks to allocate  (one 16 word block per DSPG)
	int numDspgWords = numDspg * 16;
	// Compute memSize in terms of blockSize
	int memSize = ((numScanWords + (wordsPerDspg - 1)) / wordsPerDspg) * numDspgWords;
	int num_pvpg_vecs = memSize/8;
        if ( m_debugPrint || m_printAddrOnly )
	    std::cout << "Calculate scan block load address numDspgWords:" << numDspgWords << "num_pvpg_vecs: " << num_pvpg_vecs << std::endl;

        return num_pvpg_vecs;
    } else
        return 0;
}


//--------------------------------------------------------------------------------------------------------
// Returns a pointer to the  GX_ResolvedSubrData::SubrDataStruct for the subroutine which starts at
// the specified offset and with the specified labelName if it already exists in the subrLookupTable.
// If it does not exist, the length and type will be determined and a new record will be added to
// the subrLookupTable. Returns the pointer to the struct and a bool that will be true if a new
// record was added.
//--------------------------------------------------------------------------------------------------------
const GX_ResolvedSubrData::SubrDataStruct* GX_PatternLV::
SubmitSubrData(int offset, std::string labelName)
{
    const GX_ResolvedSubrData::SubrDataStruct* subrData = NULL;
    if (m_subrData == NULL) return 0;
    subrData =  m_subrData->GetSubrData(labelName);
    // check to see if this subroutine has been processed already
    if (subrData == NULL) {
	// need to process this new subroutine and add a record for it.
	// get the type of subroutine (MSPG or JSR)
	GX_ResolvedSubrData::GXSubrType subrType = (IsMspgPattern()) ? GX_ResolvedSubrData::GX_MSPG : GX_ResolvedSubrData::GX_JSR;
	
	// figure out the length of the subroutine
	int subrLength = 0;
	for ( int index = 0; index < m_retVecLocData.size(); index++ ) {
	    unsigned int vecLoc = m_retVecLocData[index];
	    if ( (offset >= 0) && (vecLoc > offset) ) {
	        subrLength = vecLoc - offset + 1; // update subroutine length
		break;
	    }
	}

	GX_ResolvedSubrData::SubrDataStruct newSubrData;
	newSubrData._labelOffset = offset;
	newSubrData._SubrLength = subrLength;
	newSubrData._SubrType = subrType;
	m_subrData->RegisterSubr(labelName, newSubrData);
	subrData = m_subrData->GetSubrData(labelName);
    }


    return subrData;
}

//--------------------------------------------------------------------------------------------------------
// Process the JSR Reference entry in the pattern which contained the JSR. This consists of determining
// the Length and type of the subroutine, and if the Subroutine is a MSPG subr update the micro-instruction
// where the JSR was found and change it to a CondJSRM instruction. Returns the subLength and a status.
// The return status will be true if the JSR reference was processed correctly and false otherwise. This
// method is called by GX_PatternExec::buildJmpJsrTableAndMspgDat.
//--------------------------------------------------------------------------------------------------------
bool GX_PatternLV::
SubmitJsrRef(const std::string& labelName, int from_offset, GX_PatternLV* ToPat, int toOffset, unsigned int& subLength)
{
    subLength = 0;
    if (ToPat == NULL || from_offset < 0 || toOffset < 0) return false;

    bool added_subr = false;
    const GX_ResolvedSubrData::SubrDataStruct* subrData = ToPat->SubmitSubrData(toOffset, labelName);
    if (subrData == NULL) return false;
    
    if (subrData->_SubrType == GX_ResolvedSubrData::GX_MSPG) { 
	// need to add to the list of vectors that need to be changed from CondJSR  to CondJSRM
	m_modify_to_mjsr.push_back(from_offset);
	
    }
    subLength = subrData->_SubrLength*m_dataRatio;
    return true;
}


//--------------------------------------------------------------------------------------------------------
// Get the length of the subroutine which starts at the specified label/offset.
//--------------------------------------------------------------------------------------------------------
bool GX_PatternLV::
GetSubrLength(const std::string& labelName, int toOffset, unsigned int& subLength) const
{
    subLength = 0;
    if (toOffset < 0) return false;

    bool added_subr = false;
    const GX_ResolvedSubrData::SubrDataStruct* subrData = ((GX_PatternLV*)this)->SubmitSubrData(toOffset, labelName);
    if (subrData == NULL) return false;
    
    subLength = subrData->_SubrLength;
    return true;
}



bool GX_PatternLV::IsKapPattern() const
{
    UTLPatternType patType = m_patLV.GetPatternType();
    return (patType.GetPatternContent() == UTL_KAP_PAT) ? true : false;
}

//-------------------------------------------------------------------------------------------------------
// Returns the Parent object of this PatternLV.
//-------------------------------------------------------------------------------------------------------
GX_Pattern* GX_PatternLV::
GetParent()
{
    GX_Pattern* GXPat = NULL;
    UTLPatternSupport utlPat = m_patLV.GetParent();
    GXPat = GX_PatternManager::Instance()->GetPattern(utlPat.GetID());
    return GXPat;
}


bool GX_PatternLV::
CreateSegIdToValueLookup(UTLDigitalSlice slice,
			 const std::vector<unsigned int>& siteValues,
			 std::map <unsigned int, int>& segidToValue,
			 const char* methodName)
    

 {

     if (m_siteToSegId.empty()) {
	 // Create a site to segmentid loopup. This is used by ModifyRepeatCount and ModifyLoopCount
	 // to create a segId to count value lookup.
	 UTL::PinML pins = m_patLV.GetPins();
	 utl_IPinML iPins = UTL_GetInternalPinML(pins);
	 // Disable NULL_PINS and pins not of this hwType
	 iPins.SetFilter(GetGXDigitalFilter());
	 
	 int numPins = iPins.GetNumPins();
	 for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
	     for (int pindex = 0; pindex < numPins; pindex++) {
		 const utl_PinSRec rec = iPins.GetFilteredPinRec(*si, pindex);
		 int res = rec.GetResource();
		 if (res >= 0) {
		     unsigned int segId = rec.GetTesterBusResourceItem().getRegisterBus().getUid();
		     unsigned int site = *si;
		     std::map<unsigned int,  std::set< unsigned int> >::iterator siteToSegidIter = m_siteToSegId.find(site);
		     if (siteToSegidIter == m_siteToSegId.end()) {
			 // this is a new entry for this site
			 std::set<unsigned int> segmentIds;
			 segmentIds.insert(segId);
			 m_siteToSegId[site] = segmentIds;
		     }
		     else {
			 siteToSegidIter->second.insert(segId);
		     }
		 }
	     }
	 }
     }

     
     int patId = GetParallelPID();
     
     
     // if the value is a repeatI value we need to get the globalRptI index from the waveform Compiler.
     // These values need to be the same for all sites, thus this loop is not scoped to the site.
     GX::ResAllocatorSlice * pResAllocSlice = NULL; 

     // create the segId to Value lookup, and do error checing to make sure only one value is being used per segment
     // check for errors, all sites on a segment need to have the same rpt value.
     for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
	 int site = *si;
	 std::set<unsigned int>& segids = m_siteToSegId[site];
	 std::set<unsigned int>::iterator segIter;
	 for (segIter = segids.begin(); segIter != segids.end(); segIter++) {
	     int segid = *segIter;
	     unsigned int value = -1; 
	     value = siteValues[site];
	     std::map <unsigned int, int>::iterator segidIter = segidToValue.find(segid);
	     if (segidIter == segidToValue.end()) {
		 segidToValue[segid] = value;
	     }
	     else {
		 // value already exists for this segment, make sure the value is the same as the existing one.
		 if (segidIter->second != value) {
		     // error trying to set different values on the same segment.
		     char errMsg[1024];
		     sprintf(errMsg, "Error in %s for pattern %s  DomainId<%d> and DataRatio<%d> , site %d has a rpt count of %u, other sites on this segment use a repeat count of %u.  All sites on the same segment need to use the same repeat count.", 
			     methodName, GetName().c_str(), slice.GetDomainId(), slice.GetDataRatio(), site, value, segidIter->second);
		     UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
		     return false;
		 }
	     }
	     
	 }
     }
return true;
}
 

//-----------------------------------------------------------------------------
// update the loop count in hardware
//-----------------------------------------------------------------------------
void GX_PatternLV::
UpdateLoopCount(UTLDigitalSlice slice,
		unsigned int vecAddr, 
		const std::vector<unsigned int>& siteValues)


{

    std::map<unsigned int, GX_ModLoopData>::iterator loopData = m_globalData.m_loopStartMap.find(vecAddr);

    if ( loopData == m_globalData.m_loopStartMap.end() )
        return;

    Core::Resource patRsrcs = Core::ResourceManager::Reference().getNullResource();

    UTL::PinML patPinML = m_patLV.GetPins();
    // Filtering NULL pins and HW types out now.
    
    utl_IPinML iPins= UTL_GetInternalPinML(patPinML);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetGXDigitalFilter());
    patRsrcs = iPins.GetFilteredTesterBusResource();

    unsigned int startAddr = (GetParallelPhysicalAddress()/GX_STGPAT::STGPAT_CH_SLICE_SODIMM_ENUM::PAR_SIZE_PER_CH_SLICE) * GX_STGPAT::STGPAT_CH_SLICE_SODIMM_ENUM::PAR_NUM_VEC_PER_CH_SLICE;
    unsigned int loopStart = loopData->first;
    unsigned int loopEnd = loopData->second.endLoopOffset;
    unsigned int condition = loopData->second.condition;
    
    if (siteValues.size() == 1) {
	// single value is written to all segments

	UTLPatternSupport utlPat = m_patLV.GetParent();
	bool perSiteExecution = (utlPat.GetPatternStatus() & UTL_PAT_PER_SITE_EXECUTE);

	int value = siteValues[0];
	GX_ucVld modiVld(MODI_STRM_KW, startAddr, patRsrcs);
	if (value > 1) {
	    value -= 2;
	    unsigned int lowerCntBits = value & 0x000fffff;
	    unsigned int upperCntBits = value >> 20;
	    
	    unsigned int newStartLoopInstr = ((FrameLoopStart << GX_STGPAT::OPCODE_SHIFT_BIT) | lowerCntBits);
	    unsigned int newEndLoopInstr = ((condition << GX_STGPAT::COND_SHIFT_BIT) | (CondLoopEnd << GX_STGPAT::OPCODE_SHIFT_BIT) | upperCntBits);
	    
	    modiVld.addData(startAddr+loopStart, 0x0, 0, GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK, newStartLoopInstr);  // update operand field
	    modiVld.addData(startAddr+loopEnd, 0x0, 0, GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK | GX_STGPAT::COND_MASK, newEndLoopInstr);    // update operand field
	}
	else {
	    unsigned int newStartLoopInstr = (Inc << GX_STGPAT::OPCODE_SHIFT_BIT);
	    unsigned int newEndLoopInstr = (Inc << GX_STGPAT::OPCODE_SHIFT_BIT);

	    modiVld.addData(startAddr+loopStart, 0x0, 0, GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK, newStartLoopInstr);  // update operand field
	    modiVld.addData(startAddr+loopEnd, 0x0, 0, GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK, newEndLoopInstr);    // update operand field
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
	    GX_ucVld modiVld(MODI_STRM_KW, startAddr, rsrc);
	    int value = segidToValue[segId];
	    if (value > 1) {
		value -= 2;
		unsigned int lowerCntBits = value & 0x000fffff;
		unsigned int upperCntBits = value >> 20;
		
		unsigned int newStartLoopInstr = ((FrameLoopStart << GX_STGPAT::OPCODE_SHIFT_BIT) | lowerCntBits);
		unsigned int newEndLoopInstr = ((condition << GX_STGPAT::COND_SHIFT_BIT) | (CondLoopEnd << GX_STGPAT::OPCODE_SHIFT_BIT) | upperCntBits);
		
		modiVld.addData(startAddr+loopStart, 0x0, 0, GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK, newStartLoopInstr);  // update operand field
		modiVld.addData(startAddr+loopEnd, 0x0, 0, GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK | GX_STGPAT::COND_MASK, newEndLoopInstr);    // update operand field

	    }
	    else {
		unsigned int newStartLoopInstr = (Inc << GX_STGPAT::OPCODE_SHIFT_BIT);
		unsigned int newEndLoopInstr = (Inc << GX_STGPAT::OPCODE_SHIFT_BIT);
		
		modiVld.addData(startAddr+loopStart, 0x0, 0, GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK, newStartLoopInstr);  // update operand field
		modiVld.addData(startAddr+loopEnd, 0x0, 0, GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK, newEndLoopInstr);    // update operand field
	    }

	    // Write the MODI to the hardware
	    modiVld.endData();
	    modiVld.load();
	}
    }
}


GX::ResAllocatorSlice * GX_PatternLV::GetResAllocatorSlice(UTLDigitalSlice slice)
{
    UTLPatternSupport utlPat = m_patLV.GetParent();
    int namespaceId = utlPat.GetPatternNameSpace().GetID();
    GX::ResAllocatorManager *pResAllocMgr = GX::ResAllocatorManager::instance();
    GX::ResAllocator *pResAlloc = (pResAllocMgr != NULL) ? pResAllocMgr->GetResourceAllocator(namespaceId) : NULL;
    GX::ResAllocatorSlice *pResAllocSlice = (pResAlloc != NULL) ? pResAlloc->GetSlice(slice) : NULL;
    return pResAllocSlice;
}

 
void GX_PatternLV::
ModifyRptInst (GX_ucVld& modiVld,
	       UTLDigitalSlice slice,
	       unsigned int startAddr,	       
	       unsigned int vecAddr, 
	       unsigned int value,
	       unsigned int origOpCode,
	       unsigned int origOperand,
	       LTXC::Core::Register &reg,
	       GX_PatMemHwAccess& pMemAcc)
    
 {
     int patId = GetParallelPID();

     unsigned int simValue;
     //unsigned int simMask = GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK;
     unsigned int localId = 0;

     bool requiresRPTI = false;
     if ( value > (MAX_GX_20_BIT_COUNT + 1) ) {
	 requiresRPTI = true;
     }
	     
     
     // load the per segment values
     GX::ResAllocatorSlice * pResAllocSlice = GetResAllocatorSlice(slice);
     if ( pResAllocSlice == NULL ) {
	 char errMsg[1024];
	 sprintf(errMsg, "Problems encounted in ModifyRepeatCounter, error in obtaining resource allocator slice for DomainId<%d> and DataRatio<%d>.", slice.GetDomainId(), slice.GetDataRatio());
	 UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	 return;
     }
     


     if (origOpCode == CondIndirRpt) {
	 // remove entry for orig rpti value from local table for this vecAddr location
	 unsigned int origRptiValue = pResAllocSlice->GetRPTI(origOperand);   
	 (void)RemoveRptIEntry(origRptiValue, vecAddr);     
     }

     if (requiresRPTI == false) {
	 // the new rpt value uses the rpt opcode
	 unsigned int newInstr = 0;
	 if (value == 1) {
	     newInstr = (Inc << GX_STGPAT::OPCODE_SHIFT_BIT);
	 }
	 else {
	     newInstr = (CondRpt << GX_STGPAT::OPCODE_SHIFT_BIT) | (value - 2);
	 }
	 for (int dr_index = 0; dr_index < m_dataRatio; dr_index++)
	     modiVld.addData(startAddr+(vecAddr*m_dataRatio)+dr_index, 0, 0, GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK, newInstr);  // update opCode and operand
	 simValue = newInstr;
	 //simMask = GX_STGPAT::MAX_GX_20_BIT_COUNT;
     }
     else {
	 // the new value uses the rpti opcode.
	 // remove usage for the origital value from the global table. and update the table for the new value
	 
	 unsigned int RptiIndex = pResAllocSlice->ModifyRPTI(patId, value -2, 0);

	 // new rpti value exists for the new value in the table. add new or  update the usage counts for the local table.
	 AddRptIEntry(value-2, vecAddr, &localId);
	 
	 unsigned int newInstr = (CondIndirRpt << GX_STGPAT::OPCODE_SHIFT_BIT) | (RptiIndex & GX_STGPAT::RPTI_VALUE_MASK);
	 for (int dr_index = 0; dr_index < m_dataRatio; dr_index++)
	     modiVld.addData(startAddr+(vecAddr*m_dataRatio)+dr_index, 0, 0, GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK, newInstr);  // update opCode and operand
	 simValue = newInstr;
	 //simMask = GX_STGPAT::OPERAND_MASK;
     }
     
      if ( Core::TesterBus::TesterItf::isSimMode() ) {
	  unsigned int simOpcode =  ( simValue  >> GX_STGPAT::OPCODE_SHIFT_BIT );
	  
	  unsigned int simOperand =  ( simValue &  GX_STGPAT::OPERAND_MASK );
	  pMemAcc.setOpcodeOperand(reg, startAddr, vecAddr, simOpcode, simOperand);
      }
     
     if ( modiVld.getDataCount() > 0 ) {
	 // write the MODI to the hardware
	 modiVld.endData();
	 modiVld.load();
     }
     
 }
 
 
//-----------------------------------------------------------------------------
// update the repeat count in hardware
//-----------------------------------------------------------------------------
void GX_PatternLV::
UpdateRepeatCount(UTLDigitalSlice slice,
		  unsigned int vecAddr, 
		  const std::vector<unsigned int>& siteValues)

{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::Pat_UpdateRepeatCount);
     unsigned int startAddr = (GetParallelPhysicalAddress()/GX_STGPAT::STGPAT_CH_SLICE_SODIMM_ENUM::PAR_SIZE_PER_CH_SLICE) * GX_STGPAT::STGPAT_CH_SLICE_SODIMM_ENUM::PAR_NUM_VEC_PER_CH_SLICE;



     UTL::PinML patPinML = m_patLV.GetPins();
     // Filtering NULL pins and HW types out now.

     Core::Resource patRsrcs = Core::ResourceManager::Reference().getNullResource();
     utl_IPinML iPins= UTL_GetInternalPinML(patPinML);
     // Disable NULL_PINS and pins not of this hwType
     iPins.SetFilter(GetGXDigitalFilter());
     patRsrcs = iPins.GetFilteredTesterBusResource();

     if (siteValues.size() == 1) {
	 
	 UTLPatternSupport utlPat = m_patLV.GetParent();
	 bool perSiteExecution = (utlPat.GetPatternStatus() & UTL_PAT_PER_SITE_EXECUTE);

	 // single value is written to all segments, get the rsrc object that contains all the
	 // segments, then write the instructions to those resources.
	 
	 int value = siteValues[0];
	 
	 unsigned int origOpCode;
	 unsigned int origOperand;
	     
	 GX_PatMemHwAccess pMemAcc;
	 LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	 LTXC::Core::Register &reg(hwc.getRegister());

	 // get the original opcode and operand value, needed to update rpti table.
	 Core::SegmentRsrcIter segItr(patRsrcs);
	 Core::Resource rsrc(segItr.getFirstResourceItem());
	 reg.setResource(rsrc);
	 pMemAcc.getOpcodeOperand(reg, startAddr+(vecAddr*m_dataRatio), &origOpCode, &origOperand);


	 // determine the micro-instruction to write to update the repeats for all resources.
	 GX_ucVld modiVld(MODI_STRM_KW, startAddr, patRsrcs);

        LTXC::Core::SiteHelper siteHelper;
	if (perSiteExecution == false)
	    siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());

	 ModifyRptInst (modiVld, slice, startAddr, vecAddr, value, origOpCode, origOperand, reg, pMemAcc);
     }
     else {
	 std::map <unsigned int, int> segidToValue;

	 bool status = CreateSegIdToValueLookup(slice, siteValues, segidToValue, "ModifyRepeatCounter");
	 if (status == false) return;

	 if (segidToValue.empty())
	     // noting to load
	     return;
	 

	 
	 // get board segment resource
	 int segIndex = 0;
	 for (Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr, segIndex++) {
	     unsigned int segId = (*segItr).getRegisterBus().getUid();
	     unsigned int value = segidToValue[segId];
	     
	     
	     unsigned int origOpCode;
	     unsigned int origOperand;
	     
	     GX_PatMemHwAccess pMemAcc;
	     LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	     LTXC::Core::Register &reg(hwc.getRegister());
	     
	     // set channels to operate upon for this segment
	     Core::Resource rsrc(segItr.getFirstResourceItem());
	     reg.setResource(rsrc);
	     
	     pMemAcc.getOpcodeOperand(reg, startAddr+(vecAddr*m_dataRatio), &origOpCode, &origOperand);

	     
	     GX_ucVld modiVld(MODI_STRM_KW, startAddr, rsrc);
	     ModifyRptInst (modiVld, slice, startAddr, vecAddr, value, origOpCode, origOperand, reg,  pMemAcc);
	     
	 }
     }
}


bool GX_PatternLV::LoadSyncRefs()
{
    bool status = true;

    if ( m_syncRefMapping.size() == 0 )
        return status;

    UTL::PinML patPinML = m_patLV.GetPins();
    if (! patPinML.Valid() )
        return status;

    // Disable NULL_PINS and pins not of this hwType
    utl_IPinML iPins = UTL_GetInternalPinML(patPinML);
    iPins.SetFilter(GetGXDigitalFilter());

    UTL::PinML patternPins; // Will contain the filtered pins when done.
    for ( utl_IPinMLIter pinItr = iPins.Begin(NO_SITES); !pinItr.End(); pinItr++ ) {
        int pgid = (*pinItr).GetPgid();
        PinML pin = UTL_GetPinMLFromPgid(pgid);
        patternPins += pin;
    }

    // Now use completely filtered pins to obtain resources for use later.
    utl_IPinML iPatPins = UTL_GetInternalPinML(patternPins);
    Core::Resource patRsrcs = iPatPins.GetFilteredTesterBusResource();

    UTLPatternSupport utlPat = m_patLV.GetParent();
    UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();
    std::map<int, std::vector<std::pair<int,int> > > syncRefLocs;
    utlSrcPat.GetSyncRefUsages(syncRefLocs);

    unsigned int startLoc = (GetParallelPhysicalAddress()/GX_STGPAT::STGPAT_CH_SLICE_SODIMM_ENUM::PAR_SIZE_PER_CH_SLICE) * GX_STGPAT::STGPAT_CH_SLICE_SODIMM_ENUM::PAR_NUM_VEC_PER_CH_SLICE;

    GX_PatMemHwAccess pMemAcc;
    LTXC::Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, patRsrcs);
    LTXC::Core::Register &reg(hwc.getRegister());

    // now iterate over the segments, find a syncRefId, find the associated segment id
    // if segments match, then set syncRefLocations on this segment to "TRIG" instructions
    //
    const unsigned int TrigOpcode = CondTrigger;
    for ( LTXC::Core::SegmentRsrcIter sItr(patRsrcs); !sItr.atEnd(); ++sItr ) {
        unsigned int segId = (*sItr).getRegisterBus().getUid();

        GX_ucVld modiVld(MODI_STRM_KW, startLoc, *sItr);
        int slot = sItr->getSlotId();
        std::map<int, unsigned int> AddrOperand; // operand is OR of the PatternTrigger.instance values

        std::map<int, std::vector<UTL_PatternTrigger> >::iterator itrSyncRefMap(m_syncRefMapping.begin()), etrSyncRefMap(m_syncRefMapping.end());
        for ( ; itrSyncRefMap != etrSyncRefMap; ++itrSyncRefMap ) {
            int syncRefId = itrSyncRefMap->first;
            std::vector<UTL_PatternTrigger>& patternTriggers(itrSyncRefMap->second);

#if DEBUG_GX_SYNC_REF
            std::cout << "SyncRefMapping [" << std::dec << syncRefName << "] = ";

            std::vector<UTL_PatternTrigger>::iterator vMappingPos;
            for ( vMappingPos = patternTriggers.begin(); vMappingPos != patternTriggers.end(); vMappingPos++ ) {
                std::cout << "\tslotId :" << vMappingPos->slotId
                        << " segmentId :" << vMappingPos->segmentId
                        << " instance :" << vMappingPos->instance << std::endl;


                std::map<std::string, std::vector<int> >::iterator mPos;
                for ( mPos = syncRefLocs.begin(); mPos != syncRefLocs.end(); mPos++ ) {
                    std::vector<int>::iterator vPos;
                    std::cout << "\tSyncRefUsage [" << mPos->first <<  std::dec << "] = ";
                    for ( vPos = mPos->second.begin(); vPos != mPos->second.end(); vPos++ ) {
                        std::cout << " " << std::dec << *vPos;
                    }
                    std::cout << std::endl;
                }

            }
#endif
            std::map<int, std::vector<std::pair<int,int> > >::iterator itrSyncRefLocs(syncRefLocs.find(syncRefId));
            if ( itrSyncRefLocs != syncRefLocs.end() ) {

                std::vector<std::pair<int,int> > locations(itrSyncRefLocs->second);
                std::vector<std::pair<int,int> >::iterator itrLocs(locations.begin()), etrLocs(locations.end());
                for ( ; itrLocs != etrLocs; ++itrLocs ) {
                    int location(itrLocs->first);
                    int vectorAddr(startLoc + location*m_dataRatio);

                    unsigned int trigOperand(0);

                    std::vector<UTL_PatternTrigger>::iterator itrPatTrigs(patternTriggers.begin()), etrPatTrigs(patternTriggers.end());
                    for ( ; itrPatTrigs != etrPatTrigs; ++itrPatTrigs ) {
                        UTL_PatternTrigger &patternTrigger(*itrPatTrigs);
                        if ( (slot != patternTrigger.slotId) || (segId != patternTrigger.segmentId) )
                            continue;
                        trigOperand |= (1 << patternTrigger.instance);
                    }
                    if ( !trigOperand )
                        continue;

                    std::map<int, unsigned int>::iterator AddrOperandItr(AddrOperand.find(vectorAddr));
                    if ( AddrOperandItr != AddrOperand.end() )
                        trigOperand |= AddrOperandItr->second;
                    AddrOperand[vectorAddr] = trigOperand;
                }
            }
        }

        std::map<int, unsigned int>::iterator AddrOperandItr(AddrOperand.begin()), AddrOperandEtr(AddrOperand.end());
        for ( ; AddrOperandItr != AddrOperandEtr; ++AddrOperandItr ) {
            if ( m_debugPrint ) {
                unsigned int segNum = sItr.getFirstResourceItem().getInstrRelativeId() / PHX_GX1::MAX_CHANNELS_PER_SECTION;
                std::cout << "GX_PatternLV::LoadSyncRefs slot = " << std::setfill('0') << std::setw(2) << slot
                          << ", segNum = " << std::setfill('0') << std::setw(2) << segNum
                          << ", addr = " << std::setw(4) << AddrOperandItr->first
                          << ", instruction = 0x" << std::hex << std::setw(8)
                          << ((TrigOpcode << GX_STGPAT::OPCODE_SHIFT_BIT) | AddrOperandItr->second)
                          << std::dec << std::setfill(' ') << std::endl;
            }

            unsigned int newInstr = (TrigOpcode << GX_STGPAT::OPCODE_SHIFT_BIT) | ( AddrOperandItr->second);
            modiVld.addData(AddrOperandItr->first, 0, 0, GX_STGPAT::OPCODE_MASK | GX_STGPAT::OPERAND_MASK, newInstr);  // set opcode plus operand to Trig
        }
        if ( modiVld.getDataCount() > 0 ) {
            // write the MODI to the hardware
            modiVld.endData();
            modiVld.load();
        }
    }
    return status;
}

// Get the lvectorIds and pSelIds from the src pattern that correspond to the
// specified destination blockNum. The src blocks and destination blocks are not
// always the same, if the pattern is a DataRatio > 1 pattern, the destination
// pattern will contain more vectors than the source pattern for the lvectorids.
// Also the source pattern could have different block sizes if the block was split
// by an InsertVector into full block. This method takes these differences into
// acount to get the correct source data.
void GX_PatternLV::
GetSrcIds(UTLDigitalSlice slice,
	  int blockNum,
	  int blockOffset,
	  int blockSize,
	  UTLSrcPatVarSupport utlSrcPat,
	  bool completeLoad,
	  std::vector<int>& lvectorIds,
	  std::vector<unsigned int>& pSelIds)
    
{
    // get number of blocks in the dataRatio 1 workspace, vectorids are stored in DR1 workspace.
    int numSrcBlocks = utlSrcPat.GetNumBlocks();
    int numDestBlocks = m_patLV.GetNumBlocks();
    bool readDirectIds = false;
    if (blockNum < numSrcBlocks) {
	int srcBlockSize = utlSrcPat.GetBlockSize(blockNum);
	int srcBlockOffset = utlSrcPat.GetBlockStartOffset(blockNum);
	// check to see of the source and dest blocking is the same, if it is read
	// the ids directly from the source block using the blockNum
	if (blockOffset == srcBlockOffset && blockSize == srcBlockSize) 
	    readDirectIds = true;
    }
    
    if (readDirectIds) {
	lvectorIds = utlSrcPat.GetVectorIds(blockNum, completeLoad);
	utlSrcPat.GetVectorPatSelIdsBySlice (slice, blockNum, pSelIds);
    }

    else {

	// the source and desitination block size are different we need to read blockSize
	// vectors of data from the source pat into the lvectorIds and pSelIds.

	// get the first and last vector of the block in terms of the src vectors
	int dataRatio = slice.GetDataRatio();
	int vecsPerBlock = (8192/dataRatio) * dataRatio;
	
	// get the target vectors in the source pattern
	unsigned int targetVecBlkStart = (blockNum * vecsPerBlock)/dataRatio;
	unsigned int targetVecBlkEnd = targetVecBlkStart + blockSize/dataRatio -1;;
	
	// find the src blocks that contain the ids we need, read the blk ids and 
	// fill in the lvectorIds, and pSelIds arrays
	unsigned int blkStart = 0;
	unsigned int blkEnd = 0;
	bool done = false;
	
	// fill in the lvectorIds, the number of source blocks are different for dataRatio
	// patterns and patterns the have split blocks. Fill in the lvectorIds that correspond
	// to the destination blockNum
	lvectorIds.clear();
	for (int srcBlk = 0; srcBlk < numSrcBlocks && done == false; srcBlk++) {
	    // get size of the block in the DR workspace.
	    int blockSize = utlSrcPat.GetBlockSize(srcBlk);
	    blkEnd = blkStart + blockSize -1;
	    if ((targetVecBlkStart >= blkStart && targetVecBlkStart <= blkEnd) || 
		(targetVecBlkEnd >= blkStart && targetVecBlkEnd <= blkEnd)) {
		// the start of the target vectors or the end of the target vectors is in this block, read the data from
		// the DataRatio1 workspace and transfer the contents to the return arrays
		std::vector<int> srcLvectorids = utlSrcPat.GetVectorIds(srcBlk, completeLoad);
		int startIndex = 0;
		int endIndex = srcLvectorids.size() -1;
		if (targetVecBlkStart >= blkStart && targetVecBlkStart <= blkEnd)
		    startIndex = targetVecBlkStart - blkStart;
		if (targetVecBlkEnd >= blkStart && targetVecBlkEnd <= blkEnd) {
		    endIndex = targetVecBlkEnd - blkStart;
		    done = true;
		}
		for (int vecIndex=startIndex; vecIndex <= endIndex; vecIndex++) {
		    lvectorIds.push_back(srcLvectorids[vecIndex]);
		}
	    }
	    blkStart += blockSize;
	}
	
	
	// get the number of blocks in the DataRatio workspace
	numSrcBlocks = utlSrcPat.GetNumDigitalSliceBlocks(slice);
	// fill in the patSelIds, these block sizes between src and dest pattern are only
	// different if a src block was split.
	
	targetVecBlkStart = blockNum * vecsPerBlock;
	targetVecBlkEnd = targetVecBlkStart + blockSize -1;;
	
	// find the src blocks that contain the ids we need, read the blk ids and 
	// fill in the lvectorIds, and pSelIds arrays
	blkStart = 0;
	blkEnd = 0;
	done = false;
	
	// fill in the lvectorIds, the number of source blocks are different for dataRatio
	// patterns and patterns the have split blocks. Fill in the lvectorIds that correspond
	// to the destination blockNum
	pSelIds.clear();
	for (int srcBlk = 0; srcBlk < numSrcBlocks && done == false; srcBlk++) {
	    
	    int blockSize = utlSrcPat.GetDigitalSliceBlockSize(slice, srcBlk);
	    blkEnd = blkStart + blockSize -1;
	    if ((targetVecBlkStart >= blkStart && targetVecBlkStart <= blkEnd) || 
		(targetVecBlkEnd >= blkStart && targetVecBlkEnd <= blkEnd)) {
		// the start of the target vectors or the end of the target vectors is in this block, read the data and
		// transfer the contents to the return arrays
		std::vector<unsigned int> srcPSelIds;
		utlSrcPat.GetVectorPatSelIdsBySlice (slice, srcBlk, srcPSelIds);
		int startIndex = 0;
		int endIndex = srcPSelIds.size() -1;
		if (targetVecBlkStart >= blkStart && targetVecBlkStart <= blkEnd)
		    startIndex = targetVecBlkStart - blkStart;
		if (targetVecBlkEnd >= blkStart && targetVecBlkEnd <= blkEnd) {
		    endIndex = targetVecBlkEnd - blkStart;
		    done = true;
		}
		for (int vecIndex=startIndex; vecIndex <= endIndex; vecIndex++) {
		    pSelIds.push_back(srcPSelIds[vecIndex]);
		}
	    }
	    blkStart += blockSize;
	}
    }
}

// Loop through each sequencer instruction of passed in block. The global timeset and
// pattern select from WFCompiler are applied to the corresponding fields in the sequencer
// instruction.
// dataPtr                : pointer to block instruction data
// blockNum                : block index
// blockSize            : the data size of a block
// vectorIdToGwidLookup : retrieve GWID for the specified vector.
// startVecId            : find the GWID for the first vector of the block in the
//                             vectorIdToGwidLookup table
// completeLoad            : whether need to do complete load
// The global timeset can be obtained through the GWID from WFCompiler.
bool GX_PatternLV::ApplyGlobalInfoToBlockInstruction(UTLDigitalSlice slice,
						     GX_InstrData& instrData,
						     int blockNum,
						     int blockOffset,
						     unsigned int blockSize,
						     std::vector<unsigned int> &vectorIdToGwidLookup,
						     unsigned int startVecId,
						     bool completeLoad)
{
    UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();
    UTLPatternSupport utlPat = m_patLV.GetParent();

    GX::ResAllocatorManager *pResAllocMgr = GX::ResAllocatorManager::instance();
    UTLPatternNamespaceSupport utlPatNamespace = utlSrcPat.GetPatternNameSpace();
    unsigned int cpgid = utlPatNamespace.GetID();
    GX::ResAllocator *pResAlloc = pResAllocMgr->GetResourceAllocator(cpgid);
    GX::ResAllocatorSlice *pResAllocSlice = pResAlloc->GetSlice(slice);
    const std::map<unsigned int, int>& globalRptIAddr = pResAllocSlice->GetRPTIAddr();

    std::vector<int> vGTS;
    char errMsg[ERR_MESSAGE_LEN];
    std::vector<int> vPSel;
    if ( pResAllocSlice == NULL ) {
        sprintf(errMsg, "Problems encountered in \"ApplyGlobalInfoToBlockInstruction\" ResAllocatorSlice of DomainId <%d> DataRatio<%d> is invalid.", slice.GetDomainId(), m_dataRatio);
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
        return false;
    } else {
        // get global timeset table indexed by GWID
        vGTS = pResAllocSlice->GetGlobalTimesets();
        // get global pattern select table indexed by PSELId. Each address corresponds
        // to one of 256 pattern select value in PAT_SEL ram.
        vPSel = pResAllocSlice->GetPatSelectAddr();
	if (vGTS.size() == 0 || vPSel.size() == 0) {
	    sprintf(errMsg, "Unable to load pattern \"%s\", the Waveform Compiler does not contain any Pattern Select information,  DomainId <%d> DataRatio<%d> is invalid.", GetName().c_str(), slice.GetDomainId(), m_dataRatio);
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	    return false;
	}
    }

    std::vector<int> lvectorids;
    std::vector<unsigned int> pselIds;
    GetSrcIds(slice, blockNum, blockOffset, blockSize, utlSrcPat, completeLoad, lvectorids, pselIds);
    
    // get the local to global mapping for the pattern select ids for this pattern.
    std::vector<unsigned int> ltogPSelArray = utlSrcPat.GetLPSelIdToPSelIdLookup();
    std::vector<unsigned int> dataRatioGwids;

    for ( unsigned int i = 0; i < blockSize; i++ ) {
	GX_InstrDataRec& instrRec = instrData[i];
        unsigned int ltset = 0;
        if ( !instrRec.GetTimeSet(&ltset) )
            return false;

        // set global timeset
        unsigned int vecId = i/m_dataRatio;
	unsigned int vidOffset = i % m_dataRatio;
        unsigned int vidx = lvectorids[vecId];
        unsigned int gwid = vectorIdToGwidLookup[vidx];
	if (m_dataRatio > 1) {
	    if (vidOffset == 0) {
		// get the gwids for each dataRatio index
		UTLDomainGWidSupport dgwidID(gwid);
		dgwidID.GetGWidIds(slice, dataRatioGwids);
	    }

        if (dataRatioGwids.size() > vidOffset)
            gwid = dataRatioGwids[vidOffset];
	}

        UTLGWidSupport gwidID(gwid);
        unsigned int gwidIdx = gwidID.GetCellId();
	if (gwidIdx < 0 || gwidIdx > vGTS.size()-1) {
 	    sprintf(errMsg, "Problems encountered in \"ApplyGlobalInfoToBlockInstruction\" invalid gwidIdx.");
 	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
 	    return false;
 	}
        unsigned int tSet = vGTS[gwidIdx];
        instrRec.SetTimeSet(tSet);
	if (i < 0 || i > pselIds.size()-1) {
	    sprintf(errMsg, "Problems encountered in \"ApplyGlobalInfoToBlockInstruction\" invalid VecId for pselIds.");
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	    return false;
	}

        int localPSelId = pselIds[i];
	if (localPSelId< 0 || localPSelId > ltogPSelArray.size()-1) {
	    sprintf(errMsg, "Problems encountered in \"ApplyGlobalInfoToBlockInstruction\" invalid localPSelId for ltogPSelArray.");
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	    return false;
	}
        unsigned int globalPSelId = ltogPSelArray[localPSelId];
        UTLPatSelectSupport utlPatSel = UTLPatSelectSupport(globalPSelId);
        instrRec.SetPatSrcSel(vPSel[utlPatSel.GetPatSelIdIndex()]);

	unsigned int opcode = 0;
	if (instrRec.GetOpcode(&opcode) == false) {
	    sprintf(errMsg, "Problems encountered in \"ApplyGlobalInfoToBlockInstruction\" cannot get opcode.");
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	    return false;
	}
	if (opcode == CondIndirRpt)    {
	    // convert to global indirect data address
	    unsigned int operand;
	    int rptIindex = 0;
	    instrData[i].GetOperand(&operand);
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
	    instrData[i].SetOperand(rptIindex);
	}

	if (instrRec.ContainsSendPipeline()) {
	    unsigned int operand = utlPat.GetPatternSendPipeline() -2;
	    instrRec.SetOperand(operand);
	}

	if (instrRec.ContainsMatchPipeline()) {
	    unsigned int operand = utlPat.GetPatternMatchPipeline() -2;
	    if (IsMspgPattern()) {
		operand = GX_MSPG_MATCH_PIPELINE -2;
	    }
	    instrRec.SetOperand(operand);
	}

    }
    return true;
}

bool GX_PatternLV::BuildParallelGwidTable(std::vector<int> &validPins, GX::ResAllocatorSlice *pResAllocSlice, UTLSrcPatVarSupport utlSrcPat)
{
    bool status = true;

    // Each GWID table entry indexed by GCellId contains a 32-bit word organized as
    //    V0 3-bit pattern data - bit[2:0]
    //    V1 3-bit pattern data - bit[6:4]
    //    V2 3-bit pattern data - bit[10:8]
    //    V3 3-bit pattern data - bit[14:12]
    //    V4 3-bit pattern data - bit[18:16]
    //    V5 3-bit pattern data - bit[22:20]
    //    V6 3-bit pattern data - bit[26:24]
    //    V7 3-bit pattern data - bit[30:28]

    // get register object from current hardware context for this CPU thread.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    unsigned int signalCount = validPins.size();
    for ( int sigIdx = 0; sigIdx < signalCount; sigIdx++ ) {
        // get resource of my instrument hardware type
        int pgid = validPins[sigIdx];

        std::vector<int> pinData = pResAllocSlice->GetPatternData(pgid); // 3-bit pattern data indexed by GCell
        int size = pinData.size();

        std::vector<unsigned int> ltoGCells = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
        std::vector<unsigned int> buf;
        unsigned int ltoGCellsSize = ltoGCells.size();
        buf.reserve(((ltoGCellsSize)/GWID_DAT_ENUM::NUM_PAT_DATA_PER_ENTRY) + 1);
        for ( int i = 0; i < ltoGCellsSize; i += GWID_DAT_ENUM::NUM_PAT_DATA_PER_ENTRY ) {
            unsigned int buf_data = 0;
            for ( int j = 0; j < GWID_DAT_ENUM::NUM_PAT_DATA_PER_ENTRY; j++ ) {
                if ( (i + j) >= ltoGCellsSize )
                    break;
                UTLGCellSupport gcellIdIndex = UTLGCellSupport(ltoGCells[i+j]);
                int cellId = gcellIdIndex.GetCellId();
                if (cellId >= 0 && cellId < size)
                    buf_data |= ((pinData.at(gcellIdIndex.GetCellId()) & PAT_DATA_MASK_ENUM::PAR_DATA_MASK) << (j*4));
            }
            buf.push_back(buf_data);
        }

        unsigned int numEntry = buf.size();
        if (m_debugPrint) {
            std::cout << "Load Pin (" << std::dec << sigIdx << ") Gwid Table with " << numEntry << " entrie(s)." << std::endl;
        }

        // Load the GWID table on the proper instrument for the proper memory channel
        for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
            const utl_PinSRec& pinRec = UTL_GetPinRecFromPgid(pgid, *si);
            const Core::ResourceItem &rsrc(pinRec.GetTesterBusResourceItem());
            // DMA Parallel GWID table
            Cosmos::ConstArrayOfInt data((int*) &buf[0], numEntry, false);
            if (m_debugPrint) {
                for ( int i = 0; i < numEntry; i++ ) {
                    std::cout << "GWID table index = " << std::dec << i << std::endl;
                    std::cout << "\tSite = " << rsrc.getSiteId() << ", Slot = " << rsrc.getSlotId() <<
                            ", Rsrc = " <<  pinRec.GetPinName() << ".site" <<  rsrc.getSiteId() << " GWID = 0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') << buf[i] << std::endl;
                }
            }

            // loop to recover from dma interrupt
            long long TryLimit = 3;
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {

                    reg.setResource(rsrc);
                    reg.write(SEG1::STG::GWID_P, 0); // starting at index 0
            reg.dmaWrite(SEG1::STG::GWID_DAT, data);
                    tryCount = 0; // Good dma, terminate try loop.
                }
                catch (LTXC::Cosmos::DmaInterrupt &err) {
                    if (--tryCount <= 0) {
                        err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                        throw err;
                    }
                }
                Cosmos::BaseException::clearException();
            }
            
        }
    }
    return true;
}


bool GX_PatternLV::BuildScanGwidTable(int scanPinCount,
                                        Core::Resource scanRsrc,
                                        GX::ResAllocatorSlice *pResAllocSlice,
                                        UTLSrcPatVarSupport &utlSrcPat,
				      std::vector<int> &validScanPins)
{
    bool status = true;

    if ( m_debugPrint && scanPinCount > 0 ) {
        std::cout << "Dump Scan GWID table :" << std::endl;
        std::cout << std::setw(20) << std::setfill(' ') << "Scan Pin Index" <<
                    std::setw(16) << std::setfill(' ') << "pgid" <<
                    std::setw(16) << std::setfill(' ') << "GWID_SCAN_DAT" << std::endl;
    }

    // get register object from current hardware context for this CPU thread.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    GX_PatMemHwAccess pMemAcc;

    // Comment out firmware workaround : program all resource GWID table
    for ( int scanPin = 0; scanPin < scanPinCount; scanPin++ ) {
        int pgid = validScanPins[scanPin];

        std::vector<short int> scanIdToLcell = utlSrcPat.GetScanIdToLCellId(pgid);
        std::vector <unsigned int> ltoGCells = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);

        int scanIdToLcell_size = scanIdToLcell.size();
        if ( scanIdToLcell_size > 4 ) {
            char errMsg[1024];
            sprintf(errMsg, "Unable to load Scan GWID table for pin pgid = %d. LCellid larger then 2 bits.\n", pgid);
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return false;
        }

        std::vector<int> pinData = pResAllocSlice->GetPatternData(pgid); // 3-bit pattern data indexed by GCell
        int size = pinData.size();

        // only one GWID register to contain 4 entries of 2-bit data
        unsigned int gwidScanDat = 0;
        for (int scanid = 0; scanid < scanIdToLcell_size ; scanid++) {
            short int lcellid = scanIdToLcell[scanid];
            if ( lcellid == -1 )
                continue;
            unsigned int gcellid = ltoGCells[lcellid];
            UTLGCellSupport gcellIdIndex = UTLGCellSupport(gcellid);

            int dataBit = 0;
            int cellId = gcellIdIndex.GetCellId();
            if (cellId >= 0 && cellId < size)
                dataBit = pinData.at(gcellIdIndex.GetCellId()) & PAT_DATA_MASK_ENUM::SCAN_DATA_MASK; // higher 1 bit from PVPG and lower 2 bits from DSPG
            gwidScanDat += (dataBit << (scanid*2));
        }
        // Each Scan GWID table entry indexed by GCellId contains a 32-bit word organized as (one 32-bit GWID data is 16x2 bit scan vectors)
        //  V0  2-bit pattern data - bit[1:0]
        //  V1  2-bit pattern data - bit[3:2]
        //  V2  2-bit pattern data - bit[5:4]
        //  ... ...
        //  V14 2-bit pattern data - bit[29:28]
        //  V15 2-bit pattern data - bit[31:30]
        if ( m_debugPrint ) {
            std::cout << std::dec << std::setw(20) << std::setfill(' ') << scanPin <<
                        std::setw(16) << std::setfill(' ') << pgid <<
                        std::setw(8) << std::setfill(' ') << "0x" << std::noshowbase << std::hex << std::setw(8) << std::setfill('0') << gwidScanDat << std::endl;
        }

        for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
            const utl_PinSRec& pinRec = UTL_GetPinRecFromPgid(pgid, *si);

            if ( pinRec.GetResource() >= 0 ) {
                const Core::ResourceItem &rsrc(pinRec.GetTesterBusResourceItem());

                // skip segment which has no scan channel(s) defined
                bool skipSeg = true;
                unsigned int pinSegNum = rsrc.getInstrRelativeId() / PHX_GX1::MAX_CHANNELS_PER_SECTION;
                for ( LTXC::Core::SegmentRsrcIter segItr(scanRsrc); !segItr.atEnd(); ++segItr ) {
                    LTXC::Core::Resource segRsrc(*segItr);
                    unsigned int scanPatSegNum = segRsrc.getFirstResourceItem().getInstrRelativeId() / PHX_GX1::MAX_CHANNELS_PER_SECTION;
                    if ( pinSegNum == scanPatSegNum ) {
                        skipSeg = false;
                    }
                }
                if ( skipSeg )
                    continue;

                unsigned int numEntry = 1;
                // DMA Scan GWID
                Cosmos::ConstArrayOfInt data((int*)&gwidScanDat, numEntry, false);

                // loop to recover from dma interrupt
                long long TryLimit = 3;
                for (int tryCount(TryLimit); tryCount > 0; ) {
                    try {
                        reg.setResource(rsrc);
                reg.dmaWrite(SEG1::STG::GWID_SCAN_DAT, data);
                        tryCount = 0; // Good dma, terminate try loop.
                    }
                    catch (LTXC::Cosmos::DmaInterrupt &err) {
                        if (--tryCount <= 0) {
                            err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                            throw err;
                        }
                    }
                    Cosmos::BaseException::clearException();
                }

            }
        }
    }

    return status;
}



//--------------------------------------------------------------------------------------------------------
// Returns true is vectors between startOffset and stopOffset contain at least minCycles.
//--------------------------------------------------------------------------------------------------------
bool GX_PatternLV::
ValidateCycleCounts(UTLDigitalSlice slice,
		    unsigned int startMemLoc, 
		    unsigned int stopMemLoc, 
		    int minCycles,
		    bool& endedByStop)
{
    bool status = false;
    endedByStop = false;
    UTLPatternSupport utlPat = m_patLV.GetParent();
    if (stopMemLoc < m_parallelPhysicalAddr/8 || startMemLoc < m_parallelPhysicalAddr/8) return false;
    // true on last parameter means check cycles between start/end inclusive.
    int istatus = utlPat.CheckCyclesBetweenVecs(slice, startMemLoc-m_parallelPhysicalAddr/8, stopMemLoc-m_parallelPhysicalAddr/8, minCycles/m_dataRatio, true);
    if (istatus == -2)
	endedByStop = true;
    // return true if number of cycles are found or if the pattern is non-deterministic.
    status = (istatus == 1 || istatus == -1) ? true : false;
    return status;
}


using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;

void GX_PatternLV::
ClearMemory(unsigned int slotNum, unsigned int segNum, unsigned int startVec, unsigned int numVec)
{
    unsigned int chanPerSeg = 64;
    unsigned int chunkWordSize = 64;
    unsigned int chanPerWrd = 4;
    unsigned int vecsPerChunk = 8;

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();

    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);
	
	unsigned int numChunks = int((numVec + vecsPerChunk - 1) / vecsPerChunk);
 	unsigned int startChunkVector = int(startVec/vecsPerChunk) * vecsPerChunk;
	if ( startVec != startChunkVector )    // Since not starting at modulo vecsPerChunk, need to add another chunk
	    numChunks = numChunks + 1;
	unsigned int loadAddr = (startChunkVector / vecsPerChunk) * chunkWordSize;

	reg.write(VMEM_DAT_P, loadAddr & VMEM_DAT_P_ADR);
	
        for ( unsigned int chunk = 0; chunk < numChunks; chunk++ ) {
	    //  Step 2: write / clear chunkWordSize (64) word chunk of pattern memory
	    for (int cindex =0; cindex < chunkWordSize; cindex++) {
		reg.write(VMEM_DAT, 0);
	    }
	}
	reg.write(VLC_CSR, VLC_CSR_FLUSH);
    }
}


namespace GXMemDump {

const char* OpcodeName[] = {
    "INC",        // 0
    "RPTI",       // 1
    "RPT",        // 2
    "",           // 3
    "",           // 4
    "HALT",       // 5
    "HALT_FAIL",  // 6
    "SET_FLAG",   // 7
    "CLR_FLAG",   // 8
    "TRIGGER",    // 9
    "GOTO",       // 10
    "GOTO_KA",	  // 11
    "LOOPHEAD",	  // 12
    "LOOPEND",	  // 13
    "FRMLOOPHEAD",// 14
    "USEQFRAME",  // 15
    "",		  // 16
    "JSR",	  // 17
    "JSRI",	  // 18
    "JSRM",	  // 19
    "RET",        // 20
    "LSXPP",      // 21
    "EVAL"        // 22
};


const char* CondName[] = {
        "",
        "CPU",
        "GlobalSF",
        "UsrFlag1",
        "UsrFlag2",
        "UsrFlag3",
        "MSPGBSY",
        "EVALFlag"
};

const char* RspgName[] = {
        "",
        "NEXT",
        "LOOP EX"
};

const char* DspgName[] = {
        "",
        "NEXT",
        "LOOP EX"
};

const char* FcName[] = {
        "",
        "RESET",
        "CNT OFF",
        "CNT ON"
};

char * instName(unsigned int code) {
    try {
        return (char *)OpcodeName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

char * condName(unsigned int code) {
    try {
        return (char *)CondName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

char * rspgName(unsigned int code) {
    try {
        return (char *)RspgName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

char * dspgName(unsigned int code) {
    try {
        return (char *)DspgName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

char * fcName(unsigned int code) {
    try {
        return (char *)FcName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

const char* BoolName[] = {
        "False",
        "True"
};

char * boolName(unsigned int code) {
    try {
        return (char *)BoolName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

const char* DcName[] = {
        "",
        "CAP",
        "CAP ON",
        "CAP OFF"
};

char * dcName(unsigned int code) {
    try {
        return (char *)DcName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}

const char* HcName[] = {
        "",
        "LOG",
        "LOG ON",
        "LOG OFF"
};

char * hcName(unsigned int code) {
    try {
        return (char *)HcName[code];
    } catch (...) {
        return (char *)"Invalid";
    }
}
}


using namespace GXMemDump;

GX_PatternLV* GX_PatternLV::
 GetPatternLV(std::string patName, UTLDigitalSlice digSlice)
{
    GX_PatternLV* gxPatLV = NULL;
    UTL::Pattern pat(patName.c_str());    
    int patid = pat.GetIdentifier(); 
    UTLPatternSupport utlpat(patid);
    if (utlpat.Valid()) {
	unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX"); 
	UTLPatternType patType(GX_PAT, digital_typeid, digSlice.GetDataRatio()); 
	UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, patType); 
	if (utlpatlv.Valid()) {
	    GX_PatternLVManager *gxPatLVMgr = GX_PatternLVManager::Instance(); 
	    gxPatLV = gxPatLVMgr->GetPatternLV(utlpatlv); 
	}
    }
    return gxPatLV;
}



void GX_PatternLV::
DumpPatternMemory(FILE* fp, unsigned int slotNum, unsigned int segNum, unsigned int startVec, unsigned int numVec, std::vector<unsigned int > chansToDump, bool dumpVecLocations)
{

    unsigned int chanPerSeg = 64;
    unsigned int chunkWordSize = 64;
    unsigned int chanPerWrd = 4;
    unsigned int vecsPerChunk = 8;

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();

    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
        reg.setRegisterBus(regBus);

        unsigned int numChunks = int((numVec + vecsPerChunk - 1) / vecsPerChunk);
        unsigned int startChunkVector = int(startVec/vecsPerChunk) * vecsPerChunk;
        if ( startVec != startChunkVector )    // Since not starting at modulo vecsPerChunk, need to add another chunk
            numChunks = numChunks + 1;
        unsigned int loadAddr = (startChunkVector / vecsPerChunk) * chunkWordSize;
        reg.write(VMEM_DAT_P, loadAddr & VMEM_DAT_P_ADR);
        unsigned int vecNum = loadAddr >> 3;    // User VectorLoadAddress=UserVectorNumber*8, hence UserVectorNumber=VectorLoadAddress/8
        //std::cout << "numChunks=" << numChunks << ", startChunkVector=" << startChunkVector << ", loadAddr=" << loadAddr << std::endl;

        fprintf(fp, "\n");
	if (dumpVecLocations) {
	    fprintf(fp, "                     111111 11112222 22222233 33333333 44444444 44555555 55556666\n");
	    fprintf(fp, "  Vector  01234567 89012345 67890123 45678901 23456789 01234567 89012345 67890123     Opcode Operand Condition   PS   TS     RSPG     DSPG FailCntA FailCntB Scope   TSU FreqT  DataCap  HistCap\n");
	}
	else {
	    fprintf(fp, "           111111 11112222 22222233 33333333 44444444 44555555 55556666\n");
	    fprintf(fp, "01234567 89012345 67890123 45678901 23456789 01234567 89012345 67890123     Opcode Operand Condition   PS   TS     RSPG     DSPG FailCntA FailCntB Scope   TSU FreqT  DataCap  HistCap\n");
	}
        fprintf(fp, "------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");

        std::vector<unsigned int > buffer;
        for ( unsigned int chunk = 0; chunk < numChunks; chunk++ ) {
            // Step 1: read chunkWordSize (64) word chunk of pattern memory
            buffer.clear();
            for ( unsigned int i = 0; i < chunkWordSize; i++  ) {
                unsigned int data = reg.read(VMEM_DAT);
                buffer.push_back(data);
            }

            unsigned int startIdx = 0;
            unsigned int stopIdx  = vecsPerChunk;

            // Step 2: Create/Dump 8 vectors for current chunk of pattern memory
            unsigned int vecIdx = startIdx;
            while ( vecIdx < stopIdx ) { // Loops though vecIdx = 0 to 7
                // Step 2.1: Extract vector data
                std::string vecStr;
                unsigned int bufIdx = 0;
                unsigned int chan = 0;
                while ( chan < chanPerSeg ) { // Loops through chan = 0 to 63
                    unsigned int VecDataA = 0;
                    unsigned int VecDataB = 0;
                    unsigned int VecDataC = 0;

                    if ( (chunk * vecsPerChunk + vecIdx) < numVec ) {
                        for ( unsigned int j = 0; j < chansToDump.size(); j++ ) {
                            unsigned int segFirstChanNum = (segNum - 1) * chanPerSeg;
                            unsigned int segLastChanNum = segNum * chanPerSeg - 1;
                            if ( (chansToDump[j] >= segFirstChanNum) && (chansToDump[j] <= segLastChanNum) ) {
                                unsigned int segChanNum = chansToDump[j]-segFirstChanNum;
                                if ( (segChanNum/chanPerWrd)*chanPerWrd == chan ) {
                                    unsigned int chanOffset = (chan == 0) ? segChanNum : (segChanNum % chan);
                                    unsigned int mask = 0xFF << (8*chanOffset);
                                    VecDataA += (buffer[bufIdx] & mask);
                                    VecDataB += (buffer[bufIdx+16] & mask);
                                    VecDataC += (buffer[bufIdx+32] & mask);
                                }
                            }
                        }
                    }

                    for ( unsigned int chan1 = 0; chan1 < chanPerWrd; chan1++ ) { // Loops though chan1 = 0 to 3
                        unsigned int vecBit = ((VecDataA & (1 << vecIdx)) + (2 * (VecDataB & (1 << vecIdx))) + (4 * (VecDataC & (1 << vecIdx)))) >> vecIdx;

                        std::stringstream ssVecBit;
                        ssVecBit << vecBit;
                        vecStr += ssVecBit.str();
                        VecDataA = VecDataA >> vecsPerChunk;
                        VecDataB = VecDataB >> vecsPerChunk;
                        VecDataC = VecDataC >> vecsPerChunk;
                    }
                    bufIdx += 1;
                    chan += chanPerWrd;
                    if ( (chan % 8) == 0 )
                        vecStr += " ";
                }

                // Step 2.2: Extract instruction/opcode
                unsigned int instIdx = (unsigned int)(vecIdx*2 + 48);
                unsigned int opc_0_31 = buffer[instIdx] & 0xffffffff;
                unsigned int opc_32_63 = buffer[instIdx + 1] & 0xffffffff;
                unsigned int ts   = (opc_0_31 >>  0) & 0xff;             // All, Short
                unsigned int ps   = (opc_0_31 >>  8) & 0xff;             // All, Short
                unsigned int dspg = (opc_0_31 >> 16) & 0x3;              // All
                unsigned int rspg = (opc_0_31 >> 18) & 0x3;              // All
                unsigned int fca  = (opc_0_31 >> 22) & 0x3;              // All
                unsigned int fcb  = (opc_0_31 >> 24) & 0x3;              // All
                unsigned int st   = (opc_0_31 >> 26) & 0x1;              // All
                unsigned int tsua = (opc_0_31 >> 27) & 0x1;              // All
                unsigned int fmt  = (opc_0_31 >> 28) & 0x1;              // All
                unsigned int operand = (opc_32_63 >>  0) & 0xfffff;      // All, Short
                unsigned int opcode  = (opc_32_63 >> 20) & 0x1f;         // All, Short
                unsigned int cond    = (opc_32_63 >> 25) & 0x7;          // All, Short
                unsigned int dc      = (opc_32_63 >> 28) & 0x3;          // All
                unsigned int hc      = (opc_32_63 >> 30) & 0x3;          // All
                if ( (chunk * vecsPerChunk + vecIdx) >= numVec ) {
                    opc_0_31 = 0;
                    opc_32_63 = 0;
                    ts   = 0;
                    ps   = 0;
                    dspg = 0;
                    rspg = 0;
                    fca  = 0;
                    fcb  = 0;
                    st   = 0;
                    tsua = 0;
                    fmt  = 0;
                    operand = 0;
                    opcode  = 0;
                    cond    = 0;
                    dc      = 0;
                    hc      = 0;
                }
                std::string instStr(OpcodeName[opcode]);

                // print line of output
		if (dumpVecLocations)
		    fprintf(fp, "%8d: %s %9s %7d %9s %4d %4d %8s %8s %8s %8s %5s %5s %5s %8s %8s\n",
			    vecNum,
			    vecStr.c_str(),
			    instStr.c_str(),
			    operand,
			    condName(cond),
			    ps,
			    ts,
			    rspgName(rspg),
			    dspgName(dspg),
			    fcName(fca),
			    fcName(fcb),
			    boolName(st),
			    boolName(tsua),
			    boolName(fmt),
			    dcName(dc),
			    hcName(hc));
		else
		    fprintf(fp, "%s %9s %7d %9s %4d %4d %8s %8s %8s %8s %5s %5s %5s %8s %8s\n",
			    vecStr.c_str(),
			    instStr.c_str(),
			    operand,
			    condName(cond),
			    ps,
			    ts,
			    rspgName(rspg),
			    dspgName(dspg),
			    fcName(fca),
			    fcName(fcb),
			    boolName(st),
			    boolName(tsua),
			    boolName(fmt),
			    dcName(dc),
			    hcName(hc));

                vecIdx = vecIdx + 1;
                vecNum = vecNum + 1;
            }
            fprintf(fp, "\n");
        }
        fprintf(fp, "\n");
    }
}


void GX_PatternLV::
DumpDspMemory(FILE *fp, unsigned int slotNum, unsigned int segNum, unsigned int startVec, unsigned int numVec)
{
    unsigned int chanPerSeg = 64;
    unsigned int chunkWordSize = 64;
    unsigned int chanPerWrd = 4;
    unsigned int vecsPerChunk = 8;
    
    Core::Register &reg = Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();
    
    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
	
	unsigned int numChunks = int((numVec + vecsPerChunk - 1) / vecsPerChunk);
	unsigned int startChunkVector = int(startVec/vecsPerChunk) * vecsPerChunk;
	if ( startVec != startChunkVector )    // Since not starting at modulo vecsPerChunk, need to add another chunk
	    numChunks = numChunks + 1;
	unsigned int loadAddr = (startChunkVector / vecsPerChunk) * chunkWordSize;
	
	fprintf(fp, "\n");
        fprintf(fp, "--- numChunks = %d, startChunkVector = %d, loadAddr = %d, ---\n\n", numChunks, startChunkVector, loadAddr);
	
        unsigned int *vmemData = (unsigned int *)malloc(numChunks * 64 * sizeof(unsigned int));
        if ( vmemData == NULL )
            return;


        ArrayOfInt dmaBuffer((int *)vmemData, numChunks * 64, false);

        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.setRegisterBus(regBus);
                reg.write(VMEM_DAT_P, loadAddr & VMEM_DAT_P_ADR);
        reg.dmaRead(VMEM_DAT, dmaBuffer);
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (LTXC::Cosmos::DmaInterrupt &err) {
                if (--tryCount <= 0) {
                    err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                    throw err;
                }
            }
            Cosmos::BaseException::clearException();
        }
        
	
	int num_vecs_displayed = 0;
        for ( unsigned int chunk = 0; chunk < numChunks && num_vecs_displayed < numVec; chunk++ ) {
	    fprintf(fp, "dumping chunk %d\n", chunk);
	    
	    std::vector<unsigned int > buffer;
	    
	    for ( unsigned int i = 0; i < 64; i++  )
		buffer.push_back(vmemData[chunk*64+i]);
	    
	    for ( unsigned int i = 0; i < 8 && num_vecs_displayed < numVec; i++  ) {
		for ( unsigned int j = 0; j < 8; j++  ) {
		    fprintf(fp, "0x%08x  ", buffer[i*8+j] & 0xFFFFFFFF);
		}
		
		num_vecs_displayed++;
		fprintf(fp, "\n");
	    }
        }
        fprintf(fp, "\n");
	
	free(vmemData);
    }
}


void GX_PatternLV::
ClearPatternMemory(PinML pins, 
		   unsigned int start_vec, 
		   unsigned int numVecs, 
		   std::set<int>& slotList, 
		   std::map<int, std::vector<unsigned int> >& segChanToDumpMap)
{
    // Clear pattern memory
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetGXDigitalFilter());
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    int numPins = iPins.GetNumPins();
    for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
	for (int pindex = 0; pindex < numPins; pindex++) {
	    const utl_PinSRec pinRec = iPins.GetFilteredPinRec(*si, pindex);
	    int res = pinRec.GetResource();
	    if (res >= 0) {
		unsigned int segId = pinRec.GetBoardSlot();
		std::map<int, std::vector<unsigned int> >::iterator segChanToDumpMapIterator = segChanToDumpMap.find(segId);
		unsigned int channum = pinRec.GetBoardChannel();
		if ( segChanToDumpMapIterator != segChanToDumpMap.end() ) {
		    std::vector<unsigned int>& chans = segChanToDumpMapIterator->second;
		    bool chanFound = false;
		    for ( unsigned int i = 0; i < chans.size(); i++ ) {
			if ( chans[i] == channum ) {
			    chanFound = true;
			    break;
			}
		    }
		    if ( !chanFound )
			chans.push_back(channum);
		} else {
		    std::vector<unsigned int> chans;
		    chans.push_back(channum);
		    segChanToDumpMap[segId] = chans;
		}
	    }
	}
    }

    // setup segments to be processed
    for ( LTXC::Core::SegmentRsrcIter segItr(patRsrcs); !segItr.atEnd(); ++segItr ) {
	LTXC::Core::Resource rsrc(*segItr);
	int slot = rsrc.getSlotId();
	if ( slotList.insert(slot).second ) {
	    ;   // add check later
	}
    }

    
    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter) {
	unsigned int slot = *iter;
	

	// clear pattern memory for segment 1
	std::cout << "Clear pattern memory for slot " << slot << " segment 1" << std::endl;
	GX_PatternLV::ClearMemory(slot, 1, start_vec, numVecs);

	// clear pattern memory for segment 2
	std::cout << "Clear pattern memory for slot " << slot << " segment 2" << std::endl;
	GX_PatternLV::ClearMemory(slot, 2, start_vec, numVecs);

	// clear pattern memory for segment 3
	std::cout << "Clear pattern memory for slot " << slot << " segment 3" << std::endl;
	GX_PatternLV::ClearMemory(slot, 3, start_vec, numVecs);
	
    }

}





int GX_PatternLV::
GetNumUSeqPins() const
{
  UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();
  return utlSrcPat.GetNumPinLists(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE);
}

UTL::StringS GX_PatternLV::
GetUSeqPinName(int useqPinIndex) const
{
    UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();
    return utlSrcPat.GetPinListName(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE, useqPinIndex);
}

UTL::PinML GX_PatternLV::
GetUSeqPins(int useqPinIndex) const
{
    UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();
    return utlSrcPat.GetPinListPins(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE, useqPinIndex);
}

bool IsInvalidInstLastVector(const UTLPatternMicroInstrData& microInst)
{
  boolean invalid_last_inst = FALSE;
  unsigned int type1 = (microInst.GetInstr() & UTL_GENERIC_TYPE1_MASK);
  if (
      (type1 == UTL_GENERIC_JUMP) ||
      (type1 == UTL_GENERIC_JUMP_SUB) ||
      (type1 == UTL_GENERIC_JUMP_SUB_INDIRECT) ||
      (type1 == UTL_GENERIC_COND_JUMP) ||
      (type1 == UTL_GENERIC_COND_JUMP_SUB) ||
      (type1 == UTL_GENERIC_COND_JUMP_SUB_INDIRECT) ||
      (type1 >= UTL_GENERIC_END_LOOPA && type1 <= UTL_GENERIC_END_LOOPD) ||
      (type1 >= UTL_GENERIC_END_CLOOPA && type1 <= UTL_GENERIC_END_CLOOPD) ||
      (type1 >= UTL_GENERIC_END_LOOPE && type1 <= UTL_GENERIC_END_LOOPH) ||
      (type1 >= UTL_GENERIC_END_CLOOPE && type1 <= UTL_GENERIC_END_CLOOPH) ||
      (type1 == UTL_GENERIC_END_LOOP_CPU) ||
      (type1 == UTL_GENERIC_RET_SUB) ||
      (type1 == UTL_GENERIC_COND_RET_SUB) ||
      (((type1 >= UTL_GENERIC_START_LOOPA) && (type1 <= UTL_GENERIC_START_LOOPD)) || (type1 == UTL_GENERIC_START_LOOP_CPU)) ||
      ((type1 >= UTL_GENERIC_START_CLOOPA && type1 <= UTL_GENERIC_START_CLOOPD) || (type1 >= UTL_GENERIC_START_CLOOPE && type1 <= UTL_GENERIC_START_CLOOPH))      
      )
      invalid_last_inst = true;

  return invalid_last_inst; 
}




// returns True if the vectors from the address given, and upto numVecsToCheck before
// contain micro-instructions that are invalid on the last vector of the pattern (pass
// in numVecsToCheck =2 to check the vector at address and address -1.
bool GX_PatternLV::
InvalidLastVector(unsigned int address, int numVecsToCheck, UTLPatternMicroInstrData& InvalidInst, unsigned& invaldVecOffset)
{
    // modLoadSize is true for MPPatAllocatorSUT, we have told the PatternLV is bigger than it is.
    // When this is true we will return false for the InvalidLastVector to prevent accssing an invalid vector.
    if (modLoadSize) return false;

    int patVecOffset = (address - m_parallelPhysicalAddr/8 - numVecsToCheck + 1) / m_dataRatio;
    if (patVecOffset < 0) return true;

    numVecsToCheck = (numVecsToCheck-1)/m_dataRatio +1;  // num source pat vectors
    // find the block that contains the target vectors
    UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();
    int blockSize = 0;
    int blockStart = 0;
    int numBlocks = utlSrcPat.GetNumBlocks();
    int blockNum = 0;
    for (blockNum = 0; blockNum < numBlocks; blockNum++) {
	blockSize = utlSrcPat.GetBlockSize(blockNum);
	blockStart = utlSrcPat.GetBlockStartOffset(blockNum);
	if (patVecOffset >= blockStart && patVecOffset < blockStart + blockSize) 
	    break;
    }

    int blockOffset = patVecOffset - blockStart;
    if (blockOffset < 0) return true;

    // get the micro-instructions for the block containing the target vector
    std::vector<int> microids;
   
    std::vector<int> microInstBlock = utlSrcPat.GetMicroInstrIds(blockNum, true);
    
    for (int vecIndex = 0; vecIndex < numVecsToCheck; vecIndex++) {
	microids.push_back(microInstBlock[blockOffset++]);
	if (blockOffset == blockSize && vecIndex < numVecsToCheck-1) {
	    // end of the block get the instructions for the next block
	    blockNum++;
	    microInstBlock = utlSrcPat.GetMicroInstrIds(blockNum, true);
	    blockSize = utlSrcPat.GetBlockSize(blockNum);
	    blockStart = utlSrcPat.GetBlockStartOffset(blockNum);
	    blockOffset =0;
	}
    }
 
    std::vector<int>::iterator instIdIter;
    bool invalidinstr = false;
    for (instIdIter = microids.begin(); instIdIter != microids.end() && invalidinstr == false; instIdIter++) {
	int microInstId = *instIdIter;
	UTLPatternMicroInstrData microData = utlSrcPat.GetMicroInstrData(microInstId);
	invalidinstr = IsInvalidInstLastVector(microData);
	if (invalidinstr) {
	    InvalidInst = microData;
	    invaldVecOffset = patVecOffset + instIdIter - microids.begin();
	}
    }

    return invalidinstr;
}


// Returns true if the address sepcified is in a scan chain and returns the scan Register number for that
// scan chain and the bit number in the scan chain.  If the address is not part of a scan chain false is
// returned and the scanRegNum and ScanVecBitNumber will be -1.
bool GX_PatternLV::
GetScanDatalogInfo(unsigned int address, unsigned int scanbit, int& scanRegNum, int& scanVecBitNumber) 
{
    scanRegNum = -1;
    scanVecBitNumber = -1;
    bool scanVec = false;
    unsigned int startAddr = (m_parallelPhysicalAddr/64)*8;

    if (addrToScanData.empty()) {
	UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();
	int numBlocks = utlSrcPat.GetNumBlocks();
	int scanReg = 1;
	int scanBit = 0;
	for (int block = 0; block < numBlocks; block++) {
	    std::vector<UTLScanLoadSupportData> scanData = utlSrcPat.GetScanBlockData(block);
	    std::vector<UTLScanLoadSupportData>::iterator scanDataItr;
	    for (scanDataItr = scanData.begin(); scanDataItr != scanData.end(); scanDataItr++) {
		GXScanVecData scanVecData(scanReg, scanBit);
		unsigned int srcVec = scanDataItr->SrcVec;
		unsigned int saddress = srcVec + startAddr;
		addrToScanData[saddress] = scanVecData;
		scanBit += scanDataItr->ChainSize;
		scanReg++;
	    }
	}
	
	// create the lookup for address to scanBitNumber
    }

    std::map<unsigned int, GXScanVecData>::iterator addrToBitIter = addrToScanData.find(address);
    if (addrToBitIter != addrToScanData.end()) {
	scanVec = true;
	scanVecBitNumber = scanbit - addrToBitIter->second.StartScanBit +1;
	scanRegNum = addrToBitIter->second.ScanRegister;
    }
	
    return scanVec;
}
    


    

#endif // !defined(STAND_ALONE)

void GX_PatternLV::testPortRegisterVldCallback( void (*callback)(unsigned int *, unsigned int) )
{
   testPort = callback;
}

void GX_PatternLV::callbackVldTest( unsigned int *vldStream, unsigned len )
{
   if ( testPort != NULL ) {
      (*testPort)( vldStream, len );
   }
}
// ***************************************************************************************
//     GX_PatternLVManager class
// ***************************************************************************************

GX_PatternLVManager* GX_PatternLVManager::m_pInstance = 0;    // static singleton pointer


// TODO: Fix this
#define MAX_SLOTS 100

GX_PatternLVManager::GX_PatternLVManager() : m_loadedSlots(MAX_SLOTS)
{
}

GX_PatternLVManager::~GX_PatternLVManager()
{
    m_pInstance = NULL;

#if defined(STAND_ALONE)
    std::vector<GX_PatternLV*>::iterator piter;
    for (piter = m_patlvidArray.begin(); piter != m_patlvidArray.end(); piter++) {
	GX_PatternLV* patlv = *piter;
	delete patlv;
    }
#endif // defined(STAND_ALONE)
	     
}

GX_PatternLVManager * GX_PatternLVManager::Instance()
{
    if ( m_pInstance == NULL ) {
        m_pInstance = new GX_PatternLVManager();
    }
    return m_pInstance;
}

// get pointer to GX_PatternLV instance indexed by PatternLVID, or create one if missing
GX_PatternLV * GX_PatternLVManager::GetPatternLV(const UTLInstrPatVarSupport& instVar)
{
    int plvid = instVar.GetID();
    if ( plvid < 0 )
        return NULL;

    // if plvid is beyond the array bounds, resize the array
    if ( plvid >= m_patlvidArray.size() )
        m_patlvidArray.resize(plvid + 1);

    // if needed, create an instance of GX_PatternLV
    if (m_patlvidArray[plvid] == NULL) 
	{
	    UTLInstrPatVarSupport PatLV(plvid);
	    GX_PatternLV* patlv = new GX_PatternLV(plvid);
#if !defined(STAND_ALONE)
            if (patlv->GetPatternSize() == 0) {
                // pattern did not finish constructor 
                delete patlv;
                return NULL;
            }
	    UTLSrcPatVarSupport srcPatlv = PatLV.GetSourcePatLV();
	    utl_IPinML iPins  = UTL_GetInternalPinML(srcPatlv.GetPins());
	    utl_HWAttr hwType = GetGXDigitalFilter();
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


// Returns the GX_PatternLV object for the patlvid, if one
// does not exist it is created even if there are no GX filtered
// pins (the tester contains GX baoards to the GX Translation).
GX_PatternLV * GX_PatternLVManager::
GetPatternLVForTranslation(const UTLInstrPatVarSupport& instVar)
{
    int plvid = instVar.GetID();
    if ( plvid < 0 )
        return NULL;

    // if plvid is beyond the array bounds, resize the array
    if ( plvid >= m_patlvidArray.size() )
        m_patlvidArray.resize(plvid + 1);

    // if needed, create an instance of GX_PatternLV
    if (m_patlvidArray[plvid] == NULL) 
	{
	    UTLInstrPatVarSupport PatLV(plvid);
	    GX_PatternLV* patlv = new GX_PatternLV(plvid);
	    m_patlvidArray[plvid] = patlv;

	    UTLPatternType patType = instVar.GetPatternType();
	    int dataRatio = patType.GetDataRatio();
	    patlv->SetDataRatio(dataRatio);
	}

    return m_patlvidArray[plvid];
}



// Store GX_PatternLV* indexed by pid
// replaces EV_TestProg::SetPatternPid (int pid, BaseStatusObj *pat)
void GX_PatternLVManager::SetParallelPatternPid(int pid, GX_PatternLV* GX_plv)
{
    if ( (pid >= 0) && (GX_plv != NULL) ) {

        // if pid is beyond the array bounds, resize the array
        if ( pid >= m_parallelPidArray.size() )
            m_parallelPidArray.resize(pid + 1);

        m_parallelPidArray[pid] = GX_plv;
        GX_plv->SetParallelPID(pid);
    }
}

// Clear GX_PatternLV* indexed by pid
// replaces EV_TestProg::SetPatternPid (int pid, BaseStatusObj *pat)
void GX_PatternLVManager::ResetParallelPatternPid(int pid)
{
    if ( (pid >= 0) && (pid < m_parallelPidArray.size())) {
        m_parallelPidArray[pid]->SetParallelPID(-1);
        m_parallelPidArray[pid] = NULL;
    }
}

GX_PatternLV *GX_PatternLVManager::GetParallelPatternPid(int pid)   
{
   if ((pid >= 0) && (pid < m_parallelPidArray.size()))
       return m_parallelPidArray[pid];
   return NULL;
}

// Store GX_PatternLV* indexed by pid
// replaces EV_TestProg::SetPatternPid (int pid, BaseStatusObj *pat)
void GX_PatternLVManager::SetScanPatternPid(int pid, GX_PatternLV* GX_plv)
{
    if ( (pid >= 0) && (GX_plv != NULL) ) {

        // if pid is beyond the array bounds, resize the array
        if ( pid >= m_scanPidArray.size() )
            m_scanPidArray.resize(pid + 1);

        m_scanPidArray[pid] = GX_plv;
        GX_plv->SetScanPID(pid);
    }
}

// Clear GX_PatternLV* indexed by pid
// replaces EV_TestProg::SetPatternPid (int pid, BaseStatusObj *pat)
void GX_PatternLVManager::ResetScanPatternPid(int pid)
{
    if ( (pid >= 0) && (pid < m_scanPidArray.size())) {
        m_scanPidArray[pid]->SetScanPID(-1);
        m_scanPidArray[pid] = NULL;
    }
}

GX_PatternLV *GX_PatternLVManager::GetScanPatternPid(int pid) 
{
    if ((pid >= 0) && (pid < m_scanPidArray.size()))
        return m_scanPidArray[pid];
    return NULL;
}

void GX_PatternLVManager::EnableSegmentLoading()
{
    for (int ii = 0; ii < m_loadedSlots.size(); ++ii) {
        m_loadedSlots[ii] = false;
    }
}

bool GX_PatternLVManager::IsSegmentToBeLoaded( int slot )
{
    if ( slot >= 0 && slot < m_loadedSlots.size() ) {
        return ! m_loadedSlots[slot];
    }
    return false;
}

void GX_PatternLVManager::DisableSegmentLoading( int slot )
{
    if ( slot >= 0 && slot < m_loadedSlots.size() ) {
        m_loadedSlots[slot] = true;
    }
}

// sbadalya 157757 05-26-2015
// remove the patternlv object from the manager and destruct
// the GX_PatternLV object.
void GX_PatternLVManager::
DeletePatternLV(unsigned int patlvid)
{
    if (patlvid >= 0 && patlvid < m_patlvidArray.size())
    {
        delete m_patlvidArray[patlvid];
        m_patlvidArray[patlvid] = NULL;
    }
}


