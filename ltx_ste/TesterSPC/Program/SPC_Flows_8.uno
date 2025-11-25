Unison:U1.0:S5.0;
__SubFlow MyFocusCal {
    __Node[0] =     FlowNode_  {
        __XCoord = (150,87);
        __Port[0] {
            UIFPort = 92;
        }
        __Port[1] {
            To = 1;
            UIFPort = 180;
        }
        UIFInfo = 271;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; __Type = INTEGER; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; __Type = INTEGER; }
        }
        TestId = "1000000";
        __Exec = SPCFocusCal;
    }
    __Node[1] =     FlowNode_  {
        __XCoord = (148,228);
        UIFInfo = 0;
        TestId = "";
        __Exec = Fail;
    }
    __Node[2] =     FlowNode_  {
        __XCoord = (26,96);
        __Port[0] {
            To = 1;
            UIFPort = 167;
        }
        __Port[1] {
            To = 0;
            UIFPort = 87;
        }
        UIFInfo = 0;
        __SpecPairs {
            ACSPEC = __Expression { }
            DCSPEC = __Expression { }
        }
        TestId = "7000000";
        __Exec = TestForPEC_HV_NoPrint;
    }
    StartState = 2;
}

__SubFlow MyInit {
    __Node[0] =     FlowNode_  {
        __XCoord = (273,51);
        __Port[0] {
            To = 1;
            UIFPort = 90;
        }
        UIFInfo = 270;
        TestId = "2000000";
        __Exec = DisplayHead;
    }
    __Node[1] =     FlowNode_  {
        __XCoord = (420,52);
        __Port[0] {
            UIFPort = 90;
        }
        UIFInfo = 270;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; }
        }
        TestId = "\'5\'";
        __Exec = ConnectUp;
    }
    __Node[2] =     FlowNode_  {
        __XCoord = (125,53);
        __Port[0] {
            UIFPort = 167;
        }
        __Port[1] {
            To = 0;
            UIFPort = 87;
        }
        UIFInfo = 0;
        TestId = "6000000";
        __Exec = TestForPEC_HV_NoPrint;
    }
    StartState = 2;
}

__SubFlow MyPowDn {
    __Node[0] =     FlowNode_  {
        __XCoord = (235,182);
        __Port[0] {
            To = 1;
            UIFPort = 90;
        }
        UIFInfo = 0;
        TestId = "3000000";
        __Exec = DisplayEnd;
    }
    __Node[1] =     FlowNode_  {
        __XCoord = (376,54);
        __Port[0] {
            UIFPort = 90;
        }
        UIFInfo = 270;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; }
        }
        TestId = "\'6\'";
        __Exec = UnConnect;
    }
    __Node[2] =     FlowNode_  {
        __XCoord = (100,55);
        __Port[0] {
            To = 1;
            UIFPort = 91;
        }
        __Port[1] {
            To = 0;
            UIFPort = 180;
        }
        UIFInfo = 0;
        TestId = "5000000";
        __Exec = TestForPEC_HV_NoPrint;
    }
    StartState = 2;
}

__SubFlow MyStartFlow {
    __Node[0] =     FlowNode_  {
        __XCoord = (606,194);
        __Port[0] {
            To = 7;
            UIFPort = 85;
        }
        __Port[1] {
            To = 7;
            UIFPort = 57;
        }
        UIFInfo = 0;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; }
        }
        TestId = "\'1\'";
        __Exec = MeasDriveEdges;
        EVO_Calibration = SPCFcaldata;
    }
    __Node[1] =     FlowNode_  {
        __XCoord = (489,252);
        UIFInfo = 357;
        TestId = "\'2\'";
        __Exec = Pass;
    }
    __Node[2] =     FlowNode_  {
        __XCoord = (191,199);
        UIFInfo = 2;
        TestId = "\'3\'";
        __Exec = Fail;
    }
    __Node[3] =     FlowNode_  {
        __XCoord = (808,193);
        __Port[0] {
            To = 5;
            UIFPort = 190;
        }
        __Port[1] {
            To = 5;
            UIFPort = 170;
        }
        UIFInfo = 1;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; }
        }
        TestId = "\'11\'";
        __Exec = MeasStrobeEdges;
        EVO_Calibration = SPCFcaldata;
    }
    __Node[4] =     FlowNode_  {
        __XCoord = (390,87);
        __Port[0] {
            To = 6;
            UIFPort = 55;
        }
        __Port[1] {
            To = 6;
            UIFPort = 88;
        }
        __Port[2] {
            To = 6;
            UIFPort = 121;
        }
        __Port[3] {
            To = 2;
            UIFPort = 207;
        }
        __Port[4] {
            To = 1;
            UIFPort = 155;
        }
        UIFInfo = 182;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; }
        }
        TestId = "\'12\'";
        __Exec = Control1;
    }
    __Node[5] =     FlowNode_  {
        __XCoord = (390,293);
        __Port[0] {
            To = 4;
            UIFPort = 358;
        }
        UIFInfo = 181;
        __SpecPairs {
            ACSPEC = __Expression { __String = "ACSPEC.EasyFunc"; }
            DCSPEC = __Expression { __String = "DCSPEC.FuncLev"; }
        }
        TestId = "\'13\'";
        __Exec = Control2;
    }
    __Node[6] =     FlowNode_  {
        __XCoord = (536,86);
        __Port[0] {
            To = 0;
            UIFPort = 183;
        }
        __Port[1] {
            To = 7;
            UIFPort = 89;
        }
        UIFInfo = 271;
        TestId = "2000000";
        __Exec = DNormSelect;
    }
    __Node[7] =     FlowNode_  {
        __XCoord = (730,87);
        __Port[0] {
            To = 3;
            UIFPort = 181;
        }
        __Port[1] {
            To = 5;
            UIFPort = 88;
        }
        UIFInfo = 271;
        TestId = "3000000";
        __Exec = CNormSelect;
    }
    __Node[8] =     FlowNode_  {
        __XCoord = (83,176);
        __Port[0] {
            To = 2;
            UIFPort = 20;
        }
        __Port[1] {
            To = 4;
            UIFPort = 181;
        }
        UIFInfo = 271;
        TestId = "4000000";
        __Exec = TestForPEC_HV;
    }
    StartState = 8;
    __Background {
        __String = "Abort if PECHV found";
        __Data = (0,0,18,102,0,0,22,0,0,6,0,0,1,0,0,0);
    }
}

