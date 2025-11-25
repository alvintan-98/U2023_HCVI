#include <Unison.h>

TMResultM ExecuteFixtureCal(const PinML Pins, const StringS FileName, const BoolS LoadFromFile)
{
    TMResultM Res = DIGITAL.CalibrateFixture(Pins, FileName, LoadFromFile);
    return Res;
}

TMResultM ExecuteTimingCal(const PinML Pins, const StringS CalObjName, const BoolS LoadFromFile)
{
    TMResultM Res = DIGITAL.CalibrateTiming(Pins, CalObjName, LoadFromFile);
    return Res;
}
