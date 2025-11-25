#include "MeasureHardware.h"
#include "RedDragonWdsp.h"

#include "dev/UnisonErrors.h"

namespace UTL {
    namespace APPS {

MeasureHardware::MeasureHardware()
{
    
}

MeasureHardware::~MeasureHardware()
{
}

void MeasureHardware::Cleanup()
{
    RF.DeleteSetup(m_setup);
}

void MeasureHardware::SetSetupName(const StringS &SetupName)
{
    m_setup = SetupName;
}


FloatS MeasureHardware::GetIfFrequency() const
{
    return m_ifFrequency;
}

FloatS MeasureHardware::GetSampleRate() const
{
    return m_sampleRate;
}

IntS MeasureHardware::GetDecimation() const
{
    return m_decimation;
}

void MeasureHardware::SetIfFrequency(const FloatS IfFreq)
{
    m_ifFrequency = IfFreq;
}

void MeasureHardware::SetSampleRate(const FloatS SampleRate)
{
    m_sampleRate = SampleRate;
}

void MeasureHardware::SetDecimation(const IntS Decimation)
{
    m_decimation = Decimation;
}

void MeasureHardware::SetMeasurePort(const PinM MeasurePort)
{
    m_measurePort = MeasurePort;
}

PinM MeasureHardware::GetMeasurePort() const
{
    return m_measurePort;
}

void MeasureHardware::SetAverages(const UnsignedS &Averages)
{
    m_averages = Averages;
}

UnsignedS MeasureHardware::GetAverages()
{
    return m_averages;
}


std::unique_ptr<MeasureHardware> MeasureFactory()
{
    return std::move(std::unique_ptr<MeasureHardware>(new RedDragonWdsp));
}

std::unique_ptr<MeasureHardware> MeasureFactory(const PinM &measurePin)
{
    IntM slotNum = measurePin.GetSlotNumber();
    BoolS isValid;
    StringS1D hardwareNames = SYS.GetHardwareType(slotNum[*ActiveSites.Begin()], isValid);
    //rf types can be determined by first name in the list
    StringS hardwareType = hardwareNames[0];

    //verify all pins are the same hardware type 
    for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si){
        StringS1D hardwareNamesPerSite = SYS.GetHardwareType(slotNum[*si], isValid);
        
        if(hardwareNamesPerSite[0] != hardwareType){
            UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                          "Cannot use a different instrument for sites in the same pin", 
                          measurePin, 
                          NO_SITES, 
                          StringS("IQ_CAL"),
                          __FILE__, __LINE__);
        }
    }
    
    if(hardwareType != "RED_DRAGON" && hardwareType != "UDC" && hardwareType != "PORTEXP"){
        UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                          "IQ cal not supported for this instrument",
                          measurePin, 
                          NO_SITES, 
                          StringS(hardwareType),
                          __FILE__, __LINE__);
    }

    return std::move(std::unique_ptr<MeasureHardware>(new RedDragonWdsp));
}

    }; //APPS
}; //UTL