#pragma once

///////////////////////////////////////////////////////
//
///////////////////////////////////////////////////////

#include "UnisonDriver.h"

////////////////////////////////////////////////////////////////////////////////
// GDT
namespace AT1x_MTX
{
class MTX_GDT_Instrument: public UTL_GDT_INSTRUMENT
{
public:

    MTX_GDT_Instrument(UTL_PROPERTY_MANAGER const &propMgr, int hwType);
    int Initialize();
    void InitializeSpecific(void);

protected:
    void GetProperties(PinML const &pins);  // Updates the GDT properties from the hardware.
    void CheckProperties(PinM const &pin);  // Checks for interrelated GDT properties upon user interaction.
    void ApplyProperties(PinM const &pin);  // Updates the hardware from the GDT properties.
    void DoOperation(PinML const &pins, int operation);  // Executes a GDT operation.

private:
    UTL_PROPERTY_MANAGER const &propMgr;

    void SetEditable(int prop_id, const PinML& pins, const BoolM& state);
    void SetEditable(int prop_id, const PinML& pins, const BoolM1D& state);
    void SetEditable(int prop_id, int pinIdx, int siteNum, bool state);

    void UpdateConnectionSwitchSetup(PinML const &pins);
    void UpdateMatrixSwitchSetup(PinML const &pins);
    void ApplyMatrixSwitchSetup(PinM const &pin);

};

}
