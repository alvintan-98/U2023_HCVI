////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Frank D. Nguyen 
// Module:  MP_WFCompilerTest.cpp
//
// History: Date      Name      Comments
//          --------  ----      -------------------------------------------------
//          20130925    FN      Initial creation     
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>

#include <unit_test/LtxSutMacros.h>
#include <UTL_ModelInterface.h>
#include "MP_WFCompiler.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "phx_digital/phx_event_folder_manager.h"
#include "utl_PinML.h"
#include "dev/UTLDigitalSupport.h"
#include "MP_ResourceAllocator.h"

using namespace LTXC;
using namespace LTXC::MP;
using namespace LTXC::PHX_MP1::SEG1::PAT;


// ***************************************************************************** 
// MP_WFCompilerTest.ut
// This unit test is designed to verify aspects of the MP_WFCompiler independent of the rest of the software structure. This is accomplished by
// calling the MP_WFCompiler::ProcessEvent method in the same manner that the generic software does in normal usage.
//
// The test environment is done with 64 DUT pins:
// ***************************************************************************** 

const char *SetupNames[] = {
    "PSetup_A_IOSMapMin",         // 0
};

std::set<std::string> WFCNames;

static bool CheckIOSEntry(unsigned int wfc_id, const char *fname_X, const char *fname_Y, string& failReason) 
{
    failReason.clear();
    UTLWFCompilerSupport wfc1(wfc_id);

    if (! wfc1.Valid() ) {
        failReason = "Invalid WFC Id";
        return false;
    }
                
    MP::NSResourceAllocator *RA = MP::RsrcAllocManager::Instance()->GetResourceAllocator(wfc1.GetPatternNameSpace().GetID());

    if ( (RA==NULL) || (RA->GetNumSlices()!=1) ) {
        failReason = "No of Slices <> 1 ";
        return false;
    }

    // read expected value for 2 slots
    // the gold file contains Direction Ids for each vector, 
    // storing this into set will eliminate duplicates and the result will be sorted
    bool status = true;
    ifstream xFile (fname_X);
    ifstream yFile (fname_Y);
    string tempStr;
    std::set<std::string> exp_result_X;
    std::set<std::string> exp_result_Y;

    if (xFile.is_open() and yFile.is_open())
    {
        while (xFile.good())
        {
            getline(xFile, tempStr);
            if (tempStr.size() <=0) {
                break;
            }
            exp_result_X.insert(tempStr);
            getline(yFile, tempStr);
            exp_result_Y.insert(tempStr);
            if (tempStr.size() <=0) {
                break;
            }
        }
    }

    UTLDigitalSliceIter sit = wfc1.GetDigitalSliceIter();
    for (sit.Begin(); !sit.End(); ++sit) {
        MP::NSResourceAllocatorSlice *RAS = RA->GetSlice(*sit);
        if ( RAS == NULL ||  (RAS->GetPins().Valid()) == false ) {
            failReason = "Invalid RAS Pins";
            status = false;                
            break;        
        }

        utl_IPinML iPins = UTL_GetInternalPinML(RAS->GetPins());

        const Core::Resource sliceRsrcs(iPins.GetFilteredTesterBusResource());
        for (Core::SegmentRsrcIter segItr(sliceRsrcs); !segItr.atEnd(); ++segItr) {
            // get slot id
            int slot = segItr.getSlotId();
            std::map<int, std::vector<unsigned int> > ios_data;
            RAS -> GetIOSHWInfo(wfc_id, slot, ios_data);
            std::set<std::string> setResult;
            for (auto it1 = ios_data.begin(); it1 != ios_data.end(); ++it1) {
                if (it1 -> second.size() == 3) {
                    stringstream ss;
                    ss << hex << setfill('0') << setw(8) << it1 -> second[2];
                    ss << hex << setfill('0') << setw(8) << it1 -> second[1];
                    ss << hex << setfill('0') << setw(8) << it1 -> second[0];

                    setResult.insert(ss.str());
                }
            } // for all entry


            // copy expected result based on slot number (for easy comparison)
            std::set<std::string> setExpResult;
            if (slot%2 == 1) {
                setExpResult.insert(exp_result_X.begin(), exp_result_X.end());
            }
            else {
                setExpResult.insert(exp_result_Y.begin(), exp_result_Y.end());
            }

            // check for number of Ids
            if (setResult.size() != setExpResult.size()) {
                failReason = "No. of Direction Ids in Result <> Expected Result";
                status = false;
                break;
            }

            // compare IOSMapEntries from RAS vs Expected
            int error_no = 0;
            std::set<std::string>::const_iterator iter(setResult.begin());
            std::set<std::string>::const_iterator iter_exp(setExpResult.begin());
            int num = 0;
            for (; iter != setResult.end(); ++iter, ++iter_exp)
            {                             
                if ((*iter) != (*iter_exp)) {
                    std::cout << "ErrorNo=" << error_no << ", slot=" << slot <<  ", RAS=" << (*iter) << ", ExpResult=" << (*iter_exp) << endl;
                    error_no++;
                    status = false;
                    failReason = "Direction Id(s) in Result <> Expected Result";
                    //break;
                }
            }
            if (!status) {
                break;
            }

        } // for all segments/slots 
        if (!status) {
            break;
        }
    } // for all slices

    xFile.close();
    yFile.close();

    return status;
}


TEST(WFC_IOSetMemoryTest_Min)
{
    cout << "-------------------------------" << endl;
    cout << "  WFC_IOSetMemoryTest - Min    " << endl;
    cout << "-------------------------------" << endl;

    WFCNames.insert("PSetup_A_IOSMapMin");
    UTL::PatternSetup pat_setup("PSetup_A_IOSMapMin");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_IOSMapMin");
    CHECK(patsetup != NULL);
    if (patsetup != NULL) {
        ((BaseSymbol *)patsetup) -> ExecPrep();

        unsigned int wfc_id = pat_setup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {     // check Error Message
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                // WFC events
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                char buff[1024];
                sprintf(buff, "%s.debug_dump", SetupNames[0]);
                FILE *fp = fopen(buff, "w");
		// 32_to_64_porting
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                fclose(fp);

                string failReason;
                CHECK(CheckIOSEntry(wfc_id, "Pat_A_IOSMapMin_X.gold", "Pat_A_IOSMapMin_Y.gold", failReason));
                if (failReason.size() != 0) {
                    cout << failReason << endl;
                };
            }
        }

    } // patsetup
}


TEST(WFC_IOSetMemoryTest_Max)
{
    cout << "-------------------------------" << endl;
    cout << "  WFC_IOSetMemoryTest - Max    " << endl;
    cout << "-------------------------------" << endl;

    WFCNames.insert("PSetup_A_IOSMapMax");
    UTL::PatternSetup pat_setup("PSetup_A_IOSMapMax");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_IOSMapMax");
    CHECK(patsetup != NULL);
    if (patsetup != NULL) {
        ((BaseSymbol *)patsetup) -> ExecPrep();

        unsigned int wfc_id = pat_setup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                // WFC events
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                char buff[1024];
                sprintf(buff, "%s.debug_dump", "PSetup_A_IOSMapMax");
                FILE *fp = fopen(buff, "w");
		// 32_to_64_porting
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                fclose(fp);

                string failReason;
                CHECK(CheckIOSEntry(wfc_id, "Pat_A_IOSMapMax_X.gold", "Pat_A_IOSMapMax_Y.gold", failReason));
                if (failReason.size() != 0) {
                    cout << failReason << endl;
                };
            }
        }
    }
}

TEST(WFC_IOSetMemoryTest_Mid)
{
    cout << "-------------------------------" << endl;
    cout << "  WFC_IOSetMemoryTest - Mid    " << endl;
    cout << "-------------------------------" << endl;

    WFCNames.insert("PSetup_A_1_IOSMapMid");
    UTL::PatternSetup pat_setup("PSetup_A_1_IOSMapMid");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_1_IOSMapMid");
    CHECK(patsetup != NULL);
    if (patsetup != NULL) {
        ((BaseSymbol *)patsetup) -> ExecPrep();

        unsigned int wfc_id = pat_setup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                // WFC events
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                char buff[1024];
                sprintf(buff, "%s.debug_dump", "PSetup_A_1_IOSMapMid");
                FILE *fp = fopen(buff, "w");
		// 32_to_64_porting
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                fclose(fp);

                string failReason;
                CHECK(CheckIOSEntry(wfc_id, "Pat_A_1_IOSMapMid_X.gold", "Pat_A_1_IOSMapMid_Y.gold", failReason));
                if (failReason.size() != 0) {
                    cout << failReason << endl;
                };
            }
        }
    }

    WFCNames.insert("PSetup_A_2_IOSMapMid");
    UTL::PatternSetup pat_setup2("PSetup_A_2_IOSMapMid");
    CHECK(pat_setup2.Valid());
    EVO_PatSetup *patsetup2 = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_2_IOSMapMid");
    CHECK(patsetup2 != NULL);
    if (patsetup2 != NULL) {
        ((BaseSymbol *)patsetup2) -> ExecPrep();

        unsigned int wfc_id2 = pat_setup2.GetIdentifier();
        UTLWFCompilerSupport wfc2(wfc_id2);
        CHECK(wfc2.Valid() && (patsetup2 != NULL));
        if (wfc2.Valid()) {
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id2);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                // WFC events
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                char buff[1024];
                sprintf(buff, "%s.debug_dump", "PSetup_A_2_IOSMapMid");
                FILE *fp = fopen(buff, "w");
		// 32_to_64_porting
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                fclose(fp);

                string failReason;
                CHECK(CheckIOSEntry(wfc_id2, "Pat_A_2_IOSMapMid_X.gold", "Pat_A_2_IOSMapMid_Y.gold", failReason));
                if (failReason.size() != 0) {
                    cout << failReason << endl;
                };
            }
        }
    }

    WFCNames.insert("PSetup_A_3_IOSMapMid");
    UTL::PatternSetup pat_setup3("PSetup_A_3_IOSMapMid");
    CHECK(pat_setup3.Valid());
    EVO_PatSetup *patsetup3 = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_3_IOSMapMid");
    CHECK(patsetup3 != NULL);
    if (patsetup3 != NULL) {
        ((BaseSymbol *)patsetup3) -> ExecPrep();

        unsigned int wfc_id3 = pat_setup3.GetIdentifier();
        UTLWFCompilerSupport wfc3(wfc_id3);
        CHECK(wfc3.Valid() && (patsetup3 != NULL));
        if (wfc3.Valid()) {
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id3);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                // WFC events
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                char buff[1024];
                sprintf(buff, "%s.debug_dump", "PSetup_A_3_IOSMapMid");
                FILE *fp = fopen(buff, "w");
		// 32_to_64_porting
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                fclose(fp);

                string failReason;
                CHECK(CheckIOSEntry(wfc_id3, "Pat_A_3_IOSMapMid_X.gold", "Pat_A_3_IOSMapMid_Y.gold", failReason));
                if (failReason.size() != 0) {
                    cout << failReason << endl;
                };
            }
        }
    }

}

TEST(WFC_IOSetMemoryTest_Compress)
{
    cout << "------------------------------------" << endl;
    cout << "  WFC_IOSetMemoryTest - Compress    " << endl;
    cout << "------------------------------------" << endl;

    WFCNames.insert("PSetup_A_1_IOSMapCompress");
    UTL::PatternSetup pat_setup("PSetup_A_1_IOSMapCompress");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_1_IOSMapCompress");
    CHECK(patsetup != NULL);
    if (patsetup != NULL) {
        ((BaseSymbol *)patsetup) -> ExecPrep();

        unsigned int wfc_id = pat_setup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                // WFC events
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                char buff[1024];
                sprintf(buff, "%s.debug_dump", "PSetup_A_1_IOSMapCompress");
                FILE *fp = fopen(buff, "w");
		// 32_to_64_porting
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                fclose(fp);

                string failReason;
                CHECK(CheckIOSEntry(wfc_id, "Pat_A_1_IOSMapCompress_X.gold", "Pat_A_1_IOSMapCompress_Y.gold", failReason));
                if (failReason.size() != 0) {
                    cout << failReason << endl;
                };
            }
        }
    }

    WFCNames.insert("PSetup_A_2_IOSMapCompress");
    UTL::PatternSetup pat_setup2("PSetup_A_2_IOSMapCompress");
    CHECK(pat_setup2.Valid());
    EVO_PatSetup *patsetup2 = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_2_IOSMapCompress");
    CHECK(patsetup2 != NULL);
    if (patsetup2 != NULL) {
        ((BaseSymbol *)patsetup2) -> ExecPrep();

        unsigned int wfc_id2 = pat_setup2.GetIdentifier();
        UTLWFCompilerSupport wfc2(wfc_id2);
        CHECK(wfc2.Valid() && (patsetup2 != NULL));
        if (wfc2.Valid()) {
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id2);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                // WFC events
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                char buff[1024];
                sprintf(buff, "%s.debug_dump", "PSetup_A_2_IOSMapCompress");
                FILE *fp = fopen(buff, "w");
		// 32_to_64_porting
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                fclose(fp);

                string failReason;
                CHECK(CheckIOSEntry(wfc_id2, "Pat_A_2_IOSMapCompress_X.gold", "Pat_A_2_IOSMapCompress_Y.gold", failReason));
                if (failReason.size() != 0) {
                    cout << failReason << endl;
                };
            }
        }
    }

    WFCNames.insert("PSetup_A_3_IOSMapCompress");
    UTL::PatternSetup pat_setup3("PSetup_A_3_IOSMapCompress");
    CHECK(pat_setup3.Valid());
    EVO_PatSetup *patsetup3 = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_3_IOSMapCompress");
    CHECK(patsetup3 != NULL);
    if (patsetup3 != NULL) {
        ((BaseSymbol *)patsetup3) -> ExecPrep();

        unsigned int wfc_id3 = pat_setup3.GetIdentifier();
        UTLWFCompilerSupport wfc3(wfc_id3);
        CHECK(wfc3.Valid() && (patsetup3 != NULL));
        if (wfc3.Valid()) {
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id3);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                // WFC events
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                char buff[1024];
                sprintf(buff, "%s.debug_dump", "PSetup_A_3_IOSMapCompress");
                FILE *fp = fopen(buff, "w");
		// 32_to_64_porting
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                fclose(fp);

                string failReason;
                CHECK(CheckIOSEntry(wfc_id3, "Pat_A_3_IOSMapCompress_X.gold", "Pat_A_3_IOSMapCompress_Y.gold", failReason));
                if (failReason.size() != 0) {
                    cout << failReason << endl;
                };
            }
        }
    }
}

TEST(WFC_IOSetMemoryTest_OverLoad)
{
    cout << "----------------------------------" << endl;
    cout << "  WFC_IOSetMemoryTest - OverLoad  " << endl;
    cout << "----------------------------------" << endl;

    WFCNames.insert("PSetup_A_IOSMapMaxPlusOne");
    UTL::PatternSetup pat_setup("PSetup_A_IOSMapMaxPlusOne");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_IOSMapMaxPlusOne");
    CHECK(patsetup != NULL);
    if (patsetup != NULL) {
        ((BaseSymbol *)patsetup) -> ExecPrep();

        unsigned int wfc_id = pat_setup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                // WFC events
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == false);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                char buff[1024];
                sprintf(buff, "%s.debug_dump", "PSetup_A_IOSMapMaxPlusOne");
                FILE *fp = fopen(buff, "w");
		// 32_to_64_porting
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                fclose(fp);

            }
        }
    }
}

TEST(WFC_IOSetMemoryTest_MultiOverLoad)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_IOSetMemoryTest - MultiOverLoad  " << endl;
    cout << "---------------------------------------" << endl;

    WFCNames.insert("PSetup_A_1_IOSMapMultiOverLoad");
    UTL::PatternSetup pat_setup("PSetup_A_1_IOSMapMultiOverLoad");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_1_IOSMapMultiOverLoad");
    CHECK(patsetup != NULL);
    if (patsetup != NULL) {
        ((BaseSymbol *)patsetup) -> ExecPrep();

        unsigned int wfc_id = pat_setup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                // WFC events
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                char buff[1024];
                sprintf(buff, "%s.debug_dump", "PSetup_A_1_IOSMapMultiOverLoad");
                FILE *fp = fopen(buff, "w");
		// 32_to_64_porting
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                fclose(fp);

                string failReason;
                CHECK(CheckIOSEntry(wfc_id, "Pat_A_1_IOSMapMultiOverLoad_X.gold", "Pat_A_1_IOSMapMultiOverLoad_Y.gold", failReason));
                if (failReason.size() != 0) {
                    cout << failReason << endl;
                };
            }
        }
    }


    WFCNames.insert("PSetup_A_2_IOSMapMultiOverLoad");
    UTL::PatternSetup pat_setup2("PSetup_A_2_IOSMapMultiOverLoad");
    CHECK(pat_setup2.Valid());
    EVO_PatSetup *patsetup2 = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_2_IOSMapMultiOverLoad");
    CHECK(patsetup2 != NULL);
    if (patsetup2 != NULL) {
        ((BaseSymbol *)patsetup2) -> ExecPrep();

        unsigned int wfc_id2 = pat_setup2.GetIdentifier();
        UTLWFCompilerSupport wfc2(wfc_id2);
        CHECK(wfc2.Valid() && (patsetup2 != NULL));
        if (wfc2.Valid()) {
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id2);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                // WFC events
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                char buff[1024];
                sprintf(buff, "%s.debug_dump", "PSetup_A_2_IOSMapMultiOverLoad");
                FILE *fp = fopen(buff, "w");
		// 32_to_64_porting
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                fclose(fp);

                string failReason;
                CHECK(CheckIOSEntry(wfc_id2, "Pat_A_2_IOSMapMultiOverLoad_X.gold", "Pat_A_2_IOSMapMultiOverLoad_Y.gold", failReason));
                if (failReason.size() != 0) {
                    cout << failReason << endl;
                };
            }
        }
    }

    WFCNames.insert("PSetup_A_3_IOSMapMultiOverLoad");
    UTL::PatternSetup pat_setup3("PSetup_A_3_IOSMapMultiOverLoad");
    CHECK(pat_setup3.Valid());
    EVO_PatSetup *patsetup3 = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_3_IOSMapMultiOverLoad");
    CHECK(patsetup3 != NULL);
    if (patsetup3 != NULL) {
        ((BaseSymbol *)patsetup3) -> ExecPrep();

        unsigned int wfc_id3 = pat_setup3.GetIdentifier();
        UTLWFCompilerSupport wfc3(wfc_id3);
        CHECK(wfc3.Valid() && (patsetup3 != NULL));
        if (wfc3.Valid()) {
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id3);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                // WFC events
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == false);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                char buff[1024];
                sprintf(buff, "%s.debug_dump", "PSetup_A_3_IOSMapMultiOverLoad");
                FILE *fp = fopen(buff, "w");
		// 32_to_64_porting
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                fclose(fp);
            }
        }
    }
}

TEST(IOSetResolve)
{
    cout << "---------------------------------------" << endl;
    cout << "  IOSet Resolve                        " << endl;
    cout << "---------------------------------------" << endl;

    WFCNames.insert("PSetup_IOSet_Resolve");
    UTL::PatternSetup pat_setup("PSetup_IOSet_Resolve");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PSetup_IOSet_Resolve");
    CHECK(patsetup != NULL);
    if (patsetup != NULL) {
        ((BaseSymbol *)patsetup) -> ExecPrep();

        unsigned int wfc_id = pat_setup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {

                // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
                UTLPatternNamespaceSupport ns1 = wfc1.GetPatternNameSpace();
                if (ns1.Valid()) {
                    MP::NSResourceAllocator *RA = MP::RsrcAllocManager::Instance()->GetResourceAllocator(ns1.GetID());
                    if (RA != NULL) {
                        NSResourceAllocatorSlice *RA_Slice = RA->GetSlice(0);
                        if (RA_Slice != NULL) {

                            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
                            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                            
                            char buff[1024];
                            sprintf(buff, "%s.debug_dump", "PSetup_IOSet_Resolve");
                            FILE *fp = fopen(buff, "w");
			    // 32_to_64_porting
                            CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp)) == true);
                            fclose(fp);

                            EVM_PinModes *pin_modes = patsetup -> GetPinModesControl();
                            if (pin_modes != NULL) {
                                cout << "---------------------------------------" << endl;
                                cout << "  IOSet Resolve (Negative Tests)       " << endl;
                                cout << "---------------------------------------" << endl;
                                pin_modes -> SetRowCell(0, EV_PM_DRIVE, "Drv:Pattern");
                                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == false);

                                pin_modes -> SetRowCell(0, EV_PM_DRIVE, "Drv:DriveOff");	// Restore
                                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
                                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
                                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);

                                pin_modes -> SetRowCell(0, EV_PM_DRIVE, "Drv:Pattern");
                            }

			    // excersize the incremental RA_IOSet support
			    Pattern pat_ioset_resolve = "Pat_IOSet_Resolve";
			    CHECK (pat_ioset_resolve.Valid());
			    StringS alias_data ("00000000000000000000000000000000000000000000000000000000000000000000000000000000LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL");
			    for (int ii=0; ii<pat_ioset_resolve.GetNumberOfVectors(); ++ii)
				pat_ioset_resolve.SetAliasData(ii, alias_data);
			    alias_data ="00000000000000000000000000000000000000000000000000000000000000000000000000000000LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLXLLLLLLL";
			    pat_ioset_resolve.SetAliasData(1, alias_data);
			    alias_data ="00000000000000000000000000000000000000000000000000000000000000000000000000000000LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLXLLLLLLLLLLLLLLL";
			    pat_ioset_resolve.SetAliasData(2, alias_data);
			    ((BaseSymbol *)patsetup) -> ExecPrep();
			    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
			    CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
			    CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
			    alias_data ="00000000000000000000000000000000000000000000000000000000000000000000000000000000LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL";
			    for (int ii=0; ii<pat_ioset_resolve.GetNumberOfVectors(); ++ii)
				pat_ioset_resolve.SetAliasData(ii, alias_data);
			    ((BaseSymbol *)patsetup) -> ExecPrep();
			    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true); 
			    CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
			    CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                        }
                    }
                }
            }
        }
    }
}

// The PeriodNegTest should pass with the 2 site Loadboard and fail with the
// 56 (default) Loadboard.

TEST(PeriodNegTest)
{
    cout << "---------------------------------------" << endl;
    cout << "  PeriodTest (Negative)                  " << endl;
    cout << "---------------------------------------" << endl;

	// Assuming we enter with AdapterBoard_MP_56_Sites set, this should issue error
    CHECK(RsrcAllocManager::GetOperationMode() == Mode800Mbit);
    {
        UnitTestSetupObjects setupObjects("PSetup_A_IOSMapMin", "Mask1066Timing");
        CHECK(setupObjects.Valid());

        UTL::PatternSetup setup1("PSetup_A_IOSMapMin");
        CHECK(setup1.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_IOSMapMin");
        CHECK(patsetup != NULL);
        if (patsetup != NULL) {
            ((BaseSymbol *)patsetup) -> Execute();                 // will ready generic WFCompiler - needed because this is an SUT
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            UTL_GateModelDriverCalls(false);
            setup_mcl.Execute();                // should cause timing callback to happen
            UTL_GateModelDriverCalls(true);
        }
        ev_RunTime.Zap(TRUE);
    }
    Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP_2_Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(LoadedSites.GetLargestSite() == SITE_2); // Expecting two sites for this test.
    }
//    CHECK(RsrcAllocManager::GetOperationMode() == Mode1066Mbit);		// re-enable this after we turn on 1066 bit mode
    {
        UnitTestSetupObjects setupObjects("PSetup_A_IOSMapMin", "Mask1066Timing");
        CHECK(setupObjects.Valid());

        UTL::PatternSetup setup1("PSetup_A_IOSMapMin");
        CHECK(setup1.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PSetup_A_IOSMapMin");
        CHECK(patsetup != NULL);
        if (patsetup != NULL) {
            ((BaseSymbol *)patsetup) -> Execute();                 // will ready generic WFCompiler - needed because this is an SUT
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            UTL_GateModelDriverCalls(false);
            setup_mcl.Execute();                // should cause timing callback to happen
            UTL_GateModelDriverCalls(true);
        }
        ev_RunTime.Zap(TRUE);
    }
}

// ***************************************************************************** 
// This test needs to the be the last test. If adding a new PatternSetup to
// this suite, please add it above this test.

TEST(DestructorTest)
{
    cout << "---------------------------------------" << endl;
    cout << "  DestructorTest                       " << endl;
    cout << "---------------------------------------" << endl;

    MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
    for (std::set<std::string>::iterator psItr = WFCNames.begin(); psItr != WFCNames.end(); ++psItr) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol((*psItr).c_str());
        CHECK(patsetup != NULL);
        if (patsetup != NULL) {
            unsigned int wfc_id = patsetup -> GetDigitalId();
            MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id, false);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                delete wfc;
                CHECK(WCM -> GetWFCompiler(wfc_id, false) == NULL);
            }
        }
    }
    MP::RsrcAllocManager *RAM = MP::RsrcAllocManager::Instance();
    CHECK(RAM != NULL);
    int num_ra = RAM -> GetNumResourceAllocators();
    CHECK(num_ra > 0);
    for (int ii = 0; ii < num_ra; ii++)
        CHECK(RAM -> GetResourceAllocator(ii, false) == NULL);
}


static int FindMPHardwareType()
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    int num_hwt = RM -> GetHardwareTypeNum();
    for (int ii = 0; ii < num_hwt; ii++) {
         const char *hwt_name = RM -> GetHardwareTypeName(ii);
         if ((hwt_name != NULL) && (strcmp(hwt_name, "MP1") == 0))
             return ii;
    }
    return -1;
}

void mp_LoadTT()
{
    MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
    int mp_hwt = FindMPHardwareType();
    if (mp_hwt >= 0) {
        double start = ev_GetTime();
        WCM -> Config(mp_hwt);
        double stop = ev_GetTime();
        fprintf(stdout, "MP Config & TranslationTable generation took %fs\n", stop - start);
    }
} 

// ***************************************************************************** 

bool SetupForTests()
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    {
        SharedMemory::lock shmLock;
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP_56_Sites", EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);

        for (int ii = 0; ii < (sizeof(SetupNames) / sizeof(SetupNames[0])); ii++) {
            EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii], EV_PAT_SETUP);
            if (setup != NULL)
                setup -> ClearPatterns();               // causes PatternTranslate to happen
        }
        mp_LoadTT();                                    // Load MP Translation Tables
        // Setup default event folder for Msync
        PhxEventFolderMgr::Instance()->CreateSysEvtFolder(-1);
        PhxEventFolderMgr::Instance()->RegisterSysEvtFolder(-1);
        SetUnitTestCheckAdvisory(true);
    }

    return true;
}

bool PresetupPattern()
{
    CompilePatterns("MP_WFCompilerTest2.una", "MP", "-subr");
    EVM_PinModes::InitializeEnum();
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("MP_WFCompilerTest2.una", PresetupPattern, SetupForTests);




