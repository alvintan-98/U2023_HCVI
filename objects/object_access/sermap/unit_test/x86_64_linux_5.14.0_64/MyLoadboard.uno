Unison:U0.2:S4.3;
__PinType null_pt {
    __Type = NullPin;
}
__PinType pwt_pt {
__Type = DigitalPin;
    __Mux = __False;
}
__AdapterBoard Site4Loadboard {
	__Pin { __Name = P00; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; }
	}
	__Pin { __Name = P01; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; }
	}
	__Pin { __Name = P02; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; }
	}
	__Pin { __Name = P03; __XCoord = (600,120); __Shape = 16; __PinType = pwt_pt; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; }
	}
	__MaxSite = 4;
        __SerMap {
            __Name = SerMap_0;
            __Type = SerMapPinsAndSites;
            __UserExpression[0] {
                __Name = MyExpression_00;
                __Expression = __Expression { __String = "1"; }
            }
            __UserExpression[1] {
                __Name = MyExpression_01;
                __Expression = __Expression { __String = "(# > 4) ? 2 : 1 "; }
            }
            __PinGroupMap[0]  {
                __PinGroup =  __Expression { __String = "even"; }
                __Pin[0] { 
                    __Name = P00;
                    __MapRow {
                        __Site[1] = 1;
                        __Site[2] = 3;
                        __Site[3] = 5;
                        __Site[4] = 7;
                    }
                }
                __Pin[1] { 
                    __Name = P02;
                    __MapRow {
                        __Site[1] = 2;
                        __Site[2] = 4;
                        __Site[3] = 6;
                        __Site[4] = 8;
                    }
                }
            }
            __PinGroupMap[1]  {
                __PinGroup =  __Expression { __String = "odd"; }
                __Pin[0] { 
                    __Name = P01;
                    __MapRow {
                        __Site[1] = 1;
                        __Site[2] = 3;
                        __Site[3] = 5;
                        __Site[4] = 7;
                    }
                }
                __Pin[1] { 
                    __Name = P03;
                    __MapRow {
                        __Site[1] = 2;
                        __Site[2] = 4;
                        __Site[3] = 6;
                        __Site[4] = 8;
                    }
                }
            }
            __PinGroupMap[2]  {
                __PinGroup =  __Expression { __String = "P00"; } 
                __Pin[0] { 
                    __Name = P00;
                    __MapRow {
                        __Site[1] = 1;
                        __Site[2] = 3;
                        __Site[3] = 5;
                        __Site[4] = 7;
                    }
                }
            }
        }
        __SerMap {
            __Name = SerMap_1;
            __Type = SerMapSitesOnly;
            __UserExpression[0] {
                __Name = MyExpression_10;
                __Expression = __Expression { __String = "(# < 5) ? 1 : 2"; }
            }
            __UserExpression[1] {
                __Name = MyExpression_11;
                __Expression = __Expression { __String = "FALSE"; }
            }
            __MapRow {
                __Site[1] = 1;
                __Site[2] = 2;
                __Site[3] = 3;
                __Site[4] = 4;
            }
        }
        __SerMap {
            __Name = SerMap_2;
            __Type = SerMapRef;
            __Reference = __Expression { __String = "'SerMap_0'"; __Type = STRING; }
        }
        __SerMap {
            __Name = SerMap_3;
            __Type = SerMapSitesOnly;
            __UserExpression[0] {
                __Name = MyExpression_30;
                __Expression = __Expression { __String = "TRUE"; }
            }
            __UserExpression[1] {
                __Name = MyExpression_31;
                __Expression = __Expression { __String = "FALSE"; }
            }
            __MapRow {
                __Site[1] = 1, 3, 5, 7;
                __Site[2] = 2, 4, 6, 8;
                __Site[3] = 1, 3, 5, 7;
                __Site[4] = 2, 4, 6, 8;
            }
        }
        __SerMap {
            __Name = SerMap_5;
            __Type = SerMapPinsAndSites;
            __UserExpression[0] {
                __Name = MyExpression_00;
                __Expression = __Expression { __String = "1"; }
            }
            __UserExpression[1] {
                __Name = MyExpression_01;
                __Expression = __Expression { __String = "2"; }
            }
            __PinGroupMap[0]  {
                __PinGroup =  __Expression { __String = "even"; }
                __Pin[0] { 
                    __Name = P00;
                    __MapRow {
                        __Site[1] = 1;
                        __Site[2] = 1;
                        __Site[3] = 2;
                        __Site[4] = 2;
                    }
                }
                __Pin[1] { 
                    __Name = P02;
                    __MapRow {
                        __Site[1] = 2;
                        __Site[2] = 2;
                        __Site[3] = 1;
                        __Site[4] = 1;
                    }
                }
            }
            __PinGroupMap[1]  {
                __PinGroup =  __Expression { __String = "odd"; }
                __Pin[0] { 
                    __Name = P01;
                    __MapRow {
                        __Site[1] = 1;
                        __Site[2] = 1;
                        __Site[3] = 2;
                        __Site[4] = 2;
                    }
                }
                __Pin[1] { 
                    __Name = P03;
                    __MapRow {
                        __Site[1] = 2;
                        __Site[2] = 2;
                        __Site[3] = 1;
                        __Site[4] = 1;
                    }
                }
            }
            __PinGroupMap[2]  {
                __PinGroup =  __Expression { __String = "P00"; }
                __Pin[0] { 
                    __Name = P00;
                    __MapRow {
                        __Site[1] = 1,2;
                        __Site[2] = 1,2;
                        __Site[3] = 1,2;
                        __Site[4] = 1,2;
                    }
                }
            }
        }
        __SerMap {
            __Name = SerMap_200;
            __Type = SerMapRef;
            __Reference = __Expression { __String = "'SerMap_0'"; __Type = STRING; }
        }
}
__PinGroup odd {
        __Group = __Expression { __String = "P01+P03"; }
}
__PinGroup even {
        __Group = __Expression { __String = "P00+P02"; }
}
__PinGroup all {
        __Group = __Expression { __String = "even+odd"; }
}
__PinGroup first {
        __Group = __Expression { __String = "P00"; }
}

__TestProg NeedToSpecifyActive {
        __AdapterBoard = Site4Loadboard;
}

