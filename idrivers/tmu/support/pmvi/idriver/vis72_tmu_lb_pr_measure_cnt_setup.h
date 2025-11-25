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

#pragma once
#include "UnisonDriver.h"
#include "dev/UTLDriverSupport.h"

//Forward Declaration
class VIS72_TMU_PR_MEASURE_TYPE;
class VIS72_TMU_PR_READ_GATE_TIME;
class VIS72_TMU_PR_DIGITAL_FREQ_COUNT;
class VIS72_TMU_PR_START;

class VIS72_TMU_PR_MEASURE_COUNT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_TMU_PR_MEASURE_COUNT_SETUP (TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_TMU_MEASURE_COUNT_STRUCT& st = static_cast<const UTL_TMU_MEASURE_COUNT_STRUCT&>(value);
        return ValidateTask(st.Task);
    }

    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    void setPropertiesAndCriteria(VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, VIS72_TMU_PR_READ_GATE_TIME* prVis72TmuGateTime, VIS72_TMU_PR_DIGITAL_FREQ_COUNT* prVis72TmuPulseCount,
                                  VIS72_TMU_PR_START* prVis72TmuStart);

private:
    void Wait(const utl_IPinML& pins);
    bool ValidateTask(UTL_TMU_MEASURE_FREQUENCY_BY_COUNT_TASK task) const;
    void SetupCriteria();    

    UTL_SERIALIZE_CRITERIA m_Criteria;
    enum CRITERIA_ID_FRQ // Frequency Count
    {
        CRITERIA_ID_FRC_MEASURE_TYPE,
        CRITERIA_ID_FRC_GATE_TIME
    };
    
    VIS72_TMU_PR_MEASURE_TYPE* PrVis72TmuMeasureType;
    VIS72_TMU_PR_READ_GATE_TIME* PrVis72TmuGateTime;
    VIS72_TMU_PR_DIGITAL_FREQ_COUNT* PrVis72TmuPulseCount;
    VIS72_TMU_PR_START* PrVis72TmuStart;
};

