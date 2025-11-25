//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_PatternLV.cpp
// Created: Oct 22, 2010
// Description:
//


#include <XS_PatternLV.h>
#include <UTLCommonPatTypes.h>
#include <dev/UTLCommonPatTypes.h>
#include <dev/UTLCommonDigitalSupport.h>
#include <EV_Attr.hxx>
#include "dev/PinSupport.h"
#include <primitives.h>
#include <algorithm>

#if !defined(STAND_ALONE)

#include <rtts_stubs.h>
#include <XS_CpmPatternLoad.h>
#include <XS_DpmPatternLoad.h>
#include <XS_HWDecompressPatternLoad.h>
#include <HWT_Primitives.hxx>
#include <XS_MicroInstObj.h>
#include "include/tr_typedefs.h"
#include "include/dev/UTLCommonPatTypes.h"
#include "include/dev/UTLPatternSupport.h"
#include "include/dev/PinSupport.h"
#include <XS_MicroInstDef.h>
#include <XS_TimesetLookup.h>
#include <XS_GenericToSplit.h>
#include "include/tr_typedefs.h"
#include "include/dev/VirtArray.h"
#include "include/dev/UTLCommonPatTypes.h"
#include "support_lib/include/xs/XS_PatternWorkSpace.h"
#include "support_lib/include/xs/XS_PatternLV.h"
#include "include/dev/UTL_BaseWrapper.h"
#include "support_lib/include/UTL_BaseTranslator.h"
#include "include/dev/UTLPatternSupport.h"
#include "support_lib/include/xs/XS_PatternLVSupport.h"
#include "include/dev/PinSupport.h"
#include <dev/PinSupport.h>
#include "XS_ResourceAllocator.h"
#include <dev/UTLBurstSupport.h>
#include "include/user/UnisonObjects.h"
#include "include/user/UnisonVars.h"
#include "include/dev/PinSupport.h"
#include <dev/UTLDigitalSupport.h>
#include "include/user/UnisonVars.h"
#include "include/dev/PinSupport.h"
#include "include/user/UnisonInclude.h"
#include <XS_Plid.h>

#include <EVP_IdLookup.hxx>
#include <iostream>
#include <iterator>
#include "VirtualSegmentAllocator.hxx"
#include "UTLPropertyManager.h"
#include "XS_ResourceAllocator.h"

#endif // !defined(STAND_ALONE)
#include <XS_MicroInstDef.h>


const char* UTL_DIGITAL_TYPE = "FX";


#define MAX_X2_EXPANSION 4

extern const int VX6_RPT_DPMPIPELINE = 64;
extern const int VX6_RPT_MATCHPIPELINE = 145;
extern int const EV_MIN_KAP_VECTORS = 1;
extern int const EV_MAX_KAP_VECTORS = 256;
static const int EV_MIN_KAP_COUNTS = 16;
static const int MAX_XS_LOOP_COUNT = 0xFFFF; // 65535
static const int MIN_XS_LOOP_COUNT = 1;    
static const int MAX_XS_CPM_REPEAT_COUNT = 0xFFFF; // 65535 
static const int MIN_XS_CPM_REPEAT_COUNT = 1;


using namespace std;
using namespace XSPatWS;


XSRevNumber::
XSRevNumber():
    TSRevNumber()
    
{
    InitializeRevisionChangeData();
    InitializeSectionRevisions(XS_LAST_DATA_SECTION, XS_LAST_BLOCK_SECTION);
    UpdateReleaseSectionRevisions();

}

XSRevNumber::
~XSRevNumber()
    
{
}


void XSRevNumber::
InitializeRevisionChangeData()

{

    // Add revision change data following this, for example if revision is now 1 because XS_WS_GLOBAL_DATA changed to 
    // section revision 1, the following revChangeDefs code would be added: Note each new revision will add an entry
    // to the revChangeDefs data (see the SetupRevisionDataForWrite for more examples)

    /*
    TSRevChangeData changeData(1);                                                                         // new revision number is 1
    changeData.GetSectionChanges().push_back(TSsectChangeData(XS_WS_GLOBAL_DATA, TSGlobalSection, 1));     // caused by change in XS_WS_GLOBAL_DATA to changing to section revision 1
    revChangeDefs.push_back(changeData);
    */

}

void XSRevNumber::
ClearFileRevisions()
{
    filePatRevision = 0;
    fileBlockSectionRevs.clear();
    fileSectionRevs.clear();
    fileBlockSectionRevs.resize(XS_LAST_BLOCK_SECTION, 0);
    fileSectionRevs.resize(XS_LAST_DATA_SECTION, 0);
}


// Setup revision number info for unit test for writing the upf file (unit test API)
void XS_PatternLV::
SetupRevisionDataForWrite(int revNumberV)
{
    std::vector<TSRevChangeData> revChangeDefs;
    std::set<int> blkSectUsed;
    std::set<int> sectUsed;
    int XS_NEW_GLOBAL_SECT = XS_LAST_DATA_SECTION;
    int XS_NEW_GLOBAL_SECT2 = XS_LAST_DATA_SECTION+1;
    int XS_NEW_GLOBAL_SECT3 = XS_LAST_DATA_SECTION+2;
    int XS_NEW_BLOCK_SECT = XS_LAST_BLOCK_SECTION;
    
    switch (revNumberV) {
      case 0: {
          // simulate an write data for a rev 1 file.  The file will be rev 1 if it contains the new section.
          
          // modify rev defintions for rev 1
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);

          // set the new section used, this will make the rev for this translation be 1.
          sectUsed.insert(XS_NEW_GLOBAL_SECT);
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);

          
      }
      break;

      case 1: {
          // simulate an write data for a rev 1 file.  The file will be rev 1 if it contains the new section.
          
          // modify rev defintions for rev 1
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);

          // do no set the new section used, this will make the rev for this translation be 0.
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
          
      }
      break;

      case 2: {
          // simulate an write data for a rev 2 file.  The file will be rev 2 if it contains  if it contains XS_MICRO_TABLE_DATA
          // or rev 1 if it contains the XS_NEW_GLOBAL_SECT section, or rev 0 otherwise.
          
          // modify rev defintions for rev 2
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData2);

          // set the new section used, this will make the rev for this translation be 1 or 2 (2 if contains rpti).
          sectUsed.insert(XS_NEW_GLOBAL_SECT);
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

      case 3: {
          // simulate an write data for a rev 3 file.  The file will be 
          //   rev 3 if it contains  the XS_NEW_GLOBAL_SECT2
          //   rev 2 if it contains  the XS_MICRO_TABLE_DATA
          //   rev 1 if it contains  the XS_NEW_GLOBAL_SECT1
          
          // modify rev defintions for rev 3
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section XS_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);

          // set the new section2 used, this will make the rev for this translation be 3.
          sectUsed.insert(XS_NEW_GLOBAL_SECT2);
          sectUsed.insert(XS_NEW_GLOBAL_SECT3);
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;

      case 4: {
          // simulate an write data for a rev 3 file.  The file will be 
          //   rev 3 if it contains  the XS_NEW_GLOBAL_SECT2
          //   rev 2 if it contains  the XS_MICRO_TABLE_DATA
          //   rev 1 if it contains  the XS_NEW_GLOBAL_SECT1
          
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section XS_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);

          // don set the new section2 used, this will make the rev for this translation be 2 if rpti or rev 0.
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }

      break;
      case 5: {
          // simulate an write data for a rev 6 file.  The file will be 
          //   rev 3 if it contains  the XS_NEW_GLOBAL_SECT2
          //   rev 6 if it contains  the XS_MICRO_TABLE_DATA
          //   rev 1 if it contains  the XS_NEW_GLOBAL_SECT1
          //   rev 5 if it contains  the XS_LABEL_TABLE_DATA


          // define change def data for rev 6
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section XS_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section XS_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                         // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(XS_LABEL_TABLE_DATA, TSGlobalSection, 1));        // caused by modifying section XS_LABEL_TABLE_DATAXS_NEW_GLOBAL_SECT2 to rev 1
          revChangeDefs.push_back(changeData5);
          TSRevChangeData changeData6(6);                                                                           // new revision number is 6
          changeData6.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 2)); // caused by modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData6);

          sectUsed.insert(XS_NEW_GLOBAL_SECT2);
          sectUsed.insert(XS_NEW_GLOBAL_SECT3);
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
      case 6: {
          // simulate an write data for a rev 6 file.  The file will be 
          //   rev 3 if it contains  the XS_NEW_GLOBAL_SECT2
          //   rev 6 if it contains  the XS_MICRO_TABLE_DATA
          //   rev 1 if it contains  the XS_NEW_GLOBAL_SECT1
          //   rev 5 if it contains  the XS_LABEL_TABLE_DATA


          // define change def data for rev 6
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section XS_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section XS_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                         // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(XS_LABEL_TABLE_DATA, TSGlobalSection, 1));        // caused by modifying section XS_LABEL_TABLE_DATAXS_NEW_GLOBAL_SECT2 to rev 1
          revChangeDefs.push_back(changeData5);
          TSRevChangeData changeData6(6);                                                                           // new revision number is 6
          changeData6.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 2)); // caused by modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData6);

          sectUsed.insert(XS_NEW_GLOBAL_SECT);
          blkSectUsed.insert(XS_NEW_BLOCK_SECT);
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
      case 7: {

          // define change def data for rev 9
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section XS_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section XS_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                         // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(XS_LABEL_TABLE_DATA, TSGlobalSection, 1));        // caused by modifying section XS_LABEL_TABLE_DATAXS_NEW_GLOBAL_SECT2 to rev 1
          revChangeDefs.push_back(changeData5);
          TSRevChangeData changeData6(6);                                                                           // new revision number is 6
          changeData6.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 2)); // caused by modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData6);
          TSRevChangeData changeData7(7);                                                                 // new revision number is 7
          changeData7.GetSectionChanges().push_back(TSsectChangeData(XS_WS_MICROID, TSBlockSection, 1));  // caused by modifying the rev for XS_WS_MICROID
          revChangeDefs.push_back(changeData7);
          TSRevChangeData changeData8(8);                                                                // new revision number is 6
          changeData8.GetSectionChanges().push_back(TSsectChangeData(XS_XREF_DATA, TSGlobalSection, 1)); // caused by modifying the rev for XS_XREF_DATA
          revChangeDefs.push_back(changeData8);
          TSRevChangeData changeData9(9);                                                                // new revision number is 6
          changeData9.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_INST_REF_TABLE_DATA, TSGlobalSection, 1)); // caused by modifying the rev for XS_XREF_DATA
          revChangeDefs.push_back(changeData9);

          sectUsed.insert(XS_NEW_GLOBAL_SECT);
          blkSectUsed.insert(XS_NEW_BLOCK_SECT);
          blkSectUsed.insert(XS_WS_MICROID);
          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }

      break;
    }
}


// Setup revision number info for unit test for reading the upf file (unit test API)
void XS_PatternLV::
SetupRevisionDataForRead(int revNumberV)
{
    std::vector<TSRevChangeData> revChangeDefs;
    std::vector<int> releaseBlockSectionRevs;
    std::vector<int> releaseSectionRevs;
    std::set<int> blkSectUsed;
    std::set<int> sectUsed;

    int XS_NEW_GLOBAL_SECT = XS_LAST_DATA_SECTION;
    int XS_NEW_GLOBAL_SECT2 = XS_LAST_DATA_SECTION+1;
    int XS_NEW_GLOBAL_SECT3 = XS_LAST_DATA_SECTION+2;
    int XS_NEW_BLOCK_SECT = XS_LAST_BLOCK_SECTION;

    switch (revNumberV) {
      case 0: {

          // define change def data for rev 4
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section XS_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section XS_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);

          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
      case 1: {
          // set the release to a release newer than the upf, Release revision is 6, reading files from 0, 1, 2, and 3

          // define change def data for rev 6
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 1)); // caused by modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section XS_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section XS_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                         // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(XS_LABEL_TABLE_DATA, TSGlobalSection, 1));        // caused by modifying section XS_LABEL_TABLE_DATAXS_NEW_GLOBAL_SECT2 to rev 1
          revChangeDefs.push_back(changeData5);
          TSRevChangeData changeData6(6);                                                                           // new revision number is 6
          changeData6.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 2)); // caused by modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData6);

          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
    case 2: {
          // define change def data for rev 9
          TSRevChangeData changeData(1);                                                                         // new revision number is 1
          changeData.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT
          revChangeDefs.push_back(changeData);
          TSRevChangeData changeData2(2);                                                                           // new revision number is 2
          changeData2.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 1)); // caused by adding modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData2);
          TSRevChangeData changeData3(3);                                                                         // new revision number is 3
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT2, TSGlobalSection, 0));    // caused by adding new section XS_NEW_GLOBAL_SECT2
          changeData3.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_GLOBAL_SECT3, TSGlobalSection, 0));    // and adding new section XS_NEW_GLOBAL_SECT3
          revChangeDefs.push_back(changeData3);
          TSRevChangeData changeData4(4);                                                                         // new revision number is 4
          changeData4.GetSectionChanges().push_back(TSsectChangeData(XS_NEW_BLOCK_SECT, TSBlockSection, 0));      // caused by adding new section XS_NEW_BLOCK_SECT
          revChangeDefs.push_back(changeData4);
          TSRevChangeData changeData5(5);                                                                         // new revision number is 5
          changeData5.GetSectionChanges().push_back(TSsectChangeData(XS_LABEL_TABLE_DATA, TSGlobalSection, 1));        // caused by modifying section XS_LABEL_TABLE_DATAXS_NEW_GLOBAL_SECT2 to rev 1
          revChangeDefs.push_back(changeData5);
          TSRevChangeData changeData6(6);                                                                           // new revision number is 6
          changeData6.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_TABLE_DATA, TSGlobalSection, 2)); // caused by modifying the rev for XS_MICRO_TABLE_DATA
          revChangeDefs.push_back(changeData6);
          TSRevChangeData changeData7(7);                                                                 // new revision number is 7
          changeData7.GetSectionChanges().push_back(TSsectChangeData(XS_WS_MICROID, TSBlockSection, 1));  // caused by modifying the rev for XS_WS_MICROID
          revChangeDefs.push_back(changeData7);
          TSRevChangeData changeData8(8);                                                                // new revision number is 6
          changeData8.GetSectionChanges().push_back(TSsectChangeData(XS_XREF_DATA, TSGlobalSection, 1)); // caused by modifying the rev for XS_XREF_DATA
          revChangeDefs.push_back(changeData8);
          TSRevChangeData changeData9(9);                                                                // new revision number is 6
          changeData9.GetSectionChanges().push_back(TSsectChangeData(XS_MICRO_INST_REF_TABLE_DATA, TSGlobalSection, 1)); // caused by modifying the rev for XS_XREF_DATA
          revChangeDefs.push_back(changeData9);

          revNumber.ModifyRevDefitionData(revChangeDefs, blkSectUsed, sectUsed);
      }
      break;
    }
}




// ***************************************************************************************
//     XS_PatternLVManager class
// ***************************************************************************************


XS_PatternLVManager* XS_PatternLVManager::m_instance = 0;    // static singleton pointer

XS_PatternLVManager::XS_PatternLVManager()
{
}

XS_PatternLVManager::~XS_PatternLVManager()
{
  for (std::vector<XS_PatternLV*>::iterator iter(m_patlvidArray.begin()); iter != m_patlvidArray.end(); ++iter) {
    if (*iter) {
      delete *iter;
    }
  }
  m_patlvidArray.clear();
  m_pidArray.clear();
  m_patLookup.clear();
  m_LookupIdToPatlvId.clear();
  m_instance = NULL;
}

XS_PatternLVManager * XS_PatternLVManager::Instance()
{
  if (m_instance == NULL) {
    m_instance = new XS_PatternLVManager();
  }
  return m_instance;
}

// get pointer to XS_PatternLV instance indexed by PatternLVID, or create one if missing
XS_PatternLV* XS_PatternLVManager::
GetPatternLV(int plvid)
{
  if (plvid < 0)
    return NULL;
  
  // if plvid is beyond the array bounds, resize the array
  if (plvid >= m_patlvidArray.size())
    m_patlvidArray.resize(plvid + 1);
  
  // if needed, create an instance of XS_PatternLVExec
  if (m_patlvidArray[plvid] == NULL)
    {
      UTLInstrPatVarSupport PatLV(plvid);
      UTLPatternType pattype = PatLV.GetPatternType();
      UTLPatternSupport pat = PatLV.GetParent();

      int data_ratio = pattype.GetDataRatio();
      switch (data_ratio) {
      case 1:
      case 2: 
        XS_PatternLV* patlv = new XS_NormPatternLV(plvid); 
	m_patlvidArray[plvid] = patlv;
        int content = patlv->GetPatternContent();
        int slice = patlv->GetDigitalSlice();
        XSPatLookupId lookupId(pat, content, slice);
        m_patLookup[lookupId] = patlv;
        m_LookupIdToPatlvId[plvid] = (int64)lookupId;
	break;
      }
    }  
  
  return m_patlvidArray[plvid];
}

// get PatternLV that matches these criteria. Slice is optional. If slice is not specified
// and there is more than one, this function returns the first one in the list.
XS_PatternLV * XS_PatternLVManager::
GetPatternLV(const char* name, int patContent, UTLDigitalSlice slice)
{
    for (vector<XS_PatternLV*>::const_iterator m_patlvidArrayIter = m_patlvidArray.begin(); m_patlvidArrayIter != m_patlvidArray.end(); m_patlvidArrayIter++)
    {
        XS_PatternLV* patlv = *m_patlvidArrayIter;
        // if slice was not specified or slice matches the patternlv slice AND
        // pattern type matches the pattern lv type AND
        // pattern name matches patternlv name
        if (patlv &&
            ((slice == UTLDigitalSlice(-1,-1)) || (patlv->GetDigitalSlice() == static_cast<int>(slice))) &&
            (patlv->GetPatternContent() == patContent) &&
            name && strcmp(patlv->GetName(), name) == 0)
            return patlv;
    }
    return NULL;
}

// get PatternLV that matches these criteria. Slice is optional. If slice is not specified
// and there is more than one, this function returns the first one in the list.
XS_PatternLV * XS_PatternLVManager::
GetPatternLV(UTLPatternSupport patSupport, int patContent, UTLDigitalSlice slice)
{
    XSPatLookupId lookupId(patSupport, patContent, slice);
    if (m_patLookup.find(lookupId) != m_patLookup.end())
        return m_patLookup[lookupId];

    return NULL;
}

#if !defined(STAND_ALONE)

// Store XS_PatternLV* indexed by pid 
// replaces EV_TestProg::SetPatternPid (int pid, BaseStatusObj *pat)
void XS_PatternLVManager::
SetPatternPid(int pid, XS_PatternLV* xs_plv)
{
    if ((pid >= 0) && (xs_plv != NULL)) {
    
	// if pid is beyond the array bounds, resize the array
	if (pid >= m_pidArray.size())
	    m_pidArray.resize(pid + 1);

	m_pidArray[pid] = xs_plv;
    }
}


// Get pointer to XS_PatternLV instance indexed by PID
// Replaces BaseStatusObj * EV_TestProg::GetPatternPid (int pid)
XS_PatternLV* XS_PatternLVManager::
GetPatternPid(int pid)
{
    if ((pid >= 0) && (pid < m_pidArray.size()))
	return m_pidArray[pid];
    return NULL;
} 



utl_HWAttr &GetXSDigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        static int const XS_HWTypeFX1  = PM->GetHardwareType("FX1");
        static int const XS_HWTypeFXHV = PM->GetHardwareType("FXHV");
        static int const XS_HWTypeFX2 = PM->GetHardwareType("FX2");
        static int const XS_HWTypeFXHS = PM->GetHardwareType("FXHS");

	DigitalFilter.Add(XS_HWTypeFX1);
	DigitalFilter.Add(XS_HWTypeFXHV);
	DigitalFilter.Add(XS_HWTypeFX2);
	DigitalFilter.Add(XS_HWTypeFXHS);
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

#endif // !defined(STAND_ALONE)

// sbadalya 157757 05-26-2015
// remove the patternlv object from the manager and destruct
// the XS_PatternLV object.
void XS_PatternLVManager::
DeletePatternLV(unsigned int patlvid)
{
    if (patlvid >= 0 && patlvid < m_patlvidArray.size())
    {
        UTLInstrPatVarSupport PatLV(patlvid);
        UTLPatternSupport pat = PatLV.GetParent();

        XS_PatternLV* patlv = m_patlvidArray[patlvid];
        if (m_LookupIdToPatlvId.find(patlvid) != m_LookupIdToPatlvId.end()) {
            XSPatLookupId lookupId = m_LookupIdToPatlvId[patlvid];
            m_patLookup.erase(lookupId);
            m_LookupIdToPatlvId.erase(patlvid);
        }
        delete patlv;
        m_patlvidArray[patlvid] = NULL;
    }
}

const ScanConfiguration& XS_PatternLVManager::
GetLoadedScanConfiguration() const
{
    return m_loadedScanConfiguration;
}

void XS_PatternLVManager::
ClearLoadedScanConfiguration()
{
    m_loadedScanConfiguration.clear();
}

void XS_PatternLVManager::
SetLoadedScanConfiguration(const ScanConfiguration& scanConfiguration)
{
    m_loadedScanConfiguration = scanConfiguration;
}





// ***************************************************************************************
//     XS_PatternLV class
// ***************************************************************************************

int XS_PatternLV::GetTesterChannelForSlot(int slot)
{
    const int slotsPerCrate = 32;
    const int tchansPerCrate = 128;
    const int firstTesterChannelPerSlot[] = {
        -1,  -1,  -1,  -1,  -1,  -1,  -1,  -1, -1,  -1,  -1,  -1,  96,  64,  32,   0,
        -1,  16,  48,  80, 112,  -1,  -1,  -1, -1,  -1,  -1,  -1,  -1,  -1,  -1,  -1,
    };
    slot -= 1;                        // slots are 1-referenced
    int index = slot % slotsPerCrate; // slot number within the crate
    return (firstTesterChannelPerSlot[index] + tchansPerCrate * ((slot) / slotsPerCrate));
}


XS_PatternLV::
XS_PatternLV(int patlvid):
  m_TC(0),
  PatLVId(patlvid),
  PatLV(patlvid),
  PatternWorkSpace(NULL),
  FromPat (NULL),
  ToPat (NULL),
  Pmid (-1),
  PmidOffset (0),
  ResolvedSyncRefs(NULL),
  Pid(0),
  XSXref(NULL),
  XSMicroRefs(NULL),
  XSLabelTable(NULL),
  pinlist(),
  signalHeaderPinlist(),
  PhysicalAddr(-1),
  LoaderStatus(XS_PatternStale | XS_InitialLoad),
  SyncRefMapping(),
  PatternSize(0),
  PatternCount(0),
  StopKAVectors(),
  CurrentKeepAlivePattern((XS_PatternLV *)0x1),	// This is not an error (pointer is not exposed). Needed to insure that if no active KA that the STOP gets updated
  TransitionVecKapPattern(NULL),
  DspSelectInfo(),
  SlotToScanPinsSetMap(),
  SlotToScanShiftDataMap(),
  TesterChannelToPgidMap(),
  StopLocations(),
  revNumber(),
  validData(true),
  m_PatternLoadCount(0),
  m_PatternDataTransactionCount(0)
{ //  LoaderStatus (XS_PatternStale | XS_InitialLoad, 1, 1),
  //  check_skip_loading(XS_PatternStale, 1, 1),
  //  force_pattern_reload(XS_Synced, 1, 1),
 
    UTLPatternSupport utlPat = PatLV.GetParent();
    int revValue = utlPat.GetUnitTestRevCheckValue();
    
#if !defined(STAND_ALONE)
    validData = ReadFileData();
#else
    pinlist = PatLV.GetPinList();
    signalHeaderPinlist = PatLV.GetPinList();

    // Check to see if unit test for checking pattern revsion
    if (revValue >= 0)
        SetupRevisionDataForWrite(revValue);

#endif // !defined(STAND_ALONE)

}

XS_PatternLV::
XS_PatternLV():
  PatLVId(-1),
  PatLV(-1),
  PatternWorkSpace(NULL),
  FromPat (NULL),
  ToPat (NULL),
  Pmid (-1),
  PmidOffset (0),
  ResolvedSyncRefs(NULL),
  Pid(0),
  XSXref(NULL),
  XSMicroRefs(NULL),
  XSLabelTable(NULL),
  PhysicalAddr(-1),
  LoaderStatus(XS_PatternStale | XS_InitialLoad),
  PatternSize(0),
  PatternCount(0),
  CurrentKeepAlivePattern((XS_PatternLV *)0x1),	// This is not an error (pointer is not exposed). Needed to insure that if no active KA that the STOP gets updated
  TransitionVecKapPattern(NULL),
  StopLocations(),
  TesterChannelToPgidMap(),
  SlotToScanShiftDataMap(),
  SlotToScanPinsSetMap(),
  DspSelectInfo(),
  StopKAVectors(),
  SyncRefMapping(),
  signalHeaderPinlist(),
  pinlist(),
  m_TC(0),
  m_PatternLoadCount(0),
  m_PatternDataTransactionCount(0)
{
}

bool XS_PatternLV::ReadFileData()
{
#if !defined(STAND_ALONE)

    UTLPatternSupport utlPat = PatLV.GetParent();
    int revValue = utlPat.GetUnitTestRevCheckValue();

    // Check to see if unit test for checking pattern revsion
    if (revValue >= 0)
        SetupRevisionDataForRead(revValue);

    int revisionDataSize = 0;
    revNumber.UpdateFileRevisions();
    int numBytes =  PatLV.GetTSData((int)XS_REVISION_DATA_SIZE, (void *)&revisionDataSize, sizeof(int), false);
    if (numBytes <= 0) {
        revNumber.ClearFileRevisions();
    }
    else {
        std::vector<unsigned int> data;
        data.resize(revisionDataSize);
        void* dataBuffer = &data[0];

        int bytesRead = PatLV.GetTSData(XS_REVISION_DATA, dataBuffer, revisionDataSize*sizeof(int), false);
        if (bytesRead != -1) {
            revNumber.Deserialize(data);
            bool validRevision = revNumber.CheckRevision();
            if (validRevision == false) {
                UTLSrcPatVarSupport srcPatVar = PatLV.GetSourcePatLV();
                std::string fileName;
                int line=0;
                bool bstatus = srcPatVar.GetFileAndLine(0, fileName, line);

                validData = false;
                std::string msg("Unable to create the XS pattern object for ");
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
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to read the XS pattern revision number data");
            return false;
        }
    }




    int num_bytes = PatLV.GetTSData(XS_PATTERN_SIZE, (void*)&PatternSize, sizeof(int), false);
   // bytes read will be 0 in the case of translation if the RecreateLV happens before the DMD_PatternLV
    // object has been created. This can happen if the pattern is modified before the initial run of the
    // program (in that case the initial Translate will create the Translated PatternLV object by reading
    // it from disk, then will translate the pattern. The translation will create the DMD_PatternLV object
    // after RecreateLV is called.
    if (num_bytes != 0) {

	if (num_bytes != sizeof(int)) {
            char errMsg[1024];
	    sprintf(errMsg, "FX1: Unable to load pattern \"%s\". The pattern contains an incomplete translation. Please recompile the pattern.", (const char*)PatLV.GetName());
	    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
	    return false;
	}
	
	// Get micro instruction table
	int micro_inst_table_size = 0;
	num_bytes =  PatLV.GetTSData(XS_MICRO_TABLE_DATA_SIZE, (void*)&micro_inst_table_size, sizeof(int), false);
	if (num_bytes > 0) {
	    
	    std::vector<int> microinst_data;
	    int num_elements = (micro_inst_table_size -1)/4 +1;
	    microinst_data.resize(num_elements);
	    void* data_buffer = &microinst_data[0];
	    int bytes_read =  PatLV.GetTSData((int)XS_MICRO_TABLE_DATA, data_buffer, micro_inst_table_size, false);
	    if (bytes_read != micro_inst_table_size) {
                validData = false;
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Uanble to read the MicroInstTable data");
		// error cannot read the MicroInstTable object.
		return false;
	    }
	    
	    XS_MicroInstTable* MicroInstrTable = XS_MicroInstDataManager::Instance()->GetMicroInstTable(PatLV.GetID());
	    MicroInstrTable->Deserialize(microinst_data);
	}
	
	// load the xref data
	
	int xref_size = 0;
	num_bytes =  PatLV.GetTSData(XS_XREF_DATA_SIZE, &xref_size, sizeof(int), false);
	if (num_bytes > 0) {
	    
	    std::vector<int> xref_data;
	    int num_elements = (xref_size -1)/4 +1;
	    xref_data.resize(num_elements);
	    void* data_buffer = &xref_data[0];
	    int bytes_read =  PatLV.GetTSData(XS_XREF_DATA, data_buffer, xref_size, false);
	    if (bytes_read != xref_size) {
		// error cannot read the Xref data.
                validData = false;
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Uanble to read the Xref data");
		return false;
	    }
	    
	    XSXref = new XSGenericPatXref();
	    XSXref->Deserialize(xref_data); 
	}
	
	// Get TS label table
	int label_table_size = 0;
	num_bytes =  PatLV.GetTSData(XS_LABEL_TABLE_DATA_SIZE, &label_table_size, sizeof(int), false);
	if (num_bytes > 0) {
	    
	    std::vector<int> label_table_data;
	    int num_elements = (label_table_size -1)/4 +1;
	    label_table_data.resize(num_elements);
	    void* data_buffer = &label_table_data[0];
	    int bytes_read =  PatLV.GetTSData(XS_LABEL_TABLE_DATA, data_buffer, label_table_size, false);
	    if (bytes_read != label_table_size) {
		// error cannot read the LabelTable data.
                validData = false;
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Uanble to read the LabelTable data");
		return false;
	    }
	    
	    XSLabelTable = new XS_TSLabelTable();
	    XSLabelTable->Deserialize(label_table_data); 
	}


	num_bytes = PatLV.GetTSData(XS_DPM_PATTERN_COUNT, (void*)&PatternCount, sizeof(int), false);
	if (num_bytes == 0)
	    PatternCount = 0;  // pattern is a cpm pattern and count is not saved for cpm patterns.
	
	// Get TS MicroInstrRef table - contains refs added by tranlation for LDA and Loops
	int micro_ref_table_size = 0;
	num_bytes =  PatLV.GetTSData(XS_MICRO_INST_REF_TABLE_DATA_SIZE, &micro_ref_table_size, sizeof(int), false);
	if (num_bytes > 0) {
	    
	    std::vector<int> micro_ref_table_data;
	    int num_elements = (micro_ref_table_size -1)/4 +1;
	    micro_ref_table_data.resize(num_elements);
	    void* data_buffer = &micro_ref_table_data[0];
	    int bytes_read =  PatLV.GetTSData(XS_MICRO_INST_REF_TABLE_DATA, data_buffer, micro_ref_table_size, false);
	    if (bytes_read != micro_ref_table_size) {
		// error cannot read the MicroInstRefTable data.
                validData = false;
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Uanble to read the MicroInstRefTable data");
		return false;
	    }
	    
	    XSMicroRefs = new XS_TSMicroRefTable();
	    XSMicroRefs->Deserialize(micro_ref_table_data); 
	}
	
    }
	
	const UTL::PinML pat_pins = PatLV.GetPins();
	pinlist = GetFilteredPgidPins(pat_pins);
        signalHeaderPinlist = PatLV.GetPinList();
#endif
    m_TC++;
    return true;
}

void XS_PatternLV::Clear()
{

    delete XSXref;
    XSXref = NULL;

    delete XSLabelTable;
    XSLabelTable = NULL;
    
    delete XSMicroRefs;
    XSMicroRefs = NULL;

    delete PatternWorkSpace;
    PatternWorkSpace = NULL;
#if !defined(STAND_ALONE)
    XS_MicroInstObjManager::Instance()->ClearMicroInstObj(PatLV.GetID());
#endif
    m_LoopMap.clear();
    m_RptMap.clear();
    m_TC++;
}

void XS_PatternLV::RemapPattern()
{
    Clear();
    validData = ReadFileData();
#if !defined(STAND_ALONE)
    SetLoaderStatus(XS_PatternStale | XS_InitialLoad);
#endif
}
 

XS_PatternLV::
~XS_PatternLV()
  
{
    Clear();
#if !defined(STAND_ALONE)
    VirtualSegmentAllocator::UnsubmitPatternId(Pid);
#endif

}

//-------------------------------------------------------------------------------------------------------
// Create the PatternWorkSpace object, and open it in the specified mode.
//-------------------------------------------------------------------------------------------------------
void XS_PatternLV::
OpenSession(XSPatWS::XS_PatternWorkSpaceMode mode)
{
    if (PatternWorkSpace)
        CloseSession();
    std::vector<int> wsPins = PatLV.GetPinList();
    PatternWorkSpace = new XSPatWS::XS_PatternWorkSpace(mode, wsPins, true,  &PatLV);
}

//-------------------------------------------------------------------------------------------------------
// Return a pointer to the PatternWorkSpace object.
//-------------------------------------------------------------------------------------------------------
 XSPatWS::XS_PatternWorkSpace* XS_PatternLV::
GetWSPtr()
{

    return PatternWorkSpace;
}


//-------------------------------------------------------------------------------------------------------
// CloseSession, Complete the session, if changes were made SessionComplete method will be called
// on the workspace which will flush the changes.  The return status will be true on success and
// false if there was a problem.
//-------------------------------------------------------------------------------------------------------
bool XS_PatternLV::
CloseSession()
{
    bool status = PatternWorkSpace->SessionComplete();
    if (PatternWorkSpace->GetMode() == XS_WS_SEQ) {

        // Set the revision number and write the section revision data to the file
        SetRevNumberFromContents();
        std::vector<unsigned int> revNumData;
        SerializeRevNumberData(revNumData);
        if (revNumData.size() > 0 ) {
            // write the rev number data to the file
            int revDataSize = revNumData.size();
            
            bool allocStatus = PatLV.AllocTSData(XS_REVISION_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
            if ( !allocStatus )
                return false;
            
            allocStatus = PatLV.AllocTSData(XS_REVISION_DATA, revDataSize* sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
            if ( !allocStatus )
                return false;
            
            allocStatus = PatLV.SetTSData(XS_REVISION_DATA_SIZE, &revDataSize, sizeof(unsigned int));
            if ( !allocStatus )
                return false;
            
            allocStatus = PatLV.SetTSData(XS_REVISION_DATA, revNumData.data(), sizeof(unsigned int)*revDataSize);
            if ( !allocStatus )
                return false;
        }


        PatLV.CloseInstrVarFile();
    }
    delete PatternWorkSpace;
    PatternWorkSpace = NULL;


    return status;

}
    

#if !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------------
// Returns filtered list of pins in terms of the pgids for this pattern (XS digital pins only, no NULL pins)
//-------------------------------------------------------------------------------------------------------
const std::vector<int>& XS_PatternLV::
GetPinPgidList() const
{
    return pinlist;
}

//-------------------------------------------------------------------------------------------------------
// Returns filtered list of pins in terms of the pgids for the specified PinML 
// (XS digital pins only, no NULL pins)
//-------------------------------------------------------------------------------------------------------
std::vector<int> XS_PatternLV::
GetFilteredPgidPins( const UTL::PinML& pinml_pins)
{
    std::vector<int> validPins;
    UTL::PinML patPinML = PatLV.GetPins();
    // Filtering NULL pins and HW types out now.
    UTL::PinML patternPins;        // Will contain the filtered pins when done.
    utl_IPinMLIter pinItr;
    if (pinml_pins.Valid()) {
        utl_IPinML ipins = UTL_GetInternalPinML(pinml_pins);
        // Disable NULL_PINS and pins not of this hwType
	ipins.SetFilter(GetXSDigitalFilter());
        for (pinItr = ipins.Begin(UTL_SiteInfo::GetFirstActiveSite()); !pinItr.End(); pinItr++) {
            int pgid = (*pinItr).GetPgid();
            validPins.push_back(pgid);
        }
    }

    return validPins;
}

#endif

const char* XS_PatternLV::
GetName() const
{
    static std::string rval; // persistent string that we can return a pointer to

#if defined (STAND_ALONE)
  UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
  rval = src_patlv.GetName();
#else
  rval = (const char *)PatLV.GetName();
#endif   
  return rval.c_str();
}


UTLPatternType XS_PatternLV::
GetPatternType() const
{
    return PatLV.GetPatternType();
}

bool XS_PatternLV::
IsCpmPatternType() const
{
    return (PatLV.GetPatternType().GetPatternContent() == XS_CPM_PAT);
}

bool XS_PatternLV::
IsDpmPatternType() const 
{
    return (PatLV.GetPatternType().GetPatternContent() == XS_DPM_PAT);
}

bool XS_PatternLV::
IsKapPatternType() const
{
    return (PatLV.GetPatternType().GetPatternContent() == UTL_KAP_PAT);
}

bool XS_PatternLV::
IsScanPatternType() const
{
    return (PatLV.GetSourcePatLV().GetPatternType().GetPatternContent() == UTL_SCAN_PAT);
}

UTLPatternContent XS_PatternLV::
GetPatternContent() const
{
    return (UTLPatternContent)PatLV.GetPatternType().GetPatternContent();
}

int  XS_PatternLV::
GetDataRatio() const
{
  return PatLV.GetPatternType().GetDataRatio();
}

int  XS_PatternLV::
GetDigitalSlice() const
{
  return (int)UTLDigitalSlice(PatLV.GetDomainId(), PatLV.GetPatternType().GetDataRatio());
}

int XS_PatternLV::
GetPatternCount() const
{
    int rval = PatternCount;
    //
    // add in the lengths of the scan chains and subtract off the background vectors
    if (IsScanPatternType())
    {
        UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
        std::vector<std::pair<int, int> > scanOffsets = src_patlv.GetScanVectorList();
        for (std::vector<std::pair<int, int> >::const_iterator nextScanIter = scanOffsets.begin(); nextScanIter != scanOffsets.end(); nextScanIter++)
            rval += nextScanIter->second - 1;
    }
    return rval;
}


   
const XSPatternMicroInstrData* XS_PatternLV::
GetMicroInstData(XSmicro_instr_id uid) const
{
    XS_MicroInstTable* MicroInstrTable = XS_MicroInstDataManager::Instance()->GetMicroInstTable(PatLV.GetID());
    static XSPatternMicroInstrData microdata;
    microdata.Clear();
    switch (uid.id.inst_id)
    {
    case XS_MICRO_ID_NOP:
        microdata.SetInstr(EVi_VX6_NOP);
        return (&microdata);
        break;
    case XS_MICRO_ID_SHD:
    case XS_MICRO_ID_RPT:         
    case XS_MICRO_ID_RPTP:
    case XS_MICRO_ID_RPT_DPM:
    case XS_MICRO_ID_RPT_MATCH:
    case XS_MICRO_ID_RPTP_DPM:
    case XS_MICRO_ID_RPTP_MATCH:
        microdata.SetInstr(EVi_VX6_RPT);
        microdata.SetValue(uid.id.repeat_count);
        return (&microdata);
        break;
    default:
        return MicroInstrTable->GetMicroInstData(uid.id.inst_id);
    }
    return NULL;
}
const XSPatternMicroInstrData* XS_PatternLV::
GetMicroInst(int vector_offset) const
{
    const XSPatternMicroInstrData* micro_data = NULL;
    if (PatternWorkSpace == NULL) const_cast<XS_PatternLV*>(this)->OpenSession(XSPatWS::XS_WS_RND);
    XSmicro_instr_id microid;
    microid.data = (PatternWorkSpace) ? PatternWorkSpace->GetMicroInstId(vector_offset) : -1;
    return GetMicroInstData(microid);
}

#if !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------------
// Returns list of pattern pins used by this patternlv object at the specified vector.
// This returns the Pgid which represents pin order of the specified vector.
//-------------------------------------------------------------------------------------------------------
UTL::PinML XS_PatternLV::
GetPatternPins(int vec_offset)
{
  // UPDATE UDIG HELP  - I don't think this is used any more, the pin order infom
  // should come from the src pattern I think

  const UTL::PinML patpins = PatLV.GetPins();
  return patpins;
}

//--------------------------------------------------------------------------------
// Parses the current Pattern to see if there exist any LCn or LCRn micro-instructions
//--------------------------------------------------------------------------------

// UPDATE move into the physical driver or implement Contains LCn micro instruction parser method
void XS_PatternLV::
CheckForLCn_LCRn_MicroInstr(bool &lHasLC_MicroInstr, bool &lHasLCR_MicroInstr)
  
{
    XS_MicroInstTable* MicroInstrTable = XS_MicroInstDataManager::Instance()->GetMicroInstTable(PatLV.GetID());
    if (MicroInstrTable == NULL) return;

    lHasLC_MicroInstr = lHasLCR_MicroInstr = false;
    UTLPatternType Pattern_type  = GetPatternType();
    if (!IsCpmPatternType()) return;
    int num_micros =  MicroInstrTable->GetNumMicroInstrs();
    for (int microid = 0; microid < num_micros; microid++) {
	const XSPatternMicroInstrData* micro_data = MicroInstrTable->GetMicroInstData(microid);
	if (micro_data != NULL) {
	    lHasLC_MicroInstr |= micro_data->ContainsLC();
	    if (lHasLC_MicroInstr == FALSE)
		lHasLCR_MicroInstr |= micro_data->ContainsLCR();
	}
    }
}

//-------------------------------------------------------------------------------------------------------
// Returns TRUE if the pattern contains any dsp micro instructions. This is used to 
// determine how to split generic patterns. If the pattern does  contain dsp send
// instructions it will be translated into a CPM only pattern.
//-------------------------------------------------------------------------------------------------------
bool XS_PatternLV::
ContainsDspSendMicroInstr() const
{
    UTLSrcPatVarSupport src_patlv =   PatLV.GetSourcePatLV();
    int num_dsp_refs = src_patlv.GetNumPinReferences(UTL_PAT_REF_DSPSend);
    return  (num_dsp_refs > 0);
}

//-------------------------------------------------------------------------------------------------------
// Returns list of stop instructions - indexed by generic vector offset, contains type (IDLE, KA, FAIL) 
// and CPM vector offset.
//-------------------------------------------------------------------------------------------------------
const std::map<int, std::pair<XSStopType, int> > &XS_PatternLV::
GetStopInstructions() const
{
    return StopLocations;
}

int XS_PatternLV::
GetKapMultiplier (int min_kap_counts, int rpt_pipeline) const
{
    // If Keep Alive Pattern need to make sure we have the minimum number of vectors/counts.
    // If not then repeat the pattern size until we get over the minimum.
    // The Loader does the same thing to load the least number of vectors/counts.
    int multiplier = 0;
    
    UTLPatternType pat_type = PatLV.GetPatternType ();
    if (IsKapPatternType()) {
	int num_vecs = GetPatternFileSize();
	int num_tester_counts = GetPatternCount ();
	int new_num_counts = num_tester_counts;
	multiplier ++;
	// Min KAL pattern length for FX1 is 1, Min KAL tester pattern counts for FX1 is 16.
	while (new_num_counts < min_kap_counts) {
	    new_num_counts += num_tester_counts;
	    multiplier ++;
	}
	// Fox mixed signal ka patterns, we also need to meet the minimum
	// dpm count requirement in case of ka instruction
	int min_counts = rpt_pipeline + 1;
	while (new_num_counts < min_counts) {
	    new_num_counts += num_tester_counts;
	    multiplier ++;
	}
    }
    return multiplier;
}

int XS_PatternLV::
GetKapMultiplier () const
{
    return GetKapMultiplier(EV_MIN_KAP_COUNTS, VX6_RPT_DPMPIPELINE);
}

//-------------------------------------------------------------------------------------------------------
// Returns the multiplier to get the new number of KAP vectors from the
// given Pat.  Stuffs new_num_vecs with the new number of vectors to be 
// loaded in the tester.
//-------------------------------------------------------------------------------------------------------
int XS_PatternLV::
FluffKapNumVectors(int& new_num_vecs) const
{
    // Ensure the multiplier returned is largest across all the segments.
    int multiplier = 0;
    UTLPatternType pat_type = GetPatternType();
    if (IsKapPatternType())
    {
        UTLPatternSupport parent = PatLV.GetParent();
        if (parent.Valid())
        {
            XS_Pattern *parent_pat = XS_PatternManager::Instance()->GetPattern(parent.GetID());
            multiplier = parent_pat->GetKapMultiplier(pat_type, EV_MIN_KAP_COUNTS, VX6_RPT_DPMPIPELINE);
        }
        new_num_vecs = multiplier * GetPatternFileSize();
        if (new_num_vecs > EV_MAX_KAP_VECTORS)
        {

            EV_String error_msg;
            error_msg.sprintf("Invalid %s definition. Pattern '%s' contain %d vectors. At most %d allowed for %s",
                              pat_type.GetName(),
                              GetName(),
                              new_num_vecs,
                              EV_MAX_KAP_VECTORS,
                              pat_type.GetName());

            UTL_ReportWarning(error_msg.getString());
        }
    }
    return (multiplier);
}


//-------------------------------------------------------------------------------------------------------
// Load the vector(s) added to mixed signal patterns with KA microinstructions 
// with data from the first vector(s) of the current KA pattern.
//-------------------------------------------------------------------------------------------------------
bool XS_PatternLV::
LoadMsdiKATransitionVector (XS_PatternLV* kap_pat)
{
    boolean status = FALSE;
  
    int cpm_pid = GetPID();
    UTLSrcPatVarSupport src_patlv =   PatLV.GetSourcePatLV();
    status = TRUE;
    
    UTLPatternType pat_type = GetPatternType();
    if (!IsCpmPatternType())
        return FALSE;

    int data_ratio = pat_type.GetDataRatio();
    int num_transition_vecs = data_ratio;
    int vsegid = GetDigitalSlice();

    if (kap_pat != NULL)
    {
        UTLInstrPatVarSupport kap_patlv(kap_pat->GetPatternLVId());
        UTLSrcPatVarSupport kap_src_patlv = kap_patlv.GetSourcePatLV();
        int num_kap_vecs = kap_pat -> GetPatternFileSize();

        const UTLPatternNamespaceSupport pat_group = kap_src_patlv.GetPatternNameSpace();
        int cpgid = pat_group.GetID();

        if ((!kap_pat->IsKapPatternType() ||((kap_patlv.GetPatternType()).GetDataRatio() != data_ratio)))
            return FALSE;

        // PatternSize includes data ratio
        int offset = GetPatternFileSize() - num_transition_vecs;  // the last num_vecs vectors are used for ka jump

        /*
         * Need to find out where phsically the pattern is loaded in memory, since each
         * register write writes 4 (or 2) vectors worth of data at once.
         */
        int mod_offset = offset % 4;


        if (kap_pat != TransitionVecKapPattern) {

            //
            // Copy transition vector PTSA to the last vectors of the CPM pattern
            //
            // create buffers for vectorid dat and wftrefids. These are reused for each pin and block
            int vector_block_size = GetVectorBlockSize(); // should be 8k
            int* wftrefids =  (int*) alloca(vector_block_size * sizeof(int));
            int largest_wftrefd = 0;
            
            unsigned int_align = 0;
            char *per_ltsa = (char*) &int_align;			// Each vector occupies 8 bits.
            
            XS_TimeSetLookup* timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(cpgid);
            const std::vector<unsigned8> &periods = timeset_lookup -> GetPeriodLTSAddress(UTLDigitalSlice(GetDigitalSlice()));
            const unsigned8 *GlobalTS = (periods.size() > 0) ? &periods[0] : NULL;
            
            // first update the period timeset (s) for the Transition vector(s)
            std::vector<int> kap_vectorids = kap_src_patlv.GetVectorIds(0, true);
            std::vector<int> ltogvectorid_lookup = kap_src_patlv.GetLVectorIdToVectorIdLookup();
            int lookupSize = ltogvectorid_lookup.size();
            int ivec;
            for (ivec = 0; ivec < num_transition_vecs; ivec++) {
                int localVectorId = kap_vectorids[ivec];
                if (localVectorId >= lookupSize) continue;
                UTLVectorIdSupport vector_id = UTLVectorIdSupport(ltogvectorid_lookup[localVectorId]);
                UTLWFTNameSupport wftnameid = vector_id.GetWFTName();
                int wftnameidv = wftnameid.GetID();
                
                per_ltsa[mod_offset++] = GlobalTS[wftnameidv] & 0x1F;
                
                int wftrefidv = wftnameid.GetWFTRefId();
                wftrefids[ivec] = wftrefidv;
                if (wftrefidv > largest_wftrefd)
                    largest_wftrefd = wftrefidv;
            }
            
            void* period_ltsa = &per_ltsa[0];
            ev_PT_load_flat (kap_src_patlv.GetDomainId(), cpm_pid, EVr_CPM_WID, offset, num_transition_vecs, period_ltsa, sizeof (unsigned), 0, FALSE);
            
            // NOTE: Make sure that a RPT on the first vector of a KAP pattern gets copied to the CPM
            // transition vector
            
            //
            // Copy transition vector data to the last vectors of the CPM pattern
            
            // Need to translate the cellids for the KAP pattern into the equivalent cellids in the cpm pattern.
            int num_pins = 0;
            //int total_pins = 0;
            const std::vector<int32>& KapPgidPinlist =  kap_pat->GetPinPgidList();
            
            int loc = -1;
            
            num_pins = KapPgidPinlist.size();
            /*if (num_pins > 0)
              total_pins  = *std::max_element(KapPgidPinlist.begin(), KapPgidPinlist.end()) +1;*/
            int block_num = 0; 
            map<int, vector<int16> > new_vda;
            for (int pin = 0; pin < num_pins && status == true; pin++) {
                int kpin = KapPgidPinlist[pin];
                int16 kap_pin_data[num_kap_vecs];
                
                int numVec = kap_src_patlv.GetVectorData(block_num, UTL_NormalBlk, kpin, kap_pin_data, num_kap_vecs, false, true);
                if (numVec > 0) {
                    
                    // only a single tester vector is being loaded so dimension the container to num_vecs
                    new_vda[kpin].resize(num_transition_vecs);
                    
                    for (ivec = 0; ivec < num_transition_vecs; ivec++) {
                        int lcellid = kap_pin_data[ivec];
                        new_vda[kpin][ivec] = lcellid;
                    }
                }
                else
                    status = false;
            }
            
            // Handles situation where vector data has changed before a complete load has occurred.
            LoadCpm (new_vda, offset, 0, kap_src_patlv);

            // tell the object, the transition vector has been updated and by which kap pattern
            TransitionVecKapPattern = kap_pat;
        }


        //
        // Modify STOP_KA microinstructions to be JMP to the last vector of CPM.
	// Note: the StopKAVectors array contains the KAP location in terms of pairs of vectors in DataRatio 2 mode.
	//       thus a location of 2, is actually on vector 4 in the translated pat (uinsts at  0, 2, 4, 6 ...)
	//       The address for the CPM overlay needs to take this into accout.
        for (vector<int>::const_iterator StopKAVectorsIter = StopKAVectors.begin(); 
              StopKAVectorsIter != StopKAVectors.end(); StopKAVectorsIter++)
        {

   	    int stopVectorOffset = *StopKAVectorsIter;
            int address = (data_ratio == 2 ?  GetPhysicalAddr() / 2 : GetPhysicalAddr()) + stopVectorOffset; 	// address is at 1/2 for DVM mode
            evReg.Write(IGSTART, 0, address);
            // in the somewhat unlikely case that there was a type 2 uinst on this vector, preserve it.
            uint32_t igins = evReg.Read (IGINS, 0);
            int new_igins = (igins & 0xCF80) | VX6_CPMMicroType1Bits[EVi_VX6_CPM_JMP].inst;
            int jump_address = GetPhysicalAddr() + offset;
            if (data_ratio == 2) // address is at 1/2 for DVM mode
                jump_address /= 2;
            evReg.Write (IGINS, 0, new_igins);
            evReg.Write (IGDAT, 0, jump_address);

            // Mark the OverlayIds for the current block dirty. To be cached after load under PostProcessing
	    // cpm reload address is in terms on the tranlated pattern, not the loaded patterns. thus the 
	    // address is the the PhysicalAddr + stopAddr * DataRatio
	    int overlayAddr = GetPhysicalAddr() + stopVectorOffset * data_ratio;
            GpidObject::CacheOidForPostProcess (overlayAddr, 1, cpm_pid, vsegid);
        }
    }
    else
    {
        //
        // Modify STOP_KA microinstructions to be STOP_IDLE
        for (vector<int>::const_iterator StopKAVectorsIter = StopKAVectors.begin(); 
              StopKAVectorsIter != StopKAVectors.end(); StopKAVectorsIter++)
        {
            int address = (data_ratio == 2 ? GetPhysicalAddr() / 2 : GetPhysicalAddr()) + *StopKAVectorsIter; 	// address is at 1/2 for DVM mode
            evReg.Write(IGSTART, 0, address);
            // in the somewhat unlikely case that there was a type 2 uinst on this vector, preserve it.
            uint32_t igins = evReg.Read (IGINS, 0);
            int new_igins = (igins & 0xCF80) | VX6_CPMMicroType1Bits[EVi_VX6_CPM_STOP].inst;
            evReg.Write (IGINS, 0, new_igins);
            evReg.Write (IGDAT, 0, VX6_CPMMicroType1Bits[EVi_VX6_CPM_STOP].data);

            // Mark the OverlayIds for the current block dirty. To be cached after load under PostProcessing
            GpidObject::CacheOidForPostProcess (address, 1, cpm_pid, vsegid);
        }
    }
    // Mark keep alive pattern as the current one for this pattern
    SetCurrentKeepAlivePattern(kap_pat);
    PatternManagement::EndOfPatternLoad (-1/*threadReloadId*/, EVr_LOAD_ALL_PHASES); // parametera are not used by the function
   return status;
}



//-------------------------------------------------------------------------------------------------------
// Returns true if the pattern contains any STOP_KA microinstructions
//-------------------------------------------------------------------------------------------------------
bool XS_PatternLV::
HasStopKA() const
{
    return (!StopKAVectors.empty());
}

//-------------------------------------------------------------------------------------------------------
// Sets / Gets the Keep Alive pattern currently associated with this pattern, if any
//-------------------------------------------------------------------------------------------------------
void XS_PatternLV::
SetCurrentKeepAlivePattern(const XS_PatternLV* kap_pattern)
{
    CurrentKeepAlivePattern = kap_pattern;
}

bool XS_PatternLV::
KeepAliveHasChanged(const XS_PatternLV* kap_pattern) const
{
    return (CurrentKeepAlivePattern == kap_pattern) ? false : true;
}

//-------------------------------------------------------------------------------------------------------
// Sets status bits for PatternLoading. 
//-------------------------------------------------------------------------------------------------------
void  XS_PatternLV::
SetLoaderStatus (int bits)
{
    LoaderStatus |= bits;
}

//-------------------------------------------------------------------------------------------------------
// Reset status bits for PatternLoading. 
//-------------------------------------------------------------------------------------------------------
void  XS_PatternLV::
ResetLoaderStatus (int bits) const
{
    ((XS_PatternLV*)(this))->LoaderStatus = LoaderStatus & ~bits;
}


//-------------------------------------------------------------------------------------------------------
// Get Status Loader Bits
//-----------------g-------------------------------------------------------------------------------------- 
XS_PatternLVStatus XS_PatternLV::
GetLoaderStatus () const
{
    return (XS_PatternLVStatus)LoaderStatus;
}


//-------------------------------------------------------------------------------------------------------
// Returns the location of this load variation 
//-------------------------------------------------------------------------------------------------------
int XS_PatternLV::
GetPID() const
{
    return Pid;
}

//-------------------------------------------------------------------------------------------------------
// Set the name of the load variation
//-------------------------------------------------------------------------------------------------------
void XS_PatternLV::
SetPID (int pid)
{
    if (pid < 0)
	return;

    XS_PatternLVManager::Instance()->SetPatternPid(pid, this);

    int address = ev_PT_size (TPA_0, EVr_BASE_ADDRESS, pid, NULL, NULL);
    if (address > EVe_RTTS_ERRORS) {
      address = -1;
    }
    SetPhysicalAddr (address);
    Pid = pid;
}

//-------------------------------------------------------------------------------------------------------
// Returns the physical load address of the patternLV
//-------------------------------------------------------------------------------------------------------
int XS_PatternLV::
GetPhysicalAddr () const
{
    return PhysicalAddr;
}


//-------------------------------------------------------------------------------------------------------
// Set the physical load address of the patternLV
//-------------------------------------------------------------------------------------------------------
void XS_PatternLV::
SetPhysicalAddr (int address)
{
    PhysicalAddr = address;
}


//-------------------------------------------------------------------------------------------------------
// Notification callback for SyncRef mapping from syncRefId to assigned pattern trigger resource
//-------------------------------------------------------------------------------------------------------
void XS_PatternLV::
NotifySyncRefMapping(int syncRefId, const std::vector<UTL_PatternTrigger>& resources)
{
    std::map<int, std::vector<UTL_PatternTrigger> >::iterator syncref_itr = SyncRefMapping.lower_bound(syncRefId);
    if (syncref_itr == SyncRefMapping.end() || syncref_itr->first != syncRefId)
	SyncRefMapping.insert (syncref_itr, make_pair(syncRefId, resources));
    else
        syncref_itr->second = resources;
    SetLoaderStatus(XS_StaleTriggers);
}


//-------------------------------------------------------------------------------------------------------
// Returns a pointer to the TimeSetLookup object for the current context
//-------------------------------------------------------------------------------------------------------
XS_TimeSetLookup* XS_PatternLV::
GetTimeSetLookup() const
{

    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    const UTLPatternNamespaceSupport pat_group = src_patlv.GetPatternNameSpace();
    int cpgid = pat_group.GetID();
    XS_TimeSetLookup* timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(cpgid);
    return timeset_lookup;
}
     

//-------------------------------------------------------------------------------------------------------
// Returns a vector of the local cellid data from the Generic Pattern object for the specified
// user_vec.  The block that is return will contain the user_vec. The block_start_vec
// and the block_size is also returned. 
//-------------------------------------------------------------------------------------------------------
vector<int16> XS_PatternLV::
GetGenericPinBlock(int user_vec, int pin, int& block_start_vec, int& block_size)
{
    vector<int16> pin_cellids;
    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    UTLPatternType pattype = PatLV.GetPatternType();
    int domain_id = PatLV.GetDomainId();
    int data_ratio = pattype.GetDataRatio();
    UTLDigitalSlice digSlice(domain_id, data_ratio);

    block_start_vec = 0;
    int block_end_vec = 0;
    int block = 0;
    block_start_vec = 0;
    int num_blocks = src_patlv.GetNumDigitalSliceBlocks(digSlice);
    for (block = 0; block < num_blocks; block++) {
	block_start_vec = src_patlv.GetDigitalSliceBlockStartOffset(digSlice, block);
	block_size = src_patlv.GetDigitalSliceBlockSize(digSlice, block);
	block_end_vec = block_start_vec + block_size -1;
        if (user_vec >= block_start_vec && user_vec <= block_end_vec)
            break;
    }
    if (block < num_blocks) {
        vector<int16> pin_local_cells(block_size);
        int tstatus = src_patlv.GetVectorData(block, UTL_NormalBlk, pin, &(pin_local_cells.front()), block_size, false, true);
	std::vector<int> LtoGCellids = src_patlv.GetLCellIdToCellIdLookup(pin);
	bool status = true;
	for (int vec = 0; vec < block_size && status == true; vec++) {
	    int lcellid =  pin_local_cells[vec];
	    if (lcellid < LtoGCellids.size())
		pin_cellids.push_back(LtoGCellids[lcellid]);
	    else
		status = false;
        }
    }
    return pin_cellids;
}

//-----------------------------------------------------------------------------
// Return whether the dest address is for CPM or DPM
//-----------------------------------------------------------------------------
int XS_PatternLV::
GetGenericDestAddress(int src_offset, int& destBeginAddr, int& destEndAddr) const
{
    bool cpm_addr;
    XSXref->GetDestAddr(src_offset, cpm_addr, destBeginAddr, destEndAddr);
    return (cpm_addr ? XS_CPM_PAT : XS_DPM_PAT);
}


//-----------------------------------------------------------------------------
// Return original source address for the deslv address given
//-----------------------------------------------------------------------------
int XS_PatternLV::
GetGenericOrigAddress(int address, int& orig_start_addr, int& orig_end_addr)
{
    bool cpm_address = (IsCpmPatternType());
    if (IsScanPatternType())
    {
        // for scan patterns we need to do the extra mapping from the loaded address
        // to the destlv address.
        int dest_start_addr = -1, dest_end_addr = -1;
        LoadXref.GetOrigAddr(address, dest_start_addr, dest_end_addr);
        address = dest_start_addr;
    }
    return (XSXref->GetOrigAddr(address, cpm_address, orig_start_addr, orig_end_addr)); 
}

int XS_PatternLV::
GetDestLoadAddress(int destAddress, int& loadBeginAddr, int& loadEndAddr) const
{
    return LoadXref.GetDestAddr(destAddress, loadBeginAddr, loadEndAddr);
}

//
// Given a DPM memory address in a scan chain, return the address of the background
// vector. This is used by the fail handling to generate the ltsa of a failing vector.
int XS_PatternLV::
GetBackgroundVectorAddress (int loadAddress)
{
    int rval = -1;
    if (IsScanPatternType())
    {
        // Map the load address back to the destlv address
        int destBeginAddr = -1, destEndAddr = -1;
        LoadXref.GetOrigAddr (loadAddress - GetPhysicalAddr(), destBeginAddr, destEndAddr);
        // Map the destlv address to the range of load addresses, the first will be the
        // background vector.
        int loadBeginAddr = -1, loadEndAddr = -1;
        LoadXref.GetDestAddr (destBeginAddr, loadBeginAddr, loadEndAddr);
        rval = loadBeginAddr + GetPhysicalAddr();
    }
    return rval;
}

//-------------------------------------------------------------------------------------------------------
// Convert the gen_patlv_offset from the generic pattern (this object) into the tester specific
// pid and physical address. Return true on success.
//-------------------------------------------------------------------------------------------------------
bool XS_PatternLV::
ConvertGenericOffset(int gen_patlv_offset, int& physical_pid, int& physical_addr)
{
  // convert the generic offset to the cpm/dpm offsets.
  physical_pid = -1;
  physical_addr = -1;
  bool status = false;

  int start_offset =1;
  int end_offset = -1;
  //int single_vector = FALSE;
  // convert the generic offet to the corresponding cpm/dpm location.
  
  bool cpm_addr = FALSE;
  /*single_vector =*/ XSXref->GetDestAddr(gen_patlv_offset, cpm_addr, start_offset, end_offset);
  UTLPatternSupport parent = PatLV.GetParent();
  int domain_id = PatLV.GetDomainId();
  UTLPatternType pattype = PatLV.GetPatternType();
  int data_ratio = pattype.GetDataRatio();

  UTLDigitalSlice digSlice(domain_id, data_ratio);
  int digitalid = UTLPatternSupport::GetDigitalTypeId("FX");


  UTLInstrPatVarSupport dest_patlv;
  if (cpm_addr) {
      
      UTLPatternType patType(XS_CPM_PAT, digitalid, data_ratio);
      UTLInstrPatVarSupport dest_patlv =  parent.GetTranslatedPatternVar(digSlice, patType);
      XS_PatternLV* cpm_patlv = XS_PatternLVManager::Instance()->GetPatternLV(dest_patlv.GetID());
      if (cpm_patlv != NULL ) {
	  physical_pid = cpm_patlv->GetPID();
	  physical_addr = start_offset;
	  status = true;
      }
  }
  else
    {
      // get the dpm pattern object so we can get its pid
      UTLPatternType patType(XS_DPM_PAT, digitalid, data_ratio);
      dest_patlv =  parent.GetTranslatedPatternVar(digSlice, patType);
      XS_PatternLV* dpm_patlv = XS_PatternLVManager::Instance()->GetPatternLV(dest_patlv.GetID());
      if (dpm_patlv != NULL) {
	physical_pid = dpm_patlv->GetPID();
	physical_addr = start_offset;
	status = true;
      }
    }

  // UDIG HELP for patterns with DataRatio > 1 we may need to do some more conversion
  // of the pattern offset.  Do this when we implement DataRatio > 1
      
  /*
  // if the pattern is an ExecMode pattern we will need to translate the address to the
  // dpm location using the xref in the XnPatternLV object
  if (data_ratio >= XS_ExecuteDVM && data_ratio <= XS_ExecuteDVM4) {
      // translate the offset to the equivalent location in the translated DvmN pattern.
      int start, end, sphase = 0, ephase = 0, seven_pin = 0, eeven_pin = 0;
      boolean single_loc = dest_pat.GetDestAddr(start_offset, start, end, sphase, ephase, seven_pin, eeven_pin);
    physical_addr = start;
  }
  */

return status;
}

bool XS_PatternLV::
CheckForcePatternReloadFlag(XS_PatternLVStatus stat) const
{
    // UDIG HELP, need to figure out what to do with the flags.
    //  return (PatLV.CheckForcePatternReloadFlag(stat) == TRUE);
    
    return false;
}

void XS_PatternLV::
ResetForcePatternReloadFlags (XS_PatternLVStatus stat) const
{
    // UDIG HELP, need to figure out what to do with the flags.
    //  PatLV.ResetForcePatternReloadFlags(stat);
}


int XS_PatternLV::
GetPidAddr(int dpmPid) {
    return  PatternManagement::GetPidAddr (dpmPid);
}

/* ***************************************************************************** */
//-------------------------------------------------------------------------------------------------------
// Load vector data from the local workspace, used for incremental edits
//-------------------------------------------------------------------------------------------------------
bool XS_PatternLV::
LoadPatternPin(UTL::SITE  site, 
	       int pin_pgid,
	       int physical_addr_offset,
	       int Offset, 
	       int block, 
	       int& num_hw_vectors_loaded,
	       bool complete_load) const
{
    // UDIG HELP load from WS need to convert to new model interface, and XS_PatternWorkSpace
    int NumVecs = 0;
    int NumPins = 1;

    vector<int> local_pinlist(1, pin_pgid);
    UTLPatternType Pattern_type = PatLV.GetPatternType();
    XS_PatternLV *xspatlv = (XS_PatternLV *)this;
    int vsegid = GetDigitalSlice();

    int site_value = site;
    if (site >= UTL::MAX_SUPPORTED_SITES)
        site_value = ev_AllSites;

    int vector_block_size = GetVectorBlockSize();


    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    const UTLPatternNamespaceSupport pg_ptr = src_patlv.GetPatternNameSpace();

    ev_PT_pins(false, &pin_pgid, 1, site_value);

    if (Pattern_type.GetDataRatio() <= 2)
    {
        bool complete_load = true;
        map<int, vector<int16> > vec_data;
        vector<int>::const_iterator signalHeaderPinlistIter =
                                                              std::find(signalHeaderPinlist.begin(), signalHeaderPinlist.end(), pin_pgid);

        if (signalHeaderPinlistIter == signalHeaderPinlist.end())
            return (FALSE); // should not happen

        int block_size = 0;
        int16 *cellIds = PatternWorkSpace->GetCellIds(block, pin_pgid, block_size);
        vec_data[pin_pgid].assign(cellIds, cellIds + block_size);
        NumVecs = block_size;
        num_hw_vectors_loaded = NumVecs;


        if (IsDpmPatternType())
        {
            LoadDpm(vec_data, 0, Offset, true);
            LoadScanData(pin_pgid);
        }
        else if (IsKapPatternType())
        {
            int total_kap_vectors_loaded = 0;
            int kap_Offset = Offset;
            int multiplier = ((XS_PatternLV *)this)->FluffKapNumVectors(total_kap_vectors_loaded);

            for (int ii = 0; ii < multiplier; ii++)
            {
                LoadDpm(vec_data, kap_Offset, Offset, true);
                kap_Offset += NumVecs;
            }
            num_hw_vectors_loaded = total_kap_vectors_loaded;
        }
        else
        {
            LoadCpm(vec_data, 0, Offset, PatLV.GetSourcePatLV());
        }
    }

    return (TRUE);
}



/* ***************************************************************************** */
bool XS_PatternLV::
LoadPatternVecs(UTL::SITE  site,
                int physical_addr_offset,
                int Offset,
                int block,
                int& num_hw_vectors_loaded,
                bool need_hw_comp_init,
                bool complete_load) const

{
    int NumVecs = PatternWorkSpace->GetBlockSize(block);
    {
        int nnum_pins = 0;
        //int total_pins = 0;
        int NumPins = pinlist.size();
        /*if (NumPins > 0)
            total_pins  = *std::max_element(pinlist.begin(), pinlist.end()) + 1;*/

        num_hw_vectors_loaded = NumVecs;
        UTLPatternType pat_type = PatLV.GetPatternType();
        int data_ratio = pat_type.GetDataRatio();
        int vsegid = GetDigitalSlice();

        UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
        const UTLPatternNamespaceSupport pg_ptr = src_patlv.GetPatternNameSpace();
        int vector_block_size = GetVectorBlockSize();

        if (data_ratio  <= 2)
        {
            bool complete_load = true;
            map<int, vector<int16> > vec_data;
            if (!IsDpmPatternType() || UTL_PROPERTY_MANAGER::GetSimulation() || IsScanPatternType())
            {
                for (vector<int>::const_iterator pinlistIter = pinlist.begin(); pinlistIter != pinlist.end();
                     pinlistIter++)
                {
                    // get the pin_pgid
                    int pin = *pinlistIter;
                    vector<int>::const_iterator signalHeaderPinlistIter = std::find(signalHeaderPinlist.begin(),
                                                                                    signalHeaderPinlist.end(), pin);

                    if (signalHeaderPinlistIter == signalHeaderPinlist.end())
                        continue; // should not happen

                    // pin_index is the offset into the signal header pin list of this pin's pgid
                    int pin_index = signalHeaderPinlistIter - signalHeaderPinlist.begin();
                    vec_data[pin].resize(vector_block_size);
                    int bytes_read = PatLV.GetTSBlockData(block, XSPatWS::XS_WS_PIN_DATA + pin_index,
                                                          &(vec_data[pin].front()),
                                                          vector_block_size * 2, false, complete_load);
                    NumVecs = bytes_read / 2;
                    vec_data[pin].resize(NumVecs);
                }
            }

            if (IsDpmPatternType())
            {
                //
                // Load pattern data using hardware decompression and the generic data blob
                if (UTL_PROPERTY_MANAGER::GetSimulation() == false && !IsScanPatternType())
                load_flex_dpm_compress_pattern_block(Pid, GetPhysicalAddr(), Offset, pinlist, signalHeaderPinlist,
                                                     NumVecs, block, (UTLInstrPatVarSupport&)PatLV, (UTLPatternNamespaceSupport&)pg_ptr, 
                                                     vsegid, need_hw_comp_init);
                else
                {
                    LoadDpm(vec_data, 0, Offset, true);                    
                    LoadScanData(); // load the scan data

                    // use the load xref to determine the number of hardware vectors loaded
                    int block_start_begin = -1, block_start_end = -1;
                    int next_block_begin = -1, next_block_end = -1;
                    LoadXref.GetDestAddr(Offset, block_start_begin, block_start_begin);
                    LoadXref.GetDestAddr(Offset+NumVecs, next_block_begin, next_block_end);
                    num_hw_vectors_loaded = block_start_begin - next_block_begin;
                }
            }
            else if (IsKapPatternType())    // ensure that KAP pattern contains atleast EV_MIN_KAP_VECTORS (16) vectors/counts
            {

                int total_kap_vectors_loaded = 0;
                int kap_Offset = Offset;
                int multiplier = ((XS_PatternLV *)(this))->FluffKapNumVectors(total_kap_vectors_loaded);
                for (int ii = 0; ii < multiplier; ii++)
                {
                    LoadDpm(vec_data, kap_Offset, Offset, true);
                    kap_Offset += NumVecs;
                }
                num_hw_vectors_loaded = total_kap_vectors_loaded;
            }
            else
            {
                LoadCpm(vec_data, 0, Offset, PatLV.GetSourcePatLV());                    
            }

        }
    }

    return (NumVecs);
}

bool XS_PatternLV::
LoadPattern(UTL::SITE site,
	    bool composite_pattern,
	    int physical_addr_offset)
{

  UTL::PinML pinlist = GetPatternPins(0);
  bool status = true;
  
  // For base pattern, always do a complete load since the same base pattern can be reused for
  // any number of autogen patterns. The starting address would have been correct at this point
  // since the Physical Address of the base pattern object is reset with a new starting address
  // for each autogen usages by the pattern exec object.

  // UDIG HELP need to figure out where the Loader status belongs.
  XS_PatternLVStatus loader_status = GetLoaderStatus();
  if (loader_status & XS_InitialLoad) {
      //      (PatLV.CheckForcePatternReloadFlag(XS_StaleVectors) == true)
    

    status = LoadCompletePattern(site, physical_addr_offset, composite_pattern);
  }
  else {
    status = LoadDirtyPins(site, physical_addr_offset, composite_pattern);
  }
  
  
  return status;
}

//
// Generate a list of vectors which contain STOP_KA micro-instructions. We will need
// to update these to STOP_IDLE if the user executes the pattern with no KeepAlive
// pattern set.
void XS_PatternLV::
GetStopKAVectorList()
{ 
    StopKAVectors.clear(); // erase old vector
    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();

    // Check which CPM vectors have the STOP_KA microinstruction
    map<int,bool> microInstHasStopKA; // cache of microInstrIds that we have already read
    vector<int> srcPatLvVectorsWithKA;// vectors in the source pat that have STOP_KA
    // iterate over the vectors in the source pattern
    int NumBlocks = src_patlv.GetNumBlocks();
    for (int block = 0; block < NumBlocks; block++)
    {
        int blockStartVec = src_patlv.GetBlockStartOffset(block);
        std::vector<int> blockMicroIds = src_patlv.GetMicroInstrIds(block, true);
        int blockSize = blockMicroIds.size();
        for (int blockOffset = 0; blockOffset < blockSize; blockOffset++)
        {
            int microId = blockMicroIds[blockOffset];
            if (microId < 0) continue; // no microinstruction on this vector

            // we haven't hit this one yet, read it from the srcPatLV
            map<int,bool>::iterator microInstHasStopKAIter = microInstHasStopKA.lower_bound(microId);
            if (microInstHasStopKAIter == microInstHasStopKA.end() ||
                microInstHasStopKAIter->first != microId) 
            {
                UTLPatternMicroInstrData microInstrData = src_patlv.GetMicroInstrData(microId);
                bool hasStopKA = ((microInstrData.GetInstr() & UTL_GENERIC_TYPE1_MASK) == UTL_GENERIC_STOP_KEEP_ALIVE);
                microInstHasStopKAIter = 
                    microInstHasStopKA.insert (microInstHasStopKAIter, make_pair(microId, hasStopKA));
            }
            if (microInstHasStopKAIter->second) 
                srcPatLvVectorsWithKA.push_back(blockStartVec + blockOffset);
        }
    }
    // Now translate the source pattern vector offsets into vector offsets for this patternLV
    for (vector<int>::const_iterator srcPatLvVectorsWithKAIter = srcPatLvVectorsWithKA.begin();
         srcPatLvVectorsWithKAIter != srcPatLvVectorsWithKA.end();
         srcPatLvVectorsWithKAIter++)
    {
        int beginAddr = -1, endAddr = -1;
        GetGenericDestAddress(*srcPatLvVectorsWithKAIter, beginAddr, endAddr);
        StopKAVectors.push_back(beginAddr); // beginAddr and endAddr should always be the same
    }
}

void XS_PatternLV::
FindStops(const UTLDigitalSlice &slice, const UTLPatLabelSupport &entry, const UTLPatLabelSupport &exit, 
          const std::set<XS_PatternLV *> &ref_pats, std::vector<int> &stop_pid, std::vector<int> &stop_loc) const
{
    if (StopLocations.size() > 0) {
        XS_PatternLV *ptr = (XS_PatternLV *)this;
        UTLPatternSupport patSupport = ptr -> GetPatternSupport();
        UTLSrcPatVarSupport src_pat = patSupport.GetSourcePatternVar(slice);
        if (src_pat.Valid()) {
            int start_vec = 0;
            if (entry.Valid()) {
                int lstart = entry.GetStartVector(slice);
                if (lstart > start_vec)
                    start_vec = lstart;
            }
            int end_vec = src_pat.GetPatternSize() - 1;
            if (exit.Valid()) {
                int lend = exit.GetEndVector(slice);
                if (lend < end_vec)
                    end_vec = lend;
            }
           	// search for start / stop within this range 
            for (auto it1 = StopLocations.begin(); it1 != StopLocations.end(); ++it1) {
                if ((it1 -> first >= start_vec) && (it1 -> first <= end_vec)) {
                    if (stop_loc[it1 -> second.first] != -1) {
                        if (stop_loc[it1 -> second.first] < 0) {
                            stop_loc[it1 -> second.first] = it1 -> second.second;
                            stop_pid[it1 -> second.first] = GetPID();
                        }
                        else {		// ambiguous, mark it as unknown
                            stop_loc[it1 -> second.first] = -1;
                            stop_pid[it1 -> second.first] = 0;
                        }
                    }
                }
            }
		// Chase through references. At this point we don't try to figure out exit point, we just look
		// overall at the reference pattern. This rule could be improved by simulating the reference
		// branch to see if it is deterministic.
            set<XS_PatternLV *> stop_refs;
            int nrefs = (XSMicroRefs != NULL) ? XSMicroRefs -> GetNumReferences() : 0;
            for (int ii = 0; ii < nrefs; ii++) {
                int ref_offset, res_offset;
                XS_PatternLV *rpat = ptr -> XSMicroRefs -> GetReferenceInfo(ii, ref_offset, res_offset);
                if ((ref_offset >= start_vec) && (ref_offset <= end_vec) && (ref_pats.find(rpat) != ref_pats.end()))
                    stop_refs.insert(rpat);
            }
            for (auto it2 = stop_refs.begin(); it2 != stop_refs.end(); ++it2) {
                for (auto it3 = (*it2) -> StopLocations.begin(); it3 != (*it2) -> StopLocations.end(); ++it3) {
                    if (stop_loc[it3 -> second.first] != -1) {
                        if (stop_loc[it3 -> second.first] < 0) {
                            stop_loc[it3 -> second.first] = it3 -> second.second;
                            stop_pid[it3 -> second.first] = (*it2) -> GetPID();
                        } 
                        else {          // ambiguous, mark it as unknown
                            stop_loc[it3 -> second.first] = -1;
                            stop_pid[it3 -> second.first] = 0;
                        }
                    }
                }
            }
        }
    }
}

void XS_PatternLV::
CollectStopInstructions()
{
    StopLocations.clear();
    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();

    // iterate over the vectors in the source pattern
    int NumBlocks = src_patlv.GetNumBlocks();
    for (int block = 0; block < NumBlocks; block++) {
        int blockStartVec = src_patlv.GetBlockStartOffset(block);
        std::vector<int> blockMicroIds = src_patlv.GetMicroInstrIds(block, true);
        int blockSize = blockMicroIds.size();
        for (int blockOffset = 0; blockOffset < blockSize; blockOffset++) {
            int microId = blockMicroIds[blockOffset];
            if (microId < 0) 
                continue; // no microinstruction on this vector

            UTLPatternMicroInstrData microInstrData = src_patlv.GetMicroInstrData(microId);
            int instr = microInstrData.GetInstr();
            XSStopType stop_type = XS_STOP_NONE;
            if ((instr & UTL_GENERIC_TYPE1_MASK) == UTL_GENERIC_STOP_IDLE)
                stop_type = XS_STOP_IDLE_TYPE;
            else if ((instr & UTL_GENERIC_TYPE1_MASK) == UTL_GENERIC_STOP_FAIL)
                stop_type = XS_STOP_FAIL_TYPE;
            else if ((instr & UTL_GENERIC_TYPE1_MASK) == UTL_GENERIC_STOP_KEEP_ALIVE)
                stop_type = XS_STOP_KA_TYPE;
            if (stop_type != XS_STOP_NONE) {
                int generic_vec = blockStartVec + blockOffset;
                int beginAddr = -1, endAddr = -1;
                GetGenericDestAddress(generic_vec, beginAddr, endAddr);
                StopLocations[generic_vec] = std::make_pair(stop_type, beginAddr);
            }
        }
    }
}

bool XS_PatternLV::
LoadMicroInst (int physical_addr_offset)
{
    tr_assert (GetPID () > 0); 

    UTLPatternType Pattern_type = PatLV.GetPatternType();    
    boolean status = TRUE;
    int NumBlocks = 0;
    //int NumVecs = 0;
    int LoadOffset = 0;
    int ExpVecOffset = 0;

    UTLPatternContent pat_content = GetPatternContent();
    
    // if the load dirty bit is set to XS_StaleWSVectors, this means that the pattern
    // is dirty because the WorkSpace has been modified. If this is the case we only
    // need to reload the dirty parts of the workspace.
    boolean load_from_ws_only = (boolean)((LoaderStatus & XS_StaleVectors) == XS_StaleWSVectors);
    boolean skip_loading = FALSE;

    if (skip_loading == FALSE) {
	//NumVecs = 0;

	if (PatternWorkSpace == NULL) {
	    OpenSession(XSPatWS::XS_WS_RND);
	    if (PatternWorkSpace == NULL)
		return false;
	}
	
	NumBlocks = PatternWorkSpace->GetNumBlocks();

	LoadOffset = physical_addr_offset;
	int multiplier = 1;	// by default multiplier is 1 (it could be > 1, for KAP pattern)
	if (IsKapPatternType()) {	// ensure that KAP pattern contains atleast EV_MIN_KAP_VECTORS (16) vectors/counts
	    int total_kap_vectors_loaded = 0;
	    multiplier = ((XS_PatternLV*)this)->FluffKapNumVectors (total_kap_vectors_loaded);
	}

        // Generate list of vectors with STOP_KA microinstructions
        if (IsCpmPatternType()) {
            GetStopKAVectorList();
            CollectStopInstructions();
        }

        int numExpVecs = 0;
        for (int ii = 0; ii < multiplier; ii++)      // 1 for CPM/DPM pattern, >= 1 for KAP pattern
        {
	    for (int block = 0; block < NumBlocks; block++) { 			/* Now, do all the uinst records */
		int LoadVecsInBlock = LoadMicroInstBlock(LoadOffset, ExpVecOffset, block, numExpVecs);
		if (LoadVecsInBlock <= 0) {
		    //NumVecs = 0;
		    status = FALSE;
		}
		LoadOffset += LoadVecsInBlock;
                ExpVecOffset += numExpVecs;
	    }
	}

    } // if (skip_loading == FALSE) 

    if (status)
    {
        ResetLoaderStatus(XS_StaleUI);
        // Reset the PatternLV's force_pattern_reload MicroInstr flag (if set)
        ResetForcePatternReloadFlags((XS_PatternLVStatus)(XS_StaleUI));
    }

    return status;
}


bool XS_PatternLV::
LoadUIRefs () const
{

  boolean status = true;

  if (IsCpmPatternType()) {
    VIntArray Addrs(-1);
    VIntArray ResolvedAddrs(-1);
    VIntArray patlvids(0);
    VIntArray pids(0);

    // get the global refrences and translate there resolved addrs to TS addresses then
    // add them to the list of Addrs/ResolvedAddrs/pids

    int NumRefs = 0;

    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    int num_golbal_refs = src_patlv.GetNumMicroInstrRefs();
    for (int gref_index = 0; gref_index < num_golbal_refs; gref_index++) {
	const char* refname = NULL;
	int gen_offset =0;
	int gen_resolved_addr = 0;
	UTL_MicroRefType ref_type;
	UTLSrcPatVarSupport resolved_patlv = src_patlv.GetMicroInstrRef(gref_index, refname, gen_offset, gen_resolved_addr, ref_type);
	if (resolved_patlv.Valid()) {
	    int ts_offset = -1;
	    int ts_offset_pid = -1;
	    status = ((XS_PatternLV*)this)->ConvertGenericOffset(gen_offset, ts_offset_pid, ts_offset);
	    if (status == false) return false;

	    XS_PatternLV* resolved_xspatlv = (XS_PatternLV*)this;
	    if (resolved_patlv != src_patlv) {

		// This label is resolved in a different pattern, need to get the XS_PatternLV object
		// where this is resolved to get the correct pid and offset.

		UTLPatternSupport parent =  resolved_patlv.GetParent();
		int domain_id = PatLV.GetDomainId();
		UTLPatternType pattype = PatLV.GetPatternType();
		int data_ratio = pattype.GetDataRatio();
		
		UTLDigitalSlice digSlice(domain_id, data_ratio);
		int digitalid = UTLPatternSupport::GetDigitalTypeId("FX");
		
		UTLPatternType patType(XS_CPM_PAT, digitalid, data_ratio);
		UTLInstrPatVarSupport dest_patlv =  parent.GetTranslatedPatternVar(digSlice, patType);
		resolved_xspatlv = XS_PatternLVManager::Instance()->GetPatternLV(dest_patlv.GetID());
	    }

	    if (resolved_xspatlv == NULL) return false;
	    
	    int ts_resolved_addr = -1;
	    int ts_resolved_pid = -1;
	    status = resolved_xspatlv->ConvertGenericOffset(gen_resolved_addr, ts_resolved_pid, ts_resolved_addr);
	    if (status == false) return false;
	    
	    Addrs[NumRefs] = ts_offset;
	    ResolvedAddrs[NumRefs] = ts_resolved_addr;
	    pids[NumRefs] = ts_resolved_pid;
	    NumRefs++;
	}
    }
    
    // now get the tester specific references (ie, labels the translator added for Loops and LDA)
    int num_ts_refs = (XSMicroRefs != NULL) ? XSMicroRefs->GetNumReferences() : 0;
    for (int ts_ref_index = 0; ts_ref_index < num_ts_refs; ts_ref_index++) {
	int ref_offset = 0;
	int resolved_offset = 0;
	XS_PatternLV* resolved_pat = XSMicroRefs->GetReferenceInfo(ts_ref_index, ref_offset, resolved_offset);
	if (resolved_pat == NULL) return false;
	Addrs[NumRefs] = ref_offset;
	ResolvedAddrs[NumRefs] = resolved_offset;
	pids[NumRefs] = resolved_pat->GetPID();
	NumRefs++;
    }
    
    ev_PT_ucode_resolve (PatLV.GetDomainId (), GetPID (), Addrs.GetArray(), NumRefs, pids.GetArray(), NumRefs, ResolvedAddrs.GetArray(), NumRefs);        /* Call TPA driver */
      
  }
  // Reset the PatternLV's force_pattern_reload UIRefs flag (if set)
  ResetForcePatternReloadFlags (static_cast<XS_PatternLVStatus>(XS_StaleUIRefs | XS_StaleTriggers));
  ResetLoaderStatus (XS_StaleUIRefs | XS_StaleTriggers);
  
  return status;
}
  
bool XS_PatternLV::
LoadWFRefs () const
{
  // the XS_NormPatternLV object implement this method.
  return true;
}

bool XS_PatternLV::
LoadCompletePattern(UTL::SITE site,
		    int physical_addr_offset,
		    bool composite_pattern)
{

  int site_value = site;
  if (site >= UTL::MAX_SUPPORTED_SITES)
    site_value = ev_AllSites;

//extern void ClearDpmData (const XS_PatternLV *patlv);
//ClearDpmData(this);

  UTLPatternType Pattern_type = PatLV.GetPatternType();
  int data_ratio = Pattern_type.GetDataRatio();
  


  //  tr_assert (GetPID () > 0);
  bool status = true;
  
  {
    
    int NumBlocks = 0;
    int Offset = 0; 	//set offset into tester memory (for ExecuteX2 mode it should be 0)
    // UDIG HELP is this required for DataRatio 2 patterns ????
    if (data_ratio == 1)
      Offset = physical_addr_offset;
    int physical_addr = GetPhysicalAddr();  // get start address of allocated physical memory
    
    bool ws_opened = false;
    UTLPatternContent pat_content = GetPatternContent();
    
    // if the load dirty bit is set to XS_StaleWSVectors, this means that the pattern
    // is dirty because the WorkSpace has been modified. If this is the case we only
    // need to reload the dirty parts of the workspace.
    boolean load_from_ws_only = (boolean)((LoaderStatus & XS_StaleVectors) == XS_StaleWSVectors);
    boolean skip_loading = FALSE;

    if (PatternWorkSpace == NULL) {
	OpenSession(XSPatWS::XS_WS_RND);
	if (PatternWorkSpace == NULL)
	    return false;
    }
    
    NumBlocks = PatternWorkSpace->GetNumBlocks();

    
    int vector_block_size = GetVectorBlockSize();
    /*int num_pins = 0;
    int total_pins = 0;
    num_pins = pinlist.size();
    if (num_pins > 0)
        total_pins  = *std::max_element(pinlist.begin(), pinlist.end()) +1;*/
    
    int NumVecs = 0;
    int SectionSize = 0;

    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    const UTLPatternNamespaceSupport pg_ptr = src_patlv.GetPatternNameSpace();
   
    // setup the pin information on the tpa for loading the pattern
    ev_PT_pins (TRUE, &pinlist.front(), pinlist.size(), site_value);	// TPA RTTS function 
    
    int num_hw_vecs_loaded = 0;
    
    if (skip_loading == FALSE && status == TRUE) {

      // If first block had incremental edit prior to pattern load then we are loading from both 
      // workspace and flex file.  If we loaded first block from workspace then we didn't get the 
      // appropriate initializations done in the case of HW Decompress.  Use this flag to make it happen.
      bool needInitHWDecompress = true;  

      // sequence through each block, get the header info from the file, 
      // stuff the RPC header, create the fifo, write the RPC header, 
      // and then write the vector information out to the fifo. 
      for (int block = 0; block < NumBlocks; block++) {
	
	  int scan_block = FALSE;
	  NumVecs = PatternWorkSpace->GetBlockSize(block);
	  if (NumVecs < 1)
	      continue;
	  
	  status = LoadPatternVecs(site, physical_addr_offset, Offset, block, num_hw_vecs_loaded, needInitHWDecompress, true);
	  if (block == 0 && PatternWorkSpace->BlockPagedIn(block)) 
	      needInitHWDecompress = true;
	  else
	      needInitHWDecompress = false;
	  Offset += NumVecs;
      }
	
      if (NumVecs < 1)
	  status = FALSE;

	UTLTestProgSupport::IncrPatternLoadedSize(num_hw_vecs_loaded); // seems unused
    }
    else {
        NumVecs = GetPatternSize();
	UTLTestProgSupport::IncrPatternLoadedSize(NumVecs); // seems unused
    }
    
    if (status == true) {
        ResetLoaderStatus (XS_StaleVectors);
	// Reset the PatternLV's force_pattern_reload PatternVector flag (if set)
	ResetForcePatternReloadFlags (XS_StaleVectors);
    }

  }
    m_PatternLoadCount++;
    return status;
}
    

// UDIG TBD: Incremental scan data load
bool XS_PatternLV::
LoadDirtyPins(UTL::SITE site,
              int physical_addr_offset,
              bool composite_pattern)
{
    bool status = true;

    UTLPatternType Pattern_type = PatLV.GetPatternType();
    bool file_opened = false;
    int data_ratio = Pattern_type.GetDataRatio();

    boolean load_dirty_pins = TRUE;

    if (load_dirty_pins)
    {
        // load vector data

        int NumBlocks = 0;

        // UDIG HELP - is thie needed for DataRatio 2 patterns ??????
        int Offset = 0;   //set offset into tester memory (for ExecuteX2 mode it should at 0)
        if (data_ratio == 1l)
            Offset = physical_addr_offset;
        int physical_addr = GetPhysicalAddr();  // get start address of allocated physical memory

        int vector_block_size = GetVectorBlockSize();
        int num_pins = 0;
        int total_pins = 0;
        num_pins = pinlist.size();
        if (num_pins > 0)
            total_pins  = *std::max_element(pinlist.begin(), pinlist.end()) + 1;

        if (PatternWorkSpace == NULL)
        {
            OpenSession(XSPatWS::XS_WS_RND);
            if (PatternWorkSpace == NULL)
                return (false);
        }

        NumBlocks = PatternWorkSpace->GetNumBlocks();

        int NumVecs = 0;
        int SectionSize = 0;

        int num_dirty_instances = 1;
        UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
        const UTLPatternNamespaceSupport pg_ptr = src_patlv.GetPatternNameSpace();

        //int pins_dirty = FALSE;

        // find out which pin is the last dirty pin
        int last_pin_dirty = -1;
        int pin = 0;
        for (pin = 0; pin < total_pins; pin++)
        {
            if (PatternWorkSpace->PinDirty(pin))
                last_pin_dirty = pin;
        }


        int block_scan_load_offset = 0;
        //if (last_pin_dirty >= 0)
        for (int block = 0; status == TRUE && block < NumBlocks; block++)
        {
            int loaded_from_ws = FALSE;
            int num_hw_vecs_loaded = 0;
            int scan_block = FALSE;
	    if ((PatternWorkSpace->GetBlockDirtyFlags(block) & XS_WSCellsDirty) == 0) 
		continue; // block is not dirty

            NumVecs = PatternWorkSpace->GetBlockSize(block);
            if (NumVecs < 1)
            {
                // check to see if this is the last block of the pattern. if so
                // clear all the dirty pins.
                if (block == NumBlocks - 1)
                    PatternWorkSpace->ClearDirtyPins();
                continue;
            }
            Offset = PatternWorkSpace->GetBlockOffset(block) + physical_addr_offset;

            //int num_input_pins = 1;
            //int *input_pin_list = NULL;

            if (last_pin_dirty >= 0)
                for (pin = 0; pin < total_pins; pin++)
                {
                    if (PatternWorkSpace->PinDirty(pin))
                    {

                        //num_input_pins = 1;
                        //input_pin_list = &pin;
                        int update_scan_info = 0;

                        //pins_dirty = TRUE;

                        status = LoadPatternPin(site, pin, physical_addr_offset, Offset, block, num_hw_vecs_loaded, false);
			if (status == TRUE)
			    PatternWorkSpace->ResetBlockDirtyFlags(block, XS_WSCellsDirty);
                    }

                    // if this is the last block clear the PinDirty flag for this pin (provided it's last instance of Composite pattern)
                    if ((block == NumBlocks - 1) && num_dirty_instances == 1)
                        PatternWorkSpace->SetDirtyPin(pin, false);
                }
        }

        // Reset the StaleVector flag, after the completion of loading of vectors for dirty pins.
        ResetLoaderStatus((XS_PatternLVStatus)(XS_StaleVectors | XS_ReloadEntirePin));

    }
    return (status);
}

//-------------------------------------------------------------------------------------------------------
// Read the wftref information from the object. Returns the number of vectors
// that were read.
//-------------------------------------------------------------------------------------------------------
int XS_PatternLV::
GetWFRefBlockData(int block, int *Buff, int BuffSize) const
{
    int NumVecs = 0;
    bool readWfts = false;
    if ((GetLoaderStatus() & XS_InitialLoad) == 0) {
	if ((PatternWorkSpace->GetBlockDirtyFlags(block) & XS_WSVectorIdDirty)) {
	    readWfts = true;
	    // get the vectorids from the pattern workspace
	    int* vecids = PatternWorkSpace->GetVectorIds(block, NumVecs);
	    if (NumVecs <= BuffSize) {
		memcpy(Buff, vecids, sizeof(int)*NumVecs);
		PatternWorkSpace->ResetBlockDirtyFlags(block,XS_WSVectorIdDirty);
	    }
	    else
		NumVecs = 0;
	}
    }
    if (readWfts == false) {
	bool complete_load = true; 
	int bytes_read = PatLV.GetTSBlockData(block, XSPatWS::XS_WS_VECID, Buff, BuffSize*4, false, complete_load);
	NumVecs = bytes_read/sizeof(int);
    }
  return NumVecs;
}

int XS_PatternLV::
GetPatternSize() const
{
    UTLPatternType Pattern_type = PatLV.GetPatternType();
    if (IsScanPatternType())
    {
        int patternEnd = -1, dummy = -1;
        LoadXref.GetDestAddr(PatternSize, patternEnd, dummy);
        return patternEnd;
    }
    else if (IsKapPatternType())
    {
        int fluffedPatternSize = -1;
        FluffKapNumVectors(fluffedPatternSize);
        return fluffedPatternSize;
    }
    return PatternSize;
}




int  XS_PatternLV::
LoadMicroInstBlock(int LoadOffset, 
                   int ExpVecOffset,
		   int block,
                   int& numExpVecsInBlock) 
{
  if (block < 0) return 0;

  UTLPatternType Pattern_type = PatLV.GetPatternType();
  int data_ratio = Pattern_type.GetDataRatio ();

  //
  // Get the microinstruction data from the workspace
  std::vector<XSmicro_instr_id> microids;
  int max_vecs = 8192*MAX_X2_EXPANSION;
  microids.resize(max_vecs);
  void* buffer = (void*)&microids[0];
  bool complete_load = true;
  int bytes_read = PatLV.GetTSBlockData(block, XSPatWS::XS_WS_MICROID, buffer, max_vecs*4, false, complete_load);
  if (bytes_read < 0)
  {
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to load microinstruction data");
      return 0;
  }
  //
  // Create the microinstruction load object
  int NumVecs = bytes_read/sizeof(int);
  numExpVecsInBlock = NumVecs;
  microids.resize(NumVecs);
  XS_MicroInstObj * uInst = XS_MicroInstObjManager::Instance()->GetMicroInstObj(PatLV.GetID(), (UTLPatternContent)Pattern_type.GetPatternContent());

  // 
  // Insert extra vectors for microinstruction data
  if (IsScanPatternType())
  {
      std::vector<XSmicro_instr_id> microidsWithScan;
      InsertScanDataMicroinstructions(microids, ExpVecOffset, microidsWithScan);
      if (!uInst->LoadBlock (microidsWithScan, Pid, LoadOffset, PatLV, 
			 NULL, data_ratio, 
			 NULL, NULL))
          return 0;
      NumVecs = microidsWithScan.size();
  }
  else if (!uInst->LoadBlock (microids, Pid, LoadOffset, PatLV, 
			 NULL, data_ratio, 
			 NULL, NULL))
      return 0;
  
  return NumVecs;

}

//-------------------------------------------------------------------------------------------------------
// Resolve the tester specific labels (labels added by the translator for loops and for splitting
// between CPM and DPM memory.
//-------------------------------------------------------------------------------------------------------
bool XS_PatternLV::
ResolveTSLabels(XS_PatternLV* dpm_pat)
{
    if (XSMicroRefs != NULL)
	return XSMicroRefs->ResolveRefs(this, dpm_pat);
    return true;
}

//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
extern bool LtxUnitTestProgram;
bool XS_PatternLV::
RunningOnHW() 
{
    bool running_on_hw = false;
    if ((UTLPatternSupport::tr_sp_using_hw () == true) || (TR_DEBUG_PROD (FLOW_SUPPORT, BIT_31, FALSE)) || LtxUnitTestProgram) {
	running_on_hw = true;
    }
    return running_on_hw;
}


void XS_PatternLV::
UpdateGlobalMapping(XS_TimeSetLookup* timeset_lookup, 
                    UTLSrcPatVarSupport& utlSrcPat,
                    std::vector<int>& validPins)
{
    // update the global LTSA mapping 
    
    std::vector<int>::iterator pinIter;
    for (pinIter = validPins.begin(); pinIter != validPins.end(); pinIter++) {
        int pgid = *pinIter;
        // get a list of the cellids used in this pattern
        std::vector <int > ltog = utlSrcPat.GetLCellIdToCellIdLookup(pgid);
        std::map<int, unsigned char> cellidToTS;
        for (int imode = EV_PIN_PEC_MODE_4CH; imode < EV_PIN_PEC_MODE_MAX; imode++) {
            const XS_PinLUData &lookup_data = timeset_lookup -> GetLTSAddress(pgid, EV_PIN_PEC_MODE_DATA(imode));
            if (lookup_data.LU.empty() == false) {
                std::vector<int>::iterator cellidIter;
                for (cellidIter = ltog.begin(); cellidIter != ltog.end(); cellidIter++) {
                    int cellid = *cellidIter;
                    cellidToTS[cellid] = (cellid < lookup_data.LU.size()) ? lookup_data.LU[cellid] : -1;
                }
                m_ltsaMapping[pgid][imode] = cellidToTS;
            }
        }
    }
        

    // update the period timeset mapping, get the global period timeset mapping
    UTLDigitalSlice slice(PatLV.GetDomainId(), PatLV.GetPatternType().GetDataRatio());
    const std::vector<unsigned8> &periods = timeset_lookup->GetPeriodLTSAddress(slice);

    // get vectorids used in this pattern
    std::vector<int> ltogvectorid_lookup = utlSrcPat.GetLVectorIdToVectorIdLookup();
    std::vector<int>::iterator vecidIter;
    for (vecidIter = ltogvectorid_lookup.begin(); vecidIter != ltogvectorid_lookup.end(); vecidIter++) {
        unsigned int vectoridV = *vecidIter;
        UTLVectorIdSupport vectorId(vectoridV);
        UTLWFTNameSupport wftnameid = vectorId.GetWFTName();
        int wftnameidv = wftnameid.GetID();
        if (wftnameidv < periods.size())
            m_periodLtsaMapping[wftnameidv] = periods[wftnameidv];
    }

}

using namespace TSPatternSupportUtils;

bool XS_PatternLV::
GlobalMappingModified(XS_TimeSetLookup* timeset_lookup)
{
    bool mapping_modified = false;
    if (m_ltsaMapping.size()==0)
        mapping_modified = true;
    // check LTSA mapping
    
    if (mapping_modified == false) {
        std::map<int, std::map<int, std::map<int, unsigned char>>>::iterator localIter;
        for (localIter = m_ltsaMapping.begin(); localIter != m_ltsaMapping.end() && mapping_modified == false; localIter++) {
            int pgid = localIter->first;
            std::map<int, std::map<int, unsigned char>>& imodeToCellids = localIter->second;
            std::map<int, std::map<int, unsigned char>>::iterator imodeIter;
            for (imodeIter = imodeToCellids.begin(); imodeIter != imodeToCellids.end(); imodeIter++) {
                int imode = imodeIter->first;
                const XS_PinLUData &lookup_data = timeset_lookup -> GetLTSAddress(pgid, EV_PIN_PEC_MODE_DATA(imode));
                std::map<int, unsigned char> cellidToLtsa = imodeIter->second;
                std::map<int, unsigned char>::iterator cellIter;
                for (cellIter = cellidToLtsa.begin(); cellIter != cellidToLtsa.end(); cellIter++) {
                    int cellid = cellIter->first;
                    int origLtsa = cellIter->second;
                    if (origLtsa != 255 && origLtsa != lookup_data.LU[cellid])
                        mapping_modified = true;
                }
            }
        }
    }

    // check PeriodTS maping
    if (mapping_modified == false) {
        UTLDigitalSlice slice(PatLV.GetDomainId(), PatLV.GetPatternType().GetDataRatio());
        const std::vector<unsigned8> &periods = timeset_lookup->GetPeriodLTSAddress(slice);
        mapping_modified = MappingModified<unsigned8>(m_periodLtsaMapping, periods);
    }
    
    return mapping_modified;
}



//-------------------------------------------------------------------------------------------------------
// Load the pattern contents that are dirty
//-------------------------------------------------------------------------------------------------------
bool XS_PatternLV::
Load(UTL::SITE site, bool complete_load)
{
    if (validData == false) return false;

    bool load_status = true;
    UTLInstrVarCacheObj enableInsrVarCache(&PatLV);
    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    const UTLPatternNamespaceSupport pat_group = src_patlv.GetPatternNameSpace();
    int cpgid = pat_group.GetID();
    XS::ResAllocator* resourceAlloc = XS::ResAllocatorManager::GetResourceAllocator(cpgid);
    if (resourceAlloc == NULL) return false;

    UTLDigitalSlice slice(PatLV.GetDomainId(), PatLV.GetPatternType().GetDataRatio());
    XS::ResAllocatorSlice * sliceResAlloc = resourceAlloc->GetSlice(slice);
    if (sliceResAlloc == NULL) {
        char errMsg[1024];
        sprintf(errMsg, "Unable to load pattern '%s'. Internal error obtaining data TransationCount from ResourceAllocator.", src_patlv.GetName().c_str());
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
        return false;
    }

    unsigned int sliceResAllocTransCount = sliceResAlloc->GetPatternDataTransactionCount();
    bool transCountModified = (m_PatternDataTransactionCount != sliceResAllocTransCount);
    bool forceReload =( CheckForcePatternReloadFlag (XS_StaleVectors) == TRUE);
    bool patternStale = (LoaderStatus & XS_StaleVectors);    

    // load the micro-instructions
    if((load_status == true && LoaderStatus & (XS_StaleUI | XS_StaleTriggers)) ||
       (CheckForcePatternReloadFlag (XS_StaleUI) == TRUE)) {
	load_status = LoadMicroInst();
    }

    // load the micro instruction references
    if((LoaderStatus & ( XS_StaleUIRefs | XS_StaleTriggers)) || (CheckForcePatternReloadFlag(XS_StaleUIRefs) == TRUE)) {
	load_status = LoadUIRefs();
    }

    // load the pattern vector data
    if (load_status == true && RunningOnHW()) {
	if(patternStale || forceReload || transCountModified) {
            
            // update the pattern transaction count
            m_PatternDataTransactionCount = sliceResAlloc->GetPatternDataTransactionCount();
            XS_TimeSetLookup* timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(cpgid);
        
            // possbile global mapping change, check to see if a reload is required
            bool mappingModified = GlobalMappingModified(timeset_lookup);
            if (forceReload == false && patternStale == false && mappingModified == false) {
                return true;
            }
            
            if (mappingModified && (patternStale == false)) {
                complete_load = true;
                LoaderStatus = XS_InitialLoad;
            }
            
            const UTL::PinML pat_pins = PatLV.GetPins();
            std::vector<int> validPins = GetFilteredPgidPins(pat_pins);

            UpdateGlobalMapping(timeset_lookup, src_patlv, validPins);
	    load_status = LoadPattern(site, complete_load, 0);
	}
    }

	    
    // load the perid timesets.
    if((load_status == true && LoaderStatus & XS_StaleWFRefs) || (CheckForcePatternReloadFlag(XS_StaleWFRefs) == TRUE)) {
	load_status = LoadWFRefs();
    }

    //  update the patSelect location for DspSend patterns SELECT statement location.
    if (IsCpmPatternType()) {
        int cpmPid = -1;
        int dspPinsPgid = -1;
        std::vector<XSDspSelectInfo> dspSelectLocs = GetSelectInfo(cpmPid, dspPinsPgid);
        std::vector<XSDspSelectInfo> ::iterator selectItr;
        std::vector<int32> selectLocs;

        for (selectItr = dspSelectLocs.begin(); selectItr != dspSelectLocs.end(); selectItr++)
            selectLocs.push_back(selectItr->selectLoc);

        PatternManagement::UpdateDspPatSelect(cpmPid, dspPinsPgid, selectLocs);
    }

    PatternManagement::EnsureReservedCpmInMemory();

    if (load_status == true) {
	ResetLoaderStatus(XS_InitialLoad);
	SetLoaderStatus (XS_PatternLoaded);
    }

    return load_status;
}



//-----------------------------------------------------------------------------
// Return info on locations in the pattern that contained Select statements. The
// return vector contains the offset in the patternLV, and the select number. The
// pid of the pattern object is also returned.
//-----------------------------------------------------------------------------
std::vector<XSDspSelectInfo> XS_PatternLV::
GetSelectInfo(int& cpmpid, int& dspPinsPgid)
{
    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    dspPinsPgid = src_patlv.GetDspSendPins();
    cpmpid = Pid;
    return DspSelectInfo;
}

//-----------------------------------------------------------------------------
// Adds information for the select statement, the offset and the value.
//-----------------------------------------------------------------------------
void XS_PatternLV::
AddSelectInfo(int selectOffset, int selectValue)
{
    XSDspSelectInfo selectInfo(selectOffset, selectValue);
    DspSelectInfo.push_back(selectInfo);
}

//-----------------------------------------------------------------------------
// Clears the selectInfo data (clear at begining of micro code load).
//-----------------------------------------------------------------------------
void XS_PatternLV::
ClearSelectInfo()
{
    DspSelectInfo.clear();
}


bool XS_PatternLV::
UpdateSingleCounter(UTLDigitalSlice &slice, int site, unsigned int modify_addr, unsigned int count, bool isRepeat, bool isLoop)
{
    int orig_modify_addr = modify_addr;
    CountMapType::const_iterator countItr   = m_LoopMap.find(std::make_pair(site, orig_modify_addr));
    evReg.Write( IGSTART, 0, modify_addr);
    unsigned int origCount;
    if (isRepeat) {
	// check to see if the rpt location needs to be modified this will happen if the rpt is
	// translated into LDA/RPT
	unsigned int instr;
	instr = evReg.Read(IGINS, 0);
	if (((instr & 0x8) == 0x0)) {
	    // this location is not a rpt, it is the LDA location, change the location to modify for the RPT
	    modify_addr += 1;
	    evReg.Write( IGSTART, 0, modify_addr);
	}
    }

    if (countItr == m_LoopMap.end()) {
        origCount = evReg.Read(IGDAT, 0);
	if ((isRepeat == false && isLoop == true) || orig_modify_addr != modify_addr)
	    origCount += 1;
        m_LoopMap[std::make_pair(site, orig_modify_addr)] = origCount;
    } else 
        origCount = countItr->second;
    if (count < origCount) {
        char errMsg[1000];
        if (isRepeat)
            sprintf(errMsg, "In call to \"ModifyRepeatCounter\" the RPT Count (%i) less than the rpt count, (%i), when the pattern is compiled.", count, origCount);
        else
            sprintf(errMsg, "In call to \"ModifyLoopCounter\" the Loop Count (%i) less than the loop count, (%i), when the pattern is compiled.", count, origCount);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
        return false;
    }
    // do the counter modification, loop count is count value -1, rpt count is count -1 if split rpt to add LDA
    // if using LC1, etc IsRepeat is false and isLoop is false, count is not modified
    if ((isRepeat == false && isLoop == true) || orig_modify_addr != modify_addr)
	count -= 1;
    evReg.Write( IGDAT, 0, count);

    // update the copy of the pattern in DPM
    int vsegid = 0; // for MSDI patterns
    int num_cpm_vecs = 1;
    GpidObject::CacheOidForPostProcess (modify_addr, num_cpm_vecs, GetPID(), slice);
    PatternManagement::EndOfPatternLoad (-1/*threadReloadId*/, EVr_LOAD_ALL_PHASES); // parametera are not used by the function
    return true;
}

bool XS_PatternLV::
UpdateCounter( UTL_ModCounterStruct const &inData, UTLDigitalSlice &slice, std::vector<int> &sites, unsigned int count, bool isRepeat)
{
    bool status = false;  // assume fail
    UTLPatternSupport utlpat(inData.PatternId);
    UTLPatLabelSupport patLabel(inData.LabelId);
    std::string siteValuesStr = (const char*)(inData.Value.GetText());
    // check the values to see if they are valid
    std::vector<unsigned int> siteValues;
    bool values_valid = (isRepeat) ? utlpat.GetAndCheckCountValues(inData.Value, MIN_XS_CPM_REPEAT_COUNT, MAX_XS_CPM_REPEAT_COUNT, \
                                                                   "\'DIGITAL.ModifyRepeatCounter\' on XS digital", siteValues) 
                                   : utlpat.GetAndCheckCountValues(inData.Value, MIN_XS_LOOP_COUNT, MAX_XS_LOOP_COUNT, \
                                                                   "\'DIGITAL.ModifyLoopCounter\' on XS digital", siteValues);
    if (values_valid == false) 
	    return status;

    UTL::StringS patName = utlpat.GetName();
    UTL::StringS labelName = patLabel.GetName();
    PatternManagement::EnsureReservedCpmInMemory();
    PatternManagement::EnsurePatternInMemory ( GetPID());
    XS_Plid xsPlid(slice, inData.LabelId);
    unsigned int genericLabelOffset = patLabel.GetStartVector(slice);
    unsigned int tsLabelOffset = xsPlid.GetVectorOffset();

    if ( tsLabelOffset == -1 ) {
        char errMsg[1000];
        sprintf(errMsg, "In call to %s, the label (%s.%s) is not a valid label.",  \
                (isRepeat) ? "\'ModifyRepeatCounter\'" : "\'ModifyLoopCounter\'",  \
                (const char *)patName, (const char*) labelName);                                          
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
        return status;
    }

    bool isLoopInstr = false;
    bool valid_loc = (isRepeat) ? utlpat.ValidRptLocation(slice, genericLabelOffset) : 
        utlpat.ValidLoopCountLocation(slice, genericLabelOffset, isLoopInstr);
    if ( valid_loc == false ) {
        char errMsg[1000];
        sprintf(errMsg, "In call to %s, the Micro instruction at (%s.%s) is not a valid %s instruction.",  \
                (isRepeat) ? "\'ModifyRepeatCounter\'" : "\'ModifyLoopCounter\'",                          \
                (const char *)patName, (const char*) labelName, (isRepeat) ? "RPT" : "LOOP");                                          
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);                               
        return status;
    }

    int addr = (GetPhysicalAddr()/GetDataRatio() + tsLabelOffset);  
    // isLoopInstr is false for LCn instruction
    int modify_addr = (isRepeat || isLoopInstr == false) ? addr : addr - 1;
    for (int ii = 0; ii < sites.size(); ii++) {
        if (sites[ii] == 0) {
            status = UpdateSingleCounter(slice, sites[ii], modify_addr, count, isRepeat, isLoopInstr);
        } else {
            XS::SliceSegContext xseg(slice, (SITE)sites[ii]);
            status = UpdateSingleCounter(slice, sites[ii], modify_addr, count, isRepeat, isLoopInstr);
        }
        if (status == false)
            return status;
    }
    if (isRepeat)
	utlpat.ChangeSegLookupRptCountValue(slice, genericLabelOffset, siteValuesStr.c_str(), siteValues);
    else
	utlpat.ChangeSegLookupLoopValue(slice, genericLabelOffset, siteValuesStr.c_str(), siteValues);
    return true;
}

bool XS_PatternLV::
VerifyPattern(UTLDigitalSlice slice, int hwType)
{
    bool verifyStatus = true;
    printf ("Start PatternVerify \n");

    printf ("PatternVerify Complete, verify = %s \n", ((verifyStatus) ? "Good" : "Fail"));
    return verifyStatus;
}



#endif //!defined(STAND_ALONE)

int XS_PatternLV::
GetTSLabelLocation(std::string labelname)
{
    int label_loc = -1;
    if (XSLabelTable != NULL) {
	label_loc = XSLabelTable->GetLabelLoc(labelname);
    }
    return label_loc;
}


//-------------------------------------------------------------------------------------------------------
// Dump contents of the object.
//-------------------------------------------------------------------------------------------------------
void XS_PatternLV::
DebugDump(FILE* fout, int indent) const
{
  fprintf (fout, "%sDebugDump of XS_PatternLV \n", 
	   EV_NS(ev_Indent(indent)));

  XS_MicroInstTable* MicroInstrTable = XS_MicroInstDataManager::Instance()->GetMicroInstTable(PatLV.GetID());
  if (MicroInstrTable != NULL)
      MicroInstrTable->DebugDump(fout, indent);

  if (XSXref != NULL) {
      XSXref->DebugDump(fout, indent+1);
  }
  
  if (XSLabelTable != NULL) {
      XSLabelTable->DebugDump(fout, indent+1);
  }

  if (XSMicroRefs != NULL) {
      XSMicroRefs->DebugDump(fout, indent+1);
  }

  if (PatternWorkSpace != NULL)
  {
      PatternWorkSpace->DebugDump(fout, indent+1);
  }

  if (!SlotToScanPinsSetMap.empty())
  {
      fprintf(fout, "%sScan pins configuration\n", EV_NS(ev_Indent(indent)));
      for (std::map<int, std::set<int> >::const_iterator SlotToScanPinsSetMapIter = SlotToScanPinsSetMap.begin(); SlotToScanPinsSetMapIter != SlotToScanPinsSetMap.end(); SlotToScanPinsSetMapIter++)
      {
          int boardSlot = SlotToScanPinsSetMapIter->first;
          const std::set<int> &scanPinsForSlot = SlotToScanPinsSetMapIter->second;
          fprintf (fout, "%sBoard Slot = %d\n", EV_NS(ev_Indent(indent)), boardSlot);
          fprintf(fout, "%sChannels: ", EV_NS(ev_Indent(indent)));
          for (std::set<int>::const_iterator PinsSetIter = SlotToScanPinsSetMapIter->second.begin(); PinsSetIter != SlotToScanPinsSetMapIter->second.end(); PinsSetIter++)
                fprintf (fout, "%d, ", *PinsSetIter);
          fprintf (fout, "\n");
          std::map<int, ScanShiftData>::const_iterator SlotToScanShiftDataMapIter = SlotToScanShiftDataMap.find(boardSlot);
          if (SlotToScanShiftDataMapIter != SlotToScanShiftDataMap.end())
              cout << SlotToScanShiftDataMapIter->second << endl;
      }
  }
  fprintf(fout, "%sPid = %d\n", EV_NS(ev_Indent(indent)), Pid); 
  fprintf (fout, "%sPhysicalAddr = %d\n", EV_NS(ev_Indent(indent)), PhysicalAddr);
  fprintf (fout, "%sPatternSize = %d\n", EV_NS(ev_Indent(indent)), PatternSize);
  fprintf (fout, "%sPatternCount = %d\n", EV_NS(ev_Indent(indent)), PatternCount);
  fprintf (fout, "%sLoaderStatus = %x\n", EV_NS(ev_Indent(indent)), LoaderStatus);
  fprintf (fout, "%sEnd XS_PatternLV dump \n", EV_NS(ev_Indent(indent)));
  fprintf (fout, "\n");
}


//===============================================================================================================================
//  XS_NormPatternLV
//===============================================================================================================================
XS_NormPatternLV::XS_NormPatternLV(int patlvid):  XS_PatternLV(patlvid)
{
}

XS_NormPatternLV::XS_NormPatternLV():  XS_PatternLV()
{
}


XS_NormPatternLV::~XS_NormPatternLV()
{
}



//===============================================================================================================================
//===============================================================================================================================

XS_TSLabelTable::
XS_TSLabelTable()
{
}

XS_TSLabelTable::
~XS_TSLabelTable()
{
}

void XS_TSLabelTable::
Clear()
{
    label_lookup.clear();
}

void XS_TSLabelTable::
AddLabel(const std::string label_name, int label_offset)
{
    label_lookup[label_name] = label_offset;
}

int XS_TSLabelTable::
GetLabelLoc(const std::string label_name)
{
    int label_loc = -1;
    int num_found = label_lookup.count(label_name);
    map<std::string, int>::iterator label_lookup_itr = label_lookup.find(label_name);
    if (label_lookup_itr != label_lookup.end()) 
	label_loc = label_lookup_itr->second;

    return label_loc;
}

void XS_TSLabelTable::
DebugDump(FILE* file, int indent)
{
    int num_labels = label_lookup.size();
    fprintf(file, "%sDumping TSLabelTable, num_labels = %d\n",  EV_NS(ev_Indent(indent)), num_labels);
    int label_index = 0;
    map<std::string, int>::iterator label_lookup_itr;
    XS_TSLabelTable* ptr = (XS_TSLabelTable*)this; 
    for (label_lookup_itr = ptr->label_lookup.begin(); label_lookup_itr != ptr->label_lookup.end(); label_lookup_itr++) {
	const char* label_name = label_lookup_itr->first.c_str();
	int label_loc = label_lookup_itr->second;
	fprintf(file, "%sLabel[%d] = Name = %s, LabelLoc = %d\n",  EV_NS(ev_Indent(indent+1)), label_index, label_name, label_loc);
	label_index++;
    }
}

void XS_TSLabelTable::
Serialize(std::vector<int>& out_data) const
{
    int num_labels = label_lookup.size();
    out_data.push_back(num_labels);
    XS_TSLabelTable* ptr = (XS_TSLabelTable*)this; 
    map<std::string, int>::iterator label_lookup_itr;
    int label_index = 0;
    for (label_lookup_itr = ptr->label_lookup.begin(); label_lookup_itr != ptr->label_lookup.end(); label_lookup_itr++) {
	int label_loc = label_lookup_itr->second;
	out_data.push_back(label_loc);
	XS_Pattern::SerializeName(label_lookup_itr->first, out_data);
	label_index++;
    }
}

void XS_TSLabelTable::
Deserialize(std::vector<int>& serialized_data)
{
    Clear();
    int index = 0;
    int num_labels = serialized_data[index++];
    for (int label_index = 0; label_index < num_labels; label_index++) {
	int label_loc = serialized_data[index++];
	std::string label_name = XS_Pattern::DeserializeName(serialized_data, index);
	label_lookup[label_name] = label_loc;
    }
}
    


//===============================================================================================================================
//===============================================================================================================================

XS_TSMicroRefTable::
XS_TSMicroRefTable():
    refs_resolved(false)
{
}

XS_TSMicroRefTable::
~XS_TSMicroRefTable()
{
}

void XS_TSMicroRefTable::
Clear()

{
    ref_location.clear();
    resolved_addr.clear();
    ref_type.clear();
    ref_label.clear();
    resolved_pat.clear();
}


bool XS_TSMicroRefTable::
AddRef(int offset, XS_MicroInstRefType type, const std::string refname)
{
    ref_location.push_back(offset);
    resolved_addr.push_back(-1);
    ref_type.push_back(type);
    ref_label.push_back(refname);
    resolved_pat.push_back(NULL);
    return true;
}

bool XS_TSMicroRefTable::
ResolveRefs(XS_PatternLV* cpm_pat, XS_PatternLV* dpm_pat)
{
    int num_refs = ref_location.size();
    int num_refs_resolved = 0;
    for (int ref_index = 0; ref_index < num_refs; ref_index++) {
	XS_MicroInstRefType reftype = ref_type[ref_index];
	if (reftype == XS_RefIntenalLabel) {
	    std::string labelname = ref_label[ref_index];
	    int resolvedloc = cpm_pat->GetTSLabelLocation(labelname);
	    if (resolvedloc >= 0) {
		resolved_pat[ref_index] = cpm_pat;
		resolved_addr[ref_index] = resolvedloc;
		num_refs_resolved++;
	    }
	    else {
 		const char* label = labelname.c_str();
		if (label != NULL && label[0] == '.') {
		    resolved_pat[ref_index] = cpm_pat;
		    resolved_addr[ref_index] = ref_location[ref_index];
		    num_refs_resolved++;
		}
	    }
	}
	else {
	    std::string labelname = ref_label[ref_index];
	    int resolvedloc = (dpm_pat != NULL) ? dpm_pat->GetTSLabelLocation(labelname) : -1;
	    if (resolvedloc >= 0) {
		resolved_pat[ref_index] = dpm_pat;
		resolved_addr[ref_index] = resolvedloc;
		num_refs_resolved++;
	    }
	}
    }

    if (num_refs_resolved == num_refs)
	refs_resolved = true;

    return refs_resolved;
}

int XS_TSMicroRefTable::
GetNumReferences() const
{
    return ref_location.size();
}

XS_PatternLV* XS_TSMicroRefTable::
GetReferenceInfo(int ref_index, int& ref_offset, int& resolved_offset) const
{
    ref_offset = -1;
    resolved_offset = -1;
    if (ref_index >=  ref_location.size())
	return NULL;

    ref_offset = ref_location[ref_index];
    resolved_offset = resolved_addr[ref_index];
    return resolved_pat[ref_index];
}

void XS_TSMicroRefTable::
DebugDump(FILE* file, int indent) const
{
    int num_refs = ref_location.size();
    fprintf(file, "%sDumping TSMicroRefTable, num_refrences = %d\n",  EV_NS(ev_Indent(indent)), num_refs);
    for (int ref_index = 0; ref_index < num_refs; ref_index++) {
	int ref_offset = ref_location[ref_index];
	const char* ref_name = ref_label[ref_index].c_str();
	int resolved_loc = resolved_addr[ref_index];
	int reftype = ref_type[ref_index];
	XS_PatternLV* resolvedpat = resolved_pat[ref_index];
	const char* resolved_patname = NULL;
	if (resolvedpat != NULL)
	    resolved_patname = resolvedpat->GetName();
	fprintf(file, "%sMicroRef[%d] = Offset = %d, RefName = %s, ResolvedAddr = %d, RefType = %d, ResolvedPat = %s\n",  
		EV_NS(ev_Indent(indent+1)), ref_index, ref_offset, EV_NS(ref_name), resolved_loc, reftype, EV_NS(resolved_patname)); //SPR 161389
    }
}

void XS_TSMicroRefTable::
Serialize(std::vector<int>& out_data) const
{
    int num_refs = ref_location.size();
    out_data.push_back(num_refs);
    for (int ref_index = 0; ref_index < num_refs; ref_index++) {
	int ref_offset = ref_location[ref_index];
	out_data.push_back(ref_offset);
	int reftype = ref_type[ref_index];
	out_data.push_back(reftype);
	std::string labelname = ref_label[ref_index];
	XS_Pattern::SerializeName(labelname, out_data);
    }
}

void XS_TSMicroRefTable::
Deserialize(std::vector<int>& serialized_data)
{
    Clear();
    int index = 0;
    int num_refs = serialized_data[index++];
    for (int ref_index = 0; ref_index < num_refs; ref_index++) {
	int ref_offset = serialized_data[index++];
	XS_MicroInstRefType reftype = (XS_MicroInstRefType)serialized_data[index++];
	std::string refname = XS_Pattern::DeserializeName(serialized_data, index);
	AddRef(ref_offset, reftype, refname);
    }
}




//====================================================================================================
//====================================================================================================

using namespace std;


XS_MicroInstTable::
XS_MicroInstTable()
{
}

XS_MicroInstTable::
~XS_MicroInstTable()
{
}

void XS_MicroInstTable::
Clear()

{
    MicroIdData.clear();
    MicoInstrsLookup.clear();
}

int XS_MicroInstTable::
GetNumMicroInstrs() const
{
    return MicroIdData.size();
}

const XSPatternMicroInstrData* XS_MicroInstTable::
GetMicroInstData(int microIdDataIndex) const
{
    if (microIdDataIndex >= 0 && microIdDataIndex < MicroIdData.size()) 
        return MicroIdData[microIdDataIndex];
    return NULL;
}

int XS_MicroInstTable::
SubmitMicroInst(const XSPatternMicroInstrData& micro_instr)
{
   int micro_instid = -1;
    map<XSPatternMicroInstrData, int>::iterator micro_inst_itr = MicoInstrsLookup.find(micro_instr);
    if (micro_inst_itr == MicoInstrsLookup.end()) {

	// check for an unused id
	micro_instid = 0;
        std::vector<XSPatternMicroInstrData*>::iterator microid_it;
	bool found = false;
	for (microid_it = MicroIdData.begin(); microid_it != MicroIdData.end() && found == false; microid_it++, micro_instid++ ) {
	    if (MicroIdData[micro_instid] == NULL)
		found = true;
	}
	if (found == false) {
	    // create a new id
	    micro_instid = MicroIdData.size();
	    MicroIdData.resize(micro_instid+1);
	}

	pair<map<XSPatternMicroInstrData, int>::iterator, bool> mapit;
	mapit = MicoInstrsLookup.insert(pair<XSPatternMicroInstrData, int>(micro_instr, micro_instid));
	MicroIdData[micro_instid] = (XSPatternMicroInstrData*)&mapit.first->first;

    }
    else
	micro_instid = micro_inst_itr->second;

    return micro_instid;
}

void XS_MicroInstTable::
Serialize(std::vector<int>& out_data) const
{
    out_data.clear();
    int num_microids = GetNumMicroInstrs();
    out_data.push_back(num_microids);
    for (int microid = 0; microid < num_microids; microid++) {
	const XSPatternMicroInstrData* micro_data = GetMicroInstData(microid);
	if (micro_data != NULL) {
	    micro_data->Serialize(out_data);
	}
    }
}

void XS_MicroInstTable::
Deserialize(std::vector<int>& serialized_data)
{
    Clear();
    int num_microids = serialized_data[0];
    int mindex = 1;
    XSPatternMicroInstrData microdata;
    for (int microid = 0; microid < num_microids; microid++) {
	microdata.Clear();
	microdata.Deserialize(serialized_data, mindex);
	int new_microid = SubmitMicroInst(microdata);
    }
}

void XS_MicroInstTable::
DebugDump(FILE* file, int indent) const
{
    int num_microids = GetNumMicroInstrs();
    fprintf (file, "%sDuming XS_PatternLV MicroInstrTable\n", EV_NS(ev_Indent(indent+1)));
    fprintf (file, "%sMicroTable contains %d instructions\n", EV_NS(ev_Indent(indent+1)), num_microids);
    for (int microid = 0; microid < num_microids; microid++) {
	const XSPatternMicroInstrData* micro_data = GetMicroInstData(microid);
	if (micro_data != NULL) {
	    fprintf (file,"%sMicroTable[%d] = \n", EV_NS(ev_Indent(indent+1)), microid);
	    micro_data->DebugDump(file, indent+1);  
	}
	else
	    fprintf (file,"%sMicroTable[%d] = NULL \n", EV_NS(ev_Indent(indent+1)), microid);
	fprintf (file, "\n");
    }
    fprintf (file, "\n");
}


//------------------------------------------------------------------------------------
XS_MicroInstDataManager* XS_MicroInstDataManager::m_instance = NULL;

XS_MicroInstDataManager::
XS_MicroInstDataManager()
{
    // Intentionally left blank
}

XS_MicroInstDataManager::
~XS_MicroInstDataManager()
{
    std::map<int, XS_MicroInstTable*>::iterator mtiter;
    for (mtiter = MicroInstTables.begin(); mtiter != MicroInstTables.end(); mtiter++) {
	delete mtiter->second;
    }
    MicroInstTables.clear();
    m_instance = NULL;
}

// returns singleton instance
XS_MicroInstDataManager * XS_MicroInstDataManager::
Instance() 
{
    if (m_instance == NULL) {
        m_instance = new XS_MicroInstDataManager();
    }
    return m_instance;
}

// get PatternExec instance for pId, or create one if necessary
XS_MicroInstTable* XS_MicroInstDataManager::
GetMicroInstTable(int patlvid)
{
    XS_MicroInstTable* inst_table = NULL;
    map<int, XS_MicroInstTable*>::iterator microit = MicroInstTables.find(patlvid);
    if (microit == MicroInstTables.end()) {
	inst_table = new XS_MicroInstTable();
	MicroInstTables[patlvid] = inst_table;
    }
    else
	inst_table = microit->second;

    return inst_table; 
}


//-----------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// XSPatternMicroInstrData class - Class for source pattern micro-instruction data 
// model support.
// ---------------------------------------------------------------------------
XSPatternMicroInstrData::
XSPatternMicroInstrData():
    instr(0),
    instr3(0),
    instr4(0),
    value(0),
    trigused(32, 0),
    initused(32, 0),
    startused(32, 0),
    nextused(32, 0),
    holdused(32, 0),
    labeloffset(0)
{
}





XSPatternMicroInstrData& XSPatternMicroInstrData::
operator=(const XSPatternMicroInstrData& ot)
{
    XSPatternMicroInstrData& non_const_ot = (XSPatternMicroInstrData&)ot;
    instr = ot.GetInstr();
    instr3 = ot.GetType3Instrs();
    instr4 = ot.GetType4Instrs();
    trigused = non_const_ot.GetTrigUsed();
    initused = non_const_ot.GetInitUsed();
    startused = non_const_ot.GetStartUsed();
    nextused = non_const_ot.GetNextUsed();
    holdused = non_const_ot.GetHoldUsed();
    value = ot.GetValue();
    if (ot.labelname.c_str() != NULL)
	labelname = ot.labelname;
    labeloffset = ot.labeloffset;
    return *this;
}



bool XSPatternMicroInstrData::
operator==(const XSPatternMicroInstrData& ot) const
{
    return (instr == ot.instr && 
            value == ot.value && 
            instr3 == ot.instr3 && 
            instr4 == ot.instr4 && 
            ((trigused == ot.trigused) || ((trigused.LargestDefined() == -1) && (ot.trigused.LargestDefined() == -1))) &&
            ((initused == ot.initused) || ((initused.LargestDefined() == -1) && (ot.initused.LargestDefined() == -1))) &&
            ((startused == ot.startused) || ((startused.LargestDefined() == -1) && (ot.startused.LargestDefined() == -1))) &&
            ((nextused == ot.nextused) || ((nextused.LargestDefined() == -1) && (ot.nextused.LargestDefined() == -1))) &&
            ((holdused == ot.holdused) || ((holdused.LargestDefined() == -1) && (ot.holdused.LargestDefined() == -1))) &&
            labelname == ot.labelname &&
	    labeloffset == ot.labeloffset);
}

bool XSPatternMicroInstrData::
operator<(const XSPatternMicroInstrData& ot) const
{
    bool lessthan = true;
    unsigned32 combined_inst = instr | instr3;
    unsigned32 combined_ot_inst = ot.instr | ot.instr3;
    if (combined_inst == combined_ot_inst) {
	if (value == ot.value) {
	    if (instr4 == ot.instr4) {
		if (labelname == ot.labelname) {
		    // check the bit arrays to determine the ordering
		    if (trigused == ot.trigused || ((trigused.LargestDefined() == -1) && (ot.trigused.LargestDefined() == -1))) {
			if (initused == ot.initused || ((initused.LargestDefined() == -1) && (ot.initused.LargestDefined() == -1)) ) {
			    if (startused == ot.startused || ((startused.LargestDefined() == -1) && (ot.startused.LargestDefined() == -1))) {
				if (nextused == ot.nextused || ((nextused.LargestDefined() == -1) && (ot.nextused.LargestDefined() == -1))) {
				    if (holdused == ot.holdused || ((holdused.LargestDefined() == -1) && (ot.holdused.LargestDefined() == -1))) {
					lessthan = false;
				    }
				    else {
					lessthan = (holdused < ot.holdused);
				    }
				}
				else {
				    lessthan = (nextused < ot.nextused);
				}
			    }
			    else {
				lessthan = (startused < ot.startused);
			    }
			}
			else {
			    lessthan = (initused < ot.initused);
			}
		    }
		    else {
			lessthan = (trigused < ot.trigused);
		    }
		}
		else {
		    lessthan = (labelname < ot.labelname);
		}
	    }
	    else
		lessthan = (instr4 < ot.instr4);
	}
	else
	    lessthan = (value < ot.value);
    }
    else 
	lessthan = (combined_inst < combined_ot_inst);
    
    return lessthan;
}


XSPatternMicroInstrData::
~XSPatternMicroInstrData()	
{
}

void XSPatternMicroInstrData::
Clear()
{
    instr = 0;
    instr3 = 0;
    instr4 = 0;
    value = 0;
    trigused.Zap();
    initused.Zap();
    startused.Zap();
    nextused.Zap();
    holdused.Zap();
    labeloffset = 0;
    labelname.clear();
}

void XSPatternMicroInstrData::
Serialize(std::vector<int>& outdata) const
{
    outdata.push_back(instr);
    outdata.push_back(instr3);
    outdata.push_back(instr4);
    outdata.push_back(value);
    int trig_used_size = trigused.VIntArray::GetSize();
    outdata.push_back(trig_used_size);
    if (trig_used_size != 0) {
	int* trigs = trigused.GetArray();
	for (int index =0; index < trig_used_size; index++)
	    outdata.push_back(trigs[index]);
    }
    int init_used_size = initused.VIntArray::GetSize();
    outdata.push_back(init_used_size);
    if (init_used_size != 0) {
	int* inits = initused.GetArray();
	for (int index =0; index < init_used_size; index++)
	    outdata.push_back(inits[index]);
    }

    int start_used_size = startused.VIntArray::GetSize();
    outdata.push_back(start_used_size);
    if (start_used_size != 0) {
	int* starts = startused.GetArray();
	for (int index =0; index < start_used_size; index++)
	    outdata.push_back(starts[index]);
    }

    int next_used_size = nextused.VIntArray::GetSize();
    outdata.push_back(next_used_size);
    if (next_used_size != 0) {
	int* nexts = nextused.GetArray();
	for (int index =0; index < next_used_size; index++)
	    outdata.push_back(nexts[index]);
    }

    int hold_used_size = holdused.VIntArray::GetSize();
    outdata.push_back(hold_used_size);
    if (hold_used_size != 0) {
	int* holds = holdused.GetArray();
	for (int index =0; index < hold_used_size; index++)
	    outdata.push_back(holds[index]);
    }

    outdata.push_back(labeloffset);
    XS_Pattern::SerializeName(labelname, outdata);
}

void XSPatternMicroInstrData::
Deserialize(std::vector<int>& data, int& mindex)
{
    instr = data[mindex++];
    instr3 = data[mindex++];
    instr4 = data[mindex++];
    value = data[mindex++];

    int num_trig = data[mindex++];
    if (num_trig > 0) {
	trigused.Zap();
	trigused.VIntArray::PreSize(num_trig-1);
	for (int trig_index = 0; trig_index < num_trig; trig_index++) {
	    trigused[trig_index] = data[mindex++];
	}
    }

    int num_init = data[mindex++];
    if (num_init > 0) {
	initused.Zap();
	initused.VIntArray::PreSize(num_init-1);
	for (int init_index = 0; init_index < num_init; init_index++) {
	    initused[init_index] = data[mindex++];
	}
    }

    int num_start = data[mindex++];
    if (num_start > 0) {
	startused.Zap();
	startused.VIntArray::PreSize(num_start-1);
	for (int start_index = 0; start_index < num_start; start_index++) {
	    startused[start_index] = data[mindex++];
	}
    }

    int num_next = data[mindex++];
    if (num_next > 0) {
	nextused.Zap();
	nextused.VIntArray::PreSize(num_next-1);
	for (int next_index = 0; next_index < num_next; next_index++) {
	    nextused[next_index] = data[mindex++];
	}
    }

    int num_hold = data[mindex++];
    if (num_hold > 0) {
	holdused.Zap();
	holdused.VIntArray::PreSize(num_hold-1);
	for (int hold_index = 0; hold_index < num_hold; hold_index++) {
	    holdused[hold_index] = data[mindex++];
	}
    }


    labeloffset = data[mindex++];
    labelname = XS_Pattern::DeserializeName(data, mindex);
    
}


void XSPatternMicroInstrData::
SetInstr(int newinstr)
{
    instr = newinstr;
}

void XSPatternMicroInstrData::
SetType3Instrs(int type3)
{
    instr3 = type3;
}

void XSPatternMicroInstrData::
SetType4Instrs(int type4)
{
    instr4 = type4;
}

void XSPatternMicroInstrData::
SetTrigUsed(const VBitArray &val)
{
    trigused = val;
}

void XSPatternMicroInstrData::
SetInitUsed(const VBitArray &val)
{
    initused = val;
}

void XSPatternMicroInstrData::
SetStartUsed(const VBitArray &val)
{
    startused = val;
}

void XSPatternMicroInstrData::
SetNextUsed(const VBitArray &val)
{
    nextused = val;
}

void XSPatternMicroInstrData::
SetHoldUsed(const VBitArray &val)
{
    holdused = val;
}


void XSPatternMicroInstrData::
SetValue(unsigned int newValue)
{
    value = newValue;
}

void XSPatternMicroInstrData::
SetLabelName(const char* newlabel)
{
    if (newlabel == NULL)
	labelname.clear();
    else
	labelname = newlabel;
}

unsigned int  XSPatternMicroInstrData::
GetInstr() const
{
    return instr;
}

unsigned int XSPatternMicroInstrData::
GetType3Instrs() const
{
    return instr3;
}

unsigned int XSPatternMicroInstrData::
GetType4Instrs() const
{
    return instr4;
}

unsigned int XSPatternMicroInstrData::
GetValue() const
{
    return value;
}

VBitArray& XSPatternMicroInstrData::
GetNextUsed()
{
    return nextused;
}

VBitArray& XSPatternMicroInstrData::
GetHoldUsed()
{
    return holdused;
}

VBitArray& XSPatternMicroInstrData::
GetStartUsed()
{
    return startused;
}



VBitArray& XSPatternMicroInstrData::
GetTrigUsed()
{
    return trigused;
}

VBitArray& XSPatternMicroInstrData::
GetInitUsed()
{
    return initused;
}

bool XSPatternMicroInstrData::
IsNOP() const
{
    return (instr == 0 && instr3 == 0 && instr4 == 0);
}


bool XSPatternMicroInstrData::
ContainsLC() const 
{
    bool contains_lc = (instr == EVi_VX6_CPM_LC1 || instr == EVi_VX6_CPM_LC2 || instr == EVi_VX6_CPM_LC3 || instr == EVi_VX6_CPM_LC4);
    return contains_lc;
}

bool XSPatternMicroInstrData::
ContainsLCR() const
{
    bool contains_lcr = (instr == EVi_VX6_CPM_LCR1 || instr == EVi_VX6_CPM_LCR2 || instr == EVi_VX6_CPM_LCR3 || instr == EVi_VX6_CPM_LCR4);
    return contains_lcr;
}


static map<int, string> type1String = {
    {EVi_VX6_NOP, "NOP"},
    {EVi_VX6_CPM_COND, "COND "},
    {EVi_VX6_CPM_JSR, "JSR "},
    {EVi_VX6_CPM_CJSR, "CJSR "},
    {EVi_VX6_CPM_JMP, "JMP "},
    {EVi_VX6_CPM_CJMP, "CJMP "},
    {EVi_VX6_CPM_ENDL1, "ENDL1"},
    {EVi_VX6_CPM_ENDL2, "ENDL2"},
    {EVi_VX6_CPM_ENDL3, "ENDL3"},
    {EVi_VX6_CPM_ENDL4, "ENDL4"},
    {EVi_VX6_RPT, "RPT "},
    {EVi_VX6_CPM_STOP, "STOP"},
    {EVi_VX6_CPM_STOPFAIL, "STOP_FAIL"},
    {EVi_VX6_CPM_RET, "RET"},
    {EVi_VX6_CPM_CRET, "CRET"},
    {EVi_VX6_CPM_JSRI, "JSRI"},
    {EVi_VX6_CPM_CJSRI, "CJSRI"},
    {EVi_VX6_CPM_LC1, "LC1 "},
    {EVi_VX6_CPM_LC2, "LC2 "},
    {EVi_VX6_CPM_LC3, "LC3 "},
    {EVi_VX6_CPM_LC4, "LC4 "},
    {EVi_VX6_CPM_KA, "KA"}
};

static map<int, string> condValue = {
    {EVi_VX6_COND_F1, "F1 "},
    {EVi_VX6_COND_F2, "F2 "},
    {EVi_VX6_COND_F3, "F3 "},
    {EVi_VX6_COND_NOT_F1, "F1 "},
    {EVi_VX6_COND_NOT_F2, "F2 "},
    {EVi_VX6_COND_NOT_F3, "F3 "},
    {EVi_VX6_COND_NZC1, "NZC1 "},
    {EVi_VX6_COND_NZC2, "NZC2 "},
    {EVi_VX6_COND_NZC3, "NZC3 "},
    {EVi_VX6_COND_NZC4, "NZC4 "},
    {EVi_VX6_COND_PASS, "PASS "},
    {EVi_VX6_COND_FAIL, "FAIL "},
    {EVi_VX6_COND_SEQF, "SEQF "},
    {EVi_VX6_COND_GF, "GF "}
};

static map<int, string> type2String = {
    {EVi_VX6_DC1, "DC1, "},
    {EVi_VX6_DC2, "DC2, "},
    {EVi_VX6_DC3, "DC3, "},
    {EVi_VX6_DC4, "DC4, "},
    {EVi_VX6_FAIL_ENABLED, "FAIL_ON, "},
    {EVi_VX6_FAIL_DISABLED, "FAIL_OFF, "},
    {EVi_VX6_TEST_COUNT_ENABLE, "TC_ON, "},
    {EVi_VX6_TEST_COUNT_DISABLE, "TC_OFF, "},
    {EVi_VX6_FLAG, "FLAG:" },
};

static map<int, string> type2FlagValue = {
    {EVi_VX6_FLAG_F1 << 1, "Set F1, "},
    {EVi_VX6_FLAG_F2 << 1, "Set F2, "},
    {EVi_VX6_FLAG_F3 << 1, "Set F3, "},
    {EVi_VX6_FLAG_CONT << 1, "Set CONT, "},
    {EVi_VX6_FLAG_SEQF << 1, "Set SEQF, "},
    {EVi_VX6_FLAG_GF << 1, "Set GF, "},
    {EVi_VX6_FLAG_F1, "Reset F1, "},
    {EVi_VX6_FLAG_F2, "Reset F2, "},
    {EVi_VX6_FLAG_F3, "Reset F3, "},
    {EVi_VX6_FLAG_CONT, "Reset CONT, "},
    {EVi_VX6_FLAG_SEQF, "Reset SEQF, "},
    {EVi_VX6_FLAG_GF, "Reset GF, "},
};

static map<int, string> type3String = {
    {EVi_VX6_SELECT, "SELECT "},
    {EVi_VX6_LDA, "LDA "},
};

static map<int, string> type4String = {
    {EVi_VX6_EVTRIG, "EVTRIG,"},
    {EVi_VX6_EVINIT, "EVINIT,"},
    {EVi_VX6_START, "START,"},
    {EVi_VX6_NEXT, "NEXT,"},
    {EVi_VX6_HOLD, "HOLD,"},
    {EVi_VX6_SWCCPM, "SWCCPM,"},
    {EVi_VX6_SWCDPM, "SWCDPM,"},
};
string XSPatternMicroInstrData::
GetInstStr() const
{
    ostringstream retstr;
    if (instr != 0) {
	unsigned32 type1 = (instr & EVi_VX6_CPM_TYPE1_MASK);
        auto type1StringIter = type1String.find(type1);
        if (type1StringIter != type1String.end())
            retstr << type1StringIter->second;

        switch (type1)
        {
        case EVi_VX6_CPM_COND:
            {
                auto condValueIter = condValue.find(value);
                if (condValueIter != condValue.end())
                    retstr << condValueIter->second;
            }
	    break;
	case EVi_VX6_CPM_JSR:
	case EVi_VX6_CPM_CJSR:
	case EVi_VX6_CPM_JMP:
	case EVi_VX6_CPM_CJMP:
            retstr << (labelname.c_str()) ? labelname.c_str() :"NoLabel";
            retstr << "(" << ((labeloffset==-1)? 0 : labeloffset) << ") ";
            break;
	case EVi_VX6_RPT:
	case EVi_VX6_CPM_LC1:
	case EVi_VX6_CPM_LC2:
	case EVi_VX6_CPM_LC3:
	case EVi_VX6_CPM_LC4: retstr << value << ", "; 
            break;
	}
    }

    unsigned int type2 = (instr & EVi_VX6_CPM_TYPE2_MASK);
    if (type2) {
        for (auto type2StringIter = type2String.begin(); type2StringIter != type2String.end(); type2StringIter++)
        {
            if (type2 & type2StringIter->first)
            {
                retstr << type2StringIter->second;
                if (type2StringIter->first == EVi_VX6_FLAG)
                    for (auto flagIter = type2FlagValue.begin(); flagIter != type2FlagValue.end(); flagIter++)
                        if (value & flagIter->first)
                            retstr << flagIter->second;
            }

        }
    }
   
    if (instr3 != 0) {
        for (auto iter = type3String.begin(); iter != type3String.end(); iter++)
             if (instr3 & iter->first)
             {
                 retstr << iter->second;
                 if (iter->first == EVi_VX6_SELECT) retstr << value << ", ";
                 if (iter->first == EVi_VX6_LDA)    retstr << labelname << ", ";
             }
    }

    if (instr4 != 0) {
        for (auto iter = type4String.begin(); iter != type4String.end(); iter++)
             if (instr4 & iter->first)
                 retstr << iter->second;
    }
    return retstr.str();
}

	
void  XSPatternMicroInstrData::
DebugDump(FILE* file, int indent) const
{
    if (instr != 0) 
        fprintf(file, "%sType1 Inst = %s", EV_NS(ev_Indent(indent+1)), GetInstStr().c_str());
}
    
//-----------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------



