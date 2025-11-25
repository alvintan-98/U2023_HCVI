#pragma once

///////////////////////////////////////////////////////
//
///////////////////////////////////////////////////////

#include "UnisonDriver.h"

////////////////////////////////////////////////////////////////////////////////
// GDT
namespace AT1x_TMU
{
class TMU_GDT_Instrument: public UTL_GDT_INSTRUMENT//UTL_TMU_GDT_Instrument
{
public:

    TMU_GDT_Instrument(UTL_PROPERTY_MANAGER const &propMgr, int hwType);
    int Initialize();                       // Initializes the GDT properties.
    void InitializeSpecific(void);

protected:

    void GetProperties(PinML const &pins);  // Updates the GDT properties from the hardware.
    void CheckProperties(PinM const &pin);  // Checks for interrelated GDT properties upon user interaction.
    void ApplyProperties(PinM const &pin);  // Updates the hardware from the GDT properties.
    void DoOperation(PinML const &pins, int operation);  // Executes a GDT operation.

    void UpdateWaveformMeasureSetup(PinML const &pins);
    void UpdateLastMeasurement(PinML const &pins);
    void UpdateLevelSetup(PinML const &pins);
    void UpdateCursorMeasurement(PinML const &pins);
    void UpdateTriggerSetup(PinML const &pins);
    void UpdateConnectionSwitchSetup(PinML const &pins);
    
    void ApplyConnectionSwitchSetup(PinM const &pin);
    void ApplyWaveformMeasureSetup(PinM const &pin);
    void ApplyLevelSetup(PinM const &pin);
    void ApplyCursorMeasurement(PinM const &pin);
    void ApplyTriggerSetup(PinM const &pin);

    PinML PopulateWithdDifferentialPairs(PinML const &pins, Sites sites = ActiveSites);

private:
    UTL_PROPERTY_MANAGER const &propMgr;

    void SetEditable(int prop_id, const PinML&, const BoolM&);
    void SetEditable(int prop_id, const PinML&, const BoolM1D&);
    void SetEditable(int prop_id, int pinIdx, int siteNum, bool);
};

}
