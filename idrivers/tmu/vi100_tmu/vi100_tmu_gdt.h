/*******************************************************************\
* (c) Copyright 2024-, LTX-Credence Corporation                    *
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TMU GDT Class
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
class VI100_TMU_GDT_Instrument : public UTL_GDT_INSTRUMENT
{

public:
    VI100_TMU_GDT_Instrument(UTL_PROPERTY_MANAGER const &viPropMgr, int hwType);

    virtual ~VI100_TMU_GDT_Instrument();

    //Initializes the GDT properties.
    int     Initialize      ( void );
    //Loads the enumerations and the panel XMLs.
    void    InitializeSpecific( void );

protected:
    //Updates GDT properties from hardware.
    virtual void GetProperties (const UTL::PinML& pins);

    //Checks for interrelated GDT properties upon user interaction.
    virtual void CheckProperties (const UTL::PinM&  pin){}

    //Updates the hardware from the GDT properties.
    virtual void ApplyProperties (const UTL::PinM&  pin);

    //Executes a GDT operation.
    virtual void DoOperation (const UTL::PinML& pins, int operationId);

private:
    UTL_PROPERTY_MANAGER const &tmuPropMgr;
    int _hwType;

    UTL_GDT_PROPERTY* PrGDT_RESULT;
    UTL_GDT_PROPERTY* PrGDT_SIMVALUE;

    enum VI100_TMU_GDT_PR
    {
        VI100_TMU_GDT_PR_IRANGE = UTL::TMU_GDT_PR_NUMBER + 1,
        VI100_TMU_GDT_PR_VRANGE,
        VI100_TMU_GDT_PR_READ_CMP_STATE,
        VI100_TMU_GDT_PR_SIM_VALUE_CMP,
        VI100_TMU_GDT_PR_INVALID_MEASURE_VAL,
        VI100_TMU_GDT_PR_LED_OVERFLOW,
    };
    
    enum VI100_TMU_GDT_OP
    {
        VI100_TMU_GDT_OP_READ_STATE = UTL::TMU_GDT_OP_NUMBER + 1,
    };
};