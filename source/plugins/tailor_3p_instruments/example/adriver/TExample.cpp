#include "include/TExample.h" // Assure can compile standalone
#define UseIn3PDI 1
#include "dev/PinSupport.h"
#include "testerbus/hwaccess/HWContext.h"
#include "../config/SampleFpgaRegDefinition.h"
#include <iomanip>

using DeveloperXyz::TExample;

namespace {
    const int ADC_MEAS_DELAY = 50;  // ADC takes 50us to do a measurement

    const double DacLsb(0.0000124);  // 12.4uv Per lsb
    const double AdcLsb(0.0000062);  //  6.4uv Per lsb


    int dacConvertFloatToHw(double userValue) {
        return (userValue + (DacLsb*0.5)) / DacLsb; // Round up.
    }

    double dacConvertHwToFloat(int hwVal) {
        return hwVal * DacLsb;
    }

    double adcConvertHwToFloat(int hwVal) {
        return hwVal * AdcLsb;
    }

    // Define local Resource of our instrument type resources. 
    // This is required to filter all API transactions to our channels.
    LTXC::Core::Resource OurBoardRsrcs("PHX_TEXAMPLE");
}

TExample TEXAMPLE; // Our global instance that is reference by the TestProgram.

void TExample::ProgramDacValue(PinML const &pins, FloatM1D const &fVals)
{
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    ipins.FilterToTesterBusRsrc(OurBoardRsrcs); // Assure we only talk to our HW.
	if (ipins.GetFilteredTesterBusResource().empty()) {
        UTL_ReportError (UTL_ERR_INVALID_SETUP, "No TExample pins given.",
                         pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    utl_IPinMLIter   pinItr;
    utl_IRFloatM1DIter valItr(fVals, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); pinItr++) {
        reg.setResource(pinItr->GetTesterBusResourceItem());
        using namespace ExampleInstr_ABC::MY_FPGA; // Set our Register namespace
        reg.write(DAC_VF, dacConvertFloatToHw(*valItr));
        std::cout<<" Programmed: "<<pinItr->GetTesterBusResourceItem()<<" == "<<*valItr<<std::endl;
    }
    std::cout<<std::endl;
}

void TExample::ReadDacValue(PinML const &pins, FloatM1D &rVals)
{
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    ipins.FilterToTesterBusRsrc(OurBoardRsrcs); // Assure we only talk to our HW.
	if (ipins.GetFilteredTesterBusResource().empty()) {
        UTL_ReportError (UTL_ERR_INVALID_SETUP, "No TExample pins given.",
                         pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    utl_IPinMLIter   pinItr;
    utl_IRWFloatM1DIter valItr(rVals, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); pinItr++) {
        reg.setResource(pinItr->GetTesterBusResourceItem());
        using namespace ExampleInstr_ABC::MY_FPGA; // Set our Register namespace
        *valItr = dacConvertHwToFloat(reg.read(DAC_VF) & DAC_VF_VAL);
    }
}

void TExample::DoAdcMeas(PinML const &pins, FloatM1D &measVals)
{
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    ipins.FilterToTesterBusRsrc(OurBoardRsrcs); // Assure we only talk to our HW.
	if (ipins.GetFilteredTesterBusResource().empty()) {
        UTL_ReportError (UTL_ERR_INVALID_SETUP, "No TExample pins given.",
                         pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    utl_IPinMLIter   pinItr;
    utl_IRWFloatM1DIter valItr(measVals, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); pinItr++) {
        reg.setResource(pinItr->GetTesterBusResourceItem());
        using namespace ExampleInstr_ABC::MY_FPGA; // Set our Register namespace

        reg.write(ADC_MEAS, ADC_MEAS_KICK);
        reg.waitForTag(reg.getTag(ADC_MEAS_DELAY)); // Wait for ADC to complete measurement.
        *valItr = adcConvertHwToFloat(reg.read(ADC_MEAS) & ADC_MEAS_RSLT);

        std::cout<<" Measured: "<<pinItr->GetTesterBusResourceItem()<<" == "<<*valItr<<std::endl;
    }
    std::cout<<OurBoardRsrcs<<std::endl;
}
