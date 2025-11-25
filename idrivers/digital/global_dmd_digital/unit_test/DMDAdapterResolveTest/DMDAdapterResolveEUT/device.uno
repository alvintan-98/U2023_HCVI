Unison:SyntaxRevision6.310000;

__PinType PinTypeDigital {
    __Type = DigitalPin;
}

__PinType PinTypeNull {
    __Type = NullPin;
}



__AdapterBoard AdapterBoard_NullPins {
    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeNull;
        __Connection[0] { }
    }

    __MaxSite = 8;
    __SyncToConfig = __True;
}



__AdapterBoard AdapterBoard_8Sites {

    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
	__SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_16; 
	__SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; 
	__SlotChannel[5] = @Slot1.DP_0;  __SlotChannel[6] = @Slot1.DP_16; 
	__SlotChannel[7] = @Slot1.DP_32; __SlotChannel[8] = @Slot1.DP_48; 
	}
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
	__SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_17; 
	__SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; 
	__SlotChannel[5] = @Slot1.DP_1;  __SlotChannel[6] = @Slot1.DP_17; 
	__SlotChannel[7] = @Slot1.DP_33; __SlotChannel[8] = @Slot1.DP_49; 
	}
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_18; 
	 __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; 
	 __SlotChannel[5] = @Slot1.DP_2;  __SlotChannel[6] = @Slot1.DP_18; 
	 __SlotChannel[7] = @Slot1.DP_34; __SlotChannel[8] = @Slot1.DP_50; 
	}
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_19; 
	 __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; 
	 __SlotChannel[5] = @Slot1.DP_3;  __SlotChannel[6] = @Slot1.DP_19; 
	 __SlotChannel[7] = @Slot1.DP_35; __SlotChannel[8] = @Slot1.DP_51; 
	}
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; 
	 __SlotChannel[3] = @Slot0.DP_36; __SlotChannel[4] = @Slot0.DP_52; 
	 __SlotChannel[5] = @Slot1.DP_4; __SlotChannel[6] = @Slot1.DP_20; 
	 __SlotChannel[7] = @Slot1.DP_36; __SlotChannel[8] = @Slot1.DP_52; 
	}
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_21; 
	 __SlotChannel[3] = @Slot0.DP_37; __SlotChannel[4] = @Slot0.DP_53; 
	 __SlotChannel[5] = @Slot1.DP_5;  __SlotChannel[6] = @Slot1.DP_21; 
	 __SlotChannel[7] = @Slot1.DP_37; __SlotChannel[8] = @Slot1.DP_53; 
	}
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_22; 
	 __SlotChannel[3] = @Slot0.DP_38; __SlotChannel[4] = @Slot0.DP_54; 
	 __SlotChannel[5] = @Slot1.DP_6;  __SlotChannel[6] = @Slot1.DP_22; 
	 __SlotChannel[7] = @Slot1.DP_38; __SlotChannel[8] = @Slot1.DP_54; 
	}
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_23; 
	 __SlotChannel[3] = @Slot0.DP_39; __SlotChannel[4] = @Slot0.DP_55; 
	 __SlotChannel[5] = @Slot1.DP_7;  __SlotChannel[6] = @Slot1.DP_23; 
	 __SlotChannel[7] = @Slot1.DP_39; __SlotChannel[8] = @Slot1.DP_55; 
	}
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_24; 
	 __SlotChannel[3] = @Slot0.DP_40; __SlotChannel[4] = @Slot0.DP_56; 
	 __SlotChannel[5] = @Slot1.DP_8;  __SlotChannel[6] = @Slot1.DP_24; 
	 __SlotChannel[7] = @Slot1.DP_40; __SlotChannel[8] = @Slot1.DP_56; 
	}
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_25; 
	 __SlotChannel[3] = @Slot0.DP_41; __SlotChannel[4] = @Slot0.DP_57; 
	 __SlotChannel[5] = @Slot1.DP_9;  __SlotChannel[6] = @Slot1.DP_25; 
	 __SlotChannel[7] = @Slot1.DP_41; __SlotChannel[8] = @Slot1.DP_57; 
	}
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; 
	 __SlotChannel[3] = @Slot0.DP_42; __SlotChannel[4] = @Slot0.DP_58; 
	 __SlotChannel[5] = @Slot1.DP_10; __SlotChannel[6] = @Slot1.DP_26; 
	 __SlotChannel[7] = @Slot1.DP_42; __SlotChannel[8] = @Slot1.DP_58; 
	}
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; 
	 __SlotChannel[3] = @Slot0.DP_43; __SlotChannel[4] = @Slot0.DP_59; 
	 __SlotChannel[5] = @Slot1.DP_11; __SlotChannel[6] = @Slot1.DP_27; 
	 __SlotChannel[7] = @Slot1.DP_43; __SlotChannel[8] = @Slot1.DP_59; 
	}
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; 
	 __SlotChannel[3] = @Slot0.DP_44; __SlotChannel[4] = @Slot0.DP_60; 
	 __SlotChannel[5] = @Slot1.DP_12; __SlotChannel[6] = @Slot1.DP_28; 
	 __SlotChannel[7] = @Slot1.DP_44; __SlotChannel[8] = @Slot1.DP_60; 
	}
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; 
	 __SlotChannel[3] = @Slot0.DP_45; __SlotChannel[4] = @Slot0.DP_61; 
	 __SlotChannel[5] = @Slot1.DP_13; __SlotChannel[6] = @Slot1.DP_29; 
	 __SlotChannel[7] = @Slot1.DP_45; __SlotChannel[8] = @Slot1.DP_61; 
	}
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; 
	 __SlotChannel[3] = @Slot0.DP_46; __SlotChannel[4] = @Slot0.DP_62; 
	 __SlotChannel[5] = @Slot1.DP_14; __SlotChannel[6] = @Slot1.DP_30; 
	 __SlotChannel[7] = @Slot1.DP_46; __SlotChannel[8] = @Slot1.DP_62; 
	}
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; 
	 __SlotChannel[3] = @Slot0.DP_47; __SlotChannel[4] = @Slot0.DP_63; 
	 __SlotChannel[5] = @Slot1.DP_15; __SlotChannel[6] = @Slot1.DP_31; 
	 __SlotChannel[7] = @Slot1.DP_47; __SlotChannel[8] = @Slot1.DP_63; 
	}
    }


    __MaxSite = 8;
    __SyncToConfig = __True;
}



__AdapterBoard AdapterBoard_8Sites_4Available {

    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
	__SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_16; 
	__SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; 
	__SlotChannel[5] = @Slot3.DP_0;  __SlotChannel[6] = @Slot3.DP_16; 
	__SlotChannel[7] = @Slot3.DP_32; __SlotChannel[8] = @Slot3.DP_48; 
	}
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
	__SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_17; 
	__SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; 
	__SlotChannel[5] = @Slot3.DP_1;  __SlotChannel[6] = @Slot3.DP_17; 
	__SlotChannel[7] = @Slot3.DP_33; __SlotChannel[8] = @Slot3.DP_49; 
	}
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_18; 
	 __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; 
	 __SlotChannel[5] = @Slot3.DP_2;  __SlotChannel[6] = @Slot3.DP_18; 
	 __SlotChannel[7] = @Slot3.DP_34; __SlotChannel[8] = @Slot3.DP_50; 
	}
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_19; 
	 __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; 
	 __SlotChannel[5] = @Slot3.DP_3;  __SlotChannel[6] = @Slot3.DP_19; 
	 __SlotChannel[7] = @Slot3.DP_35; __SlotChannel[8] = @Slot3.DP_51; 
	}
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; 
	 __SlotChannel[3] = @Slot0.DP_36; __SlotChannel[4] = @Slot0.DP_52; 
	 __SlotChannel[5] = @Slot3.DP_4; __SlotChannel[6] = @Slot3.DP_20; 
	 __SlotChannel[7] = @Slot3.DP_36; __SlotChannel[8] = @Slot3.DP_52; 
	}
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_21; 
	 __SlotChannel[3] = @Slot0.DP_37; __SlotChannel[4] = @Slot0.DP_53; 
	 __SlotChannel[5] = @Slot3.DP_5;  __SlotChannel[6] = @Slot3.DP_21; 
	 __SlotChannel[7] = @Slot3.DP_37; __SlotChannel[8] = @Slot3.DP_53; 
	}
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_22; 
	 __SlotChannel[3] = @Slot0.DP_38; __SlotChannel[4] = @Slot0.DP_54; 
	 __SlotChannel[5] = @Slot3.DP_6;  __SlotChannel[6] = @Slot3.DP_22; 
	 __SlotChannel[7] = @Slot3.DP_38; __SlotChannel[8] = @Slot3.DP_54; 
	}
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_23; 
	 __SlotChannel[3] = @Slot0.DP_39; __SlotChannel[4] = @Slot0.DP_55; 
	 __SlotChannel[5] = @Slot3.DP_7;  __SlotChannel[6] = @Slot3.DP_23; 
	 __SlotChannel[7] = @Slot3.DP_39; __SlotChannel[8] = @Slot3.DP_55; 
	}
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_24; 
	 __SlotChannel[3] = @Slot0.DP_40; __SlotChannel[4] = @Slot0.DP_56; 
	 __SlotChannel[5] = @Slot3.DP_8;  __SlotChannel[6] = @Slot3.DP_24; 
	 __SlotChannel[7] = @Slot3.DP_40; __SlotChannel[8] = @Slot3.DP_56; 
	}
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_25; 
	 __SlotChannel[3] = @Slot0.DP_41; __SlotChannel[4] = @Slot0.DP_57; 
	 __SlotChannel[5] = @Slot3.DP_9;  __SlotChannel[6] = @Slot3.DP_25; 
	 __SlotChannel[7] = @Slot3.DP_41; __SlotChannel[8] = @Slot3.DP_57; 
	}
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; 
	 __SlotChannel[3] = @Slot0.DP_42; __SlotChannel[4] = @Slot0.DP_58; 
	 __SlotChannel[5] = @Slot3.DP_10; __SlotChannel[6] = @Slot3.DP_26; 
	 __SlotChannel[7] = @Slot3.DP_42; __SlotChannel[8] = @Slot3.DP_58; 
	}
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; 
	 __SlotChannel[3] = @Slot0.DP_43; __SlotChannel[4] = @Slot0.DP_59; 
	 __SlotChannel[5] = @Slot3.DP_11; __SlotChannel[6] = @Slot3.DP_27; 
	 __SlotChannel[7] = @Slot3.DP_43; __SlotChannel[8] = @Slot3.DP_59; 
	}
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; 
	 __SlotChannel[3] = @Slot0.DP_44; __SlotChannel[4] = @Slot0.DP_60; 
	 __SlotChannel[5] = @Slot3.DP_12; __SlotChannel[6] = @Slot3.DP_28; 
	 __SlotChannel[7] = @Slot3.DP_44; __SlotChannel[8] = @Slot3.DP_60; 
	}
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; 
	 __SlotChannel[3] = @Slot0.DP_45; __SlotChannel[4] = @Slot0.DP_61; 
	 __SlotChannel[5] = @Slot3.DP_13; __SlotChannel[6] = @Slot3.DP_29; 
	 __SlotChannel[7] = @Slot3.DP_45; __SlotChannel[8] = @Slot3.DP_61; 
	}
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; 
	 __SlotChannel[3] = @Slot0.DP_46; __SlotChannel[4] = @Slot0.DP_62; 
	 __SlotChannel[5] = @Slot3.DP_14; __SlotChannel[6] = @Slot3.DP_30; 
	 __SlotChannel[7] = @Slot3.DP_46; __SlotChannel[8] = @Slot3.DP_62; 
	}
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; 
	 __SlotChannel[3] = @Slot0.DP_47; __SlotChannel[4] = @Slot0.DP_63; 
	 __SlotChannel[5] = @Slot3.DP_15; __SlotChannel[6] = @Slot3.DP_31; 
	 __SlotChannel[7] = @Slot3.DP_47; __SlotChannel[8] = @Slot3.DP_63; 
	}
    }


    __MaxSite = 8;
    __SyncToConfig = __True;
}


__AdapterBoard AdapterBoard_4Sites {

    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
	__SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_16; 
	__SlotChannel[3] = @Slot1.DP_32; __SlotChannel[4] = @Slot1.DP_48; 
	}
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
	__SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_17; 
	__SlotChannel[3] = @Slot1.DP_33; __SlotChannel[4] = @Slot1.DP_49; 
	}
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_18; 
	 __SlotChannel[3] = @Slot1.DP_34; __SlotChannel[4] = @Slot1.DP_50; 
	}
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_19; 
	 __SlotChannel[3] = @Slot1.DP_35; __SlotChannel[4] = @Slot1.DP_51; 
	}
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; 
	 __SlotChannel[3] = @Slot1.DP_36; __SlotChannel[4] = @Slot1.DP_52; 
	}
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_21; 
	 __SlotChannel[3] = @Slot1.DP_37; __SlotChannel[4] = @Slot1.DP_53; 
	}
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_22; 
	 __SlotChannel[3] = @Slot1.DP_38; __SlotChannel[4] = @Slot1.DP_54; 
	}
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_23; 
	 __SlotChannel[3] = @Slot1.DP_39; __SlotChannel[4] = @Slot1.DP_55; 
	}
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_24; 
	 __SlotChannel[3] = @Slot1.DP_40; __SlotChannel[4] = @Slot1.DP_56; 
	}
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_25; 
	 __SlotChannel[3] = @Slot1.DP_41; __SlotChannel[4] = @Slot1.DP_57; 
	}
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; 
	 __SlotChannel[3] = @Slot1.DP_42; __SlotChannel[4] = @Slot1.DP_58; 
	}
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; 
	 __SlotChannel[3] = @Slot1.DP_43; __SlotChannel[4] = @Slot1.DP_59; 
	}
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; 
	 __SlotChannel[3] = @Slot1.DP_44; __SlotChannel[4] = @Slot1.DP_60; 
	}
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; 
	 __SlotChannel[3] = @Slot1.DP_45; __SlotChannel[4] = @Slot1.DP_61; 
	}
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; 
	 __SlotChannel[3] = @Slot1.DP_46; __SlotChannel[4] = @Slot1.DP_62; 
	}
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; 
	 __SlotChannel[3] = @Slot1.DP_47; __SlotChannel[4] = @Slot1.DP_63; 
	}
    }

    __MaxSite = 4;
    __SyncToConfig = __True;
}


__AdapterBoard AdapterBoard_4Sites_S0 {

    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
	__SlotChannel[1] = @Slot0.DP_0;  __SlotChannel[2] = @Slot0.DP_16; 
	__SlotChannel[3] = @Slot0.DP_32; __SlotChannel[4] = @Slot0.DP_48; 
	}
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
	__SlotChannel[1] = @Slot0.DP_1;  __SlotChannel[2] = @Slot0.DP_17; 
	__SlotChannel[3] = @Slot0.DP_33; __SlotChannel[4] = @Slot0.DP_49; 
	}
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_2;  __SlotChannel[2] = @Slot0.DP_18; 
	 __SlotChannel[3] = @Slot0.DP_34; __SlotChannel[4] = @Slot0.DP_50; 
	}
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_3;  __SlotChannel[2] = @Slot0.DP_19; 
	 __SlotChannel[3] = @Slot0.DP_35; __SlotChannel[4] = @Slot0.DP_51; 
	}
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_20; 
	 __SlotChannel[3] = @Slot0.DP_36; __SlotChannel[4] = @Slot0.DP_52; 
	}
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_5;  __SlotChannel[2] = @Slot0.DP_21; 
	 __SlotChannel[3] = @Slot0.DP_37; __SlotChannel[4] = @Slot0.DP_53; 
	}
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_6;  __SlotChannel[2] = @Slot0.DP_22; 
	 __SlotChannel[3] = @Slot0.DP_38; __SlotChannel[4] = @Slot0.DP_54; 
	}
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_7;  __SlotChannel[2] = @Slot0.DP_23; 
	 __SlotChannel[3] = @Slot0.DP_39; __SlotChannel[4] = @Slot0.DP_55; 
	}
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_8;  __SlotChannel[2] = @Slot0.DP_24; 
	 __SlotChannel[3] = @Slot0.DP_40; __SlotChannel[4] = @Slot0.DP_56; 
	}
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_9;  __SlotChannel[2] = @Slot0.DP_25; 
	 __SlotChannel[3] = @Slot0.DP_41; __SlotChannel[4] = @Slot0.DP_57; 
	}
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_10; __SlotChannel[2] = @Slot0.DP_26; 
	 __SlotChannel[3] = @Slot0.DP_42; __SlotChannel[4] = @Slot0.DP_58; 
	}
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_11; __SlotChannel[2] = @Slot0.DP_27; 
	 __SlotChannel[3] = @Slot0.DP_43; __SlotChannel[4] = @Slot0.DP_59; 
	}
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_12; __SlotChannel[2] = @Slot0.DP_28; 
	 __SlotChannel[3] = @Slot0.DP_44; __SlotChannel[4] = @Slot0.DP_60; 
	}
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_13; __SlotChannel[2] = @Slot0.DP_29; 
	 __SlotChannel[3] = @Slot0.DP_45; __SlotChannel[4] = @Slot0.DP_61; 
	}
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_14; __SlotChannel[2] = @Slot0.DP_30; 
	 __SlotChannel[3] = @Slot0.DP_46; __SlotChannel[4] = @Slot0.DP_62; 
	}
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_15; __SlotChannel[2] = @Slot0.DP_31; 
	 __SlotChannel[3] = @Slot0.DP_47; __SlotChannel[4] = @Slot0.DP_63; 
	}
    }


    __MaxSite = 4;
    __SyncToConfig = __True;
}

__AdapterBoard AdapterBoard_4Sites_S1 {

    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
	__SlotChannel[1] = @Slot1.DP_0;  __SlotChannel[2] = @Slot1.DP_16; 
	__SlotChannel[3] = @Slot1.DP_32; __SlotChannel[4] = @Slot1.DP_48; 
	}
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
	__SlotChannel[1] = @Slot1.DP_1;  __SlotChannel[2] = @Slot1.DP_17; 
	__SlotChannel[3] = @Slot1.DP_33; __SlotChannel[4] = @Slot1.DP_49; 
	}
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_2;  __SlotChannel[2] = @Slot1.DP_18; 
	 __SlotChannel[3] = @Slot1.DP_34; __SlotChannel[4] = @Slot1.DP_50; 
	}
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_3;  __SlotChannel[2] = @Slot1.DP_19; 
	 __SlotChannel[3] = @Slot1.DP_35; __SlotChannel[4] = @Slot1.DP_51; 
	}
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_4; __SlotChannel[2] = @Slot1.DP_20; 
	 __SlotChannel[3] = @Slot1.DP_36; __SlotChannel[4] = @Slot1.DP_52; 
	}
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_5;  __SlotChannel[2] = @Slot1.DP_21; 
	 __SlotChannel[3] = @Slot1.DP_37; __SlotChannel[4] = @Slot1.DP_53; 
	}
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_6;  __SlotChannel[2] = @Slot1.DP_22; 
	 __SlotChannel[3] = @Slot1.DP_38; __SlotChannel[4] = @Slot1.DP_54; 
	}
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_7;  __SlotChannel[2] = @Slot1.DP_23; 
	 __SlotChannel[3] = @Slot1.DP_39; __SlotChannel[4] = @Slot1.DP_55; 
	}
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_8;  __SlotChannel[2] = @Slot1.DP_24; 
	 __SlotChannel[3] = @Slot1.DP_40; __SlotChannel[4] = @Slot1.DP_56; 
	}
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_9;  __SlotChannel[2] = @Slot1.DP_25; 
	 __SlotChannel[3] = @Slot1.DP_41; __SlotChannel[4] = @Slot1.DP_57; 
	}
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_10; __SlotChannel[2] = @Slot1.DP_26; 
	 __SlotChannel[3] = @Slot1.DP_42; __SlotChannel[4] = @Slot1.DP_58; 
	}
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_11; __SlotChannel[2] = @Slot1.DP_27; 
	 __SlotChannel[3] = @Slot1.DP_43; __SlotChannel[4] = @Slot1.DP_59; 
	}
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_12; __SlotChannel[2] = @Slot1.DP_28; 
	 __SlotChannel[3] = @Slot1.DP_44; __SlotChannel[4] = @Slot1.DP_60; 
	}
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_13; __SlotChannel[2] = @Slot1.DP_29; 
	 __SlotChannel[3] = @Slot1.DP_45; __SlotChannel[4] = @Slot1.DP_61; 
	}
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_14; __SlotChannel[2] = @Slot1.DP_30; 
	 __SlotChannel[3] = @Slot1.DP_46; __SlotChannel[4] = @Slot1.DP_62; 
	}
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot1.DP_15; __SlotChannel[2] = @Slot1.DP_31; 
	 __SlotChannel[3] = @Slot1.DP_47; __SlotChannel[4] = @Slot1.DP_63; 
	}
    }


    __MaxSite = 4;
    __SyncToConfig = __True;
}


__AdapterBoard AdapterBoard_1Site {

    __Pin { __Name = D0000; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
	__SlotChannel[1] = @Slot0.DP_0;
	}
    }
    __Pin { __Name = D0001; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" }; 
	__SlotChannel[1] = @Slot0.DP_1;
	}
    }
    __Pin { __Name = D0002; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_2;
	}
    }
    __Pin { __Name = D0003; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_3;
	}
    }
    __Pin { __Name = D0004; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_4;
	}
    }
    __Pin { __Name = D0005; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_5;
	}
    }
    __Pin { __Name = D0006; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_6;
	}
    }
    __Pin { __Name = D0007; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_7;
	}
    }
    __Pin { __Name = D0008; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_8;
	}
    }
    __Pin { __Name = D0009; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_9;
	}
    }
    __Pin { __Name = D0010; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_10;
	}
    }
    __Pin { __Name = D0011; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_11;
	}
    }
    __Pin { __Name = D0012; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_12;
	}
    }
    __Pin { __Name = D0013; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_13;
	}
    }
    __Pin { __Name = D0014; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_14;
	}
    }
    __Pin { __Name = D0015; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDigital; 
        __Connection[0] { __Instrument { "DPIN96" };
	 __SlotChannel[1] = @Slot0.DP_15;
	}
    }

    __MaxSite = 1;
    __SyncToConfig = __True;
}



__PinGroup PG_MP_S0 {
	__Group = __Expression { __String =
	"M00D0+M00D1+M00D2+M00D3+M00D4+M00D5+M00D6+M00D7+M00D8+M00CP+M00CN"; }
}
__PinGroup PG_MP_Clock_S0 {
	__Group = __Expression { __String =
	"M00CP + M00CN"; }
}



__PinGroup PG_DPIN_EVEN_0_14 {
	__Group = __Expression { __String = 
	"D0000+D0002+D0004+D0006+D0008+D0010+D0012+D0014"; }
}

__PinGroup PG_DPIN_ODD_1_15 {
		__Group = __Expression { __String = 
		"D0001+D0003+D0005+D0007+D0009+D0011+D0013+D0015"; }
}


__PinGroup PG_DPIN {
	__Group = __Expression { __String =
	"PG_DPIN_EVEN_0_14 + PG_DPIN_ODD_1_15";}
}


__PinGroup PG_ALL {
	__Group = __Expression { __String = "PG_DPIN_ALL"; }
}






