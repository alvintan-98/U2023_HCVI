/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file (Model support properties)         *
* 2013-11-28 ADo                                                          *
\*************************************************************************/
#pragma once

#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLDriverSupport.h"
#include "utl_PinML.h"
//lint -esym(1712, VIS72_VI_PT_INTR)

// forward declarartion
class VIS72_VI_ADMIN;
class VIS72_VI_ACCURACY;
class VIS72_VI_CONFIG_V;
class VIS72_VI_CONFIG_I;
class VIS72_VI_FORCE_TYPE;
class VIS72_VI_MODEL_FORCE_TYPE;
class VIS72_VI_ICLAMP_MIN;
class VIS72_VI_ICLAMP_MAX;
class VIS72_VI_VFORCE_RANGE;
class VIS72_VI_IFORCE_RANGE;
class VIS72_VI_IFORCE;
class VIS72_VI_MEASURE_VRANGE;
class VIS72_VI_MEASURE_VRANGE_ADC;
class VIS72_VI_MEASURE_VRANGE_PVM;
class VIS72_VI_MEASURE_IRANGE;
class VIS72_VI_MODEL_MEASI_RANGE;
class VIS72_VI_PR_FORCE_MODE;
class VIS72_VI_PT_INTR : public VI_PIN_TYPE_INTERPRETER
{
    public:
        VIS72_VI_PT_INTR(UTL_DRIVER* parent_driver, int hw_type, VIS72_VI_ADMIN* pAdmin);
        virtual void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
        void setPropertiesAndCriteria(UTL_PROPERTY*                   prConnectPath,
                                      UTL_PROPERTY*                   prGateState,
                                      VIS72_VI_PR_FORCE_MODE*         prForceMode,
                                      UTL_PROPERTY*                   prNumSlaves,
                                      UTL_PROPERTY*                   prCompensationVCLoad,
                                      UTL_PROPERTY*                   prCompensationVType,
                                      VIS72_VI_CONFIG_V*              prConfigV,
                                      VIS72_VI_CONFIG_I*              prConfigI,
                                      VIS72_VI_FORCE_TYPE*            prForceType,
                                      VIS72_VI_MODEL_FORCE_TYPE*      prModelForceType,
                                      VIS72_VI_ICLAMP_MIN*            prIClampMin,
                                      VIS72_VI_ICLAMP_MAX*            prIClampMax,
                                      VIS72_VI_VFORCE_RANGE*          prVForceRange,
                                      VIS72_VI_IFORCE_RANGE*          prIForceRange,
                                      VIS72_VI_IFORCE*                prIForce,
                                      VIS72_VI_ACCURACY*              prVIAccuracy,
                                      VIS72_VI_MEASURE_VRANGE*        prMeasureVRange,
                                      VIS72_VI_MEASURE_VRANGE_ADC*    prMeasureVRangeADC,
                                      VIS72_VI_MEASURE_VRANGE_PVM*    prMeasureVRangePVM,
                                      VIS72_VI_MEASURE_IRANGE*        prMeasureIRange,
                                      VIS72_VI_MODEL_MEASI_RANGE*     prModelMeasureIRange);
    private:
        UTL_SERIALIZE_CRITERIA          m_Criteria;          //Criteria object
        VIS72_VI_ADMIN*                 m_pAdmin;            //pointer to admin
        VIS72_VI_ADMIN*                 GetAdmin();
        UTL_PROPERTY*                   PrConnectPath;
        UTL_PROPERTY*                   PrGateState;
        VIS72_VI_PR_FORCE_MODE*         PrForceMode;
        UTL_PROPERTY*                   PrNumSlaves;
        UTL_PROPERTY*                   PrCompensationVCLoad;
        UTL_PROPERTY*                   PrCompensationVType;
        VIS72_VI_CONFIG_V*              PrConfigV;
        VIS72_VI_CONFIG_I*              PrConfigI;
        VIS72_VI_FORCE_TYPE*            PrForceType;
        VIS72_VI_MODEL_FORCE_TYPE*      PrModelForceType;
        VIS72_VI_ICLAMP_MIN*            PrIClampMin;
        VIS72_VI_ICLAMP_MAX*            PrIClampMax;
        VIS72_VI_VFORCE_RANGE*          PrVForceRange;
        VIS72_VI_IFORCE_RANGE*          PrIForceRange;
        VIS72_VI_IFORCE*                PrIForce;
        VIS72_VI_ACCURACY*              PrVIAccuracy;
        VIS72_VI_MEASURE_VRANGE*        PrMeasureVRange;
        VIS72_VI_MEASURE_VRANGE_ADC*    PrMeasureVRangeADC;
        VIS72_VI_MEASURE_VRANGE_PVM*    PrMeasureVRangePVM;
        VIS72_VI_MEASURE_IRANGE*        PrMeasureIRange;
        VIS72_VI_MODEL_MEASI_RANGE*     PrModelMeasureIRange;


        enum CRITERIA_ID_MODEL_SETUP
        {
            CRITERIA_ID_MODEL_SETUP_NUM_SLAVES,    // Number of slaves connected
            CRITERIA_ID_MODEL_SETUP_NUM_SLAVES_CACHE,    // old Number of slaves connected
            CRITERIA_ID_MODEL_SETUP_CONNECT_PATH,  // VI_TO_DUT or VI_DISCONNECTED
            CRITERIA_ID_MODEL_SETUP_GATE_STATE,     // Gate state
            CRITERIA_ID_MODEL_SETUP_FORCE_MODE,    // The used force mode
            CRITERIA_ID_MODEL_SETUP_CONFIG_V,      // new max voltage for channel
            CRITERIA_ID_MODEL_SETUP_CONFIG_I,      // new max current for channel
            CRITERIA_ID_MODEL_SETUP_COMP_CLOAD,    // Cload value
            CRITERIA_ID_MODEL_SETUP_COMP_TYPE,     // Bandwidth type
        };

        void initCriteria();
};
