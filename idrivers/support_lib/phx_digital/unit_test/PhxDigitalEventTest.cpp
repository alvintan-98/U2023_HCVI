////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  PatSetupSupportTest.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>

#include <unit_test/LtxSutMacros.h>
#include <UTL_ModelInterface.h>
#include "map"
#include "vector"
#include "GX1CalApplicator.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "phx_digital/phx_event_folder_manager.h"
#include "PHX_GX1.h"
#include "PHX_MP1.h"
#include "DPIN96.h"
#include "THCTL.h"
#include "UTLDigitalSupport.h"
#include <stdexcept>
#include "VarInternals.h"
#include "UTLProgramSection.h"
#include "dev/UTLProgramSectionSupport.h"


using namespace std;
using namespace UTL;
using namespace LTXC;
// using namespace LTXC::PHX_GX1::SEG1::STG;
// using namespace LTXC::PHX_GX1::SEG1::PE;

// ***************************************************************************** 
// PhxDigitalEventTest.ut
// This unit test is designed to verify aspects of the Phoenix event folder subsystem.
// ***************************************************************************** 

const char *SetupNames[] = {
    "DPPatSetup1",
    "MPPatSetup1",
    "MixPatSetup2",
    "MTDPatSetup1",
    "GX1SingleSeg",
    "GX1MultiSeg",
};
const char *ExecSetupNames[] = {
    "DPPatSetup1",
    "MPPatSetup1",
    "MixPatSetup2",
    "MTDPatSetup1",
    "GX1SingleSeg",
    "GX1MultiSeg",
};
static bool EnaGroup1 = true;
static bool EnaGroup2 = true;
static bool EnaGroup1Neg = false;

// ***************************************************************************** 
enum BdTypeEnum {
    BT_UNKNOWN = 0,
    BT_MP1 = 1,
    BT_GX1 = 2,
    BT_DPIN = 3
};

struct seg_info_t {
    int Slot;
    int Seg;
    Core::Resource Res;
    int BdType;                 // 0 = undefined, 1 = MP1, 2 = GX1, 3 = DPIN96

    seg_info_t() : Slot(-1), Seg(0), Res(), BdType(0) {}
};

static const char *BdTypeName(int type)
{
    switch(type) {
        case BT_MP1:            return "MP1";
        case BT_GX1:            return "GX1";
        case BT_DPIN:           return "DPIN";
        default:
             break;
    }
    return "Unknown";
}

static void CalcSegInfo(const PinML &pins, std::map<int, seg_info_t> &seg_info)
{
    seg_info.clear();
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::GetResourceManager();
    int gx1_hwtype = RM -> GetHardwareType(UTL_PHX_HWTYPE_GX1);
    int gx1_256_hwtype = RM -> GetHardwareType(UTL_PHX_HWTYPE_GX1_256);
    int mp1_hwtype = RM -> GetHardwareType("MP1");
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        if ((*it1).GetResource() >= 0) {
            Core::Resource res((*it1).GetTesterBusResourceItem());
            if (res.any()) {
                int uid = res.currRegisterBus() -> getUid();
                if (seg_info.find(uid) == seg_info.end()) {             // only need one instance per segment
                    int hwtype = (*it1).GetHardwareType();
                    if (hwtype == mp1_hwtype) {
                        seg_info[uid].Slot = (*it1).GetBoardSlot();
                        seg_info[uid].Seg = 1;
                        seg_info[uid].Res = res;
                        seg_info[uid].BdType = BT_MP1;
                    }
                    else if ((hwtype == gx1_hwtype) || (hwtype == gx1_256_hwtype)) {
                        seg_info[uid].Slot = (*it1).GetBoardSlot();
                        seg_info[uid].Seg = ((*it1).GetBoardChannel() / 64) + 1;
                        seg_info[uid].Res = res;
                        seg_info[uid].BdType = BT_GX1;
                    }
                    else {
                        seg_info[uid].Slot = (*it1).GetBoardSlot();
                        seg_info[uid].Seg = 1;
                        seg_info[uid].Res = res;
                        seg_info[uid].BdType = BT_DPIN;
                    }
                }
            }
        }
    }
}

static bool gx_test_fail_regs(const PinML &pins, bool is_hwms)
{
    // The fail bus is composed of an array of 20 crosspoint definitions on the THTCL to interconnect
    // the board slots per IMA and a failbus definition on each board to select 1 of 4 possible fail
    // busses of which the lower 2 become F0 and F1 (respectively) and the upper 2 loop back on themselves.
    // The THTCL registers are F0_MASK0,F0_MASK1,F1_MASK0,F1_MASK1 and the Stinger register is EFAILXP.
    // The order of usage of the F0 and F1 is not important so this code must allow for each external
    // fail connection to be on either F0 or F1.
    bool status = true;
    std::map<int, seg_info_t> seg_info;
    CalcSegInfo(pins, seg_info);
    if (seg_info.size() > 0) {
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        // Collect segment groups. This is done intentionlly by slot and channel so the mapping is fully verified
        // from the perspective of the PatternSetup.
        std::map<int, seg_info_t>::iterator it1;
        std::set<int> slots;
        std::set<int> dp_slots;
        std::map<int, std::map<int, std::set<int> > > fail_map;
        for (it1 = seg_info.begin(); it1 != seg_info.end(); ++it1) {
            fail_map[NO_SITES][it1 -> second.Slot].insert(it1 -> second.Seg);
            slots.insert(it1 -> second.Slot);
            if (it1 -> second.BdType == BT_DPIN) {
                dp_slots.insert(it1 -> second.Slot);
                fail_map[NO_SITES][it1 -> second.Slot].insert(it1 -> second.Seg + 1);
            }
         }
        // Read the registers, per slot there is 4 on THTCL and 1 on Stinger
        std::map<int, std::vector<unsigned int> > reg_info;
        for (it1 = seg_info.begin(); it1 != seg_info.end(); ++it1) {
            int slot = it1 -> second.Slot;
            if (reg_info.find(slot) == reg_info.end()) {
                std::vector<unsigned int> &regs = reg_info[slot];
                regs.resize(5);
                std::stringstream slot_str;
                slot_str<<"EVSIMA0_SLOT"<<slot;
                Core::Resource res(slot_str.str().c_str());
                reg.setResource(res);
                regs[0] = reg.read(THCTL::SEG1::EVS::F0_MASK0);
                regs[1] = reg.read(THCTL::SEG1::EVS::F0_MASK1);
                regs[2] = reg.read(THCTL::SEG1::EVS::F1_MASK0);
                regs[3] = reg.read(THCTL::SEG1::EVS::F1_MASK1);
                if (it1 -> second.BdType == BT_GX1) {
                    reg.setRegisterBus(it1 -> second.Res.getInstrument().getRegisterBusByIndex(0));
                    regs[4] = reg.read(PHX_GX1::SEG0::CPIN4::EFAILXP);
                }
                else if (it1 -> second.BdType == BT_DPIN)
                    regs[4] = 0x201;    // seg 1 on sequential fail, seg2 on single cycle fail
                else
                    regs[4] = 1;        // seg 1 on first fail bus
// fprintf(stdout, "Slot %d: F0_MASK0:3 = 0x%08X, 0x%08X, 0x%08X, 0x%08X: EFAILXP = 0x%08X\n", slot, regs[0], regs[1], regs[2], regs[3], regs[4]);
            }
        }

        std::set<int>::iterator it2;
        std::map<int, std::vector<unsigned int> > slot_fmask;
        for (std::map<int, std::map<int, std::set<int> > >::iterator itsite = fail_map.begin(); itsite != fail_map.end(); ++itsite) {
            int site = itsite -> first;
            std::vector<unsigned int> fmask(2, 0);
            std::map<int, std::set<int> >::iterator itslot;
            for (itslot = itsite -> second.begin(); itslot != itsite -> second.end(); ++itslot) {
                int slot = itslot -> first;
                std::vector<bool> fbus_used(4, false);
                int fbus = -1;
                std::vector<unsigned int> &regs = reg_info[slot];
                for (it2 = itslot -> second.begin(); it2 != itslot -> second.end(); ++it2) {
                    int seg = *it2 - 1;
                    int seg_fbus = -1;
                    for (int ii = 0; ii < 4; ii++) {
                        if (regs[4] & (1 << ((ii * 8) + seg))) {
                            if (fbus < 0)
                                fbus = ii;
                            else if (ii < 2)
                                fmask[ii] |= (1 << slot);
                            if (seg_fbus < 0)
                                seg_fbus = ii;
                            else if (seg_fbus != ii) {
                                fprintf(stdout, "site %d, slot %d, segment %d programmed for f%d and f%d\n", site, slot, seg, seg_fbus, ii);
                                status = false;
                            }
                        }
                    }
                }
                if (fbus < 0) {
                    fprintf(stdout, "site %d, slot %d, no fail bus found in fail matrix\n", site, slot);
                    status = false;
                }
                else if (fbus_used[fbus]) {
                    fprintf(stdout, "site %d, slot %d, fbus %d already used by another site\n", site, slot, fbus);
                    status = false;
                }
                else {
                    fbus_used[fbus] = true;
                    if (fbus < 2)
                        fmask[fbus] |= (1 << slot);
                }
            }
            for (itslot = itsite -> second.begin(); itslot != itsite -> second.end(); ++itslot) {
                int slot = itslot -> first;
                int slot_mask = 1 << slot;
                if (fmask[0] & slot_mask) {
                    if (slot_fmask[slot].size() < 4)
                        slot_fmask[slot].resize(4, 0);
                    slot_fmask[slot][0] |= fmask[0];
                }
                if (fmask[1] & slot_mask) {
                    if (slot_fmask[slot].size() < 4)
                        slot_fmask[slot].resize(4, 0);
                    slot_fmask[slot][3] |= fmask[1];;
                }
            }
        }
        for (it2 = slots.begin(); it2 != slots.end(); ++it2) {
            int slot = *it2;
            if (slot_fmask.find(slot) != slot_fmask.end()) {                // fmask will be empty if only loopback is used (F2 or F3)
                std::vector<unsigned int> &regs = reg_info[*it2];
                for (int ii = 0; ii < 4; ii++) {
// fprintf(stdout, "            slot %d - F%d_MASK%d 0x%08X (0x%08X)\n", *it2, (ii >> 1) & 1, ii & 1, regs[ii], slot_fmask[*it2][ii]);
                    if (regs[ii] != slot_fmask[*it2][ii]) {
                        fprintf(stdout, "slot %d - F%d_MASK%d 0x%08X (0x%08X)\n", *it2, (ii >> 1) & 1, ii & 1, regs[ii], slot_fmask[*it2][ii]);
                        status = false;
                    }
                }
            }
        }
    }
    return status;
}

static UTLProgramSection gx_dig_prog_sec, gx_test_group_sec;

static bool CheckFailInterconnect(int patsetup_id, bool gated_on = true)
{
    bool status = true;
    if (gx_dig_prog_sec.Valid() == false) {
        gx_dig_prog_sec.AllocId();
        gx_dig_prog_sec.AddAdditionalUsage();
        gx_dig_prog_sec.SetType(UTLProgramSection::PST_DigitalSetup);
    }
    gx_dig_prog_sec.SetIParam ("DigitalDomainId", patsetup_id);
    if (gx_test_group_sec.Valid() == false) {
        gx_test_group_sec.AllocId();
        gx_test_group_sec.AddAdditionalUsage();
        gx_test_group_sec.SetType(UTLProgramSection::PST_TestGroup);
        gx_test_group_sec.AddSubSection(gx_dig_prog_sec);
    }
    if (gated_on)
        UTL_GateModelDriverCalls(false);
    UTL_ProgramSectionPropertyEvent(UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, gx_dig_prog_sec.GetId());
    UTL_ProgramSectionPropertyEvent(UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, gx_test_group_sec.GetId());
    UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_SET_CONTEXT_EVENT, gx_test_group_sec.GetId(), true);

    UTLDigitalSetupSupport dig(patsetup_id);
    if (dig.Valid() == false)
        status = false;
    if (dig.HasHardwareMultisite()) {
        if (gx_test_fail_regs(dig.GetPins(), true) == false)            // by default, HWMS should be PerSiteFail mode
            status = false;
        PhxEventFolderMgr *eventMgr = PhxEventFolderMgr::Instance();
        if (eventMgr -> SetFolderFailType(PhxEventFolderMgr::GlobalFail) == false)      // switch to GlobalFail mode
            status = false;
        if (gx_test_fail_regs(dig.GetPins(), false) == false)
            status = false;
    }
    else if (gx_test_fail_regs(dig.GetPins(), false) == false)
        status = false;
    if (gated_on)
        UTL_GateModelDriverCalls(true);
    return status;
}

static void ClearFailInterconnect(bool gated_on = true)
{
    if (gated_on)
        UTL_GateModelDriverCalls(false);
    if (gx_test_group_sec.Valid())
        UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_RELEASE_CONTEXT_EVENT, gx_test_group_sec.GetId(), true);
    if (gated_on)
        UTL_GateModelDriverCalls(true);
}

static bool ClearEventSetup(const char *ExecSetupName, const PinML &pins, unsigned int num_slices, bool hasGX = false)
{
    bool status = true;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    std::map<int, seg_info_t> seg_info;
    CalcSegInfo(pins, seg_info);
    if (seg_info.size() > 0) {
        int seg_index = 0;
        for (std::map<int, seg_info_t>::iterator it1 = seg_info.begin(); it1 != seg_info.end(); ++it1, ++seg_index) {
            reg.setResource(it1 -> second.Res);
            switch(it1 -> second.BdType) {
                case BT_MP1: {
                        reg.setRegisterBus(it1 -> second.Res.getInstrument().getRegisterBusByName("Seg1"));
                        unsigned int moon_val = (reg.read(LTXC::PHX_MP1::SEG1::PAT::TGEN_MOON_REF50_CNT) & LTXC::PHX_MP1::SEG1::PAT::TGEN_MOON_REF50_CNT_CVAL) + seg_index;
                        reg.write(LTXC::PHX_MP1::SEG1::PAT::TGEN_MOON_REF50_CNT, LTXC::PHX_MP1::SEG1::PAT::TGEN_MOON_REF50_CNT_CVAL_WE | ((~moon_val) & LTXC::PHX_MP1::SEG1::PAT::TGEN_MOON_REF50_CNT_CVAL));
// std::cout << "Reset MP1  ExecSetupName: " << ExecSetupName << ", Slot: " << it1 -> second.Slot << ", Seg : " << it1 -> second.Seg << ", moon_val : " << ((~moon_val) & LTXC::PHX_MP1::SEG1::PAT::TGEN_MOON_REF50_CNT_CVAL) << std::endl;
                    }
                    break;
                case BT_GX1: {
                        unsigned int moon_val = (reg.read(LTXC::PHX_GX1::SEG1::STG::MOON_REF50_CNT) & LTXC::PHX_GX1::SEG1::STG::MOON_REF50_CNT_CVAL) + seg_index;
                        reg.write(LTXC::PHX_GX1::SEG1::STG::MOON_REF50_CNT, LTXC::PHX_GX1::SEG1::STG::MOON_REF50_CNT_CVAL_WE | ((~moon_val) & LTXC::PHX_GX1::SEG1::STG::MOON_REF50_CNT_CVAL));
// std::cout << "Reset GX1  ExecSetupName: " << ExecSetupName << ", Slot: " << it1 -> second.Slot << ", Seg : " << it1 -> second.Seg << ", moon_val : " << ((~moon_val) & LTXC::PHX_GX1::SEG1::STG::MOON_REF50_CNT_CVAL) << std::endl;
                    }
                    break;
                case BT_DPIN: {
                        reg.setRegisterBus(it1 -> second.Res.getInstrument().getRegisterBusByName("Seg1"));
                        unsigned int moon_val = (reg.read(LTXC::PHX_DPIN96::SEG1::CPID::MOON_CTL) & LTXC::PHX_DPIN96::SEG1::CPID::MOON_CTL_CVAL) + seg_index;
                        reg.write(LTXC::PHX_DPIN96::SEG1::CPID::MOON_CTL, LTXC::PHX_DPIN96::SEG1::CPID::MOON_CTL_CVAL_WE | ((~moon_val) & LTXC::PHX_DPIN96::SEG1::CPID::MOON_CTL_CVAL));
// std::cout << "Reset DPIN ExecSetupName: " << ExecSetupName << ", Slot: " << it1 -> second.Slot << ", Seg : " << it1 -> second.Seg << ", moon_val : " << ((~moon_val) & LTXC::PHX_DPIN96::SEG1::CPID::MOON_CTL_CVAL) << std::endl;
                    }
                    break;
                default:
                    break;
            }
        }
    }
    return status;
}

static bool CheckEventSetup(const char *ExecSetupName, const PinML &pins, unsigned int num_slices, bool hasGX = false)
{
    bool status = true;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    std::map<int, seg_info_t> seg_info;
    CalcSegInfo(pins, seg_info);
    if (seg_info.size() > 0) {
        std::vector<unsigned int> frame_msk(64, 0);
        Core::Resource moon_res("UTL_MoonAlign_Needed");
        Core::Resource frame_res("UTL_FRAME_CAPABLE");
        unsigned int bd_mask = 0, moon_period = 0, gx_bd_mask = 0;
        unsigned int res_expect = (num_slices > 1) ? 0 : 1;
        for (std::map<int, seg_info_t>::iterator it1 = seg_info.begin(); it1 != seg_info.end(); ++it1) {
            reg.setResource(it1 -> second.Res);
            unsigned int resume_csr_val = 0;
            switch(it1 -> second.BdType) {
                case BT_MP1: {
                        reg.setRegisterBus(it1 -> second.Res.getInstrument().getRegisterBusByName("Seg1"));
                        resume_csr_val = reg.read(LTXC::PHX_MP1::SEG1::PAT::RESUME_CSR) & 1;
                        unsigned int moon_val = ((reg.read(LTXC::PHX_MP1::SEG1::PAT::TGEN_MOON_REF50_CNT) & LTXC::PHX_MP1::SEG1::PAT::TGEN_MOON_REF50_CNT_CVAL) + 1) * 10;
                        if (moon_period == 0)
                            moon_period = moon_val;
                        else if (moon_val != moon_period) {
                            fprintf(stdout, "Slot %d, MP1: Moon Period %d (%d)\n", it1 -> second.Slot, moon_val, moon_period);
                            status = false;
                        }
                        bd_mask |= (1 << it1 -> second.Slot);
// std::cout << "Check MP1  ExecSetupName: " << ExecSetupName << ", Slot: " << it1 -> second.Slot << ", Seg : " << it1 -> second.Seg << ", moon_val : " << moon_val << std::endl;
                    }
                    break;
                case BT_GX1: {
                        resume_csr_val = reg.read(LTXC::PHX_GX1::SEG1::STG::RESUME_CSR) & LTXC::PHX_GX1::SEG1::STG::RESUME_CSR_MOON;
                        unsigned int moon_val = ((reg.read(LTXC::PHX_GX1::SEG1::STG::MOON_REF50_CNT) & LTXC::PHX_GX1::SEG1::STG::MOON_REF50_CNT_CVAL) + 1) * 10;
                        if (moon_period == 0)
                            moon_period = moon_val;
                        else if (moon_val != moon_period) {
                            fprintf(stdout, "Slot %d, Seg %d, GX1: Moon Period %d (%d)\n", it1 -> second.Slot, it1 -> second.Seg, moon_val, moon_period);
                            status = false;
                        }
                        unsigned int pat_st_val = reg.read(LTXC::PHX_GX1::SEG1::STG::PAT_START_CSR) & LTXC::PHX_GX1::SEG1::STG::PAT_START_CSR_MOON;
                        if (pat_st_val != LTXC::PHX_GX1::SEG1::STG::PAT_START_CSR_MOON) {
                            fprintf(stdout, "Slot %d, Seg %d, GX1: PAT_START_CSR = 0x%08X (0x%08X)\n", it1 -> second.Slot, it1 -> second.Seg, pat_st_val, LTXC::PHX_GX1::SEG1::STG::PAT_START_CSR_MOON);
                            status = false;
                        }
                        bd_mask |= (1 << it1 -> second.Slot);
                        gx_bd_mask |= (1 << it1 -> second.Slot);
// std::cout << "Check GX1  ExecSetupName: " << ExecSetupName << ", Slot: " << it1 -> second.Slot << ", Seg : " << it1 -> second.Seg << ", moon_val : " << moon_val << std::endl;
                    }
                    break;
                case BT_DPIN: {
                        reg.setRegisterBus(it1 -> second.Res.getInstrument().getRegisterBusByName("Seg1"));
                        resume_csr_val = reg.read(LTXC::PHX_DPIN96::SEG1::CPID::RESUME_CSR) & 1; 
                        unsigned int moon_val = ((reg.read(LTXC::PHX_DPIN96::SEG1::CPID::MOON_CTL) & LTXC::PHX_DPIN96::SEG1::CPID::MOON_CTL_CVAL) + 1) * 10;
                        if (moon_period == 0)
                            moon_period = moon_val;
                        else if (moon_val != moon_period) {
                            fprintf(stdout, "Slot %d, DPIN96: Moon Period %d (%d)\n", it1 -> second.Slot, moon_val, moon_period);
                            status = false;
                        }
                        unsigned int diatrg_val = reg.read(LTXC::PHX_DPIN96::SEG1::CPID::DIATRGDLY) & LTXC::PHX_DPIN96::SEG1::CPID::DIATRGDLY_PAT_SEL;
                        if (diatrg_val != LTXC::PHX_DPIN96::SEG1::CPID::DIATRGDLY_PAT_SEL) {
                            fprintf(stdout, "Slot %d, DPIN96: DIATRGDLY = 0x%08X (0x%08X)\n", it1 -> second.Slot, diatrg_val, LTXC::PHX_DPIN96::SEG1::CPID::DIATRGDLY_PAT_SEL);
                            status = false;
                        }
                        bd_mask |= (1 << it1 -> second.Slot);
// std::cout << "Check DPIN ExecSetupName: " << ExecSetupName << ", Slot: " << it1 -> second.Slot << ", Seg : " << it1 -> second.Seg << ", moon_val : " << moon_val << std::endl;
                    }
                    break;
                default:
                    break;
            }
            if (resume_csr_val != res_expect) {
                fprintf(stdout, "Slot %d, Seg %d: BdType %s: RESUME_CSR 0x%08X (0x%08X)\n", it1 -> second.Slot, it1 -> second.Seg, BdTypeName(it1 -> second.BdType), resume_csr_val, res_expect);
                status = false;
            }
            if (moon_res.hasIntersect(it1 -> second.Res) == false) {
                cout << "Slot " << it1 -> second.Slot << ", Seg " << it1 -> second.Seg << ": Resource " << it1 -> second.Res << " not in UTL_MoonAlign_Needed (" << moon_res << ")" << endl;
                status = false;
            }
            if (frame_res.hasIntersect(it1 -> second.Res) == false) {
                cout << "Slot " << it1 -> second.Slot << ", Seg " << it1 -> second.Seg << ": Resource " << it1 -> second.Res << " UTL_FRAME_CAPABLE in MoonResources (" << frame_res << ")" << endl;
                status = false;
            }
        }

        Core::Resource thctl_res("MASTER_EVSLINKS");
        reg.setResource(thctl_res);
        int section  = -1;
        unsigned int expect_opc = ((num_slices == 1) && (hasGX)) ? 1 : 0;
        for (int ii = 0; ii < 64; ii++) {
            using namespace LTXC::THCTL::SEG1::EVS;
            reg.write(FRAME_CSR, FRAME_CSR_ADR_WE | (ii << FRAME_CSR_ADR_OFFSET));
            unsigned int frame_opc_val = reg.read(FRAME_OPC) & FRAME_OPC_OPC;
            unsigned int local_expect_opc = (ii == 1) ? expect_opc : 0;
            if (frame_opc_val != local_expect_opc) {
                fprintf(stdout, "Section %d: FRAME_OPC 0x%08X (0x%08X)\n", section, frame_opc_val, 0);
                status = false;
            }
            reg.write(FRAME_CSR, FRAME_CSR_ADR_WE | (ii << FRAME_CSR_ADR_OFFSET));
            unsigned int frame_msk_val1 = reg.read(FRAME_MSK);
            unsigned int frame_msk_val = frame_msk_val1 & FRAME_MSK_EN;
            unsigned int local_bd_mask = ((num_slices == 1) && (hasGX)) ? gx_bd_mask : bd_mask;
            if (frame_msk_val != 0) {
                if (section >= 0) {
                    fprintf(stdout, "Section %d: FRAME_MSK 0x%08X (0x%08X) but section %d already programmed these slots.\n", section, frame_opc_val, bd_mask, section);
                    status = false;
                }
                else if (frame_msk_val != local_bd_mask) {
                    fprintf(stdout, "Section %d: FRAME_MSK 0x%08X (0x%08X)\n", section, frame_opc_val, bd_mask);
                    status = false;
                    section = ii;
                }
                else
                    section = ii;
            }
        }
        if ((section < 0) && (num_slices > 1)) {                // no frame masks were programmed
            fprintf(stdout, "FRAME_MSK was not programed for any sections!\n");
            status = false;
        }
    }
    return status;
}

// ***************************************************************************** 

TEST(Mix_DPGX1)
{
    std::cout << std::endl << "Begin of TEST(MixDPGX1)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MixDigitalAB2", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 0, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL) {
            ((BaseSymbol *)patsetup) -> ExecPrep();
            ((BaseSymbol *)patsetup) -> Execute();
            unsigned int wfc_id = usetup.GetIdentifier();
            UTLWFCompilerSupport wfc1(wfc_id);

            CHECK(CheckFailInterconnect(wfc_id, false));
            CHECK(ClearEventSetup(ExecSetupNames[setup_num], wfc1.GetPins(), wfc1.GetNumDigitalSlices(), true) == true);
            patsetup -> LoadTiming();
            CHECK(CheckEventSetup(ExecSetupNames[setup_num], wfc1.GetPins(), wfc1.GetNumDigitalSlices(), true) == true);
            ClearFailInterconnect(false);
        }
    }
    ev_RunTime.Zap(TRUE);
    std::cout << "End   of TEST(MixDPGX1)" << std::endl;
}

// ***************************************************************************** 

TEST(SingleMP1)
{
    std::cout << std::endl << "Begin of TEST(SingleMP1)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MixDigitalAB2", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 1, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL) {
            ((BaseSymbol *)patsetup) -> ExecPrep();
            ((BaseSymbol *)patsetup) -> Execute();                      // will ready generic WFCompiler - needed because this is an SUT
            unsigned int wfc_id = usetup.GetIdentifier();
            UTLWFCompilerSupport wfc1(wfc_id);

            CHECK(CheckFailInterconnect(wfc_id, false));
            CHECK(ClearEventSetup(ExecSetupNames[setup_num], wfc1.GetPins(), wfc1.GetNumDigitalSlices()) == true);
            patsetup -> LoadTiming();
            CHECK(CheckEventSetup(ExecSetupNames[setup_num], wfc1.GetPins(), wfc1.GetNumDigitalSlices()) == true);
            ClearFailInterconnect(false);
        }
    }
    ev_RunTime.Zap(TRUE);
    std::cout << "End   of TEST(SingleMP1)" << std::endl;
}

// ***************************************************************************** 

TEST(MixDPGX1MP1)
{
    std::cout << std::endl << "Begin of TEST(MixDPGX1MP1)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MixDigitalAB2", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 2, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL) {
            ((BaseSymbol *)patsetup) -> ExecPrep();
            ((BaseSymbol *)patsetup) -> Execute();                      // will ready generic WFCompiler - needed because this is an SUT
            unsigned int wfc_id = usetup.GetIdentifier();
            UTLWFCompilerSupport wfc1(wfc_id);

            CHECK(CheckFailInterconnect(wfc_id, false));
            CHECK(ClearEventSetup(ExecSetupNames[setup_num], wfc1.GetPins(), wfc1.GetNumDigitalSlices()) == true);
            patsetup -> LoadTiming();
            CHECK(CheckEventSetup(ExecSetupNames[setup_num], wfc1.GetPins(), wfc1.GetNumDigitalSlices()) == true);
            ClearFailInterconnect(false);
        }
    }
    ev_RunTime.Zap(TRUE);
    std::cout << "End   of TEST(MixDPGX1MP1)" << std::endl;
}

// ***************************************************************************** 

TEST(MixDPGX1MP1_MTD)
{
    std::cout << std::endl << "Begin of TEST(MixDPGX1MP1_MTD)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MixDigitalAB2", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 3, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL) {
            ((BaseSymbol *)patsetup) -> ExecPrep();
            ((BaseSymbol *)patsetup) -> Execute();                      // will ready generic WFCompiler - needed because this is an SUT
            unsigned int wfc_id = usetup.GetIdentifier();
            UTLWFCompilerSupport wfc1(wfc_id);

            CHECK(CheckFailInterconnect(wfc_id, false));
            // Note: On purpose commented out ClearEventSetup(), as LoadTiming() is not going to program the MSYNC due to same setup / reference clock
            // CHECK(ClearEventSetup(ExecSetupNames[setup_num], wfc1.GetPins(), wfc1.GetNumDigitalSlices()) == true);
            patsetup -> LoadTiming();
            CHECK(CheckEventSetup(ExecSetupNames[setup_num], wfc1.GetPins(), wfc1.GetNumDigitalSlices()) == true);
            ClearFailInterconnect(false);
        }
    }
    ev_RunTime.Zap(TRUE);
    std::cout << "End   of TEST(MixDPGX1MP1_MTD)" << std::endl;
}

// ***************************************************************************** 

TEST(GX1_SingleSeg_MultiSeg)
{
    std::cout << std::endl << "Begin of TEST(GX1_SingleSeg_MultiSeg)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MixDigitalAB2", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 4, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL) {
            ((BaseSymbol *)patsetup) -> ExecPrep();
            ((BaseSymbol *)patsetup) -> Execute();
            unsigned int wfc_id = usetup.GetIdentifier();
            UTLWFCompilerSupport wfc1(wfc_id);

            CHECK(CheckFailInterconnect(wfc_id, false));
            CHECK(ClearEventSetup(ExecSetupNames[setup_num], wfc1.GetPins(), wfc1.GetNumDigitalSlices(), true) == true);
            patsetup -> LoadTiming();
            CHECK(CheckEventSetup(ExecSetupNames[setup_num], wfc1.GetPins(), wfc1.GetNumDigitalSlices(), true) == true);
            ClearFailInterconnect(false);
        }
    }
    ev_RunTime.Zap(TRUE);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 5, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL) {
            ((BaseSymbol *)patsetup) -> ExecPrep();
            ((BaseSymbol *)patsetup) -> Execute();
            unsigned int wfc_id = usetup.GetIdentifier();
            UTLWFCompilerSupport wfc1(wfc_id);

            CHECK(CheckFailInterconnect(wfc_id, false));
            CHECK(ClearEventSetup(ExecSetupNames[setup_num], wfc1.GetPins(), wfc1.GetNumDigitalSlices(), true) == true);
            patsetup -> LoadTiming();
            CHECK(CheckEventSetup(ExecSetupNames[setup_num], wfc1.GetPins(), wfc1.GetNumDigitalSlices(), true) == true);
            ClearFailInterconnect(false);
        }
    }
    ev_RunTime.Zap(TRUE);
    std::cout << "End   of TEST(GX1_SingleSeg_MultiSeg)" << std::endl;
}

// ***************************************************************************** 

bool SetupForTests()
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    {
        SharedMemory::lock shmLock;
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("MixDigitalAB2", EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);

        int ii;
        for (ii = 0; ii < (sizeof(SetupNames) / sizeof(SetupNames[0])); ii++) {
            EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii], EV_PAT_SETUP);
            if (setup != NULL)
                setup -> ClearPatterns();               // causes PatternTranslate to happen
        }
        SetUnitTestCheckAdvisory(true);
    }

    return true;
}

bool PresetupPattern()
{
    {

        CompilePatterns("PhxDigitalEvent.una", "GX", "-subr");

        EVM_PinModes::InitializeEnum();
    }
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PhxDigitalEvent.una", PresetupPattern, SetupForTests);
