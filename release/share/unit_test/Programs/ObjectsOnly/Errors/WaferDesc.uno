Unison:SyntaxRevision1909.3;

__WaferDescriptor DoubleWafer {
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // DO NOT DOUBLE UP ON __Expression Types as it causes utlrt to crash!!!
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    Diameter = __Expression { __String = "8"; __Type = ANY_REAL; }
    DieXLength = __Expression { __String = "4"; }
    DieYLength = __Expression { __String = "2"; }
    NumberOfXDie = __Expression { __String = "44"; __Type = INTEGER; }
    NumberOfYDie = __Expression { __String = "23"; __Type = INTEGER; }
    OriginLocation = "UpperLeft";
    OriginLocation = "UpperRight";
    SubstrateType = "Strip";
    SubstrateType = "Wafer";
    Orientation = Left;
    Orientation = Left;
    Indicator = Flat;
    Indicator = Flat;
    NumberOfDie = 16;
    NumberOfDie = 16;
    XCoord1stDie = 2;
    XCoord1stDie = 2;
    YCoord1stDie = 2;
    YCoord1stDie = 2;
    XPosition1stDie = 1;
    XPosition1stDie = 1;
    YPosition1stDie = 1;
    YPosition1stDie = 1;
    IncreasingXDirection = Left;
    IncreasingXDirection = Left;
    IncreasingYDirection = Top;
    IncreasingYDirection = Top;
    AutomaticSaveEnable = __Expression { __String = "FALSE"; }
    SaveDestination = "'${LTXHOME}/testers/${LTX_TESTER}/wafermaps/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}.xml'";
    SaveDestination = "'${LTXHOME}/testers/${LTX_TESTER}/wafermaps/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}.xml'";
}
__WaferDescriptor BadValues {
    OriginLocation = "UpperCut";
    SubstrateType = "WaferThinMint";
    Orientation = Freshman;
    Indicator = Mark;
    NumberOfDie = -16;
    IncreasingXDirection = Diagonal;
    IncreasingYDirection = Checkerboard;
}
// Bad field names cause hangs/crashes (ie putting something like 'ABadInt = 1;' in the object)
// even though rough inspection of existing AIO code looks like it should protect against it.