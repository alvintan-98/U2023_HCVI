#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* AT1x VI GDT                                                            *
\*************************************************************************/

#include "UnisonDriver.h"
////////////////////////////////////////////////////////////////////////////////
//
class AT1x_GDT_Instrument: public UTL_GDT_INSTRUMENT
{
public:
    AT1x_GDT_Instrument(UTL_PROPERTY_MANAGER const &viPropMgr, int hwType);

    ~AT1x_GDT_Instrument()
    {
    }

    int Initialize();                   // Initializes the GDT properties.
    virtual void InitializeSpecific();  // Loads the enumerations and the panel XMLs

protected:

    void GetProperties(PinML const &pins);  // Updates the GDT properties from the hardware.
    void CheckProperties(PinM const &pin);  // Checks for interrelated GDT properties upon user interaction.
    void ApplyProperties(PinM const &pin);  // Updates the hardware from the GDT properties.
    void DoOperation(PinML const &pins, int operation);  // Executes a GDT operation.

    void UpdateLeakageResults(PinML const &pins);
    void UpdateForceRailsProperties(PinML const &pins);
    void UpdateMeasureResults(PinML const &pins);
    void UpdateSyncProperties(PinML const &pins);
    void UpdateSequenceTable(PinML const &pins);
    void UpdateSwitchProperties(PinML const &pins);
    void UpdateAlarmProperties(PinML const &pins);
    void UpdateTransientProperties(PinML const &pins);
    void UpdateSequenceProperties(PinML const &pins);

private:
    UTL_PROPERTY_MANAGER const &viPropMgr;
};
