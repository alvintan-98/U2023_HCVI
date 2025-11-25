#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include "unit_test/UnitTestDebug.h"

using namespace LTXC::UT_DEBUG;

TEST(SPR185721)
{
    PrintTestName(); 
  
    PinML pinGroup = "PIN_ALL";
    PinML pin1 = "pin1";

    VI.ForceV(pinGroup, 0.0, 2.0);
    VERBOSE(CHECK_CLOSE(0.0, VI.GetForceV(pinGroup), 1.0E-9));
    VERBOSE(CHECK_CLOSE(2.0, VI.GetForceVRange(pinGroup), 1.0E-9));

    VI.SetMeasureVRange(pinGroup, 2.0);
    VERBOSE(CHECK_CLOSE(2.0, VI.GetMeasureVRange(pinGroup), 1.0E-9));

    VI.SetMeasureIRange(pinGroup, 3.0E-2);
    VERBOSE(CHECK_CLOSE(3.0E-2, VI.GetMeasureIRange(pinGroup), 1.0E-9));

    VI.SetClampsI(PinML(pinGroup), 4.0E-3, -3.0E-3);
    VERBOSE(CHECK_CLOSE(4.0E-3, VI.GetClampImax(pinGroup), 1.0E-9));
    VERBOSE(CHECK_CLOSE(-3.0E-3, VI.GetClampImin(pinGroup), 1.0E-9));

    VI.SetClampsV(PinML(pinGroup), 1.5, 0.5);
    VERBOSE(CHECK_CLOSE(1.5, VI.GetClampVmax(pinGroup), 1.0E-9));
    VERBOSE(CHECK_CLOSE(0.5, VI.GetClampVmin(pinGroup), 1.0E-9));

    TIME.Wait(1.0E-3);
    VI.ForceV(pin1, 1.0, 6.0);
    VI.SetMeasureVRange(pin1, 6.0);

    // Check the settings are changed correctly.
    VERBOSE(CHECK_CLOSE(1.0, VI.GetForceV(pin1), 1.0E-9));
    VERBOSE(CHECK_CLOSE(6.0, VI.GetForceVRange(pin1), 1.0E-9));
    VERBOSE(CHECK_CLOSE(6.0, VI.GetMeasureVRange(pin1), 1.0E-9));

    // Check the settings of other pins are retained.
    VERBOSE(CHECK_CLOSE(0.0, VI.GetForceV(pinGroup - pin1), 1.0E-9));
    VERBOSE(CHECK_CLOSE(2.0, VI.GetForceVRange(pinGroup - pin1), 1.0E-9));
    VERBOSE(CHECK_CLOSE(2.0, VI.GetMeasureVRange(pinGroup - pin1), 1.0E-9));
    VERBOSE(CHECK_CLOSE(3.0E-2, VI.GetMeasureIRange(pinGroup), 1.0E-9));
    VERBOSE(CHECK_CLOSE(4.0E-3, VI.GetClampImax(pinGroup), 1.0E-9));
    VERBOSE(CHECK_CLOSE(-3.0E-3, VI.GetClampImin(pinGroup), 1.0E-9));
    VERBOSE(CHECK_CLOSE(1.5, VI.GetClampVmax(pinGroup), 1.0E-9));
    VERBOSE(CHECK_CLOSE(0.5, VI.GetClampVmin(pinGroup), 1.0E-9));
}
