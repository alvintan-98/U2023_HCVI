#pragma once
/**************************************************************************
 * (c) Copyright 2020, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_DiagUtil.h
//
// Purpose: Utility functions for use by PD3x diags.
//
// History:
//          02/20/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "DCVDatalog.h"
#include "DcvTypedefs.h"
#include "ExprEnums.0"
#include "diagRegistryClass.hxx"
#include "StiUnits.h"
#include "stdarg.h"
#include "string"
#include "dev/PinSupport.h"         // for UTL::PinML
#include "cosmlib/array/ArrayDefinitions.h"
#include "testerbus/hwaccess/Register.h"
#include "testerbus/hwaccess/HwStatus.h"

#define PD3X_DIAG_UTIL_DEBUG

class utl_IPinML;          // forward
namespace LTXC {
    namespace Core {
        class HWContext;  // forward
        class Resource;
    }
}
namespace UTL {
    class PinML;        // forward
    class FloatM1D;     // forward
    class UnsignedS;
    class UnsignedS1D;
    class IntS;
    class FloatS;
    class FloatM;
}

namespace {
    const int FIRST_THCTL_SLOT(30);
    const int SECOND_THCTL_SLOT(62);

    const int PMU_MON_SHIFT_DEFAULT(0xF); //5V
    const int PMU_MON_SHIFT_0V(0x5);

    //TODO: update DCV documentation that mentions Vout input setting for clean up routine from Vpos=0x0 and Vneg=0x0 to Default below.
    const int PMU_SEL_VPOS_DEFAULT(0x1); //Dout MV Lp setting
    const int PMU_SEL_VNEG_DEFAULT(0x3); //DG   MV Lp setting

    const double PMU_DCV_MID_RANGE[3] = {0.0, 0.0, 12.5};
}

enum DcvMode {
    // Values correspond to integers used in the XML files, for task parameter
    // DcvMode.
    CHECKER               = 1,
    CALIBRATE             = 2,
    VERIFY                = 3,
};

enum {
    SUPPORT_INFO          = 0x1,
    AVG_DATA_SAMPLES      = 0x2,
    SWITCH_STATE_INFO     = 0x4,
    SIM_TRACE             = 0x8,
    RAIL_0_INFO           = 0x10,
    RAIL_1_INFO           = 0x20,
};

enum PD3xSwitchState{
    DISCONNECT            = 0,
    CONNECT               = 1,
};

enum PD3xCalRly{
    HF                    = 0x0001,
    LF                    = 0x0004,
    HS                    = 0x0010,
    LS                    = 0x0040,
    GUARD                 = 0x0100,
    CALBUS_ALL            = HF | LF | HS | LS | GUARD,
};

enum PD3xCalResistors{
    //Resistor Force/Sense
    R24P9F                = 0x00000001,
    R100F                 = 0x00000002,
    R499F                 = 0x00000004,
    R2K37F                = 0x00000008,
    R10K2F                = 0x00000010,
    R47K5F                = 0x00000020,
    R200KF                = 0x00000040,
    R953KF                = 0x00000080,
    R24P9S                = 0x00000100,
    R100S                 = 0x00000200,
    R499S                 = 0x00000400,
    R2K37S                = 0x00000800,
    R10K2S                = 0x00001000,
    R47K5S                = 0x00002000,
    R200KS                = 0x00004000,
    R953KS                = 0x00008000,
    AllResistorsForce     = R24P9F | R100F | R499F | R2K37F | R10K2F | R47K5F | R200KF | R953KF,
    AllResistorsSense     = R24P9S | R100S | R499S | R2K37S | R10K2S | R47K5S | R200KS | R953KS,
    AllResistors          = AllResistorsForce | AllResistorsSense,
    //Resistor Common Voltage
    R_2P5V                = 0x00010000,
    R_0V                  = 0x00020000,
    R_COM_LS              = 0x00040000,
};

enum PD3xCalSwitches{

    //st0
    GND_SENSE4            = 0x00000001,
    GND_SENSE3            = 0x00000002,
    GND_SENSE2            = 0x00000004,
    GND_SENSE1            = 0x00000008,
    GND_SENSE_ALL         = GND_SENSE1 | GND_SENSE2 | GND_SENSE3 | GND_SENSE4,

    CAL_SENSE4            = 0x00000010,
    CAL_SENSE3            = 0x00000020,
    CAL_SENSE2            = 0x00000040,
    CAL_SENSE1            = 0x00000080,
    CAL_SENSE_ALL         = CAL_SENSE1 | CAL_SENSE2 | CAL_SENSE3 | CAL_SENSE4,

    BD_CAL_MON_REF        = 0x00000100,
    BD_CAL_MON            = 0x00000200,
    CAL_HS_TIE            = 0x00000400,
    CDAC_TIE              = 0x00000800,
    GS4_TIE               = 0x00001000,
    GS3_TIE               = 0x00002000,
    GS2_TIE               = 0x00004000,
    GS1_TIE               = 0x00008000,
    GS_TIE_ALL            = GS1_TIE | GS2_TIE | GS3_TIE | GS4_TIE,

    //st2
    CDAC4_CF4             = 0x00010000,
    CDAC3_CF3             = 0x00020000,
    CDAC2_CF2             = 0x00040000,
    CDAC1_CF1             = 0x00080000,
    CDAC_CF_ALL           = CDAC1_CF1 | CDAC2_CF2 | CDAC3_CF3 | CDAC4_CF4,

    CDAC4_HS              = 0x00100000,
    CDAC3_HS              = 0x00200000,
    CDAC2_HS              = 0x00400000,
    CDAC1_HS              = 0x00800000,
    CDAC_HS_ALL           = CDAC1_HS | CDAC2_HS | CDAC3_HS | CDAC4_HS,

    K_F3                  = 0x01000000,
    K_F2                  = 0x02000000,
    K_F1                  = 0x04000000,
    K_F0                  = 0x08000000,
    K_F_ALL               = K_F0 | K_F1 | K_F2 | K_F3,

    //st3
    GND_LS                = 0x10000000,
    CDAC_HS               = 0x20000000,
    CDAC_HR               = 0x40000000,

    //this enum value allows to open all st0 to st3 switches (including those for listed in Cal Resistor and Unused) for convienience.
    CAL_SW_DISCONNECT_ALL = 0x80000000,
};

enum PD3xChannelSwitches{
    K_ADC                 = 0x00000001,
    K_PMU                 = 0x00000002,
};

enum PD3xAdcVcomRefSwitches{
    SW_GND_DGS            = 0x00000001,
    SW_HRNG               = 0x00000002,
};

enum PD3xPmuCmdOptions {

    PMU_WRITE                 = 0x1,
    PMU_READ                  = 0x0,
    PMU_PARALLEL              = 0x1,
    PMU_SEQUENTIAL            = 0x0,
    PMU_REGISTER              = 0x1,
    PMU_RAM                   = 0x0,
    PMU_CENTRAL               = 0x1,
    PMU_PERPIN                = 0x0,
};

enum PD3xPmuCmdRsrcAddr {

    PMU_CH_CONFIG_RA          = 0x0, //Reg = 1, Cent = 0,
    PMU_CH_RANGE_SEL_RA       = 0x1, //Reg = 1, Cent = 0,
    PMU_MON_SCALE_SHIFT_RA    = 0x3, //Reg = 1, Cent = 0,
    PMU_MON_SRC_SEL_RA        = 0x4, //Reg = 1, Cent = 0,
    PMU_EXT_FORCE_SENSE_RA    = 0x5, //Reg = 1, Cent = 0,
    PMU_COMP_CONFIG_RA        = 0x6, //Reg = 1, Cent = 0,

    PMU_VMID_RA               = 0x2, //Reg = 1, Cent = 1,
    PMU_DAC_LSB_CAL_RA        = 0x3, //Reg = 1, Cent = 1,
    PMU_DAC_LSB_CAL_EN_RA     = 0x4, //Reg = 1, Cent = 1,
    PMU_UPPER_DAC_BIT_CAL_RA  = 0x5, //Reg = 1, Cent = 1,
    PMU_MID_DAC_BIT_CAL_RA    = 0x6, //Reg = 1, Cent = 1,
};

enum PD3xPmuCmdDataBitFields {

    PMU_BP_CAP_SET            = 0x20,
    PMU_BP_CAP_WE             = 1 << 15,
    PMU_BP_CAP_OFFSET         = 14,
    PMU_SEL_DG_WE             = 1 << 13,
    PMU_SEL_DG_OFFSET         = 12,
    PMU_RT_CPU_WE             = 1 << 11,
    PMU_RT_CPU_OFFSET         = 9,
    PMU_RTD_CPUD_FV_WE        = 1 << 8,
    PMU_RTD_CPUD_FV_OFFSET    = 5,
    PMU_SEL_FB_WE             = 1 << 4,
    PMU_SEL_FB_OFFSET         = 2,
    PMU_LOAD_BP_WE            = 1 << 1,
    PMU_LOAD_BP_OFFSET        = 0,

    PMU_IEN_WE                = 1 << 8,
    PMU_IEN_OFFSET            = 7,
    PMU_IADJ_WE               = 1 << 6,
    PMU_IADJ_OFFSET           = 3,
    PMU_VRANGE_SEL_WE         = 1 << 2,
    PMU_VRANGE_SEL_OFFSET     = 0,

    PMU_MON_OE_WE             = 1 << 10,
    PMU_MON_OE_OFFSET         = 9,
    PMU_MON_SHIFT_WE          = 1 << 8,
    PMU_MON_SHIFT_OFFSET      = 4,
    PMU_MON_SCALE_WE          = 1 << 3,
    PMU_MON_SCALE_OFFSET      = 0,

    PMU_SEL_DIAG_WE_MT_EVANS  = 1 << 12,
    PMU_SEL_DIAG_WE           = 1 << 11,
    PMU_SEL_DIAG_OFFSET       = 9,
    PMU_SEL_VPOS_WE           = 1 << 8,
    PMU_SEL_VPOS_OFFSET       = 4,
    PMU_SEL_VNEG_WE           = 1 << 3,
    PMU_SEL_VNEG_OFFSET       = 0,

    PMU_CON_EF_ES_WE          = 1 << 2,
    PMU_CON_EF                = 0x2,
    PMU_CON_ES                = 0x1,
    PMU_CON_EF_ES_OFFSET      = 0,

    PMU_COMP_MON_OE_WE        = 1 << 4,
    PMU_COMP_MON_OE_OFFSET    = 3,
    PMU_SEL_COMP_WE           = 1 << 2,
    PMU_SEL_COMP_L            = 0x2,
    PMU_SEL_COMP_H            = 0x1,
    PMU_SEL_COMP_OFFSET       = 0,

    PMU_VMID_WE               = 1 << 4,
    PMU_VMID_OFFSET           = 0,

    PMU_DAC_LSB_CAL_N_WE      = 1 << 15,
    PMU_DAC_LSB_CAL_N_OFFSET  = 8,
    PMU_DAC_LSB_CAL_P_WE      = 1 << 7,
    PMU_DAC_LSB_CAL_P_OFFSET  = 0,

    PMU_DAC_LSB_CAL_EN_WE     = 1 << 4,
    PMU_DAC_LSB_CAL_EN_OFFSET = 0,

    PMU_DAC_CAL_D14_WE        = 1 << 12,
    PMU_DAC_CAL_D14_OFFSET    = 7,
    PMU_DAC_CAL_D15_WE        = 1 << 6,
    PMU_DAC_CAL_D15_OFFSET    = 0,

    PMU_DAC_CAL_D11_WE        = 1 << 11,
    PMU_DAC_CAL_D11_OFFSET    = 9,
    PMU_DAC_CAL_D12_WE        = 1 << 8,
    PMU_DAC_CAL_D12_OFFSET    = 5,
    PMU_DAC_CAL_D13_WE        = 1 << 4,
    PMU_DAC_CAL_D13_OFFSET    = 0,
};

enum PD3xComparators{
    VOH            = 0,
    VOL            = 1,
    COMP_MAX
};

class PinInfoStatusData{
    public:
        std::vector<double> meas1D;
        std::vector<double> expect1D;
        int slot;
        int chNum;
        bool isPass;
        PinInfoStatusData() : slot(-1), chNum(-1), isPass(true) {}
        PinInfoStatusData(const PinInfoStatusData &from);
        PinInfoStatusData & operator=(const PinInfoStatusData&);
};

class PD3xDcvUtil {
    public:

        //Check that correct fingerboard is installed on board.
        static bool checkFingerBoard(const utl_IPinML& iPins);

        //Open/Close the intrument's switches that connect it the backplane.
        static void connectCalBusToBackplane( utl_IPinML const & iPins, int calbusRly, PD3xSwitchState state);

        //Open/Close switches that connect the resistors to calbus and common voltage.
        static void connectResistorSwitch(utl_IPinML const & iPins, const int switchResistor, PD3xSwitchState state, int optional = 0);

        //Open/Close switches that connect a channel to PMU or ADC input/output to the rest of the board.
        static void connectChannelSwitch(utl_IPinML const & iPins, int chSwitch, PD3xSwitchState state);

        //Check for busy on the global status register.
        static bool checkBusyStatus(const utl_IPinML & iPins, const std::string &statItem, int timeout, const std::string &dbgMsg, int delay = 0);
        //static bool checkBusyStatus(utl_IPinML const & iPins, unsigned int statusFlag, int totalTimeout, int stepTimeOut, std::string dbgMsg);

#ifdef PD3X_DIAG_UTIL_DEBUG
        //Open/Close switches that change the ADC input reference (ADC IN-) for all channels in a segment.
        static void connectAdcVcomRefSwitch(utl_IPinML const & iPins, int segVcomSw, PD3xSwitchState state);
#endif
        //Set Cal Dac voltage level and range.
        static void setCalDacFV(const utl_IPinML& iPins, double valVoltage, bool isHVRange=false);

        //Open/Close PD3x cal switches except for resistors and unused switches. This also allows to open all switches 
        static void setCalSwitch(utl_IPinML const & iPins, const unsigned int calSw, PD3xSwitchState state);

        //Facilitates creating the hex code to control the PMU module on the SPI interface
        static int buildPmuCmd(int rw, int parallel, int regBit, int centBit, int dacFunc, int rsrcAddr);

        //Write a PMU command to the PMU SPI interface. (May need some optimazation on per channel writes)
        static void setPmuCmdWrite(const utl_IPinML& iPins, const int pmuSPICmd, const int pmuSPIData);

        //Open/Close EXT_FORCE and EXT_SENSE switches in PMU channel. (Any write will update the state of the two switches)
        static void setPmuExtSwitch(const utl_IPinML& iPins, int writeMode, const int swPmuExt);

        //Set the PMU MON output voltage source for positive and negative input of the differential amplifier.
        static void setPmuMonVoutSrc(const utl_IPinML& iPins, int writeMode, const int selectSrc, const int sdiag, const int vpos, const int vneg);

        //Set the PMU MON output voltage offset and scaling. It also Open/Closes the PMU channel MON-OE switch.
        static void setPmuMonVoutEnaShiftScale(const utl_IPinML& iPins, int writeMode, const int selOptions, const int mOutEna, const int mshift, const int mscale);

        //Set the PMU FV buffer feedback source. It also can Open/Close the load-BP switch.
        static void setPmuFBLoadBP(const utl_IPinML& iPins, int writeMode, const int selOptions, const int feedback, const int loadBP, const int selCapDgRtCpu = 0x0, const int selRtdCpudFv = 0x0);

        //Enable current load and set the current load adjustment and force voltage range.
        static void setPmuILenILAdjVrange(const utl_IPinML& iPins, int writeMode, const int selOptions, const int rILen, const int rILadj, const int rVrange);

        //Enable comperator output to Monitor Output. Set output mode of the comparator digital output: inverted or non-inverted.
        static void setPmuCompMonEnaSelInv(const utl_IPinML& iPins, int writeMode, const int selOptions, const int compMonOutEna, const int selComp);

        //Set the PMU vmid value code.
        static void setPmuVmid(const utl_IPinML& iPins, const int vmid);

        //Set the PMU Master DAC LSB Cal values in 2's complement by selecting the DAC (P/N) to be calibrated and passing cal values.
        static void setPmuDacLsbCal(const utl_IPinML& iPins, const int selDac, const int dacNLsbCalData, const int dacPLsbCalData);

        //Set the PMU Master DAC LSB Cal Enable to set the PMU DAC comperator-like output to the central diag monitor output for calibration.
        static void setPmuDacLsbCalEna(const utl_IPinML& iPins, const int dacLsbCalEnable);

        //Set the PMU Master DAC Bit Cal values in Signed Magnitude Representation by selecting the bit to be calibrated (one bit at atime) and passing a 2D map with raw cal values (in LSBs).
        //The options argument bit 0 set to 1 allows to ignore the 2D map values and will default the the DAC bit.
        static void setPmuDacBitCal(const utl_IPinML& iPins, const int selDacBit, std::map<int,std::map<int,int>> &dacBitCalData, int options = 0);
#ifdef PD3X_DIAG_UTIL_DEBUG
        //Reads the PMU register indicated by the pmuSPICmd and print the register value.
        static void readPmuReg(const utl_IPinML& iPins, int pmuSPICmd);
#endif
        //Get the MI common Mode gain calibration value.
        static void getMICMCal(const utl_IPinML& iPins, int vRange, int iRange, std::map<int,std::map<int,double>> &chMICMCalGain);

        static bool waitStatus(
                LTXC::Core::Register &reg,
                const std::string &statItem,
                LTXC::Core::HwStatus::Condition status,
                int timeout,
                int delay = 0); // additional delay if needed, default to 0us

        //Wrapper function to call VIDIAG function to start a MV measure with sync trigger.
        static void VI_StartMeasureSync(UTL::PinML &pins, bool modeAvg, double mvRangeVoltage, int measSamples, double measDelay, bool connect, int syncLine);

        //Do write to PMU FV for ranges not supported by Unison VI API. It requires information about the fv range (integer code), vmid value programmed, and mode. Additional options specify if calibration and LUT are used.
        static void setFVRegWithCal(const utl_IPinML& iPins, UTL::FloatM1D& miFvValM1D, const int selFvRange, const int vmid, const int mode, const bool useCalCoeff, bool useBestFitCode = true);

        //Restore the vmid values modified by diags based on values set by driver/config.
        static void restorePmuVmid(const utl_IPinML& iPins);

        //Extract array of double values from string
        static void getStr2DoubleVector(std::string strData, std::vector<double>& vectorData);
};


