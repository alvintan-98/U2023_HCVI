// *****************************************************************************
// DMD_WFCompiler.cpp
// *****************************************************************************
#include "DMD_ResourceAllocator.h"
#include "DMD_WFCompiler.h"
#include "dev/UTLDigitalSupport.h"
#include "CInstrumentManager.h"
#include "UTLDMDHelpers.h"
#include <sstream>
#include <set>
#include <Profiler/Region_Timer.hxx>
#include "dev/UTL_ModelSupport.h" // For UTLRuntimeSupport

using namespace std;

#define FLOAT_VALID_MASK          0x0000FFF8 // Normal data usage - 0..7
#define FLOAT_VALID_D_EVENT_MASK  0x00000101
#define FLOAT_VALID_D2_EVENT_MASK 0x00000202
#define FLOAT_D_EVENT             0x00000100
#define VALID_D_EVENT             0x00000101
#define FLOAT_D2_EVENT            0x00000200
#define VALID_D2_EVENT            0x00000202

// instrument type
csc::teInstrumentType const DMD_TYPE(csc::keInstrumentType_DPin96);

// Timing Validate
static const FloatM DMD_MAXIMUM_PERIOD_VALUE = 125.0e-6; // 327.6us (Hardware Limit) 125.0us (Soft Limit)
static const FloatM DMD_MINIMUM_PERIOD_VALUE = 10.0e-9; // 10ns
static const double DMD_MINIMUM_DRIVE_PULSE_WIDTH = 1.25e-9; // 1.25ns
static const double DMD_MINIMUM_COMPARE_PULSE_WIDTH = 0.0; // 0ns
static const double DMD_MINIMUM_RETRIGGER_DELAY = 5.0e-9; // 5ns
static const double DMD_MINIMUM_COMPARE_WINDOW_WIDTH = 6.0e-9; // 6ns
static const double DMD_MINIMUM_IO_TO_DRIVE_PULSE_WIDTH = 1.5e-9; // 1.5ns
static const double DMD_MINIMUM_DRIVE_TO_IO_PULSE_WIDTH = 5.0e-9; // 5.0ns
static const double DMDX_MINIMUM_DRIVE_TO_IO_PULSE_WIDTH = 3.0e-9; // 3.0ns
static const double DMD_HALF_LSB = (5.0e-9 / 131072.0);
static double MinDriveToIOPulseWidth = DMD_MINIMUM_DRIVE_TO_IO_PULSE_WIDTH; // default to DMD, for DMDX will be different
// string constants
static const char DMD_EVENT_DRIVE_ON[]              = "DriveOn"; // DriveOn
static const char DMD_EVENT_DRIVE_HIGH[]            = "DriveHigh"; // DriveHigh
static const char DMD_EVENT_DRIVE_HIGH_PRE_Z[]      = "DriveHigh"; // DriveHighPreZ
static const char DMD_EVENT_DRIVE_LOW[]             = "DriveLow"; // DriveLow
static const char DMD_EVENT_DRIVE_LOW_PRE_Z[]       = "DriveLow"; // DriveLowPreZ
static const char DMD_EVENT_DRIVE_DATA[]            = "DriveData"; // DriveData
static const char DMD_EVENT_DRIVE_DATA2[]           = "DriveData2"; // DriveData2
static const char DMD_EVENT_DRIVE_DATA3[]           = "DriveData3"; // DriveData3
static const char DMD_EVENT_DRIVE_DATANOT[]         = "DriveDataNot"; // DriveDataNot
static const char DMD_EVENT_DRIVE_DATANOT2[]        = "DriveDataNot2"; // DriveDataNot2
static const char DMD_EVENT_DRIVE_DATANOT3[]        = "DriveDataNot3"; // DriveDataNot3
static const char DMD_EVENT_DRIVE_OFF[]             = "DriveOff"; // DriveOff
static const char DMD_EVENT_DRIVE_LVN_ONOFF[]       = "DriveIO"; // On/Off controlled by LVM_N bit
static const char DMD_EVENT_COMPARE_HIGH[]          = "CompareHigh"; // CompareOff
static const char DMD_EVENT_COMPARE_LOW[]           = "CompareLow"; // CompareOff
static const char DMD_EVENT_COMPARE_DATA[]          = "CompareData"; // CompareData
static const char DMD_EVENT_DRIVE_D_OFF_LVM_M[]     = "DriveData"; // DriveData/DriveOff controlled by LVM_M bit
static const char DMD_EVENT_DRIVE_DNOT_OFF_LVM_M[]  = "DriveDataNot"; // DriveData/DriveOff controlled by LVM_M bit
static const char DMD_EVENT_COMPARE_DATA2[]         = "CompareData2"; // CompareData2
static const char DMD_EVENT_COMPARE_FLOAT[]         = "CompareFloat"; // CompareFloat
static const char DMD_EVENT_COMPARE_VALID[]         = "CompareValid"; // CompareValid
static const char DMD_EVENT_COMPARE_DATANOT[]       = "CompareDataNot"; // CompareDataNot
static const char DMD_EVENT_COMPARE_DATANOT2[]      = "CompareDataNot2"; // CompareDataNot2
static const char DMD_EVENT_COMPARE_OPENWINDOW_H[]  = "OpenWindowHigh"; // OpenWindowHigh
static const char DMD_EVENT_COMPARE_OPENWINDOW_L[]  = "OpenWindowLow"; // OpenWindowLow
static const char DMD_EVENT_COMPARE_OPENWINDOW_D[]  = "OpenWindowData"; // OpenWindowData
static const char DMD_EVENT_COMPARE_OPENWINDOW_D2[] = "OpenWindowData2"; // OpenWindowData2
static const char DMD_EVENT_COMPARE_OPENWINDOW_F[]  = "OpenWindowFloat"; // OpenWindowFloat
static const char DMD_EVENT_COMPARE_OPENWINDOW_V[]  = "OpenWindowValid"; // OpenWindowValid
static const char DMD_EVENT_COMPARE_FV_DATA[]       = "CompareData"; // CompareDataFloatValid
static const char DMD_EVENT_COMPARE_FV_DATA2[]      = "CompareData2"; // CompareData2FloatValid
static const char DMD_EVENT_NO_ACTION[]             = "NoAction"; // NoAction
static const string DMD_OMNI_TG_0 = "TG1"; // TG1
static const string DMD_OMNI_TG_1 = "TG2"; // TG2
static const string DMD_OMNI_TG_2 = "TG3"; // TG3
static const string DMD_OMNI_TG_3 = "TG4"; // TG4

#define UTL_DMD_WFCOMPILER_HANDLE_EXCEPTIONS(site, ret_val)             \
    catch (CSCFatalException &e) {                                      \
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), (site), UTL_VOID, __FILE__, __LINE__); \
        return (ret_val);                                               \
    }                                                                   \
    catch (CSCErrorException &e) {                                      \
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(),(site), UTL_VOID, __FILE__, __LINE__); \
        return (ret_val);                                               \
    }                                                                   \
    catch (CSCException &e) {                                           \
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), (site), UTL_VOID, __FILE__, __LINE__); \
        return (ret_val);                                               \
    }                                                                   \
    catch (std::exception &e) {                                         \
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), (site), UTL_VOID, __FILE__, __LINE__); \
        return (ret_val);                                               \
    }

static utl_HWAttr &GetDigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32));
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64));
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

static bool isValidPinModeMux(unsigned int mode) {
  // none
    return (mode == UTL::PMMUX_NONE) ? true : false;
}

static bool isValidPinModeDiff(unsigned int mode) {
  // none
    return (mode == UTL::PMDIF_NONE) ? true : false;
}

static bool isValidPinModeLoad(unsigned int mode) {
  // off/vtt/pullup/pulldown
  return (mode == UTL::PMLD_OFF) ? true : (mode == UTL::PMLD_VTT) ? true : (mode == UTL::PMLD_RLOAD) ? true : false;
}

static bool isValidPinModeDrive(unsigned int mode) {
  // norm/low/high/off
  return (mode == UTL::PMDRV_PATTERN) ? true : (mode == UTL::PMDRV_LOW) ? true :  (mode == UTL::PMDRV_HIGH) ? true : (mode == UTL::PMDRV_OFF) ? true : (mode == UTL::PMDRV_ON) ? true : false;
}

static bool isValidPinModeCompare(unsigned int mode) {
  // norm/mask
  return (mode == UTL::PMCMP_PATTERN) ? true : (mode == UTL::PMCMP_MASK) ? true : false;
}

static bool isValidPinModeClock(unsigned int mode) {
    // none
    return (mode == UTL::PMCLK_T0) ? true : false;
}


static DMD_WFCellType GetCellDirection(UTLCCellSupport::UCellAliasDirEnum dir) {
    DMD_WFCellType wfDir;
    switch (dir) {
        case UTLCCellSupport::AM_DIR_OUTPUT:
            wfDir = DMD_OUTPUTCELL;
            break;
        case UTLCCellSupport::AM_DIR_MASK:
            wfDir = DMD_MASKCELL;
            break;
        case UTLCCellSupport::AM_DIR_BOTH:
            wfDir = DMD_BIDIRECTCELL;
            break;
        case UTLCCellSupport::AM_DIR_INPUT:
            wfDir = DMD_INPUTCELL;
            break;
        default:
            wfDir = DMD_BIDIRECTCELL;
            break;
    }
    return wfDir;
}

static UTL::PARAMS_ENUM GetTGParam(int edge_idx) {
    UTL::PARAMS_ENUM tg(UTL::DIG_TG4);
    switch (edge_idx) {
        case 0:
            tg = UTL::DIG_TG1;
            break;
        case 1:
            tg = UTL::DIG_TG2;
            break;
        case 2:
            tg = UTL::DIG_TG3;
            break;
        case 3:
            tg = UTL::DIG_TG4;
            break;
        default:
            break;
    }
    // return
    return tg;
}

static UTL_StateType DMD_TO_UNISON_EVENT(csc::keEvent event) {
    UTL_StateType evType(UTL_XCARE);
    // only two comparators are supported - not listening to N (mask) data bit
    switch (event) {
        case csc::keEvent_CompareLow:
            evType = UTL_CP_L_IF0;
            break;
        case csc::keEvent_CompareHigh:
            evType = UTL_CP_H_IF1;
            break;
        default:
            break;
    }
    return evType;
}


static bool DMD_CheckPeriod(const UTL::Expression &perExpr, FloatM &specMin, FloatM &specMax) {
    // check for boundaries
    if (perExpr.GetFloatValue() < DMD_MINIMUM_PERIOD_VALUE) { // minimum
        specMin = DMD_MINIMUM_PERIOD_VALUE;
        return false;
    }
    if (perExpr.GetFloatValue() > DMD_MAXIMUM_PERIOD_VALUE) { // maximum
        specMax = DMD_MAXIMUM_PERIOD_VALUE;
        return false;
    }
    // return
    return true;
}

static bool DMD_CheckPulseWidth(int pin, double period, const DMD_FmtMuxData *edge1, double val1, 
                                const DMD_FmtMuxData *edge2, double val2, double &diff, double &spec,
                                bool checkReTrigger, bool isSameCycle, bool checkIOTiming = false) {
    // only checks for same edge types - no limitations on drive->strobe or strobe->drive
    if (edge1->GetFmtType() == edge2->GetFmtType()) { // minimal pulse width of same event type
        // check retrigger
        if (checkReTrigger) { // different cycles - both drives or both strobes
            diff = (period - val1) + val2;
            if ((diff + DMD_HALF_LSB) < DMD_MINIMUM_RETRIGGER_DELAY) {
                spec = DMD_MINIMUM_RETRIGGER_DELAY;
                return false;
            }
            else {
                return true;
            }
        }
        // same cycle tg-tg check
        if (isSameCycle) {
            if (val2 < val1)
                return true;
            diff = val2 - val1;
        }
        else { // cell to cell check
            diff = (period - val1) + val2;
        }
        if (edge1->IsDrive()) {// drive to drive
            if (checkIOTiming) {
                if (isSameCycle) {
                    if ((diff + DMD_HALF_LSB) < DMD_MINIMUM_IO_TO_DRIVE_PULSE_WIDTH) {
                        spec = DMD_MINIMUM_IO_TO_DRIVE_PULSE_WIDTH;
                        return false;
                    }
                }
                else {
                    if ((diff + DMD_HALF_LSB) < MinDriveToIOPulseWidth) {
                        spec = MinDriveToIOPulseWidth;
                        return false;
                    }
                }
            }
            else if ((diff + DMD_HALF_LSB) < DMD_MINIMUM_DRIVE_PULSE_WIDTH) { // mininum drive pulse width
                    spec = DMD_MINIMUM_DRIVE_PULSE_WIDTH;
                    return false;
            }
        }
        // minimum open window
        else if (isSameCycle && edge1->IsOpenWindow()) { // open window strobe
            if ((diff + DMD_HALF_LSB) < DMD_MINIMUM_COMPARE_WINDOW_WIDTH) { // mininum open window width
                spec = DMD_MINIMUM_COMPARE_WINDOW_WIDTH;
                return false;
            }
        }
        // regular compares do not have specs
    }
    // no fault
    return true;
}

static bool DMD_CheckPulseWidth(int pin, const DMD_PeriodData *period, const DMD_FmtMuxData *edge1, const UTL::Expression &expr1,
                                const DMD_FmtMuxData *edge2, const UTL::Expression &expr2, FloatM &diff, FloatM &spec,
                                bool checkReTrigger, bool isSameCycle, bool checkIOTiming = false) {
    if (period == NULL)
        return true;
    FloatM pers = period -> GetExpression().GetFloatValue();
    FloatM vals1 = expr1.GetFloatValue();
    FloatM vals2 = expr2.GetFloatValue();
    bool siteless = true;
    double per;
    if (pers.GetDataConfig() == SV_SCALAR_S)
        per = pers.GetScalarValue();
    else
        siteless = false;
    double val1;
    if (vals1.GetDataConfig() == SV_SCALAR_S)
        val1 = vals1.GetScalarValue();
    else
        siteless = false;
    double val2;
    if (vals2.GetDataConfig() == SV_SCALAR_S)
        val2 = vals2.GetScalarValue();
    else
        siteless = false;
    double fdiff = 10.0, fspec = 10.0;
    if (siteless) {
        bool ret = DMD_CheckPulseWidth(pin, per, edge1, val1 , edge2, val2, fdiff, fspec, checkReTrigger, isSameCycle, checkIOTiming);
        diff = fdiff;
        spec = fspec;
        return ret;
    }
    bool ret = true;
    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
        double fdiff2, fspec2;
        if (DMD_CheckPulseWidth(pin, (double)pers[*s1], edge1, (double)vals1[*s1] , edge2, (double)vals2[*s1], fdiff2, fspec2, checkReTrigger, isSameCycle, checkIOTiming) == false) {
            ret = false;
            if (fdiff2 < fdiff)
                fdiff = fdiff2;
        }
        if (fspec2 < fspec)
            fspec = fspec2;
    }
    diff = fdiff;
    spec = fspec;
    return ret;
}

static const string & GetTGParamName(int edge_idx) {
    switch (edge_idx) {
        case 0:
            return DMD_OMNI_TG_0;
        case 1:
            return DMD_OMNI_TG_1;
        case 2:
            return DMD_OMNI_TG_2;
        case 3:
            return DMD_OMNI_TG_3;
        default:
            break;
    }
    // return
    static const string param(" ");
    return param;
}


/*
static UTL_StateType EnhanceMultiWaveformEvent(UTL_StateType evType, UTL_StateType prevType) {
    // enhance data drive edges
    switch (evType) {
        case UTL_DR_H:
                evType = UTL_D96_DR_H_PRE_Z;
            break;
        case UTL_DR_L:
                evType = UTL_D96_DR_L_PRE_Z;
            break;
        case UTL_DR_D:
            if (isMergedDataOnOff)
                evType = UTL_D96_DR_D_OFF_LVM_M;
            else
                evType = UTL_DR_D_IFON;
            break;
        case UTL_DR_DNOT:
            if (isMergedDataOnOff)
                evType = UTL_D96_DR_DNOT_OFF_LVM_M;
            else
                evType = UTL_DR_DNOT_IFON;
            break;
        case UTL_DR_P:
        case UTL_DR_OFF:
            evType = UTL_D96_DR_IO;                 // FLR_LVM_HIZ event
            break;
        case UTL_CP_D:
            if ( ((aliasData & 0xFFFF) == 0xFFFF) ||            // data = -1 (used for masking)
                 ((aliasData & FLOAT_VALID_MASK) == 0) ) {      // Normal data usage
                // This is a normal CompareData/CloseData event
                evType = UTL_D96_CP_D_IGF_LVM_O;        // FLR_ELVN_MLO (CompareData/CloseData) event
            }
            else if ( ((aliasData & FLOAT_VALID_D_EVENT_MASK) == FLOAT_D_EVENT) ||
                      ((aliasData & FLOAT_VALID_D_EVENT_MASK) == VALID_D_EVENT) ) {
                evType = UTL_D96_CP_D_FV_LVM_M;     // FLR_ESRC1_ (CompareDataFloatValid) event controlled by LVM_M bit
            }
            break;
        case UTL_CP_DNOT:
            if ( ((aliasData & 0xFFFF) == 0xFFFF) ||            // data = -1 (used for masking)
                 ((aliasData & FLOAT_VALID_MASK) == 0) ) {      // Normal data usage
                // This is a normal CompareData/CloseData event
                evType = UTL_D96_CP_DNOT_IGF_LVM_O;        // FLR_ELV_M_ (CompareDataNot/CloseDataNot) event
            }
            else if ( ((aliasData & FLOAT_VALID_D_EVENT_MASK) == FLOAT_D_EVENT) ||
                      ((aliasData & FLOAT_VALID_D_EVENT_MASK) == VALID_D_EVENT) ) {
                evType = UTL_D96_CP_D_FV_LVM_M;     // FLR_ESRC1_ (CompareDataFloatValid) event controlled by LVM_M bit
            }
            break;
        case UTL_CP_D2:
            if ( ((aliasData & 0xFFFF) == 0xFFFF) ||            // data = -1 (used for masking)
                 ((aliasData & FLOAT_VALID_MASK) == 0) ) {      // Normal data usage
                // This is a normal CompareData2/CloseData2 event
                evType = UTL_CP_D2;
            }
            else if ( ((aliasData & FLOAT_VALID_D2_EVENT_MASK) == FLOAT_D2_EVENT) ||
                      ((aliasData & FLOAT_VALID_D2_EVENT_MASK) == VALID_D2_EVENT) ) {
                evType = UTL_D96_CP_D2_FV_LVM_N;     // FLR_ESRC2_ (CompareDataFloatValid) event controlled by LVM_N bit
            }
            break;
        case UTL_CP_D2_NOT:
            if ( ((aliasData & 0xFFFF) == 0xFFFF) ||            // data = -1 (used for masking)
                 ((aliasData & FLOAT_VALID_MASK) == 0) ) {      // Normal data usage
                // This is a normal CompareData2Not/CloseData2Not event
                evType = UTL_CP_D2_NOT;
            }
            else if ( ((aliasData & FLOAT_VALID_D2_EVENT_MASK) == FLOAT_D2_EVENT) ||
                      ((aliasData & FLOAT_VALID_D2_EVENT_MASK) == VALID_D2_EVENT) ) {
                evType = UTL_D96_CP_D2_FV_LVM_N;     // FLR_ESRC2_ (CompareDataFloatValid) event controlled by LVM_N bit
            }
            break;
        case UTL_CP_CLOSE_D:
            if (prevType == UTL_CP_OPEN_H)
                evType = UTL_CP_CLOSE_H;
            else if (prevType == UTL_CP_OPEN_L)
                evType = UTL_CP_CLOSE_L;
            else if (prevType == UTL_CP_OPEN_D)
                evType = UTL_D96_CP_D_IGF_LVM_O;    // FLR_ELVN_MLO (CompareData/CloseData) event
            else if (prevType == UTL_CP_OPEN_D2)
                evType = UTL_CP_D2;             // FLR_ELV_N (CompareData2/CloseData2) event
            else if (prevType == UTL_CP_OPEN_F)
                evType = UTL_D96_CP_F_IGF_LVM_O;    // FLR_ESRC1 (CompareFloat/CloseFloat) event
            else if (prevType == UTL_CP_OPEN_FNOT)
                evType = UTL_D96_CP_FNOT_IGF_LVM_O; // FLR_ESRC2 (CompareValid/CloseValid) event
            break;
        case UTL_CP_F:
        case UTL_CP_CLOSE_F:
            evType = UTL_D96_CP_F_IGF_LVM_O;        // FLR_ESRC1 (CompareFloat/CloseFloat) event
            break;
        case UTL_CP_FNOT:
        case UTL_CP_CLOSE_FNOT:
            evType = UTL_D96_CP_FNOT_IGF_LVM_O;     // FLR_ESRC2 (CompareValid/CloseValid) event
            break;
        default:
            // no changes for all others
            break;
    } // switch
    // return
    return evType;
}
*/


static UTL_StateType EnhanceMultiWaveformEvent(UTL_StateType evType, UTL_StateType prevType, int aliasData, bool isMergedDataOnOff) {
    // enhance data drive edges
    switch (evType) {
        case UTL_DR_H:
                evType = UTL_D96_DR_H_PRE_Z;
            break;
        case UTL_DR_L:
                evType = UTL_D96_DR_L_PRE_Z;
            break;
        case UTL_DR_D:
            if (isMergedDataOnOff)
                evType = UTL_D96_DR_D_OFF_LVM_M;
            else
                evType = UTL_DR_D_IFON;
            break;
        case UTL_DR_DNOT:
            if (isMergedDataOnOff)
                evType = UTL_D96_DR_DNOT_OFF_LVM_M;
            else
                evType = UTL_DR_DNOT_IFON;
            break;
        case UTL_DR_P:
        case UTL_DR_OFF:
            evType = UTL_D96_DR_IO;                 // FLR_LVM_HIZ event
            break;
        case UTL_CP_D:
            if ( ((aliasData & 0xFFFF) == 0xFFFF) ||            // data = -1 (used for masking)
                 ((aliasData & FLOAT_VALID_MASK) == 0) ) {      // Normal data usage
                // This is a normal CompareData/CloseData event
                evType = UTL_D96_CP_D_IGF_LVM_O;        // FLR_ELVN_MLO (CompareData/CloseData) event
            }
            else if ( ((aliasData & FLOAT_VALID_D_EVENT_MASK) == FLOAT_D_EVENT) ||
                      ((aliasData & FLOAT_VALID_D_EVENT_MASK) == VALID_D_EVENT) ) {
                evType = UTL_D96_CP_D_FV_LVM_M;     // FLR_ESRC1_ (CompareDataFloatValid) event controlled by LVM_M bit
            }
            break;
        case UTL_CP_DNOT:
            if ( ((aliasData & 0xFFFF) == 0xFFFF) ||            // data = -1 (used for masking)
                 ((aliasData & FLOAT_VALID_MASK) == 0) ) {      // Normal data usage
                // This is a normal CompareData/CloseData event
                evType = UTL_D96_CP_DNOT_IGF_LVM_O;        // FLR_ELV_M_ (CompareDataNot/CloseDataNot) event
            }
            else if ( ((aliasData & FLOAT_VALID_D_EVENT_MASK) == FLOAT_D_EVENT) ||
                      ((aliasData & FLOAT_VALID_D_EVENT_MASK) == VALID_D_EVENT) ) {
                evType = UTL_D96_CP_D_FV_LVM_M;     // FLR_ESRC1_ (CompareDataFloatValid) event controlled by LVM_M bit
            }
            break;
        case UTL_CP_D2:
            if ( ((aliasData & 0xFFFF) == 0xFFFF) ||            // data = -1 (used for masking)
                 ((aliasData & FLOAT_VALID_MASK) == 0) ) {      // Normal data usage
                // This is a normal CompareData2/CloseData2 event
                evType = UTL_CP_D2;
            }
            else if ( ((aliasData & FLOAT_VALID_D2_EVENT_MASK) == FLOAT_D2_EVENT) ||
                      ((aliasData & FLOAT_VALID_D2_EVENT_MASK) == VALID_D2_EVENT) ) {
                evType = UTL_D96_CP_D2_FV_LVM_N;     // FLR_ESRC2_ (CompareDataFloatValid) event controlled by LVM_N bit
            }
            break;
        case UTL_CP_D2_NOT:
            if ( ((aliasData & 0xFFFF) == 0xFFFF) ||            // data = -1 (used for masking)
                 ((aliasData & FLOAT_VALID_MASK) == 0) ) {      // Normal data usage
                // This is a normal CompareData2Not/CloseData2Not event
                evType = UTL_CP_D2_NOT;
            }
            else if ( ((aliasData & FLOAT_VALID_D2_EVENT_MASK) == FLOAT_D2_EVENT) ||
                      ((aliasData & FLOAT_VALID_D2_EVENT_MASK) == VALID_D2_EVENT) ) {
                evType = UTL_D96_CP_D2_FV_LVM_N;     // FLR_ESRC2_ (CompareDataFloatValid) event controlled by LVM_N bit
            }
            break;
        case UTL_CP_CLOSE_D:
            if (prevType == UTL_CP_OPEN_H)
                evType = UTL_D96_CP_H_IGF_LVM_O;    // FLR_EDG_N (CompareHigh/CloseHigh) event
            else if (prevType == UTL_CP_OPEN_L)
                evType = UTL_D96_CP_L_IGF_LVM_O;    // FLR_EDG_O (CompareLow/CloseLow) event
            else if (prevType == UTL_CP_OPEN_D)
                evType = UTL_D96_CP_D_IGF_LVM_O;    // FLR_ELVN_MLO (CompareData/CloseData) event
            else if (prevType == UTL_CP_OPEN_D2)
                evType = UTL_CP_D2;             // FLR_ELV_N (CompareData2/CloseData2) event
            else if (prevType == UTL_CP_OPEN_F)
                evType = UTL_D96_CP_F_IGF_LVM_O;    // FLR_ESRC1 (CompareFloat/CloseFloat) event
            else if (prevType == UTL_CP_OPEN_FNOT)
                evType = UTL_D96_CP_FNOT_IGF_LVM_O; // FLR_ESRC2 (CompareValid/CloseValid) event
            break;
        case UTL_CP_F:
        case UTL_CP_CLOSE_F:
            evType = UTL_D96_CP_F_IGF_LVM_O;        // FLR_ESRC1 (CompareFloat/CloseFloat) event
            break;
        case UTL_CP_FNOT:
        case UTL_CP_CLOSE_FNOT:
            evType = UTL_D96_CP_FNOT_IGF_LVM_O;     // FLR_ESRC2 (CompareValid/CloseValid) event
            break;
        case UTL_CP_H:
        case UTL_CP_CLOSE_H:
            evType = UTL_D96_CP_H_IGF_LVM_O;        // FLR_EDG_N (CompareHigh/CloseHigh) event
            break;
        case UTL_CP_L:
        case UTL_CP_CLOSE_L:
            evType = UTL_D96_CP_L_IGF_LVM_O;        // FLR_EDG_O (CompareLow/CloseLow) event
            break;
        default:
            // no changes for all others
            break;
    } // switch
    // return
    return evType;
}


// constructor / destructor
DMD_LowSpeedAttr::DMD_LowSpeedAttr() {
    // defaults
    _pDiff = UTL::PMDIF_NOT_DEFINED;
    _pMux = UTL::PMMUX_NOT_DEFINED;
    _pDrv = UTL::PMDRV_NOT_DEFINED;
    _pCmp = UTL::PMCMP_NOT_DEFINED;
    _pLd = UTL::PMLD_NOT_DEFINED;
    _pClk = UTL::PMCLK_NOT_DEFINED;
}

DMD_LowSpeedAttr::~DMD_LowSpeedAttr() {
}

// PatternGroupLookup - One Per Pattern Group ID
// constructor
PatternGroupLookup::PatternGroupLookup(unsigned int id) :
    _patternGrpId(id) {
}

// destructor
PatternGroupLookup::~PatternGroupLookup() {
    // clear all tables
    _timesetLookup.clear();
    _fmtsetLookup.clear();
    _dataLookup.clear();
    _aliasGrpCompileMode.clear();
}

void PatternGroupLookup::SetPatternData(int pin, unsigned int gcellid, unsigned char data) {
  if (pin >= _dataLookup.size()) {
        _dataLookup.resize(pin + 1);
  }
  _dataLookup[pin][gcellid] = data;
}

void PatternGroupLookup::SetFmtSetData(unsigned int gwid, unsigned short data) {
  _fmtsetLookup[gwid] = data;
}

void PatternGroupLookup::SetTimeSetData(unsigned int gwid, unsigned short data) {
  _timesetLookup[gwid] = data;
}

void PatternGroupLookup::SetAliasGroupCompileMode(int pin, int wfcGrpId, int aliasGrpId, DMD_WFCompile_Mode mode) {
    if (pin >= _aliasGrpCompileMode.size()) {
        _aliasGrpCompileMode.resize(pin+1);
    }
    if (wfcGrpId >= _aliasGrpCompileMode[pin].size()) {
        _aliasGrpCompileMode[pin].resize(wfcGrpId+1);
    }
    _aliasGrpCompileMode[pin][wfcGrpId][aliasGrpId] = (char) mode;
}

static const int DMD_AGScanBit = 0x1;
static const int DMD_AGScanInBit = 0x2;
static const int DMD_AGScanOutBit = 0x4;
static const int DMD_AGScanDirShift = 1;
static const int DMD_AGDSPBit = 0x10;
static const int DMD_AGDSPInBit = 0x20;
static const int DMD_AGDSPOutBit = 0x40;
static const int DMD_AGDSPDirShift = 5;

void PatternGroupLookup::SetScanAliasGroup(int pin, unsigned int wfcID, unsigned int aliasGrpID, bool is_input, bool is_dsp) {
    if (pin >= gScanAliasGroup.size())
        gScanAliasGroup.resize(pin + 1);
    if (wfcID >= gScanAliasGroup[pin].size())
        gScanAliasGroup[pin].resize(wfcID + 1);
    if (gScanAliasGroup[pin][wfcID].find(aliasGrpID) == gScanAliasGroup[pin][wfcID].end())
        gScanAliasGroup[pin][wfcID][aliasGrpID] = 0;
    // auto insert for map (default is false)
    if (is_dsp) {
        gScanAliasGroup[pin][wfcID][aliasGrpID] |= DMD_AGDSPBit;
        if (is_input)
            gScanAliasGroup[pin][wfcID][aliasGrpID] |= DMD_AGDSPInBit;
        else
            gScanAliasGroup[pin][wfcID][aliasGrpID] |= DMD_AGDSPOutBit;
    }
    else {
        gScanAliasGroup[pin][wfcID][aliasGrpID] |= DMD_AGScanBit;
        if (is_input)
            gScanAliasGroup[pin][wfcID][aliasGrpID] |= DMD_AGScanInBit;
        else
            gScanAliasGroup[pin][wfcID][aliasGrpID] |= DMD_AGScanOutBit;
   }
}

const DMD_WFCompile_Mode PatternGroupLookup::GetAliasGroupCompileMode(int pin, int wfcGrpId, int aliasGrpId) {
    if (pin >= _aliasGrpCompileMode.size()) {
        _aliasGrpCompileMode.resize(pin+1);
    }
    if (wfcGrpId >= _aliasGrpCompileMode[pin].size()) {
        _aliasGrpCompileMode[pin].resize(wfcGrpId+1);
    }
    // return
    return (DMD_WFCompile_Mode) _aliasGrpCompileMode[pin][wfcGrpId][aliasGrpId];
}

DMD_WFAliasGroupCellType PatternGroupLookup::GetScanDirection(int pin, unsigned int wfcID, unsigned int aliasGrpID) {
    if (pin >= gScanAliasGroup.size())
        gScanAliasGroup.resize(pin + 1);
    if (wfcID >= gScanAliasGroup[pin].size())
        gScanAliasGroup[pin].resize(wfcID + 1);
    if (gScanAliasGroup[pin][wfcID].find(aliasGrpID) == gScanAliasGroup[pin][wfcID].end())
        gScanAliasGroup[pin][wfcID][aliasGrpID] = 0;
    return DMD_WFAliasGroupCellType((gScanAliasGroup[pin][wfcID][aliasGrpID] >> DMD_AGScanDirShift) & 3);
}

DMD_WFAliasGroupCellType PatternGroupLookup::GetDSPDirection(int pin, unsigned int wfcID, unsigned int aliasGrpID) {
    if (pin >= gScanAliasGroup.size())
        gScanAliasGroup.resize(pin + 1);
    if (wfcID >= gScanAliasGroup[pin].size())
        gScanAliasGroup[pin].resize(wfcID + 1);
    if (gScanAliasGroup[pin][wfcID].find(aliasGrpID) == gScanAliasGroup[pin][wfcID].end())
        gScanAliasGroup[pin][wfcID][aliasGrpID] = 0;
    return DMD_WFAliasGroupCellType((gScanAliasGroup[pin][wfcID][aliasGrpID] >> DMD_AGDSPDirShift) & 3);
}

bool PatternGroupLookup::GetScanOrDSPAliasGroup(int pin, unsigned int wfcID, unsigned int aliasGrpID) {
    if (pin >= gScanAliasGroup.size())
        gScanAliasGroup.resize(pin + 1);
    if (wfcID >= gScanAliasGroup[pin].size())
        gScanAliasGroup[pin].resize(wfcID + 1);
    if (gScanAliasGroup[pin][wfcID].find(aliasGrpID) == gScanAliasGroup[pin][wfcID].end())
        gScanAliasGroup[pin][wfcID][aliasGrpID] = 0;
    return (gScanAliasGroup[pin][wfcID][aliasGrpID] & (DMD_AGScanBit | DMD_AGDSPBit)) ? true : false;
}

// DMD_PeriodData
DMD_PeriodData::DMD_PeriodData(int id) :
    _id(id), _name(), _uniqueId(-1) {
}

DMD_PeriodData::~DMD_PeriodData() {
}

int DMD_PeriodData::GetId() const {
  return _id;
}

void DMD_PeriodData::SetName(const UTL::StringS & name) {
  _name = name;
}

const StringS & DMD_PeriodData::GetName() const {
  return _name;
}

void DMD_PeriodData::SetExpression(const UTL::Expression & expr) {
  _perExpr = expr;
}

const UTL::Expression & DMD_PeriodData::GetExpression() const {
  return _perExpr;
}

void DMD_PeriodData::AddLTSA(unsigned int ltsa) {
  _perAddr.insert(ltsa);
}

const DMD_LTSASet & DMD_PeriodData::GetLTSASet() const {
  return _perAddr;
}

void DMD_PeriodData::SetMsUniqueId(int unique) {
  _uniqueId = unique;
}

int DMD_PeriodData::GetMsUniqueId() const {
  return _uniqueId;
}

// DMD_CellData
DMD_CellData::DMD_CellData(int id) :
    _id(id), _slot(0), _wfcId(0), _cpgId(0), _wfcGrpIdx(0), _aliasGrpId(-1), _msUniqueId(-1), _fsUniqueId(-1), _alias('0'), _name(), _pgName(), _resolved(false), _isScanCell(false), _fsetData(0), _muxDataList(DMD_NUM_TGS), _exprList(DMD_NUM_TGS) {
}

DMD_CellData::DMD_CellData(int id, int slot, int64_t wfcId, char alias) :
    _id(id), _slot(slot), _wfcId(wfcId), _cpgId(0), _wfcGrpIdx(0), _aliasGrpId(-1), _msUniqueId(-1), _fsUniqueId(-1), _alias(alias), _name(), _pgName(), _resolved(false), _isScanCell(false), _fsetData(0), _muxDataList(DMD_NUM_TGS), _exprList(DMD_NUM_TGS) {
}

DMD_CellData::~DMD_CellData() {
  // do not delete (owned by logic ram manager)
  _muxDataList.clear();
  _exprList.clear();
}
void DMD_CellData::SetPatternGroupId(int cpgid) {
  _cpgId = cpgid;
}

void DMD_CellData::SetWFCGroupIndex(int idx) {
  _wfcGrpIdx = idx;
}

void DMD_CellData::SetMsUniqueId(int unique) {
  _msUniqueId = unique;
}

void DMD_CellData::SetFsUniqueId(int unique) {
  _fsUniqueId = unique;
}
void DMD_CellData::SetName(const StringS & name) {
  _name = name;
}

void DMD_CellData::SetPatternGroupName(const StringS & name) {
  _pgName = name;
}

void DMD_CellData::SetAliasGrpId(int grpId) {
  _aliasGrpId = grpId;
}

void DMD_CellData::SetScanCellFlag() {
  _isScanCell = true;
}

void DMD_CellData::SetResolved() {
  _resolved = true;
}

void DMD_CellData::SetFsetData(unsigned int data) {
  _fsetData = data;
}

void DMD_CellData::AddFmtMuxData(int edge_idx, const DMD_FmtMuxData *data) {
    if ((edge_idx >= 0) && (edge_idx < DMD_NUM_TGS)) { // ignore invalid data
    _muxDataList[edge_idx] = data;
  }
}

void DMD_CellData::SetTsetExpr(int eIdx, const UTL::Expression & expr) {
    if ((eIdx >= 0) && (eIdx < DMD_NUM_TGS)) { // ignore invalid data
    _exprList[eIdx] = expr;
  }
}

void DMD_CellData::SetCellDirection(DMD_WFCellType cell_dir) {
  _cell_direction = cell_dir;
}

// getX()
int DMD_CellData::GetId() const {
  return _id;
}

int DMD_CellData::GetSlotId() const {
  return _slot;
}
int DMD_CellData::GetPatternGroupId() const {
  return _cpgId;
}

int DMD_CellData::GetWFCGroupIndex() const {
  return _wfcGrpIdx;
}

int DMD_CellData::GetAliasGrpId() const {
  return _aliasGrpId;
}

int DMD_CellData::GetMsUniqueId() const {
  return _msUniqueId;
}

int DMD_CellData::GetFsUniqueId() const {
  return _fsUniqueId;
}

char DMD_CellData::GetAlias() const {
  return _alias;
}

const StringS & DMD_CellData::GetName() const {
  return _name;
}

const StringS & DMD_CellData::GetPatternGroupName() const {
  return _pgName;
}

bool DMD_CellData::IsResolved() const {
  return _resolved;
}

bool DMD_CellData::IsScanCell() const {
  return _isScanCell;
}

unsigned int DMD_CellData::GetFsetData() const {
  return _fsetData;
}

const DMD_FmtMuxData * DMD_CellData::GetFmtMuxData(int edge_index) const {
    if ((edge_index >= 0) && (edge_index < DMD_NUM_TGS)) {
        return _muxDataList[edge_index];
        }
    // invalid index
    static DMD_FmtMuxData nullData(DMD_NUM_TGS);
    return &nullData;
}

int DMD_CellData::GetCaptureEdgeIndex() const {
  int strobeIdx(0);
  for (int edgeIdx = 0; edgeIdx < DMD_NUM_TGS; ++edgeIdx) {
    if ((_muxDataList[edgeIdx] != NULL) && (_muxDataList[edgeIdx]->IsStrobe())) {
      // found one
      return edgeIdx;
    }
    strobeIdx = edgeIdx;
  }
  // no strobe found - search for unused tgs
  while (strobeIdx >= 0) {
    if ((_muxDataList[strobeIdx] != NULL) && (_muxDataList[strobeIdx]->IsNoOp())) {
      // no strobe found
      return strobeIdx;
    }
    --strobeIdx;
  };

  // otherwise return invalid value, or add warnings here (or throw an exception)
  return DMD_NUM_TGS;
}
const UTL::Expression & DMD_CellData::GetExpression(int eIdx) const {
    if ((eIdx >= 0) && (eIdx < DMD_NUM_TGS))
    return _exprList[eIdx];
  // invalid index
  static UTL::Expression notFound;
  return notFound;
}

// AliasGrp data
DMD_AliasGroupData::DMD_AliasGroupData() {
}

DMD_AliasGroupData::DMD_AliasGroupData(unsigned int gwid, const char *str) {
  _gwidIds.push_back(gwid);
  _aliases = std::string(str);
}

DMD_AliasGroupData::DMD_AliasGroupData(const DMD_AliasGroupData &data) {
  _gwidIds = data._gwidIds;
  _aliases = data._aliases;
}

DMD_AliasGroupData & DMD_AliasGroupData::operator=(const DMD_AliasGroupData &rhs) {
  _gwidIds = rhs._gwidIds;
  _aliases = rhs._aliases;
  return *this;
}

DMD_AliasGroupData::~DMD_AliasGroupData() {
}

void DMD_AliasGroupData::AddGwidId(unsigned int gwid) {
  _gwidIds.push_back(gwid);
}

const DMD_Gwids & DMD_AliasGroupData::GetGwidIds() const {
  return _gwidIds;
}

const std::string & DMD_AliasGroupData::GetAliases() const {
  return _aliases;
}

// WFCGroupData
DMD_PerPinWFCGroupData::DMD_PerPinWFCGroupData(int id) :
    _id(id), _name(), _wfcGroupName() {
}

DMD_PerPinWFCGroupData::~DMD_PerPinWFCGroupData() {
  for (DMD_CellDataList::iterator cItr = _cellDataList.begin(); cItr != _cellDataList.end(); ++cItr) {
    if (*cItr)
      delete *cItr;
  }
  _cellDataList.clear();
  for (DMD_AliasGroupDataMap::iterator gItr = _aliasDataMap.begin(); gItr != _aliasDataMap.end(); ++gItr) {
    if (gItr->second)
      delete gItr->second;
  }
  _aliasDataMap.clear();
}

// setX()
void DMD_PerPinWFCGroupData::SetName(const StringS & name) {
  _name = name;
}

void DMD_PerPinWFCGroupData::AddCellData(int gcellId, int slot, int64_t wfcId, char alias) {
  _cellDataList.push_back(new DMD_CellData(gcellId, slot, wfcId, alias));
}

void DMD_PerPinWFCGroupData::SetAliasGroupData(int grpId, unsigned int gwidId, const char *aliases) {
  DMD_AliasGroupDataMap::iterator foundItr(_aliasDataMap.find(grpId));
  if (foundItr != _aliasDataMap.end()) {
    foundItr->second->AddGwidId(gwidId);
  }
  else {
    DMD_AliasGroupData *grpData = new DMD_AliasGroupData(gwidId, aliases);
    _aliasDataMap.insert(std::make_pair(grpId, grpData));
  }
}

void DMD_PerPinWFCGroupData::SetWFCGroupName(const StringS & name) {
    _wfcGroupName = name;
}
const StringS & DMD_PerPinWFCGroupData::GetName() const {
  return _name;
}

DMD_CellData * DMD_PerPinWFCGroupData::GetCellData(int gcellId) {
    for (DMD_CellDataList::iterator gItr = _cellDataList.begin(); gItr != _cellDataList.end(); ++gItr) {
    if ((*gItr)->GetId() == gcellId) {
      return *gItr;
    }
  }
  // otherwise
  DMD_CellData *cellData = new DMD_CellData(gcellId);
  // add to the list
  _cellDataList.push_back(cellData);
  return cellData;
}

bool DMD_PerPinWFCGroupData::IsGCellUsed(int gcellId) const
{
    for (DMD_CellDataList::const_iterator gItr = _cellDataList.begin(); gItr != _cellDataList.end(); ++gItr)
        if ((*gItr)->GetId() == gcellId)
            return true;
    return false;
}

const DMD_CellDataList & DMD_PerPinWFCGroupData::GetCellDataList() const {
  return _cellDataList;
}

const DMD_Gwids & DMD_PerPinWFCGroupData::GetGwidIds(int grpId) const {
  DMD_AliasGroupDataMap::const_iterator foundItr(_aliasDataMap.find(grpId));
  if (foundItr != _aliasDataMap.end()) {
    return foundItr->second->GetGwidIds();
  }
  // gwids not generated as alias group not being used by pattern
  static const DMD_Gwids noGwids;
  return noGwids;
}

const std::string & DMD_PerPinWFCGroupData::GetAliases(int grpId) const {
  DMD_AliasGroupDataMap::const_iterator foundItr(_aliasDataMap.find(grpId));
  if (foundItr != _aliasDataMap.end()) {
    return foundItr->second->GetAliases();
  }
  // gwids not generated as alias group not being used by pattern
  static const std::string noStr(" ");
  return noStr;
}

const StringS & DMD_PerPinWFCGroupData::GetWFCGroupName() const {
    return _wfcGroupName;
}

// Scan Support
const DMD_CellData * DMD_PerPinWFCGroupData::GetResolvedScanCell(int grpId) const {
  for (DMD_CellDataList::const_iterator cellItr = _cellDataList.begin(); cellItr != _cellDataList.end(); ++cellItr) {
    if ((*cellItr)->IsScanCell() && (*cellItr)->IsResolved() && (*cellItr)->GetAliasGrpId() == grpId) {
      // found the matching resolved scan cell
      return *cellItr;
    }
  }
  // otherwise
  return NULL;
}

// Multi-aliases support
const DMD_CellData *  DMD_PerPinWFCGroupData::GetResolvedAliasGrpCell(int grpId) const {
  for (DMD_CellDataList::const_iterator cellItr = _cellDataList.begin(); cellItr != _cellDataList.end(); ++cellItr) {
    if ((*cellItr)->IsResolved() && (*cellItr)->GetAliasGrpId() == grpId) {
      // found the matching resolved scan cell
      return *cellItr;
    }
  }
  // otherwise
  return NULL;
}

void DMD_PerPinWFCGroupData::clear() {
  // clear resolved data
  for (DMD_CellDataList::iterator cItr = _cellDataList.begin(); cItr != _cellDataList.end(); ++cItr) {
    if (*cItr)
      delete *cItr;
  }
  _cellDataList.clear();
  for (DMD_AliasGroupDataMap::iterator gItr = _aliasDataMap.begin(); gItr != _aliasDataMap.end(); ++gItr) {
    if (gItr->second)
      delete gItr->second;
  }
  _aliasDataMap.clear();
}

// DMD_PerPinData
// constructor/destructor
DMD_PerPinData::DMD_PerPinData(int num_wfcGrp) {
  // preset all elements
    _wfcGroupDataList.resize(num_wfcGrp, NULL);
    for (int gIdx = 0; gIdx < num_wfcGrp; ++gIdx) {
        _wfcGroupDataList[gIdx] = new DMD_PerPinWFCGroupData(gIdx);
    }
    _aliasGrpCellList.resize(num_wfcGrp);
    _aliasGrpHasSameOnOffTiming.resize(num_wfcGrp);
    _aliasGrpHasMergedDriveOnDriveOffTiming.resize(num_wfcGrp);
    _aliasGrpHasMergedDriveDataDriveOffTiming.resize(num_wfcGrp);
    _aliasGrpIOType.resize(num_wfcGrp);
    _aliasGrpFloatValidUsage.resize(num_wfcGrp);
}

DMD_PerPinData::~DMD_PerPinData() {
    // clean all wfc groups
    for (DMD_PerPinWFCGroupDataList::iterator wItr = _wfcGroupDataList.begin(); wItr != _wfcGroupDataList.end(); ++wItr) {
        if (*wItr != NULL) delete *wItr;
    }
    _wfcGroupDataList.clear();
    _gwids.clear();
    _aliasGrpCellList.clear();
    _aliasGrpHasSameOnOffTiming.clear();
    _aliasGrpHasMergedDriveOnDriveOffTiming.clear();
    _aliasGrpHasMergedDriveDataDriveOffTiming.clear();
    _aliasGrpIOType.clear();
    _aliasGrpFloatValidUsage.clear();
}

int DMD_PerPinData::GetNumGroups() const {
  return _wfcGroupDataList.size();
}

DMD_PerPinWFCGroupData * DMD_PerPinData::AddWFCGroupData(int id) {
  // indexed by parent's idx
  if (id >= _wfcGroupDataList.size()) {
    _wfcGroupDataList.resize(id + 1, NULL);
    _wfcGroupDataList[id] = new DMD_PerPinWFCGroupData(id);
  }
  else if (_wfcGroupDataList[id] == NULL) {
    _wfcGroupDataList[id] = new DMD_PerPinWFCGroupData(id);
  }

  // return
  return _wfcGroupDataList[id];
}

DMD_PerPinWFCGroupData * DMD_PerPinData::GetWFCGroupData(int id) const {
  if (id < _wfcGroupDataList.size() && _wfcGroupDataList[id] != NULL) {
    // should always been created
    return _wfcGroupDataList[id];
  }
  // otherwise
  return NULL;
}

void DMD_PerPinData::AddCellIdToAliasGroup(int wfcGrpIdx, int aliasGrpId, int cellId) {
  // add cell to alias group
  if (wfcGrpIdx < _aliasGrpCellList.size())
    _aliasGrpCellList[wfcGrpIdx][aliasGrpId].insert(cellId);
}

const std::set <int> & DMD_PerPinData::GetAliasGroupCellIds(int wfcGrpIdx, int aliasGrpId) {
  if (wfcGrpIdx < _aliasGrpCellList.size())
    return _aliasGrpCellList[wfcGrpIdx][aliasGrpId];
  // otherwise
    static std::set <int> noVal;
  return noVal;
}
bool DMD_PerPinData::AliasGrpHasSameOnOffTiming(int wfcGrpIdx, int aliasGrpId) {
  if (wfcGrpIdx < _aliasGrpHasSameOnOffTiming.size())
    return _aliasGrpHasSameOnOffTiming[wfcGrpIdx][aliasGrpId];
  return false;
}

void DMD_PerPinData::SetAliasGrpMergedDriveOnDriveOffTiming(int wfcGrpIdx, int aliasGrpId) {
    if ((wfcGrpIdx < _aliasGrpHasMergedDriveOnDriveOffTiming.size()) && (wfcGrpIdx < _aliasGrpHasSameOnOffTiming.size())) {
        _aliasGrpHasMergedDriveOnDriveOffTiming[wfcGrpIdx][aliasGrpId] = true;
        _aliasGrpHasSameOnOffTiming[wfcGrpIdx][aliasGrpId] = true;
    }
}
void DMD_PerPinData::SetAliasGrpMergedDriveDataDriveOffTiming(int wfcGrpIdx, int aliasGrpId) {
    if ((wfcGrpIdx < _aliasGrpHasMergedDriveDataDriveOffTiming.size()) && (wfcGrpIdx < _aliasGrpHasSameOnOffTiming.size())) {
        _aliasGrpHasMergedDriveDataDriveOffTiming[wfcGrpIdx][aliasGrpId] = true;
        _aliasGrpHasSameOnOffTiming[wfcGrpIdx][aliasGrpId] = true;
    }
}

bool DMD_PerPinData::AliasGrpHasMergedDriveDataDriveOffTiming(int wfcGrpIdx, int aliasGrpId) {
    if (wfcGrpIdx < _aliasGrpHasMergedDriveDataDriveOffTiming.size())
        return _aliasGrpHasMergedDriveDataDriveOffTiming[wfcGrpIdx][aliasGrpId];
    return false;
}

void DMD_PerPinData::SetAliasGrpIOType(int wfcGrpIdx, int aliasGrpId, DMD_WFAliasGroupCellType ioType) {
    if (wfcGrpIdx < _aliasGrpIOType.size()) {
        _aliasGrpIOType[wfcGrpIdx][aliasGrpId] |= (int)ioType;
    }
}

DMD_WFAliasGroupCellType DMD_PerPinData::AliasGrpIOType(int wfcGrpIdx, int aliasGrpId) {
    if (wfcGrpIdx < _aliasGrpIOType.size())
        return (DMD_WFAliasGroupCellType)_aliasGrpIOType[wfcGrpIdx][aliasGrpId];
    return DMD_ALIAS_GROUP_INITIAL;
}
void DMD_PerPinData::ClearHSResolves() {
  // clean all wfc groups
  for (DMD_PerPinWFCGroupDataList::iterator wItr = _wfcGroupDataList.begin(); wItr != _wfcGroupDataList.end(); ++wItr) {
    if (*wItr != NULL)
      (*wItr)->clear();
  }
  _gwids.clear();
}

// WFCompiler
// internal routines
void DMD_WFCompiler::ClearPinModes() {
    for (DMD_PinModeMap::iterator pmItr(_pinModes.begin()); pmItr != _pinModes.end(); ++pmItr) {
    if (*pmItr)
      delete *pmItr;
  }
  _pinModes.clear();
  for (DMD_PerPinTGSetup::iterator tgItr = _perpinTGSetup.begin(); tgItr != _perpinTGSetup.end(); ++tgItr) {
    if (*tgItr)
      delete *tgItr;
  }
  _perpinTGSetup.clear();
  _perpinHwType.clear();
}

void DMD_WFCompiler::ClearResolvedData(UTLWFCompilerSupport &parent) {
  // clean all periods
  for (DMD_PeriodList::iterator pItr = _perList.begin(); pItr != _perList.end(); ++pItr) {
    if (*pItr != NULL)
      delete *pItr;
  }
  _perList.clear();
  // clean all per pin HS data
  for (DMD_PerPinDataMap::iterator ppItr = _perpinData.begin(); ppItr != _perpinData.end(); ++ppItr) {
    if (ppItr->second)
      ppItr->second->ClearHSResolves();
  }
  // clear all HS local expressions
    for (std::map <int, int>::iterator bItr = _localBaseExprMap.begin(); bItr != _localBaseExprMap.end(); ++bItr) {
      // delete
      parent.DeleteLocalExpression(bItr->second);
  }
  _localBaseExprMap.clear();
  _perpinFsetData.clear();
  // reset all master cell list
    if (_PeriodMCLHandle != -1) {
        parent.ResetMCL(_PeriodMCLHandle);
        parent.DeallocateMclHandle(_PeriodMCLHandle);
        _PeriodMCLHandle = -1;
    }
    if (_PinMCLHandle != -1) {
        parent.ResetMCL(_PinMCLHandle);
        parent.DeallocateMclHandle(_PinMCLHandle);
        _PinMCLHandle = -1;
    }
  _wfcResolved = false;
}

void DMD_WFCompiler::SetResolved() {
  _wfcResolved = true;
}

static int DMD_GetLargestPgid(const PinML &pins, DMD_HwTypes &hwTypes) {
    int ret = -1;
    if (pins.ValidGroup()) {
        utl_IPinML ip = UTL_GetInternalPinML(pins);
        for (DMD_HwTypes::iterator typeItr = hwTypes.begin(); typeItr != hwTypes.end(); ++typeItr) {
            // Only look at D96 pins.
            ip.SetFilter(*typeItr);
            for (utl_IPinMLIter it1 = ip.Begin(NO_SITES); !it1.End(); ++it1)
                if ((*it1).GetPgid() > ret)
                    ret = (*it1).GetPgid();
        }
    }
    return ret;
}

// Crash protection since UTL_GetPinName can return null which will crash (segV) a std::string/std::ostream.
std::string DMD_GetPinNameFromPgid(int pgid) {
    const char *pname(UTL_GetPinName(pgid));
    if (!pname || !*pname) return "Unknown";
    return pname;
}


void DMD_WFCompiler::ValidateAllPins(UTLWFCompilerSupport &parent) {
    _parentPins = parent.GetPins();
    _numPins = DMD_GetLargestPgid(_parentPins, _hwTypes) + 1;
    _perpinHwType.resize(_numPins);

    // build pin info. for all hwtypes
    for (int pinIdx = 0; pinIdx < _numPins; ++pinIdx) {
        for (DMD_HwTypes::iterator typeItr = _hwTypes.begin(); typeItr != _hwTypes.end(); ++typeItr) {
            DMD_HwTypes &pinHwTypes(_perpinHwType[pinIdx]);
            if (parent.IsValidPinForHwType(pinIdx, *typeItr)) {
                // pin is valid
                pinHwTypes.push_back(*typeItr);
            } // valid pin
        } // hw type itr
    } // all pins

    _digSlice = UTLDigitalSlice();  // Clear the digital slice before filling with valid one
    // detect shared pins
    if (_parentPins.Valid()) {
        // checking all sites
        int nsites;
        const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
        const utl_IPinML pseqIPins = UTL_GetInternalPinML(_parentPins);
        _hasSharedResources = false;
        // No filter is needed since the IsValidPin() check qualifies it for D96.
        for (int pinIdx = 0; pinIdx < _numPins; ++pinIdx) {
            if (IsValidPin(pinIdx)) {
                std::set<int> pinInstances;
                for (int siteIdx = 0; siteIdx < nsites; siteIdx++) {
                    utl_PinSRec pinRec = pseqIPins.GetPinRec(sites[siteIdx], pinIdx);
                    int pinInstance = pinRec.GetInstance();
                    if (pinInstances.count(pinInstance)) { // shared resources that have same intance across all sites
                        _hasSharedResources = true;
                        break; // good for now
                    }
                    pinInstances.insert(pinInstance);
                } // all loaded sites
                if (_hasSharedResources) break; // done
            } // valid pin
        } // all pins

        //////
        // Check to see if there is only one Digital Slice per instrument slot.
        //////

        SitesContext site_cxt(LOADED_SITES_TYPE);    // will cause LoadedSites to be enforced for the duration of this scope
        //   Create a master list of slots used.
        std::set<int> masterDSPerSlot;
        std::set<int> singleDSPerSlot;
        masterDSPerSlot.clear();

        // Iterate through each Digital Slice
        UTLDigitalSliceIter dsIter = parent.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {

            // Get the pins for this Digital Slice
            const PinML &dsPinML = parent.GetPins(*dsIter);

            // Initialize a slot list for this DS
            singleDSPerSlot.clear();

            bool validD96DS = false;
            if (dsPinML.Valid()) {
                utl_IPinML ip = UTL_GetInternalPinML(dsPinML);
                // Loop through each D96 HW type filter
                for (DMD_HwTypes::iterator typeItr = _hwTypes.begin(); typeItr != _hwTypes.end(); ++typeItr) {
                     // Only look at D96 pins.
                     ip.SetFilter(*typeItr);
                     int dsNumPins = ip.GetNumPins();
                     for (int pinIdx = 0; pinIdx < dsNumPins; ++pinIdx) {
                         for (int siteIdx = 0; siteIdx < nsites; siteIdx++) {
                             const utl_PinSRec pinRec = ip.GetPinRec(sites[siteIdx], pinIdx);
                             int pinPgid = pinRec.GetPgid();
                             if (IsValidPin(pinPgid)) {
                                 validD96DS = true;
                                 int normalized_resource = pinRec.GetInstance();
                                 int normalized_slot = normalized_resource / MAX_CHANNELS_PER_BOARD_DD1096_32;  // 96 channels
                                 // Mark the slots used for this DS
                                 singleDSPerSlot.insert(normalized_slot);
                             } // valid pin
                         } // for (int siteIdx = 0; siteIdx < nsites; siteIdx++)
                     } // for (pinIter = pins.Begin (); !pinIter.End (); pinIter++)
                } // for (DMD_HwTypes::iterator typeItr = ...)
                // Now check to see if the slots for this DS is already being used in a different DS.
                for (std::set<int>::iterator singleDSItr = singleDSPerSlot.begin(); singleDSItr != singleDSPerSlot.end(); ++singleDSItr) {
                    std::set<int>::iterator masterDSItr (masterDSPerSlot.find(*singleDSItr));
                    if (masterDSItr != masterDSPerSlot.end()) {
                        // Error.  There has already been a Digital Slice for this slot.
                        ostringstream errStr;
                        errStr << "Validate Error:  Too many Digital Slices being used for a DPIN96 instrument in Pattern Setup '" << parent.GetParentName();
                        errStr << "'.  There can only be one Digital Slice used on a DPIN96 instrument.";
                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                    }
                    else {
                        // Mark the master list as being used by this DS.
                        masterDSPerSlot.insert(*singleDSItr);
                    } // if (masterDSItr != masterDSPerSlot.end())
                } // for (std::set<int>::iterator singleDSItr = singleDSPerSlot.begin(); ...)
            } // if (dsPinML.Valid())
            if (validD96DS == true) {
                _digSlice = (*dsIter);
            } // if (validD96DS == true)
        } // for (dsIter.Begin(); !dsIter.End(); ++dsIter)
    } // valid pins
} // DMD_WFCompiler::ValidateAllPins

bool DMD_WFCompiler::IsWFCResolved() const {
  return _wfcResolved;
}

bool DMD_WFCompiler::IsValidPin(int pinIdx) const {
  if (pinIdx < _perpinHwType.size()) {
    // pin is validated
    return (_perpinHwType[pinIdx].size() != 0);
  }
  // otherwise
  return false;
}

bool DMD_WFCompiler::IsMasterPin(int pinIdx) const {
  if (IsValidPin(pinIdx) && pinIdx < _pgidToMasterPgid.size())
    return (_pgidToMasterPgid[pinIdx] == pinIdx);
  else
    return false;
}

bool DMD_WFCompiler::MasterPinsResolved() const {
  // same size as max pgid for quick access
  return (_numPins == _pgidToMasterPgid.size());
}

int DMD_WFCompiler::GetMasterPin(int pinIdx) const {
  // valid pins
  if (IsValidPin(pinIdx) && pinIdx < _pgidToMasterPgid.size()) {
    return _pgidToMasterPgid[pinIdx];
  }
  // otherwise
  return -1;
}

int DMD_WFCompiler::GetMasterPinLocalExprId(int pinIdx) const {
  if (IsMasterPin(pinIdx) && pinIdx < _localMasterExprIdList.size()) {
    return _localMasterExprIdList[pinIdx];
  }
  // otherwise
  return -1;
}

DMD_FmtMuxData * DMD_WFCompiler::StateTypeToMuxData(UTL_StateType type) const {
    return StateTypeToMuxData (type, false, UTL_NO_STATE, 0, false);
}

DMD_FmtMuxData * DMD_WFCompiler::StateTypeToMuxData(UTL_StateType type, bool isMultiWaveform) const {
    return StateTypeToMuxData (type, isMultiWaveform, UTL_NO_STATE, 0, false);
}

DMD_FmtMuxData * DMD_WFCompiler::StateTypeToMuxData(UTL_StateType type, bool isMultiWaveform, bool isMergedDataOnOff) const {
    return StateTypeToMuxData (type, isMultiWaveform, UTL_NO_STATE, 0, isMergedDataOnOff);
}

DMD_FmtMuxData * DMD_WFCompiler::StateTypeToMuxData(UTL_StateType type, bool isMultiWaveform, UTL_StateType openType, int aliasData) const {
    return StateTypeToMuxData (type, isMultiWaveform, openType, aliasData, false);
}

DMD_FmtMuxData * DMD_WFCompiler::StateTypeToMuxData(UTL_StateType type, bool isMultiWaveform, UTL_StateType openType, int aliasData, bool isMergedDataOnOff) const {

    if (isMultiWaveform) {
        // no force drive for unknown previous - same for others
        type = EnhanceMultiWaveformEvent(type, openType, aliasData, isMergedDataOnOff);
    }

    DMD_FmtMuxData *muxData = DMD_FmtLogicRamManager::Instance()->GetMuxData(type);

    if (muxData) { // already created
        return muxData;
    }

    // Otherwise, create new mux format data
    muxData = new DMD_FmtMuxData((int) type);

    switch (type) {
        case UTL_DR_H:
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_HIGH);
            // DD Mux
            muxData->SetMuxData(Mux_H, Fmt_DD);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_H, Fmt_CL);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_D96_DR_H_PRE_Z: // used in mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_HIGH_PRE_Z);
            // DD Mux
            muxData->SetMuxData(Mux_H, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_H, Fmt_CL);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_DR_L:
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_LOW);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_D96_DR_L_PRE_Z: // used in mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_LOW_PRE_Z);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_DR_D:
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_DATA);
            // DD Mux - Data M
            muxData->SetMuxData(Mux_LVM_M, Fmt_DD);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_M, Fmt_CL);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_DR_D2:
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_DATA2);
            // DD Mux - Data N
            muxData->SetMuxData(Mux_LVM_N, Fmt_DD);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_CL);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_DR_D3:
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_DATA3);
            // DD Mux - Data O
            muxData->SetMuxData(Mux_LVM_O, Fmt_DD);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_CL);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_DR_D_IFON: // used in mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_DATA);
            // DD Mux - Data M
            muxData->SetMuxData(Mux_LVM_M, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_M, Fmt_CL);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_DR_DNOT:
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_DATANOT);
            // DD Mux - Data M - true for inverted data
            muxData->SetMuxData(Mux_LVM_M, Fmt_DD, true);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_M, Fmt_CL, true);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_DR_D2_NOT:
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_DATANOT2);
            // DD Mux - Data N - true for inverted data
            muxData->SetMuxData(Mux_LVM_N, Fmt_DD, true);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_CL, true);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_DR_D3_NOT:
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_DATANOT3);
            // DD Mux - Data O - true for inverted data
            muxData->SetMuxData(Mux_LVM_O, Fmt_DD, true);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_CL, true);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_DR_DNOT_IFON: // used in mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_DATANOT);
            // DD Mux - Data M - true for inverted data
            muxData->SetMuxData(Mux_LVM_M, Fmt_DD, true);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_M, Fmt_CL, true);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_DR_OFF:
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_OFF);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_H, Fmt_DZ);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_H, Fmt_CL);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_DR_P:
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_ON);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_PREV, Fmt_CL);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_D96_DR_D_OFF_LVM_M: // DriveData/DriveOff event for mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_D_OFF_LVM_M);
            // DD Mux
            muxData->SetMuxData(Mux_LVM_M, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_DZ);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_M, Fmt_CL);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_D96_DR_DNOT_OFF_LVM_M: // DriveDataNot/DriveOff event for mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_DNOT_OFF_LVM_M);
            // DD Mux - Data M - true for inverted data
            muxData->SetMuxData(Mux_LVM_M, Fmt_DD, true);
            // DZ Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_DZ);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_M, Fmt_CL, true);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_D96_DR_IO: // FLR_LVM_HIZ event for mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_DRIVE_LVN_ONOFF);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_DZ);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_CL);
            // Drive
            muxData->SetMuxData(Mux_H, Fmt_DE);
            // Direction
            muxData->SetDrive();
            break;
        case UTL_D96_CP_D_IGF_LVM_O: // FLR_ELVN_MLO (CompareData/CloseData) event for mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_DATA);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux - Data M for strobe
            muxData->SetMuxData(Mux_LVM_M, Fmt_HC);
            // LC Mux - Data M for strobe
            muxData->SetMuxData(Mux_LVM_M, Fmt_LC);
            // FF Mux - Data M for strobe
            muxData->SetMuxData(Mux_LVM_M, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_IF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_M, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_D96_CP_DNOT_IGF_LVM_O: // FLR_ELV_P (CompareDataNot/CloseDataNot) event for mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_DATANOT);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux - Data M for strobe - true for inverted data
            muxData->SetMuxData(Mux_LVM_M, Fmt_HC, true);
            // LC Mux - Data M for strobe - true for inverted data
            muxData->SetMuxData(Mux_LVM_M, Fmt_LC, true);
            // FF Mux - Data M for strobe - true for inverted data
            muxData->SetMuxData(Mux_LVM_M, Fmt_FF, true);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_IF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // Cal Mux - true for inverted data
            muxData->SetMuxData(Mux_LVM_M, Fmt_CL, true);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_D96_CP_F_IGF_LVM_O: // FLR_ESRC1 (CompareFloat/CloseFloat) event for mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_FLOAT);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // LC Mux
            muxData->SetMuxData(Mux_H, Fmt_LC);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // FF Mux
            muxData->SetMuxData(Mux_L, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_H, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_D96_CP_FNOT_IGF_LVM_O: // FLR_ESRC2 (CompareValid/CloseValid) event for mode 1 wf comp
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_VALID);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux
            muxData->SetMuxData(Mux_H, Fmt_HC);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // FF Mux
            muxData->SetMuxData(Mux_H, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_H, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_CP_D:
        case UTL_CP_CLOSE_D: // FLR_ELV_M (CompareData/CloseData) event for mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_DATA);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux - Data 0 for strobe
            muxData->SetMuxData(Mux_LVM_O, Fmt_HC);
            // LC Mux - Data 0 for strobe
            muxData->SetMuxData(Mux_LVM_O, Fmt_LC);
            // FF Mux - Data 0 for strobe
            muxData->SetMuxData(Mux_LVM_O, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_IF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_CP_DNOT: // FLR_ELV_M_ (CompareDataNot/CloseData) event for mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_DATANOT);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux - Data 0 for strobe - true for inverted data
            muxData->SetMuxData(Mux_LVM_O, Fmt_HC, true);
            // LC Mux - Data 0 for strobe - true for inverted data
            muxData->SetMuxData(Mux_LVM_O, Fmt_LC, true);
            // FF Mux - Data 0 for strobe
            muxData->SetMuxData(Mux_LVM_O, Fmt_FF, true);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_IF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_CP_D2: // FLR_ELV_N (CompareData2/CloseData2) event for mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_DATA2);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux - Data N for strobe
            muxData->SetMuxData(Mux_LVM_N, Fmt_HC);
            // LC Mux - Data N for strobe
            muxData->SetMuxData(Mux_LVM_N, Fmt_LC);
            // FF Mux - Data N for strobe
            muxData->SetMuxData(Mux_LVM_N, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_IF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // Cal Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_CP_D2_NOT: // FLR_ELV_N_ (CompareData2Not/CloseData2Not) event for mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_DATANOT2);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux - Data N for strobe - true for inverted data
            muxData->SetMuxData(Mux_LVM_N, Fmt_HC, true);
            // LC Mux - Data N for strobe - true for inverted data
            muxData->SetMuxData(Mux_LVM_N, Fmt_LC, true);
            // FF Mux - Data N for strobe
            muxData->SetMuxData(Mux_LVM_N, Fmt_FF, true);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_IF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // Cal Mux - true for inverted data
            muxData->SetMuxData(Mux_LVM_N, Fmt_CL, true);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_D96_CP_D_FV_LVM_M:
            // FLR_ESRC1_ (CompareFloat/CompareValid) event for mode 1 wf compile
            //   Data M determines if float (M=0) or valid (M=1)
            //        Float      Valid
            //  HC      L          H
            //  LC      H          L
            //  FF      L          H
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_FV_DATA);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux - Data M for strobe
            muxData->SetMuxData(Mux_LVM_M, Fmt_HC);
            // LC Mux Data M for strobe inverted
            muxData->SetMuxData(Mux_LVM_M, Fmt_LC, true);
            // FF Mux - Data M for strobe
            muxData->SetMuxData(Mux_LVM_M, Fmt_FF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_H, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_D96_CP_D2_FV_LVM_N:
            // FLR_ESRC2_ (CompareFloatD2/CompareValidD2) event for mode 1 wf compile
            //   Data N determines if float (N=0) or valid (N=1)
            //        Float      Valid
            //  HC      L          H
            //  LC      H          L
            //  FF      L          H
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_FV_DATA2);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux - Data N for strobe
            muxData->SetMuxData(Mux_LVM_N, Fmt_HC);
            // LC Mux Data N for strobe inverted
            muxData->SetMuxData(Mux_LVM_N, Fmt_LC, true);
            // FF Mux - Data N for strobe
            muxData->SetMuxData(Mux_LVM_N, Fmt_FF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_H, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_D96_CP_H_IGF_LVM_O: // FLR_EDG_N (CompareHigh/CloseHigh) event for mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_HIGH);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux
            muxData->SetMuxData(Mux_H, Fmt_HC);
            // FF Mux
            muxData->SetMuxData(Mux_H, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_IF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // Cal Mux
            muxData->SetMuxData(Mux_H, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_CP_H:
        case UTL_CP_CLOSE_H:  // FLR_EH
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_HIGH);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux
            muxData->SetMuxData(Mux_H, Fmt_HC);
            // FF Mux
            muxData->SetMuxData(Mux_H, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_IF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // Cal Mux
            muxData->SetMuxData(Mux_H, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_D96_CP_L_IGF_LVM_O: // FLR_EDG_O (CompareLow/CloseLow) event for mode 1 wf compile
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_LOW);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // LC Mux
            muxData->SetMuxData(Mux_L, Fmt_LC);
            // FF Mux
            muxData->SetMuxData(Mux_L, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_O, Fmt_IF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_CP_L:
        case UTL_CP_CLOSE_L:  // FLR_EL
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_LOW);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // LC Mux
            muxData->SetMuxData(Mux_L, Fmt_LC);
            // FF Mux
            muxData->SetMuxData(Mux_L, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_IF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_CP_H_IF1:  // FLR_EDG_M
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_HIGH);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux
            muxData->SetMuxData(Mux_H, Fmt_HC);
            // FF Mux
            muxData->SetMuxData(Mux_H, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_L, Fmt_IF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // Cal Mux
            muxData->SetMuxData(Mux_H, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_CP_L_IF0:  // FLR_EDG_M_
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_LOW);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // LC Mux
            muxData->SetMuxData(Mux_L, Fmt_LC);
            // FF Mux
            muxData->SetMuxData(Mux_L, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_L, Fmt_IF);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_CP_F:
        case UTL_CP_CLOSE_F:  // FLR_EM
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_FLOAT);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // LC Mux
            muxData->SetMuxData(Mux_H, Fmt_LC);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // FF Mux
            muxData->SetMuxData(Mux_L, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_H, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_CP_FNOT:
        case UTL_CP_CLOSE_FNOT:  // FLR_EV
            // Name
            muxData->SetName(DMD_EVENT_COMPARE_VALID);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // HC Mux
            muxData->SetMuxData(Mux_H, Fmt_HC);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // FF Mux
            muxData->SetMuxData(Mux_H, Fmt_FF);
            // IGF Mux
            muxData->SetMuxData(Mux_LVM_N, Fmt_IF);
            // Cal Mux
            muxData->SetMuxData(Mux_H, Fmt_CL);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_CP_OPEN_H:  // FLR_EADDR_M_
        case UTL_CP_OPEN_L:  // FLR_EADDR_N_
        case UTL_CP_OPEN_D:  // FLR_OW
        case UTL_CP_OPEN_D2: // FLR_EDG_N_
        case UTL_CP_OPEN_F:  // FLR_EDG_O_
        case UTL_CP_OPEN_FNOT:  // FLR_EDG_P_
            // Name
            if (type == UTL_CP_OPEN_H)
                muxData->SetName(DMD_EVENT_COMPARE_OPENWINDOW_H);
            else if (type == UTL_CP_OPEN_L)
                muxData->SetName(DMD_EVENT_COMPARE_OPENWINDOW_L);
            else if (type == UTL_CP_OPEN_D)
                muxData->SetName(DMD_EVENT_COMPARE_OPENWINDOW_D);
            else if (type == UTL_CP_OPEN_D2)
                muxData->SetName(DMD_EVENT_COMPARE_OPENWINDOW_D2);
            else if (type == UTL_CP_OPEN_F)
                muxData->SetName(DMD_EVENT_COMPARE_OPENWINDOW_F);
            else if (type == UTL_CP_OPEN_FNOT)
                muxData->SetName(DMD_EVENT_COMPARE_OPENWINDOW_V);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // OW Mux
            muxData->SetMuxData(Mux_H, Fmt_OW);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Direction
            muxData->SetStrobe();
            break;
        case UTL_XCARE:  // FLR_DC
            // Name
            muxData->SetName(DMD_EVENT_NO_ACTION);
            // DD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DD);
            // DZ Mux
            muxData->SetMuxData(Mux_PREV, Fmt_DZ);
            // MD Mux
            muxData->SetMuxData(Mux_PREV, Fmt_MD);
            // CW Mux
            muxData->SetMuxData(Mux_H, Fmt_CW);
            // IGF Mux
            muxData->SetMuxData(Mux_H, Fmt_IF);
            // Direction
            muxData->SetDrive();
            // Disable Edge
            muxData->SetDisable();
            break;
        default:
            // do nothing
            break;
    }
    int loc(0);
    // HELP - Query Format manager here to get unique location (0-63)?
    DMD_FmtLogicRamManager::Instance()->AddMuxData(muxData, loc);
    muxData->SetFsetData((csc::UINT08) loc);
    return muxData;
}

DMD_PeriodData * DMD_WFCompiler::GetPeriodData(int id) {
  for (DMD_PeriodList::iterator pItr = _perList.begin(); pItr != _perList.end(); ++pItr) {
    if ((*pItr)->GetId() == id)
      return (*pItr);
  }
  // otherwise
  return NULL;
}

unsigned char DMD_WFCompiler::GetPortData(int pData, DMD_WFCellType cDir) {
  unsigned char data(0);
    // process all port data based on cell direction and pattern data
  // 0/1: output low and high, 2/3: mask, 4/5: single cycle I/O low and high, 6/7: input low and high
  switch (cDir) {
    // Port data bits O, N, M (M being the least significant bit)
  case DMD_INPUTCELL:
    // using port M data for drive
    if (pData % 2) // high
      data = 0x1;
    else
      data = 0x0;
    break;
  case DMD_OUTPUTCELL:
    // using port O for compare
    if (pData % 2) // high
      data = 0x4;
    else
      // low
      data = 0x0;
    break;
  case DMD_BIDIRECTCELL:
    // using port M for drive, port O for compare
    if (pData % 2) // high
      data = 0x5;
    else
      // low
      data = 0x0;
    break;
  case DMD_MASKCELL:
    // using port N for mask
    data = 0x7;
    break;
  default:
    data = pData; // don't care
    break;
  }
  // return
  return data;
}

unsigned char DMD_WFCompiler::GetPortDataForMode1(int pData, DMD_WFCellType cDir, int dataBitsUsed) {
    unsigned char data(0);
    // process all port data based on cell direction and pattern data
    static unsigned char DMD_LVM_M_HIGH(0x1);
    static unsigned char DMD_LVM_N_HIGH(0x2);
    static unsigned char DMD_LVM_O_HIGH(0x4);
    static unsigned char DMD_LVM_M_LOW(0x0);
    static unsigned char DMD_LVM_N_LOW(0x0);
    static unsigned char DMD_LVM_O_LOW(0x0);
    switch (cDir) {
        // Port data bits O, N, M (M being the least significant bit)
        //   For WF Compression: M is for Drive Data, N is for Drive HiZ, O is to Mask
        //   For Datawave (dataBitsUsed > 1):
        //     Input Only: M is for Drive D1, N is for Drive D2, O is for Drive D3
        //     Output Only: M is for Compare D1, N is for Compare D2, O is to Mask

        case DMD_INPUTCELL:
            if (dataBitsUsed > 1) {
                // using up to all three data ports for drive.
                data = (pData & 0x07);
            }
            else {
                // using port M data for drive
                if (pData & 0x01) // high
                    data = (DMD_LVM_O_HIGH | DMD_LVM_N_LOW | DMD_LVM_M_HIGH); // 0x5
                else
                    data = (DMD_LVM_O_HIGH | DMD_LVM_N_LOW | DMD_LVM_M_LOW); // 0x4;
            }
            break;
        case DMD_OUTPUTCELL:
            if (dataBitsUsed > 1) {
                // using port M for CP_D1, N for CP_D2, O to mask
                data = (DMD_LVM_O_LOW | (pData & 0x03));
            }
            else {
                // using port M for compare, N for HiZ, port O to mask
                if (pData & 0x01) // high
                    data = (DMD_LVM_O_LOW | DMD_LVM_N_HIGH | DMD_LVM_M_HIGH); // 0x3;
                else
                    // low
                    data = (DMD_LVM_O_LOW | DMD_LVM_N_HIGH | DMD_LVM_M_LOW); // 0x2;
            }
            break;
        case DMD_BIDIRECTCELL:
            // using port M for drive & compare
            if (pData & 0x01) // high
                data = (DMD_LVM_O_LOW | DMD_LVM_N_LOW | DMD_LVM_M_HIGH); // 0x1;
            else
                // low
                data = (DMD_LVM_O_LOW | DMD_LVM_N_LOW | DMD_LVM_M_LOW); // 0x0;
            break;
        case DMD_MASKCELL:
            // using port O for mask
            if (pData & 0x01) // high
                data = (DMD_LVM_O_HIGH | DMD_LVM_N_HIGH | DMD_LVM_M_HIGH); // 0x7
            else
                data = (DMD_LVM_O_HIGH | DMD_LVM_N_HIGH | DMD_LVM_M_HIGH); // 0x7
            break;
        default:
            data = pData; // don't care
            break;
    }
    // return
    return data;
}

int DMD_WFCompiler::GetWFCGroupId(const StringS & wfcGrpName) const {
  for (DMD_PeriodList::const_iterator pItr = _perList.begin(); pItr != _perList.end(); ++pItr) {
    if ((*pItr)->GetName() == wfcGrpName) { // period name == wfcgroup name
      return (*pItr)->GetId(); // period id == wfcgroup index
    }
  }  // otherwise
  return -1;
}

// return a TG index (0-3) for a given pin
int DMD_WFCompiler::GetAvailableDriveGenerator(int pinIdx) {
    if (IsValidPin(pinIdx)) {
        DMD_PerPinTGData &tgData(*_perpinTGSetup[pinIdx]);
        for (int tgIdx = 0; tgIdx < DMD_NUM_TGS; ++tgIdx) {
            // first come first serve for drives
            if (!tgData.IsTGUsed(tgIdx)) {
                // mark tg used
                tgData.SetTGUsed(tgIdx);
                return tgIdx;
            }
        } // all tgs
    } // valid pin
    // otherwise
    return -1;
}

// return a TG index (0-3) for a given pin
int DMD_WFCompiler::GetAvailableCompareGenerator(int pinIdx, bool isValid) {
    DMD_OMNI_TG_STATE lookupState = isValid ? TG_VALID : TG_SEPARATE_HC_LC;
    if (IsValidPin(pinIdx)) {
        DMD_PerPinTGData &tgData(*_perpinTGSetup[pinIdx]);
//        cout << "      TG's:  ";
//        for (int tgIdx = 0; tgIdx < DMD_NUM_TGS; ++tgIdx) {
//            cout << "Tg (" << tgIdx << ") - Used: " << tgData.IsTGUsed(tgIdx) << ", TgState: " << tgData.GetTGState(tgIdx) << ".  ";
//        }
//        cout << endl;
        for (int tgIdx = 0; tgIdx < DMD_NUM_TGS; ++tgIdx) {
            if (!tgData.IsTGUsed(tgIdx) && (tgData.GetTGState(tgIdx) == lookupState)) {
                // mark tg used
                tgData.SetTGUsed(tgIdx);
                return tgIdx;
            }
        } // all tgs
        // no dedicated tg found - look for unused slots but make sure that it is 'unmarked'
        for (int tgIdx = DMD_NUM_TGS - 1; tgIdx >= 0; --tgIdx) {
            if (!tgData.IsTGUsed(tgIdx) && (tgData.GetTGState(tgIdx) == TG_NORM)) {
                // mark tg used
                tgData.SetTGState(tgIdx, lookupState);
                tgData.SetTGUsed(tgIdx);
                return tgIdx;
            }
        } // all tgs
    } // valid pin
    // otherwise
    return -1;
}

DMD_WFReservedTgType DMD_WFCompiler::GetReservedTgSummary(int pinIdx) {
    int tgSum = 0;
    if (IsValidPin(pinIdx)) {
        DMD_PerPinTGData &tgData(*_perpinTGSetup[pinIdx]);
        for (int tgIdx = 0; tgIdx < DMD_NUM_TGS; ++tgIdx) {
            tgSum |= (int)(tgData.GetTGState(tgIdx));
        } // all tgs
    }
    return (DMD_WFReservedTgType)tgSum;
}

bool DMD_WFCompiler::ProcessAllCompareEvents (UTLWFCompilerSupport &parent,
                                              const UTLCCellSupport &ccell,
                                              int pinIdx,
                                              int aliasData,
                                              DMD_CellData * cellData,
                                              bool mergedOnOffEdge,
                                              bool deferDrvEvents) {

    bool status = true;
    bool process_compares = false;
    int num_cells = parent.GetNumCCells(pinIdx);
    for (int cIdx = 0; cIdx < num_cells; ++cIdx) {
        const UTLCCellSupport &cCell = parent.GetCompositeCell(pinIdx, cIdx);
        if (cCell.GetWFCGroupIndex() != ccell.GetWFCGroupIndex())
            continue;
        UTLCCellSupport::UCellAliasInfoStruct alias_info = cCell.GetAliasInfo();
        UTLCCellSupport::UCellAliasDirEnum aliasDir = alias_info.AliasDirection;
        if ((aliasDir == UTLCCellSupport::AM_DIR_OUTPUT) || (aliasDir == UTLCCellSupport::AM_DIR_MASK) || (aliasDir == UTLCCellSupport::AM_DIR_BOTH))
            process_compares = true;
    }
    if (process_compares == false) {
        return status;
    }

    int num_events(0);
    // loop through all events
    DMD_WfInfoList wfInfo;
    num_events = ccell.GetWaveformInfo(UTL_CompareWFType, wfInfo);
    int deferredEventIndex = 0;
    for (int eIdx = 1; eIdx < num_events; ++eIdx) {
        // Get the TG assignment
        DMD_StateTypeExpressionPair evtPair = wfInfo[eIdx];
        DMD_StateTypeExpressionPair previousEvtPair = wfInfo[eIdx - 1];
        UTL_StateType evt = evtPair.first;
        UTL_StateType previousEvt = previousEvtPair.first;
//        cout << "  Process event: " << evt;
        if (evt == UTL_DR_OFF) {
            if (mergedOnOffEdge) {
//                cout << "    MergedOnOffEdge.  Continue to the next event" << endl;
                continue; // This will be processed with the drive events.  Move to next event
            }
            if (deferDrvEvents) {
                // Defer the UTL_DR_OFF until all the other events are processed
//                cout << endl;
//                cout << "    Defer this event to the end of all other events" << endl;
                deferredEventIndex = eIdx;
                continue; // move to next event
            }
        }
        int tgIndex = GetMode1TGAssignment(pinIdx, evt, previousEvt, aliasData);
//        cout << ", Assigned TG: " << tgIndex << endl;
        if (tgIndex == -1) {
            ostringstream errStr;
            errStr << "Error on Compare waveform in '" << ccell.GetWFCellName() << "' used in Pattern Setup '" << parent.GetParentName() 
                   << " for Pin'" << DMD_GetPinNameFromPgid(pinIdx) << "' ";
            errStr << " Total number of waveform edges on drive and compare waveforms exceeds the hardware limit of " << DMD_NUM_TGS << " for DPIN96.";
            // report (EUT - Reduce)
            UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
            status = false;
            continue;
        }
        // get timing expression
        const UTL::Expression &expr = evtPair.second;
        int exprHandle = GetLocalExprHandle(parent, expr, ccell.GetWFRowId(), eIdx, UTL_CompareWFType);
        // add event expression
        cellData->SetTsetExpr(tgIndex, parent.GetLocalExpression(exprHandle));
        // convert statetype to hw state
        DMD_FmtMuxData *mData = StateTypeToMuxData(evt, true, previousEvt, aliasData);
        // add to cell data
        cellData->AddFmtMuxData(tgIndex, mData);
    } // all compare events
    if ((status == true) && ( (deferredEventIndex > 0) && (deferredEventIndex <= DMD_NUM_TGS) )) {
        // Now process the drive event that was deferred.
        DMD_StateTypeExpressionPair evtPair = wfInfo[deferredEventIndex];
        DMD_StateTypeExpressionPair previousEvtPair = wfInfo[deferredEventIndex - 1];
        UTL_StateType evt = evtPair.first;
        UTL_StateType previousEvt = previousEvtPair.first;
//        cout << "  Process deferred event: " << evt;
        int tgIndex = GetMode1TGAssignment(pinIdx, evt, previousEvt, aliasData);
//        cout << ", Assigned TG: " << tgIndex << endl;
        if (tgIndex == -1) {
            ostringstream errStr;
            errStr << "Error on Compare waveform in '" << ccell.GetWFCellName() << "' used in Pattern Setup '" << parent.GetParentName() 
                   << " for Pin'" << DMD_GetPinNameFromPgid(pinIdx) << "' ";
            errStr << " Total number of waveform edges on drive and compare waveforms exceeds the hardware limit of " << DMD_NUM_TGS << " for DPIN96.";
            // report
            UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
            status = false;
            return status;
        }
        // get timing expression
        const UTL::Expression &expr = evtPair.second;
        int exprHandle = GetLocalExprHandle(parent, expr, ccell.GetWFRowId(), deferredEventIndex, UTL_CompareWFType);
        // add event expression
        cellData->SetTsetExpr(tgIndex, parent.GetLocalExpression(exprHandle));
        // convert statetype to hw state
        DMD_FmtMuxData *mData = StateTypeToMuxData(evt, true, previousEvt, aliasData);
        // add to cell data
        cellData->AddFmtMuxData(tgIndex, mData);
    } // if (deferredEventIndex > 0)
    return status;
}

bool DMD_WFCompiler::ProcessAllDriveEvents (UTLWFCompilerSupport &parent,
                                            const UTLCCellSupport &ccell,
                                            int pinIdx,
                                            DMD_CellData * cellData,
                                            bool mergedDriveDataDriveOffEdge,
                                            DMD_WFAliasGroupCellType ioType) {

    bool status = true;
    bool process_drives = false;
    int num_cells = parent.GetNumCCells(pinIdx);
    for (int cIdx = 0; cIdx < num_cells; ++cIdx) {
        const UTLCCellSupport &cCell = parent.GetCompositeCell(pinIdx, cIdx);
        if (cCell.GetWFCGroupIndex() != ccell.GetWFCGroupIndex())
            continue;
        UTLCCellSupport::UCellAliasInfoStruct alias_info = cCell.GetAliasInfo();
        UTLCCellSupport::UCellAliasDirEnum aliasDir = alias_info.AliasDirection;
        if ((aliasDir == UTLCCellSupport::AM_DIR_INPUT) || (aliasDir == UTLCCellSupport::AM_DIR_MASK) || (aliasDir == UTLCCellSupport::AM_DIR_BOTH))
            process_drives = true;
    }
    if (process_drives == false) {
        return status;
    }

    const char * expr1Name(NULL), *expr2Name(NULL);
    int num_events(0);
    // loop through all events
    DMD_WfInfoList wfInfo;
    num_events = ccell.GetWaveformInfo(UTL_DriveWFType, wfInfo);

    // Look for a user waveform definition of:
    // Entry State, DriveOn, DriveData, ... <remaining-edges>
    // If found, compress the DriveOn and the DriveData edge into a single TG / single event
    bool compress_on_and_data = false;
    if (num_events >= 3) {
        DMD_StateTypeExpressionPair firstEvtPair = wfInfo[1];
        UTL_StateType firstEvt = firstEvtPair.first;
        if (firstEvt == UTL_DR_P) {
            DMD_StateTypeExpressionPair secondEvtPair = wfInfo[2];
            UTL_StateType secondEvt = secondEvtPair.first;
            if ((secondEvt == UTL_DR_D) || (secondEvt == UTL_DR_DNOT)) {
                const UTL::Expression &firstExpr = firstEvtPair.second;
                const UTL::Expression &secondExpr = secondEvtPair.second;
                if (firstExpr.SameComposition(secondExpr) == true) {
                    compress_on_and_data = true;
                }
            }
        }
    }

    for (int eIdx = 1; eIdx < num_events; ++eIdx) {

	if ((compress_on_and_data == true) && (eIdx == 1)) {
	    // This is the DriveOn event which will be combined with the DriveData event; hence this edge will not be resolved
	    continue;
	}

        // get timing expression
        DMD_StateTypeExpressionPair evtPair = wfInfo[eIdx];
        const UTL::Expression &expr = evtPair.second;
        UTL_StateType evt = evtPair.first;
        int tgIndex = GetMode1TGAssignment(pinIdx, evt);
        if (tgIndex == -1) {
            ostringstream errStr;
            errStr << "Error on Drive waveform in '" << ccell.GetWFCellName() << "' used in Pattern Setup '" << parent.GetParentName() 
                   << " for Pin'" << DMD_GetPinNameFromPgid(pinIdx) << "' ";
            errStr << " Total number of waveform edges on drive and compare waveforms exceeds the hardware limit of " << DMD_NUM_TGS << " for DPIN96.";
            // report (EUT - Reduce)
            UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
            status = false;
            continue;
        }

	if ((compress_on_and_data == true) && (eIdx == 2)) {
	    // This is the DriveData event that will be compiled to both 1) driver-on, and 2) drive-to-pattern-data
	    int exprHandle = GetLocalExprHandle(parent, expr, ccell.GetWFRowId(), eIdx, UTL_DriveWFType);
	    cellData->SetTsetExpr(tgIndex, parent.GetLocalExpression(exprHandle));
            bool isMultiWaveform = (ioType == DMD_ALIAS_GROUP_BIDIRECT) ? true : false;
	    DMD_FmtMuxData *mData = StateTypeToMuxData(evt, isMultiWaveform, true);
	    cellData->AddFmtMuxData(tgIndex, mData);
	    continue;
	}

        int exprHandle = GetLocalExprHandle(parent, expr, ccell.GetWFRowId(), eIdx, UTL_DriveWFType);
        // add event expression
        cellData->SetTsetExpr(tgIndex, parent.GetLocalExpression(exprHandle));
        // convert statetype to hw state
        bool compressWf = true;
        if (  (eIdx == 1) && // First event
             ((evt == UTL_DR_D) || (evt == UTL_DR_DNOT)) ) { // DriveData or DriveDataNot
            // As noted in SPR148944, if the Drive entry state is
            //   either Off or Unknown Previous, we need to force
            //   an IO state with the first Data or DataNot event
            DMD_StateTypeExpressionPair entryEvtPair = wfInfo[0]; // Entry state
            UTL_StateType entryEvt = entryEvtPair.first;
            if (((entryEvt == UTL_DR_OFF) || (entryEvt == UTL_XCARE)) && // Entry is Off or Unknown
                    !mergedDriveDataDriveOffEdge) {
                // We want to make sure that we turn on the drive from a HiZ state
                compressWf = false;
            }
        }
        if ( (eIdx == (num_events - 1)) && // Last Event
             (evt == UTL_DR_OFF) && !mergedDriveDataDriveOffEdge ) {
            // We want to make sure that we turn off the drive.
            compressWf = false;
        }
        DMD_FmtMuxData *mData = StateTypeToMuxData(evt, compressWf, mergedDriveDataDriveOffEdge);
        cellData->AddFmtMuxData(tgIndex, mData);
    } // all events
    return status;
}

int DMD_WFCompiler::GetMode1TGAssignment(int pinIdx, UTL_StateType evt) {
    return GetMode1TGAssignment (pinIdx, evt, UTL_NO_STATE, 0);
}

// mode 1 generator assignment
int DMD_WFCompiler::GetMode1TGAssignment(int pinIdx, UTL_StateType evt, UTL_StateType previousEvt, int aliasData) {
    // Supported waveforms:
    // On, Off, DriveData, CompareData (NRZ / Strobe, separate timing on I/O edge)
    // On/Off, DriveData, CompareData (NRZ / Strobe) **
    // On/Off, DriveData, DriveLow, CompareData (RZ / Strobe) **
    // On/Off, DriveData, DriveHigh, CompareData (RO / Strobe) **
    // On/Off, DriveData, CompareData, CompareClose (NRZ / Window) **
    // On,Off, DriveData, CompareFloat (NRZ / Strobe, separate timing on I/O edge)
    // On/Off, DriveData, CompareFloat (NRZ / Strobe) **
    // On/Off, DriveData, DriveLow, CompareFloat (RZ / Strobe) **
    // On/Off, DriveData, DriveHigh, CompareFloat (RO / Strobe) **
    // On/Off, DriveData, CompareFloat, CompareClose (NRZ / Window) **
    // On,Off, DriveData, CompareValid (NRZ / Strobe, separate timing on I/O edge)
    // On/Off, DriveData, CompareValid (NRZ / Strobe) **
    // On/Off, DriveData, DriveLow, CompareValid (RZ / Strobe) **
    // On/Off, DriveData, DriveHigh, CompareValid (RO / Strobe) **
    // On/Off, DriveData, CompareValid, CompareClose (NRZ / Window) **
    int tgIdx(-1);
    // UDIG WF Formats
    // On/Off, Data, Return, Compare
    // On/Off, Data, OpenWindow, CloseWindow
    // OnData/Off, Unused, Return, Compare
    // OnData/Off, Unused, OpenWindow, CloseWindow
    if (IsValidPin(pinIdx)) {
        DMD_PerPinTGData &tgData(*_perpinTGSetup[pinIdx]);
        DMD_WFAliasDataUsageEventType aliasDataEvt = getAliasDataEvent(aliasData);
        switch (evt) {
            case UTL_DR_H:
            case UTL_DR_L:
                tgIdx = GetAvailableDriveGenerator(pinIdx);
                break;
            case UTL_DR_D:
            case UTL_DR_DNOT:
            case UTL_DR_D2:
            case UTL_DR_D2_NOT:
            case UTL_DR_D3:
            case UTL_DR_D3_NOT:
                tgIdx = GetAvailableDriveGenerator(pinIdx);
                break;
            case UTL_XCARE:
            case UTL_DR_P:
            case UTL_DR_OFF: // HiZ on LVM_N
                tgIdx = GetAvailableDriveGenerator(pinIdx);
                break;
            case UTL_CP_D:
            case UTL_CP_D2:
                // CP_D and CP_D2 will be used for data driven CompareFloat and CompareValid
                if ((aliasDataEvt == DMD_ALIAS_DATA_MASK_EVENT) || (aliasDataEvt == DMD_ALIAS_DATA_CP_D_EVENT)) {
                    // This is a normal CompareData/CloseData event
                    tgIdx = GetAvailableCompareGenerator(pinIdx, false);
                }
                else if (aliasDataEvt != DMD_ALIAS_DATA_UNKNOWN_EVENT) {
                    // This is a Float/Valid event
                    tgIdx = GetAvailableCompareGenerator(pinIdx, true);
                }
                break;
            case UTL_CP_CLOSE_D:
                // Need to account for the generic CP_CLOSE_D being used for CLOSE_F and CLOSE_FNOT
                if ((previousEvt == UTL_CP_OPEN_F) || (previousEvt == UTL_CP_OPEN_FNOT)) {
                    tgIdx = GetAvailableCompareGenerator(pinIdx, true);
                }
                else {
                    tgIdx = GetAvailableCompareGenerator(pinIdx, false);
                }
                break;
            case UTL_CP_DNOT:
            case UTL_CP_D2_NOT:
            case UTL_CP_H:
            case UTL_CP_L:
            case UTL_CP_CLOSE_H:
            case UTL_CP_CLOSE_L:
            case UTL_CP_OPEN_H:
            case UTL_CP_OPEN_L:
            case UTL_CP_OPEN_D:
            case UTL_CP_OPEN_D2:
                tgIdx = GetAvailableCompareGenerator(pinIdx, false);
                break;
            case UTL_CP_F:
            case UTL_CP_FNOT:
            case UTL_CP_OPEN_F:
            case UTL_CP_OPEN_FNOT:
            case UTL_CP_CLOSE_F:
            case UTL_CP_CLOSE_FNOT:
                tgIdx = GetAvailableCompareGenerator(pinIdx, true);
                break;
            default:
                // unknown event
                tgIdx = -1;
                break;
        } // event

        if (tgIdx != -1) {
            // mark it used
            tgData.SetTGUsed(tgIdx);
        }
        return tgIdx;
    } // valid pin
    // otherwise
    return -1;
}

// return unused TG indexes (0-3) for a given pin
void DMD_WFCompiler::GetUnusedGeneratorIndexes(int pinIdx, std::vector <int> &unUsed) {
    if (IsValidPin(pinIdx)) {
        DMD_PerPinTGData &tgData(*_perpinTGSetup[pinIdx]);
        for (int tgIdx = 0; tgIdx < DMD_NUM_TGS; ++tgIdx) {
            // look for unused barrels
            if (!tgData.IsTGUsed(tgIdx)) {
                unUsed.push_back(tgIdx);
            }
        } // all tgs
    } // valid pin
}

// clear TG used flag of the pin (exclusive for cell usage)
void DMD_WFCompiler::ResetCompareGeneratorUsage(int pinIdx) {
  if (IsValidPin(pinIdx)) {
    DMD_PerPinTGData &tgData(*_perpinTGSetup[pinIdx]);
    for (int tgIdx = 0; tgIdx < DMD_NUM_TGS; ++tgIdx) {
      // clear the flag
      tgData.ResetTGUsed(tgIdx);
    }
  }
}

#define DMD_MAX_NUM_DATA_BITS 3
#define DMD_MAX_NUM_BITS_OUTPUT 2
#define DMD_MAX_NUM_BITS_BIDIR 1
bool DMD_WFCompiler::ResolveValidation(UTLWFCompilerSupport &parent) {
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

    if (_debugPrint) {
        cout << "Validation Resolve of PatternSetup " << parent.GetParentName() << " ..." << endl;
    }

    // global status
    bool gStatus(true);
    bool eStatus(true);

    UTLDigitalSetupSupport digsup(parent.GetID());
    //////
    // Note: this routine is re-written to favor wf compression mode for all cells except scan cells for 16MB instr.
    //////
    PatternGroupLookup &lkTable = GetPatternGroupLookup(parent.GetPatternNameSpace().GetID()); // get lookup table

    // initialize
    _perpinTGSetup.resize(_numPins, NULL);

    // clear old per pin data
    for (DMD_PerPinDataMap::iterator ppItr = _perpinData.begin(); ppItr != _perpinData.end(); ++ppItr) {
        if (ppItr->second)
            delete ppItr->second;
    }
    _perpinData.clear();

    // loop through all pins
    for (int pinIdx = 0; pinIdx < _numPins; ++pinIdx) {
        // proceed only for pins used in the pattern
        if (IsValidPin(pinIdx)) {
            // create pin's tg info.
            _perpinTGSetup[pinIdx] = new DMD_PerPinTGData();
            int maxCmpNorm(0), maxCmpValid(0);
            // validate pin TG setup
            int num_cells = parent.GetNumCCells(pinIdx);
//            if (_debugPrint) {
//                cout << "  Validate pin " << pinIdx << ", number of cells: " << num_cells << endl;
//            }
            // Get the Digital Slice for this pin.  There can only be one.
            UTLDigitalSlice pinDS = parent.GetPinContext(pinIdx);
            int num_groups = parent.GetNumGroups(pinDS);
            std::vector <bool> cellIdxProcessed(num_cells, false);

            std::vector<UTLCCellSupport> cCells;
            std::vector<UTLCCellSupport::UCellAliasInfoStruct> aliasInfo;
            std::vector<int> aliasGroupIdx;

            for (int cIdx = 0; cIdx < num_cells; ++cIdx) {
                const UTLCCellSupport &cCell = parent.GetCompositeCell(pinIdx, cIdx);
                cCells.push_back(cCell);
                aliasInfo.push_back(cCell.GetAliasInfo());
                aliasGroupIdx.push_back(cCell.GetWFCGroupIndex());
            }
            for (int cIdx3 = 0; cIdx3 < num_cells; ++cIdx3) {
                const UTLCCellSupport::UCellAliasInfoStruct &cCellInfo = aliasInfo[cIdx3];
                if (cCellInfo.IsScan) {
                    //std::cout << "Pin " << UTL_GetPinName(pinIdx) << " wfcGrpIdx " <<  aliasGroupIdx[cIdx3] << " aliasGrpId " <<  cCellInfo.AliasGroupId
                    //<< " ScanType Alias " << cCellInfo.Alias << std::endl;
                    bool is_input = (cCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_INPUT) ? true : false;
                    lkTable.SetScanAliasGroup(pinIdx, aliasGroupIdx[cIdx3], cCellInfo.AliasGroupId, is_input, false);
                    _hasDSPorScan = true;
                }
                if (cCellInfo.AliasSource == UTLCCellSupport::AM_SOURCE_DSPSEND) {
                    //std::cout << "Pin " << UTL_GetPinName(pinIdx) << " wfcGrpIdx " <<  aliasGroupIdx[cIdx3] << " aliasGrpId " <<  cCellInfo.AliasGroupId
                    //<< " DSPSend Alias " << cCellInfo.Alias << std::endl;
                    bool is_input = (cCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_INPUT) ? true : false;
                    lkTable.SetScanAliasGroup(pinIdx, aliasGroupIdx[cIdx3], cCellInfo.AliasGroupId, is_input, true);
                    _hasDSPorScan = true;
                }
            }
            for (int cIdx = 0; cIdx < num_cells; ++cIdx) {
                const UTLCCellSupport &cCell = cCells[cIdx];
                const UTLCCellSupport::UCellAliasInfoStruct &cCellInfo = aliasInfo[cIdx];
//                if (_debugPrint) {
//                    cout << "    cIdx = " << cIdx << ", CompositeCell Name -> " << cCell.GetWFCellName() << ", Alias -> " << cCellInfo.Alias;
//                }
//                    cout << endl;
                // Get the number of data bits used for the alias...
                int numDataBits = GetAliasNumDataBits (parent, pinIdx, cCell.GetAlias());
                // Do some error checking on the number of data bits being used.
                if (numDataBits > DMD_MAX_NUM_DATA_BITS) {
                    ostringstream errStr;
                    errStr << "Error resolving Timing waveform '" << cCell.GetWFCellName()
                           << "' used in Pattern Setup '" << parent.GetParentName()
                           << "'.  The Alias '" << cCellInfo.Alias
                           << "' used for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                           << "' exceeds the maximum number of Data bits available for DPIN96 hardware."
                           << "  The maximum number of Data bits available is "
                           << DMD_MAX_NUM_DATA_BITS << ".";
                    // report (EUT - Resolve)
                    UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                    eStatus = false;
                    continue;
                }
                if ((numDataBits > DMD_MAX_NUM_BITS_BIDIR) && (cCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                    ostringstream errStr;
                    errStr << "Error resolving Timing waveform '" << cCell.GetWFCellName()
                           << "' used in Pattern Setup '" << parent.GetParentName()
                           << "'.  The Alias '" << cCellInfo.Alias
                           << "' used for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                           << "' exceeds the maximum number of Data bits available for a Bidirection waveform for DPIN96 hardware."
                           << "  The maximum number of Data bits available is "
                           << DMD_MAX_NUM_BITS_BIDIR << ".";
                    // report (EUT - Resolve)
                    UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                    eStatus = false;
                    continue;
                }
                if ((numDataBits > DMD_MAX_NUM_BITS_OUTPUT) && (cCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT)) {
                    ostringstream errStr;
                    errStr << "Error resolving Timing waveform '" << cCell.GetWFCellName()
                           << "' used in Pattern Setup '" << parent.GetParentName()
                           << "'.  The Alias '" << cCellInfo.Alias
                           << "' used for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                           << "' exceeds the maximum number of Data bits available for an Output waveform for DPIN96 hardware."
                           << "  The maximum number of Data bits available is "
                           << DMD_MAX_NUM_BITS_OUTPUT << ".";
                    // report (EUT - Resolve)
                    UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                    eStatus = false;
                    continue;
                }
                if ((numDataBits > 1) && (cCellInfo.IsScan == true)) {
                    // All the data bits for a scan cell are used.
                    ostringstream errStr;
                    errStr << "Error resolving Timing waveform '" << cCell.GetWFCellName()
                           << "' used in Pattern Setup '" << parent.GetParentName()
                           << "'.  The Alias '" << cCellInfo.Alias
                           << "' used for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                           << "' cannot use multiple Data bits for a scan cell for DPIN96 hardware.";
                    // report
                    UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                    eStatus = false;
                    continue;
                }
                DMD_WFAliasDataUsageEventType aliasDataEvt = getAliasDataEvent (cCellInfo.AliasData);
                if (aliasDataEvt == DMD_ALIAS_DATA_UNKNOWN_EVENT) {
                    // The alias data is not known to us.
                    ostringstream errStr;
                    errStr << "Error resolving Timing waveform '" << cCell.GetWFCellName()
                           << "' used in Pattern Setup '" << parent.GetParentName()
                           << "'.  The Data '" << cCellInfo.AliasData
                           << "' used for Alias '" << cCellInfo.Alias
                           << "' for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                           << "' is not a valid value for DPIN96 hardware.  Valid values are"
                           << " -1, 0..7, 256, 257, 768, 769, 770, 771";
                    // report (EUT - Resolve)
                    UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                    eStatus = false;
                    continue;
                }

//                std::cout << "Pin " << DMD_GetPinNameFromPgid(pinIdx) << " cIdx = " << cIdx << " Scan = " << cCellInfo.IsScan << std::endl;
                // force compression mode on all non-scan cells, and also on scan cells too if the test program
		// does not use 16MB boards.
		bool isScanAliasGroup = lkTable.GetScanOrDSPAliasGroup(pinIdx, aliasGroupIdx[cIdx], cCellInfo.AliasGroupId);
                if (!isScanAliasGroup || !_has16MB) {
                    // lookup perpin data
                    DMD_PerPinDataMap::iterator ppDataItr(_perpinData.find(pinIdx));
                    if (ppDataItr == _perpinData.end()) {
                        // create new entry
                        _perpinData[pinIdx] = new DMD_PerPinData(num_groups);
                    }
                    // Set the alias group IO type
                    DMD_WFAliasGroupCellType scan_dir = lkTable.GetScanDirection(pinIdx, aliasGroupIdx[cIdx], cCellInfo.AliasGroupId);
                    if (scan_dir != DMD_ALIAS_GROUP_INITIAL) {
                        _perpinData[pinIdx]->SetAliasGrpIOType(aliasGroupIdx[cIdx], cCellInfo.AliasGroupId, scan_dir);
                    }
                    DMD_WFAliasGroupCellType dsp_dir = lkTable.GetDSPDirection(pinIdx, aliasGroupIdx[cIdx], cCellInfo.AliasGroupId);
                    if (dsp_dir != DMD_ALIAS_GROUP_INITIAL) {
                        _perpinData[pinIdx]->SetAliasGrpIOType(aliasGroupIdx[cIdx], cCellInfo.AliasGroupId, dsp_dir);
                    }
                    for (int cellIdx = 0; cellIdx < num_cells; ++cellIdx) {
                        const UTLCCellSupport::UCellAliasInfoStruct &lCellInfo = aliasInfo[cellIdx];
                        if ((lCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_INPUT) ||
                            (lCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK) ||
                            (lCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                            _perpinData[pinIdx]->SetAliasGrpIOType(aliasGroupIdx[cellIdx], lCellInfo.AliasGroupId, DMD_ALIAS_GROUP_INPUT);
                        }
                        if ((lCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH) ||
                            (lCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK) ||
                            (lCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT)) { // bidirect, output or mask
                            _perpinData[pinIdx]->SetAliasGrpIOType(aliasGroupIdx[cellIdx], lCellInfo.AliasGroupId, DMD_ALIAS_GROUP_OUTPUT);
                        }
                    }
                    int wfcGrpIdx = aliasGroupIdx[cIdx];
		    if (scan_dir == DMD_ALIAS_GROUP_BIDIRECT) {
			ostringstream errStr;
			errStr << "Unable to resolve the timing definitions for scan pin '" << DMD_GetPinNameFromPgid(pinIdx)
			       << "' for WaveformTable '" << cCells[cIdx].GetWFCellName()
			       << "' in Pattern Sequence '" << parent.GetParentName()
			       << "'.  This pin is programmed as both a scan input pin and output pin which is not supported on DPIN96. ";
			// report
			UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
			eStatus = false;
			continue;
		    }

                    // mark group as bidirectional
                    int wfcGrpID = parent.GetGroup(pinDS, wfcGrpIdx).GetWFTName().GetID();
                    lkTable.SetAliasGroupCompileMode(pinIdx, wfcGrpID, cCellInfo.AliasGroupId, DMD_COMPILE_MULTIWAVEFORM);

                    // Search for the first drive event and the first compare event that can be merged
                    //   into a single event.
//                    cout << "Search for a merged first event" << endl;
                    bool hasDriveOn(false), hasDriveData(false), hasDriveOff(false), hasBoth(false);
                    UTL::Expression driveOnExpr, driveDataExpr, driveOffExpr;
                    for (int cellIdx = 0; cellIdx < num_cells; ++cellIdx) {
                        // get composite cell for the pin
                        const UTLCCellSupport &lcell = cCells[cellIdx];
                        int lGrpIdx = aliasGroupIdx[cellIdx];
                        const UTLCCellSupport::UCellAliasInfoStruct &lCellInfo = aliasInfo[cellIdx];
                        if ((lGrpIdx == wfcGrpIdx) && (lCellInfo.AliasGroupId == cCellInfo.AliasGroupId)) { // matched
                            _perpinData[pinIdx]->AddCellIdToAliasGroup(wfcGrpIdx, cCellInfo.AliasGroupId, cellIdx);
//                            cout << "cellIdx = " << cellIdx << ", Alias -> " << lCellInfo.Alias << ": ";
                            // DriveOn/Off event detection
                            if (cellIdxProcessed[cellIdx] || _perpinData[pinIdx]->AliasGrpHasSameOnOffTiming(wfcGrpIdx, cCellInfo.AliasGroupId)) {
                                // next cell in alias group
//                                cout << "Alias group already has same timing.  Continue to next cell in alias group" << endl;
                                continue;
                            }
#if 0
                            std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfoDbg;
                            // loop through all events
                            cout << "Drive Events -> ";
                            int numEventsDbg = lcell.GetWaveformInfo(UTL_DriveWFType, wfInfoDbg);
                            for (int leIdx = 1; leIdx < numEventsDbg; ++leIdx) {
                                std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfoDbg[leIdx];
                                UTL_StateType evt = evtPair.first;
                                cout << evt << ", ";
                            }
                            cout << "    ";
                            // loop through all events
                            cout << "Compare Events -> ";
                            numEventsDbg = lcell.GetWaveformInfo(UTL_CompareWFType, wfInfoDbg);
                            for (int leIdx = 1; leIdx < numEventsDbg; ++leIdx) {
                                std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfoDbg[leIdx];
                                UTL_StateType evt = evtPair.first;
                                cout << evt << ", ";
                            }
                            cout << endl;
#endif
//                            cout << "Alias '" << cCellInfo.Alias << "', Alias Direction -> " << lCellInfo.AliasDirection << endl;
                            std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                            if ((lCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_INPUT) ||
                                (lCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK) ||
                                (lCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                                if (!hasDriveOn) {
                                    int num_levents = lcell.GetWaveformInfo(UTL_DriveWFType, wfInfo);
                                    // search for On edge
                                    // loop through all events
                                    for (int leIdx = 1; leIdx < num_levents; ++leIdx) {
                                        std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[leIdx];
                                        UTL_StateType evt = evtPair.first;
                                        if ((leIdx == 1) && (evt == UTL_DR_P)) { // On
//                                            cout << "Has DriveOn" << endl;
                                            hasDriveOn = true;
                                            // get timing expression
                                            driveOnExpr = evtPair.second;
                                            break;
                                        }
                                    } // all events
                                } // hasDriveOn
                                if (!hasDriveData) {
                                    int num_levents = lcell.GetWaveformInfo(UTL_DriveWFType, wfInfo);
                                    // search for Data edge
                                    // loop through all events
                                    for (int leIdx = 1; leIdx < num_levents; ++leIdx) {
                                        std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[leIdx];
                                        UTL_StateType evt = evtPair.first;
                                        if ( (leIdx == 1) && ((evt == UTL_DR_D) || (evt == UTL_DR_DNOT)) ) { // Data
//                                            cout << "Has DriveData" << endl;
                                            hasDriveData = true;
                                            // get timing expression
                                            driveDataExpr = evtPair.second;
                                            break;
                                        }
                                    } // all events
                                } // hasDriveData
                            } // AliasDirection
                            if ((lCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH) ||
                                (lCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK) ||
                                (lCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT)) { // bidirect, output or mask
                                if (!hasDriveOff) {
                                    // search for Off edge
                                    int num_levents = lcell.GetWaveformInfo(UTL_CompareWFType, wfInfo);
                                    // loop through all events
                                    for (int leIdx = 1; leIdx < num_levents; ++leIdx) {
                                        std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[leIdx];
                                        UTL_StateType evt = evtPair.first;
                                        if ((leIdx == 1) && (evt == UTL_DR_OFF)) { // Off
//                                            cout << "Has DriveOff" << endl;
                                            hasDriveOff = true;
                                            // get timing expression
                                            driveOffExpr = evtPair.second;
                                            break;
                                        }
                                    } // all events
                                } // !hasDriveOff
                            } // AliasDirection
                            hasBoth = ((hasDriveOff && hasDriveOn) || (hasDriveOff && hasDriveData));
//                            cout << "Resolving - hasBoth -> " << hasBoth << endl;
                            if (hasBoth) { // On/Off detected in alias group
                                if (hasDriveOn) {
//                                    cout << "Has DriveOn/DriveOff" << endl;
                                    // call Mark's routine to determine whether to merge On/Off events or not
                                    bool mergeOnOff = driveOffExpr.SameComposition(driveOnExpr);
                                    if (mergeOnOff) {
                                        // save data
                                        _perpinData[pinIdx]->SetAliasGrpMergedDriveOnDriveOffTiming(wfcGrpIdx, cCellInfo.AliasGroupId);
                                    }
                                    else {
                                        // print error/advisory message (EUT - Resolve)
                                        ostringstream errStr;
                                        errStr << "Error resolving Timing waveform '" << cCell.GetWFCellName()
                                               << "' used in Pattern Setup '" << parent.GetParentName()
                                               << "'.  The Alias '" << cCellInfo.Alias
                                               << "' contains DriveOn/DriveOff events for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                               << "' but do not contain the same timing expression, which is required to be resolved into a single timeset/formatset.";
                                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                        eStatus = false;
                                        continue;
                                    }
                                } // hasDriveOn
                                if (hasDriveData) {
//                                    cout << "Has DriveData/DriveOff" << endl;
                                    if (hasDriveOn) {
                                        // This should not happen but just in case it does ...
                                        ostringstream errStr;
                                        errStr << "Error resolving Timing waveform '" << cCell.GetWFCellName()
                                               << "' used in Pattern Setup '" << parent.GetParentName()
                                               << "'.  The Alias '" << cCellInfo.Alias
                                               << "' contains DriveOn/DriveData/DriveOff events for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                               << "'.  Only DriveOn/DriveOff events or DriveData/DriveOff events are allowed in the same alias group.";
                                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                        eStatus = false;
                                        continue;
                                    }
                                    DMD_WFAliasGroupCellType ioType = (DMD_WFAliasGroupCellType)_perpinData[pinIdx]->AliasGrpIOType(wfcGrpIdx, cCellInfo.AliasGroupId);
                                    if (ioType != DMD_ALIAS_GROUP_BIDIRECT) {
                                        // This should not happen but just in case it does ...
                                        ostringstream errStr;
                                        errStr << "Error resolving Timing waveform '" << cCell.GetWFCellName()
                                               << "' used in Pattern Setup '" << parent.GetParentName()
                                               << "'.  The Alias '" << cCellInfo.Alias
                                               << "' contains DriveData/DriveOff events for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                               << " that can only be defined for alias groups that are Bidirection only.";
                                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                        eStatus = false;
                                        continue;
                                    }
                                    // call Mark's routine to determine whether to merge On/Off events or not
                                    bool mergeOnOff = driveOffExpr.SameComposition(driveDataExpr);
                                    if (mergeOnOff) {
                                        // save data
                                        _perpinData[pinIdx]->SetAliasGrpMergedDriveDataDriveOffTiming(wfcGrpIdx, cCellInfo.AliasGroupId);
                                    }
                                    else {
                                        // print error/advisory message (EUT - Resolve)
                                        ostringstream errStr;
                                        errStr << "Error resolving Timing waveform '" << cCell.GetWFCellName()
                                               << "' used in Pattern Setup '" << parent.GetParentName()
                                               << "'.  The Alias '" << cCellInfo.Alias
                                               << "' contains DriveData/DriveOff events for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                               << "' but do not contain the same timing expression, which is required to be resolved into a single timeset/formatset.";
                                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                        eStatus = false;
                                        continue;
                                    } // mergeOnOff
                                } // hasDriveData
                            } // hasBoth
                        } // matched cell in alias group
                    } // all cells
                } // !scan cell
                else { // this is a scan cell and one or more 16MB boards are used
                    // lookup perpin data
                    DMD_PerPinDataMap::iterator ppDataItr(_perpinData.find(pinIdx));
//                     if (ppDataItr == _perpinData.end()) {
//                         // create new entry
//                         _perpinData[pinIdx] = new DMD_PerPinData(num_groups);
//                     }
//                     int wfcGrpIdx = cCell.GetWFCGroupIndex();
//                     // mark group as bidirectional
//                     PatternGroupLookup &lkTable = GetPatternGroupLookup(parent.GetPatternNameSpace().GetID()); // get lookup table
//                     int wfcGrpID = parent.GetGroup(pinDS, wfcGrpIdx).GetWFTName().GetID();
//                     lkTable.SetAliasGroupCompileMode(pinIdx, wfcGrpID, cCellInfo.AliasGroupId, DMD_COMPILE_NORMAL);
                }

                // validate waveforms
                int num_events(0);
                if (_debugPrint) {
                    char aliasChar = cCellInfo.Alias;
                    cout << "Pin " << DMD_GetPinNameFromPgid(pinIdx) << "    ** Alias = " << aliasChar << " **" << endl;
                }
                if ((cCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_INPUT) || (cCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                    // first make sure the Drive WF is resolvable
                    int hwTypeId = cCell.GetTranslationTableId(UTL_DriveWFType, GetFirstHwType(), "D96");
                    if (hwTypeId < 0) {
                        // print error/advisory message (EUT - Resolve)
                        ostringstream errStr;
                        errStr << "Error resolving the Drive waveform in '" << cCell.GetWFCellName()
                               << "' used in Pattern Setup '" << parent.GetParentName()
                               << "'.  The Alias '" << cCellInfo.Alias
                               << "' for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                               << "' is not valid nor supported by the DPIN96 instrument.  Check waveform's definition for invalid or missing drive edge(s).";
                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                        eStatus = false;
                        continue;
                    }
                    std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                    num_events = cCell.GetWaveformInfo(UTL_DriveWFType, wfInfo);
                    for (int evIdx = 1; evIdx < num_events; ++evIdx) {
                        // validate each event
                        std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[evIdx];
                        const UTL::Expression &expr = evtPair.second;
                        // make sure edge values are valid
// Todo: Frank - How do I make an invalid expression show up in a EUT?
//                        cout << " *** Evt " << evIdx << ", Direction is Input or Both" << endl;
//                        cout << " *** Resolve the Drive waveform's expression for Alias " << cCellInfo.Alias << " ... (" << expr << ")" << endl;
                        if (!expr.Valid()) {
                            // print error/advisory message (EUT - Resolve)
                            ostringstream errStr;
                            errStr << "Error resolving the Drive waveform's expression '" << expr.GetName()
                                   << "' in '" << cCell.GetWFCellName()
                                   << "', Pattern Setup '" << parent.GetParentName()
                                   << "' for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                   << "' is not valid for event '" << evIdx - 1
                                   << "'.  Check waveform's expression definition.";
                            UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                            eStatus = false;
                        }
                    }
                } // input or bidirect cells
                if (cCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK) { // check & reserve tg for possible masked strobes
                    // first make sure the Drive WF is resolvable
                    int hwTypeId = cCell.GetTranslationTableId(UTL_DriveWFType, GetFirstHwType(), "D96");
                    if (hwTypeId >= 0) {
                        std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                        num_events = cCell.GetWaveformInfo(UTL_DriveWFType, wfInfo);
                        for (int evIdx = 1; evIdx < num_events; ++evIdx) {
                            // validate each event
                            std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[evIdx];
                            const UTL::Expression &expr = evtPair.second;
                            // make sure edge values are valid
// Todo: Frank - How do I make an invalid expression show up in a EUT?
//                            cout << " *** Evt " << evIdx << ", Direction is Mask" << endl;
//                            cout << " *** Resolve the Drive waveform's expression for Alias " << cCellInfo.Alias << " ... (" << expr.GetValue() << ")" << endl;
                            if (!expr.Valid()) {
                                // print error/advisory message
                                ostringstream errStr;
                                errStr << "Error resolving the Drive waveform's expression '" << expr.GetName()
                                       << "' in '" << cCell.GetWFCellName()
                                       << "', Pattern Setup '" << parent.GetParentName()
                                       << "' for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                       << "' is not valid for event '" << evIdx - 1
                                       << "'.  Check waveform's expression definition.";
                                UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                eStatus = false;
                            }
                        }
                    }
                    hwTypeId = cCell.GetTranslationTableId(UTL_CompareWFType, GetFirstHwType(), "D96");
                    if (hwTypeId >= 0) {
                        int cmpValid(0), cmpNorm(0);
                        // validate Compare WF
                        std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                        num_events = cCell.GetWaveformInfo(UTL_CompareWFType, wfInfo);
                        for (int evIdx = 1; evIdx < num_events; ++evIdx) {
                            // validate each event
                            std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[evIdx];
                            UTL_StateType evt = evtPair.first;
                            UTL_StateType previousEvt = UTL_NO_STATE;
                            if (evt == UTL_CP_CLOSE_D) {
                                // The previous event should have opened the window.  We need to know this in order to close the
                                //   correct open window.
                                std::pair <UTL_StateType, UTL::Expression> previousEvtPair = wfInfo[evIdx-1];
                                previousEvt = previousEvtPair.first;
                                if ( (previousEvt != UTL_CP_OPEN_H) &&
                                     (previousEvt != UTL_CP_OPEN_L) &&
                                     (previousEvt != UTL_CP_OPEN_D) &&
                                     (previousEvt != UTL_CP_OPEN_D2) &&
                                     (previousEvt != UTL_CP_OPEN_F) &&
                                     (previousEvt != UTL_CP_OPEN_FNOT) ) {
// Todo:  Frank - This check won't happen since it's an invalid waveform and not in the table...
                                    ostringstream errStr;

                                    errStr << "Error resolving the Compare waveform '" << cCell.GetWFCellName()
                                           << "' used in Pattern Setup '" << parent.GetParentName()
                                           << "'.  The Alias '" << cCellInfo.Alias
                                           << "' for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                           << "' is closing a compare window without first opening.";
                                    // report
                                    UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                    eStatus = false;
                                }
                            }
                            // make sure edge values are valid
                            const UTL::Expression &expr = evtPair.second;
// Todo: Frank - How do I make an invalid expression show up in a EUT?
//                            cout << " *** Evt " << evIdx << ", Direction is Mask" << endl;
//                            cout << " *** Resolve the Compare waveform's expression for Alias " << cCellInfo.Alias << " ... (" << expr << ")" << endl;
                            if (!expr.Valid()) {
                                // print error/advisory message
                                ostringstream errStr;
                                errStr << "Error resolving the Compare waveform's expression '" << expr.GetName()
                                       << "' in '" << cCell.GetWFCellName()
                                       << "', Pattern Setup '" << parent.GetParentName()
                                       << "' for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                       << "' is not valid for event '" << evIdx - 1
                                       << "'.  Check waveform's expression definition.";
                                UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                eStatus = false;
                            }
                            // keep track of the events
                            if (isValidEvent (evt, previousEvt, cCellInfo.AliasData)) {
                                ++cmpValid;
                            }
                            else if (evt != UTL_DR_OFF) {
                                ++cmpNorm;
                            }
                        } // evIdx
                        if (_debugPrint) {
                            cout << "    Number of 'Normal' compares: " << cmpNorm << ", 'Valid' compares: " << cmpValid << endl;
                        }
                        if (cmpValid > maxCmpValid)
                            maxCmpValid = cmpValid;
                        if (cmpNorm > maxCmpNorm)
                            maxCmpNorm = cmpNorm;
                    } // hwTypeId
                }
                if ((cCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH) || (cCellInfo.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT)) {
                    // first make sure the Compare WF is resolvable
                    int hwTypeId = cCell.GetTranslationTableId(UTL_CompareWFType, GetFirstHwType(), "D96");
                    if (hwTypeId < 0) {
                        // print error/advisory message (EUT - Resolve)
                        ostringstream errStr;
                        errStr << "The Compare waveform '" << cCell.GetWFCellName()
                               << "' used in Pattern Setup '" << parent.GetParentName()
                               << "' for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                               << "' by Alias '" << cCellInfo.Alias
                               << "' is either not valid or not supported by the DPIN96 instrument.  Check the waveform's definition.";
                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                        eStatus = false;
                        continue;
                    }
                    int cmpValid(0), cmpNorm(0);
                    // validate Compare WF
                    std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                    num_events = cCell.GetWaveformInfo(UTL_CompareWFType, wfInfo);
                    for (int evIdx = 1; evIdx < num_events; ++evIdx) {
                        // validate each event
                        std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[evIdx];
                        UTL_StateType evt = evtPair.first;
                        UTL_StateType previousEvt = UTL_NO_STATE;
                        if (evt == UTL_CP_CLOSE_D) {
                            // The previous event should have opened the window.  We need to know this in order to close the
                            //   correct open window.
                            std::pair <UTL_StateType, UTL::Expression> previousEvtPair = wfInfo[evIdx-1];
                            previousEvt = previousEvtPair.first;
                            if ( (previousEvt != UTL_CP_OPEN_H) &&
                                 (previousEvt != UTL_CP_OPEN_L) &&
                                 (previousEvt != UTL_CP_OPEN_D) &&
                                 (previousEvt != UTL_CP_OPEN_D2) &&
                                 (previousEvt != UTL_CP_OPEN_F) &&
                                 (previousEvt != UTL_CP_OPEN_FNOT) ) {
// Todo:  Frank - This check won't happen since it's an invalid waveform and not in the table...
                                ostringstream errStr;
                                errStr << "Error resolving the Compare waveform '" << cCell.GetWFCellName()
                                       << "' used in Pattern Setup '" << parent.GetParentName()
                                       << "'.  The Alias '" << cCellInfo.Alias
                                       << "' for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                       << "' is closing a compare window without first opening.";
                                // report
                                UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                eStatus = false;
                            }
                        }
                        // make sure edge values are valid
                        const UTL::Expression &expr = evtPair.second;
// Todo: Frank - How do I make an invalid expression show up in a EUT?
//                        cout << " *** Evt " << evIdx << ", Direction is Output or Both" << endl;
//                        cout << " *** Resolve the Compare waveform's expression for Alias " << cCellInfo.Alias << " ... (" << expr << ")" << endl;
                        if (!expr.Valid()) {
                            // print error/advisory message (EUT - Resolve)
                            ostringstream errStr;
                            errStr << "Error resolving the Compare waveform's expression '" << expr.GetName()
                                   << "' in '" << cCell.GetWFCellName()
                                   << "', Pattern Setup '" << parent.GetParentName()
                                   << "' for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                   << "' is not valid for event '" << evIdx - 1
                                   << "'.  Check waveform's expression definition.";
                            UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                            eStatus = false;
                        }
                        // keep track of the events
                        if (isValidEvent (evt, previousEvt, cCellInfo.AliasData)) {
                            ++cmpValid;
                        } else if (evt != UTL_DR_OFF) {
                            ++cmpNorm;
                        }
                    } // cmp events
                    if (_debugPrint) {
                        cout << "    Number of 'Normal' compares: " << cmpNorm << ", 'Valid' compares: " << cmpValid << endl;
                    }
                    if (cmpValid > maxCmpValid)
                        maxCmpValid = cmpValid;
                    if (cmpNorm > maxCmpNorm)
                        maxCmpNorm = cmpNorm;
                } // output and bidirect cells
            } // num_cells

            // build pin fail type info
            if (_debugPrint) {
                cout << "    Total number of 'normal' and 'valid' compare TG to use: " << (maxCmpValid + maxCmpNorm) << endl;
            }
            if ((maxCmpNorm + maxCmpValid) <= DMD_NUM_TGS) {
                // reserve pin's compare type allocations
                int tgIdx(DMD_NUM_TGS);
                while (maxCmpNorm > 0) {
                    _perpinTGSetup[pinIdx]->SetTGState(--tgIdx, TG_SEPARATE_HC_LC);
                    --maxCmpNorm;
                };
                while (maxCmpValid > 0) {
                    _perpinTGSetup[pinIdx]->SetTGState(--tgIdx, TG_VALID);
                    --maxCmpValid;
                };
            } // pin fail type info
            else {
                ostringstream errStr;
                errStr << "Error resolving the Compare events defined for pin " << DMD_GetPinNameFromPgid(pinIdx)
                       << "' in Pattern Setup '" << parent.GetParentName()
                       << "'.  The combination of CompareData and CompareValid/CompareFloat exceeds the DPIN96 hardware limit."
                       << "  Total number of combinations should be less than or equal to " << DMD_NUM_TGS
                       << " for any given pin in the Pattern Setup";
                UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                eStatus = false;
            }
        } // valid pin
    } // num_pins

    if (!eStatus) { // HELP: adding failing pins
        // report
        ostringstream errStr;
        errStr << "Timing formats or expressions could not be resolved properly in Pattern Setup '" << parent.GetParentName() << "'.";
        errStr << "  Check advisory messages for details on how to address the problem.";
        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Critical, errStr.str().c_str());
        eStatus = true;
        gStatus = false; // Clear the global flag
        parent.SetFailStatus();
    }
    // get the resource allocator
    DMD_FsetResourceAllocator *fsetAlloc = DMD_FsetResourceAllocator::Instance();
    DMD_TsetResourceAllocator *tsetAlloc = DMD_TsetResourceAllocator::Instance();
    // Now validate groups - HELP: should I do this first?

    UTLDigitalSliceIter dsIter = parent.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        if ((*dsIter) != _digSlice) continue; // as slice is not valid for D96
        int numGrps = parent.GetNumGroups(*dsIter); // number of WFTRefs
        // loop through all groups
        for (int grpIdx = 0; grpIdx < numGrps; ++grpIdx) {
            const UTLWFCGroupSupport &wGroup = parent.GetGroup(*dsIter, grpIdx);
            if (wGroup.GetGroupIndex() == grpIdx) { // valid group (would this ever be false?)
                // validate period expression
                const UTL::Expression &perExpr = wGroup.GetPeriod(UTLWFCGroupSupport::VECTOR, 0);
// Todo: Frank - How do I make an invalid expression show up in a EUT?
                if (!perExpr.Valid()) {
                    ostringstream errStr;
                    errStr << "Error resolving the Period expression '" << perExpr.GetName()
                           << "' used in Waveform Group '" << wGroup.GetName()
                           << "', Pattern Setup '" << parent.GetParentName()
                           << " is not valid.  Check the expression definition.";
                    UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str(), wGroup.GetPins());
                    eStatus = false;
                }
                // now go through all gwids
                int num_gwids = wGroup.GetNumGWids();
                for (int gwidIdx = 0; gwidIdx < num_gwids; ++gwidIdx) {
                    const UTLGWidSupport &gwid = wGroup.GetGWid(gwidIdx);
                    unsigned int gwidID = gwid.GetID();
                    fsetAlloc->Submit(gwidID, GetId());
                    tsetAlloc->Submit(gwidID, GetId());
                }
                // resolve group
                const PinML &pinGrp = wGroup.GetPins();
                utl_IPinML ip = UTL_GetInternalPinML(pinGrp);
                // Only look at D96 pins.
                ip.SetFilter(GetFirstHwType());
                for (utl_IPinMLIter it1 = ip.Begin(NO_SITES); !it1.End(); ++it1) {
                    int pin = (*it1).GetPgid();
                    if (IsValidPin(pin)) {
                        // get GCells
                        int num_gcells = wGroup.GetNumGCells(pin);
                        // for all cells
                        for (int cIdx = 0; cIdx < num_gcells; ++cIdx) {
                            const UTLGCellSupport &gcell = wGroup.GetGCell(pin, cIdx);
                            eStatus &= gcell.Valid();
                        } // for all cells
                    } // if valid pin
                } // for all pins
            } // if group exists
        } // for all Digital Slices
    }
    // do sth & update status
    if (!eStatus) { // HELP: adding failing pins
        // report
        ostringstream errStr;
        errStr << "Pattern Waveform Groups could not be resolved properly in Pattern Setup '" << parent.GetParentName() << "'.";
        errStr << "  Check advisory messages for details on how to address the problem.";
        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Critical, errStr.str().c_str());
        parent.SetFailStatus();
        gStatus = false;
    }
    if (digsup.Valid() && digsup.HasHardwareMultisite()) {
         ostringstream errStr;
         errStr << "Pattern Setup " << parent.GetParentName() << " has Patterns or PatternBurst objects with"
       		<< endl << "the 'Per Site Execute' flag set (Hardware Multisite feature). This feature"
                << endl << "is currently not supported on the DPIN96 instruments."; 
         UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Critical, errStr.str().c_str());
         parent.SetFailStatus();
         gStatus = false;
    }
    return gStatus;
}

bool DMD_WFCompiler::ValidateLowSpeed(UTLWFCompilerSupport &parent) {
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
  // global status
    bool eStatus(true);
    // zap all
    ClearPinModes();
    // validate all pins
    ValidateAllPins(parent);
    // initialize
    _pinModes.resize(_numPins, NULL);

    // now go through all the pins
    for (int pinIdx = 0; pinIdx < _numPins; ++pinIdx) {
        if (IsValidPin(pinIdx) || (_pinModes[pinIdx] != NULL)) { // wfc pins + ls pins
            // get pin's type info
            const UTLPinModeInfoSupport &pinInfo = parent.GetPinModeInfo(pinIdx);
            if (!_pinModes[pinIdx]) { // pin was not defined in pinmode rows
                // create pin info
                _pinModes[pinIdx] = new DMD_LowSpeedAttr(); // all attrs undefined
            }
            UTL::PINMODE_MUX pMux = pinInfo.GetMuxMode();
// Todo: Frank - None of these error will happen since invalid settings are caught in then upper layer.
            if (!isValidPinModeMux(pMux)) {
                ostringstream errStr;
                errStr << "Invalid 'Mux' setting '" << pinInfo.GetPinModeMuxName(pMux)
                       << "' used in PinType mode for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                       << "', Pattern Setup '" << parent.GetParentName()
                       << "'.  This mode is not supported by the DPIN96 instrument and should be changed"
                       << " or assigned to digital hardware that supports '" << pinInfo.GetPinModeMuxName(pMux) << "'.";
                UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                eStatus = false;
            }
            _pinModes[pinIdx]->SetPinModeMux(pMux);
            UTL::PINMODE_DIFF pDiff = pinInfo.GetDiffMode();
            if (!isValidPinModeDiff(pDiff)) {
                ostringstream errStr;
                errStr << "Invalid 'Diff' setting '" << pinInfo.GetPinModeDiffName(pDiff)
                       << "' used in PinType mode for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                       << "', Pattern Setup '" << parent.GetParentName()
                       << "'.  This mode is not supported by the DPIN96 instrument and should be changed"
                       << " or assigned to digital hardware that supports '" << pinInfo.GetPinModeDiffName(pDiff) << "'.";
                UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                eStatus = false;
            }
            _pinModes[pinIdx]->SetPinModeDiff(pDiff);
            UTL::PINMODE_DRIVE pDrv = pinInfo.GetDriveMode();
            if (!isValidPinModeDrive(pDrv)) {
                ostringstream errStr;
                errStr << "Invalid 'Drive' setting '" << pinInfo.GetPinModeDriveName(pDrv)
                       << "' used in PinType mode for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                       << "', Pattern Setup '" << parent.GetParentName()
                       << "'.  This mode is not supported by the DPIN96 instrument and should be changed"
                       << " or assigned to digital hardware that supports '" << pinInfo.GetPinModeDriveName(pDrv) << "'.";
                UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                eStatus = false;
            }
            _pinModes[pinIdx]->SetPinModeDrive(pDrv);
            UTL::PINMODE_COMPARE pCmp = pinInfo.GetCompareMode();
            if (!isValidPinModeCompare(pCmp)) {
                ostringstream errStr;
                errStr << "Invalid 'Compare' setting '" << pinInfo.GetPinModeCompareName(pCmp)
                       << "' used in PinType mode for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                       << "', Pattern Setup '" << parent.GetParentName()
                       << "'.  This mode is not supported by the DPIN96 instrument and should be changed"
                       << " or assigned to digital hardware that supports '" << pinInfo.GetPinModeCompareName(pCmp) << "'.";
                UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                eStatus = false;
            }
            _pinModes[pinIdx]->SetPinModeCompare(pCmp);
            UTL::PINMODE_LOAD pLd = pinInfo.GetLoadMode();
            if (!isValidPinModeLoad(pLd)) {
                ostringstream errStr;
                errStr << "Invalid 'Term' setting '" << pinInfo.GetPinModeLoadName(pLd)
                       << "' used in PinType mode for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                       << "', Pattern Setup '" << parent.GetParentName()
                       << "'.  This mode is not supported by the DPIN96 instrument and should be changed"
                       << " or assigned to digital hardware that supports '" << pinInfo.GetPinModeLoadName(pLd) << "'.";
                UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                eStatus = false;
            }
            _pinModes[pinIdx]->SetPinModeLoad(pLd);
            UTL::PINMODE_CLOCK pClk = pinInfo.GetClockMode();
            if (!isValidPinModeClock(pClk)) {
                ostringstream errStr;
                errStr << "Invalid 'Clock' setting '" << pinInfo.GetPinModeClockName(pClk)
                       << "' used in PinType mode for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                       << "', Pattern Setup '" << parent.GetParentName()
                       << "'.  This mode is not supported by the DPIN96 instrument and should be changed"
                       << " or assigned to digital hardware that supports '" << pinInfo.GetPinModeClockName(pClk) << "'.";
                UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                eStatus = false;
            }
            _pinModes[pinIdx]->SetPinModeClock(pClk);
        } // wfc pins + ls pins
    } // all pins

    // report error(s)
    if (!eStatus) {
        // report
        ostringstream errStr;
        errStr << "PinModes defined could not be resolved for Pattern Setup '" << parent.GetParentName() << "'.";
        errStr << "  Check advisory messages for details on how to address the problem.";
        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Critical, errStr.str().c_str());
        parent.SetFailStatus();
    }
    // otherwise
    return eStatus;
}

void DMD_WFCompiler::CalculateMasterPin(UTLWFCompilerSupport &parent,
                                        DMD_WFCMasterPinList &masterList,
                                        std::vector <bool> &hasSlaves) {

    // calculate master-slaves relationships
    std::vector <std::vector <std::pair <int64_t, int> > > pinCellToAliasGrpIdVector;
    std::vector<std::vector<std::map<unsigned int, int> > > pinCellGwidToAliasGrpIdVector;
    std::vector<std::set<char> > pinAliasUsage;
    masterList.resize(_numPins, -1);
    hasSlaves.resize(_numPins, false);
    pinCellToAliasGrpIdVector.resize(_numPins);
    pinCellGwidToAliasGrpIdVector.resize(_numPins);
    pinAliasUsage.resize(_numPins);

    // loop through all pins and create per pin signatures
    for (int pinIdx = 0; pinIdx <= _numPins; ++pinIdx) {
        if (IsValidPin(pinIdx)) {
            int num_ccells = parent.GetNumCCells(pinIdx);
            if (num_ccells < 1)
                continue; // nothing to do
            pinCellToAliasGrpIdVector[pinIdx].resize(num_ccells);
            pinCellGwidToAliasGrpIdVector[pinIdx].resize(num_ccells);
            // go through all cells
            for (int cIdx = 0; cIdx < num_ccells; ++cIdx) {
                // get composite cell for the pin
                const UTLCCellSupport &ccell = parent.GetCompositeCell(pinIdx, cIdx);
                const UTLCCellSupport::UCellAliasInfoStruct cCellInfo = ccell.GetAliasInfo();
                int aliasGrpId = cCellInfo.AliasGroupId;
                int gcellId = ccell.GetGCell().GetID();
                int wfcGrpIdx = ccell.GetWFCGroupIndex();
                pinAliasUsage[pinIdx].insert(ccell.GetAlias());
                UTLDigitalSlice pinDS = parent.GetPinContext(pinIdx);
                const UTLWFCGroupSupport &wfcGroup = parent.GetGroup(pinDS, wfcGrpIdx);
                int num_gcells = wfcGroup.GetNumGCells(pinIdx);
                // loop through all gcells
                for (int gIdx = 0; gIdx < num_gcells; ++gIdx) {
                    const UTLGCellSupport gcell = wfcGroup.GetGCell(pinIdx, gIdx);
                    if (gcellId == gcell.GetID()) { // matched
                        pinCellToAliasGrpIdVector[pinIdx][cIdx].first = wfcGroup.GetWFCellID(pinIdx, gIdx);
                        break;
                    } // matched cell
                } // look up
                // create cell id to alias group id map
                pinCellToAliasGrpIdVector[pinIdx][cIdx].second = aliasGrpId;
                int num_gwids = wfcGroup.GetNumGWids();
                for (int gwidIdx = 0; gwidIdx < num_gwids; ++gwidIdx) {
                    const UTLGWidSupport &gwid = wfcGroup.GetGWid(gwidIdx);
                    unsigned int gwidID = gwid.GetID();
                    if (gwid.GetAliasGroupId(pinIdx) == aliasGrpId) { // matched
                        // gwidID to aliasGrpId map
                        pinCellGwidToAliasGrpIdVector[pinIdx][cIdx].insert(std::make_pair(gwidID, aliasGrpId));
                    }
                }
            } // all cells
        }
    }

    std::vector<bool> pinProcessed(_numPins, false); // defaulted to FALSE
    // identify matching signatures to create master-slaves
    for (int pinIdx = 0; pinIdx <= _numPins; ++pinIdx) {
        if (IsValidPin(pinIdx) && !pinProcessed[pinIdx]) {
            for (int pinIdx2 = 0; pinIdx2 != _numPins; ++pinIdx2) {
                if (IsValidPin(pinIdx2) && !pinProcessed[pinIdx2]) {
                    // have identical number of cells and cell ID to alias group ID mappings
                    if ((pinCellToAliasGrpIdVector[pinIdx].size() == pinCellToAliasGrpIdVector[pinIdx2].size()) && (pinAliasUsage[pinIdx] == pinAliasUsage[pinIdx2]) && 
                        (pinCellToAliasGrpIdVector[pinIdx] == pinCellToAliasGrpIdVector[pinIdx2]) && (pinCellGwidToAliasGrpIdVector[pinIdx] == pinCellGwidToAliasGrpIdVector[pinIdx2])) {
                        // found a matching signature
                        masterList[pinIdx2] = pinIdx;
                        pinProcessed[pinIdx2] = true;
                        // Todo:  Move this down to DebugDump()
#if 1
                        // debug prints
                        if (_debugPrint) {
                            std::cout << "Pgid = " << pinIdx2 << " Pin = " << DMD_GetPinNameFromPgid(pinIdx2) << " Master = " << DMD_GetPinNameFromPgid(pinIdx) << std::endl;
                            std::cout << "(CellIdx /  Alias / WFCellID / AliasGrpId / Gwids)" << std::endl;
                            for (int cellIdx = 0; cellIdx < pinCellToAliasGrpIdVector[pinIdx2].size(); ++cellIdx) {
                                const UTLCCellSupport &ccell = parent.GetCompositeCell(pinIdx2, cellIdx);
                                const UTLCCellSupport::UCellAliasInfoStruct cCellInfo = ccell.GetAliasInfo();

                                std::cout << cellIdx << " / " << pinCellToAliasGrpIdVector[pinIdx2][cellIdx].first << " / " << cCellInfo.Alias << " / " << pinCellToAliasGrpIdVector[pinIdx2][cellIdx].second << " / ";
                                for (std::map<unsigned int, int>::iterator mapItr = pinCellGwidToAliasGrpIdVector[pinIdx2][cellIdx].begin(); mapItr != pinCellGwidToAliasGrpIdVector[pinIdx2][cellIdx].end(); ++mapItr) {
                                    std::cout << (*mapItr).first << " ";
                                }
                                std::cout << std::endl;
                            }
                        }
#endif
                        if (pinIdx != pinIdx2)
                            hasSlaves[pinIdx] = true;
                    } // matched
                } // valid pin and not processed
            } // pins
        } // valid pin
    } // all pins
}

bool DMD_WFCompiler::MasterPinTransfer(UTLWFCompilerSupport &parent) {
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

  // status
    bool eStatus(true);
    DMD_WFCMasterPinList tempMasterList;
    std::vector<bool> hasSlavePins;

    // calculate master-slaves relationships
    CalculateMasterPin(parent, tempMasterList, hasSlavePins);

    if (tempMasterList == _pgidToMasterPgid) { // master-slaves haven't changed
        return eStatus; // nothing else to do
    }

    // clean up any previous data
    _pgidToMasterPgid.clear();
    for (int pinIdx = 0; pinIdx < _localMasterExprIdList.size(); ++pinIdx) {
        if (_localMasterExprIdList[pinIdx] != -1) {
            // delete
            parent.DeleteLocalExpression(_localMasterExprIdList[pinIdx]);
        }
    }
    _localMasterExprIdList.clear();

    // initialize
    _pgidToMasterPgid.resize(_numPins, -1);
    _localMasterExprIdList.resize(_numPins, -1);
    // copy new list
    _pgidToMasterPgid = tempMasterList;

    // now that master pins are identified - create groups (2 or more pins)
    for (int pinIdx = 0; pinIdx <= _numPins; ++pinIdx) {
        if (IsMasterPin(pinIdx) && hasSlavePins[pinIdx]) { // master
            int exprId = parent.AllocateLocalExpression(UTLWFCompilerSupport::PIN_GROUP);
            std::string exprStr(DMD_GetPinNameFromPgid(pinIdx));
            for (int pinIdx2 = 0; pinIdx2 <= _numPins; ++pinIdx2) {
                if (IsValidPin(pinIdx2) && (_pgidToMasterPgid[pinIdx2] == pinIdx) && (pinIdx != pinIdx2)) {
                    exprStr += "+";
                    exprStr += DMD_GetPinNameFromPgid(pinIdx2);
                }
            } // all slaves
            if (parent.ChangeLocalExpression(exprId, exprStr.c_str())) {
                // add local expr
                _localMasterExprIdList[pinIdx] = exprId;
            }
            else { // pingroup creation did not succeed for whatever reason
                // un-bind all slaves
                for (int pinIdx3 = 0; pinIdx3 <= _numPins; ++pinIdx3) {
                    if (IsValidPin(pinIdx3) && (_pgidToMasterPgid[pinIdx3] == pinIdx)) {
                        _pgidToMasterPgid[pinIdx3] = pinIdx3; // release
                    }
                }
                // delete
                parent.DeleteLocalExpression(exprId);
                eStatus = false;
            }
        }
    }

    if (!eStatus) {
        // report
        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Critical, "MasterPinTransfer():  Check recent changes made to the test program.");
        parent.SetFailStatus();
    }
    return eStatus;
}

bool DMD_WFCompiler::ResolveLowSpeed(UTLWFCompilerSupport &parent) {
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
  bool eStatus(true);

    // clean up
    for (int pmIdx = UTL::PMDRV_PATTERN; pmIdx != UTL::PMDRV_NOT_DEFINED; ++pmIdx) {
        int exprId = _localPMDriveExprIdList[pmIdx];
        if (exprId != -1) {
            // delete
            parent.DeleteLocalExpression(exprId);
            // reset
            _localPMDriveExprIdList[pmIdx] = -1;
        }
    }
    for (int pmIdx = UTL::PMCMP_PATTERN; pmIdx != UTL::PMCMP_NOT_DEFINED; ++pmIdx) {
        int exprId = _localPMCompareExprIdList[pmIdx];
        if (exprId != -1) {
            // delete
            parent.DeleteLocalExpression(exprId);
            // reset
            _localPMCompareExprIdList[pmIdx] = -1;
        }
    }
    for (int pmIdx = UTL::PMLD_ACTIVE_LOAD; pmIdx != UTL::PMLD_NOT_DEFINED; ++pmIdx) {
        int exprId = _localPMLoadExprIdList[pmIdx];
        if (exprId != -1) {
            // delete
            parent.DeleteLocalExpression(exprId);
            // reset
            _localPMLoadExprIdList[pmIdx] = -1;
        }
    }

    int pinCnt(0);
    std::map<UTL::PINMODE_DRIVE, std::vector<int> > pmDrive;
    std::map<UTL::PINMODE_COMPARE, std::vector<int> > pmCompare;
    std::map<UTL::PINMODE_LOAD, std::vector<int> > pmLoad;
    // loop through all pins
    for (int pinIdx = 0; pinIdx < _pinModes.size(); ++pinIdx) {
        // proceed for all valid pins (Pseq + PM)
        if (_pinModes[pinIdx]) {
            // drive add to pgid list
            UTL::PINMODE_DRIVE pDrv = _pinModes[pinIdx]->GetPinModeDrive();
            pmDrive[pDrv].push_back(pinIdx);

            // add compare to pgid list
            UTL::PINMODE_COMPARE pCmp = _pinModes[pinIdx]->GetPinModeCompare();
            pmCompare[pCmp].push_back(pinIdx);

            // add load to pgid list
            UTL::PINMODE_LOAD pLd = _pinModes[pinIdx]->GetPinModeLoad();
            pmLoad[pLd].push_back(pinIdx);
        } // valid pin
    } // all pins

    // now create drive pingroups
    for (std::map<UTL::PINMODE_DRIVE, std::vector<int> >::iterator pmDrvItr = pmDrive.begin(); pmDrvItr != pmDrive.end(); ++pmDrvItr) {
        int exprId = parent.AllocateLocalExpression(UTLWFCompilerSupport::PIN_GROUP);
        std::vector<int> &pgids = pmDrvItr->second;
        std::string exprStr;
        const char *sep("");
        for (std::vector<int>::iterator pgidItr = pgids.begin(); pgidItr != pgids.end(); ++pgidItr, sep="+") {
            exprStr += sep;
            exprStr += DMD_GetPinNameFromPgid(*pgidItr);
        }
        if (parent.ChangeLocalExpression(exprId, exprStr.c_str())) { // success
            _localPMDriveExprIdList[pmDrvItr->first] = exprId;
        }
        else { // Error!!!
            ostringstream errStr;
            errStr << "ResolveLowSpeed(): Error creating Drive PinMode groups used in Pattern Setup '" << parent.GetParentName() << "'.";
            UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
            eStatus = false;
        }
    }

    // now create compare pingroups
    for (std::map<UTL::PINMODE_COMPARE, std::vector<int> >::iterator pmCmpItr = pmCompare.begin(); pmCmpItr != pmCompare.end(); ++pmCmpItr) {
        int exprId = parent.AllocateLocalExpression(UTLWFCompilerSupport::PIN_GROUP);
        std::vector<int> &pgids = pmCmpItr->second;
        std::string exprStr;
        const char *sep("");
        for (std::vector<int>::iterator pgidItr = pgids.begin(); pgidItr != pgids.end(); ++pgidItr, sep="+") {
            exprStr += sep;
            exprStr += DMD_GetPinNameFromPgid(*pgidItr);
        }
        if (parent.ChangeLocalExpression(exprId, exprStr.c_str())) { // success
            _localPMCompareExprIdList[pmCmpItr->first] = exprId;
        }
        else { // Error!!!
            ostringstream errStr;
            errStr << "ResolveLowSpeed(): Error creating Compare PinMode groups used in Pattern Setup '" << parent.GetParentName() << "'.";
            UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
            eStatus = false;
        }
    }

    // now create termination pingroups
    for (std::map<UTL::PINMODE_LOAD, std::vector<int> >::iterator pmLdItr = pmLoad.begin(); pmLdItr != pmLoad.end(); ++pmLdItr) {
        int exprId = parent.AllocateLocalExpression(UTLWFCompilerSupport::PIN_GROUP);
        std::vector<int> &pgids = pmLdItr->second;
        std::string exprStr;
        const char *sep("");
        for (std::vector<int>::iterator pgidItr = pgids.begin(); pgidItr != pgids.end(); ++pgidItr, sep="+") {
            exprStr += sep;
            exprStr += DMD_GetPinNameFromPgid(*pgidItr);
        }
        if (parent.ChangeLocalExpression(exprId, exprStr.c_str())) { // success
            _localPMLoadExprIdList[pmLdItr->first] = exprId;
        }
        else { // Error!!!
            ostringstream errStr;
            errStr << "ResolveLowSpeed(): Error creating Load PinMode groups used in Pattern Setup '" << parent.GetParentName() << "'.";
            UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
            eStatus = false;
        }
    }

    if (!eStatus) {
        // report
        ostringstream errStr;
        errStr << "Pingroup creation failed during LowSpeed resolve for Pattern Setup '" << parent.GetParentName()
               << "'.  Hardware will not be loaded.";
        errStr << "  Check advisory messages for details on how to address the problem.";
        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Critical, errStr.str().c_str());
        parent.SetFailStatus();
    }
    // do sth & update status
    return eStatus;
}

bool DMD_WFCompiler::ResolvePeriods(UTLWFCompilerSupport &parent) {
    bool eStatus(true);
    // resolve all periods
    UTLDigitalSliceIter dsIter = parent.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        if ((*dsIter) != _digSlice) continue; // as slice is not valid for D96
        int num_groups = parent.GetNumGroups(*dsIter);
        // loop through all groups:
        for (int grpIdx = 0; grpIdx < num_groups; ++grpIdx) {
            const UTLWFCGroupSupport &wGroup = parent.GetGroup(*dsIter, grpIdx);
            const UTL::Expression & perExpr = wGroup.GetPeriod (UTLWFCGroupSupport::VECTOR, 0);
            // create new period
            DMD_PeriodData *data = new DMD_PeriodData(grpIdx);
            // set name
            UTL::StringS grpName;
            grpName += wGroup.GetName();
            grpName += "-";
            grpName += wGroup.GetWFTName().GetPatternNameSpace().GetName();
            data->SetName (grpName);
            // save the expression
            data->SetExpression (perExpr);
            // add to the list
            _perList.push_back(data);
        } // for
    }
    // do sth & update status
    return eStatus;
}

static void DMD_CopyResolvedData(const DMD_CellData *frCell, DMD_CellData *toCell) {
    // copy ms/fs
    toCell->SetMsUniqueId(frCell->GetMsUniqueId());
    toCell->SetFsUniqueId(frCell->GetFsUniqueId());
    // copy resolved data
    for (int mkIdx = 0; mkIdx < DMD_NUM_TGS; ++mkIdx) {
        // copy tset data
        toCell->SetTsetExpr(mkIdx, frCell->GetExpression(mkIdx));
        // copy fset data
        toCell->AddFmtMuxData(mkIdx, frCell->GetFmtMuxData(mkIdx));
    }
    toCell->SetFsetData(frCell->GetFsetData());
}

// this method returns a unique id used to identify an expression
static int GetHSExprHandle(int handle, int edgeIdx, UTL_TableWFType wfType) {
    return ((handle << 16) | (edgeIdx << 4) | wfType);
}

// creates new expression if needed (one per wfcell per wftype per edge index)
// and returns a handle used to obtain local expression from UTLWFCompilerSupport
int DMD_WFCompiler::GetLocalExprHandle(UTLWFCompilerSupport &parent, const UTL::Expression &expr, int wfcHandle, int edgeIdx, UTL_TableWFType wfType) {
    int exprHandle = GetHSExprHandle(wfcHandle, edgeIdx, wfType);
    if (!_localBaseExprMap.count(exprHandle)) { // not yet created
        UTL::Expression localExpr(expr);
        int handle = parent.AllocateLocalExpression(localExpr);
        // store the handle
        _localBaseExprMap[exprHandle] = handle;
    }
    // return
    return _localBaseExprMap[exprHandle];
}

static void SetLUDataOnNonActiveCell(const UTLWFCGroupSupport &wfcGroup, const int pinIdx, const int gcellId, const unsigned char data, PatternGroupLookup &lkTable) {
    // WARNING:  This is a temporary solution till the composite cells merging in the generic layer is resolved.
    // Problem:  One or more gcells created and there's only one equivalent composite cell
    //
    // For example:  Pin X            ('X' - wft1) NormalId       <-- GcellID 0
    //                                ('X' - wft1) ScanId         <-- GcellID 5
    //
    // However, there's only one composite cell created and paired with either GcellID 0, or 5, whichever comes first
    // DMD Timing resolver build data lookup table based on composite cells, indexed by GcellID.  Therefore, it's possible
    // that the lookup data for the other GcellID not being built/initialized.
    //
    // Solution:  Provided a gcell in a waveform group, replicate the data for the other matching gcell, identified by a unique cellID
    //--------------------------------------------------------------------------------------------------------------------------------

    // get num of gcells
    int num_gcells = wfcGroup.GetNumGCells(pinIdx);
    for (int gcellIdx = 0; gcellIdx < num_gcells; ++gcellIdx) {
        const UTLGCellSupport &gcell = wfcGroup.GetGCell(pinIdx, gcellIdx);
        // goes through all cells other than current one
        if ((gcell.GetID() == gcellId)) {
            for (int gcellIdx2 = 0; gcellIdx2 < num_gcells; ++gcellIdx2) {
                const UTLGCellSupport &gcell2 = wfcGroup.GetGCell(pinIdx, gcellIdx2);
                if ((gcellIdx != gcellIdx2) && (gcell.GetID() != gcell2.GetID()) &&
                    (gcell.GetCellId() == gcell2.GetCellId())) {
                    // set pattern data
                    lkTable.SetPatternData(pinIdx, gcell2.GetID(), data);
                }  // found the other cell
            } // remaining gcells
        } // all gcells
    }
}

bool DMD_WFCompiler::ReduceHighSpeed(UTLWFCompilerSupport &parent) {
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

    if (_debugPrint) {
        cout << "Reduce High Speed of PatternSetup " << parent.GetParentName() << " ..." << endl;
    }

    // status
    bool status(true);

    // zap if previously resolved
    if (IsWFCResolved()) {
        // clears all previous data
        ClearResolvedData(parent);
        // mark storestate dirty
        _storedState->invalidate();
    }

    // make sure master pins are resolved
    if (!MasterPinsResolved()) {
        // compute master pins
        MasterPinTransfer(parent);
    }

    // create period list
    ResolvePeriods(parent);
    unsigned int largest_gwid(0);
    // loop through all pins
    for (int pinIdx = 0; pinIdx < _numPins; ++pinIdx) { // loop through all pins
        if (IsMasterPin (pinIdx)) { // for each master pin
            // Get the Digital Slice for this pin
            UTLDigitalSlice pinDS = parent.GetPinContext(pinIdx);
            // Get the number of groups (WFTRefs) for this Digital Slice
            int numGrps = parent.GetNumGroups (pinDS);
            // lookup perpin data
            DMD_PerPinDataMap::iterator ppDataItr (_perpinData.find (pinIdx));
            if (ppDataItr == _perpinData.end ()) {
                // create new entry
                _perpinData[pinIdx] = new DMD_PerPinData (numGrps);
            }
	    else if (_perpinData[pinIdx] -> GetNumGroups() != numGrps) {
	      delete _perpinData[pinIdx];
	      _perpinData[pinIdx] = new DMD_PerPinData(numGrps);
	    }
            // collect data
            for (int grpIdx = 0; grpIdx < numGrps; ++grpIdx) {
                // get wfc group
                const UTLWFCGroupSupport &wfcGroup = parent.GetGroup (pinDS, grpIdx);
                // get WFCGroup data - new entry is created if not found
                DMD_PerPinWFCGroupData *perpinGrpData = _perpinData[pinIdx]->GetWFCGroupData (grpIdx);
                if (perpinGrpData == NULL) { // add new entry
                    perpinGrpData = _perpinData[pinIdx]->AddWFCGroupData (grpIdx);
                }
                // save the name in format of <wfcGroupName>-<patternName>
                UTL::StringS grpName;
                grpName += wfcGroup.GetName();
                grpName += "-";
                grpName += wfcGroup.GetWFTName().GetPatternNameSpace().GetName();
                perpinGrpData->SetName (grpName);
                // save the name in wfcGroupName format
                UTL::StringS wfcGroupName;
                wfcGroupName += wfcGroup.GetName();
                perpinGrpData->SetWFCGroupName (wfcGroupName);

                // get num of gcells
                int num_gcells = wfcGroup.GetNumGCells (pinIdx);
                // loop through all gcells
                for (int gIdx = 0; gIdx < num_gcells; ++gIdx) {
                    const UTLGCellSupport &gcell = wfcGroup.GetGCell (pinIdx, gIdx);
                    // cache gcell data
                    perpinGrpData->AddCellData (gcell.GetID (), wfcGroup.GetWaveformSlot (pinIdx, gIdx), wfcGroup.GetWFCellID (pinIdx, gIdx), gcell.GetAlias (pinIdx));
                } // all gcells
                // now go through all gwids
                int num_gwids = wfcGroup.GetNumGWids ();
                for (int gwidIdx = 0; gwidIdx < num_gwids; ++gwidIdx) {
                    const UTLGWidSupport &gwid = wfcGroup.GetGWid (gwidIdx);
                    unsigned int gwidID = gwid.GetID ();
                    _perpinData[pinIdx]->AddGwid (gwidID);
                    if (gwidID > largest_gwid) {
                        // keep track of the largest gwid across all grps
                        largest_gwid = gwidID;
                    }
                    // cache per wfcgroup data
                    perpinGrpData->SetAliasGroupData (gwid.GetAliasGroupId (pinIdx), gwidID, gwid.GetAliases (pinIdx));
                }
            } // grp iter
            // initialize perpin fset ram
            _perpinFsetData[pinIdx].resize (DMD_FSET_RAM_SIZE, 0);
        } // valid pin
    } // pin iter

    // reduce all pins
    const DMD_WaveShapes &drvTbl = DMD_WFCManager::Instance()->GetTranslationTable(UTL_DriveWFType);
    const DMD_WaveShapes &cmpTbl = DMD_WFCManager::Instance()->GetTranslationTable(UTL_CompareWFType);

    // getting resource allocators
    DMD_FsetResourceAllocator *fsetAlloc = DMD_FsetResourceAllocator::Instance();
    DMD_TsetResourceAllocator *tsetAlloc = DMD_TsetResourceAllocator::Instance();

    std::map <unsigned int, bool> gwidProcessed; // false by default
    std::set <int> wfcCPGIDs;
    // resolve
    std::map <int, bool> gcell_needs_resolved; // false by default
    for (int pinIdx = 0; pinIdx < _numPins; ++pinIdx) {
        if (IsMasterPin(pinIdx)) { // resolve only master pins

            // marker set
            UTLMarkerFixedSet ms, fs;
            // mode 1 support
            UTLDigitalSlice pinDS = parent.GetPinContext(pinIdx);
            // Get the number of groups (WFTRefs) for this Digital Slice
            int numGrps = parent.GetNumGroups (pinDS);
            std::vector <std::map <int, bool> > aliasGrpCellsResolved(numGrps); // false by default
            int num_ccells = parent.GetNumCCells(pinIdx);
            if (_debugPrint) {
                std::cout << "Resolving pin  " << DMD_GetPinNameFromPgid(pinIdx) << std::endl;
            }
            // Get a summary of how the compare reserved the pins Tg's.  We will need to do
            //   special handling to make sure we don't run out of Tg's.
            DMD_WFReservedTgType reservedTgs = GetReservedTgSummary (pinIdx);
//            cout << "ReservedTgSummary -> " << reservedTgs << endl;

            int cIdx;
		// Walk through the CCells and insure that the Compare usage per WFTRef/AliasGroupId combination
		// resolves to either CompareData (0 - 255) or to Compare Float/Valid (256 and greater). The 
		// CompareMask (Data -1 but it comes out at 65535 until the change for AliasData to 32 bit signed
		// integer propagates here) can merge with either. This routine will collect the CompareData or 
		// Compare Float/Valid per WFTRef/AliasGroupId so it can be used to qualify the FormatTable usage.
            std::vector <std::map <int, unsigned int> > masterCells(numGrps);
            for (cIdx = 0; cIdx < num_ccells; ++cIdx) {
                const UTLCCellSupport &ccell = parent.GetCompositeCell(pinIdx, cIdx);
                if (ccell.Valid()) {
                    int wfcGrpIdx = ccell.GetWFCGroupIndex();
                    int aliasGrpId = ccell.GetAliasGroupId();
                    std::map <int, unsigned int>::iterator it1 = masterCells[wfcGrpIdx].find(aliasGrpId);
                    if (it1 == masterCells[wfcGrpIdx].end())
                        masterCells[wfcGrpIdx][aliasGrpId] = ccell.GetID();
                    else {		// Test for misuse of AliasMap on compare and find best representative FormatTable
                        const UTLCCellSupport::UCellAliasInfoStruct cinfo = ccell.GetAliasInfo();
                        const UTLCCellSupport &ccell2(it1 -> second);
                        const UTLCCellSupport::UCellAliasInfoStruct cinfo2 = ccell2.GetAliasInfo();
                        if ((cinfo.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT) || (cinfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                            if ((cinfo2.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT) || (cinfo2.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {	// Both are Compare
                                int adata = (cinfo.AliasData == 0xFFFF) ? -1 : cinfo.AliasData;
                                int adata2 = (cinfo2.AliasData == 0xFFFF) ? -1 : cinfo2.AliasData;
                                if (adata != adata2) {
                                    if ((adata2 < 0) && (adata >= 0)) 	// Replace X with Compare info
                                        masterCells[wfcGrpIdx][aliasGrpId] = ccell.GetID();
                                    else if ((adata >= 0) && (adata2 >= 0) && (((adata2 >= 256) && (adata < 256)) || ((adata >= 256) && (adata2 < 256)))) {		// Error condition on DPIN96
                                        UTLDigitalSlice slice = parent.GetPinContext(pinIdx);
                                        StringS wftref = parent.GetGroup(parent.GetPinContext(pinIdx), wfcGrpIdx).GetName();
                                        PinM pinm = UTL_GetPinMFromPgid(pinIdx);
                                        ostringstream errStr;
                                        errStr << "DPIN96 does not support MidBand/Valid compare edges in the same WFTRef/AliasMap group as Data compare edges."
                                           << " Either use another AliasMap with MidBand/Valid in a separate group or do not mix them in the same WFTRef."
                                           << " Pattern Setup '" << parent.GetParentName() << "', WFTRef '" << wftref << "', WaveformRow '" << ccell.GetWFCellName()
                                           << "', Pin '" << pinm.GetName() << "', Alias '" << ccell2.GetAlias() << "' and Alias '" << ccell.GetAlias() << "'.";
                                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                        status = false; 
                                    }
                                }
                            }
                            else 										// Replace drive with Compare
                                masterCells[wfcGrpIdx][aliasGrpId] = ccell.GetID();
                        }
                    }
                }
            }
            
            // go through all cells
            for (cIdx = 0; cIdx < num_ccells; ++cIdx) {
                // get composite cell for the pin
                const UTLCCellSupport &ccell = parent.GetCompositeCell(pinIdx, cIdx);
                int gcellId = ccell.GetGCell().GetID();
                // Set partnerId to -1.  it should fall in to the mulitalias stuff and be resolved
                int partnerId = -1;
                int cpgid = parent.GetPatternNameSpace().GetID();
                // auto-insert
                wfcCPGIDs.insert(cpgid);
                int wfcGrpIdx = ccell.GetWFCGroupIndex();
                // check if there's a partner cell
                if (partnerId == -1) { // no partner
                    gcell_needs_resolved[gcellId] = true;
                }
                else { // partner exist
                    // partner cell has not been resolved
                    if (!gcell_needs_resolved[partnerId]) {
                        gcell_needs_resolved[gcellId] = true;
                    }
                }
                const UTLCCellSupport::UCellAliasInfoStruct cCellInfo = ccell.GetAliasInfo();
                bool isScanCell = cCellInfo.IsScan;
                // get lookup table
                PatternGroupLookup &lkTable = GetPatternGroupLookup(cpgid);
                // get pattern data
                int aliasGrpId = cCellInfo.AliasGroupId;
                int data = cCellInfo.AliasData;
                // get cell direction
                UTLCCellSupport::UCellAliasDirEnum aliasDir = cCellInfo.AliasDirection;
                DMD_WFCellType cellDir = GetCellDirection(aliasDir);
                int wfcGrpID = parent.GetGroup(pinDS, wfcGrpIdx).GetWFTName().GetID();
                // get compile mode for the cell
                if (lkTable.GetAliasGroupCompileMode(pinIdx, wfcGrpID, aliasGrpId) == DMD_COMPILE_NORMAL) {
                    // build up Pattern data lookup table.  Need to account for multiple data bits
                    lkTable.SetPatternData(pinIdx, gcellId, GetPortData(data, cellDir));
                    // WARNING:  This is a temporary solution till the composite cells merging in the generic layer is resolved.
                    SetLUDataOnNonActiveCell(parent.GetGroup(pinDS, wfcGrpIdx), pinIdx, gcellId, GetPortData(data, cellDir), lkTable);
                    // now set lookup data for slave(s)
                    for (int slvIdx = 0; slvIdx < _numPins; ++slvIdx) {
                        if ((slvIdx != pinIdx) && IsValidPin(slvIdx) && GetMasterPin(slvIdx) == pinIdx) { // matching slave(s)
                            // get composite cell for the pin
                            const UTLCCellSupport slavecell = parent.GetCompositeCell(slvIdx, cIdx);
                            const UTLCCellSupport::UCellAliasInfoStruct slaveCellInfo = slavecell.GetAliasInfo();
                            int slaveGcellId = slavecell.GetGCell().GetID();
                            int slaveData = slaveCellInfo.AliasData;
                            DMD_WFCellType lcellDir = GetCellDirection(slaveCellInfo.AliasDirection);
                            // build up Pattern data lookup table.  Need to account for multiple data bits
                            lkTable.SetPatternData(slvIdx, slaveGcellId, GetPortData(slaveData, lcellDir));
                            // WARNING:  This is a temporary solution till the composite cells merging in the generic layer is resolved.
                            SetLUDataOnNonActiveCell(parent.GetGroup(pinDS, wfcGrpIdx), slvIdx, slaveGcellId, GetPortData(slaveData, lcellDir), lkTable);
                        } // valid pin
                    } // valid group
                    // get WFCGroup data
                    DMD_PerPinWFCGroupData *perpinGrpData = _perpinData[pinIdx]->GetWFCGroupData(wfcGrpIdx);
                    if (perpinGrpData != NULL) {
                        // cell data is created if not already exists
                        DMD_CellData *cellData = perpinGrpData->GetCellData(gcellId);
                        // set name
                        cellData->SetName(ccell.GetWFCellName());
                        // set pattern group name
                        cellData->SetPatternGroupName (ccell.GetGCell().GetWFTName(pinIdx).GetPatternNameSpace().GetName());
                        cellData->SetCellDirection(cellDir);
                        // set alias grp id
                        cellData->SetAliasGrpId(aliasGrpId);
                        // set wfc group id
                        cellData->SetWFCGroupIndex(wfcGrpIdx);
                        // set cpgid
                        cellData->SetPatternGroupId(cpgid);
                        // check for combined aliases
                        const std::set <int> &aliasGrpCellIdxs = _perpinData[pinIdx]->GetAliasGroupCellIds(wfcGrpIdx, aliasGrpId);
                        bool isMultiAliasCell(aliasGrpCellIdxs.size() > 1);
                        if (isScanCell) { // this is a scan cell
                            cellData->SetScanCellFlag();
                            // only needs to resolve one cell per alias grp ID
                            const DMD_CellData *resolvedScanCell = perpinGrpData->GetResolvedScanCell(aliasGrpId);
                            if (resolvedScanCell) { // found a resolved scan cell
                                // keep track of resolved data
                                DMD_CopyResolvedData(resolvedScanCell, cellData);
                                // nothing else to do
                                continue;
                            }
                        }
                        else if (!gcell_needs_resolved[gcellId]) {
                            // alread resolved - copy partner's compiled info
                            DMD_CellData *partnerData = perpinGrpData->GetCellData(partnerId);
                            // keep track of resolved data
                            DMD_CopyResolvedData(partnerData, cellData);
                            // nothing else to do
                            continue;
                        }
                        else { // more than one cells (L/H/x...)
                            // only needs to resolve one cell per alias grp ID
                            const DMD_CellData *resolvedCell = perpinGrpData->GetResolvedAliasGrpCell(aliasGrpId);
                            if (resolvedCell) { // found a resolved scan cell
                                // keep track of resolved data
                                DMD_CopyResolvedData(resolvedCell, cellData);
                                // nothing else to do
                                continue;
                            }
                        }
                        // resolve the cell
                        const DMD_Gwids & gwids = perpinGrpData->GetGwidIds(aliasGrpId);
                        // do not proceed if cell is not used in pattern
                        if (gwids.empty()) {
                            continue; // nothing to do
                        }
                        // initialize marker set
                        ms.Config(DMD_TSET_RAM_SIZE);
                        fs.Config(DMD_FSET_RAM_SIZE);
                        for (DMD_Gwids::const_iterator gwidItr = gwids.begin(); gwidItr != gwids.end(); ++gwidItr) {
                            // timeset
                            unsigned int tset = tsetAlloc->GetHwLocation(*gwidItr, GetId());
                            if (tset >= DMD_TSET_RAM_SIZE) {
                                ostringstream errStr;
                                errStr << "Error reducing the Timing waveforms in '" << ccell.GetWFCellName()
                                       << "' defined in Pattern Setup '" << parent.GetParentName()
                                       << "' exceeds DPIN96 hardware limit on timesets.  The instrument supports maximum " << DMD_TSET_RAM_SIZE
                                       << " timeset combinations.";
                                // report
                                UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                status = false;
                                continue;
                            }
                            // insert to map
                            ms += tset;
                            // format set
                            unsigned int fset = fsetAlloc->GetHwLocation(*gwidItr, GetId());
                            if (fset >= DMD_TSET_RAM_SIZE) {
                                ostringstream errStr;
                                errStr << "Error reducing the Timing waveforms in '" << ccell.GetWFCellName()
                                       << "' defined in Pattern Setup '" << parent.GetParentName()
                                       << "' exceeds DPIN96 hardware limit on formatsets.  The instrument supports maximum " << DMD_FSET_RAM_SIZE
                                       << " formatset combinations.";
                                // report
                                UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                status = false;
                                continue;
                            }
                            // insert to map
                            fs += fset;
                            // same gwids on all pins
                            if (!gwidProcessed[*gwidItr]) { // build lookup tables
                                // get period for the group
                                DMD_PeriodData *pData = GetPeriodData(wfcGrpIdx);
                                // set lookup info
                                lkTable.SetTimeSetData(*gwidItr, tset);
                                lkTable.SetFmtSetData(*gwidItr, fset);
                                if (pData != NULL) {
                                    // add period ltsa
                                    pData->AddLTSA(tset);
                                }
                                // gwid added to lk table
                                gwidProcessed[*gwidItr] = true;
                            } // gwid processed
                        } // all gwids
                        // get unique ID for marker set
                        int unique_id = DMD_WFCMarkerManager::Instance()->Submit(ms);
                        // save marker info.
                        cellData->SetMsUniqueId(unique_id);
                        // get unique ID for marker set
                        unique_id = DMD_WFCMarkerManager::Instance()->Submit(fs);
                        // save format info.
                        cellData->SetFsUniqueId(unique_id);
                        // get unique ID for marker set
                        // cell format set
                        csc::UINT32 fsetData(0);
                        // resolve cell
                        if ((cellDir == DMD_INPUTCELL) || (cellDir == DMD_MASKCELL)) { // input or mask
                            int hwTypeId = ccell.GetTranslationTableId(UTL_DriveWFType, GetFirstHwType(), "D96");
                            if (hwTypeId >= 0) {
                                int num_events(0);
                                const char * expr1Name(NULL), *expr2Name(NULL);
                                char * buff(NULL);
                                // loop through all events
                                std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                                num_events = ccell.GetWaveformInfo(UTL_DriveWFType, wfInfo);
                                for (int eIdx = 1; eIdx < num_events; ++eIdx) {
                                    // get timing expression
                                    std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[eIdx];
                                    const UTL::Expression &expr = evtPair.second;
                                    UTL_StateType evt = evtPair.first;
                                    int tgIndex = GetAvailableDriveGenerator(pinIdx);
                                    if (tgIndex == -1) {
                                        ostringstream errStr;
                                        errStr << "Error reducing the Drive waveform in '" << ccell.GetWFCellName()
                                               << "' used in Pattern Setup '" << parent.GetParentName()
                                               << "'.  Total number of waveform edge combinations exceeds the hardware limit for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                               << "' on DPIN96.  Maximum number of Drive and Compare edge combinations is "
                                               << DMD_NUM_TGS << " per signal.";
                                        // report
                                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                        status = false;
                                        continue;
                                    }
                                    int exprHandle = GetLocalExprHandle (parent, expr, ccell.GetWFRowId(), eIdx, UTL_DriveWFType);
                                    // add event expression
                                    cellData->SetTsetExpr(tgIndex, expr);

                                    DMD_FmtMuxData *mData;
                                    mData = StateTypeToMuxData(evt);

                                    cellData->AddFmtMuxData(tgIndex, mData);
                                    // build fset data word
                                    fsetData |= (mData->GetFset() << (tgIndex * DMD_FSET_RAM_FIELD));
                                    // get master pin expression
                                    int masterExprId = GetMasterPinLocalExprId(pinIdx);
                                    // I could just generate pin MCL at this point
                                    if (_PinMCLHandle == -1)
                                        _PinMCLHandle = parent.AllocateMclHandle();
                                    if (masterExprId != -1) {
                                        parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetLocalExpression (masterExprId), parent.GetLocalExpression (exprHandle), unique_id);
                                    }
                                    else {
                                        parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetPinExpr (pinIdx), parent.GetLocalExpression (exprHandle), unique_id);
                                    }
                                } // all events
                            }
                            // mask cell may contain strobes
                            if (cellDir == DMD_MASKCELL) {
                                // resolve strobes if any
                                hwTypeId = ccell.GetTranslationTableId(UTL_CompareWFType, GetFirstHwType(), "D96");
                                if (hwTypeId >= 0) {
                                    int num_events(0);
                                    // loop through all events
                                    std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                                    num_events = ccell.GetWaveformInfo(UTL_CompareWFType, wfInfo);
                                    for (int eIdx = 1; eIdx < num_events; ++eIdx) {
                                        // get timing expression
                                        std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[eIdx];
                                        const UTL::Expression &expr = evtPair.second;
                                        UTL_StateType evt = evtPair.first;
                                        int tgIndex = GetAvailableCompareGenerator(pinIdx, (evt == UTL_CP_F) ? true : (evt == UTL_CP_FNOT) ? true : false);
                                        if (tgIndex == -1) {
                                            ostringstream errStr;
                                            errStr << "Error reducing the Compare waveform in '" << ccell.GetWFCellName()
                                                   << "' used in Pattern Setup '" << parent.GetParentName()
                                                   << "'.  Total number of waveform edge combinations exceeds the hardware limit for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                                   << "' on DPIN96.  Maximum number of Drive and Compare edge combinations is "
                                                   << DMD_NUM_TGS << " per signal.";
                                            // report
                                            UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                            status = false;
                                            continue;
                                        }
                                        int exprHandle = GetLocalExprHandle (parent, expr, ccell.GetWFRowId(), eIdx, UTL_CompareWFType);
                                        // add event expression
                                        cellData->SetTsetExpr(tgIndex, expr);
                                        // convert statetype to hw state
                                        DMD_FmtMuxData *mData;
                                        mData = StateTypeToMuxData(evt);
                                        // add to cell data
                                        cellData->AddFmtMuxData(tgIndex, mData);
                                        // build fset data word
                                        fsetData |= (mData->GetFset() << (tgIndex * DMD_FSET_RAM_FIELD));
                                        // get master pin expression
                                        int masterExprId = GetMasterPinLocalExprId(pinIdx);
                                        // I could just generate pin MCL at this point
                                        if (_PinMCLHandle == -1)
                                            _PinMCLHandle = parent.AllocateMclHandle();
                                        if (masterExprId != -1) {
                                            parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetLocalExpression (masterExprId), parent.GetLocalExpression (exprHandle), unique_id);
                                        }
                                        else {
                                            parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetPinExpr (pinIdx), parent.GetLocalExpression (exprHandle), unique_id);
                                        }
                                    } // all events
                                } // valid wf
                                else if (isMultiAliasCell) {
                                    // for all cells in alias group
                                    for (std::set <int>::const_iterator lcellItr = aliasGrpCellIdxs.begin(); lcellItr != aliasGrpCellIdxs.end(); ++lcellItr) {
                                        int cellIdx = *lcellItr;
                                        if (cellIdx != cIdx) { // resolve strobes from one other cells in group
                                            // get composite cell for the pin
                                            const UTLCCellSupport &lcell = parent.GetCompositeCell(pinIdx, cellIdx);
                                            hwTypeId = lcell.GetTranslationTableId(UTL_CompareWFType, GetFirstHwType(), "D96");
                                            if (hwTypeId >= 0) {
                                                int num_events(0);
                                                // loop through all events
                                                std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                                                num_events = ccell.GetWaveformInfo(UTL_CompareWFType, wfInfo);
                                                for (int eIdx = 1; eIdx < num_events; ++eIdx) {
                                                    // get timing expression
                                                    std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[eIdx];
                                                    const UTL::Expression &expr = evtPair.second;
                                                    UTL_StateType evt = evtPair.first;
                                                    int tgIndex = GetAvailableCompareGenerator(pinIdx, (evt == UTL_CP_F) ? true : (evt == UTL_CP_FNOT) ? true : false);
                                                    if (tgIndex == -1) {
                                                        ostringstream errStr;
                                                        errStr << "Error reducing the Compare waveform in '" << ccell.GetWFCellName()
                                                               << "' used in Pattern Setup '" << parent.GetParentName()
                                                               << "'.  Total number of waveform edge combinations exceeds the hardware limit for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                                               << "' on DPIN96.  Maximum number of Drive and Compare edge combinations is "
                                                               << DMD_NUM_TGS << " per signal.";
                                                        // report
                                                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                                        status = false;
                                                        continue;
                                                    }
                                                    int exprHandle = GetLocalExprHandle (parent, expr, ccell.GetWFRowId(), eIdx, UTL_CompareWFType);
                                                    // add event expression
                                                    cellData->SetTsetExpr(tgIndex, expr);
                                                    // convert statetype to hw state
                                                    DMD_FmtMuxData *mData;
                                                    mData = StateTypeToMuxData(evt);
                                                    // add to cell data
                                                    cellData->AddFmtMuxData(tgIndex, mData);
                                                    // build fset data word
                                                    fsetData |= (mData->GetFset() << (tgIndex * DMD_FSET_RAM_FIELD));
                                                    // get master pin expression
                                                    int masterExprId = GetMasterPinLocalExprId(pinIdx);
                                                    // I could just generate pin MCL at this point
                                                    if (_PinMCLHandle == -1)
                                                        _PinMCLHandle = parent.AllocateMclHandle();
                                                    if (masterExprId != -1) {
                                                        parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetLocalExpression (masterExprId), parent.GetLocalExpression (exprHandle), unique_id);
                                                    }
                                                    else {
                                                        parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetPinExpr (pinIdx), parent.GetLocalExpression (exprHandle), unique_id);
                                                    }
                                                } // all events
                                                break; // only once
                                            } // valid wf
                                        }
                                    }
                                }
                            } // isScanCell
                        } // drive cell
                        else if (cellDir == DMD_OUTPUTCELL) {
                            // Drive Off
                            int hwTypeId = ccell.GetTranslationTableId(UTL_DriveWFType, GetFirstHwType(), "D96");
                            if (hwTypeId >= 0) {
                                int num_events(0);
                                // loop through all events
                                std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                                num_events = ccell.GetWaveformInfo(UTL_DriveWFType, wfInfo);
                                for (int eIdx = 1; eIdx < num_events; ++eIdx) {
                                    // get timing expression
                                    std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[eIdx];
                                    const UTL::Expression &expr = evtPair.second;
                                    UTL_StateType evt = evtPair.first;
                                    if (evt == UTL_DR_OFF) { // only support driveoff on output cells
                                        int tgIndex = GetAvailableDriveGenerator(pinIdx);
                                        if (tgIndex == -1) {
                                            ostringstream errStr;
                                            errStr << "Error reducing the Drive waveform in '" << ccell.GetWFCellName()
                                                   << "' used in Pattern Setup '" << parent.GetParentName()
                                                   << "'.  Total number of waveform edge combinations exceeds the hardware limit for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                                   << "' on DPIN96.  Maximum number of Drive and Compare edge combinations is "
                                                   << DMD_NUM_TGS << " per signal.";
                                            // report
                                            UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                            status = false;
                                            continue;
                                        }
                                        int exprHandle = GetLocalExprHandle (parent, expr, ccell.GetWFRowId(), eIdx, UTL_DriveWFType);
                                        // add event expression
                                        cellData->SetTsetExpr(tgIndex, expr);
                                        // convert statetype to hw state
                                        DMD_FmtMuxData *mData = StateTypeToMuxData(evt);
                                        cellData->AddFmtMuxData(tgIndex, mData);
                                        // build fset data word
                                        fsetData |= (mData->GetFset() << (tgIndex * DMD_FSET_RAM_FIELD));
                                        // get master pin expression
                                        int masterExprId = GetMasterPinLocalExprId(pinIdx);
                                        // I could just generate pin MCL at this point
                                        if (_PinMCLHandle == -1)
                                            _PinMCLHandle = parent.AllocateMclHandle();
                                        if (masterExprId != -1) {
                                            parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetLocalExpression (masterExprId), parent.GetLocalExpression (exprHandle), unique_id);
                                        }
                                        else {
                                            parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetPinExpr (pinIdx), parent.GetLocalExpression (exprHandle), unique_id);
                                        }
                                    } // drive off
                                } // all events
                            } // drive wf
                            // compare cell
                            hwTypeId = ccell.GetTranslationTableId(UTL_CompareWFType, GetFirstHwType(), "D96");
                            if (hwTypeId >= 0) {
                                int num_events(0);
                                // loop through all events
                                std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                                num_events = ccell.GetWaveformInfo(UTL_CompareWFType, wfInfo);
                                for (int eIdx = 1; eIdx < num_events; ++eIdx) {
                                    // get timing expression
                                    std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[eIdx];
                                    const UTL::Expression &expr = evtPair.second;
                                    UTL_StateType evt = evtPair.first;
                                    int tgIndex = GetAvailableCompareGenerator(pinIdx, (evt == UTL_CP_F) ? true : (evt == UTL_CP_FNOT) ? true : false);
                                    if (tgIndex == -1) {
                                        ostringstream errStr;
                                        errStr << "Error reducing the Compare waveform in '" << ccell.GetWFCellName()
                                               << "' used in Pattern Setup '" << parent.GetParentName()
                                               << "'.  Total number of waveform edge combinations exceeds the hardware limit for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                               << "' on DPIN96.  Maximum number of Drive and Compare edge combinations is "
                                               << DMD_NUM_TGS << " per signal.";
                                        // report
                                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                        status = false;
                                        continue;
                                    }
                                    int exprHandle = GetLocalExprHandle (parent, expr, ccell.GetWFRowId(), eIdx, UTL_CompareWFType);
                                    // add event expression
                                    cellData->SetTsetExpr(tgIndex, expr);
                                    // convert statetype to hw state
                                    DMD_FmtMuxData *mData;
                                    mData = StateTypeToMuxData(evt);
                                    // add to cell data
                                    cellData->AddFmtMuxData(tgIndex, mData);
                                    // build fset data word
                                    fsetData |= (mData->GetFset() << (tgIndex * DMD_FSET_RAM_FIELD));
                                    // get master pin expression
                                    int masterExprId = GetMasterPinLocalExprId(pinIdx);
                                    // I could just generate pin MCL at this point
                                    if (_PinMCLHandle == -1)
                                        _PinMCLHandle = parent.AllocateMclHandle();
                                    if (masterExprId != -1) {
                                        parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetLocalExpression (masterExprId), parent.GetLocalExpression (exprHandle), unique_id);
                                    }
                                    else {
                                        parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetPinExpr (pinIdx), parent.GetLocalExpression (exprHandle), unique_id);
                                    }
                                } // all events
                            }
                        } // compare cell
                        else { // bidirect
                            int hwTypeId = ccell.GetTranslationTableId(UTL_DriveWFType, GetFirstHwType(), "D96");
                            if (hwTypeId >= 0) {
                                const char * expr1Name(NULL), *expr2Name(NULL);
                                char * buff(NULL);
                                int num_events(0);
                                // loop through all events
                                std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                                num_events = ccell.GetWaveformInfo(UTL_DriveWFType, wfInfo);
                                for (int eIdx = 1; eIdx < num_events; ++eIdx) {
                                    // get timing expression
                                    std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[eIdx];
                                    const UTL::Expression &expr = evtPair.second;
                                    UTL_StateType evt = evtPair.first;
                                    int tgIndex = GetAvailableDriveGenerator(pinIdx);
                                    if (tgIndex == -1) {
                                        ostringstream errStr;
                                        errStr << "Error reducing the Drive waveform in '" << ccell.GetWFCellName()
                                               << "' used in Pattern Setup '" << parent.GetParentName()
                                               << "'.  Total number of waveform edge combinations exceeds the hardware limit for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                               << "' on DPIN96.  Maximum number of Drive and Compare edge combinations is "
                                               << DMD_NUM_TGS << " per signal.";
                                        // report
                                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                        status = false;
                                        continue;
                                    }
                                    int exprHandle = GetLocalExprHandle (parent, expr, ccell.GetWFRowId(), eIdx, UTL_DriveWFType);
                                    // add event expression
                                    cellData->SetTsetExpr(tgIndex, expr);
                                    // convert statetype to hw state
                                    DMD_FmtMuxData *mData;
                                    mData = StateTypeToMuxData(evt);
                                    cellData->AddFmtMuxData(tgIndex, mData);
                                    // build fset data word
                                    fsetData |= (mData->GetFset() << (tgIndex * DMD_FSET_RAM_FIELD));
                                    // get master pin expression
                                    int masterExprId = GetMasterPinLocalExprId(pinIdx);
                                    // I could just generate pin MCL at this point
                                    if (_PinMCLHandle == -1)
                                        _PinMCLHandle = parent.AllocateMclHandle();
                                    if (masterExprId != -1) {
                                        parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetLocalExpression (masterExprId), parent.GetLocalExpression (exprHandle), unique_id);
                                    }
                                    else {
                                        parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetPinExpr (pinIdx), parent.GetLocalExpression (exprHandle), unique_id);
                                    }
                                } // all events
                            }
                            // now resolve compare events
                            hwTypeId = ccell.GetTranslationTableId(UTL_CompareWFType, GetFirstHwType(), "D96");
                            if (hwTypeId >= 0) {
                                int num_events(0);
                                // loop through all events
                                std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                                num_events = ccell.GetWaveformInfo(UTL_CompareWFType, wfInfo);
                                for (int eIdx = 1; eIdx < num_events; ++eIdx) {
                                    // get timing expression
                                    std::pair <UTL_StateType, UTL::Expression> evtPair = wfInfo[eIdx];
                                    const UTL::Expression &expr = evtPair.second;
                                    UTL_StateType evt = evtPair.first;
                                    int tgIndex = GetAvailableCompareGenerator(pinIdx, (evt == UTL_CP_F) ? true : (evt == UTL_CP_FNOT) ? true : false);
                                    if (tgIndex == -1) {
                                        ostringstream errStr;
                                        errStr << "Error reducing the Compare waveform in '" << ccell.GetWFCellName()
                                               << "' used in Pattern Setup '" << parent.GetParentName()
                                               << "'.  Total number of waveform edge combinations exceeds the hardware limit for Pin '" << DMD_GetPinNameFromPgid(pinIdx)
                                               << "' on DPIN96.  Maximum number of Drive and Compare edge combinations is "
                                               << DMD_NUM_TGS << " per signal.";
                                        // report
                                        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                                        status = false;
                                        continue;
                                    }
                                    int exprHandle = GetLocalExprHandle (parent, expr, ccell.GetWFRowId(), eIdx, UTL_CompareWFType);
                                    // add event expression
                                    cellData->SetTsetExpr(tgIndex, expr);
                                    // convert statetype to hw state
                                    DMD_FmtMuxData *mData;
                                    mData = StateTypeToMuxData(evt);
                                    // add to cell data
                                    cellData->AddFmtMuxData(tgIndex, mData);
                                    // build fset data word
                                    fsetData |= (mData->GetFset() << (tgIndex * DMD_FSET_RAM_FIELD));
                                    // get master pin expression
                                    int masterExprId = GetMasterPinLocalExprId(pinIdx);
                                    // I could just generate pin MCL at this point
                                    if (_PinMCLHandle == -1)
                                        _PinMCLHandle = parent.AllocateMclHandle();
                                    if (masterExprId != -1) {
                                        parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetLocalExpression (masterExprId), parent.GetLocalExpression (exprHandle), unique_id);
                                    }
                                    else {
                                        parent.AddMarkerHardwareCell (_PinMCLHandle, GetFirstHwType (), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam (tgIndex), parent.GetPinExpr (pinIdx), parent.GetLocalExpression (exprHandle), unique_id);
                                    }
                                } // all events
                            }
                        } // bidirect
                        std::vector <int> unUsed;
                        // now load unused barrels with don't cares
                        GetUnusedGeneratorIndexes(pinIdx, unUsed);
                        // convert statetype to hw state
                        DMD_FmtMuxData *mData = StateTypeToMuxData(UTL_XCARE);
                        // for all unused tgs
                        for (std::vector <int>::iterator uItr = unUsed.begin(); uItr != unUsed.end(); ++uItr) {
                            cellData->AddFmtMuxData(*uItr, mData);
                            // 0x40 (6th bit)
                            fsetData |= (mData->GetFset() << (*uItr * DMD_FSET_RAM_FIELD));
                        } // unused events
                        // build fset cache
                        DMD_TGDataList &pinData(_perpinFsetData[pinIdx]);
                        // number of hw locations
                        int num_fset(0);
                        int *fsetList = fs.GetList(num_fset);
                        if (fsetList != NULL) {
                            // build pin data
                            for (int fsIdx = 0; fsIdx < num_fset; ++fsIdx) {
                                // set perpin fset vector
                                pinData[fsetList[fsIdx]] = fsetData;
                            }
                        }
                        // save fset data
                        cellData->SetFsetData(fsetData);
                        // mark cell as resolved
                        cellData->SetResolved();
                        // clear marker set
                        ms.Clear();
                        // clear format set
                        fs.Clear();
                    } // valid grp for the given cell
                }
                else { // DMD_COMPILE_MULTIWAVEFORM (compile mode 1) - multi waveform support
                    // get WFCGroup data
//                    if (_debugPrint)
//                        std::cout << "  Ccell Idx -> " << cIdx << ", GcellId -> " << gcellId << ", Alias -> " << cCellInfo.Alias << ":  ";
                    DMD_PerPinWFCGroupData *perpinGrpData = _perpinData[pinIdx]->GetWFCGroupData(wfcGrpIdx);
                    if (perpinGrpData == NULL || aliasGrpCellsResolved[wfcGrpIdx][aliasGrpId]) {
                        if (perpinGrpData != NULL) {
                            // cell data is created if not already exists
                            DMD_CellData *cellData = perpinGrpData->GetCellData(gcellId);
                            // set name
                            cellData->SetName(ccell.GetWFCellName());
                            // set pattern group name
                            cellData->SetPatternGroupName (ccell.GetGCell().GetWFTName(pinIdx).GetPatternNameSpace().GetName());
                            cellData->SetCellDirection(cellDir);
                            // set alias grp id
                            cellData->SetAliasGrpId(aliasGrpId);
                            // set wfc group id
                            cellData->SetWFCGroupIndex(wfcGrpIdx);
                            // only needs to resolve one cell per alias grp ID
                            const DMD_CellData *resolvedCell = perpinGrpData->GetResolvedAliasGrpCell(aliasGrpId);
                            if (resolvedCell) { // found a resolved scan cell
                                // keep track of resolved data
                                DMD_CopyResolvedData(resolvedCell, cellData);
                            }
                        }
//                        std::cout << " *** Move to next cell *** " << std::endl;
                        continue; // move to next cell
                    }

                    const DMD_Gwids & gwids = perpinGrpData->GetGwidIds(aliasGrpId);
                    // do not proceed if cell is not used in pattern
                    if (gwids.empty()) {
//                        std::cout << " *** Gwid is empty *** " << std::endl;
                        continue; // nothing to do
                    }
                    // initialize marker set
                    ms.Config(DMD_TSET_RAM_SIZE);
                    fs.Config(DMD_FSET_RAM_SIZE);
                    for (DMD_Gwids::const_iterator gwidItr = gwids.begin(); gwidItr != gwids.end(); ++gwidItr) {
                        // timeset
                        unsigned int tset = tsetAlloc->GetHwLocation(*gwidItr, GetId());
                        if (tset >= DMD_TSET_RAM_SIZE) {
                            ostringstream errStr;
                            errStr << "Error reducing the Timing waveforms in '" << ccell.GetWFCellName()
                                   << "' defined in Pattern Setup '" << parent.GetParentName()
                                   << "' exceeds DPIN96 hardware limit on timesets.  The instrument supports maximum " << DMD_TSET_RAM_SIZE
                                   << " timeset combinations.";
                            // report
                            UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                            status = false;
                            continue;
                        }
                        // insert to map
                        ms += tset;
                        // format set
                        unsigned int fset = fsetAlloc->GetHwLocation(*gwidItr, GetId());
                        if (fset >= DMD_TSET_RAM_SIZE) {
                            ostringstream errStr;
                            errStr << "Error reducing the Timing waveforms in '" << ccell.GetWFCellName()
                                   << "' defined in Pattern Setup '" << parent.GetParentName()
                                   << "' exceeds DPIN96 hardware limit on formatsets.  The instrument supports maximum " << DMD_FSET_RAM_SIZE
                                   << " formatset combinations.";
                            // report
                            UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Advisory, errStr.str().c_str());
                            status = false;
                            continue;
                        }
                        // insert to map
                        fs += fset;
                        // same gwids on all pins
                        if (!gwidProcessed[*gwidItr]) { // build lookup tables
                            // get period for the group
                            DMD_PeriodData *pData = GetPeriodData(wfcGrpIdx);
                            // set lookup info
                            lkTable.SetTimeSetData(*gwidItr, tset);
                            lkTable.SetFmtSetData(*gwidItr, fset);
                            if (pData != NULL) {
                                // add period ltsa
                                pData->AddLTSA(tset);
                            }
                            // gwid added to lk table
                            gwidProcessed[*gwidItr] = true;
                        } // gwid processed
                    } // all gwids

                    // get unique ID for marker set
                    int ms_uniqueId = DMD_WFCMarkerManager::Instance()->Submit(ms);
                    int fs_uniqueId = DMD_WFCMarkerManager::Instance()->Submit(fs);
                    // cell data is created if not already exists
                    DMD_CellData *cellData = perpinGrpData->GetCellData(gcellId);
                    // save ts/fs unique ids
                    cellData->SetMsUniqueId(ms_uniqueId);
                    cellData->SetFsUniqueId(fs_uniqueId);
                    cellData->SetCellDirection(cellDir);
                    bool mergedOnOffEdge = _perpinData[pinIdx]->AliasGrpHasSameOnOffTiming(wfcGrpIdx, aliasGrpId);
                    bool mergedDriveDataDriveOffEdge = _perpinData[pinIdx]->AliasGrpHasMergedDriveDataDriveOffTiming(wfcGrpIdx, aliasGrpId);
                    // note these are indexes, not ids
                    const std::set <int> &aliasGrpCellIdxs = _perpinData[pinIdx]->GetAliasGroupCellIds(wfcGrpIdx, aliasGrpId);
                    if (_debugPrint) {
                        std::cout << "Mode 1 WFCell " << ccell.GetWFCellName() << ", WFCGroupIdx = " << wfcGrpIdx << ", AliasGrpId = " << aliasGrpId << ", ";
                    }
                    // for all cells in alias group
                    for (std::set<int>::const_iterator lcellItr = aliasGrpCellIdxs.begin(); lcellItr != aliasGrpCellIdxs.end(); ++lcellItr) {
                        int cellIdx = *lcellItr;
                        // get composite cell for the pin
                        const UTLCCellSupport &lcell = parent.GetCompositeCell(pinIdx, cellIdx);
                        int lcellId = lcell.GetGCell().GetID();
                        // cell data is created if not already exists
                        DMD_CellData *lcellData = perpinGrpData->GetCellData(lcellId);
                        // set name
                        lcellData->SetName(lcell.GetWFCellName());
                        // set pattern group name
                        lcellData->SetPatternGroupName(lcell.GetGCell().GetWFTName(pinIdx).GetPatternNameSpace().GetName());
                        // set alias grp id
                        lcellData->SetAliasGrpId(aliasGrpId);
                        // set wfc group id
                        lcellData->SetWFCGroupIndex(wfcGrpIdx);
                        // set cpgid
                        lcellData->SetPatternGroupId(cpgid);
                        // Get the number of data bits used for the alias...
                        int numDataBits = GetAliasNumDataBits(parent, pinIdx, lcell.GetAlias());
                        if (_debugPrint) {
                            std::cout << "Pin = " << DMD_GetPinNameFromPgid(pinIdx) << " cellIdx = " << cellIdx << ", gcellId = " << lcellId << ", alias = " << lcellData->GetAlias() << ", data bits used = " << numDataBits << ", ";
                        }
                        // get local cell direction
                        UTLCCellSupport::UCellAliasInfoStruct lcellInfo = lcell.GetAliasInfo();
                        cellDir = GetCellDirection(lcellInfo.AliasDirection);
                        // build up Pattern data lookup table
                        unsigned char portData = GetPortDataForMode1(lcellInfo.AliasData, cellDir, numDataBits);
                        if (_debugPrint) {
                            std::cout << "Port Data (ONM) = " << (int) portData << " ... ";
                        }
                        lkTable.SetPatternData(pinIdx, lcellId, portData);
                        // now set lookup data for slave(s)
                        for (int slvIdx = 0; slvIdx < _numPins; ++slvIdx) {
                            if ((slvIdx != pinIdx) && IsValidPin(slvIdx) && GetMasterPin(slvIdx) == pinIdx) { // matching slave(s)
                                // get composite cell for the pin
                                const UTLCCellSupport slavecell = parent.GetCompositeCell(slvIdx, cellIdx);
                                const UTLCCellSupport::UCellAliasInfoStruct slaveCellInfo = slavecell.GetAliasInfo();
                                // update master pin with slave attributes if effective GCell is not already in master pin
                                UTLGCellSupport xlateGcell = slavecell.GetGCell().ConvertGCell(slvIdx, pinIdx);
                                if (xlateGcell.Valid() && (perpinGrpData->IsGCellUsed(xlateGcell.GetID()) == false)) {	// GCell found on slave that is not in master pin
                                    perpinGrpData->AddCellData (xlateGcell.GetID(), cellIdx, 0, xlateGcell.GetAlias(pinIdx));
                                    DMD_PerPinDataMap::iterator oppDataItr = _perpinData.find(slvIdx);
                                    if (oppDataItr != _perpinData.end()) {
                                        int my_iotype = _perpinData[pinIdx]->AliasGrpIOType(slavecell.GetWFCGroupIndex(), lcellInfo.AliasGroupId);
 	                                 // update MP IOtype to catch other direction information from slaves
                                        _perpinData[pinIdx]->SetAliasGrpIOType(slavecell.GetWFCGroupIndex(), lcellInfo.AliasGroupId,
                                                              _perpinData[slvIdx]->AliasGrpIOType(slavecell.GetWFCGroupIndex(), slaveCellInfo.AliasGroupId));
                                        if (my_iotype != _perpinData[pinIdx]->AliasGrpIOType(slavecell.GetWFCGroupIndex(), lcellInfo.AliasGroupId)) {	// added more than data variation
                                            // check to see if on / off timing can be shared
                                            std::vector <std::pair <UTL_StateType, UTL::Expression> > wfInfo;
                                            UTL::Expression on_ee = UTL_VOID, off_ee = UTL_VOID;
                                            int num_events = lcell.GetWaveformInfo(UTL_DriveWFType, wfInfo);
                                            for (int ev = 1; ev < num_events; ev++) {
                                                if (UTL_IsDriverON(wfInfo[ev].first)) {
                                                    on_ee = wfInfo[ev].second;
                                                    break;
                                                }
                                            }
                                            num_events = lcell.GetWaveformInfo(UTL_CompareWFType, wfInfo);
                                            for (int ev = 1; ev < num_events; ev++) {
                                                if (UTL_IsDriverOFF(wfInfo[ev].first)) {
                                                    off_ee = wfInfo[ev].second;
                                                    break;
                                                }
                                            }
                                            if (on_ee.Valid() && off_ee.Valid() && on_ee.SameComposition(off_ee)) {
                                                _perpinData[pinIdx]->SetAliasGrpMergedDriveOnDriveOffTiming(wfcGrpIdx, cCellInfo.AliasGroupId);
                                                mergedOnOffEdge = true;		// This was already cached above
                                            }
                                        }
                                    }
                                }

                                int slaveGcellId = slavecell.GetGCell().GetID();
                                int slaveData = slaveCellInfo.AliasData;
                                DMD_WFCellType lcellDir = GetCellDirection(slaveCellInfo.AliasDirection);
                                // Get the number of data bits used for the alias...
                                int slvNumDataBits = GetAliasNumDataBits(parent, slvIdx, slavecell.GetAlias());
                                // build up Pattern data lookup table
                                lkTable.SetPatternData(slvIdx, slaveGcellId, GetPortDataForMode1(slaveData, GetCellDirection(slaveCellInfo.AliasDirection), slvNumDataBits));
                            } // valid pin
                        } // all slave pins
                        // only one cell in group needs to be resolved
                        if (aliasGrpCellsResolved[wfcGrpIdx][aliasGrpId] || (lcell.GetID() != masterCells[wfcGrpIdx][aliasGrpId])) {
                            // nothing else to do
                            continue;
                        }
                        // resolve alias group cells
                        { // START NEW SCOPE
                            if (_debugPrint) {
                                char alias = lcellInfo.Alias;
                                cout << endl << " ** alias " << alias << " **" << endl;
                            }
                            DMD_WFAliasGroupCellType ioType = (DMD_WFAliasGroupCellType) _perpinData[pinIdx]->AliasGrpIOType(wfcGrpIdx, aliasGrpId);
#if 0
                            DMD_WfInfoList wfInfoDbg;
                            // loop through all events
                            cout << "Drive Events -> ";
                            int numEventsDbg = lcell.GetWaveformInfo(UTL_DriveWFType, wfInfoDbg);
                            for (int leIdx = 1; leIdx < numEventsDbg; ++leIdx) {
                                DMD_StateTypeExpressionPair evtPair = wfInfoDbg[leIdx];
                                UTL_StateType evt = evtPair.first;
                                cout << evt << ", ";
                            }
                            cout << "    ";
                            // loop through all events
                            cout << "Compare Events -> ";
                            numEventsDbg = lcell.GetWaveformInfo(UTL_CompareWFType, wfInfoDbg);
                            for (int leIdx = 1; leIdx < numEventsDbg; ++leIdx) {
                                DMD_StateTypeExpressionPair evtPair = wfInfoDbg[leIdx];
                                UTL_StateType evt = evtPair.first;
                                cout << evt << ", ";
                            }
                            cout << endl;
#endif
                            if (reservedTgs == DMD_RESERVED_TG_BOTH) {
//                                cout << "Process Compare events first !!!" << endl;
                                if ((ioType == DMD_ALIAS_GROUP_OUTPUT) || (ioType == DMD_ALIAS_GROUP_BIDIRECT)) {
                                    // now resolve compare events
                                    int hwTypeId = ccell.GetTranslationTableId(UTL_CompareWFType, GetFirstHwType(), "D96");
                                    if (hwTypeId >= 0) {
                                        int aliasData = lcellInfo.AliasData;
                                        bool myStatus = ProcessAllCompareEvents (parent, ccell, pinIdx, aliasData, cellData, mergedOnOffEdge, true);
                                        if (!myStatus)
                                            status = false;
                                    } // valid compare wf
                                } // ioType
                                if ((ioType == DMD_ALIAS_GROUP_INPUT) || (ioType == DMD_ALIAS_GROUP_BIDIRECT)) {
                                    // resolve drive events
                                    int hwTypeId = ccell.GetTranslationTableId(UTL_DriveWFType, GetFirstHwType(), "D96");
                                    if (hwTypeId >= 0) {
                                        bool myStatus = ProcessAllDriveEvents (parent, ccell, pinIdx, cellData, mergedDriveDataDriveOffEdge, ioType);
                                        if (!myStatus)
                                            status = false;
                                    } // valid drive wf
                                } // ioType
                            } // if (reservedTgs == DMD_RESERVED_TG_BOTH)
                            else {
//                                cout << "Process Drive events first !!!" << endl;
                                if ((ioType == DMD_ALIAS_GROUP_INPUT) || (ioType == DMD_ALIAS_GROUP_BIDIRECT)) {
                                    // resolve drive events
                                    int hwTypeId = ccell.GetTranslationTableId(UTL_DriveWFType, GetFirstHwType(), "D96");
                                    if (hwTypeId >= 0) {
                                        bool myStatus = ProcessAllDriveEvents (parent, ccell, pinIdx, cellData, mergedDriveDataDriveOffEdge, ioType);
                                        if (!myStatus)
                                            status = false;
                                    } // valid drive wf
                                } // ioType
                                if ((ioType == DMD_ALIAS_GROUP_OUTPUT) || (ioType == DMD_ALIAS_GROUP_BIDIRECT)) {
                                    // now resolve compare events
                                    int hwTypeId = ccell.GetTranslationTableId(UTL_CompareWFType, GetFirstHwType(), "D96");
                                    if (hwTypeId >= 0) {
                                        int aliasData = lcellInfo.AliasData;
                                        bool myStatus = ProcessAllCompareEvents (parent, ccell, pinIdx, aliasData, cellData, mergedOnOffEdge, false);
                                        if (!myStatus)
                                            status = false;
                                    } // valid compare wf
                                } // ioType
                            } // if .. else (allocate drive TG's first
                            // resolve only one cell in alias group - mark as resolved
                            aliasGrpCellsResolved[wfcGrpIdx][aliasGrpId] = true;
                        } // END NEW SCOPE
                    } // all cells in alias group
                    if (_debugPrint) {
                        std::cout << std::endl;
                    }
                    std::vector<int> unUsed;
                    // now load unused barrels with don't cares
                    GetUnusedGeneratorIndexes(pinIdx, unUsed);
                    // convert statetype to hw state
                    DMD_FmtMuxData *mData = StateTypeToMuxData(UTL_XCARE, true);
                    // for all unused tgs
                    for (std::vector<int>::iterator uItr = unUsed.begin(); uItr != unUsed.end(); ++uItr) {
                        cellData->AddFmtMuxData(*uItr, mData);
                    } // unused events
                    // cell format set
                    csc::UINT32 fsetData(0);
                    // get master pin expression
                    int masterExprId = GetMasterPinLocalExprId(pinIdx);
                    // Now create formatsets, MCLs...
                    for (int tgIdx = 0; tgIdx < DMD_NUM_TGS; ++tgIdx) { // all four tgs
                        // get format mux data
                        const DMD_FmtMuxData *tgData = cellData->GetFmtMuxData(tgIdx);
                        if (tgData == NULL) { // reseved tg may not be used
                            tgData = mData; // set to noop
                            cellData->AddFmtMuxData(tgIdx, mData);
                        }
                        // build fset data word
                        fsetData |= (tgData->GetFset() << (tgIdx * DMD_FSET_RAM_FIELD));
                        if (tgData->IsNoOp()) {
                            continue; // do not clutter MCLs with noops
                        }
                        const UTL::Expression &tgExpr = cellData->GetExpression(tgIdx);
                        if (_PinMCLHandle == -1)
                            _PinMCLHandle = parent.AllocateMclHandle();
                        if (masterExprId != -1) {
                            parent.AddMarkerHardwareCell(_PinMCLHandle, GetFirstHwType(), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam(tgIdx), parent.GetLocalExpression(masterExprId), tgExpr, fs_uniqueId);
                        }
                        else {
                            parent.AddMarkerHardwareCell(_PinMCLHandle, GetFirstHwType(), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, GetTGParam(tgIdx), parent.GetPinExpr(pinIdx), tgExpr, fs_uniqueId);
                        }
                    } // 4 tgs
                    // build fset cache
                    DMD_TGDataList &pinData(_perpinFsetData[pinIdx]);
                    // number of hw locations
                    int num_fset(0);
                    int *fsetList = fs.GetList(num_fset);
                    if (fsetList != NULL) {
                        // build pin data
                        for (int fsIdx = 0; fsIdx < num_fset; ++fsIdx) {
                            // set perpin fset vector
                            pinData[fsetList[fsIdx]] = fsetData;
                        }
                    }
                    // save fset data
                    cellData->SetFsetData(fsetData);
                    // mark cell as resolved
                    cellData->SetResolved();
                    // clear marker set
                    ms.Clear();
                    // clear format set
                    fs.Clear();
                } // Mode 1 compilation
                // clear cell's tg usage
                ResetCompareGeneratorUsage(pinIdx);
            } // all ccells
        } // valid pin
        gcell_needs_resolved.clear();
    } // all pins

    // now generate period mcl
    GeneratePeriodMCL(parent);

    // mark wfc resolved
    SetResolved();

    if (!status) {
        // report
        ostringstream errStr;
        errStr << "Timing waveforms could not be resolved properly in Pattern Setup '" << parent.GetParentName() << "'.  ";
        errStr << "Check error messages in ErrorTool for details on how to address the problem.";
        UTLBaseWrapper::DisplayError(GetFirstHwType(), UTLBaseWrapper::Critical, errStr.str().c_str());
        parent.SetFailStatus();
    }

    // return
    return status;
}

bool DMD_WFCompiler::GeneratePeriodMCL(UTLWFCompilerSupport &parent) {
    bool eStatus(false);
    UTLMarkerFixedSet ms;
    // generate period mcl
    for (DMD_PeriodList::iterator pItr = _perList.begin(); pItr != _perList.end(); ++pItr) {
        const DMD_LTSASet &perLTSAs = (*pItr)->GetLTSASet();
        ms.Config(DMD_TSET_RAM_SIZE);
        for (DMD_LTSASet::const_iterator ltsaItr = perLTSAs.begin(); ltsaItr != perLTSAs.end(); ++ltsaItr) {
            ms += *ltsaItr;
        }
        int id = DMD_WFCMarkerManager::Instance()->Submit(ms);
        // submit to mcl
        if (_PeriodMCLHandle == -1)
            _PeriodMCLHandle = parent.AllocateMclHandle();
        parent.AddMarkerHardwareCell(_PeriodMCLHandle, GetFirstHwType(), UTL::DIGITAL_PR_DT_MCL_EXEC, _driverId, UTL::DIG_PERIOD, UTL_VOID, (*pItr)->GetExpression(), id);
        // save the ms
        (*pItr)->SetMsUniqueId(id);
        // clear
        ms.Clear();
    }
    eStatus = true;
    // do sth & update status
    return eStatus;
}

// constructor
DMD_WFCompiler::DMD_WFCompiler(int wfcId, const StringS &name, DMD_HwTypes hwtype, bool has16MB, bool dFlag) :
    _wfcId(wfcId), _name(name), _numWFCGroups(0), _numPins(0), _hwTypes(hwtype), _has16MB(has16MB), _hasDSPorScan(false), _localMasterExprIdList(), _debugPrint(dFlag) {
    // initialize
    _driverId = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("type_d96_digital")->GetDriverID();
    _wfcResolved = false;
    _hasSharedResources = false;
    // always use storedstates
    _storedState = new DMD_TimingStoredState();
    _localPMDriveExprIdList.resize(UTL::PMDRV_NOT_DEFINED + 1, -1);
    _localPMCompareExprIdList.resize(UTL::PMCMP_NOT_DEFINED + 1, -1);
    _localPMLoadExprIdList.resize(UTL::PMLD_NOT_DEFINED + 1, -1);
    _localCarePinExprId = -1;
    _PeriodMCLHandle = -1;
    _PinMCLHandle = -1;
}

// destructor
DMD_WFCompiler::~DMD_WFCompiler() {
    // clear pin modes
    ClearPinModes();
    // clean all periods
    for (DMD_PeriodList::iterator pItr = _perList.begin(); pItr != _perList.end(); ++pItr) {
        if (*pItr != NULL)
            delete *pItr;
    }
    _perList.clear();
    // clean all per pin data
    for (DMD_PerPinDataMap::iterator ppItr = _perpinData.begin(); ppItr != _perpinData.end(); ++ppItr) {
        if (ppItr->second)
            delete ppItr->second;
    }
    _perpinData.clear();
    _perpinFsetData.clear();
    _pgidToMasterPgid.clear();
    _localMasterExprIdList.clear();
    delete _storedState;
    _wfcGroups.clear();
    _captureInfo.clear();
    _localBaseExprMap.clear();
}

int DMD_WFCompiler::GetFirstHwType() const {
    if (!_hwTypes.empty())
        return _hwTypes[0];
    // otherwise
    return -1;
}
// external interfaces
void DMD_WFCompiler::ProcessEvent(const UTL_WFC_EXEC_EVENTS &evt, UTLWFCompilerSupport &parent, int data1) {
    // call appropriate routine
    switch (evt) {
    case UTL_WFC_RESOLVE_EVENT:
        if (data1 != 0) // data1 is dirty flag
        {
            ValidateLowSpeed(parent);
            if (_numPins > 0)
            {
                ResolveValidation(parent);
                ResolveLowSpeed(parent);
            }
        }
        break;
    case UTL_WFC_COMPILE_EVENT:
        if (_numPins > 0)
        {
            if (data1 != 0) // data1 is dirty flag
            {
                MasterPinTransfer(parent);
                ReduceHighSpeed(parent);
            }
        }
        break;
    case UTL_WFC_EXECUTE_EVENT:
        if (_numPins > 0)
            Execute(parent);
        break;
    case UTL_WFC_CARRY_EVENT:   /// Setup has not changed, but we are notifying the drivers in case something needs to happen
        break;
    case UTL_WFC_PINMODE_LOAD_EVENT: /// Load only pinmode setup to hardware
        FastLoad(parent);
        break;
    case UTL_WFC_TESTPIN_EVENT:
        EnableCarePins(parent);
        break;
    case UTL_WFC_REPORT_EVENT:
        GetCompilerInfo(parent, data1); // data1 is pgid
        break;
    case UTL_WFC_VALIDATE_EVENT:
        TimingValidate(parent);
        break;
    case UTL_WFC_DEBUG_DUMP:
        // printf ("  Event:UTL_WFC_DEBUG_DUMP\n");
        DebugDump(parent);
        break;
    default:
        // do nothing
        break;

    }
}

PatternGroupLookup & DMD_WFCompiler::GetPatternGroupLookup(int cpgid) {
  // get look up table from wfc manager
  return DMD_WFCManager::Instance()->GetPatternGroupLookup(cpgid);
}

bool DMD_WFCompiler::hasSharedResources() const {
  return _hasSharedResources;
}

// tools interfaces
// Get the set of DPIN Timesets for a specified Alias within a specified WFTRef on a specified Pin group.
// This will return a timeset (0-255) or set identifier per pin per site.
const IntM1D DMD_WFCompiler::GetTimesets(const utl_IPinML & pins, const StringS &tsName, char alias) const {
    // initialize
    IntM1D tsInfo(pins.GetNumPins(), -1);
    utl_IPinMLIter pinItr;
    CSCInstrumentType *instrPtr = UTL_DMDGetInstrumentType(DMD_TYPE);
    // exits on invalid context
    if (instrPtr == NULL)
        return tsInfo; // no need to continue;

    UTL_DMDSites sites(UTL_DMDGetInstrumentType(DMD_TYPE)); // dmd active sites will be restored in ~UTL_DMDSites
    // get group id
    int wfcGrpId = GetWFCGroupId(tsName);
    if (wfcGrpId != -1) { // valid group
        // loop through active sites and set DMD HW sites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
            // for all pins requested
            for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) { // stuffing info
                int pIdx = (*pinItr).GetPinIndex();
                int Pgid = (*pinItr).GetPgid();
                int masterPin = GetMasterPin(Pgid); // only masters get resolved
                DMD_PerPinDataMap::const_iterator ppDataItr(_perpinData.find(masterPin));
                if (ppDataItr != _perpinData.end()) { // found
                    // get perpin WFCGroup data
                    DMD_PerPinWFCGroupData *perpinGrpData = ppDataItr->second->GetWFCGroupData(wfcGrpId);
                    if (perpinGrpData) {
                        // get cell list
                        const DMD_CellDataList &cellDataList = perpinGrpData->GetCellDataList();
                        // loop through all cells
                        for (DMD_CellDataList::const_iterator cellItr = cellDataList.begin(); cellItr != cellDataList.end(); ++cellItr) {
                            if (((*cellItr)->GetAlias() == alias)) {
                                // stuffing info.
                                tsInfo[site][pIdx] = (*cellItr)->GetMsUniqueId();
                            }
                        } // cell data
                    }
                } // valid pin
            } // all pins
        } // sites
    } // valid group id
    return tsInfo;
}

// Get timing info given an ipinml, a unique id, and a tg index
void DMD_WFCompiler::GetTimingInfo(const utl_IPinML & pins, int uniqueId, int tgIdx, UTL::StringS & info) {
    // stuff Pattern Sequence name
    info += GetName();
    // get piniter
    utl_IPinMLIter pinItr(pins.Begin());
    // get pin pindex
    int pinIdx = (*pinItr).GetPgid();
    int masterPin = GetMasterPin(pinIdx); // only masters get resolved
    DMD_PerPinDataMap::const_iterator ppDataItr(_perpinData.find(masterPin));
    if (ppDataItr != _perpinData.end()) { // found
        int num_groups = ppDataItr->second->GetNumGroups();
        for (int gIdx = 0; gIdx < num_groups; ++gIdx) {
            DMD_PerPinWFCGroupData * grpData = ppDataItr->second->GetWFCGroupData(gIdx);
            if (grpData != NULL) {
                const DMD_CellDataList &cellDataList = grpData->GetCellDataList();
                // loop through all cells
                for (DMD_CellDataList::const_iterator cellItr = cellDataList.begin(); cellItr != cellDataList.end(); ++cellItr) {
                    if ((*cellItr)->IsResolved() && (*cellItr)->GetMsUniqueId() == uniqueId) { // only care for resolved cells
                        info += "."; // after pseq
                        info += grpData->GetName();
                        info += ".";
                        info += (*cellItr)->GetName();
                        const DMD_FmtMuxData *mData = (*cellItr)->GetFmtMuxData(tgIdx);
                        if (mData != NULL) {
                            info += ".";
                            info += mData->GetName().c_str();
                        }
                        // return
                        return;
                    } // matched cell
                } // all cells
            } // group data exists
        } // all groups
    } // pin data exists
}

// Get period info given a unique id
void DMD_WFCompiler::GetPeriodInfo(int uniqueId, UTL::StringS & info) {
  // stuff Pattern Sequence name
  info += GetName();
  // look up
  for (DMD_PeriodList::iterator pItr = _perList.begin(); pItr != _perList.end(); ++pItr) {
    if ((*pItr)->GetMsUniqueId() == uniqueId) {
      info += ".";
      info += (*pItr)->GetExpression().GetName();
      // return
      return;
    }
  }
}

// Return the number of data bits used for an alias
int DMD_WFCompiler::GetAliasNumDataBits (UTLWFCompilerSupport &parent, int pinIdx, char alias) {

    int numDataBits = 0;
    UTLAliasMapSupport aliasMapInfo = parent.GetPinAliasMap(pinIdx);
    int numAliasGroups = aliasMapInfo.GetNumAliasGroups();
    // Go through each alias group looking for the cCell alias.
    bool continueSearch = true;
    for (int agIdx = 0; agIdx < numAliasGroups; ++agIdx) {
        if (continueSearch) {
            int numAliases = aliasMapInfo.GetNumAliases(agIdx);
            for (int aliasIdx = 0; aliasIdx < numAliases; ++aliasIdx) {
                UTLAliasMapSupport::UTLAliasInfo lmapAliasMapInfo = aliasMapInfo.GetAliasInfo(agIdx, aliasIdx);
                if (lmapAliasMapInfo.Alias == alias) {
                    // We found the alias.
                    numDataBits = aliasMapInfo.GetGroupNumData(agIdx);
                    continueSearch = false;
                    break; // out of aliasIdx loop
                }
            }
        }
        else {
            break; // out of agIdx loop
        }
    }
    return (numDataBits);
}

bool DMD_WFCompiler::isValidEvent (UTL_StateType evt, UTL_StateType previousEvt, int aliasData) {

    bool validEvent = false;
    if ((evt == UTL_CP_F) || (evt == UTL_CP_FNOT) || (evt == UTL_CP_OPEN_F) || (evt == UTL_CP_OPEN_FNOT)) {
        return true;
    }
    if (evt == UTL_CP_CLOSE_D) {
        if ((previousEvt == UTL_CP_OPEN_F) || (previousEvt == UTL_CP_OPEN_FNOT)) {
            return true;
        }
    }
    if ((evt == UTL_CP_D) || (evt == UTL_CP_D2)) {
        // CP_D and CP_D2 will be used for data driven CompareFloat and CompareValid
        DMD_WFAliasDataUsageEventType aliasDataEvt = getAliasDataEvent (aliasData);
        if ((aliasDataEvt == DMD_ALIAS_DATA_MASK_EVENT) || (aliasDataEvt == DMD_ALIAS_DATA_CP_D_EVENT)) {
            // This is a normal CompareData/CloseData event
            return false;
        }
        if (aliasDataEvt != DMD_ALIAS_DATA_UNKNOWN_EVENT) {
            // This is a Float/Valid event
            return true;
        }
    }
    return validEvent;
}

DMD_WFAliasDataUsageEventType DMD_WFCompiler::getAliasDataEvent (int aliasData) {

    DMD_WFAliasDataUsageEventType eventType = DMD_ALIAS_DATA_UNKNOWN_EVENT;
    int aData = aliasData & 0xFFFF;
    if ((aliasData & FLOAT_VALID_MASK) == 0)        // Normal data usage 0..7
        return DMD_ALIAS_DATA_CP_D_EVENT;
    if (aData == 0xFFFF)                            // data = -1 (used for masking)
        return DMD_ALIAS_DATA_MASK_EVENT;
    if (aData == FLOAT_D_EVENT)
        return DMD_ALIAS_DATA_FLOAT_D_EVENT;
    if (aData == (FLOAT_D_EVENT | FLOAT_D2_EVENT))
        return DMD_ALIAS_DATA_FLOAT_D_D2_EVENT;
    if (aData == (FLOAT_D_EVENT | VALID_D2_EVENT))
        return DMD_ALIAS_DATA_FLOAT_D_VALID_D2_EVENT;
    if (aData == VALID_D_EVENT)
        return DMD_ALIAS_DATA_VALID_D_EVENT;
    if (aData == (VALID_D_EVENT | VALID_D2_EVENT))
        return DMD_ALIAS_DATA_VALID_D_D2_EVENT;
    if (aData == (VALID_D_EVENT | FLOAT_D2_EVENT))
        return DMD_ALIAS_DATA_VALID_D_FLOAT_D2_EVENT;
    return eventType;
}

class DMD_TimingSSManager {
private:
  static DMD_TimingSSManager * _instance;
  const DMD_TimingStoredState * _loadedTimingSS;
    DMD_TimingSSManager() {
        _loadedTimingSS = 0;
    }
  DMD_TimingSSManager(const DMD_TimingSSManager &); // no copy allowed
  DMD_TimingSSManager & operator=(const DMD_TimingSSManager &); // no replicates

public:
    ~DMD_TimingSSManager() {
    }
  // instance
  static DMD_TimingSSManager * Instance() {
    if (_instance == NULL)
      _instance = new DMD_TimingSSManager();
    return _instance;
  }
    void SetCurrentTimingSS(const DMD_TimingStoredState *ss) {
        _loadedTimingSS = ss;
    }
  bool IsSameTimingSS(const DMD_TimingStoredState *ss) {
        if (_loadedTimingSS && _loadedTimingSS->isValid() && _loadedTimingSS->getCaptAddr() == ss->getCaptAddr() && _loadedTimingSS->getCaptSize() == ss->getCaptSize())
      return true;
    else
      return false;
  }
};

DMD_TimingSSManager * DMD_TimingSSManager::_instance = 0;

bool DMD_WFCompiler::Execute(UTLWFCompilerSupport &parent) {
    Region_Timer rt("DMD_WFCompiler::Execute", __FILE__, __LINE__, 0);

    bool eStatus(false);

    // load flr if needed
    StaticLoad(parent);

        // load lowspeeds
    FastLoad(parent);

        // get DPIN96 instrument
    CSCInstrumentType *instrPtr = UTL_DMDGetInstrumentType(DMD_TYPE);

    // only program fset ram - period & tset rams are handled in DMD_ModelSupport (mcl call backs)
    UTL_DMDHelpers *dmdHelper = UTL_DMDHelpers::Instance();
    DMD_TimingSSManager * timingSSMgr = DMD_TimingSSManager::Instance();

    if (!dmdHelper || !instrPtr)
      return false; // pointless to continue

    if (_storedState->isValid()) {
        if (!timingSSMgr->IsSameTimingSS(_storedState)) // only restore when is not the same
        _storedState->restore();
    }
    else {
        // storedstate is dirty - record
        _storedState->openRecording();
        // forcing storedstate on all sites
        UTL_DMDSites dmdSites(instrPtr, true); // restore all sites on exit
        int nsites;
        const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
        for (int idx = 0; idx < nsites; ++idx) {
            dmdSites.setSiteBit(idx); // DMD sites are consecutive. unison sites do not have to.
        }
        // there will never be sites per thread, thus this single idriver will always handle all loaded sites
        dmdSites.apply(nsites);
        // go through all resolved pins and program the fsets
        for (DMD_PerPinRamDataMap::iterator ppItr = _perpinFsetData.begin(); ppItr != _perpinFsetData.end(); ++ppItr) {
            int pinIdx = (*ppItr).first;
            if (IsValidPin(pinIdx)) {
                csc::SignalID signalId = 0;
                // get pin group if available
                int exprId = GetMasterPinLocalExprId(pinIdx);
                if (exprId != -1) { // master group
                    const UTL::Expression &expr = parent.GetLocalExpression(exprId);
                    const PinML grpPins = expr.GetPinValue();
                    if (grpPins.Valid()) {
                        // get internal pin
                        utl_IPinML grpIPins = UTL_GetInternalPinML(grpPins);
                        signalId = UTL_DMDGetSignalID(grpIPins, GetFirstHwType());
                    }
                }
                else { // single pin
                    signalId = dmdHelper->GetSignalIDbyPgid(pinIdx, GetFirstHwType());
                }
                // proceed on valid id
                if (signalId != 0) {
                    // get pin format set
                    DMD_TGDataList &pinData((*ppItr).second);
                    // program format set ram
                    for (int ramIdx = 0; ramIdx < pinData.size(); ++ramIdx) {
                        if (pinData[ramIdx] != 0) { // no need to write 0s
                            try {
                                instrPtr->setFormat(signalId, ramIdx, pinData[ramIdx]);
                            } UTL_DMD_WFCOMPILER_HANDLE_EXCEPTIONS(NO_SITES, false);
                            // notify storedstate
                            _storedState->markFormatSetUsed(ramIdx);
                        }
                    } // ram idx
                } // valid signalId
            } // valid pin
        } // pin fset
        // stop recording
        _storedState->closeRecording();
    }

    // mark loaded SS
    timingSSMgr->SetCurrentTimingSS(_storedState);

    // do sth & update status
    eStatus = true;
    return eStatus;
}

bool DMD_WFCompiler::FastLoad(UTLWFCompilerSupport &parent) {

    Region_Timer rt("DMD_WFCompiler::FastLoad", __FILE__, __LINE__, 0);
    bool eStatus(true);

    // calling properties to set pinmodes
    UTL_PROPERTY_MANAGER *PM = NULL;
    UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
    if (DM && _numPins) {
        PM = DM -> GetPropertyManager(DIGITAL_NAME);
    }
    if (!DM || !PM)
        return false; // pointless to continue

    // for all drives
    for (int pmIdx = UTL::PMDRV_PATTERN; pmIdx != UTL::PMDRV_NOT_DEFINED; ++pmIdx) {
        int exprId = _localPMDriveExprIdList[pmIdx];
        if (exprId != -1) {
            const UTL::Expression &expr = parent.GetLocalExpression(exprId);
            const PinML grpPins = expr.GetPinValue();
            if (grpPins.Valid()) {
                DigitalDrvModeM1D drvMode(grpPins.GetNumPins(), DIGITAL_DRV_MODE_PATTERN);
                switch (pmIdx) {
                    case UTL::PMDRV_LOW:
                        drvMode = DIGITAL_DRV_MODE_LOW;
                        break;
                    case UTL::PMDRV_HIGH:
                        drvMode = DIGITAL_DRV_MODE_HIGH;
                        break;
                    case UTL::PMDRV_OFF:
                        drvMode = DIGITAL_DRV_MODE_OFF;
                        break;
                    case UTL::PMDRV_ON:
                        drvMode = DIGITAL_DRV_MODE_ON;
                        break;
                    case UTL::PMDRV_PATTERN:
                    default:
                        break;
                }
                PM->WriteProperty(DIGITAL_PR_DRVMODE, grpPins, drvMode);
            }
        }
    }

    // First disable all comparators
    utl_IPinML allIPins = DMD_FsetResourceAllocator::Instance()->GetAllDigitalIPins();
    // select only DPIN96 resources
    allIPins.SetFilter(GetFirstHwType());

    //// get instrument pointer
    CSCInstrumentType *instrPtr = UTL_DMDGetInstrumentType(DMD_TYPE);
    try {
        if (instrPtr) {  // first turn off all DPIN96 resources
            // get SignalID
            csc::SignalID signalId = UTL_DMDGetSignalID(allIPins, GetFirstHwType());
            if (signalId != 0) {
                // disable comparators
                instrPtr->disableComparator(signalId);
            }
        }
    } UTL_DMD_WFCOMPILER_HANDLE_EXCEPTIONS(NO_SITES, false);

    // for all compares
    for (int pmIdx = UTL::PMCMP_PATTERN; pmIdx != UTL::PMCMP_NOT_DEFINED; ++pmIdx) {
        int exprId = _localPMCompareExprIdList[pmIdx];
        if (exprId != -1) {
            const UTL::Expression &expr = parent.GetLocalExpression(exprId);
            const PinML grpPins = expr.GetPinValue();
            if (grpPins.Valid()) {
                DigitalCmpModeM1D cmpMode(grpPins.GetNumPins(), DIGITAL_CMP_MODE_PATTERN);
                switch (pmIdx) {
                    case UTL::PMCMP_MASK:
                        cmpMode = DIGITAL_CMP_MODE_MASK;
                        continue; // all pins are already disabled, no need to mask
                        break;
                    case UTL::PMCMP_PATTERN:
                    default:
                        break;
                }
                PM->WriteProperty(DIGITAL_PR_CMPMODE, grpPins, cmpMode);
            }
        }
    }

    // for all terminations
    for (int pmIdx = UTL::PMLD_ACTIVE_LOAD; pmIdx != UTL::PMLD_NOT_DEFINED; ++pmIdx) {
        int exprId = _localPMLoadExprIdList[pmIdx];
        if (exprId != -1) {
            const UTL::Expression &expr = parent.GetLocalExpression(exprId);
            const PinML grpPins = expr.GetPinValue();
            if (grpPins.Valid()) {
                DigitalLoadModeM1D ldMode(grpPins.GetNumPins(), DIGITAL_LD_MODE_OFF);
                switch (pmIdx) {
                    case UTL::PMLD_VTT:
                        ldMode = DIGITAL_LD_MODE_VTT;
                        break;
                    case UTL::PMLD_RLOAD:
                        ldMode = DIGITAL_LD_MODE_RLOAD;
                        break;
                    case UTL::PMLD_OFF:
                    default:
                        break;
                }
                PM->WriteProperty(DIGITAL_PR_LOADMODE, grpPins, ldMode);
            }
        }
    }

    // get dmd helper
    UTL_DMDHelpers *dmdHelper = UTL_DMDHelpers::Instance();
    if (!dmdHelper || !instrPtr)
        return false; // pointless to continue

    // now program the pin fail mode
    for (int pinIdx = 0; pinIdx < _numPins; ++pinIdx) {
        if (IsMasterPin(pinIdx)) { // master pin
            // get SignalID
            csc::SignalID signalId = 0;
            // get pin group if available
            int exprId = GetMasterPinLocalExprId(pinIdx);
            if (exprId != -1) {
                const UTL::Expression &expr = parent.GetLocalExpression(exprId);
                const PinML grpPins = expr.GetPinValue();
                if (grpPins.Valid()) {
                    // get internal pin
                    utl_IPinML grpIPins = UTL_GetInternalPinML(grpPins);
                    signalId = UTL_DMDGetSignalID(grpIPins, GetFirstHwType());
                }
            }
            else {
                signalId = dmdHelper->GetSignalIDbyPgid(pinIdx, GetFirstHwType());
            }
            if (signalId != 0) { // valid id
                // now program the pin tg fail mode
                try {
                    instrPtr->setPinFailMode(signalId, _perpinTGSetup[pinIdx]->GetHwValue());
                } UTL_DMD_WFCOMPILER_HANDLE_EXCEPTIONS(NO_SITES,false);
            }
        } // same pin fail mode across all pins in group
    } // pfm

    // return
    return eStatus;
}

bool DMD_WFCompiler::StaticLoad(UTLWFCompilerSupport &parent) {
    Region_Timer rt("DMD_WFCompiler::StaticLoad", __FILE__, __LINE__, 0);
    bool eStatus(false);
    // get pinML
    const PinML &pinML = parent.GetPins();
    if (!pinML.Valid()) {
        return false; // do nothing
    }
    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    // Only do D96
    pins.SetFilter(GetFirstHwType());
    // same signalid for all valid hwtypes
    csc::SignalID parentSignalId = UTL_DMDGetSignalID(pins, GetFirstHwType());
    // get Format Logic Ram manager
    DMD_FmtLogicRamManager *flrManager = DMD_FmtLogicRamManager::Instance();

    if (flrManager->NeedsReload(pinML) && (parentSignalId != 0)) {

        // forcing all sites
        CSCInstrumentType *instrPtr = UTL_DMDGetInstrumentType(DMD_TYPE);
        if (!instrPtr)
            return false; // pointless to continue
        UTL_DMDSites dmdSites(instrPtr, true); // restore all sites on exit
        int nsites;
        const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
        for (int idx = 0; idx < nsites; ++idx) {
            dmdSites.setSiteBit(idx); // DMD sites are consecutive. unison sites do not have to.
        }
        // there will never be sites per thread, thus this single idriver will always handle all loaded sites
        dmdSites.apply(nsites);

        // load Format Logic Ram
        std::vector <csc::UINT32> ram0vec, ram1vec;
        // prepare ram data
        flrManager->PrepareRamData(ram0vec, ram1vec);

        // should be done only once per tp - to be moved to ram manager.
        try {
            instrPtr->setFormatLogic(parentSignalId, 0, ram0vec, ram1vec);

            // disable all edges for at end of PE (fset location 255)
            instrPtr->setFormat(parentSignalId, DMD_FSET_RAM_SIZE - 1, 0x40404040);
        } UTL_DMD_WFCOMPILER_HANDLE_EXCEPTIONS(NO_SITES, false);

        // set loaded state
        flrManager->SetLoaded(pinML);

        // mark storestate dirty
        _storedState->invalidate();

         } // needs reload

    // SetStatusBit
    eStatus = true;
    // do sth & update status
    return eStatus;
}

bool DMD_WFCompiler::EnableCarePins(UTLWFCompilerSupport &parent) {
    Region_Timer rt("DMD_WFCompiler::EnableCarePins", __FILE__, __LINE__, 0);
    // turn off all digital pins using ResourceAllocator
    const PinML &pinML = parent.GetPins();
    if (pinML.ValidGroup()) {
        utl_IPinML allIPins = UTL_GetInternalPinML(pinML);
        allIPins.SetFilter(GetFirstHwType());
        // get instrument pointer
        CSCInstrumentType *instrPtr = UTL_DMDGetInstrumentType(DMD_TYPE);
        try {
            if (instrPtr) {  // first turn off all DPIN96 resources
                // get SignalID
                csc::SignalID signalId = UTL_DMDGetSignalID(allIPins, GetFirstHwType());
                if (signalId != 0) {
                // disable comparators
                instrPtr->disableComparator(signalId);
                }
                // get care pins from UTL WFC
                const PinML &caredPins = parent.GetCachedTestPins();
                if (caredPins.Valid()) {
                    // turn on comparators on these pins
                    const utl_IPinML careIPins = UTL_GetInternalPinML(caredPins);
                    // Todo:  Filter ???
                    // get SignalID
                    signalId = UTL_DMDGetSignalID(careIPins, GetFirstHwType());
                    if (signalId != 0) {
                    // enable comparators for care pins
                    instrPtr->enableComparator(signalId);
                    }
                } // cared pins
            }
        } UTL_DMD_WFCOMPILER_HANDLE_EXCEPTIONS(NO_SITES, false);
    } // valid pin
    return true;
}

// pin compiled info.
bool DMD_WFCompiler::GetPinCompilerInfo(UTLWFCompilerSupport &parent, const utl_PinSRec &pin, const DMD_PerPinData &pinData, ostringstream &headerStr, ostringstream &detailStr, bool isHeaderNeeded, bool isTimingValidate) {
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

    // status flag
    bool status(true);
    int masterPin = GetMasterPin(pin.GetPgid()); // only masters get resolved
    // get pin data
    DMD_PerPinDataMap::const_iterator ppDataItr(_perpinData.find(masterPin));
    if (ppDataItr != _perpinData.end()) { // found

        // Determine max field width needed to display the strings
        WFCell_Max_Width = FIELD_WIDTH_WFCELL;
        WFTRef_Max_Width = FIELD_WIDTH_WFTREF;
        PatternGroup_Max_Width = FIELD_WIDTH_PATTERN_GRP;
        AliasGroup_Max_Width = FIELD_WIDTH_ALIAS_GRP;
        int numGrps = ppDataItr->second->GetNumGroups();
        for (int grpIdx = 0; grpIdx < numGrps; ++grpIdx) {
            // get WFCGroup data
            DMD_PerPinWFCGroupData *perpinGrpData = ppDataItr->second->GetWFCGroupData(grpIdx);
            if (perpinGrpData) {
                // get period for the group
                DMD_PeriodData *pData = GetPeriodData(grpIdx);
                // get cell list
                const DMD_CellDataList &cellDataList = perpinGrpData->GetCellDataList();

                int iLen;
                for (DMD_CellDataList::const_iterator cellItr = cellDataList.begin(); cellItr != cellDataList.end(); ++cellItr) {
                    if ((*cellItr)->IsResolved()) {
                        if ((iLen = strlen(perpinGrpData->GetWFCGroupName())) > WFTRef_Max_Width)
                            WFTRef_Max_Width = iLen;
                        if ((iLen = strlen((*cellItr)->GetPatternGroupName())) > PatternGroup_Max_Width)
                            PatternGroup_Max_Width = iLen;
                        if ((iLen = strlen((*cellItr)->GetName())) > WFCell_Max_Width)
                            WFCell_Max_Width = iLen;
                        if ((iLen = strlen(perpinGrpData->GetAliases((*cellItr)->GetAliasGrpId()).c_str())) > AliasGroup_Max_Width)
                            AliasGroup_Max_Width = iLen;
                    }
                }
            }
        }

        // get pin pgid
        int pgid = pin.GetPgid();
        // get pin name
        const std::string PinName = DMD_GetPinNameFromPgid(pgid);
        if (isHeaderNeeded) { // print header
            if (isTimingValidate) {
                headerStr << endl << "Timing Report for pin ";
                headerStr << PinName;
                headerStr << endl << endl;
            }
            else {
                headerStr << endl << "Timing Report for pins:  ";
                utl_IPinML iPinML = UTL_GetInternalPinML(parent.GetPins());
                int count(0);
                const char *sep("");
                for (utl_IPinMLIter pinItr = iPinML.Begin(NO_SITES); !pinItr.End(); ++pinItr, sep=", ") {
                    // insert tabs on subsequent lines (10 names per line)
                    if ((count > 0) && !(count % 10))
                        headerStr << endl << setw(25) << " ";
                    // get pin name
                    headerStr << sep << DMD_GetPinNameFromPgid(pinItr->GetPgid());
                    ++count;
                }
                if (count > 0) headerStr << ".";
                headerStr << endl << endl;
            }
            headerStr << left;
            headerStr << setw(8) << " "; // insert tabs

            headerStr << setw(WFTRef_Max_Width) << "WFT Ref";
            headerStr << setw(4) << " ";

            headerStr << setw(PatternGroup_Max_Width) << "Namespace";
            headerStr << setw(4) << " ";

            headerStr << setw(AliasGroup_Max_Width) << "Alias";
            headerStr << setw(4) << " ";

            headerStr << setw(WFCell_Max_Width) << "WFCell";
            headerStr << setw(4) << " ";

            headerStr << right;
            headerStr << setw(12) << "Period";
            headerStr << setw(4) << " ";
            headerStr << setw(9) << "Formatset";
            headerStr << setw(4) << " ";
            headerStr << setw(7) << "Timeset";
            headerStr << endl;

            headerStr << left;
            headerStr << setw(8) << " "; // insert tabs

            headerStr << setfill('-') << setw(WFTRef_Max_Width) << "-";
            headerStr << setfill(' ') << setw(4) << " ";

            headerStr << setfill('-') << setw(PatternGroup_Max_Width) << "-";
            headerStr << setfill(' ') << setw(4) << " ";

            headerStr << setfill('-') << setw(AliasGroup_Max_Width) << "-";
            headerStr << setfill(' ') << setw(4) << " ";

            headerStr << setfill('-') << setw(WFCell_Max_Width) << "-";
            headerStr << setfill(' ') << setw(4) << " ";

            headerStr << right;
            headerStr << setw(12) << "------------";
            headerStr << setw(4) << " ";
            headerStr << setw(9) << "---------";
            headerStr << setw(4) << " ";
            headerStr << setw(7) << "-------";
            headerStr << endl;

        } // first pin
        // print ts/fs values
        detailStr << endl << "Formatset/Timeset values for pin ";
        detailStr << PinName;
        detailStr << endl << endl;
        detailStr << setw(4) << " ";
        detailStr << setw(12) << "Formatset";
        detailStr << setw(12) << "Timeset";
        detailStr << left;
        detailStr << setw(4) << " ";
        detailStr << setw(33) << "TG1 Event & Timing";
        detailStr << setw(33) << "TG2 Event & Timing";
        detailStr << setw(33) << "TG3 Event & Timing";
        detailStr << setw(33) << "TG4 Event & Timing" << endl;
        detailStr << right;
        detailStr << setw(4) << " ";
        detailStr << setw(12) << "---------";
        detailStr << setw(12) << "--------";
        detailStr << left;
        detailStr << setw(4) << " ";
        detailStr << setw(33) << "-----------------------------";
        detailStr << setw(33) << "-----------------------------";
        detailStr << setw(33) << "-----------------------------";
        detailStr << setw(33) << "-----------------------------" << endl;
        numGrps = ppDataItr->second->GetNumGroups();
        for (int grpIdx = 0; grpIdx < numGrps; ++grpIdx) {
            // get WFCGroup data
            DMD_PerPinWFCGroupData *perpinGrpData = ppDataItr->second->GetWFCGroupData(grpIdx);
            if (perpinGrpData) {
                // get period for the group
                DMD_PeriodData *pData = GetPeriodData(grpIdx);
                // get cell list
                const DMD_CellDataList &cellDataList = perpinGrpData->GetCellDataList();

                std::map<int, bool> cell_reported; // false by default
                // loop through all cells
                for (DMD_CellDataList::const_iterator cellItr = cellDataList.begin(); cellItr != cellDataList.end(); ++cellItr) {
                    if ((*cellItr)->IsResolved() && !cell_reported[(*cellItr)->GetMsUniqueId()]) { // only care for resolved cells
                        if (isHeaderNeeded) { // print header
                            headerStr << left;
                            headerStr << setw(8) << " "; // insert tabs

                            headerStr << setw(WFTRef_Max_Width) << perpinGrpData->GetWFCGroupName();
                            headerStr << setw(4) << " ";

                            headerStr << setw(PatternGroup_Max_Width) << (*cellItr)->GetPatternGroupName();
                            headerStr << setw(4) << " ";

                            headerStr << setw(AliasGroup_Max_Width) << perpinGrpData->GetAliases((*cellItr)->GetAliasGrpId());
                            headerStr << setw(4) << " ";

                            headerStr << setw(WFCell_Max_Width) << (*cellItr)->GetName();
                            headerStr << setw(4) << " ";

                            headerStr << right;
                            headerStr << setw(12) << pData->GetExpression();
                        }
                        // get lookup table
                        PatternGroupLookup &lkTable = GetPatternGroupLookup((*cellItr)->GetPatternGroupId());
                        // sort formatset/timeset by waveformcell
                        int uniqueId = (*cellItr)->GetMsUniqueId();
                        // search
                        const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(uniqueId);
                        int num_ms(0);
                        int *msList = ms.GetList(num_ms);
                        // now for the fset
                        uniqueId = (*cellItr)->GetFsUniqueId();
                        // search
                        const UTLMarkerFixedSet &fs = DMD_WFCMarkerManager::Instance()->GetMarkers(uniqueId);
                        int num_fs(0);
                        int *fsList = fs.GetList(num_fs);
                        num_ms = (num_ms < num_fs) ? num_ms : num_fs;
                        int count(0);
                        if (isHeaderNeeded) { // print header
                            // print formatset/timeset
                            do {
                                if (count > 0) {
                                    // insert tabs
                                    headerStr << setw(WFTRef_Max_Width + WFCell_Max_Width + PatternGroup_Max_Width + AliasGroup_Max_Width + 36) << " ";
                                }
                                headerStr << setw(4) << " ";
                                headerStr << setw(9) << fsList[count];
                                headerStr << setw(4) << " ";
                                headerStr << setw(7) << msList[count] << endl;
                                ++count;
                            } while (count < num_ms);

                            // print additional aliases in the alias groups for waveforms compiled in mode 1
                            const UTLGCellSupport gcell = (*cellItr)->GetId();
                            int wfcGrpID = gcell.GetWFTName(masterPin).GetID();
#if 0
                            if (lkTable.GetAliasGroupCompileMode(masterPin, wfcGrpID, (*cellItr)->GetAliasGrpId()) == DMD_COMPILE_MULTIWAVEFORM) {
                                // also print out others in the group (not resolved)
                                for (DMD_CellDataList::const_iterator cellItr2 = cellDataList.begin(); cellItr2 != cellDataList.end(); ++cellItr2) {
                                    if (((*cellItr)->GetAliasGrpId() == (*cellItr2)->GetAliasGrpId()) && ((*cellItr)->GetId() != (*cellItr2)->GetId())) {
                                        // print
                                        headerStr << left;
                                        headerStr << setw(8) << " "; // insert tabs

                                        headerStr << setw(WFTRef_Max_Width) << perpinGrpData->GetWFCGroupName();
                                        headerStr << setw(4) << " ";

                                        headerStr << setw(PatternGroup_Max_Width) << (*cellItr2)->GetPatternGroupName();
                                        headerStr << setw(4) << " ";

                                        headerStr << setw(AliasGroup_Max_Width) << (*cellItr2)->GetAlias();
                                        headerStr << setw(4) << " ";

                                        headerStr << setw(WFCell_Max_Width) << (*cellItr2)->GetName();
                                        headerStr << setw(4) << " ";

                                        headerStr << right;
                                        headerStr << setw(12) << pData->GetExpression();
                                        // reset count
                                        count = 0;
                                        // print formatset/timeset
                                        do {
                                            if (count > 0) {
                                                // insert tabs
                                                headerStr << setw(WFTRef_Max_Width + WFCell_Max_Width + PatternGroup_Max_Width + AliasGroup_Max_Width + 36) << " ";
                                            }
                                            headerStr << setw(4) << " ";
                                            headerStr << setw(9) << fsList[count];
                                            headerStr << setw(4) << " ";
                                            headerStr << setw(7) << msList[count] << endl;
                                            ++count;
                                        } while (count < num_ms);
                                    }
                                }
                            }
#endif
                        }
                        // write out format (event strings) and timing values per timing generator lts == [timeset, formatset] // 0-254
                        count = 0;
                        do {
                            detailStr << right;
                            detailStr << setw(4) << " ";
                            detailStr << setw(12) << fsList[count];
                            detailStr << setw(12) << msList[count];
                            detailStr << setw(4) << " ";
                            for (int eIdx = 0; eIdx < DMD_NUM_TGS; ++eIdx) {
                                // format
                                const DMD_FmtMuxData * muxData = (*cellItr)->GetFmtMuxData(eIdx);
                                detailStr << left;
                                detailStr << setw(15);
                                if (muxData) {
                                    detailStr << muxData->GetName();
                                }
                                else {
                                    detailStr << " ";
                                }
                                // timing
                                const UTL::Expression &expr = (*cellItr)->GetExpression(eIdx);
                                detailStr << right;
                                detailStr << setw(14);
                                if (expr.Valid()) {
                                    detailStr << expr;
                                }
                                else {
                                    detailStr << "0s";
                                }
                                detailStr << setw(4) << " ";
                            }
                            detailStr << endl;
                            ++count;
                        } while (count < num_ms);
                        cell_reported[(*cellItr)->GetMsUniqueId()] = true;
                    } // resolved cell
                } // all cells
            } // valid group data
        } // all groups
    } // valid pin data

    // return
    return status;
}

const DMD_CellData * DMD_WFCompiler::GetCellData(int pinIdx, int cellSlotId) const {
    int masterPin = GetMasterPin(pinIdx); // only masters get resolved
    // get pin info
    DMD_PerPinDataMap::const_iterator ppDataItr(_perpinData.find(masterPin));
    if (ppDataItr != _perpinData.end()) { // found it
        // looks in all groups
        int numGrps = ppDataItr->second->GetNumGroups();
        for (int grpIdx = 0; grpIdx < numGrps; ++grpIdx) {
            // get WFCGroup data
            DMD_PerPinWFCGroupData *perpinGrpData = ppDataItr->second->GetWFCGroupData(grpIdx);
            if (perpinGrpData) {
                // get cell list
                const DMD_CellDataList &cellDataList = perpinGrpData->GetCellDataList();
                // loop through all cells
                for (DMD_CellDataList::const_iterator cellItr = cellDataList.begin(); cellItr != cellDataList.end(); ++cellItr) {
                    if ((*cellItr)->GetSlotId() == cellSlotId) { // found matching cell
                        return (*cellItr);
                    } // found
                } // all cells
            } // valid pin group data
        } // all pin's groups
    }
    return NULL;
}

const PinML DMD_WFCompiler::GetPins() const {
  return _parentPins;
}

bool DMD_WFCompiler::UsesScanCompression() const {
    // DSP is un-detectable by WFC
    return ((_has16MB && _hasDSPorScan) == false);
}

static bool dmd_RetriggerHdr(ostringstream &retrigErrorStr)
{
	// columms
    retrigErrorStr << endl;
    retrigErrorStr << left;
    retrigErrorStr << setw(10) << " ";
    retrigErrorStr << setw(36) << "Pattern Location";
    retrigErrorStr << setw(8) << "Alias";
    retrigErrorStr << right;
    retrigErrorStr << setw(12) << "Timeset";
    retrigErrorStr << left;
    retrigErrorStr << setw(4) << " ";
    retrigErrorStr << setw(8) << "TG";
    retrigErrorStr << "Violation" << endl;
    retrigErrorStr << setw(10) << " ";
    retrigErrorStr << setw(36) << "---------------------------------";
    retrigErrorStr << setw(8) << "-----";
    retrigErrorStr << right;
    retrigErrorStr << setw(12) << "---------";
    retrigErrorStr << left;
    retrigErrorStr << setw(4) << " ";
    retrigErrorStr << setw(8) << "-----";
    retrigErrorStr << "---------------------------------------------------" << endl;
    return false;
}

static bool dmd_PulseWidthHdr(ostringstream &pwErrorStr, int ag_width, int wfc_width, int vio_width)
{
	// columms
    pwErrorStr << endl;
    pwErrorStr << left;
    pwErrorStr << setw(4) << " ";
    pwErrorStr << setw(9) << "Timeset";
    pwErrorStr << setw(12) << "TG to TG";
    pwErrorStr << setw(ag_width) << "Alias";
    pwErrorStr << setw(2) << " ";
    pwErrorStr << setw(wfc_width) << "WFCell";
    pwErrorStr << setw(2) << " ";
    pwErrorStr << setw(vio_width) << "Violation" << endl;

    pwErrorStr << setw(4) << " ";
    pwErrorStr << setw(9) << "-------";
    pwErrorStr << setw(12) << "---------";
    pwErrorStr << setfill('-') << setw(ag_width) << "-";
    pwErrorStr << setfill(' ') << setw(2) << "  ";
    pwErrorStr << setfill('-') << setw(wfc_width) << "-";
    pwErrorStr << setfill(' ') << setw(2) << "  ";
    pwErrorStr << setfill('-') << setw(vio_width) << "-" << setfill(' ') << endl;
    return false;
}

// service call to print compiled info
bool DMD_WFCompiler::GetCompilerInfo(UTLWFCompilerSupport &parent, int pgid)
{
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    // status flag
    bool status(true);

    // figure out formatset/timeset combinations per pin
    const PinML &Pins = UTL_GetPinMLFromPgid(pgid); // resolved pins

    if (Pins.Valid()) {
        utl_IPinML iPinML = UTL_GetInternalPinML(Pins);
        for (utl_IPinMLIter pinItr = iPinML.Begin(NO_SITES); !pinItr.End(); ++pinItr) {
            // get pin pindex
            int pinIdx = (*pinItr).GetPgid();
            int masterPin = GetMasterPin(pinIdx); // only masters get resolved
            DMD_PerPinDataMap::const_iterator ppDataItr(_perpinData.find(masterPin));
            if (ppDataItr != _perpinData.end()) { // found
                // output string
                ostringstream headlineStr, detailedStr;
                // get pin compiled info
                GetPinCompilerInfo(parent, *pinItr, *ppDataItr->second, headlineStr, detailedStr, true, true);
                // print the headliner
		fprintf (stdout, (headlineStr.str()).c_str());
                //std::cout << headlineStr.str();
                headlineStr.str("");
                // print pin's TG details
		fprintf (stdout, (detailedStr.str()).c_str());
                //std::cout << detailedStr.str();
                detailedStr.str("");
            } // found
        } // all pins
    } // valid pinML

    // return
    return status;
}

static double DMD_GetLargestFloat(const FloatM &value) {
    double largest(0.0);
    // check for single value
    if (value.GetDataConfig() == SV_SCALAR_S) {
        largest = value.GetScalarValue();
    }
    else { // multisite
        // get active sites
        SiteIter siter = ActiveSites.Begin();
        for (siter.Begin(); !siter.End(); ++siter) {
            if (value[*siter] > largest)
                largest = value[*siter];
        }
    }
    // return
    return largest;
}

struct DMD_TValGCellInfo {
    int Pin;			// Pgid of pin
    const DMD_CellData *CData;	// Cell data info
    const DMD_CellData *Ref;	// Resolved Cell data info
    int MMask;			// Marker mask
    int Timeset;		// Timeset (or first timeset)
    bool IsOutput;		// True if this is a compare GCell

    DMD_TValGCellInfo() : Pin(-1), CData(NULL), Ref(NULL), MMask(0), Timeset(-1), IsOutput(false) { }
    DMD_TValGCellInfo(int pin, const DMD_CellData &data, const DMD_CellData &ref) : Pin(pin), CData(&data), Ref(&ref), MMask(0), Timeset(-1), IsOutput(false) { }
    DMD_TValGCellInfo(const DMD_TValGCellInfo &ot) : Pin(ot.Pin), CData(ot.CData), Ref(ot.Ref), MMask(ot.MMask), Timeset(ot.Timeset), IsOutput(ot.IsOutput) { }
    DMD_TValGCellInfo &operator=(const DMD_TValGCellInfo &ot)
    {
        Pin = ot.Pin;
        CData = ot.CData;
        Ref = ot.Ref;
        MMask = ot.MMask;
        Timeset = ot.Timeset;
        IsOutput = ot.IsOutput;
        return *this;
    }
};

static bool DMD_AddGCellToData(int pin, std::map<unsigned int, DMD_TValGCellInfo> &DB, const DMD_CellData *data, const DMD_CellData *ref, UTLAliasMapSupport &amap)
{
    if (data != NULL) {
        unsigned int gcellid = data -> GetId();
        if (DB.find(gcellid) == DB.end()) {
            DMD_TValGCellInfo info(pin, *data, (ref != NULL) ? *ref : *data);
            info.Timeset = data -> GetMsUniqueId();
            const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(info.Timeset);
            int num_ms = 0;
            int *msList = ms.GetList(num_ms);
            if (msList != NULL)
                info.Timeset = msList[0];
            bool need_drive = false, need_compare = false, need_io = false;;
            UTLAliasMapSupport::UTLAliasInfo ainfo = amap.GetAliasInfo(data -> GetAlias());
            switch(ainfo.AliasDirection) {
                case UTLAliasMapSupport::UTL_AM_DIR_INPUT:
                    need_io = true;
                    need_drive = true;
                    break;
                case UTLAliasMapSupport::UTL_AM_DIR_OUTPUT:
                    need_io = true;
                    need_compare = true;
                    info.IsOutput = true;
                    break;
                case UTLAliasMapSupport::UTL_AM_DIR_MASK:
                    need_io = true;
                    info.IsOutput = true;
                    break;
                case UTLAliasMapSupport::UTL_AM_DIR_BOTH:
                    need_io = true;
                    need_drive = true;
                    need_compare = true;
                    break;
                default:
                    break;
            }
            for (int mk = 0; mk < DMD_NUM_TGS; mk++) {
                const DMD_FmtMuxData * muxData = data -> GetFmtMuxData(mk);
                if ((muxData != NULL) && (muxData -> IsNoOp() == false)) {
                    if (muxData -> IsDrive()) {
                        if (need_drive)
                            info.MMask |= (1 << mk);
                        else if (need_io && ((muxData -> GetId() == UTL_DR_P) || (muxData -> GetId() == UTL_D96_DR_IO) || (muxData -> GetId() == UTL_DR_OFF)))
                            info.MMask |= (0x11 << mk); 
                    }
                    else if (muxData -> IsStrobe()) {
                        if (need_compare)
                            info.MMask |= (0x10 << mk); 
                    }
                }
            }
            DB[gcellid] = info;
        }
        return true;
    }
    return false;
}

static void DMD_StuffAliases(const std::map<unsigned int, DMD_TValGCellInfo> &DB, int timeset, const UTLAliasMapSupport &amap, ostringstream &str) 
{
    std::map<int, char> alias_found;
    std::map<unsigned int, DMD_TValGCellInfo>::const_iterator it1;
    for (it1 = DB.begin(); it1 != DB.end(); ++it1) {
        if (it1 -> second.Timeset == timeset) {
            char alias = it1 -> second.CData -> GetAlias();
            alias_found[amap.GetAliasIndexInGroup(alias)] = alias;
        }
    }
    std::map<int, char>::iterator it2;
    for (it2 = alias_found.begin(); it2 != alias_found.end(); ++it2)
        str << it2 -> second;
}

// service call to check Timing violations
bool DMD_WFCompiler::TimingValidate(UTLWFCompilerSupport &parent) {
    // status
    bool statusFlag(true);
    bool globalStatusFlag(true);

    const UTL::PinML  pins = parent.GetPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(GetDigitalFilter());
    utl_IPinMLIter iPinIter = iPins.Begin(NO_SITES);
    if (iPinIter.End()) {
        return false;         // No DPIN96 pins to process
    }

    // DMD or DMDx
    UTL_PROPERTY_MANAGER *PM = NULL;
    UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
    PM = DM -> GetPropertyManager(SYSTEM_NAME);
    StringS test_head_type("");
    PM->GetProperty(SYSTEM_PR_HEAD_TYPE, test_head_type);

    // output string
    ostringstream headlineStr, detailedStr, pwErrorStr, retrigErrorStr;

    // list all criteria  being validated
    headlineStr << endl << endl << "Timing Validate checks for the following period, retrigger and pulse width violations:" << endl << endl;
    headlineStr << left << "     Drive Retrigger                    < 5.0 nS" << endl;
    headlineStr << left << "     Compare Retrigger                  < 5.0 nS" << endl;
    headlineStr << left << "     Drive Pulse Width                  < 1.25 nS" << endl;
    headlineStr << left << "     Compare Pulse Width                < 0 nS" << endl;
    headlineStr << left << "     Compare Window Width               < 6.0 nS" << endl;
    headlineStr << left << "     IO Edge Prior To Data Edge         < 1.5 nS" << endl;
    if (test_head_type == "DMD") {
        MinDriveToIOPulseWidth = DMD_MINIMUM_DRIVE_TO_IO_PULSE_WIDTH;
        headlineStr << left << "     Data Edge Prior To IO Edge         < 5.0 nS" << endl;
    }
    else {
        MinDriveToIOPulseWidth = DMDX_MINIMUM_DRIVE_TO_IO_PULSE_WIDTH;
        headlineStr << left << "     Data Edge Prior To IO Edge         < 3.0 nS" << endl;
    }
    headlineStr << left << "     Period                             < 10.0 nS or > 125.0 uS" << endl;
    headlineStr << left << "     IO Control                         : Undefined Pin-Driver IO" << endl;

    // print headline info
    fprintf (stdout, (headlineStr.str()).c_str());
    //std::cout << headlineStr.str();

    // Check each Waveform Ref Period setting
    UTLDigitalSliceIter dsIter = parent.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        if ((*dsIter) != _digSlice) continue; // as slice is not valid for D96
        int numGrps = parent.GetNumGroups(*dsIter); // number of WFTRefs

        // Determine the width of the WFTRef name
        WFTRef_Max_Width = FIELD_WIDTH_WFTREF;
        Violation_Max_Width = FIELD_WIDTH_VIOLATION;
        for (int grpIdx = 0; grpIdx < numGrps; ++grpIdx) {
            const UTLWFCGroupSupport &wGroup = parent.GetGroup(*dsIter, grpIdx);
            if (wGroup.GetGroupIndex() == grpIdx) { // valid group (would this ever be false?)
                int iLen;
                if ((iLen = strlen(wGroup.GetName())) > WFTRef_Max_Width)
                    WFTRef_Max_Width = iLen;
            } // if (perpinGrpData)
        } // for (int grpIdx = 0;

        // Check the Period
        bool isFirstPeriodError (true), isFirstError (true);
        // loop through all groups
        for (int grpIdx2 = 0; grpIdx2 < numGrps; ++grpIdx2) {
            const UTLWFCGroupSupport &wGroup = parent.GetGroup(*dsIter, grpIdx2);
            if (wGroup.GetGroupIndex() == grpIdx2) { // valid group (would this ever be false?)
                // validate period expression
                const UTL::Expression &perExpr = wGroup.GetPeriod(UTLWFCGroupSupport::VECTOR, 0);
                FloatM perSpecMin(0.0), perSpecMax(0.0);
                if (!DMD_CheckPeriod(perExpr, perSpecMin, perSpecMax)) {
                    // Period error
                    FloatM actualFloat = perExpr.GetFloatValue();
                    statusFlag = false;
                    // Determine the length of the violation
                    ostringstream tempStr;
                    if (perSpecMax > 0.0) {
                        tempStr << "Period (Spec: Less than or equal to " << DMD_GetLargestFloat(perSpecMax) << ", Actual: " << DMD_GetLargestFloat(actualFloat) << ")" << endl;
                    }
                    else {
                        tempStr << "Period (Spec: Greater than or equal to " << DMD_GetLargestFloat(perSpecMin) << ", Actual: " << DMD_GetLargestFloat(actualFloat) << ")" << endl;
                    }
                    int iLen;
                    if ((iLen = tempStr.str().length()) > Violation_Max_Width)
                        Violation_Max_Width = iLen;

                    if (isFirstError) {
                        detailedStr << endl << "The following Waveform Ref's failed timing validation: ";
                        detailedStr << endl;
                        // done with WFT Ref's header
                        isFirstError = false;
                    } // print header
                    if (isFirstPeriodError) {
                        // columms
                        pwErrorStr << endl;
                        pwErrorStr << setw(4) << " ";
                        pwErrorStr << left;
                        pwErrorStr << setw(WFTRef_Max_Width) << "WFT Ref";
                        pwErrorStr << setw(2) << " ";
                        pwErrorStr << setw(Violation_Max_Width) << "Violation" << endl;

                        pwErrorStr << setw(4) << " ";
                        pwErrorStr << setfill('-') << setw(WFTRef_Max_Width) << "-";
                        pwErrorStr << setfill(' ') << setw(2) << "  ";
                        pwErrorStr << setfill('-') << setw(Violation_Max_Width) << "-" << setfill(' ') << endl;
                        isFirstPeriodError = false;
                    } // isFirstPeriodError
                    pwErrorStr << setw(4) << " ";
                    pwErrorStr << left;
                    pwErrorStr << setw(WFTRef_Max_Width) << wGroup.GetName();
                    pwErrorStr << setw(2) << " ";
                    pwErrorStr << setw(Violation_Max_Width) << tempStr.str();
                }
            }
        }
    } // for (dsIter.Begin(); !dsIter.End(); ++dsIter)
    if (!statusFlag) {
        // print violations
	fprintf (stdout, (detailedStr.str()).c_str());
        //std::cout << detailedStr.str();
	fprintf (stdout, (pwErrorStr.str()).c_str());
        //std::cout << pwErrorStr.str();
        // clear pin's output
        detailedStr.str("");
        pwErrorStr.str("");
        globalStatusFlag = false;
        statusFlag = true;
    } // error

    // resolved pins
    const PinML &Pins = parent.GetPins();
    if (Pins.Valid()) { // valid pins
        // get internal pins
        utl_IPinML iPinML = UTL_GetInternalPinML(Pins);
        // No need to filter since GetMasterPin does the filtering.
        for (utl_IPinMLIter pinItr = iPinML.Begin(NO_SITES); !pinItr.End(); ++pinItr) {
            // get pin pindex
            int pinIdx = (*pinItr).GetPgid();
            int masterPin = GetMasterPin(pinIdx); // only masters get resolved
            DMD_PerPinDataMap::const_iterator ppDataItr(_perpinData.find(masterPin));
            if (ppDataItr != _perpinData.end()) { // found
                std::map<unsigned int, DMD_TValGCellInfo> CellDB;
                // Determine max field width of the WFCell name needed to display the strings
                WFCell_Max_Width = FIELD_WIDTH_WFCELL;
                AliasGroup_Max_Width = FIELD_WIDTH_ALIAS_GRP;
                UTLAliasMapSupport amap = parent.GetPinAliasMap(pinIdx);
                int numGrps = ppDataItr->second->GetNumGroups();
                for (int grpIdx = 0; grpIdx < numGrps; ++grpIdx) {
                    // get WFCGroup data
                    DMD_PerPinWFCGroupData *perpinGrpData = ppDataItr->second->GetWFCGroupData(grpIdx);
                    if (perpinGrpData) {
                        // get cell list
                        const DMD_CellDataList &cellDataList = perpinGrpData->GetCellDataList();
                        for (DMD_CellDataList::const_iterator cellItr = cellDataList.begin(); cellItr != cellDataList.end(); ++cellItr) {
                            const DMD_CellData *orig_data = *cellItr;
                            if (orig_data != NULL) {
                                const DMD_CellData *resolved_data = orig_data;
                                if (orig_data -> IsResolved() == false) 		// find the cell that was resolved
                                    resolved_data = perpinGrpData->GetResolvedAliasGrpCell(orig_data -> GetAliasGrpId());
                                DMD_AddGCellToData(pinIdx, CellDB, orig_data, resolved_data, amap);
                            }
                            if ((*cellItr)->IsResolved()) {
                                int iLen;
                                if ((iLen = strlen((*cellItr)->GetName())) > WFCell_Max_Width)
                                    WFCell_Max_Width = iLen;
//                                if ((iLen = strlen(perpinGrpData->GetAliases((*cellItr)->GetAliasGrpId()).c_str())) > AliasGroup_Max_Width)
//                                    AliasGroup_Max_Width = iLen;
                            } //if ((*cellItr)->IsResolved())
                        } // for (DMD_CellDataList::const_iterator cellItr = cellDataList.begin();
                    } // if (perpinGrpData)
                } // for (int grpIdx = 0;

                // Default the voilation width and resize based on the error.
                Violation_Max_Width = FIELD_WIDTH_VIOLATION;

                // Now check the timing
                bool isFirstError(true), isFirstPWError(true), isFirstRetrigError(true), isFirstPeriodError(true);
                // reported once for each error
                std::map<int, bool> cellValidated; // false by default
                std::map<std::pair<int, int>, int> transValidated;
                // check all transitions
                int num_transitions = parent.GetNumTransitions(pinIdx);
                for (int transIdx = 0; transIdx < num_transitions; ++transIdx) {
                    // get pin transitions
                    UTLWFCompilerSupport::UTLTVTransition pinTrans;
                    if (parent.GetTransition(pinIdx, transIdx, pinTrans)) {
                        // get from cell
                        const DMD_CellData *frCellData = GetCellData(pinIdx, pinTrans.FromSlot);
                        int frGCellid = frCellData -> GetId();
                        if (CellDB.find(frGCellid) == CellDB.end())
                            continue;
                        DMD_TValGCellInfo &frInfo = CellDB[frGCellid];
                        // get to cell
                        const DMD_CellData *toCellData = GetCellData(pinIdx, pinTrans.ToSlot);
                        if (toCellData == NULL) continue;

                        int toGCellid = toCellData -> GetId();
                        if (CellDB.find(toGCellid) == CellDB.end())
                            continue;
                        DMD_TValGCellInfo &toInfo = CellDB[toGCellid];

                        std::pair<int, int> tspair(frInfo.Timeset, toInfo.Timeset);
                        int tested_mask = transValidated[tspair];
                        int this_mask = frInfo.MMask & toInfo.MMask;
                        this_mask |= (this_mask << 8);
                        int mk_mask = ~tested_mask & this_mask;
                        if (mk_mask == 0)
                            continue;		// everything already tested
                        mk_mask = frInfo.MMask | (toInfo.MMask << 8) & ~tested_mask;
                        
                        // get period data
                        int fmk = 0, tmk = 0;
                        const DMD_PeriodData *pData = GetPeriodData(frInfo.CData -> GetWFCGroupIndex());
                        if (!cellValidated[frInfo.Timeset]) {
                        ostringstream fromAliasesStr;
                            DMD_StuffAliases(CellDB, frInfo.Timeset, amap, fromAliasesStr);
                                for (int eIdx1 = 0; eIdx1 < DMD_NUM_TGS; ++eIdx1) {
                                    // format
                                const DMD_FmtMuxData * muxData1 = frInfo.Ref->GetFmtMuxData(eIdx1);
                                    // timing
                                const UTL::Expression &expr1 = frInfo.Ref->GetExpression(eIdx1);
                                    // check for minimum pulse width
                                    for (int eIdx2 = 0; eIdx2 < DMD_NUM_TGS; ++eIdx2) {
                                    if (eIdx1 != eIdx2) { // different edge
                                            // format
                                        const DMD_FmtMuxData * muxData2 = frInfo.Ref->GetFmtMuxData(eIdx2);
                                            // timing
                                        const UTL::Expression &expr2 = frInfo.Ref->GetExpression(eIdx2);
                                            // Check DriveOn to DriveData minimum
                                            FloatM diff(0.0), spec(0.0);
                                            bool checkIOTiming = (muxData1->IsDrive() && muxData2->IsDrive() && ((muxData1->GetId() == UTL_DR_P) || (muxData1->GetId() == UTL_D96_DR_IO)));
                                            if (checkIOTiming) {
                                            if (!muxData1->IsNoOp() && !muxData2->IsNoOp() && !DMD_CheckPulseWidth(pinIdx, pData, muxData1, expr1, muxData2, expr2, diff, spec, false, true, checkIOTiming)) {
                                                    // IO error
                                                    statusFlag = false;
                                                    ostringstream violationStr;
                                                    violationStr << "IO Edge Prior To Data Edge (Spec: Greater than or equal to "
                                                                 << DMD_GetLargestFloat(spec) << ", Actual: "
                                                                 << DMD_GetLargestFloat(diff) << ")";
                                                    int iLen;
                                                    if ((iLen = violationStr.str().length()) > Violation_Max_Width)
                                                        Violation_Max_Width = iLen;

                                                    if (isFirstError) {
                                                        detailedStr << endl << "The following pin failed timing validation: ";
                                                        int pgid = (*pinItr).GetPgid();
                                                        // get pin name
                                                        detailedStr << DMD_GetPinNameFromPgid(pgid);
                                                        detailedStr << endl;
                                                        // done with pin header
                                                        isFirstError = false;
                                                    } // print pin header
                                                if (isFirstPWError)
                                                    isFirstPWError = dmd_PulseWidthHdr(pwErrorStr, AliasGroup_Max_Width, WFCell_Max_Width, Violation_Max_Width);
                                                // sort formatset/timeset by waveformcell
                                                int uniqueId = frInfo.Ref->GetMsUniqueId();
                                                // search
                                                const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(uniqueId);
                                                int num_ms(0);
                                                int *msList = ms.GetList(num_ms);
                                                if (msList) {
                                                    // error
                                                    pwErrorStr << setw(4) << " ";
                                                    pwErrorStr << right;
                                                    pwErrorStr << setw(7) << msList[0]; // only report first location - the rest is filled in by pin compiled info.
                                                    pwErrorStr << setw(2) << " ";
                                                    pwErrorStr << left;
                                                    pwErrorStr << setw(4) << GetTGParamName(eIdx1);
                                                    pwErrorStr << setw(2) << " ";
                                                    pwErrorStr << setw(4) << GetTGParamName(eIdx2);
                                                    pwErrorStr << setw(2) << " ";
                                                    pwErrorStr << setw(AliasGroup_Max_Width) << fromAliasesStr.str();
                                                    pwErrorStr << setw(2) << " ";
                                                    pwErrorStr << setw(WFCell_Max_Width) << frInfo.Ref->GetName();
                                                        pwErrorStr << setw(2) << " ";
                                                        pwErrorStr << violationStr.str() << endl; // Violation
                                                    } // msList
                                                } // IO error
                                            } // check IO to Drive
                                            // Check minimum pulse width
                                        else if (!muxData1->IsNoOp() && !muxData2->IsNoOp() && !DMD_CheckPulseWidth(pinIdx, pData, muxData1, expr1, muxData2, expr2, diff, spec, false, true)) {
                                                // error
                                                statusFlag = false;
                                                ostringstream violationStr;
                                                violationStr << (muxData1->IsDrive() ? "Minimum Pulse Width" : "Minimum Compare Window Width")
                                                             << " (Spec: Greater than or equal to " 
                                                             << DMD_GetLargestFloat(spec) << ", Actual: "
                                                             << DMD_GetLargestFloat(diff) << ")";
                                                int iLen;
                                                if ((iLen = violationStr.str().length()) > Violation_Max_Width)
                                                    Violation_Max_Width = iLen;

                                                if (isFirstError) {
                                                    detailedStr << endl << "The following pin failed timing validation: ";
                                                    int pgid = (*pinItr).GetPgid();
                                                    // get pin name
                                                    detailedStr << DMD_GetPinNameFromPgid(pgid);
                                                    detailedStr << endl;
                                                    // done with pin header
                                                    isFirstError = false;
                                                } // print pin header
                                            if (isFirstPWError)
                                                isFirstPWError = dmd_PulseWidthHdr(pwErrorStr, AliasGroup_Max_Width, WFCell_Max_Width, Violation_Max_Width);
                                            // sort formatset/timeset by waveformcell
                                            int uniqueId = frInfo.Ref->GetMsUniqueId();
                                            // search
                                            const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(uniqueId);
                                            int num_ms(0);
                                            int *msList = ms.GetList(num_ms);
                                            if (msList) {
                                                // error
                                                pwErrorStr << setw(4) << " ";
                                                pwErrorStr << right;
                                                pwErrorStr << setw(7) << msList[0]; // only report first location - the rest is filled in by pin compiled info.
                                                pwErrorStr << setw(2) << " ";
                                                pwErrorStr << left;
                                                pwErrorStr << setw(4) << GetTGParamName(eIdx1);
                                                pwErrorStr << setw(2) << " ";
                                                pwErrorStr << setw(4) << GetTGParamName(eIdx2);
                                                pwErrorStr << setw(2) << " ";
                                                pwErrorStr << setw(AliasGroup_Max_Width) << fromAliasesStr.str();
                                                pwErrorStr << setw(2) << " ";
                                                pwErrorStr << setw(WFCell_Max_Width) << frInfo.Ref->GetName();
                                                pwErrorStr << setw(2) << " ";
                                                pwErrorStr << violationStr.str() << endl; // Violation
                                            }
                                        } 
                                    } 
                                }
                            } 
                            cellValidated[frInfo.Timeset] = true;
                        }
                        for (fmk = 0; fmk < (DMD_NUM_TGS * 2); ++fmk) {
                            if (mk_mask & (1 << fmk)) {		// valid for this timeset
                                    // to cell data
                                int eIdx1 = fmk & 3;
                                if (toInfo.Ref->IsResolved()) {
                                    // format
                                    const DMD_FmtMuxData * muxData1 = frInfo.Ref->GetFmtMuxData(eIdx1);
                                    // timing
                                    const UTL::Expression &expr1 = frInfo.Ref->GetExpression(eIdx1);
                                    for (tmk = 0; tmk < (DMD_NUM_TGS * 2); ++tmk) { // format
                                        if (mk_mask & (0x100 << tmk)) {
                                            int eIdx2 = tmk & 3;
                                            const DMD_FmtMuxData * muxData2 = toInfo.Ref->GetFmtMuxData(eIdx2);
                                            // timing
                                            const UTL::Expression &expr2 = toInfo.Ref->GetExpression(eIdx2);
                                            bool checkReTrigger(eIdx1 == eIdx2);
                                            bool checkIOTiming = (muxData1->IsDrive() && muxData2->IsDrive() && ((muxData2->GetId() == UTL_DR_P) || (muxData2->GetId() == UTL_D96_DR_IO) || (muxData2->GetId() == UTL_DR_OFF)));
                                            if ((fmk >= DMD_NUM_TGS) || (tmk >= DMD_NUM_TGS))
                                                continue;			// Only do the drive side checking
                                            if (checkReTrigger) {
                                                // Check for minimum retrigger
                                                FloatM diff(DMD_MINIMUM_COMPARE_PULSE_WIDTH), spec(DMD_MINIMUM_RETRIGGER_DELAY);
                                                if (!muxData1->IsNoOp() && !muxData2->IsNoOp() && !DMD_CheckPulseWidth(pinIdx, pData, muxData1, expr1, muxData2, expr2, diff, spec, checkReTrigger, false)) {
                                                    // error
                                                    statusFlag = false;
                                                    if (isFirstError) {
                                                        detailedStr << endl << "The following pin failed timing validation: ";
                                                        int pgid = (*pinItr).GetPgid();
                                                        // get pin name
                                                        detailedStr << DMD_GetPinNameFromPgid(pgid);
                                                        detailedStr << endl;
                                                        // done with pin header
                                                        isFirstError = false;
                                                    } // print pin header
                                                    if (isFirstRetrigError)
                                                        isFirstRetrigError = dmd_RetriggerHdr(retrigErrorStr);
                                                    // print data
                                                    retrigErrorStr << right;
                                                    retrigErrorStr << setw(10) << "From:  ";
                                                    retrigErrorStr << left;
                                                    int fromVec(0), toVec(0);
                                                    parent.GetTransitionVectorInfo(pinIdx, pinTrans, fromVec, toVec);
                                                    ostringstream fromStr;
                                                    UTLPatternSupport patSupportFrom(pinTrans.FromPat);
                                                    fromStr << patSupportFrom.GetName() << " + " << fromVec;
                                                    retrigErrorStr << setw(36) << fromStr.str();
                                                    retrigErrorStr << setw(8) << frInfo.CData->GetAlias();
                                                    retrigErrorStr << right;
                                                    retrigErrorStr << setw(12);
                                                    retrigErrorStr << frInfo.Timeset;
                                                    retrigErrorStr << left;
                                                    retrigErrorStr << setw(4) << " ";
                                                    retrigErrorStr << setw(8) << GetTGParamName(eIdx1);
                                                    if (checkReTrigger)
                                                        retrigErrorStr << "Minimum Retrigger Time (Spec: Greater than or equal to ";
                                                    else if (muxData1->IsDrive())
                                                        retrigErrorStr << "Minimum Pulse Width (Spec: Greater than or equal to ";
                                                    else
                                                        retrigErrorStr << "Minimum Compare Window Width (Spec: Greater than or equal to ";

                                                    retrigErrorStr << DMD_GetLargestFloat(spec) << ", Actual: " << DMD_GetLargestFloat(diff) << ")" << endl;
                                                    retrigErrorStr << right;
                                                    retrigErrorStr << setw(10) << "To:  ";
                                                    retrigErrorStr << left;
                                                    ostringstream toStr;
                                                    UTLPatternSupport patSupportTo(pinTrans.ToPat);
                                                    toStr << patSupportTo.GetName() << " + " << toVec;
                                                    retrigErrorStr << setw(36) << toStr.str();
                                                    retrigErrorStr.width(8);
                                                    retrigErrorStr << toInfo.CData->GetAlias();
                                                    retrigErrorStr << right;
                                                    retrigErrorStr << setw(12);
                                                    retrigErrorStr << toInfo.Timeset;
                                                    retrigErrorStr << left;
                                                    retrigErrorStr << setw(4) << " ";
                                                    retrigErrorStr << setw(8) << GetTGParamName(eIdx2);
                                                    retrigErrorStr << endl << endl;
                                                } // error found
                                            } // checkReTrigger
                                                // Check DriveData to DriveOn minimum
                                                FloatM diff(0.0), spec(0.0);
                                            if (checkIOTiming) {
                                                if (!muxData1->IsNoOp() && !muxData2->IsNoOp() && !DMD_CheckPulseWidth(pinIdx, pData, muxData1, expr1, muxData2, expr2, diff, spec, false, false, checkIOTiming)) {
                                                    // IO error
                                                    statusFlag = false;
                                                    if (isFirstError) {
                                                        detailedStr << endl << "The following pin failed timing validation: ";
                                                        int pgid = (*pinItr).GetPgid();
                                                        // get pin name
                                                        const char *PinName = UTL_GetPinName(pgid);
                                                        detailedStr << PinName;
                                                        detailedStr << endl;
                                                        // done with pin header
                                                        isFirstError = false;
                                                    } // print pin header
                                                    // error
                                                    if (isFirstRetrigError)
                                                        isFirstRetrigError = dmd_RetriggerHdr(retrigErrorStr);
                                                    // print data
                                                    retrigErrorStr << right;
                                                    retrigErrorStr << setw(10) << "From:  ";
                                                    retrigErrorStr << left;
                                                    int fromVec(0), toVec(0);
                                                    parent.GetTransitionVectorInfo(pinIdx, pinTrans, fromVec, toVec);
                                                    ostringstream fromStr;
                                                    UTLPatternSupport patSupportFrom(pinTrans.FromPat);
                                                    fromStr << patSupportFrom.GetName() << " + " << fromVec;
                                                    retrigErrorStr << setw(36) << fromStr.str();
                                                    retrigErrorStr << setw(8) << frInfo.CData->GetAlias();
                                                    retrigErrorStr << right;
                                                    retrigErrorStr << setw(12);
                                                    retrigErrorStr << frInfo.Timeset;
                                                    retrigErrorStr << left;
                                                    retrigErrorStr << setw(4) << " ";
                                                    retrigErrorStr << setw(8) << GetTGParamName(eIdx1);
                                                    retrigErrorStr << "Data Edge Prior To Data IO (Spec: Greater than or equal to "
                                                             << DMD_GetLargestFloat(spec) << ", Actual: "
                                                             << DMD_GetLargestFloat(diff) << ")" << endl;
    
                                                    retrigErrorStr << right;
                                                    retrigErrorStr << setw(10) << "To:  ";
                                                    retrigErrorStr << left;
                                                    ostringstream toStr;
                                                    UTLPatternSupport patSupportTo(pinTrans.ToPat);
                                                    toStr << patSupportTo.GetName() << " + " << toVec;
                                                    retrigErrorStr << setw(36) << toStr.str();
                                                    retrigErrorStr.width(8);
                                                    retrigErrorStr << toInfo.CData->GetAlias();
                                                    retrigErrorStr << right;
                                                    retrigErrorStr << setw(12);
                                                    retrigErrorStr << toInfo.Timeset;
                                                    retrigErrorStr << left;
                                                    retrigErrorStr << setw(4) << " ";
                                                    retrigErrorStr << setw(8) << GetTGParamName(eIdx2);
                                                    retrigErrorStr << endl << endl;
                                                } // Edge to IO pulse width
                                            } // check Drive to IO
                                            // Check minimum pulse width
                                            else if (!muxData1->IsNoOp() && !muxData2->IsNoOp() && !DMD_CheckPulseWidth(pinIdx, pData, muxData1, expr1, muxData2, expr2, diff, spec, false, false)) {
                                                // error
                                                statusFlag = false;
                                                if (isFirstError) {
                                                    detailedStr << endl << "The following pin failed timing validation: ";
                                                    int pgid = (*pinItr).GetPgid();
                                                    // get pin name
                                                    const char *PinName = UTL_GetPinName(pgid);
                                                    detailedStr << PinName;
                                                    detailedStr << endl;
                                                    // done with pin header
                                                    isFirstError = false;
                                                } // print pin header
                                                if (isFirstRetrigError)
                                                    isFirstRetrigError = dmd_RetriggerHdr(retrigErrorStr);
                                                // print data
                                                retrigErrorStr << right;
                                                retrigErrorStr << setw(10) << "From:  ";
                                                retrigErrorStr << left;
                                                int fromVec(0), toVec(0);
                                                parent.GetTransitionVectorInfo(pinIdx, pinTrans, fromVec, toVec);
                                                ostringstream fromStr;
                                                UTLPatternSupport patSupportFrom(pinTrans.FromPat);
                                                fromStr << patSupportFrom.GetName() << " + " << fromVec;
                                                retrigErrorStr << setw(36) << fromStr.str();
                                                retrigErrorStr << setw(8) << frInfo.CData->GetAlias();
                                                retrigErrorStr << right;
                                                retrigErrorStr << setw(12);
                                                retrigErrorStr << frInfo.Timeset;
                                                retrigErrorStr << left;
                                                retrigErrorStr << setw(4) << " ";
                                                retrigErrorStr << setw(8) << GetTGParamName(eIdx1);
                                                if (muxData1->IsDrive())
                                                    retrigErrorStr << "Minimum Pulse Width (Spec: Greater than or equal to ";
                                                else
                                                    retrigErrorStr << "Minimum Compare Window Width (Spec: Greater than or equal to ";

                                                retrigErrorStr << DMD_GetLargestFloat(spec) << ", Actual: " << DMD_GetLargestFloat(diff) << ")" << endl;
                                                retrigErrorStr << right;
                                                retrigErrorStr << setw(10) << "To:  ";
                                                retrigErrorStr << left;
                                                ostringstream toStr;
                                                UTLPatternSupport patSupportTo(pinTrans.ToPat);
                                                toStr << patSupportTo.GetName() << " + " << toVec;
                                                retrigErrorStr << setw(36) << toStr.str();
                                                retrigErrorStr.width(8);
                                                retrigErrorStr << toInfo.CData->GetAlias();
                                                retrigErrorStr << right;
                                                retrigErrorStr << setw(12);
                                                retrigErrorStr << toInfo.Timeset;
                                                retrigErrorStr << left;
                                                retrigErrorStr << setw(4) << " ";
                                                retrigErrorStr << setw(8) << GetTGParamName(eIdx2);
                                                retrigErrorStr << endl << endl;
                                            } // minimum pw
                                        } // to cell's edges
                                    } // if (toCellData && toCellData->IsResolved())
                                } 
                            }
                        } 
                        transValidated[tspair] |= mk_mask;
                    }
                } 
                if (!statusFlag) {
                    // print violations
		    fprintf (stdout, (detailedStr.str()).c_str());
                    //std::cout << detailedStr.str();
		    fprintf (stdout, (pwErrorStr.str()).c_str());
                    //std::cout << pwErrorStr.str();
		    fprintf (stdout, (retrigErrorStr.str()).c_str());
                    //std::cout << retrigErrorStr.str();
                    // clear pin's output
                    detailedStr.str("");
                    pwErrorStr.str("");
                    retrigErrorStr.str("");
                    ostringstream infoHeaderStr, infoDetailStr;
                    // print compiled info as well
                    GetPinCompilerInfo(parent, *pinItr, *ppDataItr->second, infoHeaderStr, infoDetailStr, true, true);
                    // print the headliner
		    fprintf (stdout, (infoHeaderStr.str()).c_str());
                    // std::cout << infoHeaderStr.str();
                    // print pin's TG details
		    fprintf (stdout, (infoDetailStr.str()).c_str());
                    //std::cout << infoDetailStr.str();
                    globalStatusFlag = false;
                    statusFlag = true;
                } // error
            } // if (ppDataItr != _perpinData.end())
            bool pin_failed = false;
            if (IsValidPin(pinIdx) && _pinModes[pinIdx] != NULL) {
                 int DrvMode = _pinModes[pinIdx]->GetPinModeDrive();
                 int CmpMode = _pinModes[pinIdx]->GetPinModeCompare();
                 bool pin_header = false;     
                 if (DrvMode == PMDRV_PATTERN) {
                      bool drv_ccell = false;
                      bool io_found = false;      
                      int ncells = parent.GetNumCCells(pinIdx);
                      std::set<string> drv_wfcnames;
                      for (int ii = 0; ii < ncells; ii++) {            
                          const UTLCCellSupport &ccell = parent.GetCompositeCell(pinIdx, ii); 
                          if (ccell.Valid()) {
                              UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                              if ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_INPUT) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                                  drv_ccell = true;
                                  drv_wfcnames.insert((const char*)ccell.GetWFCellName());
                                  std::vector<std::pair<UTL_StateType, UTL::Expression> > drv_events;
                                  ccell.GetWaveformInfo(UTL_DriveWFType, drv_events);
                                  if (drv_events.size() >=2 && (drv_events[1].first == UTL_DR_P) && ((drv_events[1].second.Valid()) && (drv_events[1].second.GetFloatValue().Valid()))) {
                                      io_found = true;
                                      break;
                                  }
                                  else if (drv_events.size() > 2) {
                                      if (((drv_events[1].first == UTL_DR_D) && (drv_events[2].first == UTL_DR_D2))&& ((drv_events[1].second.Valid()) && (drv_events[1].second.GetFloatValue().Valid()))) {
                                          io_found = true;
                                          break;
                                      }
                                  }
                              }
                          }
                      }
                      if (drv_ccell && (io_found == false)) {
                          pin_failed = true;
                          fprintf(stdout, "\n%s%s\n", "The following pin failed timing validation: ", (const char *)(DMD_GetPinNameFromPgid(pinIdx).c_str()));
                          fprintf(stdout, "        %s", "IO Control: Undefined Pin-Driver IO violation. The IO state for this pin is undefined within the PatternSetup object. The PatternSetup pin-mode is set to Drv:Pattern and none of the following waveform cells contain an IO event:\n");
                          std::set<string>::iterator it1;
                          for (it1= drv_wfcnames.begin(); it1!= drv_wfcnames.end(); ++it1) {
                              fprintf(stdout, "            %s\n", (*it1).c_str());       
                          }
                          pin_header = true;
                      }
                 }
                 if (CmpMode == PMCMP_PATTERN) {
                      bool cmp_ccell = false;
                      bool io_found = false;     
                      int ncells = parent.GetNumCCells(pinIdx);
                      std::set<string> cmp_wfcnames;
                      for (int ii = 0; ii < ncells; ii++) {            
                          const UTLCCellSupport &ccell = parent.GetCompositeCell(pinIdx, ii); 
                          if (ccell.Valid()) {
                              UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                              if ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                                  cmp_ccell = true;
                                  cmp_wfcnames.insert((const char*)ccell.GetWFCellName());
                                  std::vector<std::pair<UTL_StateType, UTL::Expression> > cmp_events;
                                  ccell.GetWaveformInfo(UTL_CompareWFType, cmp_events);
                                  if (cmp_events.size() >= 2 && (cmp_events[1].first == UTL_DR_OFF) && ((cmp_events[1].second.Valid()) && (cmp_events[1].second.GetFloatValue().Valid()))) {
                                      io_found = true;
                                      break;
                                  }
                              }
                          }
                      }
                      if (cmp_ccell && (io_found == false)) {
                          pin_failed = true;
                          if (!pin_header)
                              fprintf(stdout, "\n%s%s\n", "The following pin failed timing validation: ", (const char *)(DMD_GetPinNameFromPgid(pinIdx).c_str()));
                          fprintf(stdout, "        %s", "IO Control: Undefined Pin-Driver IO violation. The IO state for this pin is undefined within the PatternSetup object. The PatternSetup pin-mode is set to Cmp:Pattern and none of the following waveform cells contain an IO event:\n");
                          std::set<string>::iterator it1;
                          for (it1= cmp_wfcnames.begin(); it1!= cmp_wfcnames.end(); ++it1) {
                              fprintf(stdout, "            %s\n", (*it1).c_str());      
                          }
                     }
                 }
                 if (pin_failed) {  // show resource usage
                    fprintf(stdout, "\n");
                    GetCompilerInfo(parent, pinIdx);
                    fprintf(stdout, "\n");
                 }
            }

        } // for all pins
    } // if (Pins.Valid())

    if (globalStatusFlag) { // passed
        //std::cout << endl << "Timing Validate passed for Pattern Setup:  " << parent.GetParentName() << endl;
        fprintf (stdout, "Timing Validate passed for Pattern Setup:  %s\n", (const char *)parent.GetParentName());
    }
    else { // failed
        //std::cout << endl << "Timing Validate failed for Pattern Setup:  " << parent.GetParentName() << endl;
        fprintf (stdout, "Timing Validate failed for Pattern Setup:  %s\n", (const char *)parent.GetParentName());
//        UTLWFCompilerSupport wfc_support (GetId ());
//        wfc_support.SetFailStatus ();
    }
    // return
    return globalStatusFlag;
}

// Waveform Capture Support Interfaces
// Get the period value
FloatM DMD_WFCompiler::GetPeriodValue(unsigned int tsIdx) const {
    for (DMD_PeriodList::const_iterator pItr = _perList.begin(); pItr != _perList.end(); ++pItr) {
        const DMD_LTSASet &perLTSAs = (*pItr)->GetLTSASet();
        if (perLTSAs.count(tsIdx)) {
            // found the period
            const UTL::Expression &expr = (*pItr)->GetExpression();
            return expr.GetFloatValue();
        }
    }
    static FloatM notFound;
    return notFound;
}

// Get the capture edge for passed in  tsetFset  set. The output fsetEdge
// stores the edge for each fset. tsetEdge stores the edge for each tset.
bool DMD_WFCompiler::GetCaptureEdge(csc::UINT32 pinIdx, std::set <std::pair <csc::UINT32, csc::UINT32> > &tsetFset, std::map <csc::UINT32, signed int> & fsetEdges, std::map <csc::UINT32, signed int> &tsetEdges) {
    // Status
    bool eStatus(true);
    // get master pin
    int masterPin = GetMasterPin(pinIdx); // only masters get resolved
    // get pin info
    DMD_PerPinDataMap::const_iterator ppDataItr(_perpinData.find(masterPin));
    if (ppDataItr != _perpinData.end()) { // found
        // iterate through all sets
        std::set<std::pair<csc::UINT32, csc::UINT32> >::iterator tsetFsetItr = tsetFset.begin();
        for (; tsetFsetItr != tsetFset.end(); ++tsetFsetItr) {
            int numGrps = ppDataItr->second->GetNumGroups();
            for (int grpIdx = 0; grpIdx < numGrps; ++grpIdx) {
                // get WFCGroup data
                DMD_PerPinWFCGroupData *perpinGrpData = ppDataItr->second->GetWFCGroupData(grpIdx);
                if (perpinGrpData) {
                    // get cell list
                    const DMD_CellDataList &cellDataList = perpinGrpData->GetCellDataList();
                    // loop through all cells
                    for (DMD_CellDataList::const_iterator cellItr = cellDataList.begin(); cellItr != cellDataList.end(); ++cellItr) {
                        if ((*cellItr)->IsResolved()) { // only care for resolved cells
                            int captureIdx = (*cellItr)->GetCaptureEdgeIndex();
                            if (captureIdx >= DMD_NUM_TGS) {
                                eStatus = false;
                            }
                            // build tset/fset info
                            int uniqueId = (*cellItr)->GetMsUniqueId();
                            // search
                            const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(uniqueId);
                            int num_ms(0);
                            int *list = ms.GetList(num_ms);
                            for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
                                if (tsetFsetItr->first == list[msIdx]) {
                                    tsetEdges[tsetFsetItr->first] = captureIdx;
                                    _captureInfo[pinIdx].insert((*cellItr)->GetSlotId());
                                }
                            }
                            // now for the fset
                            uniqueId = (*cellItr)->GetFsUniqueId();
                            // search
                            const UTLMarkerFixedSet &fs = DMD_WFCMarkerManager::Instance()->GetMarkers(uniqueId);
                            int num_fs(0);
                            list = fs.GetList(num_fs);
                            for (int fsIdx = 0; fsIdx < num_fs; ++fsIdx) {
                                if (tsetFsetItr->second == list[fsIdx]) {
                                    fsetEdges[tsetFsetItr->second] = captureIdx;
                                }
                            }
                        } // resolved cell
                    } // all data cells
                } // valid group
            } // wfc group
        } // tset fset itr
    } // pin data
    else { // pin not found
        eStatus = false;
    }
    // return
    return eStatus;
}

// Set the format to passed in format.(compare Hi/Lo).
void DMD_WFCompiler::SetCaptureFormat(unsigned int pinIdx, unsigned int fset, unsigned int edge, csc::keEvent edgeEvent) {
    int masterPin = GetMasterPin(pinIdx);
    // pin data exists and edge's valid
    if (_perpinFsetData.count(masterPin) && (edge >= 0) && (edge < DMD_NUM_TGS)) {
        // get pin format data
        DMD_TGDataList &pinData(_perpinFsetData[masterPin]);
        // get current data for the requested location
        unsigned int currentFsetData = pinData[fset];
        // convert to Unison format
        UTL_StateType evType = DMD_TO_UNISON_EVENT(edgeEvent);
        // get event location from ram manager
        DMD_FmtMuxData *muxData = StateTypeToMuxData(evType);
        if (muxData) {
            // get location of requested event on FLR
            unsigned int loc = muxData->GetRamLocation();
            // clear out previous edge data
            currentFsetData &= ~(DMD_FSET_RAM_MASK << (edge * DMD_FSET_RAM_FIELD));
            // toggle the event for requested TG
            currentFsetData |= (muxData->GetFset() << (edge * DMD_FSET_RAM_FIELD));
        }
        const DMD_FmtMuxDataList & muxDataList = DMD_FmtLogicRamManager::Instance()->GetFmtMuxDataList();
        // disable secondary strobes if exist
        for (int eIdx = 0; eIdx < DMD_NUM_TGS; ++eIdx) {
            if (eIdx == edge)
                continue;
            // get TG's event
            unsigned int event = (currentFsetData >> (eIdx * DMD_FSET_RAM_FIELD)) & DMD_FSET_RAM_DATA;
            if ((muxDataList[event] != NULL) && muxDataList[event]->IsStrobe()) {
                // disable
                currentFsetData |= (DMD_FSET_EDGE_DISABLE << (eIdx * DMD_FSET_RAM_FIELD));
            }
        } // all edges
        // get DPIN96 instrument
        CSCInstrumentType *instrPtr = UTL_DMDGetInstrumentType(DMD_TYPE);
        if (instrPtr) {
            // get dmd helper
            UTL_DMDHelpers *dmdHelper = UTL_DMDHelpers::Instance();
            // get Format Logic Ram manager
            DMD_FmtLogicRamManager *flrManager = DMD_FmtLogicRamManager::Instance();
            // load Format Logic Ram
            std::vector<csc::UINT32> ram0vec, ram1vec;
            // prepare ram data
            flrManager->PrepareRamData(ram0vec, ram1vec);
            // convert to DMD signal ID
            csc::SignalID sigId = dmdHelper->GetSignalIDbyPgid(pinIdx, GetFirstHwType());
            // now write to hw
            try {
                instrPtr->setFormatLogic(sigId, 0, ram0vec, ram1vec);
                instrPtr->setFormat(sigId, fset, currentFsetData);
            } UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
        }
    } // pin data exists
}

// move Timing edge
void DMD_WFCompiler::SetCaptureTiming(unsigned int pinIdx, unsigned int tset, unsigned int edge, double value) {
    // make sure edge's valid
    if (IsValidPin(pinIdx) && (tset < DMD_TSET_RAM_SIZE) && (edge >= 0) && (edge < DMD_NUM_TGS)) {
        // get DPIN96 instrument
        CSCInstrumentType *instrPtr = UTL_DMDGetInstrumentType(DMD_TYPE);
        if (instrPtr) {
            // get dmd helper
            UTL_DMDHelpers *dmdHelper = UTL_DMDHelpers::Instance();
            // convert to DMD signal ID
            csc::SignalID sigId = dmdHelper->GetSignalIDbyPgid(pinIdx, GetFirstHwType());
            // write to hw
            try {
                instrPtr->setTiming_waveform(sigId, tset, edge, DMD_TG_PICOSECOND(value));
            } UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
        }
    }
}

// restore the timing image for passed tset, fset.
void DMD_WFCompiler::RestoreTiming() {
    CSCInstrumentType *instrPtr = UTL_DMDGetInstrumentType(DMD_TYPE);
    if (!instrPtr)
        return; // pointless to continue

    if (_storedState->isValid() == false) {
        // We need to rebuild the storedState stuff.
        UTLWFCompilerSupport parent(GetId());
        Execute (parent);
    }

    // restore timing formats
    _storedState->restore();
    // restore timing edges
    // get dmd helper
    UTL_DMDHelpers *dmdHelper = UTL_DMDHelpers::Instance();
    std::map<int, std::set<int> >::iterator pinInfoItr; // pin-tsets
    // get dmd helper
    for (pinInfoItr = _captureInfo.begin(); pinInfoItr != _captureInfo.end(); ++pinInfoItr) {
        // all pin indexes are valid
        const std::set<int> &cellIDs(pinInfoItr->second);
        for (std::set<int>::const_iterator cellIDItr = cellIDs.begin(); cellIDItr != cellIDs.end(); ++cellIDItr) {
            const DMD_CellData *captureCell = GetCellData(pinInfoItr->first, *cellIDItr);
            // cell is already resolved
            int uniqueId = captureCell->GetMsUniqueId();
            // get tg index
            int tgIdx = captureCell->GetCaptureEdgeIndex();
            // get expression
            const UTL::Expression &tgExpr = captureCell->GetExpression(tgIdx);
            if (tgExpr.Valid()) { // restore all timing values
                // get value
                const FloatM &tsValue = tgExpr.GetFloatValue();
                // search
                const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(uniqueId);
                int num_ms(0);
                int *list = ms.GetList(num_ms);
                for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
                    // convert to DMD signal ID
                    csc::SignalID sigId = dmdHelper->GetSignalIDbyPgid(pinInfoItr->first, GetFirstHwType());
                    // write to hw
                    try {
                        if (tsValue.GetDataConfig() == SV_SCALAR_S) {
                            // pin value
                            instrPtr->setTiming(sigId, list[msIdx], tgIdx, DMD_TG_PICOSECOND(tsValue.GetScalarValue()));
                        }
                        else { // site values
                            SiteIter siter = ActiveSites.Begin();
                            for (siter.Begin(); !siter.End(); ++siter) {
                                // commit
                                instrPtr->setTiming(sigId, list[msIdx], tgIdx, DMD_TG_PICOSECOND(tsValue[*siter]));
                            }
                        }
                    } UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
                } // tsets
            } // valid
        } // cells
    } // pins
    if (_debugPrint) {
        std::cout << "WFCompiler ID = " << _wfcId << " restored" << std::endl;
    }
    // no keep
    _captureInfo.clear();
}

#if 0  // Todo:  caredPins  This is not used ... JH 05/03/13
// Fail Processing Support Interface
void DMD_WFCompiler::GetPinEventType(unsigned int fmtIdx, unsigned int pinIdx, std::vector <UTL_StateType> &events) {
    // initialize
    events.resize(DMD_NUM_TGS, UTL_XCARE);
    // Todo:  Should we get the caredPins from the generic layer??
    if (IsValidPin(pinIdx) && _caredPins[pinIdx] != UTL_VOID) { // cared pins only
        int masterPin = GetMasterPin(pinIdx);
        // get pin format set (256 locations deep)
        DMD_TGDataList &pinData(_perpinFsetData[masterPin]);
        // get loaded mux data list
        const DMD_FmtMuxDataList &muxDataList = DMD_FmtLogicRamManager::Instance()->GetFmtMuxDataList();
        // get pin format set data for the given formatset index
        if ((fmtIdx < DMD_FSET_RAM_SIZE) && pinData[fmtIdx]) { // valid fset index
            unsigned int formatSet(pinData[fmtIdx]);
            // now extract the format
            for (int eIdx = 0; eIdx < DMD_NUM_TGS; ++eIdx) {
                // get TG's event
                unsigned int event = (formatSet >> (eIdx * DMD_FSET_RAM_FIELD)) & DMD_FSET_RAM_DATA;
                if (muxDataList[event] != NULL) {
                    // get eventtype from mux
                    UTL_StateType eventType = (UTL_StateType) muxDataList[event]->GetId();
                    // add to event list
                    events.push_back(eventType);
                }
            } // all edges
        } // valid fset index
    } // valid pin
}
#endif
// return the  cell direction for the specified pgid (pin) which has the gcellids
DMD_WFCellType DMD_WFCompiler::GetPinDirection(int pin, std::vector <int>& gcellids) const {
    DMD_WFCellType pin_dir = DMD_UNDEFINED;

    UTLWFCompilerSupport parent(_wfcId);
    int num_ccells = parent.GetNumCCells(pin);
    for (int cIdx = 0; cIdx < num_ccells; ++cIdx) {
        const UTLCCellSupport &ccell = parent.GetCompositeCell(pin, cIdx);
        int gcellId = ccell.GetGCell().GetID();
        if (std::find(gcellids.begin(), gcellids.end(), gcellId) != gcellids.end()) {
            // gcellId found, so use its direction
            const UTLCCellSupport::UCellAliasInfoStruct cCellInfo = ccell.GetAliasInfo();
            UTLCCellSupport::UCellAliasDirEnum aliasDir = cCellInfo.AliasDirection;
            DMD_WFCellType cell_dir = DMD_UNDEFINED;
            switch(aliasDir) {
            case UTLCCellSupport::AM_DIR_INPUT:
                cell_dir = DMD_INPUTCELL;
                break;
            case UTLCCellSupport::AM_DIR_OUTPUT:
            case UTLCCellSupport::AM_DIR_MASK:
                cell_dir = DMD_OUTPUTCELL;
                break;
            }
            if (pin_dir == DMD_UNDEFINED) {
                pin_dir = cell_dir;
            }
            else {
                if (((cell_dir == DMD_INPUTCELL) && (pin_dir != DMD_INPUTCELL)) ||
                    ((cell_dir == DMD_OUTPUTCELL) && (pin_dir != DMD_OUTPUTCELL))) {
                    // change the IO type to DMD_BIDIRECTCELL
                    pin_dir = DMD_BIDIRECTCELL;
                    break; // out of for (int cIdx = 0; ...) loop
                }
            }
        } // if (std::find(gcellids.begin(), ...)
    } // for (int cIdx = 0; ...)
    if (_debugPrint) {
        std::cout << "DMD_WFCompiler::GetPinDirection(_wfcId = " << _wfcId << ", pin = " << pin << "), pin_dir = " << pin_dir << std::endl;
    }
    return pin_dir;
}

// service call to Dump the Debug information
bool DMD_WFCompiler::DebugDump(UTLWFCompilerSupport &parent) {
    // status
    bool statusFlag(true);

    // Dump of the private members...
    std::cout << "*** DMD_WFCompiler DebugDump for PatternSequence " << parent.GetParentName() << " ***"  << std::endl;
    std::cout << "Dump of Private members ..." << std::endl;
    std::cout << "  _wfcId = " << _wfcId << ", ";
    std::cout << "_name = " << _name << ", ";
    std::cout << "_numWFCGroups = " << _numWFCGroups << ", ";
    std::cout << "_numPins = " << _numPins << ", ";
    std::cout << "_wfcResolved = " << _wfcResolved << ", ";
    std::cout << "_hasSharedResources = " << _hasSharedResources << ", ";
    std::cout << "_PeriodMCLHandle = " << _PeriodMCLHandle << ", ";
    std::cout << "_PinMCLHandle = " << _PinMCLHandle << ", ";
    std::cout << "_digSlice (domainId = " << _digSlice.GetDomainId() << ", dataRatio = " << _digSlice.GetDataRatio() << ")" << std::endl;

    if (_parentPins.Valid()) {
        std::cout << "  _parentPins = ";
        utl_IPinML ip = UTL_GetInternalPinML(_parentPins);
        const char *sep("");
        for (utl_IPinMLIter it1 = ip.Begin(NO_SITES); !it1.End(); ++it1, sep=", ") {
            std::cout << sep << DMD_GetPinNameFromPgid(it1->GetPgid());
        }
        std::cout << endl;
    }

    // get care pins from UTL WFC
    const PinML &Pins = parent.GetCachedTestPins();
    if (Pins.Valid()) {
        std::cout << "  Cared Pins kept in UTL WFC = ";
        utl_IPinML ip = UTL_GetInternalPinML(Pins);
        const char *sep("");
        for (utl_IPinMLIter it1 = ip.Begin(NO_SITES); !it1.End(); ++it1, sep=", ") {
            std::cout << sep << DMD_GetPinNameFromPgid(it1->GetPgid());
        }
        std::cout << endl;
    }

    std::cout << "  _hwTypes[] = ";
    for (DMD_HwTypes::iterator typeItr = _hwTypes.begin(); typeItr != _hwTypes.end(); ++typeItr) {
        std::cout << *typeItr << ", ";
    }
    std::cout << std::endl;

    std::cout << "  _perpinHwType ..." << std::endl;
    for (int pinIdx = 0; pinIdx < _numPins; ++pinIdx) {
        std::cout << "    Pin " << DMD_GetPinNameFromPgid(pinIdx);
        DMD_HwTypes &pinHwTypes(_perpinHwType[pinIdx]);
        const char *sep("");
        for (DMD_HwTypes::iterator typeItr = pinHwTypes.begin(); typeItr != pinHwTypes.end(); ++typeItr, sep=", ") {
            std::cout << sep << " - HwType = " << *typeItr;
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;

    int pinIndex = 0;
    std::cout << "  _pgidToMasterPgid ..." << std::endl;
    for (std::vector <int>::iterator itr2 = _pgidToMasterPgid.begin(); itr2 != _pgidToMasterPgid.end(); itr2++) {
        std::cout << "    Pgid = " << *itr2 << ", PinName = " << DMD_GetPinNameFromPgid(pinIndex) << std::endl;
        pinIndex++;
    }
    std::cout << std::endl;

    std::cout << "  _pinModes (Low Speed Attributes) ..." << std::endl;
    for (int pinIdx2 = 0; pinIdx2 < _numPins; ++pinIdx2) {
        if (_pinModes[pinIdx2] != NULL) {
            std::cout << "    Pin " << DMD_GetPinNameFromPgid(pinIdx2);

            std::cout << ", Mode Mux: ";
            int pmMode = _pinModes[pinIdx2]->GetPinModeMux();
            switch (pmMode) {
                case UTL::PMMUX_NONE:
                    std::cout << "NONE";
                    break;
                case UTL::PMMUX_DUAL:
                    std::cout << "DUAL";
                    break;
                case UTL::PMMUX_QUAD:
                    std::cout << "QUAD";
                    break;
                case UTL::PMMUX_NOT_DEFINED:
                default:
                    std::cout << "UNDEFINED";
                    break;
            }

            std::cout << ", Mode Diff: ";
            pmMode = _pinModes[pinIdx2]->GetPinModeDiff();
            switch (pmMode) {
                case UTL::PMDIF_NONE:
                    std::cout << "NONE";
                    break;
                case UTL::PMDIF_BIDIRECT:
                    std::cout << "BIDIRECT";
                    break;
                case UTL::PMDIF_IN:
                    std::cout << "INPUT";
                    break;
                case UTL::PMDIF_OUT:
                    std::cout << "OUPUT";
                    break;
                case UTL::PMDIF_NOT_DEFINED:
                default:
                    std::cout << "UNDEFINED";
                    break;
            }

            std::cout << ", Mode Drive: ";
            pmMode = _pinModes[pinIdx2]->GetPinModeDrive();
            switch (pmMode) {
                case UTL::PMDRV_PATTERN:
                    std::cout << "PATTERN";
                    break;
                case UTL::PMDRV_LOW:
                    std::cout << "LOW";
                    break;
                case UTL::PMDRV_HIGH:
                    std::cout << "HIGH";
                    break;
                case UTL::PMDRV_OFF:
                    std::cout << "OFF";
                    break;
                case UTL::PMDRV_ON:
                    std::cout << "ON";
                    break;
                case UTL::PMDRV_NOT_DEFINED:
                default:
                    std::cout << "UNDEFINED";
                    break;
            }
            std::cout << ", Mode Compare: ";
            pmMode = _pinModes[pinIdx2]->GetPinModeCompare();
            switch (pmMode) {
                case UTL::PMCMP_PATTERN:
                    std::cout << "PATTERN";
                    break;
                case UTL::PMCMP_MASK:
                    std::cout << "MASK";
                    break;
                case UTL::PMCMP_SRC_SYNC:
                    std::cout << "SOURCE SYNC";
                    break;
                case UTL::PMCMP_NOT_DEFINED:
                default:
                    std::cout << "UNDEFINED";
                    break;
            }

            std::cout << ", Mode Load: ";
            pmMode = _pinModes[pinIdx2]->GetPinModeLoad();
            switch (pmMode) {
                case UTL::PMLD_ACTIVE_LOAD:
                    std::cout << "NORMAL";
                    break;
                case UTL::PMLD_OFF:
                    std::cout << "OFF";
                    break;
                case UTL::PMLD_VTT:
                    std::cout << "VTT";
                    break;
                case UTL::PMLD_HVTT:
                    std::cout << "HVTT";
                    break;
                case UTL::PMLD_RLOAD:
                    std::cout << "RLOAD";
                    break;
                case UTL::PMLD_NOT_DEFINED:
                default:
                    std::cout << "UNDEFINED";
                    break;
            }

            std::cout << ", Clock: ";
            pmMode = _pinModes[pinIdx2]->GetPinModeClock();
            switch (pmMode) {
                case UTL::PMCLK_T0:
                    std::cout << "T0";
                    break;
                case UTL::PMLD_NOT_DEFINED:
                default:
                    std::cout << "UNDEFINED";
                    break;
            }
            std::cout << std::endl;
        } // if (_pinModes[pinIdx2] != NULL)
    } // for (int pinIdx2 = 0; pinIdx2 < _numPins; ++pinIdx2)

    std::cout << "  DMD_WFCompiler - PinModes resolved ... " << std::endl;
    // for all drives
    for (int pmIdx = UTL::PMDRV_PATTERN; pmIdx != UTL::PMDRV_NOT_DEFINED; ++pmIdx) {
        int exprId = _localPMDriveExprIdList[pmIdx];
        if (exprId != -1) {
            const UTL::Expression &expr = parent.GetLocalExpression(exprId);
            const PinML grpPins = expr.GetPinValue();
            if (grpPins.Valid()) {
                std::cout << "    DriveMode = ";
                switch (pmIdx) {
                    case UTL::PMDRV_LOW:
                        std::cout << "DRIVE MODE FORCE LOW" << std::endl;
                        break;
                    case UTL::PMDRV_HIGH:
                        std::cout << "DRIVE MODE FORCE HIGH" << std::endl;
                        break;
                    case UTL::PMDRV_OFF:
                        std::cout << "DRIVE MODE OFF" << std::endl;
                        break;
                    case UTL::PMDRV_ON:
                        std::cout << "DRIVE MODE ON" << std::endl;
                        break;
                    case UTL::PMDRV_PATTERN:
                        std::cout << "DRIVE MODE PATTERN" << std::endl;
                        break;
                    default:
                        std::cout << "DRIVE MODE UNKNOWN" << std::endl;
                        break;
                }
                std::cout << "      Pins = ";
                utl_IPinML ip = UTL_GetInternalPinML(grpPins);
                const char *sep("");
                for (utl_IPinMLIter it1 = ip.Begin(NO_SITES); !it1.End(); ++it1, sep=", ") {
                    std::cout << sep << DMD_GetPinNameFromPgid(it1->GetPgid());
                }
                std::cout << endl;
            }
        }
    }

    // for all compares
    for (int pmIdx = UTL::PMCMP_PATTERN; pmIdx != UTL::PMCMP_NOT_DEFINED; ++pmIdx) {
        int exprId = _localPMCompareExprIdList[pmIdx];
        if (exprId != -1) {
            const UTL::Expression &expr = parent.GetLocalExpression(exprId);
            const PinML grpPins = expr.GetPinValue();
            if (grpPins.Valid()) {
                std::cout << "    CompareMode = ";
                switch (pmIdx) {
                    case UTL::PMCMP_MASK:
                        std::cout << "COMPARE MODE OFF" << std::endl;
                        break;
                    case UTL::PMCMP_PATTERN:
                        std::cout << "COMPARE MODE PATTERN" << std::endl;
                        break;
                    default:
                        std::cout << "COMPARE UNKNOWN" << std::endl;
                        break;
                }
                std::cout << "      Pins = ";
                utl_IPinML ip = UTL_GetInternalPinML(grpPins);
                const char *sep("");
                for (utl_IPinMLIter it1 = ip.Begin(NO_SITES); !it1.End(); ++it1, sep=", ") {
                    std::cout << sep << DMD_GetPinNameFromPgid(it1->GetPgid());
                }
                std::cout << endl;
            }
        }
    }

    // for all terminations
    for (int pmIdx = UTL::PMLD_ACTIVE_LOAD; pmIdx != UTL::PMLD_NOT_DEFINED; ++pmIdx) {
        int exprId = _localPMLoadExprIdList[pmIdx];
        if (exprId != -1) {
            const UTL::Expression &expr = parent.GetLocalExpression(exprId);
            const PinML grpPins = expr.GetPinValue();
            if (grpPins.Valid()) {
                std::cout << "    LoadMode = ";
                switch (pmIdx) {
                    case UTL::PMLD_VTT:
                        std::cout << "LOAD MODE VTT" << std::endl;
                        break;
                    case UTL::PMLD_RLOAD:
                        std::cout << "LOAD MODE RESISTIVE" << std::endl;
                        break;
                    case UTL::PMLD_OFF:
                        std::cout << "LOAD MODE OFF" << std::endl;
                        break;
                    default:
                        std::cout << "LOAD MODE UNKNOWN" << std::endl;
                        break;
                }
                std::cout << "      Pins = ";
                utl_IPinML ip = UTL_GetInternalPinML(grpPins);
                const char *sep("");
                for (utl_IPinMLIter it1 = ip.Begin(NO_SITES); !it1.End(); ++it1, sep=", ") {
                    std::cout << sep << DMD_GetPinNameFromPgid(it1->GetPgid());
                }
                std::cout << endl;
            }
        }
    }
    std::cout << std::endl;

    std::cout << "  _captureInfo ..." << std::endl;
    std::map <int, std::set <int> >::iterator pinInfoItr; // pin-tsets
    for (pinInfoItr = _captureInfo.begin (); pinInfoItr != _captureInfo.end (); ++pinInfoItr) {
        // all pin indexes are valid
        const std::set <int> &cellIDs (pinInfoItr->second);
        std::cout << "    PinIndex = " << pinInfoItr->first << " cellID's: ";
        for (std::set <int>::const_iterator cellIDItr = cellIDs.begin (); cellIDItr != cellIDs.end (); ++cellIDItr) {
            std::cout << *cellIDItr << ", ";
        }
    }
    std::cout << std::endl;

    std::cout << "  _localBaseExprMap ..." << std::endl;
    for (std::map <int, int>::iterator baseMapItr = _localBaseExprMap.begin(); baseMapItr != _localBaseExprMap.end(); ++baseMapItr) {
        std::cout << "    ExprHandle = " << baseMapItr->first << " Expr: " << baseMapItr->second << std::endl;
    }

    std::cout << "  DMD_Compiler - TIMING RESOLVE STATUS... " << std::endl;
    for (DMD_PerPinDataMap::iterator ppItr = _perpinData.begin(); ppItr != _perpinData.end(); ++ppItr) {
        if (ppItr->second) { // pin is valid and has resolvable wfs
            std::cout << "    Pin = " << DMD_GetPinNameFromPgid(ppItr->first) << std::endl;
            // Get the Digital Slice for this pin
            UTLDigitalSlice pinDS = parent.GetPinContext(ppItr->first);
            // Get the number of groups (WFTRefs) for this Digital Slice
            int numGrps = parent.GetNumGroups (pinDS);
            for (int gIdx = 0; gIdx < numGrps; ++gIdx) {
                const UTLWFCGroupSupport &wfcGroup = parent.GetGroup(pinDS, gIdx);
                std::cout << "      Group index " << gIdx << ", '" << wfcGroup.GetName() << "' Compiled GCells: (GCellID:SlotID:Alias:Type:Status)" << std::endl;
                DMD_PerPinWFCGroupData *perpinGrpData = ppItr->second->GetWFCGroupData(gIdx);
                if (perpinGrpData) {
                    const DMD_CellDataList & cellDataList = perpinGrpData->GetCellDataList();
                    for (DMD_CellDataList::const_iterator cItr = cellDataList.begin(); cItr != cellDataList.end(); ++cItr) {
                        std::cout << "(" << (*cItr)->GetId() << ":" << (*cItr)->GetSlotId() << ":" << (*cItr)->GetAlias();
                        if ((*cItr)->IsScanCell()) {
                            std::cout << ":Scan";
                        }
                        else {
                            std::cout << ":Norm";
                        }
                        if ((*cItr)->IsResolved()) {
                            std::cout << ":Resolved) ";
                        }
                        else {
                            std::cout << ":Skipped) ";
                        }
                    } // all cells
                } // perpinGrpData
                std::cout << std::endl;
            }
        } // valid pin
    } // perpin data map

    // dumping resource allocator info.
    DMD_FsetResourceAllocator::Instance()->Print();

    int cpgid = parent.GetPatternNameSpace().GetID();

    // get lookup table
    PatternGroupLookup &lkTable = GetPatternGroupLookup(cpgid);
    const LookUpTable &fmtTable = lkTable.GetFmtSetLookupTable();
    int fsetSize = fmtTable.size();
    std::cout << "  DMD_WFCompiler - FORMAT SET LOOKUP TABLE:  PatternGroup Id = " << cpgid << std::endl;
    for (LookUpTable::const_iterator fmtItr = fmtTable.begin(); fmtItr != fmtTable.end(); ++fmtItr) {
        std::cout << "    GWID id = " << fmtItr->first << " data = " << fmtItr->second << std::endl;
    }
    std::cout << std::endl;

    std::cout << "  DMD_WFCompiler - TIME SET LOOKUP TABLE: PatternGroup Id = " << cpgid << std::endl;
    const LookUpTable &tsetTable = lkTable.GetTmSetLookupTable();
    for (LookUpTable::const_iterator tsItr = tsetTable.begin(); tsItr != tsetTable.end(); ++tsItr) {
        std::cout << "    GWID id = " << tsItr->first << " data = " << tsItr->second << std::endl;
    }
    std::cout << std::endl;

    std::cout << "  DMD_WFCompiler - DATA LOOKUP TABLE: PatternGroup Id = " << cpgid << std::endl;
    const DataLookUpTable &dataTable = lkTable.GetDataLookupTable();
    int dataTableSize = dataTable.size();
    if (dataTableSize < _numPins)
    {
        std::cout <<  "  DMD_WFCompiler - DATA LOOKUP TABLE: size =" << dataTableSize << " < numPins=" << _numPins << std::endl;
    }
    for (int pIdx = 0; pIdx < std::min(dataTableSize,_numPins); ++pIdx) {
        if (IsValidPin(pIdx)) {
            UTLDigitalSlice pinDS = parent.GetPinContext(pIdx);
            int numGrps = parent.GetNumGroups (pinDS);
            for (int gIdx = 0; gIdx < numGrps; ++gIdx) {
                // get wfc group
                const UTLWFCGroupSupport &wfcGroup = parent.GetGroup(pinDS, gIdx);
                StringS grpName = wfcGroup.GetWFTName().GetName();
                std::cout << "  WFTRef = " << grpName << std::endl;
                int num_gcells = wfcGroup.GetNumGCells(pIdx);
                for (int cIdx = 0; cIdx < num_gcells; ++cIdx) {
                    int gcellId = wfcGroup.GetGCell(pIdx, cIdx).GetID();
                    std::cout << "    Pin = " << DMD_GetPinNameFromPgid(pIdx) << " GCellID = " << gcellId << " data = ";
                    int data(0);
                    std::map<unsigned int, unsigned char>::const_iterator luItr = dataTable[pIdx].find(gcellId);
                    if (luItr != dataTable[pIdx].end()) {
                        data = luItr->second;
                    }
                    std::cout << data << std::endl;
                }
            }
        }
    }
    std::cout << std::endl;

    std::cout << "  DMD_WFCompiler - FORMAT SET RAM TABLE" << std::hex << std::endl;
    for (DMD_PerPinRamDataMap::iterator ppItr = _perpinFsetData.begin(); ppItr != _perpinFsetData.end(); ++ppItr) {
        std::cout << "    Pin = " << DMD_GetPinNameFromPgid((*ppItr).first) << std::endl;
        // get pin format set
        DMD_TGDataList &pinData(_perpinFsetData[(*ppItr).first]);
        for (int ramIdx = 0; ramIdx < pinData.size(); ++ramIdx)
            std::cout << "     location = 0x" << ramIdx << " data = 0x" << pinData[ramIdx] << std::endl;
    }
    std::cout << std::endl;

    std::cout << "  DMD_WFCompiler - FORMAT LOGIC RAM TABLE" << std::hex << std::endl;
    const DMD_FmtMuxDataList &dataList = DMD_FmtLogicRamManager::Instance()->GetFmtMuxDataList();
    for (DMD_FmtMuxDataList::const_iterator mItr = dataList.begin(); mItr != dataList.end(); ++mItr) {
        if (*mItr) {
            std::cout << "    location = 0x" << (*mItr)->GetRamLocation() << " Id = 0x" << (*mItr)->GetId() << " ram 0 = 0x" << (*mItr)->GetRam0DataWord() << " ram 1 = 0x" << (*mItr)->GetRam1DataWord() << std::endl;
        }
    }
    std::cout << std::dec;
    std::cout << std::endl;

    std::cout << "  _storedState ... " << std::endl;
    if (_storedState != NULL) {
        if (_storedState->isValid( )) {
            std::cout << "    is Valid" << std::endl;
        }
    }
    std::cout << std::endl;

    std::cout << "  _perList ... " << std::endl;
    for (DMD_PeriodList::const_iterator pItr = _perList.begin(); pItr != _perList.end(); ++pItr) {
        std::cout << "    Period ID = " << (*pItr)->GetId() << ", Period Name = " << (*pItr)->GetName() << std::endl;
    }
    std::cout << std::endl;

    std::cout << "  Pin Comparator Setup ..." << std::endl;
    int perpinTGSetupSize = _perpinTGSetup.size();
    if (_numPins >= perpinTGSetupSize)
        std::cout << " Pin Comparator Setup ... numPins=" << _numPins << " >= _perpinTGSetup.size()=" << perpinTGSetupSize << std::endl;
    for (int pIdx = 0; pIdx < _numPins; ++pIdx) {
        if (IsValidPin(pIdx) && pIdx < perpinTGSetupSize && _perpinTGSetup[pIdx] != NULL) {
            std::cout << "    Pin = " << DMD_GetPinNameFromPgid(pIdx) << " TG Fail mode = 0x" << std::hex << _perpinTGSetup[pIdx]->GetHwValue() << std::dec << std::endl;
        }
    }
    std::cout << std::endl;

    DMD_WFCMarkerManager::Instance()->Print();
    std::cout << std::endl;

    std::cout << "*** End of dump of Private members ... ***" << std::endl << std::endl;
    std::cout << std::dec;

    // return
    return statusFlag;
}

// DMD_WFCManager
DMD_WFCManager * DMD_WFCManager::_instance = 0;

DMD_WFCManager * DMD_WFCManager::Instance() {
    // note: no multi-thread support
    if (_instance == NULL) {
        _instance = new DMD_WFCManager();
    }
    return _instance;
}

// constructor
DMD_WFCManager::DMD_WFCManager() :
    _translationTblCreated(false), _wfLib(), _hwTypes(), _has16MB(false), _debugPrint(false), _lookupTable(), _perSectionCache() {
    _debugPrint = (getenv("DMD_WFC_DEBUG") != NULL);
}

// destructor
DMD_WFCManager::~DMD_WFCManager() {
    // delete all wfcs
    for (DMD_WFCMap::iterator wfcItr(_wfcMap.begin()); wfcItr != _wfcMap.end(); ++wfcItr) {
        if (*wfcItr)
            delete *wfcItr;
    }
    _wfcMap.clear();
    // clear all lookup tables
    for (DMD_LookupTable::iterator ltItr(_lookupTable.begin()); ltItr != _lookupTable.end(); ++ltItr) {
        if (*ltItr)
            delete *ltItr;
    }
    _lookupTable.clear();

    for (std::vector <WFCManagerConcurrentCache *>::iterator itr = _perSectionCache.begin(); itr != _perSectionCache.end(); itr++) {
        if (*itr) {
            delete (*itr);
        }
    }
    _perSectionCache.clear();
}

DMD_WFCManager::WFCManagerConcurrentCache::WFCManagerConcurrentCache() :
    _activeWFCId(-1), _syncedPins(), _syncedSites() {
}

void DMD_WFCManager::WFCManagerConcurrentCache::init() {
    _activeWFCId = -1;
    _syncedPins = PinML();
    _syncedSites = NO_SITES;
}

DMD_WFCManager::WFCManagerConcurrentCache * DMD_WFCManager::perSectionCache(void) {
    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    sectionNum += 1; // compensate for the fact that it can be -1, when it is not in concurrent test context

    if (sectionNum >= _perSectionCache.size()) {
        _perSectionCache.resize(sectionNum + 1);
    }
    DMD_WFCManager::WFCManagerConcurrentCache *return_cache_ptr = _perSectionCache[sectionNum];
    if (return_cache_ptr == NULL) {
        return_cache_ptr = new DMD_WFCManager::WFCManagerConcurrentCache;
        _perSectionCache[sectionNum] = return_cache_ptr;
    }
    return return_cache_ptr;
}

void DMD_WFCManager::Config(bool has16MB, int Dpin16MBType, bool has32MB, int Dpin32MBType, bool has64MB, int Dpin64MBType) {
    // initialize hw types
    if (_hwTypes.empty()) {
        // Do it only once.
	_has16MB = has16MB;
        if (has16MB)
            _hwTypes.push_back(Dpin16MBType);
        if (has32MB)
            _hwTypes.push_back(Dpin32MBType);
        if (has64MB)
            _hwTypes.push_back(Dpin64MBType);
    }
    // create translation table
    CreateTranslationTable(); // preload event
}

const DMD_HwTypes &  DMD_WFCManager::GetHwTypes() const {
    return _hwTypes;
}

// create new WFC if there isn't one
DMD_WFCompiler * DMD_WFCManager::getWFCompiler(UTLWFCompilerSupport &parent) {
    // get parent's id
    unsigned int wfcId = parent.GetID();
    // check if realloc needed
    if (wfcId >= _wfcMap.size()) {
        // needs to realloc
        _wfcMap.resize(wfcId + 1);
        // create a new one
        _wfcMap[wfcId] = new DMD_WFCompiler(wfcId, parent.GetParentName(), GetHwTypes(), _has16MB, _debugPrint);
    }
    else if (_wfcMap[wfcId] == NULL) { // no-resize
        // create a new one
        _wfcMap[wfcId] = new DMD_WFCompiler(wfcId, parent.GetParentName(), GetHwTypes(), _has16MB, _debugPrint);
    }
    return _wfcMap[wfcId];
}

DMD_WFCompiler * DMD_WFCManager::getWFCompiler(int wfcId) {
    if (wfcId < 0) {
        return NULL;
    }
    // check if realloc needed
    if (wfcId >= _wfcMap.size()) {
        // needs to realloc
        _wfcMap.resize(wfcId + 1);
        StringS name("CAPTURE_PSEQ");
        // create a new one
        _wfcMap[wfcId] = new DMD_WFCompiler(wfcId, name, GetHwTypes(), _has16MB, _debugPrint);
    }
    else if (_wfcMap[wfcId] == NULL) { // no-resize
        StringS name("CAPTURE_PSEQ");
        // create a new one
        _wfcMap[wfcId] = new DMD_WFCompiler(wfcId, name, GetHwTypes(), _has16MB, _debugPrint);
    }
    // return compiler from the list
    return _wfcMap[wfcId];
}

// external interface
void DMD_WFCManager::ProcessEvent(const UTL_WFC_EXEC_EVENTS & evt, UTLWFCompilerSupport &parent, int pgid) {
  // look up wfc
  DMD_WFCompiler * dmd_wfc = getWFCompiler(parent);
  // process the event
  dmd_wfc->ProcessEvent(evt, parent, pgid);


  // set active wfc
  WFCManagerConcurrentCache * psc = perSectionCache();
  psc->_activeWFCId = dmd_wfc->GetId();
}

// preload event
void DMD_WFCManager::CreateTranslationTable() {
  if (!IsTranslationTableCreated() && !_hwTypes.empty()) {
    // intialize
    _wfLib.reserve(UTL_AllWFTypes); // drive & compare
    // create drive table and submit to Unison (WaveformValidate)
    DMD_WaveShapes *dWfLib = new DMD_WaveShapes(UTL_DriveWFType);
        dWfLib->SubmitToUnison(_hwTypes[0], "D96");
    _wfLib[UTL_DriveWFType] = dWfLib;
    // create compare table and submit to Unison (WaveformValidate)
    DMD_WaveShapes *cWfLib = new DMD_WaveShapes(UTL_CompareWFType);
        cWfLib->SubmitToUnison(_hwTypes[0], "D96");
    _wfLib[UTL_CompareWFType] = cWfLib;
    // mark created
    _translationTblCreated = true;
  }
}

const DMD_WaveShapes & DMD_WFCManager::GetTranslationTable(UTL_TableWFType wfctype) const {
  if (_wfLib[wfctype] != NULL)
    return *_wfLib[wfctype];
  // default
  static DMD_WaveShapes nullShapes(wfctype);
  return nullShapes;
}

PatternGroupLookup & DMD_WFCManager::GetPatternGroupLookup(int cpgid) {
  // faster lookup
  if (cpgid >= _lookupTable.size()) {
    _lookupTable.resize(cpgid + 1, NULL);
    _lookupTable[cpgid] = new PatternGroupLookup(cpgid);
  }
  else if (_lookupTable[cpgid] == NULL) {
    _lookupTable[cpgid] = new PatternGroupLookup(cpgid);
  }
  // return
  return *_lookupTable[cpgid];
}

// tool interfaces
DMD_WFCompiler * DMD_WFCManager::GetActiveWFCompiler() {
  WFCManagerConcurrentCache * psc = perSectionCache();
  return getWFCompiler(psc->_activeWFCId);
}

// PatternExec Support Interface
void DMD_WFCManager::SyncToActiveSites() {
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    // this function shuts down pins' activities on disabled sites/resources
    // and turns on all active digital setup's sites/resources
    WFCManagerConcurrentCache * psc = perSectionCache();
    DMD_WFCompiler *activeWFC = getWFCompiler(psc->_activeWFCId);
    const PinML &ActivePins = (activeWFC) ? activeWFC->GetPins() : PinML();
    // Re-synce on new digital setup OR active sites have changed
    bool isSamePinlist(ActivePins == psc->_syncedPins);
    if ((!isSamePinlist || !(psc->_syncedSites == ActiveSites))) {
        if (ActivePins.Valid()) {
            // get instrument
            CSCInstrumentType *instrPtr = UTL_DMDGetInstrumentType(DMD_TYPE);
            // exits on invalid context
            if (instrPtr == NULL)
                return; // no need to continue;

            // get internal pins
            const utl_IPinML activeIPins = UTL_GetInternalPinML(ActivePins);
            bool hasNonActiveSites(false);

            {
                // forcing all sites
                UTL_DMDSites dmdSites(UTL_DMDGetInstrumentType(DMD_TYPE), true); // restore all sites on exit
                int nsites;
                const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
                for (int idx = 0; idx < nsites; ++idx) {
                    if (!UTL_SiteInfo::ValidActiveSite(sites[idx])) { // build non-active sites list
                        dmdSites.setSiteBit(idx); // DMD sites are consecutive. unison sites do not have to.
                        hasNonActiveSites = true;
                    }
                }
                // skip if active sites == loaded sites
                if (hasNonActiveSites) {
                    // enable non-active sites
                    dmdSites.apply(nsites);
                    csc::SignalID allSigId =  UTL_DMDGetSignalID(activeIPins, _hwTypes[0]);
                    if (allSigId != 0) {
                        // disable all tgs on all sites
                        try {
                            instrPtr->disableEdges(allSigId);
                        } UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
                    }
                }
            }

            psc->_syncedSites &= ActiveSites;
            bool hasSharedResources = (activeWFC && activeWFC->hasSharedResources());
            bool isFullyContained(psc->_syncedSites == ActiveSites);
            // skips on same digital setup and synced sites fully contains current sites
            if (!isSamePinlist || !isFullyContained || (hasSharedResources && hasNonActiveSites)) {
                // get signalId from dmd helper
                csc::SignalID sigId = UTL_DMDGetSignalID(activeIPins, _hwTypes[0]);
                if (sigId != 0) {
                    // re-enable tgs on active sites
                    try {
                        instrPtr->enableEdges(sigId);
                    } UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
                }
            }

            // keep track of sync'ed wfc id
            psc->_syncedPins = ActivePins;
            psc->_syncedSites = ActiveSites;
        }
    }
}

void DMD_WFCManager::eot() {
    // invalidate
    for (std::vector <WFCManagerConcurrentCache *>::iterator itr = _perSectionCache.begin(); itr != _perSectionCache.end(); itr++) {
        if (*itr) {
            (*itr)->init();
        }
    }
}

void DMD_WFCManager::StartOfCTestGroup() {
    // invalidate
    for (std::vector <WFCManagerConcurrentCache *>::iterator itr = _perSectionCache.begin(); itr != _perSectionCache.end(); itr++) {
        if (*itr) {
            (*itr)->init();
        }
    }
}

bool DMD_WFCManager::UsesScanCompression() {
    const DMD_WFCompiler *wfc = DMD_WFCManager::GetActiveWFCompiler();
    if (wfc != NULL)
        return wfc->UsesScanCompression();
    // out of context
    return (_has16MB == false);
}
