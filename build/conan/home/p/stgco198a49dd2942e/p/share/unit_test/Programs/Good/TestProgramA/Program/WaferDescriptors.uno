Unison:SyntaxRevision1909.5;

__WaferDescriptor WaferMapDemo {
    Diameter = __Expression { __String = "152.40mMeter"; __Type = Meter; }
    DieXLength = __Expression { __String = "9.990mMeter"; }
    DieYLength = __Expression { __String = "9.998mMeter"; }
    Orientation = Left;
    Indicator = Flat;
    NumberOfDie = 182;
    XCoord1stDie = 126;
    YCoord1stDie = 121;
    XPosition1stDie = 8;
    IncreasingXDirection = Left;
    IncreasingYDirection = Bottom;
    SaveDestination = "'${LTXHOME}/testers/${LTX_TESTER}/wafermap/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}.xml'";
}


__WaferDescriptor WaferMapDemo2 {
    SubstrateType = Strip;
    Diameter = __Expression { __String = "152.40mMeter"; __Type = Meter; }
    DieXLength = __Expression { __String = "9.990mMeter"; }
    DieYLength = __Expression { __String = "9.998mMeter"; }
    Orientation = Right;
    Indicator = Notch;
    NumberOfDie = 182;
    XCoord1stDie = 126;
    YCoord1stDie = 121;
    XPosition1stDie = 8;
    IncreasingXDirection = Right;
    IncreasingYDirection = Top;
    SaveDestination = "'${LTXHOME}/testers/${LTX_TESTER}/wafermap/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}.xml'";
}


__WaferDescriptor WaferMapDemo3 {
    SubstrateType = Tray;
    Diameter = __Expression { __String = "152.40mMeter"; __Type = Meter; }
    DieXLength = __Expression { __String = "9.990mMeter"; }
    DieYLength = __Expression { __String = "9.998mMeter"; }
    Orientation = Top;
    Indicator = Notch;
    NumberOfDie = 182;
    XCoord1stDie = 126;
    YCoord1stDie = 121;
    XPosition1stDie = 8;
    IncreasingXDirection = Left;
    IncreasingYDirection = Bottom;
    SaveDestination = "'${LTXHOME}/testers/${LTX_TESTER}/wafermap/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}.xml'";
}


__WaferDescriptor WaferMapDemo4 {
    SubstrateType = Tray;
    Diameter = __Expression { __String = "152.40mMeter"; __Type = Meter; }
    DieXLength = __Expression { __String = "9.990mMeter"; }
    DieYLength = __Expression { __String = "9.998mMeter"; }
    Orientation = Bottom;
    Indicator = Notch;
    NumberOfDie = 182;
    XCoord1stDie = 126;
    YCoord1stDie = 121;
    XPosition1stDie = 8;
    IncreasingXDirection = Left;
    IncreasingYDirection = Bottom;
    SaveDestination = "'${LTXHOME}/testers/${LTX_TESTER}/wafermap/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}.xml'";
}
