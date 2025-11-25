/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
*  PMVI Support Library (General Driver and DCV functions)                *
*  2021-12-16 ADo                                                         *
\*************************************************************************/

#include <math.h>       /* fabs */

#include "vis72_vi_config.h"
#include "vis72_vi_support.h"
#include "vis72_vi_cal_support.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"
#include "config/phx_vis72/VIS72CalData.h"
#include "cosmlib/autolog/AutoLog.h"

using namespace VIS72::VI;
using namespace VIS72::VI::AD5560;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI;
using namespace VIS72::VI::AD5560;
using namespace VIS72::VI::PCL;
using namespace VIS72_VI;
using namespace UTL;
using namespace LTXC::PHX_VIS72;
using namespace LTXC;

UTL_PROPERTY_MANAGER *propMgr = NULL;
UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();

namespace
{
    std::map<int, const char*> hwtypes;
    std::map<int, VIS72_VI_ADMIN*> pVis72Admins;
    std::map<int, std::unique_ptr<PowerOverload>> powerOverloads;
}

const LTXC::Core::Resource & VIS72_VI_SUPPORT::GetAllResources()
{
    static bool buildResource = true;
    
    static LTXC::Core::Resource allResource;
    if (buildResource == true) {
	utl_HWAttr pmvixhw;
	std::map<int, const char*>::iterator itype(hwtypes.begin());
	int hwtype = itype->first;
        buildResource = false;
	pmvixhw += hwtype;
	allResource = pmvixhw.getTesterBusResource();
    }
    return (allResource);
}


unsigned int VIS72_VI_SUPPORT::ICLAMP2HEX(double IClamp, double rSense)
{
    return ((unsigned int)((((IClamp * DPS_ICLAMP_MULTIPLIER * rSense * MI_AMP_GAIN * BITS_16)/(AD5560_V_FSR)) + 0x8000) + 0.5));
}
unsigned int VIS72_VI_SUPPORT::FORCEV2HEX(double ForceV) 
{
    return ((unsigned int)((((ForceV + 2.5)/(22.5)) * 0xFFFF) + 0.5));
}
unsigned int VIS72_VI_SUPPORT::FORCEI2HEX(double ForceI)
{
    return ((unsigned int)(((fabs(ForceI) - 10e-3)/16e-6) + 0x280));
}
unsigned int VIS72_VI_SUPPORT::PCLLEV2HEX(double vlevel)
{
    // Fixed values for now. Calculation is incorrect and needs to be figured out when actually needed
    if(0.0 > vlevel) // Q4
    {
        return PCL_SET_LEVEL_FIXED_Q4;
    }
    else // Q2
    {
        return PCL_SET_LEVEL_FIXED_Q2;
    }
}

/* GCOV: Not able to test. Only used when wrong waveform type is used. Not able to 
 *       Create such waveform with VI language.
 */
// helper to convert from internal UTL_WAVEFORM_TYPE to user DSP_WAVEFORM_TYPE
DSPWaveformTypeS VIS72_VI_SUPPORT::UTL2DSPWaveformType(UTL_WAVEFORM_TYPE utlType) 
{
    DSP_WAVEFORM_TYPE dspType;
    switch (utlType) 
    {
        case UTL_WAVEFORM_TYPE_ARBITRARY:
            dspType = DSP_WAVEFORM_REAL; // complex type not supported in awgmw/digmw
            break;
        case UTL_WAVEFORM_TYPE_SINE:
            dspType = DSP_WAVEFORM_SINEWAVE;
            break;
        case UTL_WAVEFORM_TYPE_NULL_SINE:
            dspType = DSP_WAVEFORM_NULL_SINEWAVE;
            break;
        case UTL_WAVEFORM_TYPE_RAMP:
            dspType = DSP_WAVEFORM_RAMP;
            break;
        case UTL_WAVEFORM_TYPE_TRIANGLE:
            dspType = DSP_WAVEFORM_TRIANGLE;
            break;
        default:
            break; // should never be here
    }
    return DSPWaveformTypeS(dspType);
}

// helper to return true if there are any pins of a given hwtype in the filtered pins
bool VIS72_VI_SUPPORT::isAnyFilteredPin(utl_IPinML const &pins) 
{
    bool isAnyPin = false;
    for (utl_IPinMLIter pinItr(pins.Begin()); !isAnyPin && !pinItr.End(); ++pinItr)
    {
        isAnyPin = true;
    }
    return isAnyPin;
}

bool VIS72_VI_SUPPORT::DetermineChannelConfiguration (const double maxV, const double maxI,  CHANNEL_CONFIG_STRUCT& configStruct, bool modelInterface )
{
    bool result = false;
    configStruct.quadrant = Q_UNKNOWN;
    configStruct.output = OT_UNKNOWN;
    configStruct.gang = 0;
    
    if ((maxV > 0) && (maxI > 0))
    {
        if (maxV <= VIS72::VI::MAX_V_FV2)
        {
            if (maxV> VIS72::VI::MAX_V_FV1)
            {
                // FV2
                if (maxI <= (VIS72::VI::MAX_I_FV2 * 16))
                {
                    configStruct.quadrant = Q1;
                    configStruct.output = DPS_FORCE;
                    result = true;
                    if (maxI > (VIS72::VI::MAX_I_FV2 * 8))
                    {
                        configStruct.gang = 16;
                    }
                    else if (maxI > (VIS72::VI::MAX_I_FV2 * 4))
                    {
                        configStruct.gang = 8;
                    }
                    else if (maxI > (VIS72::VI::MAX_I_FV2 * 2))
                    {
                        configStruct.gang = 4;
                    }
                    else if (maxI > (VIS72::VI::MAX_I_FV2))
                    {
                        configStruct.gang = 2;
                    }
                    else
                    {
                        configStruct.gang = 1;
                    }
                }
                else
                {
                    /* In case this call is done from the model interface and
                     * the current range does not match than check against FVO
                     * current limits
                     */
                    if (modelInterface && (maxI <= (VIS72::VI::MAX_I_FV0 * 16)))
                    {
                        configStruct.quadrant = Q1;
                        configStruct.output = DPS_FORCE;
                        result = true;
                        if (maxI > (VIS72::VI::MAX_I_FV0 * 8))
                        {
                            configStruct.gang = 16;
                        }
                        else if (maxI > (VIS72::VI::MAX_I_FV0 * 4))
                        {
                            configStruct.gang = 8;
                        }
                        else if (maxI > (VIS72::VI::MAX_I_FV0 * 2))
                        {
                            configStruct.gang = 4;
                        }
                        else if (maxI > (VIS72::VI::MAX_I_FV0))
                        {
                            configStruct.gang = 2;
                        }
                        else
                        {
                            configStruct.gang = 1;
                        }
                    }
                }
            }
            else if (maxV> VIS72::VI::MAX_V_FV0)
            {
                // FV1
                if (maxI <= (VIS72::VI::MAX_I_FV1 * 16))
                {
                    configStruct.quadrant = Q1;
                    configStruct.output = DPS_EXTFORCE2;
                    result = true;
                    if (maxI > (VIS72::VI::MAX_I_FV1 * 8))
                    {
                        configStruct.gang = 16;
                    }
                    else if (maxI > (VIS72::VI::MAX_I_FV1 * 4))
                    {
                        configStruct.gang = 8;
                    }
                    else if (maxI > (VIS72::VI::MAX_I_FV1 * 2))
                    {
                        configStruct.gang = 4;
                    }
                    else if (maxI > (VIS72::VI::MAX_I_FV1))
                    {
                        configStruct.gang = 2;
                    }
                    else if (maxI > (VIS72::VI::MAX_I_FV2))
                    {
                        configStruct.gang = 1;
                    }
                    else
                    {
                        configStruct.output = DPS_FORCE;
                        configStruct.gang = 1;
                    }
                }
                else
                {
                    /* In case this call is done from the model interface and
                     * the current range does not match than check against FVO
                     * current limits
                     */
                    if (modelInterface && (maxI <= (VIS72::VI::MAX_I_FV0 * 16)))
                    {
                        configStruct.quadrant = Q1;
                        configStruct.output = DPS_EXTFORCE2;
                        result = true;
                        configStruct.gang = 16;
                    }
                    
                }
            }
            else
            {
                // FV0
                if (maxI <= (VIS72::VI::MAX_I_FV0 * 16))
                {
                    configStruct.quadrant = Q1;
                    configStruct.output = DPS_EXTFORCE1;
                    result = true;
                    if (maxI > (VIS72::VI::MAX_I_FV0 * 8))
                    {
                        configStruct.gang = 16;
                    }
                    else if (maxI > (VIS72::VI::MAX_I_FV0 * 4))
                    {
                        configStruct.gang = 8;
                    }
                    else if (maxI > (VIS72::VI::MAX_I_FV0 * 2))
                    {
                        configStruct.gang = 4;
                    }
                    else if (maxI > (VIS72::VI::MAX_I_FV0))
                    {
                        configStruct.gang = 2;
                    }
                    else if (maxI > (VIS72::VI::MAX_I_FV1))
                    {
                        configStruct.gang = 1;
                    }
                    else if (maxI > (VIS72::VI::MAX_I_FV2))
                    {
                        configStruct.output = DPS_EXTFORCE2;
                        configStruct.gang = 1;
                    }
                    else
                    {
                        configStruct.output = DPS_FORCE;
                        configStruct.gang = 1;
                    }
                }
            }
        }
    }
    else if ((maxV < 0) && (maxI > 0))
    {
        if (maxV >= VIS72::VI::MIN_V_FV)
        {
            if (maxI <= (VIS72::VI::MAX_I_FI * 4))
            {
                configStruct.quadrant = Q2;
                configStruct.output = PCL_Q2;
                result = true;
                if (maxI > (VIS72::VI::MAX_I_FI * 2))
                {
                    configStruct.gang = 4;
                }
                else if (maxI > (VIS72::VI::MAX_I_FI))
                {
                    configStruct.gang = 2;
                }
                else
                {
                    configStruct.gang = 1;
                }
            }
        }
    }
    else if ((maxV < 0) && (maxI < 0))
    {
        if (maxV >= VIS72::VI::MIN_V_FV)
        {
            // FV2
            if (maxI >= (VIS72::VI::MIN_I_FV * 16))
            {
                configStruct.quadrant = Q3;
                configStruct.output = DPS_EXTFORCE2;
                result = true;
                if (maxI < (VIS72::VI::MIN_I_FV * 8))
                {
                    configStruct.gang = 16;
                }
                else if (maxI < (VIS72::VI::MIN_I_FV * 4))
                {
                    configStruct.gang = 8;
                }
                else if (maxI < (VIS72::VI::MIN_I_FV * 2))
                {
                    configStruct.gang = 4;
                }
                else if (maxI < (VIS72::VI::MIN_I_FV))
                {
                    configStruct.gang = 2;
                }
                else
                {
                    configStruct.gang = 1;
                }
            }
        }
    }
    else if ((maxV > 0) && (maxI < 0))
    {
        if (maxV <= VIS72::VI::MAX_V_FI1)
        {
            if (maxV> VIS72::VI::MAX_V_FI0)
            {
                // FI1
                if (maxI >= (VIS72::VI::MIN_I_FI1 * 4))
                {
                    configStruct.quadrant = Q4;
                    configStruct.output = PCL_Q4LO;
                    result = true;
                    if (maxI < (VIS72::VI::MIN_I_FI1 * 2))
                    {
                        configStruct.gang = 4;
                    }
                    else if (maxI < (VIS72::VI::MIN_I_FI1))
                    {
                        configStruct.gang = 2;
                    }
                    else
                    {
                        configStruct.gang = 1;
                    }
                }
                else
                {
                    /* In case this call is done from the model interface and
                     * the current range does not match than check against FVO
                     * current limits
                     */
                    if (modelInterface)
                    {
                        if (maxI >= (VIS72::VI::MIN_I_FI0))
                        {
                            configStruct.quadrant = Q4;
                            configStruct.output = PCL_Q4LO;
                            result = true;
                            configStruct.gang = 1;
                        }
                        else if (maxI >= (VIS72::VI::MIN_I_FI0 * 2))
                        {
                            configStruct.quadrant = Q4;
                            configStruct.output = PCL_Q4LO;
                            result = true;
                            configStruct.gang = 2;
                        }
                        else if (maxI >= (VIS72::VI::MIN_I_FI0 * 4))
                        {
                            configStruct.quadrant = Q4;
                            configStruct.output = PCL_Q4LO;
                            result = true;
                            configStruct.gang = 4;
                        }
                    }
                }
            }
            else
            {
                // FI0
                if (maxI >= (VIS72::VI::MIN_I_FI0 * 4))
                {
                    configStruct.quadrant = Q4;
                    configStruct.output = PCL_Q4HI;
                    result = true;
                    if (maxI < (VIS72::VI::MIN_I_FI0 * 2))
                    {
                        configStruct.gang = 4;
                    }
                    else if (maxI < (VIS72::VI::MIN_I_FI0))
                    {
                        configStruct.gang = 2;
                    }
                    else if (maxI < (VIS72::VI::MIN_I_FI1))
                    {
                        configStruct.gang = 1;
                    }
                    else
                    {
                        configStruct.output = PCL_Q4LO;
                        configStruct.gang = 1;
                    }
                }
            }
        }
    }
    return result;
}


void VIS72_VI_SUPPORT::DeterminePropertyAndRegisterSettings (VIS72_VI::VIS72_VI_FORCE_MODE forceMode, unsigned int numSlaves, PROP_REG_CONTENT_STRUCT& propReg)
{
    if (forceMode < VIS72_VI_FI0)
        {
        propReg.propIForceRange = (VIS72::VI::MAX_I_FI * GetPclGangMultiplier(numSlaves+1));
        propReg.propIForce = (VIS72::VI::MIN_I_FI2 * GetPclGangMultiplier(numSlaves+1));
        propReg.regPCL_SET_CURRENT = FORCEI2HEX(VIS72::VI::MIN_I_FI2);
        propReg.regAD5560_SYS_CTRL = AD5560_SYS_CTRL_PD | AD5560_SYS_CTRL_PD_WE | AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_FINGND_WE | AD5560_SYS_CTRL_GAIN_2 | AD5560_SYS_CTRL_GAIN_WE;
        propReg.regAD5560_DPS_REG1_master = AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_CLEN_WE | 
                                     AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_I_SENSE | AD5560_DPS_REG1_ME_WE;
        propReg.regAD5560_DPS_REG2 = AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GUARD_WE;
        propReg.propVForce = 0.0;
        propReg.regAD5560_FIN_DAC_X1 = FORCEV2HEX(propReg.propVForce);
        if (forceMode == VIS72_VI_FV0)
        {
            // FV0
            propReg.propIClampMin = (VIS72::VI::MIN_I_FV * (numSlaves+1));
            propReg.propIClampMax = VIS72::VI::MAX_I_FV0 * (numSlaves+1);
            propReg.propVForceRange = VIS72::VI::MAX_V_FV0;
            propReg.propMeasureIRange = VIS72::VI::MAX_I_FV0 * (numSlaves+1);
            propReg.propMeasureVRangeADC = VIS72::VI::MAX_V_MV0;
            propReg.propMeasureVRangePVM = VIS72::VI::MAX_V_PVMMV0;
            propReg.propForceType = VI_FORCE_V;
            propReg.regAD5560_DPS_REG1_master |=  AD5560_DPS_REG1_I_1A | AD5560_DPS_REG1_I_WE;
            propReg.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_1A>>11]);
            propReg.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV0, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_1A>>11]);
        } 
        else if (forceMode == VIS72_VI_FV1)
        {
            propReg.propIClampMin = (VIS72::VI::MIN_I_FV * (numSlaves+1));
            propReg.propIClampMax = VIS72::VI::MAX_I_FV1 * (numSlaves+1);
            propReg.propVForceRange = VIS72::VI::MAX_V_FV1;
            propReg.propMeasureIRange = VIS72::VI::MAX_I_FV1 * (numSlaves+1);
            propReg.propMeasureVRangeADC = VIS72::VI::MAX_V_MV0;
            propReg.propMeasureVRangePVM = VIS72::VI::MAX_V_PVMMV0;
            propReg.propForceType = VI_FORCE_V;
            propReg.regAD5560_DPS_REG1_master |=  AD5560_DPS_REG1_I_500MA | AD5560_DPS_REG1_I_WE;
            propReg.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_500MA>>11]);
            propReg.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV1, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_500MA>>11]);
        } 
        else if (forceMode == VIS72_VI_FV2)
        {
            // FV2
            propReg.propIClampMin = (VIS72::VI::MIN_I_FV2 * (numSlaves+1));
            propReg.propIClampMax = VIS72::VI::MAX_I_FV2 * (numSlaves+1);
            propReg.propVForceRange = VIS72::VI::MAX_V_FV2;
            propReg.propMeasureIRange = VIS72::VI::MAX_I_FV2 * (numSlaves+1);
            propReg.propMeasureVRangeADC = VIS72::VI::MAX_V_MV1;
            propReg.propMeasureVRangePVM = VIS72::VI::MAX_V_PVMMV1;
            propReg.propForceType = VI_FORCE_V;
            propReg.regAD5560_DPS_REG1_master |=  AD5560_DPS_REG1_I_25MA | AD5560_DPS_REG1_I_WE;
            propReg.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV2, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
            propReg.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV2, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
        }
        propReg.regPCL_CONNECT = PCL_CONNECT_PCL_MODE_DISABLE | PCL_CONNECT_PCL_MODE_WE;
    } 
    else if (forceMode == VIS72_VI_FI2)
    {
        propReg.propIClampMin = VIS72::VI::MIN_I_FV * GetPclGangMultiplier(numSlaves+1);
        propReg.propIClampMax = VIS72::VI::MAX_I_FV * GetPclGangMultiplier(numSlaves+1);
        propReg.propVForceRange = VIS72::VI::MAX_V_FV0;
        propReg.propIForceRange = VIS72::VI::MAX_I_FI * GetPclGangMultiplier(numSlaves+1);
        propReg.propIForce = VIS72::VI::MIN_I_FI2 * GetPclGangMultiplier(numSlaves+1);
        propReg.regPCL_SET_CURRENT = FORCEI2HEX(VIS72::VI::MIN_I_FI2);
        propReg.propMeasureIRange = VIS72::VI::MAX_I_FI * GetPclGangMultiplier(numSlaves+1);
        propReg.propMeasureVRangeADC = VIS72::VI::MAX_V_MV0;
        propReg.propMeasureVRangePVM = VIS72::VI::MAX_V_PVMMV0;
        propReg.propForceType = VI_FORCE_I;
        propReg.regAD5560_SYS_CTRL = AD5560_SYS_CTRL_PD | AD5560_SYS_CTRL_PD_WE | AD5560_SYS_CTRL_GAIN_WE| AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_FINGND_WE;
        propReg.regAD5560_DPS_REG2 = AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GUARD_WE;
        propReg.propVForce = 0.0;
        propReg.regAD5560_FIN_DAC_X1 = FORCEV2HEX(propReg.propVForce);
        propReg.regAD5560_DPS_REG1_master   =  AD5560_DPS_REG1_I_25MA | AD5560_DPS_REG1_I_WE | 
                                        AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_CLEN_WE | 
                                        AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE | AD5560_DPS_REG1_ME_WE;
        propReg.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV2, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
        propReg.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV2, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
        propReg.regPCL_CONNECT = PCL_CONNECT_PCL_MODE_Q2_ENABLE | PCL_CONNECT_PCL_MODE_WE;
        // PCL gang4 will be noted as numSlaves = 15 to enable switching between FI and FV
    }
    else if ((forceMode == VIS72_VI_FI0) || (forceMode == VIS72_VI_FI1))
    {
        propReg.propVForceRange = VIS72::VI::MAX_V_FV0;
        // PCL gang4 will be noted as numSlaves = 15 to enable switching between FI and FV
        propReg.propForceType = VI_FORCE_I;
        propReg.propIClampMin = VIS72::VI::MIN_I_FV * GetPclGangMultiplier(numSlaves+1);
        propReg.propIClampMax = VIS72::VI::MAX_I_FV * GetPclGangMultiplier(numSlaves+1);
        propReg.propMeasureVRangeADC = VIS72::VI::MAX_V_MV0;
        propReg.regAD5560_SYS_CTRL = AD5560_SYS_CTRL_PD | AD5560_SYS_CTRL_PD_WE | AD5560_SYS_CTRL_GAIN_WE| AD5560_SYS_CTRL_FINGND | AD5560_SYS_CTRL_FINGND_WE;
        propReg.regAD5560_DPS_REG2 = AD5560_DPS_REG2_GUARD | AD5560_DPS_REG2_GUARD_WE;
        propReg.propVForce = 0.0;
        propReg.regAD5560_FIN_DAC_X1 = FORCEV2HEX(propReg.propVForce);
        propReg.regAD5560_DPS_REG1_master   =  AD5560_DPS_REG1_I_25MA | AD5560_DPS_REG1_I_WE | 
                                        AD5560_DPS_REG1_CLEN | AD5560_DPS_REG1_CLEN_WE | 
                                        AD5560_DPS_REG1_ME_ENABLE | AD5560_DPS_REG1_ME_V_SENSE | AD5560_DPS_REG1_ME_WE;
        propReg.regAD5560_CLL_DAC_X1 = ICLAMP2HEX(VIS72::VI::MIN_I_FV2, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
        propReg.regAD5560_CLH_DAC_X1 = ICLAMP2HEX(VIS72::VI::MAX_I_FV2, VIS72::VI::RSENSE[AD5560_DPS_REG1_I_25MA>>11]);
        if (forceMode == VIS72_VI_FI0)
        {
            // FI0
            propReg.propIForceRange = VIS72::VI::MIN_I_FI0 * GetPclGangMultiplier(numSlaves+1);
            propReg.propIForce = VIS72::VI::MAX_I_FI0 * GetPclGangMultiplier(numSlaves+1);
            propReg.regPCL_SET_CURRENT = FORCEI2HEX(-VIS72::VI::MAX_I_FI0);
            propReg.propMeasureVRangePVM = VIS72::VI::MAX_V_PVMMV0;
            propReg.propMeasureIRange = VIS72::VI::MIN_I_PCLMI0 * GetPclGangMultiplier(numSlaves+1);
            propReg.regPCL_CONNECT = PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE | PCL_CONNECT_PCL_MODE_WE;
        }
        else
        {
            // FI1
            propReg.propIForceRange = VIS72::VI::MIN_I_FI1 * GetPclGangMultiplier(numSlaves+1);
            propReg.propIForce = VIS72::VI::MAX_I_FI1 * GetPclGangMultiplier(numSlaves+1);
            propReg.regPCL_SET_CURRENT = FORCEI2HEX(-VIS72::VI::MAX_I_FI1);
            propReg.propMeasureVRangePVM = VIS72::VI::MAX_V_PVMMV1;
            propReg.propMeasureIRange = VIS72::VI::MIN_I_PCLMI1 * GetPclGangMultiplier(numSlaves+1);
            propReg.regPCL_CONNECT = PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE | PCL_CONNECT_PCL_MODE_WE;
        }
    }
    propReg.regAD5560_DPS_REG1_slave = propReg.regAD5560_DPS_REG1_master & (~AD5560_DPS_REG1_CLEN);
}

void VIS72_VI_SUPPORT::DetermineMainProperties (CHANNEL_CONFIG_STRUCT& channelConfig, PROP_STRUCT& propReg)
{
    if ((channelConfig.quadrant == Q1) || 
        (channelConfig.quadrant == Q3))
        {
        propReg.propNumSlaves = channelConfig.gang -1;
        if (channelConfig.output == DPS_EXTFORCE1)
        {
            // FV0
            propReg.propConfigV = VIS72::VI::MAX_V_FV0;
            propReg.propConfigI = VIS72::VI::MAX_I_FV0 * channelConfig.gang;
            propReg.propForceMode = VIS72_VI::VIS72_VI_FV0;
        } 
        else if (channelConfig.output == DPS_EXTFORCE2)
        {
            // FV1
            if (channelConfig.quadrant == Q1)
            {
                //Q1
                propReg.propConfigV = VIS72::VI::MAX_V_FV1;
                propReg.propConfigI = VIS72::VI::MAX_I_FV1 * channelConfig.gang;
            }
            else
            {
                //Q3
                propReg.propConfigV = VIS72::VI::MIN_V_FV;
                propReg.propConfigI = VIS72::VI::MIN_I_FV * channelConfig.gang;
            }
            propReg.propForceMode = VIS72_VI::VIS72_VI_FV1;
        } 
        else if (channelConfig.output == DPS_FORCE)
        {
            // FV2
            propReg.propConfigV = VIS72::VI::MAX_V_FV2;
            propReg.propConfigI = VIS72::VI::MAX_I_FV2 * channelConfig.gang;
            propReg.propForceMode = VIS72_VI::VIS72_VI_FV2;
        }
    } 
    else if (channelConfig.quadrant == Q2)
    {
        propReg.propConfigV = VIS72::VI::MIN_V_FI;
        propReg.propConfigI = VIS72::VI::MAX_I_FI * channelConfig.gang;
        propReg.propForceMode = VIS72_VI::VIS72_VI_FI2;
        // PCL gang4 will be noted as numSlaves = 15 to enable switching between FI and FV
        propReg.propNumSlaves = (channelConfig.gang==4) ? 15 : (channelConfig.gang -1);
    }
    else if (channelConfig.quadrant == Q4)
    {
        // PCL gang4 will be noted as numSlaves = 15 to enable switching between FI and FV
        propReg.propNumSlaves = (channelConfig.gang==4) ? 15 : (channelConfig.gang -1);
        if (channelConfig.output == PCL_Q4HI)
        {
            // FI0
            propReg.propConfigV = VIS72::VI::MAX_V_FI0;
            propReg.propConfigI = VIS72::VI::MIN_I_FI0 * channelConfig.gang;
            propReg.propForceMode = VIS72_VI::VIS72_VI_FI0;
        }
        else
        {
            // FI1
            propReg.propConfigV = VIS72::VI::MAX_V_FI1;
            propReg.propConfigI = VIS72::VI::MIN_I_FI1 * channelConfig.gang;
            propReg.propForceMode = VIS72_VI::VIS72_VI_FI1;
        }
    }
}

int VIS72_VI_SUPPORT::GetInstanceFromRsrcIter(const LTXC::Core::RsrcItemIter rsrciter)
{
    utl_PinSRec pin_srec = utl_PinSRec::Lookup(rsrciter.getFirstResourceItem());
    if(pin_srec != utl_PinSRec::NullPinSRec())
    {
        return pin_srec.GetInstance();
    }
    else
    {
        std::stringstream s;
        const utl_HWAttr hwAttr(pin_srec.GetHardwareType());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Unknown resource, lookup failed";
        UTL_ReportError(
            UTL_ERR_INVALID_PARAMETER,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            UTL_VOID,
            __FILE__,
            __LINE__);        
    }
    return -1;
}

/* GCOV: not able to test in EUT while be used in case poweroverload occurred
 * during playback recorded sequencer.
 */
int VIS72_VI_SUPPORT::GetPgIdFromRsrcIter(const LTXC::Core::RsrcItemIter rsrciter)
{
    utl_PinSRec pin_srec = utl_PinSRec::Lookup(rsrciter.getFirstResourceItem());
    if(pin_srec != utl_PinSRec::NullPinSRec())
    {
        return pin_srec.GetPgid();
    }
    else
    {
        std::stringstream s;
        const utl_HWAttr hwAttr(pin_srec.GetHardwareType());
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(hwAttr) << ": Unknown resource, lookup failed";
        UTL_ReportError(
            UTL_ERR_INVALID_PARAMETER,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            UTL_VOID,
            __FILE__,
            __LINE__);        
    }
    return -1;
}

/* Convert the gangMultiplier(DPS) to the PCL variant
 */
unsigned int VIS72_VI_SUPPORT::GetPclGangMultiplier(unsigned int gangMultiplier)
{
    if (gangMultiplier<=2) 
    {
        return gangMultiplier;
    } 
    else if (gangMultiplier<16) 
    {
        return 2;
    } 
    else if (gangMultiplier==16)
    {
        return 4;
    } 
    return 0;
}

bool VIS72_VI_SUPPORT::PromoteForceRange(
    const VI_FORCE_TYPE forceType,
    double & range,
    double & actualRangeMax,
    double & actualRangeMin,
    const unsigned int gangMultiplier)
{
    if (forceType == VI_FORCE_I)
    {
        // FI range depends also on gangMultiplier
        unsigned int gangMultiplierPCL = GetPclGangMultiplier(gangMultiplier);
        // if the range is < VIS72::VI::MIN_I_FI*gangMultiplierPCL or range > VIS72::VI::MAX_I_FI*gangMultiplierPCL, the error is displayed by the property manager (this method is never called)
        if (range < (VIS72::VI::MIN_I_FI1 * gangMultiplierPCL))
        {
            // Q4 Hi current
            actualRangeMax = VIS72::VI::MAX_I_FI0 * gangMultiplierPCL;
            actualRangeMin = VIS72::VI::MIN_I_FI0 * gangMultiplierPCL;
        }
        else if (range <= (VIS72::VI::MAX_I_FI1 * gangMultiplierPCL))
        {
            // Q4 Low current

            actualRangeMax = VIS72::VI::MAX_I_FI1 * gangMultiplierPCL;
            actualRangeMin = VIS72::VI::MIN_I_FI1 * gangMultiplierPCL;
        }
        else if (range >= (VIS72::VI::MIN_I_FI2 * gangMultiplierPCL))
        {
             // Q2 
            actualRangeMax = VIS72::VI::MAX_I_FI2 * gangMultiplierPCL;
            actualRangeMin = VIS72::VI::MIN_I_FI2 * gangMultiplierPCL;
        }
        else
        {
              std::stringstream msg;
              msg << "A range (with gang multiplier "
                  << gangMultiplierPCL 
                  << ") between "
                  << (MAX_I_FI1*gangMultiplierPCL)
                  << " and "
                  << (MIN_I_FI2*gangMultiplierPCL)
                  << " is not supported. Range";

              UTL::PinML pinML = *propMgr->GetCurrentPins();
              utl_IPinML pins(UTL_GetInternalPinML(pinML));
              std::stringstream s;
              s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": This force current range is invalid.";
              UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                s.str().c_str(),
                pinML,
                NO_SITES, msg.str().c_str(), FloatS(range),
                __FILE__,
                __LINE__);
            return false;
        }
    }
    else
    {
        // if range is < VIS72::VI::MIN_V_FV or range > VIS72::VI::MAX_V_FV2, the error is displayed by the property manager (this method is never called)
        if (range <= VIS72::VI::MAX_V_FV0)
        {
            actualRangeMax = VIS72::VI::MAX_V_FV0;
            actualRangeMin = VIS72::VI::MIN_V_FV;
        }
        else if (range <= VIS72::VI::MAX_V_FV1)
        {
            actualRangeMax = VIS72::VI::MAX_V_FV1;
            actualRangeMin = VIS72::VI::MIN_V_FV;
        }
        else
        {
            actualRangeMax = VIS72::VI::MAX_V_FV2;
            actualRangeMin = VIS72::VI::MIN_V_FV;
        }
    }
    return true;
}

bool VIS72_VI_SUPPORT::PromoteMeasureVoltageRange(
    const bool highaccuracy,
    const double range,
    double & actualRange)
{
    if(highaccuracy)
    {
        if((VIS72::VI::MIN_V_PVMMV <= range) && (VIS72::VI::MAX_V_PVMMV0 >= range))
        {
            actualRange = VIS72::VI::MAX_V_PVMMV0;
        }
        else if((VIS72::VI::MIN_V_PVMMV <= range) && (VIS72::VI::MAX_V_PVMMV1 >= range))
        {
            actualRange = VIS72::VI::MAX_V_PVMMV1;
        }
        else
        {
            return false;
        }
    }
    else
    {
        if((VIS72::VI::MIN_V_MV <= range) && (VIS72::VI::MAX_V_MV0 >= range))
        {
            actualRange = VIS72::VI::MAX_V_MV0;
        }
        else if((VIS72::VI::MIN_V_MV <= range) && (VIS72::VI::MAX_V_MV1 >= range))
        {
            actualRange = VIS72::VI::MAX_V_MV1;
        }
        else
        {
            return false;
        }
    }
    return true;
}

bool VIS72_VI_SUPPORT::PromoteMeasureCurrentRange(
    const VI_FORCE_TYPE forceType,
    const double range,
    double & actualRange,
    const unsigned int gangMultiplier)
{
    double act_irange;
    if (VI_FORCE_I == forceType)
    {
        int real_gang = gangMultiplier;
        switch(gangMultiplier)
        {
            default:
            case 1:
                act_irange = range;
                break;
            case 2:
                /* FALL THROUGH */
            case 4:
                /* FALL THROUGH */
            case 8:
                real_gang = 2;
                act_irange = range / real_gang;
                break;
            case 16:
                real_gang = 4;
                act_irange = range / real_gang;
        }

        if ((VIS72::VI::MIN_I_FI2 <= act_irange) && (VIS72::VI::MAX_I_FI2 >= act_irange))
        {
            actualRange = VIS72::VI::MAX_I_FI2;
        }
        else if ((VIS72::VI::MIN_I_FI1 <= act_irange) && (VIS72::VI::MAX_I_FI1 >= act_irange))
        {
            actualRange = VIS72::VI::MIN_I_FI1;
        }
        else if ((VIS72::VI::MIN_I_FI0 <= act_irange) && (VIS72::VI::MAX_I_FI0 >= act_irange))
        {
            actualRange = VIS72::VI::MIN_I_FI0;
        }
        else
        {
            return false; //illegal force mode
        }
        
        // adjust back for ganging
        actualRange *= real_gang;
        
        return true; //FIMI OK
    }

    if (VI_FORCE_V == forceType)
    {
        if ((VIS72::VI::MIN_I_FV6 <= range) && (VIS72::VI::MAX_I_FV6 >= range))
        {
            actualRange = VIS72::VI::MAX_I_FV6;
        }
        else if ((VIS72::VI::MIN_I_FV5 <= range) && (VIS72::VI::MAX_I_FV5 >= range))
        {
            actualRange = VIS72::VI::MAX_I_FV5;
        }
        else if ((VIS72::VI::MIN_I_FV4 <= range) && (VIS72::VI::MAX_I_FV4 >= range))
        {
            actualRange = VIS72::VI::MAX_I_FV4;
        }
        else if ((VIS72::VI::MIN_I_FV3 <= range) && (VIS72::VI::MAX_I_FV3 >= range))
        {
            actualRange = VIS72::VI::MAX_I_FV3;
        }
        else if ((VIS72::VI::MIN_I_FV2 <= range) && (VIS72::VI::MAX_I_FV2 >= range))
        {
            actualRange = VIS72::VI::MAX_I_FV2;
        }
        else if ((VIS72::VI::MIN_I_FV2 * gangMultiplier <= range) && (VIS72::VI::MAX_I_FV2 * gangMultiplier >= range))
        {
            actualRange = VIS72::VI::MAX_I_FV2 * gangMultiplier;
        }
        else if ((VIS72::VI::MIN_I_FV * gangMultiplier <= range) && (VIS72::VI::MAX_I_FV1 * gangMultiplier >= range))
        {
            actualRange = VIS72::VI::MAX_I_FV1 * gangMultiplier;
        }
        else if ((VIS72::VI::MIN_I_FV * gangMultiplier <= range) && (VIS72::VI::MAX_I_FV0 * gangMultiplier >= range))
        {
            actualRange = VIS72::VI::MAX_I_FV0 * gangMultiplier;
        }
        else
        {
            return false; // out of any range
        }

        return true; //FVMI OK
    }

    return false; // illegal measure type
}

VIS72_VI::VIS72_VI_FORCE_MODE VIS72_VI_SUPPORT::GetForceMode(const double rangeMax)
{
    VIS72_VI::VIS72_VI_FORCE_MODE result = VIS72_VI::VIS72_VI_FV0;

    if (VIS72::VI::MAX_V_FV0 == rangeMax)
    {
        result = VIS72_VI::VIS72_VI_FV0;
    }
    else if (VIS72::VI::MAX_V_FV1 == rangeMax)
    {
        result = VIS72_VI::VIS72_VI_FV1;
    }
    else if (VIS72::VI::MAX_V_FV2 == rangeMax)
    {
        result = VIS72_VI::VIS72_VI_FV2;
    }
    else if (VIS72::VI::MIN_I_FI0 == rangeMax)
    {
        result = VIS72_VI::VIS72_VI_FI0;
    }
    else if (VIS72::VI::MIN_I_FI1 == rangeMax)
    {
        result = VIS72_VI::VIS72_VI_FI1;
    }
    else if (VIS72::VI::MAX_I_FI2 == rangeMax)
    {
        result = VIS72_VI::VIS72_VI_FI2;
    }

    return result;
}

VIS72_VI::VIS72_VI_FORCE_MODE VIS72_VI_SUPPORT::GetForceModeByIRange(const VI_FORCE_TYPE forceType, const double irange, const unsigned int gangMultiplier)
{
    VIS72_VI::VIS72_VI_FORCE_MODE result = VIS72_VI::VIS72_VI_FV2; // default to 25mA;
    double act_range = irange / gangMultiplier;
    
    if (VI_FORCE_V == forceType)
    {
        if ((VIS72::VI::MIN_I_FV6 <= act_range) && (VIS72::VI::MAX_I_FV6 >= act_range))
        {
            result = VIS72_VI::VIS72_VI_FV6;
        }
        else if ((VIS72::VI::MIN_I_FV5 <= act_range) && (VIS72::VI::MAX_I_FV5 >= act_range))
        {
            result = VIS72_VI::VIS72_VI_FV5;
        }
        else if ((VIS72::VI::MIN_I_FV4 <= act_range) && (VIS72::VI::MAX_I_FV4 >= act_range))
        {
            result = VIS72_VI::VIS72_VI_FV4;
        }
        else if ((VIS72::VI::MIN_I_FV3 <= act_range) && (VIS72::VI::MAX_I_FV3 >= act_range))
        {
            result = VIS72_VI::VIS72_VI_FV3;
        }
        else if ((VIS72::VI::MIN_I_FV2 <= act_range) && (VIS72::VI::MAX_I_FV2 >= act_range))
        {
            result = VIS72_VI::VIS72_VI_FV2;
        }
        else if ((VIS72::VI::MIN_I_FV <= act_range) && (VIS72::VI::MAX_I_FV1 >= act_range))
        {
            result = VIS72_VI::VIS72_VI_FV1;
        }
        else if ((VIS72::VI::MIN_I_FV <= act_range) && (VIS72::VI::MAX_I_FV0 >= act_range))
        {
            result = VIS72_VI::VIS72_VI_FV0;
        }
    }
    
    if (VI_FORCE_I == forceType)
    {
        if ((VIS72::VI::MIN_I_FI2 <= act_range) && (VIS72::VI::MAX_I_FI2 >= act_range))
        {
            result = VIS72_VI::VIS72_VI_FI2;
        }
        else if ((VIS72::VI::MIN_I_FI1 <= act_range) && (VIS72::VI::MAX_I_FI1 >= act_range))
        {
            result = VIS72_VI::VIS72_VI_FI1;
        }
        else if ((VIS72::VI::MIN_I_FI0 <= act_range) && (VIS72::VI::MAX_I_FI0 >= act_range))
        {
            result = VIS72_VI::VIS72_VI_FI0;
        }
    }
    
    return result;
}

void VIS72_VI_SUPPORT::CalculateClamps(const double negIClamp, const double posIClamp,
                     const int numSlaves, const int forceMode,
                     unsigned int & negClampRegVal, unsigned int & posClampRegVal)
{
    double negIClampPerChannel(negIClamp/(numSlaves+1));
    double posIClampPerChannel(posIClamp/(numSlaves+1));
    double negIClampAllowedMax(VIS72::VI::MIN_I_FV);
    double posIClampAllowedMax(VIS72::VI::MAX_I_FV0);
    double rSense(VIS72::VI::RSENSE_FV0);
    switch (forceMode)
    {
    case VIS72_VI_FV0: // (-2.5V/-0.1A ... +2.5V / 1A)
        negIClampAllowedMax = VIS72::VI::MIN_I_FV;
        posIClampAllowedMax = VIS72::VI::MAX_I_FV0;
        rSense = VIS72::VI::RSENSE_FV0;
        break;
    case VIS72_VI_FV1: // (-2.5V/-0.1A ... +6V / 0.5A)
        negIClampAllowedMax = VIS72::VI::MIN_I_FV;
        posIClampAllowedMax = VIS72::VI::MAX_I_FV1;
        rSense = VIS72::VI::RSENSE_FV1;
        break;
    case VIS72_VI_FV2: // (-2.5V/-25mA ... +20V / 25mA)
        negIClampAllowedMax = VIS72::VI::MIN_I_FV2;
        posIClampAllowedMax = VIS72::VI::MAX_I_FV2;
        rSense = VIS72::VI::RSENSE_FV2;
        break;
    case VIS72_VI_FV3: // (-2.5V/-2.5mA ... +20V / 2.5mA)
        negIClampAllowedMax = VIS72::VI::MIN_I_FV3;
        posIClampAllowedMax = VIS72::VI::MAX_I_FV3;
        rSense = VIS72::VI::RSENSE_FV3;
        break;
    case VIS72_VI_FV4: // (-2.5V/-250uA ... +20V / 250uA)
        negIClampAllowedMax = VIS72::VI::MIN_I_FV4;
        posIClampAllowedMax = VIS72::VI::MAX_I_FV4;
        rSense = VIS72::VI::RSENSE_FV4;
        break;
    case VIS72_VI_FV5: // (-2.5V/-25uA ... +20V / 25uA)
        negIClampAllowedMax = VIS72::VI::MIN_I_FV5;
        posIClampAllowedMax = VIS72::VI::MAX_I_FV5;
        rSense = VIS72::VI::RSENSE_FV5;
        break;
    case VIS72_VI_FV6: // (-2.5V/-5uA ... +20V / 5uA)
        negIClampAllowedMax = VIS72::VI::MIN_I_FV6;
        posIClampAllowedMax = VIS72::VI::MAX_I_FV6;
        rSense = VIS72::VI::RSENSE_FV6;
        break;
    default:
        negIClampAllowedMax = VIS72::VI::MIN_I_FV;
        posIClampAllowedMax = VIS72::VI::MAX_I_FV0;
        rSense = VIS72::VI::RSENSE_FV0;
        break;
    }
    double posIClampAllowedMin = posIClampAllowedMax * 0.1;
    double negIClampAllowedMin = -posIClampAllowedMin;
    
    negIClampAllowedMax -= VIS72::VI::NEAR_NULL_ERROR_VALUE;
    negIClampAllowedMin += VIS72::VI::NEAR_NULL_ERROR_VALUE;
    posIClampAllowedMax += VIS72::VI::NEAR_NULL_ERROR_VALUE;
    posIClampAllowedMin -= VIS72::VI::NEAR_NULL_ERROR_VALUE;
            
    if (negIClampAllowedMax > negIClampPerChannel)
    {
        negIClampPerChannel = negIClampAllowedMax;
    }
    if (posIClampAllowedMax < posIClampPerChannel)
    {
        posIClampPerChannel = posIClampAllowedMax;
    }
    if ( negIClampAllowedMin < negIClampPerChannel)
    {
        negIClampPerChannel = negIClampAllowedMin;
    }
    if ( (posIClampAllowedMin) > posIClampPerChannel)
    {
        posIClampPerChannel = posIClampAllowedMin;
    }

    negClampRegVal = VIS72_VI_SUPPORT::ICLAMP2HEX(negIClampPerChannel, rSense);
    posClampRegVal = VIS72_VI_SUPPORT::ICLAMP2HEX(posIClampPerChannel, rSense);
}

void VIS72_VI_SUPPORT::getFvSettlingTime(
    const double vStart,
    const double vStop,
    const VIS72_VI::VIS72_VI_FORCE_MODE forceMode,
    const double cLoad,
    const VI_COMPENSATION_TYPE compType,
    double & accumTime)
{
    accumTime = 0.0;
    
    unsigned int compTypeIndex = 2 - compType; //The table is specified in the other direction;
    unsigned int cloadIndex = 4; //cLoad > 2.9e-6
    
    if (cLoad <= 50e-9)
    {
        cloadIndex = 0;
    }
    else if (cLoad <= 138e-9)
    {
        cloadIndex = 1;
    }
    else if (cLoad <= 630e-9)
    {
        cloadIndex = 2;
    }
    else if (cLoad <= 2.9e-6)
    {
        cloadIndex = 3;
    }
    
    if ((forceMode < NUM_FORCEV_MODES) && (compTypeIndex < NUM_COMP_TYPE) && (cloadIndex < NUM_CLOAD))
    {
        double settlingDelay = VIS72::VI::settlingDelays[cloadIndex][compTypeIndex][forceMode];
        double settlingDelayPerVolt = settlingDelay / VIS72::VI::settlingDelayScale[forceMode];        
        
        double const vStep(fabs(vStop - vStart));
        double settlingTime = settlingDelayPerVolt * vStep;
        if (settlingTime > accumTime)
        {
            accumTime = settlingTime;
        }
    }
}

bool VIS72_VI_SUPPORT::WaitForReady(
                const utl_IPinML&                       pins,
                const VIS72::VI::VIS72_BUSY_FLAGS&      flags,
                const double                            timeout_us)
{
#ifdef DEBUG_BUILD
    if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
    {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": VIS72_VI_SUPPORT::WaitForReady called during sequence recording";
        UTL_ReportError(
                UTL_ERR_GENERIC_ADVISORY,
                s.str().c_str(),
                *propMgr->GetCurrentPins(),
                NO_SITES, 
                UTL_VOID,
                __FILE__,
                __LINE__);
    }
#endif //DEBUG_BUILD
    
    bool timedOut = false;
    LTXC::Core::Resource rsrc(pins.GetFilteredTesterBusResource()); 
    LTXC::Core::HWContext hwc;
    LTXC::Cosmos::MicroSecDelay delay;
    
    if(NEAR_NULL_ERROR_VALUE >= timeout_us) 
    {
        // if no or an invalid timeout is passed as argument, use the timeout property as value
        FloatS timeout;
        propMgr->GetProperty(VI_PR_TIMEOUT, timeout);
        delay = 1.0e6 * timeout;  // PrTimeout is in seconds
    }
    else
    {
        delay = timeout_us; 
    }

    bool check_multimeas(VIS72::VI::FLAG_DPS_MULTI_MEAS == (flags & VIS72::VI::FLAG_DPS_MULTI_MEAS));
    bool wait_multimeas(false);
    bool check_wave(VIS72::VI::FLAG_DPS_WAVE == (flags & VIS72::VI::FLAG_DPS_WAVE)) ;
    bool wait_wave(false);
    
    std::map<int,unsigned int> reg_multimeas;
    std::map<int,unsigned int> reg_wave;
    
    if (check_multimeas) 
    {
        VIS72_VI_SUPPORT::ReadDMA(pins, MEASURE_EVENTS_COUNT, reg_multimeas);
    }
    if (check_wave) 
    {
        VIS72_VI_SUPPORT::ReadDMA(pins, WAVE_STATUS, reg_wave);
    }
    
    if (check_multimeas || check_wave) 
    {
        for(utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
        {
            if(check_multimeas && (0 != (reg_multimeas[(*piter).GetTesterBusResourceItem().getRsrcNum()] & MEASURE_EVENTS_COUNT_GATE_EN)))
            {
                wait_multimeas = true;
            }
            if(check_wave && (0 != (reg_wave[(*piter).GetTesterBusResourceItem().getRsrcNum()] & WAVE_STATUS_STARTED_WAVE)))
            {
                wait_wave = true;
            }
            if(wait_multimeas && wait_wave)
            {
                break;
            }
        }
    }
    
    for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd() && (timedOut==false); ++segItr)
    {
        // Push resource into the context for access. 
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, *segItr); 
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*segItr); // Assure HWC references our instrument. 
        LTXC::Core::RegisterBus &regBus((*segItr).getRegisterBus()); 
        
        // Get tag and add Busy == 0, with timeout. 
        LTXC::Core::HwStatus::TagPtr waitTag(reg.getTag(0)); 
        // a work around a bug in simulator, check for simMode
        if (!hwc.isSimMode())
        {
            // specific busy flag checks
            if (VIS72::VI::FLAG_DPS_BSY == (flags & VIS72::VI::FLAG_DPS_BSY)) 
            {
                waitTag->append(
                    LTXC::Core::HwStatus::Event(
                        regBus.getStatusItem("HAWK_DPS_BUSY").get(), LTXC::Core::HwStatus::IsClear), 
                        delay.remaining());
            }
            if (wait_wave) 
                {
                    //wave started
                    waitTag->append(
                        LTXC::Core::HwStatus::Event(
                            regBus.getStatusItem("HAWK_DPS_WAVE_BUSY").get(), LTXC::Core::HwStatus::IsClear), 
                            delay.remaining()); 
                }
            if(wait_multimeas) 
                {
                    //Gate active so multiple measurements
                    waitTag->append(
                        LTXC::Core::HwStatus::Event(
                            regBus.getStatusItem("HAWK_DPS_MULTI_MEAS_BUSY").get(), LTXC::Core::HwStatus::IsClear), 
                            delay.remaining()); 
                }
            if (VIS72::VI::FLAG_TMU_BSY == (flags & VIS72::VI::FLAG_TMU_BSY)) 
            {
                waitTag->append(
                    LTXC::Core::HwStatus::Event(
                        regBus.getStatusItem("HAWK_TMU_BUSY").get(), LTXC::Core::HwStatus::IsClear), 
                        delay.remaining());
            }
            if (VIS72::VI::FLAG_DDR2_HF == (flags & VIS72::VI::FLAG_DDR2_HF)) 
            {
                waitTag->append(
                    LTXC::Core::HwStatus::Event(
                        regBus.getStatusItem("HAWK_DDR2_HF").get(), LTXC::Core::HwStatus::IsClear), 
                        delay.remaining());
            }
        }
        reg.waitForTag(waitTag);
        if (delay.isDone())
        {
            timedOut = true;
        }
    }
    
    // force timeout to be false in simulation
    if (VIS72_VI_SUPPORT::IsSim())
    {
        timedOut = false; 
    }

    delay.clear();
    return timedOut;
}

double VIS72_VI_SUPPORT::DPSMVHexToResult(
        const unsigned int value, 
        const int mv_range_index, 
        LTXC::Cosmos::ArrayOfDouble& correction_values,
        bool applyCal)
{
    unsigned int adc_value = value;
    double retval;
    double adc_range = VIS72::VI::MAX_V_MV1 / 2.0;
    const bool negative = (adc_value & 0x800000) == 0x800000;
    
    if((0 == mv_range_index) || (2 == mv_range_index))
    {
        adc_range = VIS72::VI::MAX_V_MV0 / 2.0;        
    }
    
    adc_value &= 0x7FFFFF;
    
    if(negative)
    {
        adc_value = 0x800000 - adc_value;
    }

    //convert
    retval = (adc_range * (adc_value / (double)0x800000));            

    if(negative)
    {
        retval *= -1;
    }

    if(2 <= mv_range_index)
    {
        retval = (5.0 * retval) - VIS72::VI::AD5560_V_VMIN;
    }
    
    if(applyCal)
    {
        const double gain       = correction_values[0];
        const double offset     = correction_values[1];

        retval = (retval * gain) + offset;
    }
    
    return retval;
}

double VIS72_VI_SUPPORT::DPSMIHexToResult(
        const unsigned int value, 
        const int mi_range_index, 
        LTXC::Cosmos::ArrayOfDouble& correction_values,
        bool applyCal)
{
    unsigned int adc_value = value;
    double retval;
    double mi_range;
    bool negative = (adc_value & 0x800000) == 0x800000;
    
    adc_value &= 0x7FFFFF;

    if(negative)
    {
        adc_value = 0x800000 - adc_value;
    }

    //convert
    retval = (10.0 * (adc_value / (double)0x800000));            

    if(negative)
    {
        retval *= -1;
    }

    // make the value bipolar
    retval -= VIS72::VI::AD5560_MI_MID;

    // adjust for mi_gain (x20 +-2.56 FSR)
    retval /= VIS72::VI::AD5560_MI_X20_FSR;

    switch(mi_range_index)
    {   // reusing range_val for mi range
        case 0: mi_range = VIS72::VI::MAX_I_MI0;  break;
        case 1: mi_range = VIS72::VI::MAX_I_MI1;  break;
        case 2: mi_range = VIS72::VI::MAX_I_MI2;  break;
        case 3: mi_range = VIS72::VI::MAX_I_MI3;  break;
        case 4: mi_range = VIS72::VI::MAX_I_MI4;  break;
        case 5: mi_range = VIS72::VI::MAX_I_MI5;  break;
        default: /* FALL THROUGH */
        case 6: mi_range = VIS72::VI::MAX_I_MI6;  break;
    }
    
    retval *= (mi_range * VIS72::VI::AD5560_MI_OVERRANGE_CORR);
    
    // if the first value is 0 skip the correction
    // values will be invalid/default
    if(applyCal)
    {
        const unsigned int boundary = (unsigned int)correction_values[0];
        if(0 < boundary)
        {
            if(adc_value < boundary)
            {
                // using sw correction (MI POLY)
                const double c0         = correction_values[1]; // a
                const double c1         = correction_values[2]; // b*x
                const double c2         = correction_values[3]; // c*x^2
                const double c3         = correction_values[4]; // d*x^3

                retval = (c0 + (c1 * retval) + (c2 * retval * retval) + (c3 * retval * retval * retval));
            }     
            else
            {
                // using sw correction (MI GO)
                const double gain       = correction_values[5];
                const double offset     = correction_values[6];

                retval = (retval * gain) + offset;
            }
        }
    }
    
    return retval;
}

double VIS72_VI_SUPPORT::PVMMVHexToResult(
        const unsigned int value, 
        const int mv_range_index, 
        LTXC::Cosmos::ArrayOfDouble& correction_values,
        bool applyCal)
{
    unsigned int adc_value = value;
    double retval;
    double adc_range;
    bool negative = (adc_value & 0x800000) == 0x800000;
    
    // check for PVM range
    if(0x1 == (mv_range_index & 0x1))
    {
        adc_range = VIS72::VI::PVM_MV_RANGE_20_V_FSR / 2.0;
    }
    else
    {
        adc_range = VIS72::VI::PVM_MV_RANGE_6_V_FSR / 2.0;
    }
    
    adc_value &= 0x7FFFFF;

    if(negative)
    {
        adc_value = 0x800000 - adc_value;
    }

    retval = (adc_range * (adc_value / (double)0x800000));

    if(negative)
    {
        retval *= -1;
    }
    
    if(applyCal)
    {
        // using sw correction (GO)
        const double gain       = correction_values[0];
        const double offset     = correction_values[1];

        retval = (retval * gain) + offset;
    }
    
    return retval;
}

double VIS72_VI_SUPPORT::PCLMIHexToResult(
        const unsigned int value, 
        const int mi_range_index, 
        LTXC::Cosmos::ArrayOfDouble& correction_values,
        bool applyCal)
{
    if(0 != mi_range_index)
    {
        unsigned int adc_value = value;
        double retval;
        bool negative = (adc_value & 0x800000) == 0x800000;
        adc_value &= 0x7FFFFF;

        if(negative)
        {
            adc_value = 0x800000 - adc_value;
        }

        // convert and scale MI
        retval = (50.0 * (adc_value / (double)0x800000)) / 90.0;

        if(!negative)
        {
            retval *= -1;
        }

        if(3 == mi_range_index)
        {   // double LSB value
            retval *= 2;
        }
        
        if(applyCal)
        {
            // using sw correction (GO)
            const double gain       = correction_values[0];
            const double offset     = correction_values[1];

            retval = (retval * gain) + offset;
        }
        
        return retval;
    }
    else
    { // PCL disabled
        return 0.0;
    }
}

// pass p_results = NULL to just calculate the average value
void VIS72_VI_SUPPORT::MeasHexArrayToResults(
                        const int slot, 
                        const int channel, 
                        const LTXC::Cosmos::ArrayOfInt& hexvals, 
                        const int p_results_count,
                        const int measure_count,
                        const double invalid_result,
                        double& avarage_result,
                        double* p_results,
                        bool add2result) // Add the result to previous result
{
    const int num_samples = hexvals.size();
    int instrchannel = channel;
    double average_sum = 0.0;
    bool measurement_failed = false;
    int cal_index_lvl0, cal_index_lvl1;
    
    LTXC::Cosmos::ArrayOfDouble corr_values;
    // store the upper bits of the result in the corr_hash variable and use it o minimize the amount of gets from the caltable
    // usually all measured results are measured with the same settings, so the same correction values can be used.
    unsigned int corr_hash = 0;
    
    // get the caltable for this slot
    VIS72CalData * caltable = dynamic_cast<VIS72CalData*>(LTXC::Core::InstrCal::findCalTable(slot));
    if(NULL == caltable)
    {
        COSMOS_THROW(LTXC::Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::AccessValues() error","Calibration table not found");
    }
    
    if((0 > instrchannel) || (72 <= instrchannel))
    {
        COSMOS_THROW(LTXC::Cosmos::RuntimeError, "VIS72CalData::AccessValues() error","Illegal Channel selection");
    }
    
    for(int i_res_count = 0; i_res_count < p_results_count; ++i_res_count)
    {
        // if the results array is bigger then the number of measurements we have, pad the rest with the invalid value.
        if((i_res_count >= measure_count) || (i_res_count >= num_samples))
        {
            if(NULL != p_results)
            {
                p_results[i_res_count] = invalid_result;
            }
            continue;
        }
        
        const unsigned int rawhexval = hexvals[i_res_count];                                            // raw result value
        const unsigned int adc_value = (rawhexval & MEASURED_VALUE_M_VAL);                              // 20 bit measure value (sign = MSB)
        const int meas_mode = (rawhexval & MEASURED_VALUE_M_MODE) >> MEASURED_VALUE_M_MODE_OFFSET;      // Measure mode, see funcspec
        const int range_mode = (rawhexval & MEASURED_VALUE_RANGE) >> MEASURED_VALUE_RANGE_OFFSET;       // Measure range, see funcspec
        const unsigned int new_corr_hash = (rawhexval & ~MEASURED_VALUE_M_VAL);                         // new hash to compare against the previous stored hash

        // errors
        const bool pcl_error = ((rawhexval & MEASURED_VALUE_PCL_ERROR) == MEASURED_VALUE_PCL_ERROR);    // PCL error bit
        const bool ovld_error = ((rawhexval & MEASURED_VALUE_ADC_OVLD) == MEASURED_VALUE_ADC_OVLD);     // OVERFLOW error bit

        double meas_result;
        
        switch(meas_mode)
        {
            default:
                /* FALL THROUGH */
            case 0:  // ADC MV DPS
            {
                if (!add2result)
                {
                    if((0 == corr_hash) || (new_corr_hash != corr_hash))
                    {
                        VIS72_VI_CAL_SUPPORT::GetCalIndex(VIS72::CAL::CAL_STRUCT_DPS_MV, cal_index_lvl0, cal_index_lvl1);
                        // get the correction values
                        corr_values = caltable->getRoot().getChildren()[cal_index_lvl0]->
                                getChildren()[cal_index_lvl1]->
                                    getElement()[(1 >= range_mode) ? 0 : 1][instrchannel].getDArray();                
                        corr_hash = new_corr_hash;
                    }

                    bool applyCal(caltable->useDefaults[VIS72CalData::DPS_MV] ? false : true);
                    // convert the binary result to a double result
                    meas_result = DPSMVHexToResult(adc_value, range_mode, corr_values, applyCal);
                }
                else
                {
                    // MV results should not added.
                    meas_result = 0.0;
                }
                break;
            }
            case 1:  // ADC MI DPS
            {
                if((0 == corr_hash) || (new_corr_hash != corr_hash))
                {
                    VIS72_VI_CAL_SUPPORT::GetCalIndex(VIS72::CAL::CAL_STRUCT_DPS_MI, cal_index_lvl0, cal_index_lvl1);
                    // get the correction values
                    corr_values = caltable->getRoot().getChildren()[cal_index_lvl0]->
                            getChildren()[cal_index_lvl1]->
                                getElement()[range_mode & 0x7][instrchannel].getDArray();                
                    corr_hash = new_corr_hash;
                }
                
                bool applyCal(caltable->useDefaults[VIS72CalData::DPS_MI] ? false : true);
                // convert the binary result to a double result
                meas_result = DPSMIHexToResult(adc_value, range_mode, corr_values, applyCal);
                break;
            }
            case 2:  // ADC MI PCL
            {
                if(0 != (range_mode & 0x3))
                {
                    if((0 == corr_hash) || (new_corr_hash != corr_hash))
                    {
                        VIS72_VI_CAL_SUPPORT::GetCalIndex(VIS72::CAL::CAL_STRUCT_PCL_MI, cal_index_lvl0, cal_index_lvl1);
                        // get the correction values
                        corr_values = caltable->getRoot().getChildren()[cal_index_lvl0]->
                                getChildren()[cal_index_lvl1]->
                                    getElement()[(range_mode-1) & 0x3][instrchannel].getDArray();                
                        corr_hash = new_corr_hash;
                    }

                    bool applyCal(caltable->useDefaults[VIS72CalData::PCL_MI] ? false : true);
                    // convert the binary result to a double result
                    meas_result = PCLMIHexToResult(adc_value, range_mode, corr_values, applyCal);
                }
                else
                {
                    meas_result = 0.0;
                }
                break;
            }
            case 3:  // ADC MV PVM
            {
                if (!add2result)
                {
                    if((0 == corr_hash) || (new_corr_hash != corr_hash))
                    {
                        VIS72_VI_CAL_SUPPORT::GetCalIndex(VIS72::CAL::CAL_STRUCT_PVM_MV, cal_index_lvl0, cal_index_lvl1);
                        // get the correction values
                        corr_values = caltable->getRoot().getChildren()[cal_index_lvl0]->
                                getChildren()[cal_index_lvl1]->
                                    getElement()[range_mode & 0x1][instrchannel].getDArray();                
                        corr_hash = new_corr_hash;
                    }

                    bool applyCal(caltable->useDefaults[VIS72CalData::PVM_MV] ? false : true);
                    // convert the binary result to a double result
                    meas_result = PVMMVHexToResult(adc_value, range_mode, corr_values, applyCal);
                }
                else
                {
                    // MV results should not added.
                    meas_result = 0.0;
                }
                break;
            }
        }
        
        // update the result array if not NULL
        if(NULL != p_results)
        {
            if (add2result)
            {
                //for slaves add result to previous results
                if(ovld_error)
                {
                    //This will never occur because in current mode overload will never occurs.
                    p_results[i_res_count] = invalid_result;
                }
                else
                {
                    p_results[i_res_count] += meas_result;
                }
            }
            else
            {
                if(ovld_error)
                {
                    p_results[i_res_count] = invalid_result;
                }
                else
                {
                    p_results[i_res_count] = meas_result;
                }
            }
        }
        // update the average sum
        average_sum += meas_result;
        
        if(pcl_error)
        {
            // we dont expect these errors occur
            measurement_failed = true;
        }

        if(ovld_error)
        {
            measurement_failed = true;
        }
    }
    
    if((measurement_failed) || (1 > measure_count))
    {
        avarage_result = invalid_result;
    }
    else
    {
        // update the average result
        avarage_result = (average_sum / measure_count);
    }
}

void VIS72_VI_SUPPORT::MeasHexToResult(
                        const int slot, 
                        const int channel, 
                        const unsigned int hexval, 
                        const double invalid_result,
                        double& result,
                        bool add2result) // Add the result to previous result
{
    bool measurement_failed = false;
    int cal_index_lvl0, cal_index_lvl1;
    
    LTXC::Cosmos::ArrayOfDouble corr_values;
    
    // get the caltable for this slot
    VIS72CalData * caltable = dynamic_cast<VIS72CalData*>(LTXC::Core::InstrCal::findCalTable(slot));
    if(NULL == caltable)
    {
        COSMOS_THROW(LTXC::Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::AccessValues() error","Calibration table not found");
    }
    
    if((0 > channel) || (72 <= channel))
    {
        COSMOS_THROW(LTXC::Cosmos::RuntimeError, "VIS72CalData::AccessValues() error","Illegal Channel selection");
    }
                                              // raw result value
    const unsigned int adc_value = (hexval & MEASURED_VALUE_M_VAL);                              // 20 bit measure value (sign = MSB)
    const int meas_mode = (hexval & MEASURED_VALUE_M_MODE) >> MEASURED_VALUE_M_MODE_OFFSET;      // Measure mode, see funcspec
    const int range_mode = (hexval & MEASURED_VALUE_RANGE) >> MEASURED_VALUE_RANGE_OFFSET;       // Measure range, see funcspec

    // errors
    const bool pcl_error = ((hexval & MEASURED_VALUE_PCL_ERROR) == MEASURED_VALUE_PCL_ERROR);    // PCL error bit
    const bool ovld_error = ((hexval & MEASURED_VALUE_ADC_OVLD) == MEASURED_VALUE_ADC_OVLD);     // OVERFLOW error bit
    
    switch(meas_mode)
    {
        default:
            /* FALL THROUGH */
        case 0:  // ADC MV DPS
        {
            if (!add2result)
            {
                VIS72_VI_CAL_SUPPORT::GetCalIndex(VIS72::CAL::CAL_STRUCT_DPS_MV, cal_index_lvl0, cal_index_lvl1);
                // get the correction values
                corr_values = caltable->getRoot().getChildren()[cal_index_lvl0]->
                        getChildren()[cal_index_lvl1]->
                            getElement()[(1 >= range_mode) ? 0 : 1][channel].getDArray();  

                bool applyCal(caltable->useDefaults[VIS72CalData::DPS_MV] ? false : true);
                // convert the binary result to a double result
                result = DPSMVHexToResult(adc_value, range_mode, corr_values, applyCal);
            }
            else
            {
                // MV results should not added.
                result = 0.0;
            }
            break;
        }
        case 1:  // ADC MI DPS
        {
            VIS72_VI_CAL_SUPPORT::GetCalIndex(VIS72::CAL::CAL_STRUCT_DPS_MI, cal_index_lvl0, cal_index_lvl1);
            // get the correction values
            corr_values = caltable->getRoot().getChildren()[cal_index_lvl0]->
                    getChildren()[cal_index_lvl1]->
                        getElement()[range_mode & 0x7][channel].getDArray();
            
            bool applyCal(caltable->useDefaults[VIS72CalData::DPS_MI] ? false : true);
            // convert the binary result to a double result
            result = DPSMIHexToResult(adc_value, range_mode, corr_values, applyCal);
            break;
        }
        case 2:  // ADC MI PCL
        {
            if(0 != (range_mode & 0x3))
            {
                VIS72_VI_CAL_SUPPORT::GetCalIndex(VIS72::CAL::CAL_STRUCT_PCL_MI, cal_index_lvl0, cal_index_lvl1);
                // get the correction values
                corr_values = caltable->getRoot().getChildren()[cal_index_lvl0]->
                        getChildren()[cal_index_lvl1]->
                            getElement()[(range_mode-1) & 0x3][channel].getDArray();

                bool applyCal(caltable->useDefaults[VIS72CalData::PCL_MI] ? false : true);
                // convert the binary result to a double result
                result = PCLMIHexToResult(adc_value, range_mode, corr_values, applyCal);
            }
            else
            {
                result = 0.0;
            }
            break;
        }
        case 3:  // ADC MV PVM
        {
            if (!add2result)
            {
                VIS72_VI_CAL_SUPPORT::GetCalIndex(VIS72::CAL::CAL_STRUCT_PVM_MV, cal_index_lvl0, cal_index_lvl1);
                // get the correction values
                corr_values = caltable->getRoot().getChildren()[cal_index_lvl0]->
                        getChildren()[cal_index_lvl1]->
                            getElement()[range_mode & 0x1][channel].getDArray();

                bool applyCal(caltable->useDefaults[VIS72CalData::PVM_MV] ? false : true);
                // convert the binary result to a double result
                result = PVMMVHexToResult(adc_value, range_mode, corr_values, applyCal);
            }
            else
            {
                // MV results should not added.
                result = 0.0;
            }
            break;
        }
    }
    
    if(pcl_error)
    {
        // we dont expect these errors occur
        measurement_failed = true;
    }

    if(ovld_error)
    {
        measurement_failed = true;
    }
    
    if(measurement_failed)
    {
        result = invalid_result;
    }
}

PowerOverload::PowerOverload(VIS72_VI_ADMIN* admin, VIS72_VI_PR_FORCE_MODE* prForceMode)
    : pAdmin(admin), prForceMode(prForceMode)
{
}

void PowerOverload::check(const utl_IPinML& pins, const std::string& functionName)
{
    if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
    {
        delayMgr->QueueSystemDelay("PMVIOVLDDelay", PWR_OVLD_CALC_TIME); 
        delayMgr->WaitForSystem("PMVIOVLDDelay"); 
    }
    else
    {
        // Only check for flag busy and not for waveform of multimeasure busy
        VIS72_VI_SUPPORT::WaitForReady(pins, VIS72::VI::FLAG_DPS_BSY);
        //Check power overload
        if (VIS72_VI_SUPPORT::isPowerOverload(pins))
        {   
            LTXC::Core::Resource rsrcWithSlaves = pAdmin->Gang()->GetResourceGang(pins);
            std::map<int,unsigned int> resultsCalcPwr;
            std::map<int,unsigned int> resultsPwrLimit;
            int slot = 0;
            utl_IPinMLIter piter;

            VIS72_VI_SUPPORT::ReadDMA(pins, TOTAL_CALCULATED_POWER, resultsCalcPwr);
            VIS72_VI_SUPPORT::ReadDMA(pins, PWR_LIMIT, resultsPwrLimit);

            // Disconnect involving pins (trigger recalculate for power overload in all cases, also PCL)
            VIS72_VI_SUPPORT::RegWrite(rsrcWithSlaves, AD5560_DPS_REG1, AD5560_DPS_REG1_I_25MA | AD5560_DPS_REG1_I_WE | AD5560_DPS_REG1_SW_INH_WE); 
            VIConnectPathM1D pathM1D (pins.GetNumPins(), VI_DISCONNECTED);
            VIConnectModeM1D modeM1D (pins.GetNumPins(), VI_MODE_LOCAL);
            propMgr->WriteProperty(VI_PR_CONNECT_SETUP, pins, UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID));

            // reset the power overload latched flag over all board, so be sure both segments
            // are reseted.
	    LTXC::Core::Resource allRsrc = VIS72_VI_SUPPORT::GetAllResources();
            VIS72_VI_SUPPORT::RegWrite(allRsrc, FPGA_STATUS, FPGA_STATUS_PWR_OVLD_LATCHED_WE);

            //Write to clear the cache
            LTXC::Core::Resource rsrc;
            for (piter = pins.Begin(); !piter.End(); ++piter)
            {
                if (prForceMode->GetCache(piter->GetInstance()) > VIS72_VI_FV6)
                {
                    LTXC::Core::Resource masterResource= piter->GetTesterBusResourceItem();
                    rsrc |= pAdmin->Gang()->GetResourceGang(masterResource, pins);
                }
            }

            if(0 < rsrc.getNumResourceItems())
            {
                //Write to clear the cache
                VIS72_VI_SUPPORT::RegWrite(rsrc, PCL_CONNECT, PCL_CONNECT_CONNECT_WE | 
                                            PCL_CONNECT_ENABLE_WE | 
                                            PCL_CONNECT_CON_SNS_WE | 
                                            PCL_CONNECT_CON_FRC_WE | 
                                            PCL_CONNECT_PCL_MODE_WE);
            }
            
            // now initialize the hardware & software again so both are in the same known state
            propMgr->WriteProperty(VI_PR_INITIALIZE, pins, 0);

            for(piter = pins.Begin(); !piter.End(); ++piter)
            {
                // report only for not reported slots
                if (slot != (*piter).GetTesterBusResourceItem().getSlotId())
                {
                    int index((*piter).GetTesterBusResourceItem().getRsrcNum());
                    slot = ((*(pins.Begin())).GetTesterBusResourceItem().getSlotId());
                    IntS CalcPwr(resultsCalcPwr[index]);
                    IntS PwrLimit(resultsPwrLimit[index]);
                    if (CalcPwr > PwrLimit)
                    {
                        std::ostringstream messageStream;
                        messageStream << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": ";
                        messageStream << "Power overload during :" << functionName << ". Maximum power exceeded. Slot/*" << slot << "*/" <<std::endl;
                        const std::string tmpString = messageStream.str();
                        const char* cstr = tmpString.c_str();

                        // report error, but correct the power limit reported by the firmware to the usable power by the user
                        UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            cstr,
                            *propMgr->GetCurrentPins(),
                            NO_SITES,
                            "Calculated power (W)", (CalcPwr/10.0) - PWR_CONSUMPTION_INIT, 
                            "Maximal power (W)", (PwrLimit/10.0) - PWR_CONSUMPTION_INIT,
                            __FILE__,
                            __LINE__);
                    }
                }
            }
        }
    }
}

void VIS72_VI_SUPPORT::CheckPowerOverload(const utl_IPinML& ipins, const std::string& functionName)
{
    const utl_HWAttr pinHwAttr = ipins.GetHWTypes();
    for (std::map<int, std::unique_ptr<PowerOverload>> ::iterator itr(powerOverloads.begin()); itr != powerOverloads.end(); ++itr)
    {
        if (pinHwAttr.Contains(itr->first)) {
            itr->second->check(ipins, functionName);
        }
    }
}

void VIS72_VI_SUPPORT::HwInitialize(LTXC::Core::Resource resources)
{
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("VIS72_VI_SUPPORT::HwInitialize"));

    for (LTXC::Core::SegmentRsrcIter segItr(resources); !segItr.atEnd(); ++segItr)
    {
        LTXC::Core::HWContext HWcontext;
        LTXC::Core::Register& HWregister = HWcontext.getRegister();
        HWregister.setResource(*segItr);  // Selects bus of primary and slave.

        // Disable DPS Gate and PCL Gate to shutdown safely
        HWregister.write(AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
        HWregister.write(PCL_CONNECT, PCL_CONNECT_CON_SNS_WE); // Disconnect sense lines
        HWregister.write(PCL_CONNECT, PCL_CONNECT_ENABLE_WE); // Disable LT1970A
        
        // Clear the FPGA status Alarms 
        HWregister.write(
            FPGA_STATUS, 
            FPGA_STATUS_PWR_OVLD_LATCHED_WE | FPGA_STATUS_DPS_FULL_WE | FPGA_STATUS_EVNT_OVLD_WE);

        // Clear the AD5560 Alarms by reading register
        HWregister.write(READ_HW_REGISTER, AD5560_ALARM_STATUS_CLEAR | READ_HW_REGISTER_ADDR_WE);

        // fixed default values
        // AD5560 System control register
        HWregister.write(
                    // address
                    AD5560_SYS_CTRL,
                    // control bits, other bits remain 0
                    AD5560_SYS_CTRL_GAIN_2      | // GAIN x1 / x20
                    AD5560_SYS_CTRL_FINGND      | // connect input amp to GND
                    AD5560_SYS_CTRL_PD          | // Enable force amplifier block
                    // WE bits
                    AD5560_SYS_CTRL_TMP_WE      | AD5560_SYS_CTRL_GAIN_WE   |
                    AD5560_SYS_CTRL_FINGND_WE   | AD5560_SYS_CTRL_CPO_WE    |
                    AD5560_SYS_CTRL_PD_WE       | AD5560_SYS_CTRL_LOAD_WE   );
        // AD5560 DPS REG1
        // first set the TMU cmp to current for a clean range change
        HWregister.write (
                    AD5560_DPS_REG1, 
                    AD5560_DPS_REG1_CMP_I | AD5560_DPS_REG1_CMP_WE );
        // Set all the other bits
        HWregister.write(
                    // address
                    AD5560_DPS_REG1,
                    // control bits, other bits remain 0
                    AD5560_DPS_REG1_I_25MA      | // Select 25mA output buffer
                    AD5560_DPS_REG1_ME_ENABLE   | // Enable MEASOUT
                    AD5560_DPS_REG1_ME_I_SENSE  | // MEASOUT to I-sense
                    AD5560_DPS_REG1_CLEN        | // IClamps enables
                    // WE bits
                    AD5560_DPS_REG1_SW_INH_WE   | AD5560_DPS_REG1_R14_WE    |
                    AD5560_DPS_REG1_I_WE        | 
                    AD5560_DPS_REG1_ME_WE       | AD5560_DPS_REG1_CLEN_WE   );
        // Set the TMU comparator to default voltage
        HWregister.write (
                    AD5560_DPS_REG1, 
                    AD5560_DPS_REG1_CMP_V | AD5560_DPS_REG1_CMP_WE );
        
        // AD5560 DPS REG2
        HWregister.write(
                    // address
                    AD5560_DPS_REG2,
                    // control bits, other bits remain 0
                    (7 << AD5560_DPS_REG2_SR_OFFSET) | // MIN_OVERSHOOT -> SR=7
                    //AD5560_DPS_REG2_GPO         | // Do not close LS_GND
                    AD5560_DPS_REG2_INT10K      | // Close 10K
                    AD5560_DPS_REG2_GUARD       | // Put the Guard amp in HiZ
                    // WE bits
                    AD5560_DPS_REG2_SF0_WE      | AD5560_DPS_REG2_SR_WE     |
                    AD5560_DPS_REG2_GPO_WE      | AD5560_DPS_REG2_SLAVE_WE  |
                    AD5560_DPS_REG2_INT10K_WE   | AD5560_DPS_REG2_GUARD_WE  );

        // AD5560_COMP_REG1 
        HWregister.write(
                    // address
                    AD5560_COMP_REG1,
                    // control bits, other bits remain 0
                    AD5560_COMP_REG1_SAFEMODE     | // No bits to set
                    // WE bits
                    AD5560_COMP_REG1_CDUT_WE      | AD5560_COMP_REG1_ESR_WE     |
                    AD5560_COMP_REG1_SAFEMODE_WE);

        // AD5560_COMP_REG2 
        HWregister.write(
                    // address
                    AD5560_COMP_REG2,
                    // control bits, other bits remain 0
                    1 << AD5560_COMP_REG2_MC_OFFSET  | 
                    0 << AD5560_COMP_REG2_RZ_OFFSET  |
                    0 << AD5560_COMP_REG2_RP_OFFSET  | 
                    2 << AD5560_COMP_REG2_GM_OFFSET  |
                    1 << AD5560_COMP_REG2_CF_OFFSET  | 
                    0 << AD5560_COMP_REG2_CC3_OFFSET | 
                    0 << AD5560_COMP_REG2_CC2_OFFSET | 
                    1 << AD5560_COMP_REG2_CC1_OFFSET |
                    // WE bits
                    AD5560_COMP_REG2_MC_WE      | AD5560_COMP_REG2_RZ_WE    |
                    AD5560_COMP_REG2_RP_WE      | AD5560_COMP_REG2_GM_WE    |
                    AD5560_COMP_REG2_CF_WE      | AD5560_COMP_REG2_CC3_WE   | 
                    AD5560_COMP_REG2_CC2_WE     | AD5560_COMP_REG2_CC1_WE   );
        // AD5560_DIAG_REG 
        HWregister.write(
                    // address
                    AD5560_DIAG_REG,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    AD5560_DIAG_REG_DIAG_WE      | AD5560_DIAG_REG_TSENSE_WE     |
                    AD5560_DIAG_REG_TESTFORCE_WE);
        // AD5560_FIN_DAC_X1 
        HWregister.write(
                    // address
                    AD5560_FIN_DAC_X1,
                    // control bits, other bits remain 0
                    0x1C72       | // Force 0Volt
                    // WE bits
                    0x0000
                    );
        // AD5560_OFFSET_DAC_X 
        HWregister.write(
                    // address
                    AD5560_OFFSET_DAC_X,
                    // control bits, other bits remain 0
                    AD5560_OFFSET_DAC_CODE       | // Put the default AD5560_OFFSET_DAC_CODE
                    // WE bits
                    0x0000);
        // AD5560_OSD_DAC_X 
        HWregister.write(
                    // address
                    AD5560_OSD_DAC_X,
                    // control bits, other bits remain 0
                    AD5560_OSD_DAC_X_VAL_RESET | // Firmware reset value
                    // WE bits
                    0x0000);
        // AD5560_CLL_DAC_X1 
        HWregister.write(
                    // address
                    AD5560_CLL_DAC_X1,
                    // control bits, other bits remain 0
                    0x121c       | // Clamp Low 0.025A 
                    // WE bits
                    0x0000);
        // AD5560_CLH_DAC_X1 
        HWregister.write(
                    // address
                    AD5560_CLH_DAC_X1,
                    // control bits, other bits remain 0
                    0xede4       | // Clamp Hi 0.025A
                    // WE bits
                    0x0000);

        // AD5560_CPL_DAC_X1_5UA 
        HWregister.write(
                    // address
                    AD5560_CPL_DAC_X1_5UA,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPL_DAC_X1_25UA 
        HWregister.write(
                    // address
                    AD5560_CPL_DAC_X1_25UA,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPL_DAC_X1_250UA 
        HWregister.write(
                    // address
                    AD5560_CPL_DAC_X1_250UA,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPL_DAC_X1_2_5MA 
        HWregister.write(
                    // address
                    AD5560_CPL_DAC_X1_2_5MA,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPL_DAC_X1_25MA 
        HWregister.write(
                    // address
                    AD5560_CPL_DAC_X1_25MA,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPL_DAC_X1_EXT_R2 
        HWregister.write(
                    // address
                    AD5560_CPL_DAC_X1_EXT_R2,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPL_DAC_X1_EXT_R1 
        HWregister.write(
                    // address
                    AD5560_CPL_DAC_X1_EXT_R1,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPH_DAC_X1_5UA 
        HWregister.write(
                    // address
                    AD5560_CPH_DAC_X1_5UA,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPH_DAC_X1_25UA 
        HWregister.write(
                    // address
                    AD5560_CPH_DAC_X1_25UA,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPH_DAC_X1_250UA 
        HWregister.write(
                    // address
                    AD5560_CPH_DAC_X1_250UA,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPH_DAC_X1_2_5MA 
        HWregister.write(
                    // address
                    AD5560_CPH_DAC_X1_2_5MA,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPH_DAC_X1_25MA 
        HWregister.write(
                    // address
                    AD5560_CPH_DAC_X1_25MA,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPH_DAC_X1_EXT_R2 
        HWregister.write(
                    // address
                    AD5560_CPH_DAC_X1_EXT_R2,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPH_DAC_X1_EXT_R1 
        HWregister.write(
                    // address
                    AD5560_CPH_DAC_X1_EXT_R1,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPL_DAC_X1 
        HWregister.write(
                    // address
                    AD5560_CPL_DAC_X1,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_CPH_DAC_X1 
        HWregister.write(
                    // address
                    AD5560_CPH_DAC_X1,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // AD5560_DGS_DAC 
        HWregister.write(
                    // address
                    AD5560_DGS_DAC,
                    // control bits, other bits remain 0
                    AD5560_DGS_DAC_VAL_RESET       | // Firmware reset value
                    // WE bits
                    0x0000);
        // AD5560_RAMP_END_CODE 
        HWregister.write(
                    // address
                    AD5560_RAMP_END_CODE,
                    // control bits, other bits remain 0
                    AD5560_RAMP_END_CODE_VAL_RESET       | // Firmware reset value 
                    // WE bits
                    0x0000);
        // AD5560_RAMP_STEP_SIZE 
        HWregister.write(
                    // address
                    AD5560_RAMP_STEP_SIZE,
                    // control bits, other bits remain 0
                    AD5560_RAMP_STEP_SIZE_VAL_RESET       | // Firmware reset value
                    // WE bits
                    0x0000);
        // AD5560_RCLK_DIV 
        HWregister.write(
                    // address
                    AD5560_RCLK_DIV,
                    // control bits, other bits remain 0
                    AD5560_RCLK_DIV_VAL_RESET       | // Firmware reset value 
                    // WE bits
                    0x0000);
// Removed this register from the default initialization.
// Writing this register sets the AD5560 in a non responsive state (at random).
// Suggestion is that the AD5560 actually gets into the ramp state where it doesnt respond or accept commands anymore.
//        // AD5560_ENABLE_RAMP 
//        HWregister.write(
//                    // address
//                    AD5560_ENABLE_RAMP,
//                    // control bits, other bits remain 0
//                    AD5560_ENABLE_RAMP_VAL_RESET       | // Firmware reset value 
//                    // WE bits
//                    0x0000);
        // AD5560_INT_RAMP 
        HWregister.write(
                    // address
                    AD5560_INT_RAMP,
                    // control bits, other bits remain 0
                    AD5560_INT_RAMP_VAL_RESET       | // Firmware reset value
                    // WE bits
                    0x0000);
        // SWITCH_CONTROL 
        HWregister.write(
                    // address
                    SWITCH_CONTROL,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    SWITCH_CONTROL_BYPASS_WE    | SWITCH_CONTROL_CBIT_WE     |
                    SWITCH_CONTROL_CAL_MOS_WE   | SWITCH_CONTROL_CON_PVM_WE );
        // READ_HW_REGISTER 
        HWregister.write(
                    // address
                    READ_HW_REGISTER,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    READ_HW_REGISTER_BLK_SHADOW_UPDATE_WE | READ_HW_REGISTER_ADDR_WE);
        // AD5560_ALARM_REG 
        HWregister.write(
                    // address
                    AD5560_ALARM_REG,
                    // control bits
                    AD5560_ALARM_REG_DIS_DUTALM | // Disable the DUTALM since it will give a 50uA pullup on gnd
                    0x0000                      | // other bits remain 0
                    // WE bits
                    AD5560_ALARM_REG_L_TMPALM_WE    | AD5560_ALARM_REG_DIS_TMPALM_WE    |
                    AD5560_ALARM_REG_L_OSALM_WE     | AD5560_ALARM_REG_DIS_OSALM_WE     | 
                    AD5560_ALARM_REG_L_DUTALM_WE    | AD5560_ALARM_REG_DIS_DUTALM_WE    | 
                    AD5560_ALARM_REG_L_CLALM_WE     | AD5560_ALARM_REG_DIS_CLALM_WE     | 
                    AD5560_ALARM_REG_L_GRDALM_WE    | AD5560_ALARM_REG_DIS_GRDALM_WE    );
        // EVENTS_SKIPPED 
        HWregister.write(
                    // address
                    EVENTS_SKIPPED,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000 );   // No WE bits
        // ADC_EVENTS_SKIPPED 
        HWregister.write(
                    // address
                    ADC_EVENTS_SKIPPED,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000 );   // No WE bits
        // WAVE_CONFIG 
        HWregister.write(
                    // address
                    WAVE_CONFIG,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    WAVE_CONFIG_START_WAVE_WE      | WAVE_CONFIG_PRELOAD_WE     |
                    WAVE_CONFIG_LOOPCOUNT_WE );
        // WAVE_BUF_POINTER 
        HWregister.write(
                    // address
                    WAVE_BUF_POINTER,
                    // control bits, other bits remain 0
                    WAVE_BUF_POINTER_VAL_RESET       | // Firmware reset value
                    // WE bits
                    0x0000);
        // WAVE_BUF_START 
        HWregister.write(
                    // address
                    WAVE_BUF_START,
                    // control bits, other bits remain 0
                    WAVE_BUF_START_VAL_RESET       | // Firmware reset value 
                    // WE bits
                    0x0000);
        // WAVE_BUF_END 
        HWregister.write(
                    // address
                    WAVE_BUF_END,
                    // control bits, other bits remain 0
                    WAVE_BUF_END_VAL_RESET      | // Firmware reset value 
                    // WE bits
                    0x0000);
        // FORCE_EVENTS_CONFIG 
        HWregister.write(
                    // address
                    FORCE_EVENTS_CONFIG,
                    // control bits, other bits remain 0
                    0x0000       | // Put the 
                    // WE bits
                    FORCE_EVENTS_CONFIG_EVNT1_EN_WE      | FORCE_EVENTS_CONFIG_EVNT1_NO_WE     |
                    FORCE_EVENTS_CONFIG_EVNT_EN_WE   | FORCE_EVENTS_CONFIG_EVNT_NO_WE );
        // START_MEASUREMENT 
        HWregister.write(
                    // address
                    START_MEASUREMENT,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    START_MEASUREMENT_GATE_EN_WE      | START_MEASUREMENT_PVM_WE     |
                    START_MEASUREMENT_PCL_WE   | START_MEASUREMENT_DPS_WE  );
        // GATE_EVENT_CONFIG 
        HWregister.write(
                    // address
                    GATE_EVENT_CONFIG,
                    // control bits, other bits remain 0
                    (MIN_SAMPLES << GATE_EVENT_CONFIG_M_CNT_OFFSET) | // set M_cnt to minimal(1) 
                    // WE bits
                    GATE_EVENT_CONFIG_M_CNT_WE      | GATE_EVENT_CONFIG_EVNT_EN_WE     |
                    GATE_EVENT_CONFIG_EVNT_NO_WE);
        // MEAS_BUF_POINTER 
        HWregister.write(
                    // address
                    MEAS_BUF_POINTER,
                    // control bits, other bits remain 0
                    MEAS_BUF_POINTER_POINTER_RESET       | //Firmware reset value 
                    // WE bits
                    0x0000);
        // MEASURE_EVENTS_CONFIG 
        HWregister.write(
                    // address
                    MEASURE_EVENTS_CONFIG,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE      | MEASURE_EVENTS_CONFIG_PVM_WE     |
                    MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE   | MEASURE_EVENTS_CONFIG_PCL_WE | 
                    MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE | MEASURE_EVENTS_CONFIG_DPS_WE );
        // MEASURE_EVENTS_COUNT 
        HWregister.write(
                    // address
                    MEASURE_EVENTS_COUNT,
                    // control bits, other bits remain 0
                    0x0000 );       // No bits to set
        // PCL_SET_LEVEL 
        HWregister.write(
                    // address
                    PCL_SET_LEVEL,
                    // control bits, other bits remain 0
                    VIS72_VI_SUPPORT::PCLLEV2HEX(-VIS72::VI::PCL_SET_LEVEL_DFLT) |
                    // WE bits
                    0x0000);
        // PCL_SET_CURRENT 
        HWregister.write(
                    // address
                    PCL_SET_CURRENT,
                    // control bits, other bits remain 0
                    VIS72_VI_SUPPORT::FORCEI2HEX(VIS72::VI::MIN_I_FI2)       | // Firmware reset value
                    // WE bits
                    0x0000);
        // PCL_INTERNAL 
        HWregister.write(
                    // address
                    PCL_INTERNAL,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    PCL_INTERNAL_CON_PCL_WE      | PCL_INTERNAL_CON_STAT_WE);
        // PCL_CONFIG_PCL0 
        HWregister.write(
                    // address
                    PCL0_CONFIG,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    PCL0_CONFIG_SEL_Q4_WE   | PCL0_CONFIG_HI_CON_WE     |
                    PCL0_CONFIG_HI_EN_WE    | PCL0_CONFIG_LO_CON_WE     | 
                    PCL0_CONFIG_LO_EN_WE    | 
                    PCL0_CONFIG_CON_SNS_WE  | PCL0_CONFIG_CON_SNS_WE    );
        // PCL_CONFIG_LLV1 
        HWregister.write(
                    // address
                    PCL1_CONFIG,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    PCL1_CONFIG_SEL_Q4_WE   | PCL1_CONFIG_HI_CON_WE     |
                    PCL1_CONFIG_HI_EN_WE    | PCL1_CONFIG_LO_CON_WE     | 
                    PCL1_CONFIG_LO_EN_WE    | 
                    PCL1_CONFIG_CON_SNS_WE  | PCL1_CONFIG_CON_SNS_WE    );
        
        // DPS_ADC_CONFIG 
        HWregister.write(
                    // address
                    DPS_ADC_CONFIG,
                    // control bits, other bits remain 0
                    DPS_OS << DPS_ADC_CONFIG_OS_OFFSET | // Put the default value
                    // WE bits
                    DPS_ADC_CONFIG_OS_WE    );
        
        // PCL_ADC_CONFIG 
        HWregister.write(
                    // address
                    PCL_ADC_CONFIG,
                    // control bits, other bits remain 0
                    PCL_OS << PCL_ADC_CONFIG_OS_OFFSET | // Put the default value
                    // WE bits
                    PCL_ADC_CONFIG_OS_WE    |
                    PCL_ADC_CONFIG_RANGE_WE );

        // DPS_MEASURE_CONFIG 
        HWregister.write(
                    // address
                    DPS_MEASURE_CONFIG,
                    // control bits, other bits remain 0
                    DPS_MEASURE_CONFIG_DEFAULT          | // Put the default value
                    // WE bits
                    DPS_MEASURE_CONFIG_STORE_ALL_WE     |
                    DPS_MEASURE_CONFIG_AVG_COUNT_WE     | 
                    DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE );
        // DPS_SETTLING_DELAY 
        HWregister.write(
                    // address
                    DPS_SETTLING_DELAY,
                    // control bits, other bits remain 0
                    DPS_SETTLING_DELAY_DEFAULT       | // Put the default value
                    // WE bits
                    DPS_SETTLING_DELAY_RANGE_WE      | DPS_SETTLING_DELAY_DELAY_WE);
        // PVM_MEASURE_CONFIG 
        HWregister.write(
                    // address
                    PVM_MEASURE_CONFIG,
                    // control bits, other bits remain 0
                    PVM_MEASURE_CONFIG_DEFAULT      | // Put the default value
                    // WE bits
                    PVM_MEASURE_CONFIG_STORE_ALL_WE | PVM_MEASURE_CONFIG_LOOPBACK_WE    |
                    PVM_MEASURE_CONFIG_NULL_WE      | PVM_MEASURE_CONFIG_AUTO_NULL_WE   | 
                    PVM_MEASURE_CONFIG_AVG_COUNT_WE | PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE );
        // PVM_SETTLING_DELAY 
        HWregister.write(
                    // address
                    PVM_SETTLING_DELAY,
                    // control bits, other bits remain 0
                    PVM_SETTLING_DELAY_DEFAULT      | // Put the default value
                    // WE bits
                    PVM_SETTLING_DELAY_MANU_WE      | 
                    PVM_SETTLING_DELAY_RANGE_WE     |
                    PVM_SETTLING_DELAY_VAL_WE);
        // PVM_LOOP_DATA 
        HWregister.write(
                    // address
                    PVM_LOOP_DATA,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // PCL_MEASURE_CONFIG 
        HWregister.write(
                    // address
                    PCL_MEASURE_CONFIG,
                    // control bits, other bits remain 0
                    PCL_MEASURE_CONFIG_DEFAULT          | // Put the default value
                    // WE bits
                    PCL_MEASURE_CONFIG_STORE_ALL_WE     |
                    PCL_MEASURE_CONFIG_AVG_COUNT_WE     | 
                    PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE );
        // PCL_SETTLING_DELAY 
        HWregister.write(
                    // address
                    PCL_SETTLING_DELAY,
                    // control bits, other bits remain 0
                    PCL_SETTLING_DELAY_DEFAULT          | // Put the default value
                    // WE bits
                    PCL_SETTLING_DELAY_VAL_WE);
        // PCL_CONNECT 
        HWregister.write(
                    // address
                    PCL_CONNECT,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    PCL_CONNECT_CON_SNS_WE);
        HWregister.write(
                    // address
                    PCL_CONNECT,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    PCL_CONNECT_ENABLE_WE);
        HWregister.write(
                    // address
                    PCL_CONNECT,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    PCL_CONNECT_CONNECT_WE);
        HWregister.write(
                    // address
                    PCL_CONNECT,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    PCL_CONNECT_CON_FRC_WE);
        HWregister.write(
                    // address
                    PCL_CONNECT,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    PCL_CONNECT_PCL_MODE_WE);
        // PCL_STATUS 
        HWregister.write(
                    // address
                    PCL_STATUS,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    PCL_STATUS_TSD_HI_WE      | PCL_STATUS_TSD_LO_WE     |
                    PCL_STATUS_PCL_OVLD_WE | 
                    PCL_STATUS_ALM_WE  );
        // CLL_DAC 
        HWregister.write(
                    // address
                    CLL_DAC,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // CLH_DAC 
        HWregister.write(
                    // address
                    CLH_DAC,
                    // control bits, other bits remain 0
                    0x0000       | // No bits to set
                    // WE bits
                    0x0000);
        // Clear the AD5560 Alarms by reading register
        HWregister.write(READ_HW_REGISTER, AD5560_ALARM_STATUS_CLEAR | READ_HW_REGISTER_ADDR_WE);
    }
}
    
void VIS72_VI_SUPPORT::ReportAdmin(int hwType, VIS72_VI_ADMIN* admin)
{
    pVis72Admins[hwType] = admin;
}

VIS72_VI_ADMIN* VIS72_VI_SUPPORT::GetAdmin(const utl_IPinML& pins)
{
    const utl_HWAttr pinHwAttr = pins.GetHWTypes();
    return (VIS72_VI_SUPPORT::GetAdmin(pinHwAttr));
}

VIS72_VI_ADMIN* VIS72_VI_SUPPORT::GetAdmin(const utl_HWAttr& pinHwAttr)
{
    VIS72_VI_ADMIN* pVis72Admin;
    for (std::map<int, VIS72_VI_ADMIN*>::iterator itype(pVis72Admins.begin()); itype != pVis72Admins.end(); ++ itype)
    {
        if (pinHwAttr.Contains(itype->first))
        {
            pVis72Admin = itype->second;
        }
    }
    return pVis72Admin;
}

void VIS72_VI_SUPPORT::ReportHardwareType(int hwType, const char* hwTypeName)
{
    hwtypes[hwType] = hwTypeName;

    if (!propMgr)
    {
        propMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(VIS72::VI::GENERIC_DRIVERNAME)->GetPropertyManager();
    }
}

const std::string VIS72_VI_SUPPORT::GetHardwareTypeName(const utl_IPinML& pins)
{
    const utl_HWAttr pinHwAttr = pins.GetHWTypes();
    return (VIS72_VI_SUPPORT::GetHardwareTypeName(pinHwAttr));
}

const std::string VIS72_VI_SUPPORT::GetHardwareTypeName(const utl_HWAttr& pinHwAttr)
{
    std::string hwtypeName;
    for (std::map<int, const char*>::iterator itype(hwtypes.begin()); itype != hwtypes.end(); ++ itype)
    {
        if (pinHwAttr.Contains(itype->first))
        {
            if (hwtypeName.length() > 0) {
                hwtypeName += ", ";
            }
            
            hwtypeName += itype->second;
        }
    }

    if (hwtypeName.length() ==  0) {
        return "Unknown";
    }
    return hwtypeName;
}




void VIS72_VI_SUPPORT::CreatePowerOverload(int hwType, VIS72_VI_PR_FORCE_MODE* prForceMode)
{
    powerOverloads[hwType] = std::unique_ptr<PowerOverload>(new PowerOverload(GetAdmin(hwType), prForceMode));
}

bool VIS72_VI_SUPPORT::IsSim()
{
    return UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator();
}

void VIS72_VI_SUPPORT::ReadDMA_Hydrant(const LTXC::Core::Resource& resources, const unsigned int address, const unsigned int elements, std::map<int,LTXC::Cosmos::ArrayOfInt>& resultmap)
{
#ifdef DEBUG_BUILD
    if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
    {
        LTXC::Core::RsrcItemIter rsrciter(resources);
        utl_PinSRec pin_srec = utl_PinSRec::Lookup(rsrciter.getFirstResourceItem());
        int pgId = 0;
        if(pin_srec != utl_PinSRec::NullPinSRec()) {
            pgId = pin_srec.GetPgid();
        }
        UTL::PinML pinML = UTL_GetPinMLFromPgid(pgId);
        utl_IPinML pins(UTL_GetInternalPinML(pinML));
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": VIS72_VI_SUPPORT::ReadDMA_Hydrant called during sequence recording";
        UTL_ReportError(
                UTL_ERR_GENERIC_ADVISORY,
                s.str().c_str(),
                pinML,
                NO_SITES, 
                UTL_VOID,
                __FILE__,
                __LINE__);
    }
#endif //DEBUG_BUILD

    // just to be sure...
    resultmap.clear();

    // Get the hardware context:
    LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());

    // Need to do one segment at a time in case MT is disabled:
    int numChannels = 0;
    
    numChannels = resources.getNumResourceItems();

    // DMA access buffer for the HW transaction, sized for the max number of resources.
    // The buffer can auto-resize if necessary.
    LTXC::Core::DmaAccessBuffer dmabuff(hwc.getRegister(), numChannels * elements);

    for(LTXC::Core::SegmentRsrcIter segiter(resources); !segiter.atEnd(); ++segiter)
    {
        // Fix 167854
        // The first time through is redundant (since it is already clear) but harmless,
        // and guarantees the DmaAccessBuffer is clear and ready to be constructed for
        // just that segment.
        dmabuff.clear();

        // Go through the individual resources and post a read in the DMA buffer:
        for(LTXC::Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
            // Select the RegisterBus object for the resource item:
            dmabuff.setResource(*rsrciter);
            // Use absolute resource IDs to not mix the segments:
            LTXC::Cosmos::ArrayOfInt& arr = resultmap[rsrciter.getIterId()];
            // Allocate space for the samples per resource:
            arr.alloc (elements);
            // Assuming each channel has its own FunctionADCMem hydrant
            // Register:
            dmabuff.postDmaRead (address, arr);
        }

        // Process the buffer and wait for the DMA to finish.
        // Clear the buffer for the next segment after that.
        try 
        { 
            dmabuff.doDma();   
        } 
        catch (LTXC::Cosmos::BaseException &err) 
        { 
            std::cout << "Err caught in VIS72_VI_SUPPORT::ReadDMA_Hydrant processing dmabuff:" << std::endl; 
            std::cout << err.what() << std::endl; 
        } 
        catch (std::exception &e) 
        { 
            std::cout << "Err caught in VIS72_VI_SUPPORT::ReadDMA_Hydrant processing dmabuff:" << std::endl; 
            std::cout << e.what() << std::endl; 
        } 
    }    
}

void VIS72_VI_SUPPORT::RegWrite(const LTXC::Core::Resource& resources, const UTL::IntS& address, const UTL::IntS& data)
{
    // Get the hardware context:
    LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    
    // Need to do one segment at a time in case MT is disabled:
    for(LTXC::Core::SegmentRsrcIter segiter(resources); !segiter.atEnd(); ++segiter)
    {
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*segiter); // Assure HWC references our instrument. 
        
        reg.write(address, data.GetScalarValue());
    }
}

void VIS72_VI_SUPPORT::ReadDMA(const utl_IPinML& pins, const unsigned int address, std::map<int,unsigned int>& resultmap)
{
    // Need to do one segment at a time in case MT is disabled:
    LTXC::Core::Resource res(pins.GetFilteredTesterBusResource());
    ReadDMA(res, address, resultmap);
    
}

void VIS72_VI_SUPPORT::ReadDMA(const LTXC::Core::Resource& resources, const unsigned int address, std::map<int,unsigned int>& resultmap)
{
#ifdef DEBUG_BUILD
    if (UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) 
    {
        LTXC::Core::RsrcItemIter rsrciter(resources);
        utl_PinSRec pin_srec = utl_PinSRec::Lookup(rsrciter.getFirstResourceItem());
        int pgId = 0;
        if(pin_srec != utl_PinSRec::NullPinSRec()) {
            pgId = pin_srec.GetPgid();
        }
        UTL::PinML pinML = UTL_GetPinMLFromPgid(pgId);
        utl_IPinML pins(UTL_GetInternalPinML(pinML));
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": VIS72_VI_SUPPORT::ReadDMA called during sequence recording";
        UTL_ReportError(
                UTL_ERR_GENERIC_ADVISORY,
                s.str().c_str(),
                pinML,
                NO_SITES, 
                UTL_VOID,
                __FILE__,
                __LINE__);
    }
#endif //DEBUG_BUILD
    
    // just to be sure...
    resultmap.clear();

    // Get the hardware context:
    LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());

    // DMA access buffer for the HW transaction, sized for the max number of resources.
    // The buffer can auto-resize if necessary.
    LTXC::Core::DmaAccessBuffer dmabuff(hwc.getRegister(), resources.getNumResourceItems());

    // Need to do one segment at a time in case MT is disabled:
    for(LTXC::Core::SegmentRsrcIter segiter(resources); !segiter.atEnd(); ++segiter)
    {
        // Fix 167854
        // The first time through is redundant (since it is already clear) but harmless,
        // and guarantees the DmaAccessBuffer is clear and ready to be constructed for
        // just that segment.
        dmabuff.clear();

        // Go through the individual resources and post a read in the DMA buffer:
        for(LTXC::Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
            // Select the RegisterBus object for the resource item
            dmabuff.setResource(*rsrciter);

            // Use absolute resource IDs for the map to not mix the segments.
            dmabuff.postRead (address, resultmap[rsrciter.getIterId()]);
        }

        // Process the buffer and wait for the DMA to finish.
        // Clear the buffer for the next segment after that.
        try 
        { 
            dmabuff.doDma();   
        } 
        catch (LTXC::Cosmos::BaseException &err) 
        { 
            std::cout << "Err caught in VIS72_VI_SUPPORT::ReadDMA processing dmabuff:" << std::endl; 
            std::cout << err.what() << std::endl; 
        } 
        catch (std::exception &e) 
        { 
            std::cout << "Err caught in VIS72_VI_SUPPORT::ReadDMA processing dmabuff:" << std::endl; 
            std::cout << e.what() << std::endl; 
        } 
    }
}

void VIS72_VI_SUPPORT::setCalRelay(
        const utl_IPinML& pins, 
        const VIS72::VI::VIS72_CALIBRATION_RELAYS& relays, 
        const bool& relclose)
{
    const int D_SIZE = 2;
    
    const int calrel_lookup[16][3] = 
    {    // CalSeg 0 (B0)               CalSeg1 (B1)                    CalSeg2 (B2)
        {I_CALREL_SPI_CON_CAL_FRC_B0,   I_CALREL_SPI_CON_CAL_FRC_B1,    I_CALREL_SPI_CON_CAL_FRC_B2 }, //  0 REL_CON_CAL_FRC     
        {I_CALREL_SPI_CON_RES_1A,       I_CALREL_SPI_CON_RES_1A,        I_CALREL_SPI_CON_RES_1A     }, //  1 REL_CON_RES_500_mOHM
        {I_CALREL_SPI_CON_RES_500MA,    I_CALREL_SPI_CON_RES_500MA,     I_CALREL_SPI_CON_RES_500MA  }, //  2 REL_CON_RES_1_OHM   
        {I_CALREL_SPI_CON_RES_25MA,     I_CALREL_SPI_CON_RES_25MA,      I_CALREL_SPI_CON_RES_25MA   }, //  3 REL_CON_RES_100_OHM 
        {I_CALREL_SPI_CON_RES_2p5MA,    I_CALREL_SPI_CON_RES_2p5MA,     I_CALREL_SPI_CON_RES_2p5MA  }, //  4 REL_CON_RES_1_KOHM  
        {I_CALREL_SPI_CON_RES_250UA,    I_CALREL_SPI_CON_RES_250UA,     I_CALREL_SPI_CON_RES_250UA  }, //  5 REL_CON_RES_10_KOHM 
        {I_CALREL_SPI_CON_RES_25UA,     I_CALREL_SPI_CON_RES_25UA,      I_CALREL_SPI_CON_RES_25UA   }, //  6 REL_CON_RES_100_KOHM
        {I_CALREL_SPI_CON_RES_5UA,      I_CALREL_SPI_CON_RES_5UA,       I_CALREL_SPI_CON_RES_5UA    }, //  7 REL_CON_RES_500_KOHM
        {I_CALREL_SPI_CON_CAP,          I_CALREL_SPI_CON_CAP,           I_CALREL_SPI_CON_CAP        }, //  8 REL_CON_CAP         
        {I_CALREL_SPI_CON_RES_0A_LO,    I_CALREL_SPI_CON_RES_0A_LO,     I_CALREL_SPI_CON_RES_0A_LO  }, //  9 REL_CON_RES_0A_LO   
        {I_CALREL_SPI_CON_RES_0A_HI,    I_CALREL_SPI_CON_RES_0A_HI,     I_CALREL_SPI_CON_RES_0A_HI  }, // 10 REL_CON_RES_0A_HI   
        {I_CALREL_SPI_CON_GRP1_SNS_B0,  I_CALREL_SPI_CON_GRP1_SNS_B1,   I_CALREL_SPI_CON_GRP1_SNS_B2}, // 11 REL_CON_GRP1_SNS    
        {I_CALREL_SPI_CON_GRP2_SNS_B0,  I_CALREL_SPI_CON_GRP2_SNS_B1,   I_CALREL_SPI_CON_GRP2_SNS_B2}, // 12 REL_CON_GRP2_SNS    
        {I_CALREL_SPI_CON_GRP3_SNS_B0,  I_CALREL_SPI_CON_GRP3_SNS_B1,   I_CALREL_SPI_CON_GRP3_SNS_B2}, // 13 REL_CON_GRP3_SNS    
        {I_CALREL_SPI_CON_CAL_SNS_B0,   I_CALREL_SPI_CON_CAL_SNS_B1,    I_CALREL_SPI_CON_CAL_SNS_B2 }, // 14 REL_CON_CAL_SNS     
        {I_CALREL_SPI_CON_GRD_GND_B0,   I_CALREL_SPI_CON_GRD_GND_B1,    I_CALREL_SPI_CON_GRD_GND_B2 }  // 15 REL_CON_GRD_GND     
    };    
    
    // keep track of the slots we have done
    // this to avoid needless writing to the SPI bus
    std::set<int> slots_done;
    
    utl_IPinMLIter it_ipin;
    unsigned char reldata[D_SIZE];
    LTXC::Core::HWContext& hwc = LTXC::Core::HWContext::getCurrentThreadHWContext();
        
    // check if the relays provided only contain valid options
    if( 0 != (relays & 0xE0000000))
    {
        COSMOS_THROW(LTXC::Cosmos::RuntimeError, "VIS72Instrument::setCalRelay() error", 
                    "Internal error: One or more illegal relays received, did you use the correct enumerations?");        
    }
    
    for(it_ipin = pins.Begin(); !it_ipin.End(); ++it_ipin)
    {
        int calsegment  = (*it_ipin).GetBoardChannel() / 24;
        int slotsegment_key      = (10 * (*it_ipin).GetBoardSlot()) + calsegment;
        int tableIndex;
        if((0 > calsegment) || (2 < calsegment))
        {
            COSMOS_THROW(LTXC::Cosmos::RuntimeError, "VIS72Instrument::setCalRelay() error", "Invalid calibriation segement!");        
        }
        
        if(slots_done.end() != slots_done.find(slotsegment_key))
        {
            // already handled this slot/calsegment combination
            continue;
        }
        slots_done.insert((*it_ipin).GetBoardSlot());
        
        LTXC::Core::Eeprom& calrel(
            (*it_ipin).GetTesterBusResourceItem().getInstrument().
                getEeprom(VIS72::VI::VIRTUAL_CALRELAY_EEPROM_NAME));
        
        reldata[1] = relclose ? VIS72::VI::I_CALREL_CLOSE : VIS72::VI::I_CALREL_OPEN;
        
        if((VIS72::VI::REL_CON_CAL_FRC == (relays & VIS72::VI::REL_CON_CAL_FRC)))
        {
            tableIndex = 0;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE); 
        }
        
        if((VIS72::VI::REL_CON_RES_500_mOHM == (relays & VIS72::VI::REL_CON_RES_500_mOHM)))
        {
            tableIndex = 1;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE);  
        }
        
        if((VIS72::VI::REL_CON_RES_1_OHM == (relays & VIS72::VI::REL_CON_RES_1_OHM)))
        {
            tableIndex = 2;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE);
        }
        
        if((VIS72::VI::REL_CON_RES_100_OHM == (relays & VIS72::VI::REL_CON_RES_100_OHM)))
        {
            tableIndex = 3;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE);  
        }
        
        if((VIS72::VI::REL_CON_RES_1_KOHM == (relays & VIS72::VI::REL_CON_RES_1_KOHM)))
        {
            tableIndex = 4;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE);
        }
        
        if((VIS72::VI::REL_CON_RES_10_KOHM == (relays & VIS72::VI::REL_CON_RES_10_KOHM)))
        {
            tableIndex = 5;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE);  
        }
        
        if((VIS72::VI::REL_CON_RES_100_KOHM == (relays & VIS72::VI::REL_CON_RES_100_KOHM)))
        {
            tableIndex = 6;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE);    
        }
        
        if((VIS72::VI::REL_CON_RES_500_KOHM == (relays & VIS72::VI::REL_CON_RES_500_KOHM)))
        {
            tableIndex = 7;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE); 
        }
        
        if((VIS72::VI::REL_CON_CAP == (relays & VIS72::VI::REL_CON_CAP)))
        {
            tableIndex = 8;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE); 
        }
        
        if((VIS72::VI::REL_CON_RES_0A_LO == (relays & VIS72::VI::REL_CON_RES_0A_LO)))
        {
            tableIndex = 9;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE);  
        }
        
        if((VIS72::VI::REL_CON_RES_0A_HI == (relays & VIS72::VI::REL_CON_RES_0A_HI)))
        {
            tableIndex = 10;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE);  
        }
        
        if((VIS72::VI::REL_CON_GRP1_SNS == (relays & VIS72::VI::REL_CON_GRP1_SNS)))
        {
            tableIndex = 11;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE); 
        }
        
        if((VIS72::VI::REL_CON_GRP2_SNS == (relays & VIS72::VI::REL_CON_GRP2_SNS)))
        {
            tableIndex = 12;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE);  
        }
        
        if((VIS72::VI::REL_CON_GRP3_SNS == (relays & VIS72::VI::REL_CON_GRP3_SNS)))
        {
            tableIndex = 13;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE); 
        }
        
        if((VIS72::VI::REL_CON_CAL_SNS == (relays & VIS72::VI::REL_CON_CAL_SNS)))
        {
            tableIndex = 14;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE);         
        }
        
        if((VIS72::VI::REL_CON_GRD_GND == (relays & VIS72::VI::REL_CON_GRD_GND)))
        {
            tableIndex = 15;
            reldata[0] = calrel_lookup[tableIndex][calsegment];
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_SPI, &reldata[0], D_SIZE);         
        }
        
        // connect the instrument to to board (CPIN)
        reldata[0] = 0;
        if((VIS72::VI::REL_CON_BHF_SHF == (relays & VIS72::VI::REL_CON_BHF_SHF)))
        {
            reldata[0] |= VIS72::VI::I_CALREL_CPIN_CON_BHF_SHF;
        }
        if((VIS72::VI::REL_CON_BHS_SHS == (relays & VIS72::VI::REL_CON_BHS_SHS)))
        {
            reldata[0] |= VIS72::VI::I_CALREL_CPIN_CON_BHS_SHS;
        }
        if((VIS72::VI::REL_CON_BLF_SLF == (relays & VIS72::VI::REL_CON_BLF_SLF)))
        {
            reldata[0] |= VIS72::VI::I_CALREL_CPIN_CON_BLF_SLF;
        }
        if((VIS72::VI::REL_CON_BLS_SLS == (relays & VIS72::VI::REL_CON_BLS_SLS)))
        {
            reldata[0] |= VIS72::VI::I_CALREL_CPIN_CON_BLS_SLS;
        }
        if((VIS72::VI::REL_CON_BHG_SHG == (relays & VIS72::VI::REL_CON_BHG_SHG)))
        {
            reldata[0] |= VIS72::VI::I_CALREL_CPIN_CON_BHG_SHG;
        }
        if(0 != reldata[0])
        {
            calrel.write(hwc, (int)VIS72::VI::I_CALREL_ADDR_CPIN, &reldata[0], D_SIZE);     
        }
    }
}

bool VIS72_VI_SUPPORT::isPowerOverload(const utl_IPinML& pins)
{
    return isPowerOverload(pins.GetFilteredTesterBusResource());
}

bool VIS72_VI_SUPPORT::isPowerOverload(const LTXC::Core::Resource& rsrc)
{
    LTXC::Core::HWContext hwc;
    bool retval = false;

    for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
        // Push resource into the context for access. 
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, *segItr); 
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*segItr); // Assure HWC references our instrument. 
        LTXC::Core::RegisterBus &regBus((*segItr).getRegisterBus());   
        
        LTXC::Core::HwStatus::ItemPtr errors(regBus.getStatusItem("HAWK_POWER_OVERLOAD_LATCHED").get()); 
        retval |= errors->isSet();
    }
    
    return retval;
}
