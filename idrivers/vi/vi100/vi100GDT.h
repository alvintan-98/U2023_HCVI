#pragma once
/*************************************************************************\
* (c) Copyright 2021-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "UnisonDriver.h"
#include <boost/optional.hpp>
////////////////////////////////////////////////////////////////////////////////
//
class VI100_GDT_Helper;
class VI100_GDT_Instrument: public UTL_GDT_INSTRUMENT
{
    
    friend class VI100_GDT_Helper;
public:
    VI100_GDT_Instrument(UTL_PROPERTY_MANAGER const &viPropMgr, int hwType);

    virtual ~VI100_GDT_Instrument();

    int Initialize();                   // Initializes the GDT properties.
    virtual void InitializeSpecific();  // Loads the enumerations and the panel XMLs

protected:

    void GetProperties(PinML const &pins) override;  // Updates the GDT properties from the hardware.
    void CheckProperties(PinM const &pin) override;  // Checks for interrelated GDT properties upon user interaction.
    void ApplyProperties(PinM const &pin) override;  // Updates the hardware from the GDT properties.
    void DoOperation(PinML const &pins, int operation) override;  // Executes a GDT operation.    
    
    // Measure Panel
    void UpdateMeasurePanel(PinM const &pin, const int pinNo, const SITE siteNo, const int &numPins, const bool firstIteration);
    void UpdateSyncRefMeasureProperties(PinM const &pin, const int pinNo, const SITE siteNo);
    void UpdateMeasureResults(PinM const &pin, const int pinNo, const SITE siteNo);
    void UpdateDifferentialMeasurementProperties(PinM const &pin, const int pinNo, const SITE siteNo, const int &numPins, const bool firstIteration);
    void ApplyPropertiesMeasure(PinM const &pin);

    // Force Panel
    void UpdateForcePanel(PinM const &pin, const int pinNo, const SITE siteNo);
    void UpdateSyncRefSourceProperties(PinM const &pin, const int pinNo, const SITE siteNo);
    void UpdateWaveformProperties(PinM const &pin, const int pinNo, const SITE siteNo);
    void UpdateForceGeneralSection(PinM const &pin, const int pinNo, const SITE siteNo);
    void UpdateWaveformTriggerSelection(PinM const &pin, const int pinNo, const SITE siteNo);
    void UpdateForceBandwidthSection(PinM const &pin, const int pinNo, const SITE siteNo);
    void UpdateForceRailsSection(PinM const &pin, const int pinNo, const SITE siteNo);
    void ApplyPropertiesForce(PinM const &pin);
    void UpdateStaleLEDs(PinML const &pins);

    //Alarm
    void UpdateAlarmProperties(PinM const &pin, const int pinNo, const SITE siteNo, const IntM1D& alarmVal);
    void UpdateKelvinTestProperties(PinM const &pin, const int pinNo, const SITE siteNo);
    void ApplyPropertiesAlarm(PinM const &pin);
    void ApplyPropertiesTestKelvin(PinM const &pin);

    // Power Calculations
    void UpdateBoardPowerConsumption(PinM const &pin, const int pinNo, const SITE siteNo);
    void UpdateChannelPowerConsumption(PinM const &pin, const int pinNo, const SITE siteNo);

    // Sections common to both Measure and Force Panel
    void UpdateCommonSection(PinM const &pin, const int pinNo, const SITE siteNo);
    void UpdatePowerConsumptionProperties(PinM const &pin, const int pinNo, const SITE siteNo);
    void UpdateConnectionStateProperties(PinM const &pin, const int pinNo, const SITE siteNo);
    void ApplyPropertiesCommon(PinM const &pin);

private:
    enum SAMPLE_TYPE
    {
        SAMPLES_VOLTAGE = 0,
        SAMPLES_CURRENT = 1,
        SAMPLES_V_I     = 2,
        SAMPLES_VDIFF   = 3,
        SAMPLES_VDIFF_I = 4
    };
    UTL_PROPERTY_MANAGER const &viPropMgr;
    const bool propertyExistsAndHasNewValue(const int propertyId, PinM const &pin);
    void updatePowerMeasurement(const PinML &pins, const SITE site);
    void registerRefPinEnumProperties(PinML const &newPins);
    void setNumSamplesForSim(const PinM &pin, const SITE site, const bool reset = false);
    FloatM1D doMeasureSamples(const PinML &pins, const SITE site, const int slot, const SAMPLE_TYPE &sampleType, const uint &numSamples, const FloatM &simValue);
    void doMeasureStart(const PinML &pins, const SITE site, const int slot, const VIMeasureTypeS measureType, const VIMeasureModeS measureMode);
    void doReadMeasureAverage(const PinML &pins, const SITE site, FloatM1D &result);
    void getLastMeasure(PinM const &pin, const SITE site, FloatM1D &lastMV, FloatM1D &lastMI, FloatM1D &lastMVD);
    void doMeasImmed(const PinML &pins, const SITE site, const int slot, const std::string &name);
    void doKelvinTest(const PinML& pins, const SITE& site);
    typedef boost::optional<double> MEASURE_VALUE;
    void updateMeasurements(const PinM &pin, const SITE site, const MEASURE_VALUE voltageMeasurement, const MEASURE_VALUE currentMeasurement = boost::none, const MEASURE_VALUE vDiffMeasurement = boost::none);

    VI100_GDT_Helper &_helper;
    int _hwType;
    StringS _selectedWfName;
};
