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

#include "UTLTmuSupport.h"

//Forward Declaration
class VIS72_TMU_PR_MEASURE_TYPE;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TMU GDT Class
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
class VIS72_TMU_GDT_Instrument : public UTL_GDT_INSTRUMENT
{

public:
    VIS72_TMU_GDT_Instrument( int hw_type );
    ~VIS72_TMU_GDT_Instrument(){}

protected:
    //Updates GDT properties from hardware.
    virtual void GetProperties (const UTL::PinML& pins);

    //Checks for interrelated GDT properties upon user interaction.
    virtual void CheckProperties (const UTL::PinM&  pin){}

    //Updates the hardware from the GDT properties.
    virtual void ApplyProperties (const UTL::PinM&  pin);

    //Executes a GDT operation.
    virtual void DoOperation (const UTL::PinML& pins, int operationId);

public:
    //Initializes the GDT properties.
    int     Initialize      ( void );
    //Loads the enumerations and the panel XMLs.
    void    InitializeSpecific( void );
    //
    void setProperties(VIS72_TMU_PR_MEASURE_TYPE* prVis72TmuMeasureType, UTL_PROPERTY* prVis72TmuPulseCount, UTL_PROPERTY* prVis72TmuGateTime);

private:
    UTL_GDT_PROPERTY* PrGDT_START_THRESHOLD;
    UTL_GDT_PROPERTY* PrGDT_STOP_THRESHOLD;
    UTL_GDT_PROPERTY* PrGDT_RESULT;
    UTL_GDT_PROPERTY* PrGDT_SIMVALUE;
    UTL_GDT_PROPERTY* PrGDT_SIMVALUE_CMP;
    
    VIS72_TMU_PR_MEASURE_TYPE* PrVis72TmuMeasureType;
    UTL_PROPERTY* PrVis72TmuPulseCount;
    UTL_PROPERTY* PrVis72TmuGateTime;    

    enum VIS72_TMU_GDT_PR
    {
        VIS72_TMU_GDT_PR_IRANGE = UTL::TMU_GDT_PR_NUMBER + 1,
        VIS72_TMU_GDT_PR_IRANGE_RELAY,
        VIS72_TMU_GDT_PR_VRANGE,
        VIS72_TMU_GDT_PR_VRANGE_RELAY,
        VIS72_TMU_GDT_PR_REFPIN_RELAY,
        VIS72_TMU_GDT_PR_START_RELAY,
        VIS72_TMU_GDT_PR_STOP_RELAY,
        VIS72_TMU_GDT_PR_READ_CMP_STATE,
        VIS72_TMU_GDT_PR_SIM_VALUE,
        VIS72_TMU_GDT_PR_SIM_VALUE_CMP,
        VIS72_TMU_GDT_PR_LED_TIMEOUT
    };
    
    enum VIS72_TMU_GDT_OP
    {
        VIS72_TMU_GDT_OP_READ_STATE = UTL::TMU_GDT_OP_NUMBER + 1
    };
};