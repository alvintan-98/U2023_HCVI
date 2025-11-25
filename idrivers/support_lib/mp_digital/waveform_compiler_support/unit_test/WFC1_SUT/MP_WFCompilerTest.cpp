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
#include "MP_ResourceAllocator.h"
#include "port_support/PortRsrcIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "phx_digital/phx_event_folder_manager.h"
#include "utl_PinML.h"
#include "dev/UTLDigitalSupport.h"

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
    "PatternSetup_A_SE",          // 0
    "PatternSetup_B_SE",          // 1
    "PatternSetup_A_Diff",        // 2
    "PatternSetup_B_Diff",        // 3
    "PatternSetup_C_SE",          // 4
    "PatternSetup_MTD",           // 5
    "PatternSetup_WFC_NegTest1",  // 6
    "PatternSetup_A_NegPinModes",  // 7
    "PatternSetup_A_IOSMapMin",    // 8
    "PatternSetup_A_IOSMapMax",    // 9
    "PatternSetup_A_1_IOSMapMid",    // 10
    "PatternSetup_A_2_IOSMapMid",    // 11
    "PatternSetup_A_3_IOSMapMid",    // 12
    "PatternSetup_A_1_IOSMapCompress",   // 13
    "PatternSetup_A_2_IOSMapCompress",   // 14
    "PatternSetup_A_3_IOSMapCompress",   // 15
    "PatternSetup_A_IOSMapMaxPlusOne",   // 16
    "PatternSetup_WFC_NegTest2",  // 17
    "PatternSetup_STDXORMapA",  // 18
    "PatternSetup_STDXORMapB",  // 19
};

// global structures for all WFCompilers
std::set<std::string> WFCNames;

// ***************************************************************************** 
// These methods will load the MP TranslationTables.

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


// supported modes
enum DiffMode    { SingleEnded, InputDiff, OutputDiff, BidirectDiff };
enum DriveMode   { DriveOn, DrivePattern, DriveLow, DriveHigh, DriveOff };
enum CompareMode { ComparePattern, CompareMask, CompareSSync };
enum LoadMode    { LoadOff, LoadVtt };

static bool CheckLowSpeed(const PinML &pins, DiffMode diff, DriveMode drv, CompareMode cmp, LoadMode term)
{

    bool ls_status(true);

    if (pins.Valid()) {
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        ipins.SetFilter(utl_HWAttr(MP::WFCompilerManager::Instance()->GetHWType()));
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        unsigned int pe_da_path_ctl(0), pe_en_path_ctl(0), pe_cmp_path_ctl(0), pe_pwr_dn3(0), pin_state(0); 
        for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
            bool status = true;
            reg.setResource((*it1).GetTesterBusResourceItem());
            pe_da_path_ctl    = reg.read(PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL);
            pe_en_path_ctl    = reg.read(PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL);
            pe_cmp_path_ctl   = reg.read(PHX_MP1::SEG1::PAT::PE_CH_CMP_PATH_CTL);
            pe_pwr_dn3        = reg.read(PHX_MP1::SEG1::PAT::PE_CH_PWR_DN3);
            pin_state         = reg.read(PHX_MP1::SEG1::PAT::PIN_STATE);

            // check differential mode
            switch (diff) {
                case SingleEnded:
                    status &= ((pe_da_path_ctl   &  PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC) == 0x0);
                    status &= ((pe_cmp_path_ctl  &  PHX_MP1::SEG1::PAT::PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC) == 0x0);
                    status &= ((pe_pwr_dn3       &  PHX_MP1::SEG1::PAT::PE_CH_PWR_DN3_DIFF_COMP_ON)       == 0x0);
                    break;
                case InputDiff:
                    status &= ((pe_da_path_ctl   &  PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC) == (0x1 << PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET));
                    status &= ((pe_da_path_ctl   &  PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_1_2_POL)        == PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_1_2_POL);
                    status &= ((pe_cmp_path_ctl  &  PHX_MP1::SEG1::PAT::PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC) == 0x0);
                    status &= ((pe_pwr_dn3       &  PHX_MP1::SEG1::PAT::PE_CH_PWR_DN3_DIFF_COMP_ON)       == 0x0);
                    break;
                case OutputDiff:
                    status &= ((pe_da_path_ctl   &  PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC) == 0x0);
                    status &= ((pe_cmp_path_ctl  &  PHX_MP1::SEG1::PAT::PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC) == PHX_MP1::SEG1::PAT::PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC);
                    status &= ((pe_pwr_dn3       &  PHX_MP1::SEG1::PAT::PE_CH_PWR_DN3_DIFF_COMP_ON)       == PHX_MP1::SEG1::PAT::PE_CH_PWR_DN3_DIFF_COMP_ON);
                    break;
                case BidirectDiff:
                    status &= ((pe_da_path_ctl   &  PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC) == (0x1 << PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET));
                    status &= ((pe_cmp_path_ctl  &  PHX_MP1::SEG1::PAT::PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC) == PHX_MP1::SEG1::PAT::PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC);
                    status &= ((pe_pwr_dn3       &  PHX_MP1::SEG1::PAT::PE_CH_PWR_DN3_DIFF_COMP_ON)       == PHX_MP1::SEG1::PAT::PE_CH_PWR_DN3_DIFF_COMP_ON);
                    break;
                default:
                    std::cout << "CheckLowSpeed 'Differential' failed on pin " << UTL_GetPinName((*it1).GetPgid())
                              << " - Supported modes are: None, Input, Output, and Bidirect" << std::endl;
                    ls_status &= false;
                    break;
            }
            if (status == false) {
                std::cout << "CheckLowSpeed 'Differential' failed on pin " << UTL_GetPinName((*it1).GetPgid()) << std::hex
                          << " PE_CH_DA_PATH_CTL = 0x" << pe_da_path_ctl
                          << " PE_CH_CMP_PATH_CTL = 0x" << pe_cmp_path_ctl
                          << " PE_CH_PWR_DN3 = 0x" << pe_pwr_dn3
                          << std::dec << std::endl;
                ls_status &= false;
                status = true;
            }
//             else {
//                 std::cout << "CheckLowSpeed 'Differential' passed on pin " << UTL_GetPinName((*it1).GetPgid()) << std::hex 
//                           << " PE_CH_DA_PATH_CTL  = 0x" << pe_da_path_ctl
//                           << " PE_CH_CMP_PATH_CTL = 0x" << pe_cmp_path_ctl
//                           << " PE_CH_PWR_DN3      = 0x" << pe_pwr_dn3
//                           << std::dec << std::endl;
//             }

            // check drive mode
            switch (drv) {
                case DrivePattern:
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA)   == PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN)   == PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_SYNC_EN)  == PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_SYNC_EN);
                    break;
                case DriveOn:
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA)   == PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN)   == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN) == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN)  == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SP_EN)        == PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SP_EN);
                    break;
                case DriveHigh:
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA)   == 0x0);
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_ASYNC_DA) == 0x0);
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_DIAG_D)   == 0x0);
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SP_D)         == PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SP_D);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN)   == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN) == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN)  == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SP_EN)        == PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SP_EN);
                    break;
                case DriveLow:
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA)   == 0x0);
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_ASYNC_DA) == 0x0);
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_DIAG_D)   == 0x0);
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SP_D)         == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN)   == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN) == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN)  == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SP_EN)        == PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SP_EN);
                    break;
                case DriveOff:
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA)   == PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN)   == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN) == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN)  == 0x0);
                    status &= ((pe_en_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_EN_PATH_CTL_SP_EN)        == 0x0);
                    break;
                default:
                    std::cout << "CheckLowSpeed 'Drive' failed on pin " << UTL_GetPinName((*it1).GetPgid())
                              << " - Supported modes are: On, Pattern, High, Low, and Off" << std::endl;
                    ls_status &= false;
                    break;                
            }
            if (status == false) {
                std::cout << "CheckLowSpeed 'Drive' failed on pin " << UTL_GetPinName((*it1).GetPgid()) << std::hex
                          << " PE_CH_DA_PATH_CTL = 0x" << pe_da_path_ctl
                          << " PE_CH_EN_PATH_CTL = 0x" << pe_en_path_ctl
                          << std::dec << std::endl;
                ls_status &= false;
                status = true;
            }
//             else {
//                 std::cout << "CheckLowSpeed 'Drive' passed on pin " << UTL_GetPinName((*it1).GetPgid()) << std::hex 
//                           << " PE_CH_DA_PATH_CTL = 0x" << pe_da_path_ctl
//                           << " PE_CH_EN_PATH_CTL = 0x" << pe_en_path_ctl
//                           << std::dec << std::endl;
//             }

            // check compare mode
            switch (cmp) {
                case CompareMask:
                    status &= ((pin_state & PHX_MP1::SEG1::PAT::PIN_STATE_CMP_EN) == 0x0);
                    break;
                case ComparePattern:
                case CompareSSync:
                    status &= ((pin_state & PHX_MP1::SEG1::PAT::PIN_STATE_CMP_EN) == PHX_MP1::SEG1::PAT::PIN_STATE_CMP_EN);
                    break;                
            }
            if (status == false) {
                std::cout << "CheckLowSpeed 'Compare' failed on pin " << UTL_GetPinName((*it1).GetPgid()) << std::hex
                          << " PIN_STATE = 0x" << pin_state
                          << std::dec << std::endl;
                ls_status &= false;
                status = true;
            }
//             else {
//                 std::cout << "CheckLowSpeed 'Compare' passed on pin " << UTL_GetPinName((*it1).GetPgid()) << std::hex
//                           << " PIN_STATE = 0x" << pin_state
//                           << " PE_CH_CMP_PATH_CTL = 0x" << pe_cmp_path_ctl
//                           << std::dec << std::endl;
//             }

            // check termination mode
            switch (term) {
                case LoadVtt:
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_HIZ_MD) == PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_HIZ_MD);
                    break;
                case LoadOff:
                    break;
                    status &= ((pe_da_path_ctl & PHX_MP1::SEG1::PAT::PE_CH_DA_PATH_CTL_HIZ_MD) == 0x0);
                default:
                    std::cout << "CheckLowSpeed 'Termination' failed on pin " << UTL_GetPinName((*it1).GetPgid())
                              << " - Supported modes are: Vtt, and Off" << std::endl;
                    ls_status &= false;
                    break;                            }
                if (status == false) {
                    std::cout << "CheckLowSpeed 'Termination' failed on pin " << UTL_GetPinName((*it1).GetPgid()) << std::hex
                              << " PE_CH_DA_PATH_CTL = 0x" << pe_da_path_ctl
                        //                          << " PE_CH_EN_PATH_CTL = 0x" << pe_en_path_ctl
                              << std::dec << std::endl;
                    ls_status &= false;
                    status = true;
            }
//             else {
//                 std::cout << "CheckLowSpeed 'Termination' passed on pin " << UTL_GetPinName((*it1).GetPgid()) << std::hex 
//                           << " PE_CH_DA_PATH_CTL = 0x" << pe_da_path_ctl
//                           << " PE_CH_EN_PATH_CTL = 0x" << pe_en_path_ctl
//                           << std::dec << std::endl;
//             }
        }
    }
    return ls_status;
}

static bool CheckPEAlignment(const PinML &pins, std::map<int, std::vector<unsigned int> > &perSlotAlignments) {
    bool status (true);

    if (pins.Valid()) {
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        ipins.SetFilter(utl_HWAttr(MP::WFCompilerManager::Instance()->GetHWType()));
        const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        std::vector<unsigned int> pe_align_csr(7, 0x4); // 7 PEs
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            std::vector<unsigned int> expected_clks = perSlotAlignments[segItr->getSlotId()];
            for (PortRsrcIter portItr(*segItr); !portItr.atEnd(); ++portItr) {
                int pIdx = portItr.getInstrRelativeId();
                reg.setResource(*portItr);
                pe_align_csr[pIdx] = reg.read(PHX_MP1::SEG1::PAT::PE_ALIGN_CSR);
                if ((pe_align_csr[pIdx] & 0xFC) != expected_clks[pIdx]) {
                    //std::cout << "Failed:  PE_ALIGN_CSR for PE module #" << pIdx << " expected " << expected_clks[pIdx] << " read " << pe_align_csr[pIdx] << std::endl;
                    status = false;
                }
                else {
                    //std::cout << "Passed:  PE_ALIGN_CSR for PE module #" << pIdx << " expected " << expected_clks[pIdx] << " read " << pe_align_csr[pIdx] << std::endl;
                }
                ++pIdx;
            }
        } // segItr
    } // valid pins

    return status;
}

// ***************************************************************************** 
// Overall Period value check

static long double MP_PeriodMin = 7.5e-9L / 8.0L;
static long double MP_PeriodMax = 15.0e-9L / 8.0L;

static bool CheckOverallPeriod(const FloatM &per, const UTL::PinML &pins)
{
    bool ret = true;
    long double MCRatio = UTLTestProgSupport::GetActivePeriodRatio();
    long double pmin = MP_PeriodMin * MCRatio;
    long double pmax = MP_PeriodMax * MCRatio;
    if (per.GetDataConfig() == SV_SCALAR_S) {
        double per_value = per.GetScalarValue();
        if ((per_value < (pmin - 1e-15)) || (per_value > (pmax + 1e-15))) {             // provide for rounding errors
            fprintf(stdout, "Error: Overall Period value %fns - Min %Lfns, Max %Lfns\n", per_value * 1.0e9, pmin * 1.0e9L, pmax * 1.0e9L);
            ret = false;
        }
    }
    else {                                      // Multisite value
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            SITE site = *s1;
            double per_value = per[site];
            if ((per_value < pmin) || (per_value > pmax)) {
                fprintf(stdout, "Error: Site %d, Overall Period value %fns - Min %Lfns, Max %Lfns\n", site, per_value * 1.0e9, pmin * 1.0e9L, pmax * 1.0e9L);
                ret = false;
            }
        }
    }
        // test the values in memory
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(utl_HWAttr(MP::WFCompilerManager::Instance() -> GetHWType()));
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        reg.write(DDS_INST, (1 << DDS_INST_RW_CTRL_OFFSET) | (6 << DDS_INST_INST_OFFSET));
        double per_value = per[(*it1).GetSite()];
        unsigned int ddsL = reg.read(DDS_DATA_L);
        unsigned int ddsU = reg.read(DDS_DATA_U);
        int64_t FTW = (int64_t(ddsU & 0xFFFF) << 32) | ddsL;
        long double hw_per = ((2.0L * 80.0e-9L * MCRatio * FTW) / (1LL << 48)) / 8.0L;
        if ((hw_per < (per_value - 1e-15)) || (hw_per > (per_value + 1e-15))) {
            fprintf(stdout, "Error: Instance %d, Period value in DDS = %20.16Lfns, Expect %20.16fns.\n", (*it1).GetInstance(), hw_per * 1.0e9L, per_value * 1.0e9);
            ret = false;
        }
    }
    return ret;
}

static bool decimation_ratio_valid(int ratio)
{
    switch(ratio) {
        case 1:
        case 2:
        case 4:
        case 8:
        case 16:
        case 32:
        case 64:
        case 128:
            return true;
        default:
            break;
    }
    return false;
}

static bool CheckPeriod(const FloatM &per, const FloatM &overall_per, const UTL::PinML &pins)
{
    bool ret = true;
    if ((per.GetDataConfig() == SV_SCALAR_S) && (overall_per.GetDataConfig() == SV_SCALAR_S)) {
        double per_value = per.GetScalarValue();
        double overall_per_value = overall_per.GetScalarValue();
        double rem = fmod(per_value, overall_per_value);
        if ((rem < -1.0e-15) || (rem > 1.0e-15)) {
            fprintf(stdout, "Error: Period %fns - Overall Period %fns. Must be exact integer ratio to each other.\n", per_value * 1.0e9, overall_per_value * 1.0e9);
            ret = false;
        }
        int ratio = static_cast<int>((per_value + (overall_per_value / 2.0)) / overall_per_value);
// fprintf(stdout, "    overall_per %20.16fns, per %20.16fns, decimation %d\n", overall_per_value * 1.0e9, per_value * 1.0e9, ratio);
        if (decimation_ratio_valid(ratio) == false) {
            fprintf(stdout, "Error: Period %fns - Overall Period %fns. Ratio %d. Must be one of 1, 2, 4, 8, 16, 32, 64, 128.\n", per_value * 1.0e9, overall_per_value * 1.0e9, ratio);
            ret = false;
        }
    }
    else {
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            SITE site = *s1;
            double per_value = per[site];
            double overall_per_value = overall_per[site];
            double rem = fmod(per_value, overall_per_value);
            if ((rem < -1.0e-15) || (rem > 1.0e-15)) {
                fprintf(stdout, "Error: Site %d, Period %fns - Overall Period %fns. Must be exact integer ratio to each other.\n", site, per_value * 1.0e9, overall_per_value * 1.0e9);
                ret = false;
            }
            int ratio = static_cast<int>((per_value + (overall_per_value / 2.0)) / overall_per_value);
            if (decimation_ratio_valid(ratio) == false) {
                fprintf(stdout, "Error: Site %d, Period %fns - Overall Period %fns. Ratio %d. Must be one of 1, 2, 4, 8, 16, 32, 64, 128.\n", site, per_value * 1.0e9, overall_per_value * 1.0e9, ratio);
                ret = false;
            }
        }
    }
        // test the values in memory
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    long double MCRatio = UTLTestProgSupport::GetActivePeriodRatio();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(utl_HWAttr(MP::WFCompilerManager::Instance() -> GetHWType()));
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        reg.write(DDS_INST, (1 << DDS_INST_RW_CTRL_OFFSET) | (6 << DDS_INST_INST_OFFSET));
        double per_value = per[(*it1).GetSite()];
        unsigned int ddsL = reg.read(DDS_DATA_L);
        unsigned int ddsU = reg.read(DDS_DATA_U);
        int64_t FTW = (int64_t(ddsU & 0xFFFF) << 32) | ddsL;
        long double hw_per = ((2.0L * 80.0e-9L * MCRatio * FTW) / (1LL << 48)) / 8.0L;
        unsigned int dec_value = reg.read(REPDEC_RATE);
        long double rper = hw_per * dec_value;
        if ((rper < (per_value - 1e-15)) || (rper > (per_value + 1e-15))) {
            fprintf(stdout, "Error: Instance %d, Period value in HW %20.16Lfns (%20.16Lfns * %d), Expect %20.16fns.\n", (*it1).GetInstance(), rper * 1.0e9L, hw_per * 1.0e9L, dec_value, per_value * 1.0e9);
            ret = false;
        }
    }
    return ret;
}

static const int MAX_CHANNELS_PER_PORT = 12;

static bool CheckTiming(int pin, const PortUsageArray &port_usage)
{
    bool status = true;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
        const utl_PinSRec &pin_rec = UTL_GetPinRecFromPgid(pin, *site_iter);
        if (pin_rec.GetResource() >= 0) {
            int channel = pin_rec.GetBoardChannel();
            bool is_clock = (((channel % MAX_CHANNELS_PER_PORT) >> 0x1) == 0x5) ? true : false;
            int index = pin_rec.GetBoardSlot() * MP_NUM_PORTS_PER_BRD;
            index += (int)(pin_rec.GetBoardChannel() / MP_NUM_CH_PER_PORT);
            if ((index >= 0) && (index < port_usage.size()) && (port_usage[index] != NULL)) {
                int mp_index = port_usage[index] -> GetMasterPortIndex();
                for (int et = DRV_DATA; et < NUM_PORT_EXPR; et++) {
                    int local_id = port_usage[mp_index] -> GetLocalExprId(MP_ExprType(et));
                    if (local_id >= 0) {
                        Expression ee = UTLExpressionSupport::GetExpression(local_id);   
                        FloatM val = ee.GetFloatValue();
                        switch(et) {
                            case DRV_DATA: if (is_clock == false) {
                                    reg.setResource(pin_rec.GetTesterBusResourceItem());
                                    unsigned int expect = static_cast<unsigned int>(static_cast<int>((val[*site_iter] + RsrcAllocManager::GetHalfMarkerLSB()) * RsrcAllocManager::GetMarkerMulti())) & TX_T0_OFFSET_PE_VAL;
                                    unsigned int value = reg.read(TX_T0_OFFSET_PE);
                                    if (value != expect) {
                                        fprintf(stdout, "Slot %2d, channel %2d, TX_T0_OFFSET_PE  data: Read 0x%08X, Expect 0x%08X\n", pin_rec.GetBoardSlot(), channel, value, expect);
                                        status = false;
                                    }
                                }
                                break;
                            case DRV_CLOCK: if (is_clock == true) {
                                    reg.setResource(pin_rec.GetTesterBusResourceItem());
                                    unsigned int expect = static_cast<unsigned int>(static_cast<int>((val[*site_iter] + RsrcAllocManager::GetHalfMarkerLSB()) * RsrcAllocManager::GetMarkerMulti())) & TX_T0_OFFSET_PE_VAL;
                                    unsigned int value = reg.read(TX_T0_OFFSET_PE);
                                    if (value != expect) {
                                        fprintf(stdout, "Slot %2d, channel %2d, TX_T0_OFFSET_PEclock: Read 0x%08X, Expect 0x%08X\n", pin_rec.GetBoardSlot(), channel, value, expect);
                                        status = false;
                                    }
                                }
                                break;
                            case CMP_DATA_CLOCK: {
                                    reg.setResource(pin_rec.GetTesterBusResourceItem());
                                    unsigned int expect = static_cast<unsigned int>(static_cast<int>((val[*site_iter] + RsrcAllocManager::GetHalfMarkerLSB()) * RsrcAllocManager::GetMarkerMulti())) & RX_T0_OFFSET_PE_VAL;
                                    unsigned int value = reg.read(RX_T0_OFFSET_PE);
                                    if (value != expect) {
                                        fprintf(stdout, "Slot %2d, channel %2d, RX_T0_OFFSET_PE: Read 0x%08X, Expect 0x%08X\n", pin_rec.GetBoardSlot(), channel, value, expect);
                                        status = false;
                                    }
                                }
                                break;
                            case CMP_PHASE: {
                                    reg.setResource(pin_rec.GetTesterBusResourceItem());
                                    unsigned int expect = is_clock ? (val[*site_iter] == MP_PHASE_P180D) ? PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY : 0 : 0;
                                    unsigned int value = reg.read(PE_CH_CMP_PATH_CTL) & PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY;
                                    if (value != expect) {
                                        fprintf(stdout, "Slot %2d, channel %2d, PE_CH_CMP_PATH_CTL: Read 0x%08X, Expect 0x%08X\n", pin_rec.GetBoardSlot(), channel, value, expect);
                                        status = false;
                                    }
                                    expect = (val[*site_iter] == MP_PHASE_P180D) ? PE_ALIGN_CSR_UI_OS : 0;
                                    value = reg.read(PE_ALIGN_CSR) & PE_ALIGN_CSR_UI_OS;
                                    if (value != expect) {
                                        fprintf(stdout, "Slot %2d, channel %2d, PE_ALIGN_CSR: Read 0x%08X, Expect 0x%08X\n", pin_rec.GetBoardSlot(), channel, value, expect);
                                        status = false;
                                    }
                                    expect = is_clock ? (val[*site_iter] == MP_PHASE_P180D) ? PE_RX_PHASE_SHIFT_HALFUI : 0 : 0;
                                    value = reg.read(PE_RX_PHASE_SHIFT) & PE_RX_PHASE_SHIFT_HALFUI;
                                    if (value != expect) {
                                        fprintf(stdout, "Slot %2d, channel %2d, PE_RX_PHASE_SHIFT: Read 0x%08X, Expect 0x%08X\n", pin_rec.GetBoardSlot(), channel, value, expect);
                                        status = false;
                                    }
                                }
                                break;
                            default:
                                break;
                        }
                    }
                }
            }
            else
                status = false;
        }
    }
    return status;
}

static void mp_ClearTiming(const PinML &pins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(utl_HWAttr(MP::WFCompilerManager::Instance() -> GetHWType()));
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        reg.write(TX_T0_OFFSET_PE, 0);
        reg.write(RX_T0_OFFSET_PE, 0);
        reg.write(PE_CH_CMP_PATH_CTL, PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE);
        reg.write(PE_ALIGN_CSR, PE_ALIGN_CSR_UI_OS_WE);
        reg.write(PE_RX_PHASE_SHIFT, PE_RX_PHASE_SHIFT_HALFUI_WE);
    }
}

static bool CheckActivePins(const UTL::PinML &setup_pins, const UTL::PinML &pins, bool enabled)
{
    using namespace PHX_MP1::SEG1::PAT;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(utl_HWAttr(MP::WFCompilerManager::Instance() -> GetHWType()));
    bool status = true;
    int npins = pins.GetNumPins();
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
        for (int pi = 0; pi < npins; pi++) {
            const utl_PinSRec rec = ipins.GetPinRec(*si, pi);
            if (rec.GetResource() >= 0) {
                reg.setResource(rec.GetTesterBusResourceItem());
                unsigned int comp_expect = enabled ? ActiveSites.IsSiteEnabled(rec.GetSite()) ? PIN_STATE_CMP_EN : 0 : 0;
                unsigned int hold_expect = ActiveSites.IsSiteEnabled(rec.GetSite()) ? (setup_pins >= pins[rec.GetPinIndex()]) ? 0 : PE_CH_DA_PATH_CTL_HOLD_EN | PE_CH_DA_PATH_CTL_HOLD_DATA : PE_CH_DA_PATH_CTL_HOLD_EN | PE_CH_DA_PATH_CTL_HOLD_DATA;
                unsigned int comp_val = reg.read(PIN_STATE) & PIN_STATE_CMP_EN;
                unsigned int hold_val = reg.read(PE_CH_DA_PATH_CTL) & (PE_CH_DA_PATH_CTL_HOLD_EN | PE_CH_DA_PATH_CTL_HOLD_DATA);
                if (comp_val != comp_expect) {
                    status = false;
//                    cout << "Pin " << (dec) << pins[rec.GetPinIndex()] << ", Slot " << rec.GetBoardSlot() << ", Channel " << rec.GetBoardChannel() << ", Res " << rec.GetTesterBusResourceItem() 
//                         << (hex) << ": PIN_STATE = 0x" << comp_val << ", expect = 0x" << comp_expect << endl;
                    fprintf(stdout, "Pin %4s, Slot %d, Channel %3d: PIN_STATE = 0x%08X, expect 0x%08X\n", (const char *)pins[rec.GetPinIndex()].GetName(), rec.GetBoardSlot(), rec.GetBoardChannel(), comp_val, comp_expect);
                }
                if (hold_val != hold_expect) {
                    status = false;
                    fprintf(stdout, "Pin %4s, Slot %d, Channel %3d: PE_CH_DA_PATH_CTL = 0x%08X, expect 0x%08X\n", (const char *)pins[rec.GetPinIndex()].GetName(), rec.GetBoardSlot(), rec.GetBoardChannel(), hold_val, hold_expect);
//                    cout << "Pin " << (dec) << pins[rec.GetPinIndex()] << ", Slot " << rec.GetBoardSlot() << ", Channel " << rec.GetBoardChannel() << ", Res " << rec.GetTesterBusResourceItem() 
//                         << (hex) << ": PE_CH_DA_PATH_CTL = 0x" << hold_val << ", expect = 0x" << hold_expect << endl;
                }
            }
        }
    }
    return status;
}


// ***************************************************************************** 
// DIGTest0 test
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_A_SE
//      Namespace:              NamespaceA
//      Patterns:               Pat_A_SE_*.uno
//      WaveformTables:         WaveformTable0


TEST(DIGTest0)
{
    cout << "---------------------------------------" << endl;
    cout << "  DIGTest0                             " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("PatternSetup_A_SE", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_A_SE");
    UTL::PatternSetup setup1("PatternSetup_A_SE");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_SE");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        WFCompilerManager *WCM = WFCompilerManager::Instance();
        WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            // WFC events
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
            WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);             // needed to set ActiveWFCompiler

            // Check LowSpeed - PinConfig Row#0
            UTL::PinML out_pins("PG_A_SE_AllOuts");
            out_pins -= UTL::PinML("P5D0+P5D1");
            CHECK(CheckLowSpeed(out_pins,           (DiffMode)SingleEnded, (DriveMode)DriveOff, (CompareMode)CompareSSync, (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P5D0"), (DiffMode)OutputDiff , (DriveMode)DriveOff, (CompareMode)CompareSSync, (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P5D1"), (DiffMode)SingleEnded, (DriveMode)DriveOff, (CompareMode)CompareSSync, (LoadMode)LoadVtt));

            UTL_PROPERTY_MANAGER *PM = NULL;
            UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
            if (DM != NULL) {
                PM = DM -> GetPropertyManager("digital");
            }
            if (PM != NULL) {
                // Check via PM APIs
                //DigitalDiffModeM1D difMode(out_pins.GetNumPins(), DIGITAL_DIFF_INPUT);
                DigitalDrvModeM1D  drvMode(out_pins.GetNumPins(), DIGITAL_DRV_MODE_ON);
                DigitalCmpModeM1D  cmpMode(out_pins.GetNumPins(), DIGITAL_CMP_MODE_MASK);
                DigitalLoadModeM1D ldMode (out_pins.GetNumPins(), DIGITAL_LD_MODE_OFF);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, out_pins, difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  out_pins, drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  out_pins, cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, out_pins, ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_NONE);
                CHECK(drvMode == DIGITAL_DRV_MODE_OFF);
                CHECK(cmpMode == DIGITAL_CMP_MODE_PATTERN);
                CHECK(ldMode  == DIGITAL_LD_MODE_VTT);

                // Check subrow settings
                //difMode.Resize(1);
                drvMode.Resize(1);
                cmpMode.Resize(1);
                ldMode.Resize(1);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P5D0", difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  "P5D0", drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  "P5D0", cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, "P5D0", ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_NONE);
                CHECK(drvMode == DIGITAL_DRV_MODE_OFF);
                CHECK(cmpMode == DIGITAL_CMP_MODE_PATTERN);
                CHECK(ldMode  == DIGITAL_LD_MODE_VTT);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P5D1", difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  "P5D1", drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  "P5D1", cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, "P5D1", ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_OUTPUT);
                CHECK(drvMode == DIGITAL_DRV_MODE_OFF);
                CHECK(cmpMode == DIGITAL_CMP_MODE_PATTERN);
                CHECK(ldMode  == DIGITAL_LD_MODE_VTT);
            }

            // Check LowSpeed - PinConfig Row#1
            UTL::PinML in_pins("PG_A_SE_AllIns");
            in_pins -= UTL::PinML("P4CP+P4CN");
            CHECK(CheckLowSpeed(in_pins,            (DiffMode)SingleEnded, (DriveMode)DriveOn, (CompareMode)CompareMask, (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(UTL::PinML("P4CP"), (DiffMode)SingleEnded, (DriveMode)DriveOn, (CompareMode)CompareMask, (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(UTL::PinML("P4CN"), (DiffMode)InputDiff,   (DriveMode)DriveOn, (CompareMode)CompareMask, (LoadMode)LoadOff));

            if (PM != NULL) {
                // Check via PM APIs
                //DigitalDiffModeM1D difMode(in_pins.GetNumPins(), DIGITAL_DIFF_OUTPUT);
                DigitalDrvModeM1D  drvMode(in_pins.GetNumPins(), DIGITAL_DRV_MODE_OFF);
                DigitalCmpModeM1D  cmpMode(in_pins.GetNumPins(), DIGITAL_CMP_MODE_PATTERN);
                DigitalLoadModeM1D ldMode (in_pins.GetNumPins(), DIGITAL_LD_MODE_VTT);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, in_pins, difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  in_pins, drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  in_pins, cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, in_pins, ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_NONE);
                CHECK(drvMode == DIGITAL_DRV_MODE_ON);
                CHECK(cmpMode == DIGITAL_CMP_MODE_MASK);
                CHECK(ldMode  == DIGITAL_LD_MODE_OFF);

                // Check subrow settings
                //difMode.Resize(1);
                drvMode.Resize(1);
                cmpMode.Resize(1);
                ldMode.Resize(1);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P4CP", difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  "P4CP", drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  "P4CP", cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, "P4CP", ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_NONE);
                CHECK(drvMode == DIGITAL_DRV_MODE_ON);
                CHECK(cmpMode == DIGITAL_CMP_MODE_MASK);
                CHECK(ldMode  == DIGITAL_LD_MODE_OFF);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P4CN", difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  "P4CN", drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  "P4CN", cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, "P4CN", ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_INPUT);
                CHECK(drvMode == DIGITAL_DRV_MODE_ON);
                CHECK(cmpMode == DIGITAL_CMP_MODE_MASK);
                CHECK(ldMode  == DIGITAL_LD_MODE_OFF);
            }

            // Check LowSpeed - PinConfig Row#2
            UTL::PinML bid_pins("PG_A_SE_AllBids");
            bid_pins -= UTL::PinML("P0CP+P0CN+P1CP+P1CN+P2CP+P2CN+P3CP+P3CN+P5CP+P5CN+P6CP+P6CN");
            CHECK(CheckLowSpeed(bid_pins,                                    (DiffMode)SingleEnded, (DriveMode)DrivePattern, (CompareMode)CompareSSync, (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P0CP+P1CP+P2CP+P3CP+P5CP+P6CP"), (DiffMode)OutputDiff,  (DriveMode)DrivePattern, (CompareMode)CompareSSync, (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P0CN+P1CN+P2CN+P3CN+P5CN+P6CN"), (DiffMode)InputDiff,   (DriveMode)DrivePattern, (CompareMode)CompareSSync, (LoadMode)LoadVtt));

            if (PM != NULL) {
                // Check via PM APIs
                //DigitalDiffModeM1D difMode(bid_pins.GetNumPins(), DIGITAL_DIFF_INPUT);
                DigitalDrvModeM1D  drvMode(bid_pins.GetNumPins(), DIGITAL_DRV_MODE_OFF);
                DigitalCmpModeM1D  cmpMode(bid_pins.GetNumPins(), DIGITAL_CMP_MODE_MASK);
                DigitalLoadModeM1D ldMode (bid_pins.GetNumPins(), DIGITAL_LD_MODE_OFF);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, bid_pins, difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  bid_pins, drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  bid_pins, cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, bid_pins, ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_NONE);
                CHECK(drvMode == DIGITAL_DRV_MODE_PATTERN);
                CHECK(cmpMode == DIGITAL_CMP_MODE_PATTERN);
                CHECK(ldMode  == DIGITAL_LD_MODE_VTT);

                // Check subrow settings
                //difMode.Resize(6);
                drvMode.Resize(6);
                cmpMode.Resize(6);
                ldMode.Resize(6);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P0CP+P1CP+P2CP+P3CP+P5CP+P6CP", difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  "P0CP+P1CP+P2CP+P3CP+P5CP+P6CP", drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  "P0CP+P1CP+P2CP+P3CP+P5CP+P6CP", cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, "P0CP+P1CP+P2CP+P3CP+P5CP+P6CP", ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_NONE);
                CHECK(drvMode == DIGITAL_DRV_MODE_PATTERN);
                CHECK(cmpMode == DIGITAL_CMP_MODE_PATTERN);
                CHECK(ldMode  == DIGITAL_LD_MODE_VTT);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P0CN+P1CN+P2CN+P3CN+P5CN+P6CN", difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  "P0CN+P1CN+P2CN+P3CN+P5CN+P6CN", drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  "P0CN+P1CN+P2CN+P3CN+P5CN+P6CN", cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, "P0CN+P1CN+P2CN+P3CN+P5CN+P6CN", ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_BIDIRECT);
                CHECK(drvMode == DIGITAL_DRV_MODE_PATTERN);
                CHECK(cmpMode == DIGITAL_CMP_MODE_PATTERN);
                CHECK(ldMode  == DIGITAL_LD_MODE_VTT);
            }

            // Check PE alignments
            std::map<int, std::vector<unsigned int> > pe_alignments;
            std::vector<unsigned int> expected_vals(7, 0);
            expected_vals[0] = 0x4;
            expected_vals[1] = 0x4;
            expected_vals[2] = 0x4;
            expected_vals[3] = 0x4;
            expected_vals[4] = 0x4;
            expected_vals[5] = 0x4;
            expected_vals[6] = 0x4;
            pe_alignments[13] = expected_vals;
            pe_alignments[16] = expected_vals;
            CHECK(CheckPEAlignment("PG_A_SE", pe_alignments) == true);

            // TestPins
            setup1.SetActivePins(out_pins);          
            CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true);
            CHECK(CheckLowSpeed(out_pins,                                    (DiffMode)SingleEnded,  (DriveMode)DriveOff,     (CompareMode)CompareSSync, (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P5D0"),                          (DiffMode)OutputDiff,   (DriveMode)DriveOff,     (CompareMode)CompareMask,  (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P5D1"),                          (DiffMode)SingleEnded,  (DriveMode)DriveOff,     (CompareMode)CompareMask,  (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(in_pins,                                     (DiffMode)SingleEnded,  (DriveMode)DriveOn,      (CompareMode)CompareMask,  (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(UTL::PinML("P4CP"),                          (DiffMode)SingleEnded,  (DriveMode)DriveOn,      (CompareMode)CompareMask,  (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(UTL::PinML("P4CN"),                          (DiffMode)InputDiff,    (DriveMode)DriveOn,      (CompareMode)CompareMask,  (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(bid_pins,                                    (DiffMode)SingleEnded,  (DriveMode)DrivePattern, (CompareMode)CompareMask,  (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P0CP+P1CP+P2CP+P3CP+P5CP+P6CP"), (DiffMode)OutputDiff,   (DriveMode)DrivePattern, (CompareMode)CompareMask,  (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P0CN+P1CN+P2CN+P3CN+P5CN+P6CN"), (DiffMode)InputDiff,    (DriveMode)DrivePattern, (CompareMode)CompareMask,  (LoadMode)LoadVtt));

            const char * patSetupName = "PatternSetup_A_SE";
            // TimingValidate
            char buff[128];
            FILE *save_stdout = stdout;
            sprintf(buff, "%s.validate_report", patSetupName);
            FILE *fp = fopen(buff, "w");
            if (fp != NULL) {
                stdout = fp;        // redirect stdout
                CHECK(wfc -> ProcessEvent(UTL_WFC_VALIDATE_EVENT) == true);
                stdout = save_stdout;   // restore stdout
                fclose(fp);
                sprintf(buff, "diff -q %s.gold %s.validate_report", "MP_ValidateReport", patSetupName);
                CHECK(system(buff) == 0);
            }

            // Resource Report
            sprintf(buff, "%s.resource_report", patSetupName);
            fp = fopen(buff, "w");
            if (fp != NULL) {
                stdout = fp;        // redirect stdout
                PinML all_pins = UTL::PinML("AllPins");
                utl_IPinML iPinML = UTL_GetInternalPinML(all_pins);
                int pgid = iPinML.GetPgid();
                CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, pgid, 0));
                stdout = save_stdout;   // restore stdout
                fclose(fp);
                sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                CHECK(system(buff) == 0);
            }

            // DebugDump
            sprintf(buff, "%s.debug_dump", patSetupName);
            fp = fopen(buff, "w");
            CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
            fclose(fp);

            // MCLs
            UTL_GateModelDriverCalls(false);
            patsetup -> LoadTiming();
            UTL_GateModelDriverCalls(true);

            // Components
            int ii;
            UTLDigitalSliceIter sit = wfc1.GetDigitalSliceIter();
            for (sit.Begin(); !sit.End(); ++sit) {
                const MP::WFCompilerSlice *wfc_slice = wfc -> GetWFCompilerSlice(*sit);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetSlice() == *sit);
                    CHECK(wfc_slice -> GetDomainID() == 0);
                    CHECK(wfc_slice -> GetDataRatio() == (*sit).GetDataRatio());
                    PinML slice_pins = wfc_slice -> GetSlicePinML();
                    CHECK(slice_pins == wfc1.GetPins(*sit));            // not true on DualSlice type
                    int npins = slice_pins.GetNumPins();
                    const std::vector<int> &sigids = RsrcAllocManager::Instance() -> GetPgidToSignalIdVector();
                    for (ii = 0; ii < npins; ii++) {
                        int pgid = utl_PinMCast(slice_pins[ii]).GetPgid();
                        CHECK(wfc_slice -> IsValidPin(pgid) == true);
                        CHECK((pgid < sigids.size()) && (sigids[pgid] >= 0));
                                // HELP - need MasterPin tests here
                    }
                    Expression overall_per = wfc_slice -> GetOverallPeriodExpr();
                    CHECK(overall_per.Valid());
                    FloatM overall_per_value = overall_per.GetFloatValue();
                    CHECK(CheckOverallPeriod(overall_per_value, slice_pins) == true);
                    double user_period_value = wfc -> GetPeriodValue(*sit);
                    CHECK(CheckOverallPeriod(user_period_value, slice_pins) == true);
                    int ngroups = wfc_slice -> GetNumWFCGroups();
                    CHECK(ngroups == 1);
                    for (int loop = 0; loop < 3; loop++) {
                        // Test period value
                        for (ii = 0; ii < ngroups; ii++) {
                            const MP::WFCGroupData *wfc_group = wfc_slice -> GetWFCGroup(ii);
                            CHECK(wfc_group != NULL);
                            if (wfc_group != NULL) {
                                CHECK(wfc_group -> GetGroupName() == "WFT0");
                                int local_id = wfc_group -> GetLocalExprId();
                                CHECK(local_id >= 0);
                                Expression per = UTLExpressionSupport::GetExpression(local_id);
                                CHECK(per.Valid());
                                CHECK(CheckPeriod(per.GetFloatValue(), overall_per_value, slice_pins) == true);
                            }
                        }
                        // Test marker values
                        const PortUsageArray &port_usage = wfc_slice -> GetPortUsage();
                        for (ii = 0; ii < npins; ii++) {
                            int pgid = utl_PinMCast(slice_pins[ii]).GetPgid();
                            int nagroups = wfc_slice -> GetNumAliasGroups(pgid);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const AliasGroup *agroup = wfc_slice -> GetAliasGroup(pgid, ag);
                                if (agroup != NULL) {
                                    CHECK(CheckTiming(pgid, port_usage) == true);
                                    break;
                                }
                            }
                        }
                        if (loop == 0) {                        // Build a stored state
                            mp_ClearTiming(slice_pins);         // clear marker and period memory
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_CREATE, wfc_id) == true);
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_OPEN, wfc_id) == true);
			    patsetup -> LoadTiming();
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_CLOSE, wfc_id) == true);
                        }
                        else if (loop == 1) {                   // Execute the stored state
                            mp_ClearTiming(slice_pins);         // clear marker and period memory
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_EXECUTE, wfc_id) == true);
                        }
                        else if (loop == 2)                     // Remove the stored state
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_DELETE, wfc_id) == true);
                    }
                }
            }
            PinML all_setup_pins(wfc1.GetPins());
            Sites save_sites = ActiveSites;
            SiteIter si;
            PinML ena_pins("PG_A_SE_AllOuts-P5D0-P5D1");
            PinML dis_pins("AllPins-PG_A_SE_AllOuts+P5D0+P5D1");
            WCM -> SyncToActiveSites();
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            for (si = save_sites.Begin(); !si.End(); ++si) {
                 RunTime.SetActiveSites(*si);
                 WCM -> SyncToActiveSites();
                 CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
                 CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            }
            RunTime.SetActiveSites(save_sites);
            setup1.SetActivePins("PG_SE_P5_P4");
            CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true);
            WCM -> SyncToActiveSites();
            ena_pins = "PG_SE_P5_P4";
            dis_pins = "AllPins-PG_SE_P5_P4";
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            for (si = save_sites.Begin(); !si.End(); ++si) {
                 RunTime.SetActiveSites(*si);
                 WCM -> SyncToActiveSites();
                 CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
                 CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            }
            RunTime.SetActiveSites(save_sites);
            setup1.SetActivePins("PG_SE_P5_P4");
            WCM -> SyncToActiveSites();
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);

            CHECK(wfc -> ProcessEvent(UTL_WFC_PINMODE_LOAD_EVENT) == true);
            ena_pins = "PG_A_SE_AllOuts+PG_A_SE_AllBids+P0D9+P1D9+P2D9+P3D9";
            dis_pins = "AllPins-PG_A_SE_AllOuts-PG_A_SE_AllBids-P0D9-P1D9-P2D9-P3D9";
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            for (si = save_sites.Begin(); !si.End(); ++si) {
                 RunTime.SetActiveSites(*si);
                 WCM -> SyncToActiveSites();
                 CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
                 CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            }
            RunTime.SetActiveSites(save_sites);
            WCM -> SyncToActiveSites();
        }
    }
}

// ***************************************************************************** 
// DIGTest1 test
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_B_SE
//      Namespace:              NamespaceB
//      Patterns:               Pat_B_SE_*.uno
//      WaveformTables:         WaveformTable0

TEST(DIGTest1)
{
    cout << "---------------------------------------" << endl;
    cout << "  DIGTest1                             " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("PatternSetup_B_SE", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_B_SE");
    UTL::PatternSetup setup1("PatternSetup_B_SE");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_B_SE");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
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
            WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);             // needed to set ActiveWFCompiler

            // Check LowSpeed - PinConfig Row#0
            UTL::PinML in_pins("PG_B_SE_AllIns");
            in_pins -= UTL::PinML("P5CP+P5CN");
            CHECK(CheckLowSpeed(in_pins,            (DiffMode)SingleEnded, (DriveMode)DriveOn, (CompareMode)CompareMask, (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(UTL::PinML("P5CP"), (DiffMode)OutputDiff,  (DriveMode)DriveOn, (CompareMode)CompareMask, (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(UTL::PinML("P5CN"), (DiffMode)SingleEnded, (DriveMode)DriveOn, (CompareMode)CompareMask, (LoadMode)LoadOff));

            UTL_PROPERTY_MANAGER *PM = NULL;
            UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
            if (DM != NULL) {
                PM = DM -> GetPropertyManager("digital");
            }
            if (PM != NULL) {
                // Check via PM APIs
                //DigitalDiffModeM1D difMode(in_pins.GetNumPins(), DIGITAL_DIFF_INPUT);
                DigitalDrvModeM1D  drvMode(in_pins.GetNumPins(), DIGITAL_DRV_MODE_OFF);
                DigitalCmpModeM1D  cmpMode(in_pins.GetNumPins(), DIGITAL_CMP_MODE_PATTERN);
                DigitalLoadModeM1D ldMode (in_pins.GetNumPins(), DIGITAL_LD_MODE_VTT);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, in_pins, difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE, in_pins, drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE, in_pins, cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, in_pins, ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_NONE);
                CHECK(drvMode == DIGITAL_DRV_MODE_ON);
                CHECK(cmpMode == DIGITAL_CMP_MODE_MASK);
                CHECK(ldMode  == DIGITAL_LD_MODE_OFF);

                // Check subrow settings
                //difMode.Resize(1);
                drvMode.Resize(1);
                cmpMode.Resize(1);
                ldMode.Resize(1);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P5CP", difMode); 
                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P5CP", difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  "P5CP", drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  "P5CP", cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, "P5CP", ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_NONE);
                CHECK(drvMode == DIGITAL_DRV_MODE_ON);
                CHECK(cmpMode == DIGITAL_CMP_MODE_MASK);
                CHECK(ldMode  == DIGITAL_LD_MODE_OFF);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P5CN", difMode); 
                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P5CN", difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  "P5CN", drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  "P5CN", cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, "P5CN", ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_OUTPUT);
                CHECK(drvMode == DIGITAL_DRV_MODE_ON);
                CHECK(cmpMode == DIGITAL_CMP_MODE_MASK);
                CHECK(ldMode  == DIGITAL_LD_MODE_OFF);

            }

            // Check LowSpeed - PinConfig Row#1
            UTL::PinML out_pins("PG_B_SE_AllOuts"); // P4D6+P4D7+P4D8+P4CP+P4CN+P6D6+P6D7+P6D8+P6D9+P6CP+P6CN
            out_pins -= UTL::PinML("P4CP+P4CN+P6CP+P6CN");
            CHECK(CheckLowSpeed(out_pins,                (DiffMode)SingleEnded, (DriveMode)DriveOff, (CompareMode)CompareSSync, (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P4CP+P6CP"), (DiffMode)OutputDiff,  (DriveMode)DriveOff, (CompareMode)CompareSSync, (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P4CN+P6CN"), (DiffMode)SingleEnded, (DriveMode)DriveOff, (CompareMode)CompareSSync, (LoadMode)LoadVtt));

            if (PM != NULL) {
                // Check via PM APIs
                //DigitalDiffModeM1D difMode(out_pins.GetNumPins(), DIGITAL_DIFF_OUTPUT);
                DigitalDrvModeM1D  drvMode(out_pins.GetNumPins(), DIGITAL_DRV_MODE_ON);
                DigitalCmpModeM1D  cmpMode(out_pins.GetNumPins(), DIGITAL_CMP_MODE_MASK);
                DigitalLoadModeM1D ldMode (out_pins.GetNumPins(), DIGITAL_LD_MODE_OFF);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, out_pins, difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  out_pins, drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  out_pins, cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, out_pins, ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_NONE);
                CHECK(drvMode == DIGITAL_DRV_MODE_OFF);
                CHECK(cmpMode == DIGITAL_CMP_MODE_PATTERN);
                CHECK(ldMode  == DIGITAL_LD_MODE_VTT);

                // Check subrow settings
                //difMode.Resize(2);
                drvMode.Resize(2);
                cmpMode.Resize(2);
                ldMode.Resize(2);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P4CP+P6CP", difMode); 
                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P4CP+P6CP", difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  "P4CP+P6CP", drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  "P4CP+P6CP", cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, "P4CP+P6CP", ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_NONE);
                CHECK(drvMode == DIGITAL_DRV_MODE_OFF);
                CHECK(cmpMode == DIGITAL_CMP_MODE_PATTERN);
                CHECK(ldMode  == DIGITAL_LD_MODE_VTT);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P4CN+P6CN", difMode); 
                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P4CN+P6CN", difMode); 
                PM->GetProperty(DIGITAL_PR_DRVMODE,  "P4CN+P6CN", drvMode); 
                PM->GetProperty(DIGITAL_PR_CMPMODE,  "P4CN+P6CN", cmpMode); 
                PM->GetProperty(DIGITAL_PR_LOADMODE, "P4CN+P6CN", ldMode); 

                //CHECK(difMode == DIGITAL_DIFF_OUTPUT);
                CHECK(drvMode == DIGITAL_DRV_MODE_OFF);
                CHECK(cmpMode == DIGITAL_CMP_MODE_PATTERN);
                CHECK(ldMode  == DIGITAL_LD_MODE_VTT);
            }

            // Check LowSpeed - PinConfig Row#2
            UTL::PinML bid_pins("PG_B_SE_AllBids");
            bid_pins -= UTL::PinML("P0CP+P0CN+P1CP+P1CN+P2CP+P2CN+P3D8+P3D9+P3CP+P3CN");
            CHECK(CheckLowSpeed(bid_pins,                               (DiffMode)SingleEnded, (DriveMode)DrivePattern, (CompareMode)CompareSSync, (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P0CP+P1CP+P2CP+P3D8+P3CP"), (DiffMode)OutputDiff,  (DriveMode)DrivePattern, (CompareMode)CompareSSync, (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P0CN+P1CN+P2CN+P3D9+P3CN"), (DiffMode)InputDiff,   (DriveMode)DrivePattern, (CompareMode)CompareSSync, (LoadMode)LoadVtt));

            if (PM != NULL) {
                // Check via PM APIs
                //DigitalDiffModeM1D difMode(bid_pins.GetNumPins(), DIGITAL_DIFF_NONE);
                DigitalDrvModeM1D  drvMode(bid_pins.GetNumPins(), DIGITAL_DRV_MODE_OFF);
                DigitalCmpModeM1D  cmpMode(bid_pins.GetNumPins(), DIGITAL_CMP_MODE_MASK);
                DigitalLoadModeM1D ldMode (bid_pins.GetNumPins(), DIGITAL_LD_MODE_OFF);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, bid_pins, difMode);
                PM->GetProperty(DIGITAL_PR_DRVMODE,  bid_pins, drvMode);
                PM->GetProperty(DIGITAL_PR_CMPMODE,  bid_pins, cmpMode);
                PM->GetProperty(DIGITAL_PR_LOADMODE, bid_pins, ldMode);

                //CHECK(difMode == DIGITAL_DIFF_NONE);
                CHECK(drvMode == DIGITAL_DRV_MODE_PATTERN);
                CHECK(cmpMode == DIGITAL_CMP_MODE_PATTERN);
                CHECK(ldMode  == DIGITAL_LD_MODE_VTT);

                // Check subrow settings
                //difMode.Resize(5);
                drvMode.Resize(5);
                cmpMode.Resize(5);
                ldMode.Resize(5);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P0CP+P1CP+P2CP+P3D8+P3CP", difMode); 
                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P0CP+P1CP+P2CP+P3D8+P3CP", difMode);
                PM->GetProperty(DIGITAL_PR_DRVMODE,  "P0CP+P1CP+P2CP+P3D8+P3CP", drvMode);
                PM->GetProperty(DIGITAL_PR_CMPMODE,  "P0CP+P1CP+P2CP+P3D8+P3CP", cmpMode);
                PM->GetProperty(DIGITAL_PR_LOADMODE, "P0CP+P1CP+P2CP+P3D8+P3CP", ldMode);

                //CHECK(difMode == DIGITAL_DIFF_NONE);
                CHECK(drvMode == DIGITAL_DRV_MODE_PATTERN);
                CHECK(cmpMode == DIGITAL_CMP_MODE_PATTERN);
                CHECK(ldMode  == DIGITAL_LD_MODE_VTT);

                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P0CN+P1CN+P2CN+P3D9+P3CN", difMode); 
                //PM->GetProperty(DIGITAL_PR_DIFFMODE, "P0CN+P1CN+P2CN+P3D9+P3CN", difMode);
                PM->GetProperty(DIGITAL_PR_DRVMODE,  "P0CN+P1CN+P2CN+P3D9+P3CN", drvMode);
                PM->GetProperty(DIGITAL_PR_CMPMODE,  "P0CN+P1CN+P2CN+P3D9+P3CN", cmpMode);
                PM->GetProperty(DIGITAL_PR_LOADMODE, "P0CN+P1CN+P2CN+P3D9+P3CN", ldMode);

                //CHECK(difMode == DIGITAL_DIFF_BIDIRECT);
                CHECK(drvMode == DIGITAL_DRV_MODE_PATTERN);
                CHECK(cmpMode == DIGITAL_CMP_MODE_PATTERN);
                CHECK(ldMode  == DIGITAL_LD_MODE_VTT);
            }

            // Check LowSpeed - PinConfig Row#3
            UTL::PinML dont_cares("PG_B_DontCares");
            dont_cares -= UTL::PinML("P4D0+P6D0");
            CHECK(CheckLowSpeed(dont_cares,         (DiffMode)SingleEnded, (DriveMode)DriveOff,  (CompareMode)CompareMask,  (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(UTL::PinML("P4D0"), (DiffMode)SingleEnded, (DriveMode)DriveHigh, (CompareMode)CompareSSync, (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(UTL::PinML("P6D0"), (DiffMode)SingleEnded, (DriveMode)DriveLow,  (CompareMode)CompareSSync, (LoadMode)LoadOff));

            // Check PE alignments
            std::map<int, std::vector<unsigned int> > pe_alignments;
            std::vector<unsigned int> expected_vals(7, 0);
            expected_vals[0] = 0x4;
            expected_vals[1] = 0x4;
            expected_vals[2] = 0x4;
            expected_vals[3] = 0x4;
            expected_vals[4] = 0x4;
            expected_vals[5] = 0x4;
            expected_vals[6] = 0x4;
            pe_alignments[13] = expected_vals;
            pe_alignments[16] = expected_vals;
            CHECK(CheckPEAlignment("PG_B_SE", pe_alignments) == true);

            // TestPins
            setup1.SetActivePins(out_pins);          
            CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT, -1) == true);
            CHECK(CheckLowSpeed(in_pins,                                (DiffMode)SingleEnded,  (DriveMode)DriveOn,      (CompareMode)CompareMask,  (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(UTL::PinML("P5CP"),                     (DiffMode)OutputDiff,   (DriveMode)DriveOn,      (CompareMode)CompareMask,  (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(UTL::PinML("P5CN"),                     (DiffMode)SingleEnded,  (DriveMode)DriveOn,      (CompareMode)CompareMask,  (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(out_pins,                               (DiffMode)SingleEnded,  (DriveMode)DriveOff,     (CompareMode)CompareSSync, (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(bid_pins,                               (DiffMode)SingleEnded,  (DriveMode)DrivePattern, (CompareMode)CompareMask,  (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P0CP+P1CP+P2CP+P3D8+P3CP"), (DiffMode)OutputDiff,   (DriveMode)DrivePattern, (CompareMode)CompareMask,  (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(UTL::PinML("P0CN+P1CN+P2CN+P3D9+P3CN"), (DiffMode)InputDiff,    (DriveMode)DrivePattern, (CompareMode)CompareMask,  (LoadMode)LoadVtt));
            CHECK(CheckLowSpeed(dont_cares,                             (DiffMode)SingleEnded,  (DriveMode)DriveOff,     (CompareMode)CompareMask,  (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(UTL::PinML("P4D0"),                     (DiffMode)SingleEnded,  (DriveMode)DriveHigh,    (CompareMode)CompareMask,  (LoadMode)LoadOff));
            CHECK(CheckLowSpeed(UTL::PinML("P6D0"),                     (DiffMode)SingleEnded,  (DriveMode)DriveLow,     (CompareMode)CompareMask,  (LoadMode)LoadOff));

            const char * patSetupName = "PatternSetup_B_SE";
            // TimingValidate
            char buff[128];
            FILE *save_stdout = stdout;
            sprintf(buff, "%s.validate_report", patSetupName);
            FILE *fp = fopen(buff, "w");
            if (fp != NULL) {
                stdout = fp;        // redirect stdout
                CHECK(wfc -> ProcessEvent(UTL_WFC_VALIDATE_EVENT) == true);
                stdout = save_stdout;   // restore stdout
                fclose(fp);
                sprintf(buff, "diff -q %s.gold %s.validate_report", "MP_ValidateReport", patSetupName);
                CHECK(system(buff) == 0);
            }

            // Resource Report
            sprintf(buff, "%s.resource_report", patSetupName);
            fp = fopen(buff, "w");
            if (fp != NULL) {
                stdout = fp;        // redirect stdout
                CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                stdout = save_stdout;   // restore stdout
                fclose(fp);
                sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                CHECK(system(buff) == 0);
            }

            // DebugDump
            sprintf(buff, "%s.debug_dump", patSetupName);
            fp = fopen(buff, "w");
            CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
            fclose(fp);

            // MCLs
            UTL_GateModelDriverCalls(false);
            patsetup -> LoadTiming();
            UTL_GateModelDriverCalls(true);

            // Components
            int ii;
            UTLDigitalSliceIter sit = wfc1.GetDigitalSliceIter();
            for (sit.Begin(); !sit.End(); ++sit) {
                const MP::WFCompilerSlice *wfc_slice = wfc -> GetWFCompilerSlice(*sit);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetDomainID() == 0);
                    CHECK(wfc_slice -> GetDataRatio() == (*sit).GetDataRatio());
                    CHECK(wfc_slice -> GetSlice() == *sit);
                    PinML slice_pins = wfc_slice -> GetSlicePinML();
                    CHECK(slice_pins == wfc1.GetPins(*sit));            // not true on DualSlice type
                    int npins = slice_pins.GetNumPins();
                    for (ii = 0; ii < npins; ii++) {
                        int pgid = utl_PinMCast(slice_pins[ii]).GetPgid();
                        CHECK(wfc_slice -> IsValidPin(pgid) == true);
                                // HELP - need MasterPin tests here
                    }
                    Expression overall_per = wfc_slice -> GetOverallPeriodExpr();
                    CHECK(overall_per.Valid());
                    FloatM overall_per_value = overall_per.GetFloatValue();
                    CHECK(CheckOverallPeriod(overall_per_value, slice_pins) == true);
                    int ngroups = wfc_slice -> GetNumWFCGroups();
                    CHECK(ngroups == 1);
                    for (int loop = 0; loop < 3; loop++) {
                        // Test period value
                        for (ii = 0; ii < ngroups; ii++) {
                            const MP::WFCGroupData *wfc_group = wfc_slice -> GetWFCGroup(ii);
                            CHECK(wfc_group != NULL);
                            if (wfc_group != NULL) {
                                CHECK(wfc_group -> GetGroupName() == "WFT0");
                                int local_id = wfc_group -> GetLocalExprId();
                                CHECK(local_id >= 0);
                                Expression per = UTLExpressionSupport::GetExpression(local_id);
                                CHECK(per.Valid());
                                CHECK(CheckPeriod(per.GetFloatValue(), overall_per_value, slice_pins) == true);
                            }
                        }
                        // Test marker values
                        const PortUsageArray &port_usage = wfc_slice -> GetPortUsage();
                        for (ii = 0; ii < npins; ii++) {
                            int pgid = utl_PinMCast(slice_pins[ii]).GetPgid();
                            int nagroups = wfc_slice -> GetNumAliasGroups(pgid);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const AliasGroup *agroup = wfc_slice -> GetAliasGroup(pgid, ag);
                                if (agroup != NULL) {
                                    CHECK(CheckTiming(pgid, port_usage) == true);
                                    break;
                                }
                            }
                        }
                        if (loop == 0) {                        // Build a stored state
                            mp_ClearTiming(slice_pins);         // clear marker and period memory
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_CREATE, wfc_id) == true);
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_OPEN, wfc_id) == true);
			    patsetup -> LoadTiming();
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_CLOSE, wfc_id) == true);
                        }
                        else if (loop == 1) {                   // Execute the stored state
                            mp_ClearTiming(slice_pins);         // clear marker and period memory
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_EXECUTE, wfc_id) == true);
                        }
                        else if (loop == 2)                     // Remove the stored state
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_DELETE, wfc_id) == true);
                    }
                }
            }
            PinML all_setup_pins(wfc1.GetPins());
            Sites save_sites = ActiveSites;
            SiteIter si;
            PinML ena_pins("PG_B_SE_AllOuts+P4D9-P4CP-P4CN-P6CP-P6CN");
            PinML dis_pins("AllPins-PG_B_SE_AllOuts-P4D9+P4CP+P4CN+P6CP+P6CN");
            WCM -> SyncToActiveSites();
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            for (si = save_sites.Begin(); !si.End(); ++si) {
                 RunTime.SetActiveSites(*si);
                 WCM -> SyncToActiveSites();
                 CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
                 CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            }
            RunTime.SetActiveSites(save_sites);
            setup1.SetActivePins("PG_SE_P4_P5");
            CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true);
            WCM -> SyncToActiveSites();
            ena_pins = "PG_SE_P4_P5+P4D9";              // P4D8 is enabled so P4D9 is enabled - they share PIN_STATE register
            dis_pins = "AllPins-PG_SE_P4_P5-P4D9";
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            for (si = save_sites.Begin(); !si.End(); ++si) {
                 RunTime.SetActiveSites(*si);
                 WCM -> SyncToActiveSites();
                 CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
                 CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            }
            RunTime.SetActiveSites(save_sites);
            setup1.SetActivePins("PG_SE_P5_P4");
            WCM -> SyncToActiveSites();
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
        }
    }
}

// ***************************************************************************** 
// DIGTestC test
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_C_SE
//      Namespace:              NamespaceC
//      Patterns:               Pat_C_SE_*.uno
//      WaveformTables:         WaveformTable0, WaveformTable1

TEST(DIGTestC)
{
    cout << "---------------------------------------" << endl;
    cout << "  DIGTestC                             " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("PatternSetup_C_SE", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_C_SE");
    UTL::PatternSetup setup1("PatternSetup_C_SE");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_C_SE");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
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
            WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);             // needed to set ActiveWFCompiler
            UTL::PinML out_pins("PG_A_SE_AllOuts");
            CHECK(out_pins.Valid());
            setup1.SetActivePins(out_pins);          
            CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT, -1) == true);

            const char * patSetupName = "PatternSetup_C_SE";

            // DebugDump
            char buff[128];
            sprintf(buff, "%s.debug_dump", patSetupName);
            FILE *fp = fopen(buff, "w");
            CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
            fclose(fp);

            // Resource Report
            FILE *save_stdout = stdout;
            sprintf(buff, "%s.resource_report", patSetupName);
            fp = fopen(buff, "w");
            if (fp != NULL) {
                stdout = fp;        // redirect stdout
                CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                stdout = save_stdout;   // restore stdout
                fclose(fp);
                sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                CHECK(system(buff) == 0);
            }

            UTL_GateModelDriverCalls(false);
            patsetup -> LoadTiming();
            UTL_GateModelDriverCalls(true);
            int ii;
            UTLDigitalSliceIter sit = wfc1.GetDigitalSliceIter();
            for (sit.Begin(); !sit.End(); ++sit) {
                const MP::WFCompilerSlice *wfc_slice = wfc -> GetWFCompilerSlice(*sit);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetDomainID() == 0);
                    CHECK(wfc_slice -> GetDataRatio() == (*sit).GetDataRatio());
                    CHECK(wfc_slice -> GetSlice() == *sit);
                    PinML slice_pins = wfc_slice -> GetSlicePinML();
                    CHECK(slice_pins == wfc1.GetPins(*sit));            // not true on DualSlice type
                    int npins = slice_pins.GetNumPins();
                    for (ii = 0; ii < npins; ii++) {
                        int pgid = utl_PinMCast(slice_pins[ii]).GetPgid();
                        CHECK(wfc_slice -> IsValidPin(pgid) == true);
                                // HELP - need MasterPin tests here
                    }
                    Expression overall_per = wfc_slice -> GetOverallPeriodExpr();
                    CHECK(overall_per.Valid());
                    FloatM overall_per_value = overall_per.GetFloatValue();
                    CHECK(CheckOverallPeriod(overall_per_value, slice_pins) == true);
                    int ngroups = wfc_slice -> GetNumWFCGroups();
                    CHECK(ngroups == 2);
                    for (int loop = 0; loop < 3; loop++) {
                        // Test period value
                        for (ii = 0; ii < ngroups; ii++) {
                            const MP::WFCGroupData *wfc_group = wfc_slice -> GetWFCGroup(ii);
                            CHECK(wfc_group != NULL);
                            if (wfc_group != NULL) {
                                StringS wfc_group_name = wfc_group -> GetGroupName();
                                CHECK((wfc_group_name == "WFT0") || (wfc_group_name == "WFT1"));
                                int local_id = wfc_group -> GetLocalExprId();
                                CHECK(local_id >= 0);
                                Expression per = UTLExpressionSupport::GetExpression(local_id);
                                CHECK(per.Valid());
                                CHECK(CheckPeriod(per.GetFloatValue(), overall_per_value, slice_pins) == true);
                            }
                        }
                        // Test marker values
                        const PortUsageArray &port_usage = wfc_slice -> GetPortUsage();
                        for (ii = 0; ii < npins; ii++) {
                            int pgid = utl_PinMCast(slice_pins[ii]).GetPgid();
                            int nagroups = wfc_slice -> GetNumAliasGroups(pgid);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const AliasGroup *agroup = wfc_slice -> GetAliasGroup(pgid, ag);
                                if (agroup != NULL) {
                                    CHECK(CheckTiming(pgid, port_usage) == true);
                                    break;
                                }
                            }
                        }
                        if (loop == 0) {                        // Build a stored state
                            mp_ClearTiming(slice_pins);         // clear marker and period memory
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_CREATE, wfc_id) == true);
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_OPEN, wfc_id) == true);
			    patsetup -> LoadTiming();
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_CLOSE, wfc_id) == true);
                        }
                        else if (loop == 1) {                   // Execute the stored state
                            mp_ClearTiming(slice_pins);         // clear marker and period memory
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_EXECUTE, wfc_id) == true);
                        }
                        else if (loop == 2)                     // Remove the stored state
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_DELETE, wfc_id) == true);
                    }
                }
            }
            PinML all_setup_pins(wfc1.GetPins());
            Sites save_sites = ActiveSites;
            SiteIter si;
            PinML ena_pins("PG_A_SE_AllOuts");
            PinML dis_pins("AllPins-PG_A_SE_AllOuts");
            WCM -> SyncToActiveSites();
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            for (si = save_sites.Begin(); !si.End(); ++si) {
                 RunTime.SetActiveSites(*si);
                 WCM -> SyncToActiveSites();
                 CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
                 CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            }
            RunTime.SetActiveSites(save_sites);
            setup1.SetActivePins("PG_SE_P6_P4");
            CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true);
            WCM -> SyncToActiveSites();
            ena_pins = "PG_SE_P6_P4";
            dis_pins = "AllPins-PG_SE_P6_P4";
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            for (si = save_sites.Begin(); !si.End(); ++si) {
                 RunTime.SetActiveSites(*si);
                 WCM -> SyncToActiveSites();
                 CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
                 CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            }
            setup1.SetActivePins("PG_SE_P6_P4");
            RunTime.SetActiveSites(save_sites);
            WCM -> SyncToActiveSites();
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);

            // Negative Period tests
            UTL_GateModelDriverCalls(false);
            patsetup -> SetWaveformTable(0, 0, "WaveformTable1_Err1");          // Swap in a WaveformTable with missing Period expression
            patsetup -> SetWaveformTable(1, 0, "WaveformTable1_Err1");
            ((BaseSymbol *)patsetup) -> ExecPrep();
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false);
            
            // Note: The current MP1 WFCompiler does not support multiple WaveformTables. The code
            // below swaps in a different Waveform table for the second WFTRef. This is bypassed
            // until such support is re-introduced in the MP1 WFCompiler.
            // patsetup -> SetWaveformTable(1, 0, "WaveformTable1_Err2");       // Swap in a WaveformTable with different Period expression
            // ((BaseSymbol *)patsetup) -> ExecPrep();
            // CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false);

            patsetup -> SetWaveformTable(0, 0, "WaveformTable0");               // Restore
            patsetup -> SetWaveformTable(1, 0, "WaveformTable0");
            ((BaseSymbol *)patsetup) -> ExecPrep();
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            UTL_GateModelDriverCalls(true);
        }
    }
}

// ***************************************************************************** 
// DIGTestMTD test
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_MTD
//      Namespace:              NamespaceMTD
//      Patterns:               Pat_MTD_1
//      WaveformTables:         WaveformTableMTD

TEST(DIGTestMTD)
{
    cout << "---------------------------------------" << endl;
    cout << "  DIGTestMTD                           " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("PatternSetup_MTD", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_MTD");
    UTL::PatternSetup setup1("PatternSetup_MTD");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_MTD");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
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
            WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);             // needed to set ActiveWFCompiler
            UTL::PinML out_pins("PG_ABCD_SE_AllOuts");
            CHECK(out_pins.Valid());
            setup1.SetActivePins(out_pins);          
            CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT, -1) == true);

            // DebugDump
            const char * patSetupName = "PatternSetup_MTD";
            char buff[128];
            sprintf(buff, "%s.debug_dump", patSetupName);
            FILE *fp = fopen(buff, "w");
            CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
            fclose(fp);

            // Resource Report
            FILE *save_stdout = stdout;
            sprintf(buff, "%s.resource_report", patSetupName);
            fp = fopen(buff, "w");
            if (fp != NULL) {
                stdout = fp;        // redirect stdout
                CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                stdout = save_stdout;   // restore stdout
                fclose(fp);
                sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                CHECK(system(buff) == 0);
            }

            UTL_GateModelDriverCalls(false);
            patsetup -> LoadTiming();
            UTL_GateModelDriverCalls(true);
            int ii;
            UTLDigitalSliceIter sit = wfc1.GetDigitalSliceIter();
            for (sit.Begin(); !sit.End(); ++sit) {
                const MP::WFCompilerSlice *wfc_slice = wfc -> GetWFCompilerSlice(*sit);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetDomainID() > 0);
                    CHECK(wfc_slice -> GetDataRatio() == (*sit).GetDataRatio());
                    CHECK(wfc_slice -> GetSlice() == *sit);
                    PinML slice_pins = wfc_slice -> GetSlicePinML();
                    CHECK(slice_pins == wfc1.GetPins(*sit));            // not true on DualSlice type
                    int npins = slice_pins.GetNumPins();
                    for (ii = 0; ii < npins; ii++) {
                        int pgid = utl_PinMCast(slice_pins[ii]).GetPgid();
                        CHECK(wfc_slice -> IsValidPin(pgid) == true);
                                // HELP - need MasterPin tests here
                    }
                    Expression overall_per = wfc_slice -> GetOverallPeriodExpr();
                    CHECK(overall_per.Valid());
                    FloatM overall_per_value = overall_per.GetFloatValue();
                    CHECK(CheckOverallPeriod(overall_per_value, slice_pins) == true);
                    int ngroups = wfc_slice -> GetNumWFCGroups();
                    CHECK(ngroups == 1);
                    for (int loop = 0; loop < 3; loop++) {
                        // Test period value
                        for (ii = 0; ii < ngroups; ii++) {
                            const MP::WFCGroupData *wfc_group = wfc_slice -> GetWFCGroup(ii);
                            CHECK(wfc_group != NULL);
                            if (wfc_group != NULL) {
                                CHECK(wfc_group -> GetGroupName() == "WFT0");
                                int local_id = wfc_group -> GetLocalExprId();
                                CHECK(local_id >= 0);
                                Expression per = UTLExpressionSupport::GetExpression(local_id);
                                CHECK(per.Valid());
                                CHECK(CheckPeriod(per.GetFloatValue(), overall_per_value, slice_pins) == true);
                            }
                        }
                        // Test marker values
                        const PortUsageArray &port_usage = wfc_slice -> GetPortUsage();
                        for (ii = 0; ii < npins; ii++) {
                            int pgid = utl_PinMCast(slice_pins[ii]).GetPgid();
                            int nagroups = wfc_slice -> GetNumAliasGroups(pgid);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const AliasGroup *agroup = wfc_slice -> GetAliasGroup(pgid, ag);
                                if (agroup != NULL) {
                                    CHECK(CheckTiming(pgid, port_usage) == true);
                                    break;
                                }
                            }
                        }
                        if (loop == 0) {                        // Build a stored state
                            mp_ClearTiming(slice_pins);         // clear marker and period memory
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_CREATE, wfc_id) == true);
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_OPEN, wfc_id) == true);
			    patsetup -> LoadTiming();
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_CLOSE, wfc_id) == true);
                        }
                        else if (loop == 1) {                   // Execute the stored state
                            mp_ClearTiming(slice_pins);         // clear marker and period memory
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_EXECUTE, wfc_id) == true);
                        }
                        else if (loop == 2)                     // Remove the stored state
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_DELETE, wfc_id) == true);
                    }
                }
            }
            PinML all_setup_pins(wfc1.GetPins());
            Sites save_sites = ActiveSites;
            SiteIter si;
            setup1.SetActivePins("PG_A_SE_AllOuts");
            CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true);
            WCM -> SyncToActiveSites();
            PinML ena_pins = "PG_A_SE_AllOuts";
            PinML dis_pins = "AllPins-PG_A_SE_AllOuts";
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            for (si = save_sites.Begin(); !si.End(); ++si) {
                 RunTime.SetActiveSites(*si);
                 WCM -> SyncToActiveSites();
                 CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
                 CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            }
            setup1.SetActivePins("PG_A_SE_AllOuts");
            RunTime.SetActiveSites(save_sites);
            WCM -> SyncToActiveSites();
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
        }
    }
}

// ***************************************************************************** 
// DIGTestD test
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_D_SE
//      Namespace:              NamespaceD
//      Patterns:               Pat_D_SE_*.uno
//      WaveformTables:         WaveformTable0

TEST(DIGTestD)
{
    cout << "---------------------------------------" << endl;
    cout << "  DIGTestD                             " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("PatternSetup_D_SE", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_D_SE");
    UTL::PatternSetup setup1("PatternSetup_D_SE");
    CHECK(setup1.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_D_SE");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = setup1.GetIdentifier();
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
            WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);             // needed to set ActiveWFCompiler
            UTL::PinML out_pins("PG_A_SE_AllOuts");
            CHECK(out_pins.Valid());
            setup1.SetActivePins(out_pins);          
            CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true);
            // DebugDump
            const char * patSetupName = "PatternSetup_D_SE";
            char buff[128];
            sprintf(buff, "%s.debug_dump", patSetupName);
            FILE *fp = fopen(buff, "w");
            CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
            fclose(fp);

            // Resource Report
            FILE *save_stdout = stdout;
            sprintf(buff, "%s.resource_report", patSetupName);
            fp = fopen(buff, "w");
            if (fp != NULL) {
                stdout = fp;        // redirect stdout
                CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                stdout = save_stdout;   // restore stdout
                fclose(fp);
                sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                CHECK(system(buff) == 0);
            }

            UTL_GateModelDriverCalls(false);
            patsetup -> LoadTiming();
            UTL_GateModelDriverCalls(true);
            int ii;
            UTLDigitalSliceIter sit = wfc1.GetDigitalSliceIter();
            for (sit.Begin(); !sit.End(); ++sit) {
                const MP::WFCompilerSlice *wfc_slice = wfc -> GetWFCompilerSlice(*sit);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetDomainID() == 0);
                    CHECK(wfc_slice -> GetDataRatio() == (*sit).GetDataRatio());
                    CHECK(wfc_slice -> GetSlice() == *sit);
                    PinML slice_pins = wfc_slice -> GetSlicePinML();
                    CHECK(slice_pins == wfc1.GetPins(*sit));            // not true on DualSlice type
                    int npins = slice_pins.GetNumPins();
                    for (ii = 0; ii < npins; ii++) {
                        int pgid = utl_PinMCast(slice_pins[ii]).GetPgid();
                        CHECK(wfc_slice -> IsValidPin(pgid) == true);
                                // HELP - need MasterPin tests here
                    }
                    Expression overall_per = wfc_slice -> GetOverallPeriodExpr();
                    CHECK(overall_per.Valid());
                    FloatM overall_per_value = overall_per.GetFloatValue();
                    CHECK(CheckOverallPeriod(overall_per_value, slice_pins) == true);
                    int ngroups = wfc_slice -> GetNumWFCGroups();
                    CHECK(ngroups == 2);
                    for (int loop = 0; loop < 3; loop++) {
                        // Test period value
                        for (ii = 0; ii < ngroups; ii++) {
                            const MP::WFCGroupData *wfc_group = wfc_slice -> GetWFCGroup(ii);
                            CHECK(wfc_group != NULL);
                            if (wfc_group != NULL) {
                                StringS wfc_group_name = wfc_group -> GetGroupName();
                                CHECK((wfc_group_name == "WFT0") || (wfc_group_name == "WFT1"));
                                int local_id = wfc_group -> GetLocalExprId();
                                CHECK(local_id >= 0);
                                Expression per = UTLExpressionSupport::GetExpression(local_id);
                                CHECK(per.Valid());
                                CHECK(CheckPeriod(per.GetFloatValue(), overall_per_value, slice_pins) == true);
                            }
                        }
                        // Test marker values
                        const PortUsageArray &port_usage = wfc_slice -> GetPortUsage();
                        for (ii = 0; ii < npins; ii++) {
                            int pgid = utl_PinMCast(slice_pins[ii]).GetPgid();
                            int nagroups = wfc_slice -> GetNumAliasGroups(pgid);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const AliasGroup *agroup = wfc_slice -> GetAliasGroup(pgid, ag);
                                if (agroup != NULL) {
                                    CHECK(CheckTiming(pgid, port_usage) == true);
                                    break;
                                }
                            }
                        }
                        if (loop == 0) {                        // Build a stored state
                            mp_ClearTiming(slice_pins);         // clear marker and period memory
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_CREATE, wfc_id) == true);
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_OPEN, wfc_id) == true);
			    patsetup -> LoadTiming();
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_CLOSE, wfc_id) == true);
                        }
                        else if (loop == 1) {                   // Execute the stored state
                            mp_ClearTiming(slice_pins);         // clear marker and period memory
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_EXECUTE, wfc_id) == true);
                        }
                        else if (loop == 2)                     // Remove the stored state
                            CHECK(RsrcAllocManager::ProcessSSEvent(UTL_SS_DELETE, wfc_id) == true);
                    }
                }
            }
            PinML all_setup_pins(wfc1.GetPins());
            Sites save_sites = ActiveSites;
            SiteIter si;
            PinML ena_pins("PG_A_SE_AllOuts");
            PinML dis_pins("AllPins-PG_A_SE_AllOuts");
            WCM -> SyncToActiveSites();
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            for (si = save_sites.Begin(); !si.End(); ++si) {
                 RunTime.SetActiveSites(*si);
                 WCM -> SyncToActiveSites();
                 CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
                 CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            }
            RunTime.SetActiveSites(save_sites);
            setup1.SetActivePins("PG_SE_P6_P4");
            CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true);
            WCM -> SyncToActiveSites();
            ena_pins = "PG_SE_P6_P4";
            dis_pins = "AllPins-PG_SE_P6_P4";
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            for (si = save_sites.Begin(); !si.End(); ++si) {
                 RunTime.SetActiveSites(*si);
                 WCM -> SyncToActiveSites();
                 CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
                 CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
            }
            setup1.SetActivePins("PG_SE_P6_P4");
            RunTime.SetActiveSites(save_sites);
            WCM -> SyncToActiveSites();
            CHECK(CheckActivePins(all_setup_pins, ena_pins, true) == true);
            CHECK(CheckActivePins(all_setup_pins, dis_pins, false) == true);
        }
    }
}

// ***************************************************************************** 
// WFC_TimingNegTest1
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//                              LTXC_Formats
//      PatternSetup:           PatternSetup_WFC_NegTest1
//      Namespace:              Namespace_WFC_NegTest1
//      Patterns:               Pat_NegTest1
//      WaveformTables:         WaveformTable_NegTest0
//                              WaveformTable_NegTest1

TEST(WFC_TimingNegTest1)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_TimingNegTest1                   " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("PatternSetup_WFC_NegTest1", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_WFC_NegTest1");
    UTL::PatternSetup pat_setup("PatternSetup_WFC_NegTest1");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_WFC_NegTest1");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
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
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false);  // The object comments for "WaveformTable_NegTest1" in MP_WFCompiler.una contain the negative test descriptions
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
            WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);             // needed to set ActiveWFCompiler
            char buff[1024];
            sprintf(buff, "%s.debug_dump", "PatternSetup_WFC_NegTest1");
            FILE *fp = fopen(buff, "w");
            CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
            fclose(fp);

        }
    }
}

// ***************************************************************************** 
// WFC_TimingNegTest2
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16_NegTest1
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_A_Diff
//      Namespace:              Namespace_WFC_NegTest1
//      WaveformTables:         WaveformTable0

TEST(WFC_TimingNegTest2)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_TimingNegTest2                   " << endl;
    cout << "---------------------------------------" << endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP1_slot13_slot16_NegTest1", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(LoadedSites.GetLargestSite() == SITE_2); // Expecting two sites for this test.
    }

    UnitTestSetupObjects setupObjects("PatternSetup_A_Diff", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_A_Diff");
    UTL::PatternSetup pat_setup("PatternSetup_A_Diff");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_Diff");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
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
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false);  // The object comments for "AdapterBoard_MP1_slot13_slot16_NegTest" in MP_WFCompiler.una contain the negative test descriptions
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
            WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);             // needed to set ActiveWFCompiler
            char buff[1024];
            const char * patSetupName = "PatternSetup_A_Diff";
            sprintf(buff, "%s.debug_dump", patSetupName);
            FILE *fp = fopen(buff, "w");
            CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
            fclose(fp);
        }
    }
}

// ***************************************************************************** 
// WFC_TimingNegTest3
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_WFC_NegTest3
//      Namespace:              Namespace_WFC_NegTest1
//      WaveformTables:         WaveformTable_NegTest3

TEST(WFC_TimingNegTest3)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_TimingNegTest3                   " << endl;
    cout << "---------------------------------------" << endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP1_slot13_slot16", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);

    UnitTestSetupObjects setupObjects("PatternSetup_WFC_NegTest3", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_WFC_NegTest3");
    UTL::PatternSetup pat_setup("PatternSetup_WFC_NegTest3");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_WFC_NegTest3");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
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
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);  // The object comments for "WaveformTable_NegTest3" in MP_WFCompiler.una contain the negative test descriptions
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
            WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);
            patsetup -> LoadTiming();
        }
    }
}

// ***************************************************************************** 
// WFC_TimingNegTest4
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_WFC_NegTest4
//      Namespace:              Namespace_WFC_NegTest1
//      WaveformTables:         WaveformTable_NegTest4

TEST(WFC_TimingNegTest4)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_TimingNegTest4                   " << endl;
    cout << "---------------------------------------" << endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP1_slot13_slot16", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);

    UnitTestSetupObjects setupObjects("PatternSetup_WFC_NegTest4");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_WFC_NegTest4");
    UTL::PatternSetup pat_setup("PatternSetup_WFC_NegTest4");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_WFC_NegTest4");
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
                WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);
                patsetup -> LoadTiming();
            }
        }

        UTLDigitalSetupSupport dig(wfc_id);
        CHECK (dig.Valid() == true);

        UTL::PinML pins1("PG_Port1_D_C");
        Expression restore_expr = "W0_t60.Typ.ACCat1";
        FloatM restoreM = restore_expr.GetFloatValue();
        dig.AdjustTiming(pins1, "WaveformTable_NegTest4.Port1_DataClocks.Compare.Data", 11.0e-9);   // attempt to set marker out of range; this will cause a fault
        dig.AdjustTiming(pins1, "WaveformTable_NegTest4.Port1_DataClocks.Compare.Data", restoreM);  // restore to the value used by the .una

        pins1 = "PG_Port2_C";
        restore_expr = "W0_t60_180d.Typ.ACCat1";
        restoreM = restore_expr.GetFloatValue();
        dig.AdjustTiming(pins1, "WaveformTable_NegTest4.Port2_Clocks.Compare.Data", 5.0e-9);    // attempt to set a compare marker, on the clock pins, that is not a 180d period phase shift
        dig.AdjustTiming(pins1, "WaveformTable_NegTest4.Port2_Clocks.Compare.Data", restoreM);  // restore to the value used by the .una
    }
}

// ***************************************************************************** 
// WFC_TimingNegTest5
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_WFC_NegTest6
//      Namespace:              Namespace_WFC_NegTest2
//      WaveformTables:         WaveformTable_NegTest6_DEC_REP

TEST(WFC_TimingNegTest5)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_TimingNegTest5                   " << endl;
    cout << "---------------------------------------" << endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP1_slot13_slot16", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);

    UnitTestSetupObjects setupObjects("PatternSetup_WFC_NegTest6");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_WFC_NegTest6");
    UTL::PatternSetup pat_setup("PatternSetup_WFC_NegTest6");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_WFC_NegTest6");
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
                WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);
                patsetup -> LoadTiming();
            }
        }

        UTLDigitalSetupSupport dig(wfc_id);
        CHECK (dig.Valid() == true);

        UTL::PinML pins2("PG_Port2_C");
        Expression spec_value_expr = "W0_t60_180d.Typ.ACCat1";
        FloatM spec_valueM = spec_value_expr.GetFloatValue();
        dig.AdjustTiming(pins2, "WaveformTable_NegTest6_DEC_REP.Port2_Clocks.Compare.Data", spec_valueM);   // attempt to set clock marker to a non 180 degree phase offset; this will cause a fault
        spec_value_expr = "W0_t60.Typ.ACCat1";
        spec_valueM = spec_value_expr.GetFloatValue();
        dig.AdjustTiming(pins2, "WaveformTable_NegTest6_DEC_REP.Port2_Clocks.Compare.Data", spec_valueM);   // restore to the value used by the .una
    }
}

// ***************************************************************************** 
// WFC_NegTest2
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16_NegTest2
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_WFC_NegTest5
//      Namespace:              Namespace_Neg2
//      WaveformTables:         WaveformTable0

TEST(WFC_NegTest2)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_NegTest2                         " << endl;
    cout << "---------------------------------------" << endl;

    Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP1_slot13_slot16_NegTest2", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(LoadedSites.GetLargestSite() == SITE_2); // Expecting two sites for this test.
    }

    UnitTestSetupObjects setupObjects("PatternSetup_WFC_NegTest5");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_WFC_NegTest5");
    UTL::PatternSetup pat_setup("PatternSetup_WFC_NegTest5");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_WFC_NegTest5");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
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
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false);  // Should fail due to use of the broken channels
        }
    }
    lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP1_slot13_slot16", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
        CHECK(LoadedSites.GetLargestSite() == SITE_2); // Expecting two sites for this test.
    }
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();
    if (wfc1.Valid()) {
        // Call the MP_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
        MP::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT, 1) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT, 1) == true);
        }
    } 
}

// ***************************************************************************** 
// WFC_PinModeNegTest
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_A_NegPinModes
//      Namespace:              NamespaceA
//      Patterns:               Pat_A_SE_All.uno
//      WaveformTables:         WaveformTable0

TEST(WFC_PinModeNegTest)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_PinModeNegTest                   " << endl;
    cout << "---------------------------------------" << endl;
    
    Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP1_slot13_slot16", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);

    UnitTestSetupObjects setupObjects("PatternSetup_A_NegPinModes", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_A_NegPinModes");
    UTL::PatternSetup pat_setup("PatternSetup_A_NegPinModes");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_NegPinModes");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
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
            // Invalid pin mode settings within __PinConfig block:
            // Drive:         None (all modes are supported by MP instrument)
            // Compare:       None (all modes are supported by MP instrument)
            // Termination:   HVTT, ActiveLoad, RLoad
            // Mux:           DualPin, QuadPin
            // Differential:  None (SE) on data port pins P<0..4>D9 (paired with P<0..4>D8)
            // Clock:         C0_Sync, C0_ASync, C1_Sync, C1_ASync, C2_Sync, C2_ASync, C3_Sync, C3_ASync
            // SrcSyncClkPin: 1. Multiple clock pins found
            //                2. Not specified (UTL_VOID - Invalid)
            //                3. Non-clock pin specified
            //                4. Multiple clocks but no native clock found
            //                5. Multiple clocks specified (internal vs external)
            //                6. Clocks on a different instrument board
            // WFC resolve should fail
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1) == false);
            // The following calls are irrelevant for the purpose of this test.
            // However, these calls exercise WFCompilerManagers' services
            WCM -> ProcessEvent(wfc_id, UTL_WFC_COMPILE_EVENT, 1);
            WCM -> ProcessEvent(wfc_id, UTL_WFC_EXECUTE_EVENT);
            // check active wfc
            CHECK(WCM -> GetActiveWFCompiler() == wfc);
            // sync to active sites
            WCM -> SyncToActiveSites();
        }
    }
}

// ***************************************************************************** 

TEST(WFC_IOSetMemoryTest_Min)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_IOSetMemoryTest - Min            " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("PatternSetup_A_IOSMapMin", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_A_IOSMapMin");
    UTL::PatternSetup pat_setup("PatternSetup_A_IOSMapMin");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_IOSMapMin");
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
                WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);         // needed to set ActiveWFCompiler
                char buff[1024];
                const char * patSetupName = "PatternSetup_A_IOSMapMin";
                sprintf(buff, "%s.debug_dump", patSetupName);
                FILE *fp = fopen(buff, "w");
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
                fclose(fp);

                // Resource Report
                FILE *save_stdout = stdout;
                sprintf(buff, "%s.resource_report", patSetupName);
                fp = fopen(buff, "w");
                if (fp != NULL) {
                    stdout = fp;        // redirect stdout
                    CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                    stdout = save_stdout;   // restore stdout
                    fclose(fp);
                    sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                    CHECK(system(buff) == 0);
                }

            }
        }
    }
}

TEST(WFC_IOSetMemoryTest_Max)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_IOSetMemoryTest - Max            " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("PatternSetup_A_IOSMapMax", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_A_IOSMapMax");
    UTL::PatternSetup pat_setup("PatternSetup_A_IOSMapMax");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_IOSMapMax");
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
                WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);         // needed to set ActiveWFCompiler
                char buff[1024];
                const char * patSetupName = "PatternSetup_A_IOSMapMax";
                sprintf(buff, "%s.debug_dump", patSetupName);
                FILE *fp = fopen(buff, "w");
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
                fclose(fp);

                // Resource Report
                FILE *save_stdout = stdout;
                sprintf(buff, "%s.resource_report", patSetupName);
                fp = fopen(buff, "w");
                if (fp != NULL) {
                    stdout = fp;        // redirect stdout
                    CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                    stdout = save_stdout;   // restore stdout
                    fclose(fp);
                    sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                    CHECK(system(buff) == 0);
                }

            }
        }
    }
}
TEST(WFC_IOSetMemoryTest_Mid)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_IOSetMemoryTest - Mid            " << endl;
    cout << "---------------------------------------" << endl;

    {
        UnitTestSetupObjects setupObjects("PatternSetup_A_1_IOSMapMid", "MaskTiming");
        CHECK(setupObjects.Valid());

        WFCNames.insert("PatternSetup_A_1_IOSMapMid");
        UTL::PatternSetup pat_setup("PatternSetup_A_1_IOSMapMid");
        CHECK(pat_setup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_1_IOSMapMid");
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
                    WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);         // needed to set ActiveWFCompiler
                    char buff[1024];
                    const char * patSetupName = "PatternSetup_A_1_IOSMapMid";
                    sprintf(buff, "%s.debug_dump", patSetupName);
                    FILE *fp = fopen(buff, "w");
                    CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
                    fclose(fp);

                    // Resource Report
                    FILE *save_stdout = stdout;
                    sprintf(buff, "%s.resource_report", patSetupName);
                    fp = fopen(buff, "w");
                    if (fp != NULL) {
                        stdout = fp;        // redirect stdout
                        CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                        stdout = save_stdout;   // restore stdout
                        fclose(fp);
                        sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                        CHECK(system(buff) == 0);
                    }
                    
                }
            }
        }
    }

    {
        UnitTestSetupObjects setupObjects("PatternSetup_A_2_IOSMapMid", "MaskTiming");
        CHECK(setupObjects.Valid());

        WFCNames.insert("PatternSetup_A_2_IOSMapMid");
        UTL::PatternSetup pat_setup2("PatternSetup_A_2_IOSMapMid");
        CHECK(pat_setup2.Valid());
        EVO_PatSetup *patsetup2 = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_2_IOSMapMid");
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
                    WCM -> ProcessEvent(wfc_id2, UTL_WFC_CARRY_EVENT, 0, 0);                // needed to set ActiveWFCompiler
                    char buff[1024];
                    const char * patSetupName = "PatternSetup_A_2_IOSMapMid";
                    sprintf(buff, "%s.debug_dump", patSetupName);
                    FILE *fp = fopen(buff, "w");
                    CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
                    fclose(fp);

                    // Resource Report
                    FILE *save_stdout = stdout;
                    sprintf(buff, "%s.resource_report", patSetupName);
                    fp = fopen(buff, "w");
                    if (fp != NULL) {
                        stdout = fp;        // redirect stdout
                        CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                        stdout = save_stdout;   // restore stdout
                        fclose(fp);
                        sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                        CHECK(system(buff) == 0);
                    }
                    
                }
            }
        }
    }

    {
        UnitTestSetupObjects setupObjects("PatternSetup_A_3_IOSMapMid", "MaskTiming");
        CHECK(setupObjects.Valid());

        WFCNames.insert("PatternSetup_A_3_IOSMapMid");
        UTL::PatternSetup pat_setup3("PatternSetup_A_3_IOSMapMid");
        CHECK(pat_setup3.Valid());
        EVO_PatSetup *patsetup3 = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_3_IOSMapMid");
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
                    WCM -> ProcessEvent(wfc_id3, UTL_WFC_CARRY_EVENT, 0, 0);                // needed to set ActiveWFCompiler
                    char buff[1024];
                    const char * patSetupName = "PatternSetup_A_3_IOSMapMid";
                    sprintf(buff, "%s.debug_dump", patSetupName);
                    FILE *fp = fopen(buff, "w");
                    CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
                    fclose(fp);

                    // Resource Report
                    FILE *save_stdout = stdout;
                    sprintf(buff, "%s.resource_report", patSetupName);
                    fp = fopen(buff, "w");
                    if (fp != NULL) {
                        stdout = fp;        // redirect stdout
                        CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                        stdout = save_stdout;   // restore stdout
                        fclose(fp);
                        sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                        CHECK(system(buff) == 0);
                    }
                    
                }
            }
        }
    }
}

TEST(WFC_IOSetMemoryTest_Compress)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_IOSetMemoryTest - Compress       " << endl;
    cout << "---------------------------------------" << endl;

    {
        UnitTestSetupObjects setupObjects("PatternSetup_A_1_IOSMapCompress", "MaskTiming");
        CHECK(setupObjects.Valid());

        WFCNames.insert("PatternSetup_A_1_IOSMapCompress");
        UTL::PatternSetup pat_setup("PatternSetup_A_1_IOSMapCompress");
        CHECK(pat_setup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_1_IOSMapCompress");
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
                    WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);         // needed to set ActiveWFCompiler
                    char buff[1024];
                    const char * patSetupName = "PatternSetup_A_1_IOSMapCompress";
                    sprintf(buff, "%s.debug_dump", patSetupName);
                    FILE *fp = fopen(buff, "w");
                    CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
                    fclose(fp);

                    // Resource Report
                    FILE *save_stdout = stdout;
                    sprintf(buff, "%s.resource_report", patSetupName);
                    fp = fopen(buff, "w");
                    if (fp != NULL) {
                        stdout = fp;        // redirect stdout
                        CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                        stdout = save_stdout;   // restore stdout
                        fclose(fp);
                        sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                        CHECK(system(buff) == 0);
                    }
                }
            }
        }
    }

    {
        UnitTestSetupObjects setupObjects("PatternSetup_A_2_IOSMapCompress", "MaskTiming");
        CHECK(setupObjects.Valid());

        WFCNames.insert("PatternSetup_A_2_IOSMapCompress");
        UTL::PatternSetup pat_setup2("PatternSetup_A_2_IOSMapCompress");
        CHECK(pat_setup2.Valid());
        EVO_PatSetup *patsetup2 = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_2_IOSMapCompress");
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
                    WCM -> ProcessEvent(wfc_id2, UTL_WFC_CARRY_EVENT, 0, 0);                // needed to set ActiveWFCompiler
                    char buff[1024];
                    const char * patSetupName = "PatternSetup_A_2_IOSMapCompress";
                    sprintf(buff, "%s.debug_dump", patSetupName);
                    FILE *fp = fopen(buff, "w");
                    CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
                    fclose(fp);

                    // Resource Report
                    FILE *save_stdout = stdout;
                    sprintf(buff, "%s.resource_report", patSetupName);
                    fp = fopen(buff, "w");
                    if (fp != NULL) {
                        stdout = fp;        // redirect stdout
                        CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                        stdout = save_stdout;   // restore stdout
                        fclose(fp);
                        sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                        CHECK(system(buff) == 0);
                    }
                }
            }
        }
    }

    {
        UnitTestSetupObjects setupObjects("PatternSetup_A_3_IOSMapCompress", "MaskTiming");
        CHECK(setupObjects.Valid());

        WFCNames.insert("PatternSetup_A_3_IOSMapCompress");
        UTL::PatternSetup pat_setup3("PatternSetup_A_3_IOSMapCompress");
        CHECK(pat_setup3.Valid());
        EVO_PatSetup *patsetup3 = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_3_IOSMapCompress");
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
                    WCM -> ProcessEvent(wfc_id3, UTL_WFC_CARRY_EVENT, 0, 0);                // needed to set ActiveWFCompiler
                    char buff[1024];
                    const char * patSetupName = "PatternSetup_A_3_IOSMapCompress";
                    sprintf(buff, "%s.debug_dump", patSetupName);
                    FILE *fp = fopen(buff, "w");
                    CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
                    fclose(fp);

                    // Resource Report
                    FILE *save_stdout = stdout;
                    sprintf(buff, "%s.resource_report", patSetupName);
                    fp = fopen(buff, "w");
                    if (fp != NULL) {
                        stdout = fp;        // redirect stdout
                        CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                        stdout = save_stdout;   // restore stdout
                        fclose(fp);
                        sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                        CHECK(system(buff) == 0);
                    }
                }
            }
        }
    }
}


TEST(WFC_IOSetMemoryTest_OverLoad)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_IOSetMemoryTest - OverLoad       " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("PatternSetup_A_IOSMapMaxPlusOne", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_A_IOSMapMaxPlusOne");
    UTL::PatternSetup pat_setup("PatternSetup_A_IOSMapMaxPlusOne");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_IOSMapMaxPlusOne");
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
                WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);         // needed to set ActiveWFCompiler
                char buff[1024];
                const char * patSetupName = "PatternSetup_A_IOSMapMaxPlusOne";
                sprintf(buff, "%s.debug_dump", patSetupName);
                FILE *fp = fopen(buff, "w");
                CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
                fclose(fp);

                // Resource Report
                FILE *save_stdout = stdout;
                sprintf(buff, "%s.resource_report", patSetupName);
                fp = fopen(buff, "w");
                if (fp != NULL) {
                    stdout = fp;        // redirect stdout
                    CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                    stdout = save_stdout;   // restore stdout
                    fclose(fp);
                    sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                    CHECK(system(buff) == 0);
                }

            }
        }
    }
}

TEST(WFC_IOSetMemoryTest_MultiOverLoad)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_IOSetMemoryTest - MultiOverLoad  " << endl;
    cout << "---------------------------------------" << endl;

    {
        UnitTestSetupObjects setupObjects("PatternSetup_A_1_IOSMapMultiOverLoad", "MaskTiming");
        CHECK(setupObjects.Valid());

        WFCNames.insert("PatternSetup_A_1_IOSMapMultiOverLoad");
        UTL::PatternSetup pat_setup("PatternSetup_A_1_IOSMapMultiOverLoad");
        CHECK(pat_setup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_1_IOSMapMultiOverLoad");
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
                    WCM -> ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT, 0, 0);         // needed to set ActiveWFCompiler
                    char buff[1024];
                    const char * patSetupName = "PatternSetup_A_1_IOSMapMultiOverLoad";
                    sprintf(buff, "%s.debug_dump", patSetupName);
                    FILE *fp = fopen(buff, "w");
                    CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
                    fclose(fp);

                    // Resource Report
                    FILE *save_stdout = stdout;
                    sprintf(buff, "%s.resource_report", patSetupName);
                    fp = fopen(buff, "w");
                    if (fp != NULL) {
                        stdout = fp;        // redirect stdout
                        CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                        stdout = save_stdout;   // restore stdout
                        fclose(fp);
                        sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                        CHECK(system(buff) == 0);
                    }
                }
            }
        }
    }

    {
        UnitTestSetupObjects setupObjects("PatternSetup_A_2_IOSMapMultiOverLoad", "MaskTiming");
        CHECK(setupObjects.Valid());

        WFCNames.insert("PatternSetup_A_2_IOSMapMultiOverLoad");
        UTL::PatternSetup pat_setup2("PatternSetup_A_2_IOSMapMultiOverLoad");
        CHECK(pat_setup2.Valid());
        EVO_PatSetup *patsetup2 = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_2_IOSMapMultiOverLoad");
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
                    WCM -> ProcessEvent(wfc_id2, UTL_WFC_CARRY_EVENT, 0, 0);                // needed to set ActiveWFCompiler
                    char buff[1024];
                    const char * patSetupName = "PatternSetup_A_2_IOSMapMultiOverLoad";
                    sprintf(buff, "%s.debug_dump", patSetupName);
                    FILE *fp = fopen(buff, "w");
                    CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
                    fclose(fp);

                    // Resource Report
                    FILE *save_stdout = stdout;
                    sprintf(buff, "%s.resource_report", patSetupName);
                    fp = fopen(buff, "w");
                    if (fp != NULL) {
                        stdout = fp;        // redirect stdout
                        CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                        stdout = save_stdout;   // restore stdout
                        fclose(fp);
                        sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                        CHECK(system(buff) == 0);
                    }
                }
            }
        }
    }

    {

        UnitTestSetupObjects setupObjects("PatternSetup_A_3_IOSMapMultiOverLoad", "MaskTiming");
        CHECK(setupObjects.Valid());

        WFCNames.insert("PatternSetup_A_3_IOSMapMultiOverLoad");
        UTL::PatternSetup pat_setup3("PatternSetup_A_3_IOSMapMultiOverLoad");
        CHECK(pat_setup3.Valid());
        EVO_PatSetup *patsetup3 = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_3_IOSMapMultiOverLoad");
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
                    WCM -> ProcessEvent(wfc_id3, UTL_WFC_CARRY_EVENT, 0, 0);                // needed to set ActiveWFCompiler
                    char buff[1024];
                    const char * patSetupName = "PatternSetup_A_3_IOSMapMultiOverLoad";
                    sprintf(buff, "%s.debug_dump", patSetupName);
                    FILE *fp = fopen(buff, "w");
                    CHECK(wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp)) == true);
                    fclose(fp);

                    // Resource Report
                    FILE *save_stdout = stdout;
                    sprintf(buff, "%s.resource_report", patSetupName);
                    fp = fopen(buff, "w");
                    if (fp != NULL) {
                        stdout = fp;        // redirect stdout
                        CHECK(wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0));
                        stdout = save_stdout;   // restore stdout
                        fclose(fp);
                        sprintf(buff, "diff -q %s_ResourceReport.gold %s.resource_report", patSetupName, patSetupName);
                        CHECK(system(buff) == 0);
                    }
                }
            }
        }
    }
}

TEST(DIGTest0Neg)
{
    cout << "---------------------------------------" << endl;
    cout << "  DIGTest0 (Negative)                  " << endl;
    cout << "---------------------------------------" << endl;

    {
        UnitTestSetupObjects setupObjects("PatternSetup_A_SE", "Mask1066Timing");
        CHECK(setupObjects.Valid());

        UTL::PatternSetup setup1("PatternSetup_A_SE");
        CHECK(setup1.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_SE");
        CHECK(patsetup != NULL);
        if (patsetup != NULL) {
            ((BaseSymbol *)patsetup) -> Execute();                 // will ready generic WFCompiler - needed because this is an SUT
            UTL_GateModelDriverCalls(false);
            patsetup -> LoadTiming();
            UTL_GateModelDriverCalls(true);
        }
    }
    {
        UnitTestSetupObjects setupObjects("PatternSetup_A_SE", "Mask800Timing");
        CHECK(setupObjects.Valid());

        UTL::PatternSetup setup1("PatternSetup_A_SE");
        CHECK(setup1.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_A_SE");
        CHECK(patsetup != NULL);
        if (patsetup != NULL) {
            ((BaseSymbol *)patsetup) -> Execute();                 // will ready generic WFCompiler - needed because this is an SUT
            UTL_GateModelDriverCalls(false);
            patsetup -> LoadTiming();
            UTL_GateModelDriverCalls(true);
        }
    }
}

// ***************************************************************************** 
// WFC_XORMapAModeTest
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_STDXORMapA
//      Namespace:              STDXORNamespace
//      Patterns:               Pat_STDXOR.uno
//      WaveformTables:         WaveformTable_STDXOR

TEST(WFC_XORMapAModeTest)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_XORMapAModeTest                   " << endl;
    cout << "---------------------------------------" << endl;
    
    Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP1_slot13_slot16", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);

    UnitTestSetupObjects setupObjects("PatternSetup_STDXORMapA", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_STDXORMapA");
    UTL::PatternSetup pat_setup("PatternSetup_STDXORMapA");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_STDXORMapA");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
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
        }
    }
}

// ***************************************************************************** 
// WFC_XORMapBModeTest
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
//      AliasMaps:              LTXC_MPMap
//      Waveforms:              LTXC_MPFormats
//      PatternSetup:           PatternSetup_STDXORMapB
//      Namespace:              STDXORNamespace
//      Patterns:               Pat_STDXOR.uno
//      WaveformTables:         WaveformTable_STDXOR

TEST(WFC_XORMapBModeTest)
{
    cout << "---------------------------------------" << endl;
    cout << "  WFC_XORMapBModeTest                   " << endl;
    cout << "---------------------------------------" << endl;
    
    Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP1_slot13_slot16", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);

    UnitTestSetupObjects setupObjects("PatternSetup_STDXORMapB", "MaskTiming");
    CHECK(setupObjects.Valid());

    WFCNames.insert("PatternSetup_STDXORMapB");
    UTL::PatternSetup pat_setup("PatternSetup_STDXORMapB");
    CHECK(pat_setup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("PatternSetup_STDXORMapB");
    CHECK(patsetup != NULL);
    if (patsetup != NULL)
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
        }
    }
}


static void DumpTranslationTables()
{
    MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
    FILE *fp = fopen("MP_DriveTransTable.debug_dump", "w");
    if (fp != NULL) {
        WCM -> DumpTranslationTable(false, fp, 0);
        fclose(fp);
    }
    fp = fopen("MP_CompareTransTable.debug_dump", "w");
    if (fp != NULL) {
        WCM -> DumpTranslationTable(true, fp, 0);
        fclose(fp);
    }
}

const int NumTTDrive = 3;
const int NumTTCompare = 4;

TEST(TranslationTable)
{
    cout << "---------------------------------------" << endl;
    cout << "  TranslationTableTest                 " << endl;
    cout << "---------------------------------------" << endl;

    int hwtype = FindMPHardwareType();
    CHECK(hwtype >= 0);
    if (hwtype >= 0) {
        MP::WFCompilerManager *WCM = MP::WFCompilerManager::Instance();
        const UTL_WaveformLib *drv_table = WCM -> GetTranslationTable(UTL_DriveWFType);
        CHECK(drv_table != NULL);
        int num_drv_table = drv_table -> GetNumWaveforms();
        CHECK(num_drv_table == NumTTDrive);

        const UTL_WaveformLib *cmp_table = WCM -> GetTranslationTable(UTL_CompareWFType);
        CHECK(cmp_table != NULL);
        int num_cmp_table = cmp_table -> GetNumWaveforms();
        CHECK(num_cmp_table == NumTTCompare);
    }
    DumpTranslationTables();
}

// *****************************************************************************
// PgidToSigID test
//      Adapterboard:           AdapterBoard_MP1_slot13_slot16
// 	Adapterboard:		Pins12
//
//      Toggles between a 168-pin adapterboard and a 12-pin adapterboard and
//      ensures that signal ID's are reused for the PgidToSignalIdVector

TEST(PgidToSigIDTest)
{
    cout << "---------------------------------------" << endl;
    cout << "  PgidToSigIDTest                      " << endl;
    cout << "---------------------------------------" << endl;

    Loadboard* lb_orig = (Loadboard *)TR_FindSymbol("AdapterBoard_MP1_slot13_slot16", EV_LOADBOARD);
    Loadboard* lb_small = (Loadboard *)TR_FindSymbol("Pins12", EV_LOADBOARD);
    MP::RsrcAllocManager *ram = MP::RsrcAllocManager::Instance();
    std::vector<int> PgidToSigIdVec = ram -> GetPgidToSignalIdVector();

    // Toggle loadboards, make sure signal ids are being reused
    for (int lb_iter = 0; lb_iter < 100; lb_iter++) {
        if ((lb_iter % 2) == 0) {
            if (lb_small != NULL)
                EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb_small );
            PgidToSigIdVec = ram -> GetPgidToSignalIdVector();
            CHECK(PgidToSigIdVec.size() == 13);
            for (int it0 = 0; it0 < 13; it0++)
                CHECK(PgidToSigIdVec[it0] == (it0 - 1));
        }
        else {
            if (lb_orig != NULL)
                EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb_orig );
            PgidToSigIdVec = ram -> GetPgidToSignalIdVector();
            CHECK(PgidToSigIdVec.size() == 169);
            for (int it1 = 0; it1 < PgidToSigIdVec.size(); it1++)
                CHECK(PgidToSigIdVec[it1] < 169);
        }
    }

    // Set loadboard back to original
    if (lb_orig != NULL)
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb_orig );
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

// ***************************************************************************** 
bool SetupForTests()
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    {
        SharedMemory::lock shmLock;
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard_MP1_slot13_slot16", EV_LOADBOARD);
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
    CompilePatterns("MP_WFCompiler.una", "MP", "-subr");
    EVM_PinModes::InitializeEnum();
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("MP_WFCompiler.una", PresetupPattern, SetupForTests);



