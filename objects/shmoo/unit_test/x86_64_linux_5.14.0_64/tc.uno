Unison:SyntaxRevision7.000000;
__TestProg TestProg {
    __Flow = MainFlow;
    __AdapterBoard = EvenOdd_Generic;
}

__PinType pwt_in_pt {
    __Type = DigitalPin;
}
__PinType pwt_out_pt {
    __Type = DigitalPin;
}
__PinType pwt_bid_pt {
    __Type = DigitalPin;
}
__AdapterBoard EvenOdd_Generic {
	__Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_32; __SlotChannel[3] = @Slot0.DP_64; __SlotChannel[4] = @Slot1.DP_0; }
	}
	__Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_34; __SlotChannel[3] = @Slot0.DP_66; __SlotChannel[4] = @Slot1.DP_2; }
	}
	__Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_36; __SlotChannel[3] = @Slot0.DP_68; __SlotChannel[4] = @Slot1.DP_4; }
	}
	__Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_6; __SlotChannel[2] = @Slot0.DP_38; __SlotChannel[3] = @Slot0.DP_70; __SlotChannel[4] = @Slot1.DP_6; }
	}
	__Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_8; __SlotChannel[2] = @Slot0.DP_40; __SlotChannel[3] = @Slot0.DP_72; __SlotChannel[4] = @Slot1.DP_8; }
	}
	__Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_42; __SlotChannel[3] = @Slot0.DP_74; __SlotChannel[4] = @Slot1.DP_10; }
	}
	__Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_44; __SlotChannel[3] = @Slot0.DP_76; __SlotChannel[4] = @Slot1.DP_12; }
	}
	__Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_46; __SlotChannel[3] = @Slot0.DP_78; __SlotChannel[4] = @Slot1.DP_14; }
	}
	__Pin { __Name = P008; __Ppid = "8"; __XCoord = (0,8); __Shape = 16; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_33; __SlotChannel[3] = @Slot0.DP_65; __SlotChannel[4] = @Slot1.DP_1; }
	}
	__Pin { __Name = P009; __Ppid = "9"; __XCoord = (0,9); __Shape = 16; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_35; __SlotChannel[3] = @Slot0.DP_67; __SlotChannel[4] = @Slot1.DP_3; }
	}
	__Pin { __Name = P010; __Ppid = "10"; __XCoord = (0,10); __Shape = 16; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_5; __SlotChannel[2] = @Slot0.DP_37; __SlotChannel[3] = @Slot0.DP_69; __SlotChannel[4] = @Slot1.DP_5; }
	}
	__Pin { __Name = P011; __Ppid = "11"; __XCoord = (0,11); __Shape = 16; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_7; __SlotChannel[2] = @Slot0.DP_39; __SlotChannel[3] = @Slot0.DP_71; __SlotChannel[4] = @Slot1.DP_7; }
	}
	__Pin { __Name = P012; __Ppid = "12"; __XCoord = (0,12); __Shape = 16; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_9; __SlotChannel[2] = @Slot0.DP_41; __SlotChannel[3] = @Slot0.DP_73; __SlotChannel[4] = @Slot1.DP_9; }
	}
	__Pin { __Name = P013; __Ppid = "13"; __XCoord = (0,13); __Shape = 16; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_43; __SlotChannel[3] = @Slot0.DP_75; __SlotChannel[4] = @Slot1.DP_11; }
	}
	__Pin { __Name = P014; __Ppid = "14"; __XCoord = (0,14); __Shape = 16; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_45; __SlotChannel[3] = @Slot0.DP_77; __SlotChannel[4] = @Slot1.DP_13; }
	}
	__Pin { __Name = P015; __Ppid = "15"; __XCoord = (0,15); __Shape = 16; __PinType = pwt_in_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_47; __SlotChannel[3] = @Slot0.DP_79; __SlotChannel[4] = @Slot1.DP_15; }
	}
	__Pin { __Name = P016; __Ppid = "16"; __XCoord = (0,16); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_16; __SlotChannel[2] = @Slot0.DP_48; __SlotChannel[3] = @Slot0.DP_80; __SlotChannel[4] = @Slot1.DP_16; }
	}
	__Pin { __Name = P017; __Ppid = "17"; __XCoord = (0,17); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_18; __SlotChannel[2] = @Slot0.DP_50; __SlotChannel[3] = @Slot0.DP_82; __SlotChannel[4] = @Slot1.DP_18; }
	}
	__Pin { __Name = P018; __Ppid = "18"; __XCoord = (0,18); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_20; __SlotChannel[2] = @Slot0.DP_52; __SlotChannel[3] = @Slot0.DP_84; __SlotChannel[4] = @Slot1.DP_20; }
	}
	__Pin { __Name = P019; __Ppid = "19"; __XCoord = (0,19); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_22; __SlotChannel[2] = @Slot0.DP_54; __SlotChannel[3] = @Slot0.DP_86; __SlotChannel[4] = @Slot1.DP_22; }
	}
	__Pin { __Name = P020; __Ppid = "20"; __XCoord = (0,20); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_24; __SlotChannel[2] = @Slot0.DP_56; __SlotChannel[3] = @Slot0.DP_88; __SlotChannel[4] = @Slot1.DP_24; }
	}
	__Pin { __Name = P021; __Ppid = "21"; __XCoord = (0,21); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_26; __SlotChannel[2] = @Slot0.DP_58; __SlotChannel[3] = @Slot0.DP_90; __SlotChannel[4] = @Slot1.DP_26; }
	}
	__Pin { __Name = P022; __Ppid = "22"; __XCoord = (0,22); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_28; __SlotChannel[2] = @Slot0.DP_60; __SlotChannel[3] = @Slot0.DP_92; __SlotChannel[4] = @Slot1.DP_28; }
	}
	__Pin { __Name = P023; __Ppid = "23"; __XCoord = (0,23); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_30; __SlotChannel[2] = @Slot0.DP_62; __SlotChannel[3] = @Slot0.DP_94; __SlotChannel[4] = @Slot1.DP_30; }
	}
	__Pin { __Name = P024; __Ppid = "24"; __XCoord = (0,24); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_17; __SlotChannel[2] = @Slot0.DP_49; __SlotChannel[3] = @Slot0.DP_81; __SlotChannel[4] = @Slot1.DP_17; }
	}
	__Pin { __Name = P025; __Ppid = "25"; __XCoord = (0,25); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_19; __SlotChannel[2] = @Slot0.DP_51; __SlotChannel[3] = @Slot0.DP_83; __SlotChannel[4] = @Slot1.DP_19; }
	}
	__Pin { __Name = P026; __Ppid = "26"; __XCoord = (0,26); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_21; __SlotChannel[2] = @Slot0.DP_53; __SlotChannel[3] = @Slot0.DP_85; __SlotChannel[4] = @Slot1.DP_21; }
	}
	__Pin { __Name = P027; __Ppid = "27"; __XCoord = (0,27); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot0.DP_55; __SlotChannel[3] = @Slot0.DP_87; __SlotChannel[4] = @Slot1.DP_23; }
	}
	__Pin { __Name = P028; __Ppid = "28"; __XCoord = (0,28); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_25; __SlotChannel[2] = @Slot0.DP_57; __SlotChannel[3] = @Slot0.DP_89; __SlotChannel[4] = @Slot1.DP_25; }
	}
	__Pin { __Name = P029; __Ppid = "29"; __XCoord = (0,29); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_27; __SlotChannel[2] = @Slot0.DP_59; __SlotChannel[3] = @Slot0.DP_91; __SlotChannel[4] = @Slot1.DP_27; }
	}
	__Pin { __Name = P030; __Ppid = "30"; __XCoord = (0,30); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_29; __SlotChannel[2] = @Slot0.DP_61; __SlotChannel[3] = @Slot0.DP_93; __SlotChannel[4] = @Slot1.DP_29; }
	}
	__Pin { __Name = P031; __Ppid = "31"; __XCoord = (0,31); __Shape = 16; __PinType = pwt_bid_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_31; __SlotChannel[2] = @Slot0.DP_63; __SlotChannel[3] = @Slot0.DP_95; __SlotChannel[4] = @Slot1.DP_31; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}
__PinGroup AllOuts {
	__Group = __Expression { __String = "P000+P001+P002+P003+P004+P005+P006+P007"; }
}
__PinGroup AllIns {
	__Group = __Expression { __String = "P008+P009+P010+P011+P012+P013+P014+P015"; }
}
__PinGroup AllBids {
	__Group = __Expression { __String = "P016+P017+P018+P019+P020+P021+P022+P023+P024+P025+P026+P027+P028+P029+P030+P031"; }
}
__PinGroup AllPins {
	__Group = __Expression { __String = "AllOuts+AllIns+AllBids"; }
}
__PinGroup EvenPins {
	__Group = __Expression { __String = "P000+P002+P004+P006+P008+P010+P012+P014+P016+P018+P020+P022+P024+P026+P028+P030"; }
}
__PinGroup OddPins {
	__Group = __Expression { __String = "P001+P003+P005+P007+P009+P011+P013+P015+P017+P019+P021+P023+P025+P027+P029+P031"; }
}
__PinGroup ThreePins {
	__Group = __Expression { __String = "P000+P002+P004"; }
}
__Spec DCSpec {
    __Category DCCat1 {
        force = "100uA";
        vil = "0V";
        vih = "3V";
        vol = "1V";
        voh = "2V";
        iol = "4mA";
        ioh = "-4mA";
        vref = "vil+(vih-vil) * 0.5";
        vtt = "vil+(vih-vil) * 1.0";
        vol_vtt = "((vtt - vil) * 0.5) + (((vtt - vil) * 0.5) * 0.5)";
        voh_vtt = "((vtt - vil) * 0.5) + (((vtt - vil) * 0.5) * 0.5)";
        vtmp = "((vtt - vil) * 0.5) + (((vtt - vil) * 0.5) * 0.25)";
        fi1.Min = "fi1.Typ - ((fi1.Typ * 0.02) - 80nA)";
        fi1.Typ = "2mA ";
        fi1.Max = "fi1.Typ + ((fi1.Typ * 0.02) + 80nA)";
        fi2.Min = "fi2.Typ - ((fi2.Typ * 0.02) - 80nA)";
        fi2.Typ = "2mA";
        fi2.Max = "fi2.Typ + ((fi2.Typ * 0.02) + 80nA)";
        fi3.Min = "fi3.Typ - ((fi3.Typ * 0.02) - 80nA)";
        fi3.Typ = "1mA";
        fi3.Max = "fi3.Typ + ((fi3.Typ * 0.02) + 80nA)";
        fi4.Min = "fi4.Typ - ((fi4.Typ * 0.02) - 80nA)";
        fi4.Typ = "1mA";
        fi4.Max = "fi4.Typ + ((fi4.Typ * 0.02) + 80nA)";
        fi5.Min = "fi5.Typ - ((fi5.Typ * 0.02) - 80nA)";
        fi5.Typ = "100uA";
        fi5.Max = "fi5.Typ + ((fi5.Typ * 0.02) + 80nA)";
        fi6.Min = "fi6.Typ - ((fi6.Typ * 0.02) - 80nA)";
        fi6.Typ = "100uA";
        fi6.Max = "fi6.Typ + ((fi6.Typ * 0.02) + 80nA)";
        fi7.Min = "fi7.Typ - ((fi7.Typ * 0.02) - 80nA)";
        fi7.Typ = "10uA";
        fi7.Max = "fi7.Typ + ((fi7.Typ * 0.02) + 80nA)";
        fi8.Min = "fi8.Typ - ((fi8.Typ * 0.02) - 80nA)";
        fi8.Typ = "10uA";
        fi8.Max = "fi8.Typ + ((fi8.Typ * 0.02) + 80nA)";
        rlv1 = "31.25Ohm";
        rlv2 = "125Ohm";
        rlv3 = "500Ohm";
        rlv4 = "1950Ohm";
        rlv5 = "7810Ohm";
        rlv6 = "31.25KOhm";
        rlv7 = "125KOhm";
        rlv8 = "500KOhm";
        vm1.Min = "((vref + (fi1.Min * (rlv1 + path_r))) - 25mV - 15mV) * gmin";
        vm1.Typ = "vref + (fi1 * (rlv1 + path_r))";
        vm1.Max = "((vref + (fi1.Max * (rlv1 + path_r))) + 25mV + 15mV) * gmax";
        vm2.Min = "((vref + (fi2.Min * (rlv2 + path_r))) - 25mV - 15mV) * gmin";
        vm2.Typ = "vref + (fi2 * (rlv2 + path_r))";
        vm2.Max = "((vref + (fi2.Max * (rlv2 + path_r))) + 25mV + 15mV) * gmax";
        vm3.Min = "((vref + (fi3.Min * (rlv3 + path_r))) - 25mV - 15mV) * gmin";
        vm3.Typ = "vref + (fi3 * (rlv3 + path_r))";
        vm3.Max = "((vref + (fi3.Max * (rlv3 + path_r))) + 25mV + 15mV) * gmax";
        vm4.Min = "((vref + (fi4.Min * (rlv4 + path_r))) - 25mV - 15mV) * gmin";
        vm4.Typ = "vref + (fi4 * (rlv4 + path_r))";
        vm4.Max = "((vref + (fi4.Max * (rlv4 + path_r))) + 25mV + 15mV) * gmax";
        vm5.Min = "((vref + (fi5.Min * (rlv5 + path_r))) - 25mV - 15mV) * gmin";
        vm5.Typ = "vref + (fi5 * (rlv5 + path_r))";
        vm5.Max = "((vref + (fi5.Max * (rlv5 + path_r))) + 25mV + 15mV) * gmax";
        vm6.Min = "((vref + (fi6.Min * (rlv6 + path_r))) - 25mV - 15mV) * gmin";
        vm6.Typ = "vref + (fi6 * (rlv6 + path_r))";
        vm6.Max = "((vref + (fi6.Max * (rlv6 + path_r))) + 25mV + 15mV) * gmax";
        vm7.Min = "((vref + (fi7.Min * (rlv7 + path_r))) - 25mV - 15mV) * gmin";
        vm7.Typ = "vref + (fi7 * (rlv7 + path_r))";
        vm7.Max = "((vref + (fi7.Max * (rlv7 + path_r))) + 25mV + 15mV) * gmax";
        vm8.Min = "((vref + (fi8.Min * (rlv8 + path_r))) - 25mV - 15mV) * gmin";
        vm8.Typ = "vref + (fi8 * (rlv8 + path_r))";
        vm8.Max = "((vref + (fi8.Max * (rlv8 + path_r))) + 25mV + 15mV) * gmax";
        gmin = "0.90";
        gmax = "1.10";
        path_r = "3.5Ohm * 2";
        vstart = "0V";
        vstop = "3V";
    }
    __ParamGlobals {
            force { __Type = A; }
            vil { __Type = V; }
            vih { __Type = V; }
            vol { __Type = V; }
            voh { __Type = V; }
            iol { __Type = A; }
            ioh { __Type = A; }
            vref { __Type = V; }
            vtt { __Type = V; }
            vol_vtt { __Type = V; }
            voh_vtt { __Type = V; }
            vtmp { __Type = V; }
            fi1 { __Type = A; }
            fi2 { __Type = A; }
            fi3 { __Type = A; }
            fi4 { __Type = A; }
            fi5 { __Type = A; }
            fi6 { __Type = A; }
            fi7 { __Type = A; }
            fi8 { __Type = A; }
            rlv1 { __Type = Ohm; }
            rlv2 { __Type = Ohm; }
            rlv3 { __Type = Ohm; }
            rlv4 { __Type = Ohm; }
            rlv5 { __Type = Ohm; }
            rlv6 { __Type = Ohm; }
            rlv7 { __Type = Ohm; }
            rlv8 { __Type = Ohm; }
            vm1 { __Type = V; }
            vm2 { __Type = V; }
            vm3 { __Type = V; }
            vm4 { __Type = V; }
            vm5 { __Type = V; }
            vm6 { __Type = V; }
            vm7 { __Type = V; }
            vm8 { __Type = V; }
            gmin { __Type = SCALAR; }
            gmax { __Type = SCALAR; }
            path_r { __Type = Ohm; }
            vstart { __Type = V; }
            vstop { __Type = V; }
    }
}
__Mask DCMask {
    force = Typ;
    vil = Typ;
    vih = Typ;
    vol = Typ;
    voh = Typ;
    iol = Typ;
    ioh = Typ;
    vref = Typ;
    vtt = Typ;
    vol_vtt = Typ;
    voh_vtt = Typ;
    vtmp = Typ;
    fi1 = Typ;
    fi2 = Typ;
    fi3 = Typ;
    fi4 = Typ;
    fi5 = Typ;
    fi6 = Typ;
    fi7 = Typ;
    fi8 = Typ;
    rlv1 = Typ;
    rlv2 = Typ;
    rlv3 = Typ;
    rlv4 = Typ;
    rlv5 = Typ;
    rlv6 = Typ;
    rlv7 = Typ;
    rlv8 = Typ;
    vm1 = Typ;
    vm2 = Typ;
    vm3 = Typ;
    vm4 = Typ;
    vm5 = Typ;
    vm6 = Typ;
    vm7 = Typ;
    vm8 = Typ;
    gmin = Typ;
    gmax = Typ;
    path_r = Typ;
    vstart = Typ;
    vstop = Typ;
}
__SubFlow StartFlow {
    __TestGroup Continuity {
        __XCoord = (22,21);
        __Port[0] {
            __PortPosition = 72;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "10000000";
        __Exec = __Test {
            __Entry[0] = AllLevelsZero;
            __Entry[1] = ExecEntry;
            __Exit[0] = ExecExit;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = AllPinsContinuity;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = MyDCTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ShowPresetArgs = __Expression { __String = "FALSE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    OverridePatternFails = __Expression { __String = "FALSE"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    PresetLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    PresetPatternMinorID = __Expression { __String = "10"; }
                    TestLimitSource = __Expression { __String = "DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "0"; }
                    LowLimit = __Expression { __String = "-910mV"; }
                    HighLimit = __Expression { __String = "-100mV"; }
                    MeasurementDelay = __Expression { __String = "500us"; }
                    MethodOfTest = __Expression { __String = "MEASURE_METHOD:MEASURE_PARALLEL"; }
                    MakeBeforeBreakRelays = __Expression { __String = "VI_CONNECT_SEQUENCE:VI_MAKE_BEFORE_BREAK"; }
                    OptimizationMethod = __Expression { __String = "OPTIMIZATION_METHOD:OPTIMIZE_FOR_SPEED"; }
                    TestPins = __Expression { __String = "AllPins"; }
                    ForceValue = __Expression { __String = "-100uA"; }
                    ForceRange = __Expression { __String = "-100uA"; }
                    MeasureRange = __Expression { __String = "1V"; }
                    LowClamp = __Expression { __String = "-1.5V"; }
                    HighClamp = __Expression { __String = "1.5V"; }
                    MeasurementAverages = __Expression { __String = "1"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    SimulatedPerPinMeasurements = __Expression { __String = "mean(Continuity.AllPinsContinuity.LowLimit,Continuity.AllPinsContinuity.HighLimit)"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
            __Block[1] = {
                __Title = EvenContinuity;
                __WrapCells = __True;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = MyDCTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ShowPresetArgs = __Expression { __String = "FALSE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    OverridePatternFails = __Expression { __String = "FALSE"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    PresetLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    PresetPatternMinorID = __Expression { __String = "30"; }
                    TestLimitSource = __Expression { __String = "DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "20"; }
                    LowLimit = __Expression { __String = "100mV"; }
                    HighLimit = __Expression { __String = "910mV"; }
                    MeasurementDelay = __Expression { __String = "500us"; }
                    MethodOfTest = __Expression { __String = "MEASURE_METHOD:MEASURE_PARALLEL"; }
                    MakeBeforeBreakRelays = __Expression { __String = "VI_CONNECT_SEQUENCE:VI_MAKE_BEFORE_BREAK"; }
                    OptimizationMethod = __Expression { __String = "OPTIMIZATION_METHOD:OPTIMIZE_FOR_SPEED"; }
                    TestPins = __Expression { __String = "EvenPins"; }
                    ForceValue = __Expression { __String = "force"; }
                    ForceRange = __Expression { __String = "100uA"; }
                    MeasureRange = __Expression { __String = "1V"; }
                    LowClamp = __Expression { __String = "-.1V"; }
                    HighClamp = __Expression { __String = "1.5V"; }
                    MeasurementAverages = __Expression { __String = "1"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    SimulatedPerPinMeasurements = __Expression { __String = "mean(Continuity.EvenContinuity.LowLimit,Continuity.EvenContinuity.HighLimit)"; }
                    CharacterizationEnable = __Expression { __String = "TRUE"; }
                    CharacterizationObject = __Expression { __String = "&Shmoo2"; }
                }
            }
            __Block[2] = {
                __Title = OddContinuity;
                __WrapCells = __True;
                __TestMethod {
                    __Name = MyDCTest;
                    ShowAdditionalArgs = __Expression { __String = "TRUE"; }
                    ShowPresetArgs = __Expression { __String = "FALSE"; }
                    DisableDatalog = __Expression { __String = "FALSE"; }
                    ExecuteSitesSerially = __Expression { __String = "FALSE"; }
                    OverridePatternFails = __Expression { __String = "FALSE"; }
                    DisablePatternDatalog = __Expression { __String = "FALSE"; }
                    PresetLimitSource = __Expression { __String = "LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    PresetPatternMinorID = __Expression { __String = "50"; }
                    TestLimitSource = __Expression { __String = "DC_LIMITS_TYPE_ENUM:USE_LOCAL_LIMITS"; }
                    MinorID = __Expression { __String = "40"; }
                    LowLimit = __Expression { __String = "100mV"; }
                    HighLimit = __Expression { __String = "900mV"; }
                    MeasurementDelay = __Expression { __String = "500us"; }
                    MethodOfTest = __Expression { __String = "MEASURE_METHOD:MEASURE_SERIAL"; }
                    MakeBeforeBreakRelays = __Expression { __String = "VI_CONNECT_SEQUENCE:VI_MAKE_BEFORE_BREAK"; }
                    OptimizationMethod = __Expression { __String = "OPTIMIZATION_METHOD:OPTIMIZE_FOR_SPEED"; }
                    TestPins = __Expression { __String = "OddPins"; }
                    ForceValue = __Expression { __String = "100uA"; }
                    ForceRange = __Expression { __String = "-100uA"; }
                    MeasureRange = __Expression { __String = "1V"; }
                    LowClamp = __Expression { __String = "-.1V"; }
                    HighClamp = __Expression { __String = "1.5V"; }
                    MeasurementAverages = __Expression { __String = "1"; }
                    SimulatedTestResult = __Expression { __String = "TM_RESULT:TM_PASS"; }
                    SimulatedPerPinMeasurements = __Expression { __String = "mean(Continuity.OddContinuity.LowLimit,Continuity.OddContinuity.HighLimit)"; }
                    CharacterizationEnable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __TestGroup EnablePrint {
        __XCoord = (400,100);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "50000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __TestMethod {
                    __Name = SetupPrint;
                    Enable = __Expression { __String = "TRUE"; }
                }
            }
        }
    }
    __TestGroup DisablePrint {
        __XCoord = (480,100);
        __Port[0] {
            __PortPosition = 260;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "51000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __TestMethod {
                    __Name = SetupPrint;
                    Enable = __Expression { __String = "FALSE"; }
                }
            }
        }
    }
    __TestGroup ExecFunc {
        __XCoord = (480,100);
        __Port[0] {
            __PortPosition = 360;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __TestID = "52000000";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block0;
                __TestMethod {
                    __Name = ExecFunction;
                    Param = __Expression { __String = "FuncLevels.Voh.OutPins"; }
                }
            }
        }
    }
    __Node FlowNode_119 {
        __XCoord = (459,184);
        __InputPosition = 0;
        __TestID = "";
        __PortSelect = "0";
        __PortNumber = 0;
    }
    __Node FlowNode_120 {
        __XCoord = (235,289);
        __InputPosition = 0;
        __TestID = "";
        __PortSelect = "0";
        __PortNumber = 1;
    }
    __StartNode = Continuity;
    __PortConnections {
        Continuity __Port[0] = FlowNode_119;
        Continuity __Port[1] = FlowNode_120;
    }
}
__SubFlow InitFlow {
    __TestGroup ConnectPins {
        __XCoord = (40,46);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "5000001";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __TestMethod {
                    __Name = ExecFlow;
                    FlowName = __Expression { __String = "'InitFlow'"; }
                }
            }
        }
    }
    __StartNode = ConnectPins;
}
__SubFlow PwrDownFlow {
    __TestGroup DisconnectPins {
        __XCoord = (52,61);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "6000001";
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = ExecFlow;
                    FlowName = __Expression { __String = "'PowerDownFlow'"; }
                }
            }
        }
    }
    __StartNode = DisconnectPins;
}
__Flow MainFlow {
    OnStart = StartFlow;
    OnPowerDown = PwrDownFlow;
    OnInitFlow = InitFlow;
}

__Flow TestGroupFlow {
    OnStart = TestGroupFlowOnStart;
    OnPowerDown = PwrDownFlow;
    OnInitFlow = InitFlow;
}
__SubFlow TestGroupFlowOnStart {
    __TestGroup TG_Test1 {
        __XCoord = (96,69);
        __Port[0] {
            __PortPosition = 84;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            SpecLevels = __Expression { __String = "SpecLevels.Cat1Levels"; __Type = INTEGER; }
            SpecTiming = __Expression { __String = "SpecTiming.Cat1Timing"; __Type = INTEGER; }
        }
        __TestID = "1000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Entry[1] = FuncLevels;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block5;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = UnderTest;
                }
            }
            __Block[1] = {
                __Title = Block4;
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = OverTest;
                }
            }
            __Block[2] = {
                __Title = Block2_1_1_1;
                __EnableExpression = __Expression { __String = "TRUE"; }
                __ContinueOnFail = __Expression { __String = "TRUE"; }
                __TestMethod {
                    __Name = Shmoo_Trial;
                }
            }
        }
    }

    __StartNode = TG_Test1;
}

__Shmoo voh_plot {
    __Axis = voh_axis;
    __TestSpace {
        __TestGroupEnable = __True;
        __TestGroup = TG_Test1;
        __ByPin = __True;
        __Algorithm = "SCAN";
    }
}

__Axis voh_axis {
    __NumberSteps = __Expression { __String = "20"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AllPins"; }
        __Start = __Expression { __String = "3V"; }
        __Stop = __Expression { __String = "4V"; }
        __SendTo "voh";
    }
}


__Levels FuncLevels {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = InPins;
    	__Group = __Expression { __String = "AllIns"; }
    	Vil = __Expression { __String = "vil"; }
    	Vih = __Expression { __String = "vih"; }
    	Vol = __Expression { __String = "vol"; }
    	Voh = __Expression { __String = "voh"; }
    }
    __Column[1] {
    	__LevelsColumnType = __DigitalType;
    	__Title = OutPins;
    	__Group = __Expression { __String = "AllOuts"; }
    	Vol = __Expression { __String = "vol"; }
    	Voh = __Expression { __String = "voh"; }
    	Iol = __Expression { __String = "iol"; }
    	Ioh = __Expression { __String = "ioh"; }
    	Vref = __Expression { __String = "vref"; }
    }
    __Column[2] {
    	__LevelsColumnType = __DigitalType;
    	__Title = BidPins;
    	__Group = __Expression { __String = "AllBids"; }
    	Vil = __Expression { __String = "vil"; }
    	Vih = __Expression { __String = "vih"; }
    	Vol = __Expression { __String = "vol"; }
    	Voh = __Expression { __String = "voh"; }
    	Iol = __Expression { __String = "iol"; }
    	Ioh = __Expression { __String = "ioh"; }
    	Vref = __Expression { __String = "vref"; }
    }
}
__Levels AllLevelsZero {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = DigitalZero;
    	__Group = __Expression { __String = "AllPins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "300mV"; }
    	Vol = __Expression { __String = "0V"; }
    	Voh = __Expression { __String = "0V"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "0mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
__Axis Axis1 {
    __NumberSteps = __Expression { __String = "20"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AllPins"; }
        __Start = __Expression { __String = "10uA"; }
        __Stop = __Expression { __String = "100uA"; }
        __SendTo "force";
    }
}
__Axis Axis2 {
    __NumberSteps = __Expression { __String = "5"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AllOuts"; }
        __Start = __Expression { __String = "1V"; }
        __Stop = __Expression { __String = "4V"; }
        __SendTo "FuncLevels.Voh.OutPins";
    }
}
__Axis Axis3 {
    __NumberSteps = __Expression { __String = "4"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "ThreePins"; }
        __Start = __Expression { __String = "-100uA"; }
        __Stop = __Expression { __String = "200uA"; }
        __SendTo "force";
    }
}
__Axis Axis4 {
    __NumberSteps = __Expression { __String = "2"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "OddPins"; }
        __Start = __Expression { __String = "200mV"; }
        __Stop = __Expression { __String = "400mV"; }
        __SendTo "AllLevelsZero.Vih.DigitalZero";
    }
}
__Axis Axis5 {
    __NumberSteps = __Expression { __String = "2"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "0V"; }
        __Stop = __Expression { __String = "1V"; }
        __SendTo "AllLevelsZero.Voh.DigitalZero";
    }
}
__Axis Axis6 {
    __NumberSteps = __Expression { __String = "4"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "100mV"; }
        __Stop = __Expression { __String = "900mV"; }
        __SendTo "Continuity.OddContinuity.LowLimit";
    }
}
__Axis Axis7 {
    __NumberSteps = __Expression { __String = "4"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "ThreePins"; }
        __Start = __Expression { __String = "350mV"; }
        __Stop = __Expression { __String = "850mV"; }
        __SendTo "Continuity.EvenContinuity.HighLimit";
    }
}
__Axis Axis8 {
    __NumberSteps = __Expression { __String = "4"; }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "ThreePins"; }
        __Start = __Expression { __String = "350mV"; }
        __Stop = __Expression { __String = "850mV"; }
        __SendTo "Continuity.EvenContinuity.HighLimit";
    }
    __ExpressionVariance {
        __PinGroup = __Expression { __String = "AllPins"; }
        __Start = __Expression { __String = "350mV"; }
        __Stop = __Expression { __String = "850mV"; }
        __SendTo "Continuity.OddContinuity.HighLimit";
    }
}
__Axis AxisStart {
    __NumberSteps = __Expression { __String = "3"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "vstart"; }
        __Stop = __Expression { __String = "3V"; }
        __SendTo "vstart";
    }
}
__Axis AxisStop {
    __NumberSteps = __Expression { __String = "3"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "0V"; }
        __Stop = __Expression { __String = "vstop"; }
        __SendTo "vstop";
    }
}
__ExternalRef {
   __File = "shmoo.uno";
}
__FunctionCall ExecEntry {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'EntryObject'"; }
}
__FunctionCall ExecExit {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'ExitObject'"; }
}
__PatternSetup PatSetup {
}
