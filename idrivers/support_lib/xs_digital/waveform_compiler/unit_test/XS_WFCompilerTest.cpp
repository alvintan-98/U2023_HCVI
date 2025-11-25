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

#include "RunTimeData.hxx"

#include "unit_test/LtxSutMacros.h"
#include "Unison.h"
#include "BaseObjSupport.h"
#include "dev/UTLDriverManager.h"
#include "UTL_ModelInterface.h"
#include "XS_WFCompiler.h"
#include "UTL_TimingResolver.h"
#include "tester_struct.h"
#include "rtts_stubs.h"

// Include valgrind.h so we can skip the gold file check if running on valgrind
#include "/user/tools/linux/Development/valgrind/v3.8.1/2.6.32/include/valgrind/valgrind.h"

// ***************************************************************************** 

static bool CheckValidPin(int pin)
{
    return ((pin >= 0) && (pin < 64) && (pin != 56) && (pin != 61)) ? true : false;             // pins 56 and 61 are NULL_PINs
}

// ***************************************************************************** 

static int FX1_HWType = 0;
static int FX2_HWType = 0;
static int FXHS_HWType = 0;
static int FXHV_HWType = 0;
static const int NumShownFails = 10;

static void ShowFail(int &nfails, int pin, int site, int t_pin, const char *reg_name, int value, int expect)
{
    if (nfails < NumShownFails)
        fprintf(stdout, "Pin P%03d, Site %d, Channel %4d: %s = 0x%08X, expect 0x%08X (0x%08X)\n", pin, site, t_pin, reg_name, value, expect, value ^ expect);
    nfails++;
}

static void ShowFail(int &nfails, int pin, int site, int lts, int t_pin, const char *reg_name, double value, double expect)
{
    if (nfails < NumShownFails)
        fprintf(stdout, "Pin P%03d, Site %d, lts %2d, Channel %4d: %s = %fns, expect %fns\n", pin, site, lts, t_pin, reg_name, value * 1e9, expect * 1e9);
    nfails++;
}

static void ShowFail(int &nfails, int pin, int site, int lts, int mk, int t_pin, const char *reg_name, int value, int expect)
{
    if (nfails < NumShownFails)
        fprintf(stdout, "Pin P%03d, Site %d, lts %2d, mk %d, Channel %4d: %s = %d, expect %d\n", pin, site, lts, mk, t_pin, reg_name, value, expect);
    nfails++;
}

static void FinishFails(int nfails)
{
    if (nfails >= NumShownFails)
        fprintf(stdout, "    ... and %d other fails.\n", nfails - NumShownFails);
}

static bool CheckCompEnable(const UTL::PinML &pins, bool enabled)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    unsigned expect = enabled ? 0 : 1;
    bool status = true;
    int err_flag, fcount = 0;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        int tpin = (*it1).GetInstance();
        int val = tr_read_int(TPA_0, FAPFMSK, ~tpin, &err_flag);
        if ((val & 1) != expect) {
            status = false;
            ShowFail(fcount, (*it1).GetPgid(), (*it1).GetSite(), tpin, "FAPFMSK", val, expect);
        }
    }
    FinishFails(fcount); 
    return status;
}

static int CalcTgmode(const Vx6_Attr &attr)
{
    int ret = 0;
    if (attr.VMuxMode() && (attr.MuxMode() == Vx6_Attr::Muxed))
        ret |= 0x00700000;
    if (attr.VAttrType() && (attr.AttrType() == AttrMSD))
        ret |= 0x00008000;
    if (attr.VHFMode()) {
        switch (attr.HFMode()) {
            case Vx6_Attr::DMM:
                ret |= 0x3000;  // use TMM mode
                break;
            case Vx6_Attr::TMM:
                ret |= 0x3000;
                break;
            case Vx6_Attr::QMM:
                ret |= 0x2000;
                break;
            case Vx6_Attr::HFMNorm:
            default:
                break;
        }
    }
    return ret;
}

static int dnrn_vals[] = { 0x08000000, 0x04000000, 0x00000000, 0x0C000000 };
static int CalcSetup(int tpin, const Vx6_Attr &attr, int &mask)
{
    int ret = 0;
    mask = 0x01800000;		// VD6SEL
    bool is_32pin = ev_ts -> UserConfig.FXSlot32ModeChanMap[(tpin / PINS_PER_PE) & 0x1F];
    if (is_32pin) {
        if ((attr.AttrType () == AttrNorm) || (attr.MuxMode() == Vx6_Attr::QuadMuxed))
           ret |= 0x01000000;
        mask |= 0x0C000000;
        ret |= dnrn_vals[attr.DnRnMode()];
    }
    return ret;
}

static int CalcMsfmm(int tpin, const Vx6_Attr &attr)
{
    int ret = 0x37C7F8F7;
    bool is_32pin = ev_ts -> UserConfig.FXSlot32ModeChanMap[(tpin / PINS_PER_PE) & 0x1F];
    if (is_32pin) {
        switch(attr.DnRnMode()) {
            case Vx6_Attr::D4R0:
                ret = 0xFFFFFFF0;
                break;
            case Vx6_Attr::D3R1:
                ret = 0xFFD8FFF8;
                break;
            case Vx6_Attr::D2R2:
                ret = 0xFFCEFFFC;
                break;
            case Vx6_Attr::D3R1b:
                ret = 0xFFEEFFF4;
                break;
        }
    }
    return ret;
}

static XS::PinConfig GetExpectConfig(int pin, XS::WFCTypes hwm)
{
    if ((pin >= 0) && (pin < 28))
        return XS::PinConfig(1 << hwm);
    if (pin >= 52)
        return XS::PinConfig(1 << hwm);
    if (pin == 31)
        return XS::PinConfig(3 << hwm);
        return XS::PinConfig(2 << hwm);
}

static XS::PinConfig GetExpectConfig2(int pin)
{
    static int msdhw[] = { 3, 12, 13, 14, 15, 24, 25, 26, 27, 60, 61, 62, 63, -1 };
    static int msdhd[] = { 28, 29, 30, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, -1 };
    static int dighw[] = { 0, 1, 2, 4, 5, 6, 7, 8, 9, 10, 11, 16, 17, 18, 19, 20, 21, 22, 23, 52, 53, 54, 55, 56, 57, 58, 59, -1 };
    static int mixed[] = { 31, -1 };
    struct pconf_t {
        int *pins;
        int conf;
    };
    static pconf_t confs[] = {
    { msdhw, XS::MSDHW },
    { msdhd, XS::MSDHD },
    { dighw, XS::DIGHW },
    { mixed, XS::MSDHW | XS::MSDHD } };
    for (int ii = 0; ii < sizeof(confs)/sizeof(confs[0]); ii++) {
        int zz = 0;
        while(confs[ii].pins[zz] >= 0) {
            if (confs[ii].pins[zz] == pin)
                return XS::PinConfig(confs[ii].conf);
            zz++;
        } 
    }
fprintf(stdout, "GetExpectConfig2() - missed pin %d!\n", pin);
    return XS::PinConfig(0);
}

static bool TestLS(int npins, XS::WFCompiler *wfc)
{
    int fcount = 0;
    bool status = true;
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    for (int pin = 0; pin < npins; pin++) {
        if (wfc -> IsValidPgid(pin) == false)
            continue;
        const Vx6_Attr &attr = wfc -> GetLSAttr(pin);
        PinML pins = UTL_GetPinMLFromPgid(pin);
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
        int err_flag;
        for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
            int tpin = (*it1).GetInstance();
            int hwtype = RM -> GetResourceType((*it1).GetResource());
            bool ishv = (hwtype == FXHV_HWType) ? true : false;
            bool isf2 = (hwtype == FX2_HWType) ? true : false;
            bool ishs = (hwtype == FXHS_HWType) ? true : false;
            bool is_msd = (attr.AttrType () == AttrMSD) ? true : false;
            int setup_mask = 0;
            int setup_ex = CalcSetup(tpin, attr, setup_mask);
            int setup_val = tr_read_int(TPA_0, SETUP, ~tpin, &err_flag) & setup_mask;
            if (setup_val != setup_ex) {
                status = false;
                ShowFail(fcount, pin, (*it1).GetSite(), tpin, "SETUP", setup_val, setup_ex);
            }
            if (is_msd) {			// Test MSFMM
                int msfmm_ex = CalcMsfmm(tpin, attr);
                int msfmm_val = tr_read_int(TPA_0, MSFMM, ~tpin, &err_flag);
                if (msfmm_val != msfmm_ex) {
                    status = false;
                    ShowFail(fcount, pin, (*it1).GetSite(), tpin, "MSFMM", msfmm_val, msfmm_ex);
                }
            }
            static const int FafmtmdMask = 0x001F000F;
            int fafmtmd = (attr.FafmtmdDrv() | attr.FafmtmdCmp()) & FafmtmdMask;
            int fafmtmd_val = tr_read_int(TPA_0, FAFMTMD, ~tpin, &err_flag) & FafmtmdMask;
            if (fafmtmd_val != fafmtmd) {
                status = false;
                ShowFail(fcount, pin, (*it1).GetSite(), tpin, "FAFMTMD", fafmtmd_val, fafmtmd);
            }
            static const int TgmodeMask = 0x0070B000;
            int tgmode = CalcTgmode(attr);
            int tgmode_val = tr_read_int(TPA_0, TGMODE, ~tpin, &err_flag) & TgmodeMask;
            if (tgmode_val != tgmode) {
                status = false;
                ShowFail(fcount, pin, (*it1).GetSite(), tpin, "TGMODE", tgmode_val, tgmode);
            }
            if (ishv || isf2 || ishs) {
                int mask = (ishv) ? 0x00070000 : 0x00770000;
                int dclcr = attr.DclcrDiffWithCmpDiff(tpin, true) & mask;
                int dclcr_val = tr_read_int(TPA_0, DCLCR, ~tpin, &err_flag) & mask;
                if (dclcr_val != dclcr) {
                    status = false;
                    ShowFail(fcount, pin, (*it1).GetSite(), tpin, "DCLCR", dclcr_val, dclcr);
                }
            }
            int VxscmdMask = 0x00000300 | 1 << ((tpin & 3) * 2);
            int vxscmd = attr.Vxscmd(tpin) & VxscmdMask;
            if ((vxscmd & 0xFF) == 0) {
                VxscmdMask &= 0xFF;
                vxscmd &= 0xFF;
            }
            int vxscmd_val = tr_read_int(TPA_0, VXSCMD, ~tpin, &err_flag) & VxscmdMask;
            if (vxscmd_val != vxscmd) {
                status = false;
                ShowFail(fcount, pin, (*it1).GetSite(), tpin, "VXSCMD", vxscmd_val, vxscmd);
            }
            if (ishs) {
                static const int PstmuxMask = 0x50000000;
                int pstmux = attr.Pstmux(tpin) & PstmuxMask;
                int pstmux_val = tr_read_int(TPA_0, PSTMUX, ~tpin, &err_flag) & PstmuxMask;
                if (pstmux_val != pstmux) {
                    status = false;
                    ShowFail(fcount, pin, (*it1).GetSite(), tpin, "PSTMUX", pstmux_val, pstmux);
                }
            }
            static const int PemodeMask = 0x00110337;
            int pemode = attr.Pemode() & PemodeMask;
            int pemode_val = tr_read_int(TPA_0, PEMODE, ~tpin, &err_flag) & PemodeMask;
            if (pemode_val != pemode) {
                status = false;
                ShowFail(fcount, pin, (*it1).GetSite(), tpin, "PEMODE", pemode_val, pemode);
            }
        }
    }
    FinishFails(fcount); 
    return status;
}

struct marker_reg_info_t {
    const char *RegName;
    reg_names PtrReg;
    reg_names Reg;
    const char *EventRegName;
    reg_names EventReg;
    int EventShift;
};
marker_reg_info_t MarkerRegInfo[] = {
    { "TGD1",	FATSPTR,	TGD1, 		"TGD12EV",	TGD12EV,	0 },	// tgD1
    { "TGD2",	FATSPTR,	TGD2, 		"TGD12EV",	TGD12EV,	16 },	// tgD1
    { "TGD3",	FATSPTR,	TGD3, 		"TGD34EV",	TGD34EV,	0 },	// tgD1
    { "TGD4",	FATSPTR,	TGD4, 		"TGD34EV",	TGD34EV,	16 },	// tgD1
    { "TGR1",	FATSPTR,	TGR1, 		"TGR12EV",	TGR12EV,	0 },	// tgD1
    { "TGR2",	FATSPTR,	TGR2, 		"TGR12EV",	TGR12EV,	16 },	// tgD1
    { "TGR3",	FATSPTR,	TGR3, 		"TGR34EV",	TGR34EV,	0 },	// tgD1
    { "TGR4",	FATSPTR,	TGR4, 		"TGR34EV",	TGR34EV,	16 },	// tgD1
};

#define EVx_NO_ACTION  0x0
#define EVx_LOW        0x2
#define EVx_HIGH       0x3
#define EVx_OFF        0x4
#define EVx_ON         0x5
#define EVx_ON_LOW     0x6
#define EVx_ON_HIGH    0x7
#define EVx_ES1_FLOAT  0x1
#define EVx_ES1_LOW    0x2
#define EVx_ES1_HIGH   0x3
#define EVx_OW_VALID   0x4
#define EVx_OW_FLOAT   0x5
#define EVx_OW_LOW     0x6
#define EVx_OW_HIGH    0x7
#define EVx_ES1_VALID  0x8
#define EVx_ES2_FLOAT  0x1   
#define EVx_ES2_LOW    0x2   
#define EVx_ES2_HIGH   0x3   
#define EVx_ES2_VALID  0x8
#define EVx_CW         0xC

static int GetEventCode(int event)
{
    switch(event) {
        case UTL_DR_H:
        case UTL_DR_H_IF1:
        case UTL_DR_H_IFON:
        case UTL_DR_H_IFON_IF1:
            return EVx_ON_HIGH;
        case UTL_DR_L:
        case UTL_DR_L_IF0:
        case UTL_DR_L_IFON:
        case UTL_DR_L_IFON_IF0:
            return EVx_ON_LOW;
        case UTL_DR_OFF:
            return EVx_OFF;
        case UTL_DR_P:
            return EVx_ON;
        case UTL_DR_SET_H:
        case UTL_DR_SET_H_IF1:
            return EVx_HIGH;
        case UTL_DR_SET_L:
        case UTL_DR_SET_L_IF0:
            return EVx_LOW;
        case UTL_CP_F:
            return EVx_ES1_FLOAT;
        case UTL_CP_FNOT:
            return EVx_ES1_VALID;
        case UTL_CP_H:
        case UTL_CP_H_IF1:
        case UTL_CP_H_HOLD:
            return EVx_ES1_HIGH;
        case UTL_CP_L:
        case UTL_CP_L_IF0:
        case UTL_CP_L_HOLD:
            return EVx_ES1_LOW;
        case UTL_CP_OPEN_F:
            return EVx_OW_FLOAT;
        case UTL_CP_OPEN_FNOT:
            return EVx_OW_VALID;
        case UTL_CP_OPEN_L:
        case UTL_ECP_OPEN_L:
            return EVx_OW_LOW;
        case UTL_ECP_OPEN_H:
        case UTL_CP_OPEN_H:
            return EVx_OW_HIGH;
        case UTL_CP_CLOSE_L:
        case UTL_CP_CLOSE_H:
        case UTL_CP_CLOSE_D:
        case UTL_CP_CLOSE_F:
        case UTL_CP_CLOSE_FNOT:
        case UTL_ECP_CLOSE:
            return EVx_CW;
        case UTL_DR_V:
        case UTL_XCARE:
        case UTL_NO_STATE:
        default:
            return EVx_NO_ACTION;
    }
}

inline bool CheckClose(double val, double expect, double gb)
{
    return  ((val < (expect - gb)) || (val > (expect + gb))) ? false : true;
}

static bool TestTiming(int pin, XS::PinConfig conf, std::vector<std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > > &timing)
{
    bool status = true;
    PinML pins = UTL_GetPinMLFromPgid(pin);
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    int err_flag, fcount = 0;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        int tpin = (*it1).GetInstance();
        SITE site = (*it1).GetSite();
        int base_slot = (tpin / PINS_PER_PE) & 0x1F;
        int ci = (ev_ts -> UserConfig.FXSlot32ModeChanMap[base_slot]) ? ((conf & XS::MSDHD) ? XS::WFCT_MSDHD : XS::WFCT_DIGHD) : ((conf & XS::MSDHW) ? XS::WFCT_MSDHW : XS::WFCT_DIGHW);
        for (int lts = 0; lts < timing[ci].size(); lts++) {
            for (int mk = 0; mk < timing[ci][lts].size(); mk++) {
                if (timing[ci][lts][mk].first > UTL_FIRST_STATE) {
                    if ((mk == XS::tgD1) && ((ci == XS::WFCT_DIGHD) || (ci == XS::WFCT_MSDHD)) && ((lts & 3) > 0) && (timing[ci][lts][mk].first == UTL_DR_OFF))
                        continue;			// timing array is artificially fluffed up in support of CompilerInfo
                    tr_write_int(MarkerRegInfo[mk].PtrReg, ~tpin, 0x80 | lts, 0);
                    double val = tr_read_float(TPA_0, MarkerRegInfo[mk].Reg, ~tpin);
                    if (CheckClose(val, timing[ci][lts][mk].second[site], 20e-12) == false) {              
                        status = false;
                        ShowFail(fcount, pin, site, lts, tpin, MarkerRegInfo[mk].RegName, val, timing[ci][lts][mk].second[site]);
                    }
                    int expect = GetEventCode(timing[ci][lts][mk].first);
                    int event_val = (tr_read_int(TPA_0, MarkerRegInfo[mk].EventReg, ~tpin, &err_flag) >> MarkerRegInfo[mk].EventShift) & 0xF;
                    if (event_val != expect) {
                        status = false;
                        ShowFail(fcount, pin, site, lts, mk, tpin, MarkerRegInfo[mk].EventRegName, event_val, expect);
// if (fcount < NumShownFails) fprintf(stdout, "    lts %2d, mk %d, event_val %2d, state %d (%s)\n", lts, mk, event_val, timing[ci][lts][mk].first, UTL_StateName(UTL_StateType(timing[ci][lts][mk].first)));
                    }
                }
            }
        }
    }
    FinishFails(fcount); 
    return status;
}


static bool TestPeriod(const PinML &pins, int per, double expect, int lts, bool show = false)
{
    bool status = true;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    utl_IPinMLIter it1 = ipins.Begin();
    if (!it1.End()) {
        int err_flag, fcount = 0;
        int tpin = (*it1).GetInstance();
        if (per == 0) {
            tr_write_int(TSPERIOD_PTR, ~tpin, lts, 0);
            double val = tr_read_float(TPA_0, TSPER, ~tpin);
if (show) fprintf(stdout, "chan %3d, slot %2d: value %fns, expect %fns\n", tpin, (tpin/16) & 0x1F, val * 1e9, expect * 1e9);
            if (CheckClose(val, expect, 20e-12) == false) {              
                status = false;
                ShowFail(fcount, (*it1).GetPgid(), (*it1).GetSite(), lts, tpin, "TSPER", val, expect);
            }
        }
        else {
            tr_write_int(TSPERIOD_PTR, ~tpin, lts, 0);
            double val = tr_read_float(TPA_0, FASCPER, ~tpin);
            if (CheckClose(val, expect, 20e-12) == false) {              
                status = false;
                ShowFail(fcount, (*it1).GetPgid(), (*it1).GetSite(), lts, tpin, "FASCPER", val, expect);
            }
        }
        FinishFails(fcount); 
    }
    return status;
}

// ***************************************************************************** 
// This will generate a file called <PatternSetup name>.compile_info and compare it 
// against a gold file called <PatternSetup name>.compile_info.gold. If you change
// the behavior of the PatternSetup or of the CompileInfo utility, a new version 
// of the gold file will have to be created. This should only be done with a full 
// manual inspection of the new file and sign-off from one of the Digital 
// designers since the output of this routine is in the user's model.

bool xs_TestCompileInfoGoldFile(XS::WFCompiler &wfc, UTLWFCompilerSupport &wfc1)
{
    static bool runningOnValgrind(RUNNING_ON_VALGRIND || getenv("DO_VALGRIND"));
    bool status = false;
    const char *ext = "compile_info";
    if (wfc1.Valid() && (ext != NULL)) {
        char buff[4096];
        FILE *save_stdout = stdout;
        	// CompileInfo report
        sprintf(buff, "%s.%s", (const char *)wfc1.GetParentName(), ext);
        FILE *fp = fopen(buff, "w");
        if (fp != NULL) {
            stdout = fp;		// redirect stdout
            wfc.ProcessEvent(UTL_WFC_REPORT_EVENT, -1, 0);
            fflush(stdout);
            stdout = save_stdout;	// restore stdout
            fclose(fp);
            status = true;
            if (runningOnValgrind == false) {
                sprintf(buff, "diff -q %s.%s.gold %s.%s", (const char *)wfc1.GetParentName(), ext, (const char *)wfc1.GetParentName(), ext);
                if (system(buff) != 0)
                    status = false;
            }
        }
    }
    return status;
}

// ***************************************************************************** 
// This will generate a file called <PatternSetup name>.tval and compare it 
// against a gold file called <PatternSetup name>.tval.gold. If you change
// the behavior of the PatternSetup or of the CompileInfo utility, a new version 
// of the gold file will have to be created. This should only be done with a full 
// manual inspection of the new file and sign-off from one of the Digital 
// designers since the output of this routine is in the user's model.

bool xs_TestTimingValidateGoldFile(XS::WFCompiler &wfc, UTLWFCompilerSupport &wfc1, EVO_PatSetup &patsetup)
{
    static bool runningOnValgrind(RUNNING_ON_VALGRIND || getenv("DO_VALGRIND"));
    bool status = false;
    const char *ext = "tval";
    if (wfc1.Valid() && (ext != NULL)) {
        char buff[4096];
        sprintf(buff, "%s.%s", (const char *)wfc1.GetParentName(), ext);
        FILE *fp = fopen(buff, "w");
        if (fp != NULL) {
        	// This is needed to get the UTL_TimingResolver to cache the Transitions.
        	// Since the UTL_GateModelDriverCalls(true) call was done before, the
        	// drivers will not be called under that call.
             UTL_TimingResolver *tres = patsetup.GetTimingResolver();
             if (tres != NULL)
                 tres -> TimingValidate(EVW_TValToAsciiFile, EVC_HEADER_ON, 0);
        	// TimingValidate needs to be called before the redirection of stdout because
        	// it outputs the data and time which will never diff as equal.
            FILE *save_stdout = stdout;
            stdout = fp;			// redirect stdout
            wfc.ProcessEvent(UTL_WFC_VALIDATE_EVENT, 1, true);
            fflush(stdout);
            stdout = save_stdout;		// restore stdout
            fclose(fp);
            status = true;
            if (runningOnValgrind == false) {
                sprintf(buff, "diff -q %s.%s.gold %s.%s", (const char *)wfc1.GetParentName(), ext, (const char *)wfc1.GetParentName(), ext);
                if (system(buff) != 0)
                    status = false;
            }
        }
    }
    return status;
}

// ***************************************************************************** 
// This routine will create a file called <PatternSetup name>.debug_dump which will contain
// the output of the DebugDump method of the GX::WFCompiler. The routine will also create
// a file called <PatternNamespace name>.debug_dump which will contain the output of the
// DebugDump method of the GX::ResAllocator. 

static void xs_DumpFiles(XS::WFCompiler &wfc, UTLWFCompilerSupport &wfc1, EVO_PatSetup &patsetup)
{
    if (wfc1.Valid()) {
        	// WFCompiler DebugDump
        char buff[4096];
        sprintf(buff, "%s.debug_dump", (const char *)wfc1.GetParentName());
        FILE *fp = fopen(buff, "w");
        if (fp != NULL) {
	    // 32_to_64_porting
            wfc.ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<uintptr_t>(fp));

            EV_Mcl &setup_mcl = patsetup.GetMcl();
            setup_mcl.DebugDump(fp, 1);
            fclose(fp);
        }
        	// Resource Allocator DebugDump
        UTLPatternNamespaceSupport ns1 = wfc1.GetPatternNameSpace();
        if (ns1.Valid()) {
#if 0
            GX::ResAllocator *RA = GX::ResAllocatorManager::instance() -> GetResourceAllocator(ns1.GetID());
            if (RA != NULL) {
                sprintf(buff, "%s.debug_dump", (const char *)ns1.GetName());
                fp = fopen(buff, "w");
                if (fp != NULL) {
                    RA -> DebugDump(fp, 0);
                    fclose(fp);
                }
            }
#endif
        }
    }
}

// ***************************************************************************** 
// XS_WFCompilerTest.ut
// This unit test is designed to verify aspects of the XS::WFCompiler independent of the rest of the software structure. This is accomplished by
// calling the XS::WFCompiler::ProcessEvent method in the same manner that the generic software does in normal usage.
//
// S13=    TH_PECHS                        , 974-1060-00-?-?          , ovi        ; BD 6
// S14=    TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 4
// S15=    TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 2
// S16=    TH_PECFX                        , 974-1008-04-?-?          , ovi        ; BD 0
// S18=    TH_PECFX                        , 974-1008-04-?-?          , ovi        ; BD 1
// S19=    TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 3
// S20=    TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 5
// S21=    TH_PECHS                        , 974-1060-00-?-?          , ovi        ; BD 7
// 
// S45=    TH_PECHS                        , 974-1060-00-?-?          , ovi        ; BD 14
// S46=    TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 12
// S47=    TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 10
// S48=    TH_PECFX                        , 974-1008-04-?-?          , ovi        ; BD 8
// S50=    TH_PECFX                        , 974-1008-04-?-?          , ovi        ; BD 9
// S51=    TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 11
// S52=    TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 13
// S53=    TH_PECHS                        , 974-1060-00-?-?          , ovi        ; BD 15
// 
// S77=    TH_PECHS                        , 974-1060-00-?-?          , ovi        ; BD 22
// S78=    TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 20
// S79=    TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 18
// S80=    TH_PECFX                        , 974-1008-04-?-?          , ovi        ; BD 16
// S82=    TH_PECFX                        , 974-1008-04-?-?          , ovi        ; BD 17
// S83=    TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 19
// S84=    TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 21
// S85=    TH_PECHS                        , 974-1060-00-?-?          , ovi        ; BD 23
// 
// S109=   TH_PECHS                        , 974-1060-00-?-?          , ovi        ; BD 30
// S110=   TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 28
// S111=   TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 26
// S112=   TH_PECFX                        , 974-1008-04-?-?          , ovi        ; BD 24
// S114=   TH_PECFX                        , 974-1008-04-?-?          , ovi        ; BD 25
// S115=   TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 27
// S116=   TH_PECFX2                       , 974-1061-01-AA-?         , ovi        ; BD 29
// S117=   TH_PECHS                        , 974-1060-00-?-?          , ovi        ; BD 31
//
// The test environment is done with 64 DUT pins:
//   6 boards of FX1  in HW (16 pin mode) - 96 channels - Boards 0, 1, 8, 9, 24, 25 (slots 16, 18, 48, 50, 112, 114)
//   2 boards of FXHV in HW (16 pin mode) - 32 channels - Boards 16, 17 (slots 80, 82)
//   8 boards of FX2  in HW (16 pin mode) - 128 channels - Boards 2, 3, 10, 11, 18, 19, 24, 25 (slots 15, 19, 47, 51, 79, 83, 111, 115)
//   8 boards of FX2  in HD (32 pin mode) - 256 channels - Boards 4, 5, 12, 13, 20, 21, 28, 29 (slots 14, 20, 46, 52, 78, 84, 110, 116)
//   8 boards of FXHS in HW (16 pin mode) - 128 channels - Boards 6, 7, 14, 15, 22, 23, 30, 31 (slots 13, 21, 45, 53, 77, 85, 109, 117)
// This gives us 640 channels for 64 DUT pins for a total of 10 possible sites. But 384 channels are in HW mode and 256 channels are in HD
// mode so we cannot fully achieve 10 sites. Thus the target is 9 sites and the breakout by number of DUT pins is:
//   HW : 40 pins - 36 homogeneous and 4 mixed
//   HD : 24 pins - 
// It should be noted that P031 has mixed HW (16 pin) and HD (32 pin) modes to verify that functionality.
//
// There are many more DIG modes than MSD modes so the breakout of pins by MSD versus DIG are:
//   HW DIG: 27 pins (24 homogeneous and 3 mixed)
//	FX1/FXHV:	P004 - P011
//	FX2:		P016 - P023
//	FX-HS:		P052 - P055, P057 - P059 (P056 is a NULL_PIN)
//	Mixed:		P001 - P003
//   HW MSD: 13 pins (12 homogeneous and 1 mixed)
//	FX1/FXHV:	P012 - P015
//	FX2:		P024 - P027
//	FX-HS:		P060, P062, P063  (P061 is a NULL_PIN)
//	Mixed:		P000
//   HD DIG: 16 pins - 7 D2R2, 7 D3R1, and 2 D4R0
//	D2R2:		P028 - P034	
//	D3R1:		P035 - P041
//	D4R0:		P042 - P043
//   HD MSD: 8 pins - 3 D2R2, 3D3R1, and 2 D4R0
//	D2R2:		P044 - P046	
//	D3R1:		P047 - P049
//	D4R0:		P050 - P051
//
// There is no real value in testing multiple namespaces at this level so the test harness will test a single namespace spread across two
// PatternSetup objects (to verify sharing).
// ***************************************************************************** 

const char *SetupNames[] = {
    "MSDSetup1",	// 0
    "MSDSetup2",
    "DIGSetup1",	// 2
    "DIGSetup2",
    "DWSetup1",		// 4
    "DIGStressSetup1",	// 5
    "MSDStressSetup1",	// 6
    "DWSetup2",		// 7
    "MTDSetup1",	// 8
    "CCSetup1",
    "CCSetup2",
    "CCSetup3",
    "CompSetup1",	// 12
    "VALSetup1",    // 13
    "EitherHWSetup1",
    "EitherHWSetup2",
    "EitherHWSetup3",
    "EitherHWSetup4",
    "DIGHWSetup1",
    "DIGHWSetup2",    
    "DIGHWSetup3",
    "DIGHWSetup4",
    "MSDSetup3",
    "MSDIOValidateSetup1",
    "DIGIOValidateSetup1"
};

const bool DumpTranslationTables = true; 	// Set this to true and recompile to dump translation tables.


// ***************************************************************************** 

static int xs_GetHardwareType(const char *str)
{
    if (str != NULL) {
        UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
        int hwtype = RM -> GetHardwareType(str);
        if (hwtype >= 0)
            return hwtype;
    }
    UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
    if (DM != NULL) {
        int num_hwt = DM -> GetHardwareTypeNum();
        int /*hwtype = -1,*/ ii = 0;
        for (ii = 0; ii < num_hwt; ii++) {
            UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *hwt = DM -> GetHardwareType(ii);
            if (hwt != NULL) {
                if (strstr(hwt -> hardware_type.c_str(), "FX") != NULL) {
                    //hwtype = hwt -> hardware_type_id;
                    fprintf(stdout, "Using hwtype from %s\n", hwt -> hardware_type.c_str());
                    break;
                }
            }
        }
    }
    return -1;
}

void xs_LoadTT()
{
    XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
    std::vector<int> hwtypes(4);
    hwtypes[0] = FX1_HWType = xs_GetHardwareType("FX1");
    hwtypes[1] = FX2_HWType = xs_GetHardwareType("FX2");
    hwtypes[2] = FXHS_HWType = xs_GetHardwareType("FXHS");
    hwtypes[3] = FXHV_HWType = xs_GetHardwareType("FXHV");
    double start = ev_GetTime();
    WCM -> GenTranslationTables(hwtypes);
    double stop = ev_GetTime();
    fprintf(stdout, "XS TranslationTable generation took %fs\n", stop - start);
}

// ***************************************************************************** 

TEST(MSDTests1)
{
    int setup_num = 0;
    UnitTestSetupObjects setupObjects("Test_100MHz");
    CHECK(setupObjects.Valid());
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1, 0) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT, 0, 0) == true);
            XS::PatSetupContext pscxt(wfc_id);

            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            xs_DumpFiles(*wfc, wfc1, *patsetup);
            CHECK(xs_TestCompileInfoGoldFile(*wfc, wfc1) == true);
            CHECK(xs_TestTimingValidateGoldFile(*wfc, wfc1, *patsetup) == true);
            int nslice = wfc -> GetNumSlices();
            CHECK(nslice == 1);
            CHECK(wfc -> FindSliceIndex(UTLDigitalSlice(0, 1)) == 0);
            CHECK(wfc -> GetResourceAllocator() != NULL);
            CHECK(strcmp(wfc -> GetParentName(), SetupNames[setup_num]) == 0);
            int num_pins = wfc -> GetNumPgids();
            CHECK(num_pins == 64);
            for (int ii = 0; ii < num_pins; ii++) {
                if (CheckValidPin(ii)) {
                    CHECK(wfc -> IsValidPgid(ii) == true);
                    const Vx6_Attr &attr = wfc -> GetLSAttr(ii);
                    CHECK(attr.CmpEnable() == Vx6_Attr::Con);
                    CHECK(attr.CmpDiffMode() == Vx6_Attr::CNoDiff);
                    CHECK(attr.TimingMode() == Vx6_Attr::Norm);
                    switch(ii & 0x3) {
                    case 0:
                        CHECK(attr.LoadMode() == Vx6_Attr::Loff);
                        break;
                    case 1:
                        CHECK(attr.LoadMode() == Vx6_Attr::Loff);
                        break;
                        case 2:
                        CHECK(attr.LoadMode() == Vx6_Attr::Lnorm);
                        break;
                    case 3:
                        if ((ii >= 9) && (ii <= 13))
                            CHECK(attr.LoadMode() == Vx6_Attr::Lnorm);
                        else
                            CHECK(attr.LoadMode() == Vx6_Attr::LVtt);
                        break;
                    }
                    CHECK(wfc -> GetPinModeSignature(ii) != 0);
                    CHECK(wfc -> GetPinModeRowIndex(ii) >= 0);
                    const XS::PinModeRow *pmr = wfc -> GetPinModeRow(ii);
                    CHECK(pmr != NULL);
                    CHECK(wfc -> GetPinConfig(ii) == GetExpectConfig(ii, XS::WFCT_MSDHW));
                }
                else
                    CHECK(wfc -> IsValidPgid(ii) == false);
            }
            CHECK(TestLS(num_pins, wfc));
            int pin, si;
            XS::ResAllocator *RA = wfc -> GetResourceAllocator();
            const XS::ResAllocator *RA_const = RA;
            CHECK(RA != NULL);
            if (RA != NULL) {
                CHECK(RA -> GetNumSlices() == nslice);
                CHECK(RA -> GetWFCompiler(wfc -> GetWFCompilerId()) == wfc);        
            }
            for (si = 0; si < nslice; si++) {
                XS::WFCompilerSlice *wfc_slice = wfc -> GetSlice(si);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                    CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                    CHECK(wfc_slice -> GetSliceIndex() == si);
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                    CHECK(wfc_slice -> GetDomainName() != NULL);
                    CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                    CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);
                    for (pin = 0; pin < num_pins; pin++) {
                        if (CheckValidPin(pin)) {
                            CHECK(wfc_slice -> IsValidPgid(pin) == true);
                            CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                            int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const XS::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                                if (agroup != NULL) {			// can have holes
                                    CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                    CHECK(agroup -> GetPin() == pin);
                                    CHECK(agroup -> IsPeriodDash() == false);
                                    CHECK(agroup -> GetGenericCompiler().Valid());
                                    CHECK(agroup -> GetWFCGroup().Valid());
                                }
                            }
                            std::vector<std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > > timing(XS::NumWFCTypes);
                            XS::PinConfig conf = wfc -> GetPinConfig(pin);
                            for (int pc = 0; pc < XS::NumWFCTypes; pc++) {
                               XS::PinConfig lconf = XS::PinConfig(1 << pc);
                               if (lconf & conf)
                                   CHECK(wfc_slice -> GetTiming(lconf, pin, timing[pc]) == true);
                            }
                            CHECK(TestTiming(pin, conf, timing));
                        }
                        else {
                            CHECK(wfc_slice -> IsValidPgid(pin) == false);
                            CHECK(wfc_slice -> GetMasterPin(pin) < 0);
                        }
                    }
                    XS::ResAllocatorSlice *RAS = wfc_slice -> GetResourceAllocator();
                    if (RA != NULL) {
                        CHECK(RA -> GetSlice(si) == RAS);
                        CHECK(RA_const -> GetSlice(si) == RAS);
                        CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                        CHECK(RA_const -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                    }
                    CHECK(RAS != NULL);
                    if (RAS != NULL) {
                        CHECK(strcmp(RAS -> GetParentName(), "MSDI") == 0);
                        CHECK(RAS -> GetSliceIndex() == si);
                        CHECK(RAS -> GetSlice() == wfc_slice -> GetSlice());
                        CHECK(RAS -> GetNumPins() == 64);
                        int overall_config = 0;
                        for (pin = 0; pin < num_pins; pin++) {
                            if (CheckValidPin(pin)) {
                                CHECK(RAS -> ValidPin(pin) == true);
                                CHECK(RAS -> GetPinConfig(pin) == wfc -> GetPinConfig(pin));
                                overall_config |= RAS -> GetPinConfig(pin);
                            }
                            else
                                CHECK(RAS -> ValidPin(pin) == false);
                            CHECK(RAS -> GetMasterPin(pin) == wfc_slice -> GetMasterPin(pin));
                        }
                        CHECK(RAS -> GetConfig() == XS::PinConfig(overall_config));
                    }
                    PinML pins = wfc1.GetPins(wfc_slice -> GetSlice());
                    CHECK(pins.GetNumPins() > 0);
                    int ngroups = wfc_slice -> GetNumGroups();
                    CHECK(ngroups == 9);
                    for (int gr = 0; gr < ngroups; gr++) {
                        const XS::WFCGroup *group = wfc_slice -> GetGroup(gr);
                        CHECK(group != NULL);
                        if (group != NULL) {
                            CHECK(group -> GetWFTName().Valid());
                            for (int per = 0; per < 1 /* XS::MaxPeriodValues */; per++) {
                                double period_val = group -> GetPeriod(per);
                                if ((period_val > 0.0) && (RAS != NULL)) {
                                    int per_ltsa = RAS -> GetPeriodLTSA(group -> GetWFTName());
                                    CHECK(per_ltsa >= 0);
                                    if (per > 0) {
                                        for (pin = 0; pin < num_pins; pin++) {
                                            const Vx6_Attr &attr = wfc -> GetLSAttr(pin);
                                            if (attr.VSyncClock() && (attr.GetSyncType() != AttrNonSync)) {
                                                PinML ppin = UTL_GetPinMLFromPgid(pin);
                                                CHECK(TestPeriod(ppin, per, period_val, per_ltsa));
                                            }
                                        }
                                    }
                                    else 
                                        CHECK(TestPeriod(pins, per, period_val, per_ltsa));
                                }
                            }
                            CHECK(group -> GetNumClocks() > 0);
                            if (group -> IsPeriodDash() == false)
                                CHECK(group -> GetLocalExprId(0) >= 0);
                        }
                    }
                }
            }
            CheckCompEnable("DataPins", true);

            usetup.SetActivePins("PG2");
            bool testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG2", true));
            CHECK(CheckCompEnable("PG1", false));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));

            usetup.SetActivePins("PG1");
            testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", true));
            CHECK(CheckCompEnable("PG2", false));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));

        }
    }
    Expr::SetProcessType(EXPR_PROC_UI);
}

// ***************************************************************************** 

TEST(DIGTests1)
{
    int setup_num = 2;
    UnitTestSetupObjects setupObjects("Test_20MHz");
    CHECK(setupObjects.Valid());
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            bool res_stage = wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0);
            CHECK(res_stage == true);
            bool postres_stage = wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0);
            CHECK(postres_stage == true);
            bool comp_stage = wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1, 0);
            CHECK(comp_stage == true);
            bool exec_stage = wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT, 0, 0);
            XS::PatSetupContext pscxt(wfc_id);

            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            xs_DumpFiles(*wfc, wfc1, *patsetup);
            CHECK(xs_TestCompileInfoGoldFile(*wfc, wfc1) == true);
            CHECK(xs_TestTimingValidateGoldFile(*wfc, wfc1, *patsetup) == true);
            int nslice = wfc -> GetNumSlices();
            CHECK(nslice == 1);
            CHECK(wfc -> FindSliceIndex(UTLDigitalSlice(0, 1)) == 0);
            CHECK(wfc -> GetResourceAllocator() != NULL);
            CHECK(strcmp(wfc -> GetParentName(), SetupNames[setup_num]) == 0);
            int num_pins = wfc -> GetNumPgids();
            CHECK(num_pins == 64);
            const std::vector<int> &mux_partners = wfc -> GetMuxPartners();
            PinML mux_pins("CxPins");
            CHECK(mux_partners.size() == 64);
            for (int ii = 0; ii < num_pins; ii++) {
                if (CheckValidPin(ii)) {
                    CHECK(wfc -> IsValidPgid(ii) == true);
                    const Vx6_Attr &attr = wfc -> GetLSAttr(ii);
                    CHECK(attr.CmpEnable() == Vx6_Attr::Con);
                    CHECK(attr.LoadMode() == Vx6_Attr::Loff);
                    CHECK(wfc -> GetPinModeSignature(ii) != 0);
                    CHECK(wfc -> GetPinModeRowIndex(ii) >= 0);
                    const XS::PinModeRow *pmr = wfc -> GetPinModeRow(ii);
                    CHECK(pmr != NULL);
                    CHECK(wfc -> GetPinConfig(ii) == GetExpectConfig(ii, XS::WFCT_DIGHW));
                    if (mux_pins > UTL_GetPinMFromPgid(ii))
                        CHECK(mux_partners[ii] >= 0);		// This adapterboard is not setup for Mux so I cannot test the value
                    else
                        CHECK(mux_partners[ii] == -1);
                }
                else
                    CHECK(wfc -> IsValidPgid(ii) == false);
            }
            CHECK(TestLS(num_pins, wfc));
            int pin, si;
            XS::ResAllocator *RA = wfc -> GetResourceAllocator();
            const XS::ResAllocator *RA_const = RA;
            CHECK(RA != NULL);
            if (RA != NULL) {
                CHECK(RA -> GetNumSlices() == nslice);
                CHECK(RA -> GetWFCompiler(wfc -> GetWFCompilerId()) == wfc);        
            }
            for (si = 0; si < nslice; si++) {
                XS::WFCompilerSlice *wfc_slice = wfc -> GetSlice(si);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                    CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                    CHECK(wfc_slice -> GetSliceIndex() == si);
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                    CHECK(wfc_slice -> GetDomainName() != NULL);
                    CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                    CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);
                    for (pin = 0; pin < num_pins; pin++) {
                        if (CheckValidPin(pin)) {
                            CHECK(wfc_slice -> IsValidPgid(pin) == true);
                            CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                            int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const XS::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                                if (agroup != NULL) {			// can have holes
                                    CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                    CHECK(agroup -> GetPin() == pin);
                                    CHECK(agroup -> IsPeriodDash() == false);
                                    CHECK(agroup -> GetGenericCompiler().Valid());
                                    CHECK(agroup -> GetWFCGroup().Valid());
                                }
                            }
                            std::vector<std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > > timing(XS::NumWFCTypes);
                            XS::PinConfig conf = wfc -> GetPinConfig(pin);
                            for (int pc = 0; pc < XS::NumWFCTypes; pc++) {
                               XS::PinConfig lconf = XS::PinConfig(1 << pc);
                               if (lconf & conf)
                                   CHECK(wfc_slice -> GetTiming(lconf, pin, timing[pc]) == true);
                            }
                            CHECK(TestTiming(pin, conf, timing));
                        }
                        else {
                            CHECK(wfc_slice -> IsValidPgid(pin) == false);
                            CHECK(wfc_slice -> GetMasterPin(pin) < 0);
                        }
                    }
                    XS::ResAllocatorSlice *RAS = wfc_slice -> GetResourceAllocator();
                    if (RA != NULL) {
                        CHECK(RA -> GetSlice(si) == RAS);
                        CHECK(RA_const -> GetSlice(si) == RAS);
                        CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                        CHECK(RA_const -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                    }
                    CHECK(RAS != NULL);
                    if (RAS != NULL) {
                        CHECK(strcmp(RAS -> GetParentName(), "DIG") == 0);
                        CHECK(RAS -> GetSliceIndex() == si);
                        CHECK(RAS -> GetSlice() == wfc_slice -> GetSlice());
                        CHECK(RAS -> GetNumPins() == 64);
                        int overall_config = 0;
                        for (pin = 0; pin < num_pins; pin++) {
                            if (CheckValidPin(pin)) {
                                CHECK(RAS -> ValidPin(pin) == true);
                                CHECK(RAS -> GetPinConfig(pin) == wfc -> GetPinConfig(pin));
                                overall_config |= RAS -> GetPinConfig(pin);
                            }
                            else
                                CHECK(RAS -> ValidPin(pin) == false);
                            CHECK(RAS -> GetMasterPin(pin) == wfc_slice -> GetMasterPin(pin));
                        }
                        CHECK(RAS -> GetConfig() == XS::PinConfig(overall_config));
                    }
                    PinML pins = wfc1.GetPins(wfc_slice -> GetSlice());
                    CHECK(pins.GetNumPins() > 0);
                    int ngroups = wfc_slice -> GetNumGroups();
                    CHECK(ngroups == 4);
                    for (int gr = 0; gr < ngroups; gr++) {
                        const XS::WFCGroup *group = wfc_slice -> GetGroup(gr);
                        CHECK(group != NULL);
                        if (group != NULL) {
                            CHECK(group -> GetWFTName().Valid());
                            for (int per = 0; per < 1 /* XS::MaxPeriodValues */; per++) {
                                double period_val = group -> GetPeriod(per);
                                if ((period_val > 0.0) && (RAS != NULL)) {
                                    int per_ltsa = RAS -> GetPeriodLTSA(group -> GetWFTName());
                                    CHECK(per_ltsa >= 0);
                                    CHECK(TestPeriod(pins, per, period_val, per_ltsa));
                                }
                            }
                            CHECK(group -> GetNumClocks() > 0);
                            CHECK(group -> GetLocalExprId(0) >= 0);
                        }
                    }
                }
            }
            CheckCompEnable("DataPins", true);

            usetup.SetActivePins("PG2");
            bool testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG2", true));
            CHECK(CheckCompEnable("PG1", false));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));

            usetup.SetActivePins("PG1");
            testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", true));
            CHECK(CheckCompEnable("PG2", false));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));

            bool reload_ls = wfc -> ProcessEvent(UTL_WFC_PINMODE_LOAD_EVENT, 1, 0);
            CHECK(reload_ls == true);
            CHECK(CheckCompEnable("PG1", true));
            CHECK(CheckCompEnable("PG2", true));
            CHECK(CheckCompEnable("PG3", true));
            CHECK(CheckCompEnable("PG4", true));
        }
    }
    Expr::SetProcessType(EXPR_PROC_UI);
}

// ***************************************************************************** 

TEST(DWTests1)
{
    int setup_num = 4;
    UnitTestSetupObjects setupObjects("Test_20MHz");
    CHECK(setupObjects.Valid());
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            bool res_stage = wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0);
            CHECK(res_stage == true);
            bool postres_stage = wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0);
            CHECK(postres_stage == true);
            bool comp_stage = wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1, 0);
            CHECK(comp_stage == true);
            bool exec_stage = wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT, 0, 0);
            XS::PatSetupContext pscxt(wfc_id);

            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            xs_DumpFiles(*wfc, wfc1, *patsetup);
            CHECK(xs_TestCompileInfoGoldFile(*wfc, wfc1) == true);
            CHECK(xs_TestTimingValidateGoldFile(*wfc, wfc1, *patsetup) == true);
            int nslice = wfc -> GetNumSlices();
            CHECK(nslice == 1);
            CHECK(wfc -> FindSliceIndex(UTLDigitalSlice(0, 1)) == 0);
            CHECK(wfc -> GetResourceAllocator() != NULL);
            CHECK(strcmp(wfc -> GetParentName(), SetupNames[setup_num]) == 0);
            int num_pins = wfc -> GetNumPgids();
            CHECK(num_pins == 64);
            for (int ii = 0; ii < num_pins; ii++) {
                if (CheckValidPin(ii)) {
                    CHECK(wfc -> IsValidPgid(ii) == true);
                    const Vx6_Attr &attr = wfc -> GetLSAttr(ii);
                    CHECK(attr.CmpEnable() == Vx6_Attr::Con);
                    CHECK(attr.CmpDiffMode() == Vx6_Attr::CNoDiff);
                    if ((ii >= 9) && (ii <= 13))
                        CHECK(attr.LoadMode() == Vx6_Attr::Lnorm);
                    else
                        CHECK(attr.LoadMode() == Vx6_Attr::LVtt);
                    CHECK(wfc -> GetPinModeSignature(ii) != 0);
                    CHECK(wfc -> GetPinModeRowIndex(ii) >= 0);
                    const XS::PinModeRow *pmr = wfc -> GetPinModeRow(ii);
                    CHECK(pmr != NULL);
                    CHECK(wfc -> GetPinConfig(ii) == GetExpectConfig(ii, XS::WFCT_DIGHW));
                }
                else
                    CHECK(wfc -> IsValidPgid(ii) == false);
            }
            CHECK(TestLS(num_pins, wfc));
            int pin, si;
            XS::ResAllocator *RA = wfc -> GetResourceAllocator();
            const XS::ResAllocator *RA_const = RA;
            CHECK(RA != NULL);
            if (RA != NULL) {
                CHECK(RA -> GetNumSlices() == nslice);
                CHECK(RA -> GetWFCompiler(wfc -> GetWFCompilerId()) == wfc);        
            }
            for (si = 0; si < nslice; si++) {
                XS::WFCompilerSlice *wfc_slice = wfc -> GetSlice(si);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                    CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                    CHECK(wfc_slice -> GetSliceIndex() == si);
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                    CHECK(wfc_slice -> GetDomainName() != NULL);
                    CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                    CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);
                    for (pin = 0; pin < num_pins; pin++) {
                        if (CheckValidPin(pin)) {
                            CHECK(wfc_slice -> IsValidPgid(pin) == true);
                            CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                            int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const XS::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                                if (agroup != NULL) {			// can have holes
                                    CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                    CHECK(agroup -> GetPin() == pin);
                                    CHECK(agroup -> IsPeriodDash() == false);
                                    CHECK(agroup -> GetGenericCompiler().Valid());
                                    CHECK(agroup -> GetWFCGroup().Valid());
                                }
                            }
                            std::vector<std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > > timing(XS::NumWFCTypes);
                            XS::PinConfig conf = wfc -> GetPinConfig(pin);
                            for (int pc = 0; pc < XS::NumWFCTypes; pc++) {
                               XS::PinConfig lconf = XS::PinConfig(1 << pc);
                               if (lconf & conf)
                                   CHECK(wfc_slice -> GetTiming(lconf, pin, timing[pc]) == true);
                            }
                            CHECK(TestTiming(pin, conf, timing));
                        }
                        else {
                            CHECK(wfc_slice -> IsValidPgid(pin) == false);
                            CHECK(wfc_slice -> GetMasterPin(pin) < 0);
                        }
                    }
                    XS::ResAllocatorSlice *RAS = wfc_slice -> GetResourceAllocator();
                    if (RA != NULL) {
                        CHECK(RA -> GetSlice(si) == RAS);
                        CHECK(RA_const -> GetSlice(si) == RAS);
                        CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                        CHECK(RA_const -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                    }
                    CHECK(RAS != NULL);
                    if (RAS != NULL) {
                        CHECK(strcmp(RAS -> GetParentName(), "DataWave") == 0);
                        CHECK(RAS -> GetSliceIndex() == si);
                        CHECK(RAS -> GetSlice() == wfc_slice -> GetSlice());
                        CHECK(RAS -> GetNumPins() == 64);
                        int overall_config = 0;
                        for (pin = 0; pin < num_pins; pin++) {
                            if (CheckValidPin(pin)) {
                                CHECK(RAS -> ValidPin(pin) == true);
                                CHECK(RAS -> GetPinConfig(pin) == wfc -> GetPinConfig(pin));
                                overall_config |= RAS -> GetPinConfig(pin);
                            }
                            else
                                CHECK(RAS -> ValidPin(pin) == false);
                            CHECK(RAS -> GetMasterPin(pin) == wfc_slice -> GetMasterPin(pin));
                        }
                        CHECK(RAS -> GetConfig() == XS::PinConfig(overall_config));
                    }
                    PinML pins = wfc1.GetPins(wfc_slice -> GetSlice());
                    CHECK(pins.GetNumPins() > 0);
                    int ngroups = wfc_slice -> GetNumGroups();
                    CHECK(ngroups == 2);
                    for (int gr = 0; gr < ngroups; gr++) {
                        const XS::WFCGroup *group = wfc_slice -> GetGroup(gr);
                        CHECK(group != NULL);
                        if (group != NULL) {
                            CHECK(group -> GetWFTName().Valid());
                            for (int per = 0; per < 1 /* XS::MaxPeriodValues */; per++) {
                                double period_val = group -> GetPeriod(per);
                                if ((period_val > 0.0) && (RAS != NULL)) {
                                    int per_ltsa = RAS -> GetPeriodLTSA(group -> GetWFTName());
                                    CHECK(per_ltsa >= 0);
                                    CHECK(TestPeriod(pins, per, period_val, per_ltsa));
                                }
                            }
                            CHECK(group -> GetNumClocks() > 0);
                            CHECK(group -> GetLocalExprId(0) >= 0);
                        }
                    }
                }
            }
            CheckCompEnable("DataPins", true);

            usetup.SetActivePins("PG2");
            bool testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", false));
            CHECK(CheckCompEnable("PG2", true));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));

            usetup.SetActivePins("PG1");
            testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", true));
            CHECK(CheckCompEnable("PG2", false));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));
        }
    }
    Expr::SetProcessType(EXPR_PROC_UI);
}

// ***************************************************************************** 

TEST(DWTests2)
{
    EV_CURTP -> SetDisableAllCompression(true);
    int setup_num = 7;
    UnitTestSetupObjects setupObjects("Test_100MHz");
    CHECK(setupObjects.Valid());
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            bool res_stage = wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0);
            CHECK(res_stage == true);
            bool postres_stage = wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0);
            CHECK(postres_stage == true);
            bool comp_stage = wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1, 0);
            CHECK(comp_stage == true);
            bool exec_stage = wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT, 0, 0);
            XS::PatSetupContext pscxt(wfc_id);

            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            xs_DumpFiles(*wfc, wfc1, *patsetup);
            CHECK(xs_TestCompileInfoGoldFile(*wfc, wfc1) == true);
            CHECK(xs_TestTimingValidateGoldFile(*wfc, wfc1, *patsetup) == true);
            int nslice = wfc -> GetNumSlices();
            CHECK(nslice == 1);
            CHECK(wfc -> FindSliceIndex(UTLDigitalSlice(0, 2)) == 0);
            CHECK(wfc -> GetResourceAllocator() != NULL);
            CHECK(strcmp(wfc -> GetParentName(), SetupNames[setup_num]) == 0);
            int num_pins = wfc -> GetNumPgids();
            CHECK(num_pins == 64);
            for (int ii = 0; ii < num_pins; ii++) {
                if (CheckValidPin(ii)) {
                    CHECK(wfc -> IsValidPgid(ii) == true);
                    const Vx6_Attr &attr = wfc -> GetLSAttr(ii);
                    CHECK(attr.CmpEnable() == Vx6_Attr::Con);
                    CHECK(attr.CmpDiffMode() == Vx6_Attr::CNoDiff);
                    if ((ii >= 9) && (ii <= 13))
                        CHECK(attr.LoadMode() == Vx6_Attr::Lnorm);
                    else
                        CHECK(attr.LoadMode() == Vx6_Attr::LVtt);
                    CHECK(wfc -> GetPinModeSignature(ii) != 0);
                    CHECK(wfc -> GetPinModeRowIndex(ii) >= 0);
                    const XS::PinModeRow *pmr = wfc -> GetPinModeRow(ii);
                    CHECK(pmr != NULL);
                    CHECK(wfc -> GetPinConfig(ii) == GetExpectConfig(ii, XS::WFCT_DIGHW));
                }
                else
                    CHECK(wfc -> IsValidPgid(ii) == false);
            }
            CHECK(TestLS(num_pins, wfc));
            int pin, si;
            XS::ResAllocator *RA = wfc -> GetResourceAllocator();
            const XS::ResAllocator *RA_const = RA;
            CHECK(RA != NULL);
            if (RA != NULL) {
                CHECK(RA -> GetNumSlices() == nslice);
                CHECK(RA -> GetWFCompiler(wfc -> GetWFCompilerId()) == wfc);        
            }
            for (si = 0; si < nslice; si++) {
                XS::WFCompilerSlice *wfc_slice = wfc -> GetSlice(si);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                    CHECK(wfc_slice -> GetSlice().GetDataRatio() == 2);
                    CHECK(wfc_slice -> GetSliceIndex() == si);
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                    CHECK(wfc_slice -> GetDomainName() != NULL);
                    CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                    CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);
                    for (pin = 0; pin < num_pins; pin++) {
                        if (CheckValidPin(pin)) {
                            CHECK(wfc_slice -> IsValidPgid(pin) == true);
                            CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                            int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const XS::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                                if (agroup != NULL) {			// can have holes
                                    CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                    CHECK(agroup -> GetPin() == pin);
                                    CHECK(agroup -> IsPeriodDash() == false);
                                    CHECK(agroup -> GetGenericCompiler().Valid());
                                    CHECK(agroup -> GetWFCGroup().Valid());
                                }
                            }
                            std::vector<std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > > timing(XS::NumWFCTypes);
                            XS::PinConfig conf = wfc -> GetPinConfig(pin);
                            for (int pc = 0; pc < XS::NumWFCTypes; pc++) {
                               XS::PinConfig lconf = XS::PinConfig(1 << pc);
                               if (lconf & conf)
                                   CHECK(wfc_slice -> GetTiming(lconf, pin, timing[pc]) == true);
                            }
                            CHECK(TestTiming(pin, conf, timing));
                        }
                        else {
                            CHECK(wfc_slice -> IsValidPgid(pin) == false);
                            CHECK(wfc_slice -> GetMasterPin(pin) < 0);
                        }
                    }
                    XS::ResAllocatorSlice *RAS = wfc_slice -> GetResourceAllocator();
                    if (RA != NULL) {
                        CHECK(RA -> GetSlice(si) == RAS);
                        CHECK(RA_const -> GetSlice(si) == RAS);
                        CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                        CHECK(RA_const -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                    }
                    CHECK(RAS != NULL);
                    if (RAS != NULL) {
                        CHECK(strcmp(RAS -> GetParentName(), "DataWave2") == 0);
                        CHECK(RAS -> GetSliceIndex() == si);
                        CHECK(RAS -> GetSlice() == wfc_slice -> GetSlice());
                        CHECK(RAS -> GetNumPins() == 64);
                        int overall_config = 0;
                        for (pin = 0; pin < num_pins; pin++) {
                            if (CheckValidPin(pin)) {
                                CHECK(RAS -> ValidPin(pin) == true);
                                CHECK(RAS -> GetPinConfig(pin) == wfc -> GetPinConfig(pin));
                                overall_config |= RAS -> GetPinConfig(pin);
                            }
                            else
                                CHECK(RAS -> ValidPin(pin) == false);
                            CHECK(RAS -> GetMasterPin(pin) == wfc_slice -> GetMasterPin(pin));
                        }
                        CHECK(RAS -> GetConfig() == XS::PinConfig(overall_config));
                    }
                    PinML pins = wfc1.GetPins(wfc_slice -> GetSlice());
                    CHECK(pins.GetNumPins() > 0);
                    int ngroups = wfc_slice -> GetNumGroups();
                    CHECK(ngroups == 2);
                    for (int gr = 0; gr < ngroups; gr++) {
                        const XS::WFCGroup *group = wfc_slice -> GetGroup(gr);
                        CHECK(group != NULL);
                        if (group != NULL) {
                            CHECK(group -> GetWFTName().Valid());
                            for (int per = 0; per < 1 /* XS::MaxPeriodValues */; per++) {
                                double period_val = group -> GetPeriod(per);
                                if ((period_val > 0.0) && (RAS != NULL)) {
                                    int per_ltsa = RAS -> GetPeriodLTSA(group -> GetWFTName());
                                    CHECK(per_ltsa >= 0);
                                    CHECK(TestPeriod(pins, per, period_val, per_ltsa));
                                }
                            }
                            CHECK(group -> GetNumClocks() > 0);
                            CHECK(group -> GetLocalExprId(0) >= 0);
                        }
                    }
                }
            }
            CheckCompEnable("DataPins", true);

            usetup.SetActivePins("PG2");
            bool testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", false));
            CHECK(CheckCompEnable("PG2", true));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));

            usetup.SetActivePins("PG1");
            testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", true));
            CHECK(CheckCompEnable("PG2", false));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));
        }
    }
    EV_CURTP -> SetDisableAllCompression(false);		// restore
    Expr::SetProcessType(EXPR_PROC_UI);
}

// ***************************************************************************** 

TEST(DIGStressTests1)
{
    int setup_num = 5;
    UnitTestSetupObjects setupObjects("Test_100MHz");
    CHECK(setupObjects.Valid());
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            bool res_stage = wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0);
            CHECK(res_stage == true);
            bool postres_stage = wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0);
            CHECK(postres_stage == true);
            bool comp_stage = wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1, 0);
            CHECK(comp_stage == true);
            bool exec_stage = wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT, 0, 0);
            XS::PatSetupContext pscxt(wfc_id);

            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            xs_DumpFiles(*wfc, wfc1, *patsetup);
            CHECK(xs_TestCompileInfoGoldFile(*wfc, wfc1) == true);
            CHECK(xs_TestTimingValidateGoldFile(*wfc, wfc1, *patsetup) == true);
            int nslice = wfc -> GetNumSlices();
            CHECK(nslice == 1);
            CHECK(wfc -> FindSliceIndex(UTLDigitalSlice(0, 1)) == 0);
            CHECK(wfc -> GetResourceAllocator() != NULL);
            CHECK(strcmp(wfc -> GetParentName(), SetupNames[setup_num]) == 0);
            int num_pins = wfc -> GetNumPgids();
            CHECK(num_pins == 64);
            for (int ii = 0; ii < num_pins; ii++) {
                if (CheckValidPin(ii)) {
                    CHECK(wfc -> IsValidPgid(ii) == true);
                    const Vx6_Attr &attr = wfc -> GetLSAttr(ii);
                    CHECK(attr.CmpEnable() == Vx6_Attr::Con);
                    CHECK(attr.CmpDiffMode() == Vx6_Attr::CNoDiff);
                    if ((ii >= 9) && (ii <= 13))
                        CHECK(attr.LoadMode() == Vx6_Attr::Lnorm);
                    else
                        CHECK(attr.LoadMode() == Vx6_Attr::LVtt);
                    CHECK(wfc -> GetPinModeSignature(ii) != 0);
                    CHECK(wfc -> GetPinModeRowIndex(ii) >= 0);
                    const XS::PinModeRow *pmr = wfc -> GetPinModeRow(ii);
                    CHECK(pmr != NULL);
                    CHECK(wfc -> GetPinConfig(ii) == GetExpectConfig(ii, XS::WFCT_DIGHW));
                }
                else
                    CHECK(wfc -> IsValidPgid(ii) == false);
            }
            CHECK(TestLS(num_pins, wfc));
            int pin, si;
            XS::ResAllocator *RA = wfc -> GetResourceAllocator();
            const XS::ResAllocator *RA_const = RA;
            CHECK(RA != NULL);
            if (RA != NULL) {
                CHECK(RA -> GetNumSlices() == nslice);
                CHECK(RA -> GetWFCompiler(wfc -> GetWFCompilerId()) == wfc);        
            }
            for (si = 0; si < nslice; si++) {
                XS::WFCompilerSlice *wfc_slice = wfc -> GetSlice(si);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                    CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                    CHECK(wfc_slice -> GetSliceIndex() == si);
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                    CHECK(wfc_slice -> GetDomainName() != NULL);
                    CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                    CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);
                    for (pin = 0; pin < num_pins; pin++) {
                        if (CheckValidPin(pin)) {
                            CHECK(wfc_slice -> IsValidPgid(pin) == true);
                            CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                            int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const XS::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                                if (agroup != NULL) {			// can have holes
                                    CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                    CHECK(agroup -> GetPin() == pin);
                                    CHECK(agroup -> IsPeriodDash() == false);
                                    CHECK(agroup -> GetGenericCompiler().Valid());
                                    CHECK(agroup -> GetWFCGroup().Valid());
                                }
                            }
                            std::vector<std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > > timing(XS::NumWFCTypes);
                            XS::PinConfig conf = wfc -> GetPinConfig(pin);
                            for (int pc = 0; pc < XS::NumWFCTypes; pc++) {
                               XS::PinConfig lconf = XS::PinConfig(1 << pc);
                               if (lconf & conf)
                                   CHECK(wfc_slice -> GetTiming(lconf, pin, timing[pc]) == true);
                            }
                            CHECK(TestTiming(pin, conf, timing));
                        }
                        else {
                            CHECK(wfc_slice -> IsValidPgid(pin) == false);
                            CHECK(wfc_slice -> GetMasterPin(pin) < 0);
                        }
                    }
                    XS::ResAllocatorSlice *RAS = wfc_slice -> GetResourceAllocator();
                    if (RA != NULL) {
                        CHECK(RA -> GetSlice(si) == RAS);
                        CHECK(RA_const -> GetSlice(si) == RAS);
                        CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                        CHECK(RA_const -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                    }
                    CHECK(RAS != NULL);
                    if (RAS != NULL) {
                        CHECK(strcmp(RAS -> GetParentName(), "DIGStress") == 0);
                        CHECK(RAS -> GetSliceIndex() == si);
                        CHECK(RAS -> GetSlice() == wfc_slice -> GetSlice());
                        CHECK(RAS -> GetNumPins() == 64);
                        int overall_config = 0;
                        for (pin = 0; pin < num_pins; pin++) {
                            if (CheckValidPin(pin)) {
                                CHECK(RAS -> ValidPin(pin) == true);
                                CHECK(RAS -> GetPinConfig(pin) == wfc -> GetPinConfig(pin));
                                overall_config |= RAS -> GetPinConfig(pin);
                            }
                            else
                                CHECK(RAS -> ValidPin(pin) == false);
                            CHECK(RAS -> GetMasterPin(pin) == wfc_slice -> GetMasterPin(pin));
                        }
                        CHECK(RAS -> GetConfig() == XS::PinConfig(overall_config));
                    }
                    PinML pins = wfc1.GetPins(wfc_slice -> GetSlice());
                    CHECK(pins.GetNumPins() > 0);
                    int ngroups = wfc_slice -> GetNumGroups();
                    CHECK(ngroups == 16);
                    for (int gr = 0; gr < ngroups; gr++) {
                        const XS::WFCGroup *group = wfc_slice -> GetGroup(gr);
                        CHECK(group != NULL);
                        if (group != NULL) {
                            CHECK(group -> GetWFTName().Valid());
                            for (int per = 0; per < 1 /* XS::MaxPeriodValues */; per++) {
                                double period_val = group -> GetPeriod(per);
                                if ((period_val > 0.0) && (RAS != NULL)) {
                                    int per_ltsa = RAS -> GetPeriodLTSA(group -> GetWFTName());
                                    CHECK(per_ltsa >= 0);
                                    CHECK(TestPeriod(pins, per, period_val, per_ltsa));
                                }
                            }
                            CHECK(group -> GetNumClocks() > 0);
                            CHECK(group -> GetLocalExprId(0) >= 0);
                        }
                    }
                }
            }
            CheckCompEnable("DataPins", true);

            usetup.SetActivePins("PG2");
            bool testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", false));
            CHECK(CheckCompEnable("PG2", true));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));

            usetup.SetActivePins("PG1");
            testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", true));
            CHECK(CheckCompEnable("PG2", false));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));
        }
    }
    Expr::SetProcessType(EXPR_PROC_UI);
}
// ***************************************************************************** 

TEST(MSDStressTests1)
{
    int setup_num = 6;
    UnitTestSetupObjects setupObjects("Test_20MHz");
    CHECK(setupObjects.Valid());
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            bool res_stage = wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0);
            CHECK(res_stage == true);
            bool postres_stage = wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0);
            CHECK(postres_stage == true);
            bool comp_stage = wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1, 0);
            CHECK(comp_stage == true);
            bool exec_stage = wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT, 0, 0);
            XS::PatSetupContext pscxt(wfc_id);

            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            xs_DumpFiles(*wfc, wfc1, *patsetup);
            CHECK(xs_TestCompileInfoGoldFile(*wfc, wfc1) == true);
            CHECK(xs_TestTimingValidateGoldFile(*wfc, wfc1, *patsetup) == true);
            int nslice = wfc -> GetNumSlices();
            CHECK(nslice == 1);
            CHECK(wfc -> FindSliceIndex(UTLDigitalSlice(0, 1)) == 0);
            CHECK(wfc -> GetResourceAllocator() != NULL);
            CHECK(strcmp(wfc -> GetParentName(), SetupNames[setup_num]) == 0);
            int num_pins = wfc -> GetNumPgids();
            CHECK(num_pins == 64);
            for (int ii = 0; ii < num_pins; ii++) {
                if (CheckValidPin(ii)) {
                    CHECK(wfc -> IsValidPgid(ii) == true);
                    const Vx6_Attr &attr = wfc -> GetLSAttr(ii);
                    CHECK(attr.CmpEnable() == Vx6_Attr::Con);
                    CHECK(attr.CmpDiffMode() == Vx6_Attr::CNoDiff);
                    if ((ii >= 9) && (ii <= 13))
                        CHECK(attr.LoadMode() == Vx6_Attr::Lnorm);
                    else
                        CHECK(attr.LoadMode() == Vx6_Attr::LVtt);
                    CHECK(wfc -> GetPinModeSignature(ii) != 0);
                    CHECK(wfc -> GetPinModeRowIndex(ii) >= 0);
                    const XS::PinModeRow *pmr = wfc -> GetPinModeRow(ii);
                    CHECK(pmr != NULL);
                    CHECK(wfc -> GetPinConfig(ii) == GetExpectConfig(ii, XS::WFCT_MSDHW));
                }
                else
                    CHECK(wfc -> IsValidPgid(ii) == false);
            }
            CHECK(TestLS(num_pins, wfc));
            int pin, si;
            XS::ResAllocator *RA = wfc -> GetResourceAllocator();
            const XS::ResAllocator *RA_const = RA;
            CHECK(RA != NULL);
            if (RA != NULL) {
                CHECK(RA -> GetNumSlices() == nslice);
                CHECK(RA -> GetWFCompiler(wfc -> GetWFCompilerId()) == wfc);        
            }
            for (si = 0; si < nslice; si++) {
                XS::WFCompilerSlice *wfc_slice = wfc -> GetSlice(si);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                    CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                    CHECK(wfc_slice -> GetSliceIndex() == si);
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                    CHECK(wfc_slice -> GetDomainName() != NULL);
                    CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                    CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);
                    for (pin = 0; pin < num_pins; pin++) {
                        if (CheckValidPin(pin)) {
                            CHECK(wfc_slice -> IsValidPgid(pin) == true);
                            CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                            int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const XS::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                                if (agroup != NULL) {			// can have holes
                                    CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                    CHECK(agroup -> GetPin() == pin);
                                    CHECK(agroup -> IsPeriodDash() == false);
                                    CHECK(agroup -> GetGenericCompiler().Valid());
                                    CHECK(agroup -> GetWFCGroup().Valid());
                                }
                            }
                            std::vector<std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > > timing(XS::NumWFCTypes);
                            XS::PinConfig conf = wfc -> GetPinConfig(pin);
                            for (int pc = 0; pc < XS::NumWFCTypes; pc++) {
                               XS::PinConfig lconf = XS::PinConfig(1 << pc);
                               if (lconf & conf)
                                   CHECK(wfc_slice -> GetTiming(lconf, pin, timing[pc]) == true);
                            }
                            CHECK(TestTiming(pin, conf, timing));
                        }
                        else {
                            CHECK(wfc_slice -> IsValidPgid(pin) == false);
                            CHECK(wfc_slice -> GetMasterPin(pin) < 0);
                        }
                    }
                    XS::ResAllocatorSlice *RAS = wfc_slice -> GetResourceAllocator();
                    if (RA != NULL) {
                        CHECK(RA -> GetSlice(si) == RAS);
                        CHECK(RA_const -> GetSlice(si) == RAS);
                        CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                        CHECK(RA_const -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                    }
                    CHECK(RAS != NULL);
                    if (RAS != NULL) {
                        CHECK(strcmp(RAS -> GetParentName(), "MSDStress") == 0);
                        CHECK(RAS -> GetSliceIndex() == si);
                        CHECK(RAS -> GetSlice() == wfc_slice -> GetSlice());
                        CHECK(RAS -> GetNumPins() == 64);
                        int overall_config = 0;
                        for (pin = 0; pin < num_pins; pin++) {
                            if (CheckValidPin(pin)) {
                                CHECK(RAS -> ValidPin(pin) == true);
                                CHECK(RAS -> GetPinConfig(pin) == wfc -> GetPinConfig(pin));
                                overall_config |= RAS -> GetPinConfig(pin);
                            }
                            else
                                CHECK(RAS -> ValidPin(pin) == false);
                            CHECK(RAS -> GetMasterPin(pin) == wfc_slice -> GetMasterPin(pin));
                        }
                        CHECK(RAS -> GetConfig() == XS::PinConfig(overall_config));
                    }
                    PinML pins = wfc1.GetPins(wfc_slice -> GetSlice());
                    CHECK(pins.GetNumPins() > 0);
                    int ngroups = wfc_slice -> GetNumGroups();
                    CHECK(ngroups == 32);
                    for (int gr = 0; gr < ngroups; gr++) {
                        const XS::WFCGroup *group = wfc_slice -> GetGroup(gr);
                        CHECK(group != NULL);
                        if (group != NULL) {
                            CHECK(group -> GetWFTName().Valid());
                            for (int per = 0; per < 1 /* XS::MaxPeriodValues */; per++) {
                                double period_val = group -> GetPeriod(per);
                                if ((period_val > 0.0) && (RAS != NULL)) {
                                    int per_ltsa = RAS -> GetPeriodLTSA(group -> GetWFTName());
                                    CHECK(per_ltsa >= 0);
                                    CHECK(TestPeriod(pins, per, period_val, per_ltsa));
                                }
                            }
                            CHECK(group -> GetNumClocks() > 0);
                            CHECK(group -> GetLocalExprId(0) >= 0);
                        }
                    }
                }
            }
            CheckCompEnable("DataPins", true);

            usetup.SetActivePins("PG2");
            bool testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", false));
            CHECK(CheckCompEnable("PG2", true));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));

            usetup.SetActivePins("PG1");
            testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", true));
            CHECK(CheckCompEnable("PG2", false));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));
        }
    }
    Expr::SetProcessType(EXPR_PROC_UI);
}

// ***************************************************************************** 

static int xsFindWFIndex(const char *wftref, EVO_PatSetup *setup)
{
    if ((wftref != NULL) && (setup != NULL)) {
        int nwftref = setup -> GetNumWaveformRefs();
        for (int ii = 0; ii < nwftref; ii++) {
            std::string name = setup -> GetWaveformRef(ii);
            if (name == wftref)
                return ii;
        }
    }
    return -1;
}

TEST(CompTest1)
{
    int setup_num = 12;
    UnitTestSetupObjects setupObjects("Test_20MHz");
    CHECK(setupObjects.Valid());
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    UTLDigitalSetupSupport ds1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            bool res_stage = WCM -> ProcessEvent(wfc_id, UTL_WFC_RESOLVE_EVENT, 1, 0);
            CHECK(res_stage == true);
            bool postres_stage = WCM -> ProcessEvent(wfc_id, UTL_WFC_POST_RESOLVE_EVENT, 1, 0);
            CHECK(postres_stage == true);
            bool comp_stage = WCM -> ProcessEvent(wfc_id, UTL_WFC_COMPILE_EVENT, 1, 0);
            CHECK(comp_stage == true);
            /*bool exec_stage =*/ WCM -> ProcessEvent(wfc_id, UTL_WFC_EXECUTE_EVENT, 0, 0);
            XS::PatSetupContext pscxt(wfc_id);

            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            xs_DumpFiles(*wfc, wfc1, *patsetup);
            CHECK(xs_TestCompileInfoGoldFile(*wfc, wfc1) == true);
            int nslice = wfc -> GetNumSlices();
            CHECK(nslice == 1);
            CHECK(wfc -> FindSliceIndex(UTLDigitalSlice(0, 1)) == 0);
            CHECK(wfc -> GetResourceAllocator() != NULL);
            CHECK(strcmp(wfc -> GetParentName(), SetupNames[setup_num]) == 0);
            int num_pins = wfc -> GetNumPgids();
            CHECK(num_pins == 64);
            for (int ii = 0; ii < num_pins; ii++) {
                if (CheckValidPin(ii)) {
                    CHECK(wfc -> IsValidPgid(ii) == true);
                    const Vx6_Attr &attr = wfc -> GetLSAttr(ii);
                    CHECK(attr.CmpEnable() == Vx6_Attr::Con);
                    CHECK(attr.LoadMode() == Vx6_Attr::Loff);
                    CHECK(wfc -> GetPinModeSignature(ii) != 0);
                    CHECK(wfc -> GetPinModeRowIndex(ii) >= 0);
                    const XS::PinModeRow *pmr = wfc -> GetPinModeRow(ii);
                    CHECK(pmr != NULL);
                    CHECK(wfc -> GetPinConfig(ii) == GetExpectConfig2(ii));
                }
                else
                    CHECK(wfc -> IsValidPgid(ii) == false);
            }
            CHECK(TestLS(num_pins, wfc));
            int pin, si;
            XS::ResAllocator *RA = wfc -> GetResourceAllocator();
            const XS::ResAllocator *RA_const = RA;
            CHECK(RA != NULL);
            if (RA != NULL) {
                CHECK(RA -> GetNumSlices() == nslice);
                CHECK(RA -> GetWFCompiler(wfc -> GetWFCompilerId()) == wfc);        
            }
            for (si = 0; si < nslice; si++) {
                XS::WFCompilerSlice *wfc_slice = wfc -> GetSlice(si);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                    CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                    CHECK(wfc_slice -> GetSliceIndex() == si);
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                    CHECK(wfc_slice -> GetDomainName() != NULL);
                    CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                    CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);
                    for (pin = 0; pin < num_pins; pin++) {
                        if (CheckValidPin(pin)) {
                            CHECK(wfc_slice -> IsValidPgid(pin) == true);
                            CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                            int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const XS::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                                if (agroup != NULL) {			// can have holes
                                    CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                    CHECK(agroup -> GetPin() == pin);
                                    CHECK(agroup -> IsPeriodDash() == false);
                                    CHECK(agroup -> GetGenericCompiler().Valid());
                                    CHECK(agroup -> GetWFCGroup().Valid());
                                }
                            }
                            std::vector<std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > > timing(XS::NumWFCTypes);
                            XS::PinConfig conf = wfc -> GetPinConfig(pin);
                            for (int pc = 0; pc < XS::NumWFCTypes; pc++) {
                               XS::PinConfig lconf = XS::PinConfig(1 << pc);
                               if (lconf & conf)
                                   CHECK(wfc_slice -> GetTiming(lconf, pin, timing[pc]) == true);
                            }
                            CHECK(TestTiming(pin, conf, timing));
                        }
                        else {
                            CHECK(wfc_slice -> IsValidPgid(pin) == false);
                            CHECK(wfc_slice -> GetMasterPin(pin) < 0);
                        }
                    }
                    XS::ResAllocatorSlice *RAS = wfc_slice -> GetResourceAllocator();
                    if (RA != NULL) {
                        CHECK(RA -> GetSlice(si) == RAS);
                        CHECK(RA_const -> GetSlice(si) == RAS);
                        CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                        CHECK(RA_const -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                    }
                    CHECK(RAS != NULL);
                    if (RAS != NULL) {
                        CHECK(strcmp(RAS -> GetParentName(), "COMP") == 0);
                        CHECK(RAS -> GetSliceIndex() == si);
                        CHECK(RAS -> GetSlice() == wfc_slice -> GetSlice());
                        CHECK(RAS -> GetNumPins() == 64);
                        int overall_config = 0;
                        for (pin = 0; pin < num_pins; pin++) {
                            if (CheckValidPin(pin)) {
                                CHECK(RAS -> ValidPin(pin) == true);
                                CHECK(RAS -> GetPinConfig(pin) == wfc -> GetPinConfig(pin));
                                overall_config |= RAS -> GetPinConfig(pin);
                            }
                            else
                                CHECK(RAS -> ValidPin(pin) == false);
                            CHECK(RAS -> GetMasterPin(pin) == wfc_slice -> GetMasterPin(pin));
                        }
                        CHECK(RAS -> GetConfig() == XS::PinConfig(overall_config));
                    }
                    PinML pins = wfc1.GetPins(wfc_slice -> GetSlice());
                    CHECK(pins.GetNumPins() > 0);
                    int ngroups = wfc_slice -> GetNumGroups();
                    CHECK(ngroups == 4);
                    for (int gr = 0; gr < ngroups; gr++) {
                        const XS::WFCGroup *group = wfc_slice -> GetGroup(gr);
                        CHECK(group != NULL);
                        if (group != NULL) {
                            CHECK(group -> GetWFTName().Valid());
                            for (int per = 0; per < 1 /* XS::MaxPeriodValues */; per++) {
                                double period_val = group -> GetPeriod(per);
                                if ((period_val > 0.0) && (RAS != NULL)) {
                                    int per_ltsa = RAS -> GetPeriodLTSA(group -> GetWFTName());
                                    CHECK(per_ltsa >= 0);
                                    CHECK(TestPeriod(pins, per, period_val, per_ltsa));
                                }
                            }
                            CHECK(group -> GetNumClocks() > 0);
                            CHECK(group -> GetLocalExprId(0) >= 0);
                        }
                    }
			// positive testing, T2 should be by itself
                    ds1.AdjustPeriod("WFTCompT2.T0", FloatM(350e-9));
                    ds1.AdjustTiming(pins, "WFTCompT2.ROW1.Drive.Data", FloatM(13e-9));

			// negative testing, T1 and T3 should be compressed
                    ds1.AdjustPeriod("WFTCompT1.T0", FloatM(325e-9));
                    ds1.AdjustPeriod("WFTCompT3.T0", FloatM(315e-9));
                    ds1.AdjustTiming(pins, "WFTCompT1.ROW1.Drive.Data", FloatM(14e-9));
                    ds1.AdjustTiming(pins, "WFTCompT3.ROW1.Drive.Data", FloatM(15e-9));

                    int wf_index1 = xsFindWFIndex("T1", patsetup);
                    int wf_index3 = xsFindWFIndex("T3", patsetup);
                    patsetup -> SetDisableCompression(wf_index1, true);
                    patsetup -> SetDisableCompression(wf_index3, true);
                    res_stage = WCM -> ProcessEvent(wfc_id, UTL_WFC_RESOLVE_EVENT, 1, 0);
                    CHECK(res_stage == true);
                    postres_stage = WCM -> ProcessEvent(wfc_id, UTL_WFC_POST_RESOLVE_EVENT, 1, 0);
                    CHECK(postres_stage == true);
                    comp_stage = WCM -> ProcessEvent(wfc_id, UTL_WFC_COMPILE_EVENT, 1, 0);
                    CHECK(comp_stage == true);
                    /*exec_stage =*/ WCM -> ProcessEvent(wfc_id, UTL_WFC_EXECUTE_EVENT, 0, 0);
			// postive testing, T1 and T3 should no longer be compressed
                    ds1.AdjustPeriod("WFTCompT1.T0", FloatM(325e-9));
                    ds1.AdjustPeriod("WFTCompT3.T0", FloatM(315e-9));
                    ds1.AdjustTiming(pins, "WFTCompT1.ROW1.Drive.Data", FloatM(14e-9));
                    ds1.AdjustTiming(pins, "WFTCompT3.ROW1.Drive.Data", FloatM(15e-9));
                    patsetup -> SetDisableCompression(wf_index1, false);
                    patsetup -> SetDisableCompression(wf_index3, false);
                }
            }
        }
    }
    Expr::SetProcessType(EXPR_PROC_UI);
}

// ***************************************************************************** 
// ValidateTest1 tests for violation errors that occur on the edge of a spec.
// For example, Compare Window Width is specified to be no less than 1 ns.
// This test includes a PatternSetup with a Compare Window Width of exactly 1 ns to make sure this passes.
// The test checks for edges of specs for the following:
// --- Drive Pulse Width
// --- Compare Window Width
// --- Drive Retrigger
// --- Compare Retrigger
// --- Drive Pulse Width between periods

TEST(ValidateTest1)
{
    int setup_num = 13; // added VALSetup1 to SetupNames array
    UnitTestSetupObjects setupObjects("Test_100MHz"); 
    CHECK(setupObjects.Valid());
    UTL::PatternSetup usetup(SetupNames[setup_num]); // Added new pattern setup called VALSetup1 to .una
    CHECK(usetup.Valid());

    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            bool res_stage = wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0);
            CHECK(res_stage == true);
            bool postres_stage = wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0);
            CHECK(postres_stage == true);
            bool comp_stage = wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1, 0);
            CHECK(comp_stage == true);
            bool exec_stage = wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT, 0, 0);
            XS::PatSetupContext pscxt(wfc_id);

            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen
            
            xs_DumpFiles(*wfc, wfc1, *patsetup);
            CHECK(xs_TestTimingValidateGoldFile(*wfc, wfc1, *patsetup) == true); // VALSetup1.tval.gold file has expected results
        }
    }
}

// ***************************************************************************** 

TEST(MTDTests1)
{
    int setup_num = 8;
    UnitTestSetupObjects setupObjects("Test_100MHz");
    CHECK(setupObjects.Valid());
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            bool res_stage = wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0);
            CHECK(res_stage == true);
            bool postres_stage = wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0);
            CHECK(postres_stage == true);
            bool comp_stage = wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1, 0);
            CHECK(comp_stage == true);
            bool exec_stage = wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT, 0, 0);
            XS::PatSetupContext pscxt(wfc_id);

            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            xs_DumpFiles(*wfc, wfc1, *patsetup);
            CHECK(xs_TestCompileInfoGoldFile(*wfc, wfc1) == true);
            CHECK(xs_TestTimingValidateGoldFile(*wfc, wfc1, *patsetup) == true);
            int nslice = wfc -> GetNumSlices();
            CHECK(nslice == 3);
            CHECK(wfc -> FindSliceIndex(UTLDigitalSlice(0, 1)) == -1);
            CHECK(wfc -> GetResourceAllocator() != NULL);
            CHECK(strcmp(wfc -> GetParentName(), SetupNames[setup_num]) == 0);
            int num_pins = wfc -> GetNumPgids();
            PinML Sec3Pins("Sec3Pins");
            CHECK(num_pins == 64);
            for (int ii = 0; ii < num_pins; ii++) {
                if (CheckValidPin(ii)) {
                    CHECK(wfc -> IsValidPgid(ii) == true);
                    const Vx6_Attr &attr = wfc -> GetLSAttr(ii);
                    CHECK(attr.CmpEnable() == Vx6_Attr::Con);
                    CHECK(attr.CmpDiffMode() == Vx6_Attr::CNoDiff);
                    if ((ii >= 9) && (ii <= 13))
                        CHECK(attr.LoadMode() == Vx6_Attr::Lnorm);
                    else
                        CHECK(attr.LoadMode() == Vx6_Attr::LVtt);
                    CHECK(wfc -> GetPinModeSignature(ii) != 0);
                    CHECK(wfc -> GetPinModeRowIndex(ii) >= 0);
                    const XS::PinModeRow *pmr = wfc -> GetPinModeRow(ii);
                    CHECK(pmr != NULL);
                    CHECK(wfc -> GetPinConfig(ii) == GetExpectConfig(ii, (Sec3Pins >= UTL_GetPinMFromPgid(ii)) ? XS::WFCT_DIGHW : XS::WFCT_MSDHW));
                }
                else
                    CHECK(wfc -> IsValidPgid(ii) == false);
            }
            CHECK(TestLS(num_pins, wfc));
            int pin, si;
            XS::ResAllocator *RA = wfc -> GetResourceAllocator();
            const XS::ResAllocator *RA_const = RA;
            CHECK(RA != NULL);
            if (RA != NULL) {
                CHECK(RA -> GetNumSlices() == nslice);
                CHECK(RA -> GetWFCompiler(wfc -> GetWFCompilerId()) == wfc);        
            }
            for (si = 0; si < nslice; si++) {
                XS::WFCompilerSlice *wfc_slice = wfc -> GetSlice(si);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    XS::SliceSegContext seg(wfc_slice -> GetSlice());
                    CHECK(wfc_slice -> GetSlice().GetDomainId() > 0);
                    CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                    CHECK(wfc_slice -> GetSliceIndex() == si);
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                    CHECK(wfc_slice -> GetDomainName() != NULL);
                    CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                    CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);
                    PinML pins = wfc1.GetPins(wfc_slice -> GetSlice());
                    CHECK(pins.GetNumPins() > 0);
                    for (pin = 0; pin < num_pins; pin++) {
                        if (CheckValidPin(pin) && (pins >= UTL_GetPinMFromPgid(pin))) {
                            CHECK(wfc_slice -> IsValidPgid(pin) == true);
                            CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                            int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                            CHECK(nagroups > 0);
                            for (int ag = 0; ag < nagroups; ag++) {
                                const XS::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                                if (agroup != NULL) {			// can have holes
                                    CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                    CHECK(agroup -> GetPin() == pin);
                                    CHECK(agroup -> IsPeriodDash() == false);
                                    CHECK(agroup -> GetGenericCompiler().Valid());
                                    CHECK(agroup -> GetWFCGroup().Valid());
                                }
                            }
                            std::vector<std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > > timing(XS::NumWFCTypes);
                            XS::PinConfig conf = wfc -> GetPinConfig(pin);
                            for (int pc = 0; pc < XS::NumWFCTypes; pc++) {
                               XS::PinConfig lconf = XS::PinConfig(1 << pc);
                               if (lconf & conf)
                                   CHECK(wfc_slice -> GetTiming(lconf, pin, timing[pc]) == true);
                            }
                            CHECK(TestTiming(pin, conf, timing));
                        }
                        else {
                            CHECK(wfc_slice -> IsValidPgid(pin) == false);
                            CHECK(wfc_slice -> GetMasterPin(pin) < 0);
                        }
                    }
                    XS::ResAllocatorSlice *RAS = wfc_slice -> GetResourceAllocator();
                    if (RA != NULL) {
                        CHECK(RA -> GetSlice(si) == RAS);
                        CHECK(RA_const -> GetSlice(si) == RAS);
                        CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                        CHECK(RA_const -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                    }
                    CHECK(RAS != NULL);
                    if (RAS != NULL) {
                        CHECK(strcmp(RAS -> GetParentName(), "MTD") == 0);
                        CHECK(RAS -> GetSliceIndex() == si);
                        CHECK(RAS -> GetSlice() == wfc_slice -> GetSlice());
                        CHECK(RAS -> GetNumPins() <= 64);
                        int overall_config = 0;
                        for (pin = 0; pin < num_pins; pin++) {
                            if (CheckValidPin(pin) && (pins >= UTL_GetPinMFromPgid(pin))) {
                                CHECK(RAS -> ValidPin(pin) == true);
                                CHECK(RAS -> GetPinConfig(pin) == wfc -> GetPinConfig(pin));
                                overall_config |= RAS -> GetPinConfig(pin);
                            }
                            else
                                CHECK(RAS -> ValidPin(pin) == false);
                            CHECK(RAS -> GetMasterPin(pin) == wfc_slice -> GetMasterPin(pin));
                        }
                        CHECK(RAS -> GetConfig() == XS::PinConfig(overall_config));
                    }
                    int ngroups = wfc_slice -> GetNumGroups();
                    CHECK(ngroups == 4);
                    for (int gr = 0; gr < ngroups; gr++) {
                        const XS::WFCGroup *group = wfc_slice -> GetGroup(gr);
                        CHECK(group != NULL);
                        if (group != NULL) {
                            CHECK(group -> GetWFTName().Valid());
                            for (int per = 0; per < 1 /* XS::MaxPeriodValues */; per++) {
                                double period_val = group -> GetPeriod(per);
                                if ((period_val > 0.0) && (RAS != NULL)) {
                                    int per_ltsa = RAS -> GetPeriodLTSA(group -> GetWFTName());
                                    CHECK(per_ltsa >= 0);
                                    CHECK(TestPeriod(pins, per, period_val, per_ltsa));	// This cannot work without a rework of the FX1 simulator memory (write_TSPER, etc.)
                                }
                            }
                            CHECK(group -> GetNumClocks() > 0);
                            CHECK(group -> GetLocalExprId(0) >= 0);
                        }
                    }
                }
            }
            CheckCompEnable("DataPins", true);

            usetup.SetActivePins("PG2");
            bool testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", false));
            CHECK(CheckCompEnable("PG2", true));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));

            usetup.SetActivePins("PG1");
            testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", true));
            CHECK(CheckCompEnable("PG2", false));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));
        }
    }
    Expr::SetProcessType(EXPR_PROC_UI);
}

// ***************************************************************************** 

TEST(SectionTests)
{
    int setup_nums[] = { 9, 10, 11 };
    Expr::SetProcessType(EXPR_PROC_EXEC);
    for (int sec = 0; sec < sizeof(setup_nums)/sizeof(setup_nums[0]); sec++) {
        UTL::PatternSetup usetup(SetupNames[setup_nums[sec]]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_nums[sec]]);
        if (patsetup != NULL) {
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
        }
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
            // test program.
            XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
            XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                bool res_stage = wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0);
                CHECK(res_stage == true);
                bool postres_stage = wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0);
                CHECK(postres_stage == true);
                bool comp_stage = wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1, 0);
                CHECK(comp_stage == true);
                bool exec_stage = wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT, 0, 0);
    
                EV_Mcl &setup_mcl = patsetup -> GetMcl();
                setup_mcl.Execute();                        // causes timing callback to happen
    
                xs_DumpFiles(*wfc, wfc1, *patsetup);
                int nslice = wfc -> GetNumSlices();
                CHECK(nslice == 1);
                CHECK(wfc -> FindSliceIndex(UTLDigitalSlice(0, 1)) == 0);
                CHECK(wfc -> GetResourceAllocator() != NULL);
                CHECK(strcmp(wfc -> GetParentName(), SetupNames[setup_nums[sec]]) == 0);
                int num_pins = wfc -> GetNumPgids();
                CHECK(num_pins <= 64);
                CHECK(TestLS(num_pins, wfc));
                int pin, si;
                XS::ResAllocator *RA = wfc -> GetResourceAllocator();
                const XS::ResAllocator *RA_const = RA;
                CHECK(RA != NULL);
                if (RA != NULL) {
                    CHECK(RA -> GetNumSlices() == nslice);
                    CHECK(RA -> GetWFCompiler(wfc -> GetWFCompilerId()) == wfc);        
                }
                for (si = 0; si < nslice; si++) {
                    XS::WFCompilerSlice *wfc_slice = wfc -> GetSlice(si);
                    CHECK(wfc_slice != NULL);
                    if (wfc_slice != NULL) {
                        CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                        CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                        CHECK(wfc_slice -> GetSliceIndex() == si);
                        CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_nums[sec]]) == 0);
                        CHECK(wfc_slice -> GetDomainName() != NULL);
                        CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                        CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);
                        PinML pins = wfc1.GetPins(wfc_slice -> GetSlice());
                        CHECK(pins.GetNumPins() > 0);
                        for (pin = 0; pin < num_pins; pin++) {
                            if (CheckValidPin(pin) && (pins >= UTL_GetPinMFromPgid(pin))) {
                                CHECK(wfc_slice -> IsValidPgid(pin) == true);
                                CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                                int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                                CHECK(nagroups > 0);
                                for (int ag = 0; ag < nagroups; ag++) {
                                    const XS::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                                    if (agroup != NULL) {			// can have holes
                                        CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                        CHECK(agroup -> GetPin() == pin);
                                        CHECK(agroup -> IsPeriodDash() == false);
                                        CHECK(agroup -> GetGenericCompiler().Valid());
                                        CHECK(agroup -> GetWFCGroup().Valid());
                                    }
                                }
                                std::vector<std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > > timing(XS::NumWFCTypes);
                                XS::PinConfig conf = wfc -> GetPinConfig(pin);
                                for (int pc = 0; pc < XS::NumWFCTypes; pc++) {
                                   XS::PinConfig lconf = XS::PinConfig(1 << pc);
                               if (lconf & conf)
                                       CHECK(wfc_slice -> GetTiming(lconf, pin, timing[pc]) == true);
                                }
                                CHECK(TestTiming(pin, conf, timing));
                            }
                            else {
                                CHECK(wfc_slice -> IsValidPgid(pin) == false);
                                CHECK(wfc_slice -> GetMasterPin(pin) < 0);
                            }
                        }
                        XS::ResAllocatorSlice *RAS = wfc_slice -> GetResourceAllocator();
                        if (RA != NULL) {
                            CHECK(RA -> GetSlice(si) == RAS);
                            CHECK(RA_const -> GetSlice(si) == RAS);
                            CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                            CHECK(RA_const -> GetSlice(wfc_slice -> GetSlice()) == RAS);
                        }
                        CHECK(RAS != NULL);
                        if (RAS != NULL) {
                            CHECK(RAS -> GetSliceIndex() == si);
                            CHECK(RAS -> GetSlice() == wfc_slice -> GetSlice());
                            CHECK(RAS -> GetNumPins() <= 64);
                            int overall_config = 0;
                            for (pin = 0; pin < num_pins; pin++) {
                                if (CheckValidPin(pin) && (pins >= UTL_GetPinMFromPgid(pin))) {
                                    CHECK(RAS -> ValidPin(pin) == true);
                                    CHECK(RAS -> GetPinConfig(pin) == wfc -> GetPinConfig(pin));
                                    overall_config |= RAS -> GetPinConfig(pin);
                                }
                                else
                                    CHECK(RAS -> ValidPin(pin) == false);
                                CHECK(RAS -> GetMasterPin(pin) == wfc_slice -> GetMasterPin(pin));
                            }
                            CHECK(RAS -> GetConfig() == XS::PinConfig(overall_config));
                        }
                        int ngroups = wfc_slice -> GetNumGroups();
                        CHECK(ngroups == 4);
                        for (int gr = 0; gr < ngroups; gr++) {
                            const XS::WFCGroup *group = wfc_slice -> GetGroup(gr);
                            CHECK(group != NULL);
                            if (group != NULL) {
                                CHECK(group -> GetWFTName().Valid());
                                for (int per = 0; per < 1 /* XS::MaxPeriodValues */; per++) {
                                    double period_val = group -> GetPeriod(per);
                                    if ((period_val > 0.0) && (RAS != NULL)) {
                                        int per_ltsa = RAS -> GetPeriodLTSA(group -> GetWFTName());
                                        CHECK(per_ltsa >= 0);
                                        CHECK(TestPeriod(pins, per, period_val, per_ltsa));	// need vseg handling
                                    }
                                }
                                CHECK(group -> GetNumClocks() > 0);
                                CHECK(group -> GetLocalExprId(0) >= 0);
                            }
                        }
                    }
                }
            }
        }
    }
    Expr::SetProcessType(EXPR_PROC_UI);
}
    
// ***************************************************************************** 

TEST(DIGNegativeTests)
{
    int setup_num = 5;
    UTL_GateModelDriverCalls(false);
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        XS::PatSetupContext pscxt(wfc_id);
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            UTL::Pattern pat1("DIGStress1");
            CHECK(pat1.Valid());
		// WFCompiler::CalculateHWMode error, also catches an DIGHWAGInfo::Build error
            UTL::StringS vec_data = pat1.GetAliasData(7);
            char save_alias5 = vec_data[5];
            char save_alias34 = vec_data[34];
            vec_data[5] = '-';						// change to '-' which requires MSD HW mode
            vec_data[34] = '-';
            pat1.SetAliasData(7, vec_data);
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
            vec_data[5] = save_alias5;					// restore
            vec_data[34] = save_alias34;				// restore
            pat1.SetAliasData(7, vec_data);
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);;
		// WFCompilerSlice::ValidateInputs errors
            patsetup -> SetWaveformTable(1, 0, "DSTRW01_fail1");	// Swap in a WaveformTable with Crazy waveforms
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
            patsetup -> SetWaveformTable(1, 0, "DSTRW01");		// restore
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
            patsetup -> SetWaveformTable(2, 0, "DSTRW02_fail2");	// Swap in a WaveformTable with missing edges, will also hit DIGHDAGInfo::Build
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
            patsetup -> SetWaveformTable(2, 0, "DSTRW02");		// restore
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
		// WFCompilerSlice::ResolveAliasGroups errors
            patsetup -> SetWaveformTable(10, 0, "DSTRW10_fail3");	// Swap in a WaveformTable with compare window on HD pins
            patsetup -> SetWaveformTable(11, 0, "DSTRW11_fail3");	// Swap in a WaveformTable with SBC on HD pins
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
            patsetup -> SetWaveformTable(10, 0, "DSTRW10");		// restore
            patsetup -> SetWaveformTable(11, 0, "DSTRW11");		// restore
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
		// WFCGroup::ResolvePeriods errors
            patsetup -> SetWaveformTable(9, 0, "DSTRW09_fail4");	// Swap in a WaveformTable with period pointing to undefined Param
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
            patsetup -> SetWaveformTable(9, 0, "DSTRW09");		// restore
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
		// PinModeRow::Validate error
            EVM_PinModes *pin_modes = patsetup -> GetPinModesControl();
            if (pin_modes != NULL) {
                pin_modes -> SetRowCell(0, EV_PM_MUX, "Mux:QuadPin");
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
                pin_modes -> SetRowCell(0, EV_PM_MUX, "Mux:None");	// restore
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);

                pin_modes -> SetRowCell(0, EV_PM_COMPARE, "Cmp:SrcSync");
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
                pin_modes -> SetRowCell(0, EV_PM_COMPARE, "Cmp:Pattern");	// restore
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);

                pin_modes -> SetRowCell(0, EV_PM_TERMINATION, "Term:HVTT");
                pin_modes -> SetRowCell(0, 9, EV_PM_TERMINATION, "Term:HVTT");
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
                pin_modes -> SetRowCell(0, EV_PM_TERMINATION, "Term:VTT");		// restore
                pin_modes -> SetRowCell(0, 9, EV_PM_TERMINATION, "Term:ActiveLoad");	// restore
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);

                pin_modes -> SetRowCell(0, 9, EV_PM_TERMINATION, "Term:VTT");
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
                pin_modes -> SetRowCell(0, 9, EV_PM_TERMINATION, "Term:ActiveLoad");	// restore
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);

                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:Input");
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:None");		// restore
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);

                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:Output");
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:None");		// restore
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);

                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:Bidirect");
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:None");		// restore
                CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
            }
		// RA_PeriodMap::FullResolve error
            StringS save_wft = pat1.GetWFTRefName(124);
	    pat1.SetWFTRefName(124, "W16");
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
	    pat1.SetWFTRefName(124, save_wft);				// restore
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
		// RA_HWLTSMap::FullResolve error, also catches RA_HDLTSMap::FullResolve error
            vec_data = pat1.GetAliasData(30);
            char save_alias31 = vec_data[31];
            vec_data[31] = 'X';				// Pin 31 is both HW and HD
            pat1.SetAliasData(30, vec_data);
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
            vec_data[31] = save_alias31;				// restore
            pat1.SetAliasData(30, vec_data);
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);;
        }
    }
    UTL_GateModelDriverCalls(true);
}

// ***************************************************************************** 

TEST(MSDNegativeTests)
{
    int setup_num = 6;
    UTL_GateModelDriverCalls(false);
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        XS::PatSetupContext pscxt(wfc_id);
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            UTL::Pattern pat1("MSDStress1");
            CHECK(pat1.Valid());
		// MSDHDAGInfo::Build errors
            patsetup -> SetWaveformTable(1, 0, "MSTRT01_fail1");	// Swap in a WaveformTable with RZ and compare window on HD pins
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
            patsetup -> SetWaveformTable(1, 0, "MSTRT01");		// restore
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
            patsetup -> SetWaveformTable(2, 0, "MSTRT02_fail2");	// Swap in a WaveformTable with opposing on and off timing
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
            patsetup -> SetWaveformTable(2, 0, "MSTRT02");		// restore
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
		// WFCGroup::ResolvePeriods errors
            patsetup -> SetWaveformTable(8, 0, "MSTRT08_fail3");	// Swap in a WaveformTable with period pointing to undefined Param
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
            patsetup -> SetWaveformTable(8, 0, "MSTRT08");		// restore
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
		// RA_PeriodMap::FullResolve error
            StringS save_wft = pat1.GetWFTRefName(189);
	    pat1.SetWFTRefName(189, "T32");
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == false);
	    pat1.SetWFTRefName(189, save_wft);				// restore
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
        }
    }
    // Negative test for period dash in MSD mode using an alias character which is not used by other wftrefs in patternsetup
    setup_num = 22;
    UTL::PatternSetup usetup2(SetupNames[setup_num]);
    CHECK(usetup2.Valid());
    EVO_PatSetup *patsetup2 = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup2 != NULL) {
        CHECK(((BaseSymbol *)patsetup2) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id2 = usetup2.GetIdentifier();
    UTLWFCompilerSupport wfc2(wfc_id2);
    CHECK(wfc2.Valid() && (patsetup2 != NULL));
    if (wfc2.Valid()) {
        XS::PatSetupContext pscxt(wfc_id2);
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc2 = WCM -> GetWFCompiler(wfc_id2);
        CHECK(wfc2 != NULL);
        if (wfc2 != NULL) {
            EV_Mcl &setup_mcl = patsetup2 -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            UTL::Pattern pat2("MSDFormats2");
            CHECK(pat2.Valid());
	    CHECK(((BaseSymbol *)patsetup2) -> ExecPrep() == true);
	    	
            UTL::StringS vec_data = pat2.GetAliasData(9);
            char save_alias0 = vec_data[0];
            vec_data[0] = '1';						
            pat2.SetAliasData(9, vec_data);
	    CHECK(((BaseSymbol *)patsetup2) -> ExecPrep() == false);
	    
	    vec_data[0] = save_alias0;
	    pat2.SetAliasData(9, vec_data);
	    CHECK(((BaseSymbol *)patsetup2) -> ExecPrep() == true);
	}
    }	        
    UTL_GateModelDriverCalls(true);
}

// ***************************************************************************** 

static void DumpXlationTables()
{
    if (DumpTranslationTables) {
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        FILE *fp = fopen("XS_HW_Drive.txt", "w");
        if (fp != NULL) {
            WCM -> DumpTranslationTable(XS::WFCompilerManager::HW_Drive, fp, 0);
            fclose(fp);
        }
        fp = fopen("XS_HW_Compare.txt", "w");
        if (fp != NULL) {
            WCM -> DumpTranslationTable(XS::WFCompilerManager::HW_Compare, fp, 0);
            fclose(fp);
        }
        fp = fopen("XS_HD_Drive.txt", "w");
        if (fp != NULL) {
            WCM -> DumpTranslationTable(XS::WFCompilerManager::HD_Drive, fp, 0);
            fclose(fp);
        }
        fp = fopen("XS_HD_Compare.txt", "w");
        if (fp != NULL) {
            WCM -> DumpTranslationTable(XS::WFCompilerManager::HD_Compare, fp, 0);
            fclose(fp);
        }
    }
}

// ***************************************************************************** 

const int NumHWDrive = 2618;			// This will need updated if the TranslationTable algorithm is changed.
const int NumHWCompare = 22806;		// This will need updated if the TranslationTable algorithm is changed.
const int NumHDDrive = 2618;			// This will need updated if the TranslationTable algorithm is changed.
const int NumHDCompare = 364;			// This will need updated if the TranslationTable algorithm is changed.

TEST(TranslationTable)
{
    int hwtype = xs_GetHardwareType("FX1");
    CHECK(hwtype >= 0);
    if (hwtype >= 0) {
        xs_LoadTT();
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        const UTL_WaveformLib &dr_hwm = WCM -> GetTranslationTable(XS::WFCompilerManager::HW_Drive);
        int num_dr_hwm = dr_hwm.GetNumWaveforms();
        CHECK(num_dr_hwm == NumHWDrive);
        fprintf(stdout, "HW Drive has %d waveforms\n", num_dr_hwm);

        const UTL_WaveformLib &cp_hwm = WCM -> GetTranslationTable(XS::WFCompilerManager::HW_Compare);
        int num_cp_hwm = cp_hwm.GetNumWaveforms();
        CHECK(num_cp_hwm == NumHWCompare);
        CHECK(cp_hwm.GetNumWaveforms() > 0);
        fprintf(stdout, "HW Compare has %d waveforms\n", num_cp_hwm);

        const UTL_WaveformLib &dr_hdm = WCM -> GetTranslationTable(XS::WFCompilerManager::HD_Drive);
        int num_dr_hdm = dr_hdm.GetNumWaveforms();
        CHECK(num_dr_hdm == NumHDDrive);
        fprintf(stdout, "HD Drive has %d waveforms\n", num_dr_hdm);

        const UTL_WaveformLib &cp_hdm = WCM -> GetTranslationTable(XS::WFCompilerManager::HD_Compare);
        int num_cp_hdm = cp_hdm.GetNumWaveforms();
        CHECK(num_cp_hdm == NumHDCompare);
        fprintf(stdout, "HD Compare has %d waveforms\n", num_cp_hdm);

        DumpXlationTables();
    }
}

TEST(MSDHWModeTest1)
{
    int setup_num = 14;
    UTL_GateModelDriverCalls(false);
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        XS::PatSetupContext pscxt(wfc_id);
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            UTL::Pattern pat1("MSDEitherHW1");
            CHECK(pat1.Valid());
            UTL::StringS vec_data = pat1.GetAliasData(7);
            char save_alias5 = vec_data[5];
            vec_data[5] = '-';						
            pat1.SetAliasData(7, vec_data);
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
            vec_data[5] = save_alias5;					// restore
            pat1.SetAliasData(7, vec_data);
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);;
	}
    }    
    UTL_GateModelDriverCalls(true); 
        
}

TEST(MSDHWModeTest2)
{
    int setup_num = 15;
    UTL_GateModelDriverCalls(false);
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        XS::PatSetupContext pscxt(wfc_id);
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            UTL::Pattern pat1("MSDEitherHW2");
            CHECK(pat1.Valid());
            UTL::StringS vec_data = pat1.GetAliasData(9);
            char save_alias1 = vec_data[1];
            vec_data[1] = '-';						
            pat1.SetAliasData(9, vec_data);
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
            vec_data[1] = save_alias1;					// restore
            pat1.SetAliasData(9, vec_data);
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);;
	}
    }    
    
    UTL_GateModelDriverCalls(true);     
}
TEST(DIGHWModeTest1)
{
    int setup_num = 16;
    UTL_GateModelDriverCalls(false);
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        XS::PatSetupContext pscxt(wfc_id);
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            UTL::Pattern pat1("DIGEitherHW1");
            CHECK(pat1.Valid());
            UTL::StringS vec_data = pat1.GetAliasData(1);
            char save_alias3 = vec_data[3];
            vec_data[3] = 'C';						
            pat1.SetAliasData(1, vec_data);
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
            vec_data[3] = save_alias3;					// restore
            pat1.SetAliasData(1, vec_data);
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);;
	}
    }    
    UTL_GateModelDriverCalls(true); 
        
}

TEST(DIGHWModeTest2)
{
    int setup_num = 17;
    UTL_GateModelDriverCalls(false);
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        XS::PatSetupContext pscxt(wfc_id);
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            UTL::Pattern pat1("DIGEitherHW2");
            CHECK(pat1.Valid());
            UTL::StringS vec_data = pat1.GetAliasData(1);
            char save_alias12 = vec_data[12];
            vec_data[12] = 'C';						
            pat1.SetAliasData(1, vec_data);
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);
            vec_data[12] = save_alias12;					// restore
            pat1.SetAliasData(1, vec_data);
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == true);;
	}
    }    
    
    UTL_GateModelDriverCalls(true);     
}

TEST(HWModeNegativeTest)
{
    int setup_num = 18;
    UTL_GateModelDriverCalls(false);
    UTL::PatternSetup usetup1(SetupNames[setup_num]);
    CHECK(usetup1.Valid());
    EVO_PatSetup *patsetup1 = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup1 != NULL) {
        CHECK(((BaseSymbol *)patsetup1) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    
    setup_num = 19;
    UTL::PatternSetup usetup2(SetupNames[setup_num]);
    CHECK(usetup2.Valid());
    EVO_PatSetup *patsetup2 = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup2 != NULL) {
        CHECK(((BaseSymbol *)patsetup2) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    
    setup_num = 20;
    UTL::PatternSetup usetup3(SetupNames[setup_num]);
    CHECK(usetup3.Valid());
    EVO_PatSetup *patsetup3 = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup3 != NULL) {
        CHECK(((BaseSymbol *)patsetup3) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup3.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup3 != NULL));
    if (wfc1.Valid()) {
        XS::PatSetupContext pscxt(wfc_id);
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            EV_Mcl &setup_mcl = patsetup3 -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen

            UTL::Pattern pat1("DIGHW2");
            CHECK(pat1.Valid());
            UTL::StringS vec_data = pat1.GetAliasData(1);
            char save_alias12 = vec_data[12];
            vec_data[12] = '-';						// change to '-' which requires MSD HW mode
            pat1.SetAliasData(1, vec_data);
            CHECK(((BaseSymbol *)patsetup3) -> ExecPrep() == false);
            vec_data[12] = save_alias12;					// restore
            pat1.SetAliasData(1, vec_data);
            CHECK(((BaseSymbol *)patsetup3) -> ExecPrep() == true);;
	}
    }
    // Negative test for Period Dash(-) in Dig mode
    setup_num = 21; 
    UTL::PatternSetup usetup4(SetupNames[setup_num]);
    CHECK(usetup4.Valid());
    EVO_PatSetup *patsetup4 = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup4 != NULL) {
        CHECK(((BaseSymbol *)patsetup4) -> ExecPrep() == true);
    }
    unsigned int wfc_id4 = usetup4.GetIdentifier();
    UTLWFCompilerSupport wfc4(wfc_id4);
    CHECK(wfc4.Valid() && (patsetup4 != NULL));
    if (wfc4.Valid()) {
        XS::PatSetupContext pscxt(wfc_id4);
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc_4 = WCM -> GetWFCompiler(wfc_id4);
        CHECK(wfc_4 != NULL);
        if (wfc_4 != NULL) {
            EV_Mcl &setup_mcl = patsetup4 -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen
        
            UTL::Pattern pat4("DIGHW4");
            CHECK(pat4.Valid());
            StringS save_wft = pat4.GetWFTRefName(12);
	    pat4.SetWFTRefName(12, "-");
            CHECK(((BaseSymbol *)patsetup4) -> ExecPrep() == false); // should cause error with period dash
	    pat4.SetWFTRefName(12, save_wft);
            CHECK(((BaseSymbol *)patsetup4) -> ExecPrep() == true);
            
            UTL::StringS vec_data = pat4.GetAliasData(12);
            char save_alias0 = vec_data[0];
            vec_data[0] = '-';						
            pat4.SetAliasData(12, vec_data);
	    pat4.SetWFTRefName(12, "-");
            CHECK(((BaseSymbol *)patsetup4) -> ExecPrep() == false); // should cause error with marker and period dash
            // restore
	    pat4.SetWFTRefName(12, save_wft);
            vec_data[0] = save_alias0;
            pat4.SetAliasData(12, vec_data);
            CHECK(((BaseSymbol *)patsetup4) -> ExecPrep() == true);
        }
    }
    
    UTL_GateModelDriverCalls(true);    
}

TEST(MSDIOValidateTest)
{
    int setup_num = 23;
    UnitTestSetupObjects setupObjects("Test_100MHz");
    CHECK(setupObjects.Valid());
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE); // will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1, 0) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT, 0, 0) == true);
            XS::PatSetupContext pscxt(wfc_id);

            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen
            CHECK(xs_TestTimingValidateGoldFile(*wfc, wfc1, *patsetup) == true);
        }
    }

}

TEST(DIGIOValidateTest)
{
    int setup_num = 24;
    UnitTestSetupObjects setupObjects("Test_100MHz");
    CHECK(setupObjects.Valid());
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    Expr::SetProcessType(EXPR_PROC_EXEC);
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE); // will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or
        // test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT, 1, 0) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT, 0, 0) == true);
            XS::PatSetupContext pscxt(wfc_id);

            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();                        // causes timing callback to happen
            CHECK(xs_TestTimingValidateGoldFile(*wfc, wfc1, *patsetup) == true);
        }
    }

}
// ***************************************************************************** 
// This test needs to the be next to last test. If adding a new PatternSetup to
// this suite, please add it above this test.

TEST(DestructorTest)
{
    XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
    int ii;
    for (ii = 0; ii < (sizeof(SetupNames)/sizeof(SetupNames[0])); ii++) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii]);
        if (patsetup != NULL) {
            unsigned int wfc_id = patsetup -> GetDigitalId();
            XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id, false);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                delete wfc;
                CHECK(WCM -> GetWFCompiler(wfc_id, false) == NULL);
            }
        }
    }
    XS::ResAllocatorManager *RAM = XS::ResAllocatorManager::instance();
    CHECK(RAM != NULL);
    int num_ra = RAM -> GetNumResourceAllocators();
    CHECK(num_ra > 0);
    for (ii = 0; ii < num_ra; ii++)
        CHECK(RAM -> GetResourceAllocator(ii, false) == NULL);
}

// ***************************************************************************** 
// This test needs to the last test. If adding a new PatternSetup to this suite,
// please add it above the DestructorTest.
// This test will recreate all the GX::WFCompilers and Resolve them in the order that
// the system software does.

TEST(Interleaved)
{
    Expr::SetProcessType(EXPR_PROC_EXEC);
    XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
    int ii;
    for (ii = 0; ii < (sizeof(SetupNames)/sizeof(SetupNames[0])); ii++) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii]);
        if (patsetup != NULL) {
            unsigned int wfc_id = patsetup -> GetDigitalId();
            CHECK(WCM -> ProcessEvent(wfc_id, UTL_WFC_RESOLVE_EVENT, 1) == true);
        }
    }
    for (ii = 0; ii < (sizeof(SetupNames)/sizeof(SetupNames[0])); ii++) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii]);
        if (patsetup != NULL) {
            unsigned int wfc_id = patsetup -> GetDigitalId();
            CHECK(WCM -> ProcessEvent(wfc_id, UTL_WFC_POST_RESOLVE_EVENT, 1) == true);
        }
    }
    for (ii = 0; ii < (sizeof(SetupNames)/sizeof(SetupNames[0])); ii++) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii]);
        if (patsetup != NULL) {
            unsigned int wfc_id = patsetup -> GetDigitalId();
            CHECK(WCM -> ProcessEvent(wfc_id, UTL_WFC_COMPILE_EVENT, 1) == true);
        }
    }
    for (ii = 0; ii < (sizeof(SetupNames)/sizeof(SetupNames[0])); ii++) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii]);
        if (patsetup != NULL) {
            unsigned int wfc_id = patsetup -> GetDigitalId();
            CHECK(WCM -> ProcessEvent(wfc_id, UTL_WFC_EXECUTE_EVENT) == true);
        }
    }
    Expr::SetProcessType(EXPR_PROC_UI);
}

// ***************************************************************************** 

static int TestSegid(int test_seg, bool show_segs = false)
{
    int error_flag = 0, ret = 0;
    int save_segen = tr_read_int(TPA_0, SEGEN, ~0, &error_flag) & 0xFFFF;
    tr_write_int(SEGEN, ~0, 0x1FFFF, 0);
    if (show_segs)
        fprintf(stdout, "SEGID = ");
    for (int slot = 0; slot < 32; slot++) {
        int seg = tr_read_int(TPA_0, SEGID, ~(slot * PINS_PER_PE), &error_flag);
        if (seg == test_seg)
            ret++;
        if (show_segs)
            if ((slot & 3) == 3) 
                fprintf(stdout, "%2d, ", seg); 
            else 
                fprintf(stdout, "%2d,", seg);
    }
    if (show_segs)
        fprintf(stdout, "\n");
    tr_write_int(SEGEN, ~0, 0x10000 | save_segen, 0);
    return ret;
}
// ***************************************************************************** 

TEST(SegmentId)
{
    Expr::SetProcessType(EXPR_PROC_EXEC);
    std::vector<unsigned int> wfcids, num_bds, nsids;
    UTL::PatternSetup usetup1(SetupNames[9]);
    CHECK(usetup1.Valid());
    wfcids.push_back(usetup1.GetIdentifier());
    nsids.push_back(UTLDigitalSetupSupport(wfcids.back()).GetPatternNameSpace().GetID());
    num_bds.push_back(9);		// 9 boards in Sec1
    UTL::PatternSetup usetup2(SetupNames[10]);
    CHECK(usetup2.Valid());
    wfcids.push_back(usetup2.GetIdentifier());
    nsids.push_back(UTLDigitalSetupSupport(wfcids.back()).GetPatternNameSpace().GetID());
    num_bds.push_back(12);		// 12 boards in Sec1
    UTL::PatternSetup usetup3(SetupNames[11]);
    CHECK(usetup3.Valid());
    wfcids.push_back(usetup3.GetIdentifier());
    nsids.push_back(UTLDigitalSetupSupport(wfcids.back()).GetPatternNameSpace().GetID());
    num_bds.push_back(10);		// 10 boards in Sec1
					// 9 + 12 + 10 = 31 : Slot116 is not used

    int sec;
    for (sec = 0; sec < wfcids.size(); sec++) {
        CHECK(XS::ResAllocatorManager::ConfigurePatSetup(wfcids[sec]) == true);
        CHECK(XS::ResAllocatorManager::ConfigureNamespace(nsids[sec]) == true);
    }

    XS::ResAllocatorManager::ResetSegments(0);
    CHECK(TestSegid(0, false) == 32);
    XS::ResAllocatorManager::ResetSegments(15);
    CHECK(TestSegid(0, false) == 0);
    CHECK(TestSegid(15, false) == 32);
	// Test stand alone PatSetup
    XS::ResAllocatorManager *RA = XS::ResAllocatorManager::instance();
    CHECK(RA != NULL);
    if (RA != NULL) {
        for (sec = 0; sec < wfcids.size(); sec++) {
            CHECK(RA -> GetCurrentPhySegment() == 0xFFFF);
            CHECK(RA -> GetPhyStackSize() == 1);
            CHECK(RA -> SetPatSetup(wfcids[sec], true) == true);
            CHECK(RA -> GetCurrentPhySegment() == 0x1);
            CHECK(RA -> GetPhyStackSize() == 2);
            CHECK(TestSegid(0, false) == num_bds[sec]);
            CHECK(RA -> GetPhySegment() == 0x1);
            CHECK(RA -> GetPhySegment(SITE_6) == 0x1);
            CHECK(RA -> GetPhySegment(UTLDigitalSlice(0, 1)) == 0x1);
            CHECK(RA -> GetPhySegment(UTLDigitalSlice(0, 1), SITE_8) == 0x1);
            CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcids[sec])) == 0x1);
            CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcids[sec], SITE_2)) == 0x1);
            CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcids[sec], UTLDigitalSlice(0, 1))) == 0x1);
            CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcids[sec], UTLDigitalSlice(0, 1), SITE_4)) == 0x1);
            {
                XS::SliceSegContext slice_cxt(UTLDigitalSlice(0, 1));
                CHECK(RA -> GetCurrentPhySegment() == 0x1);
                CHECK(RA -> GetPhyStackSize() == 3);
                {
                    XS::SliceSegContext site_cxt(UTLDigitalSlice(0, 1), UTL::NO_SITES);
                    CHECK(RA -> GetCurrentPhySegment() == 0x1);
                    CHECK(RA -> GetPhyStackSize() == 4);
                }
                CHECK(RA -> GetCurrentPhySegment() == 0x1);
                CHECK(RA -> GetPhyStackSize() == 3);
            }
            CHECK(RA -> GetCurrentPhySegment() == 0x1);
            CHECK(RA -> GetPhyStackSize() == 2);
            {
                XS::SiteSegContext site_cxt(UTL::SITE_3);
                CHECK(RA -> GetCurrentPhySegment() == 0x1);
                CHECK(RA -> GetPhyStackSize() == 3);
            }
            CHECK(RA -> GetCurrentPhySegment() == 0x1);
            CHECK(RA -> GetPhyStackSize() == 2);
            {
                XS::SegIdContext segid_cxt(RA -> GetSetupSegId(wfcids[sec]));
                CHECK(RA -> GetCurrentPhySegment() == 0x1);
                CHECK(RA -> GetPhyStackSize() == 3);
            }
            CHECK(RA -> GetCurrentPhySegment() == 0x1);
            CHECK(RA -> GetPhyStackSize() == 2);
            CHECK(RA -> SetPatSetup(wfcids[sec], false) == true);
            CHECK(RA -> GetCurrentPhySegment() == 0xFFFF);
            CHECK(RA -> GetPhyStackSize() == 1);
            CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcids[sec])) == -1);
            CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcids[sec], SITE_2)) == -1);
            CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcids[sec], UTLDigitalSlice(0, 1))) == -1);
            CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcids[sec], UTLDigitalSlice(0, 1), SITE_4)) == -1);
        }
        CHECK(RA -> GetCurrentPhySegment() == 0xFFFF);
        CHECK(RA -> GetPhyStackSize() == 1);
		// Test Pattern Namespace
        for (sec = 0; sec < wfcids.size(); sec++) {
            XS::PatNamespaceContext ns_cxt(nsids[sec]);
            CHECK(RA -> GetCurrentPhySegment() == 0x1);
            CHECK(RA -> GetPhyStackSize() == 2);
            CHECK(TestSegid(0, false) == num_bds[sec]);
            {
                XS::SliceSegContext slice_cxt(UTLDigitalSlice(0, 1));
                CHECK(RA -> GetCurrentPhySegment() == 0x1);
                CHECK(RA -> GetPhyStackSize() == 3);
                {
                    XS::DomainSegContext dom_cxt(0);
                    CHECK(RA -> GetCurrentPhySegment() == 0x1);
                    CHECK(RA -> GetPhyStackSize() == 4);
                }
            }
            {
                XS::DomainSegContext dom_cxt(0);
                CHECK(RA -> GetCurrentPhySegment() == 0x1);
                CHECK(RA -> GetPhyStackSize() == 3);
                {
                    XS::SliceSegContext slice_cxt(UTLDigitalSlice(0, 1));
                    CHECK(RA -> GetCurrentPhySegment() == 0x1);
                    CHECK(RA -> GetPhyStackSize() == 4);
                }
            }
            CHECK(RA -> GetCurrentPhySegment() == 0x1);
            CHECK(RA -> GetPhyStackSize() == 2);
        }
        CHECK(RA -> GetCurrentPhySegment() == 0xFFFF);
        CHECK(RA -> GetPhyStackSize() == 1);
				// Check nested Namespace insided PatSetup
        for (sec = 0; sec < wfcids.size(); sec++) {
            CHECK(RA -> GetCurrentPhySegment() == 0xFFFF);
            CHECK(RA -> GetPhyStackSize() == 1);
            CHECK(RA -> SetPatSetup(wfcids[sec], true) == true);
            CHECK(RA -> GetCurrentPhySegment() == 0x1);
            CHECK(RA -> GetPhyStackSize() == 2);
            CHECK(TestSegid(0, false) == num_bds[sec]);
            int osec = (sec + 1) % wfcids.size();
            {
                XS::PatNamespaceContext ns_cxt(nsids[osec]);
                CHECK(RA -> GetCurrentPhySegment() == 0x1);
                CHECK(RA -> GetPhyStackSize() == 2);
                CHECK(TestSegid(0, false) == num_bds[osec]);
            }
            CHECK(RA -> GetCurrentPhySegment() == 0x1);
            CHECK(RA -> GetPhyStackSize() == 2);
            CHECK(TestSegid(0, false) == num_bds[sec]);
            CHECK(RA -> SetPatSetup(wfcids[sec], false) == true);
            CHECK(RA -> GetCurrentPhySegment() == 0xFFFF);
            CHECK(RA -> GetPhyStackSize() == 1);
        }
        CHECK(RA -> GetCurrentPhySegment() == 0xFFFF);
        CHECK(RA -> GetPhyStackSize() == 1);
    }
    
	// Concurrent Test Configuration 
		// We fake out the system by setting the ActiveSection which is all the ResAllocatorManager cares
		// about. We do the same tests as above execpt that they are interleaved in the same manner as when
		// running in ConcurrentTest. The integration of Concurrent Test is tested in another TEST.

    XS::ResAllocatorManager::ResetSegments(15);
    CHECK(TestSegid(15) == 32);
    std::vector<XS::ResAllocatorManager *> RAs;
    for (sec = 0; sec < wfcids.size(); sec++) {
    ev_RunTime.SetActiveSection(sec);
        CHECK(ev_RunTime.GetActiveSection() == sec);
        RAs.push_back(XS::ResAllocatorManager::instance());
    }
    for (sec = 0; sec < wfcids.size(); sec++) {
        ev_RunTime.SetActiveSection(sec);
        int seg = (1 << sec);
        CHECK(RAs[sec] -> GetCurrentPhySegment() == 0xFFFF);
        CHECK(RAs[sec] -> GetPhyStackSize() == 1);
        CHECK(RAs[sec] -> SetPatSetup(wfcids[sec], true) == true);
        CHECK(RAs[sec] -> GetCurrentPhySegment() == seg);
        CHECK(RAs[sec] -> GetPhyStackSize() == 2);
        CHECK(TestSegid(sec, false) == num_bds[sec]);
    }
    for (sec = 0; sec < wfcids.size(); sec++) {
        ev_RunTime.SetActiveSection(sec);
        int seg = (1 << sec);
        CHECK(RAs[sec] -> GetPhySegment() == seg);
        CHECK(RAs[sec] -> GetPhySegment(SITE_6) == seg);
        CHECK(RAs[sec] -> GetPhySegment(UTLDigitalSlice(0, 1)) == seg);
        CHECK(RAs[sec] -> GetPhySegment(UTLDigitalSlice(0, 1), SITE_8) == seg);
        CHECK(RAs[sec] -> GetPhySegment(RAs[sec] -> GetSetupSegId(wfcids[sec])) == seg);
        CHECK(RAs[sec] -> GetPhySegment(RAs[sec] -> GetSetupSegId(wfcids[sec], SITE_2)) == seg);
        CHECK(RAs[sec] -> GetPhySegment(RAs[sec] -> GetSetupSegId(wfcids[sec], UTLDigitalSlice(0, 1))) == seg);
        CHECK(RAs[sec] -> GetPhySegment(RAs[sec] -> GetSetupSegId(wfcids[sec], UTLDigitalSlice(0, 1), SITE_4)) == seg);
        {
            XS::SliceSegContext slice_cxt(UTLDigitalSlice(0, 1));
            CHECK(RAs[sec] -> GetCurrentPhySegment() == seg);
            CHECK(RAs[sec] -> GetPhyStackSize() == 3);
            {
                XS::SliceSegContext site_cxt(UTLDigitalSlice(0, 1), UTL::NO_SITES);
                CHECK(RAs[sec] -> GetCurrentPhySegment() == seg);
                CHECK(RAs[sec] -> GetPhyStackSize() == 4);
            }
            CHECK(RAs[sec] -> GetCurrentPhySegment() == seg);
            CHECK(RAs[sec] -> GetPhyStackSize() == 3);
        }
        CHECK(RAs[sec] -> GetCurrentPhySegment() == seg);
        CHECK(RAs[sec] -> GetPhyStackSize() == 2);
        {
            XS::SiteSegContext site_cxt(UTL::SITE_3);
            CHECK(RAs[sec] -> GetCurrentPhySegment() == seg);
            CHECK(RAs[sec] -> GetPhyStackSize() == 3);
        }
        CHECK(RAs[sec] -> GetCurrentPhySegment() == seg);
        CHECK(RAs[sec] -> GetPhyStackSize() == 2);
        {
            XS::SegIdContext segid_cxt(RAs[sec] -> GetSetupSegId(wfcids[sec]));
            CHECK(RAs[sec] -> GetCurrentPhySegment() == seg);
            CHECK(RAs[sec] -> GetPhyStackSize() == 3);
        }
    }
    for (sec = 0; sec < wfcids.size(); sec++) {
        ev_RunTime.SetActiveSection(sec);
        int seg = (1 << sec);
        CHECK(RAs[sec] -> GetCurrentPhySegment() == seg);
        CHECK(RAs[sec] -> GetPhyStackSize() == 2);
        CHECK(RAs[sec] -> SetPatSetup(wfcids[sec], false) == true);
        CHECK(RAs[sec] -> GetCurrentPhySegment() == 0xFFFF);
        CHECK(RAs[sec] -> GetPhyStackSize() == 1);
        CHECK(RAs[sec] -> GetPhySegment(RAs[sec] -> GetSetupSegId(wfcids[sec])) == -1);
        CHECK(RAs[sec] -> GetPhySegment(RAs[sec] -> GetSetupSegId(wfcids[sec], SITE_2)) == -1);
        CHECK(RAs[sec] -> GetPhySegment(RAs[sec] -> GetSetupSegId(wfcids[sec], UTLDigitalSlice(0, 1))) == -1);
        CHECK(RAs[sec] -> GetPhySegment(RAs[sec] -> GetSetupSegId(wfcids[sec], UTLDigitalSlice(0, 1), SITE_4)) == -1);
        CHECK(RAs[sec] -> GetCurrentPhySegment() == 0xFFFF);
        CHECK(RAs[sec] -> GetPhyStackSize() == 1);
    }
    ev_RunTime.SetActiveSection(-1);		// Restore

	// Test MTD Configuration

    XS::ResAllocatorManager::ResetSegments(15);
    CHECK(TestSegid(15) == 32);

    UTL::PatternSetup usetup4(SetupNames[8]);
    CHECK(usetup4.Valid());
    unsigned int wfcid4 = usetup4.GetIdentifier();
    UTLDigitalSetupSupport dsetup(wfcid4);
    unsigned int nsid4 = dsetup.GetPatternNameSpace().GetID();
    std::vector<UTLDigitalSlice> slices;
    CHECK(dsetup.Valid());
    UTLDigitalSliceIter sl_iter = dsetup.GetDigitalSliceIter();
    for (sl_iter.Begin(); !sl_iter.End(); ++sl_iter)
        slices.push_back(*sl_iter);
    CHECK(XS::ResAllocatorManager::ConfigurePatSetup(wfcid4) == true);
    CHECK(XS::ResAllocatorManager::ConfigureNamespace(nsid4) == true);

    RA = XS::ResAllocatorManager::instance();
    CHECK(RA != NULL);
    if (RA != NULL) {
        CHECK(RA -> GetCurrentPhySegment() == 0xFFFF);
        CHECK(RA -> GetPhyStackSize() == 1);
        CHECK(RA -> SetPatSetup(wfcid4, true) == true);
        CHECK(RA -> GetCurrentPhySegment() == 0x7);		// 3 Slices
        CHECK(RA -> GetPhyStackSize() == 2);
        for (sec = 0; sec < wfcids.size(); sec++)
            CHECK(TestSegid(sec, false) == num_bds[sec]);
        CHECK(RA -> GetPhySegment() == 0x7);
        CHECK(RA -> GetPhySegment(SITE_6) == 0x7);
        CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcid4)) == 0x7);
        CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcid4, SITE_2)) == 0x7);
        for (sec = 0; sec < slices.size(); sec++) {
            int seg = (1 << sec);
            CHECK(RA -> GetPhySegment(slices[sec]) == seg);
            CHECK(RA -> GetPhySegment(slices[sec], SITE_8) == seg);
            CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcid4, slices[sec])) == seg);
            CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcid4, slices[sec], SITE_4)) == seg);
            {
                XS::SliceSegContext slice_cxt(slices[sec]);
                CHECK(RA -> GetCurrentPhySegment() == seg);
                CHECK(RA -> GetPhyStackSize() == 3);
                {
                    XS::SliceSegContext site_cxt(slices[sec], UTL::NO_SITES);
                    CHECK(RA -> GetCurrentPhySegment() == seg);
                    CHECK(RA -> GetPhyStackSize() == 4);
                }
                CHECK(RA -> GetCurrentPhySegment() == seg);
                CHECK(RA -> GetPhyStackSize() == 3);
            }
        }
        CHECK(RA -> GetCurrentPhySegment() == 0x7);
        CHECK(RA -> GetPhyStackSize() == 2);
        {
            XS::SiteSegContext site_cxt(UTL::SITE_3);
            CHECK(RA -> GetCurrentPhySegment() == 0x7);
            CHECK(RA -> GetPhyStackSize() == 3);
        }
        CHECK(RA -> GetCurrentPhySegment() == 0x7);
        CHECK(RA -> GetPhyStackSize() == 2);
        {
            XS::SegIdContext segid_cxt(RA -> GetSetupSegId(wfcid4));
            CHECK(RA -> GetCurrentPhySegment() == 0x7);
            CHECK(RA -> GetPhyStackSize() == 3);
        }
        CHECK(RA -> GetCurrentPhySegment() == 0x7);
        CHECK(RA -> GetPhyStackSize() == 2);
        CHECK(RA -> SetPatSetup(wfcid4, false) == true);
        CHECK(RA -> GetCurrentPhySegment() == 0xFFFF);
        CHECK(RA -> GetPhyStackSize() == 1);
        CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcid4)) == -1);
        CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcid4, SITE_2)) == -1);
        CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcid4, UTLDigitalSlice(0, 1))) == -1);
        CHECK(RA -> GetPhySegment(RA -> GetSetupSegId(wfcid4, UTLDigitalSlice(0, 1), SITE_4)) == -1);
        CHECK(RA -> GetCurrentPhySegment() == 0xFFFF);
        CHECK(RA -> GetPhyStackSize() == 1);
        {
            XS::PatNamespaceContext ns_cxt(nsid4);
            CHECK(RA -> GetCurrentPhySegment() == 0x7);
            CHECK(RA -> GetPhyStackSize() == 2);
            for (sec = 0; sec < wfcids.size(); sec++)
                CHECK(TestSegid(sec, false) == num_bds[sec]);
            for (sec = 0; sec < wfcids.size(); sec++) {
                int seg = (1 << sec);
                {
                    XS::SliceSegContext slice_cxt(slices[sec]);
                    CHECK(RA -> GetCurrentPhySegment() == seg);
                    CHECK(RA -> GetPhyStackSize() == 3);
                    {
                        int osec = (sec + 1) % slices.size();
                        XS::DomainSegContext dom_cxt(slices[osec].GetDomainId());
                        CHECK(RA -> GetCurrentPhySegment() == (1 << osec));
                        CHECK(RA -> GetPhyStackSize() == 4);
                    }
                }
                {
                    XS::DomainSegContext dom_cxt(slices[sec].GetDomainId());
                    CHECK(RA -> GetCurrentPhySegment() == seg);
                    CHECK(RA -> GetPhyStackSize() == 3);
                    {
                        int osec = (sec + 1) % slices.size();
                        XS::SliceSegContext slice_cxt(slices[osec]);
                        CHECK(RA -> GetCurrentPhySegment() == (1 << osec));
                        CHECK(RA -> GetPhyStackSize() == 4);
                    }
                }
            }
            CHECK(RA -> GetCurrentPhySegment() == 0x7);
            CHECK(RA -> GetPhyStackSize() == 2);
        }
        CHECK(RA -> GetCurrentPhySegment() == 0xFFFF);
        CHECK(RA -> GetPhyStackSize() == 1);
    }

	// Test HWMS Configuration

    Expr::SetProcessType(EXPR_PROC_UI);
}

// ***************************************************************************** 

struct rminfo {
    int Instance;
    int Slot;
    int Type;
};

TEST(ChannelUsage)
{
    int setup_num = 0;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);                  // will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    if (wfc1.Valid()) {
        int ii, pin;
        PinML pins = wfc1.GetPins();
        utl_IPinML ipins;
        utl_IPinMLIter it1;
std::map<int, rminfo> tpin2inst;
        for (int ii = 0; ii < pins.GetNumPins(); ii++) {
            ipins = UTL_GetInternalPinML(pins[ii]);
            ipins.DisableInvalidPins();
            EV_Pgid pgid(ipins.GetPgid());
            CHECK(pgid.IsPin());
            for (it1 = ipins.Begin(); !it1.End(); ++it1) {
                int tpin = (*it1).GetInstance();
                CHECK(tpin >= 0);
                CHECK(pgid.GetTCNum(ev_SiteNumber((*it1).GetSite())) == tpin);
                CHECK(pgid.GetTCResource(ev_SiteNumber((*it1).GetSite())) == (*it1).GetResource());
                CHECK(EV_CURTP -> GetPinLog((*it1).GetPgid(), (*it1).GetSite()) == tpin);
                int expect_bd = (((tpin & 0x7F) / 32) == 0) ? 167 : 175;
            } 
        }
        ipins = UTL_GetInternalPinML(pins);
        ipins.DisableInvalidPins();
        
    }
}

// ***************************************************************************** 

TEST(HWMSErrTest)
{
    UnitTestSetupObjects setupObjects("Test_100MHz");
    CHECK(setupObjects.Valid());
    UTL::PatternSetup usetup("HWMSSetup1");
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("HWMSSetup1");
    if (patsetup != NULL) {
        CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
        XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0) == true);
        }
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0) == false);
        }
	
    }
    Loadboard* lb = (Loadboard *)TR_FindSymbol("Site4", EV_LOADBOARD);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        if (patsetup != NULL) {
            CHECK(((BaseSymbol *)patsetup) -> ExecPrep() == TRUE);			// will ready generic WFCompiler - needed because this is an SUT
        }
        if (wfc1.Valid()) {
        // Call the XS::WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
            XS::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT, 1, 0) == true);
            }
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_POST_RESOLVE_EVENT, 1, 0) == false);
            }
        }
    }
}
            

// ***************************************************************************** 
bool SetupForTests()
{
    {
        SharedMemory::lock shmLock;
        SetUnitTestCheckAdvisory(true);
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("Site8", EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);

        for (int ii = 0; ii < sizeof(SetupNames)/sizeof(SetupNames[0]); ii++) {
            EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii]);
            if (setup != NULL)
            setup -> ClearPatterns();                           // causes PatternTranslate to happen
        }
        xs_LoadTT();				// will load TranslationTable - needed because this is an SUT
    }

    return true;
}

bool PresetupPattern()
{
    {

        CompilePatterns("XS_WFCompiler.una", "XS", "-subr");

        EVM_PinModes::InitializeEnum();
    }
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("XS_WFCompiler.una", PresetupPattern, SetupForTests);



