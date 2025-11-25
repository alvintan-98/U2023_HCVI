/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#include "VIS72CalData.h" // 1st include to assure can compile standalone.
#include "VIS72Instrument.h"
#include "VIS72Globals.h"
#include <iomanip>
#include <mutex>
#include "testerbus/resource/RsrcItemIter.h"

#include "PHX_VIS72.h"

using namespace LTXC; // All LTXC code is part of this namespace.
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace VIS72::VI;
using namespace VIS72::CAL;
using PHX_VIS72::VIS72CalData;


namespace {
    // Singleton pattern for thread safety and destruction safety:
    std::recursive_mutex &mtx() {
        static std::recursive_mutex *instance(new std::recursive_mutex);
        return *instance;
    }

    // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
    const double _CalDataRevision (0.3);

    // Cal table attribute embellishments.  These are required items to make the cal file readable.
    //  The system provides a Core::InstrCal::nullFormatAttr() if this is not wanted.
    const Core::CalData::Attribute &nullFmtAttr (Core::InstrCal::nullFormatAttr());
    const Core::CalData::Attribute aFmtPerPin   (Core::InstrCal::getFormatAttrName(), "per pin");
    const Core::CalData::Attribute aFmtPerVrange(Core::InstrCal::getFormatAttrName(), "per vrange");
    const Core::CalData::Attribute aFmtPerIrange(Core::InstrCal::getFormatAttrName(), "per irange");
    const Core::CalData::Attribute aFmtLowHigh(Core::InstrCal::getFormatAttrName(), "per low/high");
    const Core::CalData::Attribute aFmtPerCalSeg(Core::InstrCal::getFormatAttrName(), "per calseg");
    const Core::CalData::Attribute aFmtPerRes(Core::InstrCal::getFormatAttrName(), "per resistor");
    const Core::CalData::Attribute aFmtPerBrd(Core::InstrCal::getFormatAttrName(), "per board");

    const Cosmos::PooledString boardNames("board");
    // Resistor strings
    const Cosmos::PooledString calsegNames("seg0,seg1,seg2");
    // PVM strings
    const Cosmos::PooledString pvm_mvrangeNames("r6V,r20V");
    // DPS strings
    const Cosmos::PooledString dps_fvrangeNames("r20V");
    const Cosmos::PooledString dps_icrangeNames("low,high");
    const Cosmos::PooledString dps_mvrangeNames("r10V,r20V");
    const Cosmos::PooledString dps_irangeNames("r5uA,r25uA,r250uA,r2500uA,r25mA,r500mA,r1000mA");
    const Cosmos::PooledString dps_cpVrangeNames("V_low,V_high");
    const Cosmos::PooledString dps_cpIrangeNames("r5uA_low,r5uA_high,r25uA_low,r25uA_high,r250uA_low,r250uA_high,r2500uA_low,r2500uA_high,r25mA_low,r25mA_high,r500mA_low,r500mA_high,r1000mA_low,r1000mA_high");
    //PCL strings
    const Cosmos::PooledString pcl_irangeNames("r200mA,r500mA,r1000mA");
    const Cosmos::PooledString pcl_ovrangeNames("open_voltage");
    const Cosmos::PooledString pcl_vprangeNames("voltage_protect");

    const unsigned int AD5560_OFFSET_BASE = 0x8000;
    const unsigned int AD5560_MAX_VALUE = 0xFFFF;

    struct CALSTRUCT
    {
        int m_calcElement;
        unsigned int m_Addr;
        double m_default;
        double m_calcFactor;
        double m_minCoeff;
        double m_maxCoeff;
    };

    const CALSTRUCT CALDEF_DPS_FV[] =
    {
        //Gain/Offset      Register address                default                    calculation factor                  min                                 max
        {GAIN,             HAWK::AD5560_FIN_DAC_M,     DPS_FV_RANGE_GAIN_DFLT,    DPS_FV_RANGE_20_V_GAIN_REF,         DPS_FV_RANGE_20_V_GAIN_MIN,         DPS_FV_RANGE_20_V_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_FIN_DAC_C,     DPS_FV_RANGE_OFFSET_DFLT,  DPS_FV_RANGE_20_V_OFFSET_LSB,       DPS_FV_RANGE_20_V_OFFSET_MIN,       DPS_FV_RANGE_20_V_OFFSET_MAX}
    };
    const CALSTRUCT CALDEF_DPS_CL[] =
    {
        //Gain/Offset      Register address                default                    calculation factor                  min                                 max
        {GAIN,             HAWK::AD5560_CLL_DAC_M,     DPS_CL_RANGE_GAIN_DFLT,    DPS_CL_RANGE_LO_GAIN_REF,           DPS_CL_RANGE_LO_GAIN_MIN,           DPS_CL_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CLL_DAC_C,     DPS_CL_RANGE_OFFSET_DFLT,  DPS_CL_RANGE_LO_OFFSET_LSB,         DPS_CL_RANGE_LO_OFFSET_MIN,         DPS_CL_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CLH_DAC_M,     DPS_CL_RANGE_GAIN_DFLT,    DPS_CL_RANGE_HI_GAIN_REF,           DPS_CL_RANGE_HI_GAIN_MIN,           DPS_CL_RANGE_HI_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CLH_DAC_C,     DPS_CL_RANGE_OFFSET_DFLT,  DPS_CL_RANGE_HI_OFFSET_LSB,         DPS_CL_RANGE_HI_OFFSET_MIN,         DPS_CL_RANGE_HI_OFFSET_MAX},

    };
    const CALSTRUCT CALDEF_DPS_CPV[] =
    {
        //Gain/Offset      Register address                    default                    calculation factor                  min                                 max
        {GAIN,             HAWK::AD5560_CPL_DAC_M,         DPS_CP_RANGE_GAIN_DFLT_V,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPL_DAC_C,         DPS_CP_RANGE_OFFSET_DFLT_V,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPH_DAC_M,         DPS_CP_RANGE_GAIN_DFLT_V,    DPS_CP_RANGE_HI_GAIN_REF,           DPS_CP_RANGE_HI_GAIN_MIN,           DPS_CP_RANGE_HI_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPH_DAC_C,         DPS_CP_RANGE_OFFSET_DFLT_V,  DPS_CP_RANGE_HI_OFFSET_LSB,         DPS_CP_RANGE_HI_OFFSET_MIN,         DPS_CP_RANGE_HI_OFFSET_MAX}
    };
    const CALSTRUCT CALDEF_DPS_CPI[] =
    {
        //Gain/Offset      Register address                    default                    calculation factor                  min                                 max
        {GAIN,             HAWK::AD5560_CPL_DAC_M_5UA,     DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPL_DAC_C_5UA,     DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPH_DAC_M_5UA,     DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPH_DAC_C_5UA,     DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPL_DAC_M_25UA,    DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPL_DAC_C_25UA,    DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPH_DAC_M_25UA,    DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPH_DAC_C_25UA,    DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPL_DAC_M_250UA,   DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPL_DAC_C_250UA,   DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPH_DAC_M_250UA,   DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPH_DAC_C_250UA,   DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPL_DAC_M_2_5MA,   DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPL_DAC_C_2_5MA,   DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPH_DAC_M_2_5MA,   DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPH_DAC_C_2_5MA,   DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPL_DAC_M_25MA,    DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPL_DAC_C_25MA,    DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPH_DAC_M_25MA,    DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPH_DAC_C_25MA,    DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPL_DAC_M_EXT_R2,  DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPL_DAC_C_EXT_R2,  DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPH_DAC_M_EXT_R2,  DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPH_DAC_C_EXT_R2,  DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPL_DAC_M_EXT_R1,  DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPL_DAC_C_EXT_R1,  DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPH_DAC_M_EXT_R1,  DPS_CP_RANGE_GAIN_DFLT_I,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPH_DAC_C_EXT_R1,  DPS_CP_RANGE_OFFSET_DFLT_I,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPL_DAC_M,         DPS_CP_RANGE_GAIN_DFLT_V,    DPS_CP_RANGE_LO_GAIN_REF,           DPS_CP_RANGE_LO_GAIN_MIN,           DPS_CP_RANGE_LO_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPL_DAC_C,         DPS_CP_RANGE_OFFSET_DFLT_V,  DPS_CP_RANGE_LO_OFFSET_LSB,         DPS_CP_RANGE_LO_OFFSET_MIN,         DPS_CP_RANGE_LO_OFFSET_MAX},
        {GAIN,             HAWK::AD5560_CPH_DAC_M,         DPS_CP_RANGE_GAIN_DFLT_V,    DPS_CP_RANGE_HI_GAIN_REF,           DPS_CP_RANGE_HI_GAIN_MIN,           DPS_CP_RANGE_HI_GAIN_MAX},
        {OFFSET_AD5560,    HAWK::AD5560_CPH_DAC_C,         DPS_CP_RANGE_OFFSET_DFLT_V,  DPS_CP_RANGE_HI_OFFSET_LSB,         DPS_CP_RANGE_HI_OFFSET_MIN,         DPS_CP_RANGE_HI_OFFSET_MAX}
    };
    const CALSTRUCT CALDEF_PCL_SI[] =
    {
        //Gain/Offset      Register address                default                    calculation factor                  min                                 max
        {GAIN,             HAWK::PCL_Q2_GAIN,          PCL_SI_RANGE_GAIN_DFLT,    PCL_SI_RANGE_200_mA_GAIN_REF,       PCL_SI_RANGE_200_mA_GAIN_MIN,       PCL_SI_RANGE_200_mA_GAIN_MAX},
        {OFFSET,           HAWK::PCL_Q2_OFFSET,        PCL_SI_RANGE_OFFSET_DFLT,  PCL_SI_RANGE_200_mA_OFFSET_LSB,     PCL_SI_RANGE_200_mA_OFFSET_MIN,     PCL_SI_RANGE_200_mA_OFFSET_MAX},
        {GAIN,             HAWK::PCL_Q4_LO_GAIN,       PCL_SI_RANGE_GAIN_DFLT,    PCL_SI_RANGE_500_mA_GAIN_REF,       PCL_SI_RANGE_500_mA_GAIN_MIN,       PCL_SI_RANGE_500_mA_GAIN_MAX},
        {OFFSET,           HAWK::PCL_Q4_LO_OFFSET,     PCL_SI_RANGE_OFFSET_DFLT,  PCL_SI_RANGE_500_mA_OFFSET_LSB,     PCL_SI_RANGE_500_mA_OFFSET_MIN,     PCL_SI_RANGE_500_mA_OFFSET_MAX},
        {GAIN,             HAWK::PCL_Q4_HI_GAIN,       PCL_SI_RANGE_GAIN_DFLT,    PCL_SI_RANGE_1000_mA_GAIN_REF,      PCL_SI_RANGE_1000_mA_GAIN_MIN,      PCL_SI_RANGE_1000_mA_GAIN_MAX},
        {OFFSET,           HAWK::PCL_Q4_HI_OFFSET,     PCL_SI_RANGE_OFFSET_DFLT,  PCL_SI_RANGE_1000_mA_OFFSET_LSB,    PCL_SI_RANGE_1000_mA_OFFSET_MIN,    PCL_SI_RANGE_1000_mA_OFFSET_MAX}
    };
    const CALSTRUCT CALDEF_PCL_OV[] =
    {
        //Gain/Offset      Register address                default                    calculation factor                  min                                 max
        {GAIN,             HAWK::PCL_LEV_GAIN,          PCL_LEV_GAIN_DFLT,          PCL_LEV_GAIN_REF,       PCL_LEV_GAIN_MIN,       PCL_LEV_GAIN_MAX},
        {OFFSET,           HAWK::PCL_LEV_OFFSET,        PCL_LEV_OFFSET_DFLT,        PCL_LEV_OFFSET_LSB,     PCL_LEV_OFFSET_MIN,     PCL_LEV_OFFSET_MAX},
    };
    const CALSTRUCT CALDEF_PCL_VP[] =
    {
        //Gain/Offset      Register address                default                    calculation factor                  min                                 max
        {GAIN,             HAWK::PCL_VPROT_POS_GAIN,   PCL_VPROT_POS_GAIN_DFLT,   PCL_VPROT_POS_GAIN_REF,             PCL_VPROT_POS_GAIN_MIN,             PCL_VPROT_POS_GAIN_MAX},
        {OFFSET,           HAWK::PCL_VPROT_POS_OFFSET, PCL_VPROT_POS_OFFSET_DFLT, PCL_VPROT_POS_OFFSET_LSB,           PCL_VPROT_POS_OFFSET_MIN,           PCL_VPROT_POS_OFFSET_MAX}
    };

    const unsigned int NUM_ELEMENTS_DPS_FV = sizeof(CALDEF_DPS_FV) / sizeof(CALSTRUCT);
    const unsigned int NUM_ELEMENTS_DPS_CL = sizeof(CALDEF_DPS_CL) / sizeof(CALSTRUCT);
    const unsigned int NUM_ELEMENTS_DPS_CPV = sizeof(CALDEF_DPS_CPV) / sizeof(CALSTRUCT);
    const unsigned int NUM_ELEMENTS_DPS_CPI = sizeof(CALDEF_DPS_CPI) / sizeof(CALSTRUCT);
    const unsigned int NUM_ELEMENTS_PCL_SI = sizeof(CALDEF_PCL_SI) / sizeof(CALSTRUCT);
    const unsigned int NUM_ELEMENTS_PCL_OV = sizeof(CALDEF_PCL_OV) / sizeof(CALSTRUCT);
    const unsigned int NUM_ELEMENTS_PCL_VP = sizeof(CALDEF_PCL_VP) / sizeof(CALSTRUCT);

    const double DMM_USED_Defaultl[1] = {0.0};
    const double CALDEF_DPS_FV_CalCoeffDefaultl[Core::InstrCal::COEFF_GO_MAX]  = {DPS_FV_RANGE_GAIN_DFLT,   DPS_FV_RANGE_OFFSET_DFLT};
    const double CALDEF_DPS_CL_CalCoeffDefaultl[Core::InstrCal::COEFF_GO_MAX]  = {DPS_CL_RANGE_GAIN_DFLT,   DPS_CL_RANGE_OFFSET_DFLT};
    const double CALDEF_DPS_CPV_CalCoeffDefaultl[Core::InstrCal::COEFF_GO_MAX] = {DPS_CP_RANGE_GAIN_DFLT_V, DPS_CP_RANGE_OFFSET_DFLT_V};
    const double CALDEF_DPS_CPI_CalCoeffDefaultl[Core::InstrCal::COEFF_GO_MAX] = {DPS_CP_RANGE_GAIN_DFLT_I, DPS_CP_RANGE_OFFSET_DFLT_I};
    const double CALDEF_PCL_SI_CalCoeffDefaultl[Core::InstrCal::COEFF_GO_MAX]  = {PCL_SI_RANGE_GAIN_DFLT,   PCL_SI_RANGE_OFFSET_DFLT};
    const double CALDEF_PCL_OV_CalCoeffDefaultl[Core::InstrCal::COEFF_GO_MAX]  = {PCL_LEV_GAIN_DFLT,        PCL_LEV_OFFSET_DFLT};
    const double CALDEF_PCL_VP_CalCoeffDefaultl[Core::InstrCal::COEFF_GO_MAX]  = {PCL_VPROT_POS_GAIN_DFLT,  PCL_VPROT_POS_OFFSET_DFLT};

    const int COEFF_DPS_MV_SW = 2;
    const int COEFF_DPS_MI_SW = 7;
    const int COEFF_PVM_MV_SW = 2;
    const int COEFF_PCL_MI_SW = 2;
    const double CALDEF_DPS_MV_SW_CalCoeffDefaultl[COEFF_DPS_MV_SW] = {
        DPS_MV_RANGE_GAIN_DFLT,
        DPS_MV_RANGE_OFFSET_DFLT};
    const double CALDEF_DPS_MI_SW_CalCoeffDefaultl[COEFF_DPS_MI_SW] = {
        DPS_MI_RANGE_XC_DFLT,
        DPS_MI_RANGE_X0_DFLT,
        DPS_MI_RANGE_X1_DFLT,
        DPS_MI_RANGE_X2_DFLT,
        DPS_MI_RANGE_X3_DFLT,
        DPS_MI_RANGE_GAIN_DFLT,
        DPS_MI_RANGE_OFFSET_DFLT};
    const double CALDEF_PVM_MV_SW_CalCoeffDefaultl[COEFF_PVM_MV_SW] = {
        PVM_MV_RANGE_GAIN_DFLT,
        PVM_MV_RANGE_OFFSET_DFLT};
    const double CALDEF_PCL_MI_SW_CalCoeffDefaultl[COEFF_PCL_MI_SW] = {
        PCL_MI_RANGE_GAIN_DFLT,
        PCL_MI_RANGE_OFFSET_DFLT};

    const Cosmos::ConstArrayOfDouble DMM_USED_Default             (DMM_USED_Defaultl,1,false);
    const Cosmos::ConstArrayOfDouble RESISTOR_CalCoeffDefault     (VIS72::CAL::CAL_RESISTORS_Defaultl, VIS72::CAL::CAL_NUM_RANGES_RESISTORS, false);
    const Cosmos::ConstArrayOfDouble CALDEF_DPS_FV_CalCoeffDefault(CALDEF_DPS_FV_CalCoeffDefaultl, Core::InstrCal::COEFF_GO_MAX, false);
    const Cosmos::ConstArrayOfDouble CALDEF_DPS_CL_CalCoeffDefault(CALDEF_DPS_CL_CalCoeffDefaultl, Core::InstrCal::COEFF_GO_MAX, false);
    const Cosmos::ConstArrayOfDouble CALDEF_DPS_CPV_CalCoeffDefault(CALDEF_DPS_CPV_CalCoeffDefaultl, Core::InstrCal::COEFF_GO_MAX, false);
    const Cosmos::ConstArrayOfDouble CALDEF_DPS_CPI_CalCoeffDefault(CALDEF_DPS_CPI_CalCoeffDefaultl, Core::InstrCal::COEFF_GO_MAX, false);
    const Cosmos::ConstArrayOfDouble CALDEF_PCL_SI_CalCoeffDefault(CALDEF_PCL_SI_CalCoeffDefaultl, Core::InstrCal::COEFF_GO_MAX, false);
    const Cosmos::ConstArrayOfDouble CALDEF_PCL_OV_CalCoeffDefault(CALDEF_PCL_OV_CalCoeffDefaultl, Core::InstrCal::COEFF_GO_MAX, false);
    const Cosmos::ConstArrayOfDouble CALDEF_PCL_VP_CalCoeffDefault(CALDEF_PCL_VP_CalCoeffDefaultl, Core::InstrCal::COEFF_GO_MAX, false);

    const Cosmos::ConstArrayOfDouble CALDEF_DPS_MV_SW_CalCoeffDefault(CALDEF_DPS_MV_SW_CalCoeffDefaultl,COEFF_DPS_MV_SW,false);
    const Cosmos::ConstArrayOfDouble CALDEF_DPS_MI_SW_CalCoeffDefault(CALDEF_DPS_MI_SW_CalCoeffDefaultl,COEFF_DPS_MI_SW,false);
    const Cosmos::ConstArrayOfDouble CALDEF_PVM_MV_SW_CalCoeffDefault(CALDEF_PVM_MV_SW_CalCoeffDefaultl,COEFF_PVM_MV_SW,false);
    const Cosmos::ConstArrayOfDouble CALDEF_PCL_MI_SW_CalCoeffDefault(CALDEF_PCL_MI_SW_CalCoeffDefaultl,COEFF_PCL_MI_SW,false);

}

//--------------------------------------
//- Cal handler section:
namespace {
    //  A common method provides the calWriter using a register control structure
    class CoeffHwProgr : public Core::InstrCal::HwProgrammer
    {
        const CALSTRUCT *m_caldef;
        unsigned int m_dimRanges;
        unsigned int m_dimElements;
        unsigned int m_dimCorrValues;
    public:
        CoeffHwProgr(
                const char *name,
                const CALSTRUCT *caldef,
                unsigned int dimRanges,
                unsigned int dimElements) :
                    HwProgrammer(name),
                    m_caldef(caldef),
                    m_dimRanges(dimRanges),
                    m_dimElements(dimElements),
                    m_dimCorrValues(dimElements/dimRanges)
        {
        }
        ~CoeffHwProgr() {}


        unsigned int value2hex(const int calc, const double coeff, const double factor, const double min, const double max)
        {
            double value(coeff);        // working copy of the coeff
            bool negative;              // indicating we are dealing with a negative value
            double absval;              // absolute of value
            unsigned int hexval(0);     // hex value to be returned

            // check if the coeff value doesnt exceed the min of max allowed values
            if(min > value)     {   value = min;    }
            if(max < value)     {   value = max;    }

            negative = (0.0 > value);
            absval = (negative ? (-1.0 * value) : value);

            switch(calc)
            {
                case GAIN:
                {
                    // check for negative gains
                    // can only occur when the min/max values are listed incorrectly
                    if(negative)
                    {
                        COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalData::value2hex() error", "Internal error: Illegal gain value (negative)");
                    }

                    // default gain calculation
                    hexval = (static_cast<unsigned int>(static_cast<int>(((value * factor) + 0.5)))) & 0xFFFF;
                    //std::cout << "Gain: " << value << " [0x" << std::hex << hexval << std::dec << "]" << std::endl;
                    break;
                }
                case OFFSET:
                {
                    // check if we have a possible divide by zero on the offset
                    // can only occur when the min/max values are listed incorrectly
                    if((NEAR_NULL_ERROR_VALUE > factor) && (-NEAR_NULL_ERROR_VALUE < factor))
                    {
                        COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalData::value2hex() error", "Internal error: Illegal offset LSB value (divide by zero)");
                    }

                    // default signed offset calculation
                    hexval = (static_cast<unsigned int>(static_cast<int>(((absval / factor) + 0.5)))) & 0x7FFF;
                    //hexval = negative? (hexval |= 0x8000) : hexval;
                    if(negative)
                    {
                        hexval = 0x10000 - hexval;
                    }
                    //std::cout << "Offset: " << value << " [0x" << std::hex << hexval << std::dec << "]" << std::endl;
                    break;
                }
                case OFFSET_AD5560:
                {
                    // check if we have a possible divide by zero on the offset
                    if((NEAR_NULL_ERROR_VALUE > factor) && (-NEAR_NULL_ERROR_VALUE < factor))
                    {
                        COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalData::value2hex() error", "Internal error: Illegal offset LSB value (divide by zero)");
                    }

                    // AD5560 offset calculation. 2^15 = 0
                    hexval = (static_cast<unsigned int>(static_cast<int>(((absval / factor) + 0.5)))) & 0x7FFF;
                    hexval = negative? (0x8000 - hexval) : (0x8000 + hexval);
                    //std::cout << "AD5560 Offset: " << value << " [0x" << std::hex << hexval << std::dec << "]" << std::endl;
                    break;
                }
                default:
                    // if we get here something is wrong
                    COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalData::value2hex() error", "Internal error: Unknown option");
            }

            return hexval;
        }

        // write default cal values to the hardware
        void writeDefaultsToHw(Core::HWContext &hwc)
        {
            unsigned int elementIndex;

            Core::Register &reg(hwc.getRegister());
            for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) // PerPin coeff values.
            {
                // skip non existing and tmu resources
                const int pinid = itr.getInstrRelativeId();
                if((0 > pinid) || (MAX_CHANNELS_PER_BOARD_PMVI < pinid))
                {
                    COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalData::writeDefaultsToHw() error", "Internal error: Unknown or illegal channel number");
                }

                reg.setResource(*itr); // Point to our resource.

                elementIndex = 0;
                for(int idx(0); idx < m_dimRanges; ++idx)
                {
                    for(int jdx(0); jdx < m_dimCorrValues; ++jdx) // Sequence through each range.
                    {
                        unsigned int regValue;

                        regValue = value2hex(
                                        m_caldef[elementIndex].m_calcElement,
                                        m_caldef[elementIndex].m_default,
                                        m_caldef[elementIndex].m_calcFactor,
                                        m_caldef[elementIndex].m_minCoeff,
                                        m_caldef[elementIndex].m_maxCoeff);

                        // all gain and offset registers are 16 bits wide
                        regValue &= BITS_16;

                        // write the value to hardware
                        reg.write(m_caldef[elementIndex].m_Addr, regValue);

                        ++elementIndex;
                    }
                }
            }
        }

        // write actual cal values to the hardware
        void writeDataToHw(Core::HWContext &hwc, const Core::CalData::Element &element)
        {
            //std::cout << "writing caldata to hardware..." << std::endl;

            unsigned int elementIndex;

            if(element.numItems() != m_dimRanges)
            {
                COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalData::writeDataToHw() error",
                     ("Unexpected number of ranges found for element: " + element.name()));
            }

            Core::Register &reg(hwc.getRegister());
            for(Core::RsrcItemIter itr(hwc.getResource()); !itr.atEnd(); ++itr) // PerPin coeff values.
            {
                // skip non existing and tmu channels
                const int pinid = itr.getInstrRelativeId();
                if((0 > pinid) || (MAX_CHANNELS_PER_BOARD_PMVI < pinid))
                {
                    COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalData::writeDefaultsToHw() error", "Internal error: Unknown or illegal channel number");
                }

                reg.setResource(*itr); // Point to our resource.

                elementIndex = 0;
                for(int idx(0); idx < m_dimRanges; ++idx)
                {
                    const Cosmos::ConstArrayOfDouble values = (m_dimRanges ? element[idx] : element)[itr.getInstrRelativeId()].getDArray();

                    if(values.size() != m_dimCorrValues)
                    {
                        COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalData::writeDataToHw() error",
                             ("Unexpected number of values found for element: " + element.name() + ", Resource: " + itr.getRsrcId().getName()));
                    }

                    for(int jdx(0); jdx < m_dimCorrValues; ++jdx) // Sequence through each range.
                    {
                        if(m_dimElements <= elementIndex)
                        {
                            // out of bounds
                            COSMOS_THROW(Cosmos::RuntimeError, "VIS72CalData::writeDataToHw() error",
                                ("Unexpected number of elements found for element: " + element.name() + ", Resource: " + itr.getRsrcId().getName()));
                        }

                        double coeff(values[jdx]);
                        unsigned int regValue;

                        regValue = value2hex(
                                        m_caldef[elementIndex].m_calcElement,
                                        coeff,
                                        m_caldef[elementIndex].m_calcFactor,
                                        m_caldef[elementIndex].m_minCoeff,
                                        m_caldef[elementIndex].m_maxCoeff);

                        // all gain and offset registers are 16 bits wide
                        regValue &= BITS_16;

                        // write the value to hardware
                        reg.write(m_caldef[elementIndex].m_Addr, regValue|BITS_16<<16);

                        ++elementIndex;
                    }
                }
            }
        }
    };

    CoeffHwProgr dpsVfHwProgr("AD5560_FIN_DAC_{M,C}", CALDEF_DPS_FV, VIS72::CAL::CAL_NUM_RANGES_DPS_FV_RANGE, NUM_ELEMENTS_DPS_FV);
    CoeffHwProgr dpsClHwProgr("AD5560_CL{L,H}_DAC_{M,C}", CALDEF_DPS_CL, VIS72::CAL::CAL_NUM_RANGES_DPS_CL_RANGE, NUM_ELEMENTS_DPS_CL);
    CoeffHwProgr dpsCpVHwProgr("AD5560_CP{L,H}_DAC_{M,C}", CALDEF_DPS_CPV, VIS72::CAL::CAL_NUM_RANGES_DPS_CPV_RANGE, NUM_ELEMENTS_DPS_CPV);
    CoeffHwProgr dpsCpIHwProgr("AD5560_CP{L,H}_DAC_{M,C}_{IR}A", CALDEF_DPS_CPI, VIS72::CAL::CAL_NUM_RANGES_DPS_CPI_RANGE, NUM_ELEMENTS_DPS_CPI);
    CoeffHwProgr pclSiHwProgr("PCL_Q{2,4_LO,4_HI}_{GAIN,OFFSET}", CALDEF_PCL_SI, VIS72::CAL::CAL_NUM_RANGES_PCL_I_RANGE,  NUM_ELEMENTS_PCL_SI);
    CoeffHwProgr pclOvHwProgr("PCL_LEV_{GAIN,OFFSET}", CALDEF_PCL_OV, VIS72::CAL::CAL_NUM_RANGES_PCL_OV_RANGE, NUM_ELEMENTS_PCL_OV);
    CoeffHwProgr pclVpHwProgr("PCL_VPROT_POS_{GAIN,OFFSET}", CALDEF_PCL_VP, VIS72::CAL::CAL_NUM_RANGES_PCL_VP_RANGE, NUM_ELEMENTS_PCL_VP);

}

VIS72CalData::VIS72_CAL_BRD::VIS72_CAL_BRD(Core::InstrCal::Characterizer::List &parent):
    Core::InstrCal::Branch(parent, VIS72::VI::HARDWARE_TYPENAME_PMVIx),
        // DMM Used
        /* 0 */ dmm_used(branchList(), "DMM_Used",DMM_USED_Default,             aFmtPerPin,     MAX_CHANNELS_PER_BOARD_PMVI, nullFmtAttr,    1,     nullProgrammer(),   boardNames),
        // Resistors
        /* 1 */ resistors(branchList(), "Resistors",RESISTOR_CalCoeffDefault,   aFmtPerRes,     1,                            aFmtPerCalSeg,  3,     nullProgrammer(),   calsegNames)
{
}

VIS72CalData::VIS72_CAL_DPS::VIS72_CAL_DPS(Core::InstrCal::Characterizer::List &parent):
    Core::InstrCal::Branch(parent, VIS72::VI::HARDWARE_TYPENAME_PMVIx),
        // DPS
        /* 0 */ vForce  (branchList(), "DPS_FV", CALDEF_DPS_FV_CalCoeffDefault, aFmtPerPin,     MAX_CHANNELS_PER_BOARD_PMVI, aFmtPerVrange,  VIS72::CAL::CAL_NUM_RANGES_DPS_FV_RANGE,  dpsVfHwProgr,       dps_fvrangeNames),
        /* 1 */ iClamp  (branchList(), "DPS_CL", CALDEF_DPS_CL_CalCoeffDefault, aFmtPerPin,     MAX_CHANNELS_PER_BOARD_PMVI, aFmtLowHigh,    VIS72::CAL::CAL_NUM_RANGES_DPS_CL_RANGE,  dpsClHwProgr,       dps_icrangeNames),
        /* 2 */ vComp   (branchList(), "DPS_CPV", CALDEF_DPS_CPV_CalCoeffDefault, aFmtPerPin,   MAX_CHANNELS_PER_BOARD_PMVI, aFmtLowHigh,    VIS72::CAL::CAL_NUM_RANGES_DPS_CPV_RANGE, dpsCpVHwProgr,      dps_cpVrangeNames),
        /* 3 */ iComp   (branchList(), "DPS_CPI", CALDEF_DPS_CPI_CalCoeffDefault, aFmtPerPin,   MAX_CHANNELS_PER_BOARD_PMVI, aFmtLowHigh,    VIS72::CAL::CAL_NUM_RANGES_DPS_CPI_RANGE, dpsCpIHwProgr,      dps_cpIrangeNames),
        /* 4 */ vMeas   (branchList(), "DPS_MV_SW", CALDEF_DPS_MV_SW_CalCoeffDefault, aFmtPerPin,  MAX_CHANNELS_PER_BOARD_PMVI, aFmtPerVrange, VIS72::CAL::CAL_NUM_RANGES_DPS_MV_RANGE, nullProgrammer(),  dps_mvrangeNames),
        /* 5 */ iMeas   (branchList(), "DPS_MI_SW", CALDEF_DPS_MI_SW_CalCoeffDefault, aFmtPerPin,  MAX_CHANNELS_PER_BOARD_PMVI, aFmtPerIrange, VIS72::CAL::CAL_NUM_RANGES_DPS_MI_RANGE, nullProgrammer(),  dps_irangeNames)
{
}

VIS72CalData::VIS72_CAL_PCL::VIS72_CAL_PCL(Core::InstrCal::Characterizer::List &parent):
    Core::InstrCal::Branch(parent, VIS72::VI::HARDWARE_TYPENAME_PMVIx),
        // PCL
        /* 0 */ iForce  (branchList(), "PCL_SI", CALDEF_PCL_SI_CalCoeffDefault, aFmtPerPin,     MAX_CHANNELS_PER_BOARD_PMVI, aFmtPerIrange,  VIS72::CAL::CAL_NUM_RANGES_PCL_I_RANGE,   pclSiHwProgr,       pcl_irangeNames),
        /* 1 */ vOpen   (branchList(), "PCL_OV", CALDEF_PCL_OV_CalCoeffDefault, aFmtPerPin,     MAX_CHANNELS_PER_BOARD_PMVI, aFmtPerPin,     VIS72::CAL::CAL_NUM_RANGES_PCL_OV_RANGE,  pclOvHwProgr,       pcl_ovrangeNames),
        /* 2 */ vProtect(branchList(), "PCL_VP", CALDEF_PCL_VP_CalCoeffDefault, aFmtPerPin,     MAX_CHANNELS_PER_BOARD_PMVI, aFmtPerPin,     VIS72::CAL::CAL_NUM_RANGES_PCL_VP_RANGE,  pclVpHwProgr,       pcl_vprangeNames),
        /* 3 */ iMeas   (branchList(), "PCL_MI_SW", CALDEF_PCL_MI_SW_CalCoeffDefault, aFmtPerPin,  MAX_CHANNELS_PER_BOARD_PMVI, aFmtPerIrange, VIS72::CAL::CAL_NUM_RANGES_PCL_I_RANGE,  nullProgrammer(),  pcl_irangeNames)
{
}

VIS72CalData::VIS72_CAL_PVM::VIS72_CAL_PVM(Core::InstrCal::Characterizer::List &parent):
    Core::InstrCal::Branch(parent, VIS72::VI::HARDWARE_TYPENAME_PMVIx),
        // Measurements, SW cal
        /* 0 */ vMeas   (branchList(), "PVM_MV_SW", CALDEF_PVM_MV_SW_CalCoeffDefault, aFmtPerPin,  MAX_CHANNELS_PER_BOARD_PMVI, aFmtPerVrange, VIS72::CAL::CAL_NUM_RANGES_PVM_MV_RANGE, nullProgrammer(),  pvm_mvrangeNames)
        
{
}

//--------------------------------------
// Toplevel board:
VIS72CalData::VIS72CalData(const Core::InstrumentInfo &info):
    InstrCal(info),
    // High level structure
    /* 0 */ vis72_cal_brd(branchList()),
    /* 1 */ vis72_cal_dps(branchList()),
    /* 2 */ vis72_cal_pcl(branchList()),
    /* 3 */ vis72_cal_pvm(branchList())
{
    finalizeConstruction();
}

VIS72CalData::~VIS72CalData()
{
}

double VIS72CalData::getCalDataRevision() const
{
    return _CalDataRevision;
}

//------------------------------------------------------------------------------------------------
VIS72CalData &VIS72CalData::reference(const Core::InstrumentInfo &info, int calMode, bool force_reload)
{
    if (!dynamic_cast<PMVIxInstrument*>(&info.getInstr()))
    {
        COSMOS_THROW(
                Cosmos::RuntimeError,
                "VIS72CalData::reference() error",
                     ("Instrument is not a PMVI instrument: "+info.getName()));
    }

    std::lock_guard<std::recursive_mutex> lock(mtx());
    VIS72CalData *mycal(dynamic_cast<VIS72CalData*>(findCalTable(info.getSlotId())));
    bool changed(true);
    if (!mycal)
    {
        mycal = new VIS72CalData(info);
    }
    else
    {
        changed = (mycal->getCalMode() != calMode);
    }

    if (changed || force_reload) // <Re>load cal to enter selected calMode.
    {
        mycal->load(calMode); // Read and fill calData structure.
    }

    return *mycal;
}
//------------------------------------------------------------------------------------------------
