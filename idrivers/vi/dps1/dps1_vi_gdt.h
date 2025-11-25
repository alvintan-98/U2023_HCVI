/*******************************************************************\
* (c) Copyright 2016-2017, LTX-Credence Corporation                *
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

/** @class DPS1_VI_GDT_Instrument
 *  @brief
*/
class DPS1_VI_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
public:
    DPS1_VI_GDT_Instrument( UTL_PROPERTY_MANAGER const &viPropMgr, int hw_type )
      : UTL_GDT_INSTRUMENT( VI_GDT_NAME, hw_type ), viPropMgr(viPropMgr), isHwTypeDps16Compa(false) {}
    ~DPS1_VI_GDT_Instrument(){}

protected:
    //Updates GDT properties from hardware.
    virtual void GetProperties (const UTL::PinML& pins);

    //Checks for interrelated GDT properties upon user interaction.
    virtual void CheckProperties (const UTL::PinM&  pin);

    //Updates the hardware from the GDT properties.
    virtual void ApplyProperties (const UTL::PinM&  pin);

    //Executes a GDT operation.
    virtual void DoOperation (const UTL::PinML& pins, int operationId);

public:
    //Initializes the GDT properties.
    int     Initialize      ( void );

    //Loads the enumerations and the panel XMLs.
    virtual void    InitializeSpecific( void );

private:
    UTL_PROPERTY_MANAGER const &viPropMgr;
    bool isHwTypeDps16Compa;
};
