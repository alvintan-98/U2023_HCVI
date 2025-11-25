/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver (General support functions compensation part)  *
* 2014-05-14 ADo                                                          *
\*************************************************************************/

#include "vis72_vi_support.h"


using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI;
using namespace VIS72::VI::AD5560;
using namespace VIS72::VI::PCL;
using namespace VIS72_VI;
using namespace UTL;

void VIS72_VI_SUPPORT::DetermineCompRegisterSettings (int forceMode, int numSlaves, int compType, double cLoad, COMP_REG_CONTENT_STRUCT& reg)
{
    reg.regAD5560_COMP_REG1 = AD5560_COMP_REG1_SAFEMODE | AD5560_COMP_REG1_SAFEMODE_WE;
    reg.regAD5560_COMP_REG2 = 0;
    reg.regAD5560_DPS_REG2 = (7 << AD5560_DPS_REG2_SR_OFFSET) | AD5560_DPS_REG2_SR_WE;
    
    if (cLoad <= 1e-9)
    {
        switch (forceMode)
        {
            case VIS72_VI_FV6: // 5uA
            case VIS72_VI_FV5: // 25 uA
            case VIS72_VI_FV4: // 250 uA
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (1 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (2 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case VIS72_VI_FV3: // 2.5 mA
            case VIS72_VI_FV2: // 25 mA
            case VIS72_VI_FV1: // 500 mA
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (1 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (0 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (1 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case VIS72_VI_FV0: // 1 A
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (1 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (1 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (0 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (1 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (1 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            default:
                break;
        }
    }
    else if (cLoad <= 50e-9)
    {
        switch (forceMode)
        {
            case VIS72_VI_FV6: // 5uA
            case VIS72_VI_FV5: // 25 uA
            case VIS72_VI_FV4: // 250 uA
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (2 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (3 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case VIS72_VI_FV3: // 2.5 mA
            case VIS72_VI_FV2: // 25 mA
            case VIS72_VI_FV1: // 500 mA
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (1 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (0 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (1 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case VIS72_VI_FV0: // 1 A
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (1 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (1 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (0 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (1 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (1 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            default:
                break;
        }
    }
    else if (cLoad <= 138e-9)
    {
        switch (forceMode)
        {
            case VIS72_VI_FV6: // 5uA
            case VIS72_VI_FV5: // 25 uA
            case VIS72_VI_FV4: // 250 uA
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (3 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (4 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case VIS72_VI_FV3: // 2.5 mA
            case VIS72_VI_FV2: // 25 mA
            case VIS72_VI_FV1: // 500 mA
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (2 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (2 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case VIS72_VI_FV0: // 1 A
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (1 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (2 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (1 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (2 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            default:
                break;
        }
    }
    else if (cLoad <= 630e-9)
    {
        switch (forceMode)
        {
            case VIS72_VI_FV6: // 5uA
            case VIS72_VI_FV5: // 25 uA
            case VIS72_VI_FV4: // 250 uA
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (3 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (4 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case VIS72_VI_FV3: // 2.5 mA
            case VIS72_VI_FV2: // 25 mA
            case VIS72_VI_FV1: // 500 mA
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (3 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (3 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case VIS72_VI_FV0: // 1 A
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (1 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (3 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (1 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (3 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            default:
                break;
        }
    }
    else if (cLoad <= 2.9e-6)
    {
        switch (forceMode)
        {
            case VIS72_VI_FV6: // 5uA
            case VIS72_VI_FV5: // 25 uA
            case VIS72_VI_FV4: // 250 uA
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (3 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (4 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case VIS72_VI_FV3: // 2.5 mA
            case VIS72_VI_FV2: // 25 mA
            case VIS72_VI_FV1: // 500 mA
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (4 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (4 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case VIS72_VI_FV0: // 1 A
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (1 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (4 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (0 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (1 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (4 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            default:
                break;
        }
    }
    else 
    {
        switch (forceMode)
        {
            case VIS72_VI_FV6: // 5uA
            case VIS72_VI_FV5: // 25 uA
            case VIS72_VI_FV4: // 250 uA
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (5 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (5 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case VIS72_VI_FV3: // 2.5 mA
            case VIS72_VI_FV2: // 25 mA
            case VIS72_VI_FV1: // 500 mA
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (5 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (2 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (5 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case VIS72_VI_FV0: // 1 A
            {
                switch (compType)
                {
                    case VI_COMP_MIN_RISE_TIME:
                    case VI_COMP_MIN_SETTLING_TIME:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (1 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (5 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (0 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    case VI_COMP_MIN_OVERSHOOT:
                    {
                        reg.regAD5560_COMP_REG2 = AD5560_COMP_REG2_MC |                AD5560_COMP_REG2_MC_WE |
                                                  (0 << AD5560_COMP_REG2_RZ_OFFSET) |  AD5560_COMP_REG2_RZ_WE |
                                                  (0 << AD5560_COMP_REG2_RP_OFFSET) |  AD5560_COMP_REG2_RP_WE |
                                                  (1 << AD5560_COMP_REG2_GM_OFFSET) |  AD5560_COMP_REG2_GM_WE |
                                                  (5 << AD5560_COMP_REG2_CF_OFFSET) |  AD5560_COMP_REG2_CF_WE |
                                                  (1 << AD5560_COMP_REG2_CC3_OFFSET) | AD5560_COMP_REG2_CC3_WE |
                                                  (1 << AD5560_COMP_REG2_CC2_OFFSET) | AD5560_COMP_REG2_CC2_WE |
                                                  (1 << AD5560_COMP_REG2_CC1_OFFSET) | AD5560_COMP_REG2_CC1_WE;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            default:
                break;
        }
    }
    if (numSlaves>0)
    {
        //In case of ganging
        if ((VIS72_VI_FV2 == forceMode) || (VIS72_VI_FV1 == forceMode))
        {
            //Only in 25mA and 500ma
            //Override Gm setting to 1
            reg.regAD5560_COMP_REG2 &= ~AD5560_COMP_REG2_GM;
            reg.regAD5560_COMP_REG2 |= 1 << AD5560_COMP_REG2_GM_OFFSET;
        }
    }
};


