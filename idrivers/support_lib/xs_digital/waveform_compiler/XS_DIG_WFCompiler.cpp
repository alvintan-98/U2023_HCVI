// ***************************************************************************** 
// XS_WFCompiler.cpp

#include "XS_WFCompiler.h"
#include "UTLDigitalSupport.h"
#include <stdexcept>

using namespace std;
using namespace XS;
using namespace UTL;
using namespace LTXC;

// ***************************************************************************** 
// Support data

extern const char *ev_reg_name_to_name (reg_names reg);

static const char *GetIndent(int indent)
{
    static std::string IBuff;
    static int last_term = -1;
    if (IBuff.empty())
        IBuff.resize(1024, ' ');
    if (last_term >= 0)
        IBuff[last_term] = ' ';
    last_term = indent * 4;
    IBuff[last_term] = '\0';
    return IBuff.c_str();
}

static const char *xs_GetLSBitName(int ls_bit, bool is_hd = false)
{
    switch(ls_bit) {
        case (1 << LS_Off):     return "Off";
        case (1 << LS_Low):     return "Low";
        case (1 << LS_High):    return "High";
        case (1 << LS_Pat4):    return is_hd ? "D4R0" : "Pat";
        case (1 << LS_Pat3):    return "D3R1";
        case (1 << LS_Pat2):    return "D2R2";
        default:                return "????";
    }
}

// Function used to identify whether the supplied register is used for TGR34 Window operation or not.
#if 0
static bool HasTG34WindowOperation(int reg)
{
    bool has_window = false;
    switch (reg) {
        case FATG3_OW_V:
        case FATG3_OW_F:
        case FATG3_OW_L:
        case FATG3_OW_H:
        case FATG4_CW:
        case FATG4_CW_V:
        case FATG4_CW_F:
        case FATG4_CW_L:
        case FATG4_CW_H:
            has_window = true;
            break;
        default:
            break;
    }
    return has_window;
}
#endif

#if 0
static void ConvertTG34WindowToEdge (int reg, int &tgr3_reg_name, int &tgr4_reg_name)
{
    switch (reg) {
        case FATG3_OW_V: tgr3_reg_name = FATG3_ES1V; tgr4_reg_name = FATG4_ES2V; break;
        case FATG3_OW_F: tgr3_reg_name = FATG3_ES1F; tgr4_reg_name = FATG4_ES2F; break;
        case FATG3_OW_L: tgr3_reg_name = FATG3_ES1L; tgr4_reg_name = FATG4_ES2L; break;
        case FATG3_OW_H: tgr3_reg_name = FATG3_ES1H; tgr4_reg_name = FATG4_ES2H; break;
        case FATG4_CW: break; // Do not change them. The OpenWindow would have set it correct when TGR3 was processed.
        case FATG4_CW_V: tgr3_reg_name = FATG3_ES1V; tgr4_reg_name = FATG4_ES2V; break;
        case FATG4_CW_F: tgr3_reg_name = FATG3_ES1F; tgr4_reg_name = FATG4_ES2F; break;
        case FATG4_CW_L: tgr3_reg_name = FATG3_ES1L; tgr4_reg_name = FATG4_ES2L; break;
        case FATG4_CW_H: tgr3_reg_name = FATG3_ES1H; tgr4_reg_name = FATG4_ES2H; break;
        default:
            tgr3_reg_name = FIRST_REG;
            tgr4_reg_name = FIRST_REG;
            break;
    }
}
#endif

// This routine expects that the driver on has already been processed by the caller
static UTL_StateType GetDriveEvent(UTL_StateType event, bool &dr_on, int user_data)
{
    bool dr_off = !dr_on;
    dr_on = UTL_IsDriverON(event) ? true : (UTL_IsDriverOFF(event) ? false : dr_on);
    switch(event) {
        case UTL_DR_H:		return dr_off ? UTL_DR_H : UTL_DR_SET_H;
        case UTL_DR_L:		return dr_off ? UTL_DR_L : UTL_DR_SET_L;
        case UTL_DR_D:		return dr_off ? ((user_data & 1) ? UTL_DR_H : UTL_DR_L) : ((user_data & 1) ? UTL_DR_SET_H : UTL_DR_SET_L);
        case UTL_DR_DNOT:	return dr_off ? ((user_data & 1) ? UTL_DR_L : UTL_DR_H) : ((user_data & 1) ? UTL_DR_SET_L : UTL_DR_SET_H);
        case UTL_DR_OFF:	return event;
        case UTL_DR_P:		return event;
        case UTL_DR_SET_H:	return event;
        case UTL_DR_SET_L:	return event;
        case UTL_DR_SET_D:	return (user_data & 1) ? UTL_DR_SET_H : UTL_DR_SET_L;
        case UTL_DR_SET_DNOT:	return (user_data & 1) ? UTL_DR_SET_L : UTL_DR_SET_H;
        case UTL_DR_D2:		return dr_off ? ((user_data & 2) ? UTL_DR_H : UTL_DR_L) : ((user_data & 2) ? UTL_DR_SET_H : UTL_DR_SET_L);
        case UTL_DR_D2_NOT:	return dr_off ? ((user_data & 1) ? UTL_DR_L : UTL_DR_H) : ((user_data & 1) ? UTL_DR_SET_L : UTL_DR_SET_H);
        case UTL_DR_D3:		return dr_off ? ((user_data & 4) ? UTL_DR_H : UTL_DR_L) : ((user_data & 4) ? UTL_DR_SET_H : UTL_DR_SET_L);
        case UTL_DR_D3_NOT:	return dr_off ? ((user_data & 1) ? UTL_DR_L : UTL_DR_H) : ((user_data & 1) ? UTL_DR_SET_L : UTL_DR_SET_H);
        default:		return UTL_FIRST_STATE;
    }
}

static int GetDriveReg(UTL_StateType event, int marker)
{
    switch(event) {
	case UTL_DR_H:
            switch(marker) {
                case tgD1:	return FATG1_ON_H;
                case tgD2:	return FATG2_ON_H;
                case tgD3:	return FATG3_ON_H;
                case tgD4:	return FATG4_ON_H;
                default:	return FIRST_REG;
            }
        case UTL_DR_L:
            switch(marker) {
                case tgD1:	return FATG1_ON_L;
                case tgD2:	return FATG2_ON_L;
                case tgD3:	return FATG3_ON_L;
                case tgD4:	return FATG4_ON_L;
                default:	return FIRST_REG;
            }
        case UTL_DR_SET_H:
            switch(marker) {
                case tgD1:	return FATG1_H;
                case tgD2:	return FATG2_H;
                case tgD3:	return FATG3_H;
                case tgD4:	return FATG4_H;
                default:	return FIRST_REG;
            }
        case UTL_DR_SET_L:
            switch(marker) {
                case tgD1:	return FATG1_L;
                case tgD2:	return FATG2_L;
                case tgD3:	return FATG3_L;
                case tgD4:	return FATG4_L;
                default:	return FIRST_REG;
            }
        case UTL_DR_OFF:
            switch(marker) {
                case tgD1:	return FATG1_OFF;
                case tgD2:	return FATG2_OFF;
                case tgD3:	return FATG3_OFF;
                case tgD4:	return FATG4_OFF;
                default:	return FIRST_REG;
            }
        case UTL_DR_P:
            switch(marker) {
                case tgD1:	return FATG1_ON;
                case tgD2:	return FATG2_ON;
                case tgD3:	return FATG3_ON;
                case tgD4:	return FATG4_ON;
                default:	return FIRST_REG;
            }
        default:		return FIRST_REG;
    }
}

static const char *xs_GetStateName(UTL_StateType event)
{
    switch(event) {
	case UTL_DR_H:		return "DriveOnHi";
	case UTL_DR_L:		return "DriveOnLo";
        case UTL_DR_SET_H:	return "DriveHigh";
        case UTL_DR_SET_L:	return "DriveLow";
        default:
            break;
    }
    return UTL_StateName(event);
}

static UTL_StateType GetCompareEvent(UTL_StateType event, int user_data)
{
    switch(event) {
        case UTL_CP_D:		
            switch(user_data & 0x101) {
                case 0x000:		return UTL_CP_L;
                case 0x001:		return UTL_CP_H;
                case 0x100:		return UTL_CP_F;
                case 0x101:		return UTL_CP_FNOT;
                default:		return UTL_FIRST_STATE;
            }
        case UTL_CP_DNOT:
            switch(user_data & 0x101) {
                case 0x000:		return UTL_CP_H;
                case 0x001:		return UTL_CP_L;
                case 0x100:		return UTL_CP_FNOT;
                case 0x101:		return UTL_CP_F;
                default:		return UTL_FIRST_STATE;
            }
        case UTL_CP_D2:
            switch(user_data & 0x202) {
                case 0x000:		return UTL_CP_L;
                case 0x002:		return UTL_CP_H;
                case 0x200:		return UTL_CP_F;
                case 0x202:		return UTL_CP_FNOT;
                default:		return UTL_FIRST_STATE;
            }
        case UTL_CP_D2_NOT:
            switch(user_data & 0x202) {
                case 0x000:		return UTL_CP_H;
                case 0x002:		return UTL_CP_L;
                case 0x200:		return UTL_CP_FNOT;
                case 0x202:		return UTL_CP_F;
                default:		return UTL_FIRST_STATE;
            }
        case UTL_CP_D3:
            switch(user_data & 0x404) {
                case 0x000:		return UTL_CP_L;
                case 0x004:		return UTL_CP_H;
                case 0x400:		return UTL_CP_F;
                case 0x404:		return UTL_CP_FNOT;
                default:		return UTL_FIRST_STATE;
            }
        case UTL_CP_D3_NOT:
            switch(user_data & 0x404) {
                case 0x000:		return UTL_CP_H;
                case 0x004:		return UTL_CP_L;
                case 0x400:		return UTL_CP_FNOT;
                case 0x404:		return UTL_CP_F;
                default:		return UTL_FIRST_STATE;
            }
        case UTL_CP_OPEN_D:
            switch(user_data & 0x101) {
                case 0x000:		return UTL_CP_OPEN_L;
                case 0x001:		return UTL_CP_OPEN_H;
                case 0x100:		return UTL_CP_OPEN_F;
                case 0x101:		return UTL_CP_OPEN_FNOT;
                default:		return UTL_FIRST_STATE;
            }
        case UTL_CP_OPEN_D2:
            switch(user_data & 0x202) {
                case 0x000:		return UTL_CP_OPEN_L;
                case 0x002:		return UTL_CP_OPEN_H;
                case 0x200:		return UTL_CP_OPEN_F;
                case 0x202:		return UTL_CP_OPEN_FNOT;
                default:		return UTL_FIRST_STATE;
            }
        case UTL_CP_CLOSE_D:
        case UTL_CP_CLOSE_F:
        case UTL_CP_CLOSE_FNOT:
        case UTL_CP_CLOSE_H:
        case UTL_CP_CLOSE_L:		return UTL_CP_CLOSE_D;
        case UTL_XCARE:
        case UTL_NO_STATE:
        case UTL_CP_OPEN_F:
        case UTL_CP_OPEN_FNOT:
        case UTL_CP_OPEN_H:
        case UTL_CP_OPEN_L:
        case UTL_CP_F:
        case UTL_CP_FNOT:
        case UTL_CP_H:
        case UTL_CP_L:			return event;
        default:			return UTL_FIRST_STATE;
    }
}

static int GetCompareReg(UTL_StateType event, int marker)
{
    switch(event) {
        case UTL_CP_L:
            switch(marker) {
                case tgR1:	return FATG1_ES1L;
                case tgR2:	return FATG2_ES2L;
                case tgR3:	return FATG3_ES1L;
                case tgR4:	return FATG4_ES2L;
                default:	return FIRST_REG;
            }
        case UTL_CP_H:
            switch(marker) {
                case tgR1:	return FATG1_ES1H;
                case tgR2:	return FATG2_ES2H;
                case tgR3:	return FATG3_ES1H;
                case tgR4:	return FATG4_ES2H;
                default:	return FIRST_REG;
            }
        case UTL_CP_F:
            switch(marker) {
                case tgR1:	return FATG1_ES1F;
                case tgR2:	return FATG2_ES2F;
                case tgR3:	return FATG3_ES1F;
                case tgR4:	return FATG4_ES2F;
                default:	return FIRST_REG;
            }
        case UTL_CP_FNOT:
            switch(marker) {
                case tgR1:	return FATG1_ES1V;
                case tgR2:	return FATG2_ES2V;
                case tgR3:	return FATG3_ES1V;
                case tgR4:	return FATG4_ES2V;
                default:	return FIRST_REG;
            }
        case UTL_CP_OPEN_L:
            switch(marker) {
                case tgR1:	return FATG1_OW_L;
                case tgR2:	return FIRST_REG;
                case tgR3:	return FATG3_OW_L;
                case tgR4:	return FIRST_REG;
                default:	return FIRST_REG;
            }
        case UTL_CP_OPEN_H:
            switch(marker) {
                case tgR1:	return FATG1_OW_H;
                case tgR2:	return FIRST_REG;
                case tgR3:	return FATG3_OW_H;
                case tgR4:	return FIRST_REG;
                default:	return FIRST_REG;
            }
        case UTL_CP_OPEN_F:
            switch(marker) {
                case tgR1:	return FATG1_OW_F;
                case tgR2:	return FIRST_REG;
                case tgR3:	return FATG3_OW_F;
                case tgR4:	return FIRST_REG;
                default:	return FIRST_REG;
            }
        case UTL_CP_OPEN_FNOT:
            switch(marker) {
                case tgR1:	return FATG1_OW_V;
                case tgR2:	return FIRST_REG;
                case tgR3:	return FATG3_OW_V;
                case tgR4:	return FIRST_REG;
                default:	return FIRST_REG;
            }
        case UTL_CP_CLOSE_D:
            switch(marker) {
                case tgR1:	return FIRST_REG;
                case tgR2:	return FATG2_CW;
                case tgR3:	return FIRST_REG;
                case tgR4:	return FATG4_CW;
                default:	return FIRST_REG;
            }
        case UTL_XCARE:
        case UTL_NO_STATE:
        default:		return FIRST_REG;
    }
}

static LSModes xs_GetLSMode(int bits)
{
    if (bits & (1 << LS_Pat2))
        return LS_Pat2;
    if (bits & (1 << LS_Pat3))
        return LS_Pat3;
    if (bits & (1 << LS_Pat4))
        return LS_Pat4;
    if (bits & (1 << LS_High))
        return LS_High;
    if (bits & (1 << LS_Low))
        return LS_Low;
    if (bits & (1 << LS_Off))
        return LS_Off;
    return NumLSModes;
}

// ***************************************************************************** 
// DIGAliasGroup

DIGAliasGroup::
DIGAliasGroup(PinConfig config, int alias_group_id, int pin, WFCompilerSlice &parent) : AliasGroup(config, alias_group_id, pin, parent), HWInfo(*this), HDInfo(*this)
{
}

DIGAliasGroup::
~DIGAliasGroup()
{
}

// Resolve waveform usage and find choices
bool DIGAliasGroup::
Resolve()
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    UTLAliasMapSupport amap;
    if  (wfcomp.Valid())
        amap = wfcomp.GetPinAliasMap(Pin);
    if (wfcomp.Valid() && amap.Valid()) {
        bool status = true;
        if ((Status & AliasGroupResolved) == 0) {
            ResetStatusBit(AliasGroupBuilt);
            AliasUsage = 0;
            for (std::set<unsigned int>::iterator it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
		// Build up the AliasUsage and submit to Resource Allocator
                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {			// This should always be valid or the object structure is broken
                    char alias = ccell.GetAlias();
                    int alias_index = amap.GetAliasIndexInGroup(alias);
                    if (alias_index >= 0) 		// This should always be positive or the object structure is broken
                        AliasUsage |= ((int64_t)1 << alias_index);
                }
            }
        }
        if ((Conf & DIGHW) && (HWInfo.Resolve(wfcomp, amap) == false))
            status = false;
        if ((Conf & DIGHD) && (HDInfo.Resolve(wfcomp, amap) == false))
            status = false;
        if (status)
            SetStatusBit(AliasGroupResolved);
        return status;
    }
    return false;
}

// Return the bit field for the low speed modes
void DIGAliasGroup::
GetLSBits(std::vector<int> &bits) const
{
    if (Conf & DIGHD) {
        if (bits.size() <= WFCT_DIGHD)
            bits.resize(WFCT_DIGHD + 1, -1);
        bits[WFCT_DIGHD] = HDInfo.GetLSBits();
    }
    if (Conf & DIGHW) {
        if (bits.size() <= WFCT_DIGHW)
            bits.resize(WFCT_DIGHW + 1, -1);
        bits[WFCT_DIGHW] = HWInfo.GetLSBits();
    }
}

// Finish the resolve using per pin LSBit choice
bool DIGAliasGroup::
Build(const std::vector<int> &lsbit)
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    if (wfcomp.Valid()) {
        bool status = true;
        if ((Status & AliasGroupBuilt) == 0) {
            if (Conf & DIGHW) {
               if (lsbit.size() > WFCT_DIGHW) {
                   if (HWInfo.Build(lsbit[WFCT_DIGHW], Pin) == false)
                       status = false;
               }
               else { throw std::runtime_error("Internal issue 1 in XS::DIGAliasGroup::Resolve"); }
            }
            if (Conf & DIGHD) {
               if (lsbit.size() > WFCT_DIGHD) {
                   if (HDInfo.Build(lsbit[WFCT_DIGHD], Pin) == false)
                       status = false;
               }
               else { throw std::runtime_error("Internal issue 2 in XS::DIGAliasGroup::Resolve"); }
            }
            if (status) {
		// Submit the data to the ResourceAllocator
                ResAllocatorSlice *RA = Parent.GetResourceAllocator();
                if ((CCells.size() > 0) && (RA != NULL)) {
                    std::set<unsigned int> gcells;
                    int waveform_id = -1;
                    std::set<unsigned int>::iterator it1;
                    for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
                        UTLCCellSupport ccell(*it1);
                        if (ccell.Valid()) {
                            if (waveform_id < 0)
                                waveform_id = ccell.GetWFRowId();
                            gcells.insert(ccell.GetGCell().GetID());
                        }
                    }
        	    int wfcompid = Parent.GetWFCompilerId();
                    RA -> Unsubmit(wfcompid, Pin, WFTAliasGroup);

                    XSCellRecord crec;
                    crec.WFTAliasGroup = WFTAliasGroup;
                    crec.AliasUsage = AliasUsage;
                    crec.WFRowId = waveform_id;
                    crec.LSBits = Parent.GetParent().GetPinModeSignature(Pin);
                    if (RA -> Submit(wfcompid, Pin, crec, gcells) != WFTAliasGroup)
                        status = false;				// HELP? What does this mean?
                }
                else { throw std::runtime_error("Internal issue 3 in XS::DIGAliasGroup::Build"); }
                SetStatusBit(AliasGroupBuilt);
            }
        }
        return status;
    }
    return false;
}

// Process the PinMCL information
void DIGAliasGroup::
ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done)
{
    if (Conf & DIGHW)
        HWInfo.ProcessPinMCL(handle, hwtype, driver_id, pin_ee, flags, segment_id, done);
    if (Conf & DIGHD)
        HDInfo.ProcessPinMCL(handle, hwtype, driver_id, pin_ee, flags, segment_id, done);
}

// Resource Allocator has done its job, tell all the alias groups to update accordingly.
void DIGAliasGroup::
FinishResolve()
{
    if (Conf & DIGHW)
        HWInfo.FinishResolve();
    if (Conf & DIGHD)
        HDInfo.FinishResolve();
}

// Reset the class to initial state for incremental update 
void DIGAliasGroup::
Zap()
{
    HWInfo.Zap();
    HDInfo.Zap();
}

// Print CompileInfo pin information
void DIGAliasGroup::
PrintPinInfo(PinConfig conf, int lts, int indent, int &flags) const
{
    if (conf & DIGHW)
        HWInfo.PrintPinInfo(lts, indent, flags);
    if (conf & DIGHD)
        HDInfo.PrintPinInfo(lts, indent, flags);
}

// Get the LTS Address for specified CCell
int DIGAliasGroup::
GetLTSA(PinConfig conf, unsigned int cellid, int &marker_mask) const
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    if (wfcomp.Valid()) {
        if (conf & DIGHW)
            return HWInfo.GetLTSA(wfcomp.GetPinAliasMap(Pin).GetID(), cellid, marker_mask);
        if (conf & DIGHD)
            return HDInfo.GetLTSA(wfcomp.GetPinAliasMap(Pin).GetID(), cellid, marker_mask);
    }
    return -1;
}

// Get timing values: indexed by lts, then marker with period value at NoMarker position
bool DIGAliasGroup::
GetTiming(PinConfig conf, std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    if (wfcomp.Valid()) {
        if (conf & DIGHW)
            return HWInfo.GetTiming(timing);
        if (conf & DIGHD)
            return HDInfo.GetTiming(timing);
    }
    return false;
}

int DIGAliasGroup::
GetLocalExprId(WFCTypes conf, int lts, int mk) const
{
    if (conf == WFCT_DIGHW)
        return HWInfo.GetLocalExprId(lts, mk);
    if (conf == WFCT_DIGHD)
        return HDInfo.GetLocalExprId(lts, mk);
    return -1;
}

std::string DIGAliasGroup::
FormatCompressVarianceError(WFCTypes conf, int lts, int mk, double val) const
{
    if (conf == WFCT_DIGHW)
        return HWInfo.FormatCompressVarianceError(lts, mk, val);
    if (conf == WFCT_DIGHD)
        return HDInfo.FormatCompressVarianceError(lts, mk, val);
    return std::string();
}

void DIGAliasGroup::
DebugDump(FILE *file, int indent) const
{
    AliasGroup::DebugDump(file, indent);
    HWInfo.DebugDump(file, indent + 1);
    HDInfo.DebugDump(file, indent + 1);
}

void DIGAliasGroup::
VCopy(const AliasGroup &other)
{
    const DIGAliasGroup &ot = static_cast<const DIGAliasGroup &>(other);		// PinConfig is checked in AliasGroup class before this call
    HWInfo = ot.HWInfo;
    HDInfo = ot.HDInfo;
}

bool DIGAliasGroup::
VCompare(const AliasGroup &other) const
{
    const DIGAliasGroup &ot = static_cast<const DIGAliasGroup &>(other);		// PinConfig is checked in AliasGroup class before this call
    bool status = true;
    if ((Conf & DIGHW) && (HWInfo != ot.HWInfo))
        status = false;
    if ((Conf & DIGHD) && (HDInfo != ot.HDInfo))
        status = false;
    return status;
}

// ***************************************************************************** 

DIGHWAGInfo::
DIGHWAGInfo(AliasGroup &parent) : Parent(parent), LSBits(0), LSBitUsed(0), WFIn(), LTSInfo()
{
}

DIGHWAGInfo::
DIGHWAGInfo(AliasGroup &parent, const DIGHWAGInfo &ot) : Parent(parent),
    LSBits(ot.LSBits), LSBitUsed(ot.LSBitUsed), WFIn(), LTSInfo(ot.LTSInfo)
{
    WFIn.CpWaveformLU = ot.WFIn.DrWaveformLU;
    WFIn.CpWaveformLU = ot.WFIn.CpWaveformLU;
    WFIn.MergedExprs = ot.WFIn.MergedExprs;
    WFIn.Events = ot.WFIn.Events;
    WFIn.EdgeTypes = ot.WFIn.EdgeTypes;
    DeepCopyLocalExprs(WFIn.LocalExprIds, ot.WFIn.LocalExprIds);
}

DIGHWAGInfo::
~DIGHWAGInfo()
{
    Zap();
}

DIGHWAGInfo &DIGHWAGInfo::
operator = (const DIGHWAGInfo &ot)
{
    Zap();
    LSBits = ot.LSBits;
    LSBitUsed = ot.LSBitUsed;
    WFIn.DrWaveformLU = ot.WFIn.DrWaveformLU;
    WFIn.CpWaveformLU = ot.WFIn.CpWaveformLU;
    WFIn.MergedExprs = ot.WFIn.MergedExprs;
    WFIn.Events = ot.WFIn.Events;
    WFIn.EdgeTypes = ot.WFIn.EdgeTypes;
    DeepCopyLocalExprs(WFIn.LocalExprIds, ot.WFIn.LocalExprIds);
    LTSInfo = ot.LTSInfo;
    return *this;
}

bool DIGHWAGInfo::
operator == (const DIGHWAGInfo &ot) const
{
    if ((LSBits != ot.LSBits) || (LSBitUsed != ot.LSBitUsed) || (WFIn.DrWaveformLU != ot.WFIn.DrWaveformLU) || 
        (WFIn.MergedExprs.size() != ot.WFIn.MergedExprs.size()) || (WFIn.CpWaveformLU != ot.WFIn.CpWaveformLU) || (WFIn.Events != ot.WFIn.Events))
        return false;
    int ii;
    for (ii = 0; ii < WFIn.MergedExprs.size(); ii++)
        if (WFIn.MergedExprs[ii].Valid() != ot.WFIn.MergedExprs[ii].Valid())
            return false;
    for (ii = 0; ii < WFIn.MergedExprs.size(); ii++)
        if (WFIn.MergedExprs[ii].Valid() && (WFIn.MergedExprs[ii].SameComposition(ot.WFIn.MergedExprs[ii]) == false))
            return false;
    return true;
}

bool DIGHWAGInfo::
operator != (const DIGHWAGInfo &ot) const
{
    return (*this) != ot;
}

// Resolve waveform usage and find choices
bool DIGHWAGInfo::
Resolve(UTLWFCompilerSupport &wfcomp, UTLAliasMapSupport &amap)
{
    if (wfcomp.Valid() && amap.Valid()) {
        bool status = true;
        const UTL_WaveformLib &dr_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HW_Drive);
        const UTL_WaveformLib &cp_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HW_Compare);
         const char *user_name = WFCompilerManager::instance() ->  GetTranslationTableName(WFCompilerManager::HW_Drive);	// Drive and Compare have same name
        int hwtype = WFCompilerManager::GetHardwareType();
        const std::set<unsigned int> &CCells = Parent.GetCompositeCells();
        std::set<unsigned int>::iterator it1;
        if ((WFIn.DrWaveformLU >= 0) || (WFIn.CpWaveformLU >= 0)) {
        					// Check to see if the Waveform choices have changed and if so, cause update LSBits
            for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {			// This should always be valid or the object structure is broken
                    int dr_index = ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, user_name);
                    if (dr_index != WFIn.DrWaveformLU)
                        Parent.ResetStatusBit(AliasGroupBuilt);
                    int cp_index = ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, user_name);
                    if (cp_index != WFIn.CpWaveformLU)
                        Parent.ResetStatusBit(AliasGroupBuilt);
                }
                else { throw std::runtime_error("Internal issue 1 in XS::DIGHWAGInfo::Resolve"); }
            }
        }
        if ((Parent.GetStatus() & AliasGroupBuilt) == 0) {
            LSBits = LSWFAll;
            it1 = CCells.begin();
            UTLCCellSupport ccell(*it1);
            if (ccell.Valid()) {		// This should always be valid or the object structure is broken
		// Find the Waveform LSBit choices, waveforms should have already been validated
                WFIn.DrWaveformLU = ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, user_name);
                WFIn.CpWaveformLU = ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, user_name);
                int dr_ls_bits = 0, cp_ls_bits = 0;
                if (WFIn.DrWaveformLU >= 0) {	// Validate figured out what is expected, this tells us the answer        
                    const UTL_UniqueWaveform &dr_unique = dr_table[WFIn.DrWaveformLU];
                    int num_unique = dr_unique.GetNumWaveforms();
                    for (int wfn = 0; wfn < num_unique; wfn++) {
                        const WaveformData &wf = static_cast<const XS::WaveformData &>(dr_unique[wfn]);
                        dr_ls_bits |= wf.GetLSModes();
                    }
                }
                if (WFIn.CpWaveformLU >= 0) {	// Validate figured out what is expected, this tells us the answer        
                    const UTL_UniqueWaveform &cp_unique = cp_table[WFIn.CpWaveformLU];
                    int num_unique = cp_unique.GetNumWaveforms();
                    for (int wfn = 0; wfn < num_unique; wfn++) {
                        const WaveformData &wf = static_cast<const XS::WaveformData &>(cp_unique[wfn]);
                        cp_ls_bits |= wf.GetLSModes();
                    }
                }
                if ((dr_ls_bits > 0) && (cp_ls_bits > 0))
                   LSBits = dr_ls_bits & cp_ls_bits;
                else if (dr_ls_bits > 0)
                   LSBits = dr_ls_bits;
                else if (cp_ls_bits > 0)
                   LSBits = cp_ls_bits;
            }
            else { throw std::runtime_error("Internal issue 2 in XS::DIGHWAGInfo::Resolve"); }
        }
        return status;
    }
    return false;
}

// Return the LSBits available
int DIGHWAGInfo::
GetLSBits() const
{
    return LSBits;
}

// Finish the resolve using per pin LSBit choice
bool DIGHWAGInfo::
Build(int lsbit, int pin)
{
    WFCompilerSlice &wfcompslice = Parent.GetParent();
    WFCompiler &wfcompiler = wfcompslice.GetParent();
    UTLWFCompilerSupport wfcomp = wfcompiler.GetGenericCompiler();
    ResAllocatorSlice *RAS = wfcompslice.GetResourceAllocator();
    if (wfcomp.Valid() && (RAS != NULL)) {
        bool status = true;
        int ii = 0;
        LSBitUsed = lsbit;
        bool is_dash = Parent.IsPeriodDash();
        int wfcompid = wfcompiler.GetWFCompilerId();
		// Process AliasMap information
        UTLAliasMapSupport amap = wfcomp.GetPinAliasMap(pin);
        unsigned int alias_map_id = amap.GetID();
        if (amap.Valid() == false) { throw std::runtime_error("Internal issue 1 in XS::DIGHWAGInfo::Build"); return false; }	// internal error - should not happen
	const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &amap_info = AliasGroup::GetAliasMapInfo(amap.GetID());		// cache of all the AliasMap information
		// Clear out previous build data
        WFIn.MergedExprs.clear();
        WFIn.Events.clear();
        WFIn.EdgeTypes.clear();
        LTSInfo.clear();
        for (ii = 0; ii < WFIn.LocalExprIds.size(); ii++)
            if (WFIn.LocalExprIds[ii] >= 0)
                wfcomp.DeleteLocalExpression(WFIn.LocalExprIds[ii]);
        WFIn.LocalExprIds.clear();
        if (is_dash)
            return true;			// No compile needed, just need everything properly initialized

        PinM PMPin = UTL_GetPinMFromPgid(pin);
        const char *WFRowName = NULL;
        Vx6_Attr &LSAttr = wfcompiler.GetLSAttr(pin);
        int wftagid = Parent.GetWFTAliasGroupId();
        bool need_io = (LSAttr.VDrvEnable() == FALSE) ? true : false;
        const UTL_WaveformLib &dr_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HW_Drive);
        const UTL_WaveformLib &cp_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HW_Compare);
        const std::set<unsigned int> &CCells = Parent.GetCompositeCells();
        std::set<unsigned int>::iterator it1, it2;
        std::map<int, UTLAliasMapSupport::UTLAliasInfo>::const_iterator it3, it4;
		// sort the CCells, compress as possible, setup LTSInfo to represent
	unsigned int drive_cell = UTLBaseWrapper::InvalidID, compare_cell = UTLBaseWrapper::InvalidID;
        for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
            UTLCCellSupport ccell(*it1);
            if (WFRowName == NULL)
                WFRowName = (const char *)ccell.GetWFCellName();
            it3 = amap_info.find(ccell.GetAliasId());
            if ((ccell.Valid() == false) || (it3 == amap_info.end())) { throw std::runtime_error("Internal issue 2 in XS::DIGHWAGInfo::Build"); return false; }	// internal error - should not happen
            if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS) {		// dash character not supported in VLSI mode
                char buff[4096];
                sprintf(buff, "PatternSetup %s, Pin %s is using Alias %c which is assigned to the Previous Source in AliasMap %s. Not supported in VLSI hardware mode.",
                    (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), ccell.GetAlias(), (const char *)amap.GetParentName());
                wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                status = false;
                continue;
            }

            WavesetId waveset(wftagid, it3 -> second.AliasData, it3 -> second.AliasDirection);
		// see if this Waveset is already reported
            int loc = -1;
            for (ii = 0; ii < LTSInfo.size(); ii++) {
                if (LTSInfo[ii].Waveset == waveset) {
                    loc = ii;
                    LTSInfo[ii].CCells.insert(*it1);
                    break;
                }
            }
            if (loc < 0) {		// new slot needed
                loc = LTSInfo.size();
                OutData data;
                data.Waveset = waveset;
                data.CCells.insert(*it1);
                LTSInfo.push_back(data);
            }
            	// update attributes
            switch(it3 -> second.AliasDirection) {
                case UTLAliasMapSupport::UTL_AM_DIR_INPUT:
                    LTSInfo[loc].Flags |= AADrive;
                    if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_DSPSEND)
                        LTSInfo[loc].Flags |= AADSPIn;
                    else if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_REGSEND)
                        LTSInfo[loc].Flags |= AAREGIn;
                    if (drive_cell == UTLBaseWrapper::InvalidID)
                        drive_cell = *it1;
                    break;
                case UTLAliasMapSupport::UTL_AM_DIR_OUTPUT:
                case UTLAliasMapSupport::UTL_AM_DIR_MASK:
                    LTSInfo[loc].Flags |= AACompare;
                    if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_DSPSEND)
                        LTSInfo[loc].Flags |= AADSPOut;
                    else if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_REGSEND)
                        LTSInfo[loc].Flags |= AAREGOut;
                    if (compare_cell == UTLBaseWrapper::InvalidID)
                        compare_cell = *it1;
                    break;
                case UTLAliasMapSupport::UTL_AM_DIR_BOTH:
                    LTSInfo[loc].Flags |= AADrive;
                    LTSInfo[loc].Flags |= AACompare;
                    if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_DSPSEND)		// test case logic
                        LTSInfo[loc].Flags |= AADSPIn;
                    else if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_REGSEND)
                        LTSInfo[loc].Flags |= AAREGIn;
                    if (drive_cell == UTLBaseWrapper::InvalidID)
                        drive_cell = *it1;
                    if (compare_cell == UTLBaseWrapper::InvalidID)
                        compare_cell = *it1;
                    break;
                default: 
                    break;
            }
            if (ccell.GetGCell().IsScanCell()) {
                if (it3 -> second.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_INPUT)
                    LTSInfo[loc].Flags |= AAScanIn;
                else if (it3 -> second.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_OUTPUT)
                    LTSInfo[loc].Flags |= AAScanOut;
            }
        }
        if (status == false)
            return status;			// Don't proceed if we already have errors
		// Transfer the expressions to the marker locations as per TranslationTable
        int dr_pick = -1, cp_pick = -1;

	// Drive waveform resolve
        if ((WFIn.DrWaveformLU >= 0) && (drive_cell != UTLBaseWrapper::InvalidID)) {
			// Find first waveform with LS choice and the least number of edges (minimizes retrigger issues)
            const UTL_UniqueWaveform &dr_unique = dr_table[WFIn.DrWaveformLU];
            int num_unique = dr_unique.GetNumWaveforms();
            int pick = -1, nedges = 1000;
            for (int wfn = 0; wfn < num_unique; wfn++) {
                const WaveformData &wf = static_cast<const XS::WaveformData &>(dr_unique[wfn]);
                if (wf.GetLSModes() & LSBitUsed) {
                    if (dr_pick < 0) {
                        dr_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                    else if (wf.NumEvents() < nedges) {
                        dr_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                }
            }
            if (dr_pick < 0) { throw std::runtime_error("Internal issue 3 in XS::DIGHWAGInfo::Build"); return false; }	// internal error - should not happen
            const WaveformData &wf = static_cast<const XS::WaveformData &>(dr_unique[dr_pick]);
            std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
            UTLCCellSupport ccell(drive_cell);
            ccell.GetWaveformInfo(UTL_DriveWFType, events);
		// At present, there is a 1 to 1 relationship between the TranslationTable and user waveform due
 		// to the minimum number of edge rule above. This can change in the future to which this algorithm
		// will have to made much more intelligent.

		// Build up the WFIn data structure
	    WFIn.MergedExprs.resize(events.size(), UTL_VOID);
	    WFIn.Events.resize(events.size(), UTL_FIRST_STATE);
	    WFIn.EdgeTypes.resize(events.size(), MSD_ET_Unknown);
            WFIn.CpStart = events.size();
            for (ii = 0; ii < events.size(); ii++) {
                WFIn.Events[ii] = events[ii].first;
                WFIn.MergedExprs[ii] = events[ii].second;
                WFIn.EdgeTypes[ii] = wf.GetEdgeType(ii);
            }
        }

	// Compare waveform resolve
        if ((WFIn.CpWaveformLU >= 0) && (compare_cell != UTLBaseWrapper::InvalidID)) {

			// Find first waveform with LS choice and the least number of edges (minimizes retrigger issues)
            const UTL_UniqueWaveform &cp_unique = cp_table[WFIn.CpWaveformLU];
            int num_unique = cp_unique.GetNumWaveforms();
            int pick = -1, nedges = 1000;
            for (int wfn = 0; wfn < num_unique; wfn++) {
                const WaveformData &wf = static_cast<const XS::WaveformData &>(cp_unique[wfn]);
                if (wf.GetLSModes() & LSBitUsed) {
                    if (cp_pick < 0) {
                        cp_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                    else if (wf.NumEvents() < nedges) {
                        cp_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                }
            }
            if (cp_pick < 0) { throw std::runtime_error("Internal issue 4 in XS::DIGHWAGInfo::Build"); return false; }	// internal error - should not happen
            const WaveformData &wf = static_cast<const XS::WaveformData &>(cp_unique[cp_pick]);
            std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
            UTLCCellSupport ccell(compare_cell);
            ccell.GetWaveformInfo(UTL_CompareWFType, events);
		// At present, there is a 1 to 1 relationship between the TranslationTable and user waveform due
 		// to the minimum number of edge rule above. This can change in the future to which this algorithm
		// will have to made much more intelligent.

		// Build up the WFIn data structure
	    WFIn.MergedExprs.resize(WFIn.CpStart + events.size(), UTL_VOID);
	    WFIn.Events.resize(WFIn.CpStart + events.size(), UTL_FIRST_STATE);
	    WFIn.EdgeTypes.resize(WFIn.CpStart + events.size(), MSD_ET_Unknown);
            for (ii = 0; ii < events.size(); ii++) {
                WFIn.Events[WFIn.CpStart + ii] = events[ii].first;
                WFIn.MergedExprs[WFIn.CpStart + ii] = events[ii].second;
                WFIn.EdgeTypes[WFIn.CpStart + ii] = wf.GetEdgeType(ii);
            }
        }
	// Resolve and submit the pin output data
        for (ii = 0; ii < LTSInfo.size(); ii++) {
            int zz, dr_edge = tgD1, cp_edge = tgR1;
            LTSInfo[ii].InLoc.resize(NMarkers, -1);
            LTSInfo[ii].Regs.resize(NMarkers, FIRST_REG);
            LTSInfo[ii].Events.resize(NMarkers, UTL_FIRST_STATE);
            int user_data = LTSInfo[ii].Waveset.GetData();
		// Process Drive edges
            if (LTSInfo[ii].Flags & AADrive) {		// Drive is not qualified by Alias
                bool dr_on = need_io ? (WFIn.DrWaveformLU >= 0) ?UTL_IsDriverON(WFIn.Events[0]) : true : true;
                for (zz = 1; zz < WFIn.CpStart; zz++) {
                    if (WFIn.Events[zz] > UTL_FIRST_STATE) {
                        LTSInfo[ii].Events[dr_edge] = GetDriveEvent(WFIn.Events[zz], dr_on, user_data);
                        if (LTSInfo[ii].Events[dr_edge] > UTL_FIRST_STATE) {
                            LTSInfo[ii].InLoc[dr_edge] = zz;
                            LTSInfo[ii].MarkerMask |= (1 << dr_edge);
                            LTSInfo[ii].Regs[dr_edge] = GetDriveReg(LTSInfo[ii].Events[dr_edge], dr_edge);
                            dr_edge++;
                        }
                    }
                }
            }
		// Process Compare edges
            if (LTSInfo[ii].Flags & AACompare) {		// Compare has I/O and Compare edges qualified by Mask
		// Search for compare windows since they have to align on tgR1/tgR3 for open, tgR2/tgR4 for close
                int usage_flags = 0;
                if (user_data >= 0) {		// Filter out Mask
                    for (zz = WFIn.CpStart + 1; zz < WFIn.Events.size(); zz++) {
                        if (UTL_IsWindowEvent(WFIn.Events[zz])) {
                            if (UTL_HasCompare(WFIn.Events[zz])) {		// indicates open window
                                int mk = (usage_flags & (1 << tgR1)) ? tgR3 : tgR1;
                                LTSInfo[ii].Events[mk] = GetCompareEvent(WFIn.Events[zz], user_data);
                                if (LTSInfo[ii].Events[mk] > UTL_FIRST_STATE) {
                                    usage_flags |= (1 << mk);
                                    LTSInfo[ii].InLoc[mk] = zz;
                                    LTSInfo[ii].MarkerMask |= (1 << mk);
                                    LTSInfo[ii].Regs[mk] = GetCompareReg(LTSInfo[ii].Events[mk], mk);
                                }
                            }
                            else {						// indicates close window
                                int mk = (usage_flags & (1 << tgR2)) ? tgR4  : tgR2;
                                LTSInfo[ii].Events[mk] = GetCompareEvent(WFIn.Events[zz], user_data);
                                if (LTSInfo[ii].Events[mk] > UTL_FIRST_STATE) {
                                    usage_flags |= (1 << mk);
                                    LTSInfo[ii].InLoc[mk] = zz;
                                    LTSInfo[ii].MarkerMask |= (1 << mk);
                                    LTSInfo[ii].Regs[mk] = GetCompareReg(LTSInfo[ii].Events[mk], mk);
                                }
                            }
                        }
                    }
                }
		// Go back and get anything else
                bool dr_on = need_io ? UTL_IsDriverOFF(WFIn.Events[WFIn.CpStart]) : false;
                for (zz = WFIn.CpStart + 1; zz < WFIn.Events.size(); zz++) {
                    if (WFIn.Events[zz] > UTL_FIRST_STATE) {
                        if (UTL_HasCompare(WFIn.Events[zz]) && (UTL_IsWindowEvent(WFIn.Events[zz]) == false)) {
                            if (user_data >= 0) {		// Filter out Mask
                                cp_edge = -1;
                                for (int mk = tgR1; mk <= tgR4; mk++) {
                                    if ((usage_flags & (1 << mk)) == 0) {
                                        cp_edge = mk;
                                        break;
                                    }
                                }
                                if ((cp_edge >= tgR1) && (cp_edge <= tgR4)) {
                                    LTSInfo[ii].Events[cp_edge] = GetCompareEvent(WFIn.Events[zz], user_data);
                                    if (LTSInfo[ii].Events[cp_edge] > UTL_FIRST_STATE) {
                                        usage_flags |= (1 << cp_edge);
                                        LTSInfo[ii].InLoc[cp_edge] = zz;
                                        LTSInfo[ii].MarkerMask |= (1 << cp_edge);
                                        LTSInfo[ii].Regs[cp_edge] = GetCompareReg(LTSInfo[ii].Events[cp_edge], cp_edge);
                                    }
                                }
                            }
                        }
                        else if (UTL_HasIO(WFIn.Events[zz])) {
                            UTL_StateType io_event = GetDriveEvent(WFIn.Events[zz], dr_on, user_data);
                            if (io_event > UTL_FIRST_STATE) {
                                if (dr_edge > tgD4) {			// too many drive edges used
                                    char buff[1024];
                                    sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s: Too many drive/IO edges used between Drive and Compare streams (happens with BOTH direction).", 
                                        (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), WFRowName);
                                    wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                    status = false;
                                }
                                else {
                                    LTSInfo[ii].Events[dr_edge] = io_event;
                                    LTSInfo[ii].InLoc[dr_edge] = zz;
                                    LTSInfo[ii].MarkerMask |= (1 << dr_edge);
                                    LTSInfo[ii].Regs[dr_edge] = GetDriveReg(LTSInfo[ii].Events[dr_edge], dr_edge);
                                    dr_edge++;
                                }
                            }
                        }
                    }
                }
            }
		// Balance the timing based on current context

		// Submit to Resource Allocator
            XSWavesetInfo info;
            info.Waveset = LTSInfo[ii].Waveset;
            info.Flags = LTSInfo[ii].Flags;
            for (it1 = LTSInfo[ii].CCells.begin(); it1 != LTSInfo[ii].CCells.end(); ++it1)
                info.GCells.insert(UTLCCellSupport(*it1).GetGCell().GetID());
            RAS -> SubmitPinInfo(WFCT_DIGHW, pin, wfcompid, info);
        }
        if (status) {
            WFIn.LocalExprIds.resize(WFIn.MergedExprs.size(), -1);
            for (ii = 0; ii < WFIn.LocalExprIds.size(); ii++)
                if (WFIn.MergedExprs[ii].Valid())
                    WFIn.LocalExprIds[ii] = wfcomp.AllocateLocalExpression(WFIn.MergedExprs[ii]);
        }
        return status;
    }
    return false;
}

static const int XS_HWNumWavesets = 64;


// Process the PinMCL information
void DIGHWAGInfo::
ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done)
{
   if (Parent.IsPeriodDash())
       return;
    WFCompilerSlice &wfcompslice = Parent.GetParent();
    WFCompiler &wfcompiler = wfcompslice.GetParent();
    UTLWFCompilerSupport wfcomp = wfcompiler.GetGenericCompiler();
    if (wfcomp.Valid()) {
        int pin = Parent.GetPin();
	// Program pins into DIG (VLSI) mode as needed
        Expression t0_expr = Parent.GetParent().GetParent().GetT0Expr();
        if ((flags & DIGHW) == 0) {                     // this is needed once per every pin group per PinConfig
            wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, TGMODE, pin_ee, t0_expr, EVr_TGMODE_VLSI_MODE2 | TSF_PatGen1_2_4CM, segment_id);
            flags |= DIGHW;
        }
        for (int ii = 0; ii < LTSInfo.size(); ii++) {
            int lts = LTSInfo[ii].LTS;
            if ((lts >= 0) && (lts < XS_HWNumWavesets))  {
                if (done[WFCT_DIGHW][lts][NMarkers] == false) {
                    wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, FATGEV_NOA, pin_ee, t0_expr, lts | EVr_TIMESET_RANGE_NON_EMR_BIT | TSF_PatGen1_2_4CM, segment_id);
                    done[WFCT_DIGHW][lts][NMarkers] = true;
                }
                for (int mk = 0; mk < LTSInfo[ii].Events.size(); mk++) {
                    if (LTSInfo[ii].Events[mk] > UTL_FIRST_STATE) {
                        int loc = LTSInfo[ii].InLoc[mk];
                        if ((loc >= 0) && (loc < WFIn.MergedExprs.size()) && WFIn.MergedExprs[loc].Valid() && (done[WFCT_DIGHW][lts][mk] == false)) {
                            int expr_id = Parent.GetParent().GetCompressedTiming(Parent.GetPin(), WFCT_DIGHW, mk, lts);
                            if ((expr_id < 0) && (loc < WFIn.LocalExprIds.size()))
                                expr_id = WFIn.LocalExprIds[loc];
                            if (expr_id >= 0) {
                                Expression ee = wfcomp.GetLocalExpression(expr_id);
                                wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, LTSInfo[ii].Regs[mk], pin_ee, ee, lts | EVr_TIMESET_RANGE_NON_EMR_BIT | TSF_PatGen1_2_4CM, segment_id);
                                done[WFCT_DIGHW][lts][mk] = true;
                            }
                        }
                    }
                }
            }
        }
    }
}

// Resource Allocator has done its job, tell all the alias groups to update accordingly.
void DIGHWAGInfo::
FinishResolve()
{
    WFCompilerSlice &wfcompslice = Parent.GetParent();
    WFCompiler &wfcompiler = wfcompslice.GetParent();
    UTLWFCompilerSupport wfcomp = wfcompiler.GetGenericCompiler();
    ResAllocatorSlice *RAS = wfcompslice.GetResourceAllocator();
    if (wfcomp.Valid() && (RAS != NULL)) {
        int wfcompid = wfcompiler.GetWFCompilerId();
        int pin = Parent.GetPin();
	// Bring LTSA assignment back from ResourceAllocator
       for (int ws = 0; ws < LTSInfo.size(); ws++)
           LTSInfo[ws].LTS = RAS -> GetLTSA(WFCT_DIGHW, pin, wfcompid, LTSInfo[ws].Waveset);
    }
}

// Reset the class to initial state for incremental update 
void DIGHWAGInfo::
Zap()
{
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    LSBits = 0;
    LSBitUsed = 0;
    WFIn.DrWaveformLU = -1;
    WFIn.CpWaveformLU = -1;
    WFIn.CpStart = 0;
    if (wfcomp.Valid()) {
        for (int ii = 0; ii < WFIn.LocalExprIds.size(); ii++)
            if (WFIn.LocalExprIds[ii] >= 0)
                wfcomp.DeleteLocalExpression(WFIn.LocalExprIds[ii]);
    }
    WFIn.LocalExprIds.clear();
    WFIn.MergedExprs.clear();
    ResAllocatorSlice *RAS = Parent.GetParent().GetResourceAllocator();
    if (RAS != NULL) {
        int wfcompid = Parent.GetParent().GetParent().GetWFCompilerId();
        int pin = Parent.GetPin();
        for (int ii = 0; ii < LTSInfo.size(); ii++)
            if (LTSInfo[ii].Waveset.Valid())
                RAS -> UnsubmitPinInfo(WFCT_DIGHW, pin, wfcompid, LTSInfo[ii].Waveset);
    }
    LTSInfo.clear();
}

bool DIGHWAGInfo::
IsMasterGroup(int lts) const
{
    std::set<int> ags = Parent.GetParent().GetCompressAliasGroups(Parent.GetPin(), WFCT_DIGHW, lts);
    if (ags.empty())
        return true;
    const AliasGroup *first_group = Parent.GetParent().GetGroup(Parent.GetPin(), *(ags.begin()));
    if ((first_group == NULL) || (first_group != &Parent))
        return false;                   // only the first group is the master
    return true;
}

// Print CompileInfo pin information
void DIGHWAGInfo::
PrintPinInfo(int lts, int indent, int &flags) const
{
   if (Parent.IsPeriodDash())
       return;
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    WFTAliasGroupId wagid(Parent.GetWFTAliasGroupId());
    UTLWFTNameSupport wftname(wagid.GetWFTNameId());
    ResAllocatorSlice *RAS = Parent.GetParent().GetResourceAllocator();
    if (wfcomp.Valid() && wftname.Valid() && (RAS != NULL)) {
        for (int ii = 0; ii < LTSInfo.size(); ii++) {
            if ((LTSInfo[ii].LTS == lts) && IsMasterGroup(lts)) {
                if ((flags & DIGHW) == 0) {                 // show the header for HW
                    fprintf(stdout, "\n%sDIG 16 (DIG hardware mode, 16 pin configuration)\n", GetIndent(indent));
                    fprintf(stdout, "%sLTS D1 Event   D1 Value   D2 Event   D2 Value   D3 Event   D3 Value   D4 Event   D4 Value   R1 Event         R1 Value   R2 Event         R2 Value   R3 Event         R3 Value   R4 Event         R4 Value\n", GetIndent(indent));
                    fprintf(stdout, "%s---|---------------------|---------------------|---------------------|---------------------|---------------------------|---------------------------|---------------------------|---------------------------\n", GetIndent(indent));
                    flags |= DIGHW;
                }
                fprintf(stdout, "%s%-3d", GetIndent(indent), lts);
                for (int mk = 0; mk < LTSInfo[ii].Events.size(); mk++) {
                    int loc = (LTSInfo[ii].Events[mk] > UTL_FIRST_STATE) ? LTSInfo[ii].InLoc[mk] : -1;
                    if (mk < tgR1) {
                        if ((loc >= 0) && (loc < WFIn.MergedExprs.size()) && WFIn.MergedExprs[loc].Valid())
                            fprintf(stdout, " %-10s %-10s", xs_GetStateName(LTSInfo[ii].Events[mk]), (const char *)WFIn.MergedExprs[loc].GetDisplayString());
                        else
                            fprintf(stdout, " %10s %10s", "  ", "  ");
                    }
                    else {
                        if ((loc >= 0) && (loc < WFIn.MergedExprs.size()) && WFIn.MergedExprs[loc].Valid())
                            fprintf(stdout, " %-16s %-10s", xs_GetStateName(LTSInfo[ii].Events[mk]), (const char *)WFIn.MergedExprs[loc].GetDisplayString());
                        else
                            fprintf(stdout, " %16s %10s", "  ", "  ");
                    }
                }
                fprintf(stdout, "\n");
                return;
            }
        }
    }
}

// Get the LTS Address for specified CCell
int DIGHWAGInfo::
GetLTSA(unsigned int alias_map_id, unsigned int cellid, int &marker_mask) const
{
    if (Parent.IsPeriodDash())
        return -1;
    for (int ii = 0; ii < LTSInfo.size(); ii++) {
        if (LTSInfo[ii].CCells.find(cellid) != LTSInfo[ii].CCells.end()) {
            marker_mask = LTSInfo[ii].MarkerMask;
            return LTSInfo[ii].LTS;
        }
    }
    marker_mask = 0;
    return -1;
}

// Get timing values: indexed by lts, then marker with period value at NoMarker position
bool DIGHWAGInfo::
GetTiming(std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const
{
   if (Parent.IsPeriodDash())
       return false;
    WFTAliasGroupId wagid(Parent.GetWFTAliasGroupId());
    UTLWFTNameSupport wftname(wagid.GetWFTNameId());
    ResAllocatorSlice *RAS = Parent.GetParent().GetResourceAllocator();
    if (wftname.Valid() && (RAS != NULL)) {
        int pltsa = RAS -> GetPeriodLTSA(wftname);
        if (pltsa >= 0) {
            double per = Parent.GetParent().GetPeriod(wftname.GetID(), 0);
            int ii, max_lts = -1;
            for (ii = 0; ii < LTSInfo.size(); ii++)
                if (LTSInfo[ii].LTS > max_lts)
                    max_lts = LTSInfo[ii].LTS;
            if (max_lts >= 0) {
                if (max_lts >= timing.size())
                    timing.resize(max_lts+1);
                for (ii = 0; ii < LTSInfo.size(); ii++) {
                    int lts = LTSInfo[ii].LTS;
                    if ((lts >= 0) && (timing[lts].empty())) {		// Because of compression, another AliasGroup could have already programmed this
                        timing[lts].resize(NMarkers+1, std::pair<UTL_StateType, UTL::FloatM>(UTL_FIRST_STATE, UTL_VOID));	// One extra for period
                        timing[lts][NMarkers].second = per;
                        for (int mk = 0; mk < LTSInfo[ii].Events.size(); mk++) {
                            if (LTSInfo[ii].Events[mk] > UTL_FIRST_STATE) {
                                timing[lts][mk].first = LTSInfo[ii].Events[mk];
                                int loc = LTSInfo[ii].InLoc[mk];
                                if ((loc >= 0) && (loc < WFIn.MergedExprs.size()) && WFIn.MergedExprs[loc].Valid())
                                    timing[lts][mk].second = WFIn.MergedExprs[loc].GetFloatValue();
                            }
                        }
                    }
                }
                return true;
            }
        }
    }
    return false;
}

int DIGHWAGInfo::
GetLocalExprId(int lts, int mk) const
{
    for (int ii = 0; ii < LTSInfo.size(); ii++) {
        if (LTSInfo[ii].LTS == lts) {
            int loc = LTSInfo[ii].InLoc[mk];
            if ((loc >= 0) && (loc < WFIn.MergedExprs.size()) && WFIn.MergedExprs[loc].Valid())
                return WFIn.LocalExprIds[loc];
        }
    }
    return -1;
}

std::string DIGHWAGInfo::
FormatCompressVarianceError(int lts, int mk, double val) const
{
    std::string ret;
    for (int ii = 0; ii < LTSInfo.size(); ii++) {
        if (LTSInfo[ii].LTS == lts) {
            int loc = LTSInfo[ii].InLoc[mk];
            if ((loc >= 0) && (loc < WFIn.MergedExprs.size()) && WFIn.MergedExprs[loc].Valid()) {
                UTLCCellSupport ccell(*(LTSInfo[ii].CCells.begin()));
                if (ccell.Valid()) {
                    char buff[4096];
                    sprintf(buff, "\n    WFCell %s %s value %f%s", (const char *)ccell.GetWFCellName(), GetUserEdgeName(WFIn.EdgeTypes[loc]), (val > 1e-6) ? val * 1e6 : val * 1e9, (val >= 1e-6) ? "us" : "ns");
                    ret = buff;
                }
            }
        }
    }
    return ret;
}

static void xs_GenAliasStr(std::string &str, const std::set<unsigned int> &ccells)
{
    str.clear();
    for (std::set<unsigned int>::const_iterator it1 = ccells.begin(); it1 != ccells.end(); ++it1) {
        UTLCCellSupport ccell(*it1);
        if (ccell.Valid()) {
            if (str.size() > 0)
                str += ", ";
            str += ccell.GetAlias();
        } 
    }
}

void DIGHWAGInfo::
DebugDump(FILE *file, int indent) const
{
   if (Parent.IsPeriodDash())
       return;
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    if (LSBitUsed > 0) {
        std::string aliases;
        fprintf(file, "%sLSUsed %s, DIG HW content:\n", GetIndent(indent), xs_GetLSBitName(LSBitUsed));
        fprintf(file, "%sDrLU %4d, CpLU %4d, CpSt %d\n", GetIndent(indent+1), WFIn.DrWaveformLU, WFIn.CpWaveformLU, WFIn.CpStart);
        for (int ii = 0; ii < LTSInfo.size(); ii++) {
            xs_GenAliasStr(aliases, LTSInfo[ii].CCells);
            fprintf(file, "%sAlias %-15s, LTS %2d, Flags 0x%04X, Data %4d, Dir %d, WFTAg %d\n", GetIndent(indent+2), aliases.c_str(), LTSInfo[ii].LTS, LTSInfo[ii].Flags,
                LTSInfo[ii].Waveset.GetData(), LTSInfo[ii].Waveset.GetDirection(), LTSInfo[ii].Waveset.GetWFTAliasGroupId());
            for (int mk = 0; mk < LTSInfo[ii].Events.size(); mk++) {
                if (LTSInfo[ii].Events[mk] > UTL_FIRST_STATE) {
                    int loc = LTSInfo[ii].InLoc[mk];
                    fprintf(file, "%s%4s: Event %18s, Reg = %15s, User Expr = %s\n", GetIndent(indent+3), GetMarkerName(mk),  UTL_StateName(LTSInfo[ii].Events[mk]), 
                        ev_reg_name_to_name(reg_names(LTSInfo[ii].Regs[mk])), ((loc >= 0) && (loc < WFIn.MergedExprs.size())) ? (const char *)WFIn.MergedExprs[loc].GetDisplayString() : "");
                }
            }
        }
    }
}

void DIGHWAGInfo::
DeepCopyLocalExprs(std::vector<int> &exprs, const std::vector<int> &ot_exprs)
{
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    if (wfcomp.Valid() && (ot_exprs.size() > 0)) {
        exprs.resize(ot_exprs.size(), -1);
        for (int ii = 0; ii < ot_exprs.size(); ii++) {
            if (ot_exprs[ii] >= 0) {
                UTL::Expression ee = wfcomp.GetLocalExpression(ot_exprs[ii]);
                if (ee.Valid()) {
                    UTL::StringS str = ee.GetInputString();
                    if (str.Length() > 0) {
                        exprs[ii] = wfcomp.AllocateLocalExpression();
                        wfcomp.ChangeLocalExpression(exprs[ii], (const char *)str);
                    }
                }
            }
        }
    }
}

// ***************************************************************************** 

DIGHWAGInfo::InData::
InData() : DrWaveformLU(-1), CpWaveformLU(-1), CpStart(0), MergedExprs(), LocalExprIds(), EdgeTypes()
{
}

DIGHWAGInfo::OutData::
OutData() : Waveset(), CCells(), Flags(0), LTS(-1), MarkerMask(0), InLoc(), Regs(), Events()
{
}

DIGHWAGInfo::OutData::
OutData(const OutData &ot) : Waveset(ot.Waveset), CCells(ot.CCells), LTS(ot.LTS), Flags(ot.Flags), MarkerMask(ot.MarkerMask), InLoc(ot.InLoc), Regs(ot.Regs), Events(ot.Events)
{
}

DIGHWAGInfo::OutData &DIGHWAGInfo::OutData::
operator =(const OutData &ot)
{
    Waveset = ot.Waveset;
    CCells = ot.CCells;
    LTS = ot.LTS;
    Flags = ot.Flags;
    MarkerMask = ot.MarkerMask;
    InLoc = ot.InLoc;
    Regs = ot.Regs;
    Events = ot.Events;
    return *this;
}


// ***************************************************************************** 

DIGHDAGInfo::
DIGHDAGInfo(AliasGroup &parent) : Parent(parent), LSBits(0), LSBitUsed(0), WFIn(), LTSInfo()
{
}

DIGHDAGInfo::
DIGHDAGInfo(AliasGroup &parent, const DIGHDAGInfo &ot) : Parent(parent),
    LSBits(ot.LSBits), LSBitUsed(ot.LSBitUsed), WFIn(), LTSInfo(ot.LTSInfo)
{
    WFIn.CpWaveformLU = ot.WFIn.DrWaveformLU;
    WFIn.CpWaveformLU = ot.WFIn.CpWaveformLU;
    WFIn.MergedExprs = ot.WFIn.MergedExprs;
    WFIn.Events = ot.WFIn.Events;
    WFIn.EdgeTypes = ot.WFIn.EdgeTypes;
   DeepCopyLocalExprs(WFIn.LocalExprIds, ot.WFIn.LocalExprIds);
}

DIGHDAGInfo::
~DIGHDAGInfo()
{
    Zap();
}

DIGHDAGInfo &DIGHDAGInfo::
operator = (const DIGHDAGInfo &ot)
{
    Zap();
    LSBits = ot.LSBits;
    LSBitUsed = ot.LSBitUsed;
    WFIn.DrWaveformLU = ot.WFIn.DrWaveformLU;
    WFIn.CpWaveformLU = ot.WFIn.CpWaveformLU;
    WFIn.MergedExprs = ot.WFIn.MergedExprs;
    WFIn.Events = ot.WFIn.Events;
    WFIn.EdgeTypes = ot.WFIn.EdgeTypes;
    DeepCopyLocalExprs(WFIn.LocalExprIds, ot.WFIn.LocalExprIds);
    LTSInfo = ot.LTSInfo;
    return *this;
}

bool DIGHDAGInfo::
operator == (const DIGHDAGInfo &ot) const
{
    if ((LSBits != ot.LSBits) || (LSBitUsed != ot.LSBitUsed) || (WFIn.DrWaveformLU != ot.WFIn.DrWaveformLU) || 
        (WFIn.MergedExprs.size() != ot.WFIn.MergedExprs.size()) || (WFIn.CpWaveformLU != ot.WFIn.CpWaveformLU) || (WFIn.Events != ot.WFIn.Events))
        return false;
    int ii;
    for (ii = 0; ii < WFIn.MergedExprs.size(); ii++)
        if (WFIn.MergedExprs[ii].Valid() != ot.WFIn.MergedExprs[ii].Valid())
            return false;
    for (ii = 0; ii < WFIn.MergedExprs.size(); ii++)
        if (WFIn.MergedExprs[ii].Valid() && (WFIn.MergedExprs[ii].SameComposition(ot.WFIn.MergedExprs[ii]) == false))
            return false;
    return true;
}

bool DIGHDAGInfo::
operator != (const DIGHDAGInfo &ot) const
{
    return (*this) != ot;
}

static int xs_num_real_drive_events(const std::vector<std::pair<UTL_StateType, UTL::Expression> > &events)
{
    int ret = 0;
    int io_edge = -1, dt_edge = -1, ndrive = 0;
    for (int ii = 1; ii < events.size(); ii++) {
        if (UTL_HasIO(events[ii].first) && UTL_IsDriverON(events[ii].first)) {	// stand alone driver on
            if (io_edge < 0)
                io_edge = ii;
            ndrive++;
        }
        else if (UTL_HasDrive(events[ii].first)) {
            if ((io_edge >= 0) && (dt_edge < 0))
                dt_edge = ii;
            ndrive++;
        }
    }
    if ((io_edge >= 0) && (dt_edge >= 0) && events[io_edge].second.SameComposition(events[dt_edge].second))
        return ndrive - 1;
    return ndrive;
}

// Resolve waveform usage and find choices
bool DIGHDAGInfo::
Resolve(UTLWFCompilerSupport &wfcomp, UTLAliasMapSupport &amap)
{
    if (wfcomp.Valid() && amap.Valid()) {
        bool status = true;
        const UTL_WaveformLib &dr_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HD_Drive);
        const UTL_WaveformLib &cp_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HD_Compare);
         const char *user_name = WFCompilerManager::instance() ->  GetTranslationTableName(WFCompilerManager::HD_Drive);	// Drive and Compare have same name
        int hwtype = WFCompilerManager::GetHardwareType();
        const std::set<unsigned int> &CCells = Parent.GetCompositeCells();
        std::set<unsigned int>::iterator it1;
        if ((WFIn.DrWaveformLU >= 0) || (WFIn.CpWaveformLU >= 0)) {
        					// Check to see if the Waveform choices have changed and if so, cause update LSBits
            for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {			// This should always be valid or the object structure is broken
                    int dr_index = ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, user_name);
                    if (dr_index != WFIn.DrWaveformLU)
                        Parent.ResetStatusBit(AliasGroupBuilt);
                    int cp_index = ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, user_name);
                    if (cp_index != WFIn.CpWaveformLU)
                        Parent.ResetStatusBit(AliasGroupBuilt);
                }
                else { throw std::runtime_error("Internal issue 1 in XS::DIGHDAGInfo::Resolve"); }
            }
        }
        if ((Parent.GetStatus() & AliasGroupBuilt) == 0) {
            LSBits = LSWFAll;
            it1 = CCells.begin();
            UTLCCellSupport ccell(*it1);
            if (ccell.Valid()) {		// This should always be valid or the object structure is broken
		// Find the Waveform LSBit choices, waveforms should have already been validated
                WFIn.DrWaveformLU = ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, user_name);
                WFIn.CpWaveformLU = ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, user_name);
                int dr_ls_bits = 0, cp_ls_bits = 0;
                if (WFIn.DrWaveformLU >= 0) {	// Validate figured out what is expected, this tells us the answer        
                    std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
                    ccell.GetWaveformInfo(UTL_DriveWFType, events);
                    const UTL_UniqueWaveform &dr_unique = dr_table[WFIn.DrWaveformLU];
                    int num_unique = dr_unique.GetNumWaveforms();
                    for (int wfn = 0; wfn < num_unique; wfn++) {
                        const WaveformData &wf = static_cast<const XS::WaveformData &>(dr_unique[wfn]);
                        dr_ls_bits |= wf.GetLSModes();
                    }
                    int ndrive = xs_num_real_drive_events(events);
                    if (ndrive > 2)
                        dr_ls_bits &= ~LS_Pat2;
                    if (ndrive > 3)
                        dr_ls_bits &= ~LS_Pat3;
                }
                if (WFIn.CpWaveformLU >= 0) {	// Validate figured out what is expected, this tells us the answer        
                    const UTL_UniqueWaveform &cp_unique = cp_table[WFIn.CpWaveformLU];
                    int num_unique = cp_unique.GetNumWaveforms();
                    for (int wfn = 0; wfn < num_unique; wfn++) {
                        const WaveformData &wf = static_cast<const XS::WaveformData &>(cp_unique[wfn]);
                        cp_ls_bits |= wf.GetLSModes();
                    }
                }
                if ((dr_ls_bits > 0) && (cp_ls_bits > 0))
                   LSBits = dr_ls_bits & cp_ls_bits;
                else if (dr_ls_bits > 0)
                   LSBits = dr_ls_bits;
                else if (cp_ls_bits > 0)
                   LSBits = cp_ls_bits;
            }
            else { throw std::runtime_error("Internal issue 2 in XS::DIGHDAGInfo::Resolve"); }
        }
        return status;
    }
    return false;
}

// Return the LSBits available
int DIGHDAGInfo::
GetLSBits() const
{
    return LSBits;
}

static bool FilterIO(int num_events, std::vector<std::pair<UTL_StateType, UTL::Expression> > &events)
{
    int orig_num = events.size() - 1;           // take off entry state
    if (orig_num > num_events) {
        for (int ii = 1; ii < events.size() - 1; ii++) {
            if (UTL_HasIO(events[ii].first) && UTL_IsDriverON(events[ii].first)) {      // stand alone driver on
                if (UTL_HasDrive(events[ii + 1].first) && events[ii].second.SameComposition(events[ii + 1].second)) {
                    for (int zz = ii + 1; zz < events.size(); zz++) {
                        events[zz - 1].first = events[zz].first;
                        events[zz - 1].second = events[zz].second;
                    }
                    orig_num--;
                    if (orig_num == num_events) {
                        events.resize(orig_num + 1);
                        return true;
                    }
                }
            }
        }
        return (orig_num <= num_events) ? true : false;
    }
    return true;
}

static int HD_D4R0Mask = (1 << tgD1) | (1 << tgD2) | (1 << tgD3) | (1 << tgD4);
static int HD_D3R1Mask = (1 << tgD1) | (1 << tgD2) | (1 << tgD3) | (1 << tgR2);
static int HD_D2R2Mask = (1 << tgD1) | (1 << tgD2) | (1 << tgR1) | (1 << tgR2);
static int HD_AllDrive = HD_D4R0Mask;
static int HD_AllComp  = (1 << tgR1) | (1 << tgR2);

static bool ValidMarker(LSModes mode, int mk)
{
    switch(mode) {
        case LS_Pat2:   return (HD_D2R2Mask & (1 << mk)) ? true : false;
        case LS_Pat3:   return (HD_D3R1Mask & (1 << mk)) ? true : false;
        case LS_Pat4:   return (HD_D4R0Mask & (1 << mk)) ? true : false;
        default:        return false;
    }
}

// Finish the resolve using per pin LSBit choice
bool DIGHDAGInfo::
Build(int lsbit, int pin)
{
    WFCompilerSlice &wfcompslice = Parent.GetParent();
    WFCompiler &wfcompiler = wfcompslice.GetParent();
    UTLWFCompilerSupport wfcomp = wfcompiler.GetGenericCompiler();
    ResAllocatorSlice *RAS = wfcompslice.GetResourceAllocator();
    if (wfcomp.Valid() && (RAS != NULL)) {
        bool status = true;
        int ii = 0;
        LSBitUsed = lsbit;
        bool is_dash = Parent.IsPeriodDash();
		// Process AliasMap information
        UTLAliasMapSupport amap = wfcomp.GetPinAliasMap(pin);
        unsigned int alias_map_id = amap.GetID();
        if (amap.Valid() == false) { throw std::runtime_error("Internal issue 1 in XS::DIGHDAGInfo::Build"); return false; }	// internal error - should not happen
	const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &amap_info = AliasGroup::GetAliasMapInfo(amap.GetID());		// cache of all the AliasMap information
		// Clear out previous build data
        WFIn.MergedExprs.clear();
        WFIn.Events.clear();
        WFIn.EdgeTypes.clear();
        LTSInfo.clear();
        for (ii = 0; ii < WFIn.LocalExprIds.size(); ii++)
            if (WFIn.LocalExprIds[ii] >= 0)
                wfcomp.DeleteLocalExpression(WFIn.LocalExprIds[ii]);
        WFIn.LocalExprIds.clear();
        if (is_dash)
            return true;			// No compile needed, just need everything properly initialized

        int num_dr_edges = 0, /*num_cp_edges = 0,*/ valid_markers = 0;
        Vx6_Attr &LSAttr = wfcompiler.GetLSAttr(pin);
        if (LSBitUsed == (1 << LS_Pat4)) {
            LSAttr.VDnRnMode(true);
            LSAttr.DnRnMode(Vx6_Attr::D4R0);
            num_dr_edges = 4;
            //num_cp_edges = 0;
            valid_markers = HD_D4R0Mask;
        }
        else if (LSBitUsed == (1 << LS_Pat3)) {
            LSAttr.VDnRnMode(true);
            LSAttr.DnRnMode(Vx6_Attr::D3R1);
            num_dr_edges = 3;
            //num_cp_edges = 1;
            valid_markers = HD_D3R1Mask;
        }
        else if (LSBitUsed == (1 << LS_Pat2)) {
            LSAttr.VDnRnMode(true);
            LSAttr.DnRnMode(Vx6_Attr::D2R2);
            num_dr_edges = 2;
            //num_cp_edges = 2;
            valid_markers = HD_D2R2Mask;
        }
        PinM PMPin = UTL_GetPinMFromPgid(pin);
        const char *WFRowName = NULL;
        int wftagid = Parent.GetWFTAliasGroupId();
        bool need_io = (LSAttr.VDrvEnable() == FALSE) ? true : false;
        const UTL_WaveformLib &dr_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HD_Drive);
        const UTL_WaveformLib &cp_table = WFCompilerManager::instance() -> GetTranslationTable(WFCompilerManager::HD_Compare);
        const std::set<unsigned int> &CCells = Parent.GetCompositeCells();
        std::set<unsigned int>::iterator it1, it2;
        std::map<int, UTLAliasMapSupport::UTLAliasInfo>::const_iterator it3, it4;
		// sort the CCells, compress as possible, setup LTSInfo to represent
	unsigned int drive_cell = UTLBaseWrapper::InvalidID, compare_cell = UTLBaseWrapper::InvalidID;
        for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
            UTLCCellSupport ccell(*it1);
            if (WFRowName == NULL)
                WFRowName = (const char *)ccell.GetWFCellName();
            it3 = amap_info.find(ccell.GetAliasId());
            if ((ccell.Valid() == false) || (it3 == amap_info.end())) { throw std::runtime_error("Internal issue 2 in XS::DIGHDAGInfo::Build"); return false; }	// internal error - should not happen
            if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS) {		// dash character not supported in VLSI mode
                char buff[4096];
                sprintf(buff, "PatternSetup %s, Pin %s is using Alias %c which is assigned to the Previous Source in AliasMap %s. Not supported in VLSI hardware mode.",
                    (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), ccell.GetAlias(), (const char *)amap.GetParentName());
                wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                status = false;
                continue;
            }

            WavesetId waveset(wftagid, it3 -> second.AliasData, it3 -> second.AliasDirection);
		// see if this Waveset is already reported
            int loc = -1;
            for (ii = 0; ii < LTSInfo.size(); ii++) {
                if (LTSInfo[ii].Waveset == waveset) {
                    loc = ii;
                    LTSInfo[ii].CCells.insert(*it1);
                    break;
                }
            }
            if (loc < 0) {		// new slot needed
                loc = LTSInfo.size();
                OutData data;
                data.Waveset = waveset;
                data.CCells.insert(*it1);
                LTSInfo.push_back(data);
            }
            	// update attributes
            switch(it3 -> second.AliasDirection) {
                case UTLAliasMapSupport::UTL_AM_DIR_INPUT:
                    LTSInfo[loc].Flags |= AADrive;
                    if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_DSPSEND)
                        LTSInfo[loc].Flags |= AADSPIn;
                    else if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_REGSEND)
                        LTSInfo[loc].Flags |= AAREGIn;
                    if (drive_cell == UTLBaseWrapper::InvalidID)
                        drive_cell = *it1;
                    break;
                case UTLAliasMapSupport::UTL_AM_DIR_OUTPUT:
                case UTLAliasMapSupport::UTL_AM_DIR_MASK:
                    LTSInfo[loc].Flags |= AACompare;
                    if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_DSPSEND)
                        LTSInfo[loc].Flags |= AADSPOut;
                    else if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_REGSEND)
                        LTSInfo[loc].Flags |= AAREGOut;
                    if (compare_cell == UTLBaseWrapper::InvalidID)
                        compare_cell = *it1;
                    break;
                case UTLAliasMapSupport::UTL_AM_DIR_BOTH:
                    LTSInfo[loc].Flags |= AADrive;
                    LTSInfo[loc].Flags |= AACompare;
                    if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_DSPSEND)		// test case logic
                        LTSInfo[loc].Flags |= AADSPIn;
                    else if (it3 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_REGSEND)
                        LTSInfo[loc].Flags |= AAREGIn;
                    if (drive_cell == UTLBaseWrapper::InvalidID)
                        drive_cell = *it1;
                    if (compare_cell == UTLBaseWrapper::InvalidID)
                        compare_cell = *it1;
                    break;
                default: 
                    break;
            }
            if (ccell.GetGCell().IsScanCell()) {
                if (it3 -> second.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_INPUT)
                    LTSInfo[loc].Flags |= AAScanIn;
                else if (it3 -> second.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_OUTPUT)
                    LTSInfo[loc].Flags |= AAScanOut;
            }
        }
        if (status == false)
            return status;			// Don't proceed if we already have errors
		// Transfer the expressions to the marker locations as per TranslationTable
        int dr_pick = -1, cp_pick = -1;

	// Drive waveform resolve
        if ((WFIn.DrWaveformLU >= 0) && (drive_cell != UTLBaseWrapper::InvalidID)) {
			// Find first waveform with LS choice and the least number of edges (minimizes retrigger issues)
            const UTL_UniqueWaveform &dr_unique = dr_table[WFIn.DrWaveformLU];
            int num_unique = dr_unique.GetNumWaveforms();
            int pick = -1, nedges = 1000;
            for (int wfn = 0; wfn < num_unique; wfn++) {
                const WaveformData &wf = static_cast<const XS::WaveformData &>(dr_unique[wfn]);
                if (wf.GetLSModes() & LSBitUsed) {
                    if (dr_pick < 0) {
                        dr_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                    else if (wf.NumEvents() < nedges) {
                        dr_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                }
            }
            if (dr_pick < 0) { throw std::runtime_error("Internal issue 3 in XS::DIGHDAGInfo::Build"); return false; }	// internal error - should not happen
            const WaveformData &wf = static_cast<const XS::WaveformData &>(dr_unique[dr_pick]);
            std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
            UTLCCellSupport ccell(drive_cell);
            ccell.GetWaveformInfo(UTL_DriveWFType, events);
		// At present, there is a 1 to 1 relationship between the TranslationTable and user waveform due
 		// to the minimum number of edge rule above. This can change in the future to which this algorithm
		// will have to made much more intelligent.

            if ((nedges > num_dr_edges) && (FilterIO(num_dr_edges, events) == false)) {
                char buff[1024];
                PinM PMPin = UTL_GetPinMFromPgid(pin);
                sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s: Unable to compress drive edges down to %d edges.",
                        (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName(), num_dr_edges);
                wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                status = false;
            }

		// Build up the WFIn data structure
	    WFIn.MergedExprs.resize(events.size(), UTL_VOID);
	    WFIn.Events.resize(events.size(), UTL_FIRST_STATE);
	    WFIn.EdgeTypes.resize(events.size(), MSD_ET_Unknown);
            WFIn.CpStart = events.size();
            for (ii = 0; ii < events.size(); ii++) {
                WFIn.Events[ii] = events[ii].first;
                WFIn.MergedExprs[ii] = events[ii].second;
                WFIn.EdgeTypes[ii] = wf.GetEdgeType(ii);
            }
        }

	// Compare waveform resolve
        if ((WFIn.CpWaveformLU >= 0) && (compare_cell != UTLBaseWrapper::InvalidID)) {

			// Find first waveform with LS choice and the least number of edges (minimizes retrigger issues)
            const UTL_UniqueWaveform &cp_unique = cp_table[WFIn.CpWaveformLU];
            int num_unique = cp_unique.GetNumWaveforms();
            int pick = -1, nedges = 1000;
            for (int wfn = 0; wfn < num_unique; wfn++) {
                const WaveformData &wf = static_cast<const XS::WaveformData &>(cp_unique[wfn]);
                if (wf.GetLSModes() & LSBitUsed) {
                    if (cp_pick < 0) {
                        cp_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                    else if (wf.NumEvents() < nedges) {
                        cp_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                }
            }
            if (cp_pick < 0) { throw std::runtime_error("Internal issue 4 in XS::DIGHDAGInfo::Build"); return false; }	// internal error - should not happen
            const WaveformData &wf = static_cast<const XS::WaveformData &>(cp_unique[cp_pick]);
            std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
            UTLCCellSupport ccell(compare_cell);
            ccell.GetWaveformInfo(UTL_CompareWFType, events);
		// At present, there is a 1 to 1 relationship between the TranslationTable and user waveform due
 		// to the minimum number of edge rule above. This can change in the future to which this algorithm
		// will have to made much more intelligent.

		// Build up the WFIn data structure
	    WFIn.MergedExprs.resize(WFIn.CpStart + events.size(), UTL_VOID);
	    WFIn.Events.resize(WFIn.CpStart + events.size(), UTL_FIRST_STATE);
	    WFIn.EdgeTypes.resize(WFIn.CpStart + events.size(), MSD_ET_Unknown);
            for (ii = 0; ii < events.size(); ii++) {
                WFIn.Events[WFIn.CpStart + ii] = events[ii].first;
                WFIn.MergedExprs[WFIn.CpStart + ii] = events[ii].second;
                WFIn.EdgeTypes[WFIn.CpStart + ii] = wf.GetEdgeType(ii);
            }
        }
	// Resolve and submit the pin output data
        int wfcompid = wfcompiler.GetWFCompilerId();
        for (ii = 0; ii < LTSInfo.size(); ii++) {
            int zz, dr_edge = tgD1, cp_edge = tgR1;
            LTSInfo[ii].InLoc.resize(NMarkers, -1);
            LTSInfo[ii].Regs.resize(NMarkers, FIRST_REG);
            LTSInfo[ii].Events.resize(NMarkers, UTL_FIRST_STATE);
            int user_data = LTSInfo[ii].Waveset.GetData();
            int usage_flags = ~valid_markers & (HD_AllDrive | HD_AllComp);
		// Process Drive edges
            if (LTSInfo[ii].Flags & AADrive) {		// Drive is not qualified by Alias
                bool dr_on = need_io ? (WFIn.DrWaveformLU >= 0) ? UTL_IsDriverON(WFIn.Events[0]) : true : true;
                for (zz = 1; zz < WFIn.CpStart; zz++) {
                    if (WFIn.Events[zz] > UTL_FIRST_STATE) {
                        LTSInfo[ii].Events[dr_edge] = GetDriveEvent(WFIn.Events[zz], dr_on, user_data);
                        if (LTSInfo[ii].Events[dr_edge] > UTL_FIRST_STATE) {
                            LTSInfo[ii].InLoc[dr_edge] = zz;
                            LTSInfo[ii].MarkerMask |= (1 << dr_edge);
                            LTSInfo[ii].Regs[dr_edge] = GetDriveReg(LTSInfo[ii].Events[dr_edge], dr_edge);
                            usage_flags |= (1 << dr_edge);
                            dr_edge++;
                        }
                    }
                }
            }
		// Process Compare edges
            if (LTSInfo[ii].Flags & AACompare) {		// Compare has I/O and Compare edges qualified by Mask
		// Search for compare windows since they have to align on tgR1/tgR3 for open, tgR2/tgR4 for close
                if (user_data >= 0) {		// Filter out Mask
                    for (zz = WFIn.CpStart + 1; zz < WFIn.Events.size(); zz++) {
                        if (UTL_IsWindowEvent(WFIn.Events[zz])) {
                            if (UTL_HasCompare(WFIn.Events[zz])) {		// indicates open window
                                int mk = (usage_flags & (1 << tgR1)) ? tgR3 : tgR1;
                                LTSInfo[ii].Events[mk] = GetCompareEvent(WFIn.Events[zz], user_data);
                                if (LTSInfo[ii].Events[mk] > UTL_FIRST_STATE) {
                                    usage_flags |= (1 << mk);
                                    LTSInfo[ii].InLoc[mk] = zz;
                                    LTSInfo[ii].MarkerMask |= (1 << mk);
                                    LTSInfo[ii].Regs[mk] = GetCompareReg(LTSInfo[ii].Events[mk], mk);
                                }
                            }
                            else {						// indicates close window
                                int mk = (usage_flags & (1 << tgR2)) ? tgR4  : tgR2;
                                LTSInfo[ii].Events[mk] = GetCompareEvent(WFIn.Events[zz], user_data);
                                if (LTSInfo[ii].Events[mk] > UTL_FIRST_STATE) {
                                    usage_flags |= (1 << mk);
                                    LTSInfo[ii].InLoc[mk] = zz;
                                    LTSInfo[ii].MarkerMask |= (1 << mk);
                                    LTSInfo[ii].Regs[mk] = GetCompareReg(LTSInfo[ii].Events[mk], mk);
                                }
                            }
                        }
                    }
                }
		// Go back and get anything else
                bool dr_on = need_io ? UTL_IsDriverOFF(WFIn.Events[WFIn.CpStart]) : false;
                for (zz = WFIn.CpStart + 1; zz < WFIn.Events.size(); zz++) {
                    if (WFIn.Events[zz] > UTL_FIRST_STATE) {
                        if (UTL_HasCompare(WFIn.Events[zz]) && (UTL_IsWindowEvent(WFIn.Events[zz]) == false)) {
                            if (user_data >= 0) {		// Filter out Mask
                                cp_edge = -1;
                                for (int mk = tgR1; mk <= tgR2; mk++) {
                                    if ((usage_flags & (1 << mk)) == 0) {
                                        cp_edge = mk;
                                        break;
                                    }
                                }
                                if ((cp_edge >= tgR1) && (cp_edge <= tgR2)) {
                                    LTSInfo[ii].Events[cp_edge] = GetCompareEvent(WFIn.Events[zz], user_data);
                                    if (LTSInfo[ii].Events[cp_edge] > UTL_FIRST_STATE) {
                                        usage_flags |= (1 << cp_edge);
                                        LTSInfo[ii].InLoc[cp_edge] = zz;
                                        LTSInfo[ii].MarkerMask |= (1 << cp_edge);
                                        LTSInfo[ii].Regs[cp_edge] = GetCompareReg(LTSInfo[ii].Events[cp_edge], cp_edge);
                                        usage_flags |= (1 << cp_edge);
                                    }
                                }
                            }
                        }
                        else if (UTL_HasIO(WFIn.Events[zz])) {
                            UTL_StateType io_event = GetDriveEvent(WFIn.Events[zz], dr_on, user_data);
                            if (io_event > UTL_FIRST_STATE) {
                                if (dr_edge >= num_dr_edges) {			// too many drive edges used
                                    char buff[1024];
                                    sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s: Too many drive/IO edges used between Drive and Compare streams (happens with BOTH direction).", 
                                        (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), WFRowName);
                                    wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                    status = false;
                                }
                                else {
                                    LTSInfo[ii].Events[dr_edge] = io_event;
                                    LTSInfo[ii].InLoc[dr_edge] = zz;
                                    LTSInfo[ii].MarkerMask |= (1 << dr_edge);
                                    LTSInfo[ii].Regs[dr_edge] = GetDriveReg(LTSInfo[ii].Events[dr_edge], dr_edge);
                                    dr_edge++;
                                }
                            }
                        }
                    }
                }
            }
		// Balance the timing based on current context

		// Submit to Resource Allocator
            XSWavesetInfo info;
            info.Waveset = LTSInfo[ii].Waveset;
            info.Flags = LTSInfo[ii].Flags;
            for (it1 = LTSInfo[ii].CCells.begin(); it1 != LTSInfo[ii].CCells.end(); ++it1)
                info.GCells.insert(UTLCCellSupport(*it1).GetGCell().GetID());
            RAS -> SubmitPinInfo(WFCT_DIGHD, pin, wfcompid, info);
        }
        if (status) {
            WFIn.LocalExprIds.resize(WFIn.MergedExprs.size(), -1);
            for (ii = 0; ii < WFIn.LocalExprIds.size(); ii++)
                if (WFIn.MergedExprs[ii].Valid())
                    WFIn.LocalExprIds[ii] = wfcomp.AllocateLocalExpression(WFIn.MergedExprs[ii]);
        }
        return status;
    }
    return false;
}

static const int XS_HDNumWavesets = 128;

// Process the PinMCL information
void DIGHDAGInfo::
ProcessPinMCL(int handle, int hwtype, intptr_t &driver_id, const UTL::Expression &pin_ee, int &flags, unsigned int segment_id, std::vector<std::vector<std::vector<bool> > > &done)
{
   if (Parent.IsPeriodDash())
       return;
    WFCompilerSlice &wfcompslice = Parent.GetParent();
    WFCompiler &wfcompiler = wfcompslice.GetParent();
    UTLWFCompilerSupport wfcomp = wfcompiler.GetGenericCompiler();
    if (wfcomp.Valid()) {
        int pin = Parent.GetPin();
	// Program pins into DIG (VLSI) mode as needed
        Expression t0_expr = Parent.GetParent().GetParent().GetT0Expr();
        if ((flags & DIGHD) == 0) {                     // this is needed once per every pin group per PinConfig
            wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, TGMODE, pin_ee, t0_expr, EVr_TGMODE_VLSI_MODE2 | TSF_PatGen2_8CM, segment_id);
            Vx6_Attr &LSAttr = Parent.GetParent().GetParent().GetLSAttr(Parent.GetPin());
            wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, SETUP, pin_ee, t0_expr, LSAttr.GetSetupAttr() | TSF_PatGen2_8CM, segment_id);
            flags |= DIGHD;
        }
        for (int ii = 0; ii < LTSInfo.size(); ii++) {
            int lts = LTSInfo[ii].LTS;
            if ((lts >= 0) && (lts < XS_HDNumWavesets))  {
                if (done[WFCT_DIGHD][lts][NMarkers] == false) {
                    wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, FATGEV_NOA, pin_ee, t0_expr, lts | EVr_TIMESET_RANGE_NON_EMR_BIT | TSF_PatGen2_8CM, segment_id);
                    done[WFCT_DIGHD][lts][NMarkers] = true;
                }
                for (int mk = 0; mk < LTSInfo[ii].Events.size(); mk++) {
                    if (LTSInfo[ii].Events[mk] > UTL_FIRST_STATE) {
                        int loc = LTSInfo[ii].InLoc[mk];
                        if ((loc >= 0) && (loc < WFIn.MergedExprs.size()) && WFIn.MergedExprs[loc].Valid() && (done[WFCT_DIGHD][lts][mk] == false)) {
                            int expr_id = Parent.GetParent().GetCompressedTiming(Parent.GetPin(), WFCT_DIGHD, mk, lts);
                            if ((expr_id < 0) && (loc < WFIn.LocalExprIds.size()))
                                expr_id = WFIn.LocalExprIds[loc];
                            if (expr_id >= 0) {
                                Expression ee = wfcomp.GetLocalExpression(expr_id);
                                wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driver_id, LTSInfo[ii].Regs[mk], pin_ee, ee, lts | EVr_TIMESET_RANGE_NON_EMR_BIT | TSF_PatGen2_8CM, segment_id);
                                done[WFCT_DIGHD][lts][mk] = true;
                            }
                        }
                    }
                }
            }
        }
    }
}

// Resource Allocator has done its job, tell all the alias groups to update accordingly.
void DIGHDAGInfo::
FinishResolve()
{
    WFCompilerSlice &wfcompslice = Parent.GetParent();
    WFCompiler &wfcompiler = wfcompslice.GetParent();
    UTLWFCompilerSupport wfcomp = wfcompiler.GetGenericCompiler();
    ResAllocatorSlice *RAS = wfcompslice.GetResourceAllocator();
    if (wfcomp.Valid() && (RAS != NULL)) {
        int wfcompid = wfcompiler.GetWFCompilerId();
        int pin = Parent.GetPin();
	// Bring LTSA assignment back from ResourceAllocator
       for (int ws = 0; ws < LTSInfo.size(); ws++)
           LTSInfo[ws].LTS = RAS -> GetLTSA(WFCT_DIGHD, pin, wfcompid, LTSInfo[ws].Waveset);
    }
}

// Reset the class to initial state for incremental update 
void DIGHDAGInfo::
Zap()
{
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    LSBits = 0;
    LSBitUsed = 0;
    WFIn.DrWaveformLU = -1;
    WFIn.CpWaveformLU = -1;
    WFIn.CpStart = 0;
    if (wfcomp.Valid()) {
        for (int ii = 0; ii < WFIn.LocalExprIds.size(); ii++)
            if (WFIn.LocalExprIds[ii] >= 0)
                wfcomp.DeleteLocalExpression(WFIn.LocalExprIds[ii]);
    }
    WFIn.LocalExprIds.clear();
    WFIn.MergedExprs.clear();
    ResAllocatorSlice *RAS = Parent.GetParent().GetResourceAllocator();
    if (RAS != NULL) {
        int wfcompid = Parent.GetParent().GetParent().GetWFCompilerId();
        int pin = Parent.GetPin();
        for (int ii = 0; ii < LTSInfo.size(); ii++)
            if (LTSInfo[ii].Waveset.Valid())
                RAS -> UnsubmitPinInfo(WFCT_DIGHD, pin, wfcompid, LTSInfo[ii].Waveset);
    }
    LTSInfo.clear();
    LTSInfo.clear();
}

bool DIGHDAGInfo::
IsMasterGroup(int lts) const
{
    std::set<int> ags = Parent.GetParent().GetCompressAliasGroups(Parent.GetPin(), WFCT_DIGHD, lts);
    if (ags.empty())
        return true;
    const AliasGroup *first_group = Parent.GetParent().GetGroup(Parent.GetPin(), *(ags.begin()));
    if ((first_group == NULL) || (first_group != &Parent))
        return false;                   // only the first group is the master
    return true;
}

// Print CompileInfo pin information
void DIGHDAGInfo::
PrintPinInfo(int lts, int indent, int &flags) const
{
   if (Parent.IsPeriodDash())
       return;
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    WFTAliasGroupId wagid(Parent.GetWFTAliasGroupId());
    UTLWFTNameSupport wftname(wagid.GetWFTNameId());
    ResAllocatorSlice *RAS = Parent.GetParent().GetResourceAllocator();
    int ii, mk;
    if (wfcomp.Valid() && wftname.Valid() && (RAS != NULL)) {
        LSModes lsmode = xs_GetLSMode(LSBitUsed);
        for (ii = 0; ii < LTSInfo.size(); ii++) {
            if ((LTSInfo[ii].LTS == lts) && IsMasterGroup(lts)) {
                if ((flags & DIGHD) == 0) {                 // show the header for HW
                    fprintf(stdout, "\n%sDIG 32 (DIG hardware mode, 32 pin configuration): %s\n", GetIndent(indent), (lsmode == LS_Pat2) ? "D2R2 (2 drive markers, 2 response markers)" : 
                        (lsmode == LS_Pat3) ? "D3R1 (3 drive markers, 1 response marker)" : "D4R0 (4 drive markers, 0 response markers)");
                    fprintf(stdout, "%sLTS ", GetIndent(indent));
                    for (mk = 0; mk < NMarkers; mk++) {
                        if (ValidMarker(lsmode, mk)) {
                            if (mk < tgR1)
                                fprintf(stdout, "%s Event   %s Value   ", GetMarkerUserName(mk), GetMarkerUserName(mk));
                            else
                                fprintf(stdout, "%s Event         %s Value   ", GetMarkerUserName(mk), GetMarkerUserName(mk));
                        }
                    }
                    fprintf(stdout, "\n");
                    fprintf(stdout, "%s---", GetIndent(indent));
                    for (mk = 0; mk < NMarkers; mk++) {
                        if (ValidMarker(lsmode, mk)) {
                            if (mk < tgR1)
                                fprintf(stdout, "|---------------------");
                            else
                                fprintf(stdout, "|---------------------------");
                        }
                    }
                    fprintf(stdout, "\n");
                    flags |= DIGHD;
                }
                fprintf(stdout, "%s%-3d", GetIndent(indent), lts);
                for (mk = 0; mk < LTSInfo[ii].Events.size(); mk++) {
                    if (ValidMarker(lsmode, mk)) {
                        int loc = (LTSInfo[ii].Events[mk] > UTL_FIRST_STATE) ? LTSInfo[ii].InLoc[mk] : -1;
                        if (mk < tgR1) {
                            if ((loc >= 0) && (loc < WFIn.MergedExprs.size()) && WFIn.MergedExprs[loc].Valid())
                                fprintf(stdout, " %-10s %-10s", xs_GetStateName(LTSInfo[ii].Events[mk]), (const char *)WFIn.MergedExprs[loc].GetDisplayString());
                            else
                                fprintf(stdout, " %10s %10s", "  ", "  ");
                        }
                        else {
                            if ((loc >= 0) && (loc < WFIn.MergedExprs.size()) && WFIn.MergedExprs[loc].Valid())
                                fprintf(stdout, " %-16s %-10s", xs_GetStateName(LTSInfo[ii].Events[mk]), (const char *)WFIn.MergedExprs[loc].GetDisplayString());
                            else
                                fprintf(stdout, " %16s %10s", "  ", "  ");
                        }
                    }
                }
                fprintf(stdout, "\n");
                return;
            }
        }
    }
}

// Get the LTS Address for specified CCell
int DIGHDAGInfo::
GetLTSA(unsigned int alias_map_id, unsigned int cellid, int &marker_mask) const
{
    if (Parent.IsPeriodDash())
        return -1;
    for (int ii = 0; ii < LTSInfo.size(); ii++) {
        if (LTSInfo[ii].CCells.find(cellid) != LTSInfo[ii].CCells.end()) {
            marker_mask = LTSInfo[ii].MarkerMask;
            return LTSInfo[ii].LTS;
        }
    }
    marker_mask = 0;
    return -1;
}

// Get timing values: indexed by lts, then marker with period value at NoMarker position
bool DIGHDAGInfo::
GetTiming(std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const
{
    if (Parent.IsPeriodDash())
        return false;
    WFTAliasGroupId wagid(Parent.GetWFTAliasGroupId());
    UTLWFTNameSupport wftname(wagid.GetWFTNameId());
    ResAllocatorSlice *RAS = Parent.GetParent().GetResourceAllocator();
    if (wftname.Valid() && (RAS != NULL)) {
        int pltsa = RAS -> GetPeriodLTSA(wftname);
        if (pltsa >= 0) {
            double per = Parent.GetParent().GetPeriod(wftname.GetID(), 0);
            int ii, max_lts = -1;
            for (ii = 0; ii < LTSInfo.size(); ii++)
                if (LTSInfo[ii].LTS > max_lts)
                    max_lts = LTSInfo[ii].LTS;
            if (max_lts >= 0) {
                if (max_lts >= timing.size())
                    timing.resize(max_lts+1);
                for (ii = 0; ii < LTSInfo.size(); ii++) {
                    int lts = LTSInfo[ii].LTS;
                    if ((lts >= 0) && (timing[lts].empty())) {		// Because of compression, another AliasGroup could have already programmed this
                        timing[lts].resize(NMarkers+1, std::pair<UTL_StateType, UTL::FloatM>(UTL_FIRST_STATE, UTL_VOID));	// One extra for period
                        timing[lts][NMarkers].second = per;
                        for (int mk = 0; mk < LTSInfo[ii].Events.size(); mk++) {
                            if (LTSInfo[ii].Events[mk] > UTL_FIRST_STATE) {
                                timing[lts][mk].first = LTSInfo[ii].Events[mk];
                                int loc = LTSInfo[ii].InLoc[mk];
                                if ((loc >= 0) && (loc < WFIn.MergedExprs.size()) && WFIn.MergedExprs[loc].Valid())
                                    timing[lts][mk].second = WFIn.MergedExprs[loc].GetFloatValue();
                            }
                        }
                    }
                }
                return true;
            }
        }
    }
    return false;
}

int DIGHDAGInfo::
GetLocalExprId(int lts, int mk) const
{
    for (int ii = 0; ii < LTSInfo.size(); ii++) {
        if (LTSInfo[ii].LTS == lts) {
            int loc = LTSInfo[ii].InLoc[mk];
            if ((loc >= 0) && (loc < WFIn.MergedExprs.size()) && WFIn.MergedExprs[loc].Valid())
                return WFIn.LocalExprIds[loc];
        }
    }
    return -1;
}

std::string DIGHDAGInfo::
FormatCompressVarianceError(int lts, int mk, double val) const
{
    std::string ret;
    for (int ii = 0; ii < LTSInfo.size(); ii++) {
        if (LTSInfo[ii].LTS == lts) {
            int loc = LTSInfo[ii].InLoc[mk];
            if ((loc >= 0) && (loc < WFIn.MergedExprs.size()) && WFIn.MergedExprs[loc].Valid()) {
                UTLCCellSupport ccell(*(LTSInfo[ii].CCells.begin()));
                if (ccell.Valid()) {
                    char buff[4096];
                    sprintf(buff, "\n    WFCell %s %s value %f%s", (const char *)ccell.GetWFCellName(), GetUserEdgeName(WFIn.EdgeTypes[loc]), (val > 1e-6) ? val * 1e6 : val * 1e9, (val >= 1e-6) ? "us" : "ns");
                    ret = buff;
                }
            }
        }
    }
    return ret;
}

void DIGHDAGInfo::
DebugDump(FILE *file, int indent) const
{
   if (Parent.IsPeriodDash())
       return;
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    if (LSBitUsed > 0) {
        std::string aliases;
        fprintf(file, "%sLSUsed %s, DIG HD content:\n", GetIndent(indent), xs_GetLSBitName(LSBitUsed, true));
        fprintf(file, "%sDrLU %4d, CpLU %4d, CpSt %d\n", GetIndent(indent+1), WFIn.DrWaveformLU, WFIn.CpWaveformLU, WFIn.CpStart);
        for (int ii = 0; ii < LTSInfo.size(); ii++) {
            xs_GenAliasStr(aliases, LTSInfo[ii].CCells);
            fprintf(file, "%sAlias %-15s, LTS %2d, Flags 0x%04X, Data %4d, Dir %d, WFTAg %d\n", GetIndent(indent+2), aliases.c_str(), LTSInfo[ii].LTS, LTSInfo[ii].Flags,
                LTSInfo[ii].Waveset.GetData(), LTSInfo[ii].Waveset.GetDirection(), LTSInfo[ii].Waveset.GetWFTAliasGroupId());
            for (int mk = 0; mk < LTSInfo[ii].Events.size(); mk++) {
                if (LTSInfo[ii].Events[mk] > UTL_FIRST_STATE) {
                    int loc = LTSInfo[ii].InLoc[mk];
                    fprintf(file, "%s%4s: Event %18s, Reg = %15s, User Expr = %s\n", GetIndent(indent+3), GetMarkerName(mk),  UTL_StateName(LTSInfo[ii].Events[mk]), 
                        ev_reg_name_to_name(reg_names(LTSInfo[ii].Regs[mk])), ((loc >= 0) && (loc < WFIn.MergedExprs.size())) ? (const char *)WFIn.MergedExprs[loc].GetDisplayString() : "");
                }
            }
        }
    }
}

void DIGHDAGInfo::
DeepCopyLocalExprs(std::vector<int> &exprs, const std::vector<int> &ot_exprs)
{
    UTLWFCompilerSupport wfcomp = Parent.GetGenericCompiler();
    if (wfcomp.Valid() && (ot_exprs.size() > 0)) {
        exprs.resize(ot_exprs.size(), -1);
        for (int ii = 0; ii < ot_exprs.size(); ii++) {
            if (ot_exprs[ii] >= 0) {
                UTL::Expression ee = wfcomp.GetLocalExpression(ot_exprs[ii]);
                if (ee.Valid()) {
                    UTL::StringS str = ee.GetInputString();
                    if (str.Length() > 0) {
                        exprs[ii] = wfcomp.AllocateLocalExpression();
                        wfcomp.ChangeLocalExpression(exprs[ii], (const char *)str);
                    }
                }
            }
        }
    }
}

// ***************************************************************************** 

DIGHDAGInfo::InData::
InData() : DrWaveformLU(-1), CpWaveformLU(-1), CpStart(0), MergedExprs(), LocalExprIds(), EdgeTypes()
{
}

DIGHDAGInfo::OutData::
OutData() : Waveset(), CCells(), LTS(-1), Flags(0), MarkerMask(0), InLoc(), Regs(), Events()
{
}

DIGHDAGInfo::OutData::
OutData(const OutData &ot) : Waveset(ot.Waveset), CCells(ot.CCells), LTS(ot.LTS), Flags(ot.Flags), MarkerMask(ot.MarkerMask), InLoc(ot.InLoc), Regs(ot.Regs), Events(ot.Events)
{
}

DIGHDAGInfo::OutData &DIGHDAGInfo::OutData::
operator =(const OutData &ot)
{
    Waveset = ot.Waveset;
    CCells = ot.CCells;
    LTS = ot.LTS;
    Flags = ot.Flags;
    MarkerMask = ot.MarkerMask;
    InLoc = ot.InLoc;
    Regs = ot.Regs;
    Events = ot.Events;
    return *this;
}


// ***************************************************************************** 

DIGHWPMInfo::
DIGHWPMInfo(PinModeRow &parent) : Parent(parent)
{
}

DIGHWPMInfo::
~DIGHWPMInfo()
{
}


// Resolve the register settings
bool DIGHWPMInfo::
Resolve()
{
    bool status = true;
    WFCompiler &wfcompiler = Parent.GetWFCompiler();
    utl_IPinML ipins = UTL_GetInternalPinML(Parent.Pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    int num_pgids = wfcompiler.GetNumPgids();
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End (); ++pIter) {
        int pin = (*pIter).GetPgid();
        if ((pin >= 0) && (pin < num_pgids)) {
            Vx6_Attr &LSAttr = wfcompiler.GetLSAttr(pin);
            Parent.ResolveBaselineLS(DIGHW, LSAttr);	// Initialize common section, may be initialized by peers
        }
    }
    return status;
}

// Return a XS specific signature of the PinMode usage
int DIGHWPMInfo::
GetPinModeSignature() const
{
    return 0;
}


void DIGHWPMInfo::
DebugDump(FILE *file, int indent) const
{
}

// ***************************************************************************** 

DIGHDPMInfo::
DIGHDPMInfo(PinModeRow &parent) : Parent(parent)
{
}

DIGHDPMInfo::
~DIGHDPMInfo()
{
}


// Resolve the register settings
bool DIGHDPMInfo::
Resolve()
{
    bool status = true;
    WFCompiler &wfcompiler = Parent.GetWFCompiler();
    utl_IPinML ipins = UTL_GetInternalPinML(Parent.Pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    int num_pgids = wfcompiler.GetNumPgids();
    for (utl_IPinMLIter pIter = ipins.Begin(NO_SITES); !pIter.End (); ++pIter) {
        int pin = (*pIter).GetPgid();
        if ((pin >= 0) && (pin < num_pgids)) {
            Vx6_Attr &LSAttr = wfcompiler.GetLSAttr(pin);
            Parent.ResolveBaselineLS(DIGHD, LSAttr);	// Initialize common section, may be initialized by peers
        }
    }
    return status;
}

// Return a XS specific signature of the PinMode usage
int DIGHDPMInfo::
GetPinModeSignature() const
{
    return 0;
}


void DIGHDPMInfo::
DebugDump(FILE *file, int indent) const
{
}

