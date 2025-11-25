#include "Unison.h"
#include "../include/TExample.h"
#include <sstream>
#include <fstream>

namespace {

}

TMResultM DoVStepCapture (PinML MeasPins, FloatS ForceV)
{   
    static const char *BPName1 = "BeforeTest";
    if (RunTime.BreakpointActive(BPName1)) {
        StringS UserStr = "Before CaptureStart \n";
        RunTime.Breakpoint(BPName1, UserStr);
    }

	FloatM1D forceValue(MeasPins.GetNumPins(), FloatM(ForceV));
    DeveloperXyz::TEXAMPLE.ProgramDacValue(MeasPins, forceValue);
	TIME.Wait(10e-3);

    static const char *BPName1a = "AfterSetup";
    if (RunTime.BreakpointActive(BPName1a)) {
        StringS UserStr = "After Setup, before sample start\n";
        RunTime.Breakpoint(BPName1a, UserStr);
    }

    FloatM1D results(MeasPins.GetNumPins(), -100.1203);
    DeveloperXyz::TEXAMPLE.DoAdcMeas(MeasPins, results);

	return TM_PASS;
}
