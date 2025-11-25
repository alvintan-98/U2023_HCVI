/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI GDT class header file                                          *
* 2014-04-11 NCO                                                          *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#pragma once

#include "UnisonDriver.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// GDT Class
//
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//forward declaration
class VIS72_VI_MEASURE_TYPE;

class VIS72_VI_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
public:

    VIS72_VI_GDT_Instrument( int hw_type );

    ~VIS72_VI_GDT_Instrument()
    { }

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
    void setProperties(VIS72_VI_MEASURE_TYPE* prMeasureType);

private:
    void GetProperties_Connection (const UTL::PinML& pins);
    void GetProperties_Force (const UTL::PinML& pins);
    void GetProperties_Measure (const UTL::PinML& pins);
    void GetProperties_Waveform (const UTL::PinML& pins);
    void GetProperties_Trigger (const UTL::PinML& pins);

    void ApplyProperties_Connection (const UTL::PinM&  pin);
    void ApplyProperties_Force (const UTL::PinM&  pin);
    void ApplyProperties_Measure (const UTL::PinM&  pin);
    void ApplyProperties_Waveform (const UTL::PinM&  pin);
    void ApplyProperties_Trigger (const UTL::PinM&  pin);

    VIS72_VI_MEASURE_TYPE* PrMeasureType;
};
