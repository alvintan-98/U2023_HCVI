Unison-UDS:SyntaxRevision6.310000;


__OperatorVariable FactoryMode {
    __Comment = "TRUE = Enable tests that require equipment only available in the factory.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ExpandedDatalog {
    __Comment = "TRUE = Expands Datalog to include diagnostic information.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}


__SyncTable FirstBrickSyncTable14 {
    __SyncRow SyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7"; __Type = PIN; }
    }
    __SyncRow SyncRef2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT2"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7"; __Type = PIN; }
    }
    __SyncRow SyncRef3 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT3"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7"; __Type = PIN; }
    }
    __SyncRow SyncRef4 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT4"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7"; __Type = PIN; }
    }
}

__SyncTable SecondBrickSyncTable14 {
    __SyncRow SyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
    __SyncRow SyncRef2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT2"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
    __SyncRow SyncRef3 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT3"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
    __SyncRow SyncRef4 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT4"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
}

__SyncTable FirstBrickSyncTable58 {
    __SyncRow SyncRef5 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT5"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7"; __Type = PIN; }
    }
    __SyncRow SyncRef6 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT6"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7"; __Type = PIN; }
    }
    __SyncRow SyncRef7 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT7"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7"; __Type = PIN; }
    }
    __SyncRow SyncRef8 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT8"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7"; __Type = PIN; }
    }
}

__SyncTable SecondBrickSyncTable58 {
    __SyncRow SyncRef5 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT5"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
    __SyncRow SyncRef6 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT6"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
    __SyncRow SyncRef7 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT7"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
    __SyncRow SyncRef8 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT8"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
}

__SyncTable TwoBrickSyncTable14 {
    __SyncRow SyncRef1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT1"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7+RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
    __SyncRow SyncRef2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT2"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7+RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
    __SyncRow SyncRef3 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT3"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7+RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
    __SyncRow SyncRef4 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT4"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7+RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
}

__SyncTable TwoBrickSyncTable58 {
    __SyncRow SyncRef5 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT5"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7+RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
    __SyncRow SyncRef6 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT6"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7+RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
    __SyncRow SyncRef7 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT7"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7+RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
    __SyncRow SyncRef8 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SYSTRIGOUT8"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7+RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8"; __Type = PIN; }
    }
}

