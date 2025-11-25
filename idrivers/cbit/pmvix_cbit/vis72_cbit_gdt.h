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


// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#pragma once
#include "dev/UTLCbitSupport.h"
/** @class VIS72_CBIT_GDT_Instrument
 *  @brief
*/
class VIS72_CBIT_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
public:
    VIS72_CBIT_GDT_Instrument( int hw_type )  : UTL_GDT_INSTRUMENT( "CBIT", hw_type ){}
    ~VIS72_CBIT_GDT_Instrument(){}

protected:
    //Updates GDT properties from hardware.
    virtual void GetProperties (const UTL::PinML& pins);

    //Checks for interrelated GDT properties upon user interaction.
    virtual void CheckProperties (const UTL::PinM&  pin){}

    //Updates the hardware from the GDT properties.
    virtual void ApplyProperties (const UTL::PinM&  pin);

    //Executes a GDT operation.
    virtual void DoOperation (const UTL::PinML& pins, int operationId){}

public:
    //Initializes the GDT properties.
    int     Initialize      ( void );
    //Loads the enumerations and the panel XMLs.
    virtual void    InitializeSpecific( void );
private:
    enum VIS72_CBIT_PR
    {
        VIS72_CBIT_GDT_PR_OUTPUT_RELAY = UTL::CBIT_GDT_PR_INPUT_STATUS + 1,
        VIS72_CBIT_GDT_PR_LB_RELAY,
    };
};
