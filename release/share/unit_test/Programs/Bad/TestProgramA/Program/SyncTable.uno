Unison:SyntaxRevision1909.3;

__SyncTable SyncTableEverythingIsSameInOther_AB {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:NoConnect"; __Type = SyncType:; }
        __SyncType = __Expression { __String = "SyncType:NoConnect"; __Type = SyncType:; }
        __SourcePin = __Expression { }
        __DestinationPins = __Expression { __String = "P16"; __Type = PIN; }
        __GlobalFlag = __True;
        __GlobalFlag = __True;
        __GroupID = "A";
        __GroupID = "A";
    }
    __SyncRow Sync2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "P20"; __Type = PIN; }
        __SourcePin = __Expression { __String = "P20"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "P21"; __Type = PIN; }
    }
    __SyncRow Sync3 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "P30"; __Type = PIN; }
    }
}
__SyncTable SyncTableNonExistingInOther_B {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "P01"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "P01"; __Type = PIN; }
        __GlobalFlag = __True;
        __GroupID = "A";
    }
    __SyncRow Sync2 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __Type = PIN; }
        __GlobalFlag = __True;
        __GroupID = "A";
    }
    __SyncRow Sync10 {
        __SyncType = __Expression { __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "P04"; __Type = PIN; }
        __GlobalFlag = __True;
        __GroupID = "B";
    }
    __SyncRow Sync3 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "P03"; __Type = PIN; }
        __GlobalFlag = __True;
        __GroupID = "A";
    }
    __SyncRow Sync20 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "P05"; __Type = PIN; }
        __GlobalFlag = __True;
        __GroupID = "B";
    }
}
