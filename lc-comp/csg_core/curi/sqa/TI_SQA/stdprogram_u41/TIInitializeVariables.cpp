
#include <Unison.h>
BoolS TIClearRestartFlow();

BoolS SetMeasureValue (const StringS Par1, const BasicVar Val1)
{
    Parameter p1 = (Par1);
    if (p1.Valid()) return (p1.SetMeasureValue (Val1));
    return (false);
}

BoolS TIInitializeVariables ()
{
    BoolS TRUE = true;
    BoolS FALSE = false;
    PinML AllPins = "ALLPINS";
    
    SetMeasureValue ("TIScreenPrint", FALSE);
    SetMeasureValue ("TIDebug", FALSE);
    SetMeasureValue ("TIZSetupInProgress", FALSE);
    SetMeasureValue ("TIZSetupPins", AllPins);
    SetMeasureValue ("TIBoardCheckResult", TRUE);
    SetMeasureValue ("TIMiniDiagsResult", TRUE);
    SetMeasureValue ("TICheckMiniDiagPins", TRUE);
    SetMeasureValue ("MINIDIAGPINS", AllPins);
    TIClearRestartFlow();
    SetMeasureValue ("TICLOEnable", FALSE);

    return (true);
}
