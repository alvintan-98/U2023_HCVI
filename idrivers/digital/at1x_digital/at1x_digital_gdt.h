#pragma once

///////////////////////////////////////////////////////
//
///////////////////////////////////////////////////////

#include "UnisonDriver.h"

////////////////////////////////////////////////////////////////////////////////
// GDT
namespace AT1x_DIGITAL_GDT
{
char const DRIVER_NAME[] = "at1x_digital";

class DIGITAL_GDT_Instrument: public UTL_GDT_INSTRUMENT
{
public:

    DIGITAL_GDT_Instrument(UTL_PROPERTY_MANAGER const &propMgr, int hwType);
    int Initialize();                       // Initializes the GDT properties.

protected:

    void GetProperties(PinML const &pins);  // Updates the GDT properties from the hardware.
    void CheckProperties(PinM const &pin);  // Checks for interrelated GDT properties upon user interaction.
    void ApplyProperties(PinM const &pin);  // Updates the hardware from the GDT properties.
    void DoOperation(PinML const &pins, int operation);  // Executes a GDT operation.

private:
    UTL_PROPERTY_MANAGER const &propMgr;
    void SetEditable(int prop_id, const PinML&, const BoolM&);
    void SetEditable(int prop_id, const PinML&, const BoolM1D&);
    void SetEditable(int prop_id, int pinIdx, int siteNum, bool);
    void SetEditMode(int);

    void UpdateSwitchPropetries(PinML const &pins);
    IntM1D GetConnectPath(PinML pins);
    BoolM1D GetLinSwithState(PinML pins);
    BoolM1D GetCanSwithState(PinML pins);
    BoolM1D GetDigitalPassThroughtSwithState(PinML pins);

    BoolM1D GetLin500ohmSwithState(PinML pins);
    BoolM1D GetLin10nfSwithState(PinML pins);
    BoolM1D GetCan45ohmSwithState(PinML pins);
    BoolM1D GetCan60ohmSwithState(PinML pins);
    BoolM1D GetCan100pfSwithState(PinML pins);

    FloatM1D mkRlv(PinML pins);
    FloatM1D mkClv(PinML pins);
    IntM1D GetRlv(PinML pins);
    IntM1D GetClv(PinML pins);

};

}
